// gameapi/minicam_unk.h: MINICAM_ADDSUBTITLE_s, a subtitle for the mini camera.

#pragma once

#include "../nu2api/nucore/common.h"

struct MINICAM_ADDSUBTITLE_s {
  i16 id;        // 0x00
  u8 r;          // 0x02
  u8 g;          // 0x03
  u8 b;          // 0x04
  u8 a;          // 0x05
  u8 align;      // 0x06, 0 centre, 1 top, 2 left, 4 bottom, 8 right
  u8 flags;      // 0x07, 1/2: start/end times are relative
  f32 start;     // 0x08
  f32 end;       // 0x0c
  f32 x;         // 0x10
  f32 y;         // 0x14
  f32 scale_x;   // 0x18
  f32 scale_y;   // 0x1c
  f32 fit_width; // 0x20
  f32 fade_time; // 0x24
};
