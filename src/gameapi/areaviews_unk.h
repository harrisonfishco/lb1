// gameapi/areaviews_unk.h: views that the area loading files share.

#pragma once

#include "../nu2api/nu2api_types.h"

struct AreaLevelLoad {
  i16 level;  // 0x0
  i16 first;  // 0x2
  i16 second; // 0x4
  u8 story : 1;
  u8 freeplay : 1;
};
