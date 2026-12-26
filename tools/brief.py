#!/usr/bin/env python3
"""What to know before matching a function, in one go (for agents and humans).

    tools/brief.py ADDR...       one function: name and how sure, size, state,
                                 likely file, saga-pc / saga bodies, calls / called by,
                                 globals, brain/ notes      (make brief FUNC=)
    tools/brief.py --next [N]    the N todo functions and stubs most ready to
                                 match, and why; what the rest wait on; with
                                 nothing left to match, what is next  (make next)
        --played                 only those a play session reached (play/logs/,
                                 from make hybrid and make playtest), unnamed
                                 ones too, with the level  (make next PLAYED=1)

Reads tracked files only (no exe): src/ annotations via tools/progress.py,
tools/symbols/pc-names.csv and sagapc-names.csv, the call graph in
tools/symbols/manifest.tsv (relocation targets), ref/saga-pc/matching.json,
ref/saga, brain/fn/<addr>.md; open claims (#6) via gh, when it's installed
and logged in.

"Ready" is a heuristic: every function it calls is already matched, so their
prototypes exist in src/. It says nothing about struct layouts nobody has
worked out yet; brain/ notes and `struct` issues do.
"""
import bisect, os, re, sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import progress  # noqa: E402
from claims import holders, holdings  # noqa: E402

ROOT = progress.ROOT
ILT = (0x401005, 0x402996)  # incremental-link jmp thunks: calls go through these
GLOBAL = re.compile(r"//\s*GLOBAL:\s*LEGOBATMAN\s+0x([0-9a-fA-F]+)\s*\n\s*([^\n;=\[]+)")
DATA_LO = 0x850000  # .rdata, .data, .idata: past the end of .text (docs/recon.md)
QUICK, DEEP = 64, 400  # bytes: effort tags (how much thinking a function needs)


def thunk_rule(man=None):
    """(functions that have a jmp thunk, the last of them). The linker made one per external
    function, up to that address, so a function below it without one was `static` (a header
    inline or a library function aside)."""
    out = {t for a, (_, relocs, _) in (man or manifest()[0]).items() if ILT[0] <= a < ILT[1] for t in relocs}
    return frozenset(out), max(out)


def done(funcs, lib, state):
    """What to say when no game function is left to match, else None."""
    if any(a not in lib and state.get(a) != progress.MATCHED for a in funcs):
        return None
    return (f"Everything is matched: all {len(funcs.keys() - lib)} game functions, 0 stubs, 0 todo "
            "(the game's code, not the whole exe).\n"
            "Next: naming and struct cleanup (issues #55, #35), a standalone exe of our own (#468), "
            "source layout (#12, #375).")


def manifest():
    """{addr: (len, {target}, {value})} from each address's longest entry, and
    {thunk: function}: one row may run on over several incremental-link thunks."""
    out, thunks = {}, {}
    for line in open(ROOT / "tools/symbols/manifest.tsv"):
        if line.startswith("#"):
            continue
        a, n, _, r, v = line.rstrip("\n").split("\t")
        a, n = int(a, 16), int(n)
        if ILT[0] <= a < ILT[1]:
            thunks.update((a + int(o, 16) - 1, int(t, 16)) for o, t in (x.split(":") for x in r.split(",") if x))
        if a not in out or n > out[a][0]:
            pairs = lambda s: {int(x.split(":")[1], 16) for x in s.split(",") if x}  # noqa: E731
            out[a] = (n, pairs(r), pairs(v))
    return out, thunks


