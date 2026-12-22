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

struct Unk00511aa0Arena {
  char pad0[0x104];
  u32 cur;
};

// GLOBAL: LEGOBATMAN 0x00945924
static f32 g_unk00945924 = 0.8f;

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
  void Init(Unk00511aa0Arena *arena, i32 n, u32 value);
};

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
// GLOBAL: LEGOBATMAN 0x0085caec
static const f32 g_unk0085caec = 0.001f;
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

// STUB: LEGOBATMAN 0x00511b40
void Unk00511b40::Update(f32 dt) {
  i32 i = 0;
  f32 d;
  f32 t;
  if (count > 0) {
    do {
      fvals[i] = SeekValF(fvals[i], i == f20 ? g_unk00859ad4 : g_unk00945924,
                          dt * g_unk00945a0c);
      i++;
    } while (i < count);
  }
  bool cond;
  i32 s = state;
  switch (s) {
  case 1:
    t = f1c - dt * 5.0;
    f1c = t;
    d = t < g_unk00851130 ? 0.0f : t;
    f1c = d;
    if (d == 0.0f && (f64)0.999f <= f8)
      state = 0;
    fc = 1.0f;
    break;
  case 3:
    f1c = 0.0f;
    fc = 1.0f;
    if (s != 3)
      break;
    cond = f8 < (f64)0.999f;
    goto tail;
  case 2:
    t = 5.0 * dt + f1c;
    f1c = t;
    d = g_unk00851088 < t ? 1.0f : t;
    f1c = d;
    if (d == 1.0f && f8 <= g_unk0085caec)
      state = 0;
    fc = 0.0f;
    break;
  case 4:
    fc = 0.0f;
    if (s != 4)
      break;
    cond = g_unk0085caec < f8;
  tail:
    if (!cond)
      state = 0;
    break;
  }
  f8 = SeekValF(f8, fc, dt * 1000.0);
  d = (f32)(1.0 / (f32)count * (f32)f20);
  f14 = d;
  t = d - f18;
  if (fabs(t) <= fabs(t - 1.0)) {
    if (fabs(t + 1.0) < fabs(t))
      f18 = f18 - 1.0;
  } else {
    f18 = f18 + 1.0;
  }
  f18 = SeekValF(f18, d, g_unk00945a08 * dt);
}
