#!/usr/bin/env python3
"""Randomised source permuter for one function (decomp-permuter style), VC8 edition.

    tools/permute.py 0x0040c450 [--minutes 3]       one function (address or name)
    tools/permute.py --batch [--minutes 3]          every STUB scoring 95%+ (lane L2)
    tools/permute.py 0x0040c450 --from-file f.cpp   start from the definition in f.cpp
    tools/permute.py --each copy_tail,reload        every STUB, every site of those rules

Candidates are random stacks of 1-3 mutations (tools/mutate.py, saga-pc's rules;
only natural ones, no MATCH-EXCEPTION kind; some may change the meaning, so read a result that is only closer) applied to the
current source of the function. They are compiled a few per cl run in a reduced
unit (tools/reduced.py), in parallel worker processes (`--workers`, default
nproc - 2), and ranked as the loop ranks candidates: exact, then the fuzzy
score, then fewer diffclass hunks. An exact result or a new best counts only
after tools/loop/attempt.py's Judge has compiled it in a copy of the whole file;
when no reduced unit gives the whole file's code, every candidate goes there.

Search: improvements are always accepted, equal scores with probability
`--neutral`, slightly worse ones rarely; after a stretch without a new best it
restarts from the best or the original.

Before the search, the function's linkage is flipped once: `static` changes
VC8's code even with stack arguments, and it is not a change to the function's
text. A new `static` that nothing in the file references gets an
`Unk_InlineUser_<addr>` caller at the end of the file (part of the patch, not of
"source"). The exe's jmp thunks rule out `static` for a thunked function, and
`extern` for one without (brain/vc8/calling-conventions.md). A flip that loses
another matched function of the file is dropped; a better one is where the
search starts.

When everything around the current text
was tried it moves to another candidate as good as the best, and ends when there
is none. An exact find is checked again in a
fresh compile, then minimised: change hunks are reverted one at a time while the
function stays exact. A non-exact best is returned only when it is strictly better
than the start.

search() is the entry point for the loop: it returns the whole function text
ready for the loop's gate. Results go to build/permute/: `<addr>.patch` and one
JSON line per function in journal.jsonl; with --batch, functions already in the
journal are skipped. Nothing in src/ is changed.

`--each KINDS [FUNC]` is not random: it tries every site of the named mutation
kinds once, keeps the best, and repeats until nothing improves. Without FUNC it
runs over every stub (`--workers` at a time, an hour or more with 4); finished
stubs are listed in build/permute/each-KINDS.done and skipped by the next run,
so an interrupted pass resumes with the same command (delete the file to start
over). A better score is only a lead: check in tools/match.py that the original
has the instructions the new spelling adds (`reload` often gains score without).

`--each habits [FUNC]`, or `--all` for every stub, needs no one watching: only
edits that have closed a function before (else-if chains, a tail in every arm,
declaration order and scope, `x = a; x *= b;`, a local or the full path, a
shared loop counter, ...), many per compile (tools/spell.py), then pairs of those
that moved the code towards the original. Moved declarations (most of the sites)
are tried only when the rest moves nothing. 5 cores at nice 19; a patch per
improved stub (build/permute/habit-ADDR.patch) and the table
build/permute/habits.tsv, whose stubs the next run skips. "EXACT" is only said
when the relocations are right too.

`--shift [ADDR,...]` changes nothing: for each stub it compiles a copy with
N = 1 to 64 unused declarations above it, unused locals in it, or statements
that c2 numbers and then drops, and lists the N that make it exact or differ in
fewer places (build/permute/shift.tsv). Exact at some N: the body is right and
the original has that many more symbols or entries. 3 cores; the addresses
given go first.

`--flag-inline [FUNC]` moves flag tests into an inline helper. `--callee-inline [FUNC]` puts `inline` on or off the callees of the same file. `--params [FUNC]` tries parameter orders of static functions (a parameter's place sets
its symbol number), rewriting the calls with them; the patch is build/permute/ADDR.patch.

`--each entries [FUNC]` is for operands the compiler takes the other way round
(`tools/c2trace.py operands`): it tries the behaviour-preserving spellings that
change how many expression entries or which symbol come first
(mutate.ENTRY_KINDS), on the code up to the last differing line that has such a
pair, also all sites of a kind at once (a large shift), and then two of them at a time.

Ported from saga-pc's tools/matching/permute2.py (GPL-3.0,
https://github.com/opensagadev/saga-pc): the search policy and the minimiser
(hunks_of, rebuild, hunk_groups, minimise) are theirs; compiling and scoring
go through the Judge instead of saga-pc's linked build, and the compiles run in
parallel processes. Needs libclang's python bindings.
"""
import argparse
import collections
import contextlib
import copy
import difflib
import functools
import io
import itertools
import json
import multiprocessing
import os
import random
import re
import shutil
import signal
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parent / "loop"))
import attempt  # noqa: E402
import brief  # noqa: E402
import c2trace  # noqa: E402
import diffclass  # noqa: E402
import fuzzy  # noqa: E402
import match  # noqa: E402
import clang.cindex as ci  # noqa: E402
import mutate  # noqa: E402
import reduced  # noqa: E402
import rewrite  # noqa: E402
import spell  # noqa: E402

OUT = match.BUILD / "permute"
WORK = OUT / ("work-" + os.environ.setdefault("LB1_PERMUTE_ID", str(os.getpid())))
WEIGHTS = ([1, 2, 3], [0.6, 0.3, 0.1])
BATCH = 4  # candidates per cl run
MISSES = 200  # repeats in a row that mean everything around the current text was tried
STALE = 300  # candidates without a new best before a restart


def key(r):
    return (r["exact"], r["score"], -r["hunks"])


# --- workers: one Judge each, one function ---------------------------------

_job = None


def _init(*job):
    global _job
    signal.signal(signal.SIGINT, signal.SIG_IGN)  # a worker that dies on Ctrl-C loses its task and join() waits for it
    _job = Scorer(*job, WORK / str(os.getpid()))


def _score(codes, floor):
    return _job.batch(codes, floor)


class Scorer:
    """Scores texts of one function. fast() compiles the reduced unit when there is one
    (tools/reduced.py); only full(), the whole file, may call anything exact."""

    def __init__(self, judge, src, addr, name, text, symbol, unit, work):
        self.judge, self.symbol, self.unit, self.work = judge, symbol, copy.copy(unit), work
        self.args = (src, addr, name)
        self.text = text
        if unit:
            self.unit.work = work / "unit"
            self.unit.work.mkdir(parents=True, exist_ok=True)

    def full(self, code):
        return self.judge.evaluate(*self.args, code, self.work, text=self.text, symbol=self.symbol)

    def fast(self, codes):
        if not self.unit:
            return [self.full(c) for c in codes]
        return [self.judge.rank(self.args[1], *got) if got else {"error": "compile"}
                for got in self.unit.compile(codes, self.symbol)]

    def batch(self, codes, floor):
        """Results for `codes`; whatever is exact or ranks above `floor` is measured in the whole file."""
        return [self.full(code) if self.unit and "error" not in r and key(r) > floor else r
                for code, r in zip(codes, self.fast(codes))]


# --- minimiser (saga-pc permute2.py) ---------------------------------------

def tokens(text):
    return re.findall(r"\s+|\w+|\S", text)


def lines(text):
    return text.splitlines(True)


def hunks_of(original, changed, split=tokens):
    """Change hunks (i1, i2, j1, j2) from original to changed, at token level (or `split`)."""
    head = 0
    limit = min(len(original), len(changed))
    while head < limit and original[head] == changed[head]:
        head += 1
    head = original.rfind("\n", 0, head) + 1
    tail = 0
    while tail < limit - head and original[-1 - tail] == changed[-1 - tail]:
        tail += 1
    cut = original.find("\n", len(original) - tail)
    tail = len(original) - cut - 1 if 0 <= cut < len(original) - 1 else 0
    tail = min(tail, len(original) - head, len(changed) - head)
    ends = lambda text: [text[:head]] if head else []
    a = ends(original) + split(original[head:len(original) - tail]) + ([original[len(original) - tail:]] if tail else [])
    b = ends(changed) + split(changed[head:len(changed) - tail]) + ([changed[len(changed) - tail:]] if tail else [])
    matcher = difflib.SequenceMatcher(None, a, b, autojunk=False)
    return a, b, [op for op in matcher.get_opcodes() if op[0] != "equal"]


def rebuild(a, b, ops, keep):
    """Original tokens with only the hunks in `keep` taken from `changed`."""
    out, position = [], 0
    for index, (_, i1, i2, j1, j2) in enumerate(ops):
        out.extend(a[position:i1])
        out.extend(b[j1:j2] if index in keep else a[i1:i2])
        position = i2
    out.extend(a[position:])
    return "".join(out)


