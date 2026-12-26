#!/usr/bin/env python3
"""How far src/ is from linking into the whole original file.

    tools/linkstat.py       maintainer (make refresh): needs the exe and VC8

Writes tools/symbols/link.tsv (what tools/progress.py shows on the site) and
tools/symbols/data.tsv (every global whose address in the original is known).
Of GOG's build (LB1_VERSION=gog) it writes tools/symbols/link-gog.tsv: src/
compiled with LB1_GOG against GOG's exe, at GOG's addresses, with the areas cut
by that file's own sections; no "sym" rows.

The file is cut into areas: PE headers, the parts of .text, .rdata and .data by
what they hold, .idata, .shr, CONST, the resources by type and the linker's
padding. An area's "done" bytes are those our objects produce identically at
the original's address: each data symbol a matched function, or data reached
from one, refers to, and each one with a // GLOBAL, compared byte for byte
(pointer slots must point where the original's do). Game code is counted by
tools/progress.py from src/ and is 0 here.

The "sym" rows are what a link from source still lacks: every symbol our
objects refer to, by whether one of them defines it, a library of the toolchain
does, the thing is there under another name or signature, or nothing has it.
"""
import bisect, re, struct, sys
from collections import Counter, defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import coff  # noqa: E402
import gog  # noqa: E402
import match  # noqa: E402
import pefile  # noqa: E402
import progress  # noqa: E402
import reloccheck  # noqa: E402

SYMBOLS = match.ROOT / "tools/symbols"
EXTERNAL = 2  # IMAGE_SYM_CLASS_EXTERNAL
EH_MAGIC = (0x19930520, 0x19930521, 0x19930522)
LITERAL = ("??_C@", "$SG", "__real@")  # an object always defines its own
STRING = re.compile(rb"[\t\n\r\x20-\x7e]{4,}\x00")


# --- the areas of the file ----------------------------------------------------
def claim(owner, start, end, area):
    """Give [start, end) of a section to area, where nothing has it yet."""
    for i in range(max(start, 0), min(end, len(owner))):
        if owner[i] is None:
            owner[i] = area


def by_content(img, name, known):
    """{area: [(va, va end)]} of a data section's raw bytes: the known ranges
    first, then exception tables, strings and pointers into .text; zeros belong
    to what precedes them."""
    start, _, _, raw = img.sections[name]
    text = img.sections[".text"]
    owner = [None] * len(raw)
    for va, n, area in known:
        claim(owner, va - start, va - start + n, area)
    words = [w for w, in struct.iter_unpack("<I", raw[:len(raw) & ~3])]
    for i, w in enumerate(words):
        if w not in EH_MAGIC or i + 7 > len(words):
            continue
        claim(owner, i * 4, i * 4 + (36 if w == EH_MAGIC[2] else 32), "eh")
        for count, table, size in ((words[i + 1], words[i + 2], 8), (words[i + 3], words[i + 4], 20),
                                   (words[i + 5], words[i + 6], 8)):
            if 0 < count < 4096 and start <= table < start + len(raw):
                claim(owner, table - start, table - start + count * size, "eh")
    for i, w in enumerate(words):
        if text[0] <= w < text[0] + text[1]:
            claim(owner, i * 4, i * 4 + 4, "functions")
    for m in STRING.finditer(raw):
        if m.start() % 4 == 0 or raw[m.start() - 1] == 0:
            claim(owner, m.start(), m.end(), "strings")
    areas, last = defaultdict(list), "other"
    for i, (a, b) in enumerate(zip(owner, raw)):
        a = a or (last if b == 0 else "other")
        last = a
        spans = areas[a]
        if spans and spans[-1][1] == start + i:
            spans[-1][1] = start + i + 1
        else:
            spans.append([start + i, start + i + 1])
    return areas


