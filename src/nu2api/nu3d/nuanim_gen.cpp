// nu2api/nu3d/nuanim_gen.cpp: __FILE__ anchor at 0x0072c750
// (NuAnimDataChunkDestroy).

#include "../nucore/nuapi_unk.h"
#include "../nucore/nuthread.h"
#include "../numath/nutrig.h"
#include "nurndrlibscene.h"
#include <stdarg.h>
#include <xmmintrin.h>

#include "../nu2api_types.h"
#include "../nucore/nufile.h"
#include "../nucore/nustring.h"
#include "../numath/numath_types.h"
#include "nu3d_types.h"
#include "numtl.h"
#include "nuqfnt.h"
#include <stdio.h>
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
  NUANIMDATACHUNK *chunk = (NUANIMDATACHUNK *)NuMemAllocFn(
      sizeof(NUANIMDATACHUNK), SOURCE_DIR "\\nu2api\\nu3d\\nuanim_gen.cpp",
      0x51d);
  memset(chunk, 0, sizeof(NUANIMDATACHUNK));
  chunk->curve_set_count = curve_set_count;
  chunk->curve_sets = (NUANIMCURVESET **)NuMemAllocFn(
      curve_set_count * sizeof(void *),
      SOURCE_DIR "\\nu2api\\nu3d\\nuanim_gen.cpp", 0x521);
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
  NUANIMDATA *animation = (NUANIMDATA *)NuMemAllocFn(
      size, SOURCE_DIR "\\nu2api\\nu3d\\nuanim_gen.cpp", 0x530);
  memset(animation, 0, size);
  animation->chunks = animation->chunk_data;
  animation->chunk_count = chunk_count;
  return animation;
}

struct AnimFixHdr0072c390 {
  u32 magic;
  i16 curve_count;
  i16 node_count;
  char pad8[4];
  u32 curves;      // 0x0c
  u32 curve_types; // 0x10
  u32 node_flags;  // 0x14
};
struct AnimFixKeys0072c390 {
  u32 key_mask;
  u32 key_offsets;
  u32 key_data;
};
void FUN_0070b740(u32 *a, u32 param, u32 unused);
struct AnimFixHdr0072c390 *FUN_0072c390(struct AnimFixHdr0072c390 *data,
                                        u32 delta, i32 external_delta,
                                        u32 flags);

struct Hdr00737650 {
  u32 a;
  u32 off;
  u8 *ptr;
};

extern void *NuPtrBlockFix(void *block);

void *FUN_00737650(u16 tag, Hdr00737650 **pp);

// FUNCTION: LEGOBATMAN 0x007398c0
void *FUN_007398c0(Hdr00737650 *block, int tag) {
  int fixed = 0;
  void *r = block;
  if (tag == 0) {
    return 0;
  }
  if ((*(u32 *)((char *)block + 4) & 0xffffff00) == 0x414e4900) {
    fixed = 1;
    r = NuPtrBlockFix(block);
  }
  block = (Hdr00737650 *)r;
  if (fixed == 0) {
    r = FUN_00737650(tag, &block);
  }
  return r;
}

// FUNCTION: LEGOBATMAN 0x00737650
void *FUN_00737650(u16 tag, Hdr00737650 **pp) {
  Hdr00737650 *p = *pp;
  u32 a = p->a;
  if ((p->off & 0xffffff00) == 0x414e4900) {
    return NuPtrBlockFix(p);
  }
  if ((a & 0xffffff00) == 0x414e4900) {
    FUN_0070b740((u32 *)p, (u32)p, 0);
    return p;
  }
  if (a != 2) {
    AnimationDiagnosticNoOp();
  }
  u32 base = (u32)p - p->off;
  (*pp)->ptr =
      (u8 *)FUN_0072c390((struct AnimFixHdr0072c390 *)p->ptr, base, 0, 0);
  *(u16 *)((*pp)->ptr + 0xa) = tag;
  (*pp)->off = (u32)*pp;
  return (*pp)->ptr;
}
#include "../nucore/numem.h"

// FUNCTION: LEGOBATMAN 0x007376e0
void *FUN_007376e0(void **data, VARIPTR *cursor) {
  void *source = *data;
  if (source == 0)
    return 0;
  if ((*(u32 *)source & 0xffffff00) == 0x414e4900) {
    u32 size = FUN_0070ae40((HdrView *)source);
    void *destination = (void *)((cursor->addr + 15) & ~15u);
    cursor->addr = ((cursor->addr + 15) & ~15u) + size;
    *data = destination;
    NuMemCpy(destination, source, size);
    FUN_0070ae80((RelocHdr *)destination,
                 (i32)((u32)destination - (u32)source));
    return destination;
  }
  cursor->addr = (cursor->addr + 15) & ~15u;
  source = *data;
  NuMemCpy(cursor->void_ptr, source, *(i16 *)((char *)source + 0xa));
  u32 delta = cursor->addr - (u32)source;
  void *result =
      (void *)FUN_0072c390((struct AnimFixHdr0072c390 *)source, delta, 0, 0);
  cursor->addr += *(i16 *)((char *)result + 0xa);
  return result;
}

// FUNCTION: LEGOBATMAN 0x0072c390
AnimFixHdr0072c390 *FUN_0072c390(AnimFixHdr0072c390 *data, u32 delta,
                                 i32 external_delta, u32 flags) {
  AnimFixHdr0072c390 *anim;
  AnimFixKeys0072c390 **slot;
  i32 curve_count;
  i32 curve_index;

  if (NuAnimDataBitCountInitialized == 0) {
    buildBitCountTable();
  }
  data = data != NULL ? (AnimFixHdr0072c390 *)((u32)data + delta) : NULL;
  anim = data;
  if (anim != NULL) {
    if ((anim->magic & 0xffffff00) == 0x414e4900) {
      if (external_delta != 0) {
        FUN_0070b740((u32 *)anim, delta, flags);
      } else {
        FUN_0070b740((u32 *)anim, (u32)anim, flags);
      }
      return anim;
    }
    anim->curves = anim->curves != 0 ? anim->curves + delta : 0;
    anim->curve_types = anim->curve_types != 0 ? anim->curve_types + delta : 0;
    anim->node_flags = anim->node_flags != 0 ? anim->node_flags + delta : 0;
    curve_count = anim->node_count * anim->curve_count;
    for (curve_index = 0; curve_index < curve_count; ++curve_index) {
      if (*((u8 *)(anim->curve_types + (u32)curve_index)) != 0) {
        slot = &((AnimFixKeys0072c390 **)anim->curves)[curve_index];
        {
          u32 &value = *(u32 *)slot;
          u32 delta_ = delta;
          value = value != 0 ? value + delta_ : 0;
        }
        AnimFixKeys0072c390 *keys = *slot;
        keys->key_mask = (*slot)->key_mask ? keys->key_mask + delta : 0;
        keys = *slot;
        keys->key_offsets =
            keys->key_offsets != 0 ? keys->key_offsets + delta : 0;
        keys = *slot;
        keys->key_data = keys->key_data != 0 ? keys->key_data + delta : 0;
      }
    }
  }
  return anim;
}
#include <float.h>
struct AnimCurveSet0072c4a0 {
  i32 constant_count; // 0x00
  f32 *constants;     // 0x04
  void **curves;      // 0x08
  signed char count;  // 0x0c
};

struct AnimSharedCurve0072c4a0 {
  u32 pad0;
  u8 *key_data;  // 0x04
  i32 key_count; // 0x08
  u32 padc;
};
struct AnimChunk0072c4a0 {
  i32 curve_set_count;                  // 0x00
  i32 shared_curve_count;               // 0x04
  AnimCurveSet0072c4a0 **curve_sets;    // 0x08
  void *curve_data;                     // 0x0c
  AnimSharedCurve0072c4a0 *shared_data; // 0x10
};
struct AnimData0072c4a0 {
  f32 duration;               // 0x00
  char *name;                 // 0x04
  i32 chunk_count;            // 0x08
  AnimChunk0072c4a0 **chunks; // 0x0c
  AnimChunk0072c4a0 *chunk_data[1];
};

#define NUANIM_FILE SOURCE_DIR "\\nu2api\\nu3d\\nuanim_gen.cpp"
NUANIMCURVESET *NuAnimCurveSetCreate(int curve_count);
f32 NuFileReadFloat(int file);

i32 NuFileReadInt(int file);
u8 NuFileReadUnsignedChar(int file);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0072c4a0
void *_NuAnimDataRead(int file) {
  char *name;
  i32 name_size;
  f32 duration;
  AnimData0072c4a0 *animation;
  i32 chunk_index;

  if (NuAnimDataBitCountInitialized == 0) {
    buildBitCountTable();
  }

  name_size = NuFileReadInt(file);
  if (name_size != 0) {
    name = (char *)NuMemAllocFn(name_size, NUANIM_FILE, 0x4b4);
    NuFileRead(file, name, name_size);
  } else {
    name = NULL;
  }

  duration = NuFileReadFloat(file);
  animation = (AnimData0072c4a0 *)NuAnimDataCreate(NuFileReadInt(file));
  animation->duration = duration;
  animation->name = name;

  for (chunk_index = 0; chunk_index < animation->chunk_count; ++chunk_index) {
    i32 curve_set_count = NuFileReadInt(file);
    AnimChunk0072c4a0 *chunk;
    i32 count;
    i32 set_index;
    AnimSharedCurve0072c4a0 *shared_cursor;
    u8 *curve_data_cursor;

    animation->chunks[chunk_index] =
        (AnimChunk0072c4a0 *)NuAnimDataChunkCreate(curve_set_count);
    chunk = animation->chunks[chunk_index];
    chunk->curve_set_count = curve_set_count;

    count = NuFileReadInt(file);
    if (count != 0) {
      chunk->curve_data = NuMemAllocFn(count * 0x10, NUANIM_FILE, 0x4ce);
      NuFileRead(file, chunk->curve_data, count * 0x10);
    } else {
      chunk->curve_data = NULL;
    }
    curve_data_cursor = (u8 *)chunk->curve_data;

    count = NuFileReadInt(file);
    if (count != 0) {
      chunk->shared_data = (AnimSharedCurve0072c4a0 *)NuMemAllocFn(
          count * 0x10, NUANIM_FILE, 0x4db);
      NuFileRead(file, chunk->shared_data, count * 0x10);
    } else {
      chunk->shared_data = NULL;
    }

    for (set_index = 0; set_index < curve_set_count; ++set_index) {
      i32 curve_count = (signed char)NuFileReadUnsignedChar(file);
      if (curve_count != 0) {
        i32 curve_index;
        chunk->curve_sets[set_index] =
            (AnimCurveSet0072c4a0 *)NuAnimCurveSetCreate(curve_count);
        chunk->curve_sets[set_index]->constant_count = NuFileReadInt(file);
        for (curve_index = 0; curve_index < chunk->curve_sets[set_index]->count;
             ++curve_index) {
          chunk->curve_sets[set_index]->constants[curve_index] =
              NuFileReadFloat(file);
        }
      }
    }

    shared_cursor = chunk->shared_data;
    for (set_index = 0; set_index < chunk->curve_set_count; ++set_index) {
      i32 curve_index;
      if (chunk->curve_sets[set_index] == NULL) {
        continue;
      }
      for (curve_index = 0; curve_index < chunk->curve_sets[set_index]->count;
           ++curve_index) {
        AnimCurveSet0072c4a0 *curve_set = chunk->curve_sets[set_index];
        if (curve_set->constants[curve_index] == (f64)FLT_MAX) {
          AnimSharedCurve0072c4a0 *shared_curve = shared_cursor;
          curve_set->curves[curve_index] = shared_curve;
          ++chunk->shared_curve_count;
          shared_curve->key_data = curve_data_cursor;
          curve_data_cursor += (u32)shared_curve->key_count << 4;
          ++shared_cursor;
        }
      }
    }
  }
  return animation;
}

// FUNCTION: LEGOBATMAN 0x0070b290
NUANIMCURVESET *NuAnimCurveSetCreate(int curve_count) {
  NUANIMCURVESET *set = 0;
  if (curve_count != 0) {
    set = (NUANIMCURVESET *)NuMemAllocFn(
        sizeof(NUANIMCURVESET), SOURCE_DIR "\\nu2api\\nu3d\\nuanim_gen.cpp",
        0x561);
    memset(set, 0, sizeof(NUANIMCURVESET));
    set->count = (signed char)curve_count;
    set->curves = (NUANIMCURVE **)NuMemAllocFn(
        curve_count * sizeof(void *),
        SOURCE_DIR "\\nu2api\\nu3d\\nuanim_gen.cpp", 0x568);
    memset(set->curves, 0, curve_count * sizeof(void *));
    set->curve_flags =
        NuMemAllocFn(curve_count * sizeof(void *),
                     SOURCE_DIR "\\nu2api\\nu3d\\nuanim_gen.cpp", 0x56d);
    memset(set->curve_flags, 0, curve_count * sizeof(void *));
  }
  return set;
}

// FUNCTION: LEGOBATMAN 0x0070b310
void NuAnimCurveDestroy(NUANIMCURVE *curve) {
  if (curve->data != 0)
    NuMemFreeFn(curve->data, SOURCE_DIR "\\nu2api\\nu3d\\nuanim_gen.cpp",
                0x577);
  NuMemFreeFn(curve, SOURCE_DIR "\\nu2api\\nu3d\\nuanim_gen.cpp", 0x578);
}

void NuAnimCurveSetDestroy(NUANIMCURVESET *set, int destroy_curves);

extern i64 NuFileOpenSize(i32 id);

