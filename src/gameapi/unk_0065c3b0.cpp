// gameapi/unk_0065c3b0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "emptystring_unk.h"

// GLOBAL: LEGOBATMAN 0x00967724
i32 g_unk00967724 = -1;
// GLOBAL: LEGOBATMAN 0x00967728
i32 g_unk00967728 = -1;
// GLOBAL: LEGOBATMAN 0x0096772c
i32 g_unk0096772c = -1;
// GLOBAL: LEGOBATMAN 0x00967730
i32 g_unk00967730 = -1;

// FUNCTION: LEGOBATMAN 0x0065c3b0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x0065c3d0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x0065c3f0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0065c490
static f32 NuCosApprox(i32 angle);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0065c3b0(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
}
