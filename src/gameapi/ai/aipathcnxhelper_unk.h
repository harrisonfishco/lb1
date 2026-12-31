// gameapi/ai/aipathcnxhelper_unk.h: AIPATHCNXHELPER_s, how a character crosses
// one path connection, and the table of a level's.

#pragma once

#include "../../nu2api/nucore/common.h"

struct AIPATHCNXHELPER_s {
  i32 id;         // 0x00, the connection
  i32 targets[2]; // 0x04, by direction
  u8 b0c;         // 0x0c, the direction, 0xff: both
  u8 type;        // 0x0d
  u8 mode;        // 0x0e
  u8 pad0f;
  f32 jump_off_dy; // 0x10
};
// "Sys" as in AIPathCnxHelperSys_AddHelper.
struct AIPATHCNXHELPERSYS_s {
  i16 max;                    // 0x00
  i16 count;                  // 0x02
  AIPATHCNXHELPER_s *helpers; // 0x04
};
