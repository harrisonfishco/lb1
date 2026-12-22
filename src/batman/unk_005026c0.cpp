// batman/unk_005026c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nutrig_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00502680
static void NuVecZeroInline(f32 *v);

void FUN_006921e0(NUMTX *m, i32 *a);

// FUNCTION: LEGOBATMAN 0x00502690
static __declspec(noinline) void FUN_00502690(NUMTX *m, i32 x, i32 y) {
  i32 a[3];
  a[0] = x;
  a[1] = y;
  FUN_006921e0(m, a);
}

// FUNCTION: LEGOBATMAN 0x005026c0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps FUN_00502690 alive and static until its caller (0x502e80) is in this
// file.
void Unk_InlineUser_00502690(NUMTX *m, const u16 *x, const u16 *y) {
  FUN_00502690(m, *x, *y);
  FUN_00502690(m + 1, *x, *y);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005026c0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_005026c0(f32 *v, f32 a, i32 i) {
  NuVecZeroInline(v + 80);
}
