#!/usr/bin/env python3
"""Wrong call targets, globals and constants in functions that are not exact yet.

    tools/targets.py ADDR...    (no address: every STUB)

match.py masks relocations, so a stub that calls NuVecRotateY where the
original calls NuVecRotateZ scores the same, and reloccheck.py only reads
functions marked // FUNCTION:. This lines the stub up with the original
instruction by instruction and asks reloccheck.py's question of every
instruction that is the same on both sides.
"""
import difflib
import re
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import coff  # noqa: E402
import diffclass  # noqa: E402
import match  # noqa: E402
import reloccheck  # noqa: E402


def wrong(ck, tu, addr, name, original):
    """[(offset in the original, message)] for the function's equal instructions."""
    (code, relocs), _ = match.find(match.functions_in_obj(tu.path), name, match.SIG.get((tu.src, addr)))
    target, base, _ = original.sides(addr, code, relocs)
    pairs = difflib.SequenceMatcher(None, [i[1:3] for i in target], [i[1:3] for i in base], False).get_matching_blocks()
    theirs = {base[b + k][0]: target[a + k][0] for a, b, n in pairs for k in range(n)}
    starts = sorted(i[0] for i in base)
    fs = tu.symbol(addr, name)
    sec = tu.secs[fs.section_idx - 1]
    content, out, both = bytes(sec.content), [], []
    own = {r.address - fs.value: r.symbol.value - fs.value + struct.unpack_from("<i", content, r.address)[0]
           for r in sec.relocations if r.symbol.section_idx == fs.section_idx and r.type == coff.DIR32}
    for off, table in own.items():  # `jmp [eax*4 + table]`: does each case go to the same code?
        mine = max((s for s in starts if s <= off), default=None)
        if mine not in theirs or table not in own:
            continue
        there = ck.orig.operand(addr, 0, theirs[mine] + off - mine, False)
        for k in range(len(own)):
            if (ours := own.get(table + 4 * k)) is None or (k and table + 4 * k in own.values()):
                break
            goes = ck.orig.operand(addr, 0, there + 4 * k - addr, False) - addr
            if theirs.get(ours, goes) != goes:
                out.append((theirs[mine], f"jump table entry {k}: ours goes to the code at the original's +{theirs[ours]:#x}, the original to +{goes:#x}"))
    for r in sec.relocations:
        off = r.address - fs.value
        if not 0 <= off < len(code) or r.type not in (coff.DIR32, coff.REL32):
            continue
        mine = max((s for s in starts if s <= off), default=None)
        if mine not in theirs or r.symbol.section_idx == fs.section_idx:
            continue
        at = theirs[mine] + off - mine
        goes = ck.orig.thunk(ck.orig.operand(addr, 0, at, r.type == coff.REL32))
        if not 0x1000 <= goes - ck.orig.base < ck.orig.pe.OPTIONAL_HEADER.SizeOfImage:  # lined up with something that is no address
            continue
        addend = struct.unpack_from("<i", content, r.address)[0]
        raw = r.symbol.name
        if raw.startswith("__real@"):
            want = bytes.fromhex(raw[len("__real@"):])[::-1]
            why = ck.orig.holds(goes - addend, want, str(len(want)))
            if why:
                out.append((at, f"constant {number(want)}: original has {number(ck.orig.read(goes - addend, len(want)))}"))
            continue
        if raw.startswith(("??_C@", "$SG")):
            continue
        a = ck.resolve(tu, r.symbol)
        if not isinstance(a, str) and goes != (a + addend) & 0xffffffff:
            both.append((at, len(out), (a + addend) & 0xffffffff, goes))
            out.append((at, f"{tu.dem.get(raw, raw)[:90]}: ours is {a + addend & 0xffffffff:#x}, original uses {goes:#x} {names().get(goes, '')}"))
    for at, k, ours, _ in both:  # the same addresses in another order are a register swap as often as a wrong name
        if other := next((o for o, _, _, goes in both if goes == ours and 0 < abs(o - at) < 64), None):
            out[k] = (at, f"{out[k][1]} (it uses ours at +{other:#x}: the two are in another order, or only in other registers)")
    return out


def number(b):
    if len(b) not in (4, 8):  # an SSE constant
        return b.hex()
    return repr(struct.unpack("<f" if len(b) == 4 else "<d", b)[0])


def names(known={}):
    if not known:
        for src in reloccheck.sources():
            for m in re.finditer(r"^// (?:FUNCTION|STUB|GLOBAL): LEGOBATMAN 0x(\w+)\s*\n(?://.*\n)*(.*)",
                                 src.read_text(errors="ignore"), re.M):
                known.setdefault(int(m[1], 16), m[2].strip()[:70])
    return known


def checker(more=()):
    """(reloccheck's Checker over the whole tree, {source: its TU})."""
    srcs = [s for s in reloccheck.sources() if re.search(r"// (FUNCTION|SYNTHETIC):", s.read_text(errors="ignore"))]
    srcs += [s for s in dict.fromkeys(more) if s not in srcs]
    match.compile_all(srcs)
    tus = {}
    for src in srcs:
        obj, err = match.build(src)
        if not err:  # else someone is editing it
            tus[src] = reloccheck.TU(src, obj)
    return reloccheck.Checker(tus.values(), reloccheck.Exe()), tus


def main(argv):
    found = diffclass.targets(argv)
    (ck, tus), original, count = checker(f[0] for f in found), diffclass.Original(), 0
    for src, addr, name, _ in found:
        try:
            out = wrong(ck, tus[src], addr, name, original)
        except (KeyError, LookupError) as e:
            print(f"{addr:08x} not checked: {e!r}"[:160])
            continue
        for off, why in sorted(out):
            print(f"WRONG TARGET  {addr:08x}+{off:#05x}  {why}")
        count += len(out)
    if count or len(argv) != 1:
        print(f"{count} wrong in {len(found)} function(s)")


if __name__ == "__main__":
    if any(a.startswith("-") for a in sys.argv[1:]):
        sys.exit(__doc__)
    main(sys.argv[1:])
