#include "../../nu2api/nu3d/nu3d_types.h"
#include "../../nu2api/nu3d/nuspecial.h"
#include "../../nu2api/nucore/common.h"
#include "../../nu2api/nucore/numem.h"
#include "../../nu2api/nucore/nustring.h"
#include "../../nu2api/nufile/nufpar.h"
#include "../../nu2api/numath/nuinline_fn_unk.h"
#include "../../nu2api/numath/nuinline_unk.h"
#include "../../nu2api/numath/numath_types.h"
#include "../../nu2api/numath/numtx.h"
#include "../../nu2api/numath/numtx_api.h"
#include "../../nu2api/numath/numtx_inline_unk.h"
#include "../../nu2api/numath/nutrig_unk.h"
#include "../../nu2api/numath/nuvec4.h"
#include "../emptystring_unk.h"
#include "../memorymanager_unk.h"
#include "cutload_unk.h"
#include "cutlocator_unk.h"
#include "cutscene_types.h"
#include <float.h>
#include <stddef.h>
#include <string.h>

typedef void (*GCutsceneCallback)(void *);
typedef union DWA_CURVE_CELL { // size 0x4
  f32 constant;
  void *encoded;
} DWA_CURVE_CELL;
typedef union DWA_FRAME_HEADER {
  f32 duration;
  i32 magic;
} DWA_FRAME_HEADER;
typedef union DWA_NODE_COUNT {
  i16 legacy;
  u16 modern;
} DWA_NODE_COUNT;
typedef struct NUANIMDATA2 { // size 0x14
  DWA_FRAME_HEADER header;   // 0x00
  DWA_NODE_COUNT node_count; // 0x04
  i16 curve_count;           // 0x06
  i16 chunk_count;           // 0x08
  u16 modern_frame_count;    // 0x0a
  DWA_CURVE_CELL *curves;    // 0x0c
  i8 *curve_types;           // 0x10
} NUANIMDATA2;
typedef struct NUANIMDATA2_SKELETAL { // size 0x18
  NUANIMDATA2 prefix;                 // 0x00
  i8 *node_flags;                     // 0x14
} NUANIMDATA2_SKELETAL;
typedef struct ANI3_HEADER { // size 0x3c
  i32 magic;                 // 0x00
  u16 node_count;            // 0x04
  u16 key_count;             // 0x06
  u16 key_stride;            // 0x08
  u16 frame_count;           // 0x0a
  u16 curve_count;           // 0x0c
  u16 first_frame;           // 0x0e
  u8 end_frame;              // 0x10
  u8 constant_index;         // 0x11
  u8 fixed_up;               // 0x12
  u8 format_flags;           // 0x13
  u16 next_block;            // 0x14
  u16 declared_end_frame;    // 0x16
  u8 pad_18[4];              // 0x18
  f32 minimum;               // 0x1c
  f32 scale;                 // 0x20
  ANI3_SCALEMIN *scale_min;  // 0x24
  i16 *constants;            // 0x28
  u16 *curve_types;          // 0x2c
  u8 *keys;                  // 0x30
  u8 *node_flags;            // 0x34
  void *extra_data;          // 0x38
} ANI3_HEADER;
struct nugscn_s;
typedef struct nugscn_s NUGSCN;
typedef struct cut_script_node_s CUT_SCRIPT_NODE;
typedef struct cut_script_s CUT_SCRIPT;
typedef struct cut_trigger_set_s CUT_TRIGGER_SET;
struct cut_script_node_s { // size 0x18
  CUT_SCRIPT_NODE *next;   // 0x00
  i32 type;                // 0x04

  union { // size 0x4
    char *name;
    i32 param;
    u8 bytes[4];
  } a; // 0x08

  union { // size 0x4
    char *name;
    i32 value;
    CUT_SCRIPT_NODE *block;
  } b; // 0x0c

  CUT_SCRIPT_NODE *c; // 0x10
  CUT_SCRIPT_NODE *d; // 0x14
};
struct cut_script_s {     // size 0xc
  CUT_SCRIPT *next;       // 0x0
  char *name;             // 0x4
  CUT_SCRIPT_NODE *nodes; // 0x8
};
typedef struct cut_trigger_shape_s { // size 0x8
  i32 type;                          // 0x0
  void *data;                        // 0x4
} CUT_TRIGGER_SHAPE;
typedef struct cut_trigger_entry_s { // size 0x34
  char *name;                        // 0x00
  i32 kind;                          // 0x04
  i16 threshold;                     // 0x08
  u8 initial_state;                  // 0x0a
  u8 unknown_0b;                     // 0x0b
  u8 flags;                          // 0x0c
  u8 unknown_0d[3];                  // 0x0d
  f32 radius;                        // 0x10
  NUVEC min;                         // 0x14
  NUVEC max;                         // 0x20
  i16 shape_count;                   // 0x2c
  i16 scene_instance;                // 0x2e
  CUT_TRIGGER_SHAPE *shapes;         // 0x30
} CUT_TRIGGER_ENTRY;
typedef struct cut_trigger_file_s {
  i32 version;
  i32 delta;
  i32 count;
  CUT_TRIGGER_ENTRY *entries;
} CUT_TRIGGER_FILE;
typedef struct cut_trigger_state_s { // size 0x4
  i16 count;                         // 0x0
  u8 state;                          // 0x2
  u8 pulled;                         // 0x3
} CUT_TRIGGER_STATE;
struct cut_trigger_set_s {   // size 0x3c
  CUT_TRIGGER_SET *next;     // 0x00
  CUT_TRIGGER_SET *prev;     // 0x04
  CUT_TRIGGER_FILE *file;    // 0x08
  CUT_TRIGGER_STATE *states; // 0x0c
  NUGSCN *scene;             // 0x10
  CUT_SCRIPT *scripts;       // 0x14
  i8 params[32];             // 0x18
  u32 flags;                 // 0x38
};
/* A cut scene the defragmenter tracks (instNuGCutSceneAddCleanUpItem). */
typedef struct cut_cleanup_entry_s { // size 0x10
  void *handle;                      // 0x0
  CUT_SCENE_LOAD *scene;             // 0x4
  f32 accumulated_duration;          // 0x8
  u8 flags;                          // 0xc
  u8 unknown_0d[3];                  // 0xd
} CUT_CLEANUP_ENTRY;
struct LkHier {
  char pad0[0xc];
  i32 *materials;
  char pad1[0x178 - 0x10];
  i32 joint_override_map_count;
  u8 *joint_override_map;
};
struct CsAppCommand {
  char *name;
  void (*fn)(char *);
};

i32 g_unk0099f174 = 2;
i32 g_unk0099f178 = 1;
i32 g_unk0099f17c = 1;
i32 g_unk0099f180 = 1;
i32 g_unk0099f184 = 1;
extern char CutLocatorSfxFilter[4];
extern char CutLocatorFilter[4];
extern char CutLocatorScaleFilter[4];
__declspec(align(16)) numtx_s cutscenecammtx = {0};
INSTNUGCUTSCENE *g_unk00ad74d0 = 0;
static CUT_TRIGGER_SET *g_unk00ad74d4 = 0;
INSTNUGCUTSCENE *(*g_Defrag_ad74f8)(void *, CUT_SCENE_LOAD *, VARIPTR *) = 0;
i32 UpdateLocatorVfxFn = 0;
CUT_CLEANUP_ENTRY *g_Defrag_ad7500 = 0;
i32 (*TriggerLocatorVfxFn)(i32, NUMTX *) = 0;
void *g_Defrag_ad7508 = 0;
i32 ReleaseLocatorVfxFn = 0;
nuvec_s cutscenecam_focusloc = {0};
static CUT_TRIGGER_SET *g_unk00ad751c = 0;
i32 (*LookupLocatorVfxFn)(char *) = 0;
void *g_Defrag_ad7524 = 0;
void *g_Defrag_ad7528 = 0;
void *g_Defrag_ad752c = 0;
INSTNUGCUTSCENE *(*g_Defrag_ad7530)(void *) = 0;
static instnugcutscene_s *g_listB_ad7534 = 0;
CUT_CLEANUP_ENTRY *g_Defrag_ad7538 = 0;
void (*g_Defrag_ad753c)(void *) = 0;
i32 g_cutAnyFlagged_ad7540 = 0;
i32 CutSceneLookupAllDebrisPages = 0;
static i32 g_cutCounter_ad754c = 0;
u8 set_cutscenecammtx = 0;
u8 CutSceneCameraCTRL = 0;
u8 cutscenecam_usefocusloc = 0;
i32 cutscenecamchange = 0;
f32 cutscenecam_focalLength = 0.0f;
f32 cutscenecam_focusDistance = 0.0f;
f32 cutscenecam_fstop = 0.0f;
i32 g_cut_ad756c = 0;
i32 g_cut_ad7570 = 0;
i32 g_cut_ad7574 = 0;
volatile INSTNUGCUTSCENE *g_cutSceneLoadingInstance = 0;
i32 g_cut_ad757c = 0;
i32 g_unk00ad7580 = 0;
MemoryManager *g_unk00ad7584 = 0;
LkHier *(*NuCutSceneGetHGObj)(instnugcutscene_s *, i32) = 0;
i32 NuCutSceneCharacterRelease = 0;
GCutsceneCallback g_cutsceneCallback_ad7598 = {0};
GCutsceneCallback g_cutsceneCallback_ad759c = {0};
GCutsceneCallback g_cutsceneCallback_ad75a0 = {0};
GCutsceneCallback g_cutsceneCallback_ad75a4 = {0};
GCutsceneCallback g_cutsceneCallback_ad75a8 = {0};
i32 NuCutSceneCharacterDestroyData = 0;
i32 g_unk00ad75b0 = 0;
GCutsceneCallback g_cutsceneCallback_ad75b4 = {0};
u16 (*NuCutSceneRequestSFX)(char *) = 0;
void (*NuCutSceneSFXUpdate)(CUT_LOAD_LOCATOR_SYSTEM *system,
                            CUT_LOAD_LOCATOR_INSTANCE *instance,
                            CUT_LOAD_LOCATOR *locator, f32 frame, NUMTX *parent,
                            i32 paused) = 0;
i32 g_unk00ad75c0 = 0;
CUT_LOCATOR_FUNCTION_ENTRY *CutSceneLocatorFunctions = 0;
i32 g_unk00ad75cc = 0;
f32 CutSceneDebrisAxisSize = 0;
i32 CutSceneDebrisProcessMode = 0;
i32 g_Defrag_ad75d8 = 0;
CsAppCommand *g_unk00ad75dc = 0;
__declspec(align(16)) numtx_s g_unk00ad75f0 = {0};
extern "C" extern "C" int num_extensions = 0;

instnugcutscene_s *active_cutscene_instances = 0;

// Stripped debug prints.
static void Unk_006c8d20(...) {}
void Unk_006c8d30(...) {}
static void Unk_006c8d40(...) {}
static void Unk_006c8d50(...) {}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuFabs(f32 f);
static f32 NuFdiv(f32 a, f32 b);
static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);
static void Nu3dIncludesMtxFlipZ(numtx_s *matrix) {
  matrix->m02 = -matrix->m02;
  matrix->m12 = -matrix->m12;
  matrix->m20 = -matrix->m20;
  matrix->m21 = -matrix->m21;
  matrix->m23 = -matrix->m23;
  matrix->m32 = -matrix->m32;
}

static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static void NuMtxCopyInline(f32 *dst, f32 *src);

i32 g_unk0099f18c = 100;
i32 g_unk0099f190 = 30;
i32 g_unk0099f194 = -1;
char CutLocatorSfxFilter[4] = {3, -1};
char CutLocatorFilter[4] = {6, 7, -1};
char CutLocatorScaleFilter[4] = {6, 7, 8, -1};
struct CsVariptr {
  u32 addr;
};
static instnugcutscene_s *g_listA_ad74d0 = 0;
struct cut_locator_function_entry_s;
extern cut_locator_function_entry_s *CutSceneLocatorFunctions;
extern numtx_s g_unk00ad75f0;

extern MemoryManager *g_unk00ad7584;

extern i32 (*LookupLocatorVfxFn)(char *);
extern i32 (*TriggerLocatorVfxFn)(i32, NUMTX *);
extern i32 ReleaseLocatorVfxFn;
extern i32 UpdateLocatorVfxFn;

extern i32 g_cutAnyFlagged_ad7540;

struct instnugcutscene_s;
extern instnugcutscene_s *active_cutscene_instances;

struct CsUserView {
  u32 pad0;
  i32 f4;
  i32 f8;
};

f32 DistSqrToUnk716a80(nuvec_s *a);
i32 NuCameraClipTestExtents(nuvec_s *b, nuvec_s *min, numtx_s *mtx, f32 r,
                            i32 z);

struct HoldScene {
  char pad0[8];
  f32 duration;
  char pad1[0x20];
  char *filename;
};
struct HoldInst {
  char pad0[0x58];
  HoldScene *scene;
  char pad1[0x34];
  f32 current_frame;
  void Hold();
};
extern volatile instnugcutscene_s *g_cutSceneLoadingInstance;

struct Unk006c9ca0Out {
  u32 w0;
  u32 data;
  u32 w8;
  u32 wc;
};

static void MtxCopy_006c8f30(f32 *dst, f32 *src) {
  dst[0] = src[0];
  dst[1] = src[1];
  dst[2] = src[2];
  dst[3] = src[3];
  dst[4] = src[4];
  dst[5] = src[5];
  dst[6] = src[6];
  dst[7] = src[7];
  dst[8] = src[8];
  dst[9] = src[9];
  dst[10] = src[10];
  dst[11] = src[11];
  dst[12] = src[12];
  dst[13] = src[13];
  dst[14] = src[14];
  dst[15] = src[15];
}

static void NuPrim2DAddCLR(u32 c);

static void NuPrimPushCoordSystemInline(i32 cs);

static void NuPrimPopCoordSystemInline(void);

static void Unk_006c9030(...) {}

void Unk_006c9040(void) { g_listA_ad74d0 = 0; }

void Unk_006c9050(i32 v) {
  g_listA_ad74d0 = 0;
  g_listB_ad7534 = 0;
  CutSceneLocatorFunctions = (cut_locator_function_entry_s *)v;
  NuMtxSetIdentity(&g_unk00ad75f0);
}

void NuGCutSceneSysInitMemoryManager(MemoryManager *memory) {
  g_unk00ad7584 = memory;
}

void Unk_006c9090(i32 a, i32 b, i32 c, i32 d) {
  (*(i32 *)&LookupLocatorVfxFn) = a;
  (*(i32 *)&TriggerLocatorVfxFn) = b;
  ReleaseLocatorVfxFn = c;
  UpdateLocatorVfxFn = d;
}

i32 Unk_006c90c0(void) { return g_cutAnyFlagged_ad7540; }

i32 AnyNodeFlagged(void) {
  for (instnugcutscene_s *n = (instnugcutscene_s *)active_cutscene_instances;
       n != 0; n = n->next) {
    u32 f = n->flags_88;
    if ((f & 2) && !(f & 4) && !(f & 0x1000) && (f & 0x400)) {
      return 1;
    }
  }
  return 0;
}

void instNuGCutSceneResetCamLock(instnugcutscene_s *cs) {
  if (cs != NULL && cs->camera_instance != NULL &&
      cs->camera_instance->camera_index >= 0) {
    CutSceneCameraCTRL = 0;
  }
}
void CutSceneRemapFocus(CUT_SCENE_LOAD *scene, VARIPTR *buffer) {
  CUT_LOAD_LOCATOR *locator;
  i32 i;
  if ((scene->version & 0xff) < 5 || scene->camera_system == NULL ||
      scene->camera_system->focus_state_animation == NULL ||
      scene->locator_system == NULL) {
    return;
  }
  locator = scene->locator_system->locators;
  buffer->addr = (buffer->addr + 1) & ~1;
  scene->focus_indices = (u16 *)buffer->addr;
  for (i = 0; i < scene->locator_system->count; ++i, ++locator) {
    if ((scene->locator_system->types[locator->type_index].flags & 8) != 0) {
      u16 *index = (u16 *)buffer->addr;
      buffer->addr += 2;
      *index = (u16)i;
    }
  }
}

void ListMoveAllToFront(void) {
  while (g_listA_ad74d0 != NULL) {
    instnugcutscene_s *set = g_listA_ad74d0;
    g_listA_ad74d0 = set->next;
    set->next = g_listB_ad7534;
    if (g_listB_ad7534 != NULL) {
      g_listB_ad7534->previous = set;
    }
    set->previous = NULL;
    g_listB_ad7534 = set;
  }
}

void Unk_006c91f0(void) { g_listB_ad7534 = 0; }

void Unk_006c9200(f32 *src) { NuMtxCopyInline((f32 *)&g_unk00ad75f0, src); }

i32 instNuGCutSceneIsFinished(void *cutscene) {
  i32 flags = *(i32 *)((char *)cutscene + 0x88);
  i32 bit = (flags << 19) >> 31;
  return bit;
}

f32 instNuGCutSceneTimeLeft(instnugcutscene_s *instance) {
  cut_scene_load_s *scene;
  f32 frames_left;
  f32 time_left = 0.0f;

  if (instance != NULL && instance->scene != NULL) {
    scene = instance->scene;
    if (scene->version >= 10) {
      frames_left = scene->total_stream_frames - instance->current_frame;
    } else {
      if (scene->version >= 2 && (scene->flags & 1) != 0 &&
          scene->last_stream != 0) {
        return FLT_MAX;
      }
      frames_left = scene->duration - 1.0 - instance->current_frame;
    }
    if (frames_left > time_left) {
      if (instance->rate == 0.0f) {
        return FLT_MAX;
      }
      return NuFdiv(frames_left, instance->rate);
    }
  }
  return time_left;
}

f32 instCutSceneTimeElapsed(instnugcutscene_s *instance) {
  if (instance == 0 || instance->scene == 0) {
    return 0.0f;
  }
  if (instance->rate == 0.0f) {
    return 0.0f;
  }
  return NuFdiv(instance->accumulated_duration + instance->current_frame - 1.0,
                instance->rate);
}

f32 instNuGCutSceneTotalTime(instnugcutscene_s *instance) {
  if (instance == 0 || instance->scene == 0 || instance->scene->version < 10 ||
      instance->rate == 0.0f) {
    return 0.0f;
  }
  return NuFdiv((f32)instance->saved_scene->total_stream_frames,
                instance->rate);
}

void FUN_006c9370(i32 a, i32 b) {
  g_unk0099f18c = a;
  g_unk0099f190 = b;
}

void instNuGCutScenePause(instnugcutscene_s *cutscene_, i32 pause) {
  instnugcutscene_s *cutscene = cutscene_;
  cutscene->paused = pause;
}

void instNuGCutSceneEndButNotSystems(instnugcutscene_s *cs) {
  cs->current_frame = cs->scene->duration;
  cs->render_frame = cs->scene->duration;
  cs->flags_8c &= ~0x40;
  cs->flags_88 = (cs->flags_88 & ~2) | 0x1000;
  if (cs->camera_instance && cs->camera_instance->camera_index >= 0)
    CutSceneCameraCTRL = 0;
}

void instNuGCutSceneResume(instnugcutscene_s *cs) { cs->flags_88 &= ~0x800; }

void instNuGCutSceneSuspend(instnugcutscene_s *cs) { cs->flags_88 |= 0x800; }

void instNuGCutSceneSetRepeatCount(instnugcutscene_s *cs, i32 count) {
  if (count > 0x1f) {
    count = 0x1f;
  }
  cs->repeat_count = count;
}

void FUN_006c9450(instnugcutscene_s *cs, i32 on) {
  cs->flags_8c = (cs->flags_8c & ~0x40) | ((on & 1) << 6);
  cs->flags_88 = (cs->flags_88 & ~0x20) | ((on & 1) << 5);
}

void instNuGCutSceneSetChained(instnugcutscene_s *cs, void *chained) {
  cs->chained_instance = (instnugcutscene_s *)chained;
}

void instNuGCutSceneSetEndCallback(instnugcutscene_s *cs, void *callback) {
  cs->end_callback = (void (*)(instnugcutscene_s *))callback;
}

void instNuGCutSceneAllocCameraTargets(instnugcutscene_s *instance, i32 count,
                                       CsVariptr *buffer) {
  cut_load_camera_instance_s *camera = instance->camera_instance;
  if (camera != 0 && count != 0) {
    camera->target_capacity = count;
    buffer->addr = (buffer->addr + 15) & ~15;
    camera->targets = (cut_load_camera_target_s *)buffer->addr;
    buffer->addr += count * sizeof(cut_load_camera_target_s);
    memset(camera->targets, 0, count * sizeof(cut_load_camera_target_s));
  }
}

void Unk_006c94f0(void) {}
// Case-insensitive string compare (lives in the nucore/nustring.cpp).
extern int NuStrICmp(const char *a, const char *b);

instnugcutscene_s *instNuGCutSceneFindActive(char *name) {
  instnugcutscene_s *instance;
  for (instance = (instnugcutscene_s *)active_cutscene_instances;
       instance != NULL; instance = instance->next) {
    if (NuStrICmp(name, instance->name) == 0) {
      return instance;
    }
  }
  Unk_006c8d40(name);
  return NULL;
}

i32 Unk_006c9540(CsUserView *a, CsUserView *b) {
  return a != NULL && b != NULL && a->f8 == b->f8 && a->f4 == b->f4;
}

instnugcutscene_s *FUN_006c9570(CsUserView *key) {
  for (instnugcutscene_s *node = (instnugcutscene_s *)active_cutscene_instances;
       node != NULL; node = node->next) {
    if (node->scene != NULL && node->scene->rigid_system != NULL) {
      for (i32 i = 0; i < node->scene->rigid_system->count; i++) {
        CsUserView *entry = (CsUserView *)&node->rigid_instance->rigids[i];
        if (Unk_006c9540(entry, key)) {
          return node;
        }
      }
    }
  }
  return NULL;
}

i32 instNuGCutSceneAddCamTgt(instnugcutscene_s *owner, void *target,
                             f32 start_frame, f32 duration, i8 target_index) {
  cut_load_camera_instance_s *camera = owner->camera_instance;
  cut_load_camera_target_s *entry;
  if (camera == NULL || camera->target_count >= camera->target_capacity) {
    return 0;
  }
  entry = &camera->targets[camera->target_count++];
  entry->target = (NUVEC *)target;
  entry->start_frame = start_frame;
  entry->duration = duration;
  entry->target_index = target_index;
  return 1;
}

static void instNuGCutSceneClipTest(instnugcutscene_s *instance) {
  cut_scene_load_s *scene = instance->scene;
  instance->flags_88 |= 0x400;
  if (scene->bounds == NULL) {
    return;
  }
  if ((instance->flags_88 & 0x200) != 0) {
    f32 distance = DistSqrToUnk716a80(&instance->center);
    if (distance > instance->radius_squared) {
      instance->flags_88 &= ~0x400;
      return;
    }
  }
  if ((instance->flags_88 & 0x100) != 0) {
    if ((instance->flags_88 & 0x80) != 0) {
      if (NuCameraClipTestExtents(&scene->bounds->min, &scene->bounds->max,
                                  &instance->matrix, 0.0f, 0) == 0) {
        instance->flags_88 &= ~0x400;
      }
    } else if (NuCameraClipTestExtents(&scene->bounds->min, &scene->bounds->max,
                                       (numtx_s *)&numtx_identity.m00, 0.0f,
                                       0) == 0) {
      instance->flags_88 &= ~0x400;
    }
  }
}

void CutSceneSwapStreamAsset(instnugcutscene_s *instance) {
  cut_scene_load_s *saved = instance->saved_scene;
  cut_scene_load_s *scene =
      (cut_scene_load_s *)
          instance->stream_buffers[instance->active_stream_buffer & 1];
  cut_load_locator_system_s *locators;
  cut_load_locator_system_s *saved_locators;
  cut_load_rigid_system_s *rigids;
  cut_load_rigid_system_s *saved_rigids;
  cut_load_character_system_s *characters;
  cut_load_character_system_s *saved_characters;
  cut_load_trigger_system_s *triggers;
  i32 i;
  instance->scene = scene;
  scene->filename = saved->filename;
  scene->stream_buffer_0 = saved->stream_buffer_0;
  scene->stream_buffer_1 = saved->stream_buffer_1;
  scene->flags = (scene->flags & ~2U) | (saved->flags & 2);
  saved_locators = saved->locator_system;
  locators = scene->locator_system;
  if (locators != NULL) {
    for (i32 locator = 0; locator < locators->count; ++locator) {
      NUANIMDATA2_SKELETAL *animation = locators->locators[locator].animation;
      locators->locators[locator] = saved_locators->locators[locator];
      locators->locators[locator].animation = animation;
    }
    locators->types = saved_locators->types;
  }
  saved_rigids = saved->rigid_system;
  rigids = scene->rigid_system;
  if (rigids != NULL && rigids->rigids != NULL) {
    for (i = 0; i < rigids->count; ++i) {
      NUANIMDATA2_SKELETAL *animation = rigids->rigids[i].animation;
      STATE_ANIM *state_animation = rigids->rigids[i].state_animation;
      rigids->rigids[i] = saved_rigids->rigids[i];
      rigids->rigids[i].animation = animation;
      rigids->rigids[i].state_animation = state_animation;
      if (rigids->rigids[i].locator.pointer != NULL &&
          rigids->rigids[i].uses_locator != 0 &&
          rigids->rigids[i].locator_index != 0xff) {
        rigids->rigids[i].locator.pointer =
            &scene->locator_system->locators[rigids->rigids[i].locator_index];
      }
    }
  }
  saved_characters = saved->character_system;
  characters = scene->character_system;
  if (characters != NULL) {
    for (i = 0; i < characters->count; ++i) {
      NUANIMDATA2_SKELETAL *animation = characters->characters[i].animation;
      ANI3_HEADER *face = characters->characters[i].face_animation;
      NUANIMDATA2 *extra = characters->characters[i].extra_animation;
      void *locator = characters->characters[i].locator.pointer;
      characters->characters[i] = saved_characters->characters[i];
      characters->characters[i].animation = animation;
      characters->characters[i].face_animation = face;
      characters->characters[i].extra_animation = extra;
      if (locator != NULL && characters->characters[i].locator_count != 0 &&
          characters->characters[i].locator_index != 0xff) {
        characters->characters[i].locator.pointer =
            &scene->locator_system
                 ->locators[characters->characters[i].locator_index];
      }
    }
  }
  triggers = scene->trigger_system;
  if (triggers != NULL) {
    cut_load_trigger_event_s *from = saved->trigger_system->events;
    cut_load_trigger_event_s *to = triggers->events;
    for (i = 0; i < triggers->count; ++i) {
      STATE_ANIM *animation = to[i].state_animation;
      to[i] = from[i];
      to[i].state_animation = animation;
    }
  }
}

// from saga-pc nu2api/cutscene_include.cpp
void copyAnims(CUT_SCENE_LOAD *target, CUT_SCENE_LOAD *source) {
  i32 i;
  CUT_LOAD_CAMERA_SYSTEM *source_camera = source->camera_system;
  CUT_LOAD_CAMERA_SYSTEM *target_camera = target->camera_system;
  CUT_LOAD_LOCATOR_SYSTEM *source_locators;
  CUT_LOAD_LOCATOR_SYSTEM *target_locators;
  CUT_LOAD_RIGID_SYSTEM *source_rigids;
  CUT_LOAD_RIGID_SYSTEM *target_rigids;
  CUT_LOAD_CHARACTER_SYSTEM *source_characters;
  CUT_LOAD_CHARACTER_SYSTEM *target_characters;
  CUT_LOAD_TRIGGER_SYSTEM *source_triggers;
  CUT_LOAD_TRIGGER_SYSTEM *target_triggers;

  if ((target->version & 0xff) >= 5) {
    target_camera->focus_animation = source_camera->focus_animation;
    target_camera->focus_state_animation = source_camera->focus_state_animation;
  }
  if (source_camera->animation != NULL) {
    target_camera->animation = source_camera->animation;
  }
  target_camera->state_animation = source_camera->state_animation;
  source_locators = source->locator_system;
  if (source_locators != NULL) {
    target_locators = target->locator_system;
    if (source_locators->locators != NULL) {
      for (i = 0; i < source_locators->count; ++i) {
        CUT_LOAD_LOCATOR *from = &source_locators->locators[i];
        if (from->animation != NULL) {
          target_locators->locators[i].animation = from->animation;
        }
      }
    }
  }
  source_rigids = source->rigid_system;
  if (source_rigids != NULL) {
    target_rigids = target->rigid_system;
    if (source_rigids->rigids != NULL) {
      for (i = 0; i < source_rigids->count; ++i) {
        CUT_LOAD_RIGID *from = &source_rigids->rigids[i];
        CUT_LOAD_RIGID *to = &target_rigids->rigids[i];
        if (from->animation != NULL) {
          to->animation = from->animation;
        }
        to->state_animation = from->state_animation;
      }
    }
  }
  source_characters = source->character_system;
  if (source_characters != NULL) {
    target_characters = target->character_system;
    if (source_characters->characters != NULL) {
      for (i = 0; i < source_characters->count; ++i) {
        CUT_LOAD_CHARACTER *from = &source_characters->characters[i];
        CUT_LOAD_CHARACTER *to = &target_characters->characters[i];
        if (from->animation != NULL) {
          to->animation = from->animation;
        }
        if (from->face_animation != NULL) {
          to->face_animation = from->face_animation;
        }
        if (from->extra_animation != NULL) {
          to->extra_animation = from->extra_animation;
        }
      }
    }
  }
  source_triggers = source->trigger_system;
  if (source_triggers != NULL) {
    target_triggers = target->trigger_system;
    if (source_triggers->events != NULL) {
      for (i = 0; i < source_triggers->count; ++i) {
        target_triggers->events[i].state_animation =
            source_triggers->events[i].state_animation;
      }
    }
  }
  target->duration = source->duration;
}

