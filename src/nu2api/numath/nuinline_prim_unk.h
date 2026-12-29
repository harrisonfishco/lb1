#pragma once
// The 2D prim inlines, the last ones of nuinline_fn_unk.h.

#include "../nucore/common.h"

// 105 bytes, colour in eax: store an ABGR colour into the current 2D prim
// vertex (*g_unk029dcd34)->colour, as ARGB when g_unk029dcc13 is set, else
// with each channel halved (0x80 = full). Mac: local `_NuPrim2DAddCLR` in 9
// TUs, same body; 9 copies here too.
struct Unk029dcd34 {
  f32 x, y, z; // 0x00
  u32 colour;  // 0x0c
  f32 u, v;    // 0x10
};

// GLOBAL: LEGOBATMAN 0x029dcc13
extern u8 g_unk029dcc13;
// GLOBAL: LEGOBATMAN 0x029dcd34
extern struct Unk029dcd34 **g_unk029dcd34;
// GLOBAL: LEGOBATMAN 0x029dcd38
extern i32 g_unk029dcd38; // 2D prim vertex count
// GLOBAL: LEGOBATMAN 0x029dcd40
extern i32 g_unk029dcd40; // coordinate-system stack depth
// GLOBAL: LEGOBATMAN 0x00b0bab8
extern i32 g_unk00b0bab8[];

void FUN_006ef3d0(i32 cs); // Mac: NuPrimSetCoordinateSystem at this spot

static void NuPrim2DAddCLR(u32 c) {
  if (g_unk029dcc13)
    (*g_unk029dcd34)->colour = ((c >> 16) & 0xff) + ((c & 0xff) << 16) +
                               (c & 0xff000000) + (c & 0xff00);
  else
    (*g_unk029dcd34)->colour = ((c >> 1) & 0x7f00) + ((c & 0xfe) << 15) +
                               ((c >> 17) & 0x7f) + (c & 0xff000000);
}

// 22 bytes: the current 2D prim vertex's uv. Name unproven.
static void NuPrim2DAddUVInline(f32 u, f32 v) {
  struct Unk029dcd34 *vtx = *g_unk029dcd34;
  vtx->u = u;
  vtx->v = v;
}

// 51 bytes: the current 2D prim vertex's position, then the next vertex
// (Mac NuPrim2DAddXYZ is global; these are per-TU copies). Name unproven.
static void NuPrim2DAddXYZInline(f32 x, f32 y, f32 z) {
  (*g_unk029dcd34)->x = x;
  (*g_unk029dcd34)->y = y;
  (*g_unk029dcd34)->z = z;
  (*g_unk029dcd34)++;
  g_unk029dcd38++;
}

// 15 bytes, cs in eax: push a coordinate system. Name unproven.
static void NuPrimPushCoordSystemInline(i32 cs) {
  g_unk029dcd40++;
  FUN_006ef3d0(cs);
}

// 28 bytes: pop back to the previous coordinate system. Name unproven.
static void NuPrimPopCoordSystemInline(void) {
  g_unk029dcd40--;
  FUN_006ef3d0(g_unk00b0bab8[g_unk029dcd40]);
}
