// batman/cable_unk.h: CABLE_s.

#pragma once

#include "../nu2api/nu2api_types.h"
#include "../nu2api/numath/nuvec.h"

struct GameObject_s;

// CABLE_s after ref/saga/src/legoapi/legoapi_types.h; Batman's layout is
// wider (points at +0x14, velocities at +0xd8, byte flags at +0x1f9).
struct CABLE_s {
  GameObject_s *source; // 0x00
  GameObject_s *target; // 0x04
  u8 pad0[0x0c - 0x08];
  GameObject_s *target2; // 0x0c
  u8 pad0b[0x14 - 0x10];
  nuvec_s points[1]; // 0x14
  u8 pad1[0xd8 - 0x20];
  nuvec_s velocities[1]; // 0xd8
  u8 pad2[0x1d0 - 0xe4];
  f32 max_length; // 0x1d0
  u8 pad1d4[0x1f7 - 0x1d4];
  u8 point_count; // 0x1f7
  u8 pad3[1];
  u8 flags1f9; // 0x1f9
  u8 flags1fa; // 0x1fa
  u8 pad4[1];
};
