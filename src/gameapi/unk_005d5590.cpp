// gameapi/unk_005d5590.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../batman/worldinfo_type_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "detonator_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gamecamera_unk.h"
#include "gamemsg_unk.h"
#include "gameobject_unk.h"
#include "gamepads_unk.h"
#include "timer_unk.h"
#include <stdio.h>
#include <string.h>
struct AIGROUP_s;
struct SpinnerAntiNode;
f32 g_unk00961040 = 0.75f;
f32 g_unk00961044 = 1.0f;
f32 g_unk00961048 = 0.010000001f;

static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static void NuVecZeroInline(f32 *v);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct GameObject_s;
f32 g_unk00960f94 = 0.3f;
DETONATORSYS_s *Detonator = 0;
f32 g_unk00ac6f4c = g_unk00960f94 + 0.7f;

extern i32 g_unk00960dbc;
extern i32 g_unk00960e2c;
extern i32 g_unk00960e30;
extern i32 g_unk00960e68;
extern i32 g_unk00960ecc;

extern nuvec_s v001;

void NuCameraTransformScreenClip(NUVEC *screen, NUVEC *world, i32 count,
                                 NUMTX *matrix);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void NewRumbleAllPlayers(f32 a, f32 b, i32 c, i32 d);
void GameCam_NewShake(GAMECAMERA_s *camera, f32 amount, f32 duration,
                      f32 speed);

void DetonatorSys_RegisterCallbacks(void (*callback)(DETONATOR_s *, float &)) {
  if (0) {
    // Something in this object calls these and the call is optimised out: the
    // original has a copy of each. Which function it is isn't known.
    NuVecZeroInline(0);
  }
  if (Detonator != 0)
    Detonator->callback = callback;
}

u16 DetonatorSys_RegisterType(DETONATORTYPE *type) {
  if (Detonator != 0 && Detonator->bomb_count < 3) {
    Detonator->bombs[Detonator->bomb_count].u08 = type->u08;
    Detonator->bombs[Detonator->bomb_count].f00 = type->f00;
    Detonator->bombs[Detonator->bomb_count].f04 = type->f04;
    Detonator->bombs[Detonator->bomb_count].u0a = type->u0a;
    Detonator->bombs[Detonator->bomb_count].light = type->light;
    Detonator->bombs[Detonator->bomb_count].u0e = type->u0e;
    Detonator->bombs[Detonator->bomb_count].v10 = type->v10;
    Detonator->bombs[Detonator->bomb_count].u28 = type->u28;
    Detonator->bombs[Detonator->bomb_count].u2a = type->u2a;
    if (type->name[0] != 0)
      NuStrNCpy(Detonator->bombs[Detonator->bomb_count].name, type->name, 16);
    else
      NuStrCpy(Detonator->bombs[Detonator->bomb_count].name, "default");
    Detonator->bombs[Detonator->bomb_count].u1e = type->u1e;
    Detonator->bombs[Detonator->bomb_count].u20 = type->u20;
    Detonator->bombs[Detonator->bomb_count].u22 = type->u22;
    Detonator->bombs[Detonator->bomb_count].u24 = type->u24;
    Detonator->bombs[Detonator->bomb_count].u26 = type->u26;
    Detonator->bombs[Detonator->bomb_count].callback = type->callback;
    Detonator->bomb_count++;
    return Detonator->bomb_count - 1;
  }
  return 0xffff;
}

void DetonatorSys_Init(int count, int a, int b, int c, int d, variptr_u *buf,
                       variptr_u end) {
  if (count < 1)
    return;
  buf->addr = (buf->addr + 3) & ~3;
  Detonator = (DETONATORSYS_s *)buf->addr;
  buf->addr = (buf->addr + sizeof(DETONATORSYS_s) + 3) & ~3;
  Detonator->detonators = (DETONATOR_s *)buf->addr;
  Detonator->count = count;
  Detonator->param_c8 = a;
  Detonator->param_ca = b;
  Detonator->param_cc = c;
  Detonator->param_ce = d;
  buf->addr += count * sizeof(DETONATOR_s);
}

DETONATOR_s *DetonatorSys_GetList(int *count) {
  if (Detonator != 0) {
    if (count != 0)
      *count = Detonator->count;
    return Detonator->detonators;
  }
  if (count != 0)
    *count = 0;
  return 0;
}

i16 Detonators_GetBombLight(i16 bomb) {
  if (Detonator != 0 && bomb >= 0 && bomb < Detonator->bomb_count)
    return Detonator->bombs[bomb].light;
  return -1;
}

void Detonators_Reset() {
  if (Detonator != 0) {
    memset(Detonator->detonators, 0, Detonator->count * sizeof(DETONATOR_s));
  }
}

extern CHEAT_s g_unk00936f10[71];
extern i32 g_unk00960b00;

i32 Cheat_IsOn(CHEAT_s *cheat);

// close: orig loads obj into ebx before the Detonator test; ours after it.
static DETONATOR_s *Detonator_FindFreeSlot(GameObject_s *obj) {
  if (Detonator != 0) {
    i32 type = obj->p54->game_character->detonator_type;
    i16 max;
    if (Cheat_IsOn(&g_unk00936f10[g_unk00960b00]) && type == 0)
      max = type + 6;
    else
      max = type == 2.0f ? 1 : 3;
    i32 limit = max;
    i32 owned = 0;
    i32 slot = -1;
    for (i32 i = 0; i < Detonator->count; i++) {
      DETONATOR_s *det = &Detonator->detonators[i];
      if (det->flags & 1) {
        if (det->owner == obj && ++owned == limit)
          return 0;
      } else if (slot == -1) {
        slot = i;
      }
    }
    if (slot != -1)
      return &Detonator->detonators[slot];
  }
  return 0;
}

