// A position moving along a spline.

#pragma once

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"

struct SPLINEPOS_s {          // size 0x20
  struct nugspline_s *spline; // 0x00
  i16 segment;                // 0x04
  i8 looping;                 // 0x06
  u8 finished;                // 0x07
  f32 distance;               // 0x08
  f32 segment_length;         // 0x0c
  nuvec_s position;           // 0x10
  f32 along;                  // 0x1c
};
