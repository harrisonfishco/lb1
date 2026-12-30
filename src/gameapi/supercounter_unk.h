// gameapi/supercounter_unk.h: a super counter, the group of pickups that
// SuperCounterConfig_ParseLine reads.

#pragma once

#include "../nu2api/nucore/common.h"

struct SUPERCOUNTER_PICKUP {
  u8 pad0[0x14];
  char name[8];   // 0x14
  char gizmo[16]; // 0x1c
  i16 level;      // 0x2c
  i16 character;  // 0x2e
  u8 at_object;   // 0x30
  i8 area;        // 0x31
  u8 pad32[2];
};

struct SUPERCOUNTER {
  SUPERCOUNTER_PICKUP pickups[25];
  u16 count;     // 0x514
  u16 collected; // 0x516
  u8 field_518;  // 0x518
  u8 field_519;  // 0x519
  u8 field_51a;  // 0x51a
  u8 pad51b;
};
extern SUPERCOUNTER *g_unk00ab096c;
