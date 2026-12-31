// batman/thermaldetonators_unk.cpp: placed by tools/new.py; file name unproven.

#include "../gameapi/cheats_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gameobject_unk.h"
#include "../gameapi/sfx_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "batman_types.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Both tables are 0x1c-byte entries tested at +0x9623cc / +0x96274c, 0x380
// (32 entries) apart; the +4 flags offset (and so both bases) is assumed.

extern TERRSURFACE_s SurfaceTypes[32];
extern TERRSURFACE_s LayerTypes[17];
extern "C" f32 EShadY; // C data in terrain.c (Mac: _EShadY)
extern f32 g_unk009ca98c;

extern "C" void NewTerrPlatformsOff(void);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);
extern "C" i32 ShadowInfo(void);
extern "C" i32 EShadowInfo(void);
void KillPart(PART_s *part, i32 unk);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void PartImpact_Brick(PART_s *part);
i32 AddGameDebris(APIDEBRISSYS_s *page, i32 id, nuvec_s *pos);

extern f32 brickimpactwait;

void PartImpact_ThermalDetonator(PART_s *part) {
  i32 stuck = 0;
  u32 shadow;
  i32 layer;
  f32 water;
  void (*stop)(PART_s *);
  nuvec_s trail;
  if ((part->flags148 & 0x8000) != 0) {
    KillPart(part, 0);
  } else if (part->surface219 == 0x1c) {
    KillPart(part, 0);
  } else {
    if ((i8)part->surface219 >= 0 && (i8)part->surface219 < 32 &&
        (SurfaceTypes[(i8)part->surface219].flags & 0x1000) != 0) {
      stuck = 2;
    } else {
      GameShadow(0, &part->position, g_unk009ca98c, -1);
      shadow = ShadowInfo();
      if (shadow <= 31) {
        if ((SurfaceTypes[shadow].flags & 0x1000) != 0) {
          stuck = 2;
        } else {
          water = EShadY;
          if ((f64)water != 2000000.0) {
            layer = EShadowInfo();
            if ((layer == 9 ||
                 ((u32)layer <= 16 && (LayerTypes[layer].flags & 9))) &&
                part->position.y < water) {
              stuck = 1;
            }
          }
        }
      }
    }
    if (stuck != 0) {
      if (stuck == 2) {
        PlaySfx("imp_thermalDet_attach", &part->position);
      } else {
        GameAudio_PlaySfx(0x61, &part->position, 0, 0);
      }
      stop = part->stop_callback;
      part->flags148 |= 2;
      if (stop != 0) {
        stop(part);
      }
    }
    if (stuck != 2 && brickimpactwait <= 0.0f) {
      PartImpact_Brick(part);
      PlaySfx("ThermalDet_Bnce", &part->position);
    }
    if ((part->flags148 & 1) != 0 && (part->flags148 & 2) == 0) {
      trail.x =
          part->impact_position.x - part->impact_normal.x * part->glow_radius;
      trail.y =
          part->impact_position.y - part->impact_normal.y * part->glow_radius;
      trail.z =
          part->impact_position.z - part->impact_normal.z * part->glow_radius;
      AddGameDebris(WORLD->debris_sys, 0, &trail);
    }
  }
}

void PartUpdate_ThermalDetonator(PART_s *part) {
  if (!(part->flags148 & 0x4000) && (part->flags148 & 2)) {
    if (part->time_remaining > 0.0f && part->time_remaining < 1.0f) {
      PlaySfx("ThermalDet_Beep", &part->position);
      part->flags148 |= 0x4000;
      return;
    }
  }
  if (part->flags148 & 2)
    return;

  part->flags148 &= ~0x20000;
  NewTerrPlatformsOff();
  f32 height = GameShadow(0, &part->position, g_unk009ca98c, -1);
  if (height == 2000000.0)
    return;
  if (part->position.y > height) {
    i32 surface = ShadowInfo();
    if (surface >= -1 && surface <= 16 && (SurfaceTypes[surface].flags & 2)) {
      part->reflection_height = height;
      part->flags148 |= 0x20000;
    }
  }
  f32 water = EShadY;
  if (water == 2000000.0)
    return;
  i32 layer = EShadowInfo();
  if ((u32)layer > 16)
    return;
  if (!(part->flags148 & 0x8000) &&
      part->glow_radius + part->position.y < water &&
      ((LayerTypes[layer].flags & 9) || layer == 9))
    part->flags148 |= 0x8000;
}

