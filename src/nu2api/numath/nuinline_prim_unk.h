#pragma once
// The 2D prim inlines, the last ones of nuinline_fn_unk.h.

#include "../nucore/common.h"

// 105 bytes, colour in eax: store an ABGR colour into the current 2D prim
// vertex (*g_unk029dbd34)->colour, as ARGB when g_unk029dbc13 is set, else
// with each channel halved (0x80 = full). Mac: local `_NuPrim2DAddCLR` in 9
// TUs, same body; 9 copies here too.
struct Unk029dbd34 {
  f32 x, y, z; // 0x00
  u32 colour;  // 0x0c
  f32 u, v;    // 0x10
};

extern u8 g_unk029dbc13;
extern struct Unk029dbd34 **g_unk029dbd34;
extern i32 g_unk029dbd38; // 2D prim vertex count
extern i32 g_unk029dbd40; // coordinate-system stack depth
extern i32 g_unk00b0aab8[];

void FUN_006ef3a0(i32 cs); // Mac: NuPrimSetCoordinateSystem at this spot

static void NuPrim2DAddCLR(u32 c) {
  if (g_unk029dbc13)
    (*g_unk029dbd34)->colour = ((c >> 16) & 0xff) + ((c & 0xff) << 16) +
                               (c & 0xff000000) + (c & 0xff00);
  else
    (*g_unk029dbd34)->colour = ((c >> 1) & 0x7f00) + ((c & 0xfe) << 15) +
                               ((c >> 17) & 0x7f) + (c & 0xff000000);
}

// 22 bytes: the current 2D prim vertex's uv. Name unproven.
static void NuPrim2DAddUVInline(f32 u, f32 v) {
  struct Unk029dbd34 *vtx = *g_unk029dbd34;
  vtx->u = u;
  vtx->v = v;
}

// 51 bytes: the current 2D prim vertex's position, then the next vertex
// (Mac NuPrim2DAddXYZ is global; these are per-TU copies). Name unproven.
static void NuPrim2DAddXYZInline(f32 x, f32 y, f32 z) {
  (*g_unk029dbd34)->x = x;
  (*g_unk029dbd34)->y = y;
  (*g_unk029dbd34)->z = z;
  (*g_unk029dbd34)++;
  g_unk029dbd38++;
}

// 15 bytes, cs in eax: push a coordinate system. Name unproven.
static void NuPrimPushCoordSystemInline(i32 cs) {
  g_unk029dbd40++;
  FUN_006ef3a0(cs);
}

// 28 bytes: pop back to the previous coordinate system. Name unproven.
static void NuPrimPopCoordSystemInline(void) {
  g_unk029dbd40--;
  FUN_006ef3a0(g_unk00b0aab8[g_unk029dbd40]);
}
