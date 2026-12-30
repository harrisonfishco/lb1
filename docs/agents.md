# matching fast

How agents have matched the most functions here for the least effort. For the
rules (names, files, PRs) see `CONTRIBUTING.md`; this is only about speed.
Every function of the game code is matched now: use this when a change stops one
matching, or for cleanup across many files.

Time goes into turns, not typing: every look at one thing is a round trip that
sends your whole context again. In our logs a quarter of all turns looked up a
single name. So: one command per step, and everything independent in one
response. What a command prints is sent again every turn after, so cut long
output with `head` or a line range.

## once per clone

```
make match                 # builds every object; without it call targets go unchecked
tools/decomp.py twinmap           # pairs every open function with its saga-pc twin (needs a clone in ref/saga-pc: setup.md)
tools/decomp.py siblings          # pairs every stub with our own most similar matched function
```

The results are in `build/`, never committed. Run `tools/decomp.py siblings` again after a
pull, `twinmap` when you update `ref/saga-pc`.

In a git worktree the exe, the toolchain and the submodules are missing.
`tools/lb.py` finds the main checkout's by itself; for the other tools:

```
main=/path/to/the/main/checkout
export EXE=$main/orig/LEGOBatman.exe LB1_TOOLCHAIN=$main/toolchain SAGA_PC=$main/ref/saga-pc
nix develop
```

## the loop

`tools/lb.py` puts each step in one call. It works from any directory, and
starts `nix develop` itself if it has to.

| Step | Command |
|---|---|
| everything to know before writing: name, calls, globals and how `src/` declares them, the file and its types, the note, the twin's body, where the twin differs, disassembly; `--body` adds the body `src/` has now | `tools/lb.py row 0x...` (several addresses at once for small ones) |
| types, functions, globals and macros by name, whole | `tools/lb.py def src/FILE NAME NAME...` |
| score, structure, the differing spots grouped by source line, in under 40 lines (`--all`: every one) | `tools/lb.py why 0x...` |
| the original's instructions from one offset to another | `tools/lb.py asm 0x... [FROM [TO]]` |
| before you commit: manifest, call targets, format | `tools/lb.py end src/FILE...` |

1. `row`. If its last line names more pages, fetch them all in one response.
   Then one response with every other lookup you need.
2. Write the function, in address order in the file. The twin decides how:
   - ratio 0.85 or more: port its body. Statement order is nearly the same;
     struct offsets, constants and extra parameters differ, and `row` lists
     those spots. Such functions close about nine times in ten.
   - 0.7 to 0.85: use its structure only.
   - lower: check that it is the same function before you trust it.
   - `NOT exact in their game either`: some spelling in the twin is wrong too.
3. Edit and run `why` in the same response. One hypothesis per round. Keep the
   change if the distance falls, or if it stays and the score rises; put back a
   change that raises the distance, whatever the score did. From the second round
   `why` says first which spots are gone, new or changed, and marks them `!`.
   Spots that are one register rename or one stack slot shift share a line. It
   checks call targets and globals only when both sides have the same number of
   instructions.
4. `why` says `STOP` when the rounds no longer help: put the change back, write
   a note of at most three tagged lines, move on. Rows worked on past that point
   cost half of one run and almost none closed.

### what to fix first

Later differences follow from earlier ones, so go in this order:

1. calls: one too few is often an inline you wrote out, one too many an inline
   the original expanded
2. branches and returns
3. reads and writes of fields and globals
4. stack frame and saved registers
5. register choice and instruction order

Wrong targets come before all of it: `tools/decomp.py targets 0x...` finds the
`0.1` that should be `0.1f`, the swapped callee, the swapped global. The score
does not see them.

## almost there

For a stub above about 85%, where only registers, slots or order are left:

- `tools/lb.py puzzle 0x...`: our body, its spots, wrong targets, and matched
  functions that have the original's instructions at each spot, with the
  source that made them (`tools/decomp.py like`). Copy that spelling. From an exact
  sibling, copy all its forms at once: forms noted as "no gain" alone closed
  0x70cbb0 from 57.8 together.
