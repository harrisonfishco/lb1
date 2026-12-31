// batman/signal_unk.h: the suit booths of a level, the Mac's Signal file (saga
// legoapi/props/objects/signal.cpp).

#pragma once

#include "../gameapi/anim_unk.h"
#include "../gameapi/gameobject1144_unk.h"
#include "../gameapi/rtl_unk.h"
#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nuvec.h"

struct GIZMOBLOWUP_s;

typedef struct SIGNAL_s { // size 0x3d8
  numtx_s mtx;            // 0x00
  char name[0x10];        // 0x40
  nuvec_s position;       // 0x50
  nuhspecial_s special;   // 0x5c
  i16 s68;                // 0x68, turn
  u16 ang6a;              // 0x6a
  u16 ang6c;              // 0x6c
  i16 off_object;         // 0x6e, level objects
  i16 on_object;          // 0x70
  i16 beam_object;        // 0x72
  char b74;               // 0x74, type and key of its suit
  char b75;               // 0x75
  i8 detail;              // 0x76, 1 near to 3 far
  union {
    u8 flags77; // 0x77
    struct {
      u8 visible : 1;      // 0x77
      u8 active : 1;       // 0x77 bit 1
      u8 b77_2 : 1;        // 0x77 bit 2
      u8 has_platform : 1; // 0x77 bit 3
      u8 cnt : 2;          // 0x77 bits 4-5
      u8 b77_6 : 1;        // 0x77 bit 6
    };
  };
  f32 f78;                          // 0x78
  f32 f7c;                          // 0x7c
  nuvec_s v80;                      // 0x80
  SUIT_s *suit;                     // 0x8c, the one it holds
  nuvec_s v90;                      // 0x90
  nuvec_s v9c;                      // 0x9c
  i16 platform_id;                  // 0xa8
  u16 saa;                          // 0xaa
  u16 sac;                          // 0xac
  i16 character_id;                 // 0xae
  struct GIZMOBLOWUP_s *blowups[4]; // 0xb0
  RTL_DATA rtl;                     // 0xc0
  MINIANIMPACKET_s anim;            // 0x3ac
  f32 f3d0;                         // 0x3d0
  f32 f3d4;                         // 0x3d4
} SIGNAL;
