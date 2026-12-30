// batman/, file unknown: player activation (0x0043d430); saga keeps these in
// legoapi/characters/core/players.cpp.

#include "../gameapi/ai/aisys_unk.h"
#include "../gameapi/ai/aitriggerset_unk.h"
#include "../gameapi/area_unk.h"
#include "../gameapi/cheats_unk.h"
#include "../gameapi/customiser_settings_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamemsg_unk.h"
#include "../gameapi/gameobject_unk.h"
#include "../gameapi/gizmo_unk.h"
#include "../gameapi/timer_unk.h"
#include "../gameapi/unk5f1330mid_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "adaptivedifficulty_unk.h"
#include "batman_types.h"
#include "framecounters_unk.h"
#include "torpedopacket_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
// KillParts view of the object tree (offsets from the disassembly).
#include "../gameapi/apichar_unk.h"
#include "../gameapi/bolt_unk.h"
#include "../gameapi/explosion_unk.h"
#include "../gameapi/fadesys_unk.h"
#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/gamecharacterdata_unk.h"
#include "../gameapi/gamepads_unk.h"
#include "../nu2api/gamelib/socksys_unk.h"
#include "../nu2api/numath/numtx.h"
#include "players_unk.h"
#include <stdlib.h>

typedef struct vufnt_s VUFNT;

// GLOBAL: LEGOBATMAN 0x0093ae58
i32 g_unk0093ae58 = 1;
// GLOBAL: LEGOBATMAN 0x0093ae60
f32 g_unk0093ae60 = 0.7f;
// GLOBAL: LEGOBATMAN 0x0093ae64
i32 g_unk0093ae64 = 1;
// GLOBAL: LEGOBATMAN 0x0093ae68
static i32 g_unk0093ae68 = 200000;
// GLOBAL: LEGOBATMAN 0x0093ae6c
i32 g_unk0093ae6c = 3;
// GLOBAL: LEGOBATMAN 0x0093ae70
f32 g_unk0093ae70 = 3.0f;
// GLOBAL: LEGOBATMAN 0x0093af4c
f32 g_unk0093af4c = 0.1f;
// GLOBAL: LEGOBATMAN 0x0093af50
f32 g_unk0093af50[4] = {0.0f, 0.0f, -0.05f};
// GLOBAL: LEGOBATMAN 0x0093af60
u8 g_unk0093af60[3] = {6, 8, 7};
// GLOBAL: LEGOBATMAN 0x0093af74
f32 g_unk0093af74 = 1.0f;
// GLOBAL: LEGOBATMAN 0x009606c8
HeartSlot_004ddc80 g_unk009606c8 = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1};
// GLOBAL: LEGOBATMAN 0x009606e0
HeartSlot_004ddc80 g_unk009606e0 = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1};
// GLOBAL: LEGOBATMAN 0x009606f8
HeartSlot_004ddc80 g_unk009606f8 = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1};
// GLOBAL: LEGOBATMAN 0x00ab3708
extern f32 g_unk00ab3708;
// GLOBAL: LEGOBATMAN 0x00ab370c
extern f32 g_unk00ab370c;
// GLOBAL: LEGOBATMAN 0x00ab3790
extern nuvec_s plr_lastpos;
struct GameObject_s;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];
// GLOBAL: LEGOBATMAN 0x00ab3980
extern GameObject_s *player;

// TCS layout, from saga-pc nu2api/numath/nuang.h
typedef i32 NUANG;

f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                 f32 end_frame, i32 subtract_blend_out);

// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;

void Player_ClearContext(GameObject_s *obj, i32 a);
void Player_ResetContexts(GameObject_s *obj);
void NewBuzz(nupad_s *pad, f32 duration, i32 mode);

