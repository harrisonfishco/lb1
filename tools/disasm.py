#!/usr/bin/env python3
"""tools/disasm.py ADDR [ADDR ...]: disassemble functions from orig/LEGOBatman.exe.

Annotates .rdata operands with the string, or the f32/f64 value when it is
not a string (`const 0.25f`: what an x87 or SSE instruction reads there, a
literal of the source), and call targets with their Mac name
(tools/symbols/pc-names.csv) or the annotated src/ name, through
incremental-link thunks. A switch's jump
table is printed as `table` lines: target, then the values that go there (as
they are at the `jmp` or the byte table: after the `sub`/`add` before the `cmp`).
Faster than ghidra for "what does this compile to".
"""
import csv, ctypes, math, re, struct, sys
from pathlib import Path
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(Path(__file__).resolve().parent))
import match  # noqa: E402

pe = match.open_exe()
base = pe.OPTIONAL_HEADER.ImageBase
secs = {s.Name.rstrip(b"\0").decode(): s for s in pe.sections}
rd = secs[".rdata"]
rlo, rhi = base + rd.VirtualAddress, base + rd.VirtualAddress + rd.Misc_VirtualSize

# ghidra's dump also names library code; without one, the committed game list
stats = ROOT / "ghidra/LEGOBatman.exe.stats.tsv"
sizes, names = {}, {}
for l in open(stats if stats.exists() else ROOT / "tools/symbols/functions.tsv"):
    if not l.startswith("#"):
        a, s, *_, n = l.rstrip("\n").split("\t")
        sizes[int(a, 16)] = int(s)
        names[int(a, 16)] = n
if match.VERSION == "gog":
    sizes.update(pe.table.differ)
for r in csv.DictReader(open(ROOT / "tools/symbols/pc-names.csv")):
    names[int(r["pc_addr"], 16)] = r["demangled"]
for f in ROOT.glob("src/**/*.c*"):
    t = f.read_text()
    for m in re.finditer(r"//\s*FUNCTION:\s*LEGOBATMAN\s+0x([0-9a-fA-F]+)\n(?:\s*//.*\n)*\s*([^\n{;]+)", t):
        names[int(m.group(1), 16)] = m.group(2).strip()

def string_at(va):
    d = pe.get_data(va - base, 200)
    s = d[:d.find(b"\0")]
    text = len(s) >= 2 and all(32 <= c < 127 or c in b"\t\r\n" for c in s)
    return s.decode().replace("\n", "\\n").replace("\r", "\\r").replace("\t", "\\t") if text else None

def constant(i, v):
    """The literal that float instruction `i` reads at .rdata address v, as C writes it."""
    m = re.search(rf"\b([dq]word) ptr \[{v:#x}\]", i.op_str)
    if not m or not (i.mnemonic.startswith("f") and not i.mnemonic.startswith("fi")
                     or i.mnemonic.endswith(("ss", "sd")) and not i.mnemonic.startswith("cvtsi")):
        return None
    kind = "<f" if m[1] == "dword" else "<d"
    x = struct.unpack(kind, pe.get_data(v - base, struct.calcsize(kind)))[0]
    if not math.isfinite(x):
        return None
    back = ctypes.c_float if kind == "<f" else ctypes.c_double
    digits = next((d for p in range(1, 17) if back(float(d := f"{x:.{p}g}")).value == x), f"{x:.17g}")
    return repr(float(digits)) + ("f" if kind == "<f" else "")

def through(v):
    """Where a jmp thunk leads; any other address as it is."""
    d = pe.get_data(v - base, 5) if v not in names else b""
    return v + 5 + struct.unpack("<i", d[1:])[0] if d[:1] == b"\xe9" else v

def tables(insns, addr, end):
    """[(address, end, line)] of the jump tables `insns` go through."""
    out, bytemap, last = [], None, None
    for i in insns:
        if i.mnemonic == "cmp" and (m := re.search(r", (0x[0-9a-f]+|\d+)$", i.op_str)):
            last = int(m[1], 0)
        elif i.mnemonic == "movzx" and (m := re.search(r"byte ptr \[e\w\w \+ (0x[0-9a-f]+)\]", i.op_str)) and addr < int(m[1], 16) < end:
            bytemap = int(m[1], 16)
        elif i.mnemonic == "jmp" and (m := re.search(r"\[e\w\w\*4 \+ (0x[0-9a-f]+)\]", i.op_str)) and last is not None:
            at, count = int(m[1], 16), last + 1
            if not addr < at < end:
                continue
            index = list(pe.get_data(bytemap - base, count)) if bytemap else list(range(count))
            slots = max(index) + 1
            to = struct.unpack(f"<{slots}I", pe.get_data(at - base, slots * 4))
            if not all(addr <= t < end for t in to):
                continue
            cases = {}
            for value, slot in enumerate(index):
                cases.setdefault(to[slot], []).append(str(value))
            out.append((at, at + slots * 4, f"table of the jmp at {i.address:08x}: "
                        + "  ".join(f"0x{t:x}: {','.join(v)}" for t, v in cases.items())))
            if bytemap:
                out.append((bytemap, bytemap + count, ""))
            bytemap = None
    return out

md = Cs(CS_ARCH_X86, CS_MODE_32)
for arg in sys.argv[1:]:
    addr = int(arg, 16)
    # up to the next known start (ghidra's or an annotation), stopping at the
    # first int3: ghidra's own size can be short (tail jumps) or merged
    nxt = min((a for a in names if a > addr), default=addr + 0x4000)
    body = pe.get_data(addr - base, min(nxt - addr, 0x4000))
    insns = []
    for i in md.disasm(body, addr):
        if i.mnemonic == "int3":   # padding: the function ended
            break
        insns.append(i)
    size = (insns[-1].address + insns[-1].size - addr) if insns else 0
    if found := tables(insns, addr, addr + len(body)):  # data after the code, not instructions
        size = max(e for _, e, _ in found) - addr
        insns = [i for i in insns if i.address + i.size <= min(a for a, _, _ in found)]
    note = "" if sizes.get(addr) in (None, size) else f"  (ghidra: {sizes[addr]} B)"
    print(f"=== {addr:08x}  {size} B  {names.get(addr, '')}{note}")
    for i in insns:
        extra = ""
        for m in re.finditer(r"0x([0-9a-f]{6,8})", i.op_str):
            v = int(m.group(1), 16)
            if i.mnemonic in ("call", "jmp") and (to := through(v)) != v:
                extra += f"  ; thunk of 0x{to:x} {names.get(to, '')}"
            elif i.mnemonic == "call" and v in names:
                extra += f"  ; {names[v]}"
            elif rlo <= v < rhi:
                if c := constant(i, v):
                    extra += f"  ; const {c}"
                elif s := string_at(v):
                    extra += f'  ; "{s}"'
                else:
                    d = pe.get_data(v - base, 8)
                    extra += f"  ; f32={struct.unpack('<f', d[:4])[0]!r} f64={struct.unpack('<d', d)[0]!r}"
        print(f"{i.address:08x}  {i.bytes.hex():<20} {i.mnemonic} {i.op_str}{extra}")
    for _, _, line in found:
        if line:
            print(line)