i32 Unk_006c9a50(void) { return 1; }

i32 instNuGCutScenePreload(i32 inst) {
  if ((*(int *)&g_cutSceneLoadingInstance) != 0) {
    return 0;
  }
  (*(int *)&g_cutSceneLoadingInstance) = inst;
  return 1;
}

i32 instNuGCutSceneSwapBuffers(void *cutscene, i32 arg) {
  instnugcutscene_s *o = (instnugcutscene_s *)cutscene;
  if ((o->flags_8c & 0x80) != 0 && arg == 0) {
    Unk_006c8d50((char *)o->scene->filename);
    return 0;
  }
  if (o->pending_stream.addr != 0) {
    Unk_006c8d50((char *)o->scene->filename);
    return 0;
  }
  if ((o->flags_88 & 0x10000000) != 0) {
    o->flags_88 &= ~0x10000000;
    o->pending_stream.void_ptr = o->stream_buffer_1;
  } else {
    o->flags_88 |= 0x10000000;
    o->pending_stream.void_ptr = o->stream_buffer_0;
  }
  Unk_006c8d50((char *)o->scene->filename);
  return 1;
}

void Unk_006c9b10(i32 v) { g_unk0099f194 = v; }

void HoldInst::Hold() {
  current_frame = scene->duration - 1.0f;
  Unk_006c8d40(scene->filename);
}

i32 instNuGCutSceneCharGetStartMtx(instnugcutscene_s *owner, char *name,
                                   numtx_s *out) {
  CUT_LOAD_CHARACTER_SYSTEM *system =
      ((CUT_SCENE_LOAD *)owner->scene)->character_system;
  i32 i;
  for (i = 0; i < system->count; ++i) {
    CUT_LOAD_CHARACTER *character = &system->characters[i];
    if (NuStrICmp(name, character->name) == 0) {
      *out = character->matrix;
      return 1;
    }
  }
  return 0;
}
// gameapi/cutscene/gcutscn.cpp: certain range 0x006c9ca0..0x006ceef0.

typedef void (*GCutsceneItemCallback)(int index, instnugcutscene_s *cs, float t,
                                      void *user);

extern GCutsceneItemCallback g_cutsceneCallback_ad7590;

extern unsigned char g_unk_029f400c;
extern unsigned char g_unk_029f400d;

// Sequence header: items pointer, then a 16-bit count.

// Named table entries, stride 0x34: name pointer first, a byte at +0xa.
struct Unk006ce710Item {
  const char *name;
  unsigned char pad[6];
  unsigned char value_a;
  unsigned char pad2[0x34 - 0xb];
};

struct Unk006ce710Table {
  unsigned char pad[8];
  int count;
  Unk006ce710Item *items;
};

// Per-item 4-byte state, flags in bytes 2 and 3.
struct Unk006ce710Entry {
  unsigned char pad[2];
  unsigned char flags2;
  unsigned char flags3;
};

struct Unk006ce710 {
  unsigned char pad[8];
  Unk006ce710Table *table;
  Unk006ce710Entry *entries;
};

// Element of the +0x64 array in Unk006ca3c0, stride 0x20.
struct Unk006ca3c0Entry {
  unsigned char pad[0x10];
  int id;
  unsigned char pad2[0x20 - 0x14];
};

struct Unk006ca3c0 {
  unsigned char pad[0x60];
  int entryCount;
  Unk006ca3c0Entry *entries;
};

struct Unk006ca380Item {
  unsigned char pad[0x9a];
  unsigned char type;
};

struct Unk006ca380 {
  unsigned char pad[0xc];
  Unk006ca380Item **items;
  int itemCount;
};
f32 NuAnimCurve2CalcValEx(DWA_CURVE_CELL *, NUANIM_TIME2 *, u32);
void NuAnimData2CalcTime(NUANIMDATA2 *, f32, NUANIM_TIME2 *);
struct NUHGOBJ_EVAL;
typedef struct NUHGOBJ_EVAL NUHGOBJ_EVAL;
struct cut_load_character_animation_s;
struct cut_load_locator_instance_system_s;

struct ANI3_HEADER;
struct CUT_LOOKAT_STATE;
struct cut_load_locator_instance_s;
struct numtl_s;

typedef struct CUT_LOCATOR_ANIMATION { // size 0x54
  NUMTX base_matrix;                   // 0x00
  NUVEC pivot;                         // 0x40
  f32 locator_scale;                   // 0x4c
  struct ANI3_HEADER *animation;       // 0x50
} CUT_LOCATOR_ANIMATION;

typedef struct CUT_CHARACTER_ANIMATION { // size 0x64
  NUMTX base_matrix;                     // 0x00
  u8 unknown_40[4];                      // 0x40
  struct ANI3_HEADER *animation;         // 0x44
  struct NUANIMDATA2 *face_animation;    // 0x48
  struct NUANIMDATA2 *extra_animation;   // 0x4c
  u8 unknown_50[0x4];                    // 0x50
  void *locator;                         // 0x54
  f32 animation_rate;                    // 0x58
  u8 flags;                              // 0x5c
  u8 animation_index;                    // 0x5d
  u8 has_locator;                        // 0x5e
  u8 unknown_5f;                         // 0x5f
  u8 locator_index;                      // 0x60
  u8 blend_time;                         // 0x61
  u8 unknown_62;                         // 0x62
  i8 start_frame;                        // 0x63
} CUT_CHARACTER_ANIMATION;
#ifdef __cplusplus
#endif

typedef struct CUT_RIGID_ANIMATION { // size 0x50
  NUMTX base_matrix;                 // 0x00
  char *name;                        // 0x40
  struct nugscn_s *scene;            // 0x44
  void *special_object;              // 0x48
  struct ANI3_HEADER *animation;     // 0x4c
} CUT_RIGID_ANIMATION;

#ifdef __cplusplus
#endif

/* cut_load_character_s.flags */
#define CUT_CHARACTER_MODEL_ONLY                                               \
  0x2 /* drawn from a loaded character model (CutSceneFindModel's model_only), \
         not a player */
#define CUT_CHARACTER_SHADOW 0x10 /* casts the blob shadow */
#define CUT_CHARACTER_REFLECTION                                               \
  0x20 /* drawn reflected within CutReflectRange */

#ifdef __cplusplus
#endif

/* cut_load_locator_s.flags */
#define CUTLOC_PIVOT 0x4 /* the matrix is moved by the locator's pivot */
#define CUTLOC_VISIBLE                                                         \
  0x8 /* shown when its animation has no visibility curve */
#define CUTLOC_FINITE_SHOT                                                     \
  0x10 /* its debris effect fires once (AddScaledFiniteShotDebrisEffect) */
#define CUTLOC_PERSISTENT                                                      \
  0x20 /* its debris effect is one instance that follows the locator           \
          (AddDebrisEffect) */

/* cut_load_locator_type_s.flags: what drives the locators of the type, from
 * CutSceneLocatorFixUp and the locator update, which take the first bit set in
 * this order: DEBRIS, FUNCTION, VFX, SFX, LOOK_AT. */
#define CUTLOCATOR_DEBRIS                                                      \
  0x1 /* a debris effect by name (LookupDebrisEffectPage) */
#define CUTLOCATOR_FUNCTION                                                    \
  0x2 /* a locator function by name (CutFindLocatorFunction) */
#define CUTLOCATOR_SFX                                                         \
  0x4 /* a sound (NuCutSceneRequestSFX, NuCutSceneSFXUpdate) */
#define CUTLOCATOR_LOOK_AT 0x8 /* CutSceneLocatorLookAtUpdate */
#define CUTLOCATOR_VFX 0x10    /* a visual effect (LookupLocatorVfxFn) */

/* CUT_LOAD_RIGID.flags */
#define CUTRIGID_VISIBLE                                                       \
  0x1 /* the state animation's visibility when it is instanced and found */
#define CUTRIGID_INSTANCED 0x2 /* NuGCutRigidForceInstanced */
#define CUTRIGID_FOUND 0x4     /* the fix-up found its special in the scene */

/* cut_scene_load_s.flags, from the cut scene loader and the stream code; 0x2
 * (kept over a reload) is not named yet. */
#define CUTSCENE_STREAMED                                                      \
  0x1 /* the animation streams through two stream buffers */
#define CUTSCENE_HAS_SFX 0x4 /* a locator type requested a sound */
#define CUTSCENE_STREAM_PENDING                                                \
  0x8 /* a stream part not yet swapped in: its pointers are fixed up then */

/* cut_script_node_s.type: the cut scene script command each node holds
 * (NuScriptLoadCommands keywords). */
#define CUTSCRIPT_START 0            /* STARTCUTSCENEINST */
#define CUTSCRIPT_PLAY 1             /* PLAYCUTSCENEINST forward|backward */
#define CUTSCRIPT_CHAIN 2            /* CHAINCUTSCENEINST */
#define CUTSCRIPT_REPEAT 3           /* REPEATCUTSCENEINST */
#define CUTSCRIPT_RESET 4            /* RESETCUTSCENEINST */
#define CUTSCRIPT_SET_TRIGGER_FLAG 5 /* SETTRIGGERFLAG */
#define CUTSCRIPT_RESET_TRIGGER 6    /* RESETTRIGGER */
#define CUTSCRIPT_SET_VISIBILITY 7   /* SETVISIBILITY */
#define CUTSCRIPT_IF_PARAM 8         /* IFPARAM ... ELSE ... ENDIF */
#define CUTSCRIPT_SET_PARAM 9        /* SETPARAM */
#define CUTSCRIPT_IF_TRIGGER_PULLED                                            \
  10 /* IFTRIGGERPULLED, IFTRIGGERNOTPULLED (branches swapped) */
#define CUTSCRIPT_ENABLE_TRIGGER 11 /* ENABLETRIGGER */
#define CUTSCRIPT_PAUSE 12          /* PAUSECUTSCENEINST */
#define CUTSCRIPT_UNPAUSE 13        /* UNPAUSECUTSCENEINST */
#define CUTSCRIPT_APP_COMMAND 14    /* APPCOMMAND */

typedef struct CUT_LOOKAT_LOCATOR_INFO { // size 0x60
  u8 unknown_00[0x5b];                   // 0x00
  u8 character_id;                       // 0x5b
  u8 joint;                              // 0x5c
  u8 material;                           // 0x5d
  u8 secondary_material;                 // 0x5e
  u8 tertiary_material;                  // 0x5f
} CUT_LOOKAT_LOCATOR_INFO;

typedef struct CUT_LOOKAT_STATE {   // size 0x18
  NUHGOBJ_EVAL *hierarchy;          // 0x00
  f32 blend;                        // 0x04
  u16 character;                    // 0x08
  u16 material;                     // 0x0a
  u16 texture;                      // 0x0c
  u16 secondary_material;           // 0x0e
  u16 tertiary_material;            // 0x10
  u16 joint;                        // 0x12
  CUT_LOOKAT_LOCATOR_INFO *locator; // 0x14
} CUT_LOOKAT_STATE;

typedef struct cut_sound_voice_lifecycle_s { // size 0x88
  u8 unknown_00[0x80];                       // 0x00
  f32 first;                                 // 0x80
  f32 second;                                // 0x84
} CUT_SOUND_VOICE_LIFECYCLE;

typedef struct cut_sound_owner_lifecycle_s { // size 0x10
  u8 unknown_00[0xc];                        // 0x0
  CUT_SOUND_VOICE_LIFECYCLE **voices;        // 0xc
} CUT_SOUND_OWNER_LIFECYCLE;

typedef struct cut_sound_handle_lifecycle_s { // size 0x14
  CUT_SOUND_OWNER_LIFECYCLE *owner;           // 0x00
  u8 unknown_04[4];                           // 0x04
  i16 active;                                 // 0x08
  u16 third_voice;                            // 0x0a
  u8 unknown_0c[2];                           // 0x0c
  u16 first_voice;                            // 0x0e
  u16 second_voice;                           // 0x10
} CUT_SOUND_HANDLE_LIFECYCLE;

typedef struct cut_trigger_sphere_s {
  NUVEC centre;
  f32 radius;
} CUT_TRIGGER_SPHERE;

typedef struct cut_trigger_box_s { // size 0x58
  NUMTX matrix;                    // 0x00
  NUVEC min;                       // 0x40
  NUVEC max;                       // 0x4c
} CUT_TRIGGER_BOX;

typedef struct cut_trigger_cylinder_s { // size 0x14
  NUVEC base;                           // 0x00
  f32 height;                           // 0x0c
  f32 radius;                           // 0x10
} CUT_TRIGGER_CYLINDER;

typedef struct cut_app_command_s { // size 0x8
  char *name;                      // 0x0
  void (*fn)(char *);              // 0x4
} CUT_APP_COMMAND;

struct Unk006ca670Row {
  unsigned char pad[4];
  unsigned char flags;
  unsigned char pad2[7];
};

struct Unk006ca670Item {
  unsigned char pad[0x59];
  unsigned char rowIndex;
  unsigned char pad2[0x64 - 0x5a];
};

struct Unk006ca670 {
  unsigned char (*items2)[0x64];
  Unk006ca670Row *rows;
  unsigned char count;
};

struct Unk006ca670Entry {
  float value;
  int mark;
};

struct Unk006ca670Out {
  Unk006ca670Entry *entries;
};

struct LkLocator {
  char pad0[0x5b];
  u8 character_id;
  u8 joint;
  u8 material;
  u8 secondary_material;
  u8 tertiary_material;
};
struct LkState {
  void *hierarchy;
  char pad4[4];
  u16 character;
  u16 material;
  u16 texture;
  u16 secondary_material;
  u16 tertiary_material;
  u16 joint;
  LkLocator *locator_slot_dummy;
};
int FindUnk006ca380Item(Unk006ca380 *o, int type);
int FindUnk006ca3c0Entry(Unk006ca3c0 *o, int id);

struct CutLocAnim;
struct AnimFixHdr0072c390 *FUN_0072c390(struct AnimFixHdr0072c390 *data,
                                        u32 delta, i32 external_delta,
                                        u32 flags);

struct CutCamFixState;

struct CutCamFixAnim;

STATE_ANIM *StateAnimFixPtrs(STATE_ANIM *state, i32 delta);

static void CutCameraFixPtrs(cut_scene_load_s *scene, i32 string_delta,
                             i32 relocation_delta, i32 mode);

static void CutCameraFixPtrs(cut_scene_load_s *scene, i32 string_delta,
                             i32 relocation_delta, i32 mode) {
  cut_load_camera_system_s *system;
  if (scene->camera_system != NULL) {
    system =
        (cut_load_camera_system_s *)((u32)scene->camera_system + string_delta);
    scene->camera_system = system;
    system->cameras =
        system->cameras
            ? (CUT_LOAD_CAMERA *)((u32)system->cameras + string_delta)
            : NULL;
    if (relocation_delta != 0) {
      if ((scene->version & 0xff) >= 5) {
        if (system->focus_animation != NULL) {
          system->focus_animation =
              FUN_0072c390((struct AnimFixHdr0072c390 *)system->focus_animation,
                           relocation_delta, mode, 0);
        }
        system->focus_state_animation = StateAnimFixPtrs(
            (STATE_ANIM *)system->focus_state_animation, relocation_delta);
      }
      if (system->animation != NULL) {
        system->animation =
            FUN_0072c390((struct AnimFixHdr0072c390 *)system->animation,
                         relocation_delta, mode, 0);
      }
      system->state_animation = StateAnimFixPtrs(
          (STATE_ANIM *)system->state_animation, relocation_delta);
    }
  }
}

static void NuGCutSceneUpdateMtx(instnugcutscene_s *cs, f32 *mtx) {
  if (cs->scene->bounds != 0) {
    cs->center.x =
        (f32)((cs->scene->bounds->max.x + cs->scene->bounds->min.x) * 0.5);
    cs->center.y =
        (f32)((cs->scene->bounds->max.y + cs->scene->bounds->min.y) * 0.5);
    cs->center.z =
        (f32)((cs->scene->bounds->max.z + cs->scene->bounds->min.z) * 0.5);
  } else {
    cs->center.x = 0.0f;
    cs->center.y = 0.0f;
    cs->center.z = 0.0f;
  }
  if (mtx != 0)
    NuVecMtxTransform(&cs->center, &cs->center, (numtx_s *)mtx);
}

static Unk006c9ca0Out *Unk_006c9ca0(u32 *arena, i32 *count) {
  Unk006c9ca0Out *out = 0;
  if (count != 0 && *count != 0) {
    if (arena != 0) {
      out = (Unk006c9ca0Out *)((*arena + 0xf) & 0xfffffff0);
      *arena = (u32)(out + 1);
      memset(out, 0, sizeof(*out));
      *arena = (*arena + 0xf) & 0xfffffff0;
      out->data = *arena;
      *arena += *count * 4;
      memset((void *)out->data, 0, *count * 4);
    } else {
      out = (Unk006c9ca0Out *)g_unk00ad7584->_AllocPool(
          0x10, 1, SOURCE_DIR "\\gameapi\\cutscene\\gcutscn.cpp", 0xbb4);
      out->data = (u32)g_unk00ad7584->_AllocPool(
          *count * 4, 1, SOURCE_DIR "\\gameapi\\cutscene\\gcutscn.cpp", 0xbb5);
    }
  }
  return out;
}

static void CutCameraSysStart(cut_load_camera_instance_s *state,
                              cut_load_camera_system_s *system) {
  u32 i;
  state->state_index = 0;
  state->camera_index = system->starting_camera;
  state->next_target_index = 0;
  for (i = 0; i < system->count; ++i) {
    cut_load_camera_state_s *camera_state = &state->states[i];
    camera_state->flags &= ~2;
    camera_state->event_index = 0;
  }
}

static void CutLocatorFixPtrs(cut_scene_load_s *scene, i32 string_delta,
                              i32 relocation_delta, i32 mode) {
  cut_load_locator_system_s *system;
  i32 i;
  u32 old = (u32)scene->locator_system;
  if (old != 0) {
    system = (cut_load_locator_system_s *)(old + string_delta);
    scene->locator_system = system;
    system->locators =
        system->locators
            ? (cut_load_locator_s *)((u32)system->locators + string_delta)
            : 0;
    if (system->locators != 0 && relocation_delta != 0) {
      for (i = 0; i < system->count; ++i) {
        cut_load_locator_s *locator = &system->locators[i];
        if (locator->animation != 0) {
          locator->animation = (NUANIMDATA2_SKELETAL *)FUN_0072c390(
              (struct AnimFixHdr0072c390 *)locator->animation, relocation_delta,
              mode, 0);
        }
      }
    }
    system->types =
        system->types
            ? (cut_load_locator_type_s *)((u32)system->types + string_delta)
            : 0;
    if (system->types != 0) {
      for (i = 0; i < system->type_count; ++i) {
        cut_load_locator_type_s *type = &system->types[i];
        if (type->name != 0) {
          if (mode == 0) {
            type->name = scene->strings + (u32)type->name - 1;
          } else {
            type->name = (char *)((u32)type->name + string_delta);
          }
        }
      }
    }
  }
}

struct CutLocAni3View {
  char pad0[0x34];
  u8 *node_flags;
};
struct CutLocAni3Loc {
  char pad0[0x30];
  nuvec_s translation;
};
struct CutLocAni3Ref {
  char pad0[0x50];
  CutLocAni3View *animation;
};
struct CutAngVec3 {
  i32 x, y, z;
};
f32 *NuAnimCurveExtractAllNodeCurves_3(void *anim, i32 node, f32 frame,
                                       char *curve_mask);
void NuMtxSetRotateXYZUnk(numtx_s *m, CutAngVec3 *a);
f32 *PCCutLocatorAni3(CutLocAni3Ref *locator, numtx_s *matrix, f32 frame) {
  f32 *values =
      NuAnimCurveExtractAllNodeCurves_3(locator->animation, 0, frame, 0);
  nuvec_s translation;
  nuvec_s rotation;
  if (locator->animation->node_flags[0] & 1) {
    CutAngVec3 angle;
    rotation.x = values[3];
    rotation.y = values[4];
    rotation.z = values[5];
    angle.x = (i32)(rotation.x * (f64)10430.378f);
    angle.y = (i32)(rotation.y * (f64)10430.378f);
    angle.z = (i32)(rotation.z * (f64)10430.378f);
    NuMtxSetRotateXYZUnk(matrix, &angle);
  } else {
    NuMtxSetIdentity(matrix);
  }
  translation.x = values[0];
  translation.y = values[1];
  translation.z = values[2];
  NuMtxTranslate(matrix, &translation);
  matrix->m02 = -matrix->m02;
  matrix->m12 = -matrix->m12;
  matrix->m20 = -matrix->m20;
  matrix->m21 = -matrix->m21;
  matrix->m23 = -matrix->m23;
  matrix->m32 = -matrix->m32;
  NuMtxTranslate(matrix, &((CutLocAni3Loc *)locator)->translation);
  return values;
}

struct CutLoadLocatorView {
  char pad0[0x50];
  struct {
    char pad0[0xc];
    u16 curve_count;
  } *animation;
};

f32 *NuGCutLocatorCalcMtx(CUT_LOAD_LOCATOR *locator, f32 frame, NUMTX *matrix,
                          NUANIM_TIME2 *time) {
  DWA_CURVE_CELL *curves;
  i8 *types;
  NUVEC translation;
  NUVEC rotation;
  if (locator->animation != NULL) {
    if ((locator->animation->prefix.header.magic & 0xffffff00) == 0x414e4900) {
      return PCCutLocatorAni3((CutLocAni3Ref *)locator, matrix, frame);
    }
    curves = locator->animation->prefix.curves;
    types = locator->animation->prefix.curve_types;
    if (locator->animation->node_flags[0] & 1) {
      CutAngVec3 angle;
      rotation.x = types[3] == 0
                       ? curves[3].constant
                       : NuAnimCurve2CalcValEx(&curves[3], time, (types)[3]);
      rotation.y = types[4] == 0
                       ? curves[4].constant
                       : NuAnimCurve2CalcValEx(&curves[4], time, (types)[4]);
      rotation.z = types[5] == 0
                       ? curves[5].constant
                       : NuAnimCurve2CalcValEx(&curves[5], time, (types)[5]);
      angle.x = (i32)(rotation.x * (f64)10430.378f);
      angle.y = (i32)(rotation.y * (f64)10430.378f);
      angle.z = (i32)(rotation.z * (f64)10430.378f);
      NuMtxSetRotateXYZUnk(matrix, &angle);
    } else {
      NuMtxSetIdentity(matrix);
    }
    translation.x = types[0] == 0
                        ? curves[0].constant
                        : NuAnimCurve2CalcValEx(&curves[0], time, (types)[0]);
    translation.y = types[1] == 0
                        ? curves[1].constant
                        : NuAnimCurve2CalcValEx(&curves[1], time, (types)[1]);
    translation.z = types[2] == 0
                        ? curves[2].constant
                        : NuAnimCurve2CalcValEx(&curves[2], time, (types)[2]);
    NuMtxTranslate(matrix, &translation);
    matrix->m02 = -matrix->m02;
    matrix->m12 = -matrix->m12;
    matrix->m20 = -matrix->m20;
    matrix->m21 = -matrix->m21;
    matrix->m23 = -matrix->m23;
    matrix->m32 = -matrix->m32;
    NuMtxTranslate(matrix, (NUVEC *)&locator->matrix.m30);
  } else {
    *matrix = locator->matrix;
  }
  return NULL;
}
i32 NuGCutLocatorIsVisble_3(CutLoadLocatorView *locator, f32 frame, f32 *scale,
                            f32 *rate) {
  char *filter;
  f32 *values;
  i32 result;
  if (locator->animation->curve_count == 4) {
    filter = CutLocatorSfxFilter;
  } else if (locator->animation->curve_count == 8) {
    filter = CutLocatorFilter;
  } else {
    filter = CutLocatorScaleFilter;
  }
  values =
      NuAnimCurveExtractAllNodeCurves_3(locator->animation, 0, frame, filter);
  if (locator->animation->curve_count == 4) {
    // NOLINTNEXTLINE(bugprone-incorrect-roundings): rounds half away from zero.
    return values[3] < 0.0f ? (i32)((f64)values[3] - 0.5)
                            : (i32)((f64)values[3] + 0.5);
  }
  result =
      (i32)(values[7] < 0.0f ? (f64)values[7] - 0.5 : (f64)values[7] + 0.5);
  if (result != 0 && scale != 0) {
    *scale = values[6];
  }
  if (rate != 0) {
    if (locator->animation->curve_count <= 8) {
      *rate = 1.0f;
    } else {
      *rate = values[8];
    }
  }
  return result;
}

struct CutLocView2 {
  char pad0[0x4c];
  f32 f4c;
  char pad1[0x50 - 0x50 + 0];
};

struct CutLocAnimHdr {
  u32 magic;
  char pad0[2];
  u16 type;
  char pad1[4];
  f32 *values;
  char *flags;
};

struct CutLocView3 {
  char pad0[0x4c];
  f32 f4c;
  CutLocAnimHdr *anim;
  char pad1[4];
  u8 flags;
};

f32 NuAnimCurve2CalcValEx(f32 *v, i32 t, i32 mode);
i32 FUN_0073c990(f32 v);

i32 NuGCutLocatorIsVisble(CUT_LOAD_LOCATOR *locator, f32 frame,
                          NUANIM_TIME2 *time, f32 *scale, f32 *rate) {
  DWA_CURVE_CELL *curves;
  i8 *types;
  i32 visible;
  f32 evaluated;
  if (locator->animation != NULL) {
    if ((((NUANIMDATA2 *)locator->animation)->header.magic & 0xffffff00) ==
        0x414e4900) {
      return NuGCutLocatorIsVisble_3((CutLoadLocatorView *)locator, frame,
                                     scale, rate);
    }
    if (rate != NULL) {
      *rate = 1.0f;
    }
    curves = ((NUANIMDATA2 *)locator->animation)->curves;
    types = ((NUANIMDATA2 *)locator->animation)->curve_types;
    if (((NUANIMDATA2 *)locator->animation)->curve_count == 4) {
      if (types[3] == 0) {
        evaluated = curves[3].constant;
      } else {
        evaluated = NuAnimCurve2CalcValEx(&curves[3], time, types[3]);
      }
      visible = (i32)evaluated;
    } else {
      if (types[7] == 0) {
        evaluated = curves[7].constant;
      } else {
        evaluated = NuAnimCurve2CalcValEx(&curves[7], time, types[7]);
      }
      visible = (i32)evaluated;
      if (visible != 0 && scale != NULL) {
        if (types[6] == 0) {
          evaluated = curves[6].constant;
        } else {
          evaluated = NuAnimCurve2CalcValEx(&curves[6], time, types[6]);
        }
        *scale = evaluated;
      }
    }
  } else {
    visible = locator->flags & CUTLOC_VISIBLE;
    if (visible != 0 && scale != NULL) {
      *scale = locator->scale;
    }
  }
  return visible;
}

static i32 CutFindLocatorFunction(char *name) {
  i32 i = 0;
  if (CutSceneLocatorFunctions != NULL) {
    for (; CutSceneLocatorFunctions[i].name != NULL; ++i) {
      if (NuStrICmp(name, CutSceneLocatorFunctions[i].name) == 0) {
        return i;
      }
    }
  }
  return -1;
}

// Returns 1-based index of the item with the given type byte, 0 if none.
int FindUnk006ca380Item(Unk006ca380 *o, int type) {
  int i = 0;
  if (o->itemCount > 0) {
    Unk006ca380Item **p = o->items;
    do {
      i++;
      if ((*p)->type == type)
        return i;
      p++;
    } while (i < o->itemCount);
  }
  return 0;
}

// Returns 1-based index of the entry with the given id, 0 if none.
int FindUnk006ca3c0Entry(Unk006ca3c0 *o, int id) {
  int i = 0;
  if (o->entryCount > 0) {
    Unk006ca3c0Entry *e = o->entries;
    do {
      i++;
      if (e->id == id)
        return i;
      e++;
    } while (i < o->entryCount);
  }
  return 0;
}

void instGetLookAtLocatorInfo(instnugcutscene_s *instance, LkState *state) {
  LkLocator *locator = *(LkLocator **)((char *)state + 0x14);
  cut_scene_load_s *scene;
  CUT_LOAD_CHARACTER_ANIMATION *animations;
  LkHier *hierarchy;
  i32 i;
  i32 character_id;
  i32 joint;
  if (locator == 0 || NuCutSceneGetHGObj == 0) {
    return;
  }
  character_id = locator->character_id;
  *(LkLocator **)((char *)state + 0x14) = 0;
  scene = instance->scene;
  animations = scene->character_animations;
  for (i = 0; i < scene->character_system->count; ++i) {
    if ((u8)animations[i].character_id == character_id) {
      state->character = (u16)(i + 1);
      break;
    }
  }
  if (state->character == 0) {
    return;
  }
  hierarchy = NuCutSceneGetHGObj(instance, state->character - 1);
  state->hierarchy = hierarchy;
  if (hierarchy == 0) {
    return;
  }
  joint = locator->joint;
  if (joint >= 0 && joint < hierarchy->joint_override_map_count) {
    state->joint = (u16)(hierarchy->joint_override_map[joint] + 1);
  }
  state->material =
      (u16)FindUnk006ca380Item((Unk006ca380 *)hierarchy, locator->material);
  if (state->material != 0) {
    state->texture = (u16)FindUnk006ca3c0Entry(
        (Unk006ca3c0 *)hierarchy, hierarchy->materials[state->material - 1]);
  }
  state->secondary_material = (u16)FindUnk006ca380Item(
      (Unk006ca380 *)hierarchy, locator->secondary_material);
  state->tertiary_material = (u16)FindUnk006ca380Item(
      (Unk006ca380 *)hierarchy, locator->tertiary_material);
}
#define CUT_SOURCE_FILE SOURCE_DIR "\\gameapi\\cutscene\\gcutscn.cpp"

