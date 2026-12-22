// batman/unk_004f28c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include <math.h>

// FUNCTION: LEGOBATMAN 0x004f28c0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x004f28e0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004f29a0
static f32 NuCosApprox(i32 angle);

// FUNCTION: LEGOBATMAN 0x004f2b90
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004f28c0(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

struct CHEAT_s;
extern i32 g_unk009cceb4;
extern CHEAT_s g_unk00937280;
i32 Cheat_IsOn(CHEAT_s *cheat);
u16 GamePad_InputAngle(char *object, void *pad);
u16 TurnRot(u16 current, u16 target, i32 rate, i32 *difference);
u16 SeekRot(u16 current, u16 target, f32 rate);

struct nuhspecial_s;
struct Unk004f2bc0Slot {
  char *obj;
  i32 a;
  f32 b;
  u16 c;
  char pad[0x30 - 0x12];
};
extern Unk004f2bc0Slot g_unk009cce68[2];
extern f32 g_unk00850fa4, g_unk008514cc, g_unk008570a4, g_unk0085caec,
    g_unk00851400, g_unk008510a4, g_unk008510f4, g_unk00851120, g_unk008515b0;
struct Unk3f {
  f32 x, y, z;
};
extern Unk3f g_unk0095fd38;
char *FUN_0066b920(char *world, i32 value);
i32 Unk006661b0(char *world, nuhspecial_s *special, char *name);

f32 NuFsqrt(f32 f);
f32 NuFmin(f32 a, f32 b);
f32 NuFmax(f32 a, f32 b);

// Arc sine in radians (same polynomial as NuASin in nuinline_unk.h, without the
// final angle scale).
// FUNCTION: LEGOBATMAN 0x004f29c0
f32 FUN_004f29c0(f32 value) {
  f32 absolute = NuFabs(value);
  f32 root = NuFsqrt(1.0f - value * value);
  f32 small = NuFmin(root, absolute);
  f64 step = (absolute - 0.70710677f) * (f64)3.40282e+38f;
  f32 side = NuFmax(step < 1.0 ? step : 1.0, -1.0f);
  f32 sign = NuFmin(value * (f64)3.40282e+38f, 1.0f);
  sign = NuFmax(sign, -1.0f);
  f32 d = side * sign + sign;
#define POW2(x) ((x) * (x))
#define POW3(x) ((x) * POW2(x))
#define POW4(x) (POW2(x) * POW2(x))
#define POW5(x) (POW2(x) * POW3(x))
  f32 angle =
      d * 0.785398f + (-1.0f * (side * sign * small)) +
      (-0.166667f * (side * sign * small) * POW2(side * sign * small)) +
      (-0.075f * POW2(side * sign * small) * POW3(side * sign * small)) +
      (-0.0446429f * POW3(side * sign * small) * POW4(side * sign * small)) +
      (-0.0303819f * POW4(side * sign * small) * POW5(side * sign * small));
#undef POW2
#undef POW3
#undef POW4
#undef POW5
  return angle;
}

// STUB: LEGOBATMAN 0x004f2bc0
void FUN_004f2bc0(char *world) {
  for (Unk004f2bc0Slot *slot = g_unk009cce68; slot < g_unk009cce68 + 2;
       slot++) {
    char *o = FUN_0066b920(world, 10);
    slot->obj = o;
    if (o == 0)
      continue;
    slot->c = 0;
    slot->b = 0.0f;
    slot->a = 0;
    *(f32 *)(o + 0x84) = 0.0f;
    *(u16 *)(o + 0x54) = *(u16 *)(o + 0x14);
    *(u16 *)(o + 0x1d0) &= 0xfff0;
    *(f32 *)(o + 0x90) = g_unk00850fa4;
    *(f32 *)(o + 0x9c) = g_unk00850fa4;
    *(u8 *)(o + 0x190) = 1;
    *(f32 *)(o + 0x98) = g_unk00850fa4;
    *(u32 *)(o + 0x18) = 0x1a007;
    *(f32 *)(o + 0x94) = g_unk00850fa4;
    *(u32 *)(o + 0x88) = 0;
    *(u32 *)(o + 0x8c) = 0;
    *(f32 *)(o + 0xa0) = g_unk008514cc;
    *(u16 *)(o + 0xa8) = 0;
    *(u32 *)(o + 0xa4) = 0;
    *(f32 *)(o + 0x34) = 1.0f;
    *(u32 *)(o + 0xac) = 0;
    *(f32 *)(o + 0x38) = 1.0f;
    *(u32 *)(o + 0xb0) = 0;
    *(f32 *)(o + 0x3c) = 1.0f;
    *(f32 *)(o + 0x40) = 1.0f;
    *(f32 *)(o + 0x58) = g_unk008570a4;
    *(f32 *)(o + 0x5c) = g_unk008570a4;
    *(f32 *)(o + 0x60) = g_unk008570a4;
    *(f32 *)(o + 0x64) = g_unk0085caec;
    *(f32 *)(o + 0x68) = g_unk008570a4;
    *(f32 *)(o + 0x6c) = g_unk00851400;
    *(f32 *)(o + 0x70) = g_unk008510a4;
    *(f32 *)(o + 0x74) = g_unk008510f4;
    *(f32 *)(o + 0x78) = g_unk008510a4;
    *(f32 *)(o + 0x7c) = 1.0f;
    *(f32 *)(o + 0xb4) = 1.0f;
    *(f32 *)(o + 0x1a0) = 1.0f;
    *(f32 *)(o + 0x1a4) = g_unk0095fd38.x;
    *(f32 *)(o + 0x1a8) = g_unk0095fd38.y;
    *(f32 *)(o + 0x1ac) = g_unk0095fd38.z;
    *(f32 *)(o + 0x18c) = g_unk00851120;
    *(f32 *)(o + 0x188) = g_unk00851120;
    *(u32 *)(o + 0xbc) = 0;
    *(u32 *)(o + 0xc0) = 0;
    *(u32 *)(o + 0xc4) = 0;
    Unk006661b0(world, (nuhspecial_s *)(o + 0xbc), (char *)0x85d3a4);
    *(f32 *)(o + 0xc8) = g_unk008515b0;
  }
}

struct nuvec_s {
  f32 x, y, z;
};
struct Unk004f3110Slot {
  nuvec_s pos;   // 0x00
  nuvec_s hit;   // 0x0c
  char *obj;     // 0x18
  char *target;  // 0x1c
  f32 f20;       // 0x20
  f32 best_dist; // 0x24
  f32 f28;       // 0x28
  u16 state;     // 0x2c
  i16 index;     // 0x2e
};
// GLOBAL: LEGOBATMAN 0x009cce50
extern Unk004f3110Slot g_unk009cce50[2];
// GLOBAL: LEGOBATMAN 0x00ab3648
extern i32 g_unk00ab3648;
// GLOBAL: LEGOBATMAN 0x00ab364c
extern char *g_unk00ab364c;
struct Unk004f3110Obj {
  char raw[0x1648];
};
#define OBJ(n) (((Unk004f3110Obj *)g_unk00ab364c)[n])
// GLOBAL: LEGOBATMAN 0x00851ae8
extern const f64 g_unk00851ae8;
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
i32 NewRayCastScaleYMask(nuvec_s *position, nuvec_s *movement, f32 radius,
                         f32 scale_y, i32 scan_flags, u32 terrain_mask);

// GLOBAL: LEGOBATMAN 0x0095f624
extern char *g_unk0095f624;
// GLOBAL: LEGOBATMAN 0x00851088
extern const f64 g_unk00851088;
// GLOBAL: LEGOBATMAN 0x008510a8
extern const f64 g_unk008510a8;
// GLOBAL: LEGOBATMAN 0x00850f88
extern const f64 g_unk00850f88;
// GLOBAL: LEGOBATMAN 0x0085d3b8
extern const f64 g_unk0085d3b8;
// GLOBAL: LEGOBATMAN 0x00851344
extern const f32 g_unk00851344;
// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;
f32 NuRandFloat(void);
f32 NuVecDot(nuvec_s *a, nuvec_s *b);
f32 FUN_004f29c0(f32 x);

struct Unk004f2da0Part {
  nuvec_s pos; // 0x00
  nuvec_s dir; // 0x0c
  f32 angle;   // 0x18
  f32 f1c;     // 0x1c
  f32 f20;     // 0x20
  char p24[4];
  u8 f28; // 0x28
  char p29[3];
  f32 f2c, f30, f34;
};
struct Unk004f2da0Obj {
  char p00[0x10];
  Unk004f2da0Part *parts; // 0x10
  u16 count;              // 0x14
  char p16[0x28 - 0x16];
  nuvec_s v28; // 0x28
  char p34[0x6c - 0x34];
  f32 f6c; // 0x6c
  f32 f70; // 0x70
  f32 f74; // 0x74
};

// STUB: LEGOBATMAN 0x004f2da0
static void FUN_004f2da0(char *target) {
  i32 n = 0;
  if (target != 0) {
    i32 k = 0;
    Unk004f3110Slot *p = &g_unk009cce50[0];
    do {
      if (p->obj == 0) {
        return;
      }
      if (p->target == 0) {
        break;
      }
      if (p->target == target && (*(u8 *)(p->obj + 0x1d0) & 2) != 0) {
        return;
      }
      p++;
      k++;
    } while (p < &g_unk009cce50[2]);
    if (k != 2) {
      g_unk009cce50[k].f20 = 0.0f;
      g_unk009cce50[k].target = target;
      Unk004f2da0Obj *o = (Unk004f2da0Obj *)g_unk009cce50[k].obj;
      g_unk009cce50[k].f28 = g_unk00851120;
      g_unk009cce50[k].state = 1;
      g_unk009cce50[k].index = 0;
      g_unk009cce50[k].best_dist = g_unk00851344;
      g_unk009cce50[k].pos = *(nuvec_s *)(g_unk0095f624 + 0x11c);
      g_unk009cce50[k].pos.y = g_unk009cce50[k].pos.y + g_unk008510a8;
      f64 t0 = NuRandFloat();
      g_unk009cce50[k].pos.x =
          (t0 + t0 - g_unk00851088) + g_unk009cce50[k].pos.x;
      o->v28 = g_unk009cce50[k].pos;
      o->f70 = g_unk008514cc;
      o->f74 = g_unk008510a4;
      if (o->count != 0) {
        i32 j = 0;
        do {
          Unk004f2da0Part *e = (Unk004f2da0Part *)((char *)o->parts + n);
          e->pos = g_unk009cce50[k].pos;
          nuvec_s r;
          f64 t1 = NuRandFloat();
          r.x = t1 + t1 - g_unk00851088;
          f64 t2 = NuRandFloat();
          r.y = t2 + t2 - g_unk00851088;
          f64 t3 = NuRandFloat();
          r.z = t3 + t3 - g_unk00851088;
          ((Unk004f2da0Part *)((char *)o->parts + n))->angle =
              g_unk00850f88 - FUN_004f29c0(NuVecDot(&r, &v001));
          if (r.x < 0.0f) {
            ((Unk004f2da0Part *)((char *)o->parts + n))->angle =
                g_unk0085d3b8 -
                ((Unk004f2da0Part *)((char *)o->parts + n))->angle;
          }
          ((Unk004f2da0Part *)((char *)o->parts + n))->dir = r;
          ((Unk004f2da0Part *)((char *)o->parts + n))->f1c = o->f6c;
          j++;
          ((Unk004f2da0Part *)((char *)o->parts + n))->f2c = 0.0f;
          ((Unk004f2da0Part *)((char *)o->parts + n))->f30 = 0.0f;
          ((Unk004f2da0Part *)((char *)o->parts + n))->f34 = 0.0f;
          ((Unk004f2da0Part *)((char *)o->parts + n))->f28 = 0;
          ((Unk004f2da0Part *)((char *)o->parts + n))->f20 = 0.0f;
          n += 0x38;
        } while (j < o->count);
      }
    }
  }
}

void Unk_Caller_004f2da0(char *t) { FUN_004f2da0(t); }

struct Unk004f3070Obj {
  char p00[0x1c];
  nuvec_s v1c;
  nuvec_s v28;
  char p34[0x90 - 0x34];
  f32 f90;
  char p94[0x1d0 - 0x94];
  u16 flags;
};

// FUNCTION: LEGOBATMAN 0x004f3070
static void FUN_004f3070(u32 index) {
  if (index < 2) {
    Unk004f3070Obj *o = (Unk004f3070Obj *)g_unk009cce50[index].obj;
    if (o != 0 && g_unk009cce50[index].target != 0) {
      g_unk009cce50[index].state = 2;
      o->flags = (o->flags & 0xfff7) | 7;
      o->v1c = g_unk009cce50[index].hit;
      o->v1c.y = o->f90 + o->v1c.y;
      o->v28 = g_unk009cce50[index].pos;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004f3110
i32 FUN_004f3110(u32 index) {
  if (index >= 2) {
    g_unk009cce50[index].state = 0;
    return -1;
  }
  i32 i = g_unk009cce50[index].index;
  if (i < g_unk00ab3648) {
    do {
      if ((*(u32 *)((char *)&OBJ(i) + 0x1fc) & 0x1000) != 0 &&
          *(u8 *)((char *)&OBJ(i) + 0x257) == 0 &&
          *(u8 *)((char *)&OBJ(i) + 0x254) != 0 &&
          *(u8 *)((char *)&OBJ(i) + 0x24c) == 0xff &&
          (*(u8 *)((char *)&OBJ(i) + 0x1f8) & 1) != 0) {
        f32 d =
            NuVecDistSqr((nuvec_s *)((char *)&OBJ(i) + 0x80),
                         (nuvec_s *)(g_unk009cce50[index].target + 0x80), 0);
        if (d < g_unk009cce50[index].best_dist) {
          nuvec_s dir;
          NuVecSub(&dir, (nuvec_s *)((char *)&OBJ(i) + 0x80),
                   &g_unk009cce50[index].pos);
          if (NewRayCastScaleYMask(&g_unk009cce50[index].pos, &dir, 0.0f, 1.0f,
                                   0, 0) == 0) {
            g_unk009cce50[index].best_dist = d;
            g_unk009cce50[index].hit =
                *(nuvec_s *)(g_unk00ab364c + i * 0x1648 + 0x5c);
            g_unk009cce50[index].index++;
            if (g_unk009cce50[index].index >= g_unk00ab3648) {
              goto finish;
            }
            break;
          }
        }
      }
      i++;

    } while (i < g_unk00ab3648);
  }
  if (i != g_unk00ab3648) {
    return 0;
  }
finish:
  if (g_unk009cce50[index].best_dist == g_unk00851ae8) {
    g_unk009cce50[index].hit = *(nuvec_s *)(g_unk009cce50[index].target + 0x5c);
  }
  FUN_004f3070(index);
  return 1;
}

struct GameObject_s;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x00944024
extern const f32 g_unk00944024;
void SeekVec(nuvec_s *result, nuvec_s *current, nuvec_s *target, f32 rate);
i32 NuAtan2D(f32 dx, f32 dy);
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage,
              u32 flags, i32 probe, i32 context);

#define S g_unk009cce50[index]
#define SOBJ ((Unk004f3070Obj *)S.obj)

// STUB: LEGOBATMAN 0x004f3370
static void FUN_004f3370(u32 index) {
  if (index >= 2) {
    return;
  }
  if (S.obj == 0 || S.target == 0 || (SOBJ->flags & 2) == 0) {
    return;
  }
  f32 t = S.f20 + FRAMETIME;
  S.f20 = t;
  if (S.state == 2) {
    if (*(u8 *)(S.target + 0x9db) != 0x54) {
      S.state = 3;
      S.f20 = 0.0f;
      SOBJ->v1c = *(nuvec_s *)(g_unk0095f624 + 0x11c);
      SOBJ->v1c.y = (f32)(SOBJ->v1c.y + g_unk00851088);
      Unk004f3070Obj *p = SOBJ;
      p->v1c.x = NuRandFloat() * 2.0f - g_unk00851088 + p->v1c.x;
      return;
    }
    S.f28 -= FRAMETIME;
    char *found = 0;
    i32 i = 0;
    f32 best = g_unk00851344;
    if (g_unk00ab3648 > 0) {
      do {
        char *o = (char *)&OBJ(i);
        if ((*(u32 *)(o + 0x1fc) & 0x1000) != 0 && *(u8 *)(o + 0x257) == 0 &&
            *(u8 *)(o + 0x254) != 0 && *(u8 *)(o + 0x24c) == 0xff &&
            (*(u8 *)(o + 0x1f8) & 1) != 0 &&
            (*(u32 *)(o + 0x140c) & 0x80000000) == 0) {
          f32 d =
              NuVecDistSqr((nuvec_s *)(S.obj + 0x28), (nuvec_s *)(o + 0x80), 0);
          if (d < best) {
            if (d < g_unk00944024 && S.f28 > 0.0f) {
              goto none;
            }
            if (*(u8 *)((char *)&OBJ(i) + 0x9db) != 0x5a) {
              best = d;
              found = (char *)&OBJ(i);
            }
          }
        }
        i++;
      } while (i < g_unk00ab3648);
    }
    if (found != 0) {
      SOBJ->v1c = *(nuvec_s *)(found + 0x5c);
      Unk004f3070Obj *p = SOBJ;
      p->v1c.y = p->f90 + p->v1c.y;
      if (S.f28 < 0.0f) {
        S.f28 = 1.0f;
        if (ObjHitObj((GameObject_s *)S.target, (GameObject_s *)found, 0,
                      0x40000, 0, 1) != 0) {
          char *tg = S.target;
          i32 a = NuAtan2D(*(f32 *)(tg + 0x5c) - *(f32 *)(found + 0x5c),
                           *(f32 *)(tg + 0x64) - *(f32 *)(found + 0x64));
          *(u16 *)(found + 0x246) = a;
          *(u16 *)(found + 0x58) = a;
          *(u16 *)(found + 0x5a) = a;
        }
      }
      goto seek;
    }
  none:
    if (best == g_unk00851ae8) {
      SOBJ->v1c = *(nuvec_s *)(S.target + 0x5c);
      Unk004f3070Obj *p = SOBJ;
      p->v1c.y = p->f90 + p->v1c.y;
    }
    goto seek;
  }
  if (S.state == 3) {
    if (*(u8 *)(S.target + 0x9db) == 0x54) {
      S.state = 2;
      S.f28 = g_unk00851120;
      return;
    }
    if (t > 2.0f) {
      S.state = 0;
      S.target = 0;
      SOBJ->flags &= 0xfffd;
      SOBJ->flags &= 0xfffe;
      SOBJ->flags |= 8;
      return;
    }
  }
seek:
  SeekVec(&SOBJ->v28, &SOBJ->v28, &SOBJ->v1c, 1.0f);
}

void Unk_Caller_004f3370(u32 i) { FUN_004f3370(i); }
#undef S
#undef SOBJ

struct ANIMPACKET_s;
struct GIZMOBLOWUP_s;
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 a, i32 b);
i32 RotDiff(u16 current, u16 target);
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
i32 qrand(void);
i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type,
                      i32 damage, GameObject_s *object, i32 flags);
void NewBuzzFrames(void *pad, i32 frames, i32 arg);
void Unk_005d52f0(i32 id);
i32 FUN_005cfd10(char *obj);
// GLOBAL: LEGOBATMAN 0x00937270
extern CHEAT_s g_unk00937270;
// GLOBAL: LEGOBATMAN 0x00937290
extern CHEAT_s g_unk00937290;
// GLOBAL: LEGOBATMAN 0x009cceb0
extern i32 g_unk009cceb0;
// GLOBAL: LEGOBATMAN 0x0095f730
extern u32 g_unk0095f730;
// GLOBAL: LEGOBATMAN 0x00944020
extern f32 g_unk00944020;
// GLOBAL: LEGOBATMAN 0x00960e1c
extern i32 g_unk00960e1c;
// GLOBAL: LEGOBATMAN 0x00961b10
extern u16 g_unk00961b10;
// GLOBAL: LEGOBATMAN 0x00961b14
extern i16 g_unk00961b14;
struct Unk004f37e0CInfo {
  char pad0[8];
  u64 flags;
};
// GLOBAL: LEGOBATMAN 0x0094176c
extern Unk004f37e0CInfo *g_unk0094176c;

#define F32(o, off) (*(f32 *)((o) + (off)))
#define U16(o, off) (*(u16 *)((o) + (off)))
#define U8(o, off) (*(u8 *)((o) + (off)))
#define PTR(o, off) (*(char **)((o) + (off)))

// STUB: LEGOBATMAN 0x004f37e0
void FUN_004f37e0(void *w, GameObject_s *o2) {
  char *obj = (char *)o2;
  char *world = (char *)w;
  char *list2[0x100];
  char *list[0x40];
  nuvec_s dir, tmp, lo, hi;
  f32 dot;
  f32 t;
  i32 i, n, k;
  char *o;
  char *g;
  if (U8(obj, 0x9db) == 0x54) {
    U16(obj, 0x9d0) = U16(obj, 0x9d2);
    if (U8(obj, 0x9df) == 1 &&
        *(i32 *)(PTR(PTR(obj, 0x50), 0xc) + 0x5e8) != 0) {
      t = (f32)RotDiff(U16(obj, 0x15aa), U16(obj, 0x246)) / FRAMETIME;
      t = (f32)fabs(t);
      if (t > 8192.0f)
        U16(obj, 0x9d0) = 0x17a;
    }
    {
      i32 id = *(i16 *)(obj + 0x9d0);
      if (*(i32 *)(PTR(PTR(obj, 0x50), 0xc) + id * 4) != 0 &&
          AnimPlaying((ANIMPACKET_s *)(obj + 8), id, 1, 0) == 0)
        goto done;
    }
    GameAudio_PlaySfx(0x9d, (nuvec_s *)(obj + 0x80), 0, 0);
    t = FRAMETIME;
    F32(obj, 0x98c) = t + F32(obj, 0x98c);
    if (F32(obj, 0x998) < 0.2f &&
        (*(u32 *)(PTR(obj, 0x112c) + 4) & g_unk0095f730))
      F32(obj, 0x998) = 0.2f;
    if ((F32(obj, 0x998) = t = F32(obj, 0x998) - FRAMETIME) <= 0.0f) {
      U8(obj, 0x9db) = 0xff;
      goto done;
    }
    if (F32(obj, 0x988) > 0.0f && F32(obj, 0x98c) > F32(obj, 0x988)) {
      U8(obj, 0x9db) = 0xff;
      goto done;
    }
    if (!(F32(obj, 0x98c) >= 0.5f))
      goto done;
    NuVecRotateY(&dir, &v001, U16(obj, 0x246));
    if (Cheat_IsOn(&g_unk00937270)) {
      lo.x = F32(obj, 0x80) - 1.1f;
      lo.y = F32(obj, 0x84) - 1.1f;
      lo.z = F32(obj, 0x88) - 1.1f;
      hi.x = F32(obj, 0x80) + 1.1f;
      hi.y = F32(obj, 0x84) + 1.1f;
      hi.z = F32(obj, 0x88) + 1.1f;
      n = 0;
      o = g_unk00ab364c;
      for (i = 0; i < g_unk00ab3648; i++, o += 0x1648) {
        if (!(*(u32 *)(o + 0x1fc) & 1) || !(*(u32 *)(o + 0x1fc) & 0x1000))
          continue;
        if (U8(o, 0x257) != 0 || (*(u32 *)(o + 0x140c) & 0x80000000) ||
            U8(o, 0x24c) != 0xff || *(i32 *)(o + 0x1158) != 0 ||
            U8(o, 0x24d) == 0)
          continue;
        if (g_unk0094176c[(i8)U8(o, 0x9db)].flags & 0x432008000ULL)
          continue;
        if (F32(o, 0x80) < lo.x || F32(o, 0x80) > hi.x || F32(o, 0x88) < lo.z ||
            F32(o, 0x88) > hi.z || F32(o, 0x84) < lo.y || F32(o, 0x84) > hi.y)
          continue;
        if (g_unk009cceb0 != 0 && Cheat_IsOn(&g_unk00937280) == 0) {
          if (NuVecDistSqr((nuvec_s *)(o + 0x80), (nuvec_s *)(obj + 0x80),
                           &tmp) > g_unk00944020)
            continue;
          NuVecNorm(&tmp, &tmp);
          dot = NuVecDot(&tmp, &dir);
          if (!(dot >= NuSinApprox(0x5a4f)))
            continue;
        }
        if (n < 0x40)
          list[n++] = o;
      }
      if (n > 0 && ParticlesPerSecond(5.0f, FRAMETIME) > 0) {
        o = list[qrand() / (0xffff / n + 1)];
        if (ObjHitObj((GameObject_s *)obj, (GameObject_s *)o, 0, 0x40000, 0,
                      1) != 0) {
          i32 a = NuAtan2D(F32(obj, 0x5c) - F32(o, 0x5c),
                           F32(obj, 0x64) - F32(o, 0x64));
          U16(o, 0x246) = a;
          U16(o, 0x58) = a;
          U16(o, 0x5a) = a;
        }
      }
    }
    g = PTR(world, 0x5230);
    if (g != 0) {
      lo.x = F32(obj, 0x80) - 1.7f;
      lo.y = F32(obj, 0x84) - 1.7f;
      lo.z = F32(obj, 0x88) - 1.7f;
      hi.x = F32(obj, 0x80) + 1.7f;
      hi.y = F32(obj, 0x84) + 1.7f;
      hi.z = F32(obj, 0x88) + 1.7f;
      n = 0;
      for (i = 0; i < *(i32 *)(world + 0x5228); i++, g += 0x12c) {
        u32 fl = *(u32 *)(g + 0xa0);
        if ((fl & 1) || !(fl & 0x800000) || !(fl & 0x4000) ||
            !(U8(g, 0xa4) & 0x40))
          continue;
        if (F32(g, 0x58) < lo.x || F32(g, 0x58) > hi.x || F32(g, 0x60) < lo.z ||
            F32(g, 0x60) > hi.z || F32(g, 0x5c) < lo.y || F32(g, 0x5c) > hi.y)
          continue;
        if (g_unk009cceb0 != 0 && Cheat_IsOn(&g_unk00937280) == 0) {
          if (NuVecDistSqr((nuvec_s *)(g + 0x40), (nuvec_s *)(obj + 0x80),
                           &tmp) > 2.89f)
            continue;
          NuVecNorm(&tmp, &tmp);
          dot = NuVecDot(&tmp, &dir);
          if (!(dot >= NuSinApprox(0x5a4f)))
            continue;
        }
        if (n < 0x100)
          list2[n++] = g;
      }
      if (n > 0 && ParticlesPerSecond(5.0f, FRAMETIME) > 0) {
        GIZMOBLOWUP_s *blowup =
            (GIZMOBLOWUP_s *)list2[qrand() / (0xffff / n + 1)];
        GizmoBlowupBlowup(blowup, 1, 6, 1, 0, 1);
        NewBuzzFrames(*(void **)PTR(obj, 0x112c), 2, 0);
        if (*(u8 *)(obj + 0x1fc) & 0x80)
          Unk_005d52f0(g_unk00960e1c);
      }
    }
  } else if (U8(obj, 0x24d) != 0 && FUN_005cfd10(obj) != 0 &&
             (*(u32 *)(PTR(obj, 0x112c) + 8) & g_unk0095f730)) {
    u16 id, id2;
    U8(obj, 0x9db) = 0x54;
    if (Cheat_IsOn(&g_unk00937280) && g_unk00961b14 != -1 &&
        *(i32 *)(PTR(PTR(obj, 0x50), 0xc) + g_unk00961b14 * 4) != 0) {
      id = g_unk00961b14;
      id2 = g_unk00961b14;
      U8(obj, 0x9df) = 2;
    } else {
      id = g_unk00961b10;
      id2 = g_unk00961b10;
      U8(obj, 0x9df) = 1;
    }
    F32(obj, 0x98c) = 0.0f;
    F32(obj, 0x998) = 0.3f;
    U16(obj, 0x9d0) = id2;
    U16(obj, 0x9d2) = id;
    if (*(u32 *)(PTR(PTR(obj, 0x54), 0x24) + 0x148) & 0x800000)
      F32(obj, 0x988) = 4.8f;
    else
      F32(obj, 0x988) = 0.0f;
    if (Cheat_IsOn(&g_unk00937290))
      FUN_004f2da0(obj);
  }
done:
  for (k = 0; k < 2; k++) {
    if (g_unk009cce50[k].obj != 0) {
      if ((i16)g_unk009cce50[k].state == 1)
        FUN_004f3110(k);
      else if ((i16)g_unk009cce50[k].state >= 2)
        FUN_004f3370(k);
    }
  }
}
#undef F32
#undef U16
#undef U8
#undef PTR

// FUNCTION: LEGOBATMAN 0x004f4280
i32 FUN_004f4280(char *obj) {
  if (g_unk009cceb4 != 0 && Cheat_IsOn(&g_unk00937280) == 0) {
    char *pad = *(char **)(obj + 0x112c);
    if (*(f32 *)(pad + 0x28) > 0.0f)
      *(u16 *)(obj + 0x5a) = GamePad_InputAngle(obj, pad);
  }
  *(u16 *)(obj + 0x58) =
      TurnRot(*(u16 *)(obj + 0x58), *(u16 *)(obj + 0x5a), 0x8000, 0);
  *(u16 *)(obj + 0x246) =
      SeekRot(*(u16 *)(obj + 0x246), *(u16 *)(obj + 0x58), 10.0f);
  *(u16 *)(obj + 0x5a) = *(u16 *)(obj + 0x58);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004f4330
void Unk_004f4330(void) {}
