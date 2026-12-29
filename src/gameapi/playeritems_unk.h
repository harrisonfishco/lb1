#pragma once

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"

struct GameObject_s;

struct EXPLOSION {
  union {
    struct {
      i32 field_0x00;
      i32 field_0x04;
    };
    unsigned __int64 hit_mask; // collide_mask bits already hit
  };
  GameObject_s *object;
  nuvec_s position;
  f32 field_0x18;
  f32 field_0x1c;
  f32 field_0x20;
  i32 field_0x24;
  i32 field_0x28;
  u16 field_0x2c;
  u16 field_0x2e;
  u16 field_0x30;
  u8 field_0x32;
  u8 field_0x33;
  u8 field_0x34;
  u8 pad35[3];
};

struct Unk0063a2f0Slot {
  char pad0[8];
  u64 flags;
};

struct Unk63a200Ent {
  i32 a;
  u32 flags;
};
