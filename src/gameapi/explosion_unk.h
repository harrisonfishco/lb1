// gameapi/explosion_unk.h: one entry of Explosion (area_unk.cpp).

#pragma once

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"

struct GameObject_s;

struct EXPLOSION {
  union {
    struct {
      u32 hit_mask_lo;
      u32 hit_mask_hi;
    };
    unsigned __int64 hit_mask; // collide_mask bits already hit
  };
  GameObject_s *owner; // 0x08
  nuvec_s position;
  f32 radius;    // 0x18
  f32 time;      // 0x1c
  f32 duration;  // 0x20
  u32 flags;     // 0x24
  u32 hit_flags; // 0x28, ObjHitObj_Flags of the owner
  u16 field_0x2c;
  u16 effect; // 0x2e
  u16 field_0x30;
  u8 field_0x32;
  u8 field_0x33;
  u8 field_0x34;
  u8 pad35[3];
};
extern EXPLOSION Explosion[8];
