#pragma once

#include "../nu2api/nucore/common.h"

typedef struct CHEAT_s {
  char *name;
  i16 *text_id; // the menu name
  unsigned __int64 flags;
} CHEAT_s;
