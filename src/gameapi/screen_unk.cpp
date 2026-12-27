// gameapi/, file unknown: saga legoapi/render/core/screen.cpp
// (NeedScreenGrab, DrawStillScreen), 0x5a5990..

#include "../batman/leveldata_unk.h"
#include "../batman/pcsettings_unk.h"
#include "../nu2api/nu2api_types.h"
#include "../nu2api/nu3d/pc/pc_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "gameapi_types.h"
#include "gamefog_unk.h"
#include "streamstate_unk.h"

struct nuhspecial_s;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005a3aa0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005a3b40
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005a3b50
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x005a3b70
static void NuPrim2DAddCLR(u32 c);
// FUNCTION: LEGOBATMAN 0x005a3be0
static void NuPrimPushCoordSystemInline(i32 cs);
// FUNCTION: LEGOBATMAN 0x005a3bf0
static void NuPrimPopCoordSystemInline(void);

#include "../nu2api/nu3d/nucamera.h"
#include "../nu2api/nu3d/nugscn_unk.h"
#include "../nu2api/nu3d/numtl.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec4.h"
#include "fade_unk.h"
#include "gamecamera_unk.h"

struct FADEMTL_s {
  u8 pad0[0x40];
  u32 b0 : 4;
  u32 b4 : 2;
  u32 b6 : 2;
  u32 b8 : 2;
  u32 b10 : 2;
  u32 b12 : 2;
  u32 b14 : 2;
  u32 b16 : 2;
  u32 b18 : 1;
  u8 pad1[0x70 - 0x44];
  f32 opacity;
  u16 texture_id;
  u16 sort_priority;
};

// GLOBAL: LEGOBATMAN 0x0095f628
i32 g_unk0095f628 = -1;
// GLOBAL: LEGOBATMAN 0x0095f62c
i32 g_unk0095f62c = -1;
// GLOBAL: LEGOBATMAN 0x0095f638
NUVEC PlayPlaneCorners[4] = {{-0.85f, 0.85f, 1.0f},
                             {0.85f, 0.85f, 1.0f},
                             {-0.85f, -0.85f, 1.0f},
                             {0.85f, -0.85f, 1.0f}};
// GLOBAL: LEGOBATMAN 0x0095f668
f32 PP_dist = 5.0f;
// GLOBAL: LEGOBATMAN 0x0095f66c
f32 GameCamShakeRadius = 0.1f;
// GLOBAL: LEGOBATMAN 0x0095f670
f32 GameCamShakeRetarget = 0.025f;
// GLOBAL: LEGOBATMAN 0x0095f674
f32 GameCamShakeDirSeek = 10.0f;
// GLOBAL: LEGOBATMAN 0x0095f678
f32 GameCamShakeOffsetSeek = 2.0f;
// GLOBAL: LEGOBATMAN 0x0095f724
u32 g_unk0095f724 = 2048;
// GLOBAL: LEGOBATMAN 0x0095f728
u32 g_unk0095f728 = 64;
// GLOBAL: LEGOBATMAN 0x0095f72c
u32 g_unk0095f72c = 128;
// GLOBAL: LEGOBATMAN 0x0095f730
u32 g_unk0095f730 = 32;
// GLOBAL: LEGOBATMAN 0x0095f734
u32 g_unk0095f734 = 16;
// GLOBAL: LEGOBATMAN 0x0095f738
u32 GAMEPAD_TOGGLELEFT = 5;
// GLOBAL: LEGOBATMAN 0x0095f73c
u32 g_unk0095f73c = 10;
// GLOBAL: LEGOBATMAN 0x0095f740
u32 g_unk0095f740 = 4096;
// GLOBAL: LEGOBATMAN 0x0095f744
u32 g_unk0095f744 = 16384;
// GLOBAL: LEGOBATMAN 0x0095f748
u32 g_unk0095f748 = 32768;
// GLOBAL: LEGOBATMAN 0x0095f74c
u32 g_unk0095f74c = 8192;
// GLOBAL: LEGOBATMAN 0x0095f750
i32 g_unk0095f750 = 2128;
// GLOBAL: LEGOBATMAN 0x0095f754
u32 g_unk0095f754 = 256;
// GLOBAL: LEGOBATMAN 0x0095f770
u32 GAMEPAD_LIFT = 8;
// GLOBAL: LEGOBATMAN 0x0095f778
u32 g_unk0095f778 = 64;
// GLOBAL: LEGOBATMAN 0x0095f77c
u32 g_unk0095f77c = 16;
// GLOBAL: LEGOBATMAN 0x0095f780
f32 g_unk0095f780 = 0.4f;
// GLOBAL: LEGOBATMAN 0x0095f834
i32 g_unk0095f834 = 1;
// GLOBAL: LEGOBATMAN 0x0095f838
f32 g_backdropColourBlend = 24.0f;
// GLOBAL: LEGOBATMAN 0x0095f83c
f32 g_unk0095f83c = 24.0f;
// GLOBAL: LEGOBATMAN 0x0095f840
static f32 GameFogDefaultFStop = 22.0f;
// GLOBAL: LEGOBATMAN 0x0095f844
extern "C" extern "C" f32 ScreenPauseFadeSpeed = 2.0f;
// GLOBAL: LEGOBATMAN 0x0095f84c
i32 g_unk0095f84c = 1; // clear_screen_onstill
// GLOBAL: LEGOBATMAN 0x0095f8f0
Fade g_unk0095f8f0;
// GLOBAL: LEGOBATMAN 0x0095f8f8
BlackWipe g_unk0095f8f8;
// GLOBAL: LEGOBATMAN 0x0095f900
StillScreenWipe g_unk0095f900;
// GLOBAL: LEGOBATMAN 0x0095f908
StillScreen g_unk0095f908;
// GLOBAL: LEGOBATMAN 0x0095f910
SpinWipe g_unk0095f910;
// GLOBAL: LEGOBATMAN 0x0095f918
CrossFade g_unk0095f918;
// GLOBAL: LEGOBATMAN 0x0095f920
BlackCrossFade g_unk0095f920;
// GLOBAL: LEGOBATMAN 0x0095f9f8
i32 g_unk0095f9f8 = 10240; // screen rect width
// GLOBAL: LEGOBATMAN 0x0095f9fc
i32 g_unk0095f9fc = 3584; // screen rect height
// GLOBAL: LEGOBATMAN 0x00a97bc0
nuhspecial_s RenderBackdropSpecials[4] = {0};
// GLOBAL: LEGOBATMAN 0x00a97bf0
f32 GameFogTime = 0.0f;
// GLOBAL: LEGOBATMAN 0x00a97bf4
void *GameFogSet = 0;
// GLOBAL: LEGOBATMAN 0x00a97bf8
f32 GameFogDuration = 0.0f;
// GLOBAL: LEGOBATMAN 0x00a97bfc
static numtl_s *pause_rndr_mtl = 0;
// GLOBAL: LEGOBATMAN 0x00a97c00
GameFog_unk GameFogOld = {0};
// GLOBAL: LEGOBATMAN 0x00a97c40
f32 dof_fstop = 0.0f;
// GLOBAL: LEGOBATMAN 0x00a97c44
i32 GameFogSnap = 0;
// GLOBAL: LEGOBATMAN 0x00a97c48
nuhspecial_s FadeLoop_ObjHSpecial = {0};
// GLOBAL: LEGOBATMAN 0x00a97c54
f32 MainRenderTime = 0.0f;
// GLOBAL: LEGOBATMAN 0x00a97c58
f32 MainRenderTargetTime = 0.0f;
// GLOBAL: LEGOBATMAN 0x00a97c60
static GameFog_unk GameFogNew = {0};
// GLOBAL: LEGOBATMAN 0x00a97ca0
GameFog_unk GameFog = {0};
// GLOBAL: LEGOBATMAN 0x00a97ce0
i32 back_rgba[2] = {0};
// GLOBAL: LEGOBATMAN 0x00a97ce8
FADEMTL_s *g_unk00a97ce8 = 0;
// GLOBAL: LEGOBATMAN 0x00a97cec
FADEMTL_s *g_unk00a97cec = 0;
// GLOBAL: LEGOBATMAN 0x00a97cf0
numtl_s *g_unk00a97cf0 = 0;
// GLOBAL: LEGOBATMAN 0x00a97cf4
struct NUGSCN_s *FadeLoop_ObjScene = 0;
// GLOBAL: LEGOBATMAN 0x00a97cf8
NUGSCN_s *backdrop_scene = 0;
// GLOBAL: LEGOBATMAN 0x00a97cfc
f32 g_backdropColourTarget0 = 0.0f;
// GLOBAL: LEGOBATMAN 0x00a97d00
f32 g_backdropColourTarget1 = 0.0f;
// GLOBAL: LEGOBATMAN 0x00a97d04
f32 g_backdropColourTarget2 = 0.0f;
// GLOBAL: LEGOBATMAN 0x00a97d08
f32 g_backdropColourTarget3 = 0.0f;
// GLOBAL: LEGOBATMAN 0x00a97d0c
f32 g_backdropColourTarget4 = 0.0f;
// GLOBAL: LEGOBATMAN 0x00a97d10
f32 g_unk00a97d10 = 0.0f;
// GLOBAL: LEGOBATMAN 0x00a97d14
f32 g_unk00a97d14 = 0.0f;
// GLOBAL: LEGOBATMAN 0x00a97d18
f32 g_unk00a97d18 = 0.0f;
// GLOBAL: LEGOBATMAN 0x00a97d1c
f32 g_unk00a97d1c = 0.0f;
// GLOBAL: LEGOBATMAN 0x00a97d20
f32 g_unk00a97d20 = 0.0f;
// GLOBAL: LEGOBATMAN 0x00a97d24
f32 g_unk00a97d24 = 0.0f;
// GLOBAL: LEGOBATMAN 0x00a97d28
i32 g_unk00a97d28 = 0;
// GLOBAL: LEGOBATMAN 0x00a97d2c
u8 ScreenGrabNeeded = 0;
// GLOBAL: LEGOBATMAN 0x00a97d30
i32 screendump = 0;
// GLOBAL: LEGOBATMAN 0x00a97d34
i32 g_unk00a97d34 = 0;
// GLOBAL: LEGOBATMAN 0x00a97d3c
i32 g_unk00a97d3c = 0;
// GLOBAL: LEGOBATMAN 0x00a97d48
void *g_unk00a97d48 = 0;
// GLOBAL: LEGOBATMAN 0x00a97d4c
f32 g_unk00a97d4c = 0.0f;
// GLOBAL: LEGOBATMAN 0x00a97d54
i32 g_unk00a97d54 = 0; // old_pause_state
// GLOBAL: LEGOBATMAN 0x00a97d58
i32 g_unk00a97d58 = 0;
// GLOBAL: LEGOBATMAN 0x00a97d5c
i32 g_unk00a97d5c = 0; // LevelCompletionFallbackFlagPC
// GLOBAL: LEGOBATMAN 0x00a97d60
f32 pause_fade = 0.0f;
// GLOBAL: LEGOBATMAN 0x00a97d64
i32 g_unk00a97d64 = 0;
// screendump
// GLOBAL: LEGOBATMAN 0x00a97d68
i32 (*g_unk00a97d68)(void) = 0; // PauseRenderOffFn
// GLOBAL: LEGOBATMAN 0x00a97d6c
FadeSystem FadeSys;
// GLOBAL: LEGOBATMAN 0x00a97da4
static i32 g_unk00a97da4 = 0;
// GLOBAL: LEGOBATMAN 0x00a97da8
static i32 g_unk00a97da8 = 0;
// GLOBAL: LEGOBATMAN 0x00a97dac
i32 g_unk00a97dac = 0;
// GLOBAL: LEGOBATMAN 0x00a97db0
i32 g_unk00a97db0 = 0; // screen rect x
// GLOBAL: LEGOBATMAN 0x00a97db4
i32 g_unk00a97db4 = 0; // screen rect y

