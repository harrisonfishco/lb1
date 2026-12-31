#pragma once
// LEGO Batman (LB1) - gameapi: how a grapple point looks (saga ZIPUP)

#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nuvec.h"

struct GameObject_s;

typedef struct ZIPUPSTATE {
  u16 hook;            // 0x00
  u16 swirl_a;         // 0x02
  u16 swirl_b;         // 0x04
  u16 endpoint;        // 0x06
  u16 marker;          // 0x08
  u16 marker_alt;      // 0x0a
  nuvec_s hook_offset; // 0x0c
  f32 f18;             // 0x18
  f32 f1c;             // 0x1c
  f32 f20;             // 0x20
  f32 f24;             // 0x24
  f32 hook_z;          // 0x28
  f32 hook_y;          // 0x2c
  union {
    u32 flags; // 0x30
    struct {
      u32 flat_hook : 1; // 0x30 bit 0
    };
  };
  i16 sfx; // 0x34
} ZIPUPSTATE;

typedef struct ZIPUP_s {
  numtx_s lower_mtx;             // 0x00
  numtx_s upper_mtx;             // 0x40
  char name[0x10];               // 0x80
  nuvec_s lower_position;        // 0x90
  nuvec_s hook_origin;           // 0x9c
  nuvec_s upper_position;        // 0xa8
  u16 hook_x_rotation;           // 0xb4
  u16 hook_y_rotation;           // 0xb6
  nuvec_s hook_position;         // 0xb8
  nuvec_s rider_start_offset;    // 0xc4
  nuvec_s rider_target_position; // 0xd0
  GameObject_s *occupant;        // 0xdc
  u16 pitch_adjustment;          // 0xe0
  u16 direction;                 // 0xe2
  u16 facing_angle;              // 0xe4
  u8 pade6[0xe8 - 0xe6];
  u16 config0 : 1;
  u16 config1 : 1;
  u16 config2 : 1;
  u16 has_upper : 1; // 0xe8 bit 3
  u16 config4 : 1;
  u16 config5 : 1;
  u16 active : 1;  // 0xe8 bit 6
  u16 visible : 1; // 0xe8 bit 7
  u16 in_use : 1;  // 0xe8 bit 8
  u16 b9 : 1;
  u16 b10 : 1; // 0xe8 bit 10
  u8 pade9[0xec - 0xea];
  f32 lower_ground_height; // 0xec
  f32 upper_ground_height; // 0xf0
  u16 lower_x_rotation;    // 0xf4
  u16 upper_x_rotation;    // 0xf6
  u16 lower_z_rotation;    // 0xf8
  u16 upper_z_rotation;    // 0xfa
  i16 lower_sfx;           // 0xfc
  i16 upper_sfx;           // 0xfe
  u8 lower_b100;           // 0x100
  u8 upper_b101;           // 0x101
  u8 pad102[0x104 - 0x102];
} ZIPUP;
