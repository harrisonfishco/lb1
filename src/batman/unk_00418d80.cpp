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

// GLOBAL: LEGOBATMAN 0x00960894
extern u8 *g_unk00960894;
// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 g_unk00aca574;
// GLOBAL: LEGOBATMAN 0x00960f94
extern f32 g_unk00960f94;
// GLOBAL: LEGOBATMAN 0x009c5834
extern void *g_unk009c5834[];

struct nuvec_s;
struct Unk418efVec {
  f32 x, y, z;
};
#define U418_RAW(T, p, off) (*(T *)((u8 *)(p) + (off)))

u8 *WorldInfo_CurrentlyActive(void);
f32 NuVecMagVU0(nuvec_s *v);
void *FUN_00606ea0(void *obj, void *out);
i32 FUN_005ade70(void *obj, Unk418efVec *out);
i32 GizSpinner_LookAtPos(void *obj, Unk418efVec *pos);
void FUN_00604320(void *a, Unk418efVec *out, i32 b, i32 c, i32 d, i32 e, i32 f);
void *FUN_005a7dd0(void *obj);
void *Detonator_FindOldest(void *obj, f32 range);
void GameCam_Blend(struct GAMECAMERA_s *camera, f32 duration, f32 curve,
                   i32 mode);
u8 *Grabber_FindControllerObj(void);
void FUN_005a2500(Unk418efVec *out, Unk418efVec *in, Unk418efVec *target,
                  i32 arg);
void NuVecSub(Unk418efVec *out, Unk418efVec *a, Unk418efVec *b);
void NuVecScale(Unk418efVec *out, Unk418efVec *v, f32 s);
void NuVecAdd(Unk418efVec *out, Unk418efVec *a, Unk418efVec *b);

struct Unk_00418ed0_s {
  u8 unk_00[0x4];
  f32 value; // 0x4
  f32 Get();
};

// FUNCTION: LEGOBATMAN 0x00418ed0
f32 Unk_00418ed0_s::Get() { return value; }

// GLOBAL: LEGOBATMAN 0x00aca638
extern u8 g_unk00aca638[];

// FUNCTION: LEGOBATMAN 0x00418ee0
u8 *Unk_00418ee0(void) { return g_unk00aca638; }

