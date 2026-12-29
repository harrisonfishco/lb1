// gameapi/minikit_unk.h: MINIKIT.

#pragma once

#include "../nu2api/nu2api_types.h"

struct HUBMINIKITPIECE_s;

struct MINIKIT {
  nugscn_s *gscn;            // 0x00
  HUBMINIKITPIECE_s *pieces; // 0x04
  u8 piece_count;            // 0x08
  i8 field_0x9;              // 0x09
  i16 id;                    // 0x0a
  nuhspecial_s shadow;       // 0x0c
};