static CUT_LOAD_LOCATOR_INSTANCE_SYSTEM *
FUN_006ca4f0(CUT_LOAD_LOCATOR_SYSTEM *system, VARIPTR *buffer) {
  CUT_LOAD_LOCATOR_INSTANCE_SYSTEM *instance = NULL;
  i32 i;
  if (system != NULL && system->count != 0) {
    if (buffer != NULL) {
      buffer->addr = (buffer->addr + 15) & ~15;
      instance = (CUT_LOAD_LOCATOR_INSTANCE_SYSTEM *)buffer->void_ptr;
      buffer->addr += 4;
      instance->locators = NULL;
      buffer->addr = (buffer->addr + 15) & ~15;
      instance->locators = (CUT_LOAD_LOCATOR_INSTANCE *)buffer->void_ptr;
      buffer->addr += system->count * 8;
      memset(instance->locators, 0, system->count * 8);
    } else {
      instance = (CUT_LOAD_LOCATOR_INSTANCE_SYSTEM *)g_unk00ad7584->_AllocPool(
          4, 1, CUT_SOURCE_FILE, 0xf0c);
      instance->locators =
          (CUT_LOAD_LOCATOR_INSTANCE *)g_unk00ad7584->_AllocPool(
              system->count * 8, 1, CUT_SOURCE_FILE, 0xf0d);
    }
    for (i = 0; i < system->count; ++i) {
      CUT_LOAD_LOCATOR *locator = &system->locators[i];
      CUT_LOAD_LOCATOR_INSTANCE *target = &instance->locators[i];
      CUT_LOAD_LOCATOR_TYPE *type = &system->types[locator->type_index];
      if (type->flags & CUTLOCATOR_DEBRIS) {
        if (locator->flags & CUTLOC_PERSISTENT) {
          target->effect.index = -1;
        }
      } else if (type->flags & CUTLOCATOR_FUNCTION) {
      } else if (type->flags & CUTLOCATOR_VFX) {
        target->effect.index = -1;
      } else if (type->flags & CUTLOCATOR_LOOK_AT) {
        buffer->addr = (buffer->addr + 3) & ~3;
        target->effect.focus = (CUT_LOAD_FOCUS_TARGET *)buffer->void_ptr;
        buffer->addr += 24;
        memset(target->effect.focus, 0, sizeof(*target->effect.focus));
        if (locator->tracks_self != 0) {
          target->effect.focus->self = locator;
        }
      } else if (type->flags & CUTLOCATOR_SFX) {
        buffer->addr = (buffer->addr + 15) & ~15;
        target->effect.sound = (CUT_LOAD_SOUND_STATE *)buffer->void_ptr;
        buffer->addr += 16;
        memset(target->effect.sound, 0, sizeof(*target->effect.sound));
      }
    }
  }
  return instance;
}

static void CutSceneLocatorSysStart(Unk006ca670 *sys, Unk006ca670Out *out) {
  Unk006ca670Out *out_local = out;

  int temp3;
  unsigned char temp5;
  Unk006ca670 *sys_local = sys;
  unsigned int i;
  i = 0;
  while (i < sys_local->count) {
    Unk006ca670Entry *e;
    Unk006ca670Entry *temp;

    temp = out_local->entries;
    e = &temp[i];
    e->value = 0.0f;
    temp5 = sys_local->items2[i][0x59];
    temp3 = sys_local->rows[temp5].flags & 0x10;
    if (temp3) {
      e->mark = -1;
    }
    i++;
  }
}

