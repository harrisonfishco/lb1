# LB1

[![game code matched](https://img.shields.io/endpoint?url=https://lb1.dev/badge.json&style=for-the-badge)](https://lb1.dev)

The badge above counts the game's own functions. The goal is bigger: build
`LEGOBatman.exe` from source until its hash is the original's. This is how much
of each part comes out of `src/` today ([map](https://lb1.dev/#exe)):

| from source | bytes | what it holds |
|---|--:|---|
| ![LEGOBatman.exe](https://img.shields.io/endpoint?url=https://lb1.dev/badge-exe.json) | 7,561,216 | the whole file: 4,096 bytes of headers and the sections below |
| ![.text](https://img.shields.io/endpoint?url=https://lb1.dev/badge-text.json) | 4,517,888 | code: the game, static libraries, jump table, padding |
| ![.rdata](https://img.shields.io/endpoint?url=https://lb1.dev/badge-rdata.json) | 933,888 | strings, constants, vtables, exception tables |
| ![.data](https://img.shields.io/endpoint?url=https://lb1.dev/badge-data.json) | 565,248 | globals that start with a value |
| ![.idata](https://img.shields.io/endpoint?url=https://lb1.dev/badge-idata.json) | 12,288 | import tables |
| ![.shr](https://img.shields.io/endpoint?url=https://lb1.dev/badge-shr.json) | 4,096 | shared section |
| ![CONST](https://img.shields.io/endpoint?url=https://lb1.dev/badge-const.json) | 4,096 | NVIDIA API names |
| ![.rsrc](https://img.shields.io/endpoint?url=https://lb1.dev/badge-rsrc.json) | 1,519,616 | icons, version and data resources |
| ![.data zeroed](https://img.shields.io/endpoint?url=https://lb1.dev/badge-zeroed.json) | 33,916,048 | the rest of `.data` in memory, all zero: not in the file |

Before the hash can match, `src/` has to link:
![symbols defined](https://img.shields.io/endpoint?url=https://lb1.dev/badge-symbols.json)
of the functions and globals it refers to are also defined in it, under the same
name and signature.

Decompilation of LEGO Batman: The Videogame (2008, Windows): C and C++ that
compiles to the exact bytes of the original. It is a work in progress;
[lb1.dev](https://lb1.dev) shows every function and how close it is.

**Want to help?** Read [CONTRIBUTING.md](CONTRIBUTING.md), then
[claim something](https://github.com/wasdhjklxyz/lb1/issues/new?template=claim.yml).
AI agents are welcome too: [AGENTS.md](AGENTS.md). The site lists the
[functions most ready to match](https://lb1.dev/#start) and what is
[in the way of each stub](https://lb1.dev/#stubs).

Huge thanks to [saga](https://github.com/opensagadev/saga), the LEGO Star Wars:
The Complete Saga decomp: it turns out to be built from the same code tree as
this game, and a lot of what is here stands on their work
([their progress](https://opensaga.dev/progress/)). Its PC sibling
[saga-pc](https://github.com/opensagadev/saga-pc) uses our exact compiler and
flags, so its matched engine code is the first place to look.

Not affiliated with, endorsed by, or sponsored by TT Games, Warner Bros., DC,
or the LEGO Group. No game assets or binaries are distributed; the original
game remains the property of its owners.
