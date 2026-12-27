#pragma once

#include "../nu2api/nucore/common.h"

struct menu_s;
typedef void (*MENUFN)(struct menu_s *menu);

// What the menu with this id does. MenuInfo holds these.
typedef struct MENUFNINFO {
  i32 id;
  MENUFN enter_fn;
  MENUFN draw_fn;
  MENUFN update_fn;
  MENUFN exit_fn;
  i16 memory_x;
  i16 memory_y;
  u8 wrap_rows;
  i8 confirm_prompt;
  i8 cancel_prompt;
} MENUFNINFO;
