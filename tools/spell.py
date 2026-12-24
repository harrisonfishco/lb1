#!/usr/bin/env python3
"""Score many spellings of a function in one go.

    tools/spell.py ADDR [--keep] [--slots | --at 0x62e,0x710] <<'E'
    <<<<
    old text, as it is in the function now
    ====
    another spelling
    ====
    and another
    >>>>
    E

The old text must occur once in the function; or it is above it, where the
nearest one counts: a declaration or a helper can be a spot too (`static` or
`extern`). For a new inline, take the function's first line as the spot, put
the inline above it in the new text (it lands above the `// STUB:` line), and
open both this spot and the inline's use with `<<<< a`.

The same text in several places of the function: `<<<< all` changes every one of
them together.

The old text always stays in the running. With several <<<< >>>> spots every
combination is tried (at most LIMIT, fewest changes first), except that spots
opened with the same word (`<<<< a`) change together: the first new text of one
goes with the first of the other (a helper and its use); a spot with a single
new text goes with every one of the others, and with unequal numbers every new
text goes with every other. Spellings that end up the same are
one line, "24x" with the shortest of them. Of the best, the ones that call and
use what the original does come first; `WRONG TARGET` says what is still wrong.
"slots aside" is the score that forgives registers and stack slots: a right merge
of two locals can lower the plain score and still be right.
--keep writes the best one to src/ if it beats what is there, loses no call the
original has and "slots aside" does not fall (an exact one always), and says
what stopped it. --slots puts the ones with the fewest stack operands off first,
--at those where the original's instructions at these offsets come out right:
then --keep keeps by that too.
Spots must not overlap: make two that do one spot.
"""
import argparse
import difflib
import functools
import itertools
import os
import re
import shutil
import signal
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent / "loop"))
sys.path.insert(0, str(Path(__file__).resolve().parent))
import attempt  # noqa: E402
import diffclass  # noqa: E402
import match  # noqa: E402
import reloccheck  # noqa: E402
import targets  # noqa: E402

LIMIT = 400
TIES = 40
STACK = re.compile(r"\[e[sb]p[^\]]*\]")
SHOWN = 12
WORK = match.BUILD / "spell" / os.environ.setdefault("SPELL_PID", str(os.getpid()))  # one for the workers too
judge = None


def score(job):
    global judge
    judge = judge or attempt.Judge()
    src, addr, name, text, *obj = job  # parens.py and bits.py keep no object
    try:
        start, _, end = attempt.span(text, addr)
    except (ValueError, LookupError) as e:  # braces that do not pair up
        return {"error": f"no function body found: {e}"}
    if not headed(text, addr, name) and headed(src.read_text(encoding="latin-1"), addr, name):
        return {"error": "something stands between the // STUB: line and the function: the new text of that spot must end with the old one"}
    out = judge.evaluate(src, addr, name, text[start:end], WORK / str(os.getpid()), text=text)
    if "error" not in out:
        obj = WORK / str(os.getpid()) / "out.obj" if not obj else (WORK / str(os.getpid()) / "out.obj").replace(obj[0])
        out["obj"] = obj
        code, relocs = match.find(match.functions_in_obj(obj), name, match.SIG.get((src, addr)))[0]
        ours = diffclass.instructions(code, addr, relocs=relocs)
        out["n_calls"] = sum(i[1] == "call" for i in ours)
        if not out["exact"]:
            theirs = judge_original().target(addr, judge_original().size(addr))[1]
            sides = [[i[1:3] for i in side] for side in (theirs, ours)]
            left, right = (diffclass.normalize(side, True, True) for side in sides)
            blocks = difflib.SequenceMatcher(None, left, right, autojunk=False).get_matching_blocks()
            out["aside"] = round(200 * sum(b.size for b in blocks) / (len(left) + len(right)), 1)
            out["slots"] = sum(STACK.findall(sides[0][i + k][1]) != STACK.findall(sides[1][j + k][1]) for i, j, n in blocks for k in range(n))
            raw = [diffclass.normalize(side) for side in sides]
            right = {theirs[i + k][0] for i, j, n in blocks for k in range(n) if raw[0][i + k] == raw[1][j + k]}
            out["at"] = [f"{o:#x}" for o in wanted() if o in right]
    return out


