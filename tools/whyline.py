#!/usr/bin/env python3
"""Show each spot where a function differs from the original, with the source lines behind it.

    tools/whyline.py 0x0041de50             # address or name of a // FUNCTION: or // STUB:
    tools/whyline.py 0x0041de50 --context 2 # more equal instructions around each spot
    make whyline FUNC=0x0041de50

The `hint:` lines come first: float constants and calls to annotated functions
that only one side has. The alignment masks every address, so a `0.1` written
for `0.1f` or a call to the wrong function changes no instruction.

The file that defines the function is compiled again into build/whyline/ with
the project flags plus `/FAsc` (assembly listing with source lines and code
offsets). The function's bytes and relocations from that compile are compared
with the normal build's (tools/match.py compile_tu); a mismatch is reported
instead of being trusted.

Original and rebuilt instructions are aligned like `diffclass.count_hunks`
(register and stack offsets normalised). Each non-equal block is a spot; unless
`--no-registers`, instructions that only differ in registers or stack offsets
inside equal blocks are reported as spots too. For each spot the rebuilt
side's code offsets are mapped to the listing's `; LINE : text` comments, so
the output names the source lines that produced our side.

Ported from saga-pc's tools/matching/whyline.py (GPL-3.0,
https://github.com/opensagadev/saga-pc): listing parser, alignment and report
are theirs; locating, compiling and reading the original go through
tools/match.py and tools/diffclass.py here.
"""
import argparse
import bisect
import collections
import difflib
import os
import re
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import diffclass  # noqa: E402
import match  # noqa: E402
import reloccheck  # noqa: E402

OUT = match.BUILD / "whyline"
SOURCE_LINE = re.compile(r"^; (\d+)\s*:")
FILE_LINE = re.compile(r"^; File (.+)$")
CODE_LINE = re.compile(r"^  ([0-9a-f]{5,8})\t")


def parse_listing(text, symbol):
    """[(offset, file, [line numbers])] for `symbol`'s PROC in a /FAsc listing.

    Each entry gives the source lines whose comments precede the code at `offset`.
    Lines are attributed to the file named by the most recent `; File` comment.
    """
    entries, current_file, pending, inside = [], None, [], False
    for line in text.splitlines():
        found = FILE_LINE.match(line)
        if found:
            current_file = found.group(1).strip()
            continue
        if not inside:
            if line.startswith(symbol + "\tPROC") or line.startswith(symbol + " PROC"):
                inside, pending = True, []
            continue
        if line.startswith(symbol + "\tENDP") or line.startswith(symbol + " ENDP"):
            break
        found = SOURCE_LINE.match(line)
        if found:
            pending.append(int(found.group(1)))
            continue
        found = CODE_LINE.match(line)
        if found and pending:
            entries.append((int(found.group(1), 16), current_file, pending))
            pending = []
    return entries


def lines_at(entries, offset):
    """(file, lines) of the listing block containing `offset`."""
    starts = [entry[0] for entry in entries]
    index = bisect.bisect_right(starts, offset) - 1
    if index < 0:
        return None, []
    return entries[index][1], entries[index][2]


def compile_listing(src):
    """Compile `src` with /FAsc; return (object path, listing path)."""
    OUT.mkdir(parents=True, exist_ok=True)
    stem = OUT / src.relative_to(match.ROOT).as_posix().replace("/", "__")
    obj, listing = Path(f"{stem}.obj"), Path(f"{stem}.cod")
    # runs on one source may be side by side: land by rename, as match.build does
    parts = [p.with_name(f"{p.name}.{os.getpid()}") for p in (obj, listing)]
    result = match.cl(src, "/FAsc", f"/FaZ:{parts[1]}", f"/FoZ:{parts[0]}")
    if result.returncode or not parts[0].is_file():
        for part in parts:
            part.unlink(missing_ok=True)
        raise SystemExit("Compilation failed:\n" + (result.stdout + result.stderr)[-3000:])
    for part, path in zip(parts, (obj, listing)):
        os.replace(part, path)
    return obj, listing


def linker_name(obj, key):
    """The symbol functions_in_obj() demangled to `key`: the listing's PROC name."""
    symbols = [s.name for s in match.coff.parse(obj).symbols if s.type == 32 and s.section_idx > 0]
    demangled = match.demangle(symbols)
    return next(s for s in symbols if demangled.get(s, s) == key)


