// gameapi/levelprogress_unk.h: LEVELPROGRESS_s, what a level remembers of a
// visit (LevelProgressData, one per level of the area).

#pragma once

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"

struct LEVEL_PROGRESS_SCRIPT {
  char name[0x10];
  f32 params[4];
};

typedef struct LEVELPROGRESS_s {
  u8 scene_progress[0x2800]; // 0x0000
  u32 flags;                 // 0x2800
  u8 pad2804[4];
  u64 dead_creatures;     // 0x2808, a bit per GameObject (FUN_0041e450)
  NUVEC grabber_position; // 0x2810, y 2000000 = none
  u8 grabber_active;      // 0x281c
  u8 grabber_visible;     // 0x281d
  u8 pad281e[0x2824 - 0x281e];
  u32 cutscenes_seen;                // 0x2824, a bit per cutscene of the level
  LEVEL_PROGRESS_SCRIPT scripts[32]; // 0x2828
  u8 giz_flow[0x2e90 - 0x2c28];      // 0x2c28, FLOWPROGRESS
} LEVELPROGRESS;
