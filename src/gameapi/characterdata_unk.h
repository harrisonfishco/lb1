// gameapi/characterdata_unk.h: CHARACTERDATA.

#pragma once

#include "../nu2api/nu2api_types.h"
#include "gamecharacterdata_unk.h"

struct CHARACTERANIM_s;
struct GameObject_s;

struct CHARACTERDATA {
  i32 name_id; // 0x00
  union {
    u32 model_flags; // 0x04
    u8 b4;           // 0x04 low byte
    struct {
      u32 : 5;
      u32 protocol : 1; // 0x04 bit 5
      u32 : 7;
      u32 vehicle : 1; // 0x04 bit 13
      u32 : 5;
      u32 untargetable : 1; // 0x04 bit 19
    };
  };
  char *dir;                             // 0x08
  char *file;                            // 0x0c
  CHARACTERANIM_s *animations;           // 0x10
  i16 animation_count;                   // 0x14
  i16 icon_model;                        // 0x16
  void (*move_fn)(GameObject_s *object); // 0x18
  void *animate_fn;                      // 0x1c
  void *post_animate_fn;                 // 0x20
  GAMECHARACTERDATA_s *game_character;   // 0x24
  void *effects;                         // 0x28
  f32 scaled_radius;                     // 0x2c
  f32 collision_radius;                  // 0x30
  f32 bottom;                            // 0x34
  f32 top;                               // 0x38
  f32 model_scale;                       // 0x3c
  u32 ai_path_capabilities;              // 0x40
  u32 extra_flags;                       // 0x44
};
extern CHARACTERDATA *CDataList; // by character id
