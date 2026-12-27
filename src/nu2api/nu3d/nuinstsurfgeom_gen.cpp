// nu2api/nu3d/nuinstsurfgeom_gen.cpp (leaked __FILE__ in Destroy).

#include "../../gameapi/gameobject_unk.h"
#include "../nucore/common.h"
#include "../nucore/nuapi_unk.h"
#include "../numath/numtx.h"
#include "../numath/numtx_api.h"
#include "nu3d_types.h"
#include <stddef.h>

struct Unk006f3fe0Out;
struct PC_GEOMETRY_OUTPUT;
struct InstSurfEntry44 {
  void *key;
  i32 x4; // element count
  i32 x8;
  void *xc;
  void *x10;
  void *x14;
  char pad18[0x24 - 0x18];
  i32 x24;
  char pad28[0x2c - 0x28];
};

// GLOBAL: LEGOBATMAN 0x029f3ebc
i32 g_nuInstSurfGeomUnk029f3ebc = 0;
// GLOBAL: LEGOBATMAN 0x029f3ec0
i32 g_unk029f3ec0 = 0;
// GLOBAL: LEGOBATMAN 0x029f3ec4
InstSurfEntry44 *g_unk029f3ec4 = 0;
// GLOBAL: LEGOBATMAN 0x029f3ec8
i32 g_unk029f3ec8 = 0;
// GLOBAL: LEGOBATMAN 0x029f3ecc
Unk006f3fe0Out *g_nuInstSurfGeomUnk029f3ecc = 0;
// GLOBAL: LEGOBATMAN 0x029f3ed0
void *g_nuInstSurfGeomUnk029f3ed0 = 0;
// GLOBAL: LEGOBATMAN 0x029f3ed4
i32 g_unk029f3ed4 = 0;
// GLOBAL: LEGOBATMAN 0x029f3ed8
PC_GEOMETRY_OUTPUT *g_nuInstSurfGeomUnk029f3ed8 = 0;
// GLOBAL: LEGOBATMAN 0x029f3edc
void *g_nuInstSurfGeomUnk029f3edc = 0;
// GLOBAL: LEGOBATMAN 0x029f3ee0
i32 NuAnimDataBitCountInitialized = 0;
// from saga nu2api/nu3d/nu3d_includes.cpp
// GLOBAL: LEGOBATMAN 0x029f3ee4
f32 nu2api_paused = 0.0f;

extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);

extern i32 g_nuInstSurfGeomUnk009a2464;

// FUNCTION: LEGOBATMAN 0x00709dc0
i32 NuInstSurfGeom_GetUnk009a2464(void) { return g_nuInstSurfGeomUnk009a2464; }

i32 FUN_006f3f00(void);

// FUNCTION: LEGOBATMAN 0x00709dd0
void Unk_00709dd0(void) { g_nuInstSurfGeomUnk029f3ebc = FUN_006f3f00(); }

// FUNCTION: LEGOBATMAN 0x00709de0
i32 NuInstSurfGeom::Destroy() {
  if (g_nuInstSurfGeomUnk029f3ed0 != NULL)
    NuMemFreeFn(g_nuInstSurfGeomUnk029f3ed0,
                SOURCE_DIR "\\nu2api\\nu3d\\nuinstsurfgeom_gen.cpp", 0x84);
  if (g_nuInstSurfGeomUnk029f3edc != NULL)
    NuMemFreeFn(g_nuInstSurfGeomUnk029f3edc,
                SOURCE_DIR "\\nu2api\\nu3d\\nuinstsurfgeom_gen.cpp", 0x86);
  (*(i32 *)&g_nuInstSurfGeomUnk029f3ecc) = 0;
  g_nuInstSurfGeomUnk029f3ed0 = NULL;
  (*(i32 *)&g_nuInstSurfGeomUnk029f3ed8) = 0;
  g_nuInstSurfGeomUnk029f3edc = NULL;
  DestroyPS();
  g_nuInstSurfGeomUnk029f3ebc = 0;
  return 1;
}

struct RelHolder;
i32 FUN_006e92a0(RelHolder *h);
extern "C" void *NuMemAllocFn(int size, const char *file, int line);

struct IsgMesh {
  u32 skin_id;
  u32 element_count;
  char pad8[0x14 - 8];
  u8 f14;
  char pad15[0x78 - 0x15];
};
struct IsgSurf {
  u32 skin_id;
  i32 record_count;
  char pad8[0x1c - 8];
};
struct IsgKey {
  u32 kind;
  u32 record_count;
  u32 skin_ref_count;
  IsgMesh *records;
  IsgSurf *skin_refs;
};

