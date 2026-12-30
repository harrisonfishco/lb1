#!/usr/bin/env python3
"""Alfred: what the repo's GitHub App (lb1-alfred) says, and the chores it does.

    tools/alfred.py note PR      write or amend his one comment on a pull request
    tools/alfred.py tidy         after a push to main: bring his note on every open
                                 PR up to date (conflicts, a red one now behind),
                                 and the branch of one that would merge itself
    tools/alfred.py checked SHA  after `check` or `pr` finished on SHA: amend his note
                                 on the PR whose head it is (what failed, what to do),
                                 and merge that PR if it may merge itself
    tools/alfred.py credit SHA   after the site deployed SHA: tell the authors of
                                 the PRs in it that they are on lb1.dev
    tools/alfred.py audit        the nightly audit, where orig/ has the exe (the
                                 maintainer's machine, docs/pipeline.md): the real
                                 match, the commit status `exe`, and a PR for
                                 whatever make refresh changed
    tools/alfred.py token        print an installation token
    --dry                        say what he would write, write nothing

He writes one comment per pull request and keeps it current, instead
of a new one per event: note() composes it from the PR's state alone, so running
it twice changes nothing. Every word he says is in this file. Keep his voice:
an English butler, and exact about what to type, since most readers are agents.

He merges a PR himself only if nobody need review it (needs_review) and `check`
is green on a head that has all of main. Whatever he can't tell goes to the
maintainer.

Workflows run this from main's checkout, never a PR's, with the App's token in
GH_TOKEN (pr.yml, alfred.yml). Without GH_TOKEN it mints one from the App's key
in ~/.config/lb1-alfred/ (key.pem, client-id), so he never speaks as you.
"""
import base64, json, os, re, subprocess, sys, time, traceback
from functools import lru_cache
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
REPO = os.environ.get("GITHUB_REPOSITORY", "opensagadev/lb1")
MAINTAINER = "wasdhjklxyz"  # the person; REPO's owner is an organisation, which cannot review or be assigned
BOT = "lb1-alfred[bot]"
HOME = Path(os.environ.get("ALFRED_HOME", Path.home() / ".config/lb1-alfred"))
SITE = "https://lb1.dev"
MARK = "<!-- lb1-alfred -->"
CREDITED = "<!-- credited -->"
TITLE = re.compile(r"[a-z0-9][a-z0-9./_-]*(, [a-z0-9./_-]+)*: [^ ]")  # pr.yml's title check
BRANCH = "alfred/refresh"
DRY = False

WELCOME = ("Good day, @{who}, and welcome to the household. Thank you for the contribution; "
           "a first visit is always an occasion.")
AUTO = ("Your changes keep to {roots}, so nobody need review them: I shall merge this myself once `check` is green "
        "and the branch has all of `main`.")
REVIEW = "I may not merge this myself: {why}. It waits for the maintainer's review, and he merges it."
# why not
BEYOND = "it reaches beyond {roots} ({paths})"
NOTES = "`brain/` is what agents here are told, so changes to it are read first unless a maintainer made them"
MANY = "it changes more files than GitHub will list for me"
MODES = "{path} is not an ordinary file (mode 100644)"
CACHED = "one of its CI runs left a cache of its own, which a later run would trust (`gh cache list --ref {ref}`)"
OBJECTED = "@{who} has asked for changes"
SILENCED = "its title would keep CI from running on `main`"
ELSEWHERE = "it is not aimed at `main`"
UNRELATED = "its branch shares no history with `main`"
DRAFT = "This is marked a draft, so I shall leave it be. Mark it ready for review when it is."
APPROVAL = "GitHub holds the CI of newcomers back until the maintainer allows it to run, so `check` waits for him."
BEHIND = ("`check` is green, but `main` has moved on by {n} commit{s}, and only a branch that has them all may merge. "
          "I shall bring yours up to date.")
UPDATING = ("`check` was green, but `main` had moved on, so I have taken the liberty of bringing your branch up to "
            "date. `check` now runs again. Do `git pull` before you push to it.")
UPDATED = "I brought your branch up to date with `main` ({sha}). Do `git pull` before you push to it."
STUCK = ("`check` is green, but `main` has moved on, and GitHub would not let me bring your branch up to date "
         "(\"{why}\"). Pray do it yourself, and I shall merge it once `check` is green again: "
         "`git fetch origin && git rebase origin/main`, then `git push --force-with-lease`.")
HELD = "`check` is green, but GitHub would not let me merge this (\"{why}\"). I shall try again when anything changes."
BAD_TITLE = ("If I may, the title wants attention. It becomes the commit's subject on `main` and must read "
             "`area: what changed`, for instance `gameapi: match Door_RegisterGizmo`. "
             "`gh pr edit {n} --title \"area: what changed\"` will set it right; until then the `pr` check "
             "stays red and nothing merges.")
