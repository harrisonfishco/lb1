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
