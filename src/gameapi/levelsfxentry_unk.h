// gameapi/levelsfxentry_unk.h: one sound of a level.

#pragma once

#include "../nu2api/nu2api_types.h"
#include "../nu2api/numath/nuvec.h"

struct LEVELSFXENTRY_s {
  nuvec_s position; // 0x00
  i16 id;           // 0x0c
  u8 references;    // 0x0e
  u8 pad0f;
};
