#!/usr/bin/env python3
"""What the repo knows about orig/LEGOBatman.exe, for the Ghidra scripts.

    tools/ghidra/prepare.py OUTDIR      (make ghidra-import, make ghidra-sync)

OUTDIR/types.dll + types.pdb: every source file's object linked together, only
so Ghidra can read our structs, prototypes and global types from the PDB.
Nothing runs it. Only a definition puts a global's type there, so a file with
// GLOBAL externs is linked from a copy (under OUTDIR/defs) that defines them.

OUTDIR/known.tsv, tab separated, addresses in hex:
  S addr                     a function starts here
  F addr size dll name       a function in src/; size 0 unless it matches;
                             dll = its address in types.dll, or -
  G addr dll name            a // GLOBAL in src/
  N addr hint name comment   a Mac or saga-pc name for one src/ doesn't have
  R lo hi                    game code
"""
import os
import re
import shutil
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import pefile  # noqa: E402

import manifest  # noqa: E402
import match  # noqa: E402
import progress  # noqa: E402
import reloccheck  # noqa: E402

MAP_LINE = re.compile(r" [0-9a-f]{4}:[0-9a-f]{8} +(\S+) +([0-9a-f]{16}) +(?:f +)?(?:i +)?(\S+\.obj)$")
EXTERN = re.compile(r'^(\s*)extern\s+(?:("C")\s+)?(?!["{])(.*;)(\s*(?://.*)?)$')


def define(line):
    """'extern T x;' as a definition of x; unsized arrays and consts stay."""
    m = EXTERN.match(line)
    if not m or "[]" in m[3] or re.search(r"\bconst\b[^*]*;", m[3]):
        return line
    indent, c, decl, comment = m.groups()
    return f'{indent}extern "C" {{ {decl} }}{comment}' if c else indent + decl + comment


def defining_obj(src, out):
    """The object of a copy of src that defines its // GLOBAL externs, or None.
    A line cl rejects as a definition (incomplete type, no default constructor)
    goes back to what it was."""
    lines = src.read_text(errors="surrogateescape").split("\n")
    changed = {}  # line index -> definition
    for i, line in enumerate(lines):
        if reloccheck.GLOBAL.search(line):
            for j in range(i + 1, min(i + 4, len(lines))):
                if lines[j].strip() and not lines[j].strip().startswith("//"):
                    if (new := define(lines[j])) != lines[j]:
                        changed[j] = new
                    break
    obj = out / match.obj_path(src).name
    copy = out / "src" / obj.stem
    while changed:
        copy.write_text("\n".join(changed.get(j, x) for j, x in enumerate(lines)), errors="surrogateescape")
        r = match.cl(copy, f"/FoZ:{obj}", f"/IZ:{src.parent}")
        if r.returncode == 0:
            return obj
        said = re.findall(re.escape(copy.name) + r"\((\d+)\) : (?:fatal )?error", r.stdout, re.I)
        bad = changed.keys() & {int(n) - 1 for n in said}
        if not bad:
            break
        for j in bad:
            del changed[j]
    return None


def link(objs, out):
    """types.dll/.pdb/.map from the objects; unresolved symbols don't matter."""
    lld = shutil.which("lld-link") or match.die("lld-link not found (run inside nix develop)")
    rsp = out / "objs.rsp"
    rsp.write_text("".join(f'"{o}"\n' for o in objs))
    r = subprocess.run([lld, "/dll", "/noentry", "/force", "/nodefaultlib", "/debug", "/opt:noref,noicf",
                        "/machine:x86", f"/pdb:{out / 'types.pdb'}", f"/out:{out / 'types.dll'}",
                        f"/map:{out / 'types.map'}", f"@{rsp}"], capture_output=True, text=True)
    if r.returncode != 0:
        match.die("lld-link failed:\n" + "\n".join(l for l in r.stderr.splitlines() if "error" in l))


def read_map(path):
    """({(object, mangled): va}, {mangled: va})"""
    by_obj, by_name = {}, {}
    for line in open(path):
        m = MAP_LINE.match(line.rstrip("\n"))
        if m:
            name, va, obj = m.group(1), int(m.group(2), 16), m.group(3)
            by_obj[obj, name] = va
            by_name.setdefault(name, va)
    return by_obj, by_name


