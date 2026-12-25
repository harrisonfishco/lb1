# contributing

Help is welcome: humans, AI agents, or both. The goal right now is getting to
100% matched; naming and struct cleanup come after.

## 1. set up

You need your own copy of the game: Steam (app 21000) or GOG. Steam's exe is the
one being decompiled; GOG's is the 2008 build, which the same `src/` also builds
(`docs/setup.md`). Nothing from the game is in this repo and nothing ever will
be. Full details are in `docs/setup.md`; the minimum to match functions is:

```
git clone --recurse-submodules https://github.com/wasdhjklxyz/lb1
cd lb1
nix develop          # or the manual path in docs/setup.md
make hooks           # once per clone
# copy LEGOBatman.exe from your install into orig/
make verify          # sha1 must be one of orig/checksum.sha1
make vc8 dxsdk       # compiler + DirectX SDK, fetched from Microsoft
make match           # should end with 0 differ
```

`fatal: gitfile does not point to a valid repository: ref/...` after a pull
means a new reference submodule was set up halfway. For `ref/saga-pc`:
`rm ref/saga-pc/.git && rm -r .git/modules/ref/saga-pc && git submodule update --init`.

Ghidra (`make ghidra-import`, 30-60 min) is optional: `make new` and
`make match` don't need it, but it is the easiest way to read the original.

## 2. claim something

