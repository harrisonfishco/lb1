#!/usr/bin/env python3
"""build/sib.json: for every stub, our own matched function with the most similar code.

    tools/siblings.py        about 40 s; run it again after a pull (tools/lb.py row prints the result)

Code is compared by instructions with registers, stack slots and numbers blanked.
"""
import collections
import difflib
import json
import multiprocessing
import re
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import diffclass  # noqa: E402
import match  # noqa: E402

NUM = re.compile(r"\b0x[0-9a-f]+\b|\b\d+\b")
SMALLEST = 48
POOL, INDEX = [], collections.defaultdict(list)


def shape(code, addr):
    ops = [(i.mnemonic, i.op_str) for i in match.MD.disasm(bytes(code), addr) if i.mnemonic not in ("int3", "nop")]
    return [NUM.sub("N", x) for x in diffclass.normalize(ops, True, True)]


def grams(s):
    return collections.Counter(zip(s, s[1:], s[2:]))


def nearest(stub):
    name, size, s = stub
    score = collections.Counter()
    for k, c in grams(s).items():
        if len(p := INDEX.get(k, ())) <= 3000:
            for i, d in p:
                score[i] += min(c, d)
    top = sorted(((2 * v / (len(s) + len(POOL[i][2])), i) for i, v in score.items()), reverse=True)[:12]
    ratio, i = max(((difflib.SequenceMatcher(None, s, POOL[i][2], autojunk=False).ratio(), i) for _, i in top), default=(0, None))
    return name, size, {"O": (round(ratio, 3), *(POOL[i][:2] if i is not None else ("", 0)))}


def main():
    out_path = match.ROOT / "build/sib.json"
    if not any(match.annotations(f, stubs=True) for f in [*match.SRC.rglob("*.c"), *match.SRC.rglob("*.cpp")]):
        out_path.parent.mkdir(exist_ok=True)
        out_path.write_text("[]")  # no rows of an earlier run for readers to take as current
        print("no // STUB: in src/: nothing to compare")
        return
    pe = match.open_exe()
    base, sizes, stubs = pe.OPTIONAL_HEADER.ImageBase, match.orig_sizes(), []
    for f in sorted([*match.SRC.rglob("*.c"), *match.SRC.rglob("*.cpp")]):
        for to, is_stub in ((POOL, False), (stubs, True)):
            for a, n in match.annotations(f, stubs=is_stub):
                if (size := sizes.get(a) or 0) >= SMALLEST:
                    code = pe.get_data(a - base, size).rstrip(b"\xcc\x90")
                    to.append((f"{a:08x} {n}|{f.relative_to(match.ROOT)}", size, shape(code, a)))
    for i, x in enumerate(POOL):
        for k, c in grams(x[2]).items():
            INDEX[k].append((i, c))
    with ProcessPoolExecutor(6, mp_context=multiprocessing.get_context("fork")) as ex:  # they inherit POOL and INDEX
        out = list(ex.map(nearest, stubs, chunksize=8))
    out_path.write_text(json.dumps(out))
    print(f"{len(stubs)} stubs against {len(POOL)} matched: {sum(r[2]['O'][0] >= 0.8 for r in out)} at least 0.80 alike")


if __name__ == "__main__":
    if len(sys.argv) > 1:
        sys.exit(__doc__)
    main()