def hunk_groups(a, b, ops, original):
    """Hunks that only make sense together: a moved text (deleted here, inserted there) and
    hunks that share an identifier the original does not have (a new local's declaration,
    assignment and uses)."""
    known = set(re.findall(r"[A-Za-z_]\w*", original))
    parent = list(range(len(ops)))

    def find(x):
        while parent[x] != x:
            parent[x] = parent[parent[x]]
            x = parent[x]
        return x

    def union(x, y):
        parent[find(x)] = find(y)

    inserted = ["".join(b[j1:j2]) for _, _, _, j1, j2 in ops]
    deleted = ["".join(a[i1:i2]) for _, i1, i2, _, _ in ops]
    owners = {}
    for k, text in enumerate(inserted):
        for name in set(re.findall(r"[A-Za-z_]\w*", text)) - known:
            owners.setdefault(name, []).append(k)
    for ks in owners.values():
        for k in ks[1:]:
            union(ks[0], k)
    for p, removed in enumerate(deleted):
        if re.search(r"[A-Za-z_]\w*", removed) and len(removed.strip()) >= 6:
            for q, added in enumerate(inserted):
                if q != p and added.strip() == removed.strip():
                    union(p, q)
    groups = {}
    for k in range(len(ops)):
        groups.setdefault(find(k), set()).add(k)
    return list(groups.values())


def _minimise_pass(score, original, found, good, split):
    a, b, ops = hunks_of(original, found, split)
    groups = hunk_groups(a, b, ops, original)
    keep = set(range(len(ops)))
    changed = True
    while changed:
        changed = False
        for group in sorted(groups, key=len, reverse=True):
            if not group <= keep:
                continue
            trial = keep - group
            value = score(rebuild(a, b, ops, trial))
            if value is not None and good(value):
                keep = trial
                changed = True
        if changed:
            continue
        # Hunks that only work together without sharing a new name: revert neighbouring groups pairwise.
        live = sorted((g for g in groups if g <= keep), key=min)
        for first, second in zip(live, live[1:]):
            if not (first | second) <= keep:
                continue
            trial = keep - first - second
            value = score(rebuild(a, b, ops, trial))
            if value is not None and good(value):
                keep = trial
                changed = True
    return rebuild(a, b, ops, keep)


def minimise(score, original, found, good):
    """Revert groups of change hunks while `good(result)` holds: whole changed lines first,
    then single tokens. `score(code)` is a result or None."""
    current = _minimise_pass(score, original, found, good, lines)
    return _minimise_pass(score, original, current, good, tokens)


# --- linkage ----------------------------------------------------------------

def relinked(text, addr, name):
    """Texts of the file with the linkage of the function at `addr` flipped, the plainest first: a
    new `static` alone, then with a caller, for a function VC8 would otherwise drop."""
    start, opened, _ = attempt.span(text, addr)
    head = text[start:opened]
    if "::" in name or re.search(r'\binline\b|\b__forceinline\b|extern "C"', head):
        return
    static = re.match(r"\s*static\b\s*", head)
    thunk, last = brief.thunk_rule()
    if brief.ILT[1] <= addr <= last and bool(static) != (addr in thunk):
        return  # the linkage already is the original's
    if static:
        out = text[:start] + head[static.end():] + text[opened:]
        yield re.sub(rf"^static (?=[^;{{}}()]*\b{re.escape(name)}\s*\([^;{{}}]*\);)", "", out, flags=re.M)
        return
    out = text[:start] + "static " + text[start:]
    yield out
    head = re.sub(r"//[^\n]*|/\*.*?\*/", " ", head, flags=re.S)
    m = re.search(rf"\b{re.escape(name)}\s*\(([^()]*)\)\s*$", head)
    if not m:
        return
    params = [p.strip() for p in m[1].split(",") if p.strip() not in ("", "void")]
    args = [re.search(r"(\w+)$", re.sub(r"\[[^\]]*\]", "", p).strip()) for p in params]
    if all(args):
        ret = head[:m.start()].strip()
        call = f"{name}({', '.join(a[1] for a in args)});"
        yield (f"{out.rstrip()}\n\n{ret} Unk_InlineUser_{addr:08x}({', '.join(params)}) "
               f"{{ {call if ret.split()[-1] == 'void' else 'return ' + call} }}\n")


def loses(judge, src, addr, before, after):
    """Does a function of `src`, other than the one at `addr`, match in object `before` but not in `after`?"""
    funcs = [match.functions_in_obj(obj) for obj in (before, after)]
    for a, n in match.annotations(src):
        if a == addr:
            continue
        exact = []
        for f in funcs:
            try:
                exact.append(judge.rank(a, *match.find(f, n, match.SIG.get((src, a)))[0])["exact"])
            except LookupError:
                exact.append(False)
        if exact == [True, False]:
            return True
    return False


# --- search ----------------------------------------------------------------

def locate(sel):
    """(source, addr, name) of the FUNCTION or STUB that `sel` (address or name) selects."""
    found = diffclass.targets([sel if isinstance(sel, str) else f"{sel:08x}"])
    if not found:
        raise ValueError(f"no annotated function matches {sel}")
    if len({a for _, a, _, _ in found}) > 1:
        raise ValueError(f"{sel} names several functions: " + ", ".join(f"{a:#x}" for _, a, _, _ in found))
    src, addr, name, _ = found[0]
    return src, addr, name


def unified(src, a, b):
    rel = src.relative_to(match.ROOT).as_posix()
    return "".join(difflib.unified_diff(a.splitlines(True), b.splitlines(True), "a/" + rel, "b/" + rel))