i32 PartDraw_Flickerer(PART_s *part);
i32 MatrixReflection(numtx_s *matrix, i32 axis, f32 plane, f32 override_plane,
                     numtx_s *result);
extern "C" void NuRndrStartReflectionRender(i32 value);
extern "C" void NuRndrEndReflectionRender(void);
int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

i32 PartDraw_ThermalDetonator(PART_s *part) {
  numtx_s matrix;
  i32 draw = PartDraw_Flickerer(part);
  numtx_s reflection;
  i32 reflected = 0;
  i32 level_index;
  matrix = *(numtx_s *)part;
  if ((part->flags148 & 0x20000) != 0 &&
      (f64)part->reflection_height != 2000000.0 &&
      MatrixReflection(&matrix, 2, part->reflection_height,
                       WORLD->current_level->reflect_y, &reflection) != 0) {
    reflected = 1;
  }
  if (WORLD->lev_objs[0xd1].active != 0 && WORLD->lev_objs[0xd2].active != 0) {
    level_index = draw != 0 ? 0xd1 : 0xd2;
    NuSpecialDrawAt(&WORLD->lev_objs[level_index].special, &matrix);
  } else {
    level_index = -1;
  }
  if (reflected != 0) {
    NuRndrStartReflectionRender(1);
    if (part->source_special != NULL) {
      NuSpecialDrawAt((nuhspecial_s *)&part->special, &reflection);
    }
    if (level_index != -1) {
      NuSpecialDrawAt(&WORLD->lev_objs[level_index].special, &reflection);
    }
    NuRndrEndReflectionRender();
  }
  return 1;
}

struct CHARCONTEXTINFO_s;
extern CHARCONTEXTINFO_s *CInfo;
extern i32 DAT_00965618;
extern nuvec_s v001;
struct GameObject_s;
struct GAMEPAD_s;
u16 GamePad_InputAngle(GameObject_s *object, GAMEPAD_s *pad);
i32 RotDiff(u16 current, u16 target);

i32 Cheat_IsOn(CHEAT_s *cheat);
extern CHEAT_s g_unk00936f10[71];
void AlertSurroundingCreatures(GameObject_s *object, nuvec_s *pos, int flag);
struct EXPLOSION *Detonate(nuvec_s *position, i32 flags, f32 radius);
void Unk00501a40(PART_s *obj, i32 unused);
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
void PartKill_ThermalDetonator(PART_s *obj_, i32 arg) {
  PART_s *obj = obj_;
  if (obj != NULL) {
    if (obj->owner != NULL) {
      AlertSurroundingCreatures(obj->owner, &obj->position, 1);
    }
    GameObject_s *p = obj->owner;
    i32 id = 0x227;
    if (p != NULL && (p->b1fc & 0x80) &&
        Cheat_IsOn(&g_unk00936f10[CHEAT_SUPERTHERMALDETONATOR])) {
      id = 0x1227;
    }
    u8 *r = (u8 *)Detonate(&obj->position, id, 0.75f);
    if (r != NULL) {
      GameObject_s *q = obj->owner;
      if (q != NULL) {
        u8 c = (u8)q->b24c;
        if (c == 0 || c == 1) {
          r[0x33] = c;
        }
      }
    }
    if (*(i32 *)&WORLD->current_level == g_unk009ca868) {
      Unk00501a40(obj, arg);
    }
  }
}

