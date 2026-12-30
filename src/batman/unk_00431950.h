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

struct Unk5a64b0Entry {
  char *name;
  i32 i04;
  i32 i08;
  f32 f0c;
  i32 i10;
  i32 i14;
  i32 i18;
  i32 i1c;
  i32 a20[5];
  i32 a34[5];
  i32 a48[5];
  i32 a5c[4];
  struct {
    i32 id;
    f32 v[4];
  } pos[2];
  i32 name1;
  i32 name2;
  i16 sfx1;
  i16 sfx2;
};

struct Unk5a64b0Block {
  Unk5a64b0Entry *entries;
};

// An entry of the table Unk_InitItemTable works on.
struct Unk00937608Item {
  char *name;
  char *name2;
  char *model;
  char *kind;
  i16 *text_id;
  i32 i14;
  i8 c18[2];
  i16 s1a;
  u32 colour1[4];
  u32 u2c;
  u32 colour2[4];
  i32 i40;
  i32 i44;
  i16 id1;
  i16 id2;
  u8 index;
};

struct Unk004e59a0Ent {
  i16 id;
  u8 b2;
  i8 b3;
  void *area;
  u32 f8;
};

// TCS layout, from saga-pc legogame/game.h
struct EPISODESAVE_s {         // size 0xc
  f32 superstory_time_limit;   // 0x0
  i32 superstory_score_target; // 0x4

  union { // size 0x4
    u32 flags;

    struct {                  // size 0x4
      u8 superstory_complete; // 0x8
      u8 reserved_0x9[3];     // 0x9
    };
  }; // 0x8
};
