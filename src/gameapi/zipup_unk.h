#pragma once
// LEGO Batman (LB1) - gameapi: how a grapple point looks (saga ZIPUP)

#include "../nu2api/numath/nuvec.h"

typedef struct ZIPUPSTATE {
  u16 hook;            // 0x00
  u16 swirl_a;         // 0x02
  u16 swirl_b;         // 0x04
  u16 endpoint;        // 0x06
  u16 marker;          // 0x08
  u16 marker_alt;      // 0x0a
  nuvec_s hook_offset; // 0x0c
  f32 f18;             // 0x18
  f32 f1c;             // 0x1c
  f32 f20;             // 0x20
  f32 f24;             // 0x24
  f32 hook_z;          // 0x28
  f32 hook_y;          // 0x2c
  union {
    u32 flags; // 0x30
    struct {
      u32 flat_hook : 1; // 0x30 bit 0
    };
  };
  i16 sfx; // 0x34
} ZIPUPSTATE;