DETONATOR_s *Detonator_FindNearest(nuvec_s *pos, float range,
                                   GameObject_s *owner) {
  DETONATOR_s *best = 0;
  if (Detonator != 0) {
    DETONATOR_s *d = Detonator->detonators;
    f32 best_dist = range != 0.0f ? range * range : 1.0e9f;
    for (i32 i = 0; i < Detonator->count; i++, d++) {
      if ((d->flags & 1) && (owner == 0 || d->owner == owner)) {
        f32 dist = NuVecDistSqr(pos, &d->pos, 0);
        if (dist < best_dist) {
          best_dist = dist;
          best = d;
        }
      }
    }
  }
  return best;
}

DETONATOR_s *Detonator_FindOldest(GameObject_s *owner, f32 range) {
  DETONATOR_s *oldest = 0;
  if (Detonator != 0) {
    f32 oldest_time = -1.0f;
    DETONATOR_s *d = Detonator->detonators;
    for (i32 i = 0; i < Detonator->count; i++, d++) {
      if ((d->flags & 1) && d->owner == owner && d->timer > oldest_time) {
        if (!(range > 0.0f) || (d->flags & 2) ||
            !(NuVecDistSqr(&d->pos2, &owner->collision_position, 0) > range)) {
          oldest_time = d->timer;
          oldest = d;
        }
      }
    }
  }
  return oldest;
}

DETONATOR_s *Detonator_FindCharacterDetonator(GameObject_s *character) {
  if (Detonator != 0) {
    DETONATOR_s *list = Detonator->detonators;
    DETONATOR_s *det = list;
    for (i32 i = 0; i < Detonator->count; i++, det++) {
      if ((det->flags & 1) && list[i].character == character)
        return &list[i];
    }
  }
  return 0;
}

struct EXPLOSION;
EXPLOSION *AddExplosion(nuvec_s *position, float radius, float strength,
                        GameObject_s *object, i32 effect, i32 flags, i32 b);
i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
void AddPartDebris(partdebrissys_s *sys, i32 index, nuvec_s *position);
i32 KillGameObject(GameObject_s *obj, i32 a, i32 b);
void GameAntinode_UnregisterAntiNode(void *system, SpinnerAntiNode *node);
extern void (*g_unk00ab08a0)(GameObject_s *object);

void Detonator_Explode(WORLDINFO_s *world, DETONATOR_s *det, i32 clear_char) {
  if (world != 0 && det != 0) {
    nuvec_s *pos;
    i32 i;
    i16 sfx;
    i32 type;
    f32 radius;
    EXPLOSION *explosion;
    GameObject_s *character;

    if (clear_char != 0)
      det->character = 0;
    if ((*(void (*(*))(DETONATOR_s *det))&g_unk00ab08a0) != 0)
      (*(void (*(*))(DETONATOR_s *det))&g_unk00ab08a0)(det);
    pos = &det->pos2;
    for (i = 0; i < 3; i++) {
      AddGameDebris(world->debris_sys, (&Detonator->param_c8)[i], pos);
    }
    AddPartDebris((partdebrissys_s *)world->part_debris_sys,
                  Detonator->param_ce, pos);
    NewRumbleAllPlayers(1.0f, 0.1f, 0, 0);
    sfx = Detonator->bombs[det->type].u26;
    if (sfx >= 0)
      GameAudio_PlaySfx(sfx, &det->pos, 0, 0);
    GameCam_NewShake(GameCam, 1.0f, 1.0f, 1.0f);
    radius = 0.75f;
    if (Detonator->callback != 0)
      Detonator->callback(det, radius);
    type = det->type;
    if ((f64)type != 2.0)
      explosion = AddExplosion(pos, radius, 0.5f, 0, -1, 0x20067, type);
    else
      explosion = AddExplosion(pos, radius, 0.5f, 0, -1, 0x4061, type);
    *((u8 *)explosion + 0x33) = det->f5c;
    det->flags &= 0xfe;
    det->owner = 0;
    if (det->node != 0) {
      GameAntinode_UnregisterAntiNode((void *)world->game_antinode_sys,
                                      (SpinnerAntiNode *)det->node);
      det->node = 0;
    }
    character = det->character;
    if (character != 0) {
      if ((character->flags1fc & 0x1000) != 0 && character->b257 == 0) {
        if ((f64)det->type == 2.0) {
          AddExplosion(pos, radius, 0.5f, 0, -1, 0x4061, det->type);
          KillGameObject(det->character, 2, 0);
        } else {
          KillGameObject(character, 1, 1);
        }
      }
      det->character = 0;
    }
  }
}

struct Unk5d6000Node {
  NUVEC pos; // 0x00
  f32 f0c;   // 0x0c
  f32 f10;   // 0x10
  f32 f14;   // 0x14
  u8 pad18[0x33 - 0x18];
  u8 c33;
  u8 c34;
  u8 c35;
  u8 c36;
};

