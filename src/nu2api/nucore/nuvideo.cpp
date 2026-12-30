// Video mode and swap mode settings.

#include "common.h"
#include "nuapi_unk.h"

// Outside this file; names unknown.
void NuVideoSetBrightnessPS(void);

float NuVideoGetRetraceRatePS(void);
void NuVideoSetSwapModePS(int mode);

int NuVideoGetAspect(void) { return nuapi.video_aspect; }

int NuVideoGetMode(void) { return nuapi.video_mode; }

void NuVideoSetMode(int mode) { nuapi.video_mode = mode; }

void NuVideoSetResolution(int width, int height) {
  nuapi.screen_width = width;
  nuapi.screen_height = height;
}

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

int NuVideoGetSwapMode(void) { return nuapi.video_swap_mode; }

void NuVideoRollingFrameRateReset(void) {}

void NuVideoSetBrightness(float value) {
  nuapi.video_brightness = value;
  NuVideoSetBrightnessPS();
}

int NuVideoGetNativeFPS(void) { return (int)nuapi.fps; }

void NuVideoWaitForVSync(void) {}
