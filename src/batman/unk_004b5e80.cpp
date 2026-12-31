// batman/unk_004b5e80.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gamecharacterdata_unk.h"
#include "../gameapi/gameobject_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "worldinfo_type_unk.h"

f32 Unk941534 = 0.03f;
f32 Unk941538 = 0.2f;
f32 Unk94153c = 0.01f;
f32 Unk941540 = 0.1f;
i32 g_unk009caf2c = 0; // another lightning_type

static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct GAMECHARACTERDATA_s;
u32 GetUnk4b5eb0Flag(GAMECHARACTERDATA_s *p_) {
  GAMECHARACTERDATA_s *p = p_;
  if (p != 0)
    return (p->flags148 >> 26) & 1;
  return 0;
}

void GetUnk4b5ed0Pos(GameObject_s *obj, nuvec_s *out) {
  i8 s = obj->p54->game_character->head_locator;
  if (s != -1) {
    *out = *(nuvec_s *)&obj->locator_matrices[s].m30;
  } else {
    *out = obj->upper_position;
  }
}

struct GameObject_s;
struct Unk4b5f50Inner {
  char pad0[0x8fc];
  i32 effect;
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
extern f32 FRAMETIME;

struct WORLDINFO_s;
// Force-lightning bolt between two points: dynamic light, laser, debris at
// each end.
void FUN_004b5f50(WORLDINFO_s *world, struct Zap4e0Obj *obj_, nuvec_s *a,
                  nuvec_s *b, f32 prob) {
  GameObject_s *obj = (GameObject_s *)obj_;
  nuvec_s delta;
  nuvec_s colour;
  nuvec_s position;
  nuvec_s ray;
  nuvec_s hit;
  f32 radius;
  rtlDynamicEnable(obj->dynamic_light_id, 1);
  radius = NuVecDist(b, a, &delta) * 0.5;
  rtlDynamicSetRadii(obj->dynamic_light_id, radius, radius + 0.5);
  colour.y = qrand() < 0x8000 ? 2.0f : 0.25f;
  colour.z = colour.x = 0.0f;
  rtlDynamicSetColours(obj->dynamic_light_id, &colour, 0);
  position.x = delta.x * 0.5 + obj->collision_position.x;
  position.y = delta.y * 0.5 + obj->collision_position.y;
  position.z = 0.5 * delta.z + obj->collision_position.z;
  rtlDynamicSetPos(obj->dynamic_light_id, &position);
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
        (*(Unk4b5f50Inner **)((char *)world->debris_sys + 0x8))->effect, &hit,
        60, FRAMETIME, 0, 0, 0);
  }
  NuVecNeg(&ray, &delta);
  if (NewRayCastScaleYMask(b, &ray, 0.0f, 1.0f, 0, 0)) {
    NuVecAdd(&hit, b, &ray);
    AddVariableShotDebrisEffectTimed1(
        (*(Unk4b5f50Inner **)((char *)world->debris_sys + 0x8))->effect, &hit,
        60, FRAMETIME, 0, 0, 0);
  }
}

void ReleaseTakeOver(GameObject_s *obj, i32 a);

void Lever_Release(GameObject_s *obj);
f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                 f32 end_frame, i32 subtract_blend_out);
struct Unk4b62e0Mid {
  char pad0[0x564];
  i32 f564;
};
void FUN_004b62e0(GameObject_s *obj) {
  GameObject_s *o = obj;
  u32 flags = o->flags1418;
  u32 t = (o->flags1fc ^ (flags >> 11)) & 2;
  o->flags1fc ^= t;
  o->last_takeover = 0;
  if ((flags >> 11) & 1) {
    o->flags1418 = flags & ~0x800;
    Lever_Release(obj);
    if (((Unk4b62e0Mid *)o->p50->animations)->f564 != 0) {
      o->character_context = 0x77;
      o->context_animation = 0x159;
      o->context_timer = AnimDuration(o->character_id, 0x159, 0.0f, 0.0f, 1);
    }
  }
}

void ReleaseTakeOverIfFlagged(GameObject_s *obj) {
  u32 flags = obj->flags1418;
  if ((flags & 0x800) || obj->character_context == 'j' ||
      obj->character_context == 'w') {
    ReleaseTakeOver(obj, 1);
  }
}

void FUN_004b63e0(GameObject_s *p) {
  char c = p->character_context;
  if (c == 'j' || c == 'w') {
    ReleaseTakeOver(p, 1);
  }
}

void TakeOverGameObject(GameObject_s *obj, GameObject_s *target, i32 a, i32 b);

i32 FUN_004b6410(GameObject_s *a, GameObject_s *b, i32 unused0, i32 unused1) {
  GameObject_s *pa = a;
  GameObject_s *pb = b;
  char c;
  TakeOverGameObject(a, b, 1, 1);
  u32 f = pa->flags1fc;
  u32 t = (f << 11) ^ pa->flags1418;
  pa->character_context = 0x6a;
  pa->context_animation = 0x118;
  pa->flags1418 ^= t & 0x1000;
  pa->flags1fc = f | 2;
  pb->flags1418 |= 0x800;
  if (*(i32 *)((char *)pb->p50->animations + 0x568) != 0) {
    pb->character_context = 0x77;
    pb->context_animation = 0x15a;
    pb->context_timer = AnimDuration(pb->character_id, 0x15a, 0.0f, 0.0f, 1);
  }
  c = (char)pa->b1f8 & 5;
  pa->b15ae = c;
  pa->flags1f8 = (~(i32)c & pa->flags1f8) | 4;
  c = (char)pb->b1f8 & 5;
  pb->b15ae = c;
  pb->flags1f8 = (~(i32)c & pb->flags1f8) | 4;
  pb->current_hp = 3;
  return 1;
}

