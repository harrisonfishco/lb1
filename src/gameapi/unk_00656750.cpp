// gameapi/unk_00656750.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "cutscene/cutinfo_unk.h"
#include "cutscene/cutload_unk.h"
#include "emptystring_unk.h"
#include "lightningmanager_unk.h"
#include "timer_unk.h"
#include <stddef.h>

extern i32 g_unk00967214;
u8 g_unk009672e0 = 40;
u8 g_unk009672e4 = 40;
u8 g_unk009672e8 = 35;

static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

void *Unk_00656770(i32 size, variptr_u *buf, variptr_u *buf_end) {
  return GameBufferAlloc(buf, buf_end, size);
}

int NuSpecialFind(struct nugscn_s *scene, struct nuhspecial_s *out, char *name,
                  i32 unused);
extern "C" void NuSpecialSetVisibility(nuhspecial_s *special, int visible);

int NuSpecialExistsFn(struct nuhspecial_s *sp);

extern void NuMtlDestroy(struct MtlFlags *material);

void __stdcall Unk_00656790(i32 a) {}

void LightningManager::Destroy() {
  if (mtl_b) {
    NuMtlDestroy((struct MtlFlags *)mtl_b);
  }
  if (mtl_a) {
    NuMtlDestroy((struct MtlFlags *)mtl_a);
  }
}

struct Colour006567d0 {
  f32 r, g, b;
};

struct NUMTL_P;
struct numtl_s *NuMtlCreate(i32 count);
void NuMtlUpdate(struct numtl_s *mtl);
struct InitMtl;
extern InitMtl *g_defaultMtl29edb64;

struct NUMTL_P {
  char pad0[0x40];
  u32 flags;
  char pad1[0x54 - 0x44];
  Colour006567d0 col;
  char pad2[0x70 - 0x60];
  f32 f70;
};

void LightningManager::Init() {
  Colour006567d0 white;
  hold_time = 0.0f;
  strikes = 0;
  flags = (flags & 0xe0) | 0x20;
  special_count = 0;
  special = 0;
  cut_strike_count = 0;
  memset(specials, 0, 0xc0);
  memset(cut_strikes, 0, 0x300);
  // The original stores blue, then red, then green.
  white.b = 0.25f;
  white.r = 0.25f;
  white.g = 0.25f;
  mtl_a = NuMtlCreate(1);
  mtl_b = NuMtlCreate(1);
  NuMemCpy((char *)mtl_a + 0x40, (char *)g_defaultMtl29edb64 + 0x40, 8);
  NuMemCpy((char *)mtl_b + 0x40, (char *)g_defaultMtl29edb64 + 0x40, 8);
  ((NUMTL_P *)mtl_a)->flags = (((NUMTL_P *)mtl_a)->flags & 0xfffffff2) | 2;
  ((NUMTL_P *)mtl_a)->f70 = 0.0f;
  ((NUMTL_P *)mtl_a)->col = white;
  NuMtlUpdate(mtl_a);
  ((NUMTL_P *)mtl_b)->flags = (((NUMTL_P *)mtl_b)->flags & 0xfffffff3) | 3;
  ((NUMTL_P *)mtl_b)->f70 = 0.0f;
  ((NUMTL_P *)mtl_b)->col = white;
  NuMtlUpdate(mtl_b);
}

void LightningManager::Reset() {
  i32 i;
  low2 = 0;
  hold_time = 0.0f;
  strikes = 0;
  for (i = 0; i < special_count; i++) {
    NuSpecialSetVisibility(&specials[i], 0);
  }
  for (i = 0; i < cut_strike_count; i++) {
    cut_strikes[i].on = 0;
    if (NuSpecialExistsFn(&cut_strikes[i].sp)) {
      NuSpecialSetVisibility(&cut_strikes[i].sp, 0);
    }
  }
}

void LightningManager::AddHidden(WORLDINFO_s *world, char *name) {
  if (special_count < 16) {
    NuSpecialFind(world->current_gscn, &specials[special_count], name, 0);
    NuSpecialSetVisibility(&specials[special_count], 0);
    special_count++;
  }
}

i32 NuFParGetWord(struct nufpar_s *);
struct WORLDINFO_s *WorldInfo_CurrentlyLoading(void);

int LightningManager::AddId(void *frame) {
  if (cut_strike_count >= 32) {
    return 0;
  }
  cut_strikes[cut_strike_count].frame = (i32)frame;
  cut_strike_count += 1;
  return 1;
}

int LightningManager::Add(void *frame, nuhspecial_s *sp) {
  if (cut_strike_count >= 32) {
    return 0;
  }
  cut_strikes[cut_strike_count].frame = (i32)frame;
  cut_strikes[cut_strike_count].sp = *sp;
  NuSpecialSetVisibility(sp, 0);
  cut_strike_count += 1;
  return 1;
}

