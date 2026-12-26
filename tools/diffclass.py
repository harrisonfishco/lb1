#!/usr/bin/env python3
"""Classify why a compiled function differs from the original.

    tools/diffclass.py 0x0041de50 [ADDR|NAME ...]   one line per function
    tools/diffclass.py                              every STUB, then a table by class

Both sides are disassembled and compared at increasing levels of
normalisation; the first level at which they agree names the class:

  operands        equal text: only branch displacements or encodings differ
  registers       equal after renaming general registers (register allocation)
  stack           equal after hiding esp/ebp offsets and frame sizes
  registers+stack equal after both
  operand-shape   same mnemonic sequence, operand forms differ
  reordered       the same normalised instructions in another order
  structural      anything else

`hunks` counts the differing spots: the non-equal blocks of a difflib
alignment of the fully normalised instruction lists.

Ported from saga-pc's tools/diffclass.py (GPL-3.0,
https://github.com/opensagadev/saga-pc): the classes and the normalisation
are theirs, unchanged. saga-pc compares linked bytes; we do not link, so
address fields are zeroed on both sides first, as `make match` displays
them (tools/match.py insns(): ours at its relocations, the original at
operands that look like addresses) and a call's operand is just ADDR. Which
symbol an address is, is tools/reloccheck.py's question, not this tool's.
"""
import collections
import difflib
import functools
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import manifest  # noqa: E402
import match  # noqa: E402

GENERAL_REGISTER = re.compile(r"\b(e?(?:ax|bx|cx|dx|si|di)|[abcd][lh])\b")
STACK_OFFSET = re.compile(r"\[(esp|ebp) ([+-]) (?:0x[0-9a-f]+|\d+)\]")
BRANCH_TARGET = re.compile(r"0x[0-9a-f]+")
CLASSES = ("operands", "registers", "stack", "registers+stack", "operand-shape", "reordered", "structural")
PAD = b"\xcc\x90"


def _register_class(name):
    if len(name) == 2 and name[1] in "lh":
        return "R8"
    return "R32" if name.startswith("e") else "R16"


def normalize(instructions, registers=False, stack=False):
    """Text form of each (mnemonic, operands); branch targets are always position-free."""
    result = []
    for mnemonic, operands in instructions:
        if mnemonic.startswith("j"):
            operands = BRANCH_TARGET.sub("T", operands)
        if stack:
            operands = STACK_OFFSET.sub(lambda m: f"[{m.group(1)} S]", operands)
            if mnemonic in ("sub", "add") and operands.startswith("esp,"):
                operands = "esp, F"
        if registers:
            operands = GENERAL_REGISTER.sub(lambda m: _register_class(m.group(1)), operands)
        result.append(f"{mnemonic} {operands}")
    return result


def classify_instructions(target, base):
    if normalize(target) == normalize(base):
        return "operands"
    for name, registers, stack in (("registers", True, False), ("stack", False, True),
                                   ("registers+stack", True, True)):
        if normalize(target, registers, stack) == normalize(base, registers, stack):
            return name
    if [m for m, _ in target] == [m for m, _ in base]:
        return "operand-shape"
    if collections.Counter(normalize(target, True, True)) == collections.Counter(normalize(base, True, True)):
        return "reordered"
    return "structural"


def count_hunks(target, base):
    left, right = normalize(target, True, True), normalize(base, True, True)
    matcher = difflib.SequenceMatcher(None, left, right, autojunk=False)
    return sum(tag != "equal" for tag, *_ in matcher.get_opcodes())


def describe(target, base):
    """{"diff_class", "diff_hunks"} for two instruction lists from instructions()."""
    target, base = [i[1:3] for i in target], [i[1:3] for i in base]
    return {"diff_class": classify_instructions(target, base), "diff_hunks": count_hunks(target, base)}


# --- lb1: what saga-pc's binary.py/lib.py did, on tools/match.py -------------------

def instructions(code, addr, relocs=None, names=None):
    """[(offset, mnemonic, operands, display text)]; relocs given = our object, else the original."""
    return shown(match.insns(code, addr, len(code), relocs=relocs, names=names), addr)


