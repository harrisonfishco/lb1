// gameapi/unk_00659900.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../batman/worldinfo_type_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec_api.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gamecamera_unk.h"
#include "gamemsg_unk.h"
#include "gameobject_unk.h"
#include "gamepads_unk.h"
#include "gizobstacle_unk.h"
#include "spinner_unk.h"
#include "timer_unk.h"
#include <stdlib.h>

typedef void *(*Unk00659c90Fn)(void *, void *);
struct Unk65a0d0Entry {
  f32 timer;      // 0x00
  nuvec_s pos;    // 0x04
  nuvec_s normal; // 0x10
  i32 plat_id;    // 0x1c
  void *obstacle; // 0x20
  u16 angle;      // 0x24
  char pad26[0x28 - 0x26];
};

i32 g_unk009665c4 = 4;
Unk00659c90Fn g_unk00ad0d58 = {0};
Unk65a0d0Entry g_unk65a0d0_entries[2] = {0};

static f32 NuFabs(f32 f);
static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct Unk0065a070Entry {
  f32 a;
  f32 b;
  f32 c;
  f32 d;
  char pad[0x18];
};
struct Unk65a0d0Entry;

extern double g_unk00851078;

extern i32 obstacle_gizmotype_id;
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
struct GIZMO_s;
struct GIZMOSYS_s;
GIZMO_s *GizmoFindByData(GIZMOSYS_s *sys, i32 type_id, void *data);
i32 GizmoGetOutput(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 a, i32 b);

struct Unk659be0Inner {
  char pad0[0x84];
  u32 flags;
};
extern i32 g_unk0095f4b4;
i32 FUN_006599f0(GameObject_s *obj, i32 *out_angle, i32 *out_type,
                 i32 *out_diff, i32 force);

struct Unk6599f0Climb {
  u32 flags;
  char pad4[0x1c - 4];
};
extern i32 g_unk0095f4bc;
extern i32 g_unk0095f4b8;
extern i16 g_unk00960928;
extern i16 g_unk0096092c;
extern struct TERRSURFACE_s SurfaceTypes[32];
i32 ClimbType_Allowed(void *obj, u32 type);
struct GameObject_s;
struct GAMEPAD_s;
u16 GamePad_InputAngle(GameObject_s *object, GAMEPAD_s *pad);
i32 RotDiff(u16 current, u16 target);

i32 FUN_006599f0(GameObject_s *o, i32 *out_angle, i32 *out_type, i32 *out_diff,
                 i32 force) {
  GameObject_s *obj = o;
  i32 pushing_obstacle;
  i32 difference;
  u16 input_angle;
  u16 angle;
  if ((g_unk0095f4bc != -1 && obj->character_context == g_unk0095f4bc) ||
      (g_unk0095f4b8 != -1 && obj->character_context == g_unk0095f4b8) ||
      (g_unk0095f49c != -1 && obj->character_context == g_unk0095f49c &&
       obj->action_movement_state == 9)) {
    pushing_obstacle = 1;
  } else {
    pushing_obstacle = 0;
  }
  if (((u8)obj->b24c != 0xff || (obj->flags1414 & 0xc0000)) &&
      (obj->p112c->input_magnitude > 0.0f || pushing_obstacle) &&
      obj->contact_count &&
      ClimbType_Allowed(obj, obj->contact_material[0]) == 0 &&
      !(obj->contact_material[0] >= 0 && obj->contact_material[0] < 0x20 &&
        (((Unk6599f0Climb *)ClimbTypes)[obj->contact_material[0]].flags &
         0x800000)) &&
      NuFabs(obj->contact_normal.y) < NuSinApprox(0x78e3)) {
    input_angle = pushing_obstacle ? obj->movement_facing_angle
                                   : GamePad_InputAngle(obj, obj->p112c);
    angle = NuAtan2D(obj->contact_normal.x, obj->contact_normal.z);
    difference = RotDiff(input_angle, angle);
    if (out_diff != NULL) {
      *out_diff = difference;
    }
    if (force || (difference = abs(difference)) > 0x4e38 ||
        (difference > 0x1555 && (u16)obj->context_animation != 0xffff &&
         ((u16)obj->context_animation == (u16)g_unk0096092c ||
          (u16)obj->context_animation == (u16)g_unk00960928))) {
      if (out_angle != NULL) {
        *(u16 *)out_angle = angle;
      }
      if (out_type != NULL) {
        *out_type = obj->contact_material[0];
      }
      return 1;
    }
  }
  if (out_type != NULL) {
    *out_type = -1;
  }
  return 0;
}

