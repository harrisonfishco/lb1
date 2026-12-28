// nu2api/numath/nuvec4_unk.cpp: VU0-named generic fallbacks after NuFsqrt
// (0x00691b30), like saga's numaths.c.

#include "../nu2api_types.h"
#include "./nuinline_unk.h"
#include "./nutrig_unk.h"
#include "numath.h"
#include "numath_types.h"
#include "nuvec4.h"
#include "nuvec4_state.h"
#include <math.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

// GLOBAL: LEGOBATMAN 0x00ad3c00
static NUVEC tempvec = {0};
// GLOBAL: LEGOBATMAN 0x00ad3c0c
static NUVEC4 tempvec4 = {0};
// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00691c20
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00691cc0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00691cd0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// TCS layout, from saga-pc externals.h
typedef struct D3DXMATRIX D3DXMATRIX;

extern "C" D3DXMATRIX *__stdcall
D3DXMatrixMultiply(D3DXMATRIX *, const D3DXMATRIX *, const D3DXMATRIX *);

typedef struct nuplane_s NUPLANE;
struct NUANGVEC;
struct NuAngVecUnk;

i32 NuPlnLine(NUPLANE *plane, NUVEC *s, NUVEC *e, NUVEC *out);

// FUNCTION: LEGOBATMAN 0x00691cf0
i32 Unk_00691cf0(NUPLANE *plane, NUVEC *s, NUVEC *e, NUVEC *out) {
  return NuPlnLine(plane, s, e, out);
}

// FUNCTION: LEGOBATMAN 0x00691d00
i32 Unk_00691d00(void) { return 0; }

void NuMtxSetRotateXYZUnk(numtx_s *m, struct CutAngVec3 *angles);
void NuMtxScale(NUMTX *m, NUVEC *s);

// FUNCTION: LEGOBATMAN 0x00691d10
void NuMtxSetRotateXYZVU0(NUMTX *m, NUANGVEC *a) {
  NuMtxSetRotateXYZUnk((numtx_s *)m, (struct CutAngVec3 *)a);
}

// FUNCTION: LEGOBATMAN 0x00691d20
void NuMtxScaleVU0(NUMTX *m, NUVEC *s) { NuMtxScale(m, s); }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x00691d30
void NuMtxMulArrayVU0(NUMTX *out, NUMTX *left, NUMTX *right, i32 count) {
  while (count-- != 0) {
    D3DXMatrixMultiply(((D3DXMATRIX *)(out)), ((D3DXMATRIX *)(left)),
                       ((D3DXMATRIX *)(right)));
    ++out;
    ++left;
    ++right;
  }
}

void NuMtxMulR(NUMTX *m, NUMTX *m0, NUMTX *m1);

// FUNCTION: LEGOBATMAN 0x00691d70
void NuMtxMulRVU0(NUMTX *m, NUMTX *m0, NUMTX *m1) { NuMtxMulR(m, m0, m1); }

void NuVec4Scale(NUVEC4 *out, NUVEC4 *input, f32 scale);

// FUNCTION: LEGOBATMAN 0x00691d80
void Unk_00691d80(NUVEC4 *out, NUVEC4 *input, f32 scale) {
  NuVec4Scale(out, input, scale);
}

void NuMtxPreScale(NUMTX *m, NUVEC *s);

// FUNCTION: LEGOBATMAN 0x00691da0
void NuMtxPreScaleVU0(NUMTX *m, NUVEC *s) { NuMtxPreScale(m, s); }

