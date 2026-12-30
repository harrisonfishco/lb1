// Times and the frame clock.

#include "common.h"
#include "nuapi_unk.h"

void NuTimeGetTicksPS(u32 *low, u32 *high);
void NuTimeGetTicksPerSecondPS(u32 *low, u32 *high);

extern "C" u32 g_nuTimeStartFrame = 0;

extern "C" unsigned int NuTimeGetTime(void);

NUAPI nuapi = {0};

extern void NuTimeGetTicksPS(u32 *low, u32 *high);

extern "C" void NuTimeStartFrame(void) { g_nuTimeStartFrame = NuTimeGetTime(); }

extern "C" u32 NuTimeGetStartFrame(void) { return g_nuTimeStartFrame; }

extern "C" u32 NuTimeGetSinceStartFrame(void) {
  return NuTimeGetTime() - g_nuTimeStartFrame;
}

f32 NuTimeGetFrameTime(void) { return nuapi.frametime; }

void NuTimeForceFrameTime(f32 frame_time) {
  nuapi.forced_frame_time = frame_time;
}

void NuTimeGet(NUTIME *t) { NuTimeGetTicksPS(&t->low, (u32 *)&t->high); }

void NuTimeSub(NUTIME *t, NUTIME *a, NUTIME *b) {
  if (a->low >= b->low) {
    t->low = a->low - b->low;
    t->high = a->high - b->high;
  } else {
    t->low = a->low - b->low;
    t->high = a->high - b->high - 1;
  }
}

f32 NuTimeSeconds(NUTIME *t) {
  u32 low;
  u32 high;
  f64 ticks;
  f64 ticks_per_second;
  f64 seconds;

  NuTimeGetTicksPerSecondPS(&low, &high);

  ticks = t->low + t->high * 4.294967295e+09;
  ticks_per_second = low + high * 4.294967295e+09;

  seconds = ticks / ticks_per_second;

  return seconds;
}

f32 NuTimeMicroSeconds(NUTIME *t) {
  u32 low;
  u32 high;
  f64 ticks;
  f64 ticks_per_second;
  f64 micros;

  NuTimeGetTicksPerSecondPS(&low, &high);

  ticks = t->low + t->high * 4.294967295e+09;
  ticks_per_second = low + high * 4.294967295e+09;

  micros = ticks / ticks_per_second * 1000000.0;

  return micros;
}

f32 NuTimeMilliSeconds(NUTIME *t) {
  u32 low;
  u32 high;
  f64 ticks;
  f64 ticks_per_second;
  f64 millis;

  NuTimeGetTicksPerSecondPS(&low, &high);

  ticks = t->low + t->high * 4.294967295e+09;
  ticks_per_second = low + high * 4.294967295e+09;

  millis = ticks / ticks_per_second * 1000.0;

  return millis;
}

f32 NuTimeScanlines(NUTIME *t) { return NuTimeSeconds(t) * 272.0f * 60.0f; }
