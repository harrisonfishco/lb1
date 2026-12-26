#pragma once

#include "../nu2api/numath/nuvec.h"

// TCS layout, from saga-pc legoapi/core/input/timer.h
struct TIMER_s { // size 0x10
  union {
    struct {
      f32 time_elapsed;             // 0x00
      f32 last_time_elapsed;        // 0x04
      f32 time_elapsed_mod_seconds; // 0x08
    };
    nuvec_s elapsed_components; // 0x00
  };
  i32 update_count; // 0x0c
};
typedef struct TIMER_s TIMER;

// GLOBAL: LEGOBATMAN 0x00a96020
extern TIMER_s GameTimer;
