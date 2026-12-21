// batman/unk_00418d80.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x00418d80
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00418da0
static i32 NuAngSubInline(i32 a, i32 b);
// FUNCTION: LEGOBATMAN 0x00418dc0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00418e80
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00418ea0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00418d80(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_00418da0(f32 *v, i32 i) {
  v[1] = (f32)NuAngSubInline(i, (i32)v[0]);
}

struct Unk00419830Vec {
  f32 x, y, z;
};

struct Unk00419830Player {
  u8 pad0[0x80];
  Unk00419830Vec pos;
};

// GLOBAL: LEGOBATMAN 0x00ab3980
extern Unk00419830Player *g_unk00ab3980;
// GLOBAL: LEGOBATMAN 0x00936168
extern void *g_unk00936168;
// GLOBAL: LEGOBATMAN 0x0093616c
extern Unk00419830Vec g_unk0093616c;
// GLOBAL: LEGOBATMAN 0x0093618c
extern i32 g_unk0093618c;

// FUNCTION: LEGOBATMAN 0x00419830
void ViewCamSetActive(void *cam, i32 flag) {
  if (g_unk00ab3980 == 0)
    return;
  g_unk00936168 = cam;
  if (cam != 0) {
    g_unk0093618c = flag;
    g_unk0093616c = g_unk00ab3980->pos;
  } else {
    g_unk0093618c = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x004198a0
void *GetUnk00936168() { return g_unk00936168; }

// FUNCTION: LEGOBATMAN 0x004198b0
i32 GetUnk0093618c() { return g_unk0093618c; }

// FUNCTION: LEGOBATMAN 0x004198c0
Unk00419830Vec *GetUnk0093616cPtr() { return &g_unk0093616c; }

// FUNCTION: LEGOBATMAN 0x004198d0
void Unk004198d0(void) {}

#include <stdlib.h>
i32 RotDiff(u16 current, u16 target);

struct Unk00419f90Obj {
  char pad0[0x246];
  u16 f246;
  char pad248[0x896 - 0x248];
  u16 f896;
  char pad898[0x988 - 0x898];
  f32 f988;
  f32 f98c;
  char pad990[0x998 - 0x990];
  f32 f998;
  char pad99c[0x9d9 - 0x99c];
  u8 f9d9;
  char pad9da[0x9db - 0x9da];
  signed char f9db;
  char pad9dc[0x1325 - 0x9dc];
  u8 f1325;
};

struct Unk4198e0Vec {
  f32 x, y, z;
};
struct Unk4198e0Player {
  char pad0[0x1fc];
  u8 f1fc;
};
extern Unk4198e0Player *Player[2];
extern i32 LookAtBoth;
extern i32 g_unk009c5830;
void FUN_00418ef0(Unk4198e0Vec *out, i32 arg);
void NuVecAdd(Unk4198e0Vec *out, Unk4198e0Vec *a, Unk4198e0Vec *b);
void NuVecScale(Unk4198e0Vec *out, Unk4198e0Vec *v, f32 s);

// STUB: LEGOBATMAN 0x004198e0
void FUN_004198e0(Unk4198e0Vec *out, i32 arg) {
  Unk4198e0Vec tmp;
  i32 count;
  out->x = 0.0f;
  out->y = 0.0f;
  out->z = 0.0f;
  count = 0;
  for (Unk4198e0Player **pp = Player; (char *)pp < (char *)Player + 8; pp++) {
    Unk4198e0Player *p = *pp;
    if (p != 0 &&
        ((p->f1fc & 0x80) != 0 || LookAtBoth != 0 || g_unk009c5830 != 0)) {
      FUN_00418ef0(&tmp, arg);
      NuVecAdd(out, out, &tmp);
      count++;
    }
  }
  if (count > 0) {
    NuVecScale(out, out, 1.0f / (f32)count);
  }
}

struct Unk4199a0Def {
  u8 pad0[4];
  u8 flags4; // 0x04
};
struct Unk4199a0Surf {
  u8 pad0[0x14];
  u8 flags14; // 0x14
};
struct Unk4199a0Piece {
  u8 pad0[0x34];
  i32 plat; // 0x34
};
struct Unk4199a0Ent {
  u8 pad0[8];
  u8 count; // 0x08
  u8 pad9[0x24 - 9];
  u8 *items; // 0x24, stride 0x28, handle at +4
};
struct Unk4199a0Link {
  u8 pad0[0x34];
  Unk4199a0Ent *ent; // 0x34
  u8 pad38[0xac - 0x38];
  i16 plat; // 0xac
};
struct Unk4199a0Flags {
  u32 low : 23;
  u32 grounded : 1;
  u32 settled : 1;
};
struct Unk4199a0Obj {
  u8 pad0[0x54];
  Unk4199a0Def *def; // 0x54
  u8 pad58[4];
  f32 x, y, z; // 0x5c
  u8 pad68[0xa8 - 0x68];
  f32 fa8; // 0xa8
  u8 pada8[0x1dc - 0xac];
  f32 f1dc; // 0x1dc
  f32 f1e0; // 0x1e0
  u8 pad1e4[0x1fc - 0x1e4];
  u8 f1fc; // 0x1fc
  u8 pad1fd[0x257 - 0x1fd];
  u8 f257;
  u8 pad258[0x9bc - 0x258];
  Unk4199a0Link *link; // 0x9bc
  u8 pad9c0[0x9db - 0x9c0];
  u8 f9db;
  u8 pad9dc[0x1144 - 0x9dc];
  Unk4199a0Surf *surf; // 0x1144
  u8 pad1148[0x1158 - 0x1148];
  i32 f1158;
  u8 pad115c[0x11d4 - 0x115c];
  f32 f11d4;
  u8 pad11d8[0x120c - 0x11d8];
  f32 f120c;
  u8 pad1210[0x1310 - 0x1210];
  u8 f1310;
  u8 pad1311[0x13fc - 0x1311];
  f32 f13fc;
  f32 f1400;
  u8 pad1404[0x1410 - 0x1404];
  Unk4199a0Flags fl; // 0x1410
  u8 pad1414[0x1524 - 0x1414];
  f32 f1524;
};
struct Unk4199a0Cam {
  u8 pad0[0x11c];
  Unk4198e0Vec pos;
};
struct Unk4199a0World {
  u8 pad0[0x12c];
  Unk4199a0Piece *f12c; // 0x12c
};

struct WORLDINFO_s;
struct Unk608fc0Obj;
// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 VehicleArea;
// GLOBAL: LEGOBATMAN 0x00ab0938
extern i32 g_unk00ab0938;
// GLOBAL: LEGOBATMAN 0x00ab3998
extern i32 (*g_unk00ab3998)(void *obj);
// GLOBAL: LEGOBATMAN 0x00a9602c
extern u32 PickupFlickerFrame;
// GLOBAL: LEGOBATMAN 0x00a97d70
extern f32 g_unk00a97d70;
// GLOBAL: LEGOBATMAN 0x0095f624
extern Unk4199a0Cam *GameCam;
// GLOBAL: LEGOBATMAN 0x00960894
extern Unk4199a0World *WORLD;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern "C" f32 FRAMETIME;
i32 GetMenuID();
i32 qrand(void);
i32 TerrainPlatId(void);
f32 SeekLinearF(f32 current, f32 target, f32 step);
i32 NewRayCastScaleYMask(Unk4198e0Vec *, Unk4198e0Vec *, f32, f32, i32, u32);
i32 Obj_CheckSurfaceHeight(void *obj);
i32 FUN_0073c990(f32 v);
extern "C" void NuVecRotateX(void *v, void *v0, i32 a);
extern "C" void NuVecRotateY(void *v, void *v0, i32 a);
extern "C" void NuVecSub(void *out, void *a, void *b);
extern "C" i32 NuSpecialGetInstanceix(void *handle);
extern "C" i32 FindPlatInst(i32 instance);
Unk4199a0Link *FUN_00608fc0(WORLDINFO_s *world, Unk608fc0Obj *object, f32 r);

// STUB: LEGOBATMAN 0x004199a0
void FUN_004199a0(void) {
  if (VehicleArea != 0 && g_unk00ab0938 != 0) {
    return;
  }
  for (i32 i = 0; i < 2; i++) {
    Unk4199a0Obj *p = (Unk4199a0Obj *)Player[i];
    if (p == 0 || (p->f1fc & 0x80) == 0) {
      continue;
    }
    f32 target = 0.0f;
    if (g_unk00a97d70 != 0.0f || p->f257 != 0 || p->f9db == 0x2b ||
        0.0f < p->f120c || GetMenuID() != -1 || p->f9db == 0xf ||
        p->f1158 != 0 || (p->f1310 & 0x20) == 0 ||
        ((p->def->flags4 & 0x40) != 0 && 0.0f < p->f11d4)) {
      p->fl.grounded = 0;
      p->fl.settled = 0;
      p->f13fc = 0.0f;
      p->f1400 = 0.0f;
    } else {
      i32 prev = p->fl.grounded;
      if (g_unk00ab3998 != 0 && g_unk00ab3998(p) != 0) {
        p->fl.grounded = 0;
      } else if ((PickupFlickerFrame & 1) == 0) {
        Unk4198e0Vec a;
        Unk4198e0Vec c;
        Unk4198e0Vec e;
        a.x = 0.0f;
        a.y = 0.0f;
        a.z = qrand() * (1.0 / 65536.0) * p->f1dc;
        NuVecRotateX(&a, &a,
                     FUN_0073c990((f32)(qrand() * (1.0 / 65536.0) * -16384.0)));
        a.y = p->f1e0 / p->f1dc * a.y;
        NuVecRotateY(&a, &a, qrand());
        a.x = p->x + a.x;
        a.y = p->f1524 * p->fa8 + p->y + p->f1e0 + a.y;
        a.z = p->z + a.z;
        NuVecSub(&c, &a, &GameCam->pos);
        NuVecSub(&e, &GameCam->pos, &a);
        p->fl.grounded = 0;
        u8 t = p->f9db;
        i32 done = 0;
        if (t == 0x59 || t == 0x28 || t == 0x27) {
          if (NewRayCastScaleYMask(&a, &e, 0.0f, 1.0f, 0, 0)) {
            i32 plat = TerrainPlatId();
            i32 hit = 0;
            if (t == 0x59) {
              Unk4199a0Link *l = p->link;
              if (l != 0 && l->ent != 0) {
                for (i32 k = 0; k < l->ent->count; k++) {
                  if (plat == FindPlatInst(NuSpecialGetInstanceix(
                                  l->ent->items + k * 0x28 + 4))) {
                    p->fl.grounded = 0;
                    break;
                  }
                }
              }
              hit = 1;
            } else if (t == 0x28) {
              if (p->link != 0 && plat == p->link->plat) {
                p->fl.grounded = 0;
                hit = 1;
              }
            } else {
              Unk4199a0Link *o =
                  FUN_00608fc0((WORLDINFO_s *)WORLD, (Unk608fc0Obj *)p, 2.0f);
              if (o != 0 && plat == ((Unk4199a0Piece *)o)->plat) {
                p->fl.grounded = 0;
                hit = 1;
              }
            }
            if (hit && plat != -1) {
              done = 1;
            }
          }
        }
        if (!done) {
          p->fl.grounded =
              NewRayCastScaleYMask(&GameCam->pos, &c, 0.0f, 1.0f, 0, 0) != 0;
        }
      }
      if (Obj_CheckSurfaceHeight(p) != 0 && p->surf != 0 &&
          (p->surf->flags14 & 0x10) != 0 &&
          (WORLD->f12c->plat & 0x10000000) != 0) {
        p->fl.grounded = 1;
      }
      if ((i32)p->fl.grounded == prev) {
        if (0.3f > p->f13fc) {
          p->f13fc = p->f13fc + FRAMETIME;
          if (!(p->f13fc < 0.3f)) {
            p->f13fc = 0.3f;
            p->fl.settled = p->fl.grounded;
          }
        }
      } else {
        p->f13fc = 0.0f;
      }
    }
    if (p->fl.settled) {
      target = 1.0f;
    }
    p->f1400 = SeekLinearF(p->f1400, target, (f32)(FRAMETIME * 3.0));
  }
}

// STUB: LEGOBATMAN 0x00419f90
i32 FUN_00419f90(Unk00419f90Obj *o) {
  if (o->f1325 != 0) {
    u16 a = o->f896;
    u16 b = o->f246;
    i32 d = RotDiff(a, b);
    signed char t = o->f9db;
    f64 k = 0.8;
    i32 r = abs(d) < 0x4000;
    if (t == 0x2a) {
      if (o->f98c < o->f998 * k)
        r = 1 - r;
    } else if (t == 0x4b && o->f9d9 == 2) {
      if (o->f988 < k)
        r = 1 - r;
    }
    return r;
  }
  return 0;
}