// FUNCTION: LEGOBATMAN 0x0043d430
i32 DeactivatePlayer(GameObject_s *obj, f32 time, GameObject_s *by) {
  f32 saved;
  AISCRIPTPROCESS_s *process;
  if (obj->character_context != 0x17 || obj->context_timer < time) {
    saved = obj->f11cc;
    Player_ClearContext(obj, 1);
    if (obj->character_context != 0x3e) {
      Player_ResetContexts(obj);
      obj->f11cc = saved;
      process = (AISCRIPTPROCESS_s *)obj->process290;
      obj->character_context = 0x17;
      if (AIScriptSetBaseScriptStateByName(process, "BeenDeactivated"))
        AIScriptProcess(WORLD->aisys, obj, (AIPACKET_s *)process, process,
                        FRAMETIME);
      if (obj->p50->animations[0x81] &&
          !(obj->p50->animation_configs[0x81]->flags & 2))
        obj->context_animation = 0x81;
      else if (obj->p50->animations[0x41])
        obj->context_animation = 0x41;
      else
        obj->context_animation = obj->idle_anim;
      obj->context_timer = time;
      obj->context_duration = 0.0f;
      obj->action_movement_state = 0;
      obj->f988 = 0.0f;
      NewBuzz(obj->p112c->pad, 0.1f, 0);
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0043d5b0
void FUN_0043d5b0(GameObject_s *p) {
  p->character_context = -1;
  if (p->p50->animations[0x80] != 0) {
    p->character_context = 0x41;
    p->context_animation = 0x80;
    p->context_timer = AnimDuration(p->character_id, 0x80, 0.0f, 0.0f, 1);
    p->context_duration = 0.0f;
  }
}

GameObject_s *Player_FindByID(i32 id);
// GLOBAL: LEGOBATMAN 0x0085cb20
extern const f32 ForcePushApproachInnerSquare = 0.1f * 0.1f;
// GLOBAL: LEGOBATMAN 0x0093af94
extern f32 DEFENDTIME;

// from saga-pc legogame/game_obj.cpp
// FUNCTION: LEGOBATMAN 0x0043d630
void FindPlayerAndSetWeapon(i32 id, i32 weapon) {
  GameObject_s *object = (GameObject_s *)Player_FindByID(id);
  if (object == NULL) {
    return;
  }
  object->weapon_animation = weapon;
  if (weapon != 0) {
    object->weapon_scale = 1.0f;
    if (!object->player_controlled) {
      object->f13e4 = DEFENDTIME;
    }
  } else {
    object->weapon_scale = 0.0f;
  }
}

struct Unk43d6a0Data {
  char pad0[0x24];
  GAMECHARACTERDATA_s *gc;
  char pad28[0x48 - 0x28];
};
struct Unk43d6a0Level {
  char pad0[0xd9];
  u8 blob_shadow_fade_near;
  u8 blob_shadow_fade_far;
};
struct Unk43d6a0Obj {
  char pad0[0x50];
  i16 *model;
  Unk43d6a0Data *data;
  char pad58[0x257 - 0x58];
  u8 dead;
  char pad258[0x1550 - 0x258];
  f32 distance;
  f32 shadow_opacity;
  char pad1558[0x1584 - 0x1558];
  u32 layers;
  u32 extra_layers;
  u32 hidden_layers;
  u8 lod;
};
u32 FUN_004269a0(u32 bits, struct Unk4269a0Obj *obj);

// from saga-pc legogame/game_obj.cpp
// FUNCTION: LEGOBATMAN 0x0043d6a0
void FUN_0043d6a0(Unk43d6a0Obj *object) {
  GAMECHARACTERDATA_s *data;
  u32 mask;

  if (GameTimer.update_count != 0 &&
      object->distance <
          ((Unk43d6a0Level *)WORLD->current_level)->blob_shadow_fade_far) {
    if (object->distance >
        ((Unk43d6a0Level *)WORLD->current_level)->blob_shadow_fade_near) {
      object->shadow_opacity =
          1.0f -
          (object->distance -
           ((Unk43d6a0Level *)WORLD->current_level)->blob_shadow_fade_near) /
              (((Unk43d6a0Level *)WORLD->current_level)->blob_shadow_fade_far -
               ((Unk43d6a0Level *)WORLD->current_level)->blob_shadow_fade_near);
    } else {
      object->shadow_opacity = 1.0f;
    }
  } else {
    object->shadow_opacity = 0.0f;
  }
  if (GameTimer.update_count > 0) {
    data = object->data->gc;
    if ((data->flags144 & 0x8000) == 0) {
      if (object->dead != 0 &&
          (mask = apicharsys->char_data[*object->model]
                      .game_character->layer_mask_dead) != 0) {
        object->lod = 4;
        object->layers = mask;
      } else if (object->distance > data->lowres_swapdist) {
        object->layers = data->layer_mask_low;
        object->lod = 3;
      } else if (object->distance > data->mediumres_swapdist) {
        object->layers = data->layer_mask_medium;
        object->lod = 2;
      } else {
        object->layers = data->layer_mask;
        object->lod = 1;
      }
      object->layers =
          (object->extra_layers | object->layers) & ~object->hidden_layers;
      object->layers =
          FUN_004269a0(object->layers, (struct Unk4269a0Obj *)object);
    }
  }
}

// from saga-pc legogame/game_obj.cpp
// FUNCTION: LEGOBATMAN 0x0043d880
void SetKillPartMom(NUVEC *momentum) {
  momentum->x = 0.0f;
  momentum->y = 1.0f;
  momentum->z = 0.0f;
  NuVecRotateZ(momentum, momentum, qrand());
  NuVecRotateX(momentum, momentum, qrand());
}

struct APIDEBRISSYS_s;
i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);

// FUNCTION: LEGOBATMAN 0x0043d8c0
static void FUN_0043d8c0(void *part) {
  nuvec_s *position = (nuvec_s *)((char *)part + 0x30);
  AddGameDebris(WORLD->debris_sys, 0x78, position);
}

// FUNCTION: LEGOBATMAN 0x0043d8f0
static void FUN_0043d8f0(void *part) {
  nuvec_s *position = (nuvec_s *)((char *)part + 0x30);
  AddGameDebris(WORLD->debris_sys, 0x78, position);
  AddGameDebris(WORLD->debris_sys, 0x79, position);
  AddGameDebris(WORLD->debris_sys, 0x7a, position);
}

// from saga-pc legogame/game_obj.cpp (TiePart_KillExplode)
// FUNCTION: LEGOBATMAN 0x0043d950
static void FUN_0043d950(void *part) {
  nuvec_s *position = (nuvec_s *)((char *)part + 0x30);
  AddGameDebris(WORLD->debris_sys, 0x71, position);
  AddGameDebris(WORLD->debris_sys, 0x72, position);
}

// FUNCTION: LEGOBATMAN 0x0043d9a0
static void FUN_0043d9a0(void *part) {
  nuvec_s *position = (nuvec_s *)((char *)part + 0x30);
  AddGameDebris(WORLD->debris_sys, 0x78, position);
}

struct Unk43eb20Stat {
  char pad0[0x12c];
  f32 thresh;
};
struct Unk43eb20Tgt {
  char pad0[0x54];
};
struct Unk43eb20Hold {
  char pad0[0x24];
  Unk43eb20Stat *stat;
};
struct Unk43eb20Tgt2 {
  char pad0[0x54];
  Unk43eb20Hold *hold;
};

void KillParts(GameObject_s *go, i32 animation, i32 excluded, i32 mode,
               f32 vertical_scale, i32 use_reset_velocity, u16 *angle, f32 amp);
struct Unk43eab0Obj {
  char pad0[0x1160];
  void *f1160;
};

struct Unk43d9d0Fx {
  char pad0[0x960];
  i32 f960;
};
struct Unk43d9d0P8 {
  char pad0[8];
  Unk43d9d0Fx *p8;
};
struct Unk43d9d0World {
  char pad0[0x138];
  Unk43d9d0P8 *p138;
};
struct Unk43d9d0Obj {
  f32 mtx[12];
  f32 px, py, pz;
  char pad3c[0x80 - 0x3c];
  f32 dx, dy, dz;
  char pad8c[0x140 - 0x8c];
  u16 f140;
};
extern f32 FRAMETIME;
extern WORLDINFO_s *WORLD;
void AddVariableShotDebrisEffectTimed1(i32 effect, NUVEC *position, i32 count,
                                       f32 time, i16 z_rotation, i16 y_rotation,
                                       NUMTX *particle_orientation);

// FUNCTION: LEGOBATMAN 0x0043d9d0
static void FUN_0043d9d0(Unk43d9d0Obj *o, f32 f) {
  f32 t[3];
  t[0] = o->dx * f + o->px;
  t[1] = o->dy * f + o->py;
  t[2] = o->dz * f + o->pz;
  NuMtxRotateZ((numtx_s *)o, o->f140);
  o->px = t[0];
  o->py = t[1];
  o->pz = t[2];
  AddVariableShotDebrisEffectTimed1(((Unk43d9d0World *)WORLD)->p138->p8->f960,
                                    (nuvec_s *)t, 10, FRAMETIME, 0, 0, 0);
}
void AddVariableShotDebrisEffectTimed3(i32 effect, NUVEC *position,
                                       NUVEC *momentum, i32 count, f32 time,
                                       NUMTX *emitter_orientation,
                                       NUMTX *particle_orientation);

// FUNCTION: LEGOBATMAN 0x0043da90
static void FUN_0043da90(Unk43d9d0Obj *o, f32 f) {
  f32 v[3];
  *(i32 *)((char *)o + 0x134) = g_unk0093ae68;
  o->f140 = (u16)((f32)g_unk0093ae68 * FRAMETIME);
  NuMtxPreTranslate((numtx_s *)o, (nuvec_s *)g_unk0093af50);
  FUN_0043d9d0(o, f);
  v[0] = o->dx * g_unk0093af4c;
  v[1] = o->dy * g_unk0093af4c;
  v[2] = o->dz * g_unk0093af4c;
  AddVariableShotDebrisEffectTimed3(((Unk43d9d0World *)WORLD)->p138->p8->f960,
                                    (nuvec_s *)&o->px, (nuvec_s *)v, 10,
                                    FRAMETIME, 0, 0);
}

// from saga-pc legogame/game_obj.cpp (TiePart_Move)
// FUNCTION: LEGOBATMAN 0x0043db90
static void FUN_0043db90(Unk43d9d0Obj *o, f32 f) {
  *(i32 *)((char *)o + 0x134) = -32768;
  o->f140 = (u16)(i32)(-32768.0 * FRAMETIME);
  FUN_0043d9d0(o, f);
}
struct KnPartParams {
  numtx_s *matrix;        // 0x00
  u32 pad04;              // 0x04
  nuvec_s *velocity;      // 0x08
  u32 pad0c[2];           // 0x0c
  f32 f14;                // 0x14
  f32 f18;                // 0x18
  f32 gravity;            // 0x1c
  f32 bounce;             // 0x20
  void *special;          // 0x24
  u32 pad28;              // 0x28
  u32 flags;              // 0x2c
  u32 pad30;              // 0x30
  void *move;             // 0x34
  u32 pad38;              // 0x38
  void (*impact)(void *); // 0x3c
  u32 pad40;              // 0x40
  void (*kill)(void *);   // 0x44
  u32 pad48[2];           // 0x48
  void (*stop)(void *);   // 0x50
  u32 pad54;              // 0x54
  void (*draw)(void *);   // 0x58
  u32 pad5c[(0x9c - 0x5c) / 4];
  f32 time_step;  // 0x9c
  u32 pada0;      // 0xa0
  void *lighting; // 0xa4
  u32 pada8[(0xb4 - 0xa8) / 4];
  f32 fade_time; // 0xb4
  u32 padb8[(0xd4 - 0xb8) / 4];
  u8 bd4; // 0xd4
  u8 padd5;
  u16 padd6;
};
struct KnRenderPart {
  u32 pad0;
  void **specials; // 0x04
  u32 pad8[3];
};
struct KnHierarchy {
  u32 pad0[0x168 / 4];
  i32 joint_count; // 0x168
  u32 pad16c[(0x194 - 0x16c) / 4];
  KnRenderPart *render_parts; // 0x194
};
struct KnMiniPiece {
  u32 special[3]; // 0x00
  numtx_s matrix; // 0x0c
  u32 pad4c[(0x68 - 0x4c) / 4];
};
struct KnMiniKit {
  u32 pad0;
  KnMiniPiece *pieces; // 0x04
  u8 count;            // 0x08
};

struct AddPartParams;
// GLOBAL: LEGOBATMAN 0x0095e070
extern AddPartParams Default_ADDPART;
// GLOBAL: LEGOBATMAN 0x00ad05d8
extern char ZeroRTL[0x2ec]; // an RTL_DATA of zeros
// GLOBAL: LEGOBATMAN 0x00ad1158
extern KnMiniKit **Char_MiniKit;
// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 VehicleArea;
// GLOBAL: LEGOBATMAN 0x009ca938
extern char *AREA_9ca938;
struct CableWorldInner;
// GLOBAL: LEGOBATMAN 0x009ca900
extern CableWorldInner *AREA_9ca900;

struct CHARACTERMODEL_s;
struct ANIMPACKET_s;
struct AddPartParams;
struct PART_s;
void EvalModelAnim(CHARACTERMODEL_s *model, ANIMPACKET_s *packet,
                   numtx_s *world_matrix, numtx_s *joint_matrices,
                   void ***dwa_output, nuvec_s *locator_positions,
                   numtx_s *locator_matrices, u32 layer_mask);
PART_s *AddPart(AddPartParams *params);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
struct nuhspecial_s;
static f32 NuSinApprox(i32 angle);
u64 Cheats_CheckFlags(u64 flags);
void PartStop_Flickerer(PART_s *part);
void PartImpact_Brick(PART_s *part);
i32 PartDraw_Flickerer(PART_s *part);
i32 NuSpecialExistsFn(nuhspecial_s *sp);
NUHSPECIAL *CharScene_FindHSpecial(struct WORLDINFO_s *world_, i32 id);
void AddPartDebris(partdebrissys_s *sys, i32 index, nuvec_s *position);
void FUN_005f83e0(struct KpObj *obj, i32 animation, i32 excluded, i32 mode,
                  f32 vertical_scale, i32 use_reset_velocity, u16 *angle,
                  f32 amp, u8 arg28);
void KillParts_VEHICLE(KnPartParams *params, i32 part, i32 mode,
                       GameObject_s *obj, i32 variant, u16 xrot, u16 yrot,
                       nuvec_s *velocity);
void FUN_00612960(GameObject_s *obj, i32 animation, i32 mode,
                  f32 vertical_scale);

extern nuvec_s v010;
extern nuvec_s v000;
void PlaySfx(char *name, nuvec_s *position);

// from saga-pc legogame/game_obj.cpp (KillParts_TIEFIGHTER)
// FUNCTION: LEGOBATMAN 0x0043dc00
void KillParts_VEHICLE(KnPartParams *params, i32 part, i32 mode,
                       GameObject_s *obj, i32 variant, u16 xrot, u16 yrot,
                       nuvec_s *velocity) {
  if (mode != 0) {
    params->flags = 0x10;
  } else {
    params->flags = 0x400;
  }
  if ((f64)obj->horizontal_velocity_magnitude /
              obj->p54->game_character->run_speed <=
          0.25 &&
      VehicleArea == 0) {
    params->flags = 0x90;
    params->stop = ((void (*)(void *))PartStop_Flickerer);
    params->draw = ((void (*)(void *))PartDraw_Flickerer);
    params->impact = ((void (*)(void *))PartImpact_Brick);
    params->gravity = -8.0f;
    params->velocity = velocity;
    AddPart((AddPartParams *)params);
    return;
  }
  switch (variant) {
  default:
    params->bounce = 0.5f;
    params->flags = 0x191;
    params->kill = FUN_0043d8c0;
    params->draw = ((void (*)(void *))PartDraw_Flickerer);
    params->impact = FUN_0043d9a0;
    params->velocity = velocity;
    break;
  case 0: {
    nuvec_s spin;
    params->flags = 0x111;
    spin.x = obj->velocity.x * 0.75;
    spin.y = obj->velocity.x * 0.75;
    spin.z = obj->velocity.z * 0.75;
    if (part == 5) {
      NuVecRotateX(&spin, &spin, -yrot);
      NuVecRotateY(&spin, &spin, -xrot);
      params->move = (void *)FUN_0043db90;
    } else {
      NuVecRotateX(&spin, &spin, yrot);
      NuVecRotateY(&spin, &spin, xrot);
      params->move = (void *)FUN_0043da90;
    }
    params->fade_time = 2.0f;
    params->kill = FUN_0043d8c0;
    params->impact = FUN_0043d9a0;
    params->velocity = &spin;
    PlaySfx("Tie_Spins", &obj->collision_position);
    break;
  }
  case 2:
    params->flags = 0x11;
    params->kill = FUN_0043d8f0;
    params->fade_time = FRAMETIME;
    params->velocity = &v000;
    break;
  case 3:
    params->flags = 0x11;
    params->kill = FUN_0043d950;
    params->fade_time = FRAMETIME;
    params->velocity = &v010;
    break;
  }
  AddPart((AddPartParams *)params);
}

// FUNCTION: LEGOBATMAN 0x0043de90
void KillParts(GameObject_s *go, i32 animation, i32 excluded, i32 mode,
               f32 vertical_scale, i32 use_reset_velocity, u16 *angle,
               f32 amp) {
  GameObject_s *obj = go;
  KnPartParams params;
  numtx_s matrix;
  numtx_s joints[64];
  nuvec_s momentum;
  i16 render_indices[32];
  u32 layers;
  i32 count;
  i32 k;
  i32 part_index;
  i32 variant = -1;
  u16 rot_a;
  u16 rot_b;
  if ((obj->p54->model_flags & 0x2000000) != 0 ||
      (obj->p54->game_character->flags13c & 0x8000) != 0) {
    return;
  }
  GameAudio_PlaySfx(0x72, &obj->collision_position, 0, 0);
  rot_a = (u16)(qrand() * (1.0f / 65535.0f) * 25486.0f - 12743.0f);
  rot_b = (u16)(qrand() * (1.0f / 65535.0f) * 16384.0f - 8192.0f);
  part_index = 0;
  if ((obj->p54->game_character->flags144 & 0x40000000) != 0) {
    layers = obj->u1584;
  } else {
    obj->b1590 = 4;
    layers = obj->p54->game_character->layer_mask_dead;
    layers = FUN_004269a0(layers, (struct Unk4269a0Obj *)obj);
  }
  if (animation != -1) {
    layers = 1u << animation;
  } else if (excluded != -1) {
    layers &= ~(1u << excluded);
  }
  EvalModelAnim((CHARACTERMODEL_s *)obj->p50, (ANIMPACKET_s *)obj->anim_packet,
                (numtx_s *)&obj->world, joints, 0, 0, 0, layers);
  if ((obj->p54->model_flags & 0x4000000) != 0) {
    KnMiniKit *kit = Char_MiniKit[obj->character_id];
    if (kit != 0) {
      for (k = 0; k < kit->count; k++) {
        void *part;
        if (NuSpecialExistsFn((nuhspecial_s *)&kit->pieces[k])) {
          matrix = kit->pieces[k].matrix;
          NuMtxMul(&matrix, &matrix, &obj->world);
          SetKillPartMom(&momentum);
          NuVecScale(&momentum, &momentum, 3.0f);
          momentum.y += 5.0;
          params = (*(KnPartParams *)&Default_ADDPART);
          momentum.x += obj->velocity.x * 0.75;
          momentum.y += obj->velocity.y * 0.75;
          momentum.z += obj->velocity.z * 0.75;
          params.matrix = &matrix;
          params.velocity = &momentum;
          params.f18 = params.f14 = 0.2f;
          params.gravity = -10.0f;
          params.special = &kit->pieces[k];
          if (Cheats_CheckFlags(1)) {
            params.lighting = &ZeroRTL;
          } else {
            params.lighting = (u32 *)&obj->lighting_packet;
          }
          params.time_step = FRAMETIME;
          params.flags = mode == 0 ? 0x480 : 0x90;
          params.bd4 = 1;
          params.stop = ((void (*)(void *))PartStop_Flickerer);
          params.draw = ((void (*)(void *))PartDraw_Flickerer);
          params.impact = ((void (*)(void *))PartImpact_Brick);
          part = AddPart((AddPartParams *)&params);
          if (part != 0) {
            *(f32 *)((char *)part + 0x100) =
                qrand() * (1.0f / 65535.0f) * 2.0f + 7.0f;
          }
        }
      }
    }
    return;
  }
  if (obj->hat != 0 ||
      NuSpecialExistsFn(
          (nuhspecial_s *)&obj->p54->game_character->icon_special)) {
    excluded = obj->p54->game_character->hat_layer;
  }
  FUN_005f83e0((struct KpObj *)obj, animation, excluded, mode, vertical_scale,
               use_reset_velocity, angle, amp, 1);
  if ((obj->p54->game_character->flags144 & 0x400) != 0 && VehicleArea != 0 &&
      (obj->p54->model_flags & 0x2000) != 0 &&
      obj->p54->game_character->hover_height > 0.0f) {
    void *special = CharScene_FindHSpecial(WORLD, obj->character_id);
    if (special != 0) {
      void *part;
      matrix = obj->world;
      SetKillPartMom(&momentum);
      NuVecScale(&momentum, &momentum, 4.0f);
      momentum.y += 6.0;
      params = (*(KnPartParams *)&Default_ADDPART);
      momentum.x += obj->velocity.x * 0.75;
      momentum.y += obj->velocity.y * 0.75;
      momentum.z += obj->velocity.z * 0.75;
      params.matrix = &matrix;
      params.velocity = &momentum;
      params.f14 = 0.8f;
      params.f18 = 0.4f;
      params.gravity = -10.0f;
      params.special = special;
      if (Cheats_CheckFlags(1)) {
        params.lighting = &ZeroRTL;
      } else {
        params.lighting = (u32 *)&obj->lighting_packet;
      }
      params.time_step = FRAMETIME;
      params.flags = mode == 0 ? 0x480 : 0x90;
      params.bd4 = 1;
      params.stop = ((void (*)(void *))PartStop_Flickerer);
      params.draw = ((void (*)(void *))PartDraw_Flickerer);
      params.impact = ((void (*)(void *))PartImpact_Brick);
      part = AddPart((AddPartParams *)&params);
      if (part != 0) {
        *(f32 *)((char *)part + 0x100) =
            qrand() * (1.0f / 65535.0f) * 2.0f + 3.0f;
      }
    }
  } else {
    if ((obj->p54->game_character->flags144 & 0x40000000) != 0) {
      layers = obj->u1584;
    } else {
      layers = obj->p54->game_character->layer_mask_dead;
      layers = FUN_004269a0(layers, (struct Unk4269a0Obj *)obj);
    }
    if (animation != -1) {
      layers = 1u << animation;
    } else if (excluded != -1) {
      layers &= ~(1u << excluded);
    }
    EvalModelAnim((CHARACTERMODEL_s *)obj->p50,
                  (ANIMPACKET_s *)obj->anim_packet, (numtx_s *)&obj->world,
                  joints, 0, 0, 0, layers);
    count = ((i32 (*)(CHARACTERMODEL_s *, i16 *,
                      u32))obj->p54->game_character->make_layer_list)(
        obj->p50, render_indices, layers);
    for (k = 0; k < count; k++) {
      i16 layer = render_indices[k];
      KnRenderPart *rp;
      i32 joint;
      if (layer == -1) {
        continue;
      }
      if (animation != -1 && layer != animation) {
        continue;
      }
      if (excluded != -1 && layer == excluded) {
        continue;
      }
      rp = &((KnHierarchy *)obj->p50->hierarchy)->render_parts[layer];
      if (rp->specials == 0) {
        continue;
      }
      for (joint = 0; joint < ((KnHierarchy *)obj->p50->hierarchy)->joint_count;
           joint++, part_index++) {
        if (rp->specials[joint] == 0) {
          continue;
        }
        momentum.x = 0.0f;
        momentum.y = 1.0f;
        momentum.z = 0.0f;
        NuVecRotateZ(&momentum, &momentum, qrand());
        NuVecRotateX(&momentum, &momentum, qrand());
        momentum.y += vertical_scale;
        if (animation != -1) {
          momentum.y += 1.0;
        }
        if ((obj->p54->model_flags & 0x2000) != 0) {
          momentum.x += obj->velocity.x * 0.75;
          momentum.y += obj->velocity.y * 0.75;
          momentum.z += obj->velocity.z * 0.75;
        } else if (use_reset_velocity != 0) {
          momentum.x += obj->reset_velocity.x * 0.75;
          momentum.y += obj->reset_velocity.y * 0.75;
          momentum.z += obj->reset_velocity.z * 0.75;
        } else if (angle != 0) {
          momentum.x += NuSinApprox(*angle) * 2.0f;
          momentum.z += NuCosApprox(*angle) * 2.0f;
        }
        NuMtxMul(&matrix, &joints[joint], &obj->world);
        params = (*(KnPartParams *)&Default_ADDPART);
        params.f18 = params.f14 = 0.1f;
        params.gravity = -5.0f;
        params.matrix = &matrix;
        params.velocity = &momentum;
      }
    }
  }
  if (VehicleArea != 0) {
    if (WORLD->area != (void *)AREA_9ca938 &&
        WORLD->area != (void *)AREA_9ca900) {
      if ((obj->flags140c & 0x10) != 0) {
        variant = 3;
      }
      if ((obj->flags140c & 8) != 0) {
        if (g_unk00960578 == -1 || (obj->character_context != g_unk00960578 &&
                                    (obj->flags1418 & 0x4000) == 0)) {
          variant = 2;
        }
      }
    } else if (WORLD->area == (void *)AREA_9ca938 ||
               WORLD->area == (void *)AREA_9ca900) {
      variant = qrand() / 21846;
    }
    if (variant >= 0) {
      KillParts_VEHICLE(&params, part_index, mode, obj, variant, rot_a, rot_b,
                        &momentum);
    }
  }
  if (obj->p54->game_character->movement_type == 0) {
    FUN_00612960(obj, animation, mode, vertical_scale);
  }
  if (g_unk00960578 != -1 && (obj->character_context == g_unk00960578 ||
                              (obj->flags1418 & 0x4000) != 0)) {
    AddPartDebris((partdebrissys_s *)(*(void **)((char *)WORLD + 0x13c)), 3,
                  &obj->collision_position);
  }
}

// FUNCTION: LEGOBATMAN 0x0043eab0
void FUN_0043eab0(Unk43eab0Obj *o, int a, f32 f) {
  KillParts((GameObject_s *)o, -1, -1, a, f, 0, 0, 0.0f);
  if (o->f1160)
    KillParts((GameObject_s *)o->f1160, -1, -1, a, f, 0, 0, 0.0f);
}

// FUNCTION: LEGOBATMAN 0x0043eb20
i32 FUN_0043eb20(u32 flags, GameObject_s *o, Unk43eb20Tgt2 *t) {
  if (t && (flags & 0x40) && (u8)o->b24c == 0xff &&
      (o->flags140c & 0x80000000) == 0) {
    char c = o->character_context;
    if (c != 0x74 && c != 0x30) {
      if (g_unk00960578 == -1 ||
          (c != g_unk00960578 && (o->flags1418 & 0x4000) == 0)) {
        f32 r = (f32)(qrand() * 1.52587890625e-05 * 100.0);
        if (!(r > t->hold->stat->thresh)) {
          return 1;
        }
      }
    }
  }
  return 0;
}

struct nupad_s;
void NewRumble(nupad_s *pad, f32 strength, i32 frames);
void NewBuzz(nupad_s *pad, f32 duration, i32 mode);
void PlaySfx(char *name, nuvec_s *position);
i32 GameAudio_GetPlrSfxBits(void *object);
void AlertSurroundingCreatures(GameObject_s *object, nuvec_s *position, i32 a);
void TakeHitRumble(GameObject_s *object);
i32 Player_HasInvincibility(GameObject_s *object);
extern i32 MiniCutCam;
// GLOBAL: LEGOBATMAN 0x00941744
extern f32 g_unk00941744;

// from saga-pc legogame/game_obj.cpp
// FUNCTION: LEGOBATMAN 0x0043ebf0
void ObjHitShield(GameObject_s *attacker, GameObject_s *target, i32 damage,
                  bolt_s *bolt) {
  i32 health;
  f32 first_rumble;
  f32 second_rumble;
  char *a = (char *)attacker;
  char *t = (char *)target;
  if (a != 0 && !(a[0x1fc] & 1)) {
    a = 0;
  }
  if (*(f32 *)(t + 0x11cc) == 1.0f && *(f32 *)(t + 0x11d0) > 0.0f) {
    if (a != 0 && !(a[0x1fc] & 0x80) && *(i8 *)(a + 0x9db) != 0x39) {
      damage = 0;
    }
  }
  if (a != 0 && (a[0x1fc] & 0x80)) {
    AlertSurroundingCreatures((GameObject_s *)a, (nuvec_s *)(a + 0x80), 1);
  }
  GameAudio_PlaySfx(0x56, (nuvec_s *)(t + 0x80), GameAudio_GetPlrSfxBits(a), 0);
  if (t[0x1fc] & 0x80) {
    TakeHitRumble((GameObject_s *)t);
  }
  if (MiniCutCam != 0 && (t[0x1fc] & 0x80)) {
    damage = 0;
  }
  if (*(u8 *)(t + 0x1321) > 0 && damage > 0) {
    if ((t[0x1fc] & 0x80) && Player_HasInvincibility((GameObject_s *)t)) {
      damage = 0;
    }
    health = *(u8 *)(t + 0x1321) - damage;
    if (health <= 0) {
      PlaySfx("DDekaFlicker", (nuvec_s *)(t + 0x80));
      *(f32 *)(t + 0x11d0) = 0.5f;
      *(u8 *)(t + 0x1321) = 0;
      *(f32 *)(t + 0x11cc) = 0.0f;
      first_rumble = 0.8f;
      second_rumble = 0.3f;
    } else {
      PlaySfx("DDekaHit", (nuvec_s *)(t + 0x80));
      first_rumble = 0.5f;
      *(u8 *)(t + 0x1321) = (u8)health;
      second_rumble = 0.0f;
      *(f32 *)(t + 0x11d0) = g_unk00941744;
    }
    if (a != 0) {
      if (first_rumble > 0.0f) {
        NewRumble(**(nupad_s ***)(a + 0x112c), first_rumble, 0);
      }
      if (second_rumble > 0.0f) {
        NewRumble(**(nupad_s ***)(a + 0x112c), second_rumble, 0);
      }
    }
    return;
  }
  if (a != 0) {
    NewBuzz(**(nupad_s ***)(a + 0x112c), 0.1f, 0);
  }
}

struct Unk_AIPacketObj;
typedef Unk_AIPacketObj APIOBJECT_s;
struct MvPair;
struct Unk631670Obj;
struct DETONATOR_s;
struct EXPLOSION;
i32 Move_CanGrabPair(MvPair *a, MvPair *b);
i32 FUN_00597080(APIOBJECT_s *first, APIOBJECT_s *second);
i32 KillGameObject(GameObject_s *obj, i32 a, i32 b);
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage, i32 b,
              i32 c, i32 d);
EXPLOSION *Detonate(nuvec_s *position, i32 flags, f32 radius);
DETONATOR_s *Detonator_FindCharacterDetonator(GameObject_s *character);
i32 FUN_00631670(Unk631670Obj *a, Unk631670Obj *b);
// GLOBAL: LEGOBATMAN 0x009364f4
extern i16 id_BOMBCAR;
extern i16 id_TWO_FACE_TRUCK;
extern i16 id_PENGUIN_BOMB;
extern i32 g_unk0096058c;
extern WORLDINFO_s *WORLD;

struct GAMECAMERA_s;
struct TORPEDOPACKET_s;
struct Unk4c6fa0Obj;
struct Unk63a200Obj;
struct Unk5ccee0Obj;
struct Unk5f1330Obj;
struct ANIMPACKET_s;
struct CHARACTERMODEL_s;

// Item type as the hit sound reads it.
struct Unk0043ee70ItemType {
  u8 pad0[0x30];
  u64 flags; // 0x30
  u8 pad38[0xf4 - 0x38];
  i16 hit_sfx; // 0xf4, -1 = none
};

struct Unk0043ee70Level {
  u8 pad0[0x64];
  u32 flags; // 0x64
};

i32 Unk_00499190(void);
i32 ObjHitObj_Flags(GameObject_s *object);
i32 RotDiff(u16 current, u16 target);
i32 NewBlockAction(Unk63a200Obj *obj);
i32 StunGameObject(GameObject_s *object, GameObject_s *attacker, f32 duration,
                   i32 flags);
void SetFlicker(GameObject_s *object, f32 duration);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 flags);
void PlayHurtSfx(GameObject_s *object);
i32 Unk_005d7750(GameObject_s *owner);
i32 GetUnk0093618c(void);
Unk5f1330Mid *PlayerItems_CurrentItem(Unk5f1330Obj *p);
extern u32 AnimFlags(CHARACTERMODEL_s *model, i32 animation);
extern void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
void GameAudio_PlaySfxById(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void PlayerTakeHit(GameObject_s *obj, GameObject_s *att);
i32 DeactivatePlayer(GameObject_s *obj, f32 time, GameObject_s *by);
i32 Player_HasFastBuild(GameObject_s *player);
void GizBuildIt_SetToStart(Unk5ccee0Obj *obj, i32 a, i32 b);
void Player_ClearContext(GameObject_s *obj, i32 a);
void FUN_004c6fa0(GameObject_s *obj_, i32 arg);
void LoseHat(GameObject_s *object);
u32 FUN_0048df00(GameObject_s *obj, i32 type);
void AddPickups(i32 coins, i32 hearts, i32 torpedoes, i32 powerups,
                nuvec_s *position, nuvec_s *direction, f32 unused,
                i32 player_id, f32 speed, f32 lifetime, GameObject_s *owner,
                i32 random_type, i32 bonus);
void FUN_004c1120(GameObject_s *object);
void KillRumble(GameObject_s *object);
void HitRumble(GameObject_s *object);
i32 PlayDoomedSfx(GameObject_s *object);
void FUN_005a0200(char *obj);
void LoseHitPoints(GameObject_s *obj, i32 count);
i32 Cheat_IsOn(CHEAT_s *cheat);
i32 ReleaseHearts(void);
void DropTorpedoPickups(TORPEDOPACKET_s *packet, i32 count);
void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis, NUVEC *source);
f32 FUN_00431ac0(struct Unk431ac0Ctr *c, f32 delta);
void Arcade_Kill(i32 player_index, i32 killed_player);

