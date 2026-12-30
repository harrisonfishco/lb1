// The PC layer under nuvideo.cpp.

#include "../nuapi_unk.h"

void SetGamma_005299b0(f32 brightness);

void NuVideoSetSwapModePS(i32 mode) {}

void NuVideoSetBrightnessPS(void) { SetGamma_005299b0(nuapi.video_brightness); }

f32 NuVideoGetRetraceRatePS(void) { return 60.0f; }
