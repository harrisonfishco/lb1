// gameapi/supercounter_unk.h: a super counter, the group of pickups that
// SuperCounterConfig_ParseLine reads.

#pragma once

#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/common.h"

struct GIZMO_s;

struct SUPERCOUNTER_PICKUP {
  GIZMO_s *pickup_gizmo;         // 0x00, the gizmo called name
  GIZMO_s *position_gizmo;       // 0x04, the gizmo it stands at
  nuhspecial_s position_special; // 0x08, or the special (at_object)
  char name[8];                  // 0x14
  char gizmo[16];                // 0x1c
  i16 level;                     // 0x2c
  i16 character;                 // 0x2e
  u8 at_object;                  // 0x30
  i8 area;                       // 0x31
  u8 pad32[2];
};

struct SUPERCOUNTER {
  SUPERCOUNTER_PICKUP pickups[25];
  u16 count;          // 0x514
  u16 collected;      // 0x516
  u8 field_518;       // 0x518
  u8 field_519;       // 0x519
  u8 field_51a;       // 0x51a
  u8 processed_flags; // 0x51b
};
extern SUPERCOUNTER *g_unk00aaf96c;