CONFLICT = ("I regret to report that this no longer merges cleanly with `main`. "
            "`git fetch origin && git rebase origin/main`, settle the conflicts, then "
            "`git push --force-with-lease`, and I shall carry on from there.")
# the jobs of check.yml, by name, and what each looks at; and those of their
# steps worth naming. Nothing else of the run's own wording is repeated: a PR's
# run uses the PR's copy of the workflow.
JOBS = {
    "changes": "what the PR touches",
    "format": "`make fmt-check`",
    "steam": "`make check VERSION=steam`",
    "gog": "`make check VERSION=gog`",
    "completeness": "every game function matched, and the site builds",
}
STEPS = ("format", "no cache of its own", "shared tools", "fetch the compiler", "matches", "progress", "site")
GREEN = "`check` passed on {sha}, every part of it:"
RED = "I am sorry to say `check` did not pass on {sha}:"
RED_LINES = "What it had to say:\n\n```\n{lines}\n```"
RED_MORE = "\n\nAnd {n} more of the kind, which `make check` will list for you."
RED_KIND = {
    "DIFF": ("A `DIFF` is a function of `config/symbols.csv` whose compiled bytes, or the things it refers to, "
             "disagree with the manifest. `make match FUNC=0x<address>` shows the difference at home; should it "
             "resist, put that function back as `main` has it rather than leave it claiming a match."),
    "LINT": ("Each `LINT` line names a file and says what it wants done to it; do as it asks and it is satisfied. "
             "One that points to `tools/unchecked.tsv` has found something nothing compares with the original: "
             "take it out or give it a row in `config/symbols.csv`, or say in the PR why it must stay, for only the maintainer can allow it."),
    "DUP": ("A `DUP` is something defined already, and each line names both places. If the two are one and "
            "the same, pray keep just one; if yours is another function, it wants another name."),
    "LAYOUT": ("A `LAYOUT` line is a matched function sitting in a file whose address range it falls outside. "
               "`make brief FUNC=0x<address>` names the file it belongs in; pray move it there."),
    "GAP": ("A `GAP` is a stretch of the game that no matched function has any longer: the function that did is "
            "changed or gone. Mend it, or put it back as `main` has it; if it has merely a new name or file, "
            "`make symbols` tells `config/symbols.csv`."),
    "VTABLE": ("A `VTABLE` line names a slot holding another function than the original's. Look to the order of the "
               "class's virtual functions, and to which of them it overrides."),
}
RED_ONE = ("A line marked `[{build}]` comes from the {name} build alone; "
           "`make check VERSION={build}` shows it at home.")
RED_FORMAT = ("The formatting is not as the house keeps it{files}. `make fmt` inside `nix develop` puts it "
              "right; commit what it changes.")
RED_LEFT = ("Every game function is matched on `main` and has to stay so. Pray put back the rows "
            "of those named in `config/symbols.csv`, with the code `main` has for them.")
RED_OTHER = ("Of {jobs} I cannot tell you more, I regret; the log linked above will. If nothing in it is of your "
             "making, it wants the maintainer.")
RED_BEHIND = ("Mind, too, that your branch is {n} commit{s} behind `main`, and `check` judges it as merged with "
              "`main`: rules that arrived since apply here, though not yet at home. "
              "`git fetch origin && git rebase origin/main`, then `make check`, shows you what I see; "
              "`git push --force-with-lease` once it is clean.")
ALSO_PR = ("{which} also in #{n}, by @{who}. Whichever merges first stands; the other then drops its copy, or "
           "`check` will call it a `DUP`. Pray settle between you which it shall be.")
MERGED = "It is done: merged into `main` as {sha}. The map at " + SITE + " follows within a few minutes."
ON_SITE_FIRST = ("Your work is on `main` as {sha} and on the map at " + SITE + ", where you will find yourself "
                 "credited by name among [the contributors](" + SITE + "/#credits). Thank you, and do call again.")
ON_SITE = ("Your work is on `main` as {sha} and on the map at " + SITE + ", credited to you "
           "[as ever](" + SITE + "/#credits).")
CLOSED = ("Closed without merging, I see. Nothing further is required of you; the door remains open should you "
          "wish to return to it.")
FOOT = "<sub>Alfred, at your service. I keep this one note current rather than write you several.</sub>"
TWICE = "I wrote twice here by mistake; [the first note]({url}) is the one I keep current."

