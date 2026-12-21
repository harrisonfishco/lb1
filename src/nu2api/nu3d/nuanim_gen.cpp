// nu2api/nu3d/nuanim_gen.cpp: __FILE__ anchor at 0x0072c750
// (NuAnimDataChunkDestroy).

#include "../nu2api_types.h"
#include "../nucore/nufile.h"
#include "../nucore/nustring.h"
#include "../numath/numath_types.h"
#include "nu3d_types.h"
#include <string.h>

typedef struct nuanimcurveset_s NUANIMCURVESET;

typedef struct nuanimdatachunk_s {
  int curve_set_count;         // 0x00
  int unk04;                   // 0x04
  NUANIMCURVESET **curve_sets; // 0x08
  void *curve_data;            // 0x0c
  void *shared_data;           // 0x10
} NUANIMDATACHUNK;

extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);
extern "C" void *NuMemAllocFn(int size, const char *file, int line);

typedef struct nuanimcurve_s {
  void *unk00; // 0x00
  void *data;  // 0x04
} NUANIMCURVE;

struct nuanimcurveset_s {
  void *unk00;          // 0x00
  void *curve_flags;    // 0x04
  NUANIMCURVE **curves; // 0x08
  signed char count;    // 0x0c
  unsigned char pad0d[3];
};

int NuFileRead(int file, void *dst, int size);

