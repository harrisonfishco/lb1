// Drawing display scenes, specials and shadows: the last functions of the
// unit (0x0073a000 to 0x0073bbb0); file name unproven.

#include "../../batman/pcsettings_unk.h"
#include "../nu2api_types.h"
#include "../nucore/common.h"
#include "../nucore/nuapi_unk.h"
#include "../nucore/numem.h"
#include "nu3d_types.h"
#include "nudisplaylist_unk.h"
#include "nudynamiclight_unk.h"
#include "nuqfnt.h"
#include "nurndr_dbg.h"
#include "nurndrlibscene.h"
#include "nurndrstat.h"
#include "pc/pc_types.h"
#include "shader_alloc_unk.h"
#include <stddef.h>
#include <string.h>

struct NUHGOBJ_EVAL;
struct nugscn_s;
struct Cam716b20;

// An empty function (0x006fceb0 is a lone `ret`) in another TU.

#include "numtl.h"

extern "C" void NuMtlUpdatePS(NUMTL *material);

#include "../nucore/nuthread.h"
struct NUMTL_PS;
struct QFntMtlFlags1f0 {
  u32 lo : 18;
  u32 is_2d : 1;
  u32 hi : 13;
};

struct vufnt_s;
struct ANI3_BUFFER;
extern "C" void NuScratchRelease(void);

struct nuanimbuff_s;
struct numtx_s;

void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);
// GLOBAL: LEGOBATMAN 0x009696f0
extern NUMTX numtx_identity;
struct PrimMtl;

extern "C" f32 NuVecNorm(NUVEC *out, NUVEC *v);

void NuVecMtxRotate(NUVEC *out, NUVEC *v, NUMTX *m);
void NuVecScale(NUVEC *out, NUVEC *v, float s);
void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
extern "C" NUCAMERA global_camera;

// GLOBAL: LEGOBATMAN 0x009a7214
extern i32 g_unk009a7214;
NULGTLASER NuLgtLaserData[64] = {0};
struct nuvec_s;

#include "../nucore/nufile.h"
#include "../nucore/nustring.h"
#include "../nucore/nuthread.h"
int NuFileRead(int file, void *buf, int size);
__int64 NuFileOpenSize(int id);
struct nunativetex_s;
struct NuTexAnm;
struct NUDISPLAY_LIST_VIEW;

struct PC_TEXTURE_ANIM_LIST;
struct NuTexAnmNode;

void FUN_00720900(NUDISPLAY_LIST_VIEW *v);

#include "../nu2api_types.h"
#include "../nucore/common.h"
#include "../nucore/nufile.h"
#include "../nucore/numem.h"
#include "../nucore/nuthread.h"
#include "../numath/nutrig_unk.h"
#include "../numath/nuvec4.h"
#include "../numath/nuvec4_state.h"
#include "nu3d_types.h"
#include "nucamera.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

// The original passes end too; the callee reads only two arguments.

// GLOBAL: LEGOBATMAN 0x009a7830
extern char *g_unk009a7830;
// Declared as PrimMtl** further down.

struct Mtl732d50 {
  u8 pad0[0x10];
  u8 type; // 0x10
  u8 pad11[0x2f - 0x10];
};

struct DLVertexGroupCursor;
// GLOBAL: LEGOBATMAN 0x029f3d18
extern DLVertexGroupCursor *NuDisplayListStreamCursor;

// GLOBAL: LEGOBATMAN 0x00851088
extern const f64 g_unk00851088;
// GLOBAL: LEGOBATMAN 0x0085ad50
extern const f64 g_unk0085ad50;
// GLOBAL: LEGOBATMAN 0x00898298
extern const f64 g_unk00898298;
// GLOBAL: LEGOBATMAN 0x008982a0
extern const f64 g_unk008982a0;
// GLOBAL: LEGOBATMAN 0x009a7270
extern i32 g_unk009a7270;
// GLOBAL: LEGOBATMAN 0x009a7274
extern i32 g_unk009a7274;
// GLOBAL: LEGOBATMAN 0x009a7278
extern i32 NuLgtSeed;
// GLOBAL: LEGOBATMAN 0x009a727c
extern i32 g_unk009a727c;

// GLOBAL: LEGOBATMAN 0x00851088
extern const f64 g_unk00851088 = 1.0;
// GLOBAL: LEGOBATMAN 0x0085ad50
extern const f64 g_unk0085ad50 = 0.0078125;
// GLOBAL: LEGOBATMAN 0x00898298
extern const f64 g_unk00898298 = 256.0;
// GLOBAL: LEGOBATMAN 0x008982a0
extern const f64 g_unk008982a0 = -256.0;
// GLOBAL: LEGOBATMAN 0x009a7270
i32 g_unk009a7270 = 1;
// GLOBAL: LEGOBATMAN 0x009a7274
i32 g_unk009a7274 = 1;
// GLOBAL: LEGOBATMAN 0x009a7278
i32 NuLgtSeed = 12345;
// GLOBAL: LEGOBATMAN 0x009a727c
i32 g_unk009a727c = 1;

// GLOBAL: LEGOBATMAN 0x009d10c4
extern i32 PCDeviceHardwareVertexProcessingPC;

struct numtl_s;
extern "C" void NuMtlUpdatePS(numtl_s *material);

// GLOBAL: LEGOBATMAN 0x029e6380
extern NuShadowLightManagerUnk nuspecial_shadow_manager;

extern "C" float NuVecNorm(nuvec_s *out, nuvec_s *v);
void NuVecMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m);

#include "../numath/numtx.h"
#include "nucamera.h"

#include <stddef.h>

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vufnt_s VUFNT;

void NuMtxTranspose(numtx_s *m, numtx_s *m0);
void NuMtxInv(numtx_s *m, numtx_s *m0);

struct NuDynamicLight;

extern "C" void PCDeviceSetRenderState(i32 state, u32 value);

extern const NUMTX g_unk00897df0;

struct HdrView;
struct RelocHdr;

#include "nuspecial.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef void (*ANI3_ROOT_CALLBACK)(NUMTX *, void *, NUVEC *, NUVEC *, NUVEC *,
                                   f32);

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

#include "nuhgobj_unk.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

extern void NuRndrEndScene(void);
void NuRndrEndScene(void);

typedef struct state_anim_s STATE_ANIM;

void FUN_00720900(NUDISPLAY_LIST_VIEW *sc);
i64 NuFileOpenSize(i32 file);
i32 NuFileRead(i32 file, void *dest, i32 size);

struct NuPostFilterGen;

void NuVec4MtxTransform(nuvec4_s *out, const nuvec_s *v, const numtx_s *m);

struct Src007396f0;
void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);

struct NuTexMat16;
void NuMovieGrabClear(u32 flags, u32 color, f32 z);

// GLOBAL: LEGOBATMAN 0x029e6514
extern int nuspecial_nshadowlights;
extern struct nulight_s *nuspecial_shadowlights[4];
// GLOBAL: LEGOBATMAN 0x029ee850
extern int nuspecial_shadowLightClipOverrides[4];
// GLOBAL: LEGOBATMAN 0x029f1964
extern int nuspecial_shadowLightHaveClipOverrides;

#include "../nu2api_types.h"
#include "nu3d_types.h"
#include "nuspecial.h"

