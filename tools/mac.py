#!/usr/bin/env python3
"""The Mac twin of a PC function: its names, original source file and readable
disassembly, from orig/donors/mac/LEGO Batman (beside $EXE).

  tools/mac.py ADDR          twin's disassembly, targets and constants named
  tools/mac.py mac:0x2196ca  same, by Mac address
  tools/mac.py --stubs       table of the open stubs on origin/main
  tools/mac.py --all         (re)write build/mac/ADDR.s for every paired stub

GCC inlines differently from VC8, and the pairing of a PC address can be wrong:
the header line says how the pair was found. Where the two differ, the PC exe
decides. The output is disassembly of the game: never commit it.

Every answer is kept in build/mac/ (`<pc address>.s`, `mac_<address>.s`): read the
file instead of running this. The parsed binaries are in build/mac/scan.pickle,
rebuilt when an exe or the function list changes; the texts are rewritten when
pc-names.csv or this script changes.
"""
import os, sys

TOP = os.path.dirname(os.path.dirname(os.path.realpath(__file__)))
CACHE = os.path.join(TOP, "build", "mac")
os.environ.setdefault("EXE", os.path.join(TOP, "orig", "LEGOBatman.exe"))
MACBIN = os.path.join(os.path.dirname(os.environ["EXE"]), "donors", "mac", "LEGO Batman")
if not os.path.isfile(MACBIN):
    sys.exit(f"mac.py: no Mac binary at {MACBIN!r} (the unstripped macOS 1.0.1 build, see tools/macnames.py)")


def stamp(*paths):
    return " ".join(f"{s.st_mtime_ns}:{s.st_size}" for s in map(os.stat, paths))


SCAN_KEY = stamp(os.environ["EXE"], MACBIN, os.path.join(TOP, "tools/symbols/functions.tsv"),
                 os.path.join(TOP, "tools/symbols/mac-1.0.1.nm"), os.path.join(TOP, "tools/macnames.py"), __file__)
TEXT_KEY = f"# {SCAN_KEY} {stamp(os.path.join(TOP, 'tools/symbols/pc-names.csv'))}\n"


def target(arg):
    """The cache file that answers `arg`, or None."""
    try:
        if arg.startswith("mac:") or int(arg, 16) < 0x400000:  # a PC address is at least 0x401000
            return os.path.join(CACHE, f"mac_{int(arg.removeprefix('mac:'), 16):x}.s")
        return os.path.join(CACHE, f"{int(arg, 16):08x}.s")
    except ValueError:
        return None


def replay(path):
    """Print a cached answer if it is current."""
    try:
        with open(path) as f:
            if f.readline() != TEXT_KEY:
                return False
            sys.stdout.write(f.read())
    except FileNotFoundError:
        return False
    return True


if __name__ == "__main__" and len(sys.argv) == 2 and (path := target(sys.argv[1])):
    try:
        if replay(path):
            sys.exit()
    except BrokenPipeError:
        os._exit(0)

import bisect, contextlib, csv, fcntl, io, pickle, re, struct, subprocess
from pathlib import Path

ROOT = Path(TOP)
sys.path.insert(0, str(ROOT / "tools"))
import macnames
from capstone.x86 import X86_OP_IMM, X86_OP_MEM, X86_OP_REG

macnames.MAC = Path(MACBIN)
NM = ROOT / "build/mac-stabs.nm"
INDIRECT = ROOT / "build/mac-indirect.txt"
STRONG = ("confirmed", "strings", "calls")
MANUAL = {0x592b00: (0x233108, "by hand: same FixedString argument, quote/comma/space/CR tests and file calls"),
          0x667c60: (0x2bc674, "by hand (workers): GizFlock_UpdateBoids"),
          0x6696e0: (0x2bc674, "by hand (workers): GizFlock_UpdateBoids"),
          0x6f9060: (0x17e7b8, "by hand (workers): NuInstSurfGeom::Render"),
          0x6afa10: (0x245f3c, "by hand (workers)")}
