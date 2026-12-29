// batman/unk_005be5b0.cpp: TU of unknown name, found by its header-static
// copies; saga keeps this code in legoapi/items/base/game_object.cpp (Mac:
// ClearGameObjects .. GameObjectRotation).

#include "../gameapi/ai/aisys_unk.h"
#include "../gameapi/area_unk.h"
#include "../gameapi/bolttype_unk.h"
#include "../gameapi/customiser_settings_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/gameobject1144_unk.h"
#include "../gameapi/gameobject_unk.h"
#include "../gameapi/gamepads_unk.h"
#include "../gameapi/playerprogress_unk.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nu3d/nudynamiclight_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "batman_types.h"
#include "leveldata_unk.h"
#include "worldapiobjsys_unk.h"
#include "worldinfo_unk.h"
#include <string.h>

// GLOBAL: LEGOBATMAN 0x00ab3648
i32 HIGHGAMEOBJECT = 0;
// GLOBAL: LEGOBATMAN 0x00ab364c
GameObject_s *Obj = 0;
// GLOBAL: LEGOBATMAN 0x00ab3650
void (*g_unk00ab3650)(GameObject_s *object) = 0;
// GLOBAL: LEGOBATMAN 0x00ab3654
i32 (*LastSafePosExtraFn)(GameObject_s *object) = 0;
// GLOBAL: LEGOBATMAN 0x00ab3658
PLAYERPROGRESS PlayerProgress[8] = {0};
// GLOBAL: LEGOBATMAN 0x00ab36f8
i16 PlayerList[8] = {0};
// GLOBAL: LEGOBATMAN 0x00ab3708
f32 g_unk00ab3708 = 0.0f;
// GLOBAL: LEGOBATMAN 0x00ab370c
f32 g_unk00ab370c = 0.0f;

// FUNCTION: LEGOBATMAN 0x005be5b0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x005be5d0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005be670
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005be680
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct APIOBJECTSYS_s;
void APIObjectDestroyAll(APIOBJECTSYS_s *system);

// from saga legoapi/items/base/game_object.cpp
// FUNCTION: LEGOBATMAN 0x005be6a0
void ClearGameObjects(APIOBJECTSYS_s *api_object_sys) {
  memset(Obj, 0, sizeof(GameObject_s) * 64);
  APIObjectDestroyAll(api_object_sys);
  HIGHGAMEOBJECT = 0;
}

// Recounts HIGHGAMEOBJECT (saga writes this loop inline in AddGameObject and
// RemoveGameObject; both call it here).
// FUNCTION: LEGOBATMAN 0x005be6d0
void GameObjectsUnk005be6d0() {
  HIGHGAMEOBJECT = 0;
  for (i32 i = 0; i < 64; i++) {
    if (Obj[i].b1fc & 1)
      HIGHGAMEOBJECT = i + 1;
  }
}

struct Unk_AIPacketObj;
typedef Unk_AIPacketObj APIOBJECT_s;
APIOBJECT_s *APIObjectCreate(APIOBJECTSYS_s *system);
void APIObjectDestroy(APIOBJECTSYS_s *system, APIOBJECT_s *object);

// Same body as the Mac AddGameObject() (APIObjectCreate, the 0x1001 flags,
// the 2000000 heights, the HIGHGAMEOBJECT recount).
// FUNCTION: LEGOBATMAN 0x005be740
GameObject_s *AddGameObject() {
  GameObject_s *object =
      (GameObject_s *)APIObjectCreate((APIOBJECTSYS_s *)WORLD->api_object_sys);
  if (object != NULL) {
    object->scale = 1.0f;
    object->f152c = 1.0f;
    object->flags1fc |= 0x1001;
    object->sock_position.sock_index = -1;
    object->f1548 = 2000000.0f;
    object->b15c2 = 2;
    object->collide_mask = (unsigned __int64)1 << object->b259;
    object->u1584 = 1;
    object->f21c = object->water_height = object->f224 = 2000000.0f;
    object->b250 = -1;
    object->ground_layer = -1;
    object->surface = -1;
    GameObjectsUnk005be6d0();
    object->objptr = object;
    object->ai_owner = object;
    object->p4 = (Unk_GameObject4 *)object->process290;
    object->area_mask = 0;
    return object;
  }
  return NULL;
}

extern "C" void rtlDynamicFree(int id);
void DestroySnakeBody(GameObject_s *object);

// FUNCTION: LEGOBATMAN 0x005be820
void RemoveGameObject(GameObject_s *object, i32 unused) {
  if (object == NULL)
    return;
  GameObject_s *other = Obj;
  for (i32 i = 0; i < HIGHGAMEOBJECT; i++, other++) {
    other->collide_with &= ~object->collide_mask;
    other->mask270 &= ~((unsigned __int64)1 << object->b259);
    other->mask13c8 &= ~((unsigned __int64)1 << object->b259);
    other->mask13d0 &= ~((unsigned __int64)1 << object->b259);
    if (other->last_takeover == object)
      other->last_takeover = NULL;
  }
  if (object->p112c != NULL)
    object->p112c->runtime_flags &= ~1;
  for (i32 j = 0; j < 2; j++) {
    if (object->lights[j].light != NULL) {
      NuDynamicLight::destroy(object->lights[j].light);
      object->lights[j].light = NULL;
    }
  }
  if (object->dynamic_light_id != -1) {
    rtlDynamicFree(object->dynamic_light_id);
    object->dynamic_light_id = -1;
  }
  DestroySnakeBody(object);
  APIObjectDestroy((APIOBJECTSYS_s *)WORLD->api_object_sys,
                   (APIOBJECT_s *)object);
  GameObjectsUnk005be6d0();
}

// FUNCTION: LEGOBATMAN 0x005be980
void GameObjectDimensions(GameObject_s *object) {
  if (object->b15c1 > 0 && object->f11cc == 1.0f &&
      object->p54->p24->collision_locator != -1 &&
      object->p50->locator_present[object->p54->p24->collision_locator] !=
          NULL &&
      object->b258 != 0) {
    f32 radius = object->p54->p24->collision_radius * object->f152c;
    object->height = radius;
    object->radius = radius;
  } else {
    object->radius = object->collision_radius;
    object->height = object->collision_height;
  }
  if (g_unk00ab3650 != NULL)
    g_unk00ab3650(object);
}

// FUNCTION: LEGOBATMAN 0x005bea10
void ScaleGameObject(GameObject_s *object) {
  if (object->b24c != -1 && WORLD->area != NULL)
    object->scaled_radius =
        object->p54->radius2c * object->scale * WORLD->area->object_scale;
  else
    object->scaled_radius = object->p54->radius2c * object->scale;
  object->collision_radius = object->f1530 * object->scale;
  object->collision_height =
      object->collision_radius * object->collision_y_scale;
  object->scaled_height =
      (object->p54->top38 - object->p54->bottom34) * object->f152c;
}

