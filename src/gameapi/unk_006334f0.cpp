// gameapi/unk_006334f0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "area_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gizmo_unk.h"
#include "timer_unk.h"
// GizmoPickup gizmo callbacks (Mac GizmoPickups_* / GizmoPickup_*), named by
// their RegisterGizmo 0x636d40 slot.

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nu3d/pc/pc_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "../nu2api/numusic/sfx_id.h"
#include "anim_unk.h"
#include "fadesys_unk.h"
#include "gamecamera_unk.h"
#include "gamemsg_unk.h"
#include "gameobject_unk.h"
#include "playeritems_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

struct GIZMOPICKUPSYS_s {
  GIZMOPICKUPTYPE_s *types; // 0x00
  u8 pad4[0x8 - 0x4];
  u16 count; // 0x08
  u8 pada;
  i8 type_b; // 0x0b
  i8 type_c; // 0x0c
  i8 type_d; // 0x0d
  i8 type_e; // 0x0e
};
struct Unk0093e5a4;
extern Unk0093e5a4 g_unk0093e5a4;

struct Pk6352d0Obj;
// GLOBAL: LEGOBATMAN 0x009652c4
i32 pickup_gizmotype_id = -1;
// GLOBAL: LEGOBATMAN 0x009652c8
f32 g_unk009652c8 = 1.0f;
// GLOBAL: LEGOBATMAN 0x009652cc
f32 AreaPickupScale = 1.0f;
// GLOBAL: LEGOBATMAN 0x009652d0
f32 AreaPickupGravity = -10.0f;
// GLOBAL: LEGOBATMAN 0x009652d4
i32 g_unk009652d4 = -1;
// GLOBAL: LEGOBATMAN 0x009652d8
i32 g_unk009652d8 = -1;
// GLOBAL: LEGOBATMAN 0x009652dc
i32 g_unk009652dc = -1;
// GLOBAL: LEGOBATMAN 0x009652e4
GIZMOPICKUPSYS_s *GizmoPickupSys = (GIZMOPICKUPSYS_s *)&g_unk0093e5a4;
// GLOBAL: LEGOBATMAN 0x00965300
char *GizmoPickup_OutputName = "Collected";
// GLOBAL: LEGOBATMAN 0x00965314
f32 g_unk00965314 = -0.005f;
// GLOBAL: LEGOBATMAN 0x00acd9ac
i32 (*g_unk00acd9ac)(void) = 0;
// GLOBAL: LEGOBATMAN 0x00acd9b0
void *g_unk00acd9b0 = 0;
// GLOBAL: LEGOBATMAN 0x00acd9b4
void *g_unk00acd9b4 = 0;
// GLOBAL: LEGOBATMAN 0x00acd9c0
i32 (*g_unk00acd9c0)(Pk6352d0Obj *, f32 *) = 0;
// GLOBAL: LEGOBATMAN 0x00acd9c4
f32 g_unk00acd9c4[2] = {0};
// GLOBAL: LEGOBATMAN 0x00acd9cc
i32 g_unk00acd9cc = 0;
// FUNCTION: LEGOBATMAN 0x006334f0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00633590
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006335a0
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x006335c0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// from saga-pc legoapi/gizmopickups.cpp (PickupSetRotationX)
// FUNCTION: LEGOBATMAN 0x006335e0
static void PickupSetRotationX(f32 *matrix, i32 angle) {
  f32 cosine = NuCosApprox(angle);
  f32 sine = NuSinApprox(angle);
  NuVec4Copy(&matrix[0], &((f32 *)&vumtx_identity)[0]);
  matrix[4] = 0.0f;
  matrix[5] = cosine;
  matrix[6] = sine;
  matrix[7] = 0.0f;
  matrix[8] = 0.0f;
  matrix[9] = -sine;
  matrix[10] = cosine;
  matrix[11] = 0.0f;
  NuVec4Copy(&matrix[12], &((f32 *)&vumtx_identity)[12]);
}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).

typedef struct GIZMOPICKUPPROGRESS_s {
  u32 collected[16]; // 0x00
  u32 enabled[16];   // 0x40
  u32 visible[16];   // 0x80
  u32 activated[16]; // 0xc0
} GIZMOPICKUPPROGRESS;
struct GIZMOSYS_s;

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

struct GIZMOPICKUPSYS_s;
// FUNCTION: LEGOBATMAN 0x00633670
static void NuMtxSetRotationYInline(f32 *m, i32 a);
// FUNCTION: LEGOBATMAN 0x00633710
static void NuMtxRotateYInline(f32 *m, i32 a);
// FUNCTION: LEGOBATMAN 0x006337e0
static void NuMtxRotateZInline(f32 *m, i32 a);

// FUNCTION: LEGOBATMAN 0x006338b0
void Unk_006338b0(GIZMOPICKUPSYS_s *value) { GizmoPickupSys = value; }

// FUNCTION: LEGOBATMAN 0x006338c0
GIZMOPICKUPSYS_s *GetGizmoPickupSys() { return GizmoPickupSys; }

struct PickV2 {
  char pad0[0x7c];
  u32 flags;
};
struct PickV1 {
  char pad0[0x64];
  u32 flags;
};
struct PickV {
  char pad0[0x12c];
  PickV1 *a;
  PickV2 *b;
};
// GLOBAL: LEGOBATMAN 0x00acd810
extern i32 g_unk00acd810;
// FUNCTION: LEGOBATMAN 0x006338d0
i32 FUN_006338d0(PickV *o) {
  if (o->a->flags & 0x80000)
    return 1;
  if (o->b) {
    u32 f = o->b->flags;
    if (f & 0x200100)
      return 1;
    if (g_unk00acd810 && (f & 1))
      return 1;
  }
  return 0;
}
struct GameObject_s;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[];
// GLOBAL: LEGOBATMAN 0x00ab3984
extern GameObject_s *player2;
// GLOBAL: LEGOBATMAN 0x00ab0848
extern f32 DrawBuildUpTime;
// GLOBAL: LEGOBATMAN 0x009cb33c
extern i32 netclient;
struct nuvec_s;
// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s v000;

struct PickupValue00633910 {
  i16 icon;
  u16 score;
  char pad4[0x3c - 4];
};
struct Unk0093e348;
// GLOBAL: LEGOBATMAN 0x0093e348
extern Unk0093e348 g_unk0093e348[];
void PlaySfx(char *name, nuvec_s *position);
i32 qrand(void);
void MakePartVector(nuvec_s *out, nuvec_s *normal, f32 scale);
// The trailing flag is pushed by this caller; the callees never read it.
void FUN_0048e9e0(i32 coins, nuvec_s *position, i32 player, f32 unused,
                  void *owner, i32 random_types, i32 panel);
void FUN_0048d480(void *a, void *b, void *c, f32 d, f32 e, i32 f);
void FUN_0048d2c0(void *a, void *b, f32 c, f32 d, i32 e);
void FUN_0048d870(void *a, void *b, f32 c, f32 d, i32 e);
struct WORLDINFO_s;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
// GLOBAL: LEGOBATMAN 0x00ab084c
extern i32 ChallengeMode;
// GLOBAL: LEGOBATMAN 0x00aca57c
extern i32 g_unk00aca57c;
// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 VehicleArea;
i32 Arcade_GetMode(u32 *flags);
struct MISSIONSYS_s;
struct MISSIONDATA_s;
MISSIONDATA_s *Mission_Active(MISSIONSYS_s *ms);

// FUNCTION: LEGOBATMAN 0x00633910
void AddPickups(i32 coins, i32 hearts, i32 torpedoes, i32 powerups,
                nuvec_s *position, nuvec_s *direction, f32 unused,
                i32 player_id, f32 speed, f32 lifetime, GameObject_s *owner,
                i32 random_types, i32 panel) {
  PickV *world = (PickV *)WorldInfo_CurrentlyActive();
  f32 scale = AreaPickupScale;
  u32 arcade_flags;
  Arcade_GetMode(&arcade_flags);
  if (arcade_flags & 0x10) {
    coins = torpedoes = 0;
  }
  if (world->b) {
    if (world->b->flags & 0x40000) {
      coins = 0;
    }
    if ((world->b->flags & 0x104) == 4) {
      random_types = 0;
    }
  }
  i32 to_panel;
  if (g_unk00aca57c) {
    player_id = qrand() / 32768;
    to_panel = 1;
  } else if (FUN_006338d0(world)) {
    to_panel = 1;
    if (player_id == -1) {
      if (player2) {
        player_id = qrand() / 32768;
      } else if (Player[0] && (*(u32 *)((char *)Player[0] + 0x1fc) & 0x80)) {
        player_id = 0;
      } else {
        player_id = 1;
      }
    }
  } else {
    to_panel = player_id == -1 ? 0 : panel;
  }
  if (ChallengeMode || Mission_Active(NULL)) {
    coins = 0;
  }
  if (speed == 1.0f) {
    speed *= scale;
  }
  u8 counts[32];
  memset(counts, 0, sizeof(counts));
  if (netclient) {
    return;
  }
  i32 remainder = coins % 10;
  if (remainder > 0) {
    coins -= remainder;
  }
  if (coins > 512000) {
    coins = 512000;
  }
  if (coins > 0) {
    PlaySfx("CoinsLand", position);
  }
  i32 remaining = coins;
  if (random_types && g_unk00acd9ac) {
    while (remaining > 0) {
      i32 type;
      i32 score;
      do {
        type = g_unk00acd9ac();
        score =
            ((PickupValue00633910 *)((char *)g_unk0093e348 + 0x10))[type].score;
      } while (remaining - score < 0);
      ++counts[type];
      remaining -= score;
    }
  } else if ((*(void (*(*))(i32 coins, u8 *counts))&g_unk00acd9b0)) {
    (*(void (*(*))(i32 coins, u8 *counts))&g_unk00acd9b0)(coins, counts);
  }
  if (player_id != 0 && player_id != 1) {
    player_id = -1;
  }
  nuvec_s velocity;
  if (to_panel) {
    if (coins > 0) {
      DrawBuildUpTime = (f32)(g_unk009652c8 + 1.0);
    }
    FUN_0048e9e0(coins, position, player_id, speed, owner, random_types, 1);
  } else if ((*(void (*(*))(u8 *counts, nuvec_s *direction, nuvec_s *position,
                            f32 speed, f32 lifetime,
                            f32 scale))&g_unk00acd9b4)) {
    (*(void (*(*))(u8 *counts, nuvec_s *direction, nuvec_s *position, f32 speed,
                   f32 lifetime, f32 scale))&g_unk00acd9b4)(
        counts, direction, position, speed, lifetime, scale);
  }
  i32 both_players;
  if (hearts > 0 && VehicleArea && Player[0] &&
      (*(u32 *)((char *)Player[0] + 0x1fc) & 0x80) && Player[1] &&
      (*(u32 *)((char *)Player[1] + 0x1fc) & 0x80)) {
    hearts = 2;
    both_players = 1;
  } else {
    both_players = 0;
  }
  for (i32 i = 0; i < hearts; i++) {
    if (to_panel) {
      velocity = v000;
    } else {
      MakePartVector(&velocity, direction, speed);
    }
    GameObject_s *recipient = NULL;
    if (both_players) {
      recipient = i == 0 ? Player[0] : Player[1];
    } else if (owner) {
      recipient = owner;
    } else {
      GameObject_s *eligible[2];
      i32 count = 0;
      if (Player[0] && (*(u32 *)((char *)Player[0] + 0x1fc) & 0x80)) {
        eligible[count++] = Player[0];
      }
      if (Player[1] && (*(u32 *)((char *)Player[1] + 0x1fc) & 0x80)) {
        eligible[count++] = Player[1];
      }
      if (count > 0) {
        recipient = eligible[count == 1 ? 0 : qrand() / 32768];
      }
    }
    FUN_0048d480(recipient, position, &velocity, scale, lifetime, 1);
  }
  for (i32 j = 0; j < torpedoes; j++) {
    MakePartVector(&velocity, direction, speed);
    FUN_0048d2c0(position, &velocity, scale, lifetime, 1);
  }
  if (!FUN_006338d0(world)) {
    for (i32 k = 0; k < powerups; k++) {
      MakePartVector(&velocity, direction, speed);
      FUN_0048d870(position, &velocity, scale, lifetime, 1);
    }
  }
}

