#!/usr/bin/env python3
"""The GOG build of the game, read at Steam's addresses (docs/recon.md).

    tools/gog.py generate [STEAM.exe GOG.exe]    # needs both exes

src/ and tools/symbols/ keep Steam's addresses. tools/symbols/gog.tsv says
where each of them is in GOG's exe: runs of `first last distance`, GOG's
address being Steam's plus the distance. A function whose code differs has a
run of its own, as long as GOG's body, marked `function`. It holds addresses
only, no byte of either exe.

View stands in for pefile.PE of the GOG exe: it takes Steam addresses and
returns GOG's bytes with every address in an operand translated back to
Steam's, so the tools that compare src/ with the exe need no second set of
addresses. What only GOG has keeps its GOG address with the top bit set: it
equals no Steam address, so nothing unmapped passes for something else.
"""
import bisect, re, sys
from collections import Counter
from pathlib import Path
from types import SimpleNamespace

import pefile

sys.path.insert(0, str(Path(__file__).resolve().parent))
import builds  # noqa: E402
import match  # noqa: E402
import manifest  # noqa: E402
from reloccheck import ILT_HI, ILT_LO  # noqa: E402

TABLE = match.ROOT / "tools/symbols/gog.tsv"
ONLY_GOG = 0x80000000  # marks a GOG address nothing of Steam's corresponds to
PAD = b"\xcc\x90"


def u32(b, o):
    return int.from_bytes(b[o:o + 4], "little")


def table_entries(code, addr):
    """{offset: address} of the aligned dwords that point into the code itself,
    as a switch's jump table does. manifest.operands finds one table a function."""
    return {o: v for o in range(-addr % 4, len(code) - 3, 4) if addr <= (v := u32(code, o)) < addr + len(code)}


class Table:
    """gog.tsv: the two directions of the Steam <-> GOG address map."""

    def __init__(self, path=TABLE):
        self.sections, runs = [], []  # (name, va, virtual size, raw size), (first, last, distance, differs)
        self.aliases = {}  # {GOG address: Steam's}, for those no run gives
        for line in open(path):
            if line.startswith("#"):
                continue
            f = line.split()
            if f[0] == "alias":
                self.aliases[int(f[1], 16)] = int(f[2], 16)
            elif f[0] == "section":
                self.sections.append((f[1], *(int(x, 16) for x in f[2:5])))
            else:
                runs.append((int(f[0], 16), int(f[1], 16), int(f[2], 16), len(f) > 3))
        self.steam_runs = sorted(runs)
        self.gog_runs = sorted((a + d, b + d, -d, differs) for a, b, d, differs in runs)
        self.steam_firsts = [r[0] for r in self.steam_runs]
        self.gog_firsts = [r[0] for r in self.gog_runs]
        self.base = 0x400000
        self.end = max(va + size for _, va, size, _ in self.sections)
        # differing functions: {Steam address: bytes of GOG's body}
        self.differ = {a: b + 1 - a for a, b, _, differs in runs if differs}

    @staticmethod
    def _run(runs, firsts, va):
        k = bisect.bisect_right(firsts, va) - 1
        return runs[k] if k >= 0 and va <= runs[k][1] else None

    def gog(self, va):
        """Where Steam's va is in the GOG exe; None if it has no such place."""
        if va & ONLY_GOG:
            return va & ~ONLY_GOG
        r = self._run(self.steam_runs, self.steam_firsts, va)
        return va + r[2] if r else None

    def steam(self, va):
        """Steam's address for GOG's va. A value that is no address is itself."""
        if not self.base <= va < self.end:
            return va
        if va in self.aliases:
            return self.aliases[va]
        r = self._run(self.gog_runs, self.gog_firsts, va)
        return va + r[2] if r else va | ONLY_GOG

    def differs(self, va):
        """Whether Steam's va is in a function whose GOG code differs."""
        r = self._run(self.steam_runs, self.steam_firsts, va)
        return bool(r and r[3])