def spots(target, base, registers=True):
    """[(tag, i1, i2, j1, j2)] differing blocks of two (mnemonic, operands) lists."""
    left, right = diffclass.normalize(target, True, True), diffclass.normalize(base, True, True)
    matcher = difflib.SequenceMatcher(None, left, right, autojunk=False)
    result = []
    for tag, i1, i2, j1, j2 in matcher.get_opcodes():
        if tag != "equal":
            result.append((tag, i1, i2, j1, j2))
            continue
        if not registers:
            continue
        raw_left, raw_right = diffclass.normalize(target[i1:i2]), diffclass.normalize(base[j1:j2])
        start = None
        for k in range(len(raw_left) + 1):
            differs = k < len(raw_left) and raw_left[k] != raw_right[k]
            if differs and start is None:
                start = k
            elif not differs and start is not None:
                result.append(("regstack", i1 + start, i1 + k, j1 + start, j1 + k))
                start = None
    return result


def without_tables(target, base, addr, relocs):
    """Both lists up to their jump tables, which decode as nonsense. The original's jumps through them lose the
    table's address, which ours, a relocation, does not show."""
    tables = [int(m[1], 16) - addr for _, mnemonic, operands, _ in target
              if mnemonic == "jmp" and (m := re.search(r"\*4 ?\+ ?(0x[0-9a-f]+)\]", operands))]
    theirs = min((t for t in tables if t > 0), default=1 << 30)
    ours = min((at for at in relocs if at + 4 in relocs), default=1 << 30)  # no code has two addresses in a row
    return ([(o, m, re.sub(r"\*4 ?\+ ?0x[0-9a-f]+\]", "*4]", ops) if m == "jmp" else ops, text)
             for o, m, ops, text in target if o < theirs], [i for i in base if i[0] < ours])


def jumps(target, base, addr):
    """Spots of the jumps that agree but land elsewhere."""
    left, right = (diffclass.normalize([i[1:3] for i in side], True, True) for side in (target, base))
    blocks = difflib.SequenceMatcher(None, left, right, autojunk=False).get_matching_blocks()
    pair = {i + k: j + k for i, j, n in blocks for k in range(n)}
    at = {addr + row[0]: k for k, row in enumerate(target)}
    out = []
    for i, j in pair.items():
        if target[i][1].startswith("j") and target[i][2].startswith("0x") and base[j][2].startswith("0x"):
            goal = pair.get(at.get(int(target[i][2], 16)))
            if goal is not None and addr + base[goal][0] != int(base[j][2], 16):
                out.append((f"jump, should land on our +0x{base[goal][0]:x} {base[goal][3]}", i, i + 1, j, j + 1))
    return out


def slots(target, base, listing, symbol, out=sys.stdout):
    """Which of our locals sit in other stack slots than the original's, by name."""
    lines = listing.splitlines()
    at = next((n for n, l in enumerate(lines) if re.match(rf"{re.escape(symbol)}\s+PROC", l)), None)
    if at is None:
        return
    home, k = {}, at - 1
    while k >= 0 and (lines[k].startswith(";") or (m := re.match(r"(\S+) = (-?\d+)\s*;", lines[k]))):
        if not lines[k].startswith(";"):
            home[m[1]] = int(m[2])
        k -= 1
    name_at = {}
    for line in lines[at:]:
        if re.match(rf"{re.escape(symbol)}\s+ENDP", line):
            break
        if (code := CODE_LINE.match(line)) and (m := re.search(r"([\w$?@]+)\[e[sb]p", line)) and m[1] in home:
            name_at[int(code[1], 16)] = m[1]
    left, right = (diffclass.normalize([i[1:3] for i in side], True, True) for side in (target, base))
    moved = {}  # {(our slot, the original's): {local: [offsets in the original]}}
    where = re.compile(r"\[e[sb]p(?: \+ [a-z]\w+(?:\*\d)?)?(?: ([+-]) (0x[0-9a-f]+|\d+))?\]")
    for i, j, n in difflib.SequenceMatcher(None, left, right, autojunk=False).get_matching_blocks():
        for k in range(n):
            name = name_at.get(base[j + k][0])
            a, b = where.search(target[i + k][2]), where.search(base[j + k][2])
            if name and a and b:
                goes = home[name] + sum(s * int((m[1] or "+") + str(int(m[2] or "0", 0))) for s, m in ((1, a), (-1, b)))
                moved.setdefault((home[name], goes), {}).setdefault(name, []).append(target[i + k][0])
    if any(ours != goes for ours, goes in moved):
        print("\n== locals by stack slot, ours -> the original's. One local in two lines: the original has two variables there, or"
              "\n   another one of yours does that part. Two slots swapped: use counts (saga-pc's docs/compiler/stack-frames.md)", file=out)
        for (ours, goes), names in sorted(moved.items()):
            split = [n for n in names if sum(n in other for other in moved.values()) > 1]
            if ours == goes and not split:
                continue
            named = [n for n in names if n.startswith("_")]
            print(f"  {ours:+#x} -> {goes:+#x}" + (" (same)" if ours == goes else "") + ":  "
                  + ", ".join(f"{re.sub(r'^_|[$][0-9]*$', '', n)} {len(names[n])}x from +0x{names[n][0]:x}" for n in named)
                  + (f"{', ' if named else ''}{len(names) - len(named)} temporaries from +0x{min(names[n][0] for n in names if n not in named):x}" if len(names) > len(named) else ""), file=out)


