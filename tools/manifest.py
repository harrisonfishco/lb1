#!/usr/bin/env python3
"""Match manifest: check matches without the exe (CI, or anyone without one).

    tools/manifest.py generate              write the data below (needs orig/ and VC8)
    tools/manifest.py verify [-s] [--steam|--gog] [file...]
                                            compile src/ for Steam and for GOG (or the
                                            one named) and check it against that data
                                            (needs VC8, not an exe); -s also reports
                                            // STUB:s. Exit code = number of problems.
    tools/manifest.py allow                 rewrite tools/unchecked.tsv: a maintainer's
                                            word for what src/ compiles unchecked

docs/manifest.md says for humans what the manifest publishes and what it
proves. One line per plausible (start, length) of a function in the game:

    addr  len  hash  relocs  values

  hash    sha256 (first 128 bits) of the original's `len` bytes with every
          operand listed in relocs/values zeroed
  relocs  off:target of operands that must be relocations in a match (call
          and jump targets leaving the function, switch jump-table entries)
  values  off:value of operands that may be an address or a constant
          (immediates and displacements inside the image)

The exe has no relocation table, so these are inferred from the original
alone. A candidate (our compiled function, relocation offsets C) passes when

    len(code) == len,  relocs <= C <= relocs | values,
    hash(code with relocs and values zeroed) == hash,
    every value not in C is exactly the recorded value.

Same verdict as tools/match.py (same bytes under the relocations), plus
relocations must sit exactly on the original's operands, plus the length must
be one the original's code allows (see ends()). A wrong inference can only
reject a correct match, never accept a wrong one.

A full verify also resolves each relocation's target without the exe and
compares it with the recorded operand (reloccheck.Checker, fed by Recorded;
floats and strings by the hashes in tools/symbols/consts.tsv; variables,
vtable slots, imports and class names by tools/symbols/recorded.tsv), that the
matched functions leave no game code out, that no address is annotated twice
(duplicate_addresses), that no two files' matched address ranges interleave
(verify_layout), and that src/ compiles nothing that escapes all of this
(tools/surface.py). manifest-gog.tsv, consts-gog.tsv and recorded-gog.tsv are the
same for the GOG build (LB1_GOG), at Steam's addresses (tools/gog.py).
"""
import bisect, hashlib, os, re, struct, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
from collections import Counter, namedtuple
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import builds  # noqa: E402
import gog  # noqa: E402
import match  # noqa: E402
import progress  # noqa: E402
import reloccheck  # noqa: E402
import surface  # noqa: E402
from reloccheck import digest8  # noqa: E402
from capstone import Cs, CS_ARCH_X86, CS_MODE_32  # noqa: E402
from capstone.x86 import X86_OP_IMM, X86_OP_MEM  # noqa: E402

ROOT = match.ROOT
SYMBOLS = ROOT / "tools/symbols"
MANIFEST = SYMBOLS / "manifest.tsv"
CONSTS = SYMBOLS / "consts.tsv"
MANIFEST_GOG = SYMBOLS / "manifest-gog.tsv"  # the rows GOG's exe has differently
CONSTS_GOG = SYMBOLS / "consts-gog.tsv"      # likewise; hash "-": Steam has one, GOG none
DATA = {"steam": SYMBOLS / "recorded.tsv", "gog": SYMBOLS / "recorded-gog.tsv"}
PAD = (0xCC, 0x90)
STRMAX = 0x1000       # longest string or constant run hashed in consts.tsv
MAXLEN = 0x8000       # longest region considered for a strong start
MAXLEN_WEAK = 0x2000  # same, for starts only weak signals point at

MD = Cs(CS_ARCH_X86, CS_MODE_32)
MD.detail = True
MD.skipdata = True  # keep going over bytes that don't decode (tables, padding)


def digest(b):
    return hashlib.sha256(bytes(b)).hexdigest()[:32]


def masked(code, offs):
    b = bytearray(code)
    for o in offs:
        b[o:o + 4] = b"\0\0\0\0"
    return b


# --- reading the original -----------------------------------------------------------
Insn = namedtuple("Insn", "off size mnem branch imm disp table short")
# imm/disp: (offset in function, 32-bit value); table: jmp [reg*4 + table];
# short: target of a rel8 jump


def decode(region, addr):
    """What we need from each decoded instruction (a region is decoded once)."""
    out = []
    for i in MD.disasm(region, addr):
        if i.id == 0:
            continue
        off, m = i.address - addr, i.mnemonic
        branch = m == "call" or m.startswith(("j", "loop"))
        imm = disp = short = None
        table = False
        for op in i.operands:
            if op.type == X86_OP_IMM and i.imm_size == 1 and branch:
                short = op.imm & 0xFFFFFFFF
            if op.type == X86_OP_IMM and i.imm_size == 4:
                imm = (off + i.imm_offset, op.imm & 0xFFFFFFFF)
            elif op.type == X86_OP_MEM and i.disp_size == 4:
                disp = (off + i.disp_offset, op.mem.disp & 0xFFFFFFFF)
                table = m == "jmp" and bool(op.mem.index) and op.mem.scale == 4
        out.append(Insn(off, i.size, m, branch, imm, disp, table, short))
    return out


def layout(insns, addr, n):
    """(instructions before the data, data offset, jump-table offsets) for length n.

    Switch tables sit after a function's code, so everything from the first
    in-function data reference on is data, not instructions.
    """
    data_at, tables = n, []
    for i in insns:
        if i.off >= data_at:
            break
        if i.disp and addr + i.off < i.disp[1] < addr + n:
            data_at = min(data_at, i.disp[1] - addr)
            if i.table:
                tables.append(i.disp[1] - addr)
    return [i for i in insns if i.off < data_at and i.off + i.size <= n], data_at, tables


def operands(code, insns, addr, img, mark=0):
    """({offset: target} that must be relocations, {offset: value} that may be).
    mark: a bit that an address may carry (gog.ONLY_GOG, in GOG's operands)."""
    lo, hi = img
    n, end = len(code), addr + len(code)
    body, _, tables = layout(insns, addr, n)
    relocs, values = {}, {}
    for i in body:
        if i.imm:
            so, v = i.imm
            if i.branch:
                if i.mnem == "call" or not (addr <= v < end):
                    relocs[so] = v
            elif lo <= v & ~mark < hi:
                values[so] = v
        if i.disp and lo <= i.disp[1] & ~mark < hi:
            values[i.disp[0]] = i.disp[1]
    for t in tables:  # jump-table entries: addresses inside the function
        while t + 4 <= n and addr <= (v := int.from_bytes(code[t:t + 4], "little")) < end:
            relocs[t] = v
            values.pop(t, None)
            t += 4
    return ({o: v for o, v in relocs.items() if o + 4 <= n},
            {o: v for o, v in values.items() if o + 4 <= n})


# --- generate --------------------------------------------------------------------
def text_bounds(pe, base):
    s = next(s for s in pe.sections if s.Name.rstrip(b"\0") == b".text")
    return base + s.VirtualAddress, base + s.VirtualAddress + s.Misc_VirtualSize


# Which signals end the region of the start before them. Cutting can only
# make a correct match fail (its length is lost), never let a wrong one pass,
# so this is tuned by measurement: tools/manifest.py verify over src/.
# Data pointers don't cut: SEH scope tables point at __except blocks inside
# functions.
CUTS = ("ghidra", "call", "ilt", "post-int3", "extra")
ILT = (0x401005, 0x402996)  # the exe's incremental-link jmp thunks


