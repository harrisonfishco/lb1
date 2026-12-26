#pragma once
// The game camera. Field names from saga-pc legoapi/camera.h; the order of the
// fields from 0x204 on is this game's (TCS has the look offsets first).

#include "../nu2api/gamelib/sock_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nuvec.h"

typedef struct GAMECAMERA_s {       // size 0x240
  SOCKPOSITION sock_position;       // 0x000
  NUMTX mtx;                        // 0x038
  NUMTX target_mtx;                 // 0x078
  NUMTX render_mtx;                 // 0x0b8
  NUVEC shaken_right;               // 0x0f8
  NUVEC shaken_up;                  // 0x104
  NUVEC dir;                        // 0x110
  NUVEC position;                   // 0x11c
  NUVEC target;                     // 0x128
  NUVEC blend_start_position;       // 0x134
  NUVEC desired_position;           // 0x140
  NUVEC blend_end_position;         // 0x14c
  NUVEC blend_destination_position; // 0x158
  NUVEC blend_start_target;         // 0x164
  u8 unknown_170[0xc];              // 0x170
  NUVEC blend_end_target;           // 0x17c
  NUVEC blend_destination_target;   // 0x188
  NUVEC shake_offset;               // 0x194
  NUVEC shake_direction;            // 0x1a0
  NUVEC shake_target;               // 0x1ac
  i32 seek_override;                // 0x1b8
  f32 blend_time;                   // 0x1bc
  f32 blend_duration;               // 0x1c0
  f32 blend_curve;                  // 0x1c4
  f32 judder_time;                  // 0x1c8
  f32 judder_duration;              // 0x1cc
  f32 shake_amplitude;              // 0x1d0
  f32 shake_intensity;              // 0x1d4
  f32 shake_decay;                  // 0x1d8
  f32 shake_freq;                   // 0x1dc
  f32 position_seek;                // 0x1e0
  f32 angle_seek;                   // 0x1e4
  f32 pullback_target;              // 0x1e8
  f32 pullback;                     // 0x1ec
  f32 lateral_target;               // 0x1f0
  f32 lateral;                      // 0x1f4
  i32 pitch;                        // 0x1f8

  union { // size 0x4
    i32 yaw;
    i32 input_yaw;
  }; // 0x1fc

  i32 roll;                  // 0x200
  u16 blend_start_pitch;     // 0x204
  u16 desired_pitch;         // 0x206
  u16 blend_start_yaw;       // 0x208
  u16 desired_yaw;           // 0x20a
  u16 blend_start_roll;      // 0x20c
  u16 desired_roll;          // 0x20e
  u8 judder_reverse;         // 0x210
  u8 judder_axis;            // 0x211
  u8 reset_blend;            // 0x212
  u8 blend_mode;             // 0x213
  i8 mode;                   // 0x214
  i8 previous_mode;          // 0x215
  i8 previous_camera_mode;   // 0x216
  u8 unknown_217;            // 0x217
  f32 unknown_218[4];        // 0x218, reset to 0, 0, 0, 1
  f32 look_pitch_target;     // 0x228
  f32 look_yaw_target;       // 0x22c
  f32 look_pitch;            // 0x230
  f32 look_yaw;              // 0x234
  f32 adjusted_pitch_offset; // 0x238
  f32 adjusted_yaw_offset;   // 0x23c
} GAMECAMERA;

// GLOBAL: LEGOBATMAN 0x0095f624
extern GAMECAMERA_s *GameCam;
