// The game side of the AI (saga legogame/gameai.cpp): the one-at-once attack
// limiter and dynamic creature spawning. Its own file: with these bodies
// visible, cl inlines the setters and changes the callers in the AI actions,
// unlike the original.

#include "../gameapi/ai/ai_types.h"
#include "../gameapi/ai/aisys_alloc.h"
#include "../gameapi/ai/aisys_unk.h"
#include "../gameapi/area_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/gamemsg_unk.h"
#include "../gameapi/gameobject_unk.h"
#include "../gameapi/gizmo_unk.h"
#include "../gameapi/gizmoblowup_unk.h"
#include "../gameapi/gizobstacle_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/gamelib/socksys_unk.h"
#include "../nu2api/nucore/nulist.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_fn_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "batman_types.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

// GLOBAL: LEGOBATMAN 0x0093af78
static i32 AtOnce_maxAttackers = 1;
// GLOBAL: LEGOBATMAN 0x0093af7c
static i32 AtOnce_attackersPerRow = 32;
// GLOBAL: LEGOBATMAN 0x0093af80
f32 g_unk0093af80 = 0.75f;
// GLOBAL: LEGOBATMAN 0x0093af84
f32 g_unk0093af84 = 0.75f;

extern GameObject_s *Player[8];

struct UnkPlayerSlotView {
  u8 pad0[0x1416];
  u8 flags1416; // 0x1416
  u8 pad1417[0x15c8 - 0x1417];
  u8 player_index; // 0x15c8
};
struct UnkTargetView {
  u8 pad0[0x24c];
  u8 b24c; // 0x24c
};

struct Unk448a10Obj;
struct Unk448a10Api {
  Unk448a10Obj *owner; // 0x0
};
struct Unk448a10Obj {
  char pad0[0x80];
  nuvec_s collision_position; // 0x80
  char pad8c[0x1fc - 0x8c];
  u32 flags_1fc; // 0x1fc
  char pad200[0x374 - 0x200];
  Unk448a10Api *opponent; // 0x374
  char pad378[0x1414 - 0x378];
  u8 pad1414[2];
  u8 flags_1416; // 0x1416 bit 0 = use one-at-once
  char pad1417[0x15c8 - 0x1417];
  u8 slot;
  char pad15c9[0x1648 - 0x15c9];
};
struct Unk448a10Inner {
  char pad0[0x24c];
  i8 group;
};
struct Unk448a10Owner {
  char pad0[0x374];
  Unk448a10Inner *inner;
};
struct Unk448a10Ent {
  Unk448a10Obj *obj;
  f32 distance;
};
struct Unk448a10Row {
  Unk448a10Ent ents[17];
};
// GLOBAL: LEGOBATMAN 0x009c5b68
Unk448a10Row g_unk009c5b68[8];

// FUNCTION: LEGOBATMAN 0x004489b0
i32 oneAtOnce_CanAttack(GameObject_s *obj_, GameObject_s *target_) {
  UnkPlayerSlotView *obj = (UnkPlayerSlotView *)obj_;
  UnkTargetView *target = (UnkTargetView *)target_;
  if (obj == NULL) {
    return 0;
  }
  if ((obj->flags1416 & 1) == 0) {
    return 1;
  }
  if (target != NULL && target->b24c == 0xff) {
    return 1;
  }
  if (obj->player_index == 0xff) {
    return 0;
  }
  return (void *)Player[obj->player_index] == (void *)target;
}

// FUNCTION: LEGOBATMAN 0x00448a10
f32 oneAtOnce_GetHoldRange(GameObject_s *owner_) {
  Unk448a10Owner *owner = (Unk448a10Owner *)owner_;
  i32 n = 0;
  i32 row = 0;
  i32 group = owner->inner->group;
  if ((u32)group <= 8) {
    i32 j = 0;
    Unk448a10Obj *o = g_unk009c5b68[group].ents[0].obj;
    while (o != 0 && j < 17) {
      if ((void *)o == (void *)owner) {
        return (f32)row * g_unk0093af80 + g_unk0093af84;
      }
      if (o->slot == 0xff) {
        n++;
      }
      if (n >= AtOnce_attackersPerRow) {
        row++;
        n = 0;
      }
      j++;
      o = g_unk009c5b68[group].ents[j].obj;
    }
    return g_unk0093af84;
  }
  return 0.75f;
}