def starts(pe, base):
    """(ghidra sizes, {signal: starts}, end of .text), from the exe alone.

    Signals: ghidra's functions (tools/symbols/functions.tsv), call targets,
    incremental-link thunk targets, code after int3 padding, pointers in data
    (vtables, callback tables), address immediates (callbacks), jmp rel32
    targets, code right after a ret, and tools/symbols/starts.txt (starts
    none of these find, and false ones). Game functions are 16-aligned (the CRT's and the
    thunks aren't, and calls to them don't cut), so other signals only count
    when aligned. src/ is
    not read here: the manifest must cover functions nobody has annotated yet,
    and a PR must not decide what it's checked against. (Ghidra's dump is seeded
    from src/ at make ghidra-import, so merged code does reach the next refresh;
    docs/manifest.md.)
    """
    ghidra = match.ghidra_sizes()
    lo, hi = text_bounds(pe, base)
    text = pe.get_data(lo - base, hi - lo)
    ok = lambda v: lo <= v < hi and v % 16 == 0  # noqa: E731
    sig = {k: set() for k in ("call", "ilt", "jmp", "imm", "after-ret", "post-int3", "data", "extra")}
    # ghidra's unaligned starts outside the thunks are catch blocks inside
    # functions: starts, but they must not cut their parent
    sig["ghidra"] = {a for a in ghidra if lo <= a < hi and (a % 16 == 0 or ILT[0] <= a < ILT[1])}
    sig["catch"] = {a for a in ghidra if lo <= a < hi} - sig["ghidra"]
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.skipdata = True
    before_pad, run, prev = None, 0, None  # instruction before the int3 run, its length
    for a, size, mnem, _ in md.disasm_lite(text, lo):
        o = a - lo
        # code after int3 padding (decoded int3s: a 0xcc can be an operand
        # byte). Inside a function VC8 puts one int3 behind a call that never
        # returns, so a single int3 after a call is not padding.
        if prev == "int3" and mnem not in ("int3", "nop") and ok(a) and not (before_pad == "call" and run == 1):
            sig["post-int3"].add(a)
        if mnem == "int3":
            before_pad, run = (prev, 1) if prev != "int3" else (before_pad, run + 1)
        prev = mnem
        if size == 5 and text[o] in (0xE8, 0xE9):  # call / jmp rel32
            t = (a + 5 + int.from_bytes(text[o + 1:o + 5], "little", signed=True)) & 0xFFFFFFFF
            if lo <= t < hi and (t % 16 == 0 or ILT[0] <= t < ILT[1]):
                sig["call" if text[o] == 0xE8 else "ilt" if ILT[0] <= a < ILT[1] else "jmp"].add(t)
        elif size >= 5:  # push/mov offset fn
            v = int.from_bytes(text[o + size - 4:o + size], "little")
            if ok(v):
                sig["imm"].add(v)
        if mnem == "ret" and ok(a + size):
            sig["after-ret"].add(a + size)
    for s in pe.sections:
        if s.Name.rstrip(b"\0") in (b".rdata", b".data", b"CONST"):
            d = s.get_data()
            for o in range(0, len(d) - 3, 4):
                v = int.from_bytes(d[o:o + 4], "little")
                if ok(v):
                    sig["data"].add(v)
    for line in open(ROOT / "tools/symbols/starts.txt"):
        line = line.split("#", 1)[0].strip()
        if line.startswith("-"):  # not a start, whatever the signals say
            wrong = int(line[1:], 16)
            ghidra.pop(wrong, None)
            for found in sig.values():
                found.discard(wrong)
        elif line:
            sig["extra"].add(int(line, 16))
    return ghidra, sig, hi


def ends(region, insns, addr, starts_set, gbytes, capped):
    """Lengths the function at addr could have, inside its region.

    Candidates: VC8 16-aligns functions with int3 padding, so a function ends
    where padding runs to the next 16-byte boundary, flush against a 16-aligned
    neighbour after ret/jmp, or after the int3 VC8 puts behind a call that never
    returns. At a ghidra start, a ret as the first instruction ends it wherever
    it is: nothing runs past it. In code an end must be an instruction boundary
    (a 0x90 or 0xcc inside an instruction is not padding); in a trailing data
    table any byte.
    The region's end counts only if a start is there (capped: it isn't).

    A candidate is then dropped if it can't be the whole function:
    - code before it branches or points into the cut-off rest of the region,
      except to a known start there (a tail jump to the next function);
    - at a ghidra start, the original's bytes after it up to ghidra's size
      (gbytes, read past the region if need be) aren't all padding
      (tools/match.py's rule).
    """
    n = len(region)

    def pads_to_boundary(e):
        stop = min(n, e + (-(addr + e) % 16))
        return e < stop and all(b in PAD for b in region[e:stop])

    body, data_at, _ = layout(insns, addr, n)
    cand = set()
    for i in body:
        e = i.off + i.size
        if e >= n:
            if e == n and not capped and i.mnem in ("ret", "jmp"):  # never padding: VC8 doesn't emit it
                cand.add(e)
            continue
        if i.mnem not in ("int3", "nop") and region[e] in PAD and pads_to_boundary(e):
            cand.add(e)
        if i.mnem in ("ret", "jmp") and (addr + e) % 16 == 0:
            cand.add(e)
        if i.mnem == "ret" and i.off == 0 and gbytes:  # an empty function
            cand.add(e)
        if i.mnem == "call" and region[e] == 0xCC:
            cand.add(e + 1)
    for e in range(data_at + 1, n + 1):  # trailing data table: byte level
        if region[e - 1] in PAD:
            continue
        if (e == n and not capped) or pads_to_boundary(e) or \
                (e < n and (addr + e) % 16 == 0 and (region[e] in PAD or addr + e in starts_set)):
            cand.add(e)

    # (offset of the referencing instruction, target) for references, short
    # jumps included, that stay inside the region and don't land on a known
    # start. Past the region they prove nothing: VC8 jumps into its neighbours.
    refs = [(i.off, v) for i in body for v in (i.imm and i.imm[1], i.disp and i.disp[1], i.short)
            if v and addr < v < addr + n and v not in starts_set]
    out = []
    for e in sorted(c for c in cand if 0 < c <= n):
        if gbytes and e < len(gbytes) and any(b not in PAD for b in gbytes[e:]):
            continue
        if any(off < e <= v - addr for off, v in refs):
            continue
        out.append(e)
    return out


def entry(code, insns, a, img, mark=0):
    """(hash, relocs, values) of a function of len(code) bytes at a."""
    r, v = operands(code, insns, a, img, mark)
    return digest(masked(code, set(r) | set(v))), r, v


def manifest_row(a, n, e):
    h, r, v = e
    return (f"{a:x}\t{n}\t{h}\t" + ",".join(f"{o:x}:{x:x}" for o, x in sorted(r.items())) + "\t"
            + ",".join(f"{o:x}:{x:x}" for o, x in sorted(v.items())) + "\n")


def header(what):
    return f"# {what}   what this is: docs/manifest.md; regenerate: tools/manifest.py generate\n"


def generate_manifest():
    import pefile
    if builds.build_of(match.EXE) != "steam":
        match.die(f"manifest.py generate: {match.EXE} is missing or not Steam's exe, which the manifest records")
    pe = pefile.PE(str(match.EXE), fast_load=True)
    base = pe.OPTIONAL_HEADER.ImageBase
    img = (base, base + pe.OPTIONAL_HEADER.SizeOfImage)
    ghidra, sig, text_hi = starts(pe, base)
    cut = sorted(set().union(*(sig[k] for k in CUTS)))
    every = set().union(*sig.values())
    rows = found = 0
    targets = set()  # addresses operands point at, for consts.tsv
    with open(MANIFEST, "w") as out:
        out.write(header("addr\tlen\thash\trelocs (off:target)\tvalues (off:value)"))
        for a in sorted(every):
            k = bisect.bisect_right(cut, a)
            nxt = cut[k] if k < len(cut) else text_hi
            cap = MAXLEN if a in ghidra else MAXLEN_WEAK
            region = pe.get_data(a - base, min(nxt - a, cap))
            capped = nxt - a > cap
            insns = decode(region, a)
            gbytes = pe.get_data(a - base, ghidra[a]) if a in ghidra else None
            ns = ends(region, insns, a, every, gbytes, capped)
            found += bool(ns)
            for n in ns:
                e = entry(region[:n], insns, a, img)
                targets.update(e[2].values())
                out.write(manifest_row(a, n, e))
                rows += 1
    print(f"manifest: {rows} entries for {found} of {len(every)} possible function starts -> {MANIFEST.relative_to(ROOT)}")
    consts = constants(pe, base, targets)
    with open(CONSTS, "w") as out:
        out.write(header("addr\tkind\thash"))
        out.writelines(f"{a:x}\t{kind}\t{h}\n" for (a, kind), h in consts.items())
    print(f"manifest: {len(consts)} constants -> {CONSTS.relative_to(ROOT)}")