// FUNCTION: LEGOBATMAN 0x00691db0
extern "C" void NuVec4MtxTransformVU0(nuvec4_s *out, nuvec4_s *in, numtx_s *m) {
  f32 y = in->x * m->m01 + in->y * m->m11 + in->z * m->m21 + in->w * m->m31;
  f32 z = in->x * m->m02 + in->y * m->m12 + in->z * m->m22 + in->w * m->m32;
  f32 w = in->x * m->m03 + in->y * m->m13 + in->z * m->m23 + in->w * m->m33;
  out->x = in->x * m->m00 + in->y * m->m10 + in->z * m->m20 + in->w * m->m30;
  out->y = y;
  out->z = z;
  out->w = w;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x00691e60
void NuVec4MtxRotateVU0(NUVEC4 *out, NUVEC4 *input, NUMTX *matrix) {
  f32 y =
      matrix->m01 * input->x + matrix->m11 * input->y + matrix->m21 * input->z;
  f32 z =
      matrix->m02 * input->x + matrix->m12 * input->y + matrix->m22 * input->z;
  out->x =
      matrix->m10 * input->y + input->x * matrix->m00 + matrix->m20 * input->z;
  out->y = y;
  out->z = z;
  out->w = input->w;
}

// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x00691ed0
void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right) {
  D3DXMatrixMultiply((D3DXMATRIX *)result, (D3DXMATRIX *)left,
                     (D3DXMATRIX *)right);
}

void NuMtxMul(numtx_s *m, numtx_s *m0, numtx_s *m1);