// FUNCTION: LEGOBATMAN 0x00737780
void *FUN_00737780(i32 a, i32 b, i32 c, i32 *out) {
  u32 *cursor = (u32 *)b;
  u32 limit = (u32)c;
  *out = 0;
  u32 start = *cursor;
  u8 *buf;
  i32 size;
  i32 f;
  if (start < limit && start != 0 && limit != 0) {
    f = NuFileOpen((char *)a, 0);
    if (f == 0) {
      return ((void *(*)(i32))Unk_006fcec0)(a);
    }
    size = (i32)NuFileOpenSize(f);
    buf = (u8 *)((*cursor + 0xf) & 0xfffffff0);
    *cursor = ((*cursor + 0xf) & 0xfffffff0) + size;
    if (*cursor > limit) {
      Unk_006fcea0(a);
      *cursor = start;
      NuFileClose(f);
      return 0;
    }
    NuFileRead(f, buf, size);
    NuFileClose(f);
    void *r;
    if ((*(u32 *)(buf + 4) & 0xffffff00) == 0x414e4900) {
      r = NuPtrBlockFix(buf);
      *out = (i32)r;
    } else {
      *out = (i32)buf;
      r = FUN_00737650(size, (Hdr00737650 **)out);
    }
    return r;
  }
  Unk_006fcea0(a, start, limit);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00737880
void FUN_00737880(i32 a, i32 b, i32 c) {
  i32 v = 0;
  FUN_00737780(a, b, c, &v);
}

struct NuAnimData7378b0 {
  i32 unk00;                  // 0x00
  char *name;                 // 0x04
  i32 chunk_count;            // 0x08
  nuanimdatachunk_s **chunks; // 0x0c
};
void NuAnimDataChunkDestroy(nuanimdatachunk_s *chunk);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007378b0
void NuAnimDataDestroy(NuAnimData7378b0 *data) {
  for (i32 i = 0; i < data->chunk_count; ++i) {
    NuAnimDataChunkDestroy(data->chunks[i]);
  }
  if (data->name != NULL) {
    NuMemFreeFn(data->name, SOURCE_DIR "\\nu2api\\nu3d\\nuanim_gen.cpp", 0x513);
  }
  NuMemFreeFn(data, SOURCE_DIR "\\nu2api\\nu3d\\nuanim_gen.cpp", 0x515);
}
// FUNCTION: LEGOBATMAN 0x0072c750
void NuAnimDataChunkDestroy(NUANIMDATACHUNK *chunk) {
  int destroy_curves = chunk->shared_data == 0;

  for (int i = 0; i < chunk->curve_set_count; i++) {
    if (chunk->curve_sets[i] != 0) {
      NuAnimCurveSetDestroy(chunk->curve_sets[i], destroy_curves);
    }
  }

  if (chunk->curve_data != 0) {
    NuMemFreeFn(chunk->curve_data, SOURCE_DIR "\\nu2api\\nu3d\\nuanim_gen.cpp",
                0x551);
  }
  if (chunk->shared_data != 0) {
    NuMemFreeFn(chunk->shared_data, SOURCE_DIR "\\nu2api\\nu3d\\nuanim_gen.cpp",
                0x553);
  }
  if (chunk->curve_sets != 0) {
    NuMemFreeFn(chunk->curve_sets, SOURCE_DIR "\\nu2api\\nu3d\\nuanim_gen.cpp",
                0x556);
  }
  NuMemFreeFn(chunk, SOURCE_DIR "\\nu2api\\nu3d\\nuanim_gen.cpp", 0x558);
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
    NuMemFreeFn(set->curves, SOURCE_DIR "\\nu2api\\nu3d\\nuanim_gen.cpp",
                0x58d);
  }
  if (set->curve_flags != 0)
    NuMemFreeFn(set->curve_flags, SOURCE_DIR "\\nu2api\\nu3d\\nuanim_gen.cpp",
                0x591);
  NuMemFreeFn(set, SOURCE_DIR "\\nu2api\\nu3d\\nuanim_gen.cpp", 0x593);
}

// GLOBAL: LEGOBATMAN 0x029f3efc
struct Unk0072e970Buf;
struct Unk0072e970Obj;
extern void (*JointProcAnimFn)(Unk0072e970Buf *, Unk0072e970Obj *, void *,
                               void *);

