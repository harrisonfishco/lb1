#pragma once
// PC sound entry points (batman/pc/nusound.cpp).

#include "../nucore/common.h"

struct nupad_s;

i32 NuSound3StopStereoStream(i32 which);
void NuSoundAddRumble(struct nupad_s *pad, f32 duration, i32 amount, f32 unk,
                      f32 strength);
