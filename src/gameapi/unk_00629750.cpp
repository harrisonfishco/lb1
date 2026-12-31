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
#include <stddef.h>
#include <string.h>

i32 g_unk00964b04 = -1;
char *SecurityDoor_OutputName = "Opened";
static SECURITYDOORTYPE *SecurityDoorTypes = 0;

static f32 NuSinApprox(i32 angle);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

typedef struct SECURITYDOOR_s {
  u8 pad0[0x140];
  char name[0x10];  // 0x140
  nuvec_s position; // 0x150
  u8 pad15c[0x160 - 0x15c];
  i16 plats[5];    // 0x160, -1 = none
  i16 s16a;        // 0x16a
  u16 active : 1;  // 0x16c
  u16 visible : 1; // 0x16c bit 1
  u16 open : 1;    // 0x16c bit 2
  u16 b3 : 1;
  u16 b4 : 1;
  u16 b5 : 1;
  u16 b6 : 1;
  u16 b7 : 1; // 0x16c bit 7, cleared every frame
  u16 b8 : 1; // 0x16c bit 8, cleared every frame
  u16 state;  // 0x16e, 8 = fully open
  u8 pad170[0x1ba - 0x170];
  char type; // 0x1ba
  u8 pad1bb[0x1c4 - 0x1bb];
  u32 special1c4[3]; // 0x1c4, nuhspecial_s
} SECURITYDOOR;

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

struct PosRotView {
  char pad0[0x150];
  f32 pos[3];
  char pad15c[0x16a - 0x15c];
  i16 rot;
  char pad16c[0x1c4 - 0x16c];
  u32 special[3];
};
struct DrawMtxView {
  char pad0[0x20];
  f32 f20;
  char pad24[4];
  f32 f28;
  char pad2c[4];
  f32 pos[3];
};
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

static void SecurityDoor_GetCurrentPosAndYRot(PosRotView *o, f32 *pos,
                                              i16 *rot) {
  *(nuvec_s *)pos = *(nuvec_s *)o->pos;
  *rot = o->rot;
  if (NuSpecialExistsFn((nuhspecial_s *)o->special)) {
    DrawMtxView *m =
        (DrawMtxView *)NuSpecialGetDrawMtx((nuhspecial_s *)o->special);
    *rot = (i16)NuAtan2D(m->f20, m->f28);
    *(nuvec_s *)pos = *(nuvec_s *)m->pos;
  }
}

void EvalAnim(nuhspecial_s *special, f32 frame, numtx_s *matrix, i32 flags);

