// How the game eases off when the players keep dying (named by its users).

#pragma once

#include "../nu2api/nucore/common.h"

struct ADAPTIVEDIFFICULTY {
  i32 level;
  f32 accumulator;
  f32 time_elapsed;
};

extern ADAPTIVEDIFFICULTY adaptivedifficulty;
