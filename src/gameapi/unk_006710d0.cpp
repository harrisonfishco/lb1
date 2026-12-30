// gameapi/, file unknown: the screen fade classes (RTTI FadeBase, Fade,
// BlackWipe, StillScreenWipe, CrossFade, BlackCrossFade, StillScreen,
// SpinWipe), 0x6710d0..0x671b30. Slot order from the PC vtables
// (0x869d88..0x869e30): deleting dtor, Init, InitFade, UpdateFade, DrawFade,
// GetFadeType.

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"

// Body in nutrig_unk.h: this TU's copy of the static.
static f32 NuSinApprox(i32 angle);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuCosApprox(i32 angle);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

#include "fade_unk.h"

i32 FRAMES_TO_WAIT = 1;
i32 g_unk00968498 = 1;      // spin wipe mode
i32 g_unk0096849c = 20;     // spin wipe copy count
f32 g_unk009684a0 = 0.005f; // spin wipe delay between copies
f32 g_unk009684a4 = 720.0f; // spin wipe angle in degrees
f32 SPINFADETIME = 1.0f;
i32 g_unk00968550[4] = {-32, -12, 10260,
                        3592}; // cross fade rect: x, y, width, height
i32 wait_till_next_frame = 0;
i32 g_unk00ad29f0 = 0;

struct nuvec_s;

// Raw view of the current area (((FDWORLD_s *)WORLD) + 0x12c).
struct FDAREA_s {
  u8 pad00[0x64];
  u32 flags; // 0x64
};

struct FDWORLD_s {
  u8 pad000[0x12c];
  FDAREA_s *area; // 0x12c
};

struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
extern i32 g_unk00acb070;
extern i32 CUTSTOPGAME;
struct LEVELDATA_s;
extern LEVELDATA_s *TITLES_LDATA;

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void NeedScreenGrab(i32 a);
void DrawSpinScreen(i32 a, f32 t);

extern "C" void DrawFadeScreenWipe(void);
void DrawStillScreen(i32 a);
extern "C" void DrawPauseScreenWipe(void);

struct numtl_s;

void NuRndrRect2di(i32 x, i32 y, i32 w, i32 h, u32 colour, void *mtl);
extern "C" void NuRndrRect(f32 x, f32 y, f32 z, f32 w, f32 h, f32 u0, f32 v0,
                           f32 u1, f32 v1, u32 colour, numtl_s *mtl);

// numtl_s view: the alpha the cross fade writes.
struct FDMTL_s {
  u8 pad00[0x70];
  f32 alpha; // 0x70
};

numtl_s *GetPauseRndrMtl(void); // returns the pause/still-screen material
i32 NuRndrBeginScene(i32 flags);
void NuRndrClear(i32 clear_flags, i32 background_colour, f32 alpha);
void NuRndrGradRectUV2di(i32 x, i32 y, i32 w, i32 h, f32 u0, f32 v0, f32 u1,
                         f32 v1, u32 *colours, numtl_s *material);
void NuRndrEndScene();

extern numtl_s *g_unk00a97cf0; // fade material
extern i32 g_unk00a97d34;

void FUN_0071b8c0(i32 *pos, f32 *uv, i32 count, u32 colour, void *material);

struct Unk_00670d10_s {
  u8 unk_00[0x34];
  i32 value; // 0x34
  i32 Get();
};

i32 Unk_00670d10_s::Get() { return value; }

void SetFramesToWait(u32 frames) { FRAMES_TO_WAIT = frames; }

void FadeSystem_PlayWipeSfx() {
  FDAREA_s *area = ((FDWORLD_s *)WORLD)->area;
  if (((FDWORLD_s *)WORLD)->area == 0)
    return;
  if ((((FDWORLD_s *)WORLD)->area->flags & 0x1000000) && g_unk00acb070 != 0)
    return;
  if (CUTSTOPGAME != 0)
    return;
  if (((FDWORLD_s *)WORLD)->area->flags & 0xe0)
    return;
  if (((FDWORLD_s *)WORLD)->area == (FDAREA_s *)TITLES_LDATA)
    return;
  GameAudio_PlaySfx(0x40, 0, 0, 0);
}