EXE_OK = "All in order against the original: {verdict}"
EXE_BAD = "I regret that main is at odds with the original: {verdict}"
AUDIT_TITLE = "The nightly audit finds main at odds with the original"
AUDIT_BODY = ("I regret to report that `main` at {sha} does not stand up against the original executable. "
              "CI cannot see this: it compares against the manifest, and the manifest is evidently behind "
              "or mistaken.\n\n```\n{log}\n```\n\nI ran `tools/match.py` (for GOG's build too where `orig/` "
              "has its exe) and `make check`; the commit carries the status `exe`. I shall close "
              "this myself on the first night all is in order again.")
AUDIT_AGAIN = "Still amiss as of {sha}, I am afraid.\n\n```\n{log}\n```"
AUDIT_FIXED = "All is in order again as of {sha}: {verdict}. I have taken the liberty of closing this."
REFRESH_TITLE = "tools: refresh the generated files"
REFRESH_BODY = ("The nightly audit found `main` at {sha} in order against the original ({verdict}), and "
                "`make refresh` had the following to say for itself:\n\n```\n{stat}\n```\n\nThese are the "
                "tracked files only `make refresh` writes (docs/pipeline.md): sizes, stub scores, the "
                "manifest. Nothing here was written by hand. It touches `tools/`, so it waits for the "
                "maintainer; I replace this branch each night until it is merged.")
REFRESH_STALE = "`main` has caught up with this, so it is no longer wanted. I have closed it."


# what merges without review: src/ and the addresses of what is in it are judged by `check`, whoever wrote them.
# Nothing judges brain/, which agents take instructions from
ROOTS = ("src/", "config/symbols.csv")
TRUSTED_ROOTS = (*ROOTS, "brain/")
# the permissions that make someone trusted: the right to push here (GitHub says maintain as write)
TRUSTED = ("admin", "write")
# what makes GitHub start no workflow for a commit
SKIP = re.compile(r"\[(?:skip ci|ci skip|no ci|skip actions|actions skip)\]|skip-checks", re.I)
# the lines of a PR's commit messages that the squash keeps (tools/progress.py models_of)
TRAILER = re.compile(r"^(?:co-authored-by: [^<>\n]{1,100} <[^<>\s]{1,200}>|generated-by: [\w .,/()+-]{1,100})(?=\s*$)",
                     re.I | re.M)


class Refused(Exception):
    """What GitHub answered instead."""

    def __str__(self):
        said = re.findall(r"gh: (.*)$", self.args[0], re.M)  # after the answer's JSON, on the same line
        return re.sub(r"[`<>\"]", "'", said[-1] if said else self.args[0])[:300]


def api(path, method="GET", **body):
    """One GitHub REST call as Alfred. path is under the repo unless it starts with /."""
    cmd = ["gh", "api", "-X", method, path[1:] if path.startswith("/") else f"repos/{REPO}/{path}"]
    r = subprocess.run(cmd + (["--input", "-"] if body else []), input=json.dumps(body) if body else None,
                       capture_output=True, text=True)
    if r.returncode:
        print(f"{method} {path}: {(r.stdout + r.stderr).strip()}", file=sys.stderr)
        raise Refused((r.stdout + r.stderr).strip())
    return json.loads(r.stdout) if r.stdout.strip() else None


def write(path, method, **body):
    if DRY:
        print(f"--dry: {method} {path}\n{body.get('body', json.dumps(body))}\n")
        return {}
    return api(path, method, **body)


def token():
    """An installation token minted from the App's key, an hour's worth."""
    b64 = lambda b: base64.urlsafe_b64encode(b).rstrip(b"=")
    now = int(time.time())
    head = b64(b'{"alg":"RS256","typ":"JWT"}') + b"." + b64(json.dumps(
        {"iat": now - 60, "exp": now + 300, "iss": (HOME / "client-id").read_text().strip()}).encode())
    sig = subprocess.run(["openssl", "dgst", "-sha256", "-sign", str(HOME / "key.pem")], input=head,
                         capture_output=True, check=True).stdout
    jwt = "Authorization: Bearer " + (head + b"." + b64(sig)).decode()  # gh's own header says "token"
    gh = lambda *a: json.loads(subprocess.run(["gh", "api", "-H", jwt, *a], capture_output=True, text=True,
                                              check=True).stdout)
    return gh("-X", "POST", f"app/installations/{gh(f'repos/{REPO}/installation')['id']}/access_tokens")["token"]


def settled(n):
    """The PR, once GitHub has worked out whether it still merges."""
    for _ in range(6):
        pr = api(f"pulls/{n}")
        if pr["state"] != "open" or pr["mergeable"] is not None:
            break
        time.sleep(2)
    return pr


