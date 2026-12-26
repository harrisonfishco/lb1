#pragma once
// Game animation sets (gameapi/unk_00603a30.cpp).

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nulist.h"

struct GAMEANIMOBJ_s;
struct GAMEANIMSET_s;

typedef struct GAMEANIMOBJPOOL_s {
  u16 object_data_size;          // 0x00
  u16 active_count;              // 0x02
  u16 capacity;                  // 0x04
  u16 pad6;                      // 0x06
  struct GAMEANIMOBJ_s *objects; // 0x08
  struct GAMEANIMOBJ_s *free;    // 0x0c
  void *object_data;             // 0x10
} GAMEANIMOBJPOOL;

typedef struct GAMEANIMSYS_s {
  NULISTHDR active;            // 0x00
  NULISTHDR stopped;           // 0x08
  i32 set_count;               // 0x10
  struct GAMEANIMSET_s **sets; // 0x14
} GAMEANIMSYS;