def wanted():
    return [int(o, 16) for o in os.environ.get("SPELL_AT", "").split(",") if o]


@functools.cache
def judge_original():
    return diffclass.Original()


def headed(text, addr, name):
    """Does the function's own name come between its marker and the first brace?"""
    m = re.search(rf"^// (?:FUNCTION|STUB): LEGOBATMAN 0x{addr:08x}\b[^{{]*", text, re.M)
    return bool(m) and name.split("::")[-1] in m[0]


def spots(given, text, start, end):
    """[(where the old text begins, its length, [old, *new], its word)]."""
    out, lost = [], set()
    for word, block in re.findall(r"^<<<<[ \t]*(\w*)[ \t]*\n(.*?)^>>>>[ \t]*$", given, re.M | re.S):
        old, *new = [p.strip("\n") for p in re.split(r"^====\n", block, flags=re.M)]
        inside, all_over = text.count(old, start, end), text.count(old)
        if word == "all" and inside:
            at = start
            while (at := text.find(old, at, end)) >= 0:
                out.append((at, len(old), [old, *new], f"all{len(lost)}:{len(old)}:{hash(old)}"))
                at += len(old)
            continue
        above = text.rfind(old, 0, start) if not inside else -1
        if inside != 1 and all_over != 1 and above < 0:
            print(f"SPOT LEFT OUT: {inside} places in the function and {all_over} in the file read this (did --keep rewrite it?):\n{old}")
            lost.add(word or old)
        elif not lost & {word, old}:
            out.append((text.index(old, start) if inside == 1 else above if above >= 0 else text.index(old), len(old), [old, *new], word))
    out = [s for s in out if not s[3] or s[3] not in lost]
    if not out:
        raise SystemExit("no spot to try" if lost else __doc__)
    ordered = sorted(out, key=lambda s: s[0])
    for (at, size, old, _), (after, _, other, _) in zip(ordered, ordered[1:]):
        if after < at + size:
            raise SystemExit(f"two spots overlap, so changing both would garble the function; make them one spot:\n"
                             f"{old[0]}\n--- and ---\n{other[0]}")
    return out


def variants(given, text, addr):
    """The spellings a <<<< >>>> input stands for: ([spot], {the file's new text: which text each
    spot took}, a function naming such a pick)."""
    start, _, end = attempt.span(text, addr)
    places = spots(given, text, start, end)
    typed = [list(new) for *_, new, _ in places]
    words = {}  # {a word, or a spot's own number: how many texts it has}
    for n, (*_, new, word) in enumerate(places):
        words[word or n] = max(len(new), words.get(word or n, 0))
    for word in [w for w in words if isinstance(w, str)]:
        group = [new for *_, new, w in places if w == word]
        if {len(new) for new in group} <= {2, words[word]}:
            pairs = zip(*(new[1:] * (words[word] - 1) if len(new) == 2 else new[1:] for new in group))
        else:
            pairs = itertools.product(*(new[1:] for new in group))
        for new, column in zip(group, zip(*pairs)):
            new[1:] = column
        words[word] = len(group[0])
    picks = [tuple(i[word or n] for n, (*_, word) in enumerate(places))
             for i in (dict(zip(words, p)) for p in itertools.product(*map(range, words.values())))]
    picks.sort(key=lambda p: sum(map(bool, p)))
    if len(picks) > LIMIT:
        print(f"{len(picks)} combinations, trying the first {LIMIT}")
    texts = {}
    marker = re.search(rf"^// (?:FUNCTION|STUB): LEGOBATMAN 0x{addr:08x}\b", text, re.M).start()
    head = text.index("{", marker)
    for pick in picks[:LIMIT]:
        out = text
        for (at, size, new, _), i in sorted(zip(places, pick), reverse=True):  # from the end, so offsets hold
            if i and marker < at < head and new[i].endswith(new[0]):  # a helper in front of the function
                out = out[:marker] + new[i][:-len(new[0])] + out[marker:]
            else:
                out = out[:at] + new[i] + out[at + size:]
        texts.setdefault(out, pick)
    block = {}  # {a place: the number of its <<<< in the input}
    for n, (*_, word) in enumerate(places):
        block[n] = next((block[k] for k in range(n) if word.startswith("all") and places[k][3] == word), len(set(block.values())) + 1)

    def said(pick):
        return " + ".join(dict.fromkeys(f"spot {block[n]}: #{typed[n].index(places[n][2][i])}" for n, i in enumerate(pick) if i)) or "as it is"

    return places, texts, said