void FUN_00659be0(GameObject_s *obj) {
  i32 base;
  if (FUN_006599f0(obj, &base, 0, 0, 0)) {
    i32 v = 0;
    if (obj->context_object && g_unk0095f4b4 != -1 &&
        obj->character_context == g_unk0095f4b4) {
      u32 fl = ((Unk659be0Inner *)obj->context_object)->flags;
      if (fl & 0x40) {
        v = g_unk009665c4;
        if (fl & 1) {
          v = -v;
        }
      }
    }
    obj->movement_facing_angle = base + ((v + 180) << 16) / 360;
  }
}

static void FUN_00659c60(GameObject_s *obj) {
  if ((obj->p54->game_character->b14c & 4) == 0) {
    obj->movement_facing_angle = obj->facing_angle = obj->movement_angle =
        obj->movement_facing_angle + 0x8000;
  }
  obj->character_context = (i8)0xff;
}

i32 FUN_00659c90(void *a, GIZOBSTACLE_s *data, void **out) {
  void **dst = out;
  if (dst == 0) {
    dst = (void **)&out;
  }
  if (g_unk00ad0d58 == 0 || (*dst = g_unk00ad0d58(a, data)) != 0) {
    if (GizmoGetOutput(
            WORLD->gizmo_sys,
            GizmoFindByData(WORLD->gizmo_sys, obstacle_gizmotype_id, data), 0,
            1) == 0 ||
        data->bc4 != 0) {
      return 1;
    }
  }
  return 0;
}

extern i16 g_unk00960924;
extern f32 FRAMETIME;
f32 PushingTowardsAngle(u16 input_angle, u16 direction);
struct CHARACTERMODEL_s;
f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);

i32 FUN_00659d10(GameObject_s *obj, u16 input) {
  u16 ang = obj->movement_facing_angle;
  obj->target_velocity.x = NuSinApprox(ang);
  obj->target_velocity.z = NuCosApprox(ang);
  u16 side = (u16)(ang + 0x4000);
  f32 a = PushingTowardsAngle(input, side);
  f32 b = PushingTowardsAngle(input, obj->movement_facing_angle);
  f32 speed;
  if (obj->p112c->input_magnitude != 0.0f) {
    f32 lim = NuSinApprox(0x6aaa);
    if (a > lim) {
      if (g_unk0096092c != -1 && obj->p50->animations[g_unk0096092c] != 0) {
        obj->context_animation = g_unk0096092c;
        speed = AnimSpeedZ(obj->p50, g_unk0096092c);
      } else {
        speed = 0.5f;
      }
      obj->context_duration = 0.0f;
    } else if (a < -lim) {
      if (g_unk00960928 != -1 && obj->p50->animations[g_unk00960928] != 0) {
        obj->context_animation = g_unk00960928;
        speed = -AnimSpeedZ(obj->p50, g_unk00960928);
      } else {
        speed = (-0.5f);
      }
      obj->context_duration = 0.0f;
    } else {
      if ((f64)b < NuSinApprox(0x5555)) {
        speed = 0.0f;
        obj->context_animation = g_unk00960924;
        obj->context_duration = obj->context_duration + FRAMETIME;
        if (obj->context_duration > 0.075f) {
          FUN_00659c60(obj);
          obj->context_duration = 0.0f;
          return 0;
        }
      } else {
        speed = 0.0f;
        obj->context_animation = g_unk00960924;
        obj->context_duration = 0.0f;
      }
    }
  } else {
    speed = 0.0f;
    obj->context_animation = g_unk00960924;
    obj->context_duration = 0.0f;
  }
  if (obj->character_context == g_unk0095f4a4 && obj->contact_count == 0) {
    FUN_00659c60(obj);
  }
  if (speed != 0.0f) {
    obj->target_velocity.x = NuSinApprox(side) * speed + obj->target_velocity.x;
    obj->target_velocity.z = NuCosApprox(side) * speed + obj->target_velocity.z;
  }
  return 0;
}

struct Unk659f80Inner {
  char pad0[0xaa];
  u8 faa;
};
struct CHARCONTEXTINFO_s;
extern CHARCONTEXTINFO_s *CInfo;
extern i32 g_unk0095f4bc;
void GameCam_Blend(struct GAMECAMERA_s *camera, f32 duration, f32 curve,
                   i32 mode);

void FUN_00659f80(GameObject_s *object) {
  GameObject_s *obj = object;
  i32 id = obj->character_context;
  if (CInfo[id].flags & 0x2000) {
    if (g_unk0095f4bc != -1 && id == g_unk0095f4bc) {
      GameCam_Blend(0, 0.5f, 0.0f, 1);
    } else if (g_unk0095f4b4 != -1 && id == g_unk0095f4b4) {
      if (obj->context_object &&
          (((Unk659f80Inner *)obj->context_object)->faa & 0x80)) {
        GameCam_Blend(0, 1.0f, 0.0f, 1);
      }
    } else if (g_unk0095f4a4 != -1 && id == g_unk0095f4a4) {
      FUN_00659c60(obj);
    }
    obj->f1250 = 0.0f;
    obj->character_context = -1;
  }
}