def generate_gog(path):
    """What tools/manifest.py verify reads differently for GOG's exe: the same
    rows and constants, read through tools/gog.py's View of it. An operand that
    GOG's exe holds as another address than Steam's must be a relocation."""
    import pefile
    if builds.build_of(path) != "gog":
        match.die(f"manifest.py generate: {path} is not the GOG exe")
    pe = gog.View(pefile.PE(str(path), fast_load=True))
    base = pe.OPTIONAL_HEADER.ImageBase
    img = (base, base + pe.OPTIONAL_HEADER.SizeOfImage)
    man = load()
    lines, targets = [], set()
    for a, steam in sorted(man.items()):
        at = pe.gog(a)
        lengths = [pe.table.differ[a]] if a in pe.table.differ else sorted(steam)
        out = {}
        for n in lengths if at is not None else ():
            code = pe.get_data(a - base, n)
            if len(code) != n:
                continue
            h, r, v = entry(code, decode(code, a), a, img, gog.ONLY_GOG)
            targets.update(v.values())
            raw = pe.real.get_data(at - base, n)
            for o in [o for o in set(v) | set(gog.table_entries(raw, at)) if o not in r and raw[o:o + 4] != code[o:o + 4]]:
                v.pop(o, None)
                r[o] = int.from_bytes(code[o:o + 4], "little")
                h = digest(masked(code, set(r) | set(v)))
            out[n] = h, r, v
        if out == {n: gog_entry(e) for n, e in steam.items()}:
            continue
        for n, e in sorted(out.items()):
            if n in steam and set(e[2]) <= set(steam[n][2]) and e == gog_entry(steam[n], e[2]):
                lines.append(f"{a:x}\t{n}\t=\t" + ",".join(f"{o:x}" for o in sorted(e[2])) + "\n")
            else:
                lines.append(manifest_row(a, n, e))
        if not out:
            lines.append(f"{a:x}\t-\n")
    with open(MANIFEST_GOG, "w") as f:
        f.write(header("GOG's rows where they aren't manifest.tsv's with every value a relocation; "
                       "`=`: that row's, the values at these offsets staying numbers; `-`: no function there"))
        f.writelines(lines)
    steam, ours = read_consts("steam"), constants(pe, base, targets)
    diff = {k: h for k, h in ours.items() if steam.get(k) != h} | {k: "-" for k in steam.keys() - ours.keys()}
    with open(CONSTS_GOG, "w") as f:
        f.write(header("GOG's constants where they differ from consts.tsv's"))
        f.writelines(f"{a:x}\t{kind}\t{h}\n" for (a, kind), h in sorted(diff.items()))
    print(f"manifest: GOG differs in {len(lines)} entries and {len(diff)} constants "
          f"-> {MANIFEST_GOG.relative_to(ROOT)}, {CONSTS_GOG.relative_to(ROOT)}")


def constants(pe, base, targets):
    """{(address, kind): hash} of what read-only data operands point at, for reloccheck's float
    constants and string literals: the bytes themselves stay out of the repo.
    One line per (address, kind): 4/8 = that many bytes (float, double),
    s/w = a NUL-terminated (narrow/wide) string, terminator included."""
    secs = [(base + s.VirtualAddress, base + s.VirtualAddress + s.Misc_VirtualSize) for s in pe.sections
            if s.Name.rstrip(b"\0") in (b".rdata", b"CONST")]
    real = getattr(pe, "gog", lambda va: va)  # where a target is in pe's sections (a gog.View's are GOG's)
    out = {}
    for a in sorted(targets):
        at = real(a)
        hi = next((hi for lo, hi in secs if at is not None and lo <= at < hi), None)
        if hi is None:
            continue
        data = pe.get_data(a - base, min(hi - at, STRMAX))
        want = {"4": data[:4], "8": data[:8]}
        if (k := data.find(b"\0")) >= 0:
            want["s"] = data[:k + 1]
        for k in range(0, len(data) - 1, 2):
            if data[k:k + 2] == b"\0\0":
                want["w"] = data[:k + 2]
                break
        for kind, b in want.items():
            if len(b) >= (int(kind) if kind.isdigit() else 1):
                out[a, kind] = digest8(b)
    return out


# --- verify ----------------------------------------------------------------------
def parse_pairs(s):
    return {int(o, 16): int(x, 16) for o, x in (p.split(":") for p in s.split(",") if p)}


def rows(path):
    with open(path) as f:
        for line in f:
            if not line.startswith("#"):
                yield line.rstrip("\n").split("\t")


def gog_entry(e, keep=()):
    """A manifest.tsv entry as GOG's exe has it: all but the values at keep are
    other numbers there than Steam's, so they have to be symbols."""
    h, r, v = e
    return h, {**r, **{o: x for o, x in v.items() if o not in keep}}, {o: v[o] for o in keep}


def load(version="steam"):
    man = {}
    for a, n, h, r, v in rows(MANIFEST):
        man.setdefault(int(a, 16), {})[int(n)] = (h, parse_pairs(r), parse_pairs(v))
    if version != "gog":
        return man
    steam, seen = man, set()  # the first row for an address replaces what there was
    man = {a: {n: gog_entry(e) for n, e in es.items()} for a, es in steam.items()}
    for a, n, *rest in rows(MANIFEST_GOG):
        a = int(a, 16)
        if a not in seen:
            seen.add(a)
            man[a] = {}
        if n == "-":
            continue
        if rest[0] == "=":
            keep = [int(o, 16) for o in rest[1].split(",") if o]
            man[a][int(n)] = gog_entry(steam[a][int(n)], keep)
        else:
            h, r, v = rest
            man[a][int(n)] = (h, parse_pairs(r), parse_pairs(v))
    return {a: e for a, e in man.items() if e}


def read_consts(version):
    out = {}
    for path in (CONSTS, CONSTS_GOG)[:1 + (version == "gog")]:
        for a, kind, h in rows(path):
            out[int(a, 16), kind] = h
    return {k: h for k, h in out.items() if h != "-"}


def holes(placed):
    """[(start, end)] of the game's ranges that no function of placed, [(start,
    end)], has; the thunk table counts as had."""
    have = sorted([(reloccheck.ILT_LO, reloccheck.ILT_HI), *placed])
    out = []
    for lo, hi in progress.GAME:
        at = lo
        for start, end in have:
            if end <= at or start >= hi:
                continue
            if start > at:
                out.append((at, start))
            at = end
        if at < hi:
            out.append((at, hi))
    return out


def within(ranges, lo, hi):
    """Whether one of the sorted, disjoint ranges has all of [lo, hi)."""
    k = bisect.bisect_right(ranges, (lo, float("inf"))) - 1
    return k >= 0 and hi <= ranges[k][1]


