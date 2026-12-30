// gameapi/unk_00659930.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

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

typedef void *(*Unk00659cc0Fn)(void *, void *);
struct Unk65a100Entry {
  f32 timer;      // 0x00
  nuvec_s pos;    // 0x04
  nuvec_s normal; // 0x10
  i32 plat_id;    // 0x1c
  void *obstacle; // 0x20
  u16 angle;      // 0x24
  char pad26[0x28 - 0x26];
};

// GLOBAL: LEGOBATMAN 0x009675c4
i32 g_unk009675c4 = 4;
// GLOBAL: LEGOBATMAN 0x00ad1d58
Unk00659cc0Fn g_unk00ad1d58 = {0};
// GLOBAL: LEGOBATMAN 0x00ad1d60
Unk65a100Entry g_unk65a100_entries[2] = {0};

// FUNCTION: LEGOBATMAN 0x00659930
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00659950
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006599f0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00659a00
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct Unk0065a0a0Entry {
  f32 a;
  f32 b;
  f32 c;
  f32 d;
  char pad[0x18];
};
struct Unk65a100Entry;

struct Unk0065a0a0Obj {
  char pad0[0x5c];
  f32 f5c;
  f32 pad60;
  f32 f64;
  char pad68[0x24c - 0x68];
  char kind;
  char pad24d[0x1440 - 0x24d];
  f32 o1440;
  f32 pad1444;
  f32 o1448;
};

extern double g_unk00851078;

struct Unk00659cc0Sys;
struct Unk00659cc0World {
  char pad0[0x2b0c];
  Unk00659cc0Sys *gizmoSys;
};
struct Unk00659cc0Data {
  char pad0[0xc4];
  char f_c4;
};
extern i32 obstacle_gizmotype_id;
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
struct GIZMO_s;
struct GIZMOSYS_s;
GIZMO_s *GizmoFindByData(GIZMOSYS_s *sys, i32 type_id, void *data);
i32 GizmoGetOutput(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 a, i32 b);

struct Unk659c10Inner {
  char pad0[0x84];
  u32 flags;
};
struct Unk659c10Obj {
  char pad0[0x5a];
  i16 f5a;
  char pad5c[0x9bc - 0x5c];
  Unk659c10Inner *f9bc;
  char pad9c0[0x9db - 0x9c0];
  char b9db;
};
extern i32 g_unk009604b4;
i32 FUN_00659a20(Unk659c10Obj *obj, i32 *out_angle, i32 *out_type,
                 i32 *out_diff, i32 force);

struct Unk659a20Climb {
  u32 flags;
  char pad4[0x1c - 4];
};
extern i32 g_unk009604bc;
extern i32 g_unk009604b8;
extern i16 g_unk00961928;
extern i16 g_unk0096192c;
struct ClimbType_s;
// GLOBAL: LEGOBATMAN 0x009623b8
extern struct TERRSURFACE_s SurfaceTypes[32];
i32 ClimbType_Allowed(void *obj, u32 type);
struct GameObject_s;
struct GAMEPAD_s;
u16 GamePad_InputAngle(GameObject_s *object, GAMEPAD_s *pad);
i32 RotDiff(u16 current, u16 target);

