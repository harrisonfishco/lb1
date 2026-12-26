#!/usr/bin/env python3
"""Alfred: what the repo's GitHub App (lb1-alfred) says, and the chores it does.

    tools/alfred.py note PR      write or amend his one comment on a pull request
    tools/alfred.py tidy         after a push to main: tend the claims (below), bring
                                 his note on every open PR up to date (conflicts, a
                                 red one now behind), and bring a red src-only one
                                 that fell behind up to date
    tools/alfred.py checked SHA  after `check` finished on SHA: amend his note on
                                 the PR whose head it is (what failed, what to do)
    tools/alfred.py claim ISSUE  after a claim is opened or edited: close it once it
                                 holds nothing or its claimant has gone quiet, else
                                 say what it holds and who else is on that
    tools/alfred.py claims       that, for every open claim (claims.yml, hourly)
    tools/alfred.py credit SHA   after the site deployed SHA: tell the authors of
                                 the PRs in it that they are on lb1.dev
    tools/alfred.py audit        the nightly audit, where orig/ has the exe (the
                                 maintainer's machine, docs/pipeline.md): the real
                                 match, the commit status `exe`, and a PR for
                                 whatever make refresh changed
    tools/alfred.py token        print an installation token
    --dry                        say what he would write, write nothing

He writes one comment per pull request (or claim) and keeps it current, instead
of a new one per event: note() composes it from the PR's state alone, so running
it twice changes nothing. Every word he says is in this file. Keep his voice:
an English butler, and exact about what to type, since most readers are agents.

Workflows run this from main's checkout, never a PR's, with the App's token in
GH_TOKEN (pr.yml, alfred.yml, claims.yml). Without GH_TOKEN it mints one from
the App's key in ~/.config/lb1-alfred/ (key.pem, client-id), so he never speaks
as you. The checkout needs main's history: what a claim holds is read from it.
"""
import base64, json, os, re, subprocess, sys, time
from collections import defaultdict
from datetime import datetime, timedelta, timezone
from functools import lru_cache
from pathlib import Path

import progress
from claims import REPO as CLAIMS_REPO, holders, holdings, is_claim

ROOT = Path(__file__).resolve().parent.parent
REPO = os.environ.get("GITHUB_REPOSITORY", "wasdhjklxyz/lb1")
BOT = "lb1-alfred[bot]"
HOME = Path(os.environ.get("ALFRED_HOME", Path.home() / ".config/lb1-alfred"))
SITE = "https://lb1.dev"
MARK = "<!-- lb1-alfred -->"
CREDITED = "<!-- credited -->"
TITLE = re.compile(r"[a-z0-9][a-z0-9./_-]*(, [a-z0-9./_-]+)*: [^ ]")  # pr.yml's title check
BRANCH = "alfred/refresh"
QUIET = timedelta(days=3)  # a claim closes this long after its claimant last did anything about it
DRY = False

WELCOME = ("Good day, @{who}, and welcome to the household. Thank you for the contribution; "
           "a first visit is always an occasion.")
AUTO = ("Your changes keep to `src/` and `brain/`, so nobody need review them. I shall merge this myself the "
        "moment `check` is green. Should it turn red, its log names every function at fault (`DIFF`, `LINT`, "
        "`DUP`, `LAYOUT`), and `make check` shows the same at home.")
DRAFT = ("This is marked a draft, so I shall leave it be. Mark it ready for review and I shall merge it the "
         "moment `check` is green.")
HUMAN = ("This reaches beyond `src/` and `brain/` ({paths}), which is the maintainer's province: it waits for "
         "a review there, and I am not permitted to merge it.")
BAD_TITLE = ("If I may, the title wants attention. It becomes the commit's subject on `main` and must read "
             "`area: what changed`, for instance `gameapi: match Door_RegisterGizmo`. "
             "`gh pr edit {n} --title \"area: what changed\"` will set it right; until then the `pr` check "
             "stays red and nothing merges.")
CONFLICT = ("I regret to report that this no longer merges cleanly with `main`. "
            "`git fetch origin && git rebase origin/main`, settle the conflicts, then "
            "`git push --force-with-lease`, and I shall carry on from there.")
UPDATED = ("`main` moved on while `check` was red here, so I have taken the liberty of bringing your branch up "
           "to date ({sha}). Do `git pull` before you push to it again.")
