#pragma once
// Shared declarations of the debris/terrain object (debrisall_unk.c), which is
// C in the original.

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"

typedef struct edanim_param_s { // size 0x2d4
  i32 instance_id;              // 0x000
  i32 effect_count;             // 0x004
  i32 sound_count;              // 0x008
  i32 control_mode;             // 0x00c
  i32 control_switch;           // 0x010
  f32 control_distance;         // 0x014
  f32 switch_delay;             // 0x018
  char effect_names[8][16];     // 0x01c
  i32 effect_ids[8];            // 0x09c
  i32 effect_intervals[8];      // 0x0bc
  i32 effect_flags[8];          // 0x0dc
  f32 effect_positions[8][3];   // 0x0fc
  i16 effect_angles[8];         // 0x15c
  i16 effect_angle_ranges[8];   // 0x16c
  f32 previous_time;            // 0x17c
  char sound_names[8][16];      // 0x180
  i32 sound_ids[8];             // 0x200
  i32 sound_flags[8];           // 0x220
  f32 sound_values[8];          // 0x240
  NUVEC sound_positions[8];     // 0x260
  i32 platform_id;              // 0x2c0
  f32 bounce_impulse;           // 0x2c4
  f32 bounce_spring;            // 0x2c8
  f32 bounce_damping;           // 0x2cc
  i8 page;                      // 0x2d0
  u8 unknown_2d1[3];            // 0x2d1
} EDANIM_PARAM;

#ifdef __cplusplus
extern "C" {
#endif
extern EDANIM_PARAM AnimParams[64];
extern i32 *IndGrassClumpsUsed;
extern i32 EdgraMaxClumps;
extern i32 edanim_nearest_param_id;
extern i32 edgra_clumps_used;
extern i32 edgra_ind_clumps_used;
extern i32 edgra_page_on[8];
extern i32 edgra_page_used[8];
extern i32 g_unk009e8954[8];
extern i32 g_unk009e89a8;
extern i32 g_unk009f78a0[8];
extern i32 g_unk00a29550;
extern i32 numspherecolldata;
extern i32 numtoruscolldata;
extern void *edgra_page_scene[8];
#ifdef __cplusplus
}
#endif
