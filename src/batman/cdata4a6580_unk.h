// batman/cdata4a6580_unk.h: Unk4a6580Cdata.

#pragma once

#include "../nu2api/nu2api_types.h"

struct Unk4a84c0Cd2;

struct Unk4a6580Cdata {
  u32 f0;
  u32 flags;
  u32 f8;
  u32 fc;
  i32 f10;
  u8 pad14[0x24 - 0x14];
  Unk4a84c0Cd2 *p24;
  u8 pad28[0x34 - 0x28];
  f32 f34;
  u8 pad38[0x48 - 0x38];
};
