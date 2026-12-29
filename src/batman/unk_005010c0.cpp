// batman/unk_005010c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/emptystring_unk.h"
#include "../nu2api/nu3d/nudynamiclight_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "levels_unk.h"
#include "worldinfo_unk.h"
#include <string.h>

struct Slot005010c0 {
  i32 i0;
  u8 pad4;
  u8 b5;
  u8 b6;
  char pad7[9];
  f32 a[4];
  f32 b[4];
  f32 f30;
  f32 f34;
  f32 f38;
  char pad3c[4];
  f32 f40;
  char pad44[4];
  i32 v48[3];
};
struct Unk005014a0Info {
  char pad0[0x9db];
  u8 b9db;
};
struct Unk005014a0Obj {
  char pad0[0x5c];
  f32 pos5c[3];
  char pad68[0x1fc - 0x68];
  u32 f1fc;
  char pad200[0x228 - 0x200];
  f32 f228;
  char pad22c[0x24c - 0x22c];
  i8 b24c;
  u8 b24d;
  char pad24e[0x254 - 0x24e];
  u8 b254;
  char pad255[2];
  u8 b257;
  char pad258[0x2a4 - 0x258];
  f32 f2a4;
  char pad2a8[0x1158 - 0x2a8];
  Unk005014a0Info *f1158;
  char pad115c[0x15b0 - 0x115c];
  u16 f15b0;
};

// GLOBAL: LEGOBATMAN 0x0085e098
static const f32 g_unk0085e098 = 2.0f;
// GLOBAL: LEGOBATMAN 0x0085e09c
static const nuvec_s g_unk0085e09c = {2.0f, 2.0f, 1.0f};
// GLOBAL: LEGOBATMAN 0x0085e0ac
static const f32 g_unk0085e0ac = 0.82f;
// GLOBAL: LEGOBATMAN 0x009ce74c
u8 g_unk009ce74c = 0;
// GLOBAL: LEGOBATMAN 0x009ce74d
u8 g_unk009ce74d = 0;
// GLOBAL: LEGOBATMAN 0x009ce74e
u8 g_unk009ce74e = 0;
// GLOBAL: LEGOBATMAN 0x009ce74f
u8 g_unk009ce74f = 0;
// The init clears 0x10 bytes from here: this pointer and g_unk009ce754, which
// only match as two variables.
// GLOBAL: LEGOBATMAN 0x009ce750
Slot005010c0 *g_unk009ce750[4] = {0};
// GLOBAL: LEGOBATMAN 0x009ce754
i32 g_unk009ce754[3] = {0}; // a nuhspecial_s
// GLOBAL: LEGOBATMAN 0x009ce760
i32 g_aabGhostCount = 0;
// GLOBAL: LEGOBATMAN 0x009ce764
Unk005014a0Obj *g_aabGhosts[7] = {0};
// GLOBAL: LEGOBATMAN 0x009ce780
u8 g_unk009ce780 = 0;

// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;
extern f32 g_unk0095fd30;
extern f32 g_unk0095fd34;
struct nuhspecial_s;
i32 NuSpecialExistsFn(nuhspecial_s *sp);
numtx_s *NuSpecialGetMtx(nuhspecial_s *sp);
nuvec_s *NuSpecialGetPos(nuhspecial_s *sp);

struct World00501100 {
  char pad0[0x140];
  void *current_gscn;
};
typedef Slot005010c0 Obj00501100;
extern i32 g_unk0085e0b0;
struct nugscn_s;
struct nuhspecial_s;
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 flags);
struct Cam00705500 *NuDynamicLightAlloc(void);
// FUNCTION: LEGOBATMAN 0x00500e50
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x00500e80
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00500ea0
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x00500ee0
static i16 NuASin(f32 sin);
// FUNCTION: LEGOBATMAN 0x00501070
static i16 NuACos(f32 cos);

// FUNCTION: LEGOBATMAN 0x005010a0
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x005010c0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

