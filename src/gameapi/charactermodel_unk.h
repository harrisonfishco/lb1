// gameapi/charactermodel_unk.h: a loaded character model and what is known of
// each of its animations.

#pragma once

#include "../nu2api/nucore/common.h"

// An animation in the list of a character (CHARACTERDATA::animations).
struct CHARACTERANIM_s {
  char *name; // 0x00
  union {
    u32 flags; // 0x04
    u8 b4;     // 0x04 low byte
  };
  i16 animation_id;       // 0x08
  u8 locator;             // 0x0a
  u8 stop_frame;          // 0x0b
  u8 minimum_repetitions; // 0x0c
  u8 maximum_repetitions; // 0x0d
  i8 playback_rate;       // 0x0e
  i8 movement_rate_cap;   // 0x0f
  f32 blend_in_time;      // 0x10
  f32 blend_out_time;     // 0x14
  f32 movement_speed;     // 0x18
  f32 speed_x;            // 0x1c
  f32 action_speed;       // 0x20
  u8 event_frames[4];     // 0x24
};

// A loaded character model; APICHARSYS_s::models holds these.
struct CHARACTERMODEL_s {
  i16 model_id; // 0x00
  union {
    u8 flags; // 0x02
    u8 area : 1;
  };
  u8 load_state;                       // 0x03
  struct NUHGOBJ *hierarchy;           // 0x04
  CHARACTERANIM_s **animation_configs; // 0x08, indexed by animation
  void **animations;   // 0x0c, indexed by animation: its data, 0 = none
  void **model_data_c; // 0x10
  void *points_of_interest[20]; // 0x14, indexed by locator
  i32 geometry_size;            // 0x64
  i32 animation_size;           // 0x68
};
