#pragma once
// Small header statics that every user TU gets its own out-of-line copy of:
// VC8 emits a referenced static even when every call to it was inlined, and
// the incremental link keeps the unreferenced COMDAT. Each copy is annotated
// in its own .cpp by re-declaring the prototype under the annotation (as for
// NuSinApprox in nutrig_unk.h). NuFabs/NuFdiv after saga nufloat.h; the other
// names are unproven (the Mac inlines them all). The vector helpers take raw
// float pointers so this header does not pull in the vector types.
// The order is the exe's: VC8 emits the copies in the order written here.

#include "../nucore/common.h"
#include "nufloat.h"

static f32 NuFabs(f32 f) {
  u32 bits = *(u32 *)&f & 0x7fffffff;
  return *(f32 *)&bits;
}

// The PowerPC's fsel; name unproven. Only nuvec_unk.cpp has it.
#ifdef NUMATH_INLINES
static f32 NuFsel(f32 test, f32 positive, f32 other) {
  if (test > 0.0f)
    test = positive;
  else
    test = other;
  return test;
}
#endif

static f32 NuFdiv(f32 a, f32 b) {
  if (a == 0.0f || b == 0.0f)
    return 0.0f;
  return a / b;
}

// 22 bytes, a in eax, b on the stack: saga's NuAngSub with a >= 0x8000 test
// (NuAngSub is a global on the Mac); emitted between NuFdiv and NuFsign. Name
// unproven.
static i32 NuAngSubInline(i32 a, i32 b) {
  i32 d = (a - b) & 0xffff;
  if (d >= 0x8000)
    d -= 0x10000;
  return d;
}

// -1, 0 or 1 (the global NuFsign has no 0 case).
static f32 NuFsign(f32 f) {
  if (f > 0.0f)
    return 1.0f;
  if (f < 0.0f)
    return -1.0f;
  return 0.0f;
}

#define POW2(x) ((x) * (x))
#define POW3(x) ((x) * POW2(x))
#define POW4(x) (POW2(x) * POW2(x))
#define POW5(x) (POW2(x) * POW3(x))

// 319 bytes. Mac `_NuASin` is a local 't' in many TUs; saga nutrig.h body,
// with Batman's clamps compiled as NuFsign. The parenthesised products keep
// faddp with negative constants.
// numainfilter_gen_unk.cpp defines NUASIN_LINKAGE empty: other files call its
// copy (0x006fcf90).
#ifndef NUASIN_LINKAGE
#define NUASIN_LINKAGE static
#endif
NUASIN_LINKAGE i16 NuASin(f32 sin) {
  f32 abs = NuFabs(sin);
  f32 sqrt = NuFsqrt(1.0f - sin * sin);
  f32 a = sqrt < abs ? sqrt : abs;
  f32 b = NuFsign(abs - 0.70710677f);
  f32 c = NuFsign(sin);
  f32 d = b * c + c;
  return (i16)((d * 0.785398f + (-1.0f * (b * c * a)) +
                (-0.166667f * (b * c * a) * POW2(b * c * a)) +
                (-0.075f * POW2(b * c * a) * POW3(b * c * a)) +
                (-0.0446429f * POW3(b * c * a) * POW4(b * c * a)) +
                (-0.0303819f * POW4(b * c * a) * POW5(b * c * a))) *
               10430.4f);
}

// saga-pc's NuACos.
static i16 NuACos(f32 cos) { return 0x4000 - NuASin(cos); }

#undef POW2
#undef POW3
#undef POW4
#undef POW5

#include "nutrig_unk.h" // NuSinApprox, NuCosApprox: here in the exe's order

// 11 bytes, v in eax; name unproven.
static void NuVecZeroInline(f32 *v) { v[0] = v[1] = v[2] = 0.0f; }
