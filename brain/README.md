# brain

What we know that isn't code yet. Read the part you need, not all of it;
`make brief FUNC=0x...` pulls in the function's own note for you.

| where | what |
|---|---|
| [`game.md`](game.md) | the engine, its history, and the binary's quirks |
| `fn/<addr>.md` | one function: what was tried, what blocks it |
| [`types.md`](types.md) | sharing struct definitions and prototypes |

What makes VC8 emit the original's bytes is in the
[compiler notes](https://github.com/opensagadev/decomp-tools/blob/main/notes/README.md)
that the TT Games decomps share, here under `tools/decomp-tools/notes/`. Add a
compiler habit there, and here what is true of this game alone.

Write a note when you stop on something half done, or learn something the
next person would otherwise rediscover. Say how sure you are, at the start of
the line:

- `[confirmed]` seen in a match or a compiler test (say which address)
- `[likely]` strong evidence, not proven
- `[guess]` a hunch worth checking
- `[open]` a question nobody has answered

Wrong note? Fix it or delete it. A `fn/` note is for a function that isn't
matched yet: once it is, delete the note, or keep what still holds and add
`- [confirmed] matched: <what did it>` (`make check` fails on a matched
function's note that doesn't say so).