void CutSceneLocatorSysReset(INSTNUGCUTSCENE *instance) {
  CUT_LOAD_LOCATOR_SYSTEM *system = instance->scene->locator_system;
  CUT_LOAD_LOCATOR_INSTANCE_SYSTEM *states =
      (CUT_LOAD_LOCATOR_INSTANCE_SYSTEM *)instance->locator_instance;
  u32 i;
  for (i = 0; i < system->count; ++i) {
    CUT_LOAD_LOCATOR_INSTANCE *state = &states->locators[i];
    CUT_LOAD_LOCATOR *locator = &system->locators[i];
    CUT_LOAD_LOCATOR_TYPE *type = &system->types[locator->type_index];
    if ((type->flags & CUTLOCATOR_FUNCTION) != 0 &&
        type->function_index != 0xffff &&
        CutSceneLocatorFunctions[type->function_index].reset != 0) {
      CutSceneLocatorFunctions[type->function_index].reset(instance, system,
                                                           state, locator);
    }
    if ((type->flags & CUTLOCATOR_VFX) != 0 && type->function_index != 0xffff) {
      state->effect.index = -1;
    }
  }
}
i32 LookupDebrisEffectPage(char *name, i32 page);
extern "C" i32 LookupDebrisEffectPageOnly(char *name, char page);
char *NuStrRChr(char *s, char c);
void CutSceneLocatorFixUp(CUT_SCENE_LOAD *scene, i32 page) {
  CUT_LOAD_LOCATOR_SYSTEM *system = scene->locator_system;
  u32 i;
  for (i = 0; i < system->type_count; ++i) {
    CUT_LOAD_LOCATOR_TYPE *type = &system->types[i];
    if ((type->flags & CUTLOCATOR_DEBRIS) != 0) {
      if (CutSceneLookupAllDebrisPages != 0) {
        type->function_index = (u16)LookupDebrisEffectPage(type->name, page);
      } else {
        type->function_index =
            (u16)LookupDebrisEffectPageOnly(type->name, page);
      }
    } else if ((type->flags & CUTLOCATOR_FUNCTION) != 0) {
      type->function_index = (u16)CutFindLocatorFunction(type->name);
    } else if ((type->flags & CUTLOCATOR_VFX) != 0) {
      if (LookupLocatorVfxFn != NULL) {
        char *underscore = NuStrRChr(type->name, '_');
        if (underscore != NULL && underscore[1] >= '0' &&
            underscore[1] <= '9') {
          *underscore = 0;
        }
        type->function_index = (u16)LookupLocatorVfxFn(type->name);
      } else {
        type->function_index = 65535;
      }
    } else if ((type->flags & CUTLOCATOR_SFX) != 0 &&
               NuCutSceneRequestSFX != NULL) {
      type->function_index = (u16)NuCutSceneRequestSFX(type->name);
      if (type->function_index != 65535) {
        scene->flags |= CUTSCENE_HAS_SFX;
      }
    }
    if (type->function_index == 65535) {
      Unk_006c8d40(type->name);
    }
  }
}
void DebFreeInstantly(i32 *p);
static void CutSceneEndLocatorsPC(CUT_LOAD_LOCATOR_INSTANCE_SYSTEM *instance,
                                  CUT_LOAD_LOCATOR_SYSTEM *system) {
  u32 i;
  for (i = 0; i < system->count; ++i) {
    CUT_LOAD_LOCATOR_INSTANCE *state = &instance->locators[i];
    CUT_LOAD_LOCATOR *locator;
    CUT_LOAD_LOCATOR_TYPE *type;
    state->frame = 0.0f;
    locator = &system->locators[i];
    type = &system->types[locator->type_index];
    if ((type->flags & CUTLOCATOR_LOOK_AT) != 0) {
      CUT_SOUND_HANDLE_LIFECYCLE *sound =
          (CUT_SOUND_HANDLE_LIFECYCLE *)state->effect.sound;
      CUT_SOUND_OWNER_LIFECYCLE *owner;
      if (sound->active != 0 && (owner = sound->owner) != NULL) {
        CUT_SOUND_VOICE_LIFECYCLE *voice;
        if (sound->first_voice != 0) {
          voice = owner->voices[sound->first_voice - 1];
          voice->first = 0.0f;
          voice->second = 0.0f;
        }
        if (sound->second_voice != 0) {
          voice = owner->voices[sound->second_voice - 1];
          voice->first = 0.0f;
          voice->second = 0.0f;
        }
        if (sound->third_voice != 0) {
          voice = owner->voices[sound->third_voice - 1];
          voice->first = 0.0f;
          voice->second = 0.0f;
        }
      }
    } else if ((type->flags & CUTLOCATOR_DEBRIS) != 0) {
      if ((locator->flags & CUTLOC_PERSISTENT) != 0 &&
          state->effect.index > -1) {
        DebFreeInstantly(&state->effect.index);
      }
    } else if ((type->flags & CUTLOCATOR_VFX) != 0) {
      if ((*(void (*(*))(i32))&ReleaseLocatorVfxFn) != NULL) {
        (*(void (*(*))(i32))&ReleaseLocatorVfxFn)(state->effect.index);
      }
      state->effect.index = -1;
      state->frame = 0.0f;
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/cutscene_include.cpp
void CalculateLocatorDirection(i32 direction, NUMTX *matrix, NUVEC *out) {
  switch (direction) {
  case 0:
  case 1:
    out->z = 0.0f;
    out->x = 0.0f;
    out->y = 1.0f;
    return;
  case 2:
    out->z = 0.0f;
    out->x = 0.0f;
    out->y = -1.0f;
    return;
  case 3:
    out->x = -1.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    break;
  case 4:
    out->x = 1.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    break;
  case 5:
    out->x = 0.0f;
    out->y = -1.0f;
    out->z = 0.0f;
    break;
  case 6:
    out->x = 0.0f;
    out->y = 1.0f;
    out->z = 0.0f;
    break;
  case 7:
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 1.0f;
    break;
  case 8:
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = -1.0f;
    break;
  default:
    return;
  }
  NuVecMtxRotate(out, out, matrix);
}

struct HgJointView {
  numtx_s bind_matrix;
  char pad40[0x10];
  u8 parent_index;
  char pad[0x60 - 0x51];
};
struct HgObjView {
  char pad0[0x16c];
  HgJointView *joints;
};
void NuMtxTransposeR(numtx_s *m, numtx_s *m0);

void CutGetJointOverrideMatrix(HgObjView *hierarchy, i32 index, NUMTX *matrix) {
  HgJointView *joint = &hierarchy->joints[index];
  *matrix = numtx_identity;
  for (;;) {
    if (joint->bind_matrix.m00 != 1.0f || joint->bind_matrix.m11 != 1.0f ||
        joint->bind_matrix.m22 != 1.0f) {
      NuMtxMulVU0(matrix, &joint->bind_matrix, matrix);
    }
    if (joint->parent_index == 0xff) {
      break;
    }
    joint = &hierarchy->joints[joint->parent_index];
  }
  matrix->m02 = -matrix->m02;
  matrix->m12 = -matrix->m12;
  matrix->m20 = -matrix->m20;
  matrix->m21 = -matrix->m21;
  matrix->m23 = -matrix->m23;
  matrix->m32 = -matrix->m32;
  NuMtxTransposeR(matrix, matrix);
}

typedef struct CutDebrisType { // only the fields used here
  u8 unknown_00[0x16];         // 0x00
  i16 frequency;               // 0x16
} CutDebrisType;
typedef struct debris_info_s DEBRIS_INFO;
extern debris_info_s **debtab;
extern f32 g_debrisSetterF32;
void AddScaledFiniteShotDebrisEffect(i32 *key, i32 effect, NUVEC *position,
                                     NUVEC *orientation, NUVEC *momentum,
                                     i32 count, f32 scale);
void DebrisEmitterOrientationMtx(i32 handle, NUMTX *source);
void AddDebrisEffect(i32 *key, i32 effect, f32 x, f32 y, f32 z);
void FUN_0057dd70(i32 handle, f32 value);
void DebrisEmitterPos(i32 handle, f32 x, f32 y, f32 z);
void DebrisOrientationMtx(i32 handle, NUMTX *source);
void DebrisPosOrientationMtx(i32 handle, NUMTX *source);
void NuRndrAxisArrowsMtx(void *matrix, f32 length, void *material);
void DebFreeInstantly(i32 *handle);
i32 AddScaledVariableShotDebrisEffect2(i32 effect, NUVEC *position, i32 count,
                                       f32 time, NUMTX *emitter,
                                       NUMTX *particle, f32 scale);

static void CutSceneLocatorDebrisUpdate(CUT_LOAD_LOCATOR *locator,
                                        CUT_LOAD_LOCATOR_SYSTEM *system,
                                        CUT_LOAD_LOCATOR_INSTANCE *instance,
                                        f32 frame, NUMTX *parent) {
  CUT_LOAD_LOCATOR_TYPE *types = system->types;
  u16 effect = types[locator->type_index].function_index;
  NUANIM_TIME2 time;
  f32 scale;
  f32 rate;
  NUMTX matrix;
  NUVEC *position;
  if (effect == 0xffff) {
    return;
  }
  if (((CutDebrisType **)debtab)[effect] == NULL) {
    Unk_006c8d20(types[locator->type_index].name);
  }
  if (locator->animation != NULL) {
    NuAnimData2CalcTime(&locator->animation->prefix, frame, &time);
  }
  if (NuGCutLocatorIsVisble(locator, frame, &time, &scale, &rate) != 0) {
    if (scale < 0.0f && (locator->flags & CUTLOC_FINITE_SHOT) == 0) {
      scale =
          (f32)((CutDebrisType **)debtab)[effect]->frequency * (0.0f - scale);
    }
    if ((f64)scale > 0.10000000149011612) {
      if ((locator->flags & CUTLOC_FINITE_SHOT) != 0 &&
          instance->effect.index != 0) {
        return;
      }
      NuGCutLocatorCalcMtx(locator, frame, &matrix, &time);
      if ((locator->flags & CUTLOC_PIVOT) != 0) {
        NuMtxPreTranslate(&matrix, &locator->pivot);
      }
      if (parent != NULL) {
        NuMtxMul(&matrix, &matrix, parent);
      }
      position = (NUVEC *)&matrix.m30;
      if ((locator->flags & CUTLOC_FINITE_SHOT) != 0) {
        i32 finite = -1;
        AddScaledFiniteShotDebrisEffect(&finite, effect, position, 0, 0, 1,
                                        rate);
        DebrisEmitterOrientationMtx(finite, &matrix);
        instance->effect.index = 1;
      } else if ((locator->flags & CUTLOC_PERSISTENT) != 0) {
        if (instance->effect.index == -1) {
          AddDebrisEffect(&instance->effect.index, effect, position->x,
                          position->y, position->z);
          FUN_0057dd70(instance->effect.index, 0.0f);
        }
        if (instance->effect.index > -1) {
          if (CutSceneDebrisProcessMode == 1) {
            DebrisEmitterPos(instance->effect.index, position->x, position->y,
                             position->z);
          } else if (CutSceneDebrisProcessMode == 2) {
            DebrisOrientationMtx(instance->effect.index, &matrix);
          } else {
            DebrisPosOrientationMtx(instance->effect.index, &matrix);
          }
        }
        if (CutSceneDebrisAxisSize > 0.0f) {
          NuRndrAxisArrowsMtx(&matrix, CutSceneDebrisAxisSize, 0);
        }
      } else {
        AddScaledVariableShotDebrisEffect2(effect, position, (i32)scale,
                                           g_debrisSetterF32, &matrix, 0, rate);
      }
      return;
    }
  }
  if ((locator->flags & CUTLOC_PERSISTENT) != 0) {
    if (instance->effect.index > -1) {
      DebFreeInstantly(&instance->effect.index);
    }
  } else {
    instance->effect.index = 0;
  }
  instance->frame = 0.0f;
}

static void CutSceneLocatorVfxUpdate(CUT_LOAD_LOCATOR_SYSTEM *system,
                                     CUT_LOAD_LOCATOR *locator,
                                     CUT_LOAD_LOCATOR_INSTANCE *instance,
                                     f32 frame, NUMTX *parent) {
  i32 effect = system->types[locator->type_index].function_index;
  NUANIM_TIME2 time;
  f32 scale = 0.0f;
  NUMTX matrix;
  __declspec(align(16)) NUMTX aligned_matrix;
  if (effect < 0 || TriggerLocatorVfxFn == NULL ||
      (*(void (*(*))(i32))&ReleaseLocatorVfxFn) == NULL) {
    return;
  }
  if (locator->animation != NULL) {
    NuAnimData2CalcTime(&locator->animation->prefix, frame, &time);
  }
  if (NuGCutLocatorIsVisble(locator, frame, &time, &scale, NULL) != 0 &&
      (f64)scale > 0.10000000149011612) {
    NuGCutLocatorCalcMtx(locator, frame, &matrix, &time);
    if ((locator->flags & CUTLOC_PIVOT) != 0) {
      NuMtxPreTranslate(&matrix, &locator->pivot);
    }
    if (parent != NULL) {
      NuMtxMul(&matrix, &matrix, parent);
    }
    MtxCopy_006c8f30((f32 *)&aligned_matrix, (f32 *)&matrix);
    if (instance->effect.index >= 0 &&
        (*(void (*(*))(i32, NUMTX *))&UpdateLocatorVfxFn) != NULL) {
      (*(void (*(*))(i32, NUMTX *))&UpdateLocatorVfxFn)(instance->effect.index,
                                                        &aligned_matrix);
    } else {
      instance->effect.index = TriggerLocatorVfxFn(effect, &aligned_matrix);
    }
  } else {
    if (instance->effect.index >= 0) {
      (*(void (*(*))(i32))&ReleaseLocatorVfxFn)(instance->effect.index);
    }
    instance->effect.index = -1;
  }
}

static void CutRigidFixPtrs(CUT_SCENE_LOAD *scene, i32 string_delta,
                            i32 relocation_delta, i32 mode) {
  CUT_LOAD_RIGID_SYSTEM *system;
  i32 i;
  if (scene->rigid_system != NULL) {
    system = (CUT_LOAD_RIGID_SYSTEM *)((u32)scene->rigid_system + string_delta);
    scene->rigid_system = system;
    system->rigids =
        system->rigids ? (CUT_LOAD_RIGID *)((u32)system->rigids + string_delta)
                       : NULL;
    if (system->rigids != NULL) {
      for (i = 0; i < system->count; ++i) {
        CUT_LOAD_RIGID *rigid = &system->rigids[i];
        if (rigid->name != NULL) {
          rigid->name = mode == 0 ? scene->strings + (u32)rigid->name - 1
                                  : (char *)((u32)rigid->name + string_delta);
        }
        if (relocation_delta != 0) {
          if (rigid->animation != NULL) {
            rigid->animation = (NUANIMDATA2_SKELETAL *)FUN_0072c390(
                (struct AnimFixHdr0072c390 *)rigid->animation, relocation_delta,
                mode, 0);
          }
          rigid->state_animation =
              StateAnimFixPtrs(rigid->state_animation, relocation_delta);
        }
      }
    }
  }
}

int NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 unused);

static void CutSceneRigidFixUp(cut_scene_load_s *scene, void *gscene) {
  cut_load_rigid_system_s *system = scene->rigid_system;
  cut_load_locator_system_s *locators = scene->locator_system;
  nuhspecial_s handle;
  i32 i;
  if (gscene != 0) {
    for (i = 0; i < system->count; ++i) {
      cut_load_rigid_s *rigid = &system->rigids[i];
      if (NuSpecialFind((nugscn_s *)gscene, (nuhspecial_s *)&handle,
                        rigid->name, 1) != 0) {
        rigid->flags |= 4;
        rigid->scene = handle.scene;
        if (handle.display_special != 0) {
          rigid->special = handle.display_special;
        } else {
          rigid->special = handle.special;
        }
      } else {
        Unk_006c8d40(rigid->name);
      }
      if (rigid->uses_locator != 0 && rigid->locator.index < 255) {
        rigid->locator_index = (u8)rigid->locator.index;
        rigid->locator.pointer = &locators->locators[rigid->locator.index];
      } else {
        rigid->locator_index = 255;
      }
    }
  }
}

static void CutSceneRigidFixUpExtra(void *gscene, CUT_SCENE_LOAD *scene) {
  CUT_LOAD_RIGID_SYSTEM *system = scene->rigid_system;
  nuhspecial_s handle;
  i32 i;
  if (gscene != 0) {
    for (i = 0; i < system->count; ++i) {
      CUT_LOAD_RIGID *rigid = &system->rigids[i];
      if ((rigid->flags & CUTRIGID_FOUND) == 0) {
        if (NuSpecialFind((nugscn_s *)gscene, (nuhspecial_s *)&handle,
                          rigid->name, 1) != 0) {
          rigid->flags |= CUTRIGID_FOUND;
          rigid->scene = handle.scene;
          if (handle.display_special != NULL) {
            rigid->special = handle.display_special;
          } else {
            rigid->special = handle.special;
          }
        } else {
          Unk_006c8d40(rigid->name);
        }
      }
    }
  }
}

static int FUN_006cb1e0(cut_scene_load_s *obj, int dir) {
  cut_load_rigid_system_s *sys = obj->rigid_system;
  int n = 0;
  for (int i = 0; i < sys->count; i++) {
    CUT_LOAD_RIGID *e = &sys->rigids[i];
    if ((e->flags & 4) == 0) {
      char *v = e->name;
      if (dir >= 0) {
        Unk_006c9030(v);
      } else {
        Unk_006c8d40(v);
      }
      n++;
    }
  }
  return n;
}
void NuGCutRigidForceInstanced(CUT_SCENE_LOAD *scene) {
  CUT_LOAD_RIGID_SYSTEM *system = scene->rigid_system;
  if (system != NULL) {
    for (i32 i = 0; i < system->count; i++) {
      CUT_LOAD_RIGID *rigid = &system->rigids[i];
      rigid->flags |= CUTRIGID_INSTANCED;
    }
  }
}

struct CutRigAni3Ref {
  char pad0[0x30];
  nuvec_s translation;
  char pad1[0x10];
  CutLocAni3View *animation;
};
static CUT_LOAD_RIGID_INSTANCE_SYSTEM *FUN_006cb260(CUT_SCENE_LOAD *scene,
                                                    VARIPTR *buffer,
                                                    nugscn_s *gscene,
                                                    i32 forced) {
  CUT_LOAD_RIGID_SYSTEM *system = scene->rigid_system;
  CUT_LOAD_RIGID_INSTANCE_SYSTEM *instance = NULL;
  i32 i;
  if (system != NULL && system->count != 0) {
    if (buffer != NULL) {
      buffer->addr = (buffer->addr + 15) & ~15;
      instance = (CUT_LOAD_RIGID_INSTANCE_SYSTEM *)buffer->void_ptr;
      buffer->addr += 4;
      instance->rigids = NULL;
      buffer->addr = (buffer->addr + 15) & ~15;
      instance->rigids = (CUT_LOAD_RIGID_INSTANCE *)buffer->void_ptr;
      buffer->addr += system->count * 16;
      memset(instance->rigids, 0, system->count * 16);
    } else {
      instance = (CUT_LOAD_RIGID_INSTANCE_SYSTEM *)g_unk00ad7584->_AllocPool(
          4, 1, CUT_SOURCE_FILE, 0x12e3);
      instance->rigids = (CUT_LOAD_RIGID_INSTANCE *)g_unk00ad7584->_AllocPool(
          system->count * 16, 1, CUT_SOURCE_FILE, 0x12e4);
    }
    for (i = 0; i < system->count; ++i) {
      CUT_LOAD_RIGID *rigid = &system->rigids[i];
      CUT_LOAD_RIGID_INSTANCE *target = &instance->rigids[i];
      if (forced) {
        Unk_006c8d20();
      } else if (gscene != NULL && gscene != rigid->scene) {
        if (rigid->special != NULL) {
          target->special.scene = gscene;
          if (gscene->display_list != NULL) {
            target->special.display_special =
                &gscene->display_list
                     ->specials[(NUDISPLAYSPECIAL *)rigid->special -
                                rigid->scene->display_list->specials];
            target->special.special = NULL;
          } else {
            target->special.special =
                &gscene->specials[(nuspecial_s *)rigid->special -
                                  rigid->scene->specials];
            target->special.display_special = NULL;
          }
          if (rigid->flags & CUTRIGID_INSTANCED) {
            target->visible = rigid->flags & CUTRIGID_VISIBLE;
          }
        } else {
          Unk_006c8d40(rigid->name);
        }
      } else {
        nugscn_s *owner = rigid->scene;
        target->special.scene = owner;
        if (owner != NULL && owner->display_list != NULL) {
          target->special.special = NULL;
          target->special.display_special = (NUDISPLAYSPECIAL *)rigid->special;
        } else {
          target->special.special = (nuspecial_s *)rigid->special;
          target->special.display_special = NULL;
        }
      }
    }
  }
  return instance;
}

void Unk_006cb430(void) {}

void PCCutRigidAni3(CutRigAni3Ref *rigid, f32 frame, numtx_s *matrix) {
  f32 *values =
      NuAnimCurveExtractAllNodeCurves_3(rigid->animation, 0, frame, 0);
  u32 flags = rigid->animation->node_flags[0];
  nuvec_s translation;
  nuvec_s scale;
  nuvec_s rotation;
  if (flags & 1) {
    CutAngVec3 angle;
    rotation.x = values[3];
    rotation.y = values[4];
    rotation.z = values[5];
    angle.x = (i32)(rotation.x * (f64)10430.378f);
    angle.y = (i32)(rotation.y * (f64)10430.378f);
    angle.z = (i32)(rotation.z * (f64)10430.378f);
    NuMtxSetRotateXYZUnk(matrix, &angle);
  } else {
    NuMtxSetIdentity(matrix);
  }
  if (flags & 8) {
    scale.x = values[6];
    scale.y = values[7];
    scale.z = values[8];
    NuMtxPreScale(matrix, &scale);
  }
  translation.x = values[0];
  translation.y = values[1];
  translation.z = values[2];
  NuMtxTranslate(matrix, &translation);
  matrix->m02 = -matrix->m02;
  matrix->m12 = -matrix->m12;
  matrix->m20 = -matrix->m20;
  matrix->m21 = -matrix->m21;
  matrix->m23 = -matrix->m23;
  matrix->m32 = -matrix->m32;
  NuMtxTranslate(matrix, &rigid->translation);
}

void NuGCutRigidCalcMtx(CUT_LOAD_RIGID *rigid, f32 frame, NUMTX *matrix) {
  NUANIM_TIME2 time;
  DWA_CURVE_CELL *curves;
  i8 *types;
  u8 flags;
  NUVEC translation;
  NUVEC scale;
  if (rigid->animation != NULL) {
    if ((rigid->animation->prefix.header.magic & 0xffffff00) == 0x414e4900) {
      PCCutRigidAni3((CutRigAni3Ref *)rigid, frame, matrix);
      return;
    }
    types = rigid->animation->prefix.curve_types;
    curves = rigid->animation->prefix.curves;
    flags = rigid->animation->node_flags[0];
    NuAnimData2CalcTime(&rigid->animation->prefix, frame, &time);
    if (flags & 1) {
      f32 rx = types[3] == 0
                   ? curves[3].constant
                   : NuAnimCurve2CalcValEx(&curves[3], &time, (types)[3]);
      f32 ry = types[4] == 0
                   ? curves[4].constant
                   : NuAnimCurve2CalcValEx(&curves[4], &time, (types)[4]);
      f32 rz = types[5] == 0
                   ? curves[5].constant
                   : NuAnimCurve2CalcValEx(&curves[5], &time, (types)[5]);
      CutAngVec3 angle;
      angle.x = (i32)(rx * (f64)10430.378f);
      angle.y = (i32)(ry * (f64)10430.378f);
      angle.z = (i32)(rz * (f64)10430.378f);
      NuMtxSetRotateXYZUnk(matrix, &angle);
    } else {
      NuMtxSetIdentity(matrix);
    }
    if (flags & 8) {
      scale.x = types[6] == 0
                    ? curves[6].constant
                    : NuAnimCurve2CalcValEx(&curves[6], &time, (types)[6]);
      scale.y = types[7] == 0
                    ? curves[7].constant
                    : NuAnimCurve2CalcValEx(&curves[7], &time, (types)[7]);
      scale.z = types[8] == 0
                    ? curves[8].constant
                    : NuAnimCurve2CalcValEx(&curves[8], &time, (types)[8]);
      NuMtxPreScale(matrix, &scale);
    }
    translation.x = types[0] == 0
                        ? curves[0].constant
                        : NuAnimCurve2CalcValEx(&curves[0], &time, (types)[0]);
    translation.y = types[1] == 0
                        ? curves[1].constant
                        : NuAnimCurve2CalcValEx(&curves[1], &time, (types)[1]);
    translation.z = types[2] == 0
                        ? curves[2].constant
                        : NuAnimCurve2CalcValEx(&curves[2], &time, (types)[2]);
    NuMtxTranslate(matrix, &translation);
    matrix->m02 = -matrix->m02;
    matrix->m12 = -matrix->m12;
    matrix->m20 = -matrix->m20;
    matrix->m21 = -matrix->m21;
    matrix->m23 = -matrix->m23;
    matrix->m32 = -matrix->m32;
    NuMtxTranslate(matrix, (NUVEC *)&rigid->matrix.m30);
  } else {
    *matrix = rigid->matrix;
  }
}
extern "C" void NuSpecialSetVisibility(void *special, i32 visible);
void NuSpecialSetDrawMtx(nuhspecial_s *special_, numtx_s *mtx);
static __forceinline void
CutSceneRigidSysReset(CUT_LOAD_RIGID_INSTANCE_SYSTEM *states,
                      CUT_LOAD_RIGID_SYSTEM *system) {
  u32 i;
  for (i = 0; i < system->count; ++i) {
    CUT_LOAD_RIGID *rigid = &system->rigids[i];
    CUT_LOAD_RIGID_INSTANCE *state = &states->rigids[i];
    state->state_index = 0;
    if ((rigid->flags & CUTRIGID_FOUND) != 0) {
      if ((rigid->flags & CUTRIGID_INSTANCED) != 0) {
        state->visible = rigid->flags & CUTRIGID_VISIBLE;
      } else {
        if ((rigid->flags & CUTRIGID_VISIBLE) != 0) {
          NuSpecialSetVisibility(&state->special, 1);
        } else {
          NuSpecialSetVisibility(&state->special, 0);
        }
        NuSpecialSetDrawMtx(&state->special, &rigid->matrix);
      }
    }
  }
}

i32 instNuGCutSceneHasInstancedRigids(INSTNUGCUTSCENE *instance) {
  CUT_LOAD_RIGID_SYSTEM *system = instance->scene->rigid_system;
  i32 count = system->count;
  i32 i;
  for (i = 0; i < count; ++i) {
    if ((system->rigids[i].flags & CUTRIGID_FOUND) != 0 &&
        (system->rigids[i].flags & CUTRIGID_INSTANCED) != 0) {
      return 1;
    }
  }
  return 0;
}

static void FUN_006cb840(INSTNUGCUTSCENE *instance) {
  // The dead aligned local reproduces the original's and-esp,-16 frame.
  __declspec(align(16)) i32 pad;
  pad = 0;
  CutSceneRigidSysReset(instance->rigid_instance,
                        instance->scene->rigid_system);
}

static void CutSceneRigidSysStart(CUT_LOAD_RIGID_INSTANCE_SYSTEM *states,
                                  CUT_LOAD_RIGID_SYSTEM *system) {
  u32 i;
  for (i = 0; i < system->count; ++i) {
    CUT_LOAD_RIGID *rigid = &system->rigids[i];
    CUT_LOAD_RIGID_INSTANCE *state = &states->rigids[i];
    state->state_index = 0;
    if ((rigid->flags & CUTRIGID_FOUND) != 0 &&
        (rigid->flags & CUTRIGID_INSTANCED) != 0) {
      state->visible = rigid->flags & CUTRIGID_VISIBLE;
    }
  }
}

i32 instNuGCutGetNextRigidInfo(INSTNUGCUTSCENE *instance, f32 frame, i32 index,
                               NUMTX *matrix, nuhspecial_s *special) {
  CUT_LOAD_RIGID_SYSTEM *system = instance->scene->rigid_system;
  CUT_LOAD_RIGID *rigid;
  CUT_LOAD_RIGID_INSTANCE *object;
  if (system == NULL) {
    return 0;
  }
  if (index >= system->count) {
    return 0;
  }
  rigid = &system->rigids[index];
  object = &instance->rigid_instance->rigids[index];
  if ((rigid->flags & (CUTRIGID_INSTANCED | CUTRIGID_FOUND)) != 0) {
    NuGCutRigidCalcMtx(rigid, frame, matrix);
    if ((instance->flags_88 & 0x80) != 0) {
      NuMtxMul(matrix, matrix, &instance->matrix);
    }
    *special = object->special;
  }
  return index + 1;
}

static void CutCharacterFixPtrs(CUT_SCENE_LOAD *scene, i32 string_delta,
                                i32 relocation_delta, i32 mode) {
  CUT_LOAD_CHARACTER_SYSTEM *system;
  i32 i;
  if (scene->character_system != NULL) {
    system = (CUT_LOAD_CHARACTER_SYSTEM *)((u32)scene->character_system +
                                           string_delta);
    scene->character_system = system;
    system->characters =
        system->characters
            ? (CUT_LOAD_CHARACTER *)((u32)system->characters + string_delta)
            : NULL;
    if (system->characters != NULL) {
      for (i = 0; i < system->count; ++i) {
        CUT_LOAD_CHARACTER *character = &system->characters[i];
        if (character->name != NULL) {
          if (mode == 0) {
            character->name = scene->strings + (u32)character->name - 1;
          } else {
            character->name = (char *)((u32)character->name + string_delta);
          }
        }
        if (relocation_delta != 0) {
          if (character->animation != NULL) {
            character->animation = (NUANIMDATA2_SKELETAL *)FUN_0072c390(
                (struct AnimFixHdr0072c390 *)character->animation,
                relocation_delta, mode, 0);
          }
          if (character->face_animation != NULL) {
            character->face_animation = (ANI3_HEADER *)FUN_0072c390(
                (struct AnimFixHdr0072c390 *)character->face_animation,
                relocation_delta, mode, 0);
          }
          if (character->extra_animation != NULL) {
            character->extra_animation = (NUANIMDATA2 *)FUN_0072c390(
                (struct AnimFixHdr0072c390 *)character->extra_animation,
                relocation_delta, mode, 0);
          }
        }
      }
    }
    if ((scene->version & 0xff) >= 4) {
      scene->character_animations =
          scene->character_animations
              ? (CUT_LOAD_CHARACTER_ANIMATION
                     *)((u32)scene->character_animations + string_delta)
              : NULL;
      if (system->characters != NULL && scene->character_animations != NULL) {
        for (i = 0; i < system->count; ++i) {
          if (scene->character_animations[i].animation != NULL) {
            scene->character_animations[i].animation =
                (NUANIMDATA2_SKELETAL *)FUN_0072c390(
                    (struct AnimFixHdr0072c390 *)scene->character_animations[i]
                        .animation,
                    relocation_delta, mode, 0);
          }
        }
      }
    }
  }
}

typedef void (*EndCharEvalFn)(void *, void *, void *, void *, f32);
extern int nu_current_thread_id;

GCutsceneItemCallback g_cutsceneCallback_ad758c = {0};
GCutsceneItemCallback g_cutsceneCallback_ad7590 = {0};

typedef void (*CutCharacterCreateFn)(CUT_LOAD_CHARACTER *,
                                     CUT_LOAD_CHARACTER_INSTANCE *, VARIPTR *);

void __fastcall Unk_006cbb20(void *cs) {
  if (g_cutsceneCallback_ad759c != 0)
    g_cutsceneCallback_ad759c(cs);
}

void __fastcall Unk_006cbb30(void *cs) {
  if (g_cutsceneCallback_ad75a0 != 0)
    g_cutsceneCallback_ad75a0(cs);
}

static CUT_LOAD_CHARACTER_INSTANCE_SYSTEM *FUN_006cbb40(CUT_SCENE_LOAD *scene,
                                                        VARIPTR *buffer) {
  CUT_LOAD_CHARACTER_SYSTEM *system = scene->character_system;
  CUT_LOAD_CHARACTER_INSTANCE_SYSTEM *instance = NULL;
  i32 i;
  if (system != NULL && system->count != 0) {
    if (buffer != NULL) {
      buffer->addr = (buffer->addr + 15) & ~15;
      instance = (CUT_LOAD_CHARACTER_INSTANCE_SYSTEM *)buffer->void_ptr;
      buffer->addr += 4;
      instance->characters = NULL;
      buffer->addr = (buffer->addr + 15) & ~15;
      instance->characters = (CUT_LOAD_CHARACTER_INSTANCE *)buffer->void_ptr;
      buffer->addr += system->count * 24;
      memset(instance->characters, 0, system->count * 24);
    } else {
      instance =
          (CUT_LOAD_CHARACTER_INSTANCE_SYSTEM *)g_unk00ad7584->_AllocPool(
              4, 1, CUT_SOURCE_FILE, 0x1626);
      instance->characters =
          (CUT_LOAD_CHARACTER_INSTANCE *)g_unk00ad7584->_AllocPool(
              system->count * 24, 1, CUT_SOURCE_FILE, 0x1627);
    }
    for (i = 0; i < system->count; ++i) {
      CUT_LOAD_CHARACTER *character = &system->characters[i];
      CUT_LOAD_CHARACTER_INSTANCE *target = &instance->characters[i];
      target->animation_a = 255;
      target->current_animation = 255;
      if (character->flags & 2) {
        if (g_cutsceneCallback_ad75a8 != NULL) {
          ((CutCharacterCreateFn)g_cutsceneCallback_ad75a8)(character, target,
                                                            buffer);
        }
      } else {
        target->model = character->model;
      }
    }
  }
  return instance;
}

static void CutSceneDestroyCharactersPC(instnugcutscene_s *instance) {
  cut_load_character_system_s *system = instance->scene->character_system;
  CUT_LOAD_CHARACTER_INSTANCE_SYSTEM *characters = instance->character_instance;
  i32 i;
  if (system != 0 && system->count != 0) {
    for (i = 0; i < system->count; ++i) {
      CUT_LOAD_CHARACTER_INSTANCE *state = &characters->characters[i];
      cut_load_character_s *character = &system->characters[i];
      if ((character->flags & 2) != 0 &&
          (*(void (*(*))(void *character,
                         void *state))&NuCutSceneCharacterDestroyData) != 0) {
        (*(void (*(*))(void *character,
                       void *state))&NuCutSceneCharacterDestroyData)(character,
                                                                     state);
      }
    }
  }
}

static void GCutsceneFireItemCallback2(instnugcutscene_s *cs, float t,
                                       void *user) {
  instnugcutscene_s *c = cs;
  void *u = user;
  if (g_cutsceneCallback_ad758c) {
    CUT_LOAD_CHARACTER_SYSTEM *seq = c->scene->character_system;
    for (int i = 0; i < seq->count; i++)
      g_cutsceneCallback_ad758c(i, c, t, u);
  }
}

// Original hoists the ebx/ebp arg loads above the g_cb test; every shape
// tried sinks them below it. Static twin with cs in ebx: 0x006cbcd0 (its
// callers past 0x006d1000 prove gcutscn.cpp extends at least that far).
static void GCutsceneFireItemCallback(instnugcutscene_s *cs, float t,
                                      void *user) {
  if (g_cutsceneCallback_ad7590) {
    CUT_LOAD_CHARACTER_SYSTEM *seq = cs->scene->character_system;
    for (int i = 0; i < seq->count; i++)
      g_cutsceneCallback_ad7590(i, cs, t, user);
  }
}

void CutSceneEndCharactersPC(instnugcutscene_s *owner, f32 frame) {
  instnugcutscene_s *instance = owner;
  cut_scene_load_s *scene = instance->scene;
  cut_load_character_system_s *system = scene->character_system;
  cut_load_character_instance_system_s *characters =
      instance->character_instance;
  i32 i;
  for (i = 0; i < system->count; ++i) {
    cut_load_character_s *source = &system->characters[i];
    cut_load_character_instance_s *character = &characters->characters[i];
    if (character->model != 0) {
      if ((source->flags & 2) == 0 &&
          (EndCharEvalFn)g_cutsceneCallback_ad7598 != 0) {
        ((EndCharEvalFn)g_cutsceneCallback_ad7598)(owner, scene, character,
                                                   source, frame);
      }
      if (*(volatile int *)&nu_current_thread_id == 0 &&
          (*(void (*(*))(void *, void *))&NuCutSceneCharacterRelease) != 0) {
        (*(void (*(*))(void *, void *))&NuCutSceneCharacterRelease)(character,
                                                                    source);
      }
    }
  }
}

static void CutSceneReleaseInstanceCharacters(instnugcutscene_s *instance) {
  cut_load_character_system_s *system = instance->scene->character_system;
  cut_load_character_instance_system_s *states = instance->character_instance;
  i32 i;
  for (i = 0; i < system->count; ++i) {
    CUT_LOAD_CHARACTER_INSTANCE *state = &states->characters[i];
    if (state->model != 0 &&
        (*(void (*(*))(void *, void *))&NuCutSceneCharacterRelease) != 0) {
      (*(void (*(*))(void *, void *))&NuCutSceneCharacterRelease)(
          state, &system->characters[i]);
    }
  }
}
struct Ani3CurveView {
  char pad0[0x2c];
  i16 *curve_types;
};

i32 PCCutAni3CurveInteger(Ani3CurveView *animation, f32 *values, i32 index) {
  if (animation->curve_types[index] != 10) {
    return (i32)(values[index] < 0.0f ? values[index] - 0.5
                                      : values[index] + 0.5);
  }
  i32 raw;
  memcpy(&raw, &values[index], sizeof(raw));
  return raw;
}

void NuMtxPreScaleVU0(numtx_s *m, nuvec_s *s);

void PCCutCharacterAni3(CUT_CHARACTER_ANIMATION *character, f32 frame,
                        NUMTX *matrix, i32 *visible, u32 *animation_index,
                        f32 *animation_rate, f32 *blend_time, f32 *start_frame,
                        i32 *layer_mask) {
  ANI3_HEADER *animation = character->animation;
  f32 *values = NuAnimCurveExtractAllNodeCurves_3(animation, 0, frame, NULL);
  u32 flags = animation->node_flags[0];
  NUVEC scale;
  CutAngVec3 angle;
  if (animation->curve_count > 6) {
    *visible = (i32)(values[6] < 0.0f ? values[6] - 0.5 : values[6] + 0.5);
  } else {
    *visible = character->flags & 1;
  }
  if (animation_index != NULL) {
    if (animation->curve_count > 7) {
      *(i32 *)animation_index =
          (i32)(values[7] < 0.0f ? values[7] - 0.5 : values[7] + 0.5);
    } else {
      *animation_index = character->animation_index;
    }
    if (start_frame != NULL) {
      if (*animation_index != 0 && *animation_index != 255) {
        if (animation->curve_count > 10) {
          *start_frame = values[10];
        } else {
          *start_frame = character->start_frame;
        }
      } else {
        *start_frame = 0.0f;
      }
    }
  } else if (start_frame != NULL) {
    *start_frame = 0.0f;
  }
  if (*visible == 0) {
    return;
  }
  if (layer_mask != NULL) {
    if (animation->curve_count > 11) {
      *layer_mask =
          PCCutAni3CurveInteger((Ani3CurveView *)animation, values, 11);
    } else {
      *layer_mask = -1;
    }
  }
  if (flags & 1) {
    angle.x = (i32)(values[3] * (f64)10430.378f);
    angle.y = (i32)(values[4] * (f64)10430.378f);
    angle.z = (i32)(values[5] * (f64)10430.378f);
    NuMtxSetRotateXYZUnk(matrix, &angle);
  } else {
    NuMtxSetIdentity(matrix);
  }
  scale = NuMtxGetScale(&character->base_matrix);
  NuMtxPreScaleVU0(matrix, &scale);
  NuMtxTranslate(matrix, (NUVEC *)values);
  matrix->m02 = -matrix->m02;
  matrix->m12 = -matrix->m12;
  matrix->m20 = -matrix->m20;
  matrix->m21 = -matrix->m21;
  matrix->m23 = -matrix->m23;
  matrix->m32 = -matrix->m32;
  if (animation_rate != NULL) {
    if (animation->curve_count > 9) {
      *animation_rate = values[9];
    } else {
      *animation_rate = character->animation_rate;
    }
  }
  if (blend_time != NULL) {
    if (animation->curve_count > 8) {
      *blend_time = values[8];
    } else {
      *blend_time = character->blend_time;
    }
  }
}

void NuGCutCharAnimProcess(CUT_LOAD_CHARACTER *character, f32 frame,
                           NUMTX *matrix, i32 *visible, u32 *animation_index,
                           f32 *animation_rate, f32 *blend_time,
                           f32 *start_frame, i32 *layer_mask) {
  NUANIM_TIME2 time;
  DWA_CURVE_CELL *curves;
  i8 *types;
  i32 flags;
  nuvec_s scale;
  NUVEC translation;
  CutAngVec3 angle;
  if (character->animation != NULL) {
    if ((character->animation->prefix.header.magic & 0xffffff00) ==
        0x414e4900) {
      PCCutCharacterAni3((CUT_CHARACTER_ANIMATION *)character, frame, matrix,
                         visible, animation_index, animation_rate, blend_time,
                         start_frame, layer_mask);
      return;
    }
    NuAnimData2CalcTime(&character->animation->prefix, frame, &time);
    curves = character->animation->prefix.curves;
    types = character->animation->prefix.curve_types;
    flags = character->animation->node_flags[0];
    if (character->animation->prefix.curve_count > 6) {
      f32 value = types[6] == 0
                      ? curves[6].constant
                      : NuAnimCurve2CalcValEx(&curves[6], &time, (types)[6]);
      *visible = (i32)value;
    } else {
      *visible = character->flags & 1;
    }
    if (animation_index != NULL) {
      if (character->animation->prefix.curve_count > 7) {
        f32 value = types[7] == 0
                        ? curves[7].constant
                        : NuAnimCurve2CalcValEx(&curves[7], &time, (types)[7]);
        if (value < 0.0f) {
          *animation_index = 255;
        } else {
          *animation_index = (i32)value;
        }
      } else {
        *animation_index = character->animation_index;
      }
      if (start_frame != NULL) {
        if (*animation_index == 0 || *animation_index == 255) {
          *start_frame = 0.0f;
        } else if (character->animation->prefix.curve_count > 10) {
          f32 value = types[10] == 0 ? curves[10].constant
                                     : NuAnimCurve2CalcValEx(&curves[10], &time,
                                                             (types)[10]);
          *start_frame = value;
        } else {
          *start_frame = character->start_frame;
        }
      }
    } else if (start_frame != NULL) {
      *start_frame = 0.0f;
    }
    if (*visible == 0) {
      return;
    }
    if (layer_mask != NULL) {
      if (character->animation->prefix.curve_count > 11) {
        f32 value = types[11] == 0 ? curves[11].constant
                                   : NuAnimCurve2CalcValEx(&curves[11], &time,
                                                           (types)[11]);
        *layer_mask = (i32)value;
      } else {
        *layer_mask = -1;
      }
    }
    if (flags & 1) {
      NUVEC rotation;
      rotation.x = types[3] == 0
                       ? curves[3].constant
                       : NuAnimCurve2CalcValEx(&curves[3], &time, (types)[3]);
      rotation.y = types[4] == 0
                       ? curves[4].constant
                       : NuAnimCurve2CalcValEx(&curves[4], &time, (types)[4]);
      rotation.z = types[5] == 0
                       ? curves[5].constant
                       : NuAnimCurve2CalcValEx(&curves[5], &time, (types)[5]);
      angle.x = (i32)(rotation.x * (f64)10430.378f);
      angle.y = (i32)(rotation.y * (f64)10430.378f);
      angle.z = (i32)(rotation.z * (f64)10430.378f);
      NuMtxSetRotateXYZUnk(matrix, &angle);
    } else {
      NuMtxSetIdentity(matrix);
    }
    translation.x = types[0] == 0
                        ? curves[0].constant
                        : NuAnimCurve2CalcValEx(&curves[0], &time, (types)[0]);
    translation.y = types[1] == 0
                        ? curves[1].constant
                        : NuAnimCurve2CalcValEx(&curves[1], &time, (types)[1]);
    translation.z = types[2] == 0
                        ? curves[2].constant
                        : NuAnimCurve2CalcValEx(&curves[2], &time, (types)[2]);
    NuMtxTranslate(matrix, &translation);
    matrix->m02 = -matrix->m02;
    matrix->m12 = -matrix->m12;
    matrix->m20 = -matrix->m20;
    matrix->m21 = -matrix->m21;
    matrix->m23 = -matrix->m23;
    matrix->m32 = -matrix->m32;
    scale = NuMtxGetScale(&character->matrix);
    NuMtxPreScale(matrix, &scale);
    if (animation_rate != NULL) {
      if (character->animation->prefix.curve_count > 9) {
        f32 value = types[9] == 0
                        ? curves[9].constant
                        : NuAnimCurve2CalcValEx(&curves[9], &time, (types)[9]);
        *animation_rate = value;
      } else {
        *animation_rate = character->animation_rate;
      }
    }
    if (blend_time != NULL) {
      if (character->animation->prefix.curve_count > 8) {
        f32 value = types[8] == 0
                        ? curves[8].constant
                        : NuAnimCurve2CalcValEx(&curves[8], &time, (types)[8]);
        *blend_time = value;
      } else {
        *blend_time = character->blend_time;
      }
    }
  } else {
    *visible = character->flags & 1;
    if (animation_index != NULL) {
      *animation_index = character->animation_index;
    }
    *matrix = character->matrix;
    if (animation_rate != NULL) {
      *animation_rate = character->animation_rate;
    }
    if (blend_time != NULL) {
      *blend_time = character->blend_time;
    }
  }
}

void Unk_006cc600(i32 value) { (*(i32 *)&NuCutSceneGetHGObj) = value; }

void Unk_006cc610(i32 value) { (*(i32 *)&g_cutsceneCallback_ad758c) = value; }

void GCutsceneSetCallback_ad7590(GCutsceneItemCallback fn) {
  g_cutsceneCallback_ad7590 = fn;
}

void GCutsceneSetCallback_ad7598(GCutsceneCallback fn) {
  g_cutsceneCallback_ad7598 = fn;
}

void Unk_006cc640(i32 value) { (*(i32 *)&NuCutSceneCharacterRelease) = value; }

void GCutsceneSetCallback_ad759c(GCutsceneCallback fn) {
  g_cutsceneCallback_ad759c = fn;
}

void GCutsceneSetCallback_ad75a0(GCutsceneCallback fn) {
  g_cutsceneCallback_ad75a0 = fn;
}

void GCutsceneSetCallback_ad75a4(GCutsceneCallback fn) {
  g_cutsceneCallback_ad75a4 = fn;
}

void GCutsceneSetCallback_ad75a8(GCutsceneCallback fn) {
  g_cutsceneCallback_ad75a8 = fn;
}

void Unk_006cc690(i32 value) { NuCutSceneCharacterDestroyData = value; }

void Unk_006cc6a0(i32 value) { g_unk00ad75b0 = value; }

void Unk_006cc6b0(i32 value) { (*(i32 *)&NuCutSceneRequestSFX) = value; }

void Unk_006cc6c0(void (*update)(CUT_LOAD_LOCATOR_SYSTEM *,
                                 CUT_LOAD_LOCATOR_INSTANCE *,
                                 CUT_LOAD_LOCATOR *, f32, NUMTX *, i32)) {
  NuCutSceneSFXUpdate = update;
}

void Unk_006cc6d0(i32 value) { g_unk00ad75c0 = value; }

void GCutsceneSetCallback_ad75b4(GCutsceneCallback fn) {
  g_cutsceneCallback_ad75b4 = fn;
}

static void CutTriggerFixPtrs(CUT_SCENE_LOAD *scene, i32 string_delta) {
  CUT_LOAD_TRIGGER_SYSTEM *system = scene->trigger_system;
  i32 i;
  if (system != NULL) {
    system = (CUT_LOAD_TRIGGER_SYSTEM *)((u32)system + string_delta);
    scene->trigger_system = system;
    system->events =
        system->events
            ? (CUT_LOAD_TRIGGER_EVENT *)((u32)system->events + string_delta)
            : NULL;
    if (system->events != NULL) {
      for (i = 0; i < system->count; ++i) {
        CUT_LOAD_TRIGGER_EVENT *event = &system->events[i];
        event->name =
            event->name ? (char *)((u32)event->name + string_delta) : NULL;
        event->state_animation =
            StateAnimFixPtrs(event->state_animation, string_delta);
      }
    }
  }
}
static void CutSceneTriggerFixUp(CUT_SCENE_LOAD *scene,
                                 CUT_LOAD_TRIGGER_OWNER *owner) {
  CUT_LOAD_TRIGGER_SYSTEM *system = scene->trigger_system;
  i32 i;
  i32 j;
  for (i = 0; i < system->count; ++i) {
    CUT_LOAD_TRIGGER_EVENT *event = &system->events[i];
    for (j = 0; j < owner->count; ++j) {
      event->index = -1;
      if (NuStrICmp(event->name, owner->entries[j].name) == 0) {
        event->index = (i16)j;
        break;
      }
    }
    if (event->index == -1) {
      Unk_006c8d20(event->name);
    }
  }
}

struct TfAnim;
i32 StateAnimEvaluate(TfAnim *a, u8 *idx, u8 *value, f32 t);

static cut_load_trigger_instance_s *Unk006cc7f0(cut_scene_load_s *self,
                                                u8 **arena, i32 a) {
  i32 n = self->trigger_system->count;
  cut_load_trigger_instance_s *o;
  if (arena) {
    o = (cut_load_trigger_instance_s *)(((u32)*arena + 0xf) & 0xfffffff0);
    *arena = (u8 *)o + 8;
    memset(o, 0, sizeof(*o));
    o->owner = (CUT_LOAD_TRIGGER_OWNER *)a;
    o->states = (CUT_LOAD_TRIGGER_STATE *)*arena;
    *arena += n * 4;
    memset(o->states, 0, n * 4);
    return o;
  }
  o = (cut_load_trigger_instance_s *)g_unk00ad7584->_AllocPool(
      8, 1, CUT_SOURCE_FILE, 0x18e3);
  o->owner = (CUT_LOAD_TRIGGER_OWNER *)a;
  o->states = (CUT_LOAD_TRIGGER_STATE *)g_unk00ad7584->_AllocPool(
      n * 4, 1, CUT_SOURCE_FILE, 0x18e5);
  return o;
}
static void CutSceneTriggerSysUpdate(INSTNUGCUTSCENE *instance, f32 frame) {
  CUT_LOAD_TRIGGER_INSTANCE *states = instance->trigger_instance;
  CUT_LOAD_TRIGGER_SYSTEM *system = instance->scene->trigger_system;
  i32 i;
  for (i = 0; i < system->count; ++i) {
    CUT_LOAD_TRIGGER_EVENT *event = &system->events[i];
    u8 value;
    if (event->state_animation != NULL) {
      CUT_LOAD_TRIGGER_STATE *state = &states->states[i];
      if (StateAnimEvaluate((TfAnim *)event->state_animation,
                            &state->state_index, &value, frame) != 0) {
        if (value != 0) {
          states->owner->trigger_states[event->index].flags |= 1;
        } else {
          states->owner->trigger_states[event->index].flags &= ~1;
        }
      }
    }
  }
}
static void CutTriggerSysStart(instnugcutscene_s *instance) {
  cut_load_trigger_instance_s *states = instance->trigger_instance;
  cut_load_trigger_system_s *system = instance->scene->trigger_system;
  i32 i;
  for (i = 0; i < system->count; ++i) {
    states->states[i].state_index = 0;
  }
}

static void CutSceneTriggerSysReset(instnugcutscene_s *instance) {
  cut_load_trigger_instance_s *states = instance->trigger_instance;
  cut_load_trigger_system_s *system = instance->scene->trigger_system;
  i32 i;
  for (i = 0; i < system->count; ++i) {
    cut_load_trigger_event_s *event = &system->events[i];
    u8 value;
    u8 *state = &states->states[i].state_index;
    *state = 0;
    if (StateAnimEvaluate((TfAnim *)event->state_animation, state, &value,
                          1.0f) != 0) {
      if (value != 0) {
        states->owner->trigger_states[event->index].flags |= 1;
      } else {
        states->owner->trigger_states[event->index].flags &= ~1;
      }
    }
  }
}
nuvec_s *NuSpecialGetPos(nuhspecial_s *sp);
int NuSpecialExistsFn(nuhspecial_s *sp);

// from saga-pc nu2api/cutscene_include.cpp
void instNuGCutSceneCalculateAverageCentre(INSTNUGCUTSCENE *instance,
                                           NUMTX *matrix, NUVEC *out) {
  f32 count = 0.0f;
  i32 i;
  out->x = 0.0f;
  out->y = 0.0f;
  out->z = 0.0f;
  if (instance == NULL || instance->scene == NULL ||
      instance->scene->rigid_system == NULL ||
      instance->rigid_instance->rigids == NULL) {
    return;
  }
  for (i = 0; i < instance->scene->rigid_system->count; ++i) {
    if (NuSpecialExistsFn(&instance->rigid_instance->rigids[i].special) != 0) {
      NUVEC *position =
          NuSpecialGetPos(&instance->rigid_instance->rigids[i].special);
      out->x += position->x;
      out->y += position->y;
      out->z += position->z;
      count += 1.0;
    }
  }
  if (count > 0.0f) {
    count = 1.0f / count;
    out->x *= count;
    out->y *= count;
    out->z *= count;
  }
  if (matrix != NULL) {
    NuVecMtxTransform(&instance->center, &instance->center, matrix);
  }
}

void instNuGCutSceneResetCleanUp(
    void *list_storage, void *cut_base, void *cut_end, void *inst_base,
    void *inst_end, INSTNUGCUTSCENE *(*get_inst)(void *),
    INSTNUGCUTSCENE *(*create_inst)(void *, CUT_SCENE_LOAD *, VARIPTR *),
    void (*inst_destroyed)(void *)) {
  g_Defrag_ad7538 = (CUT_CLEANUP_ENTRY *)(((u32)list_storage + 3) & ~3);
  g_Defrag_ad7500 = g_Defrag_ad7538;
  g_Defrag_ad7528 = cut_base;
  g_Defrag_ad7508 = cut_end;
  g_Defrag_ad752c = inst_base;
  g_Defrag_ad7524 = inst_end;
  g_Defrag_ad7530 = get_inst;
  g_Defrag_ad74f8 = create_inst;
  g_Defrag_ad753c = inst_destroyed;
  g_Defrag_ad75d8 = 0;
  if (list_storage == NULL || cut_base == NULL) {
    Unk_006c8d20();
  }
  if (get_inst == NULL || create_inst == NULL || inst_destroyed == NULL) {
    Unk_006c8d20();
  }
}

void instNuGCutSceneAddCleanUpItem(void *handle, i32 enabled) {
  INSTNUGCUTSCENE *instance = g_Defrag_ad7530(handle);
  CUT_CLEANUP_ENTRY *entry;
  if ((instance->flags_88 & 2) != 0) {
    Unk_006c8d20();
  }
  entry = g_Defrag_ad7538++;
  entry->handle = handle;
  entry->scene = instance->scene;
  entry->accumulated_duration = instance->accumulated_duration;
  entry->flags = enabled ? 7 : 0;
  ++g_Defrag_ad75d8;
}

struct PrimMtl;
void FUN_006f5b20(u32 a, u32 b, PrimMtl *c);
void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);
void NuPrimFlushCount(void);

void DisplayCutSceneMemory(void) {
  CUT_CLEANUP_ENTRY *entry;
  CUT_CLEANUP_ENTRY *end;
  INSTNUGCUTSCENE *instance;
  CUT_SCENE_LOAD *scene;
  f32 scale;
  f32 start_x;
  f32 end_x;
  if (g_Defrag_ad7508 == NULL || g_Defrag_ad75d8 == 0 ||
      g_Defrag_ad7528 == NULL) {
    return;
  }
  NuPrimPushCoordSystemInline(0);
  FUN_006f5b20(16, 5, NULL);
  if (g_Defrag_ad752c == NULL) {
    scale = 580.0 / (f32)((u32)g_Defrag_ad7508 - (u32)g_Defrag_ad7528);
    NuPrim2DAddCLR(0x40000080);
    NuPrim2DAddXYZ(30.0f, 206.0f, 0.0f);
    NuPrim2DAddCLR(0x40000080);
    NuPrim2DAddXYZ(610.0f, 210.0f, 0.0f);
    end = g_Defrag_ad7500 + g_Defrag_ad75d8;
    for (entry = g_Defrag_ad7500; entry < end; ++entry) {
      if ((entry->flags & 4) == 0) {
        continue;
      }
      instance = g_Defrag_ad7530(entry->handle);
      scene = instance->scene;
      start_x = ((u32)scene - (u32)g_Defrag_ad7528) * scale;
      end_x = ((u32)scene + scene->loaded_size - (u32)g_Defrag_ad7528) * scale;
      NuPrim2DAddCLR(0x40008080);
      start_x = (f32)(start_x + 30.0);
      NuPrim2DAddXYZ(start_x, 206.0f, 0.0f);
      NuPrim2DAddCLR(0x40008080);
      end_x = (f32)(end_x + 30.0);
      NuPrim2DAddXYZ(end_x, 210.0f, 0.0f);
      start_x = ((u32)instance - (u32)g_Defrag_ad7528) * scale;
      end_x =
          ((u32)instance + instance->allocation_size - (u32)g_Defrag_ad7528) *
          scale;
      NuPrim2DAddCLR(0x40800080);
      start_x = (f32)(start_x + 30.0);
      NuPrim2DAddXYZ(start_x, 206.0f, 0.0f);
      NuPrim2DAddCLR(0x40800080);
      end_x = (f32)(end_x + 30.0);
      NuPrim2DAddXYZ(end_x, 210.0f, 0.0f);
    }
  } else {
    scale = 580.0 / (f32)((u32)g_Defrag_ad7508 - (u32)g_Defrag_ad7528);
    NuPrim2DAddCLR(0x40000080);
    NuPrim2DAddXYZ(30.0f, 206.0f, 0.0f);
    NuPrim2DAddCLR(0x40000080);
    NuPrim2DAddXYZ(610.0f, 208.0f, 0.0f);
    end = g_Defrag_ad7500 + g_Defrag_ad75d8;
    for (entry = g_Defrag_ad7500; entry < end; ++entry) {
      if ((entry->flags & 4) == 0) {
        continue;
      }
      instance = g_Defrag_ad7530(entry->handle);
      scene = instance->scene;
      start_x = ((u32)scene - (u32)g_Defrag_ad7528) * scale;
      end_x = ((u32)scene + scene->loaded_size - (u32)g_Defrag_ad7528) * scale;
      NuPrim2DAddCLR(0x40008080);
      start_x = (f32)(start_x + 30.0);
      NuPrim2DAddXYZ(start_x, 206.0f, 0.0f);
      NuPrim2DAddCLR(0x40008080);
      end_x = (f32)(end_x + 30.0);
      NuPrim2DAddXYZ(end_x, 208.0f, 0.0f);
    }
    scale = 580.0 / (f32)((u32)g_Defrag_ad7524 - (u32)g_Defrag_ad752c);
    NuPrim2DAddCLR(0x40000060);
    NuPrim2DAddXYZ(30.0f, 209.0f, 0.0f);
    NuPrim2DAddCLR(0x40000060);
    NuPrim2DAddXYZ(610.0f, 211.0f, 0.0f);
    for (entry = g_Defrag_ad7500; entry < end; ++entry) {
      if ((entry->flags & 4) == 0) {
        continue;
      }
      instance = g_Defrag_ad7530(entry->handle);
      start_x = ((u32)instance - (u32)g_Defrag_ad752c) * scale;
      end_x =
          ((u32)instance + instance->allocation_size - (u32)g_Defrag_ad752c) *
          scale;
      NuPrim2DAddCLR(0x40800080);
      start_x = (f32)(start_x + 30.0);
      NuPrim2DAddXYZ(start_x, 209.0f, 0.0f);
      NuPrim2DAddCLR(0x40800080);
      end_x = (f32)(end_x + 30.0);
      NuPrim2DAddXYZ(end_x, 211.0f, 0.0f);
    }
  }
  NuPrimFlushCount();
  NuPrimPopCoordSystemInline();
}

struct Unk006cd140Trigger {
  u8 pad0;
  u8 character; // 0x1
  u8 pad2[0x10 - 2];
};
struct Unk006cd140Node {
  u8 pad0[0x41];
  u8 b41; // 0x41
  u8 pad42[0x50 - 0x42];
  Unk006cd140Trigger *triggers; // 0x50
};
struct Unk006cd140Scene {
  u8 pad0[0x168];
  i32 count; // 0x168
  u8 pad16c[0x17c - 0x16c];
  u8 *remap; // 0x17c
};

void FUN_006cd140(Unk006cd140Scene *scene, Unk006cd140Node *node, i32 index) {
  g_unk_029f400c = node->b41;
  if (g_unk_029f400c != 0) {
    g_unk_029f400d = 0;
    i32 character = node->triggers[index].character;
    if ((u32)character <= 0xfe) {
      i32 id = scene->remap[character];
      if (id >= 0 && id < scene->count) {
        g_unk_029f400d = (u8)id;
      }
    }
  }
}

void SetUnk029f400c(unsigned char a, unsigned char b) {
  g_unk_029f400c = a;
  g_unk_029f400d = b;
}

struct Unk006ce780Trigger {
  const char *name;
  unsigned char pad[0x34 - 4];
};

struct Unk006ce780Defs {
  unsigned char pad[8];
  int count;
  Unk006ce780Trigger *triggers;
};

struct Unk006ce780State {
  unsigned char b0, b1, b2, b3;
};

struct Unk006ce780 {
  unsigned char pad[8];
  Unk006ce780Defs *defs;
  Unk006ce780State *states;
};

union CutVariPtr {
  u32 addr;
  char *char_ptr;
  void *void_ptr;
};
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);
extern "C" int sprintf(char *, const char *, ...);

