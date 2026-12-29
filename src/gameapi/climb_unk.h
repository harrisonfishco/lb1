// gameapi/climb_unk.h: what the climbing code shares.

#pragma once

#include "../nu2api/nu2api_types.h"
#include "../nu2api/numath/nuvec.h"

struct AIPATHCNX_s;
struct AIPATH_s;

typedef struct climb_slot_s { // size 0x20
  nuvec_s normal;             // 0x00
  f32 impact_x;               // 0x0c
  f32 impact_z;               // 0x10
  AIPATHCNX_s *connection;    // 0x14
  AIPATH_s *path;             // 0x18
  u32 flags;                  // 0x1c
} CLIMB_SLOT;

// TCS layout, from saga-pc gameapi/ai/aisys/gameaiscript.h
typedef struct climb_system_s { // size 0x8
  struct climb_slot_s *objects; // 0x0
  u16 count;                    // 0x4
  u16 capacity;                 // 0x6
} CLIMB_SYSTEM;

struct ClimbType_s {
  u32 flags;
  char pad[24];
};
