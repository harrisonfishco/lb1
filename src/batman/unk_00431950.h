#pragma once

#include "../gameapi/cheat_types.h"
#include "../nu2api/nucore/common.h"

struct Trailer004b01d0 {
  char *name;
  i16 *text_id;
};

struct SECURITYDOORTYPE_s {
  char *name; // 0x00
  u16 unk04;
  i16 anim0; // 0x06
  u16 unk08;
  i16 anim1;
  u16 unk0c;
  i16 anim2;
  u16 unk10;
  i16 anim3;
  u16 unk14;
  i16 anim4; // 0x16
  u16 unk18;
  u16 unk1a;
  f32 unk1c[3];
  f32 unk28[3];
  f32 hold[3]; // 0x34
  i32 unk40;
  u32 type_flags;    // 0x44
  char *sfx_name[2]; // 0x48
  u16 unk50;
  i16 anim5;     // 0x52
  f32 offset[3]; // 0x54
  u16 unk60;
  u16 unk62;
  void *callback;  // 0x64
  void *callback2; // 0x68
  i32 unk6c;
  f32 unk70[4];
  u16 sfx[2]; // 0x80
  f32 unk84;
  f32 unk88;
};

struct nugscn_s;

struct Unk426270Sc {
  u8 type;
  char pad1[3];
  char *name;
};

struct LEVELSPLINE {
  struct nugscn_s **scene;
  const char *name;
  u16 min_points;
  u16 max_points;
  i16 level;
  i16 area;
};

struct CHEATENTRY_s {
  CHEAT_s *cheat;
  i32 price;
  char code[7];
  i8 b0f;
  char *name;
  i16 *text_id;
  u8 enabled;
  i8 b19;
};
