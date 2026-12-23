#pragma once
// Debug line drawing (nuvp_unk.cpp). C linkage: terrain.c calls it.

#include "../nucore/common.h"

extern "C" void NuRndrLine3dDbg(f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1,
                                i32 colour);