def function_starts():
    """Starts read off the exe itself (tools/manifest.py's signals, without
    Ghidra's): call and thunk targets, code after padding (the linker kept
    functions nothing calls), and pointers to code right after a ret."""
    pe = pefile.PE(str(match.EXE), fast_load=True)
    _, sig, _ = manifest.starts(pe, pe.OPTIONAL_HEADER.ImageBase)
    return (sig["call"] | sig["ilt"] | sig["extra"] | sig["post-int3"]
            | ((sig["data"] | sig["imm"]) & sig["after-ret"]))


def main(argv):
    if len(argv) != 1 or argv[0].startswith("-"):
        sys.exit(__doc__)
    out = Path(argv[0]).resolve()
    out.mkdir(parents=True, exist_ok=True)

    sizes = match.matched_sizes()
    srcs = reloccheck.sources()
    match.compile_all(srcs)
    tus = []
    for src in srcs:
        obj, err = match.build(src)
        if err:
            print(f"prepare: skipping {src.relative_to(match.ROOT)}, which doesn't compile", file=sys.stderr)
        else:
            tus.append(reloccheck.TU(src, obj))
    (out / "defs" / "src").mkdir(parents=True, exist_ok=True)
    with ThreadPoolExecutor(os.cpu_count()) as ex:
        defined = ex.map(lambda tu: defining_obj(tu.src, out / "defs"), tus)
        link([d or tu.path for tu, d in zip(tus, defined)], out)
    by_obj, by_name = read_map(out / "types.map")

    funcs = {}  # addr -> (dll va or None, name)
    for tu in tus:
        for addr, name in tu.ann + match.annotations(tu.src, stubs=True):
            try:
                mangled = tu.symbol(addr, name).name
            except LookupError:
                mangled = None
            funcs[addr] = (by_obj.get((tu.path.name, mangled), by_name.get(mangled)), name)

    # data symbols by the name a // GLOBAL has: the declaring file's own first
    dem = match.demangle(sorted(by_name))
    data_obj, data_any = {}, {}
    for (obj, raw), va in by_obj.items():
        key = reloccheck.data_key(dem.get(raw, raw), raw)
        data_obj[obj, key] = va
        data_any.setdefault(key, set()).add(va)
    named, local = reloccheck.globals_by_name()
    globs = {}  # addr -> (dll va or None, name)
    for (path, name), addrs in sorted(local.items(), key=lambda kv: (str(kv[0][0]), kv[0][1])):
        va = data_obj.get((match.obj_path(path).name, name)) if path.suffix in (".c", ".cpp") else None
        if va is None and len(named[name]) == 1 and len(data_any.get(name, ())) == 1:
            va = next(iter(data_any[name]))
        for addr in addrs:
            if addr not in globs or globs[addr][0] is None:
                globs[addr] = (va, name)

    others = progress.load()[2]  # pc-names.csv, then sagapc-names.csv

    hex_or = lambda v: "-" if v is None else f"{v:x}"  # noqa: E731
    rows = [f"R\t{lo:x}\t{hi:x}" for lo, hi in progress.GAME]
    rows += [f"S\t{a:x}" for a in sorted(function_starts() | set(funcs) | set(others))]
    rows += [f"F\t{a:x}\t{sizes.get(a, 0)}\t{hex_or(va)}\t{name}" for a, (va, name) in sorted(funcs.items())]
    rows += [f"G\t{a:x}\t{hex_or(va)}\t{name}" for a, (va, name) in sorted(globs.items())]
    for addr, full in sorted(others.items()):
        if addr not in funcs:
            method = progress.METHOD.get(addr, "")
            name = full.split("(")[0]
            if "operator" not in name:
                name = name.split(" ")[-1]  # drop a return type
            rows.append(f"N\t{addr:x}\t{int(method in progress.WEAK)}\t{name}\t{full}  [{method}]")
    (out / "known.tsv").write_text("\n".join(rows) + "\n")
    print(f"prepare: {len(funcs)} functions ({sum(a in sizes for a in funcs)} matched, "
          f"{sum(va is not None for va, _ in funcs.values())} with a prototype), {len(globs)} globals "
          f"({sum(va is not None for va, _ in globs.values())} with a type), {len(others)} other names")


if __name__ == "__main__":
    main(sys.argv[1:])