// from saga-pc legogame/gameai.cpp
// FUNCTION: LEGOBATMAN 0x00448af0
void oneAtOnce_SetNumAttackers(i32 attackers) {
  if (attackers < 0) {
    attackers = 0;
  }
  if (attackers > 4) {
    attackers = 4;
  }
  AtOnce_maxAttackers = attackers;
}

// from saga-pc legogame/gameai.cpp
// FUNCTION: LEGOBATMAN 0x00448b20
void oneAtOnce_SetAttackersPerRow(i32 attackers) {
  if (attackers < 0) {
    attackers = 0;
  }
  AtOnce_attackersPerRow = attackers;
}

// FUNCTION: LEGOBATMAN 0x00448b40
void UnkSetClampedF32(f32 x) {
  if (x < 0.0f) {
    x = 0.0f;
  }
  g_unk0093af80 = x;
}

// FUNCTION: LEGOBATMAN 0x00448b80
void UnkSetClampedF32B(f32 x) {
  if (x < 0.0f) {
    x = 0.0f;
  }
  g_unk0093af84 = x;
}

// FUNCTION: LEGOBATMAN 0x00448bc0
void oneAtOnce_MaintainArray(void) {
  Unk448a10Obj *previous_attackers[8][4];
  i32 attacker_count[8] = {0, 0, 0, 0};
  i32 previous_count[8] = {0, 0, 0, 0};
  Unk448a10Obj *object;
  i32 index;
  i32 player_index;
  i32 slot;
  i32 previous;
  i32 sort_slot;
  u8 old_player;
  f32 distance;

  for (index = 0; index < HIGHGAMEOBJECT; ++index) {
    object = &((Unk448a10Obj *)Obj)[index];
    if (object == NULL || (object->flags_1fc & 1) == 0 ||
        (object->flags_1fc & 0x1000) == 0 || object->opponent == NULL ||
        (object->flags_1416 & 1) == 0) {
      continue;
    }
    old_player = object->slot;
    if (old_player != 0xff) {
      previous_attackers[old_player][previous_count[old_player]++] = object;
    }
    object->slot = 0xff;
    for (player_index = 0; player_index < 8; ++player_index) {
      if (Player[player_index] != NULL &&
          object->opponent->owner == (Unk448a10Obj *)Player[player_index]) {
        slot = attacker_count[player_index];
        g_unk009c5b68[player_index].ents[slot].obj = object;
        g_unk009c5b68[player_index].ents[slot].distance = NuVecDistSqr(
            &((Unk448a10Obj *)Player[player_index])->collision_position,
            &object->collision_position, NULL);
        ++attacker_count[player_index];
        break;
      }
    }
  }
  for (player_index = 0; player_index < 8; ++player_index) {
    g_unk009c5b68[player_index].ents[attacker_count[player_index]].obj = NULL;
    g_unk009c5b68[player_index].ents[attacker_count[player_index]].distance =
        1e9f;
  }
  for (player_index = 0; player_index < 8; ++player_index) {
    if (Player[player_index] == NULL) {
      continue;
    }
    for (slot = 0; g_unk009c5b68[player_index].ents[slot].obj != NULL; ++slot) {
      for (previous = 0; previous < 4; ++previous) {
        if (previous_attackers[player_index][previous] ==
            g_unk009c5b68[player_index].ents[slot].obj) {
          g_unk009c5b68[player_index].ents[slot].distance =
              (f32)((f64)g_unk009c5b68[player_index].ents[slot].distance *
                    0.75);
        }
      }
      for (sort_slot = 0; sort_slot < attacker_count[player_index] - slot;
           ++sort_slot) {
        if (g_unk009c5b68[player_index].ents[sort_slot].distance >
            g_unk009c5b68[player_index].ents[sort_slot + 1].distance) {
          distance = g_unk009c5b68[player_index].ents[sort_slot].distance;
          object = g_unk009c5b68[player_index].ents[sort_slot].obj;
          g_unk009c5b68[player_index].ents[sort_slot].obj =
              g_unk009c5b68[player_index].ents[sort_slot + 1].obj;
          g_unk009c5b68[player_index].ents[sort_slot].distance =
              g_unk009c5b68[player_index].ents[sort_slot + 1].distance;
          g_unk009c5b68[player_index].ents[sort_slot + 1].obj = object;
          g_unk009c5b68[player_index].ents[sort_slot + 1].distance = distance;
        }
      }
    }
    for (slot = 0; slot < AtOnce_maxAttackers &&
                   g_unk009c5b68[player_index].ents[slot].obj != NULL;
         ++slot) {
      g_unk009c5b68[player_index].ents[slot].obj->slot = (u8)player_index;
    }
  }
}

