// gameapi/gizmoblowuptype_unk.h: GIZMOBLOWUPTYPE_s.

#pragma once

#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/common.h"

struct GIZMOBLOWUPTYPE_s {
  nuhspecial_s emit_specials[4]; // 0x00
  nuhspecial_s animated_special; // 0x30
  nuhspecial_s decal_special;    // 0x3c
  nuhspecial_s shadow_special;   // 0x48
  nuhspecial_s burst_special;    // 0x54
  u8 pad60[0x78 - 0x60];
  f32 f78;                   // 0x78
  u32 animation_flags;       // 0x7c
  i32 effect_flags;          // 0x80
  f32 f84;                   // 0x84
  f32 animation_start_frame; // 0x88
  f32 animation_end_frame;   // 0x8c
  f32 animation_base_frame;  // 0x90
  f32 f94;                   // 0x94
  f32 f98;                   // 0x98
  f32 f9c;                   // 0x9c
  u8 pada0[0xa4 - 0xa0];
  i16 particle_types[9];          // 0xa4
  u16 count;                      // 0xb6
  u8 anti_node_data[0xdc - 0xb8]; // 0xb8
  char name[0x20];                // 0xdc
  u8 bfc;                         // 0xfc
  u8 bfd;                         // 0xfd
  u8 bfe;                         // 0xfe
  i8 bff;                         // 0xff
  u8 b100;                        // 0x100
  u8 pad101[0x102 - 0x101];
  i16 sfx0; // 0x102
  i16 sfx1; // 0x104
  i8 b106;  // 0x106
  u8 pad107[0x10c - 0x107];
};