// FUNCTION: LEGOBATMAN 0x0070b400
i32 Unk_0070b400(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x0070b410
void SetProceduralAnimationFn(void *function) {
  (*(void **)&JointProcAnimFn) = function;
}

typedef struct nuanimbuff_s {
  int joint_count;  // 0x00
  short max_joints; // 0x04
  short pad06;
  void *joints;               // 0x08
  unsigned char *joint_flags; // 0x0c
} NUANIMBUFF;

// GLOBAL: LEGOBATMAN 0x029f3ef8
struct ANI3_BUFFER;

extern "C" void *NuScratchAlloc32(int size);
extern "C" void NuScratchRelease(void);

#include "../numath/nuvec4.h"

#include "../../gameapi/gameobject_unk.h"

#include "../nucore/common.h"

// TCS layout, from saga-pc nu2api/numath/nuang.h
typedef i32 NUANG;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// height first (as it does for radius in collision_max.x/z). Swaps, locals,
// chained stores, declaration order and later statements don't move it.

#include "nuhgobj_unk.h"

struct AnimBuffAngles {
  i32 x;
  i32 y;
  i32 z;
};

#define LIMIT_JOINT_ANGLE(angle, maximum, minimum)                             \
  do {                                                                         \
    (angle) = (i32)((u32)(angle) & 0xffff);                                    \
    if ((angle) >= 0x8000)                                                     \
      (angle) -= 0x10000;                                                      \
    if ((angle) > (maximum))                                                   \
      (angle) = (maximum);                                                     \
    else if ((angle) < (minimum))                                              \
      (angle) = (minimum);                                                     \
  } while (0)

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070b420
void NuAnimBuffProceduralAnimation(ANI3_BUFFER *buffer, NUHGOBJ_EVAL *object,
                                   i32 override_count,
                                   NUHGOBJ_JOINT_OVERRIDE *overrides) {
  i32 i;
  ANI3_BUFFER *target = buffer != NULL ? buffer : (ANI3_BUFFER *)globalbuffer;
  for (i = 0; i < override_count; ++i) {
    NUHGOBJ_JOINT_OVERRIDE *item = &overrides[i];
    ANI3_JOINT *joint;
    i32 index;
    u8 flags;
    AnimBuffAngles angles;
    if (item->joint_index >= object->joint_override_map_count) {
      continue;
    }
    index = object->joint_override_map[item->joint_index];
    if (index == 0xff) {
      continue;
    }
    joint = &target->joints[index];
    flags = item->flags;
    if ((flags & 1) != 0) {
      joint->rotation.x = item->rotation.x + joint->rotation.x;
      joint->rotation.y = item->rotation.y + joint->rotation.y;
      joint->rotation.z = item->rotation.z + joint->rotation.z;
      angles.x = (i32)(joint->rotation.x * 10430.3779296875);
      angles.y = (i32)(joint->rotation.y * 10430.3779296875);
      angles.z = (i32)(joint->rotation.z * 10430.3779296875);
      if ((flags & 8) != 0) {
        LIMIT_JOINT_ANGLE(angles.x, item->rotation_max[0],
                          item->rotation_min[0]);
      }
      if ((flags & 0x10) != 0) {
        LIMIT_JOINT_ANGLE(angles.y, item->rotation_max[1],
                          item->rotation_min[1]);
      }
      if ((flags & 0x20) != 0) {
        LIMIT_JOINT_ANGLE(angles.z, item->rotation_max[2],
                          item->rotation_min[2]);
      }
      joint->rotation.x = (f32)(angles.x * 9.58738019107841e-05);
      joint->rotation.y = (f32)(angles.y * 9.58738019107841e-05);
      joint->rotation.z = (f32)(angles.z * 9.58738019107841e-05);
    }
    if ((flags & 4) != 0) {
      joint->scale.x = item->scale.x + joint->scale.x;
      joint->scale.y = item->scale.y + joint->scale.y;
      joint->scale.z = item->scale.z + joint->scale.z;
    }
    if ((flags & 2) != 0) {
      joint->translation.x = item->translation.x + joint->translation.x;
      joint->translation.y = item->translation.y + joint->translation.y;
      joint->translation.z = item->translation.z + joint->translation.z;
    }
  }
}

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

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070b660
void NuAnimBuffInit(i32 max_joints, VARIPTR *buffer, VARIPTR end) {
  MaxAnimJoints = max_joints;
  globalbuffer =
      (ANI3_BUFFER *)((NUANIMBUFF *)NuAnimBuffCreate(max_joints, buffer, end));
}

// FUNCTION: LEGOBATMAN 0x0070b6c0
void NuAnimBuffCreateScratch(NUANIMBUFF *buffer) {
  if (buffer == 0)
    return;
  buffer->max_joints = ((NUANIMBUFF *)globalbuffer)->max_joints;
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

// FUNCTION: LEGOBATMAN 0x0070b740
void FUN_0070b740(u32 *a, u32 param, u32 unused) {
  u32 ver = *a;
  if ((ver & 0xffffff00) != 0x414e4900 || (ver & 1) != 0)
    return;
  i32 idx = 0;
  u32 *list;
  i32 count;
  if (ver >= 0x414e4938) {
    u32 *t = (u32 *)a[0xf];
    count = 1;
    if (a[0xf] != 0) {
      t = (u32 *)((u32)t + param);
      a[0xf] = (u32)t;
      t[1] += param;
      t = (u32 *)a[0xf];
      count = *(i16 *)t;
      list = (u32 *)t[1];
      for (i32 i = 0; i < count; i++)
        list[i] += param;
    }
  }
  for (;;) {
    if (*((u8 *)a + 0x12) == 0) {
      *((u8 *)a + 0x12) = 1;
      if (a[10] != 0)
        a[10] += param;
      if (a[9] != 0)
        a[9] += param;
      if (a[12] != 0)
        a[12] += param;
      if (a[11] != 0)
        a[11] += param;
      if (a[13] != 0)
        a[13] += param;
      if (a[14] != 0)
        a[14] += param;
    }
    ver = *a;
    if (ver < 0x414e4936)
      return;
    if (ver < 0x414e4938) {
      u32 off = a[0xf];
      if (off == 0)
        return;
      param += off;
      a = (u32 *)((u32)a + off);
    } else {
      idx++;
      if (idx == count)
        return;
      param = list[idx];
      a = (u32 *)param;
    }
  }
}

typedef void (*Unk0072d000JointFn)(NUMTX *matrix, void *data, void *extra);
// The joint callback set for the next buffer evaluation.
struct Unk029f3eecHook {
  Unk0072d000JointFn callback;
  void **data;
  i32 *joints;
};
// GLOBAL: LEGOBATMAN 0x029f3eec
extern Unk029f3eecHook g_unk029f3eec;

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

extern "C" float NuAnimEndFrameOld(void *animation_data);
struct SpecialEndDisplay {
  char pad0[0xc4];
  void *instance_animation;
};

struct SpecialEndInstance {
  char pad0[0x48];
  void *animation;
};
struct SpecialEndLegacy {
  char pad0[0x40];
  SpecialEndInstance *instance;
};
struct SpecialEndView {
  GScnEndFrameView *scene;
  SpecialEndLegacy *special;
  SpecialEndDisplay *display_special;
};

// FUNCTION: LEGOBATMAN 0x0072c7f0
f32 NuSpecialGetAnimEndFrame(nuhspecial_s *special_) {
  SpecialEndView *special = (SpecialEndView *)special_;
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
    return NuAnimEndFrameOld(animation_data);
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

void NuAnimBuffEvaluateCallback(Unk0072d000JointFn callback, void **data,
                                i32 *joints);

static __forceinline void NuMtxMirrorZ(NUMTX *matrix) {
  matrix->m02 = -matrix->m02;
  matrix->m12 = -matrix->m12;
  matrix->m20 = -matrix->m20;
  matrix->m21 = -matrix->m21;
  matrix->m23 = -matrix->m23;
  matrix->m32 = -matrix->m32;
}
void NuMtxToQuat(NUMTX *m, NUQUAT *out);
void NuQuatToMtx(NUQUAT *quat, NUMTX *out);
void *NuScratchAlloc128(i32 size);

// from saga-pc nu2api/nu3d_includes.cpp (NuAnimBuffEvaluate_3_QuatB)
// The two equal arms after the failed allocation are a guess: they leave no
// code, but without the second read of `scales` the callback loop swaps ebx and
// esi. They may have been two error messages that this build drops.
// FUNCTION: LEGOBATMAN 0x0072c870
void FUN_0072c870(NUMTX *base, ANI3_BUFFER *buffer, NUHGOBJ_EVAL *object,
                  NUMTX *matrices, Unk0072d000RootFn root_fn,
                  NUVEC *root_translation, void *root_data) {
  void *callback_data[256];
  __declspec(align(16)) NUQUAT identity;
  NUQUAT *quaternions;
  NUQUAT *rotation;
  NUVEC *scales;
  NUVEC *scale;
  NUVEC *parent_scale;
  NUVEC *root_scale;
  NUVEC root_values;
  NUVEC *root_unscaled = NULL;
  ANI3_JOINT *joint;
  NUHGOBJ_EVAL_JOINT *nodes;
  NUMTX *matrix;
  i32 count;
  i32 index;
  i32 parent;
  u8 flags;
  u8 *joint_flags;
  ANI3_BUFFER *evaluated;

  count = buffer->joint_count;
  if (count > object->joint_count) {
    count = object->joint_count;
  }
  quaternions = (NUQUAT *)NuScratchAlloc128((count + 2) * sizeof(NUQUAT));
  scales = (NUVEC *)NuScratchAlloc32((count + 2) * sizeof(NUVEC));
  if (quaternions == NULL || scales == NULL) {
    if (((u32)scales & 3) != 0) {
      AnimationDiagnosticNoOp();
    } else {
      AnimationDiagnosticNoOp();
    }
  }
  identity.x = identity.y = identity.z = 0.0f;
  quaternions = (NUQUAT *)(((u32)quaternions + 15) & ~15);
  rotation = quaternions;
  identity.w = 1.0f;
  evaluated = buffer != NULL ? buffer : (ANI3_BUFFER *)globalbuffer;
  if (g_unk029f3eec.data != NULL && g_unk029f3eec.joints != NULL) {
    memset(callback_data, 0, object->joint_count * sizeof(void *));
    for (index = 0; g_unk029f3eec.data[index] != NULL; ++index) {
      if (g_unk029f3eec.joints[index] >= 0 &&
          g_unk029f3eec.joints[index] < object->joint_override_map_count) {
        parent = object->joint_override_map[g_unk029f3eec.joints[index]];
        if (parent != 255) {
          callback_data[parent] = g_unk029f3eec.data[index];
        }
      }
    }
  }
  root_scale = &scales[count];
  if (base != NULL) {
    *root_scale = NuMtxGetScale(base);
    NuMtxToQuat(base, &quaternions[count]);
  } else {
    root_scale->x = root_scale->y = root_scale->z = 1.0f;
    quaternions[count] = identity;
  }
  joint = evaluated->joints;
  nodes = object->joints;
  matrix = matrices;
  scale = scales;
  root_values.x = root_values.y = root_values.z = 0.0f;
  joint_flags = evaluated->joint_flags;
  for (index = 0; index < count;
       ++index, ++rotation, ++nodes, ++joint, ++matrix, ++scale) {
    parent = nodes->parent_index;
    flags = *joint_flags++;
    if ((flags & 1) != 0) {
      *rotation = *(NUQUAT *)&joint->rotation;
    } else {
      *rotation = identity;
    }
    if (parent != 255) {
      NuQuatMulAligned((f32 *)rotation, (f32 *)&quaternions[parent],
                       (f32 *)rotation);
      parent_scale = &scales[parent];
    } else {
      parent_scale = root_scale;
    }
    NuQuatToMtx(rotation, matrix);
    if ((flags & 0x10) != 0) {
      if ((flags & 8) != 0) {
        scale->x = joint->scale.x;
        scale->y = joint->scale.y;
        scale->z = joint->scale.z;
        if (root_unscaled != NULL) {
          scale->x *= root_unscaled->x;
          scale->y = root_unscaled->y * scale->y;
          scale->z = root_unscaled->z * scale->z;
        }
      } else {
        *scale = *root_scale;
      }
    } else {
      if ((flags & 8) != 0) {
        scale->x = joint->scale.x * parent_scale->x;
        scale->y = parent_scale->y * joint->scale.y;
        scale->z = parent_scale->z * joint->scale.z;
      } else {
        *scale = *parent_scale;
      }
    }
    if (scale->x != 1.0f || scale->y != 1.0f || scale->z != 1.0f) {
      NuMtxPreScaleVU0(matrix, scale);
    }
    if ((flags & 2) != 0) {
      root_values.x = joint->translation.x;
      root_values.y = joint->translation.y;
      root_values.z = -joint->translation.z;
      if (parent != 255) {
        NuVecMtxTransform((NUVEC *)&matrix->m30, (NUVEC *)&joint->translation,
                          &matrices[parent]);
      } else if (base != NULL) {
        NuVecMtxTransform((NUVEC *)&matrix->m30, (NUVEC *)&joint->translation,
                          base);
      } else {
        *(NUVEC *)&matrix->m30 = *(NUVEC *)&joint->translation;
      }
    } else if (parent != 255) {
      matrix->m30 = matrices[parent].m30;
      matrix->m31 = matrices[parent].m31;
      matrix->m32 = matrices[parent].m32;
      matrix->m33 = matrices[parent].m33;
    } else if (base != NULL) {
      matrix->m30 = base->m30;
      matrix->m31 = base->m31;
      matrix->m32 = base->m32;
      matrix->m33 = base->m33;
    }
    if (parent == 255) {
      if (root_fn != NULL) {
        root_fn(matrix, root_data, &root_values, &root_values, root_translation,
                0.0f);
        root_fn = NULL;
      }
      if ((flags & 0x40) != 0) {
        root_unscaled = scale;
        *root_scale = *scale;
      }
    }
    if (g_unk029f3eec.callback != NULL && callback_data[index] != NULL) {
      NuMtxMirrorZ(matrix);
      g_unk029f3eec.callback(matrix, callback_data[index], rotation);
      NuMtxMirrorZ(matrix);
      NuMtxToQuat(matrix, rotation);
    }
  }
  matrix -= count;
  for (index = 0; index < count; ++index, ++matrix) {
    NuMtxMirrorZ(matrix);
  }
  for (; index < object->joint_count; ++index, ++matrix) {
    matrix->m00 = vumtx_identity.m00;
    matrix->m01 = vumtx_identity.m01;
    matrix->m02 = vumtx_identity.m02;
    matrix->m03 = vumtx_identity.m03;
    matrix->m10 = vumtx_identity.m10;
    matrix->m11 = vumtx_identity.m11;
    matrix->m12 = vumtx_identity.m12;
    matrix->m13 = vumtx_identity.m13;
    matrix->m20 = vumtx_identity.m20;
    matrix->m21 = vumtx_identity.m21;
    matrix->m22 = vumtx_identity.m22;
    matrix->m23 = vumtx_identity.m23;
    matrix->m30 = vumtx_identity.m30;
    matrix->m31 = vumtx_identity.m31;
    matrix->m32 = vumtx_identity.m32;
    matrix->m33 = vumtx_identity.m33;
  }
  NuAnimBuffEvaluateCallback(NULL, NULL, NULL);
  NuScratchRelease();
  NuScratchRelease();
}

void NuMtxMulRVU0(NUMTX *, NUMTX *, NUMTX *);

void NuMtxScaleVU0(NUMTX *, NUVEC *);
// GLOBAL: LEGOBATMAN 0x02a10c68
extern NUVEC g_unk02a10c68[256];

// from saga-pc nu2api/nu3d_includes.cpp (NuAnimBuffEvaluate_3)
// FUNCTION: LEGOBATMAN 0x0072d000
void FUN_0072d000(ANI3_BUFFER *buffer, NUHGOBJ_EVAL *object, NUMTX *matrices,
                  Unk0072d000RootFn root_fn, NUVEC *root_translation,
                  void *root_data) {
  void *callback_data[256];
  ANI3_BUFFER *current;
  ANI3_JOINT *joint;
  NUHGOBJ_EVAL_JOINT *hierarchy_joint;
  NUVEC *scale;
  NUVEC *parent_scale;
  NUVEC inverse;
  NUVEC translation;
  NUVEC root_values;
  NUVEC rotation;
  NUANGVEC angles;
  NUMTX *matrix;
  i32 index;
  i32 count;
  i32 parent;
  u8 flags;
  u8 *joint_flags;
  ANI3_BUFFER *requested = buffer;

  current = buffer != NULL ? buffer : (ANI3_BUFFER *)globalbuffer;
  if (current->use_quaternions != 0) {
    FUN_0072c870(NULL, current, object, matrices, root_fn, root_translation,
                 root_data);
    return;
  }
  if (g_unk029f3eec.data != NULL && g_unk029f3eec.joints != NULL) {
    memset(callback_data, 0, object->joint_count * sizeof(void *));
    for (index = 0; g_unk029f3eec.data[index] != NULL; ++index) {
      if (g_unk029f3eec.joints[index] >= 0 &&
          g_unk029f3eec.joints[index] < object->joint_override_map_count) {
        parent = object->joint_override_map[g_unk029f3eec.joints[index]];
        if (parent != 255) {
          callback_data[parent] = g_unk029f3eec.data[index];
        }
      }
    }
  }
  g_unk02a10c68[255].x = g_unk02a10c68[255].y = g_unk02a10c68[255].z = 1.0f;
  matrix = matrices;
  hierarchy_joint = object->joints;
  joint = current->joints;
  count = requested->joint_count;
  if (count > object->joint_count) {
    count = object->joint_count;
  }
  root_values.x = root_values.y = root_values.z = 0.0f;
  joint_flags = current->joint_flags;
  scale = g_unk02a10c68;
  for (index = 0; index < count;
       ++index, ++matrix, ++joint, ++scale, ++hierarchy_joint) {
    parent = hierarchy_joint->parent_index;
    flags = *joint_flags++;
    if ((flags & 1) != 0) {
      rotation.x = joint->rotation.x;
      rotation.y = joint->rotation.y;
      rotation.z = joint->rotation.z;
      angles.x = (i32)(rotation.x * 10430.3779296875);
      angles.y = (i32)(rotation.y * 10430.3779296875);
      angles.z = (i32)(rotation.z * 10430.3779296875);
      NuMtxSetRotateXYZVU0(matrix, &angles);
      if ((flags & 0x20) != 0) {
        NuMtxMulRVU0(matrix, matrix, &hierarchy_joint->bind_matrix);
      }
    } else {
      if ((flags & 0x20) != 0) {
        NuMtxCopyRaw(matrix, &hierarchy_joint->bind_matrix);
      } else {
        NuMtxCopyRaw(matrix, &vumtx_identity);
      }
    }
    if ((flags & 8) != 0) {
      scale->x = joint->scale.x;
      scale->y = joint->scale.y;
      scale->z = joint->scale.z;
      NuMtxPreScaleVU0(matrix, scale);
      parent_scale = &g_unk02a10c68[parent];
      scale->x = parent_scale->x * scale->x;
      scale->y = parent_scale->y * scale->y;
      scale->z = parent_scale->z * scale->z;
    } else {
      *scale = g_unk02a10c68[object->joints[index].parent_index];
    }
    if ((flags & 0x10) != 0) {
      parent_scale = &g_unk02a10c68[parent];
      if (parent_scale->x != 0.0f && parent_scale->y != 0.0f &&
          parent_scale->z != 0.0f) {
        f32 sx = parent_scale->x;
        inverse.x = 1.0f / sx;
        inverse.y = 1.0f / parent_scale->y;
        inverse.z = 1.0f / parent_scale->z;
        scale->x *= inverse.x;
        scale->y *= inverse.y;
        scale->z *= inverse.z;
      } else {
        inverse.x = inverse.y = inverse.z = 0.0f;
        scale->x = scale->y = scale->z = 0.0f;
      }
      NuMtxScaleVU0(matrix, &inverse);
    }
    if ((flags & 2) != 0) {
      translation.x = joint->translation.x;
      translation.y = joint->translation.y;
      translation.z = joint->translation.z;
      root_values.x = translation.x;
      root_values.y = translation.y;
      root_values.z = -translation.z;
      NuMtxTranslate(matrix, &translation);
    }
    matrix->m02 = -matrix->m02;
    matrix->m12 = -matrix->m12;
    matrix->m20 = -matrix->m20;
    matrix->m21 = -matrix->m21;
    matrix->m23 = -matrix->m23;
    matrix->m32 = -matrix->m32;
    if (root_fn != NULL) {
      root_fn(matrix, root_data, &root_values, &root_values, root_translation,
              0.0f);
      root_fn = NULL;
    }
    if (parent == 255) {
      if ((flags & 0x40) != 0) {
        scale->x = scale->y = scale->z = 1.0f;
      }
    } else {
      NuMtxMulVU0(matrix, matrix, &matrices[parent]);
    }
    if (g_unk029f3eec.callback != NULL && callback_data[index] != NULL) {
      g_unk029f3eec.callback(matrix, callback_data[index], NULL);
    }
  }
  for (; index < object->joint_count; ++index, ++matrix) {
    matrix->m00 = vumtx_identity.m00;
    matrix->m01 = vumtx_identity.m01;
    matrix->m02 = vumtx_identity.m02;
    matrix->m03 = vumtx_identity.m03;
    matrix->m10 = vumtx_identity.m10;
    matrix->m11 = vumtx_identity.m11;
    matrix->m12 = vumtx_identity.m12;
    matrix->m13 = vumtx_identity.m13;
    matrix->m20 = vumtx_identity.m20;
    matrix->m21 = vumtx_identity.m21;
    matrix->m22 = vumtx_identity.m22;
    matrix->m23 = vumtx_identity.m23;
    matrix->m30 = vumtx_identity.m30;
    matrix->m31 = vumtx_identity.m31;
    matrix->m32 = vumtx_identity.m32;
    matrix->m33 = vumtx_identity.m33;
  }
  NuAnimBuffEvaluateCallback(NULL, NULL, NULL);
}

// FUNCTION: LEGOBATMAN 0x0070b840
void NuAnimBuffEvaluateCallback(Unk0072d000JointFn callback, void **data,
                                i32 *joints) {
  g_unk029f3eec.callback = callback;
  g_unk029f3eec.data = data;
  g_unk029f3eec.joints = joints;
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

struct AnimLODTable {
  i16 count;
  i16 pad2;
  void **lods;
};

// FUNCTION: LEGOBATMAN 0x0070b8d0
void *_NuAnimGetAnimLOD(void *animation, i32 lod) {
  if (lod > 0 && animation != NULL) {
    u32 magic = *(u32 *)animation;
    if (magic >= 0x414e4936) {
      if (magic >= 0x414e4938) {
        AnimLODTable *table = *(AnimLODTable **)((char *)animation + 0x3c);
        if (table != NULL && lod < table->count) {
          return table->lods[lod];
        }
      } else {
        do {
          i32 offset = *(i32 *)((char *)animation + 0x3c);
          if (offset == 0) {
            return NULL;
          }
          animation = (char *)animation + offset;
        } while (--lod != 0);
      }
    }
  }
  return animation;
}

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
extern "C" float NuAnimEndFrameOld(void *animation_data) {
  ANI3_ANIMHEADER *animation = (ANI3_ANIMHEADER *)animation_data;
  if ((animation->magic & 0xffffff00) == 0x414e4900) {
    unsigned short override_end = *(unsigned short *)((char *)animation + 0x16);
    if (override_end != 0)
      return (float)override_end;
    return (float)(animation->first_frame + animation->frame_count);
  }
  return *(float *)animation_data;
}

// FUNCTION: LEGOBATMAN 0x0070b9d0
f32 NuGScnInstanceAnimEndFrame(nugscn_s *scene_,
                               nuinstanim_s *animation_instance_) {
  GScnEndFrameView *scene = (GScnEndFrameView *)scene_;
  InstAnimEndFrameView *animation_instance =
      (InstAnimEndFrameView *)animation_instance_;
  void *animation_data;
  if (animation_instance == NULL) {
    return 0.0f;
  }
  animation_data =
      scene->instance_animation_data[animation_instance->animation_index];
  if (animation_data != NULL) {
    return NuAnimEndFrameOld(animation_data);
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
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);

void NuMtxPreTranslate(numtx_s *m, nuvec_s *t);

void NuMtxTranslate(numtx_s *m, nuvec_s *v);

void NuMtxPreScaleVU0(NUMTX *matrix, NUVEC *scale);

void NuMtxSetRotateXYZVU0(NUMTX *matrix, struct NUANGVEC *angles);

f32 NuAnimCurve2CalcValEx(DWA_CURVE_CELL *, NUANIM_TIME2 *, u32);

void NuMtxSetIdentity(numtx_s *m);

struct GlobalBufView {
  char pad0[8];
  f32 *animation_values;
};

extern f32 NuFmax(f32 a, f32 b);
f32 CalcValue1648(char *data, i32 quarter, i32 stride, f32 fraction,
                  ANI3_SCALEMIN *scale_min);
f32 FUN_0070bf70(char *data, i32 quarter, i32 stride, f32 fraction,
                 ANI3_SCALEMIN *scale_min);

// The fifth 12-bit sample of a type 5 key, spread over the high nibbles of
// the other three.
#define ANI3_1648_LAST_KEY(keys)                                               \
  ((((keys)[2] & 0xf000) >> 8) | (((keys)[3] & 0xf000) >> 4) |                 \
   ((keys)[1] >> 12))

// from saga-pc nu2api/nu3d_includes.cpp (CalcValue1648)
// FUNCTION: LEGOBATMAN 0x0070bd00
f32 CalcValue1648(char *data, i32 quarter, i32 stride, f32 fraction,
                  ANI3_SCALEMIN *scale_min) {
  u16 *keys;
  u16 *next;
  i32 start;
  i32 tangent;
  i32 next_value;
  f32 a;
  f32 b;
  f32 value;
  f32 result = 0.0f;

  keys = (u16 *)data;
  next = (u16 *)(data + stride);
  switch (quarter) {
  case 0:
    start = keys[1] & 0xfff;
    tangent = (keys[2] & 0xfff) - start;
    value = (tangent * fraction + start) / 4095.0;
    result = (value * (*next - keys[0]) + keys[0]) * scale_min->scale +
             scale_min->minimum;
    break;
  case 1:
    start = keys[2] & 0xfff;
    tangent = (keys[3] & 0xfff) - start;
    value = (tangent * fraction + start) / 4095.0;
    result = (value * (*next - keys[0]) + keys[0]) * scale_min->scale +
             scale_min->minimum;
    break;
  case 2:
    start = keys[3] & 0xfff;
    tangent = ANI3_1648_LAST_KEY(keys) - start;
    value = (tangent * fraction + start) / 4095.0;
    result = (value * (*next - keys[0]) + keys[0]) * scale_min->scale +
             scale_min->minimum;
    break;
  case 3:
    next_value = *next;
    a = ANI3_1648_LAST_KEY(keys) * (f32)(next_value - keys[0]) / 4095.0 +
        keys[0];
    b = (f32)(((u16 *)data)[stride] - next_value) * (f32)(next[1] & 0xfff) /
            4095.0 +
        next_value;
    result = ((b - a) * fraction + a) * scale_min->scale + scale_min->minimum;
    break;
  }
  return result;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070bf30
static u32 ANI_GetKeyParts2(u8 *keys, u32 *blend_bits) {
  u32 v = *(u32 *)keys;
  *blend_bits = v >> 8;
  return (u8)v;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070bf40
static f32 ANI_GetBlend2(u32 bits, i32 sub_key) {
  return (f32)((bits >> (sub_key * 6)) & 0x3f) * 0.01587302f;
}

// A type 6 key (4 bytes: an 8-bit value plus four 6-bit blend weights) mixed
// with the next key `stride` bytes on, at `quarter`/4 of the way.
// FUNCTION: LEGOBATMAN 0x0070bf70
f32 FUN_0070bf70(char *data, i32 quarter, i32 stride, f32 fraction,
                 ANI3_SCALEMIN *scale_min) {
  if (0) {
    // Something in this object calls these and the call is optimised out: the
    // original has a copy of each. Which function it is isn't known.
    ANI_GetKeyParts2(0, 0);
  }
  u32 word = *(u32 *)data;
  u32 blend_bits = word >> 8;
  u32 value0 = (u8)word;
  u32 v = *(u32 *)(data + stride);
  u32 value1 = (u8)v;
  f32 blend = ANI_GetBlend2(blend_bits, quarter);
  f32 start;
  if (quarter < 3) {
    start = (f32)value0;
    blend = (ANI_GetBlend2(blend_bits, quarter + 1) - blend) * fraction + blend;
    return (((f32)value1 - start) * blend + start) * scale_min->scale +
           scale_min->minimum;
  } else {
    f32 a;
    f32 b;
    f32 next = (f32)value1;
    start = (f32)value0;
    a = (next - start) * blend + start;
    b = ((f32)(u8)data[stride * 2] - next) * ANI_GetBlend2(v >> 8, 0) + next;
    return ((b - a) * fraction + a) * scale_min->scale + scale_min->minimum;
  }
}

// FUNCTION: LEGOBATMAN 0x0070c110
void FUN_0070c110(unsigned char *data, int quarter, int stride, float *scale,
                  float *out0, float *out1) {
  unsigned int word, bits, w2, ulo, uhi;
  word = *(unsigned int *)data;
  bits = word >> 8;
  ulo = word & 0xff;
  uhi = w2 = *(unsigned int *)(data + stride);
  uhi &= 0xff;
  w2 >>= 8;
  int sh = quarter * 6;
  word = uhi;
  float hi = (float)word;
  word = ulo;
  float lo = (float)word;
  float t = (float)((bits >> sh) & 0x3f) * (double)0.01587302f;
  *out0 = (t * (hi - lo) + lo) * scale[0] + scale[1];
  if (quarter < 3) {
    float t2 = (float)((bits >> (sh + 6)) & 0x3f) * (double)0.01587302f;
    *out1 = (t2 * (hi - lo) + lo) * scale[0] + scale[1];
  } else {
    float t3 = (float)(w2 & 0x3f) * (double)0.01587302f;
    *out1 = (t3 * ((float)data[stride * 2] - hi) + hi) * scale[0] + scale[1];
  }
}
// GLOBAL: LEGOBATMAN 0x029f3e01
extern u8 ForcePlayEndFrame;
// GLOBAL: LEGOBATMAN 0x029f3e02
extern u8 ForceEulerToQuat;
// GLOBAL: LEGOBATMAN 0x00897c0c
extern const u8 CurveGroupMasks[4];
// GLOBAL: LEGOBATMAN 0x00897c10
extern const u8 KeyStructSizes[16] = {3, 4, 4, 3, 4, 3, 4, 8, 4, 8, 4};

void NuEulerToQuatUnk(NUQUAT *q, i32 ax, i32 ay, i32 az);
void FUN_0070c110(unsigned char *data, int quarter, int stride, float *scale,
                  float *out0, float *out1);
// GLOBAL: LEGOBATMAN 0x00969630
extern "C" struct numtx_s vumtx_identity;

// Quaternion joint player (saga-pc ANI_SimpleAni3PlayerV4Joint_EulerQuat with
// the original's 6th argument, the object whose int at +0x168 is the joint
// capacity; joints past the clip up to that capacity are reset).
// FUNCTION: LEGOBATMAN 0x0070c240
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
  quarter = whole & 3;
  stride = anim->key_stride;
  curve_types = anim->curve_types;
  scale_min = anim->scale_min;
  fraction = frame - (f32)whole;
  constants = (u16 *)anim->constants - 16;
  keys = anim->keys + whole / 4 * stride;
  count = joint_count;
  if (first_joint + count > ANI_OBJ_MAX_JOINTS) {
    count = ANI_OBJ_MAX_JOINTS - first_joint;
  }
  if (anim->node_count < count) {
    count = anim->node_count;
  }
  end_flags = node_flags + first_joint;
  joint_flags = buffer->joint_flags + first_joint;
  for (; node_flags < end_flags; ++node_flags) {
    for (group = 0; group < 3; ++group) {
      if ((*node_flags & CurveGroupMasks[group]) == 0) {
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
            second[i] = first[i] =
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
          __m128 second_v;
          __m128 first_v;
          NuEulerToQuatUnk(&first_quat, (i32)(first[0] * (f64)10430.378f),
                           (i32)(first[1] * (f64)10430.378f),
                           (i32)(first[2] * (f64)10430.378f));
          NuEulerToQuatUnk(&second_quat, (i32)(second[0] * (f64)10430.378f),
                           (i32)(second[1] * (f64)10430.378f),
                           (i32)(second[2] * (f64)10430.378f));
          first_v = _mm_load_ps(&first_quat.x);
          second_v = _mm_load_ps(&second_quat.x);
          products = _mm_mul_ps(second_v, first_v);
          products =
              _mm_add_ps(_mm_shuffle_ps(products, products, 0x4e), products);
          products =
              _mm_add_ss(_mm_shuffle_ps(products, products, 0xb1), products);
          if (products.m128_f32[0] < 0.0f) {
            second_v = _mm_sub_ps(_mm_setzero_ps(), second_v);
            _mm_store_ps(&second_quat.x, second_v);
          }
          result = _mm_add_ps(
              _mm_mul_ps(_mm_sub_ps(second_v, first_v), _mm_set1_ps(fraction)),
              first_v);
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
            *out = CalcValue1648((char *)keys, quarter, stride, fraction,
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
    end_flags += ANI_OBJ_MAX_JOINTS - first_joint - count;
    for (; node_flags < end_flags; ++node_flags) {
      *joint_flags++ = 0;
      out[0] = out[1] = out[2] = 0.0f;
      out[4] = out[5] = out[6] = 0.0f;
      out[7] = 1.0f;
      out[8] = out[9] = out[10] = 1.0f;
    }
  }
  return 0;
}

void FUN_0072c870(NUMTX *base, ANI3_BUFFER *buffer, NUHGOBJ_EVAL *object,
                  NUMTX *matrices, Unk0072d000RootFn root_fn,
                  NUVEC *root_translation, void *root_data);
i32 FUN_0070c860(struct ani3_playheader_s *anim, f32 frame, ANI3_BUFFER *buffer,
                 i32 joint_count, i32 first_joint, void *object);
i32 FUN_0070d900(struct ani3_playheader_s *anim, f32 frame, ANI3_BUFFER *buffer,
                 f32 blend, i32 joint_count, i32 first_joint, f32 *root,
                 void *object);

// FUNCTION: LEGOBATMAN 0x0072d530
void FUN_0072d530(ANI3_BUFFER *buffer, ANI3_PLAYHEADER *anim, f32 frame,
                  i32 blend_anim, f32 blend, i32 first_joint, void *object,
                  ANI3_JOINT *out) {
  i32 count;
  NUHGOBJ_EVAL *eval = (NUHGOBJ_EVAL *)object;
  if (buffer == NULL) {
    buffer = (ANI3_BUFFER *)globalbuffer;
  }
  buffer->joint_count = anim->node_count;
  if (first_joint != 0) {
    count = findrange(eval, first_joint) + 1;
  } else {
    count = eval->joint_count;
  }
  count -= first_joint;
  if (blend_anim != 0) {
    FUN_0070c860(anim, frame - 1.0f, buffer, count, first_joint, eval);
    if (out != NULL) {
      out->translation.x = buffer->joints->translation.x;
      out->translation.y = buffer->joints->translation.y;
      out->translation.z = -buffer->joints->translation.z;
      out->rotation.x = buffer->joints->rotation.x;
      out->rotation.y = buffer->joints->rotation.y;
      out->rotation.z = buffer->joints->rotation.z;
      out->scale.x = buffer->joints->scale.x;
      out->scale.y = buffer->joints->scale.y;
      out->scale.z = buffer->joints->scale.z;
    }
  } else {
    FUN_0070d900(anim, frame - 1.0f, buffer, blend, count, first_joint,
                 (f32 *)out, eval);
  }
}
struct Unk0072d640Ang {
  i32 x, y, z;
};

struct Unk0072d640Anim {
  char pad0[0x34];
  unsigned char *node_flags;
};
struct Unk0072d640Vals {
  f32 translation[3];
  f32 rot[3];
  NUVEC scale;
};

void FUN_0072d640(struct Unk0072d640Anim *anim, i32 node, f32 frame,
                  numtx_s *matrix);

// FUNCTION: LEGOBATMAN 0x00737910
void NuAnimData2CalcMatrix(i32 a, i32 b, f32 c, i32 d) {
  FUN_0072d640((struct Unk0072d640Anim *)a, b, c, (numtx_s *)d);
}

void NuQFntPrintCharW(VUFNT *font, u16 *text, u32 flags);

void NuQFntUTF8toQCode(VUFNT *font, char *text, u16 *encoded);

void NuQFntMoveRS(void *stream, VUFNT *font, f32 x, f32 y, f32 z);

f32 NuQFntStringWidthUTF8Unk(VUFNT *font, char *text);

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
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
  u8 fixed_up;               // 0x12 (pointers fixed up after loading)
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
typedef void (*Unk0072eb50RootFn)(NUMTX *, void *, NUVEC *, void *, NUVEC *,
                                  f32);

void NuHGobjEvalAnim2Root(NUHGOBJ_EVAL *object_, struct ANI3_HEADER *animation_,
                          f32 time, i32 override_count,
                          NUHGOBJ_JOINT_OVERRIDE *overrides, NUMTX *matrices,
                          Unk0072eb50RootFn root_fn, void *root_data);
struct Unk0072e970Obj {
  char pad0[0x168];
  i32 f168;
};

struct Unk0072ee60Anim {
  char pad0[4];
  u16 count;
  char pad6[0xd];
  u8 flag;
};

void FUN_0072ee60(Unk0072e970Obj *obj, Unk0072ee60Anim *a1, f32 t1,
                  Unk0072ee60Anim *a2, f32 t2, f32 w, void *a4, void *a5,
                  void *a6, void *a7, void *a8);
i32 NuDisplayListAddRenderScene(void);

i32 FUN_00713a10(void);

// NuMtlUpdate as this unit's callers inline it.
#define NuMtlUpdateInline(mtl)                                                 \
  {                                                                            \
    NUMTL *mtl_v = (mtl);                                                      \
    NuMtlUpdatePS(mtl_v);                                                      \
    mtl_v->version++;                                                          \
  }

struct PrimMtl {
  u32 pad0[0x40 / 4];
  u32 f0 : 4;
  u32 f4 : 8;
  u32 f12 : 2;
  u32 f14 : 2;
  u32 f16 : 16;
  u8 pad44[0x74 - 0x44];
  i16 texture_id;
  u8 pad76[0x2c0 - 0x76];
  u16 version;
};
// GLOBAL: LEGOBATMAN 0x029f3f94
static PrimMtl *g_unk029f3f94 = 0; // z-clear material
// GLOBAL: LEGOBATMAN 0x029f3f98
static PrimMtl *g_unk029f3f98 = 0; // alpha mask material
struct Cam716b20 {
  int d[27];
};

void NuCameraSet(i32 a);

typedef struct NUPORTAL { // size 0x20
  NUPLANE plane;          // 0x00
  NUVEC *vertices;        // 0x10
  i16 vertex_count;       // 0x14
  u16 front_room;         // 0x16
  u16 back_room;          // 0x18
  i8 id;                  // 0x1a
  u8 unknown_1b[0x1];     // 0x1b
  u32 flags;              // 0x1c
} NUPORTAL;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUPORTAL_FRUSTUM { // size 0xa0
  f32 transposed_planes[32];      // 0x00
  NUPLANE *planes;                // 0x80
  NUVEC minimum;                  // 0x84
  NUVEC maximum;                  // 0x90
  i16 plane_count;                // 0x9c
  i16 room_id;                    // 0x9e
} NUPORTAL_FRUSTUM;

typedef struct NuPortalVisRoom { // size 0x18
  i16 *instance_indices;         // 0x00
  NUPLANE *planes;               // 0x04
  i16 *portal_indices;           // 0x08
  i16 instance_count;            // 0x0c
  u8 plane_count;                // 0x0e
  u8 portal_count;               // 0x0f
  u32 flags;                     // 0x10
  u8 priority;                   // 0x14
  u8 unknown_15[3];              // 0x15
} NuPortalVisRoom;

// Partial view of the scene (TCS NUGSCN layout, offsets checked against
// 0x731560, 0x731370 and 0x731140).
typedef struct PortalScene {
  char pad0[0x6c];
  i32 max_portals;        // 0x6c
  NUPORTAL *portals;      // 0x70
  i32 num_rooms;          // 0x74
  NuPortalVisRoom *rooms; // 0x78
  char pad7c[0x9c - 0x7c];
  NUPORTAL_FRUSTUM *portal_frusta[16]; // 0x9c
  i32 num_portal_frusta;               // 0xdc
  i32 camera_room;                     // 0xe0
  i32 portal_depth;                    // 0xe4
  char pade8[0xf0 - 0xe8];
  i32 sphere_count;          // 0xf0
  i32 portal_instance_count; // 0xf4
  char *spheres;             // 0xf8
} PortalScene;
i32 NuPortalVisibility(PortalScene *scene);
struct VISIBILITY_TREE_BOUNDS {
  NUVEC center;
  f32 pad0c;
  NUVEC extent;
  f32 pad1c;
};

struct VISIBILITY_TREE_NODE {
  u16 bounds_index;
  u16 subtree_instance_count;
  u16 child_count;
  u16 child_first;
  u16 instance_count;
  u16 instance_first;
};
struct VISIBILITY_INSTANCE_TREE {
  u8 pad0[8];
  u16 *instance_ids;
  VISIBILITY_TREE_BOUNDS *instance_bounds;
  u8 pad10[4];
  VISIBILITY_TREE_NODE *nodes;
  VISIBILITY_TREE_BOUNDS *node_bounds;
  u16 root_count;
  u8 pad1e[2];
  u16 *root_indices;
  f32 *root_far_distance;
};

struct Unk7183e0Result {
  u8 pad0[0x14];
  VISIBILITY_INSTANCE_TREE *instance_tree;
  u8 pad18[0x10];
  union {
    u32 flags;
    struct {
      u32 low : 4;
      u32 instance_tree_bit : 1;
    } bits;
  };
};
void NuVisiInstTree(struct Unk7183e0Result *result, void *scene);
void SetCameraUnk716b20(Cam716b20 *cam);
extern i32 do_InstTree;
Cam716b20 g_cam29f3d90 = {0};
// GLOBAL: LEGOBATMAN 0x029f3fb8
Cam716b20 *g_cam29f3fb8 = 0;
// GLOBAL: LEGOBATMAN 0x009a6eb8
i32 g_unk009a6eb8 = 1;
// GLOBAL: LEGOBATMAN 0x029f3fac
void *g_unk029f3fac = 0;

// TCS layout, from saga-pc nu2api/nucore/nuanimdata.h
typedef struct state_anim_s { // size 0xc
  u16 count;                  // 0x0
  u16 unknown_0002;           // 0x2
  f32 *times;                 // 0x4
  u8 *values;                 // 0x8
} STATE_ANIM;
i32 StateAnimEvaluate2(STATE_ANIM *state, u8 *index, u8 *value, f32 frame);

// FUNCTION: LEGOBATMAN 0x0072d640
void FUN_0072d640(Unk0072d640Anim *anim, i32 node, f32 frame, numtx_s *matrix) {
  Unk0072d640Ang angles;
  u32 flags = anim->node_flags[node];
  Unk0072d640Vals *values =
      (Unk0072d640Vals *)((GlobalBufView *)globalbuffer)->animation_values;
  ANI_Ani3ExtractAllNodeCurves((ANI3_PLAYHEADER *)anim, frame - 1.0,
                               (f32 *)values, node, 0);
  if (flags & 1) {
    angles.x = (i32)(values->rot[0] * 10430.3779296875);
    angles.y = (i32)(values->rot[1] * 10430.3779296875);
    angles.z = (i32)(values->rot[2] * 10430.3779296875);
    NuMtxSetRotateXYZUnk(matrix, (struct CutAngVec3 *)&angles);
  } else {
    NuMtxSetIdentity(matrix);
  }
  if (flags & 8) {
    NuMtxPreScale(matrix, &values->scale);
  }
  NuMtxTranslate(matrix, (nuvec_s *)values);
  Nu3dIncludesMtxFlipZ(matrix);
}

// Local view of the material at its used offsets.
struct Mtl727b60 {
  u16 in_use : 1;
  u16 unk_bit1 : 1;
  u16 flag_04 : 1;
  u16 unk_bit3 : 1;
  u16 sort_layer : 8;
  u16 unk_bits12 : 4;
  char pad0[0x30 - 2];
  Mtl727b60 *next;
  char pad1[0x3c - 0x34];
  void *display_list;
  union {
    u32 word;
    struct {
      u32 alpha_mode : 4;
    } attribs;
  };
  u32 word2;
  char pad2[0x54 - 0x48];
  f32 diffuse_r, diffuse_g, diffuse_b;
  char pad3[0x70 - 0x60];
  f32 opacity;
  i16 texture_id;
  char pad4[0x1f0 - 0x76];
  u32 flags1f0_lo : 18;
  u32 is_2d : 1;
  u32 flags1f0_hi : 13;
  char pad5[0x2c0 - 0x1f4];
  u16 version;
  u16 pad6;
};

void NuMtlUpdate(NUMTL *mtl);

void NuDisplayListBurstRndrSpecial(struct nuhspecial_s *handle, u32 count,
                                   struct numtx_s *matrices, i32 clip);

void *NuRndrGobj(void *object, numtx_s *matrix);

void NuDisplayListUpdateSpecial(struct nuhspecial_s *special);

struct MtlFlags {
  short in_use : 1;
};
void NuMtlDestroy(struct MtlFlags *material);
void NuTexDestroy(int);
void NuQFntSetScale2d(VUFNT *font, f32 x_scale, f32 y_scale);
u16 UnicodeToIndexFast(vucharidx_s *map, i32 count, u16 unicode);
#include "../nucore/numem.h"

// 0x006fceb0 is a lone `ret`: static and empty, but called with arguments, so
// VC8 keeps the calls and knows they clobber nothing.
static void NuErrorUnk006fceb0(...) {}

extern "C" i32 NuMtlSetCurrentRenderPlane(i32 render_plane);

i32 NuTexGetHeight(i32 tex_id);

i32 NuTexGetWidth(i32 tex_id);

struct QfMtl; // Unk_006f01e0's name for NUMTL
int NuTexRead(char *path, struct Unk6e6060Tex **cursor, void *buf_end);
struct QFntLoadMtl {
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
struct DLMtx;
u16 NuQFntEncodeUnicodeChar(VUFNT *font, u16 character);
// from saga nu2api/nu3d/nu3d_includes.cpp
// GLOBAL: LEGOBATMAN 0x029f1884
static NUNATIVETEX **g_unk029f1884 = 0;
struct ClipV3 {
  f32 x, y, z;
};

// GLOBAL: LEGOBATMAN 0x029e6514
extern int nuspecial_nshadowlights;

// GLOBAL: LEGOBATMAN 0x029ee850
extern int nuspecial_shadowLightClipOverrides[4];

// GLOBAL: LEGOBATMAN 0x029f1964
extern int nuspecial_shadowLightHaveClipOverrides;

struct nulight_s {
  unsigned char pad0[4];
  unsigned char enabled; // 0x04
  unsigned char pad5;
  unsigned char casts_shadow; // 0x06
  unsigned char pad7[0x12e0 - 7];
  int shadow_active; // 0x12e0
};

// GLOBAL: LEGOBATMAN 0x029edc84
extern nulight_s *nuspecial_shadowlights[4];

// FUNCTION: LEGOBATMAN 0x00739910
extern "C" i32 _NuSpecialClipTestShadowLights(ClipV3 *minimum, ClipV3 *maximum,
                                              i32 force) {
  i32 any = 0;
  if (force) {
    nuspecial_shadowLightHaveClipOverrides = 0;
  }
  if (nuspecial_shadowLightHaveClipOverrides) {
    for (i32 light = 0; light != nuspecial_nshadowlights; ++light) {
      if (nuspecial_shadowLightClipOverrides[light] > 0) {
        any = 1;
        break;
      }
    }
  } else {
    ClipV4 min_copy;
    ClipV4 max_copy;
    for (i32 light = 0; light != nuspecial_nshadowlights; ++light) {
      ClipLight738e60 *clip = (ClipLight738e60 *)nuspecial_shadowlights[light];
      *(ClipV3 *)&min_copy = *minimum;
      *(ClipV3 *)&max_copy = *maximum;
      ClipV4 min_box;
      ClipV4 max_box;
      max_box.x = max_copy.x;
      max_box.y = max_copy.y;
      max_box.z = max_copy.z;
      max_box.w = max_copy.w;
      min_box.x = min_copy.x;
      min_box.y = min_copy.y;
      min_box.z = min_copy.z;
      min_box.w = min_copy.w;
      i32 result = clip->FUN_00738e60(&min_box, &max_box);
      nuspecial_shadowLightClipOverrides[light] = result;
      if (result > 0) {
        any = 1;
      }
    }
    nuspecial_shadowLightHaveClipOverrides = 1;
  }
  return any;
}

void NuQFntPrintCharWHook(void *, VUFNT *font, u16 *text, u32 flags);
f32 NuQFntPrintLenW(vufnt_s *font_, u16 *str);

#define PrintLen739a50(font, text) (NuQFntPrintLenW((vufnt_s *)(font), (text)))

#define SetICGap739a50(font, ic_gap_)                                          \
  {                                                                            \
    VUFNT *font_v = (font);                                                    \
    f32 ic_gap_v = (ic_gap_);                                                  \
    if (font_v == NULL) {                                                      \
      font_v = system_qfont;                                                   \
    }                                                                          \
    if (font_v != NULL) {                                                      \
      font_v->ic_gap = ic_gap_v;                                               \
    }                                                                          \
  }

#define SetScale739a50(stream, font, x_scale_, y_scale_)                       \
  do {                                                                         \
    VUFNT *vufnt = (font);                                                     \
    *vufnt->x_scale = (x_scale_);                                              \
    if (NuQFntMode & 4) {                                                      \
      *vufnt->y_scale = (y_scale_);                                            \
    } else {                                                                   \
      *vufnt->y_scale = (f32)((y_scale_) * 0.5);                               \
    }                                                                          \
  } while (0)

#define SetSpaceWidth739a50(font, width) (nuqfnt_space_width = (width))
// GLOBAL: LEGOBATMAN 0x009a6dd0
f32 qfnt_justify_squash = 1.0f;
// GLOBAL: LEGOBATMAN 0x009a6dd4
f32 qfnt_justify_stretch = 1.0f;

// from saga-pc nu2api/nu3d_includes.cpp (NuQFntPrintJustifiedRSW)
// FUNCTION: LEGOBATMAN 0x00739a50
f32 NuQFntPrintJustifiedRSW(void *stream, VUFNT *font, u16 *text, f32 x, f32 y,
                            f32 z, f32 sx, f32 sy, f32 width, f32 line_spacing,
                            u32 colour, NUMTX *matrix) {
  u16 line[256];
  u16 *word_start;
  u16 *line_start;
  i32 length;
  i32 words;
  i32 line_number;
  i32 punctuation_spaces;
  i32 extra_spaces;
  f32 word_width;
  f32 printed_space_width;
  f32 words_width;
  f32 line_height;
  f32 space_width;
  f32 saved_space_width;
  f32 saved_ic_gap;
  f32 scale;
  u16 hyphen;
  {
    // Scoped: the original shares this slot with word_start and scale.
    u16 encoded_space[2] = {0x20, 0};
    saved_space_width = nuqfnt_space_width;
    saved_ic_gap = font->ic_gap;
    space_width =
        nuqfnt_space_width == 0.0f ? font->space_width : nuqfnt_space_width;
    font->platform_data->colour = colour;
    SetScale739a50(stream, font, sx, sy);
    SetSpaceWidth739a50(font, space_width);
    printed_space_width = PrintLen739a50(font, encoded_space);
  }
  line_number = 0;
  if (matrix != NULL) {
    font->platform_data->matrix = *matrix;
  }
  f32 *y_scale = font->y_scale;
  i32 unicode_count = font->unicode_count;
  VUCHARIDX *unicode_map = font->unicode_map;
  line_height = font->height * *y_scale * qfnt_height_scale;
  hyphen = UnicodeToIndexFast(unicode_map, unicode_count, '-');
  do {
    words = 0;
    words_width = 0.0f;
    punctuation_spaces = 0;
    line_start = text;
    SetICGap739a50(font, saved_ic_gap);
    SetScale739a50(stream, font, sx, sy);
    for (;;) {
      word_start = text;
      length = 0;
      extra_spaces = 0;
      while (*text != 0 && *text != hyphen &&
             (*text != 0x20 || text[1] == '!' || text[1] == '?' ||
              text[1] == '.' || text[1] == ',')) {
        if (*text == 0x20) {
          ++extra_spaces;
        } else {
          line[length] = *text;
          line[length + 1] = 0;
          if (PrintLen739a50(font, line) > width) {
            line[length] = 0;
            break;
          }
          ++length;
        }
        ++text;
      }
      if (length > 256) {
        NuErrorUnk006fceb0();
      }
      if (*text == hyphen) {
        line[length++] = hyphen;
        ++text;
      }
      while (*text == 0x20) {
        ++text;
      }
      line[length] = 0;
      word_width = PrintLen739a50(font, line);
      if (words == 0 || (f32)(words + punctuation_spaces + extra_spaces) *
                                    printed_space_width +
                                (word_width + words_width) <=
                            width * qfnt_justify_squash) {
        words_width += word_width;
        ++words;
        punctuation_spaces += extra_spaces;
      } else {
        text = word_start;
        break;
      }
      if (*text == 0) {
        word_start = text;
        break;
      }
    }
    if ((word_start - line_start) > 256) {
      NuErrorUnk006fceb0();
    }
    length = 0;
    while (line_start < word_start) {
      if (*line_start == 0x20) {
        line[length++] = *line_start++;
        while (*line_start == 0x20) {
          ++line_start;
        }
      } else {
        line[length++] = *line_start++;
      }
    }
    line[length] = 0;
    if (*text == 0) {
      scale = MIN(1.0f, width / ((f32)(words - 1 + punctuation_spaces) *
                                     printed_space_width +
                                 words_width));
    } else if (words == 1) {
      scale = width / words_width;
    } else {
      scale = MIN(
          qfnt_justify_stretch,
          width / ((f32)(words - 1 + punctuation_spaces) * printed_space_width +
                   words_width));
    }
    SetScale739a50(stream, font, sx * scale, sy);
    words_width *= scale;
    if (*text == 0) {
      SetSpaceWidth739a50(font, space_width * scale);
    } else if (words == 1) {
      SetSpaceWidth739a50(font, space_width);
    } else {
      SetSpaceWidth739a50(font, (width - words_width) * space_width /
                                    (scale * printed_space_width *
                                     MAX(0, words - 1 + punctuation_spaces)));
    }
    {
      void *stream_ = stream;
      VUFNT *font_ = font;
      f32 x_ = x;
      f32 y_ = (f32)line_number * line_height * line_spacing + y;
      f32 z_ = z;
      if (nuqfnt_cs_mode != 4) {
        x_ = x_ * qfnt_rezscale_w + qfnt_offscale_x;
        y_ = y_ * qfnt_rezscale_h + qfnt_offscale_y -
             font_->baseline * *font_->y_scale;
      }
      font_->platform_data->x = x_;
      font_->platform_data->y = y_;
      font_->platform_data->z = z_;
    }
    if (matrix != NULL) {
      NuQFntPrintCharWHook(stream, font, line, 4);
    } else {
      NuQFntPrintCharWHook(stream, font, line, 0);
    }
    ++line_number;
  } while (*text != 0);
  SetSpaceWidth739a50(font, saved_space_width);
  SetICGap739a50(font, saved_ic_gap);
  return (f32)line_number * line_height * line_spacing;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00737930
void NuQFntPrintCharWHook(void *, VUFNT *font, u16 *text, u32 flags) {
  NuQFntPrintCharW(font, text, flags);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00737950
void NuQFntPrintW(VUFNT *font, u16 *text) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font != NULL) {
    NuQFntPrintCharW(font, text, NuQFntMode);
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00737980
void NuQFntPrintU(VUFNT *font, char *text) {
  u16 encoded[1024];
  if (font == NULL) {
    font = system_qfont;
  }
  if (font != NULL && text != NULL) {
    NuQFntUTF8toQCode(font, text, encoded);
    NuQFntPrintCharW(font, encoded, NuQFntMode);
  }
}

// FUNCTION: LEGOBATMAN 0x007379f0
void NuQFntPrintV(VUFNT *font, const char *fmt, va_list args) {
  char buf[0x400];
  vsprintf(buf, fmt, args);
  NuQFntPrintU(font, buf);
}

// FUNCTION: LEGOBATMAN 0x00737a50
void NuQFntPrintEx(VUFNT *font, i32 x, i32 y, i32 alignment, const char *format,
                   ...) {
  char text[1024];
  va_list arguments;
  i32 width;
  i32 left;

  if (g_unk029f3f40 < 16) {
    g_unk029edb20[g_unk029f3f40++] = NuQFntMode;
  }
  NuQFntMode = 2;
  va_start(arguments, format);
  vsprintf(text, format, arguments);
  va_end(arguments);
  width = (i32)NuQFntStringWidthUTF8Unk(font, text);
  switch (alignment) {
  case 0x10:
    left = x;
    break;
  case 0x20:
    left = x - width;
    break;
  case 0x40:
    left = x - width / 2;
    break;
  default:
    left = x;
    break;
  }
  {
    VUFNT *f = font;
    if (f == NULL) {
      f = system_qfont;
    }
    if (f != NULL) {
      void *stream;
      if (NuQFntMode & 2) {
        stream = NULL;
      } else {
        stream = (char *)*(void **)((char *)f + 0x40) + 4;
      }
      NuQFntMoveRS(stream, (vufnt_s *)f, (f32)left, (f32)y, 0.0f);
    }
  }
  NuQFntPrintU(font, text);
  if (g_unk029f3f40 > 0) {
    NuQFntMode = g_unk029edb20[--g_unk029f3f40];
  }
}

// FUNCTION: LEGOBATMAN 0x00737b90
void NuQFntPrint2dW(VUFNT *font, u16 *text) {
  if (g_unk029f3f40 < 16) {
    g_unk029edb20[g_unk029f3f40++] = NuQFntMode;
  }
  NuQFntMode = 2;
  NuQFntPrintW(font, text);
  if (g_unk029f3f40 > 0) {
    NuQFntMode = g_unk029edb20[--g_unk029f3f40];
  }
}

// FUNCTION: LEGOBATMAN 0x00737c00
void NuQFntPrint2dU(VUFNT *font, char *text) {
  if (g_unk029f3f40 < 16) {
    g_unk029edb20[g_unk029f3f40++] = NuQFntMode;
  }
  NuQFntMode = 2;
  NuQFntPrintU(font, text);
  if (g_unk029f3f40 > 0) {
    NuQFntMode = g_unk029edb20[--g_unk029f3f40];
  }
}

// FUNCTION: LEGOBATMAN 0x00737c60
void NuQFntPrint3DW(VUFNT *font, u16 *text) {
  if (g_unk029f3f40 < 16) {
    g_unk029edb20[g_unk029f3f40++] = NuQFntMode;
  }
  NuQFntMode = 4;
  NuQFntPrintW(font, text);
  if (g_unk029f3f40 > 0) {
    NuQFntMode = g_unk029edb20[--g_unk029f3f40];
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00737cd0
void NuQFntPrint3DU(VUFNT *font, char *text) {
  if (g_unk029f3f40 < 16) {
    g_unk029edb20[g_unk029f3f40++] = NuQFntMode;
  }
  NuQFntMode = 4;
  NuQFntPrintU(font, text);
  if (g_unk029f3f40 > 0) {
    NuQFntMode = g_unk029edb20[--g_unk029f3f40];
  }
}

struct Unk0072e970Buf {
  i32 joint_count;
  i16 max_joints;
  void *joints;
  u8 *joint_flags;
};

// FUNCTION: LEGOBATMAN 0x0070c860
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
  quarter = whole & 3;
  stride = anim->key_stride;
  constants = (u16 *)anim->constants - 16;
  keys = anim->keys + whole / 4 * stride;
  count = joint_count;
  if (anim->node_count < count) {
    count = anim->node_count;
  }
  end_flags = node_flags + first_joint;
  joint_flags = buffer->joint_flags + first_joint;
  for (; node_flags < end_flags; ++node_flags) {
    u8 flags = *node_flags;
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
    u8 flags = *node_flags;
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
            *out = CalcValue1648((char *)keys, quarter, stride, fraction,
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
void VuQuatSlerpFast(NUQUAT *out, NUQUAT *a, NUQUAT *b, f32 blend);

// Blend variant of the Quat3 player (saga-pc
// ANI_SimpleAni3PlayerV4Joint_Blend_Quat3): the quaternion w comes from
// sqrt(1 - x*x - y*y - z*z); sampled rotations are slerped onto the buffer.
// FUNCTION: LEGOBATMAN 0x0070cbb0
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
  u32 type;

  key = frame - (f32)anim->first_frame;
  key = key * (anim->key_count - 1);
  frame = key / (anim->frame_count - 1);
  frame = NuFmax(frame, 0.0f);
  if (frame >= anim->key_count) {
    frame = (f32)(anim->key_count - 1);
  }
  out = buffer->animation_values;
  whole = (i32)frame;
  quarter = whole & 3;
  stride = anim->key_stride;
  curve_types = anim->curve_types;
  scale_min = anim->scale_min;
  fraction = frame - (f32)whole;
  constants = (u16 *)anim->constants - 16;
  keys = anim->keys + (whole / 4) * stride;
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
    for (group = 0; group < 3; ++group) {
      if ((*node_flags & CurveGroupMasks[group]) == 0) {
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
        }
        out += 4;
        curve_types += 3;
      } else if (group == 1) {
        __declspec(align(16)) f32 first[4];
        __declspec(align(16)) f32 second[4];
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
        VuQuatSlerpFast((NUQUAT *)out, (NUQUAT *)out, &sampled, blend);
        out += 4;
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
            value = CalcValue1648((char *)keys, quarter, stride, fraction,
                                  scale_min);
            keys += 8;
            ++scale_min;
            break;
          default:
            value = (f32)constants[type] * anim->scale + anim->minimum;
            break;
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
// FUNCTION: LEGOBATMAN 0x0070d1e0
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
  u32 type;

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
  end_flags = node_flags + first_joint;
  joint_flags = buffer->joint_flags + first_joint;
  if (first_joint != 0) {
    root = 0;
  } else if (root != 0) {
    root[0] = root[1] = root[2] = 0.0f;
    root[4] = root[5] = root[6] = 0.0f;
    root[7] = 1.0f;
    root[8] = root[9] = root[10] = 1.0f;
  }
  for (; node_flags < end_flags; ++node_flags) {
    for (group = 0; group < 3; ++group) {
      if ((*node_flags & CurveGroupMasks[group]) == 0) {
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
      out += 4;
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
          __m128 current_v;
          current_v = _mm_load_ps(&current.x);
          products = _mm_mul_ps(*(__m128 *)&identity, current_v);
          products =
              _mm_add_ps(_mm_shuffle_ps(products, products, 0x4e), products);
          products =
              _mm_add_ss(_mm_shuffle_ps(products, products, 0xb1), products);
          if (products.m128_f32[0] < 0.0f) {
            *(__m128 *)&identity =
                _mm_sub_ps(_mm_setzero_ps(), *(__m128 *)&identity);
          }
          result =
              _mm_add_ps(_mm_mul_ps(_mm_sub_ps(*(__m128 *)&identity, current_v),
                                    _mm_set1_ps(blend)),
                         current_v);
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
        f32 first[3];
        f32 second[3];
        __declspec(align(16)) NUQUAT first_quat;
        __declspec(align(16)) NUQUAT second_quat;
        __declspec(align(16)) NUQUAT sampled;
        __m128 products;
        __m128 result;
        __m128 second_v;
        __m128 first_v;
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
        first_v = _mm_load_ps(&first_quat.x);
        second_v = _mm_load_ps(&second_quat.x);
        products = _mm_mul_ps(second_v, first_v);
        products =
            _mm_add_ps(_mm_shuffle_ps(products, products, 0x4e), products);
        products =
            _mm_add_ss(_mm_shuffle_ps(products, products, 0xb1), products);
        if (products.m128_f32[0] < 0.0f) {
          second_v = _mm_sub_ps(_mm_setzero_ps(), second_v);
          _mm_store_ps(&second_quat.x, second_v);
        }
        result = _mm_add_ps(
            _mm_mul_ps(_mm_sub_ps(second_v, first_v), _mm_set1_ps(fraction)),
            first_v);
        products = _mm_mul_ps(result, result);
        products =
            _mm_add_ps(_mm_shuffle_ps(products, products, 0x4e), products);
        products =
            _mm_add_ps(_mm_shuffle_ps(products, products, 0xb1), products);
        products = _mm_div_ss(_mm_load_ps((f32 *)&vumtx_identity),
                              _mm_sqrt_ss(products));
        _mm_store_ps(&sampled.x,
                     _mm_mul_ps(_mm_shuffle_ps(products, products, 0), result));
        VuQuatSlerpFast((NUQUAT *)out, (NUQUAT *)out, &sampled, blend);
        if (root != 0) {
          *(NUQUAT *)(root + 4) = sampled;
        }
        out += 4;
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
            value = CalcValue1648((char *)keys, quarter, stride, fraction,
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
void NuHGobjEval(NUHGOBJ_EVAL *object, i32 override_count, void *override_data,
                 numtx_s *matrices);
void PCBuildLegacySkeletalJoint(DWA_CURVE_CELL *curves, i8 *formats,
                                u8 node_flags, NUANIM_TIME2 *time,
                                NUHGOBJ_EVAL_JOINT *joint, NUVEC *scale,
                                NUVEC *parent_scale, NUMTX *matrix,
                                NUHGOBJ_JOINT_OVERRIDE *override,
                                NUVEC *root_translation,
                                NUVEC *locator_translation);
// GLOBAL: LEGOBATMAN 0x029f3f58
i32 ddmaxjoints = 0;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00737d30
void NuHGobjEvalAnim2(NUHGOBJ_EVAL *object, ANI3_HEADER *animation, f32 time,
                      i32 override_count, NUHGOBJ_JOINT_OVERRIDE *overrides,
                      NUMTX *matrices) {
  NuHGobjEvalAnim2Root(object, animation, time, override_count, overrides,
                       matrices, NULL, NULL);
}

// FUNCTION: LEGOBATMAN 0x00737d60
void FUN_00737d60(i32 a, u32 *b, f32 c, i32 d, f32 e, f32 f, i32 g, i32 h,
                  i32 i) {
  if ((*b & 0xffffff00) == 0x414e4900) {
    FUN_0072ee60((Unk0072e970Obj *)a, (Unk0072ee60Anim *)b, c,
                 (Unk0072ee60Anim *)d, e, f, (void *)g, (void *)h, (void *)i, 0,
                 0);
    return;
  }
  AnimationDiagnosticNoOp();
}

// FUNCTION: LEGOBATMAN 0x0070d900
i32 FUN_0070d900(ANI3_PLAYHEADER *anim, f32 frame, ANI3_BUFFER *buffer,
                 f32 blend, i32 joint_count, i32 first_joint, f32 *root,
                 void *object) {
  f32 inverse_blend = 1.0f - blend;
  f32 *root_start = root;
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

  if (buffer->use_quaternions != 0) {
    return FUN_0070d1e0(anim, frame, buffer, blend, joint_count, first_joint,
                        root, object);
  }
  node_flags = anim->node_flags;
  frame -= (f32)(i32)anim->first_frame;
  frame *= (f32)(anim->key_count - 1);
  frame /= (f32)(anim->frame_count - 1);
  frame = NuFmax(frame, 0.0f);
  if (frame >= anim->key_count) {
    frame = (f32)(anim->key_count - 1);
  }
  out = buffer->animation_values;
  whole = (i32)frame;
  scale_min = anim->scale_min;
  quarter = whole & 3;
  fraction = frame - whole;
  stride = anim->key_stride;
  curve_types = anim->curve_types;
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
  } else if (root != 0) {
    root[0] = root[1] = root[2] = 0.0f;
    root[4] = root[5] = root[6] = 0.0f;
    root[8] = root[9] = root[10] = 1.0f;
  }
  for (; node_flags < end_flags; ++node_flags) {
    u8 flags = *node_flags;
    for (group = 0; group < 3; ++group) {
      if ((flags & CurveGroupMasks[group]) == 0) {
        out += 4;
        curve_types += 3;
      } else {
        for (i = 0; i < 3; ++i) {
          u32 type = *curve_types++;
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
    u8 flags = *node_flags;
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
          u32 type = *curve_types++;
          switch (type) {
          case 6:
            value = FUN_0070bf70((char *)keys, quarter, stride, fraction,
                                 scale_min);
            keys += 4;
            ++scale_min;
            break;
          case 7:
            value = CalcValue1648((char *)keys, quarter, stride, fraction,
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
            i32 angle = (i32)(delta * 65536.0 / 6.2831854820251465) & 0xffff;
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
  if (root_start != 0) {
    root_start[2] = -root_start[2];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070dd40
void ANI_Ani3ExtractAllNodeCurves(ANI3_PLAYHEADER *anim, f32 frame, f32 *values,
                                  i32 node, char *curve_mask) {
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
  quarter = whole_key & 3;
  stride = anim->key_stride;
  fraction = frame - whole_key;
  force_zero = (u8 *)(types + anim->node_count * anim->curve_count);
  constants = anim->constants;
  curve_constants = (u16 *)constants + anim->constant_index - 16;
  scale_min = anim->scale_min;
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
          FUN_0070bf70((char *)keys, quarter, stride, fraction, scale_min);
      keys += 4;
      ++scale_min;
      break;
    case 7:
      *values =
          CalcValue1648((char *)keys, quarter, stride, key_fraction, scale_min);
      keys += 8;
      ++scale_min;
      break;
    case 8:
      *values = (f32)constants[keys[quarter]];
      keys += 4;
      break;
    case 10: {
      u8 key = keys[quarter];
      *(i32 *)values = constants[key + 1] | (constants[key] << 16);
    }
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
  ANI_Ani3ExtractAllNodeCurves((ANI3_PLAYHEADER *)anim, frame - 1.0, values,
                               node, curve_mask);
  return values;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070e0a0
void NuAnimCurveSetApplyBlendToJoint2(NUANIM_LEGACY_SET *first,
                                      NUANIM_TIME2 *first_time,
                                      NUANIM_LEGACY_SET *second,
                                      NUANIM_TIME2 *second_time, f32 blend,
                                      NUHGOBJ_EVAL_JOINT *joint, NUVEC *scale,
                                      NUVEC *parent_scale, NUMTX *matrix,
                                      NUHGOBJ_JOINT_OVERRIDE *override_anim) {
  f32 inverse_blend = 1.0f - blend;
  u8 flags = override_anim != NULL ? override_anim->flags : 0;
  NUANGVEC angles;
  f32 r[3];
  f32 r0[3];
  f32 r1[3];
  f32 s0[3];
  f32 s1[3];
  NUVEC translation;
  NUVEC negative_pivot;
  i32 component;

  if ((first->flags & ANI3_NODE_ROTATION) ||
      (second->flags & ANI3_NODE_ROTATION) || (flags & 1)) {
    for (component = 3; component <= 5; ++component) {
      if (first->curves[component] != NULL) {
        r0[component - 3] =
            NuAnimCurveCalcVal2(first->curves[component], first_time);
      } else {
        r0[component - 3] = first->constants[component];
      }
      if (second->curves[component] != NULL) {
        r1[component - 3] =
            NuAnimCurveCalcVal2(second->curves[component], second_time);
      } else {
        r1[component - 3] = second->constants[component];
      }
    }
    r0[0] -= ((f64)r0[0] - r1[0] > 3.1415927410125732) * 6.2831854820251465;
    r1[0] -= ((f64)r1[0] - r0[0] > 3.1415927410125732) * 6.2831854820251465;
    r0[1] -= ((f64)r0[1] - r1[1] > 3.1415927410125732) * 6.2831854820251465;
    r1[1] -= ((f64)r1[1] - r0[1] > 3.1415927410125732) * 6.2831854820251465;
    r0[2] -= ((f64)r0[2] - r1[2] > 3.1415927410125732) * 6.2831854820251465;
    r1[2] -= ((f64)r1[2] - r0[2] > 3.1415927410125732) * 6.2831854820251465;
    r[0] = r0[0] * inverse_blend + r1[0] * blend;
    r[1] = r0[1] * inverse_blend + r1[1] * blend;
    r[2] = r0[2] * inverse_blend + r1[2] * blend;
    if (flags & 1) {
      r[0] += override_anim->rotation.x;
      r[1] += override_anim->rotation.y;
      r[2] += override_anim->rotation.z;
      angles.x = (i32)(r[0] * PC_NUANG_PER_RADIAN);
      angles.y = (i32)(r[1] * PC_NUANG_PER_RADIAN);
      angles.z = (i32)(r[2] * PC_NUANG_PER_RADIAN);
      if (flags & 8) {
        PC_LEGACY_LIMIT_ANGLE(angles.x, override_anim->rotation_max[0],
                              override_anim->rotation_min[0]);
      }
      if (flags & 0x10) {
        PC_LEGACY_LIMIT_ANGLE(angles.y, override_anim->rotation_max[1],
                              override_anim->rotation_min[1]);
      }
      if (flags & 0x20) {
        PC_LEGACY_LIMIT_ANGLE(angles.z, override_anim->rotation_max[2],
                              override_anim->rotation_min[2]);
      }
    } else {
      angles.x = (i32)(r[0] * PC_NUANG_PER_RADIAN);
      angles.y = (i32)(r[1] * PC_NUANG_PER_RADIAN);
      angles.z = (i32)(r[2] * PC_NUANG_PER_RADIAN);
    }
    NuMtxSetRotateXYZVU0(matrix, &angles);
  } else {
    NuMtxSetIdentity(matrix);
  }
  if ((first->flags & ANI3_NODE_BIND_ROTATION) ||
      (second->flags & ANI3_NODE_BIND_ROTATION)) {
    NuMtxMulRVU0(matrix, matrix, &joint->bind_matrix);
  }
  if ((first->flags & ANI3_NODE_SCALE) || (second->flags & ANI3_NODE_SCALE) ||
      (flags & 4)) {
    for (component = 6; component <= 8; ++component) {
      if (first->curves[component] != NULL) {
        s0[component - 6] =
            NuAnimCurveCalcVal2(first->curves[component], first_time);
      } else {
        s0[component - 6] = first->constants[component];
      }
      if (second->curves[component] != NULL) {
        s1[component - 6] =
            NuAnimCurveCalcVal2(second->curves[component], second_time);
      } else {
        s1[component - 6] = second->constants[component];
      }
    }
    scale->x = blend * s0[0] + inverse_blend * s1[0];
    scale->y = blend * s0[1] + inverse_blend * s1[1];
    scale->z = blend * s0[2] + inverse_blend * s1[2];
    if (flags & 4) {
      scale->x += override_anim->scale.x;
      scale->y += override_anim->scale.y;
      scale->z += override_anim->scale.z;
    }
    NuMtxPreScaleVU0(matrix, scale);
    scale->x *= parent_scale->x;
    scale->y *= parent_scale->y;
    scale->z *= parent_scale->z;
  } else {
    *scale = *parent_scale;
  }
  if ((first->flags | second->flags) & ANI3_NODE_SCALE_COMPENSATE) {
    NUVEC inverse_scale;

    if (parent_scale->x != 0.0f && parent_scale->y != 0.0f &&
        parent_scale->z != 0.0f) {
      inverse_scale.x = 1.0f / parent_scale->x;
      inverse_scale.y = 1.0f / parent_scale->y;
      inverse_scale.z = 1.0f / parent_scale->z;
    } else {
      inverse_scale.x = 0.0f;
      inverse_scale.y = 0.0f;
      inverse_scale.z = 0.0f;
    }
    NuMtxScaleVU0(matrix, &inverse_scale);
    scale->x *= inverse_scale.x;
    scale->y *= inverse_scale.y;
    scale->z *= inverse_scale.z;
  }
  for (component = 0; component <= 2; ++component) {
    if (first->curves[component] != NULL) {
      (&translation.x)[component] =
          NuAnimCurveCalcVal2(first->curves[component], first_time) *
          inverse_blend;
    } else {
      (&translation.x)[component] = first->constants[component] * inverse_blend;
    }
    if (second->curves[component] != NULL) {
      (&translation.x)[component] +=
          NuAnimCurveCalcVal2(second->curves[component], second_time) * blend;
    } else {
      (&translation.x)[component] += second->constants[component] * blend;
    }
  }
  if (flags & 2) {
    translation.x += override_anim->translation.x;
    translation.y += override_anim->translation.y;
    translation.z += override_anim->translation.z;
  }
  NuMtxTranslate(matrix, &translation);
  if (joint->flags & 8) {
    NuMtxPreTranslate(matrix, &joint->pivot);
    negative_pivot.x = -joint->pivot.x;
    negative_pivot.y = -joint->pivot.y;
    negative_pivot.z = -joint->pivot.z;
    NuMtxTranslate(matrix, &negative_pivot);
  }
  Nu3dIncludesMtxFlipZ(matrix);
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
      scale->x = scale->y = scale->z = 0.0f;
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

struct Unk0070ed20Special { // size 0x50
  char pad0[0x44];
  char *name;
  char pad48[0x50 - 0x48];
};
struct Unk0070ed20Display { // size 0xd0
  char pad0[0xb4];
  char *name;
  char padb8[0xd0 - 0xb8];
};
struct Unk0070ed20List {
  char pad0[0x6c];
  i32 special_count;
  Unk0070ed20Display *specials;
};
struct Unk0070ed20Scene {
  char pad0[0x24];
  i32 special_count;
  Unk0070ed20Special *specials;
  char pad2c[0x110 - 0x2c];
  Unk0070ed20List *display_list;
};

// from saga-pc nu2api/nu3d_includes.cpp (NuSpecialList)
// FUNCTION: LEGOBATMAN 0x0070ed20
void FUN_0070ed20(Unk0070ed20Scene *scene) {
  Unk0070ed20Special *special;
  Unk0070ed20Display *display_special;
  i32 index;

  if (scene == NULL) {
    return;
  }
  special = scene->specials;
  for (index = 0; index < scene->special_count; ++index, ++special) {
    if (special_debug) {
      NuDebugUnk006fced0(index, special->name);
    }
  }
  if (scene->display_list != NULL) {
    display_special = scene->display_list->specials;
    for (index = 0; index < scene->display_list->special_count;
         ++index, ++display_special) {
      if (special_debug) {
        NuDebugUnk006fced0(index, display_special->name);
      }
    }
  }
}
void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);
void NuMtxPreScale(NUMTX *m, NUVEC *s);
void AnimationDiagnosticNoOp(void);
NUVEC NuMtxGetScale(NUMTX *m);
void NuVecMtxTransform(NUVEC *out, NUVEC *v, NUMTX *m);
void NuMtxSetRotateXYZUnk(numtx_s *m, struct CutAngVec3 *angles);
void NuMtxPreScale(numtx_s *m, nuvec_s *s);
extern u32 NuQFntMode;
// GLOBAL: LEGOBATMAN 0x029f3f30
extern VUFNT *system_qfont;
struct nunativetex_s;
i32 NuTexCreateNative(nunativetex_s *tex);

extern u8 *g_unk029ee864;
extern i32 g_unk029f189c;
extern i32 g_unk029f45f4;
struct NUMTL_PS;
#include "nudisplaylist_unk.h"
// GLOBAL: LEGOBATMAN 0x029f4018
extern UnkAnimSceneList PCDisplaySceneList;
void NuMtlCreatePS(NUMTL_PS *mtl, i32 is_3d);
struct MtlColourView;
struct MtlShaderDescBlob;
void NuMtlSetShaderDesc(MtlColourView *mtl, MtlShaderDescBlob *src);

void NuVpGetPosition2(f32 *x, f32 *y);

// GLOBAL: LEGOBATMAN 0x029e3ae0
extern NUVPCURRENT vpCurrent_29e3ae0;
extern i32 PS2_REZ_W;
extern i32 PS2_REZ_H;
extern i32 PS2_VREZ_W;
extern i32 PS2_VREZ_H;

#include "../numath/nuinline_fn_unk.h"

// The original calls this header static at every site in this TU.
static __declspec(noinline) void NuPrim2DAddCLR(u32 c);

struct PrimMtl;
void FUN_006ef3d0(i32 mode);
void FUN_006f5cc0(u32 primitive_type, u32 vertex_format, PrimMtl *material,
                  struct DLMtx *world_matrix);
void FUN_006f5b20(u32 primitive_type, u32 vertex_format, PrimMtl *material);

void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);
void NuPrimFlushCount(void);
void NuPrimFlushCount2(void);

// from saga-pc nu2api/nu3d_includes.cpp (NuQFntPrintCharW)

// GLOBAL: LEGOBATMAN 0x009a6ea8
extern i32 g_unk009a6ea8;
// GLOBAL: LEGOBATMAN 0x02a11868
extern NUMTX g_unk02a11868;
// GLOBAL: LEGOBATMAN 0x02a118a8
extern NUMTX g_unk02a118a8;
// GLOBAL: LEGOBATMAN 0x009a6f10
extern NUMTX g_unk009a6f10;

extern "C" f32 NuVecNorm(NUVEC *out, NUVEC *input);

void NuMtxGetTranslation(NUMTX *matrix, NUVEC *translation);

NUMTX *NuCameraGetMtx(void);

extern "C" void NuVecCross(nuvec_s *out, const nuvec_s *left,
                           const nuvec_s *right);

#include "nucamera.h"

void RenderPostViewportReset(void);

struct SCREENGRAB_TILE_PARAMS {
  i8 channels[4];
  u16 width; // 0x4
};

// The BMP headers, as in wingdi.h.
#pragma pack(push, 2)
struct ScreenGrabBmpFileHeader {
  u16 bfType;
  u32 bfSize;
  u16 bfReserved1;
  u16 bfReserved2;
  u32 bfOffBits;
};
#pragma pack(pop)

struct ScreenGrabBmpInfoHeader {
  u32 biSize;
  i32 biWidth;
  i32 biHeight;
  u16 biPlanes;
  u16 biBitCount;
  u32 biCompression;
  u32 biSizeImage;
  i32 biXPelsPerMeter;
  i32 biYPelsPerMeter;
  u32 biClrUsed;
  u32 biClrImportant;
};

// GLOBAL: LEGOBATMAN 0x009a6eb0
extern "C" i32 dump_state;
// GLOBAL: LEGOBATMAN 0x029f3f9c
extern i32 NuRndrDoingScreenGrab;

float NuFmod(float a, float b);
__int64 NuFileSize(char *filepath);
int NuFileWrite(int file, void *data, int size);
__int64 NuFileSeek(int file, __int64 offset, int whence);
void Unk_006ed650(SCREENGRAB_TILE_PARAMS *params, i32 tiles, f32 b, f32 a,
                  f32 c);
void Unk_006ed660(SCREENGRAB_TILE_PARAMS *params);
void Unk_ClearOut_006ed670(i32 *out);
void Unk_006ed680(i32 *out);
void NuVpSetRegions(f32 source_x, f32 source_y, f32 source_right,
                    f32 source_bottom, f32 dest_x, f32 dest_y, f32 dest_right,
                    f32 dest_bottom);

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
// GLOBAL: LEGOBATMAN 0x009a6eb4
extern i32 OctreeDrawBounds;
i32 FUN_00715be0(NUVEC *, NUVEC *, NUMTX *, f32, i32, f32 *);

void NuRndrBoundingBox(NUVEC *, NUVEC *, NUMTX *, u32);

#include "../numath/nutrig_unk.h"

struct Unk0072fd50Octree {
  NUVISIOCTREENODE *root;
};
struct Unk0072fd50Result {
  i32 instance_count;        // 0x00
  Unk0072fd50Octree *octree; // 0x04
  char pad8[0x20 - 8];
  u8 *clip_results; // 0x20
  u32 pad24;
  u32 flags; // 0x28
};
// GLOBAL: LEGOBATMAN 0x029f3fa8
extern i32 do_octree;

// GLOBAL: LEGOBATMAN 0x009a6ecc
extern f32 g_unk009a6ecc;
// GLOBAL: LEGOBATMAN 0x009a7090
extern NUMTX g_unk009a7090;

struct Unk0072fd90Cam {
  NUMTX mtx;
  f32 f40;
  f32 f44;
  f32 f48;
  f32 f4c;
  f32 f50;
  f32 f54;
  f32 f58;
  char pad5c[4];
  NUVEC scale;
};

// GLOBAL: LEGOBATMAN 0x02a11910
extern f32 g_unk02a11910[16];

struct Unk0072ffc0Occlusion {
  u8 initialized;
  u8 enabled;
  char pad2[0x152];
  struct Set {
    char pad0[0x14];
    u8 queries_prepared;
  } *current_set;
};

void Unk_006edfe0(void);
void NuVpUpdate(void);
void FUN_006922f0(NUMTX *m, NUMTX *m0);
void NuMtxInv(NUMTX *m, NUMTX *m0);
void NuMtxMul(NUMTX *m, NUMTX *m0, NUMTX *m1);
void NuMtxSetPerspectiveUnk(f32 *m, f32 fov, f32 aspect, f32 n, f32 f);
void NuMtxSetOrthoUnk(f32 *m, f32 a, f32 b, f32 n, f32 f);
NUMTX *NuMtxMulH(NUMTX *dst, const NUMTX *a, const NUMTX *b);
void FUN_00715310();
int Unk_ReturnZero_006edfd0(void);
i32 NuRndrSetSpecularLightPS(const NUVEC *direction, const NUVEC4 *intensity);
void FUN_006eb340(void);
// GLOBAL: LEGOBATMAN 0x009a6f90
extern NUMTX g_unk009a6f90;
// GLOBAL: LEGOBATMAN 0x009a7010
extern numtx_s vpc_sci_mtx;
// GLOBAL: LEGOBATMAN 0x009a7050
extern numtx_s vpc_vport_mtx;
// GLOBAL: LEGOBATMAN 0x009a70d0
extern NUMTX g_unk009a70d0;
// GLOBAL: LEGOBATMAN 0x009a7110
extern NUMTX g_unk009a7110;
// GLOBAL: LEGOBATMAN 0x009a7150
extern NUMTX g_unk009a7150;
// GLOBAL: LEGOBATMAN 0x029f19d8
extern NUMTX NuCameraScalingTemplate;
// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct nucamerareflect_s { // size 0x84
  u32 unknown_00;                  // 0x00
  NUMTX mtx;                       // 0x04
  u32 unknown_44[16];              // 0x44
} NUCAMERAREFLECT;
// GLOBAL: LEGOBATMAN 0x029f3390
extern nucamerareflect_s global_reflect;
// GLOBAL: LEGOBATMAN 0x029f3fb0
extern i32 g_unk029f3fb0;
// GLOBAL: LEGOBATMAN 0x029f3fbc
extern i32 g_unk029f3fbc;
// GLOBAL: LEGOBATMAN 0x029f3fc0
extern i32 g_unk029f3fc0;
// GLOBAL: LEGOBATMAN 0x029e640c
extern f32 zx;
// GLOBAL: LEGOBATMAN 0x029e3c6c
extern f32 g_unk029e3c6c;
// GLOBAL: LEGOBATMAN 0x029edc9c
extern f32 g_unk029edc9c;
// GLOBAL: LEGOBATMAN 0x009a1e48
extern i32 g_unk009a1e48;
// GLOBAL: LEGOBATMAN 0x009a1e4c
extern i32 g_unk009a1e4c;
// GLOBAL: LEGOBATMAN 0x029f1be8
extern i32 g_unk029f1be8;
// GLOBAL: LEGOBATMAN 0x029f1bfc
extern i32 g_unk029f1bfc;
struct OcclusionManager;
// GLOBAL: LEGOBATMAN 0x009a7330
extern OcclusionManager g_OcclusionManager;

f32 NuVecDot(NUVEC *a, NUVEC *b);

struct TbView;
extern i32 g_nuTimeBarEnabled;

struct TbView {
  i32 uses_buffer;
  i32 slot_count;
  i32 *a[8];
  i32 visible;
};

// GLOBAL: LEGOBATMAN 0x009a71a8
extern i32 g_timeBarEngineColours[10];
// GLOBAL: LEGOBATMAN 0x009a71d0
extern i32 g_timeBarDefaultColours[16];

static i32 CreateTimeBar(VARIPTR *buffer, VARIPTR unused, i32 *colours,
                         i32 slot_count);

// GLOBAL: LEGOBATMAN 0x029f3ee8
extern i32 MaxAnimJoints;
// GLOBAL: LEGOBATMAN 0x029f3ef8
extern ANI3_BUFFER *globalbuffer;
// GLOBAL: LEGOBATMAN 0x029f3efc
extern void (*JointProcAnimFn)(Unk0072e970Buf *, Unk0072e970Obj *, void *,
                               void *);
// GLOBAL: LEGOBATMAN 0x029f3f04
extern int special_debug;

// GLOBAL: LEGOBATMAN 0x00897c0c
extern const u8 CurveGroupMasks[4] = {2, 1, 8};
// GLOBAL: LEGOBATMAN 0x029f3ee8
i32 MaxAnimJoints = 0;
// GLOBAL: LEGOBATMAN 0x029f3eec
Unk029f3eecHook g_unk029f3eec = {0};
// GLOBAL: LEGOBATMAN 0x029f3ef8
ANI3_BUFFER *globalbuffer = 0;
// GLOBAL: LEGOBATMAN 0x029f3efc
void (*JointProcAnimFn)(Unk0072e970Buf *, Unk0072e970Obj *, void *, void *) = 0;
// GLOBAL: LEGOBATMAN 0x029f3f00
int NumQuatPushes = 0;
// GLOBAL: LEGOBATMAN 0x029f3f04
int special_debug = 0;