// from saga legoapi/characters/motion/camera.cpp
// FUNCTION: LEGOBATMAN 0x005beaa0
void GetTopBot(GameObject_s *object) {
  Unk_GameObject54 *character = object->p54;
  object->bottom1524 = character->bottom34;
  f32 top = character->top38;
  object->top1528 = top;
  if (object->f1530 == 0.0f)
    object->collision_y_scale = 0.0f;
  else
    object->collision_y_scale =
        (top - object->bottom1524) / (object->f1530 * 2.0f);
}

extern "C" void TerrainPlatGetMtx(i32 index, numtx_s **previous,
                                  numtx_s **current);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);

// GLOBAL: LEGOBATMAN 0x009ca98c
extern f32 g_unk009ca98c;

// FUNCTION: LEGOBATMAN 0x005beb00
void SetToLastSafePos(GameObject_s *object) {
  nuvec_s position;
  if (object->safe_platform_id != -1) {
    numtx_s *previous = NULL;
    numtx_s *current = NULL;
    TerrainPlatGetMtx(object->safe_platform_id, &previous, &current);
    position = *(nuvec_s *)&current->m30;
    position.y += 5.0f;
    f32 height = GameShadow(NULL, &position, g_unk009ca98c, -1);
    if (height != 2000000.0f)
      position.y = height;
  } else {
    position = object->last_safe_position;
  }
  object->start_position = position;
  object->saved_position = object->position = object->start_position;
}

// from saga legoapi/characters/core/players.cpp
// FUNCTION: LEGOBATMAN 0x005bebf0
i32 UnderPlayerControl(GameObject_s *object) {
  if (object->b1fc & 0x80)
    return 1;
  if (object->p1158 != NULL && (object->p1158->b1fc & 0x80))
    return 1;
  return 0;
}

// GLOBAL: LEGOBATMAN 0x0094176c
extern CHARCONTEXTINFO *CInfo;

// FUNCTION: LEGOBATMAN 0x005bec20
GameObject_s *FindGameObject(i32 character_id, u32 required_flags,
                             i32 alive_only, i32 vehicle_only,
                             i32 non_level_only) {
  GameObject_s *object = Obj;
  for (i32 i = 0; i < HIGHGAMEOBJECT; i++, object++) {
    if (!(object->flags1fc & 1))
      continue;
    if (vehicle_only != 0 && !(object->flags1fc & 0x1000))
      continue;
    if (required_flags != 0 &&
        (object->flags1f8 & required_flags) != required_flags)
      continue;
    if (character_id != -1 && object->character_id != character_id)
      continue;
    if (alive_only != 0 && (object->b257 != 0 ||
                            (CInfo[object->character_context].flags & 0x8000)))
      continue;
    if (non_level_only != 0 && object->platform_id != -1)
      continue;
    return object;
  }
  return NULL;
}

// saga legoapi/items/objects/gameobjects.cpp, without first_match (Mac
// signature has 11 parameters)
// FUNCTION: LEGOBATMAN 0x005bece0
GameObject_s *FindNearestGameObject(nuvec_s *position, GameObject_s *exclude,
                                    u32 required_flags, f32 radius,
                                    f32 extra_radius, i32 animation,
                                    i32 character_id, i32 player_index,
                                    f32 *distance_squared, i32 horizontal_only,
                                    i32 (*filter)(GameObject_s *)) {
  f32 radius_squared = radius * radius;
  GameObject_s *nearest = NULL;
  f32 nearest_distance = 100000000.0f;
  GameObject_s *object = Obj;
  for (i32 i = 0; i < HIGHGAMEOBJECT; i++, object++) {
    if (!(object->flags1fc & 1) || !(object->flags1fc & 0x1000) ||
        object->b257 != 0 || (object->flags130c & 0x20) ||
        (CInfo[object->character_context].flags & 0x8000))
      continue;
    if (character_id != -1 && object->character_id != character_id)
      continue;
    if (player_index >= 0) {
      if (player_index < 2) {
        if (object->b24c != player_index)
          continue;
      } else if (player_index == 99) {
        if (object->b24c == -1)
          continue;
      } else if (player_index == 100) {
        if (object->b24c != -1)
          continue;
      }
    }
    if (exclude && object == exclude)
      continue;
    if (required_flags &&
        (object->p54->model_flags & required_flags) != required_flags)
      continue;
    if (animation != -1 && ((void **)object->p50->p0c)[animation] == NULL)
      continue;
    if (filter && !filter(object))
      continue;
    f32 x = object->collision_position.x - position->x;
    f32 y = object->collision_position.y - position->y;
    f32 z = object->collision_position.z - position->z;
    f32 distance;
    if (horizontal_only)
      distance = x * x + z * z;
    else
      distance = x * x + y * y + z * z;
    if (exclude) {
      if (radius_squared <= 0.0f || distance < radius_squared) {
        f32 combined_radius =
            exclude->collision_radius + object->collision_radius + extra_radius;
        if (distance < combined_radius * combined_radius &&
            distance < nearest_distance) {
          nearest_distance = distance;
          nearest = object;
        }
      }
    } else if ((radius_squared <= 0.0f || distance < radius_squared) &&
               distance < nearest_distance) {
      nearest_distance = distance;
      nearest = object;
    }
  }
  if (nearest && distance_squared)
    *distance_squared = nearest_distance;
  return nearest;
}

// FUNCTION: LEGOBATMAN 0x005bef30
GameObject_s *FindNearestBoss(nuvec_s *position, f32 range,
                              GameObject_s *exclude) {
  range *= range;
  GameObject_s *nearest = NULL;
  GameObject_s *object = Obj;
  for (i32 i = 0; i < HIGHGAMEOBJECT; i++, object++) {
    if ((object->flags1fc & 1) && (object->flags1fc & 0x1000) &&
        object->b257 == 0 && !(object->flags130c & 0x20) && object != exclude &&
        (object->flags140c & 0x80000000) &&
        !(CInfo[object->character_context].flags & 0x8000)) {
      f32 distance = NuVecXZDistSqr(&object->position, position, NULL);
      if (distance < range) {
        range = distance;
        nearest = object;
      }
    }
  }
  return nearest;
}

