// The Customiser's saved settings and what its menu shows (names here are from
// how customiser_unk.cpp uses them).

#pragma once

#include "../nu2api/nucore/common.h"

struct Unk00acad34;
struct Unk672490View;

struct Cust006130b0Obj { // size 0x80
  u8 *saved;             // 0x00
  Unk00acad34 *chars;    // 0x04
  i32 unknown_08[8];     // 0x08
  f32 f28;               // 0x28
  i32 f2c[2];            // 0x2c
  i32 f34;               // 0x34
  f32 f38[2];            // 0x38
  i32 f40[2];            // 0x40
  i32 f48;               // 0x48
  u8 pad4c[0x7c - 0x4c]; // Unk672490View's selections
  i32 f7c;               // 0x7c

  Cust006130b0Obj();
};

// GLOBAL: LEGOBATMAN 0x00acad30
extern "C" Cust006130b0Obj g_obj00acad30;
