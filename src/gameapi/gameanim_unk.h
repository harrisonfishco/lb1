#pragma once
// Game animation sets (gameapi/unk_00603a30.cpp).

#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nulist.h"

struct nuinstanim_s;
struct GAMEANIMSET_s;

typedef struct GAMEANIMOBJ_s {
  struct GAMEANIMOBJ_s *next;  // 0x00
  nuhspecial_s special;        // 0x04
  nuinstanim_s *instance_anim; // 0x10
  void *animation;             // 0x14
  f32 start_frame;             // 0x18
  f32 end_frame;               // 0x1c
  union {
    u16 serialized_flags; // 0x20, as the .giz file has them
    u8 flags20;           // 0x20
    struct {
      u16 f0 : 3;
      u16 check_visibility : 1; // bit 3
      u16 f4 : 12;
    };
  };
  u16 no_visi_test : 1; // 0x22 bit 0
  void *object_data;    // 0x24
} GAMEANIMOBJ;

typedef struct GAMEANIMOBJPOOL_s {
  u16 object_data_size; // 0x00
  u16 active_count;     // 0x02
  u16 capacity;         // 0x04
  u16 pad6;             // 0x06
  GAMEANIMOBJ *objects; // 0x08
  GAMEANIMOBJ *free;    // 0x0c
  void *object_data;    // 0x10
} GAMEANIMOBJPOOL;

typedef struct GAMEANIMSYS_s {
  NULISTHDR active;            // 0x00
  NULISTHDR stopped;           // 0x08
  i32 set_count;               // 0x10
  struct GAMEANIMSET_s **sets; // 0x14
} GAMEANIMSYS;

typedef struct GAMEANIMSET_s {
  NULISTLNK links;   // 0x00
  u8 object_count;   // 0x08
  u8 animated_count; // 0x09
  union {
    u16 flags;    // 0x0a: 1, 2 stop requested, 4 active, 8 stopped
    u8 flags_low; // 0x0a
    struct {
      u16 playing : 1;
      u16 stopped : 1;
      u16 in_active_list : 1;
    };
  };
  f32 fc;                // 0x0c
  f32 min_frame;         // 0x10
  f32 max_frame;         // 0x14
  i32 state;             // 0x18
  GAMEANIMOBJPOOL *pool; // 0x1c
  GAMEANIMSYS *system;   // 0x20
  GAMEANIMOBJ *objects;  // 0x24
} GAMEANIMSET;
