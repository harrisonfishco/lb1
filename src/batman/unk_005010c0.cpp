// batman/unk_005010c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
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
static f32 g_unk0085e098 = 2.0f;
// GLOBAL: LEGOBATMAN 0x0085e09c
static nuvec_s g_unk0085e09c = {2.0f, 2.0f, 1.0f};
// GLOBAL: LEGOBATMAN 0x0085e0ac
static f32 g_unk0085e0ac = 0.82f;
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

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005010c0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }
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
  void *scn140;
};
typedef Slot005010c0 Obj00501100;
extern i32 g_unk0085e0b0;
struct nugscn_s;
struct nuhspecial_s;
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 flags);
struct Cam00705500 *NuDynamicLightAlloc(void);
// FUNCTION: LEGOBATMAN 0x00500ee0
static i16 NuASin(f32 sin);
// FUNCTION: LEGOBATMAN 0x00501070
static i16 NuACos(f32 cos) { return 0x4000 - NuASin(cos); }

// FUNCTION: LEGOBATMAN 0x005010c0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps NuACos alive and static.
i32 Unk_InlineUser_00501070(f32 a, f32 b) { return NuACos(a) + NuACos(b); }

static __forceinline void Vec4Set_005010c0(f32 *dst, f32 x, f32 y, f32 z,
                                           f32 w) {
  __declspec(align(16)) f32 t[4];
  t[0] = x;
  t[1] = y;
  t[2] = z;
  t[3] = w;
  dst[0] = t[0];
  dst[1] = t[1];
  dst[2] = t[2];
  dst[3] = t[3];
}

static __forceinline i16 Angle_005010c0(f32 sine) {
  i16 a = 0x4000;
  a -= (u16)NuASin(sine);
  return a;
}

static __forceinline void Aim_005010c0(Slot005010c0 **light,
                                       const nuvec_s &colour, f32 sine) {
  *(nuvec_s *)(*light)->v48 = colour;
  Slot005010c0 *o = *light;
  o->f38 = (f32)Angle_005010c0(sine) * 0.0054931640625;
  o->f40 = 1.0f;
}

static __forceinline void Vec4SetP_005010c0(Slot005010c0 **o, f32 x, f32 y,
                                            f32 z, f32 w) {
  __declspec(align(16)) f32 t[4];
  t[0] = x;
  t[1] = y;
  t[2] = z;
  t[3] = w;
  f32 *dst = (*o)->a;
  dst[0] = t[0];
  dst[1] = t[1];
  dst[2] = t[2];
  dst[3] = t[3];
}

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
  NuSpecialFind((nugscn_s *)world->scn140, (nuhspecial_s *)g_unk009ce754,
                "Big_T", 0);
  if (NuSpecialExistsFn((nuhspecial_s *)g_unk009ce754)) {
    g_unk009ce750[0] = (Obj00501100 *)NuDynamicLightAlloc();
    g_unk009ce750[0]->b5 = 1;
    g_unk009ce750[0]->b6 = 0;
    g_unk009ce750[0]->i0 = 2;
    nuvec_s *pos = NuSpecialGetPos((nuhspecial_s *)g_unk009ce754);
    Vec4SetP_005010c0(&g_unk009ce750[0], pos->x, pos->y, pos->z, 1.0f);
    Aim_005010c0(&g_unk009ce750[0], g_unk0085e09c, g_unk0085e0ac);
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

struct NuDynamicLight {
  static void destroy(NuDynamicLight *light);
};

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
extern u16 g_unk0093655c;
// GLOBAL: LEGOBATMAN 0x00936560
extern u16 g_unk00936560;
// GLOBAL: LEGOBATMAN 0x00936540
extern u16 g_unk00936540;
// GLOBAL: LEGOBATMAN 0x009363fc
extern i16 g_unk009363fc;
// GLOBAL: LEGOBATMAN 0x00936564
extern u16 g_unk00936564;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;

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
      if (t == g_unk0093655c) {
        a = ~g_unk009ce780;
        fa = 0xff;
      } else if (t == g_unk00936560) {
        b = ~g_unk009ce74d;
        fb = 0xff;
      } else if (t == g_unk00936540) {
        c = ~g_unk009ce74e;
        fc = 0xff;
      } else if (t == (u16)g_unk009363fc) {
        d = ~g_unk009ce74c;
        fd = 0xff;
      } else if (t == g_unk00936564) {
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
