#pragma once
// gameapi/playplane_unk.h: the planes that keep the players on screen.
// Defined in unk_005a16e0.cpp.

#include "../nu2api/numath/nuvec.h"

typedef struct KEEP_SCREEN_PLANE { // size 0x18
  NUVEC point;                     // 0x00
  NUVEC normal;                    // 0x0c
} KEEP_SCREEN_PLANE;

extern KEEP_SCREEN_PLANE PlayPlane[6];