class World:
    def __init__(self, claims=None):
        """claims: {addr: (issue, login)} if the caller already has them."""
        self.funcs, self.lib, self.names, self.state = progress.load()
        self.man, self.thunks = manifest()
        self.saga = progress.saga_bodies()
        self.sagapc = progress.saga_pc()
        self.where = {}  # addr -> file, for annotated functions
        self.globals = {}
        for f in sorted(list(ROOT.glob("src/**/*.c")) + list(ROOT.glob("src/**/*.cpp"))):
            text = f.read_text(errors="ignore")
            rel = f.relative_to(ROOT).as_posix()
            for _, a in progress.ANNOT.findall(text):
                self.where.setdefault(int(a, 16), rel)
            for a, decl in GLOBAL.findall(text):
                self.globals.setdefault(int(a, 16), decl.split()[-1].lstrip("*&"))
        self.matched = sorted(a for a, s in self.state.items() if s == progress.MATCHED and a in self.where)
        if claims is None:  # stays None when GitHub can't be asked (no gh, offline)
            claims = holders(holdings(self.funcs, self.state, progress.sources()))
        self.claims = claims
        self.callers, self.takers = {}, {}  # who calls it, who has its address as a value (callbacks)
        for a in self.man:
            for c in self.callees(a):
                self.callers.setdefault(c, set()).add(a)
            if not ILT[0] <= a < ILT[1]:
                for v in self.man[a][2]:
                    if v < DATA_LO and (t := self.resolve(v)) in self.funcs and t != a:
                        self.takers.setdefault(t, set()).add(a)

    def resolve(self, t):
        """Follow an incremental-link thunk to the function it jumps to."""
        return self.thunks.get(t, t)

    def callees(self, a):
        if a not in self.man or ILT[0] <= a < ILT[1]:
            return set()
        n, relocs, _ = self.man[a]
        out = {self.resolve(t) for t in relocs}
        return {t for t in out if t != a and (t in self.funcs or t in self.man) and not a < t < a + n}

    def name(self, a):
        n = self.names.get(a)
        if n:
            return n
        g = self.funcs.get(a, (0, ""))[1]
        return g if g and not g.startswith(("FUN_", "thunk_")) else f"FUN_{a:08x}"

    def status(self, a):
        state = self.state.get(a)
        if state == progress.MATCHED:
            return "matched"
        if state == progress.STUB:
            return "stub"
        if a in self.lib or not progress.in_game(a):  # a CRT callee is nobody's todo
            return "library"
        return "todo" if a in self.state else "not listed"  # a thunk, or inside another function

    def pc(self, a):
        """(unit, status, size) of this function in saga-pc, or None."""
        return self.sagapc.get(self.name(a).split("(")[0].lstrip("_"))

    def pc_rank(self, a):
        """0 exact in saga-pc at our size (likely a drop-in), 1 exact, 2 there
        but not exact, 3 not there."""
        p = self.pc(a)
        if not p:
            return 3
        if p[1] != "exact":
            return 2
        return 0 if p[2] == self.size(a) else 1

    def size(self, a):
        return self.funcs.get(a, (self.man.get(a, (0,))[0],))[0]

    def effort(self, a):
        s = self.size(a)
        return "quick" if s <= QUICK else "deep" if s > DEEP else "normal"

    def home(self, a):
        """Likely file: where the matched functions around it live (a .cpp is
        one contiguous run of the exe)."""
        i = bisect.bisect_left(self.matched, a)
        prev = self.matched[i - 1] if i else None
        nxt = self.matched[i] if i < len(self.matched) and self.matched[i] != a else (
            self.matched[i + 1] if i + 1 < len(self.matched) else None)
        fp, fn = self.where.get(prev), self.where.get(nxt)
        if fp and fp == fn:
            return f"{fp} (matched neighbours {prev:#x} and {nxt:#x} are both there)"
        parts = [f"{f} (after {x:#x})" if x == prev else f"{f} (before {x:#x})" for x, f in ((prev, fp), (nxt, fn)) if f]
        return " or ".join(parts) + "; between two files: check the address ranges" if parts else "unknown"

    def blockers(self, a):
        return sorted(c for c in self.callees(a) if c not in self.lib and self.status(c) in ("todo", "stub"))


def brief(w, a):
    if a not in w.funcs and a not in w.man:
        sys.exit(f"brief: {a:#x} isn't a known function start")
    score = progress.fuzzy_scores(stale=True).get(a)
    out = [f"{a:08x}  {w.name(a)}  {w.size(a)} B  [{w.effort(a)}]  {w.status(a)}"
           + (f", {int(score[0])}% alike" + ("" if score[1] else " before its file last changed") if score else "")]
    if a in w.names:
        how = progress.METHOD.get(a, "?")
        src = "saga-pc's byte match" if how.startswith("saga-pc") else "the Mac build"
        out.append(f"  name: from {src} ({how}{', weak: check the code agrees' if how in progress.WEAK else ''})")
    else:
        out.append("  name: none known (Mac pairing missing); name it by what it does")
    if w.claims and a in w.claims:
        n, who = w.claims[a]
        out.append(f"  claim: #{n} by @{who}: https://github.com/{progress.REPO}/issues/{n}")
    if a in w.where:
        out.append(f"  file: {w.where[a]}")
    else:
        out.append(f"  file: {w.home(a)}")
    thunk, last = thunk_rule(w.man)
    if ILT[1] <= a <= last and a not in thunk and a not in w.lib:
        out.append("  linkage: no jmp thunk, so `static` in the original (brain/vc8/calling-conventions.md)")
    p = w.pc(a)
    if p:
        how = "exact there" if p[1] == "exact" else f"{p[1]} there"
        same = ", same size: likely a drop-in" if p[1] == "exact" and p[2] == w.size(a) else ""
        out.append(f"  saga-pc: ref/saga-pc/{p[0]}: {how} (TCS PC, VC8, our flags; {p[2]} B vs {w.size(a)} B{same})")
    short = w.name(a).split("(")[0].lstrip("_")
    if short in w.saga:
        out.append(f"  saga: ref/saga/src/{w.saga[short]} has a body (a starting point; TCS Android, not VC8)")
    calls = sorted(w.callees(a))
    if calls:
        out.append("  calls:")
        out += [f"    {c:08x} {w.name(c)} [{w.status(c)}]" for c in calls]
    by = sorted(w.callers.get(a, ()))
    if by:
        out.append(f"  called by ({len(by)}):")
        out += [f"    {c:08x} {w.name(c)} [{w.status(c)}]" for c in by[:12]]
        if len(by) > 12:
            out.append(f"    ... {len(by) - 12} more")
    if takers := sorted(w.takers.get(a, ())):
        out.append(f"  address taken by ({len(takers)}):")
        out += [f"    {c:08x} {w.name(c)} [{w.status(c)}]" for c in takers[:12]]
    if not by and not takers:
        out.append("  called by: nothing the manifest records (a vtable or a data table may still point at it)")
    data = sorted(v for v in w.man.get(a, (0, set(), set()))[2] if v >= DATA_LO)
    if data:
        out.append("  globals: " + ", ".join(f"{v:#x}" + (f" {w.globals[v]}" if v in w.globals else "") for v in data[:16])
                   + (f", ... {len(data) - 16} more" if len(data) > 16 else ""))
    pseudo = ROOT / f"build/ghidra-c/{a:08x}.c"
    if pseudo.exists():
        out.append(f"  Ghidra pseudo-C: {pseudo.relative_to(ROOT)}")
    note = ROOT / f"brain/fn/{a:08x}.md"
    if note.exists():
        out.append(f"  notes ({note.relative_to(ROOT)}):")
        out += ["    " + line for line in note.read_text().splitlines()]
    return "\n".join(out)