struct TdAddPart {
  numtx_s *matrix;
  u32 pad4;
  nuvec_s *velocity;
  GameObject_s *owner;
  void *target;
  f32 start_radius;
  f32 end_radius;
  f32 gravity;
  u32 pad20;
  nuhspecial_s *special;
  u32 pad28;
  u32 flags;
  u32 pad30[3];
  void (*impact_fn)(PART_s *);
  void (*collide)(PART_s *);
  void (*kill_fn)(PART_s *, i32);
  u32 pad48[2];
  void (*stop_fn)(PART_s *);
  u32 pad54;
  i32 (*draw_fn)(PART_s *);
  u32 pad5c[(0x9c - 0x5c) / 4];
  f32 time_step;
  u32 pada0[(0xb4 - 0xa0) / 4];
  f32 fade_time;
  u32 padb8[(0xd4 - 0xb8) / 4];
  u8 flicker;
  u8 padd5;
  u16 padd6;
};
struct AddPartParams;
extern AddPartParams Default_ADDPART;
extern u32 g_unk009623b4;
extern f32 FRAMETIME;
void PartStop_Flickerer(PART_s *part);
void PartCollide_3D(PART_s *part);
i32 PartDraw_ThermalDetonator(PART_s *part);
void PartKill_ThermalDetonator(PART_s *part, i32 reason);
struct PART_s;
struct AddPartParams;
PART_s *AddPart(AddPartParams *part);
i32 ObjHitObj_Flags(GameObject_s *object);
extern "C" i32 NewRayCastScaleYMask(nuvec_s *origin, nuvec_s *dir, f32 a, f32 b,
                                    i32 c, u32 mask);
void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, f32 *radius);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 c);
i32 GameAudio_GetPlrSfxBits(void *object_ptr);

extern nuvec_s v000;
// Reached through the 0x401cb2 jump thunk (MakeThrowVector at 0x4c36a0).
void MakeThrowVector(nuvec_s *out_, nuvec_s *from, nuvec_s *q_, nuvec_s *vel,
                     f32 spd, f32 grav);

