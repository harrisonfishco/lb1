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
import hashlib, os, re, struct, sys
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
# The statically linked CRT functions our code calls, which src/ annotates
# nowhere: where Steam's exe has them (its CRT is newer than the toolchain's
# libraries; GOG's addresses come through gog.py). __exit is C's _exit, _exit
# C's exit.
CRT = {"__ftol2": 0x73c9c6, "__ftol2_sse": 0x73c990, "__CIsqrt": 0x742510, "__CIlog": 0x742370,
       "__CIexp": 0x7424bc, "__exit": 0x73ec71, "_exit": 0x73ec60, "_malloc": 0x741102, "_free": 0x740f4b,
       "??2@YAPAXI@Z": 0x73e0f5, "??3@YAXPAX@Z": 0x73d2ca, "??_U@YAPAXI@Z": 0x743666, "??_V@YAXPAX@Z": 0x743671, "_wcsstr": 0x73d6dd}
# symbols that stand for no address in the image
ABSOLUTE = ("__except_list", "__tls_array", "__tls_index")


def sources():
    return sorted(list(match.SRC.rglob("*.cpp")) + list(match.SRC.rglob("*.c")))


def source_path(want):
    """Is the string want what __FILE__ says in some file of src/?"""
    s = want.decode(errors="replace").replace("\\", "/")
    if not s.startswith("Z:/") or not s.endswith("\0") or "\0" in s[:-1]:
        return False
    s = s[2:-1]
    return os.path.normpath(s) == s and s.startswith(f"{match.SRC}/") and match.on_disk(s) is not None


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

    unread = "run past the original's section"

    def original(self, va, size, ours, slots):
        """The original's `size` bytes at va, or None. ours and slots (the
        offsets of our relocations in them) are what tools/manifest.py's
        Recorded needs to know them by their hash."""
        b = self.image.read(va, size)
        return bytearray(b) if len(b) == size else None

    def pointer(self, content, off):
        return self.image.pointer(content, off)

    def string_at(self, v):
        """What a number v in code would be the address of, or None."""
        if self.section(v) == ".rdata" and re.match(rb"\0[ -~]", self.image.read(v - 1, 2)):
            return "a string"
        return None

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

    def section(self, va):
        """The section of the original that has va, or None."""
        va = self.image.gog(va)
        return None if va is None else self.image.section_of(va)

    def in_code(self, va):
        return self.section(va) == ".text"

    def in_data(self, va):
        return self.section(va) not in (None, ".text")

    @cached_property
    def rtti(self):
        """{type name, as ".?AVFoo@@": [address]} of the primary vtables that
        carry run-time type information."""
        sections = {name: (start, raw) for name, (start, _, _, raw) in self.image.sections.items()}

        def read(va, n):
            for start, raw in sections.values():
                if start <= va < start + len(raw):
                    return raw[va - start:va - start + n]
            return b""

        out, (start, raw) = defaultdict(list), sections[".rdata"]
        for off in range(0, len(raw) - 7, 4):
            locator = read(struct.unpack_from("<I", raw, off)[0], 16)
            if len(locator) == 16 and locator[:8] == bytes(8):  # signature, offset in the object
                name = read(struct.unpack_from("<I", locator, 12)[0] + 8, 512).split(b"\0")[0]
                if name.startswith(b".?A"):
                    out[name.decode(errors="replace")].append(self.image.steam(start + off + 4))
        return out

    def pointer_at(self, va):
        """The address the pointer at va holds, or None."""
        b = self.image.read(va, 4)
        return self.image.pointer(b, 0) if len(b) == 4 else None

    @cached_property
    def imports(self):
        """{address of an import's slot: its name, without decoration}"""
        self.pe.parse_data_directories()
        return {i.address: undecorated(i.name.decode()) for d in self.pe.DIRECTORY_ENTRY_IMPORT
                for i in d.imports if i.name}

    def holds(self, va, want, tag):
        """None if the original's bytes at va are want, else what is there."""
        want = self.image.built(want)
        have = self.image.read(va, len(want))
        return None if have == want else f"holds {have[:40].hex() if tag in '48' else repr(have[:40])}"