void EnableShadowMapRendering(i32 enable);
void ResetShadowMapRendering(void);

// FUNCTION: LEGOBATMAN 0x00633e40
static i32 FindPickupTypeIndex(u8 type_code) {
  i32 index;
  for (index = 0; index < GizmoPickupSys->count; ++index) {
    if ((u8)GizmoPickupSys->types[index].code == type_code) {
      return index;
    }
  }
  return 0;
}
// Keeps FindPickupTypeIndex alive and static until its callers are in this
// file.
void Unk_InlineUser_00633e40(u8 *codes, i32 *out) {
  out[0] = FindPickupTypeIndex(codes[0]);
  out[1] = FindPickupTypeIndex(codes[1]);
}
struct Unk_WorldInfo5220Entry;

// FUNCTION: LEGOBATMAN 0x00633e70
Unk_WorldInfo5220Entry *FUN_00633e70(WORLDINFO_s *world, nuvec_s *position,
                                     f32 *distance_squared) {
  Unk_WorldInfo5220Entry *pickup = world->p5220->list;
  Unk_WorldInfo5220Entry *nearest = NULL;
  f32 best_distance = 1000000000.0f;
  f32 distance;
  i32 index;
  for (index = 0; index < world->p5220->count; ++index, ++pickup) {
    distance = NuVecDistSqr(position, &pickup->position, NULL);
    if (distance < best_distance) {
      best_distance = distance;
      nearest = pickup;
    }
  }
  if (distance_squared != NULL) {
    *distance_squared = best_distance;
  }
  return nearest;
}
struct Unk633ef0Bits {
  u16 pad : 4;
  u16 drawn : 1;
  u16 rest : 11;
};
struct Unk633ef0Type { // GIZMOPICKUPTYPE_s
  u8 pad0[0xe];
  u8 flags;           // 0x0e
  u8 disabled;        // 0x0f
  i16 first_model_id; // 0x10
  u8 pad12[2];
  f32 shadow_radius_x; // 0x14
  u8 pad18[0x2e - 0x18];
  i16 overlay_model_id;  // 0x2e
  i16 overlay_model_id2; // 0x30
  u8 pad32[0x3c - 0x32];
};
struct Unk633ef0Level {
  u8 pad0[0xa9];
  u8 intensity; // 0xa9
};
void FUN_007328a0(nuvec_s *p, f32 r, i32 a, u16 b, u16 c, u16 d);
i32 FUN_0073c990(f32 v);
struct nuhspecial_s;
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
f32 NuFmod(f32 a, f32 b);
typedef struct MISSIONSYS_s MISSIONSYS;
// GLOBAL: LEGOBATMAN 0x00acd7f8
extern MISSIONSYS *MissionSys;
i32 Missions_PickupsOff(MISSIONSYS_s *ms);

