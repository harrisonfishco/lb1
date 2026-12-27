#pragma once

#include "../nu2api/nucore/common.h"

// The blended fog of the current frame (GameFog_Update).
struct GameFog_unk {      // size 0x40
  f32 colour_channels[4]; // 0x00
  f32 start;              // 0x10
  f32 end;                // 0x14
  f32 density;            // 0x18
  u32 colour;             // 0x1c
  f32 low_quality_density;
  f32 low_quality_colour_channels[4]; // 0x24
  u32 low_quality_colour;             // 0x34
  f32 f38;
  f32 f3c;
};

// GLOBAL: LEGOBATMAN 0x00a97ca0
extern GameFog_unk GameFog;
