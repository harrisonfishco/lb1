// batman/attracto_unk.h: ATTRACTO_s.

#pragma once

#include "../nu2api/nu2api_types.h"

// The rest of this TU is the Mac's Attracto file (saga
// legoapi/gizmos/traps/attracto.cpp, Attractos_Load .. Attractos_RegisterGizmo
// 0x40bf60); callbacks named by their RegisterGizmo slot.

typedef struct ATTRACTO_s {
  numtx_s transform;       // 0x00
  char name[0x10];         // 0x40
  nuvec_s pos;             // 0x50
  u16 angle;               // 0x5c
  u8 capacity;             // 0x5e
  u8 collected_count;      // 0x5f
  i16 platform_id;         // 0x60
  i8 f62;                  // 0x62
  u8 active : 1;           // 0x63
  u8 visible : 1;          // 0x63 bit 1
  u8 filled : 1;           // 0x63 bit 2
  u8 drawn : 1;            // 0x63 bit 3
  nuvec_s active_position; // 0x64
  f32 scale;               // 0x70
  f32 timer;               // 0x74
  u16 ground_angle_z;      // 0x78
  u16 ground_angle_x;      // 0x7a
} ATTRACTO;
