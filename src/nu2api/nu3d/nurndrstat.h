#pragma once

#include "../nucore/common.h"
#include "../numath/numtx.h"
#include "../numath/nuvec.h"

// The render state every display list is brought up to date with: the ids say
// what changed, the caches hold the packet already built for it. Names from
// saga-pc nu2api/nu3d/nurndrstat.h; Batman has more lights.
struct RNDRSTATELIGHT_s {
  nuvec_s pos;
  f32 invw;
};
typedef struct nuglobalrndrstate_s { // size 0x29c
  i32 unknown_000;                   // 0x000
  i32 unknown_004;                   // 0x004
  i16 unknown_008;                   // 0x008
  i16 konst_id;                      // 0x00a
  i32 global_id;                     // 0x00c
  i16 lights_id;                     // 0x010
  i16 unknown_012[3];                // 0x012
  i16 camera_id;                     // 0x018
  i16 fog_id;                        // 0x01a
  i16 vertex_groups_id;              // 0x01c
  i16 reflection_id;                 // 0x01e
  i16 unknown_020;                   // 0x020
  void *light_packet_cache;          // 0x024
  nuvec_s ambient_intensity;         // 0x028
  nuvec_s light_direction[3];        // 0x034
  nuvec_s light_intensity[3];        // 0x058
  nuvec_s light_direction2[3];       // 0x07c
  nuvec_s light_intensity2[3];       // 0x0a0
  RNDRSTATELIGHT_s lights[5];        // 0x0c4
  nuvec_s light_colours[5];          // 0x114
  nuvec_s unknown_150;               // 0x150
  nuvec_s unknown_15c;               // 0x15c
  f32 unknown_168;                   // 0x168
  nuvec_s unknown_16c;               // 0x16c
  f32 unknown_178;                   // 0x178
  f32 global_specular;               // 0x17c
  numtx_s specular_mtx;              // 0x180
  nuvec_s specular_colour;           // 0x1c0
  nuvec_s specular_direction;        // 0x1cc
  u8 unknown_1d8;                    // 0x1d8
  u8 const_alpha_enabled;            // 0x1d9
  u8 const_tint_enabled;             // 0x1da
  f32 const_alpha;                   // 0x1dc
  i32 unknown_1e0;                   // 0x1e0
  nuvec_s const_tint;                // 0x1e4
  void *camera_packet_cache;         // 0x1f0
  numtx_s camera_matrix;             // 0x1f4
  f32 projection_m00;                // 0x234
  f32 projection_m11;                // 0x238
  f32 projection_m22;                // 0x23c
  f32 projection_m23;                // 0x240
  f32 projection_m32;                // 0x244
  f32 projection_m33;                // 0x248
  void *fog_packet_cache;            // 0x24c
  u32 fog_state_word;                // 0x250
  f32 fog_values[2];                 // 0x254
  u32 fog_colour;                    // 0x25c
  f32 unknown_260[3];                // 0x260
  void *konst_packet_cache;          // 0x26c
  f32 viewport[4];                   // 0x270
  i32 reflection_state;              // 0x280
  void *reflection_packet_cache;     // 0x284
  f32 fog_far;                       // 0x288
  f32 unknown_28c;                   // 0x28c
  f32 unknown_290;                   // 0x290
  i32 unknown_294;                   // 0x294
  void *unknown_298;                 // 0x298
} NUGLOBALRNDRSTATE;

// GLOBAL: LEGOBATMAN 0x00b102c8
extern NUGLOBALRNDRSTATE render_state;