def search(addr, minutes, seed=0, workers=None, start_code=None, neutral=0.15, log=lambda m: None, save=lambda r: None):
    """Permute the function at `addr` (int, or name) for `minutes`.

    {"exact", "source" (the whole function definition when exact, or when strictly better
    than the start; else None), "score", "start", "tried",
    "patch" (unified diff of the file, "" without a source), plus hunks, start_hunks,
    gains {mutation kind: new bests it took part in}, path (kinds applied to the best), seconds, rate (candidates/s)}.
    `start_code` replaces the function's current text as the starting point.
    `save` gets the result as soon as it is known, before the workers are shut down."""
    src, addr, name = locate(addr)
    raw = src.read_bytes()
    if not raw.isascii():
        raise ValueError(f"{src.name} is not ASCII; the permuter works on latin-1 text and would rewrite it")
    original = raw.decode("latin-1")
    start, opened, end = attempt.span(original, addr)
    prefix, suffix = original[:start], original[end:]
    first = start_code.strip("\n") if start_code is not None else original[start:end]
    base = plain = prefix + first + suffix
    workers = workers or max(1, (os.cpu_count() or 3) - 2)
    function = name.split("::")[-1]
    began = time.time()
    shutil.rmtree(WORK, ignore_errors=True)
    judge = attempt.Judge()
    init = judge.evaluate(src, addr, name, first, WORK / "main", text=base)
    if "error" in init:
        raise ValueError("the starting function does not compile (or is not in the object): " + init["error"])
    log(f"start {init['score']}% hunks {init['hunks']} class {init['class']}")
    plain_score, plain_hunks, linkage = init["score"], init["hunks"], []
    obj = WORK / "main" / "out.obj"
    for text in () if init["exact"] else relinked(base, addr, name):
        at, _, stop = attempt.span(text, addr)
        flip = judge.evaluate(src, addr, name, text[at:stop], WORK / "link", text=text)
        if "error" in flip:
            continue
        if attempt.better(flip, init) and not loses(judge, src, addr, obj, WORK / "link" / "out.obj"):
            base, first, prefix, suffix, start = text, text[at:stop], text[:at], text[stop:], at
            init, obj, linkage = flip, WORK / "link" / "out.obj", ["linkage"]
            log(f"linkage flipped: {init['score']}% hunks {init['hunks']}")
        break
    if init["exact"]:
        r = {"exact": True, "source": first, "score": 100.0, "start": plain_score, "tried": 0,
             "patch": unified(src, plain, base) if linkage else "", "hunks": 0, "start_hunks": plain_hunks,
             "gains": dict.fromkeys(linkage, 1), "path": linkage, "seconds": round(time.time() - began, 1),
             "rate": 0, "duplicates": 0, "file": src.relative_to(match.ROOT).as_posix(), "name": name,
             "addr": f"{addr:#010x}"}
        save(r)
        return r
    rng = random.Random(seed)
    parser = mutate.Parser(src, rewrite.analysis_args(src))
    tu = parser.parse(base)
    symbol = judge.symbol(src, addr, name, obj)
    try:
        unit = reduced.Unit(src, base, start, start + len(first), tu, WORK / "unit")
        unit.fit(first, symbol, attempt.read_function(obj, symbol))
        log(f"reduced unit: {unit.kept} of {len(unit.defs)} functions")
    except LookupError as e:
        unit = None
        log(f"compiling the full file: {e}")
    before, after = reduced.hollow(tu, src, base, start, start + len(first))
    job = (judge, src, addr, name, base, symbol, unit)
    best_code, best, best_path = first, init, []
    cur_text, cur, cur_path = base, init, []
    seen, gains = {first}, collections.Counter()
    sites_text, sites, location = None, [], None
    deadline = time.time() + minutes * 60
    tried = duplicates = stale = failed = 0
    exact_code = None
    pool = multiprocessing.get_context("fork").Pool(workers, _init, job)
    flying = []
    level = []  # (code, path) of untried starting points as good as the best
    spent = None  # the text whose neighbours are used up
    try:
        while time.time() < deadline and exact_code is None:
            batch, misses = [], 0
            while len(flying) < 2 * workers and cur_text != spent and misses < MISSES:
                if sites_text != cur_text:
                    try:
                        func = mutate.Function(parser.parse(before + cur_text[start:len(cur_text) - len(suffix)] + after),
                                               cur_text, src, function, location,
                                               offset=attempt.span(cur_text, addr)[1])
                        location = func.location
                        sites = [s for s in mutate.sites(func) if s.kind not in mutate.EXCEPTION_KINDS]
                        sites_text = cur_text
                    except (ValueError, StopIteration, LookupError) as e:
                        log(f"parse failed: {e}")
                        failed += 1
                        if best_code == first or failed > 20:
                            raise ValueError(f"mutation engine cannot parse the function: {e}")
                        cur_text, cur, cur_path = prefix + best_code + suffix, best, best_path
                        sites_text = None
                        location = None
                        continue
                if not sites:
                    break
                misses += 1
                chosen = mutate.combine(rng, sites, rng.choices(*WEIGHTS)[0])
                try:
                    text = mutate.apply(cur_text, chosen)
                except ValueError:
                    continue
                if not (text.startswith(prefix) and text.endswith(suffix)):
                    continue
                code = text[len(prefix):len(text) - len(suffix)]
                if code in seen:
                    duplicates += 1
                    continue
                seen.add(code)
                misses = 0
                batch.append((text, code, cur_path + [s.kind for s in chosen]))
                if len(batch) == (BATCH if unit else 1):
                    flying.append((pool.apply_async(_score, ([c for _, c, _ in batch], key(best))), batch))
                    batch = []
            if misses == MISSES:
                spent = cur_text
            if batch:
                flying.append((pool.apply_async(_score, ([c for _, c, _ in batch], key(best))), batch))
            if not flying:
                if not level or duplicates > 2000 and duplicates > 5 * tried:
                    break
                code, cur_path = level.pop(rng.randrange(len(level)))
                cur_text, cur = prefix + code + suffix, best
                continue
            done = [f for f in flying if f[0].ready()]
            if not done:
                time.sleep(0.01)
                continue
            for item in done:
                flying.remove(item)
            for result, (text, code, path) in ((r, c) for f in done for r, c in zip(f[0].get(), f[1])):
                tried += 1
                if "error" in result:
                    continue
                if result["exact"]:
                    exact_code, best_code, best, best_path = code, code, result, path
                    log(f"{tried:6} EXACT via {', '.join(path)}")
                    gains.update(set(path[len(cur_path):]) or {path[-1]})
                    break
                if key(result) > key(cur):
                    kinds = set(path[len(cur_path):]) or {path[-1]}
                    cur_text, cur, cur_path = text, result, path
                    if key(result) > key(best):
                        best_code, best, best_path = code, result, path
                        stale = 0
                        level = []
                        gains.update(kinds)
                        log(f"{tried:6} best {result['score']}% hunks {result['hunks']} via "
                            f"{', '.join(path[-3:])}")
                    continue
                if key(result) == key(best):
                    level.append((code, path))
                if key(result) == key(cur) and rng.random() < neutral:
                    cur_text, cur, cur_path = text, result, path
                elif result["score"] >= cur["score"] - 0.5 and rng.random() < 0.02:
                    cur_text, cur, cur_path = text, result, path
                stale += 1
                if stale > STALE:
                    stale = 0
                    if rng.random() < 0.5:
                        cur_text, cur, cur_path = prefix + best_code + suffix, best, best_path
                    else:
                        cur_text, cur, cur_path = base, init, []
        pool.close()
        searched = time.time() - began
        final = None
        scorer = Scorer(*job, WORK / "main")

        def smallest(code, good):
            """`code` minimised to what the whole file still finds good. The reduced unit may choose the
            hunks; when the whole file disagrees with it, the whole file chooses them."""
            for score in dict.fromkeys((scorer.fast if unit else None, scorer.full)):
                if score is None:
                    continue
                one = (lambda c: score([c])[0]) if score == scorer.fast else score
                result = minimise(lambda c: None if "error" in (r := one(c)) else r, first, code, good)
                check = scorer.full(result)
                if "error" not in check and good(check):
                    return result, check
            return code, scorer.full(code)

        if exact_code is not None:
            if not scorer.full(exact_code).get("exact"):
                log("exact find does not reproduce in a fresh compile; dropped")
                exact_code, best = None, init
            else:
                final, _ = smallest(exact_code, lambda r: r["exact"])
                log(f"minimised: {len(hunks_of(first, exact_code)[2])} -> {len(hunks_of(first, final)[2])} hunks")
        elif key(best) > key(init):
            floor = key(best)
            final, best = smallest(best_code, lambda r: key(r) >= floor)
        exact = exact_code is not None and final is not None
        if linkage:
            final = final or first
            gains.update(linkage)
        changed = final and prefix + final + suffix != plain
        r = {"exact": exact, "source": final, "score": 100.0 if exact else best["score"], "start": plain_score,
             "tried": tried, "patch": unified(src, plain, prefix + final + suffix) if changed else "",
             "hunks": 0 if exact else best["hunks"], "start_hunks": plain_hunks, "gains": dict(gains),
             "path": linkage + best_path, "seconds": round(time.time() - began, 1),
             "rate": round(tried / searched, 2), "duplicates": duplicates,
             "file": src.relative_to(match.ROOT).as_posix(), "name": name, "addr": f"{addr:#010x}"}
        save(r)
    finally:
        # Never terminate(): while the task handler is still writing a task larger than the pipe,
        # Pool's drain can see the pipe empty between two writes, stop, and then wait for that
        # writer for ever. close() lets the workers take what is queued and exit by themselves.
        pool.close()
        pool.join()
        shutil.rmtree(WORK, ignore_errors=True)
    return r


# --- command line ----------------------------------------------------------

JOURNAL = OUT / "journal.jsonl"


def journalled():
    if not JOURNAL.is_file():
        return set()
    return {json.loads(l)["addr"] for l in JOURNAL.read_text().splitlines() if l.strip()}


def near_exact():
    """Addresses of every STUB scoring 95%+, best first: lane L2 of build/loop/lanes.tsv and any other."""
    scores = fuzzy.stub_scores(match.orig_sizes().get)
    lanes = match.BUILD / "loop" / "lanes.tsv"
    if lanes.is_file():
        for row in lanes.read_text().splitlines()[1:]:
            c = row.split("\t")
            if c[1] == "L2" and c[4] == "stub" and c[5]:
                scores.setdefault(int(c[0], 16), float(c[5]))
    return [a for a, s in sorted(scores.items(), key=lambda kv: (-kv[1], kv[0])) if s >= 95]


def run(sel, args, record):
    log = lambda m: print(f"{time.strftime('%H:%M:%S')} [{sel}] {m}", file=sys.stderr, flush=True)
    code = Path(args.from_file).read_text().strip("\n") if args.from_file else None

    def save(r):
        if not record:
            return
        OUT.mkdir(parents=True, exist_ok=True)
        if r.get("patch"):
            patch = OUT / f"{int(r['addr'], 16):08x}.patch"
            patch.write_text(r["patch"])
            r["patch_file"] = patch.relative_to(match.ROOT).as_posix()
        with JOURNAL.open("a") as f:
            f.write(json.dumps({k: v for k, v in r.items() if k not in ("patch", "source")}) + "\n")

    try:
        r = search(sel, args.minutes, args.seed, args.workers, code, args.neutral, log, save)
    except (ValueError, LookupError) as e:
        r = {"addr": sel if isinstance(sel, str) else f"{sel:#010x}", "error": str(e)[:300]}
        save(r)
    shown = {k: v for k, v in r.items() if k != "patch"}
    print(json.dumps(shown), flush=True)
    return r


# --- one kind at a time (--each) -------------------------------------------

PAIRS = 600  # two sites at once: the most variants tried in one round


def shiftable(src, addr, name, symbol):
    """The last line that differs from the original and holds a pair c2 ordered by entry or symbol
    numbers, or 0: code after it cannot change those numbers."""
    events, listing = c2trace.trace("operands", src, addr, symbol)
    base = c2trace.function_base(listing, symbol, name.split("::")[-1], src.read_text(errors="replace"))
    lines, _ = c2trace.differing_lines(src, addr, name, listing, symbol)
    lines |= {line + 1 for line in lines}
    near = c2trace.pairs_near(*c2trace.operand_pairs(events, base), lines)
    return max((max(at) for at in near.values()), default=0)