// Throws a thermal detonator from the object's locator: aimed at a target
// (+0x9a8 / +0x9ac) with a launch velocity when it has one.
void FUN_004fa390(GameObject_s *object) {
  nuvec_s movement;
  nuvec_s origin;
  nuvec_s centre;
  nuvec_s velocity;
  TdAddPart params = (*(TdAddPart *)&Default_ADDPART);
  numtx_s matrix;
  void *target = NULL;
  i32 locator;
  i32 blocked;
  i32 charge;
  i32 aim;
  PART_s *part;
  if (WORLD->lev_objs[208].active == 0) {
    return;
  }
  locator = object->p54->game_character->throw_locator;
  blocked = 0;
  if (locator != -1 && object->p50->points_of_interest[locator] != 0) {
    matrix = object->locator_matrices[locator];
    NuVecNorm((nuvec_s *)&matrix, (nuvec_s *)&matrix);
    NuVecNorm((nuvec_s *)&matrix.m10, (nuvec_s *)&matrix.m10);
    NuVecNorm((nuvec_s *)&matrix.m20, (nuvec_s *)&matrix.m20);
    origin.x = object->collision_position.x;
    origin.y = (object->collision_max.y - object->collision_min.y) * 0.75 +
               object->collision_min.y;
    origin.z = object->collision_position.z;
    NuVecSub(&movement, (nuvec_s *)&matrix.m30, &origin);
    if (NewRayCastScaleYMask(&origin, &movement, 0.0f, 1.0f, 0,
                             g_unk009623b4 | 0x1f)) {
      blocked = 1;
    }
  } else {
    NuMtxSetTranslation(&matrix, &object->collision_position);
  }
  if (((u8)object->character_context) == 0x2e) {
    charge = ((i8)object->b9e1) & 1;
    aim = ((u32)((i8)object->b9e1) >> 1) & 1;
  } else {
    charge = 1;
    aim = 0;
  }
  if (!(object->flags1fc & 0x80) && ((u8)object->character_context) == 0x2e) {
    if (object->force_target != NULL) {
      MakeThrowVector(&velocity, (nuvec_s *)&matrix.m30,
                      &object->force_target->collision_position, &v000, 2.0f,
                      -5.0f);
      goto done;
    } else if (object->blowup_target != NULL) {
      MakeThrowVector(&velocity, (nuvec_s *)&matrix.m30,
                      (nuvec_s *)(((char *)object->blowup_target) + 0x58),
                      &v000, 2.0f, -5.0f);
      target = ((void *)object->blowup_target);
      goto done;
    }
  }
  velocity.x =
      2.0 * NuSinApprox(object->movement_facing_angle) + object->velocity.x;
  velocity.y = 2.0f;
  velocity.z =
      2.0 * NuCosApprox(object->movement_facing_angle) + object->velocity.z;
  if (blocked) {
    u16 angle = (u16)NuAtan2D(object->collision_position.x - matrix.m30,
                              object->collision_position.z - matrix.m32);
    velocity.x = 2.0 * NuSinApprox(angle);
    velocity.z = 2.0 * NuCosApprox(angle);
    matrix.m30 = object->collision_position.x;
    matrix.m32 = object->collision_position.z;
  }
done:
  params.matrix = &matrix;
  params.velocity = &velocity;
  NuSpecialGetRadius(&WORLD->lev_objs[208].special, &centre,
                     &params.start_radius);
  params.end_radius = params.start_radius;
  params.start_radius *= 0.75;
  params.gravity = -5.0f;
  params.special = &WORLD->lev_objs[208].special;
  params.flags = 0x292;
  if (aim) {
    params.flags = 0x393;
  }
  if (charge) {
    params.flags |= 0x8000000;
  }
  params.time_step = FRAMETIME;
  params.fade_time = 10.0f;
  params.owner = object;
  params.target = target;
  params.flicker = 1;
  params.stop_fn = PartStop_Flickerer;
  params.draw_fn = PartDraw_ThermalDetonator;
  params.impact_fn = PartImpact_ThermalDetonator;
  params.kill_fn = PartKill_ThermalDetonator;
  params.collide = PartCollide_3D;
  part = AddPart((AddPartParams *)&params);
  if (part != NULL) {
    part->force_flags = ObjHitObj_Flags(object);
    part->force_player_mask = 0;
    (*(void **)((char *)(part) + (0x1cc))) =
        (void *)PartUpdate_ThermalDetonator;
    part->reflection_height = 2000000.0f;
    part->flags148 &= ~0x38000;
  }
  GameAudio_PlaySfx(0x91, (nuvec_s *)(((char *)object->context_object) + 0x10),
                    GameAudio_GetPlrSfxBits((GameObject_s *)object), 0);
  NewBuzzFrames((nupad_s *)(*((void **)object->p112c)), 2, 0);
}

