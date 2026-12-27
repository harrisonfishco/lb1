# what a linked, byte-identical exe still lacks

Goal: one `make` compiles `src/`, links it with Microsoft's `link.exe` (no bytes
of the original pasted into code), and the result has the SHA-1 of
`orig/LEGOBatman.exe`. This is an inventory at `1e6d078f` (byte counts updated
for 0x00532160, matched since), plus trial links with
the missing names stubbed (section 5). No working exe was linked.
Steam's exe unless said otherwise. Tags as in [`brain/`](../brain/README.md).

## 1. can it be done with no copyrighted content in the repo

**Yes for the data and media, if they are extracted from the user's exe rather
than transcribed** `[likely]`: no link with extracted data has been tried. Three
limits:

- `src/` already holds text from the game: 6,143 string literals in 207 files
  (`src/lib` not counted), and shader source in 6 files under
  `src/nu2api/nu3d/`. `[confirmed]`
- The decompiled code is itself derived from TT's binary. `[confirmed]`
- Code that no downloadable library provides byte for byte cannot be extracted
  (that would paste bytes into code). It has to come from the right library or
  be decompiled; the hand-written NVIDIA asm can only come from a library.
  `[open]`

No legal conclusions are drawn here.

| class | bytes | produced today | how a build obtains it | what the repo holds |
|---|---:|---:|---|---|
| decompiled code (incl. libvorbis, libogg) | 3,097,208 | 3,087,124 | compiled from `src/` | the source (already) |
| SDK libraries, code | 365,910 | 0 | `make vc8` and, for Steam, `make steam-crt` (section 2), then the link | nothing |
| SDK libraries, data | 366,136 | 0 | same | nothing |
| unattributed code in the library ranges | 2,563 | 0 | 1,276 B: import thunks, from the link; 1,287 B: unknown (section 2) | nothing if a library turns up, else source |
| NVIDIA code in the game ranges, and `CONST` | 1,543 | 0 | `make vendor`: NVIDIA's public `nvapi.lib`, a later one, so not these bytes; `tools/exe/nvidia.cpp` for what it lacks | a source file for four functions |
| media resources: icons, GDF, two SPAFILE blobs | 1,516,106 | 0 | extracted from the user's exe into a gitignored `.res` | a `.rc` or an extractor |
| version and manifest resources | 1,386 | 0 | same `.res`, or written by hand | a `.rc` or nothing |
| game data: strings, vtables, tables, shaders | 1,126,156 | 116,951 | see below | see below |
| `.shr` section | 260 | 0 | `[open]` (owner unknown) | `[open]` |
| linker and compiler output: headers, thunks, padding, `.idata`, EH tables, debug directory, resource directory, checksum | 1,083,948 | 2,932 | produced by the compile and link | nothing |
| runtime game files (`*.DAT`, `Audio/`, `Movies/`, `binkw32.dll`) | 0 | 0 | not inputs to the exe | nothing |
| **file** | **7,561,216** | **3,207,007** | | |

Linker and compiler output includes the 671,163 B int3 gap from `0x7a5d15` and
6,297 B of `.text$x`.

The choice for game data (1,126,156 B of initialised data, plus `.shr`):

| choice | bytes in the repo | what it takes |
|---|---:|---|
| transcribe into `src/` (decided) | all 1,126,156; 116,951 are there now | TT's content in the repo |
| extract at build time into gitignored objects | 0 new; the 116,951 and the literals above would have to leave | an extractor that emits COFF objects with the names `src/` refers to; still a real `link.exe` link |

| game data by kind | `.rdata` | `.data` |
|---|---:|---:|
| strings | 287,963 | 8,024 |
| vtables and function pointers | 83,760 | 16,651 |
| other constants and tables | 193,762 | 535,996 |

Vtables are emitted by the compiler from class declarations, so part of that row
is neither transcribed nor extracted. `[likely]`

`.bss` (33.9 MB) takes no room in the file and has no content: the repo only
needs each global's definition, with its size.

## 2. libraries

A library body is matched where its bytes, relocations masked, equal the exe's.
Data counts where matched code refers to it inside the same member, so it is a
lower bound.