def rounds(sites, got, best):
    """Every two of `sites` (for `entries`, where one more number often does nothing alone), those
    that cost nothing on their own first. `got` is each site's result, in order."""
    harmless = [r is not None and "error" not in r and key(r)[0] >= key(best)[0] for r in got]
    order = sorted(itertools.combinations(range(len(sites)), 2), key=lambda p: -(harmless[p[0]] + harmless[p[1]]))
    return [[sites[i], sites[j]] for i, j in order if not sites[i].overlaps(sites[j])][:PAIRS]


def every(sites):
    """For each kind with several sites, all of them at once (as many as do not overlap): a large
    renumbering of the entries takes many places changing together."""
    groups, shapes = [], {}
    for kind in dict.fromkeys(s.kind for s in sites):
        if kind == "parens":
            continue
        group = []
        for site in (s for s in sites if s.kind == kind):
            if not any(site.overlaps(other) for other in group):
                group.append(site)
        groups.append(group)
    # Parentheses nest, so two pairs never get in each other's way. One shape goes together in one
    # statement, and in every statement up to one (the last is the whole function).
    for site in (s for s in sites if s.kind == "parens"):
        shape, _, line = site.note.split()
        shapes.setdefault(shape, {}).setdefault(int(line), []).append(site)
    for statements in shapes.values():
        upto = []
        for _, group in sorted(statements.items()):
            upto = upto + group
            groups += [group, upto] if upto != group else [group]
    return [group for group in groups if len(group) > 1]


def each(job):
    """Greedy pass over the sites of `kinds` for one function: (address, report line or None)."""
    addr, kinds = job
    work = WORK / f"each_{addr:08x}"
    try:
        src, addr, name = locate(addr)
        text = src.read_bytes().decode("latin-1")
        start, _, end = attempt.span(text, addr)
        prefix, suffix = text[:start], text[end:]
        shutil.rmtree(work, ignore_errors=True)
        judge = attempt.Judge()
        parser = mutate.Parser(src, rewrite.analysis_args(src))
        code, path, symbol, first, best = text[start:end], [], None, None, None
        # both kinds renumber table entries: only the lines up to an operand sort, sites together
        entries, limit, tried = bool(kinds & {"entries", "parens"}), None, 0
        if "entries" in kinds:
            kinds = kinds | mutate.ENTRY_KINDS
        while len(path) < 12:
            whole = prefix + code + suffix
            tu = parser.parse(whole)
            func = mutate.Function(tu, whole, src, name.split("::")[-1], offset=attempt.span(whole, addr)[1])
            sites = [s for s in mutate.sites(func) if s.kind in kinds]
            if limit:
                end_of_limit = sum(len(line) for line in whole.splitlines(True)[:limit])
                sites = [s for s in sites if s.edits[0][0] < end_of_limit]
            if not sites:
                break
            if first is None:
                first = best = judge.evaluate(src, addr, name, code, work / "main", text=text)
                if "error" in first or first["exact"]:
                    why = "already exact" if first.get("exact") else f"does not compile: {first['error']}"
                    return job[0], None, f"{addr:#010x} 0 tried, {why}"
                symbol = judge.symbol(src, addr, name, work / "main" / "out.obj")
                if entries:
                    limit = shiftable(src, addr, name, symbol)
                    if not limit:
                        return job[0], f"{addr:#010x} no operand sort on the lines that differ", None
                    continue
            try:
                unit = reduced.Unit(src, whole, start, start + len(code), tu, work / "unit")
                unit.fit(code, symbol, attempt.read_function(work / "main" / "out.obj", symbol))
            except LookupError:
                unit = None

            def score(variants):
                codes = [mutate.apply(whole, v)[start:] for v in variants]
                codes = [c[:len(c) - len(suffix)] for c in codes]
                if unit:
                    got = [judge.rank(addr, *g) if g else {"error": "compile"} for g in unit.compile(codes, symbol)]
                else:
                    got = [judge.evaluate(src, addr, name, c, work / "full", text=text, symbol=symbol) for c in codes]
                return codes, got

            def take(variants, codes, got):
                """Move to the best variant the whole file confirms. A rewrite that is only right
                when it is exact (Site.safe) is taken only then."""
                nonlocal code, best
                better = sorted((i for i, r in enumerate(got) if "error" not in r and key(r) > key(best)
                                 and (r["exact"] or all(s.safe for s in variants[i]))),
                                key=lambda i: key(got[i]), reverse=True)
                for i in better[:3]:
                    result = judge.evaluate(src, addr, name, codes[i], work / "main", text=text, symbol=symbol)
                    if "error" not in result and key(result) > key(best):
                        code, best = codes[i], result
                        path.extend(s.kind for s in variants[i])
                        return True
                return False

            singles = [[s] for s in sites]
            if entries:
                singles += every(sites)
            codes, got = score(singles)
            tried += len(singles)
            if not take(singles, codes, got):
                if not entries:
                    break
                pairs = rounds(sites, got[:len(sites)], best)
                tried += len(pairs)
                if not pairs or not take(pairs, *score(pairs)):
                    break
            if best["exact"]:
                break
        if not path:
            return job[0], None, f"{addr:#010x} {tried} tried, none better" + (f" (best {best['score']})" if best else "")
        rel = src.relative_to(match.ROOT).as_posix()
        (WORK / f"{addr:08x}.patch").write_text(unified(src, text, prefix + code + suffix), encoding="latin-1")
        score = "EXACT" if best["exact"] else best["score"]
        return job[0], f"{addr:#010x} {first['score']} -> {score} {'+'.join(path)} {rel} {name}", None
    except (OSError, ValueError, LookupError, UnicodeError, c2trace.TraceError) as e:  # one stub must not stop the pass
        return job[0], f"{addr:#010x} skipped: {e}", None
    finally:
        shutil.rmtree(work, ignore_errors=True)


# --- habits (--each habits, --all) ---------------------------------------------

HABITS = frozenset({
    "decl_order", "split_multi_decl", "swap_decls", "sink_decl", "hoist_decl", "split_init", "join_init",
    "inline_local", "temp_expr", "hoist_load", "reload", "forward_temp", "element_pointer", "inline_pointer",
    "keep_value", "read_back", "merge_assign", "compound_assign", "expand_assign", "two_steps", "one_step",
    "int_type", "signedness", "signs", "invert_if", "guard_to_else", "else_to_guard", "wrap_to_guard",
    "guard_to_wrap", "early_return", "copy_tail", "join_tail", "reuse_variable", "own_counter",
})
# May change the meaning, but a habit: kept when only closer, and marked for a human to read.
CHECK = frozenset({"two_steps", "one_step", "int_type", "signedness", "signs", "bool_flag", "reload",
                   "keep_value", "read_back", "reread", "cast"})
HABIT_BATCH, HABIT_PAIRS, HABIT_STEPS, HABIT_COMBOS = 24, 200, 6, 400
STEERING = re.compile(r"\bvolatile\b|\bregister\b|\b__assume\b|\bif\s*\((?:0|false)\)")
TWIN_ARMS = re.compile(r"\{([^{}]*)\}else\{\1\}")
TABLE = OUT / "habits.tsv"
BELOW_ZERO = re.compile(r"\((?:unsigned[\w ]*|u8|u16|u32|u64)\)\s*\(?[^;<>&|=]*?\)?\s*<\s*0\b(?!\.)")
RETYPED = re.compile(r"([\w.]+) ([iu])(\d+)->([iu])(\d+)")


def loses(site, code):
    """A retyped local that drops bits, or that makes a `< 0` test never true."""
    change = RETYPED.search(site.note)
    if not change or site.kind not in ("int_type", "signedness"):
        return False
    name, was, width, now, new_width = change.groups()
    return int(new_width) < int(width) \
        or was == "i" and now == "u" and bool(re.search(rf"\b{re.escape(name)}\b\s*<\s*0\b(?!\.)", code))


def steers(old, new):
    """Does `new` force the compiler's hand where `old` did not?"""
    squash = lambda c: re.sub(r"\s+", "", re.sub(r"//[^\n]*", "", c))
    return len(STEERING.findall(new)) > len(STEERING.findall(old)) \
        or len(BELOW_ZERO.findall(new)) > len(BELOW_ZERO.findall(old)) \
        or len(TWIN_ARMS.findall(squash(new))) > len(TWIN_ARMS.findall(squash(old)))


def static_head(code):
    return bool(re.search(r"\bstatic\b", code[:code.find("{")]))


@functools.cache
def sources():
    return {f: f.read_text(encoding="latin-1") for f in match.SRC.rglob("*") if f.suffix in (".c", ".cpp", ".h")}


