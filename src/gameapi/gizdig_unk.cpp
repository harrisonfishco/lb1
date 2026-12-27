// gameapi/gizdig_unk.cpp: dig gizmo sound configuration (GizDigSFX_*);
// file name unproven.

#include "../batman/worldinfo_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "area_unk.h"
#include "gameanim_unk.h"
#include "gizmo_unk.h"
#include "timer_unk.h"
// The gizmo callbacks (Mac GizDigs_* / GizmoDig_*), named by their
// RegisterGizmo 0x63c750 slot.

#include "../batman/leveldata_unk.h"
#include "../nu2api/numath/numtx.h"
#include "gamecamera_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct nufpcomjmp_s {
  char *fn_name;
  void (*fn)(NUFPAR *parser);
} NUFPCOMJMP;
struct GIZDIG_s {
  char name[0x10];  // 0x00
  nuvec_s position; // 0x10
  u8 pad1c[0x28 - 0x1c];
  nuvec_s v28;             // 0x28
  GAMEANIMSET_s *anim_set; // 0x34
  void *p38;               // 0x38
  void *p3c;               // 0x3c
  void *p40;               // 0x40
  f32 f44;                 // 0x44
  f32 f48;                 // 0x48
  f32 f4c;                 // 0x4c
  u8 pad50[0x58 - 0x50];
  u32 flags58; // 0x58
  u8 pad5c[0x70 - 0x5c];
  u16 u70; // 0x70
  u16 u72; // 0x72
  u16 u74; // 0x74
  u16 u76; // 0x76
  u8 pad78[0x7a - 0x78];
  i16 sfx_process; // 0x7a
  i16 s7c;         // 0x7c, resolved in PostLoad when flags bit 11 is set
  u16 score;       // 0x7e
  i16 s80;         // 0x80
  i16 s82;         // 0x82
  nuvec_s v84;     // 0x84
  f32 f90;         // 0x90
  u8 pad94[0x98 - 0x94];
  u8 b98; // 0x98
  u8 pad99[0x9c - 0x99];
  union {
    u32 flags; // 0x9c
    struct {
      u32 active : 1;  // bit 0
      u32 visible : 1; // bit 1
    };
  };
};
struct Unk0063d1f0Target {
  GIZDIG_s *dig;       // 0x00
  GAMEANIMOBJ_s *anim; // 0x04
  f32 distance;        // 0x08
  i32 index;           // 0x0c
};
void GizDigSFX_completesfx(NUFPAR *parser);
void GizDigSFX_digname(NUFPAR *parser);
void GizDigSFX_processsfx(NUFPAR *parser);
void GizDigSFX_returnsfx(NUFPAR *parser);

// GLOBAL: LEGOBATMAN 0x009656d4
f32 g_unk009656d4 = 2.0f;
// GLOBAL: LEGOBATMAN 0x009656d8
i32 dig_gizmotype_id = -1;
// GLOBAL: LEGOBATMAN 0x009656e0
i32 GizDigSFX_load_version = 99999;
// GLOBAL: LEGOBATMAN 0x009656e4
NUFPCOMJMP GizDigSFX_ConfigKeywords[5] = {
    {"digname", GizDigSFX_digname},
    {"processsfx", GizDigSFX_processsfx},
    {"completesfx", GizDigSFX_completesfx},
    {"returnsfx", GizDigSFX_returnsfx}};
// GLOBAL: LEGOBATMAN 0x0096570c
f32 g_unk0096570c = 1.5f;
// GLOBAL: LEGOBATMAN 0x00965710
nuvec_s g_unk00965710 = {0.1f, 0.0f, 0.2f};
// GLOBAL: LEGOBATMAN 0x009657c0
f32 g_unk009657c0 = 5.0f;
// GLOBAL: LEGOBATMAN 0x009657c4
f32 g_unk009657c4 = 25.0f;
// GLOBAL: LEGOBATMAN 0x00aced18
f32 g_unk00aced18 = 0.0f;
// GLOBAL: LEGOBATMAN 0x00aced20
GIZDIG_s *GizDigSFX_dig = 0;
// GLOBAL: LEGOBATMAN 0x00aced24
WORLDINFO_s *GizDigSFX_worldinfo = 0;
// GLOBAL: LEGOBATMAN 0x00acedd8
Unk0063d1f0Target g_unk00acedd8[384] = {0};
// GLOBAL: LEGOBATMAN 0x00ad05d8
char ZeroRTL[0x2ec] = {0}; // an RTL_DATA of zeros

// GLOBAL: LEGOBATMAN 0x00a96060
extern TIMER_s g_unk00a96060;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0063ae60
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x0063ae80
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0063af20
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0063af30
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

extern "C" void *memset(void *dst, int value, unsigned int size);

struct Unk0063af50Obj {
  u8 pad0[0xb90];
  void *fb90;
};

// FUNCTION: LEGOBATMAN 0x0063af50
void Unk_0063af50(Unk0063af50Obj *obj) {
  if (obj->fb90) {
    memset(obj->fb90, 0, 0x630);
  }
}

