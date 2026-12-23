#!/usr/bin/env python3
"""Write the unwritten functions whose whole code is one simple statement, without a model.

    tools/tiny.py [--list] [src/FILE...]     JOBS=4 files at a time

Takes every unwritten, unclaimed function of 64 B or less whose matched
neighbours are both in one file, matches its bytes against SHAPES (a getter, a
setter, a flag test, a forwarding call...), inserts the C with tools/new.py's
insert(), compiles the file and takes out again whatever does not verify. A
file ends with only functions that match and with all its old matches, or as it
was. --list prints what it would write. TINY_LOG=FILE logs why one failed. Its
first run wrote 1,087 functions (#333); add a shape when `make next` shows many
small ones that look alike.
"""
import os
import re
import struct
import subprocess
import sys
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import brief  # noqa: E402
import match  # noqa: E402
import new  # noqa: E402

ROOT = match.ROOT
PE = match.pefile.PE(str(match.EXE), fast_load=True)
MOST = 64  # bytes
LOG = os.environ.get("TINY_LOG")
BASE = PE.OPTIONAL_HEADER.ImageBase


def section(va):
    for s in PE.sections:
        if s.VirtualAddress <= va - BASE < s.VirtualAddress + max(s.Misc_VirtualSize, s.SizeOfRawData):
            return s.Name.rstrip(b"\0").decode()
    return ""


class Skip(Exception):
    pass


class Fn:
    """One function being written: its address, its file's text, the globals it declares."""

    def __init__(self, addr, text, cpp):
        self.a, self.text, self.cpp, self.decls = addr, text, cpp, []
        self.name = f"Unk_{addr:08x}"

    def glob(self, va, type):
        """(name, type) of the global at va: the file's own declaration if there is one."""
        if section(va) != ".data":
            raise Skip("not a variable")
        m = re.search(rf"// GLOBAL: LEGOBATMAN 0x0*{va:x}\b.*\n\s*(?:extern\s+)?(?:\"C\"\s+)?(?:static\s+)?([\w ]+?[ *]+)(\w+)\s*(?:=[^;]*)?;", self.text, re.I)
        if m:
            t = m[1].strip()
            if (t in ("f32", "float")) != (type == "f32") or not re.fullmatch(r"(i32|u32|int|f32|float|unsigned int|.*\*)", t):
                raise Skip("declared with another type")
            return m[2], t
        if re.search(rf"// GLOBAL: LEGOBATMAN 0x0*{va:x}\b", self.text, re.I):
            raise Skip("declared in a form not read here")
        name = f"g_unk{va:08x}"
        if not any(name in d for d in self.decls):
            if re.search(rf"\b{name}\b", self.text):
                raise Skip("name taken")
            self.decls.append(f"// GLOBAL: LEGOBATMAN 0x{va:08x}\nextern {type} {name};")
        return name, type

    def method(self, ret, body, args="", field="", off=0):
        """A member function; the field it uses sits at off."""
        if not self.cpp:
            raise Skip("a member function in a .c file")
        verb = "Set" if ret == "void " else "Get"
        pad = f"  u8 unk_00[0x{off:x}];\n" if off else ""
        self.decls.append(f"struct {self.name}_s {{\n{pad}{'  ' + field + chr(10) if field else ''}  {ret}{verb}({args});\n}};")
        return f"{ret}{self.name}_s::{verb}({args}) {{ {body} }}"

    def get(self, type, off):
        return self.method(type + " ", "return value;", field=f"{type} value; // 0x{off:x}", off=off)

    def ptr(self, type, off, body="return p->value;", ret=None, more=""):
        pad = f"  u8 unk_00[0x{off:x}];\n" if off else ""
        self.decls.append(f"typedef struct {self.name}_s {{\n{pad}  {type} value; // 0x{off:x}\n}} {self.name}_t;")
        return f"{ret or type} {self.name}({self.name}_t *p{more}) {{ {body} }}"