static CUT_SCRIPT_NODE *CutScriptNodeAlloc(i32 type, CutVariPtr *buffer,
                                           CUT_SCRIPT_NODE *prev,
                                           CUT_SCRIPT_NODE **head) {
  CUT_SCRIPT_NODE *node = NULL;
  buffer->addr = (buffer->addr + 0xf) & ~0xfU;
  switch (type) {
  case CUTSCRIPT_START:
    node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
    buffer->addr += 0xc;
    memset(node, 0, 0xc);
    break;
  case CUTSCRIPT_PLAY:
    node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
    buffer->addr += 0x10;
    memset(node, 0, 0x10);
    break;
  case CUTSCRIPT_CHAIN:
    node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
    buffer->addr += 0x10;
    memset(node, 0, 0x10);
    break;
  case CUTSCRIPT_REPEAT:
    node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
    buffer->addr += 0x10;
    memset(node, 0, 0x10);
    break;
  case CUTSCRIPT_RESET:
    node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
    buffer->addr += 0xc;
    memset(node, 0, 0xc);
    break;
  case CUTSCRIPT_SET_TRIGGER_FLAG:
    node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
    buffer->addr += 0x10;
    memset(node, 0, 0x10);
    break;
  case CUTSCRIPT_RESET_TRIGGER:
    node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
    buffer->addr += 0xc;
    memset(node, 0, 0xc);
    break;
  case CUTSCRIPT_SET_VISIBILITY:
    node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
    buffer->addr += 0x10;
    memset(node, 0, 0x10);
    break;
  case CUTSCRIPT_IF_PARAM:
    node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
    buffer->addr += 0x18;
    memset(node, 0, 0x18);
    break;
  case CUTSCRIPT_SET_PARAM:
    node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
    buffer->addr += 0x10;
    memset(node, 0, 0x10);
    break;
  case CUTSCRIPT_IF_TRIGGER_PULLED:
    node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
    buffer->addr += 0x14;
    memset(node, 0, 0x14);
    break;
  case CUTSCRIPT_ENABLE_TRIGGER:
    node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
    buffer->addr += 0xc;
    memset(node, 0, 0xc);
    break;
  case CUTSCRIPT_PAUSE:
    node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
    buffer->addr += 0xc;
    memset(node, 0, 0xc);
    break;
  case CUTSCRIPT_UNPAUSE:
    node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
    buffer->addr += 0xc;
    memset(node, 0, 0xc);
    break;
  case CUTSCRIPT_APP_COMMAND:
    node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
    buffer->addr += 0x10;
    memset(node, 0, 0x10);
    break;
  }
  node->type = type;
  if (prev != NULL) {
    prev->next = node;
  } else {
    *head = node;
  }
  return node;
}

CUT_SCRIPT_NODE *NuScriptLoadCommands(NUFPAR *fp, CutVariPtr *buffer,
                                      i32 unused) {
  CUT_SCRIPT_NODE *head = NULL;
  CUT_SCRIPT_NODE *prev = NULL;
  CUT_SCRIPT_NODE *node;
  while (NuFParGetLine(fp) != 0) {
    NuFParGetWord(fp);
    if (NuStrICmp(fp->word_buf, "ENDSCRIPT") == 0) {
      break;
    }
    if (NuStrICmp(fp->word_buf, "STARTCUTSCENEINST") == 0) {
      node = CutScriptNodeAlloc(CUTSCRIPT_START, buffer, prev, &head);
      prev = node;
      NuFParGetWord(fp);
      node->a.name = buffer->char_ptr;
      buffer->addr += strlen(fp->word_buf) + 1;
      sprintf(node->a.name, fp->word_buf);
    } else if (NuStrICmp(fp->word_buf, "PLAYCUTSCENEINST") == 0) {
      node = CutScriptNodeAlloc(CUTSCRIPT_PLAY, buffer, prev, &head);
      prev = node;
      NuFParGetWord(fp);
      node->a.name = buffer->char_ptr;
      buffer->addr += strlen(fp->word_buf) + 1;
      sprintf(node->a.name, fp->word_buf);
      NuFParGetWord(fp);
      if (NuStrICmp(fp->word_buf, "forward") == 0) {
        node->b.value = 1;
      } else if (NuStrICmp(fp->word_buf, "backward") == 0) {
        node->b.value = 0;
      } else {
        Unk_006c8d40();
      }
    } else if (NuStrICmp(fp->word_buf, "CHAINCUTSCENEINST") == 0) {
      node = CutScriptNodeAlloc(CUTSCRIPT_CHAIN, buffer, prev, &head);
      prev = node;
      NuFParGetWord(fp);
      node->a.name = buffer->char_ptr;
      buffer->addr += strlen(fp->word_buf) + 1;
      sprintf(node->a.name, fp->word_buf);
      NuFParGetWord(fp);
      node->b.name = buffer->char_ptr;
      buffer->addr += strlen(fp->word_buf) + 1;
      sprintf(node->b.name, fp->word_buf);
    } else if (NuStrICmp(fp->word_buf, "REPEATCUTSCENEINST") == 0) {
      node = CutScriptNodeAlloc(CUTSCRIPT_REPEAT, buffer, prev, &head);
      prev = node;
      NuFParGetWord(fp);
      node->a.name = buffer->char_ptr;
      buffer->addr += strlen(fp->word_buf) + 1;
      sprintf(node->a.name, fp->word_buf);
      node->b.value = NuFParGetInt(fp);
    } else if (NuStrICmp(fp->word_buf, "RESETCUTSCENEINST") == 0) {
      node = CutScriptNodeAlloc(CUTSCRIPT_RESET, buffer, prev, &head);
      prev = node;
      NuFParGetWord(fp);
      node->a.name = buffer->char_ptr;
      buffer->addr += strlen(fp->word_buf) + 1;
      sprintf(node->a.name, fp->word_buf);
    } else if (NuStrICmp(fp->word_buf, "PAUSECUTSCENEINST") == 0) {
      node = CutScriptNodeAlloc(CUTSCRIPT_PAUSE, buffer, prev, &head);
      prev = node;
      NuFParGetWord(fp);
      node->a.name = buffer->char_ptr;
      buffer->addr += strlen(fp->word_buf) + 1;
      sprintf(node->a.name, fp->word_buf);
    } else if (NuStrICmp(fp->word_buf, "UNPAUSECUTSCENEINST") == 0) {
      node = CutScriptNodeAlloc(CUTSCRIPT_UNPAUSE, buffer, prev, &head);
      prev = node;
      NuFParGetWord(fp);
      node->a.name = buffer->char_ptr;
      buffer->addr += strlen(fp->word_buf) + 1;
      sprintf(node->a.name, fp->word_buf);
    } else if (NuStrICmp(fp->word_buf, "SETTRIGGERFLAG") == 0) {
      node =
          CutScriptNodeAlloc(CUTSCRIPT_SET_TRIGGER_FLAG, buffer, prev, &head);
      prev = node;
      node->a.bytes[0] = (u8)NuFParGetInt(fp);
      NuFParGetWord(fp);
      node->b.name = buffer->char_ptr;
      buffer->addr += strlen(fp->word_buf) + 1;
      sprintf(node->b.name, fp->word_buf);
      NuFParGetWord(fp);
      node->a.bytes[1] = NuStrICmp(fp->word_buf, "ON") == 0;
    } else if (NuStrICmp(fp->word_buf, "RESETTRIGGER") == 0) {
      node = CutScriptNodeAlloc(CUTSCRIPT_RESET_TRIGGER, buffer, prev, &head);
      prev = node;
      NuFParGetWord(fp);
      node->a.name = buffer->char_ptr;
      buffer->addr += strlen(fp->word_buf) + 1;
      sprintf(node->a.name, fp->word_buf);
    } else if (NuStrICmp(fp->word_buf, "SETVISIBILITY") == 0) {
      node = CutScriptNodeAlloc(CUTSCRIPT_SET_VISIBILITY, buffer, prev, &head);
      prev = node;
      NuFParGetWord(fp);
      node->b.name = buffer->char_ptr;
      buffer->addr += strlen(fp->word_buf) + 1;
      sprintf(node->b.name, fp->word_buf);
      NuFParGetWord(fp);
      node->a.bytes[0] = NuStrICmp(fp->word_buf, "ON") == 0;
    } else if (NuStrICmp(fp->word_buf, "IFPARAM") == 0) {
      node = CutScriptNodeAlloc(CUTSCRIPT_IF_PARAM, buffer, prev, &head);
      prev = node;
      node->a.param = NuFParGetInt(fp);
      node->b.value = NuFParGetInt(fp);
      node->c = NuScriptLoadCommands(fp, buffer, unused);
      if (NuStrICmp(fp->word_buf, "ELSE") == 0) {
        node->d = NuScriptLoadCommands(fp, buffer, unused);
      }
    } else if (NuStrICmp(fp->word_buf, "SETPARAM") == 0) {
      node = CutScriptNodeAlloc(CUTSCRIPT_SET_PARAM, buffer, prev, &head);
      prev = node;
      node->a.param = NuFParGetInt(fp);
      node->b.value = NuFParGetInt(fp);
    } else if (NuStrICmp(fp->word_buf, "IFTRIGGERPULLED") == 0) {
      node =
          CutScriptNodeAlloc(CUTSCRIPT_IF_TRIGGER_PULLED, buffer, prev, &head);
      prev = node;
      NuFParGetWord(fp);
      node->a.name = buffer->char_ptr;
      buffer->addr += strlen(fp->word_buf) + 1;
      sprintf(node->a.name, fp->word_buf);
      node->b.block = NuScriptLoadCommands(fp, buffer, unused);
      if (NuStrICmp(fp->word_buf, "ELSE") == 0) {
        node->c = NuScriptLoadCommands(fp, buffer, unused);
      }
    } else if (NuStrICmp(fp->word_buf, "IFTRIGGERNOTPULLED") == 0) {
      node =
          CutScriptNodeAlloc(CUTSCRIPT_IF_TRIGGER_PULLED, buffer, prev, &head);
      prev = node;
      NuFParGetWord(fp);
      node->a.name = buffer->char_ptr;
      buffer->addr += strlen(fp->word_buf) + 1;
      sprintf(node->a.name, fp->word_buf);
      node->c = NuScriptLoadCommands(fp, buffer, unused);
      if (NuStrICmp(fp->word_buf, "ELSE") == 0) {
        node->b.block = NuScriptLoadCommands(fp, buffer, unused);
      }
    } else if (NuStrICmp(fp->word_buf, "ENABLETRIGGER") == 0) {
      node = CutScriptNodeAlloc(CUTSCRIPT_ENABLE_TRIGGER, buffer, prev, &head);
      prev = node;
      NuFParGetWord(fp);
      node->a.name = buffer->char_ptr;
      buffer->addr += strlen(fp->word_buf) + 1;
      sprintf(node->a.name, fp->word_buf);
    } else if (NuStrICmp(fp->word_buf, "ELSE") == 0) {
      break;
    } else if (NuStrICmp(fp->word_buf, "ENDIF") == 0) {
      break;
    } else if (NuStrICmp(fp->word_buf, "APPCOMMAND") == 0) {
      node = CutScriptNodeAlloc(CUTSCRIPT_APP_COMMAND, buffer, prev, &head);
      prev = node;
      NuFParGetWord(fp);
      node->a.name = buffer->char_ptr;
      buffer->addr += strlen(fp->word_buf) + 1;
      sprintf(node->a.name, fp->word_buf);
      NuFParGetWord(fp);
      node->b.name = buffer->char_ptr;
      buffer->addr += strlen(fp->word_buf) + 1;
      sprintf(node->b.name, fp->word_buf);
    }
  }
  return head;
}

static CUT_SCRIPT *CutScriptRead(NUFPAR *fp, CutVariPtr *buffer, i32 unused) {
  CUT_SCRIPT *script;
  buffer->addr = (buffer->addr + 0xf) & ~0xfU;
  script = (CUT_SCRIPT *)buffer->void_ptr;
  buffer->addr += sizeof(CUT_SCRIPT);
  memset(script, 0, sizeof(CUT_SCRIPT));
  NuFParGetWord(fp);
  script->name = buffer->char_ptr;
  buffer->addr += strlen(fp->word_buf) + 1;
  sprintf(script->name, fp->word_buf);
  script->nodes = NuScriptLoadCommands(fp, buffer, unused);
  return script;
}

NUFPAR *NuFParCreate(char *filename);
void NuFParDestroy(NUFPAR *parser);

CUT_SCRIPT *NuScriptSetLoadBuff(char *file, CutVariPtr *buffer, i32 unused) {
  CUT_SCRIPT *head = NULL;
  CUT_SCRIPT *prev = NULL;
  CUT_SCRIPT *script;
  NUFPAR *fp = NuFParCreate(file);
  if (fp != NULL) {
    NuFParGetWord(fp);
    while (NuFParGetLine(fp) != 0) {
      NuFParGetWord(fp);
      if (NuStrICmp(fp->word_buf, "SCRIPT") != 0) {
        continue;
      }
      script = CutScriptRead(fp, buffer, unused);
      if (script == NULL) {
        continue;
      }
      if (prev != NULL) {
        prev->next = script;
        prev = script;
      } else {
        head = script;
        prev = script;
      }
    }
    NuFParDestroy(fp);
    buffer->addr = (buffer->addr + 0xf) & ~0xfU;
  }
  return head;
}

struct CsAppCommand;

void Unk_006cdda0(CsAppCommand *commands) { g_unk00ad75dc = commands; }

void Unk_006cddb0(void) { g_unk00ad751c = 0; }

void Unk_006cddc0(void) {
  g_unk00ad751c = 0;
  g_unk00ad74d4 = 0;
}

// Moves the pending trigger sets onto the active list.
void CutTriggerActivatePending(void) {
  while (g_unk00ad751c != NULL) {
    CUT_TRIGGER_SET *set = g_unk00ad751c;
    g_unk00ad751c = set->next;
    set->next = g_unk00ad74d4;
    if (g_unk00ad74d4 != NULL) {
      g_unk00ad74d4->prev = set;
    }
    set->prev = NULL;
    g_unk00ad74d4 = set;
  }
}
// from saga-pc nu2api/cutscene_include.cpp
CUT_TRIGGER_SET *CutTriggerSetCreate(CUT_TRIGGER_FILE *file, NUGSCN *scene,
                                     CUT_SCRIPT *scripts, VARIPTR *buffer,
                                     VARIPTR *end, i32 pending) {
  CUT_TRIGGER_SET *set = NULL;
  CUT_TRIGGER_SET *list;
  i32 i;
  if (file != NULL && scene != NULL && scripts != NULL) {
    buffer->addr = (buffer->addr + 0xf) & ~0xfU;
    set = (CUT_TRIGGER_SET *)buffer->void_ptr;
    buffer->addr += sizeof(CUT_TRIGGER_SET);
    memset(set, 0, sizeof(CUT_TRIGGER_SET));
    if (pending != 0) {
      set->prev = NULL;
      list = g_unk00ad751c;
      set->next = list;
      if (list != NULL) {
        list->prev = set;
      }
      g_unk00ad751c = set;
    } else {
      set->prev = NULL;
      list = g_unk00ad74d4;
      set->next = list;
      if (list != NULL) {
        list->prev = set;
      }
      g_unk00ad74d4 = set;
    }
    set->scene = scene;
    set->file = file;
    set->scripts = scripts;
    set->states = (CUT_TRIGGER_STATE *)buffer->void_ptr;
    buffer->addr += file->count * sizeof(CUT_TRIGGER_STATE);
    memset(set->states, 0, file->count * sizeof(CUT_TRIGGER_STATE));
    for (i = 0; i < file->count; ++i) {
      set->states[i].state = file->entries[i].initial_state;
    }
  }
  return set;
}

void CutTriggerSetUnlink(CUT_TRIGGER_SET *set) {
  if (set->next != NULL) {
    set->next->prev = set->prev;
  }
  if (set->prev != NULL) {
    set->prev->next = set->next;
  } else {
    g_unk00ad74d4 = set->next;
  }
}

void CutTriggerSetEnable(CUT_TRIGGER_SET *set) { set->flags &= ~1; }

void CutTriggerSetDisable(CUT_TRIGGER_SET *set) { set->flags |= 1; }

extern "C" int NuFileLoadBuffer(char *filepath, void *buf, int buf_size);

// from saga-pc nu2api/cutscene_include.cpp
CUT_TRIGGER_FILE *CutTriggerFileLoad(char *path, VARIPTR *buffer,
                                     VARIPTR *end) {
  CUT_TRIGGER_FILE *file;
  CUT_TRIGGER_ENTRY *entry;
  CUT_TRIGGER_SHAPE *shape;
  i32 size;
  i32 i;
  i32 j;
  buffer->addr = (buffer->addr + 0xf) & ~0xfU;
  size = NuFileLoadBuffer(path, buffer->void_ptr, end->addr - buffer->addr);
  if (size == 0) {
    return NULL;
  }
  file = (CUT_TRIGGER_FILE *)buffer->void_ptr;
  buffer->addr += size;
  if (file->version != 1) {
    Unk_006c8d20(path, file->version);
  }
  file->delta = (i32)file - file->delta;
  file->entries = file->entries != NULL
                      ? (CUT_TRIGGER_ENTRY *)((u32)file->entries + file->delta)
                      : NULL;
  if (file->entries != NULL) {
    for (i = 0; i < file->count; ++i) {
      entry = &file->entries[i];
      entry->name =
          entry->name != NULL ? (char *)((u32)entry->name + file->delta) : NULL;
      entry->shapes =
          entry->shapes != NULL
              ? (CUT_TRIGGER_SHAPE *)((u32)entry->shapes + file->delta)
              : NULL;
      if (entry->shapes != NULL) {
        for (j = 0; j < entry->shape_count; ++j) {
          shape = &entry->shapes[j];
          shape->data = shape->data != NULL
                            ? (void *)((u32)shape->data + file->delta)
                            : NULL;
        }
      }
    }
  }
  return file;
}

// from saga-pc nu2api/cutscene_include.cpp
i32 CutTriggerEntryTestMtx(CUT_TRIGGER_ENTRY *entry, NUMTX *mtx, NUVEC *pos,
                           f32 radius) {
  NUMTX inverse;
  NUVEC delta;
  NUVEC local_pos;
  NUVEC extent;
  NUVEC centre;
  NUVEC box_pos;
  NUVEC box_extent;
  NUVEC base;
  CUT_TRIGGER_SHAPE *shape;
  CUT_TRIGGER_SPHERE *sphere;
  CUT_TRIGGER_BOX *box;
  CUT_TRIGGER_CYLINDER *cylinder;
  f32 dist;
  i32 i;
  delta.x = pos->x - mtx->m30;
  delta.y = pos->y - mtx->m31;
  delta.z = pos->z - mtx->m32;
  if (delta.x * delta.x + delta.y * delta.y + delta.z * delta.z >
      (entry->radius + radius) * (entry->radius + radius)) {
    return 0;
  }
  if ((entry->flags & 1) != 0) {
    NuMtxInvH(&inverse, mtx);
    NuVecMtxTransform(&local_pos, pos, &inverse);
    extent.x = extent.y = extent.z = radius;
    NuVecMtxTransform(&extent, &extent, &inverse);
    NuVecSub(&extent, &extent, &*(NUVEC *)&inverse.m30);
    extent.x = NuFabs(extent.x);
    extent.y = NuFabs(extent.y);
    extent.z = NuFabs(extent.z);
  }
  for (i = 0; i < entry->shape_count; ++i) {
    shape = &entry->shapes[i];
    switch (shape->type) {
    case 1:
      sphere = (CUT_TRIGGER_SPHERE *)shape->data;
      NuVecMtxTransform(&centre, &sphere->centre, mtx);
      dist = NuVecDistSqr(pos, &centre, &delta);
      if (dist < (sphere->radius + radius) * (sphere->radius + radius)) {
        return 1;
      }
      break;
    case 2:
      box = (CUT_TRIGGER_BOX *)shape->data;
      NuVecMtxTransform(&box_pos, &local_pos, &box->matrix);
      NuVecMtxTransform(&box_extent, &extent, &box->matrix);
      NuVecSub(&box_extent, &box_extent, &*(NUVEC *)&box->matrix.m30);
      box_extent.x = NuFabs(box_extent.x);
      box_extent.y = NuFabs(box_extent.y);
      box_extent.z = NuFabs(box_extent.z);
      if (box_pos.x - box_extent.x > box->max.x ||
          box_pos.x + box_extent.x < box->min.x ||
          box_pos.y - box_extent.y > box->max.y ||
          box_pos.y + box_extent.y < box->min.y ||
          box_pos.z - box_extent.z > box->max.z ||
          box_pos.z + box_extent.z < box->min.z) {
        break;
      }
      return 1;
    case 3:
      cylinder = (CUT_TRIGGER_CYLINDER *)shape->data;
      NuVecMtxTransform(&base, &cylinder->base, mtx);
      if (pos->y < base.y - radius ||
          pos->y > base.y + cylinder->height + radius) {
        break;
      }
      dist = (pos->x - base.x) * (pos->x - base.x) +
             (pos->z - base.z) * (pos->z - base.z);
      if (dist < (cylinder->radius + radius) * (cylinder->radius + radius)) {
        return 1;
      }
      break;
    }
  }
  return 0;
}

