// gameapi/grapple_unk.h: GRAPPLE_s.

#pragma once

#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"

struct GIZMO_s;

typedef struct GRAPPLEROPEPOINT_s {
  nuvec_s pos; // 0x00
  u8 padc[0x24 - 0xc];
} GRAPPLEROPEPOINT;
typedef struct GRAPPLE_s {
  char name[0x10];                 // 0x00
  nuvec_s position;                // 0x10
  u8 has_terrain_platform;         // 0x1c
  u8 b1d;                          // 0x1d
  u16 active : 1;                  // 0x1e
  u16 visible : 1;                 // 0x1e bit 1
  u16 disabled : 1;                // 0x1e bit 2
  u16 reversed : 1;                // 0x1e bit 3
  u16 b4 : 1;                      // 0x1e bit 4
  u16 no_special : 1;              // 0x1e bit 5
  u16 b6 : 2;                      // 0x1e bits 6-7
  u16 b8 : 8;                      // 0x1f
  u16 y_rotation;                  // 0x20
  u16 x_rotation;                  // 0x22
  nuvec_s ground_position;         // 0x24
  nuvec_s hook_position;           // 0x30
  nuvec_s shadow_probe_position;   // 0x3c
  u16 ground_x_rotation;           // 0x48
  u16 ground_z_rotation;           // 0x4a
  f32 f4c;                         // 0x4c
  f32 rope_length;                 // 0x50
  void *attached_object;           // 0x54
  f32 f58;                         // 0x58
  GRAPPLEROPEPOINT rope_points[6]; // 0x5c
  nuvec_s target_rope_points[6];   // 0x134
  nuhspecial_s display_special;    // 0x17c
  char name2[0x10];                // 0x188
  struct GIZMO_s *gizmo;           // 0x198
} GRAPPLE;