def against_base(pr):
    """GitHub's comparison of the PR's head commit with its base branch, or
    None if they have no commit in common."""
    try:
        return api(f"compare/{pr['base']['ref']}...{pr['head']['sha']}?per_page=1")
    except Refused as e:
        if "HTTP 404" in e.args[0]:
            return None
        raise


def check_run(pr):
    """The newest run of check.yml on the PR's head commit, or None. Another PR
    can have the same head commit: its run may have used a cache of its own."""
    head = pr["head"]
    runs = api(f"actions/workflows/check.yml/runs?event=pull_request&head_sha={head['sha']}&per_page=100")
    where = lambda h: (h or {}).get("full_name")  # None: the fork is gone
    return next((r for r in runs["workflow_runs"] if where(head["repo"]) and
                 (r["head_branch"], where(r["head_repository"])) == (head["ref"], where(head["repo"]))), None)


def log_of(job):
    """A job's log. curl, not gh: gh refuses to print a log's escape sequences,
    and curl drops the token when GitHub redirects to where the log is kept."""
    r = subprocess.run(["curl", "-sfL", "--config", "-", f"https://api.github.com/repos/{REPO}/actions/jobs/{job}/logs"],
                       input=f'header = "Authorization: Bearer {os.environ["GH_TOKEN"]}"\n', capture_output=True,
                       text=True)
    return re.sub(r"\x1b\[[0-9;]*m", "", r.stdout)


def judged(pr, run, against):
    """(what to say of `check` on the PR's head, whether it failed), or None
    while run has yet to finish: how each of its jobs ended, and of those that
    failed the lines of their logs that name a fault, what each kind wants done,
    and whether the branch is behind main. The logs are the PR author's text:
    only lines of a known shape are quoted, inside a code fence."""
    sha = pr["head"]["sha"]
    if not run or run["status"] != "completed":
        return None
    jobs = {j["name"]: j for j in api(f"actions/runs/{run['id']}/jobs?per_page=100")["jobs"]}
    if not jobs.keys() & JOBS.keys():  # it ran before check.yml had these jobs
        return None
    bad = run["conclusion"] != "success"
    rows, notes, unread, lines = ["| job | looks at | result |", "|---|---|---|"], [], [], {}
    for name, what in JOBS.items():
        job = jobs.get(name) or {"conclusion": "skipped"}
        ended = job["conclusion"]
        if ended == "skipped":
            rows.append(f"| {name} | {what} | " + ("not run |" if bad else "skipped: only docs changed |"))
            continue
        step = next((s["name"] for s in job["steps"] if s["conclusion"] == "failure" and s["name"] in STEPS), None)
        result = {"success": "passed", "failure": "**failed**" + (f" at `{step}`" if step else "")}.get(
            ended, "**did not finish**")
        rows.append(f"| {name} | {what} | [{result}]({job['html_url']}) |")
        if ended == "success":
            continue
        log = log_of(job["id"]) if step else ""
        if step == "format":
            files = sorted(set(re.findall(r"^\S+ (src/[\w./-]+):\d+:\d+: error: code should be clang-formatted", log, re.M)))
            notes.append(RED_FORMAT.format(files=" in " + ", ".join(f"`{f}`" for f in files[:10]) if files else ""))
        elif step == "matches" and (new := re.findall(r"^\S+ ((?:DIFF|LINT|DUP|LAYOUT|GAP|VTABLE) +.*)$", log, re.M)):
            for line in new:
                lines.setdefault(line, set()).add(name)
        elif step == "progress" and (left := re.search(
                r"^\S+ (progress: \d+ game functions are not matched: 0x[0-9a-f]+(?:, 0x[0-9a-f]+)*(?: \.\.\.)?)$", log, re.M)):
            notes.append(RED_LINES.format(lines=left[1]) + "\n\n" + RED_LEFT)
        else:
            unread.append(f"`{name}`")
    said = [(RED if bad else GREEN).format(sha=sha[:7]), "\n".join(rows)]
    if lines:
        # Steam's job and GOG's mostly say the same: once then, else whose it is
        marked = [("" if len(by) == 2 else f"[{min(by)}] ") + line for line, by in lines.items()]
        # neither the end of the fence nor one of his own markers (CREDITED)
        quoted = "\n".join(l[:300].replace("```", "'''").replace("<!--", "< !--") for l in marked[:30])
        said.append(RED_LINES.format(lines=quoted) + (RED_MORE.format(n=len(marked) - 30) if marked[30:] else ""))
        said += [RED_ONE.format(build=build, name=name) for build, name in (("steam", "Steam"), ("gog", "GOG"))
                 if {build} in lines.values()]
        said += [RED_KIND[k] for k in RED_KIND if any(l.startswith(k) for l in lines)]
    said += notes
    if unread:
        said.append(RED_OTHER.format(jobs=" and ".join(unread)))
    if bad and against and (n := against["behind_by"]):
        said.append(RED_BEHIND.format(n=n, s="" if n == 1 else "s"))
    return "\n\n".join(said), bad