@functools.lru_cache(1 << 16)
def _decode(code, addr):
    i = next(match.MD.disasm(code, addr))
    return i.mnemonic, i.op_str


def shown(insns, addr):
    """instructions() of a list from match.insns()."""
    out = []
    for ins in insns:
        mnemonic, operands = _decode(ins["norm"], ins["addr"])
        operands = "ADDR" if mnemonic == "call" and ins["masked"] else operands
        out.append((ins["addr"] - addr, mnemonic, operands, ins["text"]))
    return out


def targets(argv):
    """[(source, addr, name, is stub)] the selectors name; none given: every STUB."""
    only, names = match.parse_selectors(argv)
    out = []
    for src in sorted([*match.SRC.rglob("*.c"), *match.SRC.rglob("*.cpp")]):
        for stub in (False, True):
            for a, n in match.annotations(src, stubs=stub):
                if a in only or n in names or n.split("::")[-1] in names or (stub and not only and not names):
                    out.append((src, a, n, stub))
    if not argv and not out:
        print("no // STUB: in src/: nothing to do")
        sys.exit()
    return out


class Original:
    def __init__(self):
        self.pe = match.open_exe()
        self.base = self.pe.OPTIONAL_HEADER.ImageBase
        self.sizes = match.orig_sizes()
        self.ends = manifest.load()
        self.names = match.load_names()

    def size(self, addr, ours=0):
        """functions.tsv's size; without one, the manifest's candidate end nearest `ours` bytes."""
        if addr in self.sizes:
            return self.sizes[addr]
        return min(self.ends.get(addr) or [ours], key=lambda n: abs(n - ours))

    @functools.lru_cache(64)
    def target(self, addr, size):
        """(match.insns() of the original's `size` bytes at addr, instructions() of them without padding)"""
        raw = self.pe.get_data(addr - self.base, size)
        return (match.insns(raw, addr, size, names=self.names), instructions(raw.rstrip(PAD), addr, names=self.names))

    def exact(self, addr, code, relocs):
        """Byte-exact as `make match` judges it?"""
        size = self.size(addr, len(code))
        raw = self.pe.get_data(addr - self.base, max(size, len(code)))
        return (match.mask(code, relocs) == match.mask(raw[:len(code)], relocs)
                and not raw[len(code):size].strip(PAD))

    def sides(self, addr, code, relocs):
        """(original instructions, ours, byte-exact as `make match` judges it)."""
        return (self.target(addr, self.size(addr, len(code)))[1], instructions(code, addr, relocs=relocs),
                self.exact(addr, code, relocs))


def main(argv):
    found = targets(argv)
    if not found:
        sys.exit("no annotated function matches " + " ".join(argv))
    orig, objs = Original(), {}
    counts, sizes = collections.Counter(), collections.Counter()
    for src, addr, name, _ in found:
        rel = src.relative_to(match.ROOT)
        if src not in objs:
            try:
                objs[src] = match.functions_in_obj(match.compile_tu(src))
            except SystemExit:
                objs[src] = None
        try:
            if objs[src] is None:
                raise LookupError("file does not compile")
            (code, relocs), _ = match.find(objs[src], name, match.SIG.get((src, addr)))
        except LookupError as e:
            counts["not compiled"] += 1
            print(f"{addr:08x}  {'-':16} {'':9}  {name}: {str(e).split(': ', 1)[-1]}   [{rel}]")
            continue
        o, c, exact = orig.sides(addr, code, relocs)
        if exact:
            cls, hunks = "exact", 0
        else:
            d = describe(o, c)
            cls, hunks = d["diff_class"], d["diff_hunks"]
        counts[cls] += 1
        sizes[cls] += orig.size(addr, len(code))
        print(f"{addr:08x}  {cls:16} {hunks:3} hunks  {name}  (original {len(o)} instructions, ours {len(c)})   [{rel}]")
    if len(found) > 1:
        print()
        for cls in ("exact", *CLASSES, "not compiled"):
            if counts[cls]:
                print(f"{cls:16} {counts[cls]:6} functions {sizes[cls]:9} bytes")
    return 0


if __name__ == "__main__":
    if any(a.startswith("-") for a in sys.argv[1:]):
        sys.exit(__doc__)
    sys.exit(main(sys.argv[1:]))
