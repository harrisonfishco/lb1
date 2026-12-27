#pragma once
// gameapi/playplane_unk.h: the planes that keep the players on screen.
// Defined in unk_005a1700.cpp.

#include "../nu2api/numath/nuvec.h"

typedef struct KEEP_SCREEN_PLANE { // size 0x18
  NUVEC point;                     // 0x00
  NUVEC normal;                    // 0x0c
} KEEP_SCREEN_PLANE;

// GLOBAL: LEGOBATMAN 0x00a96098
extern KEEP_SCREEN_PLANE PlayPlane[6];