def used_elsewhere(name, src):
    """Does another file name the function? Then it cannot be `static`."""
    word = re.compile(rf"\b{re.escape(name)}\b")
    return any(f != src and word.search(text) for f, text in sources().items())


def combos(sites, moved):
    """Pairs, then triples, of the sites that often only work together; those with a site that alone
    moved the output first."""
    for size in (2, 3):
        picks = (p for p in itertools.combinations(sites, size)
                 if not any(a.overlaps(b) for a, b in itertools.combinations(p, 2)))
        rare = ("static", "reread", "hoist_top")  # few sites, among hundreds of casts and compares
        yield from sorted(picks, key=lambda p: (-sum(s in moved for s in p),
                                                -sum(s.kind in rare for s in p)))[:HABIT_COMBOS]


def static_callees(src, addr, name, text, parser, work, matched):
    """(description, edits) putting `static` on the callees only this file names."""
    tu = parser.parse(text)
    func = mutate.Function(tu, text, src, name.split("::")[-1], offset=attempt.span(text, addr)[1])
    found = []
    for callee, nodes in file_callees(tu, func).items():
        if callee.semantic_parent.kind != ci.CursorKind.TRANSLATION_UNIT or used_elsewhere(callee.spelling, src) \
                or any(n.storage_class == ci.StorageClass.STATIC for n in nodes):
            continue
        edits = []
        for node in nodes:
            at = func.span(node)[0]
            linkage = re.match(r'extern\s*"C"\s*', text[at:at + 20])
            at += linkage.end() if linkage else 0
            edits.append((at, at, "static "))
        found.append((callee.spelling, edits))
    groups = [[c] for c in found] + ([found] if len(found) > 1 else [])
    return [("static (callee " + ",".join(n for n, _ in g) + ")", [e for _, edits in g for e in edits])
            for g in groups]


def habits(addr):
    """Every habit edit of one stub, many per compile, then pairs of those that moved the code towards
    the original, then pairs and triples of TOGETHER_RULES: (addr, row of TABLE)."""
    work = WORK / f"habits_{addr:08x}"
    row = lambda before, after, edit, rel="": (addr, f"{addr:#010x}\t{before}\t{after}\t{edit}\t{rel}")
    try:
        src, addr, name = locate(addr)
        text = src.read_bytes().decode("latin-1")
        start, opened, end = attempt.span(text, addr)
        prefix, suffix = text[:start], text[end:]
        whole_of = lambda c: prefix + c + suffix
        shutil.rmtree(work, ignore_errors=True)
        work.mkdir(parents=True)
        spell.WORK = work
        judge = spell.judge()
        parser = mutate.Parser(src, rewrite.analysis_args(src))
        theirs = spell.original_calls(addr)
        batched = "::" not in name
        rank = lambda r: (r["exact"], r["score"], r["aside"])

        def real(c):
            """One normal compile; "exact" only if `make match` would agree."""
            r = spell.score((src, addr, name, whole_of(c), work / "one.obj"))
            if r.get("exact"):
                bad = spell.relocated(src, addr, name, r["obj"])
                r.update(aside=100.0, slots=0)
                if bad:
                    r.update(exact=False, wrong=bad)
            return r

        code = original = text[start:end]
        first = best = real(code)
        if "error" in first:
            return row("-", "-", f"does not compile: {first['error']}"[:160].replace("\t", " "))
        if first["exact"]:
            return row(100.0, "EXACT", "already exact")
        symbol = judge.symbol(src, addr, name, work / "one.obj")
        reference = attempt.read_function(work / "one.obj", symbol)

        def measure(base, tu, codes):
            """Each code's result, or None where it does not compile."""
            nonlocal batched
            got = [None] * len(codes)
            static = static_head(base)
            alike = [i for i, c in enumerate(codes) if static_head(c) == static]
            for k in range(0, len(alike), HABIT_BATCH):
                if not batched or static:  # copies of a static function change each other's convention
                    break
                some = alike[k:k + HABIT_BATCH]
                with contextlib.redirect_stdout(io.StringIO()):
                    results = spell.together(src, addr, name, whole_of(base),
                                             [whole_of(c) for c in [base, *(codes[i] for i in some)]])
                batched = bool(results)
                for n, r in results.items():
                    if n:
                        got[some[n - 1]] = r
            # a `static` put on or taken off needs the whole file
            for i in set(range(len(codes))) - set(alike):
                r = real(codes[i])
                got[i] = None if "error" in r else r
            missing = [i for i in alike if got[i] is None]
            unit = None
            if len(missing) > 3:
                try:
                    unit = reduced.Unit(src, whole_of(base), start, start + len(base), tu, work / "unit")
                    unit.fit(base, symbol, reference if base == original and not path else
                             attempt.read_function(work / "base.obj", symbol))
                except (LookupError, OSError):
                    unit = None
            if unit:
                for i, pair in zip(missing, unit.compile([codes[i] for i in missing], symbol)):
                    if pair:
                        r = dict(judge.rank(addr, *pair), code=pair[0], relocs=pair[1])
                        if not r["exact"]:
                            r["aside"], r["slots"], _ = spell.towards(addr, *pair)
                        got[i] = r
            else:
                for i in missing:
                    r = real(codes[i])
                    got[i] = None if "error" in r else r
            for r in got:
                if r and r["exact"]:
                    r.update(aside=100.0, slots=0)
            return got

        def better(r, now):
            if r["exact"]:
                return True
            if abs(r["n_calls"] - theirs) > abs(now["n_calls"] - theirs):  # a call inlined away or added
                return False
            return r["score"] >= now["score"] and r["aside"] >= now["aside"] and rank(r) > rank(now)

        def take(variants, got):
            """Move to the best variant a normal compile confirms."""
            nonlocal code, best
            here = spell.output(best)
            up = sorted((i for i, (v, _) in enumerate(variants)
                         if (r := got[i]) and (r["exact"] or r["score"] >= best["score"] and r["aside"] >= best["aside"]
                                               and rank(r) > rank(best) and all(s.safe or s.kind in CHECK for s in v))),
                        key=lambda i: rank(got[i]), reverse=True)
            tried = {here}
            for i in up:
                if spell.output(got[i]) in tried:
                    continue
                tried.add(spell.output(got[i]))
                v, new = variants[i]
                r = real(new)
                if "error" not in r and better(r, best) and (r["exact"] or all(s.safe or s.kind in CHECK for s in v)):
                    code, best = new, r
                    shutil.copyfile(r["obj"], work / "base.obj")
                    path.extend(v)
                    return True
                if len(tried) > 6:
                    break
            return False

        path = []
        matched = [(a, n) for a, n in match.annotations(src) if a != addr]

        def callees():
            """`static` on callees, outside the function: whole-file compiles, matched ones stay exact."""
            nonlocal prefix, suffix, start, best
            exact = None
            for what, edits in static_callees(src, addr, name, whole_of(code), parser, work, matched):
                new = mutate.apply(whole_of(code), [mutate.Site(edits, "static")])
                got = whole_file(judge, src, addr, name, new, work / "callee", matched)
                if exact is None:
                    exact = whole_file(judge, src, addr, name, whole_of(code), work / "callee", matched)[1]
                if not got or not got[1] >= exact:
                    continue
                begin = attempt.span(new, addr)
                kept = prefix, suffix
                prefix, suffix = new[:begin[0]], new[begin[2]:]
                r = real(code)
                if "error" in r or not better(r, best):
                    prefix, suffix = kept
                    continue
                start, best = len(prefix), r
                shutil.copyfile(r["obj"], work / "base.obj")
                path.append(mutate.Site(edits, what))
                return

        shutil.copyfile(work / "one.obj", work / "base.obj")
        callees()
        while len(path) < HABIT_STEPS and not best["exact"]:
            whole = whole_of(code)
            tu = parser.parse(whole)
            func = mutate.Function(tu, whole, src, name.split("::")[-1], offset=attempt.span(whole, addr)[1])
            sites = [s for s in mutate.sites(func) if s.kind in HABITS] + mutate.sites(func, rules=mutate.HABIT_RULES)
            sites = [s for s in sites if not loses(s, code)]
            if used_elsewhere(name, src):
                sites = [s for s in sites if (s.kind, s.note) != ("static", "on the function")]
            together = mutate.sites(func, rules=mutate.TOGETHER_RULES)
            together = [s for s in sites if s.edits in {t.edits for t in together}]
            cut = lambda v: mutate.apply(whole, v)[start:len(mutate.apply(whole, v)) - len(suffix)]
            near = []
            # moved declarations are most of the sites and rarely the answer: after everything else
            for group in ([s for s in sites if s.kind != "move_decl"], [s for s in sites if s.kind == "move_decl"]):
                singles = [([s], c) for s in group if not steers(code, c := cut([s]))]
                got = measure(code, tu, [c for _, c in singles])
                if take(singles, got):
                    break
                here = spell.output(best)
                new = [(singles[i][0][0], r) for i, r in enumerate(got) if r and spell.output(r) != here
                       and (r["score"] > best["score"] or r["aside"] > best["aside"]
                            or r["aside"] == best["aside"] and r["slots"] < best.get("slots", 0))]
                both = sorted(itertools.chain(itertools.combinations(new, 2), itertools.product(near, new)),
                              key=lambda p: -(p[0][1]["aside"] + p[1][1]["aside"]))
                near += new
                pairs = []
                for (a, _), (b, _) in both:
                    if len(pairs) == HABIT_PAIRS:
                        break
                    if not a.overlaps(b) and not steers(code, c := cut([a, b])):
                        pairs.append(([a, b], c))
                if pairs and take(pairs, measure(code, tu, [c for _, c in pairs])):
                    break
                if not group or group[0].kind == "move_decl":
                    continue
                several = [(list(p), c) for p in combos(together, {s for s, _ in near})
                           if not steers(code, c := cut(list(p)))]
                if several and take(several, measure(code, tu, [c for _, c in several])):
                    break
            else:
                break
        rel = src.relative_to(match.ROOT).as_posix()
        if not path:
            return row(first["score"], first["score"], "-", rel)
        (OUT / f"habit-{addr:08x}.patch").write_text(unified(src, text, whole_of(code)), encoding="latin-1")
        edit = " + ".join(f"{s.kind} ({s.note})" for s in path)
        if not all(s.safe for s in path):
            edit += " [check meaning]"
        if best["score"] == first["score"]:
            edit += f" [slots aside {first['aside']} -> {best['aside']}]"
        if best.get("wrong") and best["score"] == 100.0:
            edit += " [relocations wrong]"
        return row(first["score"], "EXACT" if best["exact"] else best["score"], edit, rel)
    except (OSError, ValueError, LookupError, UnicodeError) as e:  # one stub must not stop the sweep
        return row("-", "-", f"skipped: {e}"[:160].replace("\t", " ").replace("\n", " "))
    finally:
        shutil.rmtree(work, ignore_errors=True)


