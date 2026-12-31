// gameapi/unk_00629750.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../batman/worldinfo_type_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "characterdata_unk.h"
#include "emptystring_unk.h"
#include "gameobject_unk.h"
#include "gizmo_unk.h"
#include "securitydoortype_unk.h"
#include "timer_unk.h"
// The rest of this TU is the Mac's SecurityDoor file (SecurityDoors_Load ..
// SecurityDoors_RegisterGizmo 0x62bd30); callbacks named by their
// RegisterGizmo slot.

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "apichar_unk.h"
#include "gamecharacterdata_unk.h"
#include "securitydoor_unk.h"
#include <stddef.h>
#include <string.h>

i32 g_unk00964b04 = -1;
char *SecurityDoor_OutputName = "Opened";
static SECURITYDOORTYPE *SecurityDoorTypes = 0;

static f32 NuSinApprox(i32 angle);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

typedef struct SECURITYDOORSYS_s {
  SECURITYDOOR *doors; // 0x00
  i32 count;           // 0x04
} SECURITYDOORSYS;

typedef struct SECURITYDOORPROGRESS_s {
  u32 visible[1]; // 0x00
  u32 active[1];  // 0x04
  u32 open[1];    // 0x08
} SECURITYDOORPROGRESS;

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
extern "C" void PlatOnOff(i32 index, i32 enabled);

void SecurityDoorType_SetTable(SECURITYDOORTYPE *types) {
  if (0) {
    // Something in this object calls these and the call is optimised out: the
    // original has a copy of each. Which function it is isn't known.
    NuSinApprox(0);
  }
  SecurityDoorTypes = types;
  g_unk00964b04 = -1;
  if (types != 0) {
    i32 i = 0;
    if (types->name != 0) {
      do {
        if (types[i].type_flags & 2) {
          g_unk00964b04 = i;
          return;
        }
        i++;
      } while (types[i].name != 0);
    }
  }
}

i32 SecurityDoor_FindTypeIX(char *name) {
  SECURITYDOORTYPE *t = SecurityDoorTypes;
  if (t != 0) {
    i32 i = 0;
    if (t->name != 0) {
      do {
        if (NuStrICmp(name, t->name) == 0)
          return i;
        t++;
        i++;
      } while (t->name != 0);
    }
  }
  return -1;
}

extern "C" i32 NewPlatPickupInst(void *object, i32 type);

i32 NuSpecialExistsFn(nuhspecial_s *sp);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);

char *SecurityDoor_GetTypeName(u32 ix) {
  SECURITYDOORTYPE *t = SecurityDoorTypes;
  for (u32 i = 0; t->name != 0; i++, t++) {
    if (i == ix)
      return t->name;
  }
  return 0;
}

static void SecurityDoor_GetCurrentPosAndYRot(SECURITYDOOR_s *o, f32 *pos,
                                              i16 *rot) {
  *(nuvec_s *)pos = o->position;
  *rot = o->y_rotation;
  if (NuSpecialExistsFn(&o->special)) {
    numtx_s *m = NuSpecialGetDrawMtx(&o->special);
    *rot = (i16)NuAtan2D(m->m20, m->m22);
    *(nuvec_s *)pos = *(nuvec_s *)&m->m30;
  }
}

void EvalAnim(nuhspecial_s *special, f32 frame, numtx_s *matrix, i32 flags);

static void FUN_00629950(SECURITYDOOR *door, WORLDINFO_s *world, f32 frame_a,
                         f32 frame_b) {
  nuvec_s pos;
  nuvec_s v = {0.0f, 0.0f, 0.0f};
  i16 rot;
  SECURITYDOOR_s *m = door;
  SecurityDoor_GetCurrentPosAndYRot(door, &pos.x, &rot);
  if (SecurityDoorTypes[door->type].parts[0].object != -1) {
    NuMtxSetTranslation(&m->parts[0], &v);
    NuMtxRotateY(&m->parts[0], (u16)rot);
    NuMtxTranslate(&m->parts[0], &pos);
  }
  {
    i16 a = SecurityDoorTypes[door->type].parts[3].object;
    if (a != -1) {
      EvalAnim(&world->lev_objs[a].special, frame_b, &m->parts[3], 0);
      v.x = SecurityDoorTypes[door->type].leaf_offset.x;
      v.y = SecurityDoorTypes[door->type].leaf_offset.y;
      v.z = SecurityDoorTypes[door->type].leaf_offset.z;
      NuMtxTranslate(&m->parts[3], &v);
      NuMtxRotateY(&m->parts[3], (u16)rot);
      NuMtxTranslate(&m->parts[3], &pos);
    }
  }
  {
    i16 a = SecurityDoorTypes[door->type].parts[4].object;
    if (a != -1) {
      EvalAnim(&world->lev_objs[a].special, frame_b, &m->parts[4], 0);
      v.x = -SecurityDoorTypes[door->type].leaf_offset.x;
      v.y = SecurityDoorTypes[door->type].leaf_offset.y;
      v.z = SecurityDoorTypes[door->type].leaf_offset.z;
      NuMtxTranslate(&m->parts[4], &v);
      NuMtxRotateY(&m->parts[4], (u16)rot);
      NuMtxTranslate(&m->parts[4], &pos);
    }
  }
  {
    i16 a = SecurityDoorTypes[door->type].parts[1].object;
    if (a != -1) {
      EvalAnim(&world->lev_objs[a].special, frame_a, &m->parts[1], 0);
      if (SecurityDoorTypes[door->type].parts[3].object != -1) {
        v.x = SecurityDoorTypes[door->type].hatch_offset.x -
              SecurityDoorTypes[door->type].leaf_offset.x;
        v.y = SecurityDoorTypes[door->type].hatch_offset.y -
              SecurityDoorTypes[door->type].leaf_offset.x;
        v.z = SecurityDoorTypes[door->type].hatch_offset.z -
              SecurityDoorTypes[door->type].leaf_offset.x;
        NuMtxTranslate(&m->parts[1], &v);
        NuMtxMul(&m->parts[1], &m->parts[1], &m->parts[3]);
      } else {
        v.x = SecurityDoorTypes[door->type].hatch_offset.x;
        v.y = SecurityDoorTypes[door->type].hatch_offset.y;
        v.z = SecurityDoorTypes[door->type].hatch_offset.z;
        NuMtxTranslate(&m->parts[1], &v);
        NuMtxRotateY(&m->parts[1], (u16)rot);
        NuMtxTranslate(&m->parts[1], &pos);
      }
    }
  }
  {
    i16 a = SecurityDoorTypes[door->type].parts[2].object;
    if (a != -1) {
      EvalAnim(&world->lev_objs[a].special, frame_a, &m->parts[2], 0);
      if (SecurityDoorTypes[door->type].parts[4].object != -1) {
        v.x = -SecurityDoorTypes[door->type].hatch_offset.x -
              -SecurityDoorTypes[door->type].leaf_offset.x;
        v.y = SecurityDoorTypes[door->type].hatch_offset.y -
              SecurityDoorTypes[door->type].leaf_offset.y;
        v.z = SecurityDoorTypes[door->type].hatch_offset.z -
              SecurityDoorTypes[door->type].leaf_offset.z;
        NuMtxTranslate(&m->parts[2], &v);
        NuMtxMul(&m->parts[2], &m->parts[2], &m->parts[4]);
      } else {
        v.x = -SecurityDoorTypes[door->type].hatch_offset.x;
        v.y = SecurityDoorTypes[door->type].hatch_offset.y;
        v.z = SecurityDoorTypes[door->type].hatch_offset.z;
        NuMtxTranslate(&m->parts[2], &v);
        NuMtxRotateY(&m->parts[2], (u16)rot);
        NuMtxTranslate(&m->parts[2], &pos);
      }
    }
  }
}