void DrawStillScreenWithAlpha(i32 clear, f32 alpha) {
  FDMTL_s *mtl = (FDMTL_s *)GetPauseRndrMtl();
  mtl->alpha = alpha;
  NuRndrBeginScene(1);
  if (clear != 0)
    NuRndrClear(0x500, 0, 1.0f);
  i32 colour = ((i32)(alpha * 128.0f) << 24) | 0x808080;
  i32 colours[4] = {colour, colour, colour, colour};
  NuRndrGradRectUV2di(g_unk00968550[0], g_unk00968550[1], g_unk00968550[2],
                      g_unk00968550[3], 0.0f, 0.0f, 1.0f, 1.0f, (u32 *)colours,
                      (numtl_s *)mtl);
  NuRndrEndScene();
}

void DrawCurrentScreenWithAlpha(i32 clear, f32 alpha) {
  NuRndrBeginScene(1);
  if (clear != 0)
    NuRndrClear(0x500, 0, 1.0f);
  NuRndrRect(-48.0f, -28.0f, 1.0f, 10260.0f, 3592.0f, 0.0f, 0.0f, 1.0f, 1.0f,
             (u32)((1.0f - alpha) * 128.0f) << 24, g_unk00a97cf0);
  NuRndrEndScene();
}

void FadeSystem::Init() {
  fades[0] = 0;
  fades[1] = 0;
  fades[2] = 0;
  fades[3] = 0;
  fades[4] = 0;
  fades[5] = 0;
  fades[6] = 0;
  i34 = 1;
  current = -1;
}

extern f32 FRAMETIME;

void FadeSystem::Update() {
  f32 old_fade = fade;
  i32 type = current;
  if (type == -1)
    return;

  fade = fade + rate * FRAMETIME;
  if (fade > 1.0f)
    fade = 1.0f;
  else if (fade < 0.0f)
    fade = 0.0f;

  if (old_fade < 1.0f && fade == 1.0f)
    busy = 1;
  else if (busy != 0)
    --busy;

  if (fades[type] != 0)
    fades[type]->UpdateFade();
  if (fade == 0.0f || fade == 1.0f) {
    if (fade == 0.0f)
      current = -1;
    rate = 0.0f;
  }
}

void FadeSystem::Draw() {
  if (current != -1 && g_unk00ad29f0 == 0 && fades[current] != 0)
    fades[current]->DrawFade();
}

void FadeSystem::SetStage(char stage) {
  flags = stage;
  busy = 0;
  if (current != -1 && fades[current] != 0)
    fades[current]->InitFade();
}

i32 FadeSystem::AddFade(FadeBase *fade) {
  if (fade == 0)
    return 0;
  i32 type = fade->GetFadeType();
  fade->Init(this);
  fades[type] = fade;
  return 1;
}

i32 FadeSystem::SetFade(FADETYPE const &type, u32 frames) {
  i32 t = type.type;
  if (t != -1 && fades[t] != 0) {
    current = t;
    mask = frames;
    return 1;
  }
  current = -1;
  return 0;
}

void Fade::Init(FADEINFO_s *info) { this->info = info; }

void Fade::InitFade() {
  if (info->flags & 1) {
    info->fade = 1.0f;
    info->rate = -1.3333334f;
  } else {
    info->fade = 0.0f;
    info->rate = 2.0f;
  }
}

void Fade::UpdateFade() {}

void Fade::DrawFade() {
  if (info->fade > 0.0f && g_unk00a97cf0 != 0)
    NuRndrRect2di(
        0, 0, 0x2800, 0xe00,
        (u32)(NuCosApprox((i32)((info->fade - 0.0f) * 16384.0f + 49152.0f)) *
              128.0f)
            << 24,
        g_unk00a97cf0);
}

void BlackWipe::Init(FADEINFO_s *info) { this->info = info; }

void BlackWipe::InitFade() {
  i32 old = info->mask;
  if (info->flags & 1) {
    info->fade = 1.0f;
    info->rate = -1.3333334f;
  } else {
    info->fade = 0.0f;
    info->rate = 2.0f;
  }
  do {
    info->mask = 1 << (qrand() / 0x4000);
  } while (info->mask == old);
}

void BlackWipe::UpdateFade() {}

