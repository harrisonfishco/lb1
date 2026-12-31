#pragma once

#include "../nu2api/nucore/common.h"

union RIPPLECOLOR {
  u8 rgba[4];
  u32 value;
};

// A kind of water ripple (gameapi/ripples_unk.cpp).
struct RIPPLEEFFECT_s {
  RIPPLECOLOR start_color; // 0x00
  RIPPLECOLOR end_color;   // 0x04
  f32 lifetime;            // 0x08
  f32 initial_size;        // 0x0c
  f32 end_size;            // 0x10
  char texture_name[0x10]; // 0x14
  void *material;          // 0x24
};