extern "C" i32 EdFileReadInt(void);
extern "C" i16 EdFileReadShort(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);
i32 GizmoFileReadName(char *name);
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name);

i32 SecurityDoors_Load(void *world_ptr, void *sys_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  SECURITYDOORSYS *sys = (SECURITYDOORSYS *)sys_ptr;
  char name[0x40];
  if (world != NULL && sys != NULL && sys->count == 0) {
    i32 version = EdFileReadInt();
    i32 count = EdFileReadInt();
    SECURITYDOOR *door = sys->doors;
    for (i32 i = 0; i < count; i++) {
      EdFileRead(door->name, 0x10);
      EdFileReadNuVec(&door->position);
      door->y_rotation = EdFileReadShort();
      door->type = 0;
      if (version >= 2 && GizmoFileReadName(name))
        door->type = SecurityDoor_FindTypeIX(name);
      memset(&door->special, 0, sizeof(door->special));
      if (version >= 3 && GizmoFileReadName(name))
        NuSpecialFind(world->current_gscn, &door->special, name, 1);
      if (door->type != -1) {
        sys->count++;
        door++;
      }
    }
    return 1;
  }
  return 0;
}

void SecurityDoor_CreatePlats(SECURITYDOOR *door) {
  i32 i = 0;
  numtx_s *obj = door->parts;
  i16 *plat = door->plats;
  do {
    u16 t;
    SECURITYDOORTYPE_s *types;
    *plat = -1;
    types = SecurityDoorTypes;
    t = types[door->type].parts[i].platform;
    if (t != 0xffff)
      *plat = NewPlatPickupInst(obj, (i16)t);
    i++;
    plat++;
    obj++;
  } while (i < 5);
}

static __declspec(noinline) void SecurityDoor_PlatsOnOff(SECURITYDOOR *door,
                                                         i32 on) {
  i16 *plat = door->plats;
  i32 n = 5;
  do {
    if (*plat != -1)
      PlatOnOff(*plat, on);
    plat++;
  } while (--n);
}

void Unk_00629eb0(WORLDINFO_s *obj) {
  if (obj) {
    SECURITYDOORSYS_s *l = obj->securitydoor_sys;
    if (l) {
      for (i32 i = 0; i < l->count; i++) {
        SecurityDoor_CreatePlats(&l->doors[i]);
      }
    }
  }
}

void *SecurityDoors_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  SECURITYDOORSYS *sys = NULL;
  if (world->current_level->max_securitydoors > 0) {
    sys = (SECURITYDOORSYS *)GameBufferAlloc(
        &world->buffer_ptr, &world->buffer_end, sizeof(SECURITYDOORSYS));
    if (sys != NULL) {
      world->securitydoor_sys = sys;
      sys->doors = (SECURITYDOOR *)GameBufferAlloc(
          &world->buffer_ptr, &world->buffer_end,
          world->current_level->max_securitydoors * sizeof(SECURITYDOOR));
    }
  }
  return sys;
}

void SecurityDoor_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo != NULL && gizmo->object != NULL) {
    SECURITYDOOR *door = (SECURITYDOOR *)gizmo->object;
    door->visible = visible != 0;
    SecurityDoor_PlatsOnOff(door, door->visible);
  }
}

extern f32 g_unk009ca98c;
extern "C" nuvec_s ShadNorm;

extern i16 g_unk00961ae4;
extern i16 g_unk00961ae8;
extern i16 g_unk00961aec;
extern i16 g_unk00961af0;
extern i16 g_unk00961af4;
extern i16 g_unk00961b04;
extern i16 g_unk00961b08;
extern "C" void NewTerrPlatformsOff(void);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 a);
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
extern "C" void PlatInstRotate(i32 index, i32 rotate);
struct MINIANIMPACKET_s;
void ResetMiniAnimPacket(MINIANIMPACKET_s *packet, i32 animation);