md = macnames.md


def cached(path, argv):
    if not path.exists():
        path.write_bytes(subprocess.run(argv + [str(macnames.MAC)], capture_output=True, check=True).stdout)
    return path.read_text(errors="replace").splitlines()


def reader(chunks):
    """side.read over [(address, bytes)] (lief copies a whole section on every access)."""
    def read(va, n):
        for lo, data in chunks:
            if lo <= va < lo + len(data):
                return data[va - lo:va - lo + n]
        return b""
    return read


class Mac:
    def __init__(self):
        self.side = macnames.load_mac()
        self.size = {a: s for a, s, _ in self.side.funcs}
        self.raw = {a: n for a, _, n in self.side.funcs}
        self.unit, self.units, self.statics, local = {}, {}, {}, set()
        symbols, unit, fun = {}, None, None
        for line in cached(NM, ["llvm-nm", "-a", "-p"]):
            p = line.split(None, 5)
            if len(p) < 3:
                continue
            if p[1] != "-":
                if len(p) == 3 and p[1] in "TtDdSsBbA":
                    addr = int(p[0], 16)
                    symbols[addr] = p[2]
                    if p[1] == "t":
                        local.add(addr)
                continue
            kind, name = p[4], p[5].strip() if len(p) > 5 else ""
            if kind == "SO":
                if name and not name.endswith("/"):
                    unit = re.sub(r".*/Development/", "", name)
                    unit = re.sub(r"^.*?\.\./", "", unit)
                elif not name:
                    unit = None
            elif kind == "FUN":
                if name:
                    fun = int(p[0], 16)
                    self.unit[fun] = unit
                    self.units.setdefault(unit, []).append(fun)
                else:
                    self.size[fun] = int(p[0], 16)
            elif kind == "STSYM":
                addr = int(p[0], 16)
                self.statics[addr] = unit
                symbols.setdefault(addr, name)
        # some files (creature, move, hub_batman, ...) have no external symbol at all: there `t` says nothing
        public = {u for u, funs in self.units.items() if any(f not in local for f in funs)}
        self.local = {a for a in local if self.unit.get(a) in public or a not in self.unit}
        binary = macnames.lief.MachO.parse(str(macnames.MAC))  # must outlive its sections
        self.sections = [(s.virtual_address, s.virtual_address + s.size, s.name) for s in binary.at(0).sections]
        self.chunks = [(s.virtual_address, bytes(s.content)) for s in binary.at(0).sections]
        self.side.read = reader(self.chunks)
        self.imports = {}
        for line in cached(INDIRECT, ["llvm-objdump", "--macho", "--indirect-symbols"]):
            p = line.split()
            if len(p) == 3 and p[0].startswith("0x") and p[2] != "LOCAL":
                self.imports[int(p[0], 16)] = p[2]
        names = list(dict.fromkeys(list(symbols.values()) + list(self.imports.values()) + list(self.raw.values())))
        plain = macnames.demangle(names)
        self.pretty = {n: (d if d != n else n[1:] if n.startswith("_") else n) for n, d in plain.items()}
        self.symbols = {a: self.pretty[n] for a, n in symbols.items()}
        self.data = sorted(a for a in self.symbols if self.section(a) not in ("__text", None))
        self.side.scan()

    def name(self, addr):
        return self.symbols.get(addr) or self.pretty.get(self.raw.get(addr, ""), f"{addr:#x}")

    def short(self, addr):
        return re.sub(r"\(.*", "", self.name(addr)).split(" ")[-1]

    def section(self, va):
        for lo, hi, name in self.sections:
            if lo <= va < hi:
                return name
        return None

    def describe(self, va):
        """Text for a data or code address, or None if it is in no section."""
        section = self.section(va)
        if section is None:
            return None
        if section == "__cstring":
            return repr(self.side.read(va, 200).split(b"\0")[0].decode("latin-1"))
        if section == "__literal4":
            return f"{struct.unpack('<f', self.side.read(va, 4))[0]:g}f"
        if section == "__literal8":
            return f"{struct.unpack('<d', self.side.read(va, 8))[0]:g} (double)"
        if section == "__literal16":
            return self.side.read(va, 16).hex(" ", 4)
        if va in self.imports:
            target = self.imports[va]
            return self.pretty[target]
        if va in self.symbols:
            return self.symbols[va] + (" (static)" if va in self.statics else "")
        if section == "__text":
            return None
        i = bisect.bisect_right(self.data, va) - 1
        if i >= 0 and self.section(self.data[i]) == section and va - self.data[i] < 0x40000:
            base = self.data[i]
            return f"{self.symbols[base]}+{va - base:#x}" + (" (static)" if base in self.statics else "")
        return f"{section}:{va:#x}"

    def disasm(self, addr):
        """[(address, text, note)], branch targets, data symbols used, calls."""
        insns = list(md.disasm(self.side.read(addr, self.size[addr]), addr))
        at = {i.address: k for k, i in enumerate(insns)}
        targets = {i.operands[0].imm for i in insns
                   if i.mnemonic.startswith("j") and i.operands[0].type == X86_OP_IMM and i.operands[0].imm in at}
        leaders = sorted({addr} | targets | {insns[k + 1].address for k, i in enumerate(insns[:-1])
                                             if i.mnemonic.startswith(("j", "ret"))})
        ends = dict(zip(leaders, leaders[1:] + [addr + self.size[addr]]))
        notes, used, calls = {}, {}, []

        def step(state, k):
            """Run one instruction over {register or frame slot: value}; return its note."""
            i = insns[k]
            ops = i.operands
            if i.mnemonic == "call" and ops[0].type == X86_OP_IMM:
                target = ops[0].imm
                if target == i.address + i.size:
                    return None
                if target in self.side.pc_thunks:
                    state[md.reg_name(self.side.pc_thunks[target])] = ("a", i.address + i.size)
                    return None
                for reg in ("eax", "ecx", "edx"):
                    state.pop(reg, None)
                calls.append(target)
                return self.describe(target) or f"{target:#x}"
            if i.mnemonic == "pop" and k and insns[k - 1].mnemonic == "call" \
                    and insns[k - 1].operands[0].type == X86_OP_IMM and insns[k - 1].operands[0].imm == i.address:
                state[i.op_str] = ("a", i.address)
                return None
            note, address = None, None
            for op in ops:
                if op.type == X86_OP_MEM:
                    base = md.reg_name(op.mem.base) if op.mem.base else None
                    index = f" + {md.reg_name(op.mem.index)}*{op.mem.scale}" if op.mem.index else ""
                    value = state.get(base)
                    if value and value[0] == "a":
                        address = (value[1] + op.mem.disp) & 0xFFFFFFFF
                    elif base is None and self.section(op.mem.disp & 0xFFFFFFFF):
                        address = op.mem.disp & 0xFFFFFFFF
                    elif value and value[0] == "n":
                        note = f"{value[1]}{f'+{op.mem.disp:#x}' if op.mem.disp else ''}{index}"
                    if address is not None:
                        text = self.describe(address)
                        if text:
                            used[address] = text
                            note = text + index
                elif op.type == X86_OP_IMM and not i.mnemonic.startswith("j"):
                    va = op.imm & 0xFFFFFFFF
                    if va > 0x10000 and self.section(va):
                        note = self.describe(va)
                        used[va] = note
            # effect on the tracked values
            new = None
            if len(ops) == 2 and i.mnemonic in ("mov", "lea"):
                dst, src = ops
                if i.mnemonic == "lea":
                    new = ("a", address) if address is not None else None
                elif src.type == X86_OP_REG:
                    new = state.get(md.reg_name(src.reg))
                elif src.type == X86_OP_MEM:
                    slot = self.slot(src)
                    if slot in state:
                        new = state[slot]
                    elif address in self.imports:
                        real = struct.unpack("<I", self.side.read(address, 4))[0]
                        new = ("a", real) if self.section(real) else ("n", self.pretty[self.imports[address]])
                    elif address is not None and self.section(address) == "__pointers":
                        real = struct.unpack("<I", self.side.read(address, 4))[0]
                        new = ("a", real)
                if dst.type == X86_OP_MEM:
                    slot = self.slot(dst)
                    if slot:
                        value = state.get(md.reg_name(src.reg)) if src.type == X86_OP_REG else None
                        state.pop(slot, None)
                        if value:
                            state[slot] = value
                    return note
            for reg in i.regs_access()[1]:
                state.pop(md.reg_name(reg), None)
            if new and ops[0].type == X86_OP_REG:
                state[md.reg_name(ops[0].reg)] = new
            return note

        entry, outs, queue = {addr: {}}, {}, [addr]

        def flow():
            while queue:
                start = queue.pop()
                state, k = dict(entry[start]), at[start]
                while k < len(insns) and insns[k].address < ends[start]:
                    step(state, k)
                    k += 1
                last = insns[k - 1]
                following = []
                if last.mnemonic.startswith("j") and last.operands[0].type == X86_OP_IMM:
                    following.append(last.operands[0].imm)
                if last.mnemonic not in ("jmp", "ret") and k < len(insns):
                    following.append(insns[k].address)
                outs[start] = state
                for target in following:
                    if target not in ends:
                        continue
                    old = entry.get(target)
                    merged = dict(state) if old is None else {key: v for key, v in old.items() if state.get(key) == v}
                    if merged != old:
                        entry[target] = merged
                        queue.append(target)

        flow()
        # jump-table targets have no visible predecessor: give them what the indirect jumps hold
        jumps = [outs[s] for s in outs if any(insns[at[a]].mnemonic == "jmp" and insns[at[a]].operands[0].type != X86_OP_IMM
                                              for a in at if s <= a < ends[s])]
        for start in leaders:
            if start not in entry:
                entry[start] = dict(jumps[0]) if jumps else {}
                queue.append(start)
                flow()
        used.clear()
        calls.clear()
        rows = []
        for start in leaders:
            state, k = dict(entry[start]), at.get(start)
            while k is not None and k < len(insns) and insns[k].address < ends[start]:
                i = insns[k]
                note = step(state, k)
                rows.append((i.address, f"{i.mnemonic} {i.op_str}".rstrip(), note))
                k += 1
        return rows, targets, used, calls

    @staticmethod
    def slot(op):
        if op.type == X86_OP_MEM and op.mem.base and not op.mem.index and md.reg_name(op.mem.base) == "ebp":
            return ("ebp", op.mem.disp)
        return None