extern CHARCONTEXTINFO *CInfo;
extern i32 Arcade;
extern i32 BonusArea;
// GLOBAL: LEGOBATMAN 0x00aca8f8
extern i32 g_unk00aca8f8;
// GLOBAL: LEGOBATMAN 0x00ac7444
extern f32 g_unk00ac7444;
// GLOBAL: LEGOBATMAN 0x00ac7448
extern f32 g_unk00ac7448;
// GLOBAL: LEGOBATMAN 0x00ac744c
struct bolt_s;
// GLOBAL: LEGOBATMAN 0x00ac744c
extern bolt_s *g_unk00ac744c;
// GLOBAL: LEGOBATMAN 0x00ac7450
extern i32 g_unk00ac7450;
// GLOBAL: LEGOBATMAN 0x00ac7454
extern i32 g_unk00ac7454;
// GLOBAL: LEGOBATMAN 0x00ac7458
extern i32 g_unk00ac7458;
// GLOBAL: LEGOBATMAN 0x00ac745c
extern i32 g_unk00ac745c;
// GLOBAL: LEGOBATMAN 0x00ac7460
extern i32 g_unk00ac7460;
// GLOBAL: LEGOBATMAN 0x00ac7464
extern i16 *g_unk00ac7464;
// GLOBAL: LEGOBATMAN 0x00960528
extern i32 LEGOCONTEXT_SPECIALMOVE;
// GLOBAL: LEGOBATMAN 0x00acb68c
extern i32 g_unk00acb68c;
// GLOBAL: LEGOBATMAN 0x00936e34
extern i32 g_unk00936e34;
// GLOBAL: LEGOBATMAN 0x00961c4c
extern i32 g_unk00961c4c;
// GLOBAL: LEGOBATMAN 0x00960518
extern i32 g_unk00960518;
// GLOBAL: LEGOBATMAN 0x00960514
extern i32 g_unk00960514;
// GLOBAL: LEGOBATMAN 0x009604a8
extern i32 g_unk009604a8;
// GLOBAL: LEGOBATMAN 0x00960480
extern i32 g_unk00960480;
// GLOBAL: LEGOBATMAN 0x009364a4
extern i16 id_DRAGBOMBGROUND;
// GLOBAL: LEGOBATMAN 0x009364d4
extern u16 id_MANBAT;
// GLOBAL: LEGOBATMAN 0x00936494
extern i16 id_PENG_MINES;
// GLOBAL: LEGOBATMAN 0x009c5a04
extern i32 g_unk009c5a04;
// GLOBAL: LEGOBATMAN 0x009c5a00
extern i32 g_unk009c5a00;
// GLOBAL: LEGOBATMAN 0x00960314
extern i32 BonusWinner;
// GLOBAL: LEGOBATMAN 0x009cb0b0
extern i32 g_unk009cb0b0;
// GLOBAL: LEGOBATMAN 0x00942e4c
extern f32 CombatReactionHorizontalScale;
// GLOBAL: LEGOBATMAN 0x00942e50
extern f32 CombatReactionVerticalScale;
// GLOBAL: LEGOBATMAN 0x00ab0854
extern i32 g_unk00ab0854;
// GLOBAL: LEGOBATMAN 0x00ab0874
extern f32 BuildUpScale;
// GLOBAL: LEGOBATMAN 0x00ab0848
extern f32 DrawBuildUpTime;
// GLOBAL: LEGOBATMAN 0x00ab0850
extern f32 builduptime;
// GLOBAL: LEGOBATMAN 0x00936f10
extern CHEAT_s g_unk00936f10[71];
// GLOBAL: LEGOBATMAN 0x00936e3c
extern f32 g_unk00936e3c;
// GLOBAL: LEGOBATMAN 0x00936e40
extern f32 g_unk00936e40;

// A hit by attacker (may be NULL) on target: shields, blocking, stun, sounds,
// hit points, and death with its pickups. damage -1 kills. Returns 0 for no
// hit, 1 for a hit, 2 for a kill.
// from saga-pc legogame/game_obj.cpp
// FUNCTION: LEGOBATMAN 0x0043ee70
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage,
              i32 flags, i32 probe, i32 ignored) {
  i32 result;
  i32 reaction_trigger;
  i32 no_hurt;
  i32 no_impact;
  i32 no_rumble;
  i32 no_reaction;
  i32 original_damage; // before the rules below change it
  i32 sabre;
  i32 stun;
  i32 health;
  i32 coins;
  i32 hearts;
  i32 reaction_result;
  i16 *parts_angle;
  bolt_s *bolt;
  u16 angle;
  f32 random_unit;
  f32 vertical_scale;
  f32 amplitude;

  if (WORLD && WORLD->area && (WORLD->area->flags & 0x40) && target &&
      target->p54 && NuStrIStr(target->p54->file, "dummychar")) {
    return 0;
  }
  if (!target || !(target->flags1fc & 1) || !(target->flags1fc & 0x1000) ||
      target->b257 || target->f1544 > 0.0f) {
    return 0;
  }
  if (g_unk00aca8f8) {
    return 0;
  }
  result = 0;
  reaction_trigger = 0;
  no_hurt = g_unk00ac7450;
  no_impact = g_unk00ac7454;
  no_rumble = g_unk00ac7458;
  vertical_scale = g_unk00ac745c ? 1.0f : 0.0f;
  no_reaction = g_unk00ac7460;
  parts_angle = g_unk00ac7464;
  random_unit = qrand() * 1.5259021893143654e-05;
  original_damage = damage;
  g_unk00ac7450 = 0;
  g_unk00ac7454 = 0;
  g_unk00ac7458 = 0;
  g_unk00ac745c = 0;
  g_unk00ac7464 = NULL;
  g_unk00ac7460 = 0;
  bolt = (bolt_s *)g_unk00ac744c;
  g_unk00ac744c = (bolt_s *)(NULL);
  amplitude = 0.0f;
  if (vertical_scale == 0.0f &&
      (target->p54->game_character->flags14c & 0x80000000)) {
    vertical_scale = 2.25f;
  }
  if (!flags) {
    flags = ObjHitObj_Flags(attacker);
  }
  if (Unk_00499190() && (target->flags1fc & 0x80)) {
    return 0;
  }
  if (target->p54->game_character->flags13c & 0x8000) {
    return 0;
  }
  if (target->character_context == 0x5f || target->character_context == 0x60 ||
      target->character_context == 0x75) {
    return 0;
  }
  if (!(damage == -1 && (flags & 0x200))) {
    if (target->character_context == 0 &&
        (target->action_movement_state == 4 ||
         target->action_movement_state == 3)) {
      return 0;
    }
    if (target->character_context == 0xe || target->character_context == 0xd) {
      return 0;
    }
    if (target->context_animation == 0x59 && target->character_context == 1 &&
        (target->p54->game_character->flags13c & 0x800000)) {
      return 0;
    }
  }
  if (LEGOCONTEXT_SPECIALMOVE != -1 && (target->flags1fc & 0x80) &&
      target->character_context == LEGOCONTEXT_SPECIALMOVE &&
      target->special_move != -1) {
    return 0;
  }
  if (CInfo[target->character_context].flags & 0x400000000ULL) {
    return 0;
  }
  if (attacker && !(attacker->flags1fc & 1)) {
    attacker = NULL;
  }
  if (target->b24c != -1) {
    g_unk00acb68c = 0;
  }
  if (g_unk00936e34) {
    if (target->character_context == 0x51 ||
        target->character_context == 0x4c) {
      damage = 0;
    }
    if (WORLD->area == (void *)AREA_9ca938 && bolt &&
        *((u8 *)bolt + 0x103) == g_unk00961c4c && !(target->f1534 > 0.0f) &&
        (!(target->flags1410 & 0x4000000) ||
         (target->invulnerable_except & flags))) {
      flags |= 1;
    }
  }
  if (attacker) {
    if (attacker->flags1fc & 0x80) {
      AlertSurroundingCreatures(attacker, &target->collision_position, 1);
    }
    if (attacker->flags1418 & 0x800) {
      attacker->flags1f8 = (attacker->flags1f8 & ~4) | 0x10000;
    }
  }
  if (damage > 0 || damage == -1) {
    target->flags140c |= 1;
    if (flags & 0x80) {
      target->flags140c |= 8;
    }
  }
  sabre = flags & 0x100;
  if (sabre) {
    if ((CInfo[target->character_context].flags & 0x4000000) ||
        (target->character_context != -1 &&
         (target->character_context == g_unk00960518 ||
          target->character_context == g_unk00960514))) {
      if (abs(RotDiff(attacker->movement_facing_angle,
                      target->movement_facing_angle)) > 0x4000 &&
          !(g_unk009604a8 != -1 &&
            attacker->character_context == g_unk009604a8 &&
            attacker->b9d4 == 6)) {
        if (target->flags1fc & 0x80) {
          NewRumble(target->p112c->pad, 0.75f, 0);
        }
        if (g_unk00960480 != -1 && target->character_context == g_unk00960480) {
          NewBlockAction((Unk63a200Obj *)target);
        }
        return 0;
      }
    }
  }
  stun = flags & 0x40000;
  if (!stun && target->f11cc >= 1.0f) {
    i32 shield_damage;
    if (sabre) {
      if (damage == -1 || (g_unk009604a8 != -1 &&
                           attacker->character_context == g_unk009604a8 &&
                           attacker->b9d4 == 6)) {
        shield_damage = target->shield_hitpoints;
      } else {
        shield_damage = original_damage;
      }
    } else {
      shield_damage = 0;
    }
    ObjHitShield(attacker, target, shield_damage, bolt);
    return 0;
  }
  if (target->flags140c & 0x80000000) {
    if (damage > 1 || damage < 0) {
      damage = 1;
    }
    if (target->character_id == id_TWO_FACE_TRUCK && !(flags & 0x4000)) {
      damage = 0;
    }
  } else if (attacker && sabre && attacker->character_context == 5 &&
             attacker->b9d4 == 6) {
    if (target->b24c == -1) {
      damage = -1;
    }
  } else if (g_unk00960578 != -1 &&
             (target->character_context == g_unk00960578 ||
              (target->flags1418 & 0x4000))) {
    damage = -1;
  }
  if (stun) {
    if (!StunGameObject(target, attacker, g_unk0093ae70, flags)) {
      return 0;
    }
    SetFlicker(target, 0.4f);
    if (attacker && (attacker->flags1fc & 0x80)) {
      NewBuzzFrames(attacker->p112c->pad, 2, 0);
    }
    PlayHurtSfx(target);
    damage = 0;
    no_impact = 1;
    result = 1;
  } else if ((target->flags140c & 0x800000) && (flags & 0x80)) {
    damage = 0;
  } else if (!(flags & 1)) {
    if ((flags & 2) && !(target->flags1fc & 0x80) &&
        !(((Unk0043ee70Level *)WORLD->current_level)->flags & 0x1000000) &&
        !Unk_005d7750(target) && target->character_id != id_DRAGBOMBGROUND) {
      if (!(target->flags140c & 0x80000000) && !(flags & 0x10000) &&
          g_unk0093ae6c != 0 && attacker && attacker->b24c != -1 &&
          target->b24c == -1 && !(target->flags1fc & 2) &&
          target->character_context != 0x5a) {
        if (flags & 0x80) {
          reaction_trigger = 1;
        } else {
          attacker->b1593 = (attacker->b1593 + 1) % g_unk0093ae6c;
          if (attacker->b1593 == 0) {
            reaction_trigger = 1;
          } else {
            damage = 0;
          }
        }
      } else {
        damage = 0;
      }
    } else if ((flags & 4) && (target->flags1f8 & 0x400) &&
               !(target->flags1f8 & 0x10005) &&
               !(((Unk0043ee70Level *)WORLD->current_level)->flags &
                 0x1000000) &&
               target->f135c == 0.0f) {
      damage = 0;
    } else if ((flags & 8) && !(flags & 4) && (target->flags1fc & 0x80) &&
               !(((Unk0043ee70Level *)WORLD->current_level)->flags &
                 0x1000000)) {
      damage = 0;
    } else if (MiniCutCam && (target->flags1fc & 0x80)) {
      damage = 0;
    } else if ((i32)target->p112c == GetUnk0093618c()) {
      damage = 0;
    } else if ((target->flags1580 & 0x10) && !target->p1158) {
      damage = 0;
    } else if ((flags & 4) && !(target->flags1fc & 0x80) &&
               (!(target->flags140c & 0x80000000) || (flags & 0x8000)) &&
               (!attacker ||
                !(attacker->p54->game_character->flags13c & 0x800000)) &&
               !g_unk009c5a04 && g_unk0093ae6c != 0 && !(flags & 0x10000) &&
               attacker && (!(target->flags1fc & 2) || (flags & 0x8000)) &&
               target->character_context != 0x5a) {
      if (flags & 0x8000) {
        reaction_trigger = 1;
      } else {
        attacker->b1593 = (attacker->b1593 + 1) % g_unk0093ae6c;
        if (attacker->b1593 == 0) {
          reaction_trigger = 1;
        }
      }
    }
  }
  if (reaction_trigger && no_reaction) {
    reaction_trigger = 0;
  }
  if (attacker) {
    target->last_attacker = attacker;
  }
  if (attacker && (attacker->flags1fc & 0x80) &&
      AIScriptSetBaseScriptStateByName((AISCRIPTPROCESS_s *)target->process290,
                                       "TakenHitFromPlayer")) {
    AIScriptProcess(WORLD->aisys, target, (AIPACKET_s *)target->process290,
                    (AISCRIPTPROCESS_s *)target->process290, FRAMETIME);
  } else if (AIScriptSetBaseScriptStateByName(
                 (AISCRIPTPROCESS_s *)target->process290, "TakenHit")) {
    AIScriptProcess(WORLD->aisys, target, (AIPACKET_s *)target->process290,
                    (AISCRIPTPROCESS_s *)target->process290, FRAMETIME);
  }
  if (!stun) {
    if (!no_impact && !bolt) {
      Unk5f1330Mid *item = NULL;
      if (attacker && (flags & 0x2100)) {
        item = PlayerItems_CurrentItem((Unk5f1330Obj *)attacker);
        if (!(sabre ? item->type->flags & 0x100000000ULL
                    : item->type->flags & 4)) {
          item = NULL;
        }
      }
      if (VehicleArea) {
        GameAudio_PlaySfx(
            0x3b, &target->collision_position,
            (attacker && (attacker->b24c == 0 || attacker->b24c == 1)
                 ? 1 << attacker->b24c
                 : 0),
            0);
      } else if (item && item->type->hit_sfx != -1) {
        GameAudio_PlaySfxById(item->type->hit_sfx, &target->collision_position,
                              0, 0);
      } else if (flags & 0x40) {
        if (attacker && attacker->character_context == 0x26 &&
            (AnimFlags((CHARACTERMODEL_s *)attacker->p50,
                       attacker->context_animation) &
             0x1000000)) {
          GameAudio_PlaySfx(0x70, &target->collision_position, 0, 0);
        } else {
          GameAudio_PlaySfx(
              0x6d, &target->collision_position,
              (attacker && (attacker->b24c == 0 || attacker->b24c == 1)
                   ? 1 << attacker->b24c
                   : 0),
              0);
        }
      } else if (attacker) {
        if (attacker->p54->model_flags & 8) {
          GameAudio_PlaySfx(0x56, &target->collision_position,
                            GameAudio_GetPlrSfxBits(attacker), 0);
        } else {
          GameAudio_PlaySfx(0x6d, &target->collision_position, 0, 0);
        }
      }
    }
    if ((target->f1534 > 0.0f || ((target->flags1410 & 0x4000000) &&
                                  !(target->invulnerable_except & flags))) &&
        !(flags & 1)) {
      if (target->still_do_take_hit_anim) {
        PlayerTakeHit(target, attacker);
      }
    } else if (target->character_context == 0x15 &&
               (target->flags140c & 0x80000000)) {
      if (target->character_id == (i16)id_MANBAT) {
        if (target->f1534 <= 0.0f) {
          target->f1534 = 0.4f;
        }
      } else {
        target->f1534 = 2.5f;
      }
    } else if ((target->p54->model_flags & 0x10) && !target->current_hp &&
               (flags & 0x40) && random_unit > 0.75f) {
      DeactivatePlayer(target, 5.0f, NULL);
    } else if (damage == -1 || target->flicker_time <= 0.0f ||
               (attacker && (attacker->flags1fc & 0x80))) {
      if (target->character_context == 0x2d && !Player_HasFastBuild(target)) {
        GizBuildIt_SetToStart((Unk5ccee0Obj *)target->techno, 1, 1);
      }
      Player_ClearContext(target, 0);
      FUN_004c6fa0(target, 1);
      if (!g_unk009c5a00) {
        LoseHat(target);
      }
      if (damage != -1 &&
          (!target->current_hp ||
           ((target->flags1fc & 0x80) && Player_HasInvincibility(target)))) {
        PlayerTakeHit(target, attacker);
        if (target->flags1fc & 0x80) {
          TakeHitRumble(target);
        }
      } else {
        if (damage == -1) {
          health = 0;
        } else {
          health = target->current_hp - damage;
          if (health < 0) {
            health = 0;
          }
        }
        if (health <= 0 && (target->flags1580 & 0x10)) {
          coins = 0;
          if ((target->flags1fc & 0x80) && target->coin_packet &&
              target->coin_packet->coins > 0 && BonusWinner == -1) {
            coins = FUN_0048df00((GameObject_s *)target, 1);
          }
          AddPickups(coins, 0, 0, 0, &target->collision_position, NULL, 2.0f,
                     attacker ? attacker->b24c : -1, 1.0f, 2000000.0f, attacker,
                     1, 0);
          DeactivatePlayer(target, 1000000000.0f, NULL);
          target->current_hp = target->hitpoints;
          SetFlicker(target, 0.4f);
        } else if (((target->p54->model_flags & 0x40000000) ||
                    (target->p54->game_character->flags14c & 0x800)) &&
                   (health <= 0 || target->character_context == 0x17)) {
          coins = 0;
          if ((target->flags1fc & 0x80) && target->coin_packet &&
              target->coin_packet->coins > 0 && BonusWinner == -1) {
            coins = FUN_0048df00((GameObject_s *)target, 1);
          }
          AddPickups(coins, 0, 0, 0, &target->collision_position, NULL, 2.0f,
                     attacker ? attacker->b24c : -1, 1.0f, 2000000.0f, attacker,
                     1, 0);
          if (target->character_context != 0x17) {
            SetFlicker(target, 0.4f);
          }
          Player_ClearContext(target, 1);
          target->current_hp = target->hitpoints;
        } else if (health <= 0 && !(target->flags140c & 0x80000000)) {
          if (probe) {
            result = 2;
          } else if (target->character_context == 0x5d) {
            FUN_004c1120(target);
            target->current_hp = 1;
          } else if (g_unk009cb0b0 &&
                     FUN_0043eb20(flags, target, (Unk43eb20Tgt2 *)attacker)) {
            f32 speed;
            LoseHat(target);
            target->character_context = 0x5f;
            target->context_animation = 0xb9;
            if (target->p50->animations[0xb9] == NULL) {
              target->context_animation = 5;
            }
            target->context_timer = 0.0f;
            target->current_hp = 1;
            target->context_duration = 2.0f;
            angle = NuAtan2D(
                target->collision_position.x - attacker->collision_position.x,
                target->collision_position.z - attacker->collision_position.z);
            speed = (qrand() * 1.5259021893143654e-05 * 0.2f + 0.9f) *
                    CombatReactionHorizontalScale;
            target->external_force.x = NuSinApprox(angle) * speed;
            target->external_force.z = NuCosApprox(angle) * speed;
            *(u16 *)&target->movement_facing_angle = angle + 0x8000;
            if (attacker->b24c == 0 || attacker->b24c == 1) {
              target->hit_variant = attacker->b24c;
            } else {
              target->hit_variant = 0xff;
            }
            target->context_variant_flags &= ~0x200;
            target->velocity.y =
                (qrand() * 1.5259021893143654e-05 * 0.3f + 0.2f) *
                CombatReactionVerticalScale;
            target->external_force.x *= 2.0;
            target->external_force.z *= 2.0;
            ResetAnimPacket((ANIMPACKET_s *)target->anim_packet, -1);
            SetFlicker(target, 0.4f);
            if ((attacker->flags1fc & 0x80) && !no_rumble) {
              KillRumble(attacker);
            }
            if (!PlayDoomedSfx(target)) {
              FUN_005a0200((char *)target);
            }
          } else if (reaction_trigger &&
                     (reaction_result = StunGameObject(
                          target, attacker, g_unk0093ae70, flags)) != 0) {
            target->current_hp = 1;
            SetFlicker(target, 0.4f);
            if (reaction_result == 2 && attacker &&
                (attacker->flags1fc & 0x80) && !no_rumble) {
              KillRumble(attacker);
            }
          } else {
            LoseHitPoints(target, target->current_hp);
            hearts = 0;
            coins = 0;
            if (target->b24c != -1) {
              if (target->flags1fc & 0x80) {
                if (target->coin_packet && target->coin_packet->coins > 0 &&
                    BonusWinner == -1) {
                  coins = FUN_0048df00((GameObject_s *)target, 1);
                }
                if (!g_unk00ab0854) {
                  BuildUpScale = 1.5f;
                }
                DrawBuildUpTime = 1.0f;
                builduptime = 1.0f;
              }
            } else if (!(target->flags1fc & 0x80)) {
              if (BonusArea) {
                coins = target->p54->game_character->coin_value;
              } else if (Cheat_IsOn(&g_unk00936f10[CHEAT_CHARACTERSTUDS])) {
                coins = 350;
              } else if (g_unk00960578 != -1 &&
                         (target->character_context == g_unk00960578 ||
                          (target->flags1418 & 0x4000))) {
                coins =
                    (50 - (i32)(qrand() * -0.0004577706567943096)) / 10 * 10;
              } else {
                coins = 0;
              }
              if ((attacker && attacker->character_id != id_PENG_MINES) ||
                  target->character_id != id_PENG_MINES) {
                hearts = ReleaseHearts();
              }
            }
            if (coins > 0 || hearts) {
              AddPickups(coins, hearts, 0, 0, &target->collision_position, NULL,
                         2.0f, -1, 1.0f, 2000000.0f, attacker,
                         !BonusArea && coins < 2500, BonusArea ? 1 : 0);
            }
            if (target->torpedo &&
                (!WORLD->area || !(WORLD->area->flags & 4))) {
              DropTorpedoPickups((TORPEDOPACKET_s *)target->torpedo,
                                 *(u8 *)target->torpedo);
            }
            if (parts_angle) {
              amplitude = 2.0f;
            } else if (attacker && (flags & 0x40) && g_unk00ac7444 != 0.0f) {
              angle = NuAtan2D(target->position.x - attacker->position.x,
                               target->position.z - attacker->position.z);
              parts_angle = (i16 *)&angle;
              amplitude = g_unk00ac7444;
            } else if (attacker && (flags & 0x200) && g_unk00ac7448 != 0.0f) {
              angle = NuAtan2D(target->position.x - attacker->position.x,
                               target->position.z - attacker->position.z);
              parts_angle = (i16 *)&angle;
              amplitude = g_unk00ac7448;
            } else {
              parts_angle = NULL;
            }
            KillParts(target, -1, -1, 1, vertical_scale, 0, (u16 *)parts_angle,
                      amplitude);
            KillGameObject(target, 2, 0);
            if (target->flags1fc & 0x80) {
              GameCam_Judder(GameCam, 0.2f, 0, NULL);
            }
            if (attacker && (attacker->flags1fc & 0x80) &&
                (target->flags1f8 & 1) &&
                !(target->p54->model_flags & 0x80000) && (flags & 4)) {
              FUN_00431ac0((struct Unk431ac0Ctr *)&adaptivedifficulty,
                           g_unk00936e3c);
            } else if ((target->flags1fc & 0x80) && (flags & 2)) {
              FUN_00431ac0((struct Unk431ac0Ctr *)&adaptivedifficulty,
                           g_unk00936e40);
            }
            result = 2;
          }
        } else {
          if (target->flags1fc & 0x80) {
            TakeHitRumble(target);
          }
          LoseHitPoints(target, target->current_hp - health);
          if (damage) {
            if (AIScriptSetBaseScriptStateByName(
                    (AISCRIPTPROCESS_s *)target->process290, "LostHitPoints")) {
              AIScriptProcess(
                  WORLD->aisys, target, (AIPACKET_s *)target->process290,
                  (AISCRIPTPROCESS_s *)target->process290, FRAMETIME);
            }
            SetFlicker(target, 0.4f);
          }
          result = 1;
          PlayerTakeHit(target, attacker);
          if (target->b24c != -1 && damage > 0) {
            target->shield_state -= damage;
            if (target->shield_state < 1) {
              target->shield_state = 1;
            }
            if ((target->p54->model_flags & 0x20) && target->b258) {
              i32 index = target->shield_state - 1;
              if (index > 2) {
                index = 2;
              }
              index = g_unk0093af60[2 - index];
              if (target->p50->points_of_interest[index]) {
                AddGameDebris(WORLD->debris_sys, -1,
                              (nuvec_s *)&target->locator_matrices[index].m30);
              }
            }
          }
        }
      }
      if (!no_hurt && result != 2 && target->character_context != 0x17) {
        PlayHurtSfx(target);
      }
    }
    if (attacker && (attacker->flags1fc & 0x80)) {
      if (!no_rumble) {
        if (result == 2) {
          KillRumble(attacker);
        } else {
          HitRumble(attacker);
        }
      }
      if (!(flags & 0x4000) && result == 2 &&
          (attacker->b24c == 0 || attacker->b24c == 1) && Arcade) {
        Arcade_Kill(attacker->b24c, target->b24c);
      }
    }
    if (target->character_id == id_PENG_MINES) {
      Detonate(&target->position, 7, 1.0f);
    }
  }
  return result;
}

