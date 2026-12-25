// batman/unk_00511a40.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include <math.h>

// FUNCTION: LEGOBATMAN 0x00511a40
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00511a40(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct Unk00511aa0Arena;
struct Unk00511aa0 {
  u32 *vals;
  i32 count;
  f32 f8;
  f32 fc;
  f32 *fvals;
  char pad14[4];
  f32 f18;
  f32 f1c;
  i32 f20;
  void SetValue(i32 i, u32 value);
  void Init(Unk00511aa0Arena *arena, i32 n, u32 value);
};

// FUNCTION: LEGOBATMAN 0x00511a70
void Unk00511aa0::SetValue(i32 i, u32 value) { vals[i] = value; }

struct Unk00511aa0Arena {
  char pad0[0x104];
  u32 cur;
};

// GLOBAL: LEGOBATMAN 0x00945924
static f32 g_unk00945924 = 0.8f;

// FUNCTION: LEGOBATMAN 0x00511a90
f32 Unk_00511a90(void) { return 1.6f; }

// FUNCTION: LEGOBATMAN 0x00511aa0
void Unk00511aa0::Init(Unk00511aa0Arena *arena, i32 n, u32 value) {
  i32 i;
  arena->cur = (arena->cur + 0xf) & 0xfffffff0;
  vals = (u32 *)arena->cur;
  arena->cur = (arena->cur + n * 4 + 0xf) & 0xfffffff0;
  fvals = (f32 *)arena->cur;
  arena->cur += n * 4;
  fc = 0.0f;
  f8 = 0.0f;
  f18 = 0.0f;
  f1c = 0.0f;
  count = n;
  f20 = 0;
  for (i = f20; i < count; i++) {
    fvals[i] = g_unk00945924;
    vals[i] = value;
  }
}

extern const f64 g_unk00851130;
extern const f64 g_unk00851088;
extern const f32 g_unk00859ad4;
extern const f32 g_unk00945a0c;
extern const f32 g_unk00945a08;
f32 SeekValF(f32 current, f32 target, f32 step);

struct Unk00511b40 {
  u32 *vals;
  i32 count;
  f32 f8;
  f32 fc;
  f32 *fvals;
  f32 f14;
  f32 f18;
  f32 f1c;
  i32 f20;
  i32 state;
  void Update(f32 dt);
};

// Steam's scales the rates by dt; GOG's passes a step a frame, out of smaller
// values of the same variables
#ifdef LB1_GOG
#define UNK00511B40_RATE(steam, gog) (gog)
#else
#define UNK00511B40_RATE(steam, gog) (steam)
#endif

// FUNCTION: LEGOBATMAN 0x00511b40
void Unk00511b40::Update(f32 dt) {
  for (i32 i = 0; i < count; i++) {
    fvals[i] = SeekValF(fvals[i], i == f20 ? g_unk00859ad4 : g_unk00945924,
                        UNK00511B40_RATE(dt * g_unk00945a0c, g_unk00945a0c));
  }
  switch (state) {
  case 1:
    f1c = f1c - dt * 5.0;
    f1c = f1c < g_unk00851130 ? 0.0f : f1c;
    if (f1c == 0.0f && (f64)0.999f <= f8)
      state = 0;
    fc = 1.0f;
    break;
  case 3:
    f1c = 0.0f;
    fc = 1.0f;
    if (state == 3 && f8 >= (f64)0.999f)
      state = 0;
    break;
  case 2:
    f1c = 5.0 * dt + f1c;
    f1c = g_unk00851088 < f1c ? 1.0f : f1c;
    if (f1c == 1.0f && f8 <= 0.001f)
      state = 0;
    fc = 0.0f;
    break;
  case 4:
    fc = 0.0f;
    if (state == 4 && f8 <= 0.001f)
      state = 0;
    break;
  }
  f8 = SeekValF(f8, fc, UNK00511B40_RATE(dt * 1000.0, 10.0f));
  f32 inv = 1.0f / (f32)count;
  f32 d = inv * (f32)f20;
  f14 = d;
  f32 t = d - f18;
  if (NuFabs(t - 1.0f) < NuFabs(t)) {
    f18 = f18 + 1.0f;
  } else if (NuFabs(t + 1.0f) < NuFabs(t)) {
    f18 = f18 - 1.0f;
  }
  f18 = SeekValF(f18, d, UNK00511B40_RATE(g_unk00945a08 * dt, g_unk00945a08));
}