def load():
    """(Mac, scanned PC side), from build/mac/scan.pickle when the binaries are unchanged."""
    path = os.path.join(CACHE, "scan.pickle")
    try:
        with open(path, "rb") as f:
            if pickle.load(f) == SCAN_KEY:
                mac, pc = object.__new__(Mac), object.__new__(macnames.Side)
                state, side, pc.__dict__ = pickle.load(f)
                mac.__dict__ = state
                mac.side = object.__new__(macnames.Side)
                mac.side.__dict__ = side
                mac.side.read = reader(mac.chunks)
                return mac, pc
    except FileNotFoundError:
        pass
    mac, pc = Mac(), macnames.load_pc()
    pc.scan()
    state = {k: v for k, v in mac.__dict__.items() if k != "side"}
    plain = lambda side: {k: v for k, v in side.__dict__.items() if k != "read"}
    with open(f"{path}.{os.getpid()}", "wb") as f:
        pickle.dump(SCAN_KEY, f)
        pickle.dump((state, plain(mac.side), plain(pc)), f, pickle.HIGHEST_PROTOCOL)
    os.replace(f"{path}.{os.getpid()}", path)
    return mac, pc


class Pairing:
    def __init__(self, mac, pc):
        self.mac = mac
        self.pc = pc
        self.size = {a: s for a, s, _ in self.pc.funcs}
        self.rows = {int(r["pc_addr"], 16): (int(r["mac_addr"], 16), r["method"])
                     for r in csv.DictReader(open(ROOT / "tools/symbols/pc-names.csv")) if r["mac_addr"]}
        self.side = mac.side
        self.short = {}
        for a in mac.raw:
            self.short.setdefault(mac.short(a).split("::")[-1], []).append(a)
        self.callers = {}  # pc callee -> twins of its confidently paired callers
        for p, calls in self.pc.calls.items():
            twin, how = self.rows.get(p, (None, None))
            if how in STRONG:
                for callee in set(calls):
                    self.callers.setdefault(callee, []).append(twin)

    def evidence(self, va, twin):
        """(shared strings, paired callees found in twin, paired callees, callers agreeing)."""
        strings = set(self.pc.refs.get(va, ())) & set(self.side.refs.get(twin, ()))
        callees = {self.rows[c][0] for c in self.pc.calls.get(va, ()) if c in self.rows and self.rows[c][1] in STRONG}
        hits = callees & set(self.side.calls.get(twin, ()))
        callers = self.callers.get(va, ())
        agree = sum(twin in self.side.calls.get(c, ()) for c in callers)
        return len(strings), len(hits), len(callees), agree, len(callers)

    def pair(self, va, ours=None):
        """(mac address or None, how)."""
        if va in MANUAL:
            return MANUAL[va]
        if va in self.rows:
            twin, method = self.rows[va]
            return twin, "macnames " + method + ("" if method == "confirmed" else ", " + self.text(va, twin))
        if ours and not re.search(r"(?i)^fun_|unk", ours):
            hits = self.short.get(ours.split("::")[-1], [])
            if len(hits) == 1:
                return hits[0], "our name, " + self.text(va, hits[0])
        order = sorted(a for a, (m, how) in self.rows.items() if how in STRONG and self.mac.unit.get(m))
        i = bisect.bisect_left(order, va)
        near = order[max(0, i - 3):i + 3]
        units = [self.mac.unit[self.rows[a][0]] for a in near]
        candidates = {f for u in set(units) for f in self.mac.units[u]}
        lo, hi = self.rows[order[max(i - 1, 0)]][0], self.rows[order[min(i, len(order) - 1)]][0]
        if lo < hi and hi - lo < 0x20000:
            candidates |= {a for a, _, _ in self.side.funcs if lo < a < hi}
        candidates -= {m for m, how in self.rows.values() if how in STRONG}
        scored = []
        for twin in candidates:
            strings, hits, callees, agree, callers = self.evidence(va, twin)
            ratio = min(self.size[va], self.mac.size[twin]) / max(self.size[va], self.mac.size[twin], 1)
            between = 1 if lo < twin < hi else 0
            points = 3 * strings + 2 * hits + 3 * agree + 2 * ratio + between
            scored.append((points, strings + hits + agree, twin))
        scored.sort(reverse=True)
        if not scored or not scored[0][1]:
            guess = ", ".join(f"{self.mac.short(t)} ({p:.1f})" for p, _, t in scored[:3])
            return None, f"no evidence; neighbours in {units}; size/order guesses: {guess}"
        points, _, twin = scored[0]
        second = scored[1][0] if len(scored) > 1 else 0
        return twin, f"neighbours, {self.text(va, twin)}, score {points:.1f} (next {second:.1f})"

    def text(self, va, twin):
        strings, hits, callees, agree, callers = self.evidence(va, twin)
        return f"strings {strings}, callees {hits}/{callees}, callers {agree}/{callers}, size {self.size.get(va)}/{self.mac.size[twin]}"


