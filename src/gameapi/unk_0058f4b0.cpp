// gameapi/unk_0058f4b0.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include "gameapi_types.h"
#include "rtlhelper_unk.h"
#include <stddef.h>

struct RTL_LIGHT;
struct RTL_SET;
struct Unk58f350Light;
void FUN_0058ba30(RTL_SET *set, VARIPTR *buffer, void *buffer_end);
void rtlFree(RTL_LIGHT *light);

// GLOBAL: LEGOBATMAN 0x00a37420
extern RTL_SET *curr_set;

struct ChainOwnerB;
extern ChainOwnerB *g_unk02a125cc;
extern char Placeable_CurrentLedFile;
f32 g_unk0095e228 = 2.0f;
struct Unk58f350IV3 {
  i32 a, b, c;
};
// GLOBAL: LEGOBATMAN 0x00ad3b60
extern nuvec_s APIObjectZeroMomentumPC;
Unk58f350IV3 g_unk00969610 = {0, 0, 1065353216};
i32 g_unk00a37464;

#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"

struct Unk58f350Light {
  Unk58f350IV3 pos;
  Unk58f350IV3 dir;
  char pad18[0xc];
  nuvec_s colour;
  nuvec_s colour2;
  f32 f3c, f40;
  f32 params[4];
  f32 f54;
  u8 type;
  u8 flags;
  i16 w5a;
  i16 w5c;
  i16 w5e;
  i16 w60;
  char pad62[2];
  f32 f64;
  char pad68[0x79 - 0x68];
  signed char b79, b7a;
  u8 b7b;
  void *chain;
  u8 slot;
  char pad81[0x8c - 0x81 - 0xb + 0xb];
};

struct Unk58f350Set {
  char pad0[4];
  Unk58f350Light lights[128];
};

static inline Unk58f350Light *rtlAlloc(void) {
  i32 i;
  if ((*(RTL_LIGHT **)&curr_set) != NULL) {
    for (i = 0; i < 128; ++i) {
      if (((Unk58f350Set *)(*(RTL_LIGHT **)&curr_set))->lights[i].type == 0) {
        return &((Unk58f350Set *)(*(RTL_LIGHT **)&curr_set))->lights[i];
      }
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0058f350
void *RTLHelper::CreateObject(void *data, i32 index, i32 flags) {
  i32 slot = Placeable_CurrentLedFile;
  if (tables[slot] == 0) {
    tables[slot] =
        g_unk02a125cc->Alloc(0x6fac, 1,
                             (i32) "c:\\tt\\legobatman1_clean\\batman_"
                                   "resub2\\gameapi\\rtl\\rtleditor.cpp",
                             0x16d);
    *(i32 *)(tables[slot] + 0x4f84) = 0;
  }
  (*(RTL_LIGHT **)&curr_set) = (RTL_LIGHT *)tables[slot];
  Unk58f350Light *light = rtlAlloc();
  if (light != NULL) {
    g_unk00a37464 = 0;
    light->pos = (*(Unk58f350IV3 *)&APIObjectZeroMomentumPC);
    light->f3c = g_unk0095e22c;
    light->f40 = g_unk0095e228;
    light->colour.x = 1.0f;
    light->colour.y = 1.0f;
    light->colour.z = 1.0f;
    light->colour2.x = 0.5f;
    light->colour2.y = 0.5f;
    light->colour2.z = 0.5f;
    light->type = 2;
    light->flags &= static_cast<u8>(~1);
    light->w5e = 0;
    light->w60 = 0;
    light->params[0] = 0.1f;
    light->params[1] = 0.1f;
    light->params[2] = 0.1f;
    light->params[3] = 0.1f;
    light->f54 = 0.0f;
    light->w5a = 0;
    light->w5c = 0;
    light->dir = g_unk00969610;
    light->f64 = 0.0f;
    NuVecRotateX((nuvec_s *)&light->dir, (nuvec_s *)&light->dir, light->w5a);
    NuVecRotateY((nuvec_s *)&light->dir, (nuvec_s *)&light->dir, light->w5c);
    light->b79 = -1;
    light->b7a = -1;
    light->b7b = 0;
    light->chain = ((Unk58f350Set *)(*(RTL_LIGHT **)&curr_set))->lights;
    light->slot = Placeable_CurrentLedFile;
  }
  return light;
}

// FUNCTION: LEGOBATMAN 0x0058f4b0
void RTLHelper::DestroyObject(void *object, i32 flags) {
  char c = ((char *)object)[0x80];
  (*(RTL_LIGHT **)&curr_set) = (RTL_LIGHT *)tables[c];
  if ((*(RTL_LIGHT **)&curr_set)) {
    rtlFree((RTL_LIGHT *)object);
  }
}

// FUNCTION: LEGOBATMAN 0x0058f4e0
RTL_SET *RTLHelper::GetIndexedSet(u32 i) {
  if (i <= 31 && tables[i] != 0) {
    (*(RTL_LIGHT **)&curr_set) = (RTL_LIGHT *)tables[i];
    if (GetObjectCount() > 0) {
      // The lookup grid is taken from the table array itself, not tables[i].
      u8 *set = (u8 *)tables;
      u8 *index = set + 0x4f84;
      if (*(i32 *)index == 0) {
        VARIPTR buffer;
        buffer.void_ptr = index;
        FUN_0058ba30((RTL_SET *)set, &buffer, index + 0x2028);
      }
      return (RTL_SET *)tables[i];
    }
  }
  return 0;
}

f32 g_unk0095e22c = 1.0f;