// STUB: LEGOBATMAN 0x00418ef0
// Camera look-at point for one player object (custom convention: obj in eax).
static void Unk418ef0(u8 *obj, Unk418efVec *out, i32 arg) {
  Unk418efVec mid, tmp;
  Unk418efVec *target;
  f32 k, hh, c;
  u8 *world;
  u8 *p0 = U418_RAW(u8 *, obj, 0x54);
  hh = (U418_RAW(f32, p0, 0x38) + U418_RAW(f32, p0, 0x34)) *
       U418_RAW(f32, p0, 0x3c) * 0.5;
  k = 0.0f;
  world = WorldInfo_CurrentlyActive();
  if (U418_RAW(u8, obj, 0x257) != 0 ||
      (U418_RAW(i8, obj, 0x9db) == 0x2b &&
       !(U418_RAW(u32, U418_RAW(u8 *, g_unk00960894, 0x12c), 0x64) &
         0x40000))) {
    if (U418_RAW(u8, obj, 0x257) != 0) {
      *out = U418_RAW(Unk418efVec, obj, 0x5c);
    } else if ((U418_RAW(u32, U418_RAW(u8 *, p0, 0x24), 0x148) & 0x20000000) &&
               0.5f > U418_RAW(f32, obj, 0x98c)) {
      *out = U418_RAW(Unk418efVec, obj, 0x5c);
    } else {
      *out = U418_RAW(Unk418efVec, obj, 0x1c0);
    }
    out->y += hh;
    if (g_unk00aca574 != 0 && (U418_RAW(u8, obj, 0x1fc) & 0x80) &&
        U418_RAW(f32, obj, 0x1544) > 0.0f) {
      f32 s;
      c = 1.0 - U418_RAW(f32, obj, 0x1544) * 0.5;
      if (c < 0.5f) {
        s = NuSinApprox((i32)(c * 2.0 * 16384.0));
      } else {
        s = NuSinApprox(0x4000 - (i32)((c - 0.5) * 2.0 * -32768.0));
      }
      c = (s + 1.0) * 0.5;
      out->x += c * U418_RAW(f32, obj, 0x68);
      out->z += c * U418_RAW(f32, obj, 0x70);
    }
    return;
  }
  target = 0;
  if (U418_RAW(u8, obj, 0x9db) == 0xf && U418_RAW(u8 *, obj, 0x9bc) != 0 &&
      (U418_RAW(u8, U418_RAW(u8 *, obj, 0x9bc), 0xae) & 0x10)) {
    u8 *p = U418_RAW(u8 *, obj, 0x9bc);
    Unk418efVec *a = (Unk418efVec *)(p + 0x64);
    Unk418efVec *b = (Unk418efVec *)(p + 0x40);
    Unk418efVec d1, d2;
    f32 inv;
    NuVecSub(&d1, b, a);
    NuVecSub(&d2, b, (Unk418efVec *)(obj + 0x5c));
    inv = 1.0f / NuVecMagVU0((nuvec_s *)&d1);
    d1.x = NuFabs(a->x - b->x) * inv;
    d1.y = NuFabs(a->y - b->y) * inv;
    d1.z = NuFabs(a->z - b->z) * inv;
    out->x = b->x - d2.x * d1.x;
    out->y = b->y - d2.y * d1.y;
    out->z = b->z - d2.y * d1.x;
    return;
  }
  out->x = U418_RAW(f32, obj, 0x5c);
  out->y = U418_RAW(f32, obj, 0x60) + hh;
  out->z = U418_RAW(f32, obj, 0x64);
  if ((U418_RAW(u32, obj, 0x1418) & 0x800) &&
      U418_RAW(u8 *, obj, 0x1158) != 0) {
    u8 *q = U418_RAW(u8 *, obj, 0x1158);
    mid.x = (U418_RAW(f32, q, 0x80) + U418_RAW(f32, obj, 0x80)) * 0.5;
    mid.y = (U418_RAW(f32, q, 0x84) + U418_RAW(f32, obj, 0x84)) * 0.5;
    mid.z = (U418_RAW(f32, q, 0x88) + U418_RAW(f32, obj, 0x88)) * 0.5;
    target = &mid;
  } else if (U418_RAW(u8 *, obj, 0x157c) != 0 &&
             U418_RAW(u8 *, U418_RAW(u8 *, obj, 0x157c), 4) != 0 &&
             g_unk00aca574 != 0) {
    target =
        (Unk418efVec *)(U418_RAW(u8 *, U418_RAW(u8 *, obj, 0x157c), 4) + 0x80);
  } else if (FUN_00606ea0(obj, out) != 0) {
    target = (Unk418efVec *)(U418_RAW(u8 *, obj, 0x9bc) + 0x10);
  } else {
    u8 *p = U418_RAW(u8 *, obj, 0x9bc);
    switch (U418_RAW(i8, obj, 0x9db)) {
    case 8:
      if (U418_RAW(u8 *, obj, 0x1618) != 0)
        target = (Unk418efVec *)(U418_RAW(u8 *, obj, 0x1618) + 0x1c);
      break;
    case 27:
      if (U418_RAW(u8 *, obj, 0x9a8) != 0)
        target = (Unk418efVec *)(U418_RAW(u8 *, obj, 0x9a8) + 0x80);
      break;
    case 29: {
      u8 *q = U418_RAW(u8 *, obj, 0x1140);
      if (q != 0 && (U418_RAW(u32, q, 0x148) & 1))
        target = (Unk418efVec *)(q + 0x30);
      break;
    }
    case 45:
      if (U418_RAW(f32, p, 0x54) > 0.0f) {
        target = (Unk418efVec *)(p + 0x34);
        k = U418_RAW(f32, p, 0x54);
      }
      break;
    case 81:
      if (U418_RAW(u8, obj, 0x9d9) == 1 && U418_RAW(f32, p, 0x6c) > 0.0f) {
        void *t = FUN_005a7dd0(p);
        k = U418_RAW(f32, U418_RAW(u8 *, obj, 0x9bc), 0x6c);
        target = (Unk418efVec *)t;
      }
      break;
    case 89:
      if (p != 0)
        target = (Unk418efVec *)(p + 0x28);
      break;
    case 70:
    case 107:
    case 108:
      if (FUN_005ade70(obj, &tmp) != 0)
        target = &tmp;
      break;
    case 40:
      if (U418_RAW(f32, p, 0x300) > 0.0f &&
          GizSpinner_LookAtPos(obj, &tmp) != 0) {
        k = U418_RAW(f32, U418_RAW(u8 *, obj, 0x9bc), 0x300);
        target = &tmp;
      }
      break;
    case 105:
      if (p != 0)
        target = (Unk418efVec *)(p + 0x10);
      break;
    case 100:
      if (p != 0 && U418_RAW(u8 *, p, 0x34) != 0) {
        FUN_00604320(U418_RAW(u8 *, p, 0x34), &tmp, 0, 0, 2, 1, 0);
        target = &tmp;
      }
      break;
    default:
      if (U418_RAW(u8, obj, 0x24c) != 0xff) {
        void *det = 0;
        if (!(g_unk00960f94 > U418_RAW(f32, obj, 0x126c))) {
          det = Detonator_FindOldest(obj, 25.0f);
          if (det != 0)
            target = (Unk418efVec *)((u8 *)det + 0xc);
        }
        if (det != g_unk009c5834[U418_RAW(i8, obj, 0x24c)])
          GameCam_Blend(0, 0.5f, 0.0f, 1);
        g_unk009c5834[U418_RAW(i8, obj, 0x24c)] = det;
      }
      break;
    }
  }
  if ((U418_RAW(u32, U418_RAW(u8 *, p0, 0x24), 0x148) & 0x8000000) &&
      U418_RAW(u8 *, world, 0x4800) != 0) {
    u8 *w = U418_RAW(u8 *, world, 0x4800);
    if (U418_RAW(u32, w, 0x694) & 0x200) {
      u8 *g = Grabber_FindControllerObj();
      if (g != 0) {
        mid.x = (U418_RAW(f32, g, 0xc08) + out->x) * 0.5;
        mid.y = out->y;
        mid.z = (U418_RAW(f32, g, 0xc10) + out->z) * 0.5;
      } else {
        mid.x = (U418_RAW(f32, w, 0x58c) + out->x) * 0.5;
        mid.y = out->y;
        mid.z = (U418_RAW(f32, w, 0x594) + out->z) * 0.5;
      }
    } else {
      mid.x = (U418_RAW(f32, w, 0x58c) + out->x) * 0.5;
      mid.y = out->y;
      mid.z = (U418_RAW(f32, w, 0x594) + out->z) * 0.5;
      target = &mid;
      k = 1.0f;
    }
  }
  if (target == 0)
    return;
  if (k != 0.0f) {
    NuVecSub(&tmp, target, out);
    NuVecScale(&tmp, &tmp, k);
    NuVecAdd(&tmp, &tmp, out);
    *out = tmp;
  } else {
    FUN_005a2500(out, out, target, arg);
  }
}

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
extern double g_unk00850ff8;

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
void NuVecAdd(Unk4198e0Vec *out, Unk4198e0Vec *a, Unk4198e0Vec *b);
void NuVecScale(Unk4198e0Vec *out, Unk4198e0Vec *v, f32 s);

