#pragma once

#include "nu3d_types.h"

// Layouts from saga-pc nu2api/nu3d/nu3d_includes.h.
typedef struct NU_POST_SPEED_PARAMETERS { // size 0x8c
  i32 enabled;                            // 0x00
  NUMTX previous;                         // 0x04
  NUMTX current;                          // 0x44
  f32 frame_time;                         // 0x84
  f32 scale;                              // 0x88
} NU_POST_SPEED_PARAMETERS;

typedef struct NU_POST_DOF_PARAMETERS { // size 0x18
  i32 enabled;                          // 0x00
  f32 strength;                         // 0x04
  f32 near_distance;                    // 0x08
  f32 far_distance;                     // 0x0c
  i32 mode;                             // 0x10
  i32 bias;                             // 0x14
} NU_POST_DOF_PARAMETERS;

// Not in saga-pc.
struct Unk714d90Params { // size 0x24
  f32 v[7];
  i32 f1c;
  i32 enabled; // 0x20
};
struct Unk714e50Params { // size 0x1c
  i32 v[6];
  i32 enabled; // 0x18
};

// saga-pc's is 0x218 bytes; this game adds the last two blocks. NuRndrEndScene
// copies the whole record.
typedef struct NURNDRLIBSCENE {        // size 0x25c
  i32 scene_id;                        // 0x000
  i32 clear_flags;                     // 0x004
  u32 clear_flags_08;                  // 0x008
  i32 bg_colour;                       // 0x00c
  f32 clear_alpha;                     // 0x010
  f32 viewport_x;                      // 0x014
  f32 viewport_y;                      // 0x018
  f32 calc_1c;                         // 0x01c
  f32 calc_20;                         // 0x020
  i32 render_frame_flags;              // 0x024
  i32 burnout_enabled;                 // 0x028
  u8 burnout_intensity;                // 0x02c
  f32 burnout_flare;                   // 0x030
  f32 burnout_threshold;               // 0x034
  i32 dyn_light_count;                 // 0x038
  i32 unknown_3c;                      // 0x03c
  f32 shadow_coefficients[3];          // 0x040
  i32 unknown_4c;                      // 0x04c
  i32 unknown_50;                      // 0x050
  i32 unknown_54;                      // 0x054
  BURN_PARAMETERS burnout_parameters;  // 0x058
  NU_POST_DOF_PARAMETERS dof;          // 0x0ac
  i32 texture_blend_enabled;           // 0x0c4
  i32 texture_blend_arg0;              // 0x0c8
  i32 texture_blend_arg1;              // 0x0cc
  f32 texture_blend_parameters[4];     // 0x0d0
  i32 motion_params_set;               // 0x0e0
  i32 motion_effect_set;               // 0x0e4
  NUMTX motion_previous;               // 0x0e8
  NUMTX motion_current;                // 0x128
  f32 motion_scale;                    // 0x168
  f32 motion_maximum;                  // 0x16c
  f32 motion_falloff;                  // 0x170
  i32 accumulation_params_set;         // 0x174
  i32 accumulation_effect_set;         // 0x178
  i32 accumulation_frames;             // 0x17c
  f32 accumulation_mode;               // 0x180
  f32 accumulation_blend;              // 0x184
  i32 accumulation_speed_enabled;      // 0x188
  NU_POST_SPEED_PARAMETERS speed_blur; // 0x18c
  Unk714d90Params unknown_218;         // 0x218
  Unk714e50Params unknown_23c;         // 0x23c
  i32 backbuffer_copy_texture;         // 0x258
} NURNDRLIBSCENE;

// GLOBAL: LEGOBATMAN 0x029f2b30
extern NURNDRLIBSCENE currentScene;