struct Unk5d6000Det {
  NUVEC pos;           // 0x00
  NUVEC pos2;          // 0x0c
  NUVEC screen;        // 0x18
  GameObject_s *owner; // 0x24
  u8 type;             // 0x28
  union {
    u8 flags; // 0x29
    struct {
      u8 b0 : 1;
      u8 b1 : 1;
      u8 b2 : 1;
      u8 b3 : 1;
      u8 b4 : 1;
    };
  };
  u16 ax;                  // 0x2a
  u16 ay;                  // 0x2c
  u16 az;                  // 0x2e
  f32 timer;               // 0x30
  GameObject_s *character; // 0x34
  Unk5d6000Node *node;     // 0x38
  nugspline_s *spline;     // 0x3c
  i16 seg;                 // 0x40
  u8 pad42;
  u8 f43;  // 0x43
  f32 f44; // 0x44
  u32 pad48;
  NUVEC target; // 0x4c
  f32 f58;      // 0x58
  u32 pad5c;
};

struct SPLINEPOS_s;
void InitSplinePosition(SPLINEPOS_s *position, nugspline_s *spline,
                        f32 distance, i32 looping);
f32 FUN_0065f200(nugspline_s *surf, nuvec_s *pos, nuvec_s *out, i32 *a, i32 *b,
                 f32 *c, f32 *d, f32 *e);
struct GravityLevel;
extern GravityLevel *g_unk009ca80c;

struct DetDrawSpecial {
  u8 pad0[0xe];
  u8 fe; // 0x0e
  u8 padf;
};
// The flag byte at DETONATOR_s +0x29: bit 1 holds the last draw result.
struct DetDrawFlags {
  u8 b0 : 1;
  u8 drawn : 1;
};
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;

static void Unk_005d5e80(Unk5d6000Det *d, nugspline_s *hit) {
  if (d->character != 0) {
    f32 dist = 0.0f;
    d->spline = hit;
    FUN_0065f200((nugspline_s *)hit, &d->pos, 0, 0, 0, 0, &d->f58, &dist);
    d->b3 = d->f58 >= 0.5f ? 1 : 0;
    if (*(i32 *)&WORLD->current_level == (i32)g_unk009ca80c && (d->flags & 8)) {
      d->spline = 0;
      return;
    }
    {
      NUVEC dir;
      InitSplinePosition((SPLINEPOS_s *)&d->spline, d->spline, d->f58 * dist,
                         0);
      d->character->flags1418 |= 0x10000;
      d->flags |= 0x14;
      NuVecSub(&dir, &d->target, &d->character->collision_position);
      d->ay = (u16)NuAtan2D(dir.x, dir.z);
    }
  }
}

struct Unk5d5f70P {
  char pad0[0x80];
  NUVEC pos;
  char pad8c[0x1dc - 0x8c];
  f32 f1dc;
};
struct Unk5d5f70Obj {
  char pad0[0x2c];
  u16 angle;
  char pad2e[6];
  Unk5d5f70P *p;
  i32 FUN_005d5f70();
};
extern "C" i32 NewRayCastScaleYMask(NUVEC *position, NUVEC *movement,
                                    f32 radius, f32 scale_y, i32 scan_flags,
                                    u32 terrain_mask);

i32 Unk5d5f70Obj::FUN_005d5f70() {
  NUVEC b;
  NUVEC a;
  i32 z = 0;
  a = p->pos;
  b.x = b.y = 0.0f;
  b.z = p->f1dc + 0.1f;
  NuVecRotateY(&b, &b, angle);
  if (NewRayCastScaleYMask(&a, &b, 0.0f, 1.0f, z, z))
    z = 1;
  IgnoreWallSplines = 0;
  return z;
}

void MoveSplinePosition(SPLINEPOS_s *position, f32 distance);
void SeekVec(NUVEC *result, NUVEC *current, NUVEC *target, f32 rate);
extern "C" void FullReflect(NUVEC *normal, NUVEC *movement, NUVEC *result);
extern "C" i32 NewRayCastGetImpactTerrainType(void);
extern "C" void NewRayCastGetImpactNormal(NUVEC *normal);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 flags);
void NuVecRotateZ(NUVEC *out, NUVEC *v, i32 a);
void GameAntinode_FindGridPosition(WORLDINFO_s *world, nuvec_s *node, f32 a,
                                   f32 b, u8 *c, u8 *d, u8 *e, u8 *f);
void PushAway(NUVEC *pos, f32 a, i32 b, i32 c, i32 d, i32 e, i32 f, f32 g,
              i32 h);
struct GIZMOBLOWUP_s *FindNearestGizmoBlowUpRadius(WORLDINFO_s *world, f32 *pos,
                                                   f32 radius);
void Hint_SetComplete(i32 id);
extern f32 FRAMETIME;
extern f32 default_path_heighttol;
extern f32 g_unk009ca98c;
extern i32 g_unk00ad1fd4;
void *FUN_0065f4b0(WORLDINFO_s *ctx, nuvec_s *pos, f32 *outDist, nuvec_s *outPt,
                   i32 mode, void **outEntry);
struct Unk5dec50Hit {
  u8 pad0[0xa4];
  u8 fa4;
};

