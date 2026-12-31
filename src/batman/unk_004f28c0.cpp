// batman/unk_004f28c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/cheats_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/gameobject1144_unk.h"
#include "../gameapi/gameobject_unk.h"
#include "../gameapi/gamepads_unk.h"
#include "../gameapi/gizflock_unk.h"
#include "../gameapi/gizmoblowup_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "cinfoentry_unk.h"
#include "worldinfo_type_unk.h"
#include <math.h>
#include <string.h>

struct SONARBATS_s {
  nuvec_s pos;          // 0x00
  nuvec_s hit;          // 0x0c
  GIZFLOCK *obj;        // 0x18
  GameObject_s *target; // 0x1c
  f32 f20;              // 0x20
  f32 best_dist;        // 0x24
  f32 f28;              // 0x28
  u16 state;            // 0x2c
  i16 index;            // 0x2e
};

f32 g_unk00944020 = 1.21f;
SONARBATS_s g_unk009cce50[2] = {0};
i32 g_unk009cceb0 = 0;
i32 g_unk009cceb4 = 0;

static f32 NuFabs(f32 f);
static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);

extern CHEAT_s g_unk00936f10[71];
i32 Cheat_IsOn(CHEAT_s *cheat);
struct GameObject_s;
struct GAMEPAD_s;
u16 GamePad_InputAngle(GameObject_s *object, GAMEPAD_s *pad);
u16 TurnRot(u16 current, u16 target, i32 rate, i32 *difference);
u16 SeekRot(u16 current, u16 target, f32 rate);

struct nuhspecial_s;
extern nuvec_s g_unk0095fd38;
GIZFLOCK *FUN_0066b920(WORLDINFO_s *owner, u16 value);
i32 Unk006661b0(WORLDINFO_s *world, nuhspecial_s *special, char *name);

extern "C" f32 NuFsqrt(f32 f);
f32 NuFmin(f32 a, f32 b);
f32 NuFmax(f32 a, f32 b);

// Arc sine in radians (same polynomial as NuASin in nuinline_unk.h, without the
// final angle scale).
static f32 FUN_004f29c0(f32 value);
static f32 FUN_004f2b60(f32 value);

