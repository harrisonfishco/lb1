#pragma once
// batman/tempoptions_unk.h: the options being edited, a copy of the options in
// the game save. Defined in unk_00431950.cpp.

#include "../nu2api/nucore/common.h"

struct Save4_00434120 { // size 0x10
  i32 a;                // 0x00
  u8 sound_volume;      // 0x04
  u8 music_volume;      // 0x05
  u8 master_volume;     // 0x06
  u8 music_enabled;     // 0x07
  i32 c;                // 0x08
  u8 widescreen;        // 0x0c
  u8 padd[3];
};

// GLOBAL: LEGOBATMAN 0x009c59f0
extern Save4_00434120 TempOptions;
