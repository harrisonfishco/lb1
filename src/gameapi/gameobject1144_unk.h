// gameapi/gameobject1144_unk.h: what GameObject_s points to at 0x1144.

#pragma once

#include "../nu2api/nu2api_types.h"

struct Unk_GameObject1144 {
  u8 pad0[0x10];
  i16 *p10;    // 0x10, text id of the " (...)" suffix
  i32 flags14; // 0x14
};
