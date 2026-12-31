// The PC layer under nuvideo.cpp.

#include "../nuapi_unk.h"

void SetGamma_00529990(f32 brightness);

void NuVideoSetSwapModePS(i32 mode) {}

void NuVideoSetBrightnessPS(void) { SetGamma_00529990(nuapi.video_brightness); }

f32 NuVideoGetRetraceRatePS(void) { return 60.0f; }
