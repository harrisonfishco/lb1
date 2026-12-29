// batman/worldapiobjsys_unk.h: the object system as WORLDINFO_s points at it.

#pragma once

#include "../nu2api/nu2api_types.h"

struct Unk_WorldApiObjSys {
  u8 pad0[8];
  unsigned __int64 line_of_sight[64]; // 0x8, bit per object index
  u8 pad208[0x210 - 0x208];
  u32 flags210; // 0x210
};
