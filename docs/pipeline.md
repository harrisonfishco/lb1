# pipeline

What is checked against what, which files are generated, and who regenerates
them. Read this before changing a tool, or when you wonder whether something
is out of date.

## what decides

One thing decides whether a function is matched: **`make check`**
(`tools/manifest.py verify -s`). It compiles `src/` with VC8 and compares
every function of `config/symbols.csv` with `tools/symbols/manifest.tsv`, hashes of the
original (`docs/manifest.md`). It needs no exe, so CI runs exactly that, one
job for each build of the game: on every PR and every push to main, from a
fresh checkout with only the compiler cached. CI's answer is the final one.

The rest are closer or faster looks at the same question:

| run | what it adds | needs |
|---|---|---|
| `make match FUNC=0x...` | the diff against the real bytes, instruction by instruction, and wrong globals and callees | VC8, exe |
| `make match` (no `FUNC`) | what only the whole tree shows: vtable slots, and game code no matched function has (see below) | VC8, exe |
| `tools/reloccheck.py` | what each relocation points at, and the initial value of every variable of ours it points at (by the type the compiler recorded), read from the exe. `make check` runs the same against `tools/symbols/recorded*.tsv` | VC8, exe |
| the pre-commit hook | both of those and `make check`, on the files you staged (every file when a header is staged) | VC8, exe |

`make match` (either `VERSION`) exits nonzero on any of:

- `DIFF`: other bytes, or an operand that does not point where the exe's does:
  another CRT function, global or offset, or a number typed where the exe has
  the address of a thunk, function, variable or string. On GOG, a number that
  is only right after `tools/gog.py` translated Steam's address to it;
- `WRONG`: a symbol that would need two addresses, or an external name or
  variable with two rows in `config/symbols.csv`;
- `VTABLE`: a slot of one of our vtables naming another function than the exe's;
- `GAP`: bytes in the game's ranges that are neither padding, the thunk table,
  a matched function nor the nvapi assembly.

**What CI cannot see**, having no exe: nothing that `make match` (either
build) fails on, as of the last `make refresh`. What a refresh has not recorded
(a new or resized variable, a new vtable) fails instead of passing. Neither
compares the address (as opposed to the value) of a float constant, exception
tables and funclets, functions without a row, or whether a symbol without
one is the right name for the original's address (a library function
outside `CRT` in `tools/reloccheck.py`, a vtable slot; the run prints how
many). Except for the first, `make check` holds these as they were when the
maintainer last reviewed `tools/unchecked.tsv` (`docs/manifest.md`): it can't
tell that they are right, only that they haven't changed.

Every function that `config/symbols.csv` gives an address has to be byte-exact:
`make check` fails for any other, however well it plays, so only exact ones
merge.

## what is counted

`make progress` and https://lb1.dev show matched bytes over bytes of game
code, not a function count: every function Ghidra found in the game runs of
`.text` (`GAME` in `tools/progress.py`) that isn't a named library function
(`tools/symbols/functions.tsv`), corrected where Ghidra has a size wrong or
missed one (`tools/symbols/sizes.tsv`). A matched function counts the bytes
it compiles to, which are the exe's. A row
outside the game runs is checked like the rest and not counted;
`make progress` then prints `NOT COUNTED`.

`make match` prints `N/M bytes matched` over the functions with a row it
compiled.

The site's headline and map are the other count: bytes that `src/` produces
at the original's address, over the size of the file or section. Game code is
live from `src/`; data, zeroed globals and the symbols a
link would lack are as of the last `make refresh` (`tools/symbols/link.tsv`,
and `exe-map.tsv` for the map; `tools/decomp.py linkstat` says how each is counted).
GOG's share is measured the same way from `src/` compiled with `LB1_GOG`,
against GOG's exe and its own sections (`tools/symbols/link-gog.tsv`;
`make progress` prints both).
`tools/symbols/data.tsv` lists every global whose address is known.

## written by hand

| file | what |
|---|---|
| `src/**` | the code |
| `config/symbols.csv` | the address of each function and variable, one row each: `address,symbol,size,ctype,unit`. The address is a function's identity; its name and file can change. `make symbols` brings the names, sizes and files up to date from `src/`; a new address is given with `make symbols SET="0x... name"` |
| `brain/**` | notes (`brain/README.md`) |
| `tools/symbols/confirmed.txt`, `rejected.txt` | names checked by hand, and Mac pairings proven wrong |
| `tools/symbols/starts.txt` | function starts the manifest generator can't find by itself |
| `tools/symbols/skip.txt` | addresses `make new` shouldn't offer at random |
| `tools/symbols/mac-1.0.1.nm` | the Mac build's symbol table |