int FUN_0065a070(GameObject_s *obj) {
  char k = obj->b24c;
  if (k == 0 || k == 1) {
    Unk0065a070Entry *e = (Unk0065a070Entry *)&g_unk65a0d0_entries[k].timer;
    if (e->a > 0.0f) {
      obj->target_velocity.x = (e->b - obj->position.x) * 5.0;
      obj->target_velocity.z = (e->d - obj->position.z) * 5.0;
    }
  }
  return 0;
}

extern i32 g_unk0095f4b8;
extern i32 g_unk0095f4bc;

extern u32 g_unk0095e730;
extern i16 g_unk009608ac;
extern char *g_unk00a94800;
extern char *txt_UNKNOWN;
extern ADDGAMEMSG AddGameMsg_Default;
struct Unk62c8b0Rgb;
extern Unk62c8b0Rgb g_unk0095f694[];
extern u32 g_unk00aaf6d4;

extern "C" i32 NewRayCastScaleYMask(nuvec_s *a, nuvec_s *b, f32 c, f32 d, i32 e,
                                    i32 f);
extern "C" i32 NewRayCastGetImpactTerrainType(void);
extern "C" void NewRayCastGetImpactNormal(nuvec_s *normal);
extern "C" i32 TerrainPlatId(void);
extern i32 Players_BothActive(void);
struct SPINNER_s *GizSpinner_Find(WORLDINFO_s *world, nuvec_s *position,
                                  i32 include_pushed);
struct GIZOBSTACLE_s *GizObstacle_FindNearest(struct GIZOBSTACLESYS_s *sys,
                                              nuvec_s *position,
                                              GameObject_s *use_average,
                                              f32 *distance_out, i32 type);
i32 ObjLandReady(GameObject_s *obj);
struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG_s *message);

i32 FUN_0065a0d0(GameObject_s *obj, GAMEPAD_s *input) {
  if (g_unk0095f4b8 == -1) {
    return 0;
  }
  if (obj->b24c != 0 && obj->b24c != 1) {
    return 0;
  }
  Unk65a0d0Entry *e = &g_unk65a0d0_entries[obj->b24c];
  if (g_unk0095f4bc != -1 && obj->character_context == g_unk0095f4bc) {
    e->timer = 0.0f;
  } else if (obj->character_context == g_unk0095f4b8) {
    obj->context_timer = obj->context_timer + FRAMETIME;
    if (obj->context_duration <= obj->context_timer) {
      obj->character_context = (i8)0xff;
    }
  } else if ((obj->flags1fc & 0x80) == 0 ||
             (obj->p54->game_character->flags13c & 0x800000) == 0 ||
             ObjLandReady(obj) == 0 ||
             (CInfo[obj->character_context].flags & 0x2000)) {
    e->timer = 0.0f;
  } else {
    if (e->timer > 0.0f) {
      e->timer = e->timer - FRAMETIME;
    }
    if (obj->ground_flags != 0 && e->timer > 0.0f &&
        (input->buttons_pressed & g_unk0095e730)) {
      obj->character_context = (i8)g_unk0095f4b8;
      obj->context_animation = g_unk009608ac;
      obj->context_timer = 0.0f;
      obj->context_duration = 1.0f;
      obj->movement_facing_angle = e->angle + 0x8000;
      return 1;
    }
    i32 both = Players_BothActive();
    if (obj->ground_flags != 0 &&
        (!both || (i32)(GameTimer.update_count & 1) == (i32)obj->b24c)) {
      nuvec_s a;
      nuvec_s b;
      a.x = obj->position.x;
      a.y = obj->bottom1524 * obj->scale + obj->position.y +
            (obj->collision_max.y - obj->collision_min.y) * 0.5;
      a.z = obj->position.z;
      b.x = NuSinApprox(obj->movement_facing_angle) * (f64)0.3f;
      b.y = 0.0f;
      b.z = NuCosApprox(obj->movement_facing_angle) * (f64)0.3f;
      if (NewRayCastScaleYMask(&a, &b, 0.0f, 1.0f, 0, 0x1f)) {
        i32 type = NewRayCastGetImpactTerrainType();
        if (type == 0x1e || type == 0x1f) {
          void *prev = e->timer > 0.0f ? e->obstacle : 0;
          f32 dist;
          NuVecAdd(&e->pos, &a, &b);
          if (!(void *)GizSpinner_Find(WORLD, &e->pos, 1)) {
            GIZOBSTACLE_s *ob = GizObstacle_FindNearest(WORLD->giz_obstacle_sys,
                                                        &e->pos, obj, &dist, 7);
            e->obstacle = ob;
            if (ob && ((u32)ob->i94 & g_unk00aaf6d4) &&
                FUN_00659c90(obj, ob, 0) && dist < 5.0625f) {
              e->timer = 0.4f;
              if (e->obstacle == prev) {
                e->timer = 0.3f;
              }
              e->plat_id = TerrainPlatId();
              if (e->plat_id != -1) {
                NewRayCastGetImpactNormal(&e->normal);
                e->angle = NuAtan2D(e->normal.x, e->normal.z);
              }
            }
          }
        }
      }
    }
    if (e->timer > 0.0f) {
      f32 ratio;
      if (e->timer > 0.3f) {
        ratio = 1.0 - (e->timer - (f64)0.3f) / (f64)0.1f;
      } else if (e->timer > (f64)0.1f) {
        ratio = 1.0f;
      } else {
        ratio = e->timer / (f64)0.1f;
      }
      if (ratio > 0.0f) {
        ADDGAMEMSG msg = AddGameMsg_Default;
        msg.text = g_unk00a94800 ? g_unk00a94800 : txt_UNKNOWN;
        msg.position = &e->pos;
        msg.scale = 2.5f;
        msg.flags = 0x87;
        msg.b4f = 4;
        if (both) {
          msg.b4f = ((obj->b24c ? 2 : 8) | 4);
        }
        msg.red = ((u8(*)[3])g_unk0095f694)[obj->b24c][0];
        msg.green = ((u8(*)[3])g_unk0095f694)[obj->b24c][1];
        msg.blue = ((u8(*)[3])g_unk0095f694)[obj->b24c][2];
        u8 s =
            (u8)(i32)(NuSinApprox(
                          (u16)(i32)(NuFmod(GameTimer.time_elapsed_mod_seconds,
                                            0.5f) *
                                     2.0f * 65536.0)) *
                          48.0 +
                      80.0);
        msg.alpha = (u8)(i32)(s * ratio);
        AddGameMsg(&msg);
      }
    }
  }
  return 0;
}

