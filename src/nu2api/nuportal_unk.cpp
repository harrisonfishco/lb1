// nu2api/nuportal_unk.cpp: placed by tools/new.py; file name unproven.

#include "nucore/common.h"
#include <stddef.h>

#include "numath/numtx_api.h"
#include "numath/nuvec.h"

#include "nu2api_types.h"
#include "nu3d/nu3d_types.h"
#include "nucore/numem.h"
#include "nucore/nustring.h"
#include "numath/nufloat.h"
#include "numath/nuplane.h"
#include "numath/nutrig_unk.h"

enum { NUPORTAL_FLAG_ACTIVE = 1 };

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

#include "numath/numtx.h"

#include "numath/nuvec4.h"

#include "nu3d/nucamera.h"

// TCS layout, from saga-pc nu2api/nu3d_includes.cpp
typedef struct visibility_extent_scratch_s { // size 0x10
  NUVEC xyz;                                 // 0x0
  f32 w;                                     // 0xc
} VISIBILITY_EXTENT_SCRATCH;

// GLOBAL: LEGOBATMAN 0x029f1a20
extern NUMTX VisibilityAlternateAbsoluteMatrix;

// GLOBAL: LEGOBATMAN 0x029edbf0
extern NUMTX VisibilityAlternateWorldMatrix;

// GLOBAL: LEGOBATMAN 0x029f2da0
extern NUMTX VisibilityPrimaryAbsoluteMatrix;

// FUNCTION: LEGOBATMAN 0x006fd880
static void VisibilityTransformFour(NUVEC4 *out, NUVEC *point, NUMTX *matrix) {
  out->x = matrix->m10 * point->y + point->x * matrix->m00 +
           matrix->m20 * point->z + matrix->m30;
  out->y = matrix->m01 * point->x + matrix->m11 * point->y +
           matrix->m21 * point->z + matrix->m31;
  out->z = matrix->m02 * point->x + matrix->m12 * point->y +
           matrix->m22 * point->z + matrix->m32;
  out->w = matrix->m03 * point->x + matrix->m13 * point->y +
           matrix->m23 * point->z + matrix->m33;
}

// FUNCTION: LEGOBATMAN 0x006fd8f0
static void Unk_006fd8f0(NUVEC *output, const NUVEC *input,
                         const NUMTX *matrix) {
  f32 x =
      input->x * matrix->m00 + input->y * matrix->m10 + input->z * matrix->m20;
  f32 y =
      input->x * matrix->m01 + input->y * matrix->m11 + input->z * matrix->m21;
  f32 z =
      input->x * matrix->m02 + input->y * matrix->m12 + input->z * matrix->m22;
  output->z = z;
  output->x = x;
  output->y = y;
}

// Keeps Unk_006fd8f0 alive and static until its caller is in this file.
void Unk_InlineUser_006fd8f0(NUVEC *output, const NUVEC *input,
                             const NUMTX *matrix) {
  Unk_006fd8f0(output, input, matrix);
  Unk_006fd8f0(output + 1, input + 1, matrix + 1);
}

// FUNCTION: LEGOBATMAN 0x006fd950
static void Unk_006fd950(NUMTX *out, NUMTX *left, NUMTX *right, i32 count) {
  NuMtxMulArrayVU0(out, left, right, count);
}

// Keeps Unk_006fd950 alive and static until its caller is in this file.
void Unk_InlineUser_006fd950(NUMTX *out, NUMTX *left, NUMTX *right, i32 count) {
  Unk_006fd950(out, left, right, count);
  Unk_006fd950(out + 1, left + 1, right + 1, count);
}

// GLOBAL: LEGOBATMAN 0x029ee7b0
extern NUMTX VisibilityPrimaryWorldMatrix;

// GLOBAL: LEGOBATMAN 0x029f2b20
NUPLANE VisibilityDepthPlane;

// GLOBAL: LEGOBATMAN 0x029ee840
NUPLANE VisibilityAbsoluteDepthPlane;

#include "nucore/nuapi_unk.h"

typedef struct NUTIMEBAR { // partial layout
  i32 *buffers[4];         // 0x00
  NUTIME *times;           // 0x10
  u8 unknown_14[0xc];      // 0x14
  i32 *current;            // 0x20: which buffer each slot writes to
  i32 *values;             // 0x24
} NUTIMEBAR;

// GLOBAL: LEGOBATMAN 0x029f3fcc
extern i32 g_nuTimeBarEnabled;

void NuTimeGet(NUTIME *t);

struct TimeBarSet {
  i32 pad0;
  i32 slot_count;
  i32 *accumulators[2];
  char pad1[0x10];
  i32 *toggle_flags;
};

struct TbView {
  i32 uses_buffer;
  i32 slot_count;
  i32 *a[8];
  i32 visible;
};

extern "C" void *NuMemAllocFn(int size, const char *file, int line);
extern "C" void NuMemFreeFn(void *addr, const char *file, int line);
void AnimationDiagnosticNoOp(void);
// GLOBAL: LEGOBATMAN 0x029f1a60
static TbView *g_timeBarTable[16] = {0};
extern i32 g_timeBarEngineColours[];
extern i32 g_timeBarDefaultColours[];

#define TB_ALIGN(x) (((x) + 3) & ~3)
#define TB_FILE SOURCE_DIR "\\nu2api\\nu3d\\nutimebar_gen.cpp"

// FUNCTION: LEGOBATMAN 0x007173c0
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
  AnimationDiagnosticNoOp();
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

// FUNCTION: LEGOBATMAN 0x00717660
i32 NuTimeBarCreateSetEx(VARIPTR *buffer, VARIPTR unused, i32 *colours) {
  return CreateTimeBar(buffer, unused, colours, 16);
}

