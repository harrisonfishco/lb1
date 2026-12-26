// batman/unk_004b5e80.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x004b5e80
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004b5e80(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct Unk4b5eb0View {
  char pad0[0x148];
  u32 flags;
};

struct GAMECHARACTERDATA_s;
// FUNCTION: LEGOBATMAN 0x004b5eb0
u32 GetUnk4b5eb0Flag(GAMECHARACTERDATA_s *p_) {
  Unk4b5eb0View *p = (Unk4b5eb0View *)p_;
  if (p != 0)
    return (p->flags >> 26) & 1;
  return 0;
}

#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
struct Unk4b5ed0Slot {
  nuvec_s pos;
  char pad[0x40 - 12];
};
struct Unk4b5ed0Data {
  char pad0[0x214];
  i8 slot214;
};
struct Unk4b5ed0Mid {
  char pad0[0x24];
  Unk4b5ed0Data *data;
};
struct Unk4b5ed0Obj {
  char pad0[0x54];
  Unk4b5ed0Mid *mid;
  char pad58[0x190 - 0x58];
  nuvec_s pos190;
  char pad19c[0xbc8 - 0x19c];
  Unk4b5ed0Slot slots[1];
};

// FUNCTION: LEGOBATMAN 0x004b5ed0
void GetUnk4b5ed0Pos(Unk4b5ed0Obj *obj, nuvec_s *out) {
  i8 s = obj->mid->data->slot214;
  if (s != -1) {
    *out = obj->slots[s].pos;
  } else {
    *out = obj->pos190;
  }
}

struct GameObject_s;
#include "../nu2api/numath/nuvec.h"
struct Unk4b5f50Inner {
  char pad0[0x8fc];
  i32 effect;
};
struct Unk4b5f50Mid {
  char pad0[8];
  Unk4b5f50Inner *inner;
};
struct Unk4b5f50World {
  char pad0[0x138];
  Unk4b5f50Mid *mid;
};
struct Unk4b5f50Obj {
  char pad0[0x80];
  nuvec_s pos;
  char pad8c[0x1298 - 0x8c];
  i32 light;
};
extern "C++" i32 rtlDynamicEnable(i32 id, i32 enabled);
extern "C++" i32 rtlDynamicSetRadii(i32 id, f32 inner, f32 outer);
extern "C++" i32 rtlDynamicSetColours(i32 id, nuvec_s *colour,
                                      nuvec_s *secondary);
extern "C++" i32 rtlDynamicSetPos(i32 id, nuvec_s *position);
i32 qrand(void);
extern void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *pos,
                                              i32 count, f32 time, i16 a, i16 b,
                                              numtx_s *c);
void NuLgtLaser(i32 type, f32 sizew, f32 sizel, f32 sizewab, nuvec_s *pos,
                nuvec_s *dir, i32 col, f32 endw, f32 len);
extern "C" i32 NewRayCastScaleYMask(nuvec_s *position, nuvec_s *movement,
                                    f32 radius, f32 scale_y, i32 scan_flags,
                                    u32 terrain_mask);
// GLOBAL: LEGOBATMAN 0x009caf2c
extern i32 g_unk009caf2c; // another lightning_type
// GLOBAL: LEGOBATMAN 0x00941534
f32 Unk941534 = 0.03f;
// GLOBAL: LEGOBATMAN 0x00941538
f32 Unk941538 = 0.2f;
// GLOBAL: LEGOBATMAN 0x0094153c
f32 Unk94153c = 0.01f;
// GLOBAL: LEGOBATMAN 0x00941540
f32 Unk941540 = 0.1f;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;

