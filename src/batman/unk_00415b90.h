#pragma once

#include "../nu2api/nucore/common.h"

struct bolt_s;

struct BTFixUp_s {
  char *name;                     // 0x00
  i32 *id;                        // 0x04, receives the type id
  void (*fn[5])(struct bolt_s *); // 0x08
};

struct GizForceBoltSys {
  void *types;       // 0x00
  BTFixUp_s *fixups; // 0x04
  i32 count;         // 0x08
  void *fn[6];       // 0x0c
};