int NuDisplayListRndrSpecial(nuhspecial_s *sp, numtx_s *mtx, int a, int b,
                             int c);

#include <stddef.h>

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h

// Display-list view of a material.
struct Unk73a000Material {
  u8 pad0[0x30];
  Unk73a000Material *next; // 0x30
  u8 pad34[8];
  struct Unk73a000List *list; // 0x3c
  u8 pad40[0x5a];
  u8 override_slot; // 0x9a
  u8 pad9b[0x5d];
  u8 blend_ops[3]; // 0xf8
  u8 padfb[0xf5];
  i32 vertex_format; // 0x1f0
  u8 pad1f4[0x74];
  u8 shadow_set : 4; // 0x268
};

struct Unk73a000Scene {
  u8 pad0[0x58];
  u8 *material_used[2]; // 0x58
  u8 pad60[0x14];
  u32 flags; // 0x74
};

struct Unk73a000Item {
  u8 type;
  u8 id;
  u8 pad2[2];
  void *next;
  u32 pad8[2];
};

struct Unk73a000List {
  void *scene; // 0x00
  i32 material_id;
  u8 pad8[0x1c];
  Unk73a000Item *items; // 0x24
};

struct Unk73a000Object {
  i32 material_count;
  i32 *material_ids;
  i32 *item_indices;
};

struct Unk73a000Special {
  u8 pad0[0x80];
  NUVEC bounds_min; // 0x80
  u32 pad8c;
  NUVEC bounds_max; // 0x90
  u8 pad9c[0x14];
  Unk73a000Object *clip_objects; // 0xb0
  u32 padb4;
  u32 flags;       // 0xb8
  f32 *clip_range; // 0xbc
  i32 instance_ix; // 0xc0
  u32 padc4;
  i16 wind_scale; // 0xc8
  i16 wind_speed; // 0xca
};

struct Unk73a000Display {
  u8 pad0[8];
  Unk73a000Item *items; // 0x08
  f32 *fade_ranges;     // 0x0c
  u8 pad10[0x38];
  i8 *visibility_flags; // 0x48
  u32 pad4c;
  Unk73a000Material **materials; // 0x50
};

struct Unk73a000GScene {
  u8 pad0[0x110];
  Unk73a000Display *display_list; // 0x110
};

struct Unk73a000Handle {
  Unk73a000GScene *scene;
  u32 pad4;
  Unk73a000Special *display_special; // 0x08
};

struct Unk73a000Light {
  u8 pad0[0x404];
  u8 sets[6 * 0x2d0]; // shadow list pairs, one per 0x2d0 record
  u8 pad14e4[1];
};

struct PartList_s;
struct Unk006f16d0Item;
struct Unk006f5070List;
struct Unk006f5070State;
struct Unk728050Obj;

void NuDisplayListLinkItems(Unk006f16d0Item *item, i32 count);
i32 NuCameraClipTestExtents(NUVEC *min, NUVEC *max, NUMTX *world, f32 far_clip,
                            i32 clip_screen);
void FUN_006f4d60(PartList_s *list_in, void *global_in);
void Unk_006f5070(Unk006f5070List *list, Unk006f5070State *src);
void FUN_00703f10(char *a);
void WindShear(NUMTX *output, NUMTX *input, i32 wind_scale, i32 wind_speed);
f32 DisplaySceneDistanceFadePC(f32 distance, f32 start, f32 end);
Unk728050Obj *FUN_00728050(Unk728050Obj *a, void *b);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecScale(nuvec_s *out, nuvec_s *v, float s);
float NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

extern int nuspecial_clip_state;
extern i32 nuspecial_nshadowlights;
extern i32 nuspecial_shadowLightHaveClipOverrides;

// GLOBAL: LEGOBATMAN 0x029f3f60
extern i32 g_unk029f3f60;
// GLOBAL: LEGOBATMAN 0x029f3f64
extern void *nurndr_forced_mtl;
// GLOBAL: LEGOBATMAN 0x029f3f68
extern Unk73a000Material **nurndr_forced_mtl_table;
// GLOBAL: LEGOBATMAN 0x029f3f20
extern i32 g_unk029f3f20;