struct GIZDIGSYS_s {
  GIZDIG_s *digs; // 0x00
  void *p4;       // 0x04
  void *p8;       // 0x08
  u16 max;        // 0x0c
  u16 count;      // 0x0e
  u16 u10;        // 0x10
  u16 u12;        // 0x12
  void *pool;     // 0x14
  void *p18;      // 0x18
};

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);
i32 NuFParPushCom(nufpar_s *parser, void *commands);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParPopCom(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
char *NuSpecialGetName(nuhspecial_s *sp);
extern "C" i32 GetSfxId(char *name);

// FUNCTION: LEGOBATMAN 0x0063af70
static GIZDIG_s *GizDigFindByNameUnk0063af70(WORLDINFO_s *world, char *name) {
  GIZDIGSYS_s *system = world->giz_dig_sys;
  if (system != 0) {
    GIZDIG_s *dig = system->digs;
    for (i32 i = 0; i < system->count; i++, dig++) {
      if (dig->anim_set != 0) {
        for (GAMEANIMOBJ_s *object = dig->anim_set->objects; object != 0;
             object = object->next) {
          char *special_name = NuSpecialGetName(&object->special);
          if (special_name != 0 && NuStrICmp(name, special_name) == 0)
            return dig;
        }
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0063afe0
void GizDigSFX_digname(NUFPAR *parser) {
  GizDigSFX_dig = 0;
  if (NuFParGetWord(parser))
    GizDigSFX_dig =
        GizDigFindByNameUnk0063af70(GizDigSFX_worldinfo, parser->word_buf);
}

// FUNCTION: LEGOBATMAN 0x0063b020
void GizDigSFX_processsfx(NUFPAR *parser) {
  if (GizDigSFX_dig != 0 && NuFParGetWord(parser) &&
      GizDigSFX_dig->sfx_process == -1)
    GizDigSFX_dig->sfx_process = GetSfxId(parser->word_buf);
}

// FUNCTION: LEGOBATMAN 0x0063b070
void GizDigSFX_completesfx(NUFPAR *parser) {}

// FUNCTION: LEGOBATMAN 0x0063b080
void GizDigSFX_returnsfx(NUFPAR *parser) {}

// FUNCTION: LEGOBATMAN 0x0063b090
void GizDigSFX_Configure(WORLDINFO_s *world, char *config) {
  if (GizDigSFX_load_version >= 1 || world == 0 || world->giz_dig_sys == 0 ||
      world->giz_dig_sys->count == 0)
    return;
  GizDigSFX_dig = 0;
  GizDigSFX_worldinfo = world;
  NUFPAR *parser = NuFParCreateMem("digSFX", config, 0xffff);
  if (parser == 0)
    return;
  NuFParPushCom(parser, GizDigSFX_ConfigKeywords);
  i32 inside = 0;
  while (NuFParGetLine(parser)) {
    while (NuFParGetWord(parser)) {
      if (inside) {
        if (NuStrICmp(parser->word_buf, "digsfx_end") == 0) {
          inside = 0;
        } else {
          NuFParInterpretWord(parser);
        }
      } else if (NuStrICmp(parser->word_buf, "digsfx_start") == 0) {
        inside = 1;
      }
    }
  }
  NuFParPopCom(parser);
  NuFParDestroy(parser);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_gizdig_unk(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

typedef struct GIZDIGPROGRESS_s {
  u32 active[4];  // 0x00
  u32 visible[4]; // 0x10
  u32 a20[4];     // 0x20, flags bit 10
  u32 a30[4];     // 0x30, flags bit 12
  u32 a40[4];     // 0x40, flags bit 15
} GIZDIGPROGRESS;

// GLOBAL: LEGOBATMAN 0x009604cc
extern i32 g_unk009604cc; // the dig special move

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
void AddLevelSfxFromId(i32 sfx_id, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);
void GameAnimSet_SetVisibility(GAMEANIMSET_s *parts, i32 visible);
i32 GameAnimSet_JumpToStart(GAMEANIMSET_s *parts);
void GameAnimSet_EvaluateState(GAMEANIMSET_s *parts);
struct GAMEANIMOBJPOOL_s;
union variptr_u;
GAMEANIMOBJPOOL_s *GameAnimSet_CreateObjectPool(variptr_u *buf,
                                                variptr_u *buf_end, i32 a,
                                                i32 count);
GAMEANIMSET_s *GameAnimSet_Create(variptr_u *buf, variptr_u *buf_end,
                                  GAMEANIMOBJPOOL_s *pool,
                                  GAMEANIMSYS_s *anim_sys);
i32 GizmoBlowupGetTypeFromNameTableId(WORLDINFO_s *world, i32 id);

extern "C" i32 EdFileReadInt(void);
extern "C" char EdFileReadChar(void);
extern "C" i16 EdFileReadShort(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);
i32 GizmoFileReadGameAnimSet(GAMEANIMSET *set, char *world,
                             void (*read_data)(GAMEANIMOBJ *, u8), u8 version,
                             char *prefix, char *suffix);
i32 GizmoBlowupGetNameTableId(char *name);
i32 GizmoFileReadName(char *name);
void GizDigUnk0063b1e0(GIZDIG_s *dig);

// FUNCTION: LEGOBATMAN 0x0063b1a0
static char *CopyUntilUnderscore(char *dst, const char *src, i32 max) {
  char *ret = dst;
  i32 i = 0;
  if (dst == 0 || src == 0) {
    return 0;
  }
  do {
    i32 prev = i;
    i++;
    if (prev >= max - 1) {
      break;
    }
    char c = *src;
    *dst = c;
    dst++;
    src++;
    if (c == '_') {
      break;
    }
  } while (*src != 0);
  return ret;
}

// FUNCTION: LEGOBATMAN 0x0063b1e0
void GizDigUnk0063b1e0(GIZDIG_s *dig) {
  char buf[0x40];
  if (dig != NULL && (*(u8 *)((char *)dig + 0x58) & 0x40)) {
    void **node = *(void ***)(*(char **)((char *)dig + 0x34) + 0x24);
    for (; node != NULL; node = (void **)*node) {
      char *name = NuSpecialGetName((nuhspecial_s *)(node + 1));
      if (name != NULL) {
        memset(buf, 0, 0x40);
        if (CopyUntilUnderscore(buf, name, 0x40) != NULL) {
          NuStrCat(buf, "b");
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0063b270
static void edgizdig_ReadAnimSetData(GAMEANIMOBJ_s *object, u8 version) {
  if (object == NULL)
    return;
  u32 fallback[0x33];
  u16 *data = (u16 *)object->object_data;
  if (data == NULL)
    data = (u16 *)fallback;
  data[0] = EdFileReadShort();
}

// FUNCTION: LEGOBATMAN 0x0063b2a0
i32 GizDigs_Load(void *world_ptr, void *sys_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  GIZDIGSYS_s *sys = (GIZDIGSYS_s *)sys_ptr;
  char blowup_name[32];
  char sfx_name[64];
  i32 total = 0;
  u8 version = EdFileReadChar();
  GizDigSFX_load_version = version;
  sys->count = EdFileReadShort();
  if (sys->count != 0) {
    GIZDIG_s *dig = sys->digs;
    for (i32 i = 0; i < sys->count; i++, dig++) {
      EdFileRead(dig->name, 0x10);
      EdFileReadNuVec(&dig->position);
      if (version >= 17)
        EdFileReadNuVec(&dig->v28);
      dig->f44 = EdFileReadFloat();
      dig->flags58 = EdFileReadInt();
      GizmoFileReadGameAnimSet(dig->anim_set, (char *)world,
                               edgizdig_ReadAnimSetData, version, "GizDig",
                               dig->name);
      dig->f48 = EdFileReadFloat();
      dig->f4c = EdFileReadFloat();
      dig->s7c = -1;
      i32 len = EdFileReadChar();
      if (len != 0) {
        EdFileRead(blowup_name, len);
        dig->s7c = GizmoBlowupGetNameTableId(blowup_name);
        if (dig->s7c != -1)
          dig->flags |= 0x800;
      }
      dig->score = EdFileReadShort();
      dig->s80 = EdFileReadShort();
      dig->s82 = EdFileReadShort();
      EdFileReadNuVec(&dig->v84);
      dig->f90 = EdFileReadFloat();
      dig->sfx_process = -1;
      if (GizmoFileReadName(sfx_name))
        dig->sfx_process = GetSfxId(sfx_name);
      dig->u74 = EdFileReadShort();
      dig->u76 = EdFileReadShort();
      if (version >= 18)
        dig->u72 = EdFileReadShort();
      if (dig->flags58 & 0x40)
        GizDigUnk0063b1e0(dig);
      dig->b98 = 0;
      dig->p38 = &((void **)sys->p18)[total];
      for (GAMEANIMOBJ_s *obj = dig->anim_set->objects; obj != NULL;
           obj = obj->next) {
        if (obj->animation != NULL && obj->instance_anim != NULL) {
          ((void **)dig->p38)[dig->b98] = obj;
          dig->b98++;
          total++;
        }
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0063b4c0
void GizDigs_PostLoad(void *world, void *sys_ptr) {
  GIZDIGSYS_s *sys = (GIZDIGSYS_s *)sys_ptr;
  if (sys == NULL)
    return;
  GIZDIG_s *dig = sys->digs;
  for (i32 i = 0; i < sys->count; i++, dig++) {
    if (dig->flags & 0x800) {
      dig->s7c =
          GizmoBlowupGetTypeFromNameTableId((WORLDINFO_s *)world, dig->s7c);
      dig->flags &= ~0x800;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0063b520
void GizDigs_AddLevelSfx(void *world, void *sys_ptr, i32 *sfx_ids,
                         i32 *sfx_count, i32 max_sfx) {
  GIZDIGSYS_s *sys = (GIZDIGSYS_s *)sys_ptr;
  if (sys == NULL)
    return;
  GIZDIG_s *dig = sys->digs;
  for (i32 i = 0; i < sys->count; i++, dig++) {
    if (dig->sfx_process != -1)
      AddLevelSfxFromId(dig->sfx_process, sfx_ids, sfx_count, max_sfx);
  }
}

// FUNCTION: LEGOBATMAN 0x0063b580
void *GizDigs_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  GIZDIGSYS_s *sys = (GIZDIGSYS_s *)GameBufferAlloc(
      &world->buf104, &world->bufEnd108, sizeof(GIZDIGSYS_s));
  sys->max = world->current_level->maxdig;
  sys->digs = (GIZDIG_s *)GameBufferAlloc(&world->buf104, &world->bufEnd108,
                                          sys->max * sizeof(GIZDIG_s));
  sys->p8 = GameBufferAlloc(&world->buf104, &world->bufEnd108, sys->max * 4);
  sys->p4 = GameBufferAlloc(&world->buf104, &world->bufEnd108, sys->max * 4);
  sys->pool =
      GameAnimSet_CreateObjectPool(&world->buf104, &world->bufEnd108, 0xcc,
                                   world->current_level->maxdig_objects);
  sys->p18 = GameBufferAlloc(&world->buf104, &world->bufEnd108, 0x200);
  for (i32 i = 0; i < 128; i++)
    sys->digs[i].anim_set = (GAMEANIMSET_s *)GameAnimSet_Create(
        &world->buf104, &world->bufEnd108, (GAMEANIMOBJPOOL_s *)sys->pool,
        world->game_anim_sys);
  world->giz_dig_sys = sys;
  return sys;
}

// FUNCTION: LEGOBATMAN 0x0063b660
void GizmoDig_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo == NULL)
    return;
  GIZDIG_s *dig = (GIZDIG_s *)gizmo->object;
  if (active && !dig->active)
    GameAnimSet_JumpToStart(dig->anim_set);
  dig->active = active != 0;
  if (active) {
    dig->flags &= ~0x200a0;
    dig->u70 = 0;
    dig->u76 = 0;
    if (dig->flags58 & 8)
      dig->flags &= ~0x400;
    dig->flags &= ~0xf000;
    GameAnimSet_EvaluateState(dig->anim_set);
  }
}

// FUNCTION: LEGOBATMAN 0x0063b6f0
void GizDig_SetVisibility(GIZDIG_s *dig, i32 visible) {
  if (dig != NULL) {
    GameAnimSet_SetVisibility(dig->anim_set, visible);
    dig->visible = visible != 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0063b730
void GizmoDig_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo != NULL)
    GizDig_SetVisibility((GIZDIG_s *)gizmo->object, visible);
}

// FUNCTION: LEGOBATMAN 0x0063b770
nuvec_s *GizmoDig_GetPos(GIZMO *gizmo) {
  if (gizmo != NULL && gizmo->object != NULL)
    return &((GIZDIG_s *)gizmo->object)->position;
  return NULL;
}

void EvalAnim(nuhspecial_s *special, f32 frame, numtx_s *m, i32 flag);
// FUNCTION: LEGOBATMAN 0x0063b790
void FUN_0063b790(u8 *obj) {
  struct {
    f32 m[16];
  } mtx;
  *(u32 *)(obj + 0x40) = 0;
  *(u32 *)(obj + 0x9c) = (*(u32 *)(obj + 0x9c) & 0xfff4697f) | 3;
  *(f32 *)(obj + 0x6c) = NuSinApprox(0x6000);
  *(u16 *)(obj + 0x76) = 0;
  u8 *a = *(u8 **)(obj + 0x34);
  if (a != NULL) {
    u8 *n = *(u8 **)(a + 0x24);
    while (n != NULL) {
      memset(*(void **)(n + 0x24), 0, 0xcc);
      EvalAnim((nuhspecial_s *)(n + 4), *(f32 *)(n + 0x18), (numtx_s *)&mtx, 1);
      EvalAnim((nuhspecial_s *)(n + 4), *(f32 *)(n + 0x1c), (numtx_s *)&mtx, 1);
      n = *(u8 **)n;
    }
  }
  *(u16 *)(obj + 0x70) = 0;
}

struct FUN_0063b840_fl {
  u32 b0 : 1;
  u32 b1 : 1;
  u32 p2 : 8;
  u32 b10 : 1;
  u32 p11 : 1;
  u32 b12 : 1;
  u32 p13 : 2;
  u32 b15 : 1;
  u32 p16 : 5;
  u32 b21 : 1;
};
struct FUN_0063b840_hdr {
  u8 *objs;
  char pad4[0xa];
  u16 count;
};
// FUNCTION: LEGOBATMAN 0x0063b840
void GizDigs_Reset(void *unused, FUN_0063b840_hdr *hdr, u32 *bits) {
  if (hdr == NULL)
    return;
  u8 *obj = hdr->objs;
  u8 *a = *(u8 **)(obj + 0x34);
  u8 *b = *(u8 **)(a + 0x24);
  if (b != NULL)
    *(f32 *)(*(u8 **)(b + 0x24) + 0xc4) = 1.0f;
  for (i32 i = 0; i < hdr->count; i++, obj += 0xa0) {
    FUN_0063b790(obj);
    if (bits != NULL && i < 128) {
      FUN_0063b840_fl *f = (FUN_0063b840_fl *)(obj + 0x9c);
      i32 w = i / 32;
      u32 m = 1 << (i & 31);
      f->b1 = (bits[w + 4] & m) != 0;
      f->b0 = (bits[w] & m) != 0;
      f->b10 = (bits[w + 8] & m) != 0;
      f->b12 = (bits[w + 12] & m) != 0;
      f->b15 = (bits[w + 16] & m) != 0;
      f->b21 = 0;
    }
  }
}

struct Unk0063b970Ctx {
  char pad0[0x47c0];
  struct Unk0063b970Sys *sys;
};
struct Unk0063b970Obj {
  char pad0[0x80];
  nuvec_s pos;
  char pad8c[0x194 - 0x8c];
  f32 f194;
  char pad198[0x1a0 - 0x198];
  f32 f1a0;
  char pad1a4[0x1dc - 0x1a4];
  f32 f1dc;
};
struct Unk0063b970Elem {
  char pad0[0x10];
  nuvec_s pos;
  f32 f1c;
};
struct Unk0063b970Elem2 {
  char pad0[0x10];
  nuvec_s pos;
  char pad1c[0x6c - 0x1c];
  f32 f6c;
  u16 h70;
  u16 h72;
  char pad74[0x9c - 0x74];
  u32 flags;
};
struct Unk0063b970Sys {
  Unk0063b970Elem2 *elems;
  char pad4[0xe - 4];
  u16 count;
};
struct Unk0063b970Player {
  char pad0[0x1fc];
  u8 b1fc;
  char pad1fd[0x9bc - 0x1fd];
  void *p9bc;
  char pad9c0[0x9db - 0x9c0];
  i8 b9db;
};

struct GameObject_s;
extern GameObject_s *Player[8];

// FUNCTION: LEGOBATMAN 0x0063b970
static Unk0063b970Elem2 *
GizDig_FindNearest(Unk0063b970Obj *obj, Unk0063b970Ctx *ctx, i32 mode, i32 id) {
  if (ctx->sys == NULL || obj == NULL) {
    return NULL;
  }
  nuvec_s position = obj->pos;
  f32 lower_y = obj->f1a0;
  f32 upper_y = obj->f194;
  f32 nearest_distance = 1000000.0f;
  Unk0063b970Elem2 *nearest = NULL;
  Unk0063b970Elem2 *e = ctx->sys->elems;
  for (i32 i = 0; i < ctx->sys->count; i++, e++) {
    if (id != -1 && id != e->h72 && id != 2)
      continue;
    if (mode == 3) {
      if (!(e->flags & 2) || !(e->flags & 1) || e->h70 != 0)
        continue;
    } else if (mode != 2) {
      if (!(e->flags & 2) || !(e->flags & 1))
        continue;
      if (mode == 1) {
        if (e->h70 != 0 || g_unk009604cc == -1)
          continue;
        i32 j;
        for (j = 0; j < 8; j++) {
          if (((Unk0063b970Player *)Player[j]) != NULL &&
              ((Unk0063b970Player *)Player[j])->b9db == g_unk009604cc &&
              ((Unk0063b970Player *)Player[j])->p9bc == e)
            break;
        }
        if (j < 8)
          continue;
      }
    }
    f32 height = e->f6c;
    if (upper_y < e->pos.y - height || lower_y > e->pos.y + height) {
      continue;
    }
    f32 radius = obj->f1dc + e->f6c;
    f32 distance = NuVecXZDistSqr(&e->pos, &position, NULL);
    radius = radius * radius;
    if (distance < radius && distance < nearest_distance) {
      nearest_distance = distance;
      nearest = e;
    }
  }
  return nearest;
}

// FUNCTION: LEGOBATMAN 0x0063bb60
void GizDigs_EarlyUpdate(void *world_ptr, void *unused, f32 dt) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world->giz_dig_sys == NULL)
    return;
  GIZDIG_s *dig = world->giz_dig_sys->digs;
  for (i32 i = 0; i < world->giz_dig_sys->count; i++, dig++)
    dig->flags &= ~0x200000;
}

struct DigDebrisEntry {
  i32 effect; // 0x00
  u8 pad4[0x14 - 4];
};

struct DigDebrisSys {
  u8 pad0[8];
  DigDebrisEntry *entries; // 0x08
};
// GLOBAL: LEGOBATMAN 0x00966600
extern i32 g_unk00966600;
// GLOBAL: LEGOBATMAN 0x00966608
extern i32 g_unk00966608;
// GLOBAL: LEGOBATMAN 0x0096660c
extern i32 g_unk0096660c;
// GLOBAL: LEGOBATMAN 0x00966610
extern i32 g_unk00966610;
// GLOBAL: LEGOBATMAN 0x00966630
extern i32 g_unk00966630;
// GLOBAL: LEGOBATMAN 0x00966634
extern i32 g_unk00966634;
// GLOBAL: LEGOBATMAN 0x0096663c
extern i32 g_unk0096663c;
// GLOBAL: LEGOBATMAN 0x00966640
extern i32 g_unk00966640;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x00ab3980
extern GameObject_s *player;
// GLOBAL: LEGOBATMAN 0x0095fd20
extern nuvec_s v010;

i32 ReleaseHearts(void);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);
f32 GameAnimSet_GetStartFrame(GAMEANIMSET_s *set);
f32 GameAnimSet_GetCurrentFrame(GAMEANIMSET_s *set);
f32 GameAnimSet_GetEndFrame(GAMEANIMSET_s *set);
i32 GameAnimSet_PlayToFrame(GAMEANIMSET_s *set, f32 target, f32 a, f32 b);
i32 GameAnimSet_GetCentreAndRadius(GAMEANIMSET_s *set, nuvec_s *centre,
                                   f32 *radius, f32 *radius_xz,
                                   i32 frame_selection, i32 include_animated,
                                   i32 include_static);
void AddPickups(i32 coins, i32 hearts, i32 torpedoes, i32 powerups,
                nuvec_s *position, nuvec_s *direction, f32 unused,
                i32 player_id, f32 speed, f32 lifetime, GameObject_s *owner,
                i32 random_types, i32 panel);
void AddFiniteShotDebrisEffect(i32 *handle, i32 effect, nuvec_s *position,
                               i32 count);
void AddVariableShotDebrisEffect(i32 effect, nuvec_s *position, i32 count,
                                 i16 z_rotation, i16 y_rotation);
void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *position, i32 count,
                                       f32 time, i16 z_rotation, i16 y_rotation,
                                       struct numtx_s *particle_orientation);

// FUNCTION: LEGOBATMAN 0x0063bba0
void GizDigs_LateUpdate(void *world_ptr, void *sys_ptr, f32 dt) {
  static i16 s_long_effects[16] = {
      g_unk00966630, g_unk00966630, g_unk00966630, g_unk00966630,
      g_unk00966630, g_unk00966630, g_unk00966634, g_unk00966634,
      g_unk00966634, g_unk00966634, g_unk00966634, g_unk00966634,
      g_unk00966608, g_unk0096660c, g_unk00966610, g_unk00966600};
  static i16 s_short_effects[3] = {g_unk0096663c, g_unk0096663c, g_unk0096663c};

  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  GIZDIGSYS_s *sys = (GIZDIGSYS_s *)sys_ptr;
  if (world == NULL || sys == NULL)
    return;
  GIZMOSYS_s *gizmo_sys = world->gizmoSys2b0c;
  if (gizmo_sys == NULL || gizmo_sys->sets == NULL)
    return;
  sys->u10 = 0;
  sys->u12 = 0;
  GIZMOSET *set = &gizmo_sys->sets[dig_gizmotype_id];
  GIZMO *gizmo = set->gizmos;
  for (i32 i = 0; i < set->count; i++, gizmo++) {
    GIZDIG_s *dig = (GIZDIG_s *)gizmo->object;
    if (!dig->visible || !dig->active || dig->anim_set == NULL ||
        (dig->flags & 0x20) || (dig->flags & 0x20000))
      continue;

    i32 handle;
    f32 ratio = (f32)dig->u76 / (f32)dig->u74;
    f32 start = GameAnimSet_GetStartFrame(dig->anim_set);
    f32 current = GameAnimSet_GetCurrentFrame(dig->anim_set);
    f32 end = GameAnimSet_GetEndFrame(dig->anim_set);
    f32 target;
    if (dig->f4c >= 1.0f && dig->f4c < end) {
      if (current >= dig->f4c) {
        dig->u76 = dig->u74;
        target = end;
      } else {
        target = (dig->f4c - start) * ratio + start;
      }
    } else {
      target = (end - start) * ratio + start;
    }
    GameAnimSet_PlayToFrame(dig->anim_set, target, dig->f48, 1.0f);

    if (dig->anim_set->state == 2 && !(dig->flags & 0x8000)) {
      if (dig->score != 0 && !(dig->flags & 0x400)) {
        i32 hearts = ReleaseHearts();
        nuvec_s position;
        NuVecAdd(&position, &dig->v28, &dig->v84);
        nuvec_s direction;
        NuVecRotateX(&direction, &v010, (u16)dig->s80);
        NuVecRotateY(&direction, &direction, (u16)dig->s82);
        AddPickups(dig->score, hearts, 0, 0, &position, &direction, 2.0f, -1,
                   dig->f90, 2000000.0f, NULL, 1, 0);
        dig->flags |= 0x400;
      }
      dig->flags |= 0x8000;
    }

    if (dig->p38 == NULL || *(i32 *)dig->p38 == 0)
      continue;
    nuvec_s position = dig->v28;
    if (player == NULL)
      continue;
    nuvec_s player_position = *(nuvec_s *)((u8 *)player + 0x80);
    nuvec_s difference;
    NuVecSub(&difference, &position, &player_position);
    f32 distance = NuVecMag(&difference);

    if (!dig->active || dig->u70 != 0)
      continue;

    i16 *effects;
    i32 count;
    f32 rate;
    if (dig->u72 == 0) {
      rate = g_unk009657c4;
      effects = s_long_effects;
      count = 16;
    } else if (dig->u72 == 1) {
      rate = g_unk009657c0;
      effects = s_short_effects;
      count = 3;
    } else {
      continue;
    }

    nuvec_s centre;
    f32 radius;
    f32 radius_xz;
    if (!GameAnimSet_GetCentreAndRadius(dig->anim_set, &centre, &radius,
                                        &radius_xz, 2, 1, 0))
      continue;

    if (ParticlesPerSecond(rate, FRAMETIME) > 0) {
      nuvec_s offset;
      offset.x = offset.y = 0.0f;
      offset.z = qrand() * (f64)(1.0f / 65535.0f) * radius_xz;
      NuVecRotateY(&offset, &offset, qrand());
      NuVecAdd(&offset, &offset, &centre);
      offset.y = GameShadow(NULL, &offset, 1.0f, 0x1f);
      if (offset.y != 2000000.0) {
        f32 height = NuFabs(offset.y - centre.y);
        if (height < radius) {
          if (effects == s_short_effects) {
            handle = -1;
            AddFiniteShotDebrisEffect(
                &handle,
                ((DigDebrisSys *)world->p138)
                    ->entries[effects[qrand() / (0xffff / count + 1)]]
                    .effect,
                &offset, 1);
          } else {
            offset.y += (f64)0.05f;
            AddVariableShotDebrisEffect(
                ((DigDebrisSys *)world->p138)
                    ->entries[effects[qrand() / (0xffff / count + 1)]]
                    .effect,
                &offset, 1, 0, 0);
          }
        }
      }
    }

    if (effects == s_short_effects) {
      AddVariableShotDebrisEffectTimed1(
          ((DigDebrisSys *)world->p138)->entries[g_unk00966640].effect, &centre,
          0x1e, FRAMETIME, 0, 0, NULL);
    }
  }
}

void EnableShadowMapRendering(i32 enable);
void ResetShadowMapRendering();

// GLOBAL: LEGOBATMAN 0x00960df0
extern i32 g_unk00960df0;
// GLOBAL: LEGOBATMAN 0x00960df4
extern i32 g_unk00960df4;

struct HINT_s {
  i16 id; // 0x00
  u8 pad2[0x16 - 2];
  u8 b16; // 0x16
};

// FUNCTION: LEGOBATMAN 0x0063c180
i32 GizDig_UpdateHint(HINT_s *hint) {
  if (hint->b16 != 0)
    return 0;
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  if (world == NULL || ((Unk0063b970Ctx *)world)->sys == NULL ||
      (world->area != NULL && (world->area->flags & 0x40)))
    return 0;
  for (i32 i = 0; i < 8; i++) {
    Unk0063b970Player *p = (Unk0063b970Player *)Player[i];
    if (p != NULL && (p->b1fc & 0x80) &&
        (g_unk009604cc == -1 || p->b9db != g_unk009604cc)) {
      GIZDIG_s *dig = (GIZDIG_s *)GizDig_FindNearest(
          (Unk0063b970Obj *)p, (Unk0063b970Ctx *)world, 3, 2);
      if (dig != NULL && dig->anim_set != NULL &&
          dig->anim_set->object_count > 0) {
        if (g_unk00960df0 != -1 && hint->id == g_unk00960df0) {
          if (dig->u72 == 0)
            return 1;
        } else if (g_unk00960df4 != -1 && hint->id == g_unk00960df4) {
          if (dig->u72 == 1)
            return 1;
        }
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0063c260
void GizDigs_Draw(void *world_ptr, void *data, f32 time) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  GIZDIGSYS_s *sys = (GIZDIGSYS_s *)data;
  if (sys == NULL) {
    return;
  }
  GIZDIG_s *dig = sys->digs;
  for (i32 i = 0; i < sys->count; i++, dig++) {
    if ((dig->flags & 2) && (dig->flags & 0x100) &&
        (*(i16 *)&dig->pad78 < 0 || world->p2ad8[*(i16 *)&dig->pad78])) {
      ResetShadowMapRendering();
      if (!(dig->flags58 & 0x1000)) {
        EnableShadowMapRendering(0);
      }
    }
  }
  ResetShadowMapRendering();
}

struct Unk0063c2e0Data {
  char pad0[2];
  u16 id;
};
struct Unk0063c2e0Node {
  Unk0063c2e0Node *next;
  char pad4[0x20];
  Unk0063c2e0Data *data;
};
struct Unk0063c2e0Anim {
  char pad0[0x24];
  Unk0063c2e0Node *head;
};
struct Unk0063c2e0A {
  char pad0[0x34];
  Unk0063c2e0Anim *anim;
  char pad38[0x9c - 0x38];
  u32 flags;
};
struct Unk0063c2e0B {
  char pad0[0x15b8];
  u16 id;
};

// FUNCTION: LEGOBATMAN 0x0063c2e0
i32 Unk0063c2e0(Unk0063c2e0A *a, Unk0063c2e0B *b) {
  if (a->flags & 0x200) {
    u16 id = b->id;
    if ((i16)id != -1) {
      for (Unk0063c2e0Node *n = a->anim->head; n != 0; n = n->next) {
        if (n->data->id == id) {
          return 1;
        }
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0063c330
i32 GizDigs_AngleTodig(nuvec_s *pos, GIZDIG_s *dig) {
  return NuAtan2D(dig->position.x - pos->x, dig->position.z - pos->z);
}

// FUNCTION: LEGOBATMAN 0x0063c370
i32 GizDig_AnimComplete(GIZDIG_s *dig) {
  if (dig != NULL && dig->anim_set != NULL) {
    if (dig->flags & 0x80) {
      if (dig->anim_set->state != 0)
        return 0;
    } else if (dig->anim_set->state != 2) {
      return 0;
    }
  }
  return 1;
}

struct DigAnimView_s {
  u8 pad0[0x18];
  i32 state; // 0x18
};

struct DigUserView_s {
  u8 pad0[0x34];
  DigAnimView_s *anim_set; // 0x34
  u8 pad38[0x58 - 0x38];
  u32 flags58; // 0x58
  u8 pad5c[0x9c - 0x5c];
  u32 flags9c; // 0x9c
};

// FUNCTION: LEGOBATMAN 0x0063c3a0
i32 GizDig_ObjAnimComplete(DigUserView_s *obj) {
  if (obj->flags58 & 2)
    return 0;
  if (obj->flags58 & 0x40) {
    if (!(obj->flags9c & 0x1000))
      return 0;
  }
  if (obj->anim_set != NULL) {
    if (obj->flags9c & 0x80) {
      if (obj->anim_set->state != 0)
        return 0;
    } else if (obj->anim_set->state != 2) {
      return 0;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0063c3f0
i32 GizDig_GameObjUsingdig(GameObject_s *obj, GIZDIG_s *dig) {
  if (dig != NULL && obj != NULL && obj->b9db == g_unk009604cc &&
      obj->dig == dig)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0063c420
i32 GizDigs_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL)
    return world->current_level->maxdig;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0063c440
void GizDigs_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world,
                       void *sys_ptr) {
  GIZDIGSYS_s *sys = (GIZDIGSYS_s *)sys_ptr;
  if (sys == NULL)
    return;
  for (i32 i = 0; i < sys->count; i++) {
    if (NuStrLen(sys->digs[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &sys->digs[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x0063c4a0
char *GizmoDig_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((GIZDIG_s *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x0063c4b0
i32 GizmoDig_GetOutput(GIZMO *gizmo, i32 output, i32 b) {
  GIZDIG_s *dig = (GIZDIG_s *)gizmo->object;
  if (((dig->visible || dig->s7c != -1) && dig->active) || b != 0) {
    switch (output) {
    case 0:
      if (dig->anim_set != NULL && dig->anim_set->state == 2)
        return 1;
      break;
    case 1:
      if (dig->anim_set != NULL && dig->anim_set->state != 0)
        return 1;
      break;
    case 2:
      if (dig->anim_set != NULL && dig->anim_set->state == 0)
        return 1;
      break;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0063c520
char *GizmoDig_GetOutputName(GIZMO *gizmo, i32 output) {
  switch (output) {
  case 0:
    return "AtEnd";
  case 1:
    return "NotAtStart";
  case 2:
    return "AtStart";
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0063c550
i32 GizmoDig_GetNumOutputs(GIZMO *gizmo) { return 3; }

// FUNCTION: LEGOBATMAN 0x0063c560
void *GizDigs_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(GIZDIGPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x0063c580
void GizDigs_ClearProgress(void *world, void *progress_ptr) {
  GIZDIGPROGRESS *progress = (GIZDIGPROGRESS *)progress_ptr;
  if (progress != NULL) {
    memset(progress->active, 0xff, sizeof(progress->active));
    memset(progress->visible, 0xff, sizeof(progress->visible));
    memset(progress->a20, 0, sizeof(progress->a20));
    memset(progress->a30, 0, sizeof(progress->a30));
    memset(progress->a40, 0, sizeof(progress->a40));
  }
}

// FUNCTION: LEGOBATMAN 0x0063c5d0
void GizDigs_StoreProgress(void *world, void *sys_ptr, void *progress_ptr) {
  GIZDIGSYS_s *sys = (GIZDIGSYS_s *)sys_ptr;
  GIZDIGPROGRESS *progress = (GIZDIGPROGRESS *)progress_ptr;
  if (progress == NULL)
    return;
  memset(progress->active, 0xff, sizeof(progress->active));
  memset(progress->visible, 0xff, sizeof(progress->visible));
  memset(progress->a20, 0, sizeof(progress->a20));
  memset(progress->a30, 0, sizeof(progress->a30));
  memset(progress->a40, 0, sizeof(progress->a40));
  GIZDIG_s *dig = sys->digs;
  for (i32 i = 0; i < sys->count; i++, dig++) {
    if (i >= 128)
      break;
    i32 word = i / 32;
    u32 bit = 1 << (i & 31);
    if (!dig->visible)
      progress->visible[word] &= ~bit;
    if (!dig->active)
      progress->active[word] &= ~bit;
    if (dig->flags & 0x400)
      progress->a20[word] |= bit;
    if (dig->flags & 0x1000)
      progress->a30[word] |= bit;
    if (dig->flags & 0x8000)
      progress->a40[word] |= bit;
  }
}

// FUNCTION: LEGOBATMAN 0x0063c6b0
GIZDIG_s *GizDigs_FindDig(WORLDINFO_s *world, char *name) {
  if (world->giz_dig_sys != NULL) {
    GIZDIG_s *dig = world->giz_dig_sys->digs;
    for (i32 i = 0; i < world->giz_dig_sys->count; i++, dig++) {
      if (NuStrICmp(dig->name, name) == 0)
        return dig;
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0063c710
u32 GizDig_TotalScore(void *world) {
  u32 total = 0;
  GIZDIGSYS_s *sys = ((WORLDINFO_s *)world)->giz_dig_sys;
  if (sys != NULL) {
    GIZDIG_s *dig = sys->digs;
    if (dig != NULL) {
      for (i32 i = 0; i < sys->count; i++, dig++)
        total += dig->score;
    }
  }
  return total;
}

i32 GizDigs_Load(void *world, void *sys);
void GizDigs_Reset(void *unused, FUN_0063b840_hdr *hdr, u32 *bits);
void GizDigs_LateUpdate(void *world, void *sys, f32 dt);
void GizDigs_Draw(void *world, void *sys, f32 dt);

// FUNCTION: LEGOBATMAN 0x0063c750
ADDGIZMOTYPE *GizDig_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x009657c8
  static char *name = "GizDig";
  // GLOBAL: LEGOBATMAN 0x00aced58
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(GIZDIGPROGRESS);
  addtype.fns.get_max_gizmos_fn = GizDigs_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = GizDigs_AddGizmos;
  addtype.fns.early_update_fn = GizDigs_EarlyUpdate;
  addtype.fns.late_update_fn = GizDigs_LateUpdate;
  addtype.fns.draw_fn = GizDigs_Draw;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = GizmoDig_GetGizmoName;
  addtype.fns.get_output_fn = GizmoDig_GetOutput;
  addtype.fns.get_output_name_fn = GizmoDig_GetOutputName;
  addtype.fns.get_num_outputs_fn = GizmoDig_GetNumOutputs;
  addtype.fns.activate_fn = GizmoDig_Activate;
  addtype.fns.set_visibility_fn = GizmoDig_SetVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = GizmoDig_GetPos;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.allocate_progress_data_fn = GizDigs_AllocateProgressData;
  addtype.fns.clear_progress_fn = GizDigs_ClearProgress;
  addtype.fns.store_progress_fn = GizDigs_StoreProgress;
  addtype.fns.reset_fn = ((void (*)(void *, void *, void *))GizDigs_Reset);
  addtype.fns.reserve_buffer_space_fn = GizDigs_ReserveBufferSpace;
  addtype.fns.load_fn = GizDigs_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = GizDigs_PostLoad;
  addtype.fns.add_level_sfx_fn = GizDigs_AddLevelSfx;
  dig_gizmotype_id = type_id;
  return &addtype;
}

struct DigPlayerData {
  char pad0[0x72];
  i16 mode;
};
struct DigObjView {
  char pad0[0x1fc];
  u8 flags;
  char pad1[0x9bc - 0x1fd];
  DigPlayerData *player;
};
i32 Player_HasFastDig(GameObject_s *object);
i32 Player_HasFastMech(GameObject_s *object);

struct Unk63c870Tbl {
  char pad0[0xc];
  i32 *flags;
};
struct Unk63c870Ptr {
  char pad0[0x50];
  Unk63c870Tbl *tbl;
};
struct Unk63c870Obj {
  char pad0[0x50];
  Unk63c870Tbl *tbl;
  char pad1[0x9d0 - 0x54];
  i16 sfx;
};
// GLOBAL: LEGOBATMAN 0x00961a6c
extern i16 g_unk00961a6c;
// GLOBAL: LEGOBATMAN 0x00961a70
extern i16 g_unk00961a70;
// GLOBAL: LEGOBATMAN 0x00961a74
extern i16 g_unk00961a74;
// GLOBAL: LEGOBATMAN 0x00961a78
extern i16 g_unk00961a78;

// FUNCTION: LEGOBATMAN 0x0063c870
static void FUN_0063c870(Unk63c870Obj *o) {
  i32 list[4];
  i32 n = 0;
  i32 g0 = g_unk00961a6c;
  i32 *flags = o->tbl->flags;
  if (flags[g0] != 0) {
    list[n++] = g0;
  }
  if (flags[g_unk00961a70] != 0) {
    list[n++] = g_unk00961a70;
  }
  if (flags[g_unk00961a74] != 0) {
    list[n++] = g_unk00961a74;
  }
  if (flags[g_unk00961a78] != 0) {
    list[n++] = g_unk00961a78;
  }
  if (n != 0) {
    i32 r = qrand() / (0xffff / n + 1);
    if (list[r] == o->sfx) {
      r = (r + 1) % n;
    }
    o->sfx = (i16)list[r];
  } else {
    o->sfx = -1;
  }
}

// FUNCTION: LEGOBATMAN 0x0063c920
f32 GizDig_GetSpeed(DigObjView *obj) {
  if ((obj->flags & 0x80) && Player_HasFastDig((GameObject_s *)obj) &&
      obj->player->mode == 0)
    return 3.0f;
  if ((obj->flags & 0x80) && Player_HasFastMech((GameObject_s *)obj) &&
      obj->player->mode == 1)
    return 3.0f;
  return g_unk00aced18 + 1.0;
}

struct Unk63c990World {
  char pad0[0x138];
  void *debris;      // 0x138
  void *part_debris; // 0x13c
};
struct Unk63ca10Pad {
  void *pad;   // 0x00
  u32 held;    // 0x04
  u32 pressed; // 0x08
};
struct Unk63ca10Target {
  char pad0[0x10];
  nuvec_s pos; // 0x10
  char pad1[0x70 - 0x1c];
  u16 w70;
  u16 mode; // 0x72
  u16 w74;
  u16 w76;
  char pad2[0x9c - 0x78];
  u32 d9c;
};
struct Unk63ca10Model {
  char pad0[0xc];
  i32 *anims; // 0x0c
};
struct Unk63ca10Info {
  char pad0[4];
  u32 flags; // 0x04
};
struct Unk63ca10Obj {
  char pad0[8];
  u8 packet[0x40 - 8]; // 0x08
  char pad1[0x48 - 0x40];
  u8 f48; // 0x48
  char pad2[0x50 - 0x49];
  Unk63ca10Model *model; // 0x50
  Unk63ca10Info *info;   // 0x54
  char pad3[0x80 - 0x58];
  nuvec_s pos80; // 0x80
  char pad4[0x19c - 0x8c];
  nuvec_s pos19c; // 0x19c
  char pad5[0x1fc - 0x1a8];
  u8 f1fc; // 0x1fc
  char pad6[0x246 - 0x1fd];
  u16 angle; // 0x246
  char pad7[0x24d - 0x248];
  u8 b24d; // 0x24d
  char pad8[0x98c - 0x24e];
  f32 f98c; // 0x98c
  char pad9[0x9bc - 0x990];
  Unk63ca10Target *target; // 0x9bc
  char pad10[0x9c4 - 0x9c0];
  i32 d9c4; // 0x9c4
  char pad11[0x9d0 - 0x9c8];
  i16 s9d0; // 0x9d0
  char pad12[0x9d9 - 0x9d2];
  u8 b9d9; // 0x9d9
  u8 b9da;
  i8 b9db; // 0x9db
  char pad13[0x9e4 - 0x9dc];
  u32 d9e4; // 0x9e4
  char pad14[0xb64 - 0x9e8];
  i32 db64; // 0xb64
  char pad15[0xb82 - 0xb68];
  u8 bb82; // 0xb82
  char pad16[0x112c - 0xb83];
  Unk63ca10Pad *pad; // 0x112c
  char pad17[0x130c - 0x1130];
  u32 d130c; // 0x130c
  char pad18[0x1418 - 0x1310];
  u32 d1418; // 0x1418
  char pad19[0x15b0 - 0x141c];
  i16 s15b0; // 0x15b0
};
// GLOBAL: LEGOBATMAN 0x0095f730
extern u32 g_unk0095f730;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x00966638
extern i32 g_unk00966638;
// GLOBAL: LEGOBATMAN 0x009622f4
extern i32 g_unk009622f4;
// GLOBAL: LEGOBATMAN 0x00961948
extern i16 g_unk00961948;
struct CHARACTERMODEL_s;
struct ANIMPACKET_s;
struct APIDEBRISSYS_s;
struct nuvec_s;
i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
struct partdebrissys_s;
struct nuvec_s;
void AddPartDebris(partdebrissys_s *sys, i32 index, nuvec_s *position);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32);
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
void PlayGruntSfx(GameObject_s *object);
extern f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                        f32 end_frame, i32 subtract_blend_out);
unsigned __int64 PlayerItems_GetAllCarriedItemFlags(GameObject_s *obj);
u8 *Unk_005f40d0(u8 *obj, u64 need, u64 excl, i32 c, i32 b);
void GameCam_HitJudder(void);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
void Hint_SetComplete(i32 id);
i32 ObjLandReady(GameObject_s *obj);
i32 NetCharMatches(struct NetCharView *p, i32 v);
struct Unk0062bf50;
bool IsUnk0062bf50Clear(Unk0062bf50 *p, i32 item);
void FUN_0062c880(char *obj, i32 item, i32 flag);
struct Unk0062c3c0Obj;
struct Unk0062c3c0Target;
Unk0062c3c0Target *FUN_0062c3c0(Unk0062c3c0Obj *o);

// FUNCTION: LEGOBATMAN 0x0063c990
static void FUN_0063c990(Unk63ca10Obj *o, i32 debris, i32 part) {
  nuvec_s v;
  NuVecRotateY(&v, &g_unk00965710, o->angle);
  NuVecAdd(&v, &v, &o->pos19c);
  if (debris != -1) {
    AddGameDebris((APIDEBRISSYS_s *)(((Unk63c990World *)WORLD)->debris), debris,
                  &v);
  }
  if (part != -1) {
    AddPartDebris((partdebrissys_s *)(((Unk63c990World *)WORLD)->part_debris),
                  part, &v);
  }
}

// FUNCTION: LEGOBATMAN 0x0063ca10
void FUN_0063ca10(GameObject_s *o_) {
  Unk63ca10Obj *o = (Unk63ca10Obj *)o_;
  i32 anim_hit = 0;
  u32 held = o->pad->held & g_unk0095f730;
  u32 pressed = o->pad->pressed & g_unk0095f730;
  u32 b;
  if (g_unk009604cc == -1 || (o->info->flags & 0x2010)) {
    return;
  }
  b = (o->d1418 >> 0x13) & 1;
  o->d1418 &= ~0x80000;
  if (o->b9db == g_unk009604cc) {
    Unk63ca10Target *p;
    i32 mask;
    if (o->target->mode == 1) {
      GameAudio_PlaySfx(0xa0, &o->pos80, 0, 0);
      if (ParticlesPerSecond(5.0f, FRAMETIME) > 0) {
        NewBuzzFrames((nupad_s *)o->pad->pad, 1, 0);
      }
    } else if (o->target->mode == 0) {
      if (o->model->anims[o->s9d0] != 0 &&
          AnimListFrame((CHARACTERMODEL_s *)o->model, o->s9d0, 1) > 0.0f &&
          AnimPlaying((ANIMPACKET_s *)o->packet, o->s9d0, 1, 0) != NULL) {
        anim_hit = 1;
        if (o->f48 & 1) {
          GameAudio_PlaySfx(0x9b, &o->pos19c, 0, 0);
          NewBuzzFrames((nupad_s *)o->pad->pad, 2, 0);
          FUN_0063c990(o, g_unk00966638, -1);
        }
        if (o->f48 & 2) {
          GameAudio_PlaySfx(0x9c, &o->pos19c, 0, 0);
          PlayGruntSfx((GameObject_s *)o);
          NewBuzzFrames((nupad_s *)o->pad->pad, 1, 0);
          FUN_0063c990(o, -1, g_unk009622f4);
        }
      }
    }
    f32 dur = GizDig_GetSpeed((DigObjView *)o);
    dur = AnimDuration(o->s15b0, o->s9d0, 0.0f, 0.0f, 1) / dur;
    mask = 0;
    if (o->target->mode == 1) {
      mask = 0x20;
    } else if (o->target->mode == 0) {
      mask = 0x10;
    }
    if (mask != 0) {
      if (PlayerItems_GetAllCarriedItemFlags((GameObject_s *)o) & mask) {
        if (Unk_005f40d0((u8 *)o, mask, 0, 1, 0) == NULL) {
          o->b9db = -1;
          GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
          return;
        }
        p = o->target;
        if (p->w76 >= p->w74) {
          GameCam_HitJudder();
          GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
          GameAudio_PlaySfx(0x4d, &o->target->pos, 0, 0);
          NewBuzzFrames((nupad_s *)o->pad->pad, 2, 0);
          o->b9db = -1;
          o->target->w70 = 1;
          if (o->f1fc & 0x80) {
            if (o->target->mode == 1) {
              Hint_SetComplete(g_unk00960df4);
            } else {
              Hint_SetComplete(g_unk00960df0);
            }
          }
          return;
        }
        if (o->target != NULL) {
          if (!(o->b9d9 & 1)) {
            o->f98c = dur;
          }
          o->b9d9 |= 1;
          f32 t = o->f98c - FRAMETIME;
          o->f98c = t;
          if ((anim_hit && (o->f48 & 2)) || (!anim_hit && t < 0.0f)) {
            p->w76 += 1;
          }
          if (o->f98c < 0.0f) {
            o->b9d9 &= ~1;
            if (!(o->b9d9 & 2) && !held) {
              o->b9db = -1;
              GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
            } else {
              o->b9d9 &= ~2;
              o->f98c = dur;
              if (o->target->mode == 1) {
                FUN_0063c870((Unk63c870Obj *)o);
              }
            }
            if (pressed && o->f98c < g_unk0096570c) {
              o->b9d9 |= 2;
            }
          }
          if (held) {
            g_unk00aced18 -= 0.02f;
            if (g_unk00aced18 < 0.0f) {
              g_unk00aced18 = 0.0f;
            }
            g_unk009656d4 = 2.0f;
          } else {
            g_unk009656d4 -= 0.4f;
            g_unk00aced18 = g_unk009656d4;
            if (g_unk00aced18 < 0.0f) {
              g_unk00aced18 = 0.0f;
            }
          }
          if ((o->pad->pressed & g_unk0095f730) && o->f98c < g_unk0096570c) {
            o->b9d9 |= 2;
          }
        }
      } else {
        o->b9db = -1;
        GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
      }
    } else {
      o->b9db = -1;
      GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
    }
    return;
  }
  if (o->b24d == 0) {
    return;
  }
  {
    i32 has_a = 0;
    i32 has_b = 0;
    i32 sel;
    if (PlayerItems_GetAllCarriedItemFlags((GameObject_s *)o) & 0x10) {
      has_a = 1;
    }
    if (PlayerItems_GetAllCarriedItemFlags((GameObject_s *)o) & 0x20) {
      has_b = 1;
    }
    if (has_a) {
      sel = has_b ? 2 : 0;
    } else if (has_b) {
      sel = 1;
    } else {
      return;
    }
    if (((i32 (*)(Unk0062bf50 *, i32))IsUnk0062bf50Clear)((Unk0062bf50 *)o,
                                                          0x1e)) {
      void *r = GizDig_FindNearest((Unk0063b970Obj *)o, (Unk0063b970Ctx *)WORLD,
                                   1, sel);
      if (r != NULL) {
        FUN_0062c880((char *)o, (i32)r, 0x1e);
      }
    }
    Unk63ca10Target *tg = NULL;
    if (o->db64 != 0 && o->bb82 == 0x1e) {
      tg = (Unk63ca10Target *)FUN_0062c3c0((Unk0062c3c0Obj *)o);
    }
    if (NetCharMatches((struct NetCharView *)o, g_unk009604cc)) {
      f32 t = o->f98c - FRAMETIME;
      o->f98c = t;
      if (t <= 0.0f) {
        o->b9db = -1;
        o->d9c4 = 0;
      }
    }
    if (tg == NULL) {
      return;
    }
    if (tg->w76 >= tg->w74) {
      tg->w70 = 1;
    }
    o->d1418 |= 0x80000;
    if (!b) {
      if (tg->mode == 0) {
        Unk_005f40d0((u8 *)o, 0x10, 0, 1, 0);
      } else if (tg->mode == 1) {
        Unk_005f40d0((u8 *)o, 0x20, 0, 1, 0);
      }
    }
    if (o->f1fc & 0x80) {
      if (ObjLandReady((GameObject_s *)o) == 0 &&
          !NetCharMatches((struct NetCharView *)o, g_unk009604cc)) {
        return;
      }
      tg->d9c |= 0x200000;
      if (!pressed) {
        if (!NetCharMatches((struct NetCharView *)o, g_unk009604cc)) {
          return;
        }
        if (!held) {
          return;
        }
      }
      if (tg->mode == 0) {
        if (Unk_005f40d0((u8 *)o, 0x10, 0, 1, 1) == NULL) {
          return;
        }
      } else if (tg->mode == 1) {
        if (Unk_005f40d0((u8 *)o, 0x20, 0, 1, 1) == NULL) {
          return;
        }
      }
      if (tg->mode == 0) {
        o->b9db = (i8)g_unk009604cc;
        o->s9d0 = g_unk00961948;
      } else if (tg->mode == 1) {
        o->b9db = (i8)g_unk009604cc;
        FUN_0063c870((Unk63c870Obj *)o);
      } else {
        o->target->d9c &= ~0x200000;
      }
      if (o->b9db == g_unk009604cc) {
        o->d130c &= ~0x10000;
        o->d9e4 &= ~0x40;
        o->target = tg;
        o->b9da = 0;
        o->b9d9 = 0;
        GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
      }
    }
  }
}

struct Unk0063d1f0Pool {
  u8 pad0[8];
  GAMEANIMOBJ_s *objects; // 0x08
};
struct Unk0063d1f0Sys {
  void *p0;              // 0x00
  GIZDIG_s **visible;    // 0x04
  u8 pad8[0x10 - 8];     // 0x08
  u16 visible_count;     // 0x10
  u8 pad12[0x14 - 0x12]; // 0x12
  Unk0063d1f0Pool *pool; // 0x14
};
struct Unk0063d1f0Los {
  u32 clear_bits[0x30 / 4]; // 0x00
  u32 queried_at[1];        // 0x30
};
struct Unk0063d1f0Object {
  u8 pad0[0x5a];
  u16 angle; // 0x5a
  u8 pad5c[0x80 - 0x5c];
  nuvec_s position; // 0x80
  u8 pad8c[0xb90 - 0x8c];
  Unk0063d1f0Los *los; // 0xb90
  u8 padb94[0x161c - 0xb94];
  GIZDIG_s *target;             // 0x161c
  GAMEANIMOBJ_s *target_object; // 0x1620
};

nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
extern "C" i32 NewRayCastScaleYMask(nuvec_s *position, nuvec_s *movement,
                                    f32 radius, f32 scale_y, i32 scan_flags,
                                    u32 terrain_mask);
extern "C" i32 TerrainPlatId(void);

// from saga legogame/gizforce.cpp: GizForce_FindBestForceTarget
// FUNCTION: LEGOBATMAN 0x0063d1f0
i32 FUN_0063d1f0(Unk0063d1f0Sys *system, Unk0063d1f0Object *object) {
  Unk0063d1f0Target *best = NULL;
  Unk0063d1f0Target *oldest = NULL;
  Unk0063d1f0Target *record;
  f32 best_distance = 1000000000.0f;
  f32 oldest_time = 1000000000.0f;
  f32 distance;
  i32 count = 0;
  i32 i;
  nuvec_s delta;
  nuvec_s direction;
  nuvec_s facing;

  if (system == NULL) {
    return 0;
  }
  if (object == NULL) {
    return 0;
  }
  object->target = NULL;
  object->target_object = NULL;
  facing.x = NuSinApprox(object->angle);
  facing.z = NuSinApprox(object->angle + 0x4000);

  for (i = 0; i < system->visible_count; ++i) {
    GIZDIG_s *dig = system->visible[i];
    if (!dig->visible || !dig->active || dig->u70 != 0 ||
        dig->anim_set == NULL || dig->p3c != NULL || dig->p40 != NULL) {
      continue;
    }
    if (GizDig_ObjAnimComplete((DigUserView_s *)dig)) {
      continue;
    }
    if (Unk0063c2e0((Unk0063c2e0A *)dig, (Unk0063c2e0B *)object)) {
      continue;
    }
    distance = NuVecDistSqr(&dig->v28, &object->position, &delta);
    if (distance > dig->f44 * dig->f44) {
      continue;
    }
    if (dig->flags58 & 0x400) {
      GAMEANIMOBJ_s *animation;
      for (animation = dig->anim_set->objects; animation != NULL;
           animation = animation->next) {
        if (animation->flags20 & 1) {
          continue;
        }
        nuvec_s *draw_position = NuSpecialGetDrawPos(&animation->special);
        distance = NuVecDistSqr(draw_position, &object->position, &delta);
        if (delta.x * facing.x + delta.z * facing.z < 0.0) {
          continue;
        }
        g_unk00acedd8[count].distance = distance;
        g_unk00acedd8[count].dig = dig;
        g_unk00acedd8[count].anim = animation;
        g_unk00acedd8[count].index = animation - system->pool->objects;
        ++count;
      }
    } else {
      if (delta.x * facing.x + delta.z * facing.z < 0.0) {
        continue;
      }
      g_unk00acedd8[count].distance = distance;
      g_unk00acedd8[count].dig = dig;
      g_unk00acedd8[count].anim = NULL;
      if (dig->anim_set->objects != NULL) {
        g_unk00acedd8[count].index =
            dig->anim_set->objects - system->pool->objects;
      } else {
        g_unk00acedd8[count].index = -1;
      }
      ++count;
    }
  }

  if (object->los != NULL) {
    i32 i = 0;
    for (record = g_unk00acedd8; i < count; ++i, ++record) {
      if ((f32)object->los->queried_at[record->index] < oldest_time) {
        oldest_time = (f32)object->los->queried_at[record->index];
        oldest = record;
      }
    }
    if (oldest != NULL) {
      object->los->queried_at[oldest->index] = g_unk00a96060.update_count;
      if (oldest->dig->flags58 & 0x800) {
        object->los->clear_bits[oldest->index >> 5] &=
            ~(1u << (oldest->index & 31));
        if (oldest->anim != NULL) {
          nuvec_s *draw_position = NuSpecialGetDrawPos(&oldest->anim->special);
          NuVecSub(&direction, draw_position, &object->position);
          if (NewRayCastScaleYMask(&object->position, &direction, 0.0f, 1.0f, 0,
                                   0) != 0) {
            if (TerrainPlatId() != -1 &&
                (i16)((Unk0063c2e0Data *)oldest->anim->object_data)->id ==
                    TerrainPlatId()) {
              object->los->clear_bits[oldest->index >> 5] |=
                  1u << (oldest->index & 31);
            }
          } else {
            object->los->clear_bits[oldest->index >> 5] |=
                1u << (oldest->index & 31);
          }
        } else {
          GAMEANIMOBJ_s *animation;
          NuVecSub(&direction, &oldest->dig->position, &object->position);
          if (NewRayCastScaleYMask(&object->position, &direction, 0.0f, 1.0f, 0,
                                   0) != 0) {
            if ((oldest->dig->flags & 0x200) && TerrainPlatId() != -1) {
              for (animation = oldest->dig->anim_set->objects;
                   animation != NULL; animation = animation->next) {
                if ((i16)((Unk0063c2e0Data *)animation->object_data)->id ==
                    TerrainPlatId()) {
                  object->los->clear_bits[oldest->index >> 5] |=
                      1u << (oldest->index & 31);
                  break;
                }
              }
            }
          } else {
            object->los->clear_bits[oldest->index >> 5] |=
                1u << (oldest->index & 31);
          }
        }
      } else {
        object->los->clear_bits[oldest->index >> 5] |= 1u
                                                       << (oldest->index & 31);
      }
    }
  }
  record = g_unk00acedd8;
  for (i = 0; i < count; ++i, ++record) {
    if (object->los != NULL && record->index != -1 &&
        !(object->los->clear_bits[record->index >> 5] &
          (1u << (record->index & 31)))) {
      continue;
    }
    if (record->distance < best_distance) {
      best_distance = record->distance;
      best = record;
    }
  }
  if (best != NULL) {
    object->target = best->dig;
    object->target_object = best->anim;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0063d900
void Unk_0063d900(void) {}

// FUNCTION: LEGOBATMAN 0x0063d910
static __declspec(noinline) void FUN_0063d910(NUMTX *mtx, NUVEC *eye,
                                              NUVEC *center, NUVEC *up) {
  NuMtxLookAtD3D(mtx, eye, center, up);
}

// Keeps FUN_0063d910 alive and static until its caller is in this file.
void Unk_InlineUser_0063d910(NUMTX *mtx, NUVEC *eye, NUVEC *center, NUVEC *up) {
  FUN_0063d910(mtx, eye, center, up);
}
