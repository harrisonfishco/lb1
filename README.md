# LB1

[![game code matched](https://img.shields.io/endpoint?url=https://lb1.dev/badge.json&style=for-the-badge)](https://lb1.dev)
[![whole exe](https://img.shields.io/endpoint?url=https://lb1.dev/badge-exe.json&style=for-the-badge)](https://lb1.dev/#exe)

[![data](https://img.shields.io/endpoint?url=https://lb1.dev/badge-data.json&style=for-the-badge)](https://lb1.dev/#exe)
[![library code](https://img.shields.io/endpoint?url=https://lb1.dev/badge-libraries.json&style=for-the-badge)](https://lb1.dev/#exe)
[![resources](https://img.shields.io/endpoint?url=https://lb1.dev/badge-resources.json&style=for-the-badge)](https://lb1.dev/#exe)

LB1 is a matching decompilation of **LEGO® Batman™: The Videogame** (Windows,
2008): C and C++ source that the original compiler turns back into the exact
bytes of the original game code.

**[lb1.dev](https://lb1.dev)** ·
[Contributing](CONTRIBUTING.md) ·
[Documentation](docs/) ·
[opensaga](https://opensaga.dev/)

## Status

All of the game's code is matched, for both PC builds. The whole executable is
not.

| | Steam (app 21000) | GOG (the older 2008 build) |
|---|---:|---:|
| game code matched | 3,097,133 / 3,097,133 B<br>**100%** | 3,097,095 / 3,097,095 B<br>**100%** |
| whole exe reproduced by `src/` | 3,217,894 / 7,561,216 B<br>**42.55%** | 3,216,435 / 7,557,120 B<br>**42.56%** |
| exe linked from `src/` alone | not yet | not yet |

[lb1.dev](https://lb1.dev) keeps the Steam figures current.

"Matched" is a claim about the game's functions: each one in `src/` compiles to
the original's instructions, apart from the addresses the linker fills in,
which are checked separately as far as they can be
([docs/pipeline.md](docs/pipeline.md)). It does not cover the whole executable.
Statically linked libraries, static initialisers, data, resources and the link
layout are not reproduced, so `src/` does not yet build a standalone exe
([#468](https://github.com/wasdhjklxyz/lb1/issues/468)).

What the rest of the exe takes ([full inventory](docs/exe-inventory.md)):

| part | size | what it takes |
|---|---:|---|
| data | 1.5 MB | define the game's globals, tables and strings in `src/`: about 7,800 are only declared today |
| library code | 1.1 MB | nothing to decompile: link Microsoft's and NVIDIA's libraries. About 0.7 MB of it is linker filler |
| resources | 1.5 MB | icons and embedded files, extracted from your own exe at build time |
| the link | | one signature per function and global ([#35](https://github.com/wasdhjklxyz/lb1/issues/35)), then every object in the original's order |

| | |
|---|---|
| Binary | `LEGOBatman.exe`, pinned by [`orig/checksum.sha1`](orig/checksum.sha1) |
| Compiler | Visual C++ 2005 SP1 (VC8), static CRT, no LTCG |
| Engine | TT's NuCore (`nu2api`) with the `gameapi` layer |

More on the binary: [docs/recon.md](docs/recon.md).

## Getting started

You need Linux and your own copy of the game. No game files are distributed
here.

```sh
git clone --recurse-submodules https://github.com/wasdhjklxyz/lb1
cd lb1
nix develop          # or set up by hand: docs/setup.md
make hooks           # once per clone
# copy LEGOBatman.exe from your install into orig/
make verify          # checks you have a known exe
make vc8 dxsdk       # fetches the compiler and DirectX SDK
make match           # should end with 0 differ
```

[docs/setup.md](docs/setup.md) covers the manual setup, the GOG build and
running the game. `make hybrid` links the code in `src/` into a copy of your
exe, erases the original bytes it replaces and runs the result under wine
([docs/toolchain.md](docs/toolchain.md), "trying the game").

## Contributing

Help is welcome. The matching is done; what is left is turning it into good
source without losing a match:

- one definition per type ([#55](https://github.com/wasdhjklxyz/lb1/issues/55))
- one prototype per function ([#35](https://github.com/wasdhjklxyz/lb1/issues/35))
- one `.cpp` per original file ([#12](https://github.com/wasdhjklxyz/lb1/issues/12))
- an exe built from `src/` alone ([#468](https://github.com/wasdhjklxyz/lb1/issues/468))

[CONTRIBUTING.md](CONTRIBUTING.md) has the workflow. Most of this repository
was written with AI coding agents, and their commits say so in a
`Co-Authored-By` trailer. Agents are welcome ([AGENTS.md](AGENTS.md)); everyone's
code is judged by the same check.

## Repository layout

| path | contents |
|---|---|
| `src/` | the decompiled source; `nu2api/`, `gameapi/` and `batman/` mirror TT's tree |
| `tools/` | matching, analysis and progress scripts |
| `brain/` | what has been learned: VC8 habits and per-function notes |
| `docs/` | setup, toolchain, pipeline and reverse-engineering notes |
| `orig/` | where your own copy of the exe goes (ignored by git) |
| `ref/` | reference submodules: saga and saga-pc |
| `site/` | the source of [lb1.dev](https://lb1.dev) |

## Acknowledgements

**LB1 would not be where it is without [opensaga](https://opensaga.dev/).**
Their decompilations of *LEGO Star Wars: The Complete Saga* are built from the
same code tree as this game, and a lot of what is here stands directly on their
work:

- [**saga**](https://github.com/opensagadev/saga), the Android x86 decomp:
  function bodies, names and engine layout that carry over to LEGO Batman.
- [**saga-pc**](https://github.com/opensagadev/saga-pc), the PC decomp: it uses
  our exact compiler and flags, so its matched engine code was the first place
  to look. Its VC8 compiler notes, permuter and `whyline` tool are part of how
  this project works.
- The map on [lb1.dev](https://lb1.dev) borrows its idea from their
  [progress page](https://opensaga.dev/progress/).

Please visit [opensaga.dev](https://opensaga.dev/), try their
[web build](https://opensaga.dev/play/) and star their repositories. Other
projects and sources this one leans on are listed in
[docs/credits.md](docs/credits.md).

Thank you to everyone who has matched a function, fixed a tool or written down
something they learned. Full credits are on [lb1.dev](https://lb1.dev/#credits).

<a href="https://github.com/wasdhjklxyz/lb1/graphs/contributors">
  <img src="https://contrib.rocks/image?repo=wasdhjklxyz/lb1" alt="LB1 contributors">
</a>

## License and legal

The source is distributed under the [GNU GPL v3](LICENSE).

This project is not affiliated with, endorsed by or sponsored by TT Games,
Warner Bros., DC or the LEGO Group. LEGO, Batman and other names are trademarks
of their owners. No game assets or binaries are distributed; the original game
remains the property of its owners, and you need your own copy to use this
project.
