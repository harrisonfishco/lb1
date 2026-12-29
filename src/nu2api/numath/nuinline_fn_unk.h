#pragma once
// The rest of the header statics: nuinline_scalar_unk.h explains them. A file
// of nu3d also uses the blocks under NU3D_INLINES, which need the vector and
// SSE types.

#include "nuinline_scalar_unk.h"

// 23 bytes, dst in ecx, src in eax.
static void NuVec4Copy(f32 *dst, f32 *src) {
  dst[0] = src[0];
  dst[1] = src[1];
  dst[2] = src[2];
  dst[3] = src[3];
}

// 28 bytes, v in eax.
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w) {
  v[0] = x;
  v[1] = y;
  v[2] = z;
  v[3] = w;
}

// 16 bytes, v in eax: xyz = 0, w = 1; name unproven.
static void NuVec4ZeroW1Inline(f32 *v) {
  v[0] = 0.0f;
  v[1] = 0.0f;
  v[2] = 0.0f;
  v[3] = 1.0f;
}

// 29 bytes, out on the stack, a in ecx, b in eax; name unproven.
static void NuVecAddInline(f32 *out, f32 *a, f32 *b) {
  out[0] = a[0] + b[0];
  out[1] = a[1] + b[1];
  out[2] = a[2] + b[2];
}

// 29 bytes, out on the stack, a in ecx, b in eax; name unproven.
static void NuVecSubInline(f32 *out, f32 *a, f32 *b) {
  out[0] = a[0] - b[0];
  out[1] = a[1] - b[1];
  out[2] = a[2] - b[2];
}

// 29 bytes, dst in ecx, src in eax.
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s) {
  dst[0] = src[0] * s;
  dst[1] = src[1] * s;
  dst[2] = src[2] * s;
}

#ifdef NU3D_INLINES
static __declspec(noinline) void Nu3dIncludesVecNeg(NUVEC *destination,
                                                    const NUVEC *source) {
  destination->x = -source->x;
  destination->y = -source->y;
  destination->z = -source->z;
}
#endif

// Global vector functions (nuvec_unk.cpp) wrapped by the statics below; struct
// tags only, so this header still needs no vector types.
struct nuvec_s;
struct numtx_s;
#ifdef __cplusplus
extern "C" {
#endif
f32 NuVecNorm(struct nuvec_s *out, struct nuvec_s *v);
void NuVecCross(struct nuvec_s *out, const struct nuvec_s *left,
                const struct nuvec_s *right);
#ifdef __cplusplus
}
#endif
void NuVecMax(struct nuvec_s *v, struct nuvec_s *v0, struct nuvec_s *v1);
void NuVecMin(struct nuvec_s *v, struct nuvec_s *v0, struct nuvec_s *v1);
void NuVecMtxTransform(struct nuvec_s *out, struct nuvec_s *v,
                       struct numtx_s *m);

// 18 bytes, out in esi, v in eax: normalise xyz, w = 1; name unproven.
static void NuVec4NormInline(f32 *out, f32 *v) {
  NuVecNorm((struct nuvec_s *)out, (struct nuvec_s *)v);
  out[3] = 1.0f;
}

// 16-byte wrappers, out on the stack, a in ecx, b in eax; names unproven.
static void NuVecCrossInline(f32 *out, f32 *a, f32 *b) {
  NuVecCross((struct nuvec_s *)out, (struct nuvec_s *)a, (struct nuvec_s *)b);
}

#ifdef NU3D_INLINES
static void AnimQuatNegate(f32 *q) {
  _mm_store_ps(q, _mm_sub_ps(_mm_setzero_ps(), _mm_load_ps(q)));
}

static f32 Vec4Dot(const f32 *a, const f32 *o) {
  __m128 b = _mm_mul_ps(_mm_load_ps(o), _mm_load_ps(a));
  __m128 t = _mm_add_ps(_mm_shuffle_ps(b, b, 0x4e), b);
  t = _mm_add_ss(_mm_shuffle_ps(t, t, 0xb1), t);
  return t.m128_f32[0];
}

// from saga-pc nu2api/nu3d_includes.cpp
static void AnimQuatAlign(f32 *quat, const f32 *reference) {
  if (Vec4Dot(reference, quat) < 0.0f) {
    AnimQuatNegate(quat);
  }
}

