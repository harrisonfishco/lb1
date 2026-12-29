// gameapi/unk_00639330.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "../nu2api/numusic/sfx_id.h"
#include "anim_unk.h"
#include "area_unk.h"
#include "emptystring_unk.h"
#include "fadesys_unk.h"
#include "gameapi_types.h"
#include "gamecamera_unk.h"
#include "gamepads_unk.h"
#include "playeritems_unk.h"
#include "timer_unk.h"
#include <stddef.h>
#include <stdlib.h>

// The rest of this TU is saga legoapi/characters/core/playeritems.cpp
// (FaceOpponent onwards are in playeritems_unk.cpp for now).
// (FaceOpponent onwards are in playeritems_unk.cpp for now).

#include "contextopponent_unk.h"
#include "gameobject_unk.h"
#include <string.h>

struct JObj *ObjOpponent(struct JObj *object, f32 range, f32 extra_radius,
                         i32 allow_untargeted, i32 mode, i32 player_filter);
struct GameObject_s;
BlowupTarget_s *GizmoBlowUpOpponent(GameObject_s *obj, f32 range,
                                    f32 extra_radius, f32 c, i32 type, i32 e,
                                    i32 f, i32 g, i32 h, i32 i, i32 j);
// FUNCTION: LEGOBATMAN 0x00639330
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006393d0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006393e0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Batman's form of saga move.cpp's SelectOpponent, results in a context
// struct; flags 1 = characters, 2 = blowups.
// FUNCTION: LEGOBATMAN 0x00639400
void SelectOpponent(GameObject_s *obj, f32 range, f32 extra_radius, i32 mode,
                    i32 gizmo_first, CONTEXTOPPONENT *ctx, u32 flags) {
  memset(ctx, 0, sizeof(*ctx));
  if (gizmo_first == 0)
    ctx->object = (GameObject_s *)ObjOpponent((struct JObj *)obj, range,
                                              extra_radius, 1, mode, 1);
  if (ctx->object != NULL)
    return;
  if ((flags & 2) && ((obj->b1fc & 0x80) || gizmo_first != 0))
    ctx->blowup = GizmoBlowUpOpponent(obj, range, extra_radius, 0.0f,
                                      mode == 2 ? 3 : 4, 0, 0, 0, 0, 1, 0);
  if ((flags & 1) && ctx->blowup == NULL && gizmo_first == 0 &&
      !(mode == 2 && (obj->p54->p24->flags148 & 0x200)))
    ctx->object = (GameObject_s *)ObjOpponent((struct JObj *)obj, range,
                                              extra_radius, 1, mode, 2);
}

// GLOBAL: LEGOBATMAN 0x00962144
extern i32 g_unk00962144;
// GLOBAL: LEGOBATMAN 0x0096561c
i32 g_unk0096561c = 10;
// GLOBAL: LEGOBATMAN 0x00965620
f32 g_unk00965620 = 2.0f;

extern f32 FRAMETIME;
struct nuvec_s;
extern void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags,
                                  i32 b);
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage,
              i32 flags, i32 probe, i32 ignored);
struct GIZMOBLOWUP_s;

i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 a, i32 b, i32 damage,
                      GameObject_s *obj, i32 c);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32);
i32 GameAudio_GetPlrSfxBits(void *object_ptr);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

// GLOBAL: LEGOBATMAN 0x009604d0
extern i32 LEGOCONTEXT_WEAPONIN;

// GLOBAL: LEGOBATMAN 0x009604d4
extern i32 LEGOCONTEXT_WEAPONOUT;
struct CHARCONTEXTINFO_s;
extern CHARCONTEXTINFO_s *CInfo;
f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);

i32 FaceOpponent(GameObject_s *object, nuvec_s *position);
f32 SeekLinearF(f32 current, f32 target, f32 step);
i32 ObjHitObj_Flags(GameObject_s *object);

f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);
i32 CurrentAnim(ANIMPACKET_s *packet);

struct Unk63a200Ent;
struct SGO_Action_s;
extern SGO_Action_s *g_unk00942cb0;
void NewRumble(nupad_s *pad, f32 strength, i32);
i32 ObjOpponentStillThere(GameObject_s *object, GameObject_s *opponent,
                          f32 range);
unsigned __int64 Cheats_CheckFlags(unsigned __int64 flags);

// GLOBAL: LEGOBATMAN 0x00ace08c
extern i32 WeaponInOut_NoAIJediSfx;

static __forceinline void FastWeaponOutSfx(GameObject_s *object) {
  if (object->weapon_scale_state == 1)
    return;
  i32 current_animation = CurrentAnim((ANIMPACKET_s *)((u8 *)object + 8));
  if (current_animation != -1) {
    if (((Unk_GameObject50_08_204 **)object->p50->p08)[current_animation] !=
            0 &&
        (((Unk_GameObject50_08_204 **)object->p50->p08)[current_animation]
             ->flags4 &
         0x100000) != 0)
      return;
  }
  u32 model_flags = object->p54->model_flags;
  if ((model_flags & 8) != 0) {
    if (object->b24c != -1 || WeaponInOut_NoAIJediSfx == 0) {
      GameAudio_PlaySfx(0x53, &object->collision_position,
                        GameAudio_GetPlrSfxBits(object), 1);
    }
  } else if ((model_flags & 0x80) != 0) {
    GameAudio_PlaySfx(0x5b, &object->collision_position, 0, 1);
  }
}

// GLOBAL: LEGOBATMAN 0x00ace088
extern i32 (*Fighting_WeaponOutActionFn)(GameObject_s *);
extern "C" float NuAnimEndFrame(void *animation_data);