// from saga-pc legoapi/gizmopickups.cpp (GizmoPickups_DrawList)
// FUNCTION: LEGOBATMAN 0x00633ef0
static void FUN_00633ef0(Unk_WorldInfo5220Entry *pickup, WORLDINFO_s *world,
                         i32 count) {
  i32 index;
  i32 model_index;
  Unk633ef0Type *type;
  f32 matrix[16];
  nuvec_s shadow_position;
  nuvec_s scale;
  f32 draw_distance;
  f32 maximum_distance_squared;
  f32 shadow_distance_squared;
  f32 dx;
  f32 dz;
  f32 distance_squared;
  f32 factor;
  if (pickup == NULL || Missions_PickupsOff((MISSIONSYS_s *)MissionSys)) {
    return;
  }
  NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f);
  draw_distance = world->p5220->draw_distance;
  if (VehicleArea != 0 && draw_distance < 100.0) {
    draw_distance = 100.0f;
  }
  maximum_distance_squared = draw_distance * draw_distance;
  shadow_distance_squared =
      (f32)((draw_distance * 0.5) * (draw_distance * 0.5));
  for (index = 0; index < count; ++index, ++pickup) {
    if (!(pickup->state & 1)) {
      continue;
    }
    pickup->state &= ~0x10;
    if (!pickup->visible || pickup->collected || !(pickup->state & 0x20) ||
        ((i8)pickup->b24 >= 0 && world->p2ad8[(i8)pickup->b24] == 0)) {
      continue;
    }
    if ((pickup->state & 0x40) && GizmoPickupSys->type_c != -1) {
      type = &((Unk633ef0Type *)GizmoPickupSys->types)[GizmoPickupSys->type_c];
    } else if ((pickup->state & 0x100) && GizmoPickupSys->type_e != -1) {
      type = &((Unk633ef0Type *)GizmoPickupSys->types)[GizmoPickupSys->type_e];
    } else {
      type = &((Unk633ef0Type *)GizmoPickupSys->types)[pickup->type_index];
    }
    if (type->disabled != 0) {
      continue;
    }
    dx = pickup->position.x - *(f32 *)((u8 *)GameCam + 0x11c);
    dz = pickup->position.z - *(f32 *)((u8 *)GameCam + 0x124);
    distance_squared = dx * dx + dz * dz;
    if (distance_squared > maximum_distance_squared) {
      continue;
    }
    model_index = type->first_model_id + pickup->b16;
    if (world->lev_objs[model_index].active != 0) {
      if (type->flags & 1) {
        PickupSetRotationX(matrix,
                           (i32)(NuSinApprox(pickup->s26 * 2) * 1820.0));
        NuMtxRotateYInline(matrix, pickup->s26);
        NuMtxTranslate((numtx_s *)matrix, &pickup->position);
      } else if (type->flags & 2) {
        NuMtxSetRotationYInline(matrix, pickup->s26);
        NuMtxTranslate((numtx_s *)matrix, &pickup->position);
      } else {
        NuMtxSetTranslation((numtx_s *)matrix, &pickup->position);
      }
      if (AreaPickupScale != 1.0f) {
        NuMtxPreScaleU((numtx_s *)matrix, AreaPickupScale);
      }
      if (pickup->b15 & 8) {
        ResetShadowMapRendering();
      }
      ((Unk633ef0Bits *)&pickup->state)->drawn =
          NuSpecialDrawAt(&world->lev_objs[model_index].special,
                          (numtx_s *)matrix) != 0;
      if ((pickup->state & 0x10) &&
          (type->overlay_model_id != -1 || type->overlay_model_id2 != -1)) {
        ResetShadowMapRendering();
        scale.x = scale.y = scale.z = AreaPickupScale;
        if (world->lev_objs[type->overlay_model_id].active != 0) {
          NuMtxSetScale((numtx_s *)matrix, (nuvec_s *)&scale);
          NuMtxRotateZInline(
              matrix, -(i32)(u16)(i32)(NuFmod(GameTimer.time_elapsed, 15.0f) /
                                       15.0 * 65536.0));
          NuMtxMulR((numtx_s *)matrix, (numtx_s *)matrix, &GameCam->render_mtx);
          NuMtxTranslate((numtx_s *)matrix, &pickup->position);
          NuSpecialDrawAt(&world->lev_objs[type->overlay_model_id].special,
                          (numtx_s *)matrix);
        }
        if (world->lev_objs[type->overlay_model_id2].active != 0) {
          NuMtxSetScale((numtx_s *)matrix, (nuvec_s *)&scale);
          NuMtxRotateZInline(matrix,
                             (u16)(i32)(NuFmod(GameTimer.time_elapsed, 15.0f) /
                                        15.0 * 65536.0));
          NuMtxMulR((numtx_s *)matrix, (numtx_s *)matrix, &GameCam->render_mtx);
          NuMtxTranslate((numtx_s *)matrix, &pickup->position);
          NuSpecialDrawAt(&world->lev_objs[type->overlay_model_id2].special,
                          (numtx_s *)matrix);
        }
        EnableShadowMapRendering(0);
      }
      if (pickup->b15 & 8) {
        EnableShadowMapRendering(0);
      }
    }
    if (VehicleArea == 0 && pickup->shadow_y != 2000000.0 &&
        distance_squared < shadow_distance_squared) {
      shadow_position.x = pickup->position.x;
      shadow_position.y = pickup->shadow_y + 0.005f;
      shadow_position.z = pickup->position.z;
      factor = 1.0f - distance_squared / shadow_distance_squared;
      FUN_007328a0(
          (nuvec_s *)&shadow_position, type->shadow_radius_x,
          (i32)(factor * ((Unk633ef0Level *)world->current_level)->intensity),
          pickup->rot_x, 0, pickup->rot_z);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00634420
void GizmoPickups_Draw(char *obj) {
  if (obj != 0) {
    if (CUTSTOPGAME == 0 ||
        (*(unsigned char *)(*(char **)(obj + 0x12c) + 0x64) & 0xe0) == 0) {
      EnableShadowMapRendering(0);
      int *p = *(int **)(obj + 0x5220);
      FUN_00633ef0((Unk_WorldInfo5220Entry *)p[0], (WORLDINFO_s *)obj, p[2]);
      FUN_00633ef0((Unk_WorldInfo5220Entry *)(*(int **)(obj + 0x5220))[1],
                   (WORLDINFO_s *)obj, 0x40);
      ResetShadowMapRendering();
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00634480
i32 GizmoPickups_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL)
    return (u16)world->current_level->max_pickups;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006344a0
void GizmoPickups_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr,
                            void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  for (i32 i = 0; i < world->p5220->count; i++) {
    Unk_WorldInfo5220Entry *pickup = &world->p5220->list[i];
    if (pickup->b15 & 2)
      AddGizmo(gizmo_sys, type_id, NULL, pickup);
  }
}

// FUNCTION: LEGOBATMAN 0x00634500
char *GizmoPickup_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((Unk_WorldInfo5220Entry *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x00634510
i32 GizmoPickup_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
  return ((Unk_WorldInfo5220Entry *)gizmo->object)->collected;
}

// FUNCTION: LEGOBATMAN 0x00634530
char *GizmoPickup_GetOutputName(GIZMO *gizmo, i32 output) {
  return GizmoPickup_OutputName;
}

// FUNCTION: LEGOBATMAN 0x00634540
i32 GizmoPickup_GetNumOutputs(GIZMO *gizmo) { return 1; }

extern "C" void
SuperCounter_ActivateGizmoPickup(GIZMO *gizmo, Unk_WorldInfo5220Entry *pickup);
i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);

// FUNCTION: LEGOBATMAN 0x00634550
void GizmoPickup_Activate(GIZMO *gizmo, i32 active) {
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  if (gizmo == NULL)
    return;
  Unk_WorldInfo5220Entry *pickup = (Unk_WorldInfo5220Entry *)gizmo->object;
  pickup->enabled = active != 0;
  if (active) {
    SuperCounter_ActivateGizmoPickup(gizmo, pickup);
    if (pickup->state & 2) {
      pickup->state |= 0x80;
      GIZMOPICKUPSYS_s *sys = GizmoPickupSys;
      i32 type;
      if ((pickup->state & 0x40) && sys->type_c != -1)
        type = sys->type_c;
      else if ((pickup->state & 0x100) && sys->type_e != -1)
        type = sys->type_e;
      else
        type = pickup->type_index;
      GIZMOPICKUPTYPE_s *t = &sys->types[type];
      if (ChallengeMode) {
        if (!(t->flags & 0x20))
          goto done;
      } else if (t->flags & 0x20) {
        goto done;
      }
      if (Mission_Active(NULL) == NULL) {
        if (t->sfx != NULL)
          PlaySfx(t->sfx, &pickup->position);
        if (t->debris != -1)
          AddGameDebris((APIDEBRISSYS_s *)world->p138, t->debris,
                        &pickup->position);
      }
    done:;
    }
  }
  if (pickup->b17 != 0) {
    Unk_WorldInfo5220Entry *other = world->p5220->list;
    for (i32 i = 0; i < world->p5220->count; i++, other++) {
      if (other->b17 == pickup->b17) {
        u32 on = active & 1;
        other->enabled = on;
        other->visible = on;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006346a0
void *GizmoPickups_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(GIZMOPICKUPPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x006346c0
void GizmoPickups_ClearProgress(void *world, void *progress_ptr) {
  GIZMOPICKUPPROGRESS *progress = (GIZMOPICKUPPROGRESS *)progress_ptr;
  if (progress != NULL) {
    memset(progress->visible, -1, sizeof(progress->visible));
    memset(progress->enabled, -1, sizeof(progress->enabled));
    memset(progress->collected, 0, sizeof(progress->collected));
    memset(progress->activated, 0, sizeof(progress->activated));
  }
}

// FUNCTION: LEGOBATMAN 0x00634710
void GizmoPickups_StoreProgress(void *world_ptr, void *unused,
                                void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  GIZMOPICKUPPROGRESS *progress = (GIZMOPICKUPPROGRESS *)progress_ptr;
  if (progress == NULL)
    return;
  memset(progress->visible, -1, sizeof(progress->visible));
  memset(progress->enabled, -1, sizeof(progress->enabled));
  memset(progress->collected, 0, sizeof(progress->collected));
  memset(progress->activated, 0, sizeof(progress->activated));
  if (world == NULL)
    return;
  Unk_WorldInfo5220Entry *pickup = world->p5220->list;
  if (pickup != NULL) {
    for (i32 i = 0; i < world->p5220->count; i++, pickup++) {
      if (i >= 512)
        break;
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      if (!pickup->visible)
        progress->visible[word] &= ~bit;
      if (!pickup->enabled)
        progress->enabled[word] &= ~bit;
      if (pickup->collected)
        progress->collected[word] |= bit;
      if (pickup->activated)
        progress->activated[word] |= bit;
    }
  }
}

void GizmoPickups_Draw(char *obj);
struct Unk636d00Sys {
  int a, b, c;
};
struct Unk636d00Obj {
  char pad0[0x5220];
  Unk636d00Sys *sys;
};
void GizmoPickups_Update(struct Unk636d00Obj *o, void *unused, f32 dt);

// GLOBAL: LEGOBATMAN 0x00aca554
extern AREADATA *ADataList;
// GLOBAL: LEGOBATMAN 0x00aca560
extern i32 AREACOUNT;
// GLOBAL: LEGOBATMAN 0x00aca894
extern LEVELDATA_s *LDataList;
// GLOBAL: LEGOBATMAN 0x00aca578
extern i32 BonusArea;

// FUNCTION: LEGOBATMAN 0x006347e0
static f32 GizmoPickupsAreaScaleUnk006347e0(i32 area) {
  if (area >= 0 && area < AREACOUNT) {
    u32 flags = ADataList[area].flags;
    if (flags & 0x200)
      return 6.0f;
    if (flags & 1) {
      if (BonusArea != 0)
        return 3.0f;
      return 5.0f;
    }
  }
  return 1.0f;
}

// FUNCTION: LEGOBATMAN 0x00634830
static f32 GizmoPickupsAreaGravityUnk00634830(i32 area, i32 level) {
  if (area >= 0 && area < AREACOUNT) {
    u32 flags = ADataList[area].flags;
    if ((flags & 0x200) && !(LDataList[level].flags & 0x400000))
      return 0.0f;
    if (flags & 1)
      return -20.0f;
  }
  return -6.0f;
}

// FUNCTION: LEGOBATMAN 0x00634880
// version is on the stack, area/dist in ecx/edx: version must be the first
// parameter (last, it lands in eax). Mac inlines it; order of the other two
// is unproven.
static void GizmoPickupsFixDrawDistanceUnk00634880(i32 version, i32 area,
                                                   f32 *dist) {
  if (version > 6)
    return;
  if (version <= 5 && *dist < 10.0f)
    *dist = 10.0f;
  if (area >= 0 && area < AREACOUNT && (ADataList[area].flags & 1) &&
      *dist < 100.0)
    *dist = 100.0f;
}

// FUNCTION: LEGOBATMAN 0x006348e0
void GizmoPickups_SetAreaGlobals(WORLDINFO_s *world) {
  if (world->p5220 != NULL) {
    AreaPickupScale = world->p5220->pickup_scale;
    AreaPickupGravity = world->p5220->gravity;
  } else {
    AreaPickupScale = GizmoPickupsAreaScaleUnk006347e0(world->i124);
    AreaPickupGravity =
        GizmoPickupsAreaGravityUnk00634830(world->i124, world->level_idx);
  }
}

// FUNCTION: LEGOBATMAN 0x00634940
void *GizmoPickups_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  world->buf104.addr = (world->buf104.addr + 3) & ~3;
  world->p5220 = (Unk_WorldInfo5220 *)world->buf104.addr;
  world->buf104.addr += sizeof(Unk_WorldInfo5220);
  memset(world->p5220, 0, sizeof(Unk_WorldInfo5220));
  world->p5220->draw_distance =
      world->area != NULL && (world->area->flags & 1) ? 100.0f : 10.0f;
  f32 scale;
  if (world->i124 >= 0 && world->i124 < AREACOUNT) {
    u32 flags = ADataList[world->i124].flags;
    if (flags & 0x200)
      scale = 6.0f;
    else if (flags & 1)
      scale = BonusArea != 0 ? 3.0f : 5.0f;
    else
      scale = 1.0f;
  } else {
    scale = 1.0f;
  }
  world->p5220->pickup_scale = scale;
  f32 gravity;
  if (world->i124 >= 0 && world->i124 < AREACOUNT) {
    u32 flags = ADataList[world->i124].flags;
    if ((flags & 0x200) && !(LDataList[world->level_idx].flags & 0x400000))
      gravity = 0.0f;
    else if (flags & 1)
      gravity = -20.0f;
    else
      gravity = -6.0f;
  } else {
    gravity = -6.0f;
  }
  world->p5220->gravity = gravity;
  if ((u16)world->current_level->max_pickups > 0) {
    world->buf104.addr = (world->buf104.addr + 3) & ~3;
    world->p5220->list = (Unk_WorldInfo5220Entry *)world->buf104.addr;
    world->buf104.addr +=
        (u16)world->current_level->max_pickups * sizeof(Unk_WorldInfo5220Entry);
  }
  world->buf104.addr = (world->buf104.addr + 3) & ~3;
  world->p5220->temp_list = (Unk_WorldInfo5220Entry *)world->buf104.addr;
  world->buf104.addr += 0x40 * sizeof(Unk_WorldInfo5220Entry);
  return world->p5220;
}

// FUNCTION: LEGOBATMAN 0x00634af0
void GizmoPickup_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo != NULL)
    ((Unk_WorldInfo5220Entry *)gizmo->object)->visible = visible != 0;
}

struct PICKUPLEVELLIST_s {
  char names[10][8]; // 0x00
  u8 count;          // 0x50
  u8 pad51[3];
};

// GLOBAL: LEGOBATMAN 0x009ca98c
extern f32 g_unk009ca98c;
// GLOBAL: LEGOBATMAN 0x009f7a44
extern "C" nuvec_s ShadNorm; // C data in terrain.c (Mac: _ShadNorm)
struct SC_LEVELSAVE;
// GLOBAL: LEGOBATMAN 0x00aca8fc
extern SC_LEVELSAVE *g_unk00aca8fc;
// GLOBAL: LEGOBATMAN 0x00aca594
struct AREASAVE_s;
extern AREASAVE_s *Game_AreaSave;

extern "C" void NewTerrPlatformsOff(void);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
struct NUGSCN_s;
i16 NuPortalWhichRoom(NUGSCN_s *scene, nuvec_s *pos);
struct SC_COUNTER;
struct Unk636930Gizmo {
  u8 *object;
  u8 pad4[2];
  u8 type_id; // 0x06
};
struct SC_PICKUP {
  char pad0[4];
  Unk636930Gizmo *position_gizmo;
};
struct SC_COUNTER *
SuperCounter_FindFromNameAndLevel(char *name, WORLDINFO_s *world_,
                                  struct SC_PICKUP **pickup_out);
struct SUPERCOUNTER;
i32 SuperCounter_AnyCollected(struct SUPERCOUNTER *counter_,
                              WORLDINFO_s *world_);

static inline i32 GizmoPickup_FindType(char code) {
  for (i32 i = 0; i < GizmoPickupSys->count; i++) {
    if (GizmoPickupSys->types[i].code == code)
      return i;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00634b20
static void GizmoPickup_Init(WORLDINFO_s *world,
                             Unk_WorldInfo5220Entry *pickup) {
  pickup->type_index = GizmoPickup_FindType(pickup->type_code);
  NewTerrPlatformsOff();
  f32 y = GameShadow(NULL, &pickup->position, g_unk009ca98c, -1);
  pickup->shadow_y = y;
  if (y != 2000000.0) {
    if (pickup->position.y <= y)
      pickup->shadow_y = 2000000.0f;
    else
      FindAnglesZX(&ShadNorm, &pickup->rot_x, &pickup->rot_z);
  }
  pickup->state = (pickup->state & ~0x18) | 7;
  if (GizmoPickupSys->types[pickup->type_index].variants > 0)
    pickup->b16 =
        qrand() /
        (0xffff / GizmoPickupSys->types[pickup->type_index].variants + 1);
  else
    pickup->b16 = 0;
  pickup->b24 =
      world->scn140 != NULL
          ? NuPortalWhichRoom((NUGSCN_s *)world->scn140, &pickup->position)
          : -1;
  pickup->s26 = qrand();
  pickup->f28 = 0.0f;
  pickup->state = (pickup->state & ~0x40) | 0x20;
}
// GLOBAL: LEGOBATMAN 0x00ab0898
extern i32 SuperStory;

// FUNCTION: LEGOBATMAN 0x00634c70
// 2 instructions: type_index/type_d compare loads get edx/ecx swapped.
void GizmoPickups_Reset(void *world_ptr, void *unused, void *progress_ptr) {
  for (i32 i = 0; i < GizmoPickupSys->count; i++) {
    GizmoPickupSys->types[i].f34 =
        GizmoPickupSys->types[i].f1c * GizmoPickupSys->types[i].f14;
    GizmoPickupSys->types[i].f38 =
        GizmoPickupSys->types[i].f1c * GizmoPickupSys->types[i].f18;
  }
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world == NULL)
    return;
  Unk_WorldInfo5220Entry *pickup = world->p5220->list;
  if (pickup != NULL) {
    GIZMOPICKUPPROGRESS *progress = (GIZMOPICKUPPROGRESS *)progress_ptr;
    for (i32 i = 0; i < world->p5220->count; i++, pickup++) {
      i8 value27;
      GizmoPickup_Init(world, pickup);
      if (progress != NULL && i < 0x200) {
        i32 word = i / 32;
        u32 bit = 1 << (i & 31);
        pickup->visible = (progress->visible[word] & bit) != 0;
        pickup->enabled = (progress->enabled[word] & bit) != 0;
        pickup->collected = (progress->collected[word] & bit) != 0;
        pickup->activated = (progress->activated[word] & bit) != 0;
        if ((pickup->b15 & 1) && !pickup->activated)
          pickup->state &= ~6;
      } else if (pickup->b15 & 1) {
        pickup->state &= ~6;
      }
      value27 = GizmoPickupSys->type_b;
      if (value27 != -1 && pickup->type_index == value27) {
        if (SuperStory != 0) {
          pickup->state |= 0x40;
        } else if ((PICKUPLEVELLIST_s *)g_unk00aca8fc != NULL) {
          for (i32 j = 0;
               j < ((PICKUPLEVELLIST_s *)g_unk00aca8fc)[world->level_idx].count;
               j++) {
            if (NuStrICmp(pickup->name,
                          ((PICKUPLEVELLIST_s *)g_unk00aca8fc)[world->level_idx]
                              .names[j]) == 0) {
              pickup->state |= 0x40;
              break;
            }
          }
        }
        if (!(pickup->state & 0x40)) {
          void *counter =
              SuperCounter_FindFromNameAndLevel(pickup->name, world, NULL);
          if (counter != NULL &&
              SuperCounter_AnyCollected((struct SUPERCOUNTER *)counter, world))
            pickup->state |= 0x40;
        }
      }
      if (GizmoPickupSys->type_d != -1 &&
          pickup->type_index == GizmoPickupSys->type_d) {
        if (SuperStory != 0 ||
            (((u8 *)Game_AreaSave) != NULL &&
             (((u8 *)Game_AreaSave)[world->i124 * 12 + 7] & 1)))
          pickup->state |= 0x100;
      }
    }
  }
  if (world->p5220->temp_list != NULL)
    memset(world->p5220->temp_list, 0, 0xb00);
}

// FUNCTION: LEGOBATMAN 0x00634ee0
nuvec_s *GizmoPickup_GetPos(GIZMO *gizmo) {
  if (gizmo == NULL)
    return NULL;
  return &((Unk_WorldInfo5220Entry *)gizmo->object)->position;
}

void GizmoPickups_PostLoad(void *a, void *b);

extern "C" i32 EdFileReadInt(void);
extern "C" char EdFileReadChar(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);

// FUNCTION: LEGOBATMAN 0x00634ef0
i32 GizmoPickups_Load(void *world_ptr, void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world->p5220->count == 0) {
    i32 version = EdFileReadInt();
    world->p5220->count = EdFileReadInt();
    if (version >= 3)
      world->p5220->f10 = EdFileReadInt();
    if (version >= 5) {
      world->p5220->draw_distance = EdFileReadFloat();
      world->p5220->pickup_scale = EdFileReadFloat();
      if (version == 5)
        world->p5220->pickup_scale =
            GizmoPickupsAreaScaleUnk006347e0(world->i124);
    } else {
      world->p5220->pickup_scale = 1.0f;
    }
    GizmoPickupsFixDrawDistanceUnk00634880(version, world->i124,
                                           &world->p5220->draw_distance);
    world->p5220->gravity =
        GizmoPickupsAreaGravityUnk00634830(world->i124, world->level_idx);
    Unk_WorldInfo5220Entry *pickup = world->p5220->list;
    for (i32 i = 0; i < world->p5220->count; i++, pickup++) {
      EdFileRead(pickup->name, 8);
      EdFileReadNuVec(&pickup->position);
      pickup->type_code = EdFileReadChar();
      if (version >= 2)
        pickup->b15 = EdFileReadChar();
      if (version >= 4)
        pickup->b17 = EdFileReadChar();
    }
    return 1;
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x009652e0
f32 g_unk009652e0 = 3.0f;
// GLOBAL: LEGOBATMAN 0x00965304
f32 HudCoinAdjustY = -0.006f;
// GLOBAL: LEGOBATMAN 0x00965308
f32 g_unk00965308 = 0.5f;
// GLOBAL: LEGOBATMAN 0x0096530c
f32 g_unk0096530c = 0.5f;
// GLOBAL: LEGOBATMAN 0x00965310
f32 g_unk00965310 = 0.05f;
// GLOBAL: LEGOBATMAN 0x00965318
i32 g_unk00965318[1] = {-1};
// GLOBAL: LEGOBATMAN 0x0096531c
i32 g_unk0096531c = -1;
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name);

typedef void (*Pk635620Fn)(WORLDINFO_s *, Unk_WorldInfo5220Entry *, i32,
                           GameObject_s *, i32);
// GLOBAL: LEGOBATMAN 0x00aca430
extern i32 g_unk00aca430;
void PlaySfx(char *name, nuvec_s *pos);
struct GAMEPAD_s;
i32 Techno_FindOperator(void *target, struct GAMEPAD_s **pad_,
                        GameObject_s **operator_object);

// GLOBAL: LEGOBATMAN 0x00961104
extern i32 blowup_gizmotype_id;
extern char *g_unk00a957fc;
extern char *g_unk00a95800;
void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
              u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);

struct Pk635180Ent {
  char pad0[8];
  f32 x;
  f32 y;
  f32 z;
  char pad14[4];
  u16 flags;
  char pad1a[0xb];
  u8 player;
  char pad26[6];
};
struct Pk635180Set {
  Pk635180Ent *ents;
  i32 pad4;
  i32 count;
};
struct Pk635180Area {
  char pad0[0x5220];
  Pk635180Set *set;
};
struct Pk635180Type {
  char pad0[0xf];
  u8 off;
  char pad10[0x24];
  f32 radius;
  char pad38[4];
};
struct Pk635180Sys {
  Pk635180Type *types;
};

extern f32 AreaPickupScale;

struct Pk6352d0Char {
  u32 pad0;
  u32 flags; // 0x04
};
struct Pk6352d0Obj {
  char pad0[0x54];
  Pk6352d0Char *cd; // 0x54
  char pad58[0x80 - 0x58];
  nuvec_s position; // 0x80
  char pad8c[0xac - 0x8c];
  f32 collision_radius; // 0xac
  char padb0[0x178 - 0xb0];
  nuvec_s min; // 0x178
  nuvec_s max; // 0x184
  char pad190[0x1dc - 0x190];
  f32 radius; // 0x1dc
  f32 height; // 0x1e0
  char pad1e4[0x1158 - 0x1e4];
  i32 rider; // 0x1158
  char pad115c[0x1278 - 0x115c];
  f32 powerup_time; // 0x1278
};
// GLOBAL: LEGOBATMAN 0x009652cc
extern f32 AreaPickupScale;
extern i32 (*g_unk00acd9c0)(Pk6352d0Obj *, f32 *);
unsigned __int64 Cheats_CheckFlags(unsigned __int64 flags);
i32 SphereSphereOverlapScaleY(nuvec_s *position_a, float radius_a,
                              float scale_a, nuvec_s *position_b,
                              float radius_b, float scale_b);

struct MiniKitMsg {
  char *text;
  char text_buffer[0x90];
  nuvec_s position;
  char pad_a0[0x54];
  u8 red;
  u8 green;
  u8 blue;
  u8 alpha;
  char pad_f8[7];
  u8 parameter_fb;
  u8 parameter_fc;
};
struct MkdLevel {
  char pad[0xdd];
  u8 reflection_range;
};
struct MkdWorld {
  char pad[0x12c];
  MkdLevel *current_level;
};

struct Unk00635e30Obj {
  char pad0[0xe];
  u8 active;
  u8 padf;
};

void Text_MakeScore(u32 score, char *text);
i32 DrawPanel3DObject(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y,
                      f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                      nuhspecial_s *special, i32 rotate_order, f32 alpha);
// GLOBAL: LEGOBATMAN 0x00ad7290
extern f32 text3d_width;
// GLOBAL: LEGOBATMAN 0x009631d4
extern i32 g_unk009631d4;
// GLOBAL: LEGOBATMAN 0x00acd9c4
extern f32 g_unk00acd9c4[2];

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);
void NuFParDestroy(NUFPAR *parser);

struct Unk00636080Obj {
  char pad0[0x30];
  nuvec_s pos;
  char pad3c[0x13e - 0x3c];
  u16 s13e;
};

struct Unk00636060Msg {
  u8 unk_00[0x88];
  f32 x; // 0x88
  u8 unk_8c[0x101 - 0x8c];
  i8 index; // 0x101
};

extern u32 g_unkab0880;
// GLOBAL: LEGOBATMAN 0x00acd9cc
extern i32 g_unk00acd9cc;
i32 FUN_0048da20(char *world, i32 *o1, i32 *o2, i32 *o3, i32 *o4, i32 *o5,
                 i32 *o6, i32 *o7);

struct Cfg00636110 {
  char pad0[0x7c];
  u32 f7c;
  char pad1[0xb4 - 0x80];
  u32 fb4;
};
struct Obj00636110 {
  char pad0[0x130];
  Cfg00636110 *cfg;
};

struct PlatEnt3c {
  char pad0[0x18];
  char name2[0x10];
  char name[8];
  void *g30;
  void *g34;
  u32 f38;
};
struct PlatSys3c {
  PlatEnt3c *items;
  i32 count;
};
struct PlatWorld {
  char pad0[0x2b0c];
  void *gizmo_sys;
  char pad2b10[0x51c8 - 0x2b10];
  PlatSys3c *sys;
};
struct GIZMO_s;
GIZMO_s *GizmoFindByName(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name);
extern i32 pickup_gizmotype_id;

struct MiniKitScene {
  char pad0[0x54];
  void **anim_data;
};
struct MiniKitSpecial {
  MiniKitScene *scene;
  i32 pad4;
  i32 pad8;
};
struct MiniKitInstAnim {
  char pad0[0x5c];
  u16 anim_index;
};
struct MiniKit {
  MiniKitSpecial special;
  MiniKitInstAnim *inst_anim;
  void *anim_data;
  f32 end_frame;
  char special_name[16];
  char pickup_name[8];
  void *at_gizmo;
  void *pickup;
  u32 flags;
};
struct MiniKitSys {
  MiniKit *items;
  i32 count;
};
struct MiniKitWorld {
  char pad0[0x104];
  u32 buf;
  char pad108[0x140 - 0x108];
  void *scn140;
  char pad144[0x51c8 - 0x144];
  MiniKitSys *minikits;
};
i32 NuSpecialExistsFn(nuhspecial_s *sp);
nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);
extern "C" float NuAnimEndFrameOld(void *animation_data);
struct Unk636930Item {
  char name[8];
  nuvec_s position; // 0x08
  char pad14[4];
  u16 flags; // 0x18
  char pad1a[0x25 - 0x1a];
  u8 type_index; // 0x25
  u16 rotation;  // 0x26
  f32 timer;     // 0x28
};
struct Owner00652b90;
// GLOBAL: LEGOBATMAN 0x009c5828
extern i32 MiniCutCam;
// GLOBAL: LEGOBATMAN 0x00967a14
extern i32 turret_gizmotype_id;
// GLOBAL: LEGOBATMAN 0x00960a3c
extern i32 buildit_gizmotype_id;
void SuperCounters_ResetProcessed(Owner00652b90 *o);
SC_COUNTER *SuperCounter_FindFromNameAndLevel(char *name, WORLDINFO_s *world_,
                                              SC_PICKUP **pickup_out);
i32 SuperCounter_AnyCollected(SUPERCOUNTER *counter, WORLDINFO_s *world);
void MiniKitDetector(nuvec_s *position);
void GameAudio_PlaySfxAndSetVolume(i32 sfx, nuvec_s *position, f32 volume);

i32 NuSpecialGetVisibilityFn(nuhspecial_s *sp);
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
i32 GizmoGetVisibility(GIZMOSYS_s *sys, GIZMO_s *gizmo);
void *GizmoGetPos(GIZMOSYS_s *sys, GIZMO_s *gizmo);
extern nuvec_s v010;
int ReleaseHearts(void);
void AddPickups(i32 type, i32 a, i32 b, i32 c, nuvec_s *pos, nuvec_s *vel,
                f32 f, i32 d, f32 g, f32 h, GameObject_s *obj, i32 e, i32 k);

struct Unk636930Counter {
  u8 pad0[0x51b];
  u8 processed_flags; // 0x51b
};
struct Unk636930Type {
  u8 pad0[0xf];
  u8 disabled; // 0x0f
  u8 pad10[0x24 - 0x10];
  void (*update_fn)(Unk636d00Obj *, Unk636930Item *); // 0x24
};

extern numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
extern "C" f32 NuFsqrt(f32 f);

// FUNCTION: LEGOBATMAN 0x00635020
u32 GizmoPickups_TotalScore(void *world) {
  Unk_WorldInfo5220 *system = ((WORLDINFO_s *)world)->p5220;
  Unk_WorldInfo5220Entry *pickup = system->list;
  u32 score = 0;
  if (pickup != 0) {
    for (i32 i = 0; i < system->count; ++i, ++pickup)
      score += GizmoPickupSys->types[pickup->type_index].score;
  }
  return score;
}

// FUNCTION: LEGOBATMAN 0x00635070
i32 GizmoPickup_NumberOfType(WORLDINFO_s *world, i32 type_index,
                             char type_code) {
  Unk_WorldInfo5220 *runtime = world->p5220;
  Unk_WorldInfo5220Entry *pickup = runtime->list;
  i32 count = 0;
  if (type_code == 0 && type_index == -1)
    return 0;
  for (i32 index = 0; index < runtime->count; ++index, ++pickup) {
    if (type_code != 0) {
      if (pickup->type_code == type_code)
        count++;
    } else if (pickup->type_index == type_index) {
      count++;
    }
  }
  return count;
}

// FUNCTION: LEGOBATMAN 0x006350d0
Unk_WorldInfo5220Entry *GizmoPickup_FindByName(WORLDINFO_s *world, char *name) {
  if (world != 0 && name != 0) {
    Unk_WorldInfo5220Entry *pickup = world->p5220->list;
    if (pickup != 0) {
      for (i32 index = 0; index < world->p5220->count; ++index, ++pickup) {
        if (NuStrICmp(pickup->name, name) == 0)
          return pickup;
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00635130
void GizmoPickup_TurnOnPickup(Unk_WorldInfo5220Entry *pickup, i32 on) {
  if (pickup != 0) {
    if (on != 0) {
      pickup->enabled = 1;
      pickup->visible = 1;
      pickup->activated = 1;
    } else {
      pickup->enabled = 0;
      pickup->visible = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00635150
i32 GizmoPickup_BeenTurnedOn(Unk_WorldInfo5220Entry *pickup) {
  return pickup != 0 ? pickup->activated : 0;
}

// FUNCTION: LEGOBATMAN 0x00635170
void GizmoPickups_PostLoad(void *a, void *b) {}

// FUNCTION: LEGOBATMAN 0x00635180
struct GRVPickup *GizmoPickup_InBox(Pk635180Area *area, i32 player, f32 *centre,
                                    f32 *half) {
  Pk635180Set *set = area->set;
  Pk635180Ent *e = set->ents;
  if (e == 0) {
    return 0;
  }
  Pk635180Type *t = &((Pk635180Sys *)GizmoPickupSys)->types[player];
  if (t->off == 0) {
    f32 r = t->radius * AreaPickupScale;
    nuvec_s min;
    nuvec_s max;
    min.x = centre[0] - r;
    max.x = half[0] + r;
    min.y = centre[1] - r;
    max.y = half[1] + r;
    min.z = centre[2] - r;
    max.z = half[2] + r;
    for (i32 i = 0; i < set->count; i++, e++) {
      if (e->player == player && (e->flags & 2) && (e->flags & 4) &&
          !(e->flags & 8) &&
          !(e->x < min.x || e->x > max.x || e->z < min.z || e->z > max.z ||
            e->y < min.y || e->y > max.y)) {
        return (struct GRVPickup *)e;
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006352d0
static Unk_WorldInfo5220Entry *
GizmoPickups_CollideList(Pk6352d0Obj *obj, Unk_WorldInfo5220Entry *pickups,
                         i32 count) {
  if (pickups == 0)
    return 0;
  i32 collide_2d = (obj->cd->flags & 0x2000) != 0 && VehicleArea != 0;
  f32 collide_scale = 1.0f;
  if (g_unk00acd9c0 != 0)
    collide_2d = g_unk00acd9c0(obj, &collide_scale);
  i32 magnet = Cheats_CheckFlags(0x8000) != 0 || obj->powerup_time > 0.0f;
  f32 normal = AreaPickupScale;
  f32 scaled = normal;
  if (magnet != 0)
    scaled = g_unk009652e0 * normal;
  scaled *= collide_scale;
  if (collide_2d != 0 && VehicleArea != 0)
    scaled += scaled;
  Unk_WorldInfo5220Entry *p = pickups;
  for (i32 i = 0; i < count; i++, p++) {
    GIZMOPICKUPTYPE_s *type = &GizmoPickupSys->types[p->type_index];
    if ((type->flags & 0x10) || !(p->state & 1) || (p->state & 8) ||
        !(p->state & 2) || (!(p->state & 0x10) && !(p->b15 & 4)))
      continue;
    if ((p->state & 0x40) && GizmoPickupSys->type_c != -1)
      type = &GizmoPickupSys->types[GizmoPickupSys->type_c];
    else if ((p->state & 0x100) && GizmoPickupSys->type_e != -1)
      type = &GizmoPickupSys->types[GizmoPickupSys->type_e];
    if (type->pad_0xf[0] != 0)
      continue;
    if (p->b15 & 4)
      return p;
    f32 radius_y;
    f32 radius_x;
    if (type->score > 0) {
      radius_x = type->f34 * scaled;
      if (magnet != 0)
        radius_y = type->f38 * scaled;
      else
        radius_y = type->f18 * scaled;
    } else {
      radius_x = type->f34 * normal;
      if (magnet != 0)
        radius_y = type->f38 * normal;
      else
        radius_y = type->f18 * normal;
    }
    nuvec_s *pos = &p->position;
    if (obj->min.x > pos->x + radius_x || obj->max.x < pos->x - radius_x ||
        obj->min.z > pos->z + radius_x || obj->max.z < pos->z - radius_x)
      continue;
    i32 flat = collide_2d;
    if (flat != 0 && (type->flags & 0x80))
      flat = 0;
    if (flat == 0) {
      if (obj->min.y > pos->y + radius_y || obj->max.y < pos->y - radius_y)
        continue;
      if (flat == 0 && obj->rider == 0) {
        if (SphereSphereOverlapScaleY(pos, radius_x, radius_y, &obj->position,
                                      obj->collision_radius, obj->height))
          return p;
        continue;
      }
    }
    f32 dx = pos->x - obj->position.x;
    f32 dz = pos->z - obj->position.z;
    radius_x += obj->radius;
    f32 radius = radius_x;
    if (!(dx * dx + dz * dz >= radius * radius))
      return p;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00635620
Unk_WorldInfo5220Entry *GizmoPickups_Collide(WORLDINFO_s *world,
                                             GameObject_s *object, i32 unused) {
  if (world == 0 || (*(u32 *)((u8 *)object + 0x1f8) & 0x40000) != 0)
    return 0;
  i32 temporary;
  Unk_WorldInfo5220Entry *pickup = GizmoPickups_CollideList(
      (Pk6352d0Obj *)object, world->p5220->temp_list, 64);
  if (pickup != 0) {
    temporary = 1;
  } else {
    temporary = 0;
    pickup = GizmoPickups_CollideList((Pk6352d0Obj *)object, world->p5220->list,
                                      world->p5220->count);
  }
  if (pickup != 0) {
    Techno_FindOperator(object, 0, &object);
    pickup->state |= 8;
    if (temporary != 0)
      pickup->state &= 0xfffe;
    i32 type_index = (pickup->state & 0x40) && GizmoPickupSys->type_c != -1
                         ? GizmoPickupSys->type_c
                     : (pickup->state & 0x100) && GizmoPickupSys->type_e != -1
                         ? GizmoPickupSys->type_e
                         : pickup->type_index;
    // The collection sound name is at +0x08 of the type.
    if (*(char **)GizmoPickupSys->types[type_index].pad_0x8 != 0)
      PlaySfx(*(char **)GizmoPickupSys->types[type_index].pad_0x8,
              &pickup->position);
    Pk635620Fn fn =
        *(Pk635620Fn *)((u8 *)&GizmoPickupSys->types[type_index] + 0x28);
    if (fn != 0)
      fn(world, pickup, type_index, object, 0);
    if ((GizmoPickupSys->types[type_index].flags & 0x40) &&
        GizmoPickupSys->types[type_index].score == 0)
      g_unk00aca430++;
    return pickup;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00635760
void GameMsg_Draw_MiniKitDetector(MiniKitMsg *message, nuvec_s *position,
                                  f32 scale) {
  f32 excess = 1e9f;
  nuvec_s screen = *position;
  i32 clipped = 0;
  f32 y;
  f32 distance;
  i32 alpha;
  if (message->parameter_fb != 0) {
    NuVecNeg(&screen, &screen);
    clipped = 1;
    screen.x = screen.x < 0.0f ? -0.825f : 0.825f;
    screen.y = screen.y < 0.0f ? -0.825f : 0.825f;
  }
  if (screen.x >= 0.825f) {
    excess = screen.x - 0.825f;
    screen.x = 0.825f;
    clipped = 1;
    NuStrCpy(message->text_buffer, ">");
  } else if (screen.x <= -0.825f) {
    excess = -0.825f - screen.x;
    screen.x = -0.825f;
    clipped = 1;
    NuStrCpy(message->text_buffer, "<");
  }
  if (screen.y >= 0.825f) {
    y = screen.y - 0.825f;
    screen.y = 0.825f;
    if (clipped == 0 || (excess != 1.0e9 && y > excess)) {
      clipped = 1;
      NuStrCpy(message->text_buffer,
               g_unk00a957fc != NULL ? g_unk00a957fc : "?");
    }
  } else if (screen.y <= -0.825f) {
    y = -0.825f - screen.y;
    screen.y = -0.825f;
    if (clipped == 0 || (excess != 1.0e9 && y > excess)) {
      clipped = 1;
      NuStrCpy(message->text_buffer,
               g_unk00a95800 != NULL ? g_unk00a95800 : "?");
    }
  }
  distance = NuVecDist(&message->position, &GameCam->position, NULL);
  distance = distance / (f32)((MkdWorld *)WorldInfo_CurrentlyActive())
                            ->current_level->reflection_range;
  if (distance > 1.0f) {
    distance = 1.0f;
  }
  if (distance < 0.25f) {
    alpha = 0x80;
  } else if (distance < 0.75f) {
    alpha = (i32)((1.0f - (distance - 0.25f) * 2.0f) * 64.0f + 64.0f);
  } else {
    alpha = 0x40;
  }
  if (clipped != 0) {
    message->red = 0xff;
    if (message->parameter_fb != 0) {
      message->blue = 0;
      message->green = 0;
    } else {
      message->blue = 0xff;
      message->green = 0xff;
    }
    message->parameter_fc = 0;
  } else {
    message->red = 0;
    message->green = 0xff;
    message->blue = 0;
    message->parameter_fc = 4;
  }
  message->alpha = (u8)alpha;
  Text3DEx(message->text != NULL ? message->text : message->text_buffer,
           screen.x, screen.y, screen.z, scale, scale, scale,
           message->parameter_fc, message->red, message->green, message->blue,
           alpha);
}

struct GAMEMESSAGE_s {
  char *text;
  char text_buffer[0x78];
  NUVEC position_a; // 0x7c
  NUVEC target_position;
  NUVEC position;
  NUVEC start_position;
  f32 field_0xac;
  f32 target_scale;
  f32 field_0xb4;
  f32 field_0xb8;
  f32 elapsed;
  f32 duration;
  f32 field_0xc4;
  f32 field_0xc8;
  f32 field_0xcc;
  f32 field_0xd0;
  f32 field_0xd4;
  u32 flags;
  u32 score;
  u16 field_0xe0;
  u16 rotation_y;
  u16 field_0xe4;
  u16 icon;
  union {
    NUVEC color;
    nuhspecial_s
        special; // model messages store a handle, not three float coordinates
    struct {
      u32 color1;
      u32 color2;
      u32 color3;
    };
  };
  u8 red;
  u8 green;
  u8 blue;
  u8 alpha;
  u8 active;
  u8 field_0xf9;
  u8 field_0xfa;
  u8 field_0xfb;
  u8 field_0xfc;
  i8 player_index;
  union {
    u8 field_0xfe;
    u8 target_type;
  };
  u8 field_0xff;
  void (*delay_fn)(GAMEMESSAGE_s *);
  void (*tick_fn)(GAMEMESSAGE_s *);
  void (*update_fn)(GAMEMESSAGE_s *);
  void (*draw_callback)(GAMEMESSAGE_s *, NUVEC *, f32);
  void (*end_fn)(GAMEMESSAGE_s *);
};

// GLOBAL: LEGOBATMAN 0x00a9580c
extern char *LEGOASCII_BIGARROW;

// GLOBAL: LEGOBATMAN 0x0095eb6c
extern char *txt_UNKNOWN;

void GameMsg_Draw_MiniKitDetector(struct MiniKitMsg *message,
                                  struct nuvec_s *position, f32 scale);

struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG_s *message);
// GLOBAL: LEGOBATMAN 0x00960c98
extern ADDGAMEMSG AddGameMsg_Default;

// FUNCTION: LEGOBATMAN 0x00635ab0
void MiniKitDetector(nuvec_s *position) {
  ADDGAMEMSG message = AddGameMsg_Default;
  message.text = LEGOASCII_BIGARROW != NULL ? LEGOASCII_BIGARROW : txt_UNKNOWN;
  message.position = position;
  message.flags = 0x40083;
  message.scale = 0.6f;
  message.b4f = 4;
  message.draw_fn = reinterpret_cast<void *>(GameMsg_Draw_MiniKitDetector);
  AddGameMsg(&message);
}
struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG *message);

struct SCOREMULTIPLIER_s {
  u8 pad00[0xa];
  u8 level; // 0x0a
  u8 pad0b;
  f32 timer; // 0x0c
};

// FUNCTION: LEGOBATMAN 0x00635b10
void ScoreMultiplier_IncrementMultiplier(GameObject_s *object, i32 amount,
                                         i32 max, f32 time) {
  if (object != 0 && object->score_multiplier != 0) {
    if (object->score_multiplier->level <= max) {
      if (object->score_multiplier->level + amount < max) {
        object->score_multiplier->level += amount;
      } else {
        object->score_multiplier->level = max;
      }
    }
    object->score_multiplier->timer = time;
  }
}

// FUNCTION: LEGOBATMAN 0x00635b70
void ScoreMultiplier_DrawGameMessage(GameObject_s *object,
                                     GameObject_s *other) {
  char text[8];
  nuvec_s dir;
  ADDGAMEMSG msg;

  if (object != 0 && object->score_multiplier != 0 &&
      object->score_multiplier->level > 1) {
    NuSPrintf(text, "x%i", object->score_multiplier->level);
    msg = AddGameMsg_Default;
    msg.scale = 1.5f;
    msg.position = &other->v80;
    msg.text = text;
    NuVecSub(&dir, &other->v80, &object->v80);
    NuVecNorm(&dir, &dir);
    NuVecScale(&dir, &dir, 0.2f);
    NuVecAdd(&dir, &dir, msg.position);
    msg.target_position = &dir;
    msg.flags = 0x8017;
    msg.duration = 0.1875f;
    AddGameMsg(&msg);
  }
}

// FUNCTION: LEGOBATMAN 0x00635c80
void ResetCoinPacket(COINPACKET_s *packet) {
  if (packet != 0) {
    packet->scale = 1.0f;
    packet->double_score_timer = 0.0f;
    packet->active = 1;
  }
}

extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x00960528
extern i32 LEGOCONTEXT_SPECIALMOVE;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];

f32 SeekLinearF(f32 current, f32 target, f32 step);

// FUNCTION: LEGOBATMAN 0x00635ca0
void UpdateCoinPacket(COINPACKET_s *packet, i32 active, i32 player_index) {
  if (packet == 0)
    return;
  if (active != 0) {
    packet->scale = SeekLinearF(packet->scale, 1.0f, FRAMETIME * 3.0f);
    if (packet->double_score_timer > 0.0f && LEGOCONTEXT_SPECIALMOVE != -1 &&
        Player[player_index]->b9db != LEGOCONTEXT_SPECIALMOVE) {
      packet->double_score_timer -= FRAMETIME;
      if (packet->double_score_timer <= 0.0f)
        packet->active = 1;
    }
  } else {
    packet->active = 1;
    packet->scale = 1.0f;
    packet->double_score_timer = 0.0f;
    if (BonusArea != 0) {
      if (packet->coins >= 10) {
        u32 decrement = (u32)(FRAMETIME * 20000.0f);
        decrement = (decrement / 10) * 10;
        if (decrement < 10)
          decrement = 10;
        if (decrement > packet->coins)
          packet->coins = 0;
        else
          packet->coins -= decrement;
      } else {
        packet->coins = 0;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00635de0
i32 CoinsGoToMainTotal() {
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  if (world->area != 0 && (world->area->flags & 0x40) != 0)
    return 1;
  if (SuperStory != 0)
    return 1;
  if (world->area != 0 && (world->area->flags & 0x100) != 0)
    return 1;
  if (world->current_level != 0 && (world->current_level->flags & 0x400) != 0)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00635e30
void CoinTotal_Draw(i32 total, f32 y, f32 scale, i32 remember_positions,
                    f32 icon_phase, i32 red, i32 green, i32 blue) {
  char text[32];
  f32 size;
  f32 x;
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  Text_MakeScore((u32)total, text);
  size = g_unk00965308 * scale;
  Text3DEx(text, 0.0f, y + HudCoinAdjustY, 1.0f, size, size, size, 0, red,
           green, blue, (u8)(i32)((f64)icon_phase * 128.0));
  i32 angle = (i32)((f64)icon_phase * 16384.0);
  size = g_unk0096530c * scale * NuSinApprox(angle);
  if ((*(Unk00635e30Obj **)((char *)world + 0x2b04))[g_unk00965318[0]].active !=
      0) {
    x = (f32)(-((f64)text3d_width * 0.5) - (f64)(g_unk00965310 * scale));
    if (remember_positions != 0) {
      g_unk00acd9c4[0] = x;
    }
    DrawPanel3DObject(
        x, y, 1.0f, size, size, size, 0, 0, 0,
        (nuhspecial_s *)(&(
            *(Unk00635e30Obj **)((char *)world + 0x2b04))[g_unk00965318[0]]),
        0, 1.0f);
  }
  i32 object = g_unk0096531c;
  if ((*(Unk00635e30Obj **)((char *)world + 0x2b04))[object].active != 0) {
    x = (f32)((f64)(g_unk00965310 * scale) + (f64)text3d_width * 0.5);
    if (remember_positions != 0) {
      g_unk00acd9c4[1] = x;
    } else {
      object = g_unk009631d4;
    }
    DrawPanel3DObject(x, y, 1.0f, size, size, size, 0, 0, 0,
                      (nuhspecial_s *)(&(*(Unk00635e30Obj **)((char *)world +
                                                              0x2b04))[object]),
                      0, 1.0f);
  }
}

// name is a pairing hint (Mac order): verify
// FUNCTION: LEGOBATMAN 0x00636060
void GameMsg_DrawAdjustNewPos_CoinToTotal(Unk00636060Msg *msg) {
  msg->x = g_unk00acd9c4[msg->index];
}

// FUNCTION: LEGOBATMAN 0x00636080
void PartUpdate_Heart(Unk00636080Obj *o) {
  nuvec_s pos = o->pos;
  o->s13e = (u16)(i32)((f64)o->s13e + FRAMETIME * 16384.0);
  NuMtxSetRotationY((numtx_s *)o, o->s13e);
  NuMtxTranslate((numtx_s *)o, &pos);
}

// FUNCTION: LEGOBATMAN 0x00636110
void SetBonusCoinTarget(Obj00636110 *w) {
  u32 v;
  if ((w->cfg != 0 && (v = w->cfg->fb4) > 0) || (v = g_unk00acd9cc) != 0) {
    g_unkab0880 = v;
    return;
  }
  i32 t;
  v = FUN_0048da20((char *)w, &t, 0, 0, 0, 0, 0, 0);
  g_unkab0880 = v;
  if (g_unk00aca57c != 0 && w->cfg != 0 && (w->cfg->f7c & 0x40000) != 0) {
    v = (u32)t;
    g_unkab0880 = v;
  }
  if (v > 1000000) {
    g_unkab0880 = 1000000;
  }
  if (netclient != 0) {
    g_unkab0880 = 1000000;
  }
}

// FUNCTION: LEGOBATMAN 0x006361a0
i32 CanDrawCoins(u32 arg) {
  void *p = *(void **)(arg + 0x130);
  if ((p == 0 || (*(u32 *)((u8 *)p + 0x7c) & 0x140) == 0) && SuperStory == 0 &&
      ChallengeMode == 0 && Mission_Active(0) == 0 &&
      Arcade_GetMode(&arg) != 0) {
    return 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00636200
void SpecialMiniKits_Configure(MiniKitWorld *world, char *config) {
  MiniKit *cursor;
  MiniKitSys temporary;
  NUFPAR *parser;
  world->minikits = NULL;
  if (world->scn140 == NULL) {
    return;
  }
  parser = NuFParCreateMem("specialminikits", config, 0xffff);
  if (parser == NULL) {
    return;
  }
  world->buf = (world->buf + 3U) & ~3U;
  memset(&temporary, 0, sizeof(temporary));
  temporary.items = (MiniKit *)world->buf;
  cursor = temporary.items;
  while (NuFParGetLine(parser) != 0 && NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "specialminikit") != 0) {
      continue;
    }
    memset(cursor, 0, sizeof(*cursor));
    cursor->flags |= 1;
    while (NuFParGetWord(parser) != 0) {
      if (NuStrICmp(parser->word_buf, "pickup") == 0) {
        if (NuFParGetWord(parser) != 0 &&
            NuStrLen(parser->word_buf) < (i32)sizeof(cursor->pickup_name)) {
          NuStrCpy(cursor->pickup_name, parser->word_buf);
        }
      } else if (NuStrICmp(parser->word_buf, "at_object") == 0) {
        if (NuFParGetWord(parser) != 0) {
          NuSpecialFind((nugscn_s *)world->scn140,
                        (nuhspecial_s *)&cursor->special, parser->word_buf, 1);
          cursor->flags &= ~0x20;
        }
      } else if (NuStrICmp(parser->word_buf, "at_gizmo") == 0) {
        if (NuFParGetWord(parser) != 0 &&
            NuStrLen(parser->word_buf) < (i32)sizeof(cursor->special_name)) {
          NuStrCpy(cursor->special_name, parser->word_buf);
          cursor->flags |= 0x20;
        }
      } else if (NuStrICmp(parser->word_buf, "draw_at_start") == 0) {
        cursor->flags = (cursor->flags & ~1U) | 2;
      } else if (NuStrICmp(parser->word_buf, "draw_while_animating") == 0) {
        cursor->flags = (cursor->flags & ~1U) | 4;
      } else if (NuStrICmp(parser->word_buf, "draw_at_end") == 0) {
        cursor->flags = (cursor->flags & ~1U) | 8;
      } else if (NuStrICmp(parser->word_buf, "orientate") == 0) {
        cursor->flags |= 0x10;
      }
    }
    if (cursor->pickup_name[0] == '\0') {
      continue;
    }
    if ((cursor->flags & 0x20) == 0 &&
        NuSpecialExistsFn((nuhspecial_s *)&cursor->special) != 0) {
    } else if ((cursor->flags & 0x20) == 0 || cursor->special_name[0] == '\0') {
      continue;
    }
    if (NuSpecialExistsFn((nuhspecial_s *)&cursor->special) != 0) {
      cursor->inst_anim = (MiniKitInstAnim *)NuSpecialGetInstAnim(
          (nuhspecial_s *)&cursor->special);
      if (cursor->inst_anim != NULL) {
        cursor->anim_data =
            cursor->special.scene->anim_data[cursor->inst_anim->anim_index];
        cursor->end_frame = NuAnimEndFrameOld(cursor->anim_data);
      }
    }
    ++temporary.count;
    ++cursor;
  }
  NuFParDestroy(parser);
  if (temporary.count <= 0) {
    return;
  }
  world->buf = (u32)cursor;
  world->minikits = (MiniKitSys *)world->buf;
  *world->minikits = temporary;
  world->buf = (world->buf + sizeof(MiniKitSys) + 3U) & ~3U;
}

// FUNCTION: LEGOBATMAN 0x00636520
void FUN_00636520(PlatWorld *world) {
  if (world->sys != NULL && ((u8 *)GizmoPickupSys)[0xb] != 0xff) {
    PlatEnt3c *e = world->sys->items;
    for (i32 i = 0; i < world->sys->count; i++, e++) {
      e->g34 = GizmoFindByName((GIZMOSYS_s *)world->gizmo_sys,
                               pickup_gizmotype_id, e->name);
      if (e->f38 & 0x20) {
        e->g30 = GizmoFindByName((GIZMOSYS_s *)world->gizmo_sys, -1, e->name2);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006365a0
void SpecialMiniKits_Draw(MiniKitWorld *world) {
  MiniKit *item;
  nuvec_s scale;
  nuvec_s *position;
  numtx_s matrix;
  scale.x = AreaPickupScale;
  scale.y = AreaPickupScale;
  scale.z = AreaPickupScale;
  if (world->minikits == NULL || GizmoPickupSys->type_b == -1 ||
      ((u8 *)&GizmoPickupSys->types[GizmoPickupSys->type_b])[0xf] != 0) {
    return;
  }
  u16 spin =
      (u16)(i32)((f64)NuFmod(GameTimer.time_elapsed, 4.0f) * 0.25 * 65536.0);
  u16 tilt = (u16)(i32)((f64)NuSinApprox(spin * 2) * 1820.0);
  item = world->minikits->items;
  for (i32 index = 0; index < world->minikits->count; ++index, ++item) {
    if ((item->flags & 0x20) != 0) {
      if (item->at_gizmo == NULL) {
        continue;
      }
      if (GizmoGetVisibility(*(GIZMOSYS_s **)((u8 *)world + 0x2b0c),
                             (GIZMO_s *)item->at_gizmo) == 0) {
        continue;
      }
      position = (nuvec_s *)GizmoGetPos(*(GIZMOSYS_s **)((u8 *)world + 0x2b0c),
                                        (GIZMO_s *)item->at_gizmo);
      if (position == NULL) {
        continue;
      }
      NuMtxSetScale(&matrix, &scale);
      NuMtxTranslate(&matrix, position);
    } else {
      if (NuSpecialGetVisibilityFn((nuhspecial_s *)&item->special) == 0) {
        continue;
      }
      if ((item->flags & 1) == 0 && item->inst_anim != NULL &&
          item->anim_data != NULL) {
        u8 *animation = (u8 *)item->inst_anim;
        if (!(((item->flags & 2) != 0 && (animation[0x50] & 8) == 0 &&
               *(f32 *)(animation + 0x4c) <= 1.0f) ||
              ((item->flags & 8) != 0 && (animation[0x50] & 8) == 0 &&
               *(f32 *)(animation + 0x4c) >= item->end_frame) ||
              ((item->flags & 4) != 0 && (animation[0x50] & 1) != 0))) {
          continue;
        }
      }
      position = NuSpecialGetDrawPos((nuhspecial_s *)&item->special);
      matrix = *NuSpecialGetDrawMtx((nuhspecial_s *)&item->special);
      NuVecNorm((nuvec_s *)&matrix, (nuvec_s *)&matrix);
      NuVecNorm((nuvec_s *)((f32 *)&matrix + 4),
                (nuvec_s *)((f32 *)&matrix + 4));
      NuVecNorm((nuvec_s *)((f32 *)&matrix + 8),
                (nuvec_s *)((f32 *)&matrix + 8));
      NuMtxPreScale(&matrix, &scale);
    }
    if (item->pickup == NULL) {
      continue;
    }
    u8 *pickup = *(u8 **)item->pickup;
    GIZMOPICKUPTYPE_s *type;
    if ((pickup[0x18] & 0x40) != 0 && GizmoPickupSys->type_c != -1) {
      type = &GizmoPickupSys->types[GizmoPickupSys->type_c];
    } else {
      type = &GizmoPickupSys->types[pickup[0x25]];
    }
    if (type == NULL) {
      continue;
    }
    if ((item->flags & 0x10) == 0) {
      NuMtxSetScale(&matrix, &scale);
      NuMtxRotateY(&matrix, spin);
      NuMtxRotateX(&matrix, tilt);
      NuMtxTranslate(&matrix, position);
    }
    NuSpecialDrawAt((nuhspecial_s *)(*(u8 **)((u8 *)world + 0x2b04) +
                                     *(i16 *)((u8 *)type + 0x10) * 0x10),
                    &matrix);
  }
}

// FUNCTION: LEGOBATMAN 0x00636890
void AddMiscPickups(nuvec_s *pos, i32 d, i32 type, i32 b, i32 e) {
  if (b != 0) {
    AddPickups(type, 0, b, 0, pos, &v010, 5.0f, d, 1.0f, 2000000.0f, 0, e, 0);
  } else {
    AddPickups(type, ReleaseHearts(), 0, 0, pos, &v010, 5.0f, d, 1.0f,
               2000000.0f, 0, e, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x00636930
static void FUN_00636930(Unk636d00Obj *world, Unk636930Item *pickup, i32 count,
                         i32 play_nearby) {
  i32 detectors;
  i32 index;
  i32 eligible;
  i32 complete;
  f32 nearest_distance;
  nuvec_s *nearest;
  GIZMOPICKUPTYPE_s *type;
  SC_COUNTER *counter;
  SC_PICKUP *counter_pickup;
  Unk636930Gizmo *gizmo;
  i32 effect_flags;
  nuvec_s position;
  f32 distance;
  f32 timer;
  if (pickup == NULL || Missions_PickupsOff((MISSIONSYS_s *)MissionSys)) {
    return;
  }
  nearest_distance = 10000.0f;
  nearest = NULL;
  detectors = 0;
  if (play_nearby && FadeSys.fade == 0.0f &&
      NuFmod(GameTimer.time_elapsed_mod_seconds, 0.2f) < (f64)0.1f) {
    if (Cheats_CheckFlags(0x200)) {
      detectors = 1;
    }
    if (Cheats_CheckFlags(0x40000)) {
      detectors |= 2;
    }
  }
  SuperCounters_ResetProcessed((Owner00652b90 *)world);
  for (index = 0; index < count; ++index, ++pickup) {
    if (!(pickup->flags & 1)) {
      continue;
    }
    pickup->rotation += FRAMETIME * 16384.0;
    pickup->flags |= 0x20;
    if ((pickup->flags & 0x40) && GizmoPickupSys->type_c != -1) {
      type = &GizmoPickupSys->types[GizmoPickupSys->type_c];
    } else if ((pickup->flags & 0x100) && GizmoPickupSys->type_e != -1) {
      type = &GizmoPickupSys->types[GizmoPickupSys->type_e];
    } else {
      type = &GizmoPickupSys->types[pickup->type_index];
    }
    if (!(pickup->flags & 8) && ((Unk636930Type *)type)->disabled == 0) {
      effect_flags = type->flags;
      if (effect_flags & 0x2c) {
        eligible = 1;
        counter = SuperCounter_FindFromNameAndLevel(
            pickup->name, (WORLDINFO_s *)world, &counter_pickup);
        if (counter != NULL) {
          complete = 0;
          if ((!(pickup->flags & 2) || !(pickup->flags & 4)) &&
              !(((Unk636930Counter *)counter)->processed_flags & 1) &&
              counter_pickup->position_gizmo != NULL) {
            gizmo = counter_pickup->position_gizmo;
            if (gizmo->type_id == turret_gizmotype_id) {
              if (gizmo->object[0x13a] & 0x20) {
                complete = 1;
              }
            } else if (gizmo->type_id == blowup_gizmotype_id) {
              if (gizmo->object[0xa0] & 1) {
                complete = 1;
              }
            } else if (gizmo->type_id == buildit_gizmotype_id) {
              if (gizmo->object[0x71] == 2) {
                complete = 1;
              }
            }
          }
          if (complete ||
              SuperCounter_AnyCollected((SUPERCOUNTER *)counter,
                                        (WORLDINFO_s *)world) ||
              ((((Unk636930Counter *)counter)->processed_flags & 1) &&
               (((Unk636930Counter *)counter)->processed_flags & 2))) {
            eligible = 0;
          }
          ((Unk636930Counter *)counter)->processed_flags |= 2;
        }
        if (eligible) {
          if (((detectors & 1) && (effect_flags & 4)) ||
              ((detectors & 2) && (effect_flags & 8))) {
            position.x = pickup->position.x;
            position.y = pickup->position.y + 0.2f;
            position.z = pickup->position.z;
            MiniKitDetector(&position);
          }
          if (play_nearby) {
            distance =
                NuVecDistSqr(&pickup->position, &GameCam->position, NULL);
            if (distance < nearest_distance) {
              nearest_distance = distance;
              nearest = &pickup->position;
            }
          }
        }
      }
    }
    if (pickup->timer > 0.0f) {
      if (pickup->timer <= 2.0f) {
        if (pickup->timer <= 0.0f) {
          pickup->flags &= ~2;
        } else if (GameTimer.update_count % 6 >= 3) {
          pickup->flags &= ~0x20;
        }
      }
      if (MiniCutCam != 2) {
        timer = pickup->timer - FRAMETIME;
        pickup->timer = timer;
        if (timer < 0.0f) {
          pickup->flags &= ~1;
        }
      }
    }
    if (((Unk636930Type *)type)->disabled == 0 && !(pickup->flags & 8) &&
        (pickup->flags & 2) && (pickup->flags & 4) &&
        ((Unk636930Type *)type)->update_fn != NULL) {
      ((Unk636930Type *)type)->update_fn(world, pickup);
    }
  }
  if (nearest != NULL) {
    f32 volume = 1.0f - NuFsqrt(nearest_distance) / 10.0;
    if (volume < 0.1f) {
      volume = 0.1f;
    }
    GameAudio_PlaySfxAndSetVolume(0x37, nearest, volume);
  }
}

// FUNCTION: LEGOBATMAN 0x00636d00
void GizmoPickups_Update(Unk636d00Obj *o, void *unused, f32 dt) {
  if (o != 0) {
    FUN_00636930(o, (Unk636930Item *)o->sys->a, o->sys->c, 1);
    FUN_00636930(o, (Unk636930Item *)o->sys->b, 0x40, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x00636d40
ADDGIZMOTYPE *GizmoPickups_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x009653c0
  static char *name = "GizmoPickup";
  // GLOBAL: LEGOBATMAN 0x00acd9d0
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(GIZMOPICKUPPROGRESS);
  addtype.fns.get_max_gizmos_fn = GizmoPickups_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = GizmoPickups_AddGizmos;
  addtype.fns.early_update_fn = NULL;
  addtype.fns.late_update_fn =
      ((void (*)(void *, void *, f32))GizmoPickups_Update);
  addtype.fns.draw_fn = ((void (*)(void *, void *, f32))GizmoPickups_Draw);
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = GizmoPickup_GetGizmoName;
  addtype.fns.get_output_fn = GizmoPickup_GetOutput;
  addtype.fns.get_output_name_fn = GizmoPickup_GetOutputName;
  addtype.fns.get_num_outputs_fn = GizmoPickup_GetNumOutputs;
  addtype.fns.activate_fn = GizmoPickup_Activate;
  addtype.fns.activate_rev_fn = NULL;
  addtype.fns.set_visibility_fn = GizmoPickup_SetVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = GizmoPickup_GetPos;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = GizmoPickups_AllocateProgressData;
  addtype.fns.clear_progress_fn = GizmoPickups_ClearProgress;
  addtype.fns.store_progress_fn = GizmoPickups_StoreProgress;
  addtype.fns.reset_fn = GizmoPickups_Reset;
  addtype.fns.reserve_buffer_space_fn = GizmoPickups_ReserveBufferSpace;
  addtype.fns.load_fn = GizmoPickups_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = GizmoPickups_PostLoad;
  addtype.fns.add_level_sfx_fn = NULL;
  pickup_gizmotype_id = type_id;
  return &addtype;
}
