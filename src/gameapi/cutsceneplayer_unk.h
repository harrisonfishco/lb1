#pragma once
// gameapi/cutsceneplayer_unk.h: CutScenePlayer and its clips.

#include "../nu2api/nucore/common.h"

// names from saga-pc legoapi/cutscenes/cutscenes.h
typedef struct cut_player_clip_config_s { // size 0x48
  i16 level_id;                           // 0x00
  u8 type;                                // 0x02
  i8 guest_episode;                       // 0x03
  char name[64];                          // 0x04
  i16 text_id;                            // 0x44
  i8 movie;                               // 0x46
  i8 b47;                                 // 0x47
} CUT_PLAYER_CLIP_CONFIG;
typedef struct CUT_PLAYER_ACTIVE { // size 0x28
  CUT_PLAYER_CLIP_CONFIG *clips;   // 0x00
  CUT_PLAYER_CLIP_CONFIG *active;  // 0x04
  u16 clip_count;                  // 0x08
  u8 b0a;                          // 0x0a, saga: i16 return_door
  u8 pad0b;
  i16 *clip_text;   // 0x0c
  i16 *intro_text;  // 0x10
  i16 *midtro_text; // 0x14
  i16 *outro_text;  // 0x18
  i16 *ending_text; // 0x1c
  i16 *text20;      // 0x20
  i16 *text24;      // 0x24
} CUT_PLAYER_ACTIVE;

extern CUT_PLAYER_ACTIVE *CutScenePlayer;
