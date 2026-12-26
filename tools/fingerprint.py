#!/usr/bin/env python3
"""Structural differences of a function: the facts register allocation and
instruction order cannot change.

    tools/fingerprint.py 0x0041de50 [ADDR|NAME ...]   each function's differences
    tools/fingerprint.py                              every STUB, then a table by group

A match score can fall when one of several defects is fixed, because registers
shift. These facts do not, so they say better what is still wrong:

  calls     direct calls and tail jumps that leave the function, imports, and
            indirect calls by form ("[reg+0x10]", "reg")
  branches  number of conditional branches, number of returns
  fields    accesses through a non-stack base register as (offset, size, read or
            write); `lea` is counted apart
  globals   accesses to globals as (name, size, read or write), constants by value
  frame     the `sub esp, N` of the prologue and the callee-saved registers pushed

Each function falls in the first group whose rule applies:

  A  calls differ, or the number of conditional branches or returns
  B  same calls and branches, but a field or global access count differs
  C  none of those, but the frame size, the saved registers or the mnemonics differ
  D  the same instructions: only their order or registers differ

The distance adds the calls and accesses one side has more often than the other,
|branch delta| + |return delta|, 1 when the frame size differs and the saved
registers only one side pushes. It is 0 in group D.

Symbols are resolved to the original's addresses as tools/reloccheck.py does; a
call or global of ours that has no address pairs with one of the original's
that nothing else matches. Run a full `make match` first, or the names that
other files define stay unresolved.

Ported from saga-pc's tools/matching/fingerprint.py (GPL-3.0,
https://github.com/opensagadev/saga-pc): the facts, groups and distance are
theirs. saga-pc compares linked bytes; we resolve relocations instead.
"""
import collections
import os
import re
import shutil
import struct
import subprocess
import sys
from pathlib import Path

import pefile
from capstone import CS_AC_WRITE
from capstone.x86 import X86_OP_IMM, X86_OP_MEM, X86_OP_REG, X86_REG_EBP, X86_REG_ESP

sys.path.insert(0, str(Path(__file__).resolve().parent))
import coff  # noqa: E402
import diffclass  # noqa: E402
import match  # noqa: E402
import reloccheck  # noqa: E402

GROUPS = "ABCD"
SIZES = {1: "byte", 2: "word", 4: "dword", 6: "fword", 8: "qword", 10: "tword", 16: "xmmword"}
FPU_STORES = {"fst", "fstp", "fist", "fistp", "fisttp", "fbstp", "fnstcw", "fstcw", "fnstsw", "fstsw",
              "fnstenv", "fstenv", "fnsave", "fsave"}
SAVED = ("ebx", "esi", "edi", "ebp")
PARTS = {"ebx": "ebx", "bx": "ebx", "bl": "ebx", "bh": "ebx", "esi": "esi", "si": "esi", "edi": "edi",
         "di": "edi", "ebp": "ebp", "bp": "ebp"}
# an unannotated extern whose name says where it is
ADDRESS_NAME = re.compile(r"(?:FUN|Unk|unk|DAT)_?0*([4-9a-f][0-9a-f]{5})(?!\w)")
# CRT helpers cl calls on its own, under the names our objects give them
HELPERS = {0x73c990: "__ftol2_sse", 0x73ca3b: "@__security_check_cookie@4", 0x73cb80: "_memset",
           0x73cc00: "__allshl"}


def undecorate(name):
    """The C name of a symbol, also of a Windows API we declared with C++ linkage."""
    if mangled := re.match(r"\?(\w+)@@YG", name):
        return mangled[1]
    return re.sub(r"@\d+$", "", name).lstrip("_@")


