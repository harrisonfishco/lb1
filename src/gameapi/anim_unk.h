#pragma once
// Character animation state, and the queries defined in apiobject_unk.cpp.
// Files with their own views (MoveAnimPacket, MoveModel, ...) cast to these.

#include "../nu2api/nucore/common.h"

// What a character is playing and blending.
struct ANIMPACKET_s {
  union {
    f32 current_time;
    f32 field_0x00;
  };
  union {
    f32 previous_time;
    f32 field_0x04;
  };
  f32 blend_elapsed;  // 0x08
  f32 blend_duration; // 0x0c
  union {
    f32 blend_source_time;
    f32 time;
  };
  union {
    f32 blend_target_time;
    f32 time2;
  };
  u32 pad_0x18[(0x20 - 0x18) / 4];
  union {
    f32 field_0x20;
    f32 time_secondary;
  }; // 0x20
  u32 pad_0x24[(0x30 - 0x24) / 4];
  union {
    u8 flags;
    u8 field_0x30;
  };
  u8 blending;           // 0x31
  i16 blend_animation_a; // 0x32
  i16 blend_animation_b; // 0x34
  i16 animation_index;   // 0x36
  union {
    i16 previous_animation;
    i16 field_0x38;
  };
  union {
    i16 requested_animation;
    i16 field_0x3a;
  };
  u8 blend_source_reversed; // 0x3c
  u8 blend_target_reversed; // 0x3d
  u8 current_reversed;      // 0x3e
  u8 pad_0x3f;
  u8 event_mask; // 0x40
  u8 pad_0x41;
  union {
    i16 overlay_animation; // -1 when no overlay is active
    u16 frame;
  }; // 0x42
  f32 field_0x44; // 0x44
};

// A loaded character model; APICHARSYS_s::models holds these.
struct CHARACTERMODEL_s {
  i16 model_id; // 0x00
  union {
    u8 flags; // 0x02
    u8 area : 1;
  };
  u8 load_state;             // 0x03
  struct NUHGOBJ *hierarchy; // 0x04
  void **model_data_a;       // 0x08, indexed by animation: its settings
  void **model_data_b;       // 0x0c, indexed by animation: its data, 0 = none
  void **model_data_c;       // 0x10
  void *points_of_interest[20]; // 0x14, indexed by locator
  i32 geometry_size;            // 0x64
  i32 animation_size;           // 0x68
};

// 0x59b3c0
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
// 0x59b570
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
// 0x59b5e0
void AnimListFrameArray(CHARACTERMODEL_s *model, i32 animation, f32 *frames);

struct MINIANIMPACKET_s {
  f32 current_time;           // 0x00
  f32 previous_time;          // 0x04
  f32 blend_elapsed;          // 0x08
  f32 blend_duration;         // 0x0c
  f32 blend_source_time;      // 0x10
  f32 blend_target_time;      // 0x14
  u8 flags;                   // 0x18
  u8 blending;                // 0x19
  i16 blend_animation_a;      // 0x1a
  i16 blend_animation_b;      // 0x1c
  i16 current_animation_id;   // 0x1e
  i16 previous_animation_id;  // 0x20
  i16 requested_animation_id; // 0x22
};
