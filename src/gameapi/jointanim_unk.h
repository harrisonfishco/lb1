// gameapi/jointanim_unk.h: NUJOINTANIM_s, a joint turned by code on top of the
// animation.

#pragma once

#include "../nu2api/nucore/common.h"

struct NUJOINTANIM_s { // size 0x34
  f32 rx, ry, rz;      // 0x00
  u32 pad0c[6];
  i16 rot_max[3]; // 0x24
  i16 rot_min[3]; // 0x2a
  u8 joint;       // 0x30
  u8 flags;       // 0x31
  u16 pad32;
};
