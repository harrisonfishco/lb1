// gameapi/gizaimessage_unk.h: gizmo AI messages and specials.

#pragma once

#include "../nu2api/nu2api_types.h"
#include "../nu2api/nucore/nulist.h"

struct GAMEANIMSET_s;

typedef struct GIZSPECIAL_s {
  char name[0x20];         // 0x00
  GAMEANIMSET_s *anim_set; // 0x20
  u8 is_reversed : 1;      // 0x24
  u8 is_active : 1;        // 0x24 bit 1
  u8 pad25[3];
} GIZSPECIAL;

struct GIZAIMESSAGE_s {
  NULISTLNK links;     // 0x00
  char name[0x20];     // 0x08
  f32 value;           // 0x28
  i8 output_values[8]; // 0x2c
  i8 output_count;     // 0x34
  u8 field_0x35;
  u16 flags; // 0x36, bit 0 add as gizmo, bit 1 gizmo added
};