class Symbols:
    """What an address of the original or a symbol of ours stands for, so that
    both sides compare. An identity is an address, or a tagged tuple."""

    def __init__(self, checker, exe):
        self.checker, self.exe = checker, exe
        exe.pe.parse_data_directories(directories=[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_IMPORT"]])
        self.imports = {i.address: i.name.decode() for e in exe.pe.DIRECTORY_ENTRY_IMPORT
                        for i in e.imports if i.name}
        self.import_names = set(self.imports.values())
        rdata = next(s for s in exe.pe.sections if s.Name.startswith(b".rdata"))
        self.rdata = range(exe.base + rdata.VirtualAddress,
                           exe.base + rdata.VirtualAddress + rdata.Misc_VirtualSize)
        self.names = {a: n for n, found in checker.glob.items() for a in found} | match.load_names() | HELPERS
        self.shared = {n for n, k in collections.Counter(self.names.values()).items() if k > 1}

    def address(self, va, size=0):
        """Identity of the original's `va`; `size` bytes of read-only data count by value."""
        va = self.exe.thunk(va)
        if va in self.imports:
            return "import", self.imports[va]
        if not size:
            head = self.exe.read(va, 6)
            if head[:2] == b"\xff\x25" and (slot := struct.unpack_from("<I", head, 2)[0]) in self.imports:
                return "import", self.imports[slot]
        elif va in self.rdata:
            return "const", self.exe.read(va, size)
        return va

    def ours(self, tu, sym, addend, size):
        """Identity of our symbol plus addend; ("?", name) when nothing says where it is."""
        raw = sym.name
        if raw.startswith("__imp_"):
            return "import", undecorate(raw[len("__imp_"):])
        if raw.startswith("__real@"):
            return "const", bytes.fromhex(raw[len("__real@"):])[::-1]
        if raw.startswith(("??_C@", "$SG")) and sym.section_idx > 0:
            text = reloccheck.literal(tu.secs, sym, addend)
            return "const", text[:size] if size else text
        found = self.checker.resolve(tu, sym)
        if isinstance(found, str):
            name = tu.dem.get(raw, raw)
            if hexed := ADDRESS_NAME.search(name):
                found = int(hexed[1], 16)
            elif undecorate(raw) in self.import_names:
                return "import", undecorate(raw)
            else:
                return "?", name
        return self.address(found + addend, size)

    def show(self, key):
        if isinstance(key, int):
            name = self.names.get(key)
            return f"{name} (0x{key:08x})" if name in self.shared else name or f"0x{key:08x}"
        kind, value = key
        if kind == "import":
            return f"[{value}]"
        if kind == "through":
            return f"through {self.show(value)}"
        if kind == "indirect":
            return f"indirect {value}"
        if kind == "const":
            if len(value) in (4, 8):
                return f"const {struct.unpack('<f' if len(value) == 4 else '<d', value)[0]!r} ({value.hex()})"
            return f"const {value!r}"
        return match.untemplate(value)


def _form(mem, is_global):
    form = "reg" if mem.base else ""
    if mem.index:
        form += ("+" if form else "") + f"reg*{mem.scale}"
    if is_global:
        form += "+global"
    elif mem.disp:
        form += f"{'+' if mem.disp >= 0 else ''}{hex(mem.disp)}"
    return f"[{form}]"


def features(code, va, refer):
    """Structural facts of one body at `va`. `refer(instruction, at, value, size)`
    is the identity named by the 4-byte field at offset `at` of an instruction,
    None for a plain number, ("local", address) inside the function."""
    instructions = list(match.MD.disasm(bytes(code), va))

    def operand(i, op):
        return refer(i, i.disp_offset, op.mem.disp & 0xffffffff, op.size) if i.disp_size == 4 else None

    def local(identity):
        return isinstance(identity, tuple) and identity[0] == "local"

    # jump and index tables follow the code: decode nothing from the first one on
    tables = [found[1] for i in instructions for op in i.operands
              if op.type == X86_OP_MEM and local(found := operand(i, op))]
    end = min(tables, default=va + len(code))
    calls, fields, globals_ = collections.Counter(), collections.Counter(), collections.Counter()
    facts = {"calls": calls, "branches": 0, "returns": 0, "fields": fields, "globals": globals_,
             "frame": 0, "saved": [], "instructions": 0, "x87": 0, "mix": collections.Counter()}
    frame_pointer, prologue, written = False, True, set()
    for i in instructions:
        if i.address + i.size > end:
            break
        mnemonic, operands = i.mnemonic, i.operands
        facts["instructions"] += 1
        facts["mix"][mnemonic] += 1
        if mnemonic in ("call", "jmp") and len(operands) == 1:
            prologue = False
            op = operands[0]
            if op.type == X86_OP_IMM:
                target = refer(i, i.imm_offset, op.imm & 0xffffffff, 0)
                if local(target):
                    target = target[1] if mnemonic == "call" else None
                if target is not None:
                    calls[target] += 1
                continue
            target = None
            if op.type == X86_OP_MEM and i.disp_size == 4:
                target = refer(i, i.disp_offset, op.mem.disp & 0xffffffff, 0)
            if op.type == X86_OP_MEM and not op.mem.base and not op.mem.index:
                if target is not None:
                    imported = isinstance(target, tuple) and target[0] == "import"
                    calls[target if imported else ("through", target)] += 1
            elif op.type == X86_OP_MEM and not op.mem.base:
                pass  # switch through a jump table
            else:
                form = "reg" if op.type == X86_OP_REG else _form(op.mem, target is not None)
                calls[("indirect", form if mnemonic == "call" else "jmp " + form)] += 1
            continue
        if mnemonic.startswith(("j", "loop")):
            prologue = False
            facts["branches"] += 1
            continue
        if mnemonic.startswith("ret"):
            facts["returns"] += 1
            continue
        if mnemonic.startswith("f"):
            facts["x87"] += 1
        if prologue:
            if (mnemonic == "push" and operands[0].type == X86_OP_REG
                    and PARTS.get(i.reg_name(operands[0].reg)) in SAVED
                    and PARTS[i.reg_name(operands[0].reg)] not in written):
                facts["saved"].append(PARTS[i.reg_name(operands[0].reg)])
            elif (mnemonic == "sub" and operands[0].type == X86_OP_REG and operands[0].reg == X86_REG_ESP
                    and operands[1].type == X86_OP_IMM and not facts["frame"]):
                facts["frame"] = operands[1].imm
            if mnemonic == "mov" and [op.reg for op in operands] == [X86_REG_EBP, X86_REG_ESP]:
                frame_pointer = True
            written.update(PARTS[i.reg_name(r)] for r in i.regs_access()[1] if i.reg_name(r) in PARTS)
        for op in operands:
            if op.type != X86_OP_MEM or i.reg_name(op.mem.segment) in ("fs", "gs"):
                continue
            mem = op.mem
            if mem.base == X86_REG_ESP or (mem.base == X86_REG_EBP and frame_pointer):
                continue
            target = operand(i, op)
            if local(target):
                continue
            if mnemonic == "lea":
                if mem.base and target is None:
                    fields[("lea", mem.disp)] += 1
                continue
            access = "write" if op.access & CS_AC_WRITE or mnemonic in FPU_STORES else "read"
            if target is None and mem.base:
                fields[(mem.disp, op.size, access)] += 1
            else:
                key = mem.disp & 0xffffffff if target is None else target
                globals_[(key, op.size, access, bool(mem.base or mem.index))] += 1
    return facts


def unpaired(retail, ours, identity, shape, show):
    """(retail - ours, ours - retail), after pairing what of ours has no address
    with the original's leftovers of the same shape, those of its name first."""
    only, extra = retail - ours, ours - retail
    for key in extra:
        target = identity(key)
        if not (isinstance(target, tuple) and target[0] == "?"):
            continue

        def rank(other):
            theirs = show(identity(other)).split(" (0x")[0]
            return not re.search(rf"(?<!\w){re.escape(theirs)}(?!\w)", target[1]), repr(other)

        for other in sorted(only, key=rank):
            if shape(other) == shape(key):
                n = min(extra[key], only[other])
                extra[key] -= n
                only[other] -= n
    return +only, +extra


def _call_target(key):
    return key[1] if isinstance(key, tuple) and key[0] == "through" else key


def compare(retail, ours, show):
    """(group, distance, difference lines) of two features()."""
    lines, distance = [], 0
    calls = unpaired(retail["calls"], ours["calls"], _call_target,
                     lambda k: isinstance(k, tuple) and k[0] == "through", show)
    for side, counter in zip(("original", "ours"), calls):
        for key, count in sorted(counter.items(), key=lambda item: (-item[1], show(item[0]))):
            lines.append(f"only {side} calls {show(key)}" + (f" x{count}" if count > 1 else ""))
            distance += count
    for key, label in (("branches", "conditional branches"), ("returns", "returns")):
        if retail[key] != ours[key]:
            lines.append(f"{label}: original {retail[key]}, ours {ours[key]}")
            distance += abs(retail[key] - ours[key])
    group = "A" if lines else None

    accesses = []
    only, extra = unpaired(retail["globals"], ours["globals"],
                           lambda k: k[0], lambda k: k[1:], show)
    for side, counter in (("original", only), ("ours", extra)):
        for (target, size, access, indexed), count in counter.items():
            accesses.append((count, f"only {side} {access}s global {show(target)}{'[]' if indexed else ''} "
                                    f"{SIZES.get(size, size)}"))
    for side, counter in (("original", retail["fields"] - ours["fields"]),
                          ("ours", ours["fields"] - retail["fields"])):
        for key, count in counter.items():
            offset = key[1] if key[0] == "lea" else key[0]
            offset = f"-0x{-offset:x}" if offset < 0 else f"+0x{offset:x}"
            what = f"takes &field {offset}" if key[0] == "lea" else f"{key[2]}s field {offset} {SIZES.get(key[1], key[1])}"
            accesses.append((count, f"only {side} {what}"))
    for count, text in sorted(accesses, key=lambda row: (-row[0], row[1])):
        lines.append(text + (f" x{count}" if count > 1 else ""))
        distance += count
    group = group or ("B" if accesses else None)

    before = len(lines)
    if retail["frame"] != ours["frame"]:
        lines.append(f"frame: original 0x{retail['frame']:x}, ours 0x{ours['frame']:x}")
        distance += 1
    saved = collections.Counter(retail["saved"]), collections.Counter(ours["saved"])
    for side, counter in (("original", saved[0] - saved[1]), ("ours", saved[1] - saved[0])):
        if counter:
            lines.append(f"only {side} saves {' '.join(sorted(counter.elements()))}")
            distance += sum(counter.values())
    if retail["mix"] != ours["mix"]:
        parts = []
        for side, counter in (("original", retail["mix"] - ours["mix"]), ("ours", ours["mix"] - retail["mix"])):
            if counter:
                top = sorted(counter.items(), key=lambda item: (-item[1], item[0]))[:6]
                parts.append(f"only {side} " + " ".join(f"{m} x{n}" if n > 1 else m for m, n in top)
                             + (" ..." if len(counter) > 6 else ""))
        lines.append("mnemonics: " + "; ".join(parts))
    return group or ("C" if len(lines) > before else "D"), distance, lines


class Project:
    """The named functions, built as the working tree has them, and what they refer to."""

    def __init__(self, srcs):
        match.compile_all(srcs)
        self.tus = {}
        for src in srcs:
            try:
                self.tus[src] = reloccheck.TU(src, match.compile_tu(src))
            except SystemExit:
                pass
        others = [reloccheck.TU(src, match.obj_path(src)) for src in reloccheck.sources()
                  if src not in self.tus and match.annotations(src) and match.obj_path(src).exists()]
        reloccheck.demangle_all(list(self.tus.values()))
        self.exe, self.original = reloccheck.Exe(), diffclass.Original()
        self.symbols = Symbols(reloccheck.Checker([*self.tus.values(), *others], self.exe), self.exe)

    def function(self, src, addr, name):
        """(original features, our features, exact, size) of one annotated function;
        LookupError when ours is not compiled."""
        tu = self.tus.get(src)
        if tu is None:
            raise LookupError("file does not compile")
        symbol = tu.symbol(addr, name)
        section = tu.secs[symbol.section_idx - 1]
        code = section.content[symbol.value:]
        fields = {r.address - symbol.value: r.symbol for r in section.relocations
                  if r.address >= symbol.value and r.type in (coff.DIR32, coff.REL32)}
        size = self.original.size(addr, len(code))
        original = self.exe.read(addr, size).rstrip(diffclass.PAD)
        exact = self.original.exact(addr, code, fields)

        def theirs(i, at, value, n):
            if addr <= value < addr + len(original):
                return "local", value
            return self.symbols.address(value, n) if match.IMG_LO <= value < match.IMG_HI else None

        def ours(i, at, value, n):
            offset = i.address - addr + at
            if offset not in fields:
                return None
            sym = fields[offset]
            addend = struct.unpack_from("<i", code, offset)[0]
            if sym.section_idx == symbol.section_idx:
                return "local", addr + sym.value - symbol.value + addend
            return self.symbols.ours(tu, sym, addend, n)

        return features(original, addr, theirs), features(code, addr, ours), exact, size


def committed(selector):
    """Print `committed DISTANCE SCORE` (tools/idiomscan.py's score) of the body HEAD has for a function,
    compiled in today's file; nothing when the function still reads the same, HEAD has no body of it, or
    that body no longer compiles here. tools/lb.py holds each round against it."""
    sys.path.insert(0, str(Path(__file__).resolve().parent / "loop"))
    import attempt
    import idiomscan
    (src, addr, name, _), = diffclass.targets([selector])
    old = subprocess.run(["git", "show", f"HEAD:{src.relative_to(match.ROOT).as_posix()}"], cwd=match.ROOT,
                         capture_output=True)
    if old.returncode:
        return 0
    old, now = old.stdout.decode("latin-1"), src.read_text(encoding="latin-1")
    try:
        a, _, b = attempt.span(old, addr)
    except (ValueError, LookupError):
        return 0
    c, _, d = attempt.span(now, addr)
    if old[a:b] == now[c:d]:
        return 0
    work = match.BUILD / "committed" / str(os.getpid())
    work.mkdir(parents=True, exist_ok=True)
    copy, obj = work / src.name, work / "out.obj"
    try:
        copy.write_text(now[:c] + old[a:b] + now[d:], encoding="latin-1")
        if attempt.cl(src, copy, f"/FoZ:{obj}").returncode:
            return 0
        project = Project([src])
        project.tus[src] = reloccheck.TU(src, obj)
        reloccheck.demangle_all([project.tus[src]])
        retail, ours, exact, _ = project.function(src, addr, name)
        distance = 0 if exact else compare(retail, ours, project.symbols.show)[1]
        score = idiomscan.analyse(project.original, {src: match.functions_in_obj(obj)}, src, addr, name)[0]
        print(f"committed {distance} {score:.1f}")
    finally:
        shutil.rmtree(work, ignore_errors=True)
    return 0


def main(argv):
    if argv[1:] == ["--committed"]:
        return committed(argv[0])
    found = diffclass.targets(argv)
    if not found:
        sys.exit("no annotated function matches " + " ".join(argv))
    project = Project(sorted({src for src, *_ in found}))
    counts, sizes = collections.Counter(), collections.Counter()
    for src, addr, name, _ in found:
        rel = src.relative_to(match.ROOT)
        try:
            retail, ours, exact, size = project.function(src, addr, name)
        except LookupError as error:
            counts["not compiled"] += 1
            print(f"{addr:08x}  -  {name}: {str(error).split(': ', 1)[-1]}   [{rel}]")
            continue
        if exact:
            counts["exact"] += 1
            print(f"{addr:08x}  exact  {name}   [{rel}]")
            continue
        group, distance, lines = compare(retail, ours, project.symbols.show)
        counts[group] += 1
        sizes[group] += size
        print(f"{addr:08x}  group {group}  distance {distance:3}  {name}  (instructions "
              f"{retail['instructions']}/{ours['instructions']}, x87 {retail['x87']}/{ours['x87']} "
              f"original/ours)   [{rel}]")
        if argv:
            for line in lines:
                print(f"  {line}")
    if len(found) > 1:
        print()
        for group in GROUPS:
            print(f"{group} {counts[group]:6} functions {sizes[group]:9} bytes")
        for key in ("exact", "not compiled"):
            if counts[key]:
                print(f"{key} {counts[key]}")
    return 0


if __name__ == "__main__":
    if any(a.startswith("-") and a != "--committed" for a in sys.argv[1:]):
        sys.exit(__doc__)
    sys.exit(main(sys.argv[1:]))
