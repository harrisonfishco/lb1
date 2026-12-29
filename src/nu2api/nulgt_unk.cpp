// nu2api/nulgt_unk.cpp: placed by tools/new.py; file name unproven.

#include "nu3d/nudisplaylist_unk.h"
#include "nu3d/nurndrstat.h"
#include "nu3d/nuspecial.h"
#include "nu3d/nuwind.h"
#include "nucore/common.h"
#include "nucore/nuapi_unk.h"
#include "numath/nutrig_unk.h"
#include "nustream/nustreamprocess_unk.h"
#include <stddef.h>

#include "nucore/numem.h"
#include "nucore/nuthread.h"
#include "numath/nufloat.h"
#include "numath/nuvec.h"

#define NU_LGT_RAND() ((i32)(NuLgtSeed = (NuLgtSeed * 0x24cd + 1) & 0xffff))

typedef struct nulgtlaser_s { // size 0x38
  NUVEC start;                // 0x00
  NUVEC end;                  // 0x0c
  f32 width;                  // 0x18
  f32 segment_length;         // 0x1c
  f32 width_wobble;           // 0x20
  f32 end_width_ratio;        // 0x24
  f32 length;                 // 0x28
  u8 type;                    // 0x2c
  u8 arc;                     // 0x2d
  u8 padding[2];              // 0x2e
  u32 colour;                 // 0x30
  i32 seed;                   // 0x34
} NULGTLASER;

extern i32 NuLgtSeed;

// GLOBAL: LEGOBATMAN 0x029f1a1c
extern i32 NuLgtArcLaserCnt;

// GLOBAL: LEGOBATMAN 0x029f2d9c
extern i32 NuLgtArcLaserFrame;

extern NULGTLASER NuLgtLaserData[64];

// GLOBAL: LEGOBATMAN 0x029edc98
extern i32 NuLgtLaserCnt;

#define NUDLISTITEM_SKIP 0
#define NUDLISTITEM_CALL 3
#define NUDLISTITEM_END 4
#define NUDLISTITEM_JUMP 1 /* continue at the item `next` points to */

#define NUDLIST_NEXT 0x8d

extern i32 g_unk029f45f4;

typedef struct NUDISPLAYSORTNODE {
  i32 key;
  i32 unknown_04;
  struct NUDISPLAYSORTNODE *next;
} NUDISPLAYSORTNODE;

const f64 nu_wind_phase_scale = 1.0 / 256.0;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0071f370
void NuWindAnimate(NUWIND *wind, f32 frame_time) {
  if (wind != NULL) {
    f32 phase =
        (f32)(nu_wind_phase_scale * wind->phase_speed_scale * frame_time +
              wind->phase);
    wind->phase = phase;
    if (phase >= 1.0f) {
      wind->phase = NuFmod(phase, 1.0f);
    }
    wind->accumulated_time += frame_time;
    wind->scaled_accumulated_time += wind->scale64 * frame_time;
  }
}
void NuDisplayListResetStateCache(struct nurndrlibstate_s *state);
void NuMemSet128(void *dst, u8 value, i32 count);

#include "nu3d/numtl.h"

// TCS layout, from saga-pc nu2api/nu3d/nudlist.h
typedef struct nusortpri_s {
  i32 sort_pri;                 // 0x00
  NUDISPLAYLISTITEM *items;     // 0x04
  struct nusortpri_s *sys_next; // 0x08
  u8 unknown_0c[0xc];
  u32 sort_flags;                         // 0x18
  struct nudisplay_list_s *display_scene; // 0x1c
  u16 nmtls;                              // 0x20
  u16 mtl_first;                          // 0x22
} NUSORTPRI;

f32 NuFloorF(f32 x);

// GLOBAL: LEGOBATMAN 0x00851018
extern const f64 g_unk00851018;
// GLOBAL: LEGOBATMAN 0x00851088
extern const f64 g_unk00851088;
// GLOBAL: LEGOBATMAN 0x0085ad50
extern const f64 g_unk0085ad50;
// GLOBAL: LEGOBATMAN 0x00898298
extern const f64 g_unk00898298;
// GLOBAL: LEGOBATMAN 0x008982a0
extern const f64 g_unk008982a0;

// One cell holds x in its integer part and z in its fraction.
#define Unk71f3f0Lookup(table, out, u, v)                                      \
  do {                                                                         \
    nuvec_s c0, c1, c2, c3, r0, r1;                                            \
    f32 cell;                                                                  \
    f64 t, t2;                                                                 \
    i32 iy = (i32)((v) * g_unk008982a0);                                       \
    i32 ix = (i32)((u) * g_unk008982a0);                                       \
    f32 *p = (table) - (((iy << 8) + ix) << 2);                                \
    cell = *p++;                                                               \
    c0.x = NuFloorF(cell);                                                     \
    c0.z = ((cell - c0.x) - g_unk00851018) * 2.0f;                             \
    c0.x = c0.x * g_unk0085ad50 - g_unk00851088;                               \
    cell = *p++;                                                               \
    c1.x = NuFloorF(cell);                                                     \
    c1.z = ((cell - c1.x) - g_unk00851018) * 2.0f;                             \
    c1.x = c1.x * g_unk0085ad50 - g_unk00851088;                               \
    cell = *p++;                                                               \
    c2.x = NuFloorF(cell);                                                     \
    c2.z = ((cell - c2.x) - g_unk00851018) * 2.0f;                             \
    c2.x = c2.x * g_unk0085ad50 - g_unk00851088;                               \
    cell = *p++;                                                               \
    c3.x = NuFloorF(cell);                                                     \
    c3.z = ((cell - c3.x) - g_unk00851018) * 2.0f;                             \
    c3.x = c3.x * g_unk0085ad50 - g_unk00851088;                               \
    t = (u) * g_unk00898298;                                                   \
    f32 fu = t - NuFloorF(t);                                                  \
    r0.x = c0.x * (1.0f - fu) + c1.x * fu;                                     \
    r0.z = c0.z * (1.0f - fu) + c1.z * fu;                                     \
    r1.x = c2.x * (1.0f - fu) + c3.x * fu;                                     \
    r1.z = c2.z * (1.0f - fu) + c3.z * fu;                                     \
    t2 = (v) * g_unk00898298;                                                  \
    cell = t2 - NuFloorF(t2);                                                  \
    ((nuvec_s *)(out))->x = r0.x * (1.0f - cell) + r1.x * cell;                \
    ((nuvec_s *)(out))->z = r0.z * (1.0f - cell) + r1.z * cell;                \
    (out)[1] = 0.0f;                                                           \
  } while (0)