def sweep(sel):
    """habits() over one function, or every stub (85-98 first): patches and a table in build/permute/."""
    os.nice(19)
    os.sched_setaffinity(0, sorted(os.sched_getaffinity(0))[:5])  # inherited by every cl
    WORK.mkdir(parents=True, exist_ok=True)
    rows = dict(l.split("\t", 1) for l in TABLE.read_text().splitlines()) if TABLE.exists() else {}
    if sel:
        addrs = [locate(sel)[1]]
    else:
        scores = fuzzy.stub_scores(match.orig_sizes().get)
        addrs = sorted((a for f in sorted(match.SRC.rglob("*.cpp")) for a, _ in match.annotations(f, stubs=True)
                        if f"{a:#010x}" not in rows), key=lambda a: (not 85 <= scores.get(a, 0) <= 98, -scores.get(a, 0), a))
        print(f"{len(addrs)} stubs to sweep ({len(rows)} in {TABLE.relative_to(match.ROOT)})", flush=True)
    if not addrs:
        return
    spell.checker()  # built once, shared with the forked workers
    with multiprocessing.get_context("fork").Pool(min(5, len(addrs)), maxtasksperchild=4) as pool:
        for addr, line in pool.imap_unordered(habits, addrs):
            before, after, edit = line.split("\t")[1:4]
            if after != before and after != "-" or sel or "[slots" in edit:
                print(line.replace("\t", "  "), flush=True)
            if not sel:
                with TABLE.open("a") as out:
                    out.write(line + "\n")


# --- shift probe (--shift): a diagnosis, never a source change ------------------

SHIFTS = 64
SHIFT_TABLE = OUT / "shift.tsv"
# What each way writes N of: (above the marker, at the start of the body). Each compiles away; only
# the compiler's numbers move: symbols for `decls` and `locals`, optimiser entries for `entries`.
WAYS = {
    "decls": ("extern int shift_d{k};", ""),
    "locals": ("", "int shift_l{k} = shift_g;"),
    "entries": ("", "shift_p[{k}] += 0;"),
}


def shifted(src, text, addr, way, n):
    """The file with N of `way` around the function at `addr`; N = 0 is the same file for every way."""
    marker = spell.piece(text, addr)[0]
    brace = attempt.span(text, addr)[1] + 1
    above, inside = WAYS[way]
    if way == "entries" and src.suffix == ".c":  # C89: nothing but declarations may stand here
        inside = "int shift_e{k} = (shift_p[{k}] += 0);"
    head = "extern int shift_g; extern int *shift_p; " + " ".join(above.format(k=k) for k in range(n))
    return (text[:marker] + head + "\n" + text[marker:brace] + "\n" + " ".join(inside.format(k=k) for k in range(n))
            + text[brace:])


def shift_one(job):
    """One variant in one normal compile (a batch of copies would number each other)."""
    src, addr, name, text, way, n = job
    obj = spell.WORK / f"{os.getpid()}.obj"
    r = spell.score((src, addr, name, shifted(src, text, addr, way, n), obj))
    if "error" in r:
        return way, n, None
    if r["exact"] and spell.relocated(src, addr, name, r["obj"]):
        r.update(exact=False, hunks=0)
    return way, n, (r["exact"], r["hunks"], r["score"], r.get("slots", 0))


def ranges(numbers):
    out = []
    for n in sorted(numbers):
        if out and n == out[-1][1] + 1:
            out[-1][1] = n
        else:
            out.append([n, n])
    return ",".join(str(a) if a == b else f"{a}-{b}" for a, b in out)


def entry_shift(src, addr, name, text, n):
    """By how much N of `entries` moves the number of the first entry of the function's own lines."""
    obj = spell.WORK / "trace.obj"
    spell.score((src, addr, name, text, obj))
    symbol = spell.judge().symbol(src, addr, name, obj)
    first = []
    for count in (0, n):
        copy = spell.WORK / src.name
        copy.write_text(shifted(src, text, addr, "entries", count), encoding="latin-1")
        where = c2trace.operand_pairs(c2trace.trace("operands", src, addr, symbol, copy=copy)[0])[1]
        first.append(min((number for number, line in where.items() if line >= 3), default=0))
    return first[1] - first[0]


def shift(sel, first):
    """Which N of each way makes a stub exact, or differ in fewer places: rows in build/permute/shift.tsv.
    `first` are addresses to do before the rest (best score first)."""
    os.nice(19)
    cpus = sorted(os.sched_getaffinity(0))
    os.sched_setaffinity(0, cpus[-3:])  # --all takes the first five
    OUT.mkdir(parents=True, exist_ok=True)
    spell.WORK = OUT / f"work-shift-{os.getpid()}"
    spell.WORK.mkdir(exist_ok=True)
    done = {line.split("\t")[0] for line in SHIFT_TABLE.read_text().splitlines()} if SHIFT_TABLE.exists() else set()
    if sel:
        addrs = [locate(sel)[1]]
    else:
        scores = fuzzy.stub_scores(match.orig_sizes().get)
        stubs = [a for f in sorted(match.SRC.rglob("*.cpp")) + sorted(match.SRC.rglob("*.c"))
                 for a, _ in match.annotations(f, stubs=True)]
        addrs = sorted((a for a in stubs if f"{a:#010x}" not in done),
                       key=lambda a: (first.index(a) if a in first else len(first), -scores.get(a, 0), a))
    spell.checker()
    with multiprocessing.get_context("fork").Pool(3) as pool:
        for addr in addrs:
            try:
                src, addr, name = locate(addr)
                text = src.read_bytes().decode("latin-1")
                base = shift_one((src, addr, name, text, "locals", 0))[2]
                if not base:
                    rows = [f"{addr:#010x}\tPROBE\t-\t-\t-\t-\t-\tdoes not compile with the probe's externs"]
                else:
                    got = collections.defaultdict(dict)
                    for way, n, r in pool.imap_unordered(shift_one, [(src, addr, name, text, way, n) for way in WAYS
                                                                     for n in range(1, SHIFTS + 1)]):
                        if r:
                            got[way][n] = r
                    rows = []
                    # fewer differing places, then fewer stack slots, then score
                    spots = lambda r: (not r[0], r[1], r[3])  # exact, differing places, moved stack slots
                    rank = lambda r: (*spots(r), -r[2])
                    for way in WAYS:
                        best = min(got[way].values(), key=rank, default=None)
                        row = f"{addr:#010x}\tPROBE\t{way}\t{base[1]} ({base[2]})"
                        if not best or spots(best) >= spots(base):
                            rows.append(f"{row}\t-\t-\t-\t{len(got[way])}/{SHIFTS} compiled")
                            continue
                        at = [n for n, r in got[way].items() if spots(r) == spots(best)]
                        more = ""
                        if way == "entries":
                            try:
                                more = f"numbers +{entry_shift(src, addr, name, text, min(at))} at N={min(at)}"
                            except (OSError, ValueError, LookupError, c2trace.TraceError) as e:
                                more = f"shift not measured: {e}"[:120].replace("\n", " ")
                        rows.append(f"{row}\t{'EXACT' if best[0] else best[1]} ({best[2]})\t{ranges(at)}\t{len(at)}\t{more}")
            except (OSError, ValueError, LookupError, UnicodeError) as e:
                rows = [f"{addr:#010x}\tPROBE\t-\t-\t-\t-\t-\tskipped: {e}"[:200].replace("\n", " ")]
            print("\n".join(rows), flush=True)
            if not sel:
                with SHIFT_TABLE.open("a") as out:
                    out.write("".join(row + "\n" for row in rows))
    shutil.rmtree(spell.WORK, ignore_errors=True)