// FUNCTION: LEGOBATMAN 0x005bf000
i32 GameObjectNearFloor(GameObject_s *object, f32 height, f32 *distance) {
  if (!(height > 0.0f))
    height = 0.0f;
  f32 tolerance = height * 0.025f;
  f32 bottom = object->bottom1524 * object->scale + object->position.y;
  if (object->f21c != 2000000.0f) {
    f32 top = object->top1528 * object->scale + object->position.y;
    if (top >= object->f21c) {
      f32 radius_tolerance = object->collision_radius / 0.225f * tolerance;
      if (tolerance > radius_tolerance)
        radius_tolerance = tolerance;
      f32 floor_distance = bottom - object->f21c;
      if (distance != NULL)
        *distance = floor_distance;
      if (floor_distance < radius_tolerance)
        return 1;
      return 0;
    }
  }
  if (distance != NULL)
    *distance = 2000000.0f;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005bf0f0
void GameObjectToCameraDistances() {
  nuvec_s camera = GameCam->position;
  GameObject_s *object = Obj;
  for (i32 i = 0; i < HIGHGAMEOBJECT; i++, object++) {
    if ((object->flags1fc & 1) && (object->flags1fc & 0x1000)) {
      f32 dx = camera.x - object->position.x;
      f32 dy = camera.y - object->position.y;
      f32 dz = camera.z - object->position.z;
      object->camera_distance = NuFsqrt(dx * dx + dy * dy + dz * dz);
    }
  }
}

// volatile: every product reads FRAMETIME as the fmul/fadd memory operand
// (GameObjectOrigin, UpdateLastSafePosition); a plain extern is CSE'd and
// loaded first.
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
#define VOLATILE_FRAMETIME (*(volatile f32 *)&FRAMETIME)
// A character-context id (saga LEGOCONTEXT_*; which one is not proven).
// GLOBAL: LEGOBATMAN 0x00960494
extern i32 g_unk00960494;

// Mac order between GameObjectToCameraDistances and PortalGameObject; saga
// body, but Batman's origin is always position + previous_velocity * dt.
// FUNCTION: LEGOBATMAN 0x005bf1c0
// All but two lines: `top` loads v80.y then fadds height; the original loads
// height first (as it does for radius in collision_max.x/z). Swaps, locals,
// chained stores, declaration order and later statements don't move it.
void GameObjectOrigin(GameObject_s *object) {
  object->flags1f8 |= 0x100;
  i32 locator;
  if (object->b15c1 > 0 &&
      (locator = object->p54->p24->model_origin_locator) != -1 &&
      object->p50 != NULL && object->p50->locator_present[locator] != NULL) {
    if (object->flags1310 & 0x20) {
      object->collision_position.x =
          object->locator_matrices[locator].m30 +
          object->previous_velocity.x * VOLATILE_FRAMETIME;
      object->collision_position.y =
          object->locator_matrices[locator].m31 +
          object->previous_velocity.y * VOLATILE_FRAMETIME +
          (object->bottom1524 + object->top1528) * object->scale * 0.5f;
      object->collision_position.z =
          object->locator_matrices[locator].m32 +
          object->previous_velocity.z * VOLATILE_FRAMETIME;
    } else {
      object->collision_position.x = 0.0f;
      object->collision_position.y = -object->bottom1524;
      object->collision_position.z = 0.0f;
      NuVecMtxRotate(&object->collision_position, &object->collision_position,
                     (numtx_s *)((u8 *)object + 0xb8));
      NuVecAdd(&object->collision_position, &object->collision_position,
               &object->position);
    }
    object->collision_position.x +=
        object->previous_velocity.x * VOLATILE_FRAMETIME;
    object->collision_position.y +=
        object->previous_velocity.y * VOLATILE_FRAMETIME;
    object->collision_position.z +=
        object->previous_velocity.z * VOLATILE_FRAMETIME;
  } else if (object->b15c1 > 0 && object->f11cc == 1.0f &&
             object->p54->p24->collision_locator != -1 &&
             object->p50
                     ->locator_present[object->p54->p24->collision_locator] !=
                 NULL &&
             object->b258 != 0) {
    object->collision_position =
        *(nuvec_s *)&object
             ->locator_matrices[object->p54->p24->collision_locator]
             .m30;
  } else {
    object->flags1f8 ^= 0x100;
    object->collision_position.x =
        (object->previous_velocity.x * VOLATILE_FRAMETIME) + object->position.x;
    object->collision_position.y =
        object->position.y + object->previous_velocity.y * VOLATILE_FRAMETIME +
        (object->bottom1524 + object->top1528) * object->scale * 0.5f;
    object->collision_position.z =
        object->position.z + object->previous_velocity.z * VOLATILE_FRAMETIME;
  }
  object->collision_min.x = object->collision_position.x - object->radius;
  object->collision_max.x = object->collision_position.x + object->radius;
  object->collision_min.z = object->collision_position.z - object->radius;
  object->collision_max.z = object->collision_position.z + object->radius;
  f32 bottom = object->collision_position.y - object->height;
  object->collision_min.y = bottom;
  f32 top = object->height + object->collision_position.y;
  object->collision_max.y = top;
  object->upper_position.x =
      object->position.x + object->previous_velocity.x * VOLATILE_FRAMETIME;
  object->upper_position.y = top;
  object->upper_position.z =
      object->position.z + object->previous_velocity.z * VOLATILE_FRAMETIME;
  object->lower_position.x =
      object->position.x + object->previous_velocity.x * VOLATILE_FRAMETIME;
  object->lower_position.y = bottom;
  object->lower_position.z =
      object->position.z + object->previous_velocity.z * VOLATILE_FRAMETIME;
  object->collision_origin.x =
      object->position.x + object->previous_velocity.x * VOLATILE_FRAMETIME;
  object->collision_origin.y =
      bottom + object->previous_velocity.y * VOLATILE_FRAMETIME;
  object->collision_origin.z =
      object->position.z + object->previous_velocity.z * VOLATILE_FRAMETIME;
  ((AIPACKET_s *)object->process290)->terrain_origin = object->collision_origin;
  if (g_unk00960494 != -1 && object->character_context == g_unk00960494 &&
      object->b9dd == 5) {
    ((AIPACKET_s *)object->process290)->terrain_origin = object->launch_origin;
    return;
  }
  unsigned __int64 flags = CInfo[object->character_context].flags;
  if (flags & 0x2000000000) {
    ((AIPACKET_s *)object->process290)->terrain_origin.y =
        object->external_force.y;
  } else if ((flags & 0x80000) && !(object->context_variant_flags & 0x800)) {
    ((AIPACKET_s *)object->process290)->terrain_origin.y += (f32)(top - bottom);
  } else if (flags & 0x100000) {
    ((AIPACKET_s *)object->process290)->terrain_origin = object->position;
  } else {
    ((AIPACKET_s *)object->process290)->terrain_origin.y =
        ((AIPACKET_s *)object->process290)->terrain_origin.y -
        object->terrain_origin_floor_offset;
    if (((AIPACKET_s *)object->process290)->terrain_origin.y < object->f21c &&
        object->f21c < object->collision_origin.y + object->scaled_height)
      ((AIPACKET_s *)object->process290)->terrain_origin.y = object->f21c;
  }
}

struct RotationGameCharacter {
  u8 pad0[0x20];
  f32 min_x; // 0x20
  f32 min_z; // 0x24
  f32 max_x; // 0x28
  f32 max_z; // 0x2c
  u8 pad30[0xbc - 0x30];
  f32 hover_height; // 0xbc
  u8 padc0[0x13c - 0xc0];
  union {
    u32 flags13c; // 0x13c
    struct {
      u32 pad13c_0 : 21;
      u32 four_point_suspension : 1; // 0x200000
    };
  };
  u8 pad140[0x14c - 0x140];
  u32 flags14c; // 0x14c
};

struct RotationCharacterData {
  i32 name_id;
  u32 model_flags; // 0x04
  u8 pad8[0x24 - 8];
  RotationGameCharacter *game_character; // 0x24
};

struct RotationTechno {
  u8 pad0[0x5e];
  u8 b5e; // 0x5e
};

struct RotationSuspension {
  f32 height;
  f32 velocity;
};

// GameObject_s with the fields only GameObjectRotation uses (saga names).
struct RotationObject {
  u8 pad0[0x54];
  RotationCharacterData *character_data; // 0x54
  u8 pad58[0x5c - 0x58];
  nuvec_s position; // 0x5c
  u8 pad68[0x80 - 0x68];
  nuvec_s collision_position; // 0x80
  nuvec_s start_position;     // 0x8c
  u8 pad98[0xa8 - 0x98];
  f32 scale; // 0xa8
  u8 padac[0x178 - 0xac];
  nuvec_s collision_min; // 0x178
  u8 pad184[0x1dc - 0x184];
  f32 bounds_radius;      // 0x1dc
  f32 bounds_half_height; // 0x1e0
  u8 pad1e4[0x1fc - 0x1e4];
  u8 flags_1fc; // 0x1fc
  u8 pad1fd[0x21c - 0x1fd];
  f32 floor_height; // 0x21c
  u8 pad220[0x244 - 0x220];
  u16 pitch_angle;    // 0x244
  u16 movement_angle; // 0x246
  u16 roll_angle;     // 0x248
  u8 pad24a[0x24c - 0x24a];
  i8 player_index; // 0x24c
  i8 ground_flags; // 0x24d
  u8 pad24e[0x24f - 0x24e];
  i8 ground_layer; // 0x24f
  u8 pad250[0x251 - 0x250];
  i8 surface; // 0x251
  u8 pad252[0x92c - 0x252];
  RotationSuspension suspension[4]; // 0x92c
  u8 pad94c[0x9bc - 0x94c];
  RotationTechno *techno; // 0x9bc
  u8 pad9c0[0x9c8 - 0x9c0];
  u16 saved_pitch; // 0x9c8
  u8 pad9ca[0x9cc - 0x9ca];
  u16 saved_roll; // 0x9cc
  u8 pad9ce[0x9d0 - 0x9ce];
  i16 context_animation; // 0x9d0
  u8 pad9d2[0x9d9 - 0x9d2];
  u8 context_phase; // 0x9d9
  u8 pad9da[0x9db - 0x9da];
  i8 character_context; // 0x9db
  u8 pad9dc[0x9e4 - 0x9dc];
  u32 flags_9e4; // 0x9e4
  u8 pad9e8[0x1120 - 0x9e8];
  nuvec_s suspension_normal; // 0x1120
  u8 pad112c[0x144c - 0x112c];
  nuvec_s surface_normal; // 0x144c
  u8 pad1458[0x1524 - 0x1458];
  f32 bottom; // 0x1524
  u8 pad1528[0x159e - 0x1528];
  u16 shadow_pitch;      // 0x159e
  u16 shadow_roll;       // 0x15a0
  u16 surface_pitch;     // 0x15a2
  u16 surface_roll;      // 0x15a4
  u16 tilt_target_pitch; // 0x15a6
  u16 tilt_target_roll;  // 0x15a8
  u8 pad15aa[0x15c2 - 0x15aa];
  u8 movement_mode; // 0x15c2
};

struct Unk631040Obj;
void Unk631040(Unk631040Obj *obj, f32 *m, nuvec_s *out);
f32 FUN_004b8940(GameObject_s *obj, f32 *out);
void FUN_005adf10(char *obj, f32 *out);
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
i32 RotDiff(u16 current, u16 target);
u16 SeekRot(u16 current, u16 target, f32 rate);

// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 VehicleArea;
// GLOBAL: LEGOBATMAN 0x00aca580
extern i32 g_unk00aca580;
// GLOBAL: LEGOBATMAN 0x00aca588
extern i32 g_unk00aca588;
// GLOBAL: LEGOBATMAN 0x00960574
extern i32 g_unk00960574;
// GLOBAL: LEGOBATMAN 0x00960588
extern i32 g_unk00960588;
// GLOBAL: LEGOBATMAN 0x009604e0
extern i32 g_unk009604e0;
// GLOBAL: LEGOBATMAN 0x009604e4
extern i32 g_unk009604e4;
// GLOBAL: LEGOBATMAN 0x009604e8
extern i32 g_unk009604e8;
// GLOBAL: LEGOBATMAN 0x009604ec
extern i32 g_unk009604ec;
// GLOBAL: LEGOBATMAN 0x009604f0
extern i32 g_unk009604f0;
// GLOBAL: LEGOBATMAN 0x009604f4
extern i32 g_unk009604f4;
// GLOBAL: LEGOBATMAN 0x009604f8
extern i32 g_unk009604f8;
// GLOBAL: LEGOBATMAN 0x009618d0
extern i16 g_unk009618d0;
// GLOBAL: LEGOBATMAN 0x00961a88
extern i16 g_unk00961a88;
struct ClimbType_s;
// GLOBAL: LEGOBATMAN 0x009623b8
extern struct TERRSURFACE_s SurfaceTypes[32];
// GLOBAL: LEGOBATMAN 0x00aa0560
extern u16 temp_xrot;
// GLOBAL: LEGOBATMAN 0x00aa055c
extern i16 temp_zrot;
// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s v000;

// from saga legoapi/items/base/game_object.cpp
// FUNCTION: LEGOBATMAN 0x005bf600
void GameObjectRotation(RotationObject *object, i32 mode) {
  RotationGameCharacter *game;
  u16 x;
  u16 z;
  u16 target_x;
  u16 target_z;
  u32 flags;
  i32 vehicle;
  i32 magnet = 0;
  i32 surface_slide = 0;
  i32 sliding;
  i32 grapple;
  i32 alignment;
  i32 reflection;
  nuvec_s direction;

  if (object->character_data->game_character->four_point_suspension) {
    nuvec_s normal;
    nuvec_s corner[3];
    nuvec_s first_edge;
    nuvec_s second_edge;
    nuvec_s points[4];
    nuvec_s offsets[4];
    nuvec_s base;
    nuvec_s sample;
    RotationSuspension *suspension = object->suspension;
    f32 drop = object->position.y - object->start_position.y;
    f32 rate = drop / (const f32 &)VOLATILE_FRAMETIME;
    f32 gravity =
        (VehicleArea != 0 ? -10.0f : -5.0f) * (const f32 &)VOLATILE_FRAMETIME;
    f32 height;
    f32 size;
    f32 width;
    i32 index;
    Unk631040((Unk631040Obj *)object, (f32 *)offsets, NULL);
    size = NuFabs(object->character_data->game_character->min_z -
                  object->character_data->game_character->max_z);
    width = NuFabs(object->character_data->game_character->min_x -
                   object->character_data->game_character->max_x);
    if (width > size)
      size = width;
    size *= 0.5;
    base.x = object->position.x;
    base.y = object->bottom * object->scale + object->position.y;
    base.z = object->position.z;
    for (index = 0; index < 4; ++index, ++suspension) {
      NuVecRotateY(&points[index], &offsets[index], object->movement_angle);
      NuVecAdd(&points[index], &points[index], &base);
      sample.x = points[index].x;
      sample.y = base.y;
      sample.z = points[index].z;
      height = GameShadow((GameObject_s *)object, &sample, size, -1);
      if (height == 2000000.0f) {
        suspension->height = base.y;
        suspension->velocity = drop / (const f32 &)VOLATILE_FRAMETIME;
      } else {
        suspension->height = suspension->height + drop;
        suspension->velocity = suspension->velocity + gravity;
        suspension->height +=
            suspension->velocity * (const f32 &)VOLATILE_FRAMETIME;
        if (suspension->height < height) {
          suspension->height = height;
          suspension->velocity = rate;
        }
        height = base.y - object->bounds_radius * 2.0f;
        if (suspension->height < height) {
          suspension->height = height;
          suspension->velocity = rate;
        } else {
          height = object->bounds_radius * 3.0 + base.y;
          if (suspension->height > height) {
            suspension->height = height;
            suspension->velocity = rate;
          }
        }
      }
      corner[0].x = points[index].x;
      corner[0].y = suspension->height;
      corner[0].z = points[index].z;
    }
    normal = v000;
    for (index = 0; index < 4;) {
      i32 next_index = (index + 1) % 4;
      i32 after_index = (next_index + 1) % 4;
      corner[0].x = points[index].x;
      corner[0].y = object->suspension[index].height;
      corner[0].z = points[index].z;
      corner[1].x = points[next_index].x;
      corner[1].y = object->suspension[next_index].height;
      corner[1].z = points[next_index].z;
      corner[2].x = points[after_index].x;
      corner[2].y = object->suspension[after_index].height;
      corner[2].z = points[after_index].z;
      NuVecSub(&first_edge, &corner[1], &corner[0]);
      NuVecSub(&second_edge, &corner[2], &corner[0]);
      NuVecCross(&first_edge, &first_edge, &second_edge);
      NuVecAdd(&normal, &normal, &first_edge);
      index++;
    }
    NuVecScale(&normal, &normal, 0.25f);
    if (normal.y > 0.0f)
      NuVecNorm(&object->suspension_normal, &normal);
  }

  if (g_unk00960574 != -1 && object->character_context == g_unk00960574)
    vehicle = 1;
  else
    vehicle = 0;

  if (g_unk00aca588 != 0 &&
      (object->character_data->game_character->flags14c & 0x2000) != 0 &&
      !vehicle) {
    if (object->surface >= 0 && object->surface < 0x20 &&
        (((u32(*)[7])ClimbTypes)[object->surface][0] & 0x200) != 0)
      surface_slide = 1;
    else if (g_unk009604f8 != -1 && object->character_context == g_unk009604f8)
      surface_slide = 1;
    else
      return;
  } else if (g_unk00aca580 != 0 && g_unk00960588 != -1 &&
             object->character_context == g_unk00960588 &&
             (object->flags_9e4 & 0x200) != 0 &&
             (object->flags_9e4 & 0x40) != 0) {
    return;
  }

  if ((object->flags_1fc & 4) == 0) {
    if (object->character_data->game_character->four_point_suspension &&
        !vehicle) {
      FindAnglesZX(&object->suspension_normal, &object->surface_pitch,
                   &object->surface_roll);
    } else if (object->surface_normal.x != 0.0f ||
               object->surface_normal.y != 1.0f ||
               object->surface_normal.z != 0.0f) {
      FindAnglesZX(&object->surface_normal, &object->surface_pitch,
                   &object->surface_roll);
    } else {
      object->surface_roll = 0;
      object->surface_pitch = 0;
    }
  }

  temp_xrot = object->surface_pitch;
  temp_zrot = object->surface_roll;
  x = temp_xrot;
  z = temp_zrot;
  game = object->character_data->game_character;
  flags = game->flags13c;
  sliding = (flags & 0x200) != 0 && g_unk009604f8 != -1 &&
            object->character_context == g_unk009604f8;
  grapple = g_unk009604e0 != -1 && object->character_context != -1 &&
            (object->character_context == g_unk009604e0 ||
             object->character_context == g_unk009604e4 ||
             object->character_context == g_unk009604e8) &&
            object->context_phase == 0;
  if (object->character_context != -1 &&
      (object->character_context == g_unk009604ec ||
       object->character_context == g_unk009604f0 ||
       object->character_context == g_unk009604f4) &&
      (g_unk00961a88 == -1 || object->context_animation != g_unk00961a88) &&
      (g_unk009618d0 == -1 || object->context_animation != g_unk009618d0) &&
      object->techno != NULL) {
    if ((object->techno->b5e & 4) != 0)
      magnet = 1;
    else if ((flags & 0x10000000) != 0)
      magnet = 1;
  }

  alignment = 0;
  if (object->movement_mode == 2 &&
      (((object->character_data->model_flags & 0x100) != 0 && !vehicle) ||
       ((flags & 0x200000) != 0 && !vehicle) || surface_slide || sliding)) {
    f32 hover = (object->character_data->model_flags & 0x2000) != 0
                    ? FUN_004b8940((GameObject_s *)object, NULL)
                    : game->hover_height;
    if (hover > 0.0f) {
      if (object->floor_height != 2000000.0f) {
        f32 limit = 2.5 * hover;
        f32 fraction = object->collision_min.y - object->floor_height;
        if (fraction < hover) {
          fraction = 1.0f;
        } else if (limit > fraction) {
          fraction = 1.0f - (fraction - hover) / (limit - hover);
        } else {
          fraction = 0.0f;
        }
        x = (u16)((f32)RotDiff(0, temp_xrot) * fraction);
        z = (u16)((f32)RotDiff(0, temp_zrot) * fraction);
      } else {
        x = z = 0;
      }
      alignment = 2;
    } else if (object->ground_flags != 0 ||
               (object->character_data->game_character->four_point_suspension &&
                !vehicle) ||
               surface_slide || sliding) {
      alignment = 1;
      if (object->character_data->game_character->four_point_suspension &&
          GameObjectNearFloor((GameObject_s *)object, 3.0f, NULL))
        alignment = 2;
    } else if ((object->character_data->model_flags & 0x100) != 0 &&
               (g_unk00960574 == 0 ||
                object->character_context != g_unk00960574) &&
               object->character_data->game_character->hover_height == 0.0f &&
               (object->character_data->game_character->flags13c & 0x100) !=
                   0 &&
               object->floor_height != 2000000.0f) {
      f32 vertical_gap = object->collision_min.y - object->floor_height;
      if (vertical_gap < object->bounds_half_height)
        alignment = 1;
    }
  }

  reflection = (object->character_data->model_flags & 0x2000) != 0 &&
               object->character_data->game_character->hover_height > 0.0f &&
               (object->ground_layer == 7 || object->ground_layer == 0x10) &&
               object->player_index == -1;

  if (mode == 1) {
    object->shadow_pitch = x;
    object->shadow_roll = z;
    if (alignment != 0) {
      if (magnet) {
        if ((g_unk00961a88 != -1 &&
             object->context_animation == g_unk00961a88) ||
            (g_unk009618d0 != -1 &&
             object->context_animation == g_unk009618d0)) {
          object->pitch_angle = 0;
          object->roll_angle = 0;
        } else {
          object->pitch_angle = object->saved_pitch;
          object->roll_angle = object->saved_roll;
        }
      } else if (grapple) {
        FUN_005adf10((char *)object, (f32 *)&direction);
        NuVecSub(&direction, &direction, &object->collision_position);
        FindAnglesZX(&direction, &object->pitch_angle, &object->roll_angle);
      } else if (reflection) {
        object->pitch_angle = object->tilt_target_pitch;
        object->roll_angle = object->tilt_target_roll;
      } else if (!(alignment == 2 ||
                   object->surface_normal.y > NuCosApprox(0x2000))) {
        object->pitch_angle = 0;
        object->roll_angle = 0;
      } else {
        object->pitch_angle = x;
        object->roll_angle = z;
      }
    } else {
      object->pitch_angle = object->roll_angle = 0;
    }
  } else if (mode == 2) {
    if (object->shadow_pitch != object->surface_pitch)
      object->shadow_pitch = SeekRot(object->shadow_pitch, x, 8.0f);
    if (object->shadow_roll != object->surface_roll)
      object->shadow_roll = SeekRot(object->shadow_roll, z, 8.0f);
    if (object->movement_mode == 2) {
      if (magnet) {
        if ((g_unk00961a88 != -1 &&
             object->context_animation == g_unk00961a88) ||
            (g_unk009618d0 != -1 &&
             object->context_animation == g_unk009618d0)) {
          object->pitch_angle = target_x = 0;
          object->roll_angle = target_z = 0;
        } else {
          target_x = object->saved_pitch;
          target_z = object->saved_roll;
        }
      } else if (grapple) {
        FUN_005adf10((char *)object, (f32 *)&direction);
        NuVecSub(&direction, &direction, &object->collision_position);
        FindAnglesZX(&direction, &target_x, &target_z);
      } else if (reflection) {
        target_x = object->tilt_target_pitch;
        target_z = object->tilt_target_roll;
      } else if (alignment == 2 ||
                 (alignment != 0 &&
                  object->surface_normal.y > NuCosApprox(0x2000))) {
        target_x = x;
        target_z = z;
      } else {
        target_z = 0;
        target_x = 0;
      }

      if (object->pitch_angle != target_x)
        object->pitch_angle = SeekRot(object->pitch_angle, target_x, 8.0f);
      if (object->roll_angle != target_z)
        object->roll_angle = SeekRot(object->roll_angle, target_z, 8.0f);
    }
  }
}

struct nugscn_s;
struct nugscn_s;
struct nuvec_s;
i16 NuPortalWhichRoom(nugscn_s *scene, nuvec_s *pos);

// FUNCTION: LEGOBATMAN 0x005c02c0
void PortalGameObject(GameObject_s *object, i32 enabled, i32 update_room,
                      i16 room, nugscn_s *scene) {
  if (enabled != 0) {
    object->portal_update_room = update_room;
    object->portal_enabled = 1;
    if (room != -1)
      object->room = room;
    else
      object->room = scene != NULL
                         ? NuPortalWhichRoom((nugscn_s *)scene,
                                             &object->collision_position)
                         : -1;
  } else {
    object->portal_enabled = 0;
  }
}

// GLOBAL: LEGOBATMAN 0x00ab3790
extern nuvec_s plr_lastpos;
// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s v000;

void InitSurfaceInfo(GameObject_s *object);
i32 SetObjOnSurface(GameObject_s *object, i32 a);
void AISysGetCharacterPathPos(AISYS_s *system, GameObject_s *obj,
                              AIPACKET_s *packet, i32 checks, i32 ground);

// Mac order between PortalGameObject and UpdateLastSafePosition; saga body.
// FUNCTION: LEGOBATMAN 0x005c0340
void SnapCreaturePos(GameObject_s *object, nuvec_s *position, i32 angle,
                     AIPATHINFO *path_info, i32 set_on_surface) {
  object->position = *position;
  object->movement_angle = angle;
  object->facing_angle = angle;
  object->movement_facing_angle = angle;
  object->collision_position = object->position;
  object->v98 = object->position;
  plr_lastpos = object->collision_position;
  object->start_position = object->collision_position;
  object->respawn_position = object->position;
  object->last_safe_position = object->position;
  object->saved_position = object->position;
  object->reset_velocity = v000;
  object->velocity = object->reset_velocity;
  InitSurfaceInfo(object);
  if (set_on_surface != 0)
    SetObjOnSurface(object, 0);
  if (path_info != NULL)
    *(AIPATHINFO *)((u8 *)object + 0x3e8) = *path_info;
  else
    AISysGetCharacterPathPos(WORLD->aisys, (GameObject_s *)object,
                             (AIPACKET_s *)object->process290, 0xff, 1);
}

// Batman's character-context ids (saga LEGOCONTEXT_*; which is which is not
// proven).
// GLOBAL: LEGOBATMAN 0x00960488
extern i32 g_unk00960488;
// GLOBAL: LEGOBATMAN 0x009604c0
extern i32 g_unk009604c0;
// GLOBAL: LEGOBATMAN 0x009604c4
extern i32 g_unk009604c4;
// GLOBAL: LEGOBATMAN 0x00960524
extern i32 g_unk00960524;
// GLOBAL: LEGOBATMAN 0x00960574
extern i32 g_unk00960574;

// GLOBAL: LEGOBATMAN 0x009623b8
extern TERRSURFACE_s SurfaceTypes[32];
// GLOBAL: LEGOBATMAN 0x00962738
extern TERRSURFACE_s LayerTypes[17];
// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 VehicleArea;
// GLOBAL: LEGOBATMAN 0x00aca578
extern i32 BonusArea;
// GLOBAL: LEGOBATMAN 0x00963244
extern i32 LevSafePlatID[2];
i32 NoLayerKill(GameObject_s *object);

// Inlined into UpdateLastSafePosition three times (saga
// ClearLastSafeTakeoverSource).
#define CLEARTAKEOVER005C04C0(object)                                          \
  {                                                                            \
    if ((object)->last_takeover != NULL && !((object)->flags1580 & 8) &&       \
        (g_unk009604c4 == -1 ||                                                \
         (object)->character_context != g_unk009604c4) &&                      \
        (g_unk009604c0 == -1 || (object)->character_context != g_unk009604c0)) \
      (object)->last_takeover = NULL;                                          \
  }

// Mac order between SnapCreaturePos and GameObjectSetCanUse; saga body (saga
// keeps it in move.cpp) with ClearLastSafeTakeoverSource inlined.
// FUNCTION: LEGOBATMAN 0x005c04c0
void UpdateLastSafePosition(GameObject_s *object) {
  object->flags1414 &= ~0x1000000;
  if (object->b257 == 0 &&
      (g_unk00960488 == -1 || object->character_context != g_unk00960488) &&
      !(object->b1fc & 4)) {
    object->v1c0 = object->position;
    GameObject_s *terrain_object =
        object->p1158 != NULL && g_unk009604c0 != -1 &&
                object->character_context == g_unk009604c0
            ? object->p1158
            : object;
    i8 surface = terrain_object->surface;
    i32 unsafe;
    if (surface != -1 && (SurfaceTypes[surface].flags & 0x8e041)) {
      unsafe = 1;
    } else {
      i8 layer = terrain_object->ground_layer;
      if (layer != -1 && ((LayerTypes[layer].flags & 1) || layer == 9))
        unsafe = 1;
      else if (LayerTypes[layer].flags & 0x700000)
        unsafe = 1;
      else
        unsafe = 0;
    }
    if (unsafe && VehicleArea != 0 && BonusArea != 0 &&
        terrain_object->p54->p24->fbc > 0.0f)
      unsafe = 0;
    do {
      if (object->flags1414 & 0x20)
        break;
      char context = object->character_context;
      if (CInfo[context].flags & 0x800000000)
        break;
      if (object->ground_flags == 0 &&
          (context == -1 ||
           (context != g_unk009604c0 && context != g_unk00960524 &&
            context != g_unk009604c4 && context != g_unk00960574)) &&
          VehicleArea == 0) {
        u32 flags = object->p54->model_flags;
        if (((flags & 0x2000) == 0 || !(object->p54->p24->fbc > 0.0f)) &&
            ((flags & 0x8000) == 0 || object->jump_variant_state != 1))
          break;
      }
      if (object->f21c == 2000000.0f)
        break;
      i16 platform = object->s15b8;
      i16 shadow_platform;
      if (!((platform == -1 || platform == LevSafePlatID[0] ||
             platform == LevSafePlatID[1]) &&
            ((shadow_platform = object->supporting_platform_id) == -1 ||
             shadow_platform == LevSafePlatID[0] ||
             shadow_platform == LevSafePlatID[1])) &&
          (LastSafePosExtraFn == NULL || !LastSafePosExtraFn(object)))
        break;
      if (!(object->lower_position.y > object->f21c - 0.1f) || unsafe)
        break;
      object->flags1414 |= 0x1000000;
      object->last_safe_position = object->position;
      object->fall_recovery_timer = 0.0f;
      if ((((AIPATHINFO *)((u8 *)object + 0x3e8))->flags & 1) &&
          (((u32 *)((AIPATHINFO *)((u8 *)object + 0x3e8))->connection)[1] |
           ((u32 *)((AIPATHINFO *)((u8 *)object + 0x3e8))->connection)[0]) ==
              0) {
        CLEARTAKEOVER005C04C0(object);
        object->respawn_position = object->position;
        object->flags1fc |= 0x2000;
      }
      if ((object->b24c == 0 || object->b24c == 1) && object->f1238 <= 0.0f &&
          GameCam->blend_time >= GameCam->blend_duration &&
          object->sock_position.sock_index != -1) {
        CLEARTAKEOVER005C04C0(object);
        object->last_safe_camera_position = object->position;
      }
      goto done;
    } while (0);
    {
      i8 edge_layer;
      if ((object->b1fc & 0x80) && (edge_layer = object->ground_layer) != -1 &&
          (LayerTypes[edge_layer].flags & 1) && !NoLayerKill(object)) {
        if (object->fall_recovery_timer <= 0.0f)
          object->fall_hover_height = object->position.y;
        object->fall_recovery_timer += VOLATILE_FRAMETIME;
      } else {
        object->fall_recovery_timer = 0.0f;
      }
      if (WORLD->current_level->flags & 0x40000)
        object->last_safe_position = object->position;
    }
  }
done:
  if (!(object->flags1414 & 0x4000000) && !(object->flags1fc & 0x80) &&
      (g_unk00960524 == -1 || object->character_context != g_unk00960524) &&
      (object->flags1fc & 0x2000)) {
    if (((AIPATHINFO *)((u8 *)object + 0x3e8))->flags & 1)
      CLEARTAKEOVER005C04C0(object);
    object->last_safe_position = object->respawn_position;
  }
  object->flags1414 &= ~0x20;
}

// FUNCTION: LEGOBATMAN 0x005c09c0
void GameObjectSetCanUse(GameObject_s *object, void *target, u8 action,
                         u8 action2, f32 parameter) {
  object->can_use_object = target;
  object->use_action_parameter = parameter;
  object->use_action = action;
  object->use_action2 = action2;
}

// GLOBAL: LEGOBATMAN 0x00aca8f8
extern i32 g_unk00aca8f8;
// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;

struct BTWorld_s;
BoltTypeKw_s *BoltType_FindByID(i32 id, BTWorld_s *world);
i32 Arcade_GetMode(u32 *flags);

i32 SpecialMove_VictimIgnoreAttacks(GameObject_s *object);

// Mac order (GameObjectSetCanUse, GameObj_GetName, TargetGameObject,
// GameObjectGetRealPos) and Mac signature (12 parameters); saga body with
// Batman's bolt-type cones, a minimum range and a single-target mode.
// FUNCTION: LEGOBATMAN 0x005c09f0
GameObject_s *TargetGameObject(GameObject_s *object, nuvec_s *position,
                               nuvec_s *direction, f32 radius,
                               f32 range_squared, u32 model_mask,
                               i32 directional, i32 require_drawn, i32 bolt_id,
                               f32 min_range_squared, GameObject_s *only,
                               i32 any_side) {
  GameObject_s *previous = NULL;
  nuvec_s aim = *direction;
  if (g_unk00aca8f8 != 0)
    return NULL;
  BoltTypeKw_s *bolt =
      bolt_id != -1 ? BoltType_FindByID(bolt_id, (BTWorld_s *)WORLD) : NULL;
  f32 nearest_distance = range_squared;
  GameObject_s *best = NULL;
  nuvec_s min;
  nuvec_s max;
  min.x = position->x - radius;
  min.z = position->z - radius;
  max.x = position->x + radius;
  max.z = position->z + radius;
  if (directional != 0) {
    aim = *direction;
    if (bolt != NULL && (bolt->flags & 0x20000)) {
      aim.y = 0.0f;
      NuVecNorm(&aim, &aim);
    }
  }
  if (Arcade_GetMode(NULL) == 0)
    any_side = 1;
  f32 near_distance;
  f32 mid_distance;
  f32 near_angle;
  u16 mid_angle;
  u16 far_angle;
  if (bolt != NULL) {
    near_distance = bolt->target_dist_near;
    mid_distance = bolt->target_dist_mid;
    near_angle = bolt->target_deg_near;
    mid_angle = bolt->target_deg_mid;
    far_angle = bolt->target_deg_far;
  } else {
    near_distance = 6.25f;
    mid_angle = 0x2000;
    far_angle = 0x1555;
    mid_distance = 100.0f;
    near_angle = 10922.0f;
  }
  GameObject_s *target = Obj;
  for (i32 i = 0; i < HIGHGAMEOBJECT; i++, target++) {
    if (only != NULL) {
      target = only;
      i = HIGHGAMEOBJECT;
    }
    if (target == object || !(target->flags1fc & 0x1000) || target->b257 != 0 ||
        (require_drawn != 0 && target->b254 == 0) || (target->flags1414 & 8))
      continue;
    if (bolt != NULL && (bolt->flags & 0x1000000000) &&
        !(target->flags140c & 0x80000000))
      continue;
    if (g_unk009604c0 != -1 && target->character_context == g_unk009604c0)
      continue;
    if (g_unk00960524 != -1 && target->character_context == g_unk00960524)
      continue;
    if (g_unk009604c4 != -1 && target->character_context == g_unk009604c4)
      continue;
    if (CInfo[target->character_context].flags & 0x8000)
      continue;
    if (model_mask != 0) {
      if (!(target->p54->model_flags & model_mask))
        continue;
    } else if (any_side == 0 &&
               !((target->flags1f8 ^ object->flags1f8) & 0x10001))
      continue;
    if (CInfo[target->character_context].flags & 0x8000)
      continue;
    if (any_side == 0 && (object->b1fc & 0x80) &&
        !(target->flags1414 & 0x2000000) &&
        !(((Unk_WorldApiObjSys *)WORLD->api_object_sys)
              ->line_of_sight[object->b259] &
          ((unsigned __int64)1 << target->b259)))
      continue;
    if (SpecialMove_VictimIgnoreAttacks(target))
      continue;
    if (target->collision_position.x < min.x ||
        target->collision_position.x > max.x ||
        target->collision_position.z < min.z ||
        target->collision_position.z > max.z)
      continue;
    if ((object->i1164 == 2 || object->i1164 == 1) &&
        (object->coupled_trailer == target ||
         target->coupled_trailer == object))
      continue;
    nuvec_s delta;
    f32 distance = NuVecDistSqr(&target->collision_position, position, &delta);
    if (distance < nearest_distance && distance > min_range_squared) {
      if (directional == 0)
        NuVecRotateY(&aim, &v001,
                     NuAtan2D(target->collision_position.x - position->x,
                              target->collision_position.z - position->z));
      if (bolt != NULL && (bolt->flags & 0x20000))
        delta.y = 0.0f;
      NuVecNorm(&delta, &delta);
      f32 dot = NuVecDot(&delta, &aim);
      u16 angle = distance < near_distance && directional != 0
                      ? (u16)near_angle
                      : (mid_distance > distance ? mid_angle : far_angle);
      if (dot > NuCosApprox(angle)) {
        if (target == object->target1150)
          previous = target;
        else {
          nearest_distance = distance;
          best = target;
        }
      }
    }
  }
  if (best == NULL && previous != NULL)
    best = previous;
  return best;
}

// FUNCTION: LEGOBATMAN 0x005c0f30
void GameObjectGetRealPos(GameObject_s *object, nuvec_s *position) {
  position->x = object->position.x;
  position->y = object->bottom1524 * object->scale + object->position.y +
                (object->collision_max.y - object->collision_min.y) * 0.5f;
  position->z = object->position.z;
}

// FUNCTION: LEGOBATMAN 0x005c0f70
void SetFlicker(GameObject_s *object, float duration) {
  object->flicker_time = duration;
  object->flags1310 &= ~0x380000;
}

struct CHARACTERDATA_s {
  i32 name_id; // 0x00
  u8 pad4[0xc - 4];
  char *file; // 0x0c
  u8 pad10[0x48 - 0x10];
};

struct CHARACTERDATA;
// GLOBAL: LEGOBATMAN 0x00acb81c
extern CHARACTERDATA *CDataList;
// GLOBAL: LEGOBATMAN 0x00a957f8
extern char **TTab;
// GLOBAL: LEGOBATMAN 0x0095eb6c
extern char *txt_UNKNOWN;
// GLOBAL: LEGOBATMAN 0x00a9581c
extern i16 *g_unk00a9581c;

// The two weirdo character ids (saga's id_WEIRDO1/id_WEIRDO2).

// saga's Game.customizer[i] fields
struct Unk_0060ff90 {
  u8 pad0[0x18];
  char name[0x20];   // 0x18
  u8 use_saved_name; // 0x38
};
unsigned char *Unk_0060ff90(i32 index, i32 b);

i32 Text_GetMaxOverallStrings(void);

// Both CDataList blocks are check-then-reload: name_id is re-read after
// each test.
// FUNCTION: LEGOBATMAN 0x005c0f90
char *GameObj_GetName(i32 model, GameObject_s *object, char *buffer,
                      i32 use_file_name) {
  if (object != NULL) {
    if (!(object->flags1418 & 0x800) && object->p1158 != NULL &&
        object->p1158->p54->name_id != -1)
      model = object->p1158->character_id;
    else
      model = object->character_id;
  } else if (model == -1) {
    return txt_UNKNOWN;
  }
  if (buffer != NULL && g_obj00acad30.chars != NULL) {
    i32 index = -1;
    if (model == g_obj00acad30.chars->id_weirdo1) {
      if (((struct Unk_0060ff90 *)Unk_0060ff90(0, 0))->use_saved_name)
        index = 0;
    } else if (model == g_obj00acad30.chars->id_weirdo2) {
      if (((struct Unk_0060ff90 *)Unk_0060ff90(1, 0))->use_saved_name)
        index = 1;
    }
    if (index != -1) {
      NuStrCpy(buffer, ((struct Unk_0060ff90 *)Unk_0060ff90(index, 0))->name);
      i32 i = 11;
      while (i >= 0 && buffer[i] == ' ') {
        buffer[i] = '\0';
        --i;
      }
      if (i < 0)
        NuStrCpy(buffer, "?");
      return buffer;
    }
  }
  if (use_file_name && buffer != NULL) {
    if (((CHARACTERDATA_s *)CDataList)[model].name_id < 0 ||
        ((CHARACTERDATA_s *)CDataList)[model].name_id >=
            Text_GetMaxOverallStrings() ||
        TTab[((CHARACTERDATA_s *)CDataList)[model].name_id] == NULL ||
        (g_unk00a9581c != NULL &&
         ((CHARACTERDATA_s *)CDataList)[model].name_id == *g_unk00a9581c)) {
      NuStrCpy(buffer, ((CHARACTERDATA_s *)CDataList)[model].file);
      return buffer;
    }
  }
  if (((CHARACTERDATA_s *)CDataList)[model].name_id < 0 ||
      ((CHARACTERDATA_s *)CDataList)[model].name_id >=
          Text_GetMaxOverallStrings() ||
      TTab[((CHARACTERDATA_s *)CDataList)[model].name_id] == NULL)
    return txt_UNKNOWN;
  i32 name_id = ((CHARACTERDATA_s *)CDataList)[model].name_id;
  if (object != NULL && buffer != NULL && object->p1144 != NULL &&
      object->p1144->flags14 != 0 && object->p1144->p10 != NULL &&
      *object->p1144->p10 > 0 && TTab[*object->p1144->p10] != NULL) {
    NuStrCpy(buffer, TTab[name_id]);
    NuStrCat(buffer, " (");
    NuStrCat(buffer, TTab[*object->p1144->p10]);
    NuStrCat(buffer, ")");
    return buffer;
  }
  return TTab[name_id];
}
