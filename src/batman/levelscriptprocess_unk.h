// batman/levelscriptprocess_unk.h: LEVELSCRIPTPROCESS_s, a level's AI script
// (WORLDINFO_s::processors, 0xdc bytes each).

#pragma once

#include "../gameapi/ai/aisys_unk.h"
#include "../nu2api/nucore/common.h"

struct LEVELSCRIPTPROCESS_s {
  char name[0x10]; // 0x00
  union {
    AISCRIPTPROCESS_s processor; // 0x10
    u8 pad10[0xcc];
  };
};
