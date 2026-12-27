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
extern u16 id_POLICEMAN1;
// GLOBAL: LEGOBATMAN 0x0093640c
extern i16 id_PENGUIN_GOON;
// GLOBAL: LEGOBATMAN 0x00936410
extern i16 id_PENGUIN_GOON_GUN;
// GLOBAL: LEGOBATMAN 0x00936414
extern i16 id_JOKER_GOON;
// GLOBAL: LEGOBATMAN 0x00936418
extern i16 id_JOKER_GOON_GUN;
// GLOBAL: LEGOBATMAN 0x0093641c
extern i16 id_RIDDLER_GOON;
// GLOBAL: LEGOBATMAN 0x00936420
extern i16 id_RIDDLER_GOON_GUN;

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
      id_POLICEMAN1 != 0xffff && APICharacterLoaded((i16)id_POLICEMAN1)) {
    return id_POLICEMAN1;
  }
  count = 0;
  if (second != 0) {
    if (id_PENGUIN_GOON_GUN != -1 && APICharacterLoaded(id_PENGUIN_GOON_GUN)) {
      ids[0] = id_PENGUIN_GOON_GUN;
      count = 1;
    }
    if (id_JOKER_GOON_GUN != -1 && APICharacterLoaded(id_JOKER_GOON_GUN)) {
      ids[count] = id_JOKER_GOON_GUN;
      count++;
    }
    if (id_RIDDLER_GOON_GUN != -1 && APICharacterLoaded(id_RIDDLER_GOON_GUN)) {
      ids[count] = id_RIDDLER_GOON_GUN;
      count++;
    }
  } else {
    if (id_PENGUIN_GOON != -1 && APICharacterLoaded(id_PENGUIN_GOON)) {
      ids[0] = id_PENGUIN_GOON;
      count = 1;
    }
    if (id_JOKER_GOON != -1 && APICharacterLoaded(id_JOKER_GOON)) {
      ids[count] = id_JOKER_GOON;
      count++;
    }
    if (id_RIDDLER_GOON != -1 && APICharacterLoaded(id_RIDDLER_GOON)) {
      ids[count] = id_RIDDLER_GOON;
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
