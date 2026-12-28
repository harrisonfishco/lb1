#pragma once

#include "../nucore/common.h"

typedef struct nuwind_s {
  i32 texture_ids[8];  // 0x00
  i32 texture_ids2[8]; // 0x20
  u8 unk40[0x48 - 0x40];
  i32 current;                 // 0x48
  f32 unk4c;                   // 0x4c
  f32 unk50;                   // 0x50
  f32 phase;                   // 0x54
  f32 phase_speed_scale;       // 0x58
  f32 accumulated_time;        // 0x5c
  f32 scaled_accumulated_time; // 0x60
  f32 scale64;                 // 0x64
  f32 unk68;                   // 0x68
  f32 unk6c;                   // 0x6c
  f32 unk70;                   // 0x70
  f32 unk74;                   // 0x74
} NUWIND;