// Throws a spread of thermal detonators (mode 3: -spread..2*spread, mode 1:
// 0..spread, in steps of `spread`) from level object `idx`.
void FUN_004fa900(GameObject_s *object, i32 mode, f32 spread, i32 idx) {
  nuvec_s movement;
  nuvec_s origin;
  nuvec_s centre;
  nuvec_s velocity;
  f32 speed;
  f32 cur;
  f32 hi;
  TdAddPart params = (*(TdAddPart *)&Default_ADDPART);
  numtx_s matrix;
  i32 locator;
  i32 blocked;
  PART_s *part;
  if (mode == 3) {
    mode = 2;
    hi = spread;
    hi += spread;
    cur = -spread;
    speed = 4.5f;
  } else if (mode == 1) {
    hi = spread;
    cur = 0.0f;
    speed = 1.5f;
  }
  if (WORLD->lev_objs[idx].active == 0) {
    return;
  }
  locator = object->p54->game_character->throw_locator;
  blocked = 0;
  if (locator != -1 && object->p50->points_of_interest[locator] != 0) {
    matrix = object->locator_matrices[locator];
    NuVecNorm((nuvec_s *)&matrix, (nuvec_s *)&matrix);
    NuVecNorm((nuvec_s *)&matrix.m10, (nuvec_s *)&matrix.m10);
    NuVecNorm((nuvec_s *)&matrix.m20, (nuvec_s *)&matrix.m20);
    origin.x = object->collision_position.x;
    origin.y = (object->collision_max.y - object->collision_min.y) * 0.75 +
               object->collision_min.y;
    origin.z = object->collision_position.z;
    NuVecSub(&movement, (nuvec_s *)&matrix.m30, &origin);
    if (NewRayCastScaleYMask(&origin, &movement, 0.0f, 1.0f, 0,
                             g_unk009623b4 | 0x1f)) {
      blocked = 1;
    }
  } else {
    NuMtxSetTranslation(&matrix, &object->collision_position);
  }
  for (f32 t = cur; t < hi; t += spread) {
    if (!(object->flags1fc & 0x80) && ((u8)object->character_context) == 0x2e) {
      char *target = (*(char **)((char *)((char *)object->p4) + (0xe4)));
      if (target != NULL) {
        if (t < 0.0f || (t == 0.0f && mode == 1)) {
          MakeThrowVector(&velocity, (nuvec_s *)&matrix.m30,
                          (nuvec_s *)(target + 0x80), &v000, speed, -7.5f);
        } else if (t == 0.0f) {
          velocity.z = -(3.0 * NuCosApprox(object->movement_facing_angle) +
                         object->velocity.z);
          velocity.x = (4.5 * NuSinApprox(object->movement_facing_angle) +
                        object->velocity.x) *
                       -2.0;
        } else {
          velocity.z = -(3.0 * NuCosApprox(object->movement_facing_angle) +
                         object->velocity.z);
          velocity.x = (4.5 * NuSinApprox(object->movement_facing_angle) +
                        object->velocity.x) *
                       2.0;
        }
      } else {
        velocity.x = 4.5 * NuSinApprox(object->movement_facing_angle) * t +
                     object->velocity.x * t;
        velocity.y = 5.4f;
        if (t == 0.0f) {
          velocity.z = 3.0 * NuCosApprox(object->movement_facing_angle) +
                       object->velocity.z;
        } else {
          velocity.z = -(3.0 * NuCosApprox(object->movement_facing_angle) +
                         object->velocity.z);
        }
      }
    }
    if (blocked) {
      u16 angle = (u16)NuAtan2D(object->collision_position.x - matrix.m30,
                                object->collision_position.z - matrix.m32);
      velocity.x = 2.0 * NuSinApprox(angle);
      velocity.z = 2.0 * NuCosApprox(angle);
      matrix.m30 = object->collision_position.x;
      matrix.m32 = object->collision_position.z;
    }
    params.matrix = &matrix;
    params.velocity = &velocity;
    NuSpecialGetRadius(&WORLD->lev_objs[idx].special, &centre,
                       &params.start_radius);
    params.end_radius = params.start_radius;
    params.start_radius *= 0.75;
    params.gravity = -7.5f;
    params.special = &WORLD->lev_objs[idx].special;
    params.time_step = FRAMETIME;
    params.flags = 0x390;
    params.fade_time = 10.0f;
    params.owner = object;
    params.flicker = 1;
    params.stop_fn = PartStop_Flickerer;
    params.draw_fn = PartDraw_ThermalDetonator;
    params.impact_fn = PartImpact_ThermalDetonator;
    params.kill_fn = PartKill_ThermalDetonator;
    params.collide = PartCollide_3D;
    part = AddPart((AddPartParams *)&params);
    if (part != NULL) {
      part->force_flags = ObjHitObj_Flags(object);
      part->force_player_mask = 0;
      (*(void **)((char *)(part) + (0x1cc))) =
          (void *)PartUpdate_ThermalDetonator;
      part->reflection_height = 2000000.0f;
      part->flags148 &= ~0x38000;
    }
  }
  if (idx == 0xd0) {
    GameAudio_PlaySfx(0x91,
                      (nuvec_s *)(((char *)object->context_object) + 0x10),
                      GameAudio_GetPlrSfxBits((GameObject_s *)object), 0);
  }
  NewBuzzFrames((nupad_s *)(*((void **)object->p112c)), 2, 0);
}