#define Vec4Set_005010c0(dst, x, y, z, w)                                      \
  do {                                                                         \
    __declspec(align(16)) f32 t[4];                                            \
    NuVec4Set(t, (x), (y), (z), (w));                                          \
    NuVec4Copy((dst), t);                                                      \
  } while (0)

struct Unk_005010f0_s {
  u8 unk_00[0x6];
  u8 value; // 0x6
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x005010f0
void Unk_005010f0_s::Set(u8 v) { value = v; }

// FUNCTION: LEGOBATMAN 0x00501100
void FUN_00501100(World00501100 *world) {
  memset(g_unk009ce750, 0, sizeof(g_unk009ce750));
  NuSpecialFind((nugscn_s *)world->current_gscn, (nuhspecial_s *)g_unk009ce754,
                "Big_T", 0);
  if (NuSpecialExistsFn((nuhspecial_s *)g_unk009ce754)) {
    g_unk009ce750[0] = (Obj00501100 *)NuDynamicLightAlloc();
    g_unk009ce750[0]->b5 = 1;
    g_unk009ce750[0]->b6 = 0;
    g_unk009ce750[0]->i0 = 2;
    nuvec_s *pos = NuSpecialGetPos((nuhspecial_s *)g_unk009ce754);
    {
      __declspec(align(16)) f32 t[4];
      t[0] = pos->x;
      t[1] = pos->y;
      t[2] = pos->z;
      t[3] = 1.0f;
      f32 *dst = (*(&g_unk009ce750[0]))->a;
      dst[0] = t[0];
      dst[1] = t[1];
      dst[2] = t[2];
      dst[3] = t[3];
    }
    {
      Slot005010c0 **light = &g_unk009ce750[0];
      const nuvec_s &colour = g_unk0085e09c;
      f32 sine = g_unk0085e0ac;
      *(nuvec_s *)(*light)->v48 = colour;
      Slot005010c0 *o = *light;
      o->f38 = (f32)NuACos(sine) * 0.0054931640625;
      o->f40 = 1.0f;
    }
    Slot005010c0 *o = g_unk009ce750[0];
    o->f30 = 1.0f;
    o->f34 = g_unk0085e098;
  }
}

// FUNCTION: LEGOBATMAN 0x00501270
void FUN_00501270(void) {
  nuvec_s v = *(nuvec_s *)&v001;
  if (NuSpecialExistsFn((nuhspecial_s *)g_unk009ce754)) {
    NuVecMtxRotate(&v, &v,
                   (numtx_s *)NuSpecialGetMtx((nuhspecial_s *)g_unk009ce754));
    Vec4Set_005010c0(g_unk009ce750[0]->b, v.x, v.y, v.z, 1.0f);
    nuvec_s *pos = NuSpecialGetPos((nuhspecial_s *)g_unk009ce754);
    nuvec_s p;
    p.x = pos->x;
    p.y = pos->y;
    p.z = pos->z;
    Vec4Set_005010c0(g_unk009ce750[0]->a, p.x, p.y, p.z, 1.0f);
  }
}

// FUNCTION: LEGOBATMAN 0x00501370
void FUN_00501370(void) {
  if (g_unk009ce750[0] != 0) {
    NuDynamicLight::destroy((NuDynamicLight *)g_unk009ce750[0]);
    g_unk009ce750[0] = 0;
  }
}

struct nuvec_s;
void AddVariableShotDebrisEffectTimed5(i32 effect, nuvec_s *position,
                                       nuvec_s *momentum, nuvec_s *delta,
                                       i32 count, f32 duration,
                                       numtx_s *emitter, numtx_s *particle,
                                       u16 priority, i8 flags);
struct Unk005014a0Ent {
  char pad0[0x17];
  u8 b17;
  u8 b18;
  char pad19[0x24 - 0x19];
  u8 b24;
  char pad25[0x2c - 0x25];
};
struct Unk005014a0List {
  Unk005014a0Ent *items;
  i32 pad4;
  i32 count;
};
struct Unk005014a0World {
  char pad0[0x5220];
  Unk005014a0List *f5220;
};
struct Unk005014a0Effect {
  i32 effect;
  i32 pad[4];
};
struct Unk005014a0Fx {
  char pad0[8];
  Unk005014a0Effect *entries;
};
struct Unk005014a0Wld {
  char pad0[0x138];
  Unk005014a0Fx *p138;
};

// GLOBAL: LEGOBATMAN 0x00960894
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
struct GameObject_s;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];
// GLOBAL: LEGOBATMAN 0x0093655c
extern u16 id_POLICEBIKE;
// GLOBAL: LEGOBATMAN 0x00936560
extern u16 id_ICECREAMVAN;
// GLOBAL: LEGOBATMAN 0x00936540
extern u16 id_WALKERSUIT;
// GLOBAL: LEGOBATMAN 0x009363fc
extern i16 id_POISONBATTRAP;
// GLOBAL: LEGOBATMAN 0x00936564
extern u16 id_BIGMOWER;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;

