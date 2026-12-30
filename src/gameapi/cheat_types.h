#pragma once

#include "../nu2api/nucore/common.h"

typedef struct CHEAT_s {
  char *name;
  i16 *text_id; // the menu name
  unsigned __int64 flags;
} CHEAT_s;

// A cheat as the shop and the red bricks sell it.
struct CHEATENTRY_s {
  CHEAT_s *cheat;
  i32 price;
  char code[7];
  i8 b0f;
  char *name;
  i16 *text_id;
  u8 enabled;
  i8 b19;
};