void FUN_005d6000(WORLDINFO_s *world) {
  if (Detonator != 0) {
    NUVEC v;
    Unk5d6000Det *d = (Unk5d6000Det *)Detonator->detonators;
    for (i32 i = 0; i < Detonator->count; i++, d++) {
      if (d->flags & 1) {
        if (d->type > Detonator->bomb_count)
          continue;
        d->timer = FRAMETIME + d->timer;
        NuCameraTransformScreenClip(&d->screen, &d->pos2, 1, 0);
        if (d->timer >= Detonator->bombs[d->type].f00 + (f64)0.7f) {
          Detonator_Explode(world, (DETONATOR_s *)d, 0);
        } else {
          i16 sfx;
          u16 flags;
          if (d->timer >= Detonator->bombs[d->type].f00 ||
              (d->owner != 0 && (u8)d->owner->b257 == 0 &&
               d->owner->f126c >= g_unk00960f94)) {
            sfx = Detonator->bombs[d->type].u24;
            if (sfx >= 0)
              GameAudio_PlaySfx(sfx, &d->pos, 0, 0);
          } else {
            sfx = Detonator->bombs[d->type].u20;
            if (sfx >= 0)
              GameAudio_PlaySfx(sfx, &d->pos, 0, 0);
          }
          flags = Detonator->bombs[d->type].u08;
          if ((flags & 1) && d->character != 0) {
            if (flags & 2) {
              i16 moved = 0;
              if (flags & 8) {
                void *hit;
                f32 dist;
                if (d->spline == 0) {
                  if (!(d->flags & 0x10)) {
                    hit = FUN_0065f4b0(world, &d->character->collision_position,
                                       &dist, &v, g_unk00ad1fd4, 0);
                    if (hit != 0 && dist < g_unk00961048) {
                      NuVecSub(&v, &v, &d->character->collision_position);
                      if (NuVecDot(&d->character->velocity, &v) > 0.0f)
                        Unk_005d5e80(d, (nugspline_s *)hit);
                    }
                  }
                }
                if (d->spline != 0) {
                  MoveSplinePosition((SPLINEPOS_s *)&d->spline,
                                     (d->flags & 8) ? -FRAMETIME : FRAMETIME);
                  if (!(d->flags & 4)) {
                    i32 cur;
                    i32 next;
                    d->character->collision_position = d->target;
                    d->character->position = d->character->collision_position;
                    d->character->position.y = d->character->position.y -
                                               d->character->collision_height;
                    cur = d->seg;
                    if (d->flags & 8) {
                      if (cur > 1) {
                        next = d->seg - 1;
                      } else {
                        cur = 1;
                        next = 0;
                      }
                    } else {
                      next = cur + 1;
                    }
                    NuVecSub(&v, &d->spline->pts[next], &d->spline->pts[cur]);
                    d->ay = (u16)NuAtan2D(v.x, v.z);
                    if (d->f43 != 0 || ((d->flags & 8) && d->f44 <= 0.0f)) {
                      d->spline = 0;
                      d->character->flags1418 &= 0xfffeffff;
                      d->character->character_context = 0xff;
                    }
                  }
                  if (d->flags & 4) {
                    SeekVec(&d->character->collision_position,
                            &d->character->collision_position, &d->target,
                            3.0f);
                    d->character->position = d->character->collision_position;
                    d->character->position.y = d->character->position.y -
                                               d->character->collision_height;
                    NuVecSub(&v, &d->target, &d->character->collision_position);
                    d->ay = (u16)NuAtan2D(v.x, v.z);
                    if (NuVecMagSqr(&v) < 0.2f * 0.2f)
                      d->flags &= 0xfb;
                  }
                  d->character->movement_angle = d->ay;
                  NUVEC *velocity = &d->character->velocity;
                  velocity->x = velocity->y = velocity->z = 0.0f;
                  moved = 1;
                }
              }
              if (d->spline == 0) {
                v.x = v.y = 0.0f;
                v.z = Detonator->bombs[d->type].f04;
                NuVecRotateY(&v, &v, d->ay);
                if ((u8)d->character->character_context == 0xff) {
                  d->character->velocity.x = v.x;
                  d->character->velocity.z = v.z;
                } else {
                  d->ay = d->character->movement_angle;
                }
                if (((Unk5d5f70Obj *)d)->FUN_005d5f70() != 0) {
                  NUVEC n;
                  if (NewRayCastGetImpactTerrainType() == 1) {
                    Detonator_Explode(world, (DETONATOR_s *)d, 0);
                    continue;
                  }
                  moved = 1;
                  NewRayCastGetImpactNormal(&n);
                  FullReflect(&n, &d->character->velocity,
                              &d->character->velocity);
                  if (d->character->velocity.y > 2.0f)
                    d->character->velocity.y = 2.0f;
                }
                d->ay = (u16)NuAtan2D(d->character->velocity.x,
                                      d->character->velocity.z);
                d->character->facing_angle = d->ay;
                d->character->previous_movement_angle =
                    d->character->facing_angle;
              }
              if (moved != 0) {
                Unk5dec50Hit *h = (Unk5dec50Hit *)FindNearestGizmoBlowUpRadius(
                    world, &d->character->collision_position.x,
                    (d->character->radius + (f64)0.1f));
                if (h != 0 && (h->fa4 & 2)) {
                  Detonator_Explode(world, (DETONATOR_s *)d, 0);
                  Hint_SetComplete(g_unk00960ecc);
                  continue;
                }
              }
              d->character->saved_position = d->character->position;
              d->character->start_position = d->character->saved_position;
              d->character->movement_facing_angle = d->ay;
              d->character->movement_angle =
                  d->character->movement_facing_angle;
              d->character->target_velocity = d->character->velocity;
              d->character->f1614 = 0.0f;
              d->pos = d->character->position;
              d->pos2 = d->character->position;
              d->pos2.y = d->pos2.y + (f64)0.0775f;
            }
            if ((u8)d->character->character_context == 0xff) {
              d->character->context_animation = Detonator->bombs[d->type].u2a;
              d->character->animation_index =
                  (u16)d->character->context_animation;
            }
          } else {
            if (d->character != 0) {
              f32 y = GameShadow(d->character, &d->character->position,
                                 g_unk009ca98c, 0);
              d->character->position.y = y;
              d->pos.y = y;
              d->pos2.x = d->pos2.z = 0.0f;
              d->pos2.y = 0.0775f;
              NuVecRotateZ(&d->pos2, &d->pos2, d->az);
              NuVecRotateX(&d->pos2, &d->pos2, d->ax);
              NuVecAdd(&d->pos2, &d->pos2, &d->pos);
            } else {
              d->pos.y = GameShadow(0, &d->pos, g_unk009ca98c, 0);
              d->pos2.x = d->pos2.z = 0.0f;
              d->pos2.y = 0.0775f;
              NuVecRotateZ(&d->pos2, &d->pos2, d->az);
              NuVecRotateX(&d->pos2, &d->pos2, d->ax);
              NuVecAdd(&d->pos2, &d->pos2, &d->pos);
            }
          }
          if (d->node != 0) {
            if (d->timer >= Detonator->bombs[d->type].f00 ||
                (d->owner != 0 && (u8)d->owner->b257 == 0 &&
                 d->owner->f126c >= g_unk00960f94))
              d->node->f0c = g_unk00961040;
            else
              d->node->f0c = 0.08f;
            d->node->pos = d->pos2;
            d->node->f10 = d->pos2.y - default_path_heighttol;
            d->node->f14 = d->pos2.y + default_path_heighttol;
            GameAntinode_FindGridPosition(
                (WORLDINFO_s *)world, &d->node->pos, d->node->f0c, d->node->f0c,
                &d->node->c33, &d->node->c34, &d->node->c35, &d->node->c36);
            if (Detonator->bombs[d->type].u08 & 2) {
              d->node->pos = d->pos2;
              GameAntinode_FindGridPosition((WORLDINFO_s *)world, &d->node->pos,
                                            d->node->f0c, d->node->f0c,
                                            &d->node->c33, &d->node->c34,
                                            &d->node->c35, &d->node->c36);
            }
          }
        }
      }
      if ((d->flags & 1) && Detonator->bombs[d->type].u28 == -1) {
        PushAway(&d->pos2, 0.0775f, 0, 0, 0, 0, 0,
                 (d->timer < 0.5f ? d->timer + d->timer : 1.0f) * 2.0f, 5);
      }
    }
  }
}

