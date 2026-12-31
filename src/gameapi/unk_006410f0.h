#pragma once

#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"
#include "gameobject1144_unk.h"

struct SnakeSegment_s {
  NUVEC position;
  f32 ground_height; // 0x0c
  i32 yaw;           // 0x10
  i32 pitch;         // 0x14
};

struct SnakeBody_s {
  SnakeSegment_s segments[11];
  f32 scale;         // 0x108
  u16 segment_count; // 0x10c
  u16 flags;         // 0x10e
};
