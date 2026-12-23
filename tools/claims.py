"""What each open claim (#6: an issue labelled `claim`, or titled so) still
holds. The one answer to that question, for tools/alfred.py (the note on each
claim, closing it), tools/progress.py (map, todo list) and tools/brief.py
(make next). Nothing is recorded: it is computed from the claim's text, the
src/ tree and main's history, so there is nothing to fall out of step.

Only the issue title and the form's first answer ("What are you taking?")
count, so an address mentioned in a note claims nothing. A claim names, as
many as it likes:
  0x6dc300             the function containing it
  0x5ae000-0x5b2000    a range, end exclusive, on one line
  src/a/b.cpp          the functions of that file
It holds each of those until
  - the function is matched, by anyone, or
  - it is a stub, and a PR by the claimant merged after the claim was opened
    wrote or changed it, or its brain/fn/ note.
A claim is a notice, not a lock: it blocks no PR. Where two claims hold a
function, one that lists it by address or range beats one that names its file,
then the oldest has it.
"""
import bisect, json, re, subprocess
from collections import defaultdict
from functools import lru_cache
from pathlib import Path
from typing import NamedTuple

ROOT = Path(__file__).resolve().parent.parent
REPO = "wasdhjklxyz/lb1"  # claims live here, also for forks
ANNOT = re.compile(r"//\s*(FUNCTION|STUB|SYNTHETIC):\s*LEGOBATMAN\s+0x([0-9a-fA-F]+)")
# [ \t], not \s: the dash of the next list item is not a range.
SPAN = re.compile(r"\b0x([0-9a-fA-F]{5,8})(?:[ \t]*(?:-|\.\.|to)[ \t]*0x([0-9a-fA-F]{5,8}))?")
FILE = re.compile(r"\bsrc/[\w./-]+\.(?:cpp|c)\b")
NOTE = re.compile(r"brain/fn/([0-9a-fA-F]+)\.md")
LITERAL = r""""(?:\\.|[^"\\\n])*"|'(?:\\.|[^'\\\n])*'"""
UNCOMMENT = re.compile(rf"//[^\n]*|/\*.*?\*/|({LITERAL})", re.S)
BRACE = re.compile(rf"{LITERAL}|([{{}}])")


class Holding(NamedTuple):
    who: str
    listed: frozenset  # still held, listed by address or range
    filed: frozenset   # still held, only through its file
    named: int         # how many functions the claim covers
    matched: int       # of those, matched
    worked: int        # of the rest, released by the claimant's own merged PRs
    last: str          # when the claim was opened or its owner last merged work on it


def is_claim(issue):
    """The `claim` label, or a title that starts with the word: GitHub drops the form's label from an issue that
    someone without write access opens through `gh` or the API."""
    return (any(l["name"] == "claim" for l in issue["labels"])
            or re.match(r"claim\b", issue["title"], re.I) is not None)


def text_of(issue):
    """The part of an issue ({title, body}) that claims something."""
    parts = re.split(r"^### ", issue["body"] or "", flags=re.M)
    return issue["title"] + "\n" + (parts[1] if len(parts) > 1 else parts[0])


def _listing(path, *cmd, timeout):
    """A `gh ... --json` listing, from a dump of it or gh itself; None when there's no way to know."""
    try:
        return json.loads(Path(path).read_text() if path else subprocess.run(
            ["gh", *cmd, "-R", REPO, "-L", "1000"], capture_output=True, text=True, check=True,
            timeout=timeout).stdout)
    except (OSError, ValueError, subprocess.SubprocessError):
        return None


def open_claims(path=None):
    """[(issue, login, opened, text)], oldest first."""
    found = _listing(path, "issue", "list", "-s", "open", "--json", "number,author,title,body,labels,createdAt",
                     timeout=30)
    if found is None:
        return None
    return sorted((i["number"], i["author"]["login"], i["createdAt"], text_of(i)) for i in found if is_claim(i))


def merged_prs(path=None):
    """[(login, merged at, commit on main)]"""
    found = _listing(path, "pr", "list", "-s", "merged", "--json", "author,mergedAt,mergeCommit", timeout=120)
    if found is None:
        return None
    return [(p["author"]["login"], p["mergedAt"], p["mergeCommit"]["oid"]) for p in found if p["mergeCommit"]]