struct APICHARSYS_s;
extern APICHARSYS_s *apicharsys;
void ResetPlayerMoves(GameObject_s *object_);
extern nuvec_s v000;

// ---- AddDynamicCreature (0x448f80): local views, offsets from the disassembly
// ----
struct DynPathInfo {
  void *path;       // 0x00
  void *connection; // 0x04
  u8 direction;     // 0x08
  u8 pad9[0x1c - 9];
};
struct DynRow {
  DynPathInfo path_info; // 0x00
  NUVEC position;        // 0x1c
  i32 rotation;          // 0x28
  void *next_connection; // 0x2c
  u8 pad30;              // 0x30
  u8 is_alive;           // 0x31
  u8 pad32[2];
  u32 flags; // 0x34
};
struct DynGroup {
  u8 pad0[8];
  u8 count_across; // 0x08
  u8 pad9[0x4c - 9];
  u32 member_is_alive; // 0x4c
  u8 pad50[4];
  DynRow rows[1]; // 0x54, stride 0x38
};
struct DynSplinePos {
  void *spline; // 0x00
  u8 pad4[2];
  i8 looping; // 0x06
  u8 pad7[0x1c - 7];
  f32 along;    // 0x1c
  NUVEC offset; // 0x20
  u8 pad2c[0x4c - 0x2c];
};
struct DynCharGame {
  u8 pad0[0xf8];
  f32 view_distance;   // 0xf8
  f32 hear_distance;   // 0xfc
  f32 max_view_height; // 0x100
  f32 min_view_height; // 0x104
};
struct DynCharData {
  u8 pad0[4];
  u32 model_flags; // 0x04
  u8 pad8[0x24 - 8];
  DynCharGame *game_character; // 0x24
  u8 pad28[0x48 - 0x28];
};
struct DynCharSys {
  u8 pad0[0x1c];
  i16 *playermodelids;    // 0x1c
  DynCharData *char_data; // 0x20
};
struct DynW130 {
  u8 pad0[0x7c];
  u32 flags7c; // 0x7c
};
struct DynWorld {
  u8 pad0[0x130];
  DynW130 *p130; // 0x130
  u8 pad134[0x140 - 0x134];
  struct nugscn_s *current_gscn; // 0x140
  u8 pad144[0x29cc - 0x144];
  SOCKSYS_s *sock_sys; // 0x29cc
  u8 pad29d0[0x2af4 - 0x29d0];
  void *rtl_set; // 0x2af4
  u8 pad2af8[0x2bf8 - 0x2af8];
  void *ai_sys; // 0x2bf8
};
struct DynP54Game {
  u8 pad0[0x226];
  u8 hitpoints;        // 0x226
  u8 shield_hitpoints; // 0x227
};
struct DynP54 {
  u8 pad0[0x24];
  DynP54Game *game_character; // 0x24
};
struct DynCreature {
  u8 pad0[0x54];
  DynP54 *p54;               // 0x54
  u16 facing_angle;          // 0x58
  u16 movement_facing_angle; // 0x5a
  NUVEC position;            // 0x5c
  NUVEC velocity;            // 0x68
  u8 pad74[0xc];
  NUVEC collision_position; // 0x80
  NUVEC start_position;     // 0x8c
  NUVEC initial_position;   // 0x98
  u8 pada4[0x110];
  NUVEC ai_update_position; // 0x1b4
  u8 pad1c0[0x38];
  u32 flags_1f8; // 0x1f8
  u32 flags_1fc; // 0x1fc
  u8 pad200[0x18];
  f32 previous_floor_height; // 0x218
  u8 pad21c[0x14];
  f32 view_distance;   // 0x230
  f32 hear_distance;   // 0x234
  f32 max_view_height; // 0x238
  f32 min_view_height; // 0x23c
  u8 pad240[0x4];
  u16 pitch_angle;    // 0x244
  u16 movement_angle; // 0x246
  u8 pad248[0x5];
  i8 ground_flags; // 0x24d
  u8 pad24e[0x6];
  u8 model_draw_result; // 0x254
  u8 effect_flags;      // 0x255
  u8 pad256[0x1];
  u8 dead;               // 0x257
  u8 origin_joint_ready; // 0x258
  u8 pad259[0x17];
  u64 awareness; // 0x270
  u8 pad278[0x18];
  u8 ai_packet; // 0x290
  u8 pad291[0xb3];
  u8 creature_set; // 0x344
  u8 pad345[0x1f];
  void *nearest_opponent; // 0x364
  u8 pad368[0x4];
  void *pending_nearest_opponent; // 0x36c
  f32 pending_nearest_metric;     // 0x370
  void *opponent;                 // 0x374
  u8 pad378[0x4];
  void *pending_opponent;      // 0x37c
  f32 pending_opponent_metric; // 0x380
  u8 pad384[0x30];
  i16 inside_path_node; // 0x3b4
  u8 pad3b6[0x16];
  u8 current_route; // 0x3cc
  u8 next_route;    // 0x3cd
  u8 pad3ce[0x6];
  DynGroup *group;       // 0x3d4
  u8 group_member_index; // 0x3d8
  u8 group_column;       // 0x3d9
  u8 group_row;          // 0x3da
  u8 pad3db[0xd];
  DynPathInfo path_info; // 0x3e8
  u8 pad404[0x1c];
  f32 antinode_timer; // 0x420
  u8 pad424[0x5c];
  u32 ai_flags; // 0x480
  u8 pad484[0xac];
  u8 lighting_packet; // 0x530
  u8 pad531[0x33f];
  SOCKPOSITION_s sock_position; // 0x870
  u8 pad8a8[0x133];
  u8 character_context; // 0x9db
  u8 pad9dc[0x18];
  SOCKROT_s sock_angles; // 0x9f4
  u8 pad9f8[0x734];
  u8 *pad112c; // 0x112c
  u8 pad1130[0x168];
  i32 dynamic_light_id; // 0x1298
  u8 pad129c[0x85];
  u8 shield_hitpoints;     // 0x1321
  u8 vehicle_secondary_hp; // 0x1322
  u8 pad1323[0x59];
  DynSplinePos spline_pos; // 0x137c
  u64 seen_opponents;      // 0x13c8
  u8 pad13d0[0x8];
  void *alert_target; // 0x13d8
  f32 alert_timer;    // 0x13dc
  u8 pad13e0[0x4];
  f32 timer_ecc; // 0x13e4
  u8 pad13e8[0x24];
  u32 portal_flags; // 0x140c
  u32 flags_ef0;    // 0x1410
  u8 pad1414[0x50];
  NUVEC facing_direction; // 0x1464
  u8 pad1470[0xbc];
  f32 collision_scale; // 0x152c
  u8 pad1530[0x50];
  u32 flags_1044; // 0x1580
  u8 pad1584[0x3d];
  u8 use_model_origin; // 0x15c1
  u8 pad15c2[0x4];
  u8 max_hitpoints; // 0x15c6
  u8 current_hp;    // 0x15c7
  u8 pad15c8[0x40];
  NUVEC last_safe_position; // 0x1608
};