u32 = lambda b: struct.unpack("<I", b)[0]
i32 = lambda b: struct.unpack("<i", b)[0]
i8 = lambda b: struct.unpack("<b", b)[0]


def disp(b):
    d = 0 if not b else i8(b) if len(b) == 1 else i32(b)
    if d < 0:
        raise Skip("negative offset")
    return d


def imm(f, b):
    if section(u32(b)):
        raise Skip("an address")
    v = i32(b)
    return str(v) if abs(v) < 1000 else f"0x{u32(b):x}"


def stdcall(n):
    if n % 4 or n > 32:
        raise Skip("odd ret")
    return ", ".join(f"i32 {c}" for c in "abcdefgh"[:n // 4])


def getter(f, g, t):
    n, t = f.glob(u32(g), t)
    return f"{t} {f.name}(void) {{ return {n}; }}"


def setter(f, g, t):
    n, t = f.glob(u32(g), t)
    return f"void {f.name}({t} value) {{ {n} = value; }}"


def const_or_global(f, g):
    va = u32(g)
    if section(va) != ".rdata":
        return getter(f, g, "f32")
    v = struct.unpack("<f", PE.get_data(va - BASE, 4))[0]
    s = f"{v:.9g}"
    s = next((t for p in range(1, 10) if struct.pack("<f", float(t := f"{v:.{p}g}")) == struct.pack("<f", v)), s)
    return f"f32 {f.name}(void) {{ return {s if re.search('[.e]', s) else s + '.0'}f; }}"


def zeros(f, gs):
    names = []
    for i in range(0, len(gs), 5):
        n, t = f.glob(u32(gs[i + 1:i + 5]), "i32")
        names.append(n)
    return f"void {f.name}(void) {{\n" + "".join(f"  {n} = 0;\n" for n in names) + "}"


def store(f, g, v):
    n, t = f.glob(u32(g), "i32")
    if "*" in t and u32(v):
        raise Skip("a pointer")
    return f"void {f.name}(void) {{ {n} = {imm(f, v)}; }}"


def address(f, g):
    """Return the address of a variable: only its start is known, so a new one is bytes."""
    va = u32(g)
    if section(va) != ".data":
        raise Skip("an address outside .data")
    m = re.search(rf"// GLOBAL: LEGOBATMAN 0x0*{va:x}\b.*\n[^;=]*?(\w+)\s*(?:\[[^;=]*)?(?:=[^;]*)?;", f.text, re.I)
    if m:
        return f"void *{f.name}(void) {{ return (void *)&{m[1]}; }}"
    if re.search(rf"\bg_unk{va:08x}\b|0x0*{va:x}\b", f.text, re.I):
        raise Skip("name taken")
    f.decls.append(f"// GLOBAL: LEGOBATMAN 0x{va:08x}\nextern u8 g_unk{va:08x}[];")
    return f"u8 *{f.name}(void) {{ return g_unk{va:08x}; }}"


def zeroed(f, code):
    """A constructor that clears its fields."""
    if not f.cpp:
        raise Skip("a member function in a .c file")
    offs = [m[1][0] if m[1] else 0 for m in re.finditer(rb"\x89(?:\x08|\x48(.))", code, re.S)]
    lines, at = [], 0
    for o in sorted(offs):
        if o > at:
            lines.append(f"  u8 unk_{at:02x}[0x{o - at:x}];")
        lines.append(f"  i32 field_{o:02x}; // 0x{o:x}")
        at = o + 4
    f.decls.append(f"struct {f.name}_s {{\n" + "\n".join(lines) + f"\n  {f.name}_s();\n}};")
    return f"{f.name}_s::{f.name}_s() {{\n" + "".join(f"  field_{o:02x} = 0;\n" for o in offs) + "}"


def test(f, a, b, op):
    d = disp(a or b)
    return f.method("i32 ", f"return value {op} 0;", field=f"i32 value; // 0x{d:x}", off=d)


G = rb"(.{4})"
D = rb"(?:\x41(.)|\x81(.{4}))"   # [ecx+disp]
P = rb"(?:\x40(.)|\x80(.{4}))"   # [eax+disp]
SHAPES = [
    (rb"\xc3", lambda f: f"void {f.name}(void) {{}}"),
    (rb"\xc2(..)", lambda f, n: f"void __stdcall {f.name}({stdcall(struct.unpack('<H', n)[0])}) {{}}"),
    (rb"\x33\xc0\xc3", lambda f: f"i32 {f.name}(void) {{ return 0; }}"),
    (rb"\x33\xc0\xc2(..)", lambda f, n: f"i32 __stdcall {f.name}({stdcall(struct.unpack('<H', n)[0])}) {{ return 0; }}"),
    (rb"\x32\xc0\xc3", lambda f: f"u8 {f.name}(void) {{ return 0; }}"),
    (rb"\xb0(.)\xc3", lambda f, b: f"u8 {f.name}(void) {{ return {b[0]}; }}"),
    (rb"\x83\xc8\xff\xc3", lambda f: f"i32 {f.name}(void) {{ return -1; }}"),
    (rb"\xb8" + G + rb"\xc3", lambda f, v: f"i32 {f.name}(void) {{ return {imm(f, v)}; }}"),
    (rb"\xb8" + G + rb"\xc2(..)", lambda f, v, n: f"i32 __stdcall {f.name}({stdcall(struct.unpack('<H', n)[0])}) {{ return {imm(f, v)}; }}"),
    (rb"\xa1" + G + rb"\xc3", lambda f, g: getter(f, g, "i32")),
    (rb"\xd9\x05" + G + rb"\xc3", const_or_global),
    (rb"\x8b\x44\x24\x04\xa3" + G + rb"\xc3", lambda f, g: setter(f, g, "i32")),
    (rb"\xd9\x44\x24\x04\xd9\x1d" + G + rb"\xc3", lambda f, g: setter(f, g, "f32")),
    (rb"\xc7\x05" + G + G + rb"\xc3", store),
    (rb"\x33\xc0((?:\xa3.{4})+)\xc3", zeros),
    (rb"\x33\xc0\x39\x05" + G + rb"\x0f\x95\xc0\xc3", lambda f, g: f"i32 {f.name}(void) {{ return {f.glob(u32(g), 'i32')[0]} != 0; }}"),
    (rb"\x33\xc0\x39\x05" + G + rb"\x0f\x94\xc0\xc3", lambda f, g: f"i32 {f.name}(void) {{ return {f.glob(u32(g), 'i32')[0]} == 0; }}"),
    (rb"\xa1" + G + rb"\x2b\x05" + G + rb"\xc3", lambda f, a, b: f"i32 {f.name}(void) {{ return {f.glob(u32(a), 'i32')[0]} - {f.glob(u32(b), 'i32')[0]}; }}"),
    (rb"\x8b\x44\x24\x04\xc3", lambda f: f"i32 {f.name}(i32 a) {{ return a; }}"),
    (rb"\x8b\x44\x24\x08\xc3", lambda f: f"i32 {f.name}(i32 a, i32 b) {{ return b; }}"),
    (rb"\xb8" + G + rb"\xc3", address),
    (rb"\x8b\xc1\x33\xc9((?:\x89\x08|\x89\x48.)+)\xc3", zeroed),
    (rb"\x33\xc0\x39(?:\x01|" + D + rb")\x0f\x95\xc0\xc3", lambda f, a, b: test(f, a, b, "!=")),
    (rb"\x33\xc0\x39(?:\x01|" + D + rb")\x0f\x94\xc0\xc3", lambda f, a, b: test(f, a, b, "==")),
    (rb"\x33\xc0\x39(?:\x01|" + D + rb")\x0f\x9d\xc0\xc3", lambda f, a, b: test(f, a, b, ">=")),
    # *p of the first argument
    (rb"\x8b\x44\x24\x04\x8b(?:\x00|" + P + rb")\xc3", lambda f, a, b: f.ptr("i32", disp(a or b))),
    (rb"\x8b\x44\x24\x04\xd9(?:\x00|" + P + rb")\xc3", lambda f, a, b: f.ptr("f32", disp(a or b))),
    (rb"\x8b\x44\x24\x04\x8a(?:\x00|" + P + rb")\xc3", lambda f, a, b: f.ptr("u8", disp(a or b))),
    (rb"\x8b\x44\x24\x04\x83\xc0(.)\xc3", lambda f, a: f"u8 *{f.name}(u8 *p) {{ return p + 0x{disp(a):x}; }}"),
    (rb"\x8b\x44\x24\x04\x05(.{4})\xc3", lambda f, a: f"u8 *{f.name}(u8 *p) {{ return p + 0x{disp(a):x}; }}"),
    (rb"\x8b\x44\x24\x04\xc7(?:\x00|\x40(.))" + G + rb"\xc3", lambda f, a, v: f.ptr("i32", disp(a), f"p->value = {imm(f, v)};", "void")),
    (rb"\x8b\x44\x24\x04\x8b\x4c\x24\x08\x89(?:\x08|\x48(.)|\x88(.{4}))\xc3", lambda f, a, b: f.ptr("i32", disp(a or b), "p->value = value;", "void", ", i32 value")),
    # member functions
    (rb"\x8b\xc1\xc3", lambda f: f.method(f"{f.name}_s *", "return this;")),
    (rb"\x8b(?:\x01|" + D + rb")\xc3", lambda f, a, b: f.get("i32", disp(a or b))),
    (rb"\xd9(?:\x01|" + D + rb")\xc3", lambda f, a, b: f.get("f32", disp(a or b))),
    (rb"\x8a(?:\x01|" + D + rb")\xc3", lambda f, a, b: f.get("u8", disp(a or b))),
    (rb"\x66\x8b(?:\x01|" + D + rb")\xc3", lambda f, a, b: f.get("i16", disp(a or b))),
    (rb"\x8d" + D + rb"\xc3", lambda f, a, b: f.method("i32 *", "return &value;", field=f"i32 value; // 0x{disp(a or b):x}", off=disp(a or b))),
    (rb"\xc7(?:\x01|\x41(.)|\x81(.{4}))" + G + rb"\xc3", lambda f, a, b, v: f.method("void ", f"value = {imm(f, v)};", field=f"i32 value; // 0x{disp(a or b):x}", off=disp(a or b))),
    (rb"\x8b\x44\x24\x04\x89(?:\x01|" + D + rb")\xc2\x04\x00", lambda f, a, b: f.method("void ", "value = v;", "i32 v", f"i32 value; // 0x{disp(a or b):x}", disp(a or b))),
    (rb"\xd9\x44\x24\x04\xd9(?:\x19|\x59(.)|\x99(.{4}))\xc2\x04\x00", lambda f, a, b: f.method("void ", "value = v;", "f32 v", f"f32 value; // 0x{disp(a or b):x}", disp(a or b))),
    (rb"\x8a\x44\x24\x04\x88(?:\x01|" + D + rb")\xc2\x04\x00", lambda f, a, b: f.method("void ", "value = v;", "u8 v", f"u8 value; // 0x{disp(a or b):x}", disp(a or b))),
]
SHAPES = [(re.compile(p, re.S), make) for p, make in SHAPES]


def write(addr, size, text, cpp):
    """The block for one function, or a reason."""
    code = PE.get_data(addr - BASE, size)
    reason = "no shape"
    for p, make in SHAPES:
        if m := p.fullmatch(code):
            f = Fn(addr, text, cpp)
            try:
                body = make(f, *m.groups())
            except Skip as e:
                reason = str(e)
                continue
            return "\n".join([*f.decls, *([""] if f.decls else []), f"// FUNCTION: LEGOBATMAN 0x{addr:08x}", body]), None
    return None, reason


def verify(path):
    """(addresses that differ, compile errors' line numbers, whether it gave a result)"""
    rel = str(path.relative_to(ROOT))
    ok, errs = compiles(path)
    if not ok:
        if LOG:
            with open(LOG, "a") as f:
                f.write("".join(l + "\n" for l in errs[:20]))
        return set(), {int(m[1]) for e in errs if (m := re.search(re.escape(path.name) + r"\((\d+)\)", e))}, False
    r = subprocess.run([sys.executable, "tools/manifest.py", "verify", "-s", rel], cwd=ROOT, capture_output=True, text=True)
    out = r.stdout + r.stderr
    if LOG:
        with open(LOG, "a") as f:
            f.write("".join(l + "\n" for l in out.splitlines() if re.match(r"DIFF|BAD|LAYOUT|LINT", l)))
    return {int(a, 16) for a in re.findall(r"^(?:DIFF|BAD|LAYOUT)\s+(?:0x)?([0-9a-f]{6,8})", out, re.M)}, set(), r.returncode == 0


def compiles(path):
    obj = ROOT / f"build/tiny-{path.stem}-{abs(hash(str(path))):x}.obj"
    r = match.cl(path, f"/FoZ:{obj}")
    obj.unlink(missing_ok=True)
    return r.returncode == 0, [l for l in (r.stdout + r.stderr).splitlines() if " error " in l]


def one_file(path, rows):
    before = path.read_text()
    blocks, why = {}, Counter()
    for addr, size in rows:
        block, reason = write(addr, size, before + "\n".join(blocks.values()), path.suffix == ".cpp")
        if block:
            blocks[addr] = block
        else:
            why[reason] += 1
    for _ in range(12):
        path.write_text(before)
        for a in sorted(blocks):
            new.insert(path, a, blocks[a])
        if not blocks:
            break
        differ, errors, ok = verify(path)
        if ok:
            break
        bad = {a for a in differ if a in blocks}
        if errors:  # the block an error line is in, or the last one before it
            lines = path.read_text().splitlines()
            for e in errors:
                near = [int(m[1], 16) for l in lines[:e + 12] if (m := re.match(r"// FUNCTION: LEGOBATMAN (0x\w+)", l)) and int(m[1], 16) in blocks]
                bad |= set(near[-1:])
        if not bad:  # an old match broke, or nothing says which: halve
            bad = set(sorted(blocks)[len(blocks) // 2:])
        why["does not match"] += len(bad)
        blocks = {a: b for a, b in blocks.items() if a not in bad}
    else:
        path.write_text(before)
        blocks = {}
    print(f"{len(blocks):4} written  {path.relative_to(ROOT)}  " + ", ".join(f"{n} {w}" for w, n in why.most_common()), flush=True)
    return len(blocks), sum(s for a, s in rows if a in blocks)


def main(args):
    if flags := {a for a in args if a.startswith("-")} - {"--list"}:
        sys.exit(__doc__ if flags & {"-h", "--help"} else f"unknown option {' '.join(flags)}")
    by, w = defaultdict(list), brief.World()
    for a in sorted(w.funcs):
        if 0 < w.size(a) <= MOST and w.status(a) == "todo" and a not in (w.claims or ()):
            file, _, sure = w.home(a).partition(" (matched neighbours ")
            if sure:
                by[file].append((a, w.size(a)))
    files = [a for a in args if not a.startswith("-")] or sorted(by)
    if "--list" in args:
        n = Counter()
        for f in files:
            text = (ROOT / f).read_text()
            for a, s in by[f]:
                block, reason = write(a, s, text, f.endswith(".cpp"))
                n[reason or "written"] += 1
                if block and len(files) < 4:
                    print(block + "\n")
        print(dict(n))
        return
    with ThreadPoolExecutor(int(os.environ.get("JOBS", 4))) as ex:
        done = list(ex.map(lambda f: one_file(ROOT / f, by[f]), files))
    print(f"{sum(n for n, _ in done)} functions, {sum(b for _, b in done)} B in {sum(n > 0 for n, _ in done)} files")


if __name__ == "__main__":
    main(sys.argv[1:])