# a function's row in config/symbols.csv that a patch adds or takes away: a variable's has no size
WROTE = re.compile(r"^([+-])0x([0-9a-fA-F]{8}),[^,\n]*,[1-9]", re.M)


def pages(path):
    """All of a REST listing."""
    out, page = [], 1
    while True:
        got = api(f"{path}?per_page=100&page={page}")
        out += got
        if len(got) < 100:
            return out
        page += 1


@lru_cache
def changed(n):
    """The files PR n changes, as GitHub lists them."""
    return pages(f"pulls/{n}/files")


@lru_cache
def written(n):
    """The addresses of the functions PR n writes. One it only moves or
    renames is not its work. GitHub leaves out the patch of a very large file,
    and what is in there goes unseen."""
    added, gone = set(), set()
    for f in changed(n):
        if f["filename"] == "config/symbols.csv":
            for sign, a in WROTE.findall(f.get("patch") or ""):
                (added if sign == "+" else gone).add(int(a, 16))
    return added - gone


@lru_cache
def open_prs():
    return api("pulls?state=open&per_page=100")


def some(addrs):
    """The subject of a sentence about these functions, with its verb."""
    listed = ", ".join(f"`{a:#010x}`" for a in sorted(addrs)[:5])
    more = f" and {len(addrs) - 5} more" if len(addrs) > 5 else ""
    return listed + more + (" is" if len(addrs) == 1 else " are")


def overlaps(pr):
    """What to say of other open PRs that have functions this PR writes."""
    n, mine = pr["number"], written(pr["number"])
    said = []
    for p in open_prs():
        if p["number"] == n:
            continue
        try:
            both = mine & written(p["number"])
        except Refused:  # GitHub can't list its files: no reason to say nothing of this one
            continue
        if both:
            said.append(ALSO_PR.format(which=some(both), n=p["number"], who=p["user"]["login"]))
    return said


def my_comments(n):
    """The comments on n that carry his mark, his own before anyone's who pasted it, oldest first."""
    marked = [c for c in api(f"issues/{n}/comments?per_page=100") if c["body"].startswith(MARK)]
    return sorted(marked, key=lambda c: c["user"]["login"] != BOT)


def post(n, notes, said):
    """Write his one comment on n, or amend it (the first of notes) where it differs. A later one of his own
    (two runs once wrote at the same time) is cut to a line pointing at the first."""
    body = "\n\n".join([MARK, *said, FOOT])
    if not notes:
        write(f"issues/{n}/comments", "POST", body=body)
        return
    first, *later = notes
    if first["body"] != body:
        write(f"issues/comments/{first['id']}", "PATCH", body=body)
    for c in later:
        pointer = f"{MARK}\n\n{TWICE.format(url=first['html_url'])}"
        if c["user"]["login"] == BOT and c["body"] != pointer:
            write(f"issues/comments/{c['id']}", "PATCH", body=pointer)


def ask_review(pr):
    """Put the maintainer on a PR that waits for him, once per head commit. Drafts wait."""
    n = pr["number"]
    if pr["draft"] or pr["user"]["login"] == MAINTAINER or \
            MAINTAINER in {r["login"] for r in pr["requested_reviewers"]}:
        return
    if any(r["user"] and r["user"]["login"] == MAINTAINER and r["commit_id"] == pr["head"]["sha"]
           for r in api(f"pulls/{n}/reviews?per_page=100")):
        return
    write(f"pulls/{n}/requested_reviewers", "POST", reviewers=[MAINTAINER])


def tree(sha):
    """{path: (mode, blob)} of a commit, or None where GitHub cuts it short."""
    got = api(f"git/trees/{sha}?recursive=1")
    return None if got["truncated"] else {e["path"]: (e["mode"], e["sha"]) for e in got["tree"] if e["type"] != "tree"}


def named(roots):
    return " and ".join(f"`{r}`" for r in roots)


@lru_cache
def trusted(login):
    """Not by author_association: on an organisation's repo that says MEMBER of
    anyone in it, whatever they may do here, and hides a private membership."""
    return api(f"collaborators/{login}/permission")["permission"] in TRUSTED


def roots_for(pr):
    return TRUSTED_ROOTS if trusted(pr["user"]["login"]) else ROOTS