// FUNCTION: LEGOBATMAN 0x0071f3f0
void FUN_0071f3f0(Unk71f3f0View *obj, f32 *out, f32 a, f32 b) {
  if (obj != 0 && obj->idx >= 0 && obj->slots[obj->idx] >= 0) {
    f64 h = obj->scale * g_unk00851018;
    f32 u = (a + h) / obj->scale + obj->off;
    f32 v = (h + b) / obj->scale + obj->off;
    if (u >= 1.0f) {
      u = NuFmod(u, 1.0f);
    }
    if (v >= 1.0f) {
      v = NuFmod(v, 1.0f);
    }
    Unk71f3f0Lookup(obj->tab40, out, u, v);
    return;
  }
  out[0] = 0.0f;
  out[2] = 0.0f;
  out[1] = 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0071f6b0
void FUN_0071f6b0(Unk71f3f0View *obj, f32 *out, f32 a, f32 b) {
  if (obj != 0 && obj->idx >= 0 && obj->slots[obj->idx] >= 0) {
    f64 h = obj->scale * g_unk00851018;
    f32 u = (a + h) / obj->scale + obj->off;
    f32 v = (h + b) / obj->scale + obj->off;
    if (u >= 1.0f) {
      u = NuFmod(u, 1.0f);
    }
    if (v >= 1.0f) {
      v = NuFmod(v, 1.0f);
    }
    Unk71f3f0Lookup(obj->tab44, out, u, v);
    return;
  }
  out[0] = 0.0f;
  out[2] = 0.0f;
  out[1] = 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0071f970
void Unk_0071f970(void) {}

// GLOBAL: LEGOBATMAN 0x00b05ffc
extern char g_unk00b05ffc[];

// FUNCTION: LEGOBATMAN 0x0071f980
u8 *Unk_0071f980(void) { return ((u8 *)g_unk00b05ffc); }

u32 NuTexUnk006e6880(u32 *offset, i32 unused, i32 tex_id, i32 w, i32 h,
                     i32 mode);

struct NuTexDim734bd0 {
  i32 width;
  i32 height;
  char pad8[0x10];
  i32 ref_count;
};

#define Unk_TexDim(id)                                                         \
  ((id) <= 0 ? 0 : ((NuTexDim734bd0 **)g_unk029f1884)[(id) - 1])

// FUNCTION: LEGOBATMAN 0x007328d0
i32 FUN_007328d0(i32 *obj, u32 idx, char *path, u32 *buf, i32 end) {
  if (obj != 0 && idx < 8) {
    if (obj[idx] >= 0)
      NuTexDestroy(obj[idx]);
    if (obj[idx + 8] >= 0)
      NuTexDestroy(obj[idx + 8]);
    i32 id = ((i32 (*)(char *, u32 *, u32))NuTexRead)(path, buf, end);
    obj[idx] = id;
    if (id != 0) {
      obj[16] = NuTexUnk006e6880(buf, end, id, Unk_TexDim(id)->width,
                                 Unk_TexDim(id)->height, 1);
      NuStrCat(path, "tree");
      id = ((i32 (*)(char *, u32 *, u32))NuTexRead)(path, buf, end);
      obj[idx + 8] = id;
      if (id != 0)
        obj[17] = NuTexUnk006e6880(buf, end, id, Unk_TexDim(id)->width,
                                   Unk_TexDim(id)->height, 1);
    } else {
      obj[idx] = -1;
    }
    return obj[idx];
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x007329e0
void FUN_007329e0(int *obj, int idx) {
  if (obj != 0) {
    if (obj[idx] > 0) {
      NuTexDestroy(obj[idx]);
      obj[idx] = -1;
      obj[0x10] = 0;
    }
    if (obj[0x11] != 0) {
      NuTexDestroy(obj[idx + 8]);
      obj[idx + 8] = -1;
      obj[0x11] = 0;
    }
  }
}

// 16-byte display-list item.
struct DynItem732a40 {
  u8 type;
  u8 id;
  u8 *next; // 0x04
  u32 pad8[2];
};
// Display-list special material, saga NUDISPLAYLISTSPECIAL.
struct DynList732a40 {
  void *scene;     // 0x00
  i32 material_id; // 0x04
  u32 pad8;
  DynItem732a40 *mtl_item; // 0x0c
  u32 pad10[2];
  DynItem732a40 *dynamic_geometry; // 0x18
};
extern "C" void NuDisplayListCreate(NUDISPLAY_LIST_VIEW *scene, u32 *buffer,
                                    u32 end, i32 item_count, i32 material_count,
                                    i32 unused5, i32 unused6, i32 sort_count,
                                    i32 unused8, i32 unused9);
// GLOBAL: LEGOBATMAN 0x009a7264
static i32 g_unk009a7264 = 8;

static i32 g_unk009a7268 = 6;

extern char *g_unk009a7830;

// from saga-pc nu2api/nu3d_includes.cpp (NuDisplayListCreateDynMtlList)
// FUNCTION: LEGOBATMAN 0x00732a40
void FUN_00732a40(int buffer_ptr, int end) {
  u32 *buffer = (u32 *)buffer_ptr;
  i32 i;
  NuDisplayListCreate(
      (NUDISPLAY_LIST_VIEW *)((char *)&PCDisplaySceneList.dynamic_scene),
      buffer, end, g_unk009a7264 * 128, 128, 0, 0, 128, 0, 0);
  i32 geometry = g_unk009a7268;
  i32 block = g_unk009a7264;
  PCDisplaySceneList.dynamic_scene.sort_count = 0;
  *(char **)((char *)&PCDisplaySceneList.dynamic_scene) = g_unk009a7830;
  for (i = 0; i < 128; i += 4) {
    ((DynList732a40 **)PCDisplaySceneList.dynamic_scene.material_lists)[i]
        ->mtl_item =
        ((DynItem732a40 *)PCDisplaySceneList.dynamic_scene.items) + i * block;
    ((DynList732a40 **)PCDisplaySceneList.dynamic_scene.material_lists)[i]
        ->dynamic_geometry =
        ((DynItem732a40 *)PCDisplaySceneList.dynamic_scene.items) + i * block +
        geometry;
    ((DynList732a40 **)PCDisplaySceneList.dynamic_scene.material_lists)[i]
        ->scene = ((char *)&PCDisplaySceneList.dynamic_scene);
    ((DynList732a40 **)PCDisplaySceneList.dynamic_scene.material_lists)[i]
        ->material_id = i;
    ((DynList732a40 **)PCDisplaySceneList.dynamic_scene.material_lists)[i + 1]
        ->mtl_item = ((DynItem732a40 *)PCDisplaySceneList.dynamic_scene.items) +
                     (i + 1) * block;
    ((DynList732a40 **)PCDisplaySceneList.dynamic_scene.material_lists)[i + 1]
        ->dynamic_geometry =
        ((DynItem732a40 *)PCDisplaySceneList.dynamic_scene.items) +
        (i + 1) * block + geometry;
    ((DynList732a40 **)PCDisplaySceneList.dynamic_scene.material_lists)[i + 1]
        ->scene = ((char *)&PCDisplaySceneList.dynamic_scene);
    ((DynList732a40 **)PCDisplaySceneList.dynamic_scene.material_lists)[i + 1]
        ->material_id = i + 1;
    ((DynList732a40 **)PCDisplaySceneList.dynamic_scene.material_lists)[i + 2]
        ->mtl_item = ((DynItem732a40 *)PCDisplaySceneList.dynamic_scene.items) +
                     (i + 2) * block;
    ((DynList732a40 **)PCDisplaySceneList.dynamic_scene.material_lists)[i + 2]
        ->dynamic_geometry =
        ((DynItem732a40 *)PCDisplaySceneList.dynamic_scene.items) +
        (i + 2) * block + geometry;
    ((DynList732a40 **)PCDisplaySceneList.dynamic_scene.material_lists)[i + 2]
        ->scene = ((char *)&PCDisplaySceneList.dynamic_scene);
    ((DynList732a40 **)PCDisplaySceneList.dynamic_scene.material_lists)[i + 2]
        ->material_id = i + 2;
    ((DynList732a40 **)PCDisplaySceneList.dynamic_scene.material_lists)[i + 3]
        ->mtl_item = ((DynItem732a40 *)PCDisplaySceneList.dynamic_scene.items) +
                     (i + 3) * block;
    ((DynList732a40 **)PCDisplaySceneList.dynamic_scene.material_lists)[i + 3]
        ->dynamic_geometry =
        ((DynItem732a40 *)PCDisplaySceneList.dynamic_scene.items) +
        (i + 3) * block + geometry;
    ((DynList732a40 **)PCDisplaySceneList.dynamic_scene.material_lists)[i + 3]
        ->scene = ((char *)&PCDisplaySceneList.dynamic_scene);
    ((DynList732a40 **)PCDisplaySceneList.dynamic_scene.material_lists)[i + 3]
        ->material_id = i + 3;
  }
  *buffer = (*buffer + 15) & ~15u;
  PCDisplaySceneList.new_material_count = 0;
  (*(QFntLoadMtl ***)&PCDisplaySceneList.new_materials) =
      (QFntLoadMtl **)*buffer;
  *buffer += 0x200;
  PCDisplaySceneList.deleted_material_count = 0;
  (*(u32 *)&PCDisplaySceneList.deleted_materials) = *buffer;
  *buffer += 0x200;
  PCDisplaySceneList.material_used = (u8 *)*buffer;
  *buffer += 0x80;
  PCDisplaySceneList.material_buffers_used = (u8 *)*buffer;
  *buffer += 0x80;
  memset(PCDisplaySceneList.material_used, 0, 0x80);
  memset(PCDisplaySceneList.material_buffers_used, 0, 0x80);
  PCDisplaySceneList.material_buffer = (*buffer + 15) & ~15u;
  *buffer = ((*buffer + 15) & ~15u) + 0x4000;
  PCDisplaySceneList.material_buffer_end = *buffer;
  DynItem732a40 *first = PCDisplaySceneList.particles.first;
  first->type = 0x8d;
  first->next = 0;
  first->id = 1;
  (*(DynItem732a40 **)&PCDisplaySceneList.particles.mtl_last) =
      PCDisplaySceneList.particles.first;
  PCDisplaySceneList.particles.state = (Unk6eaf10 *)((*buffer + 3) & ~3u);
  *buffer = ((*buffer + 3) & ~3u) + 0x24;
  NuDisplayListResetStateCache(
      (struct nurndrlibstate_s *)PCDisplaySceneList.particles.state);
  PCDisplaySceneList.dynamic_scene.render_flags |= 0x10;
  (*(DynItem732a40 **)&PCDisplaySceneList.particles.mtl_last) =
      PCDisplaySceneList.particles.first;
}

static inline u32 AlignUp(u32 value, u32 align) {
  return (value + (align - 1)) & ~(align - 1);
}

struct Anim733170;

// The display scene and its parts (saga NUDISPLAY_LIST).
struct Item733170 { // size 0x10
  u8 type;          // 0x00
  u8 id;            // 0x01
  u8 pad2[2];
  void *next; // 0x04
  u32 pad8[2];
};

struct Scene733170;
struct State733170 {
  u8 pad0[0x24];
};
struct List733170 {     // size 0x44
  Scene733170 *scene;   // 0x00
  i32 material_id;      // 0x04
  State733170 *state;   // 0x08
  Item733170 *mtl_item; // 0x0c
  Item733170 *first;    // 0x10
  Item733170 *mtl_last; // 0x14
  Item733170 *dynamic;  // 0x18
  u32 pad1c[3];
  Item733170 *scene_first[2]; // 0x28
  Item733170 *scene_next;     // 0x30
  i32 scene_buffer;           // 0x34
  i32 scene_item_count;       // 0x38
  u32 pad3c[2];
};
struct Mtl733170 { // size 0x2c4
  u8 pad0[0x3c];
  List733170 *display_list; // 0x3c
  u8 pad40[0x2c0 - 0x40];
  u16 version; // 0x2c0
  u16 pad2c2;
};

struct Scene733170;
struct SortPri733170 { // size 0x24
  i32 sort_pri;        // 0x00
  Item733170 *items;   // 0x04
  SortPri733170 *next; // 0x08
  u32 padc;
  SortPri733170 *self; // 0x10
  u32 pad14[2];
  Scene733170 *scene; // 0x1c
  u32 pad20;
};
struct Unk78_733170 {
  u8 pad0[0x12c];
  u32 addr12c;
};
struct Scene733170 { // size 0x90
  u32 pad0;
  i32 item_count;    // 0x04
  Item733170 *items; // 0x08
  u32 padc;
  i32 clip_count; // 0x10
  u32 pad14[7];
  void *clip_used[2]; // 0x30
  u32 pad38[5];
  u32 material_count;          // 0x4c
  Mtl733170 **materials;       // 0x50
  List733170 **material_lists; // 0x54
  void *material_used[2];      // 0x58
  i32 sort_count;              // 0x60
  SortPri733170 *sort_pris;    // 0x64
  u32 pad68[3];                // 0x68
  u32 render_flags;            // 0x74
  Unk78_733170 *p78;           // 0x78
  u32 pad7c;                   // 0x7c
  void *local_state;           // 0x80
  u32 pad84[2];                // 0x84
  Anim733170 *material_anims;  // 0x8c
};
struct Anim733170 { // size 0x10
  Scene733170 *scene;
  u32 pad4[2];
  i32 next;
};
struct NuDisplayScene;
void NuDisplaySceneAddPS(NuDisplayScene *scene);

static void ResetSceneBeforeFramePC(NUDISPLAY_LIST_VIEW *scene, i32 force);

// The scene registry: the count at 0x029f4018, the scenes right after it.
struct SceneList733170 {
  i32 count;
  Scene733170 *scenes[1];
};
i32 Unk006f1b70(struct Unk006f1b70Obj *a, struct Unk006f1b70Obj *b, u32 *cursor,
                u32 limit);
struct Obj732d50 {
  u32 pad0;
  i32 id;              // 0x04
  Unk6eaf10 *o;        // 0x08
  char *mtl;           // 0x0c
  DynItem732a40 *head; // 0x10
  DynItem732a40 *tail; // 0x14
};
struct Scene732d50 {
  u8 pad0[0x54];
  Obj732d50 **objs;     // 0x54
  u8 *material_used[2]; // 0x58
  u8 pad60[0x74 - 0x60];
  u32 flags; // 0x74
};
struct DynScene732d50 {
  u32 a;                // 0x00
  DynItem732a40 *items; // 0x04
  u32 pad8[3];
  u32 flags; // 0x14
  u32 pad18;
  Scene732d50 *scene; // 0x1c
  u16 count;          // 0x20
  u16 first;          // 0x22
};
struct Node732d50 {
  u32 a; // 0x00
  u32 pad4;
  Node732d50 *next; // 0x08
  u32 padc[2];
  u32 flags; // 0x14
  u32 pad18;
  Scene732d50 *scene; // 0x1c
  u16 count;          // 0x20
  u16 first;          // 0x22
};
struct SceneList732d50 {
  i32 count;
  void **entries;
  u32 pad8;
  u32 padc;
  DynItem732a40 item; // 0x10
};

// from saga-pc nu2api/nu3d_includes.cpp (NuDisplayListAddRenderScene)
// FUNCTION: LEGOBATMAN 0x00732d50
i32 NuDisplayListAddRenderScene(void) {
  i32 n = 0;
  void **list = NULL;
  *(u32 *)(u32 **)NuDisplayListStreamCursor =
      (*(u32 *)(u32 **)NuDisplayListStreamCursor + 15) & ~15u;
  u32 *cursor = (u32 *)(u32 **)NuDisplayListStreamCursor;
  if (nuapi.unkb4 == 0) {
    list = (void **)*cursor;
    *cursor += PCDisplaySceneList.sort_count * 4 + 4;
    for (Node732d50 *node =
             (Node732d50 *)(*(int *)&PCDisplaySceneList.sort_list);
         node != NULL; node = node->next) {
      if (node->scene != NULL && (node->scene->flags & 0x10) != 0) {
        if ((node->scene->flags & 2) != 0) {
          DynScene732d50 *out = (DynScene732d50 *)((*cursor + 3) & ~3u);
          *cursor = ((*cursor + 3) & ~3u) + 0x24;
          out->a = node->a;
          out->items = (DynItem732a40 *)*cursor;
          out->scene = node->scene;
          out->count = node->count;
          out->first = node->first;
          i32 v = 0;
          for (i32 k = 0; k < node->count; ++k) {
            Obj732d50 *obj = node->scene->objs[node->first + k];
            if (obj->tail != obj->head) {
              char *mtl = obj->mtl;
              if (*(u8 *)(mtl + 0x10) == 0x80) {
                out->items[v] = *(DynItem732a40 *)(mtl + 0x10);
              } else {
                out->items[v] = *(DynItem732a40 *)(mtl + 0x30);
              }
              ++v;
              out->items[v] = *obj->head;
              ++v;
              obj->tail->next = (u8 *)&out->items[v];
              obj->tail = obj->head;
              NuDisplayListResetStateCache((struct nurndrlibstate_s *)obj->o);
            }
          }
          out->items[v].id = 4;
          out->items[v].next = NULL;
          out->items[v].type = 0x84;
          ++v;
          *cursor += v * 16;
          list[n] = out;
          ++n;
          out->flags |= 2;
        }
      } else if ((node->flags & 2) == 0 &&
                 (node->scene == NULL || (node->scene->flags & 6) != 0)) {
        i32 visible = 0;
        for (i32 k = 0; k < node->count; ++k) {
          Obj732d50 *obj = node->scene->objs[node->first + k];
          u8 *used = node->scene->material_used[(node->scene->flags >> 15) & 1];
          if (((1 << (obj->id % 8)) & used[obj->id / 8]) != 0) {
            ++visible;
          }
        }
        if (visible > 0) {
          list[n] = node;
          ++n;
          node->flags |= 2;
        }
      }
    }
  }
  if (n == 0 && (*(DynItem732a40 **)&PCDisplaySceneList.particles.mtl_last) ==
                    PCDisplaySceneList.particles.first) {
    return -1;
  }
  g_unk029f4534[g_unk029f4530] = (void *)((*cursor + 3) & ~3u);
  *cursor = ((*cursor + 3) & ~3u) + 0x20;
  ((SceneList732d50 *)g_unk029f4534[g_unk029f4530])->count = n;
  ((SceneList732d50 *)g_unk029f4534[g_unk029f4530])->entries = list;
  ((SceneList732d50 *)g_unk029f4534[g_unk029f4530])->pad8 = 0;
  ((SceneList732d50 *)g_unk029f4534[g_unk029f4530])->padc = 0;
  DynItem732a40 *end =
      (*(DynItem732a40 **)&PCDisplaySceneList.particles.mtl_last);
  if (end != PCDisplaySceneList.particles.first) {
    end->type = 0x84;
    end->next = NULL;
    end->id = 4;
    ((SceneList732d50 *)g_unk029f4534[g_unk029f4530])->item =
        *PCDisplaySceneList.particles.first;
    NuDisplayListResetMaterialCursor(
        (NUDISPLAYLIST *)&PCDisplaySceneList.particles);
  } else {
    DynItem732a40 *item =
        &((SceneList732d50 *)g_unk029f4534[g_unk029f4530])->item;
    item->type = 0x84;
    item->next = NULL;
    item->id = 4;
  }
  g_unk029f4530++;
  return g_unk029f4530 - 1;
}

struct DrawBucket007330f0 {
  i32 n0;
  void **l0;
  i32 n1;
  void **l1;
};

extern "C" void NuDisplayListBeginCriticalSection();

extern "C" void NuDisplayListEndCriticalSection();

// FUNCTION: LEGOBATMAN 0x007330f0
void DrawBucketFlush_007330f0(i32 idx, u8 flag) {
  NuDisplayListBeginCriticalSection();
  DrawBucket007330f0 **slot = &g_unk029f4594[idx];
  i32 n;
  void **list;
  if (flag) {
    n = (*&g_unk029f4594[idx])->n1;
    list = (*&g_unk029f4594[idx])->l1;
  } else {
    n = (*&g_unk029f4594[idx])->n0;
    list = (*&g_unk029f4594[idx])->l0;
  }
  i32 i = 0;
  if (n != 0) {
    do {
      NuDisplayListDrawItems(((void **)list[i])[1]);
      i++;
    } while (i != n);
  }
  if (!flag) {
    NuDisplayListDrawItems((char *)*&g_unk029f4594[idx] + 0x10);
  }
  NuDisplayListEndCriticalSection();
}

struct Gscn738510 { // size 0x25c
  u8 pad0[0x40];
  Gscn738510 **copies; // 0x40
  u8 pad44[0x110 - 0x44];
  Scene733170 *display; // 0x110
  u8 pad114[0x25c - 0x114];
};

Scene733170 *NuDisplaySceneClone(Scene733170 *source, VARIPTR *buffer,
                                 VARIPTR buffer_end);

struct AnimHeader738160 {
  u32 magic;
  u8 pad4[6];
  u16 length_a; // 0x0a
  u8 padc[2];
  u16 length_b; // 0x0e
  u8 pad10[6];
  u16 frames; // 0x16
};
struct Special738160 {
  u8 pad0[0x70];
  f32 tx, ty, tz; // 0x70
  u8 pad7c[0xb8 - 0x7c];
  u32 flags; // 0xb8
  u8 padbc[0xd0 - 0xbc];
};
struct Display738160 {
  u8 pad0[0x70];
  Special738160 *specials; // 0x70
};
struct Instance738160 {
  f32 m[12];
  f32 tx, ty, tz, tw; // 0x30
  f32 tfactor;        // 0x40
  f32 first_frame;    // 0x44
  f32 interval;       // 0x48
  f32 ltime;          // 0x4c
  u32 flags;          // 0x50
  u32 pad54;
  f32 prev_eval_time; // 0x58
  u16 anim_index;     // 0x5c
  u16 special_index;  // 0x5e
};
struct Lookup738160 {
  u16 pad0;
  u16 end_frame; // 0x02
  u32 pad4[2];
};
struct Gscn738160 {
  u8 pad0[0x48];
  i16 num_instances;         // 0x48
  i16 num_anims;             // 0x4a
  Instance738160 *instances; // 0x4c
  u8 *matrices;              // 0x50
  AnimHeader738160 **anims;  // 0x54
  u8 pad58[0x110 - 0x58];
  Display738160 *display; // 0x110
  u8 pad114[0x1e0 - 0x114];
  Lookup738160 *lookups; // 0x1e0
};

// from saga-pc nu2api/nu3d_includes.cpp (NuGScnUpdate)
// FUNCTION: LEGOBATMAN 0x00738160
void NuGScnUpdate(void *scene, f32 delta) {
  Gscn738160 *gscn = (Gscn738160 *)scene;
  u8 *matrix = gscn->matrices;
  f32 frame = 0.0f;
  if (gscn->anims == NULL) {
    return;
  }
  Display738160 *display = gscn->display;
  Instance738160 *instance = gscn->instances;
  if (gscn->lookups != NULL && ((i32 *)gscn->lookups)[-1] < 2) {
    gscn->lookups = NULL;
  }
  for (i32 i = 0; i < gscn->num_instances; ++i, ++instance, matrix += 0x40) {
    i32 visible = 1;
    if (instance->anim_index >= gscn->num_anims) {
      continue;
    }
    Special738160 *special = &display->specials[instance->special_index];
    if ((special->flags & 2) == 0) {
      visible = 0;
    }
    Lookup738160 *lookup = NULL;
    if ((instance->flags >> 22) != 0 && gscn->lookups != NULL) {
      lookup = &gscn->lookups[(instance->flags >> 22) - 1];
    } else if (!visible) {
      continue;
    }
    AnimHeader738160 *anim = gscn->anims[instance->anim_index];
    f32 end_frame;
    if (anim != NULL) {
      if ((anim->magic & 0xffffff00) == 0x414e4900) {
        if (anim->frames != 0) {
          end_frame = (f32)(i32)anim->frames;
        } else {
          end_frame = (f32)(anim->length_b + anim->length_a);
        }
      } else {
        end_frame = *(f32 *)anim;
      }
    } else if (lookup != NULL) {
      end_frame = (f32)lookup->end_frame;
    } else {
      continue;
    }
    if (end_frame == 0.0f) {
      continue;
    }
    if ((instance->flags & 1) != 0) {
      instance->ltime = delta * instance->tfactor + instance->ltime;
      if ((instance->flags & 4) != 0 &&
          instance->ltime >= instance->first_frame) {
        instance->flags &= ~4u;
        instance->ltime -= instance->first_frame - 1.0f;
      }
      if ((instance->flags & 4) == 0) {
        if (instance->ltime >= instance->interval + end_frame) {
          if ((instance->flags & 8) != 0) {
            // Floored through a pointer: by name, the period is kept across
            // the call.
            f32 *repeats = &frame;
            frame = (instance->ltime - 1.0f) /
                    (instance->interval + end_frame - 1.0f);
            *repeats = NuFloorF(frame);
            f32 elapsed = (instance->interval + end_frame - 1.0f) * *repeats;
            instance->ltime -= elapsed;
            frame = instance->ltime;
          } else {
            instance->flags &= ~1u;
            instance->ltime = end_frame;
            frame = end_frame;
          }
        } else if (instance->ltime > end_frame) {
          frame = end_frame;
        } else if (instance->ltime < 1.0f) {
          instance->flags &= ~1u;
          instance->ltime = 1.0f;
          frame = 1.0f;
        } else {
          frame = instance->ltime;
        }
        if ((instance->flags & 2) != 0) {
          frame = end_frame + 1.0f - frame;
        }
      }
    } else {
      frame = instance->ltime;
    }
    if (frame != instance->prev_eval_time) {
      if (lookup != NULL) {
        u32 flags = instance->flags;
        u8 index = (u8)(flags >> 14);
        u8 value;
        i32 changed =
            StateAnimEvaluate2((STATE_ANIM *)lookup, &index, &value, frame);
        instance->flags = (flags & ~0x3fc000u) | ((u32)index << 14);
        if (changed != 0) {
          u8 shown = value;
          i32 special_index = instance->special_index;
          if (special_index != 0xffff) {
            special = &display->specials[special_index];
            if (shown != 0) {
              special->flags |= 2;
            } else {
              special->flags &= ~2u;
            }
          }
          if (shown == 0) {
            anim = NULL;
          }
        }
      }
      if (anim != NULL) {
        NuAnimData2CalcMatrix((i32)anim, 0, frame, (i32)matrix);
      }
      instance->prev_eval_time = frame;
    }
    if (anim != NULL) {
      NuMtxCopyRaw(instance->m, (f32 *)matrix);
      instance->tx += special->tx;
      instance->ty += special->ty;
      instance->tz += special->tz;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00738510
Gscn738510 *FUN_00738510(VARIPTR *buf, VARIPTR end, char *name, i32 count) {
  u32 original = buf->addr;
  Gscn738510 *scene = (Gscn738510 *)FUN_00731b70(name, &buf->addr, end, 0);
  if (scene == 0 || count == 1)
    return scene;
  Gscn738510 **copies = (Gscn738510 **)((buf->addr + 0x1f) & 0xffffffe0);
  buf->addr = ((buf->addr + 0x1f) & 0xffffffe0) + count * 4;
  i32 i;
  for (i = 0; i < count - 1; i++) {
    copies[i] = (Gscn738510 *)((buf->addr + 0x1f) & 0xffffffe0);
    buf->addr = ((buf->addr + 0x1f) & 0xffffffe0) + sizeof(Gscn738510);
  }
  if (buf->addr > end.addr) {
    NuGScnRemove((nugscn_s *)scene);
    buf->addr = original;
    Unk_006fcea0(name);
    return 0;
  }
  for (i = 0; i < count - 1; i++) {
    *copies[i] = *scene;
    copies[i]->display = NuDisplaySceneClone(scene->display, buf, end);
    if (copies[i]->display == 0) {
      for (i32 j = 0; j < i; j++)
        FUN_00720900((NUDISPLAY_LIST_VIEW *)copies[j]->display);
      NuGScnRemove((nugscn_s *)scene);
      buf->addr = original;
      Unk_006fcea0(name);
      return 0;
    }
    copies[i]->display->p78 = (Unk78_733170 *)copies[i];
  }
  copies[count - 1] = 0;
  scene->copies = copies;
  return scene;
}

// from saga-pc nu2api/nu3d_includes.cpp (NuDisplaySceneClone)
// FUNCTION: LEGOBATMAN 0x00733170
Scene733170 *NuDisplaySceneClone(Scene733170 *source, VARIPTR *buffer,
                                 VARIPTR buffer_end) {
  u32 original;
  Scene733170 *scene;
  List733170 *first_list;
  State733170 *states;
  Item733170 *heads;
  Mtl733170 *materials;
  i32 i;
  i32 j;
  i32 clip_bytes;
  i32 material_bytes;

  NuThreadCriticalSectionBegin(g_unk029f45f4);
  original = buffer->addr;
  scene = (Scene733170 *)AlignUp(buffer->addr, 4);
  buffer->addr = AlignUp(buffer->addr, 4);
  buffer->addr += sizeof(*scene);
  if (buffer->addr > buffer_end.addr) {
    buffer->addr = original;
    NuThreadCriticalSectionEnd(g_unk029f45f4);
    return NULL;
  }
  *scene = *source;
  scene->items = (Item733170 *)AlignUp(buffer->addr, 4);
  buffer->addr = AlignUp(buffer->addr, 4);
  buffer->addr += source->item_count * sizeof(Item733170);
  clip_bytes = (((source->clip_count + 7) / 8) * 2 / 16 + 1) * 16;
  scene->clip_used[0] = (void *)AlignUp(buffer->addr, 16);
  buffer->addr = AlignUp(buffer->addr, 16);
  buffer->addr += clip_bytes;
  scene->clip_used[1] = (void *)AlignUp(buffer->addr, 16);
  buffer->addr = AlignUp(buffer->addr, 16);
  buffer->addr += clip_bytes;
  material_bytes = (((i32)((source->material_count + 7) >> 3) >> 4) + 1) * 16;
  scene->material_used[0] = (void *)AlignUp(buffer->addr, 16);
  buffer->addr = AlignUp(buffer->addr, 16);
  buffer->addr += material_bytes;
  scene->material_used[1] = (void *)AlignUp(buffer->addr, 16);
  buffer->addr = AlignUp(buffer->addr, 16);
  buffer->addr += material_bytes;
  first_list = (List733170 *)AlignUp(buffer->addr, 4);
  buffer->addr = AlignUp(buffer->addr, 4);
  buffer->addr += source->material_count * sizeof(*first_list);
  scene->material_lists = (List733170 **)AlignUp(buffer->addr, 4);
  buffer->addr = AlignUp(buffer->addr, 4);
  buffer->addr += source->material_count * sizeof(*scene->material_lists);
  states = (State733170 *)AlignUp(buffer->addr, 4);
  buffer->addr = AlignUp(buffer->addr, 4);
  buffer->addr += source->material_count * sizeof(*states);
  heads = (Item733170 *)AlignUp(buffer->addr, 4);
  buffer->addr = AlignUp(buffer->addr, 4);
  buffer->addr += source->material_count * sizeof(*heads);
  materials = (Mtl733170 *)AlignUp(buffer->addr, 4);
  buffer->addr = AlignUp(buffer->addr, 4);
  buffer->addr += source->material_count * sizeof(*materials);
  scene->materials = (Mtl733170 **)AlignUp(buffer->addr, 4);
  buffer->addr = AlignUp(buffer->addr, 4);
  buffer->addr += source->material_count * sizeof(*scene->materials);
  if (source->material_anims != NULL) {
    scene->material_anims = (Anim733170 *)AlignUp(buffer->addr, 4);
  }
  buffer->addr = AlignUp(buffer->addr, 4);
  buffer->addr += sizeof(Anim733170);
  scene->local_state = (void *)AlignUp(buffer->addr, 4);
  buffer->addr = AlignUp(buffer->addr, 4);
  buffer->addr += 0x29c;
  if (buffer->addr > buffer_end.addr) {
    buffer->addr = original;
    NuThreadCriticalSectionEnd(g_unk029f45f4);
    return NULL;
  }
  memcpy(scene->items, source->items, source->item_count * sizeof(Item733170));
  scene->sort_pris = (SortPri733170 *)AlignUp(buffer->addr, 4);
  buffer->addr = AlignUp(buffer->addr, 4);
  buffer->addr += source->sort_count * sizeof(SortPri733170);
  memset(scene->clip_used[0], 0, clip_bytes);
  memset(scene->clip_used[1], 0, clip_bytes);
  memset(scene->material_used[0], 0, material_bytes);
  memset(scene->material_used[1], 0, material_bytes);
  memset(states, 0, source->material_count * sizeof(*states));
  memset(heads, 0, source->material_count * sizeof(*heads));
  for (i = 0; i < (i32)source->material_count; ++i) {
    scene->material_lists[i] = &first_list[i];
    *scene->material_lists[i] = *source->material_lists[i];
    scene->material_lists[i]->scene = scene;
    scene->material_lists[i]->state = &states[i];
    scene->material_lists[i]->mtl_item =
        scene->items + (source->material_lists[i]->mtl_item - source->items);
    scene->material_lists[i]->dynamic =
        scene->items + (source->material_lists[i]->dynamic - source->items);
    scene->material_lists[i]->first = &heads[i];
    scene->material_lists[i]->mtl_last = scene->material_lists[i]->first;
    scene->material_lists[i]->scene_first[0] =
        (Item733170 *)AlignUp(buffer->addr, 16);
    buffer->addr = AlignUp(buffer->addr, 16);
    buffer->addr +=
        source->material_lists[i]->scene_item_count * sizeof(Item733170);
    scene->material_lists[i]->scene_first[1] =
        (Item733170 *)AlignUp(buffer->addr, 16);
    buffer->addr = AlignUp(buffer->addr, 16);
    buffer->addr +=
        source->material_lists[i]->scene_item_count * sizeof(Item733170);
    {
      Item733170 *head = scene->material_lists[i]->first;
      head->type = 0x8d;
      head->next = NULL;
      head->id = 1;
    }
  }
  for (i = 0; i < (i32)source->material_count; ++i) {
    scene->materials[i] = &materials[i];
    *scene->materials[i] = *source->materials[i];
    scene->materials[i]->display_list =
        &first_list[source->materials[i]->display_list -
                    source->material_lists[0]];
    {
      Mtl733170 *material = scene->materials[i];
      NuMtlUpdatePS((numtl_s *)material);
      ++material->version;
    }
  }
  memcpy(scene->sort_pris, source->sort_pris,
         source->sort_count * sizeof(SortPri733170));
  for (i = 0; i < source->sort_count; ++i) {
    scene->sort_pris[i].items =
        scene->items + (source->sort_pris[i].items - source->items);
    scene->sort_pris[i].scene = scene;
    scene->sort_pris[i].self = &scene->sort_pris[i];
  }
  for (i = 0; i < source->item_count; ++i) {
    switch (scene->items[i].type) {
    case 0x80: {
      void *next = source->items[i].next;
      for (j = 0; j < (i32)source->material_count; ++j) {
        if (next == source->materials[j]) {
          scene->items[i].next = scene->materials[j];
          break;
        }
      }
      break;
    }
    case 0x85:
      scene->items[i].next =
          scene->items + ((Item733170 *)source->items[i].next - source->items);
      break;
    }
  }
  if (scene->material_anims != NULL) {
    *scene->material_anims = *source->material_anims;
    scene->material_anims->scene = scene;
    scene->material_anims->next = g_unk029f45f8;
    g_unk029f45f8 = (int)scene->material_anims;
  }
  memset(scene->local_state, 0, 0x29c);
  if (!Unk006f1b70((Unk006f1b70Obj *)source, (Unk006f1b70Obj *)scene,
                   &buffer->addr, buffer_end.addr)) {
    goto fail;
  }
  {
    SceneList733170 *list = (SceneList733170 *)(i32 *)&PCDisplaySceneList;
    list->scenes[list->count] = scene;
    list->count++;
  }
  ResetSceneBeforeFramePC((NUDISPLAY_LIST_VIEW *)scene, 1);
  for (i = 0; i < scene->sort_count; ++i) {
    scene->sort_pris[i].sort_pri &= 0x1ffff;
    if (numtl_renderplane != 0) {
      scene->sort_pris[i].sort_pri += numtl_renderplane << 17;
    }
    {
      // The inlined copy of DisplayInsertSortPC (0x0071fce0).
      SortPri733170 *node = &scene->sort_pris[i];
      SortPri733170 *prev = NULL;
      SortPri733170 *cur =
          (SortPri733170 *)(*(int *)&PCDisplaySceneList.sort_list);

      if ((*(int *)&PCDisplaySceneList.sort_list) == 0) {
        (*(int *)&PCDisplaySceneList.sort_list) = (int)node;
        node->next = NULL;
      } else {
        while (cur != NULL && cur->sort_pri < node->sort_pri) {
          prev = cur;
          cur = cur->next;
        }
        if (prev == NULL) {
          node->next = (SortPri733170 *)(*(int *)&PCDisplaySceneList.sort_list);
          (*(int *)&PCDisplaySceneList.sort_list) = (int)node;
        } else {
          node->next = cur;
          prev->next = node;
        }
      }
      PCDisplaySceneList.sort_count++;
    }
  }
  scene->render_flags = (scene->render_flags & ~0x10u) | 0x2000;
  {
    i32 bytes = (source->clip_count + 7) / 8;
    source->p78->addr12c = AlignUp(buffer->addr, 128);
    buffer->addr = AlignUp(buffer->addr, 128);
    buffer->addr += bytes;
  }
  NuDisplaySceneAddPS((NuDisplayScene *)scene);
  NuThreadCriticalSectionEnd(g_unk029f45f4);
  if (buffer->addr > buffer_end.addr) {
    buffer->addr = original;
    return NULL;
  }
  return scene;

fail:
  buffer->addr = original;
  NuThreadCriticalSectionEnd(g_unk029f45f4);
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0071f990
static void ResetSceneBeforeFramePC(NUDISPLAY_LIST_VIEW *scene, i32 force) {
  i32 blocks;
  u32 i;
  if (force == 0 && (scene->render_flags & 6) == 0) {
    return;
  }
  if (scene->material_count != 0) {
    NuMemSet128(scene->material_used[(scene->render_flags >> 15) & 1], 0,
                (static_cast<i32>((scene->material_count + 7) >> 3) >> 4) + 1);
  }
  if (scene->clip_count != 0) {
    blocks = (((static_cast<i32>(scene->clip_count) + 7) / 8) * 2) / 16 + 1;
    NuMemSet128(scene->clip_used[(scene->render_flags >> 15) & 1], 0, blocks);
    if (force != 0) {
      NuMemSet128(scene->clip_used[((scene->render_flags >> 15) ^ 1) & 1], 255,
                  blocks);
    }
  }
  for (i = 0; i < scene->material_count; ++i) {
    NUDISPLAYLIST *list = scene->material_lists[i];
    list->mtl_last = list->first;
    if (force != 0) {
      list->scene_buffer = 0;
    } else {
      list->scene_buffer = list->scene_buffer == 0;
    }
    list->scene_next = list->scene_first[list->scene_buffer];
    NuDisplayListResetStateCache((nurndrlibstate_s *)list->state);
  }
  scene->render_flags &= ~14u;
}

extern "C" void *memset(void *, int, unsigned int);
void Unk_006f1640(void);

// from saga nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0071fa80
extern "C" void NuDisplayListCreate(NUDISPLAY_LIST_VIEW *scene, u32 *buffer,
                                    u32 end, i32 item_count, i32 material_count,
                                    i32 unused5, i32 unused6, i32 sort_count,
                                    i32 unused8, i32 allocate_materials) {
  i32 i;
  i32 used_size;
  NUDISPLAYLIST *lists;
  NUDISPLAYLISTITEM *first;
  *buffer = (*buffer + 15) & ~15u;
  scene->item_count = item_count;
  scene->items = (NUDISPLAYLISTITEM *)((*buffer + 15) & ~15u);
  *buffer = ((*buffer + 15) & ~15u) + item_count * sizeof(NUDISPLAYLISTITEM);
  scene->material_count = material_count;
  *buffer = (*buffer + 15) & ~15u;
  scene->display_materials = (NUMTL **)((*buffer + 15) & ~15u);
  *buffer = ((*buffer + 15) & ~15u) + material_count * sizeof(NUMTL *);
  scene->material_lists = (NUDISPLAYLIST **)((*buffer + 15) & ~15u);
  *buffer = ((*buffer + 15) & ~15u) + material_count * sizeof(NUDISPLAYLIST *);
  memset(scene->display_materials, 0, material_count * sizeof(NUMTL *));
  memset(scene->material_lists, 0, material_count * sizeof(NUDISPLAYLIST *));
  if (allocate_materials != 0) {
    u8 *materials = (u8 *)((*buffer + 15) & ~15u);
    *buffer = ((*buffer + 15) & ~15u) + material_count * 0x2c4;
    for (i = 0; i < material_count; ++i) {
      scene->display_materials[i] = (NUMTL *)(materials + i * 0x2c4);
    }
  }
  lists = (NUDISPLAYLIST *)((*buffer + 15) & ~15u);
  *buffer = ((*buffer + 15) & ~15u) + material_count * sizeof(*lists);
  memset(lists, 0, material_count * sizeof(*lists));
  first = (NUDISPLAYLISTITEM *)((*buffer + 15) & ~15u);
  *buffer = ((*buffer + 15) & ~15u) + material_count * sizeof(*first);
  memset(first, 0, material_count * sizeof(*first));
  for (i = 0; i < material_count; ++i) {
    scene->material_lists[i] = lists;
    lists->state = (struct nurndrlibstate_s *)((*buffer + 3) & ~3u);
    *buffer = ((*buffer + 3) & ~3u) + 0x24;
    lists->first = &first[i];
    NuDisplayListResetStateCache((nurndrlibstate_s *)lists->state);
    ++lists;
  }
  scene->local_state = NULL;
  for (i = 0; (u32)i < scene->material_count; ++i) {
    NUDISPLAYLISTITEM *item = scene->material_lists[i]->first;
    item->type = NUDLIST_NEXT;
    item->next = NULL;
    item->id = NUDLISTITEM_JUMP;
  }
  used_size = (((material_count + 7) / 8) / 16 + 1) * 16;
  scene->material_used[0] = (void *)((*buffer + 15) & ~15u);
  *buffer = ((*buffer + 15) & ~15u) + used_size;
  scene->material_used[1] = (void *)((*buffer + 15) & ~15u);
  *buffer = ((*buffer + 15) & ~15u) + used_size;
  scene->sort_count = sort_count;
  scene->sort_pris = (NUSORTPRI *)*buffer;
  *buffer += sort_count * sizeof(NUSORTPRI);
  memset(scene->sort_pris, 0, sort_count * sizeof(NUSORTPRI));
  for (i = 0; i < sort_count; ++i) {
    scene->sort_pris[i].display_scene = (struct nudisplay_list_s *)scene;
    scene->sort_pris[i].nmtls = 0;
    scene->sort_pris[i].mtl_first = 0;
  }
  ((void (*)(NUDISPLAY_LIST_VIEW *, u32 *, u32))Unk_006f1640)(scene, buffer,
                                                              end);
  ResetSceneBeforeFramePC(scene, 1);
}

struct UnkAnimSceneList;
// GLOBAL: LEGOBATMAN 0x029f4018
extern UnkAnimSceneList PCDisplaySceneList;
union MtlDlistPtr {
  NUDISPLAYLISTITEM *dlist_ptr;
  u32 addr;
};
struct DisplayListManagerView {
  i32 scene_count;
  void *scenes[256];
  NUDISPLAY_LIST_VIEW dynamic_scene; // 0x404
  u8 pad488[0x494 - 0x488];
  i32 new_material_count;      // 0x494
  NUMTL **new_materials;       // 0x498
  i32 deleted_material_count;  // 0x49c
  NUMTL **deleted_materials;   // 0x4a0
  u8 *material_used;           // 0x4a4
  u32 default_sort_flags;      // 0x4a8
  MtlDlistPtr material_buffer; // 0x4ac
  u8 *material_buffer_end;     // 0x4b0
  u8 *material_buffers_used;   // 0x4b4
  u8 pad4b8[0x510 - 0x4b8];
  i32 sort_count;       // 0x510
  NUSORTPRI *sort_list; // 0x514
};

// FUNCTION: LEGOBATMAN 0x0071fce0
void __fastcall DisplayInsertSortPC(NUSORTPRI *sort) {
  NUSORTPRI *previous = NULL;
  DisplayListManagerView *manager =
      (DisplayListManagerView *)(i32 *)&PCDisplaySceneList;
  NUSORTPRI *current = manager->sort_list;
  if (manager->sort_list == NULL) {
    manager->sort_list = sort;
    sort->sys_next = NULL;
  } else {
    while (current != NULL && current->sort_pri < sort->sort_pri) {
      previous = current;
      current = current->sys_next;
    }
    if (previous == NULL) {
      sort->sys_next = manager->sort_list;
      manager->sort_list = sort;
    } else {
      sort->sys_next = current;
      previous->sys_next = sort;
    }
  }
  ++manager->sort_count;
}

struct MtlView74 {
  char pad0[0x74];
  i16 texture_id;
};
struct MtlCursor {
  u8 *addr;
};
void NuDisplayListAddCmd87(void *state, i32);
void NuDisplayListAddCmd87b(void *state, i32);
void NuDisplayListAddMaterialState(void *state, u32 value);
void NuDisplayListAddCmd87c(void *state, void *);
void NuDisplayListAddCmd87d(void *state, void *);

static void *Nu3dIncludesItemGetNext(NUDISPLAYLISTITEM *item) {
  return item->next;
}

static void Nu3dIncludesItemInit(NUDISPLAYLISTITEM *item, u8 type, u8 op,
                                 void *next) {
  item->type = type;
  Nu3dIncludesItemSetNext((DlItem *)item, next);
  switch (op) {
  case NUDLISTITEM_CALL: {
    item->id = NUDLISTITEM_CALL;
  } break;
  case NUDLISTITEM_SKIP: {
    item->id = NUDLISTITEM_SKIP;
  } break;
  case NUDLISTITEM_JUMP: {
    item->id = NUDLISTITEM_JUMP;
  } break;
  case NUDLISTITEM_END: {
    item->id = NUDLISTITEM_END;
  } break;
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0071fd40
static void DisplayRemoveSortPC(NUSORTPRI *sort) {
  NUSORTPRI *previous = NULL;
  DisplayListManagerView *manager =
      (DisplayListManagerView *)(i32 *)&PCDisplaySceneList;
  NUSORTPRI *current = manager->sort_list;
  while (current != sort) {
    previous = current;
    current = current->sys_next;
  }
  if (previous == NULL) {
    manager->sort_list = current->sys_next;
  } else {
    previous->sys_next = current->sys_next;
  }
  --manager->sort_count;
}

// FUNCTION: LEGOBATMAN 0x0071fd80
NUDISPLAYLISTITEM *NuDisplayListCreateMtlDlist(NUDISPLAYLISTITEM *unused,
                                               MtlView74 *material,
                                               MtlCursor *cursor, u8 *end) {
  NUDISPLAYLISTITEM *items = (NUDISPLAYLISTITEM *)cursor->addr;
  MtlView74 *view = material;
  cursor->addr += 0x80;
  Nu3dIncludesItemInit(&items[0], 0x85, 1, items + g_unk009a7264 - 1);
  NuDisplayListAddCmd87(items + 1, view->texture_id);
  NuDisplayListAddCmd87b(items + 2, view->texture_id);
  NuDisplayListAddMaterialState(items + 3, (u32)material);
  NuDisplayListAddCmd87c(items + 4, material);
  NuDisplayListAddCmd87d(items + 5, material);
  items[6].next = items + g_unk009a7264 - 1;
  items[6].type = 0x8b;
  items[6].id = 1;
  Nu3dIncludesItemInit(&items[7], 0x84, NUDLISTITEM_END, NULL);
  return items;
}

// FUNCTION: LEGOBATMAN 0x0071fe20
extern "C" void NuDisplayListBeginCriticalSection() {
  NuThreadCriticalSectionBegin(g_unk029f45f4);
}

// FUNCTION: LEGOBATMAN 0x0071fe30
extern "C" void NuDisplayListEndCriticalSection() {
  NuThreadCriticalSectionEnd(g_unk029f45f4);
}

struct NUMTL_PS;
void AnimationDiagnosticNoOp(void);

// FUNCTION: LEGOBATMAN 0x0071fe40
void NuDisplayListCreateMtl(NUMTL *material) {
  NuThreadCriticalSectionBegin(g_unk029f45f4);
  if (PCDisplaySceneList.new_material_count == 0x80) {
    AnimationDiagnosticNoOp();
    return;
  }
  ((NUMTL **)PCDisplaySceneList
       .new_materials)[PCDisplaySceneList.new_material_count++] = material;
  NuThreadCriticalSectionEnd(g_unk029f45f4);
}

struct Unk71fe90Obj {
  char pad0[0x3c];
  i32 flag;
};

#define Unk006fceb0Ret() ((i32 (*)(void))AnimationDiagnosticNoOp)()

// FUNCTION: LEGOBATMAN 0x0071fe90
void NuDisplayListDestroyMtl(Unk71fe90Obj *obj) {
  u32 index;
  i32 found = -1;
  NuThreadCriticalSectionBegin(g_unk029f45f4);
  if (obj->flag == 0) {
    NuThreadCriticalSectionEnd(g_unk029f45f4);
    return;
  }
  for (index = 0; index < PCDisplaySceneList.dynamic_scene.material_count;
       ++index) {
    if (((Unk71fe90Obj **)PCDisplaySceneList.dynamic_scene
             .display_materials)[index] == obj) {
      found = (i32)index;
      break;
    }
  }
  if (found == -1) {
    NuThreadCriticalSectionEnd(g_unk029f45f4);
    return;
  }
  if (PCDisplaySceneList.deleted_material_count == 0x80) {
    AnimationDiagnosticNoOp();
    NuThreadCriticalSectionEnd(g_unk029f45f4);
    return;
  }
  PCDisplaySceneList
      .deleted_materials[PCDisplaySceneList.deleted_material_count] = obj;
  PCDisplaySceneList.deleted_material_count++;
  NuThreadCriticalSectionEnd(g_unk029f45f4);
}

struct DLNode71ff40 {
  u8 op;
  u8 b;
  u8 pad[2];
  void *arg;
  u8 pad2[8];
};

struct DLState71ff40 {
  void *cur;
  i32 val;
};

struct DLCtx71ff40 {
  char pad0[8];
  DLState71ff40 *st;
  char pad1[8];
  DLNode71ff40 *last;
};

struct DLMtl71ff40 {
  char pad[0x74];
  i16 id;
};

struct DLVertexGroupCursor;
// GLOBAL: LEGOBATMAN 0x029f3d18
extern DLVertexGroupCursor *NuDisplayListStreamCursor;

// FUNCTION: LEGOBATMAN 0x0071ff40
void FUN_0071ff40(DLCtx71ff40 *ctx, DLMtl71ff40 *mtl) {
  if (mtl == ctx->st->cur) {
    return;
  }
  *(char **)NuDisplayListStreamCursor =
      (char *)(((u32) * (char **)NuDisplayListStreamCursor + 15) & ~15);
  char **g = (char **)NuDisplayListStreamCursor;
  ctx->last->arg = *g;
  char *base;
  if (mtl->id > 0 && mtl->id != ctx->st->val) {
    base = *g;
    *g = base + 0x60;
    ((DLNode71ff40 *)base)->op = 0x87;
    ((DLNode71ff40 *)base)->arg = 0;
    ((DLNode71ff40 *)base)->b = 0;
    base += 0x10;
    ((DLNode71ff40 *)base)->op = 0x87;
    ((DLNode71ff40 *)base)->arg = 0;
    ((DLNode71ff40 *)base)->b = 0;
    i32 id = mtl->id;
    base += 0x10;
    ctx->st->val = id;
  } else {
    base = *g;
    *g = base + 0x40;
  }
  DLNode71ff40 *p = (DLNode71ff40 *)base;
  p->op = 0x80;
  p->arg = mtl;
  p->b = 3;
  p++;
  p->op = 0x87;
  p->arg = 0;
  p->b = 0;
  p++;
  p->op = 0x87;
  p->arg = 0;
  p->b = 0;
  p++;
  p->op = 0x8d;
  p->arg = 0;
  p->b = 1;
  ctx->last = p;
  ctx->st->cur = mtl;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00720000
extern "C" void
NuDisplayListRecalculateMaterialStartsPC(NuDisplayListData *scene) {
  i32 total = 0;
  i32 i;
  i32 j;
  for (i = 0; i < scene->sort_count; ++i) {
    total += scene->sort_pris[i].nmtls;
  }
  for (i = 0; i < scene->sort_count; ++i) {
    NUSORTPRI *sort = &scene->sort_pris[i];
    if (sort->nmtls != 0) {
      for (j = 0; j < total; ++j) {
        NUMTL *material = scene->display_materials[j];
        i32 key = material->sort_layer * 131072 + material->sort_priority;
        if (key == sort->sort_pri) {
          scene->sort_pris[i].mtl_first = (u16)j;
          break;
        }
      }
    }
  }
}
static i32 g_unk009a726c = 7;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007200b0
void FUN_007200b0(void) {
  DisplayListManagerView *manager =
      (DisplayListManagerView *)(i32 *)&PCDisplaySceneList;
  NUDISPLAY_LIST_VIEW *scene = &manager->dynamic_scene;
  i32 sort_index;
  i32 i;
  i32 queued;
  NUMTL *material;
  i32 key;
  if (manager->new_material_count == 0 &&
      manager->deleted_material_count == 0) {
    return;
  }
  for (queued = 0; queued < manager->deleted_material_count; ++queued) {
    material = manager->deleted_materials[queued];
    i32 index;
    NUDISPLAYLISTITEM *items;
    NUDISPLAYLIST *removed;
    if (material->display_list == NULL) {
      continue;
    }
    index = -1;
    for (i = 0; i < (i32)scene->material_count; ++i) {
      if (scene->display_materials[i] == material) {
        index = i;
        break;
      }
    }
    if (index == -1) {
      continue;
    }
    if (--manager->material_used[index] > 0) {
      continue;
    }
    key = material->sort_layer * 131072 + material->sort_priority;
    sort_index = -1;
    for (i = 0; i < scene->sort_count; ++i) {
      if (scene->sort_pris[i].sort_pri == key) {
        sort_index = i;
      }
    }
    items = material->display_list->mtl_item;
    if (scene->sort_pris[sort_index].items == items) {
      scene->sort_pris[sort_index].items =
          (NUDISPLAYLISTITEM *)Nu3dIncludesItemGetNext(&items[g_unk009a726c]);
      Nu3dIncludesItemInit(&items[g_unk009a726c], 0x84, NUDLISTITEM_END, NULL);
    } else {
      for (i = 0; i < scene->sort_pris[sort_index].nmtls; ++i) {
        i32 first_material = scene->sort_pris[sort_index].mtl_first;
        NUDISPLAYLISTITEM *previous =
            scene->display_materials[first_material + i]
                ->display_list->mtl_item;
        if (Nu3dIncludesItemGetNext(&previous[g_unk009a726c]) == items) {
          Nu3dIncludesItemSetNext(
              (DlItem *)&previous[g_unk009a726c],
              Nu3dIncludesItemGetNext(&items[g_unk009a726c]));
          Nu3dIncludesItemInit(&items[g_unk009a726c], 0x84, NUDLISTITEM_END,
                               NULL);
          break;
        }
      }
    }
    for (i = 0; i < (i32)scene->material_count; ++i) {
      if (manager->material_buffers_used[i] != 0 &&
          items == &manager->material_buffer.dlist_ptr[i * 8]) {
        manager->material_buffers_used[i] = 0;
        break;
      }
    }
    if (--scene->sort_pris[sort_index].nmtls == 0) {
      DisplayRemoveSortPC(&scene->sort_pris[sort_index]);
      for (i = sort_index; i < scene->sort_count - 1; ++i) {
        scene->sort_pris[i] = scene->sort_pris[i + 1];
      }
      --scene->sort_count;
    }
    removed = scene->material_lists[index];
    for (i = index; i < (i32)scene->material_count - 1; ++i) {
      scene->display_materials[i] = scene->display_materials[i + 1];
      scene->material_lists[i] = scene->material_lists[i + 1];
      manager->material_used[i] = manager->material_used[i + 1];
    }
    scene->material_lists[scene->material_count - 1] = removed;
    manager->material_used[scene->material_count - 1] = 0;
    for (i = 0; i < (i32)scene->material_count; ++i) {
      if (manager->material_used[i] != 0) {
        scene->display_materials[i]->display_list->material_id = i;
      }
    }
    NuDisplayListRecalculateMaterialStartsPC((NuDisplayListData *)scene);
    material->display_list = NULL;
  }
  manager->deleted_material_count = 0;
  for (queued = 0; queued < manager->new_material_count; ++queued) {
    material = manager->new_materials[queued];
    NUDISPLAYLIST *unused;
    NUDISPLAYLISTITEM *items;
    MtlDlistPtr cursor;
    i32 index;
    i32 insert;
    i32 stream_index;
    index = -1;
    for (i = 0; i < (i32)scene->material_count; ++i) {
      if (scene->display_materials[i] == material) {
        index = i;
        break;
      }
    }
    if (index != -1) {
      ++manager->material_used[index];
      continue;
    }
    for (i = 0; i < (i32)scene->material_count; ++i) {
      if (manager->material_used[i] == 0) {
        index = i;
        break;
      }
    }
    if (index == -1) {
      NuErrorUnk006fceb0();
      continue;
    }
    stream_index = -1;
    for (i = 0; i < (i32)scene->material_count; ++i) {
      if (manager->material_buffers_used[i] == 0) {
        manager->material_buffers_used[i] = 1;
        stream_index = i;
        break;
      }
    }
    key = material->sort_layer * 131072 + material->sort_priority;
    sort_index = -1;
    for (i = 0; i < scene->sort_count; ++i) {
      if (scene->sort_pris[i].sort_pri == key) {
        sort_index = i;
      }
    }
    insert = -1;
    for (i = 0; i < (i32)scene->material_count; ++i) {
      if (manager->material_used[i] != 0) {
        i32 other_key = scene->display_materials[i]->sort_layer * 131072 +
                        scene->display_materials[i]->sort_priority;
        if (key <= other_key) {
          insert = i;
          break;
        }
      }
    }
    if (insert == -1) {
      insert = index;
    }
    unused = scene->material_lists[scene->material_count - 1];
    for (i = (i32)scene->material_count - 2; i >= insert; --i) {
      scene->display_materials[i + 1] = scene->display_materials[i];
      scene->material_lists[i + 1] = scene->material_lists[i];
      manager->material_used[i + 1] = manager->material_used[i];
    }
    scene->material_lists[insert] = unused;
    manager->material_used[insert] = 0;
    for (i = 0; i < (i32)scene->material_count; ++i) {
      if (manager->material_used[i] != 0) {
        scene->display_materials[i]->display_list->material_id = i;
      }
    }
    manager->material_used[insert] = 1;
    material->display_list = scene->material_lists[insert];
    items = material->display_list->mtl_item;
    cursor = manager->material_buffer;
    cursor.dlist_ptr += stream_index * 8;
    items = NuDisplayListCreateMtlDlist(items, (MtlView74 *)material,
                                        (MtlCursor *)&cursor,
                                        manager->material_buffer_end);
    scene->display_materials[insert] = material;
    material->display_list->mtl_item = items;
    material->display_list->dynamic_geometry = items + g_unk009a7268;
    material->display_list->scene =
        (struct nudisplay_list_s *)&manager->dynamic_scene;
    material->display_list->material_id = insert;
    if (sort_index != -1) {
      if (insert == 0 ||
          scene->display_materials[insert - 1]->sort_layer * 131072 +
                  scene->display_materials[insert - 1]->sort_priority !=
              key) {
        Nu3dIncludesItemInit(&items[g_unk009a726c], NUDLIST_NEXT,
                             NUDLISTITEM_JUMP,
                             scene->sort_pris[sort_index].items);
        scene->sort_pris[sort_index].items = items;
      } else {
        NUDISPLAYLISTITEM *anchor =
            scene->display_materials[insert - 1]->display_list->mtl_item;
        Nu3dIncludesItemInit(&items[g_unk009a726c], NUDLIST_NEXT,
                             NUDLISTITEM_JUMP,
                             Nu3dIncludesItemGetNext(&anchor[g_unk009a726c]));
        Nu3dIncludesItemSetNext((DlItem *)&anchor[g_unk009a726c], items);
      }
    } else {
      if (scene->sort_count >= 0x80) {
        NuErrorUnk006fceb0();
      }
      sort_index = scene->sort_count;
      scene->sort_pris[sort_index].sort_pri = key;
      scene->sort_pris[sort_index].items = items;
      scene->sort_pris[sort_index].sort_flags = manager->default_sort_flags;
      scene->sort_pris[sort_index].nmtls = 0;
      DisplayInsertSortPC(&scene->sort_pris[sort_index]);
      ++scene->sort_count;
    }
    ++scene->sort_pris[sort_index].nmtls;
    NuDisplayListRecalculateMaterialStartsPC((NuDisplayListData *)scene);
  }
  manager->new_material_count = 0;
}

extern "C" f32 NuFsqrt(f32 f);

struct Unk720790Entry {
  char pad0[8];
  i32 count;
};
struct DrawBucket007330f0;
extern DrawBucket007330f0 *g_unk029f4594[];

// FUNCTION: LEGOBATMAN 0x00720790
bool IsUnk720790Positive(i32 index) {
  return ((Unk720790Entry **)g_unk029f4594)[index]->count > 0;
}

// FUNCTION: LEGOBATMAN 0x007207b0
void Unk_007207b0(void) {}

// FUNCTION: LEGOBATMAN 0x007207c0
void Unk_007207c0(void) {}

extern i32 numtl_renderplane;
extern int g_unk029f45f8;

struct Unk720810Node {
  i32 key;
  char pad4[0x20];
};
struct Unk720810Obj {
  char pad0[0x12c];
  u32 f12c;
};
struct Unk720810Tail {
  char pad0[0xc];
  u8 *next;
};
struct Unk720810Scene {
  char pad0[0x10];
  i32 f10;
  char pad14[0x60 - 0x14];
  i32 node_count;
  Unk720810Node *nodes;
  i32 f68;
  char pad6c[0x74 - 0x6c];
  u32 f74;
  Unk720810Obj *f78;
  char pad7c[0x8c - 0x7c];
  Unk720810Tail *f8c;
};

// FUNCTION: LEGOBATMAN 0x007207d0
void FUN_007207d0(NUDISPLAY_LIST_VIEW *sc, u32 *p) {
  Unk720810Scene *scene = (Unk720810Scene *)sc;
  Unk720810Obj *o = scene->f78;
  i32 size = (scene->f10 + 7) / 8;

  o->f12c = (*p + 0x7f) & ~0x7f;
  *p = ((*p + 0x7f) & ~0x7f) + size;
}

// FUNCTION: LEGOBATMAN 0x00720810
void FUN_00720810(NUDISPLAY_LIST_VIEW *sc, u32 *p) {
  Unk720810Scene *scene = (Unk720810Scene *)sc;
  Unk720810Obj *o;
  i32 t;
  NuThreadCriticalSectionBegin(g_unk029f45f4);
  i32 n = (*(i32 *)&PCDisplaySceneList);
  if (n >= 0x100)
    n = Unk006fceb0Ret();
  PCDisplaySceneList.scenes[n] = (NUDISPLAY_LIST_VIEW *)scene;
  *(volatile i32 *)(i32 *)&PCDisplaySceneList += 1;
  ResetSceneBeforeFramePC((NUDISPLAY_LIST_VIEW *)scene, 1);
  for (i32 i = 0; i < scene->node_count; i++) {
    if (numtl_renderplane != 0)
      scene->nodes[i].key += numtl_renderplane << 17;
    DisplayInsertSortPC((NUSORTPRI *)&scene->nodes[i]);
  }
  if (scene->f8c) {
    scene->f8c->next = (*(u8 **)&g_unk029f45f8);
    (*(u8 **)&g_unk029f45f8) = (u8 *)scene->f8c;
  }
  t = (scene->f10 + 7) / 8;
  scene->f74 &= 0xffffdfef;
  o = scene->f78;
  scene->f68 = 0;
  o->f12c = (*p + 0x7f) & 0xffffff80;
  *p = t + ((*p + 0x7f) & 0xffffff80);
  NuDisplaySceneAddPS((NuDisplayScene *)scene);
  NuThreadCriticalSectionEnd(g_unk029f45f4);
}

void Unk_006f1b50(void *scene);
// Empty varargs diagnostic hook (0x006fced0): VC8 sees that it clobbers
// nothing.
struct Unk720900Link {
  char pad0[0xc];
  Unk720900Link *next;
};
struct Unk720900Scene {
  i32 f0;
  char pad4[0x5c];
  i32 node_count;
  u8 *nodes;
  char pad68[0x8c - 0x68];
  Unk720900Link *f8c;
};

struct Unk720900Views {
  i32 count;
  NUDISPLAY_LIST_VIEW *views[0x100];
};

// FUNCTION: LEGOBATMAN 0x00720900
void FUN_00720900(NUDISPLAY_LIST_VIEW *sc) {
  Unk720900Scene *scene = (Unk720900Scene *)sc;
  i32 removed = 0;
  if (sc != NULL) {
    NuThreadCriticalSectionBegin(g_unk029f45f4);
    Unk_006f1b50(sc);
    Unk720900Views *list = (Unk720900Views *)(i32 *)&PCDisplaySceneList;
    i32 found = 0;
    i32 i;
    for (i = 0; i < list->count; i++) {
      if (list->views[i] == sc) {
        found = 1;
        NuDebugUnk006fced0(scene->f0);
        break;
      }
    }
    if (!found) {
      AnimationDiagnosticNoOp();
      for (;;) {
      }
    }
    for (i = 0; i < scene->node_count; i++) {
      NUDISPLAYSORTNODE *target =
          (NUDISPLAYSORTNODE *)&((char (*)[0x24])scene->nodes)[i];
      NUDISPLAYSORTNODE *prev = NULL;
      NUDISPLAYSORTNODE *cur = PCDisplaySceneList.sort_list;
      while (cur != target) {
        prev = cur;
        cur = cur->next;
      }
      if (prev == NULL)
        PCDisplaySceneList.sort_list = cur->next;
      else
        prev->next = cur->next;
      PCDisplaySceneList.sort_count -= 1;
    }
    Unk720900Link *l = scene->f8c;
    if (l != NULL) {
      Unk720900Link *q = (Unk720900Link *)(*(u8 **)&g_unk029f45f8);
      if (q == l) {
        (*(u8 **)&g_unk029f45f8) = (u8 *)l->next;
      } else {
        if (q->next != l) {
          do {
            q = q->next;
          } while (q->next != l);
        }
        q->next = q->next->next;
      }
    }
    // The count and the views are one object in the original: storing a view
    // may change the count.
    for (i32 j = 0; j < list->count; j++) {
      list->views[j - removed] = list->views[j];
      if (list->views[j] == sc)
        removed++;
    }
    if (removed != 0)
      list->count -= 1;
    NuThreadCriticalSectionEnd(g_unk029f45f4);
  }
}

// Here and not in the header: one more symbol there changes other units.
static __inline void NuPrim2DAddCLRInline(u32 c) {
  if (g_unk029dcc13)
    (*g_unk029dcd34)->colour = ((c >> 16) & 0xff) + ((c & 0xff) << 16) +
                               (c & 0xff000000) + (c & 0xff00);
  else
    (*g_unk029dcd34)->colour = ((c >> 1) & 0x7f00) + ((c & 0xfe) << 15) +
                               ((c >> 17) & 0x7f) + (c & 0xff000000);
}

#define NU_FABS_STORE(destination, source)                                     \
  do {                                                                         \
    union {                                                                    \
      f32 value;                                                               \
      u32 bits;                                                                \
    } storage;                                                                 \
    u32 bits;                                                                  \
    storage.value = (source);                                                  \
    bits = storage.bits;                                                       \
    bits &= 0x7fffffff;                                                        \
    storage.bits = bits;                                                       \
    (destination) = storage.value;                                             \
  } while (0)

#include "numath/numtx.h"
#include "numath/nuvec4.h"

struct Unk720f40Disp {
  char pad0[0x40];
  NUMTX mtx;
  f32 min_x, min_y, min_z;
  f32 padsix;
  f32 max_x, max_y, max_z;
  char pad9c[0xc0 - 0x9c];
  i32 ix;
  NUMTX *override;
};

struct Unk720f40Inst {
  char pad0[0x40];
  struct {
    char pad0[0x48];
    NUMTX *m;
  } *mtx;
};

struct Unk720f40List {
  char pad0[0x44];
  NUVEC4 *clip;
  char pad48[0x74 - 0x48];
  u32 render_flags;
};

struct Unk720f40Scene {
  char pad0[0x110];
  Unk720f40List *list;
};

struct Unk720f40Special {
  Unk720f40Scene *scene;
  Unk720f40Inst *inst;
  Unk720f40Disp *disp;
};

void NuVecMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m);
void FUN_006f1bc0(Unk720f40Special *special, NUMTX *m);

static __declspec(noinline) void Unk720f40Abs(NUVEC4 *destination,
                                              NUVEC4 *source) {
  NU_FABS_STORE(destination->x, source->x);
  NU_FABS_STORE(destination->y, source->y);
  NU_FABS_STORE(destination->z, source->z);
  NU_FABS_STORE(destination->w, source->w);
}

void NuVecMin(nuvec_s *dst, nuvec_s *a, nuvec_s *b);
void NuVecMax(nuvec_s *dst, nuvec_s *a, nuvec_s *b);

// from saga nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00720a30
void xxxNuDisplayListUpdateSpecial(Unk720f40Special *special) {
  Unk720f40List *scene = special->scene->list;
  Unk720f40Disp *display = special->disp;
  NUMTX *src;
  if (special->inst) {
    src = special->inst->mtx->m;
    if (src == 0)
      src = (NUMTX *)special->inst->mtx;
  } else if (display) {
    src = display->override;
    if (src == (NUMTX *)-1 || src == 0)
      src = &display->mtx;
  } else {
    src = 0;
  }
  NUMTX matrix = *src;
  NUVEC4 corners[8];
  NUVEC4 maximum;
  NUVEC4 minimum;

  corners[0].x = display->min_x;
  corners[0].y = display->min_y;
  corners[0].z = display->min_z;
  corners[1].x = display->max_x;
  corners[1].y = display->max_y;
  corners[1].z = display->max_z;
  corners[2].x = display->min_x;
  corners[2].y = display->min_y;
  corners[2].z = display->max_z;
  corners[3].x = display->max_x;
  corners[3].y = display->max_y;
  corners[3].z = display->min_z;
  corners[4].x = display->min_x;
  corners[4].y = display->max_y;
  corners[4].z = display->min_z;
  corners[5].x = display->min_x;
  corners[5].y = display->max_y;
  corners[5].z = display->max_z;
  corners[6].x = display->max_x;
  corners[6].y = display->min_y;
  corners[6].z = display->min_z;
  corners[7].x = display->max_x;
  corners[7].y = display->min_y;
  corners[7].z = display->max_z;
  NuVecMtxTransform((nuvec_s *)&corners[0], (nuvec_s *)&corners[0], &matrix);
  NuVecMtxTransform((nuvec_s *)&corners[1], (nuvec_s *)&corners[1], &matrix);
  NuVecMtxTransform((nuvec_s *)&corners[2], (nuvec_s *)&corners[2], &matrix);
  NuVecMtxTransform((nuvec_s *)&corners[3], (nuvec_s *)&corners[3], &matrix);
  NuVecMtxTransform((nuvec_s *)&corners[4], (nuvec_s *)&corners[4], &matrix);
  NuVecMtxTransform((nuvec_s *)&corners[5], (nuvec_s *)&corners[5], &matrix);
  NuVecMtxTransform((nuvec_s *)&corners[6], (nuvec_s *)&corners[6], &matrix);
  NuVecMtxTransform((nuvec_s *)&corners[7], (nuvec_s *)&corners[7], &matrix);
  NuVecMin((nuvec_s *)&minimum, (nuvec_s *)&corners[0], (nuvec_s *)&corners[1]);
  NuVecMin((nuvec_s *)&minimum, (nuvec_s *)&minimum, (nuvec_s *)&corners[2]);
  NuVecMin((nuvec_s *)&minimum, (nuvec_s *)&minimum, (nuvec_s *)&corners[3]);
  NuVecMin((nuvec_s *)&minimum, (nuvec_s *)&minimum, (nuvec_s *)&corners[4]);
  NuVecMin((nuvec_s *)&minimum, (nuvec_s *)&minimum, (nuvec_s *)&corners[5]);
  NuVecMin((nuvec_s *)&minimum, (nuvec_s *)&minimum, (nuvec_s *)&corners[6]);
  NuVecMin((nuvec_s *)&minimum, (nuvec_s *)&minimum, (nuvec_s *)&corners[7]);
  NuVecMax((nuvec_s *)&maximum, (nuvec_s *)&corners[0], (nuvec_s *)&corners[1]);
  NuVecMax((nuvec_s *)&maximum, (nuvec_s *)&maximum, (nuvec_s *)&corners[2]);
  NuVecMax((nuvec_s *)&maximum, (nuvec_s *)&maximum, (nuvec_s *)&corners[3]);
  NuVecMax((nuvec_s *)&maximum, (nuvec_s *)&maximum, (nuvec_s *)&corners[4]);
  NuVecMax((nuvec_s *)&maximum, (nuvec_s *)&maximum, (nuvec_s *)&corners[5]);
  NuVecMax((nuvec_s *)&maximum, (nuvec_s *)&maximum, (nuvec_s *)&corners[6]);
  NuVecMax((nuvec_s *)&maximum, (nuvec_s *)&maximum, (nuvec_s *)&corners[7]);
  if ((scene->render_flags & 0x4000) != 0) {
    NUVEC4 center;
    __declspec(align(16)) NUVEC4 extent;
    center.x = minimum.x + maximum.x;
    center.y = minimum.y + maximum.y;
    center.z = minimum.z + maximum.z;
    center.x *= 0.5f;
    center.y *= 0.5f;
    center.z *= 0.5f;
    extent.x = maximum.x - minimum.x;
    extent.y = maximum.y - minimum.y;
    extent.z = maximum.z - minimum.z;
    extent.x *= 0.5f;
    extent.y *= 0.5f;
    extent.z *= 0.5f;
    center.w = NuFsqrt(extent.y + extent.x + extent.z);
    scene->clip[display->ix * 2] = center;
    scene->clip[display->ix * 2 + 1] = extent;
  } else {
    scene->clip[display->ix * 2] = minimum;
    scene->clip[display->ix * 2 + 1] = maximum;
  }
  FUN_006f1bc0(special, &matrix);
}

struct nuhspecial_s;
// FUNCTION: LEGOBATMAN 0x00720f40
void NuDisplayListUpdateSpecial(nuhspecial_s *special_) {
  Unk720f40Special *special = (Unk720f40Special *)special_;
  Unk720f40Disp *display = special->disp;
  Unk720f40List *display_scene = special->scene->list;
  NUMTX *src;
  if (special->inst) {
    src = special->inst->mtx->m;
    if (src == 0)
      src = (NUMTX *)special->inst->mtx;
  } else if (display) {
    src = display->override;
    if (src == (NUMTX *)-1 || src == 0)
      src = &display->mtx;
  } else {
    src = 0;
  }
  NUMTX draw_matrix = *src;
  NUVEC4 extent;
  __declspec(align(16)) NUVEC4 center;
  NUMTX absolute;

  extent.x = display->max_x - display->min_x;
  extent.y = display->max_y - display->min_y;
  extent.z = display->max_z - display->min_z;
  extent.x *= 0.5;
  extent.y *= 0.5;
  extent.z *= 0.5;
  center.x = display->max_x + display->min_x;
  center.y = display->max_y + display->min_y;
  center.z = display->max_z + display->min_z;
  center.x *= 0.5;
  center.y *= 0.5;
  center.z *= 0.5;

  NU_FABS_STORE(absolute.m00, draw_matrix.m00);
  NU_FABS_STORE(absolute.m01, draw_matrix.m01);
  NU_FABS_STORE(absolute.m02, draw_matrix.m02);
  Unk720f40Abs((NUVEC4 *)&absolute.m10, (NUVEC4 *)&draw_matrix.m10);
  Unk720f40Abs((NUVEC4 *)&absolute.m20, (NUVEC4 *)&draw_matrix.m20);
  f32 extent_x = absolute.m00 * extent.x + absolute.m10 * extent.y +
                 absolute.m20 * extent.z;
  f32 extent_y = absolute.m01 * extent.x + absolute.m11 * extent.y +
                 absolute.m21 * extent.z;
  extent.z = absolute.m02 * extent.x + absolute.m12 * extent.y +
             absolute.m22 * extent.z;
  extent.x = extent_x;
  extent.y = extent_y;
  NuVecMtxTransform((nuvec_s *)&center, (nuvec_s *)&center, &draw_matrix);
  center.w = NuFsqrt(extent.x + extent.y + extent.z);
  if ((display_scene->render_flags & 0x4000) != 0) {
    display_scene->clip[display->ix * 2] = center;
    display_scene->clip[display->ix * 2 + 1] = extent;
  } else {
    NUVEC4 maximum;
    maximum.x = center.x + extent.x;
    maximum.y = center.y + extent.y;
    maximum.z = center.z + extent.z;
    extent.x = center.x - extent.x;
    extent.y = center.y - extent.y;
    extent.z = center.z - extent.z;
    display_scene->clip[display->ix * 2] = extent;
    display_scene->clip[display->ix * 2 + 1] = maximum;
  }
  FUN_006f1bc0(special, &draw_matrix);
}

// Display scene as the clip walkers see it (saga NUDISPLAY_LIST).
struct ClipObjects7338b0 {
  i32 material_count;
  i32 *material_ids;
  i32 pad8;
};
struct ClipScene7338b0 {
  u32 pad0[3];
  f32 *fade_ranges;                // 0x0c
  i32 clip_count;                  // 0x10
  ClipObjects7338b0 *clip_objects; // 0x14
  u32 pad18[4];
  f32 *fade_levels;     // 0x28
  f32 *far_clip_ranges; // 0x2c
  u8 *clip_used[2];     // 0x30
  u32 pad38[3];
  NUVEC4 *clip_bounds;  // 0x44
  i8 *visibility_flags; // 0x48
  u32 pad4c[3];
  u8 *material_used[2]; // 0x58
  u32 pad60[2];
  f32 *alpha_values; // 0x68
  u32 pad6c[2];
  u32 render_flags; // 0x74
  struct {
    u8 pad[0x12c];
    u8 *bits12c;
  } *p78; // 0x78
};
struct ClipVisibility7338b0 {
  u32 pad0[6];
  void *portal_marker; // 0x18
  u8 *portal_bits;     // 0x1c
  u32 pad20;
  u8 *instance_tree_bits; // 0x24
};
f32 DisplaySceneDistanceFadePC(f32 distance, f32 start, f32 end);
void FUN_0072bd40(Unk0072bd40Obj *obj);
static __forceinline f32 LenSq7338b0(const NUVEC4 &v) {
  return v.x * v.x + v.y * v.y + v.z * v.z;
}

#define SetBit7338b0(bits, n)                                                  \
  {                                                                            \
    u8 *bits_v = (bits);                                                       \
    u32 n_v = (n);                                                             \
    u32 byte = n_v >> 3;                                                       \
    u8 *p = bits_v + byte;                                                     \
    *p |= (u8)(1 << (n_v - byte * 8));                                         \
  }

static __forceinline void VecSub7338b0(NUVEC4 &out, const NUVEC4 &a,
                                       const NUVEC4 &b) {
  out.x = a.x - b.x;
  out.y = a.y - b.y;
  out.z = a.z - b.z;
}

// Stand-in register convention: `scene` in esi.
// from saga-pc nu2api/nu3d_includes.cpp (DisplayClipFallbackPC)
// FUNCTION: LEGOBATMAN 0x007338b0
static void FUN_007338b0(ClipScene7338b0 *scene,
                         ClipVisibility7338b0 *visibility) {
  i32 instance_index = 0;
  i32 fade_mask = 0;
  i32 clip_index;
  scene->alpha_values = NULL;
  if (scene->fade_ranges != NULL) {
    *(u32 *)(u32 **)NuDisplayListStreamCursor =
        (*(u32 *)(u32 **)NuDisplayListStreamCursor + 15) & ~15u;
    f32 **cursor = (f32 **)(u32 **)NuDisplayListStreamCursor;
    scene->alpha_values = (f32 *)(((u32)*cursor + 3) & ~3u);
    *cursor = (f32 *)(((u32)*cursor + 3) & ~3u);
    *cursor += scene->clip_count;
    fade_mask = 0x40;
  }
  memset(scene->p78->bits12c, 0, (scene->clip_count + 7) / 8);
  for (clip_index = 0; clip_index < scene->clip_count;
       ++instance_index, ++clip_index) {
    i32 visible = 1;
    i32 flags;
    if (visibility != NULL && visibility->instance_tree_bits != NULL) {
      visible = (visibility->instance_tree_bits[instance_index >> 3] >>
                 (instance_index % 8)) &
                1;
    }
    flags = scene->visibility_flags[instance_index];
    if (visibility->portal_marker != NULL && g_unk009a7214 != 0) {
      if ((flags & 8) != 0) {
        visible = 1;
      } else {
        visible = (visibility->portal_bits[instance_index >> 3] >>
                   (instance_index & 7)) &
                  1;
      }
    }
    if (visible == 1 && (flags & 1) != 0) {
      __declspec(align(16)) NUVEC4 delta;
      VecSub7338b0(delta, *(NUVEC4 *)(NUVEC *)&global_camera.mtx.m30,
                   scene->clip_bounds[instance_index * 2]);
      f32 distance = LenSq7338b0(delta);
      if (scene->fade_levels[clip_index] != 0.0f) {
        while (distance < scene->fade_levels[clip_index]) {
          ++clip_index;
        }
      }
      SetBit7338b0(scene->p78->bits12c, clip_index);
      f32 far_clip = scene->far_clip_ranges[clip_index];
      if ((flags & fade_mask) != 0 &&
          scene->fade_ranges[instance_index * 2 + 1] >
              scene->fade_ranges[instance_index * 2]) {
        far_clip = scene->fade_ranges[instance_index * 2 + 1];
      }
      i32 result = NuCameraClipTestExtentsAxisAligned(
          (nuvec_s *)(&scene->clip_bounds[instance_index * 2]),
          (nuvec_s *)(&scene->clip_bounds[instance_index * 2 + 1]), far_clip);
      if (result != 0) {
        if (scene->alpha_values != NULL) {
          scene->alpha_values[clip_index] = 1.0f;
          if ((flags & fade_mask) != 0) {
            scene->alpha_values[clip_index] = DisplaySceneDistanceFadePC(
                distance, scene->fade_ranges[instance_index * 2],
                scene->fade_ranges[instance_index * 2 + 1]);
          }
        }
        for (i32 material = 0;
             material < scene->clip_objects[clip_index].material_count;
             ++material) {
          u32 index =
              (u32)scene->clip_objects[clip_index].material_ids[material];
          scene->material_used[(scene->render_flags >> 15) & 1][index >> 3] |=
              (u8)(1u << (index & 7));
        }
        scene->clip_used[(scene->render_flags >> 15) & 1][clip_index >> 2] |=
            (u8)(result << ((clip_index & 3) * 2));
      }
    } else {
      SetBit7338b0(scene->p78->bits12c, clip_index);
    }
    while (scene->fade_levels[clip_index] != 0.0f) {
      ++clip_index;
    }
  }
  FUN_0072bd40((Unk0072bd40Obj *)scene);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00721270
f32 DisplaySceneDistanceFadePC(f32 distance, f32 start, f32 end) {
  f32 alpha;
  if (end > start) {
    alpha = 1.0f;
    if (distance > start * start) {
      alpha = (end - NuFsqrt(distance)) / (end - start);
      if (alpha < 0.0f) {
        alpha = 0.0f;
      }
    }
  } else {
    alpha = 0.0f;
    if (distance > end * end) {
      alpha = (NuFsqrt(distance) - end) / (start - end);
      if (alpha > 1.0f) {
        alpha = 1.0f;
      }
    }
  }
  return alpha;
}

extern i32 g_unk029f4530;
void FUN_006eb8a0(void);

struct Unk7216d0Node {
  char pad0[8];
  Unk7216d0Node *next;
  char padc[8];
  u32 flags;
};
struct Unk7216d0Scene {
  char pad0[0x78];
  struct Unk7216d0Sub *sub;
};
struct Unk7216d0Sub {
  char pad0[0x44];
  i32 f44;
};

struct Unk007213d0Entry {
  char pad0[8];
  u32 *idx;
};

struct Unk007213d0 {
  char pad0[8];
  char *verts;
  i32 padc;
  i32 count;
  Unk007213d0Entry *entries;
  u16 *counts;
  char pad1c[0x14];
  u8 *tab[2];
  char pad38[0x30];
  f32 *vals;
  char pad6c[8];
  u32 flags;
};

void NuSetInnerClamped(struct Unk006f1c80Obj *obj, i32, f32 v);

// FUNCTION: LEGOBATMAN 0x00721340
void FUN_00721340(NUDISPLAY_LIST_VIEW *scene) {
  i32 i;
  for (i = 0; i < (i32)scene->clip_count; ++i) {
    if (scene->fade_levels[i] != 0.0f) {
      scene->fade_levels[i] = 99999.0f;
    }
  }
}

struct Unk007213b0Data {
  char pad0[0x12c];
  u8 *bits;
};
struct Unk007213b0Obj {
  char pad0[0x10];
  i32 count;
  char pad14[0x64];
  Unk007213b0Data *data; // 0x78
};

// FUNCTION: LEGOBATMAN 0x00721380
void __fastcall FUN_00721380(Unk007213b0Obj *o) {
  memset(o->data->bits, 0, (o->count + 7) / 8);
}

// FUNCTION: LEGOBATMAN 0x007213b0
void __fastcall FUN_007213b0(u32 i, Unk007213b0Obj *o) {
  u32 byte = i >> 3;
  o->data->bits[byte] |= 1 << (i - byte * 8);
}

// FUNCTION: LEGOBATMAN 0x007213d0
static void FUN_007213d0(Unk007213d0 *self) {
  if (self->vals == NULL) {
    return;
  }
  u8 *p = self->tab[(self->flags >> 15) & 1];
  u16 *cnt = self->counts;
  i32 groups = (self->count + 15) / 16;
  i32 i = 0;
  for (i32 g = 0; g < groups; g++) {
    if (((i32 *)p)[g] == 0) {
      i += 16;
      continue;
    }
    for (i32 k = 0; k < 4; k++) {
      u8 b = p[g * 4 + k];
      for (i32 sh = 0; sh < 8; sh += 2) {
        u32 *idx = self->entries[i].idx;
        f32 v = self->vals[i];
        if ((b >> sh) & 3) {
          for (i32 s = 0; s < cnt[i]; s++) {
            char *q = self->verts + idx[s] * 16;
            NuSetInnerClamped((struct Unk006f1c80Obj *)(q - 0x10), (i32)q, v);
          }
        }
        i++;
        if (i >= self->count) {
          return;
        }
      }
    }
  }
}

extern u32 g_unk029f557c;

// FUNCTION: LEGOBATMAN 0x00721520
static void FUN_00721520(Unk007213d0 *scene) {
  NuStreamProcessManager::WaitForJobs(g_unk029f557c);
  u32 *current = (u32 *)scene->tab[(scene->flags >> 15) & 1];
  u32 *other = (u32 *)scene->tab[~(scene->flags >> 15) & 1];
  u16 *counts = scene->counts;
  i32 object = 0;
  i32 word;
  i32 byte_index;
  i32 shift;
  i32 index;
  i32 words = (scene->count + 15) / 16;
  u8 bits;
  u32 code;
  i32 *indices;
  NUDISPLAYLISTITEM *item;

  for (word = 0; word < words; word++) {
    if (current[word] == other[word]) {
      object += 16;
      continue;
    }
    for (byte_index = 0; byte_index < 4; byte_index++) {
      bits = ((u8 *)&current[word])[byte_index];
      for (shift = 0; shift < 8; shift += 2) {
        indices = (i32 *)scene->entries[object].idx;
        code = (bits >> shift) & 3;
        if (code == 0) {
          for (index = 0; index < counts[object]; index++) {
            item = &((NUDISPLAYLISTITEM *)scene->verts)[indices[index]];
            item->id = 0;
            item[-1].id = 0;
          }
        } else if (code == 1) {
          for (index = 0; index < counts[object]; index++) {
            item = &((NUDISPLAYLISTITEM *)scene->verts)[indices[index]];
            item->id = 3;
            item[-1].id = 3;
          }
        } else {
          for (index = 0; index < counts[object]; index++) {
            item = &((NUDISPLAYLISTITEM *)scene->verts)[indices[index]];
            item->id = 3;
            item[-1].id = 3;
          }
        }
        if (++object >= scene->count) {
          return;
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x007216d0
void FUN_007216d0(void) {
  Unk7216d0Node *sort;
  i32 i;
  NuThreadCriticalSectionBegin(g_unk029f45f4);
  PCDisplaySceneList.dynamic_scene.render_flags =
      (PCDisplaySceneList.dynamic_scene.render_flags & ~0x8000u) |
      (~PCDisplaySceneList.dynamic_scene.render_flags & 0x8000u);
  ResetSceneBeforeFramePC(&PCDisplaySceneList.dynamic_scene, 0);
  if (nuapi.unkb4 == 0) {
    i = 0;
    if ((*(i32 *)&PCDisplaySceneList) > 0) {
      NUDISPLAY_LIST_VIEW **scenes = PCDisplaySceneList.scenes;
      do {
        NUDISPLAY_LIST_VIEW *scene = *scenes;
        scene->render_flags =
            (scene->render_flags & ~0x8000u) | (~scene->render_flags & 0x8000u);
        ResetSceneBeforeFramePC(scene, 0);
        if (((Unk7216d0Scene *)scene)->sub != NULL) {
          ((Unk7216d0Scene *)scene)->sub->f44 = 0;
        }
        ++i;
        ++scenes;
      } while (i < (*(i32 *)&PCDisplaySceneList));
    }
    for (sort = (Unk7216d0Node *)PCDisplaySceneList.sort_list; sort != NULL;
         sort = sort->next) {
      sort->flags &= ~2u;
    }
  }
  g_unk029f4530 = 0;
  FUN_006eb8a0();
  NuThreadCriticalSectionEnd(g_unk029f45f4);
}

// name is a pairing hint (saga-pc-guess): verify
// FUNCTION: LEGOBATMAN 0x007217a0
void NuDisplayListFlagScenes(void) {
  i32 i;
  NuThreadCriticalSectionBegin(g_unk029f45f4);
  i = 0;
  if ((*(i32 *)&PCDisplaySceneList) > 0) {
    NUDISPLAY_LIST_VIEW **scenes = PCDisplaySceneList.scenes;
    do {
      NUDISPLAY_LIST_VIEW *scene = *scenes;
      if ((scene->render_flags & 6) != 0) {
        scene->render_flags |= 8;
      }
      ++i;
      ++scenes;
    } while (i < (*(i32 *)&PCDisplaySceneList));
  }
  if ((PCDisplaySceneList.dynamic_scene.render_flags & 2) != 0) {
    PCDisplaySceneList.dynamic_scene.render_flags |= 8;
  }
  NuThreadCriticalSectionEnd(g_unk029f45f4);
}

struct Unk721800Set {
  struct nudisplay_list_s *scene; // 0x00
  i32 material_count;             // 0x04
  i32 *material_indices;          // 0x08
  Unk721800Set *next;             // 0x0c
};
extern f32 g_unk02a10c44;
f32 NuFloorF(f32 x);
void NuMtlSetUVOffsetPS(NUMTL *mtl, u32 layer, f32 u, f32 v);

// FUNCTION: LEGOBATMAN 0x00721800
void NuDisplayListAnimateMtls(f32 frame_time) {
  Unk721800Set *set;
  g_unk02a10c44 += frame_time;
  NuThreadCriticalSectionBegin(g_unk029f45f4);
  for (set = (Unk721800Set *)(*(u8 **)&g_unk029f45f8); set != NULL;
       set = set->next) {
    i32 index;
    NUDISPLAY_LIST_VIEW *scene = (NUDISPLAY_LIST_VIEW *)set->scene;
    for (index = 0; index < set->material_count; ++index) {
      NUMTL *material = scene->display_materials[set->material_indices[index]];
      i32 layer;
      if (material->disable_u == 1 || material->disable_v == 1) {
        continue;
      }
      for (layer = 0; layer < 4; ++layer) {
        NUMTLUVANIM *animation;
        f32 u;
        f32 v;
        if (material->shader.animation_ids[layer] == -1) {
          continue;
        }
        animation = &material->uv_animations[layer];
        u = 0.0f;
        switch (animation->u_mode) {
        case 2:
          material->shader.animation_offsets[layer][0] +=
              animation->u_frequency * frame_time;
          material->shader.animation_offsets[layer][0] -=
              NuFloorF(material->shader.animation_offsets[layer][0]);
          u = material->shader.animation_offsets[layer][0];
          break;
        case 3:
          u = NuSinApprox((i32)((animation->u_frequency * g_unk02a10c44) *
                                (f32)65536.0)) *
              animation->u_amplitude;
          break;
        case 4:
          u = NuSinApprox(0x4000 -
                          (i32)((animation->u_frequency * g_unk02a10c44) *
                                (f32)-65536.0)) *
              animation->u_amplitude;
          break;
        }
        v = 0.0f;
        switch (animation->v_mode) {
        case 2:
          material->shader.animation_offsets[layer][1] +=
              animation->v_frequency * frame_time;
          material->shader.animation_offsets[layer][1] -=
              NuFloorF(material->shader.animation_offsets[layer][1]);
          v = material->shader.animation_offsets[layer][1];
          break;
        case 3:
          v = NuSinApprox((i32)((animation->v_frequency * g_unk02a10c44) *
                                (f32)65536.0)) *
              animation->v_amplitude;
          break;
        case 4:
          v = NuSinApprox(0x4000 -
                          (i32)((animation->v_frequency * g_unk02a10c44) *
                                (f32)-65536.0)) *
              animation->v_amplitude;
          break;
        }
        NuMtlSetUVOffsetPS(material, layer, u, v);
      }
    }
  }
  NuThreadCriticalSectionEnd(g_unk029f45f4);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00721a40
extern "C" void NuDisplayListAppendJump(NUDISPLAYLIST *list, void *next,
                                        NUDISPLAYLISTITEM *item) {
  list->mtl_last->next = next;
  NUDISPLAYLISTITEM *target = &list->dynamic_geometry[1];
  item->type = NUDLIST_NEXT;
  item->next = target;
  item->id = NUDLISTITEM_JUMP;
  list->mtl_last = item;
}

void NuDisplayListResetStateCache(NURNDRLIBSTATE *state);

struct Unk006f16d0Item;
struct DLVari;
struct DLVec;
union SkinCursor;
struct SkinWeights;
struct SkinGeometry;
struct Unk006f1c80Obj;
struct Unk006f1cd0Obj;
struct numtx_s;

void NuDisplayListLinkItems(Unk006f16d0Item *item, i32 count);
void *DisplayListCreateGeomTransformPS(DLVari *buffer, DLMtx *matrix,
                                       void *material, void *geometry,
                                       void *existing);
i32 Unk_006f18b0(i32 a, i32 b);
void *FUN_006f18c0(SkinCursor *buffer, NUMTX *skin, SkinWeights *weights,
                   SkinGeometry *geometry_in, void **render_geometry,
                   void *unused);
DLMtx *FUN_006f17b0(DLVari *buffer, DLMtx *matrix, DLVec *vec, i32 *flag);
i32 Unk_006f1b10(i32 a, i32 b, i32 c);

void Unk_006f1cd0(Unk006f1cd0Obj *obj, i32 b, i32 c);

static __forceinline NUDISPLAYLISTITEM *
DisplayListAppendCall(NUDISPLAYLIST *list, u8 type, void *next) {
  list->items->type = type;
  list->items->id = 3;
  list->items->next = next;
  list->items++;
  return list->items - 1;
}

static __forceinline void *DisplayListItemGetNext(NUDISPLAYLISTITEM *item) {
  return item->next;
}

#define DisplayListMaterial(list)                                              \
  (((NUDISPLAY_LIST_VIEW *)(list)->scene)                                      \
       ->display_materials[(list)->material_id])

#define DisplayListSetAlphaPS(first, last, alpha)                              \
  NuSetInnerClamped((Unk006f1c80Obj *)(first), (i32)((i32)(last)), alpha)

#define DisplayListSetShadowCasterFlagPS(first, last, shadow)                  \
  Unk_006f1cd0((Unk006f1cd0Obj *)(first), (i32)(last), shadow)
struct PartList_s;
void FUN_006f4d60(PartList_s *list, void *state);
i32 NuCameraClipTestExtents(NUVEC *min, NUVEC *max, NUMTX *world, f32 far_clip,
                            i32 clip_screen);

// The fields NuDisplayListBurstRndrSpecial reads.
struct Unk721a80ClipObject { // size 0xc
  i32 material_count;        // 0x00
  i32 *material_ids;         // 0x04
  i32 *item_indices;         // 0x08
};
struct Unk721a80Special {
  u8 pad00[0x80];
  NUVEC bounds_min; // 0x80
  u8 pad8c[4];
  NUVEC bounds_max; // 0x90
  u8 pad9c[0x14];
  Unk721a80ClipObject *clip_objects; // 0xb0
  u8 padb4[8];
  f32 *clip_range;    // 0xbc
  i32 material_index; // 0xc0
};
struct Unk721a80Scene {
  u8 pad00[0x110];
  NUDISPLAY_LIST_VIEW *display_list; // 0x110
};
#include "nu3d/nuhspecial.h"

// GLOBAL: LEGOBATMAN 0x009a7274
extern i32 g_unk009a7274;

// FUNCTION: LEGOBATMAN 0x00721a70
void Unk_00721a70(i32 value) { g_unk009a7274 = value; }

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00721a80
void NuDisplayListBurstRndrSpecial(nuhspecial_s *handle, u32 count,
                                   NUMTX *matrices, i32 clip) {
  u16 visible[1024];
  if (handle == NULL) {
    return;
  }
  Unk721a80Special *special = (Unk721a80Special *)handle->display_special;
  u32 visible_count;
  if (clip != 0) {
    visible_count = 0;
    for (u32 i = 0; i < count; ++i) {
      i32 result = NuCameraClipTestExtents(
          &special->bounds_min, &special->bounds_max, &matrices[i], 0.0f, 0);
      if (static_cast<u8>(result) != 0) {
        visible[visible_count++] = static_cast<u16>(i | (result << 8));
      }
    }
  } else {
    visible_count = count;
  }
  if (visible_count == 0) {
    return;
  }
  i32 lod = 0;
  Unk721a80ClipObject *object = &special->clip_objects[lod];
  while (special->clip_range[lod] > 0.0f &&
         static_cast<u32>(object->material_count) <= 0) {
    ++lod;
    object = &special->clip_objects[lod];
  }
  NUDISPLAY_LIST_VIEW *scene = ((Unk721a80Scene *)handle->scene)->display_list;
  scene->render_flags |= 2;
  for (u32 material = 0; material < static_cast<u32>(object->material_count);
       ++material) {
    NUMTL *display_material =
        scene->display_materials[object->material_ids[material]];
    NUDISPLAYLIST *list = display_material->display_list;
    ((u8 *)scene->material_used[(scene->render_flags >> 15) &
                                1])[list->material_id / 8] |=
        (u8)(1 << (list->material_id % 8));
    FUN_006f4d60((PartList_s *)list, ((u8 *)&render_state));
    VARIPTR *buffer =
        ((VARIPTR * (*)(Unk006f16d0Item *, i32)) NuDisplayListLinkItems)(
            (Unk006f16d0Item *)list, visible_count * 2);
    u32 i;
    if (scene->items[object->item_indices[material]].type != 0x8f) {
      void *geometry_data = scene->items[object->item_indices[material]].next;
      for (i = 0; i < visible_count; ++i) {
        NUMTX *matrix =
            clip != 0 ? &matrices[static_cast<u8>(visible[i])] : &matrices[i];
        void *transform = DisplayListCreateGeomTransformPS(
            (DLVari *)buffer, (DLMtx *)matrix,
            scene->display_materials[list->material_id], geometry_data, NULL);
        list->items->type = 0x8c;
        list->items->id = 3;
        list->items->next = transform;
        list->items++;
        NUDISPLAYLISTITEM *first = list->items - 1;
        list->items->type = 0x82;
        list->items->id = 3;
        list->items->next = geometry_data;
        list->items++;
        NUDISPLAYLISTITEM *last = list->items - 1;
        DisplayListSetAlphaPS(first, last, 1.0f);
        DisplayListSetShadowCasterFlagPS(
            first, last,
            (scene->material_flags[special->material_index] & 0x20) > 0);
      }
    } else {
      for (i = 0; i < visible_count; ++i) {
        NUMTX *matrix =
            clip != 0 ? &matrices[static_cast<u8>(visible[i])] : &matrices[i];
        void *geometry_data = scene->items[object->item_indices[material]].next;
        void *transform =
            FUN_006f17b0((DLVari *)buffer, (DLMtx *)matrix,
                         (DLVec *)scene->display_materials[list->material_id],
                         (i32 *)geometry_data);
        geometry_data = scene->items[object->item_indices[material]].next;
        void *faceon =
            (void *)Unk_006f1b10((i32)buffer, (i32)geometry_data, (i32)matrix);
        list->items->type = 0x90;
        list->items->id = 3;
        list->items->next = transform;
        list->items++;
        NUDISPLAYLISTITEM *first = list->items - 1;
        list->items->type = 0x8f;
        list->items->id = 3;
        list->items->next = faceon;
        list->items++;
        NUDISPLAYLISTITEM *last = list->items - 1;
        DisplayListSetAlphaPS(first, last, 1.0f);
        DisplayListSetShadowCasterFlagPS(
            first, last,
            (scene->material_flags[special->material_index] & 0x20) > 0);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00721e50
static void DisplayListProcessGeomPC(NUDISPLAYLIST *list,
                                     NUDISPLAYLISTITEM *geometry,
                                     NUDISPLAYLISTITEM **output, void *matrix,
                                     void **packet, f32 alpha, i32 shadow) {
  VARIPTR *buffer = ((VARIPTR * (*)(Unk006f16d0Item *, i32))
                         NuDisplayListLinkItems)((Unk006f16d0Item *)list, 2);
  void *next = geometry->next;
  void *prepared = (void *)((i32 (*)(i32, i32, i32))Unk_006f18b0)(
      (i32)buffer, (i32)next, (i32)DisplayListMaterial(list));
  void *transform = DisplayListCreateGeomTransformPS(
      (DLVari *)buffer, (DLMtx *)matrix, DisplayListMaterial(list), prepared,
      *packet);
  *packet = transform;
  output[0] = DisplayListAppendCall(list, 0x8c, transform);
  output[1] = DisplayListAppendCall(list, 0x82, prepared);
  DisplayListSetAlphaPS(output[0], output[1], alpha);
  DisplayListSetShadowCasterFlagPS(output[0], output[1], shadow);
}

// FUNCTION: LEGOBATMAN 0x00721f10
static void DisplayListProcessLightmappedPC(NUDISPLAYLIST *list,
                                            NUDISPLAYLISTITEM *geometry,
                                            NUDISPLAYLISTITEM **output,
                                            void *matrix, void **packet,
                                            f32 alpha) {
  *(char **)NuDisplayListStreamCursor =
      (char *)(((u32) * (char **)NuDisplayListStreamCursor + 15) & ~15);
  VARIPTR *buffer = ((VARIPTR * (*)(Unk006f16d0Item *, i32))
                         NuDisplayListLinkItems)((Unk006f16d0Item *)list, 3);
  void *next = geometry->next;
  void *lightmap = geometry[-2].next;
  output[0] = DisplayListAppendCall(list, geometry[-2].type, lightmap);
  void *transform = DisplayListCreateGeomTransformPS(
      (DLVari *)buffer, (DLMtx *)matrix, DisplayListMaterial(list), next,
      *packet);
  *packet = transform;
  output[1] = DisplayListAppendCall(list, 0x8c, transform);
  output[2] = DisplayListAppendCall(list, 0x82, next);
  DisplayListSetAlphaPS(output[1], output[2], alpha);
}

// FUNCTION: LEGOBATMAN 0x00721ff0
static void DisplayListProcessSkinPC(NUDISPLAYLIST *list,
                                     NUDISPLAYLISTITEM *geometry,
                                     NUDISPLAYLISTITEM **output, void *matrix,
                                     void **packet, numtx_s *skin,
                                     void *weights, i32 shadow) {
  *(char **)NuDisplayListStreamCursor =
      (char *)(((u32) * (char **)NuDisplayListStreamCursor + 15) & ~15);
  VARIPTR *buffer = ((VARIPTR * (*)(Unk006f16d0Item *, i32))
                         NuDisplayListLinkItems)((Unk006f16d0Item *)list, 3);
  void *next = geometry->next;
  void *render_geometry;
  void *skin_packet =
      FUN_006f18c0((SkinCursor *)buffer, skin, (SkinWeights *)weights,
                   (SkinGeometry *)next, &render_geometry, output + 2);
  void *transform = DisplayListCreateGeomTransformPS(
      (DLVari *)buffer, (DLMtx *)matrix, DisplayListMaterial(list),
      render_geometry, *packet);
  *packet = transform;
  output[0] = DisplayListAppendCall(list, 0x8c, transform);
  output[1] = DisplayListAppendCall(list, 0x99, skin_packet);
  output[1] = DisplayListAppendCall(list, 0x98, render_geometry);
  DisplayListSetAlphaPS(output[0], output[1], 1.0f);
  DisplayListSetShadowCasterFlagPS(output[0], output[1], shadow);
}

// FUNCTION: LEGOBATMAN 0x007220f0
static void DisplayListProcessFaceonPC(NUDISPLAYLIST *list,
                                       NUDISPLAYLISTITEM *geometry,
                                       NUDISPLAYLISTITEM **output, void *matrix,
                                       f32 alpha) {
  VARIPTR *buffer = ((VARIPTR * (*)(Unk006f16d0Item *, i32))
                         NuDisplayListLinkItems)((Unk006f16d0Item *)list, 2);
  void *packet = FUN_006f17b0((DLVari *)buffer, (DLMtx *)matrix,
                              (DLVec *)DisplayListMaterial(list),
                              (i32 *)DisplayListItemGetNext(geometry));
  output[0] = DisplayListAppendCall(list, 0x90, packet);
  packet = (void *)Unk_006f1b10(
      (i32)buffer, (i32)DisplayListItemGetNext(geometry), (i32)matrix);
  output[1] = DisplayListAppendCall(list, 0x8f, packet);
  DisplayListSetAlphaPS(output[0], output[1], alpha);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00722190
static void DisplayListProcessSpecialItemPC(
    NUMTL *material, NUDISPLAYLIST *list, NUDISPLAYLISTITEM *geometry,
    i32 index, NUDISPLAYLISTITEM **output, void *matrix, void **packet,
    numtx_s *skin, void *weights, f32 alpha, i32 shadow) {
  if (geometry->type != 0x8f) {
    if (skin == NULL) {
      if ((*(u32 *)((u8 *)material + 0xb4) & 0x80000000u) != 0 && index > 1 &&
          (geometry[-2].type == 0xb0 || geometry[-2].type == 0xae ||
           geometry[-2].type == 0xaf)) {
        DisplayListProcessLightmappedPC(list, geometry, output, matrix, packet,
                                        alpha);
      } else {
        DisplayListProcessGeomPC(list, geometry, output, matrix, packet, alpha,
                                 shadow);
      }
    } else {
      DisplayListProcessSkinPC(list, geometry, output, matrix, packet, skin,
                               weights, shadow);
    }
  } else {
    DisplayListProcessFaceonPC(list, geometry, output, matrix, alpha);
  }
}

// FUNCTION: LEGOBATMAN 0x00722240
void Unk_00722240(void) {}

// FUNCTION: LEGOBATMAN 0x00722250
void Unk_00722250(void) {}

// FUNCTION: LEGOBATMAN 0x00722260
void Unk_00722260(void) {}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00722270
void NuDisplayListResetMaterialCursor(NUDISPLAYLIST *list) {
  NuDisplayListResetStateCache(list->state);
  list->mtl_last = list->first;
}

struct Unk722300Tex {
  char pad0[0xf8];
  u8 f8;
  u8 f9;
  u8 fa;
};
struct Unk722300Flag {
  char pad0[1];
  u8 vis;
};
struct Unk722300Item {
  char pad0[4];
  i32 idx;
  char pad8[4];
  Unk722300Flag *flag;
};
struct Unk722300 {
  char pad0[0x4c];
  i32 count;
  Unk722300Tex **table;
  Unk722300Item **items;
  u8 *buf[2];
  char pad60[0x74 - 0x60];
  u32 flags;
};
extern i32 PCDeviceHardwareVertexProcessingPC;

// name is a pairing hint (saga-pc-guess): verify
// FUNCTION: LEGOBATMAN 0x00722290
void fun_005e0b60(NUDISPLAY_LIST_VIEW *scene) {
  i32 i;
  for (i = 0; i < (i32)scene->material_count; ++i) {
    scene->material_lists[i]->mtl_item->id = 0;
  }
  for (i = 0; i < (i32)scene->clip_count; ++i) {
    ((u8 *)scene->clip_used[(scene->render_flags >> 15) & 1])[i >> 2] |=
        (u8)(1 << (i % 4 * 2));
  }
}

// FUNCTION: LEGOBATMAN 0x00722300
static void FUN_00722300(Unk722300 *s) {
  if (s == 0 || s->table == 0 || s->table[0] == 0) {
    return;
  }
  u32 flags = s->flags >> 15;
  u8 *current = s->buf[flags & 1];
  Unk722300Item **items = s->items;
  i32 bytes = (i32)((u32)(s->count + 7) >> 3);
  u8 *other = s->buf[~flags & 1];
  i32 material_index = 0;
  for (i32 byte_index = 0; byte_index < bytes; ++byte_index) {
    u8 value = current[byte_index];
    if (value == other[byte_index]) {
      material_index += 8;
    } else {
      i32 bit;
      for (bit = 0; bit < 8; ++bit) {
        i32 enabled = (value >> bit) & 1;
        Unk722300Item *item = items[material_index];
        Unk722300Tex *material = s->table[item->idx];
        if (material != 0 && enabled != 0) {
          if (PCDeviceHardwareVertexProcessingPC != 1) {
            enabled = material->f8 != 0xff;
          } else {
            enabled = material->f8 == 0xff ||
                      material->f8 + material->f9 + material->fa == 0;
          }
        }
        if (enabled) {
          item->flag->vis = 0;
        } else {
          item->flag->vis = 1;
        }
        ++material_index;
        if (material_index >= (i32)s->count) {
          return;
        }
      }
    }
  }
}

struct PartList_s;
void FUN_006f4d60(PartList_s *list, void *state);
void FUN_006eb840(char *p);
void Unk_006eaf40(void);

struct Unk722430Node {
  char pad0[8];
  Unk722430Node *next;
  char padc[0x10];
  NUDISPLAY_LIST_VIEW *scene;
  u16 nmtls;
  u16 mtl_first;
};
struct Unk722430State {
  u32 words[9];
};
struct Unk722430Mtl {
  char pad0[0x44];
  u32 word2;
};
void FUN_00722430(void);
void Unk_006f1af0(void);

static __forceinline bool TestBounds00733bf0(PCFrustumClipSet *set,
                                             const NUVEC4 *bounds,
                                             const NUVEC4 *half, i32 group) {
  __declspec(align(16)) NUVEC extent;
  extent.x = half->x;
  extent.y = half->y;
  extent.z = half->z;
  __declspec(align(16)) NUVEC4 centre;
  centre.x = bounds[0].x;
  centre.y = bounds[0].y;
  centre.z = bounds[0].z;
  return set->TestCenterExtent((NUVEC *)&centre, &extent, group);
}

// Stand-in register convention: `scene` in esi.
// from saga-pc nu2api/nu3d_includes.cpp (DisplayClipMaterialsPC)
// FUNCTION: LEGOBATMAN 0x00733bf0
static void FUN_00733bf0(ClipScene7338b0 *scene) {
  i32 clip_index = 0;
  i32 group_index = 0;
  while (clip_index < scene->clip_count) {
    f32 *range = &scene->fade_levels[clip_index];
    if (*range != 0.0f) {
      if ((scene->visibility_flags[group_index] & 0x20) != 0) {
        __declspec(align(16)) NUVEC4 delta;
        delta.x = NuCameraGetMtx()->m30 - scene->clip_bounds[group_index * 2].x;
        delta.y = NuCameraGetMtx()->m31 - scene->clip_bounds[group_index * 2].y;
        delta.z = NuCameraGetMtx()->m32 - scene->clip_bounds[group_index * 2].z;
        f32 distance =
            (delta.x * delta.x + delta.y * delta.y) + delta.z * delta.z;
        while (*range > distance) {
          ++range;
          ++clip_index;
        }
        if (TestBounds00733bf0(
                (PCFrustumClipSet *)nuspecial_shadow_manager.first,
                &scene->clip_bounds[group_index * 2],
                &scene->clip_bounds[group_index * 2 + 1],
                *(i32 *)((u8 *)nuspecial_shadow_manager.first + 0x12e8))) {
          for (i32 material = 0;
               material < scene->clip_objects[clip_index].material_count;
               ++material) {
            u32 index =
                (u32)scene->clip_objects[clip_index].material_ids[material];
            scene->material_used[(scene->render_flags >> 15) & 1][index >> 3] |=
                (u8)(1u << (index & 7));
          }
          scene->clip_used[(scene->render_flags >> 15) & 1][clip_index >> 2] |=
              (u8)(1u << ((clip_index & 3) * 2));
        }
      }
      range = &scene->fade_levels[clip_index];
      while (*range != 0.0f) {
        ++range;
        ++clip_index;
      }
    } else if ((scene->visibility_flags[group_index] & 0x20) != 0) {
      if (TestBounds00733bf0(
              (PCFrustumClipSet *)nuspecial_shadow_manager.first,
              &scene->clip_bounds[group_index * 2],
              &scene->clip_bounds[group_index * 2 + 1],
              *(i32 *)((u8 *)nuspecial_shadow_manager.first + 0x12e8))) {
        for (i32 material = 0;
             material < scene->clip_objects[clip_index].material_count;
             ++material) {
          u32 index =
              (u32)scene->clip_objects[clip_index].material_ids[material];
          scene->material_used[(scene->render_flags >> 15) & 1][index >> 3] |=
              (u8)(1u << (index & 7));
        }
        scene->clip_used[(scene->render_flags >> 15) & 1][clip_index >> 2] |=
            (u8)(1u << ((clip_index & 3) * 2));
      }
    }
    ++group_index;
    ++clip_index;
  }
}

// FUNCTION: LEGOBATMAN 0x00733f50
void FUN_00733f50(void) {
  NuThreadCriticalSectionBegin(g_unk029f45f4);
  if (nuapi.unkb4 == 0) {
    FUN_007200b0();
    Unk_006f1af0();
    FUN_00722300((Unk722300 *)((char *)&PCDisplaySceneList.dynamic_scene));
    i32 i = 0;
    if (i < (*(i32 *)&PCDisplaySceneList)) {
      Unk007213d0 **slot = ((Unk007213d0 **)PCDisplaySceneList.scenes);
      do {
        Unk007213d0 *scene = *slot;
        if (scene->flags & 4) {
          FUN_00721520(scene);
          FUN_007213d0(scene);
        }
        if (scene->flags & 6) {
          FUN_00722300((Unk722300 *)scene);
        }
        i++;
        slot++;
      } while (i < (*(i32 *)&PCDisplaySceneList));
    }
    FUN_00722430();
  }
  for (i32 i = 0; i < 24; i++) {
    ((void **)g_unk029f4594)[i] = g_unk029f4534[i];
  }
  NuThreadCriticalSectionEnd(g_unk029f45f4);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00722430
void FUN_00722430(void) {
  Unk722430State state;
  NUDISPLAY_LIST_VIEW *last_local;
  Unk722430Node *sort;
  NUDISPLAY_LIST_VIEW **p;
  i32 i;
  i32 j;
  NuDisplayListResetStateCache((nurndrlibstate_s *)&state);
  sort = (Unk722430Node *)PCDisplaySceneList.sort_list;
  last_local = NULL;
  for (; sort != NULL; sort = sort->next) {
    NUDISPLAY_LIST_VIEW *scene = sort->scene;
    if ((scene->render_flags & 6) != 0) {
      for (i = 0; i < sort->nmtls; ++i) {
        i32 off = (sort->mtl_first + i) * 4;
        NUDISPLAYLIST *list =
            *(NUDISPLAYLIST **)((u8 *)scene->material_lists + off);
        Unk722430Mtl *material;
        if (list->mtl_item->id != 0) {
          continue;
        }
        material = *(Unk722430Mtl **)((u8 *)scene->display_materials + off);
        if (scene->local_state != NULL && (scene->render_flags & 4) != 0) {
          if (list->mtl_last != list->first) {
            FUN_006f4d60((PartList_s *)list, scene->local_state);
            last_local = (NUDISPLAY_LIST_VIEW *)scene->local_state;
          } else if (last_local != scene->local_state) {
            FUN_006f4d60((PartList_s *)list, scene->local_state);
            last_local = (NUDISPLAY_LIST_VIEW *)scene->local_state;
          }
        } else {
          last_local = NULL;
        }
        if (list->mtl_last != list->first) {
          *list->dynamic_geometry = *list->first;
          if ((scene->render_flags & 4) == 0) {
            list->mtl_last->next = list->mtl_item->next;
          } else if (list->scene_first[list->scene_buffer] !=
                     list->scene_next) {
            list->mtl_last->next = list->scene_first[list->scene_buffer];
            list->scene_next->type = NUDLIST_NEXT;
            list->scene_next->id = NUDLISTITEM_JUMP;
            list->scene_next->next = list->dynamic_geometry + 1;
          }
          list->mtl_last = list->first;
        } else if (list->scene_first[list->scene_buffer] != list->scene_next) {
          list->dynamic_geometry->next = list->scene_first[list->scene_buffer];
          list->scene_next->type = NUDLIST_NEXT;
          list->scene_next->id = NUDLISTITEM_JUMP;
          list->scene_next->next = list->dynamic_geometry + 1;
        } else {
          list->dynamic_geometry->next = list->dynamic_geometry + 1;
        }
        ((void (*)(Unk722430State *, Unk722430Mtl *,
                   NUDISPLAYLISTITEM *))Unk_006eaf40)(&state, material,
                                                      list->mtl_item);
        if ((u8)(scene->render_flags >> 5) != 0 &&
            ((u8)(scene->render_flags >> 5) & (u8)(material->word2 >> 14)) !=
                0) {
          list->mtl_item->id = NUDLISTITEM_JUMP;
          ((u8 *)scene->material_used[(scene->render_flags >> 15) &
                                      1])[list->material_id / 8] &=
              (u8) ~(1u << (list->material_id % 8));
        }
      }
    }
  }
  j = 0;
  if ((*(i32 *)&PCDisplaySceneList) > 0) {
    p = PCDisplaySceneList.scenes;
    do {
      NUDISPLAY_LIST_VIEW *v = *p;
      if (v->local_state != NULL) {
        FUN_006eb840((char *)v->local_state);
      }
      j++;
      p++;
    } while (j < (*(i32 *)&PCDisplaySceneList));
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00722660
void NuDisplaySceneResetClipRanges(NUDISPLAY_LIST_VIEW *scene) {
  i32 i;
  for (i = 0; i < (i32)scene->clip_count; ++i) {
    if (scene->fade_levels[i] != 0.0f) {
      scene->fade_levels[i] = 3.402823466e+38f;
    }
    scene->far_clip_ranges[i] = 3.402823466e+38f;
  }
}

// FUNCTION: LEGOBATMAN 0x007226a0
void NuDisplayListExecute(NUDISPLAYLISTITEM *item, void (**handlers)(void *)) {
  i32 done = 0;
  while (!done) {
    switch (item->id) {
    case 3: {
      void (*handler)(void *) = handlers[item->type - 0x80];
      if (handler != NULL) {
        handler(item->next);
      }
    }
    // fall through
    case 0:
      ++item;
      break;
    case 1:
      item = (NUDISPLAYLISTITEM *)item->next;
      break;
    case 4:
      done = 1;
      break;
    default:
      for (;;) {
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00722700
void Unk_00722700(void) { NuLgtSeed = (NuLgtSeed * 0x24cd + 1) & 0xffff; }

struct Unk007233b0Slot {
  i32 material;
  f32 u0, v0, u1, v1;
};
// GLOBAL: LEGOBATMAN 0x029ee7f0
Unk007233b0Slot g_arr029ee7f0[4] = {0};
// GLOBAL: LEGOBATMAN 0x029ee840
NUPLANE VisibilityAbsoluteDepthPlane = {0};
// GLOBAL: LEGOBATMAN 0x029ee864
static u8 *g_unk029ee864 = 0;

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x00722720
void NuLgtSetArcMatEx(i32 type, i32 material, f32 u0, f32 v0, f32 u1, f32 v1) {
  if (type >= 4) {
    return;
  }
  g_arr029ee7f0[type].material = material;
  g_arr029ee7f0[type].u0 = u0;
  g_arr029ee7f0[type].v0 = v0;
  g_arr029ee7f0[type].u1 = u1;
  g_arr029ee7f0[type].v1 = v1;
}

// FUNCTION: LEGOBATMAN 0x00722770
extern "C" void NuLgtSetArcMat(i32 mat, f32 a, f32 b, f32 c, f32 d) {
  g_arr029ee7f0[0].u0 = a;
  (*(i32 *)g_arr029ee7f0) = mat;
  g_arr029ee7f0[0].v0 = b;
  g_arr029ee7f0[0].u1 = c;
  g_arr029ee7f0[0].v1 = d;
}

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x007227b0
void NuLgtLaser(i32 type, f32 width, f32 segment_length, f32 width_wobble,
                NUVEC *start, NUVEC *delta, i32 colour, f32 end_width,
                f32 length) {
  i32 i;
  if (NuLgtLaserCnt >= 64) {
    return;
  }

  NuLgtLaserData[NuLgtLaserCnt].arc = 0;
  NuLgtLaserData[NuLgtLaserCnt].type = (u8)type;
  NuLgtLaserData[NuLgtLaserCnt].width = width;
  NuLgtLaserData[NuLgtLaserCnt].width_wobble = width_wobble;
  NuLgtLaserData[NuLgtLaserCnt].segment_length = segment_length;
  NuLgtLaserData[NuLgtLaserCnt].end_width_ratio = end_width / width;
  NuLgtLaserData[NuLgtLaserCnt].length = length;
  NuLgtLaserData[NuLgtLaserCnt].start = *start;
  NuLgtLaserData[NuLgtLaserCnt].end.x = delta->x + start->x;
  NuLgtLaserData[NuLgtLaserCnt].end.y = delta->y + start->y;
  NuLgtLaserData[NuLgtLaserCnt].end.z = delta->z + start->z;
  NuLgtLaserData[NuLgtLaserCnt].colour = colour;
  // The original tests the arc cursor here, even for a straight laser.
  if ((NuLgtArcLaserFrame & 1) == 0 ||
      NuLgtLaserData[NuLgtArcLaserCnt].seed == 0) {
    NuLgtLaserData[NuLgtLaserCnt].seed = NU_LGT_RAND();
  }
  for (i = 0; i < 6; ++i) {
    NU_LGT_RAND();
  }
  ++NuLgtLaserCnt;
}

struct Unk00723da0Entry {
  NUVEC a;
  NUVEC b;
  NUVEC c;
  f32 f4, f5, f6, f7;
  u8 t;
  char pad35[3];
  u32 color;
  u32 k9;
  i32 rnd;
};
// GLOBAL: LEGOBATMAN 0x029e6520
extern Unk00723da0Entry g_unk029e6520[16];

// GLOBAL: LEGOBATMAN 0x029e3ad4
extern i32 g_unk029e3ad4;
// GLOBAL: LEGOBATMAN 0x009a7050
extern numtx_s vpc_vport_mtx;
// GLOBAL: LEGOBATMAN 0x009a6f90
extern NUMTX g_unk009a6f90;
// GLOBAL: LEGOBATMAN 0x029f3f74
extern i32 PS2_REZ_W;
// GLOBAL: LEGOBATMAN 0x029f3f78
extern i32 PS2_REZ_H;
extern i32 PS2_VREZ_W;
extern i32 PS2_VREZ_H;
#include "numath/nuinline_fn_unk.h"
void FUN_006f5b20(u32 primitive_type, u32 vertex_format,
                  struct PrimMtl *material);
void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);
void NuPrimFlushCount(void);
void *NuScratchAlloc128(i32 size);
extern "C" void NuScratchRelease(void);
void Unk_00691d80(NUVEC4 *out, NUVEC4 *input, f32 scale);
extern "C" f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
extern "C" f32 NuFsqrt(f32 f);

// FUNCTION: LEGOBATMAN 0x007228d0
void FUN_007228d0(i32 paused) {
  u8 *bytes;
  i32 i;
  i32 k;
  f32 tex_v[4];
  f32 tex_u[4];
  u32 saved_seed;
  NUVEC4 *vertices;
  f32 aspect;
  u32 colour;
  i32 red;
  i32 green;
  i32 blue;
  i32 alpha;
  i32 blues[2];
  i32 greens[2];
  i32 reds[2];
  i32 alphas[2];
  NUVEC offset;
  f32 dx;
  f32 dy;
  f32 dz;
  f32 remaining;
  f32 length;
  f32 width_scale;
  f32 fraction;
  f64 next_fraction;
  f64 wobble_limit;
  NUVEC perpendicular;
  f32 wobble_x;
  f32 wobble_y;
  if (paused) {
    NuLgtLaserCnt = g_unk029e3ad4;
  }
  if ((*(i32 *)g_arr029ee7f0) == 0 || NuLgtLaserCnt == 0) {
    g_unk029e3ad4 = 0;
    return;
  }

  tex_v[0] = g_arr029ee7f0[0].v0;
  tex_v[1] = g_arr029ee7f0[0].v0;
  tex_v[2] = g_arr029ee7f0[0].v1;
  tex_v[3] = g_arr029ee7f0[0].v1;
  saved_seed = NuLgtSeed;
  vertices = (NUVEC4 *)NuScratchAlloc128(0x80);
  g_unk009a6f90.m22 = 1.0f;
  NuMtxMulH(&vpc_vport_mtx, &vpc_vport_mtx, &g_unk009a6f90);
  aspect = (f32)PS2_REZ_W / PS2_REZ_H;

  for (i = 0; i < NuLgtLaserCnt; ++i) {
    vertices[4].x = NuLgtLaserData[i].start.x;
    vertices[4].y = NuLgtLaserData[i].start.y;
    vertices[4].z = NuLgtLaserData[i].start.z;
    vertices[4].w = 1.0f;
    NuVec4MtxTransformVU0(&vertices[4], &vertices[4], &vpc_vport_mtx);
    vertices[5].x = NuLgtLaserData[i].end.x;
    vertices[5].y = NuLgtLaserData[i].end.y;
    vertices[5].z = NuLgtLaserData[i].end.z;
    vertices[5].w = 1.0f;
    NuVec4MtxTransformVU0(&vertices[5], &vertices[5], &vpc_vport_mtx);
    if (!(vertices[4].w >= 0.5f) && !(vertices[5].w >= 0.5f)) {
      continue;
    }

    if (vertices[4].w < 0.5f) {
      if (NuLgtLaserData[i].arc == 0) {
        colour = NuLgtLaserData[i].colour;
        bytes = (u8 *)&colour;
        red = colour & 0xff;
        green = (colour >> 8) & 0xff;
        blue = bytes[2];
        alpha = bytes[3];
      } else {
        red = (i32)((i32)(NuLgtLaserData[i].colour & 0xff) *
                    (vertices[5].w - 0.5) / (vertices[5].w - vertices[4].w));
        green = (i32)((((i32)NuLgtLaserData[i].colour >> 8) & 0xff) *
                      (vertices[5].w - 0.5) / (vertices[5].w - vertices[4].w));
        blue = (i32)((((i32)NuLgtLaserData[i].colour >> 16) & 0xff) *
                     (vertices[5].w - 0.5) / (vertices[5].w - vertices[4].w));
        alpha = (i32)((((i32)NuLgtLaserData[i].colour >> 24) & 0xff) *
                      (vertices[5].w - 0.5) / (vertices[5].w - vertices[4].w));
      }
      vertices[6].x = (NuLgtLaserData[i].start.x - NuLgtLaserData[i].end.x) *
                          (vertices[5].w - 0.5) /
                          (vertices[5].w - vertices[4].w) +
                      NuLgtLaserData[i].end.x;
      vertices[6].y = (NuLgtLaserData[i].start.y - NuLgtLaserData[i].end.y) *
                          (vertices[5].w - 0.5) /
                          (vertices[5].w - vertices[4].w) +
                      NuLgtLaserData[i].end.y;
      vertices[6].z = (NuLgtLaserData[i].start.z - NuLgtLaserData[i].end.z) *
                          (vertices[5].w - 0.5) /
                          (vertices[5].w - vertices[4].w) +
                      NuLgtLaserData[i].end.z;
    } else {
      colour = NuLgtLaserData[i].colour;
      bytes = (u8 *)&colour;
      red = colour & 0xff;
      green = (colour >> 8) & 0xff;
      blue = bytes[2];
      alpha = bytes[3];
      vertices[6].x = NuLgtLaserData[i].start.x;
      vertices[6].y = NuLgtLaserData[i].start.y;
      vertices[6].z = NuLgtLaserData[i].start.z;
    }
    vertices[6].w = 1.0f;

    remaining = ((vertices[6].x - NuLgtLaserData[i].end.x) *
                     (vertices[6].x - NuLgtLaserData[i].end.x) +
                 (vertices[6].y - NuLgtLaserData[i].end.y) *
                     (vertices[6].y - NuLgtLaserData[i].end.y) +
                 (vertices[6].z - NuLgtLaserData[i].end.z) *
                     (vertices[6].z - NuLgtLaserData[i].end.z));
    remaining = NuFsqrt(remaining);
    if (vertices[5].w < 0.5f) {
      vertices[7].x = (NuLgtLaserData[i].end.x - NuLgtLaserData[i].start.x) *
                          (vertices[4].w - 0.5) /
                          (vertices[4].w - vertices[5].w) +
                      NuLgtLaserData[i].start.x;
      vertices[7].y = (NuLgtLaserData[i].end.y - NuLgtLaserData[i].start.y) *
                          (vertices[4].w - 0.5) /
                          (vertices[4].w - vertices[5].w) +
                      NuLgtLaserData[i].start.y;
      vertices[7].z = (NuLgtLaserData[i].end.z - NuLgtLaserData[i].start.z) *
                          (vertices[4].w - 0.5) /
                          (vertices[4].w - vertices[5].w) +
                      NuLgtLaserData[i].start.z;
    } else {
      vertices[7].x = NuLgtLaserData[i].end.x;
      vertices[7].y = NuLgtLaserData[i].end.y;
      vertices[7].z = NuLgtLaserData[i].end.z;
    }
    vertices[7].w = 1.0f;
    NuVec4MtxTransformVU0(&vertices[4], &vertices[6], &vpc_vport_mtx);
    width_scale = 1.0f / vertices[4].w;
    Unk_00691d80(&vertices[4], &vertices[4], width_scale);
    NuVec4MtxTransformVU0(&vertices[5], &vertices[7], &vpc_vport_mtx);
    Unk_00691d80(&vertices[5], &vertices[5], 1.0f / vertices[5].w);
    if (vertices[4].x < 0.0f && vertices[5].x < 0.0f) {
      continue;
    }
    if (vertices[4].x > (f32)PS2_REZ_W && vertices[5].x > (f32)PS2_REZ_W) {
      continue;
    }
    if (vertices[4].y < 0.0f && vertices[5].y < 0.0f) {
      continue;
    }
    if (vertices[4].y > (f32)PS2_REZ_H && vertices[5].y > (f32)PS2_REZ_H) {
      continue;
    }

    perpendicular.x = (vertices[5].y - vertices[4].y) * aspect;
    perpendicular.y = vertices[4].x - vertices[5].x;
    perpendicular.z = 0.0f;
    NuVecNorm(&perpendicular, &perpendicular);
    static f32 height_scale = (f32)PS2_REZ_H / 720.0;
    perpendicular.x =
        perpendicular.x *
        (aspect * (NuLgtLaserData[i].width * 500.0) * height_scale);
    perpendicular.y =
        (NuLgtLaserData[i].width * 500.0) * height_scale * perpendicular.y;
    dx = vertices[7].x - vertices[6].x;
    vertices[7].x = dx;
    dy = vertices[7].y - vertices[6].y;
    vertices[7].y = dy;
    dz = vertices[7].z - vertices[6].z;
    vertices[7].z = dz;
    vertices[7].w -= vertices[6].w;
    length = dx * dx + dy * dy + dz * dz;
    length = NuFsqrt(length);
    if (!(length > 0.0f)) {
      continue;
    }

    length = NuLgtLaserData[i].segment_length / length;
    NuLgtSeed = NuLgtLaserData[i].seed;
    if (length > 1.0f) {
      length = 1.0f;
    }

    tex_u[0] = tex_u[2] = g_arr029ee7f0[0].u0;
    tex_u[1] = tex_u[3] = g_arr029ee7f0[0].u1;
    vertices[4].x = vertices[6].x;
    vertices[4].y = vertices[6].y;
    vertices[4].z = vertices[6].z;
    vertices[4].w = 1.0f;
    NuVec4MtxTransformVU0(&vertices[4], &vertices[4], &vpc_vport_mtx);
    width_scale = 1.0f / vertices[4].w;
    Unk_00691d80(&vertices[4], &vertices[4], width_scale);
    if (remaining < NuLgtLaserData[i].length) {
      if (remaining < 0.0f) {
        width_scale *= NuLgtLaserData[i].end_width_ratio;
      } else {
        width_scale +=
            (NuLgtLaserData[i].end_width_ratio * width_scale - width_scale) *
            (NuLgtLaserData[i].length - remaining) / NuLgtLaserData[i].length;
      }
    }
    offset.x = width_scale * perpendicular.x;
    offset.y = width_scale * perpendicular.y;
    reds[0] = reds[1] = red;
    greens[0] = greens[1] = green;
    blues[0] = blues[1] = blue;
    alphas[0] = alphas[1] = alpha;
    vertices[1].x = vertices[4].x - offset.x;
    vertices[1].y = vertices[4].y - offset.y;
    vertices[3].x = vertices[4].x + offset.x;
    vertices[3].y = vertices[4].y + offset.y;
    vertices[1].z = vertices[4].z;
    vertices[3].z = vertices[4].z;
    remaining -= NuLgtLaserData[i].segment_length;

    fraction = 0.0f;
    wobble_limit = 1.0 - 1.5 * length;
    while (fraction < 1.0f) {
      next_fraction = fraction + length;
      if (next_fraction >= 1.0f) {
        if (NuLgtLaserData[i].arc) {
          alphas[1] = 0;
        }
        vertices[5].x = vertices[7].x + vertices[6].x;
        vertices[5].y = vertices[7].y + vertices[6].y;
        vertices[5].z = vertices[7].z + vertices[6].z;
        tex_u[0] = tex_u[2] = g_arr029ee7f0[0].u1 +
                              (1.0f - fraction) *
                                  (g_arr029ee7f0[0].u0 - g_arr029ee7f0[0].u1) /
                                  length;
      } else {
        if (NuLgtLaserData[i].arc) {
          alphas[1] = (i32)((1.0f - fraction - length) * alpha);
        }
        vertices[5].x = vertices[7].x * next_fraction + vertices[6].x;
        vertices[5].y = vertices[7].y * next_fraction + vertices[6].y;
        vertices[5].z = vertices[7].z * next_fraction + vertices[6].z;
      }
      vertices[5].w = 1.0f;
      NuVec4MtxTransformVU0(&vertices[5], &vertices[5], &vpc_vport_mtx);
      width_scale = 1.0f / vertices[5].w;
      Unk_00691d80(&vertices[5], &vertices[5], width_scale);
      if (remaining < NuLgtLaserData[i].length) {
        if (remaining < 0.0f) {
          width_scale *= NuLgtLaserData[i].end_width_ratio;
        } else {
          width_scale +=
              (width_scale * NuLgtLaserData[i].end_width_ratio - width_scale) *
              (NuLgtLaserData[i].length - remaining) / NuLgtLaserData[i].length;
        }
      }

      if (fraction < wobble_limit && NuLgtLaserData[i].seed != 0) {
        wobble_y = (f32)((NU_LGT_RAND() & 0xff) - 128);
        wobble_x = wobble_y * perpendicular.x * NuLgtLaserData[i].width_wobble *
                   width_scale;
        wobble_y = wobble_y * perpendicular.y * NuLgtLaserData[i].width_wobble *
                   width_scale;
      } else {
        wobble_x = 0.0f;
        wobble_y = 0.0f;
      }
      offset.x = width_scale * perpendicular.x;
      offset.y = width_scale * perpendicular.y;
      vertices[0].x = vertices[5].x - offset.x + wobble_x;
      vertices[0].y = vertices[5].y - offset.y + wobble_y;
      vertices[2].x = vertices[5].x + offset.x + wobble_x;
      vertices[2].y = vertices[5].y + offset.y + wobble_y;
      vertices[0].z = vertices[5].z;
      vertices[2].z = vertices[5].z;
      ++g_unk029dcd40;
      FUN_006ef3d0(0);
      FUN_006f5b20(13, 7, (struct PrimMtl *)(*(i32 *)g_arr029ee7f0));
      for (k = 0; k < 4; ++k) {
        NuPrim2DAddCLR(
            (alphas[1 - (k & 1)] << 24) | ((blues[1 - (k & 1)] & 0xff) << 16) |
            ((greens[1 - (k & 1)] & 0xff) << 8) | (reds[1 - (k & 1)] & 0xff));
        Unk029dcd34 *vertex = *g_unk029dcd34;
        vertex->u = tex_u[k];
        vertex->v = tex_v[k];
        NuPrim2DAddXYZ(vertices[k].x * ((f32)PS2_VREZ_W / PS2_REZ_W),
                       vertices[k].y * ((f32)PS2_VREZ_H / PS2_REZ_H),
                       vertices[k].z);
      }
      NuPrimFlushCount();
      i32 restore = g_unk00b0bab8[--g_unk029dcd40];
      FUN_006ef3d0(restore);
      vertices[1].x = vertices[0].x;
      vertices[1].y = vertices[0].y;
      vertices[1].z = vertices[0].z;
      vertices[3].x = vertices[2].x;
      vertices[3].y = vertices[2].y;
      vertices[3].z = vertices[2].z;
      alphas[0] = alphas[1];
      fraction = (f32)next_fraction;
      remaining -= NuLgtLaserData[i].segment_length;
    }
  }
  NuLgtSeed = saved_seed;
  g_unk029e3ad4 = NuLgtLaserCnt;
  NuLgtLaserCnt = 0;
  NuScratchRelease();
}

// GLOBAL: LEGOBATMAN 0x009a70d0
extern NUMTX g_unk009a70d0;
// GLOBAL: LEGOBATMAN 0x029e6408
extern i32 g_unk029e6408;
#define e (&g_unk029e6520[j])
// FUNCTION: LEGOBATMAN 0x007233b0
void FUN_007233b0(i32 paused) {
  i32 j;
  i32 g;
  i32 k;
  i32 counts[4];
  f32 tex_v[4];
  f32 tex_u[4];
  u32 saved_seed;
  NUVEC4 *vertices;
  f32 aspect;
  f32 dx;
  f32 dy;
  f32 dz;
  NUVEC perpendicular;
  f32 length;
  f32 width_scale;
  f32 fraction;
  f64 next_fraction;
  f64 wobble_limit;
  NUVEC offset;
  f32 wobble_x;
  f32 wobble_y;
  saved_seed = NuLgtSeed;
  if (paused == 0) {
    ++NuLgtArcLaserFrame;
  } else {
    NuLgtArcLaserCnt = g_unk029e6408;
  }
  if ((*(i32 *)g_arr029ee7f0) == 0 || NuLgtArcLaserCnt == 0) {
    g_unk029e6408 = 0;
    return;
  }
  memset(counts, 0, sizeof(counts));
  for (j = 0; j < NuLgtArcLaserCnt; ++j) {
    i32 idx = g_unk029e6520[j].k9;
    if (idx >= 0 || idx < 4) {
      ++counts[idx];
    }
  }
  vertices = (NUVEC4 *)NuScratchAlloc128(0x80);
  aspect = (f32)PS2_REZ_W / PS2_REZ_H;

  for (g = 0; g < 4; ++g) {
    if (counts[g] == 0) {
      continue;
    }
    tex_v[0] = g_arr029ee7f0[g].v0;
    tex_v[1] = g_arr029ee7f0[g].v0;
    tex_v[2] = g_arr029ee7f0[g].v1;
    tex_v[3] = g_arr029ee7f0[g].v1;
    for (j = 0; j < NuLgtArcLaserCnt; ++j) {
      if ((i32)e->k9 != g) {
        continue;
      }
      vertices[4].x = e->a.x;
      vertices[4].y = e->a.y;
      vertices[4].z = e->a.z;
      vertices[4].w = 1.0f;
      NuVec4MtxTransformVU0(&vertices[4], &vertices[4], &g_unk009a70d0);
      vertices[5].x = e->b.x;
      vertices[5].y = e->b.y;
      vertices[5].z = e->b.z;
      vertices[5].w = 1.0f;
      NuVec4MtxTransformVU0(&vertices[5], &vertices[5], &g_unk009a70d0);
      if (!(vertices[4].w >= 0.5f) && !(vertices[5].w >= 0.5f)) {
        continue;
      }
      if (vertices[4].w < 0.5f) {
        vertices[6].x = (e->a.x - e->b.x) * (vertices[5].w - 0.5) /
                            (vertices[5].w - vertices[4].w) +
                        e->b.x;
        vertices[6].y = (e->a.y - e->b.y) * (vertices[5].w - 0.5) /
                            (vertices[5].w - vertices[4].w) +
                        e->b.y;
        vertices[6].z = (e->a.z - e->b.z) * (vertices[5].w - 0.5) /
                            (vertices[5].w - vertices[4].w) +
                        e->b.z;
      } else {
        vertices[6].x = e->a.x;
        vertices[6].y = e->a.y;
        vertices[6].z = e->a.z;
      }
      vertices[6].w = 1.0f;
      width_scale =
          NuFsqrt((vertices[6].x - e->b.x) * (vertices[6].x - e->b.x) +
                  (vertices[6].y - e->b.y) * (vertices[6].y - e->b.y) +
                  (vertices[6].z - e->b.z) * (vertices[6].z - e->b.z));
      if (vertices[5].w < 0.5f) {
        vertices[7].x = (e->b.x - e->a.x) * (vertices[4].w - 0.5) /
                            (vertices[4].w - vertices[5].w) +
                        e->a.x;
        vertices[7].y = (e->b.y - e->a.y) * (vertices[4].w - 0.5) /
                            (vertices[4].w - vertices[5].w) +
                        e->a.y;
        vertices[7].z = (e->b.z - e->a.z) * (vertices[4].w - 0.5) /
                            (vertices[4].w - vertices[5].w) +
                        e->a.z;
      } else {
        vertices[7].x = e->b.x;
        vertices[7].y = e->b.y;
        vertices[7].z = e->b.z;
      }
      vertices[7].w = 1.0f;
      NuVec4MtxTransformVU0(&vertices[4], &vertices[6], &g_unk009a70d0);
      Unk_00691d80(&vertices[4], &vertices[4], 1.0f / vertices[4].w);
      NuVec4MtxTransformVU0(&vertices[5], &vertices[7], &g_unk009a70d0);
      Unk_00691d80(&vertices[5], &vertices[5], 1.0f / vertices[5].w);
      if (vertices[4].x < 0.0f && vertices[5].x < 0.0f) {
        continue;
      }
      if (vertices[4].x > (f32)PS2_REZ_W && vertices[5].x > (f32)PS2_REZ_W) {
        continue;
      }
      if (vertices[4].y < 0.0f && vertices[5].y < 0.0f) {
        continue;
      }
      if (vertices[4].y > (f32)PS2_REZ_H && vertices[5].y > (f32)PS2_REZ_H) {
        continue;
      }
      perpendicular.x = (vertices[5].y - vertices[4].y) * aspect;
      perpendicular.y = vertices[4].x - vertices[5].x;
      perpendicular.z = 0.0f;
      NuVecNorm(&perpendicular, &perpendicular);
      perpendicular.x = perpendicular.x * (aspect * (e->f4 * 200.0));
      perpendicular.y = (e->f4 * 200.0) * perpendicular.y;
      dx = vertices[7].x - vertices[6].x;
      vertices[7].x = dx;
      dy = vertices[7].y - vertices[6].y;
      vertices[7].y = dy;
      dz = vertices[7].z - vertices[6].z;
      vertices[7].z = dz;
      vertices[7].w -= vertices[6].w;
      length = (dx * dx + dy * dy + dz * dz);
      length = NuFsqrt(length);
      if (!(length > 0.0f)) {
        continue;
      }
      NUVEC4 *arc = &vertices[10];
      arc->x = e->c.x;
      arc->y = e->c.y;
      arc->z = e->c.z;
      width_scale = arc->x * arc->x + arc->y * arc->y + arc->z * arc->z;
      if (width_scale > 0.0f) {
        width_scale = e->f7 / NuFsqrt(width_scale);
      }
      arc->x *= width_scale;
      arc->y *= width_scale;
      arc->z *= width_scale;
      NuLgtSeed = e->rnd;
      length = e->f5 / length;
      if (length > 1.0f) {
        length = 1.0f;
      }
      tex_u[0] = tex_u[2] = g_arr029ee7f0[g].u0;
      tex_u[1] = tex_u[3] = g_arr029ee7f0[g].u1;
      vertices[4].x = vertices[6].x;
      vertices[4].y = vertices[6].y;
      vertices[4].z = vertices[6].z;
      vertices[4].w = 1.0f;
      NuVec4MtxTransformVU0(&vertices[4], &vertices[4], &g_unk009a70d0);
      width_scale = 1.0f / vertices[4].w;
      Unk_00691d80(&vertices[4], &vertices[4], width_scale);
      offset.x = width_scale * perpendicular.x;
      offset.y = width_scale * perpendicular.y;
      vertices[1].x = vertices[4].x - offset.x;
      vertices[1].y = vertices[4].y - offset.y;
      vertices[3].x = vertices[4].x + offset.x;
      vertices[3].y = vertices[4].y + offset.y;
      vertices[1].z = vertices[4].z;
      vertices[3].z = vertices[4].z;

      fraction = 0.0f;
      wobble_limit = 1.0 - 1.5 * length;
      while (fraction < 1.0f) {
        f32 width;
        next_fraction = fraction + length;
        if (next_fraction >= 1.0f) {
          vertices[5].x = vertices[7].x + vertices[6].x;
          vertices[5].y = vertices[7].y + vertices[6].y;
          vertices[5].z = vertices[7].z + vertices[6].z;
          tex_u[0] = tex_u[2] =
              g_arr029ee7f0[g].u1 +
              (1.0f - fraction) * (g_arr029ee7f0[g].u0 - g_arr029ee7f0[g].u1) /
                  length;
        } else {
          f32 bump = NuSinApprox((i32)(next_fraction * 32768.0));
          vertices[5].x =
              vertices[7].x * next_fraction + vertices[6].x + bump * arc->x;
          vertices[5].y =
              vertices[7].y * next_fraction + vertices[6].y + bump * arc->y;
          vertices[5].z =
              vertices[7].z * next_fraction + vertices[6].z + bump * arc->z;
        }
        vertices[5].w = 1.0f;
        NuVec4MtxTransformVU0(&vertices[5], &vertices[5], &g_unk009a70d0);
        width = 1.0f / vertices[5].w;
        Unk_00691d80(&vertices[5], &vertices[5], width);
        if (fraction < wobble_limit && NuLgtSeed != 0) {
          wobble_y = (f32)((NU_LGT_RAND() & 0xff) - 128);
          wobble_x = wobble_y * perpendicular.x * e->f6 * width;
          wobble_y = wobble_y * perpendicular.y * e->f6 * width;
        } else {
          wobble_y = wobble_x = 0.0f;
        }
        offset.x = width * perpendicular.x;
        offset.y = width * perpendicular.y;
        vertices[0].x = vertices[5].x - offset.x + wobble_x;
        vertices[0].y = vertices[5].y - offset.y + wobble_y;
        vertices[2].x = vertices[5].x + offset.x + wobble_x;
        vertices[2].y = vertices[5].y + offset.y + wobble_y;
        vertices[0].z = vertices[5].z;
        vertices[2].z = vertices[5].z;
        ++g_unk029dcd40;
        FUN_006ef3d0(0);
        FUN_006f5b20(13, 7, (struct PrimMtl *)(*(i32 *)g_arr029ee7f0));
        for (k = 0; k < 4; ++k) {
          NuPrim2DAddCLRInline(e->color);
          Unk029dcd34 *vertex = *g_unk029dcd34;
          vertex->u = tex_u[k];
          vertex->v = tex_v[k];
          NuPrim2DAddXYZ(vertices[k].x * ((f32)PS2_VREZ_W / PS2_REZ_W),
                         vertices[k].y * ((f32)PS2_VREZ_H / PS2_REZ_H),
                         vertices[k].z);
        }
        NuPrimFlushCount();
        i32 restore = g_unk00b0bab8[--g_unk029dcd40];
        FUN_006ef3d0(restore);
        vertices[1].x = vertices[0].x;
        vertices[1].y = vertices[0].y;
        vertices[3].x = vertices[2].x;
        vertices[3].y = vertices[2].y;
        vertices[1].z = vertices[0].z;
        vertices[3].z = vertices[2].z;
        fraction = (f32)next_fraction;
      }
    }
  }
  NuLgtSeed = saved_seed;
  g_unk029e6408 = NuLgtArcLaserCnt;
  NuLgtArcLaserCnt = 0;
  NuScratchRelease();
}
#undef e

// FUNCTION: LEGOBATMAN 0x00723da0
void NuLgtArcLaserEx(u8 t, NUVEC *a, NUVEC *b, NUVEC *c, f32 f4, f32 f5, f32 f6,
                     f32 f7, i32 colour, u32 k9) {
  i32 i;
  u32 red;
  u32 green;
  u32 blue;
  u32 alpha;
  u32 channel;
  u8 *bytes = (u8 *)&colour;

  channel = ((u32)colour >> 24) * 2;
  if (channel > 255) {
    channel = 255;
  }
  alpha = channel << 24;
  blue = bytes[2] * 2;
  if (blue > 255) {
    blue = 255;
  }
  green = ((u32)colour & 0xff00) * 2;
  if (green > 0xff00) {
    green = 0xff00;
  }
  red = (colour & 0xff) * 2;
  if (red > 255) {
    red = 255;
  }

  if (NuLgtArcLaserCnt >= 16) {
    return;
  }

  g_unk029e6520[NuLgtArcLaserCnt].t = t;
  g_unk029e6520[NuLgtArcLaserCnt].a = *a;
  g_unk029e6520[NuLgtArcLaserCnt].b = *b;
  g_unk029e6520[NuLgtArcLaserCnt].c = *c;
  g_unk029e6520[NuLgtArcLaserCnt].f4 = f4;
  g_unk029e6520[NuLgtArcLaserCnt].f5 = f5;
  g_unk029e6520[NuLgtArcLaserCnt].f6 = f6;
  g_unk029e6520[NuLgtArcLaserCnt].f7 = f7;
  g_unk029e6520[NuLgtArcLaserCnt].color = (red << 16) | green | blue | alpha;
  g_unk029e6520[NuLgtArcLaserCnt].k9 = k9;
  if ((NuLgtArcLaserFrame & 1) == 0 ||
      g_unk029e6520[NuLgtArcLaserCnt].rnd == 0) {
    g_unk029e6520[NuLgtArcLaserCnt].rnd =
        (NuLgtSeed = (NuLgtSeed * 0x24cd + 1) & 0xffff);
  }
  for (i = 0; i < 6; ++i) {
    NuLgtSeed = (NuLgtSeed * 0x24cd + 1) & 0xffff;
  }
  ++NuLgtArcLaserCnt;
}

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x00723f20
void NuLgtArcLaser(u8 type, NUVEC *start, NUVEC *end, NUVEC *bend, f32 width,
                   f32 segment_length, f32 wobble, f32 bend_amount,
                   i32 colour) {
  NuLgtArcLaserEx(type, start, end, bend, width, segment_length, wobble,
                  bend_amount, colour, 0);
}

// FUNCTION: LEGOBATMAN 0x00723f70
void Unk_00723f70(void) {}

// FUNCTION: LEGOBATMAN 0x00723f80
void Unk_00723f80(void) {}

// FUNCTION: LEGOBATMAN 0x00723f90
void Unk_00723f90(void) {}

// FUNCTION: LEGOBATMAN 0x00723fa0
i32 Unk_00723fa0(void) { return NuLgtLaserCnt + NuLgtArcLaserCnt > 0; }

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00723fc0
extern "C" u8 FUN_00723fc0(i32 minimum_unused, i32 maximum_unused, f32 value) {
  return (u8)MIN(255.0f, MAX(0.0f, value));
}

struct BloomParams7340f0 {
  u32 unk_0x00;
  f32 near_angle;           // 0x04
  f32 near_scale;           // 0x08
  f32 far_angle;            // 0x0c
  f32 far_scale;            // 0x10
  f32 intensity;            // 0x14
  i32 clear_screen;         // 0x18
  u32 unk_0x1c[3];          // 0x1c
  i32 directional;          // 0x28
  NUVEC direction;          // 0x2c
  f32 direction_near_angle; // 0x38
  f32 direction_far_scale;  // 0x3c
  f32 direction_far_angle;  // 0x40
  f32 direction_near_scale; // 0x44
  f32 direction_bias;       // 0x48
};

struct Mtl7340f0 {
  u8 pad0[0x74];
  i16 texture_id;
};
f32 NuPow(f32 x, f32 y);

struct RPV_PREFIX {
  u32 words[16];
};
extern "C" void RenderPostClearScreen(void);
// GLOBAL: LEGOBATMAN 0x029e6410
extern u8 g_unk029e6410[256];

// FUNCTION: LEGOBATMAN 0x007340f0
void FUN_007340f0(i32 rows, i32 cols, Mtl7340f0 *material,
                  i32 use_pixel_offsets, BloomParams7340f0 *parameters) {
  f32 inv_col = 1.0f / (cols - 1);
  f32 inv_row = 1.0f / (rows - 1);
  f32 x0 = (0.0f * inv_row) * 2.0f - 1.0f;
  f32 y0 = 0.0f * inv_col * 2.0f - 1.0f;
  f32 y_start = y0;
  f32 x1 = inv_row * 2.0f - 1.0f;
  f32 step_y = inv_col * 2.0f;
  f32 step_x = inv_row * 2.0f;
  f32 near_scale = parameters->near_scale * 128.0f;
  f32 far_scale = parameters->far_scale * 128.0f;
  f32 near_angle = parameters->near_angle / 180.0f;
  f32 far_angle = parameters->far_angle / 180.0f;
  f32 scale_delta = far_scale - near_scale;
  f32 angle_delta = far_angle - near_angle;
  RPV_PREFIX saved_prefix = RenderPostViewportPrefix;
  __declspec(align(16)) NUCAMERA camera;
  // GLOBAL: LEGOBATMAN 0x02a11964
  static f32 pixelOffsetX = 0;
  // GLOBAL: LEGOBATMAN 0x02a11960
  static f32 pixelOffsetY = 0;
  // GLOBAL: LEGOBATMAN 0x009a7834
  static i32 first = 1;
  // GLOBAL: LEGOBATMAN 0x02a1195c
  static f32 camFov = 0;
  // GLOBAL: LEGOBATMAN 0x02a11958
  static f32 adjacent = 0;
  // GLOBAL: LEGOBATMAN 0x02a11954
  static i32 row = 0;
  // GLOBAL: LEGOBATMAN 0x02a11950
  static i32 col = 0;
  RenderPostViewportReset();

  camera = global_camera;
  if (parameters->clear_screen != 0) {
    RenderPostClearScreen();
  }
  if (parameters->directional) {
    NuVecNorm(&parameters->direction, &parameters->direction);
  }

  if (use_pixel_offsets) {
    pixelOffsetX =
        0.5f / (f32)((NuTexDim734bd0 **)g_unk029f1884)[material->texture_id - 1]
                   ->width;
    pixelOffsetY =
        0.5f / (f32)((NuTexDim734bd0 **)g_unk029f1884)[material->texture_id - 1]
                   ->height;
  }

  if (first) {
    f32 half_fov;
    camFov = camera.fov;
    half_fov = camera.fov * 0.5f;
    f32 sine = NuSinApprox((i32)(half_fov * 10430.378f));
    adjacent =
        1.0f / (sine / NuSinApprox(0x4000 - (i32)(half_fov * -10430.378f)));
    first = 0;
  }
  if (camFov != camera.fov) {
    f32 half_fov = camera.fov * 0.5f;
    f32 sine = NuSinApprox((i32)(half_fov * 10430.378f));
    adjacent =
        1.0f / (sine / NuSinApprox(0x4000 - (i32)(half_fov * -10430.378f)));
    camera.fov = camFov;
  }
  camera.mtx.m30 = 0.0f;
  camera.mtx.m31 = 0.0f;
  camera.mtx.m32 = 0.0f;
  camera.mtx.m33 = 1.0f;

  g_unk029dcd40++;
  FUN_006ef3d0(1);
  for (row = 0; row < rows - 1; ++row) {
    const i32 strip_row = row > 0;
    FUN_006f5b20(13, 7, (PrimMtl *)material);
    for (col = 0; col < cols; ++col, y0 += step_y) {
      NUVEC4 direction;
      f32 brightness;
      const f32 direction_y = ((1.0f + y0) - 1.0f) * -camera.aspect;
      direction.x = (1.0f + x0) - 1.0f;
      direction.y = direction_y;
      direction.z = adjacent;
      NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
      direction.w = 1.0f;
      NuVecMtxTransform((nuvec_s *)&direction, (nuvec_s *)&direction,
                        &camera.mtx);
      NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
      direction.w = 1.0f;
      brightness = direction.y * 0.5 + 0.5;
      if (strip_row) {
        NuPrim2DAddCLRInline(((u32)g_unk029e6410[col] << 24) | 0x808080);
      } else {
        if (brightness <= near_angle) {
          brightness = parameters->intensity * near_scale;
        } else if (brightness >= far_angle) {
          brightness = parameters->intensity * far_scale;
        } else {
          brightness = ((brightness - near_angle) * scale_delta / angle_delta +
                        near_scale) *
                       parameters->intensity;
        }
        if (parameters->directional) {
          f32 dot = NuVecDot(&parameters->direction, (nuvec_s *)&direction);
          f32 angle = (i16)(0x4000 - NuASin(dot)) * 0.0054931640625;
          if (angle < parameters->direction_near_angle) {
            brightness += parameters->direction_far_scale * 128.0;
          } else if (!(angle > parameters->direction_far_angle)) {
            brightness +=
                ((1.0f -
                  (parameters->direction_bias == 1.0f
                       ? (angle - parameters->direction_near_angle) /
                             (parameters->direction_far_angle -
                              parameters->direction_near_angle)
                       : NuPow((angle - parameters->direction_near_angle) /
                                   (parameters->direction_far_angle -
                                    parameters->direction_near_angle),
                               parameters->direction_bias))) *
                     (parameters->direction_far_scale -
                      parameters->direction_near_scale) +
                 parameters->direction_near_scale) *
                128.0;
          }
        }
        NuPrim2DAddCLRInline(((u32)FUN_00723fc0(0, 255, brightness) << 24) |
                             0x808080);
      }
      NuPrim2DAddUVInline((f32)row * inv_row + pixelOffsetX,
                          ((f32)col * inv_col + pixelOffsetY) * 0.9f);
      NuPrim2DAddXYZ(x0, y0 * -1.0f, 0.0f);

      direction.x = (1.0f + x1) - 1.0f;
      direction.y = direction_y;
      direction.z = adjacent;
      NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
      direction.w = 1.0f;
      NuVecMtxTransform((nuvec_s *)&direction, (nuvec_s *)&direction,
                        &camera.mtx);
      NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
      direction.w = 1.0f;
      brightness = direction.y * 0.5 + 0.5;
      if (brightness <= near_angle) {
        brightness = parameters->intensity * near_scale;
      } else if (brightness >= far_angle) {
        brightness = parameters->intensity * far_scale;
      } else {
        brightness = ((brightness - near_angle) * scale_delta / angle_delta +
                      near_scale) *
                     parameters->intensity;
      }
      if (parameters->directional) {
        f32 dot = NuVecDot(&parameters->direction, (nuvec_s *)&direction);
        f32 angle = (i16)(0x4000 - NuASin(dot)) * 0.0054931640625;
        if (angle < parameters->direction_near_angle) {
          brightness += parameters->direction_far_scale * 128.0;
        } else if (!(angle > parameters->direction_far_angle)) {
          brightness +=
              ((1.0f - (parameters->direction_bias == 1.0f
                            ? (angle - parameters->direction_near_angle) /
                                  (parameters->direction_far_angle -
                                   parameters->direction_near_angle)
                            : NuPow((angle - parameters->direction_near_angle) /
                                        (parameters->direction_far_angle -
                                         parameters->direction_near_angle),
                                    parameters->direction_bias))) *
                   (parameters->direction_far_scale -
                    parameters->direction_near_scale) +
               parameters->direction_near_scale) *
              128.0;
        }
      }
      g_unk029e6410[col] =
          (u8)(MAX(0.0f, brightness) > 255.0f ? 255.0f : MAX(0.0f, brightness));
      NuPrim2DAddCLRInline(((u32)g_unk029e6410[col] << 24) | 0x808080);
      NuPrim2DAddUVInline((f32)(row + 1) * inv_row + pixelOffsetX,
                          ((f32)col * inv_col + pixelOffsetY) * 0.9f);
      NuPrim2DAddXYZ(x1, y0 * -1.0f, 0.0f);
    }
    NuPrimFlushCount();
    y0 = y_start;
    x0 += step_x;
    x1 += step_x;
  }
  i32 restore_mode = g_unk00b0bab8[--g_unk029dcd40];
  FUN_006ef3d0(restore_mode);
  RenderPostViewportPrefix = saved_prefix;
}

// FUNCTION: LEGOBATMAN 0x00724040
extern "C" void RenderPostClearScreen(void) {
  i32 restore_mode;
  Unk029dcd34 *vertex;
  ++g_unk029dcd40;
  FUN_006ef3d0(1);
  FUN_006f5b20(13, 7, NULL);
  NuPrim2DAddCLR(0x80000000);
  vertex = *g_unk029dcd34;
  vertex->u = 0.0f;
  vertex->v = 0.0f;
  NuPrim2DAddXYZ(-1.0f, -1.0f, 0.0f);
  NuPrim2DAddCLR(0x80000000);
  vertex = *g_unk029dcd34;
  vertex->u = 1.0f;
  vertex->v = 0.0f;
  NuPrim2DAddXYZ(1.0f, -1.0f, 0.0f);
  NuPrim2DAddCLR(0x80000000);
  vertex = *g_unk029dcd34;
  vertex->u = 0.0f;
  vertex->v = 1.0f;
  NuPrim2DAddXYZ(-1.0f, 1.0f, 0.0f);
  NuPrim2DAddCLR(0x80000000);
  vertex = *g_unk029dcd34;
  vertex->u = 1.0f;
  vertex->v = 1.0f;
  NuPrim2DAddXYZ(1.0f, 1.0f, 0.0f);
  NuPrimFlushCount();
  restore_mode = g_unk00b0bab8[g_unk029dcd40 - 1];
  --g_unk029dcd40;
  FUN_006ef3d0(restore_mode);
}

#include "nu3d/nucamera.h"

struct NU_POST_BLOOM_PARAMETERS { // size 0x54
  i32 enabled;                    // 0x00
  f32 near_angle;                 // 0x04
  f32 near_scale;                 // 0x08
  f32 far_angle;                  // 0x0c
  f32 far_scale;                  // 0x10
  f32 intensity;                  // 0x14
  i32 clear_screen;               // 0x18
  f32 blur_iterations;            // 0x1c
  f32 blend;                      // 0x20
  f32 threshold;                  // 0x24
  i32 directional;                // 0x28
  NUVEC direction;                // 0x2c
  f32 direction_near_angle;       // 0x38
  f32 direction_far_scale;        // 0x3c
  f32 direction_far_angle;        // 0x40
  f32 direction_near_scale;       // 0x44
  f32 direction_bias;             // 0x48
  f32 unknown_4c;                 // 0x4c
  f32 unknown_50;                 // 0x50
};

// GLOBAL: LEGOBATMAN 0x029f3d20
extern "C" NUCAMERA global_camera;
f32 NuVecDot(nuvec_s *a, nuvec_s *b);
i16 NuASin(f32 sin);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00724140
void DrawAlphaGrid(i32 rows, i32 cols, NU_POST_BLOOM_PARAMETERS *parameters) {
  f32 inv_col = 1.0f / (cols - 1);
  f32 inv_row = 1.0f / (rows - 1);
  f32 x0 = 0.0f * inv_row * 2.0f - 1.0f;
  f32 y0 = 2.0f * (0.0f * inv_col) - 1.0f;
  f32 y_start = y0;
  f32 x1 = inv_row * 2.0f - 1.0f;
  f32 y1 = inv_col * 2.0f - 1.0f;
  f32 y_next = y1;
  f32 step_y = 2.0f * inv_col;
  f32 step_x = 2.0f * inv_row;
  f32 near_scale = 128.0f * parameters->near_scale;
  f32 far_scale = parameters->far_scale * 128.0f;
  f32 near_angle = parameters->near_angle / 180.0f;
  f32 far_angle = parameters->far_angle / 180.0f;
  f32 angle_delta = far_angle - near_angle;
  __declspec(align(16)) NUVEC4 direction;
  f32 scale_delta = far_scale - near_scale;
  NUCAMERA camera;
  f32 brightness;
  f32 half_fov;
  // GLOBAL: LEGOBATMAN 0x009a7798
  static i32 first = 1;
  // GLOBAL: LEGOBATMAN 0x02a10c5c
  static f32 saved_fov = 0;
  // GLOBAL: LEGOBATMAN 0x02a10c58
  static f32 adjacent = 0;
  // GLOBAL: LEGOBATMAN 0x02a10c54
  static i32 row = 0;
  // GLOBAL: LEGOBATMAN 0x02a10c50
  static i32 col = 0;
  camera = global_camera;
  if (first) {
    saved_fov = camera.fov;
    half_fov = saved_fov * 0.5f;
    f32 sine = NuSinApprox((i32)(half_fov * 10430.378f));
    adjacent =
        1.0f / (sine / NuSinApprox(0x4000 - (i32)(half_fov * -10430.378f)));
    first = 0;
  }
  if (saved_fov != camera.fov) {
    half_fov = camera.fov * 0.5f;
    f32 sine = NuSinApprox((i32)(half_fov * 10430.378f));
    adjacent =
        1.0f / (sine / NuSinApprox(0x4000 - (i32)(half_fov * -10430.378f)));
    // The original writes the saved FOV back into this camera copy.
    camera.fov = saved_fov;
  }
  camera.mtx.m30 = 0.0f;
  camera.mtx.m31 = 0.0f;
  camera.mtx.m32 = 0.0f;
  camera.mtx.m33 = 1.0f;
  ++g_unk029dcd40;
  FUN_006ef3d0(1);
  for (row = 0; row < rows - 1; ++row) {
    FUN_006f5b20(14, 5, NULL);
    for (col = 0; col < cols; ++col) {
      {
        u32 colour;
        direction.x = x0;
        direction.y = -y0 * camera.aspect;
        direction.z = adjacent;
        NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
        direction.w = 1.0f;
        NuVecMtxTransform((nuvec_s *)&direction, (nuvec_s *)&direction,
                          &camera.mtx);
        NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
        direction.w = 1.0f;
        brightness = direction.y * 0.5f + 0.5f;
        if (brightness <= near_angle) {
          brightness = near_scale * parameters->intensity;
        } else if (brightness >= far_angle) {
          brightness = far_scale * parameters->intensity;
        } else {
          brightness = ((brightness - near_angle) * scale_delta / angle_delta +
                        near_scale) *
                       parameters->intensity;
        }
        if (parameters->directional) {
          f32 dot = NuVecDot(&parameters->direction, (nuvec_s *)&direction);
          f32 angle = (i16)(0x4000 - NuASin(dot)) * 0.005493164f;
          if (angle < parameters->direction_near_angle) {
            brightness += 128.0f * parameters->direction_far_scale;
          } else if (!(angle > parameters->direction_far_angle)) {
            brightness +=
                128.0f *
                ((1.0f - NuPow((angle - parameters->direction_near_angle) /
                                   (parameters->direction_far_angle -
                                    parameters->direction_near_angle),
                               parameters->direction_bias)) *
                     (parameters->direction_far_scale -
                      parameters->direction_near_scale) +
                 parameters->direction_near_scale);
          }
        }
        colour = ((u32)(u8)MIN(255.0f, MAX(0.0f, brightness)) << 16) |
                 ((u32)(u8)MIN(255.0f, MAX(0.0f, brightness)) << 8) |
                 (u32)(u8)MIN(255.0f, MAX(0.0f, brightness)) | ((u32)128 << 24);
        NuPrim2DAddCLRInline(colour);
        NuPrim2DAddXYZ(x0, y0 * -1.0f, 0.0f);
      }
      {
        u32 colour;
        direction.x = x1;
        direction.y = -y0 * camera.aspect;
        direction.z = adjacent;
        NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
        direction.w = 1.0f;
        NuVecMtxTransform((nuvec_s *)&direction, (nuvec_s *)&direction,
                          &camera.mtx);
        NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
        direction.w = 1.0f;
        brightness = direction.y * 0.5f + 0.5f;
        if (brightness <= near_angle) {
          brightness = near_scale * parameters->intensity;
        } else if (brightness >= far_angle) {
          brightness = far_scale * parameters->intensity;
        } else {
          brightness = ((brightness - near_angle) * scale_delta / angle_delta +
                        near_scale) *
                       parameters->intensity;
        }
        if (parameters->directional) {
          f32 dot = NuVecDot(&parameters->direction, (nuvec_s *)&direction);
          f32 angle = (i16)(0x4000 - NuASin(dot)) * 0.005493164f;
          if (angle < parameters->direction_near_angle) {
            brightness += 128.0f * parameters->direction_far_scale;
          } else if (!(angle > parameters->direction_far_angle)) {
            brightness +=
                128.0f *
                ((1.0f - NuPow((angle - parameters->direction_near_angle) /
                                   (parameters->direction_far_angle -
                                    parameters->direction_near_angle),
                               parameters->direction_bias)) *
                     (parameters->direction_far_scale -
                      parameters->direction_near_scale) +
                 parameters->direction_near_scale);
          }
        }
        colour = ((u32)(u8)MIN(255.0f, MAX(0.0f, brightness)) << 16) |
                 ((u32)(u8)MIN(255.0f, MAX(0.0f, brightness)) << 8) |
                 (u32)(u8)MIN(255.0f, MAX(0.0f, brightness)) | ((u32)128 << 24);
        NuPrim2DAddCLRInline(colour);
        NuPrim2DAddXYZ(x1, y0 * -1.0f, 0.0f);
      }
      if (col != cols - 1) {
        {
          u32 colour;
          direction.x = x0;
          direction.y = -y0 * camera.aspect;
          direction.z = adjacent;
          NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
          direction.w = 1.0f;
          NuVecMtxTransform((nuvec_s *)&direction, (nuvec_s *)&direction,
                            &camera.mtx);
          NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
          direction.w = 1.0f;
          brightness = direction.y * 0.5f + 0.5f;
          if (brightness <= near_angle) {
            brightness = near_scale * parameters->intensity;
          } else if (brightness >= far_angle) {
            brightness = far_scale * parameters->intensity;
          } else {
            brightness =
                ((brightness - near_angle) * scale_delta / angle_delta +
                 near_scale) *
                parameters->intensity;
          }
          if (parameters->directional) {
            f32 dot = NuVecDot(&parameters->direction, (nuvec_s *)&direction);
            f32 angle = (i16)(0x4000 - NuASin(dot)) * 0.005493164f;
            if (angle < parameters->direction_near_angle) {
              brightness += 128.0f * parameters->direction_far_scale;
            } else if (!(angle > parameters->direction_far_angle)) {
              brightness +=
                  128.0f *
                  ((1.0f - NuPow((angle - parameters->direction_near_angle) /
                                     (parameters->direction_far_angle -
                                      parameters->direction_near_angle),
                                 parameters->direction_bias)) *
                       (parameters->direction_far_scale -
                        parameters->direction_near_scale) +
                   parameters->direction_near_scale);
            }
          }
          {
            const u8 component = FUN_00723fc0(0, 255, brightness);
            colour = (component | (component << 8) | (component << 16) |
                      ((u32)128 << 24));
          }
          NuPrim2DAddCLRInline(colour);
          NuPrim2DAddXYZ(x0, y0 * -1.0f, 0.0f);
        }
        {
          u32 colour;
          direction.x = x0;
          direction.y = -y1 * camera.aspect;
          direction.z = adjacent;
          NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
          direction.w = 1.0f;
          NuVecMtxTransform((nuvec_s *)&direction, (nuvec_s *)&direction,
                            &camera.mtx);
          NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
          direction.w = 1.0f;
          brightness = direction.y * 0.5f + 0.5f;
          if (brightness <= near_angle) {
            brightness = near_scale * parameters->intensity;
          } else if (brightness >= far_angle) {
            brightness = far_scale * parameters->intensity;
          } else {
            brightness =
                ((brightness - near_angle) * scale_delta / angle_delta +
                 near_scale) *
                parameters->intensity;
          }
          if (parameters->directional) {
            f32 dot = NuVecDot(&parameters->direction, (nuvec_s *)&direction);
            f32 angle = (i16)(0x4000 - NuASin(dot)) * 0.005493164f;
            if (angle < parameters->direction_near_angle) {
              brightness += 128.0f * parameters->direction_far_scale;
            } else if (!(angle > parameters->direction_far_angle)) {
              brightness +=
                  128.0f *
                  ((1.0f - NuPow((angle - parameters->direction_near_angle) /
                                     (parameters->direction_far_angle -
                                      parameters->direction_near_angle),
                                 parameters->direction_bias)) *
                       (parameters->direction_far_scale -
                        parameters->direction_near_scale) +
                   parameters->direction_near_scale);
            }
          }
          {
            const u8 component = FUN_00723fc0(0, 255, brightness);
            colour = (component | (component << 8) | (component << 16) |
                      ((u32)128 << 24));
          }
          NuPrim2DAddCLRInline(colour);
          NuPrim2DAddXYZ(x0, y1 * -1.0f, 0.0f);
        }
        {
          u32 colour;
          direction.x = x1;
          direction.y = -y0 * camera.aspect;
          direction.z = adjacent;
          NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
          direction.w = 1.0f;
          NuVecMtxTransform((nuvec_s *)&direction, (nuvec_s *)&direction,
                            &camera.mtx);
          NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
          direction.w = 1.0f;
          brightness = direction.y * 0.5f + 0.5f;
          if (brightness <= near_angle) {
            brightness = near_scale * parameters->intensity;
          } else if (brightness >= far_angle) {
            brightness = far_scale * parameters->intensity;
          } else {
            brightness =
                ((brightness - near_angle) * scale_delta / angle_delta +
                 near_scale) *
                parameters->intensity;
          }
          if (parameters->directional) {
            f32 dot = NuVecDot(&parameters->direction, (nuvec_s *)&direction);
            f32 angle = (i16)(0x4000 - NuASin(dot)) * 0.005493164f;
            if (angle < parameters->direction_near_angle) {
              brightness += 128.0f * parameters->direction_far_scale;
            } else if (!(angle > parameters->direction_far_angle)) {
              brightness +=
                  128.0f *
                  ((1.0f - NuPow((angle - parameters->direction_near_angle) /
                                     (parameters->direction_far_angle -
                                      parameters->direction_near_angle),
                                 parameters->direction_bias)) *
                       (parameters->direction_far_scale -
                        parameters->direction_near_scale) +
                   parameters->direction_near_scale);
            }
          }
          {
            const u8 component = FUN_00723fc0(0, 255, brightness);
            colour = (component | (component << 8) | (component << 16) |
                      ((u32)128 << 24));
          }
          NuPrim2DAddCLRInline(colour);
          NuPrim2DAddXYZ(x1, y0 * -1.0f, 0.0f);
        }
        {
          u32 colour;
          direction.x = x1;
          direction.y = -y1 * camera.aspect;
          direction.z = adjacent;
          NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
          direction.w = 1.0f;
          NuVecMtxTransform((nuvec_s *)&direction, (nuvec_s *)&direction,
                            &camera.mtx);
          NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
          direction.w = 1.0f;
          brightness = direction.y * 0.5f + 0.5f;
          if (brightness <= near_angle) {
            brightness = near_scale * parameters->intensity;
          } else if (brightness >= far_angle) {
            brightness = far_scale * parameters->intensity;
          } else {
            brightness =
                ((brightness - near_angle) * scale_delta / angle_delta +
                 near_scale) *
                parameters->intensity;
          }
          if (parameters->directional) {
            f32 dot = NuVecDot(&parameters->direction, (nuvec_s *)&direction);
            f32 angle = (i16)(0x4000 - NuASin(dot)) * 0.005493164f;
            if (angle < parameters->direction_near_angle) {
              brightness += 128.0f * parameters->direction_far_scale;
            } else if (!(angle > parameters->direction_far_angle)) {
              brightness +=
                  128.0f *
                  ((1.0f - NuPow((angle - parameters->direction_near_angle) /
                                     (parameters->direction_far_angle -
                                      parameters->direction_near_angle),
                                 parameters->direction_bias)) *
                       (parameters->direction_far_scale -
                        parameters->direction_near_scale) +
                   parameters->direction_near_scale);
            }
          }
          {
            const u8 component = FUN_00723fc0(0, 255, brightness);
            colour = (component | (component << 8) | (component << 16) |
                      ((u32)128 << 24));
          }
          NuPrim2DAddCLRInline(colour);
          NuPrim2DAddXYZ(x1, y1 * -1.0f, 0.0f);
        }
        {
          u32 colour;
          direction.x = x1;
          direction.y = -y0 * camera.aspect;
          direction.z = adjacent;
          NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
          direction.w = 1.0f;
          NuVecMtxTransform((nuvec_s *)&direction, (nuvec_s *)&direction,
                            &camera.mtx);
          NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
          direction.w = 1.0f;
          brightness = direction.y * 0.5f + 0.5f;
          if (brightness <= near_angle) {
            brightness = near_scale * parameters->intensity;
          } else if (brightness >= far_angle) {
            brightness = far_scale * parameters->intensity;
          } else {
            brightness =
                ((brightness - near_angle) * scale_delta / angle_delta +
                 near_scale) *
                parameters->intensity;
          }
          if (parameters->directional) {
            f32 dot = NuVecDot(&parameters->direction, (nuvec_s *)&direction);
            f32 angle = (i16)(0x4000 - NuASin(dot)) * 0.005493164f;
            if (angle < parameters->direction_near_angle) {
              brightness += 128.0f * parameters->direction_far_scale;
            } else if (!(angle > parameters->direction_far_angle)) {
              brightness +=
                  128.0f *
                  ((1.0f - NuPow((angle - parameters->direction_near_angle) /
                                     (parameters->direction_far_angle -
                                      parameters->direction_near_angle),
                                 parameters->direction_bias)) *
                       (parameters->direction_far_scale -
                        parameters->direction_near_scale) +
                   parameters->direction_near_scale);
            }
          }
          {
            const u8 component = FUN_00723fc0(0, 255, brightness);
            colour = (component | (component << 8) | (component << 16) |
                      ((u32)128 << 24));
          }
          NuPrim2DAddCLRInline(colour);
          NuPrim2DAddXYZ(x1, y0 * -1.0f, 0.0f);
        }
        {
          u32 colour;
          direction.x = x0;
          direction.y = -y1 * camera.aspect;
          direction.z = adjacent;
          NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
          direction.w = 1.0f;
          NuVecMtxTransform((nuvec_s *)&direction, (nuvec_s *)&direction,
                            &camera.mtx);
          NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
          direction.w = 1.0f;
          brightness = direction.y * 0.5f + 0.5f;
          if (brightness <= near_angle) {
            brightness = near_scale * parameters->intensity;
          } else if (brightness >= far_angle) {
            brightness = far_scale * parameters->intensity;
          } else {
            brightness =
                ((brightness - near_angle) * scale_delta / angle_delta +
                 near_scale) *
                parameters->intensity;
          }
          if (parameters->directional) {
            f32 dot = NuVecDot(&parameters->direction, (nuvec_s *)&direction);
            f32 angle = (i16)(0x4000 - NuASin(dot)) * 0.005493164f;
            if (angle < parameters->direction_near_angle) {
              brightness += 128.0f * parameters->direction_far_scale;
            } else if (!(angle > parameters->direction_far_angle)) {
              brightness +=
                  128.0f *
                  ((1.0f - NuPow((angle - parameters->direction_near_angle) /
                                     (parameters->direction_far_angle -
                                      parameters->direction_near_angle),
                                 parameters->direction_bias)) *
                       (parameters->direction_far_scale -
                        parameters->direction_near_scale) +
                   parameters->direction_near_scale);
            }
          }
          {
            const u8 component = FUN_00723fc0(0, 255, brightness);
            colour = (component | (component << 8) | (component << 16) |
                      ((u32)128 << 24));
          }
          NuPrim2DAddCLRInline(colour);
          NuPrim2DAddXYZ(x0, y1 * -1.0f, 0.0f);
        }
      }
      y0 += step_y;
      y1 += step_y;
    }
    NuPrimFlushCount();
    y0 = y_start;
    y1 = y_next;
    x0 += step_x;
    x1 += step_x;
  }
  --g_unk029dcd40;
  FUN_006ef3d0(g_unk00b0bab8[g_unk029dcd40]);
}

extern u32 g_unk029f4638;
// GLOBAL: LEGOBATMAN 0x029e3c58
extern u32 *g_unk029e3c58;
// GLOBAL: LEGOBATMAN 0x029ee870
extern i32 *g_unk029ee870;

// FUNCTION: LEGOBATMAN 0x00725880
void FUN_00725880(u32 *cursor, i32 unused) {
  g_unk029f4638 = (*cursor + 3) & ~3;
  *cursor = ((*cursor + 3) & ~3) + 0x3d860;
  (*(u32 *)&g_unk029e3c58) = (*cursor + 3) & ~3;
  *cursor = ((*cursor + 3) & ~3) + 0x7d0;
  (*(void **)&g_unk029ee870) = (void *)((*cursor + 3) & ~3);
  *cursor = ((*cursor + 3) & ~3) + 0x7d0;
  memset((*(void **)&g_unk029ee870), 0, 0x7d0);
}

struct Unk726b80Vtx {
  f32 x, y, z;
};
// GLOBAL: LEGOBATMAN 0x029f4634
extern i32 g_unk029f4634;
// GLOBAL: LEGOBATMAN 0x029f463c
extern u32 g_unk029f463c;
// GLOBAL: LEGOBATMAN 0x029f1968
extern NUVEC g_NumtlUnk_29f1968[8];
// GLOBAL: LEGOBATMAN 0x029f2b14
extern i32 g_unk029f2b14;

static f32 Unk726b80Fdiv(f32 a, f32 b) {
  if (a == 0.0f || b == 0.0f)
    return 0.0f;
  return a / b;
}

extern "C" void NuVecCross(nuvec_s *out, const nuvec_s *left,
                           const nuvec_s *right);

struct Unk7258f0Cyl {
  f32 centre[3];
  f32 axis[3];
  f32 side[3];
  f32 unk24;
  f32 up[3];
};

// FUNCTION: LEGOBATMAN 0x007258f0
void FUN_007258f0(Unk7258f0Cyl *cylinder, NUMTX *matrix, NUVEC *offset) {
  NUVEC axis[8];
  u32 count = g_unk029f463c;
  NUVEC4 v[32];
  NUVEC4 centre;
  NUVEC length;
  NUVEC perp;
  f32 scale;
  f32 inv_length;
  f32 dot2;
  i32 i;

  if (*(u8 *)cylinder & 1) {
    if (count < 250) {
      ((u32 *)(*(u32 *)&g_unk029e3c58))[g_unk029f463c] = g_unk029f4634;
      ((u32 *)(*(void **)&g_unk029ee870))[g_unk029f463c] = 10;
      g_unk029f463c++;
    }
    v[4].x = cylinder->centre[0];
    v[4].y = cylinder->centre[1];
    v[4].z = cylinder->centre[2];
    v[4].w = 1.0f;
    NuVec4MtxTransformVU0(&centre, &v[4], matrix);
    v[0].x = cylinder->axis[0] + cylinder->centre[0];
    v[0].y = cylinder->axis[1] + cylinder->centre[1];
    v[0].z = cylinder->axis[2] + cylinder->centre[2];
    v[0].w = 1.0f;
    NuVec4MtxTransformVU0(&v[0], &v[0], matrix);
    axis[0].x = v[0].x - centre.x;
    axis[0].y = v[0].y - centre.y;
    axis[0].z = v[0].z - centre.z;
    v[1].x = cylinder->side[0] + cylinder->centre[0];
    v[1].y = cylinder->side[1] + cylinder->centre[1];
    v[1].z = cylinder->side[2] + cylinder->centre[2];
    v[1].w = 1.0f;
    NuVec4MtxTransformVU0(&v[1], &v[1], matrix);
    axis[1].x = v[1].x - centre.x;
    axis[1].y = v[1].y - centre.y;
    axis[1].z = v[1].z - centre.z;
    v[2].x = cylinder->up[0] + cylinder->centre[0];
    v[2].y = cylinder->up[1] + cylinder->centre[1];
    v[2].z = cylinder->up[2] + cylinder->centre[2];
    v[2].w = 1.0f;
    NuVec4MtxTransformVU0(&v[2], &v[2], matrix);
    axis[2].x = v[2].x - centre.x;
    axis[2].y = v[2].y - centre.y;
    axis[2].z = v[2].z - centre.z;
    length.x = axis[0].x;
    length.y = axis[0].y;
    length.z = axis[0].z;
    NuVecCross(&perp, &axis[0], offset);
    scale = perp.x * perp.x + perp.y * perp.y + perp.z * perp.z;
    if (scale > 0.0f) {
      scale = Unk726b80Fdiv(1.0f, NuFsqrt(scale));
    }
    perp.x *= scale;
    perp.y *= scale;
    perp.z *= scale;
    inv_length =
        length.x * length.x + length.y * length.y + length.z * length.z;
    if (inv_length > 0.0f) {
      inv_length = Unk726b80Fdiv(1.0f, NuFsqrt(inv_length));
    } else {
      inv_length = 0.0f;
    }
    scale = perp.x * axis[1].x + perp.y * axis[1].y + perp.z * axis[1].z;
    dot2 = perp.x * axis[2].x + perp.y * axis[2].y + perp.z * axis[2].z;
    dot2 = dot2 * dot2 + scale * scale;
    scale = NuFsqrt(dot2);
    for (i = 0; i < 10; i++) {
      g_unk029f2b14 += 2;
      switch (i) {
      case 0:
        v[0].x = perp.x * scale + length.x;
        v[0].y = perp.y * scale + length.y;
        v[0].z = perp.z * scale + length.z;
        v[1].x = perp.x * scale - length.x;
        v[1].y = perp.y * scale - length.y;
        v[1].z = perp.z * scale - length.z;
        break;
      case 1:
        v[0].x = perp.x * scale - length.x;
        v[0].y = perp.y * scale - length.y;
        v[0].z = perp.z * scale - length.z;
        v[1].x = perp.x * scale * 0.707f - length.x -
                 inv_length * length.x * scale * 0.707f;
        v[1].y = perp.y * scale * 0.707f - length.y -
                 inv_length * length.y * scale * 0.707f;
        v[1].z = perp.z * scale * 0.707f - length.z -
                 inv_length * length.z * scale * 0.707f;
        break;
      case 2:
        v[0].x = perp.x * scale * 0.707f - length.x -
                 inv_length * length.x * scale * 0.707f;
        v[0].y = perp.y * scale * 0.707f - length.y -
                 inv_length * length.y * scale * 0.707f;
        v[0].z = perp.z * scale * 0.707f - length.z -
                 inv_length * length.z * scale * 0.707f;
        v[1].x = -length.x - scale * length.x * inv_length;
        v[1].y = -length.y - scale * length.y * inv_length;
        v[1].z = -length.z - scale * length.z * inv_length;
        break;
      case 3:
        v[0].x = -length.x - scale * length.x * inv_length;
        v[0].y = -length.y - scale * length.y * inv_length;
        v[0].z = -length.z - scale * length.z * inv_length;
        v[1].x = -length.x - perp.x * scale * 0.707f -
                 inv_length * length.x * scale * 0.707f;
        v[1].y = -length.y - perp.y * scale * 0.707f -
                 inv_length * length.y * scale * 0.707f;
        v[1].z = -length.z - perp.z * scale * 0.707f -
                 inv_length * length.z * scale * 0.707f;
        break;
      case 4:
        v[0].x = -length.x - perp.x * scale * 0.707f -
                 inv_length * length.x * scale * 0.707f;
        v[0].y = -length.y - perp.y * scale * 0.707f -
                 inv_length * length.y * scale * 0.707f;
        v[0].z = -length.z - perp.z * scale * 0.707f -
                 inv_length * length.z * scale * 0.707f;
        v[1].x = -length.x - perp.x * scale;
        v[1].y = -length.y - perp.y * scale;
        v[1].z = -length.z - perp.z * scale;
        break;
      case 5:
        v[0].x = -length.x - perp.x * scale;
        v[0].y = -length.y - perp.y * scale;
        v[0].z = -length.z - perp.z * scale;
        v[1].x = length.x - perp.x * scale;
        v[1].y = length.y - perp.y * scale;
        v[1].z = length.z - perp.z * scale;
        break;
      case 6:
        v[0].x = length.x - perp.x * scale;
        v[0].y = length.y - perp.y * scale;
        v[0].z = length.z - perp.z * scale;
        v[1].x = length.x - perp.x * scale * 0.707f +
                 scale * length.x * inv_length * 0.707f;
        v[1].y = length.y - perp.y * scale * 0.707f +
                 scale * length.y * inv_length * 0.707f;
        v[1].z = length.z - perp.z * scale * 0.707f +
                 scale * length.z * inv_length * 0.707f;
        break;
      case 7:
        v[0].x = length.x - perp.x * scale * 0.707f +
                 scale * length.x * inv_length * 0.707f;
        v[0].y = length.y - perp.y * scale * 0.707f +
                 scale * length.y * inv_length * 0.707f;
        v[0].z = length.z - perp.z * scale * 0.707f +
                 scale * length.z * inv_length * 0.707f;
        v[1].x = length.x + scale * length.x * inv_length;
        v[1].y = length.y + scale * length.y * inv_length;
        v[1].z = length.z + scale * length.z * inv_length;
        break;
      case 8:
        v[0].x = length.x + scale * length.x * inv_length;
        v[0].y = length.y + scale * length.y * inv_length;
        v[0].z = length.z + scale * length.z * inv_length;
        v[1].x = perp.x * scale * 0.707f + length.x +
                 scale * length.x * inv_length * 0.707f;
        v[1].y = perp.y * scale * 0.707f + length.y +
                 scale * length.y * inv_length * 0.707f;
        v[1].z = perp.z * scale * 0.707f + length.z +
                 scale * length.z * inv_length * 0.707f;
        break;
      case 9:
        v[0].x = perp.x * scale * 0.707f + length.x +
                 scale * length.x * inv_length * 0.707f;
        v[0].y = perp.y * scale * 0.707f + length.y +
                 scale * length.y * inv_length * 0.707f;
        v[0].z = perp.z * scale * 0.707f + length.z +
                 scale * length.z * inv_length * 0.707f;
        v[1].x = length.x + perp.x * scale;
        v[1].y = length.y + perp.y * scale;
        v[1].z = length.z + perp.z * scale;
        break;
      }
      v[0].x += centre.x;
      v[0].y += centre.y;
      v[0].z += centre.z;
      v[1].x += centre.x;
      v[1].y += centre.y;
      v[1].z += centre.z;
      v[2].x = v[0].x + offset->x * 5.0;
      v[2].y = v[0].y + offset->y * 5.0;
      v[2].z = v[0].z + offset->z * 5.0;
      v[3].x = v[1].x + offset->x * 5.0;
      v[3].y = v[1].y + offset->y * 5.0;
      v[3].z = v[1].z + offset->z * 5.0;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 0].x = v[0].x;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 0].y = v[0].y;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 0].z = v[0].z;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 1].x = v[2].x;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 1].y = v[2].y;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 1].z = v[2].z;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 2].x = v[3].x;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 2].y = v[3].y;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 2].z = v[3].z;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 3].x = v[0].x;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 3].y = v[0].y;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 3].z = v[0].z;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 4].x = v[3].x;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 4].y = v[3].y;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 4].z = v[3].z;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 5].x = v[1].x;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 5].y = v[1].y;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 5].z = v[1].z;
      g_unk029f4634 += 6;
    }
  } else {
    if (count < 250) {
      ((u32 *)(*(u32 *)&g_unk029e3c58))[g_unk029f463c] = g_unk029f4634;
      ((u32 *)(*(void **)&g_unk029ee870))[g_unk029f463c] = 4;
      g_unk029f463c++;
    }
    v[4].x = cylinder->centre[0];
    v[4].y = cylinder->centre[1];
    v[4].z = cylinder->centre[2];
    v[4].w = 1.0f;
    NuVec4MtxTransformVU0(&centre, &v[4], matrix);
    v[0].x = cylinder->axis[0] + cylinder->centre[0];
    v[0].y = cylinder->axis[1] + cylinder->centre[1];
    v[0].z = cylinder->axis[2] + cylinder->centre[2];
    v[0].w = 1.0f;
    NuVec4MtxTransformVU0(&v[0], &v[0], matrix);
    axis[0].x = v[0].x - centre.x;
    axis[0].y = v[0].y - centre.y;
    axis[0].z = v[0].z - centre.z;
    v[1].x = cylinder->side[0] + cylinder->centre[0];
    v[1].y = cylinder->side[1] + cylinder->centre[1];
    v[1].z = cylinder->side[2] + cylinder->centre[2];
    v[1].w = 1.0f;
    NuVec4MtxTransformVU0(&v[1], &v[1], matrix);
    axis[1].x = v[1].x - centre.x;
    axis[1].y = v[1].y - centre.y;
    axis[1].z = v[1].z - centre.z;
    v[2].x = cylinder->up[0] + cylinder->centre[0];
    v[2].y = cylinder->up[1] + cylinder->centre[1];
    v[2].z = cylinder->up[2] + cylinder->centre[2];
    v[2].w = 1.0f;
    NuVec4MtxTransformVU0(&v[2], &v[2], matrix);
    axis[2].x = v[2].x - centre.x;
    axis[2].y = v[2].y - centre.y;
    axis[2].z = v[2].z - centre.z;
    length.x = axis[0].x;
    length.y = axis[0].y;
    length.z = axis[0].z;
    NuVecCross(&perp, &axis[0], offset);
    scale = perp.x * perp.x + perp.y * perp.y + perp.z * perp.z;
    if (scale > 0.0f) {
      scale = Unk726b80Fdiv(1.0f, NuFsqrt(scale));
    }
    perp.x *= scale;
    perp.y *= scale;
    perp.z *= scale;
    inv_length =
        length.x * length.x + length.y * length.y + length.z * length.z;
    if (inv_length > 0.0f) {
      inv_length = Unk726b80Fdiv(1.0f, NuFsqrt(inv_length));
    } else {
      inv_length = 0.0f;
    }
    scale = perp.x * axis[1].x + perp.y * axis[1].y + perp.z * axis[1].z;
    dot2 = perp.x * axis[2].x + perp.y * axis[2].y + perp.z * axis[2].z;
    dot2 = dot2 * dot2 + scale * scale;
    scale = NuFsqrt(dot2);
    perp.x *= scale;
    perp.y *= scale;
    perp.z *= scale;
    for (i = 0; i < 4; i++) {
      switch (i) {
      case 0:
        v[0].x = perp.x + length.x;
        v[0].y = perp.y + length.y;
        v[0].z = perp.z + length.z;
        v[1].x = perp.x - length.x;
        v[1].y = perp.y - length.y;
        v[1].z = perp.z - length.z;
        break;
      case 1:
        v[0].x = perp.x - length.x;
        v[0].y = perp.y - length.y;
        v[0].z = perp.z - length.z;
        v[1].x = -length.x - perp.x;
        v[1].y = -length.y - perp.y;
        v[1].z = -length.z - perp.z;
        break;
      case 2:
        v[0].x = -length.x - perp.x;
        v[0].y = -length.y - perp.y;
        v[0].z = -length.z - perp.z;
        v[1].x = length.x - perp.x;
        v[1].y = length.y - perp.y;
        v[1].z = length.z - perp.z;
        break;
      case 3:
        v[0].x = length.x - perp.x;
        v[0].y = length.y - perp.y;
        v[0].z = length.z - perp.z;
        v[1].x = perp.x + length.x;
        v[1].y = perp.y + length.y;
        v[1].z = perp.z + length.z;
        break;
      }
      v[0].x += centre.x;
      v[0].y += centre.y;
      v[0].z += centre.z;
      v[1].x += centre.x;
      v[1].y += centre.y;
      v[1].z += centre.z;
      v[2].x = v[0].x + offset->x * 5.0;
      v[2].y = v[0].y + offset->y * 5.0;
      v[2].z = v[0].z + offset->z * 5.0;
      v[3].x = v[1].x + offset->x * 5.0;
      v[3].y = v[1].y + offset->y * 5.0;
      v[3].z = v[1].z + offset->z * 5.0;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 0].x = v[0].x;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 0].y = v[0].y;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 0].z = v[0].z;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 1].x = v[2].x;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 1].y = v[2].y;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 1].z = v[2].z;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 2].x = v[3].x;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 2].y = v[3].y;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 2].z = v[3].z;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 3].x = v[0].x;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 3].y = v[0].y;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 3].z = v[0].z;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 4].x = v[3].x;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 4].y = v[3].y;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 4].z = v[3].z;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 5].x = v[1].x;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 5].y = v[1].y;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 5].z = v[1].z;
      g_unk029f4634 += 6;
    }
  }
}