struct Unk440960Flags {
  u32 pad0 : 3;
  u32 explodes : 1; // kills instead of exploding
  u32 pad4 : 3;
  u32 crushes : 1;
};

// from saga-pc legogame/game_obj.cpp
// FUNCTION: LEGOBATMAN 0x00440960
static i32 Collide2Objects(APIOBJECT_s *first_api, APIOBJECT_s *second_api) {
  GameObject_s *first = (GameObject_s *)first_api;
  APIOBJECT_s *second_api_local = second_api;
  GameObject_s *second = (GameObject_s *)second_api_local;
  f32 first_vertical_velocity = first->velocity.y;
  f32 second_vertical_velocity = second->velocity.y;
  GameObject_s *a = first->objptr;
  GameObject_s *b = second->objptr;
  i32 result = Move_CanGrabPair((MvPair *)a, (MvPair *)b);
  if (result != 0) {
    result = (b->collide_mask & a->collide_with) ||
                     (b->collide_with & a->collide_mask)
                 ? 1
                 : 2;
    first->collide_with |= second->collide_mask;
    second->collide_with |= first->collide_mask;
    return result;
  }
  result = FUN_00597080(first_api, second_api_local);
  if (result == 2) {
    i32 flags = 1;
    if (WORLD == 0 || WORLD->area == 0 || (WORLD->area->flags & 4) == 0) {
      Unk440960Flags info =
          *(Unk440960Flags *)&a->p54->game_character->flags144;
      if ((info.crushes && info.explodes && !(b->flags1fc & 0x80)) ||
          (info.crushes && !info.explodes && !(b->flags140c & 0x80000000))) {
        if (a->character_id == id_BOMBCAR) {
          flags |= 0x20;
        }
        if (info.explodes) {
          KillGameObject(a, 2, 1);
        } else {
          Detonate(&a->position, flags, 1.0f);
        }
        if (b->character_id == id_TWO_FACE_TRUCK &&
            b->character_context == g_unk0096058c) {
          ObjHitObj(0, b, -1, 1, 0, 0);
        }
      }
      info = *(Unk440960Flags *)&b->p54->game_character->flags144;
      if ((info.crushes && info.explodes && !(a->flags1fc & 0x80)) ||
          (info.crushes && !info.explodes && !(a->flags140c & 0x80000000))) {
        if (b->character_id == id_BOMBCAR) {
          flags |= 0x20;
        }
        if (info.explodes) {
          KillGameObject(b, 2, 1);
        } else {
          Detonate(&b->position, flags, 1.0f);
        }
        if (a->character_id == id_TWO_FACE_TRUCK &&
            a->character_context == g_unk0096058c) {
          ObjHitObj(0, a, -1, 1, 0, 0);
        }
      }
    }
    if (a->character_id == id_PENGUIN_BOMB) {
      DETONATOR_s *detonator = Detonator_FindCharacterDetonator(a);
      if (detonator != 0 && *(GameObject_s **)((char *)detonator + 0x24) != b) {
        KillGameObject(a, 2, 0);
      }
    }
    if (b->character_id == id_PENGUIN_BOMB) {
      DETONATOR_s *detonator = Detonator_FindCharacterDetonator(b);
      if (detonator != 0 && *(GameObject_s **)((char *)detonator + 0x24) != a) {
        KillGameObject(b, 2, 0);
      }
    }
    if (VehicleArea == 0) {
      if ((a->p54->game_character->flags13c & 0x1000) &&
          ((b->p54->game_character->flags14c & 0x10) ||
           first->horizontal_velocity_magnitude >
               a->p54->game_character->run_speed * 0.5) &&
          FUN_00631670((Unk631670Obj *)a, (Unk631670Obj *)b)) {
      } else if ((b->p54->game_character->flags13c & 0x1000) &&
                 ((a->p54->game_character->flags14c & 0x10) ||
                  second->horizontal_velocity_magnitude >
                      b->p54->game_character->run_speed * 0.5) &&
                 FUN_00631670((Unk631670Obj *)b, (Unk631670Obj *)a)) {
      } else if (second_vertical_velocity < 0.0f &&
                 (a->p54->game_character->flags13c & 0x40) &&
                 a->platform_id == -1) {
        first->velocity.y =
            first->velocity.y + (second_vertical_velocity * 0.5);
      } else if (first_vertical_velocity < 0.0f &&
                 (b->p54->game_character->flags13c & 0x40) &&
                 b->platform_id == -1) {
        second->velocity.y += first_vertical_velocity * 0.5;
      }
    }
  }
  {
    f32 maximum_velocity = first->p54->game_character->run_speed * 1.25;
    if (maximum_velocity < 1.0f) {
      maximum_velocity = 1.0f;
    }
    f32 velocity_squared = first->velocity.x * first->velocity.x +
                           first->velocity.z * first->velocity.z;
    f32 maximum_squared = maximum_velocity * maximum_velocity;
    if (velocity_squared > maximum_squared) {
      f32 scale = maximum_velocity / NuFsqrt(velocity_squared);
      first->velocity.x *= scale;
      first->velocity.z *= scale;
    }
  }
  {
    f32 maximum_velocity = second->p54->game_character->run_speed * 1.25;
    if (maximum_velocity < 1.0f) {
      maximum_velocity = 1.0f;
    }
    f32 velocity_squared = second->velocity.x * second->velocity.x +
                           second->velocity.z * second->velocity.z;
    f32 maximum_squared = maximum_velocity * maximum_velocity;
    if (velocity_squared > maximum_squared) {
      f32 scale = maximum_velocity / NuFsqrt(velocity_squared);
      second->velocity.x *= scale;
      second->velocity.z *= scale;
    }
  }
  return result;
}

// CollideGameObjects: the techno (context 0x46) as this function reads it.
struct Unk440fd0Target {
  u8 pad0[0x1c];
  u8 b1c; // 0x1c
  u8 b1d; // 0x1d
  u8 b1e; // 0x1e
  u8 pad1f[0x54 - 0x1f];
  GameObject_s *user; // 0x54
  u8 pad58[0xe8 - 0x58];
  u8 be8; // 0xe8
};

// GameObject_s with the fields CollideGameObjects needs.

extern CHARCONTEXTINFO *CInfo;
extern i32 HIGHGAMEOBJECT;
extern GameObject_s *Obj;
i32 GameObjectNearFloor(GameObject_s *object, f32 height, f32 *distance);
void APIObjectCollisions(i32 count, APIOBJECT_s **objects, nuvec_s *minimums,
                         nuvec_s *maximums,
                         i32 (*collide)(APIOBJECT_s *, APIOBJECT_s *));

// from saga-pc legogame/game_obj.cpp
// FUNCTION: LEGOBATMAN 0x00440fd0
void CollideGameObjects(WORLDINFO_s *world) {
  i32 index;
  i32 player;
  i32 collision_count = 0;
  u32 player_slot_mask = 0;
  u32 hover_mask = 0;
  u32 no_hover_mask = 0;
  u32 player_collision_mask = 0;
  u32 flattened_mask = 0;
  u32 target_mask = 0;
  GameObject_s *object;
  GameObject_s *selected_player;
  APIOBJECT_s *collision_objects[64];
  APIOBJECT_s **object_cursor;
  nuvec_s collision_minimums[64];
  nuvec_s collision_maximums[64];
  nuvec_s *minimum_cursor;
  nuvec_s *maximum_cursor;
  nuvec_s direction;
  GAMECHARACTERDATA_s *data;
  unsigned __int64 bit;
  u32 flags;
  u32 is_player;
  i8 context;
  if (world->area_index != -1 && (world->area->flags & 0x80)) {
    return;
  }
  for (index = 0, object = Obj; index < HIGHGAMEOBJECT; ++index, ++object) {
    flags = object->flags1fc;
    if (!(flags & 1)) {
      continue;
    }
    bit = (unsigned __int64)1 << object->object_id;
    if (object->b24c != -1) {
      player_slot_mask |= bit;
    }
    data = object->p54->game_character;
    if (data->hover_height > 0.0f) {
      hover_mask |= bit;
    } else {
      no_hover_mask |= bit;
    }
    is_player = (object->flags1fc >> 7) & 1;
    if ((is_player || (object->flags1414 & 0x200000)) &&
        !(data->flags13c & 0x40)) {
      player_collision_mask |= bit;
    }
    if (object->character_context == 0x3d && !is_player) {
      flattened_mask |= bit;
    }
    if (object->character_context == 0x46 &&
        ((Unk440fd0Target *)object->context_object) != 0 &&
        (((Unk440fd0Target *)object->context_object)->b1e & 4)) {
      target_mask |= bit;
    }
  }
  object_cursor = collision_objects;
  minimum_cursor = collision_minimums;
  maximum_cursor = collision_maximums;
  for (index = 0, object = Obj; index < HIGHGAMEOBJECT; ++index, ++object) {
    object->flags1f8 &= ~0x100000;
    if ((object->flags1fc & 1) && (object->flags1fc & 0x1000) &&
        object->b257 == 0 && object->b254 != 0 && object->b15c1 >= 2) {
      context = object->character_context;
      if (!(CInfo[context].flags & 0x8000) && context != 0x3b &&
          context != 0x3c && context != 0xf && context != 0x68 &&
          context != 0x39 &&
          !(context == g_unk0096052c && object->special_move != -1) &&
          !(context == 0x1f && object->context_phase == 1)) {
        data = object->p54->game_character;
        if (!(data->flags13c & 0x8000) && !object->no_object_collision &&
            !(data->flags14c & 0x8000000) && !(object->flags130c & 0x20) &&
            !(context == 0x47 &&
              (((Unk440fd0Target *)object->context_object)->be8 & 1)) &&
            !(object->i1164 == 2 && object->coupled_trailer != 0)) {
          *minimum_cursor++ = object->collision_min;
          *maximum_cursor++ = object->collision_max;
          *object_cursor++ = (APIOBJECT_s *)object;
          ++collision_count;
          object->collision_exclusion_bits = 0;
          data = object->p54->game_character;
          if (data->flags13c & 0x1000) {
            object->collision_exclusion_bits = flattened_mask;
          }
          if (object->platform_id != -1) {
            i8 locator = object->p54->game_character->charplatform_locator;
            if (locator == -1 ||
                object->p50->points_of_interest[locator] == 0) {
              object->collision_exclusion_bits |= player_collision_mask;
              for (player = 0; player < 8; ++player) {
                selected_player = (GameObject_s *)Player[player];
                if (selected_player == 0 || !(selected_player->flags1fc & 1) ||
                    !(selected_player->flags1fc & 0x1000) ||
                    object == selected_player || (object->flags1fc & 2) ||
                    !(selected_player->f1250 > 0.0f) ||
                    (u16)selected_player->supporting_platform_id !=
                        (u16)object->platform_id ||
                    ((u16)selected_player->s15b8 == (u16)object->platform_id &&
                     (selected_player->ground_flags != 0 ||
                      GameObjectNearFloor(selected_player, 3.0f, 0) != 0))) {
                  continue;
                }
                direction.x = object->collision_position.x -
                              selected_player->collision_position.x;
                direction.y = 0.0f;
                direction.z = object->collision_position.z -
                              selected_player->collision_position.z;
                NuVecNorm((nuvec_s *)&direction.x, (nuvec_s *)&direction.x);
                object->v200.x = direction.x;
                object->v200.z = direction.z;
              }
            }
          }
          if (object->character_context == 0 &&
              object->airborne_collision_target != 0) {
            object->collision_exclusion_bits |=
                (unsigned __int64)1
                << object->airborne_collision_target->object_id;
          }
          if (object->character_context == 0x46 &&
              ((Unk440fd0Target *)object->context_object) != 0) {
            if (((Unk440fd0Target *)object->context_object)->b1e & 4) {
              object->collision_exclusion_bits |= target_mask;
            } else if (((Unk440fd0Target *)object->context_object)->b1c != 0 &&
                       ((Unk440fd0Target *)object->context_object)->user != 0 &&
                       ((Unk440fd0Target *)object->context_object)->b1d == 0) {
              object->collision_exclusion_bits |=
                  ((Unk440fd0Target *)object->context_object)
                      ->user->collide_mask;
            }
          }
          if (object->sb54 != -1 && object->bb57 != 0) {
            object->collision_exclusion_bits = (unsigned __int64)-1;
          }
          if (object->character_context == LEGOCONTEXT_SPECIALMOVE &&
              object->special_move != -1 && object->force_target != 0) {
            object->collision_exclusion_bits |=
                (unsigned __int64)1 << object->force_target->object_id;
          }
          if (VehicleArea != 0) {
            if (object->b24c != -1) {
              if (object->p54->game_character->hover_height != 0.0f) {
                object->collision_exclusion_bits |= hover_mask;
              } else {
                object->collision_exclusion_bits |=
                    ~player_slot_mask & hover_mask;
              }
            } else {
              if (object->p54->game_character->hover_height != 0.0f) {
                object->collision_exclusion_bits |=
                    (hover_mask & player_slot_mask) | no_hover_mask;
              } else {
                object->collision_exclusion_bits |=
                    ~player_slot_mask & hover_mask;
              }
            }
          }
          if (object->character_context == 0x26 &&
              !(object->p54->game_character->flags13c & 0x1000)) {
            object->flags1f8 |= 0x100000;
          }
        }
      }
    }
  }
  APIObjectCollisions(collision_count, collision_objects, collision_minimums,
                      collision_maximums, Collide2Objects);
}

struct GAMEMESSAGE_s;

// UpdateGameObjects: the game object and character config as this function
// reads them.
struct UgoCfg {
  u8 pad0[0x13c - 0x0];
  u32 flags13c; // 0x13c
  u8 pad1[0x14c - 0x140];
  union {
    u32 flags14c;
    struct {
      u32 : 25;
      u32 b14c_25 : 1;
    };
  }; // 0x14c
  u8 pad2[0x180 - 0x150];
  f32 update_distance[4]; // 0x180
  u8 update_interval[4];  // 0x190
  u8 pad3[0x21a - 0x194];
  i8 ride_locator; // 0x21a
  u8 pad4[0x22b - 0x21b];
  u8 variant; // 0x22b
  u8 pad5[0x237 - 0x22c];
  u8 b237; // 0x237
};
struct UgoCharData {
  u8 pad0[0x4 - 0x0];
  u32 model_flags; // 0x4
  u8 pad1[0x24 - 0x8];
  UgoCfg *cfg; // 0x24
  u8 pad2[0x3c - 0x28];
  f32 model_scale; // 0x3c
  u8 pad3[0x4c - 0x40];
};
struct UgoGroup {
  u8 pad0[0x50 - 0x0];
  u8 flags; // 0x50
  u8 pad1[0x54 - 0x51];
};
struct UgoLocator {
  u8 pad0[0x30 - 0x0];
  nuvec_s pos; // 0x30
  u8 pad1[0x40 - 0x3c];
};
// GLOBAL: LEGOBATMAN 0x009ce749
extern i8 g_unk009ce749;
// GLOBAL: LEGOBATMAN 0x009ce74a
extern i8 g_unk009ce74a;
// GLOBAL: LEGOBATMAN 0x00acb6b4
extern f32 g_unk00acb6b4[2];
struct GameObject_s;
// GLOBAL: LEGOBATMAN 0x009cf40c
extern GameObject_s *g_unk009cf40c;
// GLOBAL: LEGOBATMAN 0x00936e54
extern i8 g_unk00936e54[5][4];
extern i8 (*g_unk00936e68)[4];