RED = "I am sorry to say `check` did not pass on {sha}: it fell at the step `{step}` ([the log]({url}))."
RED_LINES = "What it had to say:\n\n```\n{lines}\n```"
RED_MORE = "\n\nAnd {n} more of the kind, which `make check` will list for you."
RED_KIND = {
    "DIFF": ("A `DIFF` is a function marked `// FUNCTION:` whose compiled bytes, or the things it refers to, "
             "disagree with the manifest. `make match FUNC=0x<address>` shows the difference at home; should it "
             "resist, put that function back as `main` has it rather than leave it claiming a match."),
    "LINT": "Each `LINT` line names a file and says what it wants done to it; do as it asks and it is satisfied.",
    "DUP": ("A `DUP` is something defined already, and each line names both places. If the two are one and "
            "the same, pray keep just one; if yours is another function, it wants another name."),
    "LAYOUT": ("A `LAYOUT` line is a matched function sitting in a file whose address range it falls outside. "
               "`make brief FUNC=0x<address>` names the file it belongs in; pray move it there."),
}
RED_FORMAT = ("The formatting is not as the house keeps it{files}. `make fmt` inside `nix develop` puts it "
              "right; commit what it changes.")
RED_OTHER = ("I cannot read that step for you, I regret; the log will say more. If nothing in it is of your "
             "making, it wants the maintainer.")
RED_BEHIND = ("Mind, too, that your branch is {n} commit{s} behind `main`, and `check` judges it as merged with "
              "`main`: rules that arrived since apply here, though not yet at home. "
              "`git fetch origin && git rebase origin/main`, then `make check`, shows you what I see; "
              "`git push --force-with-lease` once it is clean.")
CLAIMED = "{which} in #{n}, claimed by @{who}."
CLAIMED_END = ("A claim is a notice, not a lock: this work is welcome and nothing waits on it. I mention it so "
               "that nobody does the same work twice.")
ALSO_PR = ("{which} also in #{n}, by @{who}. Whichever merges first stands; the other then drops its copy, or "
           "`check` will call it a `DUP`. Pray settle between you which it shall be.")
CLAIM_HELD = "Still held by this claim: {k} of the {m} function(s) it names.\n\n```\n{addrs}\n```"
CLAIM_SO_FAR = "Of the others, {matched} matched and {worked} left as stubs by merged work of yours."
CLAIM_CLAIM = "{which} claimed in #{n} as well, by @{who}."
CLAIM_PR = "{which} already written in #{n}, by @{who}."
CLAIM_END = "Nothing is locked and nothing need be withdrawn; a word between you will settle who takes what."
CLAIM_LEAVES = ("A function leaves this list once anyone matches it, or once a merged PR of yours has worked on it "
                "and left a stub; to keep such a one, open a new claim after that merge. In your PRs write `#{n}`, "
                "not `Closes #{n}`, which would drop the whole claim.")
CLAIM_UNTIL = ("I shall close this after {until:%Y-%m-%d %H:%M} UTC unless I see you at it before then: a comment "
               "here, a PR of yours that mentions `#{n}`, or one merged that works on what it names.")
CLAIM_NOTHING = ("I find nothing here to hold for you: no address, range or `src/` file under *What are you "
                 "taking?* names a function I know. Pray edit the claim to name them. A claim holds functions only "
                 "until they are matched; for naming or layout work, say so on its issue.")
CLAIM_DONE = ("Nothing this claim names is left to hold ({matched} matched, {worked} left as stubs by merged work "
              "of yours), so I have closed it. A claim holds functions only until they are matched; for naming or "
              "layout work, say so on its issue. Much obliged.")
CLAIM_EXPIRED = ("I have seen nothing of you here for {days} days, so I have closed this, and what it held is free "
                 "for anyone. Reopen it, or open a new claim, should you return to it.")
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
              "or mistaken.\n\n```\n{log}\n```\n\nI ran `tools/match.py` and "
              "`make check` where `orig/` has the exe; the commit carries the status `exe`. I shall close "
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


class Refused(Exception):
    pass


def api(path, method="GET", **body):
    """One GitHub REST call as Alfred. path is under the repo unless it starts with /."""
    cmd = ["gh", "api", "-X", method, path[1:] if path.startswith("/") else f"repos/{REPO}/{path}"]
    r = subprocess.run(cmd + (["--input", "-"] if body else []), input=json.dumps(body) if body else None,
                       capture_output=True, text=True)
    if r.returncode:
        raise Refused(f"{method} {path}: {(r.stdout + r.stderr).strip()}")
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


