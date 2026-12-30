// batman/pccontrol_unk.h: the PC controls screen's rows and settings.

#pragma once

#include "../nu2api/nucore/common.h"

// TCS layout, from saga-pc gameapi/apitext.h
struct PC_CONTROL_ITEM { // size 0x8
  u8 kind;               // 0x0
  u8 command;            // 0x1
  u8 label;              // 0x2

  union { // size 0x1
    u8 flags;

    struct {                   // size 0x1
      u8 port_mode : 3;        // 0x3:0
      u8 flag_08 : 1;          // 0x3:3
      u8 flag_10 : 1;          // 0x3:4
      u8 unbound_player1 : 1;  // 0x3:5
      u8 unbound_player2 : 1;  // 0x3:6
      u8 unbound_selected : 1; // 0x3:7
    };
  }; // 0x3

  f32 pulse; // 0x4
};

// TCS layout, from saga-pc gameapi/apitext.h
struct PC_CONTROL_CONFIG {                // size 0x14
  struct vufnt_s *font;                   // 0x00
  void (*draw_background)(f32, f32, f32); // 0x04
  PC_CONTROL_ITEM **rows;                 // 0x08
  void (*play_sound)(i32);                // 0x0c
  const char *blocked_keys;               // 0x10
};
