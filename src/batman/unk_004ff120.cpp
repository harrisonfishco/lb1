// batman/unk_004ff120.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "unk_004ff120.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/gameobject_unk.h"
#include "../gameapi/gamepads_unk.h"
#include "../gameapi/gizmoblowup_unk.h"
#include "../gameapi/gizobstacle_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "worldinfo_type_unk.h"
#include <stddef.h>

extern i8 g_unk009ce749;
extern i8 g_unk009ce74a;
TRANSFORM_TYPE_s g_unk009450e4[3] = {
    {"Transform_Freeze", (u8 *)&g_unk009ce749},
    {"Transform_Plant", (u8 *)&g_unk009ce74a},
    {0, 0},
};
i16 g_unk009451c8 = 4096;
f32 g_unk009451cc = 0.3f;
i8 g_unk009ce749 = 0;
i8 g_unk009ce74a = 0;

static f32 NuFabs(f32 f);
static f32 NuFsign(f32 f);
static i16 NuASin(f32 sin);

static i16 NuACos(f32 cos);

static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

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

extern nuvec_s v000;

extern nuvec_s v001;

static GIZMOBLOWUP_s *FUN_004ff450(GameObject_s *obj, WORLDINFO_s *world,
                                   f32 *range, f32 radius) {
  if (0) {
    // Something in this object calls these and the call is optimised out: the
    // original has a copy of each. Which function it is isn't known.
    NuSinApprox(0);
    NuCosApprox(0);
  }
  GIZMOBLOWUP_s *found;
  GIZMOBLOWUP_s *item;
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
  item = world->gizmo_blowups;
  NuVecRotateY(&dir, &v001, obj->movement_facing_angle);
  if (item != 0) {
    NuVecRotateY(&dir, &v001, obj->movement_facing_angle);
    lo.x = obj->collision_position.x - radius;
    lo.y = obj->collision_position.y - radius;
    lo.z = obj->collision_position.z - radius;
    hi.x = radius + obj->collision_position.x;
    hi.y = obj->collision_position.y + radius;
    hi.z = radius + obj->collision_position.z;
    for (i = 0; i < world->gizmo_blowup_count; i++) {
      if ((item->flags & 1) == 0 && (item->flags & 0x800000) != 0 &&
          (item->flags & 0x8000) != 0 && (item->draw_flags & 0x10) != 0 &&
          (item->transform_type == 0 ||
           item->transform_type ==
               obj->p54->game_character->transformatron_type) &&
          !(item->mid_position.x < lo.x) && !(item->mid_position.x > hi.x) &&
          !(item->mid_position.z < lo.z) && !(item->mid_position.z > hi.z) &&
          !(item->mid_position.y < lo.y) && !(item->mid_position.y > hi.y)) {
        dist = NuVecDistSqr(&item->mid_position, &obj->collision_position, &d);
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

static GIZOBSTACLE_s *Transform_FindFreezeObstacleTarget(GameObject_s *obj,
                                                         WORLDINFO_s *world,
                                                         f32 *out, f32 radius) {
  GIZOBSTACLE_s *found;
  GIZOBSTACLE_s *item;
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
  item = world->giz_obstacle_sys->obstacles;
  NuVecRotateY(&dir, &v001, obj->movement_facing_angle);
  NuVecNorm(&dir, &dir);
  i = 0;
  lo.x = obj->collision_position.x - radius;
  lo.y = obj->collision_position.y - radius;
  lo.z = obj->collision_position.z - radius;
  hi.x = radius + obj->collision_position.x;
  hi.y = obj->collision_position.y + radius;
  hi.z = radius + obj->collision_position.z;
  if (world->giz_obstacle_sys->count > 0) {
    do {
      if ((item->flags & 1) != 0 && (item->flags & 2) != 0 &&
          (item->i94 & 2) != 0 &&
          obj->p54->game_character->transformatron_type == g_unk009ce749 &&
          item->parts->state != 2 && !(item->v28.x < lo.x) &&
          !(item->v28.x > hi.x) && !(item->v28.z < lo.z) &&
          !(item->v28.z > hi.z) && !(item->v28.y < lo.y) &&
          !(item->v28.y > hi.y)) {
        dist = NuVecDistSqr(&item->v28, &obj->collision_position, &d);
        d.y = 0.0f;
        NuVecNorm(&d, &d);
        if (dist < *out) {
          if (NuACos(d.x * dir.x + d.z * dir.z) < g_unk009451c8) {
            NuSPrintf(buf, "%p [%p]", NuACos(d.x * dir.x + d.z * dir.z),
                      g_unk009451c8);
            *out = dist;
            found = item;
          } else {
            NuSPrintf(buf, "%p [%p]", NuACos(d.x * dir.x + d.z * dir.z),
                      g_unk009451c8);
          }
        }
      }
      i++;
      item = (GIZOBSTACLE_s *)((char *)item + 0xcc);
    } while (i < (i32)world->giz_obstacle_sys->count);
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
void AddVariableShotDebrisEffectTimed5(i32 effect, nuvec_s *position,
                                       nuvec_s *momentum, nuvec_s *delta,
                                       i32 count, f32 duration,
                                       numtx_s *emitter, numtx_s *particle,
                                       u16 priority, i8 flags);
void AddVariableShotDebrisEffectTimed1(i32 effect, NUVEC *position, i32 count,
                                       f32 time, i16 z_rotation, i16 y_rotation,
                                       NUMTX *particle_orientation);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
i32 GetSfxId(const char *name);
void PlaySfxById(i32 sfx_id, nuvec_s *position);
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
extern f32 FRAMETIME;

extern u16 id_POISONIVY;
extern i16 id_MRFREEZE;
extern GameObject_s *Player[8];

struct TdWorld;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);

static __forceinline GameObject_s *PlayerOfType_004ffa50(u16 type) {
  if (Player[0] != 0 && (u16)Player[0]->character_id == type) {
    return Player[0];
  }
  if (Player[1] != 0 && (u16)Player[1]->character_id == type) {
    return Player[1];
  }
  return 0;
}

i32 Unk_004ffa50(u16 *action) {
  TdWorld *world = (TdWorld *)WorldInfo_CurrentlyActive();
  f32 range = 4.0f;

  if (*action == 0x1b7) {
    GameObject_s *p = PlayerOfType_004ffa50((u16)id_MRFREEZE);
    if (p != 0 && (p->b1fc & 0x80) != 0) {
      GIZMOBLOWUP_s *item = FUN_004ff450(p, (WORLDINFO_s *)world, &range, 2.0f);
      GIZOBSTACLE_s *freeze = Transform_FindFreezeObstacleTarget(
          p, (WORLDINFO_s *)world, &range, 2.0f);
      if ((item != 0 && (item->flags & 0x800000) != 0) ||
          (freeze != 0 && (freeze->flags & 1) != 0)) {
        return 1;
      }
      return 0;
    }
  } else if (*action == 0x1b9) {
    GameObject_s *p = PlayerOfType_004ffa50(id_POISONIVY);
    if (p != 0 && (p->b1fc & 0x80) != 0) {
      GIZMOBLOWUP_s *item = FUN_004ff450(p, (WORLDINFO_s *)world, &range, 2.0f);
      if (item != 0 && (item->flags & 0x800000) != 0) {
        return 1;
      }
    }
  }
  return 0;
}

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
    NuMtxSetRotationX((numtx_s *)&m, ang + 0x4000);
    NuMtxRotateY((numtx_s *)&m, obj->f246);
    AddVariableShotDebrisEffectTimed5(((DrawBeamWorld *)WORLD)->p138->p8->e870,
                                      from, &v, &v, 0x40, FRAMETIME,
                                      (numtx_s *)&m, 0, 20000, 0);
    AddVariableShotDebrisEffectTimed5(((DrawBeamWorld *)WORLD)->p138->p8->e870,
                                      from, &v, &v, 0x40, FRAMETIME,
                                      (numtx_s *)&m, 0, 20000, 0);
    AddVariableShotDebrisEffectTimed1(((DrawBeamWorld *)WORLD)->p138->p8->e5dc,
                                      target, 0x12, FRAMETIME, 0, 0, 0);
    if (ParticlesPerSecond(3.0f, FRAMETIME) != 0) {
      PlaySfxById(GetSfxId("FreezeGun_Shoot"), target);
    }
  } else if (kind == g_unk009ce74a) {
    AddVariableShotDebrisEffectTimed5(((DrawBeamWorld *)WORLD)->p138->p8->e348,
                                      from, &v, 0, 5, FRAMETIME, 0, 0, 0, 0);
    if (ParticlesPerSecond(3.0f, FRAMETIME) != 0) {
      PlaySfxById(GetSfxId("Jump"), target);
    }
  }
}

void Unk_ResetGlowState(GameObject_s *o_) {
  Unk4fff00Obj *o = (Unk4fff00Obj *)o_;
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

float NuFloatRand(struct NURAND *rand);

void AddVariableShotDebrisEffectTimed3(i32 effect, NUVEC *position,
                                       NUVEC *momentum, i32 count, f32 time,
                                       NUMTX *emitter_orientation,
                                       NUMTX *particle_orientation);
extern struct GAMEMESSAGE_s *AddGameMessage(char *text, nuvec_s *position,
                                            f32 scale, nuvec_s *target_position,
                                            f32 target_scale, u8 red, u8 green,
                                            u8 blue, u32 flags, f32 duration);
struct nucamera_s;
extern nucamera_s *pNuCam;
struct NURAND_s;
extern NURAND_s GAMERAND;
extern f32 FRAMETIME;
extern f32 g_unk00ab3708;
extern f32 g_unk00ab370c;

void Transform_DrawTarget(i32 type, i32 flag, nuvec_s *pos, f32 a, f32 b) {
  TdWorld *world = (TdWorld *)WorldInfo_CurrentlyActive();
  f32 d2;
  nuvec_s p;
  nuvec_s dir;
  NuVecSub(&dir, pos, (nuvec_s *)(((char *)pNuCam) + 0x30));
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
                                          FRAMETIME, &GameCam->render_mtx, 0);
      }
    }
    if (world->inner->effects->snow[0] == -1 &&
        world->inner->effects->snow[5] == -1 &&
        world->inner->effects->snow[10] == -1) {
      nuvec_s q;
      q.x =
          (NuFloatRand((struct NURAND *)(((char *)&GAMERAND))) - 0.5) * 0.15f +
          pos->x;
      q.y =
          (NuFloatRand((struct NURAND *)(((char *)&GAMERAND))) - 0.5) * 0.15f +
          pos->y;
      q.z =
          (NuFloatRand((struct NURAND *)(((char *)&GAMERAND))) - 0.5) * 0.15f +
          pos->z;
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
                                          FRAMETIME, &GameCam->render_mtx, 0);
      }
    }
    if (world->inner->effects->leaf[0] == -1 &&
        world->inner->effects->leaf[5] == -1 &&
        world->inner->effects->leaf[10] == -1) {
      nuvec_s q;
      q.x =
          (NuFloatRand((struct NURAND *)(((char *)&GAMERAND))) - 0.5) * 0.15f +
          pos->x;
      q.y =
          (NuFloatRand((struct NURAND *)(((char *)&GAMERAND))) - 0.5) * 0.15f +
          pos->y;
      q.z =
          (NuFloatRand((struct NURAND *)(((char *)&GAMERAND))) - 0.5) * 0.15f +
          pos->z;
      AddGameMessage("!!leaf!!!", &q, 1.0f, 0, 0.0f, 0, 200, 0, 0x87, 0.0f);
    }
  }
}