static void FUN_00629fa0(SECURITYDOOR_s *o) {
  i32 i;
  i16 *pi;
  i32 n;
  f32 shadow;
  o->target_position.y = 0.0f;
  o->target_position.x = 0.0f;
  o->target_position.z = 0.4f;
  NuVecRotateY(&o->target_position, &o->target_position, (u16)o->y_rotation);
  NuVecAdd(&o->target_position, &o->target_position, &o->position);
  NewTerrPlatformsOff();
  shadow = GameShadow(0, &o->target_position, g_unk009ca98c, -1);
  i = 0;
  o->target_position.y = shadow;
  if (shadow != 2000000.0) {
    o->target_position.y = shadow + (f64)0.005f;
    FindAnglesZX(&ShadNorm, &o->target_x_rotation, &o->target_z_rotation);
  }
  o->target_frame = 1.0f;
  o->target_alpha = 0.0f;
  o->state = 0;
  o->flags = (o->flags & 0xffb3) | 3;
  o->frame = 1.0f;
  FUN_00629950(o, WORLD, 1.0f, 1.0f);
  pi = o->plats;
  n = 5;
  do {
    PlatInstRotate(*pi, 1);
    pi++;
    n--;
  } while (n != 0);
  o->flags &= 0xc3ff;
  o->guard_id = -1;
  for (i = 0; i < apicharsys->loaded_model_count; i++) {
    i16 s = apicharsys->models[i].model_id;
    if (apicharsys->char_data[s].game_character->security_guard == o->type) {
      o->guard_id = s;
      if (g_unk00961b04 != -1 &&
          apicharsys->models[i].animations[g_unk00961b04] != 0) {
        o->flags |= 0x400;
      }
      if (g_unk00961b08 != -1 &&
          apicharsys->models[i].animations[g_unk00961b08] != 0) {
        o->flags |= 0x2000;
      }
      if (g_unk00961ae8 != -1 &&
          apicharsys->models[i].animations[g_unk00961ae8] != 0) {
        o->flags |= 0x1000;
      }
      if (g_unk00961aec != -1 &&
          apicharsys->models[i].animations[g_unk00961aec] != 0 &&
          g_unk00961af0 != -1 &&
          apicharsys->models[i].animations[g_unk00961af0] != 0 &&
          g_unk00961af4 != -1 &&
          apicharsys->models[i].animations[g_unk00961af4] != 0) {
        o->flags |= 0x800;
        break;
      }
    }
  }
  if ((SecurityDoorTypes[o->type].type_flags & 1) && (o->flags & 0x400)) {
    ResetMiniAnimPacket(&o->animation, g_unk00961b04);
  } else {
    ResetMiniAnimPacket(&o->animation, g_unk00961ae4);
  }
}

struct nuhspecial_s;
struct nuinstanim_s;
nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);
f32 NuSpecialGetAnimEndFrame(nuhspecial_s *special);
i32 GetSfxId(const char *name);

#define LOADSFX0062A250(sfx, name)                                             \
  {                                                                            \
    const char *sfx_name_ = (name);                                            \
    if (sfx_name_ != NULL)                                                     \
      *(sfx) = GetSfxId(sfx_name_);                                            \
  }

void SecurityDoors_Reset(void *world_ptr, void *sys_ptr, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  SECURITYDOORSYS *sys = (SECURITYDOORSYS *)sys_ptr;
  SECURITYDOORPROGRESS *progress = (SECURITYDOORPROGRESS *)progress_ptr;
  f32 frame = 0.0f;
  if (world != NULL && sys != NULL) {
    for (SECURITYDOORTYPE_s *t = SecurityDoorTypes;
         t != NULL && t->name != NULL; t++) {
      t->leaf_rate = t->leaf_end_frame = 1.0f;
      if (t->parts[3].object != -1 &&
          world->lev_objs[t->parts[3].object].active) {
        t->leaf_end_frame = NuSpecialGetAnimEndFrame(
            &world->lev_objs[t->parts[3].object].special);
        nuinstanim_s *a =
            NuSpecialGetInstAnim(&world->lev_objs[t->parts[3].object].special);
        if (a != NULL)
          t->leaf_rate = a->tfactor;
      }
      if (t->parts[4].object != -1 &&
          world->lev_objs[t->parts[4].object].active) {
        frame = NuSpecialGetAnimEndFrame(
            &world->lev_objs[t->parts[4].object].special);
        nuinstanim_s *a =
            NuSpecialGetInstAnim(&world->lev_objs[t->parts[4].object].special);
        if (a != NULL)
          t->leaf_rate = a->tfactor;
      }
      if (frame > t->leaf_end_frame)
        t->leaf_end_frame = frame;
      t->hatch_rate = t->hatch_end_frame = 1.0f;
      if (t->parts[1].object != -1 &&
          world->lev_objs[t->parts[1].object].active) {
        t->hatch_end_frame = NuSpecialGetAnimEndFrame(
            &world->lev_objs[t->parts[1].object].special);
        nuinstanim_s *a =
            NuSpecialGetInstAnim(&world->lev_objs[t->parts[1].object].special);
        if (a != NULL)
          t->hatch_rate = a->tfactor;
      }
      if (t->parts[2].object != -1 &&
          world->lev_objs[t->parts[2].object].active) {
        frame = NuSpecialGetAnimEndFrame(
            &world->lev_objs[t->parts[2].object].special);
        nuinstanim_s *a =
            NuSpecialGetInstAnim(&world->lev_objs[t->parts[2].object].special);
        if (a != NULL)
          t->hatch_rate = a->tfactor;
      }
      if (frame > t->hatch_end_frame)
        t->hatch_end_frame = frame;
      t->sfx[0] = -1;
      LOADSFX0062A250(&t->sfx[0], t->sfx_name[0]);
      LOADSFX0062A250(&t->sfx[1], t->sfx_name[1]);
      t->target_rate = 1.0f;
      if (t->target_object != -1 && world->lev_objs[t->target_object].active) {
        nuinstanim_s *a =
            NuSpecialGetInstAnim(&world->lev_objs[t->target_object].special);
        if (a != NULL)
          t->target_rate = a->tfactor;
        t->target_end_frame = NuSpecialGetAnimEndFrame(
            &world->lev_objs[t->target_object].special);
      }
    }
    SECURITYDOOR *door = sys->doors;
    if (door != NULL) {
      for (i32 i = 0; i < sys->count; i++, door++) {
        FUN_00629fa0(door);
        if (progress != NULL && i < 32) {
          i32 word = i / 32;
          u32 bit = 1 << (i & 31);
          door->visible = (progress->visible[word] & bit) != 0;
          door->active = (progress->active[word] & bit) != 0;
          door->open = (progress->open[word] & bit) != 0;
          if (door->open) {
            door->frame = 1.0f;
            door->state = 8;
            door->visitor = 0;
            FUN_00629950(door, world,
                         SecurityDoorTypes[door->type].hatch_end_frame,
                         SecurityDoorTypes[door->type].leaf_end_frame);
          }
        }
        SecurityDoor_PlatsOnOff(door, door->visible);
      }
    }
  }
}

