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
#include "emptystring_unk.h"
#include "timer_unk.h"
#include <stddef.h>

// GLOBAL: LEGOBATMAN 0x00967214
extern i32 g_unk00967214;
// GLOBAL: LEGOBATMAN 0x009672e0
u8 g_unk009672e0 = 40;
// GLOBAL: LEGOBATMAN 0x009672e4
u8 g_unk009672e4 = 40;
// GLOBAL: LEGOBATMAN 0x009672e8
u8 g_unk009672e8 = 35;

// FUNCTION: LEGOBATMAN 0x006566a0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00656740
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00656750
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

// FUNCTION: LEGOBATMAN 0x00656770
void *Unk_00656770(i32 size, variptr_u *buf, variptr_u *buf_end) {
  return GameBufferAlloc(buf, buf_end, size);
}

struct Special00656990 {
  u32 v[3];
};

struct World00656990 {
  char pad0[0x140];
  void *current_gscn;
};

int NuSpecialFind(struct nugscn_s *scene, struct nuhspecial_s *out, char *name,
                  i32 unused);
extern "C" void NuSpecialSetVisibility(Special00656990 *special, int visible);

struct SpecialList00656990 {
  char pad0[2];
  char count;
  char pad1[5];
  Special00656990 specials[16];

  void AddHidden(World00656990 *world, char *name);
};

int NuSpecialExistsFn(struct nuhspecial_s *sp);

struct List00656910 {
  char pad1;
  u8 flags0 : 2;
  u8 pad0 : 6;
  char count2;
  char count3;
  char pad4[4];
  Special00656990 a[16];
  struct {
    u8 b0;
    char pad1[7];
    Special00656990 sp;
    char pad14[4];
  } b[16];
  char pad[0x3d0 - 0xc8 - 0x18 * 16];
  f32 f3d0;
  void Reset();
};

struct MtlFlags;
extern void NuMtlDestroy(MtlFlags *material);
struct MtlPair006567a0 {
  char pad0[0x3dc];
  MtlFlags *a;
  MtlFlags *b;
  void Destroy();
};

// FUNCTION: LEGOBATMAN 0x00656790
void __stdcall Unk_00656790(i32 a) {}

// FUNCTION: LEGOBATMAN 0x006567a0
void MtlPair006567a0::Destroy() {
  if (b) {
    NuMtlDestroy(b);
  }
  if (a) {
    NuMtlDestroy(a);
  }
}

struct Colour006567d0 {
  f32 r, g, b;
};

struct NUMTL_P;
struct numtl_s *NuMtlCreate(i32 count);
void NuMtlUpdate(struct numtl_s *mtl);
struct InitMtl;
// GLOBAL: LEGOBATMAN 0x029edb64
extern InitMtl *g_defaultMtl29edb64;

struct NUMTL_P {
  char pad0[0x40];
  u32 flags;
  char pad1[0x54 - 0x44];
  Colour006567d0 col;
  char pad2[0x70 - 0x60];
  f32 f70;
};

struct Entry00656a10 {
  void *id;
  Special00656990 sp;
  u32 pad[2];
};

// WORLDINFO +0x53b4
struct LightningManager {
  char b0;
  u8 flags1;
  char b2;
  char count; // 0x03
  u32 d4;
  char pad8[0xc0];
  u32 c8;
  Entry00656a10 e[32]; // 0xcc
  u32 pad3cc;
  f32 f3d0;
  char pad3d4[8];
  NUMTL_P *m3dc;
  NUMTL_P *m3e0;

  LightningManager();
  void Init();
  static void Lightning_Configure(struct WORLDINFO_s *world, char *buffer);
  int Add(void *id, Special00656990 *sp);
  int AddId(void *id);
};

// FUNCTION: LEGOBATMAN 0x006567d0
void LightningManager::Init() {
  Colour006567d0 white;
  f3d0 = 0.0f;
  b0 = 0;
  flags1 = (flags1 & 0xe0) | 0x20;
  b2 = 0;
  d4 = 0;
  count = 0;
  memset(pad8, 0, 0xc0);
  memset(&c8, 0, 0x300);
  // The original stores blue, then red, then green.
  white.b = 0.25f;
  white.r = 0.25f;
  white.g = 0.25f;
  m3dc = (NUMTL_P *)NuMtlCreate(1);
  m3e0 = (NUMTL_P *)NuMtlCreate(1);
  NuMemCpy((char *)m3dc + 0x40, (char *)g_defaultMtl29edb64 + 0x40, 8);
  NuMemCpy((char *)m3e0 + 0x40, (char *)g_defaultMtl29edb64 + 0x40, 8);
  m3dc->flags = (m3dc->flags & 0xfffffff2) | 2;
  m3dc->f70 = 0.0f;
  m3dc->col = white;
  NuMtlUpdate((struct numtl_s *)m3dc);
  m3e0->flags = (m3e0->flags & 0xfffffff3) | 3;
  m3e0->f70 = 0.0f;
  m3e0->col = white;
  NuMtlUpdate((struct numtl_s *)m3e0);
}