def bodies(text):
    """{addr: (kind, code)}: each annotated function from its annotation to its
    closing brace, comments and spacing dropped."""
    out, marks = {}, list(ANNOT.finditer(text))
    for m, after in zip(marks, marks[1:] + [None]):
        code = UNCOMMENT.sub(lambda s: s[1] or " ", text[m.end():after.start() if after else len(text)])
        depth = 0
        for t in BRACE.finditer(code):
            if t[1] == "{":
                depth += 1
            elif t[1] == "}":
                depth -= 1
                if not depth:
                    code = code[:t.end()]
                    break
        out[int(m[2], 16)] = (m[1], " ".join(code.split()))
    return out


@lru_cache(maxsize=None)
def changed(commit):
    """The functions whose code, annotation or note this commit of main changed. None of them when this clone
    does not have the commit (not fetched yet)."""
    def git(*a):
        r = subprocess.run(["git", "-C", str(ROOT), *a], capture_output=True, text=True, errors="ignore")
        return r.stdout if not r.returncode else ""  # a file that is new or gone has no other side
    old, new, notes = {}, {}, set()
    for path in git("diff", "--no-renames", "--name-only", commit + "^", commit, "--", "src", "brain/fn").splitlines():
        if m := NOTE.fullmatch(path):
            notes.add(int(m[1], 16))
        elif path.startswith("src/"):
            old.update(bodies(git("show", f"{commit}^:{path}")))
            new.update(bodies(git("show", f"{commit}:{path}")))
    return frozenset(notes | {a for a, body in new.items() if old.get(a) != body})


def holdings(funcs, state, sources, claims_path=None, merged_path=None):
    """{issue: Holding} of the open claims, oldest first; None when there's no way to ask GitHub.
    funcs, state: progress.load(). sources: progress.sources()."""
    claims = open_claims(claims_path)
    merged = merged_prs(merged_path) if claims else []
    if claims is None or merged is None:
        return None
    starts = sorted(funcs)
    have, owner = defaultdict(list), {}  # file <-> its annotated functions
    for path, text in sources:
        for _, a in ANNOT.findall(text):
            have[path].append(int(a, 16))
            owner[int(a, 16)] = path

    def listing(text):
        out = set()
        for lo, hi in SPAN.findall(text):
            lo, hi = int(lo, 16), int(hi, 16) if hi else int(lo, 16) + 1
            i = bisect.bisect_right(starts, lo) - 1
            if i >= 0 and lo < starts[i] + max(funcs[starts[i]][0], 1):
                lo = starts[i]  # an address inside a function claims all of it
            out.update(starts[bisect.bisect_left(starts, lo):bisect.bisect_left(starts, hi)])
        return out

    def filing(text):
        """A file covers its own annotated functions and the unannotated ones that follow one of them, not every
        address between its first and last: one stray function would otherwise claim the files in between."""
        out = set()
        for f in set(FILE.findall(text)):
            if not have[f]:
                continue
            last = f  # file of the nearest annotated function before this one
            for a in starts[bisect.bisect_left(starts, min(have[f])):bisect.bisect_right(starts, max(have[f]))]:
                last = owner.get(a, last)
                if last == f:
                    out.add(a)
        return out

    out = {}
    for n, who, opened, text in claims:
        listed, filed = listing(text), filing(text)
        covered = listed | filed
        matched = {a for a in covered if state[a] == "matched"}
        done, last = set(), opened
        for login, at, commit in merged:
            if login == who and at > opened and (did := changed(commit) & covered):
                done |= did
                last = max(last, at)
        worked = {a for a in done - matched if state[a] == "stub"}  # a note alone leaves an unwritten one held
        free = matched | worked
        out[n] = Holding(who, frozenset(listed - free), frozenset(filed - listed - free), len(covered),
                         len(matched), len(worked), last)
    return out


def holders(held):
    """{addr: (issue, login)}: who has each held function, of holdings(). None for None."""
    if held is None:
        return None
    out = {}
    for part in ("listed", "filed"):
        for n, h in held.items():
            for a in getattr(h, part):
                out.setdefault(a, (n, h.who))
    return out
