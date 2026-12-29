// gameapi/supercarry_unk.h: the super-carry object.

#pragma once

#include "../nu2api/nu2api_types.h"
#include "../nu2api/numath/nuvec.h"

// The carried object's view of the +0x9bc pointer.
struct SUPERCARRYOBJ_s {
  u32 pad0[0x58 / 4];
  nuvec_s pos; // 0x58
  u32 pad64[(0xa0 - 0x64) / 4];
  u32 flags; // 0xa0
  u32 pada4[(0x10c - 0xa4) / 4];
  u16 pad10c;
  i16 platform; // 0x10e
  u32 pad110[(0x120 - 0x110) / 4];
  u16 pad120;
  u16 flags122; // 0x122
};