void Transform_DrawTarget(i32 type, i32 flag, nuvec_s *pos, f32 a, f32 b);

void GizmoBlowup_TransformDraw_Game(GIZMOBLOWUP_s *blowup) {
  if (!(blowup->flags & 0x80000000) && (blowup->b122 & 6)) {
    Transform_DrawTarget((blowup->b122 >> 1) & 3, 0, &blowup->mid_position,
                         blowup->fb4 * 1.4f, 0.4f);
  }
}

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
struct Unk0062bf50;
struct Unk0062bff0Target;
struct Unk0062bff0Obj;
struct Unk0062c070Target;
struct Unk0062c070Obj;
struct nupad_s;
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);
struct GAMEANIMSET_s;
f32 GameAnimSet_GetCompletionRatio(GAMEANIMSET_s *set);
struct GIZOBSTACLE_s;
void GizObstacle_PlayForwards(GIZOBSTACLE_s *obstacle);
void GizObstacle_PlayBackwards(GIZOBSTACLE_s *obstacle);
void FUN_0062c880(GameObject_s *obj, i32 item, i32 flag);
bool IsUnk0062bf50Clear(Unk0062bf50 *p, i32 item);
Unk0062bff0Target *FUN_0062bff0(Unk0062bff0Obj *o);
Unk0062c070Target *FUN_0062c070(Unk0062c070Obj *o);
void Transform_DrawTarget(i32 type, i32 flag, nuvec_s *pos, f32 a, f32 b);
void NewRumble(nupad_s *pad, f32 strength, i32 frames);
void GameCam_Judder(struct GAMECAMERA_s *camera, f32 amount, i32 axis,
                    struct nuvec_s *source);