nuhspecial_s *LightningManager::Pick() {
  if (special_count == 0)
    return 0;
  return &specials[(int)(NuRandFloat() * special_count)];
}

void LightningManager::Start(LIGHTNINGCUTSTRIKE *strike) {
  if (NuSpecialExistsFn(&strike->sp)) {
    special = &strike->sp;
  }
  NuSpecialSetVisibility(special, 1);
  strike->on = 1;
  flash_time = 0.1f;
  NuRandFloat();
  flash_duration = flash_time - (f64)0.0001f;
}

void LightningManager::Strike(i32 hold, i32 bit) {
  g_unk00967214 = 1;
  u8 r = (u8)(NuRandFloat() * -3.0);
  flags |= 1;
  strikes = (u8)(3 - r);
  if (hold != 0) {
    f32 v = (f32)(NuRandFloat() + 1.5);
    flags |= 8;
    hold_time = v;
    hold_duration = v;
  }
  flags = (flags & 0xdb) | ((bit & 1) << 5);
}

void LightningManager::Set(i32 unused, i32 randomise, i32 flag) {
  b0 = 1;
  g_unk00967214 = 1;
  if (randomise) {
    f32 r = (f32)(NuRandFloat() + 3.5);
    b3 = 1;
    hold_time = r;
    hold_duration = r;
  }
  b2 = 0;
  b5 = flag;
}

i32 LightningManager::IsIdle() {
  if (!strikes && flash_time <= 0.0f && hold_time <= 0.0f)
    return 1;
  return 0;
}

void LightningManager::SetAutomatic(i32 on) {
  if (on) {
    flags |= 0x10;
  } else {
    flags &= 0xef;
  }
}

extern f32 FRAMETIME;

void LightningManager::UpdateAutomatic() {
  if ((flags & 0x10) && strikes == 0) {
    if (flash_time <= 0.0f && hold_time <= 0.0f) {
      if (wait_time <= 0.0f) {
        wait_time = (f32)(NuRandFloat() * 10.0 + 5.0);
      } else {
        f32 t = wait_time - FRAMETIME;
        wait_time = t;
        if (t <= 0.0f) {
          Strike(0, 0);
        }
      }
    }
  }
}

struct WORLDINFO_s *WorldInfo_CurrentlyActive(void);
void NuRndrRectUV2di(i32 x, i32 y, i32 w, i32 h, f32 u0, f32 v0, f32 u1, f32 v1,
                     u32 colour, void *material);

void LightningManager::Trigger() {
  cutsys_s *list = WorldInfo_CurrentlyActive()->cutscene_sys;
  if (list != 0) {
    i32 n = list->count;
    i32 i = 0;
    if (n > 0) {
      CUTINFO **pp = list->records;
      CUTINFO *w;
      do {
        w = *pp;
        if (w->instance != 0 && w->instance->playing)
          break;
        i++;
        pp++;
      } while (i < n);
      for (i32 j = 0; j < cut_strike_count; j++) {
        if (cut_strikes[j].on == 0 &&
            w->instance->current_frame >= (f32)cut_strikes[j].frame) {
          if (NuSpecialExistsFn(&cut_strikes[j].sp))
            special = &cut_strikes[j].sp;
          NuSpecialSetVisibility(special, 1);
          cut_strikes[j].on = 1;
          flash_time = 0.1f;
          NuRandFloat();
          flash_duration = flash_time - 0.0001f;
        }
      }
    }
  }
}

// Per-frame update of the overlay: runs the particle/trigger updates, then
// steps the fade timers (f3c8 fade-in, f3d0 hold) and the pick visibility.
void LightningManager::Update() {
  UpdateAutomatic();
  Trigger();
  if (g_unk00967214 == 0) {
    Strike(1, 1);
  }
  if ((flags & 2) && flash_time <= 0.0f) {
    f32 r = (f32)(NuRandFloat() + 2.0);
    flags = (flags & 0xfd) | 4;
    hold_time = r;
    hold_duration = r;
  }
  if (strikes != 0 && flash_time <= 0.0f && hold_time <= 0.0f) {
    if (special != 0) {
      NuSpecialSetVisibility(special, 0);
      special = 0;
    }
    if (!(flags & 1)) {
      f32 v = (f32)(NuRandFloat() / 2.5);
      flags &= 0xf7;
      hold_time = v;
      hold_duration = v;
    } else {
      flags &= 0xfa;
    }
    flash_time = 0.1f;
    NuRandFloat();
    strikes--;
    flash_duration = flash_time;
    if (strikes == 0 && (flags & 0x20)) {
      flags |= 2;
    }
    return;
  }
  if (hold_time > 0.0f) {
    hold_time = hold_time - FRAMETIME;
    return;
  }
  if (flash_time > 0.0f) {
    if (flash_time == flash_duration) {
      special = Pick();
      if (special != 0) {
        NuSpecialSetVisibility(special, 1);
      }
    }
    flash_time = flash_time - FRAMETIME;
    return;
  }
  if (special != 0) {
    NuSpecialSetVisibility(special, 0);
    special = 0;
  }
}

