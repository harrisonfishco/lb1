// gameapi/gizmopickup_unk.h: GIZMOPICKUPSYS_s.

#pragma once

#include "../nu2api/nu2api_types.h"

struct GIZMOPICKUPSYS_s {
  GIZMOPICKUPTYPE_s *types; // 0x00
  u8 pad4[0x8 - 0x4];
  u16 count; // 0x08
  u8 pada;
  i8 type_b; // 0x0b
  i8 type_c; // 0x0c
  i8 type_d; // 0x0d
  i8 type_e; // 0x0e
};