i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *m);

void FUN_005d6870() {
  if (Detonator != 0) {
    DETONATOR_s *d = Detonator->detonators;
    f32 mtx[16];
    for (i32 i = 0; i < Detonator->count; i++, d++) {
      d->flags &= 0xfd;
      if ((d->flags & 1) && d->type <= Detonator->bomb_count) {
        if ((i16)Detonator->bombs[d->type].u0a >= 0) {
          NuMtxSetRotationY((numtx_s *)mtx, d->y_rotation);
          NuMtxRotateZ((numtx_s *)mtx, d->z_rotation);
          NuMtxRotateX((numtx_s *)mtx, d->x_rotation);
          NuMtxTranslate((numtx_s *)mtx, &d->pos);
          NuSpecialDrawAt(
              (nuhspecial_s *)&(
                  (struct DetDrawSpecial *)
                      WORLD->lev_objs)[(i16)Detonator->bombs[d->type].u0a],
              (numtx_s *)mtx);
          NuMtxPreTranslate((numtx_s *)mtx, &Detonator->bombs[d->type].v10);
        }
        if (GameTimer.update_count % 6 < 3 &&
            (d->timer >= Detonator->bombs[d->type].f00 ||
             (d->owner != 0 && d->owner->b257 == 0 &&
              d->owner->f126c >= g_unk00960f94))) {
          u16 l = Detonator->bombs[d->type].light;
          if (l != 0xffff) {
            if (((struct DetDrawSpecial *)WORLD->lev_objs)[(i16)l].fe != 0) {
              u8 c = NuSpecialDrawAt(
                  (nuhspecial_s *)&(
                      (struct DetDrawSpecial *)WORLD->lev_objs)[(i16)l],
                  (numtx_s *)mtx);
              ((DetDrawFlags *)&d->flags)->drawn = c;
              i16 sfx = Detonator->bombs[d->type].u22;
              if (sfx >= 0)
                GameAudio_PlaySfx(sfx, &d->pos, 0, 0);
              if (d->owner != 0)
                d->owner->flags130c |= 0x40000;
            }
          }
        } else {
          u16 l = Detonator->bombs[d->type].u0e;
          if (l != 0xffff) {
            if (((struct DetDrawSpecial *)WORLD->lev_objs)[(i16)l].fe != 0) {
              u8 c = NuSpecialDrawAt(
                  (nuhspecial_s *)&(
                      (struct DetDrawSpecial *)WORLD->lev_objs)[(i16)l],
                  (numtx_s *)mtx);
              ((DetDrawFlags *)&d->flags)->drawn = c;
            }
          }
        }
      }
    }
  }
}

struct Unk5d6ac0Obj {
  f32 x;
  f32 y;
  f32 z;
  char pad0c[0x2c - 0xc];
  u16 angle;
  char pad2e[6];
  Unk5d5f70P *p;
};

