// gameapi/unk_005dfcf0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gizmo_unk.h"

// FUNCTION: LEGOBATMAN 0x005dfcf0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005dfcf0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

// The rest of this TU is the Mac's Ledge file (Ledges_Load ..
// Ledges_RegisterGizmo 0x5e0750, then the Ledge_* move code); callbacks
// named by their RegisterGizmo slot.

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/numath/numtx.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

typedef struct LEDGETYPE_s {
  char *name; // 0x00
  u8 pad4[0xa - 0x4];
  char code; // 0x0a
  u8 padb;
  nuvec_s v0c; // 0x0c
  nuvec_s v18; // 0x18
  u8 pad24[0x28 - 0x24];
  nuhspecial_s special;     // 0x28
  nuhspecial_s hot_special; // 0x34
} LEDGETYPE;

typedef struct LEDGE_s {
  char name[8];           // 0x00
  nuvec_s position;       // 0x08
  nuvec_s min;            // 0x14
  nuvec_s max;            // 0x20
  nuhspecial_s special;   // 0x2c, the ledge rides on this special
  nuvec_s local_position; // 0x38
  u16 angle;              // 0x44
  char code;              // 0x46
  u8 active : 1;          // 0x47
  u8 visible : 1;         // 0x47 bit 1
  u8 type;                // 0x48
  union {
    struct {
      u8 hot : 1;   // 0x49
      u8 b49_1 : 1; // 0x49 bit 1
      u8 b49_2 : 1; // 0x49 bit 2
    };
    u8 b49; // 0x49
  };
  i16 s4a;         // 0x4a
  i16 s4c;         // 0x4c
  u16 local_angle; // 0x4e
  u16 turn;        // 0x50
  u8 pad52[0x54 - 0x52];
} LEDGE;

typedef struct LEDGEPROGRESS_s {
  u32 active[8];  // 0x00
  u32 visible[8]; // 0x20
} LEDGEPROGRESS;

// GLOBAL: LEGOBATMAN 0x00961398
extern LEDGETYPE LedgeTypes[8];
// GLOBAL: LEGOBATMAN 0x0096048c
extern i32 g_unk0096048c;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *g_unk00ab3960[8];

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
void NuMtxSetRotationY(numtx_s *m, i32 a);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
int NuSpecialExistsFn(nuhspecial_s *sp);
int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
void NuMtxMul(numtx_s *m, numtx_s *m0, numtx_s *m1);
void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);
i32 RotDiff(u16 current, u16 target);
float NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

struct Unk_GameObject1144 {
  u8 pad0[0x14];
  u8 flags14; // 0x14
};

// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" void NuMemCpy(void *destination, const void *source, u32 count);

// GLOBAL: LEGOBATMAN 0x00a958c8
extern nugscn_s *area_scene;
// GLOBAL: LEGOBATMAN 0x00a958ac
extern nugscn_s *things_scene;

// GLOBAL: LEGOBATMAN 0x00961598
static char *Ledge_OutputNames[2] = {"CanUse", "Occupied"};

extern "C" i32 EdFileReadInt(void);
extern "C" char EdFileReadChar(void);
extern "C" i16 EdFileReadShort(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);
extern "C" u8 EdFileReadUnsignedChar(void);
i32 GizmoFileReadName(char *name);
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name);

// FUNCTION: LEGOBATMAN 0x005dfd10
i32 Ledges_Load(void *world_ptr, void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  char name[0x40];
  if (world->ledge_count == 0) {
    i32 version = EdFileReadInt();
    world->ledge_count = EdFileReadInt();
    for (i32 i = 0; i < world->ledge_count; i++) {
      memset(&world->ledges[i], 0, sizeof(LEDGE));
      EdFileRead(world->ledges[i].name, 8);
      EdFileReadNuVec(&world->ledges[i].position);
      world->ledges[i].angle = EdFileReadShort();
      world->ledges[i].code = EdFileReadChar();
      if (version >= 2) {
        world->ledges[i].s4a = EdFileReadShort();
        world->ledges[i].s4c = EdFileReadShort();
      } else {
        world->ledges[i].s4a = -1;
        world->ledges[i].s4c = -1;
      }
      if (version >= 3)
        world->ledges[i].b49 = EdFileReadUnsignedChar();
      else
        world->ledges[i].b49 = 0;
      if (version >= 4 && GizmoFileReadName(name)) {
        NuSpecialFind(world->scn140, &world->ledges[i].special, name, 1);
        EdFileReadNuVec(&world->ledges[i].local_position);
        world->ledges[i].local_angle = EdFileReadShort();
      }
      if (version < 5) {
        world->ledges[i].b49_1 = 1;
        world->ledges[i].b49_2 = 1;
      }
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005dfec0
void *Ledges_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  world->ledges = NULL;
  world->ledge_count = 0;
  if (world->current_level->max_ledges > 0) {
    world->ledges = (LEDGE *)GameBufferAlloc(&world->buf104, &world->bufEnd108,
                                             world->current_level->max_ledges *
                                                 sizeof(LEDGE));
  }
  return world->ledges;
}

// FUNCTION: LEGOBATMAN 0x005dff10
static void Ledge_Reset(LEDGE *ledge) {
  nuvec_s v;
  i32 i;
  for (i = 0; i < 8; i++) {
    if (ledge->code == LedgeTypes[i].code) {
      ledge->type = i;
      break;
    }
  }
  if (i == 8) {
    ledge->type = 2;
    ledge->code = LedgeTypes[2].code;
  }
  ledge->min.x = ledge->min.y = ledge->min.z = 999.0f;
  ledge->max.x = ledge->max.y = ledge->max.z = -999.0f;
  for (i = 0; i < 2; i++) {
    NuVecRotateY(&v,
                 i == 0 ? &LedgeTypes[ledge->type].v0c
                        : &LedgeTypes[ledge->type].v18,
                 ledge->angle);
    if (v.x < ledge->min.x)
      ledge->min.x = v.x;
    if (v.x > ledge->max.x)
      ledge->max.x = v.x;
    if (v.y < ledge->min.y)
      ledge->min.y = v.y;
    if (v.y > ledge->max.y)
      ledge->max.y = v.y;
    if (v.z < ledge->min.z)
      ledge->min.z = v.z;
    if (v.z > ledge->max.z)
      ledge->max.z = v.z;
  }
  ledge->min.x -= 0.05f;
  ledge->min.y -= 0.05f;
  ledge->min.z -= 0.05f;
  ledge->max.x += 0.05f;
  ledge->max.y += 0.05f;
  ledge->max.z += 0.05f;
  NuVecAdd(&ledge->min, &ledge->min, &ledge->position);
  NuVecAdd(&ledge->max, &ledge->max, &ledge->position);
  ledge->active = 1;
  ledge->visible = 1;
  ledge->turn = 0;
}

// FUNCTION: LEGOBATMAN 0x005e0080
void Ledge_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo != NULL)
    ((LEDGE *)gizmo->object)->visible = visible != 0;
}

