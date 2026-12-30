// batman/textcrawl_unk.h: textcrawl_s, one crawl of the opening text.

#pragma once

#include "../nu2api/nucore/common.h"

// TCS layout, from saga-pc legoapi/menus/core/text.h
typedef struct textcrawl_s { // size 0x10
  i16 *heading_text;         // 0x0
  i16 *vehicle_bonus_text;   // 0x4
  i16 *character_bonus_text; // 0x8
  u8 paragraph_count;        // 0xc
  i8 area;                   // 0xd
  u8 unknown_0e[2];          // 0xe
} TEXTCRAWL;