struct WORLDINFO_s;
// FUNCTION: LEGOBATMAN 0x004b5f50
// Force-lightning bolt between two points: dynamic light, laser, debris at
// each end.
void FUN_004b5f50(WORLDINFO_s *world, struct Zap4e0Obj *obj_, nuvec_s *a,
                  nuvec_s *b, f32 prob) {
  Unk4b5f50Obj *obj = (Unk4b5f50Obj *)obj_;
  nuvec_s delta;
  nuvec_s colour;
  nuvec_s position;
  nuvec_s ray;
  nuvec_s hit;
  f32 radius;
  rtlDynamicEnable(obj->light, 1);
  radius = NuVecDist(b, a, &delta) * 0.5;
  rtlDynamicSetRadii(obj->light, radius, radius + 0.5);
  colour.y = qrand() < 0x8000 ? 2.0f : 0.25f;
  colour.z = colour.x = 0.0f;
  rtlDynamicSetColours(obj->light, &colour, 0);
  position.x = delta.x * 0.5 + obj->pos.x;
  position.y = delta.y * 0.5 + obj->pos.y;
  position.z = 0.5 * delta.z + obj->pos.z;
  rtlDynamicSetPos(obj->light, &position);
  if (prob == 0.0f || prob < 2.5f) {
    NuLgtLaser(g_unk009caf2c, Unk941534, Unk941538, Unk94153c, a, &delta,
               0xff00f000, Unk941540, radius);
  } else if ((f64)qrand() > (prob - 2.5) / 2.5 * 52428.8f) {
    NuLgtLaser(g_unk009caf2c, Unk941534, Unk941538, Unk94153c, a, &delta,
               0xff00f000, Unk941540, radius);
  }
  ray = delta;
  if (NewRayCastScaleYMask(a, &ray, 0.0f, 1.0f, 0, 0)) {
    NuVecAdd(&hit, a, &ray);
    AddVariableShotDebrisEffectTimed1(
        ((Unk4b5f50World *)world)->mid->inner->effect, &hit, 60, FRAMETIME, 0,
        0, 0);
  }
  NuVecNeg(&ray, &delta);
  if (NewRayCastScaleYMask(b, &ray, 0.0f, 1.0f, 0, 0)) {
    NuVecAdd(&hit, b, &ray);
    AddVariableShotDebrisEffectTimed1(
        ((Unk4b5f50World *)world)->mid->inner->effect, &hit, 60, FRAMETIME, 0,
        0, 0);
  }
}

void ReleaseTakeOver(GameObject_s *obj, i32 a);
struct Unk4b63e0View {
  char pad0[0x9db];
  char kind;
};

struct Unk4b63a0View {
  char pad0[0x9db];
  char kind;
};

