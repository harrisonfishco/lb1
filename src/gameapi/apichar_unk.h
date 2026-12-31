// gameapi/apichar_unk.h: the table of loaded characters
// (apiobject_unk.cpp).

#pragma once

#include "../nu2api/nu2api_types.h"
#include "anim_unk.h"
#include "characterdata_unk.h"

// A loaded animation, shared by the models that name it.
struct APIANIMATION_s { // size 0x34
  char name[0x30];
  void *data; // 0x30
};

struct APICHARSYS_s {
  i32 character_count;        // 0x00
  i32 model_capacity;         // 0x04
  i32 model_id_capacity;      // 0x08
  i32 permanent_model_count;  // 0x0c
  i32 loaded_model_count;     // 0x10
  i32 animation_capacity;     // 0x14
  CHARACTERMODEL_s *models;   // 0x18
  i16 *playermodelids;        // 0x1c, by character id, -1 = not loaded
  CHARACTERDATA *char_data;   // 0x20, by character id
  APIANIMATION_s *animations; // 0x24
  i32 i28;                    // 0x28
  i32 animation_count;        // 0x2c
  i32 i30;                    // 0x30
  void *set_creature_lights;  // 0x34
};
extern APICHARSYS_s *apicharsys;
