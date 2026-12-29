# toolchain

The matching compiler, how it runs on Linux, and how to try the game.
`docs/recon.md` has the evidence for the versions named here.

## the compiler: VC8 (Visual C++ 2005 SP1)

`cl.exe` 14.00.50727.762, `link.exe` 8.00.50727.762.

```
make vc8            # download, verify, install; needs only git
```

It produces, in `toolchain/` (gitignored; `LB1_TOOLCHAIN=/elsewhere` to move it):

```
toolchain/msvc8/      bin/ (cl, c1, c1xx, c2, link, mspdb80 ...)
                      include/ lib/ (CRT headers, libcmt/libcpmt)
                      PlatformSDK/ (Include/ Lib/: windows.h, kernel32.lib, d3d9.h ...)
toolchain/msvc8-rtm/  bin/ (the RTM compiler, for one file, below)
toolchain/dxsdk/      Include/ Lib/ (the DirectX SDK, below)
```

The script is `vc8/setup.py` in `tools/decomp-tools`, and saga-pc gets the same
compiler from it. It checks every file against `vc8/toolchain.json` there, so
two contributors hold the same bytes. Compilers are not redistributable, so the
repos hold hashes, never the files.

**One file is built with VC8 RTM** (14.00.50727.42, `RTM_SRCS` in
`tools/match.py`): `batman/pc/unk_00531ff0.cpp`, where SP1 turns a
`mov eax, 1` into `lea eax, [ebx+1]`. The exe's Rich header records build
50727 for both, so only matching tells them apart. Headers and libs are SP1's.
`tools/decomp.py c2trace` still traces SP1's `c2.dll`.

**DirectX SDK, August 2007**: the exe imports `d3dx9_35.dll`, first shipped in
that release. The build and clangd put its headers ahead of the Windows SDK's.

**Steam's C runtime** (optional): `make steam-crt` (261 MB from Microsoft, needs
`7z`). Steam's exe was linked with a later `libcmt.lib` than SP1's, which GOG's
exe has: 25 CRT functions differ, and all 25 are exact in the library of
Microsoft's update KB971090 (#566). It lands in `toolchain/msvc8-runtime/lib/`.
Only a real link of Steam's exe needs it, so nothing uses it yet and CI does
not fetch it.

## linking the exe

```
make vendor         # what make vc8 lacks: NVIDIA's nvapi.lib (440 KB, MIT), Microsoft's shader compiler (100 MB)
make exe            # link src/ into build/LEGOBatman.exe (runs make vendor)
```

`make exe` (`tools/exe.py`) links the objects of `make match` and the game's
shaders with the libraries of the toolchain. Of
`orig/` it takes only the art and text of `tools/assets.py` (mouse pointer, system
font, shader text), which can't be in this repository. It does not aim at the
original's layout. It fails while `src/` lacks a symbol or
defines one twice, and lists them all in `build/exe-link.txt`.
`build/exe-dups.txt` has every symbol that several
objects define: where inline functions or vtables of one name differ, the linker
keeps the first and says nothing.
Where two files of `src/` each have a copy of one variable of the original,
`tools/joined.py` makes them use the same one; `build/exe-joined.txt` lists the
copies.

- `tools/vendor.json` pins what `make vendor` fetches by commit and sha256, in
  the format of `vc8/toolchain.json`. It lands in `toolchain/nvapi/` and
  `toolchain/d3dx9/`.
- The shaders are HLSL in `src/nu2api/nu3d/shaders/`. `tools/shaders.py`
  compiles them with the DLL that made the game's (`d3dx9_35.dll`, which hands
  `ps_1_x` to `d3dx9_31.dll`), run by wibo through `tools/exe/hlsl.cpp`. It needs
  `7z`. Its header says how the `// GLOBAL:` line of a shader is written, and
  `tools/shaders.py check` compares the results with `orig/`.
- `tools/exe/binkw32.txt` names what the game imports from `binkw32.dll`. The
  import library is made from it; the DLL is the player's own.
- `tools/exe/nvidia.cpp` stands in for four NVIDIA functions that no public
  library has.

## flags

