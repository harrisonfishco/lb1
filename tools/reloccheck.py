#!/usr/bin/env python3
"""Check what a byte compare masks: every relocation in a matched function.

    tools/reloccheck.py [-v] [ADDR|NAME ...] [src/path/file.cpp ...]

A byte compare masks the 4 bytes at each relocation, so a function that loads
the wrong global, calls the wrong function, writes a struct field at the wrong
offset (the offset is in the masked addend) or uses the wrong float constant
still "matches". This resolves each relocation of every // FUNCTION and checks
the original's operand against it (tools/match.py runs the same check):

  - a function: by exact mangled name, from the TU that defines its
    // FUNCTION or // SYNTHETIC (overloads can't be confused); a STUB, which
    isn't compiled, by name when that name is unique
  - a global: by its // GLOBAL; the same file's annotation wins, and a symbol
    this object defines as a static (header statics: one copy per TU) or a
    function-local static is only looked up in its own file. With no // GLOBAL,
    a name that carries its address (g_unk029f18a0) says where it is
  - a label in the function's own section (jump tables, case labels)
  - __real@<hex> float/double constants: the original's operand must point
    at those bytes
  - string literals (??_C@..., $SG...): the same bytes up to the NUL; our
    __FILE__ strings are skipped (the build path is never TT's)

With the exe, the initial value of every variable a matched function refers to
is compared too, at the address its operand has, so a file static or a global
without // GLOBAL is covered (Checker.initial): the bytes the debug info says
the variable has, .bss being zeros, and for each pointer in it the string,
function or variable it points at. A variable a dynamic initializer fills is
only compared where ours is not zero.

For a resolved target the original's dword must be target + addend (DIR32)
or target + addend - (site + 4) (REL32), after following the original link's
incremental-link thunks. Anything unresolved counts as unverified.
Exit code = number of bad relocations (capped at 255).

The checking is independent of where the original's operands come from: here
they are read from the exe (Exe); tools/manifest.py verify, which runs with no
exe, feeds the same checks from the manifest's recorded operands and the
hashes in tools/symbols/consts.tsv (docs/manifest.md).
"""
import hashlib, re, struct, sys
from collections import defaultdict
from functools import cached_property
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import coff  # noqa: E402
import match  # noqa: E402
ILT_LO, ILT_HI = 0x401005, 0x402996  # the exe's 1309 incremental-link jmp thunks
GLOBAL = re.compile(r"//\s*GLOBAL:\s*" + match.MODULE + r"\s+0x([0-9a-fA-F]+)")
CALLCONV = re.compile(r"(?:__cdecl|__stdcall|__thiscall|__fastcall)\s+([\w:~]+)\s*\(")
# the address at the end of a placeholder name: g_unk029f18a0, DAT_00850fac, g_9ceff8.
# Eight digits, or six or seven as written for .rdata and .data without the zeros.
# A g_ name may also carry a data (not code) address with a suffix or a short one
# inside: g_str0086fb14, g_slots944158, g_unk00b10ad8_v, g_unk0968f64
NAMED = re.compile(r"(?:unk|g|_)_?(0[02][0-9a-f]{6}|29[0-9a-f]{5}|(?=[a-f]*\d)[89a-f][0-9a-f]{5})$"
                   r"|^g_\w*?(?<![0-9])0{0,2}(29[0-9a-f]{5}|(?=[a-f]*\d)[89a-f][0-9a-f]{5})(?:_[a-z_]+|[g-z]\w*|b)?$",
                   re.I)
# a function not yet annotated, named for its address: FUN_006fda90, Unk006f4a80
NAMED_FN = re.compile(r"(?<!~)(?:FUN_|Unk_?)(00[4-7][0-9a-f]{5})$", re.I)
# symbols of the compiler's own tables (vtables, RTTI, exception handling)
COMPILER = ("??_", "__eh", "__TI", "__CT", "__sehtable$", "$T")


def sources():
    return sorted(list(match.SRC.rglob("*.cpp")) + list(match.SRC.rglob("*.c")))


