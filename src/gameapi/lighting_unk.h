#pragma once

#include "../nu2api/nucore/common.h"

struct CollectId00434630;

struct Collection00434630 { // size 0x18, a COLLECTION_s
  CollectId00434630 *list;
  u16 pad4;
  u16 count;
  u8 pad8[0x18 - 0x8];
};