static f32 FUN_004f29c0(f32 value) {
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
extern i32 HIGHGAMEOBJECT;
extern GameObject_s *Obj;
extern "C" i32 NewRayCastScaleYMask(nuvec_s *position, nuvec_s *movement,
                                    f32 radius, f32 scale_y, i32 scan_flags,
                                    u32 terrain_mask);

__declspec(noinline) static f32 FUN_004f2b60(f32 value) {
  f32 r = (f32)((f64)1.5707964f - FUN_004f29c0(value));
  return r;
}

static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

void FUN_004f2bc0(WORLDINFO_s *world) {
  if (0) {
    // Something in this object calls these and the call is optimised out: the
    // original has a copy of each. Which function it is isn't known.
    NuCosApprox(0);
    FUN_004f2b60(0);
  }
  for (i32 i = 0; i < 2; i++) {
    GIZFLOCK *o = FUN_0066b920(world, 10);
    g_unk009cce50[i].obj = o;
    if (o == 0)
      continue;
    g_unk009cce50[i].state = 0;
    g_unk009cce50[i].f20 = 0.0f;
    g_unk009cce50[i].target = 0;
    o->spawn_timer = 0.0f;
    o->crowd_count = o->creature_count;
    o->state_flags &= 0xfff0;
    o->area_radius = 0.8f;
    o->area_size.z = 0.8f;
    o->trigger_type = 1;
    o->area_size.y = 0.8f;
    o->flags = 0x1a007;
    o->area_size.x = 0.8f;
    o->spawned_count = 0;
    o->finished_count = 0;
    o->center_pull = 0.1f;
    o->point_count = 0;
    o->points = 0;
    o->turn_rate = 1.0f;
    o->spline.spline = 0;
    o->turn_max = 1.0f;
    o->spline.lengths = 0;
    o->climb_rate = 1.0f;
    o->climb_max = 1.0f;
    o->cohesion = 0.01f;
    o->cohesion_radius = 0.01f;
    o->away_radius = 0.0f;
    o->alignment = 0.001f;
    o->alignment_radius = 0.01f;
    o->max_speed = 3.0f;
    o->slow_factor = 0.5f;
    o->scared_factor = 1.5f;
    o->look_time = 0.5f;
    o->radius = 0.1f;
    o->spline_speed = 1.0f;
    o->trigger_radius = 1.0f;
    o->trigger_size = g_unk0095fd38;
    o->f18c = 2.0f;
    o->f188 = 0.0f;
    memset(&o->special, 0, sizeof(o->special));
    Unk006661b0(world, &o->special, "Bat_Special");
    o->anim_speed = 20.0f;
  }
}

extern nuvec_s v001;
f32 NuRandFloat(void);
static f32 FUN_004f29c0(f32 x);

static void FUN_004f2da0(GameObject_s *target) {
  if (target == 0)
    return;
  i32 k;
  for (k = 0; k < 2; k++) {
    if (g_unk009cce50[k].obj == 0)
      return;
    if (g_unk009cce50[k].target == 0)
      break;
    if (g_unk009cce50[k].target == target &&
        (g_unk009cce50[k].obj->state_flags & 2) != 0)
      return;
  }
  if (k != 2) {
    g_unk009cce50[k].f20 = 0.0f;
    g_unk009cce50[k].target = target;
    GIZFLOCK *o = g_unk009cce50[k].obj;
    g_unk009cce50[k].f28 = 2.0f;
    g_unk009cce50[k].state = 1;
    g_unk009cce50[k].index = 0;
    g_unk009cce50[k].best_dist = 1e9f;
    g_unk009cce50[k].pos = GameCam->position;
    g_unk009cce50[k].pos.y += (f64)0.1f;
    g_unk009cce50[k].pos.x += NuRandFloat() * 2.0f - 1.0f;
    o->center = g_unk009cce50[k].pos;
    o->slow_factor = 0.1f;
    o->scared_factor = 0.5f;
    for (i32 j = 0; j < o->creature_count; j++) {
      o->creatures[j].pos = g_unk009cce50[k].pos;
      nuvec_s r;
      r.x = NuRandFloat() * 2.0f - 1.0f;
      r.y = NuRandFloat() * 2.0f - 1.0f;
      r.z = NuRandFloat() * 2.0f - 1.0f;
      f32 dot = NuVecDot(&r, &v001);
      f32 ang = (f64)1.5707964f - FUN_004f29c0(dot);
      o->creatures[j].angle = ang;
      if (r.x < 0.0f) {
        o->creatures[j].angle = (f64)6.2831855f - o->creatures[j].angle;
      }
      o->creatures[j].dir = r;
      o->creatures[j].speed = o->max_speed;
      o->creatures[j].turn = 0.0f;
      o->creatures[j].climb = 0.0f;
      o->creatures[j].rest_timer = 0.0f;
      o->creatures[j].flags = 0;
      o->creatures[j].dist2 = 0.0f;
    }
  }
}

static void FUN_004f3070(u32 index) {
  if (index < 2) {
    GIZFLOCK *o = g_unk009cce50[index].obj;
    if (o != 0 && g_unk009cce50[index].target != 0) {
      g_unk009cce50[index].state = 2;
      o->state_flags = (o->state_flags & 0xfff7) | 7;
      o->position = g_unk009cce50[index].hit;
      o->position.y = o->area_radius + o->position.y;
      o->center = g_unk009cce50[index].pos;
    }
  }
}

static i32 FUN_004f3110(u32 index) {
  if (index >= 2) {
    g_unk009cce50[index].state = 0;
    return -1;
  }
  i32 i = g_unk009cce50[index].index;
  if (i < HIGHGAMEOBJECT) {
    do {
      if ((Obj[i].flags1fc & 0x1000) != 0 && Obj[i].b257 == 0 &&
          Obj[i].b254 != 0 && (u8)Obj[i].b24c == 0xff &&
          (Obj[i].b1f8 & 1) != 0) {
        f32 d =
            NuVecDistSqr(&Obj[i].collision_position,
                         &g_unk009cce50[index].target->collision_position, 0);
        if (d < g_unk009cce50[index].best_dist) {
          nuvec_s dir;
          NuVecSub(&dir, &Obj[i].collision_position, &g_unk009cce50[index].pos);
          if (NewRayCastScaleYMask(&g_unk009cce50[index].pos, &dir, 0.0f, 1.0f,
                                   0, 0) == 0) {
            g_unk009cce50[index].best_dist = d;
            g_unk009cce50[index].hit = Obj[i].position;
            g_unk009cce50[index].index++;
            if (g_unk009cce50[index].index >= HIGHGAMEOBJECT) {
              goto finish;
            }
            break;
          }
        }
      }
      i++;

    } while (i < HIGHGAMEOBJECT);
  }
  if (i != HIGHGAMEOBJECT) {
    return 0;
  }
finish:
  if (g_unk009cce50[index].best_dist == 1e9) {
    g_unk009cce50[index].hit = g_unk009cce50[index].target->position;
  }
  FUN_004f3070(index);
  return 1;
}

struct GameObject_s;
extern f32 FRAMETIME;
f32 g_unk00944024 = 0.25f;
extern const f32 BlowupDetectRange = 1.7f;
void SeekVec(nuvec_s *result, nuvec_s *current, nuvec_s *target, f32 rate);
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage,
              i32 flags, i32 probe, i32 context);