def decl_name(line):
    """The declared identifier of a one-line declaration, or None."""
    s = re.sub(r"//.*|/\*.*?\*/", "", line)
    s = match.DECLSPEC.sub(" ", s)
    s = re.split(r"[=;{]", s)[0].strip()
    m = re.search(r"\(\s*\*\s*([A-Za-z_]\w*)\s*\)", s)     # function pointer
    if m:
        return m.group(1)
    s = re.sub(r"\[[^\]]*\]", "", s).strip()
    m = re.search(r"([A-Za-z_][\w:]*)\s*$", s)
    return m.group(1) if m else None


def parse_globals(text):
    """[(name, addr)] of the // GLOBAL: markers in one file."""
    out, lines = [], text.splitlines()
    for i, line in enumerate(lines):
        m = GLOBAL.search(line)
        if not m:
            continue
        for nxt in lines[i + 1:i + 4]:
            if nxt.strip() and not nxt.strip().startswith("//"):
                n = decl_name(nxt)
                if n:
                    out.append((n, int(m.group(1), 16)))
                break
    return out


_GLOBALS, _MANGLED = match.Memo("globals"), match.Memo("mangled")


def globals_by_name():
    """({name: {addr}} over all files, {(file, name): {addr}}) from // GLOBAL."""
    glob, local = defaultdict(set), defaultdict(set)
    for src in sources() + sorted(match.SRC.rglob("*.h")):
        raw = src.read_bytes()
        found = _GLOBALS.get(hashlib.sha1(raw).digest(), lambda: parse_globals(raw.decode(errors="ignore")))
        path = src.resolve() if found else None
        for n, a in found:
            glob[n].add(a)
            local[(path, n)].add(a)
    return glob, local


def data_key(d, raw):
    """Identifier a data symbol is known by: 'name' / 'Class::name'."""
    d = match.untemplate(d)
    if d == raw:                                   # C symbol
        return re.sub(r"@\d+$", "", raw).lstrip("_@")
    if "`" in d:                                   # function-local static: `f'::`2'::name
        return d.rsplit("::", 1)[-1].strip()
    m = re.search(r"\(\s*(?:__\w+\s*)?\*[\s*]*(?:const\s*)?([A-Za-z_][\w:]*)\s*(?:\[\d*\]\s*)*\)\s*[(\[]", d)
    if m:                                  # function-pointer variable, or an array of arrays
        return m.group(1)
    m = re.search(r"([A-Za-z_][\w:]*)\s*$", d)
    return m.group(1) if m else d


class TU:
    """One compiled file. The object is only parsed when something asks for more
    than its functions' mangled names."""

    def __init__(self, src, obj):
        self.src, self.path = src, obj
        self.ann = match.annotations(src)

    @cached_property
    def obj(self):
        return coff.parse(self.path)

    @cached_property
    def real(self):
        return self.src.resolve()

    @cached_property
    def secs(self):
        return self.obj.sections

    @cached_property
    def dem(self):
        return match.demangle(sorted({s.name for s in self.obj.symbols}))

    @cached_property
    def funcs(self):
        return {self.dem.get(s.name, s.name): s
                for s in self.obj.symbols if s.type == 32 and s.section_idx > 0}

    @cached_property
    def types(self):
        return coff.data_types(self.obj)

    @cached_property
    def runtime(self):
        """The symbols a dynamic initializer refers to."""
        filled = {s.section_idx for s in self.obj.symbols if s.name.startswith("??__E") and s.section_idx > 0}
        return {r.symbol for i in filled for r in self.secs[i - 1].relocations}

    def symbol(self, addr, name):
        _, key = match.find({k: None for k in self.funcs}, name, match.SIG.get((self.src, addr)))
        return self.funcs[key]

    def mangled(self):
        """[(addr, name, mangled name)] of the annotated functions the object has."""
        def look():
            out = []
            for addr, name in self.ann:
                try:
                    out.append((addr, name, self.symbol(addr, name).name))
                except LookupError:
                    pass
            return out
        key = tuple(hashlib.sha1(Path(p).read_bytes()).digest() for p in (self.src, self.path))
        return _MANGLED.get(key, look)