i32 CutTriggerEntryTest(CUT_TRIGGER_ENTRY *entry, NUVEC *pos_in, f32 radius) {
  NUVEC extent;
  CUT_TRIGGER_SPHERE *sphere;
  NUVEC box_extent;
  NUVEC delta;
  NUVEC *pos = pos_in;
  NUVEC local_pos;
  CUT_TRIGGER_SHAPE *shape;
  CUT_TRIGGER_BOX *box;
  CUT_TRIGGER_CYLINDER *cylinder;
  f32 dist;
  i32 i;
  if (pos->x - radius > entry->max.x) {
    return 0;
  }
  if (pos->x + radius < entry->min.x) {
    return 0;
  }
  if (pos->y - radius > entry->max.y) {
    return 0;
  }
  if (pos->y + radius < entry->min.y) {
    return 0;
  }
  if (pos->z - radius > entry->max.z) {
    return 0;
  }
  if (pos->z + radius < entry->min.z) {
    return 0;
  }
  extent.x = extent.y = extent.z = radius;
  for (i = 0; i < entry->shape_count; ++i) {
    shape = &entry->shapes[i];
    switch (shape->type) {
    case 1:
      sphere = (CUT_TRIGGER_SPHERE *)shape->data;
      dist = NuVecDistSqr(pos, &sphere->centre, &delta);
      if (dist < (sphere->radius + radius) * (sphere->radius + radius)) {
        return 1;
      }
      break;
    case 2:
      box = (CUT_TRIGGER_BOX *)shape->data;
      NuVecMtxTransform(&local_pos, pos, &box->matrix);
      NuVecMtxTransform(&box_extent, &extent, &box->matrix);
      NuVecSub(&box_extent, &box_extent, (NUVEC *)&box->matrix.m30);
      box_extent.x = NuFabs(box_extent.x);
      box_extent.y = NuFabs(box_extent.y);
      box_extent.z = NuFabs(box_extent.z);
      if (local_pos.x - box_extent.x > box->max.x ||
          local_pos.x + box_extent.x < box->min.x ||
          local_pos.y - box_extent.y > box->max.y ||
          local_pos.y + box_extent.y < box->min.y ||
          local_pos.z - box_extent.z > box->max.z ||
          local_pos.z + box_extent.z < box->min.z) {
        break;
      }
      return 1;
    case 3:
      cylinder = (CUT_TRIGGER_CYLINDER *)shape->data;
      if (pos->y < cylinder->base.y - radius ||
          pos->y > cylinder->height + cylinder->base.y + radius) {
        break;
      }
      dist = (pos->x - cylinder->base.x) * (pos->x - cylinder->base.x) +
             (pos->z - cylinder->base.z) * (pos->z - cylinder->base.z);
      if (dist < (cylinder->radius + radius) * (cylinder->radius + radius)) {
        return 1;
      }
      break;
    }
  }
  return 0;
}

// from saga-pc nu2api/cutscene_include.cpp
i32 CutTriggerSetTest(CUT_TRIGGER_SET *set, char *name, NUVEC *pos, f32 radius,
                      i32 include_hidden) {
  CUT_TRIGGER_FILE *file = set->file;
  NUGSCN *gscene;
  CUT_TRIGGER_ENTRY *entry;
  nuinstance_s *instance;
  i32 i;
  for (i = 0; i < file->count; ++i) {
    if (NuStrICmp(file->entries[i].name, name) == 0) {
      entry = &file->entries[i];
      gscene = set->scene;
      switch (entry->kind) {
      case 1:
        if ((entry->flags & 8) != 0 && include_hidden == 0) {
          break;
        }
        if (entry->scene_instance >= 0) {
          instance = &gscene->instances[entry->scene_instance];
          if ((instance->flags & 1) == 0) {
            break;
          }
          if (instance->animation != NULL) {
            if (CutTriggerEntryTestMtx(entry, &instance->animation->mtx, pos,
                                       radius) != 0) {
              return 1;
            }
          } else if (CutTriggerEntryTestMtx(entry, &instance->mtx, pos,
                                            radius) != 0) {
            return 1;
          }
        } else if (CutTriggerEntryTest(entry, pos, radius) != 0) {
          return 1;
        }
        break;
      }
    }
  }
  return 0;
}

void Unk_006ce700(void) {}

// Sets or clears bit (bit - 1) of flags2 on the entry whose item is named key.
void SetUnk006ce710Flag(Unk006ce710 *o, const char *key, int bit, int set) {
  Unk006ce710Table *t = o->table;
  for (int i = 0; i < t->count; i++) {
    if (NuStrICmp(t->items[i].name, key) == 0) {
      unsigned char m = (unsigned char)(1 << (bit - 1));
      if (set)
        o->entries[i].flags2 |= m;
      else
        o->entries[i].flags2 &= ~m;
      return;
    }
  }
}

void CutTriggerEnable(Unk006ce780 *cs, const char *name) {
  Unk006ce780Defs *d = cs->defs;
  int i;
  for (i = 0; i < d->count; i++) {
    if (NuStrICmp(d->triggers[i].name, name) == 0) {
      cs->states[i].b2 = 0xff;
      return;
    }
  }
}

int CutTriggerIsPulled(Unk006ce780 *cs, const char *name) {
  Unk006ce780Defs *d = cs->defs;
  int i;
  for (i = 0; i < d->count; i++) {
    if (NuStrICmp(d->triggers[i].name, name) == 0)
      return cs->states[i].b3 & 1;
  }
  return 0;
}

void CutTriggerPull(Unk006ce780 *cs, const char *name) {
  Unk006ce780Defs *d = cs->defs;
  int i;
  for (i = 0; i < d->count; i++) {
    if (NuStrICmp(d->triggers[i].name, name) == 0) {
      cs->states[i].b3 |= 1;
      return;
    }
  }
}
extern "C" int NuFileExtConvert(char *dest, char *path, int size);
bool IsUnk0094c0bbSet(void);
void NuStrSubstituteString(char *dst, char *src, char *search,
                           char *replacement);

// Returns a pointer to flags3 of the matched entry; falls off the end if none.
unsigned char *ResetUnk006ce710Entry(Unk006ce710 *o, const char *key) {
  if (o) {
    Unk006ce710Table *t = o->table;
    for (int i = 0; i < t->count; i++) {
      if (NuStrICmp(t->items[i].name, key) == 0) {
        o->entries[i].flags2 = t->items[i].value_a;
        unsigned char *p = &o->entries[i].flags3;
        *p &= ~1;
        return p;
      }
    }
  }
}
static void NuGCutSceneFixPtrs(cut_scene_load_s *scene, i32 relocation_delta,
                               i32 mode) {
  scene->strings =
      scene->strings ? (char *)((u32)scene->strings + scene->string_delta) : 0;
  if (scene->camera_system != 0) {
    CutCameraFixPtrs(scene, scene->string_delta, relocation_delta, mode);
  }
  if (scene->locator_system != 0) {
    CutLocatorFixPtrs(scene, scene->string_delta, relocation_delta, mode);
  }
  if (scene->rigid_system != 0) {
    CutRigidFixPtrs(scene, scene->string_delta, relocation_delta, mode);
  }
  if (scene->character_system != 0) {
    CutCharacterFixPtrs(scene, scene->string_delta, relocation_delta, mode);
  }
  if (scene->trigger_system != 0) {
    CutTriggerFixPtrs(scene, scene->string_delta);
  }
  scene->bounds =
      scene->bounds
          ? (CUT_LOAD_BOUNDS *)((u32)scene->bounds + scene->string_delta)
          : 0;
}

void *FUN_006ce9a0(char *path, VARIPTR *buffer, VARIPTR *end,
                   i32 no_stream_buffers) {
  char filename[1024];
  i32 capacity = end->addr - buffer->addr;
  i32 size;
  CUT_SCENE_LOAD *scene;
  u32 addr;

  NuFileExtConvert(filename, path, 1024);
  buffer->addr = (buffer->addr + 15) & ~15;
  size = NuFileLoadBuffer(filename, buffer->void_ptr, capacity);
  // The original tests all of eax: this TU saw an int return.
  if (!((i32 (*)(void))IsUnk0094c0bbSet)() && size == 0) {
    NuStrSubstituteString(filename, filename, "_lr", "");
    size = NuFileLoadBuffer(filename, buffer->void_ptr, capacity);
  }
  if (size == 0) {
    return NULL;
  }
  scene = (CUT_SCENE_LOAD *)buffer->void_ptr;
  if (scene->version >= 10) {
    if ((scene->version & 0xff) <= 7) {
      *(f32 *)((u8 *)scene + 0x5c) = 0.0f;
    }
    scene->loaded_size = size;
    scene->string_delta = (i32)scene - scene->string_delta;
    scene->relocation_delta = (i32)scene - scene->relocation_delta;
    if ((scene->flags & 8) == 0) {
      NuGCutSceneFixPtrs(scene, scene->relocation_delta, 0);
      if ((scene->flags & 1) != 0 && no_stream_buffers == 0) {
        addr = scene->stream_buffer_offset + buffer->addr;
        scene->stream_buffer_0 = (void *)((addr + 15) & ~15);
        addr = ((addr + 15) & ~15) + scene->stream_buffer_size + 0x400;
        if (g_unk0099f174 == 0) {
          addr += 15;
          scene->stream_buffer_1 = (void *)(addr & ~15);
          addr = (addr & ~15) + scene->stream_buffer_size + 0x400;
        }
        buffer->addr = addr;
        i32 length = NuStrLen(path);
        char *name = (char *)buffer->void_ptr;
        buffer->addr += length + 4;
        NuStrCpy(name, path);
        scene->filename = name;
      } else {
        buffer->addr += size;
      }
    } else {
      NuGCutSceneFixPtrs(scene, 0, 0);
      buffer->addr += size;
    }
    CutSceneRemapFocus(scene, buffer);
    if (buffer->addr >= end->addr) {
      Unk_006c8d20(path, buffer->addr - end->addr);
    }
  } else {
    i32 relocation_delta;
    if (scene->version > 2) {
      Unk_006c8d20(path, scene->version);
    }
    scene->string_delta = (i32)scene - scene->string_delta;
    if (scene->version >= 2) {
      relocation_delta = scene->relocation_delta =
          (i32)scene - scene->relocation_delta;
    } else {
      relocation_delta = scene->string_delta;
    }
    if (scene->version >= 2 && (scene->flags & 8) != 0) {
      NuGCutSceneFixPtrs(scene, 0, 0);
      buffer->addr += size;
    } else {
      NuGCutSceneFixPtrs(scene, relocation_delta, 0);
      if (scene->version >= 2 && (scene->flags & 1) != 0 &&
          no_stream_buffers == 0) {
        void *animation = NULL;
        if (scene->camera_system != NULL &&
            scene->camera_system->animation != NULL) {
          animation = scene->camera_system->animation;
        } else if (scene->rigid_system != NULL &&
                   scene->rigid_system->rigids->animation != NULL) {
          animation = scene->rigid_system->rigids->animation;
        } else if (scene->character_system != NULL &&
                   scene->character_system->characters->animation != NULL) {
          animation = scene->character_system->characters->animation;
        } else if (scene->character_system != NULL &&
                   scene->character_system->characters->face_animation !=
                       NULL) {
          animation = scene->character_system->characters->face_animation;
        }
        if (scene->stream_buffer_offset != 0) {
          animation = (void *)(buffer->addr + scene->stream_buffer_offset);
        }
        addr = (u32)animation + 15;
        scene->stream_buffer_0 = (void *)(addr & ~15);
        addr = (addr & ~15) + scene->stream_buffer_size + 0x400;
        if (g_unk0099f174 == 0) {
          addr += 15;
          scene->stream_buffer_1 = (void *)(addr & ~15);
          addr = (addr & ~15) + scene->stream_buffer_size + 0x400;
        }
        buffer->addr = addr;
        i32 length = NuStrLen(path);
        char *name = (char *)buffer->void_ptr;
        buffer->addr += length + 4;
        NuStrCpy(name, path);
        scene->filename = name;
      } else {
        buffer->addr += size;
      }
    }
    if (buffer->addr > end->addr) {
      Unk_006c8d20(path, buffer->addr - end->addr);
    }
  }
  return scene;
}

void *NuGCutSceneLoadAddr(char *path, CUT_SCENE_LOAD *scene, i32 loaded_size,
                          VARIPTR *buffer, VARIPTR *end,
                          i32 no_stream_buffers) {
  if (scene->version >= 10) {
    i32 string_delta = scene->string_delta;
    if (string_delta == 0) {
      Unk_006c8d20();
    }
    scene->loaded_size = loaded_size;
    scene->string_delta = (i32)scene - string_delta;
    scene->relocation_delta = (i32)scene - scene->relocation_delta;
    if ((scene->flags & CUTSCENE_STREAM_PENDING) == 0) {
      NuGCutSceneFixPtrs(scene, scene->relocation_delta, 0);
      if ((scene->flags & CUTSCENE_STREAMED) != 0 && no_stream_buffers == 0) {
        Unk_006c8d20();
      }
    } else {
      NuGCutSceneFixPtrs(scene, 0, 0);
    }
    CutSceneRemapFocus(scene, buffer);
    if (buffer->addr > end->addr) {
      Unk_006c8d20(path, buffer->addr - end->addr);
    }
    scene->string_delta = 0;
    return scene;
  }
  Unk_006c8d20();
  return NULL;
}

// Tail-calls the callback (jmp) with the argument written back to the slot.
void NuGCutSceneDestroy(CUT_SCENE_LOAD *cs) {
  if (cs->character_system != 0 && g_cutsceneCallback_ad75a0 != 0)
    g_cutsceneCallback_ad75a0(cs);
}

#pragma warning(suppress : 4100)
void CutSceneRigidFixUpExtra(void *scene, void *gscene);

// (CutSceneRigidFixUp defined above)
void CutSceneLocatorFixUp(CUT_SCENE_LOAD *scene, i32 page);

void NuGCutSceneFixUp(void *asset, void *gscene, void *extra_scene, i32 page) {
  cut_scene_load_s *scene = (cut_scene_load_s *)asset;
  if (scene != 0) {
    if (scene->version >= 2) {
      scene->scene = (nugscn_s *)gscene;
      scene->extra_scene = extra_scene;
    }
    if (scene->rigid_system != 0) {
      CutSceneRigidFixUp(scene, gscene);
    }
    if (scene->character_system != 0) {
      if (g_cutsceneCallback_ad759c != 0) {
        g_cutsceneCallback_ad759c(scene);
      }
    }
    if (scene->locator_system != 0) {
      CutSceneLocatorFixUp(scene, page);
    }
    if (scene->trigger_system != 0 && extra_scene != NULL) {
      CutSceneTriggerFixUp(scene, (CUT_LOAD_TRIGGER_OWNER *)extra_scene);
    }
  }
}

void NuGCutSceneFixUpExtra(void *asset, NUGSCN *gscene) {
  CUT_SCENE_LOAD *scene = (CUT_SCENE_LOAD *)asset;
  if (scene != NULL && scene->rigid_system != NULL) {
    CutSceneRigidFixUpExtra(gscene, scene);
  }
}

i32 Unk_006ceda0(cut_scene_load_s *obj, i32 dir) {
  if (obj != NULL && obj->rigid_system != NULL) {
    return FUN_006cb1e0(obj, dir);
  }
  return 0;
}

static void FUN_006cedc0(char *name, VARIPTR *buffer, INSTNUGCUTSCENE *instance,
                         CUT_SCENE_LOAD *scene, nugscn_s *gscene,
                         CUT_LOAD_TRIGGER_OWNER *extra, VARIPTR *limit) {
  if (scene != NULL) {
    instance->scene = scene;
    instance->saved_scene = scene;
    if (name != NULL) {
      NuStrLen(name);
      NuStrNCpy(instance->name, name, 15);
    }
    if (scene->camera_system != NULL) {
      instance->camera_instance = (CUT_LOAD_CAMERA_INSTANCE *)Unk_006c9ca0(
          (u32 *)buffer, (i32 *)scene->camera_system);
    }
    if (scene->rigid_system != NULL) {
      instance->rigid_instance =
          FUN_006cb260(scene, buffer, gscene, instance->flags_8c_bit_13);
    }
    if (scene->character_system != NULL) {
      instance->character_instance = FUN_006cbb40(scene, buffer);
    }
    if (scene->locator_system != NULL) {
      instance->locator_instance = FUN_006ca4f0(scene->locator_system, buffer);
    }
    if (scene->trigger_system != NULL && extra != NULL) {
      instance->trigger_instance = (CUT_LOAD_TRIGGER_INSTANCE *)Unk006cc7f0(
          scene, (u8 **)buffer, (i32)extra);
    }
    if (instance->scene->bounds != NULL) {
      instance->center.x = (f32)((instance->scene->bounds->min.x +
                                  instance->scene->bounds->max.x) *
                                 0.5);
      instance->center.y = (f32)((instance->scene->bounds->min.y +
                                  instance->scene->bounds->max.y) *
                                 0.5);
      instance->center.z = (f32)((instance->scene->bounds->min.z +
                                  instance->scene->bounds->max.z) *
                                 0.5);
    } else {
      instance->center.z = instance->center.y = instance->center.x = 0.0f;
    }
    instance->rate = 1.0f;
    if (buffer != NULL && limit != NULL && buffer->addr > limit->addr) {
      Unk_006c8d20();
    }
  }
}

struct instnugcutscene_s *FUN_006ceef0(void *asset, i32 a, i32 b, char *name,
                                       VARIPTR *buffer, i32 c, i32 d) {
  CUT_SCENE_LOAD *scene = (CUT_SCENE_LOAD *)asset;
  INSTNUGCUTSCENE *instance = NULL;
  if (scene != NULL) {
    if (buffer != NULL) {
      buffer->addr = (buffer->addr + 15) & ~15;
      instance = (INSTNUGCUTSCENE *)buffer->void_ptr;
      buffer->addr += sizeof(INSTNUGCUTSCENE);
    } else {
      instance = (INSTNUGCUTSCENE *)g_unk00ad7584->_AllocPool(
          sizeof(INSTNUGCUTSCENE), 1, CUT_SOURCE_FILE, 0x3af);
      instance->flags_8c_bit_14 = 1;
    }
    if (instance == NULL) {
      NuMtxSetIdentity(&g_unk00ad75f0);
      return NULL;
    }
    memset(instance, 0, sizeof(INSTNUGCUTSCENE));
    if (buffer == NULL) {
      instance->flags_8c_bit_14 = 1;
    }
    instance->scene_owner = (nugscn_s *)a;
    instance->alpha = 1.0f;
    instance->extra_scene_owner = (CUT_LOAD_TRIGGER_OWNER *)b;
    instance->flags_8c_bit_13 = d;
    instance->stream_index = 0;
    if (scene->version >= 2 && (scene->flags & 1)) {
      instance->stream_buffer_0 = scene->stream_buffer_0;
      instance->stream_buffer_1 = scene->stream_buffer_1;
      instance->pending_stream.void_ptr = scene->stream_buffer_1;
      instance->active_stream_buffer = 0;
      instance->stream_index = 0;
    }
    if (scene->version >= 2 && (scene->flags & 9)) {
      instance->streamed = 1;
    } else {
      instance->streamed = 0;
    }
    FUN_006cedc0(name, buffer, instance, scene, (nugscn_s *)a,
                 (CUT_LOAD_TRIGGER_OWNER *)b, NULL);
    if (c != 0) {
      INSTNUGCUTSCENE *head = g_unk00ad74d0;
      instance->next = head;
      if (head != NULL) {
        head->previous = instance;
      }
      g_unk00ad74d0 = instance;
    } else {
      INSTNUGCUTSCENE *head = active_cutscene_instances;
      instance->next = head;
      if (head != NULL) {
        head->previous = instance;
      }
      active_cutscene_instances = instance;
    }
    if (buffer != NULL) {
      instance->allocation_size = buffer->addr - (u32)instance;
    }
  }
  NuMtxSetIdentity(&g_unk00ad75f0);
  return instance;
}

void instNuGCutSceneStop(instnugcutscene_s *owner_) {
  instnugcutscene_s *owner = owner_;
  instnugcutscene_s *instance = owner;
  instance->flags_88 &= ~0x1006U;
  if (instance->character_instance != 0) {
    CutSceneReleaseInstanceCharacters(instance);
  }
  if (instance->camera_instance != 0 &&
      instance->camera_instance->camera_index >= 0) {
    CutSceneCameraCTRL = 0;
  }
}

void instNuGCutSceneStart(INSTNUGCUTSCENE *);

void Unk_006cf0c0(instnugcutscene_s *cutscene) {
  instnugcutscene_s *p = cutscene;
  if (p) {
    p->flags_88 &= 0xffffeff8;
    p->flags_8c &= 0xffffefbf;
    p->current_frame = 1.0f;
    p->render_frame = 1.0f;
    p->chained_instance = 0;
    p->end_callback = 0;
    if (p->rate < 0.0f) {
      p->rate = -p->rate;
    }
    p->scene = p->saved_scene;
    if (p->rigid_instance) {
      FUN_006cb840(p);
    }
    if (p->locator_instance) {
      CutSceneLocatorSysReset(p);
    }
    if (p->trigger_instance) {
      CutSceneTriggerSysReset(p);
    }
    if (p->character_instance && g_cutsceneCallback_ad75a4) {
      g_cutsceneCallback_ad75a4(p);
    }
    cut_load_camera_instance_s *h = p->camera_instance;
    if (h && h->camera_index >= 0) {
      CutSceneCameraCTRL = 0;
    }
  }
}

void instNuGCutSceneStart(INSTNUGCUTSCENE *instance) {
  instance->current_frame = 1.0f;
  instance->render_frame = 1.0f;
  instance->flags_8c &= ~0x1000;
  instance->flags_88 = (instance->flags_88 & ~0x1001U) | 2;
  if (instance->rate < 0.0f) {
    instance->rate = -instance->rate;
  }
  if (instance->camera_instance != NULL) {
    CutCameraSysStart(
        (cut_load_camera_instance_s *)instance->camera_instance,
        (cut_load_camera_system_s *)instance->scene->camera_system);
  }
  if (instance->rigid_instance != NULL) {
    CutSceneRigidSysStart(instance->rigid_instance,
                          instance->scene->rigid_system);
  }
  if (instance->locator_instance != NULL) {
    CutSceneLocatorSysStart((Unk006ca670 *)instance->scene->locator_system,
                            (Unk006ca670Out *)instance->locator_instance);
  }
  if (instance->trigger_instance != NULL) {
    CutTriggerSysStart(instance);
  }
  if (instance->skip_countdown != 0 && instance->stream_index == 0) {
    instance->flags_88 |= 0x40000000;
    instance->flags_8c = (instance->flags_8c & ~5U) | 0xa;
  }
}

void instNuGCutScenePlay(INSTNUGCUTSCENE *instance, i32 forward) {
  if ((instance->flags_88 & 2) != 0) {
    if (forward != 0) {
      if (instance->rate < 0.0f) {
        instance->rate = -instance->rate;
      }
    } else if (instance->rate > 0.0f) {
      instance->rate = -instance->rate;
    }
  } else if ((instance->flags_88 & 0x1000) != 0) {
    if (forward == 0) {
      instance->flags_88 = (instance->flags_88 & ~0x1000) | 2;
      instance->current_frame = (f32)(instance->scene->duration - 1.0);
      if (instance->rate > 0.0f) {
        instance->rate = -instance->rate;
      }
    }
  } else if (forward != 0) {
    if (instance->rate < 0.0f) {
      instance->rate = -instance->rate;
    }
    instNuGCutSceneStart(instance);
  }
}

void instNuGCutSceneSetTranslation(INSTNUGCUTSCENE *instance,
                                   nuvec_s *translation) {
  instance->flags_88 |= 0x80;
  NuMtxSetTranslation(&instance->matrix, translation);
  NuGCutSceneUpdateMtx(instance, (f32 *)&instance->matrix);
}

void instNuGCutSceneTranslate(INSTNUGCUTSCENE *instance, nuvec_s *translation) {
  if ((instance->flags_88 & 0x80) == 0) {
    instance->flags_88 |= 0x80;
    NuMtxSetIdentity(&instance->matrix);
  }
  NuMtxTranslate(&instance->matrix, translation);
  NuGCutSceneUpdateMtx(instance, (f32 *)&instance->matrix);
}

void instNuGCutSceneSetMtx(INSTNUGCUTSCENE *instance, NUMTX *mtx) {
  instance->flags_88 |= 0x80;
  instance->matrix = *mtx;
  NuGCutSceneUpdateMtx(instance, (f32 *)&instance->matrix);
}

void instNuGCutSceneRotateY(INSTNUGCUTSCENE *instance, i32 angle) {
  instance->flags_88 |= 0x80;
  NuMtxRotateY(&instance->matrix, angle);
  NuGCutSceneUpdateMtx(instance, (f32 *)&instance->matrix);
}

struct CsNode;
struct CsNode {
  CsNode *next;
  i32 type;
  union {
    char *name;
    i8 bytes[2];
    i32 param;
  } a;
  union {
    char *name;
    i32 value;
    CsNode *block;
  } b;
  CsNode *c;
  CsNode *d;
};
struct CsSpecialInst {
  char pad0[0x44];
  u32 flags;
};
struct CsSpecial {
  char pad0[0x40];
  CsSpecialInst *instance;
};
struct CsHandle {
  void *scene;
  CsSpecial *special;
  void *display_special;
};
struct instnugcutscene_s *instNuGCutSceneFindActive(char *name);
void instNuGCutScenePlay(INSTNUGCUTSCENE *instance, i32 forward);
i32 instNuGCutSceneSwapBuffers(void *instance, i32 force);
char *NuStrStr(char *haystack, const char *needle);
void copyAnims(CUT_SCENE_LOAD *target, CUT_SCENE_LOAD *source);
void CutSceneSwapStreamAsset(struct instnugcutscene_s *instance);

// Queues the other stream buffer for loading; inlined in the original.
static inline i32 instNuGCutSceneSwapBuffers(INSTNUGCUTSCENE *instance,
                                             i32 force) {
  if ((instance->flags_8c & 0x80) != 0 && force == 0) {
    Unk_006c8d50(instance->scene->filename);
    return 0;
  }
  if (instance->pending_stream.void_ptr != 0) {
    Unk_006c8d50(instance->scene->filename);
    return 0;
  }
  if ((instance->flags_88 & 0x10000000) != 0) {
    instance->flags_88 &= ~0x10000000;
    instance->pending_stream.void_ptr = instance->stream_buffer_1;
  } else {
    instance->flags_88 |= 0x10000000;
    instance->pending_stream.void_ptr = instance->stream_buffer_0;
  }
  Unk_006c8d50(instance->scene->filename);
  return 1;
}

void instNuGCutSceneServiceLoad(void) {
  char path[256];
  char extension[8];
  char *dot;
  i32 tens;
  i32 units;
  VARIPTR buffer;
  VARIPTR buffer_end;
  INSTNUGCUTSCENE *instance;
  CUT_SCENE_LOAD *stream;

  if (g_cutSceneLoadingInstance == 0 || g_unk00ad75cc != 0 ||
      g_cutSceneLoadingInstance->scene == 0) {
    return;
  }
  NuStrCpy(path, g_cutSceneLoadingInstance->scene->filename);
  dot = NuStrStr(path, ".");
  NuStrCpy(extension, dot);
  tens = (g_cutSceneLoadingInstance->stream_index + 1) / 10;
  units = (g_cutSceneLoadingInstance->stream_index + 1) % 10;
  if (tens != 0) {
    *dot++ = (char)('0' + tens);
  }
  *dot++ = (char)('0' + units);
  NuStrCpy(dot, extension);
  instance = (INSTNUGCUTSCENE *)g_cutSceneLoadingInstance;
  buffer = const_cast<VARIPTR &>(instance->pending_stream);
  instance->pending_stream.void_ptr = 0;
  if (buffer.void_ptr == 0) {
    return;
  }
  g_cutSceneLoadingInstance->flags_8c =
      g_cutSceneLoadingInstance->flags_8c | 0x80;
  buffer_end.addr =
      buffer.addr + g_cutSceneLoadingInstance->scene->stream_buffer_size;
  Unk_006c8d40(path, buffer.void_ptr);
  Unk_006c8d50(path);
  FUN_006ce9a0(path, &buffer, &buffer_end, 1);
  Unk_006c8d50(path);
  g_cutSceneLoadingInstance->flags_88 =
      g_cutSceneLoadingInstance->flags_88 | 0x8000000;
  if (g_cutSceneLoadingInstance->stream_index == 0 &&
      (g_cutSceneLoadingInstance->scene->flags & 8) != 0) {
    instNuGCutSceneSwapBuffers((void *)g_cutSceneLoadingInstance, 1);
    stream =
        (CUT_SCENE_LOAD *)g_cutSceneLoadingInstance->scene->stream_buffer_1;
    if (g_unk0099f174 < 2) {
      copyAnims(g_cutSceneLoadingInstance->scene, stream);
    } else {
      g_cutSceneLoadingInstance->flags_88 =
          g_cutSceneLoadingInstance->flags_88 | 0x10000000;
      CutSceneSwapStreamAsset(
          (struct instnugcutscene_s *)g_cutSceneLoadingInstance);
    }
    g_cutSceneLoadingInstance->scene->flags &= ~8;
    g_cutSceneLoadingInstance->flags_88 =
        g_cutSceneLoadingInstance->flags_88 & ~0x8000000;
    g_cutSceneLoadingInstance->stream_index = 1;
  }
  g_cutSceneLoadingInstance->flags_8c =
      g_cutSceneLoadingInstance->flags_8c & ~0x80;
  g_cutSceneLoadingInstance = 0;
}

static void Unk_006cf6b0(INSTNUGCUTSCENE *instance, f32 elapsed) {
  if (instance->stream_index == instance->saved_scene->last_stream) {
    instance->current_frame = (f32)(instance->scene->duration - 1.0);
  }
  instance->current_frame -= instance->rate * elapsed;
  if (g_cutSceneLoadingInstance != 0) {
    return;
  }
  if (instance->stream_index == instance->saved_scene->last_stream - 1) {
    instNuGCutSceneSwapBuffers(instance, 0);
    if (g_unk0099f174 < 2) {
      copyAnims(instance->scene,
                (CUT_SCENE_LOAD *)instance
                    ->stream_buffers[instance->active_stream_buffer & 1]);
    } else {
      CutSceneSwapStreamAsset(instance);
    }
    instance->stream_index = instance->scene->last_stream;
    instNuGCutSceneStart(instance);
    instance->current_frame = (f32)(instance->scene->duration - 1.0);
  } else {
    instance->stream_index = (u8)(instance->scene->last_stream - 1);
    if ((instance->flags_88 & 0x10000000) != 0) {
      instance->pending_stream.void_ptr = instance->stream_buffer_0;
    } else {
      instance->pending_stream.void_ptr = instance->stream_buffer_1;
    }
    g_cutSceneLoadingInstance = instance;
  }
}

