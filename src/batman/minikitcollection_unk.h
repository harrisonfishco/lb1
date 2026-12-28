#pragma once

#include "../nu2api/nucore/common.h"

struct HubCollectionView { // size 0x18, a COLLECTION_s
  void *list;
  u16 pad4;
  u16 count;
  u8 pad8[0x18 - 0x8];
};
