#pragma once

#include "../../nu2api/nucore/common.h"

struct CutDrawSystem {
  void *cheat; // 0x00
  u32 pad4;
  i16 object_id;    // 0x08
  u8 normal_layers; // 0x0a
};

extern u8 CutSceneCameraCTRL;