def needs_review(pr, against):
    """Why PR pr may not merge without the maintainer, or None. against:
    against_base(pr). The head's tree is compared too, not only the list of
    files: that one is of whatever the head is by now, the tree is of the
    commit that would merge."""
    n, roots = pr["number"], roots_for(pr)
    if pr["base"]["ref"] != "main" or pr["base"]["repo"]["full_name"] != REPO:
        return ELSEWHERE
    if not against:
        return UNRELATED
    if SKIP.search(pr["title"]):
        return SILENCED
    files = pages(f"pulls/{n}/files")
    old, new = tree(against["merge_base_commit"]["sha"]), tree(pr["head"]["sha"])
    if len(files) != pr["changed_files"] or len(files) >= 3000 or old is None or new is None:
        return MANY
    changes = {p for p in old.keys() | new.keys() if old.get(p) != new.get(p)}
    # a rename has two paths
    paths = changes | {f["filename"] for f in files} | {f["previous_filename"] for f in files if "previous_filename" in f}
    shown = lambda p: "`" + re.sub(r"[^\w./+-]", "?", p)[:120] + "`"
    if out := sorted(p for p in paths if not p.startswith(roots)):
        if all(p.startswith(TRUSTED_ROOTS) for p in out):
            return NOTES
        return BEYOND.format(roots=named(roots), paths=", ".join(map(shown, out[:3])) + (" and more" if out[3:] else ""))
    if odd := sorted(p for p in changes if p in new and new[p][0] != "100644"):
        return MODES.format(path=shown(odd[0]))
    ref = f"refs/pull/{n}/merge"
    if api(f"actions/caches?ref={ref}")["total_count"]:
        return CACHED.format(ref=ref)
    last = {}
    for r in pages(f"pulls/{n}/reviews"):
        if r["user"] and r["state"] in ("APPROVED", "CHANGES_REQUESTED", "DISMISSED") and trusted(r["user"]["login"]):
            last[r["user"]["login"]] = r["state"]
    if objected := [who for who, state in last.items() if state == "CHANGES_REQUESTED"]:
        return OBJECTED.format(who=objected[0])
    return None


def brought_up_to_date(pr):
    """The head commit's short sha if it is Alfred's own merge of main, else None."""
    head = api(f"commits/{pr['head']['sha']}")
    mine = (head.get("author") or {}).get("login") == BOT and len(head["parents"]) == 2
    return head["sha"][:7] if mine else None


def co_authors(pr):
    """The squash commit's message: who else wrote the PR's commits, and the
    models they name. Nothing more of their messages: a [skip ci] in one would
    keep `check` from running on main."""
    lines = {}
    for c in pages(f"pulls/{pr['number']}/commits"):
        by, login = c["commit"]["author"], (c["author"] or {}).get("login")
        said = c["commit"]["message"]
        if login not in (pr["user"]["login"], BOT):
            said += f"\nCo-authored-by: {by['name']} <{by['email']}>"
        for line in TRAILER.findall(said):
            if not SKIP.search(line):
                lines.setdefault(line.lower(), line)
    return "\n".join(lines.values())


def carry_on(pr, run, against):
    """Merge PR pr, which needs no review, or bring its branch up to date, if
    it has come to that. What to say of it (None: it is merged), or "" if it
    has not."""
    n, sha = pr["number"], pr["head"]["sha"]
    if pr["draft"] or pr["mergeable"] is not True or not TITLE.match(pr["title"]) or not run or \
            (run["head_sha"], run["event"], run["status"], run["conclusion"]) != (
                sha, "pull_request", "completed", "success"):
        return ""
    if against["behind_by"]:
        try:
            write(f"pulls/{n}/update-branch", "PUT", expected_head_sha=sha)
        except Refused as e:  # a fork that lets no maintainer push, or main's workflows changed (alfred.yml)
            return STUCK.format(why=e)
        return UPDATING
    try:
        write(f"pulls/{n}/merge", "PUT", sha=sha, merge_method="squash", commit_title=f"{pr['title']} (#{n})",
              commit_message=co_authors(pr))
    except Refused as e:  # main or the branch moved meanwhile: that starts another round
        return HELD.format(why=e)
    return None


