#pragma once
// The 16-byte vector and 4x4 matrix whose constructors are emitted by every
// file that has nuinline_unk.h; the exe keeps the ones of pcbatman.cpp, the
// first object. Names unknown.

#include "nuinline_fn_unk.h"

struct __declspec(align(16)) Unk00404420 {
  float f0;
  float f4;
  float f8;
  float fc;

  Unk00404420() {}
  Unk00404420(float a, float b, float c, float d) {
    NuVec4Set(&f0, a, b, c, d);
  }
};

struct __declspec(align(16)) Unk00404450 {
  float f0;
  float f4;
  float f8;
  float fc;
  float f10;
  float f14;
  float f18;
  float f1c;
  float f20;
  float f24;
  float f28;
  float f2c;
  float f30;
  float f34;
  float f38;
  float f3c;

  Unk00404450(float a, float b, float c, float d, float e, float f, float g,
              float h, float i, float j, float k, float l, float m, float n,
              float o, float p) {
    NuVec4Set(&f0, a, b, c, d);
    NuVec4Set(&f10, e, f, g, h);
    NuVec4Set(&f20, i, j, k, l);
    NuVec4Set(&f30, m, n, o, p);
  }
};