// name is a pairing hint (saga-pc-guess): verify
// FUNCTION: LEGOBATMAN 0x00717680
void NuTimeBarCreateSetEx2(VARIPTR *buffer, VARIPTR unused, i32 visible) {
  i32 set = CreateTimeBar(buffer, unused, NULL, 16);
  g_timeBarTable[set + 1]->visible = visible;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007176b0
i32 NuTimeBarCreateSet(i32 *colours) {
  VARIPTR buffer;
  buffer.addr = 0;
  return CreateTimeBar(NULL, buffer, colours, 16);
}

// FUNCTION: LEGOBATMAN 0x007176d0
void NuTimeBarDestroySet(i32 set) {
  TbView *timebar = g_timeBarTable[set + 1];
  if (timebar->uses_buffer != 0) {
    NuMemFreeFn(timebar->a[0], TB_FILE, 0x167);
    NuMemFreeFn(timebar->a[1], TB_FILE, 0x168);
    NuMemFreeFn(timebar->a[2], TB_FILE, 0x169);
    NuMemFreeFn(timebar->a[3], TB_FILE, 0x16a);
    NuMemFreeFn(timebar->a[4], TB_FILE, 0x16b);
    NuMemFreeFn(timebar->a[5], TB_FILE, 0x16c);
    NuMemFreeFn(timebar->a[6], TB_FILE, 0x16d);
    NuMemFreeFn(timebar->a[7], TB_FILE, 0x16e);
    NuMemFreeFn(timebar, TB_FILE, 0x170);
  }
  g_timeBarTable[set + 1] = NULL;
}

// FUNCTION: LEGOBATMAN 0x007177b0
void NuTimeBarSlotReset(i32 set, i32 slot) {
  TimeBarSet *timebar;
  if (g_nuTimeBarEnabled == 0) {
    return;
  }

  if (set == -1 && slot == 0) {
    i32 index;
    timebar = (TimeBarSet *)g_timeBarTable[0];
    for (index = 0; index < timebar->slot_count; ++index) {
      timebar->toggle_flags[index] ^= 1;
      timebar->accumulators[timebar->toggle_flags[index] == 0][index] = 0;
    }
    return;
  }

  timebar = (TimeBarSet *)g_timeBarTable[set + 1];
  timebar->toggle_flags[slot] ^= 1;
  timebar->accumulators[timebar->toggle_flags[slot] == 0][slot] = 0;
}

// FUNCTION: LEGOBATMAN 0x00717840
void NuTimeBarSlotBegin(i32 bar, i32 slot, i32 value) {
  NUTIMEBAR *b;
  if (g_nuTimeBarEnabled != 0) {
    b = (NUTIMEBAR *)g_timeBarTable[bar + 1];
    NuTimeGet(&b->times[slot]);
    b->values[slot] = value;
  }
}

void NuTimeSub(NUTIME *t, NUTIME *a, NUTIME *b);
f32 NuTimeMicroSeconds(NUTIME *t);

// FUNCTION: LEGOBATMAN 0x00717880
i32 NuTimeBarSlotEnd(i32 bar, i32 slot) {
  NUTIMEBAR *b;
  NUTIME now;
  NUTIME diff;
  if (g_nuTimeBarEnabled == 0) {
    return 0;
  }
  b = (NUTIMEBAR *)g_timeBarTable[bar + 1];
  NuTimeGet(&now);
  NuTimeSub(&diff, &now, &b->times[slot]);
  f32 us = NuTimeMicroSeconds(&diff);
  b->buffers[3 - b->current[slot]][slot] += (u32)us;
  return b->buffers[3 - b->current[slot]][slot];
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00717930
void NuTimeBarSlotSet(i32 bar, i32 slot, i32 value) {
  NUTIMEBAR *b;
  if (g_nuTimeBarEnabled != 0) {
    b = (NUTIMEBAR *)g_timeBarTable[bar + 1];
    b->buffers[3 - b->current[slot]][slot] = value;
  }
}

// FUNCTION: LEGOBATMAN 0x00717960
void _NuTimeBarSlotSetName(i32 bar, i32 slot, i32 value) {
  NUTIMEBAR *b;
  if (g_nuTimeBarEnabled != 0) {
    b = (NUTIMEBAR *)g_timeBarTable[bar + 1];
    b->values[slot] = value;
  }
}

// FUNCTION: LEGOBATMAN 0x00717990
void NuTimeBarSlotSetEx(i32 bar, i32 slot, i32 a, i32 value) {
  NUTIMEBAR *b;
  if (g_nuTimeBarEnabled != 0) {
    b = (NUTIMEBAR *)g_timeBarTable[bar + 1];
    b->buffers[3 - b->current[slot]][slot] = a;
    b->values[slot] = value;
  }
}

// FUNCTION: LEGOBATMAN 0x007179d0
static f32 TimeUnitsToValue(u32 ticks, i32 mode, i32 flag) {
  if (flag == -1) {
    if (mode == 8) {
      return (f32)((f32)ticks / 1000.0);
    }
    if (mode == 9) {
      return (f32)((f32)ticks / 1000000.0);
    }
  }
  return (f32)((f32)ticks * 60.0 / 1000000.0);
}

// FUNCTION: LEGOBATMAN 0x00717a50
i32 Unk_00717a50(i32 set, i32 slot) {
  NUTIMEBAR *b;
#ifndef LB1_GOG // GOG's does not look
  if (g_nuTimeBarEnabled == 0) {
    return 0;
  }
#endif
  b = (NUTIMEBAR *)g_timeBarTable[set + 1];
  return (
      i32)(TimeUnitsToValue(b->buffers[2 + b->current[slot]][slot], slot, set) *
           262.5);
}

// FUNCTION: LEGOBATMAN 0x00717a90
i32 FUN_00717a90(i32 bar, i32 slot) {
  NUTIMEBAR *b;
#ifndef LB1_GOG // GOG's does not look
  if (g_nuTimeBarEnabled == 0)
    return 0;
#endif
  b = (NUTIMEBAR *)g_timeBarTable[bar + 1];
  return b->buffers[b->current[slot] + 2][slot];
}

// GLOBAL: LEGOBATMAN 0x029f3fd8
extern i32 g_unk029f3fd8;

// FUNCTION: LEGOBATMAN 0x00717ac0
void Unk_00717ac0(void) { g_unk029f3fd8 = 1; }

// FUNCTION: LEGOBATMAN 0x00717ad0
void Unk_00717ad0(void) {}

// FUNCTION: LEGOBATMAN 0x00717ae0
extern "C" void NuTimeBarSetRender() {}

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

// GLOBAL: LEGOBATMAN 0x009a6ed0
extern NUMTX vmtx;
// GLOBAL: LEGOBATMAN 0x029edb70
extern NUMTX VisibilityPrimaryPlaneMatrix;
// GLOBAL: LEGOBATMAN 0x029edc30
extern NUMTX VisibilityAlternatePlaneMatrix;

// FUNCTION: LEGOBATMAN 0x006fd3a0
static __declspec(noinline) void VisibilityAbsoluteFour(NUVEC4 *destination,
                                                        NUVEC4 *source) {
  NU_FABS_STORE(destination->x, source->x);
  NU_FABS_STORE(destination->y, source->y);
  NU_FABS_STORE(destination->z, source->z);
  NU_FABS_STORE(destination->w, source->w);
}

extern i32 TreeInitialised;
extern f32 zx;
extern f32 zy;
extern f32 g_unk029e3c6c;
// GLOBAL: LEGOBATMAN 0x029edc9c
extern f32 g_unk029edc9c;
void NuMtxSetZero(numtx_s *m);

// FUNCTION: LEGOBATMAN 0x00717af0
void Unk_00717af0(void) {}

// GLOBAL: LEGOBATMAN 0x029f3fd0
extern i32 g_unk029f3fd0;

// FUNCTION: LEGOBATMAN 0x00717b00
void Unk_00717b00(i32 value) { g_unk029f3fd0 = value; }

// GLOBAL: LEGOBATMAN 0x029f3fd4
extern i32 g_unk029f3fd4;

// FUNCTION: LEGOBATMAN 0x00717b10
void Unk_00717b10(i32 value) { g_unk029f3fd4 = value; }

// FUNCTION: LEGOBATMAN 0x00717b20
void VisibilityTreeInitialise(void) {
  f32 near_distance = global_camera.near_clip;
  f32 near_squared;
  TreeInitialised = 1;
  near_squared = near_distance * near_distance;
  {
    f32 horizontal;
    f32 vertical;
    f32 squared;
    f32 inverse_horizontal;
    f32 inverse_vertical;
    horizontal = zx * near_distance;
    vertical = near_distance * zy;
    squared = horizontal * horizontal + near_squared;
    inverse_horizontal = 1.0f / NuFsqrt(squared);
    squared = vertical * vertical + near_squared;
    inverse_vertical = 1.0f / NuFsqrt(squared);
    NuMtxSetZero(&VisibilityPrimaryPlaneMatrix);
    VisibilityPrimaryPlaneMatrix.m00 = -near_distance * inverse_horizontal;
    VisibilityPrimaryPlaneMatrix.m20 = -horizontal * inverse_horizontal;
    VisibilityPrimaryPlaneMatrix.m01 = -VisibilityPrimaryPlaneMatrix.m00;
    VisibilityPrimaryPlaneMatrix.m21 = VisibilityPrimaryPlaneMatrix.m20;
    VisibilityPrimaryPlaneMatrix.m12 = near_distance * inverse_vertical;
    VisibilityPrimaryPlaneMatrix.m22 = -vertical * inverse_vertical;
    VisibilityPrimaryPlaneMatrix.m13 = -VisibilityPrimaryPlaneMatrix.m12;
    VisibilityPrimaryPlaneMatrix.m23 = VisibilityPrimaryPlaneMatrix.m22;
  }
  {
    f32 horizontal;
    f32 vertical;
    f32 squared;
    f32 inverse_horizontal;
    f32 inverse_vertical;
    horizontal = g_unk029e3c6c * near_distance;
    vertical = near_distance * g_unk029edc9c;
    squared = horizontal * horizontal + near_squared;
    inverse_horizontal = 1.0f / NuFsqrt(squared);
    squared = vertical * vertical + near_squared;
    inverse_vertical = 1.0f / NuFsqrt(squared);
    NuMtxSetZero(&VisibilityAlternatePlaneMatrix);
    VisibilityAlternatePlaneMatrix.m00 = -near_distance * inverse_horizontal;
    VisibilityAlternatePlaneMatrix.m20 = -horizontal * inverse_horizontal;
    VisibilityAlternatePlaneMatrix.m01 = -VisibilityAlternatePlaneMatrix.m00;
    VisibilityAlternatePlaneMatrix.m21 = VisibilityAlternatePlaneMatrix.m20;
    VisibilityAlternatePlaneMatrix.m12 = near_distance * inverse_vertical;
    VisibilityAlternatePlaneMatrix.m22 = -vertical * inverse_vertical;
    VisibilityAlternatePlaneMatrix.m13 = -VisibilityAlternatePlaneMatrix.m12;
    VisibilityAlternatePlaneMatrix.m23 = VisibilityAlternatePlaneMatrix.m22;
  }
}

// FUNCTION: LEGOBATMAN 0x00717d10
void NuSortByCameraDistance(i32 *index, NUVEC *position, f32 *distances) {
  NUVEC delta;
  f32 distance;
  if (distances[*index] != 0.0f) {
    NuVecSub(&delta, position, (NUVEC *)&global_camera.mtx.m30);
    distance = NuVecMagSqr(&delta);
    while (distances[*index] > distance) {
      ++*index;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00717d80
void VisibilityTreePrepare(void) {
  f32 distance;
  NuMtxMulH(&VisibilityPrimaryWorldMatrix, &vmtx,
            &VisibilityPrimaryPlaneMatrix);
  NuMtxMulH(&VisibilityAlternateWorldMatrix, &vmtx,
            &VisibilityAlternatePlaneMatrix);
  *(NUVEC *)&VisibilityDepthPlane = *(NUVEC *)&global_camera.mtx.m20;
  distance = global_camera.mtx.m30 * global_camera.mtx.m20 +
             global_camera.mtx.m21 * global_camera.mtx.m31 +
             global_camera.mtx.m22 * global_camera.mtx.m32;
  VisibilityDepthPlane.d = -distance;
  NU_FABS_STORE(VisibilityAbsoluteDepthPlane.a, VisibilityDepthPlane.a);
  NU_FABS_STORE(VisibilityAbsoluteDepthPlane.b, VisibilityDepthPlane.b);
  NU_FABS_STORE(VisibilityAbsoluteDepthPlane.c, VisibilityDepthPlane.c);
  VisibilityAbsoluteDepthPlane.d = 0.0f;
  NU_FABS_STORE(VisibilityPrimaryAbsoluteMatrix.m00,
                VisibilityPrimaryWorldMatrix.m00);
  NU_FABS_STORE(VisibilityPrimaryAbsoluteMatrix.m01,
                VisibilityPrimaryWorldMatrix.m01);
  NU_FABS_STORE(VisibilityPrimaryAbsoluteMatrix.m02,
                VisibilityPrimaryWorldMatrix.m02);
  NU_FABS_STORE(VisibilityPrimaryAbsoluteMatrix.m03,
                VisibilityPrimaryWorldMatrix.m03);
  VisibilityAbsoluteFour((NUVEC4 *)&VisibilityPrimaryAbsoluteMatrix.m10,
                         (NUVEC4 *)&VisibilityPrimaryWorldMatrix.m10);
  VisibilityAbsoluteFour((NUVEC4 *)&VisibilityPrimaryAbsoluteMatrix.m20,
                         (NUVEC4 *)&VisibilityPrimaryWorldMatrix.m20);
  VisibilityPrimaryAbsoluteMatrix.m30 = 0.0f;
  VisibilityPrimaryAbsoluteMatrix.m31 = 0.0f;
  VisibilityPrimaryAbsoluteMatrix.m32 = 0.0f;
  VisibilityPrimaryAbsoluteMatrix.m33 = 0.0f;
  NU_FABS_STORE(VisibilityAlternateAbsoluteMatrix.m00,
                VisibilityAlternateWorldMatrix.m00);
  NU_FABS_STORE(VisibilityAlternateAbsoluteMatrix.m01,
                VisibilityAlternateWorldMatrix.m01);
  NU_FABS_STORE(VisibilityAlternateAbsoluteMatrix.m02,
                VisibilityAlternateWorldMatrix.m02);
  NU_FABS_STORE(VisibilityAlternateAbsoluteMatrix.m03,
                VisibilityAlternateWorldMatrix.m03);
  VisibilityAbsoluteFour((NUVEC4 *)&VisibilityAlternateAbsoluteMatrix.m10,
                         (NUVEC4 *)&VisibilityAlternateWorldMatrix.m10);
  VisibilityAbsoluteFour((NUVEC4 *)&VisibilityAlternateAbsoluteMatrix.m20,
                         (NUVEC4 *)&VisibilityAlternateWorldMatrix.m20);
  VisibilityAlternateAbsoluteMatrix.m30 = 0.0f;
  VisibilityAlternateAbsoluteMatrix.m31 = 0.0f;
  VisibilityAlternateAbsoluteMatrix.m32 = 0.0f;
  VisibilityAlternateAbsoluteMatrix.m33 = 0.0f;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00717f90
i32 VisibilityTreeClipNode(NUVEC *center, NUVEC *extent, f32 far_distance,
                           i32 instance) {
  __declspec(align(16)) NUVEC4 projected;
  VISIBILITY_EXTENT_SCRATCH projected_extent;
  f32 radius;
  f32 distance;
  f32 far_side;
  f32 near_side;
  radius = extent->y * VisibilityAbsoluteDepthPlane.b +
           extent->x * VisibilityAbsoluteDepthPlane.a +
           extent->z * VisibilityAbsoluteDepthPlane.c;
  distance = center->y * VisibilityDepthPlane.b +
             center->x * VisibilityDepthPlane.a +
             center->z * VisibilityDepthPlane.c;
  distance += VisibilityDepthPlane.d;
  far_side = distance - far_distance;
  near_side = distance - global_camera.near_clip;
  if (far_side > radius || near_side < -radius) {
    return 0;
  }
  VisibilityTransformFour(&projected, center, &VisibilityPrimaryWorldMatrix);
  NuVecMtxTransform(&projected_extent.xyz, extent,
                    &VisibilityPrimaryAbsoluteMatrix);
  if (projected.x > projected_extent.xyz.x ||
      projected.y > projected_extent.xyz.y ||
      projected.z > projected_extent.xyz.z ||
      projected.w > projected_extent.w) {
    return 0;
  }
  if (projected.x > -projected_extent.xyz.x ||
      projected.y > -projected_extent.xyz.y ||
      projected.z > -projected_extent.xyz.z ||
      projected.w > -projected_extent.w) {
    if (instance == 0) {
      return 2;
    }
    VisibilityTransformFour(&projected, center,
                            &VisibilityAlternateWorldMatrix);
    NuVecMtxTransform(&projected_extent.xyz, extent,
                      &VisibilityAlternateAbsoluteMatrix);
    if (projected.x > projected_extent.xyz.x ||
        projected.y > projected_extent.xyz.y ||
        projected.z > projected_extent.xyz.z ||
        projected.w > projected_extent.w) {
      return 0;
    }
    if (projected.x > -projected_extent.xyz.x ||
        projected.y > -projected_extent.xyz.y ||
        projected.z > -projected_extent.xyz.z ||
        projected.w > -projected_extent.w) {
      return 2;
    }
    return 1;
  }
  if (instance != 0) {
    return 1;
  }
  if (far_side > -radius) {
    return 2;
  }
  if (near_side < radius) {
    return 2;
  }
  return 1;
}

// GLOBAL: LEGOBATMAN 0x029e3c60
extern "C" VARIPTR fstack;

// GLOBAL: LEGOBATMAN 0x029ee880
extern "C" u8 fstackmem[0x3000];

// GLOBAL: LEGOBATMAN 0x029edc74
extern "C" VARIPTR fstack_top;

// GLOBAL: LEGOBATMAN 0x029e651c
extern "C" VARIPTR fstack_limit;

struct VISIBILITY_TREE_NODE {
  u16 bounds_index;
  u16 subtree_instance_count;
  u16 child_count;
  u16 child_first;
  u16 instance_count;
  u16 instance_first;
};
struct VISIBILITY_TREE_BOUNDS {
  NUVEC center;
  f32 pad0c;
  NUVEC extent;
  f32 pad1c;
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
struct VisiClip {
  u8 pad0[0x20];
  u8 *clip_results;
};
extern VisiClip *myvisi;

// FUNCTION: LEGOBATMAN 0x00718250
static void VisibilityTreeWalk(i32 root_index, VISIBILITY_INSTANCE_TREE *tree) {
  VISIBILITY_TREE_NODE *work[100];
  VISIBILITY_TREE_NODE **cursor = work + 1;
  f32 far_distance;
  work[0] = &tree->nodes[tree->root_indices[root_index]];
  far_distance = tree->root_far_distance[root_index];
  if (far_distance == 0.0f) {
    far_distance = global_camera.far_clip;
  }
  do {
    VISIBILITY_TREE_NODE *node = *--cursor;
    VISIBILITY_TREE_BOUNDS *bounds = &tree->node_bounds[node->bounds_index];
    i32 clip = VisibilityTreeClipNode(&bounds->center, &bounds->extent,
                                      far_distance, 0);
    if (clip == 0) {
      continue;
    }
    if (clip == 1) {
      u16 *id = tree->instance_ids + node->instance_first;
      u16 *end = id + node->subtree_instance_count;
      while (id != end) {
        u16 index = *id++;
        myvisi->clip_results[index >> 2] |= (u8)(1 << ((index & 3) * 2));
      }
    } else {
      VISIBILITY_TREE_NODE *child;
      VISIBILITY_TREE_NODE *child_end;
      u16 *id;
      u16 *end;
      VISIBILITY_TREE_BOUNDS *instance_bounds;
      if (node->child_count > 0) {
        child = tree->nodes + node->child_first;
        child_end = child + node->child_count;
        while (child != child_end) {
          *cursor++ = child++;
        }
      }
      if (node->instance_count > 0) {
        id = tree->instance_ids + node->instance_first;
        end = id + node->instance_count;
        instance_bounds = tree->instance_bounds + node->instance_first;
        while (id != end) {
          u16 index = *id++;
          i32 instance_clip =
              VisibilityTreeClipNode(&instance_bounds->center,
                                     &instance_bounds->extent, far_distance, 1);
          myvisi->clip_results[index >> 2] |=
              (u8)(instance_clip << ((index & 3) * 2));
          ++instance_bounds;
        }
      }
    }
  } while (cursor != work);
}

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
extern i32 do_InstTree;
extern i32 TreeInitialised;
void VisibilityTreeInitialise(void);

// FUNCTION: LEGOBATMAN 0x007183e0
void NuVisiInstTree(Unk7183e0Result *result, void *scene) {
  i32 enabled = result->instance_tree != 0 && do_InstTree != 0;
  i32 root;
  VISIBILITY_INSTANCE_TREE *tree;
  result->bits.instance_tree_bit = enabled;
  if ((result->flags & 0x10u) == 0) {
    return;
  }
  myvisi = (VisiClip *)result;
  if (TreeInitialised == 0) {
    VisibilityTreeInitialise();
  }
  VisibilityTreePrepare();
  tree = result->instance_tree;
  for (root = tree->root_count - 1; root >= 0; --root) {
    VisibilityTreeWalk(root, result->instance_tree);
  }
}

// GLOBAL: LEGOBATMAN 0x009a7214
extern i32 g_unk009a7214;

// FUNCTION: LEGOBATMAN 0x00718450
i32 Unk_00718450(i32 enabled) {
  i32 previous = g_unk009a7214;
  g_unk009a7214 = enabled;
  return previous;
}

// from saga nu2api/nu3d/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00718460
void NuPortalInit(void) {
  fstack.void_ptr = fstackmem;
  fstack_top.addr = (((size_t)fstackmem) + 15) & ~(size_t)15;
  fstack_limit.void_ptr = fstackmem + 0x3000;
}

#include "nu3d/nugscn_unk.h"

// The portal fields of NUGSCN (0x6c), the nugscn_s::portal_info of saga-pc.
struct NUPORTALINFO {
  i32 max_portals;
  NUPORTAL *portals;
  i32 num_rooms;
  struct NUGSCNROOM_s *rooms;
};

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00718490
void NuPortalSetActive(NUGSCN *scene, i32 portal_id, i32 active) {
  NUPORTALINFO *info = (NUPORTALINFO *)&scene->max_portals;
  u32 index;
  for (index = 0; index < (u32)info->max_portals; ++index) {
    if (info->portals[index].id == portal_id) {
      if (active != 0) {
        info->portals[index].flags |= NUPORTAL_FLAG_ACTIVE;
      } else {
        info->portals[index].flags &= 0;
      }
    }
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007184f0
void NuPortalSetActiveDirect(NUPORTAL *portal, i32 active) {
  if (portal != NULL) {
    if (active != 0) {
      portal->flags |= NUPORTAL_FLAG_ACTIVE;
    } else {
      portal->flags = 0;
    }
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00718510
void NuPortalResetActive(NUGSCN *scene) {
  NUPORTALINFO *info = (NUPORTALINFO *)&scene->max_portals;
  u32 index;
  for (index = 0; index < (u32)info->max_portals; ++index) {
    info->portals[index].flags |= 2;
    if (info->portals[index].flags != 0) {
      info->portals[index].flags |= NUPORTAL_FLAG_ACTIVE;
    } else {
      info->portals[index].flags = 0;
    }
  }
}

#include "numath/nuvec4.h"

#include "nu3d/nugscn_unk.h"

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00718560
void NuPortalMaxDepth(NUGSCN *scene, i32 depth) { scene->portal_depth = depth; }

// TCS layout, from saga-pc nu2api/nu3d/nuportal.h
typedef struct NUPORTALSPHERE { // size 0x10
  NUVEC center;                 // 0x0
  f32 radius;                   // 0xc
} NUPORTALSPHERE;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUPORTAL_FRUSTUM { // size 0xa0
  f32 transposed_planes[32];      // 0x00
  NUPLANE *planes;                // 0x80
  NUVEC minimum;                  // 0x84
  NUVEC maximum;                  // 0x90
  i16 plane_count;                // 0x9c
  i16 room_id;                    // 0x9e
} NUPORTAL_FRUSTUM;

NUPLANE NuPortalCameraPlane;

// GLOBAL: LEGOBATMAN 0x029e3c64
extern "C" i32 *NuPortalFrustumCount;
static NUPORTAL_FRUSTUM **NuPortalFrusta;
static void Hook_006fceb0(...) {}
void Unk_HookUser_006fceb0_nuportal(void *p) { Hook_006fceb0(p); }
// FUNCTION: LEGOBATMAN 0x00718570
static NUPORTAL_FRUSTUM *allocateFrustrum(i32 plane_count) {
  NUPORTAL_FRUSTUM *frustum = (NUPORTAL_FRUSTUM *)fstack_top.void_ptr;
  u32 limit = fstack_limit.addr;
  u32 top = ((fstack_top.addr + 15) & ~15U) + sizeof(*frustum);
  if (top >= limit) {
    Hook_006fceb0();
  }
  frustum->planes = (NUPLANE *)top;
  top += plane_count * sizeof(NUPLANE);
  fstack_top.addr = top;
  if (top >= limit) {
    Hook_006fceb0();
  }
  i32 *count = NuPortalFrustumCount;
  frustum->plane_count = plane_count;
  NuPortalFrusta[*count] = frustum;
  ++*count;
  if (*count >= 16) {
    Hook_006fceb0();
  }
  return frustum;
}

// FUNCTION: LEGOBATMAN 0x007185e0
NUPORTAL_FRUSTUM *copyFrustrum(NUPORTAL_FRUSTUM *source) {
  NUPORTAL_FRUSTUM *copy = allocateFrustrum(source->plane_count);
  i32 i;
  *copy = *source;
  for (i = 0; i < source->plane_count; ++i) {
    copy->planes[i] = source->planes[i];
  }
  return copy;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007186c0
u16 NuPortalGetRoomCount(NUGSCN *scene) {
  if (scene != NULL) {
    return scene->num_rooms;
  }
  return 0;
}

struct NUGSCNROOM_s {
  i16 *instance_indices; // 0x00
  NUPLANE *planes;       // 0x04
  i16 *portal_indices;   // 0x08
  i16 instance_count;    // 0x0c
  u8 plane_count;        // 0x0e
  u8 portal_count;       // 0x0f
  u8 flags;              // 0x10
  char pad11[3];
  u8 priority; // 0x14
  char pad15[3];
};
typedef NUGSCNROOM_s NUGSCNROOM;

// FUNCTION: LEGOBATMAN 0x00718650
static i16 PortalPointInRoom(NUGSCNROOM *room, NUVEC *position) {
  f32 distance = 0.0f;
  i16 plane_index;

  for (plane_index = 0; plane_index < room->plane_count; plane_index++) {
    NUPLANE *plane = &room->planes[plane_index];
    distance = plane->a * position->x + plane->b * position->y +
               plane->c * position->z + plane->d;
    if (distance > 0.0f) {
      break;
    }
  }
  if (distance <= 0.0f) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x007186e0
// from saga-pc nu2api/nu3d_includes.cpp
i16 NuPortalWhichRoom(NUGSCN *scene, NUVEC *position) {
  i16 candidates[2];
  i16 candidate_count = 0;
  i16 room_index;
  NUGSCNROOM *first;
  NUGSCNROOM *second;

  if (scene == NULL || position == NULL) {
    return -1;
  }

  NUPORTALINFO *info = (NUPORTALINFO *)&scene->max_portals;
  candidates[0] = 0;
  candidates[1] = 0;
  for (room_index = 0; room_index < info->num_rooms; room_index++) {
    if (!PortalPointInRoom(&info->rooms[room_index], position)) {
      continue;
    }
    first = &info->rooms[candidates[0]];
    second = &info->rooms[candidates[1]];
    if (candidate_count == 2) {
      if (first->priority == second->priority) {
        Hook_006fceb0();
      }
      if (first->priority < second->priority) {
        if ((first->flags & 1) == 0) {
          Hook_006fceb0();
        }
        candidates[0] = room_index;
      } else {
        if ((second->flags & 1) == 0) {
          Hook_006fceb0();
        }
        candidates[1] = room_index;
      }
    }
    candidates[candidate_count] = room_index;
    candidate_count++;
    if (candidate_count == 2 && (first->flags & 1) == 0 &&
        (second->flags & 1) == 0) {
      break;
    }
  }

  if (candidate_count == 1) {
    return candidates[0];
  }
  if (candidate_count == 0) {
    return -1;
  }

  {
    i16 first_portal;

    for (first_portal = 0;
         first_portal < info->rooms[candidates[0]].portal_count;
         first_portal++) {
      i16 portal_index =
          info->rooms[candidates[0]].portal_indices[first_portal];
      i16 second_portal;

      for (second_portal = 0;
           second_portal < info->rooms[candidates[1]].portal_count;
           second_portal++) {
        if (portal_index ==
            info->rooms[candidates[1]].portal_indices[second_portal]) {
          NUPLANE *plane = &info->portals[portal_index].plane;
          NUPORTAL *portal = &info->portals[portal_index];
          f32 side = plane->a * position->x + plane->b * position->y +
                     plane->c * position->z + plane->d;
          if (side < 0.0f) {
            return portal->front_room;
          }
          return portal->back_room;
        }
      }
    }
  }
  return -1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007188d0
i32 clipTestSphere(NUPORTALSPHERE *sphere, NUPORTAL_FRUSTUM *frustum) {
  i32 fully_inside = 0;
  i32 i;
  f32 camera_distance;
  for (i = 0; i < frustum->plane_count; ++i) {
    NUPLANE *plane = &frustum->planes[i];
    f32 distance = plane->a * sphere->center.x + plane->b * sphere->center.y +
                   plane->c * sphere->center.z + plane->d;
    if (distance < -sphere->radius) {
      return 0;
    }
    if (distance > sphere->radius) {
      ++fully_inside;
    }
  }
  camera_distance = NuPortalCameraPlane.a * sphere->center.x +
                    NuPortalCameraPlane.b * sphere->center.y +
                    NuPortalCameraPlane.c * sphere->center.z +
                    NuPortalCameraPlane.d;
  if (camera_distance < -sphere->radius) {
    return 0;
  }
  if (camera_distance > sphere->radius) {
    ++fully_inside;
  }
  return fully_inside == frustum->plane_count + 1 ? 1 : 2;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007189b0
i32 clipTestBox(NUVEC *minimum, NUVEC *maximum, NUPLANE *planes,
                i32 plane_count) {
  NUVEC corners[8];
  i32 inside_vertices = 0;
  i32 plane_index;
  i32 corner_index;

  corners[0].x = minimum->x;
  corners[0].y = minimum->y;
  corners[0].z = minimum->z;
  corners[1].x = maximum->x;
  corners[1].y = minimum->y;
  corners[1].z = minimum->z;
  corners[2].x = minimum->x;
  corners[2].y = maximum->y;
  corners[2].z = minimum->z;
  corners[3].x = maximum->x;
  corners[3].y = maximum->y;
  corners[3].z = minimum->z;
  corners[4].x = minimum->x;
  corners[4].y = minimum->y;
  corners[4].z = maximum->z;
  corners[5].x = maximum->x;
  corners[5].y = minimum->y;
  corners[5].z = maximum->z;
  corners[6].x = minimum->x;
  corners[6].y = maximum->y;
  corners[6].z = maximum->z;
  corners[7].x = maximum->x;
  corners[7].y = maximum->y;
  corners[7].z = maximum->z;

  for (plane_index = 0; plane_index < plane_count; plane_index++) {
    i32 outside = 0;
    for (corner_index = 0; corner_index < 8; corner_index++) {
      f32 distance = planes[plane_index].a * corners[corner_index].x +
                     planes[plane_index].b * corners[corner_index].y +
                     planes[plane_index].c * corners[corner_index].z +
                     planes[plane_index].d;
      if (distance < 0.0f) {
        outside++;
      } else {
        inside_vertices++;
      }
    }
    if (outside == 8) {
      return 0;
    }
  }
  return inside_vertices == plane_count * 8 ? 1 : 2;
}

// GLOBAL: LEGOBATMAN 0x02a10ba0
extern numtx_s NuPortalProjectionInverse;
// GLOBAL: LEGOBATMAN 0x02a10be0
extern numtx_s NuPortalProjectionScratch;
extern numtx_s vpc_vport_mtx;
// GLOBAL: LEGOBATMAN 0x009695e0
extern NUVEC NuPortalBoundsOne;
// GLOBAL: LEGOBATMAN 0x009695ec
extern NUVEC NuPortalBoundsMinusOne;

struct Unk718ba0Plane {
  f32 a, b, c, d;
};

struct Unk718ba0Obj {
  char pad0[0x80];
  Unk718ba0Plane *planes;
  char pad84[0x9c - 0x84];
  i16 count;
};

static f32 Fabs718ba0(f32 f) {
  u32 bits = *(u32 *)&f & 0x7fffffff;
  return *(f32 *)&bits;
}

static f32 NuPlaneDist718ba0(const Unk718ba0Plane *p, const f32 *v) {
  const NUVEC *n = (const NUVEC *)p;
  return n->x * v[0] + n->y * v[1] + n->z * v[2] + p->d;
}

static f32 NuPlaneRadius718ba0(const Unk718ba0Plane *p, const f32 *v) {
  const NUVEC *u = (const NUVEC *)v;
  return Fabs718ba0(p->a) * u->x + Fabs718ba0(p->b) * u->y +
         Fabs718ba0(p->c) * u->z;
}

// FUNCTION: LEGOBATMAN 0x00718ba0
i32 FUN_00718ba0(f32 *c, f32 *e, Unk718ba0Obj *o) {
  for (i32 i = 0; i < o->count; i++) {
    if (NuPlaneDist718ba0(&o->planes[i], c) <
        -NuPlaneRadius718ba0(&o->planes[i], e))
      return 0;
  }
  return 1;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00718c80
static void transposeClipPlanes(NUPORTAL_FRUSTUM *frustum) {
  NUPLANE *planes = frustum->planes;
  frustum->transposed_planes[3] = NuPortalCameraPlane.a;
  frustum->transposed_planes[7] = NuPortalCameraPlane.b;
  frustum->transposed_planes[11] = NuPortalCameraPlane.c;
  frustum->transposed_planes[15] = NuPortalCameraPlane.d;
  frustum->transposed_planes[16] = NuPortalCameraPlane.a;
  frustum->transposed_planes[20] = NuPortalCameraPlane.b;
  frustum->transposed_planes[24] = NuPortalCameraPlane.c;
  frustum->transposed_planes[28] = NuPortalCameraPlane.d;
  frustum->transposed_planes[17] = NuPortalCameraPlane.a;
  frustum->transposed_planes[21] = NuPortalCameraPlane.b;
  frustum->transposed_planes[25] = NuPortalCameraPlane.c;
  frustum->transposed_planes[29] = NuPortalCameraPlane.d;
  frustum->transposed_planes[18] = NuPortalCameraPlane.a;
  frustum->transposed_planes[22] = NuPortalCameraPlane.b;
  frustum->transposed_planes[26] = NuPortalCameraPlane.c;
  frustum->transposed_planes[30] = NuPortalCameraPlane.d;
  frustum->transposed_planes[19] = NuPortalCameraPlane.a;
  frustum->transposed_planes[23] = NuPortalCameraPlane.b;
  frustum->transposed_planes[27] = NuPortalCameraPlane.c;
  frustum->transposed_planes[31] = NuPortalCameraPlane.d;

  frustum->transposed_planes[0] = planes[0].a;
  frustum->transposed_planes[4] = planes[0].b;
  frustum->transposed_planes[8] = planes[0].c;
  frustum->transposed_planes[12] = planes[0].d;
  frustum->transposed_planes[1] = planes[1].a;
  frustum->transposed_planes[5] = planes[1].b;
  frustum->transposed_planes[9] = planes[1].c;
  frustum->transposed_planes[13] = planes[1].d;
  frustum->transposed_planes[2] = planes[2].a;
  frustum->transposed_planes[6] = planes[2].b;
  frustum->transposed_planes[10] = planes[2].c;
  frustum->transposed_planes[14] = planes[2].d;
  if (frustum->plane_count < 4) {
    return;
  }
  frustum->transposed_planes[3] = planes[3].a;
  frustum->transposed_planes[7] = planes[3].b;
  frustum->transposed_planes[11] = planes[3].c;
  frustum->transposed_planes[15] = planes[3].d;
  if (frustum->plane_count < 5) {
    return;
  }
  frustum->transposed_planes[16] = planes[4].a;
  frustum->transposed_planes[20] = planes[4].b;
  frustum->transposed_planes[24] = planes[4].c;
  frustum->transposed_planes[28] = planes[4].d;
  if (frustum->plane_count < 6) {
    return;
  }
  frustum->transposed_planes[17] = planes[5].a;
  frustum->transposed_planes[21] = planes[5].b;
  frustum->transposed_planes[25] = planes[5].c;
  frustum->transposed_planes[29] = planes[5].d;
  if (frustum->plane_count < 7) {
    return;
  }
  frustum->transposed_planes[18] = planes[6].a;
  frustum->transposed_planes[22] = planes[6].b;
  frustum->transposed_planes[26] = planes[6].c;
  frustum->transposed_planes[30] = planes[6].d;
  if (frustum->plane_count < 8) {
    return;
  }
  frustum->transposed_planes[19] = planes[7].a;
  frustum->transposed_planes[23] = planes[7].b;
  frustum->transposed_planes[27] = planes[7].c;
  frustum->transposed_planes[31] = planes[7].d;
}

struct NuPortalLocalViewPos {
  f32 pad[12];
  f32 m30, m31, m32;
};
// GLOBAL: LEGOBATMAN 0x029df930
extern NUMTX NuPortalLocalView;
static NUCAMERA *NuPortalCamera = 0;
void NuVec4MtxTransformH(NUVEC4 *out, const NUVEC4 *v, const NUMTX *m);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00718e30
static NUPORTAL_FRUSTUM *buildFrustrum(NUVEC *minimum, NUVEC *maximum,
                                       i16 room_id) {
  NUPORTAL_FRUSTUM *frustum = allocateFrustrum(4);
  f32 half_angle;
  f32 tangent;
  f32 horizontal_tangent;
  f32 edge;
  f32 squared;
  f32 inverse_length;
  NUVEC4 camera_position;
  NUPLANE *planes;
  u32 phase;

  frustum->minimum = *minimum;
  frustum->maximum = *maximum;
  frustum->room_id = room_id;
  planes = frustum->planes;
  half_angle = NuPortalCamera->fov * 0.5f;
  phase = (u32)(half_angle * 10430.3779296875);
  tangent = NuSinApprox(phase) / NuCosApprox(phase);
  horizontal_tangent = tangent / NuPortalCamera->aspect;
  edge = minimum->y * tangent;
  squared = edge * edge + 1.0f;
  inverse_length = 1.0f / NuFsqrt(squared);
  planes[2].a = 0.0f;
  planes[2].b = inverse_length;
  planes[2].c = -edge * inverse_length;
  planes[2].d = 0.0f;
  edge = maximum->y * tangent;
  squared = edge * edge + 1.0f;
  inverse_length = 1.0f / NuFsqrt(squared);
  planes[3].a = 0.0f;
  planes[3].b = -inverse_length;
  planes[3].c = edge * inverse_length;
  planes[3].d = 0.0f;
  edge = maximum->x * horizontal_tangent;
  squared = edge * edge + 1.0f;
  inverse_length = 1.0f / NuFsqrt(squared);
  planes[0].a = -inverse_length;
  planes[0].b = 0.0f;
  planes[0].c = edge * inverse_length;
  planes[0].d = 0.0f;
  edge = minimum->x * horizontal_tangent;
  squared = edge * edge + 1.0f;
  inverse_length = 1.0f / NuFsqrt(squared);
  planes[1].a = inverse_length;
  planes[1].b = 0.0f;
  planes[1].c = -edge * inverse_length;
  planes[1].d = 0.0f;
  camera_position.x = NuPortalLocalView.m30;
  camera_position.y = NuPortalLocalView.m31;
  camera_position.z = NuPortalLocalView.m32;
  NuVec4MtxTransformH((NUVEC4 *)&planes[0], (NUVEC4 *)&planes[0],
                      (NUMTX *)&NuPortalLocalView);
  planes[0].d =
      -(planes[0].a * camera_position.x + planes[0].b * camera_position.y +
        planes[0].c * camera_position.z);
  NuVec4MtxTransformH((NUVEC4 *)&planes[1], (NUVEC4 *)&planes[1],
                      (NUMTX *)&NuPortalLocalView);
  planes[1].d =
      -(planes[1].a * camera_position.x + planes[1].b * camera_position.y +
        planes[1].c * camera_position.z);
  NuVec4MtxTransformH((NUVEC4 *)&planes[2], (NUVEC4 *)&planes[2],
                      (NUMTX *)&NuPortalLocalView);
  planes[2].d =
      -(planes[2].a * camera_position.x + planes[2].b * camera_position.y +
        planes[2].c * camera_position.z);
  NuVec4MtxTransformH((NUVEC4 *)&planes[3], (NUVEC4 *)&planes[3],
                      (NUMTX *)&NuPortalLocalView);
  planes[3].d =
      -(planes[3].a * camera_position.x + planes[3].b * camera_position.y +
        planes[3].c * camera_position.z);
  transposeClipPlanes(frustum);
  return frustum;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00719110
static i32 clipPortalAgainstFrustrum(NUGSCN *scene, i16 room_id,
                                     NUPORTAL *portal,
                                     NUPORTAL_FRUSTUM *frustum, i16 next_room) {
  i32 total_inside;
  i32 plane_index;
  if (scene->rooms[room_id].priority < scene->rooms[next_room].priority) {
    f32 distance = portal->plane.a * NuPortalWorldCamera.x +
                   portal->plane.b * NuPortalWorldCamera.y +
                   portal->plane.c * NuPortalWorldCamera.z + portal->plane.d;
    if (portal->back_room == (u16)room_id && distance < 0.0f) {
      return 0;
    }
    if (portal->front_room == (u16)room_id && distance > 0.0f) {
      return 0;
    }
  }
  total_inside = 0;
  for (plane_index = 0; plane_index < frustum->plane_count; ++plane_index) {
    i32 outside = 0;
    i32 vertex_index;
    for (vertex_index = 0; vertex_index < portal->vertex_count;
         ++vertex_index) {
      f32 distance =
          portal->vertices[vertex_index].x * frustum->planes[plane_index].a +
          portal->vertices[vertex_index].y * frustum->planes[plane_index].b +
          frustum->planes[plane_index].c * portal->vertices[vertex_index].z +
          frustum->planes[plane_index].d;
      if (distance >= 0.0f) {
        ++total_inside;
      } else {
        ++outside;
      }
    }
    if (outside == portal->vertex_count) {
      return 0;
    }
  }
  return total_inside == frustum->plane_count * portal->vertex_count ? 1 : 2;
}

static void Nu3dIncludesVecMin(NUVEC *result, NUVEC *a, NUVEC *b) {
  NuVecMin(result, a, b);
}

static void Nu3dIncludesVecMax(NUVEC *result, NUVEC *a, NUVEC *b) {
  NuVecMax(result, a, b);
}

// FUNCTION: LEGOBATMAN 0x00719380
static void computePortalExtents(NUPORTAL *portal, NUVEC *maximum,
                                 NUVEC *minimum) {
  i32 i;
  NuPortalProjectionScratch = vpc_vport_mtx;
  NuMtxInvH(&NuPortalProjectionInverse, &NuPortalProjectionScratch);
  NuVecMtxTransformH(maximum, &portal->vertices[0], &NuPortalProjectionScratch);
  *minimum = *maximum;
  for (i = 1; i < portal->vertex_count; ++i) {
    NUVEC point;
    NuVecMtxTransformH(&point, &portal->vertices[i],
                       &NuPortalProjectionScratch);
    Nu3dIncludesVecMax(maximum, maximum, &point);
    Nu3dIncludesVecMin(minimum, minimum, &point);
  }
  NuVecMin(maximum, maximum, &NuPortalBoundsOne);
  NuVecMax(maximum, maximum, &NuPortalBoundsMinusOne);
  NuVecMin(minimum, minimum, &NuPortalBoundsOne);
  NuVecMax(minimum, minimum, &NuPortalBoundsMinusOne);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00719470
static i32 intersectPortalExtents(NUVEC *minimum, NUVEC *maximum,
                                  NUVEC *first_minimum, NUVEC *first_maximum,
                                  NUVEC *second_minimum,
                                  NUVEC *second_maximum) {
  if (second_maximum->x <= first_minimum->x ||
      second_maximum->y <= first_minimum->y ||
      second_minimum->x >= first_maximum->x ||
      second_minimum->y >= first_maximum->y) {
    return 0;
  }
  if (second_minimum->x > first_minimum->x) {
    minimum->x = second_minimum->x;
  } else {
    minimum->x = first_minimum->x;
  }
  if (second_minimum->y > first_minimum->y) {
    minimum->y = second_minimum->y;
  } else {
    minimum->y = first_minimum->y;
  }
  if (second_maximum->x < first_maximum->x) {
    maximum->x = second_maximum->x;
  } else {
    maximum->x = first_maximum->x;
  }
  if (second_maximum->y < first_maximum->y) {
    maximum->y = second_maximum->y;
  } else {
    maximum->y = first_maximum->y;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00719530
// from saga-pc nu2api/nu3d_includes.cpp
static NUPORTAL_FRUSTUM *buildPortalFrustrum(NUPORTAL *portal, i32 room_id) {
  NUPORTAL_FRUSTUM *frustum = allocateFrustrum(portal->vertex_count);
  NUVEC camera_position;
  frustum->room_id = room_id;
  camera_position.x = NuPortalLocalView.m30;
  camera_position.y = NuPortalLocalView.m31;
  camera_position.z = NuPortalLocalView.m32;
  f32 camera_side = portal->plane.a * NuPortalLocalView.m30 +
                    portal->plane.b * NuPortalLocalView.m31 +
                    portal->plane.c * NuPortalLocalView.m32 + portal->plane.d;
  i32 i;
  for (i = 0; i < portal->vertex_count; ++i) {
    NUVEC normal;
    NUVEC second;
    NuVecSub(&normal, &camera_position, &portal->vertices[i]);
    NuVecSub(&second, &camera_position,
             &portal->vertices[(i + 1) % portal->vertex_count]);
    NuVecCross(&normal, &normal, &second);
    NuVecNorm(&normal, &normal);
    if (camera_side < 0.0f) {
      frustum->planes[i].a = normal.x;
      frustum->planes[i].b = normal.y;
      frustum->planes[i].c = normal.z;
      frustum->planes[i].d =
          -(normal.x * camera_position.x + normal.y * camera_position.y +
            normal.z * camera_position.z);
    } else {
      frustum->planes[i].a = -normal.x;
      frustum->planes[i].b = -normal.y;
      frustum->planes[i].c = -normal.z;
      frustum->planes[i].d = normal.x * camera_position.x +
                             normal.y * camera_position.y +
                             normal.z * camera_position.z;
    }
  }
  /* Argument order is portal, maximum, minimum. */
  computePortalExtents(portal, &frustum->maximum, &frustum->minimum);
  transposeClipPlanes(frustum);
  return frustum;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00719700
i32 NuPortalRoomVisible(NUGSCN *scene, i16 room_id) {
  if (scene == NULL || scene->max_portals == 0) {
    return 1;
  }
  for (i32 i = 0; i < scene->num_portal_frusta; ++i) {
    if (scene->portal_frusta[i]->room_id == room_id) {
      return 1;
    }
  }
  return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00719760
void NuPortalRoomClipTestAll(NUGSCN *scene, u8 *visible) {
  if (scene == NULL || scene->max_portals == 0) {
    return;
  }
  for (i32 room = 0; room < scene->num_rooms; ++room) {
    visible[room] = 0;
  }
  visible[scene->camera_room] = 1;
  for (i32 i = 0; i < scene->num_portal_frusta; ++i) {
    i32 room_id = scene->portal_frusta[i]->room_id;
    if (room_id >= 0) {
      visible[room_id] = 1;
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007197e0
i32 NuPortalClipTest(NUGSCN *scene, NUVEC *position, f32 radius, i16 room_id) {
  i32 i;
  if (scene->max_portals == 0) {
    return 1;
  }
  if (room_id == scene->camera_room) {
    return 1;
  }
  for (i = 0; i < scene->num_portal_frusta; ++i) {
    NUPORTAL_FRUSTUM *frustum = scene->portal_frusta[i];
    if (frustum != NULL && frustum->room_id == room_id) {
      NUPORTALSPHERE sphere;
      i32 result;
      sphere.center.x = position->x;
      sphere.center.y = position->y;
      sphere.center.z = position->z;
      sphere.radius = radius;
      result = clipTestSphere(&sphere, frustum);
      if (result != 0) {
        return result;
      }
    }
  }
  return 0;
}

#include "../gameapi/ai/aisys_unk.h"

// TCS layout, from saga-pc nu2api/nucore/nuanimdata.h
typedef struct state_anim_s { // size 0xc
  u16 count;                  // 0x0
  u16 unknown_0002;           // 0x2
  f32 *times;                 // 0x4
  u8 *values;                 // 0x8
} STATE_ANIM;

// the scaled index (add ecx, [esi+0x224]). Pointer/int/local shapes tried.
i32 Action_SetSide(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                   char **args, int argc, int flags, f32 time);

// GLOBAL: LEGOBATMAN 0x029f3fec
extern i32 NuPortalDebugEnabled;

// FUNCTION: LEGOBATMAN 0x00719880
void Unk_00719880(i32 value) { NuPortalDebugEnabled = value; }

// GLOBAL: LEGOBATMAN 0x029f3ff0
extern NUVEC *NuPortalOverrideCamera;

// FUNCTION: LEGOBATMAN 0x00719890
void Unk_00719890(i32 value) { (*(i32 *)&NuPortalOverrideCamera) = value; }

// GLOBAL: LEGOBATMAN 0x029f3e03
extern u8 g_unk029f3e03;

// FUNCTION: LEGOBATMAN 0x007198a0
void Unk_007198a0(u8 value) { g_unk029f3e03 = value; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007198b0
i32 StateAnimEvaluate2(STATE_ANIM *state, u8 *index, u8 *value, f32 frame) {
  i32 cursor = *index;
  i32 old_value;
  i32 new_value;
  if (cursor >= state->count) {
    cursor = state->count - 1;
  }
  if (cursor < 0) {
    cursor = 0;
  }
  old_value = state->values[cursor];
  if (frame >= state->times[cursor]) {
    while (cursor < state->count - 1) {
      ++cursor;
      if (state->times[cursor] > frame) {
        --cursor;
        break;
      }
    }
  } else {
    while (cursor > 0) {
      --cursor;
      if (state->times[cursor] <= frame) {
        break;
      }
    }
  }
  new_value = state->values[cursor];
  *value = (u8)new_value;
  *index = (u8)cursor;
  return old_value != new_value;
}

struct Unk719950Table {
  u16 count;
  f32 *times;
  u8 *values;
};

static void Hook_006fced0(...) {}
void Unk_HookUser_006fced0_nuportal(void *p) { Hook_006fced0(p); }

// FUNCTION: LEGOBATMAN 0x00719950
i32 StateAnimEvaluate(struct TfAnim *animation, u8 *idx, u8 *out, f32 t) {
  Unk719950Table *tbl = (Unk719950Table *)animation;
  i32 changed = 0;
  if (*idx < tbl->count) {
    while (tbl->times[*idx] <= t) {
      *out = tbl->values[*idx];
      *idx += 1;
      changed = 1;
      if (*idx >= tbl->count) {
        break;
      }
    }
  }
  if (!changed) {
    if (*idx != 0) {
      while (tbl->times[*idx - 1] > t) {
        *idx -= 1;
        if (*idx != 0) {
          *out = tbl->values[*idx - 1];
        } else {
          Hook_006fced0();
          *out = tbl->values[0];
        }
        changed = 1;
        if (*idx == 0) {
          break;
        }
      }
    }
  }
  return changed;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00719a30
STATE_ANIM *StateAnimFixPtrs(STATE_ANIM *state, i32 delta) {
  state = state ? (STATE_ANIM *)((u32)state + delta) : NULL;
  if (state != NULL) {
    state->times = state->times ? (f32 *)((u32)state->times + delta) : NULL;
    state->values = state->values ? (u8 *)((u32)state->values + delta) : NULL;
  }
  return state;
}

#include "nu3d/nuhgobj_unk.h"

// TCS layout, from saga-pc nu2api/nufile/nufile.h
typedef i32 NUFILE;

void *NuMemFileAddr(int file);

i32 NuFileReadInt(int file);

i32 Unk_006f04e0(void);
struct RiaAnim {
  numtx_s matrix;
  char pad40[0x1e];
  u16 instance_index;
};
struct RiaInstance {
  numtx_s matrix;
  char pad40[0x48 - 0x40];
  RiaAnim *anim;
  char pad4c[0x50 - 0x4c];
};
struct RiaSpecial {
  numtx_s matrix;
  char pad40[0xc4 - 0x40];
  RiaAnim *anim;
  char pad_c8[0xd0 - 0xc8];
};
struct RiaDlist {
  char pad0[0x6c];
  i32 special_count;
  RiaSpecial *specials;
};
struct RiaScene {
  char pad0[0x48];
  u16 num_instance_animations;
  char pad4a[2];
  RiaAnim *animations;
  void *matrices;
  char pad54[0x110 - 0x54];
  RiaDlist *display_list;
};

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00719a70
extern "C" void ReadInstAnimBlockDlist(NUFILE file, RiaScene *scene) {
  RiaDlist *display_list = scene->display_list;
  RiaAnim *animations;
  i32 i;
  scene->num_instance_animations = NuFileReadInt(file);
  NuFileReadInt(file);
  animations = (RiaAnim *)NuMemFileAddr(file);
  scene->animations = animations;
  if (animations != NULL) {
    for (i = 0; i < display_list->special_count; i++) {
      i32 index = (i32)display_list->specials[i].anim;
      if (index != -1) {
        RiaSpecial *specials;
        display_list->specials[i].anim = &animations[index];
        specials = display_list->specials;
        display_list->specials[i].anim->matrix = specials[i].matrix;
        display_list->specials[i].anim->instance_index = i;
      } else {
        display_list->specials[i].anim = NULL;
      }
    }
  }
  if (scene->num_instance_animations != 0) {
    scene->matrices = ((void *(*)(i32, i32))Unk_006f04e0)(
        (i16)scene->num_instance_animations * 64, 0x10);
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00719b40
extern "C" void ReadInstanceIDs(NUFILE file, NUGSCN *scene) {
  scene->num_instance_ids = NuFileReadInt(file);
  NuFileReadInt(file);
  scene->instance_ids = NuMemFileAddr(file);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00719b70
extern "C" void ReadInstAnimBlock(NUFILE file, NUGSCN *scene) {
  i32 indexed;
  i32 i;
  scene->num_instance_animations = NuFileReadInt(file);
  indexed = NuFileReadInt(file);
  scene->instance_animations = (nuinstanim_s *)NuMemFileAddr(file);
  if (indexed == 0) {
    RiaAnim *animation = (RiaAnim *)scene->instance_animations;
    if (animation != NULL) {
      for (i = 0; i < scene->num_instances; i++) {
        if (((RiaInstance *)scene->instances)[i].anim != NULL) {
          ((RiaInstance *)scene->instances)[i].anim = animation;
          ((RiaInstance *)scene->instances)[i].anim->matrix =
              ((RiaInstance *)scene->instances)[i].matrix;
          animation++;
          ((RiaInstance *)scene->instances)[i].anim->instance_index = i;
        }
      }
    }
  } else if (scene->instance_animations != NULL) {
    for (i = 0; i < scene->num_instance_animations; i++) {
      RiaAnim *animation = &((RiaAnim *)scene->instance_animations)[i];
      ((RiaInstance *)scene->instances)[animation->instance_index].anim =
          animation;
      animation->matrix =
          ((RiaInstance *)scene->instances)[animation->instance_index].matrix;
    }
  }
  if (scene->num_instance_animations != 0) {
    scene->instance_animation_matrices =
        (numtx_s *)((void *(*)(i32, i32))Unk_006f04e0)(
            scene->num_instance_animations * 64, 0x10);
  }
}

extern volatile i32 g_unk029f4004;

// FUNCTION: LEGOBATMAN 0x00719c70
i32 NuGScnNumSpecials(NUGSCN_s *scene_) {
  RiaScene *scene = (RiaScene *)scene_;
  if (scene != NULL) {
    if (scene->display_list != NULL) {
      return scene->display_list->special_count;
    }
    return *(i32 *)((char *)scene + 0x24);
  }
  return 0;
}

struct PortalRefOut {
  RiaScene *scene;
  char *a;
  char *b;
};

// FUNCTION: LEGOBATMAN 0x00719c90
void NuGScnGetSpecial(nuhspecial_s *out_, NUGSCN_s *scene_, i32 idx) {
  PortalRefOut *out = (PortalRefOut *)out_;
  RiaScene *scene = (RiaScene *)scene_;
  if (scene != NULL && out != NULL) {
    char *dl = (char *)scene->display_list;
    if (dl != NULL && idx < *(i32 *)(dl + 0x6c)) {
      out->scene = scene;
      out->a = NULL;
      out->b = (char *)(idx * 0xd0 +
                        *(i32 *)(*(char **)((char *)scene + 0x110) + 0x70));
    } else if (idx < *(i32 *)((char *)scene + 0x24)) {
      out->scene = scene;
      out->a = (char *)(idx * 0x50 + *(i32 *)((char *)scene + 0x28));
      out->b = NULL;
    }
  }
}

#include "nu3d/nuspecial.h"

static __forceinline nuinstanim_s *
NuSpecialInstAnim(const nuhspecial_s *special) {
  if (special->special != NULL) {
    return special->special->instance->animation;
  }
  if (special->display_special != NULL) {
    nuinstanim_s *anim = special->display_special->instance_animation;
    if (anim != (nuinstanim_s *)-1 && anim != NULL) {
      return anim;
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x00719cf0
void NuSpecialSetInstAnimTime(nuhspecial_s *special, f32 frame) {
  NUGSCN *scene = (NUGSCN *)special->scene;
  if (scene == NULL) {
    return;
  }
  nuinstanim_s *animation = NuSpecialInstAnim(special);
  if (animation != NULL) {
    animation->ltime = frame;
    u32 flags = *(u32 *)&animation->flags50;
    if ((flags >> 22) != 0 && scene->end_frame_lookup != NULL) {
      u8 index = (u8)(flags >> 14);
      u8 value;
      StateAnimEvaluate2((STATE_ANIM *)((char *)scene->end_frame_lookup +
                                        ((flags >> 22) - 1) * 0xc),
                         &index, &value, frame);
      *(u32 *)&animation->flags50 = (flags & ~0x3fc000U) | (index << 14);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00719d90
void Unk_00719d90Set(i32 v) { g_unk029f4004 = v; }

// FUNCTION: LEGOBATMAN 0x00719da0
i32 Unk_00719da0Get(void) { return g_unk029f4004; }

i32 NuCameraClipTestExtents(nuvec_s *min, nuvec_s *max, numtx_s *m, f32 r,
                            i32 z);
extern u8 g_unk_029f400c;
extern u8 g_unk_029f400d;

// FUNCTION: LEGOBATMAN 0x00719db0
void FUN_00719db0(NUHGOBJ_EVAL *object, NUMTX *mtx, NUMTX *mtxs) {
  NUVEC half;
  NUVEC min;
  NUMTX m;
  if (g_unk_029f400c == 0) {
    min = object->bounds_min;
    half = object->bounds_max;
    NuCameraClipTestExtents(&min, &half, mtx, 0.0f, 0);
  } else {
    g_unk_029f400c = 0;
    NuVecSub(&half, &object->bounds_max, &object->bounds_min);
    NuVecScale(&half, &half, 0.5f);
    NuVecNeg(&min, &half);
    m = *mtx;
    NuMtxPreTranslate(&m,
                      (NUVEC *)((char *)mtxs + g_unk_029f400d * 0x40 + 0x30));
    NuCameraClipTestExtents(&min, &half, &m, 0.0f, 0);
  }
}

struct nudisplay_list_s { // partial layout
  u8 pad0[0x74];
  u32 flags_74 : 5;
  u32 material_layer_mask : 8; // 0x74 bit 5
};

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00719ec0
u8 NuGScnMtlLayerMask(NUGSCN *scene, u8 mask) {
  scene->display_list->material_layer_mask = mask;
  return scene->display_list->material_layer_mask;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00719ef0
void NuHGobjJointMtx(NUHGOBJ_EVAL *object, u8 index, NUMTX *world_matrix,
                     NUMTX *joint_matrices, NUMTX *result) {
  NuMtxMulVU0(result, &joint_matrices[object->joint_override_map[index]],
              world_matrix);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00719f20
void NuHGobjPOIMtx(NUHGOBJ_EVAL *object, u8 index, NUMTX *world_matrix,
                   NUMTX *joint_matrices, NUMTX *result) {
  NUHGOBJ_POI *point = &object->points[object->point_index_map[index]];
  NuMtxMulVU0(result, &point->matrix, &joint_matrices[point->joint_index]);
  NuMtxMulVU0(result, result, world_matrix);
}

// GLOBAL: LEGOBATMAN 0x029f3ff4
extern i32 g_unk029f3ff4;

// FUNCTION: LEGOBATMAN 0x00719f70
void Unk_00719f70(i32 value) { g_unk029f3ff4 = value; }

// GLOBAL: LEGOBATMAN 0x029f3ff8
extern i32 g_unk029f3ff8;

// FUNCTION: LEGOBATMAN 0x00719f80
void Unk_00719f80(i32 value) { g_unk029f3ff8 = value; }

// GLOBAL: LEGOBATMAN 0x029f3ffc
extern i32 g_unk029f3ffc;

// FUNCTION: LEGOBATMAN 0x00719f90
void Unk_00719f90(i32 value) { g_unk029f3ffc = value; }

// GLOBAL: LEGOBATMAN 0x029f4000
extern i32 g_unk029f4000;

// FUNCTION: LEGOBATMAN 0x00719fa0
void Unk_00719fa0(i32 value) { g_unk029f4000 = value; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00719fb0
i32 NuHGobjGetLayerIndex(const char *name, NUHGOBJ_EVAL *object) {
  i32 i;
  for (i = 0; i < object->render_count; ++i) {
    if (NuStrICmp(name, object->render_parts[i].name) == 0) {
      return i;
    }
  }
  return -1;
}

// TCS layout, from saga-pc nu2api/nuwin32/d3dCore.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

extern i32 vport_inval;

// GLOBAL: LEGOBATMAN 0x029e3ae0
NUVPCURRENT vpCurrent_29e3ae0;

// FUNCTION: LEGOBATMAN 0x0071a010
i32 FUN_0071a010(i32 v) {
  i32 old = nuapi.reversible_characters;
  nuapi.reversible_characters = v;
  return old;
}

// FUNCTION: LEGOBATMAN 0x0071a020
i32 FUN_0071a020(i32 v) {
  i32 old = nuapi.force_shadows_on_characters;
  nuapi.force_shadows_on_characters = v;
  return old;
}

struct Unk0071a1c0Node {
  u8 pad0[0x1a4];
  f32 f1a4; // 0x1a4
  u8 pad1a8[4];
  NUVEC min; // 0x1ac
  NUVEC max; // 0x1b8
  u8 pad1c4[0x28];
  Unk0071a1c0Node *next; // 0x1ec
  u8 pad1f0[8];
  f32 value; // 0x1f8
};

// FUNCTION: LEGOBATMAN 0x0071a030
Unk0071a1c0Node *FUN_0071a030(Unk0071a1c0Node *node, char *mtx, i32 *count,
                              f32 *dist) {
  i32 n = 0;
  f32 d;
  if (node->next) {
    NUVEC centre;
    NuVecAdd(&centre, &node->min, &node->max);
    NuVecScale(&centre, &centre, 0.5f);
    NuVecAdd(&centre, &centre, (NUVEC *)(mtx + 0x30));
    f32 len = NuVecDist(&centre, (NUVEC *)&global_camera.mtx.m30, 0);
    d = len - node->f1a4 * (f64)3.0f;
    f32 t = d;
    t = t < 0.0f ? 0.0f : t;
    t = t * t;
    while (node->next) {
      if (node->next->value >= t)
        break;
      node = node->next;
      n++;
    }
  } else {
    d = 0.0f;
  }
  if (dist)
    *dist = d;
  if (count)
    *count = n;
  return node;
}

// The index-th (0-based) node of a list, or the last one with *at_end set.
// FUNCTION: LEGOBATMAN 0x0071a140
Unk0071a1c0Node *FUN_0071a140(Unk0071a1c0Node *node, i32 index, i32 *at_end) {
  i32 end = 1;
  if (node != NULL) {
    end = 0;
    for (i32 i = 0; i < index; i++) {
      if (node->next == NULL) {
        end = 1;
        break;
      }
      node = node->next;
    }
  }
  if (at_end != NULL)
    *at_end = end;
  return node;
}

// FUNCTION: LEGOBATMAN 0x0071a190
i32 FUN_0071a190(Unk0071a1c0Node *node) {
  if (node == NULL)
    return 0;
  i32 count = 1;
  for (node = node->next; node != NULL; node = node->next)
    count++;
  return count;
}

// Sets the value of the index-th (1-based) node of a list.
// FUNCTION: LEGOBATMAN 0x0071a1c0
i32 FUN_0071a1c0(Unk0071a1c0Node *node, i32 index, f32 value) {
  while (node != NULL) {
    if (--index == 0) {
      node->value = value;
      return 1;
    }
    node = node->next;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0071a200
void Unk_0071a200(f32 a, f32 b) {
  vport_inval = 1;
  vpCurrent_29e3ae0.min_z = a;
  vpCurrent_29e3ae0.max_z = b;
}

// FUNCTION: LEGOBATMAN 0x0071a220
void Unk_0071a220(f32 a, f32 b) {
  vport_inval = 1;
  vpCurrent_29e3ae0.center_x = a;
  vpCurrent_29e3ae0.center_y = b;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0071a240
void NuVpSetCurrentPortal(NUVPCURRENT *viewport) {
  vpCurrent_29e3ae0 = *viewport;
  vport_inval = 1;
}

// FUNCTION: LEGOBATMAN 0x0071a260
void Unk_0071a260(NUVPCURRENT *out) { *out = vpCurrent_29e3ae0; }

static void Unk_006fcec0(...) {}
void Unk_HookUser_006fcec0_nuportal(void *p) { Unk_006fcec0(p); }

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

#include "nu3d/nurndr_dbg.h"

struct Cam716b20;
// GLOBAL: LEGOBATMAN 0x029f2de0
extern Cam716b20 g_cam29f2de0;

void NuRndrBoundingBox(NUVEC *minimum, NUVEC *maximum, NUMTX *matrix,
                       u32 colour);

void NuCameraSet(i32 a);

struct Cam716b20;
// GLOBAL: LEGOBATMAN 0x029f3d90
extern Cam716b20 g_cam29f3d90;

struct Cam716b20;
// GLOBAL: LEGOBATMAN 0x029f3fb8
extern Cam716b20 *g_cam29f3fb8;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00730890
void NuPortalDrawDebugBox(NUVEC *center, NUVEC *extent, i32 colour) {
  __declspec(align(16)) NUVEC maximum;
  __declspec(align(16)) NUVEC minimum;
  maximum.x = center->x + extent->x;
  maximum.y = center->y + extent->y;
  maximum.z = center->z + extent->z;
  minimum.x = center->x - extent->x;
  minimum.y = center->y - extent->y;
  minimum.z = center->z - extent->z;
  if ((i32)g_cam29f3fb8 == 1) {
    NuCameraSet((i32)((NUCAMERA *)&g_cam29f3d90));
  }
  NuRndrBoundingBox(&minimum, &maximum, &numtx_identity, colour);
  if ((i32)g_cam29f3fb8 == 1) {
    NuCameraSet((i32)((NUCAMERA *)&g_cam29f2de0));
  }
}

void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);
f32 NuPlnLine3(NUPLANE *plane, NUVEC *pnt, NUVEC *v, NUVEC *out);
extern "C" f32 NuVecNorm(NUVEC *out, NUVEC *v);
extern i32 NuPortalDebugEnabled;

// FUNCTION: LEGOBATMAN 0x00730930
static void drawFullPortal(NUPORTAL *portal, NuPortalVisRoom *room) {
  i32 i;
  NUVEC nearest;
  NUVEC direction;
  if (NuPortalDebugEnabled == 0) {
    return;
  }
  if ((i32)g_cam29f3fb8 == 1) {
    NuCameraSet((i32)((NUCAMERA *)&g_cam29f3d90));
  }
  for (i = 0; i < portal->vertex_count; ++i) {
    NUVEC *a = &portal->vertices[i];
    NUVEC *b = &portal->vertices[(i + 1) % portal->vertex_count];
    NuVecSub(&direction, a, b);
    NuRndrLine3dDbg(a->x, a->y, a->z, b->x, b->y, b->z, (i32)0xffff00ffU);
  }
  for (i = 0; i < portal->vertex_count; ++i) {
    f32 nearest_distance;
    i32 plane_index;
    NuVecSub(&direction, &portal->vertices[i], &NuPortalWorldCamera);
    NuVecNorm(&direction, &direction);
    nearest_distance = 3.402823466e+38f;
    nearest.x = 0.0f;
    nearest.y = 0.0f;
    nearest.z = 0.0f;
    for (plane_index = 0; plane_index < room->plane_count; ++plane_index) {
      NUVEC point;
      f32 distance = NuPlnLine3(&room->planes[plane_index],
                                &portal->vertices[i], &direction, &point);
      if (distance > 0.0f && distance < nearest_distance) {
        nearest = point;
        nearest_distance = distance;
      }
    }
    NuRndrLine3dDbg(nearest.x, nearest.y, nearest.z, portal->vertices[i].x,
                    portal->vertices[i].y, portal->vertices[i].z,
                    (i32)0xffff00ffU);
  }
  if ((i32)g_cam29f3fb8 == 1) {
    NuCameraSet((i32)((NUCAMERA *)&g_cam29f2de0));
  }
}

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
void NuRndrSphere(nuvec_s *center, f32 radius, i32 colour, f32 a);

void NuVecMtxRotate(NUVEC *out, NUVEC *v, NUMTX *m);
void NuVecScale(NUVEC *out, NUVEC *v, float s);
void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
extern "C" NUCAMERA global_camera;

struct Unk00730b40Vert {
  f32 x, y, z, w;
  u32 col;
  f32 u, v;
};
i32 FUN_0071b1e0(f32 *p, void *material, i32 count);

// FUNCTION: LEGOBATMAN 0x00730b40
static void drawPortalRectangle(NUVEC *minimum, NUVEC *maximum, i32 colour) {
  Unk00730b40Vert vertices[8];
  vertices[0].x = minimum->x * 0.5 + 0.5;
  vertices[0].y = 0.5 - minimum->y * 0.5;
  vertices[0].z = 1.0f;
  vertices[0].col = (u32)colour;
  vertices[1].x = minimum->x * 0.5 + 0.5;
  vertices[1].y = 0.5 - maximum->y * 0.5;
  vertices[1].z = 1.0f;
  vertices[1].col = (u32)colour;
  vertices[2].x = minimum->x * 0.5 + 0.5;
  vertices[2].y = 0.5 - maximum->y * 0.5;
  vertices[2].z = 1.0f;
  vertices[2].col = (u32)colour;
  vertices[3].x = maximum->x * 0.5 + 0.5;
  vertices[3].y = 0.5 - maximum->y * 0.5;
  vertices[3].z = 1.0f;
  vertices[3].col = (u32)colour;
  vertices[4].x = maximum->x * 0.5 + 0.5;
  vertices[4].y = 0.5 - maximum->y * 0.5;
  vertices[4].z = 1.0f;
  vertices[4].col = (u32)colour;
  vertices[5].x = maximum->x * 0.5 + 0.5;
  vertices[5].y = 0.5 - minimum->y * 0.5;
  vertices[5].z = 1.0f;
  vertices[5].col = (u32)colour;
  vertices[6].x = maximum->x * 0.5 + 0.5;
  vertices[6].y = 0.5 - minimum->y * 0.5;
  vertices[6].z = 1.0f;
  vertices[6].col = (u32)colour;
  vertices[7].x = minimum->x * 0.5 + 0.5;
  vertices[7].y = 0.5 - minimum->y * 0.5;
  vertices[7].z = 1.0f;
  vertices[7].col = (u32)colour;
  FUN_0071b1e0((f32 *)vertices, 0, 8);
}

// FUNCTION: LEGOBATMAN 0x00730c80
void drawInitialFrustum(void) {
  NUVEC rays[4];
  NUVEC corners[4];
  i32 i;
  if (NuPortalDebugEnabled == 0) {
    return;
  }
  rays[0].x = zx * -1.0;
  rays[0].y = zy * -1.0;
  rays[0].z = 1.0f;
  NuVecMtxRotate(&rays[0], &rays[0], &global_camera.mtx);
  rays[1].x = zx * -1.0;
  rays[1].y = zy;
  rays[1].z = 1.0f;
  NuVecMtxRotate(&rays[1], &rays[1], &global_camera.mtx);
  rays[2].x = zx;
  rays[2].y = zy;
  rays[2].z = 1.0f;
  NuVecMtxRotate(&rays[2], &rays[2], &global_camera.mtx);
  rays[3].x = zx;
  rays[3].y = zy * -1.0;
  rays[3].z = 1.0f;
  NuVecMtxRotate(&rays[3], &rays[3], &global_camera.mtx);
  for (i = 0; i < 4; ++i) {
    NuVecScale(&corners[i], &rays[i], 0.2f);
    NuVecAdd(&corners[i], &corners[i], &NuPortalWorldCamera);
  }
  if ((i32)g_cam29f3fb8 == 1) {
    NuCameraSet((i32)((NUCAMERA *)&g_cam29f3d90));
  }
  for (i = 0; i < 4; ++i) {
    NUVEC *a = &corners[i];
    NUVEC *b = &corners[(i + 1) % 4];
    NuRndrLine3dDbg(NuPortalWorldCamera.x, NuPortalWorldCamera.y,
                    NuPortalWorldCamera.z, a->x, a->y, a->z, -1);
    NuRndrLine3dDbg(a->x, a->y, a->z, b->x, b->y, b->z, (i32)0xffff0000U);
  }
  if ((i32)g_cam29f3fb8 == 1) {
    NuCameraSet((i32)((NUCAMERA *)&g_cam29f2de0));
  }
}

// FUNCTION: LEGOBATMAN 0x00730e70
static void drawPartialPortal(NUPORTAL *portal, NuPortalVisRoom *room,
                              NUVEC *minimum, NUVEC *maximum) {
  NUVEC rays[4];
  NUVEC corners[4];
  NUVEC nearest;
  i32 i;
  f32 temp3;
  if (NuPortalDebugEnabled == 0) {
    return;
  }
  temp3 = minimum->x;
  rays[0].x = temp3 * zx;
  rays[0].y = zy * minimum->y;
  rays[0].z = 1.0f;
  NuVecMtxRotate(&rays[0], &rays[0], &global_camera.mtx);
  rays[1].x = minimum->x * zx;
  rays[1].y = maximum->y * zy;
  rays[1].z = 1.0f;
  NuVecMtxRotate(&rays[1], &rays[1], &global_camera.mtx);
  rays[2].x = maximum->x * zx;
  rays[2].y = maximum->y * zy;
  rays[2].z = 1.0f;
  NuVecMtxRotate(&rays[2], &rays[2], &global_camera.mtx);
  rays[3].x = maximum->x * zx;
  rays[3].y = zy * minimum->y;
  rays[3].z = 1.0f;
  NuVecMtxRotate(&rays[3], &rays[3], &global_camera.mtx);
  for (i = 0; i < 4; ++i) {
    NuPlnLine3(&portal->plane, &NuPortalWorldCamera, &rays[i], &corners[i]);
  }
  if ((i32)g_cam29f3fb8 == 1) {
    NuCameraSet((i32)((NUCAMERA *)&g_cam29f3d90));
  }
  drawPortalRectangle(minimum, maximum, 0xff00);
  for (i = 0; i < 4; ++i) {
    NUVEC *a = &corners[i];
    NUVEC *b = &corners[(i + 1) % 4];
    NuRndrLine3dDbg(a->x, a->y, a->z, b->x, b->y, b->z, (i32)0xff0000ffU);
  }
  for (i = 0; i < 4; ++i) {
    f32 nearest_distance;
    i32 plane_index;
    NuVecNorm(&rays[i], &rays[i]);
    nearest_distance = 3.402823466e+38f;
    nearest.x = 0.0f;
    nearest.y = 0.0f;
    nearest.z = 0.0f;
    for (plane_index = 0; plane_index < room->plane_count; ++plane_index) {
      NUVEC point;
      f32 distance =
          NuPlnLine3(&room->planes[plane_index], &corners[i], &rays[i], &point);
      if (distance > 0.0f && nearest_distance > distance) {
        nearest = point;
        nearest_distance = distance;
      }
    }
    NuRndrLine3dDbg(nearest.x, nearest.y, nearest.z, corners[i].x, corners[i].y,
                    corners[i].z, (i32)0xff0000ffU);
  }
  if ((i32)g_cam29f3fb8 == 1) {
    NuCameraSet((i32)((NUCAMERA *)&g_cam29f2de0));
  }
}

// FUNCTION: LEGOBATMAN 0x00731140
static void drawSceneSphere(PortalScene *scene, i32 sphere_index) {
  if (sphere_index != -1 && sphere_index < scene->sphere_count) {
    char *sphere = scene->spheres + sphere_index * 16;
    NuRndrSphere((nuvec_s *)sphere, *(f32 *)(sphere + 0xc), 0x400000, 1.0f);
  }
}

extern "C" void NuVecCross(NUVEC *out, const NUVEC *left, const NUVEC *right);
// GLOBAL: LEGOBATMAN 0x029df930
extern NUMTX NuPortalLocalView;

struct PFR_ROOM;
struct PFR_SCN;
void PortalFlagRoomVisible(PFR_ROOM *room, PFR_SCN *scene);
void FUN_006ef5e0(PortalScene *scene, NUGSCNROOM *room,
                  NUPORTAL_FRUSTUM *frustum);

// FUNCTION: LEGOBATMAN 0x00731180
// drawPartialPortal's caller.
static i32 clipPartialPortal(NUPORTAL *portal, NuPortalVisRoom *room,
                             i32 room_id, NUPORTAL_FRUSTUM *frustum,
                             NUPORTAL_FRUSTUM **result) {
  i32 i;
  i32 in_front = 0;
  NUVEC portal_minimum;
  NUVEC portal_maximum;
  for (i = 0; i < portal->vertex_count; ++i) {
    NUVEC *vertex = &portal->vertices[i];
    f32 distance = NuPortalCameraPlane.a * vertex->x +
                   NuPortalCameraPlane.b * vertex->y +
                   NuPortalCameraPlane.c * vertex->z + NuPortalCameraPlane.d;
    if (distance > 0.0f) {
      ++in_front;
    }
  }
  if (in_front == 0) {
    return 0;
  }
  if (in_front != portal->vertex_count) {
    return 4;
  }
  computePortalExtents(portal, &portal_maximum, &portal_minimum);
  if (!intersectPortalExtents(&portal_minimum, &portal_maximum,
                              &frustum->minimum, &frustum->maximum,
                              &portal_minimum, &portal_maximum)) {
    return 0;
  }
  drawPartialPortal(portal, room, &portal_minimum, &portal_maximum);
  *result = buildFrustrum(&portal_minimum, &portal_maximum, room_id);
  return 1;
}

// GLOBAL: LEGOBATMAN 0x029e3c24
extern i16 NuPortalRoomsVisited[16];
// GLOBAL: LEGOBATMAN 0x029f2e4c
extern i16 NuPortalCameraRoom;

// FUNCTION: LEGOBATMAN 0x00731370
static void roomRecursive(PortalScene *scene, NUPORTAL_FRUSTUM *frustum,
                          i16 room_id, i16 previous_room, i32 depth) {
  NuPortalVisRoom *room = &scene->rooms[room_id];
  NUPORTAL_FRUSTUM *next;
  i32 i;
  for (i = 0; i < depth - 1; ++i) {
    if (NuPortalRoomsVisited[i] == room_id) {
      return;
    }
  }
  if (depth < 16) {
    NuPortalRoomsVisited[depth] = room_id;
    if (room_id == NuPortalCameraRoom) {
      PortalFlagRoomVisible((PFR_ROOM *)room, (PFR_SCN *)scene);
    } else {
      FUN_006ef5e0(scene, (NUGSCNROOM *)room, frustum);
    }
    room->flags |= 4;
    if (depth >= scene->portal_depth) {
      return;
    }
    for (i = 0; (u32)i < room->portal_count; ++i) {
      NUPORTAL *portal = &scene->portals[room->portal_indices[i]];
      i16 next_room = portal->front_room;
      i32 clip;
      if (portal->front_room == (u16)room_id) {
        next_room = portal->back_room;
      }
      if (next_room == previous_room) {
        continue;
      }
      clip = (portal->flags & 1) != 0
                 ? clipPortalAgainstFrustrum((NUGSCN *)scene, room_id, portal,
                                             frustum, next_room)
                 : 0;
      switch (clip) {
      case 0:
        break;
      case 1: {
        drawFullPortal(portal, &scene->rooms[next_room]);
        next = buildPortalFrustrum(portal, next_room);
        roomRecursive(scene, next, next_room, room_id, depth + 1);
        break;
      }
      case 2: {
        switch (clipPartialPortal(portal, &scene->rooms[next_room], next_room,
                                  frustum, &next)) {
        case 1:
          roomRecursive(scene, next, next_room, room_id, depth + 1);
          break;
        case 4:
          next = copyFrustrum(frustum);
          next->room_id = next_room;
          roomRecursive(scene, next, next_room, room_id, depth + 1);
          break;
        }
        break;
      }
      default:
        roomRecursive(scene, frustum, next_room, room_id, depth + 1);
        break;
      }
    }
  } else {
    Unk_006fcec0();
  }
}

// GLOBAL: LEGOBATMAN 0x029f3ff0
extern NUVEC *NuPortalOverrideCamera;
// GLOBAL: LEGOBATMAN 0x009a7214
extern i32 g_unk009a7214;
// GLOBAL: LEGOBATMAN 0x029df930
extern NUMTX NuPortalLocalView;
// GLOBAL: LEGOBATMAN 0x029f1d00
NUPLANE NuPortalNearPlane;
// GLOBAL: LEGOBATMAN 0x009695ec
extern NUVEC NuPortalBoundsMinusOne;
// GLOBAL: LEGOBATMAN 0x009695e0
extern NUVEC NuPortalBoundsOne;
// GLOBAL: LEGOBATMAN 0x009a7218
extern i32 NuPortalDebugDraw;
extern "C" void Initialise_PS(void *state);
struct SAIV_SCN;
void SetAllInstancesVisible(SAIV_SCN *scene);
void SetAllInstancesHidden(SAIV_SCN *scene);
struct NUGSCN_s;
struct nuvec_s;
i16 NuPortalWhichRoom(NUGSCN_s *scene, nuvec_s *position);

// FUNCTION: LEGOBATMAN 0x00731560
i32 NuPortalVisibility(PortalScene *scene) {
  NUVEC *camera_position;
  f32 near_clip;
  NUVEC near_position;
  NUPORTAL_FRUSTUM *frustum;
  i16 camera_room;
  u32 i;
  Initialise_PS(scene);
  camera_position = NuPortalOverrideCamera != NULL ? NuPortalOverrideCamera
                                                   : &NuPortalWorldCamera;
  if (g_unk009a7214 == 0) {
    SetAllInstancesVisible((SAIV_SCN *)scene);
    return 0;
  }
  if (scene->max_portals == 0 || scene->num_rooms == 0 ||
      scene->portal_instance_count == 0) {
    return 0;
  }
  NuPortalFrustumCount = &scene->num_portal_frusta;
  scene->num_portal_frusta = 0;
  NuPortalFrusta = scene->portal_frusta;
  SetAllInstancesHidden((SAIV_SCN *)scene);
  NuPortalCamera = &global_camera;
  NuPortalLocalView = global_camera.mtx;
  NuPortalWorldCamera = *(NUVEC *)&global_camera.mtx.m30;
  near_clip = global_camera.near_clip;
  camera_room = NuPortalCameraRoom =
      NuPortalWhichRoom((NUGSCN_s *)scene, camera_position);
  scene->camera_room = camera_room;
  if (camera_room == -1) {
    return 0;
  }
  NuPortalCameraPlane.a = NuPortalNearPlane.a = NuPortalLocalView.m20;
  NuPortalCameraPlane.b = NuPortalNearPlane.b = NuPortalLocalView.m21;
  NuPortalCameraPlane.c = NuPortalNearPlane.c = NuPortalLocalView.m22;
  near_position.x = near_clip * NuPortalLocalView.m20 + NuPortalWorldCamera.x;
  near_position.y = near_clip * NuPortalLocalView.m21 + NuPortalWorldCamera.y;
  near_position.z = near_clip * NuPortalLocalView.m22 + NuPortalWorldCamera.z;
  NuPortalNearPlane.d = -(NuPortalNearPlane.a * near_position.x +
                          NuPortalNearPlane.b * near_position.y +
                          NuPortalNearPlane.c * near_position.z);
  NuPortalCameraPlane.d = -(NuPortalCameraPlane.a * NuPortalWorldCamera.x +
                            NuPortalCameraPlane.b * NuPortalWorldCamera.y +
                            NuPortalCameraPlane.c * NuPortalWorldCamera.z);
  frustum = buildFrustrum(&NuPortalBoundsMinusOne, &NuPortalBoundsOne, -2);
  drawInitialFrustum();
  for (i = 0; i < (u32)scene->num_rooms; ++i) {
    u32 *flags = &scene->rooms[i].flags;
    *flags &= ~4U;
  }
  roomRecursive(scene, frustum, (u16)NuPortalCameraRoom, -1, 0);
  drawSceneSphere(scene, NuPortalDebugDraw);
  return 1;
}

// GLOBAL: LEGOBATMAN 0x009a71a8
extern i32 g_timeBarEngineColours[10];
// GLOBAL: LEGOBATMAN 0x009a71d0
extern i32 g_timeBarDefaultColours[16];
// GLOBAL: LEGOBATMAN 0x009a7210
extern i32 do_InstTree;
// GLOBAL: LEGOBATMAN 0x009a7214
extern i32 g_unk009a7214;
// GLOBAL: LEGOBATMAN 0x009a7218
extern i32 NuPortalDebugDraw;
// GLOBAL: LEGOBATMAN 0x029f3fcc
extern i32 g_nuTimeBarEnabled;
// GLOBAL: LEGOBATMAN 0x029f3fd0
extern i32 g_unk029f3fd0;
// GLOBAL: LEGOBATMAN 0x029f3fd4
extern i32 g_unk029f3fd4;
// GLOBAL: LEGOBATMAN 0x029f3fd8
extern i32 g_unk029f3fd8;
// GLOBAL: LEGOBATMAN 0x029f3fe4
extern i32 TreeInitialised;
// GLOBAL: LEGOBATMAN 0x029f3fe8
extern VisiClip *myvisi;
// GLOBAL: LEGOBATMAN 0x029f3fec
extern i32 NuPortalDebugEnabled;
// GLOBAL: LEGOBATMAN 0x029f3ff0
extern NUVEC *NuPortalOverrideCamera;
// GLOBAL: LEGOBATMAN 0x029f3ff4
extern i32 g_unk029f3ff4;
// GLOBAL: LEGOBATMAN 0x029f3ff8
extern i32 g_unk029f3ff8;
// GLOBAL: LEGOBATMAN 0x029f3ffc
extern i32 g_unk029f3ffc;
// GLOBAL: LEGOBATMAN 0x029f4000
extern i32 g_unk029f4000;
// GLOBAL: LEGOBATMAN 0x029f4004
extern volatile i32 g_unk029f4004;
// GLOBAL: LEGOBATMAN 0x029f400c
extern unsigned char g_unk_029f400c;
// GLOBAL: LEGOBATMAN 0x029f400d
extern unsigned char g_unk_029f400d;
// GLOBAL: LEGOBATMAN 0x029f4530
extern i32 g_unk029f4530;
// GLOBAL: LEGOBATMAN 0x029f4534
extern void *g_unk029f4534[24];
// GLOBAL: LEGOBATMAN 0x029f45f4
extern i32 g_unk029f45f4;
// GLOBAL: LEGOBATMAN 0x029f45f8
extern int g_unk029f45f8;
// GLOBAL: LEGOBATMAN 0x029f4614
extern i32 g_unk029f4614;
// GLOBAL: LEGOBATMAN 0x029f4618
extern i32 g_unk029f4618;
// GLOBAL: LEGOBATMAN 0x029f4624
extern i32 PCShadowPacketSequence;
// GLOBAL: LEGOBATMAN 0x029f4628
extern f32 g_rndr_29f4628;
// GLOBAL: LEGOBATMAN 0x029f462c
extern f32 g_rndr_29f462c;
// GLOBAL: LEGOBATMAN 0x029f4630
extern i32 PCShadowPacketCount;
// GLOBAL: LEGOBATMAN 0x029f4634
extern i32 g_unk029f4634;
// GLOBAL: LEGOBATMAN 0x029f4638
extern u32 g_unk029f4638;
// GLOBAL: LEGOBATMAN 0x029f463c
extern u32 g_unk029f463c;
// GLOBAL: LEGOBATMAN 0x029f4640
extern i32 numtl_renderplane;
// GLOBAL: LEGOBATMAN 0x029f82b0
extern f32 g_unk029f82b0[16];
// GLOBAL: LEGOBATMAN 0x02a109d4
extern f32 g_unk02a109d4;
// GLOBAL: LEGOBATMAN 0x02a109d8
extern f32 g_unk02a109d8;
// GLOBAL: LEGOBATMAN 0x02a10a20
extern NUMTX debris_box_camera_cache;
// GLOBAL: LEGOBATMAN 0x02a10b60
extern NUMTX g_unk02a10b60;
// GLOBAL: LEGOBATMAN 0x02a10ba0
extern numtx_s NuPortalProjectionInverse;
// GLOBAL: LEGOBATMAN 0x02a10be0
extern numtx_s NuPortalProjectionScratch;

// GLOBAL: LEGOBATMAN 0x009a71a8
i32 g_timeBarEngineColours[10] = {2130706559, 2130738944, 2130739024,
                                  2135981904, 2130706512, 2134917247,
                                  2139029504, 2135949312};
// GLOBAL: LEGOBATMAN 0x009a71d0
i32 g_timeBarDefaultColours[16] = {
    64,         572662336,   17472,      34880,      1140850752, -2013265856,
    1140868160, -2013231040, 4456512,    8912960,    4473920,    8947776,
    1145307200, -2004352960, 1145324608, -2004318144};
// GLOBAL: LEGOBATMAN 0x009a7210
i32 do_InstTree = 1;
// GLOBAL: LEGOBATMAN 0x009a7214
i32 g_unk009a7214 = 1;
// GLOBAL: LEGOBATMAN 0x009a7218
i32 NuPortalDebugDraw = -1;
// GLOBAL: LEGOBATMAN 0x029f3fcc
i32 g_nuTimeBarEnabled = 0;
// GLOBAL: LEGOBATMAN 0x029f3fd0
i32 g_unk029f3fd0 = 0;
// GLOBAL: LEGOBATMAN 0x029f3fd4
i32 g_unk029f3fd4 = 0;
// GLOBAL: LEGOBATMAN 0x029f3fd8
i32 g_unk029f3fd8 = 0;
// GLOBAL: LEGOBATMAN 0x029f3fe4
i32 TreeInitialised = 0;
// GLOBAL: LEGOBATMAN 0x029f3fe8
VisiClip *myvisi = 0;
// GLOBAL: LEGOBATMAN 0x029f3fec
i32 NuPortalDebugEnabled = 0;
// GLOBAL: LEGOBATMAN 0x029f3ff0
NUVEC *NuPortalOverrideCamera = 0;
// GLOBAL: LEGOBATMAN 0x029f3ff4
i32 g_unk029f3ff4 = 0;
// GLOBAL: LEGOBATMAN 0x029f3ff8
i32 g_unk029f3ff8 = 0;
// GLOBAL: LEGOBATMAN 0x029f3ffc
i32 g_unk029f3ffc = 0;
// GLOBAL: LEGOBATMAN 0x029f4000
i32 g_unk029f4000 = 0;
// GLOBAL: LEGOBATMAN 0x029f4004
volatile i32 g_unk029f4004 = 0;
// GLOBAL: LEGOBATMAN 0x029f400c
unsigned char g_unk_029f400c = 0;
// GLOBAL: LEGOBATMAN 0x029f400d
unsigned char g_unk_029f400d = 0;
// GLOBAL: LEGOBATMAN 0x029f4530
i32 g_unk029f4530 = 0;
// GLOBAL: LEGOBATMAN 0x029f4534
void *g_unk029f4534[24] = {0};
// GLOBAL: LEGOBATMAN 0x029f45f4
i32 g_unk029f45f4 = 0;
// GLOBAL: LEGOBATMAN 0x029f45f8
int g_unk029f45f8 = 0;
// GLOBAL: LEGOBATMAN 0x029f4614
i32 g_unk029f4614 = 0;
// GLOBAL: LEGOBATMAN 0x029f4618
i32 g_unk029f4618 = 0;
// GLOBAL: LEGOBATMAN 0x029f4624
i32 PCShadowPacketSequence = 0;
// GLOBAL: LEGOBATMAN 0x029f4628
f32 g_rndr_29f4628 = 0.0f;
// GLOBAL: LEGOBATMAN 0x029f462c
f32 g_rndr_29f462c = 0.0f;
// GLOBAL: LEGOBATMAN 0x029f4630
i32 PCShadowPacketCount = 0;
// GLOBAL: LEGOBATMAN 0x029f4634
i32 g_unk029f4634 = 0;
// GLOBAL: LEGOBATMAN 0x029f4638
u32 g_unk029f4638 = 0;
// GLOBAL: LEGOBATMAN 0x029f463c
u32 g_unk029f463c = 0;
// GLOBAL: LEGOBATMAN 0x029f4640
i32 numtl_renderplane = 0;
// GLOBAL: LEGOBATMAN 0x029f82b0
f32 g_unk029f82b0[16] = {0};
// GLOBAL: LEGOBATMAN 0x02a109d4
f32 g_unk02a109d4 = 0.0f; // saga: PostBlurDirectOutputBias
// GLOBAL: LEGOBATMAN 0x02a109d8
f32 g_unk02a109d8 = 0.0f; // saga: PostBlurDirectInputBias
// GLOBAL: LEGOBATMAN 0x02a10a20
__declspec(align(16)) NUMTX debris_box_camera_cache = {0};
// GLOBAL: LEGOBATMAN 0x02a10b60
__declspec(align(16)) NUMTX g_unk02a10b60 = {0};
// GLOBAL: LEGOBATMAN 0x02a10ba0
__declspec(align(16)) numtx_s NuPortalProjectionInverse = {0};
// GLOBAL: LEGOBATMAN 0x02a10be0
__declspec(align(16)) numtx_s NuPortalProjectionScratch = {0};
