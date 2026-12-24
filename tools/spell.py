#!/usr/bin/env python3
"""Score many spellings of a function in one go.

    tools/spell.py ADDR [--keep] [--at 0x62e,0x710] [--show N] <<'E'
    <<<<
    old text, as it is in the function now
    ====
    another spelling
    ====
    and another
    >>>>
    E

The old text occurs once in the function, or above it (the nearest one: a
declaration or helper is a spot too); `<<<< all` changes every place reading it.
For a new inline, put it above the function's first line in that spot's new
text (it lands above `// STUB:`) and open the spot and the use with `<<<< a`.

The old text stays in the running. All combinations are tried (at most LIMIT),
but spots opened with the same word change together: first new text with first,
a single one with all, unequal numbers freely. Spots must not overlap.
One compile measures everything, as renamed copies after the function. Member
and static functions, changes above the function, or an unchanged copy that
differs from the function itself get a compile each. Copies shift c2's symbol
numbers, so the best is confirmed with a normal compile.
Many spellings of a member or static function are first compiled in a reduced
unit (tools/reduced.py) and only the best distinct results in the whole file.
A row is the spellings that score and differ alike; `--show N` prints row N's
instructions (original | ours). "slots aside" forgives registers and stack
slots: a right merge of two locals can lower the plain score and still be right.
--keep writes the best to src/ if it beats what is there, loses no call of the
original's and "slots aside" does not fall (an exact one always). --at puts
first (and --keep goes by) those right at the original's instructions there.
"""
import argparse
import copy
import difflib
import functools
import itertools
import os
import re
import shutil
import signal
import sys
from concurrent.futures import ProcessPoolExecutor, ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = [str(Path(__file__).resolve().parent), str(Path(__file__).resolve().parent / "loop")]
import attempt  # noqa: E402
import diffclass  # noqa: E402
import match  # noqa: E402
import mutate  # noqa: E402
import reduced  # noqa: E402
import reloccheck  # noqa: E402
import rewrite  # noqa: E402
import targets  # noqa: E402
import whyline  # noqa: E402

LIMIT, TIES, SHOWN = 400, 40, 12
SCREEN, BATCH, FINAL = 48, 4, 24  # spellings worth a reduced unit, per cl run, compiled again in the whole file
COOKIE = 0x73ca3b  # __security_check_cookie
STACK = re.compile(r"\[e[sb]p[^\]]*\]")
ERROR = re.compile(r"\((\d+)\) : (?:fatal )?error C\d+")
DEFINED = re.compile(r"^(?:static|inline|__inline|__forceinline|template)\b[^;{}()=]*?(\w+)\s*\([^;{}]*\)\s*\{", re.M)
PROC = re.compile(r"^(\S+)\s+PROC\b.*?^\1\s+ENDP", re.M | re.S)
WORK = match.BUILD / "spell" / os.environ.setdefault("SPELL_PID", str(os.getpid()))  # one for the workers too


judge = functools.cache(attempt.Judge)
wanted = lambda: [int(o, 16) for o in os.environ.get("SPELL_AT", "").split(",") if o]


def compile_file(src, text, work):
    """({name: (bytes, relocs)} or None, {name: its lines in the listing}, what cl said) of src with `text` in it."""
    work.mkdir(parents=True, exist_ok=True)
    copy, obj, listing = work / src.name, work / "out.obj", work / "out.cod"
    copy.write_text(text, encoding="latin-1")
    obj.unlink(missing_ok=True)
    r = attempt.cl(src, copy, "/FAsc", f"/FaZ:{listing}", f"/FoZ:{obj}")
    if r.returncode or not obj.is_file():
        return None, {}, r.stdout + r.stderr
    parsed = match.coff.parse(obj)
    mangled = [s.name for s in parsed.symbols if s.type == 32 and s.section_idx > 0]
    demangled = match.demangle(mangled)
    procs = {m[1]: m[0] for m in PROC.finditer(listing.read_text(errors="replace"))}
    lines = {demangled.get(s, s): (s, procs.get(s, "")) for s in mangled}
    return match.functions_in_obj(parsed), lines, ""