// GLOBAL: LEGOBATMAN 0x009364a4
extern i16 id_DRAGBOMBGROUND;
// GLOBAL: LEGOBATMAN 0x009364a8
extern i16 id_DRAGBOMBAIR;
// GLOBAL: LEGOBATMAN 0x009364ac
extern i16 id_DRAGBOMBWATER;
// GLOBAL: LEGOBATMAN 0x00ab3790
extern nuvec_s plr_lastpos;

// GLOBAL: LEGOBATMAN 0x00963654
extern i32 Door_NextSock;
extern "C++" i32 Arcade_GetMode(u32 *flags);
// GLOBAL: LEGOBATMAN 0x009cac1c
extern i32 g_unk009cac1c;
// GLOBAL: LEGOBATMAN 0x009364b0
extern i16 id_DRAGBOMBBONUS;
// GLOBAL: LEGOBATMAN 0x009364b4
extern i16 id_DRAGBOMBBONUS2;
// GLOBAL: LEGOBATMAN 0x009693f0
extern i32 complexsockposition_forcesock;
// GLOBAL: LEGOBATMAN 0x009c5a58
extern i32 g_unk009c5a58;
extern u8 aicreature_sets_alive[16];

extern "C++" GameObject_s *FUN_0042d1c0(u32 idx, void *arg);
void InitPlayerAI(GameObject_s *object_);
extern "C++" void FUN_005f52c0(GameObject_s *obj, i32 current);
extern "C++" void InitSurfaceInfo(GameObject_s *obj);
i32 SetObjOnSurface(GameObject_s *o_, i32 mode);
extern "C++" void FUN_004b8eb0(GameObject_s *obj);
void FUN_004d9290(GameObject_s *o_);
extern "C++" int rtlDynamicAlloc(void);
extern "C++" i32 rtlDynamicSetType(i32 id, i32 type);
extern "C++" i32 rtlDynamicEnable(i32 id, i32 enabled);
extern "C++" void AISysCharacterSetPath(AIPACKET_s *packet, AIPATH_s *path);
void AISysGetCharacterPathPos(AISYS_s *system, GameObject_s *obj,
                              AIPACKET_s *packet, i32 checks, i32 ground);