struct GameObject_s;
struct ANIMPACKET_s;
struct CHARACTERMODEL_s;
struct GAMEPAD_s;
struct GAMECAMERA_s;
struct GameObject_s;

extern i32 VehicleArea;
extern u32 g_unk0095e728;
extern u32 g_unk0095e72c;
extern i32 g_unk0095f4b0;
extern i32 g_unk0095f4dc;
extern i16 g_unk009609b4;
extern i16 g_unk00960930;
extern i16 g_unk00960934;
extern i16 g_unk00960938;
extern i16 g_unk0096093c;
extern i16 g_unk00960940;
extern i16 g_unk00960958;
extern nuvec_s v000;
extern GameObject_s *Player[8];
extern i32 g_unk0095fe40;
extern i32 g_unk0095fda0;
extern i32 g_unk00ad0fd8;

void GameObjectSetCanUse(GameObject_s *object, void *target, u8 action, u8 b,
                         f32 time);
i32 GameObjectNearFloor(GameObject_s *object, f32 height, f32 *distance);
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                 f32 end_frame, i32 mode);
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
void FUN_005cf740(GameObject_s *obj, i32 type, i32 sfx);
void Unk005cf900(GameObject_s *obj);
void FUN_005d0bd0(GameObject_s *obj, f32 x, f32 y);
void PlayGruntSfx(GameObject_s *object);
void PlayLandSfx(GameObject_s *object, i32 type, i32 unk);
void NewBuzzFrames(struct nupad_s *pad, i32 frames, i32);
void NewRumble(struct nupad_s *pad, f32 strength, i32);
u16 SeekRot(u16 current, u16 target, f32 rate);
i32 qrand(void);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
void FastWeaponIn(GameObject_s *object, i32 force_sound);
void AlertSurroundingCreatures(GameObject_s *object, nuvec_s *pos, int flag);
void Hint_SetComplete(i32 id);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void GameCam_NewShake(GAMECAMERA_s *camera, f32 amount, f32 duration, f32 unk);
struct GIZOBSTACLE_s;
void GizObstacle_SetPushControlled(GIZOBSTACLE_s *obstacle,
                                   GameObject_s *pusher, f32 speed);
i32 FUN_005b4680(SPINNER *spinner, i32 context);
void GizSpinner_PushFail(GameObject_s *object, SPINNER *unused);
i32 FUN_00609630(GameObject_s *src);
void *FUN_0065f480(WORLDINFO_s *ctx, nuvec_s *pos, f32 *outDist, nuvec_s *outPt,
                   i32 mode, void **outEntry);