def measure(addr, name, sig, funcs, listings, copy, line=lambda n: n):
    """The result for the function `name` of a compiled file; line() turns a line of that file into one of the spelling."""
    (code, relocs), key = match.find(funcs, name, sig)
    relocs = {o: re.sub(r"_v\d+$", "", t) for o, t in relocs.items()}
    out = dict(judge().rank(addr, code, relocs), code=code, relocs=relocs)
    symbol, listing = listings[key]
    out["entries"] = [(at, file, [line(n) for n in lines] if own else lines)
                      for at, file, lines in whyline.parse_listing(listing, symbol)
                      for own in [not file or file.replace("\\", "/").lower().endswith("/" + copy.lower())]]
    out["n_calls"] = calls(code, addr, relocs)
    if not out["exact"]:
        out["aside"], out["slots"], fine = towards(addr, code, relocs)
        out["at"] = [f"{o:#x}" for o in wanted() if o in fine]
    return out


def calls(code, addr, relocs):
    """Calls in our code. The compiler's own cookie check comes and goes with a stack buffer: not one of
    the function's."""
    n = sum(i[1] == "call" for i in diffclass.instructions(code, addr, relocs=relocs))
    return n - sum("security_check_cookie" in t for t in relocs.values())


def original_calls(addr):
    exe, original = reloccheck.Exe(), judge().original
    return sum(not (i.op_str.startswith("0x") and exe.thunk(int(i.op_str, 16)) == COOKIE)
               for i in match.MD.disasm(original.pe.get_data(addr - original.base, original.size(addr)), addr)
               if i.mnemonic == "call")


def towards(addr, code, relocs):
    """(similarity with the stack slots set aside, instructions that differ only in a stack slot,
    addresses of the original's instructions that ours has)."""
    o = judge().original
    theirs = o.target(addr, o.size(addr))[1]
    both = [[i[1:3] for i in side] for side in (theirs, diffclass.instructions(code, addr, relocs=relocs))]
    left, right = (diffclass.normalize(side, True, True) for side in both)
    blocks = difflib.SequenceMatcher(None, left, right, autojunk=False).get_matching_blocks()
    aside = round(200 * sum(b.size for b in blocks) / (len(left) + len(right)), 1)
    slots = sum(STACK.findall(both[0][i + k][1]) != STACK.findall(both[1][j + k][1]) for i, j, n in blocks for k in range(n))
    raw = [diffclass.normalize(side) for side in both]
    return aside, slots, {theirs[i + k][0] for i, j, n in blocks for k in range(n) if raw[0][i + k] == raw[1][j + k]}


def score(job):
    """One spelling in one normal compile; job = (src, addr, name, the file's text, where the object goes)."""
    src, addr, name, text, obj = job
    try:
        attempt.span(text, addr)
    except (ValueError, LookupError) as e:  # braces that do not pair up
        return {"error": f"no function body found: {e}"}
    # does the function's own name come between its marker and the first brace?
    headed = lambda t: name.split("::")[-1] in (re.search(rf"^// (?:FUNCTION|STUB): LEGOBATMAN 0x{addr:08x}\b[^{{]*", t, re.M) or [""])[0]
    if not headed(text) and headed(src.read_text(encoding="latin-1")):
        return {"error": "something stands between the // STUB: line and the function: the new text of that spot must end with the old one"}
    if (src, addr) not in match.SIG:
        match.annotations(src)
        match.annotations(src, stubs=True)
    work = WORK / str(os.getpid())
    funcs, listings, said = compile_file(src, text, work)
    if funcs is None:
        errors = [l.split(" : ", 1)[-1].strip() for l in said.splitlines() if " error " in l]
        return {"error": "compile: " + "; ".join(errors[:3])[:500]}
    try:
        out = measure(addr, name, match.SIG.get((src, addr)), funcs, listings, src.name)
    except LookupError as e:
        return {"error": f"not in the object: {e}"[:300]}
    out["obj"] = (work / "out.obj").replace(obj)
    return out


