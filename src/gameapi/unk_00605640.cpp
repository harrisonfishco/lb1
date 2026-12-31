// gameapi/unk_00605640.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../batman/worldinfo_type_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "emptystring_unk.h"
#include "gameobject_unk.h"
#include "gamepads_unk.h"
#include "gizmo_unk.h"
#include "gizmoblowup_unk.h"
// The rest of this TU is the Mac's Whipper file (.. Whippers_RegisterGizmo
// 0x606240); callbacks named by their RegisterGizmo slot.

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include <stddef.h>

typedef struct WHIPPERSTATE_s {
  i16 s00;
  i16 s02;
  f32 f4; // 0x04
  f32 f8; // 0x08
  f32 f0c;
  f32 f10;
  f32 f14;
  f32 f18;
  f32 f1c;
  f32 f20;
  f32 f24;
  i16 sfx; // 0x28
  i16 s2a;
  i16 s2c;
  i16 s2e;
} WHIPPERSTATE;
extern i16 g_unk009619f4;
extern i16 g_unk009619f0;
extern i16 g_unk009619f8;
extern i16 g_unk00961a00;
extern i16 g_unk009619fc;
extern i16 g_unk00961a04;

extern const f32 g_unk008514d0 = -1.0f;
WHIPPERSTATE g_unk00962e74 = {-1,     -1,   0.0f, 0.0f,  0.0f,
                              -0.21f, 1.0f, 0.0f, -1.0f, 0.0f,
                              0.25f,  -1,   -1,   -1,    0};
WHIPPERSTATE *Whipper_State = &g_unk00962e74;
char *Whipper_OutputNames[1] = {"Done"};
f32 g_unk00962eac = 5.0f;
i16 *g_unk00962eb0[3] = {&g_unk009619f0, &g_unk009619f8, &g_unk00961a00};
i16 *g_unk00962ebc[3] = {&g_unk009619f4, &g_unk009619fc, &g_unk00961a04};
i32 g_unk00962ec8 = 1;
i32 g_unk00962ecc = 1;
i32 whipper_gizmotype_id = 0;
i32 g_unk00aca6b4 = 0;
i32 g_unk00aca6b8 = 0;
i32 (*g_unk00aca6bc)(i32, i32) = 0;

static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

typedef struct WHIPPER_s {
  char name[0x10];  // 0x00
  nuvec_s position; // 0x10
  nuvec_s v1c;      // 0x1c
  numtx_s mtx;      // 0x28
  f32 f68;          // 0x68
  u16 angle;        // 0x6c
  u8 b6e;           // 0x6e
  u8 active : 1;    // 0x6f
  u8 visible : 1;   // 0x6f bit 1
  u8 whipped : 1;   // 0x6f bit 2
  u8 in_use : 1;    // 0x6f bit 3
  i16 sfx;          // 0x70
  u8 b72;           // 0x72, 3 = silent
  u8 pad73[0x74 - 0x73];
  f32 f74;           // 0x74
  f32 f78;           // 0x78
  char name7c[0x10]; // 0x7c
  void *p8c;         // 0x8c

} WHIPPER;

typedef struct WHIPPERPROGRESS_s {
  u32 visible[1]; // 0x00
  u32 active[1];  // 0x04
  u32 whipped[1]; // 0x08
} WHIPPERPROGRESS;
extern i32 g_unk00960534; // the whip special move
struct GameObject_s;
extern GameObject_s *Player[8];

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
extern "C" i32 DeletePlatinst(i32 index);
extern "C" i32 NewPlatPickupInst(void *object, i32 type);

static void Whipper_RestartSfx(WHIPPER *whipper) {
  if (0) {
    // Something in this object calls these and the call is optimised out: the
    // original has a copy of each. Which function it is isn't known.
    NuCosApprox(0);
  }
  if (whipper->sfx != -1) {
    DeletePlatinst(whipper->sfx);
    whipper->sfx = -1;
  }
  if (Whipper_State->sfx != -1 && whipper->b72 != 3)
    whipper->sfx = NewPlatPickupInst(&whipper->mtx, Whipper_State->sfx);
}

extern "C" i32 EdFileReadInt(void);
extern "C" char EdFileReadChar(void);
extern "C" i16 EdFileReadShort(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);

i32 Whippers_Load(void *world_ptr, void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world->whipper_count == 0) {
    i32 version = EdFileReadInt();
    world->whipper_count = EdFileReadInt();
    for (i32 i = 0; i < world->whipper_count; i++) {
      EdFileRead(world->whippers[i].name, 0x10);
      EdFileReadNuVec(&world->whippers[i].position);
      world->whippers[i].f68 = EdFileReadFloat();
      world->whippers[i].angle = EdFileReadShort();
      world->whippers[i].b6e = EdFileReadChar();
      if (version >= 2)
        world->whippers[i].b72 = EdFileReadChar();
      else
        world->whippers[i].b72 = 0;
      if (version >= 3)
        world->whippers[i].f74 = EdFileReadFloat();
      else
        world->whippers[i].f74 = 0.0f;
      if (version >= 4)
        EdFileRead(world->whippers[i].name7c, 0x10);
      else
        world->whippers[i].name7c[0] = 0;
      world->whippers[i].sfx = -1;
      if (world->whippers[i].f68 < Whipper_State->f4)
        world->whippers[i].f68 = Whipper_State->f4;
      else if (world->whippers[i].f68 > Whipper_State->f8)
        world->whippers[i].f68 = Whipper_State->f8;
    }
    return 1;
  }
  return 0;
}

void Whippers_RestartSfxUnk006058c0(WORLDINFO_s *world) {
  for (i32 i = 0; i < world->whipper_count; i++)
    Whipper_RestartSfx(&world->whippers[i]);
}

void *Whippers_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  world->whippers = NULL;
  world->whipper_count = 0;
  if (world->current_level->max_whippers > 0) {
    world->buffer_ptr.addr = (world->buffer_ptr.addr + 3) & ~3;
    world->whippers = (WHIPPER *)world->buffer_ptr.void_ptr;
    world->buffer_ptr.addr +=
        world->current_level->max_whippers * sizeof(WHIPPER);
  }
  return world->whippers;
}

void Whippers_Reset(void *world, void *unused, void *progress);

struct GIZOBSTACLE_s;
GIZOBSTACLE_s *GizObstacle_FindByName(GIZOBSTACLESYS_s *sys, char *name);
extern WORLDINFO_s *WORLD;

static void Whipper_Place(WHIPPER *w) {
  w->f78 = 0.0f;
  w->active = 1;
  w->visible = 1;
  w->whipped = 0;
  w->in_use = 0;
  if (w->b6e == 0) {
    NuVecRotateY(&w->v1c, (nuvec_s *)&Whipper_State->f0c, w->angle);
    NuVecAdd(&w->v1c, &w->v1c, &w->position);
  } else {
    NuVecRotateY(&w->v1c, (nuvec_s *)&Whipper_State->f18, w->angle);
    NuVecAdd(&w->v1c, &w->v1c, &w->position);
    w->v1c.y -= w->f68;
  }
  NuMtxSetRotationY(&w->mtx, w->angle + 0x8000);
  NuMtxTranslate(&w->mtx, &w->v1c);
  if (w->name7c[0] != 0)
    w->p8c = GizObstacle_FindByName(WORLD->giz_obstacle_sys, w->name7c);
  else
    w->p8c = 0;
}

void Whippers_Reset(void *world_ptr, void *unused, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  WHIPPERPROGRESS *progress = (WHIPPERPROGRESS *)progress_ptr;
  if (world == NULL || world->whippers == NULL)
    return;
  WHIPPER *record = world->whippers;
  for (i32 i = 0; i < world->whipper_count; ++i, ++record) {
    Whipper_Place(&world->whippers[i]);
    if (progress != NULL && i < 32) {
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      record->visible = (progress->visible[word] & bit) != 0;
      record->active = (progress->active[word] & bit) != 0;
      record->whipped = (progress->whipped[word] & bit) != 0;
    }
  }
}

void Whipper_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo != NULL)
    ((WHIPPER *)gizmo->object)->active = active != 0;
}

i32 Whipper_ActivateRev(GIZMO *gizmo, i32 value, i32 query) {
  if (gizmo != NULL && gizmo->object != NULL) {
    WHIPPER *whipper = (WHIPPER *)gizmo->object;
    if (query & 1) {
      if (whipper->active)
        return value;
      return value == 0;
    }
    whipper->active = value == 0;
  }
  return 1;
}

static void Whipper_SetVisible(WHIPPER *whipper, i32 visible) {
  whipper->visible = visible != 0;
  if (whipper->visible) {
    if (Whipper_State->sfx != -1 && whipper->sfx == -1 && whipper->b72 != 3)
      whipper->sfx = NewPlatPickupInst(&whipper->mtx, Whipper_State->sfx);
  } else if (whipper->sfx != -1) {
    DeletePlatinst(whipper->sfx);
    whipper->sfx = -1;
  }
}

