// What a player keeps between levels (saga: players.h).

#pragma once

#include "../nu2api/nucore/common.h"

typedef struct PLAYERPROGRESS_s { // size 0x14
  i32 coins;                      // 0x00
  u16 helmet;                     // 0x04
  u8 active;                      // 0x06
  u8 weapon_out;                  // 0x07
  u8 hitpoints;                   // 0x08
  u8 saved_hitpoints;             // 0x09
  u8 jump_variant;                // 0x0a
  u8 pad0b;
  f32 powerup_time;  // 0x0c
  i32 attract_count; // 0x10
} PLAYERPROGRESS;

// GLOBAL: LEGOBATMAN 0x00ab3658
extern PLAYERPROGRESS PlayerProgress[8];
