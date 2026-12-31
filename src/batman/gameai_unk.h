// batman/gameai_unk.h: types that gameai_unk.cpp and aiactions_unk.cpp both
// use.

#pragma once

#include "../gameapi/ai/aisys_unk.h"
#include "../nu2api/nu2api_types.h"
#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/nulist.h"
#include "../nu2api/numath/nuvec.h"
#include "levelscriptprocess_unk.h"

struct nugscn_s;
struct GameObject_s;

struct UnkAIArea {
  u8 pad[0x10];
  NUVEC position;
  f32 half_width;
  f32 height;
  f32 half_depth;
  i16 rotation;
};

// TCS layout, from saga-pc AIPACKET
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

struct instnugcutscene_s;
struct GIZBUILDIT_s;
struct GIZDIG_s;
struct GIZMO_s;
struct GIZMOBLOWUP_s;
struct FLOWBOX;
struct GIZFORCE_s;
struct GIZOBSTACLE_s;
struct ZIPUP_s;
struct GRAPPLE_s;

// Opens and closes a path connection by the state of what blocks it. The
// name is from saga-pc legoapi/ai/core/gameai.h.
typedef struct ai_control_slot_s { // size 0xa8
  NULISTLNK links;                 // 0x00
  struct AIPATHCNX_s *connection;  // 0x08
  union {                          // 0x0c, by target_type
    void *target;
    nuhspecial_s special;               // 0
    struct instnugcutscene_s *cutscene; // 1
    struct GIZBUILDIT_s *buildit;       // 2
    struct GIZMO_s *gizmo;              // 3
    struct GIZMOBLOWUP_s *blowup;       // 4
    i32 fake_animation_id;              // 5
    struct FLOWBOX *flowbox;            // 6
    struct GIZFORCE_s *force;           // 7
    struct GIZOBSTACLE_s *obstacle;     // 8
    struct ZIPUP_s *zipup;              // 9
    struct GRAPPLE_s *grapple;          // 10
    struct GIZDIG_s *dig;               // 11
    f32 xz_range;                       // 12
  };
  i32 gizmo_output;  // 0x18
  u32 on_flags;      // 0x1c
  u32 off_flags;     // 0x20
  i32 on_frames[32]; // 0x24, a bit per frame of the animation
  u8 target_type;    // 0xa4
  u8 path_index;     // 0xa5
  union {
    struct {
      u16 direction : 1; // 0xa6
      u16 flags_rest : 15;
    };
    u16 flags_word; // 0xa6
  };
} AI_CONTROL_SLOT;

typedef struct ai_control_system_s { // size 0x18
  i32 capacity;                      // 0x00
  AI_CONTROL_SLOT *controllers;      // 0x04
  NULISTHDR available;               // 0x08
  NULISTHDR active;                  // 0x10
} AI_CONTROL_SYSTEM;

// WORLDINFO_s+0x2c00 entry.