void Whipper_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo != NULL) {
    WHIPPER *whipper = (WHIPPER *)gizmo->object;
    if (whipper != NULL)
      Whipper_SetVisible(whipper, visible);
  }
}

void Whippers_EarlyUpdate(void *world_ptr, void *unused, f32 dt) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  WHIPPER *whipper = world->whippers;
  if (whipper == NULL)
    return;
  for (i32 i = 0; i < world->whipper_count; i++, whipper++) {
    if (whipper->whipped) {
      whipper->in_use = 1;
      continue;
    }
    whipper->in_use = 0;
    if (g_unk00960534 != -1) {
      for (i32 j = 0; j < 8; j++) {
        GameObject_s *obj = Player[j];
        if (obj != NULL && obj->character_context == g_unk00960534 &&
            (obj->b9e1 == 7 || obj->b9e1 == 8) &&
            (WHIPPER *)obj->techno == whipper) {
          whipper->in_use = 1;
          break;
        }
      }
    }
  }
}

void Whippers_LateUpdate(void *world, void *unused, f32 dt);
void Whippers_Draw(WORLDINFO_s *world, void *unused0, f32 unused1);

i32 AddGameDebris(struct APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
void AddPartDebris(struct partdebrissys_s *sys, i32 index, NUVEC *position);
extern "C++" void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags,
                                    i32 volume);
extern WORLDINFO_s *WORLD;

static void Whipper_Smash(char *w) {
  w[0x6f] &= 0xfc;
  if (w[0x6f] & 2) {
    u16 t = (u16)Whipper_State->sfx;
    if (t != (u16)-1 && *(i16 *)(w + 0x70) == -1 && w[0x72] != 3)
      *(i16 *)(w + 0x70) = NewPlatPickupInst(w + 0x28, (i16)t);
  } else if (*(u16 *)(w + 0x70) != (u16)-1) {
    DeletePlatinst(*(i16 *)(w + 0x70));
    *(u16 *)(w + 0x70) = 0xffff;
  }
  u16 d = (u16)Whipper_State->s2a;
  if (d != (u16)-1)
    AddGameDebris(WORLD->debris_sys, (i16)d, (nuvec_s *)(w + 0x58));
  u16 p = (u16)Whipper_State->s2c;
  if (p != (u16)-1)
    AddPartDebris((struct partdebrissys_s *)WORLD->part_debris_sys, (i16)p,
                  (nuvec_s *)(w + 0x58));
  GameAudio_PlaySfx(0x72, (nuvec_s *)(w + 0x58), 0, 0);
}

struct WhipperAttached {
  char pad0[0x34];
  struct WhipperAttachedInfo {
    char pad0[0x18];
    i32 type;
  } *info; // 0x34
  char pad38[0xc4 - 0x38];
  u8 bc4;
};

extern f32 FRAMETIME;

void Whippers_LateUpdate(void *world_ptr, void *unused, f32 dt) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  WHIPPER *w = world->whippers;
  if (w != NULL) {
    for (i32 i = 0; i < world->whipper_count; i++, w++) {
      if (w->visible && w->active) {
        WhipperAttached *obj = (WhipperAttached *)w->p8c;
        if (obj != NULL) {
          if (obj->info->type == 2) {
            w->whipped = 1;
            if (!obj->bc4)
              Whipper_Smash((char *)w);
          } else {
            w->whipped = 0;
          }
        } else if (w->f78 > 0.0f) {
          f32 t = w->f78 - FRAMETIME;
          w->f78 = t;
          if (t <= 0.0f) {
            w->f78 = 0.0f;
            w->whipped = 0;
          }
        }
      }
    }
  }
}

u8 *FindNearestEntry_00605e30(WORLDINFO_s *ctx, nuvec_s *pos, GameObject_s *obj,
                              f32 *out) {
  u8 *e = (u8 *)ctx->whippers;
  u8 *best = 0;
  f32 bestDist;
  if (obj) {
    f32 r = obj->radius + 0.25;
    bestDist = r * r;
  } else {
    bestDist = 1e9f;
  }
  for (i32 i = 0; i < ctx->whipper_count; i++, e += 0x90) {
    f32 d;
    if (obj) {
      u8 fl = e[0x6f];
      if (!(fl & 1) || !(fl & 2) || (fl & 0xc)) {
        continue;
      }
      u8 *q = *(u8 **)(e + 0x8c);
      if (q) {
        u8 *r = *(u8 **)(q + 0x34);
        if ((r[0xa] & 1) || *(i32 *)(r + 0x18) != 0) {
          continue;
        }
      }
      d = NuVecDistSqr(pos, (nuvec_s *)(e + 0x1c), 0);
    } else {
      d = NuVecDistSqr(pos, (nuvec_s *)(e + 0x10), 0);
    }
    if (d < bestDist) {
      bestDist = d;
      best = e;
    }
  }
  if (out) {
    *out = bestDist;
  }
  return best;
}

int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
void FloorTarget_Draw(WORLDINFO_s *world, nuvec_s *position, u16 x_rotation,
                      u16 z_rotation, f32 alpha, f32 scale, i32 object0,
                      i32 object1);

void Whippers_Draw(WORLDINFO_s *world, void *unused0, f32 unused1) {
  WHIPPER *w = world->whippers;
  if (w != NULL) {
    for (i32 i = 0; i < world->whipper_count; i++, w++) {
      if (w->visible) {
        numtx_s m;
        if (w->b72 != 3 && Whipper_State->s00 != -1 &&
            world->lev_objs[(i16)(u16)Whipper_State->s00].active != 0) {
          m = w->mtx;
          NuSpecialDrawAt(
              &world->lev_objs[(i16)(u16)Whipper_State->s00].special, &m);
          if (w->b72 == 0 && Whipper_State->s02 != -1 &&
              world->lev_objs[(i16)(u16)Whipper_State->s02].active != 0) {
            NuSpecialDrawAt(
                &world->lev_objs[(i16)(u16)Whipper_State->s02].special, &m);
          }
        }
        if (w->active && !w->whipped && (Whipper_State->s2e & 1)) {
          nuvec_s p;
          p.x = w->v1c.x;
          p.y = w->v1c.y + (double)0.005f;
          p.z = w->v1c.z;
          FloorTarget_Draw(world, &p, 0, 0, 1.0f, 1.0f, -1, -1);
        }
      }
    }
  }
}

i32 Whippers_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL)
    return world->current_level->max_whippers;
  return 0;
}

void Whippers_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr,
                        void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  for (i32 i = 0; i < world->whipper_count; i++) {
    if (NuStrLen(world->whippers[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &world->whippers[i]);
  }
}

char *Whipper_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((WHIPPER *)gizmo->object)->name : NULL;
}

i32 Whipper_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
  return ((WHIPPER *)gizmo->object)->whipped;
}

char *Whipper_GetOutputName(GIZMO *gizmo, i32 output) {
  return Whipper_OutputNames[output];
}

i32 Whipper_GetNumOutputs(GIZMO *gizmo) { return 1; }

void *Whippers_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(WHIPPERPROGRESS));
}

void Whippers_ClearProgress(void *world, void *progress_ptr) {
  WHIPPERPROGRESS *progress = (WHIPPERPROGRESS *)progress_ptr;
  if (progress != NULL) {
    progress->active[0] = 0xffffffff;
    progress->visible[0] = 0xffffffff;
    progress->whipped[0] = 0;
  }
}

void Whippers_StoreProgress(void *world_ptr, void *unused, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  WHIPPERPROGRESS *progress = (WHIPPERPROGRESS *)progress_ptr;
  if (progress == NULL)
    return;
  Whippers_ClearProgress(NULL, progress);
  if (world != NULL && world->whippers != NULL) {
    WHIPPER *whipper = world->whippers;
    for (i32 i = 0; i < world->whipper_count; i++, whipper++) {
      if (i >= 32)
        break;
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      if (!whipper->active)
        progress->active[word] &= ~bit;
      if (!whipper->visible)
        progress->visible[word] &= ~bit;
      if (whipper->p8c == NULL && whipper->whipped && whipper->f74 <= 0.0f)
        progress->whipped[word] |= bit;
    }
  }
}

ADDGIZMOTYPE *Whippers_RegisterGizmo(i32 type_id) {
  static char *name = "Whipper";
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(WHIPPERPROGRESS);
  addtype.fns.get_max_gizmos_fn = Whippers_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = Whippers_AddGizmos;
  addtype.fns.early_update_fn = Whippers_EarlyUpdate;
  addtype.fns.late_update_fn = Whippers_LateUpdate;
  addtype.fns.draw_fn = ((void (*)(void *, void *, f32))Whippers_Draw);
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = Whipper_GetGizmoName;
  addtype.fns.get_output_fn = Whipper_GetOutput;
  addtype.fns.get_output_name_fn = Whipper_GetOutputName;
  addtype.fns.get_num_outputs_fn = Whipper_GetNumOutputs;
  addtype.fns.activate_fn = Whipper_Activate;
  addtype.fns.activate_rev_fn = Whipper_ActivateRev;
  addtype.fns.set_visibility_fn = Whipper_SetVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = NULL;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = Whippers_AllocateProgressData;
  addtype.fns.clear_progress_fn = Whippers_ClearProgress;
  addtype.fns.store_progress_fn = Whippers_StoreProgress;
  addtype.fns.reset_fn = Whippers_Reset;
  addtype.fns.reserve_buffer_space_fn = Whippers_ReserveBufferSpace;
  addtype.fns.load_fn = Whippers_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  whipper_gizmotype_id = type_id;
  return &addtype;
}