def reached():
    """{addr: level it was first called in}, from the logs in play/logs/ (PLAY=)."""
    out = {}
    plays = [Path(os.environ["PLAY"])] if os.environ.get("PLAY") else [ROOT / "play", ROOT / "play/gog"]
    for log in sorted(log for play in plays for log in (play / "logs").glob("*.log")):
        level = "startup"
        for line in log.read_text(errors="replace").splitlines():
            if line.startswith("level "):
                level = line.split()[1]
            elif line.startswith("0x"):
                out.setdefault(int(line.split()[0], 16), level)
    return out


def ranked(w, played=None):
    """The todo and stub functions, most ready first: the named todo ones and
    every stub, or every one in `played`."""
    skip = ROOT / "tools/symbols/skip.txt"
    bad = set()
    if skip.exists():
        bad = {int(line.split()[0], 16) for line in skip.read_text().splitlines()
               if line.strip() and not line.startswith("#")}
    todo = [a for a in w.funcs if a not in bad and a not in w.lib and w.status(a) in ("todo", "stub")
            and (a in played if played is not None else a in w.names or w.status(a) == "stub")]
    fuzzy = progress.fuzzy_scores()

    def key(a):
        short = w.name(a).split("(")[0].lstrip("_")
        return (a in (w.claims or ()), len(w.blockers(a)), w.pc_rank(a), short not in w.saga, -fuzzy.get(a, 0),
                w.size(a))
    return sorted(todo, key=key), fuzzy


def why(w, a, fuzzy):
    """Why this one is ready, or what it waits on: a list of short reasons."""
    out = []
    b = w.blockers(a)
    out.append(f"waits on {len(b)} unmatched callee{'s' if len(b) > 1 else ''} ({', '.join(f'{c:#x}' for c in b[:3])})"
               if b else "calls nothing unmatched")
    r = w.pc_rank(a)
    if r < 3:
        out.append(("saga-pc exact, same size", "saga-pc exact", "in saga-pc, not exact")[r])
    elif w.name(a).split("(")[0].lstrip("_") in w.saga:
        out.append("saga has a body")
    if a in fuzzy:
        out.append(f"stub at {int(fuzzy[a])}%")
    if a in (w.claims or ()):
        out.append("claimed in #{} by @{}".format(*w.claims[a]))
    return out


def next_up(w, n, played=None):
    order, fuzzy = ranked(w, played)
    taken = "claims unknown without gh: check the claim issues" if w.claims is None else f"{len(w.claims)} claimed, listed last"
    what = "stubs and named todo functions" if played is None else "todo functions that play sessions reached"
    out = [f"{len(order)} {what} ({taken}); the {min(n, len(order))} most ready "
           "(make brief FUNC=0x... for one):"]
    for a in order[:n]:
        reasons = why(w, a, fuzzy) + ([f"reached in {played[a]}"] if played else [])
        out.append(f"  {a:08x} {w.size(a):5} B [{w.effort(a):6}] {w.name(a)[:60]}  ({'; '.join(reasons)})")
    return "\n".join(out)


def main(argv):
    if {"-h", "--help"} & set(argv):
        sys.exit(__doc__)
    w = World()
    if argv[:1] == ["--next"]:
        if msg := done(w.funcs, w.lib, w.state):
            print(msg)
            return
        played = None
        if "--played" in argv:
            argv.remove("--played")
            played = reached()
            if not played:
                sys.exit("brief: nothing in play/logs/: run make hybrid or make playtest first")
        print(next_up(w, int(argv[1]) if len(argv) > 1 else 15, played))
    elif argv:
        print("\n\n".join(brief(w, int(a, 16)) for a in argv))
    else:
        sys.exit(__doc__)


if __name__ == "__main__":
    main(sys.argv[1:])