# --- parameter order (--params) ------------------------------------------------

def param_slots(tu, func, src):
    """For a `static` function, the spans of its parameters in every declaration and of its arguments in
    every call: lists of equal length, one span per parameter. None when the order is not free: not
    static, a member, overloaded arguments, or its address taken."""
    fn = func.function.canonical
    if fn.kind != ci.CursorKind.FUNCTION_DECL or fn.storage_class != ci.StorageClass.STATIC:
        return None
    count = len(func.params)
    lists, callees, refs = [], 0, 0
    for node in tu.cursor.walk_preorder():
        if not func.mine(node):
            continue
        if node.kind == ci.CursorKind.FUNCTION_DECL and node.canonical == fn:
            items = [c for c in node.get_children() if c.kind == ci.CursorKind.PARM_DECL]
        elif node.kind == ci.CursorKind.CALL_EXPR and node.referenced is not None and node.referenced.canonical == fn:
            items, callees = list(node.get_arguments()), callees + 1
        else:
            refs += node.kind == ci.CursorKind.DECL_REF_EXPR and node.referenced.canonical == fn
            continue
        if len(items) != count:
            return None
        lists.append([func.span(item) for item in items])
    return lists if refs == callees and count > 1 else None


def params(addr):
    """Try every move of one parameter of a static function to another place, in the definition, the
    declarations and the calls together. Kept only when the file's matched functions stay exact."""
    work = WORK / f"params_{addr:08x}"
    try:
        src, addr, name = locate(addr)
        text = src.read_bytes().decode("latin-1")
        data = src.read_bytes()
        judge = attempt.Judge()
        tu = mutate.Parser(src, rewrite.analysis_args(src)).parse(text)
        func = mutate.Function(tu, text, src, name.split("::")[-1], offset=attempt.span(text, addr)[1])
        lists = param_slots(tu, func, src)
        if not lists:
            return addr, None, f"{addr:#010x} 0 tried: the parameter order is not free (not static, or address taken)"
        count = len(func.params)
        matched = [(a, n) for a, n in match.annotations(src) if a != addr]

        def score(order):
            edits = [(*slots[at], data[slice(*slots[old])].decode("latin-1"))
                     for slots in lists for at, old in enumerate(order) if at != old]
            new = mutate.apply(text, [mutate.Site(edits, "params")]) if edits else text
            return whole_file(judge, src, addr, name, new, work, matched)

        first = score(tuple(range(count)))
        if first is None or first[0]["exact"]:
            return addr, None, f"{addr:#010x} 0 tried, " + ("already exact" if first else "does not compile")
        best, seen = first, {tuple(range(count))}
        for old in range(count):
            for new in range(count):
                order = [at for at in range(count) if at != old]
                order.insert(new, old)
                if tuple(order) in seen:
                    continue
                seen.add(tuple(order))
                got = score(order)
                if got and got[1] >= first[1] and key(got[0]) > key(best[0]):
                    best = got
                    moved = f"`{func.params[old].spelling}` as number {new + 1} of {count}"
        if best is first:
            return addr, None, f"{addr:#010x} {len(seen) - 1} tried, none better (best {first[0]['score']:.1f})"
        patch = OUT / f"{addr:08x}.patch"
        patch.write_text(unified(src, text, best[2]), encoding="latin-1")
        now = "EXACT" if best[0]["exact"] else f"{best[0]['score']:.1f}"
        return addr, (f"{addr:#010x} {first[0]['score']:.1f} -> {now} params {moved} "
                      f"{src.relative_to(match.ROOT).as_posix()} {name}"), None
    except Exception as e:  # one function must not stop the run
        return addr, f"{addr:#010x} skipped: {e}", None
    finally:
        shutil.rmtree(work, ignore_errors=True)


def whole_file(judge, src, addr, name, new, work, matched):
    """Compile `new`, another text of `src`: (result for the function, the `matched` functions of the
    file still exact, new), or None when it does not compile."""
    work.mkdir(parents=True, exist_ok=True)
    copy, obj = work / src.name, work / "out.obj"
    copy.write_bytes(new.encode("latin-1"))
    obj.unlink(missing_ok=True)
    if attempt.cl(src, copy, f"/FoZ:{obj}").returncode or not obj.is_file():
        return None
    funcs = match.functions_in_obj(obj)

    def result(a, n, sig):
        try:
            return judge.rank(a, *match.find(funcs, n, sig)[0])
        except LookupError:
            return {"exact": False, "score": 0.0}

    own = result(addr, name, None)
    return own, {a for a, n in matched if result(a, n, match.SIG.get((src, a)))["exact"]}, new


# --- flag test in an inline helper (--flag-inline) -----------------------------

def flag_inline(addr):
    """Write the flag tests of a function, each alone and all together, as calls of an inline helper
    above it: the call and its arguments add table entries. Kept only when the file's matched
    functions stay exact."""
    work = WORK / f"flag_{addr:08x}"
    try:
        src, addr, name = locate(addr)
        text = src.read_bytes().decode("latin-1")
        judge = attempt.Judge()
        tu = mutate.Parser(src, rewrite.analysis_args(src)).parse(text)
        start, opened, _ = attempt.span(text, addr)
        func = mutate.Function(tu, text, src, name.split("::")[-1], offset=opened)
        tests = []
        for node in func.nodes:
            if node.kind == ci.CursorKind.BINARY_OPERATOR and func.operator(node) == "&" \
                    and (found := mutate.flag(func, node)) and mutate.truth_only(func, node):
                tests.append((func.span(node), found))
        if not tests:
            return addr, None, f"{addr:#010x} 0 tried, no flag test"
        matched = [(a, n) for a, n in match.annotations(src) if a != addr]
        helper = f"Unk_HasFlag_{addr:08x}"
        first = whole_file(judge, src, addr, name, text, work, matched)
        if first is None or first[0]["exact"]:
            return addr, None, f"{addr:#010x} 0 tried, " + ("already exact" if first else "does not compile")
        best, what = first, ""
        groups = [[t] for t in tests] + ([tests] if len(tests) > 1 else [])
        for group in groups:
            for ret, body in (("u32", "flags & bit"), ("bool", "(flags & bit) != 0")):
                edits = [(*span, f"{helper}({value}, {bits:#x})") for span, (value, bits) in group]
                edits.append((start, start, f"static inline {ret} {helper}(u32 flags, u32 bit) {{ return {body}; }}\n\n"))
                got = whole_file(judge, src, addr, name, mutate.apply(text, [mutate.Site(edits, "flag_inline")]),
                                 work, matched)
                if got and got[1] >= first[1] and key(got[0]) > key(best[0]):
                    best, what = got, f"{len(group)} of {len(tests)} tests, {ret}"
        if best is first:
            return addr, None, f"{addr:#010x} {2 * len(groups)} tried, none better (best {first[0]['score']:.1f})"
        patch = OUT / f"{addr:08x}.patch"
        patch.write_text(unified(src, text, best[2]), encoding="latin-1")
        now = "EXACT" if best[0]["exact"] else f"{best[0]['score']:.1f}"
        return addr, (f"{addr:#010x} {first[0]['score']:.1f} -> {now} flag_inline {what} "
                      f"{src.relative_to(match.ROOT).as_posix()} {name}"), None
    except Exception as e:  # one function must not stop the run
        return addr, f"{addr:#010x} skipped: {e}", None
    finally:
        shutil.rmtree(work, ignore_errors=True)


# --- `inline` on the callees of the same file (--callee-inline) ------------------

INLINE = re.compile(rb"\b(?:__forceinline|__inline|inline|__declspec\s*\(\s*noinline\s*\))[ \t]*")


def file_callees(tu, func):
    """{callee: its declarations in this file} of the functions the parsed one calls."""
    functions = (ci.CursorKind.FUNCTION_DECL, ci.CursorKind.CXX_METHOD)
    called = {node.referenced.canonical for node in func.nodes
              if node.kind == ci.CursorKind.CALL_EXPR and node.referenced is not None
              and node.referenced.kind in functions} - {func.function.canonical}
    declared = collections.defaultdict(list)
    if called:
        for node in tu.cursor.walk_preorder():
            if node.kind in functions and node.canonical in called and func.mine(node):
                declared[node.canonical].append(node)
    return declared


