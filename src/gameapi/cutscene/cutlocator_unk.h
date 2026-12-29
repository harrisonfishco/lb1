// gameapi/cutscene/cutlocator_unk.h: cut_load_locator_s.

#pragma once

#include "../../nu2api/nu2api_types.h"

typedef struct cut_load_locator_s {       // size 0x64
  NUMTX matrix;                           // 0x00
  NUVEC pivot;                            // 0x40
  f32 scale;                              // 0x4c
  struct NUANIMDATA2_SKELETAL *animation; // 0x50
  u32 unknown_54;                         // 0x54
  u8 flags;                               // 0x58
  u8 type_index;                          // 0x59
  u8 joint_index;                         // 0x5a
  u8 tracks_self;                         // 0x5b
  u8 unknown_5c[8];                       // 0x5c
} CUT_LOAD_LOCATOR;