class Recorded:
    """The original as the files under tools/symbols/ record it (reloccheck.Exe's
    counterpart for runs without the exe)."""

    unread = "don't match what tools/symbols/recorded.tsv records (a new or resized variable needs `make refresh`)"

    def __init__(self, man, version):
        self.man = man
        # the incremental-link thunks (5-byte jmp rel32): a row there may run on
        # over several of them, each recorded as a call/jump target at off+1
        self.text_end = max(man)  # the last function start: data lies after it
        self.thunks = {a + o - 1: t for a, es in man.items() if reloccheck.ILT_LO <= a < reloccheck.ILT_HI
                       for _, r, _ in es.values() for o, t in r.items()}
        self.consts = read_consts(version)
        self.built = gog.built if version == "gog" else lambda s: s
        self.zeros, self.padding, self.vars, self.slots, self.imports, self.rtti = [], [], {}, {}, {}, {}
        self.rdata = (0, 0)
        for kind, a, *rest in rows(DATA[version]):
            if kind == "t":
                self.rtti.setdefault(a, []).append(int(rest[0], 16))
                continue
            a = int(a, 16)
            if kind == "d":
                size, h, ptrs = rest
                self.vars[a, int(size, 16)] = h, parse_pairs(ptrs)
            elif kind == "p":
                self.slots[a] = int(rest[0], 16)
            elif kind == "s":
                self.consts[a, rest[0]] = rest[1]
            elif kind == "i":
                self.imports[a] = rest[0]
            elif kind == "r":
                self.rdata = a, int(rest[0], 16)
            else:
                {"z": self.zeros, "g": self.padding}[kind].append((a, int(rest[0], 16)))
        self.zeros.sort()
        self.padding.sort()

    def original(self, va, size, ours, slots):
        """The original's bytes at va if they can be told: zeros where it has
        only zeros, else ours with its pointers put in, if that hashes right."""
        if within(self.zeros, va, va + size):
            return bytearray(size)
        h, ptrs = self.vars.get((va, size), (None, {}))
        got = bytearray(ours)
        for o, t in ptrs.items():
            got[o:o + 4] = struct.pack("<I", t)
        return got if len(got) == size and digest(got) == h else None

    def pointer(self, content, off):
        return struct.unpack_from("<I", content, off)[0]

    def pointer_at(self, va):
        return self.slots.get(va)

    def string_at(self, v):
        lo, hi = self.rdata
        return "a string or constant in .rdata" if lo <= v < hi else None

    def gaps(self, placed):
        return [(lo, hi - lo) for lo, hi in holes(placed) if not within(self.padding, lo, hi)]

    def operand(self, addr, n, off, rel32):
        e = self.man.get(addr, {}).get(n)
        return e and e[1].get(off, e[2].get(off))  # a call/jump's target, or an operand's value

    def thunk(self, va):
        for _ in range(2):
            va = self.thunks.get(va, va)
        return va

    def in_code(self, va):
        return 0x400000 < va <= self.text_end

    def in_data(self, va):
        return va > self.text_end

    def holds(self, va, want, tag):
        h = self.consts.get((va, tag))
        if h is None:
            return "isn't data the original uses that way"
        return None if h == digest8(self.built(want)) else "hashes differently"


class Recording(reloccheck.Exe):
    """The exe, noting what a verify asks it that Recorded must answer."""

    def __init__(self, version):
        super().__init__()
        self.version = version
        self.known = read_consts(version)
        self.vars, self.slots, self.strings, self.padding = {}, {}, {}, []
        opt = self.pe.OPTIONAL_HEADER
        self.span = (opt.ImageBase, opt.ImageBase + opt.SizeOfImage)
        # .data's runs of zeros, the .bss at its end among them, at Steam's addresses
        start, size, _, raw = self.image.sections[".data"]
        runs = [(start + m.start(), start + m.end()) for m in re.finditer(rb"\0{16,}", raw)]
        if runs and runs[-1][1] == start + len(raw):
            runs[-1] = runs[-1][0], start + size
        else:
            runs.append((start + len(raw), start + size))
        steam = self.image.steam
        self.zeros = sorted((steam(a), steam(a) + b - a) for a, b in runs if steam(b - 1) - steam(a) == b - 1 - a)

    def original(self, va, size, ours, slots):
        got = super().original(va, size, ours, slots)
        if got is not None and not within(self.zeros, va, va + size):
            _, ptrs = self.vars.setdefault((va, size), (bytes(got), {}))
            lo, hi = self.span
            ptrs.update({o: self.pointer(got, o) for o in slots
                         if not (v := struct.unpack_from("<I", got, o)[0]) or lo <= v < hi})
        return got

    def pointer_at(self, va):
        got = super().pointer_at(va)
        if got is not None:
            self.slots[va] = got
        return got

    def holds(self, va, want, tag):
        why = super().holds(va, want, tag)
        if why is None and tag in "sw" and (va, tag) not in self.known:
            self.strings[va, tag] = digest8(self.image.built(want))
        return why

    def gaps(self, placed):
        out = match.uncovered(self.pe, self.base, placed, match.orig_sizes())
        self.padding = [(lo, hi) for lo, hi in holes(placed) if not any(a < hi and lo < a + n for a, n in out)]
        return out

    def write(self):
        start, size, _, _ = self.image.sections[".rdata"]
        out = [f"r\t{start:x}\t{start + size:x}\n"]  # Steam's addresses in both files
        out += [f"z\t{a:x}\t{b:x}\n" for a, b in self.zeros]
        out += [f"g\t{a:x}\t{b:x}\n" for a, b in self.padding]
        out += [f"i\t{a:x}\t{name}\n" for a, name in sorted(self.imports.items())]
        out += [f"t\t{name}\t{a:x}\n" for name, at in sorted(self.rtti.items()) for a in sorted(at)]
        out += [f"p\t{a:x}\t{t:x}\n" for a, t in sorted(self.slots.items())]
        out += [f"s\t{a:x}\t{tag}\t{h}\n" for (a, tag), h in sorted(self.strings.items())]
        for (va, n), (got, ptrs) in sorted(self.vars.items()):
            b = bytearray(got)
            for o, t in ptrs.items():
                b[o:o + 4] = struct.pack("<I", t)
            out.append(f"d\t{va:x}\t{n:x}\t{digest(b)}\t" + ",".join(f"{o:x}:{t:x}" for o, t in sorted(ptrs.items())) + "\n")
        with open(DATA[self.version], "w") as f:
            f.write(header("kind\taddr ..."))
            f.writelines(out)
        print(f"manifest: {len(self.vars)} variables, {len(self.slots)} vtable slots -> "
              f"{DATA[self.version].relative_to(ROOT)}")


def check(entries, code, relocs):
    """None if the candidate matches, else why not."""
    if not entries:
        return "no manifest entry at this address"
    e = entries.get(len(code))
    if not e:
        return f"{len(code)} B; the original's could be {' or '.join(map(str, sorted(entries)))} B"
    h, r, v = e
    c = set(relocs)
    if set(r) - c:
        return "the original calls/jumps out at " + ", ".join(f"+{o:#x}" for o in sorted(set(r) - c)) + "; yours doesn't"
    if c - set(r) - set(v):
        return "relocation where the original has none: " + ", ".join(f"+{o:#x}" for o in sorted(c - set(r) - set(v)))
    if digest(masked(code, set(r) | set(v))) != h:
        return "bytes differ"
    for o, x in sorted(v.items()):
        got = int.from_bytes(code[o:o + 4], "little")
        if o not in c and got != x:
            return f"operand at +{o:#x} is {got:#x}, the original's is {x:#x}"
    return None


# Source that CI compiles. File names reach a compiler command line, so keep
# them boring. Hand-written machine code (inline asm, _emit, naked functions,
# custom code sections) would "match" without being decompiled and would put
# the game's code into the repo, so it is refused here, not left to review.
SAFE_PATH = re.compile(r"[A-Za-z0-9_./-]+")
LOOSE = re.compile(r"//\s*(FUNCTION|STUB|SYNTHETIC):\s*" + match.MODULE + r"\s+0x([0-9a-fA-F]+)")  # = progress.py
FORBIDDEN = re.compile(r"\b(?:__asm|_asm|_emit|naked|code_seg|alloc_text|allocate)\b")
# Third-party code the game really was built from, asm and all. Pinned by
# content: an edit to one of these files is checked like any other file.
ALLOWED = {
    "src/lib/libvorbis/lib/os.h":  # libvorbis 1.2.0 vorbis_ftoi (x87 fistp)
        "1b83550e5e4f2f5ebe0cf5e2c2fa8a163b4b56710a59194bbb4f70e29422fafd",
}
# The game's own functions that were asm in its source. Each entry pins one
# function, from its // FUNCTION: line to the closing brace, so asm can neither
# grow nor sit in a stub, and adding one needs a maintainer (tools/ never merges
# itself). What an entry needs: docs/manifest.md, "Asm".
ASM = {
    0x005318c0:  # CpuDetectFeatures: pushfd/popfd, `shr edi, 0`, a flag stored twice
        "de9a2fe24b1292bbd52c21612a581521072da736dd7e7ad5037ed5df768b48f3",
    0x006f22c0:  # PCVecMtxTransformClipBlocks: SSE, saves esi/edi/ebx/ecx/edx inside the body
        "aa828eaac471142391ce8503691d1e95165a69db52af608231cbdaa39e11b39c",
}
NO_ASM = "a function C can't match stays a // STUB: in C (docs/manifest.md, \"Asm\")"


