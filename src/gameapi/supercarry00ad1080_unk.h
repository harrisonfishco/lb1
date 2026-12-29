// gameapi/supercarry00ad1080_unk.h: the co-op carry slots.

#pragma once

#include "../nu2api/nu2api_types.h"

struct GameObject_s;

struct Unk00ad1080 {
  u8 active;
  u8 busy;
  u8 pad2[2];
  f32 f4;
  GameObject_s *p[2];
  void *blowup;
  nuvec_s position;
};