def brought_up_to_date(pr):
    """The head commit's short sha if it is Alfred's own merge of main (tidy), else None."""
    head = api(f"commits/{pr['head']['sha']}")
    mine = (head.get("author") or {}).get("login") == BOT and len(head["parents"]) == 2
    return head["sha"][:7] if mine else None


def behind(pr):
    """How many commits of its base the PR's branch lacks."""
    head = pr["head"]
    if not head["repo"]:  # the fork is gone
        return 0
    return api(f"compare/{pr['base']['ref']}...{head['repo']['owner']['login']}:{head['ref']}")["behind_by"]


def log_of(job):
    """A job's log. curl, not gh: gh refuses to print a log's escape sequences,
    and curl drops the token when GitHub redirects to where the log is kept."""
    r = subprocess.run(["curl", "-sfL", "--config", "-", f"https://api.github.com/repos/{REPO}/actions/jobs/{job}/logs"],
                       input=f'header = "Authorization: Bearer {os.environ["GH_TOKEN"]}"\n', capture_output=True,
                       text=True)
    return re.sub(r"\x1b\[[0-9;]*m", "", r.stdout)


def red(pr):
    """What to say of a failed `check` on the PR's head, or None: the step it
    fell at, the lines of its log that name a fault, what each kind wants
    done, and whether the branch is behind main. The log is the PR author's
    text: only lines of a known shape are quoted, inside a code fence."""
    sha = pr["head"]["sha"]
    runs = api(f"commits/{sha}/check-runs?check_name=check")["check_runs"]
    if not runs or runs[0]["conclusion"] != "failure":
        return None
    job = runs[0]["id"]  # an Actions check run and its job share an id
    step = next((s["name"] for s in api(f"actions/jobs/{job}")["steps"] if s["conclusion"] == "failure"), "?")
    said = [RED.format(sha=sha[:7], step=step, url=runs[0]["html_url"])]
    log = log_of(job)
    if step == "format":
        files = sorted(set(re.findall(r"^\S+ (src/[\w./-]+):\d+:\d+: error: code should be clang-formatted", log, re.M)))
        said.append(RED_FORMAT.format(files=" in " + ", ".join(f"`{f}`" for f in files[:10]) if files else ""))
    elif step == "matches" and (lines := re.findall(r"^\S+ ((?:DIFF|LINT|DUP|LAYOUT)  .*)$", log, re.M)):
        quoted = "\n".join(l[:300].replace("```", "'''") for l in lines[:30])
        said.append(RED_LINES.format(lines=quoted) + (RED_MORE.format(n=len(lines) - 30) if lines[30:] else ""))
        said += [RED_KIND[k] for k in RED_KIND if any(l.startswith(k) for l in lines)]
    else:
        said.append(RED_OTHER)
    if n := behind(pr):
        said.append(RED_BEHIND.format(n=n, s="" if n == 1 else "s"))
    return "\n\n".join(said)


# an annotation line a patch adds or takes away
WROTE = re.compile(r"^([+-])[ \t]*//[ \t]*(FUNCTION|STUB):[ \t]*LEGOBATMAN[ \t]+0x([0-9a-fA-F]+)", re.M)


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
    """{addr: file} of the functions PR n writes, or turns from a stub into a
    match. One it only moves is not its work. GitHub leaves out the patch of a
    very large file, and what is in there goes unseen."""
    added, gone = {}, set()
    for f in changed(n):
        for sign, kind, a in WROTE.findall(f.get("patch") or ""):
            if sign == "+":
                added[kind, int(a, 16)] = f["filename"]
            else:
                gone.add((kind, int(a, 16)))
    return {k[1]: f for k, f in added.items() if k not in gone}


@lru_cache
def open_prs():
    return api("pulls?state=open&per_page=100")


@lru_cache
def held():
    """{issue: Holding} of the open claims (tools/claims.py). Without all of it he writes nothing: a claim closed
    on partial data stays closed. A fork has no claims to tend: they live in CLAIMS_REPO."""
    if REPO != CLAIMS_REPO:
        return {}
    funcs, _, _, state = progress.load()
    out = holdings(funcs, state, progress.sources())
    if out is None:
        sys.exit("alfred: could not list the open claims and merged PRs")
    return out


