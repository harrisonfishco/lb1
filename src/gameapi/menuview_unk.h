// gameapi/menuview_unk.h: MENU_s as the menu pages use it.

#pragma once

#include "../nu2api/nu2api_types.h"

struct MENU_s {
  u8 pad0[0x0a];
  i16 selected_row; // 0x0a
  u8 pad0c[2];
  i16 first_row; // 0x0e
  u8 pad10[2];
  i16 last_row; // 0x12
  u8 pad14[0x34 - 0x14];
  i32 selected_item; // 0x34
  u8 pad38[0x68 - 0x38];
  i32 cancel_pressed; // 0x68
  i32 up_held;        // 0x6c
  i32 down_held;      // 0x70
  u8 pad74[0x90 - 0x74];
  f32 item_scale; // 0x90
  f32 draw_x;     // 0x94
  f32 draw_y;     // 0x98
  u8 pad9c[0xa4 - 0x9c];
  f32 centre_offset; // 0xa4
};