def note(n, credited=False, act=False):
    """Compose Alfred's comment on PR n from what the PR is now, and write it
    if it differs from what is there. He stays silent on a pull request that
    needs nothing said: a returning contributor's that merges itself.
    How `check` ended is in it, and a red one is read out on a draft as on any
    other. act: merge the PR, or update its branch, if it is ready for that."""
    pr = settled(n)
    labels = {l["name"] for l in pr["labels"]}
    notes = my_comments(n)
    credited = credited or bool(notes and CREDITED in notes[0]["body"])
    first = "first-time contributor" in labels and pr["user"]["type"] == "User"
    sha = (pr.get("merge_commit_sha") or "")[:7]
    said = [WELCOME.format(who=pr["user"]["login"])] if first else []
    speak = first or bool(notes)
    if pr["merged"]:
        if credited:
            said.append((ON_SITE_FIRST if first else ON_SITE).format(sha=sha) + "\n" + CREDITED)
        else:
            said.append(MERGED.format(sha=sha))
    elif pr["state"] != "open":
        said.append(CLOSED)
    else:
        if not TITLE.match(pr["title"]):
            said.append(BAD_TITLE.format(n=n))
            speak = True
        if pr["mergeable"] is False:
            said.append(CONFLICT)
            speak = True
        run, against = check_run(pr), against_base(pr)
        if pr["draft"]:
            said.append(DRAFT)
        elif why := needs_review(pr, against):
            said.append(REVIEW.format(why=why))
            speak = True
            ask_review(pr)
        else:
            done = carry_on(pr, run, against) if act else ""
            if done is None:
                if not DRY:
                    note(n)  # it is merged: say so
                return
            said.append(AUTO.format(roots=named(roots_for(pr))))
            if done:
                said.append(done)
                speak = True
            elif run and run["conclusion"] == "success" and (late := against["behind_by"]):
                said.append(BEHIND.format(n=late, s="" if late == 1 else "s"))
            elif sha := brought_up_to_date(pr):
                said.append(UPDATED.format(sha=sha))
                speak = True
        if run and run["conclusion"] == "action_required":
            said.append(APPROVAL)
        if shared := overlaps(pr):
            said += shared
            speak = True
        if verdict := judged(pr, run, against):
            said.append(verdict[0])
            speak = speak or verdict[1]
    if speak:
        post(n, notes, said)


def attend(prs):
    """note() each of prs, and act. One that fails keeps none of the others waiting."""
    failed = []
    for p in prs:
        try:
            note(p["number"], act=True)
        except Exception:
            traceback.print_exc()
            failed.append(f"#{p['number']}")
    if failed:
        sys.exit("could not see to " + ", ".join(failed))


def tidy():
    # main moved: what his note says of every open PR (conflicts, how far
    # behind a red one is) may have changed. note() is silent where it has not.
    attend(open_prs())


def checked(sha):
    attend([p for p in open_prs() if p["head"]["sha"] == sha])


def credit(sha):
    """The PRs merged in the last day whose commit the deployed site has. Not
    just sha's own: a deploy overtaken by the next push is cancelled."""
    on_main = {c["sha"] for c in api(f"commits?sha={sha}&per_page=100")}
    since = time.strftime("%Y-%m-%dT%H:%M:%SZ", time.gmtime(time.time() - 86400))
    for i in api("issues?state=closed&sort=updated&direction=desc&per_page=40"):
        if ((i.get("pull_request") or {}).get("merged_at") or "") < since:
            continue
        if i["comments"] or "first-time contributor" in {l["name"] for l in i["labels"]}:
            if api(f"pulls/{i['number']}")["merge_commit_sha"] in on_main:
                note(i["number"], credited=True)


def sh(*cmd, check=True):
    r = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True)
    if check and r.returncode:
        said = f"{' '.join(cmd)}: {(r.stdout + r.stderr).strip()}"
        sys.exit("alfred: " + said.replace(os.environ.get("GH_TOKEN") or "\0", "***"))
    return r


# each check of the audit, and the line it prints once it has judged src/
JUDGES = ((["tools/match.py"], r"\d+/\d+ bytes matched, \d+ function\(s\) differ"),
          (["make", "-s", "check"], r"\d+ functions match the manifest, \d+ differ"))
# EXE= so that the build's own exe is read, whatever $EXE says
GOG_JUDGE = (["make", "-s", "match", "VERSION=gog", "EXE="], r"GOG: \d+/\d+ bytes matched, \d+ function\(s\) differ")