// from saga-pc nu2api/nu3d_includes.cpp (AnimQuatLerp)
static void AnimQuatLerp(f32 *out, const f32 *a, const f32 *b, f32 fraction) {
  _mm_store_ps(out,
               _mm_add_ps(_mm_mul_ps(_mm_sub_ps(_mm_load_ps(b), _mm_load_ps(a)),
                                     _mm_set1_ps(fraction)),
                          _mm_load_ps(a)));
}

static void VuVecNormaliseSse(f32 *out, f32 *src_) {
  __m128 v = _mm_load_ps(src_);
  __m128 sq = _mm_mul_ps(v, v);
  __m128 t = _mm_add_ps(_mm_shuffle_ps(sq, sq, 0x4e), sq);
  t = _mm_add_ps(_mm_shuffle_ps(t, t, 0xb1), t);
  __m128 inv = _mm_div_ss(_mm_load_ps((f32 *)&vumtx_identity), _mm_sqrt_ss(t));
  _mm_store_ps(out, _mm_mul_ps(_mm_shuffle_ps(inv, inv, 0), v));
}

// from saga-pc nu2api/nu3d_includes.cpp (NuQuatMulAligned)
static void NuQuatMulAligned(f32 *out, const f32 *parent, const f32 *rotation) {
  __m128 p = _mm_load_ps(parent);
  __m128 q = _mm_load_ps(rotation);
  __m128 a = _mm_mul_ps(q, p);
  q = _mm_shuffle_ps(q, q, 0x1b);
  __m128 b = _mm_mul_ps(q, p);
  q = _mm_shuffle_ps(q, q, 0xb1);
  __m128 c = _mm_mul_ps(q, p);
  a = _mm_sub_ps(_mm_setzero_ps(), a);
  q = _mm_shuffle_ps(q, q, 0x1b);
  __m128 d = _mm_mul_ps(q, p);
  c = _mm_shuffle_ps(c, c, 0x36);
  d = _mm_shuffle_ps(d, d, 0x6c);
  b = _mm_shuffle_ps(b, b, 0xb4);
  __m128 t0 = _mm_unpacklo_ps(b, c);
  __m128 t1 = _mm_unpacklo_ps(d, a);
  b = _mm_unpackhi_ps(b, c);
  d = _mm_unpackhi_ps(d, a);
  c = _mm_movelh_ps(b, d);
  a = _mm_movelh_ps(t0, t1);
  a = _mm_add_ps(a, _mm_movehl_ps(t1, t0));
  a = _mm_add_ps(a, c);
  d = _mm_movehl_ps(d, b);
  _mm_store_ps(out, _mm_sub_ps(a, d));
}
#endif