TRIGRAPH = {"??=": "#", "??/": "\\", "??'": "^", "??(": "[", "??)": "]", "??!": "|", "??<": "{", "??>": "}", "??-": "~"}
LINE_DIRECTIVE = re.compile(r"^\s*#\s*(?:line\b|\d)", re.M)


def as_compiled(text):
    """text after translation phases 1-2 (VC8 still does trigraphs), so a
    check can't be dodged with ??= or a backslash-newline."""
    text = re.sub(r"\?\?[=/'()!<>-]", lambda m: TRIGRAPH[m.group()], text)
    return re.sub(r"\\\r?\n", "", text)


def pinned_asm(text):
    """The functions in text that are the asm ASM pins."""
    return [f for va, digest in ASM.items()
            for f in re.findall(rf"^// FUNCTION: {match.MODULE} 0x{va:08x}\n.*?^}}$", text, re.M | re.S)
            if hashlib.sha256(f.encode()).hexdigest() == digest]


def lint(src, pins, found=None):
    """Why src's text is refused, or None. found: collects its dead branches
    for tools/unchecked.tsv instead of refusing those that aren't in pins."""
    rel = src.relative_to(ROOT).as_posix()
    if not SAFE_PATH.fullmatch(rel):
        return f"{rel}: file names may only use A-Z a-z 0-9 _ . / -"
    if ALLOWED.get(rel) == hashlib.sha256(src.read_bytes()).hexdigest():
        return None
    text = as_compiled(src.read_text(errors="replace"))
    # lint_expanded() trusts the preprocessor's idea of which file a line
    # came from; #line would let source claim to be a system header
    if LINE_DIRECTIVE.search(text):
        return f"{rel}: #line isn't allowed in src/"
    code = text
    for f in pinned_asm(text):
        code = code.replace(f, "\n" * f.count("\n"))
    for k, line in enumerate(code.splitlines(), 1):
        if FORBIDDEN.search(line.split("//", 1)[0]):
            return f"{rel}:{k}: inline asm, naked functions and custom code sections aren't allowed in src/; {NO_ASM}"
    bare = surface.uncommented(code)
    for k, line in enumerate(bare.split("\n"), 1):
        if why := surface.pragma(line):
            return f"{rel}:{k}: {why}"
    for k, pin, line in surface.pasted(bare):
        if found is not None:
            found.add(("pp", pin, rel, line))
        elif ("pp", pin) not in pins:
            return f"{rel}:{k}: a new token paste isn't allowed in src/ (tools/unchecked.tsv)"
    for k, pin, directive in surface.branches(bare, src.suffix == ".cpp"):
        if found is not None:
            found.add(("pp", pin, rel, directive))
        elif ("pp", pin) not in pins:
            return (f"{rel}:{k}: `#{directive}` is a branch neither the Steam nor the GOG build compiles; delete it "
                    "(tools/unchecked.tsv)")
    # tools/progress.py counts every annotation it sees, so each one must be
    # one this check compiles and verifies
    loose = sorted(int(a, 16) for _, a in LOOSE.findall(text))
    if loose and src.suffix not in (".c", ".cpp"):
        return f"{rel}: annotations go in the .c/.cpp that defines the function"
    if loose and loose != sorted(a for a, _ in match.annotations(src) + match.annotations(src, stubs=True)):
        return f"{rel}: an annotation isn't attached to a function (or a // SYNTHETIC: has no name)"
    # an address the manifest has no entry for is no function start it knows:
    # a // FUNCTION: there can't be verified, a // STUB: can never be promoted,
    # and tools/progress.py has no size for either
    unknown = [a for a in loose if a not in known_starts()]
    if unknown:
        return (f"{rel}: 0x{unknown[0]:08x} is not a function start in the manifest; fix the address, or "
                "add it to tools/symbols/starts.txt and regenerate (docs/manifest.md)")
    return None


_STARTS = None


def known_starts():
    global _STARTS
    if _STARTS is None:
        _STARTS = set(load())
    return _STARTS


def lint_expanded(src, pins, found=None):
    """After the preprocessor: every line comes from src/ or the toolchain's
    headers (nothing else on the machine gets read into a build log), and
    lint()'s code check holds for the src/ ones, so a macro can't paste a
    forbidden keyword together. The headers have asm of their own. What of src/
    then holds the checkout's path or the time has to be pinned or gone; found
    as in lint()."""
    norm = lambda p: os.path.realpath(p).lower() + "/"  # noqa: E731
    tools = tuple(norm(d) for d in (match.VC8, match.DXSDK, match.WINSDK6))
    root = norm(match.SRC)
    allowed = {norm(ROOT / k) for k in ALLOWED}  # lint() already pinned their content
    rel = src.relative_to(ROOT)
    # each asm line of a pinned function may come out of the preprocessor once
    pinned = Counter(line.strip() for f in pinned_asm(as_compiled(src.read_text(errors="replace")))
                     for line in f.splitlines() if FORBIDDEN.search(line))
    try:
        lines = match.preprocess(src)
    except LookupError as e:
        return f"{rel}: {e}"
    where = {}  # origin as cl spells it -> where it really is, normalized
    ours = []   # the text of src/ files
    for f, text in lines:
        if f not in where:
            p = match.on_disk(f) if f else None
            where[f] = norm(p) if p else None
        if where[f] is None:
            return f"{rel}: includes {f}, which can't be located"
        f = where[f]
        if f.startswith(tools) or f in allowed:
            continue
        if not f.startswith(root):
            return f"{rel}: includes {f[:-1]}, which is outside src/ and the toolchain"
        ours.append(text)
        if dated := surface.DATED.search(text):
            return f"{rel}: after macros: {dated[0]} may be the time of the build, which would differ from day to day"
        for line in text.splitlines() if FORBIDDEN.search(text) or "pragma" in text else ():
            code = re.sub(r'"(?:\\.|[^"\\])*"', '""', line)  # not inside string literals
            if why := surface.pragma(code):
                return f"{rel}: after macros: {why}"
            if FORBIDDEN.search(code):
                if pinned[line.strip()]:
                    pinned[line.strip()] -= 1
                    continue
                return f"{rel}: after macros, inline asm / naked / code sections: {line.strip()[:80]}; {NO_ASM}"
    for pin, statement in surface.path_uses("\n".join(ours), ROOT):
        if pin is None:
            return (f"{rel}: after macros: `{statement[:200]}` holds the checkout's path (__FILE__), which may only be "
                    "an argument of a function called by its plain name (docs/manifest.md)")
        if found is not None:
            found.add(("path", pin, rel.as_posix(), statement[:200]))
        elif ("path", pin) not in pins:
            return (f"{rel}: after macros: `{statement[:200]}` holds the checkout's path (__FILE__), so its code could "
                    "differ from machine to machine; a use not in tools/unchecked.tsv isn't allowed (docs/manifest.md)")
    return None


