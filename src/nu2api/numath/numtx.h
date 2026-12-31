#pragma once
// Layout from ref/saga/src/nu2api/numath/numtx.h.

#include "nuvec.h"

typedef struct numtx_s {
  f32 m00;
  f32 m01;
  f32 m02;
  f32 m03;
  f32 m10;
  f32 m11;
  f32 m12;
  f32 m13;
  f32 m20;
  f32 m21;
  f32 m22;
  f32 m23;
  f32 m30;
  f32 m31;
  f32 m32;
  f32 m33;
} NUMTX;

extern NUMTX numtx_identity;

// 0x692900: forwards its three stack args to the D3DXMatrixMultiply import
// thunk (0x76a0a6) and returns its result: dst = a * b.
NUMTX *NuMtxMulH(NUMTX *dst, const NUMTX *a, const NUMTX *b);