void LightningManager::Render() {
  if (flash_time > 0.0f && hold_time <= 0.0f) {
    f32 s = NuSinApprox((i32)(flash_time / flash_duration * 32768.0));
    u32 a = (u32)(s * 124.0);
    NuRndrRectUV2di(-0x20, -0xc, 0x2814, 0xe08, 0.0f, 0.0f, 1.0f, 1.0f,
                    (((((a << 8) | g_unk009672e8) << 8) | g_unk009672e4) << 8) |
                        g_unk009672e0,
                    mtl_a);
  } else if (hold_time > 0.0f) {
    i32 a;
    if (flags & 8) {
      f32 s = NuCosApprox(-(i32)((1.0 - hold_time / hold_duration) * -32768.0));
      a = (i32)((1.0 - (s + 1.0) * 0.5) * 20.0);
    } else if (flags & 4) {
      f32 s = NuCosApprox(-(i32)(hold_time / hold_duration * -32768.0));
      a = (i32)((1.0 - (s + 1.0) * 0.5) * 20.0);
    } else {
      a = 0x14;
    }
    NuRndrRectUV2di(-0x20, -0xc, 0x2814, 0xe08, 0.0f, 0.0f, 1.0f, 1.0f,
                    (a << 24) | 0x282828, mtl_b);
  }
}

void Unk_00657110(void) {
  WorldInfo_CurrentlyLoading()->lightning->flags |= 0x10;
}

void ParseHiddenSpecial(NUFPAR *parser) {
  if (NuFParGetWord(parser)) {
    WorldInfo_CurrentlyLoading()->lightning->AddHidden(
        WorldInfo_CurrentlyLoading(), parser->word_buf);
  }
}

typedef struct nufpcomjmp_s {
  char *fn_name;
  void (*fn)(NUFPAR *parser);
} NUFPCOMJMP;
extern NUFPCOMJMP Lightning_ConfigKeywords[];

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);
i32 NuFParPushCom(NUFPAR *parser, void *commands);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);

WORLDINFO_s *WorldInfo_CurrentlyLoading(void);
int NuAToI(const char *s);

void LMC_AddCutSceneStrike(NUFPAR *parser) {
  nuhspecial_s special;
  WORLDINFO_s *world = WorldInfo_CurrentlyLoading();
  i32 frame = -1;
  char *special_name = NULL;
  while (NuFParGetWord(parser)) {
    if (NuStrIStr(parser->word_buf, "frame") != NULL)
      frame = NuAToI(parser->word_buf + NuStrLen("frame "));
    else if (NuStrIStr(parser->word_buf, "special") != NULL)
      special_name = parser->word_buf + NuStrLen("special ");
  }
  if (frame != -1) {
    if (special_name != NULL) {
      NuSpecialFind(world->current_gscn, &special, special_name, 0);
      world->lightning->Add((void *)frame, &special);
      return;
    }
    LightningManager *lm = world->lightning;
    if (lm->cut_strike_count < 32) {
      lm->cut_strikes[lm->cut_strike_count].frame = frame;
      lm->cut_strike_count++;
    }
  }
}

LightningManager::LightningManager() { Init(); }

void LightningManager::DestroyMtls() {
  if (mtl_b != NULL) {
    NuMtlDestroy((struct MtlFlags *)mtl_b);
  }
  if (mtl_a != NULL) {
    NuMtlDestroy((struct MtlFlags *)mtl_a);
  }
}

void LightningManager::Lightning_Configure(WORLDINFO_s *world, char *buffer) {
  if (world->lightning == NULL) {
    NUFPAR *parser = NuFParCreateMem("lightning", buffer, 0xffff);
    if (parser != NULL) {
      NuFParPushCom(parser, Lightning_ConfigKeywords);
      while (NuFParGetLine(parser)) {
        if (NuFParGetWord(parser)) {
          if (NuStrICmp(parser->word_buf, "lightning_start") == 0) {
            LightningManager *lm = (LightningManager *)GameBufferAlloc(
                &world->buffer_ptr, &world->buffer_end,
                sizeof(LightningManager));
            world->lightning = lm != NULL ? (lm->Init(), lm) : NULL;
          } else if (NuStrICmp(parser->word_buf, "lightning_end") == 0) {
            break;
          } else if (world->lightning != NULL) {
            NuFParInterpretWord(parser);
          }
        }
      }
      NuFParDestroy(parser);
    }
  }
}