void ThermalDetonator_ThrowMom(GameObject_s *object, nuvec_s *velocity) {
  nuvec_s movement;
  nuvec_s origin;
  nuvec_s centre;
  TdAddPart params = (*(TdAddPart *)&Default_ADDPART);
  numtx_s matrix;
  i32 locator;
  PART_s *part;
  if (WORLD->lev_objs[208].active == 0) {
    return;
  }
  locator = object->p54->game_character->throw_locator;
  if (locator != -1 && object->p50->points_of_interest[locator] != 0) {
    matrix = object->locator_matrices[locator];
    NuVecNorm((nuvec_s *)&matrix, (nuvec_s *)&matrix);
    NuVecNorm((nuvec_s *)&matrix.m10, (nuvec_s *)&matrix.m10);
    NuVecNorm((nuvec_s *)&matrix.m20, (nuvec_s *)&matrix.m20);
    origin.x = object->collision_position.x;
    origin.y = (object->collision_max.y - object->collision_min.y) * 0.75 +
               object->collision_min.y;
    origin.z = object->collision_position.z;
    NuVecSub(&movement, (nuvec_s *)&matrix.m30, &origin);
    NewRayCastScaleYMask(&origin, &movement, 0.0f, 1.0f, 0,
                         g_unk009623b4 | 0x1f);
  } else {
    NuMtxSetTranslation(&matrix, &object->collision_position);
  }
  params.matrix = &matrix;
  params.velocity = velocity;
  NuSpecialGetRadius(&WORLD->lev_objs[208].special, &centre,
                     &params.start_radius);
  params.end_radius = params.start_radius;
  params.start_radius *= 0.75;
  params.gravity = -5.0f;
  params.special = &WORLD->lev_objs[208].special;
  params.time_step = FRAMETIME;
  params.flags = 0x08000292;
  params.fade_time = 10.0f;
  params.owner = object;
  params.flicker = 1;
  params.stop_fn = PartStop_Flickerer;
  params.draw_fn = PartDraw_ThermalDetonator;
  params.impact_fn = PartImpact_ThermalDetonator;
  params.kill_fn = PartKill_ThermalDetonator;
  params.collide = PartCollide_3D;
  part = AddPart((AddPartParams *)&params);
  if (part != NULL) {
    part->force_flags = ObjHitObj_Flags(object);
    part->force_player_mask = 0;
    (*(void **)((char *)(part) + (0x1cc))) =
        (void *)PartUpdate_ThermalDetonator;
    part->reflection_height = 2000000.0f;
    part->flags148 &= ~0x38000;
  }
  PlaySfx("ThrowDet", &object->collision_position);
  NewBuzzFrames((nupad_s *)(*((void **)object->p112c)), 2, 0);
}

struct ANIMPACKET_s;
struct CHARACTERMODEL_s;
extern f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target,
                        i32 source);
extern f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
extern void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
extern f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                        f32 end_frame, i32 subtract_blend_out);
PART_s *FindPart(nuvec_s *position, i32 player, void *owner);
extern u16 id_POLICECHOPPERBOSS;
extern u32 g_unk0095f730;
i32 SuperWeirdo(GameObject_s *object);