struct GeomStrip;
i32 PcGeometryBackendAvailable(void);
i32 FUN_006e90b0(GeomStrip *g, i32 count);

// NuInstSurfGeom::Add(NUINSTSURFGEOM_s*)
// FUNCTION: LEGOBATMAN 0x00709e50
i32 NuInstSurfGeom_Add(IsgKey *format) {
  if (!PcGeometryBackendAvailable()) {
    return 0;
  }
  if (format == NULL) {
    return 0;
  }
  if (format->kind != 2) {
    return 0;
  }
  if (format->record_count == 0) {
    return 0;
  }
  g_nuInstSurfGeomUnk029f3ebc = FUN_006f3f00();
  if (g_nuInstSurfGeomUnk029f3ebc == 0) {
    return 0;
  }
  u32 total = 0;
  for (u32 i = 0; i < format->record_count; i++) {
    total += format->records[i].element_count;
  }
  i32 count = total;
  if (count == 0) {
    return 0;
  }

  InstSurfEntry44 *old = g_unk029f3ec4;
  g_unk029f3ec4 = (InstSurfEntry44 *)NuMemAllocFn(
      (g_unk029f3ec0 + 1) * sizeof(InstSurfEntry44),
      SOURCE_DIR "\\nu2api\\nu3d\\nuinstsurfgeom_gen.cpp", 0xbc);
  for (i32 i = 0; i < g_unk029f3ec0; i++) {
    g_unk029f3ec4[i] = old[i];
  }
  if (old != NULL) {
    NuMemFreeFn(old, SOURCE_DIR "\\nu2api\\nu3d\\nuinstsurfgeom_gen.cpp", 0xc1);
  }
  g_unk029f3ec0++;
  InstSurfEntry44 *record = &g_unk029f3ec4[g_unk029f3ec0 - 1];
  record->key = format;
  record->x4 = count;
  record->x24 = 0;
  record->x8 = 0;
  record->x14 = 0;
  record->xc = 0;
  record->x10 = 0;
  if (!FUN_006e90b0((GeomStrip *)record, count)) {
    return 0;
  }
  void *items =
      NuMemAllocFn(count * 12 + 0x10,
                   SOURCE_DIR "\\nu2api\\nu3d\\nuinstsurfgeom_gen.cpp", 0xd3);
  record->x10 = items;
  record->xc = (char *)items - (i32)items % 16 + 16;
  for (i32 i = 0; i < count; i++) {
    *(i32 *)((char *)record->xc + i * 12) = i;
  }

  i32 maximum = 0;
  for (u32 i = 0; i < format->skin_ref_count; i++) {
    if (format->skin_refs[i].record_count > maximum) {
      maximum = format->skin_refs[i].record_count;
    }
  }
  if (g_unk029f3ec8 < maximum || (*(i32 *)&g_nuInstSurfGeomUnk029f3ecc) == 0) {
    g_unk029f3ec8 = maximum;
    g_nuInstSurfGeomUnk029f3ed0 =
        NuMemAllocFn((maximum + 2) * 64,
                     SOURCE_DIR "\\nu2api\\nu3d\\nuinstsurfgeom_gen.cpp", 0xe0);
    (*(i32 *)&g_nuInstSurfGeomUnk029f3ecc) =
        ((i32)g_nuInstSurfGeomUnk029f3ed0 + 0x7f) & 0xffffff00;
    if ((*(i32 *)&g_nuInstSurfGeomUnk029f3ecc) == 0) {
      g_unk029f3ec8 = -1;
    }
  }
  if (g_unk029f3ed4 <= count || (*(i32 *)&g_nuInstSurfGeomUnk029f3ed8) == 0) {
    if (g_nuInstSurfGeomUnk029f3edc != NULL) {
      NuMemFreeFn(g_nuInstSurfGeomUnk029f3edc,
                  SOURCE_DIR "\\nu2api\\nu3d\\nuinstsurfgeom_gen.cpp", 0xed);
    }
    g_unk029f3ed4 = count;
    g_nuInstSurfGeomUnk029f3edc =
        NuMemAllocFn(count * 0x50 + 0x80,
                     SOURCE_DIR "\\nu2api\\nu3d\\nuinstsurfgeom_gen.cpp", 0xf1);
    (*(i32 *)&g_nuInstSurfGeomUnk029f3ed8) =
        ((i32)g_nuInstSurfGeomUnk029f3edc + 0x7f) & 0xffffff00;
    if ((*(i32 *)&g_nuInstSurfGeomUnk029f3ed8) == 0) {
      g_unk029f3ed4 = -1;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0070a0a0
i32 Unk_0070a0a0(void *key) {
  for (i32 i = 0; i < g_unk029f3ec0; i++) {
    if (key == g_unk029f3ec4[i].key) {
      FUN_006e92a0((RelHolder *)&g_unk029f3ec4[i]);
      if (g_unk029f3ec0 == 1) {
        NuMemFreeFn(g_unk029f3ec4,
                    SOURCE_DIR "\\nu2api\\nu3d\\nuinstsurfgeom_gen.cpp", 0x10b);
        g_unk029f3ec4 = NULL;
        g_unk029f3ec0 = 0;
      } else {
        InstSurfEntry44 *old = g_unk029f3ec4;
        g_unk029f3ec4 = (InstSurfEntry44 *)NuMemAllocFn(
            (g_unk029f3ec0 - 1) * sizeof(InstSurfEntry44),
            SOURCE_DIR "\\nu2api\\nu3d\\nuinstsurfgeom_gen.cpp", 0x113);
        i32 n = 0;
        for (i32 j = 0; j < g_unk029f3ec0; j++) {
          if (key != old[j].key)
            g_unk029f3ec4[n++] = old[j];
        }
        if (old != NULL) {
          if (old->x10 != NULL)
            NuMemFreeFn(old->x10,
                        SOURCE_DIR "\\nu2api\\nu3d\\nuinstsurfgeom_gen.cpp",
                        0x124);
          if (old->x14 != NULL)
            NuMemFreeFn(old->x14,
                        SOURCE_DIR "\\nu2api\\nu3d\\nuinstsurfgeom_gen.cpp",
                        0x126);
          NuMemFreeFn(old, SOURCE_DIR "\\nu2api\\nu3d\\nuinstsurfgeom_gen.cpp",
                      0x128);
        }
        g_unk029f3ec0--;
        return 1;
      }
    }
  }
  if (g_unk029f3ec0 == 0)
    NuInstSurfGeom::Destroy();
  return 0;
}

// GLOBAL: LEGOBATMAN 0x029f1c00
extern u8 NuAnimDataBitCount[256];

struct InstSurfSlot {
  void *x0;
  char b4;
  char pad[0x12e4 - 5];
  i32 owner;
};

// FUNCTION: LEGOBATMAN 0x0070a1e0
InstSurfEntry44 *FUN_0070a1e0(void *key) {
  for (i32 i = 0; i < g_unk029f3ec0; i++) {
    if (key == g_unk029f3ec4[i].key)
      return &g_unk029f3ec4[i];
  }
  return 0;
}

struct IsgEntry {
  IsgKey *format;
  i32 f4;
  char pad8[4];
  void *fc;
  char pad10[0x14];
  i32 f24;
};
extern i32 g_unk009a246c;
extern i32 g_unk009a2470;
extern i32 g_unk009a2474;
bool FUN_006f4920(struct Unk006f4920Arg *arg, void *b, void *c, bool d);
u8 FUN_006e9c90(i32 a, struct Unk006e9c90Arg *b, i32 *c);
i32 PcUpdateGeometryDistances(PC_GEOMETRY_OUTPUT *output,
                              struct PC_GEOMETRY_SORT_ITEM *items, i32 count);
struct MovieSortElem;
int MovieQuickSort(MovieSortElem *arr, int unused, int lo, int hi);
i32 FUN_006e9250(char *p, i32 arg);
i32 NuMovieGrabCopyEntries(struct MovieGrabSrc *src, PC_GEOMETRY_OUTPUT *dest,
                           i32 count);
i32 FUN_006e9280(char *p);

// FUNCTION: LEGOBATMAN 0x0070a220
i32 FUN_0070a220(IsgKey *format, void *palette, void *morph) {
  IsgEntry *geometry = (IsgEntry *)FUN_0070a1e0(format);
  if (geometry == NULL) {
    return 0;
  }
  if (geometry->f24 >= nuapi.frame_count) {
    return 1;
  }
  if (g_unk009a2470 == 0) {
    return 1;
  }
  bool flag =
      geometry->format->records[geometry->format->record_count - 1].f14 > 0;
  u32 count = 0;
  u32 last_skin_id = -1;
  for (u32 index = 0; index < format->record_count; ++index) {
    IsgMesh *mesh = &format->records[index];
    IsgSurf *skin = NULL;
    for (u32 skin_index = 0; skin_index < format->skin_ref_count;
         ++skin_index) {
      if (format->skin_refs[skin_index].skin_id == mesh->skin_id) {
        skin = &format->skin_refs[skin_index];
      }
    }
    if (skin != NULL) {
      if (g_unk009a246c == 1 && skin->skin_id != last_skin_id) {
        if (!FUN_006f4920((struct Unk006f4920Arg *)skin, palette, morph,
                          flag)) {
          return 0;
        }
        last_skin_id = skin->skin_id;
      }
      if (g_unk009a2470 == 1) {
        if (!FUN_006e9c90((i32)geometry,
                          (struct Unk006e9c90Arg *)&format->records[index],
                          (i32 *)&count)) {
          return 0;
        }
      }
    }
  }
  count = geometry->f4;
  if (!PcUpdateGeometryDistances(
          (PC_GEOMETRY_OUTPUT *)(*(i32 *)&g_nuInstSurfGeomUnk029f3ed8),
          (struct PC_GEOMETRY_SORT_ITEM *)geometry->fc, count)) {
    return 0;
  }
  if (g_unk009a2474) {
    if (!MovieQuickSort((MovieSortElem *)geometry->fc,
                        (*(i32 *)&g_nuInstSurfGeomUnk029f3ed8), 0, count - 1)) {
      return 0;
    }
  }
  void *data = NULL;
  if (!FUN_006e9250((char *)geometry, (i32)((i32 *)&data))) {
    return 0;
  }
  if (!NuMovieGrabCopyEntries((struct MovieGrabSrc *)geometry,
                              (PC_GEOMETRY_OUTPUT *)data, count)) {
    return 0;
  }
  if (!FUN_006e9280((char *)geometry)) {
    return 0;
  }
  geometry->f24 = nuapi.frame_count;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0070a3e0
InstSurfEntry44 *FUN_0070a3e0(void *key) {
  for (i32 i = 0; i < g_unk029f3ec0; i++) {
    if (key == g_unk029f3ec4[i].key)
      return &g_unk029f3ec4[i];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070a420
bool InstSurfSlots::Add(InstSurfSlot *slot) {
  if (slot != NULL && slot->owner == 0 && slot->b4 != 0) {
    bool ok = true;
    if (slot->x0 == NULL) {
      first = slot;
    } else {
      items[count++] = slot;
    }
    slot->owner = ok;
    return ok;
  }
  return false;
}

// FUNCTION: LEGOBATMAN 0x0070a470
void InstSurfSlots::ReleaseAll() {
  i32 i;
  if (first != NULL) {
    first->owner = NULL;
    first = NULL;
  }
  for (i = 0; i != count; ++i) {
    items[i]->owner = NULL;
    items[i] = NULL;
  }
  count = 0;
}

// FUNCTION: LEGOBATMAN 0x0070a4c0
void NuPause(i32 paused) { nu2api_paused = (f32)paused; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070a4d0
void buildBitCountTable(void) {
  i32 value;
  for (value = 0; value < 256; ++value) {
    u32 bit;
    NuAnimDataBitCount[value] = 0;
    for (bit = 0; bit < 8; ++bit) {
      if ((value >> bit) & 1) {
        ++NuAnimDataBitCount[value];
      }
    }
  }
  NuAnimDataBitCountInitialized = 1;
}

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// height first (as it does for radius in collision_max.x/z). Swaps, locals,
// chained stores, declaration order and later statements don't move it.
void GameObjectOrigin(GameObject_s *object);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070a550
f32 NuAnimCurveCalcVal2(NUANIM_LEGACY_CURVE *curve, NUANIM_TIME2 *time) {
  i32 key = 0;
  NUANIM_LEGACY_KEY *first;
  f32 t;
  f32 span;
  f32 tangent0;
  f32 tangent1;
  f32 polynomial;
  f32 result;
  f64 delta;
  switch (time->time_byte) {
  case 0:
    key = NuAnimDataBitCount[curve->key_mask[0] & time->time_mask];
    break;
  case 1:
    key = NuAnimDataBitCount[curve->key_mask[1] & time->time_mask] +
          NuAnimDataBitCount[curve->key_mask[0]];
    break;
  case 2:
    key = NuAnimDataBitCount[curve->key_mask[2] & time->time_mask] +
          NuAnimDataBitCount[curve->key_mask[1]] +
          NuAnimDataBitCount[curve->key_mask[0]];
    break;
  case 3:
    key = NuAnimDataBitCount[curve->key_mask[3] & time->time_mask] +
          NuAnimDataBitCount[curve->key_mask[2]] +
          NuAnimDataBitCount[curve->key_mask[1]] +
          NuAnimDataBitCount[curve->key_mask[0]];
    break;
  }
  first = &curve->keys[key - 1];
  if (curve->flags & 1) {
    if ((curve->flags & 2) && key - 1 < curve->key_count &&
        (f64)time->time - first->time > (f64)first[1].time - time->time) {
      result = first[1].value;
    } else {
      result = first->value;
    }
    return result;
  }
  t = (time->time - first->time) * first->reciprocal_span;
  span = first[1].time - first->time;
  tangent0 = first->tangent * span;
  tangent1 = first[1].tangent * span;
  delta = first->value - first[1].value;
  polynomial = (delta * 2.0 + tangent0 + tangent1) * t - delta * 3.0 -
               tangent0 * 2.0 - tangent1;
  result = (polynomial * (f64)t + tangent0) * t + first->value;
  return result;
}

#define ANI3_NODE_SCALE 0x8

#define ANI3_NODE_ROTATION 0x1

// TCS layout, from saga-pc nu2api/numath/nuang.h
typedef i32 NUANG;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

static void Nu3dIncludesMtxFlipZ(NUMTX *matrix) {
  matrix->m02 = -matrix->m02;
  matrix->m12 = -matrix->m12;
  matrix->m20 = -matrix->m20;
  matrix->m21 = -matrix->m21;
  matrix->m23 = -matrix->m23;
  matrix->m32 = -matrix->m32;
}

void NuMtxPreScaleVU0(NUMTX *matrix, NUVEC *scale);

void NuMtxSetRotateXYZVU0(NUMTX *matrix, struct NUANGVEC *angles);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070a6c0
void NuAnimCurveSetApplyToMatrix(NUANIM_LEGACY_SET *set, NUANIM_TIME2 *time,
                                 NUMTX *matrix) {
  NUVEC rotation;
  NUVEC translation;
  NUVEC scale;
  NUANGVEC angles;
  if (set->flags & ANI3_NODE_ROTATION) {
    if (set->curves[3] != NULL) {
      rotation.x = NuAnimCurveCalcVal2(set->curves[3], time);
    } else {
      rotation.x = set->constants[3];
    }
    if (set->curves[4] != NULL) {
      rotation.y = NuAnimCurveCalcVal2(set->curves[4], time);
    } else {
      rotation.y = set->constants[4];
    }
    if (set->curves[5] != NULL) {
      rotation.z = NuAnimCurveCalcVal2(set->curves[5], time);
    } else {
      rotation.z = set->constants[5];
    }
    angles.x = (i32)(rotation.x * 10430.378f);
    angles.y = (i32)(rotation.y * 10430.378f);
    angles.z = (i32)(rotation.z * 10430.378f);
    NuMtxSetRotateXYZVU0(matrix, &angles);
  } else {
    NuMtxSetIdentity(matrix);
  }
  if (set->flags & ANI3_NODE_SCALE) {
    if (set->curves[6] != NULL) {
      scale.x = NuAnimCurveCalcVal2(set->curves[6], time);
    } else {
      scale.x = set->constants[6];
    }
    if (set->curves[7] != NULL) {
      scale.y = NuAnimCurveCalcVal2(set->curves[7], time);
    } else {
      scale.y = set->constants[7];
    }
    if (set->curves[8] != NULL) {
      scale.z = NuAnimCurveCalcVal2(set->curves[8], time);
    } else {
      scale.z = set->constants[8];
    }
    NuMtxPreScaleVU0(matrix, &scale);
  }
  if (set->curves[0] != NULL) {
    translation.x = NuAnimCurveCalcVal2(set->curves[0], time);
  } else {
    translation.x = set->constants[0];
  }
  if (set->curves[1] != NULL) {
    translation.y = NuAnimCurveCalcVal2(set->curves[1], time);
  } else {
    translation.y = set->constants[1];
  }
  if (set->curves[2] != NULL) {
    translation.z = NuAnimCurveCalcVal2(set->curves[2], time);
  } else {
    translation.z = set->constants[2];
  }
  NuMtxTranslate(matrix, &translation);
  Nu3dIncludesMtxFlipZ(matrix);
}

f32 NuFloorF(f32 x);

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef union DWA_CURVE_CELL { // size 0x4
  f32 constant;
  struct PCCurveBlock *encoded;
} DWA_CURVE_CELL;

typedef struct PCCurveFullKey { // size 0x10
  f32 frame;                    // 0x00
  f32 inverse_duration;         // 0x04
  f32 value;                    // 0x08
  f32 tangent;                  // 0x0c
} PCCurveFullKey;

typedef struct PCCurvePacked6Key { // size 0x6
  i16 value;                       // 0x0
  i8 tangent;                      // 0x2
  u8 unknown_3;                    // 0x3
  u16 frame;                       // 0x4
} PCCurvePacked6Key;

typedef struct PCCurvePacked4Key { // size 0x4
  i16 value;                       // 0x0
  i8 tangent;                      // 0x2
  u8 frame;                        // 0x3
} PCCurvePacked4Key;

typedef struct PCCurvePacked6 {
  f32 tangent_scale;         // 0x0
  f32 value_scale;           // 0x4
  f32 value_offset;          // 0x8
  PCCurvePacked6Key keys[1]; // 0xc
} PCCurvePacked6;

typedef struct PCCurveScaled4 {
  f32 tangent_scale;         // 0x0
  f32 value_scale;           // 0x4
  f32 value_offset;          // 0x8
  f32 time_scale;            // 0xc
  PCCurvePacked4Key keys[1]; // 0x10
} PCCurveScaled4;

typedef struct PCCurvePacked4 {
  f32 tangent_scale;         // 0x0
  f32 value_scale;           // 0x4
  PCCurvePacked4Key keys[1]; // 0x8
} PCCurvePacked4;

typedef struct PCCurveStepKey { // size 0x8
  f32 value;                    // 0x0
  f32 unknown_4;                // 0x4
} PCCurveStepKey;

typedef struct PCCurveBlock {
  u32 *chunk_bits;   // 0x0
  u16 *chunk_starts; // 0x4
  union {
    PCCurveFullKey *full;
    PCCurvePacked6 *packed6;
    PCCurveScaled4 *scaled4;
    PCCurvePacked4 *packed4;
    PCCurveStepKey *step;
  } values; // 0x8
} PCCurveBlock;

// name from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070a8b0
f32 NuAnimCurve2CalcValEx(DWA_CURVE_CELL *curve, NUANIM_TIME2 *time,
                          u32 format) {
  u32 *key_mask;
  const u8 *key_bytes;
  i32 key = 0;
  i32 key_offset;
  key_mask = curve->encoded->chunk_bits + time->chunk;
  if (format == 4) {
    i32 shift = (i32)NuFloorF(time->time_offset) - 1;
    return (f32)((*key_mask >> shift) & 1);
  }
  key_bytes = (const u8 *)key_mask;
  switch (time->time_byte) {
  case 0:
    key = NuAnimDataBitCount[key_bytes[0] & time->time_mask];
    break;
  case 1:
    key = NuAnimDataBitCount[key_bytes[1] & time->time_mask] +
          NuAnimDataBitCount[key_bytes[0]];
    break;
  case 2:
    key = NuAnimDataBitCount[key_bytes[2] & time->time_mask] +
          NuAnimDataBitCount[key_bytes[1]] + NuAnimDataBitCount[key_bytes[0]];
    break;
  case 3:
    key = NuAnimDataBitCount[key_bytes[3] & time->time_mask] +
          NuAnimDataBitCount[key_bytes[2]] + NuAnimDataBitCount[key_bytes[1]] +
          NuAnimDataBitCount[key_bytes[0]];
    break;
  }
  key_offset = curve->encoded->chunk_starts[time->chunk];
  switch (format) {
  case 1: {
    PCCurveFullKey *first = &curve->encoded->values.full[key + key_offset - 1];
    f32 t = (time->time - first[0].frame) * first[0].inverse_duration;
    f32 span = first[1].frame - first[0].frame;
    f32 tangent0 = first[0].tangent * span;
    f32 tangent1 = first[1].tangent * span;
    f32 coefficient =
        (((first[0].value - first[1].value) * 2.0 + tangent0 + tangent1) * t -
         (first[0].value - first[1].value) * 3.0) -
        tangent0 * 2.0 - tangent1;
    return (coefficient * t + tangent0) * t + first[0].value;
  }
  case 5: {
    PCCurvePacked6 *data = curve->encoded->values.packed6;
    f32 tangent_scale = data->tangent_scale;
    f32 value_scale = data->value_scale;
    f32 value_offset = data->value_offset;
    PCCurvePacked6Key *first = &data->keys[key + key_offset];
    f32 first_time = (f32)first[0].frame;
    f32 span = (f32)first[1].frame - first_time;
    f32 tangent0 = (f32)first[0].tangent * tangent_scale * span;
    f32 tangent1 = (f32)first[1].tangent * tangent_scale * span;
    f32 value0 = (f32)first[0].value * value_scale + value_offset;
    f32 value1 = (f32)first[1].value * value_scale + value_offset;
    f32 inverse_span = 1.0f / span;
    f32 t = ((time->time - 1.0f) - first_time) * inverse_span;
    f32 coefficient = (((value0 - value1) * 2.0 + tangent0 + tangent1) * t -
                       (value0 - value1) * 3.0) -
                      tangent0 * 2.0 - tangent1;
    return (coefficient * t + tangent0) * t + value0;
  }
  case 6: {
    PCCurveScaled4 *data = curve->encoded->values.scaled4;
    PCCurvePacked4Key *first = &data->keys[key + key_offset - 1];
    PCCurvePacked4Key *next = first + 1;
    f32 tangent_scale = data->tangent_scale;
    f32 value_scale = data->value_scale;
    f32 value_offset = data->value_offset;
    f32 time_scale = data->time_scale;
    f32 first_time = (f32)first->frame * time_scale;
    f32 next_time = (f32)next->frame * time_scale;
    f32 span;
    f32 inverse_span;
    if (next_time == first_time) {
      next_time = first_time + 1.0f;
    }
    span = next_time - first_time;
    inverse_span = 1.0f / span;
    f32 tangent0 = (f32)first->tangent * tangent_scale * span;
    f32 tangent1 = (f32)next->tangent * tangent_scale * span;
    f32 value0 = (f32)first->value * value_scale + value_offset;
    f32 value1 = (f32)next->value * value_scale + value_offset;
    f32 t = ((time->time - 1.0f) - first_time) * inverse_span;
    f32 coefficient = (((value0 - value1) * 2.0 + tangent0 + tangent1) * t -
                       (value0 - value1) * 3.0) -
                      tangent0 * 2.0 - tangent1;
    return (coefficient * t + tangent0) * t + value0;
  }
  case 2: {
    PCCurvePacked4Key *first =
        &curve->encoded->values.packed4->keys[key + key_offset - 1];
    PCCurvePacked4Key *next = first + 1;
    f32 first_time = (f32)first->frame;
    f32 span = (f32)next->frame - first_time;
    f32 inverse_span;
    if (span == 0.0f) {
      inverse_span = 0.0f;
    } else {
      inverse_span = 1.0f / span;
    }
    f32 tangent_scale = curve->encoded->values.packed4->tangent_scale;
    f32 value_scale = curve->encoded->values.packed4->value_scale;
    f32 tangent0 = (f32)first->tangent * tangent_scale * span;
    f32 tangent1 = (f32)next->tangent * tangent_scale * span;
    f32 value0 = (f32)first->value * value_scale;
    f32 value1 = (f32)next->value * value_scale;
    f32 t = ((time->time - 1.0f) - first_time) * inverse_span;
    f32 coefficient = (((value0 - value1) * 2.0 + tangent0 + tangent1) * t -
                       (value0 - value1) * 3.0) -
                      tangent0 * 2.0 - tangent1;
    return (coefficient * t + tangent0) * t + value0;
  }
  case 3:
    return curve->encoded->values.step[key + key_offset - 1].value;
  case 0:
    return 0.0f;
  default:
    return 0.0f;
  }
}

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUANIM_LEGACY_HEADER {  // size 0x10
  f32 duration;                        // 0x0
  u32 unknown_04;                      // 0x4
  i32 chunk_count;                     // 0x8
  struct NUANIM_LEGACY_CHUNK **chunks; // 0xc
} NUANIM_LEGACY_HEADER;

f32 NuFloorF(f32 x);

struct HdrView {
  u32 magic;
  u16 w4;
  char pad6[0x34 - 6];
  u32 f34;
  u32 pad38;
  i32 f3c;
};
struct SubView {
  i16 count;
  char pad2[2];
  char *base;
};

// FUNCTION: LEGOBATMAN 0x0070ae40
i32 FUN_0070ae40(HdrView *h) {
  u32 r;
  char *start = (char *)h;
  if (h->magic < 0x414e4938) {
    while (h->f3c != 0)
      h = (HdrView *)((char *)h + h->f3c);
    r = h->f34;
    if (r == 0)
      return r;
    r += h->w4;
  } else {
    h = (HdrView *)h->f3c;
    r = (u32)(((SubView *)h)->base + ((SubView *)h)->count * 4);
  }
  return r - (u32)start;
}

struct RelocHdr {
  u32 magic;
  char pad4[0x20];
  u32 f24, f28, f2c, f30, f34, f38;
  i32 f3c;
};
struct RelocSub {
  i16 count;
  char pad2[2];
  u32 *items;
};

// FUNCTION: LEGOBATMAN 0x0070ae80
void FUN_0070ae80(RelocHdr *h, i32 d) {
  if (h->magic < 0x414e4938) {
    while (1) {
      if (h->f24)
        h->f24 += d;
      if (h->f28)
        h->f28 += d;
      if (h->f2c)
        h->f2c += d;
      if (h->f30)
        h->f30 += d;
      if (h->f34)
        h->f34 += d;
      if (h->f38)
        h->f38 += d;
      if (h->f3c == 0)
        return;
      h = (RelocHdr *)((char *)h + h->f3c);
    }
  }
  h->f3c += d;
  RelocSub *s = (RelocSub *)h->f3c;
  s->items = (u32 *)((char *)s->items + d);
  s = (RelocSub *)h->f3c;
  u32 *items = s->items;
  i32 n = s->count;
  i32 i = 0;
  for (i = 0; i < n; i++) {
    items[i] += d;
    *((char *)items[i] + 0x12) = 0;
  }
  for (i = 0; i < n; i++) {
    char *e = (char *)items[i];
    if (e[0x12] == 0) {
      e[0x12] = 1;
      u32 *q = (u32 *)e;
      if (q[9])
        q[9] += d;
      if (q[10])
        q[10] += d;
      if (q[11])
        q[11] += d;
      if (q[12])
        q[12] += d;
      if (q[13])
        q[13] += d;
      if (q[14])
        q[14] += d;
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070af80
void NuAnimDataCalcTime(NUANIM_LEGACY_HEADER *animation, f32 frame,
                        NUANIM_TIME2 *time) {
  i32 chunk_frame;
  u32 shift;
  if (frame >= animation->duration) {
    if (animation->duration == 1.0f) {
      time->time = 1.0f;
      time->chunk = 0;
      time->time_byte = 0;
      time->time_mask = 1;
      return;
    }
    time->time = animation->duration - (f64)0.01f;
  } else if (frame < 1.0f) {
    time->time = 1.0f;
  } else {
    time->time = frame;
  }
  time->chunk = ((i32)time->time - 1) >> 5;
  if (time->chunk >= animation->chunk_count) {
    time->chunk = animation->chunk_count - 1;
  }
  time->time_offset = time->time - (i32)((u32)time->chunk << 5);
  chunk_frame = (i32)NuFloorF(time->time_offset) - 1;
  time->chunk_frame = chunk_frame;
  time->time_byte = (u8)(chunk_frame / 8);
  shift = (u32)(chunk_frame % 8 + 1);
  time->time_mask = (u8)((1 << shift) - 1);
}

struct AnimHdrView {
  f32 duration;
  u32 unknown_04;
  i16 chunk_count;
  u16 frames;
};

// FUNCTION: LEGOBATMAN 0x0070b060
void NuAnimData2CalcTime(struct NUANIMDATA2 *anim, f32 frame,
                         NUANIM_TIME2 *time) {
  AnimHdrView *animation = (AnimHdrView *)anim;
  i32 chunk_frame;
  u32 shift;
  if (((*(u32 *)animation) & 0xffffff00) == 0x414e4900) {
    if (frame < 1.0f) {
      time->time = 1.0f;
    } else if ((f32)animation->frames <= frame) {
      time->time = (f32)animation->frames - (f64)0.01f;
    } else {
      time->time = frame;
    }
    return;
  }
  if (frame >= animation->duration) {
    if (animation->duration == 1.0f) {
      time->time = 1.0f;
      time->chunk = 0;
      time->time_byte = 0;
      time->time_mask = 1;
      return;
    }
    time->time = animation->duration - (f64)0.01f;
  } else if (frame < 1.0f) {
    time->time = 1.0f;
  } else {
    time->time = frame;
  }
  time->chunk = ((i32)time->time - 1) >> 5;
  if (time->chunk >= animation->chunk_count) {
    time->chunk = animation->chunk_count - 1;
  }
  time->time_offset = time->time - (i32)((u32)time->chunk << 5);
  chunk_frame = (i32)NuFloorF(time->time_offset) - 1;
  time->chunk_frame = chunk_frame;
  time->time_byte = (u8)(chunk_frame / 8);
  shift = (u32)(chunk_frame % 8 + 1);
  time->time_mask = (u8)((1 << shift) - 1);
}
