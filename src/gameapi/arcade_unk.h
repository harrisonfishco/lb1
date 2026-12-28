// gameapi/arcade_unk.h: types of the hub's arcade.

#pragma once

#include "../nu2api/nu2api_types.h"

struct HubArcadeMode {
  i16 *text;
  u32 target;
  u32 flags;
};

struct HubArcadeEntry {
  i16 *text;
  i8 index;
  u8 count;
};