struct Byte9e1View {
  char pad0[0x9e1];
  char v;
};

struct GIZOBSTACLE;
void GizObstacle_PlayForwards(GIZOBSTACLE_s *obstacle);

struct WhipperObstacleData {
  char pad0[0x6f];
  unsigned char flags;
  char pad1[4];
  f32 f74;
  f32 f78;
  char pad2[0x8c - 0x7c];
  GIZOBSTACLE *obstacle;
};

struct SmashTarget {
  char pad0[0x74];
  f32 f74;
  char pad78[0x14];
  i32 f8c;
};
static void Whipper_CheckSmash(GameObject_s *s) {
  SmashTarget *d = (SmashTarget *)s->context_object;
  if (d->f8c == 0 && s->context_object != 0 && d->f74 <= 0.0f) {
    Whipper_Smash((char *)d);
    s->velocity.y = g_unk008514d0;
    s->ground_flags = 0;
  }
}

static void Whipper_PlayObstacle(GameObject_s *w) {
  if (((WhipperObstacleData *)w->context_object)->obstacle) {
    GizObstacle_PlayForwards(
        (GIZOBSTACLE_s *)((WhipperObstacleData *)w->context_object)->obstacle);
    return;
  }
  ((WhipperObstacleData *)w->context_object)->flags |= 4;
  ((WhipperObstacleData *)w->context_object)->f78 =
      ((WhipperObstacleData *)w->context_object)->f74;
}
extern i32 g_unk00960dec;
void Hint_SetComplete(i32 id);

i32 FUN_005f4550(struct Unk5f4550Obj *a, u8 *b, i32 c);
i32 ObjHitObj_Flags(GameObject_s *obj);
i32 ObjHitObj(GameObject_s *a, GameObject_s *b, i32 c, i32 flags, i32 e, i32 f);
static void FUN_006063f0(GameObject_s *a, GameObject_s *b) {
  if (a == 0 || b == 0) {
    return;
  }
  FUN_005f4550((struct Unk5f4550Obj *)a, (u8 *)b, -1);
  ObjHitObj(a, b, 1, ObjHitObj_Flags(a) | 0x8000, 0, 1);
  b->flags140c |= 4;
}

static i32 FUN_00606430(GameObject_s *v, i32 dflt) {
  i32 cand[3];
  i32 n = 0;
  i32 a, b;
  if (g_unk00962eb0[0] && g_unk00962ebc[0] && (a = *g_unk00962eb0[0]) != -1 &&
      ((i32 *)v->p50->animations)[a] != 0 && (b = *g_unk00962ebc[0]) != -1 &&
      ((i32 *)v->p50->animations)[b] != 0) {
    cand[n++] = a;
  }
  if (g_unk00962eb0[1] && g_unk00962ebc[1] && (a = *g_unk00962eb0[1]) != -1 &&
      ((i32 *)v->p50->animations)[a] != 0 && (b = *g_unk00962ebc[1]) != -1 &&
      ((i32 *)v->p50->animations)[b] != 0) {
    cand[n++] = a;
  }
  if (g_unk00962eb0[2] && g_unk00962ebc[2] && (a = *g_unk00962eb0[2]) != -1 &&
      ((i32 *)v->p50->animations)[a] != 0 && (b = *g_unk00962ebc[2]) != -1 &&
      ((i32 *)v->p50->animations)[b] != 0) {
    cand[n++] = a;
  }
  if (n > 0) {
    return cand[qrand() / (0xffff / n + 1)];
  }
  return dflt;
}

static i32 FUN_00606520(GameObject_s *v) {
  i32 cand[3];
  i32 n;
  i32 i;
  i32 *tbl;
  if (v->context_animation != -1 &&
      ((i32 *)v->p50->animations)[v->context_animation] != 0) {
    tbl = (i32 *)v->p50->animations;
    for (i = 0; i < 3; i++) {
      if (g_unk00962eb0[i] && v->context_animation == *g_unk00962eb0[i] &&
          g_unk00962ebc[i] && *g_unk00962ebc[i] != -1 &&
          tbl[*g_unk00962ebc[i]] != 0) {
        v->context_animation = *g_unk00962ebc[i];
        return 1;
      }
    }
    return 0;
  }
  n = 0;
  i32 a = *g_unk00962ebc[0];
  if (a != -1 && ((i32 *)v->p50->animations)[a] != 0) {
    cand[0] = a;
    n = 1;
  }
  i32 b = *g_unk00962ebc[1];
  if (b != -1 && ((i32 *)v->p50->animations)[b] != 0) {
    cand[n] = b;
    n++;
  }
  i32 c = *g_unk00962ebc[2];
  if (c != -1 && ((i32 *)v->p50->animations)[c] != 0) {
    cand[n] = c;
    n++;
  }
  if (n > 0) {
    v->context_animation = cand[qrand() / (0xffff / n + 1)];
    return 1;
  }
  return 0;
}
extern i16 g_unk00961a08;
extern i16 g_unk00961a10;
extern i16 g_unk00961a14;
extern i16 g_unk00961a18;
extern i16 g_unk00961a2c;
extern i16 g_unk00961a30;
extern i16 g_unk00961a38;
extern i16 g_unk00961a3c;

struct Unk606640Target {
  char pad0[0x10];
  nuvec_s pos; // 0x10
  char pad1c[0x6f - 0x1c];
  u8 flags6f; // 0x6f
};
struct nupad_s;
struct ANIMPACKET_s;

f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                 f32 end_frame, i32 subtract_blend_out);
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
i32 GameAudio_GetPlrSfxBits(void *object_ptr);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 unused);