void BlackWipe::DrawFade() { DrawFadeScreenWipe(); }

void StillScreenWipe::Init(FADEINFO_s *info) { this->info = info; }

void StillScreenWipe::InitFade() {
  i32 old = info->mask;
  if (info->flags & 1) {
    info->fade = 1.0f;
    info->rate = -1.3333334f;
    FadeSystem_PlayWipeSfx();
  } else {
    g_unk00a97d34 = 0;
    info->fade = 1.0f;
    info->rate = 2.0f;
    if (FadeSys.i34)
      NeedScreenGrab(1);
    else
      FadeSys.i34 = 1;
    wait_till_next_frame = FRAMES_TO_WAIT;
  }
  do {
    info->mask = 1 << (qrand() / 0x4000);
  } while (info->mask == old);
}

void StillScreenWipe::UpdateFade() {
  if (wait_till_next_frame > 0)
    wait_till_next_frame--;
  if ((info->flags & 2) && wait_till_next_frame == 0)
    g_unk00a97d34 = 1;
}

void StillScreenWipe::DrawFade() {
  if (wait_till_next_frame == 0) {
    if (info->flags & 2)
      DrawStillScreen(1);
    else
      DrawPauseScreenWipe();
  }
}

void CrossFade::Init(FADEINFO_s *info) { this->info = info; }

void CrossFade::InitFade() {
  i32 old = info->mask;
  if (info->flags & 1) {
    info->fade = 1.0f;
    info->rate = -1.3333334f;
    FadeSystem_PlayWipeSfx();
  } else {
    g_unk00a97d34 = 0;
    info->fade = 1.0f;
    info->rate = 2.0f;
    if (FadeSys.i34)
      NeedScreenGrab(1);
    else
      FadeSys.i34 = 1;
    wait_till_next_frame = FRAMES_TO_WAIT;
  }
  do {
    info->mask = 1 << (qrand() / 0x4000);
  } while (info->mask == old);
}

void CrossFade::UpdateFade() {
  if (wait_till_next_frame > 0)
    wait_till_next_frame--;
  if ((info->flags & 2) && wait_till_next_frame == 0)
    g_unk00a97d34 = 1;
}

void CrossFade::DrawFade() {
  if (wait_till_next_frame == 0) {
    if (info->flags & 2) {
      DrawStillScreen(1);
    } else {
      f32 alpha = NuCosApprox((i32)(info->fade * 16384.0f + 32768.0f)) + 1.0f;
      DrawStillScreenWithAlpha(0, alpha);
      g_unk00a97d34 = 0;
    }
  }
}

void BlackCrossFade::Init(FADEINFO_s *info) { this->info = info; }

void BlackCrossFade::InitFade() {
  if (info->flags & 1) {
    info->fade = 1.0f;
    info->rate = -1.3333334f;
    FadeSystem_PlayWipeSfx();
  } else {
    g_unk00a97d34 = 0;
    info->fade = 0.0f;
    info->rate = 2.0f;
    if (FadeSys.i34)
      NeedScreenGrab(1);
    else
      FadeSys.i34 = 1;
    wait_till_next_frame = FRAMES_TO_WAIT;
  }
}

void BlackCrossFade::UpdateFade() {
  if (wait_till_next_frame > 0)
    wait_till_next_frame--;
  if ((info->flags & 2) && wait_till_next_frame == 0)
    g_unk00a97d34 = 1;
}

void BlackCrossFade::DrawFade() {
  if (wait_till_next_frame == 0) {
    if (info->flags & 2) {
      g_unk00a97d34 = 0;
      f32 alpha =
          1.0f - (NuCosApprox((i32)(info->fade * 16384.0f + 32768.0f)) + 1.0f);
      DrawCurrentScreenWithAlpha(0, alpha);
    } else {
      g_unk00a97d34 = 0;
      f32 alpha =
          1.0f - (NuCosApprox((i32)(info->fade * 16384.0f + 32768.0f)) + 1.0f);
      DrawCurrentScreenWithAlpha(0, alpha);
    }
  }
}

void StillScreen::Init(FADEINFO_s *info) { this->info = info; }