extern "C++" void FUN_0063e260(void *c, void *b, void *a);
extern "C++" void NuVecSinCosScale(f32 *out, f32 scale, i32 angle);
extern "C++" void ResetRumble(struct RUMBLE_PACKET_RESOURCE *packet);
extern "C++" void AISysCharacterSetPathCnx(AIPACKET_s *packet, NUVEC *position,
                                           AIPATHCNX_s *connection,
                                           i32 direction);
extern "C++" void InitSplinePosition(struct SPLINEPOS_s *position,
                                     struct nugspline_s *spline, f32 distance,
                                     i32 looping);
extern "C++" void PointAlongSpline(struct nugspline_s *spline, f32 along,
                                   NUVEC *position, u16 *angle, u16 *pitch,
                                   i32 looping);
void AIScriptProcessorInit(AISYS_s *system, AIPACKET_s *packet,
                           AISCRIPTPROCESS_s *processor, AICREATURE_s *creature,
                           char *script_name, char *start_state_name,
                           i32 can_use_default, AISCRIPT *script,
                           AISTATE *start_state);
extern "C++" void GetTopBot(GameObject_s *object);
extern "C++" void GameObjectDimensions(GameObject_s *object);
extern "C++" void GameObjectOrigin(GameObject_s *object);
extern "C++" void PortalGameObject(GameObject_s *object, i32 enabled,
                                   i32 update_room, i16 room,
                                   struct nugscn_s *scene);
extern "C++" void AddToAIGroup(AIGROUP_s *group, APIOBJECT_s *object);
extern "C++" struct PLAYERITEM_s *
PlayerItems_AddItem(GameObject_s *obj, struct PLAYERITEMTYPE_s *type,
                    struct GIZMOBLOWUP_s *blowup, i32 held, i32 current,
                    i32 def, f32 f);