struct GIZMOBLOWUP_s;
GIZMOBLOWUP_s *FUN_005dda90(f32 *pos, f32 *dir, f32 radius, i32 angle, i32 xz,
                            u32 require, u32 exclude);
extern i32 g_unk00ad1fd4;

void Unk_005d6ac0(void *world, Unk5d6ac0Obj *obj) {
  NUVEC dir;
  NUVEC pt;
  NUVEC d;
  f32 dist;
  NuVecRotateY(&dir, &v001, obj->angle);
  if (FUN_0065f4b0((WORLDINFO_s *)world, &obj->p->pos, &dist, &pt,
                   g_unk00ad1fd4, 0) != 0 &&
      dist < g_unk00961044) {
    f64 dot;
    NuVecSub(&d, &pt, (NUVEC *)obj);
    NuVecNorm(&d, &d);
    dot = NuVecDot(&d, &dir);
    if (dot > NuSinApprox(0x4e38)) {
      obj->angle = (u16)NuAtan2D(pt.x - obj->x, pt.z - obj->z);
      return;
    }
  }
  {
    f32 *b = (f32 *)FUN_005dda90((f32 *)obj, &dir.x, 8.0f, 0xe38, 0, 2, 0);
    if (b != 0)
      obj->angle = (u16)NuAtan2D(b[0x58 / 4] - obj->x, b[0x60 / 4] - obj->z);
  }
}

i32 RotDiff(u16 current, u16 target);
void FastWeaponIn(GameObject_s *object, i32 force_sound);
extern i32 g_unk0096056c;
extern u16 g_unk00961a90;

static i32 FUN_005d6c10(GameObject_s *obj) {
  if (g_unk00961a90 != 0xffff &&
      ((i32 *)obj->p50->animations)[(i16)g_unk00961a90])
    return 1;
  return 0;
}

static void Unk_005d6c40(DETONATOR_s *t, GameObject_s *obj) {
  obj->context_phase = 0;
  obj->character_context = g_unk0096056c;
  FastWeaponIn(obj, 0);
  obj->context_animation = g_unk00961a90;
  obj->detonator = t;
  i32 ang = NuAtan2D(t->pos.x - obj->position.x, t->pos.z - obj->position.z);
  DETONATOR_s *p = obj->detonator;
  obj->movement_facing_angle = ang;
  obj->launch_origin.x = p->pos.x - NuSinApprox((u16)ang) * (f64)0.1684f;
  obj->launch_origin.z = p->pos.z - NuCosApprox((u16)ang) * (f64)0.1684f;
  obj->start_angle = (u16)RotDiff(ang, p->y_rotation);
}

struct ANIMPACKET_s;
struct CHARACTERMODEL_s;
int qrand(void);
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);
struct CHARACTERMODEL_s *APICharacterLoaded(i32 character_id);
i32 ObjLandReady(GameObject_s *obj);
void *GameAntinode_RegisterAntiNode(void *opaque_system, NUVEC *position,
                                    f32 radius, f32 extent_x, f32 extent_z,
                                    u16 angle, i32 shape, f32 duration);
struct nuvec_s;
struct nugspline_s;
struct PLAYERITEMTYPE_s;
GameObject_s *
AddDynamicCreature(i32 model, NUVEC *position, i32 angle, char *script_name,
                   struct AIPATHINFO_s *path_info_, AIGROUP_s *group,
                   i32 set_on_surface, struct nugspline_s *spline,
                   NUVEC *spline_offset, i32 spline_mode, i32 creature_set,
                   struct PLAYERITEMTYPE_s *item);

extern i32 g_unk00960568;
extern u32 g_unk0095f730;
extern CHARCONTEXTINFO *CInfo;
extern u16 g_unk00961a8c;

typedef struct Unk5d75d0Obj_s {
  i16 id; // 0x00
  u8 pad2[0x16 - 2];
  u8 off; // 0x16
} Unk5d75d0Obj;

typedef struct Unk5d75d0Elem_s {
  u8 pad0[0x58];
  f32 pos[3]; // 0x58
  u8 pad64[0xa0 - 0x64];
  u32 flags; // 0xa0
  u32 mask;  // 0xa4
  u8 pada8[0x12c - 0xa8];
} Unk5d75d0Elem;

typedef struct Unk5d75d0Char_s {
  u8 pad0[0x54];
  u32 *data; // 0x54
  u8 pad58[0x80 - 0x58];
  f32 pos[3]; // 0x80
  u8 pad8c[0x1fc - 0x8c];
  u8 flags1fc; // 0x1fc
  u8 pad1fd[0x1158 - 0x1fd];
  i32 f1158; // 0x1158
} Unk5d75d0Char;

typedef struct WorldInfo_s WORLDINFO;
struct WORLDINFO_s;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
extern GameObject_s *Player[8];
static __forceinline i32 Unk_005d75d0_Has(Unk5d75d0Char *p) {
  if (p->f1158 != 0 && (p->data[1] & 0x2000) != 0) {
    return 1;
  }
  return 0;
}