i32 FUN_004fb2d0(GameObject_s *object) {
  i32 result = 0;
  if (object->character_context == 0x2e) {
    f32 *frame = 0;
    if (object->p50->animations[object->context_animation] == 0 ||
        (frame = AnimPlaying((ANIMPACKET_s *)&object->anim_time,
                             object->context_animation, 1, 0)) != 0) {
      object->context_timer -= FRAMETIME;
      if (object->context_timer <= 0.0f) {
        object->character_context = -1;
        if (!(object->context_variant_flags & 0x40)) {
          object->flags1310 |= 0x20000;
        }
      } else if (!(object->context_variant_flags & 0x40)) {
        if (object->p50->animations[object->context_animation] != 0) {
          f32 release =
              AnimListFrame(object->p50, object->context_animation, 2);
          if (frame != 0 && *frame > 0.0f && *frame >= release) {
            object->flags1310 |= 0x20000;
          }
        } else if (object->context_timer < 0.5f) {
          object->flags1310 |= 0x20000;
        }
      }
      if (object->flags1310 & 0x20000) {
        object->context_variant_flags |= 0x40;
      }
    }
  } else if (WORLD->lev_objs[208].active != 0 && (object->b1fc & 0x80) &&
             ((*(u32 *)((char *)((char *)object->p112c) + (8))) &
              g_unk0095f730) &&
             ((object->p54->model_flags & 0x1000000) || SuperWeirdo(object)) &&
             (object->ground_flags != 0 || object->jump_variant_state == 1)) {
    i8 context = object->character_context;
    if (context == -1 || context == 6 || context == 7 ||
        (CInfo[context].flags & 4)) {
      PART_s *part = FindPart(0, 0, object);
      if (part != 0) {
        if (!(part->flags148 & 2) || part->time_remaining > 1.0f) {
          KillPart(part, 0);
          result = 1;
        }
      } else {
        {
          object->character_context = 0x2e;
          if (object->jump_variant_state == 1) {
            object->context_animation = 0x6f;
          } else if (object->flags130c & 0x80000) {
            object->context_animation = 0x6e;
          } else {
            object->context_animation = 0x65;
          }
          if (object->p50->animations[object->context_animation] == 0) {
            object->context_animation = 0x65;
          }
          if (AnimPlaying((ANIMPACKET_s *)&object->anim_time,
                          object->context_animation, 1, 1) != 0) {
            ResetAnimPacket((ANIMPACKET_s *)&object->anim_time, -1);
          }
          object->context_variant_flags &= ~0x40;
          if (object->p50->animations[object->context_animation] != 0) {
            object->context_timer = AnimDuration(
                object->character_id, object->context_animation, 0.0f, 0.0f, 1);
          } else {
            object->context_timer = 1.0f;
          }
        }
      }
    }
  }
  return result;
}

