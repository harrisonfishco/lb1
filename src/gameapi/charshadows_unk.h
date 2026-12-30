// The blob shadows a character casts.

#pragma once

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"

typedef struct CHARACTER_SHADOW_RESET_SLOT { // size 0x14
  NUVEC position;                            // 0x00
  u16 x_rotation;                            // 0x0c
  u16 z_rotation;                            // 0x0e
  f32 opacity;                               // 0x10
} CHARACTER_SHADOW_RESET_SLOT;

// TCS layout, from saga-pc legoapi/characters/motion/charshadows.h
typedef struct CHARACTER_SHADOW_PACKET {  // size 0x64
  CHARACTER_SHADOW_RESET_SLOT shadows[5]; // 0x00
} CHARACTER_SHADOW_PACKET;