def audit():
    """Judge HEAD against the exe and post the verdict on its commit. Only
    verdict lines leave the machine: never the exe's bytes or disassembly.
    A check that could not run (no compiler, say) is no verdict: it stops
    here and nothing is posted."""
    if not Path(os.environ.get("EXE", ROOT / "orig/LEGOBatman.exe")).exists():
        sys.exit("alfred: the audit needs the exe (orig/LEGOBatman.exe or $EXE)")
    sha = sh("git", "rev-parse", "HEAD").stdout.strip()
    if any(s["context"] == "exe" for s in api(f"commits/{sha}/statuses?per_page=100")):
        print(f"alfred: {sha[:7]} is already audited")
        return
    gog = (ROOT / "orig/LEGOBatmanGOG.exe").exists()
    log = [] if gog else ["GOG's build: not judged, there is no orig/LEGOBatmanGOG.exe"]
    verdict, failed = "", ""
    for cmd, judged in JUDGES + ((GOG_JUDGE,) if gog else ()):
        r = sh(*cmd, check=False)
        lines = (r.stdout + r.stderr).strip().splitlines() or ["(no output)"]
        last = next((l for l in lines if re.match(judged, l)), None)
        if last is None:
            sys.exit(f"alfred: {' '.join(cmd)} judged nothing (exit {r.returncode}), so I post nothing: {lines[-1]}")
        verdict = verdict or last
        if r.returncode:
            failed = failed or last
        log += [f"$ {' '.join(cmd)}  (exit {r.returncode})"]
        log += [l for l in lines if re.match(r"(DIFF|MISS|LINT|DUP|LAYOUT|STALE|WRONG|VTABLE|GAP)\b", l)][:40] + [last]
    ok, verdict = not failed, failed or verdict
    log = "\n".join(log)
    print(log)
    sha7 = sha[:7]
    opened = [i for i in api("issues?state=open&labels=audit&per_page=20") if i["user"]["login"] == BOT]
    if ok:
        for i in opened:
            write(f"issues/{i['number']}/comments", "POST", body=AUDIT_FIXED.format(sha=sha7, verdict=verdict))
            write(f"issues/{i['number']}", "PATCH", state="closed", state_reason="completed")
        refresh(sha, verdict)
    elif opened:
        write(f"issues/{opened[0]['number']}/comments", "POST", body=AUDIT_AGAIN.format(sha=sha7, log=log))
    else:
        write("issues", "POST", title=AUDIT_TITLE, body=AUDIT_BODY.format(sha=sha7, log=log),
              labels=["audit"], assignees=[MAINTAINER])
    # last: the rest should not wait on it
    try:
        write(f"statuses/{sha}", "POST", context="exe", state="success" if ok else "failure",
              description=(EXE_OK if ok else EXE_BAD).format(verdict=verdict)[:140])
    except Refused as e:
        sys.exit(f"alfred: the status `exe` was refused; the App needs Commit statuses read/write. {e}")
    sys.exit(0 if ok else 1)


def refresh(sha, verdict):
    """make refresh; what it changed in tracked files becomes Alfred's one
    open PR from BRANCH. He cannot merge it: it touches tools/."""
    sh("make", "-s", "refresh")
    sh("git", "add", "-N", "matching.json", "docs/badges", check=False)  # new the first time, if they are there
    stat = sh("git", "diff", "--stat", "HEAD").stdout.rstrip()
    prs = api(f"pulls?state=open&head={REPO.split('/')[0]}:{BRANCH}")
    if not stat:
        for p in prs:
            write(f"issues/{p['number']}/comments", "POST", body=REFRESH_STALE)
            write(f"pulls/{p['number']}", "PATCH", state="closed")
        return
    print(stat)
    if DRY:
        return
    uid = api("/users/" + BOT.replace("[", "%5B").replace("]", "%5D"))["id"]
    sh("git", "checkout", "-q", "-B", BRANCH)
    sh("git", "add", "-u")
    sh("git", "-c", f"user.name={BOT}", "-c", f"user.email={uid}+{BOT}@users.noreply.github.com",
       "-c", "commit.gpgsign=false", "commit", "-q", "-m",
       f"{REFRESH_TITLE}\n\nmake refresh at {sha[:7]}, where orig/ has the exe.")
    sh("git", "push", "-q", "--force", f"https://x-access-token:{os.environ['GH_TOKEN']}@github.com/{REPO}.git",
       f"HEAD:refs/heads/{BRANCH}")
    body = REFRESH_BODY.format(sha=sha[:7], verdict=verdict, stat=stat)
    if prs:
        write(f"pulls/{prs[0]['number']}", "PATCH", body=body)
    else:
        write("pulls", "POST", title=REFRESH_TITLE, head=BRANCH, base="main", body=body)


def main(argv):
    global DRY
    DRY = "--dry" in argv
    argv = [a for a in argv if a != "--dry"]
    if not argv or argv[0] not in ("note", "tidy", "credit", "checked", "audit", "token") or \
            len(argv) != 1 + (argv[0] in ("note", "credit", "checked")):
        sys.exit(__doc__)
    if not os.environ.get("GH_TOKEN"):
        os.environ["GH_TOKEN"] = token()
    if argv[0] == "token":
        print(os.environ["GH_TOKEN"])
    elif argv[0] == "note":
        note(int(argv[1]))
    elif argv[0] in ("credit", "checked"):
        {"credit": credit, "checked": checked}[argv[0]](argv[1])
    else:
        {"tidy": tidy, "audit": audit}[argv[0]]()


if __name__ == "__main__":
    main(sys.argv[1:])
