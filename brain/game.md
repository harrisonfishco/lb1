# the game

LEGO Batman: The Videogame (2008, Traveller's Tales), PC. Details and
evidence: `docs/recon.md`.

## the code

- [confirmed] Three layers, from leaked `__FILE__` paths:
  - `nu2api/` is TT's engine ("NuCore"): `nucore` files and memory, `nu3d`
    rendering, `numath`, `gamelib`.
  - `gameapi/` is the game framework shared across TT's LEGO games: AI
    scripts, cutscenes, the editor, terrain, menus.
  - `batman/` is this game.
- [confirmed] File naming: `*_gen.cpp` is platform-generic, `*_pc.cpp` or
  `pc/` is the PC backend, `nu*` is engine, `Ed*` is the editor (which shipped
  in the retail exe).
- [confirmed] Mixed C and C++ (`terrain.c` next to `.cpp`); C functions need
  `extern "C"` in C++ headers. RTTI is off in most files, so classes come
  from vtables and constructors, not type info.
- [confirmed] Source files are laid out in link order. A `.cpp` is one
  contiguous run of the exe, so a function's neighbours tell you its file
  (`make brief` says which; `tools/decomp.py linkmap` brackets it between two known
  files).
- [confirmed] Static libraries matched from their own sources: libvorbis
  1.2.0, libogg 1.1.3. [likely] The VC8 CRT, dxerr9, NVIDIA PerfKit and
  OpenAutomate are library code, not counted in progress.

## where it comes from

- [likely] LEGO Star Wars: The Complete Saga, LEGO Indiana Jones and LEGO
  Batman share one codebase; TCS even contains half of Batman's code (per a
  [saga](https://github.com/opensagadev/saga) contributor).
- saga decompiles TCS for Android. Its bodies are a starting
  point, not an answer: different compiler, different options, sometimes a
  different version of the function. Names and types carry over best.
- [confirmed] [saga-pc](https://github.com/opensagadev/saga-pc) decompiles TCS
  for PC (GOG) with our compiler and flags
  (VC8 SP1 14.00.50727.762, `/O2 /Gy /GS /MT`). A function
  that's exact there is VC8 source for this engine. When its size there equals
  ours it is usually a drop-in, give or take names and struct changes. TCS PC
  even carries Batman's PC layer (`pcbatman.cpp`, `PcbatmanNuError` at its
  0x401000). Look there before writing anything from scratch; `make brief`
  does it for you with a [clone in `ref/`](../docs/setup.md#reference-source).
- [confirmed] Names come from the Mac build's symbols, paired by
  similarity. `make brief` says how each pairing was made; weak methods can
  be wrong, so check that the code agrees with the name.

## the binary

- [confirmed] `LEGOBatman.exe` is a 2025 re-link of the 2008 code with the
  same compiler (VC8 SP1, `/O2`-style, x87 floats, static CRT; one file of
  ours needs VC8 RTM, see the
  [compiler notes](https://github.com/opensagadev/decomp-tools/blob/main/notes/spots/third-party-and-flags.md)). The 2008
  PC demo (`LEGOBatmanDemo.exe`) has the same Rich header and a debug menu
  whose strings name functions that retail has unnamed.
- [confirmed] Calls go through incremental-link `jmp` thunks at
  0x401005-0x402996; vtables and callback tables point at thunks, not
  functions. They predate the 2025 re-link: the 2008 GOG exe has the same
  1,309 at the same address (#341).
- [confirmed] Jump tables sit in `.text` right after their function, and
  `catch` blocks are separate small functions that are not 16-aligned. Tools
  (ghidra included) miss starts around both; see the notes on
  [tooling](https://github.com/opensagadev/decomp-tools/blob/main/notes/spots/tooling.md).
- [confirmed] Every game function except those `catch` blocks starts
  16-aligned, padded with `int3`.

## files and types worked out

- [confirmed] **Which addresses are one file**: 0x6a19a0..0x6b3370 (aiscript,
  aistate, start of AIBugPit), 0x6ac0d0..0x6bbf62 (formation), 0x6d24b0 or
  earlier..0x6e1b86 (nufile, nufpar, implode, nufilepak, nuqt, nurdp, nuheap and
  the pad code, our `src/nu2api/nucore/nupad_gen.cpp`; the last function is
  NuFileSmallFileManager::Init at 0x6e1b40). numem is a file of its own from
  0x6e1b90 (own empty debug statics there and at 0x6e1bb0). 0x6d5320 inlines
  NuTimeSub, so it shares a file with nutime.
- [guess] `nufile_pc.cpp`, `nufile_ps_unk.cpp` and probably `nutime_pc.cpp` are
  one file: getpointer and NuThreadCriticalSectionBegin inline into NuPSFileOpen.
- [confirmed] The OpenAutomate SDK 0.5.0.7 is at 0x533490..0x533be6
  (`src/batman/pc/openautomate_unk.cpp`).
- [confirmed] nuapi (0xadf648, 0xf4 bytes) is one `NUAPI` struct
  (`nu2api/nucore/nuapi_unk.h`); its layout differs from saga's (`time` 0x28,
  `time2` 0x38, `frame_count` 0x44, `NUWIND *` 0x84).
- [confirmed] GetNamedGameObject 0x44c930 is global (the Mac says static): the
  0x45xxxx actions call it, the 0x467f50+ actions inline a copy
  (`GetNamedGameObjectInl`).
- [confirmed] AIPATHINFO is 0x1c, not saga's 0x18 (`u32 unk_0x18` at the end; the
  Mac AISysGetPathPos2 copies 7 dwords). `AISCRIPTPROCESS_s` has saga's names at
  Batman's offsets (`action_timer` 0xa0, area 0xa4, `locator` 0xa8, `locator_set`
  0xac, `creature_set` 0xb4). Use the fields, not `(u8 *)p + 0xa0` casts.
- [confirmed] `GIZMOFNS` (`src/gameapi/gizmo_unk.h`) has one slot more than TCS,
  `pre_load_fn` at 0x64: don't copy saga's (#59).