// FUNCTION: LEGOBATMAN 0x005e00a0
void Ledge_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo != NULL)
    ((LEDGE *)gizmo->object)->active = active != 0;
}

// FUNCTION: LEGOBATMAN 0x005e00c0
void Ledges_Reset(void *world_ptr, void *unused, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  LEDGEPROGRESS *progress = (LEDGEPROGRESS *)progress_ptr;
  char name[64];
  if (world == NULL)
    return;
  for (i32 i = 0; i < 8; i++) {
    LEDGETYPE *type = &LedgeTypes[i];
    memset(&type->special, 0, sizeof(nuhspecial_s));
    if ((world->scn140 == NULL ||
         !NuSpecialFind(world->scn140, &type->special, type->name, 1)) &&
        (area_scene == NULL ||
         !NuSpecialFind(area_scene, &type->special, type->name, 1)) &&
        things_scene != NULL)
      NuSpecialFind(things_scene, &type->special, type->name, 1);
    NuMemCpy(&type->hot_special, &type->special, sizeof(nuhspecial_s));
    NuStrCpy(name, type->name);
    NuStrCat(name, "_hot");
    if ((world->scn140 == NULL ||
         !NuSpecialFind(world->scn140, &type->hot_special, name, 1)) &&
        (area_scene == NULL ||
         !NuSpecialFind(area_scene, &type->hot_special, name, 1)) &&
        things_scene != NULL)
      NuSpecialFind(things_scene, &type->hot_special, name, 1);
  }
  LEDGE *ledge = world->ledges;
  if (ledge != NULL) {
    for (i32 i = 0; i < world->ledge_count; i++, ledge++) {
      Ledge_Reset(ledge);
      if (progress != NULL && i < 256) {
        i32 word = i / 32;
        u32 bit = 1 << (i & 31);
        ledge->visible = (progress->visible[word] & bit) != 0;
        ledge->active = (progress->active[word] & bit) != 0;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005e0260
LEDGE *Ledge_FindNearest(WORLDINFO_s *world, nuvec_s *pos, GameObject_s *obj,
                         f32 *dist) {
  LEDGE *nearest = NULL;
  f32 best;
  LEDGE *ledge = world->ledges;
  best = 1000000000.0f;
  for (i32 i = 0; i < world->ledge_count; i++, ledge++) {
    f32 d;
    if (obj != NULL) {
      if (!ledge->visible || !ledge->active)
        continue;
      if (ledge->hot && (obj->p1144 == NULL || !(obj->p1144->flags14 & 1)))
        continue;
      d = NuVecDistSqr(pos, &ledge->position, NULL);
    } else {
      d = NuVecDistSqr(pos, &ledge->position, NULL);
    }
    if (d < best) {
      best = d;
      nearest = ledge;
    }
  }
  if (dist != NULL)
    *dist = best;
  return nearest;
}

// FUNCTION: LEGOBATMAN 0x005e0320
void Ledges_Update(void *world_ptr, void *unused, f32 dt) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  numtx_s mtx;
  nuvec_s dir;
  if (world->ledges == NULL)
    return;
  LEDGE *ledge = world->ledges;
  for (i32 i = 0; i < world->ledge_count; i++, ledge++) {
    if (NuSpecialExistsFn(&ledge->special)) {
      u16 old_angle = ledge->angle;
      u8 visible = ledge->visible;
      u8 active = ledge->active;
      NuMtxSetRotationY(&mtx, ledge->local_angle);
      NuMtxTranslate(&mtx, &ledge->local_position);
      NuMtxMul(&mtx, &mtx, NuSpecialGetDrawMtx(&ledge->special));
      ledge->position = *(nuvec_s *)&mtx.m30;
      NuVecMtxRotate(&dir, &v001, &mtx);
      ledge->angle = NuAtan2D(dir.x, dir.z);
      Ledge_Reset(ledge);
      ledge->visible = visible;
      ledge->active = active;
      ledge->turn = RotDiff(old_angle, ledge->angle);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005e0450
void Ledges_Draw(void *world_ptr, void *unused, f32 dt) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  numtx_s mtx;
  LEDGE *ledge = world->ledges;
  if (ledge == NULL)
    return;
  for (i32 i = 0; i < world->ledge_count; i++, ledge++) {
    if (ledge->visible) {
      nuhspecial_s *special;
      if (ledge->hot)
        special = &LedgeTypes[ledge->type].hot_special;
      else
        special = &LedgeTypes[ledge->type].special;
      if (NuSpecialExistsFn(special)) {
        NuMtxSetRotationY(&mtx, ledge->angle);
        NuMtxTranslate(&mtx, &ledge->position);
        if (ledge->hot)
          NuSpecialDrawAt(special, &mtx);
        else
          NuSpecialDrawAt(special, &mtx);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005e0500
i32 Ledges_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL)
    return world->current_level->max_ledges;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005e0520
void Ledges_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr,
                      void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  for (i32 i = 0; i < world->ledge_count; i++) {
    if (NuStrLen(world->ledges[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &world->ledges[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x005e0590
char *Ledge_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((LEDGE *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x005e05a0
i32 Ledge_GetNumOutputs(GIZMO *gizmo) { return 2; }

// FUNCTION: LEGOBATMAN 0x005e05b0
char *Ledge_GetOutputName(GIZMO *gizmo, i32 output) {
  if ((u32)output <= 1)
    return Ledge_OutputNames[output];
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x005e05d0
i32 Ledge_GetOutput(GIZMO *gizmo, i32 output, i32 b) {
  LEDGE *ledge = (LEDGE *)gizmo->object;
  switch (output) {
  case 0:
    if (ledge->visible && ledge->active)
      return 1;
    break;
  case 1:
    if (ledge->visible && ledge->active && g_unk0096048c != -1) {
      for (i32 i = 0; i < 8; i++) {
        GameObject_s *obj = g_unk00ab3960[i];
        if (obj != NULL && obj->b9db == g_unk0096048c &&
            (LEDGE *)obj->techno == ledge)
          return 1;
      }
    }
    break;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005e0640
void *Ledges_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(LEDGEPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x005e0660
void Ledges_ClearProgress(void *world, void *progress_ptr) {
  LEDGEPROGRESS *progress = (LEDGEPROGRESS *)progress_ptr;
  if (progress != NULL) {
    memset(progress->active, 0xff, sizeof(progress->active));
    memset(progress->visible, 0xff, sizeof(progress->visible));
  }
}

// FUNCTION: LEGOBATMAN 0x005e06a0
void Ledges_StoreProgress(void *world_ptr, void *unused, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  LEDGEPROGRESS *progress = (LEDGEPROGRESS *)progress_ptr;
  if (progress == NULL)
    return;
  Ledges_ClearProgress(NULL, progress);
  if (world != NULL && world->ledges != NULL) {
    LEDGE *ledge = world->ledges;
    for (i32 i = 0; i < world->ledge_count; i++, ledge++) {
      if (i >= 256)
        break;
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      if (!ledge->visible)
        progress->visible[word] &= ~bit;
      if (!ledge->active)
        progress->active[word] &= ~bit;
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00961394
i32 ledge_gizmotype_id = -1;

// FUNCTION: LEGOBATMAN 0x005e0750
ADDGIZMOTYPE *Ledges_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00961650
  static char *name = "Ledge";
  // GLOBAL: LEGOBATMAN 0x00ac7470
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(LEDGEPROGRESS);
  addtype.fns.get_max_gizmos_fn = Ledges_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = Ledges_AddGizmos;
  addtype.fns.early_update_fn = Ledges_Update;
  addtype.fns.late_update_fn = NULL;
  addtype.fns.draw_fn = Ledges_Draw;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = Ledge_GetGizmoName;
  addtype.fns.get_output_fn = Ledge_GetOutput;
  addtype.fns.get_output_name_fn = Ledge_GetOutputName;
  addtype.fns.get_num_outputs_fn = Ledge_GetNumOutputs;
  addtype.fns.activate_fn = Ledge_Activate;
  addtype.fns.activate_rev_fn = NULL;
  addtype.fns.set_visibility_fn = Ledge_SetVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = NULL;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = Ledges_AllocateProgressData;
  addtype.fns.clear_progress_fn = Ledges_ClearProgress;
  addtype.fns.store_progress_fn = Ledges_StoreProgress;
  addtype.fns.reset_fn = Ledges_Reset;
  addtype.fns.reserve_buffer_space_fn = Ledges_ReserveBufferSpace;
  addtype.fns.load_fn = Ledges_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  ledge_gizmotype_id = type_id;
  return &addtype;
}

struct Unk5e1ed0 {
  char pad0[0x17c];
  f32 f17c;
  char pad1[0x8];
  f32 f188;
  char pad2[0x7cc];
  f32 f958;
  f32 f95c;
  f32 f960;
};

struct Unk5e1e80 {
  char pad0[0x190];
  f32 f190, f194, f198;
  char pad1[0x958 - 0x19c];
  f32 f958, f95c, f960;
  char pad2[0x1440 - 0x964];
  f32 o1440, o1444, o1448;
};

struct Unk5e0970Obj {
  char pad0[0x5c];
  f32 f5c;
  char pad60[4];
  f32 f64;
  char pad68[0x1dc - 0x68];
  f32 f1dc;
};
struct Unk5e0970Cam {
  char pad0[0x1fc];
  i32 angle;
};
extern Unk5e0970Cam *GameCam;
extern f32 g_unk009615a0;

#include <math.h>

struct Unk5e0870Cam {
  char pad0[8];
  nuvec_s pos;
  char pad14[0x44 - 0x14];
  u16 angle;
};
struct Unk5e0870Obj {
  char pad0[0x5a];
  u16 angle;
  char pad5c[0x1dc - 0x5c];
  f32 f1dc;
  char pad1e0[0x94c - 0x1e0];
  nuvec_s p94c;
  nuvec_s p958;
  nuvec_s p964;
  nuvec_s p970;
  char pad97c[0x9bc - 0x97c];
  Unk5e0870Cam *cam;
};
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

// FUNCTION: LEGOBATMAN 0x005e0870
void Ledge_SetPlayerAttach(Unk5e0870Obj *o, nuvec_s *pos, u16 angle) {
  o->angle = angle;
  o->p94c = *pos;
  nuvec_s d;
  d.x = -NuSinApprox(angle) * o->f1dc;
  d.z = -NuCosApprox(angle) * o->f1dc;
  o->p958.x = d.x + o->p94c.x;
  o->p958.y = o->p94c.y;
  o->p958.z = o->p94c.z + d.z;
  o->p964.x = o->p958.x - o->cam->pos.x;
  o->p964.y = 0.0f;
  o->p964.z = o->p958.z - o->cam->pos.z;
  NuVecRotateY(&o->p964, &o->p964, -o->cam->angle);
  NuVecSub(&o->p970, &o->p94c, &o->cam->pos);
  NuVecRotateY(&o->p970, &o->p970, -o->cam->angle);
}

// FUNCTION: LEGOBATMAN 0x005e0970
static i32 Ledge_LateralMiss(nuvec_s *pos, Unk5e0970Obj *obj) {
  nuvec_s v;
  v.x = pos->x - obj->f5c;
  v.z = pos->z - obj->f64;
  NuVecRotateY(&v, &v, -GameCam->angle);
  f32 a = v.x;
  u32 bits = *(u32 *)&a;
  bits &= 0x7fffffff;
  a = *(f32 *)&bits;
  if (a > obj->f1dc * g_unk009615a0)
    return 1;
  return 0;
}

f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
// GLOBAL: LEGOBATMAN 0x00ac7468
extern i32 g_unk00ac7468;
struct Unk5e09e0Obj {
  char pad0[0x1fc];
  u32 f1fc;
  char pad200[0x1144 - 0x200];
  Unk_GameObject1144 *p1144;
  char pad1148[0x141c - 0x1148];
  LEDGE *p141c;
  u8 b1420;
};
struct Unk5e09e0World {
  char pad0[0x5214];
  LEDGE *ledges;
  i32 count;
};
#define TYPE_U16(t, off) (*(u16 *)((u8 *)(t) + (off)))

// STUB: LEGOBATMAN 0x005e09e0
i32 Ledge_AttachPoint(void *a, void *b, f32 *pos, f32 *dir, f32 *c, i32 *out,
                      i32 d, i32 e, i32 f) {
  Unk5e09e0Obj *obj = (Unk5e09e0Obj *)a;
  Unk5e09e0World *world = (Unk5e09e0World *)b;
  i32 *flagR = (i32 *)d;
  i32 *flagL = (i32 *)e;
  LEDGE *forced = (LEDGE *)f;
  i32 saved = g_unk00ac7468;
  LEDGE *led = world->ledges;
  LEDGE *candA;
  LEDGE *candB;
  f32 bestA;
  f32 bestB;
  i32 angA;
  i32 angB;
  nuvec_s posA, posB, v, t2, w1, w2;
  LEDGETYPE *type;
  f32 dist, dsq;
  i32 i, near_, snapped, ang;
  g_unk00ac7468 = 0;
  if (led == 0)
    return 0;
  bestB = 100000.0f;
  bestA = 100000.0f;
  candA = 0;
  candB = 0;
  angA = 0;
  angB = 0;
  if (flagR)
    *flagR = 0;
  if (flagL)
    *flagL = 0;
  for (i = 0; i < world->count; i++, led++) {
    if (forced) {
      if (i != 0)
        break;
      led = forced;
    } else if (obj) {
      u32 bit7 = (obj->f1fc >> 7) & 1;
      if (!bit7 && obj->b1420 == 6 && obj->p141c) {
        if (i != 0)
          break;
        led = obj->p141c;
      }
      if (!led->visible || !led->active)
        continue;
      if ((led->b49 & 0x10) && bit7)
        continue;
      if (led->b49 & 1) {
        Unk_GameObject1144 *p = obj->p1144;
        if (p == 0 || !(p->flags14 & 1))
          continue;
      }
    }
    if (dir != 0 && c != 0) {
      if (dir[0] > led->max.x || c[0] < led->min.x || dir[2] > led->max.z ||
          c[2] < led->min.z || dir[1] > led->max.y || c[1] < led->min.y)
        continue;
    }
    type = &LedgeTypes[led->type];
    v.x = pos[0] - led->position.x;
    v.y = 0.0f;
    v.z = pos[2] - led->position.z;
    NuVecRotateY(&v, &v, -(i32)led->angle);
    near_ = 0;
    if (type->padb != 0) {
      w1.x = v.x;
      w1.y = v.y;
      w1.z = v.z;
      snapped = 0;
      if (obj && (obj->f1fc & 0x80)) {
        if (led->s4a == -1 && led->s4c == -1 &&
            !(type->v18.x - type->v0c.x > (f64)0.2f)) {
          if (led->b49 & 6) {
            v.x = (type->v18.x + type->v0c.x) * 0.5;
            if (flagR)
              *flagR = 1;
            if (flagL)
              *flagL = 1;
          }
        } else {
          if (flagR && (led->b49 & 4) && led->s4c == -1 &&
              type->v18.x < v.x + (f64)0.11f)
            *flagR = 1;
          if (flagL && (led->b49 & 2) && led->s4a == -1 &&
              type->v0c.x > v.x - (f64)0.11f)
            *flagL = 1;
          if ((led->b49 & 4) && led->s4c == -1 &&
              type->v18.x < v.x + (f64)0.1f) {
            snapped = 1;
            v.x = type->v18.x - (f64)0.1f;
            if (v.x < type->v0c.x + (f64)0.1f)
              v.x = type->v0c.x + (f64)0.1f;
          } else if ((led->b49 & 2) && led->s4a == -1 &&
                     type->v0c.x > v.x - (f64)0.1f) {
            snapped = 1;
            v.x = type->v0c.x + (f64)0.1f;
            if (v.x > type->v18.x - (f64)0.1f)
              v.x = type->v18.x - (f64)0.1f;
          }
        }
      }
      if (type->v0c.x > v.x || type->v18.x < v.x) {
        if (snapped)
          continue;
        if (type->v0c.x > v.x)
          goto left;
        goto right;
      }
      dist = NuVecMag(&w1);
      if (bestA <= dist)
        continue;
      v.z = 0.0f;
      NuVecRotateY(&v, &v, led->angle);
      NuVecAdd(&t2, &v, &led->position);
      if (saved && Ledge_LateralMiss(&t2, (Unk5e0970Obj *)obj))
        continue;
      bestA = dist;
      posA = t2;
      angA = led->angle;
      candA = led;
      continue;
    } else {
      if (obj && (obj->f1fc & 0x80)) {
        if ((led->s4a == -1) != (led->s4c == -1))
          continue;
      }
      ang = (u16)NuAtan2D(v.x - type->v0c.x, v.z - type->v18.z);
      if ((u32)(RotDiff(TYPE_U16(type, 0x26), ang) + 0x2000) > 0x4000) {
        near_ = 1;
        goto left;
      }
      w2.x = NuSinApprox(ang) * NuFabs(type->v0c.x) + type->v0c.x;
      w2.y = 0.0f;
      w2.z = NuSinApprox(ang + 0x4000) * NuFabs(type->v0c.x) + type->v18.z;
      dist = NuVecDist(&v, &w2, 0);
      if (bestA <= dist)
        continue;
      NuVecRotateY(&v, &w2, led->angle);
      NuVecAdd(&t2, &v, &led->position);
      if (saved && Ledge_LateralMiss(&t2, (Unk5e0970Obj *)obj))
        continue;
      bestA = dist;
      posA = t2;
      angA = (u16)(led->angle + ang);
      candA = led;
      if (TYPE_U16(type, 0x24) > 0x8000)
        angA += 0x8000;
      continue;
    }
  left:
    dsq = NuVecDistSqr(&v, &type->v0c, 0);
    if (!(bestB <= dsq)) {
      NuVecRotateY(&v, &type->v0c, led->angle);
      NuVecAdd(&t2, &v, &led->position);
      if (saved && Ledge_LateralMiss(&t2, (Unk5e0970Obj *)obj))
        continue;
      bestB = dsq;
      posB = t2;
      candB = led;
      angB = led->angle;
    }
    if (!near_)
      continue;
  right:
    dsq = NuVecDistSqr(&v, &type->v18, 0);
    if (bestB <= dsq)
      continue;
    NuVecRotateY(&v, &type->v18, led->angle);
    NuVecAdd(&t2, &v, &led->position);
    if (saved && Ledge_LateralMiss(&t2, (Unk5e0970Obj *)obj))
      continue;
    bestB = dsq;
    posB = t2;
    candB = led;
    angB = led->angle;
    if (type->padb == 0)
      angB += TYPE_U16(type, 0x24);
  }
  if (candA) {
    *(nuvec_s *)pos = posA;
    *(u16 *)out = (u16)angA;
    return (i32)candA;
  }
  if (candB) {
    *(nuvec_s *)pos = posB;
    *(u16 *)out = (u16)angB;
    return (i32)candB;
  }
  return 0;
}
struct Unk5e1230Model {
  char pad0[0xc];
  i32 *anims;
};
struct Unk5e1230Pad {
  i32 *pad;
};
struct Unk5e1230Obj {
  char pad0[8];
  f32 f8;
  char padc[0x50 - 0xc];
  Unk5e1230Model *model;
  char pad54[0x58 - 0x54];
  u16 f58;
  u16 f5a;
  char pad5c[0x68 - 0x5c];
  u32 f68, f6c, f70;
  char pad74[0x988 - 0x74];
  f32 f988;
  char pad98c[0x9bc - 0x98c];
  u32 f9bc;
  char pad9c0[0x9d0 - 0x9c0];
  i16 s9d0;
  char pad9d2[0x9db - 0x9d2];
  u8 b9db;
  char pad9dc[0x9e4 - 0x9dc];
  u32 f9e4;
  char pad9e8[0x112c - 0x9e8];
  Unk5e1230Pad *pad112c;
  char pad1130[0x15b0 - 0x1130];
  i16 s15b0;
  char pad15b2[2];
};

f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);
f32 AnimListFrame(void *model, i32 anim, i32 frame);
void ResetAnimPacket(void *packet, i32 animation);
void NewBuzzFrames(i32 *pad, i32 frames, i32 unused);
void PlayGruntSfx(void *obj);

// GLOBAL: LEGOBATMAN 0x009618f4
extern i16 g_unk009618f4;
// GLOBAL: LEGOBATMAN 0x009618f8
extern i16 g_unk009618f8;
// GLOBAL: LEGOBATMAN 0x009618fc
extern i16 g_unk009618fc;
// GLOBAL: LEGOBATMAN 0x009619c4
extern i16 g_unk009619c4;
// GLOBAL: LEGOBATMAN 0x0096049c
extern i32 g_unk0096049c;
// GLOBAL: LEGOBATMAN 0x0096048c
extern i32 g_unk0096048c;
// GLOBAL: LEGOBATMAN 0x00ab056c
extern u32 g_unkab056c[3];

// FUNCTION: LEGOBATMAN 0x005e1230
i32 Ledge_AttachTo(Unk5e1230Obj *obj, u32 a, nuvec_s *pos, i32 angle) {
  i32 has8 = g_unk009618f8 != -1 && obj->model->anims[g_unk009618f8] != 0;
  obj->f9bc = a;
  if (g_unk009618f4 == -1 || obj->model->anims[g_unk009618f4] == 0) {
    if (has8)
      goto use8;
  } else {
    if (g_unk0096049c != -1 && (i8)obj->b9db == g_unk0096049c &&
        g_unk009619c4 != -1 && obj->s9d0 == g_unk009619c4) {
      obj->s9d0 = g_unk009618f4;
      obj->f988 = AnimDuration(obj->s15b0, obj->s9d0, 0.0f, 0.0f, 1);
      ResetAnimPacket(&obj->f8, -1);
      obj->f9e4 |= 0x200;
      goto done;
    }
    if (has8)
      goto use8;
    f32 frame = AnimListFrame(obj->model, g_unk009618f4, 0);
    if (frame >= 1.0f) {
      f32 dur = AnimDuration(obj->s15b0, g_unk009618f4, frame, 0.0f, 1);
      if (dur > 0.0f) {
        obj->s9d0 = g_unk009618f4;
        ResetAnimPacket(&obj->f8, obj->s9d0);
        obj->f9e4 |= 0x200;
        obj->f988 = dur;
        obj->f8 = frame;
        goto done;
      }
    }
  }
  obj->s9d0 = g_unk009618fc;
  obj->f9e4 &= 0xfffffdff;
  ResetAnimPacket(&obj->f8, -1);
  goto done;
use8:
  obj->s9d0 = g_unk009618f8;
  obj->f988 = AnimDuration(obj->s15b0, obj->s9d0, 0.0f, 0.0f, 1);
  obj->f9e4 |= 0x200;
  ResetAnimPacket(&obj->f8, -1);
done:
  obj->b9db = (u8)g_unk0096048c;
  obj->f68 = g_unkab056c[0];
  obj->f6c = g_unkab056c[1];
  obj->f70 = g_unkab056c[2];
  Ledge_SetPlayerAttach((Unk5e0870Obj *)obj, pos, (u16)(angle + 0x8000));
  *(u16 *)((char *)obj + 0x246) = obj->f5a;
  obj->f58 = obj->f5a;
  NewBuzzFrames(obj->pad112c->pad, 2, 0);
  PlayGruntSfx(obj);
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00961900
extern i16 g_unk00961900;
// GLOBAL: LEGOBATMAN 0x00961904
extern i16 g_unk00961904;
// GLOBAL: LEGOBATMAN 0x009615a4
extern i32 g_unk009615a4;
// GLOBAL: LEGOBATMAN 0x0095f728
extern u32 g_unk0095f728;
// GLOBAL: LEGOBATMAN 0x0095f730
extern u32 g_unk0095f730;
// GLOBAL: LEGOBATMAN 0x00960494
extern i32 g_unk00960494;
// GLOBAL: LEGOBATMAN 0x00960478
extern i32 g_unk00960478;
// GLOBAL: LEGOBATMAN 0x00aca1f0
extern u32 g_unk00aca1f0;
// GLOBAL: LEGOBATMAN 0x009623b4
extern u32 g_unk009623b4;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
void GameObjectSetCanUse(void *obj, void *user, u8 a, u8 b, f32 time);
void FUN_005cf760(void *obj, i32 a, i32 b);
i32 NuSpecialGetInstanceix(nuhspecial_s *special);
extern "C" i32 FindPlatInst(i32 instance);
i32 AnimPlaying(void *packet, i32 animation, i32 target, i32 source);
f32 AnimSpeedZ(void *model, i32 anim);
u16 GamePad_InputAngle(void *obj, void *pad);
f32 PushingTowardsAngle(u16 a, u16 b);
extern "C" f32 NuFsqrt(f32 f);
f32 NuVecXZDist(nuvec_s *a, nuvec_s *b, nuvec_s *d);
i32 NewRayCastScaleYMask(nuvec_s *position, nuvec_s *movement, f32 radius,
                         f32 scale_y, i32 scan_flags, u32 terrain_mask);
void GameCam_Blend(Unk5e0970Cam *camera, f32 duration, f32 curve, i32 mode);
void FUN_00402685(i32 a, void *obj, i32 b, i32 c, i32 d, i32 e);

#define OB(T, off) (*(T *)((u8 *)o + (off)))

// STUB: LEGOBATMAN 0x005e1490
void FUN_005e1490(void *world, u8 *o) {
  i32 state = g_unk0096048c;
  i16 anim = g_unk009618fc;
  nuvec_s boxMin, boxMax, pos, mv, tmp;
  union {
    f32 f;
    i32 i;
  } fr;
  i32 flagL;
  i32 angle;
  f32 push;
  i32 bit7;
  i32 pad;
  i32 s;
  LEDGE *led;

  if (state == -1)
    return;
  {
    u8 *a = *(u8 **)(o + 0x54);
    a = *(u8 **)(a + 0x24);
    if ((*(u32 *)(a + 0x13c) & 0x80000000) ||
        (*(u32 *)(a + 0x14c) & 0x200000)) {
      if (anim == -1 || (*(i32 **)(*(u8 **)(o + 0x50) + 0xc))[anim] == 0)
        return;
    }
  }
  if ((i8)OB(u8, 0x9db) == state && !(OB(u32, 0x1fc) & 0x80) &&
      OB(u8, 0x1420) != 6) {
    OB(u8, 0x9db) = 0xff;
    state = g_unk0096048c;
  }
  bit7 = (OB(u32, 0x1fc) >> 7) & 1;
  pad = bit7 ? OB(i8, 0x24d) : 0;
  s = (i8)OB(u8, 0x9db);
  if (s == state) {
    u8 *p = OB(u8 *, 0x112c);
    f32 disp;
    if (bit7)
      GameObjectSetCanUse(o, 0, 6, 0, 1.0f);
    led = OB(LEDGE *, 0x9bc);
    disp = *(f32 *)(p + 0x28);
    if (!led->active || !led->visible)
      goto invalid;
    if (g_unk0095f728 & *(u32 *)(p + 8)) {
      f32 t;
      FUN_005cf760(o, 0, -1);
      OB(u32, 0x1310) |= 0x8000;
      OB(f32, 0x68) = 0.0f;
      OB(f32, 0x70) = 0.0f;
      t = OB(f32, 0x950) + (f64)0.2f - OB(f32, 0x9a4);
      if (t <= 0.0f)
        return;
      OB(f32, 0x6c) = NuFsqrt(
          *(f32 *)(*(u8 **)(*(u8 **)(o + 0x54) + 0x24) + 0xb8) * -2.0 * t);
      return;
    }
    if (g_unk0095f730 & *(u32 *)(p + 8))
      goto invalid;
    if (pad & 2) {
      OB(u8, 0x9db) = 0xff;
      return;
    }
    if ((OB(u32, 0x1fc) & 0x80) && (led->b49 & 8) && OB(u8, 0x15c0) != 0) {
      if (NuSpecialExistsFn(&led->special)) {
        i32 inst = FindPlatInst(NuSpecialGetInstanceix(&led->special));
        if (inst == -1 || OB(i16, 0x24a) != inst)
          goto invalid;
      }
    }
    if (OB(u32, 0x9e4) & 0x200) {
      if (AnimPlaying(o + 8, OB(i16, 0x9d0), 1, 0)) {
        f32 t = OB(f32, 0x988) - FRAMETIME;
        OB(f32, 0x988) = t;
        if (t <= 0.0f)
          OB(u32, 0x9e4) &= ~0x200u;
        else
          disp = 0.0f;
      } else
        disp = 0.0f;
    }
    if (!(0.0f < disp)) {
      if (g_unk009615a4 == 0) {
        OB(i16, 0x9d0) = g_unk009618fc;
        return;
      }
    } else if (!(OB(u32, 0x9e4) & 0x200)) {
      u16 in = GamePad_InputAngle(o, OB(void *, 0x112c));
      angle = (u16)(OB(u16, 0x5a) + 0x4000);
      push = PushingTowardsAngle(in, (u16)angle);
      goto have_push;
    }
    if (OB(LEDGE *, 0x9bc))
      OB(u16, 0x5a) += OB(LEDGE *, 0x9bc)->turn;
    angle = OB(u16, 0x5a);
    push = 0.0f;
  have_push:
    if (!(OB(u32, 0x9e4) & 0x200)) {
      if (NuSinApprox(0x6aaa) < push) {
        if (g_unk00961904 == -1 ||
            (*(i32 **)(OB(u8 *, 0x50) + 0xc))[g_unk00961904] == 0) {
          push = 0.5f;
        } else {
          i16 a2 = g_unk00961904;
          if (OB(u32, 0x9e4) & 0x1000000)
            a2 = g_unk009618fc;
          OB(i16, 0x9d0) = a2;
          push = AnimSpeedZ(OB(void *, 0x50), a2);
          if (push == 0.0f && g_unk009615a4 == 0)
            return;
        }
      } else if (-NuSinApprox(0x6aaa) > push) {
        if (g_unk00961900 == -1 ||
            (*(i32 **)(OB(u8 *, 0x50) + 0xc))[g_unk00961900] == 0) {
          push = -0.5f;
        } else {
          i16 a2 = g_unk00961900;
          if (OB(u32, 0x9e4) & 0x800000)
            a2 = g_unk009618fc;
          OB(i16, 0x9d0) = a2;
          push = -AnimSpeedZ(OB(void *, 0x50), a2);
          if (push == 0.0f && g_unk009615a4 == 0)
            return;
        }
      } else {
        OB(i16, 0x9d0) = g_unk009618fc;
        push = 0.0f;
        if (g_unk009615a4 == 0)
          return;
      }
    } else {
      push = 0.0f;
      if (g_unk009615a4 == 0)
        return;
    }
    led = OB(LEDGE *, 0x9bc);
    NuVecRotateY(&tmp, (nuvec_s *)(o + 0x964), led->angle);
    NuVecAdd((nuvec_s *)(o + 0x958), &tmp, &led->position);
    led = OB(LEDGE *, 0x9bc);
    NuVecRotateY(&tmp, (nuvec_s *)(o + 0x970), led->angle);
    NuVecAdd((nuvec_s *)(o + 0x94c), &tmp, &led->position);
    {
      f32 r = OB(f32, 0x1dc);
      f64 d;
      f32 *c = (f32 *)(o + 0x958);
      boxMin.x = c[0] - r;
      boxMax.x = c[0] + r;
      boxMin.y = c[1] - (OB(f32, 0x188) - OB(f32, 0x17c)) * 0.5;
      boxMax.y = c[1];
      boxMin.z = c[2] - r;
      boxMax.z = c[2] + r;
      d = FRAMETIME * push;
      mv.x = NuSinApprox(angle) * d;
      mv.y = 0.0f;
      mv.z = NuSinApprox(angle + 0x4000) * d;
    }
    NuVecAdd(&tmp, (nuvec_s *)(o + 0x94c), &mv);
    NuVecAdd(&boxMin, &boxMin, &mv);
    NuVecAdd(&boxMax, &boxMax, &mv);
    pos = *(nuvec_s *)(o + 0x94c);
    led = (LEDGE *)Ledge_AttachPoint(o, world, (f32 *)&pos, (f32 *)&boxMin,
                                     (f32 *)&boxMax, &angle, (i32)&fr,
                                     (i32)&flagL, 0);
    if (!led) {
      OB(i16, 0x9d0) = g_unk009618fc;
      return;
    }
    if ((led->b49 & 1) && (!OB(Unk_GameObject1144 *, 0x1144) ||
                           !(OB(Unk_GameObject1144 *, 0x1144)->flags14 & 1))) {
      OB(u32, 0x1310) |= 0x400000;
      OB(f32, 0x68) = 0.0f;
      OB(f32, 0x6c) = 0.0f;
      OB(f32, 0x70) = 0.0f;
      OB(u8, 0x9db) = 0xff;
      FUN_00402685(0, o, 1, 0, 0, 1);
      return;
    }
    OB(LEDGE *, 0x9bc) = led;
    Ledge_SetPlayerAttach((Unk5e0870Obj *)o, &pos, (u16)(angle + 0x8000));
    OB(u32, 0x9e4) = (OB(u32, 0x9e4) & 0xfe7fffff) |
                     (((flagL != 0) << 1 | (fr.i != 0)) << 23);
    if (fr.f == 0.0f)
      return;
    fr.f = NuFabs(fr.f);
    if (NuVecXZDist((nuvec_s *)(o + 0x94c), &mv, 0) < fr.f * FRAMETIME * 0.75) {
      if (g_unk009618f4 != -1 && OB(i16, 0x9d0) == g_unk009618f4)
        return;
      if (g_unk009618f8 != -1 && OB(i16, 0x9d0) == g_unk009618f8)
        return;
      OB(i16, 0x9d0) = g_unk009618fc;
    }
    return;
  invalid:
    OB(u32, 0x1310) |= 0x400000;
    OB(f32, 0x68) = 0.0f;
    OB(f32, 0x6c) = 0.0f;
    OB(f32, 0x70) = 0.0f;
    OB(u8, 0x9db) = 0xff;
    return;
  }
  if (state == -1 || g_unk009618fc == -1 || pad != 0)
    return;
  if (0.0f < OB(f32, 0x6c) && bit7)
    return;
  if ((i8)OB(u8, 0x9db) != -1) {
    if (!(g_unk00960494 != -1 && s == g_unk00960494)) {
      if (!(g_unk0096049c != -1 && s == g_unk0096049c &&
            !(OB(f32, 0x98c) < (f64)0.1f))) {
        if (g_unk00960478 == -1 || s != g_unk00960478)
          return;
      }
    }
  }
  if (!bit7 && OB(u8, 0x1420) != 6)
    return;
  {
    f32 r = OB(f32, 0x1dc) * 3.0;
    f32 y0 = OB(f32, 0x1528) * OB(f32, 0xa8) + OB(f32, 0x60);
    boxMin.x = OB(f32, 0x5c) - r;
    boxMax.x = OB(f32, 0x5c) + r;
    boxMax.y = y0;
    boxMin.y = y0 - OB(f32, 0x1e0);
    boxMin.z = OB(f32, 0x64) - r;
    boxMax.z = OB(f32, 0x64) + r;
    pos.x = (boxMax.x + boxMin.x) * 0.5;
    pos.y = (y0 + boxMin.y) * 0.5;
    pos.z = (boxMax.z + boxMin.z) * 0.5;
  }
  if (bit7)
    g_unk00ac7468 = 1;
  led = (LEDGE *)Ledge_AttachPoint(o, world, (f32 *)&pos, (f32 *)&boxMin,
                                   (f32 *)&boxMax, &angle, (i32)&fr,
                                   (i32)&flagL, 0);
  if (!led) {
    OB(u32, 0x1310) &= 0xffbfffff;
    return;
  }
  if (OB(u32, 0x1310) & 0x400000)
    return;
  if (!(OB(u32, 0x1fc) & 0x80) && OB(i32, 0x141c) == 0) {
    i32 d = abs(RotDiff((u16)(OB(u16, 0x246) + 0x8000), (u16)angle));
    if (d > 0x2000)
      return;
  }
  if ((led->b49 & 8) && (OB(u32, 0x1fc) & 0x80)) {
    NuVecSub(&tmp, &pos, (nuvec_s *)(o + 0x190));
    if (NewRayCastScaleYMask((nuvec_s *)(o + 0x190), &tmp, 0.0f, 1.0f, 0,
                             g_unk00aca1f0 | g_unk009623b4 | 0x5f))
      return;
  }
  Ledge_AttachTo((Unk5e1230Obj *)o, (u32)led, &pos, angle);
  OB(u32, 0x9e4) =
      (OB(u32, 0x9e4) & 0xfe7fffff) | (((flagL != 0) << 1 | (fr.i != 0)) << 23);
  GameCam_Blend(GameCam, 0.4f, 0.0f, 1);
}
#undef OB

// FUNCTION: LEGOBATMAN 0x005e1e80
i32 Unk5e1e80_Calc(Unk5e1e80 *p) {
  p->o1440 = (f32)((p->f958 - p->f190) * 20.0);
  p->o1444 = (f32)((p->f95c - p->f194) * 20.0);
  p->o1448 = (f32)((p->f960 - p->f198) * 20.0);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005e1ed0
void FUN_005e1ed0(Unk5e1ed0 *p, f32 *out) {
  out[0] = p->f958;
  out[1] = p->f95c - (p->f188 - p->f17c);
  out[2] = p->f960;
}

struct Unk5e1f10Node {
  u32 f0;
  f32 f4, f8, fc;
  u32 f10;
  u32 f14;
  f32 f18;
  u32 f1c;
  f32 f20;
  u8 pad24[0x5c - 0x24];
};
struct Unk5e1f10Tbl {
  u8 pad0[0x7c];
  Unk5e1f10Node *nodes;
};
struct Unk5e1f10Mid {
  u8 pad0[8];
  Unk5e1f10Tbl *tbl;
};
struct Unk5e1f10Ai {
  u8 pad0[0x21c];
  Unk5e1f10Mid *mid;
};
struct Unk5e1f10World {
  u8 pad0[0x2bf8];
  Unk5e1f10Ai *ai;
  u8 pad2bfc[0x4784 - 0x2bfc];
  struct Unk5e2220Table *tbl4784;
};
struct Unk5e1f10Link {
  u8 pad0[0x10];
  u8 a10;
  u8 a11;
  u16 angle12;
};
struct Unk5e2220Entry {
  i32 id;
  i32 f4;
  i32 f8;
  u8 b0c;
  u8 b0d;
  u8 b0e;
  u8 pad0f;
};
struct Unk5e2220Table;
struct Unk5e22c0;
typedef i32 (*Unk5e2220Cb)(Unk5e2220Entry *, Unk5e22c0 *, i32, u8, u8);
Unk5e2220Entry *FUN_005e2220(Unk5e2220Table *t, Unk5e22c0 *p, i32 id, u8 a,
                             u8 b, Unk5e2220Cb cb);
Unk5e2220Entry *FUN_005e2180(Unk5e2220Table *t, i32 id, u8 b, i32 c, u8 d);
i32 Ledge_AttachPoint(void *a, void *b, f32 *pos, f32 *dir, f32 *c, i32 *out,
                      i32 d, i32 e, i32 f);
// GLOBAL: LEGOBATMAN 0x00851018
extern const f64 g_unk00851018;
// GLOBAL: LEGOBATMAN 0x008515ec
extern const f32 g_unk008515ec;
// GLOBAL: LEGOBATMAN 0x00851344
extern const f32 g_unk00851344;
// GLOBAL: LEGOBATMAN 0x00961664
extern u8 g_unk00961664;

// FUNCTION: LEGOBATMAN 0x005e1f10
void FUN_005e1f10(Unk5e1f10World *world, Unk5e1f10Link *link, i32 id, i32 a,
                  i32 b, i32 mode) {
  f32 pos[3], dir[3], c[3];
  i32 angle;
  Unk5e1f10Node *nodes, *n1, *n0;
  Unk5e2220Entry *e;
  if (link != 0) {
    nodes = world->ai->mid->tbl->nodes;
    n0 = &nodes[link->a10];
    n1 = &nodes[link->a11];
    pos[0] = (n1->f4 + n0->f4) * g_unk00851018;
    pos[1] = (n1->f8 + n0->f8) * g_unk00851018;
    pos[2] = (n1->fc + n0->fc) * g_unk00851018;
    dir[0] = g_unk008515ec;
    dir[1] = (n1->f18 + n0->f18) * g_unk00851018;
    dir[2] = g_unk008515ec;
    c[0] = g_unk00851344;
    c[1] = (n1->f20 + n0->f20) * g_unk00851018;
    c[2] = g_unk00851344;
    if (mode < 0 || mode > 1) {
      mode = 0;
      i32 hit;
      if (a != 0)
        hit = Ledge_AttachPoint(0, world, pos, dir, c, &angle, 0, 0, a);
      else if (b != 0)
        hit = Ledge_AttachPoint(0, world, pos, dir, c, &angle, 0, 0, b);
      else
        hit = Ledge_AttachPoint(0, world, pos, dir, c, &angle, 0, 0, 0);
      if (hit != 0 && RotDiff(link->angle12, (u16)angle) < 0)
        mode = 1;
    }
    e = FUN_005e2220(world->tbl4784, 0, (i32)link, id, g_unk00961664, 0);
    if (e != 0 || (e = FUN_005e2180(world->tbl4784, (i32)link, id, a,
                                    g_unk00961664)) != 0) {
      e->b0e = (u8)mode;
      e->f4 = a;
      e->f8 = b;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005e20b0
void Unk_005e20b0(void) {}