// The extern "C" NuFsign (0x00688fe0): this TU already has the header's static
// copy at global scope.
namespace CutGlobal {
extern "C" f32 NuFsign(f32 value);
}
void NuMtxToQuat(NUMTX *m, NUQUAT *out);
void NuQuatSlerp(NUQUAT *out, NUQUAT *from, NUQUAT *to, f32 t);
void NuQuatToMtx(NUQUAT *quat, NUMTX *out);
int NuAnimNumNodes(void *animation);
struct Unk0072d640Anim;
void FUN_0072d640(Unk0072d640Anim *anim, i32 node, f32 frame, numtx_s *matrix);

void FUN_006cf820(INSTNUGCUTSCENE *instance, f32 frame) {
  CUT_LOAD_CAMERA_INSTANCE *state = instance->camera_instance;
  CUT_LOAD_CAMERA_SYSTEM *system = instance->scene->camera_system;
  CUT_LOAD_CAMERA *camera;
  u8 value;
  u8 focus_value;
  i32 index;

  cutscenecam_focalLength = 0.0f;
  cutscenecam_focusDistance = 0.0f;
  cutscenecam_usefocusloc = 0;
  cutscenecam_fstop = 0.0f;
  if ((instance->scene->version & 0xff) >= 5 &&
      system->focus_state_animation != NULL &&
      StateAnimEvaluate((TfAnim *)system->focus_state_animation,
                        &state->focus_state_index, &focus_value, frame) != 0) {
    if (focus_value != 0xff) {
      state->focus_index = (i8)instance->scene->focus_indices[focus_value];
    } else {
      state->focus_index = -1;
    }
  }
  if (system->state_animation != NULL) {
    if (StateAnimEvaluate((TfAnim *)system->state_animation,
                          &state->state_index, &value, frame) != 0) {
      state->camera_index = (i8)value;
      instance->flags_8c |= 0x1000;
      g_cut_ad756c = 1;
    }
    if (state->state_index < system->state_animation->count) {
      f32 lead = (u8)system->target_camera_map[10];
      if (lead < 0.0f) {
        lead = 1.0f;
      }
      if (system->state_animation->times[state->state_index] - frame < lead &&
          system->state_animation->values[state->state_index] !=
              state->camera_index) {
        f32 render_frame =
            system->state_animation->times[state->state_index] - lead;
        instance->render_frame = render_frame;
        if ((instance->flags_88 & 0x40000) != 0) {
          instance->render_frame = instance->scene->duration - render_frame;
        }
        if (instance->render_frame < 1.0f) {
          instance->render_frame = 1.0f;
        }
      }
    }
  }
  while (state->next_target_index < state->target_count &&
         frame >= state->targets[state->next_target_index].start_frame) {
    CUT_LOAD_CAMERA_STATE *started =
        &state->states
             [system->target_camera_map[state->targets[state->next_target_index]
                                            .target_index]];
    started->flags |= 2;
    started->event_index = state->next_target_index;
    ++state->next_target_index;
  }
  while (state->next_target_index > 0 &&
         frame < state->targets[state->next_target_index - 1].start_frame) {
    --state->next_target_index;
    CUT_LOAD_CAMERA_STATE *rewound =
        &state->states
             [system->target_camera_map[state->targets[state->next_target_index]
                                            .target_index]];
    rewound->flags |= 2;
    rewound->event_index = state->next_target_index;
  }
  if (state->camera_index >= 0) {
    CutSceneCameraCTRL = 1;
    cutscenecamchange = 2;
  } else {
    CutSceneCameraCTRL = 0;
  }
  if (state->camera_index < 0) {
    return;
  }
  index = state->camera_index;
  if ((u32)index >= (u32)system->count) {
    Unk_006c8d20();
  }
  camera = &system->cameras[index];
  CUT_LOAD_CAMERA_STATE *camera_state = &state->states[index];
  cutscenecam_focalLength = (f32)(camera->focal_length * (f64)1.3f);
  cutscenecam_fstop = camera->f_stop;
  if ((camera->flags & 1) == 0 ||
      camera->animation_node >= NuAnimNumNodes(system->animation)) {
    cutscenecammtx = *(numtx_s *)&camera->matrix;
  } else {
    if ((instance->scene->version & 0xff) >= 5 &&
        system->focus_animation != NULL &&
        (*(u32 *)system->focus_animation & 0xffffff00) == 0x414e4900) {
      f32 *values = NuAnimCurveExtractAllNodeCurves_3(
          system->focus_animation, camera->animation_node,
          instance->render_frame, NULL);
      cutscenecam_fstop = values[2];
      cutscenecam_focalLength = (f32)(values[0] * (f64)1.3f);
    }
    if ((*(u32 *)system->animation & 0xffffff00) == 0x414e4900) {
      FUN_0072d640((Unk0072d640Anim *)system->animation, camera->animation_node,
                   instance->render_frame, &cutscenecammtx);
    } else {
      Unk_006c8d20();
    }
  }
  if ((instance->flags_88 & 0x80) != 0) {
    NuMtxMul(&cutscenecammtx, &cutscenecammtx, (numtx_s *)&instance->matrix);
  }
  set_cutscenecammtx = 1;
  if (system->focus_state_animation != NULL) {
    i32 focus_index = state->focus_index;
    if (focus_index >= 0 && instance->scene->locator_system != NULL) {
      CUT_LOAD_LOCATOR *locator =
          &instance->scene->locator_system->locators[focus_index];
      if (locator->animation != NULL) {
        NUMTX focus_matrix;
        NuGCutLocatorCalcMtx(locator, frame, &focus_matrix, NULL);
        if ((locator->flags & CUTLOC_PIVOT) != 0) {
          NuMtxPreTranslate((numtx_s *)&focus_matrix,
                            (nuvec_s *)&locator->pivot);
        }
        if ((instance->flags_88 & 0x80) != 0) {
          NuMtxMul((numtx_s *)&focus_matrix, (numtx_s *)&focus_matrix,
                   (numtx_s *)&instance->matrix);
        }
        NuMtxGetTranslation((numtx_s *)&focus_matrix, &cutscenecam_focusloc);
        cutscenecam_usefocusloc = 1;
      }
    }
  }
  if (!cutscenecam_usefocusloc) {
    cutscenecam_fstop = 0.0f;
  }
  if ((camera_state->flags & 2) == 0) {
    return;
  }
  CUT_LOAD_CAMERA_TARGET *target = &state->targets[camera_state->event_index];
  f32 duration = NuFabs(target->duration);
  i32 reverse = CutGlobal::NuFsign(target->duration) < 0.0f;
  if (reverse && frame >= target->start_frame + duration) {
    camera_state->flags &= ~2;
    return;
  }
  NUVEC translation = *(NUVEC *)&cutscenecammtx.m30;
  NUMTX look_at = *(NUMTX *)&cutscenecammtx;
  NuMtxLookAtZ((numtx_s *)&look_at, (nuvec_s *)target->target);
  f32 blend;
  if (duration > 0.01f) {
    blend = (frame - target->start_frame) / duration;
    if (blend > 1.0f) {
      reverse = 1;
    } else if (blend < 0.0f) {
      reverse = 0;
    }
  } else {
    blend = 1.0f;
  }
  if (reverse) {
    blend = 1.0f - blend;
  }
  NUQUAT target_rotation;
  NUQUAT camera_rotation;
  NUQUAT blended_rotation;
  NuMtxToQuat(&look_at, &target_rotation);
  NuMtxToQuat((NUMTX *)&cutscenecammtx, &camera_rotation);
  NuQuatSlerp(&blended_rotation, &camera_rotation, &target_rotation, blend);
  NuQuatToMtx(&blended_rotation, (NUMTX *)&cutscenecammtx);
  *(NUVEC *)&cutscenecammtx.m30 = translation;
}

struct CutNUMTL {
  char pad0[0x74];
  i16 texture_id; // 0x74
  char pad76[0xa];
  f32 delta_u; // 0x80
  f32 delta_v; // 0x84
};
typedef struct CutNUMTL NUMTL;
typedef struct nuhgobj_texture_anim_s { // size 0x20
  char *name;                           // 0x00
  u32 unknown_04;                       // 0x04
  i16 *frames;                          // 0x08
  i16 frame_count;                      // 0x0c
  i16 unknown_0e;                       // 0x0e
  NUMTL *material;                      // 0x10
  u8 unknown_14[12];                    // 0x14
} CUT_HGOBJ_TEXTURE_ANIM;
struct NUHGOBJ_EVAL {
  u8 unknown_0[0xc];                // 0x00
  NUMTL **materials;                // 0x0c
  u8 unknown_10[0x64 - 0x10];       // 0x10
  CUT_HGOBJ_TEXTURE_ANIM *textures; // 0x64
};
void NuHGobjEvalAnim2(NUHGOBJ_EVAL *object, ANI3_HEADER *animation, f32 time,
                      i32 override_count, NUHGOBJ_JOINT_OVERRIDE *overrides,
                      NUMTX *matrices);
void NuVec4MtxRotateVU0(NUVEC4 *out, NUVEC4 *input, NUMTX *matrix);
void NuMtlUpdate(numtl_s *mtl);

static void CutSceneLocatorLookAtUpdate(CUT_LOAD_LOCATOR_INSTANCE *instance,
                                        CUT_LOAD_LOCATOR *locator, f32 frame,
                                        NUMTX *parent, INSTNUGCUTSCENE *owner) {
  CUT_LOOKAT_STATE *state;
  NUHGOBJ_EVAL *hierarchy;
  NUMTL *eye_material;
  CUT_LOAD_CHARACTER *character;
  CUT_LOAD_CHARACTER_INSTANCE *character_instance;
  NUMTL *material;
  NUMTX character_matrix;
  NUMTX joint_offset;
  NUMTX joint_world;
  NUMTX inverse;
  NUMTX matrices[256];
  NUVEC4 direction;
  NUVEC4 local_direction;
  f32 *values;
  NUVEC4 position;
  f32 x = 0.0f;
  f32 y = 0.0f;
  f32 amount;
  f32 limit;
  f32 dx;
  f32 dy;
  i32 visible;
  i32 first;
  i32 second;
  i32 minimum_frame = 0;
  i32 selected_frame;
  u32 animation_index;
  f32 animation_rate;
  f32 blend;
  f32 start;
  i32 layers;
  if ((locator->animation->prefix.header.magic & 0xffffff00) != 0x414e4900) {
    return;
  }
  state = (CUT_LOOKAT_STATE *)instance->effect.index;
  instGetLookAtLocatorInfo(owner, (LkState *)state);
  if (state->character == 0 || state->hierarchy == NULL) {
    return;
  }
  hierarchy = state->hierarchy;
  values = NuGCutLocatorCalcMtx(locator, frame, matrices, NULL);
  if ((locator->flags & CUTLOC_PIVOT) != 0) {
    NuMtxPreTranslate(matrices, &locator->pivot);
  }
  if (parent != NULL) {
    NuMtxMul(matrices, matrices, parent);
  }
  position.x = matrices[0].m30;
  position.y = matrices[0].m31;
  position.z = matrices[0].m32;
  // NOLINTNEXTLINE(bugprone-incorrect-roundings): rounds half away from zero.
  first = values[3] < 0.0f ? (i32)((f64)values[3] - 0.5)
                           : (i32)((f64)values[3] + 0.5);
  // NOLINTNEXTLINE(bugprone-incorrect-roundings): rounds half away from zero.
  second = values[4] < 0.0f ? (i32)((f64)values[4] - 0.5)
                            : (i32)((f64)values[4] + 0.5);
  if (state->secondary_material != 0) {
    if (first != 0) {
      character =
          &owner->scene->character_system->characters[state->character - 1];
      character_instance =
          &owner->character_instance->characters[state->character - 1];
      NuGCutCharAnimProcess(character, character_instance->frame_a,
                            &character_matrix, &visible, &animation_index,
                            &animation_rate, &blend, &start, &layers);
      if (visible == 0) {
        return;
      }
      NuHGobjEvalAnim2(hierarchy, character->face_animation,
                       character_instance->frame_a, 0, NULL, matrices);
      CutGetJointOverrideMatrix((HgObjView *)hierarchy, state->joint - 1,
                                &joint_offset);
      NuMtxMulVU0(&joint_world, &joint_offset, &matrices[state->joint - 1]);
      NuMtxMulVU0(&joint_world, &joint_world, &character_matrix);
      direction.x = joint_world.m30 - position.x;
      direction.y = joint_world.m31 - position.y;
      direction.z = joint_world.m32 - position.z;
      direction.w = 0.0f;
      NuMtxTranspose(&inverse, &joint_world);
      NuVec4MtxRotateVU0(&local_direction, &direction, &inverse);
      NuVecNorm((NUVEC *)&local_direction, (NUVEC *)&local_direction);
      if ((f64)local_direction.z > 0.10000000149011612) {
        x = local_direction.x * 0.5;
        y = local_direction.y * 0.5;
      } else {
        y = 0.0f;
        x = 0.0f;
      }
    }
    eye_material = hierarchy->materials[state->secondary_material - 1];
    if ((f64)x > 0.23999999463558197) {
      x = 0.24f;
    }
    if ((f64)x < -0.23999999463558197) {
      x = -0.24f;
    }
    do {
      union {
        f32 value;
        u32 bits;
      } storage;
      u32 bits;
      storage.value = x;
      bits = storage.bits;
      bits &= 0x7fffffff;
      storage.bits = bits;
      amount = storage.value;
    } while (0);
    selected_frame = (i32)(((f64)amount / -0.23999999463558197) * 8192.0);
    limit = (f32)(((f64)NuCosApprox(-selected_frame) - 0.699999988079071) *
                  0.18000000715255737 / 0.30000001192092896);
    if (y > limit) {
      y = limit;
    }
    if (y < -limit) {
      y = -limit;
    }
    dx = (f32)(((f64)x - eye_material->delta_u) * 0.125);
    eye_material->delta_u += dx;
    dy = (f32)((-(f64)y - eye_material->delta_v) * 0.125);
    eye_material->delta_v += dy;
    if (eye_material->delta_v < -0.15f) {
      minimum_frame = 1;
    }
  }
  if (state->texture == 0) {
    return;
  }
  if (second != 0) {
    state->blend = owner->elapsed * 30.0 + state->blend;
    if (state->blend > 3.0f) {
      state->blend = 3.0f;
    }
  } else {
    state->blend = state->blend - owner->elapsed * 10.0;
    if (state->blend < 0.0f) {
      state->blend = 0.0f;
    }
  }
  // NOLINTNEXTLINE(bugprone-incorrect-roundings): rounds the blend to the
  // nearest frame.
  selected_frame = (i32)((f64)state->blend + 0.5);
  if (selected_frame < minimum_frame) {
    selected_frame = minimum_frame;
  }
  material = hierarchy->materials[state->material - 1];
  if (selected_frame < hierarchy->textures[state->texture - 1].frame_count) {
    material->texture_id =
        hierarchy->textures[state->texture - 1].frames[selected_frame];
    NuMtlUpdate((numtl_s *)material);
  }
}

CUT_SCENE_LOAD *RelocateCutScene(CUT_SCENE_LOAD *source, VARIPTR *buffer) {
  CUT_SCENE_LOAD *scene;
  i32 delta;
  buffer->addr = (buffer->addr + 3) & ~3;
  scene = (CUT_SCENE_LOAD *)buffer->void_ptr;
  delta = (i32)scene - (i32)source;
  if (delta != 0) {
    source->string_delta = delta;
    source->relocation_delta = delta;
    NuMemCpy(scene, source, source->loaded_size);
    NuGCutSceneFixPtrs(scene, delta, 1);
  }
  buffer->addr += scene->loaded_size;
  return scene;
}

void CutScriptExecute(CsNode *node, void *scene, cut_trigger_set_s *set) {
  instnugcutscene_s *instance;
  instnugcutscene_s *chain;
  CsHandle special;
  CsAppCommand *command;
  i32 count;
  i32 done;
  for (; node != NULL; node = node->next) {
    done = 0;
    switch (node->type) {
    case 0:
      instance = (instnugcutscene_s *)instNuGCutSceneFindActive(node->a.name);
      if (instance != NULL) {
        instNuGCutSceneStart(instance);
        done = 1;
      }
      Unk_006c8d40(node->a.name);
      break;
    case 1:
      instance = (instnugcutscene_s *)instNuGCutSceneFindActive(node->a.name);
      if (instance != NULL) {
        instNuGCutScenePlay(instance, node->b.value);
        done = 1;
      }
      if (node->b.value != 0) {
        Unk_006c8d40(node->a.name);
      } else {
        Unk_006c8d40(node->a.name);
      }
      break;
    case 2:
      instance = (instnugcutscene_s *)instNuGCutSceneFindActive(node->a.name);
      chain = (instnugcutscene_s *)instNuGCutSceneFindActive(node->b.name);
      if (instance != NULL && chain != NULL) {
        if (instance->scene == NULL) {
          Unk_006c8d20();
        }
        instance->chained_instance = chain;
        done = 1;
      }
      Unk_006c8d40(node->a.name, node->b.name);
      break;
    case 3:
      instance = (instnugcutscene_s *)instNuGCutSceneFindActive(node->a.name);
      if (instance != NULL) {
        count = node->b.value;
        if (count > 31) {
          Unk_006c8d40(count);
          count = 31;
        }
        instance->repeat_count = count;
        done = 1;
      }
      Unk_006c8d40(node->a.name, node->b.value);
      break;
    case 4:
      instance = (instnugcutscene_s *)instNuGCutSceneFindActive(node->a.name);
      if (instance != NULL) {
        Unk_006cf0c0(instance);
        done = 1;
      }
      Unk_006c8d40(node->a.name);
      break;
    case 5:
      if (set != NULL) {
        SetUnk006ce710Flag((Unk006ce710 *)set, node->b.name,
                           (i8)node->a.bytes[0], (i8)node->a.bytes[1]);
        done = 1;
      }
      if (node->a.bytes[1] != 0) {
        Unk_006c8d40((char *)((i8)node->a.bytes[0]), node->b.name);
      } else {
        Unk_006c8d40((char *)((i8)node->a.bytes[0]), node->b.name);
      }
      break;
    case 6:
      if (set != NULL) {
        ResetUnk006ce710Entry((Unk006ce710 *)set, node->a.name);
        done = 1;
      }
      Unk_006c8d40(node->a.name);
      break;
    case 7:
      if (scene != NULL &&
          NuSpecialFind((nugscn_s *)scene, (nuhspecial_s *)&special,
                        node->b.name, 1) != 0) {
        if (node->a.bytes[0] != 0) {
          special.special->instance->flags |= 1;
        } else {
          special.special->instance->flags &= ~1;
        }
        done = 1;
      }
      Unk_006c8d40(node->b.name);
      break;
    case 8:
      if (node->a.param < 32 && set->params[node->a.param] == node->b.value) {
        Unk_006c8d40((char *)(node->a.param), node->b.value);
        CutScriptExecute(node->c, scene, set);
      } else {
        Unk_006c8d40((char *)(node->a.param), node->b.value);
        CutScriptExecute(node->d, scene, set);
      }
      break;
    case 9:
      if (node->a.param < 32) {
        set->params[node->a.param] = (i8)node->b.value;
        done = 1;
      }
      Unk_006c8d40((char *)(node->a.param), node->b.value);
      break;
    case 10:
      if (CutTriggerIsPulled((Unk006ce780 *)set, node->a.name) != 0) {
        Unk_006c8d40(node->a.name);
        CutScriptExecute(node->b.block, scene, set);
      } else {
        Unk_006c8d40(node->a.name);
        CutScriptExecute(node->c, scene, set);
      }
      break;
    case 11:
      CutTriggerEnable((Unk006ce780 *)set, node->a.name);
      Unk_006c8d40(node->a.name);
      continue;
    case 12:
      instance = (instnugcutscene_s *)instNuGCutSceneFindActive(node->a.name);
      if (instance != NULL) {
        instance->flags_88 |= 4;
        done = 1;
      }
      Unk_006c8d40(node->a.name);
      break;
    case 13:
      instance = (instnugcutscene_s *)instNuGCutSceneFindActive(node->a.name);
      if (instance != NULL) {
        instance->flags_88 &= ~4;
        done = 1;
      }
      Unk_006c8d40(node->a.name);
      break;
    case 14:
      command = g_unk00ad75dc;
      Unk_006c8d40(command->name);
      for (; command != NULL && command->name != NULL; ++command) {
        if (NuStrICmp(node->a.name, command->name) == 0) {
          if (command->fn != NULL) {
            command->fn(node->b.name);
            done = 1;
          }
          break;
        }
      }
      if (done) {
        continue;
      }
      break;
    }
    if (done == 0) {
      Unk_006c8d40();
    }
  }
}

int NuStrNICmp(const char *a, const char *b, int n);

i32 CutScriptRun(CUT_SCRIPT *scripts, char *name, NUGSCN *scene,
                 CUT_TRIGGER_SET *set) {
  CsAppCommand *command = g_unk00ad75dc;
  if (NuStrNICmp(name, "Fn", 2) == 0) {
    for (; command != NULL && command->name != NULL; command++) {
      if (NuStrICmp(name + 2, command->name) == 0) {
        Unk_006c8d40(name);
        if (command->fn != NULL)
          command->fn(0);
        return 0;
      }
    }
    return 0;
  }
  for (CUT_SCRIPT *script = scripts; script != NULL; script = script->next) {
    if (NuStrICmp(script->name, name) == 0) {
      Unk_006c8d40(name);
      CutScriptExecute((CsNode *)script->nodes, scene,
                       (cut_trigger_set_s *)set);
      return 0;
    }
  }
  Unk_006c8d40(name);
  return 0;
}

void CutTriggerFire(CUT_TRIGGER_SET *set, CUT_TRIGGER_ENTRY *entry,
                    CUT_TRIGGER_STATE *state, i32 on) {
  char buf[32];
  if (on) {
    Unk_006c8d40(entry->name, entry->name);
    state->pulled |= 1;
    CutScriptRun(set->scripts, entry->name, set->scene, set);
  } else {
    sprintf(buf, "reset_%s", entry->name);
    Unk_006c8d40(entry->name, buf);
    state->pulled &= ~1;
    CutScriptRun(set->scripts, buf, set->scene, set);
  }
}

void CutTriggerUpdate(NUVEC *pos, f32 radius, i32 include_hidden) {
  for (CUT_TRIGGER_SET *set = g_unk00ad74d4; set != NULL; set = set->next) {
    CUT_TRIGGER_FILE *file = set->file;
    NUGSCN *gscene = set->scene;
    if (set->flags & 1)
      continue;
    for (i32 i = 0; i < file->count; i++) {
      CUT_TRIGGER_ENTRY *entry = &file->entries[i];
      CUT_TRIGGER_STATE *state = &set->states[i];
      i32 inside = 0;
      if (state->state == 0xff &&
          (!(state->pulled & 1) || (entry->flags & 4))) {
        switch (entry->kind) {
        case 0:
          inside = 1;
          break;
        case 1:
          if ((entry->flags & 8) && include_hidden == 0 && !(state->pulled & 1))
            break;
          if (entry->scene_instance >= 0) {
            nuinstance_s *instance = &gscene->instances[entry->scene_instance];
            if (!(instance->flags & 1))
              break;
            if (instance->animation != NULL)
              inside = CutTriggerEntryTestMtx(entry, &instance->animation->mtx,
                                              pos, radius);
            else
              inside =
                  CutTriggerEntryTestMtx(entry, &instance->mtx, pos, radius);
          } else {
            inside = CutTriggerEntryTest(entry, pos, radius);
          }
          break;
        }
      }
      if (inside) {
        if (!(state->pulled & 1))
          CutTriggerFire(set, entry, state, 1);
      } else if ((state->pulled & 1) && (entry->flags & 4)) {
        CutTriggerFire(set, entry, state, 0);
      }
    }
  }
}

i32 CutTriggerHit(NUVEC *pos, f32 radius, i16 amount) {
  for (CUT_TRIGGER_SET *set = g_unk00ad74d4; set != NULL; set = set->next) {
    CUT_TRIGGER_FILE *file = set->file;
    NUGSCN *gscene = set->scene;
    if (set->flags & 1)
      continue;
    for (i32 i = 0; i < file->count; i++) {
      CUT_TRIGGER_ENTRY *entry = &file->entries[i];
      CUT_TRIGGER_STATE *state = &set->states[i];
      if ((state->pulled & 1) || state->state != 0xff)
        continue;
      switch (entry->kind) {
      case 2:
        if (entry->scene_instance >= 0) {
          nuinstance_s *instance = &gscene->instances[entry->scene_instance];
          if (!(instance->flags & 1))
            break;
          if (instance->animation != NULL) {
            if (CutTriggerEntryTestMtx(entry, &instance->animation->mtx, pos,
                                       radius) != 0) {
              state->count += amount;
              if (state->count >= entry->threshold)
                CutTriggerFire(set, entry, state, 1);
              return 1;
            }
          } else if (CutTriggerEntryTestMtx(entry, &instance->mtx, pos,
                                            radius) != 0) {
            state->count += amount;
            if (state->count >= entry->threshold)
              CutTriggerFire(set, entry, state, 1);
            return 1;
          }
        } else if (CutTriggerEntryTest(entry, pos, radius) != 0) {
          state->count += amount;
          if (state->count >= entry->threshold)
            CutTriggerFire(set, entry, state, 1);
          return 1;
        }
        break;
      }
    }
  }
  return 0;
}

// from saga-pc nu2api/cutscene_include.cpp (instNuGCutLocatorUpdate)
void FUN_006d0ba0(INSTNUGCUTSCENE *owner, CUT_LOAD_LOCATOR_SYSTEM *system,
                  CUT_LOAD_LOCATOR_INSTANCE *instance,
                  CUT_LOAD_LOCATOR *locator, f32 frame, NUMTX *parent,
                  i32 paused) {
  CUT_LOAD_LOCATOR_TYPE *type = &system->types[locator->type_index];
  if ((type->flags & CUTLOCATOR_DEBRIS) != 0) {
    if (paused == 0) {
      CutSceneLocatorDebrisUpdate(locator, system, instance, frame, parent);
    }
  } else if ((type->flags & CUTLOCATOR_FUNCTION) != 0) {
    if (type->function_index != 0xffff) {
      if (CutSceneLocatorFunctions[type->function_index].update != NULL) {
        CutSceneLocatorFunctions[type->function_index].update(
            owner, system, instance, locator, frame, parent, paused);
      }
    }
  } else if ((type->flags & CUTLOCATOR_VFX) != 0) {
    if (paused == 0) {
      CutSceneLocatorVfxUpdate(system, locator, instance, frame, parent);
    }
  } else if ((type->flags & CUTLOCATOR_SFX) != 0) {
    if (NuCutSceneSFXUpdate != NULL && owner->rate != 0.0f) {
      NuCutSceneSFXUpdate(system, instance, locator, frame, parent, paused);
    }
  } else if ((type->flags & CUTLOCATOR_LOOK_AT) != 0) {
    if (paused == 0) {
      CutSceneLocatorLookAtUpdate(instance, locator, frame, parent, owner);
    }
  }
}

void FUN_006d0ba0(INSTNUGCUTSCENE *owner, CUT_LOAD_LOCATOR_SYSTEM *system,
                  CUT_LOAD_LOCATOR_INSTANCE *instance,
                  CUT_LOAD_LOCATOR *locator, f32 frame, NUMTX *parent,
                  i32 paused);

struct CutRigidAnim_s;
i32 StateAnimEvaluate(struct TfAnim *animation, u8 *idx, u8 *out, f32 t);
extern "C" void NuSpecialSetVisibility(void *special, int visible);
int NuSpecialGetVisibilityFn(nuhspecial_s *sp);
void NuGCutRigidCalcMtx(struct cut_load_rigid_s *rigid, f32 frame,
                        NUMTX *matrix);
void NuSpecialSetDrawMtx(nuhspecial_s *special, numtx_s *matrix);
int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);

void FUN_006d0ce0(void *inst_p, f32 frame, i32 paused) {
  instnugcutscene_s *inst = (instnugcutscene_s *)inst_p;
  cut_scene_load_s *scene = inst->scene;
  cut_load_rigid_system_s *system = scene->rigid_system;
  cut_load_rigid_instance_system_s *objects = inst->rigid_instance;
  u8 visible = 0;
  i32 i;
  for (i = 0; i < system->count; ++i) {
    cut_load_rigid_s *rigid = &system->rigids[i];
    cut_load_rigid_instance_s *object = &objects->rigids[i];
    numtx_s matrix;
    if ((rigid->flags & 2) && !(inst->flags_8c & 0x2000)) {
      continue;
    }
    if (!(rigid->flags & 4) || (inst->flags_8c & 0x2000)) {
      continue;
    }
    if (rigid->state_animation != NULL &&
        StateAnimEvaluate((struct TfAnim *)rigid->state_animation,
                          &object->state_index, &visible, frame) != 0) {
      if (visible != 0) {
        NuSpecialSetVisibility(&object->special, 1);
      } else {
        NuSpecialSetVisibility(&object->special, 0);
      }
    }
    if (NuSpecialGetVisibilityFn(&object->special) == 0) {
      continue;
    }
    NuGCutRigidCalcMtx((struct cut_load_rigid_s *)rigid, frame, &matrix);
    if (inst->flags_88 & 0x80) {
      NuMtxMul(&matrix, &matrix, &inst->matrix);
    }
    NuSpecialSetDrawMtx(&object->special, &matrix);
    if (NuSpecialGetVisibilityFn(&object->special) != 0 &&
        rigid->locator_index != 0xff) {
      cut_load_locator_system_s *locators = scene->locator_system;
      cut_load_locator_instance_system_s *states = inst->locator_instance;
      for (i32 j = 0; j < rigid->uses_locator; ++j) {
        i32 index = rigid->locator_index + j;
        FUN_006d0ba0(inst, locators, &states->locators[index],
                     &locators->locators[index], frame, (numtx_s *)&matrix,
                     paused);
      }
    }
  }
}