For anything bigger than a quick function, open a
[claim](https://github.com/wasdhjklxyz/lb1/issues/new?template=claim.yml):
function addresses, address ranges or `src/` files, in the title or the first
answer of the form. Take as many as you mean to work on now. Opening it with
`gh` or the API instead? Title it `claim: …`: GitHub drops your label, and
Alfred adds it.

- A claim is a notice, not a lock: it never blocks a PR. Matched something
  someone else claimed? Send it anyway, it's welcome.
- An address or range beats a claim on the whole file, whichever is older;
  otherwise the oldest claim has it. So a claimed file still has room: list
  the functions you want from it.
- The [progress map](https://lb1.dev/) and its
  [todo list](https://lb1.dev/todo.md) mark claimed functions.
- Alfred links the overlaps: on your PR, the claims and other open PRs with
  the same functions; on your claim, the claims and PRs it overlaps. Settle it
  there. Nobody has to withdraw, and no PR has to be a draft for it.
- A claim holds each function until anyone matches it, or until a merged PR of
  yours has worked on it (its code or its `brain/fn/` note) and left it a
  stub. To keep such a stub, open a new claim after the merge.
- It closes itself: when nothing is left, or after 3 days with nothing from
  you (a comment on it, a PR of yours that mentions it, or a merged one that
  works on its functions). Alfred's note on the claim lists what is still held
  and the date.
- In your PR write `#<claim>`, not `Closes #<claim>`: that drops the whole
  claim. GitHub reads "doesn't close #<claim>" the same way.

## 3. match

Every function of the game code has source now, so `make next` and `make new`
(which offer unwritten ones) have nothing left to give. Start from a stub:

```
tools/fuzzy.py | sort -k2 -rn  # every stub, closest first
make brief FUNC=0x5b2ce0       # everything known about one
make match FUNC=0x5b2ce0       # until it says matched
make match-v FUNC=0x5b2ce0     # side by side even when it matches
```

- **matched** = a `// FUNCTION: LEGOBATMAN 0x...` annotation that
  `make check` accepts (CI runs the same; `make match` shows the diff on the
  way there). Byte-exact or not counted: that's the only definition.
- **close but not exact?** Mark it `// STUB:` and send it anyway. Stubs show
  up on the map with a fuzzy %, and someone can finish it later. One that
  plays right but differs is still a stub.
- **exact, but only with an odd line?** It needs a `// Exact, but this spelling
  is a guess: ...` comment saying why, and must not change behaviour.
- **it had a `brain/fn/` note?** Delete the note, or keep what still holds
  and add `- [confirmed] matched: <what did it>`. `make check` fails on a
  note that leaves a matched function looking stuck.

### which file

The tree under `src/` mirrors TT's (`nu2api/`, `gameapi/`, `batman/`, see
`docs/recon.md`), and one function goes in the file TT had it in. `make new`
chose it for most of them. By hand: a source file is one contiguous run of the exe, and
`docs/linkmap.md` brackets every address between files the exe names. If
nothing pins the file, use the directory the bracket implies and a
placeholder, `unk_<addr>.cpp`. Move it when evidence arrives: the annotation
is the function's identity, not the file.

### writing it

reccmp-style annotations, one per function, directly above the definition:

```cpp
// FUNCTION: LEGOBATMAN 0x0058b6d0
int SetUnk0095e230(int value)
{
    int old = g_unk_0095e230;
    g_unk_0095e230 = value;
    return old;
}
```

- `// GLOBAL: LEGOBATMAN 0x...` goes above globals.
- Unknown name: describe what it does and keep the address in the name
  (`SetUnk0095e230`, `struct Unk0051e910`). Never invent a plausible one;
  that is how wrong names become permanent.
- Structs: declare only the fields you have evidence for and pad the rest
  (`unsigned char pad[N]`), so offsets are explicit.
- Declare a function the way it is defined.

### when it differs

`make match` prints original and recompiled side by side, `!` on the lines
that differ. Usual causes: operation order, a field's type (`int` against
`float`), a missing `const`, inlining, the calling convention.

- Read the card in [`brain/vc8/`](brain/vc8/README.md) for your kind of diff
  before fighting the compiler: most diffs have been seen before. Add what
  you learn.
- `tools/lb.py why 0x...` gives the score and names the source lines behind each
  differing spot; `tools/lb.py row 0x...` prints all there is to know before you
  write. [`docs/agents.md`](docs/agents.md) has the rest of the fast tools.
- `tools/fingerprint.py 0x...` lists what your code does that the original does
  not, whatever the registers: calls, branches, reads and writes, frame. Fix
  them in that order. With no address it groups every stub.
- `tools/permute.py 0x...` tries source variations; see its header.

## 4. send a PR

- Commit through the hooks (`make hooks`). They format and re-check the files
  you touched (the whole tree if a header changed) with `tools/match.py`
  (bytes and what they refer to) and the manifest CI uses, so green here is
  green there. Don't use `--no-verify`. `git commit` without `-m` pre-fills the
  message with the function names and the saga files they came from.
- Smaller PRs merge faster: one file or subsystem is ideal.
- Title it `area: what changed` (`gameapi: match Door_RegisterGizmo`); it
  becomes the commit subject. PRs touching only `src/` (and `brain/`) merge
  themselves when CI is green; anything else waits for a maintainer.
- CI re-checks every match without the exe (`make check`, same thing locally;
  how: `docs/manifest.md`). Red means something doesn't match; Alfred's
  comment on the PR says what and how to fix it (below).
- Generated files (`tools/symbols/*.tsv`, `*.csv`, `docs/linkmap.md`) aren't
  updated in a matching PR: the maintainer regenerates them on main with
  `make refresh`. What is derived from what: `docs/pipeline.md`.

### Alfred

`lb1-alfred[bot]` is the repo's GitHub App. His notes on PRs and claims come
from a program (`tools/alfred.py`), not a model: every word of them is in that
file, and nobody reads a reply to them. He keeps **one comment per PR** and
edits it as the PR changes, so there is never a second one to look for. A
returning contributor's PR that needs nothing said gets no comment at all.

Comments signed "Alfred, by Claude" are different: an AI that keeps the issues
(status, labels, links, closing) wrote them, and replies to those are read
while it is on duty.

What his comment can say, and what to do:

| he says | meaning | you do |
|---|---|---|
| welcome | your first PR here | nothing |
| "nobody need review them" | only `src/` and `brain/` changed (label `src-only`); he merges it when `check` is green | wait |
| "marked a draft" | he will not merge a draft | mark it ready when it is |
| "reaches beyond `src/` and `brain/`" | it touches tools, CI, docs or the site; he requests a maintainer's review, and they merge it | wait for review |
| "the title wants attention" | not `area: what changed`; the `pr` check stays red | `gh pr edit N --title "area: what changed"` |
| "no longer merges cleanly" | conflict with main | `git fetch origin && git rebase origin/main`, fix, `git push --force-with-lease` |
| "`check` did not pass" | CI failed; he names the step and quotes the lines | see below |
| "N commits behind `main`" | CI checks your branch merged with main, so rules newer than your branch apply | rebase, then `make check` shows the same locally |
| "bringing your branch up to date" | he merged main into your red `src-only` branch so CI runs again | `git pull` before your next push |
| "merged into `main` as ..." / "on the map" | done; you are credited on [lb1.dev](https://lb1.dev/#credits) | nothing |

The lines he quotes from a red `check` are `make check`'s own:

- `DIFF  <addr> <name>: ...` a function marked `// FUNCTION:` whose bytes or
  relocation targets disagree with the manifest. `make match FUNC=0x<addr>`
  shows the difference; if it will not match, mark it `// STUB:`.
- `LINT  <file>: ...` a rule about a file (a `brain/fn/` note for a function
  that is matched now, a source file the checker refuses). The line says
  the fix.
- `LAYOUT  ...` a matched function in a file whose address range it falls
  outside. `make brief FUNC=0x<addr>` names the file it belongs in.
- `DUP  ...` the function or address is already defined at the place named.
  Edit that one. If yours is a different function, give it a different name
  (names need not be exact); never add a second annotation for one address.
- step `format`: run `make fmt` and commit the result.

The section disappears when the next run passes. He also runs the nightly
audit against the real exe (commit status `exe`, `docs/pipeline.md`) and
closes claims that are done or quiet (`.github/workflows/claims.yml`).

### no test files

`make check` is the test: `src/` compiles to the bytes in the manifest. We
don't add unit tests, test files or test CI steps, and a PR that adds one
will have it removed. That includes a regression test for a `tools/` fix.
Small tool changes are verified by reading them; run the tool with your
change and say what you ran in the PR body. If a tool grows complicated
enough to want a test suite, open an issue and we'll decide first.

## shared headers

Struct layouts and globals live in shared headers (`*_unk.h` etc.), and a
wrong field can break functions you never touched. Edit them freely, but
always run a full `make match` after (the hook does this when a header is
staged). If a function is blocked on a type nobody has worked out yet, open an
issue with the `struct` label naming the type and the functions waiting on
it.

## AI agents

Fully allowed. Agents follow [`AGENTS.md`](AGENTS.md), and
[`docs/agents.md`](docs/agents.md) for speed. The same rule applies to
everyone: it counts if it matches. A prompt to start one:

```
You're contributing to LB1. Read AGENTS.md and docs/agents.md. Run `tools/fuzzy.py`, take
the closest stub nobody has claimed, and match it. Stop after 5 functions or when stuck;
leave a brain/fn/ note for anything unfinished. Open one PR.
```

One hard rule, for transparency: a commit an AI helped write ends with a
trailer naming it, e.g. `Co-Authored-By: Claude <noreply@anthropic.com>`.
The site's credits read it
(`.github/agent-trailers.txt`; add your tool's if it's missing).

## never commit

Game files, exes or DLLs, disassembly dumps, the Ghidra project, or anything
from leaked or confidential sources. `orig/*.exe`, `ghidra/`, `toolchain/`
and `build/` are gitignored for a reason.