## generated and committed

Never edited by hand. `make refresh` regenerates all of them, in this order.
It needs the exe, so the maintainer runs it on main and commits what changed.

| file | made from | by |
|---|---|---|
| `tools/symbols/functions.tsv` | Ghidra's stats dump: its rows inside the game code (`GAME` in `tools/progress.py`) | `tools/progress.py --functions` (skipped without the Ghidra project) |
| `tools/symbols/pc-names.csv` | exe, Mac binary, `mac-1.0.1.nm`, `functions.tsv`, `confirmed.txt`, `rejected.txt` | `tools/macnames.py` (skipped without the Mac binary) |
| `tools/symbols/manifest.tsv`, `consts.tsv` (and `-gog`) | the exes, `functions.tsv`, `starts.txt` | `tools/manifest.py generate` |
| `tools/symbols/recorded.tsv` (and `-gog`) | the exes, `src/` | `tools/manifest.py generate` |
| `docs/linkmap.md` | exe, Ghidra's stats dump | `tools/decomp.py linkmap` (skipped without the Ghidra project) |
| `tools/symbols/sizes.tsv` | exe, `config/symbols.csv`, the compile | `tools/progress.py --refresh` |
| `tools/symbols/fuzzy.tsv` | exe, the stubs in `src/` | `tools/progress.py --refresh` |
| `tools/symbols/link.tsv`, `exe-map.tsv`, `data.tsv` | exe, `src/`, the toolchain's libraries, `sizes.tsv` | `tools/decomp.py linkstat` |
| `tools/symbols/link-gog.tsv` | GOG's exe (left as it is without it), `src/`, `gog.tsv`, `sizes.tsv` | `LB1_VERSION=gog tools/decomp.py linkstat` |
| `matching.json`, `docs/badges/`, the numbers in `README.md` | exe, `src/`, the toolchain's libraries, the exe that `make exe` links | `tools/decomp.py results` |

`matching.json` has the same format as in every opensaga decomp: each function and variable, exact, different or unwritten,
and three percentages. Fuzzy and exact match are over all code and data, the libraries' included, and whole exe match compares
the linked exe with the original byte by byte. A function that uses a name without a row in `config/symbols.csv` counts as different,
although `make check` passes it: a link needs one name for each address. Only a refresh writes these files, so a PR never
conflicts over them.

The manifest generator never reads `src/`, so a PR can't change what it is
judged against. A PR that changes only `src/` and `config/symbols.csv` merges itself when `check` is
green (`tools/alfred.py`; `brain/` too, if a maintainer wrote it); one that
touches anything else, `tools/`, `.github/` or the `Makefile` say, needs the
maintainer (`.github/CODEOWNERS`). `src/` does reach the next refresh:
`make ghidra-import` seeds Ghidra with the function starts and matched
sizes in `src/`, so `functions.tsv`, and the manifest made from it, follow
merged code. Read their diffs before committing them.

What pins the inputs that are not in the repo:

- the exe: `orig/checksum.sha1`. `make refresh` refuses any other.
- the Mac binary (`orig/donors/mac/LEGO Batman`): its sha256 is in
  `tools/macnames.py`, the only tool that reads it, which refuses any other.
- Ghidra's stats dump (`ghidra/LEGOBatman.exe.stats.tsv`, written by
  `make ghidra-import`, `make ghidra-sync` and `make fid`): nothing. It depends
  on the Ghidra version, its analysis options and `src/` at import. What is
  tracked is what comes out of it,
  `functions.tsv` (and `pc-names.csv` through it) and `docs/linkmap.md`, so a different
  analysis shows up as a diff after `make refresh`, to be read before it is
  committed. A dump that lacks a function `functions.tsv` lists and `src/`
  has comes from an older project: `make refresh` refuses it.

`tools/symbols/gog.tsv` is generated too, but not by `make refresh`: it is made
from the two exes alone (`make refresh-gog`, maintainer), so `src/` never moves
it.

Three of them fall behind as `src/` moves. None can make a wrong match pass;
they feed the site and `make next`:

