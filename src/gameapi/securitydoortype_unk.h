// gameapi/securitydoortype_unk.h: SECURITYDOORTYPE_s, one kind of security
// door.

#pragma once

#include "../nu2api/nucore/common.h"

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
  i16 sfx[2]; // 0x80
  f32 unk84;
  f32 unk88;
};
typedef struct SECURITYDOORTYPE_s SECURITYDOORTYPE;
