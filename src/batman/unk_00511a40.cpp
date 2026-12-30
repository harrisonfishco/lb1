// batman/unk_00511a40.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/emptystring_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "shopmenu_unk.h"
#include "worldinfo_unk.h"
#include <math.h>

static f32 g_unk00945924 = 0.8f;

static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Only the allocation cursor is used here.

void SHOPMENU_s::SetValue(i32 i, u32 value) { icons[i] = (void *)value; }

f32 Unk_00511a90(void) { return 1.6f; }

void SHOPMENU_s::Init(WORLDINFO_s *world, i32 n, i32 value) {
  i32 i;
  world->buffer_ptr.addr = (world->buffer_ptr.addr + 0xf) & 0xfffffff0;
  icons = (void **)world->buffer_ptr.addr;
  world->buffer_ptr.addr = (world->buffer_ptr.addr + n * 4 + 0xf) & 0xfffffff0;
  sizes = (f32 *)world->buffer_ptr.addr;
  world->buffer_ptr.addr += n * 4;
  fade_target = 0.0f;
  fade = 0.0f;
  ratio = 0.0f;
  f1c = 0.0f;
  count = n;
  selected = 0;
  for (i = selected; i < count; i++) {
    sizes[i] = g_unk00945924;
    icons[i] = (void *)value;
  }
}

extern const f64 g_unk00851130;
extern f32 g_unk00945a0c;
extern f32 g_unk00945a08;
f32 SeekValF(f32 current, f32 target, f32 step);

// Steam's scales the rates by dt; GOG's passes a step a frame, out of smaller
// values of the same variables
#ifdef LB1_GOG
#define UNK00511B40_RATE(steam, gog) (gog)
#else
#define UNK00511B40_RATE(steam, gog) (steam)
#endif

void SHOPMENU_s::Update(f32 dt) {
  for (i32 i = 0; i < count; i++) {
    sizes[i] = SeekValF(sizes[i], i == selected ? 1.6f : g_unk00945924,
                        UNK00511B40_RATE(dt * g_unk00945a0c, g_unk00945a0c));
  }
  switch (state) {
  case 1:
    f1c = f1c - dt * 5.0;
    f1c = f1c < g_unk00851130 ? 0.0f : f1c;
    if (f1c == 0.0f && (f64)0.999f <= fade)
      state = 0;
    fade_target = 1.0f;
    break;
  case 3:
    f1c = 0.0f;
    fade_target = 1.0f;
    if (state == 3 && fade >= (f64)0.999f)
      state = 0;
    break;
  case 2:
    f1c = 5.0 * dt + f1c;
    f1c = 1.0 < f1c ? 1.0f : f1c;
    if (f1c == 1.0f && fade <= 0.001f)
      state = 0;
    fade_target = 0.0f;
    break;
  case 4:
    fade_target = 0.0f;
    if (state == 4 && fade <= 0.001f)
      state = 0;
    break;
  }
  fade = SeekValF(fade, fade_target, UNK00511B40_RATE(dt * 1000.0, 10.0f));
  f32 inv = 1.0f / (f32)count;
  f32 d = inv * (f32)selected;
  ratio_target = d;
  f32 t = d - ratio;
  if (NuFabs(t - 1.0f) < NuFabs(t)) {
    ratio = ratio + 1.0f;
  } else if (NuFabs(t + 1.0f) < NuFabs(t)) {
    ratio = ratio - 1.0f;
  }
  ratio =
      SeekValF(ratio, d, UNK00511B40_RATE(g_unk00945a08 * dt, g_unk00945a08));
}