struct DLVari;
struct DLMtx;
struct DLVec;
union SkinCursor;
struct SkinWeights;
struct SkinGeometry;
struct Unk006f1cd0Obj;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0073a000
int NuDisplayListRndrSpecial(nuhspecial_s *sp, numtx_s *matrix, int skinned,
                             int skin, int weights) {
  Unk73a000Handle *handle = (Unk73a000Handle *)sp;
  NUMTX wind_matrix;
  NUVEC center;
  NUVEC minimum;
  NUVEC maximum;
  Unk73a000Item *first_and_last[3];
  Unk73a000Item *shadow_first_and_last[3];
  void *packet;
  if (handle == NULL) {
    return 0;
  }
  Unk73a000Special *special = handle->display_special;
  if (special->flags & 0x1000) {
    FUN_00703f10((char *)matrix);
  }
  if (handle->display_special->wind_speed != 0) {
    WindShear(&wind_matrix, matrix, special->wind_speed, special->wind_scale);
    matrix = &wind_matrix;
  }
  i32 clip;
  if (nuspecial_clip_state == -1) {
    clip = NuCameraClipTestExtents(&special->bounds_min, &special->bounds_max,
                                   matrix, 0.0f, 0);
  } else {
    clip = nuspecial_clip_state;
  }
  Unk73a000Display *scene = handle->scene->display_list;
  i32 previous_shadow;
  i32 shadow_clip;
  if ((scene->visibility_flags[special->instance_ix] & 0x20) != 0 &&
      nuspecial_nshadowlights > 0) {
    previous_shadow = nuspecial_shadowLightHaveClipOverrides;
    NuVecMtxTransform(&minimum, &special->bounds_min, matrix);
    NuVecMtxTransform(&maximum, &special->bounds_max, matrix);
    shadow_clip = _NuSpecialClipTestShadowLights((ClipV3 *)&minimum,
                                                 (ClipV3 *)&maximum, 0);
  } else {
    previous_shadow = 0;
    shadow_clip = 0;
  }
  if (clip == 0 && shadow_clip == 0) {
    if (previous_shadow == 0) {
      nuspecial_shadowLightHaveClipOverrides = 0;
    }
    return 0;
  }
  NuVecAdd(&center, &special->bounds_min, &special->bounds_max);
  NuVecScale(&center, &center, 0.5f);
  NuVecMtxTransform(&center, &center, matrix);
  f32 distance = NuVecDistSqr(&center, (NUVEC *)&global_camera.mtx.m30, NULL);
  if (distance < 0.0f) {
    distance = 0.0f;
  }
  Unk73a000Object *object;
  if (special->clip_range[0] != 0.0f) {
    if (g_unk029f3f60 != 0) {
      i32 lod = 0;
      while (special->clip_range[lod] != 0.0f && lod != g_unk029f3f60) {
        ++lod;
      }
      object = &special->clip_objects[lod];
    } else {
      i32 lod = 0;
      while (distance < special->clip_range[lod]) {
        ++lod;
      }
      object = &special->clip_objects[lod];
    }
  } else {
    object = special->clip_objects;
  }
  f32 alpha = 1.0f;
  if (scene->fade_ranges != NULL &&
      (scene->visibility_flags[special->instance_ix] & 0x40) != 0) {
    alpha = DisplaySceneDistanceFadePC(
        distance, scene->fade_ranges[special->instance_ix * 2],
        scene->fade_ranges[special->instance_ix * 2 + 1]);
    if (alpha == 0.0f) {
      return 0;
    }
  }
  packet = NULL;
  for (u32 i = 0; i < (u32)object->material_count; ++i) {
    Unk73a000Material *material = scene->materials[object->material_ids[i]];
    Unk73a000Material *replacement = NULL;
    if (nurndr_forced_mtl_table != NULL && material->override_slot != 0) {
      if (nurndr_forced_mtl_table[material->override_slot] != NULL) {
        replacement = nurndr_forced_mtl_table[material->override_slot];
      }
    } else if (((Unk73a000Material *)nurndr_forced_mtl) != NULL) {
      replacement = ((Unk73a000Material *)nurndr_forced_mtl);
    }
    if (replacement != NULL) {
      if (material->vertex_format != replacement->vertex_format) {
        material = (Unk73a000Material *)FUN_00728050((Unk728050Obj *)material,
                                                     replacement);
      } else {
        material = replacement;
      }
    }
    for (; material != NULL; material = material->next) {
      bool draw;
      if (PCDeviceHardwareVertexProcessingPC == 1) {
        draw = material->blend_ops[0] == 255 ||
               material->blend_ops[0] + material->blend_ops[1] +
                       material->blend_ops[2] ==
                   0;
      } else {
        draw = material->blend_ops[0] != 255;
      }
      if (!draw) {
        continue;
      }
      if (clip != 0) {
        Unk73a000List *list = material->list;
        ((Unk73a000Scene *)list->scene)->flags |= 2;
        ((Unk73a000Scene *)list->scene)
            ->material_used[(((Unk73a000Scene *)list->scene)->flags >> 15) & 1]
                           [list->material_id / 8] |=
            1 << (list->material_id % 8);
        FUN_006f4d60((PartList_s *)list, ((u8 *)&render_state));
        i32 index = object->item_indices[i];
        Unk73a000Item *geometry = scene->items + index;
        DisplayListProcessSpecialItemPC(
            (NUMTL *)material, (NUDISPLAYLIST *)list,
            (NUDISPLAYLISTITEM *)geometry, index,
            (NUDISPLAYLISTITEM **)first_and_last, matrix, &packet,
            (numtx_s *)skin, (void *)weights, alpha,
            (scene->visibility_flags[special->instance_ix] & 0x20) > 0);
      }
      if (shadow_clip != 0 && g_unk029f3f20 == 0) {
        for (i32 n = 0; n != nuspecial_nshadowlights; ++n) {
          u8 *light = (u8 *)nuspecial_shadowlights[n];
          const i32 count = *(i32 *)(light + 0x1260);
          i32 visible = nuspecial_shadowLightHaveClipOverrides == 0
                            ? -1
                            : nuspecial_shadowLightClipOverrides[n];
          for (i32 set = 0; set < count; ++set) {
            if (((visible >> set) & 1) == 0) {
              continue;
            }
            Unk73a000List *list =
                material->shadow_set > 0
                    ? *(Unk73a000List **)(light + 0x408 + set * 0x2d0)
                    : *(Unk73a000List **)(light + 0x404 + set * 0x2d0);
            list->scene = scene;
            ((VARIPTR * (*)(struct Unk006f16d0Item *, i32))
                 NuDisplayListLinkItems)((Unk006f16d0Item *)list, 1);
            list->items->type = 0x80;
            list->items->id = 3;
            list->items->next = material;
            list->items++;
            Unk_006f5070((Unk006f5070List *)list,
                         (Unk006f5070State *)((u8 *)&render_state));
            i32 index = object->item_indices[i];
            Unk73a000Item *geometry = scene->items + index;
            DisplayListProcessSpecialItemPC(
                (NUMTL *)material, (NUDISPLAYLIST *)list,
                (NUDISPLAYLISTITEM *)geometry, index,
                (NUDISPLAYLISTITEM **)shadow_first_and_last, matrix, &packet,
                (numtx_s *)skin, (void *)weights, alpha, 1);
          }
        }
      }
    }
  }
  if (previous_shadow == 0) {
    nuspecial_shadowLightHaveClipOverrides = 0;
  }
  return clip;
}

// FUNCTION: LEGOBATMAN 0x0073a5b0
NuDynamicLight::NuDynamicLight() {
  char *p = (char *)this + 0x180;
  for (int i = 5; i >= 0; i--) {
    ((Unk738fb0 *)p)->FUN_00738fb0();
    p += 0x2d0;
  }
}

struct Src007395c0;
struct Dst007396f0;
struct Unk707840Light;
struct Unk707840Dest;

// Light description read by the display list builder.
struct Unk73a5e0Light {
  i32 type; // 0x00: 0 point/dir, 1, 2 spot
  u8 b4;    // 0x04
  u8 b5;    // 0x05
  u8 b6;    // 0x06
  u8 pad7[9];
  nuvec_s pos; // 0x10
  u32 pad1c;
  nuvec_s dir; // 0x20
  u32 pad2c;
  f32 f30;        // 0x30
  f32 f34;        // 0x34
  f32 f38;        // 0x38
  f32 f3c;        // 0x3c
  f32 f40;        // 0x40
  i32 i44;        // 0x44
  nuvec_s colour; // 0x48
  f32 f54;        // 0x54
  f32 f58;        // 0x58
  f32 f5c;        // 0x5c
  numtx_s m60;    // 0x60
  numtx_s ma0;    // 0xa0
  numtx_s me0;    // 0xe0
  numtx_s m120;   // 0x120
};

struct Unk73a5e0Out {
  i32 type; // 0x00
  u8 b4;    // 0x04
  u8 b5;    // 0x05
  u8 pad6[2];
  nuvec_s pos;      // 0x08
  nuvec_s dir;      // 0x14
  Vec4_739020 tpos; // 0x20
  nuvec_s tdir;     // 0x30
  u32 pad3c;
  f32 f40;     // 0x40
  f32 f44;     // 0x44
  f32 f48;     // 0x48
  f32 f4c;     // 0x4c
  f32 f50;     // 0x50
  i32 i54;     // 0x54
  numtx_s inv; // 0x58
  u8 b98;      // 0x98
  u8 pad99[3];
  nuvec_s colour;   // 0x9c
  f32 fa8;          // 0xa8
  f32 fac;          // 0xac
  f32 fb0;          // 0xb0
  Vec4_739020 v_b4; // 0xb4
  f32 fc4, fc8, fcc, fd0, fd4, fd8, fdc, fe0;
  numtx_s sm; // 0xe4
  char padx[0x23c - 0x124];
};

static inline void NuVecScaleInline(nuvec_s *out, nuvec_s *v, f32 s) {
  out->x = v->x * s;
  out->y = v->y * s;
  out->z = v->z * s;
}

extern "C++" int NuCameraClipTestSphere(nuvec_s *v, f32 r, numtx_s *m);
extern "C" f32 NuVecNorm(nuvec_s *out, nuvec_s *v);

