// gameapi/door_unk.h: DOOR_s and the hub door's level.

#pragma once

#include "../nu2api/nu2api_types.h"
#include "../nu2api/numath/nuplane.h"

struct DOORSPLINE_s;

typedef struct DOOR_s {
  char name[0x80];               // 0x00
  char camera_spline_name[0x20]; // 0x80
  DOORSPLINE_s *spline;          // 0xa0
  nuvec_s point0;                // 0xa4
  nuvec_s point1;                // 0xb0
  nuvec_s opposite_midpoint;     // 0xbc
  nuvec_s point3;                // 0xc8
  nuvec_s pos;                   // 0xd4
  f32 radius;                    // 0xe0
  nuvec_s normal;                // 0xe4
  i16 level;                     // 0xf0
  i16 level_f2;                  // 0xf2
  i16 freeplay_level;            // 0xf4
  u8 teleport_in;                // 0xf6, 0 = "air"
  u8 teleport_out;               // 0xf7, 0 = "air"
  i8 next_sock;                  // 0xf8
  u8 flags;                      // 0xf9
  i8 vehicle;                    // 0xfa
  u8 locked; // 0xfb, set from "FALSE" by the ActivateDoor action
  DOORSPLINE_s *camera_spline; // 0xfc
  f32 camera_wait;             // 0x100
  f32 camera_blend_time;       // 0x104
  u64 takeover_character_mask; // 0x108
  NUPLANE plane;               // 0x110
  void *cutscene;              // 0x120
  u32 pad124;
} DOOR_s;

// Same layout as LEVELDATA_s, but the name Hub_ActivateDoorMenu mangles.
struct HIDOORLEVEL_s {
  u8 pad00[0x64];
  u32 flags; // 0x64
  u8 pad68[0xab - 0x68];
  i8 area_index; // 0xab
};