void SecurityDoors_EarlyUpdate(void *world, void *sys_ptr, f32 dt) {
  SECURITYDOORSYS *sys = (SECURITYDOORSYS *)sys_ptr;
  if (world != NULL && sys != NULL) {
    SECURITYDOOR *door = sys->doors;
    if (door != NULL) {
      for (i32 i = 0; i < sys->count; i++, door++) {
        door->b7 = 0;
        door->b8 = 0;
      }
    }
  }
}

// 0x8c-byte SecurityDoorTypes entry, fields the late update reads.

struct MINIANIMPACKET_s;
struct CHARACTERMODEL_s;
struct ANIMPACKET_s;
struct GameObject_s;
extern f32 FRAMETIME;
extern i32 editor_active;
extern i32 g_unk0096059c;
f32 SeekLinearF(f32 current, f32 target, f32 step);
void UpdateMiniAnimPacket(CHARACTERMODEL_s *model,
                          MINIANIMPACKET_s *mini_packet, f32 frame_step,
                          f32 movement_speed, f32 blend_step);
void AnimPacket_MiniToFull(MINIANIMPACKET_s *mini, ANIMPACKET_s *packet);
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
void PlayGruntSfx(GameObject_s *object);
void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags,
                           i32 volume);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void NewRumbleAllPlayers(f32 a, f32 b, i32 c, i32 d);

#define SECURITYDOORCLOSE0062A600(door, type)                                  \
  {                                                                            \
    (door)->state = 6;                                                         \
    (door)->frame = (type)->hatch_end_frame;                                   \
    if ((door)->flags & 0x800) {                                               \
      (door)->animation.requested_animation_id = g_unk00961af4;                \
    }                                                                          \
    if ((type)->sfx[1] != -1) {                                                \
      GameAudio_PlaySfxById((type)->sfx[1], &(door)->position, 0, 0);          \
    }                                                                          \
    NewRumbleAllPlayers(0.0f, 0.0f, 2, 0);                                     \
  }