void GetUnk4b5ed0Pos(GameObject_s *obj, nuvec_s *out);
i32 FUN_004b6410(GameObject_s *a, GameObject_s *b, i32 c, i32 d);
i32 ObjLandReady(GameObject_s *obj);
void FUN_0062c880(GameObject_s *obj, i32 a, i32 b);
void SetHeadTarget(struct HeadObj *o, nuvec_s *target, i8 prio, f32 a4, f32 a5,
                   f32 a6);
void Hint_SetComplete(i32 id);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
struct WORLDINFO_s;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
extern i32 HIGHGAMEOBJECT;
extern GameObject_s *Obj;
extern i32 g_unk00960578;
extern i32 g_unk00960e8c;
extern u32 g_unk009c61d4;

void FUN_004b6540(GameObject_s *obj_, i32 flag) {
  GameObject_s *obj = obj_;
  WORLDINFO_s *world;
  GameObject_s *best_target = 0;
  GameObject_s *target;
  GameObject_s *candidate;
  f32 best = 3.0f;
  f32 dist;
  f32 timer;
  nuvec_s own;
  nuvec_s other;
  i32 index;
  world = WorldInfo_CurrentlyActive();
  if (obj == 0)
    return;
  if (obj->character_context == 0x77) {
    timer = obj->context_timer - FRAMETIME;
    obj->context_timer = timer;
    if (timer <= 0.0f)
      obj->character_context = 0xff;
    return;
  }
  if (obj->flags1418 & 0x800) {
    target = obj->p1158;
    if (target == 0 || target->character_context != 0x6a ||
        (target->flags1fc & 0x1000) == 0 || (u8)target->b257 != 0) {
      ReleaseTakeOver(obj, 1);
      obj->flags1418 &= ~0x800;
      return;
    }
    return;
  }
  if (obj->character_context == 0x6a) {
    target = obj->p1158;
    if (target != 0 && (target->flags1418 & 0x800) &&
        (target->flags1fc & 0x1000) && (u8)target->b257 == 0) {
      dist =
          NuVecDist(&obj->collision_position, &target->collision_position, 0);
      if (dist > 5.0f) {
        ReleaseTakeOver(obj, 1);
        target->flags1418 &= ~0x800;
      }
      GameAudio_PlaySfx(0xba, &obj->collision_position, 0, 0);
      if (obj->dynamic_light_id != -1) {
        i8 slot = obj->p54->game_character->weapon_shoot_locator[0];
        if (slot != -1) {
          nuvec_s *s = (nuvec_s *)&obj->locator_matrices[slot].m30;
          *(i32 *)&own.x = *(i32 *)&obj->locator_matrices[slot].m30;
          *(i32 *)&own.y = *(i32 *)&s->y;
          *(i32 *)&own.z = *(i32 *)&s->z;
        } else {
          *(i32 *)&own.x = *(i32 *)&obj->upper_position.x;
          *(i32 *)&own.y = *(i32 *)&obj->upper_position.y;
          *(i32 *)&own.z = *(i32 *)&obj->upper_position.z;
        }
        GetUnk4b5ed0Pos(target, &other);
        FUN_004b5f50(world, (struct Zap4e0Obj *)obj, &own, &other, dist);
      }
      return;
    }
    obj->character_context = 0xff;
    return;
  }
  if ((obj->p54->game_character->flags148 & 0x4000000) == 0)
    return;
  if ((obj->flags1fc & 0x80) == 0)
    return;
  if (ObjLandReady(obj) == 0)
    return;
  candidate = Obj;
  for (index = 0; index < HIGHGAMEOBJECT; index++, candidate++) {
    if ((candidate->flags1fc & 0x1000) && (u8)candidate->b257 == 0 &&
        candidate->b254 != 0 && (candidate->flags1418 & 0x2000) &&
        (u8)candidate->b24c == 0xff && (candidate->flags1418 & 0x800) == 0 &&
        candidate->character_context != 0x6a &&
        (g_unk00960578 == -1 ||
         (candidate->character_context != g_unk00960578 &&
          (candidate->flags1418 & 0x4000) == 0))) {
      f32 d = NuVecDist(&obj->collision_position,
                        &candidate->collision_position, 0);
      if (d < best) {
        g_unk009c61d4 |= 1;
        best = d;
        best_target = candidate;
      }
    }
  }
  if (best_target == 0)
    return;
  FUN_0062c880(obj, (i32)best_target, 2);
  SetHeadTarget((struct HeadObj *)obj, &best_target->collision_position, 2,
                2.0f, 5.0f, 10.0f);
  if (flag == 0)
    return;
  if (obj->glow_pending != obj->glow_object)
    return;
  Hint_SetComplete(g_unk00960e8c);
  if (FUN_004b6410(obj, best_target, 1, 1) == 2) {
    obj->tag_flags |= 0xc;
    obj->f9e8 = 1.0f;
    obj->pending_tag_target = best_target;
  }
}
