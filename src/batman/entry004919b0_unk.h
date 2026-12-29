// batman/entry004919b0_unk.h: Entry004919b0.

#pragma once

#include "../nu2api/nu2api_types.h"

struct Entry004919b0 {
  char pad0[0x10];
  nuvec_s pos; // 0x10
  f32 f1c;     // 0x1c
  char pad20[0x28 - 0x20];
  u16 type; // 0x28
  char pad2a[0x2d - 0x2a];
  u8 flags; // 0x2d
  char pad2e[2];
};