// FUNCTION: LEGOBATMAN 0x00656910
void List00656910::Reset() {
  i32 i;
  flags0 = 0;
  f3d0 = 0.0f;
  pad1 = 0;
  for (i = 0; i < count2; i++) {
    NuSpecialSetVisibility(&a[i], 0);
  }
  for (i = 0; i < count3; i++) {
    b[i].b0 = 0;
    if (NuSpecialExistsFn((struct nuhspecial_s *)&b[i].sp)) {
      NuSpecialSetVisibility(&b[i].sp, 0);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00656990
void SpecialList00656990::AddHidden(World00656990 *world, char *name) {
  if (count < 16) {
    NuSpecialFind((struct nugscn_s *)world->current_gscn,
                  (struct nuhspecial_s *)&specials[count], name, 0);
    NuSpecialSetVisibility(&specials[count], 0);
    count++;
  }
}

// WORLDINFO +0x53b4
#define LIGHTNING_OF(w) (*(SpecialList00656990 **)((u8 *)(w) + 0x53b4))
i32 NuFParGetWord(struct nufpar_s *);
struct WORLDINFO_s *WorldInfo_CurrentlyLoading(void);

struct ParserView {
  char pad0[0x910];
  char *name;
};

struct Obj00656ba0 {
  char pad0[1];
  u8 f0 : 1;
  u8 f1 : 1;
  u8 f2 : 1;
  u8 f3 : 1;
  u8 f4 : 1;
  u8 f5 : 1;
  u8 f6 : 2;
  char pad2[0x3d0 - 2];
  f32 f3d0;
  f32 f3d4;

  void Set(i32 unused, i32 randomise, i32 flag);
};

// FUNCTION: LEGOBATMAN 0x006569e0
int LightningManager::AddId(void *id) {
  if (count >= 32) {
    return 0;
  }
  e[count].id = id;
  count += 1;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00656a10
int LightningManager::Add(void *id, Special00656990 *sp) {
  if (count >= 32) {
    return 0;
  }
  e[count].id = id;
  e[count].sp = *sp;
  NuSpecialSetVisibility(sp, 0);
  count += 1;
  return 1;
}

struct ParticleView {
  u8 b0;
  u8 flags;
  char pad2[0x3c6];
  f32 f3c8;
  char pad3cc[4];
  f32 f3d0;
  f32 f3d4;
  f32 f3d8;
  void Init(i32 flag, i32 bit);
  void Update();
  void SetFlag10(i32 on);
};

struct Pick00656a70 {
  char pad0[2];
  char n;
  char pad3[5];
  char slots[1][12];
  char *Pick();
};

// FUNCTION: LEGOBATMAN 0x00656a70
char *Pick00656a70::Pick() {
  if (n == 0)
    return 0;
  return slots[(int)(NuRandFloat() * n)];
}

struct Obj00656ab0Arg {
  u8 b0;
  char pad1[7];
  Special00656990 sp;
};

struct Obj00656ab0 {
  char pad0[4];
  Special00656990 *special;
  char pad8[0x3c8 - 8];
  f32 f3c8;
  f32 f3cc;

  void Start(Obj00656ab0Arg *arg);
};

// FUNCTION: LEGOBATMAN 0x00656ab0
void Obj00656ab0::Start(Obj00656ab0Arg *arg) {
  if (NuSpecialExistsFn((struct nuhspecial_s *)&arg->sp)) {
    special = &arg->sp;
  }
  NuSpecialSetVisibility(special, 1);
  arg->b0 = 1;
  f3c8 = 0.1f;
  NuRandFloat();
  f3cc = f3c8 - (f64)0.0001f;
}

// FUNCTION: LEGOBATMAN 0x00656b10
void ParticleView::Init(i32 flag, i32 bit) {
  g_unk00967214 = 1;
  u8 r = (u8)(NuRandFloat() * -3.0);
  flags |= 1;
  b0 = (u8)(3 - r);
  if (flag != 0) {
    f32 v = (f32)(NuRandFloat() + 1.5);
    flags |= 8;
    f3d0 = v;
    f3d4 = v;
  }
  flags = (flags & 0xdb) | ((bit & 1) << 5);
}

// FUNCTION: LEGOBATMAN 0x00656ba0
void Obj00656ba0::Set(i32 unused, i32 randomise, i32 flag) {
  f0 = 1;
  g_unk00967214 = 1;
  if (randomise) {
    f32 r = (f32)(NuRandFloat() + 3.5);
    f3 = 1;
    f3d0 = r;
    f3d4 = r;
  }
  f2 = 0;
  f5 = flag;
}

struct Obj00656ce0 {
  u8 b0;
  u8 flags;
  char pad2;
  char count;
  Special00656990 *cur;
  char pad8[0xc8 - 8];
  struct {
    u8 on;
    char pad1[3];
    i32 value;
    Special00656990 sp;
    char pad14[4];
  } e[16];
  char pad248[0x3c8 - 0xc8 - 0x18 * 16];
  f32 f3c8;
  f32 f3cc;
  f32 f3d0;
  f32 f3d4;
  u32 pad3d8;
  void *f3dc;
  void *f3e0;
  i32 Unk_00656c00();
  void Trigger();
  void Unk_00656db0();
  void Unk_00656f60();
};

// FUNCTION: LEGOBATMAN 0x00656c00
i32 Obj00656ce0::Unk_00656c00() {
  if (!b0 && f3c8 <= 0.0f && f3d0 <= 0.0f)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00656c30
void ParticleView::SetFlag10(i32 on) {
  if (on) {
    flags |= 0x10;
  } else {
    flags &= 0xef;
  }
}

extern f32 FRAMETIME;

// FUNCTION: LEGOBATMAN 0x00656c50
void ParticleView::Update() {
  if ((flags & 0x10) && b0 == 0) {
    if (f3c8 <= 0.0f && f3d0 <= 0.0f) {
      if (f3d8 <= 0.0f) {
        f3d8 = (f32)(NuRandFloat() * 10.0 + 5.0);
      } else {
        f32 t = f3d8 - FRAMETIME;
        f3d8 = t;
        if (t <= 0.0f) {
          Init(0, 0);
        }
      }
    }
  }
}

struct World00656ce0Inner {
  char pad0[4];
  char *p4;
};
struct World00656ce0List {
  World00656ce0Inner **items;
  i32 count;
};
struct World00656ce0 {
  char pad0[0x2af0];
  World00656ce0List *list;
};
struct WORLDINFO_s *WorldInfo_CurrentlyActive(void);
void NuRndrRectUV2di(i32 x, i32 y, i32 w, i32 h, f32 u0, f32 v0, f32 u1, f32 v1,
                     u32 colour, void *material);

// FUNCTION: LEGOBATMAN 0x00656ce0
void Obj00656ce0::Trigger() {
  World00656ce0List *list =
      ((World00656ce0 * (*)()) WorldInfo_CurrentlyActive)()->list;
  if (list != 0) {
    i32 n = list->count;
    i32 i = 0;
    if (n > 0) {
      World00656ce0Inner **pp = list->items;
      World00656ce0Inner *w;
      do {
        w = *pp;
        if (w->p4 != 0 && (w->p4[0x88] & 2))
          break;
        i++;
        pp++;
      } while (i < n);
      for (i32 j = 0; j < count; j++) {
        if (e[j].on == 0 && *(f32 *)(w->p4 + 0x90) >= (f32)e[j].value) {
          if (NuSpecialExistsFn((struct nuhspecial_s *)&e[j].sp))
            cur = &e[j].sp;
          NuSpecialSetVisibility(cur, 1);
          e[j].on = 1;
          f3c8 = 0.1f;
          NuRandFloat();
          f3cc = f3c8 - 0.0001f;
        }
      }
    }
  }
}

// Per-frame update of the overlay: runs the particle/trigger updates, then
// steps the fade timers (f3c8 fade-in, f3d0 hold) and the pick visibility.
// FUNCTION: LEGOBATMAN 0x00656db0
void Obj00656ce0::Unk_00656db0() {
  ((ParticleView *)this)->Update();
  Trigger();
  if (g_unk00967214 == 0) {
    ((ParticleView *)this)->Init(1, 1);
  }
  if ((flags & 2) && f3c8 <= 0.0f) {
    f32 r = (f32)(NuRandFloat() + 2.0);
    flags = (flags & 0xfd) | 4;
    f3d0 = r;
    f3d4 = r;
  }
  if (b0 != 0 && f3c8 <= 0.0f && f3d0 <= 0.0f) {
    if (cur != 0) {
      NuSpecialSetVisibility(cur, 0);
      cur = 0;
    }
    if (!(flags & 1)) {
      f32 v = (f32)(NuRandFloat() / 2.5);
      flags &= 0xf7;
      f3d0 = v;
      f3d4 = v;
    } else {
      flags &= 0xfa;
    }
    f3c8 = 0.1f;
    NuRandFloat();
    b0--;
    f3cc = f3c8;
    if (b0 == 0 && (flags & 0x20)) {
      flags |= 2;
    }
    return;
  }
  if (f3d0 > 0.0f) {
    f3d0 = f3d0 - FRAMETIME;
    return;
  }
  if (f3c8 > 0.0f) {
    if (f3c8 == f3cc) {
      cur = (Special00656990 *)((Pick00656a70 *)this)->Pick();
      if (cur != 0) {
        NuSpecialSetVisibility(cur, 1);
      }
    }
    f3c8 = f3c8 - FRAMETIME;
    return;
  }
  if (cur != 0) {
    NuSpecialSetVisibility(cur, 0);
    cur = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00656f60
void Obj00656ce0::Unk_00656f60() {
  if (f3c8 > 0.0f && f3d0 <= 0.0f) {
    f32 s = NuSinApprox((i32)(f3c8 / f3cc * 32768.0));
    u32 a = (u32)(s * 124.0);
    NuRndrRectUV2di(-0x20, -0xc, 0x2814, 0xe08, 0.0f, 0.0f, 1.0f, 1.0f,
                    (((((a << 8) | g_unk009672e8) << 8) | g_unk009672e4) << 8) |
                        g_unk009672e0,
                    f3dc);
  } else if (f3d0 > 0.0f) {
    i32 a;
    if (flags & 8) {
      f32 s = NuCosApprox(-(i32)((1.0 - f3d0 / f3d4) * -32768.0));
      a = (i32)((1.0 - (s + 1.0) * 0.5) * 20.0);
    } else if (flags & 4) {
      f32 s = NuCosApprox(-(i32)(f3d0 / f3d4 * -32768.0));
      a = (i32)((1.0 - (s + 1.0) * 0.5) * 20.0);
    } else {
      a = 0x14;
    }
    NuRndrRectUV2di(-0x20, -0xc, 0x2814, 0xe08, 0.0f, 0.0f, 1.0f, 1.0f,
                    (a << 24) | 0x282828, f3e0);
  }
}

// FUNCTION: LEGOBATMAN 0x00657110
void Unk_00657110(void) {
  ((ParticleView *)LIGHTNING_OF(WorldInfo_CurrentlyLoading()))->flags |= 0x10;
}

// FUNCTION: LEGOBATMAN 0x00657120
void ParseHiddenSpecial(ParserView *parser) {
  if (NuFParGetWord((struct nufpar_s *)parser)) {
    LIGHTNING_OF(WorldInfo_CurrentlyLoading())
        ->AddHidden((World00656990 *)WorldInfo_CurrentlyLoading(),
                    parser->name);
  }
}

typedef struct nufpcomjmp_s {
  char *fn_name;
  void (*fn)(NUFPAR *parser);
} NUFPCOMJMP;
// GLOBAL: LEGOBATMAN 0x00967218
extern NUFPCOMJMP Lightning_ConfigKeywords[];

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);
i32 NuFParPushCom(NUFPAR *parser, void *commands);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);

WORLDINFO_s *WorldInfo_CurrentlyLoading(void);
int NuAToI(const char *s);

#define LM_OF(w) (*(LightningManager **)((u8 *)(w) + 0x53b4))

// FUNCTION: LEGOBATMAN 0x00657160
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
      LM_OF(world)->Add((void *)frame, (Special00656990 *)&special);
      return;
    }
    LightningManager *lm = LM_OF(world);
    if (lm->count < 32) {
      lm->e[lm->count].id = (void *)frame;
      lm->count++;
    }
  }
}

struct LightningMtlView {
  char pad0[0x3dc];
  void *mtl_a;
  void *mtl_b;
  void DestroyMtls();
};

// FUNCTION: LEGOBATMAN 0x00657260
LightningManager::LightningManager() { Init(); }

// FUNCTION: LEGOBATMAN 0x00657270
void LightningMtlView::DestroyMtls() {
  if (mtl_b != NULL) {
    NuMtlDestroy((MtlFlags *)mtl_b);
  }
  if (mtl_a != NULL) {
    NuMtlDestroy((MtlFlags *)mtl_a);
  }
}

// FUNCTION: LEGOBATMAN 0x006572a0
void LightningManager::Lightning_Configure(WORLDINFO_s *world, char *buffer) {
  if (LM_OF(world) == NULL) {
    NUFPAR *parser = NuFParCreateMem("lightning", buffer, 0xffff);
    if (parser != NULL) {
      NuFParPushCom(parser, Lightning_ConfigKeywords);
      while (NuFParGetLine(parser)) {
        if (NuFParGetWord(parser)) {
          if (NuStrICmp(parser->word_buf, "lightning_start") == 0) {
            LightningManager *lm = (LightningManager *)GameBufferAlloc(
                &world->buffer_ptr, &world->buffer_end, 0x3e4);
            LM_OF(world) = lm != NULL ? (lm->Init(), lm) : NULL;
          } else if (NuStrICmp(parser->word_buf, "lightning_end") == 0) {
            break;
          } else if (LM_OF(world) != NULL) {
            NuFParInterpretWord(parser);
          }
        }
      }
      NuFParDestroy(parser);
    }
  }
}
