// gameapi/gizforce_unk.h: GIZFORCE_s, a gizmo moved by a gadget (the Mac's
// GizForce).

#pragma once

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"

struct GameObject_s;
struct GAMEANIMSET_s;

struct GIZFORCE_s;
struct GfGroup {
  GIZFORCE_s *forces[8]; // 0x00
  f32 height;            // 0x20
  u16 flags24;           // 0x24
  u8 count;              // 0x26
  u8 configured;         // 0x27
};

struct GIZFORCE_s {
  char name[0x10];            // 0x00
  nuvec_s v10;                // 0x10
  nuvec_s position;           // 0x1c
  GAMEANIMSET_s *anim_set;    // 0x28
  u32 special2c[3];           // 0x2c, nuhspecial_s
  GameObject_s *using_object; // 0x38
  i32 reset_word;             // 0x3c
  struct GfGroup *group;      // 0x40
  f32 f44;                    // 0x44
  f32 f48;                    // 0x48
  f32 f4c;                    // 0x4c
  f32 f50;                    // 0x50
  f32 f54;                    // 0x54
  f32 animation_speed;        // 0x58
  f32 start_frame;            // 0x5c
  f32 end_frame;              // 0x60
  f32 f64;                    // 0x64
  f32 f68;                    // 0x68
  f32 f6c;                    // 0x6c
  f32 f70;                    // 0x70
  u32 flags74;                // 0x74
  u8 pad78[0x7c - 0x78];
  u8 b7c; // 0x7c
  u8 b7d; // 0x7d
  u8 b7e; // 0x7e
  u8 pad7f;
  i16 room_id;      // 0x80
  i16 sfx_process;  // 0x82
  i16 sfx_complete; // 0x84
  i16 sfx_return;   // 0x86
  i16 s88;          // 0x88, resolved in PostLoad when flags bit 10 is set
  u16 score;        // 0x8a
  u16 s8c;          // 0x8c
  u16 s8e;          // 0x8e
  nuvec_s v90;      // 0x90
  f32 f9c;          // 0x9c
  union {
    u32 flags; // 0xa0
    struct {
      u32 active : 1;  // bit 0
      u32 visible : 1; // bit 1
      u32 flags_lo : 2;
      u32 bit4 : 1;
      u32 in_stack : 1;
      u32 bit6 : 1;
      u32 on_screen : 1;
      u32 bit8 : 1;
      u32 bit9 : 1;
      u32 bit10 : 1;
      u32 bit11 : 1;
      u32 bit12 : 1;
      u32 bit13 : 1;
      u32 bit14 : 1;
      u32 bit15 : 1;
      u32 bit16 : 1;
      u32 flags_17 : 4;
      u32 being_used : 1; // bit 21
    };
  };
};
