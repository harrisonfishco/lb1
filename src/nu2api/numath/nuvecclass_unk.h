#pragma once
// The 16-byte vector and 4x4 matrix whose constructors are emitted by every
// file that has nuinline_unk.h; the exe keeps the ones of pcbatman.cpp, the
// first object. Every member is an inline of the original header: the exe has
// one copy of each, in the first object that uses it. VuVec and VuMtx are the
// Mac's names.

#include "nuinline_fn_unk.h"
#include "numtx_inline_unk.h"

struct nuvec4_s;

struct __declspec(align(16)) VuVec {
  f32 x, y, z, w;

  VuVec(f32 x, f32 y, f32 z, f32 w) { NuVec4Set(&this->x, x, y, z, w); }
  VuVec() {}
  VuVec(const nuvec_s &v) {
    NuVec4Set(&x, ((f32 *)&v)[0], ((f32 *)&v)[1], ((f32 *)&v)[2], 1.0f);
  }
  VuVec(const nuvec4_s &v) {
    NuVec4Set(&x, ((f32 *)&v)[0], ((f32 *)&v)[1], ((f32 *)&v)[2],
              ((f32 *)&v)[3]);
  }
  void Set(f32 nx, f32 ny, f32 nz, f32 nw) { NuVec4Set(&x, nx, ny, nz, nw); }
  void Normalise() { NuVec4NormInline(&x, &x); }
  void Min(const VuVec &v) { NuVecMinInline(&x, &x, (f32 *)&v.x); }
  void Max(const VuVec &v) { NuVecMaxInline(&x, &x, (f32 *)&v.x); }
  VuVec Mul(const f32 *v) const {
    VuVec r;
    NuVec4MulInline(&r.x, (f32 *)&x, (f32 *)v);
    return r;
  }
  VuVec &operator=(const VuVec &v) {
    NuVec4Copy(&x, (f32 *)&v.x);
    return *this;
  }
  VuVec &operator=(const nuvec_s &v) {
    f32 *src = (f32 *)&v;
    NuVec4Set(&x, src[0], src[1], src[2], 1.0f);
    return *this;
  }
  VuVec &operator+=(const VuVec &v) {
    NuVecAddInline(&x, &x, (f32 *)&v.x);
    return *this;
  }
  VuVec &operator-=(const VuVec &v) {
    f32 *src = (f32 *)&v;
    NuVecSubInline(&x, &x, src);
    return *this;
  }
  VuVec &operator*=(f32 s) {
    NuVecScaleInline(&x, &x, s);
    return *this;
  }
  VuVec &operator/=(f32 s) {
    f32 inv = 1.0f / s;
    NuVecScaleInline(&x, &x, inv);
    return *this;
  }
  f32 Length() const { return NuVecMagInline((f32 *)&x); }
  f32 LengthSq() const { return NuVecMagSqrInline((f32 *)&x); }
  VuVec operator+(const VuVec &v) const {
    VuVec r;
    NuVecAddInline(&r.x, (f32 *)&x, (f32 *)&v.x);
    return r;
  }
  VuVec operator-(const VuVec &v) const {
    f32 *a = (f32 *)&x;
    VuVec r;
    NuVecSubInline(&r.x, a, (f32 *)&v.x);
    return r;
  }
  VuVec operator*(f32 s) const {
    VuVec r;
    NuVecScaleInline(&r.x, (f32 *)&x, s);
    return r;
  }
  VuVec operator/(f32 s) const {
    VuVec r;
    f32 inv = 1.0f / s;
    r.x = x * inv;
    r.y = y * inv;
    r.z = z * inv;
    return r;
  }
  f32 Dot(const VuVec &v) const {
    return NuVecDotInline((f32 *)&v.x, (f32 *)&x);
  }
  VuVec operator^(const VuVec &v) const {
    VuVec r;
    NuVecCrossInline(&r.x, (f32 *)&x, (f32 *)&v.x);
    return r;
  }
  void SetOrigin() { NuVec4ZeroW1Inline(&x); }
};

inline VuVec operator*(f32 s, const VuVec &v) {
  f32 *src = (f32 *)&v;
  VuVec r;
  NuVecScaleInline(&r.x, src, s);
  return r;
}

struct __declspec(align(16)) VuMtx {
  f32 m[16];

  VuMtx(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 h, f32 i, f32 j,
        f32 k, f32 l, f32 m, f32 n, f32 o, f32 p) {
    NuVec4Set(this->m, a, b, c, d);
    NuVec4Set(this->m + 4, e, f, g, h);
    NuVec4Set(this->m + 8, i, j, k, l);
    NuVec4Set(this->m + 12, m, n, o, p);
  }
  VuMtx() {}
  VuMtx(const f32 *s) { NuMtxCopyInline(m, (f32 *)s); }
  VuMtx &operator=(const VuMtx &s) {
    NuMtxCopyInline(m, (f32 *)s.m);
    return *this;
  }
  VuMtx &operator*=(const VuMtx &b) {
    NuMtxMulAffineInline(m, m, (f32 *)b.m);
    return *this;
  }
  VuMtx operator*(const VuMtx &b) const {
    VuMtx r;
    NuMtxMulAffineInline(r.m, (f32 *)m, (f32 *)b.m);
    return r;
  }
  void SetTranslation(const VuVec &v) { NuMtxSetTransInline(m, (f32 *)&v.x); }
  void SetDiagonal(const VuVec &v) { NuMtxSetDiagonalInline(m, (f32 *)&v.x); }
  void SetRotX(i32 a) { NuMtxSetRotX3x3Inline(m, a); }
  void SetRotY(i32 a) { NuMtxSetRotY3x3Inline(m, a); }
  void SetRotXYZ(i32 *a) { NuMtxSetRotXYZ3x3Inline(m, a); }
};

inline VuVec operator*(const VuVec &v, const VuMtx &m) {
  VuVec r;
  NuVecMtxTransformInline(&r.x, (f32 *)&v.x, (f32 *)m.m);
  return r;
}