struct numtl_s;

// Fade class inline members (fade_unk.h), emitted here in class order: ctor,
// dtor, GetFadeType, scalar deleting dtor.

// FUNCTION: LEGOBATMAN 0x005a3c10
FadeBase::FadeBase() : info(NULL) {}

// FUNCTION: LEGOBATMAN 0x005a3c20
FadeBase::~FadeBase() {}

// SYNTHETIC: LEGOBATMAN 0x005a3c30 FadeBase::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x005a3c50
Fade::Fade() {}

// FUNCTION: LEGOBATMAN 0x005a3c60
Fade::~Fade() {}

// FUNCTION: LEGOBATMAN 0x005a3c70
i32 Fade::GetFadeType() const { return 0; }

// SYNTHETIC: LEGOBATMAN 0x005a3c80 Fade::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x005a3ca0
BlackWipe::BlackWipe() {}

// FUNCTION: LEGOBATMAN 0x005a3cb0
BlackWipe::~BlackWipe() {}

// FUNCTION: LEGOBATMAN 0x005a3cc0
i32 BlackWipe::GetFadeType() const { return 1; }

// SYNTHETIC: LEGOBATMAN 0x005a3cd0 BlackWipe::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x005a3cf0
StillScreenWipe::StillScreenWipe() {}

// FUNCTION: LEGOBATMAN 0x005a3d00
StillScreenWipe::~StillScreenWipe() {}

// FUNCTION: LEGOBATMAN 0x005a3d10
i32 StillScreenWipe::GetFadeType() const { return 2; }

// SYNTHETIC: LEGOBATMAN 0x005a3d20 StillScreenWipe::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x005a3d40
CrossFade::CrossFade() {}

// FUNCTION: LEGOBATMAN 0x005a3d50
CrossFade::~CrossFade() {}

// FUNCTION: LEGOBATMAN 0x005a3d60
i32 CrossFade::GetFadeType() const { return 5; }

// SYNTHETIC: LEGOBATMAN 0x005a3d70 CrossFade::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x005a3d90
BlackCrossFade::BlackCrossFade() {}

// FUNCTION: LEGOBATMAN 0x005a3da0
BlackCrossFade::~BlackCrossFade() {}

// FUNCTION: LEGOBATMAN 0x005a3db0
i32 BlackCrossFade::GetFadeType() const { return 6; }

// SYNTHETIC: LEGOBATMAN 0x005a3dc0 BlackCrossFade::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x005a3de0
SpinWipe::SpinWipe() {}

// FUNCTION: LEGOBATMAN 0x005a3df0
SpinWipe::~SpinWipe() {}

// FUNCTION: LEGOBATMAN 0x005a3e00
i32 SpinWipe::GetFadeType() const { return 4; }

// SYNTHETIC: LEGOBATMAN 0x005a3e10 SpinWipe::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x005a3e30
StillScreen::StillScreen() {}

// FUNCTION: LEGOBATMAN 0x005a3e40
StillScreen::~StillScreen() {}

// FUNCTION: LEGOBATMAN 0x005a3e50
i32 StillScreen::GetFadeType() const { return 3; }

// SYNTHETIC: LEGOBATMAN 0x005a3e60 StillScreen::`scalar deleting destructor'

// GLOBAL: LEGOBATMAN 0x00a95dc0
NuMusic music_man;

i32 NuRndrBeginScene(i32 flags);
char *NuVpGetCurrentViewport(void);
void NuRndrClear(i32 clear_flags, i32 background_colour, f32 alpha);
void NuRndrRectUV2di(i32 x, i32 y, i32 width, i32 height, f32 u0, f32 v0,
                     f32 u1, f32 v1, u32 colour, void *material);
void NuRndrGradRectUV2di(i32 x, i32 y, i32 w, i32 h, f32 u0, f32 v0, f32 u1,
                         f32 v1, u32 *colours, numtl_s *material);
void NuRndrEndScene();

i32 NuSpecialDrawAtAlpha(nuhspecial_s *, NUMTX *, f32);

int NuSpecialExistsFn(nuhspecial_s *sp);

struct Unk_005a3e80_s {
  Unk_005a3e80_s *Get();
};

// FUNCTION: LEGOBATMAN 0x005a3e80
Unk_005a3e80_s *Unk_005a3e80_s::Get() { return this; }

// FUNCTION: LEGOBATMAN 0x005a3e90
void Unk_005a3e90(void) {}

// FUNCTION: LEGOBATMAN 0x005a3ea0
void Unk_005a3ea0(void) {}

int NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 unused);

// from saga-pc legoapi/screen.cpp
// FUNCTION: LEGOBATMAN 0x005a3eb0
void FadeLoop_SetObj(struct NUGSCN_s *scene, char *name) {
  FadeLoop_ObjScene = scene;
  if (scene != NULL &&
      NuSpecialFind((nugscn_s *)scene, &FadeLoop_ObjHSpecial, name, 1) == 0) {
    FadeLoop_ObjScene = NULL;
  }
}

// FUNCTION: LEGOBATMAN 0x005a3ee0
i32 Unk_005a3ee0(void) { return FadeLoop_ObjScene != 0; }

// from saga-pc legoapi/screen.cpp
// FUNCTION: LEGOBATMAN 0x005a3ef0
void FadeLoop_DrawObj(float alpha) {
  if (FadeLoop_ObjScene != NULL && NuSpecialExistsFn(&FadeLoop_ObjHSpecial)) {
    NUVEC scale = {0.125f, 0.125f, 0.125f};
    NUMTX matrix;
    NuMtxSetScale(&matrix, &scale);
    matrix.m32 = 1.0f;
    NuSpecialDrawAtAlpha(&FadeLoop_ObjHSpecial, &matrix, alpha);
  }
}

void NuGScnUpdate(void *scene, f32 delta);
numtl_s *NuMtlCreate(i32 count);
void NuMtlUpdate(numtl_s *);

