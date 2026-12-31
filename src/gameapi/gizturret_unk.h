// gameapi/gizturret_unk.h: a turret gizmo (gizturret_unk.cpp).

#pragma once

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nuvec.h"

struct GIZTURRET_s {
  u32 pad0[2];
  char name[0x10];                 // 0x08
  void *parts;                     // 0x18
  struct GAMEANIMOBJ_s *anim1c;    // 0x1c, primary anim object (special at +4)
  struct GAMEANIMOBJ_s *anim20;    // 0x20, secondary anim object
  nuvec_s position;                // 0x24
  nuvec_s v30;                     // 0x30
  nuvec_s v3c;                     // 0x3c
  nuvec_s v48;                     // 0x48
  i32 pitch;                       // 0x54
  i32 i58;                         // 0x58
  i32 i5c;                         // 0x5c
  i32 yaw;                         // 0x60
  i32 i64;                         // 0x64
  i32 i68;                         // 0x68
  i32 i6c;                         // 0x6c
  i32 i70;                         // 0x70
  nuvec_s v74[4];                  // 0x74, muzzle offsets
  numtx_s mtxa4;                   // 0xa4, primary relative to secondary
  void *opponent;                  // 0xe4
  struct GameObject_s *controller; // 0xe8
  f32 fec;                         // 0xec
  f32 ff0;                         // 0xf0
  f32 ff4;                         // 0xf4
  f32 fire_cooldown;               // 0xf8
  f32 ffc;                         // 0xfc
  f32 f100;                        // 0x100
  f32 f104;                        // 0x104
  u32 flags108;                    // 0x108
  i16 s10c;                        // 0x10c
  u8 pad10e[0x110 - 0x10e];
  i16 s110;         // 0x110
  i16 s112;         // 0x112
  nuvec_s v114;     // 0x114
  f32 f120;         // 0x120
  i16 s124;         // 0x124, resolved in PostLoad when flags bit 8 is set
  i16 sfx126;       // 0x126
  i16 s128;         // 0x128
  i16 sfx12a;       // 0x12a
  i8 opponent_type; // 0x12c
  char b12d;        // 0x12d
  u8 b12e;          // 0x12e
  u8 b12f;          // 0x12f
  u8 b130;          // 0x130
  u8 shots;         // 0x131
  u8 fired;         // 0x132
  u8 pad133;
  i16 s134; // 0x134
  u8 pad136[0x138 - 0x136];
  i16 sfx138; // 0x138
  union {
    u16 flags; // 0x13a
    struct {
      u16 b0 : 1;
      u16 active : 1;  // 0x13a bit 1
      u16 visible : 1; // 0x13a bit 2
      u16 b3 : 1;
      u16 b4 : 1;
      u16 b5 : 1;
      u16 b6 : 1;
      u16 b7 : 1;
      u16 b8 : 1;
      u16 b9 : 1;
      u16 b10 : 1;
      u16 b11 : 1;
      u16 b12 : 1;
      u16 b13 : 1;
    };
  };
};

struct GIZTURRETSYS_s {
  GIZTURRET_s *turrets; // 0x00
  void *pool;           // 0x04
  u16 count;            // 0x08
  u16 max;              // 0x0a
  i8 opponent_cursor;   // 0x0c
};
