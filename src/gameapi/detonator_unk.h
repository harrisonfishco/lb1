// gameapi/detonator_unk.h: detonators and their types.

#pragma once

#include "../nu2api/nu2api_types.h"
#include "../nu2api/numath/nuvec.h"

struct GameObject_s;

typedef struct DETONATOR_s {
  nuvec_s pos;  // 0x00
  nuvec_s pos2; // 0x0c
  f32 screen_x; // 0x18
  f32 screen_y; // 0x1c
  u32 pad20;
  GameObject_s *owner;        // 0x24
  u8 type;                    // 0x28
  u8 flags;                   // 0x29
  u16 x_rotation;             // 0x2a
  u16 y_rotation;             // 0x2c
  u16 z_rotation;             // 0x2e
  f32 timer;                  // 0x30
  GameObject_s *character;    // 0x34
  void *node;                 // 0x38
  struct nugspline_s *spline; // 0x3c, start of a SPLINEPOS_s
  u32 pad40[(0x5c - 0x40) / 4];
  u8 f5c; // 0x5c
  u8 pad5d[3];
} DETONATOR_s;

typedef struct DETONATORTYPE_s {
  f32 f00;
  f32 f04;
  i16 u08;
  i16 u0a;
  i16 light; // 0x0c
  i16 u0e;
  nuvec_s v10;
  i16 pad1c;
  i16 u1e;
  i16 u20;
  i16 u22;
  i16 u24;
  i16 u26;
  i16 u28;
  i16 u2a;
  char name[0x10]; // 0x2c
  void *callback;  // 0x3c
} DETONATORTYPE;

typedef struct DETONATORSYS_s {
  DETONATOR_s *detonators; // 0x00
  DETONATORTYPE bombs[3];  // 0x04, 0x40 each (GetBombLight shl 6, bound 0xc5)
  u8 count;                // 0xc4
  u8 bomb_count;           // 0xc5
  u8 padc6[2];
  i16 param_c8;                             // 0xc8
  i16 param_ca;                             // 0xca
  i16 param_cc;                             // 0xcc
  i16 param_ce;                             // 0xce
  void (*callback)(DETONATOR_s *, float &); // 0xd0
} DETONATORSYS_s;