i32 Cheat_IsOn(CHEAT_s *cheat);
u64 Cheats_CheckFlags(u64 flags);
extern f32 g_unk009657e0;
// GLOBAL: LEGOBATMAN 0x009657e4
extern f32 g_unk009657e4;
// GLOBAL: LEGOBATMAN 0x00aca208
extern i32 g_unk00aca208;
extern i32 HIGHGAMEOBJECT;
extern CHARCONTEXTINFO *CInfo;
struct GAMECAMERA_s;
// GLOBAL: LEGOBATMAN 0x009c5b30
extern f32 g_unk009c5b30;
// GLOBAL: LEGOBATMAN 0x009c5b34
extern f32 g_unk009c5b34;
extern i32 g_unk00960574;
extern i32 g_unk00ab0938;
extern i32 FreePlay;

// GLOBAL: LEGOBATMAN 0x009cb0cc
extern f32 g_unk009cb0cc;
// GLOBAL: LEGOBATMAN 0x00942e38
extern f32 g_unk00942e38;
// GLOBAL: LEGOBATMAN 0x00942e3c
extern f32 g_unk00942e3c;
// GLOBAL: LEGOBATMAN 0x009cca68
extern i32 g_unk009cca68;
extern char *g_unk00936e6c[5];
// GLOBAL: LEGOBATMAN 0x00960c98
extern ADDGAMEMSG AddGameMsg_Default;
// GLOBAL: LEGOBATMAN 0x009c9f58
extern GameObject_s *g_unk009c9f58;
// GLOBAL: LEGOBATMAN 0x009c9f5c
extern GameObject_s *g_unk009c9f5c;
// GLOBAL: LEGOBATMAN 0x009c9f60
extern f32 g_unk009c9f60;
// GLOBAL: LEGOBATMAN 0x009c9f64
extern i32 g_unk009c9f64;
struct Unk62c8e0Rgb;
extern Unk62c8e0Rgb g_unk00960694[];
typedef struct MISSIONSYS_s MISSIONSYS;
extern MISSIONSYS *MissionSys;
extern f32 FRAMETIME;

struct RUMBLE_PACKET_RESOURCE;
struct Obj005dfad0;
void RegenerateHearts(Obj005dfad0 *obj);
f32 SeekLinearF(f32 current, f32 target, f32 rate);
void Player_ToggleCharacter(GameObject_s *object, i32 direction, i32 sound);
struct Unk_WorldInfo5220Entry;
Unk_WorldInfo5220Entry *GizmoPickups_Collide(WORLDINFO_s *world,
                                             GameObject_s *object, i32 unused);
struct nugscn_s;
i16 NuPortalWhichRoom(nugscn_s *scene, nuvec_s *position);
struct Unk4b7950Arg;
struct Unk4d9290;
struct LgoObj;
struct TechnoFlagView;
struct TECHNO_s;
struct SOCKSYS_s;
struct SOCKPOSITION_s;
typedef struct MISSIONSYS_s MISSIONSYS;
typedef struct MISSIONDATA_s MISSIONDATA;
MISSIONDATA *Mission_Active(MISSIONSYS *ms);
void FUN_004b7950(Unk4b7950Arg *self);
void SetPlayer(void);
void FUN_00449ff0(void);
void GameAntinode_Update(void *sys);
TECHNO_s *Technos_FindControllingTechno(GameObject_s *object);
void SetFlicker(GameObject_s *object, f32 duration);
void MovePlayer_NETWORK(GameObject_s *object);
void MovePlayer(GameObject_s *object);
void FUN_0041f150(GameObject_s *object);
void PowerupTimerTick(char *object);
void Jump_AvgPlayerValue(void);
void TerrainPlayer(GameObject_s *object);
void FUN_00424090(char *object);
void FUN_004b8eb0(GameObject_s *object);
void FUN_004cff80(GameObject_s *object);
void FUN_004d9290(GameObject_s *object);
void GameObjectOrigin(GameObject_s *object);
void UpdateLastSafePosition(GameObject_s *object);
void ReleaseTakeOver(GameObject_s *object, i32 unk);
i32 KillGameObject(GameObject_s *obj, i32 a, i32 b);
void ScaleGameObject(GameObject_s *object);
void GameObjectDimensions(GameObject_s *object);
u32 Techno_GetFlag25(TechnoFlagView *t);
void AddSurfaceRipples(GameObject_s *object);
void FUN_00439850(char *object);
void NuCameraTransformScreenClip(NUVEC *screen, NUVEC *world, i32 count,
                                 NUMTX *matrix);
void FUN_0041eb50(GameObject_s *object);
void Doors_Check(WORLDINFO_s *world, GameObject_s *object);
i32 FUN_004de700(char *object);
void UpdateCoinPacket(COINPACKET_s *packet, i32 active, i32 player_index);
void ResetCoinPacket(COINPACKET_s *packet);
void UpdateRumble(RUMBLE_PACKET_RESOURCE *rumble);
struct SOCKROT_s;
void LightGameObject(LgoObj *object, void *lights);
struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG *message);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void GameAudio_PlaySfxById(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void PlaySfx(char *name, nuvec_s *position);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
void RememberPlayerIDs(i32 a, i32 b, i32 c);
i32 TagCode(GameObject_s *to, GameObject_s *from, i32 a, i32 b, i32 c);

#define UGO_GAME(object) ((GameObject_s *)(object))

#define UgoRidePosition(object, position)                                      \
  do {                                                                         \
    i32 locator = (object)->p54->game_character->ride_locator;                 \
    if (locator != -1 && (object)->p50->points_of_interest[locator] != 0)      \
      *(position) = *(nuvec_s *)&(object)->locator_matrices[locator].m30;      \
    else                                                                       \
      *(position) = (object)->upper_position;                                  \
  } while (0)

static void Unk_00443b90(void);

// FUNCTION: LEGOBATMAN 0x00441740
void UpdateGameObjects(WORLDINFO_s *world) {
  if (0) {
    // Called somewhere in this object and optimised out; where isn't known.
    Unk_00443b90();
  }
  nuvec_s position;
  nuvec_s delta;
  ADDGAMEMSG message;
  char text[128];
  GameObject_s *object;
  f32 frame_time;
  i32 i;
  i32 first = 0;
  i32 second = 0;

  for (i = 0; i < 8; i++) {
    if (Player[i] != 0 &&
        (((GameObject_s *)Player[i])->p54->game_character->flags13c &
         0x1000000)) {
      if (((GameObject_s *)Player[i])
              ->p54->game_character->transformatron_type == g_unk009ce749)
        first = 1;
      else if (((GameObject_s *)Player[i])
                   ->p54->game_character->transformatron_type == g_unk009ce74a)
        second = 1;
      break;
    }
  }
  if (first) {
    if (g_unk00ab3708 < 1.0f) {
      g_unk00ab3708 += FRAMETIME;
      if (g_unk00ab3708 > 1.0f)
        g_unk00ab3708 = 1.0f;
    }
  } else if (g_unk00ab3708 > 0.0f) {
    g_unk00ab3708 -= FRAMETIME;
    if (g_unk00ab3708 < 0.0f)
      g_unk00ab3708 = 0.0f;
  }
  if (second) {
    if (g_unk00ab370c < 1.0f) {
      g_unk00ab370c += FRAMETIME;
      if (g_unk00ab370c > 1.0f)
        g_unk00ab370c = 1.0f;
    }
  } else if (g_unk00ab370c > 0.0f) {
    g_unk00ab370c -= FRAMETIME;
    if (g_unk00ab370c < 0.0f)
      g_unk00ab370c = 0.0f;
  }
  g_unk00acb6b4[0] = g_unk00acb6b4[1] = 0.0f;

  SetPlayer();
  g_unk0093af74 = 1.0f;
  g_unk009cf40c = 0;
  if (Cheat_IsOn(&g_unk00936f10[CHEAT_ADAPTIVEDIFFICULTY])) {
    i32 setting = g_unk00936e68[(*(i32 *)&adaptivedifficulty)][3];
    if (setting == 1)
      g_unk0093af74 *= 0.5;
    else if (setting == -1)
      g_unk0093af74 *= 2.0;
  }
  g_unk009657e0 = SeekLinearF(g_unk009657e0,
                              (f32)(qrand() * (1.0f / 65535.0f) * 0.5 + 0.75),
                              (f32)(FRAMETIME * 2.0));
  if (g_unk009657e0 == g_unk009657e4)
    g_unk009657e4 = (f32)(qrand() * (1.0f / 65535.0f) * 0.5 + 0.75);
  g_unk00aca208 = 0;

  object = Obj;
  for (i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
    if (!object->b1fc_0 || !object->is_character)
      continue;
    if (object->b1414_6 != 0)
      object->ai_elapsed_time = 0.0f;
    object->ai_elapsed_time += FRAMETIME;
    u32 interval = 1;
    if (g_unk0093ae58 != 0 && object->creature) {
      if (object->sees_hidden || object->no_time_based_update ||
          (CInfo[object->character_context].flags & 0x200) ||
          object->supporting_platform_id != -1) {
        interval = 1;
      } else if (object->p1158 != 0 && object->character_context == 0x3b) {
        interval = 1;
      } else if (Technos_FindControllingTechno(UGO_GAME(object)) != 0) {
        interval = 1;
      } else if (object->active_trigger_set != 0 &&
                 (object->active_trigger_set->flags & 2)) {
        interval = 1;
      } else if (object->group != 0 && (object->group->flags & 8)) {
        interval = 1;
      } else if (world->rooms_visible_ptr[object->room] == 0 ||
                 object->b254 == 0) {
        interval = 10;
      } else if (object->ground_flags == 0) {
        interval = 1;
      } else {
        f32 distance = NuVecDistSqr(&object->collision_position,
                                    &GameCam->position, &delta);
        for (i32 tier = 0; tier < 4; ++tier) {
          if (object->p54->game_character->ai_update_interval[tier] == 0)
            break;
          if (object->p54->game_character->ai_update_distance[tier] *
                  object->p54->game_character->ai_update_distance[tier] <
              distance) {
            interval = object->p54->game_character->ai_update_interval[tier];
            break;
          }
        }
      }
    }
    if (interval == 1)
      object->b1414_7 = 1;
    else
      object->b1414_7 = 0;
    if ((object->object_id + GameTimer.update_count) % interval == 0) {
      object->b1414_6 = 1;
      if (object->creature && !object->network_controlled)
        object->position = object->saved_position;
    } else {
      object->b1414_6 = 0;
    }
  }

  GameAntinode_Update(*(void **)((u8 *)world + 0x5280));
  FUN_00449ff0();

  object = Obj;
  for (i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
    if (!object->b1fc_0 || !object->is_character || !object->creature)
      continue;
    object->jumping = object->character_context == 0;
    object->flicker_time -= FRAMETIME;
    if (object->flicker_time < -1.0f)
      SetFlicker(UGO_GAME(object), 0.0f);
    {
      if (object->f11d0 > 0.0f)
        object->f11d0 -= FRAMETIME;
      if (object->f11f4 > 0.0f)
        object->f11f4 -= FRAMETIME;
      if (object->f11f8 > 0.0f)
        object->f11f8 -= FRAMETIME;
      if (object->f11fc > 0.0f)
        object->f11fc -= FRAMETIME;
      if (object->f1200 > 0.0f)
        object->f1200 -= FRAMETIME;
    }
    object->seek_scale133c = 1.0f;
    if (object->network_controlled) {
      MovePlayer_NETWORK(UGO_GAME(object));
    } else if (object->b1414_6 != 0) {
      frame_time = FRAMETIME;
      FRAMETIME = object->ai_elapsed_time;
      object->update_skipped = 0;
      if (object->f1534 > 0.0f)
        object->f1534 -= FRAMETIME;
      object->powerup_time = 0.0f;
      {
        if (object->move_callback != 0)
          object->move_callback(UGO_GAME(object));
        else if (object->movement_spline != 0)
          FUN_0041f150(UGO_GAME(object));
        else
          MovePlayer(UGO_GAME(object));
      }
      {
        if (object->portal_enabled && !object->b1fc_2) {
          object->room = -1;
          if (object->portal_update_room && world->current_gscn != 0)
            object->room = NuPortalWhichRoom((nugscn_s *)world->current_gscn,
                                             &object->collision_position);
        }
      }
      FRAMETIME = frame_time;
    }
    if (object->p54->game_character->hover_fall_mode == 5) {
      if (object->b254 != 0) {
        if (!object->b1414_11 && g_unk009c5b30 <= 0.0f) {
          PlaySfx("veh_tie_by", &object->collision_position);
          g_unk009c5b30 = (f32)(qrand() * (1.0f / 65535.0f) * 0.5 + 0.5);
        }
      } else if (object->b1414_11 && g_unk009c5b34 <= 0.0f) {
        PlaySfx("veh_tie_by", &object->collision_position);
        g_unk009c5b34 = (f32)(qrand() * (1.0f / 65535.0f) * 0.5 + 0.5);
      }
    }
    if ((i16)object->looping_sfx >= 0)
      GameAudio_PlaySfxById((i16)object->looping_sfx,
                            &object->collision_position, 0, 0);
  }

  for (i = 0; i < 8; i++) {
    object = (GameObject_s *)Player[i];
    if (object == 0 || !object->b1fc_0 || !object->is_character)
      continue;
    object->update_skipped = VehicleArea != 0 && g_unk00ab0938 != 0 &&
                             (object->b24c == 0 || object->b24c == 1) &&
                             !object->player_active;
    if (object->f120c > 0.0f)
      object->f120c -= FRAMETIME;
    if (object->f9e8 > 0.0f)
      object->f9e8 -= FRAMETIME;
    if (object->f1534 > 0.0f)
      object->f1534 -= FRAMETIME;
    PowerupTimerTick((char *)object);
    if (object->player_active &&
        (object->powerup_time > 0.0f || Cheats_CheckFlags(0x1000) ||
         object->p54->game_character->b14c_25))
      RegenerateHearts((Obj005dfad0 *)object);
    object->b1414_30 = 0;
    if (object->seek_scale133c < 1.0f)
      object->seek_scale133c =
          SeekLinearF(object->seek_scale133c, 1.0f, FRAMETIME);
    f32 decay = 1.0f;
    if (object->flicker_time > 0.0f && object->player_active &&
        Cheat_IsOn(&g_unk00936f10[CHEAT_ADAPTIVEDIFFICULTY])) {
      i32 setting = g_unk00936e68[(*(i32 *)&adaptivedifficulty)][2];
      if (setting == 1)
        decay = 2.0f;
      else if (setting == -1)
        decay = 0.5f;
    }
    object->flicker_time -= FRAMETIME * decay;
    if (object->flicker_time < -1.0f)
      SetFlicker(UGO_GAME(object), 0.0f);
    {
      if (object->f11d0 > 0.0f)
        object->f11d0 -= FRAMETIME;
      if (object->f11f4 > 0.0f)
        object->f11f4 -= FRAMETIME;
      if (object->f11f8 > 0.0f)
        object->f11f8 -= FRAMETIME;
      if (object->f11fc > 0.0f)
        object->f11fc -= FRAMETIME;
      if (object->f1200 > 0.0f)
        object->f1200 -= FRAMETIME;
    }
    object->jumping = object->character_context == 0;
    if (object->network_controlled) {
      MovePlayer_NETWORK(UGO_GAME(object));
    } else {
      if (object->player_active) {
        if (object->p112c->pad != 0) {
          UpdateRumble((RUMBLE_PACKET_RESOURCE *)((u8 *)object->p112c + 0x40));
          Player_ToggleCharacter(UGO_GAME(object), 0, 1);
        }
      } else if (FreePlay != 0) {
        Player_ToggleCharacter(UGO_GAME(object), 0, 0);
      }
      {
        if (object->move_callback != 0)
          object->move_callback(UGO_GAME(object));
        else if (object->movement_spline != 0)
          FUN_0041f150(UGO_GAME(object));
        else
          MovePlayer(UGO_GAME(object));
      }
    }
    {
      if (object->portal_enabled && !object->b1fc_2) {
        object->room = -1;
        if (object->portal_update_room && world->current_gscn != 0)
          object->room = NuPortalWhichRoom((nugscn_s *)world->current_gscn,
                                           &object->collision_position);
      }
    }
  }
  g_unk009cb0cc = -1000.0f;
  Jump_AvgPlayerValue();

  object = Obj;
  for (i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
    if (object->b1fc_0 && object->is_character && object->creature) {
      if (!object->b1418_16) {
        if (object->b1414_6 != 0) {
          frame_time = FRAMETIME;
          FRAMETIME = object->ai_elapsed_time;
          {
            TerrainPlayer(UGO_GAME(object));
            object->saved_position = object->position;
            object->f1614 =
                NuFdiv(object->position.y - object->start_position.y,
                       object->ai_elapsed_time);
          }
          FRAMETIME = frame_time;
        } else {
          FUN_004b8eb0(UGO_GAME(object));
          FUN_004cff80(UGO_GAME(object));
          FUN_004d9290(object);
          if (!object->network_controlled) {
            object->position.x += object->velocity.x * FRAMETIME;
            object->position.y += object->f1614 * FRAMETIME;
            object->position.z += object->velocity.z * FRAMETIME;
          } else {
            GameObjectOrigin(UGO_GAME(object));
          }
        }
      }
      FUN_00424090((char *)object);
      object->context_target_position = 0;
      if (world->sock_sys != 0 && object->b140c_18) {
        ComplexSockPosition(world->sock_sys, &object->position,
                            object->sock_position.sock_index,
                            object->sock_position.segment,
                            &object->sock_position);
        ComplexSockAngles(&object->sock_angles);
      } else {
        object->sock_position.segment = -1;
        object->sock_position.sock_index = -1;
      }
      if (VehicleArea == 0 && object->character_context == g_unk00960574 &&
          (object->p54->model_flags & 0x2000) &&
          !(object->p54->game_character->flags14c & 0x6000))
        object->b1414_5 = 1;
      UpdateLastSafePosition(UGO_GAME(object));
      if (VehicleArea == 0 && object->character_context == g_unk00960574 &&
          (object->p54->model_flags & 0x2000) &&
          !(object->p54->game_character->flags14c & 0x6000)) {
        ReleaseTakeOver(UGO_GAME(object), 0);
        KillParts(UGO_GAME(object), -1, -1, 1, 0.0f, 0, 0, 0.0f);
        KillGameObject(UGO_GAME(object), 2, 0);
      }
      {
        object->f152c = object->b257 == 1
                            ? 1.0f - object->f153c / object->death_delay
                            : 1.0f;
        if (object->scale_override != 1000000000.0f)
          object->f152c = object->scale_override;
        object->scale = object->p54->model_scale * object->f152c;
        ScaleGameObject(UGO_GAME(object));
        GameObjectDimensions(UGO_GAME(object));
      }
      if (object->b257 == 0 &&
          (object->character_context != 0x2b &&
           !(object->character_context == 0xf && object->context_phase == 1) &&
           !(object->character_context == 0x68 &&
             object->context_phase == 1)) &&
          Techno_GetFlag25((TechnoFlagView *)object))
        GizmoPickups_Collide(world, UGO_GAME(object), 1);
      AddSurfaceRipples(UGO_GAME(object));
      {
        if (object->b15c1 < 0xff)
          object->b15c1++;
        NuCameraTransformScreenClip((nuvec_s *)&object->camera_screen_position,
                                    (nuvec_s *)&object->collision_position, 1,
                                    0);
        FUN_0043d6a0((Unk43d6a0Obj *)object);
      }
    }
    object->flags140c &= ~0x1f;
    if (object->f13e4 > 0.0f)
      object->f13e4 -= FRAMETIME;
  }

  g_unk00942e38 = 0.0f;
  for (i = 0; i < 8; i++) {
    object = (GameObject_s *)Player[i];
    if (object == 0 || !object->b1fc_0 || !object->is_character)
      continue;
    if (VehicleArea != 0 || (object->p54->model_flags & 0x2000)) {
      object->reset_velocity = object->velocity;
      object->f1284 =
          NuFsqrt(object->reset_velocity.x * object->reset_velocity.x +
                  object->reset_velocity.y * object->reset_velocity.y +
                  object->reset_velocity.z * object->reset_velocity.z);
    }
    if (!object->b1418_16) {
      TerrainPlayer(UGO_GAME(object));
      object->saved_position = object->position;
      object->f1614 = NuFdiv(object->position.y - object->start_position.y,
                             object->ai_elapsed_time);
    }
    FUN_00424090((char *)object);
    object->context_target_position = 0;
    if (VehicleArea != 0 || (object->p54->model_flags & 0x2000))
      object->f1288 = NuFsqrt(object->velocity.x * object->velocity.x +
                              object->velocity.y * object->velocity.y +
                              object->velocity.z * object->velocity.z);
    if (object->previous_sock != 0)
      *object->previous_sock = object->sock_position;
    if (world->sock_sys != 0 && (object->player_active || VehicleArea != 0)) {
      ComplexSockPosition(
          world->sock_sys, &object->position, object->sock_position.sock_index,
          object->sock_position.segment, &object->sock_position);
      ComplexSockAngles(&object->sock_angles);
    } else {
      object->sock_position.segment = -1;
      object->sock_position.sock_index = -1;
      if (object->previous_sock != 0) {
        object->previous_sock->segment = -1;
        object->previous_sock->sock_index = -1;
      }
    }
    if (object == (GameObject_s *)Player[0]) {
      if (object->sock_position.sock_index != -1)
        g_unk00942e38 =
            *(f32 *)(*(u8 **)world->sock_sys +
                     object->sock_position.sock_index * 0x184 + 0x70);
      g_unk00942e3c = g_unk00942e38;
      if (g_unk009cb0cc != -1000.0f)
        g_unk00942e38 = g_unk009cb0cc;
    }
    if (VehicleArea == 0 && object->character_context == g_unk00960574 &&
        (object->p54->model_flags & 0x2000) &&
        !(object->p54->game_character->flags14c & 0x6000))
      object->b1414_5 = 1;
    UpdateLastSafePosition(UGO_GAME(object));
    if (VehicleArea == 0 && object->character_context == g_unk00960574 &&
        (object->p54->model_flags & 0x2000) &&
        !(object->p54->game_character->flags14c & 0x6000)) {
      ReleaseTakeOver(UGO_GAME(object), 0);
      KillParts(UGO_GAME(object), -1, -1, 1, 0.0f, 0, 0, 0.0f);
      KillGameObject(UGO_GAME(object), 2, 0);
    }
    if (object->sock_position.sock_index != -1) {
      plr_lastpos = object->start_position;
      if (object->previous_sock != 0 && object->previous_sock->sock_index == -1)
        *object->previous_sock = object->sock_position;
    } else {
      plr_lastpos = object->position;
    }
    FUN_0041eb50(UGO_GAME(object));
    Doors_Check(world, UGO_GAME(object));
    {
      object->f152c =
          object->b257 == 1 ? 1.0f - object->f153c / object->death_delay : 1.0f;
      if (object->scale_override != 1000000000.0f)
        object->f152c = object->scale_override;
      object->scale = object->p54->model_scale * object->f152c;
      ScaleGameObject(UGO_GAME(object));
      GameObjectDimensions(UGO_GAME(object));
    }
    if (object->player_active && FadeSys.fade == 0.0f &&
        FUN_004de700((char *)object))
      g_unk009cca68 |= 1 << object->b24c;
    UpdateCoinPacket(object->coin_packet, object->player_active, object->b24c);
    if (object->player_active && object->b257 == 0 &&
        (object->character_context != 0x2b &&
         !(object->character_context == 0xf && object->context_phase == 1) &&
         !(object->character_context == 0x68 && object->context_phase == 1)))
      GizmoPickups_Collide(world, UGO_GAME(object), 1);
    else
      ResetCoinPacket(object->coin_packet);
    AddSurfaceRipples(UGO_GAME(object));
    FUN_00439850((char *)object);
    {
      if (object->b15c1 < 0xff)
        object->b15c1++;
      NuCameraTransformScreenClip((nuvec_s *)&object->camera_screen_position,
                                  (nuvec_s *)&object->collision_position, 1, 0);
      FUN_0043d6a0((Unk43d6a0Obj *)object);
    }
  }

  i32 start;
  if (MainFrameCounters.third_frame == -1)
    start = 0;
  else
    start = MainFrameCounters.third_frame * HIGHGAMEOBJECT / 3;
  object = Obj;
  for (i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
    if (world->rooms_visible_ptr[object->room] == 0 || !object->b1fc_0 ||
        !object->is_character)
      continue;
    f32 target = object->b1310_1 ? 1.0f : 0.0f;
    object->f1260 = SeekLinearF(object->f1260, target, FRAMETIME + FRAMETIME);
    if (object->b254 == 0)
      continue;
    if (i >= start && i < HIGHGAMEOBJECT)
      LightGameObject((LgoObj *)object, (void *)world->rtl_set);
    if (object->f1260 > 0.0f) {
      UgoRidePosition(object, &position);
      f32 arrow_offset = (f32)(object->height * 0.5);
      if (arrow_offset < (f64)0.21f)
        arrow_offset = 0.21f;
      position.y += arrow_offset;
      u8 id = object->object_id & 7;
      u16 phase_base = (u16)(id << 13);
      arrow_offset = (f32)(object->radius * (f64)0.05f);
      position.x = NuSinApprox((u16)(i32)(NuFmod(GameTimer.time_elapsed, 1.5f) /
                                          1.5 * 65536.0) +
                               phase_base) *
                       arrow_offset +
                   position.x;
      position.y =
          NuSinApprox((u16)(i32)(NuFmod(GameTimer.time_elapsed, 1.174f) /
                                 (f64)1.174f * 65536.0) +
                      phase_base) *
              (arrow_offset * 0.75) +
          position.y;
      position.z =
          NuSinApprox((u16)(i32)(NuFmod(GameTimer.time_elapsed, 1.259f) /
                                 (f64)1.259f * 65536.0) +
                      phase_base) *
              arrow_offset +
          position.z;
      NuStrCpy(text, g_unk00936e6c[1]);
      message = AddGameMsg_Default;
      message.scale = g_unk0093ae60;
      message.text = text;
      message.position = &position;
      message.alpha =
          (u8)(i32)((NuSinApprox(
                         (u16)(i32)(NuFmod(GameTimer.time_elapsed_mod_seconds,
                                           0.5f) *
                                    2.0 * 65536.0)) *
                         24.0 +
                     104.0) *
                    object->f1260);
      message.flags = 0x1083;
      message.b4f = 4;
      AddGameMsg(&message);
    }
  }
  CollideGameObjects(world);

  if (g_unk009c9f64 != 0) {
    i32 result = 0;
    GameObject_s *to = g_unk009c9f58;
    GameObject_s *from;
    if (to != 0 && (from = g_unk009c9f5c) != 0 && to != from && to->b1fc_0 &&
        to->is_character && to->b257 == 0 && !(to->tag_flags & 2) &&
        from->b1fc_0 && from->is_character && from->b257 == 0 &&
        !(from->tag_flags & 2)) {
      result = TagCode(UGO_GAME(to), UGO_GAME(from), 0, 0, 1);
      if (result == 1) {
        GameAudio_PlaySfx(0x33, &(g_unk009c9f58)->collision_position, 0, 0);
        GameCam_Blend(GameCam, 0.5f, 0.0f, 1);
        RememberPlayerIDs(
            0, Player[0] != 0 ? ((GameObject_s *)Player[0])->character_id : -1,
            Player[1] != 0 ? ((GameObject_s *)Player[1])->character_id : -1);
        (g_unk009c9f58)->f120c = 2.0f;
        (g_unk009c9f5c)->f120c = 2.0f;
      }
    }
    if (result != 2) {
      g_unk009c9f58 = 0;
      g_unk009c9f60 = 0.0f;
      g_unk009c9f5c = 0;
      g_unk009c9f64 = 0;
    }
  } else if (g_unk009c9f60 > 0.0f) {
    g_unk009c9f60 -= FRAMETIME;
    if (g_unk009c9f60 < 0.0f || g_unk009c9f58 == 0 || g_unk009c9f5c == 0 ||
        !(g_unk009c9f58)->b1fc_0 || !(g_unk009c9f58)->is_character ||
        (g_unk009c9f58)->b257 != 0 || ((g_unk009c9f58)->tag_flags & 2) ||
        !(g_unk009c9f5c)->b1fc_0 || !(g_unk009c9f5c)->is_character ||
        (g_unk009c9f5c)->b257 != 0 || ((g_unk009c9f5c)->tag_flags & 2)) {
      g_unk009c9f60 = 0.0f;
      g_unk009c9f58 = 0;
      g_unk009c9f5c = 0;
      g_unk009c9f64 = 0;
    }
  }

  i32 show[2];
  show[0] = show[1] = 0;
  if ((g_unk00ab0938 != 0 ||
       (WORLD->area != 0 &&
        ((*(u32 *)((u8 *)WORLD->area + 0x7c) & 4) | 0x100) == 4)) &&
      Player[0] != 0 && ((GameObject_s *)Player[0])->player_active &&
      Player[1] != 0 && ((GameObject_s *)Player[1])->player_active) {
    show[0] = show[1] = 1;
  }
  for (i = 0; i < 2; ++i) {
    object = (GameObject_s *)Player[i];
    if (object == 0 || show[i] == 0 || object->b257 != 0)
      continue;
    if (object->f120c > 0.0f && g_unk00ab0938 == 0)
      continue;
    if (show[i] == 2) {
      UgoRidePosition(object, &position);
      position.y = (f32)(object->height * 0.5 + position.y);
    } else {
      position.x = object->collision_position.x;
      position.y = (f32)(object->height * 1.5 + object->collision_position.y);
      position.z = object->collision_position.z;
    }
    message = AddGameMsg_Default;
    message.scale = 0.666f;
    message.text = g_unk00936e6c[1];
    message.position = &position;
    message.red = ((u8(*)[3])g_unk00960694)[i][0];
    message.green = ((u8(*)[3])g_unk00960694)[i][1];
    message.blue = ((u8(*)[3])g_unk00960694)[i][2];
    u16 phase = (u16)(i32)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) *
                           2.0 * 65536.0);
    message.alpha = (u8)(i32)(NuSinApprox(phase) * 48.0 + 80.0);
    message.flags = 0x83;
    message.b4f = 4;
    AddGameMsg(&message);
  }
  if (MissionSys != 0 && Mission_Active(MissionSys) != 0 &&
      *(i32 *)((u8 *)MissionSys + 4) != 0)
    FUN_004b7950((Unk4b7950Arg *)MissionSys);
}

