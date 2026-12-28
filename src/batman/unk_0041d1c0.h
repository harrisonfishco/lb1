#pragma once

#include "../nu2api/nucore/common.h"

struct COLLECTID;

struct COLLECTION_s {
  struct COLLECTID *list; // 0x00
  u16 count_x;            // 0x04
  u16 count_y;            // 0x06
  u8 pad8[0x10 - 0x8];
  f32 unknown_10; // 0x10
  f32 unknown_14; // 0x14
};

struct ShopSrc;

struct UnkCollection4f7920 {
  ShopSrc *list;
  u16 columns, count;
  u8 pad08[0x16 - 8];
  u8 flags;
  u8 pad17;
};

struct Unk42d220Score {
  i32 coins;
  i32 pad4;
  u16 last_coin; // 8
  char padA[0x10 - 0xa];
};