void SecurityDoors_LateUpdate(void *world_ptr, void *sys_ptr, f32 dt) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  SECURITYDOORSYS *sys = (SECURITYDOORSYS *)sys_ptr;
  if (world == NULL || sys == NULL) {
    return;
  }
  SECURITYDOOR_s *door = sys->doors;
  if (door == NULL) {
    return;
  }
  for (i32 i = 0; i < sys->count; i++, door++) {
    SECURITYDOORTYPE_s *type = &SecurityDoorTypes[door->type];
    f32 t;
    f32 want;
    if (type->type_flags & 1) {
      door->flags |= 0x4000;
    } else {
      door->flags &= 0xbfff;
    }
    switch (door->state) {
    case 0:
      if (door->flags & 0x80) {
        door->frame = 1.0f;
        door->state = 1;
        if (door->flags & 0x800) {
          door->flags |= 0x4000;
          if (type->type_flags & 1) {
            door->animation.requested_animation_id = g_unk00961aec;
          } else {
            ResetMiniAnimPacket(&door->animation, g_unk00961aec);
          }
          if (type->sfx[0] != -1) {
            GameAudio_PlaySfxById(type->sfx[0], &door->position, 0, 0);
          }
        } else {
          if (type->sfx[0] != -1) {
            GameAudio_PlaySfxById(type->sfx[0], &door->position, 0, 0);
          }
        }
        NewRumbleAllPlayers(0.0f, 0.0f, 2, 0);
      }
      break;
    case 1:
      door->flags |= 0x4000;
      t = (f32)(FRAMETIME * 60.0 * type->hatch_rate + door->frame);
      door->frame = t;
      if (type->hatch_end_frame <= t) {
        door->frame = type->hatch_end_frame;
        if (door->flags & 0x800) {
          door->flags |= 0x4000;
          if (door->animation.flags & 1) {
            door->state = 2;
            door->animation.requested_animation_id = g_unk00961af0;
          }
        } else {
          door->state = 2;
        }
      }
      t = door->frame;
      goto call_frames;
    case 2:
      door->flags |= 0x4000;
      if (!(door->flags & 0x80)) {
        SECURITYDOORCLOSE0062A600(door, type);
      }
      break;
    case 3:
      door->flags |= 0x4000;
      if (door->visitor == NULL || (door->animation.flags & 1)) {
        door->flags |= 4;
      }
      if (door->flags & 4) {
        SECURITYDOORCLOSE0062A600(door, type);
      }
      break;
    case 4:
      door->flags |= 0x4000;
      if (door->flags & 0x800) {
        if (door->animation.flags & 1) {
          door->state = 2;
          door->animation.requested_animation_id = g_unk00961af0;
        }
      } else {
        door->state = 2;
      }
      if (door->state == 2) {
        GameObject_s *o = door->visitor;
        if (o != NULL && o->character_context == g_unk0096059c) {
          o->character_context = -1;
        }
      }
      break;
    case 5:
      door->flags |= 0x4000;
      break;
    case 6:
      door->flags |= 0x4000;
      {
        u32 full[18];
        if (!(door->flags & 0x800) ||
            door->animation.requested_animation_id != g_unk00961af4 ||
            (AnimPacket_MiniToFull(&door->animation, (ANIMPACKET_s *)full),
             AnimPlaying((ANIMPACKET_s *)full,
                         door->animation.requested_animation_id, 1,
                         0) != NULL)) {
          door->state = 7;
        }
      }
      if (door->state != 7) {
        break;
      }
    case 7:
      door->flags |= 0x4000;
      t = (f32)(door->frame - FRAMETIME * 60.0 * type->hatch_rate);
      door->frame = t;
      if (t <= 1.0f) {
        door->frame = 1.0f;
        if (door->flags & 0x800) {
          door->flags |= 0x4000;
          if (door->animation.flags & 1) {
            door->state = 0;
          }
        } else {
          door->state = 0;
        }
      }
      t = door->frame;
      if ((door->flags & 4) && door->state == 0) {
        door->state = 8;
      }
    call_frames:
      FUN_00629950((SECURITYDOOR *)door, world, t, 1.0f);
      break;
    }
    if ((door->flags & 0x4000) && door->guard_id >= 0) {
      door->animation.previous_animation_id =
          door->animation.current_animation_id;
      UpdateMiniAnimPacket(
          &apicharsys->models[(
              (i16 *)(char *)apicharsys->playermodelids)[door->guard_id]],
          &door->animation, (f32)(FRAMETIME * 30.0), 1.0f, FRAMETIME);
    }
    if (editor_active != 0) {
      want = 1.0f;
    } else if ((door->flags & 1) && (door->flags & 2) && !(door->flags & 4) &&
               door->state != 0 && door->state != 1 && door->state != 6 &&
               door->state != 7 && door->state != 8) {
      want = 1.0f;
    } else {
      want = 0.0f;
    }
    if (SecurityDoorTypes[door->type].target_callback != NULL) {
      nuvec_s pos;
      i16 rot;
      nuvec_s v;
      SecurityDoor_GetCurrentPosAndYRot(door, &pos.x, &rot);
      v = type->guard_offset;
      NuVecRotateY(&v, &v, (u16)rot + 0x8000);
      NuVecAdd(&v, &v, &pos);
      ((void (*)(void *, nuvec_s *, i32))SecurityDoorTypes[door->type]
           .target_callback)(door, &v, 0);
    }
    if (door->target_alpha != want) {
      door->target_alpha =
          SeekLinearF(door->target_alpha, want, (f32)(FRAMETIME * 4.0));
    }
    if (door->flags & 0x40) {
      u16 a = type->target_object;
      if (a != 0xffff && world->lev_objs[(i16)a].active != 0) {
        f32 prev = door->target_frame;
        f32 cur =
            (f32)(FRAMETIME * 60.0 * type->target_rate + door->target_frame);
        door->target_frame = cur;
        if (type->target_end_frame <= cur) {
          door->target_frame = type->target_end_frame;
        }
        GameObject_s *o = door->visitor;
        if (o != NULL && o->b257 == 0) {
          if (25.0 > prev && door->target_frame >= 25.0) {
            PlayGruntSfx(o);
          }
        }
        if (prev < 40.0f && door->target_frame >= 40.0f) {
          GameAudio_PlaySfx(0x97, &door->position, 0, 0);
        }
      }
    }
  }
}

struct numtx_s;
struct nuhspecial_s;
struct CHARACTERMODEL_s;

CHARACTERMODEL_s *APICharacterLoaded(i32 character_id);
unsigned __int64 Cheats_CheckFlags(unsigned __int64 flags);
void SetZeroLights(void);
void SetLevelLights(void *set, f32 scale);
i32 GameDrawCharacterModel(char *model, void *animation, numtx_s *matrix,
                           numtx_s *secondary, numtx_s *reflection,
                           numtx_s *auxiliary, char *object, u32 flags,
                           void *character_data);
void FloorTarget_Draw(WORLDINFO_s *world, nuvec_s *position, u16 x_rotation,
                      u16 z_rotation, f32 alpha, f32 scale, i32 object0,
                      i32 object1);
int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

SECURITYDOOR_s *SecurityDoor_FindNearest(WORLDINFO_s *world, nuvec_s *pos,
                                         i32 mode, f32 *out, i32 id1, i32 id2) {
  f32 best = 1e9f;
  SECURITYDOOR_s *result;
  SECURITYDOOR_s *e;
  SECURITYDOORSYS_s *list;
  i32 i;
  result = 0;
  if (world == 0)
    return 0;
  list = world->securitydoor_sys;
  if (list == 0)
    return 0;
  e = list->doors;
  for (i = 0; i < list->count; i++, e++) {
    f32 d;
    if (id1 != -1 && e->type != id1)
      continue;
    if (id2 != -1 && e->type == id2)
      continue;
    if (mode != 0) {
      if (!(e->flags & 2) || !(e->flags & 1) || (e->flags & 4))
        continue;
      d = NuVecDistSqr(pos, &e->target_position, 0);
    } else {
      d = NuVecDistSqr(pos, &e->position, 0);
    }
    if (d < best) {
      best = d;
      result = e;
    }
  }
  if (out != 0)
    *out = best;
  return result;
}

