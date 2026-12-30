// gameapi/gameobject1144_unk.h: what GameObject_s points to at 0x1144.

#pragma once

#include "../nu2api/nu2api_types.h"

struct Unk_GameObject1144 {
  u8 pad0[0xc];
  char *text; // 0x0c, part of the icon's name
  i16 *p10;   // 0x10, text id of the " (...)" suffix
  union {
    i32 flags14; // 0x14
    u8 b14;      // 0x14 low byte
    struct {
      u32 : 7;
      u32 b14_7 : 1; // 0x14 bit 7
    };
  };
  u8 pad18[0x1c - 0x18];
  u32 layer_masks[5]; // 0x1c, model layers to leave out
  u8 pad30[0x44 - 0x30];
  u32 character_flags; // 0x44
  u8 pad48[0x4c - 0x48];
  u8 b4c; // 0x4c
};
