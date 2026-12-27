# match manifest

CI has no copy of the game, so it can't compare our code with the original.
`tools/symbols/manifest.tsv` lets it anyway: per function, a hash of the
original's bytes. CI compiles `src/`, hashes our bytes the same way, compares.
It does so twice: as Steam's build, and with `LB1_GOG` against GOG's.

```
make check     # what CI runs (needs VC8, not the exe)
make refresh   # rebuild it and the other generated files (needs the exe; maintainers)
```

`.github/workflows/check.yml` runs it as separate jobs, side by side:

| job | runs |
|---|---|
| changes | finds out whether only docs changed |
| format | `make fmt-check` |
| steam, gog | `make check VERSION=steam` and `VERSION=gog`; together they are `make check` |
| completeness | `tools/progress.py --complete`, and builds the site |
| check | the required status: passes only if every job above did |

A PR that only touches root `*.md`, `docs/`, `site/` or `LICENSE` skips
format, steam and gog; the rest still run and `check` reports. A push to main
is always checked in full.

Where it sits among the other generated files: `docs/pipeline.md`.

## what's in it

One line per possible (start, length) of a function in the game:

| column | what |
|---|---|
| `addr` | where the function starts |
| `len` | how long it could be (some addresses have more than one candidate) |
| `hash` | sha256 (128 bits) of the original's bytes, operands below zeroed |
| `relocs` | `offset:target` the original calls/jumps to (must be relocations in ours) |
| `values` | `offset:value` address-like operands (relocation in ours, or exactly this value) |

`tools/symbols/consts.tsv` goes with it: `addr kind hash` for read-only data the
operands point at (`4`/`8` = a float/double of that size, `s`/`w` = a narrow/wide
string up to its NUL), 64 bits of sha256 each, so a float constant or string
literal can be compared without the bytes being published.

`tools/symbols/recorded.tsv` holds what else the comparison reads from the exe:
the initial value of each variable ours points at (hashed), vtable slots,
import slots, CRT functions, class names, thunks and padding.

`manifest-gog.tsv`, `consts-gog.tsv` and `recorded-gog.tsv` are the same for
GOG's exe, at Steam's addresses (`tools/gog.py`); the first two hold only the
rows that differ. `make refresh` without the GOG exe leaves all three as they
are and warns.

`manifest.tsv` and `consts.tsv` are built from the exe,
`tools/symbols/functions.tsv` and `starts.txt`; the generator never reads
`src/` for them, so a PR can't change what it's checked against. The
`recorded*.tsv` files are what the comparison of `src/` asked the exe for, so
a variable or vtable that is new, or has changed size, fails until the
maintainer refreshes.
`src/` does reach `functions.tsv` between two refreshes: it is Ghidra's dump,
and `make ghidra-import` seeds Ghidra with the starts and matched sizes in
`src/` (merged, checked code). Read its diff before committing it.
`tools/symbols/starts.txt` lists the starts nothing in the exe points at, and
the few the exe gets wrong.

## what src/ may not carry

Code or data that nothing compares with the original could still be run by
`make hybrid`, so `make check` refuses it (`tools/decomp-tools/annotated/surface.py`):

- a `// STUB:`: it isn't compared, and `make hybrid` runs it
- files other than `.c`, `.cpp` and `.h`, dotfiles, symlinks (in `brain/`,
  anything but `.md`)
- linker directives, `#pragma`s other than a short list, `#import`, `#using`,
  `__if_exists`, `#define LB1_GOG`, `__DATE__`, `__TIME__`, `__TIMESTAMP__`
- `__FUNCDNAME__`, and a string that reads like a build date or time
- `__FILE__` used so that the code depends on where the repo lies: every
  statement that has the path in it after the preprocessor is pinned (`path`
  below) and may only pass it to a function called by its plain name, and its
  users are compiled a second time, from another directory. For the original's
  path write `SOURCE_DIR "\\nu2api\\..."` instead: that is compared

What exists today of the following is pinned by content in
`tools/unchecked.tsv`; anything else fails, and so does editing one of them:

| kind | what is pinned |
|---|---|
| `fn` | a compiled function no `// FUNCTION:` or `// SYNTHETIC:` covers: inlines, templates and dynamic initialisers too, unless its code equals an annotated one's |
| `data` | a variable or string with a value, or part of one, that no matched function's operand led to |
| `eh` | exception tables, unwind and catch funclets |
| `sec` | a section the game's code has no need for (`.CRT$XCU`, TLS, ...) |
| `pp` | a preprocessor branch neither the Steam nor the GOG build compiles, and a `##` |
| `path` | a statement with `__FILE__` in it, however it is spelled, and how the function it is passed to is declared |
| `file` | an operand that is a `__FILE__` string |
| `ref` | an operand or vtable slot whose name nothing settles: the pair of our symbol and the original's address |
| `dup` | a name defined in more than one file |

`tools/manifest.py allow` rewrites the file. Nothing runs it automatically, and
a changed line is the maintainer's to review. So a PR that adds, edits or
renames an unannotated function, or names an address for the first time without
an annotation, isn't a `src/`-only PR.