// FUNCTION: LEGOBATMAN 0x004198e0
static void FUN_004198e0(i32 arg, Unk4198e0Vec *out) {
  Unk4198e0Vec tmp;
  i32 count;
  out->z = 0.0f;
  out->y = 0.0f;
  out->x = 0.0f;
  count = 0;
  for (Unk4198e0Player **pp = Player; (i32)pp < (i32)Player + 8; pp++) {
    Unk4198e0Player *p = *pp;
    if (p != 0 &&
        ((p->f1fc & 0x80) != 0 || LookAtBoth != 0 || g_unk009c5830 != 0)) {
      Unk418ef0((u8 *)p, (Unk418efVec *)&tmp, arg);
      NuVecAdd(out, out, &tmp);
      count++;
    }
  }
  if (count > 0) {
    NuVecScale(out, out, 1.0f / (f32)count);
  }
}

// Keeps FUN_004198e0 alive and static until its caller (0x41a080) is in this
// file.
void Unk_InlineUser_004198e0(Unk4198e0Vec *o, i32 a) { FUN_004198e0(a, o); }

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
extern "C" i32 TerrainPlatId(void);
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
        a.z = qrand() * (f64)(1.0f / 65535.0f) * p->f1dc;
        NuVecRotateX(
            &a, &a,
            FUN_0073c990((f32)(qrand() * (f64)(1.0f / 65535.0f) * -16384.0)));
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

// FUNCTION: LEGOBATMAN 0x00419f60
void Unk_00419f60(void) {}

// FUNCTION: LEGOBATMAN 0x00419f70
void Unk_00419f70(void) {}

// FUNCTION: LEGOBATMAN 0x00419f80
void Unk_00419f80(void) {}

// FUNCTION: LEGOBATMAN 0x00419f90
i32 FUN_00419f90(Unk00419f90Obj *o) {
  if (o->f1325 != 0) {
    u16 a = o->f896;
    u16 b = o->f246;
    i32 d = RotDiff(a, b);
    signed char t = o->f9db;
    f64 k = g_unk00850ff8;
    i32 r = abs(d) < 0x4000;
    if (t == 0x2a && o->f98c < o->f998 * k)
      r = 1 - r;
    else if (o->f9db == 0x4b && o->f9d9 == 2 && o->f988 < k)
      r = 1 - r;
    return r;
  }
  return 0;
}

struct nuvec_s;
class InteractiveDisplayManager {
public:
  void UpdateCamera_Internal(nuvec_s &pos, nuvec_s &target);
};

// FUNCTION: LEGOBATMAN 0x0041a060
void FUN_0041a060(nuvec_s *pos, nuvec_s *target) {
  ((InteractiveDisplayManager *)g_unk00aca638)
      ->UpdateCamera_Internal(*pos, *target);
}

// FUNCTION: LEGOBATMAN 0x0041cfe0
void Unk_0041cfe0(void) {}