# Files whose matched functions are not one contiguous run of the exe, though
# the linker lays a translation unit out contiguously: the file name came from
# the Mac build and holds functions of several originals, or functions filed
# in the wrong place (measured by the first `make check` of this rule; the
# reason says how bad). Inlines and templates the linker folded away can land
# elsewhere too, and would be listed here with what they are. Each entry is
# debt: split the file, delete the entry (one that no longer interleaves with a
# file outside this table is an error, so the table only shrinks).
LAYOUT_EXEMPT = {
    "src/batman/aiconditions_unk.cpp":
        "323 matched functions in 3 runs of the exe with 219 functions of 2 other files between them",
    "src/batman/cnuconsole_unk.cpp":
        "56 matched functions in 2 runs of the exe with 6 functions of 1 other file between them",
    "src/batman/credits_unk.cpp":
        "23 matched functions in 2 runs of the exe with 55 functions of 1 other file between them",
    "src/batman/gizactions_unk.cpp":
        "44 matched functions in 2 runs of the exe with 17 functions of 1 other file between them",
    "src/batman/hub_unk.cpp":
        "54 matched functions in 2 runs of the exe with 5 functions of 1 other file between them",
    "src/batman/levels_unk.cpp":
        "135 matched functions in 10 runs of the exe with 2926 functions of 125 other files between them",
    "src/batman/nuwin32_unk.cpp":
        "21 matched functions in 2 runs of the exe with 13 functions of 1 other file between them",
    "src/batman/players_unk.cpp":
        "107 matched functions in 10 runs of the exe with 3357 functions of 136 other files between them",
    "src/batman/status_unk.cpp":
        "11 matched functions in 3 runs of the exe with 8 functions of 2 other files between them",
    "src/batman/text_unk.cpp":
        "29 matched functions in 5 runs of the exe with 3093 functions of 139 other files between them",
    "src/batman/unk_00512530.cpp":
        "4 matched functions in 2 runs of the exe with 4 functions of 1 other file between them",
    "src/batman/unk_0053a4b0.cpp":
        "29 matched functions in 2 runs of the exe with 1 functions of 1 other file between them",
    "src/batman/unk_005a63c0.cpp":
        "18 matched functions in 2 runs of the exe with 5 functions of 1 other file between them",
    "src/batman/unk_0067a810.cpp":
        "7 matched functions in 2 runs of the exe with 1 functions of 1 other file between them",
    "src/gameapi/area_unk.cpp":
        "24 matched functions in 3 runs of the exe with 24 functions of 3 other files between them",
    "src/gameapi/cutscene/gcutscn.cpp":
        "36 matched functions in 2 runs of the exe with 16 functions of 1 other file between them",
    "src/gameapi/doors_unk.cpp":
        "42 matched functions in 3 runs of the exe with 3 functions of 1 other file between them",
    "src/gameapi/gamemessages_unk.cpp":
        "17 matched functions in 2 runs of the exe with 26 functions of 2 other files between them",
    "src/gameapi/gameobjects_unk.cpp":
        "9 matched functions in 5 runs of the exe with 85 functions of 4 other files between them",
    "src/gameapi/gamepads_unk.cpp":
        "54 matched functions in 7 runs of the exe with 100 functions of 8 other files between them",
    "src/gameapi/gizturret_unk.cpp":
        "39 matched functions in 2 runs of the exe with 22 functions of 2 other files between them",
    "src/gameapi/lighting_unk.cpp":
        "45 matched functions in 6 runs of the exe with 25 functions of 5 other files between them",
    "src/gameapi/playeritems_unk.cpp":
        "81 matched functions in 6 runs of the exe with 969 functions of 36 other files between them",
    "src/gameapi/ripples_unk.cpp":
        "21 matched functions in 2 runs of the exe with 11 functions of 1 other file between them",
    "src/gameapi/sfx_unk.cpp":
        "37 matched functions in 7 runs of the exe with 3059 functions of 138 other files between them",
    "src/gameapi/unk_005dfa40.cpp":
        "4 matched functions in 2 runs of the exe with 4 functions of 1 other file between them",
    "src/gameapi/unk_0062d7c0.cpp":
        "4 matched functions in 2 runs of the exe with 7 functions of 1 other file between them",
    "src/gameapi/unk_006334f0.cpp":
        "30 matched functions in 2 runs of the exe with 17 functions of 4 other files between them",
    "src/nu2api/nu3d/nuanim_gen.cpp":
        "41 matched functions in 3 runs of the exe with 295 functions of 11 other files between them",
    "src/nu2api/nu3d/numtl_unk.cpp":
        "27 matched functions in 3 runs of the exe with 553 functions of 19 other files between them",
    "src/nu2api/nu3d/nuprocesscolourfilter_gen.cpp":
        "6 matched functions in 2 runs of the exe with 352 functions of 13 other files between them",
    "src/nu2api/nu3d/unk_0069c890.cpp":
        "4 matched functions in 2 runs of the exe with 6 functions of 1 other file between them",
    "src/nu2api/nu3d/unk_007040c0.cpp":
        "23 matched functions in 2 runs of the exe with 327 functions of 12 other files between them",
    "src/nu2api/nucore/implode_unk.cpp":
        "27 matched functions in 5 runs of the exe with 163 functions of 5 other files between them",
    "src/nu2api/nucore/nucmdline_unk.cpp":
        "13 matched functions in 3 runs of the exe with 238 functions of 7 other files between them",
    "src/nu2api/nucore/nuerror_unk.cpp":
        "20 matched functions in 2 runs of the exe with 6 functions of 1 other file between them",
    "src/nu2api/nucore/numemblk_gen.cpp":
        "8 matched functions in 2 runs of the exe with 230 functions of 8 other files between them",
    "src/nu2api/nucore/nupad_gen.cpp":
        "318 matched functions in 18 runs of the exe with 138 functions of 13 other files between them",
    "src/nu2api/nucore/pc/nufile_pc.cpp":
        "22 matched functions in 2 runs of the exe with 7 functions of 1 other file between them",
    "src/nu2api/nufile/nufpar_com_unk.cpp":
        "10 matched functions in 2 runs of the exe with 90 functions of 2 other files between them",
    "src/nu2api/nufile/nufpar_unk.cpp":
        "6 matched functions in 3 runs of the exe with 83 functions of 5 other files between them",
    "src/nu2api/numath/nuvec_unk.cpp":
        "205 matched functions in 2 runs of the exe with 1 functions of 1 other file between them",
    "src/nu2api/nuportal_unk.cpp":
        "36 matched functions in 3 runs of the exe with 328 functions of 12 other files between them"
        " (its statics VisibilityAbsoluteFour 0x6fd3a0 and VisibilityTransformFour 0x6fd880 sit among"
        " numainfilter's helpers; they only take the original's register convention beside their callers)",
    "src/nu2api/nusound/nusound3_include_unk.cpp":
        "15 matched functions in 2 runs of the exe with 12 functions of 4 other files between them",
}


def layout_violations(placed):
    """[(file, other, [functions of file inside other's range], [functions of
    other inside file's range])] for files whose address ranges overlap.
    placed: {file: [(start, end, name)]}. An overlap always puts a start of
    one file inside the other's range, i.e. a function between its functions."""
    rng = {f: (min(a for a, _, _ in fs), max(e for _, e, _ in fs)) for f, fs in placed.items() if fs}
    order = sorted(rng, key=rng.get)
    out = []
    for i, f in enumerate(order):
        for g in order[i + 1:]:
            if rng[g][0] >= rng[f][1]:
                break
            inside = lambda x, y: [(a, n) for a, _, n in placed[x] if rng[y][0] <= a < rng[y][1]]  # noqa: E731
            out.append((f, g, inside(f, g), inside(g, f)))
    return out


def verify_layout(placed, complete):
    """Problems with where the matched functions of each file sit. complete:
    every // FUNCTION is in placed, so a missing overlap means there is none."""
    live = {f: fs for f, fs in placed.items() if f not in LAYOUT_EXEMPT}
    probs = []
    for f, g, fin, gin in layout_violations(live):
        show = lambda xs: ", ".join(f"{n} {a:#x}" for a, n in xs[:3]) + (f" (+{len(xs) - 3})" if len(xs) > 3 else "")  # noqa: E731
        probs.append(f"{f} and {g} interleave: " + "; ".join(
            m for m in (fin and f"{f}'s {show(fin)} lie in {g}'s range", gin and f"{g}'s {show(gin)} lie in {f}'s range") if m))
    for f, why in LAYOUT_EXEMPT.items():
        if complete and f in placed and not any(f in (a, b) for a, b, _, _ in layout_violations(
                {k: v for k, v in placed.items() if k == f or k not in LAYOUT_EXEMPT})):
            probs.append(f"{f} no longer interleaves with another file: delete its LAYOUT_EXEMPT entry")
    return probs


