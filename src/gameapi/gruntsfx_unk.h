// gameapi/gruntsfx_unk.h: types of the character and level sound tables.

#pragma once

#include "../nu2api/nu2api_types.h"
#include "../nu2api/numath/nuvec.h"

struct LEVELSFXENTRY_s {
  nuvec_s position; // 0x00
  i16 id;           // 0x0c
  u8 references;    // 0x0e
  u8 pad0f;
};

struct GruntGameCharacter_s {
  u8 pad0[0x13c];
  u32 flags13c; // 0x13c
  u8 pad140[0x14c - 0x140];
  u32 flags14c; // 0x14c
  u8 pad150[0x1a0 - 0x150];
  i16 sfx_die;    // 0x1a0
  i16 sfx_hurt;   // 0x1a2
  i16 sfx_doomed; // 0x1a4
  i16 sfx_grunt;  // 0x1a6
  u8 pad1a8[0x1ba - 0x1a8];
  i16 s1ba; // 0x1ba, PlayLandSfx: per-character land sfx ids (-1 = none)
  i16 s1bc; // 0x1bc
  i16 s1be; // 0x1be
  i16 s1c0; // 0x1c0
};

struct GruntCharacterData_s {
  u8 pad0[4];
  u32 model_flags; // 0x04
  u8 pad8[0x24 - 8];
  GruntGameCharacter_s *game_character; // 0x24
};

struct RepeatSfx {
  i16 sfx_id;           // 0x0
  char state;           // 0x2
  char plays_remaining; // 0x3
  f32 timer;            // 0x4
  f32 interval;         // 0x8
  nuvec_s *position;    // 0xc
};