- `sizes.tsv` has the exact size of every matched function Ghidra sized
  wrongly or missed: what it compiles to, which is what the exe has. A
  function matched since the last refresh is counted at the longer of
  Ghidra's size and the manifest's shortest, and no start of Ghidra's inside
  it counts, so a merged match or manifest fix shows without waiting for a
  refresh. That can be short of the real size (a switch's jump table) and is
  never over it. After `make refresh` the matched bytes of `make progress`
  equal `tools/match.py`'s to the byte.
- `fuzzy.tsv` keeps each stub's score with the sha1 of its file. When the
  file changes, the site still shows the score, marked as older.
  `tools/progress.py` prints how many are current, older and never scored.
`make refresh` followed by an empty `git status` means nothing was stale.

## the nightly audit

CI has no exe, so it judges `src/` against the manifest. Once a night the
maintainer's machine judges main against the exe itself:
`tools/alfred.py audit` runs `tools/match.py` and `make check` on main's
head, and `make match VERSION=gog` where `orig/LEGOBatmanGOG.exe` exists (the
log says when it was skipped), then, as the repo's GitHub App (Alfred):

- posts the commit status `exe` on that commit, with `tools/match.py`'s
  last line (on failure, that of the check that failed): it shows beside the
  commit on GitHub.
- on failure, opens an issue labelled `audit` (or adds to the open one) with
  the `DIFF`/`WRONG`/`VTABLE`/`GAP`/`MISS`/`LINT`/`LAYOUT` lines; on the next
  success, closes it.
- on success, runs `make refresh`. If a tracked file changed, the diff
  becomes his one open PR from branch `alfred/refresh`, replaced each night
  until the maintainer merges it (it touches `tools/`).

Only those verdict lines leave the machine: no bytes of the exe, no
disassembly. A check that could not run (no compiler, no exe) is no
verdict: the audit stops, posts nothing, and the timer's unit shows as
failed. The App needs Commit statuses read/write for the status, on top of
what `.github/workflows/pr.yml` lists.

Setup, once, on the machine that has `orig/` and the toolchain:

- a checkout of its own that nothing else uses (the audit resets it to
  main's head each night), with `orig/LEGOBatman.exe` (and
  `orig/LEGOBatmanGOG.exe` to judge GOG's build), the Ghidra project and the
  toolchain reachable as in `CONTRIBUTING.md`;
- the App's private key in `~/.config/lb1-alfred/key.pem` (mode 600) and its
  client id in `~/.config/lb1-alfred/client-id`;
- a timer that runs, in that checkout, `git fetch` and
  `git checkout --force --detach` of main's head, then
  `tools/alfred.py audit` inside `nix develop`. Set `$VC8`, `$WINSDK6` and
  `$DXSDK` inside it, not before: the dev shell points them at
  `./toolchain`.

To refresh without waiting for the timer, start by hand the unit it starts
(`systemctl --user start lb1-audit.service`). It does nothing if main's head
already has its `exe` status.

## generated, never committed

- `build/`: one object per source file, shared by `tools/match.py`,
  `tools/reloccheck.py`, `tools/manifest.py` and `tools/decomp.py fuzzy`. Each
  records the files the compiler read for it and is rebuilt when the source,
  one of those files, the flags or the toolchain changes, or when a file of
  the same name appears in `src/` (it could be found first). `rm -r build`
  is always safe; CI never has one.
- `build/sagapc-map.tsv` (`tools/decomp.py twinmap`), `build/sib.json`
  (`tools/decomp.py siblings`), `build/statics.jsonl` (`tools/decomp.py statics`) and
  `build/rows/`: what `tools/lb.py` shows about a function (`docs/agents.md`).
- The site, `todo.md`, `data.json`, `badges/`: CI builds them on every
  push to main (`.github/workflows/progress.yml`). `make progress` builds the
  same into `build/site/`, from tracked files only, so it shows what CI
  will.

## when something big changes

| what changed | what to do | what catches a miss |
|---|---|---|
| a shared header or struct layout | nothing extra: every file that includes it is recompiled | the hook and CI print `DIFF` for each function that no longer matches; fix it or put the function back |
| a function moves to another file | move it, `make symbols` | `make check`: `LAYOUT` if the file's functions now interleave with another file's |
| a real name turns up | rename it in `src/`, `make symbols`; for a function nobody has written yet, add it to `confirmed.txt` | the hook warns when `src/` contradicts `confirmed.txt` |
| a function Ghidra missed | write it, `make symbols SET="0x... name"`. If `make check` says `no manifest entry`, add the address to `starts.txt`; the maintainer runs `make refresh` | `make check` fails until the manifest has it |
| a function becomes matched | delete its `brain/fn/` note, or add `[confirmed] matched` to it | `make check`: `LINT` naming the note |
| the Ghidra analysis is redone | `make refresh` | the diffs of `functions.tsv` and `manifest.tsv` show every function whose bounds moved, and `make check` judges all of `src/` against the new manifest |
| matched code turns up outside the game code that is counted | add its region to `GAME` in `tools/progress.py`, `make refresh` | `make progress` prints `NOT COUNTED` with the number of functions and the first address |
| a tool changes what it writes | `make refresh` in the same PR | the PR's `check` job runs the new tool on the new files |