#define S g_unk009cce50[index]

static void FUN_004f3370(u32 index) {
  if (index >= 2) {
    return;
  }
  if (S.obj == 0 || S.target == 0 || ((S.obj->state_flags >> 1) & 1) == 0) {
    return;
  }
  f32 t = S.f20 + FRAMETIME;
  S.f20 = t;
  if (S.state == 2) {
    if (S.target->character_context != 0x54) {
      S.state = 3;
      S.f20 = 0.0f;
      S.obj->position = GameCam->position;
      S.obj->position.y = (f32)(S.obj->position.y + 1.0);
      GIZFLOCK *p = S.obj;
      p->position.x = NuRandFloat() * 2.0f - 1.0 + p->position.x;
      return;
    }
    S.f28 -= FRAMETIME;
    GameObject_s *found = 0;
    i32 i = 0;
    f32 best = 1e9f;
    if (HIGHGAMEOBJECT > 0) {
      do {
        GameObject_s *o = &Obj[i];
        if ((o->flags1fc & 0x1000) != 0 && o->b257 == 0 && o->b254 != 0 &&
            (u8)o->b24c == 0xff && (o->b1f8 & 1) != 0 &&
            (o->flags140c & 0x80000000) == 0) {
          f32 d = NuVecDistSqr(&S.obj->center, &o->collision_position, 0);
          if (d < best) {
            if (d < g_unk00944024 && S.f28 > 0.0f) {
              goto none;
            }
            if ((u8)Obj[i].character_context != 0x5a) {
              best = d;
              found = &Obj[i];
            }
          }
        }
        i++;
      } while (i < HIGHGAMEOBJECT);
    }
    if (found != 0) {
      S.obj->position = found->position;
      GIZFLOCK *p = S.obj;
      p->position.y = p->area_radius + p->position.y;
      if (S.f28 < 0.0f) {
        S.f28 = 1.0f;
        if (ObjHitObj(S.target, found, 0, 0x40000, 0, 1) != 0) {
          GameObject_s *tg = S.target;
          i32 a = NuAtan2D(tg->position.x - found->position.x,
                           tg->position.z - found->position.z);
          found->movement_angle = a;
          found->facing_angle = a;
          found->movement_facing_angle = a;
        }
      }
      goto seek;
    }
  none:
    if (best == 1e9) {
      S.obj->position = S.target->position;
      GIZFLOCK *p = S.obj;
      p->position.y = p->area_radius + p->position.y;
    }
    goto seek;
  }
  if (S.state == 3) {
    if (S.target->character_context == 0x54) {
      S.state = 2;
      S.f28 = 2.0f;
      return;
    }
    if (t > 2.0f) {
      S.state = 0;
      S.target = 0;
      S.obj->state_flags &= 0xfffd;
      S.obj->state_flags &= 0xfffe;
      S.obj->state_flags |= 8;
      return;
    }
  }
seek:
  SeekVec(&S.obj->center, &S.obj->center, &S.obj->position, 1.0f);
}
#undef S