void ResetCharacterIdle(GameObject_s *object, i32 mode, i32 animation);

static __forceinline void FastWeaponInSfx(GameObject_s *object) {
  if (object->weapon_scale_state == 2)
    return;
  i32 current_animation = CurrentAnim((ANIMPACKET_s *)((u8 *)object + 8));
  if (current_animation != -1) {
    if (((Unk_GameObject50_08_204 **)object->p50->p08)[current_animation] !=
            0 &&
        (((Unk_GameObject50_08_204 **)object->p50->p08)[current_animation]
             ->flags4 &
         0x200000) != 0)
      return;
  }
  u32 model_flags = object->p54->model_flags;
  if ((model_flags & 8) != 0) {
    if (object->b24c != -1 || WeaponInOut_NoAIJediSfx == 0) {
      GameAudio_PlaySfx(0x52, &object->collision_position,
                        GameAudio_GetPlrSfxBits(object), 1);
    }
  } else if ((model_flags & 0x80) != 0) {
    GameAudio_PlaySfx(0x5a, &object->collision_position, 0, 1);
  }
}

extern i32 g_unk00960480;
extern u32 g_unk0095f72c;

struct Unk0063a2f0Def {
  char pad0[0x13c];
  u32 flags;
};
struct Unk0063a2f0Inner {
  char pad0[0x24];
  Unk0063a2f0Def *def;
};
struct Unk0063a2f0Obj {
  char pad0[0x54];
  Unk0063a2f0Inner *inner;
  char pad58[0x9db - 0x58];
  i8 b9db;
  char pad9dc[3];
  u8 b9df;
};
extern i32 g_unk009604a8;

u32 ObjBlocking(GameObject_s *object);
struct Unk0063a2a0Obj {
  char pad0[0x80];
  nuvec_s v80;
  char pad8c[0x9a8 - 0x8c];
  void *p9a8;
};

struct Unk63a200Sys {
  char pad0[8];
  i32 count;
};
struct Unk63a200Fl {
  char pad0[0xc];
  i32 *flags;
};
struct Unk63a200Obj {
  char pad0[0x50];
  Unk63a200Fl *p50;
  char pad54[0x9d0 - 0x54];
  i16 s9d0;
  char pad9d2[0x12fc - 0x9d2];
  i16 s12fc;
};
struct APICHARSYS_s;
// GLOBAL: LEGOBATMAN 0x00a94740
extern APICHARSYS_s *apicharsys;

// GLOBAL: LEGOBATMAN 0x00ace084
extern i32 (*Fighting_WeaponInActionFn)(GameObject_s *);

struct Unk0063a360Obj {
  char pad0[0x50];
  void *model;           // 0x50
  Unk0063a2f0Inner *p54; // 0x54
  char pad58[2];
  u16 facing; // 0x5a
  char pad5c[0x80 - 0x5c];
  nuvec_s v80; // 0x80
  char pad8c[0xac - 0x8c];
  f32 radius; // 0xac
  char padb0[0x1dc - 0xb0];
  f32 bounds_radius; // 0x1dc
  char pad1e0[0x9a8 - 0x1e0];
  Unk0063a360Obj *force_target; // 0x9a8
  char *blowup;                 // 0x9ac
  char pad9b0[0x9d0 - 0x9b0];
  i16 s9d0; // 0x9d0
  char pad9d2[0x9db - 0x9d2];
  i8 b9db; // 0x9db
  char pad9dc[3];
  u8 b9df; // 0x9df
  char pad9e0[0x1440 - 0x9e0];
  f32 velocity_x; // 0x1440
  f32 f1444;
  f32 velocity_z; // 0x1448
};
extern i32 g_unk0096049c;
extern "C" f32 NuFsqrt(f32 f);

struct Unk0063a5a0View {
  char pad0[0x80];
  nuvec_s v80;
  char pad8c[0x9a8 - 0x8c];
  void *p9a8;
  char pad9ac[0x9e4 - 0x9ac];
  u32 f9e4;
  char pad9e8[0x131e - 0x9e8];
  u8 b131e;
  u8 b131f;
};
i32 Player_HasDoubleWeaponDamage(GameObject_s *object);
void FUN_005a0300(i32 sfx_id, char *obj, nuvec_s *position, i32 unused);
// GLOBAL: LEGOBATMAN 0x00ace090
extern i32 (*g_unk00ace090)(char *);

i32 CollectMatching(Unk5e7600Obj *obj, Unk5e7600Ent *ents, i32 n, u32 mask,
                    i16 *out, i32 max);

struct Unk63acd0Inner {
  char pad0[0x14e];
  u8 b14e;
};
struct Unk63acd0Link {
  char pad0[0x24];
  Unk63acd0Inner *p24;
};
struct Unk63acd0Obj {
  char pad0[0x50];
  Unk5e7600Obj *p50;
  Unk63acd0Link *p54;
};

