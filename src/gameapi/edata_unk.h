// gameapi/edata_unk.h: one episode's record, as Episodes_ConfigureList
// (unk_00648920.cpp) reads it.

#pragma once

#include "../nu2api/nu2api_types.h"

struct AREADATA_s;

struct EDATA_s {
  i16 name_id;            // 0x00, into TTab, -1 = none
  i16 text_id;            // 0x02
  i16 area_ids[10];       // 0x04, into ADataList
  u8 area_count;          // 0x18
  u8 regular_areas;       // 0x19, without the bonus areas
  u8 index;               // 0x1a
  u8 flags;               // 0x1b
  AREADATA_s *intro_area; // 0x1c
};
extern EDATA_s *EDataList;
