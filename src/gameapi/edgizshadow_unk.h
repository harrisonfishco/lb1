// gameapi/edgizshadow_unk.h: the shadow direction gizmo of the level editor.

#pragma once

#include "../nu2api/numath/nuvec.h"

typedef struct EDGIZSHADOW_s {
  nuvec_s direction;      // 0x00
  f32 secondary_strength; // 0x0c
  f32 spread;             // 0x10
  f32 falloff;            // 0x14
  f32 bias;               // 0x18
  f32 softness;           // 0x1c
  f32 distance20;         // 0x20
  f32 distance24;         // 0x24
  f32 coefficients[3];    // 0x28
  f32 height_offset;      // 0x34
  i32 preset;             // 0x38
} EDGIZSHADOW;