def duplicate_addresses(srcs):
    """Addresses that carry more than one annotation, with every place."""
    at = {}
    for src in srcs:
        rel = src.relative_to(ROOT).as_posix()
        for n, line in enumerate(src.read_text(errors="replace").splitlines(), 1):
            for _, a in LOOSE.findall(line):
                at.setdefault(int(a, 16), []).append(f"{rel}:{n}")
    return [f"0x{a:08x} is annotated more than once: {' and '.join(p)}" for a, p in at.items() if len(p) > 1]


# A brain/fn note written while its function was a stub says what blocks it.
# Once the function matches the note has to say so, or the next reader works
# from blockers that are gone.
SAYS_MATCHED = re.compile(r"\[confirmed\][^\n]*\bmatch(?:ed|es)\b", re.I)


def stale_notes(matched):
    """(note, why) for each brain/fn note of a matched address that doesn't say so."""
    for note in sorted((ROOT / "brain/fn").glob("*.md")):
        try:
            addr = int(note.stem, 16)
        except ValueError:
            continue
        if addr in matched and not SAYS_MATCHED.search(note.read_text(errors="replace")):
            rel = note.relative_to(ROOT)
            yield rel, (f"{rel}: {addr:#010x} is matched now. Delete the note, or cut what no longer "
                        "holds and add a line `- [confirmed] matched: <what did it>`")


def verify(argv, orig=None, found=None):
    """The problems with src/ as match.VERSION's build. orig: a Recording to
    fill, else what was recorded. found: collects what tools/unchecked.tsv has
    to pin instead of refusing what it doesn't."""
    stubs = "-s" in argv
    files = {Path(a).resolve() for a in argv if a.endswith((".c", ".cpp"))}
    version = match.VERSION
    man = load(version)
    orig = orig or Recorded(man, version)
    pins = surface.pins()
    good = bad = other = stub_good = stub_bad = 0  # bad: functions; other: LINT, DUP, LAYOUT
    fails = []
    # all of src/, or the files asked for and every header they could include
    every = [p for p in sorted(match.SRC.rglob("*"))
             if not files or p.suffix not in (".c", ".cpp") or p.resolve() in files]
    for src in every:  # lint first, headers included: they get compiled too
        # a symlink could pull any file on the machine into a build log
        why = surface.stray(src) or (lint(src, pins, found) if src.is_file() else None)
        if why:
            other += 1
            fails.append((0, "-", src.relative_to(ROOT), why))
            print(f"LINT  {why}")
    for why in () if files else filter(None, map(surface.stray, sorted((ROOT / "brain").rglob("*")))):
        other += 1
        fails.append((0, "-", "brain", why))
        print(f"LINT  {why}")
    complete = not other  # every file in src/ gets compiled
    srcs = [] if other else [p for p in every if p.suffix in (".c", ".cpp")]  # never compile a refused tree
    placed = {}  # file -> [(start, end, name)] of the matched functions
    built = []   # (TU, [(addr, name)] that matched): relocation targets are checked once every TU exists
    todo = []
    for src in srcs:
        if files and src.resolve() not in files:
            continue
        ann = [(a, n, False) for a, n in match.annotations(src)]
        unmatched = match.annotations(src, stubs=True)
        if unmatched:  # tools/hybrid.py would run them, compared with nothing
            other += 1
            why = (f"{src.relative_to(ROOT)}: // STUB: isn't allowed ("
                   + ", ".join(f"{a:#010x}" for a, _ in unmatched) + "): what CI merges has to match")
            fails.append((0, "-", src.relative_to(ROOT), why))
            print(f"LINT  {why}")
        if stubs:
            ann += [(a, n, True) for a, n in unmatched]
        todo.append((src, ann))  # one without annotations is compiled too
    for rel, why in stale_notes({a for _, ann in todo for a, _, is_stub in ann if not is_stub}):
        other += 1
        fails.append((0, "-", rel, why))
        print(f"LINT  {why}")
    with ThreadPoolExecutor(os.cpu_count()) as ex:
        refused = dict(zip((src for src, _ in todo), ex.map(lambda t: lint_expanded(t[0], pins, found), todo)))
    match.compile_all([src for src, _ in todo if not refused[src]])  # never compile a refused file
    tus = {src: reloccheck.TU(src, match.compile_tu(src)) for src, _ in todo if not refused[src]}
    reloccheck.demangle_all(tus.values())
    for src, ann in todo:
        rel = src.relative_to(ROOT)
        why = refused[src]
        if why:
            other += 1
            complete = False
            fails.append((0, "-", rel, why))
            print(f"LINT  {why}")
            continue
        tu = tus[src]
        objf = match.functions_in_obj(tu.obj)
        ok = []
        for addr, name, is_stub in ann:
            try:
                (code, relocs), _ = match.find(objf, name, match.SIG.get((src, addr)))
                why = check(man.get(addr), code, relocs)
            except LookupError as e:
                why = str(e)
            if is_stub:
                stub_good += why is None
                stub_bad += why is not None
                if why is None:
                    print(f"STUB-MATCH {addr:08x} {name} (change // STUB: to // FUNCTION:)   [{rel}]")
                continue
            if why is None:
                good += 1
                ok.append((addr, name))
                placed.setdefault(rel.as_posix(), []).append((addr, addr + len(code), name))
            else:
                bad += 1
                fails.append((addr, name, rel, why))
                print(f"DIFF  {addr:08x} {name}: {why}   [{rel}]")
        built.append((tu, ok))
    # Whole-tree checks: they need every file built (a missing one could make a
    # callee resolve to a namesake), not every function matching.
    if not files and complete:
        for why in duplicate_addresses(srcs):
            other += 1
            fails.append((0, "-", "duplicate", why))
            print(f"DUP  {why}")
        for why in verify_layout(placed, not bad):
            other += 1
            fails.append((0, "-", "layout", why))
            print(f"LAYOUT  {why}")
        ck = reloccheck.Checker([tu for tu, _ in built], orig)
        for tu, ok in built:
            for addr, name in ok:
                for off, msg in ck.check(tu, addr, name, False):
                    good -= 1
                    bad += 1
                    rel = tu.src.relative_to(ROOT)
                    fails.append((addr, name, rel, f"relocation at +{off:#x}: {msg}"))
                    print(f"DIFF  {addr:08x} {name}: relocation at +{off:#x}: {msg}   [{rel}]")
                    break
        wrong = {f[0] for f in fails}
        for tu, addr, name, off, msg in ck.consistency():
            if addr not in wrong:  # one line per function, as above
                wrong.add(addr)
                rel = tu.src.relative_to(ROOT)
                why = msg if off is None else f"relocation at +{off:#x}: {msg}"
                if msg.startswith("variable "):  # twice()'s data: no function to mark down
                    other += 1
                    fails.append((addr, name, rel, why))
                    print(f"DUP  {why}   [{rel}]")
                    continue
                good -= 1
                bad += 1
                fails.append((addr, name, rel, why))
                print(f"DIFF  {addr:08x} {name}: {why}   [{rel}]")
        for tu, va, name, _, msg in ck.vtables():
            other += 1
            fails.append((va, name, tu.src.relative_to(ROOT), msg))
            print(f"VTABLE  {msg}   [{tu.src.relative_to(ROOT).as_posix()}]")
        for a, n in orig.gaps([(start, end) for fs in placed.values() for start, end, _ in fs]):
            other += 1
            fails.append((a, "-", "gap", f"{n} B of game code that no matched function has"))
            print(f"GAP   {a:08x} {n:5d} B  no matched function has this code")
        for t, (tu, at, name, _) in sorted(ck.files.items()):
            pin = f"{version}:{t:x}"  # the address: only the original's own __FILE__ operands may be one
            rel = tu.src.relative_to(ROOT).as_posix()
            if found is not None:
                found.add(("file", pin, rel, name))
            elif ("file", pin) not in pins:
                other += 1
                why = (f"__FILE__ is passed where the original has {t:#x}, which isn't known to be a __FILE__ "
                       "(tools/unchecked.tsv)")
                fails.append((at, name, rel, why))
                print(f"LINT  {rel}: {name}: {why}")
        for (raw, t), (tu, at, name, off) in sorted(ck.loose.items(), key=lambda i: i[0]):
            pin = f"{version}:{t:x}:{surface.stable(raw)}"
            rel = tu.src.relative_to(ROOT).as_posix()
            if found is not None:
                found.add(("ref", pin, rel, tu.dem.get(raw, tu.dem.get(raw.split()[0], raw))))
            elif ("ref", pin) not in pins:
                other += 1
                shown = tu.dem.get(raw, tu.dem.get(raw.split()[0], raw))
                why = (f"+{off:#x}: the original has {f'{t:#x}' if t else 'nothing known'} here; no annotation says "
                       f"that is {shown}, and it is no pair of tools/unchecked.tsv")
                fails.append((at, name, rel, why))
                print(f"LINT  {rel}: {name}: {why}")
        try:
            for src in surface.moved([tu for tu, _ in built]):
                other += 1
                why = "compiles differently from another directory: __FILE__ may only be passed on as it is"
                fails.append((0, "-", src.relative_to(ROOT), why))
                print(f"LINT  {src.relative_to(ROOT).as_posix()}: {why}")
        except LookupError as e:
            other += 1
            fails.append((0, "-", "__FILE__", str(e)))
            print(f"LINT  {e}")
        same, links = set(), {}
        for tu, _ in built:
            annotated = {m for _, _, m in tu.mangled()}
            same.update(pin for s, pin in surface.functions(tu) if s.name in annotated)
            for raw in surface.defined(tu):
                links.setdefault(raw, []).append(tu.src.relative_to(ROOT).as_posix())
        for raw, where in sorted(links.items()):
            if len(where) > 1 and not raw.startswith(reloccheck.COMPILER):
                pin = surface.digest(surface.stable(raw), sorted(where))
                if found is not None:
                    found.add(("dup", pin, " ".join(sorted(where)), raw))
                    continue
                if ("dup", pin) in pins:
                    continue
                other += 1
                why = f"{reloccheck.match.demangle([raw]).get(raw, raw)} is defined in {' and '.join(where)}"
                fails.append((0, "-", "duplicate", why))
                print(f"DUP  {why}")
        for tu, _ in built:  # last: the checks above say which variables were compared
            rel = tu.src.relative_to(ROOT).as_posix()
            bad_links, unseen = surface.unchecked(tu, {m for _, _, m in tu.mangled()}, ck.compared, same)
            why = [f"{rel}: {w}" for w in bad_links]
            if found is not None:
                found.update((kind, pin, rel, tu.dem.get(name, name)) for kind, pin, name in unseen)
            else:
                why += [f"{rel}: {tu.dem.get(name, name)}: " + {
                    "fn": "a function no // FUNCTION: covers, and no copy of one that is",
                    "data": "a variable with a value that no matched function refers to",
                    "eh": "what it does when something is thrown",
                    "sec": "a section the game's code has no need for"}[kind] + "; nothing compares it with the "
                    "original (tools/unchecked.tsv)" for kind, pin, name in unseen if (kind, pin) not in pins]
            for w in why:
                other += 1
                fails.append((0, "-", rel, w))
                print(f"LINT  {w}")
        s = ck.stats
        print(f"relocation targets: {s['checked']} symbol, {s['const']} constant, {s['string']} string checked; "
              f"{s['unverified']} unverified, {s['ambiguous']} ambiguous, {s['file']} __FILE__ skipped")
    line = f"{good} functions match the manifest, {bad} differ"
    if other:
        line += f", {other} lint/layout/duplicate problem(s)"
    if stubs:
        line += f"; stubs: {stub_good} match, {stub_bad} don't"
    print(line)
    summary = os.environ.get("GITHUB_STEP_SUMMARY")
    if summary:
        with open(summary, "a") as s:
            s.write(f"### {'✅' if not fails else '❌'} {line}\n\n")
            if fails:
                s.write("| address | function | file | why |\n|---|---|---|---|\n")
                for a, n, f, why in fails:
                    s.write(f"| `{a:08x}` | `{n}` | `{f}` | {why} |\n")
                s.write("\nSee the diff locally: `make match FUNC=0x...` (needs your exe).\n")
    return bad + other


