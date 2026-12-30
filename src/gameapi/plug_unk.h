// gameapi/plug_unk.h: PLUG_s, a socket that a carried blow-up is plugged into.

#pragma once

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"

typedef struct PLUG_s {
  char name[0x10];  // 0x00
  nuvec_s position; // 0x10
  u16 rotation_x;   // 0x1c
  u16 rotation_y;   // 0x1e
  u16 rotation_z;   // 0x20
  u16 mask;         // 0x22, which blow-ups fit
  u16 s24;          // 0x24
  union {
    u8 flags; // 0x26
    struct {
      u8 active : 1;  // 0x26
      u8 visible : 1; // 0x26 bit 1
      u8 plugged : 1; // 0x26 bit 2
      u8 b3 : 1;      // 0x26 bit 3
    };
  };
  u8 pad27;
  i32 blowup_index; // 0x28
  u16 plugged_mask; // 0x2c, of the one in it, 0 = free
  u8 pad2e[0x3c - 0x2e];
  f32 pulse;  // 0x3c, how much it pulses while a player carries one
  f32 radius; // 0x40
} PLUG;
typedef struct PLUGSYS_s {
  PLUG *plugs; // 0x00
  i32 count;   // 0x04
} PLUGSYS;