def screen(src, addr, name, spellings, numbers, full, rank):
    """Of many spellings that need a compile each (a member or static function), those worth a
    whole-file one: ({n: whole-file result}, {n: [spellings with identical output]}). The reduced
    compile (tools/reduced.py) is a filter only; what is printed or kept comes from full(numbers)."""
    results, same, around = {}, {}, {}  # a spot can be above the function: one unit per text around it
    for n in numbers:
        try:
            marker, _, end = piece(spellings[n], addr)
        except (AttributeError, ValueError, LookupError):  # its own compile says what is wrong
            results.update(full([n]))
            continue
        around.setdefault((spellings[n][:marker], spellings[n][end:]), []).append((n, spellings[n][marker:end]))
    parser = None
    for group, ((prefix, _), ((first, code), *rest)) in enumerate(around.items()):
        results.update(full([first]))
        if len(rest) < SCREEN or "error" in results[first]:
            results.update(full([n for n, _ in rest]))
            continue
        work = WORK / f"unit{group}"
        try:
            symbol = judge().symbol(src, addr, name, results[first]["obj"])
            parser = parser or mutate.Parser(src, rewrite.analysis_args(src))
            unit = reduced.Unit(src, spellings[first], len(prefix), len(prefix) + len(code),
                                parser.parse(spellings[first]), work,
                                frozenset().union(*(reduced.names(c) for _, c in rest)))
            unit.fit(code, symbol, attempt.read_function(results[first]["obj"], symbol))
        except (LookupError, ValueError, StopIteration, OSError) as e:
            print(f"no reduced unit, compiling the whole file for {len(rest)} spellings: {e}")
            results.update(full([n for n, _ in rest]))
            continue

        def batch(job):
            k, some = job
            own = copy.copy(unit)
            own.work = work / str(k)  # compile() writes its files there
            own.work.mkdir(parents=True, exist_ok=True)
            return own.compile([c for _, c in some], symbol)

        batches = [rest[k:k + BATCH] for k in range(0, len(rest), BATCH)]
        classes, again = {}, []
        with ThreadPoolExecutor(os.cpu_count()) as threads:  # the work is the cl process
            for some, out in zip(batches, threads.map(batch, enumerate(batches))):
                for (n, code), got in zip(some, out):
                    if got is None:  # does not compile, or its symbol changed
                        again.append(n)
                        continue
                    # the strings too: $SG names are numbered alike whatever they hold
                    key = got[0], tuple(sorted(got[1].items())), tuple(re.findall(r'"(?:\\.|[^"\\\n])*"', code))
                    classes.setdefault(key, []).append(n)
        results.update(full(again))

        def ranked(key):
            r = dict(judge().rank(addr, key[0], dict(key[1])), at=[], n_calls=calls(key[0], addr, dict(key[1])))
            if not r["exact"]:
                r["aside"], _, fine = towards(addr, key[0], dict(key[1]))
                r["at"] = [f"{o:#x}" for o in wanted() if o in fine]
            return rank(r), r.get("aside", 100.0)

        order = {k: ranked(k) for k in classes}
        best = sorted(order, key=order.get, reverse=True)[:FINAL]
        if best:
            best.append(max(order, key=lambda k: order[k][1]))  # the shape may be right while the score is low
        got = full([classes[k][0] for k in dict.fromkeys(best)])
        results.update(got)
        same.update({classes[k][0]: classes[k] for k in dict.fromkeys(best)})
    return results, same


def piece(text, addr):
    """(start of the marker line, start of the line after it, end of the function)"""
    marker = re.search(rf"^// (?:FUNCTION|STUB): LEGOBATMAN 0x{addr:08x}\b[^\n]*\n", text, re.M)
    return marker.start(), marker.end(), attempt.span(text, addr)[2]


output = lambda r: (match.mask(r["code"], r["relocs"]), tuple(sorted(r["relocs"].items())))  # the same compiled function?