// FUNCTION: LEGOBATMAN 0x0070b190
int NuAnimDataFindVersion(char *path) {
  unsigned int header[3] = {0};
  int file = NuFileOpen(path, 0);
  if (file != 0) {
    NuFileRead(file, header, sizeof(header));
    NuFileClose(file);
    return (int)header[0];
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x0070b1f0
NUANIMDATACHUNK *NuAnimDataChunkCreate(int curve_set_count) {
  NUANIMDATACHUNK *chunk =
      (NUANIMDATACHUNK *)NuMemAllocFn(sizeof(NUANIMDATACHUNK), __FILE__, 0x51d);
  memset(chunk, 0, sizeof(NUANIMDATACHUNK));
  chunk->curve_set_count = curve_set_count;
  chunk->curve_sets = (NUANIMCURVESET **)NuMemAllocFn(
      curve_set_count * sizeof(void *), __FILE__, 0x521);
  memset(chunk->curve_sets, 0, curve_set_count * sizeof(void *));
  return chunk;
}

typedef struct nuanimdata_s {
  unsigned int pad00[2];
  int chunk_count;                // 0x08
  NUANIMDATACHUNK **chunks;       // 0x0c
  NUANIMDATACHUNK *chunk_data[1]; // 0x10
} NUANIMDATA;

// FUNCTION: LEGOBATMAN 0x0070b250
NUANIMDATA *NuAnimDataCreate(int chunk_count) {
  unsigned int size = chunk_count * sizeof(void *) + 0x10;
  NUANIMDATA *animation = (NUANIMDATA *)NuMemAllocFn(size, __FILE__, 0x530);
  memset(animation, 0, size);
  animation->chunks = animation->chunk_data;
  animation->chunk_count = chunk_count;
  return animation;
}

// FUNCTION: LEGOBATMAN 0x0070b290
NUANIMCURVESET *NuAnimCurveSetCreate(int curve_count) {
  NUANIMCURVESET *set = 0;
  if (curve_count != 0) {
    set =
        (NUANIMCURVESET *)NuMemAllocFn(sizeof(NUANIMCURVESET), __FILE__, 0x561);
    memset(set, 0, sizeof(NUANIMCURVESET));
    set->count = (signed char)curve_count;
    set->curves = (NUANIMCURVE **)NuMemAllocFn(curve_count * sizeof(void *),
                                               __FILE__, 0x568);
    memset(set->curves, 0, curve_count * sizeof(void *));
    set->curve_flags =
        NuMemAllocFn(curve_count * sizeof(void *), __FILE__, 0x56d);
    memset(set->curve_flags, 0, curve_count * sizeof(void *));
  }
  return set;
}

// FUNCTION: LEGOBATMAN 0x0070b310
void NuAnimCurveDestroy(NUANIMCURVE *curve) {
  if (curve->data != 0)
    NuMemFreeFn(curve->data, __FILE__, 0x577);
  NuMemFreeFn(curve, __FILE__, 0x578);
}

// FUNCTION: LEGOBATMAN 0x0070b350
void NuAnimCurveSetDestroy(NUANIMCURVESET *set, int destroy_curves) {
  if (set == 0)
    return;
  if (set->curves != 0) {
    if (destroy_curves != 0) {
      for (int i = 0; i < set->count; i++) {
        if (set->curves[i] != 0)
          NuAnimCurveDestroy(set->curves[i]);
      }
    }
    NuMemFreeFn(set->curves, __FILE__, 0x58d);
  }
  if (set->curve_flags != 0)
    NuMemFreeFn(set->curve_flags, __FILE__, 0x591);
  NuMemFreeFn(set, __FILE__, 0x593);
}

// GLOBAL: LEGOBATMAN 0x029f3efc
void *JointProcAnimFn;

// FUNCTION: LEGOBATMAN 0x0070b410
void SetProceduralAnimationFn(void *function) { JointProcAnimFn = function; }

typedef struct nuanimbuff_s {
  int joint_count;  // 0x00
  short max_joints; // 0x04
  short pad06;
  void *joints;               // 0x08
  unsigned char *joint_flags; // 0x0c
} NUANIMBUFF;

// GLOBAL: LEGOBATMAN 0x029f3ef8
extern NUANIMBUFF *globalbuffer;

extern "C" void *NuScratchAlloc32(int size);
extern "C" void NuScratchRelease(void);

#include "../numath/nuvec4.h"

#include "../../gameapi/gameobject_unk.h"

#include "../nucore/common.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct ANI3_JOINT { // size 0x30
  NUVEC4 translation;       // 0x00
  NUVEC4 rotation;          // 0x10
  NUVEC4 scale;             // 0x20
} ANI3_JOINT;

// TCS layout, from saga-pc nu2api/numath/nuang.h
typedef i32 NUANG;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// height first (as it does for radius in collision_max.x/z). Swaps, locals,
// chained stores, declaration order and later statements don't move it.
void GameObjectOrigin(GameObject_s *object);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070b610
ANI3_BUFFER *NuAnimBuffCreate(i32 max_joints, VARIPTR *buffer, VARIPTR) {
  ANI3_BUFFER *anim_buffer = (ANI3_BUFFER *)((buffer->addr + 15) & ~15u);
  buffer->addr = ((buffer->addr + 15) & ~15u) + sizeof(ANI3_BUFFER);
  anim_buffer->joints = (ANI3_JOINT *)((buffer->addr + 15) & ~15u);
  buffer->addr = ((buffer->addr + 15) & ~15u) + max_joints * 48;
  anim_buffer->joint_flags = buffer->u8_ptr;
  buffer->addr += max_joints;
  anim_buffer->max_joints = max_joints;
  anim_buffer->joint_count = 0;
  return anim_buffer;
}

// FUNCTION: LEGOBATMAN 0x0070b6c0
void NuAnimBuffCreateScratch(NUANIMBUFF *buffer) {
  if (buffer == 0)
    return;
  buffer->max_joints = globalbuffer->max_joints;
  buffer->joint_count = 0;
  buffer->joints = NuScratchAlloc32((buffer->max_joints * 3 + 3) * 0x10);
  buffer->joints = (void *)(((unsigned int)buffer->joints + 0xf) & ~0xf);
  buffer->joint_flags = (unsigned char *)NuScratchAlloc32(buffer->max_joints);
}

// FUNCTION: LEGOBATMAN 0x0070b710
void NuAnimBuffDestroyScratch(NUANIMBUFF *buffer) {
  if (buffer == 0)
    return;
  NuScratchRelease();
  NuScratchRelease();
  buffer->max_joints = 0;
  buffer->joints = 0;
  buffer->joint_flags = 0;
}

// GLOBAL: LEGOBATMAN 0x029f3e02
extern unsigned char ForceEulerToQuat;

// GLOBAL: LEGOBATMAN 0x029f3f00
extern int NumQuatPushes;

// GLOBAL: LEGOBATMAN 0x029ee7a0
extern unsigned char QuatPushes[4];

// STUB: LEGOBATMAN 0x0070b740
void FUN_0070b740(u32 *a, u32 param) {
  u32 base = param;
  u32 ver = *a;
  i32 idx;
  i32 count;
  u32 *list;
  if ((ver & 0xffffff00) != 0x414e4900 || (ver & 1) != 0)
    return;
  idx = 0;
  if (ver >= 0x414e4938) {
    u32 *t = (u32 *)a[0xf];
    count = idx + 1;
    if (t != 0) {
      t = (u32 *)((u32)t + base);
      a[0xf] = (u32)t;
      t[1] += base;
      t = (u32 *)a[0xf];
      count = *(i16 *)t;
      list = (u32 *)t[1];
      for (i32 i = 0; i < count; i++)
        list[i] += base;
    } else {
      list = (u32 *)param;
    }
  } else {
    count = param;
    list = (u32 *)param;
  }
  for (;;) {
    if (*((u8 *)a + 0x12) == 0) {
      *((u8 *)a + 0x12) = 1;
      if (a[10] != 0)
        a[10] += base;
      if (a[9] != 0)
        a[9] += base;
      if (a[12] != 0)
        a[12] += base;
      if (a[11] != 0)
        a[11] += base;
      if (a[13] != 0)
        a[13] += base;
      if (a[14] != 0)
        a[14] += base;
    }
    ver = *a;
    if (ver < 0x414e4936)
      return;
    if (ver < 0x414e4938) {
      u32 off = a[0xf];
      if (off == 0)
        return;
      base += off;
      a = (u32 *)((u32)a + off);
    } else {
      idx++;
      if (idx == count)
        return;
      base = list[idx];
      a = (u32 *)base;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0070b860
unsigned char NuAnimSetUseQuatsFlag(unsigned char enabled) {
  unsigned char previous = ForceEulerToQuat;
  ForceEulerToQuat = enabled;
  return previous;
}

// FUNCTION: LEGOBATMAN 0x0070b870
unsigned char NuAnimGetUseQuatsFlag(void) { return ForceEulerToQuat; }

// FUNCTION: LEGOBATMAN 0x0070b880
unsigned char NuAnimPushSetUseQuatsFlag(unsigned char enabled) {
  unsigned char previous = ForceEulerToQuat;
  if (NumQuatPushes < 4) {
    QuatPushes[NumQuatPushes++] = ForceEulerToQuat;
    ForceEulerToQuat = enabled;
    return previous;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070b8b0
unsigned char NuAnimPopUseQuatsFlag(void) {
  if (NumQuatPushes != 0) {
    ForceEulerToQuat = QuatPushes[--NumQuatPushes];
    return ForceEulerToQuat;
  }
  return 0;
}

typedef struct ani3_animheader_s {
  unsigned int magic;         // 0x00
  unsigned short node_count;  // 0x04
  unsigned short key_count;   // 0x06
  unsigned short key_stride;  // 0x08
  unsigned short frame_count; // 0x0a
  unsigned short curve_count; // 0x0c
  unsigned short first_frame; // 0x0e
} ANI3_ANIMHEADER;

// FUNCTION: LEGOBATMAN 0x0070b930
int NuAnimNumNodes(void *animation) {
  ANI3_ANIMHEADER *header = (ANI3_ANIMHEADER *)animation;
  if ((header->magic & 0xffffff00) == 0x414e4900)
    return header->node_count;
  return *(short *)((unsigned char *)animation + 4);
}

// FUNCTION: LEGOBATMAN 0x0070b950
extern "C" float NuAnimEndFrame(void *animation_data) {
  ANI3_ANIMHEADER *animation = (ANI3_ANIMHEADER *)animation_data;
  if ((animation->magic & 0xffffff00) == 0x414e4900)
    return (float)animation->first_frame + (float)animation->frame_count;
  return *(float *)animation_data;
}

#include "nuspecial.h"

#include "../numath/nuvec.h"

#include "../numath/numtx.h"

#include "../nucore/common.h"

#include "nuhgobj_unk.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// FUNCTION: LEGOBATMAN 0x0070b990
extern "C" float NuAnimEndFrame_0070b990(void *animation_data) {
  ANI3_ANIMHEADER *animation = (ANI3_ANIMHEADER *)animation_data;
  if ((animation->magic & 0xffffff00) == 0x414e4900) {
    unsigned short override_end = *(unsigned short *)((char *)animation + 0x16);
    if (override_end != 0)
      return (float)override_end;
    return (float)(animation->first_frame + animation->frame_count);
  }
  return *(float *)animation_data;
}

struct GScnEndFrameEntry {
  u16 pad0;
  u16 end_frame;
  char pad4[8];
};
struct GScnEndFrameView {
  char pad0[0x54];
  void **instance_animation_data;
  char pad58[0x1e0 - 0x58];
  GScnEndFrameEntry *end_frame_lookup;
};
struct InstAnimEndFrameView {
  char pad0[0x50];
  u32 flags;
  char pad54[8];
  u16 animation_index;
};

// FUNCTION: LEGOBATMAN 0x0070b9d0
f32 NuGScnInstanceAnimEndFrame(GScnEndFrameView *scene,
                               InstAnimEndFrameView *animation_instance) {
  void *animation_data;
  if (animation_instance == NULL) {
    return 0.0f;
  }
  animation_data =
      scene->instance_animation_data[animation_instance->animation_index];
  if (animation_data != NULL) {
    return NuAnimEndFrame_0070b990(animation_data);
  }
  if ((animation_instance->flags >> 22) == 0 ||
      scene->end_frame_lookup == NULL) {
    return 0.0f;
  }
  return scene->end_frame_lookup[(animation_instance->flags >> 22) - 1]
      .end_frame;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070ba20
i32 findrange(NUHGOBJ_EVAL *object, i32 first_joint) {
  i32 joint_count = object->joint_count;
  NUHGOBJ_EVAL_JOINT *joints = object->joints;
  i32 parent_index = joints[first_joint].parent_index;
  i32 end_joint;
  for (end_joint = first_joint + 1; end_joint < joint_count; ++end_joint) {
    if (joints[end_joint].parent_index == parent_index) {
      return end_joint - 1;
    }
  }
  return end_joint - 1;
}

#include "../../gameapi/gameobject_unk.h"

#define NUANIM_1648_LAST_KEY(keys)                                             \
  ((u16)(((keys)[2] & 0xf000) >> 8 | ((keys)[3] & 0xf000) >> 4 |               \
         (keys)[1] >> 12))

#define NUANIM_1648_VALUE(scale_min, start, end, fraction)                     \
  (((f32)((i32)(end) - (i32)(start)) * (fraction) / 4095.0 + (start)) *        \
       (scale_min)->scale +                                                    \
   (scale_min)->minimum)

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// height first (as it does for radius in collision_max.x/z). Swaps, locals,
// chained stores, declaration order and later statements don't move it.
void GameObjectOrigin(GameObject_s *object);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070ba70
void CalcValue1648Get2Values(char *data, i32 quarter, i32 stride,
                             ANI3_SCALEMIN *scale_min, f32 *first,
                             f32 *second) {
  u16 *keys = (u16 *)data;
  u16 *next = (u16 *)(data + stride);
  f32 fraction;

  switch (quarter) {
  case 0:
    fraction = keys[1] & 0xfff;
    *first = NUANIM_1648_VALUE(scale_min, keys[0], next[0], fraction);
    fraction = keys[2] & 0xfff;
    *second = NUANIM_1648_VALUE(scale_min, keys[0], next[0], fraction);
    break;
  case 1:
    fraction = keys[2] & 0xfff;
    *first = NUANIM_1648_VALUE(scale_min, keys[0], next[0], fraction);
    fraction = keys[3] & 0xfff;
    *second = NUANIM_1648_VALUE(scale_min, keys[0], next[0], fraction);
    break;
  case 2:
    fraction = keys[3] & 0xfff;
    *first = NUANIM_1648_VALUE(scale_min, keys[0], next[0], fraction);
    fraction = NUANIM_1648_LAST_KEY(keys);
    *second = NUANIM_1648_VALUE(scale_min, keys[0], next[0], fraction);
    break;
  case 3:
    fraction = NUANIM_1648_LAST_KEY(keys);
    *first = NUANIM_1648_VALUE(scale_min, keys[0], next[0], fraction);
    fraction = next[1] & 0xfff;
    *second = NUANIM_1648_VALUE(scale_min, next[0],
                                next[(u32)stride / sizeof(u16)], fraction);
    break;
  }
}

#define ANI3_NODE_SCALE_COMPENSATE                                             \
  0x10 /* the parent's scale is divided out                                    \
        */

#define ANI3_NODE_SCALE 0x8

#define ANI3_NODE_BIND_ROTATION                                                \
  0x20 /* the rotation is applied on top of the joint's bind matrix */

#define PC_LEGACY_LIMIT_ANGLE(destination, maximum, minimum)                   \
  do {                                                                         \
    (destination) = (i32)((u32)(destination) & 0xffff);                        \
    if ((destination) >= 0x8000)                                               \
      (destination) -= 0x10000;                                                \
    if ((destination) > (maximum))                                             \
      (destination) = (maximum);                                               \
    else if ((destination) < (minimum))                                        \
      (destination) = (minimum);                                               \
  } while (0)

#define PC_NUANG_PER_RADIAN 10430.3779296875

#define ANI3_NODE_ROTATION 0x1

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/numath/nuang.h
typedef i32 NUANG;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef union DWA_CURVE_CELL { // size 0x4
  f32 constant;
  void *encoded;
} DWA_CURVE_CELL;

static void Nu3dIncludesMtxFlipZ(NUMTX *matrix) {
  matrix->m02 = -matrix->m02;
  matrix->m12 = -matrix->m12;
  matrix->m20 = -matrix->m20;
  matrix->m21 = -matrix->m21;
  matrix->m23 = -matrix->m23;
  matrix->m32 = -matrix->m32;
}

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);

void NuMtxPreTranslate(numtx_s *m, nuvec_s *t);

void NuMtxTranslate(numtx_s *m, nuvec_s *v);

void NuMtxScaleVU0(NUMTX *, NUVEC *);

void NuMtxPreScaleVU0(NUMTX *matrix, NUVEC *scale);

static void Nu3dIncludesVecZero(NUVEC *v) { v->x = v->y = v->z = 0.0f; }

void NuMtxMulRVU0(NUMTX *, NUMTX *, NUMTX *);

void NuMtxSetRotateXYZVU0(NUMTX *matrix, struct NUANGVEC *angles);

f32 NuAnimCurve2CalcValEx(DWA_CURVE_CELL *, NUANIM_TIME2 *, u32);

void NuMtxSetIdentity(numtx_s *m);

struct GlobalBufView {
  char pad0[8];
  f32 *animation_values;
};
typedef struct ani3_playheader_s { // size 0x3c
  i32 magic;                       // 0x00
  u16 node_count;                  // 0x04
  u16 key_count;                   // 0x06
  u16 key_stride;                  // 0x08
  u16 frame_count;                 // 0x0a
  u16 curve_count;                 // 0x0c
  u16 first_frame;                 // 0x0e
  u8 end_frame;                    // 0x10
  u8 constant_index;               // 0x11
  u8 fixed_up;                     // 0x12
  u8 format_flags;                 // 0x13
  u16 next_block;                  // 0x14
  u16 declared_end_frame;          // 0x16
  u32 pad18;                       // 0x18
  f32 minimum;                     // 0x1c
  f32 scale;                       // 0x20
  ANI3_SCALEMIN *scale_min;        // 0x24
  i16 *constants;                  // 0x28
  u16 *curve_types;                // 0x2c
  u8 *keys;                        // 0x30
  u8 *node_flags;                  // 0x34
  void *extra_data;                // 0x38
} ANI3_PLAYHEADER;

extern "C" f32 NuFmax(f32 a, f32 b);
f32 FUN_0070bd00(char *data, i32 quarter, i32 stride, f32 fraction,
                 ANI3_SCALEMIN *scale_min);
f32 FUN_0070bf70(char *data, i32 quarter, i32 stride, f32 fraction,
                 ANI3_SCALEMIN *scale_min);
void FUN_0070dd40(ANI3_PLAYHEADER *anim, f32 frame, f32 *values, i32 node,
                  char *curve_mask);

static inline f32 Ani3GetBlend6(u32 bits, i32 sub_key) {
  return (f32)((bits >> (sub_key * 6)) & 0x3f) * 0.01587302f;
}

// A type 6 key (4 bytes: an 8-bit value plus four 6-bit blend weights) mixed
// with the next key `stride` bytes on, at `quarter`/4 of the way.
// FUNCTION: LEGOBATMAN 0x0070bf70
f32 FUN_0070bf70(char *data, i32 quarter, i32 stride, f32 fraction,
                 ANI3_SCALEMIN *scale_min) {
  u32 word = *(u32 *)data;
  u32 blend_bits = word >> 8;
  u32 value0 = (u8)word;
  u32 v = *(u32 *)(data + stride);
  u32 value1 = (u8)v;
  f32 blend = Ani3GetBlend6(blend_bits, quarter);
  f32 start;
  if (quarter < 3) {
    start = (f32)value0;
    blend = (Ani3GetBlend6(blend_bits, quarter + 1) - blend) * fraction + blend;
    return (((f32)value1 - start) * blend + start) * scale_min->scale +
           scale_min->minimum;
  } else {
    f32 a;
    f32 b;
    f32 next = (f32)value1;
    start = (f32)value0;
    a = (next - start) * blend + start;
    b = ((f32)(u8)data[stride * 2] - next) * Ani3GetBlend6(v >> 8, 0) + next;
    return ((b - a) * fraction + a) * scale_min->scale + scale_min->minimum;
  }
}

// STUB: LEGOBATMAN 0x0070c110
void FUN_0070c110(unsigned char *data, int off, int idx, float *scale,
                  float *out0, float *out1) {
  unsigned int w = *(unsigned int *)data;
  unsigned int w2 = *(unsigned int *)(data + off);
  unsigned int bits = w >> 8;
  int sh = idx * 6;
  float lo = (float)(w & 0xff);
  float hi = (float)(w2 & 0xff);
  float range = hi - lo;
  float t = (float)((bits >> sh) & 0x3f);
  *out0 = (lo + t * 0.015873015873015872 * range) * scale[0] + scale[1];
  if (idx < 3) {
    float t2 = (float)((bits >> (sh + 6)) & 0x3f);
    *out1 = (lo + t2 * 0.015873015873015872 * range) * scale[0] + scale[1];
  } else {
    float lo2 = (float)data[idx * 2];
    float r2 = lo2 - lo;
    float t2 = (float)((w2 >> 8) & 0x3f);
    *out1 = (lo + t2 * 0.015873015873015872 * r2) * scale[0] + scale[1];
  }
}
// GLOBAL: LEGOBATMAN 0x029f3e01
extern u8 ForcePlayEndFrame;
// GLOBAL: LEGOBATMAN 0x029f3e02
extern u8 ForceEulerToQuat;
// GLOBAL: LEGOBATMAN 0x00897c0c
extern u8 CurveGroupMasks[];
// GLOBAL: LEGOBATMAN 0x00897c10
extern u8 KeyStructSizes[];

void NuEulerToQuatUnk(NUQUAT *q, i32 ax, i32 ay, i32 az);
void FUN_0070c110(unsigned char *data, int quarter, int stride, float *scale,
                  float *out0, float *out1);
// GLOBAL: LEGOBATMAN 0x00969630
extern struct numtx_s vumtx_identity;

// Quaternion joint player (saga-pc ANI_SimpleAni3PlayerV4Joint_EulerQuat with
// the original's 6th argument, the object whose int at +0x168 is the joint
// capacity; joints past the clip up to that capacity are reset).
// STUB: LEGOBATMAN 0x0070c240
i32 FUN_0070c240(ANI3_PLAYHEADER *anim, f32 frame, ANI3_BUFFER *buffer,
                 i32 joint_count, i32 first_joint, void *object) {
  u8 *node_flags = anim->node_flags;
  i32 whole;
  i32 quarter;
  f32 fraction;
  f32 *out;
  u16 *curve_types;
  u8 *keys;
  u16 *constants;
  ANI3_SCALEMIN *scale_min;
  i32 stride;
  i32 count;
  i32 group;
  i32 i;
  u8 *end_flags;
  u8 *joint_flags;
  u8 flags;
  u16 type;
#define ANI_OBJ_MAX_JOINTS (*(i32 *)((char *)object + 0x168))

  buffer->use_quaternions = 1;
  if (anim->key_count == 1) {
    frame = 0.0f;
  } else {
    f32 last_key = (f32)(anim->key_count - 1);
    f32 key = frame - (f32)(i32)anim->first_frame;
    key = key * last_key;
    frame = key / (anim->frame_count - 1);
    if (frame < 0.0f) {
      frame = 0.0f;
    }
    if (frame >= last_key) {
      frame = last_key;
    }
  }
  out = buffer->animation_values;
  whole = (i32)frame;
  fraction = frame - (f32)whole;
  scale_min = anim->scale_min;
  quarter = whole & 3;
  constants = (u16 *)anim->constants - 16;
  curve_types = anim->curve_types;
  stride = anim->key_stride;
  keys = anim->keys + whole / 4 * stride;
  count = joint_count;
  if (first_joint + count > ANI_OBJ_MAX_JOINTS) {
    count = ANI_OBJ_MAX_JOINTS - first_joint;
  }
  if (anim->node_count < count) {
    count = anim->node_count;
  }
  joint_flags = buffer->joint_flags + first_joint;
  end_flags = node_flags + first_joint;
  for (; node_flags < end_flags; ++node_flags) {
    flags = *node_flags;
    for (group = 0; group < 3; ++group) {
      if ((flags & CurveGroupMasks[group]) == 0) {
        out += 4;
        curve_types += 3;
      } else {
        for (i = 0; i < 3; ++i) {
          type = *curve_types++;
          if (type < 16) {
            keys += KeyStructSizes[type];
            ++scale_min;
          }
        }
        out += 4;
      }
    }
  }
  end_flags += count;
  for (; node_flags < end_flags; ++node_flags) {
    flags = *node_flags;
    *joint_flags++ = flags;
    for (group = 0; group < 3; ++group) {
      if ((flags & CurveGroupMasks[group]) == 0) {
        if (group == 0) {
          out[0] = out[1] = out[2] = 0.0f;
        } else if (group == 1) {
          out[0] = out[1] = out[2] = 0.0f;
          out[3] = 1.0f;
        } else {
          out[0] = out[1] = out[2] = 1.0f;
        }
        out += 4;
        curve_types += 3;
      } else if (group == 1) {
        f32 first[3];
        f32 second[3];
        __declspec(align(16)) NUQUAT first_quat;
        __declspec(align(16)) NUQUAT second_quat;
        i32 constant_count = 0;
        for (i = 0; i < 3; ++i) {
          type = *curve_types++;
          switch (type) {
          case 6:
            FUN_0070c110(keys, quarter, stride, (f32 *)scale_min, &first[i],
                         &second[i]);
            keys += 4;
            ++scale_min;
            break;
          case 7:
            CalcValue1648Get2Values((char *)keys, quarter, stride, scale_min,
                                    &first[i], &second[i]);
            keys += 8;
            ++scale_min;
            break;
          default:
            ++constant_count;
            first[i] = second[i] =
                (f32)constants[type] * anim->scale + anim->minimum;
            break;
          }
        }
        if (constant_count == 3) {
          NuEulerToQuatUnk((NUQUAT *)out, (i32)(first[0] * (f64)10430.378f),
                           (i32)(first[1] * (f64)10430.378f),
                           (i32)(first[2] * (f64)10430.378f));
        } else {
          __m128 products;
          __m128 result;
          f32 dot;
          NuEulerToQuatUnk(&first_quat, (i32)(first[0] * (f64)10430.378f),
                           (i32)(first[1] * (f64)10430.378f),
                           (i32)(first[2] * (f64)10430.378f));
          NuEulerToQuatUnk(&second_quat, (i32)(second[0] * (f64)10430.378f),
                           (i32)(second[1] * (f64)10430.378f),
                           (i32)(second[2] * (f64)10430.378f));
          products = _mm_mul_ps(_mm_load_ps(&second_quat.x),
                                _mm_load_ps(&first_quat.x));
          products =
              _mm_add_ps(_mm_shuffle_ps(products, products, 0x4e), products);
          _mm_store_ss(
              &dot,
              _mm_add_ss(_mm_shuffle_ps(products, products, 0xb1), products));
          if (dot < 0.0f) {
            _mm_store_ps(
                &second_quat.x,
                _mm_sub_ps(_mm_setzero_ps(), _mm_load_ps(&second_quat.x)));
          }
          result = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(_mm_load_ps(&second_quat.x),
                                                    _mm_load_ps(&first_quat.x)),
                                         _mm_set1_ps(fraction)),
                              _mm_load_ps(&first_quat.x));
          products = _mm_mul_ps(result, result);
          products =
              _mm_add_ps(_mm_shuffle_ps(products, products, 0x4e), products);
          products =
              _mm_add_ps(_mm_shuffle_ps(products, products, 0xb1), products);
          products = _mm_div_ss(_mm_load_ps((f32 *)&vumtx_identity),
                                _mm_sqrt_ss(products));
          _mm_store_ps(
              out, _mm_mul_ps(_mm_shuffle_ps(products, products, 0), result));
        }
        out += 4;
      } else {
        for (i = 3; i != 0; --i) {
          type = *curve_types++;
          switch (type) {
          case 6:
            *out = FUN_0070bf70((char *)keys, quarter, stride, fraction,
                                scale_min);
            keys += 4;
            ++scale_min;
            break;
          case 7:
            *out = FUN_0070bd00((char *)keys, quarter, stride, fraction,
                                scale_min);
            keys += 8;
            ++scale_min;
            break;
          default:
            *out = (f32)constants[type] * anim->scale + anim->minimum;
            break;
          }
          ++out;
        }
        ++out;
      }
    }
  }
  if (first_joint + count < ANI_OBJ_MAX_JOINTS) {
    u8 *tail_end = end_flags + (ANI_OBJ_MAX_JOINTS - first_joint - count);
    if (node_flags < tail_end) {
      i32 n = tail_end - node_flags;
      do {
        *joint_flags++ = 0;
        out[2] = out[1] = out[0] = 0.0f;
        out[6] = out[5] = out[4] = 0.0f;
        out[7] = out[10] = out[9] = out[8] = 1.0f;
      } while (--n != 0);
    }
  }
  return 0;
}

// STUB: LEGOBATMAN 0x0070c860
i32 FUN_0070c860(ANI3_PLAYHEADER *anim, f32 frame, ANI3_BUFFER *buffer,
                 i32 joint_count, i32 first_joint, void *object) {
  i32 whole;
  i32 quarter;
  f32 fraction;
  f32 *out;
  u16 *curve_types;
  u8 *keys;
  u16 *constants;
  ANI3_SCALEMIN *scale_min;
  i32 stride;
  i32 count;
  i32 group;
  i32 i;
  u8 *node_flags;
  u8 *end_flags;
  u8 *joint_flags;
  u8 flags;
  u16 type;

  if (ForceEulerToQuat != 0) {
    return FUN_0070c240(anim, frame, buffer, joint_count, first_joint, object);
  }
  buffer->use_quaternions = 0;
  node_flags = anim->node_flags;
  if (anim->key_count == 1) {
    frame = 0.0f;
  } else {
    f32 last_key;
    frame -= (f32)(i32)anim->first_frame;
    last_key = (f32)(anim->key_count - 1);
    frame *= last_key;
    frame /= anim->frame_count - 1;
    frame = NuFmax(frame, 0.0f);
    last_key = (f32)(anim->key_count - 1);
    if (frame >= last_key) {
      frame = last_key;
    }
  }
  out = buffer->animation_values;
  whole = (i32)frame;
  curve_types = anim->curve_types;
  scale_min = anim->scale_min;
  fraction = frame - whole;
  stride = anim->key_stride;
  quarter = whole & 3;
  constants = (u16 *)anim->constants - 16;
  keys = anim->keys + whole / 4 * stride;
  count = joint_count;
  if (anim->node_count < count) {
    count = anim->node_count;
  }
  joint_flags = buffer->joint_flags + first_joint;
  end_flags = node_flags + first_joint;
  for (; node_flags < end_flags; ++node_flags) {
    flags = *node_flags;
    for (group = 0; group < 3; ++group) {
      if ((flags & CurveGroupMasks[group]) == 0) {
        out += 4;
        curve_types += 3;
      } else {
        for (i = 0; i < 3; ++i) {
          type = *curve_types++;
          if (type < 16) {
            keys += 4;
            ++scale_min;
          }
        }
        out += 4;
      }
    }
  }
  end_flags += count;
  for (; node_flags < end_flags; ++node_flags) {
    flags = *node_flags;
    *joint_flags++ = flags;
    for (group = 0; group < 3; ++group) {
      if ((flags & CurveGroupMasks[group]) == 0) {
        if (group != 2) {
          out[0] = out[1] = out[2] = 0.0f;
        } else {
          out[0] = out[1] = out[2] = 1.0f;
        }
        out += 4;
        curve_types += 3;
      } else {
        for (i = 3; i != 0; --i) {
          type = *curve_types++;
          switch (type) {
          case 6:
            *out = FUN_0070bf70((char *)keys, quarter, stride, fraction,
                                scale_min);
            keys += 4;
            ++scale_min;
            break;
          case 7:
            *out = FUN_0070bd00((char *)keys, quarter, stride, fraction,
                                scale_min);
            keys += 8;
            ++scale_min;
            break;
          default:
            *out = (f32)constants[type] * anim->scale + anim->minimum;
            break;
          }
          ++out;
        }
        ++out;
      }
    }
  }
  return 0;
}

extern "C" f32 NuFsqrt(f32 f);
void NuQuatHarmonize(NUQUAT *a, NUQUAT *b);
void FUN_0068a430(NUQUAT *out, NUQUAT *a, NUQUAT *b, f32 blend);

// Blend variant of the Quat3 player (saga-pc
// ANI_SimpleAni3PlayerV4Joint_Blend_Quat3): the quaternion w comes from
// sqrt(1 - x*x - y*y - z*z); sampled rotations are slerped onto the buffer.
// STUB: LEGOBATMAN 0x0070cbb0
i32 FUN_0070cbb0(ANI3_PLAYHEADER *anim, f32 frame, ANI3_BUFFER *buffer,
                 f32 blend, i32 joint_count, i32 first_joint, f32 *root) {
  f32 inverse_blend = 1.0f - blend;
  u8 *node_flags = anim->node_flags;
  f32 key;
  f32 *out;
  i32 whole;
  i32 quarter;
  f32 fraction;
  i32 stride;
  u8 *keys;
  u16 *constants;
  ANI3_SCALEMIN *scale_min;
  u16 *curve_types;
  i32 count;
  u8 *end_flags;
  u8 *joint_flags;
  i32 group;
  i32 i;
  u8 flags;
  u16 type;

  key = frame - (f32)anim->first_frame;
  key = key * (anim->key_count - 1);
  frame = key / (anim->frame_count - 1);
  frame = NuFmax(frame, 0.0f);
  if (frame >= anim->key_count) {
    frame = (f32)(anim->key_count - 1);
  }
  out = buffer->animation_values;
  whole = (i32)frame;
  fraction = frame - (f32)whole;
  quarter = whole & 3;
  curve_types = anim->curve_types;
  scale_min = anim->scale_min;
  stride = anim->key_stride;
  constants = (u16 *)anim->constants - 16;
  keys = anim->keys + whole / 4 * stride;
  count = joint_count;
  if (anim->node_count < count) {
    count = anim->node_count;
  }
  end_flags = node_flags + first_joint;
  joint_flags = buffer->joint_flags + first_joint;
  if (first_joint != 0) {
    root = 0;
  }
  for (; node_flags < end_flags; ++node_flags) {
    flags = *node_flags;
    for (group = 0; group < 3; ++group) {
      if ((flags & CurveGroupMasks[group]) == 0) {
        out += 4;
        curve_types += 3;
      } else {
        for (i = 0; i < 3; ++i) {
          type = *curve_types++;
          if (type < 16) {
            keys += KeyStructSizes[type];
            ++scale_min;
          }
        }
        out += 4;
      }
    }
  }
  end_flags += count;
  for (; node_flags < end_flags; ++node_flags) {
    flags = *node_flags;
    *joint_flags++ |= flags;
    for (group = 0; group < 3; ++group) {
      if ((flags & CurveGroupMasks[group]) == 0) {
        if (group == 0) {
          out[0] *= inverse_blend;
          out[1] *= inverse_blend;
          out[2] *= inverse_blend;
          curve_types += 3;
          if (root != 0) {
            root[0] = root[1] = root[2] = 0.0f;
            root = 0;
          }
        } else if (group == 1) {
          __m128 rotation;
          __m128 squared;
          out[0] *= inverse_blend;
          out[1] *= inverse_blend;
          out[2] *= inverse_blend;
          out[3] = inverse_blend * out[3] + blend;
          curve_types += 3;
          rotation = _mm_load_ps(out);
          squared = _mm_mul_ps(rotation, rotation);
          squared = _mm_add_ps(_mm_shuffle_ps(squared, squared, 0x4e), squared);
          squared = _mm_add_ps(_mm_shuffle_ps(squared, squared, 0xb1), squared);
          squared = _mm_div_ss(_mm_load_ps((f32 *)&vumtx_identity),
                               _mm_sqrt_ss(squared));
          _mm_store_ps(
              out, _mm_mul_ps(_mm_shuffle_ps(squared, squared, 0), rotation));
        } else {
          out[0] = out[0] * inverse_blend + blend;
          out[1] = out[1] * inverse_blend + blend;
          out[2] = out[2] * inverse_blend + blend;
          curve_types += 3;
        }
        out += 4;
      } else if (group == 1) {
        __declspec(align(16)) f32 second[4];
        __declspec(align(16)) f32 first[4];
        __declspec(align(16)) NUQUAT sampled;
        __m128 result;
        __m128 squared;
        for (i = 0; i < 3; ++i) {
          type = *curve_types++;
          switch (type) {
          case 6:
            FUN_0070c110(keys, quarter, stride, (f32 *)scale_min, &first[i],
                         &second[i]);
            keys += 4;
            ++scale_min;
            break;
          case 7:
            CalcValue1648Get2Values((char *)keys, quarter, stride, scale_min,
                                    &first[i], &second[i]);
            keys += 8;
            ++scale_min;
            break;
          default:
            second[i] = first[i] =
                (f32)constants[type] * anim->scale + anim->minimum;
            break;
          }
        }
        first[3] = NuFsqrt(1.0f - (first[0] * first[0] + first[1] * first[1] +
                                   first[2] * first[2]));
        second[3] =
            NuFsqrt(1.0f - (second[0] * second[0] + second[1] * second[1] +
                            second[2] * second[2]));
        NuQuatHarmonize((NUQUAT *)first, (NUQUAT *)second);
        result = _mm_add_ps(
            _mm_mul_ps(_mm_sub_ps(_mm_load_ps(second), _mm_load_ps(first)),
                       _mm_set1_ps(fraction)),
            _mm_load_ps(first));
        squared = _mm_mul_ps(result, result);
        squared = _mm_add_ps(_mm_shuffle_ps(squared, squared, 0x4e), squared);
        squared = _mm_add_ps(_mm_shuffle_ps(squared, squared, 0xb1), squared);
        squared = _mm_div_ss(_mm_load_ps((f32 *)&vumtx_identity),
                             _mm_sqrt_ss(squared));
        _mm_store_ps(&sampled.x,
                     _mm_mul_ps(_mm_shuffle_ps(squared, squared, 0), result));
        FUN_0068a430((NUQUAT *)out, (NUQUAT *)out, &sampled, blend);
        out += 4;
      } else {
        for (i = 0; i < 3; ++i) {
          f32 value;
          f32 delta;
          type = *curve_types++;
          if (type == 6) {
            value = FUN_0070bf70((char *)keys, quarter, stride, fraction,
                                 scale_min);
            keys += 4;
            ++scale_min;
          } else if (type == 7) {
            value = FUN_0070bd00((char *)keys, quarter, stride, fraction,
                                 scale_min);
            keys += 8;
            ++scale_min;
          } else {
            value = (f32)constants[type] * anim->scale + anim->minimum;
          }
          delta = value - *out;
          if (root != 0) {
            if (i == 0) {
              root[0] = value;
            } else if (i == 1) {
              root[1] = value;
            } else {
              root[2] = -value;
              root = 0;
            }
          }
          *out = delta * blend + *out;
          ++out;
        }
        ++out;
      }
    }
  }
  return 0;
}

// Blend variant of the quaternion player (saga-pc
// ANI_SimpleAni3PlayerV4Joint_Blend_EulerQuat) with the original's extra
// arguments: `root` is a whole joint (0x30 B) that receives the first joint's
// sampled pose, and `object` holds the joint capacity at +0x168.
// STUB: LEGOBATMAN 0x0070d1e0
i32 FUN_0070d1e0(ANI3_PLAYHEADER *anim, f32 frame, ANI3_BUFFER *buffer,
                 f32 blend, i32 joint_count, i32 first_joint, f32 *root,
                 void *object) {
  f32 inverse_blend = 1.0f - blend;
  __declspec(align(16)) NUQUAT identity = {0.0f, 0.0f, 0.0f, 1.0f};
  f32 *root_start = root;
  u8 *node_flags = anim->node_flags;
  f32 *out;
  i32 whole;
  i32 quarter;
  f32 fraction;
  i32 stride;
  u8 *keys;
  u16 *constants;
  ANI3_SCALEMIN *scale_min;
  u16 *curve_types;
  i32 count;
  u8 *end_flags;
  u8 *joint_flags;
  i32 group;
  i32 i;
  u8 flags;
  u16 type;

  frame = frame - (f32)anim->first_frame;
  frame = frame * (anim->key_count - 1);
  if (anim->frame_count > 1) {
    frame = frame / (anim->frame_count - 1);
  }
  frame = NuFmax(frame, 0.0f);
  if (frame >= anim->key_count) {
    frame = (f32)(anim->key_count - 1);
  }
  out = buffer->animation_values;
  whole = (i32)frame;
  fraction = frame - (f32)whole;
  quarter = whole & 3;
  curve_types = anim->curve_types;
  scale_min = anim->scale_min;
  stride = anim->key_stride;
  constants = (u16 *)anim->constants - 16;
  keys = anim->keys + whole / 4 * stride;
  count = joint_count;
  if (first_joint + count > *(i32 *)((char *)object + 0x168)) {
    count = *(i32 *)((char *)object + 0x168) - first_joint;
  }
  if (anim->node_count < count) {
    count = anim->node_count;
  }
  joint_flags = buffer->joint_flags + first_joint;
  end_flags = node_flags + first_joint;
  if (first_joint != 0) {
    root = 0;
  } else if (root != 0) {
    f32 zero = 0.0f;
    f32 one = 1.0f;
    root[2] = zero;
    root[1] = zero;
    root[0] = zero;
    root[6] = zero;
    root[5] = zero;
    root[4] = zero;
    root[7] = one;
    root[10] = one;
    root[9] = one;
    root[8] = one;
  }
  if (node_flags < end_flags) {
    out += (end_flags - node_flags) * 12;
    for (; node_flags < end_flags; ++node_flags) {
      flags = *node_flags;
      for (group = 0; group < 3; ++group) {
        if ((flags & CurveGroupMasks[group]) == 0) {
          curve_types += 3;
        } else {
          for (i = 0; i < 3; ++i) {
            type = *curve_types++;
            if (type < 16) {
              keys += KeyStructSizes[type];
              ++scale_min;
            }
          }
        }
      }
    }
  }
  end_flags += count;
  for (; node_flags < end_flags; ++node_flags) {
    flags = *node_flags;
    *joint_flags++ |= flags;
    for (group = 0; group < 3; ++group) {
      if ((flags & CurveGroupMasks[group]) == 0) {
        if (group == 0) {
          out[0] *= inverse_blend;
          out[1] *= inverse_blend;
          out[2] *= inverse_blend;
        } else if (group == 1) {
          NUQUAT current = *(NUQUAT *)out;
          __m128 products;
          __m128 result;
          f32 dot;
          products =
              _mm_mul_ps(_mm_load_ps(&identity.x), _mm_load_ps(&current.x));
          products =
              _mm_add_ps(_mm_shuffle_ps(products, products, 0x4e), products);
          _mm_store_ss(
              &dot,
              _mm_add_ss(_mm_shuffle_ps(products, products, 0xb1), products));
          if (dot < 0.0f) {
            _mm_store_ps(&identity.x, _mm_sub_ps(_mm_setzero_ps(),
                                                 _mm_load_ps(&identity.x)));
          }
          result = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(_mm_load_ps(&identity.x),
                                                    _mm_load_ps(&current.x)),
                                         _mm_set1_ps(blend)),
                              _mm_load_ps(&current.x));
          products = _mm_mul_ps(result, result);
          products =
              _mm_add_ps(_mm_shuffle_ps(products, products, 0x4e), products);
          products =
              _mm_add_ps(_mm_shuffle_ps(products, products, 0xb1), products);
          products = _mm_div_ss(_mm_load_ps((f32 *)&vumtx_identity),
                                _mm_sqrt_ss(products));
          _mm_store_ps(
              out, _mm_mul_ps(_mm_shuffle_ps(products, products, 0), result));
        } else {
          out[0] = out[0] * inverse_blend + blend;
          out[1] = out[1] * inverse_blend + blend;
          out[2] = out[2] * inverse_blend + blend;
        }
        out += 4;
        curve_types += 3;
      } else if (group == 1) {
        __declspec(align(16)) f32 second[3];
        __declspec(align(16)) f32 first[3];
        __declspec(align(16)) NUQUAT first_quat;
        __declspec(align(16)) NUQUAT second_quat;
        __declspec(align(16)) NUQUAT sampled;
        __m128 products;
        __m128 result;
        f32 dot;
        for (i = 0; i < 3; ++i) {
          type = *curve_types++;
          switch (type) {
          case 6:
            FUN_0070c110(keys, quarter, stride, (f32 *)scale_min, &first[i],
                         &second[i]);
            keys += 4;
            ++scale_min;
            break;
          case 7:
            CalcValue1648Get2Values((char *)keys, quarter, stride, scale_min,
                                    &first[i], &second[i]);
            keys += 8;
            ++scale_min;
            break;
          default:
            second[i] = first[i] =
                (f32)constants[type] * anim->scale + anim->minimum;
            break;
          }
        }
        NuEulerToQuatUnk(&first_quat, (i32)(first[0] * (f64)10430.378f),
                         (i32)(first[1] * (f64)10430.378f),
                         (i32)(first[2] * (f64)10430.378f));
        NuEulerToQuatUnk(&second_quat, (i32)(second[0] * (f64)10430.378f),
                         (i32)(second[1] * (f64)10430.378f),
                         (i32)(second[2] * (f64)10430.378f));
        products =
            _mm_mul_ps(_mm_load_ps(&first_quat.x), _mm_load_ps(&second_quat.x));
        products =
            _mm_add_ps(_mm_shuffle_ps(products, products, 0x4e), products);
        _mm_store_ss(&dot, _mm_add_ss(_mm_shuffle_ps(products, products, 0xb1),
                                      products));
        if (dot < 0.0f) {
          _mm_store_ps(&first_quat.x, _mm_sub_ps(_mm_setzero_ps(),
                                                 _mm_load_ps(&first_quat.x)));
        }
        result = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(_mm_load_ps(&first_quat.x),
                                                  _mm_load_ps(&second_quat.x)),
                                       _mm_set1_ps(fraction)),
                            _mm_load_ps(&second_quat.x));
        products = _mm_mul_ps(result, result);
        products =
            _mm_add_ps(_mm_shuffle_ps(products, products, 0x4e), products);
        products =
            _mm_add_ps(_mm_shuffle_ps(products, products, 0xb1), products);
        products = _mm_div_ss(_mm_load_ps((f32 *)&vumtx_identity),
                              _mm_sqrt_ss(products));
        _mm_store_ps(&sampled.x,
                     _mm_mul_ps(_mm_shuffle_ps(products, products, 0), result));
        FUN_0068a430((NUQUAT *)out, (NUQUAT *)out, &sampled, blend);
        if (root != 0) {
          *(NUQUAT *)(root + 4) = sampled;
        }
        out += 4;
      } else {
        for (i = 0; i < 3; ++i) {
          f32 value;
          f32 delta;
          type = *curve_types++;
          if (type == 6) {
            value = FUN_0070bf70((char *)keys, quarter, stride, fraction,
                                 scale_min);
            keys += 4;
            ++scale_min;
          } else if (type == 7) {
            value = FUN_0070bd00((char *)keys, quarter, stride, fraction,
                                 scale_min);
            keys += 8;
            ++scale_min;
          } else {
            value = (f32)constants[type] * anim->scale + anim->minimum;
          }
          if (root != 0) {
            root[group * 4 + i] = value;
          }
          delta = value - *out;
          *out = delta * blend + *out;
          ++out;
        }
        ++out;
      }
    }
    root = 0;
  }
  if (root_start != 0) {
    root_start[2] = -root_start[2];
  }
  return 0;
}