## what a pass proves

What `make match` and `make match VERSION=gog` prove: identical bytes outside
relocations, plus relocations sit exactly where the original's operands are,
plus initial values, vtable slots, imports and CRT functions, no game code left
out of the matched functions, plus the length is one the
original's code allows (ends on an instruction, nothing earlier jumps past it,
only padding up to Ghidra's size). A wrong guess in the manifest can make a correct match fail
(tell us), never a wrong one pass.

**Relocation targets** (a whole-tree `make check`; not when you name files):
every relocation of our object is resolved to a game address without the exe
and compared with what the manifest recorded for that operand: target +
addend must equal it, after following the exe's incremental-link thunks.
Resolved by `// GLOBAL:` (the same file's annotation wins), the exact mangled
name of an annotated function (a `// STUB:` by unique name), a label in the
function's own section (jump tables), `__real@` float constants and string
literals (our bytes hashed and compared with `consts.tsv`; `__FILE__` strings
are skipped). A global with no `// GLOBAL:` is taken to be at the address in its
name (`g_unk029f18a0`, `DAT_00850fac`, `g_9ceff8`, `g_str0086fb14`), and so is
a function nobody annotated (`FUN_006fda90`). Imports and CRT functions are
resolved by the names `recorded.tsv` keeps. So loading the wrong global,
calling the wrong function or a wrong struct offset in an addend fails with
`DIFF ... relocation at +0x..`. A target nothing names (a global or a function
with neither) is counted as "unverified" and not checked: annotate it to get it
checked. A number with no relocation that is a thunk's or an annotated address
fails too, and so does a symbol that would need two addresses or a name
annotated twice. `tools/match.py` runs the same logic against the exe
(pre-commit hook); `docs/pipeline.md` lists what neither sees.

**Layout:** the linker lays one translation unit out contiguously, so the
matched functions of one `.cpp` must sit in one address range that no other
file's functions interleave with. `make check` fails with `LAYOUT` naming both
files and the functions that cross. Files that don't hold yet (names from the
Mac build that mix several originals, functions filed in the wrong place) are
listed with a measurement in `LAYOUT_EXEMPT` in `tools/manifest.py`; split the
file and delete its entry (an entry that no longer interleaves is an error).
Folded inlines and templates that land elsewhere go in the same table.

**Duplicates:** `make check` fails with `DUP`, naming both `file:line` places,
when one address is annotated `// FUNCTION:`/`// STUB:` twice, or when VC8
rejects a redefinition (C2084, C2011, C2374, C2086, C2370). Functions in
different files that merely share a name, and repeated `// GLOBAL:` lines, are
fine.

CI also refuses, in `src/`: inline asm, `_emit`, `naked`, custom code sections
(hand-written bytes aren't decompiling), odd file names, and annotations it
can't check (in headers, or not on a function), `#line`, symlinks, and
includes from outside `src/` and the toolchain. And in `brain/fn/`: a note
for a function that is matched now and doesn't say so (a `[confirmed]` line
with "matched" in it), because what it says blocks the function is history.

**Asm:** "the compiler won't give me these bytes" is not a reason for asm. That
function stays a `// STUB:` in C (which `make check` refuses, so it doesn't
merge until it matches). The exceptions are
listed in `ASM` in `tools/manifest.py`, for functions that were asm in the
game's own source. An entry pins one exact function by hash, so changing a
single character of it fails CI, and it has to match. Only the maintainer adds
one, in a PR that shows both of these:

- instructions or an order VC8 never generates from C, intrinsics included;
  a low score or many failed tries prove nothing
- source for it that isn't the disassembly typed over (`CpuDetectFeatures` is
  in saga-pc). Without that it stays a stub: disassembly doesn't go in the repo

## what it publishes

About 17,000 entries, 2.4 MB, plus 23,000 constant hashes, 0.6 MB. The
brute-force figures were measured on 2026-12-13:

- **in the clear:** function addresses and lengths, call targets, every
  address-like operand. That's the call graph: anyone with the game gets it from Ghidra.
- **hashed:** the rest. A hash can be brute-forced only when few bytes are
  unknown: 2,221 functions have 4 or fewer (11 KB, 0.4% of the code, 2^32
  guesses each), nearly all thunks and 1-3 instruction stubs. A smarter attack
  in testing got 555 functions of 24 bytes or less; nothing bigger.
- **hashed, short:** the 4- and 8-byte float constants and the strings in
  `consts.tsv`, and variables' initial values in `recorded.tsv` (64 bits each). Those can be guessed: a float from its hash in
  seconds, a short string from a dictionary. They are values and identifiers,
  not code; the hash only lets CI confirm a literal without the original's text.

For scale: every function already matched in `src/` compiles to the exact
original bytes (https://lb1.dev has the count). That's what a matching
decomp is.

## when it's wrong

`make check` says `no manifest entry` or `the original's could be N B` but
`make match` says MATCH: open an issue with the address. Fix goes in
`starts()`/`ends()` in `annotated/hashes.py` of the shared tools (or `starts.txt`), then regenerate.
