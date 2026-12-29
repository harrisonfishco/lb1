// gameapi/unk_005e23d0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/numem.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "climb_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gameobject1144_unk.h"
#include "gameobject_unk.h"
#include "gamepads_unk.h"
#include "splinepos_unk.h"
#include "timer_unk.h"
#include <stddef.h>
#include <stdlib.h>

// FUNCTION: LEGOBATMAN 0x005e2300
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x005e2320
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005e23c0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005e23d0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// GLOBAL: LEGOBATMAN 0x00961714
f32 g_unk00961714 = 2.0f;
// GLOBAL: LEGOBATMAN 0x00961718
i32 g_unk00961718 = 1;
// GLOBAL: LEGOBATMAN 0x0096171c
f32 g_unk0096171c = 0.02f;
// GLOBAL: LEGOBATMAN 0x00961720
f32 g_unk00961720 = 0.1f;
// GLOBAL: LEGOBATMAN 0x00961724
f32 g_unk00961724 = 2.0f;
// GLOBAL: LEGOBATMAN 0x00961728
f32 g_unk00961728 = 1.0f;
// GLOBAL: LEGOBATMAN 0x0096172c
f32 g_unk0096172c = 0.4f;
// GLOBAL: LEGOBATMAN 0x00961730
i32 g_unk00961730 = 8;
// GLOBAL: LEGOBATMAN 0x00ac74f4
i32 (*ClimbCheckFn)(char *) = 0;
// GLOBAL: LEGOBATMAN 0x00ac74f8
f32 g_unk00ac74f8 = 0.0f;

struct AIPATH_s;

struct AIPATHCNX_s;

void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

struct ClimbInfo_s {
  u8 pad0[0x28];
  f32 f28;
};

struct ClimbObj_s {
  u8 pad0[0x9d0];
  i16 s9d0;
  u8 pad9d2[0x112c - 0x9d2];
  ClimbInfo_s *info; // 0x112c
};

// GLOBAL: LEGOBATMAN 0x009618a4
extern i16 ClimbDefault;
// GLOBAL: LEGOBATMAN 0x009618a8
extern i16 ClimbAlt;
// GLOBAL: LEGOBATMAN 0x009619a4
extern i16 ClimbOverride;

struct LedgeObj_s {
  char pad0[0x5c];
  nuvec_s position; // 0x5c
  char pad68[0x80 - 0x68];
  nuvec_s collision_position; // 0x80
  char pad8c[0x194 - 0x8c];
  f32 upper_y; // 0x194
  char pad198[0x1dc - 0x198];
  f32 radius; // 0x1dc
  char pad1e0[0x224 - 0x1e0];
  f32 roof_height; // 0x224
  char pad228[0x8a8 - 0x228];
  nuvec_s contact_position; // 0x8a8
  nuvec_s contact_normal;   // 0x8b4
  signed char surface;      // 0x8c0
  char pad8c1[0x15c0 - 0x8c1];
  u8 contact_count; // 0x15c0
};

i32 RotDiff(u16 current, u16 target);
f32 GameShadow(struct GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 flags);
struct ClimbType_s;
// GLOBAL: LEGOBATMAN 0x009623b8
extern struct TERRSURFACE_s SurfaceTypes[32];
// GLOBAL: LEGOBATMAN 0x009f7a44
extern "C" NUVEC ShadNorm;
// GLOBAL: LEGOBATMAN 0x009ca98c
extern f32 g_unk009ca98c;

// FUNCTION: LEGOBATMAN 0x005e23f0
static i32 LedgeTerrain_Attach(LedgeObj_s *object, u16 facing,
                               nuvec_s *position, u16 *wall_angle) {
  if (object->contact_count == 0)
    return 0;
  if (object->surface >= 0 && object->surface < 32 &&
      (((u32(*)[7])ClimbTypes)[object->surface][0] & 0x581) != 0)
    return 0;
  if (object->contact_position.y <= object->collision_position.y - (f64)0.05f)
    return 0;
  if (NuFabs(object->contact_normal.y) > NuSinApprox(0x6000))
    return 0;
  *wall_angle = NuAtan2D(object->contact_normal.x, object->contact_normal.z);
  if (abs(RotDiff(facing, *wall_angle)) < 0x4000)
    return 0;
  u16 inward = *wall_angle + 0x8000;
  f32 distance = object->radius + g_unk0096171c;
  position->x = NuSinApprox(inward) * distance + object->position.x;
  position->y = object->upper_y;
  position->z = NuCosApprox(inward) * distance + object->position.z;
  f32 height = GameShadow(0, position, g_unk009ca98c, -1);
  if (height == 2000000.0f || ShadNorm.y < NuSinApprox(0x4aaa))
    return 0;
  f32 difference = position->y - height;
  if (difference > (f64)0.025f || difference < (f64)-0.1f)
    return 0;
  if (object->roof_height != 2000000.0f && height > object->roof_height)
    return 0;
  position->y = height;
  return 1;
}

struct ANIMPACKET_s;

// GLOBAL: LEGOBATMAN 0x00960490
extern i32 g_unk00960490;
// GLOBAL: LEGOBATMAN 0x00960494
extern i32 g_unk00960494;
// GLOBAL: LEGOBATMAN 0x0096049c
extern i32 g_unk0096049c;
// GLOBAL: LEGOBATMAN 0x009618f4
extern i16 g_unk009618f4;
// GLOBAL: LEGOBATMAN 0x009618fc
extern i16 g_unk009618fc;
// GLOBAL: LEGOBATMAN 0x00961900
extern i16 g_unk00961900;
// GLOBAL: LEGOBATMAN 0x00961904
extern i16 g_unk00961904;
// GLOBAL: LEGOBATMAN 0x0095f728
extern u32 g_unk0095f728;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s v000;

void GameObjectSetCanUse(GameObject_s *obj, void *user, u8 a, u8 b, f32 time);
void FUN_005cf760(char *obj, i32 type, i32 sfx);
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                 f32 end_frame, i32 subtract_blend_out);
f32 AnimSpeedZ(struct CHARACTERMODEL_s *model, i32 animation);
u16 GamePad_InputAngle(GameObject_s *object, struct GAMEPAD_s *pad);
f32 PushingTowardsAngle(u16 input_angle, u16 direction);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