// FUNCTION: LEGOBATMAN 0x005a3f60
extern "C" void CreateFadeMaterials(void) {
  g_unk00a97ce8 = (FADEMTL_s *)NuMtlCreate(1);
  g_unk00a97ce8->b14 = 3;
  g_unk00a97ce8->b4 = 1;
  g_unk00a97ce8->b16 = 2;
  g_unk00a97ce8->b8 = 1;
  g_unk00a97ce8->b10 = 1;
  g_unk00a97ce8->b18 = 1;
  g_unk00a97ce8->b0 = 3;
  NuMtlUpdate((numtl_s *)g_unk00a97ce8);

  g_unk00a97cec = (FADEMTL_s *)NuMtlCreate(1);
  g_unk00a97cec->b14 = 3;
  g_unk00a97cec->b4 = 1;
  g_unk00a97cec->b16 = 2;
  g_unk00a97cec->b8 = 1;
  g_unk00a97cec->b10 = 1;
  g_unk00a97cec->b18 = 1;
  g_unk00a97cec->b0 = 1;
  NuMtlUpdate((numtl_s *)g_unk00a97cec);

  g_unk00a97cf0 = (numtl_s *)((FADEMTL_s *)NuMtlCreate(1));
  ((FADEMTL_s *)g_unk00a97cf0)->b14 = 3;
  ((FADEMTL_s *)g_unk00a97cf0)->b8 = 1;
  ((FADEMTL_s *)g_unk00a97cf0)->b10 = 1;
  ((FADEMTL_s *)g_unk00a97cf0)->b4 = 1;
  ((FADEMTL_s *)g_unk00a97cf0)->b16 = 2;
  ((FADEMTL_s *)g_unk00a97cf0)->b18 = 1;
  ((FADEMTL_s *)g_unk00a97cf0)->opacity = 1.0f;
  ((FADEMTL_s *)g_unk00a97cf0)->b0 = 1;
  ((FADEMTL_s *)g_unk00a97cf0)->texture_id = 0;
  ((FADEMTL_s *)g_unk00a97cf0)->sort_priority = 0x7ffe;
  NuMtlUpdate((numtl_s *)g_unk00a97cf0);
}

// FUNCTION: LEGOBATMAN 0x005a4140
void BackDrop_ClearColourTargets(void) {
  g_backdropColourTarget0 = 0.0f;
  g_backdropColourTarget1 = 0.0f;
  g_backdropColourTarget2 = 0.0f;
  g_backdropColourTarget3 = 0.0f;
  g_backdropColourTarget4 = 0.0f;
  g_backdropColourBlend = 0.0f;
}

// FUNCTION: LEGOBATMAN 0x005a4170
void BackDrop_ResetColours(void) {
  g_unk00a97d10 = 0.0f;
  g_unk00a97d14 = 0.0f;
  g_unk00a97d18 = 0.0f;
  g_unk00a97d1c = 0.0f;
  g_unk00a97d20 = 0.0f;
  g_unk0095f83c = 0.0f;
  g_unk00a97d24 = 0.0001f;
  g_backdropColourTarget0 = 0.0f;
  g_backdropColourTarget1 = 0.0f;
  g_backdropColourTarget2 = 0.0f;
  g_backdropColourTarget3 = 0.0f;
  g_backdropColourTarget4 = 0.0f;
  g_backdropColourBlend = 0.0f;
}
extern f32 FRAMETIME;
f32 SeekLinearF(f32 current, f32 target, f32 step);
#define RenderBackdropBlack g_unk00a97d28
#define RenderBackdropTopR g_unk00a97d10
#define RenderBackdropTopG g_unk00a97d14
#define RenderBackdropTopB g_unk00a97d18
#define RenderBackdropBottomR g_unk00a97d1c
#define RenderBackdropBottomG g_unk00a97d20
#define RenderBackdropBottomB g_unk0095f83c
#define RenderBackdropWait g_unk00a97d24
#define RenderBackdropTargetTopR g_backdropColourTarget0
#define RenderBackdropTargetTopG g_backdropColourTarget1
#define RenderBackdropTargetTopB g_backdropColourTarget2
#define RenderBackdropTargetBottomR g_backdropColourTarget3
#define RenderBackdropTargetBottomG g_backdropColourTarget4
#define RenderBackdropTargetBottomB g_backdropColourBlend
// FUNCTION: LEGOBATMAN 0x005a41d0
// from saga-pc legoapi/screen.cpp
void BackDrop_UpdateColours(i32 instant) {
  if (RenderBackdropBlack) {
    RenderBackdropTopR = 0.0f;
    RenderBackdropTopG = 0.0f;
    RenderBackdropTopB = 0.0f;
    RenderBackdropBottomR = 0.0f;
    RenderBackdropBottomG = 0.0f;
    RenderBackdropBottomB = 0.0f;
    return;
  }
  if (RenderBackdropWait > 0.0f) {
    RenderBackdropWait -= FRAMETIME;
    if (!(RenderBackdropWait <= 0.0f)) {
      return;
    }
    if (instant) {
      RenderBackdropTargetTopB = 0.0f;
      RenderBackdropTargetTopG = 0.0f;
      RenderBackdropTargetTopR = 0.0f;
      RenderBackdropTargetBottomB = 0.0f;
      RenderBackdropTargetBottomG = 0.0f;
      RenderBackdropTargetBottomR = 0.0f;
    } else {
      BackDrop_ClearColourTargets();
    }
    return;
  }
  if (RenderBackdropTopR == RenderBackdropTargetTopR &&
      RenderBackdropTopG == RenderBackdropTargetTopG &&
      RenderBackdropTopB == RenderBackdropTargetTopB &&
      RenderBackdropBottomR == RenderBackdropTargetBottomR &&
      RenderBackdropBottomG == RenderBackdropTargetBottomG &&
      RenderBackdropBottomB == RenderBackdropTargetBottomB) {
    RenderBackdropWait =
        (f32)((f64)qrand() * (f64)(1.0f / 65535.0f) * 2.5 + 2.5);
    return;
  }
  {
    f32 step = (f32)(FRAMETIME * 10.0);
    RenderBackdropTopR =
        SeekLinearF(RenderBackdropTopR, RenderBackdropTargetTopR, step);
    RenderBackdropTopG =
        SeekLinearF(RenderBackdropTopG, RenderBackdropTargetTopG, step);
    RenderBackdropTopB =
        SeekLinearF(RenderBackdropTopB, RenderBackdropTargetTopB, step);
    RenderBackdropBottomR =
        SeekLinearF(RenderBackdropBottomR, RenderBackdropTargetBottomR, step);
    RenderBackdropBottomG =
        SeekLinearF(RenderBackdropBottomG, RenderBackdropTargetBottomG, step);
    RenderBackdropBottomB =
        SeekLinearF(RenderBackdropBottomB, RenderBackdropTargetBottomB, step);
  }
}
extern "C" NUGSCN *NuGScnRead(VARIPTR *buf, VARIPTR buf_end, char *path);

// FUNCTION: LEGOBATMAN 0x005a4410
void BackDrop_Init(char *path, VARIPTR *buffer, VARIPTR *end) {
  NUGSCN *scene = (NUGSCN *)backdrop_scene;
  if (scene == NULL) {
    scene = NuGScnRead(buffer, *end, path);
    backdrop_scene = scene;
  }
  memset(RenderBackdropSpecials, 0, sizeof(RenderBackdropSpecials));
  if (scene == NULL) {
    return;
  }
  NuSpecialFind((nugscn_s *)backdrop_scene, &RenderBackdropSpecials[0], "ball1",
                1);
  NuSpecialFind((nugscn_s *)backdrop_scene, &RenderBackdropSpecials[1], "ball2",
                1);
  NuSpecialFind((nugscn_s *)backdrop_scene, &RenderBackdropSpecials[2], "ball3",
                1);
  NuSpecialFind((nugscn_s *)backdrop_scene, &RenderBackdropSpecials[3], "ball4",
                1);
}

// from saga-pc legoapi/screen.cpp
// FUNCTION: LEGOBATMAN 0x005a44b0
void BackDrop_Update(f32 dt) {
  if (backdrop_scene != NULL) {
    NuGScnUpdate(backdrop_scene, (f32)(dt * 60.0));
  }
}

void NuGScnRemove(nugscn_s *);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);

// FUNCTION: LEGOBATMAN 0x005a44e0
void BackDrop_Draw(f32 alpha, i32 flag) {
  if (backdrop_scene != 0) {
    if (flag == 0 && (*(void (*(*))(f32 *))&g_unk00a97d48) != NULL) {
      (*(void (*(*))(f32 *))&g_unk00a97d48)(&alpha);
    }
    if (alpha > 0.0f) {
      nuhspecial_s *sp;
      for (sp = RenderBackdropSpecials;
           (i32)sp < (i32)&RenderBackdropSpecials[4]; sp++) {
        if (NuSpecialExistsFn(sp)) {
          NUMTX mtx = *NuSpecialGetDrawMtx(sp);
          NuSpecialDrawAtAlpha(sp, &mtx, alpha);
          NUVEC p = *(NUVEC *)&mtx.m30;
          u16 ang = (u16)qrand();
          for (i32 i = 3; i != 0; i--) {
            mtx.m30 = NuSinApprox((u16)ang) * (f64)0.01f + p.x;
            mtx.m31 = NuSinApprox((u16)ang + 0x4000) * (f64)0.01f + p.y;
            mtx.m32 = p.z;
            NuSpecialDrawAtAlpha(sp, &mtx, alpha);
            ang += 0x5555;
          }
        }
      }
    }
  }
}

