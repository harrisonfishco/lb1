#pragma once
// gameapi/area_unk.h: one area's record, ADataList[i] (size 0xbc, LoadAreaData
// and Area_* in area_unk.cpp). Only offsets the matched code reads are named,
// the rest is padding. saga-pc's AREA_DATA (legoapi/lib/hub.h, size 0x9c) is
// NOT this layout: TCS has a u16 flags at 0x7a and index/level_count at
// 0x7c/0x7d; Batman has a u32 flags at 0x7c and index/level_count at
// 0x84/0x85. Starting at 0x84 the TCS fields sit 8 bytes later here
// (challenge_trial_time 0x84 -> 0x8c, minikit_id 0x8a -> 0x92), but not
// all the way down (i98 is at 0x98, not 0xa4), so don't copy saga's names for
// the tail without a read that proves the offset.

#include "../nu2api/nucore/common.h"

struct AREACUTSCENECHARACTER {
  i16 id;     // 0x0
  i16 player; // 0x2, the player whose model it uses
};

typedef struct AREADATA_s {
  char dir[0x40];       // 0x00
  char file[0x20];      // 0x40
  i16 levels[0xc];      // 0x60, level ids into LDataList
  i16 name_id;          // 0x78, of its name in TTab
  u8 minikits_required; // 0x7a, before it can be played
  u8 pad7b;
  u32 flags;              // 0x7c, bit 0x40: keep area models in cutscenes
  f32 object_scale;       // 0x80, ScaleGameObject's radius multiplier
  u8 index;               // 0x84
  u8 level_count;         // 0x85
  i8 cheat;               // 0x86, index of the red brick's cheat
  u8 super_counter_count; // 0x87
  struct SUPERCOUNTER *super_counters; // 0x88
  u16 challenge_trial_time;            // 0x8c
  i8 episode_index; // 0x8e, -1: in none; set by InitGameAfterConfig
  u8 area_index;    // 0x8f, its place in that episode
  i16 s90;          // 0x90, starts as -1
  i16 minikit_id;   // 0x92
  i16 boss_id;      // 0x94
  u8 pad96[2];
  u32 true_hero_targets[2];    // 0x98, indexed by FreePlay (TrueHeroBarActive)
  i16 text_id;                 // 0xa0, the first line of its story text
  u8 text_line_count;          // 0xa2
  u8 cutscene_character_count; // 0xa3
  struct AREACUTSCENECHARACTER *cutscene_characters; // 0xa4
  struct APICHARACTERMODELLIST_s *player_model_list; // 0xa8
  struct APICHARACTERMODELLIST_s *hub_model_list;    // 0xac
  struct PLAYERITEMTYPESYS_s *player_item_types;     // 0xb0
  u32 coin_total;                                    // 0xb4
  f32 icon_scale;                                    // 0xb8
} AREADATA;

// A name and where to put the area it names (Areas_FixUp).
struct AREAFIXUP {
  char *name;
  AREADATA **area;
};