void SecurityDoors_Draw(void *world_ptr, void *sys_ptr, f32 dt) {
  if (world_ptr == NULL)
    return;
  SECURITYDOORSYS *sys = (SECURITYDOORSYS *)sys_ptr;
  if (sys == NULL)
    return;
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (sys->doors == NULL || sys->doors->type < 0)
    return;
  SECURITYDOOR_s *door = sys->doors;
  NuFmod(GameTimer.time_elapsed, 5.0f);
  NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f);
  for (i32 i = 0; i < sys->count; i++, door++) {
    SECURITYDOORTYPE_s *type;
    nuvec_s pos;
    u16 rot;
    numtx_s mtx;
    door->flags &= 0x7ff7;
    if (!(door->flags & 2))
      continue;
    type = &SecurityDoorTypes[door->type];
    for (i16 k = 0; k < 5; k++) {
      if (type->parts[k].object != -1 &&
          world->lev_objs[type->parts[k].object].active) {
        mtx = door->parts[k];
        if (NuSpecialDrawAt(&world->lev_objs[type->parts[k].object].special,
                            &mtx))
          door->flags |= 8;
      }
    }
    SecurityDoor_GetCurrentPosAndYRot(door, &pos.x, (i16 *)&rot);
    if (door->guard_id >= 0 && (door->flags & 0x4000) &&
        APICharacterLoaded(door->guard_id) != NULL) {
      ANIMPACKET_s packet;
      numtx_s locators[20];
      NuMtxSetTranslation(&mtx, &type->guard_offset);
      NuMtxRotateY(&mtx, rot + 0x8000);
      NuMtxTranslate(&mtx, &pos);
      AnimPacket_MiniToFull(&door->animation, &packet);
      if (Cheats_CheckFlags(1))
        SetZeroLights();
      u32 flags =
          apicharsys->char_data[door->guard_id].game_character->layer_mask;
      i32 layer =
          apicharsys->char_data[door->guard_id].game_character->hat_layer;
      if (layer != -1)
        flags &= ~(1 << layer);
      if (SecurityDoorTypes[door->type].layer_callback != 0)
        flags = ((u32 (*)(void *, void *, u32))SecurityDoorTypes[door->type]
                     .layer_callback)(
            door, &apicharsys->char_data[door->guard_id], flags);
      if (GameDrawCharacterModel(
              (char *)&apicharsys
                  ->models[apicharsys->playermodelids[door->guard_id]]
                  .model_id,
              &packet, &mtx, NULL, NULL, locators, NULL, flags,
              &apicharsys->char_data[door->guard_id]))
        door->flags |= 8;
      if (Cheats_CheckFlags(1))
        SetLevelLights(world->rtl_set, 1.0f);
      i32 locator =
          apicharsys->char_data[door->guard_id].game_character->head_locator;
      if (locator != -1) {
        NuMtxGetTranslation(&locators[locator], &door->guard_head);
        door->flags |= 0x8000;
      }
    }
    if (door->target_alpha > 0.0f)
      FloorTarget_Draw(world, &door->target_position, door->target_x_rotation,
                       door->target_z_rotation, door->target_alpha, 1.0f, -1,
                       -1);
    if (type->target_object != -1 && (door->flags & 0x40) &&
        door->target_frame < type->target_end_frame &&
        world->lev_objs[type->target_object].active) {
      EvalAnim(&world->lev_objs[type->target_object].special,
               door->target_frame, &mtx, 0);
      NuMtxTranslate(&mtx, &type->target_offset);
      NuMtxRotateY(&mtx, rot);
      NuMtxTranslate(&mtx, &pos);
      NuMtxPreRotateY(&mtx, door->target_y_rotation);
      NuSpecialDrawAt(&world->lev_objs[type->target_object].special, &mtx);
    }
  }
}

i32 SecurityDoors_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL)
    return world->current_level->max_securitydoors;
  return 0;
}

void SecurityDoors_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world,
                             void *sys_ptr) {
  SECURITYDOORSYS *sys = (SECURITYDOORSYS *)sys_ptr;
  if (sys == NULL)
    return;
  for (i32 i = 0; i < sys->count; i++) {
    if (NuStrLen(sys->doors[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &sys->doors[i]);
  }
}

char *SecurityDoor_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((SECURITYDOOR *)gizmo->object)->name : NULL;
}

i32 SecurityDoor_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
  SECURITYDOOR *door = (SECURITYDOOR *)gizmo->object;
  if (door->open && door->state == 8)
    return 1;
  return 0;
}

char *SecurityDoor_GetOutputName(GIZMO *gizmo, i32 output) {
  return SecurityDoor_OutputName;
}

i32 SecurityDoor_GetNumOutputs(GIZMO *gizmo) { return 1; }

void *SecurityDoors_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(SECURITYDOORPROGRESS));
}

void SecurityDoors_ClearProgress(void *world, void *progress_ptr) {
  SECURITYDOORPROGRESS *progress = (SECURITYDOORPROGRESS *)progress_ptr;
  if (progress != NULL) {
    progress->visible[0] = 0xffffffff;
    progress->active[0] = 0xffffffff;
    progress->open[0] = 0;
  }
}

void SecurityDoors_StoreProgress(void *world, void *sys_ptr,
                                 void *progress_ptr) {
  SECURITYDOORPROGRESS *progress = (SECURITYDOORPROGRESS *)progress_ptr;
  SECURITYDOORSYS *sys = (SECURITYDOORSYS *)sys_ptr;
  SecurityDoors_ClearProgress(NULL, progress);
  if (sys != NULL && progress != NULL) {
    SECURITYDOOR *door = sys->doors;
    for (i32 i = 0; i < sys->count; i++, door++) {
      if (i >= 32)
        break;
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      if (!door->visible)
        progress->visible[word] &= ~bit;
      if (!door->active)
        progress->active[word] &= ~bit;
      if (door->open)
        progress->open[word] |= bit;
    }
  }
}

nuvec_s *SecurityDoor_GetPos(GIZMO *gizmo) {
  if (gizmo == NULL)
    return NULL;
  return &((SECURITYDOOR *)gizmo->object)->position;
}

void AddLevelSfxFromId(i32 sfx_id, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);

