// The Customiser's saved settings and what its menu shows (names here are from
// how customiser_unk.cpp uses them).

#pragma once

#include "../nu2api/nucore/common.h"

struct Unk00acad34;
struct Unk672490View;

struct CustomiserRecord00acaec0 { // size 0x60
  i32 unknown_00[9];
  i32 active;      // 0x24
  f32 f28;         // 0x28
  f32 f2c;         // 0x2c
  f32 position[3]; // 0x30
  i32 unknown_3c[5];
  i32 angle; // 0x50
  i32 unknown_54[3];
};

struct Cust006130b0Obj { // size 0x278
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
  u8 pad80[0xc8 - 0x80];
  i32 fc8[2];                          // 0xc8
  f32 mtx[32];                         // 0xd0, two matrices
  f32 f150[2][4];                      // 0x150
  i32 rot[6];                          // 0x170, two sets of angles
  f32 f188[2];                         // 0x188
  CustomiserRecord00acaec0 records[2]; // 0x190
  void *material;                      // 0x250
  u32 buffer_start;                    // 0x254
  u32 buffer;                          // 0x258
  u32 buffer_end;                      // 0x25c
  u32 load_state;                      // 0x260
  u8 pad264[0x270 - 0x264];
  f32 f270; // 0x270
  i32 f274; // 0x274

  Cust006130b0Obj();
};

// GLOBAL: LEGOBATMAN 0x00acad30
extern "C" Cust006130b0Obj g_obj00acad30;
