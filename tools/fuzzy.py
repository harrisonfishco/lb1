#!/usr/bin/env python3
"""Fuzzy match scores for STUBs: how close a stub's compiled code is to the
original, as a percentage (the progress map's stub bars).

    tools/fuzzy.py [--force]     print "addr pct name" for every stub

Each stub is compiled as in tools/match.py and both sides are disassembled
with the same masking as `make match`'s display; the score is difflib's
ratio over the instruction keys (mnemonic + masked bytes), i.e.
2*matching / (ours + original). A stub that doesn't compile (#if 0) is 0.

Scores are kept in build/fuzzy-cache.json under the key of the object they
were measured on (match.tu_key: the source and everything it includes), so
only stubs whose code could have changed are scored again; `--force` scores
all.
"""
import difflib, json, sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import match  # noqa: E402

CACHE = match.ROOT / "build/fuzzy-cache.json"


def score(code, relocs, orig, addr, names):
    return ratio(match.insns(orig, addr, len(orig), names=names), match.insns(code, addr, len(code), relocs=relocs))


def ratio(orig, ours):
    """The score of two instruction lists from match.insns()."""
    a, b = [i["key"] for i in orig], [i["key"] for i in ours]
    if not a or not b:
        return 0.0
    return 100.0 * difflib.SequenceMatcher(None, a, b, autojunk=False).ratio()


def stub_scores(orig_size, force=False):
    """{addr: pct} for every STUB in src/. orig_size(addr) -> original size."""
    try:
        cache = {} if force else json.loads(CACHE.read_text())
    except (OSError, ValueError):
        cache = {}
    pe = match.open_exe()
    base = pe.OPTIONAL_HEADER.ImageBase
    names = match.load_names()
    out, fresh = {}, {}
    todo = [(src, stubs) for src in sorted(list(match.SRC.rglob("*.c")) + list(match.SRC.rglob("*.cpp")))
            if (stubs := match.annotations(src, stubs=True))]
    match.compile_all([src for src, _ in todo])
    for src, stubs in todo:
        rel = src.relative_to(match.ROOT).as_posix()
        obj, _ = match.build(src)  # doesn't compile: every stub in it scores 0
        key = obj and match.obj_key(obj)
        hit = cache.get(rel)
        if key and hit and hit.get("key") == key:
            scores = {int(a): p for a, p in hit["scores"].items()}
        else:
            scores = {}
            funcs = match.functions_in_obj(obj) if obj else {}
            for addr, name in stubs:
                try:
                    (code, relocs), _ = match.find(funcs, name, match.SIG.get((src, addr)))
                except LookupError:  # still in #if 0, or never emitted
                    scores[addr] = 0.0
                    continue
                size = orig_size(addr) or len(code)
                orig = pe.get_data(addr - base, size)
                scores[addr] = round(score(code, relocs, orig, addr, names), 1)
        if key:
            fresh[rel] = {"key": key, "scores": {str(a): p for a, p in scores.items()}}
        out.update(scores)
    CACHE.parent.mkdir(exist_ok=True)
    CACHE.write_text(json.dumps(fresh))
    return out


def main(argv):
    sizes = match.orig_sizes()
    scores = stub_scores(sizes.get, force="--force" in argv)
    names = match.load_names()
    for a in sorted(scores):
        print(f"{a:08x} {scores[a]:5.1f} {names.get(a, '')}")
    if not scores:
        print("no // STUB: in src/: nothing to score")


if __name__ == "__main__":
    if set(sys.argv[1:]) - {"--force"}:
        sys.exit(__doc__)
    main(sys.argv[1:])