def check(src, addr, name, ties):
    """Puts in every result of `ties` which targets are wrong and which inline stayed a call."""
    if not ties:
        return
    ck, _ = targets.checker()
    original = diffclass.Original()
    for _, text, r in ties:
        _, relocs = match.find(match.functions_in_obj(r["obj"]), name, match.SIG.get((src, addr)))[0]
        r["calls"] = [h for h in dict.fromkeys(re.findall(r"inline\s[^;{}()=]*?(\w+)\s*\(", text))
                      if any(re.search(rf"\b{h}\b", t or "") for t in relocs.values())]
        try:
            r["wrong"] = [f"+{off:#x} {why}" for off, why in sorted(targets.wrong(ck, reloccheck.TU(src, r["obj"]), addr, name, original))]
        except LookupError as e:
            r["wrong"] = [f"not checked: {e}"]


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("addr", type=lambda s: int(s, 16))
    p.add_argument("--keep", action="store_true")
    p.add_argument("--slots", action="store_true")
    p.add_argument("--at")
    if len(sys.argv) == 1:
        p.print_help()
        return
    args = p.parse_args()
    if args.at:
        os.environ["SPELL_AT"] = args.at
    goal = (lambda r: len(r.get("at", ()))) if wanted() else (lambda r: -r.get("slots", 0)) if args.slots else (lambda r: 0)
    addr = args.addr
    src = next((f for f in sorted(match.SRC.rglob("*")) if f.suffix in (".c", ".cpp") and re.search(
        rf"^// (FUNCTION|STUB): LEGOBATMAN 0x{addr:08x}\b", f.read_text(encoding="latin-1"), re.M)), None)
    if src is None:
        raise SystemExit(f"{addr:#010x} has no body in src/")
    name = next(n for stubs in (True, False) for a, n in match.annotations(src, stubs=stubs) if a == addr)
    text = src.read_text(encoding="latin-1")
    places, texts, said = variants(sys.stdin.read(), text, addr)
    try:
        with ProcessPoolExecutor(4) as pool:
            got = list(zip(texts.values(), texts, pool.map(score, [(src, addr, name, t, WORK / f"{n}.obj") for n, t in enumerate(texts)])))
        broken = [(p, r) for p, _, r in got if "error" in r]
        good = [g for g in got if "error" not in g[2]]
        now = next((r for p, _, r in got if not any(p)), {})
        original = diffclass.Original()
        their_calls = sum(i[1] == "call" for i in original.target(addr, original.size(addr))[1])
        lost = lambda r: abs(r["n_calls"] - their_calls) > abs(now.get("n_calls", their_calls) - their_calls)
        good.sort(key=lambda g: (g[2]["exact"], not lost(g[2]), goal(g[2]), g[2]["score"], -sum(map(bool, g[0]))), reverse=True)
        ties = [g for g in good if g[2]["score"] == good[0][2]["score"] and g[2]["exact"] == good[0][2]["exact"]][:TIES]
        check(src, addr, name, ties)
        good[:len(ties)] = sorted(ties, key=lambda g: len(g[2]["wrong"]))
    finally:
        shutil.rmtree(WORK, ignore_errors=True)

    rank = lambda r: (r.get("exact", False), goal(r), r.get("score", 0), -len(r.get("wrong", ())))
    better = good and any(good[0][0]) and rank(good[0][2]) > rank(now) and (good[0][2]["exact"] or not lost(good[0][2]) and good[0][2].get("aside", 0) >= now.get("aside", 0))
    signal.signal(signal.SIGPIPE, signal.SIG_DFL)  # `| head` may close early
    if args.keep and better:
        src.write_text(good[0][1], encoding="latin-1")
        print(f"kept {said(good[0][0])}" + ("; mark it // FUNCTION: and run lb.py end" if good[0][2]["exact"] else ". The source now reads:"))
        if not good[0][2]["exact"]:
            print("\n  --\n".join(dict.fromkeys(new[i] for (*_, new, _), i in zip(places, good[0][0]) if i)))
    print(f"now {now.get('score', '?')}; {len(good)} compiled, {len(broken)} did not")
    fine = {(n, i) for pick, *_ in good for n, i in enumerate(pick)}
    broken = [(pick, r) for pick, r in broken if not fine.issuperset(enumerate(pick))]  # a helper without its use is no news
    for pick, r in broken[:3]:
        print(f" error  {said(pick)}  {r['error'][:160]}")
    same = {}
    for pick, _, r in good:
        same.setdefault((r["exact"], r["score"], r["first_diff"], *map(tuple, (r.get("wrong", ()), r.get("calls", ()))), r.get("aside"), r.get("slots"), " ".join(r.get("at", ()))), []).append(pick)
    lines = list(same.items())
    apart = max(lines[SHOWN:], key=lambda l: (l[0][5] or 0, -(l[0][6] or 0)), default=None)  # hidden by its plain score alone
    if apart and (apart[0][5] or 0) > max(l[0][5] or 0 for l in lines[:SHOWN]):
        lines.insert(SHOWN - 1, apart)
    for (exact, pct, first, wrong, calls, aside, off, hit), picked in lines[:SHOWN]:
        where = re.search(r"original \+0x\w+", first)
        print(f"{'EXACT' if exact else pct:>6}  {len(picked)}x {said(picked[0])}" + (f"  (first differs at {where[0]}" if where else "")
              + (f"; slots aside {aside}, {off} stack operands off)" if where and aside is not None else ")" if where else "")
              + (f"  right at {hit or 'none of them'}" if wanted() and not exact else "")
              + (f"  STILL A CALL, not inlined: {', '.join(calls)}" if calls else "")
              + (f"  {next(r for p, _, r in good if p == picked[0])['n_calls']} CALLS, the original has {their_calls}: not kept"
                 if not exact and lost(next(r for p, _, r in good if p == picked[0])) else ""))
        for w in wrong[:4]:
            print(f"        WRONG TARGET {w}")
    if any(re.search(r"C3861|C2065", r["error"]) for _, r in broken) and len(places) > 1 and not all(s[3] for s in places):
        print("a helper and its use belong together: open both spots with the same word, `<<<< a`")
    if args.keep:
        if better:
            print(f"src/ now has {said(good[0][0])}")
            return
        # the first in order if it beats what is there, else the highest score: was it higher and held back?
        pick, _, r = good[0] if good and any(good[0][0]) and rank(good[0][2]) > rank(now) else max(
            good, key=lambda g: g[2]["score"], default=((), "", {}))
        held = []
        if any(pick) and (rank(r) > rank(now) or r["score"] > now.get("score", 0)):
            if lost(r):
                held.append(f"it has {r['n_calls']} calls, the original {their_calls}")
            if not r["exact"] and r.get("aside", 0) < now.get("aside", 0):
                held.append(f"\"slots aside\" falls from {now['aside']} to {r['aside']}")
            if goal(r) < goal(now):
                held.append(f"it does worse by {'--at' if wanted() else '--slots'}")
        print(f"src/ is unchanged: {said(pick)} ({r['score']}, now {now.get('score', '?')}) is not kept: {'; '.join(held)}"
              if held else "src/ is unchanged: nothing scored higher")


if __name__ == "__main__":
    main()