def callee_inline(addr):
    """Mark each callee defined in the same file `inline`, or take `inline`, `__forceinline` and
    `noinline` away from it, each alone and all together. An inline callee is still emitted and called,
    but VC8 no longer relies on which registers it leaves alone. Kept only when the file's matched
    functions stay exact and every changed callee is still emitted."""
    work = WORK / f"inline_{addr:08x}"
    try:
        src, addr, name = locate(addr)
        text = src.read_bytes().decode("latin-1")
        data = src.read_bytes()
        judge = attempt.Judge()
        tu = mutate.Parser(src, rewrite.analysis_args(src)).parse(text)
        func = mutate.Function(tu, text, src, name.split("::")[-1], offset=attempt.span(text, addr)[1])
        add, remove = [], []  # (qualified name, edits)
        for callee, nodes in file_callees(tu, func).items():
            body = next((n for n in nodes if n.is_definition()), None)
            if body is None or any(n.lexical_parent.kind in (ci.CursorKind.CLASS_DECL, ci.CursorKind.STRUCT_DECL)
                                   and n.is_definition() for n in nodes):
                continue  # not defined here, or in the class: inline as it is
            parent = callee.semantic_parent
            qualified = f"{parent.spelling}::{callee.spelling}" \
                if parent.kind in (ci.CursorKind.CLASS_DECL, ci.CursorKind.STRUCT_DECL) else callee.spelling
            words = []
            for node in nodes:
                begin = func.span(node)[0]
                begin = data.rfind(b"\n", 0, begin) + 1  # a __declspec may stand before the extent
                opened = data.find(b"(", func.span(node)[0])
                opened = data.find(b"{" if node.is_definition() else b";", opened)
                words += [(begin + m.start(), begin + m.end(), "")
                          for m in INLINE.finditer(data[begin:opened])]
            if words:
                remove.append((qualified, words))
            else:
                at = func.span(body)[0]
                linkage = re.match(rb'extern\s*"C"\s*', data[at:at + 20])
                at += linkage.end() if linkage else 0
                add.append((qualified, [(at, at, "inline ")]))
        if not add and not remove:
            return addr, None, f"{addr:#010x} 0 tried, no callee defined in the file"
        matched = [(a, n) for a, n in match.annotations(src) if a != addr]
        first = whole_file(judge, src, addr, name, text, work, matched)
        if first is None or first[0]["exact"]:
            return addr, None, f"{addr:#010x} 0 tried, " + ("already exact" if first else "does not compile")
        best, what, tried = first, "", 0
        groups = [("+inline", [c]) for c in add] + [("-inline", [c]) for c in remove]
        groups += [(sign, group) for sign, group in (("+inline", add), ("-inline", remove)) if len(group) > 1]
        for sign, group in groups:
            edits = [edit for _, edits in group for edit in edits]
            got = whole_file(judge, src, addr, name, mutate.apply(text, [mutate.Site(edits, "callee_inline")]),
                             work, matched)
            tried += 1
            if not got or not got[1] >= first[1] or not key(got[0]) > key(best[0]):
                continue
            emitted = match.functions_in_obj(work / "out.obj")
            try:
                for callee, _ in group:
                    match.find(emitted, callee, None)
            except LookupError:
                continue
            best, what = got, f"{sign} " + ",".join(callee for callee, _ in group)
        if best is first:
            return addr, None, f"{addr:#010x} {tried} tried, none better (best {first[0]['score']:.1f})"
        patch = OUT / f"{addr:08x}.patch"
        patch.write_text(unified(src, text, best[2]), encoding="latin-1")
        now = "EXACT" if best[0]["exact"] else f"{best[0]['score']:.1f}"
        return addr, (f"{addr:#010x} {first[0]['score']:.1f} -> {now} callee_inline {what} "
                      f"{src.relative_to(match.ROOT).as_posix()} {name}"), None
    except Exception as e:  # one function must not stop the run
        return addr, f"{addr:#010x} skipped: {e}", None
    finally:
        shutil.rmtree(work, ignore_errors=True)


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("func", nargs="?", help="address or name of a // FUNCTION: or // STUB:")
    p.add_argument("--minutes", type=float, default=3.0, help="search time per function")
    p.add_argument("--batch", action="store_true", help="every stub scoring 95%%+ not yet in the journal")
    p.add_argument("--workers", type=int, help="compile processes (default nproc - 2)")
    p.add_argument("--seed", type=int, default=0)
    p.add_argument("--neutral", type=float, default=0.15, help="probability of accepting an equal score")
    p.add_argument("--from-file", help="start from the function definition in this file (not journalled)")
    p.add_argument("--each", help="comma separated mutation kinds: try every site (all stubs without FUNC)")
    p.add_argument("--all", action="store_true",
                   help="the same as --each habits over every stub: 5 cores, nice 19, patches and a table in build/permute/")
    p.add_argument("--shift", nargs="?", const="", metavar="ADDR,...",
                   help="diagnosis only: how many unused declarations, locals or optimiser entries make each stub exact "
                        "or differ less (build/permute/shift.tsv, marked PROBE); the addresses given go first")
    p.add_argument("--params", action="store_true",
                   help="try each parameter of a static function in another place, with its calls (all stubs without FUNC)")
    p.add_argument("--flag-inline", action="store_true",
                   help="try flag tests as calls of an inline helper (all stubs without FUNC)")
    p.add_argument("--callee-inline", action="store_true",
                   help="try `inline` on or off the callees defined in the same file (all stubs without FUNC)")
    args = p.parse_args()
    if not args.func and (args.batch or args.all or args.each or args.shift is not None or args.params
                          or args.flag_inline or args.callee_inline):
        diffclass.targets([])  # says so and exits when src/ has no STUB
    if args.params or args.flag_inline or args.callee_inline:
        OUT.mkdir(parents=True, exist_ok=True)
        addrs = [locate(args.func)[1]] if args.func else \
            [a for f in sorted(match.SRC.rglob("*.cpp")) for a, _ in match.annotations(f, stubs=True)]
        workers = args.workers or max(1, (os.cpu_count() or 3) - 2)
        with multiprocessing.get_context("fork").Pool(min(workers, len(addrs)), maxtasksperchild=10) as pool:
            better = 0
            mode = params if args.params else flag_inline if args.flag_inline else callee_inline
            for _, line, nothing in pool.imap_unordered(mode, addrs):
                better += bool(line and " -> " in line)
                if line or args.func:
                    print(line or nothing, flush=True)
        if not args.func:
            print(f"{len(addrs)} stubs tried, {better} better")
        return
    if args.all or args.each == "habits":
        sweep(args.func)
        return
    if args.shift is not None:
        shift(args.func, [int(a, 16) for a in args.shift.split(",") if a])
        return
    if args.each:
        kinds = frozenset(args.each.split(","))
        WORK.mkdir(parents=True, exist_ok=True)
        done = OUT / f"each-{'-'.join(sorted(kinds))}.done"
        if args.func:
            addrs = [locate(args.func)[1]]
        else:
            seen = set(done.read_text().split()) if done.exists() else set()
            addrs = [a for f in sorted(match.SRC.rglob("*.cpp")) for a, _ in match.annotations(f, stubs=True)
                     if f"{a:#010x}" not in seen]
            print(f"{len(addrs)} stubs to try ({len(seen)} in {done.relative_to(match.ROOT)})", flush=True)
        if not addrs:
            return
        workers = args.workers or max(1, (os.cpu_count() or 3) - 2)
        # A fresh worker every 10 stubs: libclang and the judge's caches grow without bound.
        with multiprocessing.get_context("fork").Pool(min(workers, len(addrs)), maxtasksperchild=10) as pool:
            better = 0
            for addr, line, nothing in pool.imap_unordered(each, [(a, kinds) for a in addrs]):
                better += bool(line and " -> " in line)
                if line or args.func:
                    print(line or nothing, flush=True)
                if not args.func:
                    with done.open("a") as out:
                        out.write(f"{addr:#010x}\n")
        if not args.func:
            print(f"{len(addrs)} stubs tried, {better} better")
        return
    if bool(args.func) == args.batch:
        p.error("name one function or use --batch")
    if args.batch:
        done = journalled()
        todo = [a for a in near_exact() if f"{a:#010x}" not in done]
        print(f"{len(todo)} functions to search ({len(done)} in {JOURNAL.relative_to(match.ROOT)})", flush=True)
        for a in todo:
            run(a, args, True)
        return
    r = run(args.func, args, not args.from_file)
    if r.get("patch"):
        print(r["patch"])
    if r.get("exact") and r.get("source"):
        print(r["source"])


if __name__ == "__main__":
    main()