def undecorated(name):
    """The identifier in an import's decorated name."""
    if name.startswith("?"):
        return name.lstrip("?").split("@", 1)[0]
    return re.sub(r"@\d+$", "", name).lstrip("_@")


def location(src, addr):
    """file:line of the annotation of addr in src."""
    rel = src.relative_to(match.ROOT).as_posix()
    for n, line in enumerate(src.read_text(errors="ignore").splitlines(), 1):
        if re.search(rf"//\s*(FUNCTION|SYNTHETIC|STUB):\s*{match.MODULE}\s+0x0*{addr:x}\b", line, re.I):
            return f"{rel}:{n}"
    return rel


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
        # (None for an external, else the file, raw name) -> {address the original
        # gives the symbol: [(TU, function address, its name, offset, shown name)]}
        self.sites = defaultdict(lambda: defaultdict(list))
        self.copies = {}  # function symbol -> the addresses annotated for it
        self.values = {}     # (object, symbol, address) -> value()
        self.external = {}   # name -> [(TU, symbol)] that define it
        self.variables = set()  # (name, address) of those compared
        self.files = {}  # an address the original must have a __FILE__ at -> where src/ says so
        # (symbol, address) no annotation settles -> where src/ says so (the
        # exe can't tell either: tools/unchecked.tsv pins them)
        self.loose = {}
        self.compared = set()   # (object, symbol name) whose initial value was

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
        name = data_key(tu.dem.get(sym.name, sym.name), sym.name)
        where = f"[{tu.src.relative_to(match.ROOT).as_posix()}]"
        self.variables.add((sym.name, va))
        self.compared.add((tu.path, sym.name))
        relocs = [r for r in relocs if 0 <= r.address - start <= size - 4 and r.type == coff.DIR32]
        theirs = self.orig.original(va, size, ours, [r.address - start for r in relocs])
        if theirs is None:
            return [f"{name} {where}: {size} B at {va:#x} {self.orig.unread}"], []
        bad, more = [], []
        for r in relocs:
            off = r.address - start
            to, addend = r.symbol, struct.unpack_from("<i", content, r.address)[0]
            got = self.orig.pointer(theirs, off)
            ours[off:off + 4] = theirs[off:off + 4] = bytes(4)
            slot = f"{name}+{off:#x} {where}: points at {tu.dem.get(to.name, to.name)}, original at {va + off:#x}"
            if to.name.startswith(("??_C@", "$SG")) and to.section_idx > 0:
                want = literal(tu.secs, to, addend)
                if str(match.ROOT).encode() in want.replace(b"\\", b"/"):
                    if not source_path(want):
                        bad.append(f"{name}+{off:#x} {where}: {want[:60]!r} is a path under the repo that no file has")
                    self.files.setdefault(got, (tu, va, name, None))
                    continue
                if why := self.orig.holds(got, want, "w" if to.name.startswith("??_C@_1") else "s"):
                    bad.append(f"{name}+{off:#x} {where}: ours points at {want[:40]!r}, original at "
                               f"{va + off:#x} points at {got:#x}, which {why}")
                continue
            if not got:
                bad.append(f"{slot} is null")
                continue
            got = self.orig.thunk(got)
            exp = self.candidates(tu, to)
            if len(exp) == 1 and got != (next(iter(exp)) + addend) & 0xffffffff:
                bad.append(f"{slot} has {got:#x}, not {(next(iter(exp)) + addend) & 0xffffffff:#x}")
                continue
            if wrong := self.misfit(tu, to, (got - addend) & 0xffffffff, exp):
                bad.append(f"{slot} has {got:#x}: {wrong}")
                continue
            if len(exp) != 1 and not to.name.startswith("__imp_"):
                self.loose.setdefault((to.name, (got - addend) & 0xffffffff), (tu, va, name, off))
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
        a = self.candidates(tu, sym)
        return next(iter(a)) if len(a) == 1 else "ambiguous" if a else "unverified"

    def candidates(self, tu, sym):
        """The addresses sym may stand for: none if nothing tracked says."""
        raw, d = sym.name, tu.dem.get(sym.name, sym.name)
        if raw in CRT:
            return {CRT[raw]}
        if raw in self.mangled:
            return self.mangled[raw]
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
                return a
            named = NAMED_FN.search(name)
            return {self.orig.thunk(int(named[1], 16))} if named else set()
        k = data_key(d, raw)
        mine = self.local.get((tu.real, k), set())
        if mine:
            return mine
        # a TU-local object: only its own file may name it
        local = "`" in d or (sym.section_idx > 0 and sym.storage_class == coff.STATIC)
        a = set() if local else self.glob.get(k, set())
        if a:
            return a
        named = NAMED.search(k)
        return {self.orig.thunk(int(named[named.lastindex], 16))} if named else set()

    def misfit(self, tu, sym, base, candidates):
        """Why sym can't be what the original has at base, or None: the rules one
        operand shows by itself (consistency() has those across operands)."""
        raw = sym.name
        d = tu.dem.get(raw, raw)
        if raw in ABSOLUTE:
            return None
        if len(candidates) > 1 and base not in candidates:
            return (f"{d}: the original has {base:#x}, none of the annotated "
                    + ", ".join(f"{a:#x}" for a in sorted(candidates)))
        if raw.startswith("__imp_"):
            want = undecorated(raw[len("__imp_"):])
            have = self.orig.imports.get(base) if self.orig.imports else want
            return None if want == have else f"{d}: the original calls {have or f'{base:#x}, which is no import'}"
        function = sym.type == 32
        ours_code = sym.section_idx > 0 and tu.secs[sym.section_idx - 1].name.startswith(".text")
        if function and self.orig.in_data(base):
            return f"{d} is a function, the original has {base:#x}, which is data"
        if not function and not ours_code and not raw.startswith(COMPILER):
            if self.orig.in_code(base):
                return f"{d} is a variable, the original has {base:#x}, which is code"
        return None

    def site(self, tu, sym, base, where):
        key = (None if sym.storage_class == coff.EXTERNAL else tu.real, sym.name)
        if sym.type == 32:
            self.copies[key] = self.candidates(tu, sym)
        self.sites[key][base].append((tu, *where, tu.dem.get(sym.name, sym.name)))

    def consistency(self):
        """[(TU, function address, name, offset or None, what is wrong)]: what no
        single operand shows. A symbol has one address (or that of an annotated copy),
        in one file and for an external in all of them; an external name is annotated once. Judges the
        functions check() has been given."""
        bad = []
        for (_, raw), bases in self.sites.items():
            if raw in CRT:  # check() judges every operand against its one address
                continue
            copies = self.copies.get((_, raw), ())
            first = next(iter(bases.values()))[0]
            tu, shown_as = first[0], first[4]
            if raw in ABSOLUTE:
                continue
            if len(bases) == 1:
                continue
            count = sorted(map(len, bases.values()))
            usual = max(bases, key=lambda b: len(bases[b])) if count[-1] > count[-2] else None
            for base, sites in bases.items():
                # an annotated copy of the function (a header's static) is right;
                # twice() has the external names that have two
                if base == usual or base in copies:
                    continue
                rest = ", ".join(f"{b:#x} at {len(v)} site(s), e.g. {v[0][2]} {v[0][1]:#010x}"
                                 for b, v in bases.items() if b != base)
                bad += [(t, addr, name, off, f"{d} is at {base:#x} here and at {rest}")
                        for t, addr, name, off, d in sites]
        return bad + self.twice()

    def twice(self):
        """An external name annotated at two addresses: a link keeps one."""
        bad = []
        where = defaultdict(dict)  # external name -> {address: (TU, name)}
        for tu in self.tus:
            external = {s.name for s in tu.obj.symbols if s.storage_class == coff.EXTERNAL and s.section_idx > 0}
            for addr, name, mangled in tu.mangled():
                if mangled in external:
                    where[mangled].setdefault(addr, (tu, name))
        for mangled, by in where.items():
            if len(by) > 1:
                at = ", ".join(f"{a:#x}" for a in sorted(by))
                bad += [(tu, addr, name, None, f"{mangled} is annotated at {at}") for addr, (tu, name) in by.items()]
        data = defaultdict(dict)  # external variable -> {annotated address: TU}
        for tu in self.tus:
            for s in tu.obj.symbols:
                if s.storage_class == coff.EXTERNAL and s.type != 32 and not s.name.startswith(COMPILER):
                    k = data_key(tu.dem.get(s.name, s.name), s.name)
                    for a in self.local.get((tu.real, k), ()):
                        data[s.name][a] = tu
        for raw, by in data.items():
            if len(by) > 1:
                at = ", ".join(f"{a:#x}" for a in sorted(by))
                bad += [(tu, a, raw, None, f"variable {raw} is annotated at {at}") for a, tu in by.items()]
        return bad

    def vtables(self):
        """[(TU, function address, name, None, what is wrong)] of the slots of
        our vtables, every object's copy, that name another function than the
        original's. A vtable is where matched code stores it, else where the
        run-time type information puts its class. Needs the exe."""
        bad, said = [], set()
        self.stats["slots"] = self.stats["slots unnamed"] = 0
        self.stats["vtables unplaced"] = 0
        unplaced = set()
        for tu in self.tus:
            for table in tu.obj.symbols:
                raw = table.name
                if not raw.startswith("??_7") or table.section_idx <= 0 or table.storage_class != coff.EXTERNAL:
                    continue
                bases = set(self.sites.get((None, raw), ()))
                if not bases and raw.endswith("@@6B@"):
                    bases = set(self.orig.rtti.get(".?AV" + raw[4:-5] + "@@", ())
                                or self.orig.rtti.get(".?AU" + raw[4:-5] + "@@", ()))
                sec = tu.secs[table.section_idx - 1]
                if not bases:
                    unplaced.add(raw)
                    holds = " ".join(r.symbol.name for r in sec.relocations)
                    self.loose.setdefault((f"{raw} {holds}", 0), (tu, 0, tu.dem.get(raw, raw), 0))
                    continue
                for r in sec.relocations:
                    slot = r.address - table.value
                    if slot < 0 or slot % 4 or r.type != coff.DIR32:
                        continue
                    to = r.symbol
                    if to.name.startswith("??_E") and to.name not in self.mangled:  # as the scalar one
                        to = to._replace(name="??_G" + to.name[4:])
                    want = self.candidates(tu, to) if to.name in tu.dem else self.mangled.get(to.name, set())
                    for va in bases:
                        got = self.orig.pointer_at(va + slot)
                        if (va, slot, to.name) in said:
                            continue
                        said.add((va, slot, to.name))
                        if got is None:
                            if want:
                                d = tu.dem.get(raw, raw)
                                bad.append((tu, va, d, None, f"slot {slot // 4} of {d} at {va:#x}: no pointer of the "
                                            "original's is known there (tools/symbols/recorded.tsv: make refresh)"))
                            else:
                                self.loose.setdefault((to.name, 0), (tu, va, tu.dem.get(raw, raw), slot))
                            continue
                        got = self.orig.thunk(got)
                        self.stats["slots"] += 1
                        if not want:
                            self.stats["slots unnamed"] += 1
                            self.loose.setdefault((to.name, got), (tu, va, tu.dem.get(raw, raw), slot))
                        elif got not in want:
                            d = tu.dem.get(raw, raw)
                            theirs = ", ".join(sorted(n for n, a in self.by_name.items() if got in a)) or "nothing annotated"
                            expect = ", ".join(f"{a:#x}" for a in sorted(want))
                            bad.append((tu, va, d, None,
                                        f"slot {slot // 4} of {d} at {va:#x} is {tu.dem.get(r.symbol.name, r.symbol.name)}"
                                        f" ({expect}), the original's is {got:#x} ({theirs})"))
        self.stats["vtables unplaced"] = len(unplaced)
        return bad

    def unchecked(self):
        """How many symbols nothing can check: no annotation and one operand."""
        out = 0
        for (file, raw), bases in self.sites.items():
            sites = [s for v in bases.values() for s in v]
            if len(sites) == 1 and not self.candidates(sites[0][0], self.symbol_of(sites[0][0], raw)):
                out += 1
        return out

    @staticmethod
    def symbol_of(tu, raw):
        return next(s for s in tu.obj.symbols if s.name == raw)

    @cached_property
    def addresses(self):
        """Every address annotated for a function or a variable."""
        return set().union(*self.mangled.values(), *self.stubs.values(), *self.glob.values(), *self.local.values())

    @cached_property
    def fourth_byte(self):
        """Finds where 4 bytes could be an address: by their last (top) byte,
        any of the image's or of an annotated one's."""
        tops = {0, 1, 2} | {a >> 24 for a in self.addresses}
        return re.compile(rb"(?=...[" + b"".join(rb"\x%02x" % t for t in sorted(tops) if t < 256) + rb"])", re.S)

    def address_of(self, v):
        """What v is the address of in the original, or None."""
        if ILT_LO <= v < ILT_HI and (v - ILT_LO) % 5 == 0:
            return "a thunk"
        if v in self.addresses:
            return "an annotated function or variable"
        return self.orig.string_at(v)

    def literals(self, addr, code, relocated):
        """[(offset, what)] of the numbers without a relocation in code that are
        addresses in the original: a thunk, an annotated function or variable,
        or the start of a string."""
        out, covered = [], {o + k for o in relocated for k in range(4)}
        # decoding operands is slow, so first find the offsets that hold such a
        # number, then decode only the instructions one of them lies in
        hits = {}
        for m in self.fourth_byte.finditer(code):
            at = m.start()
            if at not in covered:
                v = int.from_bytes(code[at:at + 4], "little")
                if what := self.address_of(v):
                    hits[at] = f"the number {v:#x} is the address of {what}, so it has to be a symbol"
        if not hits:
            return out
        order, k = list(hits), 0
        for address, length, mnemonic, _ in match.MD.disasm_lite(code, addr):
            start = address - addr
            while k < len(order) and order[k] < start:
                k += 1
            if k == len(order):
                break
            # a jump's displacement is relative; a bit mask is no address
            if (order[k] > start + length - 4 or mnemonic.startswith(("j", "call"))
                    or mnemonic in ("test", "and", "or", "xor")):
                continue
            i = next(match.MD.disasm(code[start:start + length], address))
            for o, size in ((i.encoding.imm_offset, i.encoding.imm_size),
                            (i.encoding.disp_offset, i.encoding.disp_size)):
                if size == 4 and start + o in hits:
                    out.append((start + o, hits[start + o]))
        return out

    def check(self, tu, addr, name, verbose):
        bad = []
        try:
            fs = tu.symbol(addr, name)
        except LookupError:
            return bad
        sec = tu.secs[fs.section_idx - 1]
        content = sec.content
        orig, n = self.orig, len(content) - fs.value
        bad += self.literals(addr, content[fs.value:],
                             {r.address - fs.value for r in sec.relocations if r.address >= fs.value})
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
                    if not source_path(want):
                        bad.append((off, f"string {want[:60]!r}: a path under the repo that no file has"))
                    self.files.setdefault(target, (tu, addr, name, off))
                    continue
                self.stats["string"] += 1
                why = orig.holds(target, want, "w" if raw.startswith("??_C@_1") else "s")
                if why:
                    bad.append((off, f"string {want[:40]!r}: original points at {target:#x}, which {why}"))
                continue
            else:
                a = self.candidates(tu, sym)
                base = (target - addend) & 0xffffffff
                self.site(tu, sym, base, (addr, name, off))
                if sym.type != 32 and not sym.name.startswith(COMPILER) and (len(a) != 1 or base in a):
                    bad += [(off, msg) for msg in self.initial(tu, sym, base)]
                if wrong := self.misfit(tu, sym, base, a):
                    bad.append((off, wrong))
                    continue
                if len(a) != 1:
                    if not raw.startswith("__imp_"):  # misfit() knows those by name
                        self.loose.setdefault((raw, base), (tu, addr, name, off))
                    kind = "ambiguous" if a else "unverified"
                    self.stats[kind] += 1
                    if verbose:
                        print(f"  {kind} {addr:08x}+{off:#x} {tu.dem.get(raw, raw)}")
                    continue
                label, exp = tu.dem.get(raw, raw), next(iter(a)) + addend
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
    for tu, addr, name, off, msg in ck.consistency():
        at = f"+{off:#05x}" if off is not None else "      "
        print(f"BAD  {addr:08x}{at}  {name}: {msg}   [{location(tu.src, addr)}]")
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
