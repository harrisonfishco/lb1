// gameapi/hint_unk.h: HINT_s.

#pragma once

#include "../nu2api/nu2api_types.h"

struct HINT_s {
  i16 id; // 0x00
  u8 pad2[0x16 - 2];
  u8 b16; // 0x16
};
