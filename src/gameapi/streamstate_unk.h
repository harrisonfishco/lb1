#pragma once
// gameapi/streamstate_unk.h: the background level streaming state. Defined in
// terrain_unk.cpp.

#include "../nu2api/nucore/common.h"

struct StreamState00ab39d0 {
  i32 abort;            // 0x0
  f32 timer;            // 0x4
  i32 target;           // 0x8
  volatile i32 current; // 0xc, waiting_for_level
};

// GLOBAL: LEGOBATMAN 0x00ab39d0
extern StreamState00ab39d0 g_unk00ab39d0;