struct JObj;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).

// GLOBAL: LEGOBATMAN 0x009ca23c
extern GIZMOBLOWUP_s *g_unk009ca23c[9];
// GLOBAL: LEGOBATMAN 0x009ca264
extern GIZAIMESSAGE_s *g_unk009ca264[8];
// GLOBAL: LEGOBATMAN 0x00ad210c
extern GIZAIMESSAGESYS_s *gizaimessagesys;
// GLOBAL: LEGOBATMAN 0x009ce960
extern nuhspecial_s g_unk009ce960;
// GLOBAL: LEGOBATMAN 0x009ce994
extern nuhspecial_s g_unk009ce994;
// GLOBAL: LEGOBATMAN 0x009ce7a4
extern nuhspecial_s g_unk009ce7a4;
// GLOBAL: LEGOBATMAN 0x009ce8c4
extern nuhspecial_s g_unk009ce8c4;
// GLOBAL: LEGOBATMAN 0x009ca180
extern GIZMO_s *g_unk009ca180[12];
// GLOBAL: LEGOBATMAN 0x0095fb5c
extern i32 techno_gizmotype_id;

extern u32 g_unk00aca1f8;

// GLOBAL: LEGOBATMAN 0x009ce74c
extern u8 g_unk009ce74c;
// GLOBAL: LEGOBATMAN 0x009ce74d
extern u8 g_unk009ce74d;
// GLOBAL: LEGOBATMAN 0x009ce74e
extern u8 g_unk009ce74e;
// GLOBAL: LEGOBATMAN 0x009ce74f
extern u8 g_unk009ce74f;
// GLOBAL: LEGOBATMAN 0x009ce780
extern u8 g_unk009ce780;
// GLOBAL: LEGOBATMAN 0x009ce760
extern i32 g_aabGhostCount;
struct Unk005014a0Obj;
// GLOBAL: LEGOBATMAN 0x009ce764
extern Unk005014a0Obj *g_aabGhosts[7];

GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);

// FUNCTION: LEGOBATMAN 0x005013a0
void ArkhamAsylum_B_Reset(WORLDINFO_s *world) {
  char name[12];
  Unk_WorldInfo5220Entry *item = world->p5220->list;
  g_unk009ce74f = 0;
  g_unk009ce74c = 0;
  g_unk009ce74e = 0;
  g_unk009ce74d = 0;
  g_unk009ce780 = 0;
  for (i32 i = 0; item != NULL && i < world->p5220->count; i++, item++) {
    if (!item->collected) {
      switch (item->b17) {
      case 1:
      case 2:
      case 3:
        item->b24 = 0;
      }
    }
  }
  g_aabGhostCount = 0;
  for (i32 i = 0; i < 7; i++) {
    NuSPrintf(name, "GHOST%d", i + 1);
    ((void **)g_aabGhosts)[i] = GetNamedGameObject(world->aisys, name);
    if (((void **)g_aabGhosts)[i] == NULL)
      break;
    g_aabGhostCount++;
  }
}