def digest8(b):
    """What consts.tsv publishes of a float constant or string: 64 bits of sha256."""
    return hashlib.sha256(bytes(b)).hexdigest()[:16]


def demangle_all(tus):
    """One llvm-undname run for every object instead of one per object."""
    match.demangle({s.name for tu in tus for s in tu.obj.symbols})


class Image:
    """The original as it is loaded: bytes by address, zero past a section's raw data.
    Addresses are Steam's; of GOG's exe (a gog.View) that includes the pointers
    pointer() reads from the data."""

    def __init__(self, pe):
        self.gog = self.steam = self.built = lambda va: va
        if view := getattr(pe, "real", None):
            self.gog, self.steam, self.built, pe = pe.gog, pe.steam, pe.built, view
        self.pe, self.base = pe, pe.OPTIONAL_HEADER.ImageBase
        self.sections = {}  # name -> (va, virtual size, raw size, raw bytes)
        for s in pe.sections:
            raw = s.get_data()[:min(s.Misc_VirtualSize, s.SizeOfRawData)]
            self.sections[s.Name.rstrip(b"\0").decode()] = (
                self.base + s.VirtualAddress, s.Misc_VirtualSize, s.SizeOfRawData, raw)

    def section_of(self, va):
        for name, (start, size, _, _) in self.sections.items():
            if start <= va < start + size:
                return name
        return None

    def pointer(self, content, off):
        """The address the pointer at content[off:off + 4], read here, holds."""
        return self.steam(struct.unpack_from("<I", content, off)[0])

    def read(self, va, n):
        va = self.gog(va)
        name = None if va is None else self.section_of(va)
        if name is None:
            return b""
        start, size, _, raw = self.sections[name]
        n = min(n, start + size - va)
        got = raw[va - start:va - start + n]
        return got + bytes(n - len(got))


class Exe:
    """The original's operands, from the exe."""

    def __init__(self):
        self.pe = match.open_exe()
        self.base = self.pe.OPTIONAL_HEADER.ImageBase
        self.image = Image(self.pe)

    def read(self, va, n):
        try:
            return self.pe.get_data(va - self.base, n)
        except Exception:
            return b""

    def operand(self, addr, n, off, rel32):
        """The address the original's operand at addr+off refers to. Read from
        addr on: a GOG body longer than Steam's runs into the next function's
        addresses, where a read would find that one."""
        got = struct.unpack("<I", self.read(addr, off + 4)[off:])[0]
        return (got + addr + off + 4 if rel32 else got) & 0xffffffff

    def thunk(self, va):
        """Follow the exe's incremental-link thunks (jmp rel32) to the target."""
        for _ in range(2):
            b = self.read(va, 5)
            if len(b) < 5 or b[0] != 0xE9 or not (ILT_LO <= va < ILT_HI and (va - ILT_LO) % 5 == 0):
                return va
            va = (va + 5 + struct.unpack_from("<i", b, 1)[0]) & 0xffffffff
        return va

    def holds(self, va, want, tag):
        """None if the original's bytes at va are want, else what is there."""
        want = self.image.built(want)
        have = self.read(va, len(want))
        return None if have == want else f"holds {have[:40].hex() if tag in '48' else repr(have[:40])}"


def shown(b, kind):
    """A differing value for a message: a float as one, other words in hex with the float they could be."""
    if kind:
        return f"{struct.unpack('<f' if len(b) == 4 else '<d', b)[0]:.9g}{'f' if len(b) == 4 else ''}"
    s = f"{int.from_bytes(b, 'little'):#0{2 + 2 * len(b)}x}"
    if len(b) == 4 and 0x30 <= b[3] & 0x7F <= 0x4F:
        s += f" ({struct.unpack('<f', b)[0]:.9g}f)"
    return s


def literal(secs, sym, addend):
    """Our bytes of a string literal symbol, terminator included."""
    data = secs[sym.section_idx - 1].content
    st = sym.value + addend
    if sym.name.startswith("??_C@_1"):             # wide
        k = st
        while k + 1 < len(data) and data[k:k + 2] != b"\0\0":
            k += 2
        return data[st:k + 2]
    end = data.find(b"\0", st)
    return data[st:end + 1 if end >= 0 else len(data)]