def built(string):
    """A source literal as GOG's build has it: its __FILE__ strings start where
    that build kept the source."""
    for ours, theirs in ((rb"c:\tt\legobatman1_clean\batman_resub2", rb"d:\projects"),
                         (rb"c:\TT\legobatman1_clean\Batman_Resub2", rb"d:\Projects")):
        string = string.replace(ours, theirs)
    return string


class View:
    """pefile.PE of the GOG exe, addressed as Steam's."""

    built = staticmethod(built)

    def __init__(self, pe):
        self.real = pe
        self.table = Table()
        self.OPTIONAL_HEADER = pe.OPTIONAL_HEADER
        self.base = pe.OPTIONAL_HEADER.ImageBase
        self.placed, self.annotated = self.table.gog, self.table.steam
        self.sections = [SimpleNamespace(Name=name.encode(), VirtualAddress=va - self.base,
                                         Misc_VirtualSize=size, SizeOfRawData=raw)
                         for name, va, size, raw in self.table.sections]
        name, va, size, _ = self.table.sections[0]
        assert name == ".text", "gog.tsv: the first section line is .text's"
        self.text = (va, va + size)
        self._sites = None  # see sites()

    def sites(self):
        """([GOG address], {GOG address: {(Steam's operand or None, may be rel32)}})
        of the operands in .text: the thunks', the manifest's, which hold wherever
        GOG's code is Steam's, and the decoded ones of the functions that differ.
        The manifest lists guesses too, so one address may have several."""
        if self._sites is None:
            found = {a + 1: {(None, True)} for a in range(ILT_LO, ILT_HI + 1, 5) if self.table.gog(a) == a}
            for a, lengths in manifest.load().items():
                for _, relocs, values in lengths.values():
                    for ops, rel in ((relocs, True), (values, False)):
                        for o, x in ops.items():
                            s = a + o
                            g = self.table.gog(s)
                            if g is not None and not self.table.differs(s):
                                found.setdefault(g, set()).add((x, rel))
            img = (self.base, self.table.end)
            for a, size in self.table.differ.items():
                g = self.table.gog(a)
                code = self.real.get_data(g - self.base, size)
                relocs, values = manifest.operands(code, manifest.decode(code, g), g, img)
                found.update({g + o: {(None, True)} for o in relocs})
                found.update({g + o: {(None, False)} for o in values})
            self._sites = sorted(found), found
        return self._sites

    def get_data(self, rva=0, length=None):
        va = self.base + rva
        g = self.table.gog(va)
        if g is None:
            return b""
        data = self.real.get_data(g - self.base, length)
        if not (self.text[0] <= va < self.text[1]):
            return data
        entries = table_entries(data, g)
        data = bytearray(data)
        order, found = self.sites()
        for k in range(bisect.bisect_left(order, g), bisect.bisect_right(order, g + len(data) - 4)):
            site = order[k]
            o = site - g
            v = u32(data, o)
            target = (site + 4 + v) & 0xffffffff
            for x, rel in found[site]:
                if x is None:
                    # a jump table's entry is an address, a call's or jump's operand a distance
                    if rel and not self.text[0] <= v < self.text[1]:
                        new = self.table.steam(target) - (va + o + 4)
                    else:
                        new = self.table.steam(v)
                # Steam's operand is what GOG's says, or this is not an operand
                elif rel and self.table.steam(target) == x:
                    new = x - (va + o + 4)
                elif self.table.steam(v) == x:
                    new = x
                else:
                    continue
                data[o:o + 4] = (new & 0xffffffff).to_bytes(4, "little")
                break
        for o, v in entries.items():
            data[o:o + 4] = self.table.steam(v).to_bytes(4, "little")
        return bytes(data)

    def parse_data_directories(self, *args, **kwargs):
        self.real.parse_data_directories(*args, **kwargs)
        self.DIRECTORY_ENTRY_IMPORT = [
            SimpleNamespace(dll=e.dll, imports=[
                SimpleNamespace(address=self.annotated(i.address), name=i.name, ordinal=i.ordinal) for i in e.imports])
            for e in getattr(self.real, "DIRECTORY_ENTRY_IMPORT", [])]


