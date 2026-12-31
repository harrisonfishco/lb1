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
```

In a git worktree the exe, the toolchain and the submodules are missing.
Fetch the tools first; `tools/lb.py` then finds the main checkout's exe and
toolchain by itself. For the other tools:

```
git submodule update --init tools/decomp-tools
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
2. Edit and run `why` in the same response. One hypothesis per round. Keep the
   change if the distance falls, or if it stays and the score rises; put back a
   change that raises the distance, whatever the score did. From the second round
   `why` says first which spots are gone, new or changed, and marks them `!`.
   Spots that are one register rename or one stack slot shift share a line. It
   checks call targets and globals only when both sides have the same number of
   instructions.
3. `why` says `STOP` when the rounds no longer help: put the change back and try
   another way to make it.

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

For a function where only registers, slots or order are left:

- `tools/lb.py puzzle 0x...`: our body, its spots, wrong targets, and matched
  functions that have the original's instructions at each spot, with the
  source that made them (`tools/decomp.py like`). Copy that spelling. From an exact
  sibling, copy all its forms at once: forms noted as "no gain" alone closed
  0x70cb80 from 57.8 together.
- `tools/decomp.py spell 0x... <<'E'`: scores many spellings in one call, and every
  combination of them, mostly in one compile. Put ten ideas in one call, not
  one idea in ten. `--show N` prints row N's differing instructions. Five
  calls without a gain: stop.
- `tools/mac.py 0x...`: the Mac twin's names, source file and disassembly.
  Reading it closed DoInput (80.1), RenderPointer (49.3) and DebrisDraw; where
  the two differ, the PC exe decides. The find is from discussion #526.
- `tools/decomp.py permute 0x...`: run it unattended. It can change behaviour or
  store order: check every gain against the disassembly.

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
`tools/decomp.py protos` lists the functions with more than one prototype.

## several agents at once

What worked in the matching rounds:

- One owner per source file. Two agents in one file undo each other and break
  each other's builds. Give all of a file's work to one agent, or to
  several one after the other.
- Their own worktree, away from the one you commit from.
- Context grows with every task, so a fresh agent is cheaper than a long one.
- Give each agent this page and its files.
- Check each batch yourself (`tools/lb.py end`), commit it when it is done, and
  put all batches of a round in one PR. Leave out what is in someone else's open
  PR.
- Read the diff before committing: revert what was added only to steer the
  compiler (a stand-in that does not do what the real callee does, sink
  globals, fake `volatile`).
- Start with a few batches, and read what got in their way before you start the
  rest. Ask each agent for that. Most tools on this page came out of it.
- No subagents? The same works one file at a time, a fresh session for each.
- Looping by itself? Stop after a round that changes nothing.

A habit that closed functions in two places belongs in the shared notes of
[decomp-tools](https://github.com/opensagadev/decomp-tools), with an address that proves it.