def report(target, base, entries, source_lines, context=1, registers=True, out=sys.stdout, addr=None):
    """`target` (original) and `base` (ours) are diffclass.instructions() lists."""
    found = spots([i[1:3] for i in target], [i[1:3] for i in base], registers)
    if addr:
        found += jumps(target, base, addr)
    print(f"{len(found)} differing spots (original {len(target)} instructions, ours {len(base)})", file=out)
    for number, (tag, i1, i2, j1, j2) in enumerate(found, 1):
        anchor = base[j1][0] if j1 < len(base) else (base[-1][0] if base else 0)
        offsets = [base[j][0] for j in range(j1, j2)] or [anchor]
        files_lines = []
        for offset in offsets:
            name, lines = lines_at(entries, offset)
            for line in lines:
                if (name, line) not in files_lines:
                    files_lines.append((name, line))
        print(f"\n== spot {number} ({tag}) original +0x{target[min(i1, len(target) - 1)][0] if target else 0:x} / "
              f"ours +0x{anchor:x}", file=out)
        lo_t, lo_b = max(0, i1 - context), max(0, j1 - context)
        rows_t = [(k, target[k]) for k in range(lo_t, min(len(target), i2 + context))]
        rows_b = [(k, base[k]) for k in range(lo_b, min(len(base), j2 + context))]
        width = max([len(i[3]) for _, i in rows_t] + [20])
        for row in range(max(len(rows_t), len(rows_b))):
            def cell(rows, start, end):
                if row >= len(rows):
                    return ""
                k, (offset, _, _, text) = rows[row]
                mark = "*" if start <= k < end else " "
                return f"{mark}{offset:4x} {text}"
            left, right = cell(rows_t, i1, i2), cell(rows_b, j1, j2)
            print(f"  {left:<{width + 7}} | {right}", file=out)
        for name, line in files_lines:
            text = source_lines(name, line)
            label = "" if name is None else Path(name.replace("\\", "/")).name + ":"
            print(f"  -> {label}{line}: {text}", file=out)
    return found