// FUNCTION: LEGOBATMAN 0x0073a5e0
void FUN_0073a5e0(Unk73a5e0Light *light, char **cursor, i32 arg, void **arr,
                  i32 *out) {
#ifndef LB1_GOG
  __declspec(align(16)) nuvec_s a;
  __declspec(align(16)) nuvec_s b;
#endif
  Unk73a5e0Out *d;
  u8 shadow;
  if (light->b4 == 0) {
    *out = 0;
    return;
  }
  if (light->type == 0 && light->b6 == 0) {
    *out = 0;
    return;
  }
  if (light->type == 1) {
    FUN_00739020((Unk739020Light *)light, cursor, arg, arr, out);
    return;
  }
  if (light->type == 0 && nuapi.unkd0 != 0 && nuapi.unkd4 != 0) {
    FUN_007395c0((Src007395c0 *)light, cursor, arg, arr, out);
    return;
  }
#ifndef LB1_GOG // GOG's does not clip these against the camera
  if (light->type == 2) {
    NuVecScaleInline(&b, &light->dir, light->f34 * 0.5);
    (&a)->x = (&light->pos)->x + (&b)->x;
    (&a)->y = (&light->pos)->y + (&b)->y;
    (&a)->z = (&light->pos)->z + (&b)->z;
    b = a;
    f32 len = light->f34;
    if (NuCameraClipTestSphere(&b, 0.5 * len, &numtx_identity) != 0)
      return;
  }
#endif
  d = (Unk73a5e0Out *)(((u32)*cursor + 0xf) & 0xfffffff0);
  *cursor = (char *)d + 0x23c;
  d->type = light->type;
  d->b4 = light->b5;
  d->b5 = light->b6;
  d->pos = light->pos;
  d->dir = light->dir;
  NuVecMtxTransform((nuvec_s *)&d->tpos, &light->pos, &light->m60);
  NuVecMtxRotate(&d->tdir, &light->dir, &light->m60);
  d->f40 = light->f30;
  d->f44 = light->f34;
  if (light->type == 2) {
    d->f48 = light->f38;
    d->f50 = light->f40;
    d->f4c = light->f3c;
    d->i54 = light->i44;
  }
  d->colour = light->colour;
  d->fa8 = light->f54;
  d->fac = light->f58;
  d->fb0 = light->f5c;
  d->b98 = 0;
  if (light->type == 2)
    NuMtxInv(&d->inv, &light->me0);
  if (light->b5 != 0) {
    d->v_b4 = d->tpos;
    d->v_b4.w = 1.0f / (d->f44 - d->f40);
    d->fc4 = d->colour.x;
    d->fc8 = d->colour.y;
    d->fcc = d->colour.z;
    d->fd0 = d->f40;
    d->fd4 = d->fb0;
    d->fd8 = d->fa8;
    d->fdc = d->fac;
    d->fe0 = 0.0f;
    if (light->type == 2) {
      NuMtxInv(&d->sm, &light->m60);
      NuMtxMulH(&d->sm, &d->sm, &light->me0);
      NuMtxMulH(&d->sm, &d->sm, &light->m120);
      NuMtxTranspose(&d->sm, &d->sm);
    }
  }
  shadow = light->b6;
  if (g_PCSettings.shadows_enabled == 0 || g_PCSettings.f45c != 2) {
    shadow = 0;
  }
  if (shadow != 0) {
    FUN_007396f0((Dst007396f0 *)d, (Src007396f0 *)light, cursor, arg);
    FUN_00707840((Unk707840Dest *)d, (Unk707840Light *)light, -1);
  }
  *arr = d;
  *out = 1;
}

struct Unk0073a920Item {
  char pad0[5];
  char flag5;
};
// GLOBAL: LEGOBATMAN 0x00b09808
extern i32 PCDeviceSamplerInvalidation[][2];
struct Unk0073a920 {
  char pad0[0xc];
  int f0c;
  int f10;
  int f14;
  char pad18[0x30];
  Unk0073a920Item *f48;
  Unk0073a920Item **list;
  int count;
  int Run(int a, int b);
};

// FUNCTION: LEGOBATMAN 0x0073a920
int Unk0073a920::Run(int a, int b) {
  int i;
  int n;
  int total;
  int *g;
  for (g = &((int *)PCDeviceSamplerInvalidation)[1];
       g != &((int *)PCDeviceSamplerInvalidation)[33]; g += 2) {
    g[-1] = -1;
    g[0] = -1;
  }
  Unk0073a920Item *first = f48;
  total = 0;
  if (first) {
    total = 1;
  }
  for (i = 0; i != count; i++) {
    if (list[i]->flag5) {
      total++;
    }
  }
  f14 = (total % 2) ? f0c : f10;
  n = 0;
  if (first) {
    ((Pass00739780 *)this)->FUN_00739780((Set00739780 *)first);
    ((NuDeferredFilterGen *)this)
        ->FUN_007082f0((DeferredLight7082f0 *)f48, 1, (struct nueffecttex_s *)a,
                       (struct nueffecttex_s *)b);
    n = 1;
  }
  for (i = 0; i != count; i++) {
    if (list[i]->flag5) {
      ((Pass00739780 *)this)->FUN_00739780((Set00739780 *)list[i]);
      ((NuDeferredFilterGen *)this)
          ->FUN_007082f0((DeferredLight7082f0 *)list[i], n == 0,
                         (struct nueffecttex_s *)a, (struct nueffecttex_s *)b);
      n++;
    }
  }
  return n > 0;
}

