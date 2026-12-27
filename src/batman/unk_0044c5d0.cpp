// batman/unk_0044c5d0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/emptystring_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x0044c5d0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0044c690
static f32 NuCosApprox(i32 angle);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0044c6b0
static void NuVecZeroInline(f32 *v);
// FUNCTION: LEGOBATMAN 0x0044c6c0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0044c5d0(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_0044c5d0(f32 *v, f32 a, i32 i) {
  NuVecZeroInline(v + 80);
}

#include "../nu2api/numath/nurand.h"

struct APICHARACTERMODEL *APICharacterLoaded(i32 character_id);
// GLOBAL: LEGOBATMAN 0x00960894
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
// GLOBAL: LEGOBATMAN 0x0093b104
extern i32 g_unk0093b104;
// GLOBAL: LEGOBATMAN 0x0093b108
extern i32 g_unk0093b108;
// GLOBAL: LEGOBATMAN 0x00936460
extern u16 g_unk00936460;
// GLOBAL: LEGOBATMAN 0x0093640c
extern i16 g_unk0093640c;
// GLOBAL: LEGOBATMAN 0x00936410
extern i16 g_unk00936410;
// GLOBAL: LEGOBATMAN 0x00936414
extern i16 g_unk00936414;
// GLOBAL: LEGOBATMAN 0x00936418
extern i16 g_unk00936418;
// GLOBAL: LEGOBATMAN 0x0093641c
extern i16 g_unk0093641c;
// GLOBAL: LEGOBATMAN 0x00936420
extern i16 g_unk00936420;

// FUNCTION: LEGOBATMAN 0x0044c6f0
u16 GetGenericGoon(i32 second, i32 random) {
  i32 ids[3];
  i32 count;

  if (second != 0) {
    if (g_unk0093b104 != -1) {
      return g_unk0093b104;
    }
  } else if (g_unk0093b108 != -1) {
    return g_unk0093b108;
  }
  if ((*(u32 *)(*(u8 **)(((u8 *)WORLD) + 0x130) + 0x7c) & 0x8000) &&
      g_unk00936460 != 0xffff && APICharacterLoaded((i16)g_unk00936460)) {
    return g_unk00936460;
  }
  count = 0;
  if (second != 0) {
    if (g_unk00936410 != -1 && APICharacterLoaded(g_unk00936410)) {
      ids[0] = g_unk00936410;
      count = 1;
    }
    if (g_unk00936418 != -1 && APICharacterLoaded(g_unk00936418)) {
      ids[count] = g_unk00936418;
      count++;
    }
    if (g_unk00936420 != -1 && APICharacterLoaded(g_unk00936420)) {
      ids[count] = g_unk00936420;
      count++;
    }
  } else {
    if (g_unk0093640c != -1 && APICharacterLoaded(g_unk0093640c)) {
      ids[0] = g_unk0093640c;
      count = 1;
    }
    if (g_unk00936414 != -1 && APICharacterLoaded(g_unk00936414)) {
      ids[count] = g_unk00936414;
      count++;
    }
    if (g_unk0093641c != -1 && APICharacterLoaded(g_unk0093641c)) {
      ids[count] = g_unk0093641c;
      count++;
    }
  }
  if (count == 0) {
    return 0xffff;
  }
  if (random != 0) {
    i32 pick = (i32)(NuRandFloat() * count);
    if (count < pick) {
      pick = count;
    }
    return ids[pick];
  }
  return ids[0];
}