void FUN_005d6d10(WORLDINFO_s *world, GameObject_s *o) {
  f32 t;
  DETONATOR_s *oldest;
  DETONATOR_s *det;
  f32 *frame;

  if (g_unk0096056c == -1 || g_unk00960568 == -1)
    return;
  if (o->character_context != g_unk0096056c &&
      o->character_context != g_unk00960568) {
    if (((o->flags1fc & 0x80) != 0 || (o->flags140c & 0x80000000) != 0) &&
        (o->ground_flags != 0 || o->ground_contact_grace_timer > 0.0f ||
         o->jump_variant_state == 1) &&
        (ObjLandReady(o) != 0 ||
         (CInfo[o->character_context].flags & 0x2000) != 0)) {
      oldest = Detonator_FindOldest(o, 0.0f);
      if (oldest != 0 && (o->p112c->buttons_held & g_unk0095f730) != 0) {
        if (o->f126c > 0.0f || (o->flags130c & 0x20000) == 0) {
          f32 *p = &o->f126c;
          f64 h = *p;
          o->flags130c |= 0x20000;
          t = (f32)(h + FRAMETIME);
          *p = t;
          if (t >= g_unk00ac6f4c) {
            Detonator_Explode(world, oldest, 0);
            o->f126c = g_unk00ac6f4c - 0.3f;
            Hint_SetComplete(g_unk00960dbc);
          }
        }
      } else if (FUN_005d6c10(o) && oldest != 0 &&
                 (o->p112c->buttons_held & g_unk0095f730) == 0 &&
                 (o->flags130c & 0x20000) != 0 && o->f126c > 0.0f &&
                 o->f126c < g_unk00960f94 &&
                 (det = Detonator_FindNearest(
                      &o->lower_position, o->radius + (f64)0.1f + (f64)0.0775f,
                      o)) != 0) {
        Unk_005d6c40(det, o);
        o->velocity.z = 0.0f;
        o->velocity.x = 0.0f;
        if (AnimPlaying((ANIMPACKET_s *)&o->anim_time, o->context_animation, 1,
                        1) != 0)
          ResetAnimPacket((ANIMPACKET_s *)&o->anim_time, -1);
        if (o->p50->animations[o->context_animation] != 0)
          o->context_timer = AnimDuration(o->character_id, o->context_animation,
                                          0.0f, 0.0f, 1);
        else
          o->context_timer = 1.0f;
      } else if ((o->p112c->buttons_pressed & g_unk0095f730) != 0 ||
                 (oldest != 0 && o->f126c > 0.0f && o->f126c < g_unk00960f94)) {
        if (Detonator_FindFreeSlot(o) != 0 && o->f21c != 2000000.0 &&
            o->lower_position.y - o->f21c < (f64)0.155f) {
          o->launch_origin.x = o->lower_position.x;
          o->launch_origin.y = o->f21c;
          o->launch_origin.z = o->lower_position.z;
          if (Detonator_FindNearest(&o->launch_origin, 0.155f, 0) == 0) {
            o->context_phase = 0;
            o->character_context = g_unk00960568;
            FastWeaponIn(o, 0);
            o->context_animation = g_unk00961a8c;
            o->saved_pitch = o->surface_pitch;
            o->start_angle = (u16)qrand();
            o->saved_roll = o->surface_roll;
          } else {
            GameAudio_PlaySfx(0x45, 0, 0, 0);
          }
        } else {
          GameAudio_PlaySfx(0x45, 0, 0, 0);
        }
        if (o->character_context == g_unk00960568 ||
            o->character_context == g_unk0096056c) {
          o->velocity.z = 0.0f;
          o->velocity.x = 0.0f;
          if (AnimPlaying((ANIMPACKET_s *)&o->anim_time, o->context_animation,
                          1, 1) != 0)
            ResetAnimPacket((ANIMPACKET_s *)&o->anim_time, -1);
          if (o->p50->animations[o->context_animation] != 0)
            o->context_timer = AnimDuration(
                o->character_id, o->context_animation, 0.0f, 0.0f, 1);
          else
            o->context_timer = 1.0f;
        }
      }
      if ((o->p112c->buttons_held & g_unk0095f730) == 0) {
        o->f126c = 0.0f;
        o->flags130c &= ~0x20000;
      }
      return;
    }
    o->flags130c |= 0x20000;
    o->f126c = 0.0f;
    return;
  }

  o->flags130c |= 0x20000;
  o->f126c = 0.0f;
  frame = 0;
  if (o->p50->animations[o->context_animation] != 0) {
    frame =
        AnimPlaying((ANIMPACKET_s *)&o->anim_time, o->context_animation, 1, 0);
    if (frame == 0)
      return;
  }
  t = o->context_timer - FRAMETIME;
  o->context_timer = t;
  if (t <= 0.0f) {
    o->character_context = -1;
    if (o->context_phase != 0)
      return;
  } else {
    if (o->context_phase != 0)
      return;
    if (o->p50->animations[o->context_animation] != 0) {
      f32 marker = AnimListFrame(o->p50, o->context_animation,
                                 o->character_context != g_unk0096056c ? 2 : 0);
      if (frame == 0 || !(*frame > 0.0f))
        return;
      if (!(*frame >= marker))
        return;
    } else {
      if (!(t < 0.5f))
        return;
    }
  }
  o->context_phase = 1;
  if (o->character_context == g_unk0096056c) {
    if (o->detonator != 0) {
      o->detonator->flags &= 0xfe;
      if (o->detonator->node != 0) {
        GameAntinode_UnregisterAntiNode((void *)world->game_antinode_sys,
                                        (SpinnerAntiNode *)o->detonator->node);
        o->detonator->node = 0;
      }
    }
    return;
  }
  det = Detonator_FindFreeSlot(o);
  if (det != 0) {
    det->type = o->p54->game_character->detonator_type;
    if ((f64)det->type == 2.0)
      Detonator->bombs[det->type].u28 = o->character_id;
    if (Detonator == 0 || det->type >= Detonator->bomb_count)
      return;
    if ((Detonator->bombs[det->type].u08 & 1) != 0 &&
        APICharacterLoaded(Detonator->bombs[det->type].u28) == 0)
      return;
    det->pos = o->launch_origin;
    det->owner = o;
    det->f5c = o->b24c;
    det->flags |= 1;
    det->x_rotation = o->saved_pitch;
    det->y_rotation = o->start_angle + o->movement_angle;
    det->z_rotation = o->saved_roll;
    det->character = 0;
    if ((Detonator->bombs[det->type].u08 & 1) != 0) {
      det->pos.y = o->f21c;
      u16 ang = o->movement_angle;
      det->y_rotation = ang;
      det->character = AddDynamicCreature(
          Detonator->bombs[det->type].u28, &det->pos, ang,
          (char *)Detonator + (det->type << 6) + 0x30, 0, 0, 1, 0, 0, 0, 0, 0);
      if (det->character != 0) {
        det->character->flags1fc |= 0x20000;
        *(u8 *)&det->character->character_context = 0xff;
        det->character->context_timer = 0.0f;
        ResetAnimPacket((ANIMPACKET_s *)&det->character->anim_time,
                        Detonator->bombs[det->type].u2a);
        if ((Detonator->bombs[det->type].u08 & 2) != 0)
          Unk_005d6ac0(world, (Unk5d6ac0Obj *)det);
        det->character->movement_facing_angle = det->y_rotation;
        det->character->movement_angle = det->character->movement_facing_angle;
        det->character->collision_position = det->character->position;
      }
    } else {
      Hint_SetComplete(g_unk00960e68);
    }
    det->pos2.z = 0.0f;
    det->pos2.x = 0.0f;
    det->pos2.y = 0.0775f;
    NuVecRotateZ(&det->pos2, &det->pos2, det->z_rotation);
    NuVecRotateX(&det->pos2, &det->pos2, det->x_rotation);
    NuVecAdd(&det->pos2, &det->pos2, &det->pos);
    det->timer = 0.0f;
    det->node = (Unk5d6000Node *)GameAntinode_RegisterAntiNode(
        (void *)world->game_antinode_sys, &det->pos2, 1.0f, 1.0f, 1.0f, 0, 0,
        0.0f);
    if (det->character != 0)
      *(i64 *)((u8 *)det->node + 0x28) = ~(i32)det->character->object_id;
    det->flags &= 0xeb;
    det->spline = 0;
    if (*(i32 *)&world->current_level == (i32)g_unk009ca80c &&
        det->character != 0 && (det->character->flags1fc & 0x80) != 0)
      det->flags |= 0x10;
    {
      i16 sfx = (u16)Detonator->bombs[det->type].u1e;
      if (sfx >= 0)
        GameAudio_PlaySfx(sfx, &det->pos, 0, 0);
    }
    {
      void (*fn)(void *) =
          (void (*)(void *))Detonator->bombs[det->type].callback;
      if (fn != 0)
        fn(det);
    }
  } else {
    GameAudio_PlaySfx(0x45, 0, 0, 0);
  }
}