void SecurityDoors_AddLevelSfx(void *world, void *sys_ptr, i32 *ids, i32 *count,
                               i32 capacity) {
  SECURITYDOORSYS *sys = (SECURITYDOORSYS *)sys_ptr;
  if (sys != NULL) {
    for (SECURITYDOORTYPE_s *t = SecurityDoorTypes;
         t != NULL && t->name != NULL; t++) {
      t->sfx[0] = -1;
      LOADSFX0062A250(&t->sfx[0], t->sfx_name[0]);
      LOADSFX0062A250(&t->sfx[1], t->sfx_name[1]);
    }
    if (SecurityDoorTypes != NULL) {
      SECURITYDOOR *door = sys->doors;
      for (i32 i = 0; i < sys->count; i++, door++) {
        if (SecurityDoorTypes[door->type].sfx[0] != -1)
          AddLevelSfxFromId(SecurityDoorTypes[door->type].sfx[0], ids, count,
                            capacity);
        if (SecurityDoorTypes[door->type].sfx[1] != -1)
          AddLevelSfxFromId(SecurityDoorTypes[door->type].sfx[1], ids, count,
                            capacity);
      }
    }
  }
}

void SecurityDoor_Activate(GIZMO *gizmo, i32 active);

struct SteerTarget {
  char pad0[0x174];
  f32 x;
  char pad1[4];
  f32 z;
};

extern i16 DAT_00961ae0;
extern i16 DAT_00961af8;
extern i16 g_unk00961b00;

static i32 FUN_0062b540(SECURITYDOOR_s *door, GameObject_s *a, i16 *out2,
                        i16 *out1) {
  if (a == 0 || door == 0 || out2 == 0 || out1 == 0) {
    return 0;
  }
  *out1 = -1;
  *out2 = -1;
  if (door->type == SecurityDoor_FindTypeIX("LoveHearts")) {
    if (g_unk00961b00 != -1 && door->guard_id >= 0 &&
        apicharsys->models[apicharsys->playermodelids[door->guard_id]]
                .animations[g_unk00961b00] != 0) {
      *out1 = g_unk00961b00;
    }
  } else if (door->type == SecurityDoor_FindTypeIX("NoDoor")) {
    if (DAT_00961af8 != -1 && door->guard_id >= 0 &&
        apicharsys->models[apicharsys->playermodelids[door->guard_id]]
                .animations[DAT_00961af8] != 0) {
      *out1 = DAT_00961af8;
    }
  }
  if (*out1 == -1 && g_unk00961ae4 != -1 && door->guard_id >= 0 &&
      apicharsys->models[apicharsys->playermodelids[door->guard_id]]
              .animations[g_unk00961ae4] != 0) {
    *out1 = g_unk00961ae4;
  }
  if (DAT_00961ae0 != -1 && a->p50->animations[DAT_00961ae0] != 0) {
    *out2 = DAT_00961ae0;
  }
  if (*out1 == -1 || *out2 == -1) {
    return 0;
  }
  return 1;
}

static i32 FUN_0062b680(GameObject_s *pl, SECURITYDOOR_s *door) {
  signed char t = door->type;
  if ((u8)SecurityDoorTypes[t].u4 != 0) {
    GAMECHARACTERDATA_s *c = pl->p54->game_character;
    if ((c->flags13c & 0x2000000) == 0 && c->security_access != t) {
      CHARACTERDATA *l = pl->hat;
      if (l == 0 || l->game_character->security_access != t) {
        return 0;
      }
    }
  }
  return 1;
}

extern i32 g_unk0096059c;
extern i16 ClimbDefault;
f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                 f32 end_frame, i32 subtract_blend_out);

void NewRumbleAllPlayers(f32 a, f32 b, i32 c, i32 d);
// Player in esi (custom convention), door on the stack.
static void FUN_0062b6e0(GameObject_s *pl, SECURITYDOOR_s *door) {
  i16 anim;
  i16 alt;
  f32 dur;
  if (door->state != 2) {
    return;
  }
  if (FUN_0062b680(pl, door)) {
    door->state = 3;
    door->visitor = 0;
    if (FUN_0062b540(door, pl, &anim, &alt) == 0) {
      return;
    }
    pl->character_context = (u8)g_unk0096059c;
    pl->context_timer = 0.0f;
    pl->context_variant_flags &= 0xffffffbf;
    pl->context_animation = anim;
    pl->context_object = door;
    pl->action_movement_state = 0;
    door->visitor = pl;
    dur = AnimDuration(pl->character_id, pl->context_animation, 0.0f, 0.0f, 1);
    pl->context_duration = dur;
    if (dur <= 0.0f) {
      pl->context_duration = 1.0f;
    }
    door->animation.requested_animation_id = alt;
    door->visitor = pl;
    pl->movement_facing_angle = door->y_rotation + (i16)0x8000;
    door->player_visitor = pl->flags1fc >> 7;
    return;
  }
  if (door->flags & 0x1000) {
    door->state = 4;
    door->animation.requested_animation_id = g_unk00961ae8;
    if (ClimbDefault != -1 && ((i32 *)pl->p50->animations)[ClimbDefault] != 0) {
      pl->character_context = (u8)g_unk0096059c;
      pl->context_object = door;
      pl->context_animation = ClimbDefault;
      pl->context_timer = 0.0f;
      pl->context_variant_flags &= 0xffffffbf;
      pl->action_movement_state = 0;
      door->visitor = pl;
      dur =
          AnimDuration(pl->character_id, pl->context_animation, 0.0f, 0.0f, 1);
      pl->context_duration = dur;
      if (dur <= 0.0f) {
        pl->context_duration = 1.0f;
      }
      door->visitor = pl;
      pl->movement_facing_angle = door->y_rotation + (i16)0x8000;
    }
  }
  GameAudio_PlaySfx(0x45, 0, 0, 0);
  NewRumbleAllPlayers(0.0f, 0.2f, 0, 1);
}

struct GIZMOBLOWUPTYPE_s;
extern GIZMOBLOWUPTYPE_s *g_unk00ac739c;
GIZMOBLOWUP_s *SuperCarry_CarryingType(GameObject_s *object,
                                       GIZMOBLOWUPTYPE_s *type);

i32 FUN_0062b910(WORLDINFO_s *world, GameObject_s *obj) {
  f32 y;
  f32 d;
  if ((void *)SuperCarry_CarryingType(
          obj, (GIZMOBLOWUPTYPE_s *)g_unk00ac739c) != 0) {
    y = obj->radius + 0.25;
    if (SecurityDoor_FindNearest(world, &obj->lower_position, (i32)obj, &d,
                                 g_unk00964b04, -1) != 0) {
      bool less;
      {
        f32 distance = d, limit = y * y;
        less = distance < limit;
      }
      if (less) {
        return 1;
      }
    }
  }
  return 0;
}