def header(mac, twin):
    unit = mac.unit.get(twin)
    text = f"{mac.name(twin)}  mac {twin:#x}, {mac.size[twin]} bytes{', static' if twin in mac.local else ''}, {unit or 'no stabs'}"
    if unit:
        order = sorted(mac.units[unit])
        k = order.index(twin)
        def names(part):
            return ", ".join(mac.short(a) + (" [static]" if a in mac.local else "") for a in part) or "-"
        text += f"\n  before: {names(order[max(0, k - 4):k])}\n  after:  {names(order[k + 1:k + 5])}"
    return text


def show(mac, twin, note):
    rows, targets, _, _ = mac.disasm(twin)
    print(header(mac, twin))
    if note:
        print("  pair:", note)
    labels = {t: f"L{n}" for n, t in enumerate(sorted(targets))}
    for address, text, comment in rows:
        if address in labels:
            print(f"{labels[address]}:")
        m = re.match(r"(j\w+) (0x[0-9a-f]+)$", text)
        if m and int(m[2], 16) in labels:
            text = f"{m[1]} {labels[int(m[2], 16)]}"
        elif text.startswith("call 0x"):
            text, comment = f"call {comment or text[5:]}", None
        print(f"{address - twin:5x}  {text:40}{'; ' + comment if comment else ''}".rstrip())


