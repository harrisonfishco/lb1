# setup

How to get a working environment for this project on any Linux. Nothing here
assumes NixOS; the `nix develop` path is just the one where every version
below is pinned for you. Everything fetched lands inside the repo in
gitignored directories (`toolchain/`, `ghidra/`, `play/`, `build/`).

## what you need

| tool | version used here | why |
|---|---|---|
| git, GNU make, coreutils | any | repo, `make` targets, downloads, `sha1sum`/`sha256sum` |
| Python 3 + the packages in `tools/requirements.txt` | 3.14 (≥3.10) | `tools/*.py` and the git hooks |
| wibo | **1.3.0** (static release binary) | runs the Windows `cl.exe` on Linux without wine |
| LLVM: clangd, clang-format, llvm-objdump, llvm-ar | 17+ (21 here) | LSP, `make fmt` / the hook, reading COFF `.obj`/`.lib` |
| Ghidra + JDK | **12.2** + 25 | disassembly / decompilation; project in `ghidra/` |
| Ghidra extensions | ReVa 7.3.2, delinker 0.9.3, MachineLearning (bundled) | MCP for AI clients, `.obj` export, function finder |
| binutils (`objdump`, `strings`) | any | quick looks at PE files |
| objdiff | 3.8.3 | per-object diffing (optional) |
| wine (WoW64 or multilib) + winetricks + a Vulkan driver | wine 11.0 | `make play`, `tools/playtest.py` |
| gamescope | 3.17 | `tools/playtest.py` only |
| DepotDownloader | 3.4.0 (.NET 9) | optional, Steam depots |
| p7zip | any | optional, `make steam-crt` |

The compiler (VC8 SP1) and the DirectX SDK (August 2007) are not packages
anywhere: `make vc8`, which `make setup` runs too, fetches them and checks every
file against a pinned hash. See `docs/toolchain.md`.

The tools that work the same in every TT Games decompilation are in
[decomp-tools](https://github.com/opensagadev/decomp-tools), the submodule
`tools/decomp-tools`: `tools/decomp.py` lists and runs them, and is where this
game describes itself to them. Change a shared tool there, not here.

## the game

You need your own copy: Steam (app 21000) or GOG. Copy `LEGOBatman.exe` to
`orig/`, don't symlink it. Nothing else is needed: `testapp.exe` and the demo
(`docs/recon.md`) are only there to compare with.

`make verify` must pass. The sha1s in `orig/checksum.sha1` are the only
definition of "the binary"; if yours is neither, stop and find out why.
`orig/*.exe` is gitignored and no tool ever writes to it.

### GOG

Steam's exe is the reference: the annotations in `src/` and the tables in
`tools/symbols/` use its addresses. GOG's is the 2008 build (`docs/recon.md`),
which CI checks as well, and `make match`, `make new` and `tools/lb.py` work
with it too:

- With only GOG's, put it at `orig/LEGOBatman.exe` or
  `orig/LEGOBatmanGOG.exe`. The tools tell the two apart by sha1.
- With both, Steam's is `orig/LEGOBatman.exe`, GOG's `orig/LEGOBatmanGOG.exe`,
  and `VERSION=gog` (`LB1_VERSION=gog` for a script in `tools/`) picks GOG.
  Running the game goes by the installed one instead (below).

It is still Steam's address you write and pass: `tools/symbols/gog.tsv` says
where each one is in GOG's exe (`make refresh-gog` rebuilds it; needs both).
GOG is compiled with `/DLB1_GOG` into `build/gog/`. A function whose code
differs between the two has one annotation and an `#ifdef LB1_GOG` inside its
body. `make check` needs no exe; `make refresh`, `make ghidra-import` and
`make ghidra-sync` need Steam's.

To run the game, `game` (gitignored) should point at the installed game
directory, the one with `GAME.DAT`:
`ln -s ~/.local/share/Steam/steamapps/common/'Lego Batman' game`, or pass
`GAME_DIR=...`.

## path A: nix (pinned, recommended)

`nix develop` has every version in the table, pinned by `flake.lock`. Run the
commands in `CONTRIBUTING.md` section 1. For Ghidra, add:

```
make ghidra-import            # build the project in ghidra/ (see "the ghidra project")
make ghidra                   # open the GUI (see "one-time ghidra GUI setup")
```

The devshell also exports `ANALYZE_HEADLESS`/`GHIDRA_RUN` (nix wraps ghidra
in exec shims), `GHIDRA_INSTALL_DIR`/`JAVAC` (what `make ghidra` builds its
plugin with) and `LB1_TOOLCHAIN`, `VC8`, `WINSDK6`, `DXSDK`. Wine lives in a separate shell
(`nix develop .#play`, with gamescope) that `tools/play.sh` enters by itself, so nobody else downloads it.

## path B: manual

1. From your distro: git, make, python3, clang/llvm (clangd, clang-format,
   llvm-objdump, llvm-ar), lld (`lld-link`, for `make ghidra-import`),
   binutils.
2. **wibo**: `wibo-i686` from
   https://github.com/decompals/wibo/releases/tag/1.3.0 on `PATH` (any x86_64
   Linux runs it).
