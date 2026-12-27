// gameapi/unk_00674840.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gameapi_types.h"
#include "gamepads_unk.h"

class SfxThingManager;

// The movie player's state (set here, read by the per-frame callback).
// GLOBAL: LEGOBATMAN 0x00ad2a40
f32 g_unk00ad2a40 = 0.0f;
// GLOBAL: LEGOBATMAN 0x00ad2a44
i32 g_unk00ad2a44 = 0;
// GLOBAL: LEGOBATMAN 0x00ad2a48
i32 (*g_unk00ad2a48)(void) = 0;
// GLOBAL: LEGOBATMAN 0x00ad2a4c
f32 g_unk00ad2a4c = 0.0f;
// GLOBAL: LEGOBATMAN 0x00ad2a50
SfxThingManager *g_sfxThingManager = 0;

// FUNCTION: LEGOBATMAN 0x00674840
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00674840(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct Trailer004b01d0;
extern Trailer004b01d0 g_unk00936e80[];

// FUNCTION: LEGOBATMAN 0x00674860
i32 FUN_00674860(const char *name) {
  if (name == 0)
    return -1;
  for (i32 i = 0; i < 6; i++) {
    if (((char *(*)[2])g_unk00936e80)[i][0] != 0 &&
        NuStrICmp(((char *(*)[2])g_unk00936e80)[i][0], name) == 0)
      return i;
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x006748a0
void FUN_006748a0(const char *name, char *bik, char *sub) {
  char buf[0x40];
  NuStrCpy(buf, name);
  if (NuStrICmp(name, "demointro") == 0 && g_unk00a96070 != 0) {
    NuStrCat(buf, "_pal");
  }
  NuStrCpy(bik, "movies\\");
  NuStrCat(bik, buf);
  NuStrCat(bik, ".bik");
  if (sub != 0) {
    NuStrCpy(sub, "movies\\");
    NuStrCat(sub, buf);
    NuStrCat(sub, ".sub");
  }
}
extern i32 g_unk00a28b4c;

extern i32 Paused;

struct MovieFrameData {
  f32 frame_time;
  i32 paused;
  char **pads;
  i32 controller_count;
};
struct GameThings004afd60 {
  virtual void f0();
  virtual void f1();
  virtual void f2();
  virtual void f3();
  virtual void f4();
  virtual void f5();
  virtual void f6();
  virtual void f7();
  virtual void ProcessThings(void *p);
};

// FUNCTION: LEGOBATMAN 0x00674960
i32 FUN_00674960(void) {
  char *pads[2];
  i32 skipped = 0;
  MovieFrameData frame;

  if (g_unk00ad2a48 != 0 && g_unk00ad2a48() != 0 &&
      g_unk00ad2a40 >= (f64)0.2f) {
    skipped = 1;
    g_unk00ad2a44 = 1;
  }
  pads[0] = (char *)GamePad[0].bound_pad;
  pads[1] = (char *)GamePad[1].bound_pad;
  frame.frame_time = g_unk00ad2a4c;
  frame.paused = Paused;
  frame.pads = pads;
  frame.controller_count = 2;
  ((GameThings004afd60 *)g_sfxThingManager)->ProcessThings(&frame);
  g_unk00ad2a40 = g_unk00ad2a4c + g_unk00ad2a40;
  return skipped;
}

i32 FUN_005a39b0(void);
void NuSoundMgrUnk00536140();
void NuSound3Update();
i32 NuFmvPlayV(i32 option, ...);

// FUNCTION: LEGOBATMAN 0x00674a00
i32 FUN_00674a00(const char *name, void *buffer, void **end, f32 frameTime,
                 i32 (*callback)(void), f32 volume, i32 flag) {
  char bik[0x80];
  char sub[0x80];

  g_unk00ad2a44 = 0;
  if (name == 0)
    return 0;
  FUN_006748a0(name, bik, sub);

  char buf[0x40];
  NuStrCpy(buf, name);
  if (NuStrICmp(buf, "demointro") == 0 && g_unk00a96070 != 0) {
    NuStrCat(buf, "_pal");
  }
  NuStrCpy(bik, "movies\\");
  NuStrCat(bik, buf);
  NuStrCat(bik, ".bik");
  NuStrCpy(sub, "movies\\");
  NuStrCat(sub, buf);
  NuStrCat(sub, ".sub");

  if (g_unk00a28b4c == 0) {
    NuSoundMgrUnk00536140();
    NuSound3Update();
  }
  g_unk00ad2a40 = 0.0f;
  g_unk00ad2a48 = callback;
  f32 vol = volume;
  g_unk00ad2a4c = frameTime;
  if (callback == 0)
    g_unk00ad2a48 = FUN_005a39b0;

  if (buffer != 0 && end != 0 &&
      NuFmvPlayV(2, bik, 3, 4, 2, 7, FUN_00674960, 10, 0, 14, &vol, 8, buffer,
                 *end, 5, sub, 1) != 0) {
    return g_unk00ad2a44 != 0 ? 1 : 2;
  }
  return 0;
}
