// batman/gameai_unk.h: types that gameai_unk.cpp and aiactions_unk.cpp both
// use.

#pragma once

#include "../gameapi/ai/aisys_unk.h"
#include "../nu2api/nu2api_types.h"
#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/nulist.h"
#include "../nu2api/numath/nuvec.h"

struct nugscn_s;
struct AiAlertObj;

// TCS layout, from saga-pc legoapi/characters/core/characters.h
typedef struct apicharactermodellist_s { // size 0x4
  i16 model_id;                          // 0x0
  i16 count;                             // 0x2
} APICHARACTERMODELLIST;

struct UnkAIArea {
  u8 pad[0x10];
  NUVEC position;
  f32 half_width;
  f32 height;
  f32 half_depth;
  i16 rotation;
};

// TCS layout, from saga-pc AIPACKET
struct AiAlertPacket {
  char pad0[0xd4];
  AiAlertObj *nearest_opponent;         // 0xd4
  f32 nearest_opponent_metric;          // 0xd8
  AiAlertObj *pending_nearest_opponent; // 0xdc
  f32 pending_nearest_metric;           // 0xe0
  AiAlertObj *opponent;                 // 0xe4
  f32 opponent_metric;                  // 0xe8
  AiAlertObj *pending_opponent;         // 0xec
  f32 pending_opponent_metric;          // 0xf0
  char padf4[0x1f0 - 0xf4];
  u32 : 11;
  u32 opponent_is_a_threat : 1;         // 0x1f0 bit 11
  u32 pending_opponent_is_a_threat : 1; // 0x1f0 bit 12
  u32 : 1;
  u32 draws_attention : 1; // 0x1f0 bit 14
  u32 : 2;
  u32 needs_line_of_sight : 1; // 0x1f0 bit 17
  u32 : 14;
};

struct AiAlertObj {
  AiAlertObj *owner; // 0x0, the object itself
  AiAlertPacket *ai; // 0x4
  char pad8[0x54 - 8];
  struct {
    char pad0[4];
    u32 : 19;
    u32 untargetable : 1; // 0x4 bit 19
    u32 : 12;
    char pad8[0x24 - 8];
    struct {
      char pad0[0x13c];
      u32 flags;
    } *p;
  } *p54;
  char pad58[0x5c - 0x58];
  nuvec_s position; // 0x5c
  char pad68[0x80 - 0x68];
  nuvec_s collision_position; // 0x80
  char pad8c[0x1f8 - 0x8c];
  u32 flags1f8;
  union {
    u32 flags1fc;
    struct {
      u32 : 7;
      u32 is_player : 1; // 0x1fc bit 7
      u32 : 4;
      u32 is_character : 1; // 0x1fc bit 12
      u32 : 19;
    };
  };
  char pad200[0x230 - 0x200];
  f32 view_distance;           // 0x230
  f32 hear_distance;           // 0x234
  f32 max_view_height;         // 0x238
  f32 min_view_height;         // 0x23c
  f32 ai_visibility_extension; // 0x240
  char pad244[0x259 - 0x244];
  u8 object_id; // 0x259
  char pad25a[0x270 - 0x25a];
  u64 awareness; // 0x270
  char pad278[0x9db - 0x278];
  u8 character_context; // 0x9db
  char pad9dc[0x13c8 - 0x9dc];
  u64 seen_opponents;       // 0x13c8
  u64 excluded_opponents;   // 0x13d0
  AiAlertObj *alert_target; // 0x13d8
  f32 alert_timer;          // 0x13dc
  char pad13e0[0x140c - 0x13e0];
  u32 : 15;
  u32 made_noise : 1; // 0x140c bit 15
  u32 : 12;
  u32 players_only : 1; // 0x140c bit 28
  u32 : 2;
  u32 sees_hidden : 1; // 0x140c bit 31
  u32 : 2;
  u32 prefers_players : 1; // 0x1410 bit 2
  u32 : 2;
  u32 cannot_be_seen : 1; // 0x1410 bit 5
  u32 : 26;
  char pad1414[4];
  u32 : 7;
  u32 shares_opponents : 1; // 0x1418 bit 7
  u32 : 24;
  char pad141c[0x15b0 - 0x141c];
  i16 id; // 0x15b0
  char pad15b2[0x15b6 - 0x15b2];
  i16 portal_room; // 0x15b6
  char pad15b8[0x15e8 - 0x15b8];
  AiAlertObj *forced_opponent; // 0x15e8
};

// 0x44-byte AI locators (AISYS_s +0x234).
struct AILocator44_s {
  u8 pad0[0x10];
  nuvec_s pos; // 0x10
  u8 pad1c[0x44 - 0x1c];
};

typedef struct AIACTIONENTRY_s {
  char *name;    // 0x0
  void *eval_fn; // 0x4
  u8 pad8;       // 0x8
  u8 registered; // 0x9
  u16 id;        // 0xa
} AIACTIONENTRY;

typedef struct AICONDITIONENTRY_s {
  char *name;    // 0x0
  void *eval_fn; // 0x4
  void *init_fn; // 0x8
} AICONDITIONENTRY;

struct Ai447fb0PathSys {
  u8 count;
  u8 pad1[3];
  void **paths; // 0x4
};

struct Ai447fb0Ai {
  u8 pad0[0x21c];
  Ai447fb0PathSys *path_sys; // 0x21c
  u8 pad220[0x16a0 - 0x220];
  nugscn_s *scene; // 0x16a0 (only read through the 0x16a0 offset)
};

struct Ai447fb0System {
  u8 pad0[8];
  NULISTHDR available; // 0x8
  NULISTHDR active;    // 0x10
};

struct Ai447fb0Controller {
  NULISTLNK links;  // 0x0
  void *connection; // 0x8
  union {
    void *target; // 0xc
    f32 xz_range;
    nuhspecial_s special;
    i32 fake_animation_id;
  };
  i32 gizmo_output; // 0x18
  u32 on_flags;     // 0x1c
  u32 off_flags;    // 0x20
  u8 pad24[0xa4 - 0x24];
  u8 target_type; // 0xa4
  u8 path_index;  // 0xa5
  union {
    struct {
      u16 direction : 1; // 0xa6
      u16 flags_rest : 15;
    };
    u16 flags_word; // 0xa6
  };
};

// WORLDINFO_s+0x2c00 entry.
struct LEVELSCRIPTPROCESS_s {
  char name[0x10]; // 0x00
  union {
    AISCRIPTPROCESS_s processor; // 0x10
    u8 pad10[0xcc];
  };
};
