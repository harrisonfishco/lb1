#pragma once
#include "../../nu2api_types.h"

// d3dx9math.h's matrix
struct D3DXMATRIX {
  f32 m[16];
  D3DXMATRIX(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 h, f32 i,
             f32 j, f32 k, f32 l, f32 m2, f32 n, f32 o, f32 p) {
    m[0] = a;
    m[1] = b;
    m[2] = c;
    m[3] = d;
    m[4] = e;
    m[5] = f;
    m[6] = g;
    m[7] = h;
    m[8] = i;
    m[9] = j;
    m[10] = k;
    m[11] = l;
    m[12] = m2;
    m[13] = n;
    m[14] = o;
    m[15] = p;
  }
};