static void FUN_00629950(SECURITYDOOR *door, WORLDINFO_s *world, f32 frame_a,
                         f32 frame_b) {
  nuvec_s pos;
  nuvec_s v = {0.0f, 0.0f, 0.0f};
  i16 rot;
  SECURITYDOOR_s *m = door;
  SecurityDoor_GetCurrentPosAndYRot((PosRotView *)door, &pos.x, &rot);
  if (SecurityDoorTypes[door->type].anim0 != -1) {
    NuMtxSetTranslation((numtx_s *)m, &v);
    NuMtxRotateY((numtx_s *)m, (u16)rot);
    NuMtxTranslate((numtx_s *)m, &pos);
  }
  {
    i16 a = SecurityDoorTypes[door->type].anim3;
    if (a != -1) {
      EvalAnim(&world->lev_objs[a].special, frame_b,
               (numtx_s *)((char *)m + 0xc0), 0);
      v.x = SecurityDoorTypes[door->type].unk28[0];
      v.y = SecurityDoorTypes[door->type].unk28[1];
      v.z = SecurityDoorTypes[door->type].unk28[2];
      NuMtxTranslate((numtx_s *)((char *)m + 0xc0), &v);
      NuMtxRotateY((numtx_s *)((char *)m + 0xc0), (u16)rot);
      NuMtxTranslate((numtx_s *)((char *)m + 0xc0), &pos);
    }
  }
  {
    i16 a = SecurityDoorTypes[door->type].anim4;
    if (a != -1) {
      EvalAnim(&world->lev_objs[a].special, frame_b,
               (numtx_s *)((char *)m + 0x100), 0);
      v.x = -SecurityDoorTypes[door->type].unk28[0];
      v.y = SecurityDoorTypes[door->type].unk28[1];
      v.z = SecurityDoorTypes[door->type].unk28[2];
      NuMtxTranslate((numtx_s *)((char *)m + 0x100), &v);
      NuMtxRotateY((numtx_s *)((char *)m + 0x100), (u16)rot);
      NuMtxTranslate((numtx_s *)((char *)m + 0x100), &pos);
    }
  }
  {
    i16 a = SecurityDoorTypes[door->type].anim1;
    if (a != -1) {
      EvalAnim(&world->lev_objs[a].special, frame_a,
               (numtx_s *)((char *)m + 0x40), 0);
      if (SecurityDoorTypes[door->type].anim3 != -1) {
        v.x = SecurityDoorTypes[door->type].unk1c[0] -
              SecurityDoorTypes[door->type].unk28[0];
        v.y = SecurityDoorTypes[door->type].unk1c[1] -
              SecurityDoorTypes[door->type].unk28[0];
        v.z = SecurityDoorTypes[door->type].unk1c[2] -
              SecurityDoorTypes[door->type].unk28[0];
        NuMtxTranslate((numtx_s *)((char *)m + 0x40), &v);
        NuMtxMul((numtx_s *)((char *)m + 0x40), (numtx_s *)((char *)m + 0x40),
                 (numtx_s *)((char *)m + 0xc0));
      } else {
        v.x = SecurityDoorTypes[door->type].unk1c[0];
        v.y = SecurityDoorTypes[door->type].unk1c[1];
        v.z = SecurityDoorTypes[door->type].unk1c[2];
        NuMtxTranslate((numtx_s *)((char *)m + 0x40), &v);
        NuMtxRotateY((numtx_s *)((char *)m + 0x40), (u16)rot);
        NuMtxTranslate((numtx_s *)((char *)m + 0x40), &pos);
      }
    }
  }
  {
    i16 a = SecurityDoorTypes[door->type].anim2;
    if (a != -1) {
      EvalAnim(&world->lev_objs[a].special, frame_a,
               (numtx_s *)((char *)m + 0x80), 0);
      if (SecurityDoorTypes[door->type].anim4 != -1) {
        v.x = -SecurityDoorTypes[door->type].unk1c[0] -
              -SecurityDoorTypes[door->type].unk28[0];
        v.y = SecurityDoorTypes[door->type].unk1c[1] -
              SecurityDoorTypes[door->type].unk28[1];
        v.z = SecurityDoorTypes[door->type].unk1c[2] -
              SecurityDoorTypes[door->type].unk28[2];
        NuMtxTranslate((numtx_s *)((char *)m + 0x80), &v);
        NuMtxMul((numtx_s *)((char *)m + 0x80), (numtx_s *)((char *)m + 0x80),
                 (numtx_s *)((char *)m + 0x100));
      } else {
        v.x = -SecurityDoorTypes[door->type].unk1c[0];
        v.y = SecurityDoorTypes[door->type].unk1c[1];
        v.z = SecurityDoorTypes[door->type].unk1c[2];
        NuMtxTranslate((numtx_s *)((char *)m + 0x80), &v);
        NuMtxRotateY((numtx_s *)((char *)m + 0x80), (u16)rot);
        NuMtxTranslate((numtx_s *)((char *)m + 0x80), &pos);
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
      door->s16a = EdFileReadShort();
      door->type = 0;
      if (version >= 2 && GizmoFileReadName(name))
        door->type = SecurityDoor_FindTypeIX(name);
      memset(door->special1c4, 0, sizeof(door->special1c4));
      if (version >= 3 && GizmoFileReadName(name))
        NuSpecialFind(world->current_gscn, (nuhspecial_s *)door->special1c4,
                      name, 1);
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
  char *obj = (char *)door;
  i16 *plat = door->plats;
  do {
    struct E {
      u16 v;
      u16 p;
    };
    struct T {
      char pad[8];
      E e[1];
      char pad2[0x8c - 12];
    };
    u16 t;
    T *types;
    *plat = -1;
    types = (T *)SecurityDoorTypes;
    t = types[door->type].e[i].v;
    if (t != 0xffff)
      *plat = NewPlatPickupInst(obj, (i16)t);
    i++;
    plat++;
    obj += 0x40;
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

struct Unk629eb0List {
  char *data;
  i32 count;
};

void Unk_00629eb0(WORLDINFO_s *obj) {
  if (obj) {
    Unk629eb0List *l = (Unk629eb0List *)obj->securitydoor_sys;
    if (l) {
      for (i32 i = 0; i < l->count; i++) {
        SecurityDoor_CreatePlats((SECURITYDOOR *)(l->data + i * 0x1d0));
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

static void FUN_00629fa0(char *o) {
  i32 i;
  i16 *pi;
  i32 n;
  f32 shadow;
  *(f32 *)(o + 0x178) = 0.0f;
  *(f32 *)(o + 0x174) = 0.0f;
  *(f32 *)(o + 0x17c) = 0.4f;
  NuVecRotateY((nuvec_s *)(o + 0x174), (nuvec_s *)(o + 0x174),
               *(u16 *)(o + 0x16a));
  NuVecAdd((nuvec_s *)(o + 0x174), (nuvec_s *)(o + 0x174),
           (nuvec_s *)(o + 0x150));
  NewTerrPlatformsOff();
  shadow = GameShadow(0, (nuvec_s *)(o + 0x174), g_unk009ca98c, -1);
  i = 0;
  *(f32 *)(o + 0x178) = shadow;
  if (shadow != 2000000.0) {
    *(f32 *)(o + 0x178) = shadow + (f64)0.005f;
    FindAnglesZX(&ShadNorm, (u16 *)(o + 0x18c), (u16 *)(o + 0x18e));
  }
  *(f32 *)(o + 0x1c0) = 1.0f;
  *(f32 *)(o + 0x1bc) = 0.0f;
  *(i16 *)(o + 0x16e) = 0;
  *(u16 *)(o + 0x16c) = (*(u16 *)(o + 0x16c) & 0xffb3) | 3;
  *(f32 *)(o + 0x190) = 1.0f;
  FUN_00629950((SECURITYDOOR *)o, WORLD, 1.0f, 1.0f);
  pi = (i16 *)(o + 0x160);
  n = 5;
  do {
    PlatInstRotate(*pi, 1);
    pi++;
    n--;
  } while (n != 0);
  *(u16 *)(o + 0x16c) &= 0xc3ff;
  *(i16 *)(o + 0x1b8) = -1;
  for (i = 0; i < apicharsys->loaded_model_count; i++) {
    i16 s = apicharsys->models[i].model_id;
    if (apicharsys->char_data[s].game_character->security_guard ==
        *(i8 *)(o + 0x1ba)) {
      *(i16 *)(o + 0x1b8) = s;
      if (g_unk00961b04 != -1 &&
          apicharsys->models[i].animations[g_unk00961b04] != 0) {
        *(u16 *)(o + 0x16c) |= 0x400;
      }
      if (g_unk00961b08 != -1 &&
          apicharsys->models[i].animations[g_unk00961b08] != 0) {
        *(u16 *)(o + 0x16c) |= 0x2000;
      }
      if (g_unk00961ae8 != -1 &&
          apicharsys->models[i].animations[g_unk00961ae8] != 0) {
        *(u16 *)(o + 0x16c) |= 0x1000;
      }
      if (g_unk00961aec != -1 &&
          apicharsys->models[i].animations[g_unk00961aec] != 0 &&
          g_unk00961af0 != -1 &&
          apicharsys->models[i].animations[g_unk00961af0] != 0 &&
          g_unk00961af4 != -1 &&
          apicharsys->models[i].animations[g_unk00961af4] != 0) {
        *(u16 *)(o + 0x16c) |= 0x800;
        break;
      }
    }
  }
  if ((SecurityDoorTypes[*(i8 *)(o + 0x1ba)].type_flags & 1) &&
      (*(u16 *)(o + 0x16c) & 0x400)) {
    ResetMiniAnimPacket((MINIANIMPACKET_s *)(o + 0x194), g_unk00961b04);
  } else {
    ResetMiniAnimPacket((MINIANIMPACKET_s *)(o + 0x194), g_unk00961ae4);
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
      t->unk70[3] = t->unk70[2] = 1.0f;
      if (t->anim3 != -1 && world->lev_objs[t->anim3].active) {
        t->unk70[2] =
            NuSpecialGetAnimEndFrame(&world->lev_objs[t->anim3].special);
        nuinstanim_s *a =
            NuSpecialGetInstAnim(&world->lev_objs[t->anim3].special);
        if (a != NULL)
          t->unk70[3] = a->tfactor;
      }
      if (t->anim4 != -1 && world->lev_objs[t->anim4].active) {
        frame = NuSpecialGetAnimEndFrame(&world->lev_objs[t->anim4].special);
        nuinstanim_s *a =
            NuSpecialGetInstAnim(&world->lev_objs[t->anim4].special);
        if (a != NULL)
          t->unk70[3] = a->tfactor;
      }
      if (frame > t->unk70[2])
        t->unk70[2] = frame;
      t->unk70[1] = t->unk70[0] = 1.0f;
      if (t->anim1 != -1 && world->lev_objs[t->anim1].active) {
        t->unk70[0] =
            NuSpecialGetAnimEndFrame(&world->lev_objs[t->anim1].special);
        nuinstanim_s *a =
            NuSpecialGetInstAnim(&world->lev_objs[t->anim1].special);
        if (a != NULL)
          t->unk70[1] = a->tfactor;
      }
      if (t->anim2 != -1 && world->lev_objs[t->anim2].active) {
        frame = NuSpecialGetAnimEndFrame(&world->lev_objs[t->anim2].special);
        nuinstanim_s *a =
            NuSpecialGetInstAnim(&world->lev_objs[t->anim2].special);
        if (a != NULL)
          t->unk70[1] = a->tfactor;
      }
      if (frame > t->unk70[0])
        t->unk70[0] = frame;
      t->sfx[0] = -1;
      LOADSFX0062A250(&t->sfx[0], t->sfx_name[0]);
      LOADSFX0062A250(&t->sfx[1], t->sfx_name[1]);
      t->unk88 = 1.0f;
      if (t->anim5 != -1 && world->lev_objs[t->anim5].active) {
        nuinstanim_s *a =
            NuSpecialGetInstAnim(&world->lev_objs[t->anim5].special);
        if (a != NULL)
          t->unk88 = a->tfactor;
        t->unk84 = NuSpecialGetAnimEndFrame(&world->lev_objs[t->anim5].special);
      }
    }
    SECURITYDOOR *door = sys->doors;
    if (door != NULL) {
      for (i32 i = 0; i < sys->count; i++, door++) {
        FUN_00629fa0((char *)door);
        if (progress != NULL && i < 32) {
          i32 word = i / 32;
          u32 bit = 1 << (i & 31);
          door->visible = (progress->visible[word] & bit) != 0;
          door->active = (progress->active[word] & bit) != 0;
          door->open = (progress->open[word] & bit) != 0;
          if (door->open) {
            *(f32 *)((char *)door + 0x190) = 1.0f;
            door->state = 8;
            *(i32 *)((char *)door + 0x15c) = 0;
            FUN_00629950(door, world, SecurityDoorTypes[door->type].unk70[0],
                         SecurityDoorTypes[door->type].unk70[2]);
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
struct Unk62a600Type {
  char pad0[0x34];
  nuvec_s hold; // 0x34
  char pad40[0x44 - 0x40];
  u32 type_flags; // 0x44
  char pad48[0x52 - 0x48];
  u16 anim52; // 0x52
  char pad54[0x68 - 0x54];
  void (*callback)(void *door, nuvec_s *pos, i32 arg); // 0x68
  char pad6c[0x70 - 0x6c];
  f32 frame_max;  // 0x70
  f32 frame_rate; // 0x74
  char pad78[0x80 - 0x78];
  u16 sfx_open;  // 0x80
  u16 sfx_close; // 0x82
  f32 f84;       // 0x84
  f32 f88;       // 0x88
};

struct Unk62a600Door {
  char pad0[0x150];
  nuvec_s pos;       // 0x150
  GameObject_s *obj; // 0x15c
  char pad160[0x16c - 0x160];
  u16 flags; // 0x16c
  u16 state; // 0x16e
  char pad170[0x190 - 0x170];
  f32 frame;   // 0x190
  u32 mini[6]; // 0x194
  u8 f1ac;     // 0x1ac
  char pad1ad[0x1b2 - 0x1ad];
  i16 s1b2; // 0x1b2
  i16 s1b4; // 0x1b4
  i16 s1b6; // 0x1b6
  u16 s1b8; // 0x1b8
  i8 type;  // 0x1ba
  char pad1bb[0x1bc - 0x1bb];
  f32 f1bc; // 0x1bc
  f32 f1c0; // 0x1c0
  char pad1c4[0x1d0 - 0x1c4];
};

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
    (door)->frame = (type)->frame_max;                                         \
    if ((door)->flags & 0x800) {                                               \
      (door)->s1b6 = g_unk00961af4;                                            \
    }                                                                          \
    if ((type)->sfx_close != 0xffff) {                                         \
      GameAudio_PlaySfxById((i16)(type)->sfx_close, &(door)->pos, 0, 0);       \
    }                                                                          \
    NewRumbleAllPlayers(0.0f, 0.0f, 2, 0);                                     \
  }

void SecurityDoors_LateUpdate(void *world_ptr, void *sys_ptr, f32 dt) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  SECURITYDOORSYS *sys = (SECURITYDOORSYS *)sys_ptr;
  if (world == NULL || sys == NULL) {
    return;
  }
  Unk62a600Door *door = (Unk62a600Door *)sys->doors;
  if (door == NULL) {
    return;
  }
  for (i32 i = 0; i < sys->count; i++, door++) {
    Unk62a600Type *type =
        ((Unk62a600Type *)&SecurityDoorTypes[door->type].name);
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
            door->s1b6 = g_unk00961aec;
          } else {
            ResetMiniAnimPacket((MINIANIMPACKET_s *)door->mini, g_unk00961aec);
          }
          if (type->sfx_open != 0xffff) {
            GameAudio_PlaySfxById((i16)type->sfx_open, &door->pos, 0, 0);
          }
        } else {
          if (type->sfx_open != 0xffff) {
            GameAudio_PlaySfxById((i16)type->sfx_open, &door->pos, 0, 0);
          }
        }
        NewRumbleAllPlayers(0.0f, 0.0f, 2, 0);
      }
      break;
    case 1:
      door->flags |= 0x4000;
      t = (f32)(FRAMETIME * 60.0 * type->frame_rate + door->frame);
      door->frame = t;
      if (type->frame_max <= t) {
        door->frame = type->frame_max;
        if (door->flags & 0x800) {
          door->flags |= 0x4000;
          if (door->f1ac & 1) {
            door->state = 2;
            door->s1b6 = g_unk00961af0;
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
      if (door->obj == NULL || (door->f1ac & 1)) {
        door->flags |= 4;
      }
      if (door->flags & 4) {
        SECURITYDOORCLOSE0062A600(door, type);
      }
      break;
    case 4:
      door->flags |= 0x4000;
      if (door->flags & 0x800) {
        if (door->f1ac & 1) {
          door->state = 2;
          door->s1b6 = g_unk00961af0;
        }
      } else {
        door->state = 2;
      }
      if (door->state == 2) {
        GameObject_s *o = door->obj;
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
        if (!(door->flags & 0x800) || door->s1b6 != g_unk00961af4 ||
            (AnimPacket_MiniToFull((MINIANIMPACKET_s *)door->mini,
                                   (ANIMPACKET_s *)full),
             AnimPlaying((ANIMPACKET_s *)full, door->s1b6, 1, 0) != NULL)) {
          door->state = 7;
        }
      }
      if (door->state != 7) {
        break;
      }
    case 7:
      door->flags |= 0x4000;
      t = (f32)(door->frame - FRAMETIME * 60.0 * type->frame_rate);
      door->frame = t;
      if (t <= 1.0f) {
        door->frame = 1.0f;
        if (door->flags & 0x800) {
          door->flags |= 0x4000;
          if (door->f1ac & 1) {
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
    if ((door->flags & 0x4000) && (i16)door->s1b8 >= 0) {
      door->s1b4 = door->s1b2;
      UpdateMiniAnimPacket(
          &apicharsys->models[(
              (i16 *)(char *)apicharsys->playermodelids)[(i16)door->s1b8]],
          (MINIANIMPACKET_s *)door->mini, (f32)(FRAMETIME * 30.0), 1.0f,
          FRAMETIME);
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
    if (SecurityDoorTypes[door->type].callback2 != NULL) {
      nuvec_s pos;
      i16 rot;
      nuvec_s v;
      SecurityDoor_GetCurrentPosAndYRot((PosRotView *)door, &pos.x, &rot);
      v = type->hold;
      NuVecRotateY(&v, &v, (u16)rot + 0x8000);
      NuVecAdd(&v, &v, &pos);
      ((void (*)(void *, nuvec_s *, i32))SecurityDoorTypes[door->type]
           .callback2)(door, &v, 0);
    }
    if (door->f1bc != want) {
      door->f1bc = SeekLinearF(door->f1bc, want, (f32)(FRAMETIME * 4.0));
    }
    if (door->flags & 0x40) {
      u16 a = type->anim52;
      if (a != 0xffff && world->lev_objs[(i16)a].active != 0) {
        f32 prev = door->f1c0;
        f32 cur = (f32)(FRAMETIME * 60.0 * type->f88 + door->f1c0);
        door->f1c0 = cur;
        if (type->f84 <= cur) {
          door->f1c0 = type->f84;
        }
        GameObject_s *o = door->obj;
        if (o != NULL && o->b257 == 0) {
          if (25.0 > prev && door->f1c0 >= 25.0) {
            PlayGruntSfx(o);
          }
        }
        if (prev < 40.0f && door->f1c0 >= 40.0f) {
          GameAudio_PlaySfx(0x97, &door->pos, 0, 0);
        }
      }
    }
  }
}

struct Unk62acf0Entry {
  char pad0[0x150];
  nuvec_s pos150;
  nuvec_s pos15c_pad;
  char pad168[4];
  u16 flags16c;
  char pad16e[6];
  nuvec_s pos174;
  char pad180[0x1ba - 0x180];
  i8 f1ba;
  char pad1bb[0x1d0 - 0x1bb];
};
struct Unk62acf0List {
  Unk62acf0Entry *entries;
  i32 count;
};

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

struct Unk62adf0AnimPacket {
  u32 data[0x12];
};
struct Unk62adf0Door {
  numtx_s mtx[5];
  char pad140[0x16c - 0x140];
  u16 flags;  // 0x16c
  u16 pad16e; // 0x16e
  u16 yrot;   // 0x170
  u16 pad172;
  nuvec_s target;  // 0x174
  nuvec_s locator; // 0x180
  u16 target_xrot; // 0x18c
  u16 target_zrot; // 0x18e
  u32 pad190;      // 0x190
  u32 mini[8];     // 0x194
  u8 pad1b4[0x1b8 - 0x1b4];
  i16 character_id; // 0x1b8
  i8 type;          // 0x1ba
  u8 pad1bb;
  f32 target_alpha; // 0x1bc
  f32 frame;        // 0x1c0
  char pad1c4[0x1d0 - 0x1c4];
};
struct Unk62adf0Anim {
  i16 id;
  u16 pad2;
};
struct Unk62adf0Type {
  char pad0[6];
  Unk62adf0Anim anim[5]; // 0x06
  char pad1a[0x34 - 0x1a];
  nuvec_s hold; // 0x34
  char pad40[0x52 - 0x40];
  i16 anim5;      // 0x52
  nuvec_s offset; // 0x54
  char pad60[0x64 - 0x60];
  u32 (*callback)(void *door, void *character_data, u32 flags); // 0x64
  char pad68[0x84 - 0x68];
  f32 frame_max; // 0x84
  char pad88[0x8c - 0x88];
};

Unk62acf0Entry *SecurityDoor_FindNearest(WORLDINFO_s *world, nuvec_s *pos,
                                         i32 mode, f32 *out, i32 id1, i32 id2) {
  f32 best = 1e9f;
  Unk62acf0Entry *result;
  Unk62acf0Entry *e;
  Unk62acf0List *list;
  i32 i;
  result = 0;
  if (world == 0)
    return 0;
  list = (Unk62acf0List *)world->securitydoor_sys;
  if (list == 0)
    return 0;
  e = list->entries;
  for (i = 0; i < list->count; i++, e++) {
    f32 d;
    if (id1 != -1 && e->f1ba != id1)
      continue;
    if (id2 != -1 && e->f1ba == id2)
      continue;
    if (mode != 0) {
      if (!(e->flags16c & 2) || !(e->flags16c & 1) || (e->flags16c & 4))
        continue;
      d = NuVecDistSqr(pos, &e->pos174, 0);
    } else {
      d = NuVecDistSqr(pos, &e->pos150, 0);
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
  Unk62adf0Door *door = (Unk62adf0Door *)sys->doors;
  NuFmod(GameTimer.time_elapsed, 5.0f);
  NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f);
  for (i32 i = 0; i < sys->count; i++, door++) {
    Unk62adf0Type *type;
    nuvec_s pos;
    u16 rot;
    numtx_s mtx;
    door->flags &= 0x7ff7;
    if (!(door->flags & 2))
      continue;
    type = (Unk62adf0Type *)&SecurityDoorTypes[door->type].name;
    for (i16 k = 0; k < 5; k++) {
      if (type->anim[k].id != -1 && world->lev_objs[type->anim[k].id].active) {
        mtx = door->mtx[k];
        if (NuSpecialDrawAt(&world->lev_objs[type->anim[k].id].special, &mtx))
          door->flags |= 8;
      }
    }
    SecurityDoor_GetCurrentPosAndYRot((PosRotView *)door, &pos.x, (i16 *)&rot);
    if (door->character_id >= 0 && (door->flags & 0x4000) &&
        APICharacterLoaded(door->character_id) != NULL) {
      Unk62adf0AnimPacket packet;
      numtx_s locators[20];
      NuMtxSetTranslation(&mtx, &type->hold);
      NuMtxRotateY(&mtx, rot + 0x8000);
      NuMtxTranslate(&mtx, &pos);
      AnimPacket_MiniToFull((MINIANIMPACKET_s *)door->mini,
                            (ANIMPACKET_s *)&packet);
      if (Cheats_CheckFlags(1))
        SetZeroLights();
      u32 flags =
          apicharsys->char_data[door->character_id].game_character->layer_mask;
      i32 layer =
          apicharsys->char_data[door->character_id].game_character->hat_layer;
      if (layer != -1)
        flags &= ~(1 << layer);
      if (SecurityDoorTypes[door->type].callback != 0)
        flags = ((u32 (*)(void *, void *, u32))SecurityDoorTypes[door->type]
                     .callback)(
            door, &apicharsys->char_data[door->character_id], flags);
      if (GameDrawCharacterModel(
              (char *)&apicharsys
                  ->models[apicharsys->playermodelids[door->character_id]]
                  .model_id,
              &packet, &mtx, NULL, NULL, locators, NULL, flags,
              &apicharsys->char_data[door->character_id]))
        door->flags |= 8;
      if (Cheats_CheckFlags(1))
        SetLevelLights(world->rtl_set, 1.0f);
      i32 locator = apicharsys->char_data[door->character_id]
                        .game_character->head_locator;
      if (locator != -1) {
        NuMtxGetTranslation(&locators[locator], &door->locator);
        door->flags |= 0x8000;
      }
    }
    if (door->target_alpha > 0.0f)
      FloorTarget_Draw(world, &door->target, door->target_xrot,
                       door->target_zrot, door->target_alpha, 1.0f, -1, -1);
    if (type->anim5 != -1 && (door->flags & 0x40) &&
        door->frame < type->frame_max && world->lev_objs[type->anim5].active) {
      EvalAnim(&world->lev_objs[type->anim5].special, door->frame, &mtx, 0);
      NuMtxTranslate(&mtx, &type->offset);
      NuMtxRotateY(&mtx, rot);
      NuMtxTranslate(&mtx, &pos);
      NuMtxPreRotateY(&mtx, door->yrot);
      NuSpecialDrawAt(&world->lev_objs[type->anim5].special, &mtx);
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

struct SecDoorView_0062b680 {
  char pad0[0x1ba];
  signed char type;
};
struct SecChar_0062b680 {
  char pad0[0x13c];
  u32 flags;
  char pad1[0x235 - 0x140];
  signed char c235;
};
struct SecLink_0062b680 {
  char pad0[0x24];
  SecChar_0062b680 *ch;
};

struct SecDoorView_0062b540 {
  char pad0[0x1b8];
  i16 c1b8;
  signed char type;
};

extern i16 DAT_00961ae0;
extern i16 DAT_00961af8;
extern i16 g_unk00961b00;

static i32 FUN_0062b540(SecDoorView_0062b540 *door, GameObject_s *a, i16 *out2,
                        i16 *out1) {
  if (a == 0 || door == 0 || out2 == 0 || out1 == 0) {
    return 0;
  }
  *out1 = -1;
  *out2 = -1;
  if (door->type == SecurityDoor_FindTypeIX("LoveHearts")) {
    if (g_unk00961b00 != -1 && door->c1b8 >= 0 &&
        apicharsys->models[apicharsys->playermodelids[door->c1b8]]
                .animations[g_unk00961b00] != 0) {
      *out1 = g_unk00961b00;
    }
  } else if (door->type == SecurityDoor_FindTypeIX("NoDoor")) {
    if (DAT_00961af8 != -1 && door->c1b8 >= 0 &&
        apicharsys->models[apicharsys->playermodelids[door->c1b8]]
                .animations[DAT_00961af8] != 0) {
      *out1 = DAT_00961af8;
    }
  }
  if (*out1 == -1 && g_unk00961ae4 != -1 && door->c1b8 >= 0 &&
      apicharsys->models[apicharsys->playermodelids[door->c1b8]]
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

static i32 FUN_0062b680(GameObject_s *pl, SecDoorView_0062b680 *door) {
  signed char t = door->type;
  if ((u8)SecurityDoorTypes[t].unk04 != 0) {
    SecChar_0062b680 *c = (SecChar_0062b680 *)pl->p54->game_character;
    if ((c->flags & 0x2000000) == 0 && c->c235 != t) {
      SecLink_0062b680 *l = (SecLink_0062b680 *)pl->hat;
      if (l == 0 || l->ch->c235 != t) {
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
static void FUN_0062b6e0(GameObject_s *pl, char *door) {
  i16 anim;
  i16 alt;
  f32 dur;
  if (*(i16 *)(door + 0x16e) != 2) {
    return;
  }
  if (FUN_0062b680(pl, (SecDoorView_0062b680 *)door)) {
    *(i16 *)(door + 0x16e) = 3;
    *(i32 *)(door + 0x15c) = 0;
    if (FUN_0062b540((SecDoorView_0062b540 *)door, pl, &anim, &alt) == 0) {
      return;
    }
    pl->character_context = (u8)g_unk0096059c;
    pl->context_timer = 0.0f;
    pl->context_variant_flags &= 0xffffffbf;
    pl->context_animation = anim;
    pl->context_object = (void *)door;
    pl->action_movement_state = 0;
    *(char **)(door + 0x15c) = (char *)pl;
    dur = AnimDuration(pl->character_id, pl->context_animation, 0.0f, 0.0f, 1);
    pl->context_duration = dur;
    if (dur <= 0.0f) {
      pl->context_duration = 1.0f;
    }
    *(i16 *)(door + 0x1b6) = alt;
    *(char **)(door + 0x15c) = (char *)pl;
    pl->movement_facing_angle = *(i16 *)(door + 0x16a) + (i16)0x8000;
    struct Flags16c {
      u16 b0 : 9;
      u16 b9 : 1;
    };
    ((Flags16c *)(door + 0x16c))->b9 = pl->flags1fc >> 7;
    return;
  }
  if (*(u16 *)(door + 0x16c) & 0x1000) {
    *(i16 *)(door + 0x16e) = 4;
    *(i16 *)(door + 0x1b6) = g_unk00961ae8;
    if (ClimbDefault != -1 && ((i32 *)pl->p50->animations)[ClimbDefault] != 0) {
      pl->character_context = (u8)g_unk0096059c;
      pl->context_object = (void *)door;
      pl->context_animation = ClimbDefault;
      pl->context_timer = 0.0f;
      pl->context_variant_flags &= 0xffffffbf;
      pl->action_movement_state = 0;
      *(char **)(door + 0x15c) = (char *)pl;
      dur =
          AnimDuration(pl->character_id, pl->context_animation, 0.0f, 0.0f, 1);
      pl->context_duration = dur;
      if (dur <= 0.0f) {
        pl->context_duration = 1.0f;
      }
      *(char **)(door + 0x15c) = (char *)pl;
      pl->movement_facing_angle = *(i16 *)(door + 0x16a) + (i16)0x8000;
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
    Unk62acf0Entry *cur = (Unk62acf0Entry *)o->context_object;
    if (cur != 0) {
      cur->flags16c |= 0x80;
      cur = (Unk62acf0Entry *)o->context_object;
      if (FUN_0062b680(o, (SecDoorView_0062b680 *)cur)) {
        cur->flags16c |= 0x100;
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
    Unk62acf0Entry *res;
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
      res->flags16c |= 0x80;
      if (FUN_0062b680(o, (SecDoorView_0062b680 *)res)) {
        res->flags16c |= 0x100;
      }
      if (carry != 0) {
        rad = o->radius + 0.25;
        rad *= rad;
        if (dist < rad) {
          if (*(u32 *)((char *)o->p112c + 8) & g_unk0095f730) {
            FUN_0062b6e0(o, (char *)res);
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
        FUN_00629fa0((char *)door);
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
