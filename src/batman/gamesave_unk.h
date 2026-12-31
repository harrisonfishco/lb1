#pragma once
// batman/gamesave_unk.h: GAMESAVE_s, all that is kept of a game. Game_ is the
// one being played, WORLDINFO_s::saved_game the copy the hub makes before a
// cutscene; each module has a pointer to its own part (Game_AreaSave, ...).

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nucore/common.h"
#include "optionssave_unk.h"

// The parts and the name of a character made in the customiser.
struct CUSTOMISERSLOT_s { // size 0x3c
  u16 pieces[12];         // 0x00, by category
  char name[0x20];        // 0x18
  u8 use_saved_name;      // 0x38
  u8 b39;
  u8 b3a; // 0x3a
  u8 b3b;
};

struct SC_LEVELSAVE { // size 0x54, the minikits picked up in a level
  char minikit_names[10][8];
  u8 minikit_count; // 0x50
  u8 pad51[3];
};

// TCS layout, from saga-pc legogame/game.h
struct EPISODESAVE_s {         // size 0xc
  f32 superstory_time_limit;   // 0x0
  i32 superstory_score_target; // 0x4

  union { // size 0x4
    u32 flags;

    struct {                  // size 0x4
      u8 superstory_complete; // 0x8
      u8 reserved_0x9[3];     // 0x9
    };
  }; // 0x8
};

struct MISSIONSAVE_s { // size 0x64
  f32 best_times[20];
  u8 completed[20]; // 0x50
};

struct GAMESAVE_s { // size 0x7e18
  u8 b0;
  u8 adaptive_difficulty; // 0x01, 1 to 10
  u8 b2;
  u8 b3;
  OPTIONSSAVE_s options;          // 0x04
  SC_LEVELSAVE levels[365];       // 0x14
  AREASAVE_s areas[72];           // 0x77d8
  EPISODESAVE_s episodes[6];      // 0x7b38
  u32 shop_hints[2];              // 0x7b80, a bit per hint bought
  u32 shop_characters[4];         // 0x7b88
  u32 shop_cheats[3];             // 0x7b98
  u32 shop_gold_bricks[1];        // 0x7ba4
  u32 shop_suits[3];              // 0x7ba8
  u32 item_mask;                  // 0x7bb4
  u32 cheats_on[3];               // 0x7bb8
  u32 hints_done[3];              // 0x7bc4
  u32 coins;                      // 0x7bd0
  u16 completion_points;          // 0x7bd4
  u8 gold_bricks;                 // 0x7bd6
  u8 pad7bd7;                     // 0x7bd7
  u8 hub_flags;                   // 0x7bd8
  u8 b7bd9;                       // 0x7bd9
  u8 minikits_completed;          // 0x7bda
  u8 pad7bdb;                     // 0x7bdb
  u8 true_hero_count[2];          // 0x7bdc
  u8 pad7bde[2];                  // 0x7bde
  u8 minikits_bought;             // 0x7be0
  u8 b7be1;                       // 0x7be1
  u8 pad7be2[2];                  // 0x7be2
  f32 game_time;                  // 0x7be4
  CUSTOMISERSLOT_s customiser[2]; // 0x7be8
  MISSIONSAVE_s missions;         // 0x7c60
  u8 characters[0x7e0c - 0x7cc4]; // 0x7cc4, per character: 1 seen, 2 bought
  u8 longest_combo;               // 0x7e0c
  u8 pad7e0d[3];                  // 0x7e0d
  u16 super_counters[4];          // 0x7e10
};

extern GAMESAVE_s *Game_;
