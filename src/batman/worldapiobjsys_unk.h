// batman/worldapiobjsys_unk.h: APIOBJECTSYS_s, the objects of a world.

#pragma once

#include "../nu2api/nucore/common.h"

struct APIOBJECTSYS_s {
  u32 object_size;                    // 0x00
  struct Unk_AIPacketObj *objects;    // 0x04, APIOBJECT_s
  unsigned __int64 line_of_sight[64]; // 0x08, bit per object index
  i32 los_cursor_source;              // 0x208
  i32 los_cursor_target;              // 0x20c
  u32 los_flags;                      // 0x210
  u32 pad214;
};
