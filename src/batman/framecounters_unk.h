#pragma once

#include "../nu2api/nucore/common.h"

// TCS layout, from saga-pc legoapi/core/input/timing.h
typedef struct main_frame_counters_s { // size 0x5
  i8 warmup_frame;                     // 0x0
  i8 every_frame;                      // 0x1
  i8 alternate_frame;                  // 0x2
  i8 third_frame;                      // 0x3
  i8 fourth_frame;                     // 0x4
} MAINFRAMECOUNTERS;

extern MAINFRAMECOUNTERS MainFrameCounters;