struct Unk7272d0Face {
  f32 x, y, z;
  i32 count; // vertices in the face
};

void NuVec4MtxRotateVU0(NUVEC4 *out, NUVEC4 *input, NUMTX *matrix);

// FUNCTION: LEGOBATMAN 0x00726b80
void FUN_00726b80(NUVEC *axes, NUMTX *matrix, NUVEC *offset, f32 near_value,
                  f32 far_value) {
  NUVEC4 v[32];
  NUVEC4 centre;
  NUVEC axis[8];
  i32 i;

  v[4].x = axes[0].x;
  v[4].y = axes[0].y;
  v[4].z = axes[0].z;
  v[4].w = 1.0f;
  NuVec4MtxTransformVU0(&centre, &v[4], matrix);
  v[0].x = axes[2].x + axes[0].x;
  v[0].y = axes[2].y + axes[0].y;
  v[0].z = axes[2].z + axes[0].z;
  v[0].w = 1.0f;
  NuVec4MtxTransformVU0(&v[0], &v[0], matrix);
  axis[0].x = v[0].x - centre.x;
  axis[0].y = v[0].y - centre.y;
  axis[0].z = v[0].z - centre.z;
  v[1].x = axes[1].x + axes[0].x;
  v[1].y = axes[1].y + axes[0].y;
  v[1].z = axes[1].z + axes[0].z;
  v[1].w = 1.0f;
  NuVec4MtxTransformVU0(&v[1], &v[1], matrix);
  axis[1].x = v[1].x - centre.x;
  axis[1].y = v[1].y - centre.y;
  axis[1].z = v[1].z - centre.z;
  v[2].x = axes[3].x + axes[0].x;
  v[2].y = axes[3].y + axes[0].y;
  v[2].z = axes[3].z + axes[0].z;
  v[2].w = 1.0f;
  NuVec4MtxTransformVU0(&v[2], &v[2], matrix);
  axis[2].x = v[2].x - centre.x;
  axis[2].y = v[2].y - centre.y;
  axis[2].z = v[2].z - centre.z;
  axis[4].x = Unk726b80Fdiv(1.0f, NuFsqrt(axis[0].x * axis[0].x +
                                          axis[0].y * axis[0].y +
                                          axis[0].z * axis[0].z));
  axis[4].y = Unk726b80Fdiv(1.0f, NuFsqrt(axis[1].x * axis[1].x +
                                          axis[1].y * axis[1].y +
                                          axis[1].z * axis[1].z));
  axis[4].z = Unk726b80Fdiv(1.0f, NuFsqrt(axis[2].x * axis[2].x +
                                          axis[2].y * axis[2].y +
                                          axis[2].z * axis[2].z));
  if (g_unk029f463c < 250) {
    ((u32 *)(*(u32 *)&g_unk029e3c58))[g_unk029f463c] = g_unk029f4634;
    ((u32 *)(*(void **)&g_unk029ee870))[g_unk029f463c] = 8;
    g_unk029f463c++;
  }
  for (i = 0; i < 8; i++) {
    NUVEC4 *second = &v[1];
    g_unk029f2b14 += 2;
    axis[3].x = (g_NumtlUnk_29f1968[i].x * axis[0].x +
                 g_NumtlUnk_29f1968[i].y * axis[0].y +
                 g_NumtlUnk_29f1968[i].z * axis[0].z) *
                axis[4].x;
    axis[3].y = (g_NumtlUnk_29f1968[i].x * axis[1].x +
                 g_NumtlUnk_29f1968[i].y * axis[1].y +
                 g_NumtlUnk_29f1968[i].z * axis[1].z) *
                axis[4].y;
    axis[3].z = (g_NumtlUnk_29f1968[i].x * axis[2].x +
                 g_NumtlUnk_29f1968[i].y * axis[2].y +
                 g_NumtlUnk_29f1968[i].z * axis[2].z) *
                axis[4].z;
    v[0].x =
        axis[0].x * axis[3].x + axis[1].x * axis[3].y + axis[2].x * axis[3].z;
    v[0].y =
        axis[0].y * axis[3].x + axis[1].y * axis[3].y + axis[2].y * axis[3].z;
    v[0].z =
        axis[0].z * axis[3].x + axis[1].z * axis[3].y + axis[2].z * axis[3].z;
    axis[3].x = (g_NumtlUnk_29f1968[(i + 1) & 7].x * axis[0].x +
                 g_NumtlUnk_29f1968[(i + 1) & 7].y * axis[0].y +
                 g_NumtlUnk_29f1968[(i + 1) & 7].z * axis[0].z) *
                axis[4].x;
    axis[3].y = (g_NumtlUnk_29f1968[(i + 1) & 7].x * axis[1].x +
                 g_NumtlUnk_29f1968[(i + 1) & 7].y * axis[1].y +
                 g_NumtlUnk_29f1968[(i + 1) & 7].z * axis[1].z) *
                axis[4].y;
    axis[3].z = (g_NumtlUnk_29f1968[(i + 1) & 7].x * axis[2].x +
                 g_NumtlUnk_29f1968[(i + 1) & 7].y * axis[2].y +
                 g_NumtlUnk_29f1968[(i + 1) & 7].z * axis[2].z) *
                axis[4].z;
    second->x =
        axis[0].x * axis[3].x + axis[1].x * axis[3].y + axis[2].x * axis[3].z;
    second->y =
        axis[0].y * axis[3].x + axis[1].y * axis[3].y + axis[2].y * axis[3].z;
    second->z =
        axis[0].z * axis[3].x + axis[1].z * axis[3].y + axis[2].z * axis[3].z;
    v[0].x += centre.x;
    v[0].y += centre.y;
    v[0].z += centre.z;
    second->x += centre.x;
    second->y += centre.y;
    second->z += centre.z;
    v[2].x = v[0].x + offset->x * 5.0;
    v[2].y = v[0].y + offset->y * 5.0;
    v[2].z = v[0].z + offset->z * 5.0;
    v[3].x = second->x + offset->x * 5.0;
    v[3].y = second->y + offset->y * 5.0;
    v[3].z = second->z + offset->z * 5.0;
    (*(Unk726b80Vtx **)&g_unk029f4638)[g_unk029f4634].x = v[0].x;
    (*(Unk726b80Vtx **)&g_unk029f4638)[g_unk029f4634].y = v[0].y;
    (*(Unk726b80Vtx **)&g_unk029f4638)[g_unk029f4634].z = v[0].z;
    (*(Unk726b80Vtx **)&g_unk029f4638)[g_unk029f4634 + 1].x = v[2].x;
    (*(Unk726b80Vtx **)&g_unk029f4638)[g_unk029f4634 + 1].y = v[2].y;
    (*(Unk726b80Vtx **)&g_unk029f4638)[g_unk029f4634 + 1].z = v[2].z;
    (*(Unk726b80Vtx **)&g_unk029f4638)[g_unk029f4634 + 2].x = v[3].x;
    (*(Unk726b80Vtx **)&g_unk029f4638)[g_unk029f4634 + 2].y = v[3].y;
    (*(Unk726b80Vtx **)&g_unk029f4638)[g_unk029f4634 + 2].z = v[3].z;
    (*(Unk726b80Vtx **)&g_unk029f4638)[g_unk029f4634 + 3].x = v[0].x;
    (*(Unk726b80Vtx **)&g_unk029f4638)[g_unk029f4634 + 3].y = v[0].y;
    (*(Unk726b80Vtx **)&g_unk029f4638)[g_unk029f4634 + 3].z = v[0].z;
    (*(Unk726b80Vtx **)&g_unk029f4638)[g_unk029f4634 + 4].x = v[3].x;
    (*(Unk726b80Vtx **)&g_unk029f4638)[g_unk029f4634 + 4].y = v[3].y;
    (*(Unk726b80Vtx **)&g_unk029f4638)[g_unk029f4634 + 4].z = v[3].z;
    (*(Unk726b80Vtx **)&g_unk029f4638)[g_unk029f4634 + 5].x = second->x;
    (*(Unk726b80Vtx **)&g_unk029f4638)[g_unk029f4634 + 5].y = second->y;
    (*(Unk726b80Vtx **)&g_unk029f4638)[g_unk029f4634 + 5].z = second->z;
    g_unk029f4634 += 6;
  }
}