def versions():
    for version in ("steam", "gog"):
        match.set_version(version)
        if version == "gog":
            print("\n== the GOG build (LB1_GOG), against GOG's exe ==", flush=True)
        yield version


def verify_both(argv):
    """verify() of each of versions() side by side: GOG's in a process of its
    own, whose output and job summary follow Steam's. The exit code."""
    summary = os.environ.get("GITHUB_STEP_SUMMARY")
    with tempfile.TemporaryDirectory() as tmp:
        out, notes = Path(tmp, "out"), Path(tmp, "summary")
        env = {**os.environ, **({"GITHUB_STEP_SUMMARY": str(notes)} if summary else {})}
        with open(out, "w") as f:
            other = subprocess.Popen([sys.executable, __file__, "verify", "--gog", *argv], stdout=f, env=env)
        try:
            problems = verify(argv)
            code = other.wait()
        finally:
            other.kill()  # nothing once it is done
        sys.stdout.write(out.read_text())
        if summary and notes.exists():
            with open(summary, "a") as s:
                s.write(notes.read_text())
    if code < 0:
        sys.exit(f"manifest: the GOG build's verify died of signal {-code}")
    return min(problems + code, 125)


def generate():
    generate_manifest()
    global _STARTS
    _STARTS = None
    path = builds.exe_for("gog")
    have_gog = builds.build_of(path) == "gog"
    if have_gog:
        generate_gog(path)
    else:
        print("manifest: WARNING: no GOG exe in orig/: manifest-gog.tsv, consts-gog.tsv and recorded-gog.tsv are left as "
              "they are; refresh with both exes before merging what they would change", file=sys.stderr)
    for version in versions():
        if version == "gog" and not have_gog:
            continue
        if version == "gog":
            match.EXE = path
        orig = Recording(version)
        if verify([], orig, found=set()):  # what's unpinned is verify's and `allow`'s business
            print(f"manifest: src/ has problems (above): {version}'s data may lack what they hide", file=sys.stderr)
        if not orig.vars:
            match.die(f"manifest.py generate: src/ didn't build, so {DATA[version].name} is left as it was")
        orig.imports, orig.rtti  # read them before writing
        orig.write()


def allow():
    found = set()
    for _ in versions():
        verify([], found=found)
    with open(surface.ALLOW, "w") as out:
        out.write("# kind\tdigest\tfile\tname   what src/ compiles that nothing compares with the original; "
                  "tools/surface.py, docs/manifest.md\n# regenerate: tools/manifest.py allow (never automatically: "
                  "a new line is a maintainer's word for it)\n")
        rows_ = {}
        for kind, pin, rel, name in sorted(found, key=lambda f: (f[0], f[2], f[3], f[1])):
            rows_.setdefault((kind, pin), f"{kind}\t{pin}\t{rel}\t{name}\n")
        out.writelines(rows_.values())
    print(f"manifest: {len(rows_)} entries -> {surface.ALLOW.relative_to(ROOT)}")


if __name__ == "__main__":
    match.set_version("steam")  # the manifest records Steam's exe, whichever one orig/ holds
    if sys.argv[1:] == ["generate"]:
        if builds.build_of(match.EXE) != "steam":
            match.EXE = builds.exe_for("steam")
        generate()
    elif sys.argv[1:] == ["allow"]:
        allow()
    elif sys.argv[1:2] == ["verify"] and not {a for a in sys.argv[2:] if a.startswith("-")} - {"-s", "--steam", "--gog"}:
        args = [a for a in sys.argv[2:] if a not in ("--steam", "--gog")]
        only = {a[2:] for a in sys.argv[2:]} & {"steam", "gog"}
        if len(only) == 1:
            sys.exit(min(sum(verify(args) for version in versions() if version in only), 125))
        sys.exit(verify_both(args))
    else:
        sys.exit(__doc__)