int FUN_0073c990(f32 v);

// STUB: LEGOBATMAN 0x0070d900
i32 FUN_0070d900(ANI3_PLAYHEADER *anim, f32 frame, ANI3_BUFFER *buffer,
                 f32 blend, i32 joint_count, i32 first_joint, f32 *root,
                 void *object) {
  f32 inverse_blend = 1.0f - blend;
  i32 whole;
  i32 quarter;
  f32 fraction;
  f32 *out;
  u16 *curve_types;
  u8 *keys;
  u16 *constants;
  ANI3_SCALEMIN *scale_min;
  i32 stride;
  i32 count;
  i32 group;
  i32 i;
  u8 *node_flags;
  u8 *end_flags;
  u8 *joint_flags;
  u8 flags;
  u16 type;

  if (buffer->use_quaternions != 0) {
    return FUN_0070d1e0(anim, frame, buffer, blend, joint_count, first_joint,
                        root, object);
  }
  node_flags = anim->node_flags;
  frame -= (f32)(i32)anim->first_frame;
  frame *= (f32)(anim->key_count - 1);
  frame /= (f32)(anim->frame_count - 1);
  frame = NuFmax(frame, 0.0f);
  if (!((f32)anim->key_count > frame)) {
    frame = (f32)(anim->key_count - 1);
  }
  out = buffer->animation_values;
  whole = (i32)frame;
  curve_types = anim->curve_types;
  scale_min = anim->scale_min;
  fraction = frame - whole;
  stride = anim->key_stride;
  quarter = whole & 3;
  constants = (u16 *)anim->constants - 16;
  keys = anim->keys + whole / 4 * stride;
  count = joint_count;
  if (anim->node_count < count) {
    count = anim->node_count;
  }
  joint_flags = buffer->joint_flags + first_joint;
  end_flags = node_flags + first_joint;
  if (first_joint != 0) {
    root = 0;
  } else if (root != 0) {
    root[0] = root[1] = root[2] = 0.0f;
    root[4] = root[5] = root[6] = 0.0f;
    root[8] = root[9] = root[10] = 1.0f;
  }
  for (; node_flags < end_flags; ++node_flags) {
    flags = *node_flags;
    for (group = 0; group < 3; ++group) {
      if ((flags & CurveGroupMasks[group]) == 0) {
        out += 4;
        curve_types += 3;
      } else {
        for (i = 0; i < 3; ++i) {
          type = *curve_types++;
          if (type < 16) {
            keys += KeyStructSizes[type];
            ++scale_min;
          }
        }
        out += 4;
      }
    }
  }
  end_flags += count;
  for (; node_flags < end_flags; ++node_flags) {
    flags = *node_flags;
    *joint_flags++ |= flags;
    for (group = 0; group < 3; ++group) {
      if ((flags & CurveGroupMasks[group]) == 0) {
        if (group != 2) {
          out[0] *= inverse_blend;
          out[1] *= inverse_blend;
          out[2] *= inverse_blend;
        } else {
          out[0] = out[0] * inverse_blend + blend;
          out[1] = out[1] * inverse_blend + blend;
          out[2] = out[2] * inverse_blend + blend;
        }
        out += 4;
        curve_types += 3;
      } else {
        for (i = 0; i < 3; ++i) {
          f32 value;
          f32 delta;
          type = *curve_types++;
          switch (type) {
          case 6:
            value = FUN_0070bf70((char *)keys, quarter, stride, fraction,
                                 scale_min);
            keys += 4;
            ++scale_min;
            break;
          case 7:
            value = FUN_0070bd00((char *)keys, quarter, stride, fraction,
                                 scale_min);
            keys += 8;
            ++scale_min;
            break;
          default:
            value = (f32)constants[type] * anim->scale + anim->minimum;
            break;
          }
          if (root != 0) {
            root[group * 4 + i] = value;
          }
          delta = value - *out;
          if (group == 1 &&
              (delta > 3.1415927410125732 || delta < -3.1415927410125732)) {
            i32 angle =
                FUN_0073c990(delta * 65536.0 / 6.2831854820251465) & 0xffff;
            if (angle >= 0x8000) {
              angle -= 0x10000;
            }
            delta = (f32)(angle * 9.58738019107841e-05);
          }
          *out = delta * blend + *out;
          ++out;
        }
        ++out;
      }
    }
    root = 0;
  }
  return 0;
}

