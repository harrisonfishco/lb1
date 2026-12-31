// gameapi/securitydoortype_unk.h: SECURITYDOORTYPE_s, one kind of security
// door.

#pragma once

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"

struct SECURITYDOORPART_s {
  i16 object;   // of WORLDINFO_s::lev_objs, -1: none
  u16 platform; // also one, of its collision, 0xffff: none
};

struct SECURITYDOORTYPE_s { // size 0x8c
  char *name;               // 0x00
  u16 u4;
  SECURITYDOORPART_s parts[5]; // 0x06: frame, hatch, hatch closed, two leaves
  u16 u1a;
  nuvec_s hatch_offset;  // 0x1c
  nuvec_s leaf_offset;   // 0x28, the second leaf's x is the negative
  nuvec_s guard_offset;  // 0x34
  i32 i40;               // 0x40
  u32 type_flags;        // 0x44
  char *sfx_name[2];     // 0x48, of sfx
  u16 u50;               // 0x50
  i16 target_object;     // 0x52, the effect when a visitor is let in
  nuvec_s target_offset; // 0x54
  u16 u60;               // 0x60
  u16 u62;               // 0x62
  void *layer_callback;  // 0x64, which layers of the guard to draw
  void *target_callback; // 0x68
  i32 i6c;               // 0x6c
  // How long the animations of the parts are and how fast they run.
  f32 hatch_end_frame;  // 0x70
  f32 hatch_rate;       // 0x74
  f32 leaf_end_frame;   // 0x78
  f32 leaf_rate;        // 0x7c
  i16 sfx[2];           // 0x80, hatch opens, closes
  f32 target_end_frame; // 0x84
  f32 target_rate;      // 0x88
};
typedef struct SECURITYDOORTYPE_s SECURITYDOORTYPE;