// FUNCTION: LEGOBATMAN 0x00443b90
static void Unk_00443b90(void) {}

// GLOBAL: LEGOBATMAN 0x00960308
extern i32 pause_i_pad;
// GLOBAL: LEGOBATMAN 0x00960480
extern i32 g_unk00960480;
// GLOBAL: LEGOBATMAN 0x009604a8
extern i32 g_unk009604a8;
// GLOBAL: LEGOBATMAN 0x009604c0
extern i32 g_unk009604c0;
// GLOBAL: LEGOBATMAN 0x009604e0
extern i32 g_unk009604e0;
// GLOBAL: LEGOBATMAN 0x009604fc
extern i32 LEGOCONTEXT_SUPERCARRY;
// GLOBAL: LEGOBATMAN 0x00960514
extern i32 g_unk00960514;
// GLOBAL: LEGOBATMAN 0x00960518
extern i32 g_unk00960518;
// GLOBAL: LEGOBATMAN 0x00960528
extern i32 LEGOCONTEXT_SPECIALMOVE;
// GLOBAL: LEGOBATMAN 0x00960574
extern i32 g_unk00960574;
// GLOBAL: LEGOBATMAN 0x0096058c
extern i32 g_unk0096058c;

#include "../gameapi/sfx_unk.h"
#include "move_unk.h"

extern i32 g_unk0093ae64;

// GLOBAL: LEGOBATMAN 0x0093a4c4
extern i32 g_unk0093a4c4[2];

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0043a820
static f32 NuFdiv(f32 a, f32 b);

// Body in nutrig_unk.h: a static that every user TU gets its own copy of.
// FUNCTION: LEGOBATMAN 0x0043a870
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0043a930
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0043a950
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

i32 FindGameDebris(APIDEBRISSYS_s *page, char *name);
i32 AddGameDebris(APIDEBRISSYS_s *page, i32 id, nuvec_s *pos);
i32 PARTLookupType(char *name);
i32 AddFiniteShotPART(i32 effect, nuvec_s *position, i32 count);
void GameCam_Judder(GAMECAMERA_s *cam, f32 amount, i32 a, nuvec_s *pos);
void NewRumbleAllPlayers(f32 a, f32 b, i32 c, i32 d);

// FUNCTION: LEGOBATMAN 0x0043a980
void CreatureCrate_Stop(PART_s *part) {
  GameObject_s *obj = part->owner;
  if (obj) {
    i16 debris = FindGameDebris(WORLD->debris_sys, "CRATE_POP");
    if (debris != -1)
      AddGameDebris(WORLD->debris_sys, debris, &part->position);
    i32 type = PARTLookupType("CRATE_PART");
    if (type != -1)
      AddFiniteShotPART(type, &part->position, 1);
    obj->flags1fc |= 0x1000;
    obj->b3ce = 2;
    GameAudio_PlaySfx(0x83, &part->position, 0, 0);
    GameCam_Judder(GameCam, 0.1f, 0, 0);
    NewRumbleAllPlayers(0.0f, 0.0f, 2, 0);
  }
}

struct CC_Part_s {
  u8 pad0[0x1b4];
  u32 f1b4;
  u8 pad1b8[0x1d8 - 0x1b8];
  u32 f1d8;
  u8 pad1dc[0x21c - 0x1dc];
  f32 f21c;
  u8 pad220[0x228 - 0x220];
  u32 f228;
};

