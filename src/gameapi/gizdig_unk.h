// gameapi/gizdig_unk.h: GIZDIG_s, something buried that a character digs up.

#pragma once

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/numtx.h"

struct GAMEANIMSET_s;

struct GIZDIG_s {
  char name[0x10];  // 0x00
  nuvec_s position; // 0x10
  u8 pad1c[0x28 - 0x1c];
  nuvec_s v28;             // 0x28
  GAMEANIMSET_s *anim_set; // 0x34
  void *p38;               // 0x38
  void *p3c;               // 0x3c
  void *p40;               // 0x40
  f32 f44;                 // 0x44
  f32 f48;                 // 0x48
  f32 f4c;                 // 0x4c
  u8 pad50[0x58 - 0x50];
  u32 flags58; // 0x58
  u8 pad5c[0x6c - 0x5c];
  f32 f6c; // 0x6c
  u16 u70; // 0x70
  u16 u72; // 0x72
  u16 u74; // 0x74
  u16 u76; // 0x76
  u8 pad78[0x7a - 0x78];
  i16 sfx_process; // 0x7a
  i16 s7c;         // 0x7c, resolved in PostLoad when flags bit 11 is set
  u16 score;       // 0x7e
  i16 s80;         // 0x80
  i16 s82;         // 0x82
  nuvec_s v84;     // 0x84
  f32 f90;         // 0x90
  u8 pad94[0x98 - 0x94];
  u8 b98; // 0x98
  u8 pad99[0x9c - 0x99];
  union {
    u32 flags; // 0x9c
    struct {
      u32 active : 1;  // bit 0
      u32 visible : 1; // bit 1
      u32 : 8;
      u32 b10 : 1;
      u32 : 1;
      u32 b12 : 1;
      u32 : 2;
      u32 b15 : 1;
      u32 : 5;
      u32 b21 : 1;
    };
  };
};