i32 FUN_004fb660(GameObject_s *object, i32 alt) {
  i32 result = 0;
  if (object->character_context == 0x2e) {
    f32 *frame = 0;
    if (object->p50->animations[object->context_animation] == 0 ||
        (frame = AnimPlaying((ANIMPACKET_s *)&object->anim_time,
                             object->context_animation, 1, 0)) != 0) {
      object->context_timer -= FRAMETIME;
      if (object->context_timer <= 0.0f) {
        object->character_context = -1;
        if (!(object->context_variant_flags & 0x40)) {
          object->flags1310 |= 0x20000;
        }
      } else if (!(object->context_variant_flags & 0x40)) {
        if (object->p50->animations[object->context_animation] != 0) {
          f32 release =
              AnimListFrame(object->p50, object->context_animation, 2);
          if (frame != 0 && *frame > 0.0f && *frame >= release) {
            object->flags1310 |= 0x20000;
          }
        } else if (object->context_timer < 1.5f) {
          object->flags1310 |= 0x20000;
        }
      }
      if (object->flags1310 & 0x20000) {
        object->context_variant_flags |= 0x40;
      }
    }
  } else if (WORLD->lev_objs[208].active != 0 &&
             (((u16)object->character_id) == id_POLICECHOPPERBOSS ||
              (object->p54->game_character->b144 & 2)) &&
             object->character_context < 1) {
    PART_s *part = FindPart(0, 0, object);
    if (part != 0) {
      if (alt == 0) {
        if ((part->flags148 & 2) || part->time_remaining > 15.0) {
          KillPart(part, 0);
          result = 1;
        }
      } else if ((part->flags148 & 2) && part->time_remaining > 20.0f) {
        KillPart(part, 0);
        result = 1;
      }
    } else if ((*(u32 *)((char *)((char *)object->p112c) + (8))) &
               g_unk0095f730) {
      {
        object->character_context = 0x2e;
        if (object->jump_variant_state == 1) {
          object->context_animation = 0x6f;
        } else if (object->flags130c & 0x80000) {
          object->context_animation = 0x6e;
        } else {
          object->context_animation = 0x65;
        }
        if (object->p50->animations[object->context_animation] == 0) {
          object->context_animation = 0x65;
        }
        if (AnimPlaying((ANIMPACKET_s *)&object->anim_time,
                        object->context_animation, 1, 1) != 0) {
          ResetAnimPacket((ANIMPACKET_s *)&object->anim_time, -1);
        }
        object->context_variant_flags &= ~0x40;
        if (object->p50->animations[object->context_animation] != 0) {
          object->context_timer = AnimDuration(
              object->character_id, object->context_animation, 0.0f, 0.0f, 1);
        } else {
          object->context_timer = 1.0f;
        }
      }
    }
  }
  return result;
}

static void Unk_004fbc80(void);

GameObject_s *FindNearestTarget(GameObject_s *object, f32 range, i32 arc) {
  if (0) {
    // Called somewhere in this object and optimised out; where isn't known.
    Unk_004fbc80();
  }
  f32 range_sq = range * range;
  nuvec_s forward;
  nuvec_s delta;
  if (*(f32 *)((char *)object->p112c + 0x28) > 0.0f) {
    NuVecRotateY(&forward, &v001, GamePad_InputAngle(object, object->p112c));
  }
  f32 best_dist = 100000000.0f;
  GameObject_s *best = NULL;
  GameObject_s *other = Obj;
  for (i32 i = 0; i < HIGHGAMEOBJECT;
       i++, other = (GameObject_s *)((char *)other + 0x1648)) {
    if (other == object)
      continue;
    u32 f1fc = other->flags1fc;
    if (!(f1fc & 1) || !(f1fc & 0x1000))
      continue;
    if (other->b257 != 0)
      continue;
    if (other->b1f8 & 1)
      continue;
    signed char slot = other->character_context;
    if (slot == 0x3b || slot == 0x39 || slot == 0x3c)
      continue;
    if (other->p54->game_character->flags13c & 0x8000)
      continue;
    if (CInfo[slot].flags & 0x8000)
      continue;
    GameObject_s *lock = object->p1158;
    if (lock != 0 && other == lock)
      continue;
    if (DAT_00965618 == 0 && !(object->flags1414 & 0x4000) &&
        (other->flags1414 & 0x4000))
      continue;
    f32 dist = NuVecDistSqr(&other->position, &object->position, &delta);
    if (!(dist < range_sq))
      continue;
    if (*(f32 *)((char *)object->p112c + 0x28) > 0.0f) {
      f32 fz = forward.z;
      f32 fx;
      fx = forward.x;
      if (delta.x * fx + (delta.z * fz) < 0.0)
        continue;
    }
    if (arc != 0) {
      u16 ang = NuAtan2D(other->position.x - object->position.x,
                         other->position.z - object->position.z);
      i32 diff = RotDiff(object->movement_facing_angle, ang);
      if (diff < -arc || diff > arc)
        continue;
    }
    if (best_dist > dist) {
      best_dist = dist;
      best = other;
    }
  }
  return best;
}

static void Unk_004fbc80(void) {}
