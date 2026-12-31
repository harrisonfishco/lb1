// batman/unk_00514310.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/emptystring_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "shopmenu_unk.h"

static f32 NuFabs(f32 f);
static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);
static void NuVec4Copy(f32 *dst, f32 *src);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static __declspec(noinline) void NuMtxCopyInline(f32 *dst, f32 *src);
static void NuMtxSetTransInline(f32 *m, f32 *v);

struct __declspec(align(16)) Vec3At5147f0 {
  f32 x, y, z;
  Vec3At5147f0 Add(const Vec3At5147f0 &o);
};

static void NuMtxSetDiagonalInline(f32 *dst, f32 *src);

static void NuMtxMulAffineInline(f32 *dst, f32 *a, f32 *b);

Vec3At5147f0 Vec3At5147f0::Add(const Vec3At5147f0 &o) {
  Vec3At5147f0 r;
  r.x = o.x + x;
  r.y = o.y + y;
  r.z = o.z + z;
  return r;
}

extern f32 SeekValF(f32 current, f32 target, f32 rate);

struct Unk_00514830_s {
  u8 unk_00[0x230];
  i32 value; // 0x230
  void Set(i32 v);
};

void Unk_00514830_s::Set(i32 v) { value = v; }

struct Unk_00514840_s {
  u8 unk_00[0x338];
  f32 value; // 0x338
  f32 Get();
};

f32 Unk_00514840_s::Get() { return value; }

void SeekSixAt514850::Update(f32 dt) {
  if (0) {
    // Something in this object calls these and the call is optimised out: the
    // original has a copy of each. Which function it is isn't known.
    NuSinApprox(0);
    NuCosApprox(0);
    NuVec4Copy(0, 0);
    NuVecScaleInline(0, 0, 0);
    NuVecAddInline(0, 0, 0);
    NuVecSubInline(0, 0, 0);
    NuMtxSetTransInline(0, 0);
    NuMtxSetDiagonalInline(0, 0);
    NuMtxMulAffineInline(0, 0, 0);
  }
  f32 bestVal = 0.0f;
  i32 i;
  dt = dt * 100.0;
  best = 0;
  for (i = 0; i < 6; i++) {
    cur[i] = SeekValF(cur[i], tgt[i], dt);
    f32 d = NuFabs(cur[i] - tgt[i]);
    if (d < 0.001f) {
      tgt[i] = NuRandFloat();
    }
    if (cur[i] > bestVal) {
      best = i;
      bestVal = cur[i];
    }
  }
}

struct Unk_00514920_s {
  u8 unk_00[0x30];
  i32 value; // 0x30
  i32 Get();
};

i32 Unk_00514920_s::Get() { return value; }

i32 Unk_00514930(void) { return 6; }

struct Unk_00514940_s {
  f32 Get(i32 idx);
};

f32 Unk_00514940_s::Get(i32 idx) { return ((f32 *)this)[idx]; }

struct Unk_005149b0_s {
  i32 *values; // 0x0
  i32 Get(i32 idx);
};

struct Unk_00514950_s {
  u8 pad0[8];
  f32 f8;
  u8 padc[0x1c - 0xc];
  f32 f1c;
  void Set(i32 on);
};

void Unk_00514950_s::Set(i32 on) {
  f1c = on ? 1.0f : 0.0f;
  f8 = on ? 0.0f : 1.0f;
}

i32 Unk_005149b0_s::Get(i32 idx) { return values[idx]; }

void SHOPMENU_s::SetIndex(i32 idx, i32 update_ratio) {
  i32 n, c;
  f32 r;
  if (idx >= 0) {
    n = count;
    selected = idx;
    if (n - 1 < idx) {
      c = n - 1;
    } else {
      c = idx;
    }
    selected = c;
    if (update_ratio != 0) {
      r = (f32)c / n;
      ratio = r;
      ratio_target = r;
    }
  }
}

i32 SHOPMENU_s::GetSelected() { return selected; }

f32 SHOPMENU_s::GetRatio() { return ratio; }

f32 SHOPMENU_s::GetFade() { return fade; }

struct Unk00514a80 {
  char pad0[0x24];
  i32 mode;
  bool IsMode1Or3();
};

struct Unk_00514a50_s {
  u8 unk_00[0x1c];
  f32 value; // 0x1c
  f32 Get();
};

f32 Unk_00514a50_s::Get() { return value; }

struct Unk_00514a60_s {
  u8 unk_00[0x4];
  i32 value; // 0x4
  i32 Get();
};

i32 Unk_00514a60_s::Get() { return value; }

struct Unk_00514a70_s {
  u8 unk_00[0x10];
  f32 *values; // 0x10
  f32 Get(i32 idx);
};

f32 Unk_00514a70_s::Get(i32 idx) { return values[idx]; }

bool Unk00514a80::IsMode1Or3() { return mode == 1 || mode == 3; }

struct Unk00514b50 {
  char pad0[0x380];
  f32 v;
  u8 ScaledByte();
};

struct Unk_00514aa0_s {
  u8 unk_00[0x24];
  i32 value; // 0x24
  void Set(i32 v);
};

void Unk_00514aa0_s::Set(i32 v) { value = v; }

struct Unk_00514ab0_s {
  u8 unk_00[8];
  f32 v8; // 0x08
  u8 unk_0c[0x1c - 0xc];
  f32 v1c; // 0x1c
  i32 Check();
};

i32 Unk_00514ab0_s::Check() { return v1c < 0.001f && v8 > (f64)0.999f; }

struct Unk00514af0 {
  char pad0[8];
  f32 v;
  i32 IsAboveEpsilon();
};

i32 Unk00514af0::IsAboveEpsilon() { return v > 0.001f; }

i32 GetUnk009cbce8();
i32 GetUnk009cbbd4();

struct Unk00514b10 {
  u8 pad0[0x38c];
  u8 unk_38c[0x4a4 - 0x38c];
  void *current; // 0x4a4
  i32 Get();
};

i32 Unk00514b10::Get() {
  if (current == unk_38c) {
    return GetUnk009cbce8();
  }
  return GetUnk009cbbd4();
}

i32 Unk_00514b30(void) { return GetUnk009cbce8(); }

bool FUN_004e5960();

bool Unk_00514b40(void) { return FUN_004e5960(); }

u8 Unk00514b50::ScaledByte() {
  f32 dummy = 0.0f;
  return (u8)(v * 128.0f);
}