class Checker:
    def __init__(self, tus, orig):
        self.orig = orig
        self.glob, self.local = globals_by_name()
        # functions: exact mangled name -> {addr}; STUBs (not compiled) by name
        self.mangled = defaultdict(set)
        self.by_name = defaultdict(set)            # compiled functions by name
        self.mismatch = defaultdict(int)
        for tu in tus:
            for addr, name, mangled in tu.mangled():
                self.mangled[mangled].add(addr)
                self.by_name[name].add(addr)
        self.stubs = defaultdict(set)
        for src in sources():
            for addr, name in match.annotations(src, stubs=True):
                self.stubs[name].add(addr)
        self.stats = defaultdict(int)
        self.tus = tus
        self.values = {}     # (object, symbol, address) -> value()
        self.external = {}   # name -> [(TU, symbol)] that define it
        self.variables = set()  # (name, address) of those compared

    @cached_property
    def definers(self):
        """{name: [TU]} of the variables with external linkage."""
        out = defaultdict(list)
        for tu in self.tus:
            for s in tu.obj.symbols:
                if s.storage_class == coff.EXTERNAL and s.section_idx > 0 and s.type != 32:
                    out[s.name].append(tu)
        return out

    def definitions(self, tu, sym):
        """[(TU, symbol)] that hold our value of what tu refers to as sym."""
        if sym.section_idx > 0:
            return [(tu, sym)]
        found = self.external.get(sym.name)
        if found is None:
            found = self.external[sym.name] = []
            for other in self.definers.get(sym.name, ()):
                obj, err = match.build(other.src)  # it may be older than its source
                if not err:
                    other = TU(other.src, obj)
                    found += [(other, s) for s in other.obj.symbols
                              if s.name == sym.name and s.section_idx > 0]
        if not found and sym.value and sym.storage_class == coff.EXTERNAL:  # a C tentative definition
            return [(tu, sym)]
        return found

    def initial(self, tu, sym, va):
        """What is wrong in the initial value of sym, which the original has at
        va, and of everything it points at."""
        bad, seen = [], set()
        todo = [(t, s, va) for t, s in self.definitions(tu, sym)]
        while todo:
            t, s, va = todo.pop()
            key = (t.path, s, va)
            if key in seen:
                continue
            seen.add(key)
            if key not in self.values:
                self.values[key] = self.value(t, s, va)
            bad += self.values[key][0]
            todo += self.values[key][1]
        return bad

    def value(self, tu, sym, va):
        """([what differs], [(TU, symbol, address) it points at]) for one variable."""
        if sym.section_idx == 0:
            content, relocs, start, size, kind = bytes(sym.value), (), 0, sym.value, None
        else:
            if sym not in tu.types:
                self.stats["untyped"] += 1
                return [], []
            size, kind = tu.types[sym]
            sec = tu.secs[sym.section_idx - 1]
            content, relocs, start = sec.content, sec.relocations, sym.value
        ours = bytearray(content[start:start + size])
        theirs = bytearray(self.orig.image.read(va, size))
        name = data_key(tu.dem.get(sym.name, sym.name), sym.name)
        where = f"[{tu.src.relative_to(match.ROOT).as_posix()}]"
        self.variables.add((sym.name, va))
        if len(theirs) < size:
            return [f"{name} {where}: {size} B at {va:#x} run past the original's section"], []
        bad, more = [], []
        for r in relocs:
            off = r.address - start
            if not 0 <= off <= size - 4 or r.type != coff.DIR32:
                continue
            to, addend = r.symbol, struct.unpack_from("<i", content, r.address)[0]
            got = self.orig.image.pointer(theirs, off)
            ours[off:off + 4] = theirs[off:off + 4] = bytes(4)
            slot = f"{name}+{off:#x} {where}: points at {tu.dem.get(to.name, to.name)}, original at {va + off:#x}"
            if to.name.startswith(("??_C@", "$SG")) and to.section_idx > 0:
                want = literal(tu.secs, to, addend)
                if str(match.ROOT).encode() in want.replace(b"\\", b"/"):
                    continue
                there = self.orig.image.built(want)
                have = self.orig.image.read(got, len(there))
                if have != there:
                    bad.append(f"{name}+{off:#x} {where}: ours points at {want[:40]!r}, original at "
                               f"{va + off:#x} points at {got:#x} holding {have[:40]!r}")
                continue
            if not got:
                bad.append(f"{slot} is null")
                continue
            got = self.orig.thunk(got)
            if to.section_idx == 0 or to.type == 32:
                exp = self.resolve(tu, to)
                if not isinstance(exp, str) and got != (exp + addend) & 0xffffffff:
                    bad.append(f"{slot} has {got:#x}, not {(exp + addend) & 0xffffffff:#x}")
                    continue
            if to.type != 32 and not to.name.startswith(COMPILER):
                more += [(t, s, (got - addend) & 0xffffffff) for t, s in self.definitions(tu, to)]
        if ours != theirs and not (sym in tu.runtime and not any(ours)):
            width = 8 if kind == coff.REAL64 else 4
            differ = [i for i in range(0, size, width) if ours[i:i + width] != theirs[i:i + width]]
            for i in differ[:8]:
                a, b = bytes(ours[i:i + width]), bytes(theirs[i:i + width])
                bad.append(f"{name}{f'+{i:#x}' if i else ''} {where}: ours {shown(a, kind)}, "
                           f"original has {shown(b, kind)} at {va + i:#x}")
            if len(differ) > 8:
                bad.append(f"{name} {where}: {len(differ) - 8} more values differ")
        return bad, more

    def resolve(self, tu, sym):
        """Expected target address of sym, or a reason it can't be checked."""
        raw, d = sym.name, tu.dem.get(sym.name, sym.name)
        if raw in self.mangled:
            a = self.mangled[raw]
            return next(iter(a)) if len(a) == 1 else "ambiguous"
        m = None if "`" in d else CALLCONV.search(match.untemplate(d))
        cname = re.sub(r"@\d+$", "", raw).lstrip("_@") if d == raw else None
        if m or (cname and (cname in self.by_name or cname in self.stubs)):
            name = m.group(1).lstrip("_") if m else cname
            a = self.by_name.get(name, set()) | self.stubs.get(name, set())
            if len(a) == 1 and name in self.by_name:
                # defined under another mangled name: the caller's prototype
                # disagrees with the definition (C vs C++ linkage, params);
                # same function by its unique name, but a real link would fail
                self.mismatch[name] += 1
            if a:
                return next(iter(a)) if len(a) == 1 else "ambiguous"
            named = NAMED_FN.search(name)
            return self.orig.thunk(int(named[1], 16)) if named else "unverified"
        k = data_key(d, raw)
        mine = self.local.get((tu.real, k), set())
        if len(mine) > 1:
            return "ambiguous"
        if mine:
            return next(iter(mine))
        # a TU-local object: only its own file may name it
        local = "`" in d or (sym.section_idx > 0 and sym.storage_class == coff.STATIC)
        a = set() if local else self.glob.get(k, set())
        if a:
            return next(iter(a)) if len(a) == 1 else "ambiguous"
        named = NAMED.search(k)
        return self.orig.thunk(int(named[named.lastindex], 16)) if named else "unverified"

    def check(self, tu, addr, name, verbose):
        bad = []
        try:
            fs = tu.symbol(addr, name)
        except LookupError:
            return bad
        sec = tu.secs[fs.section_idx - 1]
        content = sec.content
        orig, n = self.orig, len(content) - fs.value
        for r in sec.relocations:
            if r.address < fs.value or r.type not in (coff.DIR32, coff.REL32):
                continue
            sym, off = r.symbol, r.address - fs.value
            addend = struct.unpack_from("<i", content, r.address)[0]
            target = orig.operand(addr, n, off, r.type == coff.REL32)
            if target is None:
                continue                                           # not an operand the original has
            target = orig.thunk(target)
            raw = sym.name
            if sym.section_idx == fs.section_idx:                  # own section
                label, exp = "label", addr + (sym.value - fs.value) + addend
            elif raw.startswith("__real@"):
                want = bytes.fromhex(raw[len("__real@"):])[::-1]
                self.stats["const"] += 1
                why = orig.holds(target - addend, want, str(len(want)))
                if why:
                    bad.append((off, f"{raw}: original points at {target:#x}, which {why}"))
                continue
            elif (raw.startswith("??_C@") or raw.startswith("$SG")) and sym.section_idx > 0:
                want = literal(tu.secs, sym, addend)
                if str(match.ROOT).encode() in want.replace(b"\\", b"/"):
                    self.stats["file"] += 1
                    continue
                self.stats["string"] += 1
                why = orig.holds(target, want, "w" if raw.startswith("??_C@_1") else "s")
                if why:
                    bad.append((off, f"string {want[:40]!r}: original points at {target:#x}, which {why}"))
                continue
            else:
                a = self.resolve(tu, sym)
                if (isinstance(orig, Exe) and sym.type != 32 and not sym.name.startswith(COMPILER)
                        and (isinstance(a, str) or target == (a + addend) & 0xffffffff)):
                    bad += [(off, msg) for msg in self.initial(tu, sym, (target - addend) & 0xffffffff)]
                if isinstance(a, str):
                    self.stats[a] += 1
                    if verbose:
                        print(f"  {a} {addr:08x}+{off:#x} {tu.dem.get(raw, raw)}")
                    continue
                label, exp = tu.dem.get(raw, raw), a + addend
            self.stats["checked"] += 1
            if target != exp & 0xffffffff:
                bad.append((off, f"{label}: expected {exp & 0xffffffff:#x}, original has {target:#x}"))
        return bad