// FUNCTION: LEGOBATMAN 0x00659a20
i32 FUN_00659a20(Unk659c10Obj *o, i32 *out_angle, i32 *out_type, i32 *out_diff,
                 i32 force) {
  GameObject_s *obj = (GameObject_s *)o;
  i32 pushing_obstacle;
  i32 difference;
  u16 input_angle;
  u16 angle;
  if ((g_unk009604bc != -1 && obj->character_context == g_unk009604bc) ||
      (g_unk009604b8 != -1 && obj->character_context == g_unk009604b8) ||
      (g_unk0096049c != -1 && obj->character_context == g_unk0096049c &&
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
        (((Unk659a20Climb *)ClimbTypes)[obj->contact_material[0]].flags &
         0x800000)) &&
      NuFabs(obj->contact_normal.y) < NuSinApprox(0x78e3)) {
    input_angle =
        pushing_obstacle
            ? obj->movement_facing_angle
            : GamePad_InputAngle((GameObject_s *)obj, (GAMEPAD_s *)obj->p112c);
    angle = NuAtan2D(obj->contact_normal.x, obj->contact_normal.z);
    difference = RotDiff(input_angle, angle);
    if (out_diff != NULL) {
      *out_diff = difference;
    }
    if (force || (difference = abs(difference)) > 0x4e38 ||
        (difference > 0x1555 && (u16)obj->context_animation != 0xffff &&
         ((u16)obj->context_animation == (u16)g_unk0096192c ||
          (u16)obj->context_animation == (u16)g_unk00961928))) {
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

// FUNCTION: LEGOBATMAN 0x00659c10
void FUN_00659c10(Unk659c10Obj *obj) {
  i32 base;
  if (FUN_00659a20(obj, &base, 0, 0, 0)) {
    i32 v = 0;
    if (obj->f9bc && g_unk009604b4 != -1 && obj->b9db == g_unk009604b4) {
      u32 fl = obj->f9bc->flags;
      if (fl & 0x40) {
        v = g_unk009675c4;
        if (fl & 1) {
          v = -v;
        }
      }
    }
    obj->f5a = base + ((v + 180) << 16) / 360;
  }
}

// FUNCTION: LEGOBATMAN 0x00659c90
static void FUN_00659c90(GameObject_s *obj) {
  if ((obj->p54->game_character->b14c & 4) == 0) {
    obj->movement_facing_angle = obj->facing_angle = obj->movement_angle =
        obj->movement_facing_angle + 0x8000;
  }
  obj->character_context = (i8)0xff;
}

// FUNCTION: LEGOBATMAN 0x00659cc0
i32 FUN_00659cc0(void *a, Unk00659cc0Data *data, void **out) {
  void **dst = out;
  if (dst == 0) {
    dst = (void **)&out;
  }
  if (g_unk00ad1d58 == 0 || (*dst = g_unk00ad1d58(a, data)) != 0) {
    if (GizmoGetOutput(
            (GIZMOSYS_s *)((Unk00659cc0World *)WORLD)->gizmoSys,
            GizmoFindByData((GIZMOSYS_s *)((Unk00659cc0World *)WORLD)->gizmoSys,
                            obstacle_gizmotype_id, data),
            0, 1) == 0 ||
        data->f_c4 != 0) {
      return 1;
    }
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00961924
extern i16 g_unk00961924;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
f32 PushingTowardsAngle(u16 input_angle, u16 direction);
struct CHARACTERMODEL_s;
f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);

// FUNCTION: LEGOBATMAN 0x00659d40
i32 FUN_00659d40(GameObject_s *obj, u16 input) {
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
      if (g_unk0096192c != -1 && obj->p50->animations[g_unk0096192c] != 0) {
        obj->context_animation = g_unk0096192c;
        speed = AnimSpeedZ((CHARACTERMODEL_s *)obj->p50, g_unk0096192c);
      } else {
        speed = 0.5f;
      }
      obj->context_duration = 0.0f;
    } else if (a < -lim) {
      if (g_unk00961928 != -1 && obj->p50->animations[g_unk00961928] != 0) {
        obj->context_animation = g_unk00961928;
        speed = -AnimSpeedZ((CHARACTERMODEL_s *)obj->p50, g_unk00961928);
      } else {
        speed = (-0.5f);
      }
      obj->context_duration = 0.0f;
    } else {
      if ((f64)b < NuSinApprox(0x5555)) {
        speed = 0.0f;
        obj->context_animation = g_unk00961924;
        obj->context_duration = obj->context_duration + FRAMETIME;
        if (obj->context_duration > 0.075f) {
          FUN_00659c90(obj);
          obj->context_duration = 0.0f;
          return 0;
        }
      } else {
        speed = 0.0f;
        obj->context_animation = g_unk00961924;
        obj->context_duration = 0.0f;
      }
    }
  } else {
    speed = 0.0f;
    obj->context_animation = g_unk00961924;
    obj->context_duration = 0.0f;
  }
  if (obj->character_context == g_unk009604a4 && obj->contact_count == 0) {
    FUN_00659c90(obj);
  }
  if (speed != 0.0f) {
    obj->target_velocity.x = NuSinApprox(side) * speed + obj->target_velocity.x;
    obj->target_velocity.z = NuCosApprox(side) * speed + obj->target_velocity.z;
  }
  return 0;
}

struct Unk659fb0Info {
  char pad0[8];
  u64 flags;
};
struct Unk659fb0Inner {
  char pad0[0xaa];
  u8 faa;
};
struct Unk659fb0Obj {
  char pad0[0x9bc];
  Unk659fb0Inner *f9bc;
  char pad9c0[0x9db - 0x9c0];
  i8 b9db;
  char pad9dc[0x1250 - 0x9dc];
  f32 f1250;
};
struct CHARCONTEXTINFO_s;
extern CHARCONTEXTINFO_s *CInfo;
extern i32 g_unk009604bc;
void GameCam_Blend(struct GAMECAMERA_s *camera, f32 duration, f32 curve,
                   i32 mode);

// FUNCTION: LEGOBATMAN 0x00659fb0
void FUN_00659fb0(GameObject_s *object) {
  Unk659fb0Obj *obj = (Unk659fb0Obj *)object;
  i32 id = obj->b9db;
  if (((Unk659fb0Info *)CInfo)[id].flags & 0x2000) {
    if (g_unk009604bc != -1 && id == g_unk009604bc) {
      GameCam_Blend(0, 0.5f, 0.0f, 1);
    } else if (g_unk009604b4 != -1 && id == g_unk009604b4) {
      if (obj->f9bc && (obj->f9bc->faa & 0x80)) {
        GameCam_Blend(0, 1.0f, 0.0f, 1);
      }
    } else if (g_unk009604a4 != -1 && id == g_unk009604a4) {
      FUN_00659c90((GameObject_s *)obj);
    }
    obj->f1250 = 0.0f;
    obj->b9db = -1;
  }
}

// FUNCTION: LEGOBATMAN 0x0065a0a0
int FUN_0065a0a0(Unk0065a0a0Obj *obj) {
  char k = obj->kind;
  if (k == 0 || k == 1) {
    Unk0065a0a0Entry *e = &((Unk0065a0a0Entry *)g_unk65a100_entries)[k];
    if (e->a > 0.0f) {
      obj->o1440 = (e->b - obj->f5c) * 5.0;
      obj->o1448 = (e->d - obj->f64) * 5.0;
    }
  }
  return 0;
}
struct Unk65a100Input {
  char pad0[8];
  u32 f8;
};
struct Unk65a100Obstacle {
  char pad0[0x94];
  u32 f94;
};
struct Unk65a100World {
  char pad0[0x47b4];
  void *obstacles;
};

// GLOBAL: LEGOBATMAN 0x009604b8
extern i32 g_unk009604b8;
// GLOBAL: LEGOBATMAN 0x009604bc
extern i32 g_unk009604bc;

// GLOBAL: LEGOBATMAN 0x0095f730
extern u32 g_unk0095f730;
// GLOBAL: LEGOBATMAN 0x009618ac
extern i16 g_unk009618ac;
// GLOBAL: LEGOBATMAN 0x00a95800
extern char *g_unk00a95800;
// GLOBAL: LEGOBATMAN 0x0095eb6c
extern char *txt_UNKNOWN;
// GLOBAL: LEGOBATMAN 0x00960c98
extern ADDGAMEMSG AddGameMsg_Default;
struct Unk62c8e0Rgb;
// GLOBAL: LEGOBATMAN 0x00960694
extern Unk62c8e0Rgb g_unk00960694[];
// GLOBAL: LEGOBATMAN 0x00ab06d4
extern u32 g_unk00ab06d4;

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

// FUNCTION: LEGOBATMAN 0x0065a100
i32 FUN_0065a100(GameObject_s *obj, Unk65a100Input *input) {
  if (g_unk009604b8 == -1) {
    return 0;
  }
  if (obj->b24c != 0 && obj->b24c != 1) {
    return 0;
  }
  Unk65a100Entry *e = &g_unk65a100_entries[obj->b24c];
  if (g_unk009604bc != -1 && obj->character_context == g_unk009604bc) {
    e->timer = 0.0f;
  } else if (obj->character_context == g_unk009604b8) {
    obj->context_timer = obj->context_timer + FRAMETIME;
    if (obj->context_duration <= obj->context_timer) {
      obj->character_context = (i8)0xff;
    }
  } else if ((obj->flags1fc & 0x80) == 0 ||
             (obj->p54->game_character->flags13c & 0x800000) == 0 ||
             ObjLandReady((GameObject_s *)obj) == 0 ||
             (((Unk659fb0Info *)CInfo)[obj->character_context].flags &
              0x2000)) {
    e->timer = 0.0f;
  } else {
    if (e->timer > 0.0f) {
      e->timer = e->timer - FRAMETIME;
    }
    if (obj->ground_flags != 0 && e->timer > 0.0f &&
        (input->f8 & g_unk0095f730)) {
      obj->character_context = (i8)g_unk009604b8;
      obj->context_animation = g_unk009618ac;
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
          if (!(void *)GizSpinner_Find(
                  (WORLDINFO_s *)(((Unk00659cc0World *)WORLD)), &e->pos, 1)) {
            Unk65a100Obstacle *ob =
                (Unk65a100Obstacle *)GizObstacle_FindNearest(
                    (struct GIZOBSTACLESYS_s *)(((Unk65a100World *)WORLD)
                                                    ->obstacles),
                    &e->pos, (GameObject_s *)obj, &dist, 7);
            e->obstacle = ob;
            if (ob && (ob->f94 & g_unk00ab06d4) &&
                FUN_00659cc0(obj, (Unk00659cc0Data *)ob, 0) && dist < 5.0625f) {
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
        msg.text = g_unk00a95800 ? g_unk00a95800 : txt_UNKNOWN;
        msg.position = &e->pos;
        msg.scale = 2.5f;
        msg.flags = 0x87;
        msg.b4f = 4;
        if (both) {
          msg.b4f = ((obj->b24c ? 2 : 8) | 4);
        }
        msg.red = ((u8(*)[3])g_unk00960694)[obj->b24c][0];
        msg.green = ((u8(*)[3])g_unk00960694)[obj->b24c][1];
        msg.blue = ((u8(*)[3])g_unk00960694)[obj->b24c][2];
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

struct PushPad {
  struct nupad_s *pad; // 0x00
  u32 buttons_held;    // 0x04
  u32 buttons_pressed; // 0x08
  char padc[0x28 - 0xc];
  f32 input_magnitude; // 0x28
};
struct PushCharacter {
  char pad0[0xac];
  f32 walk_speed; // 0xac
  f32 run_speed;  // 0xb0
  char padb4[0x13c - 0xb4];
  union {
    u32 flags13c;
    struct {
      u32 : 12;
      u32 b13c_12 : 1;
      u32 : 18;
      u32 b13c_31 : 1;
    };
  };
  char pad140[0x14c - 0x140];
  union {
    u32 flags14c;
    struct {
      u32 : 21;
      u32 b14c_21 : 1;
    };
  };
};
struct PushCharacterData {
  char pad0[0x24];
  PushCharacter *character; // 0x24
};
struct GameObject_s;
struct ANIMPACKET_s;
struct CHARACTERMODEL_s;
struct GAMEPAD_s;
struct GAMECAMERA_s;
struct GameObject_s;
struct Unk609660Src;

// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 VehicleArea;
// GLOBAL: LEGOBATMAN 0x0095f728
extern u32 g_unk0095f728;
// GLOBAL: LEGOBATMAN 0x0095f72c
extern u32 g_unk0095f72c;
// GLOBAL: LEGOBATMAN 0x009604b0
extern i32 g_unk009604b0;
// GLOBAL: LEGOBATMAN 0x009604dc
extern i32 g_unk009604dc;
// GLOBAL: LEGOBATMAN 0x009619b4
extern i16 g_unk009619b4;
// GLOBAL: LEGOBATMAN 0x00961930
extern i16 g_unk00961930;
// GLOBAL: LEGOBATMAN 0x00961934
extern i16 g_unk00961934;
// GLOBAL: LEGOBATMAN 0x00961938
extern i16 g_unk00961938;
// GLOBAL: LEGOBATMAN 0x0096193c
extern i16 g_unk0096193c;
// GLOBAL: LEGOBATMAN 0x00961940
extern i16 g_unk00961940;
// GLOBAL: LEGOBATMAN 0x00961958
extern i16 g_unk00961958;
// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s v000;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];
// GLOBAL: LEGOBATMAN 0x00960e40
extern i32 g_unk00960e40;
// GLOBAL: LEGOBATMAN 0x00960da0
extern i32 g_unk00960da0;
// GLOBAL: LEGOBATMAN 0x00ad1fd8
extern i32 g_unk00ad1fd8;

void GameObjectSetCanUse(GameObject_s *object, void *target, u8 action, u8 b,
                         f32 time);
i32 GameObjectNearFloor(GameObject_s *object, f32 height, f32 *distance);
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                 f32 end_frame, i32 mode);
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
void FUN_005cf760(char *obj, i32 type, i32 sfx);
void Unk005cf920(char *obj);
void FUN_005d0bf0(char *obj, f32 x, f32 y);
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
i32 FUN_005b46a0(SPINNER *spinner, i32 context);
void GizSpinner_PushFail(GameObject_s *object, SPINNER *unused);
i32 FUN_00609660(Unk609660Src *src);
void *FUN_0065f4b0(char *ctx, nuvec_s *pos, f32 *outDist, nuvec_s *outPt,
                   i32 mode, void **outEntry);

// from saga-pc legoapi/pushing.cpp PushCode; Batman adds the wall shuffle
// context, slopes that force a push and the obstacle animation while pushing
// FUNCTION: LEGOBATMAN 0x0065a600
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
                      ? ((Unk659a20Climb *)ClimbTypes)[object->surface].flags
                      : 0;
  if (object->character_context == g_unk009604a4 && !object->player_active &&
      object->use_action != 7) {
    FUN_00659c90((GameObject_s *)object);
  }
  saved_context = object->character_context;
  saved_push_timer = object->f1250;
  slide = terrain_flags & 0x2000;
  if (!FUN_00659a20((Unk659c10Obj *)object, (i32 *)&wall_angle, &surface,
                    &angle_difference, slide) &&
      object->character_context != g_unk009604a4) {
    pushing = 0;
    if (object->p112c->input_magnitude > 0.0f ||
        (g_unk009604bc != -1 && object->character_context == g_unk009604bc) ||
        (g_unk009604b8 != -1 && object->character_context == g_unk009604b8)) {
      object->f1250 -= FRAMETIME;
      if (object->f1250 < 0.0f) {
        object->f1250 = 0.0f;
      }
    } else {
      object->f1250 = 0.0f;
    }
  } else {
    if (object->player_active) {
      GameObjectSetCanUse((GameObject_s *)object, NULL, 7, 0, 1.0f);
    }
    pushing = 1;
    wall_angle += 0x8000;
    if (!object->player_active || (terrain_flags & 0x20000)) {
      object->f1250 = 0.4f;
    } else if ((u8)object->ground_flags == 0 &&
               GameObjectNearFloor((GameObject_s *)object, 1.25f, NULL) == 0) {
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

  if (((Unk659fb0Info *)CInfo)[object->character_context].flags & 0x2000) {
    if (g_unk009604dc != -1 && object->character_context == g_unk009604dc) {
      if (object->p112c->buttons_pressed & g_unk0095f728) {
        object->landing_followup = 1;
        if (object->context_timer > (f64)0.1f) {
          object->context_timer = 0.1f;
        }
      } else if ((object->p112c->buttons_pressed & g_unk0095f72c) &&
                 g_unk009619b4 != -1 &&
                 object->p50->animations[g_unk009619b4] != NULL) {
        object->landing_followup = 3;
        if (object->context_timer > (f64)0.1f) {
          object->context_timer = 0.1f;
        }
      }
      if (object->p50->animations[object->context_animation] == NULL ||
          AnimPlaying((ANIMPACKET_s *)object->anim_packet,
                      object->context_animation, 1, 0) != NULL) {
        object->context_timer -= FRAMETIME;
        if (object->context_timer <= 0.0f) {
          if (object->landing_followup == 1) {
            FUN_005cf760((char *)object, 9, -1);
            object->airborne_action_timer = 1.2f;
            object->movement_facing_angle += 0x8000;
            object->facing_angle = object->movement_facing_angle;
            object->movement_angle = object->movement_facing_angle;
            PlayGruntSfx((GameObject_s *)object);
            NewBuzzFrames(object->p112c->pad, 1, 0);
          } else if (object->landing_followup == 3) {
            object->movement_facing_angle += 0x8000;
            object->facing_angle = object->movement_facing_angle;
            object->movement_angle = object->movement_facing_angle;
            FUN_005d0bf0((char *)object, 1.0f, 0.0f);
            PlayGruntSfx((GameObject_s *)object);
          } else {
            Unk005cf920((char *)object);
          }
        }
      }
    } else {
      if (pushing) {
        object->start_angle = wall_angle;
      }
      if (object->f1250 <= 0.0f) {
        FUN_00659fb0((GameObject_s *)object);
      }
      if (g_unk009604a4 != -1 && object->character_context == g_unk009604a4) {
        object->saved_roll = SeekRot(object->saved_roll, 0x8000, 12.5f);
      }
    }
  } else if ((object->player_active) &&
             ((u8)object->ground_flags != 0 ||
              GameObjectNearFloor((GameObject_s *)object, 1.25f, NULL) != 0) &&
             (object->character_context == -1 ||
              (g_unk009604b8 != 0 &&
               object->character_context == g_unk009604b8)) &&
             (always_push == 0 ||
              (g_unk00961930 != -1 &&
               object->p50->animations[g_unk00961930] != NULL))) {
    if (pushing) {
      if (object->f1250 > 0.0f && object->f1250 < 0.25f && slide) {
        object->f1250 = 0.25f;
      } else if (object->f1250 > 0.0f && object->f1250 < 0.25f &&
                 (g_unk009604b8 != -1 &&
                  object->character_context == g_unk009604b8)) {
        object->f1250 = 0.25f;
      }
    }
    if (object->f1250 >= 0.25f) {
      if (surface == 0x1e || surface == 0x1f || (object->flags1414 & 0x80000)) {
        SPINNER *spinner;
        if (g_unk009604b4 != -1 &&
            (spinner =
                 GizSpinner_Find((WORLDINFO_s *)(((Unk00659cc0World *)WORLD)),
                                 &object->collision_position, 1)) != NULL) {
          if ((i8)spinner->b89 == -1 && spinner->f90 <= 0.0f) {
            i32 i;
            for (i = 0; i < 8; i++) {
              if (((GameObject_s *)Player[i]) != NULL &&
                  ((GameObject_s *)Player[i]) != object &&
                  ((GameObject_s *)Player[i])->character_context ==
                      g_unk009604b4 &&
                  ((GameObject_s *)Player[i])->spinner == spinner) {
                break;
              }
            }
            if (i == 8) {
              object->character_context = (i8)g_unk009604b4;
              object->spinner = spinner;
              object->b9dd = (i8)surface;
              object->context_timer = 0.0f;
              if (pushing) {
                object->start_angle = wall_angle;
              }
              FastWeaponIn((GameObject_s *)object, 0);
              AlertSurroundingCreatures((GameObject_s *)object,
                                        &object->collision_position, 0);
              if (object->spinner->uflagsaa & 0x80) {
                GameCam_Blend(NULL, 1.0f, 0.0f, 1);
              }
              if (object->spinner->flags84 & 8) {
                Hint_SetComplete(g_unk00960e40);
              }
            }
          }
        } else if (g_unk009604bc != -1) {
          GIZOBSTACLE *obstacle = GizObstacle_FindNearest(
              (struct GIZOBSTACLESYS_s *)(((Unk65a100World *)WORLD)->obstacles),
              &object->collision_position, (GameObject_s *)object, &distance,
              7);
          if (obstacle != NULL && distance < 5.0625f &&
              ((obstacle->i94 & g_unk00ab06d4) == 0 || !object->player_active ||
               (g_unk009604b8 != -1 &&
                object->character_context == g_unk009604b8))) {
            object->character_context = (i8)g_unk009604bc;
            object->v964.z = 0.75f;
            object->obstacle = obstacle;
            object->b9dd = (i8)surface;
            object->context_timer = 0.0f;
            if (pushing) {
              object->start_angle = wall_angle;
            }
            FastWeaponIn((GameObject_s *)object, 0);
            GameCam_Blend(NULL, 0.5f, 0.0f, 1);
            AlertSurroundingCreatures((GameObject_s *)object,
                                      &object->collision_position, 0);
          }
        }
      } else if (object->supporting_platform_id == -1 &&
                 object->f1250 >= saved_push_timer) {
        object->character_context = (i8)g_unk009604b0;
      } else {
        object->character_context = (i8)g_unk009604b0;
      }
      if (object->character_context != -1) {
        object->context_animation = g_unk00961930;
        FUN_00659c10((Unk659c10Obj *)object);
      }
    }
  } else {
    i32 jump_nine = g_unk0096049c != -1 &&
                    object->character_context == g_unk0096049c &&
                    object->action_movement_state == 9;
    if ((object->p54->game_character->flags13c & 0x8000000) &&
        g_unk009604dc != -1 && object->supporting_platform_id == -1 &&
        !((u32)surface <= 31 &&
          (((Unk659a20Climb *)ClimbTypes)[surface].flags & 0x810581)) &&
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
        g_unk0096049c != -1 && object->character_context == g_unk0096049c &&
        ((object->action_movement_state == 0 && object->jump_sequence < 2) ||
         object->action_movement_state == 9) &&
        object->velocity.y > -1.25f && object->context_timer >= 0.25f) {
      object->character_context = (i8)g_unk009604dc;
      ResetAnimPacket((ANIMPACKET_s *)object->anim_packet, -1);
      object->context_animation = g_unk00961958;
      object->context_timer = AnimDuration(
          object->character_id, object->context_animation, 0.0f, 0.0f, 0);
      if (object->context_timer <= 0.0f) {
        object->context_timer = 0.3f;
      }
      object->landing_followup = 0;
      object->movement_facing_angle = wall_angle;
      object->velocity = v000;
      NewBuzzFrames(object->p112c->pad, 1, 0);
    }
  }

  if (g_unk009604bc != -1 && object->character_context == g_unk009604bc) {
    f32 direction = 0.0f;
    f32 old_timer = object->context_timer;
    i32 forward = 0;
    i32 backward = 0;
    i32 stopped = 0;
    i32 moving = 0;
    i32 can_push;
    f32 path_distance;
    object->context_timer += FRAMETIME;
    if ((object->p112c->buttons_pressed & g_unk0095f728) &&
        (object->player_active)) {
      FUN_005cf760((char *)object, 0, -1);
      object->f1250 = 0.0f;
      object->flags1310 |= 0x8000;
      GameCam_Blend(NULL, 0.5f, 0.0f, 1);
      return;
    }
    if (FUN_00659cc0(object, (Unk00659cc0Data *)object->obstacle,
                     (void **)&can_push)) {
      if (FUN_0065f4b0((char *)WORLD, &object->collision_position,
                       &path_distance, NULL, g_unk00ad1fd8, &path) != NULL &&
          path_distance < (f64)0.2f) {
        object->p1578 = path;
      } else {
        object->p1578 = NULL;
      }
      object->context_animation = g_unk00961934;
      if (object->p112c->input_magnitude > 0.0f) {
        u16 input_angle = GamePad_InputAngle((GameObject_s *)object,
                                             (GAMEPAD_s *)object->p112c);
        i32 difference = abs(RotDiff(input_angle, object->start_angle));
        if (difference < 0x31c7) {
          forward = 1;
          object->context_animation = g_unk00961930;
          if ((can_push & 2) && g_unk00961938 != -1 &&
              object->p50->animations[g_unk00961938] != NULL) {
            object->context_animation = g_unk00961938;
          }
        } else if ((can_push & 2) && difference > 0x4e38) {
          backward = 1;
          object->context_animation = g_unk0096193c;
        }
      } else if (object->p112c->buttons_held & g_unk0095f730) {
        u16 input_angle;
        direction = 1.0f;
        input_angle = GamePad_InputAngle((GameObject_s *)object,
                                         (GAMEPAD_s *)object->p112c);
        RotDiff(input_angle, object->start_angle);
        object->context_animation = g_unk0096193c;
      }
      if (((object->obstacle->i94 & g_unk00ab06d4) == 0 ||
           g_unk009604b8 == -1) &&
          object->context_animation == g_unk00961934) {
        if (g_unk00961934 != -1 &&
            object->p50->animations[g_unk00961934] != NULL) {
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
      object->context_animation = g_unk00961940;
      object->v964.z -= FRAMETIME;
      frame = AnimListFrame((CHARACTERMODEL_s *)object->p50,
                            object->context_animation, 0);
      if (old_timer < frame && object->context_timer > frame) {
        GameCam_NewShake(GameCam, 0.75f, 1.0f, 1.0f);
        NewRumble(object->p112c->pad,
                  qrand() * (f64)(1.0f / 65535.0f) * (f64)0.3f, 0);
        NewBuzzFrames(object->p112c->pad, 1, 0);
      }
      if (object->context_timer > AnimDuration(object->character_id,
                                               object->context_animation, 0.0f,
                                               0.0f, 1)) {
        if (g_unk009604bc != -1 && object->character_context == g_unk009604bc) {
          Hint_SetComplete(g_unk00960da0);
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
      if (g_unk00ad1d58 != NULL &&
          ((i32)g_unk00ad1d58(object, object->obstacle) & 1)) {
        if (object->obstacle->parts->state == 2) {
          stopped = 1;
        } else {
          moving = 1;
        }
        GizObstacle_SetPushControlled(object->obstacle, (GameObject_s *)object,
                                      1.0f);
      } else if (object->context_timer < 1.0f) {
        moving = 1;
      }
    } else if (direction == -1.0f) {
      if (g_unk00ad1d58 != NULL &&
          ((i32)g_unk00ad1d58(object, object->obstacle) & 2)) {
        if (object->obstacle->parts->state == 0) {
          stopped = 1;
        } else {
          moving = 1;
        }
        GizObstacle_SetPushControlled(object->obstacle, (GameObject_s *)object,
                                      -1.0f);
      }
    }
    if (stopped) {
      GIZOBSTACLE *obstacle = GizObstacle_FindNearest(
          (struct GIZOBSTACLESYS_s *)(((Unk65a100World *)WORLD)->obstacles),
          &object->collision_position, (GameObject_s *)object, &distance, 7);
      if (obstacle != NULL && distance < 6.25) {
        object->obstacle = obstacle;
        GameCam_Blend(NULL, 0.5f, 0.0f, 1);
        AlertSurroundingCreatures((GameObject_s *)object,
                                  &object->collision_position, 0);
      } else if (ParticlesPerSecond(3.0f, FRAMETIME) > 0) {
        NewBuzzFrames(object->p112c->pad, 1, 0);
      }
    } else if (moving) {
      GameCam_NewShake(GameCam, 0.75f, 1.0f, 1.0f);
      if (ParticlesPerSecond(5.0f, FRAMETIME) > 0) {
        NewBuzzFrames(object->p112c->pad, 2, 0);
      }
    }
  } else if (g_unk009604b4 != -1 &&
             object->character_context == g_unk009604b4) {
    if ((object->p112c->buttons_pressed & g_unk0095f728) &&
        (object->player_active)) {
      if (object->spinner != NULL && (object->spinner->uflagsaa & 0x80)) {
        GameCam_Blend(NULL, 1.0f, 0.0f, 1);
      }
      FUN_005cf760((char *)object, 0, -1);
      object->f1250 = 0.0f;
      object->flags1310 |= 0x8000;
      return;
    }
    if (FUN_005b46a0(object->spinner, (i8)object->b9dd) != 0) {
      if (object->player_active) {
        NewRumble(object->p112c->pad,
                  qrand() * (f64)(1.0f / 65535.0f) * (f64)0.4f, 0);
      }
      GameAudio_PlaySfx(0x4b, &object->collision_position, 0, 0);
    } else if (qrand() < 0x800) {
      GizSpinner_PushFail((GameObject_s *)object, object->spinner);
    } else {
      object->spinner->flags84 &= ~0x300;
    }
  } else if (g_unk009604b0 != -1 &&
             object->character_context == g_unk009604b0) {
    if (FUN_00609660((Unk609660Src *)object) == 0 && pushing) {
      if (g_unk009604a4 != -1 && (terrain_flags & 0x800000) == 0 &&
          surface != 0x1e && surface != 0x1f && g_unk00961924 != -1 &&
          object->p50->animations[g_unk00961924] != NULL &&
          (abs(angle_difference) > 0x78e3 || slide) &&
          object->character_context != g_unk009604a4 &&
          (object->player_active || object->use_action == 6)) {
        if (object->player_active == 1) {
          if (slide) {
            object->context_duration = 0.5f;
          } else {
            object->context_duration += FRAMETIME;
          }
          if (object->context_duration >= 0.5f) {
            object->character_context = (i8)g_unk009604a4;
            object->context_animation = g_unk00961924;
            object->context_duration = 0.0f;
          }
        } else {
          object->character_context = (i8)g_unk009604a4;
          object->context_animation = g_unk00961924;
        }
        if (object->character_context == g_unk009604a4 &&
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
      (((Unk659fb0Info *)CInfo)[object->character_context].flags & 0x2000)) {
    FastWeaponIn((GameObject_s *)object, 0);
    if (g_unk009604dc != -1 && object->character_context == g_unk009604dc) {
      PlayLandSfx((GameObject_s *)object, 0, 0);
    } else {
      PlayGruntSfx((GameObject_s *)object);
    }
    if (pushing) {
      object->start_angle = wall_angle;
    }
  }
}