| library | code | `.rdata` + `.data` |
|---|---:|---:|
| `DxErr9.lib` | 169,880 | 313,047 |
| `libcmt.lib` (Steam's, below) | 188,477 | 52,929 |
| `dinput.lib` | 6,896 | 0 |
| `libcpmt.lib` | 657 | 727 |

Searched: `libcmt.lib`, `libcpmt.lib` and every `.lib` of the DirectX and Windows
SDKs; no other has a matching body. `MAPI.Lib` is not an `ar` archive and was
skipped.

### Steam's CRT is newer than the toolchain's

With the toolchain's `libcmt.lib` (dated 2006-12-02), 25 functions are near but
not exact in Steam's exe; one visible cause is a 64 B `ioinfo` behind
`__pioinfo` against our 56 B. Two VS2005 SP1 security updates on
download.microsoft.com carry a later one:

| `libcmt.lib` | the 25 exact in Steam | in GOG |
|---|---:|---:|
| toolchain, 8.0.50727.762 | 0 | 25 |
| KB971090 (2009), 8.0.50727.4053 | 25 | 0 |
| KB2538218 / MS11-025 (2011), 8.0.50727.6195 | 25 | 0 |

- `[confirmed]` So a GOG link needs the toolchain's library and a Steam link one
  of the updates'. The compiler is not in question: game code matches with
  SP1's, except `src/batman/pc/unk_00531ff0.cpp`, which needs VC8 RTM's
  (14.00.50727.42).
- `[confirmed]` The two updates' `libcmt.lib` (and `libcpmt.lib`) have the same
  members in the same order and differ only in `.debug$T`, type info that goes
  to the PDB. Either should give the same exe bytes. `[likely]`
- `[likely]` Neither update has a compiler or linker: no file in them is named
  like one.
- `[confirmed]` The Rich header cannot tell the libraries apart (build 50727 for
  all).

The library sits in the `.msp` inside the update's `.exe`:
`7z x` twice, then `cabextract` of
`FL_libcmt_lib_____X86.3643236F_FC70_11D3_A536_0090278A1BB8`.
`make steam-crt` does this for KB971090.

| update | size | SHA-1 of the download | SHA-1 of its x86 `libcmt.lib` |
|---|---:|---|---|
| [KB971090](https://www.microsoft.com/en-us/download/details.aspx?id=25287) | 261,194,672 | `06ce8e5ae2f57f68840eaf73524c599f40785bc1` | `869e1bcadafd769840bb79afef2c64fd1d494bef` |
| [KB2538218](https://www.microsoft.com/en-us/download/details.aspx?id=26401) v2 | 261,968,792 | `d874f4578250bf9220d131d6996258f089e64415` | `8dc2c32972246285f9c42429e9aa3e3935d64e8d` |

### still unattributed

With Steam's library 2,563 B are left, none near a library body.

- Import thunks (`jmp` through `.idata`), which the linker takes from the import
  libraries: `76a140` 84, `79392c` 24, `795440` 1,168. `[confirmed]`
- 1,287 B unknown, most of it between `libcmt.lib` members `[likely]` CRT. Runs
  of 16+ bytes, `address bytes`: `73c8fb` 142, `73d448` 69, `73e18f` 21,
  `73eca0` 76, `740593` 25, `740d94` 28, `741fff` 25, `744cf6` 36, `74522b` 16,
  `74c703` 36, `74c856` 23, `755adc` 21, `756ce3` 80, `756d45` 114,
  `756f0f` 122, `757032` 17, `7570fd` 31, `75be92` 16, `75cd69` 39,
  `768023` 60. None points at a string that names a vendor.

In `.text$x` (from `0x849ad0`) 6,297 B are in no library: unwind code the
compiler emits for the game's own objects. `[likely]`

### NVIDIA and other vendors

- `CONST` (331 B) holds `nvapi.dll`, `nvapi_QueryInterface`, `nvpmapi.dll` and
  `NVPMQueryInterface`. `[confirmed]`
- Two nvapi functions (`0x53249a`, `0x532846`, 240 B, plus 972 B of `jmp` stubs
  after them) are hand-written asm that
  fill a function table, in two copies. `[confirmed]` C cannot produce them.
- The first copy is an old `nvapi.lib`. NVIDIA publishes a current one under MIT
  (https://github.com/NVIDIA/nvapi), and `make vendor` fetches it. It has all
  the documented functions the game calls, but not these bytes, and not three
  undocumented ones (`0x53267c`, `0x532682`, `0x532688`, about SLI). `[confirmed]`
- The second copy is of PerfKit's nvpmapi, a profiler; the game calls one
  function of it (`0x5328b6`). `[confirmed]` `make exe` has
  `tools/exe/nvidia.cpp` in place of these four.
- The OpenAutomate client glue is already decompiled in
  `src/batman/pc/openautomate_unk.cpp`.
- Bink is only an import of `binkw32.dll`.
- The Rich header lists 6 compiled objects from VC7.1 (build 4035): library
  code, per [`recon.md`](recon.md).

## 3. symbols

Every external symbol the compiled objects refer to (string and float literals
aside). `spelled`: something of ours is at that address under another name or
signature, so a link fails.

Functions:

| status | batman | gameapi | nu2api | lib | total |
|---|---:|---:|---:|---:|---:|
| ours | 2,619 | 1,694 | 948 | 138 | 5,399 |
| library | 49 | 8 | 28 | 17 | 102 |
| spelled | 1,213 | 692 | 407 | 0 | 2,312 |
| undefined, address known | 24 | 8 | 12 | 0 | 44 |
| undefined, address unknown | 199 | 146 | 133 | 0 | 478 |

Data:

| status | batman | gameapi | nu2api | lib | total |
|---|---:|---:|---:|---:|---:|
| ours | 140 | 584 | 356 | 10 | 1,090 |
| library | 73 | 0 | 36 | 0 | 109 |
| spelled | 147 | 97 | 47 | 4 | 295 |
| undefined, address known | 4,160 | 1,974 | 1,631 | 1 | 7,766 |
| undefined, address unknown | 0 | 0 | 1 | 0 | 1 |

The tree is that of the first file that refers to the symbol.

## 4. data

| section | area | size | from `src/` | from SDK libs | remaining |
|---|---|---:|---:|---:|---:|
| `.rdata` | strings | 418,462 | 41,917 | 130,499 | 246,046 |
| `.rdata` | vtables, function pointers | 264,306 | 4,218 | 180,546 | 79,542 |
| `.rdata` | EH tables | 3,183 | 2,932 | 237 | 14 |
| `.rdata` | debug directory | 408 | 0 | 0 | 408 |
| `.rdata` | other | 244,047 | 9,311 | 50,285 | 184,451 |
| `.rdata` | padding | 3,482 | 0 | 0 | 3,482 |
| `.data` | strings | 8,933 | 117 | 909 | 7,907 |
| `.data` | function pointers | 17,037 | 96 | 386 | 16,555 |
| `.data` | EH | 34 | 0 | 26 | 8 |
| `.data` | other | 539,244 | 61,292 | 3,248 | 474,704 |
| `.bss` | all | 33,916,048 | 234,542 | 2,728 | 33,678,778 |

Shader source (strings with `float4`, `sampler`, `ps_` or `vs_`): 3,911 B of
`.rdata`, 1,527 B not yet produced. A lower bound: a shader line with none of
those words is not counted.

## 5. what stands between this and a matching link

In order.

1. ~~`link.exe` 8.00 under wibo or wine is untested.~~ It runs. `[confirmed]`
   - wibo: `/INCREMENTAL` and `/INCREMENTAL:NO` link, small exes run. `/DEBUG`
     crashes it.
   - wine 11.0 (`wineWow64Packages.minimal`, Microsoft's `msvcr80.dll` beside
     `link.exe`): `/INCREMENTAL /DEBUG` with a PDB links and the exe runs. The
     original has a debug directory, so the final link needs wine.
2. **Reproducing the incremental layout.** The mechanism is confirmed, and so is
   what our objects lack: the original's `static`s and function order.
   - 1,309 `jmp` thunks at `0x401005..0x402996`, targets
     `0x404420..0x51c580`. `[confirmed]`
   - int3 is 20.3% of `.text` below `0x540000`, 3.9% from there to `0x73c8fb`;
     a 671,163 B int3 gap from `0x7a5d15`. `[confirmed]`
   - Reading: `batman/*.obj` were linked directly with `/INCREMENTAL`,
     `gameapi` and `nu2api` as static libs. `[likely]` A small link of that shape
     gives the same picture: thunks from `0x401005` to the direct objects only,
     extra int3 only between their functions, a long int3 gap at the end, a
     separate `.idata`. `[confirmed]`
   - All 350 objects of `src/`, split at `0x51c580` that way and with 10,871
     missing names stubbed, link without an error in seconds. Of neighbouring
     annotated functions of one file in the direct part, 1,556 of 2,094 pairs
     (74%) are exactly as far apart as in the exe; with `/INCREMENTAL:NO` 595 of
     2,779 (21%). So the linker's padding is the original's. `[confirmed]`
   - That link makes 2,571 thunks, not 1,309. `link.exe` gives one to every
     external function of a directly linked object and none to a `static` one, so
     the exe says which functions were `static`. 984 of our external functions
     below `0x51c5a0` are `static` there, 2 the other way round (`0x415f80`,
     `0x415fb0`), 1,830 agree. Another 231 thunks are inline copies and
     stand-ins with no address in `src/`. With the exe's linkage patched into
     copies of the objects: 1,263 thunks. `[confirmed]`
   - 688 functions of the direct part come out of their object in another place
     than in the exe `[confirmed]`:
     - 563 are out of address order in our `.cpp`;
     - 90 are copies of header helpers. The exe has them in one fixed order,
       `NuFabs NuFdiv NuFsign NuASin NuSinApprox NuCosApprox NuVec4Copy
       NuVec4Set NuVecAddInline NuVecSubInline NuVecScaleInline NuVecMagInline
       NuMtxCopyInline`; our headers define them in another;
     - 26 are moved by `cl`, which holds a function back to the end of the file
       when it calls a template or a function defined further down
       (`tools/decomp-tools/notes/spots/inlining-and-tu.md`);
     - 9 come out in source order; only the header copies around them are
       elsewhere.
   - With the exe's order patched in instead (our linkage kept) and the functions
     the exe lacks taken out, 2,177 of 2,274 pairs (96%) are spaced exactly as in
     the exe. With linkage and order both patched, 1,172 of 1,198 (98%) are;
     1,615 functions are then not in the map and cannot be compared. Nothing
     about the linker is left to find there; the rest is in `src/`. `[confirmed]`
   - The last padded stretch ends at `0x51c580`. 69 files of `src/batman/` lie
     below it, 4 on both sides, 41 wholly above. Those 41 are either filed in
     the wrong tree or the reading is incomplete. `[open]`
3. **One name and prototype per symbol** (#35, #55): 2,312 functions and 295
   data symbols are `spelled`.
4. **Definitions.** 7,767 data symbols and 522 functions are undefined (478 of
   the functions with no known address); 1,009,205 B of game data (of 1,126,156).
5. **One `.cpp` per original translation unit, in link order** (#12).
   `LAYOUT_EXEMPT` lists 44 files that interleave with others, holding 3,349
   annotated functions. The Rich header fixes the object counts the link must
   reproduce, libraries included: 315 VC8 C++, 183 VC8 C, 54 MASM, 6 VC7.1.
   Two signs of a wrong file boundary: a `static` function called from another
   of our files (12 pairs of files), and header helpers out of the fixed order
   above (18 files, each likely two originals).
6. **Vendor code.** The old `nvapi.lib` and nvpmapi (1,212 B): the public
   `nvapi.lib` links in their place, but has other bytes. 1,287 B are unknown.
   Steam's `libcmt.lib` comes from `make steam-crt`; no link uses it yet.
7. **`.res` from the user's exe**: 34 resources, 1,517,492 B.
8. **Post-link stamp**: TimeDateStamp, PDB path and GUID, checksum.

## 6. GOG

PE level, plus the CRT check of section 2; GOG's data coverage is in
`tools/symbols/link-gog.tsv` (`tools/decomp.py linkstat`). Both exes: linker 8.0, no overlay,
no certificate, no `.reloc`, valid checksum. GOG's (2008) is linked against the
toolchain's CRT, Steam's (2025) against a later one; both libraries are
available, so the CRT is no reason to prefer either as the target.

| | Steam | GOG |
|---|---:|---:|
| file | 7,561,216 | 7,557,120 |
| `.text` virtual / raw | 4,514,462 / 4,517,888 | 4,514,206 / 4,517,888 |
| `.rdata` | 930,406 / 933,888 | 928,350 / 929,792 |
| `.data` | 34,481,296 / 565,248 | 34,481,296 / 565,248 |
| `.idata` | 8,318 / 12,288 | 8,318 / 12,288 |
| `.shr` | 260 / 4,096 | 260 / 4,096 |
| `CONST` | 331 / 4,096 | 331 / 4,096 |
| `.rsrc` | 1,518,960 / 1,519,616 | 1,519,212 / 1,519,616 |

`.rsrc` has 34 leaves in each; 27 are identical. The 7 that differ are the GDF
XML, one per language, each 36 B longer in GOG's.