// 29 bytes, a in ecx, b in eax; name unproven.
static f32 NuVecDotInline(f32 *a, f32 *b) {
  return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

// 33 bytes, v in eax; name unproven.
static f32 NuVecMagSqrInline(f32 *v) {
  return v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
}

// NuFsqrt is declared in nufloat.h.

// 46 bytes, v in eax; name unproven.
static f32 NuVecMagInline(f32 *v) {
  return NuFsqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

#ifdef NU3D_INLINES
static void NuVec4AbsPrivate(f32 *out, const f32 *in) {
  NuVec4FabsStore(out[0], in[0]);
  NuVec4FabsStore(out[1], in[1]);
  NuVec4FabsStore(out[2], in[2]);
  NuVec4FabsStore(out[3], in[3]);
}
#endif

static void NuVecMinInline(f32 *out, f32 *a, f32 *b) {
  NuVecMin((struct nuvec_s *)out, (struct nuvec_s *)a, (struct nuvec_s *)b);
}

static void NuVecMaxInline(f32 *out, f32 *a, f32 *b) {
  NuVecMax((struct nuvec_s *)out, (struct nuvec_s *)a, (struct nuvec_s *)b);
}

#ifdef AI_INLINES // AIBugPit.cpp alone
static i32 NuVecInBoxInline(f32 *p, f32 *min, f32 *max) {
  if (p[0] > min[0] && p[0] < max[0] && p[1] > min[1] && p[1] < max[1] &&
      p[2] > min[2] && p[2] < max[2])
    return 1;
  return 0;
}
#endif

#ifdef NU3D_INLINES
static void NuMtxCopyRaw(f32 *dst, f32 *src) {
  dst[0] = src[0];
  dst[1] = src[1];
  dst[2] = src[2];
  dst[3] = src[3];
  dst[4] = src[4];
  dst[5] = src[5];
  dst[6] = src[6];
  dst[7] = src[7];
  dst[8] = src[8];
  dst[9] = src[9];
  dst[10] = src[10];
  dst[11] = src[11];
  dst[12] = src[12];
  dst[13] = src[13];
  dst[14] = src[14];
  dst[15] = src[15];
}
#endif

// 128 bytes, dst in ecx, src in eax; name unproven.
static void NuMtxCopyInline(f32 *dst, f32 *src) {
  dst[0] = src[0];
  dst[1] = src[1];
  dst[2] = src[2];
  dst[3] = src[3];
  dst[4] = src[4];
  dst[5] = src[5];
  dst[6] = src[6];
  dst[7] = src[7];
  dst[8] = src[8];
  dst[9] = src[9];
  dst[10] = src[10];
  dst[11] = src[11];
  dst[12] = src[12];
  dst[13] = src[13];
  dst[14] = src[14];
  dst[15] = src[15];
}

// Name unproven; the exe's only copy is job_occlusion.cpp's, unoptimised.
static void NuVec4MulInline(f32 *out, f32 *a, f32 *b) {
  out[0] = a[0] * b[0];
  out[1] = a[1] * b[1];
  out[2] = a[2] * b[2];
  out[3] = a[3] * b[3];
}

// The point (v, 1) by a 4x4 matrix. Name unproven; one copy, as above.
static void NuVec4MtxTransformInline(f32 *out, f32 *v, f32 *m) {
  out[0] = v[0] * m[0] + v[1] * m[4] + v[2] * m[8] + m[12];
  out[1] = v[0] * m[1] + v[1] * m[5] + v[2] * m[9] + m[13];
  out[2] = v[0] * m[2] + v[1] * m[6] + v[2] * m[10] + m[14];
  out[3] = v[0] * m[3] + v[1] * m[7] + v[2] * m[11] + m[15];
}

static void NuVecMtxTransformInline(f32 *out, f32 *v, f32 *m) {
  NuVecMtxTransform((struct nuvec_s *)out, (struct nuvec_s *)v,
                    (struct numtx_s *)m);
}

#ifdef NU3D_INLINES
static void VisibilityTransformFour(NUVEC4 *out, NUVEC *point, NUMTX *matrix) {
  out->x = matrix->m10 * point->y + point->x * matrix->m00 +
           matrix->m20 * point->z + matrix->m30;
  out->y = matrix->m01 * point->x + matrix->m11 * point->y +
           matrix->m21 * point->z + matrix->m31;
  out->z = matrix->m02 * point->x + matrix->m12 * point->y +
           matrix->m22 * point->z + matrix->m32;
  out->w = matrix->m03 * point->x + matrix->m13 * point->y +
           matrix->m23 * point->z + matrix->m33;
}

static void Unk_006fd8f0(NUVEC *output, const NUVEC *input,
                         const NUMTX *matrix) {
  f32 x =
      input->x * matrix->m00 + input->y * matrix->m10 + input->z * matrix->m20;
  f32 y =
      input->x * matrix->m01 + input->y * matrix->m11 + input->z * matrix->m21;
  f32 z =
      input->x * matrix->m02 + input->y * matrix->m12 + input->z * matrix->m22;
  output->z = z;
  output->x = x;
  output->y = y;
}

static void Unk_006fd950(NUMTX *out, NUMTX *left, NUMTX *right, i32 count) {
  NuMtxMulArrayVU0(out, left, right, count);
}
#endif

// 29 bytes, m in eax, v in ecx: row 3 = v, then w = 1. The copy has to be the
// inlined NuVec4Copy: written out, the dead v[3] store is dropped. Name
// unproven.
static void NuMtxSetTransInline(f32 *m, f32 *v) {
  NuVec4Copy(m + 12, v);
  m[15] = 1.0f;
}

#ifndef NU3D_INLINES // nu3d has members of its own before these
#include "nuinline_prim_unk.h"
#endif