# --- generate --------------------------------------------------------------------
def anchors(pairs, lo, hi, stayed=True):
    """[(Steam, GOG)] in Steam order of what the pairs say about [lo, hi): for
    each address the GOG one seen most (with stayed=False, unless that is the
    same address), dropping those out of order."""
    best = [(x, min(c.items(), key=lambda kv: (-kv[1], kv[0]))[0]) for x, c in sorted(pairs.items()) if lo <= x < hi]
    if not stayed:
        best = [(x, y) for x, y in best if x != y]
    # longest run of rising GOG addresses: the linker keeps the order
    tails, at, back = [], [], []
    for i, (_, y) in enumerate(best):
        k = bisect.bisect_right(tails, y)
        back.append(at[k - 1] if k else None)
        if k == len(tails):
            tails.append(y)
            at.append(i)
        else:
            tails[k], at[k] = y, i
    out, i = [], at[-1] if at else None
    while i is not None:
        out.append(best[i])
        i = back[i]
    return out[::-1]


def generate(steam_exe, gog_exe):
    if builds.build_of(steam_exe) != "steam" or builds.build_of(gog_exe) != "gog":
        match.die(f"gog.py generate: {steam_exe} and {gog_exe} are not Steam's and GOG's exe")
    match.set_version("steam")  # orig_sizes: Steam's
    S, G = (pefile.PE(str(p), fast_load=True) for p in (steam_exe, gog_exe))
    base = S.OPTIONAL_HEADER.ImageBase
    img = (base, base + S.OPTIONAL_HEADER.SizeOfImage)
    secs = {pe: {s.Name.rstrip(b"\0").decode(): (base + s.VirtualAddress, s.Misc_VirtualSize,
                                                 s.SizeOfRawData, s.get_data()) for s in pe.sections}
            for pe in (S, G)}
    t0, tsize = secs[S][".text"][:2]
    stext, gtext = S.get_data(t0 - base, tsize), G.get_data(secs[G][".text"][0] - base, secs[G][".text"][1])
    assert secs[G][".text"][0] == t0

    sizes = {a: n for a, n in match.orig_sizes().items() if t0 <= a < t0 + tsize}

    # the incremental-link thunks, a `jmp` each: the same table in both builds
    thunks = [a for a in range(ILT_LO, ILT_HI + 1, 5) if stext[a - t0] == 0xE9]
    if any(gtext[a - t0] != 0xE9 for a in thunks):
        match.die("gog.py: GOG's thunk table is not laid out as Steam's")
    sizes.update(dict.fromkeys(thunks, 5))

    # The functions ghidra did not find that are annotated, or that these call:
    # the shortest length the manifest allows, as the longer ones may take in
    # what follows
    man = manifest.load()

    def add(a):
        if a in man and a not in sizes and t0 <= a < t0 + tsize:
            sizes[a] = min(man[a])
            work.append(a)

    work = list(sizes)
    for src in match.SRC.rglob("*"):
        if src.suffix in (".c", ".cpp", ".h"):
            for _, a in manifest.LOOSE.findall(src.read_text(errors="replace")):
                add(int(a, 16))
    info = {}  # Steam function: (size, {offset: target}, {offset: value})
    while work:
        a = work.pop()
        n = sizes[a]
        code = stext[a - t0:a - t0 + n]
        relocs, values = manifest.operands(code, manifest.decode(code, a), a, img)
        entries = table_entries(code, a)
        relocs.update(entries)
        info[a] = n, relocs, {o: v for o, v in values.items() if o not in entries}
        for x in relocs.values():
            if not a <= x < a + n:
                add(x)

    # where each function's bytes, operands aside, are within 512 B of its own address
    cands = {}
    for a, (n, relocs, values) in info.items():
        code, skip = stext[a - t0:a - t0 + n], set()
        for o in [*relocs, *values]:
            skip.update(range(o, o + 4))
        pattern = b"".join(b"." if k in skip else re.escape(code[k:k + 1]) for k in range(n))
        lo = max(a - 512 - t0, 0)
        cands[a] = [t0 + lo + m.start()
                    for m in re.compile(b"(?=" + pattern + b")", re.S).finditer(gtext[lo:a + 512 - t0 + n])
                    if m.start() <= a + 512 - t0 - lo]

    pairs = {}  # Steam address: Counter of the GOG addresses in the same operand
    called = set()  # those of them a call or jump names

    def pair(x, y):
        pairs.setdefault(x, Counter())[y] += 1

    def operands_of(a, g):
        _, relocs, values = info[a]
        for o, x in [*relocs.items(), *values.items()]:
            v = u32(gtext, g - t0 + o)
            sv = u32(stext, a - t0 + o)
            if sv == x:
                if v != x or img[0] <= x < img[1]:
                    pair(x, v)
            else:  # rel32
                pair(x, (g + o + 4 + v) & 0xffffffff)
                called.add(x)

    def addresses_apart(a, g):
        """Whether Steam's function and the bytes at g differ in addresses and
        call targets only: those behind a jump table are not decoded, so not
        masked above."""
        n = info[a][0]
        x, y, k = stext[a - t0:a - t0 + n], gtext[g - t0:g - t0 + n], 0
        while k < n:
            if x[k] == y[k]:
                k += 1
                continue
            for o in range(min(k, n - 4), max(k - 4, -1), -1):
                if (img[0] <= u32(x, o) < img[1] and img[0] <= u32(y, o) < img[1]
                        or o and x[o - 1] == y[o - 1] and x[o - 1] in (0xE8, 0xE9)):
                    k = o + 4
                    break
            else:
                return False
        return True

    # Functions that are at one place only; then those at several, by who
    # refers to them, and failing that by the functions around them
    placed = {}

    def place(found):
        placed.update(found)
        for a, g in found.items():
            operands_of(a, g)

    cands.update({a: [a] for a in thunks})
    place({a: c[0] for a, c in cands.items() if len(c) == 1})
    order = sorted(info)
    while True:
        found = {a: g for a, c in cands.items() if a not in placed and a in pairs
                 for g, _ in pairs[a].most_common(1) if g in c}
        if not found:
            known = sorted(placed)
            for a, c in cands.items():
                if a in placed:
                    continue
                k = bisect.bisect_left(known, a)
                for near in known[max(k - 1, 0):k + 1]:
                    g = a + placed[near] - near
                    if g in c or not c and addresses_apart(a, g):
                        found[a] = g
                        break
        if not found:
            break
        place(found)

    # Data: between the addresses operands name, the bytes say how far a
    # distance holds; pointers in the data name more addresses, so go again
    def distance_runs(known, lo, end, content, other, at):
        """[first, last, distance, False] of the section [lo, end), from the
        (Steam, GOG) addresses known there."""
        def same_byte(x, d):
            o, p = x - lo, x + d - at
            if not (0 <= o < len(content) and 0 <= p < len(other)):
                return False
            if content[o] == other[p]:
                return True
            o4, p4 = o & ~3, p - (o & 3)
            return img[0] <= u32(content, o4) < img[1] and 0 <= p4 <= len(other) - 4 and img[0] <= u32(other, p4) < img[1]

        out = []
        for x, y in known:
            d = y - x
            if out and out[-1][2] == d:
                out[-1][1] = x
                continue
            if out:  # where does the distance change, between the last anchor and this one?
                prev, pd = out[-1][1], out[-1][2]
                k = prev
                while k + 1 < x and same_byte(k + 1, pd):
                    k += 1
                j = x
                while j - 1 > prev and same_byte(j - 1, d):
                    j -= 1
                out[-1][1] = min(k, j - 1)
                first = max(j, k + 1)
            else:
                first = x
                while first - 1 >= lo and same_byte(first - 1, d):
                    first -= 1
            out.append([first, x, d, False])
        if out:
            k = out[-1][1]
            while k + 1 < end and same_byte(k + 1, out[-1][2]):
                k += 1
            out[-1][1] = k
        return out

    def locate(table, x):
        k = bisect.bisect_right(table, x, key=lambda r: r[0]) - 1
        return x + table[k][2] if k >= 0 and x <= table[k][1] else None

    def carve(table, x, y, n):
        """The table with Steam's [x, x + n) at GOG's y, and nothing else at either."""
        out = [[x, x + n - 1, y - x, False]]
        for first, last, d, differs in table:
            left = [(first, last)]
            for lo in (x, y - d):
                left = [p for a, b in left for p in ((a, min(b, lo - 1)), (max(a, lo + n), b)) if p[0] <= p[1]]
            out.extend([a, b, d, differs] for a, b in left)
        return sorted(out)

    rlo, rsize, _, rbytes = secs[S][".rdata"]
    glo, _, _, gbytes = secs[G][".rdata"]
    dlo, dsize, _, dbytes = secs[S][".data"]
    gdlo, _, _, gdbytes = secs[G][".data"]
    moved = gdlo - dlo  # .data and everything behind it moved this far, but for a few objects

    def data_runs():
        # in .rdata an address may well have stayed, but where the bytes there
        # are not the same it is a number that only looks like one
        named = {x: c for x, c in pairs.items() if rlo <= x < rlo + rsize
                 and (c.most_common(1)[0][0] != x or rbytes[x - rlo:x - rlo + 4] == gbytes[x - glo:x - glo + 4])}
        ro = distance_runs(anchors(named, rlo, rlo + rsize), rlo, rlo + rsize, rbytes, gbytes, glo)
        # a constant the linker put somewhere else entirely is a run of its own,
        # which ends before the next address anything else has in either build
        order = sorted(named)
        theirs = sorted({c.most_common(1)[0][0] for c in named.values()})
        for k, x in enumerate(order):
            y = named[x].most_common(1)[0][0]
            if y == x or locate(ro, x) == y:
                continue
            j = bisect.bisect_right(theirs, y)
            end = order[k + 1] if k + 1 < len(order) else rlo + rsize
            end = min(end - x, theirs[j] - y if j < len(theirs) else rlo + rsize - x)
            n = 0
            while n < end and 0 <= y + n - glo < len(gbytes) and rbytes[x + n - rlo] == gbytes[y + n - glo]:
                n += 1
            if n:
                ro = carve(ro, x, y, n)
        # in .data an address that stayed is a number that only looks like one
        rw = distance_runs(anchors(pairs, dlo, dlo + dsize, stayed=False), dlo, dlo + dsize, dbytes, gdbytes, gdlo)
        if not rw or rw[0][2] != moved or rw[-1][2] != moved:
            match.die("gog.py: .data does not start and end as far as the section moved")
        rw[0][0], rw[-1][1] = dlo, dlo + dsize - 1
        return ro, rw

    ro, rw = data_runs()
    for _ in range(4):
        for lo, content, other, at, table in ((rlo, rbytes, gbytes, glo, ro), (dlo, dbytes, gdbytes, gdlo, rw)):
            for o in range(0, len(content) - 3, 4):
                x = u32(content, o)
                if not img[0] <= x < img[1]:
                    continue
                g = locate(table, lo + o)
                if g is None or not 0 <= g - at <= len(other) - 4:
                    continue
                y = u32(other, g - at)
                if img[0] <= y < img[1] and (t0 <= x < t0 + tsize or rlo <= x < rlo + rsize) and abs(y - x) <= 0x2000:
                    pair(x, y)
        ro, rw = data_runs()

    # every address the code names in .data must be where the table says
    wrong = [x for x, c in pairs.items() if dlo <= x < dlo + dsize
             and c.most_common(1)[0][0] not in (x, locate(rw, x))]
    if wrong:
        match.die("gog.py: .data does not hold these where their neighbours are: " + ", ".join(
            f"{a:#x} -> {dict((hex(y), n) for y, n in pairs[a].items())}" for a in wrong[:8]))

    # the functions whose code differs are where their callers and vtables say
    differ = {a: pairs[a].most_common(1)[0][0] for a in order if a not in placed and not cands[a] and a in pairs}

    # One nothing refers to is where it is between its placed neighbours: the
    # bytes there split into as many functions as Steam has
    def split(s, end):
        out = []
        while True:
            while s < end and gtext[s - t0] == 0xCC:
                s += 1
            if s >= end:
                return out
            region = gtext[s - t0:end - t0]
            lengths = manifest.ends(region, manifest.decode(region, s), s, set(), None, False)
            if not lengths:
                return []
            out.append(s)
            s += lengths[0]

    for k, a in enumerate(order):
        if a in placed or a in differ:
            continue
        i = k
        while i and order[i - 1] not in placed:
            i -= 1
        j = k
        while j < len(order) and order[j] not in placed:
            j += 1
        if not i or j == len(order):
            break
        starts = split(placed[order[i - 1]] + info[order[i - 1]][0], placed[order[j]])
        if len(starts) == j - i:
            differ.update(zip(order[i:j], starts))
    lost = [a for a in order if a not in placed and a not in differ]
    if lost:
        match.die("gog.py: no place in GOG for " + ", ".join(f"{a:#x}" for a in lost))

    # a differing function's GOG body runs up to the next function's, padding aside
    gog_starts = sorted([*placed.values(), *differ.values()])
    gsize = {}
    for a, g in differ.items():
        k = bisect.bisect_right(gog_starts, g)
        end = gog_starts[k] if k < len(gog_starts) else t0 + len(gtext)
        gsize[a] = len(gtext[g - t0:end - t0].rstrip(PAD))

    runs = []  # [first, last, distance, differs]
    for a in order:
        if a in differ:
            runs.append([a, a + gsize[a] - 1, differ[a] - a, True])
            continue
        d = placed[a] - a
        last = a + info[a][0] - 1
        if runs and not runs[-1][3] and runs[-1][2] == d:
            runs[-1][1] = max(runs[-1][1], last)
        else:
            runs.append([a, last, d, False])

    # behind the last function, the exception handlers' funclets: as .data, by
    # what the code names; a word that stayed there is only a number
    end = max(r[1] for r in runs) + 1
    tail = distance_runs(anchors(pairs, end, t0 + tsize, stayed=False), end, t0 + tsize,
                         stext[end - t0:], gtext, t0)
    if not tail or tail[-1][2] != len(gtext) - len(stext):
        match.die("gog.py: .text does not end as far off as it is shorter")
    tail[-1][1] = t0 + tsize - 1
    runs += tail + ro + rw
    runs.append([dlo + dsize, img[1] - 1, moved, False])

    # What no run says: functions that nothing lists but something calls, and
    # constants GOG's linker did not fold, so that two of its copies are one in Steam
    back = sorted([a + d, b + d, -d] for a, b, d, _ in runs)
    aliases = {}
    for x, seen in pairs.items():
        for y in seen:
            if not (x in called and t0 <= x < t0 + tsize
                    or rlo <= x < rlo + rsize and rbytes[x - rlo:x - rlo + 4] == gbytes[y - glo:y - glo + 4]):
                continue
            own = locate(back, y)  # not where code names that one too
            if own != x and y != x and y not in pairs.get(own, ()):
                aliases[y] = x

    with open(TABLE, "w") as out:
        out.write("# where Steam's addresses are in GOG's exe: first last distance (hex); regenerate: "
                  "tools/gog.py generate\n")
        for name, (va, vsize, raw, _) in secs[S].items():
            out.write(f"section {name} {va:x} {vsize:x} {raw:x}\n")
        for a, b, d, differs in sorted(runs):
            out.write(f"{a:x} {b:x} {d:x}{' function' if differs else ''}\n")
        for y, x in sorted(aliases.items()):
            out.write(f"alias {y:x} {x:x}\n")
    print(f"gog: {len(placed)} functions placed, {len(differ)} differ ("
          + " ".join(f"{a:#x}" for a in differ) + f"); {len(runs)} runs -> {TABLE.relative_to(match.ROOT)}")


def main(argv):
    if not argv or argv[0] != "generate" or len(argv) not in (1, 3):
        print(__doc__)
        return 2
    exes = argv[1:] or [match.ROOT / "orig/LEGOBatman.exe", match.ROOT / "orig/LEGOBatmanGOG.exe"]
    generate(*map(Path, exes))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