static void FUN_00606640(GameObject_s *o, GameObject_s *a, GIZMOBLOWUP_s *b) {
  i8 m = (i8)o->b9e1;
  switch (m) {
  case 7:
  case 8:
    if (((Unk606640Target *)o->context_object) &&
        (((Unk606640Target *)o->context_object)->flags6f & 2) &&
        !(((Unk606640Target *)o->context_object)->flags6f & 4)) {
      if (m == 7) {
        if (g_unk00961a2c == -1 || o->p50->animations[g_unk00961a2c] == 0) {
          o->b9e1 = 1;
          break;
        }
        o->context_animation = g_unk00961a2c;
        o->context_timer = 0.0f;
        o->context_phase = m;
        if (g_unk00961a30 != -1 && o->p50->animations[g_unk00961a30] != 0) {
          o->context_duration = AnimDuration(
              o->character_id, o->context_animation, 0.0f, 0.0f, 0);
        } else {
          o->context_duration = AnimDuration(
              o->character_id, o->context_animation, 0.0f, 0.0f, 1);
        }
        o->context_variant_flags &= ~0x40;
        GameAudio_PlaySfx(0x70, &((Unk606640Target *)o->context_object)->pos,
                          GameAudio_GetPlrSfxBits((GameObject_s *)o), 0);
        NewBuzzFrames((nupad_s *)o->p112c->bound_pad, 2, 0);
        return;
      } else {
        if (g_unk00961a38 == -1 || o->p50->animations[g_unk00961a38] == 0) {
          o->b9e1 = 1;
          break;
        }
        o->context_animation = g_unk00961a38;
        o->context_timer = 0.0f;
        o->context_phase = m;
        if (g_unk00961a3c != -1 && o->p50->animations[g_unk00961a3c] != 0) {
          o->context_duration = AnimDuration(
              o->character_id, o->context_animation, 0.0f, 0.0f, 0);
        } else {
          o->context_duration = AnimDuration(
              o->character_id, o->context_animation, 0.0f, 0.0f, 1);
        }
        o->context_variant_flags &= ~0x40;
        GameAudio_PlaySfx(0x70, &((Unk606640Target *)o->context_object)->pos,
                          GameAudio_GetPlrSfxBits((GameObject_s *)o), 0);
        NewBuzzFrames((nupad_s *)o->p112c->bound_pad, 2, 0);
        return;
      }
    }
    o->b9e1 = 1;
    break;
  case 5:
    if (o->blowup && (o->blowup->flags & 0x4000) &&
        (o->blowup->flags & 0x800000)) {
      if (!FUN_00606520(o)) {
        o->context_animation = g_unk00961a10;
      }
      o->context_timer = 0.0f;
      o->context_phase = o->b9e1;
      o->context_duration =
          AnimDuration(o->character_id, o->context_animation, 0.0f, 0.0f, 1);
      o->context_variant_flags &= ~0x40;
      o->movement_facing_angle =
          NuAtan2D(o->blowup->position.x - o->position.x,
                   o->blowup->position.z - o->position.z);
      return;
    }
    o->b9e1 = 1;
    break;
  case 6:
    if (o->blowup && (o->blowup->flags & 0x4000) &&
        (o->blowup->flags & 0x800000)) {
      if (!FUN_00606520(o)) {
        o->context_animation = g_unk00961a10;
      }
      o->context_timer = 0.0f;
      o->context_phase = o->b9e1;
      o->context_duration =
          AnimDuration(o->character_id, o->context_animation, 0.0f, 0.0f, 1);
      o->context_variant_flags &= ~0x40;
      o->movement_facing_angle =
          NuAtan2D(o->blowup->mid_position.x - o->position.x,
                   o->blowup->mid_position.z - o->position.z);
      return;
    }
    o->b9e1 = 1;
    break;
  case 4:
    if (o->part && (o->part->flags148 & 1) && (o->part->b21a & 4)) {
      if (!FUN_00606520(o)) {
        o->context_animation = g_unk00961a10;
      }
      o->context_timer = 0.0f;
      o->context_phase = o->b9e1;
      o->context_duration =
          AnimDuration(o->character_id, o->context_animation, 0.0f, 0.0f, 1);
      o->context_variant_flags &= ~0x40;
      o->movement_facing_angle = NuAtan2D(o->part->position.x - o->position.x,
                                          o->part->position.z - o->position.z);
      return;
    }
    o->b9e1 = 1;
    break;
  case 3:
    if (o->blowup && (o->blowup->flags & 0x4000) &&
        (o->blowup->flags & 0x800000)) {
      if ((o->context_variant_flags & 0x100) && g_unk00961a18 != -1 &&
          o->p50->animations[g_unk00961a18] != 0) {
        o->context_animation = g_unk00961a18;
      } else if (!FUN_00606520(o)) {
        o->context_animation = g_unk00961a14;
      }
      o->context_timer = 0.0f;
      o->context_phase = o->b9e1;
      o->context_duration =
          AnimDuration(o->character_id, o->context_animation, 0.0f, 0.0f, 1);
      o->context_variant_flags &= ~0x40;
      o->movement_facing_angle =
          NuAtan2D(o->blowup->position.x - o->position.x,
                   o->blowup->position.z - o->position.z);
      return;
    }
    o->b9e1 = 1;
    break;
  case 9:
    if (o->force_target) {
      if ((o->context_variant_flags & 0x100) && g_unk00961a18 != -1 &&
          o->p50->animations[g_unk00961a18] != 0) {
        o->context_animation = g_unk00961a18;
      } else if (!FUN_00606520(o)) {
        o->context_animation = g_unk009619f4;
      }
      o->context_timer = 0.0f;
      o->context_phase = o->b9e1;
      o->context_duration =
          AnimDuration(o->character_id, o->context_animation, 0.0f, 0.0f, 1);
      o->context_variant_flags &= ~0x40;
      nuvec_s *pos = &o->force_target->collision_position;
      o->movement_facing_angle =
          NuAtan2D(pos->x - o->position.x, pos->z - o->position.z);
      return;
    }
    o->b9e1 = 1;
    break;
  case 2:
    o->context_animation = g_unk00961a08;
    o->context_timer = 0.0f;
    o->context_phase = m;
    o->context_duration =
        AnimDuration(o->character_id, o->context_animation, 0.0f, 0.0f, 1);
    o->context_variant_flags = (o->context_variant_flags & ~0x40) | 0x100000;
    ResetAnimPacket((ANIMPACKET_s *)&o->anim_time, -1);
    if (a) {
      o->force_target = a;
    } else if (b) {
      o->blowup = b;
    }
    return;
  case 10:
    o->context_timer = 0.0f;
    o->context_phase = m;
    o->context_duration =
        AnimDuration(o->character_id, o->context_animation, 0.0f, 0.0f, 1);
    o->context_variant_flags &= ~0x40;
    return;
  default:
    o->b9e1 = 1;
    break;
  }
  if (!FUN_00606520(o)) {
    o->context_animation = g_unk009619f4;
  }
  o->context_timer = 0.0f;
  o->context_phase = o->b9e1;
  o->context_duration =
      AnimDuration(o->character_id, o->context_animation, 0.0f, 0.0f, 1);
  o->context_variant_flags &= ~0x40;
}

void __fastcall FUN_00606cf0(i32 a, i32 b) {
  if (g_unk00aca6bc == NULL || g_unk00aca6bc(b, a) != 0) {
    Hint_SetComplete(g_unk00960dec);
  }
}
// write it here

struct WhipObjView0 {
  char pad0[0x9bc];
  i32 f9bc;
  char pad1[0x9db - 0x9c0];
  i8 f9db;
  char pad2[5];
  u8 f9e1;
};
void FUN_00643ec0(GameObject_s *obj, i32 mode);

void FUN_00606d20(GameObject_s *o_) {
  WhipObjView0 *o = (WhipObjView0 *)o_;
  if (g_unk00960534 != -1) {
    if (o->f9db == g_unk00960534 && o->f9e1 == 6 && o->f9bc != 0) {
      FUN_00643ec0((GameObject_s *)o, 2);
      o->f9db = -1;
    }
  }
}

void FUN_00606d60(GameObject_s *p, nuvec_s *out_) {
  f32 *out = (f32 *)out_;
  if (p->context_phase == 7 && !(p->b9e4 & 8)) {
    out[0] = p->launch_origin.x;
    out[2] = p->launch_origin.z;
    out[1] = p->position.y;
    return;
  }
  if (p->b9e1 == 8) {
    f32 t;
    f32 *from;
    f32 *to;
    if (p->context_phase == 0) {
      t = p->context_timer / p->context_duration;
      from = &p->external_force.x;
      to = &p->launch_origin.x;
    } else if (p->b9e4 & 8) {
      t = p->context_timer / p->context_duration;
      from = &p->launch_origin.x;
      to = &p->v964.x;
    } else {
      t = 1.0f;
      to = &p->launch_origin.x;
      from = to;
    }
    out[0] = (to[0] - from[0]) * t + from[0];
    out[1] = (to[1] - from[1]) * t + from[1];
    out[2] = (to[2] - from[2]) * t + from[2];
    return;
  }
  ((u32 *)out)[0] = *(u32 *)&p->position.x;
  ((u32 *)out)[1] = *(u32 *)&p->position.y;
  ((u32 *)out)[2] = *(u32 *)&p->position.z;
}

bool IsByte9e1NotEight(Byte9e1View *p) { return p->v != 8; }

struct WhipObjView {
  char pad0[0x9a8];
  i32 f9a8;
  char pad1[0x9bc - 0x9ac];
  i32 f9bc;
  char pad2[0x9db - 0x9c0];
  i8 f9db;
  char pad3[0x9e1 - 0x9dc];
  u8 f9e1;
};

i32 WhipObjCheck(WhipObjView *o) {
  if (g_unk00960534 != -1 && o->f9db == g_unk00960534 && o->f9e1 == 2 &&
      o->f9a8 == 0 && o->f9bc == 0) {
    return 1;
  }
  return 0;
}

struct Unk00606ea0Inner {
  char pad0[0x1c];
  i32 v[3];
};

Unk00606ea0Inner *Unk_00606ea0(GameObject_s *obj, i32 *out) {
  Unk00606ea0Inner *in;
  if (g_unk00960534 != -1 && obj->character_context == g_unk00960534 &&
      (obj->b9e1 == 7 || obj->b9e1 == 8) &&
      (in = (Unk00606ea0Inner *)obj->context_object) != NULL &&
      (obj->b9e4 & 8) == 0) {
    if (out != NULL && obj->b9e1 == 8) {
      out[0] = in->v[0];
      out[1] = in->v[1];
      out[2] = in->v[2];
    }
    return (Unk00606ea0Inner *)obj->context_object;
  }
  return NULL;
}

struct WhipTargetObj {
  i16 id; // 0x00
  char pad2[0x16 - 2];
  u8 b16; // 0x16
};

