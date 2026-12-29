// batman/optionssave_unk.h: OPTIONSSAVE_s.

#pragma once

#include "../nu2api/nu2api_types.h"

struct OPTIONSSAVE_s {
  i32 field_0;
  u8 sfx_volume;    // 0x4
  u8 music_volume;  // 0x5
  u8 master_volume; // 0x6
  u8 music_enabled; // 0x7
  i32 field_8;
  u8 widescreen; // 0xc
  u8 brightness; // 0xd, tenths
  u8 pade[2];
};