struct ANIMPACKET_s;
struct GIZMOBLOWUP_s;
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 a, i32 b);
i32 RotDiff(u16 current, u16 target);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
i32 qrand(void);
i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type,
                      i32 damage, GameObject_s *object, i32 flags);
struct nupad_s;
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 arg);
void Hint_SetComplete(i32 id);
i32 ObjLandReady(GameObject_s *obj);
extern u32 g_unk0095f730;
extern i32 g_unk00960e1c;
extern u16 g_unk00961b10;
extern i16 g_unk00961b14;
struct CHARCONTEXTINFO_s;
extern CHARCONTEXTINFO_s *CInfo;

void FUN_004f37e0(WORLDINFO_s *w, GameObject_s *o2) {
  GameObject_s *obj = o2;
  WORLDINFO_s *world = w;
  GIZMOBLOWUP_s *list2[0x100];
  GameObject_s *list[0x40];
  nuvec_s dir, tmp, lo, hi;
  f32 dot;
  f32 t;
  i32 i, n, k;
  GameObject_s *o;
  GIZMOBLOWUP_s *g;
  if (((u8)obj->character_context) == 0x54) {
    obj->context_animation = ((u16)obj->s9d2);
    if (obj->action_movement_state == 1 &&
        ((i32 *)obj->p50->animations)[378] != 0) {
      t = (f32)RotDiff(obj->previous_movement_angle, obj->movement_angle) /
          FRAMETIME;
      t = (f32)fabs(t);
      if (t > 8192.0f)
        obj->context_animation = 0x17a;
    }
    {
      i32 id = obj->context_animation;
      if (*(i32 *)(((char *)obj->p50->animations) + id * 4) != 0 &&
          AnimPlaying((ANIMPACKET_s *)&obj->anim_time, id, 1, 0) == 0)
        goto done;
    }
    GameAudio_PlaySfx(0x9d, &obj->collision_position, 0, 0);
    t = FRAMETIME;
    obj->context_timer = t + obj->context_timer;
    if (obj->context_duration < 0.2f &&
        (obj->p112c->buttons_held & g_unk0095f730))
      obj->context_duration = 0.2f;
    obj->context_duration -= FRAMETIME;
    if (obj->context_duration <= 0.0f) {
      *(u8 *)&obj->character_context = 0xff;
      goto done;
    }
    if (obj->f988 > 0.0f && obj->context_timer > obj->f988) {
      *(u8 *)&obj->character_context = 0xff;
      goto done;
    }
    if (!(obj->context_timer >= 0.5f))
      goto done;
    NuVecRotateY(&dir, &v001, obj->movement_angle);
    if (Cheat_IsOn(&g_unk00936f10[CHEAT_SONARDISABLE])) {
      lo.x = obj->collision_position.x - 1.1f;
      lo.y = obj->collision_position.y - 1.1f;
      lo.z = obj->collision_position.z - 1.1f;
      hi.x = obj->collision_position.x + 1.1f;
      hi.y = obj->collision_position.y + 1.1f;
      hi.z = obj->collision_position.z + 1.1f;
      n = 0;
      o = Obj;
      for (i = 0; i < HIGHGAMEOBJECT; i++, o++) {
        if (!(o->flags1fc & 1) || !(o->flags1fc & 0x1000))
          continue;
        if (o->b257 != 0 || (o->flags140c & 0x80000000) ||
            ((u8)o->b24c) != 0xff || o->p1158 != 0 || o->ground_flags == 0)
          continue;
        if (((CInfoEntry *)CInfo)[(i8)((u8)o->character_context)].flags &
            0x432008000ULL)
          continue;
        if (o->collision_position.x < lo.x || o->collision_position.x > hi.x ||
            o->collision_position.z < lo.z || o->collision_position.z > hi.z ||
            o->collision_position.y < lo.y || o->collision_position.y > hi.y)
          continue;
        if (g_unk009cceb0 != 0 &&
            Cheat_IsOn(&g_unk00936f10[CHEAT_SONAR360]) == 0) {
          if (NuVecDistSqr(&o->collision_position, &obj->collision_position,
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
        if (ObjHitObj(obj, o, 0, 0x40000, 0, 1) != 0) {
          i32 a = NuAtan2D(obj->position.x - o->position.x,
                           obj->position.z - o->position.z);
          o->movement_angle = a;
          o->facing_angle = a;
          o->movement_facing_angle = a;
        }
      }
    }
    g = world->gizmo_blowups;
    if (g != 0) {
      lo.x = obj->collision_position.x - 1.7f;
      lo.y = obj->collision_position.y - 1.7f;
      lo.z = obj->collision_position.z - 1.7f;
      hi.x = obj->collision_position.x + 1.7f;
      hi.y = obj->collision_position.y + 1.7f;
      hi.z = obj->collision_position.z + 1.7f;
      n = 0;
      for (i = 0; i < world->gizmo_blowup_count; i++, g++) {
        u32 fl = g->flags;
        if ((fl & 1) || !(fl & 0x800000) || !(fl & 0x4000) ||
            !(g->draw_flags & 0x40))
          continue;
        if (g->mid_position.x < lo.x || g->mid_position.x > hi.x ||
            g->mid_position.z < lo.z || g->mid_position.z > hi.z ||
            g->mid_position.y < lo.y || g->mid_position.y > hi.y)
          continue;
        if (g_unk009cceb0 != 0 &&
            Cheat_IsOn(&g_unk00936f10[CHEAT_SONAR360]) == 0) {
          if (NuVecDistSqr(&g->initial_position, &obj->collision_position,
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
        GIZMOBLOWUP_s *blowup = list2[qrand() / (0xffff / n + 1)];
        GizmoBlowupBlowup(blowup, 1, 6, 1, 0, 1);
        NewBuzzFrames((nupad_s *)obj->p112c->bound_pad, 2, 0);
        if (obj->b1fc & 0x80)
          Hint_SetComplete(g_unk00960e1c);
      }
    }
  } else if (obj->ground_flags != 0 && ObjLandReady(obj) != 0 &&
             (obj->p112c->buttons_pressed & g_unk0095f730)) {
    obj->character_context = 0x54;
    if (Cheat_IsOn(&g_unk00936f10[CHEAT_SONAR360]) && g_unk00961b14 != -1 &&
        *(i32 *)(((char *)obj->p50->animations) + g_unk00961b14 * 4) != 0) {
      obj->context_animation = g_unk00961b14;
      obj->action_movement_state = 2;
    } else {
      obj->context_animation = g_unk00961b10;
      obj->action_movement_state = 1;
    }
    obj->s9d2 = ((u16)obj->context_animation);
    obj->context_timer = 0.0f;
    obj->context_duration = 0.3f;
    if (obj->p54->game_character->flags148 & 0x800000)
      obj->f988 = 4.8f;
    else
      obj->f988 = 0.0f;
    if (Cheat_IsOn(&g_unk00936f10[CHEAT_SONARBATS]))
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

extern GameObject_s *Player[8];
extern i32 g_unk009604c0;
extern i32 g_unk00ac7394;

i32 FUN_004f41e0(void) {
  if (g_unk00ac7394 == 0) {
    return 0;
  }
  for (i32 i = 0; i < 8; i++) {
    GameObject_s *obj = Player[i];
    if (obj != NULL && (obj->b1fc & 0x80) && obj->p1158 == 0 &&
        (g_unk009604c0 == -1 || obj->character_context != g_unk009604c0)) {
      if (obj->p54->game_character->flags148 & 0x800000) {
        return 1;
      }
      SUIT_s *part = obj->p1144;
      if (part != NULL && (part->b14 & 8)) {
        return 1;
      }
    }
  }
  return 0;
}

i32 FUN_004f4280(GameObject_s *obj) {
  if (g_unk009cceb4 != 0 && Cheat_IsOn(&g_unk00936f10[CHEAT_SONAR360]) == 0) {
    GAMEPAD_s *pad = obj->p112c;
    if (pad->input_magnitude > 0.0f)
      obj->movement_facing_angle = GamePad_InputAngle(obj, pad);
  }
  obj->facing_angle =
      TurnRot(obj->facing_angle, obj->movement_facing_angle, 0x8000, 0);
  obj->movement_angle = SeekRot(obj->movement_angle, obj->facing_angle, 10.0f);
  obj->movement_facing_angle = obj->facing_angle;
  return 1;
}

void Unk_004f4330(char *unused) {}