`CFLAGS` in `tools/match.py` is the one place: `/O2 /Oy /GS /EHsc /MT /Gd /Gy
/Z7 /D_WIN32_WINNT=0x0501` (the Windows XP API). C files have no `/EHsc`, and the libvorbis sources in `src/lib/` mostly
build with `/GS-` (same file has the list).

Five files were compiled without optimisation, `/Od` instead of `/O2`
(`UNOPTIMISED`): the occlusion job and the four stream process files in
`nu2api/nustream/`. The compiler then writes the functions in the order of the
source, each followed by the inline functions it is the first to use. `/O2` with
`#pragma optimize("", off)` gives the same bytes in another order.

## running it on Linux

**wibo** (in the devshell, static 1.3.0 release binary; nixpkgs' 0.6.14 lacks
kernel32 stubs VC8 needs). No prefix, no registry, starts instantly.
[decomp.me](https://decomp.me) runs MSVC on it too and has `msvc8.0p`, a
second opinion on a flag guess.

```
# $VC8 and $WINSDK6 are exported by the devshell
wibo $VC8/bin/cl.exe /nologo /c /O2 /Oy /GS /EHsc /MT /Gd /Gy /Z7 /D_WIN32_WINNT=0x0501 \
     /I"Z:$VC8/include" /I"Z:$WINSDK6/Include" \
     /Fo"Z:out.obj" "Z:in.cpp"
```

Guest paths are `Z:` + host path. **`/Zi` segfaults** (it spawns
`mspdbsrv.exe`, an RPC server wibo cannot host): use `/Z7`. `link.exe` links
under wibo, but `/DEBUG` crashes it there (`docs/exe-inventory.md`).

**wine** (32-bit support needed) is the fallback for anything wibo cannot do.
Use the Microsoft `msvcr80.dll.ms` there; wine implements activation contexts.

## object-level diffs

`make match` compares bytes (`docs/pipeline.md`). When an object-against-object
view helps, `objdiff` is in the devshell and the ghidra-delinker-extension
exports a function range as COFF: select it, Relocation table synthesizer,
then Export Program. `llvm-objdump -d --x86-asm-syntax=intel` reads a `.obj`;
GNU objdump cannot. reccmp is not used (there is no linked exe to give it),
only its annotation grammar.

## trying the game

`make play` runs the exe made from `src/` under wine and `tools/play.sh run` the
original (`docs/setup.md`). Under Steam the original runs with Proton, with the prefix at `steamapps/compatdata/21000`:

- `PROTON_LOG=1 %command%` writes `~/steam-<appid>.log`.
- `WINEDLLOVERRIDES="dinput8=n,b" %command%` makes Proton load a
  `dinput8.dll` next to the exe before the builtin.

`tools/hybrid.py` links `src/` into `play/game/LB1.exe`, a copy of your exe with
the bodies of matched functions erased, stubs jumped to and everything else left
as the original: a way to tell a wrong function from a wrong link.
`GAME_EXE=LB1.exe tools/play.sh run` starts it. It takes the build you have;
`LB1_VERSION=steam` or `gog` names one. GOG's is in `play/gog/`; its logs,
recordings and `--skip` keep Steam's addresses.
Each session writes `play/logs/<time>.log` (the first call of every stub and
original function, the levels, a crash with its callers) and `<time>.rec`, the
pad and mapped keys frame by frame (`--crash`, `--no-stubs`, `--skip 0x...`; see
the top of the script).

- `tools/hybrid.py --replay play/logs/x.rec` plays a session's inputs again, then
  hands you the pad. The mouse and keys the game reads directly (Esc) are not
  recorded, and nothing promises the game does the same thing twice.
- `tools/playtest.py [--secs N] [--replay REC]` does it unattended in a headless
  gamescope and says `crashed`, `hung`, `alive` or `exited early`. With no
  recording a crude autopilot starts a new game and walks around; the first
  level takes about two minutes of the 240 s it gets.
- `tools/playtest.py --replay REC --bisect` finds the stub or moved function behind a
  failure and prints its line for `tools/hybrid-skip.txt`.
- `make next PLAYED=1` lists the unmatched functions that sessions reached.

A stub that plays fine is a hint that it behaves, not a state a function can be
in: only matching bytes count.