def together(src, addr, name, text, spellings):
    """{number: result} for the spellings that one compile can measure; {0: ...} is the function as it is."""
    marker, _, end = piece(text, addr)
    copies = {}  # {n: (its source, lines of inline before the function, the line that starts on, the body's line)}
    for n, new in enumerate(spellings):
        try:
            at, body, stop = piece(new, addr)
        except (AttributeError, ValueError, LookupError):
            continue  # its own compile says what is wrong
        if new[:marker] != text[:marker] or new[stop:] != text[end:]:
            continue
        if re.search(r"\bstatic\b", new[body:new.find("{", body)]):
            continue  # nothing calls a static copy, so cl drops it
        inline = new[marker:at]  # variants() puts a new inline above the marker line
        own = "|".join(map(re.escape, {name, *DEFINED.findall(inline)}))
        copies[n] = (re.sub(rf"\b({own})\b", rf"\1_v{n}", inline + new[body:stop]), inline.count("\n"),
                     new.count("\n", 0, marker) + 1, new.count("\n", 0, body) + 1)
    if len(copies) < 2:
        return {}
    # copies after a function can change its own code, so the yardstick is a compile without them
    alone = ThreadPoolExecutor(1).submit(score, (src, addr, name, text, WORK / "as_is.obj"))
    broken = set()
    while True:
        out, where = text[:end], {}
        for n, (code, *_) in copies.items():
            if n not in broken:
                first = out.count("\n") + 2
                out += "\n" + code + "\n"
                where[n] = (first, out.count("\n"))
        funcs, listings, said = compile_file(src, out + text[end:], WORK / "all")
        if funcs is not None:
            break
        new = {n for line in ERROR.findall(said) for n, (first, last) in where.items() if first <= int(line) <= last}
        if not new:
            return {}
        broken |= new
    results = {}
    for n, (first, last) in where.items():
        _, inline, above, below = copies[n]
        line = lambda at: at if not first <= at <= last else above + at - first if at - first < inline else below + at - first - inline
        results[n] = measure(addr, f"{name}_v{n}", None, funcs, listings, src.name, line)
    as_is = alone.result()
    if "error" in as_is or 0 not in results or output(results[0]) != output(as_is):
        print("the unchanged copy does not compile like the function itself: one compile per spelling")
        return {}
    results[0] = as_is  # this one is not a copy
    return results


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
            # a helper in front of the function ends its own line; `static i32 Foo(` changes the first line
            if i and marker < at < head and new[i].endswith(new[0]) and new[i][:-len(new[0])].rstrip(" \t").endswith("\n"):
                out = out[:marker] + new[i][:-len(new[0])] + out[marker:]
            else:
                out = out[:at] + new[i] + out[at + size:]
        texts.setdefault(out, pick)
    keys, block = [w if w.startswith("all") else n for n, (*_, w) in enumerate(places)], {}
    for n, key in enumerate(keys):  # {a place: the number of its <<<< in the input}
        block[n] = block[keys.index(key)] if keys.index(key) < n else len(set(block.values())) + 1

    def said(pick):
        return " + ".join(dict.fromkeys(f"spot {block[n]}: #{typed[n].index(places[n][2][i])}" for n, i in enumerate(pick) if i)) or "as it is"

    return places, texts, said


@functools.cache
def checker():
    return targets.checker()[0]


def relocated(src, addr, name, obj):
    """What `make match` says is wrong behind the masked bytes of an exact function: [message]."""
    bad = checker().check(reloccheck.TU(src, obj), addr, name, False)
    return [f"+{off:#x} {why}" for off, why in sorted(bad)]


def check(src, addr, name, ties):
    """Puts in every result of `ties` which targets are wrong and which inline stayed a call, and takes
    "exact" from one whose relocations `make match` would refuse."""
    ck = checker()
    for _, text, r in ties:
        r["calls"] = [h for h in dict.fromkeys(re.findall(r"inline\s[^;{}()=]*?(\w+)\s*\(", text))
                      if any(re.search(rf"\b{h}\b", t or "") for t in r["relocs"].values())]
        r["wrong"] = []
        if "obj" in r:
            try:
                r["wrong"] = [f"+{off:#x} {why}" for off, why in sorted(targets.wrong(ck, reloccheck.TU(src, r["obj"]), addr, name, judge().original))]
            except LookupError as e:
                r["wrong"] = [f"not checked: {e}"]
        if r["exact"]:
            bad = relocated(src, addr, name, r["obj"]) if "obj" in r else ["not checked: only measured as a copy"]
            if bad:
                r.update(exact=False, masked=True, aside=100.0, slots=0, wrong=list(dict.fromkeys(bad + r["wrong"])))


def differing(addr, r):
    """(the original's instructions, ours, {the original's offset of a differing spot: our line or None})"""
    o = judge().original
    theirs, ours = whyline.without_tables(o.target(addr, o.size(addr, len(r["code"])))[1],
                                          diffclass.instructions(r["code"], addr, relocs=r["relocs"]), addr, r["relocs"])
    found = whyline.spots([i[1:3] for i in theirs], [i[1:3] for i in ours]) + whyline.jumps(theirs, ours, addr)
    out = {}
    for _, i, _, j, _ in sorted(found, key=lambda s: s[1]):
        _, lines = whyline.lines_at(r["entries"], ours[min(j, len(ours) - 1)][0])
        out.setdefault(theirs[min(i, len(theirs) - 1)][0], lines[-1] if lines else None)
    return theirs, ours, out


