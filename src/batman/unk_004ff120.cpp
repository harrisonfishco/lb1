// batman/unk_004ff120.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x004ff120
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x004ff140
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x004ff180
static i16 NuASin(f32 sin);

// saga-pc's NuACos.
// FUNCTION: LEGOBATMAN 0x004ff310
extern "C" i16 FUN_004ff310(f32 cos) { return 0x4000 - NuASin(cos); }

// FUNCTION: LEGOBATMAN 0x004ff340
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004ff400
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004ff420
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004ff120(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[5] = NuFsign(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the NuASin copy above alive.
i32 Unk_InlineUser_NuASin_004ff180(f32 a) { return NuASin(a); }

#include "../gameapi/gameobject_unk.h"
#include <stddef.h>

struct TfGameCharData {
  char pad0[0x13c];
  u32 flags_13c;
};
struct TfCharData {
  char pad0[0x24];
  TfGameCharData *game_character;
};
struct TfObject {
  char pad0[0x54];
  TfCharData *character_data;
  char pad58[0x1fc - 0x58];
  u32 flags_1fc;
  char pad200[0x257 - 0x200];
  char dead;
  char pad258[0xb64 - 0x258];
  void *glow_object;
  f32 glow_radius_unused;
  f32 glow_alpha;
  char pad_tail[0x1648 - 0xb70];
};

struct Unk4fff00Obj {
  char pad0[0xb58];
  nuvec_s v58;
  i32 i64;
  char pad68[0xb6c - 0xb68];
  f32 f6c;
  char pad70[0xb78 - 0xb70];
  f32 f78;
  char pad7c[0xb83 - 0xb7c];
  u8 b83;
};

// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s v000;

struct FzItem {
  char pad0[0x28];
  nuvec_s pos;
  struct {
    char pad0[0x18];
    i32 f18;
  } *f34;
  char pad38[0x94 - 0x38];
  u8 f94;
  char pad95[0xc8 - 0x95];
  u32 flags;
  char padcc[0xcc - 0xcc];
};
struct FzList {
  FzItem *items;
  char pad4[4];
  u16 count;
};
struct FzWorld {
  char pad0[0x47b4];
  FzList *list;
};
struct FzChar {
  char pad0[0x237];
  u8 f237;
};
struct FzObj {
  char pad0[0x54];
  struct {
    char pad0[0x24];
    FzChar *ch;
  } *f54;
  char pad58[0x5a - 0x58];
  u16 f5a;
  char pad5c[0x80 - 0x5c];
  nuvec_s v80;
};
extern i8 g_unk009ce749;
extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
extern "C" f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;
// GLOBAL: LEGOBATMAN 0x009451c8
extern i16 g_unk009451c8;

struct Tf450Item {
  char pad0[0x58];
  nuvec_s pos;
  char pad64[0xa0 - 0x64];
  u32 flags;
  u8 fa4;
  char pada5[0x122 - 0xa5];
  u16 f122_0 : 1;
  u16 layer : 2;
  char pad124[0x12c - 0x124];
};
struct Tf450World {
  char pad0[0x5228];
  i32 count;
  char pad522c[4];
  Tf450Item *items;
};

// FUNCTION: LEGOBATMAN 0x004ff450
static Tf450Item *FUN_004ff450(FzObj *obj, Tf450World *world, f32 *range,
                               f32 radius) {
  Tf450Item *found;
  Tf450Item *item;
  nuvec_s dir;
  nuvec_s d;
  nuvec_s lo;
  nuvec_s hi;
  f32 dist;
  i32 i;
  found = 0;
  if (range == 0) {
    return 0;
  }
  item = world->items;
  NuVecRotateY(&dir, &v001, obj->f5a);
  if (item != 0) {
    NuVecRotateY(&dir, &v001, obj->f5a);
    lo.x = obj->v80.x - radius;
    lo.y = obj->v80.y - radius;
    lo.z = obj->v80.z - radius;
    hi.x = radius + obj->v80.x;
    hi.y = obj->v80.y + radius;
    hi.z = radius + obj->v80.z;
    for (i = 0; i < world->count; i++) {
      if ((item->flags & 1) == 0 && (item->flags & 0x800000) != 0 &&
          (item->flags & 0x8000) != 0 && (item->fa4 & 0x10) != 0 &&
          (item->layer == 0 || item->layer == obj->f54->ch->f237) &&
          !(item->pos.x < lo.x) && !(item->pos.x > hi.x) &&
          !(item->pos.z < lo.z) && !(item->pos.z > hi.z) &&
          !(item->pos.y < lo.y) && !(item->pos.y > hi.y)) {
        dist = NuVecDistSqr(&item->pos, &obj->v80, &d);
        if (dist < *range) {
          if (d.x * dir.x + d.z * dir.z > 0.0) {
            *range = dist;
            found = item;
          }
        }
      }
      item++;
    }
  }
  return found;
}

// FUNCTION: LEGOBATMAN 0x004ff6d0
static FzItem *Transform_FindFreezeObstacleTarget(FzObj *obj, FzWorld *world,
                                                  f32 *out, f32 radius) {
  FzItem *found;
  FzItem *item;
  nuvec_s d;
  nuvec_s dir;
  nuvec_s lo;
  nuvec_s hi;
  f32 dist;
  i32 i;
  char buf[32];
  found = 0;
  if (out == 0) {
    return 0;
  }
  radius = *out;
  item = world->list->items;
  NuVecRotateY(&dir, &v001, obj->f5a);
  NuVecNorm(&dir, &dir);
  i = 0;
  lo.x = obj->v80.x - radius;
  lo.y = obj->v80.y - radius;
  lo.z = obj->v80.z - radius;
  hi.x = radius + obj->v80.x;
  hi.y = obj->v80.y + radius;
  hi.z = radius + obj->v80.z;
  if (world->list->count > 0) {
    do {
      if ((item->flags & 1) != 0 && (item->flags & 2) != 0 &&
          (item->f94 & 2) != 0 && obj->f54->ch->f237 == g_unk009ce749 &&
          item->f34->f18 != 2 && !(item->pos.x < lo.x) &&
          !(item->pos.x > hi.x) && !(item->pos.z < lo.z) &&
          !(item->pos.z > hi.z) && !(item->pos.y < lo.y) &&
          !(item->pos.y > hi.y)) {
        dist = NuVecDistSqr(&item->pos, &obj->v80, &d);
        d.y = 0.0f;
        NuVecNorm(&d, &d);
        if (dist < *out) {
          if (FUN_004ff310(d.x * dir.x + d.z * dir.z) < g_unk009451c8) {
            NuSPrintf(buf, "%p [%p]", FUN_004ff310(d.x * dir.x + d.z * dir.z),
                      g_unk009451c8);
            *out = dist;
            found = item;
          } else {
            NuSPrintf(buf, "%p [%p]", FUN_004ff310(d.x * dir.x + d.z * dir.z),
                      g_unk009451c8);
          }
        }
      }
      i++;
      item = (FzItem *)((char *)item + 0xcc);
    } while (i < (i32)world->list->count);
  }
  return found;
}

struct DrawBeamP8 {
  char pad0[0x348];
  i32 e348;
  char pad1[0x5dc - 0x34c];
  i32 e5dc;
  char pad2[0x870 - 0x5e0];
  i32 e870;
};
struct DrawBeamP138 {
  char pad0[8];
  DrawBeamP8 *p8;
};
struct DrawBeamWorld {
  char pad0[0x138];
  DrawBeamP138 *p138;
};
struct DrawBeamChar {
  char pad0[0x1f0];
  i8 f1f0;
  char pad1[0x237 - 0x1f1];
  u8 f237;
};
struct DrawBeamObj {
  char pad0[0x54];
  struct {
    char pad0[0x24];
    DrawBeamChar *ch;
  } *f54;
  char pad58[0x80 - 0x58];
  nuvec_s v80;
  char pad8c[0x246 - 0x8c];
  u16 f246;
};
extern "C" f32 NuVecDot(nuvec_s *a, nuvec_s *b);
f32 NuVecMag(nuvec_s *v);
f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
void NuMtxSetRotationX(void *m, i32 a);
void NuMtxRotateY(void *m, i32 a);
void AddVariableShotDebrisEffectTimed5(i32 effect, nuvec_s *position,
                                       nuvec_s *momentum, nuvec_s *delta,
                                       i32 count, f32 duration, void *emitter,
                                       void *particle, u16 priority, i8 flags);
extern "C" void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *pos,
                                                  i32 count, f32 time, i32 a,
                                                  i32 b, i32 c);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
i32 GetSfxId(const char *name);
void PlaySfxById(i32 sfx_id, nuvec_s *position);
// GLOBAL: LEGOBATMAN 0x00960894
extern DrawBeamWorld *WORLD;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x00851400
extern f32 g_unk00851400;
// GLOBAL: LEGOBATMAN 0x009ce749
extern i8 g_unk009ce749;
// GLOBAL: LEGOBATMAN 0x009ce74a
extern i8 g_unk009ce74a;

// GLOBAL: LEGOBATMAN 0x008513fc
extern f32 g_unk008513fc;
// GLOBAL: LEGOBATMAN 0x00851120
extern const f32 g_unk00851120;
// GLOBAL: LEGOBATMAN 0x00936440
extern u16 g_unk00936440;
// GLOBAL: LEGOBATMAN 0x00936454
extern u16 g_unk00936454;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];