extern i32 g_unk00960de4;
extern i32 g_unk00960de8;
i32 FUN_00606f10(WhipTargetObj *obj) {
  if (obj->b16 != 0) {
    return 0;
  }
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  WHIPPER *ws;
  i32 which;
  if (world == NULL || (ws = world->whippers) == NULL) {
    return 0;
  }
  if (world->area != NULL &&
      (*(u8 *)((char *)world->area + 0x7c) & 0x40) != 0) {
    return 0;
  }
  if (g_unk00960de4 != -1 && obj->id == g_unk00960de4) {
    which = g_unk00960de4;
  } else if (g_unk00960de8 != -1 && obj->id == g_unk00960de8) {
    which = g_unk00960de8;
  } else {
    return 0;
  }
  {
    GameObject_s *list[8];
    i32 n = 0;
    for (i32 i = 0; i < 8; i += 4) {
      {
        GameObject_s *p = Player[i];
        if (p != NULL && (p->b1fc & 0x80) != 0 &&
            (p->p54->game_character->flags148 & 0x200) != 0 &&
            (p->flags1418 & 0x400000) == 0) {
          list[n++] = p;
        }
      };
      {
        GameObject_s *p = Player[i + 1];
        if (p != NULL && (p->b1fc & 0x80) != 0 &&
            (p->p54->game_character->flags148 & 0x200) != 0 &&
            (p->flags1418 & 0x400000) == 0) {
          list[n++] = p;
        }
      };
      {
        GameObject_s *p = Player[i + 2];
        if (p != NULL && (p->b1fc & 0x80) != 0 &&
            (p->p54->game_character->flags148 & 0x200) != 0 &&
            (p->flags1418 & 0x400000) == 0) {
          list[n++] = p;
        }
      };
      {
        GameObject_s *p = Player[i + 3];
        if (p != NULL && (p->b1fc & 0x80) != 0 &&
            (p->p54->game_character->flags148 & 0x200) != 0 &&
            (p->flags1418 & 0x400000) == 0) {
          list[n++] = p;
        }
      };
    }
    if (n != 0) {
      WHIPPER *w = ws;
      for (i32 k = 0; k < world->whipper_count; k++, w++) {
        if ((which == g_unk00960de4 && w->b6e == 0) ||
            (which == g_unk00960de8 && w->b6e == 1)) {
          for (i32 j = 0; j < n; j++) {
            if (NuVecDistSqr(&list[j]->lower_position, &w->v1c, 0) < 0.0625f) {
              return 1;
            }
          }
        }
      }
    }
  }
  return 0;
}

i32 FUN_00607110(void) {
  return g_unk00aca6b4 != 0 &&
         (g_unk00aca6bc == NULL ||
          g_unk00aca6bc(g_unk00aca6b4, g_unk00aca6b8) != 0);
}

i32 Unk_00607140(GameObject_s *obj, i32 flag) {
  if (flag) {
    if (g_unk00962ec8 == 0) {
      return 0;
    }
  } else if (g_unk00962ecc == 0) {
    return 0;
  }
  i8 k = obj->b9e1;
  if (k == 1 || k == 2 || k == 3 || k == 9) {
    return 1;
  }
  if (k == 4 || k == 5 || k == 6) {
    u8 b = obj->context_phase;
    if (b == 0) {
      return 1;
    }
    if (b != k || (obj->b9e4 & 0x40)) {
      return 0;
    }
    return 1;
  }
  return 0;
}

struct WhipDrawInner {
  numtx_s mtx; // 0x00, rotation part used; translation at 0x30
  char pad40[0xb0 - 0x40];
  char *special; // 0xb0, +0x30 is the special handle
};

void FUN_00643aa0(GameObject_s *obj, void *m, nuvec_s *out);
void FUN_00643d10(GameObject_s *obj, f32 *out, f32 offset);
void QuatInterpolateRotationMatrix(NUMTX *result, NUMTX *first, NUMTX *second,
                                   f32 fraction);

void FUN_006071b0(GameObject_s *o) {
  numtx_s scratch, rotY, res, A;
  nuvec_s add, start, off;
  if (o->context_phase == 6 && (o->b9e4 & 0x40) != 0 &&
      ((WhipDrawInner *)o->context_object) != NULL) {
    FUN_00643aa0(o, &scratch, &add);
    start = *(nuvec_s *)&((WhipDrawInner *)o->context_object)->mtx.m30;
    NuMtxSetIdentity(&A);
    u32 *src = (u32 *)&((WhipDrawInner *)o->context_object)->mtx;
    u32 *dst = (u32 *)&A.m00;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[8] = src[8];
    dst[9] = src[9];
    dst[10] = src[10];
    FUN_00643d10(o, &off.x, 0.0f);
    NuVecAdd(&off, &off, &add);
    NuMtxSetRotationY(&rotY, o->start_angle + o->movement_angle);
    f32 t;
    if (o->context_duration > o->f988) {
      t = (o->context_timer - o->f988) / (o->context_duration - o->f988);
    } else {
      t = 1.0f;
    }
    QuatInterpolateRotationMatrix(&res, &A, &rotY, t);
    res.m30 = t * (off.x - start.x) + start.x;
    res.m31 = t * (off.y - start.y) + start.y +
              NuSinApprox((i32)(t * 32768.0)) * 0.25;
    res.m32 = start.z + (off.z - start.z) * t;
    NuSpecialDrawAt(
        (nuhspecial_s *)(((WhipDrawInner *)o->context_object)->special + 0x30),
        &res);
  }
}

struct CHARACTERMODEL_s;
i32 AnimSpeedXZ(CHARACTERMODEL_s *model, i32 animation, f32 *x, f32 *z);

struct Unk0062bf50;
struct Unk0062c1d0Obj;
struct Unk0062c1d0Target;
struct Unk0062c0f0Obj;
struct Unk0062c0f0Target;
struct Unk0062bff0Obj;
struct Unk0062bff0Target;
struct V5f1620;
struct Unk5f3520Src;
struct Unk5f3520Target;
struct Unk5f3520Res;
struct Src005f1580;
struct Dst005f1580;
struct GIZMOBLOWUP_s;
struct GAMEPAD_s;
struct GAMECAMERA_s;
struct GameObject_s;

// A blowup gizmo as the whip sees it.
struct WhipBlowup {
  char pad0[0x20];
  f32 x20; // 0x20
  char pad24[4];
  f32 z28; // 0x28
  char pad2c[4];
  f32 x30; // 0x30
  char pad34[4];
  f32 z38; // 0x38
  char pad3c[0x58 - 0x3c];
  f32 x58; // 0x58
  char pad5c[4];
  f32 z60; // 0x60
  char pad64[0xa8 - 0x64];
  u16 kind_flags; // 0xa8, 1 = throw, 4 = pull
  char padaa[0xb0 - 0xaa];
  char *special; // 0xb0
};

extern u32 g_unk0095f730; // special button
extern i32 g_unk00960488;
extern i16 g_unk00961a28;
extern i16 g_unk00961a34;
extern nuvec_s v001;

u16 GamePad_InputAngle(GameObject_s *object, GAMEPAD_s *pad);
f32 PushingTowardsAngle(u16 input_angle, u16 direction);
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
void PlayLandSfx(GameObject_s *object, i32 type, i32 unk);
void PlayGruntSfx(GameObject_s *object);
i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type,
                      i32 damage, GameObject_s *object, i32 hit_context);
void NewBuzz(nupad_s *pad, float duration, i32);
void NewRumble(nupad_s *pad, float strength, i32);
Unk5f3520Res *FUN_005f3520(Unk5f3520Src *src, Unk5f3520Target *dst);
void SuperCarry_PickUpBlowUp(GameObject_s *obj);
u32 FUN_00642c00(GameObject_s *obj, void *special, u16 target, f32 *out,
                 f32 *out2, i16 *rot, f32 *size);
i32 FUN_005f1580(Src005f1580 *src, Dst005f1580 *dst);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
void SuperCarry_Start(GameObject_s *obj, GIZMOBLOWUP_s *blowup, i32 immediate);
i32 FUN_005cfdc0(GameObject_s *obj);
i32 ObjLandReady(GameObject_s *obj);
__int64 PlayerItems_GetField64(GameObject_s *p);
bool IsUnk0062bf50Clear(Unk0062bf50 *p, i32 item);
void FUN_0062c880(GameObject_s *obj, i32 item, i32 flag);
Unk0062c1d0Target *FUN_0062c1d0(Unk0062c1d0Obj *o);
V5f1620 *FUN_005f1620(V5f1620 *ref, f32 range, f32 extra, V5f1620 *only);
Unk0062c0f0Target *FUN_0062c0f0(Unk0062c0f0Obj *o);
GIZMOBLOWUP_s *GizmoBlowUpOpponent(GameObject_s *game_object, f32 range,
                                   f32 extra_radius, f32 minimum_radius,
                                   i32 mode, i32 mask, i32 value, i32 require,
                                   i32 exclude, i32 no_sa8, i32 only);
Unk0062bff0Target *FUN_0062bff0(Unk0062bff0Obj *o);
i32 FUN_00644560(GameObject_s *obj, i32 flag);
GameObject_s *TargetGameObject(GameObject_s *object, nuvec_s *position,
                               nuvec_s *direction, f32 radius,
                               f32 range_squared, u32 model_mask, i32 a, i32 b,
                               i32 c, f32 d, GameObject_s *only, i32 e);
struct MoveGlowTarget *FUN_0062bf60(struct GameObject_s *object);
i32 SpecialMove_Check(GameObject_s *player, GameObject_s *target, u32 flags,
                      i32 type);
i32 Unk_0062c5b0(GameObject_s *obj);
void SetWeaponIn(GameObject_s *object);
void AlertSurroundingCreatures(GameObject_s *object, nuvec_s *pos, int flag);