// FUNCTION: LEGOBATMAN 0x007272d0
void FUN_007272d0(NUMTX *matrix, Unk7272d0Face *face, NUVEC4 *verts,
                  NUVEC *light) {
  u32 buf[0x100];
  NUVEC4 *v = (NUVEC4 *)(((u32)buf + 15) & ~15);
  NUMTX *mat = (NUMTX *)v;
  v += 4;
  *mat = *matrix;
  NUVEC4 *cursor;
  i32 j;
  i32 faces = *(i32 *)&verts[0].w;
  for (; faces > 0; faces--, face++) {
    *(NUVEC *)&v[0] = *(NUVEC *)face;
    f32 *w = &v[0].w;
    *w = 1.0f;
    NuVec4MtxRotateVU0(&v[0], &v[0], mat);
    if (!(v[0].x * light->x + v[0].y * light->y + v[0].z * light->z > 0.0)) {
      cursor = verts;
      u32 slot = g_unk029f463c;
      if (slot < 250) {
        ((u32 *)(*(u32 *)&g_unk029e3c58))[g_unk029f463c] = g_unk029f4634;
        ((u32 *)(*(void **)&g_unk029ee870))[g_unk029f463c] = face->count;
        g_unk029f463c++;
      }
      for (j = face->count; j > 0; j--) {
        g_unk029f2b14 += 6;
        v[0] = *cursor;
        v[0].w = 1.0f;
        NuVec4MtxTransformVU0(&v[0], &v[0], mat);
        if (j == 1) {
          v[1] = verts[0];
        } else {
          v[1] = cursor[1];
        }
        v[1].w = 1.0f;
        NuVec4MtxTransformVU0(&v[1], &v[1], mat);
        v[2].x = v[0].x + light->x;
        v[2].y = v[0].y + light->y;
        v[2].z = v[0].z + light->z;
        v[2].w = 1.0f;
        v[3].x = v[1].x + light->x;
        v[3].y = v[1].y + light->y;
        f32 lz = light->z;
        v[3].z = v[1].z + lz;
        v[3].w = 1.0f;
        ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 0].x = v[0].x;
        ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 0].y = v[0].y;
        ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 0].z = v[0].z;
        ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 1].x = v[2].x;
        ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 1].y = v[2].y;
        ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 1].z = v[2].z;
        ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 2].x = v[3].x;
        ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 2].y = v[3].y;
        ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 2].z = v[3].z;
        ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 3].x = v[0].x;
        ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 3].y = v[0].y;
        ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 3].z = v[0].z;
        ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 4].x = v[3].x;
        ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 4].y = v[3].y;
        ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 4].z = v[3].z;
        ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 5].x = v[1].x;
        ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 5].y = v[1].y;
        ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 5].z = v[1].z;
        g_unk029f4634 += 6;
        cursor++;
      }
      NUVEC4 *last = &v[8];
      *last = v[1];
    }
    verts += face->count;
  }
}

struct NUDISPLAY_LIST_VIEW;

struct Unk6eaf10;
void NuDisplayListResetStateCache(struct nurndrlibstate_s *state);
struct Unk71fe90Obj;
struct QFntLoadMtl;
struct NUMTL_PS;