// FUNCTION: LEGOBATMAN 0x005014a0
void Unk_005014a0(Unk005014a0World *world) {
  u8 a, b, c, d, e;
  u8 fa, fb, fc, fd, fe;
  Unk005014a0Obj **pp;
  u32 gi;
  i32 i;
  Unk005014a0List *lst;
  if (world == 0 || (lst = world->f5220) == 0) {
    return;
  }
  fa = 0;
  fb = 0;
  fc = 0;
  fd = 0;
  fe = 0;
  a = 0;
  b = 0;
  c = 0;
  d = 0;
  e = 0;
  for (pp = ((Unk005014a0Obj **)Player);
       (i32)pp < (i32) & ((Unk005014a0Obj **)Player)[8]; pp++) {
    Unk005014a0Obj *p = *pp;
    if (p != 0 && (p->f1fc & 0x1000) && p->b257 == 0 && p->b24c >= 0 &&
        p->f1158 != 0 && p->f1158->b9db == 0x3b) {
      u16 t = p->f15b0;
      if (t == id_POLICEBIKE) {
        a = ~g_unk009ce780;
        fa = 0xff;
      } else if (t == id_ICECREAMVAN) {
        b = ~g_unk009ce74d;
        fb = 0xff;
      } else if (t == id_WALKERSUIT) {
        c = ~g_unk009ce74e;
        fc = 0xff;
      } else if (t == (u16)id_POISONBATTRAP) {
        d = ~g_unk009ce74c;
        fd = 0xff;
      } else if (t == id_BIGMOWER) {
        e = ~g_unk009ce74f;
        fe = 0xff;
      }
    }
  }
  if (fa == 0) {
    a = g_unk009ce780;
  }
  if (fb == 0) {
    b = g_unk009ce74d;
  }
  if (fc == 0) {
    c = g_unk009ce74e;
  }
  if (fd == 0) {
    d = g_unk009ce74c;
  }
  if (fe == 0) {
    e = g_unk009ce74f;
  }
  g_unk009ce780 = fa;
  g_unk009ce74d = fb;
  g_unk009ce74e = fc;
  g_unk009ce74c = fd;
  g_unk009ce74f = fe;
  if (e | d | c | b | a) {
    Unk005014a0Ent *ent = lst->items;
    for (i = 0; ent != 0; i++, ent++) {
      if (i >= world->f5220->count) {
        break;
      }
      if (!(ent->b18 & 8)) {
        switch (ent->b17) {
        case 1:
          ent->b24 = ent->b24 ^ c ^ b;
          break;
        case 2:
          ent->b24 ^= a;
          break;
        case 3:
          ent->b24 = ent->b24 ^ e ^ d;
          break;
        }
      }
    }
  }
  for (gi = 0; gi < g_aabGhostCount; gi++) {
    if (g_aabGhosts[gi] == 0) {
      break;
    }
    if ((g_aabGhosts[gi]->f1fc & 0x1000) && g_aabGhosts[gi]->b254 != 0 &&
        g_aabGhosts[gi]->b24d != 0 && g_aabGhosts[gi]->f228 > (f64)0.1f) {
      i32 id;
      f32 dir[3];
      if (g_aabGhosts[gi]->f2a4 == 1.0f) {
        id = 0x2d;
      } else if (g_aabGhosts[gi]->f2a4 == 2.0f) {
        id = 0x2a;
      } else {
        id = 0x2c;
      }
      NuVecNeg((nuvec_s *)dir, (nuvec_s *)((char *)g_aabGhosts[gi] + 0x68));
      if (g_aabGhosts[gi]->f228 > 1.0f) {
        NuVecScale((nuvec_s *)dir, (nuvec_s *)dir,
                   1.0f / g_aabGhosts[gi]->f228);
      }
      AddVariableShotDebrisEffectTimed5(
          ((Unk005014a0Wld *)WORLD)->p138->entries[id].effect,
          (nuvec_s *)g_aabGhosts[gi]->pos5c, 0, (nuvec_s *)dir, 0x20, FRAMETIME,
          0, 0, 0, 0);
    }
  }
}