def some(addrs):
    """The subject of a sentence about these functions, with its verb."""
    listed = ", ".join(f"`{a:#010x}`" for a in sorted(addrs)[:5])
    more = f" and {len(addrs) - 5} more" if len(addrs) > 5 else ""
    return listed + more + (" is" if len(addrs) == 1 else " are")


def overlaps(pr):
    """What to say of claims and other open PRs that have functions this PR
    writes. It only links them: a claim blocks nothing."""
    n, author, mine = pr["number"], pr["user"]["login"], written(pr["number"])
    by, has = defaultdict(list), holders(held())
    for a in mine:
        if c := has.get(a):
            by[c].append(a)
    said = [CLAIMED.format(which=some(addrs), n=m, who=who) for (m, who), addrs in sorted(by.items()) if who != author]
    if said:
        said.append(CLAIMED_END)
    for p in open_prs():
        if p["number"] != n and (both := mine.keys() & written(p["number"]).keys()):
            said.append(ALSO_PR.format(which=some(both), n=p["number"], who=p["user"]["login"]))
    return said


def deadline(n, h):
    """When claim n closes: QUIET after its claimant last did anything about it: opened it, commented on or
    reopened it, mentioned it in a PR of theirs, or had a PR merged that worked on what it names (h.last)."""
    acts = [h.last]
    for e in pages(f"issues/{n}/timeline"):
        if e["event"] == "cross-referenced":
            source = e["source"]["issue"]
            theirs = "pull_request" in source and source["user"]["login"] == h.who
        else:
            theirs = e["event"] in ("commented", "reopened") and (e.get("actor") or {}).get("login") == h.who
        if theirs:
            acts.append(e["created_at"])
    return datetime.fromisoformat(max(acts)) + QUIET


def is_open(n):
    """Asked again right before he writes: composing takes a while, and a claim may close meanwhile."""
    return api(f"issues/{n}")["state"] == "open"


def close(n, said, reason):
    del held()[n]  # its functions are free: no other note counts it
    notes = my_comments(n)
    if is_open(n):
        post(n, notes, [said])
        write(f"issues/{n}", "PATCH", state="closed", state_reason=reason)


def claim(n):
    """Tend claim n: close it when it holds nothing any more or its claimant has been quiet for QUIET, else keep
    his one comment on it current: what it still holds, the claims and open PRs of others on those functions, how
    one leaves and when it closes. A file and an address in it are no overlap: the address wins (tools/claims.py).

    A claim that is only titled so gets the label first. That is a `labeled`
    event, which brings him back to say the rest."""
    issue = api(f"issues/{n}")
    if issue["state"] != "open" or not is_claim(issue):
        return
    if "claim" not in {l["name"] for l in issue["labels"]}:
        write(f"issues/{n}/labels", "POST", labels=["claim"])
        return
    if not (h := held().get(n)):
        return
    keep = sorted(h.listed | h.filed)
    if h.named and not keep:
        close(n, CLAIM_DONE.format(matched=h.matched, worked=h.worked), "completed")
        return
    until = deadline(n, h)
    if until < datetime.now(timezone.utc):
        close(n, CLAIM_EXPIRED.format(days=QUIET.days), "not_planned")
        return
    if not h.named:
        said = [CLAIM_NOTHING]
    else:
        rows = "\n".join(" ".join(f"{a:#010x}" for a in keep[i:i + 8]) for i in range(0, len(keep), 8))
        said = [CLAIM_HELD.format(k=len(keep), m=h.named, addrs=rows)]
        if h.matched or h.worked:
            said.append(CLAIM_SO_FAR.format(matched=h.matched, worked=h.worked))
        shared = [CLAIM_CLAIM.format(which=some(both), n=m, who=o.who) for m, o in held().items()
                  if m != n and o.who != h.who and (both := h.listed & o.listed | h.filed & o.filed)]
        for p in open_prs():
            if p["user"]["login"] != h.who and (both := written(p["number"]).keys() & set(keep)):
                shared.append(CLAIM_PR.format(which=some(both), n=p["number"], who=p["user"]["login"]))
        if shared:
            said += shared + [CLAIM_END]
        said.append(CLAIM_LEAVES.format(n=n))
    said.append(CLAIM_UNTIL.format(until=until, n=n))
    notes = my_comments(n)
    if is_open(n):
        post(n, notes, said)


