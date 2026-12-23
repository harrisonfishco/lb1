# LB1: LEGO Batman decompilation

[![game code matched](https://img.shields.io/endpoint?url=https://lb1.dev/badge.json&style=for-the-badge)](https://lb1.dev)

A matching decompilation of **LEGO® Batman™: The Videogame** (Windows, 2008):
C and C++ source that compiles to the exact bytes of the original executable.
It is a work in progress; [lb1.dev](https://lb1.dev) shows every function and
how close it is.

[Progress](https://lb1.dev) ·
[Contributing](CONTRIBUTING.md) ·
[Claim a function](https://github.com/wasdhjklxyz/lb1/issues/new?template=claim.yml) ·
[opensaga](https://opensaga.dev/)

## Thank you, opensaga

**LB1 would not be where it is without [opensaga](https://opensaga.dev/).**
Their decompilations of *LEGO® Star Wars™: The Complete Saga* turn out to be
built from the same code tree as this game, and a lot of what is here stands
directly on their work:

- [**saga**](https://github.com/opensagadev/saga), the Android x86 decomp:
  function bodies, names and engine layout that carry over to LEGO Batman.
- [**saga-pc**](https://github.com/opensagadev/saga-pc), the PC decomp: it uses
  our exact compiler and flags, so its matched engine code is the first place
  we look. Its VC8 compiler notes, permuter and `whyline` tool are part of how
  we work.
- The map on [lb1.dev](https://lb1.dev) borrows its idea from their
  [progress page](https://opensaga.dev/progress/).

Please go visit [opensaga.dev](https://opensaga.dev/), try their
[web build](https://opensaga.dev/play/) and star their repositories.

## The target

| | |
|---|---|
| Game | LEGO® Batman™: The Videogame, Steam release (app 21000) |
| Binary | `LEGOBatman.exe`, pinned by `orig/checksum.sha1` |
| Compiler | Visual C++ 2005 SP1 (VC8), static CRT, no LTCG |
| Engine | TT's NuCore (`nu2api`) with the `gameapi` layer |

The GOG version is a different build and is not supported yet
([#341](https://github.com/wasdhjklxyz/lb1/issues/341)).

The current goal is 100% matched; naming and struct cleanup come after. More on
the binary in [docs/recon.md](docs/recon.md).

## Getting started

You need Linux and your own copy of the game.

```sh
git clone --recurse-submodules https://github.com/wasdhjklxyz/lb1
cd lb1
nix develop          # or set up by hand: docs/setup.md
make hooks           # once per clone
# copy LEGOBatman.exe from your install into orig/
make verify          # checks you have the right exe
make vc8 dxsdk       # fetches the compiler and DirectX SDK from Microsoft
make match           # should end with 0 differ
```

[CONTRIBUTING.md](CONTRIBUTING.md) has the full workflow.

## Contributing

Help is welcome. Pick from the
[functions most ready to match](https://lb1.dev/#start) or take on one that is
[stuck as a stub](https://lb1.dev/#stubs), then
[claim it](https://github.com/wasdhjklxyz/lb1/issues/new?template=claim.yml).
A near miss is still worth sending: mark it as a stub and someone can finish it.

AI agents are welcome too: see [AGENTS.md](AGENTS.md).

## Repository layout

| path | contents |
|---|---|
| `src/` | the decompiled source; `nu2api/`, `gameapi/` and `batman/` mirror TT's tree |
| `tools/` | matching, analysis and progress scripts |
| `brain/` | what has been learned: VC8 habits and notes on stuck functions |
| `docs/` | setup, toolchain, pipeline and recon notes |
| `ref/` | reference submodules: saga and saga-pc |
| `site/` | the source of [lb1.dev](https://lb1.dev) |

## Contributors

Thank you to everyone who has matched a function, fixed a tool or written down
something they learned. Full credits, AI assistance included, are on
[lb1.dev](https://lb1.dev/#credits).

<a href="https://github.com/wasdhjklxyz/lb1/graphs/contributors">
  <img src="https://contrib.rocks/image?repo=wasdhjklxyz/lb1" alt="LB1 contributors" />
</a>

Other projects and sources we lean on are listed in
[docs/credits.md](docs/credits.md).

## License and legal

The source is distributed under the [GNU GPL v3](LICENSE).

This project is not affiliated with, endorsed by, or sponsored by TT Games,
Warner Bros., DC, or the LEGO Group. No game assets or binaries are
distributed; the original game remains the property of its owners.