// FUNCTION: LEGOBATMAN 0x0043aa90
void FUN_0043aa90(CC_Part_s *part, f32 elapsed) {
  part->f21c -= elapsed;
  if (part->f21c <= 0.0f) {
    part->f1b4 = 0;
    part->f1d8 = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0043aae0
i32 FUN_0043aae0(CC_Part_s *part) {
  if (part->f21c > 0.0f) {
    return 0;
  }
  return 1;
}

struct CC_AddPart_s {
  numtx_s *matrix;
  u32 pad4;
  nuvec_s *velocity;
  void *obj;
  u32 pad10;
  f32 f14;
  f32 f18;
  f32 gravity;
  u32 pad20;
  nuhspecial_s *special;
  u32 pad28;
  u32 flags;
  u32 pad30;
  void *fn34;
  u32 pad38[(0x50 - 0x38) / 4];
  void *fn50;
  u32 pad54;
  void *fn58;
  u32 pad5c[(0x9c - 0x5c) / 4];
  f32 time_step;
  u32 pada0[(0xd8 - 0xa0) / 4];
};
struct CC_Obj_s {
  u8 pad0[0x80];
  nuvec_s v80;
  u8 pad8c[0x1fc - 0x8c];
  u32 f1fc;
  u8 pad200[0x3ce - 0x200];
  u8 b3ce;
};
extern f32 g_unk008514cc;
i32 FUN_0043aae0(CC_Part_s *part);
void FUN_0043aa90(CC_Part_s *part, f32 elapsed);
void CreatureCrate_Stop(PART_s *part);
PART_s *AddPart(AddPartParams *part);
i32 ObjHitObj_Flags(GameObject_s *obj);
int NuSpecialExistsFn(nuhspecial_s *sp);

// FUNCTION: LEGOBATMAN 0x0043ab10
void CreateCrateDebrisPart(CC_Obj_s *obj, f32 y_offset, f32 arg3) {
  if (0) {
    // Something in this object calls these and the call is optimised out: the
    // original has a copy of each. Which function it is isn't known.
    NuFdiv(0, 0);
    NuCosApprox(0);
  }
  nuvec_s velocity = {0.0f, 0.0f, 0.0f};
  numtx_s matrix;
  CC_AddPart_s parameters;
  CC_Part_s *part;
  i32 index = g_unk00936e34 ? 0xb4 : 0xcd;
  if (NuSpecialExistsFn(&WORLD->lev_objs[index].special) == 0) {
    return;
  }
  NuMtxSetTranslation(&matrix, &obj->v80);
  matrix.m31 += y_offset;
  parameters = (*(CC_AddPart_s *)&Default_ADDPART);
  parameters.matrix = &matrix;
  parameters.velocity = &velocity;
  parameters.f14 = 0.1f;
  parameters.f18 = 0.1f;
  parameters.special = &WORLD->lev_objs[index].special;
  parameters.time_step = FRAMETIME;
  parameters.gravity = -2.0f;
  parameters.flags = 0x313;
  parameters.obj = obj;
  parameters.fn58 = (void *)FUN_0043aae0;
  parameters.fn34 = (void *)FUN_0043aa90;
  parameters.fn50 = (void *)CreatureCrate_Stop;
  part = (CC_Part_s *)AddPart((AddPartParams *)&parameters);
  if (part == NULL) {
    return;
  }
  part->f228 = ObjHitObj_Flags((GameObject_s *)obj);
  if (arg3 > 0.0f) {
    part->f21c = arg3;
  } else {
    part->f1b4 = 0;
    part->f1d8 = 0;
    part->f21c = 0.0f;
  }
  obj->f1fc &= ~0x1000;
  obj->b3ce = 3;
}
struct MGO_Area_s {
  u8 pad0[0x40];
};
struct MGO_Creature_s {
  u8 pad0[0x54];
  u8 count; // 0x54
  u8 pad55[0x74 - 0x55];
  MGO_Area_s *activate_area; // 0x74
  u8 pad78[0x84 - 0x78];
  u8 activation_difficulty; // 0x84
  i8 min_respawn_count;     // 0x85
  i8 max_respawn_count;     // 0x86
  u8 activation_type;       // 0x87
  f32 min_respawn_time;     // 0x88
  f32 max_respawn_time;     // 0x8c
  f32 start_stagger;        // 0x90
  u8 pad94[0xa8 - 0x94];
};
struct MGO_Sys_s {
  u8 pad0[0x224];
  MGO_Creature_s *creatures; // 0x224
  u8 pad228[0x244 - 0x228];
  MGO_Area_s *areas; // 0x244
};
// GLOBAL: LEGOBATMAN 0x009c5b58
extern u8 aicreature_sets_alive[16];
// GLOBAL: LEGOBATMAN 0x009cb340
extern i32 g_unk009cb340;
struct GAMESAVE_s;
// GLOBAL: LEGOBATMAN 0x009c59cc
extern GAMESAVE_s *Game_;
// GLOBAL: LEGOBATMAN 0x00966620
extern i32 g_unk00966620;

struct AISYS;
struct AISYS_s;
struct APIOBJECT;
struct AIPACKET;
struct AIPACKET_s;
struct AISCRIPTPROCESS_s;
void AIScriptProcess(AISYS_s *system_, GameObject_s *object,
                     AIPACKET_s *packet_, AISCRIPTPROCESS_s *processor,
                     f32 elapsed);
void AISysGetCharacterPathPos(AISYS_s *system, GameObject_s *obj,
                              AIPACKET_s *packet, i32 checks, i32 ground);
void ResetAICreature(GameObject_s *object, AISYS_s *system);
void ResetPlayerMoves(GameObject_s *object);
void AiClear144(void *p);
void FreeTorpedoPacket(TORPEDOPACKET_s **packet);
void RemoveGameObject(GameObject_s *object, i32 unused);
void SetToLastSafePos(GameObject_s *object);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32);
struct Vec3_004a3fc0;
struct Obj_004a3fc0;
void Obj_GetSlotPos_004a3fc0(Obj_004a3fc0 *o, nuvec_s *out);
void PlaySfx(char *name, struct nuvec_s *position);
void TakeOverGameObject(struct GameObject_s *rider,
                        struct GameObject_s *vehicle, i32 blend_camera,
                        i32 immediate);

#define MGO_SYS ((MGO_Sys_s *)WORLD->aisys)

// FUNCTION: LEGOBATMAN 0x0043acd0
void FUN_0043acd0(void) {
  i32 i;
  i32 j;
  GameObject_s *object = Obj;
  memset(aicreature_sets_alive, 0, sizeof(aicreature_sets_alive));
  for (i = 0; i < HIGHGAMEOBJECT; ++i) {
    GameObject_s *candidate = &object[i];
    if ((candidate->flags1fc & 0x1000) != 0 && candidate->b257 == 0 &&
        candidate->creature_set != 0)
      ++aicreature_sets_alive[candidate->creature_set - 1];
  }
  for (i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
    if ((object->flags1fc & 1) == 0)
      continue;
    if ((object->flags1f8 & 0x40000) == 0) {
      if ((object->flags1fc & 0x1000) == 0) {
        if (object->b3c8 == 0xff) {
          if (object->b3ce == 1) {
            object->spawn_delay -= FRAMETIME;
            if (object->spawn_delay <= 0.0f) {
              object->flags1fc |= 0x1000;
              object->spawn_delay = 0.0f;
              object->b3ce = 2;
            }
          } else if (object->b3ce != 3) {
            if ((object->flags1f8 & 0x4000) == 0) {
              {
                if (object->group) {
                  i32 alive = 0;
                  i32 j;
                  for (j = 0; j < 4; ++j) {
                    if (object->group->rows[j].is_alive) {
                      alive = 1;
                      break;
                    }
                  }
                  if (!alive) {
                    AiClear144(object->group);
                  } else {
                    for (j = 0; j < object->group->member_count; ++j) {
                      if (object->group->members[j] == (APIOBJECT_s *)object)
                        object->group->members[j] = 0;
                    }
                  }
                }
                FreeTorpedoPacket(&object->torpedo);
                RemoveGameObject(object, 1);
              }
            } else {
              AIScriptProcess(
                  (AISYS_s *)MGO_SYS, object, (AIPACKET_s *)object->process290,
                  (AISCRIPTPROCESS_s *)object->process290, FRAMETIME);
            }
          }
        } else {
          MGO_Sys_s *system = MGO_SYS;
          MGO_Creature_s *creature = &system->creatures[object->b3c8];
          switch (object->b3ce) {
          case 0:
            switch (creature->activation_type) {
            case 0:
              if (((u8 *)Game_)[1] >= creature->activation_difficulty)
                ResetAICreature(object, (AISYS_s *)system);
              else
                object->b3ce = 4;
              break;
            case 1:
              if (creature->activate_area != 0) {
                if (player != 0) {
                  i32 area = creature->activate_area - system->areas;
                  unsigned __int64 mask = (unsigned __int64)1 << area;
                  if ((player->area_mask & mask) != 0) {
                    if (((u8 *)Game_)[1] >= creature->activation_difficulty) {
                      if (creature->count > 1 &&
                          creature->start_stagger > 0.0f &&
                          object->group_member_index != 0) {
                        object->spawn_delay = (f32)object->group_member_index *
                                              creature->start_stagger;
                        object->b3ce = 1;
                      } else {
                        ResetAICreature(object, (AISYS_s *)system);
                      }
                    } else {
                      object->b3ce = 4;
                    }
                  }
                }
              } else {
                creature->activation_type = 0;
              }
              break;
            case 2:
              if (((u8 *)Game_)[1] >= creature->activation_difficulty)
                AIScriptProcess(
                    (AISYS_s *)system, object, (AIPACKET_s *)object->process290,
                    (AISCRIPTPROCESS_s *)object->process290, FRAMETIME);
              break;
            }
            break;
          case 1: {
            AIGROUP_s *group = object->group;
            if (group != 0 && (group->flags & 2) == 0)
              break;
            i32 alive = 1;
            if (creature->activation_type == 1) {
              if (player == 0 ||
                  (player->area_mask &
                   ((unsigned __int64)1
                    << (i32)(creature->activate_area - system->areas))) == 0 ||
                  ((u8 *)Game_)[1] < creature->activation_difficulty)
                alive = 0;
            }
            if (alive) {
              object->spawn_delay -= FRAMETIME;
              if (object->spawn_delay <= 0.0f) {
                if (group != 0) {
                  void *locator = object->ai_locator;
                  void *respawn_locator = object->respawn_locator;
                  AIGROUP_s *temp49;
                  for (j = 0; j < object->group->member_count; ++j) {
                    if (object->group->members[j] != 0) {
                      GameObject_s *target =
                          (GameObject_s *)object->group->members[j]->obj;
                      target->spawn_delay = 0.0f;
                      target->ai_locator = locator;
                      target->respawn_locator = respawn_locator;
                      ResetAICreature(target, (AISYS_s *)MGO_SYS);
                      if (object->group->leader == 0)
                        object->group->leader = object->group->members[j];
                    }
                  }
                  object->group->flags &= ~8;
                  temp49 = object->group;
                  temp49->flags &= ~4;
                } else {
                  object->spawn_delay = 0.0f;
                  ResetAICreature(object, (AISYS_s *)MGO_SYS);
                }
              }
            } else if (creature->count > 1 && creature->start_stagger > 0.0f) {
              object->spawn_delay =
                  (f32)object->group_member_index * creature->start_stagger;
            }
            break;
          }
          }
        }
      } else if (object->b257 != 0) {
        if (object->tag_callback != 0) {
          object->tag_callback(object);
          object->tag_callback = 0;
        }
        if (object->f1544 > 0.0f) {
          object->f1544 -= FRAMETIME;
          if (object->f1544 <= 0.0f) {
            object->f1544 = 0.0f;
            SetToLastSafePos(object);
            GameObjectOrigin(object);
            object->velocity.x = object->velocity.z = 0.0f;
            object->velocity.y = -0.1f;
            object->movement_angle = object->facing_angle =
                object->movement_facing_angle;
            u32 saved_flags = object->b1fc_13;
            ResetPlayerMoves(object);
            object->b257 = 0;
            object->b1fc_13 = saved_flags;
            object->current_hp = object->hitpoints;
            object->shield_hitpoints =
                *((u8 *)object->p54->game_character + 0x227);
            object->shield_state = 4;
            object->hat = 0;
            if (NuSpecialExistsFn(
                    (nuhspecial_s *)((u8 *)object->p54->game_character + 0x14)))
              object->hat = object->p54;
            object->flags1410 |= 0x800;
            object->character_context = -1;
            if (object->b24c != -1) {
              object->f1534 = 2.5f;
              AddGameDebris(WORLD->debris_sys, g_unk00966620,
                            &object->collision_position);
              if (object->b1fc & 0x80) {
                i32 sfx =
                    (f32)qrand() * (f64)(1.0f / 65535.0f) < 0.5 ? 0x34 : 0x35;
                GameAudio_PlaySfx(sfx, &object->collision_position, 0, 0);
                NewBuzzFrames(object->p112c->pad, 1, 0);
              }
            }
            AISysGetCharacterPathPos((AISYS_s *)WORLD->aisys, object,
                                     (AIPACKET_s *)object->process290, 0xff, 1);
            GameObject_s *vehicle = object->last_takeover;
            if (vehicle != 0 &&
                (vehicle->p1158 == 0 || vehicle->p1158 == object) &&
                (vehicle->flags1fc & 0x1000) != 0 &&
                vehicle->character_context != 0x2b && vehicle->b257 == 0) {
              Obj_GetSlotPos_004a3fc0((Obj_004a3fc0 *)vehicle,
                                      (nuvec_s *)&object->position);
              TakeOverGameObject(object, object->last_takeover, 0, 1);
            }
          }
        } else {
          if ((object->f153c += FRAMETIME) >= object->death_delay) {
            object->f153c = object->death_delay;
            GameObject_s *other = Obj;
            for (j = 0; j < HIGHGAMEOBJECT; ++j, ++other) {
              other->collide_with &= ~object->collide_mask;
              other->awareness &= ~((unsigned __int64)1 << object->object_id);
              other->seen_opponents &=
                  ~((unsigned __int64)1 << object->object_id);
              other->excluded_opponents &=
                  ~((unsigned __int64)1 << object->object_id);
            }
            if ((object->flags1f8 & 0x4000) != 0) {
              if ((object->flags1f8 & 0x400) == 0) {
                object->f1544 = 2.0f;
              } else {
                MGO_Creature_s *creature = &MGO_SYS->creatures[object->b3c8];
                u32 persistent = object->respawnable;
                u32 respawn = object->respawn_at_origin;
                if (!persistent) {
                  u32 limit;
                  if (creature->max_respawn_count != -1 &&
                      object->respawn_locator == 0) {
                    limit = creature->min_respawn_count +
                            (((u8 *)Game_)[1] - 1) *
                                (creature->max_respawn_count -
                                 creature->min_respawn_count) /
                                9 +
                            1;
                  } else {
                    limit = object->respawn_count + 1;
                  }
                  if (object->respawn_count < limit) {
                    persistent = 1;
                    respawn = 1;
                  }
                }
                if (!persistent) {
                  object->flags1fc &= ~0x1000;
                  object->b3ce = 4;
                } else if (respawn) {
                  object->flags1fc &= ~0x1000;
                  object->b3ce = 1;
                  object->spawn_delay =
                      1.0 - ((f64)((u8 *)Game_)[1] - 1.0) / 9.0;
                  object->spawn_delay =
                      creature->max_respawn_time * object->spawn_delay +
                      creature->min_respawn_time * (1.0f - object->spawn_delay);
                } else {
                  object->f1544 = 1.0f;
                }
              }
            } else if (object->respawnable) {
              object->f1544 = 1.0f;
            } else {
              {
                if (object->group) {
                  i32 alive = 0;
                  i32 j;
                  for (j = 0; j < 4; ++j) {
                    if (object->group->rows[j].is_alive) {
                      alive = 1;
                      break;
                    }
                  }
                  if (!alive) {
                    AiClear144(object->group);
                  } else {
                    for (j = 0; j < object->group->member_count; ++j) {
                      if (object->group->members[j] == (APIOBJECT_s *)object)
                        object->group->members[j] = 0;
                    }
                  }
                }
                FreeTorpedoPacket(&object->torpedo);
                RemoveGameObject(object, 1);
              }
            }
          }
        }
      }
    } else if (g_unk009cb340 != 0 && (object->flags1fc & 0x1000) == 0 &&
               object->b3c8 == 0xff && object->b3ce != 1 && object->b3ce != 3 &&
               (object->flags1f8 & 0x4000) != 0) {
      AIScriptProcess((AISYS_s *)MGO_SYS, object,
                      (AIPACKET_s *)object->process290,
                      (AISCRIPTPROCESS_s *)object->process290, FRAMETIME);
    }
  }
}

// KillGameObject's own types: LB1 offsets only.
struct DETWORLD_s;
struct LightingWorld_s;
struct SnakeObject_s;
struct GRAPPLE;
struct Unk006be0e0Proc;
// GLOBAL: LEGOBATMAN 0x00aca418
extern i32 g_unk00aca418;
// GLOBAL: LEGOBATMAN 0x009ca95c
extern i32 g_unk009ca95c;
// GLOBAL: LEGOBATMAN 0x009363fc
extern i16 id_POISONBATTRAP;
// GLOBAL: LEGOBATMAN 0x009652cc
extern f32 AreaPickupScale;
// GLOBAL: LEGOBATMAN 0x009c5a14
extern f32 g_unk009c5a14;
// GLOBAL: LEGOBATMAN 0x00ab08a0
extern void (*g_unk00ab08a0)(GameObject_s *object);
// GLOBAL: LEGOBATMAN 0x00ac75c0
extern bolt_s Bolt[32];
// GLOBAL: LEGOBATMAN 0x00a361b0
extern PART_s *Part;
// GLOBAL: LEGOBATMAN 0x0095e148
extern i32 MAXPARTS;
void Detonator_Explode(DETWORLD_s *world, DETONATOR_s *det, i32 clear_char);
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
void Unk_00535c90(void);
GRAPPLE_s *DynamicGrapple_Detach(void *object);
void Shards_HandleLostObj(WORLDINFO_s *world, GameObject_s *obj);
void Move_CANNON(GameObject_s *object);
void GameCam_NewShake(GAMECAMERA_s *camera, float amount, float duration,
                      float speed);
EXPLOSION *AddExplosion(nuvec_s *position, float radius, float strength,
                        GameObject_s *object, i32 effect, i32 flags, i32 b);
void PlayDieSfx(GameObject_s *object);
void PlayerRumblePulse(GameObject_s *object);
i32 AddGameDebrisMomentum(APIDEBRISSYS_s *system, i32 type, nuvec_s *position,
                          nuvec_s *emitter_momentum,
                          nuvec_s *particle_momentum);
void AddPartDebris(PARTDEBRISSYS *sys, i32 index, nuvec_s *position);
void BlowUpSnakeBody(SnakeObject_s *object);
void DestroySnakeBody(GameObject_s *object);
void Player_ClearContext(GameObject_s *object, i32 mode);
void Player_ResetContexts(GameObject_s *object);
i32 KillGameObject(GameObject_s *obj, i32 reason, i32 unused);
void AddVariableShotDebrisEffect(i32 effect, nuvec_s *position, i32 count,
                                 i16 z_rotation, i16 y_rotation);
i32 AIScriptSetBaseScriptStateByName(AISCRIPTPROCESS_s *processor, char *name);
i32 qrand(void);
void DebFreeInstantly(i32 *handle);

#define object (obj)
// FUNCTION: LEGOBATMAN 0x0043b970
i32 KillGameObject(GameObject_s *obj, i32 reason, i32 unused) {
  nuvec_s momentum;
  nuvec_s position;
  i32 debris[4];
  i32 requested_reason;
  i32 terminal_kill;
  GameObject_s *rider;
  AIGROUP_s *group;
  GameObject_s *candidate;
  PART_s *part;
  i32 i;
  terminal_kill = 0;
  if (g_unk0093ae64) {
    requested_reason = reason;
    if (reason == 5) {
      reason = 4;
    }
    if (object->b1fc & 0x80) {
      ++g_unk00aca418;
      ++g_unk009ca95c;
    }
    if (object->character_id == id_PENGUIN_BOMB) {
      DETONATOR_s *det = Detonator_FindCharacterDetonator(obj);
      if (det) {
        Detonator_Explode((DETWORLD_s *)WorldInfo_CurrentlyActive(), det, 1);
      }
    }
    ((void (*)(nuvec_s *, i32))Unk_00535c90)(&object->upper_position, 0);
    ((void (*)(nuvec_s *, i32))Unk_00535c90)(&object->collision_position, 0);
    ((void (*)(nuvec_s *, i32))Unk_00535c90)(&object->lower_position, 0);
    DynamicGrapple_Detach(obj);
    Shards_HandleLostObj(WORLD, obj);
    i32 part_debris = -1;
    for (i = 0; i < 4; ++i) {
      debris[i] = -1;
    }
    if (reason != 4) {
      if (object->p54->model_flags & 0x4000000) {
        debris[0] = 0x26;
        debris[1] = 0x27;
        debris[2] = 0x28;
      } else if (*(void **)((u8 *)object->p54 + 0x18) == (void *)Move_CANNON) {
        debris[0] = 0x28;
        debris[1] = 0x3d;
      } else if (*(u8 *)((u8 *)object->p54->game_character + 0x144) & 8) {
        GameCam_NewShake(GameCam, 1.0f, 1.0f, 1.0f);
        NewRumbleAllPlayers(1.0f, 0.1f, 0, 0);
        AddExplosion(&object->collision_position,
                     (f32)((f64)AreaPickupScale * 0.6f), 0.5f, NULL, -1, 0x27,
                     -1);
        if (Cheat_IsOn(&g_unk00936f10[CHEAT_TOWDEATHSTAR])) {
          debris[0] = 0x40;
          debris[1] = 0x41;
          PlaySfx("exp_thermalDet", &object->collision_position);
        } else {
          if (WORLD && WORLD->area && (*(u8 *)((u8 *)WORLD->area + 0x7c) & 4)) {
            debris[0] = 0x6d;
            debris[1] = 0x24;
            debris[2] = 0x7b;
          } else {
            debris[0] = 0x78;
            debris[1] = 0x79;
            debris[2] = 0x7a;
          }
          part_debris = 1;
          PlaySfx("exp_thermalDet", &object->collision_position);
        }
      } else if (object->character_id == id_POISONBATTRAP) {
        GameCam_NewShake(GameCam, 1.0f, 1.0f, 1.0f);
        NewRumbleAllPlayers(0.35f, 0.0f, 2, 0);
        GameAudio_PlaySfx(0x83, &object->collision_position, 0, 0);
      }
      if (object->character_context != 0x2b) {
        PlayDieSfx(obj);
      }
      if (object->b1fc & 0x80) {
        PlayerRumblePulse(obj);
      }
      if (object->p54->model_flags & 0x2000) {
        momentum.x = (f32)((f64)object->velocity.x * 0.5);
        momentum.y = object->velocity.y * 0.5;
        momentum.z = object->velocity.z * 0.5;
      } else {
        momentum = v000;
      }
      for (i = 0; i < 4; ++i) {
        if (debris[i] != -1) {
          if (object->p54->model_flags & 0x2000) {
            AddGameDebrisMomentum(WORLD->debris_sys, debris[i],
                                  &object->collision_position, &momentum,
                                  &momentum);
          } else {
            AddGameDebris(WORLD->debris_sys, debris[i],
                          &object->collision_position);
          }
        }
      }
      if (part_debris != -1) {
        AddPartDebris(*(PARTDEBRISSYS **)((u8 *)WORLD + 0x13c), part_debris,
                      &object->collision_position);
      }
      BlowUpSnakeBody((SnakeObject_s *)obj);
    } else {
      DestroySnakeBody(obj);
    }
    if (object->character_context == 0x2b) {
      object->character_context = -1;
    }
    if (reason == 4) {
      reason = 2;
      terminal_kill = 1;
    }
    if (!(object->p54->model_flags & 0x2000)) {
      object->velocity.x = 0.0f;
      object->velocity.z = 0.0f;
    } else {
      object->velocity.x = (f32)((f64)object->velocity.x * 0.5);
      object->velocity.y = (f32)(0.5 * ((f64)object->velocity.y));
      object->velocity.z = object->velocity.z * 0.5;
    }
    if (reason == 3) {
      reason = 2;
    }
    object->b257 = (u8)reason;
    if (object->current_hp > 0 && requested_reason != 4 &&
        requested_reason != 5) {
      LoseHitPoints(obj, object->current_hp);
    }
    object->current_hp = 0;
    if (object->character_context == 7 || object->weapon_scale_state == 1) {
      object->flags130c |= 0x80000;
    } else if (object->character_context == 6 ||
               object->weapon_scale_state == 2) {
      object->flags130c &= ~0x80000;
    }
    LoseHat(obj);
    rider = object->p1158;
    Player_ClearContext(obj, 1);
    if (rider != NULL && terminal_kill != 0) {
      KillGameObject(rider, 4, 0);
    }
    Player_ResetContexts(obj);
    object->flags1418 &= ~0x4000;
    if (object->b1fc & 0x80) {
      if (object->torpedo != NULL) {
        while (object->torpedo->count > 0) {
          AddVariableShotDebrisEffect(
              *(i32 *)(*(u8 **)((u8 *)WORLD->debris_sys + 8) + 0x2a8),
              &object->torpedo->pickup_positions[object->torpedo->count], 30, 0,
              0);
          --object->torpedo->count;
        }
      }
      GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
      if (!(object->flags1f8 & 0x40000)) {
        if (object->last_takeover != NULL &&
            (object->last_takeover->p1158 == NULL ||
             object->last_takeover->p1158 == object)) {
          Obj_GetSlotPos_004a3fc0((Obj_004a3fc0 *)object->last_takeover,
                                  (nuvec_s *)&position);
          object->saved_position = object->position = object->start_position =
              position;
        } else {
          SetToLastSafePos(obj);
        }
      }
      GameObjectOrigin(obj);
      AISysGetCharacterPathPos((AISYS_s *)MGO_SYS, obj,
                               (AIPACKET_s *)object->process290, 0xff, 1);
    }
    object->f153c = 0.0f;
    if (object->b257 != 2) {
      object->b257 = 1;
    }
    if (object->b257 != 2) {
      object->b257 = 1;
    }
    if (object->b257 == 1) {
      object->start_position = object->position;
    }
    switch ((i8)object->b257) {
    case 2:
      object->death_delay = 0.0f;
      break;
    default:
      object->death_delay = 0.5f;
      break;
    }
    if (object->death_delay <= 0.0f) {
      object->movement_lean_angle = 0;
    }
    if (AIScriptSetBaseScriptStateByName(
            (AISCRIPTPROCESS_s *)object->process290, "BeenKilled")) {
      AIScriptProcess((AISYS_s *)MGO_SYS, object,
                      (AIPACKET_s *)object->process290,
                      (AISCRIPTPROCESS_s *)object->process290, FRAMETIME);
    }
    group = object->group;
    if (group != NULL) {
      group->member_is_alive &=
          ~(u32)((unsigned __int64)1 << object->group_member_index);
      AIROW_s *row = &object->group->rows[object->group_row];
      row->is_alive &=
          ~(u8)((unsigned __int64)1
                << (object->group_member_index -
                    object->group_row * object->group->count_across));
      if (object->group->leader == (APIOBJECT_s *)object) {
        object->group->leader = NULL;
        if (object->group->flags & 4) {
          for (i = object->group->member_count - 1; i >= 0; --i) {
            if (object->group->members[i] != NULL) {
              candidate = (GameObject_s *)object->group->members[i]->obj;
              if (object != candidate && (candidate->flags1fc & 1) != 0 &&
                  (candidate->flags1fc & 0x1000) != 0 && candidate->b257 == 0) {
                object->group->leader = (APIOBJECT_s *)candidate;
                break;
              }
            }
          }
        } else {
          for (i = 0; i < object->group->member_count; ++i) {
            if (object->group->members[i] == NULL) {
              continue;
            }
            candidate = (GameObject_s *)object->group->members[i]->obj;
            if (candidate != NULL) {
              if (object != candidate && (candidate->flags1fc & 1) != 0 &&
                  (candidate->flags1fc & 0x1000) != 0 && candidate->b257 == 0) {
                object->group->leader = (APIOBJECT_s *)candidate;
                break;
              }
            } else {
              object->group->members[i] = NULL;
            }
          }
        }
      }
    }
    object->flags480 &= ~0x1000;
    object->pending_nearest_metric = 1000000000.0f;
    object->pending_opponent_metric = 1000000000.0f;
    object->nearest_opponent = 0;
    object->pending_nearest_opponent = 0;
    object->pending_opponent = 0;
    object->awareness = 0;
    object->seen_opponents = 0;
    object->opponent = 0;
    if ((object->b1fc & 0x80) && object->ai_opponent != 0) {
      g_unk009c5a14 = 2.5f;
    }
    object->flags480 &= ~0x4000;
    object->alert_target_timer = 0.0f;
    object->ai_opponent = 0;
    object->alert_target = 0;
    if (object->takeover_target != NULL) {
      object->takeover_target->takeover_target = NULL;
      object->takeover_target = NULL;
    }
    if (g_unk00ab08a0 != NULL) {
      g_unk00ab08a0(obj);
    }
    candidate = Obj;
    for (i = 0; i < HIGHGAMEOBJECT; ++i, ++candidate) {
      if ((candidate->flags1fc & 1) == 0 ||
          (candidate->flags1fc & 0x1000) == 0 || candidate == object) {
        continue;
      }
      if (candidate->character_context == 0x1b &&
          candidate->force_target == object) {
        FUN_004c6fa0(candidate, 0);
      }
      if (candidate->force_target == object) {
        candidate->force_target = NULL;
      }
      if (candidate->airborne_collision_target == object) {
        candidate->airborne_collision_target = NULL;
      }
    }
    if (object->b24c == -1) {
      bolt_s *bolt = Bolt;
      for (i = 0; i < 32; ++i, ++bolt) {
        if (bolt->active != 0 && bolt->owner == obj) {
          bolt->owner = NULL;
        }
      }
      part = Part;
      for (i = 0; i < MAXPARTS; ++i, ++part) {
        if ((part->flags148 & 1) != 0 && part->owner == obj) {
          part->owner = NULL;
        }
      }
      if (Explosion[0].time < Explosion[0].duration &&
          Explosion[0].owner == obj) {
        Explosion[0].owner = NULL;
      }
      if (Explosion[1].time < Explosion[1].duration &&
          Explosion[1].owner == obj) {
        Explosion[1].owner = NULL;
      }
      if (Explosion[2].time < Explosion[2].duration &&
          Explosion[2].owner == obj) {
        Explosion[2].owner = NULL;
      }
      if (Explosion[3].time < Explosion[3].duration &&
          Explosion[3].owner == obj) {
        Explosion[3].owner = NULL;
      }
      if (Explosion[4].time < Explosion[4].duration &&
          Explosion[4].owner == obj) {
        Explosion[4].owner = NULL;
      }
      if (Explosion[5].time < Explosion[5].duration &&
          Explosion[5].owner == obj) {
        Explosion[5].owner = NULL;
      }
      if (Explosion[6].time < Explosion[6].duration &&
          Explosion[6].owner == obj) {
        Explosion[6].owner = NULL;
      }
      if (Explosion[7].time < Explosion[7].duration &&
          Explosion[7].owner == obj) {
        Explosion[7].owner = NULL;
      }
    }
    if (terminal_kill != 0 && object->b24c == -1) {
      MGO_Creature_s *creature;
      i32 respawn;
      i32 persistent = 0;
      if (requested_reason != 5) {
        persistent = object->respawnable;
        respawn = 0;
        creature = NULL;
        if ((object->flags1f8 & 0x4000) != 0 &&
            (object->flags1f8 & 0x400) != 0) {
          creature = &MGO_SYS->creatures[object->b3c8];
          respawn = object->respawn_at_origin;
          if (!persistent) {
            u32 limit;
            if ((u8)creature->max_respawn_count != 0xff &&
                object->respawn_locator == NULL) {
              limit =
                  creature->min_respawn_count +
                  ((creature->max_respawn_count - creature->min_respawn_count) *
                   (((u8 *)Game_)[1] - 1)) /
                      9 +
                  1;
            } else {
              limit = object->respawn_count + 1;
            }
            if (object->respawn_count < limit) {
              persistent = 1;
              respawn = 1;
            }
          }
        }
      }
      if (persistent) {
        if (respawn && creature != NULL) {
          object->flags1fc &= ~0x1000;
          object->b3ce = 1;
          f32 delay = (f32)(1.0 - ((f64)((u8 *)Game_)[1] - 1.0) / 9.0);
          object->spawn_delay = delay;
          if (creature->min_respawn_time > 0.0f &&
              creature->max_respawn_time > 0.0f) {
            object->spawn_delay = creature->max_respawn_time * delay +
                                  creature->min_respawn_time * (1.0f - delay);
          } else {
            object->spawn_delay = (f32)(qrand() * (f64)(1.0f / 65535.0f) * 2.0 *
                                        (f64)object->spawn_delay);
          }
        } else {
          object->f1544 = 1.0f;
        }
      } else {
        object->flags1fc &= ~0x1000;
        object->b3ce = 4;
      }
    }
    if (object->torpedo != NULL && (u8)object->b24c == 0xff) {
      FreeTorpedoPacket(&object->torpedo);
      object->torpedo = NULL;
    }
    if (VehicleArea != 0 && (object->b24c == 0 || object->b24c == 1)) {
      DebFreeInstantly(&g_unk0093a4c4[object->b24c]);
    }
    return 1;
  }
  return 1;
}

#undef object

void SetFlicker(GameObject_s *object, float duration);
void Player_ClearContext(GameObject_s *object, i32 mode);
void Player_ResetContexts(GameObject_s *object);
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
extern f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                        f32 end_frame, i32 subtract_blend_out);

