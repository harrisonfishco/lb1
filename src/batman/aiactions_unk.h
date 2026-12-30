#pragma once

#include "../nu2api/nucore/common.h"

struct GameObject_s;

struct Unk448a10Ent {
  GameObject_s *obj;
  f32 distance;
};

struct Unk448a10Row {
  Unk448a10Ent ents[17];
};
