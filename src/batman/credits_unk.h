#pragma once

#include "leveldata_unk.h"

typedef void (*LEVELFIXUPFN)(void);

// Batman's table carries ten callbacks (saga has seven), copied to
// LEVELDATA +0x68..+0x8c.
typedef struct LEVELFIXUP {
  char *name;
  LEVELDATA **level;
  LEVELFIXUPFN fns[10]; // 0x08
} LEVELFIXUP;