// The whip's special move. While the whip is out it steps the swing: aims, hits
// (smash, whip point, carried blowup, opponent) and ends the move. Otherwise it
// looks for something to whip and starts the move: mode 0 looks for a whip
// point first, mode 1 for an opponent or a blowup, mode 2 whips without a
// target.
void FUN_006073a0(GameObject_s *object, i32 mode) {
  if (g_unk00960534 == -1) {
    return;
  }
  f32 size;
  GAMEPAD_s *pad = object->p112c;
  u32 pressed = pad->buttons_pressed & g_unk0095f730;
  if (object->character_context == g_unk00960534) {
    i32 hit = 0;
    if (mode != 0) {
      return;
    }
    if ((object->flags1fc & 0x80) && Unk_00607140(object, 1) &&
        pad->input_magnitude > 0.0f &&
        PushingTowardsAngle(GamePad_InputAngle(object, pad),
                            object->movement_angle) < NuSinApprox(0xa000)) {
      object->character_context = -1;
      return;
    }
    if (object->force_target != NULL) {
      GameObject_s *t = object->force_target;
      if (!(t->flags1fc & 1) || !(t->flags1fc & 0x1000) || t->b257 != 0 ||
          t->character_context == g_unk00960488 ||
          ((t->flags1fc & 0x80) && t->f1534 > 1.5f)) {
        object->force_target = NULL;
      }
    }
    if (object->context_phase == 0) {
      if (AnimPlaying((ANIMPACKET_s *)&object->anim_time,
                      object->context_animation, 1, 0) != NULL) {
        object->context_timer += FRAMETIME;
        if (object->context_timer >= object->context_duration) {
          FUN_00606640(object, object->force_target, object->blowup);
        }
      }
      return;
    }
    nuvec_s *at = NULL;
    switch (object->context_phase) {
    case 2:
      if (object->force_target != NULL) {
        at = &object->force_target->position;
      } else if (object->context_object != NULL) {
        at = (nuvec_s *)&((WhipBlowup *)object->context_object)->x30;
      }
      break;
    case 10:
      object->external_force = object->collision_position;
      object->start_angle = object->movement_facing_angle;
    case 9:
      if (object->force_target != NULL) {
        at = &object->force_target->collision_position;
      }
      break;
    }
    if (at != NULL) {
      object->movement_facing_angle =
          NuAtan2D(at->x - object->position.x, at->z - object->position.z);
    }
    f32 *frame = AnimPlaying((ANIMPACKET_s *)&object->anim_time,
                             object->context_animation, 1, 0);
    if (frame != NULL) {
      object->context_timer += FRAMETIME;
      if (!object->hit_done) {
        size = AnimListFrame(object->p50, object->context_animation, 0);
        if (size >= 1.0f && *frame >= size) {
          hit = 1;
        }
      }
      if (object->context_timer >= object->context_duration) {
        object->character_context = -1;
        if (!object->hit_done) {
          hit = 1;
        }
      }
      if (hit) {
        object->hit_done = 1;
        switch (object->context_phase) {
        case 7:
          if (object->smashed) {
            Whipper_CheckSmash(object);
            hit = 0;
            PlayLandSfx(object, 0, 0);
          } else {
            Whipper_PlayObstacle(object);
            hit = 0;
          }
          break;
        case 8:
          if (object->smashed) {
            Whipper_CheckSmash(object);
            hit = 0;
          } else {
            Whipper_PlayObstacle(object);
            hit = 0;
          }
          break;
        case 3:
          if (GizmoBlowupBlowup((GIZMOBLOWUP_s *)object->context_object, 1, 1,
                                1, 0, 1)) {
            NewBuzz((nupad_s *)object->p112c->bound_pad, 0.1f, 0);
          }
          NewRumble((nupad_s *)object->p112c->bound_pad, 0.5f, 0);
          hit = 2;
          break;
        case 5:
          hit = 1;
          if (FUN_005f3520((Unk5f3520Src *)object,
                           (Unk5f3520Target *)object->context_object)) {
            hit = 2;
            FUN_00606cf0(0, (i32)object->context_object);
          }
          break;
        case 6:
          SuperCarry_PickUpBlowUp(object);
          hit = 2;
          FUN_00606cf0(0, (i32)object->context_object);
          object->f988 = object->context_timer;
          {
            FUN_00642c00(object,
                         ((WhipBlowup *)object->context_object)->special + 0x30,
                         NuAtan2D(((WhipBlowup *)object->context_object)->x20,
                                  ((WhipBlowup *)object->context_object)->z28),
                         &object->external_force.x, &object->launch_origin.x,
                         (i16 *)&object->start_angle, &size);
          }
          break;
        case 4:
          hit = 1;
          if (FUN_005f1580((Src005f1580 *)object,
                           (Dst005f1580 *)object->context_object)) {
            hit = 2;
            FUN_00606cf0(1, (i32)object->context_object);
          }
          break;
        case 9:
          if (object->force_target != NULL) {
            FUN_006063f0(object, object->force_target);
            hit = 2;
          } else {
            hit = 1;
          }
          break;
        case 2:
          if (object->force_target != NULL) {
            FUN_006063f0(object, object->force_target);
            hit = 2;
          } else if (object->context_object != NULL) {
            if (GizmoBlowupBlowup((GIZMOBLOWUP_s *)object->context_object, 1, 1,
                                  1, 0, 1)) {
              NewBuzz((nupad_s *)object->p112c->bound_pad, 0.1f, 0);
            }
            NewRumble((nupad_s *)object->p112c->bound_pad, 0.5f, 0);
            hit = 2;
          }
          break;
        }
        if (object->context_phase != 10) {
          if (hit == 2) {
            GameAudio_PlaySfx(0x70, &object->collision_position,
                              GameAudio_GetPlrSfxBits((GameObject_s *)object),
                              0);
            NewBuzzFrames((nupad_s *)object->p112c->bound_pad, 2, 0);
          } else if (hit == 1) {
            GameAudio_PlaySfx(0x71, &object->collision_position,
                              GameAudio_GetPlrSfxBits((GameObject_s *)object),
                              0);
            NewBuzzFrames((nupad_s *)object->p112c->bound_pad, 2, 0);
          }
        }
      }
    }
    if (object->character_context == -1) {
      if (!object->smashed) {
        if (object->context_phase == 7) {
          if (g_unk00961a30 != -1 &&
              object->p50->animations[g_unk00961a30] != 0) {
            object->character_context = (i8)g_unk00960534;
            object->context_animation = g_unk00961a30;
            object->context_duration = AnimDuration(
                object->character_id, object->context_animation, 0.0f, 0.0f, 1);
            object->context_timer = 0.0f;
            object->hit_done = 0;
            object->smashed = 1;
            PlayGruntSfx(object);
            GameCam_Blend(0, 1.0f, 0.0f, 1);
          }
        } else if (object->context_phase == 8) {
          if (g_unk00961a3c != -1 &&
              object->p50->animations[g_unk00961a3c] != 0) {
            object->character_context = (i8)g_unk00960534;
            object->context_animation = g_unk00961a3c;
            object->context_duration = AnimDuration(
                object->character_id, object->context_animation, 0.0f, 0.0f, 1);
            object->context_timer = 0.0f;
            object->hit_done = 0;
            object->smashed = 1;
            PlayGruntSfx(object);
            GameCam_Blend(0, 1.0f, 0.0f, 1);
          }
        } else if (object->context_phase == 2) {
          if (object->p112c->input_magnitude <= 0.0f) {
            object->target_velocity.z = 0.0f;
            object->target_velocity.x = 0.0f;
            object->velocity.z = 0.0f;
            object->velocity.x = 0.0f;
          }
        }
      }
      if (object->character_context == -1) {
        if (object->context_phase == 7 || object->context_phase == 8) {
          if (!object->smashed) {
            Whipper_CheckSmash(object);
          }
          if (object->context_phase == 8) {
            object->position.y = object->v964.y;
            object->velocity.y = -1.0f;
            FUN_005cfdc0(object);
            if (object->flags1fc & 0x80) {
              Hint_SetComplete(g_unk00960de8);
            }
          } else if (object->flags1fc & 0x80) {
            Hint_SetComplete(g_unk00960de4);
          }
        } else if (object->context_phase == 6) {
          SuperCarry_Start(object, (GIZMOBLOWUP_s *)object->context_object, 1);
        }
      }
    }
    return;
  }
  if ((object->flags1fc & 0x80) && object->ground_flags != 0 &&
      ObjLandReady(object)) {
    nuvec_s dir;
    i32 kind = -1;
    i32 anim = g_unk009619f0;
    GameObject_s *target = NULL;
    WHIPPER *whipper = NULL;
    V5f1620 *item = NULL;
    i32 whole = 0;
    i32 strong = 0;
    WhipBlowup *blowup = NULL;
    if (g_unk009619f0 == -1 || object->p50->animations[anim] == 0) {
      strong = 1;
    }
    NuVecRotateY(&dir, &v001, object->movement_angle);
    i32 low = 0;
    switch (mode) {
    case 0:
      if (!(PlayerItems_GetField64(object) & 2)) {
        low = 1;
      }
      break;
    case 1:
      if (PlayerItems_GetField64(object) & 2) {
        low = 1;
      }
      break;
    }
    if (mode == 0) {
      if (((i32 (*)(Unk0062bf50 *, i32))IsUnk0062bf50Clear)(
              (Unk0062bf50 *)object, 0x13)) {
        whipper = (WHIPPER *)FindNearestEntry_00605e30(
            WORLD, &object->lower_position, object, 0);
        if (whipper != NULL) {
          FUN_0062c880(object, (i32)whipper, 0x13);
        }
      }
      if (pressed) {
        whipper = NULL;
        if (object->glow_object != NULL && object->glow_kind == 0x13) {
          whipper = (WHIPPER *)FUN_0062c1d0((Unk0062c1d0Obj *)object);
          if (whipper != NULL) {
            if (whipper->b6e == 0) {
              kind = 7;
              if (g_unk00961a28 != -1 &&
                  object->p50->animations[g_unk00961a28] != 0) {
                anim = g_unk00961a28;
              }
              object->external_force = object->position;
              GameCam_Blend(0, 0.5f, 0.0f, 1);
            } else if (whipper->b6e == 1) {
              kind = 8;
              if (g_unk00961a34 != -1 &&
                  object->p50->animations[g_unk00961a34] != 0) {
                anim = g_unk00961a34;
              }
              object->external_force = object->position;
              GameCam_Blend(0, 0.5f, 0.0f, 1);
            }
          }
        }
      }
    }
    if (low && kind == -1) {
      if (g_unk00961a10 != -1 && object->p50->animations[g_unk00961a10] != 0) {
        if (((i32 (*)(Unk0062bf50 *, i32))IsUnk0062bf50Clear)(
                (Unk0062bf50 *)object, 0x12)) {
          item = FUN_005f1620((V5f1620 *)object, 1.0f, 0.24f, 0);
          if (item != NULL) {
            FUN_0062c880(object, (i32)item, 0x12);
            g_unk00aca6b4 = (i32)item;
            g_unk00aca6b8 = 1;
          }
        }
        if (pressed) {
          item = (V5f1620 *)FUN_0062c0f0((Unk0062c0f0Obj *)object);
          if (item != NULL) {
            item = FUN_005f1620((V5f1620 *)object, 1.0f, 0.24f, item);
            if (item != NULL) {
              kind = 4;
            }
          }
        }
      }
      if (kind == -1 && g_unk00961a10 != -1 &&
          object->p50->animations[g_unk00961a10] != 0) {
        if (((i32 (*)(Unk0062bf50 *, i32))IsUnk0062bf50Clear)(
                (Unk0062bf50 *)object, 0x10)) {
          blowup = (WhipBlowup *)GizmoBlowUpOpponent(object, 2.0f, 1.0f, 0.24f,
                                                     5, 0, 0, 4, 0x42, 0,
                                                     (i32)((GIZMOBLOWUP_s *)0));
          if (blowup != NULL) {
            FUN_0062c880(object, (i32)blowup, 0x10);
            g_unk00aca6b4 = (i32)blowup;
            g_unk00aca6b8 = 0;
          }
        }
        if (pressed) {
          blowup = (WhipBlowup *)FUN_0062bff0((Unk0062bff0Obj *)object);
          if (blowup != NULL) {
            blowup = (WhipBlowup *)GizmoBlowUpOpponent(
                object, 2.0f, 1.0f, 0.24f, 5, 0, 0, 4, 0x42, 0,
                (i32)((GIZMOBLOWUP_s *)blowup));
            if (blowup != NULL) {
              kind = 5;
            }
          }
        }
      }
      if (kind == -1 && g_unk00961a10 != -1 &&
          object->p50->animations[g_unk00961a10] != 0 &&
          FUN_00644560(object, 0)) {
        if (((i32 (*)(Unk0062bf50 *, i32))IsUnk0062bf50Clear)(
                (Unk0062bf50 *)object, 0x11)) {
          blowup = (WhipBlowup *)GizmoBlowUpOpponent(object, 2.0f, 1.0f, 0.24f,
                                                     5, 0, 0, 1, 0x42, 0,
                                                     (i32)((GIZMOBLOWUP_s *)0));
          if (blowup != NULL) {
            FUN_0062c880(object, (i32)blowup, 0x11);
            g_unk00aca6b4 = (i32)blowup;
            g_unk00aca6b8 = 0;
          }
        }
        if (pressed) {
          blowup = (WhipBlowup *)FUN_0062bff0((Unk0062bff0Obj *)object);
          if (blowup != NULL) {
            blowup = (WhipBlowup *)GizmoBlowUpOpponent(
                object, 2.0f, 1.0f, 0.24f, 5, 0, 0, 1, 0x42, 0,
                (i32)((GIZMOBLOWUP_s *)blowup));
            if (blowup != NULL) {
              kind = 6;
            }
          }
        }
      }
    }
    // Exact, but this spelling is a guess: testing a copy of `mode` keeps the
    // compiler from jumping past the second test.
    i32 which = mode;
    if (which == 1) {
      target = NULL;
      if (kind == -1) {
        if (((i32 (*)(Unk0062bf50 *, i32))IsUnk0062bf50Clear)(
                (Unk0062bf50 *)object, 0x14)) {
          GameObject_s *near_target = TargetGameObject(
              object, &object->collision_position, &dir, 0.34f, 0.115600005f, 0,
              1, 1, kind, 0.0f, (GameObject_s *)0, 0);
          if (near_target != NULL) {
            FUN_0062c880(object, (i32)near_target, 0x14);
          }
        }
        if (pressed) {
          GameObject_s *near_target = (GameObject_s *)FUN_0062bf60(object);
          if (near_target != NULL) {
            target = TargetGameObject(object, &object->collision_position, &dir,
                                      0.34f, 0.115600005f, 0, 1, 1, -1, 0.0f,
                                      near_target, 0);
            if (target != NULL) {
              kind = 9;
              whole = 1;
            }
          }
        }
        if (kind == -1) {
          if (((i32 (*)(Unk0062bf50 *, i32))IsUnk0062bf50Clear)(
                  (Unk0062bf50 *)object, 0x15)) {
            GameObject_s *near_target = TargetGameObject(
                object, &object->collision_position, &dir, 1.0f, 1.0f, 0, 1, 1,
                -1, 0.0576f, (GameObject_s *)0, 0);
            if (near_target != NULL) {
              FUN_0062c880(object, (i32)near_target, 0x15);
            }
          }
          target = NULL;
          if (pressed) {
            target = (GameObject_s *)FUN_0062bf60(object);
            if (target != NULL) {
              target =
                  TargetGameObject(object, &object->collision_position, &dir,
                                   1.0f, 1.0f, 0, 1, 1, -1, 0.0576f, target, 0);
              if (target != NULL) {
                kind = 9;
              }
            }
          }
        }
        if (kind == -1 && object->p112c->input_magnitude > 0.0f &&
            g_unk00961a08 != -1 &&
            object->p50->animations[g_unk00961a08] != 0) {
          if (((i32 (*)(Unk0062bf50 *, i32))IsUnk0062bf50Clear)(
                  (Unk0062bf50 *)object, 0x16)) {
            target = TargetGameObject(object, &object->collision_position, &dir,
                                      1.8f, 3.2399998f, 0, 1, 1, -1, 0.5625f,
                                      (GameObject_s *)0, 0);
            if (target != NULL) {
              FUN_0062c880(object, (i32)target, 0x16);
            }
          }
          if (pressed) {
            target = (GameObject_s *)FUN_0062bf60(object);
            if (target != NULL) {
              target = TargetGameObject(object, &object->collision_position,
                                        &dir, 1.8f, 3.2399998f, 0, 1, 1, -1,
                                        0.5625f, target, 0);
              if (target != NULL) {
                kind = 2;
                object->movement_facing_angle =
                    NuAtan2D(target->position.x - object->position.x,
                             target->position.z - object->position.z);
              }
            }
          }
        }
        if (kind == -1) {
          if (((i32 (*)(Unk0062bf50 *, i32))IsUnk0062bf50Clear)(
                  (Unk0062bf50 *)object, 0x17)) {
            WhipBlowup *near_blowup = (WhipBlowup *)GizmoBlowUpOpponent(
                object, 2.0f, 0.34f, 0.0f, 5, 0x18080, 0, 0, 0x42, 0,
                (i32)((GIZMOBLOWUP_s *)0));
            if (near_blowup != NULL) {
              FUN_0062c880(object, (i32)near_blowup, 0x17);
            }
          }
          if (pressed) {
            WhipBlowup *near_blowup =
                (WhipBlowup *)FUN_0062bff0((Unk0062bff0Obj *)object);
            if (near_blowup != NULL) {
              blowup = (WhipBlowup *)GizmoBlowUpOpponent(
                  object, 2.0f, 0.34f, 0.0f, 5, 0x18080, 0, 0, 0x42, 0,
                  (i32)((GIZMOBLOWUP_s *)near_blowup));
              if (blowup != NULL) {
                kind = (blowup->kind_flags & 1)   ? 6
                       : (blowup->kind_flags & 4) ? 5
                                                  : 3;
                whole = 1;
              }
            }
          }
        }
        if (kind == -1) {
          if (((i32 (*)(Unk0062bf50 *, i32))IsUnk0062bf50Clear)(
                  (Unk0062bf50 *)object, 0x18)) {
            WhipBlowup *near_blowup = (WhipBlowup *)GizmoBlowUpOpponent(
                object, 2.0f, 1.0f, 0.24f, 5, 0x18080, 0, 0, 0x42, 0,
                (i32)((GIZMOBLOWUP_s *)0));
            if (near_blowup != NULL) {
              FUN_0062c880(object, (i32)near_blowup, 0x18);
            }
          }
          if (pressed) {
            WhipBlowup *near_blowup =
                (WhipBlowup *)FUN_0062bff0((Unk0062bff0Obj *)object);
            if (near_blowup != NULL) {
              blowup = (WhipBlowup *)GizmoBlowUpOpponent(
                  object, 2.0f, 1.0f, 0.24f, 5, 0x18080, 0, 0, 0x42, 0,
                  (i32)((GIZMOBLOWUP_s *)near_blowup));
              if (blowup != NULL) {
                if (blowup->kind_flags & 1) {
                  kind = 6;
                } else if (blowup->kind_flags & 4) {
                  kind = 5;
                } else {
                  kind = 3;
                }
              }
            }
          }
        }
        if (kind == -1 && object->p112c->input_magnitude > 0.0f &&
            g_unk00961a08 != -1 &&
            object->p50->animations[g_unk00961a08] != 0) {
          if (((i32 (*)(Unk0062bf50 *, i32))IsUnk0062bf50Clear)(
                  (Unk0062bf50 *)object, 0x19)) {
            WhipBlowup *near_blowup = (WhipBlowup *)GizmoBlowUpOpponent(
                object, 2.0f, 1.8f, 0.75f, 5, 0x18080, 0, 0, 0x42, 1,
                (i32)((GIZMOBLOWUP_s *)0));
            if (near_blowup != NULL) {
              FUN_0062c880(object, (i32)near_blowup, 0x19);
            }
          }
          if (pressed) {
            WhipBlowup *near_blowup =
                (WhipBlowup *)FUN_0062bff0((Unk0062bff0Obj *)object);
            if (near_blowup != NULL) {
              blowup = (WhipBlowup *)GizmoBlowUpOpponent(
                  object, 2.0f, 1.8f, 0.75f, 5, 0x18080, 0, 0, 0x42, 1,
                  (i32)((GIZMOBLOWUP_s *)near_blowup));
              if (blowup != NULL && !(blowup->kind_flags & 5)) {
                kind = 2;
                object->movement_facing_angle =
                    NuAtan2D(blowup->x30 - object->position.x,
                             blowup->z38 - object->position.z);
              }
            }
          }
        }
        if (kind == -1) {
          if (((i32 (*)(Unk0062bf50 *, i32))IsUnk0062bf50Clear)(
                  (Unk0062bf50 *)object, 0x1b)) {
            GameObject_s *near_target = TargetGameObject(
                object, &object->collision_position, &dir, 1.0f, 1.0f, 0, 1, 1,
                -1, 0.0576f, (GameObject_s *)0, 1);
            if (near_target != NULL &&
                SpecialMove_Check(object, near_target, 0x200, 0) != -1) {
              FUN_0062c880(object, (i32)near_target, 0x1b);
            }
          }
          if (pressed) {
            GameObject_s *near_target = (GameObject_s *)FUN_0062bf60(object);
            if (near_target != NULL) {
              TargetGameObject(object, &object->collision_position, &dir, 1.0f,
                               1.0f, 0, 1, 1, -1, 0.0576f, near_target, 1);
            }
          }
          return;
        }
      }
    } else if (which == 2) {
      FUN_0062c880(object, (i32)1, 0x1a);
      if (Unk_0062c5b0(object) && pressed && kind == -1) {
        if (object->p112c->input_magnitude > 0.0f && g_unk00961a08 != -1 &&
            object->p50->animations[g_unk00961a08] != 0) {
          kind = 2;
        } else {
          kind = 1;
        }
      }
    }
    if (kind == 2) {
      strong = 1;
    } else if (kind == 3 || kind == 9) {
      // Exact, but this spelling is a guess: the one-pass loop keeps the
      // compiler from jumping past the `whole` test where `whole` is known.
      for (i32 i = 0; i < 1; i++) {
        if (whole && g_unk00961a18 != -1 &&
            object->p50->animations[g_unk00961a18] != 0) {
          strong = 1;
        }
      }
    }
    if (kind != -1) {
      AlertSurroundingCreatures(object, &object->collision_position, 1);
      object->character_context = (i8)g_unk00960534;
      if (anim == g_unk009619f0) {
        object->context_animation = FUN_00606430(object, anim);
      } else {
        object->context_animation = anim;
      }
      object->grabbing = 0;
      object->context_timer = 0.0f;
      object->context_phase = 0;
      object->b9e1 = kind;
      object->context_duration = AnimDuration(
          object->character_id, object->context_animation, 0.0f, 0.0f, 0);
      object->smashed = 0;
      GameAudio_PlaySfx(0x6f, &object->collision_position,
                        GameAudio_GetPlrSfxBits((GameObject_s *)object), 0);
      SetWeaponIn(object);
      object->force_target = NULL;
      object->context_object = NULL;
      object->placed = 0;
      object->b9e4_8 = whole;
      object->special_move = -1;
      if (object->b9e1 == 7) {
        object->context_object = whipper;
        object->launch_origin.x = whipper->v1c.x;
        object->launch_origin.y = whipper->v1c.y;
        object->launch_origin.z = whipper->v1c.z;
        object->movement_facing_angle = whipper->angle + 0x8000;
        object->placed = 1;
      } else if (object->b9e1 == 8) {
        object->context_object = whipper;
        object->launch_origin.x = whipper->v1c.x;
        object->launch_origin.y = whipper->v1c.y + whipper->f68;
        object->launch_origin.z = whipper->v1c.z;
        object->v964.x = whipper->v1c.x;
        object->v964.y = whipper->v1c.y + 0.005f;
        object->v964.z = whipper->v1c.z;
        object->placed = 1;
      } else if (object->b9e1 == 6) {
        object->context_object = blowup;
        if (blowup != NULL) {
          object->movement_facing_angle =
              NuAtan2D(blowup->x58 - object->position.x,
                       blowup->z60 - object->position.z);
        }
      } else if (object->b9e1 == 3 || object->b9e1 == 5) {
        object->context_object = blowup;
        if (blowup != NULL) {
          object->movement_facing_angle =
              NuAtan2D(blowup->x30 - object->position.x,
                       blowup->z38 - object->position.z);
        }
      } else if (object->b9e1 == 4) {
        object->context_object = item;
        if (item != NULL) {
          object->movement_facing_angle =
              NuAtan2D(((WhipBlowup *)item)->x30 - object->position.x,
                       ((WhipBlowup *)item)->z38 - object->position.z);
        }
      } else if (object->b9e1 == 9) {
        object->force_target = target;
        object->movement_facing_angle =
            NuAtan2D(target->collision_position.x - object->position.x,
                     target->collision_position.z - object->position.z);
      }
      if (strong) {
        FUN_00606640(object, target, (GIZMOBLOWUP_s *)blowup);
      }
    }
  }
}