def in_src(before, after):
    """line of the spelling -> line of the file as it is (of a changed line: where the change starts)."""
    blocks = difflib.SequenceMatcher(None, before.split("\n"), after.split("\n"), autojunk=False).get_opcodes()
    return lambda n: next((i + (n - 1 - j if tag == "equal" else 0) + 1 for tag, i, _, j, end in blocks if j <= n - 1 < end), n)


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("addr", type=lambda s: int(s, 16))
    p.add_argument("--keep", action="store_true")
    p.add_argument("--at")
    p.add_argument("--show", type=int, action="append", metavar="N")
    if len(sys.argv) == 1:
        p.print_help()
        return
    args = p.parse_args()
    if args.at:
        os.environ["SPELL_AT"] = args.at
    goal = lambda r: len(r.get("at", ()))
    addr = args.addr
    src = next((f for f in sorted(match.SRC.rglob("*")) if f.suffix in (".c", ".cpp") and re.search(
        rf"^// (FUNCTION|STUB): LEGOBATMAN 0x{addr:08x}\b", f.read_text(encoding="latin-1"), re.M)), None)
    if src is None:
        raise SystemExit(f"{addr:#010x} has no body in src/")
    name = next(n for stubs in (True, False) for a, n in match.annotations(src, stubs=stubs) if a == addr)
    text = src.read_text(encoding="latin-1")
    places, texts, said = variants(sys.stdin.read(), text, addr)
    spellings, picks = list(texts), list(texts.values())
    start, opened, _ = attempt.span(text, addr)
    their_calls = original_calls(addr)
    try:
        results = {} if "::" in name or re.search(r"\bstatic\b", text[start:opened]) else together(src, addr, name, text, spellings)
        copied = {n for n in results if n}  # measured as a copy, not yet by a normal compile
        said_copy = {n: results[n]["score"] for n in copied}
        with ProcessPoolExecutor(4) as pool:
            def alone(numbers):
                jobs = [(src, addr, name, spellings[n], WORK / f"{n}.obj") for n in numbers]
                return zip(numbers, pool.map(score, jobs))

            compiled = len(results)
            if 0 not in results:
                results.update(alone([0]))
            now = results[0]
            lost = lambda r: abs(r["n_calls"] - their_calls) > abs(now.get("n_calls", their_calls) - their_calls)
            rank = lambda r: (r["exact"], not lost(r), goal(r), r["score"])
            got, same = screen(src, addr, name, spellings, [n for n in range(len(spellings)) if n not in results],
                               lambda ns: dict(alone(ns)), rank)
            results.update(got)
            for n, members in same.items():  # identical output: identical result
                results.update({m: dict(results[n]) for m in members[1:]})
            first = True
            while True:
                good = sorted((n for n, r in results.items() if "error" not in r),
                              key=lambda n: (rank(results[n]), -sum(map(bool, picks[n]))), reverse=True)
                if not good:
                    break
                best = results[good[0]]
                ties = [n for n in good if (results[n]["score"], results[n]["exact"]) == (best["score"], best["exact"])][:TIES]
                todo = {}  # {compiled function: a copy that gave it}
                for n in ties if first else good[:1]:
                    if n in copied:
                        todo.setdefault(output(results[n]), n)
                first = False
                if not todo:
                    break
                for n, real in alone(list(todo.values())[:8]):
                    same = [m for m in copied if m != n and output(results[m]) == output(results[n])]
                    for m in [n, *same]:
                        results[m] = real
                        copied.discard(m)
        if good:
            check(src, addr, name, [(picks[n], spellings[n], results[n]) for n in ties])
            good[:len(ties)] = sorted(ties, key=lambda n: (not results[n]["exact"], len(results[n]["wrong"])))
    finally:
        shutil.rmtree(WORK, ignore_errors=True)

    groups, diffs = {}, {}  # diffs: {n: differing()}
    for n in good:
        r = results[n]
        diffs[n] = differing(addr, r)[2]
        groups.setdefault((r["exact"], r["score"], r.get("aside"), r.get("slots"), " ".join(r.get("at", ())),
                           tuple(r.get("wrong", ())), tuple(r.get("calls", ())), r["n_calls"], tuple(diffs[n])), []).append(n)
    rows = list(groups.items())
    falls = lambda key: not key[0] and "aside" in now and key[1] < now["score"] and key[2] - now["aside"] >= 3

    def beats(r):
        return goal(r) > goal(now) if goal(r) != goal(now) else (r["exact"], r["score"], -len(r.get("wrong", ()))) > (
            now.get("exact", False), now.get("score", 0), -len(now.get("wrong", ())))

    best = results[good[0]] if good else None
    better = best and any(picks[good[0]]) and beats(best) and (best["exact"] or not lost(best) and best.get("aside", 0) >= now.get("aside", 0))
    if args.keep and better:  # before the first print: `| head` kills this process
        src.write_text(spellings[good[0]], encoding="latin-1")
    signal.signal(signal.SIGPIPE, signal.SIG_DFL)  # `| head` may close early
    for number in args.show or ():
        if not 0 < number <= len(rows):
            print(f"no row {number}: there are {len(rows)}")
            continue
        key, same = rows[number - 1]
        r, spelled = results[same[0]], spellings[same[0]].split("\n")
        print(f"== {number}: {said(picks[same[0]])}: {'EXACT' if r['exact'] else r['score']}")
        if not r["exact"]:
            whyline.report(*differing(addr, r)[:2], r["entries"], lambda file, line: spelled[line - 1].strip()
                           if 0 < line <= len(spelled) and (not file or file.lower().endswith(src.name.lower()))
                           else "(in a header)", context=1, addr=addr)
    for number, ((exact, pct, aside, off, hit, wrong, calls, n_calls, _), same) in enumerate(rows, 1):
        if args.show or number > SHOWN and not falls((exact, pct, aside)):
            continue
        print(f"{number:>2} {'EXACT' if exact else pct:>6}  {len(same)}x"
              + ("" if exact else f"  (slots aside {aside}, {off} stack operands off)")
              + (f"  right at {hit or 'none of them'}" if wanted() and not exact else "")
              + (f"  <== aside +{aside - now['aside']:.1f} while the score falls: the shape may be right" if falls((exact, pct, aside)) else "")
              + (f"  STILL A CALL, not inlined: {', '.join(calls)}" if calls else "")
              + (f"  {n_calls} CALLS, the original has {their_calls}: not kept" if not exact and n_calls != their_calls and lost(results[same[0]]) else ""))
        print("     " + " = ".join(said(picks[n]) for n in same))
        if spot := list(diffs[same[0]].items()):
            line = in_src(text, spellings[same[0]])
            print("     differs at " + " ".join(f"+{at:x}" + (f":L{line(n)}" if n else "") for at, n in spot[:8])
                  + (f" and {len(spot) - 8} more" if len(spot) > 8 else ""))
        for w in wrong[:4]:
            print(f"     WRONG TARGET {w}")

    if args.keep and better:
        print(f"kept {said(picks[good[0]])}" + ("; mark it // FUNCTION: and run lb.py end" if best["exact"] else ". The source now reads:"))
        if not best["exact"]:
            print("\n  --\n".join(dict.fromkeys(new[i] for (*_, new, _), i in zip(places, picks[good[0]]) if i)))
    broken = [(picks[n], r) for n, r in results.items() if "error" in r]
    print(f"now {now.get('score', '?')}; {len(good)} compiled ({compiled} by one compile), {len(broken)} did not")
    checked = [n for n in said_copy if n not in copied]
    if wrongly := [n for n in checked if results[n].get("score") != said_copy[n]]:
        print(f"copies misled: a normal compile gives {results[wrongly[0]].get('score', 'an error')} where the copy said {said_copy[wrongly[0]]}"
              f" ({said(picks[wrongly[0]])}); unconfirmed rows may be off too")
    elif checked:
        print("row 1 confirmed by a normal compile")
    fine = {(n, i) for m in good for n, i in enumerate(picks[m])}
    broken = [(pick, r) for pick, r in broken if not fine.issuperset(enumerate(pick))]  # a helper without its use is no news
    for pick, r in broken[:3]:
        print(f" error  {said(pick)}  {r['error'][:160]}")
    if any(re.search(r"C3861|C2065", r["error"]) for _, r in broken) and len(places) > 1 and not all(s[3] for s in places):
        print("a helper and its use belong together: open both spots with the same word, `<<<< a`")
    if args.keep and not better:
        # the first in order if it beats what is there, else the highest score: was it higher and held back?
        n = good[0] if good and any(picks[good[0]]) and beats(results[good[0]]) else max(good, key=lambda n: results[n]["score"], default=None)
        held, r = [], results.get(n)
        if r and any(picks[n]) and (beats(r) or r["score"] > now.get("score", 0)):
            if lost(r):
                held.append(f"it has {r['n_calls']} calls, the original {their_calls}")
            if not r["exact"] and r.get("aside", 0) < now.get("aside", 0):
                held.append(f"\"slots aside\" falls from {now['aside']} to {r['aside']}")
            if goal(r) < goal(now):
                held.append("it does worse by --at")
        print(f"src/ is unchanged: {said(picks[n])} ({r['score']}, now {now.get('score', '?')}) is not kept: {'; '.join(held)}"
              if held else "src/ is unchanged: nothing scored higher")


if __name__ == "__main__":
    main()
