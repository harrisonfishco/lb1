// gameapi/gizbuildit_unk.h: GIZBUILDIT_s, a pile of bricks to build something
// from (the Mac's GizBuildIt).

#pragma once

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nuvec.h"

// The object_data of the pieces of a build-it's animation.
struct BuildItAnimData {
  NUMTX start_mtx; // 0x00
  NUMTX end_mtx;   // 0x40
  NUMTX draw_mtx;  // 0x80
  f32 wobble_time; // 0xc0
  u8 wobble_axis;  // 0xc4
  u8 pad_c5;
  u8 was_drawn; // 0xc6
  u8 pad_c7;
};

typedef struct GIZBUILDIT_s {
  char name[0x10];                // 0x00
  struct GAMEANIMSET_s *parts;    // 0x10
  struct GAMEANIMOBJ_s **objects; // 0x14, the pieces in build order
  struct GIZBUILDIT_s *parent;    // 0x18, whose pieces it shows
  nuvec_s v1c;                    // 0x1c
  nuvec_s start_position;         // 0x28
  nuvec_s position;               // 0x34
  f32 bounds_radius;              // 0x40
  f32 step_timer;                 // 0x44
  f32 step_duration;              // 0x48
  f32 f4c;                        // 0x4c
  f32 f50;                        // 0x50
  f32 f54;                        // 0x54
  i16 s58;                        // 0x58
  u16 completion_score;           // 0x5a
  i16 s5c;                        // 0x5c
  i16 s5e;                        // 0x5e
  nuvec_s v60;                    // 0x60
  f32 f6c;                        // 0x6c
  u8 anim_object_count;           // 0x70
  u8 build_state;                 // 0x71, 2 = complete
  u8 b72;                         // 0x72
  u8 built_object_count;          // 0x73
  u8 b74;                         // 0x74
  u8 b75;                         // 0x75
  union {
    struct {
      u8 b76_0 : 1;
      u8 turn_off_when_complete : 1; // 0x76 bit 1
    };
    u16 flags76; // 0x76
  };
  i16 s78;        // 0x78
  i16 room_index; // 0x7a
  i16 s7c;        // 0x7c
  union {
    struct {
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
    };
    u16 flags7e; // 0x7e
  };
} GIZBUILDIT;

typedef struct GIZBUILDITSYS_s {
  GIZBUILDIT *buildits;                  // 0x00
  u16 count;                             // 0x04
  u16 max;                               // 0x06
  u16 max_parts;                         // 0x08
  struct GAMEANIMOBJPOOL_s *object_pool; // 0x0c
  struct GAMEANIMOBJ_s **objects;        // 0x10, of all of them
} GIZBUILDITSYS;