i32 FUN_005d75d0(Unk5d75d0Obj *o) {
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  if (o->off != 0 || o->id == -1) {
    return 0;
  }
  Unk5d75d0Elem *items = (Unk5d75d0Elem_s *)world->gizmo_blowups;
  if (items == 0) {
    return 0;
  }
  u32 mask;
  if (o->id == g_unk00960e2c) {
    mask = 2;
  } else if (o->id == g_unk00960e30) {
    mask = 0x202;
  } else {
    return 0;
  }
  i32 i;
  for (i = 0; i < 2; i++) {
    Unk5d75d0Char *p = (Unk5d75d0Char *)Player[i];
    if (p != 0 && (p->flags1fc & 0x80) != 0) {
      i32 has = Unk_005d75d0_Has(p);
      if (o->id == g_unk00960e2c) {
        if (has == 0) {
          break;
        }
      } else if (o->id == g_unk00960e30) {
        if (has != 0) {
          break;
        }
      }
    }
  }
  if (i != 2) {
    for (i32 j = 0; j < world->gizmo_blowup_count; j++) {
      Unk5d75d0Elem *e = &items[j];
      if ((e->mask & mask) == mask && (e->flags & 1) == 0 &&
          (e->flags & 0x4000) != 0 && (e->flags & 0x800000) != 0 &&
          (e->flags & 0x8000) != 0) {
        for (i32 k = 0; k < 2; k++) {
          Unk5d75d0Char *p = (Unk5d75d0Char *)Player[k];
          if (p != 0 && (p->flags1fc & 0x80) != 0 &&
              NuVecDistSqr((nuvec_s *)p->pos, (nuvec_s *)e->pos, 0) < 4.0f) {
            return 1;
          }
        }
      }
    }
  }
  return 0;
}

i32 Unk_005d7750(GameObject_s *owner) {
  if (Detonator != 0) {
    DETONATOR_s *d = Detonator->detonators;
    for (i32 i = 0; i < Detonator->count; i++, d++) {
      if ((d->flags & 1) && (f64)d->type == 2.0 && owner != 0 &&
          d->owner == owner) {
        return 1;
      }
    }
  }
  return 0;
}
