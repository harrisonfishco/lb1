// batman/batarang_unk.h: the batarangs, one for each player (saga-pc
// legogame/batarang.cpp).

#pragma once

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"

struct GameObject_s;
struct Unk5d7ec0Node;

enum {
  BATARANGTARGET_OBJECT,    // GameObject_s
  BATARANGTARGET_DETONATOR, // DETONATOR_s
  BATARANGTARGET_BLOWUP,    // GIZMOBLOWUP_s
  BATARANGTARGET_POINT,     // the fallback of its own
};

struct BATARANGTARGET_s { // size 0x14
  void *object;           // 0x00
  u8 type;                // 0x04
  u8 lost;                // 0x05
  nuvec_s fallback;       // 0x08
};

struct BATARANG_s {             // size 0x190
  BATARANGTARGET_s targets[10]; // 0x000
  nuvec_s position;             // 0x0c8
  nuvec_s velocity;             // 0x0d4
  nuvec_s aim;                  // 0x0e0, on the screen
  nuvec_s aim_trail[8];         // 0x0ec
  nuvec_s aim_velocity;         // 0x14c
  nuvec_s normal;               // 0x158, of what it bounced off
  GameObject_s *owner;          // 0x164
  f32 bounce_timer;             // 0x168
  f32 flight_time;              // 0x16c
  f32 target_time;              // 0x170, when the last target was added
  Unk5d7ec0Node *ribbon;        // 0x174
  i32 aim_trail_count;          // 0x178
  i32 roll;                     // 0x17c
  u16 yaw;                      // 0x180
  u16 spin;                     // 0x182
  i16 object;                   // 0x184, of WORLDINFO_s::lev_objs
  i16 glow_object;              // 0x186
  u8 count;                     // 0x188
  u8 active;                    // 0x189, thrown
  u8 current;                   // 0x18a, the target it flies to
  i8 bounces;                   // 0x18b
  u8 flags;                     // 0x18c, bit 0: bouncing off
};
