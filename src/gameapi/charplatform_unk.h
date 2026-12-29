// gameapi/charplatform_unk.h: platforms on characters.

#pragma once

#include "../nu2api/nu2api_types.h"

struct CHARPLATFORM_s {
  nuhspecial_s special; // 0x00
  i16 object_id;        // 0x0c
  i16 platform_id;      // 0x0e
  GameObject_s *object; // 0x10
};

struct CHARPLATFORMSYS_s {
  nugscn_s *scene; // 0x00
  i32 platform_count;
  CHARPLATFORM_s platforms[1];
};
