#pragma once
// Sock types (gamelib/unk_0067e270.cpp).

#include "../nucore/common.h"
#include "../numath/nuvec.h"

typedef struct SOCKROT_s {
  u16 x;
  u16 y;
} SOCKROT;

// TCS layout, from saga-pc legoapi/props/system/socksys.h
typedef struct SOCKPOSITION_s { // size 0x38
  u8 unknown_00;                // 0x00
  i8 sock_index;                // 0x01
  i16 segment;                  // 0x02
  f32 ratio;                    // 0x04
  NUVEC midpoint;               // 0x08
  NUVEC camera_position;        // 0x14
  SOCKROT camera_rotation;      // 0x20
  SOCKROT midpoint_rotation;    // 0x24
  i16 next_segment;             // 0x28
  i8 candidate_count;           // 0x2a
  u8 flags;                     // 0x2b
  f32 distance;                 // 0x2c
  f32 normalized_distance;      // 0x30
  u32 candidate_mask;           // 0x34
} SOCKPOSITION;