void Lever_Release(GameObject_s *obj);
f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                 f32 end_frame, i32 subtract_blend_out);
struct Unk4b62e0Mid {
  char pad0[0x564];
  i32 f564;
};
struct Unk4b62e0P50 {
  char pad0[0xc];
  Unk4b62e0Mid *mid;
};
// FUNCTION: LEGOBATMAN 0x004b62e0
void FUN_004b62e0(GameObject_s *obj) {
  char *o = (char *)obj;
  u32 flags = *(u32 *)(o + 0x1418);
  u32 t = (*(u32 *)(o + 0x1fc) ^ (flags >> 11)) & 2;
  *(u32 *)(o + 0x1fc) ^= t;
  *(i32 *)(o + 0x115c) = 0;
  if ((flags >> 11) & 1) {
    *(u32 *)(o + 0x1418) = flags & ~0x800;
    Lever_Release(obj);
    if ((*(Unk4b62e0Mid **)(*(char **)(o + 0x50) + 0xc))->f564 != 0) {
      *(char *)(o + 0x9db) = 0x77;
      *(u16 *)(o + 0x9d0) = 0x159;
      *(f32 *)(o + 0x98c) =
          AnimDuration(*(i16 *)(o + 0x15b0), 0x159, 0.0f, 0.0f, 1);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004b63a0
void ReleaseTakeOverIfFlagged(GameObject_s *obj) {
  u32 flags = *(u32 *)((char *)obj + 0x1418);
  if ((flags & 0x800) || ((Unk4b63a0View *)obj)->kind == 'j' ||
      ((Unk4b63a0View *)obj)->kind == 'w') {
    ReleaseTakeOver(obj, 1);
  }
}

// FUNCTION: LEGOBATMAN 0x004b63e0
void FUN_004b63e0(Unk4b63e0View *p) {
  char c = p->kind;
  if (c == 'j' || c == 'w') {
    ReleaseTakeOver((GameObject_s *)p, 1);
  }
}

void TakeOverGameObject(GameObject_s *obj, GameObject_s *target, i32 a, i32 b);

// FUNCTION: LEGOBATMAN 0x004b6410
i32 FUN_004b6410(GameObject_s *a, GameObject_s *b, i32 unused0, i32 unused1) {
  char *pa = (char *)a;
  char *pb = (char *)b;
  char c;
  TakeOverGameObject(a, b, 1, 1);
  u32 f = *(u32 *)(pa + 0x1fc);
  u32 t = (f << 11) ^ *(u32 *)(pa + 0x1418);
  *(u8 *)(pa + 0x9db) = 0x6a;
  *(u16 *)(pa + 0x9d0) = 0x118;
  *(u32 *)(pa + 0x1418) ^= t & 0x1000;
  *(u32 *)(pa + 0x1fc) = f | 2;
  *(u32 *)(pb + 0x1418) |= 0x800;
  if (*(i32 *)(*(char **)(*(char **)(pb + 0x50) + 0xc) + 0x568) != 0) {
    *(char *)(pb + 0x9db) = 0x77;
    *(u16 *)(pb + 0x9d0) = 0x15a;
    *(f32 *)(pb + 0x98c) =
        AnimDuration(*(i16 *)(pb + 0x15b0), 0x15a, 0.0f, 0.0f, 1);
  }
  c = *(char *)(pa + 0x1f8) & 5;
  *(char *)(pa + 0x15ae) = c;
  *(u32 *)(pa + 0x1f8) = (~(i32)c & *(u32 *)(pa + 0x1f8)) | 4;
  c = *(char *)(pb + 0x1f8) & 5;
  *(char *)(pb + 0x15ae) = c;
  *(u32 *)(pb + 0x1f8) = (~(i32)c & *(u32 *)(pb + 0x1f8)) | 4;
  *(char *)(pb + 0x15c7) = 3;
  return 1;
}

struct Unk4b6540Data {
  char pad0[0x148];
  u32 flags148;
  char pad14c[0x1f0 - 0x14c];
  i8 slot1f0;
};
struct Unk4b6540Mid {
  char pad0[0x24];
  Unk4b6540Data *data;
};
struct Unk4b6540Slot {
  nuvec_s pos;
  f32 pad[13];
};
struct Unk4b6540Obj {
  char pad0[0x54];
  Unk4b6540Mid *mid;
  char pad58[0x80 - 0x58];
  nuvec_s pos;
  char pad8c[0x190 - 0x8c];
  nuvec_s pos190;
  char pad19c[0x1fc - 0x19c];
  u32 flags1fc;
  char pad200[0x24c - 0x200];
  u8 b24c;
  char pad24d[0x254 - 0x24d];
  u8 b254;
  char pad255[0x257 - 0x255];
  u8 b257;
  char pad258[0x98c - 0x258];
  f32 timer;
  char pad990[0x9db - 0x990];
  char kind;
  char pad9dc[0x9e8 - 0x9dc];
  f32 f9e8;
  char pad9ec[0x9ed - 0x9ec];
  u8 b9ed;
  char pad9ee[0x9f0 - 0x9ee];
  Unk4b6540Obj *p9f0;
  char pad9f4[0xb64 - 0x9f4];
  i32 b64;
  i32 b68;
  char padb6c[0xbc8 - 0xb6c];
  Unk4b6540Slot slots[1];
  char padc08[0x1158 - 0xc08];
  Unk4b6540Obj *target;
  char pad115c[0x1298 - 0x115c];
  i32 light;
  char pad129c[0x1418 - 0x129c];
  u32 flags1418;
  char pad141c[0x1648 - 0x141c];
};

void GetUnk4b5ed0Pos(Unk4b5ed0Obj *obj, nuvec_s *out);
i32 FUN_004b6410(GameObject_s *a, GameObject_s *b, i32 c, i32 d);
i32 ObjLandReady(GameObject_s *obj);
void FUN_0062c880(char *obj, i32 a, i32 b);
struct Unk5e6150Obj;
void SetHeadTarget(struct HeadObj *o, nuvec_s *target, i8 prio, f32 a4, f32 a5,
                   f32 a6);
void Hint_SetComplete(i32 id);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
struct WORLDINFO_s;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
// GLOBAL: LEGOBATMAN 0x00ab3648
extern i32 HIGHGAMEOBJECT;
// GLOBAL: LEGOBATMAN 0x00ab364c
extern GameObject_s *Obj;
// GLOBAL: LEGOBATMAN 0x00960578
extern i32 g_unk00960578;
// GLOBAL: LEGOBATMAN 0x00960e8c
extern i32 g_unk00960e8c;
// GLOBAL: LEGOBATMAN 0x009c61d4
extern u32 g_unk009c61d4;

// FUNCTION: LEGOBATMAN 0x004b6540
void FUN_004b6540(GameObject_s *obj_, i32 flag) {
  Unk4b6540Obj *obj = (Unk4b6540Obj *)obj_;
  WORLDINFO_s *world;
  Unk4b6540Obj *best_target = 0;
  Unk4b6540Obj *target;
  Unk4b6540Obj *candidate;
  f32 best = 3.0f;
  f32 dist;
  f32 timer;
  nuvec_s own;
  nuvec_s other;
  i32 index;
  world = WorldInfo_CurrentlyActive();
  if (obj == 0)
    return;
  if (obj->kind == 0x77) {
    timer = obj->timer - FRAMETIME;
    obj->timer = timer;
    if (timer <= 0.0f)
      obj->kind = 0xff;
    return;
  }
  if (obj->flags1418 & 0x800) {
    target = obj->target;
    if (target == 0 || target->kind != 0x6a ||
        (target->flags1fc & 0x1000) == 0 || target->b257 != 0) {
      ReleaseTakeOver((GameObject_s *)obj, 1);
      obj->flags1418 &= ~0x800;
      return;
    }
    return;
  }
  if (obj->kind == 0x6a) {
    target = obj->target;
    if (target != 0 && (target->flags1418 & 0x800) &&
        (target->flags1fc & 0x1000) && target->b257 == 0) {
      dist = NuVecDist(&obj->pos, &target->pos, 0);
      if (dist > 5.0f) {
        ReleaseTakeOver((GameObject_s *)obj, 1);
        target->flags1418 &= ~0x800;
      }
      GameAudio_PlaySfx(0xba, &obj->pos, 0, 0);
      if (obj->light != -1) {
        i8 slot = obj->mid->data->slot1f0;
        if (slot != -1) {
          Unk4b6540Slot *s = &obj->slots[slot];
          ((i32 *)&own)[0] = ((i32 *)&obj->slots[slot])[0];
          ((i32 *)&own)[1] = ((i32 *)s)[1];
          ((i32 *)&own)[2] = ((i32 *)s)[2];
        } else {
          ((i32 *)&own)[0] = ((i32 *)&obj->pos190)[0];
          ((i32 *)&own)[1] = ((i32 *)&obj->pos190)[1];
          ((i32 *)&own)[2] = ((i32 *)&obj->pos190)[2];
        }
        GetUnk4b5ed0Pos((Unk4b5ed0Obj *)target, (nuvec_s *)&other);
        FUN_004b5f50(world, (struct Zap4e0Obj *)obj, &own, &other, dist);
      }
      return;
    }
    obj->kind = 0xff;
    return;
  }
  if ((obj->mid->data->flags148 & 0x4000000) == 0)
    return;
  if ((obj->flags1fc & 0x80) == 0)
    return;
  if (ObjLandReady((GameObject_s *)obj) == 0)
    return;
  candidate = (Unk4b6540Obj *)Obj;
  for (index = 0; index < HIGHGAMEOBJECT; index++, candidate++) {
    if ((candidate->flags1fc & 0x1000) && candidate->b257 == 0 &&
        candidate->b254 != 0 && (candidate->flags1418 & 0x2000) &&
        candidate->b24c == 0xff && (candidate->flags1418 & 0x800) == 0 &&
        candidate->kind != 0x6a &&
        (g_unk00960578 == -1 || (candidate->kind != g_unk00960578 &&
                                 (candidate->flags1418 & 0x4000) == 0))) {
      f32 d = NuVecDist(&obj->pos, &candidate->pos, 0);
      if (d < best) {
        g_unk009c61d4 |= 1;
        best = d;
        best_target = candidate;
      }
    }
  }
  if (best_target == 0)
    return;
  FUN_0062c880((char *)obj, (i32)best_target, 2);
  SetHeadTarget((struct HeadObj *)obj, &best_target->pos, 2, 2.0f, 5.0f, 10.0f);
  if (flag == 0)
    return;
  if (obj->b68 != obj->b64)
    return;
  Hint_SetComplete(g_unk00960e8c);
  if (FUN_004b6410((GameObject_s *)obj, (GameObject_s *)best_target, 1, 1) ==
      2) {
    obj->b9ed |= 0xc;
    obj->f9e8 = 1.0f;
    obj->p9f0 = best_target;
  }
}
