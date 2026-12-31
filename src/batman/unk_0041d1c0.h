#pragma once

#include "../gameapi/collection_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"

struct Unk42d220Score {
  i32 coins;
  i32 pad4;
  u16 last_coin; // 8
  char padA[0x10 - 0xa];
};

struct AISYS_s;
