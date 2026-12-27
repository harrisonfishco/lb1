// gameapi/unk_00636e70.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "gameapi_types.h"
#include "timer_unk.h"

struct Unk00637020Entry {
  u32 x, y, z;
  f32 r, r2;
  i32 extra;
};
struct Unk006370f0Ent {
  u32 x, y, z;
  f32 r, r2;
};

// GLOBAL: LEGOBATMAN 0x00acda50
Unk006370f0Ent g_unk00acda50[16] = {0};
// GLOBAL: LEGOBATMAN 0x00acdb90
Unk00637020Entry g_unk00acdb90[32] = {0};
// GLOBAL: LEGOBATMAN 0x00acde90
i32 g_unk00acde90 = 0;
// GLOBAL: LEGOBATMAN 0x00acde94
i32 g_unk00acde94 = 0;

// FUNCTION: LEGOBATMAN 0x00636e70
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00636f10
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00636f20
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00636e70(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// GLOBAL: LEGOBATMAN 0x00961a64
extern i16 g_unk00961a64;
// GLOBAL: LEGOBATMAN 0x00961a68
extern i16 g_unk00961a68;

struct Unk006371b0Aux {
  char pad0[0x28];
  f32 value;
};

struct Unk006371b0 {
  char pad0[0x24d];
  u8 flag;
  char pad24e[0x9d0 - 0x24e];
  i16 result;
  char pad9d2[0x112c - 0x9d2];
  Unk006371b0Aux *aux;
  void Update();
};
struct Unk636f40V3 {
  u32 x, y, z;
};
__declspec(align(16)) struct Unk636f40V4 {
  f32 x, y, z, w;
};
struct Unk006be150 {
  void FUN_006be150(i32 a, f32 b, f32 c);
};
struct Unk636f40Aux {
  char pad0[0x30];
  Unk006be150 inner;
};
struct Unk636f40World {
  char pad0[0x5290];
  Unk636f40Aux *aux;
};
struct WORLDINFO_s;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
struct Entry006663a0 *
GizFlock_AddDynamicAntinodeSphere(struct Owner006663a0 *o,
                                  struct Entry006663a0 *src, f32 val);

// FUNCTION: LEGOBATMAN 0x00636f40
void FUN_00636f40(f32 *pos, f32 r) {
  if (pos != 0) {
    if (g_unk00acde90 < 16) {
      i32 i = g_unk00acde90;
      Unk636f40V3 *temp2 = (Unk636f40V3 *)&g_unk00acda50[i];

      *temp2 = *(Unk636f40V3 *)pos;
      g_unk00acda50[i].r = r;
      f32 r2 = r * r;
      g_unk00acde90 = i + 1;
      g_unk00acda50[i].r2 = r2;
    }
    Unk636f40World *w = (Unk636f40World *)WorldInfo_CurrentlyActive();
    if (w != 0) {
      GizFlock_AddDynamicAntinodeSphere((struct Owner006663a0 *)w,
                                        (struct Entry006663a0 *)pos, r);
    }
    Unk636f40Aux *a = w->aux;
    if (a != 0) {
      Unk636f40V3 t = *(Unk636f40V3 *)pos;
      nuvec_s f;
      f.x = *(f32 *)&t.x;
      f.y = *(f32 *)&t.y;
      Unk636f40V4 v;
      v.x = f.x;
      f.z = *(f32 *)&t.z;
      v.y = f.y;
      v.z = f.z;
      v.w = 1.0f;
      a->inner.FUN_006be150((i32)&v, r, g_unk00a96060.time_elapsed);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00637020
void FUN_00637020(f32 *pos, f32 r, i32 extra) {
  if (pos != 0 && g_unk00acde94 < 32) {
    *(NUVEC *)&g_unk00acdb90[g_unk00acde94].x = *(NUVEC *)pos;
    g_unk00acdb90[g_unk00acde94].r = r;
    g_unk00acdb90[g_unk00acde94].r2 = r * r;
    g_unk00acdb90[g_unk00acde94].extra = extra;
    g_unk00acde94++;
  }
}

struct Unk00637080Info {
  char pad0[0x232];
  u8 b232;
};

struct Unk00637080Mid {
  char pad0[0x24];
  Unk00637080Info *info24;
};

struct Unk00637080Obj {
  char pad0[0x54];
  Unk00637080Mid *mid54;
  char pad58[0x24f - 0x58];
  i8 b24f;
  char pad250[0x1418 - 0x250];
  u32 flags1418;
};

struct TERRSURFACE_s;
// GLOBAL: LEGOBATMAN 0x00962738
extern TERRSURFACE_s LayerTypes[17];

// FUNCTION: LEGOBATMAN 0x00637080
static i32 Unk_00637080(Unk00637080Obj *o) {
  if (!(o->flags1418 & 0x100)) {
    u8 b = o->mid54->info24->b232;
    if (b) {
      u32 m = LayerTypes[o->b24f].flags;
      if (m & 0x700000) {
        if ((m & 0x100000) && (b & 1)) {
          return 1;
        }
        if ((m & 0x200000) && (b & 2)) {
          return 1;
        }
        if ((m & 0x400000) && (b & 4)) {
          return 1;
        }
      }
    }
  }
  return 0;
}

struct ClimbType_s;
// GLOBAL: LEGOBATMAN 0x009623b8
extern struct TERRSURFACE_s SurfaceTypes[32];
// GLOBAL: LEGOBATMAN 0x00960e34
extern i32 g_unk00960e34;
void Hint_SetComplete(i32 id);

// FUNCTION: LEGOBATMAN 0x006370f0
i32 Unk_006370f0(f32 *pos, Unk00637080Obj *o) {
  i32 n = g_unk00acde90;
  if (n != 0) {
    i32 i;
    Unk006370f0Ent *e = g_unk00acda50;
    for (i = 0; i < n; i++, e++) {
      f32 dx = pos[0] - *(f32 *)&e->x;
      f32 dz = pos[2] - *(f32 *)&e->z;
      f32 d = dx * dx + dz * dz;
      if (d < e->r2) {
        if (o != 0 && Unk_00637080(o)) {
          if (*(i8 *)((char *)o + 0x251) >= 0 &&
              *(i8 *)((char *)o + 0x251) < 0x20 &&
              (((u32(*)[7])ClimbTypes)[*(i8 *)((char *)o + 0x251)][0] &
               0x80000)) {
            Hint_SetComplete(g_unk00960e34);
          }
        }
        return 1;
      }
    }
  }
  return 0;
}
// FUNCTION: LEGOBATMAN 0x006371b0
void Unk006371b0::Update() {
  if (flag) {
    if (aux->value > 0.0f) {
      result = g_unk00961a68;
    } else {
      result = g_unk00961a64;
    }
  } else {
    result = g_unk009618d0;
  }
}

struct GameObject_s;
void Player_ClearContext(struct GameObject_s *obj, i32 mode);
void PlaySfxById(i32 sfx_id, nuvec_s *position);
unsigned __int64 PlayerItems_GetAllCarriedItemFlags(GameObject_s *object);
u8 *Unk_005f40d0(u8 *obj, u64 need, u64 excl, i32 c, i32 b);

struct Unk637200Info {
  char pad0[0x1b8];
  i16 sfx; // 0x1b8
  char pad1ba[0x232 - 0x1ba];
  u8 mask; // 0x232
};
struct Unk637200Mid {
  char pad0[0x24];
  Unk637200Info *info; // 0x24
};
struct Unk637200Obj {
  char pad0[0x54];
  Unk637200Mid *mid; // 0x54
  char pad58[0x80 - 0x58];
  f32 x80;
  f32 y84;
  f32 z88;
  char pad8c[0x194 - 0x8c];
  f32 f194;
  char pad198[0x9db - 0x198];
  signed char slot; // 0x9db
};

struct Unk637200CInfo {
  u32 pad0[2];
  u64 flags; // 0x08
};

// GLOBAL: LEGOBATMAN 0x00960554
extern i32 g_unk00960554;
// GLOBAL: LEGOBATMAN 0x00960488
extern i32 g_unk00960488;
// GLOBAL: LEGOBATMAN 0x00960544
extern i32 g_unk00960544;
// GLOBAL: LEGOBATMAN 0x009604a0
extern i32 g_unk009604a0;
// GLOBAL: LEGOBATMAN 0x00960574
extern i32 g_unk00960574;
// GLOBAL: LEGOBATMAN 0x0094176c
struct CHARCONTEXTINFO_s;
extern CHARCONTEXTINFO_s *CInfo;

// GLOBAL: LEGOBATMAN 0x00acdb98
extern u32 g_unk00acdb98[];

// FUNCTION: LEGOBATMAN 0x00637200
void FUN_00637200(Unk637200Obj *o) {
  i32 near;
  i32 id = g_unk00960554;
  if (id == -1) {
    return;
  }
  near = Unk_00637080((Unk00637080Obj *)o);
  if (near == 0) {
    i32 n = g_unk00acde94;
    i32 i;
    Unk00637020Entry *e = g_unk00acdb90;
    for (i = 0; i < n; i++, e++) {
      if ((e->extra & o->mid->info->mask) != 0) {
        f32 dx = o->x80 - *(f32 *)&e->x;
        f32 dz = o->z88 - *(f32 *)&e->z;
        f32 d = dx * dx + dz * dz;
        if (d < e->r2 && *(f32 *)&e->y - o->f194 < (f64)0.1f) {
          near = 1;
          break;
        }
      }
    }
  }
  i32 slot = o->slot;
  if (slot == id) {
    if (PlayerItems_GetAllCarriedItemFlags((GameObject_s *)o) & 0x80) {
      Unk_005f40d0((u8 *)o, 0x80, 0, 0, 1);
      // Written in both arms: c2 counts both stores before merging them.
      o->slot = -1;
    } else if (near != 0 && Unk_006370f0((f32 *)((u8 *)o + 0x5c),
                                         (Unk00637080Obj *)o) == 0) {
      ((Unk006371b0 *)o)->Update();
      return;
    } else {
      o->slot = -1;
    }
    return;
  }
  if ((((Unk637200CInfo *)CInfo)[slot].flags & 0x8000) == 0 &&
      (g_unk00960488 == -1 || slot != g_unk00960488) &&
      (g_unk00960544 == -1 || slot != g_unk00960544) &&
      (g_unk009604a0 == -1 || slot != g_unk009604a0) &&
      (g_unk00960574 == -1 || slot != g_unk00960574) && near != 0) {
    if ((PlayerItems_GetAllCarriedItemFlags((GameObject_s *)o) & 0x80) != 0) {
      Unk_005f40d0((u8 *)o, 0x80, 0, 0, 1);
      return;
    }
    if (Unk_006370f0((f32 *)((u8 *)o + 0x5c), (Unk00637080Obj *)o) == 0) {
      Player_ClearContext((struct GameObject_s *)o, 0);
      o->slot = (u8)g_unk00960554;
      ((Unk006371b0 *)o)->Update();
      i16 sfx = o->mid->info->sfx;
      if (sfx != -1) {
        PlaySfxById(sfx, (nuvec_s *)&o->x80);
      }
    }
  }
}

struct Unk00637430Inner {
  char pad0[0xac];
  f32 fac;
};
struct Unk00637430Mid {
  char pad0[0x24];
  Unk00637430Inner *in24;
};
struct Unk00637430Model {
  char pad0[0xc];
  i32 *tab;
};
struct Unk00637430Obj {
  char pad0[0x50];
  Unk00637430Model *model;
  Unk00637430Mid *mid;
  char pad58[2];
  u16 angle;
  char pad5c[0x9d0 - 0x5c];
  u16 anim;
  char pad9d2[0x1440 - 0x9d2];
  f32 f1440;
  char pad1444[4];
  f32 f1448;
};
struct CHARACTERMODEL_s;
f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);

// FUNCTION: LEGOBATMAN 0x00637430
i32 FUN_00637430(Unk00637430Obj *o) {
  f32 speed;
  u16 a = o->anim;
  if ((i16)a != -1 && o->model->tab[(i16)o->anim] != 0) {
    Unk00637430Model *m = o->model;
    speed = AnimSpeedZ((CHARACTERMODEL_s *)m, (i16)o->anim);
  } else if (o->anim == (u16)g_unk00961a68) {
    speed = o->mid->in24->fac;
  } else {
    speed = 0.0f;
  }
  o->f1440 = NuSinApprox(o->angle) * speed;
  o->f1448 = NuSinApprox(o->angle + 0x4000) * speed;
  return 0;
}

struct GameObject_s;
// GLOBAL: LEGOBATMAN 0x00ab3980
extern GameObject_s *player;
// GLOBAL: LEGOBATMAN 0x00ab3984
extern GameObject_s *player2;

// FUNCTION: LEGOBATMAN 0x006374b0
i32 FUN_006374b0(void) {
  i32 id = g_unk00960554;
  if (id != -1) {
    if (player != 0 && ((Unk637200Obj *)player)->slot == id) {
      return 1;
    }
    if (player2 != 0 && ((Unk637200Obj *)player2)->slot == id) {
      return 1;
    }
  }
  return 0;
}

struct Unk006374f0Obj {
  char pad0[0x5c];
  f32 pos[1];
  char pad60[0x19c - 0x60];
  f32 pos2[1];
  char pad1a0[0x1fc - 0x1a0];
  u32 flags;
  char pad200[0x15b0 - 0x200];
  i16 slot;
  char pad15b2[0x1648 - 0x15b2];
};
extern i32 HIGHGAMEOBJECT;
extern GameObject_s *Obj;

// FUNCTION: LEGOBATMAN 0x006374f0
void FUN_006374f0(i32 a, i32 b) {
  Unk006374f0Obj *o = (Unk006374f0Obj *)Obj;
  i32 i = 0;
  g_unk00acde90 = 0;
  g_unk00acde94 = 0;
  for (; i < HIGHGAMEOBJECT; i++, o++) {
    if ((o->flags & 1) && (o->flags & 0x1000)) {
      if (PlayerItems_GetAllCarriedItemFlags((GameObject_s *)o) & 0x80) {
        FUN_00636f40(o->pos, 1.0f);
      }
      if (o->slot == a) {
        FUN_00637020(o->pos2, 0.75f, 1);
      } else if (o->slot == b) {
        FUN_00637020(o->pos2, 0.75f, 2);
      }
    }
  }
}
