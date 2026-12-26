#!/usr/bin/env python3
"""build/sagapc-map.tsv: each unmatched game function paired with the saga-pc
function whose mnemonic sequence is most similar. Never committed.

    tools/twinmap.py [MIN_SIZE=40]     once per clone, and again when the saga-pc pin moves

Finds twins that no name pairs. tools/lb.py and tools/twindiff.py read it. A ratio
of 0.85 or more: port the twin's body. 0.7 to 0.85: only its structure.
"""
import bisect, difflib, re, sys
from collections import Counter
from multiprocessing import get_context
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import match, progress, sagapc_match  # noqa: E402

MIN = int(sys.argv[1]) if len(sys.argv) > 1 else 40
ANNOT = re.compile(r"// (FUNCTION|STUB): LEGOBATMAN 0x([0-9a-fA-F]+)")
PC = []  # (unit, name, size, mnemonics, histogram)


def mnem(code, addr=0):
    return [i.mnemonic for i in match.MD.disasm(code, addr)]


def best(job):
    addr, seq = job
    hist, n = Counter(seq), len(seq)
    cands = []
    for k, (_, _, _, s, h) in enumerate(PC):
        m = len(s)
        if not 0.7 * n <= m <= 1.43 * n:
            continue
        bound = 2.0 * sum((hist & h).values()) / (n + m)
        if bound >= 0.7:
            cands.append((bound, k))
    cands.sort(reverse=True)
    top, at = 0.0, -1
    for bound, k in cands[:25]:
        if bound <= top:
            break
        r = difflib.SequenceMatcher(None, seq, PC[k][3], autojunk=False).ratio()
        if r > top:
            top, at = r, k
    return addr, top, at


def main():
    funcs, lib, names, state = progress.load()
    where = {}
    for f in sorted(list(match.SRC.rglob("*.c")) + list(match.SRC.rglob("*.cpp"))):
        for _, a in ANNOT.findall(f.read_text(errors="ignore")):
            where[int(a, 16)] = f.relative_to(ROOT).as_posix()
    anchors = sorted(where)

    def file_of(a):
        if a in where:
            return where[a], "own"
        i = bisect.bisect(anchors, a)
        lo = where[anchors[i - 1]] if i else ""
        hi = where[anchors[i]] if i < len(anchors) else ""
        return (lo, "inside") if lo == hi else (lo or hi, f"edge:{hi}")

    unmatched = [(a, size) for a, (size, _) in funcs.items()
                 if a not in lib and state.get(a) != progress.MATCHED and size >= MIN]
    res = []
    if unmatched:
        for unit, obj in sagapc_match.build().items():
            for name, (code, _) in match.functions_in_obj(obj).items():
                if len(code) >= 24:
                    s = mnem(code)
                    PC.append((unit, name, len(code), s, Counter(s)))

        pe = match.open_exe()
        base = pe.OPTIONAL_HEADER.ImageBase
        jobs = [(a, mnem(pe.get_data(a - base, size), a)) for a, size in unmatched]
        with get_context("fork").Pool() as pool:  # workers read PC
            res = pool.map(best, jobs, chunksize=8)

    out = ROOT / "build/sagapc-map.tsv"  # written even when empty: an old one would name matched functions
    with open(out, "w") as f:
        f.write("addr\tsize\tstatus\tname\tfile\tplace\tratio\tpc_obj\tpc_func\tpc_size\n")
        for a, r, k in sorted(res):
            if k < 0:
                continue
            unit, name, psize, _, _ = PC[k]
            file, place = file_of(a)
            st = "stub" if state.get(a) == progress.STUB else "todo"
            f.write(f"{a:08x}\t{funcs[a][0]}\t{st}\t{names.get(a, '')}\t{file}\t{place}\t{r:.3f}\t"
                    f"{unit}\t{name}\t{psize}\n")
    if not unmatched:
        print(f"no unmatched function of {MIN} B or more: nothing to pair with saga-pc ({out} is empty)")
        return
    print(f"{len(unmatched)} unmatched >= {MIN} B, {len(PC)} saga-pc functions -> {out}")


if __name__ == "__main__":
    main()