// FUNCTION: LEGOBATMAN 0x005e25e0
void FUN_005e25e0(GameObject_s *object) {
  nuvec_s position;
  u16 wall_angle;
  if (g_unk00960490 == -1)
    return;
  GameObject_s *o = (GameObject_s *)object;
  if (o->character_context == g_unk00960490 && !(o->b1fc & 0x80) &&
      o->use_action != 6)
    o->character_context = -1;
  if (o->character_context == g_unk00960490) {
    f32 travelled;
    u16 input;
    u16 sideways;
    f32 push;
    f32 threshold;
    f32 speed;
    nuvec_s offset;
    if (o->b1fc & 0x80)
      GameObjectSetCanUse(object, 0, 6, 0, 1.0f);
    if (o->p112c->buttons_pressed & g_unk0095f728) {
      FUN_005cf760((char *)o, 0, -1);
      o->flags1310 |= 0x8000;
      f32 ledge_height = o->external_force.y;
      f32 start_height = o->jump_start_height;
      f32 height = ledge_height + (f64)0.1f - start_height;
      if (height > 0.0f)
        o->velocity.y = NuFsqrt(o->p54->p24->gravity * -2.0 * height);
      return;
    }
    if (o->ground_flags & 2) {
      o->character_context = -1;
      return;
    }
    if (o->context_phase != 0 || o->context_animation != g_unk009618f4 ||
        AnimPlaying((ANIMPACKET_s *)o->anim_packet, o->context_animation, 1,
                    0) != 0)
      o->context_timer += FRAMETIME;
    if (o->context_phase == 0 && o->context_timer >= o->f988)
      o->context_phase = 1;
    if (LedgeTerrain_Attach((LedgeObj_s *)o, o->movement_facing_angle,
                            &position, &wall_angle) != 0) {
      o->movement_facing_angle = wall_angle + 0x8000;
      f32 x = o->external_force.x;
      f32 z = o->external_force.z;
      o->launch_origin = position;
      o->external_force.x = o->position.x;
      o->external_force.y = position.y;
      o->external_force.z = o->position.z;
      o->context_duration = 0.25f;
      x = o->external_force.x - x;
      z = o->external_force.z - z;
      travelled = NuFsqrt(x * x + z * z);
    } else {
      o->context_duration -= FRAMETIME;
      if (o->context_duration <= 0.0f) {
        o->character_context = -1;
        return;
      }
      travelled = 0.0f;
    }
    if (o->context_phase == 0)
      return;
    if (o->p112c->input_magnitude > 0.0f) {
      input = GamePad_InputAngle(object, (struct GAMEPAD_s *)o->p112c);
      sideways = o->movement_facing_angle + 0x4000;
      push = PushingTowardsAngle(input, sideways);
      threshold = NuSinApprox(0x6aaa);
      if (push > threshold) {
        if (g_unk00961904 != -1 && o->p50->animations[g_unk00961904] != 0) {
          o->context_animation = g_unk00961904;
          speed = NuFabs(AnimSpeedZ((struct CHARACTERMODEL_s *)o->p50,
                                    o->context_animation));
        } else {
          if (g_unk00961718 != 0)
            return;
          speed = 0.5f;
        }
      } else if (push < -threshold) {
        if (g_unk00961900 != -1 && o->p50->animations[g_unk00961900] != 0) {
          o->context_animation = g_unk00961900;
          speed = -NuFabs(AnimSpeedZ((struct CHARACTERMODEL_s *)o->p50,
                                     o->context_animation));
        } else {
          if (g_unk00961718 != 0)
            return;
          speed = -0.5f;
        }
      } else {
        o->context_animation = g_unk009618fc;
        speed = 0.0f;
      }
      if (speed == 0.0f)
        return;
      if (g_unk00961718 != 0 && AnimPlaying((ANIMPACKET_s *)o->anim_packet,
                                            o->context_animation, 1, 0) == 0)
        return;
      if (speed < 0.0f)
        travelled = -travelled;
      offset.x = NuSinApprox(sideways) * (FRAMETIME * speed + travelled);
      offset.y = 0.0f;
      offset.z = NuCosApprox(sideways) * (FRAMETIME * speed + travelled);
      NuVecAdd(&o->external_force, &o->external_force, &offset);
      NuVecAdd(&o->launch_origin, &o->launch_origin, &offset);
    } else {
      o->context_animation = g_unk009618fc;
    }
    return;
  }
  if (o->ground_flags != 0 || !(o->velocity.y <= 0.0f))
    return;
  if (g_unk00961718 != 0 &&
      (g_unk009618fc == -1 || o->p50->animations[g_unk009618fc] == 0))
    return;
  if (o->character_context != -1 &&
      !(g_unk00960494 != -1 && o->character_context == g_unk00960494) &&
      !(g_unk0096049c != -1 && o->character_context == g_unk0096049c &&
        o->context_timer >= (f64)0.1f))
    return;
  if (!(o->b1fc & 0x80) && o->use_action != 6)
    return;
  if (!(o->p112c->input_magnitude > 0.0f))
    return;
  if (LedgeTerrain_Attach(
          (LedgeObj_s *)o,
          GamePad_InputAngle(object, (struct GAMEPAD_s *)o->p112c), &position,
          &wall_angle) == 0)
    return;
  o->character_context = g_unk00960490;
  o->velocity = v000;
  o->context_timer = 0.0f;
  o->context_phase = 0;
  if (g_unk009618f4 != -1 && o->p50->animations[g_unk009618f4] != 0) {
    o->context_animation = g_unk009618f4;
    o->f988 =
        AnimDuration(o->character_id, o->context_animation, 0.0f, 0.0f, 1);
  } else {
    o->context_animation = g_unk009618fc;
    o->f988 = 0.1f;
    ResetAnimPacket((ANIMPACKET_s *)o->anim_packet, o->context_animation);
  }
  o->external_force.x = o->position.x;
  o->external_force.y = position.y;
  o->external_force.z = o->position.z;
  o->movement_facing_angle = wall_angle + 0x8000;
  o->launch_origin = position;
  o->context_duration = 0.25f;
}

struct Unk005e2c60Obj {
  char pad0[0x5a];
  u16 angle;
  char pad5c[0x190 - 0x5c];
  f32 f190, f194, f198;
  char pad19c[0x94c - 0x19c];
  f32 f94c, f950, f954;
  char pad958[0x1440 - 0x958];
  f32 f1440, f1444, f1448;
};