def git(*args):
    p = subprocess.run(["git", "-C", str(ROOT), *args], capture_output=True, text=True)
    if p.returncode and not (args[0] == "grep" and p.returncode == 1):  # 1: no line matches
        p.check_returncode()
    return p.stdout


SOURCES = {}


def origin(path):
    """Text of `path` on origin/main."""
    if path not in SOURCES:
        SOURCES[path] = git("show", f"origin/main:{path}")
    return SOURCES[path]


def stubs():
    """[(pc address, our name, file, definition line)] on origin/main."""
    out = []
    for line in git("grep", "-nE", "^// STUB: LEGOBATMAN 0x", "origin/main", "--", "src").splitlines():
        _, path, number, text = line.split(":", 3)
        source = origin(path).splitlines()
        k = int(number)
        while source[k].startswith(("//", "#", "template", "__declspec(noinline)\n")):
            k += 1
        definition = source[k]
        while "(" not in definition:
            k += 1
            definition += " " + source[k].strip()
        name = re.findall(r"([A-Za-z_~][\w:~]*)\s*\(", definition)
        name = next((n for n in name if n not in ("__declspec", "align")), "?")
        out.append((int(text.split()[-1], 16), name, path, definition))
    return sorted(out)


def declared(source, name):
    """How our file declares `name`."""
    found = []
    for line in source.splitlines():
        if not line[:1].isalpha() or not re.search(rf"\b{re.escape(name)}\b", line):
            continue
        if re.match(r"(return|typedef)\b", line):
            continue
        head = line[: re.search(rf"\b{re.escape(name)}\b", line).start()]
        if "=" in head or "(" in head or not head.strip():
            continue
        found.append("static" if re.match(r"(extern \"C\" )?static\b", line) else "extern" if line.startswith("extern") else "defined/declared")
    return "/".join(dict.fromkeys(found))