struct Unk63a750Anim {
  u8 pad0[0xa];
  u8 locator;
};
struct Unk63a750Model {
  u8 pad0[8];
  Unk63a750Anim **anims;
};
struct Unk63a750CharData {
  u8 pad0[0xb0];
  f32 movement_speed; // 0xb0
  u8 padb4[0x13c - 0xb4];
  u32 flags13c;
  u8 pad140[0x148 - 0x140];
  u32 flags148;
  u8 pad14c[0x1b4 - 0x14c];
  u16 sfx;
};
struct Unk63a750Def {
  u8 pad0[4];
  u32 flags4;
  u8 pad8[0x24 - 8];
  Unk63a750CharData *data;
};
struct Unk63a750Blowup {
  u8 pad0[0x58];
  nuvec_s mid_position; // 0x58
  u8 pad64[0x68 - 0x64];
  f32 min_y; // 0x68
  u8 pad6c[0x74 - 0x6c];
  f32 max_y; // 0x74
  u8 pad78[0xa0 - 0x78];
  u32 status; // 0xa0
};
struct Unk63a750Obj {
  u8 pad0[0x50];
  Unk63a750Model *model; // 0x50
  Unk63a750Def *def;     // 0x54
  u8 pad58[0x5a - 0x58];
  u16 facing; // 0x5a
  u8 pad5c[0x68 - 0x5c];
  f32 velocity_x; // 0x68
  u8 pad6c[0x70 - 0x6c];
  f32 velocity_z; // 0x70
  u8 pad74[0x80 - 0x74];
  nuvec_s position; // 0x80
  u8 pad8c[0xa4 - 0x8c];
  f32 scale; // 0xa4
  u8 pada8[0x17c - 0xa8];
  f32 min_y; // 0x17c
  u8 pad180[0x188 - 0x180];
  f32 max_y; // 0x188
  u8 pad18c[0x1fc - 0x18c];
  u32 flags; // 0x1fc
  u8 pad200[0x24c - 0x200];
  i8 player_index; // 0x24c
  u8 pad24d[0x257 - 0x24d];
  u8 b257;
  u8 pad258[0x9ac - 0x258];
  Unk63a750Blowup *blowup; // 0x9ac
  u8 pad9b0[0x9d0 - 0x9b0];
  i16 context_animation; // 0x9d0
  u8 pad9d2[0x9da - 0x9d2];
  u8 multiplier_count; // 0x9da
  i8 context;          // 0x9db
  u8 pad9dc[0x9df - 0x9dc];
  u8 movement_state; // 0x9df
  u8 pad9e0[0x9e4 - 0x9e0];
  u32 context_flags; // 0x9e4
  u8 pad9e8[0xb88 - 0x9e8];
  Unk63a750Anim *pb88;
  u8 padb8c[0x112c - 0xb8c];
  nupad_s **pad; // 0x112c
  u8 pad1130[0x1310 - 0x1130];
  u32 runtime_flags; // 0x1310
  u8 pad1314[0x1327 - 0x1314];
  u8 attack_locator; // 0x1327
  u8 pad1328[0x1410 - 0x1328];
  u32 f1410;
  u8 pad1414[0x1534 - 0x1414];
  f32 f1534;
  u8 pad1538[0x15b0 - 0x1538];
  u16 w15b0;
};
struct Obj005dfb50;

i32 CannotKill(Obj005dfb50 *obj);
void AlertSurroundingCreatures(GameObject_s *object, nuvec_s *pos, int flag);
void HitRumble(GameObject_s *object);

i32 ObjOpponentStillThere(GameObject_s *object, GameObject_s *opponent,
                          f32 gap);

void GameCam_HitJudder(void);
void ScoreMultiplier_IncrementMultiplier(GameObject_s *object, i32 amount,
                                         i32 max, f32 time);
void ScoreMultiplier_DrawGameMessage(GameObject_s *object, GameObject_s *other);
// GLOBAL: LEGOBATMAN 0x009604ac
extern i32 g_unk009604ac;
extern i32 (*g_unk00ace0a0)(Unk63a750Obj *, Unk63a750Obj *);
// GLOBAL: LEGOBATMAN 0x00ace0a4
extern void *g_unk00ace0a4;
extern void (*g_unk00ace0a8)(Unk63a750Obj *, Unk63a750Obj *);
// GLOBAL: LEGOBATMAN 0x00ace0ac
extern i32 g_unk00ace0ac;
// GLOBAL: LEGOBATMAN 0x00ace0b0
extern i32 g_unk00ace0b0;
// GLOBAL: LEGOBATMAN 0x009364b8
extern u16 id_CROCODILE;
// GLOBAL: LEGOBATMAN 0x00ac7454
extern i32 g_unk00ac7454;
// GLOBAL: LEGOBATMAN 0x00ab3994
extern u8 *g_unk00ab3994;

extern i32 g_unk009605b0;
i32 GizmoBlowUp_Hit(GameObject_s *obj, nuvec_s *points, i32 count, f32 radius,
                    nuvec_s *minimum, nuvec_s *maximum, struct bolt_s *bolt_ptr,
                    i32 as_bolt, u8 *hit_flags);

// FUNCTION: LEGOBATMAN 0x006394f0
i32 FaceOpponent(GameObject_s *object, nuvec_s *position) {
  if (position == 0) {
    GameObject_s *target = object->force_target;
    if (target != 0) {
      if (!(target->flags1fc & 1) || !(target->flags1fc & 0x1000)) {
        return 0;
      }
      if (target->b257 != 0) {
        return 0;
      }
      position = &target->position;
    } else {
      if (object->blowup_target == 0) {
        return 0;
      }
      position = &object->blowup_target->mid_position;
    }
  }
  if (position != 0) {
    object->movement_facing_angle = NuAtan2D(position->x - object->position.x,
                                             position->z - object->position.z);
    return 1;
  }
  return 0;
}

extern nuvec_s v001;