def main(argv):
    verbose = "-v" in argv
    only, only_names = match.parse_selectors(argv)
    files = {Path(a).resolve() for a in argv if a.endswith((".c", ".cpp"))}
    # every TU with a FUNCTION is compiled: the mangled-name map needs them all
    srcs = [src for src in sources() if re.search(r"//\s*(FUNCTION|SYNTHETIC):", src.read_text(errors="ignore"))]
    match.compile_all(srcs)
    tus = []
    for src in srcs:
        obj, err = match.build(src)
        if err and (not files or src.resolve() in files):
            match.die(err)
        if err:  # someone is editing it; calls into it count as unverified
            print(f"reloccheck: skipping {src.relative_to(match.ROOT)}, which doesn't compile", file=sys.stderr)
        else:
            tus.append(TU(src, obj))
    demangle_all(tus)
    ck = Checker(tus, Exe())
    nbad, funcs = 0, set()
    for tu in tus:
        if files and tu.src.resolve() not in files:
            continue
        for addr, name in tu.ann:
            if (only or only_names) and not (addr in only or name in only_names
                                             or name.split("::")[-1] in only_names):
                continue
            for off, msg in ck.check(tu, addr, name, verbose):
                print(f"BAD  {addr:08x}+{off:#05x}  {name}: {msg}   [{tu.src.relative_to(match.ROOT)}]")
                nbad += 1
                funcs.add(addr)
    s = ck.stats
    print(f"\n{s['checked']} symbol, {s['const']} constant, {s['string']} string relocations checked; "
          f"{s['unverified']} unverified, {s['ambiguous']} ambiguous, {s['file']} __FILE__ skipped; "
          f"{nbad} bad in {len(funcs)} function(s)")
    print(f"initial values of {len(ck.variables)} variables compared")
    if ck.mismatch:
        print(f"{sum(ck.mismatch.values())} calls to {len(ck.mismatch)} functions use a prototype "
              f"that disagrees with the definition (a full link would fail): "
              + ", ".join(sorted(ck.mismatch)[:12]) + (" ..." if len(ck.mismatch) > 12 else ""))
    return nbad


if __name__ == "__main__":
    if any(a.startswith("-") and a != "-v" for a in sys.argv[1:]):
        sys.exit(__doc__)
    sys.exit(min(main(sys.argv[1:]), 255))
