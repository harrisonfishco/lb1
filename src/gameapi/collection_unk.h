// gameapi/collection_unk.h: COLLECTION_s, a page of characters or vehicles to
// buy or pick (the Mac's Collection).

#pragma once

#include "../nu2api/nucore/common.h"

struct COLLECTID { // size 0x1c
  i16 id;          // 0x00
  u8 type;         // 0x02
  u8 area_index;   // 0x03
  u32 price;       // 0x04
  u8 flags; // 0x08, 1: debug only, 2: sold in the shop, 4: counts towards
            // completion
  u8 pad9;  // 0x09
  u16 gold_bricks; // 0x0a

  union { // size 0x10
    char cheat_code[16];

    struct {               // size 0x10
      u8 grid_reserved[8]; // 0x0c
      f32 grid_x;          // 0x14
      f32 grid_y;          // 0x18
    };
  }; // 0x0c
};

struct COLLECTION_s { // size 0x18
  COLLECTID *list;    // 0x00
  u16 columns;        // 0x04
  u16 count;          // 0x06
  void *title;        // 0x08
  char *name;         // 0x0c
  f32 scale;          // 0x10, of the icons
  u16 unlisted;       // 0x14
  u8 flags;           // 0x16
  u8 pad17;
};
