#pragma once

#include "../nu2api/nucore/common.h"

// CHARCONTEXTINFO with its first 8 bytes named.
struct CharContextInit {
  char *name;
  i32 i04;
  unsigned __int64 flags;
};

struct SGO_Action_s {
  char *name;
  u32 flags;
};

struct EXTRAACTIONDATA_s {
  char *name; // 0x00
  i32 action; // 0x04
};
