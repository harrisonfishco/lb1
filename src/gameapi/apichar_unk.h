// gameapi/apichar_unk.h: the character data records.

#pragma once

#include "../nu2api/nu2api_types.h"

struct Unk_GameObject54_24;

struct APICHARDATA_s {
  u8 pad0[4];
  u32 model_flags; // 0x04, 0x200 = goody, 4 = baddy
  u8 pad8[0x24 - 8];
  Unk_GameObject54_24 *character; // 0x24
  u8 pad28[0x30 - 0x28];
  f32 collision_radius; // 0x30
  u8 pad34[0x48 - 0x34];
};
