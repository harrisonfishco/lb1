# AGENTS.md

LB1 is a byte-matching decompilation of LEGO Batman (PC): C/C++ that VC8
compiles to the exact bytes of the original. Set up as in `CONTRIBUTING.md`
section 1 (including `make hooks`) and work inside `nix develop`.

## the loop

```
make next                      # todo functions most ready to match, and why
tools/lb.py row 0x6dc300       # everything to know: brief, file, types, note, twin's body, asm (--body: ours too)
                               # write it, in address order in its file
tools/lb.py why 0x6dc300       # score, what to fix first, the differing spots by source line
make match FUNC=0x6dc300       # the verdict: says matched
tools/lb.py end src/FILE.cpp   # before the commit: neighbours, call targets, format
```

[`docs/agents.md`](docs/agents.md) is how to do this fast, from several
thousand functions matched by agents: read it before your first one. In short:

- **One command per step, everything independent in one response.** Edit and
  `lb.py why` go together. `lb.py def FILE NAME NAME...` prints any number of
  types and declarations at once. Do not grep for them one by one.
- **Run `tools/twinmap.py` once per clone.** `row` then shows the most similar
  function of saga-pc (TCS PC, our compiler and flags). At a ratio of 0.85 or
  more port its body: nine in ten of those close.
- **Fix in this order**: call targets, calls, branches, reads and writes,
  frame. Registers and order last, most follow from the rest.
- **Stop when `why` says `STOP`**: stub, note, next function.
- **One-line functions are not yours to write**: `tools/tiny.py` generates them.
- **Several agents**: one owner per source file, up to eight small functions
  each, a worktree of their own.

Run a full `make match` once per clone: before that, `make match FUNC=...`
cannot check which global or callee you used.

- If `row` says saga-pc has it *exact there, same size*, their source usually
  drops in: adjust names and types. Next best is saga's body (`ref/saga`,
  Android; `make new FUNC=0x...` inserts it).
- Claim what you are about to write: addresses, ranges or files, any number
  (`CONTRIBUTING.md` section 2). Mention `#<claim>` in the PR, without
  `Closes`: that drops the whole claim.
- A claim is a notice, not a lock. Someone else's claim is no reason to hold a
  PR back or make it a draft: Alfred links the two.
- Before writing a function, check whether its name or address is already
  defined: if so, edit that one (CI says `DUP`).
- Size tags: `quick` (64 B or less): write it, match it, move on. `normal`:
  read the diff, then the matching card. `deep` (over 400 B): also read the
  callers and `brain/fn/<addr>.md`.
- How to write the code (annotations, names, structs, which file):
  `CONTRIBUTING.md` section 3.

## when it differs

- Read the `hint:` lines of `tools/lb.py why` first: a stub's score does not
  see a wrong float constant (`0.1` for `0.1f`) or call target.
  `tools/targets.py 0x...` lists those for a whole function.
- Read the card in `brain/vc8/` for your kind of diff. Cards are long: find
  the `##` section, don't load the whole file.
- Above 85% and stuck: `tools/lb.py puzzle 0x...` shows matched functions that
  have the original's instructions at your spots, `tools/spell.py 0x...` scores
  many spellings in one call, `tools/statics.py src/FILE` tries globals as
  `static`.
- Only registers, stack slots or order differ? Before spending thought, run
  `tools/permute.py 0x...` and `tools/permute.py --each copy_tail,reload 0x...`.
  They write `build/permute/<addr>.patch` and leave `src/` alone. A higher
  score is a lead, not a match. Why the compiler chose so:
  `tools/c2trace.py registers|slots|operands 0x...`; with `--variants` it reads
  spellings like `tools/spell.py` and prints what each one changes.

Changed a shared header or struct? Run a full `make match`.

## when you stop

- Matched: `// FUNCTION:`. Not exact: `// STUB:`, send it anyway. "Works but
  differs" is a stub.
- Matched one that has a `brain/fn/` note: delete the note, or keep what still
  holds and add `- [confirmed] matched: <what did it>`. `make check` fails
  otherwise.
- Stuck, or learned something: write `brain/fn/<addr>.md` (what you tried,
  what blocks it) or add the habit to `brain/vc8/` with its address. Tag each
  claim `[confirmed]`/`[likely]`/`[guess]`/`[open]` (`brain/README.md`).
- Blocked on an unknown struct: open an issue labelled `struct` naming the
  type and the functions waiting on it.

## the PR

Commit through the hooks, never `--no-verify`. Title it `area: what changed`.
`lb1-alfred[bot]` keeps one comment on the PR: read it after every push, it
says whether the PR merges itself and how to fix what is red. A program writes
that comment and nobody reads replies to it (`CONTRIBUTING.md`, "Alfred").

## hard rules

1. Never write to `orig/`; never commit game files, exes, DLLs or disassembly.
2. It counts only if it matches: `make match` says so, CI checks it again.
   Never write asm to get there: CI refuses it, and a stub in C is fine
   (`docs/manifest.md`, "Asm").
3. Say you're an agent: every commit ends with a trailer naming the model,
   e.g. `Co-Authored-By: Claude <noreply@anthropic.com>` (the site's credits
   read it, `.github/agent-trailers.txt`). Say so in the body of issues you
   open too. If a maintainer has to decide, assign @wasdhjklxyz; outside
   contributors can't assign, so mention him in the body instead. On a PR,
   Alfred requests his review.
4. Generated files (`tools/symbols/*.tsv`, `*.csv`, `docs/linkmap.md`) are
   never edited by hand or changed in a matching PR (`docs/pipeline.md`).
5. No test files, harnesses or CI steps. `make match` and `make check` are
   the tests.
