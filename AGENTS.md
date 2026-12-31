# AGENTS.md

LB1 is a byte-matching decompilation of LEGO Batman (PC): C/C++ that VC8
compiles to the exact bytes of the original. Set up as in `CONTRIBUTING.md`
section 1 and work inside `nix develop`, which brings the compiler: run
`make hooks` once per clone. `make setup` is only for setups without nix.

## what is left

Every function of the game code is matched, and every change has to keep it
that way. The work is turning it into good source: one prototype per function
(#35), one definition per type (#55), one `.cpp` per original file (#12), and an
exe built from `src/` alone (#468). Comment on the issue before a large change.

```
make match                     # before you start: builds everything, 0 differ
                               # edit
make match FUNC=0x6dc2d0       # one function: says matched
tools/lb.py end src/FILE.cpp   # before the commit: neighbours, call targets, format
make match                     # changed a shared header or struct: the whole tree
```

Run that first `make match` once per clone: before it, `make match FUNC=...`
cannot check which global or callee you used.

[`docs/agents.md`](docs/agents.md) is how to do this fast, from several
thousand functions matched by agents: read it before your first change.

## when it differs

- `tools/lb.py why 0x6dc2d0` gives the score, what to fix first and the
  differing spots by source line; `tools/lb.py row 0x6dc2d0` everything known
  about the function; `tools/lb.py def FILE NAME NAME...` any number of types
  and declarations at once.
- Read the `hint:` lines of `why` first: the score does not see a wrong float
  constant (`0.1` for `0.1f`) or call target. `tools/decomp.py targets 0x...` lists
  those for a whole function.
- **Fix in this order**: call targets, calls, branches, reads and writes,
  frame. Registers and order last, most follow from the rest.
- Read the page in `tools/decomp-tools/notes/` for your kind of diff (its
  README is the index). Pages are long: find the `##` section, don't load the
  whole file.
- Only registers, stack slots or order differ? `tools/decomp.py permute 0x...`,
  `tools/decomp.py spell 0x...` (many spellings in one call), `tools/decomp.py statics
  src/FILE` and `tools/decomp.py c2trace registers|slots|operands 0x...`.

## when you stop

- Every function keeps its row in `config/symbols.csv` (`make symbols` after a
  rename or a move) and stays exact. A change that cannot keep one matching
  does not go in: drop it, and write down why.
- Learned something: a habit of the compiler goes into those shared notes with
  its address, by a PR to [decomp-tools](https://github.com/opensagadev/decomp-tools).
  What is true of one function goes into `brain/fn/<addr>.md`. Tag each claim
  `[confirmed]`/`[likely]`/`[guess]`/`[open]` (`brain/README.md`).
- Blocked on an unknown struct: open an issue labelled `struct` naming the
  type and the functions that use it.

## the PR

Commit through the hooks, never `--no-verify`. Title it `area: what changed`.
`lb1-alfred[bot]` keeps one comment on the PR: read it after every push, it
says how to fix what is red. He is a
program; nobody reads replies (`CONTRIBUTING.md`, "Alfred").
A PR that changes only `src/` merges itself once `check` is green and the
branch has all of `main` (he updates it if he can: `git pull` before you push
again). Anything else, `brain/` from outside contributors included, waits for
the maintainer; keep it in a PR of its own.

## hard rules

1. Never write to `orig/`; never commit game files, exes, DLLs or disassembly.
2. It counts only if it matches: `make match` says so, CI checks it again.
   Never write asm to get there: CI refuses it
   (`docs/manifest.md`, "Asm").
3. Say you're an agent: every commit ends with a trailer naming the model,
   e.g. `Co-Authored-By: Claude <noreply@anthropic.com>` (the site's credits
   read it, `.github/agent-trailers.txt`). Say so in the body of issues you
   open too. If a maintainer has to decide, assign @wasdhjklxyz; outside
   contributors can't assign, so mention him in the body instead. On a PR,
   Alfred requests his review where one is needed.
4. Generated files (`tools/symbols/*.tsv`, `*.csv`, `docs/linkmap.md`) are
   never edited by hand or changed in a matching PR (`docs/pipeline.md`).
5. No test files, harnesses or CI steps. `make match` and `make check` are
   the tests.