def table(pairing):
    mac = pairing.mac
    found = stubs()
    if not found:
        print("no // STUB: on origin/main: nothing to pair")
        return
    print("| PC | ours | file | Mac twin | Mac file | pair | statics the twin uses: ours |")
    print("|---|---|---|---|---|---|---|")
    for va, ours, path, definition in found:
        twin, how = pairing.pair(va, ours)
        cell = lambda s: str(s).replace("|", "\\|")
        if twin is None:
            print(f"| {va:08x} | {cell(ours)} | {path[4:]} | ? | ? | {cell(how)} | |")
            continue
        _, _, used, calls = mac.disasm(twin)
        source = origin(path)
        notes, absent = [], []
        if twin in mac.local and not definition.startswith("static") and "::" not in mac.name(twin):
            notes.append("**itself static on Mac, ours not**")
        for address in dict.fromkeys(calls):
            name = mac.short(address)
            if address not in mac.local or "::" in name or name.startswith("NuSinApprox"):
                continue
            if re.search(rf"(?m)^static[^\n]*\b{re.escape(name)}\s*\(", source):
                continue
            if re.search(rf"(?m)^\w[^\n]*\b{re.escape(name)}\s*\(", source):
                notes.append(f"**{name}() static, ours not**")
            else:
                absent.append(name + "()")
        for address in used:
            if address in mac.statics:
                name = mac.symbols[address].split("::")[-1]
                how_ours = declared(source, name)
                if not how_ours:
                    absent.append(name)
                elif how_ours != "static":
                    notes.append(f"**{name} file static, ours {how_ours}**")
        if absent:
            notes.append("not in our file by name: " + ", ".join(dict.fromkeys(absent)))
        print(f"| {va:08x} | {cell(ours)} | {path[4:]} | {cell(mac.short(twin))} {twin:#x}{' static' if twin in mac.local else ''} "
              f"| {(mac.unit.get(twin) or '-').split('/')[-1]} | {cell(how)} | {cell('; '.join(dict.fromkeys(notes)))} |")


