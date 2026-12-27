#pragma once

#include "../../nucore/common.h"

// The per-frame draw counters PcFrameStatsReset clears.
struct PC_FRAME_STATS {           // size 0x48
  i32 scene_gobjs;                // 0x00
  i32 scene_gobjs_drawn;          // 0x04
  i32 blank_gobjs_drawn;          // 0x08
  i32 geoms_drawn;                // 0x0c
  u32 pad10[4];                   // 0x10
  i32 opaque_geoms_drawn;         // 0x20
  i32 trans_geoms_drawn;          // 0x24
  i32 primitive_calls;            // 0x28
  i32 indexed_primitive_calls;    // 0x2c
  i32 primitive_up_calls;         // 0x30
  i32 indexed_primitive_up_calls; // 0x34
  u32 pad38[4];                   // 0x38
};

// GLOBAL: LEGOBATMAN 0x009d1054
extern PC_FRAME_STATS PcFrameStats;