// STUB: LEGOBATMAN 0x0070dd40
void FUN_0070dd40(ANI3_PLAYHEADER *anim, f32 frame, f32 *values, i32 node,
                  char *curve_mask) {
  i32 curve_count;
  i32 n;
  f32 fraction;
  i32 stride;
  i32 quarter;
  i16 *constants;
  u16 *curve_constants;
  i32 whole_key;
  u16 *types;
  u8 *keys;
  u8 *force_zero;
  ANI3_SCALEMIN *scale_min;
  u16 type;
  i32 curve;

  curve_count = anim->curve_count;
  if (ForcePlayEndFrame != 0 && anim->end_frame != 0) {
    frame = (f32)(anim->key_count + anim->end_frame - 4);
  } else if (anim->key_count == 1) {
    frame = 0.0f;
  } else {
    f32 last_key;
    frame -= (f32)(i32)anim->first_frame;
    last_key = (f32)(anim->key_count - 1);
    frame *= last_key;
    frame /= anim->frame_count - 1;
    frame = NuFmax(frame, 0.0f);
    last_key = (f32)(anim->key_count - 1);
    if (frame >= last_key) {
      frame = last_key;
    }
  }
  whole_key = (i32)frame;
  types = anim->curve_types;
  force_zero = (u8 *)(types + anim->node_count * anim->curve_count);
  stride = anim->key_stride;
  fraction = frame - whole_key;
  constants = anim->constants;
  curve_constants = (u16 *)constants + anim->constant_index - 16;
  scale_min = anim->scale_min;
  quarter = whole_key & 3;
  keys = anim->keys + whole_key / 4 * stride;
  for (n = 0; n < node; ++n) {
    for (curve = 0; curve < curve_count; ++curve) {
      type = *types++;
      ++force_zero;
      if (type < 16) {
        keys += KeyStructSizes[type];
        ++scale_min;
      }
    }
  }

  for (curve = 0; curve < curve_count; ++curve, ++values, ++force_zero) {
    f32 key_fraction;
    type = *types++;
    if (curve_mask != NULL) {
      if (curve != *curve_mask) {
        switch (type) {
        case 6:
          keys += 4;
          ++scale_min;
          break;
        case 7:
          keys += 8;
          ++scale_min;
          break;
        case 8:
        case 10:
          keys += 4;
          break;
        }
        continue;
      }
      ++curve_mask;
    }

    if ((*force_zero & 1) != 0) {
      key_fraction = 0.0f;
    } else {
      key_fraction = fraction;
    }
    switch (type) {
    case 6:
      *values =
          FUN_0070bf70((char *)keys, quarter, stride, key_fraction, scale_min);
      keys += 4;
      ++scale_min;
      break;
    case 7:
      *values =
          FUN_0070bd00((char *)keys, quarter, stride, key_fraction, scale_min);
      keys += 8;
      ++scale_min;
      break;
    case 8:
      *values = (f32)constants[keys[quarter]];
      keys += 4;
      break;
    case 10:
      *(i32 *)values =
          constants[keys[quarter] + 1] | (constants[keys[quarter]] << 16);
      keys += 4;
      break;
    default:
      *values = (f32)curve_constants[type] * anim->scale + anim->minimum;
      break;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0070e060
f32 *NuAnimCurveExtractAllNodeCurves_3(void *anim, i32 node, f32 frame,
                                       char *curve_mask) {
  f32 *values = ((GlobalBufView *)globalbuffer)->animation_values;
  FUN_0070dd40((ANI3_PLAYHEADER *)anim, frame - 1.0, values, node, curve_mask);
  return values;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070e760
void PCBuildLegacySkeletalJoint(DWA_CURVE_CELL *curves, i8 *formats,
                                u8 node_flags, NUANIM_TIME2 *time,
                                NUHGOBJ_EVAL_JOINT *joint, NUVEC *scale,
                                NUVEC *parent_scale, NUMTX *matrix,
                                NUHGOBJ_JOINT_OVERRIDE *override,
                                NUVEC *root_translation,
                                NUVEC *locator_translation) {
  NUVEC translation;
  NUANGVEC angles;
  NUVEC negative_pivot;
  u8 override_flags;
  if (root_translation != NULL) {
    root_translation->x = root_translation->y = root_translation->z = 0.0f;
  }
  if (locator_translation != NULL) {
    locator_translation->x = locator_translation->y = locator_translation->z =
        0.0f;
  }
  override_flags = override != NULL ? override->flags : 0;

  if ((node_flags & ANI3_NODE_ROTATION) == 0 && (override_flags & 1) == 0) {
    NuMtxSetIdentity(matrix);
  } else {
    NUVEC rotation;
    if ((node_flags & ANI3_NODE_ROTATION) != 0) {
      rotation.x = formats[3] == 0 ? curves[3].constant
                                   : NuAnimCurve2CalcValEx(&curves[3], time,
                                                           (u32)formats[3]);
      rotation.y = formats[4] == 0 ? curves[4].constant
                                   : NuAnimCurve2CalcValEx(&curves[4], time,
                                                           (u32)formats[4]);
      rotation.z = formats[5] == 0 ? curves[5].constant
                                   : NuAnimCurve2CalcValEx(&curves[5], time,
                                                           (u32)formats[5]);
    } else {
      rotation.x = rotation.y = rotation.z = 0.0f;
    }
    if ((override_flags & 1) != 0) {
      rotation.x = override->rotation.x + rotation.x;
      rotation.y = override->rotation.y + rotation.y;
      rotation.z = override->rotation.z + rotation.z;
      angles.x = (i32)(rotation.x * PC_NUANG_PER_RADIAN);
      angles.y = (i32)(rotation.y * PC_NUANG_PER_RADIAN);
      angles.z = (i32)(rotation.z * PC_NUANG_PER_RADIAN);
      if ((override_flags & 8) != 0) {
        PC_LEGACY_LIMIT_ANGLE(angles.x, override->rotation_max[0],
                              override->rotation_min[0]);
      }
      if ((override_flags & 0x10) != 0) {
        PC_LEGACY_LIMIT_ANGLE(angles.y, override->rotation_max[1],
                              override->rotation_min[1]);
      }
      if ((override_flags & 0x20) != 0) {
        PC_LEGACY_LIMIT_ANGLE(angles.z, override->rotation_max[2],
                              override->rotation_min[2]);
      }
    } else {
      angles.x = (i32)(rotation.x * PC_NUANG_PER_RADIAN);
      angles.y = (i32)(rotation.y * PC_NUANG_PER_RADIAN);
      angles.z = (i32)(rotation.z * PC_NUANG_PER_RADIAN);
    }
    NuMtxSetRotateXYZVU0(matrix, &angles);
  }
  if ((node_flags & ANI3_NODE_BIND_ROTATION) != 0) {
    NuMtxMulRVU0(matrix, matrix, &joint->bind_matrix);
  }

  if ((node_flags & ANI3_NODE_SCALE) == 0 && (override_flags & 4) == 0) {
    /* Original three DWORD loads/stores: preserve all IEEE payload bits. */
    memcpy(scale, parent_scale, sizeof(*scale));
  } else {
    if ((node_flags & ANI3_NODE_SCALE) != 0) {
      scale->x = formats[6] == 0
                     ? curves[6].constant
                     : NuAnimCurve2CalcValEx(&curves[6], time, (u32)formats[6]);
      scale->y = formats[7] == 0
                     ? curves[7].constant
                     : NuAnimCurve2CalcValEx(&curves[7], time, (u32)formats[7]);
      scale->z = formats[8] == 0
                     ? curves[8].constant
                     : NuAnimCurve2CalcValEx(&curves[8], time, (u32)formats[8]);
    } else {
      Nu3dIncludesVecZero(scale);
    }
    if ((override_flags & 4) != 0) {
      scale->x = (f32)((f64)scale->x + override->scale.x);
      scale->y = scale->y + override->scale.y;
      scale->z = scale->z + override->scale.z;
    }
    NuMtxPreScaleVU0(matrix, scale);
    scale->x = scale->x * parent_scale->x;
    scale->y = scale->y * parent_scale->y;
    scale->z = scale->z * parent_scale->z;
  }
  if ((node_flags & ANI3_NODE_SCALE_COMPENSATE) != 0) {
    NUVEC reciprocal;
    /* Equality detects either signed zero; unordered values proceed to
     * reciprocal just as original x87 parity tests, no NaN safety guard. */
    if (parent_scale->x == 0.0f || parent_scale->y == 0.0f ||
        parent_scale->z == 0.0f) {
      reciprocal.x = 0.0f;
      reciprocal.y = 0.0f;
      reciprocal.z = 0.0f;
    } else {
      reciprocal.x = (f32)(1.0 / parent_scale->x);
      reciprocal.y = (f32)(1.0 / parent_scale->y);
      reciprocal.z = (f32)(1.0 / parent_scale->z);
    }
    NuMtxScaleVU0(matrix, &reciprocal);
    scale->x = scale->x * reciprocal.x;
    scale->y = scale->y * reciprocal.y;
    scale->z = scale->z * reciprocal.z;
  }

  /* Translation is always evaluated, independent of node flag2. */
  translation.x = formats[0] == 0 ? curves[0].constant
                                  : NuAnimCurve2CalcValEx(&curves[0], time,
                                                          (u32)formats[0]);
  translation.y = formats[1] == 0 ? curves[1].constant
                                  : NuAnimCurve2CalcValEx(&curves[1], time,
                                                          (u32)formats[1]);
  translation.z = formats[2] == 0 ? curves[2].constant
                                  : NuAnimCurve2CalcValEx(&curves[2], time,
                                                          (u32)formats[2]);
  if (root_translation != NULL) {
    root_translation->x = translation.x;
    root_translation->y = translation.y;
    root_translation->z = -translation.z;
  }
  if ((override_flags & 2) != 0) {
    translation.x = (f32)((f64)translation.x + override->translation.x);
    translation.y = translation.y + override->translation.y;
    translation.z = translation.z + override->translation.z;
  }
  NuMtxTranslate(matrix, &translation);
  if ((joint->flags & 8) != 0) {
    NuMtxPreTranslate(matrix, &joint->pivot);
    negative_pivot.x = -joint->pivot.x;
    negative_pivot.y = -joint->pivot.y;
    negative_pivot.z = -joint->pivot.z;
    NuMtxTranslate(matrix, &negative_pivot);
    if (locator_translation != NULL) {
      NuVecMtxRotate(locator_translation, &joint->pivot, matrix);
      NuVecSub(locator_translation, locator_translation, &joint->pivot);
      locator_translation->z = (f32)(locator_translation->z * -1.0);
    }
  }
  Nu3dIncludesMtxFlipZ(matrix);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070ece0
void NuAnimCurve2SetApplyToJoint(DWA_CURVE_CELL *curves, i8 *formats,
                                 u8 node_flags, NUANIM_TIME2 *time,
                                 NUHGOBJ_EVAL_JOINT *joint, NUVEC *scale,
                                 NUVEC *parent_scale, NUMTX *matrix,
                                 NUHGOBJ_JOINT_OVERRIDE *joint_override) {
  PCBuildLegacySkeletalJoint(curves, formats, node_flags, time, joint, scale,
                             parent_scale, matrix, joint_override, NULL, NULL);
}

// GLOBAL: LEGOBATMAN 0x029f3f04
extern i32 special_debug;

// FUNCTION: LEGOBATMAN 0x0072c750
void NuAnimDataChunkDestroy(NUANIMDATACHUNK *chunk) {
  int destroy_curves = chunk->shared_data == 0;

  for (int i = 0; i < chunk->curve_set_count; i++) {
    if (chunk->curve_sets[i] != 0) {
      NuAnimCurveSetDestroy(chunk->curve_sets[i], destroy_curves);
    }
  }

  if (chunk->curve_data != 0) {
    NuMemFreeFn(chunk->curve_data, __FILE__, 0x551);
  }
  if (chunk->shared_data != 0) {
    NuMemFreeFn(chunk->shared_data, __FILE__, 0x553);
  }
  if (chunk->curve_sets != 0) {
    NuMemFreeFn(chunk->curve_sets, __FILE__, 0x556);
  }
  NuMemFreeFn(chunk, __FILE__, 0x558);
}

void NuDisplayListUpdateSpecial(struct nuhspecial_s *special);

#define NUSPECIAL_LEGACY_OF(handle) ((NUSPECIAL_LEGACY *)(handle)->special)

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct nuspecial_legacy_s { // size 0x4c
  NUMTX matrix;                     // 0x00
  struct nuinstance_s *instance;    // 0x40
  char *name;                       // 0x44
  u32 flags;                        // 0x48
} NUSPECIAL_LEGACY;

void NuDisplayListBurstRndrSpecial(struct nuhspecial_s *handle, u32 count,
                                   struct numtx_s *matrices, i32 clip);

i32 NuRndrGobj(void *object, struct numtx_s *matrix);

struct SpecialEndInstance {
  char pad0[0x48];
  void *animation;
};
struct SpecialEndLegacy {
  char pad0[0x40];
  SpecialEndInstance *instance;
};
struct SpecialEndDisplay {
  char pad0[0xc4];
  void *instance_animation;
};
struct SpecialEndView {
  GScnEndFrameView *scene;
  SpecialEndLegacy *special;
  SpecialEndDisplay *display_special;
};

// FUNCTION: LEGOBATMAN 0x0072c7f0
f32 NuSpecialGetAnimEndFrame(SpecialEndView *special) {
  SpecialEndLegacy *legacy;
  SpecialEndDisplay *display;
  InstAnimEndFrameView *animation_instance;
  GScnEndFrameView *fallback_table;
  void *animation;
  void *animation_data;
  u32 animation_index;

  if (special == NULL || special->scene == NULL) {
    return 0.0f;
  }
  legacy = special->special;
  if (legacy != NULL) {
    animation = legacy->instance->animation;
  } else {
    display = special->display_special;
    if (display == NULL || display->instance_animation == (void *)-1 ||
        display->instance_animation == NULL) {
      return 0.0f;
    }
    animation = display->instance_animation;
  }
  if (animation == NULL) {
    return 0.0f;
  }

  animation_instance = (InstAnimEndFrameView *)animation;
  animation_data =
      special->scene
          ->instance_animation_data[animation_instance->animation_index];
  if (animation_data != NULL) {
    return NuAnimEndFrame_0070b990(animation_data);
  }

  animation_index = animation_instance->flags >> 22;
  if (animation_index == 0) {
    return 0.0f;
  }
  fallback_table = special->scene;
  if (fallback_table->end_frame_lookup == NULL) {
    return 0.0f;
  }
  return (f32)fallback_table->end_frame_lookup[animation_index - 1].end_frame;
}

struct Unk0072d640Anim {
  char pad0[0x34];
  unsigned char *node_flags;
};
struct Unk0072d640Vals {
  f32 translation[3];
  f32 rot[3];
  NUVEC scale;
};
struct Unk0072d640Ang {
  i32 x, y, z;
};
int FUN_0073c990(f32 v);
void NuMtxSetRotateXYZUnk(numtx_s *m, Unk0072d640Ang *a);
void NuMtxPreScale(numtx_s *m, nuvec_s *s);

// FUNCTION: LEGOBATMAN 0x0072d640
void FUN_0072d640(Unk0072d640Anim *anim, i32 node, f32 frame, numtx_s *matrix) {
  Unk0072d640Ang angles;
  u32 flags = anim->node_flags[node];
  Unk0072d640Vals *values =
      (Unk0072d640Vals *)((GlobalBufView *)globalbuffer)->animation_values;
  FUN_0070dd40((ANI3_PLAYHEADER *)anim, frame - 1.0, (f32 *)values, node, 0);
  if (flags & 1) {
    angles.x = (i32)(i64)(values->rot[0] * 10430.3779296875);
    angles.y = (i32)(i64)(values->rot[1] * 10430.3779296875);
    angles.z = (i32)(i64)(values->rot[2] * 10430.3779296875);
    NuMtxSetRotateXYZUnk(matrix, &angles);
  } else {
    NuMtxSetIdentity(matrix);
  }
  if (flags & 8) {
    NuMtxPreScale(matrix, &values->scale);
  }
  NuMtxTranslate(matrix, (nuvec_s *)values);
  Nu3dIncludesMtxFlipZ(matrix);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0072d7c0
void NuSpecialBurstDrawAt(nuhspecial_s *special, u32 count, NUMTX *matrices,
                          i32 clip) {
  NUSPECIAL_LEGACY *runtime;
  nuhspecial_s *handle = special;
  if (handle == NULL || handle->scene == NULL) {
    return;
  }

  runtime = NUSPECIAL_LEGACY_OF(handle);
  if (runtime != NULL && runtime->instance != NULL) {
    /* Legacy specials draw their scene object once per matrix. */
    void *object = handle->scene->objects[runtime->instance->object_index];
    i32 i;
    for (i = 0; i < (i32)count; ++i) {
      NuRndrGobj(object, &matrices[i]);
    }
    return;
  }
  if (handle->display_special == NULL) {
    return;
  }
  NuDisplayListBurstRndrSpecial(special, count, matrices, clip);
}

struct SetMtxM {
  f32 m[16];
};
struct SetMtxList {
  char p[0x76];
  u8 vis;
};
struct SetMtxScene {
  char p[0x110];
  SetMtxList *display_list;
};
struct SetMtxLegacy {
  char p[0x40];
  SetMtxM *matrix;
};
struct SetMtxDisplay {
  char p[0x40];
  SetMtxM draw_matrix;
  char p2[0xb8 - 0x80];
  u32 flags;
};
struct SetMtxSpecial {
  SetMtxScene *scene;
  SetMtxLegacy *special;
  SetMtxDisplay *display_special;
};

// FUNCTION: LEGOBATMAN 0x0072d820
void NuSpecialSetDrawMtx(SetMtxSpecial *special, SetMtxM *matrix) {
  SetMtxLegacy *legacy;
  SetMtxDisplay *display;
  SetMtxList *display_list;

  if (special == NULL || special->scene == NULL) {
    return;
  }
  legacy = special->special;
  if (legacy != NULL) {
    *legacy->matrix = *matrix;
    return;
  }
  display = special->display_special;
  display->draw_matrix = *matrix;
  display_list = special->scene->display_list;
  if ((display_list->vis & 1) != 0) {
    NuDisplayListUpdateSpecial((struct nuhspecial_s *)special);
    special->display_special->flags |= 0x400;
  }
}

struct SetPosInstance {
  char pad0[0x30];
  f32 x, y, z;
};
struct SetPosLegacy {
  char pad0[0x40];
  SetPosInstance *instance;
};
struct SetPosDisplay {
  char pad0[0x70];
  f32 x, y, z;
  char pad1[0xb8 - 0x7c];
  u32 flags;
};
struct SetPosList {
  char pad0[0x76];
  u8 vis;
};
struct SetPosScene {
  char pad0[0x110];
  SetPosList *display_list;
};
struct SetPosSpecial {
  SetPosScene *scene;
  SetPosLegacy *special;
  SetPosDisplay *display_special;
};

// FUNCTION: LEGOBATMAN 0x0072d880
void NuSpecialSetDrawPos(SetPosSpecial *special, f32 *position) {
  SetPosList *display_list;
  if (special == NULL || special->scene == NULL) {
    return;
  }
  if (special->special != NULL) {
    special->special->instance->x = position[0];
    special->special->instance->y = position[1];
    special->special->instance->z = position[2];
  } else {
    special->display_special->x = position[0];
    special->display_special->y = position[1];
    special->display_special->z = position[2];
    display_list = special->scene->display_list;
    if ((display_list->vis & 1) != 0) {
      NuDisplayListUpdateSpecial((struct nuhspecial_s *)special);
      special->display_special->flags |= 0x400;
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0072d910
void NuSpecialUpdate(nuhspecial_s *special) {
  if (special == NULL || special->display_special == NULL ||
      special->scene == NULL) {
    return;
  }
  if (special->scene->display_list == NULL ||
      (special->scene->display_list->instance_visibility_enabled & 1) == 0) {
    return;
  }
  special->display_special->flags |= 0x400;
  NuDisplayListUpdateSpecial(special);
}

struct vufnt_s;
typedef struct vufnt_s VUFNT;

void NuQFntMoveRS(void *stream, VUFNT *font, f32 x, f32 y, f32 z);

struct QFntGlyphView {
  u32 a;
  u32 b;
  f32 width;
};
struct QFntView {
  u8 pad0[0x10];
  i32 count;
  f32 height;
  u8 pad18[0x2c - 0x18];
  f32 *scale_x;
  f32 *scale_y;
  QFntGlyphView *glyphs;
  void *unicode_map;
};
u16 UnicodeToIndexFast(void *map, i32 count, u16 unicode);
void NuQFntSetScale2d(VUFNT *font, f32 x_scale, f32 y_scale);
extern u32 g_unk029f3f38;
extern QFntView *g_unk029f3f30;

static inline u16 QFntEncodeM(QFntView *font) {
  if (font == NULL) {
    font = g_unk029f3f30;
  }
  if (font == NULL) {
    return 0xffff;
  }
  return UnicodeToIndexFast(font->unicode_map, font->count, 'M');
}

struct QFntDestroyView {
  char pad0[6];
  u8 flags;
  char pad1[0x39];
  char *material;
};
void NuMtlDestroy(void *material);
void FUN_00728460(int);

// FUNCTION: LEGOBATMAN 0x0072d950
void NuQFntDestroy(VUFNT *fontp) {
  QFntDestroyView *font = (QFntDestroyView *)fontp;
  if (font != NULL) {
    i32 texture_id = *(i16 *)(font->material + 0x74);
    NuMtlDestroy(font->material);
    if ((font->flags & 1) == 0) {
      FUN_00728460(texture_id);
    }
  }
}

struct QFntLoadResult {
  char pad0[0x24];
  f32 scale;
};
extern char g_unk009a2490[];
QFntLoadResult *FUN_0072db00(const char **path, i32 a, i32 b);

extern "C" void *NuPtrBlockFix(void *block);
i32 Unk_AddNativeTex(void *tex);
QFntLoadResult *FUN_0072d980(void *a, i32 b, i32 c, i32 d, void *e, i32 f);

struct RndrMtl;
RndrMtl *FUN_00727b60(i32 a, i32 plane, i32 c);
struct QMtl {
  char pad0[0x40];
  u32 word;
  char pad1[0x54 - 0x44];
  f32 r, g, b;
  char pad2[0x70 - 0x60];
  f32 opacity;
  i16 tex;
  char pad3[0x2c0 - 0x76];
  u16 count;
};
struct QDesc {
  u32 pad0;
  u32 flags;
  char pad1[0x14 - 8];
  i32 map;
  char pad2[0x24 - 0x18];
  u32 colour;
  char pad3[0x2c - 0x28];
  f32 scale;
  char pad4[0x14c - 0x30];
  u32 vfmt;
  char pad5[0x1c0 - 0x150];
  u32 layer;
  char pad6[0x208 - 0x1c4];
};
struct QFntW {
  char pad0[0x2c];
  void *p2c;
  void *p30;
  char pad1[0x3c - 0x34];
  i32 hdr;
  QMtl *material;
  void *p44;
  u32 p48;
};
void FUN_006efa60(QMtl *m, QDesc *d);
void _NuMtlUpdatePS(QMtl *mtl);

// STUB: LEGOBATMAN 0x0072d980
QFntLoadResult *FUN_0072d980(void *a, i32 b, i32 c, i32 d, void *e, i32 f) {
  QDesc description;
  QFntW *font = (QFntW *)a;
  u32 *buffer = (u32 *)e;
  font->material = (QMtl *)FUN_00727b60(1, numtl_renderplane, 0);
  font->material->r = 1.0f;
  font->material->g = 1.0f;
  font->material->b = 1.0f;
  font->material->word = (font->material->word & ~0x1000U) | 0x2000U;
  font->material->word |= 0xc000U;
  font->material->opacity = 1.0f;
  font->material->word = (font->material->word & ~14U) | 1U;
  font->material->word |= 0x40000U;
  font->material->tex = (i16)c;
  font->material->word = (font->material->word & ~0x200U) | 0x100U;
  font->material->word = (font->material->word & ~0x800U) | 0x400U;
  memset(&description, 0, sizeof(description));
  description.scale = 1.0f;
  description.layer |= 0x1000;
  description.flags = 0x1000;
  description.map = c;
  description.colour = 0xffffffff;
  description.vfmt = (description.vfmt & ~0x3000U) | 0x40901U;
  FUN_006efa60(font->material, &description);
  _NuMtlUpdatePS(font->material);
  font->material->count++;
  font->p48 = (*buffer + 15) & ~15U;
  *buffer = ((*buffer + 15) & ~15U) + 0x58;
  font->p44 = (void *)font->p48;
  font->p2c = (char *)font->p48 + 0x50;
  font->p30 = (char *)font->p48 + 0x54;
  font->hdr = 0;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0072db00
__declspec(noinline) QFntLoadResult *FUN_0072db00(const char **path, i32 a,
                                                  i32 b) {
  if (*path == NULL) {
    return NULL;
  }
  i32 *blk = (i32 *)NuPtrBlockFix((void *)*path);
  QFntLoadResult *font = (QFntLoadResult *)blk[0];
  i32 v = blk[1];
  char **pp = (char **)a;
  char *tex = *pp;
  *pp = tex + 0x80;
  *(i32 *)(tex + 0x74) = v;
  *(i32 *)(tex + 0x78) = 0x200000;
  i32 id = Unk_AddNativeTex((void *)tex);
  FUN_0072d980(font, id, 4, 0, pp, b);
  return font;
}

extern "C" __int64 NuFileOpenSize(i32 id);
void Unk_006fcec0(void);

// STUB: LEGOBATMAN 0x0072db50
QFntLoadResult *FUN_0072db50(char *name, u32 *cursor, u32 limit) {
  char path[0x400];
  QFntLoadResult *result;
  if (!NuStrFixExtPlatform(path, name, "fnt", 0x400, "pc")) {
    Unk_006fcec0();
    return result;
  }
  if (*cursor < limit && *cursor != 0 && limit != 0) {
    i32 file = NuFileOpen(path, 0);
    if (file == 0)
      return 0;
    u32 size = (u32)NuFileOpenSize(file);
    u32 old = *cursor;
    u32 aligned = (old + 0x1f) & 0xffffffe0;
    const char *buf = (const char *)aligned;
    *cursor = aligned + size;
    if (aligned + size > limit) {
      *cursor = old;
      return 0;
    }
    NuFileRead(file, (void *)aligned, size);
    NuFileClose(file);
    return FUN_0072db00(&buf, (i32)cursor, limit);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0072dc80
void FUN_0072dc80(i32 a, i32 b) {
  const char *path = g_unk009a2490;
  QFntLoadResult *font = FUN_0072db00(&path, a, b);
  *(QFntLoadResult **)&g_unk029f3f30 = font;
  if (font != NULL) {
    font->scale = 1.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x0072dcb0
void NuQFntSetPointSize(VUFNT *fontp, f32 width, f32 height) {
  u16 glyph_index;
  f32 x_scale;
  f32 y_scale;
  QFntView *font = (QFntView *)fontp;
  if (font == NULL) {
    font = g_unk029f3f30;
  }
  if (font == NULL) {
    return;
  }
  glyph_index = QFntEncodeM(font);
  if (glyph_index != 0xffff) {
    x_scale = (f32)(width * 7.0 / font->glyphs[glyph_index].width);
    y_scale = (f32)(height * 18.0 / font->height);
  } else {
    y_scale = (f32)(height * 18.0 / font->height);
    x_scale = y_scale / height;
  }
  *font->scale_x = x_scale;
  if (g_unk029f3f38 & 4) {
    *font->scale_y = y_scale;
  } else {
    *font->scale_y = (f32)(y_scale * 0.5);
  }
  NuQFntSetScale2d((VUFNT *)font, x_scale, y_scale);
}

// FUNCTION: LEGOBATMAN 0x0072dd90
void NuQFntMove(VUFNT *font, f32 x, f32 y, f32 z) {
  void *stream;
  if (font == NULL) {
    font = system_qfont;
    if (font == NULL) {
      return;
    }
  }
  if (NuQFntMode & 2) {
    stream = NULL;
  } else {
    stream = (char *)*(void **)((char *)font + 0x40) + 4;
  }
  NuQFntMoveRS(stream, font, x, y, z);
}

void NuVpGetPosition2(f32 *x, f32 *y);

extern u32 g_unk029f2b38;
extern i32 g_unk029f2b3c;
extern f32 g_unk029f2b40;
extern f32 g_unk029f2b44;
extern f32 g_unk029f2b48;
extern f32 g_unk029f2b4c;
extern f32 g_unk029f2b50;
extern i32 g_unk029e3ae8;
extern i32 g_unk029e3aec;
extern i32 g_unk029f3f74;
extern i32 g_unk029f3f78;
extern i32 g_unk009a1e40;
extern i32 g_unk009a1e44;

struct QfMtl {
  char pad0[0x40];
  u32 word;
  u32 word2;
  char pad1[0x74 - 0x48];
  i16 texture_id;
  i16 sort_priority;
  char pad2[0x2c0 - 0x78];
  u16 count;
  char pad3[2];
};
struct QfGlyph {
  f32 u0, v0, u1, v1;
  u32 unk;
};
struct QfLegacy {
  char pad0[0xc];
  i16 height;
  char pad1[6];
  i16 baseline;
  i16 ic_gap;
  QfMtl *material;
  i32 glyph_count;
  u8 character_map[256];
  QfGlyph glyphs[256];
};
struct QfRender {
  u32 colour;
  f32 x, y, z;
  char pad[0x40];
  f32 x_scale, y_scale;
};
struct QfDim {
  i32 width;
  i32 height;
};
struct QfVucharidx {
  u16 unicode;
  u16 index;
};
struct QfVufntChar {
  f32 x, y, width;
};
struct QfVufnt {
  u8 unknown_0000[6];
  u16 flags;
  i32 size;
  i32 glyph_count;
  i32 unicode_count;
  f32 height;
  f32 baseline;
  f32 space_width;
  i32 mode;
  f32 ic_gap;
  void *legacy_font;
  f32 *x_scale;
  f32 *y_scale;
  QfVufntChar *glyphs;
  QfVucharidx *unicode_map;
  void *hdr;
  QfMtl *material;
  u32 *color_abgr;
  QfRender *platform_data;
};
extern QfDim **g_unk029f1884;
void Unk_006f01e0(QfMtl *mtl, i32 plane);
void _NuMtlUpdatePS(QfMtl *mtl);
extern "C" void *FUN_0073cb80(void *p, int v, u32 n);

// FUNCTION: LEGOBATMAN 0x0072dde0
QfVufnt *NuQFntCreate(QfLegacy *font, i32 flags, i32 options, VARIPTR *buffer,
                      VARIPTR *end) {
  i32 sort_priority = options >> 16;
  options &= 0xffff;
  f32 width = (f32)g_unk029f1884[font->material->texture_id - 1]->width;
  f32 height = (f32)g_unk029f1884[font->material->texture_id - 1]->height;
  QfVufnt *result = (QfVufnt *)((buffer->addr + 15) & ~15U);
  i32 i;
  i32 index;
  buffer->addr =
      ((buffer->addr + 15) & ~15U) + sizeof(*result) + sizeof(QfRender);
  FUN_0073cb80(result, 0, sizeof(*result) + sizeof(QfRender));
  result->platform_data = (QfRender *)(result + 1);
  result->glyph_count = font->glyph_count;
  result->legacy_font = font;
  result->height = font->height;
  result->baseline = font->baseline;
  result->ic_gap = font->ic_gap;
  result->space_width = font->glyphs[0].u1 * width - font->glyphs[0].u0 * width;
  result->hdr = buffer->void_ptr;
  *buffer->f32_ptr = result->ic_gap;
  buffer->addr += 4;
  *buffer->f32_ptr = result->height;
  buffer->addr += 4;
  *buffer->f32_ptr = 1.0f / width;
  buffer->addr += 4;
  *buffer->f32_ptr = 1.0f / height;
  buffer->addr += 4;
  *(i32 *)buffer->void_ptr = 0;
  buffer->addr += 4;
  *(i32 *)buffer->void_ptr = 0;
  buffer->addr += 4;
  *buffer->f32_ptr = result->space_width;
  buffer->addr += 4;
  *(i32 *)buffer->void_ptr = 0;
  buffer->addr += 4;
  result->x_scale = buffer->f32_ptr;
  *buffer->f32_ptr = 1.0f;
  buffer->addr += 4;
  result->y_scale = buffer->f32_ptr;
  *buffer->f32_ptr = 0.5f;
  buffer->addr += 4;
  result->glyphs = (QfVufntChar *)buffer->void_ptr;
  for (i = 0; i < (font->glyph_count < 256 ? font->glyph_count : 256); ++i) {
    f32 x = font->glyphs[i].u0 * width;
    *buffer->f32_ptr = x;
    buffer->addr += 4;
    *buffer->f32_ptr = font->glyphs[i].v0 * height;
    buffer->addr += 4;
    *buffer->f32_ptr = font->glyphs[i].u1 * width - font->glyphs[i].u0 * width;
    buffer->addr += 4;
  }
  result->unicode_map = (QfVucharidx *)buffer->void_ptr;
  for (i = 0; i < 256; ++i) {
    index = font->character_map[i];
    if (index == 255) {
      index = 0;
    }
    *buffer->char_ptr++ = (char)(i == 32 ? font->glyph_count : index);
  }
  result->material = (QfMtl *)((buffer->addr + 15) & ~15U);
  buffer->addr = ((buffer->addr + 15) & ~15U) + sizeof(QfMtl);
  memcpy(result->material, font->material, sizeof(QfMtl));
  Unk_006f01e0(result->material, options);
  if (flags & 8) {
    result->material->word2 &= ~4U;
  } else {
    result->material->word2 |= 4U;
  }
  result->material->word = (result->material->word & ~0x10000U) | 0x20000U;
  if (flags & 2) {
    result->material->word &= ~15U;
  } else {
    result->material->word = (result->material->word & ~14U) | 1U;
  }
  if (flags & 0x40) {
    result->material->word &= ~0xc000U;
  } else if (flags & 0x20) {
    result->material->word = (result->material->word & ~0x8000U) | 0x4000U;
  } else {
    result->material->word |= 0xc000U;
  }
  if (flags & 4) {
    result->material->word = (result->material->word & ~0x20U) | 0x10U;
  } else if (flags & 0x10) {
    result->material->word = (result->material->word & ~0x10U) | 0x20U;
  } else {
    result->material->word &= ~0x30U;
  }
  result->material->sort_priority = (i16)sort_priority;
  QfMtl *m = result->material;
  _NuMtlUpdatePS(m);
  m->count += 1;
  result->platform_data->x = result->platform_data->y =
      result->platform_data->z = 0.0f;
  return result;
}

// FUNCTION: LEGOBATMAN 0x0072f040
void NuRndrClear(i32 clear_flags, i32 background_colour, f32 alpha) {
  g_unk029f2b40 = alpha;
  g_unk029f2b38 |= clear_flags;
  g_unk029f2b3c = background_colour;
  NuVpGetPosition2(&g_unk029f2b44, &g_unk029f2b48);
  g_unk029f2b4c =
      (f32)(g_unk029e3ae8 * 0.0625 / ((f64)g_unk029f3f74 / g_unk009a1e40));
  g_unk029f2b50 =
      (f32)(g_unk029e3aec * 0.0625 / ((f64)g_unk029f3f78 / g_unk009a1e44));
}

NUMTX *NuCameraGetViewMtx(void);

f32 NuVecNorm(NUVEC *out, NUVEC *input);

void NuMtxGetTranslation(NUMTX *matrix, NUVEC *translation);

NUMTX *NuCameraGetMtx(void);

void NuVecCross(NUVEC *dst, const NUVEC *a, const NUVEC *b);

extern NUMTX g_unk029f3d20;

struct RndrMtl {
  char pad0[0x40];
  u32 word;
  u32 word2;
  char pad1[0x2c0 - 0x48];
  u16 count;
};
extern RndrMtl *g_unk029f3f94;
extern RndrMtl *g_unk029f3f98;
RndrMtl *FUN_00727b60(i32 a, i32 plane, i32 c);
void _NuMtlUpdatePS(RndrMtl *mtl, i32 a);
void FUN_006fceb0(void);
void RenderPostViewportReset(void);

// STUB: LEGOBATMAN 0x0072f140
void NuRndrInitGeneric(void) {
  i32 saved_plane = numtl_renderplane;
  numtl_renderplane = 22;
  if (g_unk029f3f94 == NULL) {
    RndrMtl *material;
    g_unk029f3f94 = FUN_00727b60(1, numtl_renderplane, 0);
    material = g_unk029f3f94;
    material->word = (material->word & 0xff9fbff2u) | 0x00108002;
    _NuMtlUpdatePS(g_unk029f3f94, 0);
    material->count += 1;
  }
  if (g_unk029f3f98 == NULL) {
    RndrMtl *material;
    g_unk029f3f98 = FUN_00727b60(1, numtl_renderplane, 0);
    material = g_unk029f3f98;
    material->word2 &= ~3u;
    material->word = (material->word & 0x806fbff2u) | 0x00608002;
  }
  if (saved_plane >= 24 || saved_plane < 0) {
    FUN_006fceb0();
  }
  numtl_renderplane = saved_plane;
  RenderPostViewportReset();
}

struct NUVISIOCTREENODE {
  NUVEC minimum;
  u32 pad0c;
  NUVEC maximum;
  u32 pad1c;
  NUVISIOCTREENODE *children[8];
  i32 child_count;
  i32 inside_count;       // 0x44
  i32 *inside_instances;  // 0x48
  i32 partial_count;      // 0x4c
  i32 *partial_instances; // 0x50
  i32 pad54;
  f32 far_clip;
};
struct OCTREE_STACK_ENTRY {
  NUVISIOCTREENODE *node;
  i32 next_child;
};
extern i32 OctreeDrawBounds;
i32 FUN_00715be0(NUVEC *, NUVEC *, NUMTX *, f32, i32, f32 *);

// FUNCTION: LEGOBATMAN 0x00715140
static void OctreeSetClipResults(u8 *results, i32 *instances, i32 clip,
                                 i32 count) {
  i32 i;
  for (i = 0; i < count; ++i) {
    i32 instance = instances[i];
    results[instance >> 2] |= (u8)(clip << ((instance & 3) * 2));
  }
}

void NuRndrBoundingBox(NUVEC *, NUVEC *, NUMTX *, u32);

// FUNCTION: LEGOBATMAN 0x0072fc40
void OctreeRndr(u8 *results, NUVISIOCTREENODE *root, i32 instance_count) {
  OCTREE_STACK_ENTRY stack[128];
  i32 depth;
  if (root == NULL || instance_count == 0) {
    return;
  }
  depth = 0;
  stack[0].node = root;
  stack[0].next_child = 0;
  do {
    NUVISIOCTREENODE *node = stack[depth].node;
    f32 distance;
    i32 clip = FUN_00715be0(&node->minimum, &node->maximum, &numtx_identity,
                            node->far_clip, 1, &distance);
    if (clip != 0) {
      if (clip == 1) {
        if (OctreeDrawBounds != 0) {
          NuRndrBoundingBox(&node->minimum, &node->maximum, &numtx_identity,
                            0xff0000ff);
        }
        OctreeSetClipResults(results, node->inside_instances, 1,
                             node->inside_count);
      } else {
        i32 child;
        OctreeSetClipResults(results, node->partial_instances, 2,
                             node->partial_count);
        if (node->child_count == 0 && OctreeDrawBounds != 0) {
          NuRndrBoundingBox(&node->minimum, &node->maximum, &numtx_identity,
                            0xff00ff00);
        }
        child = stack[depth].next_child++;
        if (child != node->child_count) {
          ++depth;
          stack[depth].next_child = 0;
          stack[depth].node = node->children[child];
          continue;
        }
      }
    }
    --depth;
  } while (depth >= 0);
}

#include "../numath/nutrig_unk.h"

void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);
extern f32 g_unk009a6ecc;
extern f32 g_unk029e3b10;
extern f32 g_unk029e3b14;
extern f32 g_unk009a7090[16];

struct Unk0072fd90Cam {
  char pad0[0x40];
  f32 f40;
  char pad44[4];
  f32 f48;
  f32 f4c;
  f32 f50;
  f32 f54;
  f32 f58;
};

// STUB: LEGOBATMAN 0x0072fd90
void FUN_0072fd90(NUMTX *out, NUMTX *in, Unk0072fd90Cam *cam, i32 flag) {
  if (flag == 0) {
    f32 a = (0.0f == cam->f58 ? cam->f50 : cam->f58) - g_unk009a6ecc;
    f32 b = 0.0f == cam->f54 ? cam->f4c : cam->f54;
    f32 h = cam->f40 * 0.5;
    i32 ang = FUN_0073c990(h * 10430.3779296875);
    f32 c = NuSinApprox(ang + 0x4000);
    f32 r = c / NuSinApprox(ang);
    f32 f = cam->f48 * r * g_unk029e3b10;
    memset(g_unk009a7090, 0, 0x40);
    g_unk009a7090[0] = f;
    g_unk009a7090[5] = g_unk029e3b14 * f;
    g_unk009a7090[10] = (a + b) / (a - b);
    g_unk009a7090[11] = 1.0f;
    g_unk009a7090[14] = a * -2.0 * b / (a - b);
    g_unk009a7090[15] = 0.0f;
  }
  NuMtxMulVU0(out, in, (NUMTX *)g_unk009a7090);
}

// FUNCTION: LEGOBATMAN 0x007303c0
void NuMtxCalcFaceY(NUMTX *m, NUVEC *v) {
  NUVEC world_up = {0.0f, 1.0f, 0.0f};
  NUVEC right;
  NUVEC up;
  NUVEC forward;
  NUVEC camera_position;

  NuMtxGetTranslation(&g_unk029f3d20, &camera_position);
  NuVecSub(&forward, &camera_position, v);
  NuVecCross(&right, &world_up, &forward);
  NuVecNorm(&right, &right);
  NuVecCross(&up, &world_up, &right);
  NuVecNorm(&up, &up);

  m->m00 = right.x;
  m->m10 = world_up.x;
  m->m20 = up.x;
  m->m01 = right.y;
  m->m11 = world_up.y;
  m->m21 = up.y;
  m->m02 = right.z;
  m->m12 = world_up.z;
  m->m22 = up.z;
  m->m23 = 0.0f;
  m->m13 = 0.0f;
  m->m03 = 0.0f;
  m->m33 = 1.0f;
  m->m30 = v->x;
  m->m31 = v->y;
  m->m32 = v->z;
}

f32 NuVecDot(NUVEC *a, NUVEC *b);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007304b0
void NuMtxCalcFaceOn(NUMTX *m, NUVEC *v) {
  NUVEC world_up = {0.0f, 1.0f, 0.0f};
  NUVEC right;
  NUVEC up;
  NUVEC forward;
  NUVEC camera_position;
  f32 projection;

  NuMtxGetTranslation(&g_unk029f3d20, &camera_position);
  NuVecSub(&forward, &camera_position, v);
  NuVecNorm(&forward, &forward);

  projection = NuVecDot(&world_up, &forward);
  up.x = world_up.x - forward.x * projection;
  up.y = world_up.y - forward.y * projection;
  up.z = world_up.z - forward.z * projection;
  NuVecNorm(&up, &up);
  NuVecCross(&right, &up, &forward);

  m->m00 = right.x;
  m->m10 = up.x;
  m->m20 = forward.x;
  m->m01 = right.y;
  m->m11 = up.y;
  m->m21 = forward.y;
  m->m02 = right.z;
  m->m12 = up.z;
  m->m22 = forward.z;
  m->m23 = 0.0f;
  m->m13 = 0.0f;
  m->m03 = 0.0f;
  m->m33 = 1.0f;
  m->m30 = v->x;
  m->m31 = v->y;
  m->m32 = v->z;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00730660
extern "C" void NuMtxCalcCheapFaceY(NUMTX *m, NUVEC *position) {
  NUMTX *view = &g_unk009a6ed0;
  NUVEC right;
  NUVEC forward;

  right.x = -view->m00;
  right.y = 0.0f;
  right.z = -view->m20;
  NuVecNorm(&right, &right);
  m->m00 = right.x;
  m->m01 = right.y;
  m->m02 = right.z;
  m->m10 = 0.0f;
  m->m11 = 1.0f;
  m->m12 = 0.0f;
  forward.x = -view->m02;
  forward.y = 0.0f;
  forward.z = -view->m22;
  NuVecNorm(&forward, &forward);
  m->m20 = forward.x;
  m->m21 = forward.y;
  m->m22 = forward.z;
  m->m23 = 0.0f;
  m->m13 = 0.0f;
  m->m03 = 0.0f;
  m->m33 = 1.0f;
  m->m30 = position->x;
  m->m31 = position->y;
  m->m32 = position->z;
}

void NuVecCross(NUVEC *out, const NUVEC *left, const NUVEC *right);
extern NUVEC g_unk029f3d40;

// FUNCTION: LEGOBATMAN 0x00730730
void FUN_00730730(f32 *m, NUVEC *dir) {
  NUVEC *row0 = (NUVEC *)m;
  NUVEC *row1 = (NUVEC *)(m + 4);
  NuVecCross(row0, dir, &g_unk029f3d40);
  NuVecNorm(row0, row0);
  *row1 = *dir;
  NuVecCross((NUVEC *)(m + 8), row0, row1);
  m[11] = 0.0f;
  m[7] = 0.0f;
  m[3] = 0.0f;
  m[14] = 0.0f;
  m[13] = 0.0f;
  m[12] = 0.0f;
  m[15] = 1.0f;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00730790
void NuMtxCalcDebrisFaceOn(NUMTX *m) {
  NUMTX *view = &g_unk009a6ed0;

  m->m00 = -view->m00;
  m->m10 = view->m01;
  m->m20 = -view->m02;
  m->m01 = -view->m10;
  m->m11 = view->m11;
  m->m21 = -view->m12;
  m->m02 = -view->m20;
  m->m12 = view->m21;
  m->m22 = -view->m22;
  m->m03 = m->m13 = m->m23 = 0.0f;
  m->m33 = 1.0f;
}

extern char g_unk029f1a60[0x40];
extern i32 g_nuTimeBarEnabled;
extern RndrMtl *g_unk029f3fdc;
void Unk_006fceb0(void);

struct TbView {
  i32 uses_buffer;
  i32 slot_count;
  i32 *a[8];
  i32 visible;
};

extern TbView *g_timeBarTable[16];
extern i32 g_timeBarEngineColours[];
extern i32 g_timeBarDefaultColours[];

#define TB_ALIGN(x) (((x) + 3) & ~3)
#define TB_FILE                                                                \
  "c:\\tt\\legobatman1_clean\\batman_resub2\\nu2api\\nu3d\\nutimebar_gen.cpp"

// Stand-in for 0x007173c0 (lives in nuportal_unk.cpp): gives FUN_00730810 its
// register convention.
static i32 CreateTimeBar(VARIPTR *buffer, VARIPTR unused, i32 *colours,
                         i32 slot_count) {
  TbView *timebar;
  i32 set;
  i32 i;

  if (buffer != NULL) {
    timebar = (TbView *)TB_ALIGN(buffer->addr);
    buffer->addr = TB_ALIGN(buffer->addr) + 0x2c;
    memset(timebar, 0, 0x2c);
    timebar->a[0] = (i32 *)TB_ALIGN(buffer->addr);
    buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 4;
    timebar->a[1] = (i32 *)TB_ALIGN(buffer->addr);
    buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 4;
    timebar->a[2] = (i32 *)TB_ALIGN(buffer->addr);
    buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 8;
    timebar->a[3] = (i32 *)TB_ALIGN(buffer->addr);
    buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 4;
    timebar->a[4] = (i32 *)TB_ALIGN(buffer->addr);
    buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 4;
    timebar->a[5] = (i32 *)TB_ALIGN(buffer->addr);
    buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 4;
    timebar->a[6] = (i32 *)TB_ALIGN(buffer->addr);
    buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 4;
    timebar->a[7] = (i32 *)TB_ALIGN(buffer->addr);
    buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 4;
    timebar->uses_buffer = 1;
  } else {
    timebar = (TbView *)NuMemAllocFn(0x2c, TB_FILE, 0xf0);
    memset(timebar, 0, 0x2c);
    timebar->a[0] = (i32 *)NuMemAllocFn(slot_count * 4, TB_FILE, 0xf3);
    timebar->a[1] = (i32 *)NuMemAllocFn(slot_count * 4, TB_FILE, 0xf4);
    timebar->a[2] = (i32 *)NuMemAllocFn(slot_count * 8, TB_FILE, 0xf5);
    timebar->a[3] = (i32 *)NuMemAllocFn(slot_count * 4, TB_FILE, 0xf6);
    timebar->a[4] = (i32 *)NuMemAllocFn(slot_count * 4, TB_FILE, 0xf7);
    timebar->a[5] = (i32 *)NuMemAllocFn(slot_count * 4, TB_FILE, 0xf8);
    timebar->a[6] = (i32 *)NuMemAllocFn(slot_count * 4, TB_FILE, 0xf9);
    timebar->a[7] = (i32 *)NuMemAllocFn(slot_count * 4, TB_FILE, 0xfa);
    timebar->uses_buffer = 0;
  }
  memset(timebar->a[0], 0, slot_count * 4);
  memset(timebar->a[1], 0, slot_count * 4);
  memset(timebar->a[2], 0, slot_count * 4);
  memset(timebar->a[3], 0, slot_count * 4);
  memset(timebar->a[4], 0, slot_count * 4);
  memset(timebar->a[5], 0, slot_count * 4);
  memset(timebar->a[6], 0, slot_count * 4);
  memset(timebar->a[7], 0, slot_count * 4);
  for (i = 0; i < 16; i++) {
    if (g_timeBarTable[i] == NULL) {
      g_timeBarTable[i] = timebar;
      set = i - 1;
      goto found;
    }
  }
  Unk_006fceb0();
  set = 0;
found:
  if (colours != NULL) {
    memcpy(timebar->a[5], colours, slot_count * 4);
  } else if (set == -1) {
    memcpy(timebar->a[5], g_timeBarEngineColours, slot_count * 4);
  } else {
    memcpy(timebar->a[5], g_timeBarDefaultColours, slot_count * 4);
  }
  timebar->slot_count = slot_count;
  timebar->visible = set > 0;
  return set;
}

// STUB: LEGOBATMAN 0x00730810
void FUN_00730810(i32 a, i32 b) {
  memset(g_unk029f1a60, 0, 0x40);
  CreateTimeBar((VARIPTR *)a, *(VARIPTR *)&b, NULL, 10);
  CreateTimeBar((VARIPTR *)a, *(VARIPTR *)&b, NULL, 0x10);
  RndrMtl *material = FUN_00727b60(1, numtl_renderplane, 0);
  g_unk029f3fdc = material;
  material->word = (material->word & 0xfffffff2u) | 2;
  _NuMtlUpdatePS(material, 0);
  material->count += 1;
  g_nuTimeBarEnabled = 1;
}