extern i32 g_unk00960500;
extern u32 g_unk0095f730;
extern f32 FRAMETIME;
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
i32 ObjLandReady(GameObject_s *obj);

void FUN_0062b9a0(WORLDINFO_s *world, GameObject_s *o) {
  f32 *playing = 0;
  if (g_unk0096059c == -1) {
    return;
  }
  i32 id2 = -1;
  if (o->character_context == g_unk0096059c) {
    SECURITYDOOR_s *cur = (SECURITYDOOR_s *)o->context_object;
    if (cur != 0) {
      cur->flags |= 0x80;
      cur = (SECURITYDOOR_s *)o->context_object;
      if (FUN_0062b680(o, cur)) {
        cur->flags |= 0x100;
      }
    }
    if (((i32 *)o->p50->animations)[o->context_animation] == 0 ||
        (playing = AnimPlaying((ANIMPACKET_s *)&o->anim_time,
                               o->context_animation, 1, 0)) != 0) {
      f32 t = FRAMETIME;
      t = o->context_timer + t;
      o->context_timer = t;
      if (o->context_duration <= t) {
        o->character_context = -1;
        return;
      }
      if (playing != 0) {
        AnimListFrame(o->p50, o->context_animation, 0);
      }
    }
  } else if (o->b24c != -1) {
    i32 carry = 0;
    i32 id1 = -1;
    f32 d;
    f32 rad;
    SECURITYDOOR_s *res;
    if (ObjLandReady(o) != 0) {
      id2 = g_unk00964b04;
      carry = 1;
    } else if (g_unk00964b04 != -1 &&
               (void *)SuperCarry_CarryingType(
                   o, (GIZMOBLOWUPTYPE_s *)g_unk00ac739c) != 0 &&
               (g_unk00960500 == -1 || o->context_phase != g_unk00960500)) {
      id1 = g_unk00964b04;
      carry = 1;
    }
    rad = o->radius + 0.75;
    res = SecurityDoor_FindNearest(world, &o->lower_position, (i32)(char *)o,
                                   &d, id1, id2);
    if (res == 0) {
      return;
    }
    f32 dist = d;
    rad *= rad;
    if (dist < rad) {
      res->flags |= 0x80;
      if (FUN_0062b680(o, res)) {
        res->flags |= 0x100;
      }
      if (carry != 0) {
        rad = o->radius + 0.25;
        rad *= rad;
        if (dist < rad) {
          if (*(u32 *)((char *)o->p112c + 8) & g_unk0095f730) {
            FUN_0062b6e0(o, res);
          }
        }
      }
    }
  }
}

i32 SteerTowardsTarget(GameObject_s *o) {
  SteerTarget *t = (SteerTarget *)o->context_object;
  o->target_velocity.x = (t->x - o->position.x) * 5.0;
  o->target_velocity.z = (t->z - o->position.z) * 5.0;
  return 0;
}

struct GameObject_s;
extern GameObject_s *Player[8];
extern i32 g_unk00960e94;

i32 FUN_0062bc00(i16 *id) {
  GameObject_s *o;
  if (Player[0] != NULL &&
      (Player[0]->p54->game_character->flags13c & 0x2000000))
    o = Player[0];
  else if (Player[1] != NULL &&
           (Player[0]->p54->game_character->flags13c & 0x2000000))
    o = Player[1];
  else
    return 0;
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  if (world != NULL) {
    SECURITYDOORSYS *sys = world->securitydoor_sys;
    if (sys != NULL) {
      SECURITYDOOR *door = sys->doors;
      for (i32 i = 0; i < sys->count; i++, door++) {
        if (door->b7 && o != NULL && *id == g_unk00960e94)
          return 1;
      }
    }
  }
  return 0;
}

void SecurityDoor_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo != NULL) {
    SECURITYDOOR *door = (SECURITYDOOR *)gizmo->object;
    if (door != NULL) {
      if (active != 0 && !door->active) {
        i32 visible = door->visible;
        FUN_00629fa0(door);
        door->visible = visible;
        SecurityDoor_PlatsOnOff(door, door->visible);
      }
      door->active = active != 0;
    }
  }
}

ADDGIZMOTYPE *SecurityDoors_RegisterGizmo(i32 type_id) {
  static char *name = "SecurityDoor";
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(SECURITYDOORPROGRESS);
  addtype.fns.get_max_gizmos_fn = SecurityDoors_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = SecurityDoors_AddGizmos;
  addtype.fns.early_update_fn = SecurityDoors_EarlyUpdate;
  addtype.fns.late_update_fn = SecurityDoors_LateUpdate;
  addtype.fns.draw_fn = SecurityDoors_Draw;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = SecurityDoor_GetGizmoName;
  addtype.fns.get_output_fn = SecurityDoor_GetOutput;
  addtype.fns.get_output_name_fn = SecurityDoor_GetOutputName;
  addtype.fns.get_num_outputs_fn = SecurityDoor_GetNumOutputs;
  addtype.fns.activate_fn = SecurityDoor_Activate;
  addtype.fns.activate_rev_fn = NULL;
  addtype.fns.set_visibility_fn = SecurityDoor_SetVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = SecurityDoor_GetPos;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = SecurityDoors_AllocateProgressData;
  addtype.fns.clear_progress_fn = SecurityDoors_ClearProgress;
  addtype.fns.store_progress_fn = SecurityDoors_StoreProgress;
  addtype.fns.reset_fn = SecurityDoors_Reset;
  addtype.fns.reserve_buffer_space_fn = SecurityDoors_ReserveBufferSpace;
  addtype.fns.load_fn = SecurityDoors_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = SecurityDoors_AddLevelSfx;
  return &addtype;
}
