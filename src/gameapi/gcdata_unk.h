#pragma once

#include "../nu2api/nucore/common.h"

typedef struct GCDATA_s { // size 0x240
  void *f000;
  struct CHARLAYER_s *layers; // 0x04
  char *layer_lookup;         // 0x08
  i32 f00c[2];
  u32 icon_special[3]; // 0x14, nuhspecial_s of the icon scene
  f32 f020[4];
  i32 f030;
  i32 f034[6];
  f32 f04c[4];
  i32 f05c[4];
  u32 f06c;
  i32 f070[2];
  f32 f078[4];
  i32 f088[4];
  u32 f098;
  i32 f09c;
  f32 f0a0[31];
  i32 f11c;
  f32 f120[3];
  f32 f12c[4];
  u32 flags13c;  // 0x13c
  u32 abilities; // 0x140
  u32 flags144;  // 0x144, 0x400: has a character scene
  i32 f148;
  u32 flags_lo : 13; // 0x14c
  u32 floating : 1;
  u32 flying : 1;
  u32 flags_hi : 17;
  i32 f150;
  i32 f154[5];
  f32 f168[10];
  i32 f190;
  i16 f194[34];
  i16 f1d8;
  i16 f1da;
  i16 f1dc[18];
  i8 f200[4];
  i16 f204[16];
  i16 f224;
  i16 f226;
  i8 f228[3];
  i8 movement_type; // 0x22b
  i8 f22c[4];
  i32 f230;
  u8 f234[4];
  u16 f238;
  u16 f23a;
  u8 layer_count; // 0x23c
  u8 f23d[3];
} GCDATA;