static __declspec(noinline) void FUN_006d0e90(void *inst, f32 frame) {
  FUN_006d0ce0(inst, frame, 0);
}

void FUN_006d0eb0(void *inst_p, f32 frame, i32 paused) {
  instnugcutscene_s *inst = (instnugcutscene_s *)inst_p;
  cut_scene_load_s *scene = inst->scene;
  cut_load_rigid_system_s *system = scene->rigid_system;
  cut_load_rigid_instance_system_s *objects = inst->rigid_instance;
  u8 visible;
  i32 i;
  for (i = 0; i < system->count; ++i) {
    cut_load_rigid_s *rigid = &system->rigids[i];
    cut_load_rigid_instance_s *object = &objects->rigids[i];
    numtx_s matrix;
    if (!(rigid->flags & 2) || !(rigid->flags & 4)) {
      continue;
    }
    if (rigid->state_animation != NULL &&
        StateAnimEvaluate((struct TfAnim *)rigid->state_animation,
                          &object->state_index, &visible, frame) != 0) {
      object->visible = visible != 0;
    }
    if (object->visible == 0) {
      continue;
    }
    NuGCutRigidCalcMtx((struct cut_load_rigid_s *)rigid, frame, &matrix);
    if (inst->flags_88 & 0x80) {
      NuMtxMul(&matrix, &matrix, &inst->matrix);
    }
    if (inst->alpha == 1.0f) {
      NuSpecialDrawAt(&object->special, &matrix);
    } else {
      NuSpecialDrawAtAlpha(&object->special, &matrix, inst->alpha);
    }
    if (g_cutsceneCallback_ad75b4 != NULL) {
      ((void (*)(cut_load_rigid_s *, nuhspecial_s *,
                 numtx_s *))g_cutsceneCallback_ad75b4)(rigid, &object->special,
                                                       &matrix);
    }
    if ((*(void (*(*))(cut_load_rigid_s *rigid,
                       numtx_s *matrix))&g_unk00ad75b0) != NULL) {
      (*(void (*(*))(cut_load_rigid_s *rigid, numtx_s *matrix))&g_unk00ad75b0)(
          rigid, &matrix);
    }
    if (rigid->locator_index != 0xff) {
      cut_load_locator_system_s *locators = scene->locator_system;
      cut_load_locator_instance_system_s *states = inst->locator_instance;
      for (i32 j = 0; j < rigid->uses_locator; ++j) {
        i32 index = rigid->locator_index + j;
        FUN_006d0ba0(inst, locators, &states->locators[index],
                     &locators->locators[index], frame, (numtx_s *)&matrix,
                     paused);
      }
    }
  }
}

void FUN_006d0ce0(void *inst, f32 t, i32 a);
void CutSceneEndCharactersPC(struct instnugcutscene_s *owner, f32 frame);

extern u8 ForcePlayEndFrame;
void instNuGCutSceneEndButNotSystems(struct instnugcutscene_s *cs);

void FUN_006cf820(instnugcutscene_s *instance, f32 frame);

void FUN_006d1080(instnugcutscene_s *instance) {
  if (0) {
    // Something in this object calls these and the call is optimised out: the
    // original has a copy of each. Which function it is isn't known.
    Nu3dIncludesMtxFlipZ(0);
    FUN_006d0e90(0, 0);
  }
  instance->render_frame = instance->current_frame;
  cut_scene_load_s *scene = instance->scene;
  if (instance->flags_88 & 0x40000) {
    if (g_unk0099f178 != 0 && instance->camera_instance != NULL) {
      FUN_006cf820(instance, scene->duration - instance->current_frame);
    }
    if (g_unk0099f180 != 0 && instance->character_instance != NULL) {
      GCutsceneFireItemCallback2(
          instance, scene->duration - instance->render_frame, (void *)1);
    }
    if (instance->trigger_instance != NULL) {
      CutSceneTriggerSysUpdate(instance,
                               scene->duration - instance->render_frame);
    }
    if (g_unk0099f17c != 0 && instance->rigid_instance != NULL) {
      FUN_006d0ce0(instance, scene->duration - instance->render_frame, 1);
    }
  } else {
    if (g_unk0099f178 != 0 && instance->camera_instance != NULL) {
      FUN_006cf820(instance, instance->current_frame);
    }
    if (g_unk0099f180 != 0 && instance->character_instance != NULL) {
      GCutsceneFireItemCallback2(instance, instance->render_frame, (void *)1);
    }
    if (instance->trigger_instance != NULL) {
      CutSceneTriggerSysUpdate(instance, instance->render_frame);
    }
    if (g_unk0099f17c != 0 && instance->rigid_instance != NULL) {
      FUN_006d0ce0(instance, instance->render_frame, 1);
    }
  }
}

void FUN_006d1200(instnugcutscene_s *inst) {
  cut_scene_load_s *scene = inst->scene;
  instNuGCutSceneEndButNotSystems(inst);
  inst->current_frame = scene->duration;
  inst->flags_8c &= 0xffffffbf;
  inst->flags_88 = (inst->flags_88 & 0xfffffffd) | 0x1000;
  ForcePlayEndFrame = 1;
  if (inst->flags_88 & 0x40000) {
    if (scene->rigid_system != 0) {
      FUN_006d0ce0(inst, (f32)(inst->scene->duration - inst->current_frame), 0);
    }
    if (inst->character_instance != 0) {
      CutSceneEndCharactersPC(inst,
                              inst->scene->duration - inst->current_frame);
    }
  } else {
    if (scene->rigid_system != 0) {
      FUN_006d0ce0(inst, inst->current_frame, 0);
    }
    if (inst->character_instance != 0) {
      CutSceneEndCharactersPC(inst, inst->current_frame);
    }
  }
  CUT_LOAD_LOCATOR_INSTANCE_SYSTEM *ia8 = inst->locator_instance;
  if (ia8 != NULL) {
    CutSceneEndLocatorsPC((CUT_LOAD_LOCATOR_INSTANCE_SYSTEM *)ia8,
                          (CUT_LOAD_LOCATOR_SYSTEM *)scene->locator_system);
  }
  ForcePlayEndFrame = 0;
  {
    CUT_LOAD_CAMERA_INSTANCE *q = inst->camera_instance;
    if (q != NULL && q->camera_index >= 0) {
      CutSceneCameraCTRL = 0;
    }
  }
}

void FUN_006d1300(instnugcutscene_s *inst) {
  inst->current_frame = 1.0f;
  inst->flags_88 &= 0xffffeffd;
  inst->render_frame = 1.0f;
  inst->flags_8c &= 0xffffffbf;
  cut_scene_load_s *scene = inst->scene;
  if (inst->flags_88 & 0x40000) {
    if (scene->rigid_system != 0) {
      FUN_006d0ce0(inst, (f32)(scene->duration - 1.0), 0);
    }
    if (inst->character_instance != 0) {
      CutSceneEndCharactersPC(inst,
                              inst->scene->duration - inst->current_frame);
    }
  } else {
    if (scene->rigid_system != 0) {
      FUN_006d0ce0(inst, 1.0f, 0);
    }
    if (inst->character_instance != 0) {
      CutSceneEndCharactersPC(inst, inst->current_frame);
    }
  }
  if (inst->locator_instance != NULL) {
    CutSceneEndLocatorsPC(
        (CUT_LOAD_LOCATOR_INSTANCE_SYSTEM *)inst->locator_instance,
        (CUT_LOAD_LOCATOR_SYSTEM *)scene->locator_system);
  }
  CUT_LOAD_CAMERA_INSTANCE *q = inst->camera_instance;
  if (q != NULL && q->camera_index >= 0) {
    CutSceneCameraCTRL = 0;
  }
}

static void FUN_006d13f0(instnugcutscene_s *inst, u16 flag) {
  u32 flags = (inst->flags_88 & 0xfffffffd) | ((flag & 1) << 1) | 0x1000 | 1;
  cut_scene_load_s *scene = inst->scene;
  inst->current_frame = scene->duration;
  inst->flags_88 = flags;
  inst->flags_8c = (inst->flags_8c & 0xffffffbf) | ((flag & 1) << 6);
  ForcePlayEndFrame = 1;
  if (inst->flags_88 & 0x40000) {
    if (scene->rigid_system != 0) {
      FUN_006d0ce0(inst, (f32)(inst->scene->duration - inst->current_frame), 0);
    }
  } else {
    if (scene->rigid_system != 0) {
      FUN_006d0ce0(inst, inst->current_frame, 0);
    }
  }
  if (inst->locator_instance != NULL) {
    CutSceneEndLocatorsPC(
        (CUT_LOAD_LOCATOR_INSTANCE_SYSTEM *)inst->locator_instance,
        (CUT_LOAD_LOCATOR_SYSTEM *)scene->locator_system);
  }
  ForcePlayEndFrame = 0;
  CUT_LOAD_CAMERA_INSTANCE *q = inst->camera_instance;
  if (q != NULL && q->camera_index >= 0) {
    CutSceneCameraCTRL = 0;
  }
}

// name is a pairing hint (saga-pc-guess): verify
void instNuGCutSceneJumpToEnd(instnugcutscene_s *inst) {
  FUN_006d13f0(inst, 0);
}

// name is a pairing hint (saga-pc-guess): verify
void instNuGCutSceneJumpToEndFlagged(instnugcutscene_s *inst) {
  FUN_006d13f0(inst, 1);
}

numtx_s *NuCameraGetMtx(void);
void instNuGCutSceneStart(instnugcutscene_s *instance);
void copyAnims(cut_scene_load_s *target, cut_scene_load_s *source);
void CutSceneSwapStreamAsset(instnugcutscene_s *instance);

// Per-frame update of one cutscene instance.
void FUN_006d14e0(instnugcutscene_s *instance, i32 paused, i32 skip,
                  f32 elapsed) {
  f32 overflow;
  f64 end_frame;
  instance->flags_8c &= ~CUT_PLAY_CAMERA_CHANGED;
  instance->synchro = g_cutCounter_ad754c;
  cut_scene_load_s *scene = instance->scene;
  if ((instance->flags_88 & CUT_INST_SUSPENDED) != 0 ||
      (scene->flags & 8) != 0) {
    return;
  }
  instance->elapsed = elapsed;
  if ((*(void (*(*))(instnugcutscene_s *instance))&g_unk00ad75c0) != NULL &&
      (scene->flags & 4) != 0 && instance->sfx_fixup) {
    numtx_s *camera = (numtx_s *)NuCameraGetMtx();
    if (camera != NULL && camera->m30 < instance->bounds_max.x &&
        camera->m30 > instance->bounds_min.x &&
        camera->m31 < instance->bounds_max.y &&
        camera->m31 > instance->bounds_min.y &&
        camera->m32 < instance->bounds_max.z &&
        camera->m32 > instance->bounds_min.z) {
      (*(void (*(*))(instnugcutscene_s *instance))&g_unk00ad75c0)(instance);
    }
  }
  instance->flags_88 &= ~CUT_INST_SKIPPING;
  if (instance->skip_countdown != 0 &&
      (instance->flags_88 & CUT_INST_ADVANCING) == 0 &&
      instance->skip_frames != 0) {
    instance->skip_frames--;
    instance->flags_88 |= CUT_INST_SKIPPING;
    paused = 1;
  }
  if ((instance->flags_88 & CUT_INST_PLAYING) == 0) {
    if ((instance->flags_88 & CUT_INST_ADVANCING) != 0 ||
        (instance->flags_88 & CUT_INST_AUTO_START) == 0) {
      return;
    }
    instNuGCutSceneStart(instance);
  }
  if ((scene->flags & 8) != 0 &&
      (instance->flags_88 & CUT_INST_NEXT_STREAM_READY) == 0) {
    return;
  }
  if (instance->scene->version >= 2) {
    if ((instance->flags_88 & CUT_INST_STREAMED) != 0 &&
        (*(instnugcutscene_s **)&g_cutSceneLoadingInstance) == NULL &&
        (instance->flags_88 & CUT_INST_NEXT_STREAM_READY) == 0 &&
        instance->stream_index != instance->saved_scene->last_stream) {
      (*(instnugcutscene_s **)&g_cutSceneLoadingInstance) = instance;
    } else if (instance->queued_stream_instance != NULL &&
               (*(instnugcutscene_s **)&g_cutSceneLoadingInstance) == NULL &&
               instance->stream_index == instance->saved_scene->last_stream) {
      (*(instnugcutscene_s **)&g_cutSceneLoadingInstance) =
          instance->queued_stream_instance;
      instance->queued_stream_instance = NULL;
    }
  }
  instNuGCutSceneClipTest(instance);
  if ((instance->flags_88 & CUT_INST_VISIBLE) == 0) {
    return;
  }
  if ((instance->flags_88 & CUT_INST_PAUSED) != 0) {
    paused = 1;
  }
  if ((g_unk00ad7580 != 0 || (instance->flags_8c & CUT_PLAY_SKIPPABLE) != 0) &&
      scene->version >= 2 && (scene->flags & 1) != 0) {
    if (skip != 0) {
      instance->flags_8c |= CUT_PLAY_STREAM_SKIP;
    } else {
      g_cut_ad7570 = 1;
    }
  } else if ((instance->flags_8c & CUT_PLAY_SKIPPABLE) != 0) {
    if (skip != 0) {
      instance->current_frame =
          scene->duration - 1.0 - (instance->rate * elapsed);
      g_cut_ad7574 = 1;
    } else {
      g_cut_ad7570 = 1;
    }
  }
  if ((instance->flags_8c & CUT_PLAY_LOCK_PLAYER) != 0) {
    g_cut_ad757c = 1;
  }
  if ((instance->flags_88 & CUT_INST_ADVANCING) != 0) {
    if (paused == 0) {
      instance->current_frame += instance->rate * elapsed;
      if ((instance->flags_8c & CUT_PLAY_STREAM_SKIP) != 0) {
        Unk_006cf6b0(instance, elapsed);
      }
      if (instance->current_frame < 1.0f) {
        if ((instance->flags_88 & CUT_INST_PING_PONG) != 0) {
          if ((instance->flags_88 & CUT_INST_LOOP) != 0) {
            if (instance->rate < 0.0f) {
              instance->rate = -instance->rate;
            }
            instance->current_frame = 2.0 - instance->current_frame;
          } else {
            if (instance->repeat_count > 0) {
              overflow = 1.0f - instance->current_frame;
              instance->repeat_count--;
              instNuGCutSceneStart(instance);
              instance->current_frame += overflow;
              instance->flags_88 |= CUT_INST_ADVANCING;
            } else if (instance->chained_instance != NULL) {
              overflow = 1.0f - instance->current_frame;
              FUN_006d1300(instance);
              instNuGCutSceneStart(instance->chained_instance);
              instance->chained_instance->current_frame += overflow;
              instNuGCutSceneClipTest(instance->chained_instance);
              FUN_006d14e0(instance->chained_instance, 0, skip, elapsed);
              instance->chained_instance = NULL;
              return;
            } else {
              FUN_006d1300(instance);
              return;
            }
          }
        } else if ((instance->flags_88 & CUT_INST_HOLD_FIRST_FRAME) != 0) {
          instance->current_frame = 1.0f;
        } else {
          FUN_006d1300(instance);
        }
      } else {
        end_frame = scene->duration - 1.0;
        if (end_frame <= instance->current_frame) {
          cut_scene_load_s *current = instance->scene;
          if (current->version >= 2 && (current->flags & 1) != 0) {
            if (instance->stream_index >= instance->saved_scene->last_stream) {
              if ((instance->flags_8c & CUT_PLAY_HOLD_LAST_FRAME) != 0) {
                instance->flags_88 |= CUT_INST_ENDED;
                instance->current_frame = end_frame;
              } else {
                FUN_006d1200(instance);
                instance->accumulated_duration = 0.0f;
              }
            } else if ((instance->flags_88 & CUT_INST_NEXT_STREAM_READY) == 0) {
              ((HoldInst *)instance)->Hold();
            } else {
              overflow = instance->current_frame - (current->duration - 1.0);
              if (overflow > current->duration) {
                overflow = 0.0f;
              }
              ++instance->stream_index;
              instance->accumulated_duration += current->duration;
              if (instNuGCutSceneSwapBuffers((void *)instance, 0) == 0) {
                ((HoldInst *)instance)->Hold();
                --instance->stream_index;
              } else {
                if (g_unk0099f174 < 2) {
                  copyAnims(
                      (cut_scene_load_s *)instance->scene,
                      (cut_scene_load_s *)instance
                          ->stream_buffers[instance->active_stream_buffer & 1]);
                } else {
                  CutSceneSwapStreamAsset(instance);
                }
                instance->flags_88 &= ~CUT_INST_NEXT_STREAM_READY;
                instNuGCutSceneStart(instance);
                instance->flags_88 |= CUT_INST_ADVANCING;
                instance->current_frame += overflow;
              }
            }
          } else if ((instance->flags_88 & CUT_INST_PING_PONG) != 0) {
            overflow = instance->current_frame - (scene->duration - 1.0);
            instance->current_frame = (scene->duration - 1.0) - overflow;
            if (instance->rate > 0.0f) {
              instance->rate = -instance->rate;
            }
          } else if ((instance->flags_8c & CUT_PLAY_HOLD_LAST_FRAME) != 0) {
            instance->flags_88 |= CUT_INST_ENDED;
            instance->current_frame = end_frame;
          } else {
            if (instance->end_callback != NULL) {
              void (*callback)(instnugcutscene_s *) = instance->end_callback;
              instance->end_callback = NULL;
              callback(instance);
            }
            if (instance->repeat_count > 0) {
              instance->repeat_count--;
              overflow = instance->current_frame - (scene->duration - 1.0);
              if (overflow > scene->duration) {
                overflow = 0.0f;
              }
              instNuGCutSceneStart(instance);
              instance->current_frame += overflow;
              instance->flags_88 |= CUT_INST_ADVANCING;
            } else if (instance->chained_instance != NULL) {
              overflow = instance->current_frame - (scene->duration - 1.0);
              if (overflow > scene->duration) {
                overflow = 0.0f;
              }
              FUN_006d1200(instance);
              instNuGCutSceneStart(instance->chained_instance);
              instance->chained_instance->current_frame += overflow;
              instNuGCutSceneClipTest(instance->chained_instance);
              FUN_006d14e0(instance->chained_instance, 0, skip, elapsed);
              instance->chained_instance = NULL;
              return;
            } else if ((instance->flags_88 & CUT_INST_LOOP) != 0) {
              overflow = instance->current_frame - (scene->duration - 1.0);
              if (overflow > scene->duration) {
                overflow = 0.0f;
              }
              instNuGCutSceneStart(instance);
              instance->current_frame += overflow;
              instance->flags_88 |= CUT_INST_ADVANCING;
            } else {
              FUN_006d1200(instance);
            }
          }
        }
      }
    }
  } else if (paused == 0) {
    instance->flags_88 |= CUT_INST_ADVANCING;
  }
  if ((instance->flags_88 & CUT_INST_PLAYING) == 0) {
    return;
  }
  instance->render_frame = instance->current_frame;
  if ((instance->flags_88 & CUT_INST_REVERSE) != 0) {
    if (g_unk0099f178 != 0 && instance->camera_instance != NULL) {
      FUN_006cf820(instance, scene->duration - instance->current_frame);
    }
    if (g_unk0099f180 != 0 && instance->character_instance != NULL) {
      GCutsceneFireItemCallback2(
          instance, scene->duration - instance->render_frame, (void *)paused);
    }
    if (instance->trigger_instance != NULL) {
      CutSceneTriggerSysUpdate(instance,
                               scene->duration - instance->render_frame);
    }
    if (g_unk0099f17c != 0 && instance->rigid_instance != NULL) {
      FUN_006d0ce0(instance, scene->duration - instance->render_frame, paused);
    }
  } else {
    if (g_unk0099f178 != 0 && instance->camera_instance != NULL) {
      FUN_006cf820(instance, instance->current_frame);
    }
    if (g_unk0099f180 != 0 && instance->character_instance != NULL) {
      GCutsceneFireItemCallback2(instance, instance->render_frame,
                                 (void *)paused);
    }
    if (instance->trigger_instance != NULL) {
      CutSceneTriggerSysUpdate(instance, instance->render_frame);
    }
    if (g_unk0099f17c != 0 && instance->rigid_instance != NULL) {
      FUN_006d0ce0(instance, instance->render_frame, paused);
    }
  }
}

void CutSceneLocatorSysUpdate(instnugcutscene_s *instance, f32 frame,
                              i32 paused) {
  cut_load_locator_system_s *system = instance->scene->locator_system;
  cut_load_locator_instance_system_s *states = instance->locator_instance;
  u32 i;
  for (i = 0; i < system->count; ++i) {
    CUT_LOAD_LOCATOR *locator = &system->locators[i];
    if ((locator->flags & 3) == 0) {
      if ((instance->flags_88 & 0x80) != 0) {
        FUN_006d0ba0(instance, system, &states->locators[i], locator, frame,
                     &instance->matrix, paused);
      } else {
        FUN_006d0ba0(instance, system, &states->locators[i], locator, frame,
                     NULL, paused);
      }
    }
  }
}

i32 AnyNodeFlagged(void);

void FUN_006d1e40(i32 a, i32 b, f32 f) {
  instnugcutscene_s *n = (instnugcutscene_s *)active_cutscene_instances;
  g_cutCounter_ad754c = g_cutCounter_ad754c + 1;
  if (g_cutCounter_ad754c > 0xff) {
    g_cutCounter_ad754c = 1;
  }
  g_cut_ad7570 = 0;
  g_cut_ad7574 = 0;
  g_cut_ad757c = 0;
  g_cut_ad756c = 0;
  if (a != 0) {
    b = 0;
  }
  for (; n != 0; n = n->next) {
    if (((i32)(n->flags_88 << 5) >> 24) != g_cutCounter_ad754c) {
      FUN_006d14e0(n, a, b, f);
    }
  }
  g_cutAnyFlagged_ad7540 = AnyNodeFlagged();
}

void instNuGCutSceneDestroy(instnugcutscene_s *inst) {
  inst->scene = inst->saved_scene;
  if (inst->flags_88 & 2) {
    FUN_006d1200(inst);
  }
  if (inst->character_instance != 0) {
    CutSceneDestroyCharactersPC(inst);
  }
  if (inst->next != 0) {
    inst->next->previous = inst->previous;
  }
  if (inst->previous != 0) {
    inst->previous->next = inst->next;
  } else {
    (INSTNUGCUTSCENE *)active_cutscene_instances =
        (INSTNUGCUTSCENE *)inst->next;
  }
  if (inst->flags_8c & 0x4000) {
    if (inst->camera_instance != 0) {
      g_unk00ad7584->FreePool(inst->camera_instance->states,
                              inst->scene->camera_system->count * 4, false);
      g_unk00ad7584->FreePool(inst->camera_instance, 0x10, false);
    }
    if (inst->rigid_instance != 0) {
      g_unk00ad7584->FreePool(inst->rigid_instance->rigids,
                              inst->scene->rigid_system->count << 4, false);
      g_unk00ad7584->FreePool(inst->rigid_instance, 4, false);
    }
    if (inst->character_instance != 0) {
      g_unk00ad7584->FreePool(inst->character_instance->characters,
                              inst->scene->character_system->count * 24, false);
      g_unk00ad7584->FreePool(inst->character_instance, 4, false);
    }
    if (inst->locator_instance != 0) {
      g_unk00ad7584->FreePool(inst->locator_instance->locators,
                              (u32)inst->scene->locator_system->count * 8,
                              false);
      g_unk00ad7584->FreePool(inst->locator_instance, 4, false);
    }
    if (inst->trigger_instance != 0) {
      g_unk00ad7584->FreePool(inst->trigger_instance->states,
                              inst->scene->trigger_system->count * 4, false);
      g_unk00ad7584->FreePool(inst->trigger_instance, 8, false);
    }
    g_unk00ad7584->FreePool(inst, 0xf8, false);
  }
}

// Static so NuGCutSceneSysRender (its only caller) gets the register convention
// (inst in esi, paused in edi).
static void FUN_006d20a0(instnugcutscene_s *inst, i32 paused) {
  u32 f = inst->flags_88;
  if ((f & 0x800) == 0 && (f & 2) != 0 && (f & 0x400) != 0 &&
      (inst->flags_8c & 0x2000) == 0) {
    if ((f & 0x40000) != 0) {
      if (g_unk0099f17c != 0 && inst->rigid_instance != 0) {
        FUN_006d0eb0(inst, inst->scene->duration - inst->render_frame, paused);
      }
      if (g_unk0099f180 != 0 && inst->character_instance != 0) {
        GCutsceneFireItemCallback(
            inst, inst->scene->duration - inst->render_frame, (void *)paused);
      }
      if ((inst->flags_8c & 0x40) != 0 &&
          inst->current_frame == inst->scene->duration - 1.0)
        return;
      if ((inst->flags_88 & 0x40000000) == 0 && g_unk0099f184 != 0 &&
          inst->locator_instance != 0) {
        CutSceneLocatorSysUpdate(
            inst, inst->scene->duration - inst->render_frame, paused);
      }
    } else {
      if (g_unk0099f17c != 0 && inst->rigid_instance != 0) {
        FUN_006d0eb0(inst, inst->render_frame, paused);
      }
      if (g_unk0099f180 != 0 && inst->character_instance != 0) {
        GCutsceneFireItemCallback(inst, inst->render_frame, (void *)paused);
      }
      if ((inst->flags_8c & 0x40) != 0 &&
          inst->current_frame == inst->scene->duration - 1.0)
        return;
      if ((inst->flags_88 & 0x40000000) == 0 && g_unk0099f184 != 0 &&
          inst->locator_instance != 0) {
        CutSceneLocatorSysUpdate(inst, inst->render_frame, paused);
      }
    }
  }
}

u32 FUN_006d2270(void) {
  u32 cursor;
  CUT_CLEANUP_ENTRY *entry;
  CUT_CLEANUP_ENTRY *other;
  CUT_CLEANUP_ENTRY *end = g_Defrag_ad7500 + g_Defrag_ad75d8;
  CUT_CLEANUP_ENTRY *first = NULL;

  for (entry = g_Defrag_ad7500; entry < end; ++entry) {
    if ((entry->flags & 1) != 0) {
      continue;
    }
    i32 shared = 0;
    for (other = entry; other < end; ++other) {
      if ((other->flags & 1) != 0 && entry->scene == other->scene) {
        shared = 1;
        break;
      }
    }
    if (shared) {
      for (other = entry; other < end; ++other) {
        if ((other->flags & 1) != 0 && entry->scene == other->scene) {
          other->flags |= 1;
        }
      }
      continue;
    }
    cut_scene_load_s *scene = (cut_scene_load_s *)entry->scene;
    if (scene->version != 0x44454144) {
      if (scene->character_system != 0 && g_cutsceneCallback_ad75a0 != NULL) {
        g_cutsceneCallback_ad75a0(scene);
      }
      ((cut_scene_load_s *)entry->scene)->version = 0x44454144;
    }
  }

  for (entry = g_Defrag_ad7500; entry < end; ++entry) {
    instNuGCutSceneDestroy((instnugcutscene_s *)g_Defrag_ad7530(entry->handle));
  }

  cursor = (u32)g_Defrag_ad7528;
  for (;;) {
    u32 lowest = 0xffffffff;
    for (entry = g_Defrag_ad7500; entry < end; ++entry) {
      if ((entry->flags & 1) != 0 && (u32)entry->scene < lowest) {
        lowest = (u32)entry->scene;
        first = entry;
      }
    }
    if (lowest == 0xffffffff) {
      break;
    }
    cut_scene_load_s *source = (cut_scene_load_s *)lowest;
    cut_scene_load_s *relocated =
        (cut_scene_load_s *)RelocateCutScene(source, (VARIPTR *)(&cursor));
    for (entry = first; entry < end; ++entry) {
      if ((entry->flags & 1) != 0 &&
          (cut_scene_load_s *)entry->scene == source) {
        entry->scene = relocated;
        entry->flags ^= 1;
      }
    }
  }
  if (g_Defrag_ad752c != NULL) {
    cursor = (u32)g_Defrag_ad752c;
  }
  for (entry = g_Defrag_ad7500; entry < end; ++entry) {
    if (entry->flags != 0) {
      instnugcutscene_s *instance =
          (*(instnugcutscene_s *
             (*(*))(void *handle, CUT_SCENE_LOAD *scene, u32 *cursor)) &
           g_Defrag_ad74f8)(entry->handle, entry->scene, &cursor);
      instance->accumulated_duration = entry->accumulated_duration;
    } else {
      g_Defrag_ad753c(entry->handle);
    }
  }
  if (g_unk00ad74d0 != NULL) {
    (INSTNUGCUTSCENE *)active_cutscene_instances = g_unk00ad74d0;
    g_unk00ad74d0 = NULL;
  }
  return cursor;
}

void NuGCutSceneSysRender(i32 paused) {
  INSTNUGCUTSCENE *owner;
  for (owner = (INSTNUGCUTSCENE *)active_cutscene_instances; owner != NULL;
       owner = owner->next) {
    FUN_006d20a0(owner, paused);
  }
}

const char *FUN_006d24a0(const char *text, i32 character) {
  return strrchr(text, character);
}
