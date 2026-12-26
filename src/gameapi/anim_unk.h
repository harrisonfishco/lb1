#pragma once
// Character animation queries defined in apiobject_unk.cpp. The packet and
// model types are only forward-declared here; callers cast their own views
// (MoveAnimPacket, MoveModel, ...) to these, as C++ mangles the pointer types.

#include "../nu2api/nucore/common.h"

struct ANIMPACKET_s;
struct CHARACTERMODEL_s;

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
