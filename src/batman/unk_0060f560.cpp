// batman/unk_0060f560.cpp: level name lookup and the level title. Probably one
// original file with unk_0060ce80.cpp: 0x0060f640 calls the NuSinApprox copy at
// 0x0060d030.

#include "../gameapi/unk_0060f560.h"
#include "../gameapi/fadesys_unk.h"
#include "../nu2api/numath/nuinline_fn_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

struct LEVELDATA_s;

// GLOBAL: LEGOBATMAN 0x00963450
f32 g_unk00963450 = -0.745f;
// GLOBAL: LEGOBATMAN 0x00963454
f32 g_unk00963454 = 0.5f;
// GLOBAL: LEGOBATMAN 0x00963458
f32 g_unk00963458 = 1.0f;
// GLOBAL: LEGOBATMAN 0x0096345c
f32 g_unk0096345c = 1.0f;
// GLOBAL: LEGOBATMAN 0x00aca90c
Unk60f560Entry *g_unk00aca90c = 0;
// GLOBAL: LEGOBATMAN 0x00aca910
char g_unk00aca910[64] = {0};
// GLOBAL: LEGOBATMAN 0x00aca950
LEVELDATA_s *Chapter1IntroALevel = 0;
// GLOBAL: LEGOBATMAN 0x00aca954
LEVELDATA_s *GothamStreetsIntroLevel = 0;

static f32 NuSinApprox(i32 angle);

struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
i32 GetMenuID();
struct Unk60f560Obj {
  char pad0[0x12c];
  char *f12c;
  char *f130;
};
struct GAMECAMERA_s;
// GLOBAL: LEGOBATMAN 0x0095f624
extern GAMECAMERA_s *GameCam;
extern char **TTab;
extern i16 *g_unk00a9581c;

static __forceinline char *Unk60f560Find(Unk60f560Obj *obj) {
  Unk60f560Entry *e = g_unk00aca90c;
  if (e) {
    if (((i8 *)GameCam)[1] >= 0 && ((i8 *)GameCam)[1] < 32) {
      u32 bit = 1 << ((i8 *)GameCam)[1];
      for (; e->key; e++) {
        if (*(i32 *)&obj->f12c == *e->key && (e->mask & bit) &&
            (i16)e->idx != -1 &&
            (!(u16 *)g_unk00a9581c || e->idx != *(u16 *)g_unk00a9581c) &&
            TTab[(i16)e->idx] != 0)
          return TTab[(i16)e->idx];
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0060f560
char *FUN_0060f560(Unk60f560Obj *obj) {
  char *r = Unk60f560Find(obj);
  if (r)
    return r;
  char *o = obj->f12c;
  u16 i = *(u16 *)(o + 0x60);
  if (i == 0xffff || ((u16 *)g_unk00a9581c && i == *(u16 *)g_unk00a9581c) ||
      TTab[(i16)i] == 0) {
    if (obj->f130) {
      u16 j = *(u16 *)(obj->f130 + 0x78);
      if (j != 0xffff &&
          (!(u16 *)g_unk00a9581c || j != *(u16 *)g_unk00a9581c) &&
          TTab[(i16)j] != 0)
        return TTab[(i16)j];
    }
    return o + 0x40;
  }
  return TTab[(i16)i];
}

extern f32 g_unk00aca890;
extern LEVELDATA_s *TITLES_LDATA;
extern LEVELDATA_s *CREDITS_LDATA;
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                            f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                            u8 green, u8 blue, f32 max_width, i32 max_lines,
                            void *message_box, i32 suppress_draw, i32 alpha);

// FUNCTION: LEGOBATMAN 0x0060f640
void FUN_0060f640(void) {
  GetMenuID();
  if (g_unk00aca890 > 0.0f) {
    if ((*(u8 *)(((Unk60f560Obj *)WORLD)->f12c + 0x64) & 0xe0) == 0 &&
        ((Unk60f560Obj *)WORLD)->f12c != ((char *)TITLES_LDATA) &&
        ((Unk60f560Obj *)WORLD)->f12c != (char *)CREDITS_LDATA) {
      char *text = FUN_0060f560((Unk60f560Obj *)WORLD);
      if (text != 0) {
        f32 s = NuSinApprox((i32)(g_unk00aca890 * 16384.0));
        if (FadeSys.fade > 0.0f) {
          s = (f32)((1.0 - (FadeSys.fade - 0.0)) * s);
        }
        u8 alpha = (u8)(s * 64.0);
        SmartTextEx(text, 0.0f, g_unk00963450, 1.0f,
                    g_unk00963454 * g_unk00963458, g_unk00963454, g_unk00963454,
                    0, 0xff, 0xff, 0xff, g_unk0096345c, 1, 0, 0, alpha);
      }
    }
  }
}