// FUNCTION: LEGOBATMAN 0x005e2c60
i32 FUN_005e2c60(Unk005e2c60Obj *o) {
  o->f1440 = (NuSinApprox(o->angle) * g_unk0096171c + o->f94c - o->f190) * 10.0;
  o->f1448 = (NuCosApprox(o->angle) * g_unk0096171c + o->f954 - o->f198) * 10.0;
  o->f1444 = (o->f950 - o->f194) * 10.0;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005e2ce0
i32 ClimbType_Allowed(void *obj, u32 type) {
  if (type <= 0x1f && (ClimbTypes[type].flags & 0x10000)) {
    if (type == 5) {
      if ((*(i32(*(*))(void *obj)) & ClimbCheckFn) == NULL)
        return 0;
      if ((*(i32(*(*))(void *obj)) & ClimbCheckFn)(obj) == 0)
        return 0;
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005e2d30
void ClimbObj_SelectAnim(ClimbObj_s *obj) {
  i16 v;
  obj->s9d0 = ClimbDefault;
  if (obj->info->f28 > 0.0f) {
    v = ClimbOverride;
    if (v == -1) {
      v = ClimbAlt;
      if (v == -1)
        return;
    }
    obj->s9d0 = v;
  }
}

void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

u16 SeekRot(u16 current, u16 target, f32 rate);

struct RotSeekView {
  char pad0[0x244];
  u16 r244;
  u16 r246;
  u16 r248;
  char pad24a[0x9c8 - 0x24a];
  u16 f9c8;
  char pad9ca[0x15c2 - 0x9ca];
  u8 b15c2;
};

// FUNCTION: LEGOBATMAN 0x005e2d80
void SeekRotToFacing(RotSeekView *o) {
  o->b15c2 = 0;
  o->r244 = SeekRot(o->r244, 0xc000 - o->f9c8, 6.0f);
  o->r248 = SeekRot(o->r248, 0, 10.0f);
}

extern f32 FRAMETIME;
extern i32 g_unk00966648;
void AddVariableShotDebrisEffectTimed1(i32 effect, NUVEC *position, i32 count,
                                       f32 time, i16 z_rotation, i16 y_rotation,
                                       NUMTX *particle_orientation);

struct Unk5e2de0Inner {
  char pad0[0x174];
  u32 mask;
};
struct Unk5e2de0Mid {
  char pad0[0x24];
  Unk5e2de0Inner *inner;
};
struct Unk5e2de0P138 {
  char pad0[8];
  i32 *effects;
};
struct Unk5e2de0A {
  char pad0[0x138];
  Unk5e2de0P138 *p138;
};
struct Unk5e2de0B {
  char pad0[0x50];
  i32 *flags;
  Unk5e2de0Mid *mid;
  char pad58[0xbc8 - 0x58];
  f32 pos[20][16];
};

// FUNCTION: LEGOBATMAN 0x005e2de0
void FUN_005e2de0(Unk5e2de0A *a, Unk5e2de0B *b, f32 rate) {
  f32 t = FRAMETIME / (f64)(1.0f / 60.0f);
  if (NuRandFloat() < t * rate) {
    for (i32 i = 0; i < 20; i++) {
      if ((b->mid->inner->mask & (1 << i)) && b->flags[i + 5] != 0) {
        AddVariableShotDebrisEffectTimed1(a->p138->effects[g_unk00966648 * 5],
                                          (nuvec_s *)b->pos[i], 0x5f, FRAMETIME,
                                          0, 0, 0);
      }
    }
  }
}

extern u32 g_unk009623b4;
extern "C" i32 NewRayCastScaleYMask(nuvec_s *a, nuvec_s *b, f32 x, f32 y, i32 z,
                                    u32 mask);
extern "C" i32 NewRayCastGetImpactTerrainType(void);

struct Unk5e2e90Ent {
  void *spline; // 0x00
  u32 p4;
  u32 sp[3]; // 0x08 nuhspecial_s
  i16 id;    // 0x14
  i16 p16;
};
struct Unk5e2e90World {
  char pad0[0x138];
  Unk5e2de0P138 *p138; // 0x138
  char pad13c[0x481c - 0x13c];
  Unk5e2e90Ent *ents; // 0x481c
  i32 count;          // 0x4820
};

struct nuhspecial_s;
i32 NuSpecialExistsFn(nuhspecial_s *sp);
i32 NuSpecialGetVisibilityFn(nuhspecial_s *sp);
f32 SplineLength(nugspline_s *spline, i32 closed);
void InitSplinePosition(SPLINEPOS_s *pos, struct nugspline_s *spline, f32 d,
                        i32 a);
void MoveSplinePosition(SPLINEPOS_s *pos, f32 d);
f32 NuVecMag(nuvec_s *v);
extern i32 g_unk0096664c;
// GLOBAL: LEGOBATMAN 0x00ad1fdc
extern i32 g_unk00ad1fdc;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;

// FUNCTION: LEGOBATMAN 0x005e2e90
void FUN_005e2e90(Unk5e2e90World *w) {
  f32 rate = FRAMETIME / (f64)(1.0f / 60.0f);
  i32 i;
  for (i = 0; i < w->count; i++) {
    if (w->ents[i].id == g_unk00ad1fdc &&
        NuSpecialExistsFn((nuhspecial_s *)w->ents[i].sp) != 0 &&
        NuSpecialGetVisibilityFn((nuhspecial_s *)w->ents[i].sp) != 0 &&
        !(NuRandFloat() > rate * (f64)0.1f)) {
      f32 len = SplineLength((nugspline_s *)w->ents[i].spline, 0);
      SPLINEPOS_s pos;
      nuvec_s dir, best;
      f32 bestd;
      i32 a;
      nugspline_s *spline = (nugspline_s *)w->ents[i].spline;
      f32 d;
      pos.spline = spline;
      d = NuRandFloat() * len;
      InitSplinePosition(&pos, spline, 0.0f, 0);
      MoveSplinePosition(&pos, d);
      bestd = 10.0f;
      a = 0;
      do {
        dir.x = NuSinApprox(a / 0x168);
        dir.y = 0.0f;
        dir.z = NuCosApprox(a / 0x168);
        NuVecScale(&dir, &dir, 0.4f);
        if (NewRayCastScaleYMask(&pos.position, &dir, 0.0f, 1.0f, 0,
                                 g_unk009623b4 | g_unk00aca1f0 | 0x5f) != 0 &&
            NewRayCastGetImpactTerrainType() == 5) {
          f32 m = NuVecMag(&dir);
          if (m < bestd) {
            NuVecAdd(&dir, &pos.position, &dir);
            best = dir;
            bestd = m;
          }
        }
        a += 0x2d0000;
      } while (a < 0x1680000);
      if (bestd != 10.0f) {
        AddVariableShotDebrisEffectTimed1(w->p138->effects[g_unk0096664c * 5],
                                          (nuvec_s *)&best, 0x35, FRAMETIME, 0,
                                          0, 0);
      }
    }
  }
}

struct Unk5e3410Ent {
  char pad0[0x4c];
  nuvec_s *pts; // 0x4c
  i32 n;        // 0x50
};
struct Unk5e30f0World {
  char pad0[0x481c];
  Unk5e2e90Ent *ents; // 0x481c
  i32 count;          // 0x4820
  u32 pad4824[(0x53a4 - 0x4824) / 4];
  Unk5e3410Ent *tbl; // 0x53a4
  i32 tblcount;      // 0x53a8
};

// FUNCTION: LEGOBATMAN 0x005e30f0
void FUN_005e30f0(Unk5e30f0World *w, u32 *mem, void **unused) {
  f32 buf[384];
  SPLINEPOS_s pos;
  nuvec_s best;
  i32 i;
  nuvec_s dir;
  f32 bestd;
  i32 n;
  i32 total = 0;
  i32 a;
  f32 *out;
  if (w->tbl == 0) {
    *mem = (*mem + 3) & 0xfffffffc;
    w->tbl = (Unk5e3410Ent *)*mem;
    *mem += 0x2a0;
    memset(w->tbl, 0, 0x2a0);
    w->tblcount = 0;
    for (i = 0; i < w->count; i++) {
      if (w->ents[i].id == g_unk00ad1fdc &&
          NuSpecialExistsFn((nuhspecial_s *)w->ents[i].sp) == 0) {
        i16 *sp = (i16 *)w->ents[i].spline;
        if (sp != 0 && *sp >= 1) {
          n = 0;
          memset(buf, 0, 0x600);
          InitSplinePosition(&pos, (nugspline_s *)w->ents[i].spline, 0.0f, 0);
          if (pos.finished == 0) {
            out = buf;
            do {
              if (total == 0x80)
                break;
              MoveSplinePosition(&pos, 0.15f);
              bestd = 10.0f;
              a = 0;
              do {
                dir.x = NuSinApprox(a / 0x168);
                dir.y = 0.0f;
                dir.z = NuCosApprox(a / 0x168);
                NuVecScale(&dir, &dir, 0.4f);
                if (NewRayCastScaleYMask(&pos.position, &dir, 0.0f, 1.0f, 0,
                                         g_unk009623b4 | g_unk00aca1f0 |
                                             0x5f) != 0 &&
                    NewRayCastGetImpactTerrainType() == 5) {
                  f32 m = NuVecMag(&dir);
                  if (m < bestd) {
                    NuVecAdd(&dir, &pos.position, &dir);
                    best = dir;
                    bestd = m;
                  }
                }
                a += 0x2d0000;
              } while (a < 0x1680000);
              if (bestd != 10.0f) {
                *(nuvec_s *)out = best;
                total++;
                n++;
                out += 3;
              }
            } while (pos.finished == 0);
            if (n != 0) {
              i32 size = n * 0xc;
              *(u32 *)((char *)w->tbl + w->tblcount * 0x54 + 0x4c) = *mem;
              *mem += size;
              NuMemCpy(*(void **)((char *)w->tbl + w->tblcount * 0x54 + 0x4c),
                       buf, size);
              *(i32 *)((char *)w->tbl + w->tblcount * 0x54 + 0x50) = n;
              w->tblcount++;
            }
          }
          if (total == 0x80 || w->tblcount == 8)
            return;
        }
      }
    }
  }
}

f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *tmp);
f32 NuFmax(f32 a, f32 b);
f32 NuFmin(f32 a, f32 b);
void ConstantRumble(GameObject_s *obj, f32 a, f32 b);
extern GameObject_s *Player[8];
// GLOBAL: LEGOBATMAN 0x00acb714
extern i32 CUTSTOPGAME;
// GLOBAL: LEGOBATMAN 0x00960494
extern i32 g_unk00960494;

// FUNCTION: LEGOBATMAN 0x005e3410
void FUN_005e3410(Unk5e30f0World *w) {
  f32 rate = FRAMETIME / (1.0f / 60.0f);
  nuvec_s tmp;
  if (CUTSTOPGAME != 0)
    return;
  FUN_005e2e90((Unk5e2e90World *)w);
  if (w->tblcount == 0)
    return;
  for (i32 i = 0; i < w->tblcount; i++) {
    if (NuRandFloat() < w->tbl[i].n * (1.0f / 128.0f) * 0.8f * rate) {
      i32 k = (i32)(NuRandFloat() * w->tbl[i].n);
      AddVariableShotDebrisEffectTimed1(
          ((Unk5e2e90World *)w)->p138->effects[g_unk0096664c * 5],
          (nuvec_s *)&w->tbl[i].pts[k], 0x35, FRAMETIME, 0, 0, 0);
    }
  }
  for (i32 j = 0; j < 8; j++) {
    if (((char *)Player[j]) != 0 &&
        (*(u8 *)(((char *)Player[j]) + 0x1fc) & 0x80) != 0 &&
        *(i8 *)(((char *)Player[j]) + 0x9db) != g_unk00960494 &&
        (*(i32(*(*))(char *)) & ClimbCheckFn) != 0 &&
        (*(i32(*(*))(char *)) & ClimbCheckFn)((char *)Player[j]) != 0) {
      f32 best = 1000000000.0f;
      for (i32 i = 0; i < w->tblcount; i++) {
        f32 d = NuVecDist(w->tbl[i].pts,
                          (nuvec_s *)(((char *)Player[j]) + 0x80), &tmp);
        if (d < best)
          best = d;
        if (w->tbl[i].n != 1) {
          d = NuVecDist(&w->tbl[i].pts[w->tbl[i].n - 1],
                        (nuvec_s *)(((char *)Player[j]) + 0x80), &tmp);
          if (d < best)
            best = d;
        }
      }
      if (best < g_unk00961724) {
        if (best <= 0.0f)
          best = 0.0001f;
        FUN_005e2de0((Unk5e2de0A *)w, (Unk5e2de0B *)Player[j],
                     NuFmin(0.2f, NuFmax(0.05f / best, 0.001f)));
        if (best < g_unk00961728)
          ConstantRumble((GameObject_s *)Player[j],
                         (1.0f - best / g_unk00961728) * g_unk0096172c, 0.0f);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005e36d0
void SeekRotToBack(RotSeekView *o) {
  o->b15c2 = 0;
  o->r244 = SeekRot(o->r244, 0x8000 - o->f9c8, 6.0f);
  o->r248 = SeekRot(o->r248, 0, 10.0f);
}

// FUNCTION: LEGOBATMAN 0x005e3730
void Unk_AdjustVec_005e3730(char *obj, nuvec_s *vec) {
  NuVecScale(vec, (nuvec_s *)(obj + 0x94c), g_unk00ac74f8);
  NuVecAdd(vec, vec, (nuvec_s *)(obj + 0x958));
  NuVecSub(vec, vec, (nuvec_s *)(obj + 0x5c));
}

// GLOBAL: LEGOBATMAN 0x00ad0c08
extern f32 g_unk00ad0c08;

// FUNCTION: LEGOBATMAN 0x005e3770
void Unk_AdjustVec_005e3770(char *obj, nuvec_s *vec) {
  NuVecScale(vec, (nuvec_s *)(obj + 0x94c), g_unk00ad0c08);
  NuVecAdd(vec, vec, (nuvec_s *)(obj + 0x958));
  NuVecSub(vec, vec, (nuvec_s *)(obj + 0x5c));
}

extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

// FUNCTION: LEGOBATMAN 0x005e37b0
static i32 Climb_RayCheck_005e37b0(char *obj, i32 type) {
  nuvec_s a;
  nuvec_s b;
  a.x = *(f32 *)(obj + 0x5c);
  a.y = *(f32 *)(obj + 0x60) + *(f32 *)(obj + 0x1528) * *(f32 *)(obj + 0xa8);
  a.z = *(f32 *)(obj + 0x64);
  b.y = b.x = 0.0f;
  b.z = (f32)((f64)0.05f + *(f32 *)(obj + 0x1dc));
  NuVecRotateY(&b, &b, *(u16 *)(obj + 0x5a));
  if (NewRayCastScaleYMask(&a, &b, 0.0f, 1.0f, 0,
                           0x5f | (g_unk009623b4 | g_unk00aca1f0)) &&
      NewRayCastGetImpactTerrainType() == type)
    return 1;
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00960574
extern i32 g_unk00960574;
// GLOBAL: LEGOBATMAN 0x0096049c
extern i32 g_unk0096049c;
// GLOBAL: LEGOBATMAN 0x009604a4
extern i32 g_unk009604a4;
// GLOBAL: LEGOBATMAN 0x00960478
extern i32 g_unk00960478;
// GLOBAL: LEGOBATMAN 0x00961910
extern i16 g_unk00961910;
// GLOBAL: LEGOBATMAN 0x00961914
extern i16 g_unk00961914;
// GLOBAL: LEGOBATMAN 0x00961918
extern i16 g_unk00961918;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x00960894
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;
// GLOBAL: LEGOBATMAN 0x0095f728
extern u32 g_unk0095f728;
struct GameObject_s;
struct WORLDINFO_s;
f32 PushingTowardsAngle(u16 input_angle, u16 direction);

i32 RotDiff(u16 current, u16 target);
void FindAnglesXY(nuvec_s *direction, u16 *x_rotation, u16 *y_rotation);
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
void GameObjectSetCanUse(GameObject_s *obj, void *user, u8 a, u8 b, f32 time);
void FUN_005cf760(char *obj, i32 type, i32 sfx);
void FUN_005cf890(char *obj, f32 a, i32 b);
void *FUN_0065f4b0(char *ctx, nuvec_s *pos, f32 *outDist, nuvec_s *outPt,
                   i32 mode, void **outEntry);
i32 ClimbType_Allowed(void *obj, u32 type);

// FUNCTION: LEGOBATMAN 0x005e3850
void FUN_005e3850(GameObject_s *o) {
  i32 ok;
  i32 type;
  u16 ang;
  void *entry = NULL;
  if (g_unk00960494 == -1) {
    return;
  }
  if (o->character_context == g_unk00960494) {
    ok = 1;
    if ((i8)o->b9dd == 5) {
      if (o->b1fc & 0x80) {
        GameObjectSetCanUse((GameObject_s *)o, 0, 0xb, 0, 1.0f);
      } else if (o->use_action != 0xb) {
        o->character_context = -1;
        return;
      }
    }
    if ((i8)o->b9dd != 5) {
      if (!(o->p112c->buttons_pressed & g_unk0095f728)) {
        if (!(o->b1fc & 0x80)) {
          goto read_input;
        }
        ok = Climb_RayCheck_005e37b0((char *)o, (i8)o->b9dd);
        if (ok) {
          goto read_input;
        }
      }
      FUN_005cf760((char *)o, 0, -1);
      if (ok == 0) {
        FUN_005cf890((char *)o,
                     o->collision_max.y - o->collision_min.y + (f64)0.2f, 1);
        o->context_variant_flags |= 0x40000;
      }
      o->flags1310 |= 0x8000;
      o->velocity.x =
          -NuSinApprox(o->movement_facing_angle) * o->p54->p24->run_speed;
      o->velocity.z =
          -NuCosApprox(o->movement_facing_angle) * o->p54->p24->run_speed;
      return;
    }
  read_input:
    ang = GamePad_InputAngle((GameObject_s *)o, (GAMEPAD_s *)o->p112c);
    if (((u8)o->ground_flags & 2) && o->surface == (i8)o->b9dd) {
      o->character_context = -1;
    } else if (((u8)o->ground_flags & 2) && o->surface != (i8)o->b9dd &&
               o->p112c->input_magnitude > 0.0f &&
               PushingTowardsAngle(ang, o->movement_facing_angle) < 0.0f) {
      o->character_context = -1;
    } else {
      if (o->contact_count && o->contact_material[0] == (i8)o->b9dd) {
        o->context_duration = 0.25f;
        o->movement_facing_angle =
            NuAtan2D(o->contact_position.x - o->position.x,
                     o->contact_position.z - o->position.z);
        o->external_force = o->contact_normal;
        o->launch_origin = o->contact_position;
        FindAnglesXY(&o->external_force, &o->saved_pitch, 0);
      } else {
        o->context_duration -= FRAMETIME;
        if (o->context_duration <= 0.0f) {
          o->character_context = -1;
        }
      }
    }
    if (o->character_context != g_unk00960494) {
      return;
    }
    if ((i8)o->b9dd == 5) {
      FUN_005e2de0((Unk5e2de0A *)WorldInfo_CurrentlyActive(), (Unk5e2de0B *)o,
                   g_unk00961720);
      ClimbObj_SelectAnim((ClimbObj_s *)o);
      Unk_AdjustVec_005e3770((char *)o, &o->v964);
      o->flags1310 |= 0x10000;
      if (o->p112c->input_magnitude > 0.0f) {
        if (o->b1fc & 0x80) {
          u16 r = RotDiff(o->movement_facing_angle, ang);
          o->tertiary_lean_angle = SeekRot(o->tertiary_lean_angle, r, 9.0f);
        } else {
          nuvec_s t;
          NuVecSub(&t, &o->movement_position, &o->launch_origin);
          i32 a = NuAtan2D(-o->external_force.x, -o->external_force.z);
          NuVecRotateY(&t, &t, -a);
          u16 r = NuAtan2D(t.x, t.y);
          o->tertiary_lean_angle = SeekRot(o->tertiary_lean_angle, r, 9.0f);
        }
      } else {
        o->position = o->start_position;
      }
      return;
    }
    if (o->p112c->input_magnitude > 0.0f) {
      if (o->p1578 != 0) {
        f32 pa = PushingTowardsAngle(
            GamePad_InputAngle((GameObject_s *)o, (GAMEPAD_s *)o->p112c),
            o->movement_facing_angle);
        f32 s = NuSinApprox(0x6aaa);
        if (pa > s) {
          o->context_animation = g_unk00961914;
        } else if (pa < -s) {
          o->context_animation = g_unk00961918;
        } else {
          o->context_animation = g_unk00961910;
        }
      } else {
        i32 d = abs(RotDiff(
            o->movement_facing_angle,
            GamePad_InputAngle((GameObject_s *)o, (GAMEPAD_s *)o->p112c)));
        if (d <= 0x4000) {
          o->context_animation = g_unk00961914;
        } else {
          o->context_animation = g_unk00961918;
        }
      }
      if (o->p50->animations[o->context_animation] == 0) {
        o->context_animation = g_unk00961910;
      }
      return;
    }
    o->context_animation = g_unk00961910;
    return;
  }
  {
    Unk_GameObject54_24 *c = o->p54->p24;
    i32 cur;
    if (c->b146 & 1) {
      return;
    }
    if ((c->flags13c & 0x80000000) || (c->flags14c & 0x200000)) {
      if (g_unk00961910 == -1) {
        return;
      }
      if (o->p50->animations[(i16)g_unk00961910] == 0) {
        return;
      }
    }
    cur = o->character_context;
    if (o->character_context != -1) {
      if (g_unk009604a4 == -1 || cur != g_unk009604a4) {
        if (g_unk00960574 != -1 && cur == g_unk00960574 &&
            o->water_height != 2000000.0 &&
            o->collision_max.y - (f64)0.05f >= o->water_height) {
          goto try_enter;
        }
        if (g_unk0096049c != -1 && cur == g_unk0096049c) {
          if (o->context_timer >= 1.0f ||
              (o->context_timer >= (f64)0.1f && o->velocity.y <= 0.0f)) {
            goto try_enter;
          }
        }
        if (g_unk00960478 == -1) {
          return;
        }
        if (cur != g_unk00960478) {
          return;
        }
        if (o->context_object != 0) {
          return;
        }
      }
    }
  }
try_enter:
  if (!(o->p112c->input_magnitude > 0.0f)) {
    return;
  }
  if (!o->contact_count) {
    return;
  }
  {
    f32 y = o->contact_normal.y;
    if (!(NuFabs(y) < NuSinApprox(0x6000))) {
      return;
    }
  }
  if (!ClimbType_Allowed(o, o->contact_material[0])) {
    return;
  }
  {
    nuvec_s saved = o->contact_normal;
    type = o->contact_material[0];
    nuvec_s t;
    f32 x;
    f32 z;
    f32 dist;
    u16 newang;
    NuVecRotateY(&t, &v001, o->movement_facing_angle);
    x = o->contact_position.x - o->position.x;
    z = o->contact_position.z - o->position.z;
    if (!(t.x * x + t.z * z > 0.0)) {
      return;
    }
    newang = NuAtan2D(x, z);
    if (!Climb_RayCheck_005e37b0((char *)o, type)) {
      return;
    }
    o->velocity.y = 0.0f;
    o->movement_facing_angle = newang;
    o->character_context = g_unk00960494;
    o->context_duration = 0.25f;
    o->b9dd = type;
    if ((i8)o->b9dd == 5) {
      ClimbObj_SelectAnim((ClimbObj_s *)o);
      Unk_AdjustVec_005e3770((char *)o, &o->v964);
    } else {
      o->context_animation = g_unk00961910;
    }
    o->external_force = saved;
    o->launch_origin = o->contact_position;
    FindAnglesXY(&o->external_force, &o->saved_pitch, 0);
    o->velocity.x = o->velocity.z = 0.0f;
    if (FUN_0065f4b0((char *)WORLD, &o->collision_position, &dist, 0,
                     g_unk00ad1fdc, &entry) &&
        dist < (f64)0.2f) {
      o->p1578 = entry;
    } else {
      o->p1578 = 0;
    }
  }
}

struct Unk5e4790Hit {
  char pad0[8];
  nuvec_s *verts;
};
struct Unk5e4790Obj {
  char pad0[0x50];
  void *model; // 0x50
  char pad54[0x5a - 0x54];
  u16 angle; // 0x5a
  char pad5c[0x80 - 0x5c];
  nuvec_s pos; // 0x80
  char pad8c[0x9d0 - 0x8c];
  i16 anim; // 0x9d0
  char pad9d2[0x9dd - 0x9d2];
  u8 b9dd;
  char pad9de[0x112c - 0x9de];
  ClimbInfo_s *info; // 0x112c
  char pad1130[0x1440 - 0x1130];
  nuvec_s vel; // 0x1440
  char pad144c[0x1578 - 0x144c];
  Unk5e4790Hit **surf; // 0x1578
};
struct Unk5e4790Anims {
  char pad0[0xc];
  i32 *slots;
};

f32 FUN_0065f200(void *surf, nuvec_s *pos, nuvec_s *out, i32 *a, i32 *b, f32 *c,
                 f32 *d, f32 *e);
i32 Cheat_IsOn(CHEAT_s *cheat);
// GLOBAL: LEGOBATMAN 0x00936f10
extern CHEAT_s g_unk00936f10[71];
// GLOBAL: LEGOBATMAN 0x00960b04
extern i32 g_unk00960b04;
// GLOBAL: LEGOBATMAN 0x0096190c
extern i16 g_unk0096190c;
// GLOBAL: LEGOBATMAN 0x0096191c
extern i16 g_unk0096191c;
// GLOBAL: LEGOBATMAN 0x00961920
extern i16 g_unk00961920;

struct Unk5e4080Obj {
  char pad0[0x50];
  void *model; // 0x50
  char pad54[0x5a - 0x54];
  u16 angle; // 0x5a
  char pad5c[0x80 - 0x5c];
  nuvec_s pos; // 0x80
  char pad8c[0x1fc - 0x8c];
  u32 flags; // 0x1fc
  char pad200[0x3a4 - 0x200];
  nuvec_s pos3a4; // 0x3a4
  char pad3b0[0x958 - 0x3b0];
  nuvec_s pos958; // 0x958
  char pad964[0x9d0 - 0x964];
  u16 anim; // 0x9d0
  char pad9d2[0x9db - 0x9d2];
  i8 b9db;
  char pad9dc;
  u8 b9dd;
  char pad9de[0x112c - 0x9de];
  ClimbInfo_s *info; // 0x112c
  char pad1130[0x1440 - 0x1130];
  nuvec_s vel; // 0x1440
  char pad144c[0x1578 - 0x144c];
  Unk5e4790Hit **surf; // 0x1578
};

f32 PushingTowardsAngle(u16 input_angle, u16 direction);
float NuFmod(float a, float b);

// how hard the surface pulls: GOG's is a third of Steam's
#ifdef LB1_GOG
#define UNK005E4080_PULL 1.0f
#else
#define UNK005E4080_PULL 3.0f
#endif

// FUNCTION: LEGOBATMAN 0x005e4080
i32 FUN_005e4080(Unk5e4080Obj *o, u16 input) {
  f32 speed;
  f32 pa;
  nuvec_s hit, d, e, f;
  i32 i0, i1;
  nuvec_s *from;
  u32 bit7;
  nuvec_s *verts;

  NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f);
  if (o->anim != 0xffff &&
      (o->anim == (u16)g_unk00961914 || o->anim == (u16)g_unk00961918 ||
       o->anim == (u16)g_unk0096191c || o->anim == (u16)g_unk00961920 ||
       o->anim == (u16)ClimbOverride) &&
      ((Unk5e4790Anims *)o->model)->slots[(i16)o->anim] != 0 &&
      (speed = AnimSpeedZ((struct CHARACTERMODEL_s *)o->model, (i16)o->anim),
       speed = NuFabs(speed), speed != 0.0f)) {
    if (Cheat_IsOn(&g_unk00936f10[g_unk00960b04]) && o->b9dd == 5)
      speed = g_unk00961714 * speed;
  } else {
    speed = 0.5f;
  }
  bit7 = (o->flags >> 7) & 1;
  if (bit7 == 0 && g_unk00960494 != -1 && o->b9db == g_unk00960494 &&
      o->b9dd == 5)
    from = &o->pos958;
  else
    from = &o->pos;
  o->vel.x = NuSinApprox(o->angle) * speed;
  o->vel.y = 0.0f;
  o->vel.z = NuCosApprox(o->angle) * speed;
  if (!(o->info->f28 > 0.0f))
    return 1;
  if (o->surf != 0 && o->b9dd == 5 && bit7 == 0) {
    FUN_0065f200(*o->surf, from, &hit, &i0, &i1, 0, 0, 0);
    NuVecSub(&d, &hit, &o->pos);
    NuVecScale(&d, &d, UNK005E4080_PULL);
    NuVecAdd(&o->vel, &o->vel, &d);
    NuVecSub(&f, &o->pos3a4, &o->pos958);
    NuVecNorm(&f, &f);
    NuVecScale(&f, &f, speed);
    NuVecAdd(&o->vel, &o->vel, &f);
    return bit7 + 1;
  }
  if (o->surf != 0 && (o->b9dd != 5 || bit7 == 0)) {
    FUN_0065f200(*o->surf, from, &hit, &i0, &i1, 0, 0, 0);
    NuVecSub(&d, &hit, &o->pos);
    NuVecScale(&d, &d, UNK005E4080_PULL);
    NuVecAdd(&o->vel, &o->vel, &d);
    verts = (*o->surf)->verts;
    NuVecSub(&e, verts + i0, verts + i1);
    pa = PushingTowardsAngle(input, (u16)(o->angle + 0x4000));
    f32 push = NuSinApprox(input) * pa * speed;
    o->vel.x = push + o->vel.x;
    push = NuCosApprox(input) * pa * speed;
    o->vel.z = push + o->vel.z;
    o->vel.y = PushingTowardsAngle(input, o->angle) * speed + o->vel.y;
    return 1;
  }
  if (o->surf != 0) {
    FUN_0065f200(*o->surf, from, &hit, &i0, &i1, 0, 0, 0);
    NuVecSub(&d, &hit, &o->pos);
    NuVecScale(&d, &d, UNK005E4080_PULL);
    NuVecAdd(&o->vel, &o->vel, &d);
    verts = (*o->surf)->verts;
    NuVecSub(&e, verts + i0, verts + i1);
  }
  {
    u16 dir = (u16)(o->angle + 0x4000);
    pa = PushingTowardsAngle(input, dir);
    o->vel.x = NuSinApprox(dir) * pa * speed + o->vel.x;
    o->vel.z = NuCosApprox(dir) * pa * speed + o->vel.z;
    o->vel.y = PushingTowardsAngle(input, o->angle) * speed + o->vel.y;
  }
  return 1;
}

struct Unk5e4500Pad {
  char pad0[8];
  u32 buttons; // 0x08
};
struct Unk5e4500Ref {
  char pad0[0x14];
  u8 b14;
};
struct Unk5e4500Obj {
  char pad0[0x6c];
  f32 vel_y; // 0x6c
  char pad70[0x80 - 0x70];
  nuvec_s pos; // 0x80
  char pad8c[0x24d - 0x8c];
  u8 b24d;
  char pad24e[0x250 - 0x24e];
  u8 b250;
  char pad251[0x8b4 - 0x251];
  nuvec_s normal; // 0x8b4
  u8 b8c0;
  char pad8c1[0x94c - 0x8c1];
  nuvec_s v94c; // 0x94c
  char pad958[0x964 - 0x958];
  nuvec_s v964; // 0x964
  char pad970[0x98c - 0x970];
  f32 f98c;
  char pad990[0x998 - 0x990];
  f32 f998;
  char pad99c[0x9c8 - 0x99c];
  u16 a9c8;
  char pad9ca[0x9d0 - 0x9ca];
  i16 anim; // 0x9d0
  char pad9d2[0x9db - 0x9d2];
  i8 b9db;
  char pad9dc;
  u8 b9dd;
  char pad9de[0x112c - 0x9de];
  Unk5e4500Pad *input; // 0x112c, ClimbInfo_s in the other views
  char pad1130[0x1144 - 0x1130];
  Unk5e4500Ref *p1144;
  char pad1148[0x1578 - 0x1148];
  void *surf; // 0x1578
  char pad157c[0x15c0 - 0x157c];
  u8 b15c0;
};

// GLOBAL: LEGOBATMAN 0x00960498
extern i32 g_unk00960498;
// GLOBAL: LEGOBATMAN 0x00961908
extern i16 g_unk00961908;

// FUNCTION: LEGOBATMAN 0x005e4500
void FUN_005e4500(Unk5e4500Obj *o) {
  if (g_unk00960498 == -1)
    return;
  if (o->b9db == g_unk00960498) {
    if ((o->input->buttons & g_unk0095f728) != 0) {
      o->vel_y = 0.0f;
      o->b9db = -1;
      return;
    }
    if (o->b24d != 0) {
      o->b9db = -1;
      return;
    }
    if (o->b250 != o->b9dd) {
      o->vel_y = 0.0f;
      o->b9db = -1;
      return;
    }
    if (o->b9dd == 5 && o->p1144 != 0 && (o->p1144->b14 & 0x40) != 0) {
      o->a9c8 = 0;
      ClimbObj_SelectAnim((ClimbObj_s *)o);
      Unk_AdjustVec_005e3730((char *)o, &o->v964);
      return;
    }
    if (((ClimbInfo_s *)o->input)->f28 > 0.0f && g_unk0096190c != -1)
      o->anim = g_unk0096190c;
    else
      o->anim = g_unk00961908;
    if (o->b15c0 != 0 && o->b8c0 == o->b9dd) {
      o->f998 = 0.25f;
      o->v94c = o->normal;
      return;
    }
    o->f998 -= FRAMETIME;
    if (o->f998 <= 0.0f)
      o->b9db = -1;
    return;
  }
  if (o->b24d != 0 || o->b15c0 == 0 || !ClimbType_Allowed(o, (i8)o->b8c0) ||
      !(o->normal.y < -NuSinApprox(0x6000)))
    return;
  if (o->b9db != -1 && !(g_unk00960494 != -1 && o->b9db == g_unk00960494) &&
      !(g_unk0096049c != -1 && o->b9db == g_unk0096049c && o->f98c >= 0.1f))
    return;
  o->b9db = g_unk00960498;
  o->f998 = 0.25f;
  o->anim = g_unk00961908;
  o->b9dd = o->b8c0;
  o->v94c = o->normal;
  f32 dist;
  void *entry;
  if (FUN_0065f4b0((char *)WORLD, &o->pos, &dist, 0, g_unk00ad1fdc, &entry) !=
          0 &&
      dist < 0.2f)
    o->surf = entry;
}

// FUNCTION: LEGOBATMAN 0x005e4790
i32 Unk_ClimbVelocity_005e4790(Unk5e4790Obj *o) {
  f32 speed;
  nuvec_s hit, d, e;
  i32 i0, i1;
  if (o->info->f28 > 0.0f) {
    if (g_unk0096190c == -1 ||
        (o->anim != g_unk00961914 && o->anim != g_unk00961918 &&
         o->anim != g_unk0096191c && o->anim != g_unk00961920 &&
         o->anim != ClimbOverride) ||
        ((Unk5e4790Anims *)o->model)->slots[o->anim] == 0) {
      speed = 0.3f;
    } else {
      speed = AnimSpeedZ((struct CHARACTERMODEL_s *)o->model, o->anim);
      if (speed < 0.25f)
        speed = 0.25f;
    }
    if (Cheat_IsOn(&g_unk00936f10[g_unk00960b04]) && o->b9dd == 5)
      speed = g_unk00961714 * speed;
    o->vel.x = NuSinApprox(o->angle) * speed;
    o->vel.z = NuCosApprox(o->angle) * speed;
    if (o->surf != 0) {
      FUN_0065f200(*o->surf, &o->pos, &hit, &i0, &i1, 0, 0, 0);
      NuVecSub(&d, &hit, &o->pos);
      NuVecScale(&d, &d, 3.0f);
      NuVecAdd(&o->vel, &o->vel, &d);
      nuvec_s *v = (nuvec_s *)(*o->surf)->verts;
      NuVecSub(&e, v + i0, v + i1);
      o->vel.x = NuSinApprox(o->angle) * speed + o->vel.x;
      o->vel.z = NuCosApprox(o->angle) * speed + o->vel.z;
    }
  } else {
    o->vel.z = 0.0f;
    o->vel.x = 0.0f;
  }
  o->vel.y = 0.5f;
  return 1;
}

// from saga-pc legoapi/climbing.cpp
// FUNCTION: LEGOBATMAN 0x005e4980
void *CreateClimbObjectSys(VARIPTR *buffer, VARIPTR *end, i32 count) {
  CLIMB_SYSTEM *system = NULL;
  if (count != 0) {
    system = (CLIMB_SYSTEM *)GameBufferAlloc(buffer, end, sizeof(*system));
    if (system != NULL) {
      system->capacity = (u16)count;
      system->objects = (CLIMB_SLOT *)GameBufferAlloc(
          buffer, end, system->capacity * sizeof(CLIMB_SLOT));
    }
  }
  return system;
}

void ClimbObject_FindNormal(climb_slot_s *object);

extern NUVEC v001;

struct ClimbInfo005e4c60 {
  char pad0[0x10];
  f32 f10;
  char pad14[4];
  f32 f18;
  i32 f1c;
  AIPATH_s *f20;
};

struct World005e4c60 {
  char pad0[0x2bf8];
  i32 f2bf8;
  char pad1[0x478c - 0x2bfc];
  CLIMB_SYSTEM *climb;
};
extern "C" NUVEC ShadNorm;

// FUNCTION: LEGOBATMAN 0x005e49d0
void ClimbObject_FindNormal(climb_slot_s *object) {
  char *p = (char *)object;
  u8 *info = *(u8 **)(p + 0x14);
  char *tab = *(char **)(*(char **)(p + 0x18) + 0x7c);
  char *e0 = tab + info[0x10] * 0x5c;
  char *e1 = tab + info[0x11] * 0x5c;
  char *s = e1;
  if (*(f32 *)(e0 + 8) < *(f32 *)(e1 + 8))
    s = e0;
  for (i32 i = 0; i < g_unk00961730; i++) {
    nuvec_s v;
    nuvec_s w;
    nuvec_s o;
    v.x = (f32)(*(f32 *)(s + 0x10) + 0.5);
    v.y = 0.0f;
    v.z = 0.0f;
    NuVecRotateY(&v, &v, (i * 0x10000) / g_unk00961730);
    w.x = *(f32 *)(s + 4);
    w.y = (f32)((*(f32 *)(s + 0x20) + *(f32 *)(s + 0x18)) * 0.5);
    w.z = *(f32 *)(s + 0xc);
    NuVecAdd(&o, &v, &w);
    if (NewRayCastScaleYMask(&w, &v, 0.0f, 1.0f, 0,
                             g_unk009623b4 | g_unk00aca1f0 | 0x5f)) {
      i32 t = (i8)NewRayCastGetImpactTerrainType();
      if (ClimbTypes[t].flags & 0x10000) {
        *(u32 *)(p + 0x1c) |= 1;
        *(nuvec_s *)p = ShadNorm;
        *(f32 *)(p + 0xc) = w.x + v.x;
        *(f32 *)(p + 0x10) = w.z + v.z;
        return;
      }
    }
  }
}

struct Unk5e4b30Buf {
  char *data;
  u16 count;
  u16 cap;
};
struct Unk5e4b30Item {
  char pad0[0x12];
  u16 count;
  char pad14[0x80 - 0x14];
  u32 *entries;
};
struct Unk5e4b30List {
  u8 n;
  char pad1[3];
  Unk5e4b30Item **items;
};
struct Unk5e4b30Sys {
  char pad0[0x21c];
  Unk5e4b30List *list;
};
struct Unk5e4b30World {
  char pad0[0x2bf8];
  Unk5e4b30Sys *sys;
  char pad2bfc[0x478c - 0x2bfc];
  Unk5e4b30Buf *buf;
};
// GLOBAL: LEGOBATMAN 0x00ab07f8
extern u32 LEGO_AIPATHCNX_VARIANT_FLAG0;
// GLOBAL: LEGOBATMAN 0x00ab07fc
extern u32 LEGO_AIPATHCNX_VARIANT_FLAG1;

// FUNCTION: LEGOBATMAN 0x005e4b30
void FUN_005e4b30(Unk5e4b30World *w) {
  if (w && w->sys && w->sys->list && w->buf) {
    w->buf->count = 0;
    memset(w->buf->data, 0, w->buf->cap << 5);
    for (i32 i = 0; i < w->sys->list->n; i++) {
      Unk5e4b30Item *it = w->sys->list->items[i];
      if (it) {
        u32 *e = it->entries;
        for (i32 j = 0; j < it->count; j++, e += 10) {
          if (w->buf->count < w->buf->cap &&
              ((LEGO_AIPATHCNX_VARIANT_FLAG0 | LEGO_AIPATHCNX_VARIANT_FLAG1) &
               (e[1] | e[0]))) {
            char *slot = w->buf->data + (w->buf->count << 5);
            w->buf->count++;
            *(u32 **)(slot + 0x14) = e;
            *(Unk5e4b30Item **)(slot + 0x18) = it;
            ClimbObject_FindNormal((climb_slot_s *)slot);
          }
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005e4c60
void AddClimbHelper(WORLDINFO_s *world_, AIPATHCNX_s *connection,
                    struct AILOCATOR_s *locator) {
  World005e4c60 *world = (World005e4c60 *)world_;
  ClimbInfo005e4c60 *info = (ClimbInfo005e4c60 *)locator;
  if (world != 0 && world->f2bf8 != 0 && world->climb != 0) {
    if (connection != 0 && info != 0) {
      CLIMB_SLOT *object = 0;
      for (i32 i = 0; i < world->climb->count; i++) {
        if (world->climb->objects[i].connection == connection) {
          object = &world->climb->objects[i];
          break;
        }
      }
      if (object == 0) {
        if (world->climb->count < world->climb->capacity) {
          object = &world->climb->objects[world->climb->count++];
        }
      }
      if (object != 0) {
        object->flags = (object->flags & ~2) | 1;
        object->connection = connection;
        object->path = info->f20;
        object->impact_x = info->f10;
        object->impact_z = info->f18;
        object->normal = v001;
        NuVecRotateY(&object->normal, &object->normal, info->f1c + 0x8000);
      }
    }
  }
}

// from saga-pc legoapi/climbing.cpp
// FUNCTION: LEGOBATMAN 0x005e4d50
CLIMB_SLOT *FindClimbObject(CLIMB_SYSTEM *system, AIPATHCNX_s *connection) {
  i32 index;
  CLIMB_SLOT *object;
  if (system != NULL) {
    object = system->objects;
    for (index = 0; index < system->count; ++index, ++object) {
      if (object->connection != connection) {
        continue;
      }
      if (object->flags & 2) {
        return NULL;
      }
      if (object->flags & 1) {
        return object;
      }
      ClimbObject_FindNormal((climb_slot_s *)object);
      if (object->flags & 1) {
        return object;
      }
      object->flags |= 2;
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x005e4dc0
void Unk_005e4dc0(void) {}
// GLOBAL: LEGOBATMAN 0x009618a4
extern i16 ClimbDefault;
// GLOBAL: LEGOBATMAN 0x009618f4
extern i16 g_unk009618f4;
// GLOBAL: LEGOBATMAN 0x009618fc
extern i16 g_unk009618fc;
// GLOBAL: LEGOBATMAN 0x00961900
extern i16 g_unk00961900;
// GLOBAL: LEGOBATMAN 0x00961904
extern i16 g_unk00961904;
// GLOBAL: LEGOBATMAN 0x00961908
extern i16 g_unk00961908;
// GLOBAL: LEGOBATMAN 0x0096190c
extern i16 g_unk0096190c;
// GLOBAL: LEGOBATMAN 0x00961910
extern i16 g_unk00961910;
// GLOBAL: LEGOBATMAN 0x00961914
extern i16 g_unk00961914;
// GLOBAL: LEGOBATMAN 0x00961918
extern i16 g_unk00961918;
// GLOBAL: LEGOBATMAN 0x0096191c
extern i16 g_unk0096191c;
// GLOBAL: LEGOBATMAN 0x00961920
extern i16 g_unk00961920;
