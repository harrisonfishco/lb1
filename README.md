# LB1

<!-- progress -->
<img src="docs/badges/fuzzy.svg" alt="fuzzy match: 84.792%" width="194" height="28"> <img src="docs/badges/exact.svg" alt="exact match: 82.025%" width="194" height="28"> <img src="docs/badges/functions.svg" alt="functions matched: 15,877 / 15,989" width="294" height="28">

<details>
<summary>What the numbers mean</summary>

- **Fuzzy match**: the share of the original's code and data, by size, that lines up with ours. A function or variable that differs counts for the part that is the same, one that is not written for nothing.
- **Exact match**: 4,045,124 of 4,931,583 bytes of code and data are in functions and variables that are the original's byte for byte, addresses included. One differing byte and the whole function or variable does not count. Code alone: 95.37%, data alone: 50.16%.
- **Functions**: 15,877 of 15,989 are exact, 108 are written but not exact, 4 are not written. 1,189 of them are from the libraries that the original is linked with, such as the C runtime; 1,186 of those are exact.
- Not counted are the bytes that only align the next function or variable, and the tables that the linker makes.

</details>
<!-- /progress -->

LB1 is a matching decompilation of **LEGO® Batman™: The Videogame** (Windows,
2008): C and C++ source that the original compiler turns back into the exact
bytes of the original game code. It builds into an exe you can run. LB1 is part
of [opensaga](https://opensaga.dev/).

**[lb1.dev](https://lb1.dev)** ·
[Contributing](CONTRIBUTING.md) ·
[Documentation](docs/) ·
[opensaga](https://opensaga.dev/)

## Build and play

You need Linux and your own copy of the game from GOG. No game files
are distributed here.

```sh
git clone --recurse-submodules https://github.com/opensagadev/lb1
cd lb1
nix develop                        # or set up by hand: docs/setup.md
cp "/path/to/LEGO Batman/LEGOBatman.exe" orig/
ln -s "/path/to/LEGO Batman" game  # the installed game, for its data
make play
```

| command | what it does |
|---|---|
| `make exe` | links `src/` into `build/LEGOBatman.exe` |
| `make play` | builds the exe and runs it under wine, from `play/` |
| `make match` | compares every function with the original; should end with `0 differ` |

The first build downloads the compiler and the DirectX SDK. The exe's code
comes from `src/` and Microsoft's and NVIDIA's libraries. Its art and some text are
read from your copy, so don't share an exe you built.

`nix build` and `nix run` do the same without a shell, once the nix store has your copy:
`nix-store --add-fixed sha256 orig/LEGOBatman.exe`.

Window size and running the original: [docs/setup.md](docs/setup.md).

## Status

- **Code:** every function of the game matches GOG's exe. Addresses the linker fills in are checked separately, as far as they
  can be ([docs/pipeline.md](docs/pipeline.md)).
- **The exe:** it starts and runs levels, but it is not finished: expect crashes.
- **Not yet:** the same file as the original, byte for byte. Data, order and
  link layout still differ ([#468](https://github.com/opensagadev/lb1/issues/468),
  [inventory](docs/exe-inventory.md)).

| | |
|---|---|
| Binary | `LEGOBatman.exe`, pinned by [`orig/checksum.sha1`](orig/checksum.sha1) |
| Compiler | Visual C++ 2005 SP1 (VC8), static CRT, no LTCG |
| Engine | TT's NuCore (`nu2api`) with the `gameapi` layer |

More on the binary: [docs/recon.md](docs/recon.md).

## Contributing

Help is welcome. The matching is done; what is left is turning it into good
source without losing a match:

- one definition per type ([#55](https://github.com/opensagadev/lb1/issues/55))
- one prototype per function ([#35](https://github.com/opensagadev/lb1/issues/35))
- one `.cpp` per original file ([#12](https://github.com/opensagadev/lb1/issues/12))
- the exe: fix its crashes, then make it the original byte for byte ([#468](https://github.com/opensagadev/lb1/issues/468))

[CONTRIBUTING.md](CONTRIBUTING.md) has the setup (`make setup` once per clone)
and the workflow. Most of this repository
was written with AI coding agents, and their commits say so in a
`Co-Authored-By` trailer. Agents are welcome ([AGENTS.md](AGENTS.md)); everyone's
code is judged by the same check.

## Repository layout

| path | contents |
|---|---|
| `src/` | the decompiled source; `nu2api/`, `gameapi/` and `batman/` mirror TT's tree |
| `tools/` | matching, analysis and progress scripts |
| `brain/` | what has been learned about the game and its functions |
| `docs/` | setup, toolchain, pipeline and reverse-engineering notes |
| `orig/` | where your own copy of the exe goes (ignored by git) |
| `site/` | the source of [lb1.dev](https://lb1.dev) |

## Related projects and credits

[saga](https://github.com/opensagadev/saga) and
[saga-pc](https://github.com/opensagadev/saga-pc) decompile *LEGO Star Wars: The
Complete Saga*, which is built from the same code tree. Much of the engine code
here started from theirs, and all three share
[decomp-tools](https://github.com/opensagadev/decomp-tools).

Contributors are listed on [lb1.dev](https://lb1.dev/#credits), other sources in
[docs/credits.md](docs/credits.md).

## License and legal

The source is distributed under the [GNU GPL v3](LICENSE).

This project is not affiliated with, endorsed by or sponsored by TT Games,
Warner Bros., DC or the LEGO Group. LEGO, Batman and other names are trademarks
of their owners. No game assets or binaries are distributed; the original game
remains the property of its owners, and you need your own copy to use this
project.
