# AGENTS.md

LB1 is a byte-matching decompilation of LEGO Batman (PC): C/C++ that VC8
compiles to the exact bytes of the original. Set up as in `CONTRIBUTING.md`
section 1 (including `make hooks`) and work inside `nix develop`.

## the loop

```
make next                  # todo functions most ready to match, and why
make brief FUNC=0x6dc300   # everything known: name, file, calls, notes
make new FUNC=0x6dc300     # put it in its file (saga's body if there is one)
make match FUNC=0x6dc300   # repeat until it says matched
```

Run a full `make match` once per clone: before that, `make match FUNC=...`
cannot check which global or callee you used.

- If `make brief` says saga-pc (TCS PC, our compiler and flags) has it *exact
  there, same size*, their source usually drops in: start from
  `ref/saga-pc`, adjust names and types. Next best is saga's body
  (`ref/saga`, Android).
- Claim what you are about to write: addresses, ranges or files, any number
  (`CONTRIBUTING.md` section 2). Put `Closes #<claim>` in the PR.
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

- `tools/whyline.py 0x...` shows the source lines behind each differing spot.
  Read its `hint:` lines first: a stub's score does not see a wrong float
  constant (`0.1` for `0.1f`) or call target.
- Read the card in `brain/vc8/` for your kind of diff. Cards are long: find
  the `##` section, don't load the whole file.
- Only registers, stack slots or order differ? Before spending thought, run
  `tools/permute.py 0x...` and `tools/permute.py --each copy_tail,reload 0x...`.
  They write `build/permute/<addr>.patch` and leave `src/` alone. A higher
  score is a lead, not a match.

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
- Blocked on an unknown struct: open an issue labelled `blocked` naming the
  type and the functions waiting on it.

## the PR

Commit through the hooks, never `--no-verify`. Title it `area: what changed`.
`lb1-alfred[bot]` keeps one comment on the PR: read it after every push, it
says whether the PR merges itself and how to fix what is red. He is a
program; nobody reads replies (`CONTRIBUTING.md`, "Alfred").

## hard rules

1. Never write to `orig/`; never commit game files, exes, DLLs or disassembly.
2. It counts only if it matches: `make match` says so, CI checks it again.
   Never write asm to get there: CI refuses it, and a stub in C is fine
   (`docs/manifest.md`, "Asm").
3. Say you're an agent: every commit ends with a trailer naming the model,
   e.g. `Co-Authored-By: Claude <noreply@anthropic.com>`. That gets your PR
   the `ai` label automatically (`.github/agent-trailers.txt`). Label issues
   you open `ai`, and `needs-human` if a maintainer has to decide; outside
   contributors can't apply labels, so say both in the body instead. On a PR,
   Alfred adds `needs-human`.
4. Generated files (`tools/symbols/*.tsv`, `*.csv`, `docs/linkmap.md`) are
   never edited by hand or changed in a matching PR (`docs/pipeline.md`).
5. No test files, harnesses or CI steps. `make match` and `make check` are
   the tests.