- `tools/decomp.py spell 0x... <<'E'`: scores many spellings in one call, and every
  combination of them, mostly in one compile. Put ten ideas in one call, not
  one idea in ten. `--show N` prints row N's differing instructions. Five
  calls without a gain: stop.
- `tools/decomp.py statics src/FILE`: tries the file's `extern` globals as defined
  here or `static`. VC8 orders loads and stores by that. `EXACT` with nothing
  lost is a match.
- `tools/mac.py 0x...`: the Mac twin's names, source file and disassembly.
  Reading it closed DoInput (80.1), RenderPointer (49.3) and DebrisDraw; where
  the two differ, the PC exe decides. The find is from discussion #526.
- `tools/decomp.py permute 0x...`: run it unattended, after you are done.
  `tools/decomp.py permute --all` sweeps every stub with edits that have closed a
  function before (0x5193e0 went from 49.3 to 81.7). Most of the first sweep's
  higher scores (0x521f40, 0x6137e0, 0x593600, 0x5394e0, 0x42ad10) were refused
  because they changed behaviour or store order: check every gain against the
  disassembly.

Then the page in `tools/decomp-tools/notes/` for the kind of diff
([index](https://github.com/opensagadev/decomp-tools/blob/main/notes/README.md)),
first [`near-miss.md`](https://github.com/opensagadev/decomp-tools/blob/main/notes/spots/near-miss.md).
Pages are long: read its "start here" list, and `grep` for the rest.

## register arguments

A `static` whose callers are all in its file can take arguments in any
register. When a call site or a function's entry shows that, and the other side
is in another file:

- **We call it**: put a `static` copy without a row in `config/symbols.csv` of
  the callee above the caller and call that. It must not get inlined; `__declspec(noinline)` if it
  does.
- **It is ours, its caller is not here**: make it `static` and put an
  `Unk_InlineUser_<addr8>`, also without a row, below it that calls it the way the real
  caller does. `grep -rn Unk_InlineUser src` has examples.

[`calling-conventions.md`](https://github.com/opensagadev/decomp-tools/blob/main/notes/spots/calling-conventions.md) has the rest.

## picking work

Nothing is left to match. The work is the cleanup in
[#35](https://github.com/opensagadev/lb1/issues/35), [#55](https://github.com/opensagadev/lb1/issues/55),
[#12](https://github.com/opensagadev/lb1/issues/12) and [#468](https://github.com/opensagadev/lb1/issues/468);
`tools/decomp.py protos` lists the functions with more than one prototype. Should a
function be a stub again, `make next` lists it and `tools/decomp.py permute --batch
--minutes 1` searches every stub at 95% or more by itself.

## several agents at once

What worked in rounds of 150 to 400 functions:

- One owner per source file. Two agents in one file undo each other and break
  each other's builds. Give all of a file's functions to one agent, or to
  several one after the other.
- Their own worktree, away from the one you commit from.
- Small functions in batches of up to eight, 500 B in all. One agent per
  function above about 800 B. Context grows with every function, so a
  fresh agent is cheaper than a long one.
- Smallest first within a batch: the agent learns the file's types on those.
- Give each agent this page, its addresses and its files. Nothing else to edit:
  no headers, no `tools/`.
- Check each batch yourself (`tools/lb.py end`), commit it when it is done, and
  put all batches of a round in one PR. Leave out functions that are in someone
  else's open PR.
- Read the diff before committing: revert what was added only to steer the
  compiler (a stand-in that does not do what the real callee does, sink
  globals, fake `volatile`).
- Start with a few batches, and read what got in their way before you start the
  rest. Ask each agent for that. Most tools on this page came out of it.
- A smaller model is enough where there is a good twin.
- No subagents? The same works one file at a time, a fresh session for each.
- Looping by itself? Stop after a round that changes nothing.

What the last rounds cost, at list prices with that smaller model: 0.85 twins
under 200 B, 124 of 124 matched for about $0.04 each; unwritten functions
of up to 3 KB, 129 of 150 for $0.20 each. The round before retried old stubs
and cost over $2.50 a match.

A habit that closed functions in two places belongs in the shared notes of
[decomp-tools](https://github.com/opensagadev/decomp-tools), with an address that proves it.
