// gameapi/gameobject1144_unk.h: the suits, the table of them, and what
// GameObject_s points to at 0x1144: the suit the character wears.

#pragma once

#include "../nu2api/nu2api_types.h"

struct SUIT_s {          // size 0x50
  char *character;       // 0x00
  char *other_character; // 0x04
  char *name;            // 0x08
  char *text;            // 0x0c, part of the icon's name
  i16 *p10;              // 0x10, text id of the " (...)" suffix
  union {
    i32 flags14; // 0x14
    u8 b14;      // 0x14 low byte
    struct {
      u32 : 7;
      u32 b14_7 : 1; // 0x14 bit 7
    };
  };
  u8 type;                  // 0x18
  char key;                 // 0x19
  i16 model_id;             // 0x1a
  u32 layer_masks[5];       // 0x1c, model layers to leave out
  u32 other_layer_masks[4]; // 0x30
  i32 i40;                  // 0x40
  u32 character_flags;      // 0x44
  i16 character_id;         // 0x48
  i16 other_character_id;   // 0x4a
  u8 b4c;                   // 0x4c, index in the table
};

struct SUITTABLE_s {
  SUIT_s *items;
  i32 count;
};
