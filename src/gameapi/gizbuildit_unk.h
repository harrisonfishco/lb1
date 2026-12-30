// gameapi/gizbuildit_unk.h: GIZBUILDIT_s, a pile of bricks to build something
// from (the Mac's GizBuildIt).

#pragma once

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"

typedef struct GIZBUILDIT_s {
  char name[0x10];        // 0x00
  void *parts;            // 0x10
  void *p14;              // 0x14
  void *p18;              // 0x18
  nuvec_s v1c;            // 0x1c
  nuvec_s start_position; // 0x28
  nuvec_s position;       // 0x34
  f32 bounds_radius;      // 0x40
  f32 step_timer;         // 0x44
  f32 step_duration;      // 0x48
  f32 f4c;                // 0x4c
  f32 f50;                // 0x50
  f32 f54;                // 0x54
  i16 s58;                // 0x58
  u16 completion_score;   // 0x5a
  i16 s5c;                // 0x5c
  i16 s5e;                // 0x5e
  nuvec_s v60;            // 0x60
  f32 f6c;                // 0x6c
  u8 anim_object_count;   // 0x70
  u8 build_state;         // 0x71, 2 = complete
  u8 b72;                 // 0x72
  u8 built_object_count;  // 0x73
  u8 b74;                 // 0x74
  u8 b75;                 // 0x75
  union {
    struct {
      u8 b76_0 : 1;
      u8 turn_off_when_complete : 1; // 0x76 bit 1
    };
    u16 flags76; // 0x76
  };
  i16 s78;         // 0x78
  i16 room_index;  // 0x7a
  i16 s7c;         // 0x7c
  u16 active : 1;  // 0x7e
  u16 visible : 1; // 0x7e bit 1
  u16 b2 : 1;      // 0x7e bit 2
  u16 b3 : 1;
  u16 b4 : 1;
  u16 b5 : 1;
  u16 b6 : 1;
  u16 b7 : 1; // 0x7e bit 7, s7c needs resolving in PostLoad
  u16 b8 : 1;
  u16 b9 : 1; // 0x7e bit 9
} GIZBUILDIT;