// FUNCTION: LEGOBATMAN 0x00691ef0
void FUN_00691ef0(numtx_s *m, numtx_s *m0, ...) {
  va_list args;
  va_start(args, m0);
  NuMtxMul(m, m0, *va_arg(args, numtx_s **));
  va_end(args);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x00691f10
void NuVec4MtxTransformVU0x2(NUVEC4 *out, NUVEC4 *in, NUMTX *m) {
  i32 i;
  for (i = 0; i < 2; ++i) {
    f32 y =
        ((in->y * m->m11 + in->x * m->m01) + (in->z * m->m21)) + in->w * m->m31;
    f32 z =
        (((in->y * m->m12) + in->x * m->m02) + in->z * m->m22) + in->w * m->m32;
    f32 w = (((m->m03 * in->x) + (m->m13 * in->y)) + in->z * m->m23) +
            in->w * m->m33;
    f32 x =
        ((in->x * m->m00 + in->y * m->m10) + in->z * m->m20) + in->w * m->m30;
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
    ++out;
    ++in;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x00691fe0
extern "C" void NuVec4MtxTransformVU0x3(NUVEC4 *out, NUVEC4 *in, NUMTX *m) {
  i32 i;
  for (i = 0; i < 3; ++i) {
    f32 y =
        ((in->y * m->m11 + in->x * m->m01) + (in->z * m->m21)) + in->w * m->m31;
    f32 z =
        (((in->y * m->m12) + in->x * m->m02) + in->z * m->m22) + in->w * m->m32;
    f32 w = (((m->m03 * in->x) + (m->m13 * in->y)) + in->z * m->m23) +
            in->w * m->m33;
    f32 x =
        ((in->x * m->m00 + in->y * m->m10) + in->z * m->m20) + in->w * m->m30;
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
    ++out;
    ++in;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x006920b0
void NuVec4MtxTransformVU0x4(NUVEC4 *out, NUVEC4 *in, NUMTX *m) {
  i32 i;
  for (i = 0; i < 4; ++i) {
    f32 y =
        ((in->y * m->m11 + in->x * m->m01) + (in->z * m->m21)) + in->w * m->m31;
    f32 z =
        (((in->y * m->m12) + in->x * m->m02) + in->z * m->m22) + in->w * m->m32;
    f32 w = (((m->m03 * in->x) + (m->m13 * in->y)) + in->z * m->m23) +
            in->w * m->m33;
    f32 x =
        ((in->x * m->m00 + in->y * m->m10) + in->z * m->m20) + in->w * m->m30;
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
    ++out;
    ++in;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x00692180
void NuMtxPreScaleUVU0(NUMTX *matrix, f32 scale) {
  matrix->m00 *= scale;
  matrix->m01 *= scale;
  matrix->m02 *= scale;
  matrix->m10 *= scale;
  matrix->m11 *= scale;
  matrix->m12 *= scale;
  matrix->m20 *= scale;
  matrix->m21 *= scale;
  matrix->m22 *= scale;
}

// FUNCTION: LEGOBATMAN 0x006921e0
void FUN_006921e0(NUMTX *m, i32 *a) {
  f32 cosx = NuCosApprox(a[0]);
  f32 sinx = NuSinApprox(a[0]);
  f32 cosy = NuCosApprox(a[1]);
  f32 siny = NuSinApprox(a[1]);
  f32 cosz = NuSinApprox(0x4000);
  f32 sinz = NuSinApprox(0);

  m->m00 = cosy * cosz;
  m->m01 = cosy * sinz;
  m->m02 = -siny;
  m->m03 = 0.0f;
  m->m10 = sinx * siny * cosz - cosx * sinz;
  m->m11 = sinx * siny * sinz + cosx * cosz;
  m->m12 = sinx * cosy;
  m->m13 = 0.0f;
  m->m20 = cosx * siny * cosz + sinx * sinz;
  m->m21 = cosx * siny * sinz - sinx * cosz;
  m->m22 = cosx * cosy;
  m->m23 = 0.0f;
  m->m30 = 0.0f;
  m->m31 = 0.0f;
  m->m32 = 0.0f;
  m->m33 = 1.0f;
}

// FUNCTION: LEGOBATMAN 0x006922f0
void FUN_006922f0(NUMTX *m, NUMTX *m0) {
  f32 t;

  f32 tx = -m0->m30;
  f32 ty = -m0->m31;
  f32 tz = -m0->m32;

  t = m0->m01;
  m->m01 = m0->m10;
  m->m10 = t;
  t = m0->m02;
  m->m02 = m0->m20;
  m->m20 = t;
  t = m0->m12;
  m->m12 = m0->m21;
  m->m21 = t;
  m->m00 = m0->m00;
  m->m11 = m0->m11;
  m->m22 = m0->m22;
  m->m30 = m->m00 * tx + m->m10 * ty + m->m20 * tz;
  m->m31 = m->m01 * tx + m->m11 * ty + m->m21 * tz;
  m->m32 = m->m02 * tx + m->m12 * ty + m->m22 * tz;
  m->m23 = 0.0f;
  m->m13 = m->m23;
  m->m03 = m->m13;
  m->m33 = 1.0f;
}

// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x006923d0
f32 randyfloat(void) { return rand() / 32767.0; }

// FUNCTION: LEGOBATMAN 0x006923f0
i32 Unk_006923f0(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x00692400
void NuVecInvMtxRotateTranslate_00692400(NUVEC *out, NUVEC *v, NUMTX *m) {
  f32 x = v->x - m->m30;
  f32 y = v->y - m->m31;
  f32 z = v->z - m->m32;
  out->x = x * m->m00 + y * m->m01 + z * m->m02;
  out->y = x * m->m10 + y * m->m11 + z * m->m12;
  out->z = x * m->m20 + y * m->m21 + z * m->m22;
}

// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x00692480
NUVEC *makenuvec(f32 x, f32 y, f32 z) {
  tempvec.x = x;
  tempvec.y = y;
  tempvec.z = z;
  return &tempvec;
}

// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x006924b0
NUVEC4 *makenuvec4(f32 x, f32 y, f32 z, f32 w) {
  tempvec4.x = x;
  tempvec4.y = y;
  tempvec4.z = z;
  tempvec4.w = w;
  return &tempvec4;
}

// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x006924e0
u32 NuVecToRGBA(NUVEC *v, f32 alpha) {
  u32 red = (v->x + 1.0f) * 127.5f;
  u32 green = (v->y + 1.0f) * 127.5f;
  u32 blue = (v->z + 1.0f) * 127.5f;
  u32 opacity = alpha * 255.0f;
  return (opacity << 24) + (red << 16) + (green << 8) + blue;
}

// TCS layout, from saga-pc nu2api/numath/nuquat.h

void NuMtxInv(numtx_s *m, numtx_s *m0);

// FUNCTION: LEGOBATMAN 0x006925b0
f32 NuVecNormVU0(NUVEC *out, NUVEC *v) {
  f32 magnitude = sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
  NUVEC normalized;
  if (magnitude != 0.0f) {
    normalized.x = v->x / magnitude;
    normalized.y = v->y / magnitude;
    normalized.z = v->z / magnitude;
  } else {
    normalized.x = 0.0f;
    normalized.y = 0.0f;
    normalized.z = 0.0f;
  }
  out->x = normalized.x;
  out->y = normalized.y;
  out->z = normalized.z;
  return magnitude;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x00692650
void NuVec4MtxInvTransformVU0(NUVEC4 *out, NUVEC4 *v, NUMTX *matrix) {
  NUMTX inverse;
  NuMtxInv(&inverse, matrix);
  NuVec4MtxTransformVU0(out, v, &inverse);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x00692680
void NuVec4MtxInvRotVU0(NUVEC4 *out, NUVEC4 *v, NUMTX *m) {
  f32 y = v->x * m->m10 + v->y * m->m11 + v->z * m->m12;
  f32 z = v->x * m->m20 + v->y * m->m21 + v->z * m->m22;
  f32 w = v->x * m->m30 + v->y * m->m31 + v->z * m->m32;
  out->x = v->x * m->m00 + v->y * m->m01 + v->z * m->m02;
  out->y = y;
  out->z = z;
  out->w = w;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x00692710
f32 NuVecDiffVU0(NUVEC *a, NUVEC *b) {
  f32 x = a->x - b->x;
  f32 y = a->y - b->y;
  f32 z = a->z - b->z;
  f32 squared = x * x + y * y + z * z;
  return NuFsqrt(squared);
}

// FUNCTION: LEGOBATMAN 0x00692770
f32 NuVecMagVU0(NUVEC *v) {
  f32 squared = v->x * v->x + v->y * v->y + v->z * v->z;
  f32 root = (f32)sqrt((double)squared);
  f32 m = root;
  return m;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x006927b0
f32 NuVecDiffSqrVU0(NUVEC *a, NUVEC *b) {
  f32 x = a->x - b->x;
  f32 y = a->y - b->y;
  f32 z = a->z - b->z;
  f32 squared = x * x + y * y + z * z;
  return squared;
}

// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x00692800
void NuQuatLerp2(NUQUAT *out, NUQUAT *from, NUQUAT *to, f32 t) {
  f32 dot =
      to->x * from->x + to->y * from->y + to->z * from->z + to->w * from->w;
  if (dot < 0.0f) {
    out->x = (to->x + from->x) * t - from->x;
    out->y = (to->y + from->y) * t - from->y;
    out->z = (to->z + from->z) * t - from->z;
    out->w = (to->w + from->w) * t - from->w;
  } else {
    out->x = (to->x - from->x) * t + from->x;
    out->y = (to->y - from->y) * t + from->y;
    out->z = (to->z - from->z) * t + from->z;
    out->w = (to->w - from->w) * t + from->w;
  }
}

// FUNCTION: LEGOBATMAN 0x006928c0
void FUN_006928c0(NUVEC *out, NUVEC *v, NUMTX *m) {
  f32 y = m->m01 * v->x + m->m11 * v->y + m->m21 * v->z + m->m31;
  f32 z = m->m02 * v->x + m->m12 * v->y + m->m22 * v->z + m->m32;
  out->x = m->m10 * v->y + v->x * m->m00 + m->m20 * v->z + m->m30;
  out->y = y;
  out->z = z;
}

// FUNCTION: LEGOBATMAN 0x00692930
NUMTX *NuMtxMulH(NUMTX *dst, const NUMTX *a, const NUMTX *b) {
  return (NUMTX *)D3DXMatrixMultiply((D3DXMATRIX *)dst, (D3DXMATRIX *)a,
                                     (D3DXMATRIX *)b);
}

// FUNCTION: LEGOBATMAN 0x00692950
void FUN_00692950(NUVEC4 *out, NUVEC4 *in, NUMTX *m) {
  NuVec4MtxTransformVU0(out, in, m);
}
