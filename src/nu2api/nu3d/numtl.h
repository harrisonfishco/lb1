#pragma once

#include "../nucore/common.h"

struct nudisplaylist_s;

// Bit names from saga-pc nu2api/nu3d/numtl.h.
typedef struct numtlattrib_s {
  union {
    struct {
      u32 alpha_mode : 4; // bit 0
      u32 filter_mode : 2;
      u32 mip_mode : 2;
      u32 u_address : 2;
      u32 v_address : 2;
      u32 cull_mode : 2;
      u32 z_mode : 2; // bit 14
      u32 lighting : 2;
      u32 vertex_colour : 1;
      u32 attrib19 : 13;
    };
    u32 word;
  };
  u32 word2;
} NUMTLATTRIB;

typedef struct numtluvanim_s { // size 0x14
  u8 u_mode;
  u8 v_mode;
  u8 pad2[2];
  f32 u_amplitude;
  f32 v_amplitude;
  f32 u_frequency;
  f32 v_frequency;
} NUMTLUVANIM;

typedef struct numtlshader_s { // size 0x140, at material 0xb4
  i32 flags;                   // 0x00
  u32 tids[3];                 // 0x04
  u8 pad10[0x14 - 0x10];
  u32 diffuse_colours[1]; // 0x14
  u8 pad18[0xa8 - 0x18];
  u8 texture_unit_count; // 0xa8
  u8 pada9[0x10c - 0xa9];
  i32 animation_ids[4];        // 0x10c
  f32 animation_offsets[4][2]; // 0x11c
  u32 vertex_format;           // 0x13c
} NUMTLSHADER;

typedef struct numtl_s { // size 0x2c4
  union {
    u16 flags;
    struct {
      i16 in_use : 1;
      i16 flag_02 : 1;
      i16 flag_04 : 1;
      i16 flag_08 : 1;
      i16 sort_layer : 8; // major display sort key
    };
  }; // 0x000
  u8 pad2[0x3c - 2];
  struct nudisplaylist_s *display_list; // 0x3c
  NUMTLATTRIB attribs;                  // 0x40
  u8 pad48[0x54 - 0x48];
  f32 diffuse_r; // 0x54
  f32 diffuse_g; // 0x58
  f32 diffuse_b; // 0x5c
  u8 pad60[0x70 - 0x60];
  f32 opacity;       // 0x70
  i16 tex_id;        // 0x74
  i16 sort_priority; // 0x76
  u8 pad78[0x7b - 0x78];
  u8 disable_u; // 0x7b
  u8 disable_v; // 0x7c
  u8 pad7d[0x99 - 0x7d];
  u8 unk99; // 0x99
  u8 pad9a[0xb4 - 0x9a];
  NUMTLSHADER shader; // 0xb4
  u8 pad1f4[0x1f8 - 0x1f4];
  NUMTLUVANIM uv_animations[4]; // 0x1f8
  u8 pad248[0x2c0 - 0x248];
  u16 version; // 0x2c0, bumped by NuMtlUpdate
  u16 pad2c2;
} NUMTL;

void NuMtlSetUVOffsetPS(NUMTL *mtl, u32 layer, f32 u, f32 v);
