// batman/unk_005c3640.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x005c3640
static f32 NuFabs(f32 f);
#define POW2(x) ((x) * (x))
#define POW3(x) ((x) * POW2(x))
#define POW4(x) (POW2(x) * POW2(x))
#define POW5(x) (POW2(x) * POW3(x))

// This TU's header static (Mac `_NuASin` 't') returns i16: NuACos only matches
// so. The nuinline_unk.h copy returns i32 and is unused here.
// FUNCTION: LEGOBATMAN 0x005c3690
static i16 NuASin16(f32 sin) {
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

#undef POW2
#undef POW3
#undef POW4
#undef POW5

// FUNCTION: LEGOBATMAN 0x005c37d0
extern "C" i16 NuACos(f32 cos) { return 0x4000 - NuASin16(cos); }

// FUNCTION: LEGOBATMAN 0x005c37f0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005c3890
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005c38c0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x005c38e0
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x005c3900
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x005c3940
static void NuVec4NormInline(f32 *out, f32 *v);
// FUNCTION: LEGOBATMAN 0x005c3960
static void NuVecCrossInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x005c3970
static f32 NuVecDotInline(f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x005c3990
static f32 NuVecMagSqrInline(f32 *v);
// FUNCTION: LEGOBATMAN 0x005c3a50
static void NuVecMtxTransformInline(f32 *out, f32 *v, f32 *m);
// FUNCTION: LEGOBATMAN 0x005c3a60
static void NuMtxSetTransInline(f32 *m, f32 *v);

__forceinline static void RowSetUnk(f32 *v, f32 x, f32 y, f32 z, f32 w) {
  v[0] = x;
  v[1] = y;
  v[2] = z;
  v[3] = w;
}

// Rotation about X: angle in esi, matrix in edx (custom register convention).
// FUNCTION: LEGOBATMAN 0x005c3a80
__declspec(noinline) static void MtxRotXUnk(f32 *m, i32 angle) {
  f32 c = NuSinApprox(angle + 0x4000);
  f32 s = NuSinApprox(angle);
  m[0] = 1.0f;
  m[1] = 0.0f;
  m[2] = 0.0f;
  RowSetUnk(m + 4, 0.0f, c, s, m[7]);
  RowSetUnk(m + 8, 0.0f, -s, c, m[11]);
}

// Rotation about Y: angle in esi, matrix in edx.
// FUNCTION: LEGOBATMAN 0x005c3af0
__declspec(noinline) static void MtxRotYUnk(f32 *m, i32 angle) {
  f32 c = NuSinApprox(angle + 0x4000);
  f32 s = NuSinApprox(angle);
  m[0] = c;
  m[1] = 0.0f;
  m[2] = -s;
  RowSetUnk(m + 4, 0.0f, 1.0f, 0.0f, m[7]);
  RowSetUnk(m + 8, s, 0.0f, c, m[11]);
}

// Mac: class VuVec (16 bytes, 16-aligned); only what is used here.
struct __declspec(align(16)) VuVec {
  f32 x, y, z, w;
  VuVec operator^(const VuVec &v) const;
};

// The cross product (Mac `VuVec::operator^(VuVec const&) const`): the one
// out-of-line copy of this inline method landed in this TU.
// FUNCTION: LEGOBATMAN 0x005c3d90
inline VuVec VuVec::operator^(const VuVec &v) const {
  VuVec r;
  NuVecCross((struct nuvec_s *)&r, (struct nuvec_s *)this,
             (struct nuvec_s *)&v);
  return r;
}

void Unk_InlineUser_VuVec_005c3d90(VuVec *a, const VuVec *b) { *a = *a ^ *b; }

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005c3640(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
  v[3] = NuACos(a);
  NuVecAddInline(v, v + 4, v + 8);
  NuVecSubInline(v, v + 4, v + 8);
  v[12] = NuVecDotInline(v, v + 4);
  v[13] = NuVecMagSqrInline(v);
  NuVec4NormInline(v, v + 4);
  NuVecCrossInline(v, v + 4, v + 8);
  NuVecMtxTransformInline(v, v + 4, v + 8);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_005c3a60(f32 *v, i32 i) {
  NuMtxSetTransInline(v + 16, v);
}

struct MtxUnk005c3dc0 {
  f32 m[16];
  void SetRotX(i32 angle);
  void SetRotY(i32 angle);
};

// FUNCTION: LEGOBATMAN 0x005c3dc0
void MtxUnk005c3dc0::SetRotX(i32 angle) { MtxRotXUnk(m, angle); }

// Keeps MtxRotYUnk alive (its real caller is not known).
void MtxUnk005c3dc0::SetRotY(i32 angle) { MtxRotYUnk(m, angle); }

struct Blk64 {
  int d[16];
};

struct Blk64Holder {
  Blk64 b;
  Blk64Holder &operator=(const Blk64Holder &o);
};

// FUNCTION: LEGOBATMAN 0x005c3dd0
Blk64Holder &Blk64Holder::operator=(const Blk64Holder &o) {
  b = o.b;
  return *this;
}

// FUNCTION: LEGOBATMAN 0x005c3df0
void Unk_005c3df0(void) {}
