// batman/cinfoentry_unk.h: the character info table's entry.

#pragma once

#include "../nu2api/nu2api_types.h"

struct CInfoEntry {
  char pad0[8];
  u64 flags;
};