def keep(path, mac, twin, how):
    """Write one answer to its cache file."""
    with contextlib.redirect_stdout(io.StringIO()) as out:
        show(mac, twin, how)
    with open(f"{path}.{os.getpid()}", "w") as f:
        f.write(TEXT_KEY + out.getvalue())
    os.replace(f"{path}.{os.getpid()}", path)


def answer(pairing, va, ours):
    """(twin or None, how) for a PC address."""
    if va not in MANUAL and va in pairing.rows:
        twin, method = pairing.rows[va]
        return twin, "macnames " + method
    if va not in MANUAL and va not in pairing.size:
        sys.exit(f"{va:#x}: no function starts there")
    return pairing.pair(va, ours)


def keep_all(pairing, found):
    count = 0
    for va, ours, _, _ in found:
        twin, how = answer(pairing, va, ours)
        if twin is not None:
            keep(target(f"{va:x}"), pairing.mac, twin, how)
            count += 1
    with open(os.path.join(CACHE, ".all"), "w") as f:
        f.write(TEXT_KEY)
    return count


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    arg = sys.argv[1]
    path = target(arg)
    if arg not in ("--stubs", "--all") and path is None:
        sys.exit(__doc__)
    os.makedirs(CACHE, exist_ok=True)
    with open(os.path.join(CACHE, ".lock"), "w") as lock:
        fcntl.flock(lock, fcntl.LOCK_EX)  # one rebuild for all who wait
        if path and replay(path):
            return
        mac, pc = load()
        pairing = Pairing(mac, pc)
        found = None
        try:
            with open(os.path.join(CACHE, ".all")) as f:
                fresh = f.read() == TEXT_KEY
        except FileNotFoundError:
            fresh = False
        if arg == "--all" or not fresh:
            found = stubs()
            count = keep_all(pairing, found)
            if arg == "--all":
                print(f"{count} of {len(found)} stubs paired: {CACHE}/ADDR.s")
                return
    if arg == "--stubs":
        table(pairing)
        return
    if replay(path):
        return
    value = int(arg.removeprefix("mac:"), 16)
    if os.path.basename(path).startswith("mac_"):
        twin, how = value, None
    else:
        ours = None
        if value not in pairing.rows and value not in MANUAL:
            ours = {s[0]: s[1] for s in found or stubs()}.get(value)
        twin, how = answer(pairing, value, ours)
        if twin is None:
            sys.exit(f"{value:#x}: {how}\nuse mac:0x... for one of them")
    keep(path, mac, twin, how)
    replay(path)


if __name__ == "__main__":
    try:
        main()
    except BrokenPipeError:
        os._exit(0)