// FUNCTION: LEGOBATMAN 0x0043c900
void PlayerTakeHit(GameObject_s *obj, GameObject_s *att) {
  GameObject_s *object = obj;
  i32 animation;
  i32 n;
  i32 list[8];
  i32 state;
  if (*(u8 *)&((char *)object)[0x1fc] & 0x80) {
    return;
  }
  u8 variant = object->jump_variant_state;
  animation = -1;
  n = 0;
  if (object->jump_variant_state == 1 && object->p50->animations[0x3e] != 0) {
    animation = 0x3e;
  } else if (variant != 1) {
    u32 mask;
    CHARACTERMODEL_s *p;
    void *a;
    void *b;
    void *c;
    void *d;
    if ((att) != 0 && (att)->character_context == 0x26 &&
        (att)->force_target == object) {
      mask = (att)->p50->animation_configs[(att)->context_animation]->flags &
             0x1c000000;
    } else {
      mask = 0;
    }
    p = object->p50;
    a = p->animations[0x3d];
    if (a != 0 && (mask == 0 ||
                   (p->animation_configs[0x3d]->flags & mask & 0x1c000000))) {
      list[n++] = 0x3d;
    }
    b = p->animations[0x3e];
    if (b != 0 && (mask == 0 ||
                   (p->animation_configs[0x3e]->flags & mask & 0x1c000000))) {
      list[n++] = 0x3e;
    }
    c = p->animations[0x165];
    if (c != 0 && (mask == 0 ||
                   (p->animation_configs[0x165]->flags & mask & 0x1c000000))) {
      list[n++] = 0x165;
    }
    d = p->animations[0xb8];
    if (d != 0 && (mask == 0 ||
                   (p->animation_configs[0xb8]->flags & mask & 0x1c000000))) {
      list[n++] = 0xb8;
    }
    if (n <= 0) {
      if (a != 0) {
        list[n++] = 0x3d;
      }
      if (b != 0) {
        list[n++] = 0x3e;
      }
      if (c != 0) {
        list[n++] = 0x165;
      }
      if (d != 0) {
        list[n++] = 0xb8;
      }
    }
    if (n > 0) {
      animation = list[qrand() / (0xffff / n + 1)];
    }
  } else {
    animation = -1;
  }
  state = object->character_context;
  if (state == g_unk0096052c) {
    SetFlicker(obj, 0.4f);
    return;
  }
  if (animation != -1 &&
      (g_unk00960578 == -1 ||
       (state != g_unk00960578 && !(object->flags1418 & 0x4000)))) {
    i32 saved = object->jump_variant_state;
    f32 duration;
    if (object->character_context == 0x1b && object->force_target != 0 &&
        object->force_target->character_context == 0x1c) {
      object->force_target->character_context = (i8)0xff;
    }
    if ((object->flags1418 & 0x800) ||
        (object->p1158 != 0 && (object->p1158->flags1418 & 0x800))) {
      Player_ClearContext(obj, 1);
    }
    Player_ResetContexts(obj);
    object->character_context = 0x15;
    object->context_animation = (i16)animation;
    ResetAnimPacket((ANIMPACKET_s *)((char *)object + 8), animation);
    duration = AnimDuration(object->character_id, object->context_animation,
                            0.0f, 0.0f, 1);
    object->context_timer = duration;
    if (duration <= 0.0f) {
      object->context_timer = 1.0f;
    }
    object->jump_variant_state = (u8)saved;
    SetFlicker(obj, 0.4f);
    if ((att) != 0) {
      object->facing_angle = object->movement_facing_angle =
          object->movement_angle = (i16)NuAtan2D(
              (att)->collision_position.x - object->collision_position.x,
              (att)->collision_position.z - object->collision_position.z);
    }
  } else {
    if (object->flags140c & 0x80000000) {
      Player_ClearContext(obj, 1);
      Player_ResetContexts(obj);
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00942cb0
extern SGO_Action_s *g_unk00942cb0;
struct SGO_Obj_s_p24 {
  char pad0[0x128];
  f32 f128;
};
struct SGO_Obj_s_p54 {
  char pad0[0x24];
  SGO_Obj_s_p24 *p24;
};
f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);
i32 SpecialMove_VictimIgnoreAttacks(GameObject_s *obj);
int ReturnZero_00433140(i32 character_id);

// FUNCTION: LEGOBATMAN 0x0043cd40
i32 StunGameObject(GameObject_s *obj, GameObject_s *att, float duration,
                   i32 flags) {
  GameObject_s *object = obj;
  GameObject_s *attacker = att;
  i32 list[32];
  i32 n = 0;
  i32 animation = -1;
  if (object == NULL) {
    return 0;
  }
  if (g_unk00960578 != -1 && (object->character_context == g_unk00960578 ||
                              (object->flags1418 & 0x4000))) {
    return 0;
  }
  if (flags & 0x10000) {
    return 0;
  }
  if (SpecialMove_VictimIgnoreAttacks(object)) {
    return 0;
  }
  if (ReturnZero_00433140(object->character_id)) {
    return 0;
  }
  if (object->b24c == -1 || (flags & 0x80000)) {
    if (flags & 0x8000) {
      if (object->p50->animations[0x123] != 0) {
        list[n++] = 0x123;
      }
    } else if (attacker != NULL && (attacker->b1fc & 0x80) &&
               !(flags & 0x200) &&
               NuRandFloat() < object->p54->game_character->stun_die_chance) {
      if (object->p50->animations[0xba] != 0) {
        list[n++] = 0xba;
      }
      if (object->p50->animations[0x10b] != 0) {
        list[n++] = 0x10b;
      }
      if (object->p50->animations[0x10c] != 0) {
        list[n++] = 0x10c;
      }
    }
    if (animation == -1) {
      if (n == 0) {
        if (object->p50->animations[0xa7] != 0 &&
            object->p50->animations[0xaa] != 0) {
          list[n++] = 0xa7;
        } else if (object->p50->animations[0xa7] != 0) {
          list[n++] = 0xa7;
        } else if (object->p50->animations[0xaa] != 0) {
          list[n++] = 0xaa;
        }
        if (object->p50->animations[0xa8] != 0 &&
            object->p50->animations[0xab] != 0) {
          list[n++] = 0xa8;
        } else if (object->p50->animations[0xa8] != 0) {
          list[n++] = 0xa8;
        } else if (object->p50->animations[0xab] != 0) {
          list[n++] = 0xab;
        }
        if (object->p50->animations[0xa9] != 0 &&
            object->p50->animations[0xac] != 0) {
          list[n++] = 0xa9;
        } else if (object->p50->animations[0xa9] != 0) {
          list[n++] = 0xa9;
        } else if (object->p50->animations[0xac] != 0) {
          list[n++] = 0xac;
        }
        if (!(flags & 0x200) && object->p50->animations[0x3d] != 0) {
          list[n++] = 0x3d;
        }
      }
      if (n > 1) {
        animation = list[qrand() / (0xffff / n + 1)];
      } else if (n == 1) {
        animation = list[0];
      } else {
        animation = object->idle_anim;
      }
    }
    if (animation != -1) {
      i32 saved = object->jump_variant_state;
      object->context_animation = (i16)animation;
      f32 speed = AnimSpeedZ((CHARACTERMODEL_s *)object->p50,
                             object->context_animation);
      object->external_force.z = speed;
      if (!(g_unk00942cb0[object->context_animation].flags & 0x20) &&
          object->context_animation != 0x3d) {
        if (speed <= 0.0f) {
          object->external_force.z = 1.0f;
        } else if (speed <= (f64)0.8f) {
          object->external_force.z = 0.8f;
        }
      }
      if (g_unk00942cb0[object->context_animation].flags & 0x20) {
        LoseHat(obj);
      }
      ResetAnimPacket((ANIMPACKET_s *)object->anim_packet, -1);
      Player_ClearContext(obj, 1);
      Player_ResetContexts(obj);
      object->f988 = duration;
      object->character_context = 0x5a;
      if (g_unk00942cb0[object->context_animation].flags & 0x100) {
        object->context_phase = 1;
        if (object->p50->animations[object->context_animation] != 0 &&
            !(object->p50->animation_configs[object->context_animation]->flags &
              2)) {
          object->context_timer = AnimDuration(
              object->character_id, object->context_animation, 0.0f, 0.0f, 1);
        } else {
          object->context_timer = duration;
        }
      } else {
        object->context_phase = 0;
        if (attacker != NULL) {
          object->facing_angle = object->movement_facing_angle =
              object->movement_angle = (i16)NuAtan2D(
                  attacker->collision_position.x - object->collision_position.x,
                  attacker->collision_position.z -
                      object->collision_position.z);
        }
        if (object->p50->animations[object->context_animation] != 0 &&
            (object->p50->animation_configs[object->context_animation]->flags &
             2)) {
          if (object->f988 > 0.0f) {
            object->context_timer = object->f988;
          } else {
            object->context_timer =
                qrand() * (f64)(1.0f / 65535.0f) * 0.5 + 1.0;
          }
        } else {
          f32 length = AnimDuration(
              object->character_id, object->context_animation, 0.0f, 0.0f,
              !((g_unk00942cb0[object->context_animation].flags >> 5) & 1));
          object->context_timer = length;
          if (length <= 0.0f) {
            object->context_timer = 0.6f;
          }
        }
        if (attacker != NULL) {
          f32 dx =
              object->collision_position.x - attacker->collision_position.x;
          f32 dz =
              object->collision_position.z - attacker->collision_position.z;
          object->movement_facing_angle = (i16)NuAtan2D(-dx, -dz);
        }
      }
      object->jump_variant_state = (u8)saved;
      if (g_unk00942cb0[object->context_animation].flags & 0x20) {
        return 2;
      }
      return 1;
    }
  }
  return 0;
}

// batman/, file unknown (KillGameObject / StunGameObject / ObjHitObj TU).

void Arcade_PlayerKilled(i32 player, i32 flag);

// FUNCTION: LEGOBATMAN 0x0043d380
i32 KillPlayer(GameObject_s *obj, i32 a, i32 force, nuvec_s *pos) {
  if (obj->b257)
    return 0;
  if (force)
    obj->f1534 = 0.0f;
  else if (obj->f1534 > 0.0f)
    return 0;
  if (Arcade) {
    i32 flag = 0;
    i32 other = obj->b24c == 0 ? 1 : (obj->b24c == 1 ? 0 : -1);
    if (Player[other] && (Player[other]->flags1f8 & 0x40000))
      flag = 1;
    if (other != -1)
      Arcade_PlayerKilled(other, flag);
  }
  return KillGameObject(obj, a, 0);
}