// from saga-pc legoapi/pushing.cpp PushCode; Batman adds the wall shuffle
// context, slopes that force a push and the obstacle animation while pushing
void PushCode(GameObject_s *object, i32 allow_push) {
  void *path = NULL;
  i32 terrain_flags;
  i32 slide;
  i32 saved_context;
  f32 saved_push_timer;
  u16 wall_angle;
  i32 pushing;
  i32 surface;
  i32 angle_difference;
  f32 distance;
  if (VehicleArea != 0 || object->b24c == -1) {
    return;
  }
  i32 always_push;
  if (object->p54->game_character->b13c_31) {
    always_push = 1;
  } else if (object->p54->game_character->b13c_12) {
    always_push = 1;
  } else if (object->p54->game_character->b14c_21) {
    always_push = 1;
  } else {
    always_push = allow_push;
  }
  terrain_flags = object->surface >= 0 && object->surface < 0x20
                      ? ((Unk6599f0Climb *)ClimbTypes)[object->surface].flags
                      : 0;
  if (object->character_context == g_unk0095f4a4 && !object->player_active &&
      object->use_action != 7) {
    FUN_00659c60(object);
  }
  saved_context = object->character_context;
  saved_push_timer = object->f1250;
  slide = terrain_flags & 0x2000;
  if (!FUN_006599f0(object, (i32 *)&wall_angle, &surface, &angle_difference,
                    slide) &&
      object->character_context != g_unk0095f4a4) {
    pushing = 0;
    if (object->p112c->input_magnitude > 0.0f ||
        (g_unk0095f4bc != -1 && object->character_context == g_unk0095f4bc) ||
        (g_unk0095f4b8 != -1 && object->character_context == g_unk0095f4b8)) {
      object->f1250 -= FRAMETIME;
      if (object->f1250 < 0.0f) {
        object->f1250 = 0.0f;
      }
    } else {
      object->f1250 = 0.0f;
    }
  } else {
    if (object->player_active) {
      GameObjectSetCanUse(object, NULL, 7, 0, 1.0f);
    }
    pushing = 1;
    wall_angle += 0x8000;
    if (!object->player_active || (terrain_flags & 0x20000)) {
      object->f1250 = 0.4f;
    } else if ((u8)object->ground_flags == 0 &&
               GameObjectNearFloor(object, 1.25f, NULL) == 0) {
      object->f1250 = 0.01f;
    } else {
      if (FRAMETIME > 1.0f / 30.0f) {
        object->f1250 += FRAMETIME * 2.0f;
      } else {
        object->f1250 += 1.0f / FRAMETIME / 30.0 * 2.0 * FRAMETIME;
      }
      if (object->f1250 >= 0.25f) {
        object->f1250 = 0.4f;
      }
    }
  }

  if (CInfo[object->character_context].flags & 0x2000) {
    if (g_unk0095f4dc != -1 && object->character_context == g_unk0095f4dc) {
      if (object->p112c->buttons_pressed & g_unk0095e728) {
        object->landing_followup = 1;
        if (object->context_timer > (f64)0.1f) {
          object->context_timer = 0.1f;
        }
      } else if ((object->p112c->buttons_pressed & g_unk0095e72c) &&
                 g_unk009609b4 != -1 &&
                 object->p50->animations[g_unk009609b4] != NULL) {
        object->landing_followup = 3;
        if (object->context_timer > (f64)0.1f) {
          object->context_timer = 0.1f;
        }
      }
      if (object->p50->animations[object->context_animation] == NULL ||
          AnimPlaying((ANIMPACKET_s *)&object->anim_time,
                      object->context_animation, 1, 0) != NULL) {
        object->context_timer -= FRAMETIME;
        if (object->context_timer <= 0.0f) {
          if (object->landing_followup == 1) {
            FUN_005cf740(object, 9, -1);
            object->airborne_action_timer = 1.2f;
            object->movement_facing_angle += 0x8000;
            object->facing_angle = object->movement_facing_angle;
            object->movement_angle = object->movement_facing_angle;
            PlayGruntSfx(object);
            NewBuzzFrames((nupad_s *)object->p112c->bound_pad, 1, 0);
          } else if (object->landing_followup == 3) {
            object->movement_facing_angle += 0x8000;
            object->facing_angle = object->movement_facing_angle;
            object->movement_angle = object->movement_facing_angle;
            FUN_005d0bd0(object, 1.0f, 0.0f);
            PlayGruntSfx(object);
          } else {
            Unk005cf900(object);
          }
        }
      }
    } else {
      if (pushing) {
        object->start_angle = wall_angle;
      }
      if (object->f1250 <= 0.0f) {
        FUN_00659f80(object);
      }
      if (g_unk0095f4a4 != -1 && object->character_context == g_unk0095f4a4) {
        object->saved_roll = SeekRot(object->saved_roll, 0x8000, 12.5f);
      }
    }
  } else if ((object->player_active) &&
             ((u8)object->ground_flags != 0 ||
              GameObjectNearFloor(object, 1.25f, NULL) != 0) &&
             (object->character_context == -1 ||
              (g_unk0095f4b8 != 0 &&
               object->character_context == g_unk0095f4b8)) &&
             (always_push == 0 ||
              (g_unk00960930 != -1 &&
               object->p50->animations[g_unk00960930] != NULL))) {
    if (pushing) {
      if (object->f1250 > 0.0f && object->f1250 < 0.25f && slide) {
        object->f1250 = 0.25f;
      } else if (object->f1250 > 0.0f && object->f1250 < 0.25f &&
                 (g_unk0095f4b8 != -1 &&
                  object->character_context == g_unk0095f4b8)) {
        object->f1250 = 0.25f;
      }
    }
    if (object->f1250 >= 0.25f) {
      if (surface == 0x1e || surface == 0x1f || (object->flags1414 & 0x80000)) {
        SPINNER *spinner;
        if (g_unk0095f4b4 != -1 &&
            (spinner = GizSpinner_Find(WORLD, &object->collision_position,
                                       1)) != NULL) {
          if ((i8)spinner->b89 == -1 && spinner->f90 <= 0.0f) {
            i32 i;
            for (i = 0; i < 8; i++) {
              if (Player[i] != NULL && Player[i] != object &&
                  Player[i]->character_context == g_unk0095f4b4 &&
                  Player[i]->spinner == spinner) {
                break;
              }
            }
            if (i == 8) {
              object->character_context = (i8)g_unk0095f4b4;
              object->spinner = spinner;
              object->b9dd = (i8)surface;
              object->context_timer = 0.0f;
              if (pushing) {
                object->start_angle = wall_angle;
              }
              FastWeaponIn(object, 0);
              AlertSurroundingCreatures(object, &object->collision_position, 0);
              if (object->spinner->uflagsaa & 0x80) {
                GameCam_Blend(NULL, 1.0f, 0.0f, 1);
              }
              if (object->spinner->flags84 & 8) {
                Hint_SetComplete(g_unk0095fe40);
              }
            }
          }
        } else if (g_unk0095f4bc != -1) {
          GIZOBSTACLE *obstacle = GizObstacle_FindNearest(
              WORLD->giz_obstacle_sys, &object->collision_position, object,
              &distance, 7);
          if (obstacle != NULL && distance < 5.0625f &&
              ((obstacle->i94 & g_unk00aaf6d4) == 0 || !object->player_active ||
               (g_unk0095f4b8 != -1 &&
                object->character_context == g_unk0095f4b8))) {
            object->character_context = (i8)g_unk0095f4bc;
            object->v964.z = 0.75f;
            object->obstacle = obstacle;
            object->b9dd = (i8)surface;
            object->context_timer = 0.0f;
            if (pushing) {
              object->start_angle = wall_angle;
            }
            FastWeaponIn(object, 0);
            GameCam_Blend(NULL, 0.5f, 0.0f, 1);
            AlertSurroundingCreatures(object, &object->collision_position, 0);
          }
        }
      } else if (object->supporting_platform_id == -1 &&
                 object->f1250 >= saved_push_timer) {
        object->character_context = (i8)g_unk0095f4b0;
      } else {
        object->character_context = (i8)g_unk0095f4b0;
      }
      if (object->character_context != -1) {
        object->context_animation = g_unk00960930;
        FUN_00659be0(object);
      }
    }
  } else {
    i32 jump_nine = g_unk0095f49c != -1 &&
                    object->character_context == g_unk0095f49c &&
                    object->action_movement_state == 9;
    if ((object->p54->game_character->flags13c & 0x8000000) &&
        g_unk0095f4dc != -1 && object->supporting_platform_id == -1 &&
        !((u32)surface <= 31 &&
          (((Unk6599f0Climb *)ClimbTypes)[surface].flags & 0x810581)) &&
        (object->p112c->input_magnitude ==
             object->p54->game_character->run_speed ||
         jump_nine) &&
        pushing && abs(angle_difference) > 0x6aaa &&
        object->horizontal_velocity_magnitude >
            (object->p54->game_character->run_speed +
             object->p54->game_character->walk_speed) *
                0.5 &&
        (u8)object->ground_flags == 0 &&
        object->collision_min.y - object->f21c > (f64)0.15f &&
        g_unk0095f49c != -1 && object->character_context == g_unk0095f49c &&
        ((object->action_movement_state == 0 && object->jump_sequence < 2) ||
         object->action_movement_state == 9) &&
        object->velocity.y > -1.25f && object->context_timer >= 0.25f) {
      object->character_context = (i8)g_unk0095f4dc;
      ResetAnimPacket((ANIMPACKET_s *)&object->anim_time, -1);
      object->context_animation = g_unk00960958;
      object->context_timer = AnimDuration(
          object->character_id, object->context_animation, 0.0f, 0.0f, 0);
      if (object->context_timer <= 0.0f) {
        object->context_timer = 0.3f;
      }
      object->landing_followup = 0;
      object->movement_facing_angle = wall_angle;
      object->velocity = v000;
      NewBuzzFrames((nupad_s *)object->p112c->bound_pad, 1, 0);
    }
  }

  if (g_unk0095f4bc != -1 && object->character_context == g_unk0095f4bc) {
    f32 direction = 0.0f;
    f32 old_timer = object->context_timer;
    i32 forward = 0;
    i32 backward = 0;
    i32 stopped = 0;
    i32 moving = 0;
    i32 can_push;
    f32 path_distance;
    object->context_timer += FRAMETIME;
    if ((object->p112c->buttons_pressed & g_unk0095e728) &&
        (object->player_active)) {
      FUN_005cf740(object, 0, -1);
      object->f1250 = 0.0f;
      object->flags1310 |= 0x8000;
      GameCam_Blend(NULL, 0.5f, 0.0f, 1);
      return;
    }
    if (FUN_00659c90(object, object->obstacle, (void **)&can_push)) {
      if (FUN_0065f480(WORLD, &object->collision_position, &path_distance, NULL,
                       g_unk00ad0fd8, &path) != NULL &&
          path_distance < (f64)0.2f) {
        object->p1578 = path;
      } else {
        object->p1578 = NULL;
      }
      object->context_animation = g_unk00960934;
      if (object->p112c->input_magnitude > 0.0f) {
        u16 input_angle = GamePad_InputAngle(object, object->p112c);
        i32 difference = abs(RotDiff(input_angle, object->start_angle));
        if (difference < 0x31c7) {
          forward = 1;
          object->context_animation = g_unk00960930;
          if ((can_push & 2) && g_unk00960938 != -1 &&
              object->p50->animations[g_unk00960938] != NULL) {
            object->context_animation = g_unk00960938;
          }
        } else if ((can_push & 2) && difference > 0x4e38) {
          backward = 1;
          object->context_animation = g_unk0096093c;
        }
      } else if (object->p112c->buttons_held & g_unk0095e730) {
        u16 input_angle;
        direction = 1.0f;
        input_angle = GamePad_InputAngle(object, object->p112c);
        RotDiff(input_angle, object->start_angle);
        object->context_animation = g_unk0096093c;
      }
      if (((object->obstacle->i94 & g_unk00aaf6d4) == 0 ||
           g_unk0095f4b8 == -1) &&
          object->context_animation == g_unk00960934) {
        if (g_unk00960934 != -1 &&
            object->p50->animations[g_unk00960934] != NULL) {
          object->v964.z -= FRAMETIME;
          if (object->v964.z <= 0.0f) {
            GameCam_Blend(NULL, 0.5f, 0.0f, 1);
            object->character_context = -1;
            return;
          }
        } else {
          GameCam_Blend(NULL, 0.5f, 0.0f, 1);
          object->character_context = -1;
          return;
        }
      }
    } else {
      f32 frame;
      object->context_animation = g_unk00960940;
      object->v964.z -= FRAMETIME;
      frame = AnimListFrame(object->p50, object->context_animation, 0);
      if (old_timer < frame && object->context_timer > frame) {
        GameCam_NewShake(GameCam, 0.75f, 1.0f, 1.0f);
        NewRumble((nupad_s *)object->p112c->bound_pad,
                  qrand() * (f64)(1.0f / 65535.0f) * (f64)0.3f, 0);
        NewBuzzFrames((nupad_s *)object->p112c->bound_pad, 1, 0);
      }
      if (object->context_timer > AnimDuration(object->character_id,
                                               object->context_animation, 0.0f,
                                               0.0f, 1)) {
        if (g_unk0095f4bc != -1 && object->character_context == g_unk0095f4bc) {
          Hint_SetComplete(g_unk0095fda0);
        }
        GameCam_Blend(NULL, 0.5f, 0.0f, 1);
        object->character_context = -1;
        return;
      }
    }
    if (forward || backward) {
      object->v964.z = 0.75f;
      if ((i8)object->b9dd == 0x1e) {
        direction = forward ? 1.0f : -1.0f;
      } else {
        direction = forward ? -1.0f : 1.0f;
      }
    }
    if (direction == 1.0f) {
      if (g_unk00ad0d58 != NULL &&
          ((i32)g_unk00ad0d58(object, object->obstacle) & 1)) {
        if (object->obstacle->parts->state == 2) {
          stopped = 1;
        } else {
          moving = 1;
        }
        GizObstacle_SetPushControlled(object->obstacle, object, 1.0f);
      } else if (object->context_timer < 1.0f) {
        moving = 1;
      }
    } else if (direction == -1.0f) {
      if (g_unk00ad0d58 != NULL &&
          ((i32)g_unk00ad0d58(object, object->obstacle) & 2)) {
        if (object->obstacle->parts->state == 0) {
          stopped = 1;
        } else {
          moving = 1;
        }
        GizObstacle_SetPushControlled(object->obstacle, object, -1.0f);
      }
    }
    if (stopped) {
      GIZOBSTACLE *obstacle = GizObstacle_FindNearest(
          WORLD->giz_obstacle_sys, &object->collision_position, object,
          &distance, 7);
      if (obstacle != NULL && distance < 6.25) {
        object->obstacle = obstacle;
        GameCam_Blend(NULL, 0.5f, 0.0f, 1);
        AlertSurroundingCreatures(object, &object->collision_position, 0);
      } else if (ParticlesPerSecond(3.0f, FRAMETIME) > 0) {
        NewBuzzFrames((nupad_s *)object->p112c->bound_pad, 1, 0);
      }
    } else if (moving) {
      GameCam_NewShake(GameCam, 0.75f, 1.0f, 1.0f);
      if (ParticlesPerSecond(5.0f, FRAMETIME) > 0) {
        NewBuzzFrames((nupad_s *)object->p112c->bound_pad, 2, 0);
      }
    }
  } else if (g_unk0095f4b4 != -1 &&
             object->character_context == g_unk0095f4b4) {
    if ((object->p112c->buttons_pressed & g_unk0095e728) &&
        (object->player_active)) {
      if (object->spinner != NULL && (object->spinner->uflagsaa & 0x80)) {
        GameCam_Blend(NULL, 1.0f, 0.0f, 1);
      }
      FUN_005cf740(object, 0, -1);
      object->f1250 = 0.0f;
      object->flags1310 |= 0x8000;
      return;
    }
    if (FUN_005b4680(object->spinner, (i8)object->b9dd) != 0) {
      if (object->player_active) {
        NewRumble((nupad_s *)object->p112c->bound_pad,
                  qrand() * (f64)(1.0f / 65535.0f) * (f64)0.4f, 0);
      }
      GameAudio_PlaySfx(0x4b, &object->collision_position, 0, 0);
    } else if (qrand() < 0x800) {
      GizSpinner_PushFail(object, object->spinner);
    } else {
      object->spinner->flags84 &= ~0x300;
    }
  } else if (g_unk0095f4b0 != -1 &&
             object->character_context == g_unk0095f4b0) {
    if (FUN_00609630(object) == 0 && pushing) {
      if (g_unk0095f4a4 != -1 && (terrain_flags & 0x800000) == 0 &&
          surface != 0x1e && surface != 0x1f && g_unk00960924 != -1 &&
          object->p50->animations[g_unk00960924] != NULL &&
          (abs(angle_difference) > 0x78e3 || slide) &&
          object->character_context != g_unk0095f4a4 &&
          (object->player_active || object->use_action == 6)) {
        if (object->player_active == 1) {
          if (slide) {
            object->context_duration = 0.5f;
          } else {
            object->context_duration += FRAMETIME;
          }
          if (object->context_duration >= 0.5f) {
            object->character_context = (i8)g_unk0095f4a4;
            object->context_animation = g_unk00960924;
            object->context_duration = 0.0f;
          }
        } else {
          object->character_context = (i8)g_unk0095f4a4;
          object->context_animation = g_unk00960924;
        }
        if (object->character_context == g_unk0095f4a4 &&
            (object->p54->game_character->flags14c & 4) == 0) {
          object->saved_roll =
              RotDiff(object->movement_facing_angle, object->movement_angle);
        }
      } else if (object->f1250 <= 0.0f) {
        object->context_duration = 0.0f;
        object->character_context = -1;
      }
    }
  }
  if (object->character_context != saved_context &&
      (CInfo[object->character_context].flags & 0x2000)) {
    FastWeaponIn(object, 0);
    if (g_unk0095f4dc != -1 && object->character_context == g_unk0095f4dc) {
      PlayLandSfx(object, 0, 0);
    } else {
      PlayGruntSfx(object);
    }
    if (pushing) {
      object->start_angle = wall_angle;
    }
  }
}
