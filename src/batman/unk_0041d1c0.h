#pragma once

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"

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

struct AISYS_s;

struct Unk0042Area {
  char pad0[0x7c];
  u32 flags; // 0x7c
};

struct Unk0042World {
  char pad0[0x12c];
  void *level;       // 0x12c
  Unk0042Area *area; // 0x130
  char pad134[4];
  void *debris; // 0x138
  char pad13c[0x2af4 - 0x13c];
  void *rtl_set; // 0x2af4
  char pad2af8[0x2bf8 - 0x2af8];
  AISYS_s *ai_sys; // 0x2bf8
};