// FUNCTION: LEGOBATMAN 0x0073aa10
int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx) {
  if (sp && sp->scene && sp->display_special)
    return NuDisplayListRndrSpecial(sp, mtx, 0, 0, 0);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0073aa40
i32 NuSpecialDrawSmoothSkin(nuhspecial_s *special, numtx_s *skin_matrices,
                            numtx_s *world_matrix) {
  if (special->scene == NULL) {
    return 0;
  }
  if (special->display_special == NULL) {
    return 0;
  }
  return NuDisplayListRndrSpecial(special, world_matrix, 2, (int)skin_matrices,
                                  0);
}

// FUNCTION: LEGOBATMAN 0x0073aa70
i32 NuSpecialDrawSmoothSkinDwa(nuhspecial_s *special, numtx_s *skin_matrices,
                               numtx_s *world_matrix, void *blend_values) {
  if (special->scene == NULL) {
    return 0;
  }
  if (special->display_special == NULL) {
    return 0;
  }
  return NuDisplayListRndrSpecial(special, world_matrix, 2, (int)skin_matrices,
                                  (int)blend_values);
}

#include "../numath/nuvec4.h"

#include "nugscn_unk.h"

void NuDisplaySceneRndr(struct nudisplay_list_s *);

void NuMtxMul(numtx_s *m, numtx_s *m0, numtx_s *m1);
void *NuRndrGobj(void *object, numtx_s *matrix);

// FUNCTION: LEGOBATMAN 0x0073aaa0
i32 NuSpecialDrawWith(nuhspecial_s *special, NUMTX *matrix) {
  NUMTX combined;
  if (special->scene == NULL) {
    return 0;
  }
  if (special->display_special != NULL) {
    NuMtxMul(&combined, &special->display_special->instance_mtx, matrix);
    return NuDisplayListRndrSpecial(special, &combined, 0, 0, 0);
  }
  NuMtxMul(&combined, (numtx_s *)special->special, matrix);
  return (int)NuRndrGobj(
      special->scene->objects[special->special->instance->object_index],
      &combined);
}

struct Unk73ab20Part {
  const char *name;
  nuhspecial_s **rigid;
  nuhspecial_s *smooth;
  nuhspecial_s **alt_rigid;
  nuhspecial_s *alt_smooth;
};

struct Unk73ab20Hier {
  char pad0[0x168];
  i32 joint_count;
  char pad16c[0x174 - 0x16c];
  NUMTX *inverse_bind;
  char pad178[0x190 - 0x178];
  i32 render_count;
  Unk73ab20Part *parts;
  char pad198[4];
  void *shadow_groups;
  char pad1a0[0x1fc - 0x1a0];
  u8 *remap;
  Unk73ab20Hier *alt;
};

struct Unk6eac90Obj;
struct Unk006f2db0Obj;

void FUN_00719db0(NUHGOBJ_EVAL *object, NUMTX *mtx, NUMTX *mtxs);
void NuMtxMulArrayVU0(NUMTX *out, NUMTX *left, NUMTX *right, i32 count);
extern "C" i32 _NuSpecialClipTestShadowLights(struct ClipV3 *minimum,
                                              struct ClipV3 *maximum,
                                              i32 force);
i32 Unk_006f2db0(Unk006f2db0Obj *obj);
void FUN_006eac90(Unk6eac90Obj *obj, NUMTX *parent, NUMTX *base, u8 *remap);
void *NuScratchAlloc128(i32 size);

// FUNCTION: LEGOBATMAN 0x0073ab20
i32 NuHGobjRndrMtxDwa(NUHGOBJ_EVAL *model, NUMTX *world, i32 render_count,
                      i16 *render_indices, NUMTX *joints,
                      struct DWA_WEIGHT_BLOCK **weights_, i32 flags) {
  Unk73ab20Hier *hier = (Unk73ab20Hier *)model;
  void **weights = (void **)weights_;
  NUMTX matrix;
  NUVEC min, max;
  i32 scratch_depth = 0;
  void *blend;
  void *skin;
  i32 drawn;
  i32 index;
  i32 shadow;
  i32 clip;
  i32 old_clip;
  Unk73ab20Hier *src = hier;
  i32 remap = 0;
  u8 *remap_table = NULL;
  i32 i;

  if (nuspecial_clip_state != -1) {
    clip = nuspecial_clip_state;
  } else {
    clip = ((i32 (*)(NUHGOBJ_EVAL *, NUMTX *, NUMTX *))FUN_00719db0)(
        (NUHGOBJ_EVAL *)hier, world, joints);
  }
  if (nuspecial_nshadowlights <= 0) {
    shadow = 0;
  } else {
    min.z = min.y = min.x = 3.402823466e+38f;
    max.z = max.y = max.x = -3.402823466e+38f;
    for (i = 0; i < hier->joint_count; i++) {
      NuMtxMulVU0(&matrix, &joints[i], world);
      if (!(min.x < matrix.m30))
        min.x = matrix.m30;
      if (!(min.y < matrix.m31))
        min.y = matrix.m31;
      if (!(min.z < matrix.m32))
        min.z = matrix.m32;
      if (!(matrix.m30 < max.x))
        max.x = matrix.m30;
      if (!(matrix.m31 < max.y))
        max.y = matrix.m31;
      if (!(matrix.m32 < max.z))
        max.z = matrix.m32;
    }
    const f64 grid = 0.2f;
    const f64 pad = grid * 0.6f;
    min.x -= grid;
    min.y -= grid;
    min.z -= grid;
    max.x += grid;
    max.y += grid;
    max.z += grid;
    min.x = (f32)(i32)((min.x - pad) / grid) * grid;
    min.y = (f32)(i32)((min.y - pad) / grid) * grid;
    min.z = (f32)(i32)((min.z - pad) / grid) * grid;
    max.x = (f32)(i32)((max.x + pad) / grid) * grid;
    max.y = (f32)(i32)((max.y + pad) / grid) * grid;
    max.z = (f32)(i32)((max.z + pad) / grid) * grid;
    shadow = _NuSpecialClipTestShadowLights((ClipV3 *)&min, (ClipV3 *)&max, 1);
  }
  if (clip != 0 || shadow != 0) {
    old_clip = nuspecial_clip_state;
    nuspecial_clip_state = clip;
    if (Unk_006f2db0((Unk006f2db0Obj *)hier)) {
      remap = 1;
      if (hier->shadow_groups == NULL && hier->alt != NULL) {
        src = hier->alt;
      }
      remap_table = src->remap;
    }
    FUN_006eac90((Unk6eac90Obj *)src, world, joints, remap_table);
    if (remap) {
      for (i = 0; i < hier->joint_count; i++) {
        if (hier->remap[i] != i) {
          joints[i] = joints[hier->remap[i]];
        }
      }
    }
    drawn = 0;
    for (index = 0; index < render_count; index++) {
      i32 layer;
      if (render_indices != NULL) {
        layer = render_indices[index];
        if (layer < 0 || layer >= hier->render_count) {
          continue;
        }
      } else {
        render_count = 1;
        layer = 0;
      }
      if (hier->parts[layer].smooth != NULL ||
          hier->parts[layer].alt_smooth != NULL) {
        *(u32 *)(u32 **)NuDisplayListStreamCursor =
            (*(u32 *)(u32 **)NuDisplayListStreamCursor + 15) & ~15u;
        skin = NuScratchAlloc128(hier->joint_count << 6);
        scratch_depth++;
      }
      blend = weights != NULL ? weights[index] : NULL;
      if (hier->parts[layer].rigid != NULL) {
        for (i = 0; i < hier->joint_count; i++) {
          if (hier->parts[layer].rigid[i] != NULL) {
            nuhspecial_s *h;
            NuMtxMulVU0(&matrix, &joints[i], world);
            h = hier->parts[layer].rigid[i];
            drawn |=
                (h != NULL && h->scene != NULL && h->display_special != NULL)
                    ? NuDisplayListRndrSpecial(h, &matrix, 0, 0, 0)
                    : 0;
          }
        }
      }
      if (hier->parts[layer].alt_rigid != NULL) {
        for (i = 0; i < hier->joint_count; i++) {
          if (hier->parts[layer].alt_rigid[i] != NULL) {
            nuhspecial_s *h;
            NuMtxMulVU0(&matrix, &joints[i], world);
            h = hier->parts[layer].alt_rigid[i];
            drawn |=
                (h != NULL && h->scene != NULL && h->display_special != NULL)
                    ? NuDisplayListRndrSpecial(h, &matrix, 0, 0, 0)
                    : 0;
          }
        }
      }
      if (hier->parts[layer].smooth != NULL ||
          hier->parts[layer].alt_smooth != NULL) {
        NUMTX wcopy;
        nuhspecial_s *h;
        NuMtxMulArrayVU0((NUMTX *)skin, hier->inverse_bind, joints,
                         hier->joint_count);
        wcopy = *world;
        h = hier->parts[layer].smooth;
        if (h != NULL) {
          drawn |= (h->scene == NULL)
                       ? 0
                       : ((h->display_special == NULL)
                              ? 0
                              : NuDisplayListRndrSpecial(
                                    h, &wcopy, 2, (int)skin, (int)blend));
        }
        h = hier->parts[layer].alt_smooth;
        if (h != NULL) {
          drawn |= (h->scene == NULL)
                       ? 0
                       : ((h->display_special == NULL)
                              ? 0
                              : NuDisplayListRndrSpecial(
                                    h, &wcopy, 2, (int)skin, (int)blend));
        }
      }
      if (scratch_depth > 0) {
        NuScratchRelease();
        scratch_depth--;
      }
    }
    nuspecial_clip_state = old_clip;
    nuspecial_shadowLightHaveClipOverrides = 0;
    return drawn;
  }
  nuspecial_shadowLightHaveClipOverrides = 0;
  return 0;
}

struct Unk73b110Entry {
  char pad0[0xb8];
  u8 flags;
  char padb9[7];
  i32 idx;
  i32 handle;
  char pad[0xd0 - 0xc8];
};

struct Unk73b110Item {
  char pad0[0x48];
  u8 *bits;
  char pad4c[0x20];
  i32 count;
  Unk73b110Entry *entries;
  char pad74[2];
  u8 flags;
  char pad77;
  void *vis;
};

struct Unk73b110Vis {
  char pad0[0x18];
  i32 f18;
  u8 *bits;
};

struct Unk73b110Local {
  i32 pad0[0x44];
  Unk73b110Item *item;
  i32 pad114[0x52];
};

// GLOBAL: LEGOBATMAN 0x029f4618
extern i32 g_unk029f4618;
void *FUN_007380a0(void *a, void *b);

// FUNCTION: LEGOBATMAN 0x0073b110
void FUN_0073b110(Unk73b110Item *item, Unk73b110Vis *vis, i32 param3) {
  i32 a, b, i;
  Unk73b110Local local;
  void *p;
  Unk73b110Entry *e;
  struct {
    void *scene;
    void *special;
    void *e;
  } h;

  vis = (Unk73b110Vis *)FUN_007380a0(item->vis, &param3);
  a = (vis != 0 && g_unk009a7270 != 0 && vis->f18 != 0 && g_unk009a7214 != 0);
  b = (currentScene.dyn_light_count != 0 &&
       nuspecial_shadow_manager.first != 0);
  if ((item->flags & 1) == 0 && g_unk029f4618 == 0) {
    p = item->vis;
    if (p == 0) {
      local.item = item;
      h.scene = &local;
    } else {
      h.scene = p;
    }
    for (i = 0; i < item->count; i++) {
      if ((item->entries[i].flags & 2) == 0) {
        continue;
      }
      e = &item->entries[i];
      h.e = e;
      if (b != 0 && (item->bits[e->idx] & 0x20) == 0) {
        continue;
      }
      if (a != 0 && (item->bits[e->idx] & 8) == 0 &&
          ((vis->bits[e->idx >> 3] >> (e->idx & 7)) & 1) == 0) {
        continue;
      }
      if (e != 0 && e->handle != -1 && e->handle != 0) {
        NuDisplayListRndrSpecial((nuhspecial_s *)&h, (numtx_s *)e->handle, 0, 0,
                                 0);
      } else {
        NuDisplayListRndrSpecial((nuhspecial_s *)&h,
                                 (numtx_s *)((char *)e + 0x40), 0, 0, 0);
      }
    }
  }
}

// GLOBAL: LEGOBATMAN 0x029f4614
extern i32 g_unk029f4614;

void FUN_006eb810(NUGLOBALRNDRSTATE *p);
void Unk_006f1b00(void *scene);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0073b270
void NuDisplaySceneRndr(nudisplay_list_s *list) {
  NuDisplayListData *scene = (NuDisplayListData *)list;
  u8 visibility_context[0x2800];
  Unk73b110Local temporary_scene;
  Unk73b110Vis *visibility;
  Unk73b110Item *gscene;
  struct {
    void *scene;
    void *special;
    void *e;
  } handle;
  i32 portal_filter;
  if (g_unk029f4614 != 0) {
    return;
  }
  if ((scene->render_flags & 4) != 0) {
    Unk_006fcec0();
    return;
  }
  FUN_006eb810(scene->local_state);
  visibility = (Unk73b110Vis *)FUN_007380a0(scene->gscene, visibility_context);
  if (currentScene.dyn_light_count != 0 &&
      nuspecial_shadow_manager.first != 0) {
    if (visibility == 0 || (*((u8 *)visibility + 0x28) & 1) == 0) {
      FUN_00733bf0((ClipScene7338b0 *)scene);
    }
  } else {
    if (visibility == 0 || (*((u8 *)visibility + 0x28) & 1) == 0) {
      FUN_007338b0((ClipScene7338b0 *)scene,
                   (ClipVisibility7338b0 *)visibility);
    }
  }
  if (scene->clip_count != 0) {
    scene->render_flags |= 4;
  }
  Unk_006f1b00(scene);
  gscene = scene->gscene;
  if (gscene == 0) {
    temporary_scene.item = (Unk73b110Item *)scene;
    handle.scene = &temporary_scene;
  } else {
    handle.scene = gscene;
  }
  portal_filter =
      g_unk009a7270 != 0 && visibility->f18 != 0 && g_unk009a7214 != 0;
  if ((*((u8 *)scene + 0x76) & 1) != 0 || g_unk029f4618 != 0) {
    return;
  }
  for (i32 i = 0; i < scene->nspecials; ++i) {
    if ((((Unk73b110Entry *)scene->specials)[i].flags & 2) == 0) {
      continue;
    }
    handle.e = &scene->specials[i];
    Unk73b110Entry *special = &((Unk73b110Entry *)scene->specials)[i];
    if (portal_filter != 0 &&
        (scene->visibility_flags[special->idx] & 8) == 0 &&
        ((visibility->bits[special->idx >> 3] >> (special->idx & 7)) & 1) ==
            0) {
      continue;
    }
    if (special != 0 && special->handle != -1 && special->handle != 0) {
      NuDisplayListRndrSpecial((nuhspecial_s *)&handle,
                               (numtx_s *)special->handle, 0, 0, 0);
    } else {
      NuDisplayListRndrSpecial((nuhspecial_s *)&handle,
                               (numtx_s *)((char *)special + 0x40), 0, 0, 0);
    }
  }
}

struct UnkGraphicsRenderTexture;
struct UnkRenderTexFilter;
struct PCEffectTexView;
struct Unk6f3d80Tex;
// GLOBAL: LEGOBATMAN 0x029dcc24
extern i32 g_unk029dcc24;
struct nushaderprogram_s;
// GLOBAL: LEGOBATMAN 0x029f3e2c
extern nushaderprogram_s *g_unk029f3e2c;

void FUN_006f49e0(i32 mode);

u32 *PCGraphicsEffectTextureSampler(UnkGraphicsRenderTexture *texture);
void PCGraphicsSetSamplerTuple(u32 stage, const u32 *tuple);
void PCGraphicsBindEffectTexture(PCEffectTexView *texture, u32 stage);
void FUN_006e84a0();
void Unk_006ea580(i32 *width, i32 *height);
i32 PCGraphicsEffectTextureWidth(struct GRAPHICS_RENDER_TEXTURE *texture_);
i32 PCGraphicsEffectTextureHeight(struct GRAPHICS_RENDER_TEXTURE *texture_);
void PCGraphicsEffectTextureSetFilterFields(struct nueffecttex_s *tex,
                                            i32 first, i32 second, i32 third);

struct Unk73b470Item {
  u8 type;
  u8 id;
  u8 pad2[2];
  void *next;
  u32 pad8[2];
};

struct Unk73b470List {
  u8 pad0[0x14];
  Unk73b470Item *mtl_last;         // 0x14
  Unk73b470Item *dynamic_geometry; // 0x18
  u8 pad1c[8];
  Unk73b470Item *items; // 0x24
  u8 pad28[0x1c];
};

struct Unk73b470Record {
  u8 pad0[0x260];
  nuvec_s endpoint0; // 0x260
  u32 pad26c;
  nuvec_s endpoint1; // 0x270
  u32 pad27c;
  f32 shadow_radius;       // 0x280
  Unk73b470List *lists[2]; // 0x284
  u8 pad28c[8];
  Unk73b470Item *cursor[2]; // 0x294
  Unk73b470Item *first[2];  // 0x29c
  Unk73b470Item *last[2];   // 0x2a4
  u8 pad2ac[0x2d0 - 0x2ac];
};

struct Unk73b470Material {
  u8 pad0[0x268];
  u8 shadow_set : 4; // 0x268
};

struct Unk73b470Object {
  i32 material_count;
  i32 *material_ids;
  i32 *item_indices;
};

struct Unk73b470Display {
  u8 pad0[8];
  Unk73b470Item *items; // 0x08
  u32 pad0c;
  i32 clip_count;                // 0x10
  Unk73b470Object *clip_objects; // 0x14
  u8 pad18[0x10];
  f32 *fade_levels; // 0x28
  u8 pad2c[0x18];
  NUVEC4 *clip_bounds;  // 0x44
  u8 *visibility_flags; // 0x48
};

struct Unk73b470Bounds {
  NUVEC4 center;
  NUVEC4 extent;
};

struct Unk73b470Scene {
  u8 pad0[0xc];
  Unk73b470Material **materials; // 0x0c
  u8 pad10[0xec];
  Unk73b470Bounds *portal_boxes; // 0xfc
  u8 pad100[0x10];
  Unk73b470Display *display_list; // 0x110
};

struct Unk73b470Shadows {
  u8 pad0[0x180];
  Unk73b470Record render_sets[6]; // 0x180
  i32 render_set_count;           // 0x1260
  void FUN_0073b470(Unk73b470Scene *scene);
};

struct __declspec(align(16)) Unk73b470Vec {
  f32 x, y, z, w;
};

#define Unk73b470ItemSetCall(item) ((item)->id = 3)

static inline void Unk73b470ItemInit(Unk73b470Item *item, u8 type, u8 op,
                                     void *next) {
  item->type = type;
  item->next = next;
  item->id = op;
}

struct Unk73b440Eval {
  Unk73ab20Hier *hier;
};

// Joint remap that leaves every joint in place.
// GLOBAL: LEGOBATMAN 0x009a7888
extern i16 g_unk009a7888[32];

// FUNCTION: LEGOBATMAN 0x0073b440
i32 FUN_0073b440(Unk73b440Eval *eval, NUMTX *world, NUMTX *joints) {
  return NuHGobjRndrMtxDwa((NUHGOBJ_EVAL *)eval->hier, world,
                           eval->hier->render_count, g_unk009a7888, joints,
                           NULL, 0);
}

// An empty function (0x006fceb0 is a lone `ret`), see nutexanm_gen.cpp.

// from saga-pc nu2api/nu3d_includes.cpp
// (PC_SPECIAL_SHADOW_LIGHT::RenderSceneShadow)
// FUNCTION: LEGOBATMAN 0x0073b470
void Unk73b470Shadows::FUN_0073b470(Unk73b470Scene *scene) {
  if (nuapi.unkd0 != 0 && nuapi.unkd4 != 0) {
    return;
  }
  i32 set;
  for (set = 0; set < render_set_count; ++set) {
    for (i32 variant = 0; variant < 2; ++variant) {
      render_sets[set].last[variant] = render_sets[set].first[variant] =
          render_sets[set].cursor[variant] = 0;
    }
  }
  Unk73b470Display *display = scene->display_list;
  i32 instance = 0;
  for (i32 clip = 0; clip < display->clip_count; ++clip) {
    if ((display->visibility_flags[instance] & 0x21) != 0x21) {
      while (display->fade_levels[clip] != 0.0f) {
        ++clip;
      }
      ++instance;
      continue;
    }
    NUVEC4 *bounds = display->clip_bounds + instance * 2;
    __declspec(align(16)) NUVEC delta = {global_camera.mtx.m30 - bounds->x,
                                         global_camera.mtx.m31 - bounds->y,
                                         global_camera.mtx.m32 - bounds->z};
    f32 fade_level = display->fade_levels[clip];
    if (fade_level != 0.0f) {
      f32 distance =
          (delta.x * delta.x + delta.y * delta.y) + delta.z * delta.z;
      while (display->fade_levels[clip] > distance) {
        ++clip;
      }
    }
    Unk73b470Object *object = &display->clip_objects[clip];
    for (set = 0; set < render_set_count; ++set) {
      Unk73b470Record &record = render_sets[set];
      Unk73b470Vec sphere;
      sphere.x = scene->portal_boxes[instance].center.x;
      sphere.y = scene->portal_boxes[instance].center.y;
      sphere.z = scene->portal_boxes[instance].center.z;
      sphere.w = scene->portal_boxes[instance].center.w;
      if (ShadowSegmentClip(&render_sets[set].endpoint0,
                            &render_sets[set].endpoint1, (nuvec_s *)&sphere,
                            render_sets[set].shadow_radius,
                            scene->portal_boxes[instance].center.w) != 0) {
        Unk73b470Vec extent;
        Unk73b470Vec center;
        extent.x = scene->portal_boxes[instance].extent.x;
        extent.y = scene->portal_boxes[instance].extent.y;
        extent.z = scene->portal_boxes[instance].extent.z;
        center.x = scene->portal_boxes[instance].center.x;
        center.y = scene->portal_boxes[instance].center.y;
        center.z = scene->portal_boxes[instance].center.z;
        Unk73b470Vec minimum;
        Unk73b470Vec maximum;
        minimum.x = center.x - extent.x;
        minimum.y = center.y - extent.y;
        minimum.z = center.z - extent.z;
        maximum.x = center.x + extent.x;
        maximum.y = center.y + extent.y;
        maximum.z = center.z + extent.z;
        if (((PCFrustumClipSet *)this)
                ->TestBox((NUVEC *)&minimum, (NUVEC *)&maximum, set)) {
          for (i32 i = 0; i < object->material_count; ++i) {
            Unk73b470Material *material =
                scene->materials[object->material_ids[i]];
            Unk73b470List *list =
                material->shadow_set > 0 ? record.lists[1] : record.lists[0];
            i32 variant = list - record.lists[0];
            if (record.cursor[variant] >= record.last[variant]) {
              if (record.cursor[variant] > record.last[variant]) {
                NuErrorUnk006fceb0();
              }
              u32 *stream;
              *(u32 *)(u32 **)NuDisplayListStreamCursor =
                  (*(u32 *)(u32 **)NuDisplayListStreamCursor + 15) & ~15u;
              stream = (u32 *)(u32 **)NuDisplayListStreamCursor;
              record.cursor[variant] = (Unk73b470Item *)((*stream + 15) & ~15u);
              *stream = ((*stream + 15) & ~15u) + 0x310;
              if (record.last[variant] != 0) {
                Unk73b470ItemInit(record.last[variant], 0x8d, 1,
                                  record.cursor[variant]);
              } else {
                record.first[variant] = record.cursor[variant];
              }
              record.last[variant] = (Unk73b470Item *)(*stream - 0x10);
            }
            Unk73b470ItemInit(record.cursor[variant], 0x80, 3,
                              scene->materials[object->material_ids[i]]);
            record.cursor[variant][1] =
                display->items[object->item_indices[i] - 1];
            record.cursor[variant][2] = display->items[object->item_indices[i]];
            Unk73b470ItemSetCall(&record.cursor[variant][1]);
            Unk73b470ItemSetCall(&record.cursor[variant][2]);
            record.cursor[variant] += 3;
          }
        }
      }
    }
    while (display->fade_levels[clip] != 0.0f) {
      ++clip;
    }
    ++instance;
  }
  FUN_0073b110((Unk73b110Item *)display, 0, 0);
  for (set = 0; set < render_set_count; ++set) {
    Unk73b470Record &record = render_sets[set];
    for (i32 variant = 0; variant < 2; ++variant) {
      Unk73b470List *list = record.lists[variant];
      if (record.first[variant] != 0) {
        ((VARIPTR * (*)(struct Unk006f16d0Item *, i32))
             NuDisplayListLinkItems)((Unk006f16d0Item *)list, 1);
        {
          Unk73b470List *list_ = list;
          u8 type = 0x80;
          void *next = scene->materials[0];
          list_->items->type = type;
          Unk73b470ItemSetCall(list_->items);
          list_->items->next = next;
          list_->items++;
        }
        {
          Unk73b470List *list = record.lists[variant];
          void *next = record.first[variant];
          Unk73b470Item *item = record.cursor[variant];
          list->mtl_last->next = next;
          Unk73b470Item *target = &list->dynamic_geometry[1];
          item->type = 0x8d;
          item->next = target;
          item->id = 1;
          list->mtl_last = item;
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0073b9c0
void NuDeferredFilterGen::render() {
  PCEffectTexView *tex = ((PCEffectTexView *)g_d3dCoreGrab.textures[0]);
  i32 mode = g_unk029dcc24;
  UnkRenderTexFilter *b = ((UnkRenderTexFilter *)g_d3dCoreGrab.textures[2]);
  UnkRenderTexFilter *a =
      (UnkRenderTexFilter *)((Unk6f3d80Tex *)g_d3dCoreGrab.textures[1]);
  UnkRenderTexFilter *c =
      (UnkRenderTexFilter *)((Unk6f3d80Tex *)g_d3dCoreGrab.surfaces[2]) != 0
          ? (UnkRenderTexFilter *)((Unk6f3d80Tex *)g_d3dCoreGrab.surfaces[2])
          : ((UnkRenderTexFilter *)g_d3dCoreGrab.textures[3]);
  i32 width;
  NuMovieGrabClear(0x800, 0, 1.0f);
  char ok = (char)((Unk0073a920 *)this)->Run((i32)a, (i32)c);
  FUN_006f49e0(mode);
  if (mode == 3) {
    Nu3dSetShaders((Unk006fe540Shaders *)g_unk029f3e2c);
    if (tex != 0) {
      u32 *s = PCGraphicsEffectTextureSampler((UnkGraphicsRenderTexture *)tex);
      if (((int *)PCDeviceSamplerInvalidation)[0] != (i32)s[0] ||
          ((int *)PCDeviceSamplerInvalidation)[1] != (i32)s[1]) {
        PCGraphicsSetSamplerTuple(
            0, PCGraphicsEffectTextureSampler((UnkGraphicsRenderTexture *)tex));
      }
    }
    PCGraphicsBindEffectTexture(tex, 0);
    FUN_006e84a0();
  }
  i32 w = 0;
  i32 h = 0;
  Unk_006ea580(&w, &h);
  i32 filter;
  width = PCGraphicsEffectTextureWidth((struct GRAPHICS_RENDER_TEXTURE *)b);
  if (width == w &&
      PCGraphicsEffectTextureHeight((struct GRAPHICS_RENDER_TEXTURE *)b) == h) {
    filter = 1;
  } else {
    filter = 2;
  }
  PCGraphicsEffectTextureSetFilterFields((struct nueffecttex_s *)a, 1, 1, 0);
  PCGraphicsEffectTextureSetFilterFields((struct nueffecttex_s *)b, filter,
                                         filter, 0);
  PCGraphicsEffectTextureSetFilterFields((struct nueffecttex_s *)c, 1, 1, 0);
  ((DeferredItemList *)this)->FUN_00708c80((i32)b, (i32)a, (i32)c);
  if (ok != 0) {
    ((DeferredItemList *)this)->FUN_00708a40((i32)b, (i32)a, (i32)c);
  }
  PCGraphicsBindEffectTexture(0, 0);
  PCGraphicsBindEffectTexture(0, 2);
  PCGraphicsBindEffectTexture(0, 6);
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  PCDeviceSetRenderState(0x34, 0);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0073bb60
void NuGScnRndr(NUGSCN *scene) {
  if (scene->additional_scenes != NULL && scene->frame_reset_marker > 0) {
    NuDisplaySceneRndr(
        scene->additional_scenes[scene->frame_reset_marker - 1]->display_list);
  } else {
    NuDisplaySceneRndr(scene->display_list);
  }
  ++scene->frame_reset_marker;
}

// FUNCTION: LEGOBATMAN 0x0073bbb0
void FUN_0073bbb0(Unk73b470Shadows *shadows, Unk73b470Scene *scene) {
  shadows->FUN_0073b470(scene);
}

// GLOBAL: LEGOBATMAN 0x009a7878
extern f32 g_unk009a7878[3];

// GLOBAL: LEGOBATMAN 0x00897df0
extern const NUMTX g_unk00897df0 = {0.5f, 0.0f, 0.0f, 0.0f, 0.0f, -0.5f,
                                    0.0f, 0.0f, 0.0f, 0.0f, 0.5f, 0.0f,
                                    0.5f, 0.5f, 0.5f, 1.0f};
// GLOBAL: LEGOBATMAN 0x009a7830
char *g_unk009a7830 = "Dynamic Material Display Scene";
// GLOBAL: LEGOBATMAN 0x009a7878
f32 g_unk009a7878[3] = {0.0f, 1.0f, 0.0f};
// GLOBAL: LEGOBATMAN 0x009a7888
i16 g_unk009a7888[32] = {0,  1,  2,  3,  4,  5,  6,  7,  8,  9,  10,
                         11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21,
                         22, 23, 24, 25, 26, 27, 28, 29, 30, 31};
