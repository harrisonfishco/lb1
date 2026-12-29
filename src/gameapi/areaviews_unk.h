// gameapi/areaviews_unk.h: views that the area loading files share.

#pragma once

#include "../nu2api/nu2api_types.h"

struct nupad_s;

struct AreaCharInfoView {
  u8 pad000[0x13c];
  u32 flags13c; // 0x13c
  u8 pad140[0x236 - 0x140];
  i8 b236; // 0x236
};

struct AreaCharDataView {
  u8 pad00[4];
  u32 model_flags; // 0x04
  u8 pad08[0x24 - 8];
  AreaCharInfoView *p24; // 0x24
};

struct AreaPadView {
  nupad_s *pad0;
};

struct AreaDeflectView {
  u8 pad00[0x14];
  u8 b14; // 0x14
};

struct AreaLevelLoad {
  i16 level;  // 0x0
  i16 first;  // 0x2
  i16 second; // 0x4
  u8 story : 1;
  u8 freeplay : 1;
};
