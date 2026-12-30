#pragma once

#include "../nu2api/nu3d/nu3d_types.h"

struct nuvec_s;

// TCS layout, from saga-pc legoapi/legoapi_types.h
typedef struct RUMBLE_PACKET_RESOURCE { // size 0x14

  union { // size 0x4
    u8 unknown_00[4];
    f32 intensity;
  }; // 0x00

  f32 amount; // 0x04

  union { // size 0x4
    u8 unknown_08[4];
    f32 decay_duration;
  }; // 0x08

  f32 duration; // 0x0c
  u8 active;    // 0x10
} RUMBLE_PACKET_RESOURCE;

// TCS layout, from saga-pc legoapi/characters/motion/move.h. The tag is the Mac
// signatures' (GamePad_InputAngle).
struct GAMEPAD_s { // size 0x60
  union {
    struct FRAME_PAD *bound_pad; // 0x00
    struct nupad_s *pad;         // 0x00, the same pad: what NewRumble takes
  };
  u32 buttons_held;              // 0x04
  u32 buttons_pressed;           // 0x08
  u32 left_held;                 // 0x0c
  u32 left_pressed;              // 0x10
  u32 left_previous;             // 0x14
  u32 right_held;                // 0x18
  u32 right_pressed;             // 0x1c
  u32 right_previous;            // 0x20
  u8 input_ready;                // 0x24
  u8 input_mode;                 // 0x25
  u16 input_angle;               // 0x26
  f32 input_magnitude;           // 0x28
  f32 input_direction_z;         // 0x2c
  f32 input_direction_x;         // 0x30
  f32 animation_input_magnitude; // 0x34
  f32 previous_input_magnitude;  // 0x38
  f32 waggle_magnitude;          // 0x3c

  RUMBLE_PACKET_RESOURCE rumble; // 0x40

  struct nuvec_s *operator_data; // 0x54
  u16 previous_input_angle;      // 0x58

  union { // size 0x2
    u16 runtime_flags;
    u8 b5a; // 0x5a low byte

    struct {                     // size 0x2
      u16 allocated : 1;         // 0x5a:0 (GamePad_Allocate)
      u16 : 2;                   // 0x5a:1
      u16 waggle : 1;            // 0x5a:3 (GAMEPAD_WAGGLE)
      u16 forced : 1;            // 0x5a:4, ForcePushed_MoveCode
      u16 : 1;                   // 0x5a:5
      u16 magnitude_changed : 1; // 0x5a:6
      u16 : 9;                   // 0x5a:7
    };
  }; // 0x5a

  u16 animation_input_angle; // 0x5c
  u8 pad_5e[2];              // 0x5e
};

// Mac _GamePad.
// GLOBAL: LEGOBATMAN 0x00a96388
extern GAMEPAD_s GamePad[64];