// FUNCTION: LEGOBATMAN 0x00448f80
GameObject_s *AddDynamicCreature(i32 model, NUVEC *position, i32 angle,
                                 char *script_name, AIPATHINFO_s *path_info_,
                                 DynGroup *group, i32 set_on_surface,
                                 struct nugspline_s *spline,
                                 NUVEC *spline_offset, i32 spline_mode,
                                 i32 creature_set,
                                 struct PLAYERITEMTYPE_s *item) {
  DynPathInfo *path_info = (DynPathInfo *)path_info_;
  GameObject_s *obj;
  DynCreature *object;
  NUVEC point;
  NUVEC offset;
  u16 yaw;
  i32 pitch;
  DynRow *row;
  u32 column;
  if (position == NULL && spline == NULL) {
    return NULL;
  }
  if (g_unk009cac1c != 0 &&
      (model != id_DRAGBOMBGROUND || model != id_DRAGBOMBAIR ||
       model != id_DRAGBOMBWATER || model != id_DRAGBOMBBONUS ||
       model != id_DRAGBOMBBONUS2)) {
    return NULL;
  }
  if (Arcade_GetMode(NULL) == 0 || (u32)model > 0x147 ||
      ((DynCharSys *)apicharsys)->playermodelids[model] == -1) {
    return NULL;
  }
  obj = FUN_0042d1c0(model, NULL);
  object = (DynCreature *)obj;
  if (object != NULL) {
    object->flags_1f8 |= 0x400;
    if (((DynWorld *)WORLD)->p130 != NULL &&
        (((DynWorld *)WORLD)->p130->flags7c & 0x8000) != 0) {
      if ((((DynCharSys *)apicharsys)->char_data[model].model_flags & 0x200) !=
          0) {
        object->flags_1f8 |= 4;
      } else if ((((DynCharSys *)apicharsys)->char_data[model].model_flags &
                  4) == 0) {
        object->flags_1f8 |= 1;
      }
    } else {
      if ((((DynCharSys *)apicharsys)->char_data[model].model_flags & 0x200) !=
          0) {
        object->flags_1f8 |= 4;
      } else if ((((DynCharSys *)apicharsys)->char_data[model].model_flags &
                  4) != 0) {
        object->flags_1f8 |= 1;
      }
    }
    object->flags_1044 |= 1;
    if ((((DynCharSys *)apicharsys)->char_data[model].model_flags & 0x1000) !=
        0) {
      object->flags_1044 |= 4;
    }
    object->view_distance = ((DynCharSys *)apicharsys)
                                ->char_data[model]
                                .game_character->view_distance;
    object->hear_distance = ((DynCharSys *)apicharsys)
                                ->char_data[model]
                                .game_character->hear_distance;
    object->max_view_height = ((DynCharSys *)apicharsys)
                                  ->char_data[model]
                                  .game_character->max_view_height;
    object->min_view_height = ((DynCharSys *)apicharsys)
                                  ->char_data[model]
                                  .game_character->min_view_height;
    object->ai_flags &= ~0x5000;
    object->portal_flags &= ~0x801f;
    object->nearest_opponent = NULL;
    object->antinode_timer = 0.0f;
    object->pending_nearest_opponent = NULL;
    object->pending_nearest_metric = 1000000000.0f;
    object->opponent = NULL;
    object->pending_opponent = NULL;
    object->pending_opponent_metric = 1000000000.0f;
    object->awareness = 0;
    object->seen_opponents = 0;
    object->alert_timer = 0.0f;
    object->timer_ecc = 0.0f;
    object->alert_target = NULL;
    InitPlayerAI((GameObject_s *)obj);
    if (item != NULL) {
      if (item != (struct PLAYERITEMTYPE_s *)-1) {
        PlayerItems_AddItem(obj, item, NULL, 1, 1, 1,
                            *(f32 *)((char *)item + 0x40));
      }
    } else {
      FUN_005f52c0(obj, 1);
    }
    if (spline != NULL) {
      InitSplinePosition((struct SPLINEPOS_s *)&object->spline_pos, spline,
                         0.0f, spline_mode);
      PointAlongSpline((struct nugspline_s *)object->spline_pos.spline,
                       object->spline_pos.along, &point, &yaw, (u16 *)&pitch,
                       object->spline_pos.looping);
      object->movement_angle = object->facing_angle =
          object->movement_facing_angle = yaw;
      object->pitch_angle = (u16)-pitch;
      if (spline_offset != NULL) {
        object->spline_pos.offset = *spline_offset;
        if (object->spline_pos.offset.x != 0.0f ||
            object->spline_pos.offset.y != 0.0f ||
            object->spline_pos.offset.z != 0.0f) {
          NuVecRotateX(&offset, &object->spline_pos.offset,
                       object->pitch_angle);
          NuVecRotateY(&offset, &offset, object->movement_angle);
          NuVecAdd(&point, &point, &offset);
        }
      }
      object->position = point;
    } else {
      object->position = *position;
      object->movement_facing_angle = object->facing_angle =
          object->movement_angle = (u16)angle;
      if (group != NULL) {
        AddToAIGroup((AIGROUP_s *)group, (APIOBJECT_s *)object);
        offset.x =
            ((object->group_column + 1) / 2) * *(f32 *)((char *)group + 0x138);
        if ((object->group_column & 1) != 0) {
          offset.x = -offset.x;
        }
        offset.y = 0.0f;
        offset.z = -*(f32 *)((char *)group + 0x13c) * object->group_row;
        NuVecRotateY(&offset, &offset, angle);
        NuVecAdd(&object->position, &object->position, &offset);
      }
    }
    ResetPlayerMoves((GameObject_s *)object);
    object->collision_position = object->position;
    object->initial_position = object->collision_position;
    plr_lastpos = object->collision_position;
    object->start_position = object->collision_position;
    object->velocity = v000;
    GetTopBot(obj);
    GameObjectDimensions(obj);
    ResetRumble((struct RUMBLE_PACKET_RESOURCE *)(object->pad112c + 0x40));
    FUN_0063e260(&object->position, &object->lighting_packet,
                 ((DynWorld *)WORLD)->rtl_set);
    object->sock_position.sock_index = -1;
    object->sock_position.segment = -1;
    if (((DynWorld *)WORLD)->sock_sys != NULL) {
      if (Door_NextSock != -1 &&
          ((DynWorld *)WORLD)->sock_sys->socks[Door_NextSock].valid != 0) {
        complexsockposition_forcesock = Door_NextSock;
      }
      ComplexSockPosition(((DynWorld *)WORLD)->sock_sys, &object->position,
                          object->sock_position.sock_index,
                          object->sock_position.segment,
                          &object->sock_position);
      ComplexSockAngles(&object->sock_angles);
    }
    NuVecSinCosScale(&object->facing_direction.x, 1.0f, object->movement_angle);
    object->flags_ef0 &= ~0x400000;
    object->model_draw_result = 1;
    object->use_model_origin = 0;
    object->origin_joint_ready = 0;
    if (spline == NULL) {
      InitSurfaceInfo(obj);
      if (set_on_surface != 0) {
        SetObjOnSurface((GameObject_s *)obj, 0);
      }
    }
    PortalGameObject(obj, 1, 1, -1, ((DynWorld *)WORLD)->current_gscn);
    if (g_unk009c5a58 != 0) {
      object->current_hp = object->max_hitpoints =
          object->p54->game_character->hitpoints;
      object->shield_hitpoints = object->p54->game_character->shield_hitpoints;
      object->vehicle_secondary_hp = 4;
    }
    object->flags_1fc &= ~4;
    object->collision_scale = 1.0f;
    object->dead = 0;
    object->character_context = 0xff;
    object->effect_flags = 0;
    object->flags_1f8 |= 0x100;
    object->flags_1f8 ^= 0x100;
    memset(&object->path_info, 0, sizeof(object->path_info));
    object->inside_path_node = -1;
    object->current_route = 0xff;
    object->next_route = 0;
    if (spline == NULL) {
      if (path_info != NULL) {
        AISysCharacterSetPath((AIPACKET_s *)&object->ai_packet,
                              (AIPATH_s *)path_info->path);
        AISysCharacterSetPathCnx(
            (AIPACKET_s *)&object->ai_packet, &object->position,
            (AIPATHCNX_s *)path_info->connection, path_info->direction);
      }
      if (object->path_info.connection == NULL) {
        AISysGetCharacterPathPos(
            (AISYS_s *)((DynWorld *)WORLD)->ai_sys, (GameObject_s *)object,
            (AIPACKET_s *)&object->ai_packet, 0xff, object->ground_flags);
      }
    }
    AIScriptProcessorInit((AISYS_s *)(((DynWorld *)WORLD)->ai_sys),
                          (AIPACKET_s *)&object->ai_packet,
                          (AISCRIPTPROCESS_s *)&object->ai_packet, 0,
                          (char *)((int)script_name), 0, 1, NULL, NULL);
    object->previous_floor_height = 2000000.0f;
    if (object->group != NULL) {
      object->group->member_is_alive |=
          (u32)((u64)1 << object->group_member_index);
      row = &object->group->rows[object->group_row];
      column = object->group_member_index -
               object->group_row * object->group->count_across;
      row->is_alive |= (u8)((u64)1 << column);
      if (object->group_column == 0) {
        row->position = object->position;
        row->path_info = object->path_info;
        row->rotation = object->movement_angle;
        row->next_connection = NULL;
        row->flags &= ~2;
      }
    }
    FUN_004b8eb0(obj);
    FUN_004d9290((GameObject_s *)obj);
    GameObjectOrigin(obj);
    object->last_safe_position = object->ai_update_position = object->position;
    if ((u32)(creature_set - 1) <= 15) {
      object->creature_set = (u8)creature_set;
      ++aicreature_sets_alive[creature_set - 1];
    }
    object->dynamic_light_id = rtlDynamicAlloc();
    if (object->dynamic_light_id != -1) {
      rtlDynamicSetType(object->dynamic_light_id, 2);
      rtlDynamicEnable(object->dynamic_light_id, 0);
    }
  }
  return obj;
}