// FUNCTION: LEGOBATMAN 0x00639580
i32 ObjOpponentStillThere(GameObject_s *object, GameObject_s *opponent,
                          f32 gap) {
  nuvec_s forward;
  nuvec_s difference;
  f32 distance;
  f32 dot;
  f32 radius;
  f32 radius_squared;
  if (object->force_target == 0) {
    return 0;
  }
  NuVecRotateY(&forward, &v001, object->movement_angle);
  distance = NuVecDistSqr(&opponent->position, &object->position, &difference);
  dot = forward.x * difference.x + forward.z * difference.z;
  if ((!object->facing_reversed && dot >= 0.0f) ||
      (object->facing_reversed && dot <= 0.0f)) {
    radius = object->radius + opponent->radius;
    radius += gap;
    radius_squared = radius * radius;
    if (distance < radius_squared) {
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00639670
void SetWeaponOut(GameObject_s *object) {
  if (g_unk00962144 == 0) {
    char context = object->character_context;
    if (context != -1 &&
        (context == LEGOCONTEXT_WEAPONIN || context == LEGOCONTEXT_WEAPONOUT)) {
      object->character_context = -1;
    }
    object->weapon_scale = 1.0f;
    object->flags130c |= 0x80000;
    object->weapon_scale_state = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006396c0
void FastWeaponOut(GameObject_s *object, i32 force_sound) {
  if (g_unk00962144 == 0) {
    char context = object->character_context;
    if (context != -1 &&
        (context == LEGOCONTEXT_WEAPONIN || context == LEGOCONTEXT_WEAPONOUT)) {
      object->character_context = -1;
    }
    if (force_sound != 0 && object->weapon_scale == 0.0f)
      FastWeaponOutSfx(object);
    object->weapon_scale_rate = 5.0f;
    object->weapon_scale_state = 1;
  }
}

// FUNCTION: LEGOBATMAN 0x006397b0

void SlowWeaponOut(GameObject_s *object) {
  i32 action;
  f32 end;
  f32 start;
  f32 finish;
  if (g_unk00962144 == 0) {
    if (LEGOCONTEXT_WEAPONOUT != -1 && Fighting_WeaponOutActionFn != NULL) {
      action = Fighting_WeaponOutActionFn(object);
      if (action != -1 && ((void **)object->p50->p0c)[action] != NULL) {
        end = NuAnimEndFrame(((void **)object->p50->p0c)[action]);
        start = AnimListFrame((CHARACTERMODEL_s *)object->p50, action, 0);
        if (start < 1.0f) {
          start = 1.0f;
        }
        if (start >= 1.0f && start < end) {
          finish = AnimListFrame((CHARACTERMODEL_s *)object->p50, action, 1);
          if (finish > end) {
            finish = end;
          }
          if (finish > start) {
            object->character_context = (i8)LEGOCONTEXT_WEAPONOUT;
            object->context_animation = (i16)action;
            object->context_timer =
                AnimDuration(object->character_id, (i16)action, 0.0f, 0.0f, 1);
            object->weapon_scale = 0.0f;
            return;
          }
        }
      }
    }
    FastWeaponOut(object, 1);
  }
}

// FUNCTION: LEGOBATMAN 0x00639900
void WeaponOutCode(GameObject_s *object) {
  f32 start;
  f32 end;
  f32 *time;
  if (g_unk00962144 != 0 || LEGOCONTEXT_WEAPONOUT == -1 ||
      object->character_context != LEGOCONTEXT_WEAPONOUT) {
    return;
  }
  if (object->p112c->input_magnitude > 0.0f &&
      (*((u8 *)object->p54->p24 + 0x147) & 1) == 0) {
    if (object->weapon_scale == 0.0f && object->weapon_scale_state != 1) {
      FastWeaponOut(object, 0);
    }
    object->character_context = -1;
    return;
  }
  if ((((u8 *)object)[0x39] &&
       *(i16 *)((u8 *)object + 0x3c) != object->context_animation) ||
      (!((u8 *)object)[0x39] &&
       *(i16 *)((u8 *)object + 0x3e) != object->context_animation)) {
    object->weapon_scale = 0.0f;
    return;
  }
  start = AnimListFrame((CHARACTERMODEL_s *)object->p50,
                        object->context_animation, 0);
  object->context_timer -= FRAMETIME;
  if (object->context_timer <= 0.0f) {
    object->character_context = -1;
    if (object->weapon_scale != 0.0f) {
      return;
    }
  } else {
    if (object->weapon_scale != 0.0f || object->weapon_scale_state == 1 ||
        object->requested_anim != object->context_animation) {
      return;
    }
    time = ((u8 *)object)[0x39] ? (f32 *)((u8 *)object + 0x1c)
                                : (f32 *)((u8 *)object + 8);
    if (!(*time >= start)) {
      return;
    }
  }
  end = AnimListFrame((CHARACTERMODEL_s *)object->p50,
                      object->context_animation, 1);
  object->weapon_scale_state = 1;
  object->weapon_scale_rate =
      1.0f / AnimDuration(object->character_id, object->context_animation,
                          start, end, 0);
  if ((object->p54->model_flags & 8) != 0) {
    if (object->b24c != -1 || WeaponInOut_NoAIJediSfx == 0) {
      GameAudio_PlaySfx(0x53, &object->collision_position,
                        GameAudio_GetPlrSfxBits(object), 1);
    }
  } else {
    GameAudio_PlaySfx(0x5b, &object->collision_position, 0, 1);
  }
  ResetCharacterIdle(object, 1, object->s162c);
}

// FUNCTION: LEGOBATMAN 0x00639b10
void KeepWeaponOut(GameObject_s *object) {
  if (g_unk00962144 == 0) {
    object->weapon_scale = 1.0f;
    object->flags130c |= 0x80000;
    object->weapon_scale_state = 0;
    object->flags140c |= 0x100;
  }
}

// FUNCTION: LEGOBATMAN 0x00639b50
void SetWeaponIn(GameObject_s *object) {
  if (g_unk00962144 == 0) {
    char context = object->character_context;
    if (context != -1 &&
        (context == LEGOCONTEXT_WEAPONIN || context == LEGOCONTEXT_WEAPONOUT)) {
      object->character_context = -1;
    }
    object->weapon_scale = 0.0f;
    object->flags130c &= ~0x80000;
    object->weapon_scale_state = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00639ba0
void FastWeaponIn(GameObject_s *object, i32 force_sound) {
  if (g_unk00962144 == 0) {
    char context = object->character_context;
    if (context != -1 &&
        (context == LEGOCONTEXT_WEAPONIN || context == LEGOCONTEXT_WEAPONOUT)) {
      object->character_context = -1;
    }
    if (force_sound != 0 && object->weapon_scale == 1.0f)
      FastWeaponInSfx(object);
    object->weapon_scale_rate = 5.0f;
    object->weapon_scale_state = 2;
  }
}

// FUNCTION: LEGOBATMAN 0x00639c90
void SlowWeaponIn(GameObject_s *object) {
  i32 action;
  f32 end;
  f32 start;
  f32 finish;
  if (g_unk00962144 == 0) {
    if (LEGOCONTEXT_WEAPONIN != -1) {
      action = -1;
      if (Fighting_WeaponInActionFn != NULL) {
        action = Fighting_WeaponInActionFn(object);
      }
      if (((void **)object->p50->p0c)[action] != NULL) {
        end = NuAnimEndFrame(((void **)object->p50->p0c)[action]);
        start = AnimListFrame((CHARACTERMODEL_s *)object->p50, action, 0);
        if (start < 1.0f) {
          start = 1.0f;
        }
        if (start >= 1.0f && start < end) {
          finish = AnimListFrame((CHARACTERMODEL_s *)object->p50, action, 1);
          if (finish > end) {
            finish = end;
          }
          if (finish > start) {
            object->character_context = (i8)LEGOCONTEXT_WEAPONIN;
            object->context_animation = (i16)action;
            object->context_timer =
                AnimDuration(object->character_id, (i16)action, 0.0f, 0.0f, 1);
            object->weapon_scale = 1.0f;
            return;
          }
        }
      }
    }
    FastWeaponIn(object, 1);
  }
}

// FUNCTION: LEGOBATMAN 0x00639dd0
void WeaponInCode(GameObject_s *object) {
  f32 start;
  f32 left;
  f32 *time;
  if (g_unk00962144 != 0 || LEGOCONTEXT_WEAPONIN == -1 ||
      object->character_context != LEGOCONTEXT_WEAPONIN) {
    return;
  }
  if (object->p112c->input_magnitude > 0.0f &&
      (*((u8 *)object->p54->p24 + 0x147) & 1) == 0) {
    if (object->weapon_scale == 1.0f && object->weapon_scale_state != 2) {
      FastWeaponIn(object, 0);
    }
    object->character_context = -1;
    return;
  }
  if ((((u8 *)object)[0x39] &&
       *(i16 *)((u8 *)object + 0x3c) != object->context_animation) ||
      (!((u8 *)object)[0x39] &&
       *(i16 *)((u8 *)object + 0x3e) != object->context_animation)) {
    object->weapon_scale = 1.0f;
    return;
  }
  start = AnimListFrame((CHARACTERMODEL_s *)object->p50,
                        object->context_animation, 0);
  left = object->context_timer - FRAMETIME;
  object->context_timer = left;
  if (left <= 0.0f) {
    object->character_context = -1;
    if (object->weapon_scale != 1.0f) {
      return;
    }
  } else {
    if (object->weapon_scale != 1.0f || object->weapon_scale_state == 2 ||
        object->requested_anim != object->context_animation) {
      return;
    }
    time = ((u8 *)object)[0x39] ? (f32 *)((u8 *)object + 0x1c)
                                : (f32 *)((u8 *)object + 8);
    if (!(*time >= start)) {
      return;
    }
  }
  f32 end = AnimListFrame((CHARACTERMODEL_s *)object->p50,
                          object->context_animation, 1);
  object->weapon_scale_state = 2;
  object->weapon_scale_rate =
      1.0f / AnimDuration(object->character_id, object->context_animation,
                          start, end, 0);
  if ((object->p54->model_flags & 8) != 0) {
    if (object->b24c != -1 || WeaponInOut_NoAIJediSfx == 0) {
      GameAudio_PlaySfx(0x52, &object->collision_position,
                        GameAudio_GetPlrSfxBits(object), 1);
    }
  } else {
    GameAudio_PlaySfx(0x5a, &object->collision_position, 0, 1);
  }
  ResetCharacterIdle(object, 1, object->s162c);
}

// FUNCTION: LEGOBATMAN 0x00639fe0
void FUN_00639fe0(GameObject_s *object) {
  if (g_unk00962144 != 0) {
    return;
  }
  object->flags130c &= ~0x80000;
  object->weapon_scale = 0.0f;
  object->flags140c &= ~0x100;
  object->weapon_scale_state = 0;
}

// FUNCTION: LEGOBATMAN 0x0063a020
void FUN_0063a020(GameObject_s *object) {
  if (g_unk00962144 != 0) {
    return;
  }
  char context = object->character_context;
  if (context != -1 &&
      (context == LEGOCONTEXT_WEAPONOUT || context == LEGOCONTEXT_WEAPONIN)) {
    return;
  }
  i32 anim = CurrentAnim((ANIMPACKET_s *)((u8 *)object + 8));
  if (anim == -1) {
    return;
  }
  if (((Unk_GameObject50_08_204 **)object->p50->p08)[anim] == 0) {
    return;
  }
  u32 f = ((Unk_GameObject50_08_204 **)object->p50->p08)[anim]->flags4;
  if (f & 0x100000) {
    if (!(object->weapon_scale > 0.0f)) {
      return;
    }
    if (*((u8 *)object + 0x38) & 4) {
      if (*((u8 *)object + 0x39) != 0) {
        FastWeaponIn(object, 0);
        return;
      }
    } else if (object->weapon_scale_state == 2) {
      return;
    }
    SetWeaponIn(object);
  } else if (f & 0x200000) {
    if (!(object->weapon_scale < 1.0f)) {
      return;
    }
    if (*((u8 *)object + 0x38) & 4) {
      if (*((u8 *)object + 0x39) != 0) {
        FastWeaponOut(object, 0);
        return;
      }
    } else if (object->weapon_scale_state == 1) {
      return;
    }
    SetWeaponOut(object);
  }
}

// FUNCTION: LEGOBATMAN 0x0063a110
void FUN_0063a110(GameObject_s *o) {
  if (g_unk00962144 != 0) {
    return;
  }
  switch (o->weapon_scale_state) {
  case 1:
    o->weapon_scale =
        SeekLinearF(o->weapon_scale, 1.0f, o->weapon_scale_rate * FRAMETIME);
    if (o->weapon_scale >= 1.0f) {
      o->flags130c |= 0x80000;
      o->weapon_scale_state = 0;
    }
    break;
  case 2:
    o->weapon_scale =
        SeekLinearF(o->weapon_scale, 0.0f, o->weapon_scale_rate * FRAMETIME);
    if (o->weapon_scale <= 0.0f) {
      o->flags130c &= ~0x80000;
      o->weapon_scale_state = 0;
    }
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x0063a200
i32 NewBlockAction(Unk63a200Obj *obj) {
  i32 list[3];
  i32 n = 0;
  i32 i;
  for (i = 0; n < 3 && i < ((Unk63a200Sys *)apicharsys)->count; i++) {
    if ((((Unk63a200Ent *)g_unk00942cb0)[i].flags & 8) &&
        obj->p50->flags[i] != 0) {
      list[n] = i;
      n++;
    }
  }
  if (n == 0)
    return 0;
  i32 v;
  if (n > 1) {
    do {
      v = list[qrand() / (0xffff / n + 1)];
    } while (v == obj->s12fc);
  } else {
    v = list[0];
  }
  obj->s12fc = (i16)v;
  obj->s9d0 = (i16)v;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0063a2a0
void FUN_0063a2a0(Unk0063a2a0Obj *obj) {
  if (obj->p9a8 != NULL && ObjBlocking((GameObject_s *)obj->p9a8) != 0) {
    GameAudio_PlaySfx(0x54, &obj->v80, GameAudio_GetPlrSfxBits(obj->p9a8), 0);
  }
}

// FUNCTION: LEGOBATMAN 0x0063a2f0
i32 FUN_0063a2f0(Unk0063a2f0Obj *obj) {
  i32 id = obj->b9db;
  if ((((Unk0063a2f0Slot *)CInfo)[id].flags & 0x10000) != 0) {
    return 1;
  }
  if (g_unk0096049c != -1 && id == g_unk0096049c && obj->b9df == 3) {
    return 1;
  }
  if ((obj->inner->def->flags & 0x8000) && g_unk009604a8 != 0 &&
      id == g_unk009604a8) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0063a360
i32 StepBackFromTarget(Unk0063a360Obj *object) {
  nuvec_s *target_position;
  char *blowup = object->blowup;
  f32 inner_distance;
  f32 outer_distance;
  f32 speed;
  f32 distance_squared;
  f32 blend;
  if (blowup != 0) {
    target_position = (nuvec_s *)(blowup + 0x58);
    if (g_unk009604a8 != -1 && object->b9db == g_unk009604a8) {
      inner_distance = object->radius * 1.75 + *(f32 *)(blowup + 0xb4);
      outer_distance = object->radius * 2.25 + *(f32 *)(blowup + 0xb4);
    } else if (g_unk0096049c != -1 && object->b9db == g_unk0096049c &&
               object->b9df == 3) {
      inner_distance = object->radius * 0.75 + *(f32 *)(blowup + 0xb4);
      outer_distance = object->radius * 2.25 + *(f32 *)(blowup + 0xb4);
    } else {
      inner_distance = object->radius * 0.75 + *(f32 *)(blowup + 0xb4);
      outer_distance = object->radius * 1.25 + *(f32 *)(blowup + 0xb4);
    }
  } else {
    if ((object->p54->def->flags & 0x8000) == 0 || object->force_target == 0) {
      return 0;
    }
    if ((g_unk009604a8 == -1 || object->b9db != g_unk009604a8) &&
        (g_unk0096049c == -1 || object->b9db != g_unk0096049c ||
         object->b9df != 3)) {
      return 0;
    }
    target_position = &object->force_target->v80;
    inner_distance =
        object->bounds_radius * 1.75 + object->force_target->bounds_radius;
    outer_distance =
        object->bounds_radius * 2.25 + object->force_target->bounds_radius;
  }
  if (target_position == 0) {
    return 0;
  }
  speed = AnimSpeedZ((CHARACTERMODEL_s *)object->model, object->s9d0);
  if (speed == 0.0f) {
    return 0;
  }
  distance_squared = NuVecXZDistSqr(&object->v80, target_position, 0);
  if (distance_squared >= outer_distance * outer_distance) {
    return 0;
  }
  if (inner_distance * inner_distance >= distance_squared) {
    blend = 1.0f;
  } else {
    blend = 1.0f - (NuFsqrt(distance_squared) - inner_distance) /
                       (outer_distance - inner_distance);
  }
  speed = (-speed - speed) * blend + speed;
  object->velocity_x = NuSinApprox(object->facing) * speed;
  object->velocity_z = speed * NuCosApprox(object->facing);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0063a5a0
void FUN_0063a5a0(Unk0063a5a0View *o, u8 v) {
  o->f9e4 |= 0x40;
  o->b131e |= 5;
  o->b131f = v;
  if (*((u8 *)o + 0x1fc) & 0x80) {
    if (Player_HasDoubleWeaponDamage((GameObject_s *)o) != 0) {
      o->b131f += o->b131f;
    }
  }
  if (o->p9a8 != NULL && ObjBlocking((GameObject_s *)o->p9a8) != 0) {
    GameAudio_PlaySfx(0x54, &o->v80, GameAudio_GetPlrSfxBits(o->p9a8), 0);
  }
}

// FUNCTION: LEGOBATMAN 0x0063a620
void FUN_0063a620(char *obj) {
  if (g_unk00ace090 != NULL) {
    if (g_unk00ace090(obj) == 2) {
      *(f32 *)(obj + 0x1270) = 0.0f;
      *(u8 *)(obj + 0x9db) = 0xff;
    } else if (g_unk00960480 != -1 &&
               NewBlockAction((Unk63a200Obj *)obj) != 0) {
      u8 c = (u8)g_unk00960480;
      *(f32 *)(obj + 0x98c) = 0.3f;
      *(u8 *)(obj + 0x9db) = c;
      FUN_005a0300(0, obj, NULL, 1);
    } else {
      *(u8 *)(obj + 0x9db) = 0xff;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0063a690
void FUN_0063a690(GameObject_s *obj_) {
  char *obj = (char *)obj_;
  if (g_unk00960480 != -1 && *(i8 *)(obj + 0x9db) == g_unk00960480) {
    if (*(f32 *)(obj + 0x98c) > 0.0f) {
      *(f32 *)(obj + 0x98c) = *(f32 *)(obj + 0x98c) - FRAMETIME;
    } else if ((*(u32 *)(*(char **)(obj + 0x112c) + 4) & g_unk0095f72c) == 0) {
      *(i8 *)(obj + 0x9db) = -1;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0063a6f0
void FUN_0063a6f0(char *obj) {
  if (g_unk00960480 != -1 && *(i8 *)(obj + 0x9db) == g_unk00960480) {
    if (*(f32 *)(obj + 0x98c) > 0.0f) {
      *(f32 *)(obj + 0x98c) = *(f32 *)(obj + 0x98c) - FRAMETIME;
    } else if ((*(u32 *)(*(char **)(obj + 0x112c) + 4) & g_unk0095f72c) == 0) {
      *(i8 *)(obj + 0x9db) = -1;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0063a750
nuvec_s *FUN_0063a750(Unk63a750Obj *attacker, Unk63a750Obj *target, f32 unused,
                      f32 gap) {
  nuvec_s *hit_position = NULL;
  i32 hit_flag = 0;
  attacker->context_flags |= 0x40;
  if ((attacker->flags & 0x80) && g_unk009604ac != -1 &&
      attacker->context == g_unk009604ac &&
      attacker->model->anims[attacker->context_animation] != NULL) {
    attacker->attack_locator =
        attacker->model->anims[attacker->context_animation]->locator;
  }

  if (target != NULL) {
    if ((target->flags & 1) && (target->flags & 0x1000) && target->b257 == 0 &&
        !(attacker->max_y < target->min_y) &&
        !(attacker->min_y > target->max_y)) {
      if (g_unk00960480 != -1 && target->context == g_unk00960480) {
        NewBlockAction((Unk63a200Obj *)target);
        hit_position = &target->position;
        if (g_unk00ace0a8 != NULL) {
          g_unk00ace0a8(attacker, target);
        }
      } else if ((target->flags & 0x80) &&
                 ((g_unk009604ac != -1 && target->context == g_unk009604ac &&
                   !(attacker->def->flags4 & 0x40000000)) ||
                  (g_unk0096049c != -1 && target->context == g_unk0096049c &&
                   attacker->movement_state == 3))) {
      } else if (ObjOpponentStillThere((GameObject_s *)attacker,
                                       (GameObject_s *)target, gap)) {
        i32 damage = 1;
        if (g_unk00ace0a0 != NULL) {
          damage = g_unk00ace0a0(attacker, target);
        }
        if (damage != -1 && Cheats_CheckFlags(0x800) != 0) {
          damage *= 2;
        }
        if (target->player_index == -1 &&
            (attacker->def->data->flags13c & 0x800000)) {
          damage = -1;
        }
        if (attacker->w15b0 == id_CROCODILE) {
          damage = 2;
        }
        if (!(((Unk0063a2f0Slot *)CInfo)[target->context].flags & 0x80)) {
          if (!ObjBlocking((GameObject_s *)target) &&
              !CannotKill((Obj005dfb50 *)target)) {
            if (attacker->def->data->sfx != 0xffff) {
              GameAudio_PlaySfxById((i16)attacker->def->data->sfx,
                                    &target->position, 0, 0);
              g_unk00ac7454 = 1;
            }
            ObjHitObj((GameObject_s *)attacker, (GameObject_s *)target, damage,
                      ObjHitObj_Flags((GameObject_s *)attacker) | 0x40, 0, 1);
          } else {
            HitRumble((GameObject_s *)attacker);
            HitRumble((GameObject_s *)target);
            if (!(((Unk0063a2f0Slot *)CInfo)[target->context].flags &
                  0x80000000)) {
              target->facing =
                  NuAtan2D(attacker->position.x - target->position.x,
                           attacker->position.z - target->position.z);
            }
          }
          hit_position = &target->position;
        }
        if (!(target->flags & 2)) {
          f32 impulse = target->def->data->movement_speed;
          if (attacker->scale > 1.0f) {
            impulse /= attacker->scale;
          }
          u16 angle = attacker->facing;
          if (attacker->context_flags & 0x80) {
            angle += 0x8000;
          }
          target->velocity_x += NuSinApprox(angle) * impulse;
          target->velocity_z += NuCosApprox(angle) * impulse;
        }
        if ((attacker->flags & 0x80) && target->player_index == -1 &&
            !(target->f1534 > 0.0f) && !(target->f1410 & 0x4000000) &&
            ((g_unk00ace0ac && (attacker->def->data->flags148 & 0x100000)) ||
             (g_unk00ace0b0 && (attacker->def->data->flags148 & 0x200000)))) {
          if (attacker->multiplier_count < 0xff) {
            attacker->multiplier_count++;
          }
          if (attacker->multiplier_count > 1 || attacker->pb88->locator > 1) {
            ScoreMultiplier_IncrementMultiplier((GameObject_s *)attacker, 1,
                                                g_unk0096561c, g_unk00965620);
          }
          hit_flag = 1;
          if (g_unk00ab3994 != NULL &&
              attacker->multiplier_count > *g_unk00ab3994) {
            *g_unk00ab3994 = attacker->multiplier_count;
          }
          ScoreMultiplier_DrawGameMessage((GameObject_s *)attacker,
                                          (GameObject_s *)target);
        }
      } else if (attacker->def->data->sfx != 0xffff) {
        GameAudio_PlaySfxById((i16)attacker->def->data->sfx,
                              &attacker->position, 0, 0);
      }
    }
  } else {
    Unk63a750Blowup *blowup = attacker->blowup;
    if (blowup != NULL && !(blowup->status & 1) && (blowup->status & 0x4000) &&
        (blowup->status & 0x800000) && !(attacker->max_y < blowup->min_y) &&
        !(attacker->min_y > blowup->max_y)) {
      AlertSurroundingCreatures((GameObject_s *)attacker, &attacker->position,
                                1);
      hit_position = &attacker->blowup->mid_position;
      if (GizmoBlowupBlowup((GIZMOBLOWUP_s *)attacker->blowup, 1, 1, 1, NULL,
                            1)) {
        NewBuzzFrames((nupad_s *)(*attacker->pad), 2, 0);
      }
      NewRumble(*attacker->pad, 0.25f, 0);
    }
  }

  if (attacker->movement_state == 1 && hit_flag == 0) {
    attacker->multiplier_count = 0;
  }
  if (hit_position != NULL) {
    attacker->runtime_flags |= 0x800;
    if (attacker->flags & 0x80) {
      GameCam_HitJudder();
    }
  } else {
    attacker->runtime_flags &= ~0x800;
  }
  if ((*(void (*(*))(Unk63a750Obj *, nuvec_s *))&g_unk00ace0a4) != NULL) {
    (*(void (*(*))(Unk63a750Obj *, nuvec_s *))&g_unk00ace0a4)(attacker,
                                                              hit_position);
  }
  return hit_position;
}

// FUNCTION: LEGOBATMAN 0x0063acd0
i32 FUN_0063acd0(Unk63acd0Obj *obj, i32 idx, Unk5e7600Ent *ents, i32 n,
                 i16 *out, i32 max) {
  if (idx != -1 && n > 0 && (ents[idx].mask & 0x10) &&
      obj->p50->flags[idx] != 0) {
    i32 *flags = obj->p50->flags;
    i32 j = (idx + 1) % n;
    for (i32 k = 0; k < n; k++) {
      if ((ents[j].mask & 0x10) && flags[j] != 0 && (obj->p54->p24->b14e & 1)) {
        *out = (i16)j;
        return 1;
      }
      j = (j + 1) % n;
    }
  }
  return CollectMatching(obj->p50, ents, n, 0x10, out, max);
}

// FUNCTION: LEGOBATMAN 0x0063ad70
void FUN_0063ad70(char *obj, char *target, i32 idx) {
  f32 local[3];
  f32 zero = 0.0f;
  i32 has = (*(i32 **)(*(char **)(obj + 0x50) + 0xc))[idx] != 0;
  if (target) {
    if (*(f32 *)(obj + 0x1270) > zero) {
      i32 g = g_unk009605b0;
      if (g != -1) {
        *(f32 *)(obj + 0x1270) = zero;
        *(u8 *)(obj + 0x9db) = (u8)g;
        if (has) {
          *(i16 *)(obj + 0x9d0) = (i16)idx;
        }
      }
      *(i16 *)(obj + 0x5a) =
          (i16)NuAtan2D(*(f32 *)(target + 0x58) - *(f32 *)(obj + 0x5c),
                        *(f32 *)(target + 0x60) - *(f32 *)(obj + 0x64));
      GizmoBlowUp_Hit((GameObject_s *)obj, (nuvec_s *)local, 1,
                      *(f32 *)(obj + 0x1dc) * 2.0f, (nuvec_s *)(obj + 0x178),
                      (nuvec_s *)(obj + 0x184), 0, 4, 0);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0063ae50
void Unk_0063ae50(void) {}
