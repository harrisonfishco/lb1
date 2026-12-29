// gameapi/cheatsystem_unk.h: the cheat list.

#pragma once

#include "../nu2api/nu2api_types.h"

struct CHEATENTRY_s;

typedef struct CHEATSYSTEM_s {
  CHEATENTRY_s *cheats; // 0x00
  i32 cheats_count;     // 0x04
  i32 i08;              // 0x08
  u32 pad0c;
  unsigned __int64 flags; // 0x10
} CHEATSYSTEM_s;