struct TdWorld;
extern "C" TdWorld *WorldInfo_CurrentlyActive(void);

static __forceinline GameObject_s *PlayerOfType_004ffa50(u16 type) {
  if (Player[0] != 0 && *(u16 *)((char *)Player[0] + 0x15b0) == type) {
    return Player[0];
  }
  if (Player[1] != 0 && *(u16 *)((char *)Player[1] + 0x15b0) == type) {
    return Player[1];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004ffa50
i32 Unk_004ffa50(u16 *action) {
  TdWorld *world = WorldInfo_CurrentlyActive();
  f32 range = g_unk008513fc;

  if (*action == 0x1b7) {
    GameObject_s *p = PlayerOfType_004ffa50(g_unk00936454);
    if (p != 0 && (p->b1fc & 0x80) != 0) {
      Tf450Item *item =
          FUN_004ff450((FzObj *)p, (Tf450World *)world, &range, g_unk00851120);
      FzItem *freeze = Transform_FindFreezeObstacleTarget(
          (FzObj *)p, (FzWorld *)world, &range, g_unk00851120);
      if ((item != 0 && (item->flags & 0x800000) != 0) ||
          (freeze != 0 && (freeze->flags & 1) != 0)) {
        return 1;
      }
      return 0;
    }
  } else if (*action == 0x1b9) {
    GameObject_s *p = PlayerOfType_004ffa50(g_unk00936440);
    if (p != 0 && (p->b1fc & 0x80) != 0) {
      Tf450Item *item =
          FUN_004ff450((FzObj *)p, (Tf450World *)world, &range, g_unk00851120);
      if (item != 0 && (item->flags & 0x800000) != 0) {
        return 1;
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004ffbf0
void Transform_DrawBeam(DrawBeamObj *obj, nuvec_s *target) {
  nuvec_s v;
  nuvec_s w;
  f32 m[16];
  nuvec_s *from;
  i32 kind;
  u16 ang;
  i8 c = obj->f54->ch->f1f0;
  if (c != -1) {
    from = (nuvec_s *)((char *)obj + c * 0x40 + 0xbc8);
  } else {
    from = &obj->v80;
  }
  NuVecDist(target, from, &v);
  kind = obj->f54->ch->f237;
  if (kind == g_unk009ce749) {
    w = v;
    w.y = 0.0f;
    // The original subtracts in 16 bits: its NuASin returns a u16 angle.
    i16 s = 0x4000;
    s -= (u16)NuASin(
        (f32)((f64)NuVecDot(&w, &v) / ((f64)NuVecMag(&v) * (f64)NuVecMag(&w))));
    ang = s;
    if (v.y > 0.0f) {
      ang = -ang;
    }
    NuMtxSetRotationX(&m, ang + 0x4000);
    NuMtxRotateY(&m, obj->f246);
    AddVariableShotDebrisEffectTimed5(WORLD->p138->p8->e870, from, &v, &v, 0x40,
                                      FRAMETIME, &m, 0, 20000, 0);
    AddVariableShotDebrisEffectTimed5(WORLD->p138->p8->e870, from, &v, &v, 0x40,
                                      FRAMETIME, &m, 0, 20000, 0);
    AddVariableShotDebrisEffectTimed1(WORLD->p138->p8->e5dc, target, 0x12,
                                      FRAMETIME, 0, 0, 0);
    if (ParticlesPerSecond(g_unk00851400, FRAMETIME) != 0) {
      PlaySfxById(GetSfxId("FreezeGun_Shoot"), target);
    }
  } else if (kind == g_unk009ce74a) {
    AddVariableShotDebrisEffectTimed5(WORLD->p138->p8->e348, from, &v, 0, 5,
                                      FRAMETIME, 0, 0, 0, 0);
    if (ParticlesPerSecond(g_unk00851400, FRAMETIME) != 0) {
      PlaySfxById(GetSfxId("Jump"), target);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004fff00
void Unk_ResetGlowState(Unk4fff00Obj *o) {
  if (o->b83 == 0x25 || o->b83 == 0x24) {
    o->b83 = 0xff;
    o->f6c = 0.0f;
    o->v58 = v000;
    o->f78 = 0.0f;
    o->i64 = 0;
  }
}

struct TdEffects {
  char pad0[0x5b4];
  i32 snow[15];
  i32 leaf[15];
};
struct TdInner {
  char pad0[8];
  TdEffects *effects;
};
struct TdWorld {
  char pad0[0x138];
  TdInner *inner;
};

extern "C" TdWorld *WorldInfo_CurrentlyActive(void);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
extern "C" f32 NuFloatRand(void *rand);
extern "C" void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *pos,
                                                  i32 count, f32 time, i32 a,
                                                  i32 b, i32 c);
extern "C" void AddVariableShotDebrisEffectTimed3(i32 effect, nuvec_s *pos,
                                                  void *momentum, i32 count,
                                                  f32 time, void *emitter,
                                                  void *particle);
extern "C" void *AddGameMessage(char *text, nuvec_s *position, f32 scale,
                                nuvec_s *target_position, f32 target_scale,
                                u8 red, u8 green, u8 blue, u32 flags,
                                f32 duration);
extern char *pNuCam;
extern char *GameCam;
extern char GAMERAND[];
extern f32 FRAMETIME;
extern f32 g_unk009451cc;
extern f32 g_unk00ab3708;
extern f32 g_unk00ab370c;
extern signed char g_unk009ce749;
extern signed char g_unk009ce74a;

// FUNCTION: LEGOBATMAN 0x004fff70
void Transform_DrawTarget(i32 type, i32 flag, nuvec_s *pos, f32 a, f32 b) {
  TdWorld *world = WorldInfo_CurrentlyActive();
  f32 d2;
  nuvec_s p;
  nuvec_s dir;
  NuVecSub(&dir, pos, (nuvec_s *)(pNuCam + 0x30));
  d2 = dir.x * dir.x + dir.y * dir.y + dir.z * dir.z;
  NuFsqrt(d2);
  NuVecNorm(&dir, &dir);
  NuVecScale(&dir, &dir, g_unk009451cc);
  NuVecSub(&p, pos, &dir);
  if (type == g_unk009ce749) {
    if (g_unk00ab3708 < 1.0f) {
      AddVariableShotDebrisEffectTimed1(world->inner->effects->snow[0], &p,
                                        (i32)((1.0f - g_unk00ab3708) * 67.0),
                                        FRAMETIME, 0, 0, 0);
    }
    if (g_unk00ab3708 > 0.0f) {
      if (flag == 0) {
        AddVariableShotDebrisEffectTimed1(world->inner->effects->snow[5], &p,
                                          (i32)(g_unk00ab3708 * 60.0),
                                          FRAMETIME, 0, 0, 0);
      } else {
        AddVariableShotDebrisEffectTimed3(world->inner->effects->snow[10], &p,
                                          0, (i32)(g_unk00ab3708 * 120.0),
                                          FRAMETIME, GameCam + 0xb8, 0);
      }
    }
    if (world->inner->effects->snow[0] == -1 &&
        world->inner->effects->snow[5] == -1 &&
        world->inner->effects->snow[10] == -1) {
      nuvec_s q;
      q.x = (NuFloatRand(GAMERAND) - 0.5) * 0.15f + pos->x;
      q.y = (NuFloatRand(GAMERAND) - 0.5) * 0.15f + pos->y;
      q.z = (NuFloatRand(GAMERAND) - 0.5) * 0.15f + pos->z;
      AddGameMessage("!!snow!!!", &q, 1.0f, 0, 0.0f, 200, 200, 200, 0x87, 0.0f);
    }
  } else if (type == g_unk009ce74a) {
    if (g_unk00ab370c < 1.0f) {
      AddVariableShotDebrisEffectTimed1(world->inner->effects->leaf[0], &p,
                                        (i32)((1.0f - g_unk00ab370c) * 14.0),
                                        FRAMETIME, 0, 0, 0);
    }
    if (g_unk00ab370c > 0.0f) {
      if (flag == 0) {
        AddVariableShotDebrisEffectTimed1(world->inner->effects->leaf[5], &p,
                                          (i32)(g_unk00ab370c * 9.0), FRAMETIME,
                                          0, 0, 0);
      } else {
        AddVariableShotDebrisEffectTimed3(world->inner->effects->leaf[10], &p,
                                          0, (i32)(g_unk00ab370c * 120.0),
                                          FRAMETIME, GameCam + 0xb8, 0);
      }
    }
    if (world->inner->effects->leaf[0] == -1 &&
        world->inner->effects->leaf[5] == -1 &&
        world->inner->effects->leaf[10] == -1) {
      nuvec_s q;
      q.x = (NuFloatRand(GAMERAND) - 0.5) * 0.15f + pos->x;
      q.y = (NuFloatRand(GAMERAND) - 0.5) * 0.15f + pos->y;
      q.z = (NuFloatRand(GAMERAND) - 0.5) * 0.15f + pos->z;
      AddGameMessage("!!leaf!!!", &q, 1.0f, 0, 0.0f, 0, 200, 0, 0x87, 0.0f);
    }
  }
}

struct GIZMOBLOWUP_s {
  u8 pad0[0x58];
  nuvec_s pos58; // 0x58
  u8 pad64[0xa0 - 0x64];
  u32 flags; // 0xa0
  u8 pada4[0xb4 - 0xa4];
  f32 fb4; // 0xb4
  u8 padb8[0x122 - 0xb8];
  u16 f122; // 0x122
};
// GLOBAL: LEGOBATMAN 0x008510bc
extern f32 g_unk008510bc;
void Transform_DrawTarget(i32 type, i32 flag, nuvec_s *pos, f32 a, f32 b);

// FUNCTION: LEGOBATMAN 0x00500480
void GizmoBlowup_TransformDraw_Game(GIZMOBLOWUP_s *blowup) {
  if (!(blowup->flags & 0x80000000) && (blowup->f122 & 6)) {
    Transform_DrawTarget((blowup->f122 >> 1) & 3, 0, &blowup->pos58,
                         blowup->fb4 * 1.4f, g_unk008510bc);
  }
}

// FUNCTION: LEGOBATMAN 0x005004f0
GameObject_s *Transform_TargettedByObj(void *target) {
  TfObject *object = (TfObject *)Obj;
  i32 count = HIGHGAMEOBJECT;
  i32 index;
  for (index = 0; index < count; ++index, ++object) {
    if ((object->flags_1fc & 1) && (object->flags_1fc & 0x1000) &&
        object->dead == 0 &&
        (object->character_data->game_character->flags_13c & 0x1000000) != 0 &&
        object->glow_alpha > 0.0f && object->glow_object == target) {
      return (GameObject_s *)object;
    }
  }
  return NULL;
}

struct ANIMPACKET_s;
struct CHARACTERMODEL_s;
typedef struct {
  i32 pad;
} GIZOBSTACLE;
typedef struct {
  i32 pad;
} GAMEANIMSET;
struct Unk0062bf50;
struct Unk0062bff0Target;
struct Unk0062bff0Obj;
struct Unk0062c070Target;
struct Unk0062c070Obj;
struct nupad_s;
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);
f32 GameAnimSet_GetCompletionRatio(GAMEANIMSET *set);
void GizObstacle_PlayForwards(GIZOBSTACLE *obstacle);
void GizObstacle_PlayBackwards(GIZOBSTACLE *obstacle);
void FUN_0062c880(char *obj, i32 item, i32 flag);
bool IsUnk0062bf50Clear(Unk0062bf50 *p);
Unk0062bff0Target *FUN_0062bff0(Unk0062bff0Obj *o);
Unk0062c070Target *FUN_0062c070(Unk0062c070Obj *o);
void Transform_DrawTarget(i32 type, i32 flag, nuvec_s *pos, f32 a, f32 b);
void NewRumble(nupad_s *pad, f32 strength, i32 frames);
void GameCam_Judder(void *camera, f32 amount, i32 axis, void *source);
i32 GizmoBlowupBlowup(void *blowup, i32 effects, i32 hit_type, i32 damage,
                      void *obj, i32 flag);
i32 ObjLandReady(char *obj);
i32 NuAtan2D(f32 dx, f32 dy);
void Hint_SetComplete(i32 id);
extern "C" void *memset(void *dst, int c, unsigned int n);

struct Tf590Set {
  char pad0[0x18];
  i32 f18;
};
struct Tf590Obstacle {
  char pad0[0x28];
  nuvec_s v28;
  Tf590Set *set;
  char pad38[0x6c - 0x38];
  f32 f6c;
  char pad70[0x98 - 0x70];
  u32 f98;
};
struct Tf590Item {
  char pad0[0x58];
  nuvec_s v58;
  char pad64[0xb4 - 0x64];
  f32 fb4;
  char padb8[0x122 - 0xb8];
  u8 f122;
  char pad123[0x128 - 0x123];
  f32 f128;
};
struct Tf590Skel {
  char pad0[0x280];
  struct {
    char pad0[4];
    u8 flags;
  } *f280;
};
struct Tf590Char {
  char pad0[0x13c];
  u32 f13c;
  char pad140[0x237 - 0x140];
  u8 f237;
};
struct Tf590Obj {
  char pad0[8];
  u32 packet[1];
  char pad0c[0x50 - 0xc];
  struct {
    char pad0[8];
    Tf590Skel *skel;
    void **table;
  } *model;
  struct {
    char pad0[0x24];
    Tf590Char *ch;
  } *f54;
  char pad58[0x5a - 0x58];
  u16 f5a;
  char pad5c[0x80 - 0x5c];
  f32 x;
  char pad84[4];
  f32 z;
  char pad8c[0x1fc - 0x8c];
  u8 f1fc;
  char pad1fd[0x24d - 0x1fd];
  u8 f24d;
  char pad24e[0x98c - 0x24e];
  f32 timer;
  char pad990[0x998 - 0x990];
  f32 duration;
  char pad99c[0x9bc - 0x99c];
  void *target;
  char pad9c0[0x9d0 - 0x9c0];
  i16 anim;
  char pad9d2[0x9d9 - 0x9d2];
  u8 mode;
  char pad9da[1];
  u8 state;
  char pad9dc[0x9e4 - 0x9dc];
  u32 flags;
  char pad9e8[0xb58 - 0x9e8];
  nuvec_s v58;
  void *glow_target;
  char padb68[0xb78 - 0xb68];
  f32 fb78;
  char padb7c[0xb82 - 0xb7c];
  u8 fb82;
  char padb83[0x112c - 0xb83];
  nupad_s **pad;
  char pad1130[0x15b0 - 0x1130];
  i16 id;
};
// GLOBAL: LEGOBATMAN 0x0095f624
extern void *g_GameCam;
// GLOBAL: LEGOBATMAN 0x00960e9c
extern i32 g_unk00960e9c;
// GLOBAL: LEGOBATMAN 0x00960ed4
extern i32 g_unk00960ed4;
// STUB: LEGOBATMAN 0x00500590
void FUN_00500590(FzWorld *world, Tf590Obj *obj, i32 flag, f32 radius) {
  f32 range;
  Tf590Item *item;
  Tf590Obstacle *obstacle;
  if (obj->state == 0x56) {
    f32 *pt = 0;
    i32 reached = 0;
    f32 t;
    if (obj->model->table[obj->anim] != 0) {
      pt = AnimPlaying((ANIMPACKET_s *)obj->packet, obj->anim, 1, 0);
      if (pt == 0) {
        return;
      }
    }
    i32 done = 0;
    if (pt != 0 && (obj->flags & 0x40) == 0) {
      f32 frame = AnimListFrame((CHARACTERMODEL_s *)obj->model, obj->anim, 0);
      if (frame >= 1.0f) {
        if (*pt >= frame) {
          done = 1;
        }
      }
    }
    t = obj->timer;
    if (flag != 0) {
      t = t + FRAMETIME;
      obj->timer = t;
      if (obj->duration <= t) {
        if (obj->mode == 4) {
          if ((obj->flags & 0x40) == 0) {
            done = 1;
          }
          reached = 1;
        }
      }
    } else {
      obj->timer -= FRAMETIME;
      obj->state = 0xff;
      obj->glow_target = 0;
      if (obj->mode == 5) {
        if (GameAnimSet_GetCompletionRatio(
                (GAMEANIMSET *)((Tf590Obstacle *)obj->target)->set) < 0.5f) {
          GizObstacle_PlayBackwards((GIZOBSTACLE *)obj->target);
        } else {
          GizObstacle_PlayForwards((GIZOBSTACLE *)obj->target);
        }
      }
    }
    if (obj->mode == 4) {
      Tf590Item *g = (Tf590Item *)obj->target;
      obj->fb78 = g->f128 * g->fb4;
      FUN_0062c880((char *)obj, (i32)g, 0x25);
      if (done != 0) {
        obj->flags |= 0x40;
        NewRumble(*obj->pad, 0.7f, 0);
        GameCam_Judder(g_GameCam, 1.25f, 3, &((Tf590Item *)obj->target)->v58);
        GizmoBlowupBlowup(obj->target, 1, 8, 1, 0, 1);
        goto retarget;
      }
    } else if (obj->mode == 5) {
      Tf590Obstacle *o = (Tf590Obstacle *)obj->target;
      obj->fb78 = o->f6c * o->f6c;
      FUN_0062c880((char *)obj, (i32)o, 0x24);
      if (obj->state != 0xff) {
        GizObstacle_PlayForwards((GIZOBSTACLE *)obj->target);
      }
      if (((Tf590Obstacle *)obj->target)->set->f18 == 2) {
        u32 flags = obj->flags;
        if ((flags & 0x40) == 0) {
          obj->timer = 0.0f;
          obj->flags = flags | 0x40;
        } else if (obj->timer > (f64)0.03f) {
          goto retarget;
        }
      }
    }
    if (reached == 0) {
      return;
    }
  retarget:
    range = radius * radius;
    item = (Tf590Item *)FUN_004ff450((FzObj *)obj, (Tf450World *)world, &range,
                                     radius);
    obstacle = (Tf590Obstacle *)Transform_FindFreezeObstacleTarget(
        (FzObj *)obj, world, &range, radius);
    if (obstacle != 0) {
      obj->flags &= ~0x40;
      obj->timer = 0.0f;
      obj->target = obstacle;
      obj->glow_target = obstacle;
      obj->v58 = obstacle->v28;
      obj->fb78 = obstacle->f6c * obstacle->f6c;
      return;
    }
    if (item != 0) {
      obj->flags &= ~0x40;
      obj->timer = 0.0f;
      obj->target = item;
      obj->glow_target = item;
      obj->mode = 4;
      obj->fb82 = 4;
      obj->v58 = item->v58;
      obj->fb78 = item->f128 * item->fb4;
      return;
    }
    obj->flags |= 0x40;
    obj->state = 0xff;
    obj->glow_target = 0;
    memset(&obj->v58, 0, 0x2c);
    NewRumble(*obj->pad, 0.7f, 0);
    GameCam_Judder(g_GameCam, 1.25f, 3, &((Tf590Obstacle *)obj->target)->v28);
    return;
  }
  if ((obj->f54->ch->f13c & 0x1000000) == 0) {
    return;
  }
  if ((obj->f1fc & 0x80) == 0) {
    return;
  }
  if (obj->f24d == 0) {
    return;
  }
  if (ObjLandReady((char *)obj) == 0 && obj->state != 0xa) {
    return;
  }
  if (!((i32 (*)(Unk0062bf50 *, i32))IsUnk0062bf50Clear)((Unk0062bf50 *)obj,
                                                         0x25) &&
      !((i32 (*)(Unk0062bf50 *, i32))IsUnk0062bf50Clear)((Unk0062bf50 *)obj,
                                                         0x24)) {
    return;
  }
  range = radius * radius;
  item = (Tf590Item *)FUN_004ff450((FzObj *)obj, (Tf450World *)world, &range,
                                   radius);
  obstacle = (Tf590Obstacle *)Transform_FindFreezeObstacleTarget(
      (FzObj *)obj, world, &range, radius);
  if (obstacle == 0) {
    Tf590Item *cur;
    f32 dx;
    f32 dz;
    if (item == 0) {
      return;
    }
    FUN_0062c880((char *)obj, (i32)item, 0x25);
    if (obj->glow_target != 0 && obj->fb82 == 0x25) {
      cur = (Tf590Item *)FUN_0062bff0((Unk0062bff0Obj *)obj);
    } else {
      cur = 0;
    }
    if (cur != item) {
      return;
    }
    Transform_DrawTarget((cur->f122 >> 1) & 3, 1, &cur->v58, 1.0f, 1.0f);
    if (flag == 0) {
      return;
    }
    obj->flags &= ~0x40;
    obj->timer = 0.0f;
    obj->state = 0x56;
    obj->target = item;
    obj->anim = 0xa0;
    obj->mode = 4;
    if (obj->model->skel->f280 != 0 &&
        (obj->model->skel->f280->flags & 2) == 0) {
      obj->duration = AnimDuration(obj->id, 0xa0, 0.0f, 0.0f, 1);
    } else {
      obj->duration = 2.0f;
    }
    if (obj->duration <= 0.0f) {
      obj->duration = 2.0f;
    }
    dz = ((Tf590Item *)obj->target)->v58.z - obj->z;
    dx = ((Tf590Item *)obj->target)->v58.x - obj->x;
    obj->f5a = NuAtan2D(dx, dz);
    if ((u16)obj->id == g_unk00936454) {
      Hint_SetComplete(g_unk00960e9c);
      return;
    }
    if ((u16)obj->id == g_unk00936440) {
      Hint_SetComplete(g_unk00960ed4);
    }
    return;
  }
  FUN_0062c880((char *)obj, (i32)obstacle, 0x24);
  {
    Tf590Obstacle *cur = 0;
    if (obj->glow_target != 0 && obj->fb82 == 0x24) {
      cur = (Tf590Obstacle *)FUN_0062c070((Unk0062c070Obj *)obj);
      obstacle->f98 |= 1;
    }
    if (cur != obstacle) {
      return;
    }
    Transform_DrawTarget(obj->f54->ch->f237, 1, &cur->v28, 1.0f, 1.0f);
    if (flag == 0) {
      return;
    }
    obj->flags &= ~0x40;
    obj->timer = 0.0f;
    obj->state = 0x56;
    obj->target = obstacle;
    obj->anim = 0xa0;
    obj->mode = 5;
    if (obj->model->skel->f280 != 0 &&
        (obj->model->skel->f280->flags & 2) == 0) {
      obj->duration = AnimDuration(obj->id, 0xa0, 0.0f, 0.0f, 1);
    } else {
      obj->duration = 2.0f;
    }
    if (obj->duration <= 0.0f) {
      obj->duration = 2.0f;
    }
    Hint_SetComplete(g_unk00960e9c);
  }
}
