#pragma once
// An obstacle gizmo (gameapi/unk_005b6c50.cpp).

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"
#include "gameanim_unk.h"

struct GameObject_s;

struct GIZMO_s;

typedef struct GIZOBSTACLE_s {
  char name[0x10];        // 0x00
  nuvec_s position;       // 0x10
  nuvec_s position2;      // 0x1c
  nuvec_s v28;            // 0x28
  GAMEANIMSET *parts;     // 0x34
  GameObject_s *pusher;   // 0x38
  GameObject_s *object3c; // 0x3c, the object named name40
  char name40[0x10];      // 0x40
  f32 f50;                // 0x50
  f32 f54;                // 0x54
  f32 trigger_radius;     // 0x58
  f32 control;            // 0x5c
  f32 f60;                // 0x60
  f32 f64;                // 0x64
  f32 f68;                // 0x68
  f32 f6c;                // 0x6c
  f32 f70;                // 0x70
  f32 f74;                // 0x74
  f32 f78;                // 0x78
  f32 f7c;                // 0x7c
  f32 f80;                // 0x80
  nuvec_s v84;            // 0x84
  u32 flags90;            // 0x90
  i32 i94;                // 0x94
  u32 u98;                // 0x98, Unk0048af80 clears it
  u32 i9c;                // 0x9c
  u32 ia0;                // 0xa0
  nuvec_s va4;            // 0xa4
  f32 fb0;                // 0xb0
  i16 sb4;                // 0xb4
  i16 sb6;                // 0xb6
  i16 sb8;                // 0xb8
  i16 sba;                // 0xba
  i16 sbc;                // 0xbc, resolved in PostLoad when flags bit 12 is set
  i16 sbe;                // 0xbe
  i16 sfx[2];             // 0xc0
  u8 bc4;                 // 0xc4
  u8 mode;                // 0xc5
  u8 bc6;                 // 0xc6
  u8 padc7[0xc8 - 0xc7];
  union {
    u32 flags; // 0xc8
    struct {
      u32 active : 1;            // bit 0
      u32 visible : 1;           // bit 1
      u32 techno_controlled : 1; // bit 2
      u32 push_controlled : 1;   // bit 3
      u32 b4 : 7;
      u32 b11 : 1; // bit 11
      u32 b12 : 1;
      u32 stay_open : 1; // bit 13
      u32 stay_shut : 1; // bit 14
      u32 b15 : 1;       // bit 15
      u32 b16 : 1;       // bit 16
      u32 b17 : 1;       // bit 17
      u32 b18 : 1;       // bit 18
      u32 b19 : 1;       // bit 19
      u32 b20 : 1;       // bit 20
      u32 b21 : 1;
      u32 b22 : 1; // bit 22
    };
  };
} GIZOBSTACLE;

typedef struct GIZOBSTACLESYS_s {
  GIZOBSTACLE *obstacles; // 0x00
  struct GIZMO_s **p4;    // 0x04, active gizmos
  u16 count;              // 0x08
  u16 max;                // 0x0a
  u16 active_count;       // 0x0c
  u8 pade[0x10 - 0xe];
  void *pool; // 0x10
} GIZOBSTACLESYS;
