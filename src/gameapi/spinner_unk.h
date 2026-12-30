// gameapi/spinner_unk.h: SPINNER_s.

#pragma once

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nuvec.h"
#include "gameanim_unk.h"

typedef struct SPINNERARM_s {
  numtx_s mtx;     // 0x00
  i16 platform_id; // 0x40
  u8 pad42[2];
} SPINNERARM;

struct SpinnerAntiNode {
  u8 pad0[0x37];
  u8 flags37; // 0x37
};

typedef struct SPINNER_s {
  numtx_s mtx;           // 0x00
  char name[0x10];       // 0x40
  nuhspecial_s special;  // 0x50
  nuvec_s position;      // 0x5c
  void *parts;           // 0x68
  GAMEANIMOBJ *anim_obj; // 0x6c
  f32 f70;               // 0x70
  u8 pad74[0x78 - 0x74];
  f32 f78;     // 0x78
  u16 s7c;     // 0x7c
  u16 s7e;     // 0x7e
  u16 s80;     // 0x80
  u16 s82;     // 0x82
  u32 flags84; // 0x84
  u8 pad88;
  u8 b89;  // 0x89, context of the character at it, 0xff = none
  u8 b8a;  // 0x8a
  u8 type; // 0x8b, arm count
  u16 s8c; // 0x8c
  u8 pad8e[2];
  f32 f90; // 0x90
  f32 f94; // 0x94, arm length
  f32 f98; // 0x98, arm height
  f32 f9c; // 0x9c, half extent
  f32 fa0; // 0xa0
  u8 pada4[0xa8 - 0xa4];
  u8 num_outputs; // 0xa8
  u8 pada9;
  union {
    struct {
      u16 add_gizmo : 1; // 0xaa
      u16 paused : 1;    // 0xaa bit 1
      u16 baa_2 : 1;     // 0xaa bit 2
      u16 baa_3 : 2;     // 0xaa bits 3-4
      u16 baa_5 : 1;     // 0xaa bit 5
      u16 baa_6 : 1;     // 0xaa bit 6
      u16 baa_7 : 1;     // 0xaa bit 7
      u16 baa_8 : 1;     // 0xaa bit 8
      u16 baa_9 : 1;     // 0xaa bit 9
    };
    i16 flagsaa;  // 0xaa
    u16 uflagsaa; // 0xaa
  };
  i16 platform_id; // 0xac
  u8 padae[2];
  SPINNERARM arms[8];               // 0xb0
  f32 f2d0;                         // 0x2d0
  f32 f2d4;                         // 0x2d4
  f32 f2d8;                         // 0x2d8, spring-back speed
  i32 i2dc;                         // 0x2dc, frame the animation is driven to
  f32 output_frames[8];             // 0x2e0
  f32 f300;                         // 0x300
  struct SpinnerAntiNode *antinode; // 0x304
  nuhspecial_s special308;          // 0x308
} SPINNER;