3. **Python**: `python3 -m venv .venv && . .venv/bin/activate && pip install -r tools/requirements.txt`.
   Keep the venv active when you commit: the hooks run Python, and without
   these modules they try `nix develop` instead.
4. **Ghidra 12.2** (https://github.com/NationalSecurityAgency/ghidra/releases)
   with JDK 25; `export GHIDRA_INSTALL_DIR=/path/to/ghidra_12.2_PUBLIC`. The
   Makefile uses `$GHIDRA_INSTALL_DIR/support/analyzeHeadless` and `ghidraRun`.
   Put that JDK's `javac` on `PATH`: `make ghidra` builds its plugin with it.
   Extensions via File > Install Extensions, then restart:
   [ReVa](https://github.com/cyberkaida/reverse-engineering-assistant/releases)
   and [delinker](https://github.com/boricj/ghidra-delinker-extension/releases)
   (the zips built for your Ghidra version), MachineLearning (already in
   `Extensions/Ghidra/`).
5. Then the commands in `CONTRIBUTING.md` section 1, minus `nix develop`, and
   `make ghidra-import`.
6. For `make play`: wine with 32-bit support (a WoW64 build, or multilib),
   winetricks, cabextract and a working Vulkan driver. `tools/playtest.py`
   also needs gamescope.
7. Optional: [objdiff](https://github.com/encounter/objdiff/releases),
   [DepotDownloader](https://github.com/SteamRE/DepotDownloader/releases).

## editor / LSP (clangd)

`compile_flags.txt` at the repo root makes clangd parse `src/` the way VC8
sees it: `clang-cl` mode, `_MSC_VER` 1400, and the VC8, DirectX SDK and
Windows SDK headers from `toolchain/`. The paths are relative, so the file is
committed and covers new files without a `compile_commands.json` or `bear`.
It needs `make vc8` first, and:

- **Nix:** use the devshell's clangd (`llvmPackages.clang-unwrapped`). The
  usual wrapped nix clangd injects host glibc/gcc headers, so `<string.h>`
  would quietly be Linux's, not VC8's. Start your editor from inside
  `nix develop`, or point it at that clangd.
- **Elsewhere:** a distro clangd works as is.
- `make vc8` adds case-alias symlinks to the headers
  (`tools/decomp-tools/vc8/casefold.py`): the SDKs ship `Windows.h`, code says `<windows.h>`.

clang is stricter than 2005 MSVC, so an occasional red squiggle in code that
`make match` accepts is expected. If you moved the toolchain with
`LB1_TOOLCHAIN`, edit the three `-imsvc` lines locally.

## playing the game: `make play`

Links `src/` into `build/LEGOBatman.exe` (`make exe`) and runs that under wine
from `play/` (a test copy: data symlinked from `game/`, its own wine prefix,
made on first use), no Steam needed. Nothing from the game is in this repo; it
only works with your own copy. `tools/play.sh run` plays the original exe.

With nix alone, in the checkout: `nix build` makes `result/bin/LEGOBatman.exe`
and `nix run` plays it; for GOG's build `nix build .#exe-gog` and
`nix run .#play-gog`. They need your exe in the nix store, for the art in it;
once: `nix-store --add-fixed sha256 orig/LEGOBatman.exe` (the file has to have
that name, GOG's too). The settings below work with `nix run` too, and
`PLAY=/path` moves its test copy. The flake input `decomp-tools` is the
submodule's version: change both together.

Steam's build and GOG's both play. The installed game says which: the build
of the exe in `GAME_DIR`, if `orig/` has that one too, else the one `orig/`
has (Steam's first). `VERSION=steam` or `VERSION=gog` asks for one. With GOG,
`play/` below is `play/gog/`.

```
make play                          # windowed 1280x720: maximize / fullscreen from the title bar
WINDOW=1600x900 make play          # another window size
FULLSCREEN=1 make play             # fullscreen, RES=1920x1080 by default
FULLSCREEN=1 RES=2560x1440 make play
```

Bring your own pieces instead of the defaults:

| setting | default | use it for |
|---|---|---|
| `WINE=/path/to/wine` | `wine` on `PATH`, else the nix `.#play` shell | a wine/Proton build you already have (`PATH=... make play` works too) |
| `WINETRICKS=...` | `winetricks` on `PATH` | only used once, to install DXVK |
| `DXVK=0` | DXVK installed into the prefix | you handle Direct3D yourself (or want wine's wined3d) |
| `D3DX9_DLL=/path/d3dx9_35.dll` | extracted from the game's `DirectX/*d3dx9_35_x86.cab` (GOG: `__redist/DirectX/`) | your own copy of Microsoft's DLL |
| `PLAY_PREFIX=/path` | `play/prefix` | an existing wine prefix |
| `GAME_DIR=/path` | `./game` | where the installed game data is |

Why each default exists:

- **DXVK** (Direct3D 9 over Vulkan): wine's OpenGL-based Direct3D could not
  reach the NVIDIA driver from a nix wine on NixOS ("failed to create d3d
  device").
- **Microsoft's `d3dx9_35.dll`**: wine's builtin cannot compile the game's
  HLSL shaders (mostly black screen). Steam installs the same DLL through its
  DirectX installer.
- **Windowed by default** uses the game's own `-Windowed` switch and writes
  `WINDOW` into its `pcconfig.txt`. **Fullscreen** runs `-Fullscreen` inside a
  wine virtual desktop of `RES`: without it the game sees no display modes
  (resolution 0x0) and falls back to a blurry 640x480.
- The registry keys Steam's install script sets are added to the prefix.

The Steam install is never written; anything you put next to
`play/game/LEGOBatman.exe` (e.g. a test DLL) stays in `play/`. All settings:
`tools/play.sh help`.

For finding which function breaks the game, `tools/hybrid.py` puts `src/` into a
copy of the original (`docs/toolchain.md`, "trying the game").

## the ghidra project

`make ghidra-import` builds it from scratch, seeded with what the repo knows
(30-60 min): every function start, name, prototype, struct and global type in
`src/`, the exact size of every matched function, Function ID over the
statically linked CRT, and the Mac and saga-pc names for the rest (`_hint` on
weak ones). It needs VC8, the DirectX SDK and `orig/LEGOBatman.exe`.

`make ghidra-sync` applies the same to the existing project; run it after a
pull. It also writes `build/ghidra-c/<addr>.c`, Ghidra's pseudo-C of every
unmatched function, which `make brief` points to. Names you give in the GUI
survive a sync, except on functions and globals `src/` names.

`EXE=orig/LEGOBatmanDemo.exe make ghidra-import` only imports the demo, as a
second program.

Never open the GUI while `make ghidra-import`, `make ghidra-sync` or
`make fid*` runs: headless holds the project lock.

### what is matched, in Ghidra

`make ghidra` also shows what `src/` matches, through a plugin it builds from
`tools/decomp-tools/annotated/ghidra/plugin/` into `build/`. There is nothing to configure, and the
project is not changed. A bare `ghidra` does not load it. It compiles `src/`
first, so it takes longer and needs VC8. On nix, enter `nix develop` again if
your shell is from before the plugin.

Quick start: `make ghidra`, open `LEGOBatman.exe`, click anywhere. The listing
is coloured and the **LB1 Source** panel on the right is about what you clicked.

| colour | meaning |
| --- | --- |
| green | matched |
| amber | stub |
| red | not matched |
| blue | static library or compiler-generated code |
| purple | written by the linker |

A function is green when `src/` marks it `// FUNCTION:`; `make match` judges
that, not the view. Data is green when the objects built from `src/` hold the
exe's bytes at that address.

| to | do |
| --- | --- |
| see status, size and file of an address, and its code in `src/` | click it; the panel reads the file again at every move |
| see which functions use a piece of data | click the data, then a name under "used by" |
| go to something the shown code names | double-click the name |
| find work | click something of the kind you want (a function, a string, ...), then the panel's down arrow: the next one that is a stub or not matched |
| see your edits or a pull | the panel's refresh button: compiles `src/` again and warns about files that don't compile |
| see the whole exe at once | the ▾ menu in the listing's title bar, "Show LB1 status"; hover for the kind, click to jump |
| change a colour | in the project window, Edit > Theme > Configure: the `color.decomp.*` entries |

A global that `src/` only declares `extern` is red even with a `// GLOBAL`
comment: nothing built from `src/` holds its bytes.

## one-time ghidra GUI setup

Extensions installed ≠ plugins enabled. After the first `make ghidra`:

- Project window: File > Configure > plug icon ("Configure All Plugins") >
  tick **ReVa Application Plugin**.
- Open the program (CodeBrowser): File > Configure > Configure All Plugins >
  tick **ReVa Plugin** and, under Experimental,
  **RelocationTableSynthesizedPlugin** (delinker). File > Save Tool.
- ReVa listens on `localhost:8080`. `.mcp.json` points an MCP client at it;
  it only connects while the GUI is open.
- Repo scripts: Window > Script Manager > Manage Script Directories > add
  `<repo>/tools/decomp-tools/annotated/ghidra`.
- Missed-function recovery: Window > **Random Forest Function Finder**, then
  `make fid-apply` to re-count.

## reference source

Optional: the decompilations of The Complete Saga for PC and for Android, both
GPL-3.0. Matching and CI don't need them. Clone them into `ref/`, which git
ignores, or point `SAGA_PC` and `SAGA` at clones you already have:

```
git clone https://github.com/opensagadev/saga-pc ref/saga-pc
git clone https://github.com/opensagadev/saga ref/saga
```

With them `tools/decomp.py saga NAME|0xADDR` prints their body for a function,
and `make new` pastes it for you. Copy, never symlink: our version has to
diverge for VC8 and the 2008 layouts.

Third-party code statically linked into the game, for matching it from its
real source (the exe says `Xiph.Org libVorbis I 20070622`):

```
cd ref
curl -LO https://downloads.xiph.org/releases/vorbis/libvorbis-1.2.0.tar.gz  # sha256 6eb7040048e35448fe224fa3fd993eb4e49a905c57893886082f1674d43b0e73
curl -LO https://downloads.xiph.org/releases/ogg/libogg-1.1.3.tar.gz        # sha256 bae29e79fbc50bbedf1235852094b71c8c910a1ef0cd42fe4163b7b545630b65
tar xzf libvorbis-1.2.0.tar.gz && tar xzf libogg-1.1.3.tar.gz
```

