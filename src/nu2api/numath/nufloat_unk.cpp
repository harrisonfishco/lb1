// nu2api/numath/nufloat_unk.cpp: NuFsqrt sits between NuVecDist (0x006903e0)
// and NuVec4MtxTransformVU0 (0x00691d80) yet is not inlined into either, so it
// is its own TU.

#include <math.h>

#include "../nucore/common.h"
#include "./nuinline_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

extern "C" f32 NuFsqrt(f32 f) {
  if (f < 0.0f)
    return 0.0f;
  return (f32)sqrt((f64)f);
}

// Mac order: NuFsqrt, NuFmin, NuFmax, NuFrsqrt; here NuFrsqrt comes first.
f32 NuFrsqrt(f32 f) {
  if (f <= 0.0f)
    return 0.0f;
  return 1.0f / (f32)sqrt((f64)f);
}

f32 NuFmax(f32 a, f32 b) { return a > b ? a : b; }

f32 NuFmin(f32 a, f32 b) { return a < b ? a : b; }

// Plain sqrtf; no Mac counterpart (inlined there).
f32 SqrtfUnk00691bc0(f32 f) { return (f32)sqrt((f64)f); }

void Unk_00691be0(void) {}
