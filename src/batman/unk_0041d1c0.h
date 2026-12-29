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

struct Unk0042Char24 {
  char pad0[0xb0];
  f32 run_speed; // 0xb0
};

struct Unk0042Char {
  char pad0[0x24];
  Unk0042Char24 *game; // 0x24
};

struct Unk0042Obj {
  char pad0[0x54];
  Unk0042Char *character; // 0x54
  u16 f58;
  u16 f5a;
  nuvec_s position; // 0x5c
  nuvec_s velocity; // 0x68
  char pad74[0x80 - 0x74];
  nuvec_s collision_position; // 0x80
  nuvec_s start_position;     // 0x8c
  nuvec_s initial_position;   // 0x98
  char pada4[0x1b4 - 0xa4];
  nuvec_s last_safe_position; // 0x1b4
  char pad1c0[0x1cc - 0x1c0];
  nuvec_s respawn_position; // 0x1cc
  f32 respawn_timer;        // 0x1d8
  char pad1dc[0x1e0 - 0x1dc];
  f32 radius; // 0x1e0
  char pad1e4[0x1f8 - 0x1e4];
  u32 flags1f8;
  u32 flags1fc;
  char pad200[0x246 - 0x200];
  u16 angle; // 0x246
  char pad248[0x254 - 0x248];
  u8 draw_result; // 0x254
  char pad255[0x334 - 0x255];
  i32 area334;
  i32 locator338;
  char pad33c[0x344 - 0x33c];
  u8 area; // 0x344
  char pad345[0x3c8 - 0x345];
  u8 creature_index; // 0x3c8
  char pad3c9[0x444 - 0x3c9];
  i32 creature_set; // 0x444
  char pad448[0x9db - 0x448];
  i8 context; // 0x9db
  char pad9dc[0x9ed - 0x9dc];
  u8 tag_flags; // 0x9ed
  char pad9ee[0x1158 - 0x9ee];
  void *takeover; // 0x1158
  char pad115c[0x128c - 0x115c];
  nuvec_s reset_velocity; // 0x128c
  char pad1298[0x1580 - 0x1298];
  u32 flags1580;
  char pad1584[0x15b0 - 0x1584];
  u16 f15b0;
  char pad15b2[0x1608 - 0x15b2];
  nuvec_s ai_update_position; // 0x1608
};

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
