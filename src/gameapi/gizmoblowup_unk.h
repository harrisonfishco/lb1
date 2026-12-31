#pragma once
// A blow-up gizmo (gameapi/gizmoblowups_unk.cpp).

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nuvec.h"

struct GIZMOBLOWUPTYPE_s;

struct GIZMOBLOWUP_s {
  union {
    numtx_s matrix; // 0x00
    struct {
      u8 pad0[0x30];
      nuvec_s position; // 0x30
    };
  };
  nuvec_s initial_position; // 0x40
  nuvec_s screen_pos;       // 0x4c
  nuvec_s mid_position;     // 0x58
  nuvec_s bounds_min;       // 0x64
  nuvec_s bounds_max;       // 0x70
  nuvec_s decal_offset;     // 0x7c
  nuvec_s f88;              // 0x88
  nuvec_s shadow_offset;    // 0x94
  union {
    struct {
      u32 blown_up : 1;     // 0xa0
      u32 punched : 1;      // 0xa0 bit 1
      u32 bits2 : 12;       // 0xa0 bits 2-13
      u32 visible : 1;      // 0xa0 bit 14
      u32 b15 : 1;          // 0xa0 bit 15
      u32 b16 : 1;          // 0xa0 bit 16
      u32 b17 : 1;          // 0xa0 bit 17
      u32 b18 : 1;          // 0xa0 bit 18
      u32 b19 : 1;          // 0xa0 bit 19
      u32 anim_playing : 1; // 0xa0 bit 20
      u32 b21 : 1;          // 0xa0 bit 21
      u32 b22 : 1;          // 0xa0 bit 22
      u32 activated : 1;    // 0xa0 bit 23
      u32 b24 : 1;          // 0xa0 bit 24
      u32 bits25 : 3;       // 0xa0 bits 25-27
      u32 secondary : 1;    // 0xa0 bit 28
      u32 b29 : 1;          // 0xa0 bit 29
      u32 bits30 : 2;       // 0xa0 bits 30-31
    };
    u32 flags;       // 0xa0
    u8 output_flags; // 0xa0, bit 0: already blown up
  };
  u32 draw_flags;                 // 0xa4
  u16 sa8;                        // 0xa8
  u16 saa;                        // 0xaa
  i32 score;                      // 0xac
  struct GIZMOBLOWUPTYPE_s *type; // 0xb0
  f32 fb4;                        // 0xb4
  f32 fb8;                        // 0xb8
  f32 fbc;                        // 0xbc
  f32 fc0;                        // 0xc0
  f32 fc4;                        // 0xc4
  f32 fc8;                        // 0xc8
  f32 decal_scale;                // 0xcc
  f32 fd0;                        // 0xd0
  f32 fd4;                        // 0xd4
  f32 respawn_timer;              // 0xd8
  f32 fdc;                        // 0xdc
  f32 reflect_y;                  // 0xe0
  void *antinode;                 // 0xe4
  u16 decal_rot_x;                // 0xe8
  u16 decal_rot_y;                // 0xea
  u16 decal_rot_z;                // 0xec
  u16 shadow_rot_x;               // 0xee
  u16 shadow_rot_y;               // 0xf0
  u16 shadow_rot_z;               // 0xf2
  u16 rot_x;                      // 0xf4
  u16 rot_y;                      // 0xf6
  u16 rot_z;                      // 0xf8
  u16 pickup_x_rotation;          // 0xfa
  u16 pickup_y_rotation;          // 0xfc
  char name[0x10];                // 0xfe
  i16 platform_id;                // 0x10e
  i16 platform_id2;               // 0x110
  u8 pad112[0x118 - 0x112];
  u8 b118;         // 0x118
  i8 score_mult;   // 0x119
  u8 b11a;         // 0x11a
  u8 b11b;         // 0x11b
  i8 b11c;         // 0x11c
  u8 b11d;         // 0x11d
  i8 throw_spin_x; // 0x11e, turns in the time it flies
  i8 throw_spin_y; // 0x11f
  i8 throw_spin_z; // 0x120
  i8 b121;         // 0x121
  union {
    struct {
      u16 b122_0 : 1;         // 0x122
      u16 transform_type : 2; // 0x122 bits 1-2
      u16 b122_3 : 1;         // 0x122 bit 3
      u16 b122_4 : 1;         // 0x122 bit 4
      u16 b122_5 : 1;         // 0x122 bit 5
      u16 b122_6 : 1;         // 0x122 bit 6
      u16 b122_7 : 1;         // 0x122 bit 7
      u16 b122_8 : 1;         // 0x122 bit 8
      u16 b122_9 : 1;         // 0x122 bit 9
      u16 b122_10 : 1;        // 0x122 bit 10
    };
    u16 b122; // 0x122
  };
  u8 b124; // 0x124
  u8 pad125[0x126 - 0x125];
  u16 torpedo_type : 3; // 0x126
  f32 scale;            // 0x128
};
