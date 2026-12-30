// What the status screens after a level show.

#pragma once

#include "../nu2api/nucore/common.h"
#include "edata_unk.h"

struct StatusPacket64d2c0 {
  void *lsw_packet;
  i32 (*init_callback)(void *world, StatusPacket64d2c0 *p);
  void *callback_08;
  void *callback_0c;
  void *callback_10;
  void (*area_callback)(struct StatusAreaData64d2c0 *area); // 0x14
  void (*completed_callback)(StatusPacket64d2c0 *p);        // 0x18
  void (*final_callback)(StatusPacket64d2c0 *p);            // 0x1c
  struct StatusAreaData64d2c0 *area;                        // 0x20
  struct EDATA_s *episode;                                  // 0x24
  u32 *score;                                               // 0x28
  struct MISSIONDATA_s *mission;                            // 0x2c
  char rumble0[0x14];                                       // 0x30
  char rumble1[0x14];                                       // 0x44
  f32 area_time;                                            // 0x58
  f32 collected_score;                                      // 0x5c
  f32 true_hero_target;                                     // 0x60
  f32 true_hero_percent;                                    // 0x64
  f32 previous_best_time;                                   // 0x68
  f32 new_best_time;                                        // 0x6c
  f32 elapsed_time;                                         // 0x70
  f32 f74;                                                  // 0x74
  u32 previous_best_score;                                  // 0x78
  u32 new_best_score;                                       // 0x7c
  u32 original_score;                                       // 0x80
  u32 reward_score;                                         // 0x84
  u32 time_reward_score;                                    // 0x88
  u32 final_reward_score;                                   // 0x8c
  u32 coins_remaining[2];                                   // 0x90
  u32 coins_collected[2];                                   // 0x98
  i32 new_minikits;                                         // 0xa0
  i32 fa4;                                                  // 0xa4
  i32 fa8;
  i16 player_models[2]; // 0xac
  u8 player_active[2];  // 0xb0
  u8 challenge_state;   // 0xb2
  u8 mission_state;     // 0xb3
  f32 superstory_time;  // 0xb4
  u32 superstory_score; // 0xb8
  union {               // 0xbc
    struct {
      u32 init : 1;
      u32 f1 : 1;
      u32 true_hero : 1;
      u32 next_in_chapter : 1;
      u32 minikit_gold : 1;
      u32 bonus_winner : 1;
      u32 free_play : 1;
      u32 vehicle : 1;
      u32 bonus : 1;
      u32 super_bonus : 1;
      u32 super_story : 1;
      u32 paused : 1;
      u32 f12 : 1;
    } flags;
    u32 flag_bits;
  };
  u8 status_flags;  // 0xc0
  u8 minikit_count; // 0xc1
  u8 fc2;           // 0xc2
  u8 minikit_max;   // 0xc3
  u8 fc4;           // 0xc4
  u8 stage_count;   // 0xc5
  i8 current;       // 0xc6
  char padc7[0xc9 - 0xc7];
  u8 newly_completed;       // 0xc9
  u8 previous_completion;   // 0xca
  u8 previous_gold_bricks;  // 0xcb
  u8 displayed_gold_bricks; // 0xcc
  u8 completion_shown;      // 0xcd
  i8 pending_area;          // 0xce
  char padcf[0xd6 - 0xcf];
  i8 stage_types[0x28];   // 0xd6
  u8 stage_enabled[0x28]; // 0xfe
  i8 chapter;             // 0x126
  char pad127;
  i16 area_id;   // 0x128
  i16 next_area; // 0x12a
  i8 episode_id; // 0x12c
  char pad12d[0x138 - 0x12d];
  struct Unk432ff0Stage *stage;        // 0x138
  struct Unk0064cdd0Entry *next_stage; // 0x13c
};

// GLOBAL: LEGOBATMAN 0x00ad18a8
extern StatusPacket64d2c0 g_unk00ad18a8;