i32 FUN_00608980(GameObject_s *o) {
  nuvec_s v;
  f32 out[3];
  u8 m = o->b9e1;
  if (m == 7) {
    if (o->b9e4 & 8) {
      AnimSpeedXZ(o->p50, o->context_animation, &v.x, &v.z);
      v.y = o->target_velocity.y;
      NuVecRotateY(&o->target_velocity, &v, o->movement_facing_angle);
      return 0;
    }
    o->target_velocity.x = (o->launch_origin.x - o->position.x) * 6.0;
    o->target_velocity.z = (o->launch_origin.z - o->position.z) * 6.0;
    return 0;
  }
  if (m == 8) {
    FUN_00606d60(o, (nuvec_s *)out);
    o->target_velocity.x = (out[0] - o->position.x) * 20.0;
    o->target_velocity.y = (out[1] - o->position.y) * 20.0;
    o->target_velocity.z = (out[2] - o->position.z) * 20.0;
    return 1;
  }
  if (m == 2) {
    if (AnimSpeedXZ(o->p50, o->context_animation, &v.x, &v.z) == 0) {
      v.x = 0.0f;
      v.z = o->p54->game_character->run_speed;
    }
    NuVecRotateY(&v, &v, o->movement_facing_angle);
    o->target_velocity.x = v.x;
    o->target_velocity.z = v.z;
    return 0;
  }
  o->target_velocity.x = 0.0f;
  o->target_velocity.z = 0.0f;
  return 0;
}

void Unk_00608af0(void) {}
