# recon

Static facts about the Steam build of LEGO® Batman™: The Videogame (PC),
gathered from the files with `pefile`, `objdump`, `strings` and Ghidra. GOG's
build is in "the GOG build".

## tl;dr

- **Target: `orig/LEGOBatman.exe`** (sha1 `ed6c37c5…`, 7.6 MB). It is what
  Steam launches, it is not DRM-wrapped, and it still has its Rich header and
  CodeView debug entry.
- **Toolchain: Visual C++ 2005 SP1 (VC8), static CRT (`/MT`), no LTCG, no
  PGO, no `/arch:SSE`.**
- `LEGOBatman.exe` was **re-linked on 2025-07-04** by TT from a tree called
  `c:\TT\legobatman1_clean\Batman_Resub2\`. Readable strings are identical to
  the 2008 build modulo path prefix; `.text` is 256 bytes larger. Same
  compiler, but the source changed a little (see "the GOG build").
- `testapp.exe` is the **original 2008-09-05 build wrapped in SteamStub v2**
  (`.bind` section, `.text` entropy 8.00). GOG ships that build unwrapped.
- The engine is TT's in-house **NuCore / "nu2api"** plus a **`gameapi`**
  layer. RTTI is mostly off; about 101 type descriptors survive.
- The macOS build has symbols, which is where the names come from
  (`tools/macnames.py`, `docs/credits.md`).

## files

| file | what |
|---|---|
| `LEGOBatman.exe` | 2025 re-link, unpacked, **target** |
| `LEGOBatmanGOG.exe` | GOG's `LEGOBatman.exe`: 2008 build, unpacked (sha1 `858365b6a2704fb6b50fe9a86e59e796caf534b1`) |
| `testapp.exe` | 2008 build, SteamStub v2 packed (sha1 `72c6d7357b0d40c3bdaee8646a53b7d694052f92`) |
| `LEGOBatmanDemo.exe` | Oct 2008 PC demo, unpacked, same toolchain, has the debug menu |
| `binkw32.dll` | RAD Bink video, dynamic import (17 functions) |
| `GameExplorerHelper.dll` | Games-for-Windows registration, irrelevant |
| `GAME.DAT`, `HERO{1,2,3}.DAT`, `VILLAIN{1,2,3}.DAT` | TT pack archives, header `BEGIN_APP_ID_STRINGMkDat V3.26END_APP_ID_STRING` (about 3.8 GB) |
| `Audio/`, `Movies/*.BIK` | text audio config, OGG streams, Bink |

Steam: app 21000, build 19129138, depots 21001 (data), 21002 (english), 21007
(the exe). Launch config: `LEGOBatman.exe` (windows), `LEGO Batman.app`
(macos). Copy the exe to `orig/`; Steam owns its directory and may update
under you, so never read it from there for matching.

## the GOG build

GOG's exe has testapp's link time (2008-09-05 10:06:53 UTC) and `.text` size,
no SteamStub, PDB `d:\Projects\batman\PC_Final\LEGOBatman.pdb` and the same
Rich header as Steam's. The data files both installs have are identical.

Compared with Steam's, operands aside:

- Of the annotated game functions all but 9 are the same bytes, moved by
  -256 to +128. The 9 have an `#ifdef LB1_GOG` in `src/`; where the 2025 build
  changed them it is mostly per-frame rates made to follow the frame time, and
  screen-size handling.
- The static CRT differs too. Steam's exe has another, apparently newer,
  `libcmt.lib`: at least 25 functions of the one `make vc8` installs are exact
  in GOG's exe and nowhere in Steam's (#566). The file I/O records, for one,
  grew from 56 to 64 bytes (`imul eax,eax,0x38` against `shl eax,6`). The CRT
  is not counted in progress.
- `__FILE__` strings start `d:\projects` instead of
  `c:\tt\legobatman1_clean\batman_resub2`. `src/` writes these paths out:
  `SOURCE_DIR` (`src/nu2api/nucore/common.h`) is the start in either build.

`tools/symbols/gog.tsv` is the address map (`tools/gog.py`).

## the demo build

`orig/LEGOBatmanDemo.exe` (sha1 `0a277aaa27e8769487d70b513a44354b5396fc09`) is
from the public demo installer
(`LEGOBatmanDemoSetup.exe`, 463 MB, sha256 `eb77fb95…`; a second copy in
circulation differs in 4 bytes near offset 407 MB).

- Linked **2008-10-09**, PDB
  `c:\Projects\Batman\PC_Release_Demo\LEGOBatmanDemo.pdb`.
- **Identical Rich header** to retail: same compiler, same 315 C++ and 183 C
  objects, built from the demo branch of the same tree. `.text` is 10 KB
  larger.
- **Not SteamStub-wrapped**, so it is the only unpacked 2008 build here.
  Comparing it with retail function by function has not been done.
- Imports `d3dx9_36` (Nov 2007 SDK) where retail uses `d3dx9_35`.
- **A debug menu is compiled in** that retail strips ("Go To Level", "FPS
  Display: %s", "Engine Timing Bars: %s", "Buy All Shop Extras" and about 90
  more). Those strings name the functions around them, which retail has
  without names.
- Demo data: `GAME.DAT`, `HERO2.DAT`, `VILLAIN3.DAT` only.

## PE facts (LEGOBatman.exe)

```
timestamp        2025-07-04 10:47:41 UTC (also in debug dir)
linker           8.0            image base 0x00400000
entry            0x0073d6d3     subsystem GUI 4.0
checksum         0x74391b (valid)
relocs           stripped       no TLS, no load config, no exports
pdb              c:\TT\legobatman1_clean\Batman_Resub2\batman\PC_Final\LEGOBatman.pdb
pdb guid/age     4085DF94-DFFE-493A-B354-9E39F6D72547 / 1
```

| section | VA | vsize | raw | notes |
|---|---|---|---|---|
| `.text`  | 0x401000 | 0x44e29e | 0x44f000 | 4.3 MB of code |
| `.rdata` | 0x850000 | 0x0e3266 | 0x0e4000 | strings, vtables, RTTI, embedded HLSL |
| `.data`  | 0x934000 | 0x20e2490 | 0x08a000 | **34 MB virtual**: big static pools (NuCore memory manager) |
| `.idata` | 0x2a17000 | 0x207e | | imports |
| `.shr`   | 0x2a1a000 | 0x104 | | shared RW section, zeroed |
| `CONST`  | 0x2a1b000 | 0x14b | | `nvapi.dll`/`nvpmapi.dll` names: NVIDIA PerfKit stub |
| `.rsrc`  | 0x2a1c000 | 0x172d70 | | GDF xml and thumbnails, two 441 KB `SPAFILE` blobs, icons, manifest |

`testapp.exe`: the same layout shifted by 0x1000 (`.rdata` is 0x800 smaller),
`.bind` at 0x278e000 (0x54000) with the entry inside it, checksum 0, Rich
header gone, pdb `d:\Projects\batman\PC_Final\LEGOBatman.pdb`
(guid `CDDBD912-8375-444F-8A8C-806BB5D14B67`).

## compiler (Rich header)

| prodid | tool | build | objs |
|---|---|---|---|
| 0x6e | `Utc1400_CPP`, VC8 C++ compiler | 50727 | 315 |
| 0x6d | `Utc1400_C`, VC8 C compiler | 50727 | 183 |
| 0x7d | `Masm800` | 50727 | 54 |
| 0x78 | `Linker800` | 50727 | 1 |
| 0x7c | `Cvtres800` | 50727 | 1 |
| 0x7b | `Implib800` | 50727 | 7 |
| 0x5d | `Implib710` (VS2003 import libs, DirectX SDK) | 4035 | 22 |
| 0x5f / 0x60 | `Utc1310_C` / `Utc1310_CPP` (VS2003-built lib objs) | 4035 | 4 / 2 |
| 0x05 | `Cvtomf600`-era objs (a VC6 lib) | 8447 | 2 |
| 0x01 | imports | | 213 |

- **No `Utc1400_LTCG_*`, no `POGO_*`**: no `/GL`, no PGO. Functions are
  compiled per translation unit.
- Build 50727 is shared by VS2005 RTM (`.42`) and SP1 (`.762`), so the header
  can't tell them apart. **Confirmed SP1 (2026-10-09):** with RTM `cl`
  14.00.50727.42 (VC++ 2005 Express RTM ISO, SHA-1
  1ae44e4eaf8c61c3a39e573fd6efd9889e940529), 49 of about 1850 SP1-matched
  functions differ and no stub improves; SP1 matches all of them. One file has
  since proved to need RTM's (`docs/toolchain.md`).
- The VS2003 and VC6 objects are library code (DirectX SDK and one small old
  lib), excluded from the count.

In the code: frame pointers are almost all omitted, functions are padded with
`int3`, `/GS` is on (`__security_cookie` at `0x9a78d0`), there are SEH and C++
EH frames, and floats are x87 (float to int goes through `_ftol2` or `fistp`).
The flags that reproduce it are in `docs/toolchain.md`.

## engine and source layout

Leaked `__FILE__` strings give the tree:

```
batman_resub2/
  nu2api/                 TT "NuCore" engine
    nucore/   nufile_gen.cpp numemblk_gen.cpp nupad_gen.cpp pc/nufile_pc.cpp
    nu3d/     nuanim_gen.cpp nucamera_gen.cpp nuinstsurfgeom_gen.cpp
              numoviegrab_gen.cpp nutexanm_gen.cpp nutimebar_gen.cpp
              nuprocesscolourfilter_gen.cpp
              pc/nugscn_dlist.cpp numtl_dlist.cpp nuqfnt_PC.cpp nustream.cpp
                 nutex_pc.cpp NuMovieGrab_PC.cpp
              Shaders/deferredFilter.hlsl
    numath/   nugraph_gen.cpp nutrig_gen.cpp
    gamelib/  listman_gen.cpp
  gameapi/                game-side framework
    ai/aisys/ AIBugPit.cpp AIBugPit.h AISupport.cpp
    cutscene/ gcutscn.cpp
    edlevel/  edspecial.cpp edspline.cpp edstring.cpp
    gamelib/  terrain.c                      <- mixed C and C++
    gui/gamemenu/apisave.c
    rtl/      rtleditor.cpp
  batman/                 (relative paths, compiled with cwd here)
    pcbatman.cpp pcapi.cpp windows.cpp d3dCore.cpp d3dCalls.cpp d3dApiCalls.cpp
    job_occlusion.cpp numem_gen.cpp pc/nusound.cpp pc/oggreader.cpp
    PC_Final/LEGOBatman.pdb
```

`*_gen.cpp` is platform-generic, `*_pc.cpp` and `pc/` are the PC backend, `nu`
is the engine, `Ed*` the editor. PS3 and PSP strings show a shared
multi-platform codebase, so expect `#ifdef` litter.

RTTI survivors (grep `.?AV`): `NuFmvStreamPCBink`, `NuSSAOFilter`,
`NuDeferredFilter`, `NuMotionFilter`, `NuSpeedBlurFilter`, `NuEdgeAAFilter`
(post-process chain), `OggReader`, `WavReader`, `ShaderManagerHLSL`,
`HLSLShaderBuilder`, `CSListLink<T>` (intrusive list template), `LevelEditor`,
`ClassEditor`, `BaseEditor`, `EdRef*`, `EdSubSystem`, `SplineObject`,
`SceneInstance`, `Placeable`, `SpecialObject`, `WorldMap`, `Fade`/`CrossFade`/
`SpinWipe`, `std::*` exceptions. The editor shipped in the retail exe.

There are only 18 `Class::Method` strings and no `__FUNCTION__`-style leaks:
the PC exe gives almost no function names.

Data formats the exe names: `.gsc` (scene), `.ghg` (model), `.an3` (anim),
`.scp` (script), `.txt` (level config), `.git`, `.ai2`, `.rtl`, `.par`,
`.ptl`, `.giz`, `.led`, `.qfn`/`.ufn` (fonts), `.cu2`, `.sfx`, `.dds`. Paths
look like `chars\%s\%s.gsc`, `%sLevels\%s\%s\%s.ai2`.

## static libraries

| lib | evidence |
|---|---|
| VC8 static CRT and C++ runtime | entry stub, `std::` RTTI, "Microsoft Visual C++ Runtime Library" |
| libvorbis 1.2.0 / libogg | `Xiph.Org libVorbis I 20070622` |
| dxerr9 | thousands of `D3DXERR_*`/`DMUS_E_*`/`XACT_*` description strings |
| NVIDIA PerfKit (nvpmapi) | `CONST` section, `NVPMQueryInterface` |
| OpenAutomate SDK | `-openautomate`, `oaInit() called more than once` |
| DirectX SDK Aug 2007 | `d3dx9_35`, `XINPUT1_3`, `dinput8`, `dsound` (ord 11 = `DirectSoundCreate8`) |

Not present: zlib, png, jpeg, lua, FMOD, Havok, PhysX, Scaleform, steam_api,
SecuROM, GFWL. The 2025 build has no Steam API.

HLSL source is embedded and compiled at run time through `D3DXCompileShader`
(`vs_1_1` to `vs_3_0`, `ps_1_1` to `ps_3_0`).

## scope numbers

Game code is two runs of `.text` (`GAME` in `tools/progress.py`):

- `0x401000` to `0x73c8fb`, up to the first CRT function;
- `0x7958e0` to `0x7a4de8`, behind the CRT, the strsafe helpers and a table of
  import thunks (`0x795440`): the editor library (`gameapi/edtools`,
  `gameapi/edlevel`). `__vsnprintf_l` at `0x7a4de8` is the first library
  function after it.

Not counted: the end of `.text` from `0x849ad0`, 171 small compiler-generated
functions (3,540 bytes) of game and library objects alike, 103 of them EH
unwind funclets, the rest static initialisers and the like.
