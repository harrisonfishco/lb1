// gameapi/unk_005f7790.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include <stddef.h>
// TCS layout, from saga-pc legoapi/items/objects/objectsall.h

// TCS layout, from saga-pc legoapi/items/objects/objectsall.h

#include "../nu2api/nucore/common.h"

// GLOBAL: LEGOBATMAN 0x00aca1dc
i32 part_debris_count = 0;
// GLOBAL: LEGOBATMAN 0x00aca1e0
char **PDebNameList = 0;
// GLOBAL: LEGOBATMAN 0x00aca1e4
f32 brickimpactwait = 0.0f;

// FUNCTION: LEGOBATMAN 0x005f7790
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005f7830
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005f7840
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005f7790(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// from saga-pc legoapi/parts.c
// FUNCTION: LEGOBATMAN 0x005f7860
void InitPartTable(char **names) {
  i32 count = 0;
  part_debris_count = count;
  PDebNameList = names;
  if (names != NULL && *names != NULL) {
    while (*names != NULL) {
      names++;
      count++;
    }
    part_debris_count = count;
  }
}

struct Unk005f78a0PartType_s {
  char name[0xb0];
  i8 flag;
  u8 pad[0x198 - 0xb1];
};
struct PARTTYPE_s;
// GLOBAL: LEGOBATMAN 0x00a295b0
extern PARTTYPE_s part_types[128];
i32 PARTLookupTypePageOnly(char *name, i32 page);

// FUNCTION: LEGOBATMAN 0x005f78a0
PARTDEBRISSYS *InitPartDebris(variptr_u *buf, variptr_u *end, i32 capacity,
                              i32 named_count, char **names, i32 page) {
  PARTDEBRISSYS *system;
  i32 i;
  i32 type;
  system = (PARTDEBRISSYS *)((buf->addr + 15) & ~(u32)15);
  buf->addr = ((buf->addr + 15) & ~(u32)15) + sizeof(PARTDEBRISSYS);
  if (system != NULL) {
    memset(system, 0, sizeof(*system));
    system->capacity = capacity;
    system->named_count = named_count;
    system->entries = (PARTDEBRISENTRY *)((buf->addr + 15) & ~(u32)15);
    buf->addr =
        ((buf->addr + 15) & ~(u32)15) + capacity * sizeof(PARTDEBRISENTRY);
    if (system->entries != NULL) {
      memset(system->entries, -1, capacity * sizeof(PARTDEBRISENTRY));
      i = 0;
      if (names != NULL) {
        for (; i < system->named_count; ++i) {
          NuStrCpy(system->entries[i].name, names[i]);
          system->entries[i].id = -1;
          system->entries[i].id =
              PARTLookupTypePageOnly(system->entries[i].name, page);
        }
      }
      for (type = 0; i < system->capacity && type < 128; ++type) {
        system->entries[i].id = -1;
        if (((Unk005f78a0PartType_s *)part_types)[type].flag > 0) {
          NuStrCpy(system->entries[i].name,
                   ((Unk005f78a0PartType_s *)part_types)[type].name);
          system->entries[i].id =
              PARTLookupTypePageOnly(system->entries[i].name, page);
          ++i;
        }
      }
      for (; i < system->capacity; ++i) {
        system->entries[i].id = -1;
      }
      return system;
    }
  }
  return NULL;
}

// from saga-pc legoapi/parts.c
// FUNCTION: LEGOBATMAN 0x005f7a00
i32 FindPartDebris(PARTDEBRISSYS *system, char *name) {
  i32 index;
  if (system != NULL) {
    for (index = system->named_count; index < system->capacity; ++index) {
      if (NuStrICmp(name, system->entries[index].name) == 0) {
        return system->entries[index].id;
      }
    }
  }
  return -1;
}