def hints(target, addr, code, relocs, names):
    """[(text, offset in ours or None)] for float constants and calls to annotated
    functions that only one side has. `target` is the original's bytes, `relocs`
    ours as match.find returns them."""
    exe = reloccheck.Exe()
    rdata = next(s for s in exe.pe.sections if s.Name.startswith(b".rdata"))
    lo = exe.base + rdata.VirtualAddress
    known = set(names.values())
    consts, calls, where = ({}, {}), (collections.Counter(), collections.Counter()), {}
    for side, data in enumerate((target, code)):
        for i in match.MD.disasm(data, addr):
            off = i.address - addr
            sym = next((v for k, v in relocs.items() if off <= k < off + i.size), None) if side else None
            if i.mnemonic in ("call", "jmp"):
                if not side and i.operands[0].type == match.X86_OP_IMM:
                    sym = names.get(exe.thunk(i.operands[0].imm))
                elif sym and (hexed := re.search(r"(?:FUN|Unk|DAT)_?0*([4-9a-f][0-9a-f]{5})(?!\w)", sym)):
                    sym = names.get(int(hexed[1], 16), sym)  # a local alias of an annotated address
                if sym in known:
                    calls[side][sym] += 1
                    where.setdefault(sym, off if side else None)
            elif i.mnemonic.startswith("f"):
                raw = None
                if sym and sym.startswith("real@"):
                    raw = bytes.fromhex(sym[5:])[::-1]
                elif not side:
                    for o in i.operands:
                        if o.type == match.X86_OP_MEM and not (o.mem.base or o.mem.index) \
                                and lo <= o.mem.disp < lo + rdata.Misc_VirtualSize:
                            raw = exe.read(o.mem.disp, o.size)
                if raw and len(raw) in (4, 8):
                    consts[side].setdefault(raw, off if side else None)
    only = [[v for v in consts[side] if v not in consts[1 - side]] for side in (0, 1)]
    lost = [calls[side] - calls[1 - side] for side in (0, 1)]
    out = []
    for side, who in enumerate(("original", "ours")):
        # a constant or callee missing on one side alone is often just a name we
        # can't resolve (an extern const, a folded function): report swaps only
        if only[0] and only[1]:
            for raw in only[side]:
                value = struct.unpack("<f" if len(raw) == 4 else "<d", raw)[0]
                out.append((f"only {who} reads {'float' if len(raw) == 4 else 'double'} {value!r}", consts[side][raw]))
        if lost[0] and lost[1]:
            for name, k in lost[side].items():
                out.append((f"{who} calls {name} {k} more time(s)", where[name]))
    return out


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("function", help="original address (0x...) or name of an annotated function")
    parser.add_argument("--context", type=int, default=1, help="equal instructions shown around each spot")
    parser.add_argument("--no-registers", action="store_true",
                        help="only report spots that differ after register/stack normalisation")
    args = parser.parse_args()
    found = diffclass.targets([args.function])
    if len(found) != 1:
        parser.error(f"Expected one annotated function for {args.function!r}; found {len(found)}")
    src, addr, name, _ = found[0]
    rel = src.relative_to(match.ROOT)
    obj, listing = compile_listing(src)
    try:
        (code, relocs), key = match.find(match.functions_in_obj(obj), name, match.SIG.get((src, addr)))
    except LookupError as error:
        sys.exit(f"{error} (a STUB still in #if 0?)   [{rel}]")
    if match.functions_in_obj(match.compile_tu(src)).get(key) != (code, relocs):
        print(f"warning: {rel} compiled with /FAsc differs from the normal build for {name}; "
              "line info is for the /FAsc compile", file=sys.stderr)
    symbol = linker_name(obj, key)
    original = diffclass.Original()
    target, base, exact = original.sides(addr, code, relocs)
    print(f"{name} ({symbol}) 0x{addr:08x} size {original.size(addr, len(code))} file {rel}")
    size = original.size(addr, len(code))
    found = hints(original.pe.get_data(addr - original.base, size), addr, code, relocs, original.names)
    if exact and not found:
        print("exact")
        return 0
    entries = parse_listing(listing.read_text(errors="replace"), symbol)
    # the listing names files as cl saw them: z:\..., lower case
    index = {str(p).lower(): p for p in match.SRC.rglob("*") if p.is_file()}
    cache = {}

    def source_lines(file, line):
        path = src if file is None else index.get(re.sub(r"^[a-zA-Z]:", "", file.replace("\\", "/")).lower())
        if path is None:
            return "?"
        if path not in cache:
            cache[path] = path.read_text(errors="replace").splitlines()
        lines = cache[path]
        return lines[line - 1].strip() if 0 < line <= len(lines) else "?"

    for text, offset in found:
        file, lines = (None, []) if offset is None else lines_at(entries, offset)
        label = "" if file is None else Path(file.replace("\\", "/")).name + ":"
        print(f"hint: {text}" + (f"  -> {label}{lines[-1]}: {source_lines(file, lines[-1])}" if lines else ""))
    if not exact:
        print(diffclass.describe(target, base))
        target, base = without_tables(target, base, addr, relocs)
        import idiomscan  # it imports this module
        tagged = idiomscan.spot_tags([i[1:3] for i in target], [i[1:3] for i in base])
        if any(idiomscan.OPERAND_ORDER.intersection(tags) for _, tags in tagged):
            print(f"hint: operand order differs: `tools/c2trace.py operands {addr:#010x}` prints each pair's sort "
                  "key and what reverses it")
        report(target, base, entries, source_lines, args.context, not args.no_registers, addr=addr)
        slots(target, base, listing.read_text(errors="replace"), symbol)
    return 0


if __name__ == "__main__":
    sys.exit(main())