def claims():
    for n in list(held()):
        claim(n)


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
    owner, n = REPO.split("/")[0], pr["number"]
    if pr["draft"] or pr["user"]["login"] == owner or owner in {r["login"] for r in pr["requested_reviewers"]}:
        return
    if any(r["user"]["login"] == owner and r["commit_id"] == pr["head"]["sha"]
           for r in api(f"pulls/{n}/reviews?per_page=100")):
        return
    write(f"pulls/{n}/requested_reviewers", "POST", reviewers=[owner])


def note(n, credited=False):
    """Compose Alfred's comment on PR n from what the PR is now, and write it
    if it differs from what is there. He stays silent on a pull request that
    needs nothing said: a returning contributor's src-only PR in good order.
    A red `check` is read out on a draft as on any other."""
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
        elif up := brought_up_to_date(pr):
            said.append(UPDATED.format(sha=up))
            speak = True
        # from the files, not the src-only label: pr.yml may not have set it yet (tidy gets here too)
        out = sorted({f["filename"] for f in changed(n) if not f["filename"].startswith(("src/", "brain/"))})
        if not out:
            said.append(DRAFT if pr["draft"] else AUTO)
        else:
            said.append(HUMAN.format(paths=", ".join(f"`{p}`" for p in out[:3]) + (" and more" if out[3:] else "")))
            speak = True
            ask_review(pr)
        if shared := overlaps(pr):
            said += shared
            speak = True
        if why := red(pr):
            said.append(why)
            speak = True
    if speak:
        post(n, notes, said)


def tidy():
    claims()
    for p in open_prs():
        # main moved: what his note says of every open PR (conflicts, how far
        # behind a red one is) may have changed. note() is silent where it has not.
        note(p["number"])
        pr = settled(p["number"])
        if pr["mergeable"] is False or pr["draft"] or "src-only" not in {l["name"] for l in pr["labels"]} \
                or brought_up_to_date(pr):
            continue
        runs = api(f"commits/{pr['head']['sha']}/check-runs?check_name=check")["check_runs"]
        # only a red one: a green or running one merges as it is, and a second
        # CI run for every PR on every merge would hold them all up
        if runs and runs[0]["conclusion"] == "failure" and behind(pr):
            try:
                write(f"pulls/{pr['number']}/update-branch", "PUT", expected_head_sha=pr["head"]["sha"])
            except Refused as e:  # a fork that does not let maintainers push
                print(e)


def checked(sha):
    for p in open_prs():
        if p["head"]["sha"] == sha:
            note(p["number"])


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
    log, ok, verdict = [], True, ""
    for cmd, judged in JUDGES:
        r = sh(*cmd, check=False)
        lines = (r.stdout + r.stderr).strip().splitlines() or ["(no output)"]
        last = next((l for l in lines if re.match(judged, l)), None)
        if last is None:
            sys.exit(f"alfred: {' '.join(cmd)} judged nothing (exit {r.returncode}), so I post nothing: {lines[-1]}")
        verdict = verdict or last
        ok = ok and r.returncode == 0
        log += [f"$ {' '.join(cmd)}  (exit {r.returncode})"]
        log += [l for l in lines if re.match(r"(DIFF|MISS|LINT|DUP|LAYOUT|STALE)\b", l)][:40] + [last]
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
              labels=["audit"], assignees=[REPO.split("/")[0]])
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
    if not argv or argv[0] not in ("note", "claim", "claims", "tidy", "credit", "checked", "audit", "token") or \
            len(argv) != 1 + (argv[0] in ("note", "claim", "credit", "checked")):
        sys.exit(__doc__)
    if not os.environ.get("GH_TOKEN"):
        os.environ["GH_TOKEN"] = token()
    if argv[0] == "token":
        print(os.environ["GH_TOKEN"])
    elif argv[0] in ("note", "claim"):
        {"note": note, "claim": claim}[argv[0]](int(argv[1]))
    elif argv[0] in ("credit", "checked"):
        {"credit": credit, "checked": checked}[argv[0]](argv[1])
    else:
        {"claims": claims, "tidy": tidy, "audit": audit}[argv[0]]()


if __name__ == "__main__":
    main(sys.argv[1:])
