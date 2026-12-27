#pragma once

#include "../numath/nuvec.h"

struct PcGlobalLightingState { // size 0x54
  NUVEC ambient;               // 0x00
  NUVEC direction[3];          // 0x0c
  NUVEC intensity[3];          // 0x30
};