def areas(img, game_bytes, at):
    """[(section, area, size, [(va, va end)])] covering the whole file, in file
    order; .bss, which takes no room in the file, is last. at gives the exe's
    address for Steam's."""
    pe, out = img.pe, []
    out.append(("headers", "headers", pe.OPTIONAL_HEADER.SizeOfHeaders, []))

    start, size, rsize, _ = img.sections[".text"]
    thunks = reloccheck.ILT_HI - reloccheck.ILT_LO + 1  # and the int3 before them
    # between the game's two runs and after them (the last byte of the second is
    # translated, as its end is in no run of gog.tsv)
    libs = at(progress.GAME[1][0]) - at(progress.GAME[0][1]) + start + size - (at(progress.GAME[1][1] - 1) + 1)
    out.append((".text", "game", game_bytes, []))
    out.append((".text", "libraries", libs, []))
    out.append((".text", "thunks", thunks, []))
    out.append((".text", "padding", rsize - game_bytes - libs - thunks, []))

    d = pe.OPTIONAL_HEADER.DATA_DIRECTORY[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_DEBUG"]]
    known = [(img.base + d.VirtualAddress, d.Size, "debug")]
    known += [(img.base + e.struct.AddressOfRawData, e.struct.SizeOfData, "debug")
              for e in getattr(pe, "DIRECTORY_ENTRY_DEBUG", [])]
    for name, order in ((".rdata", ("strings", "functions", "eh", "debug", "other")),
                        (".data", ("strings", "functions", "eh", "other"))):
        _, size, rsize, raw = img.sections[name]
        found = by_content(img, name, known)
        for area in order:
            if found.get(area):
                out.append((name, area, sum(e - s for s, e in found[area]), found[area]))
        if rsize > len(raw):
            out.append((name, "padding", rsize - len(raw), []))

    for name in (".idata", ".shr", "CONST"):
        start, size, rsize, _ = img.sections[name]
        out.append((name, "all", size, [[start, start + size]]))
        out.append((name, "padding", rsize - size, []))

    kinds, spans = Counter(), defaultdict(list)
    for t in pe.DIRECTORY_ENTRY_RESOURCE.entries:
        kind = str(t.name) if t.name else pefile.RESOURCE_TYPE.get(t.id, str(t.id))
        for e in t.directory.entries:
            for leaf in e.directory.entries:
                va, n = img.base + leaf.data.struct.OffsetToData, leaf.data.struct.Size
                kinds[kind] += n
                spans[kind].append([va, va + n])
    rsize = img.sections[".rsrc"][2]
    for kind, n in kinds.most_common():
        out.append((".rsrc", kind, n, spans[kind]))
    out.append((".rsrc", "directory", rsize - sum(kinds.values()), []))

    total = sum(n for _, _, n, _ in out)
    if total != len(pe.__data__):
        sys.exit(f"linkstat: the areas add up to {total:,} bytes, the file has {len(pe.__data__):,}")
    start, size, rsize, raw = img.sections[".data"]
    out.append((".bss", "all", size - len(raw), [[start + len(raw), start + size]]))
    return out


# --- what our objects produce -------------------------------------------------
class Obj:
    """A TU's symbols by section, for extents."""

    def __init__(self, tu):
        self.tu = tu
        at = defaultdict(set)
        for s in tu.obj.symbols:
            if s.section_idx > 0 and not s.name.startswith("."):
                at[s.section_idx].add(s.value)
        self.at = {k: sorted(v) for k, v in at.items()}

    def extent(self, sym):
        """How many bytes the data symbol has."""
        if sym.section_idx == 0:                               # common: value is the size
            return sym.value
        if sym.name.startswith("__real@"):
            return (len(sym.name) - len("__real@")) // 2
        if sym.name.startswith(("??_C@", "$SG")):
            return len(reloccheck.literal(self.tu.secs, sym, 0))
        values = self.at.get(sym.section_idx, [])
        i = bisect.bisect_right(values, sym.value)
        end = values[i] if i < len(values) else len(self.tu.secs[sym.section_idx - 1].content)
        return end - sym.value


class Data:
    """Walks from matched functions and // GLOBALs to the data our objects hold."""

    def __init__(self, ck, orig, img):
        self.ck, self.orig, self.img = ck, orig, img
        self.done = []                          # [(va, va end)] we produce, the exe's own addresses
        self.where = defaultdict(set)           # external name -> {address the original has it}
        self.defined = {}                       # (name, address) -> (size, source file)
        self.seen, self.todo = set(), []

    def queue(self, o, sym, va):
        key = (o.tu.src, sym.section_idx, sym.value, sym.name, va)
        if key not in self.seen:
            self.seen.add(key)
            self.todo.append((o, sym, va))

    def refer(self, o, base, size, sec, start):
        """Follow the relocations in our bytes [start, start+size) of sec, which
        the original has at base. None where a pointer is not the original's."""
        followed = []
        for r in sec.relocations:
            off = r.address - start
            if not 0 <= off < size or r.type not in (coff.DIR32, coff.REL32) or r.symbol is None:
                continue
            got = self.img.read(base + off, 4)
            if len(got) < 4:
                return None
            sym, addend = r.symbol, struct.unpack_from("<i", sec.content, r.address)[0]
            if r.type == coff.REL32:
                target = self.img.steam((struct.unpack("<I", got)[0] + self.img.gog(base + off) + 4) & 0xffffffff)
            else:
                target = self.img.pointer(got, 0)
            target = (self.orig.thunk(target) - addend) & 0xffffffff
            if sym.section_idx > 0 and (sym.type != 32 or sym.name.startswith("__ehhandler$")):
                if sym.name.startswith(("??_C@", "$SG")):
                    # the pointer is right; the string's own bytes are judged by walk()
                    want = self.img.built(reloccheck.literal(o.tu.secs, sym, addend))
                    if self.img.read((target + addend) & 0xffffffff, len(want)) != want:
                        return None
                followed.append((sym, target))
                continue
            want = self.ck.resolve(o.tu, sym)
            if not isinstance(want, str) and want != target:
                return None
            if sym.section_idx == 0:
                followed.append((sym, target))
        return followed

    def follow(self, followed, o):
        for sym, va in followed:
            if sym.section_idx > 0:
                self.queue(o, sym, va)
            if sym.storage_class == EXTERNAL:
                self.where[sym.name].add(va)

    def walk(self):
        while self.todo:
            o, sym, va = self.todo.pop()
            size = o.extent(sym)
            at = self.img.gog(va)
            section = None if at is None else self.img.section_of(at)
            if size <= 0 or section is None:
                continue
            if not sym.name.startswith((".", "$", "__ehhandler$", *LITERAL)) and section != ".text":
                self.defined[(sym.name, va)] = (size, o.tu.src)
            if sym.section_idx == 0:
                if not any(self.img.read(va, size)):
                    self.done.append((at, at + size))
                continue
            sec = o.tu.secs[sym.section_idx - 1]
            ours = bytearray(sec.content[sym.value:sym.value + size])
            theirs = bytearray(self.img.read(va, size))
            for r in sec.relocations:
                off = r.address - sym.value
                if 0 <= off <= size - 4 and r.type in (coff.DIR32, coff.REL32):
                    ours[off:off + 4] = theirs[off:off + 4] = bytes(4)
            if ours != theirs:
                # alignment zeros up to the next symbol may be someone else's there
                n = len(ours.rstrip(b"\0")) + 1
                if ours[:n] != theirs[:n]:
                    continue
                size = n
            followed = self.refer(o, va, size, sec, sym.value)
            if followed is None:
                continue
            self.done.append((at, at + size))
            self.follow(followed, o)

    def run(self, objs):
        for o in objs:
            for addr, name in o.tu.ann:
                try:
                    fs = o.tu.symbol(addr, name)
                except LookupError:
                    continue
                sec = o.tu.secs[fs.section_idx - 1]
                followed = []
                for r in sec.relocations:
                    off = r.address - fs.value
                    if off < 0 or r.type not in (coff.DIR32, coff.REL32) or r.symbol is None:
                        continue
                    sym = r.symbol
                    if sym.section_idx == fs.section_idx:
                        continue
                    if sym.type == 32 and not sym.name.startswith("__ehhandler$"):
                        continue
                    target = self.orig.operand(addr, len(sec.content) - fs.value, off, r.type == coff.REL32)
                    addend = struct.unpack_from("<i", sec.content, r.address)[0]
                    followed.append((sym, (self.orig.thunk(target) - addend) & 0xffffffff))
                self.follow(followed, o)
        self.walk()
        # definitions nothing above reached: by // GLOBAL, or by the address
        # another object's references gave the name
        for o in objs:
            for sym in o.tu.obj.symbols:
                common = sym.section_idx == 0 and sym.value and sym.storage_class == EXTERNAL
                if not (common or sym.section_idx > 0) or sym.type == 32 or sym.name.startswith((".", "$")):
                    continue
                if sym.storage_class not in (EXTERNAL, coff.STATIC):
                    continue
                want = self.ck.resolve(o.tu, sym)
                vas = set() if isinstance(want, str) else {want}
                if sym.storage_class == EXTERNAL:
                    vas |= self.where.get(sym.name, set())
                for va in vas:
                    self.queue(o, sym, va)
        self.walk()


def overlap(spans, done):
    """Bytes of spans that lie in done (sorted, disjoint)."""
    n, starts = 0, [s for s, _ in done]
    for s, e in spans:
        i = max(bisect.bisect_right(starts, s) - 1, 0)
        while i < len(done) and done[i][0] < e:
            n += max(min(e, done[i][1]) - max(s, done[i][0]), 0)
            i += 1
    return n


def merged(spans):
    out = []
    for s, e in sorted(spans):
        if out and s <= out[-1][1]:
            out[-1][1] = max(out[-1][1], e)
        else:
            out.append([s, e])
    return out


# --- what a link would lack ---------------------------------------------------
def library_symbols():
    """Every symbol the toolchain's .lib files define: the first member of each
    archive is its index."""
    out = set()
    dirs = (match.VC8 / "LIB", match.WINSDK6 / "Lib", match.DXSDK / "Lib")
    for lib in sorted(p for d in dirs for p in d.glob("*") if p.suffix.lower() == ".lib"):
        with open(lib, "rb") as f:
            head = f.read(68)
            if head[:8] != b"!<arch>\n" or head[8:10] != b"/ ":
                continue
            body = f.read(int(head[56:66]))
        n = struct.unpack_from(">I", body)[0]
        out.update(s.decode("latin-1") for s in body[4 + 4 * n:].split(b"\0") if s)
    if not out:
        sys.exit(f"linkstat: no library symbols under {', '.join(map(str, dirs))}")
    return out


def symbols(objs, ck, data):
    """Counter of (function|data, ours|library|spelled|missing) over every
    symbol our objects refer to."""
    defined, refs = set(), {}
    for o in objs:
        for s in o.tu.obj.symbols:
            if s.storage_class == EXTERNAL and (s.section_idx > 0 or (s.section_idx == 0 and s.value)):
                defined.add(s.name)
        for sec in o.tu.secs:
            for r in sec.relocations:
                s = r.symbol
                if r.type in (coff.DIR32, coff.REL32) and s and s.storage_class == EXTERNAL:
                    refs.setdefault(s.name, (o, s))
    libs = library_symbols()
    # addresses we have something at, under whatever name
    have = {a for names in (ck.mangled, ck.stubs) for addrs in names.values() for a in addrs}
    have |= {va for _, va in data.defined}
    out = Counter()
    for name, (o, s) in refs.items():
        if name.startswith(LITERAL):
            continue
        kind = "function" if s.type == 32 else "data"
        if name in defined:
            status = "ours"
        elif name in libs or name.startswith("__imp__Bink"):
            status = "library"
        else:
            want = ck.resolve(o.tu, s)
            vas = data.where.get(name, set()) if isinstance(want, str) else {want}
            status = "spelled" if vas & have else "missing"
        out[(kind, status)] += 1
    return out


def walk():
    """(objects, checker, Data) of all of src/, compiled and compared with the exe."""
    if not match.EXE.exists():
        sys.exit(f"linkstat: {match.EXE} is missing")
    srcs = reloccheck.sources()
    match.compile_all(srcs)
    tus = []
    for src in srcs:
        obj, err = match.build(src)
        if err:
            print(f"linkstat: skipping {src.relative_to(match.ROOT)}, which doesn't compile", file=sys.stderr)
        else:
            tus.append(reloccheck.TU(src, obj))
    reloccheck.demangle_all(tus)
    orig = reloccheck.Exe()
    ck = reloccheck.Checker(tus, orig)
    objs = [Obj(tu) for tu in tus]
    data = Data(ck, orig, orig.image)
    data.run(objs)
    return objs, ck, data


def main():
    objs, ck, data = walk()
    img, done = reloccheck.Image(pefile.PE(str(match.EXE))), merged(data.done)
    is_gog = match.VERSION == "gog"

    funcs, lib, _, state = progress.load()
    game_bytes = progress.summary(funcs, lib, state)[0]
    if is_gog:  # a few of its functions are longer or shorter than Steam's
        game_bytes += sum(n - funcs[a][0] for a, n in gog.Table().differ.items() if a in funcs and a not in lib)
    rows = ["# how far src/ is from linking into the whole original file (tools/linkstat.py, make refresh)",
            "# bytes\tsection\tarea\tsize\tdone  (done: bytes our objects produce at the original's address)"]
    total = 0
    for section, area, size, spans in areas(img, game_bytes, data.img.gog):
        n = overlap(spans, done)
        total += n if section != ".bss" else 0
        rows.append(f"bytes\t{section}\t{area}\t{size}\t{n}")
    if is_gog:
        (SYMBOLS / "link-gog.tsv").write_text("\n".join(rows) + "\n")
        print(f"linkstat: {total:,} bytes of data produced in GOG's exe")
        return
    rows.append("# sym\tkind\tstatus\tcount  (symbols our objects refer to)")
    counts = symbols(objs, ck, data)
    rows += [f"sym\t{k}\t{s}\t{n}" for (k, s), n in sorted(counts.items())]
    (SYMBOLS / "link.tsv").write_text("\n".join(rows) + "\n")

    known = {}
    for name, vas in data.where.items():
        if not name.startswith(("$", "__ehhandler$", *LITERAL)):
            for va in vas:
                known[(name, va)] = (None, None)
    known.update(data.defined)
    lines = ["# globals whose address in the original is known: from a matched function's operand, data that "
             "points at it, or a // GLOBAL (tools/linkstat.py, make refresh)",
             "# addr\tsize (- unless src/ defines it)\tname\tsection\tsource"]
    for (name, va), (size, src) in sorted(known.items(), key=lambda kv: (kv[0][1], kv[0][0])):
        section = img.section_of(va)
        if section in (None, ".text"):
            continue
        if section == ".data" and va - img.sections[".data"][0] >= len(img.sections[".data"][3]):
            section = ".bss"
        where = src.relative_to(match.ROOT).as_posix() if src else "-"
        lines.append(f"{va:08x}\t{size or '-'}\t{name}\t{section}\t{where}")
    (SYMBOLS / "data.tsv").write_text("\n".join(lines) + "\n")
    print(f"linkstat: {total:,} bytes of data produced; {len(lines) - 2} globals with an address; "
          + ", ".join(f"{n} {k} symbols {s}" for (k, s), n in sorted(counts.items())))


if __name__ == "__main__":
    if len(sys.argv) > 1:
        sys.exit(__doc__)
    main()
