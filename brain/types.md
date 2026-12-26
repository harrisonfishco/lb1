# shared types and prototypes

One definition per type and one prototype per function is the goal (#55).
`src/` is not there yet. `tools/decomp.py protos` lists names declared with more than
one prototype (`--engine`: only the engine).

## replacing a partial view

A type with several different bodies is a set of partial views, not a copy.

- [confirmed] Replace the view with an `#include` of the full header, then run
  `tools/match.py <file>` on each file. The compile errors name what the view
  had that the header lacks. Copies of one `nufpar_s` differed only by padding
  style, `name` for `file_name` and `jump`/`jump_ctx` (an anonymous union fixes
  both).
- [confirmed] Put the `#include` where the old definition stood: several files
  define types between their includes, and the header must not move past its
  first use.
- [confirmed] `WORLDINFO_s`: `batman/worldinfo_unk.h` is the widest, but other
  files' views name fields at offsets it pads over (`doors` 0x47a8, `level_sfx`
  0x4824, `part_debris_sys` 0x13c, `loaded` 0x114, `rooms_visible` 0x29d5) and
  type 0x140 differently. Folding means adding those fields first.
  `area_unk.cpp` and `gamepads_unk.cpp` also redefine `PART_s` and
  `GameObject_s`, which collide with `gameobject_unk.h` (C2011).
- [confirmed] `debris_info_s.page` is `u8` in `numusic/debris_types.h`;
  `LookupDebrisEffectPageIgnore` (0x55fc00) casts it `(i8)` for the `movsx`.

- [confirmed] One definition each: `nuvec_s`, `nufpar_s`, `nuhspecial_s`,
  `LEVELDATA_s`, `numtl_s`. Full match after each.
- [confirmed] `LEVELDATA_s.max_ter_platforms`/`max_ter_groups` are `u16`:
  `LoadTerrainFile` zero-extends them.
- [confirmed] Calling `LEVELDATA_s.fns[n]` through another signature needs the
  cast pointer in a local first (`terrain_unk.cpp`); a direct call of the cast
  expression does not match.
- [confirmed] A view that looks in conflict may only have two names swapped:
  two `numtl_s` views had `alpha_mode`/`filter_mode` at each other's bits.
- [confirmed] Local three-float and `f32 m[16]` structs are `nuvec_s`/`numtx_s`:
  renaming them and writing `m[12]` as `m30` changes no byte. Do not add an
  `f32 m[16]` union to `numtx_s`: the union alone changes the scheduling of
  `Grabber_Configure` (0x00600e90). Views used by claimed functions were left.
- [open] Views of the material under other names remain: `MtlColourView`,
  `UnkAnimMtl`, `Unk_00727b10_Mtl`, `MtlPoolEntry` (`numtl_unk.cpp`) and
  `QFntLoadMtl` (`unk_00734e80.cpp`). `MtlColourView` is part of
  `NuMtlSetShaderDesc`'s mangled name, so its callers change with it.

## what keeps prototypes apart

- [confirmed] Linkage is part of the bytes. VC8 `/EHsc` assumes `extern "C"`
  functions don't throw, so a C++-linkage `NuThreadCriticalSectionBegin` adds an
  EH frame to `OggReader::OggReader` (0x0053ab50) that the original lacks.
- [confirmed] Some names have one prototype per struct view (`NuMtlUpdate`,
  `NuFPar*`, `NuSpecial*`): each TU defines only the fields it reads, and they
  are overloads. Move the structs first.
- [confirmed] The nuvec/numtx functions are declared in
  `numath/nuvec_api.h`/`numtx_api.h`, not beside the types: adding them to
  `nuvec.h`/`numtx.h` changes `FUN_006fb1e0` (0x006fb1e0), whose TU calls none
  of them. `Grabber_Configure` (0x00600e90) keeps its own declarations; it
  differs with either header.
- [confirmed] `__fastcall` statics and the header-static inline copies are not
  external declarations. `.c` files keep their own declarations (headers hold
  C++ linkage).
- [confirmed] One shared prototype can turn a `STUB` into a match:
  `Grabber_Configure` and `HandleStillRender` did when their files got them.
- [confirmed] `bolts_unk.cpp` redeclares `NuMemCpy` with `throw()` on top of
  `numem.h`; without it `Bolt_HitGameObject` (0x005eae50) differs.
- [open] What still disagrees is mostly pointer types: each TU passes its own
  view (`NuMtl*`, `NuList*`, `NuGScn*`, `NuTexture*`, `NuTime*`, `AnimPlaying`,
  `AnimListFrame`), so one prototype needs a shared type or casts at every call.
- [open] `qrand` has two definitions, `numath/nuvec_unk.cpp` (0x68b5b0) and
  `gameapi/utilities_unk.cpp` (0x5ae160); `numath/nurand.h` follows the first.
