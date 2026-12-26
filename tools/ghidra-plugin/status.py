#!/usr/bin/env python3
"""What src/ covers of the exe, range by range, for the Ghidra plugin next to
this file (make ghidra).

    tools/ghidra-plugin/status.py OUT      needs Steam's exe and VC8

Rows, tab separated:

    X  md5                              of the exe the rest is about
    R  start  end  status  kind         a run of bytes; runs never overlap
    F  start  end  status  name  file   a function of the game
    N  start  size  name  file          a global or compiler table whose address
                                        is known (size 0, file "-": unknown)

status is matched, stub, unmatched, library, linker (what the linker writes)
or none (padding). A function is matched when src/ says // FUNCTION:, data when
our objects hold the same bytes at that address (tools/linkstat.py). Data of a
file that doesn't compile is unmatched; linkstat names the file on stderr.
"""
import bisect, hashlib, re, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import linkstat  # noqa: E402
import match  # noqa: E402
import progress  # noqa: E402
import reloccheck  # noqa: E402

KINDS = {
    ".idata": "import table",
    ".shr": "shared section",
    "CONST": "constants of a static library (NVIDIA PerfKit)",
    ".bss": "zero-initialised data (not in the file)",
    "strings": "string",
    "functions": "vtable or function pointer",
    "eh": "exception handling table",
    "debug": "debug directory",
    "other": "data",
}


def split(start, end, done):
    """[(start, end, matched)] cutting [start, end) at the edges of done."""
    out, at = [], start
    i = max(bisect.bisect_right(done, [start, 1 << 32]) - 1, 0)
    while i < len(done) and done[i][0] < end:
        s, e = max(done[i][0], at), min(done[i][1], end)
        if s < e:
            if at < s:
                out.append((at, s, False))
            out.append((s, e, True))
            at = e
        i += 1
    if at < end:
        out.append((at, end, False))
    return out


def text(img, home):
    """(F rows, runs) of .text."""
    funcs, lib, _, state = progress.load()
    game, start = progress.GAME, img.sections[".text"][0]
    end = start + img.sections[".text"][1]
    rows = []
    runs = [(reloccheck.ILT_LO, reloccheck.ILT_HI, "linker", "incremental-link jump thunk")]
    for a, (size, name) in sorted(funcs.items()):
        if not progress.in_game(a):
            continue
        if a in lib and a not in home:
            runs.append((a, a + size, "library", "library or compiler-generated function"))
            continue
        status = {progress.MATCHED: "matched", progress.STUB: "stub"}.get(state[a], "unmatched")
        path, ours = home.get(a, ("-", name))
        rows.append(f"F\t{a:08x}\t{a + size:08x}\t{status}\t{ours}\t{path}")
        runs.append((a, a + size, status, "game function"))
    runs += [(game[0][1], game[1][0], "library", "static library code"),
             (game[1][1], end, "library", "static library or compiler-generated code")]
    out, at = [], start
    for s, e, status, kind in sorted(runs):
        s = max(s, at)
        if s < e:
            if at < s:
                # int3 and nop are filler; anything else is code no list knows
                if img.read(at, s - at).strip(b"\xcc\x90"):
                    out.append((at, s, "unmatched", "code outside any known function"))
                else:
                    out.append((at, s, "none", "padding"))
            out.append((s, e, status, kind))
            at = e
    return rows, out


def main(out):
    _, _, data = linkstat.walk()
    img, done = data.img, linkstat.merged(data.done)
    sources = [(p, p.relative_to(ROOT).as_posix())
               for p in reloccheck.sources() + sorted(match.SRC.rglob("*.h"))]
    home = {a: (path, name) for stubs in (True, False) for p, path in sources
            for a, name in match.annotations(p, stubs)}
    rows, runs = text(img, home)

    runs.append((img.base, img.base + img.pe.OPTIONAL_HEADER.SizeOfHeaders, "linker", "PE headers"))
    areas = linkstat.areas(img, 0)
    first = min(s for section, _, _, spans in areas if section == ".rsrc" for s, _ in spans)
    runs.append((img.sections[".rsrc"][0], first, "linker", "resource directory"))
    for section, area, _, spans in areas:
        kind = f"resource: {area}" if section == ".rsrc" else KINDS.get(section) or KINDS.get(area)
        other = "linker" if section == ".idata" or area == "debug" else \
            "library" if section == "CONST" else "unmatched"
        for s, e in spans:
            runs += [(a, b, "matched" if ours else other, kind) for a, b, ours in split(s, e, done)]
    runs.sort()
    # the zeros that align the next item are not something to match
    for i, (s, e, status, kind) in enumerate(runs[1:], 1):
        if (status == "unmatched" and e - s < 4 and e % 4 == 0 and runs[i - 1][1:3] == (s, "matched")
                and img.read(s, e - s) == bytes(e - s)):
            runs[i] = (s, e, "none", "padding")
    rows += [f"R\t{s:08x}\t{e:08x}\t{status}\t{kind}" for s, e, status, kind in runs]

    # names: where matched code has a symbol, what src/ defines, then // GLOBAL
    skip = ("$", "__ehhandler$", *linkstat.LITERAL)
    known = {va: (0, name, "-") for name, vas in data.where.items() if not name.startswith(skip) for va in vas}
    known.update({va: (size, name, src.relative_to(ROOT).as_posix())
                  for (name, va), (size, src) in data.defined.items() if not name.startswith(skip)})
    pretty = match.demangle({name for _, name, _ in known.values()})

    def short(raw):
        """The identifier src/ uses; vtables and function statics stay whole."""
        d = pretty.get(raw, raw)
        if "`" in d:
            return d
        if d == raw:                        # a C symbol: its own underscores stay
            return re.sub(r"^[_@]|@\d+$", "", raw)
        return reloccheck.data_key(d, raw)

    known = {va: (size, short(name), path) for va, (size, name, path) in known.items()}
    for p, path in sources:
        for name, va in reloccheck.parse_globals(p.read_text(errors="ignore")):
            known[va] = (known.get(va, (0,))[0], name, path)
    rows += [f"N\t{va:08x}\t{size}\t{name}\t{path}" for va, (size, name, path) in sorted(known.items())
             if img.section_of(va) not in (None, ".text")]

    md5 = hashlib.md5(match.EXE.read_bytes()).hexdigest()
    Path(out).write_text("\n".join([f"X\t{md5}", *rows]) + "\n")


if __name__ == "__main__":
    if len(sys.argv) != 2 or sys.argv[1].startswith("-"):
        sys.exit(__doc__)
    main(sys.argv[1])