// from saga-pc legoapi/screen.cpp
// FUNCTION: LEGOBATMAN 0x005a4600
void BackDrop_Dump(void) {
  if (backdrop_scene != NULL) {
    NuGScnRemove((nugscn_s *)backdrop_scene);
  }
}

struct Unk005a46b0Obj {
  char pad0[0x53b8];
  i32 count;
  char *specials;
};
extern "C" void NuSpecialSetVisibility(void *special_ptr, int visible);

struct Unk005a4620Obj {
  char pad0[0x104];
  char *pos;
  char *end;
  char pad10c[0x140 - 0x10c];
  void *f140;
  char pad144[0x53b8 - 0x144];
  i32 count;
  char *specials;
};
int NuSpecialFindSubstr(nugscn_s *scene, nuhspecial_s *dest, char *pattern,
                        int capacity, int flags);

// FUNCTION: LEGOBATMAN 0x005a4620
void Unk_LoadSpecials(Unk005a4620Obj *obj, i32 arg) {
  i32 buf[0xc0];
  if (obj->specials == 0) {
    i32 n = NuSpecialFindSubstr((nugscn_s *)obj->f140, (nuhspecial_s *)buf,
                                (char *)arg, 0x40, 0);
    g_unk00a97da8 = n;
    i32 size = n * 12;
    g_unk00a97da4 = size;
    if ((u32)(n + obj->pos) < (u32)obj->end) {
      obj->specials = obj->pos;
      obj->pos += size;
      NuMemCpy(obj->specials, buf, size);
      obj->count = g_unk00a97da8;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005a46b0
void HideAllSpecials(Unk005a46b0Obj *obj) {
  if (obj->specials != 0) {
    for (i32 i = 0; i < obj->count; i++) {
      NuSpecialSetVisibility(obj->specials + i * 12, 0);
    }
  }
}

void FUN_00409140(void);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

// FUNCTION: LEGOBATMAN 0x005a4700
void FUN_005a4700(char *obj) {
  if (*(char **)(obj + 0x53bc) != 0) {
    f32 saved = GameFog.density;
    GameFog.density = 0.0f;
    FUN_00409140();
    i32 i = 0;
    if (*(i32 *)(obj + 0x53b8) > 0) {
      i32 off = 0;
      do {
        void *m = NuSpecialGetDrawMtx(
            (nuhspecial_s *)(*(char **)(obj + 0x53bc) + off));
        NuSpecialDrawAt((nuhspecial_s *)(*(char **)(obj + 0x53bc) + off),
                        (numtx_s *)m);
        i++;
        off += 12;
      } while (i < *(i32 *)(obj + 0x53b8));
    }
    GameFog.density = saved;
    FUN_00409140();
  }
}

extern struct nucamera_s *pNuCam;

// FUNCTION: LEGOBATMAN 0x005a4780
void FUN_005a4780(nuhspecial_s *sp) {
  numtx_s mtx;
  nuvec_s scale;
  scale.x = scale.y = scale.z =
      (f32)(((f32 *)pNuCam)[0x50 / 4] * (f64)0.1f * 0.5);
  NuMtxSetScale(&mtx, &scale);
  f32 *c = (f32 *)pNuCam;
  mtx.m30 = c[0x30 / 4];
  mtx.m31 = c[0x34 / 4];
  mtx.m32 = c[0x38 / 4];
  f32 sv8 = GameFog.density;
  f32 svc = GameFog.end;
  GameFog.density = 0.0f;
  FUN_00409140();
  NuSpecialDrawAt(sp, &mtx);
  GameFog.density = sv8;
  GameFog.end = svc;
  FUN_00409140();
}

// from saga-pc legoapi/screen.cpp
// FUNCTION: LEGOBATMAN 0x005a4820
void GameFog_Reset(void) {
  GameFogSnap = 1;
  GameFogDuration = 0.0f;
  GameFogSet = 0;
  GameFogTime = 0.0f;
}
struct FogSet_unk {
  f32 start;               // 0x00
  f32 end;                 // 0x04
  u32 colour;              // 0x08
  i32 low_quality_density; // 0x0c
  u32 low_quality_colour;  // 0x10
  u8 pad14[0x18 - 0x14];
  u8 depth_of_field_fstop; // 0x18
  u8 b19;                  // 0x19
  u8 pad1a[0x2c - 0x1a];
  f32 density; // 0x2c
  u8 pad30[0x40 - 0x30];
  f32 f40;
  f32 f44;
};
struct FogWorld_unk {
  u8 pad0[0x2af4];
  char *rtl_set; // 0x2af4
};
struct FogCutStop_unk {
  u8 pad0[0x50];
  u8 flags; // 0x50
};
struct RtlLightView;
RtlLightView *rtlFindNearestLight(char *base, NUVEC *pos);
struct Unk5a5330Flags;
struct CutStopInfo_unk;
// GLOBAL: LEGOBATMAN 0x00acb71c
extern CutStopInfo_unk *g_unk00acb71c; // CutStopInfo
// GLOBAL: LEGOBATMAN 0x00acb714
extern i32 CUTSTOPGAME;
extern struct nucamera_s *pNuCam;

// from saga-pc legoapi/screen.cpp
// FUNCTION: LEGOBATMAN 0x005a4850
void GameFog_Update(FogWorld_unk *world) {
  FogSet_unk *previous = (FogSet_unk *)GameFogSet;
  FogSet_unk *fog;
  f32 blend;
  if (world->rtl_set != NULL &&
      !(CUTSTOPGAME != 0 && (Unk5a5330Flags *)g_unk00acb71c != NULL &&
        (((FogCutStop_unk *)(Unk5a5330Flags *)g_unk00acb71c)->flags & 4) !=
            0)) {
    fog = (FogSet_unk *)rtlFindNearestLight(world->rtl_set,
                                            (NUVEC *)((char *)pNuCam + 0x30));
  } else {
    fog = NULL;
  }
  GameFogSet = fog;
  if (GameFogSnap == 0 && fog != previous) {
    GameFogTime = 0.0f;
    GameFogDuration = 3.0f;
    GameFogOld = GameFog;
  }
  if (GameFogSnap != 0 || fog != previous) {
    if (fog != NULL) {
      GameFogNew.colour_channels[0] = (f32)(fog->colour >> 24 & 0xff);
      GameFogNew.colour_channels[1] = (f32)(fog->colour >> 16 & 0xff);
      GameFogNew.colour_channels[2] = (f32)(fog->colour >> 8 & 0xff);
      GameFogNew.colour_channels[3] = (f32)(fog->colour & 0xff);
      GameFogNew.start = fog->start;
      GameFogNew.end = fog->end;
      GameFogNew.f38 = fog->f40;
      GameFogNew.f3c = fog->f44;
      GameFogNew.density = fog->density;
      GameFogNew.low_quality_density = (f32)fog->low_quality_density;
      GameFogNew.low_quality_colour_channels[0] =
          (f32)(fog->low_quality_colour >> 24 & 0xff);
      GameFogNew.low_quality_colour_channels[1] =
          (f32)(fog->low_quality_colour >> 16 & 0xff);
      GameFogNew.low_quality_colour_channels[2] =
          (f32)(fog->low_quality_colour >> 8 & 0xff);
      GameFogNew.low_quality_colour_channels[3] =
          (f32)(fog->low_quality_colour & 0xff);
    } else {
      GameFogNew.colour_channels[0] = GameFogNew.colour_channels[1] =
          GameFogNew.colour_channels[2] = GameFogNew.colour_channels[3] = 0.0f;
      GameFogNew.start = 5.0f;
      GameFogNew.end = 20.0f;
      GameFogNew.density = 0.0f;
      GameFogNew.low_quality_density = 0.0f;
      GameFogNew.low_quality_colour_channels[0] =
          GameFogNew.low_quality_colour_channels[1] =
              GameFogNew.low_quality_colour_channels[2] =
                  GameFogNew.low_quality_colour_channels[3] = 0.0f;
      GameFogNew.f38 = 0.0f;
      GameFogNew.f3c = 1.0f;
    }
  }
  if (fog != NULL) {
    dof_fstop = (f32)((f64)fog->depth_of_field_fstop / 10.0);
    if (fog->b19 == 0)
      dof_fstop = 23.0f;
    else if (dof_fstop == 0.0f)
      dof_fstop = GameFogDefaultFStop;
  } else {
    dof_fstop = GameFogDefaultFStop;
  }
  if (GameFogSnap != 0) {
    GameFog = GameFogNew;
    GameFogDuration = 0.0f;
    GameFogTime = 0.0f;
  } else {
    if (GameFogTime < GameFogDuration) {
      GameFogTime += FRAMETIME;
      if (GameFogTime > GameFogDuration)
        GameFogTime = GameFogDuration;
    }
    if (GameFogTime >= GameFogDuration) {
      GameFog = GameFogNew;
    } else {
      blend = (f32)(1.0 -
                    ((f64)NuSinApprox(
                         (i32)((f64)(GameFogTime / GameFogDuration) * 32768.0) +
                         0x4000) +
                     1.0) *
                        0.5);
      GameFog.colour_channels[0] =
          GameFogOld.colour_channels[0] +
          (GameFogNew.colour_channels[0] - GameFogOld.colour_channels[0]) *
              blend;
      GameFog.colour_channels[1] =
          GameFogOld.colour_channels[1] +
          (GameFogNew.colour_channels[1] - GameFogOld.colour_channels[1]) *
              blend;
      GameFog.colour_channels[2] =
          GameFogOld.colour_channels[2] +
          (GameFogNew.colour_channels[2] - GameFogOld.colour_channels[2]) *
              blend;
      GameFog.colour_channels[3] =
          GameFogOld.colour_channels[3] +
          (GameFogNew.colour_channels[3] - GameFogOld.colour_channels[3]) *
              blend;
      GameFog.start =
          GameFogOld.start + (GameFogNew.start - GameFogOld.start) * blend;
      GameFog.end = GameFogOld.end + (GameFogNew.end - GameFogOld.end) * blend;
      GameFog.density = GameFogOld.density +
                        (GameFogNew.density - GameFogOld.density) * blend;
      GameFog.low_quality_density =
          GameFogOld.low_quality_density +
          (GameFogNew.low_quality_density - GameFogOld.low_quality_density) *
              blend;
      GameFog.low_quality_colour_channels[0] =
          GameFogOld.low_quality_colour_channels[0] +
          (GameFogNew.low_quality_colour_channels[0] -
           GameFogOld.low_quality_colour_channels[0]) *
              blend;
      GameFog.low_quality_colour_channels[1] =
          GameFogOld.low_quality_colour_channels[1] +
          (GameFogNew.low_quality_colour_channels[1] -
           GameFogOld.low_quality_colour_channels[1]) *
              blend;
      GameFog.low_quality_colour_channels[2] =
          GameFogOld.low_quality_colour_channels[2] +
          (GameFogNew.low_quality_colour_channels[2] -
           GameFogOld.low_quality_colour_channels[2]) *
              blend;
      GameFog.low_quality_colour_channels[3] =
          GameFogOld.low_quality_colour_channels[3] +
          (GameFogNew.low_quality_colour_channels[3] -
           GameFogOld.low_quality_colour_channels[3]) *
              blend;
    }
  }
  GameFogSnap = 0;
  GameFog.colour =
      ((((u32)GameFog.colour_channels[0] << 8) + (u32)GameFog.colour_channels[1]
        << 8) +
           (u32)GameFog.colour_channels[2]
       << 8) +
      (u32)GameFog.colour_channels[3];
  GameFog.low_quality_colour =
      ((((u32)GameFog.low_quality_colour_channels[0] << 8) +
            (u32)GameFog.low_quality_colour_channels[1]
        << 8) +
           (u32)GameFog.low_quality_colour_channels[2]
       << 8) +
      (u32)GameFog.low_quality_colour_channels[3];
}

struct CutStopInfo_unk {
  u8 pad0[0x70];
  f32 camera_near_clip; // 0x70
  u8 pad74[0xec - 0x74];
  u16 camera_far_clip; // 0xec
};
struct LEVEL_DISPLAY_unk {
  u8 pad0[4];
  f32 near_clip; // 0x04
  u16 far_clip;  // 0x08
  u8 bg_red_top;
  u8 bg_red_bottom;
  u8 bg_green_top;
  u8 bg_green_bottom;
  u8 bg_blue_top;
  u8 bg_blue_bottom;
};
struct WorldArea_unk {
  u8 pad0[0x7c];
  u8 flags; // 0x7c
  u8 pad7d[0xbc - 0x7d];
};
struct WorldLevel_unk {
  u8 pad0[0x124];
  i32 area_index; // 0x124
  u8 pad128[4];
  LEVELDATA_s *current_level; // 0x12c
  WorldArea_unk *area;        // 0x130
};
// GLOBAL: LEGOBATMAN 0x00960894
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
// GLOBAL: LEGOBATMAN 0x00aca8a8
extern LEVELDATA_s *TITLES_LDATA; // TITLES_LDATA
// GLOBAL: LEGOBATMAN 0x00aca8bc
extern LEVELDATA_s *STATUS_LDATA;
// GLOBAL: LEGOBATMAN 0x00aca8c0
extern LEVELDATA_s *CREDITS_LDATA;

// from saga-pc legoapi/screen.cpp
// FUNCTION: LEGOBATMAN 0x005a4de0
void GameDisplaySettings(LEVEL_DISPLAY_unk *display, i32 *colours) {
  CutStopInfo_unk *cut = (CutStopInfo_unk *)(Unk5a5330Flags *)g_unk00acb71c;
  if (cut != NULL && cut->camera_near_clip != 0.0f)
    ((f32 *)pNuCam)[0x4c / 4] = cut->camera_near_clip;
  else
    ((f32 *)pNuCam)[0x4c / 4] = display->near_clip;
  cut = (CutStopInfo_unk *)(Unk5a5330Flags *)g_unk00acb71c;
  if (cut != NULL && cut->camera_far_clip != 0)
    ((f32 *)pNuCam)[0x50 / 4] = (f32)cut->camera_far_clip;
  else
    ((f32 *)pNuCam)[0x50 / 4] = (f32)display->far_clip;
  if ((i32)((WorldLevel_unk *)WORLD)->current_level != (int)TITLES_LDATA &&
      (((WorldLevel_unk *)WORLD)->current_level->flags & 0x400) == 0 &&
      ((WorldLevel_unk *)WORLD)->current_level != STATUS_LDATA &&
      ((WorldLevel_unk *)WORLD)->current_level != CREDITS_LDATA &&
      !(MainRenderTime < 1.0f)) {
    colours[0] =
        (((0xffff8000 | display->bg_blue_top) << 8 | display->bg_green_top)
         << 8) |
        display->bg_red_top;
    colours[1] = (((0xffff8000 | display->bg_blue_bottom) << 8 |
                   display->bg_green_bottom)
                  << 8) |
                 display->bg_red_bottom;
    return;
  }
  BackDrop_UpdateColours(0);
  // One array per channel, top then bottom.
  i32 r[2], g[2], b[2];
  r[0] = (i32)RenderBackdropTopR;
  g[0] = (i32)RenderBackdropTopG;
  b[0] = (i32)RenderBackdropTopB;
  r[1] = (i32)RenderBackdropBottomR;
  g[1] = (i32)RenderBackdropBottomG;
  b[1] = (i32)RenderBackdropBottomB;
  f32 alpha = 1.0f;
  if ((*(void (*(*))(f32 *))&g_unk00a97d48) != NULL) {
    (*(void (*(*))(f32 *))&g_unk00a97d48)(&alpha);
    if (alpha != 1.0f) {
      r[0] = (i32)(r[0] * alpha);
      g[0] = (i32)(g[0] * alpha);
      b[0] = (i32)(b[0] * alpha);
      r[1] = (i32)(r[1] * alpha);
      g[1] = (i32)(g[1] * alpha);
      b[1] = (i32)(b[1] * alpha);
    }
  }
  colours[0] = (((0xffff8000 | (b[0] & 0xff)) << 8 | (g[0] & 0xff)) << 8) |
               (r[0] & 0xff);
  colours[1] = (((0xffff8000 | (b[1] & 0xff)) << 8 | (g[1] & 0xff)) << 8) |
               (r[1] & 0xff);
}

// GLOBAL: LEGOBATMAN 0x00ad7555
extern u8 g_unk00ad7555;
// GLOBAL: LEGOBATMAN 0x00ad755c
extern f32 g_unk00ad755c;
f32 NuCameraFocalLenToFOV(f32 focal_length);
void SetUnk0099efec(f32 a, f32 b);

#define CAMF(o) (((f32 *)pNuCam)[(o) / 4])
// from saga-pc legoapi/screen.cpp (WidescreenCode)
// FUNCTION: LEGOBATMAN 0x005a5020
void FUN_005a5020(i32 widescreen) {
  if (widescreen != 0) {
    f32 ratio = 1.3333334f;
    f32 aspect;
    switch (g_PCSettings.widescreen) {
    case 1:
      ratio = 1.7777778f;
      break;
    case 2:
      ratio = 1.6f;
      break;
    case 3:
      ratio = g_d3dCoreGrab.aspect2;
      break;
    case 0:
      ratio = 1.3333334f;
      break;
    default:
      ratio = 1.3333334f;
      break;
    }
    aspect = 1.0f / ratio;
    CAMF(0x48) = aspect;
    if (!g_unk00ad7555) {
      CAMF(0x40) = (f32)((aspect + 0.75) * 0.5);
    } else if (g_unk00ad755c == 0.0f) {
      CAMF(0x40) = aspect;
    } else {
      CAMF(0x40) =
          (f32)(NuCameraFocalLenToFOV(g_unk00ad755c) * (aspect / 0.75));
    }
    ratio = 1.3333334f;
    switch (g_PCSettings.widescreen) {
    case 1:
      ratio = 1.7777778f;
      break;
    case 2:
      ratio = 1.6f;
      break;
    case 3:
      ratio = g_d3dCoreGrab.aspect2;
      break;
    case 0:
      ratio = 1.3333334f;
      break;
    default:
      ratio = 1.3333334f;
      break;
    }
    SetUnk0099efec((f32)((f64)1.3333334f / ratio), 1.0f);
  } else {
    f32 a;
    CAMF(0x48) = a = 0.75f;
    if (!g_unk00ad7555) {
      CAMF(0x40) = a;
    } else if (g_unk00ad755c <= 0.0f) {
      CAMF(0x40) = a;
    } else {
      CAMF(0x40) = NuCameraFocalLenToFOV(g_unk00ad755c);
    }
    SetUnk0099efec(1.0f, 1.0f);
  }
}
#undef CAMF

// from saga-pc legoapi/screen.cpp
// FUNCTION: LEGOBATMAN 0x005a51e0
void KeepPointOnScreen(NUVEC *position, NUVEC *velocity) {
  if ((f64)position->x < (f64)-0.85f) {
    position->x = -0.85f;
    if (velocity != NULL) {
      velocity->x = 0.0f;
    }
  } else if ((f64)position->x > (f64)0.85f) {
    position->x = 0.85f;
    if (velocity != NULL) {
      velocity->x = 0.0f;
    }
  }
  if ((f64)position->y < (f64)-0.85f) {
    position->y = -0.85f;
    if (velocity != NULL) {
      velocity->y = 0.0f;
    }
  } else if ((f64)position->y > (f64)0.85f) {
    position->y = 0.85f;
    if (velocity != NULL) {
      velocity->y = 0.0f;
    }
  }
}

extern i32 g_unk00acb7e8;

// FUNCTION: LEGOBATMAN 0x005a5280
void FUN_005a5280(void) {
  f32 target;
  if (g_unk00acb7e8 != 0) {
    g_unk00acb7e8 = 0;
    g_unk00a97d4c = 0.0f;
    return;
  }
  if (CUTSTOPGAME != 0 ||
      (g_unk0095f628 != -1 && GameCam->mode == g_unk0095f628) ||
      (g_unk0095f62c != -1 && GameCam->mode == g_unk0095f62c &&
       g_unk00acb110 != 0)) {
    target = 1.0f;
  } else {
    target = 0.0f;
  }
  g_unk00a97d4c = SeekLinearF(g_unk00a97d4c, target, FRAMETIME * 2.0f);
}

void FUN_007284b0(i32 a, i32 b);
extern "C" i32 NuMtlSetCurrentRenderPlane(i32 render_plane);
extern numtl_s *NuMtlCreate3D(i32 count);

extern "C" i32 FUN_0073c990(f32 v);
struct Unk5a5330Flags {
  char pad0[0x50];
  int flags;
};
struct Unk5a5330Inner {
  Unk5a5330Flags **ppp;
};
struct Unk5a5330Ref {
  Unk5a5330Flags **inner;
  int kind;
};
struct Unk5a5330World {
  char pad0[0x12c];
  int f12c;
  char pad130[0x2af0 - 0x130];
  Unk5a5330Ref *ref;
};
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;

void NuRndrRect2di(i32 x, i32 y, i32 w, i32 h, u32 colour, void *material);
void FUN_0061ce10(void *p);

// FUNCTION: LEGOBATMAN 0x005a5330
void FUN_005a5330(i32 widescreen) {
  f32 border_scale;
  i32 height;
  if (((Unk5a5330World *)WORLD)->f12c == (int)TITLES_LDATA ||
      !(g_unk00a97d4c > 0.0f)) {
    return;
  }
  NuRndrBeginScene(1);
  if (((Unk5a5330Flags *)g_unk00acb71c != NULL &&
       (((Unk5a5330Flags *)g_unk00acb71c)->flags & 0x4000) != 0) ||
      (((Unk5a5330World *)WORLD)->ref != NULL &&
       ((Unk5a5330World *)WORLD)->ref->kind == 1 &&
       ((*((Unk5a5330World *)WORLD)->ref->inner)->flags & 0x4000) != 0)) {
    border_scale = 0.21631205f;
  } else {
    border_scale = 0.125f;
  }
  if (widescreen != 0) {
    border_scale = (f32)((border_scale * 4.0 - 0.5) / 3.0);
  }
  if (border_scale < 0.02f) {
    border_scale = 0.02f;
  }
  height = (i32)(NuSinApprox((i32)(g_unk00a97d4c * 16384.0)) *
                 (border_scale * 3616.0));
  NuRndrRect2di(-10, -10, 0x2814, height + 10, 0x80ffffff, g_unk00a97ce8);
  NuRndrRect2di(-10, 0xe20 - height, 0x2814, height + 10, 0x80ffffff,
                g_unk00a97ce8);
  if ((Unk5a5330Flags *)g_unk00acb71c != NULL) {
    FUN_0061ce10((Unk5a5330Flags *)g_unk00acb71c);
  }
  NuRndrEndScene();
}

// FUNCTION: LEGOBATMAN 0x005a5470
void FUN_005a5470(i32 a, i32 b) {
  g_unk00a97d58 = ((i32 (*)(i32, i32))FUN_007284b0)(a, b);
  i32 plane = NuMtlSetCurrentRenderPlane(0x14);
  numtl_s *material = NuMtlCreate3D(1);
  material->tex_id = (i16)g_unk00a97d58;
  material->opacity = 1.0f;
  u32 attributes = (material->attribs.word & 0xfffee5d1u) | 0x6e511u;
  u32 vertex_format = (material->shader.vertex_format & 0xffffcfff) | 0x40800;
  pause_rndr_mtl = material;
  material->sort_priority = 0x7fff;
  material->attribs.word = attributes;
  material->shader.flags = 0x1000;
  material->shader.diffuse_colours[0] = 0xffffffff;
  material->shader.texture_unit_count = 1;
  material->shader.vertex_format = vertex_format;
  NuMtlUpdate((numtl_s *)material);
  NuMtlSetCurrentRenderPlane(plane);
  g_unk00a97d34 = 0;
}

struct PauseFadeView {
  u8 direction;
  char pad[3];
  f32 fade;
};
extern "C" i32 FUN_0073c990(f32 v);
// FUNCTION: LEGOBATMAN 0x005a5510
// from saga-pc legoapi/screen.cpp
extern "C" void DrawPauseScreenWipe(void) {
  i32 x;
  i32 y;
  i32 width;
  i32 height;
  f32 u0;
  f32 v0;
  f32 u1;
  f32 v1;

  NuRndrBeginScene(1);
  x = -0x20;
  u0 = 0.0f;
  v0 = 0.0f;
  u1 = 1.0f;
  v1 = 1.0f;
  y = -0xc;
  width = 0x2814;
  height = 0xe08;
  {
    u32 colours_left[4];
    u32 colours_right[4];
    u32 colours_top[4];
    u32 colours_bottom[4];
    if (((*(PauseFadeView *)&FadeSys).direction & 3) != 0) {
      if (((*(PauseFadeView *)&FadeSys).direction & 1) != 0) {
        colours_left[0] = 0x808080;
        colours_left[1] = 0x80808080;
        colours_left[2] = 0x808080;
        colours_left[3] = 0x80808080;
        x = (i32)((1.0f - (*(PauseFadeView *)&FadeSys).fade) * 10260.0f);
        u0 = 1.0f - (*(PauseFadeView *)&FadeSys).fade;
        width -= x;
        NuRndrGradRectUV2di(x - 0x402, y, 0x402, height, u0 - 0.1f, 0.0f, u0,
                            1.0f, (u32 *)colours_left, pause_rndr_mtl);
      } else {
        colours_right[0] = 0x80808080;
        colours_right[1] = 0x808080;
        colours_right[2] = 0x80808080;
        colours_right[3] = 0x808080;
        width = (i32)((*(PauseFadeView *)&FadeSys).fade * 10260.0f);
        u1 = (*(PauseFadeView *)&FadeSys).fade;
        NuRndrGradRectUV2di(width - 0x20, -0xc, 0x402, 0xe08, u1, 0.0f,
                            u1 + 0.1f, 1.0f, (u32 *)colours_right,
                            pause_rndr_mtl);
      }
    } else if (((*(PauseFadeView *)&FadeSys).direction & 0xc) != 0) {
      if (((*(PauseFadeView *)&FadeSys).direction & 4) != 0) {
        colours_top[0] = 0x808080;
        colours_top[1] = 0x808080;
        colours_top[2] = 0x80808080;
        colours_top[3] = 0x80808080;
        y = (i32)((1.0f - (*(PauseFadeView *)&FadeSys).fade) * 3592.0f);
        v0 = 1.0f - (*(PauseFadeView *)&FadeSys).fade;
        height -= y;
        NuRndrGradRectUV2di(-0x20, y - 0x167, 0x2814, 0x167, 0.0f, v0 - 0.1f,
                            1.0f, v0, (u32 *)colours_top, pause_rndr_mtl);
      } else {
        colours_bottom[0] = 0x80808080;
        colours_bottom[1] = 0x80808080;
        colours_bottom[2] = 0x808080;
        colours_bottom[3] = 0x808080;
        height = (i32)((*(PauseFadeView *)&FadeSys).fade * 3592.0f);
        v1 = (*(PauseFadeView *)&FadeSys).fade;
        NuRndrGradRectUV2di(-0x20, height - 0xc, 0x2814, 0x167, 0.0f, v1, 1.0f,
                            v1 + 0.1f, (u32 *)colours_bottom, pause_rndr_mtl);
      }
    }
  }
  NuRndrRectUV2di(x, y, width, height, u0, v0, u1, v1, (i32)0x80808080,
                  pause_rndr_mtl);
  NuRndrEndScene();
}
// GLOBAL: LEGOBATMAN 0x009a1e40
extern i32 PS2_VREZ_W;
// GLOBAL: LEGOBATMAN 0x009a1e44
extern i32 PS2_VREZ_H;
// GLOBAL: LEGOBATMAN 0x029f3f74
extern i32 PS2_REZ_W;
// GLOBAL: LEGOBATMAN 0x029f3f78
extern i32 PS2_REZ_H;
struct PrimMtl;
void FUN_006f5b20(u32 a, u32 b, PrimMtl *c);
void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);
void NuPrimFlushCount(void);
void SetUnk029f2d88(i32 v);

// FUNCTION: LEGOBATMAN 0x005a57c0
void Unk_005a57c0(void) {}

// FUNCTION: LEGOBATMAN 0x005a57d0
void FUN_005a57d0(void) {
  if (g_unk00a97d64 != 0) {
    NuRndrBeginScene(1);
    NuPrimPushCoordSystemInline(0);
    u32 colours[3] = {0x800000ff, 0x8000ff00, 0x80ff0000};
    i32 k = 0x100;
    for (i32 i = 0; i <= 0x100; i++, k--) {
      FUN_006f5b20(0x10, 5, 0);
      NuPrim2DAddCLR(colours[(u32)k % 3]);
      NuPrim2DAddXYZ(PS2_VREZ_W * ((f32)i) / PS2_REZ_W,
                     (f32)(i - 0x20) * PS2_VREZ_H / PS2_REZ_H, 100.0f);
      NuPrim2DAddCLR(colours[(u32)k % 3]);
      NuPrim2DAddXYZ((f32)(k + 0x100) * PS2_VREZ_W / PS2_REZ_W,
                     (f32)(k + 0xe0) * PS2_VREZ_H / PS2_REZ_H, 100.0f);
      NuPrimFlushCount();
    }
    NuPrimPopCoordSystemInline();
    NuRndrEndScene();
  }
  if (ScreenGrabNeeded != 0) {
    i32 n = g_unk00a97dac;
    if (n == 0)
      n = g_PCSettings.f43c;
    else
      n = n - 1;
    g_unk00a97dac = n;
    if (n == 0)
      ScreenGrabNeeded = 0;
    NuRndrBeginScene(1);
    SetUnk029f2d88(g_unk00a97d58);
    NuRndrEndScene();
    pause_fade = 0.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x005a5990
void NeedScreenGrab(i32 needed) { ScreenGrabNeeded = needed != 0; }

// FUNCTION: LEGOBATMAN 0x005a59a0
u8 IsScreenGrabNeeded(void) { return ScreenGrabNeeded; }

// FUNCTION: LEGOBATMAN 0x005a59b0
void DrawStillScreen(i32 clear) {
  NuRndrBeginScene(1);
  NuVpGetCurrentViewport();
  if (clear != 0)
    NuRndrClear(0x500, 0, 1.0f);
  if (MainRenderTime < 1.0f) {
    i32 colour = ((i32)(MainRenderTime * 128.0f) << 24) | 0x808080;
    i32 colours[4] = {colour, colour, colour, colour};
    NuRndrGradRectUV2di(g_unk00a97db0, g_unk00a97db4, g_unk0095f9f8,
                        g_unk0095f9fc, 0.0f, 0.0f, 1.0f, 1.0f, (u32 *)colours,
                        pause_rndr_mtl);
  } else {
    NuRndrRectUV2di(g_unk00a97db0, g_unk00a97db4, g_unk0095f9f8, g_unk0095f9fc,
                    0.0f, 0.0f, 1.0f, 1.0f, 0x80808080, pause_rndr_mtl);
  }
  NuRndrEndScene();
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_screen_unk(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

#define MIN(a, b) ((a) < (b) ? (a) : (b))

#define MAX(a, b) ((a) > (b) ? (a) : (b))

extern "C" {}

extern f32 FRAMETIME;

extern i32 NetPaused;

extern i32 editor_active;

// FUNCTION: LEGOBATMAN 0x005a5ab0
numtl_s *GetPauseRndrMtl(void) { return pause_rndr_mtl; }

// from saga-pc legoapi/screen.cpp
// FUNCTION: LEGOBATMAN 0x005a5ac0
extern "C" void DrawPauseFade(void) {
  if (editor_active != 0 || screendump != 0) {
    return;
  }
  if (Paused == 0 && NetPaused == 0) {
    pause_fade = MAX(pause_fade - FRAMETIME * ScreenPauseFadeSpeed, 0.0f);
  } else {
    pause_fade = MIN(FRAMETIME * ScreenPauseFadeSpeed + pause_fade, 1.0f);
  }
}

void BackDrop_Draw(f32, i32);

void NuRndrGradClear(i32 clear_flags, i32 top_colour, i32 bottom_colour,
                     f32 alpha);

void NuCameraSet(i32 a);

extern struct nucamera_s *pNuCam;

struct FadeMtlOpaque;
void NuRndrGradRect2di(i32 x, i32 y, i32 w, i32 h, u32 *colours, void *mtl);

// GLOBAL: LEGOBATMAN 0x00ab05a4
struct USEFULMTL_s;
extern USEFULMTL_s *SolidMtl;
// GLOBAL: LEGOBATMAN 0x00ab093c
extern i32 Paused; // Paused
// GLOBAL: LEGOBATMAN 0x00ab0950
extern i32 GAMEDEMO; // GAMEDEMO
// GLOBAL: LEGOBATMAN 0x00ab39e0
extern i32 g_unk00ab39e0;
// GLOBAL: LEGOBATMAN 0x00acafd0
extern i32 g_unk00acafd0;
// GLOBAL: LEGOBATMAN 0x00acb7a4
extern i32 g_unk00acb7a4;
// GLOBAL: LEGOBATMAN 0x00aca89c
extern LEVELDATA *NewLData; // NewLData
// GLOBAL: LEGOBATMAN 0x00aca898
extern LEVELDATA_s *LastLData; // LastLData

// FUNCTION: LEGOBATMAN 0x005a5b40
void Unk_005a5b40(void) {
  Paused = 0;
  g_unk00a97d54 = 0;
}

// from saga-pc legoapi/screen.cpp
// FUNCTION: LEGOBATMAN 0x005a5b50
extern "C" void HandleStillRender(void) {
  if (g_unk00a97d34 != 0 && FadeSys.current == -1) {
    NuRndrBeginScene(1);
    if (MainRenderTime < 1.0f) {
      if (back_rgba[0] == back_rgba[1]) {
        NuRndrClear(0xf00, back_rgba[0], 1.0f);
      } else {
        NuRndrGradClear(0xf00, back_rgba[0], back_rgba[1], 1.0f);
      }
      BackDrop_Draw(1.0f - MainRenderTime, 0);
    } else {
      NuRndrClear(0x300, 0, 1.0f);
    }
    NuRndrEndScene();
  }
  if (g_unk00a97d5c != 2 && g_unk00a97d34 != 0 && g_unk00a97d58 != 0 &&
      FadeSys.current == -1) {
    DrawStillScreen(g_unk0095f84c);
  }
  if (Paused != 0) {
    if (g_unk00a97d54 == 0 && FadeSys.current == -1) {
      ScreenGrabNeeded = 1;
    }
  } else if (g_unk00a97d54 != 0) {
    g_unk00a97d34 = 0;
  }
  g_unk00a97d54 = Paused;
  if (g_unk00ab39d0.current != -1 &&
      (g_unk00acafd0 != 0 || g_unk00acb7a4 != 0 || g_unk00ab39e0 != 0)) {
    g_unk00a97d34 = 1;
  } else if (NewLData != NULL && NewLData == CREDITS_LDATA &&
             LastLData == STATUS_LDATA) {
    g_unk00a97d34 = 1;
  } else if (NewLData != NULL && NewLData == STATUS_LDATA &&
             ((WorldLevel_unk *)WORLD)->area_index != -1 &&
             (((WorldLevel_unk *)WORLD)
                  ->area[((WorldLevel_unk *)WORLD)->area_index]
                  .flags &
              2) != 0) {
    g_unk00a97d34 = 1;
  } else if (NewLData != NULL && ((NewLData == STATUS_LDATA && GAMEDEMO != 0) ||
                                  NewLData == CREDITS_LDATA)) {
    g_unk00a97d34 = 1;
  } else if (NewLData != NULL && (NewLData->flags & 0x1000000) != 0 &&
             ((WorldLevel_unk *)WORLD)->area_index != -1 &&
             (((WorldLevel_unk *)WORLD)
                  ->area[((WorldLevel_unk *)WORLD)->area_index]
                  .flags &
              2) != 0) {
    g_unk00a97d34 = 1;
  } else if (MainRenderTime > 0.0f && MainRenderTime < 1.0f) {
    g_unk00a97d34 = 1;
  } else if (Paused != 0 && ScreenGrabNeeded == 0) {
    if (g_unk00a97d68 != NULL && g_unk00a97d68() != 0) {
      g_unk00a97d34 = 0;
    } else {
      g_unk00a97d34 = 1;
    }
  } else if (g_unk00a97d5c == 0 || g_unk00a97d5c == 1) {
    g_unk00a97d34 = 0;
  } else {
    g_unk00a97d34 = 1;
  }
  if (screendump != 0) {
    g_unk00a97d34 = 0;
  }
  g_unk00a97d5c = 0;
  g_unk0095f84c = 1;
}

// FUNCTION: LEGOBATMAN 0x005a5dc0
extern "C" void DrawFadeScreenWipe(void) {
  i32 x = 0;
  i32 y = 0;
  i32 width;
  i32 height;
  i32 gradient_position;
  i32 skip_solid;
  f32 value;
  // Writing through a reference keeps the value in memory, as the original
  // does.
  f32 &edge = value;
  u32 colours[4];

  NuRndrBeginScene(1);
  skip_solid = FadeSys.fade < 0.0f;
  width = 0x280;
  height = 0xe0;
  if (((*(u8 *)&FadeSys) & 3) != 0) {
    if (((*(u8 *)&FadeSys) & 1) != 0) {
      if (FadeSys.rate > 0.0f) {
        edge = FadeSys.fade;
        colours[0] = 0x80000000u;
        colours[1] = 0;
        colours[2] = 0x80000000u;
        colours[3] = 0;
        x = 0;
        width = (i32)(edge * 640.0);
        gradient_position = width;
      } else {
        edge = 1.0f - FadeSys.fade;
        colours[0] = 0;
        colours[1] = 0x80000000u;
        colours[2] = 0;
        colours[3] = 0x80000000u;
        x = (i32)(edge * 640.0);
        width -= x;
        gradient_position = (i32)(edge * 640.0 - 64.0);
      }
    } else {
      if (FadeSys.rate > 0.0f) {
        edge = 1.0f - FadeSys.fade;
        colours[0] = 0;
        colours[1] = 0x80000000u;
        colours[2] = 0;
        colours[3] = 0x80000000u;
        x = (i32)(edge * 640.0);
        width -= x;
        gradient_position = (i32)(edge * 640.0 - 64.0);
      } else {
        edge = FadeSys.fade;
        colours[0] = 0x80000000u;
        colours[1] = 0;
        colours[2] = 0x80000000u;
        colours[3] = 0;
        x = 0;
        width = (i32)(edge * 640.0);
        gradient_position = width;
      }
    }
    NuRndrGradRect2di(gradient_position - 0x10, -0x10, 0x50, 0xf0, colours,
                      g_unk00a97cec);
  } else if (((*(u8 *)&FadeSys) & 0xc) != 0) {
    if (((*(u8 *)&FadeSys) & 4) != 0) {
      if (FadeSys.rate > 0.0f) {
        edge = FadeSys.fade;
        colours[0] = 0x80000000u;
        colours[1] = 0x80000000u;
        colours[2] = 0;
        colours[3] = 0;
        y = 0;
        height = (i32)(edge * 224.0);
        gradient_position = height;
      } else {
        edge = 1.0f - FadeSys.fade;
        colours[0] = 0;
        colours[1] = 0;
        colours[2] = 0x80000000u;
        colours[3] = 0x80000000u;
        y = (i32)(edge * 224.0);
        height -= y;
        gradient_position = (i32)(edge * 224.0 - 22.0);
      }
    } else {
      if (FadeSys.rate > 0.0f) {
        edge = 1.0f - FadeSys.fade;
        colours[0] = 0;
        colours[1] = 0;
        colours[2] = 0x80000000u;
        colours[3] = 0x80000000u;
        y = (i32)(edge * 224.0);
        height -= y;
        gradient_position = (i32)(edge * 224.0 - 22.0);
      } else {
        edge = FadeSys.fade;
        colours[0] = 0x80000000u;
        colours[1] = 0x80000000u;
        colours[2] = 0;
        colours[3] = 0;
        y = 0;
        height = (i32)(edge * 224.0);
        gradient_position = height;
      }
    }
    NuRndrGradRect2di(-0x10, gradient_position - 0x10, 0x290, 0x26, colours,
                      g_unk00a97cec);
  }
  if (skip_solid == 0) {
    NuRndrRect2di(x - 0x10, y - 0x10, width + 0x10, height + 0x10, 0,
                  ((void *)SolidMtl));
  }
  NuRndrEndScene();
}

// from saga-pc legoapi/screen.cpp
// FUNCTION: LEGOBATMAN 0x005a5fb0
extern "C" void NoRender(void) {
  pNuCam->mtx = numtx_identity;
  NuCameraSet((i32)pNuCam);
  NuRndrBeginScene(1);
  if (back_rgba[0] == back_rgba[1]) {
    NuRndrClear(0xf00, back_rgba[0], 1.0f);
  } else {
    NuRndrGradClear(0xf00, back_rgba[0], back_rgba[1], 1.0f);
  }
  if (MainRenderTime != 1.0f) {
    BackDrop_Draw(1.0f - MainRenderTime, 0);
  }
  NuRndrEndScene();
}
extern NUMTX numtx_identity;
void NuFrameBegin(void);
f32 NuFrameEnd(void);

// FUNCTION: LEGOBATMAN 0x005a6050
void FinishLoop(i32 frames) {
  if (g_unk0095f834 == 0) {
    return;
  }
  if (g_unk00a97d3c != 0) {
    pNuCam->mtx = numtx_identity;
    NuCameraSet((i32)((i32)pNuCam));
    do {
      NuFrameBegin();
      NuRndrBeginScene(1);
      NuRndrClear(0xb00, 0, 1.0f);
      BackDrop_Draw(1.0f, 1);
      NuRndrEndScene();
      NuFrameEnd();
    } while (--frames > 0);
    g_unk00a97d3c = 0;
    return;
  }
  if (FadeSys.current != -1) {
    do {
      NuFrameBegin();
      ((FadeSystem *)(u8 *)&FadeSys)->Draw();
      FRAMETIME = NuFrameEnd();
    } while (--frames > 0);
    return;
  }
  do {
    NuFrameBegin();
    NuRndrBeginScene(1);
    NuRndrClear(0xb00, 0, 1.0f);
    NuRndrEndScene();
    NuFrameEnd();
  } while (--frames > 0);
}

// GLOBAL: LEGOBATMAN 0x00a95fe4
extern f32 g_unk00a95fe4; // DEFAULTFRAMETIME
void SetQFont2D();
extern "C" void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                       f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                       u8 green, u8 blue);
float SeekLinearF(float current, float target, float step);

// from saga-pc legoapi/screen.cpp (FadeLoop)
// FUNCTION: LEGOBATMAN 0x005a6150
void FadeLoop(char *text, i32 direction, f32 duration, void (*draw)(f32)) {
  f32 alpha;
  f32 target;
  if (direction == 0) {
    alpha = 0.0f;
    target = 1.0f;
  } else {
    alpha = 1.0f;
    target = 0.0f;
  }
  if (duration == 0.0f)
    duration = 0.1f;
  f32 rate = 1.0f / duration;
  FRAMETIME = g_unk00a95fe4;
  while (alpha != target) {
    NuFrameBegin();
    alpha = SeekLinearF(alpha, target, rate * FRAMETIME);
    NuRndrBeginScene(1);
    NuRndrClear(0xb00, 0, 1.0f);
    if (FadeLoop_ObjScene != NULL)
      FadeLoop_DrawObj(alpha);
    if (text != NULL) {
      SetQFont2D();
      Text3D(text, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, (u8)(alpha * 0.0),
             (u8)(alpha * 191.0), (u8)(alpha * 255.0));
    }
    if (draw != NULL)
      draw(alpha);
    NuRndrEndScene();
    FRAMETIME = NuFrameEnd();
  }
  if (direction == 1) {
    FadeLoop_ObjScene = NULL;
    FinishLoop(2);
  }
}

// FUNCTION: LEGOBATMAN 0x005a63a0
void Unk_005a63a0(void) {}

// FUNCTION: LEGOBATMAN 0x005a63b0
void Unk_005a63b0(char *unused) {}
