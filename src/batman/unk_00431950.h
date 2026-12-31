#pragma once

#include "../gameapi/cheat_types.h"
#include "../gameapi/securitydoortype_unk.h"
#include "../nu2api/nucore/common.h"
#include "gamesave_unk.h"

struct Trailer004b01d0 {
  char *name;
  i16 *text_id;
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

struct Unk5a6490Entry {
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

struct Unk5a6490Block {
  Unk5a6490Entry *entries;
};

struct Unk004e59a0Ent {
  i16 id;
  u8 b2;
  i8 b3;
  void *area;
  u32 f8;
};
