// Video mode and swap mode settings.

#include "common.h"
#include "nuapi_unk.h"

// Outside this file; names unknown.
void NuVideoSetBrightnessPS(void);

float NuVideoGetRetraceRatePS(void);
void NuVideoSetSwapModePS(int mode);

// FUNCTION: LEGOBATMAN 0x006d6500
int NuVideoGetAspect(void) { return nuapi.video_aspect; }

// FUNCTION: LEGOBATMAN 0x006d6510
int NuVideoGetMode(void) { return nuapi.video_mode; }

// FUNCTION: LEGOBATMAN 0x006d6520
void NuVideoSetMode(int mode) { nuapi.video_mode = mode; }

// FUNCTION: LEGOBATMAN 0x006d6530
void NuVideoSetResolution(int width, int height) {
  nuapi.screen_width = width;
  nuapi.screen_height = height;
}

// FUNCTION: LEGOBATMAN 0x006d6550
int NuVideoSetSwapMode(int video_swap_mode) {
  int swap_mode = nuapi.video_swap_mode;
  nuapi.video_swap_mode = video_swap_mode;

  switch (video_swap_mode) {
  case 1:
    nuapi.fps = NuVideoGetRetraceRatePS();
    break;
  case 2:
    nuapi.fps = NuVideoGetRetraceRatePS();
    break;
  case 3:
    nuapi.fps = NuVideoGetRetraceRatePS() * 0.5f;
    break;
  case 4:
    nuapi.fps = NuVideoGetRetraceRatePS() * 0.5f;
    break;
  case 5:
    nuapi.fps = NuVideoGetRetraceRatePS();
    break;
  case 6:
    nuapi.fps = NuVideoGetRetraceRatePS() * 0.5f;
    break;
  default:
    break;
  }

  NuVideoSetSwapModePS(video_swap_mode);
  return swap_mode;
}

// FUNCTION: LEGOBATMAN 0x006d65d0
int NuVideoGetSwapMode(void) { return nuapi.video_swap_mode; }

// FUNCTION: LEGOBATMAN 0x006d65e0
void NuVideoRollingFrameRateReset(void) {}

// FUNCTION: LEGOBATMAN 0x006d65f0
void NuVideoSetBrightness(float value) {
  nuapi.video_brightness = value;
  NuVideoSetBrightnessPS();
}

// FUNCTION: LEGOBATMAN 0x006d6600
int NuVideoGetNativeFPS(void) { return (int)nuapi.fps; }

// FUNCTION: LEGOBATMAN 0x006d6610
void NuVideoWaitForVSync(void) {}