void StillScreen::InitFade() {
  i32 old = info->mask;
  if (info->flags & 1) {
    info->fade = 0.0f;
    info->rate = 0.0f;
  } else {
    info->fade = 1.0f;
    info->rate = 2.0f;
    NeedScreenGrab(1);
    wait_till_next_frame = FRAMES_TO_WAIT;
  }
  do {
    info->mask = 1 << (qrand() / 0x4000);
  } while (info->mask == old);
}

void StillScreen::UpdateFade() {
  if (info->flags & 2)
    g_unk00a97d34 = 1;
}

void StillScreen::DrawFade() {
  if (wait_till_next_frame == 0) {
    if (info->flags & 2)
      DrawStillScreen(1);
    else
      DrawPauseScreenWipe();
  } else {
    wait_till_next_frame--;
  }
}

void DrawSpinScreen(i32 clear, f32 t) {
  FDMTL_s *mtl = (FDMTL_s *)GetPauseRndrMtl();
  NuRndrBeginScene(1);
  if (clear != 0)
    NuRndrClear(0x500, 0, 1.0f);
  NuRndrRect2di(0, 0, 0x2800, 0xe00, 0x80000000, 0);
  i32 pos[8];
  f32 uv[8] = {0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f};
  t = NuCosApprox((i32)(t * 16384.0 + 32768.0)) + 1.0;
  i32 x, y, w, h;
  for (i32 i = g_unk0096849c; i > 0; i--) {
    f32 f = t - (f32)i * g_unk009684a0;
    f32 s = 1.0f - f;
    if (g_unk00968498 == 1) {
      x = -320 - (i32)(f * -320.0);
      y = -112 - (i32)(f * -112.0);
      w = (i32)(s * 640.0);
      h = (i32)(s * 224.0);
    } else if (g_unk00968498 == 2) {
      x = -320;
      y = -112;
      w = 640;
      h = 224;
    }
    i32 angle = (i32)(f * g_unk009684a4 * 65536.0 / 360.0);
    f32 c = NuCosApprox(angle);
    f32 sn = NuSinApprox(angle);
    pos[0] = (i32)((f32)x * c - (f32)y * sn + 320.0);
    pos[1] = (i32)((f32)x * sn + (f32)y * c + 112.0);
    pos[2] = (i32)((f32)(x + w) * c - (f32)y * sn + 320.0);
    pos[3] = (i32)((f32)(x + w) * sn + (f32)y * c + 112.0);
    pos[4] = (i32)((f32)x * c - (f32)(y + h) * sn + 320.0);
    pos[5] = (i32)((f32)x * sn + (f32)(y + h) * c + 112.0);
    pos[6] = (i32)((f32)(x + w) * c - (f32)(y + h) * sn + 320.0);
    pos[7] = (i32)((f32)(x + w) * sn + (f32)(y + h) * c + 112.0);
    for (i32 k = 0; k < 8; k++)
      pos[k] <<= 4;
    mtl->alpha = 1.0f - (f32)i * 0.1f;
    FUN_0071b8c0(pos, uv, 4, ((0x80u / i) << 24) | 0x808080, mtl);
  }
  NuRndrEndScene();
}

void SpinWipe::Init(FADEINFO_s *info) { this->info = info; }

void SpinWipe::InitFade() {
  i32 old = info->mask;
  if (info->flags & 1) {
    info->fade = 1.0f;
    info->rate = -2.0f;
    FadeSystem_PlayWipeSfx();
  } else {
    g_unk00a97d34 = 0;
    info->fade = 0.0f;
    info->rate = 1.0f / SPINFADETIME;
    if (FadeSys.i34)
      NeedScreenGrab(1);
    else
      FadeSys.i34 = 1;
    wait_till_next_frame = FRAMES_TO_WAIT;
  }
  do {
    info->mask = 1 << (qrand() / 0x4000);
  } while (info->mask == old);
}

void SpinWipe::UpdateFade() {
  if (wait_till_next_frame > 0)
    wait_till_next_frame--;
  if ((info->flags & 2) && wait_till_next_frame == 0)
    g_unk00a97d34 = 1;
}

void SpinWipe::DrawFade() {
  if (wait_till_next_frame == 0) {
    if (info->flags & 2)
      DrawSpinScreen(1, info->fade);
    else
      DrawFadeScreenWipe();
  }
}