i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type,
                      i32 damage, GameObject_s *obj, i32 flag);
i32 ObjLandReady(GameObject_s *obj);
i32 NuAtan2D(f32 dx, f32 dy);
void Hint_SetComplete(i32 id);
extern "C" void *memset(void *dst, int c, unsigned int n);

extern i32 g_unk00960e9c;
extern i32 g_unk00960ed4;
void FUN_00500590(WORLDINFO_s *world, GameObject_s *obj_, i32 flag,
                  f32 radius) {
  GameObject_s *obj = obj_;
  f32 range;
  GIZMOBLOWUP_s *item;
  GIZOBSTACLE_s *obstacle;
  GIZOBSTACLE_s *near_obstacle;
  GIZMOBLOWUP_s *near_item;
  if ((u8)obj->character_context == 0x56) {
    f32 *pt = 0;
    i32 reached = 0;
    f32 t;
    if (obj->p50->animations[obj->context_animation] != 0) {
      pt = AnimPlaying((ANIMPACKET_s *)obj->anim_packet, obj->context_animation,
                       1, 0);
      if (pt == 0) {
        return;
      }
    }
    i32 done = 0;
    if (pt != 0 && (obj->context_variant_flags & 0x40) == 0) {
      f32 frame = AnimListFrame(obj->p50, obj->context_animation, 0);
      if (frame >= 1.0f) {
        if (*pt >= frame) {
          done = 1;
        }
      }
    }
    t = obj->context_timer;
    if (flag != 0) {
      t = t + FRAMETIME;
      obj->context_timer = t;
      if (obj->context_duration <= t) {
        if (obj->context_phase == 4) {
          reached = 1;
          if ((obj->context_variant_flags & 0x40) == 0) {
            done = 1;
          }
        }
      }
    } else {
      obj->context_timer -= FRAMETIME;
      obj->character_context = 0xff;
      obj->glow_object = 0;
      if (obj->context_phase == 5) {
        if (GameAnimSet_GetCompletionRatio(
                ((GIZOBSTACLE_s *)obj->context_object)->parts) < 0.5f) {
          GizObstacle_PlayBackwards((GIZOBSTACLE_s *)obj->context_object);
        } else {
          GizObstacle_PlayForwards((GIZOBSTACLE_s *)obj->context_object);
        }
      }
    }
    if (obj->context_phase == 4) {
      GIZMOBLOWUP_s *g = (GIZMOBLOWUP_s *)obj->context_object;
      obj->glow_radius = g->scale * g->fb4;
      FUN_0062c880(obj, (i32)g, 0x25);
      if (done != 0) {
        obj->context_variant_flags |= 0x40;
        NewRumble(obj->p112c->pad, 0.7f, 0);
        GameCam_Judder(GameCam, 1.25f, 3,
                       &((GIZMOBLOWUP_s *)obj->context_object)->mid_position);
        GizmoBlowupBlowup((GIZMOBLOWUP_s *)obj->context_object, 1, 8, 1, 0, 1);
        goto retarget;
      }
    } else if (obj->context_phase == 5) {
      GIZOBSTACLE_s *o = (GIZOBSTACLE_s *)obj->context_object;
      obj->glow_radius = o->f6c * o->f6c;
      FUN_0062c880(obj, (i32)o, 0x24);
      if ((u8)obj->character_context != 0xff) {
        GizObstacle_PlayForwards((GIZOBSTACLE_s *)obj->context_object);
      }
      if (((GIZOBSTACLE_s *)obj->context_object)->parts->state == 2) {
        u32 flags = obj->context_variant_flags;
        if ((flags & 0x40) == 0) {
          obj->context_timer = 0.0f;
          obj->context_variant_flags = flags | 0x40;
        } else if (obj->context_timer > (f64)0.03f) {
          goto retarget;
        }
      }
    }
    if (reached == 0) {
      return;
    }
  retarget:
    range = radius * radius;
    item = FUN_004ff450(obj, world, &range, radius);
    obstacle = Transform_FindFreezeObstacleTarget(obj, world, &range, radius);
    if (obstacle != 0) {
      obj->context_variant_flags &= ~0x40;
      obj->context_timer = 0.0f;
      obj->context_object = obstacle;
      obj->glow_object = obstacle;
      obj->glow_position = obstacle->v28;
      obj->glow_radius = obstacle->f6c * obstacle->f6c;
      return;
    }
    if (item != 0) {
      obj->context_variant_flags &= ~0x40;
      obj->context_timer = 0.0f;
      obj->context_object = item;
      obj->glow_object = item;
      obj->context_phase = 4;
      obj->glow_kind = 4;
      obj->glow_position = item->mid_position;
      obj->glow_radius = item->scale * item->fb4;
      return;
    }
    obj->context_variant_flags |= 0x40;
    obj->character_context = 0xff;
    obj->glow_object = 0;
    memset(&obj->glow_position, 0, 0x2c);
    NewRumble(obj->p112c->pad, 0.7f, 0);
    GameCam_Judder(GameCam, 1.25f, 3,
                   &((GIZOBSTACLE_s *)obj->context_object)->v28);
    return;
  }
  if ((obj->p54->game_character->flags13c & 0x1000000) == 0) {
    return;
  }
  if ((obj->b1fc & 0x80) == 0) {
    return;
  }
  if ((u8)obj->ground_flags == 0) {
    return;
  }
  if (ObjLandReady(obj) == 0 && (u8)obj->character_context != 0xa) {
    return;
  }
  if (!((i32 (*)(Unk0062bf50 *, i32))IsUnk0062bf50Clear)((Unk0062bf50 *)obj,
                                                         0x25) &&
      !((i32 (*)(Unk0062bf50 *, i32))IsUnk0062bf50Clear)((Unk0062bf50 *)obj,
                                                         0x24)) {
    return;
  }
  near_item = 0;
  near_obstacle = 0;
  range = radius * radius;
  item = FUN_004ff450(obj, world, &range, radius);
  obstacle = Transform_FindFreezeObstacleTarget(obj, world, &range, radius);
  if (obstacle == 0) {
    if (item == 0) {
      return;
    }
    FUN_0062c880(obj, (i32)item, 0x25);
    if (obj->glow_object != 0 && obj->glow_kind == 0x25) {
      near_item = (GIZMOBLOWUP_s *)FUN_0062bff0((Unk0062bff0Obj *)obj);
    }
    if (near_item != item) {
      return;
    }
    Transform_DrawTarget((*(u8 *)&near_item->b122 >> 1) & 3, 1,
                         &near_item->mid_position, 1.0f, 1.0f);
    if (flag == 0) {
      return;
    }
    obj->context_variant_flags &= ~0x40;
    obj->context_timer = 0.0f;
    obj->character_context = 0x56;
    obj->context_object = item;
    obj->context_animation = 0xa0;
    obj->context_phase = 4;
    if (obj->p50->animation_configs[0xa0] != 0 &&
        (obj->p50->animation_configs[0xa0]->b4 & 2) == 0) {
      obj->context_duration =
          AnimDuration(obj->character_id, 0xa0, 0.0f, 0.0f, 1);
    } else {
      obj->context_duration = 2.0f;
    }
    if (obj->context_duration <= 0.0f) {
      obj->context_duration = 2.0f;
    }
    obj->movement_facing_angle =
        NuAtan2D(((GIZMOBLOWUP_s *)obj->context_object)->mid_position.x -
                     obj->collision_position.x,
                 ((GIZMOBLOWUP_s *)obj->context_object)->mid_position.z -
                     obj->collision_position.z);
    if ((u16)obj->character_id == (u16)id_MRFREEZE) {
      Hint_SetComplete(g_unk00960e9c);
      return;
    }
    if ((u16)obj->character_id == id_POISONIVY) {
      Hint_SetComplete(g_unk00960ed4);
    }
    return;
  }
  FUN_0062c880(obj, (i32)obstacle, 0x24);
  if (obj->glow_object != 0 && obj->glow_kind == 0x24) {
    near_obstacle = (GIZOBSTACLE_s *)FUN_0062c070((Unk0062c070Obj *)obj);
    *(u32 *)((char *)obstacle + 0x98) |= 1;
  }
  if (near_obstacle != obstacle) {
    return;
  }
  Transform_DrawTarget(obj->p54->game_character->transformatron_type, 1,
                       &near_obstacle->v28, 1.0f, 1.0f);
  if (flag == 0) {
    return;
  }
  obj->context_variant_flags &= ~0x40;
  obj->context_timer = 0.0f;
  obj->character_context = 0x56;
  obj->context_object = obstacle;
  obj->context_animation = 0xa0;
  obj->context_phase = 5;
  if (obj->p50->animation_configs[0xa0] != 0 &&
      (obj->p50->animation_configs[0xa0]->b4 & 2) == 0) {
    obj->context_duration =
        AnimDuration(obj->character_id, 0xa0, 0.0f, 0.0f, 1);
  } else {
    obj->context_duration = 2.0f;
  }
  if (obj->context_duration <= 0.0f) {
    obj->context_duration = 2.0f;
  }
  Hint_SetComplete(g_unk00960e9c);
}
