// gameapi/techno_unk.h: TECHNO_s, TECHNOTYPE.

#pragma once

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"

struct GIZMO_s;

typedef struct TECHNOTYPE {
  char *name; // 0x00
  i32 i04;
  i32 i08;
  i32 i0c;
  i16 animation; // 0x10
  u16 flags;     // 0x12
  u8 b14;        // 0x14
  char b15;      // 0x15, pickup platform type, -1 for none
  i16 s16;
  i16 s18;
  i16 s1a;
  struct {
    i16 id;
    i16 s02;
    i32 pad[4];
  } slots[6]; // 0x1c
  i32 i94;
  i32 i98;
  i16 s9c;
  i16 sfx; // 0x9e
} TECHNOTYPE;

typedef struct TECHNO_s {
  u8 pad0[0x40];
  char name[0x10];         // 0x40
  nuvec_s position;        // 0x50
  nuvec_s ground_position; // 0x5c
  f32 f68;
  f32 f6c;                   // 0x6c
  struct GameObject_s *user; // 0x70
  f32 f74;                   // 0x74
  TECHNOTYPE *type;          // 0x78
  i16 s7c;                   // 0x7c
  u16 s7e;
  u16 s80;
  u8 b82;         // 0x82
  u8 target_mode; // 0x83
  i32 i84;        // 0x84
  u16 s88;
  u8 pad8a;
  u8 active : 1;  // 0x8b
  u8 visible : 1; // 0x8b bit 1
  u8 b2 : 1;
  u8 complete : 1; // 0x8b bit 3
  u8 done : 1;     // 0x8b bit 4
  u8 b5 : 1;
  char name8c[0x10]; // 0x8c
  char name9c[0x1c]; // 0x9c
  union {
    struct GameObject_s *pb8; // 0xb8, target_mode 1
    struct GIZMO_s *gizmo;    // 0xb8, target_mode 3
  };
  f32 fbc;
  f32 fc0;
  f32 fc4;  // 0xc4
  i16 inst; // 0xc8, pickup platform instance, -1 when hidden
  u8 padca[0xcc - 0xca];
} TECHNO;
