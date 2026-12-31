#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nucore/nuapi_unk.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "edtools/edclass_unk.h"
#include "edtools/edref_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "rtlhelper_unk.h"
#include <stdio.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuFdiv(f32 a, f32 b);
static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static void NuVecZeroInline(f32 *v);
#include "../nu2api/numath/nuvec.h"
struct nuvec_s;
void NuRndrSetDirectionalLightsPS(nuvec_s *a0, nuvec_s *a1, nuvec_s *a2,
                                  nuvec_s *a3, nuvec_s *a4, nuvec_s *a5);
void FUN_006eb080(nuvec_s *a0, nuvec_s *a1, nuvec_s *a2, nuvec_s *a3,
                  nuvec_s *a4, nuvec_s *a5);
#include "../nu2api/nu3d/nucamera.h"
#include "../nu2api/nu3d/nulightstate_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nucore/nuthread.h"
#include "../nu2api/numath/nuinline_fn_unk.h"
#include "../nu2api/numath/nuvec4.h"
#include "../nu2api/numath/nuvec_api.h"
#include "../nu2api/numath/nuvecclass_unk.h"
#include "basething_unk.h"
#include "rtl_unk.h"
#include <float.h>
#include <new>
#include <stddef.h>
#include <string.h>

// TCS layout, from saga-pc nu2api/numath/nuvec.h
typedef struct BURN_OUT { // size 0x24
  i32 active;             // 0x00
  NUVEC position;         // 0x04
  f32 threshold;          // 0x10
  f32 intensity;          // 0x14
  f32 flare;              // 0x18
  f32 radius;             // 0x1c
  f32 falloff;            // 0x20
} BURN_OUT;
// TCS layout, from saga-pc legoapi/render/fx/game_deb.h

// TCS layout, from saga-pc legoapi/render/core/rtl.h
typedef struct BURN_SET {          // size 0x564
  BURN_PARAMETERS parameters;      // 0x000
  BURN_PARAMETERS parameters_copy; // 0x054
  i32 overshooting_up;             // 0x0a8
  i32 overshooting_down;           // 0x0ac
  i32 settling;                    // 0x0b0
  i32 snap_next;                   // 0x0b4
  f32 normal_rate;                 // 0x0b8
  f32 overshoot_rate;              // 0x0bc
  f32 overshoot_cutin;             // 0x0c0
  f32 overshoot_amount;            // 0x0c4
  f32 overbright_cap;              // 0x0c8
  f32 overdark_cap;                // 0x0cc
  BURN_OUT burnouts[32];           // 0x0d0
  i32 active_count;                // 0x550
  i32 selected_index;              // 0x554
  f32 default_radius;              // 0x558
  f32 default_falloff;             // 0x55c
  i32 loaded;                      // 0x560
} BURN_SET;
// TCS layout, from saga-pc legoapi/render/core/rtl.h
typedef struct rtl_fog_migration_s { // size 0x4c
  f32 start;                         // 0x00
  f32 end;                           // 0x04

  union { // size 0x4
    u32 colour;
    u8 colour_bytes[4]; /* r, g, b and the fog alpha (against 128) */
  }; // 0x08

  i32 low_quality_density; // 0x0c

  union { // size 0x4
    u32 low_quality_colour;
    u8 low_quality_colour_bytes[4]; /* r, g, b and the haze density (against
                                       128) */
  }; // 0x10

  i32 type;                // 0x14
  u8 depth_of_field_fstop; // 0x18
  u8 unknown_19[3];        // 0x19
  f32 radius;              // 0x1c
  NUVEC position;          // 0x20
  f32 density;             // 0x2c
  f32 start_psp;           // 0x30
  f32 end_psp;             // 0x34
  i16 led_file;
  /* Placeable::CurrentLedFile when the editor creates it */ // 0x38
  u8 unknown_3a[2];                                          // 0x3a
  f32 density_wii;                                           // 0x3c
  u8 unknown_40[0xc];                                        // 0x40
} RTL_FOG_MIGRATION;
// TCS layout, from saga-pc legoapi/render/core/rtl.h
typedef struct RTL_SET { // size 0x4f84
  u32 header;            // 0x0000

  union { // size 0x4600
    RTL_LIGHT lights[128];

    /* Version 2 and 3 files kept their fog table in the light slots from 64
     * onwards. */
    struct {                            // size 0x2c80
      RTL_LIGHT low_lights[64];         // 0x0004
      RTL_FOG_MIGRATION legacy_fog[32]; // 0x2304
    };
  }; // 0x0004

  RTL_FOG_MIGRATION fog[32]; // 0x4604
} RTL_SET;
typedef struct nulnkhdr_s { // size 0x10
  struct nulsthdr_s *owner; // 0x0
  struct nulnkhdr_s *next;  // 0x4
  struct nulnkhdr_s *prev;  // 0x8
  u16 id;                   // 0xc
  u16 is_used : 1;          // 0xe:0
} NULNKHDR;
struct nulsthdr_s {       // size 0x20
  NULNKHDR *free;         // 0x00
  NULNKHDR *free_tail;    // 0x04
  NULNKHDR *head;         // 0x08
  NULNKHDR *tail;         // 0x0c
  u16 element_count;      // 0x10
  u16 element_size;       // 0x12
  u16 element_size_total; // 0x14
  i16 used_count;         // 0x16
  u32 safe_thread;        // 0x18
  u16 padding[2];         // 0x1c
};
struct RtlGridView {
  i32 enabled; // 0x00
  u32 pad04[2];
  i32 width;    // 0x0c
  i32 depth;    // 0x10
  f32 scale;    // 0x14
  f32 offset_x; // 0x18
  f32 offset_z; // 0x1c
  i8 **cells;   // 0x20
};
struct RtlModifierValue {
  f32 value;
  char *name;
};

f32 g_unk0095e224 = 0.25f;
// gameapi/, file unknown (between terrain.c and rtleditor.cpp by link order).

int g_unk_0095e230 = 1;
i32 g_unk0095e234 = 7;
f32 g_unk0095e238 = 2.0f;
static NUVEC g_unk0095e23c = {0.1f, 0.1f, 0.1f};
static u16 rtl_uid_unk = 1;
RtlModifierValue g_unk0095e250 = {1.0f, "default"};
f32 *modifiers = &g_unk0095e250.value;
char **modifier_names = &g_unk0095e250.name;
i32 modifier_cnt = 1;
char *g_unk0095e268[16] = {"ID 0",  "ID 1",  "ID 2",  "ID 3", "ID 4",  "ID 5",
                           "ID 6",  "ID 7",  "ID 8",  "ID 9", "ID 10", "ID 11",
                           "ID 12", "ID 13", "ID 14", "ID 15"};
char *g_unk0095e2a8[16] = {"NO ID", "ID 1",  "ID 2",  "ID 3", "ID 4",  "ID 5",
                           "ID 6",  "ID 7",  "ID 8",  "ID 9", "ID 10", "ID 11",
                           "ID 12", "ID 13", "ID 14", "ID 15"};
f32 rtlwob = 0.05f;
f32 rtltimer1adv = 2500.0f;
RTLHelper theRTLHelper;
FogHelper theFogHelper;
RTL_SET *curr_set = 0;
BURN_SET *edrtl_edit_burnset = 0;
i32 g_unk00a37464 = 0;
struct nulsthdr_s *rtl_dynamic_pool = 0;
int rtl_dynamic_max = 0;
static int rtl_dynamic_cnt = 0;
i32 g_unk00a3747c = 0;
f32 g_unk00a37484 = 0.0f;
i32 rtl_light_mask = 0;
i32 g_unk00a3748c = 0; // point and spot tables in use
i32 rtltimer1 = 0;
static RtlGridView *dbg_rtlindex = 0;

extern PcGlobalLightingState PCGlobalLightingState;
extern nuvec_s g_unk029f1b94;
extern nuvec_s g_unk029f1ba0;
extern nuvec_s g_unk029f1bac;
extern nuvec_s g_unk029f1bb8;
extern nuvec_s g_unk029f1bc4;
extern nuvec_s g_unk029f1bd0;

static void FUN_00588d90(nuvec_s *q0, nuvec_s *q1, nuvec_s *q2, nuvec_s *q3,
                         nuvec_s *q4, nuvec_s *q5) {
  PCGlobalLightingState.direction[0] = *q0;
  PCGlobalLightingState.direction[1] = *q2;
  PCGlobalLightingState.direction[2] = *q4;
  PCGlobalLightingState.intensity[0] = *q1;
  PCGlobalLightingState.intensity[1] = *q3;
  PCGlobalLightingState.intensity[2] = *q5;
  NuRndrSetDirectionalLightsPS(q0, q1, q2, q3, q4, q5);
}

static void FUN_00588e50(nuvec_s *q0, nuvec_s *q1, nuvec_s *q2, nuvec_s *q3,
                         nuvec_s *q4, nuvec_s *q5) {
  g_unk029f1b94 = *q0;
  g_unk029f1ba0 = *q2;
  g_unk029f1bac = *q4;
  g_unk029f1bb8 = *q1;
  g_unk029f1bc4 = *q3;
  g_unk029f1bd0 = *q5;
  FUN_006eb080(q0, q1, q2, q3, q4, q5);
}

extern i32 NuRndrSetSpecularLightPS(const NUVEC *direction,
                                    const NUVEC4 *intensity);
void NuRndrSetAmbientLightPS(NUVEC *colour);

static __declspec(noinline) i32 FUN_00588f10(nuvec_s *colour) {
  PCGlobalLightingState.ambient = *colour;
  return ((i32 (*)(NUVEC *))NuRndrSetAmbientLightPS)(colour);
}

extern NUVEC g_unk029f1bdc;
extern i32 g_unk029f1be8;
extern NUVEC4 g_unk029f1bec;
extern i32 g_unk029f1bfc;

static void FUN_00588f40(const NUVEC *direction, const NUVEC4 *intensity) {
  if (direction != NULL) {
    g_unk029f1bdc = *direction;
    g_unk029f1be8 = 0;
  } else {
    g_unk029f1be8 = 1;
  }
  if (intensity != NULL) {
    g_unk029f1bec = *intensity;
    g_unk029f1bfc = 1;
  } else {
    g_unk029f1bfc = 0;
  }
  NuRndrSetSpecularLightPS(direction, intensity);
}
static void NuVec4Copy(f32 *dst, f32 *src);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static void NuMtxCopyInline(f32 *dst, f32 *src);
static void NuMtxSetTransInline(f32 *m, f32 *v);

struct Unk005890d0 {
  char *Get(i32 index);
  i32 Unk_005890e0(i32 count);
  i32 Unk_00589100(i32 count);
};

char *Unk005890d0::Get(i32 index) { return (char *)this + index * 16; }

i32 Unk005890d0::Unk_005890e0(i32 count) {
  return (count - 1 > 0 ? count - 1 : 0) / 32;
}

i32 Unk005890d0::Unk_00589100(i32 count) {
  return ((count - 1 > 0 ? count - 1 : 0) / 32 + 1) * 32;
}

struct nulsthdr_s;
struct nulnkhdr_s;
struct nulstnode_s;

struct nulstnode_s *NuLstGetByIdx(struct nulst_s *list, int index);
void NuLstFree(nulstnode_s *node);

struct RTL_FOG_VIEW {
  u8 pad00[8];
  union {
    u8 colour_bytes[4]; // 0x08
    u32 colour;
  };
  i32 low_quality_density; // 0x0c
  union {
    u8 low_quality_colour_bytes[4]; // 0x10
    u32 low_quality_colour;
  };
  u8 pad14[4];
  u8 depth_of_field_fstop; // 0x18
  u8 pad19[7];
  nuvec_s position; // 0x20
};

struct EdRefFog : EdRef {
  EdRefFog(char *type_name, char *member_name, i32 offset, i32 member_size,
           i32 member_attributes, EdControl *control);
  virtual void GetMemberData(void *object, i32 type, void *data, i32 size);
  virtual void SetMemberData(void *object, i32 type, void *data, i32 size,
                             i16 *changed);
};

struct RTL_LIGHT_VIEW {
  nuvec_s position;
  nuvec_s direction;
  char pad18[0x24];
  f32 inner_radius;
  f32 outer_radius;
  char pad44[0x14];
  u8 type;
  u8 flag_disabled : 1;
  u8 flag_shadow : 1;
  u8 flag_specular : 1;
  u8 flag_extra : 1;
  char pad5a[4];
  i16 association_mask;
  i16 exclusion_mask;
  char pad62[6];
  u16 user_id;
  char pad6a[0xe];
  u8 group_id;
  char pad79[2];
  i8 modifier;
};

struct EdRefRTL : EdRef {
  EdRefRTL(char *type_name, char *member_name, i32 offset, i32 member_size,
           i32 member_attributes, EdControl *control);
  virtual void GetMemberData(void *object, i32 type, void *data, i32 size);
  virtual void SetMemberData(void *object, i32 type, void *data, i32 size,
                             i16 *changed);
};

char *MemoryManager::AllocMem(u32 size, i32 align, i32 clear) {
  char *memory = NULL;
  if (size < buffer_end->addr - buffer->addr) {
    buffer->addr = (buffer->addr + align - 1) & ~(align - 1);
    memory = (char *)buffer->addr;
    buffer->addr += size;
    if (clear) {
      memset(memory, 0, size);
    }
    used += size;
    remaining -= size;
    last = *buffer;
  }
  return memory;
}

char *MemoryManager::_AllocMem(u32 size, i32 align, i32 clear) {
  i32 last = (i32)size - 1 > 0 ? (i32)size - 1 : 0;
  i32 total = (TrashSize() + (last / 32 + 1) * 16) * 2 + HeaderSize();
  char *memory = AllocMem(total, align, clear);
  NuMemCpy(memory + HeaderSize(), "BAADFOODBAADFOOD", TrashSize());
  NuMemCpy(memory + total - TrashSize(), "BAADFOODBAADFOOD", TrashSize());
  return memory + TrashSize() + HeaderSize();
}

char *MemoryManager::_AllocPool(u32 size, i32 clear, const char *name,
                                i32 line) {
  i32 last = size - 1;
  i32 rounded = ((last > 0 ? last : 0) / 32 + 1) * 32;
  i32 index = (rounded - 1 > 0 ? rounded - 1 : 0) / 32;
  char *memory;
  if (index < POOLS && (memory = (char *)pools[index]) != NULL) {
    pools[index] = ((PoolBlock *)memory)->next;
    pool_blocks--;
    pool_counts[index]--;
  } else {
    memory = NULL;
    if (free_list != NULL && rounded <= largest_free) {
      memory = RemFreeMemory(rounded);
    }
  }
  if (memory == NULL) {
    memory = _AllocMem(rounded, 16, 1);
    Defrag(pool_blocks);
  }
  if (memory != NULL) {
    AddHeader(memory, rounded, name, line);
    if (clear) {
      memset(memory, 0, rounded);
    }
  }
  return memory;
}

struct Unk005896b0 : EdClassInterface {
  virtual ~Unk005896b0();
};

// Both are inline in edclass_unk.h.

void EdClassInterface::DefunctObject(void *object) {}

void EdClassInterface::ReviveObject(void *object) {}

void EdClassInterface::SetObjectGuid(void *object, i32 guid) {}

i32 EdClassInterface::v10(i32 a) { return 0; }

i32 EdClassInterface::v11(i32 a, i32 b, i32 c) { return 0; }

void EdClassInterface::v12(i32 a, i32 b) {}

void EdClassInterface::v13(i32 a, i32 b) {}

void EdClassInterface::v14(i32 a, i32 b) {}

void EdClassInterface::v15() {}

void EdClassInterface::v16() {}

void EdClassInterface::v17() {}

void EdClassInterface::v18() {}

void EdClassInterface::LoadLevel(u32 slot) {}

void EdClassInterface::ClearLevel(i32 level) {}

void EdClassInterface::Unk54(i32 a, i32 b) {}

void EdClassInterface::Unk58(i32 a, i32 b) {}

void EdClassInterface::GeneratePoints(i32 a, i32 b) {}

void EdClassInterface::v24() {}

void EdClassInterface::v25() {}

void EdClassInterface::SerialiseObject(EdStream &stream, void *object) {}

i32 EdClassInterface::v29(i32 a) { return 0; }

void EdClassInterface::v30() {}

void ChainPush(void *p) { g_unk02a125cc->FreePool(p, 0x40, false); }

i32 Unk_005895d0(void) { return 0; }

i32 Unk_005895e0(void) { return 0; }

i32 Unk_005895f0(void) { return 0; }

i32 Unk_00589600(void) { return 0; }

i32 Unk_00589610(void) { return 0; }

i32 Unk_00589620(void) { return 0; }

i32 Unk_00589630(void) { return 0; }

i32 Unk_00589640(void) { return 0; }

i32 Unk_00589650(void) { return 0; }

i32 Unk_00589660(void) { return 0; }

RTLHelper::RTLHelper() { memset(tables, 0, sizeof(tables)); }

void RTLHelper::v15() {}

Unk005896b0::~Unk005896b0() {}

FogHelper::FogHelper() {}

struct Unk005896d0 : EdClassInterface {
  virtual ~Unk005896d0();
};

Unk005896d0::~Unk005896d0() {}

EdRefRTL::EdRefRTL(char *type_name, char *member_name, i32 offset,
                   i32 member_size, i32 member_attributes, EdControl *control)
    : EdRef(type_name, member_name, offset, member_size, member_attributes,
            control, 0) {}

void EdRefRTL::SetMemberData(void *object, i32 requested_type, void *data, i32,
                             i16 *) {
  RTL_LIGHT_VIEW *light = static_cast<RTL_LIGHT_VIEW *>(object);
  f32 radius;
  CheckType(requested_type);
  switch (member_offset) {
  case 0x80000003: {
    f32 *matrix = static_cast<f32 *>(data);
    light->position = *(reinterpret_cast<nuvec_s *>(matrix + 12));
    light->direction = *(reinterpret_cast<nuvec_s *>(matrix + 8));
    break;
  }
  case 0x80000004:
    light->type = *static_cast<u8 *>(data);
    break;
  case 0x80000005:
    light->flag_disabled = *static_cast<u8 *>(data);
    break;
  case 0x80000006:
    light->flag_shadow = *static_cast<u8 *>(data);
    break;
  case 0x80000007:
    light->flag_specular = *static_cast<u8 *>(data);
    break;
  case 0x80000008:
    light->flag_extra = *static_cast<u8 *>(data);
    if (*static_cast<i32 *>(data) != 0) {
      light->flag_specular = 1;
    }
    break;
  case 0x80000009:
    if (*static_cast<f32 *>(data) < static_cast<f64>(0.1f)) {
      *static_cast<f32 *>(data) = 0.1f;
    }
    radius = *static_cast<f32 *>(data);
    light->inner_radius = radius;
    if (light->outer_radius < radius) {
      light->outer_radius = radius;
    }
    break;
  case 0x8000000a:
    if (*static_cast<f32 *>(data) < static_cast<f64>(0.1f)) {
      *static_cast<f32 *>(data) = 0.1f;
    }
    radius = *static_cast<f32 *>(data);
    light->outer_radius = radius;
    if (light->inner_radius > radius) {
      light->inner_radius = radius;
    }
    break;
  case 0x8000000b:
    light->association_mask = *static_cast<i16 *>(data);
    light->exclusion_mask &= ~light->association_mask;
    break;
  case 0x8000000c:
    light->exclusion_mask = *static_cast<i16 *>(data);
    light->association_mask &= ~light->exclusion_mask;
    break;
  case 0x8000000d:
    light->user_id = *static_cast<u16 *>(data);
    break;
  case 0x8000000e:
    light->group_id = *static_cast<u8 *>(data);
    break;
  case 0x8000000f:
    light->modifier = *static_cast<i8 *>(data);
    break;
  }
}

struct EdRegistry;
extern EdRegistry theRegistry;
struct EdClassInterface;
struct EdRegistry {
  u32 *AddTable1cEntry(u32 a, u32 *prev, u32 b, char *name);
  void DestroyObject(EdClassInterface *object_interface, void *object,
                     i32 index, i32 flags);
};
struct EdClass {
  void AddType(EdRef *member);
};

void __fastcall FUN_00589920(u32 *prev) {
  EdClass *table =
      (EdClass *)(&theRegistry)
          ->AddTable1cEntry((u32) "Light", prev, 0x8400000, "_rtl");
  table->AddType(
      new EdRefRTL("String", "Name", 0x80000002, 0x40, 0x10000002, 0));
  table->AddType(new EdRef("Char", "LEDFile", 0x80, 0, 0x10000100, 0, 0));
  table->AddType(new EdRef("Char", "Platform", 0x81, 0, 0x200, 0, 0));
  table->AddType(new EdRefRTL("Int", "Type", 0x80000004, 0, 0, 0));
  table->AddType(new EdRef("Colour3", "Hi Col", 0x24, 0, 0, 0, 0));
  table->AddType(new EdRef("Colour3", "Lo Col", 0x30, 0, 0, 0, 0));
  table->AddType(new EdRef("Float", "Multiplier", 0x6c, 0, 0, 0, 0));
  table->AddType(new EdRef("Float", "High Time", 0x44, 0, 0, 0, 0));
  table->AddType(new EdRef("Float", "High Rand", 0x48, 0, 0, 0, 0));
  table->AddType(new EdRef("Float", "Low Time", 0x4c, 0, 0, 0, 0));
  table->AddType(new EdRef("Float", "Low Rand", 0x50, 0, 0, 0, 0));
  table->AddType(new EdRefRTL("VuMtx", "Pos/Rot", 0x80000003, 0, 0x18, 0));
  table->AddType(new EdRefRTL("Float", "Inner", 0x80000009, 0, 0, 0));
  table->AddType(new EdRefRTL("Float", "Outer", 0x8000000a, 0, 0, 0));
  table->AddType(new EdRefRTL("Int", "Associate IDs", 0x8000000b, 0, 0, 0));
  table->AddType(new EdRefRTL("Int", "Exclude IDs", 0x8000000c, 0, 0, 0));
  table->AddType(new EdRefRTL("Int", "User ID", 0x8000000d, 0, 0, 0));
  table->AddType(new EdRefRTL("Int", "Group ID", 0x8000000e, 0, 0, 0));
  table->AddType(new EdRefRTL("Int", "Modifier Id", 0x8000000f, 0, 0, 0));
  table->AddType(new EdRefRTL("Int", "Cast Shadows", 0x80000006, 0, 0, 0));
  table->AddType(new EdRefRTL("Int", "Specular", 0x80000007, 0, 0, 0));
  table->AddType(new EdRefRTL("Int", "Specular Only", 0x80000008, 0, 0, 0));
  table->AddType(new EdRef("Float", "Spot Cosine", 0x84, 0, 0, 0, 0));
}

char *RTLHelper::Get(i32 i) {
  if (tables[i] == 0) {
    tables[i] = g_unk02a125cc->_AllocPool(
        0x6fac, 1, SOURCE_DIR "\\gameapi\\rtl\\rtleditor.cpp", 0x16d);
    *(i32 *)(tables[i] + 0x4f84) = 0;
  }
  return tables[i];
}

void RTLHelper::Free(i32 i) {
  if (tables[i] != 0) {
    g_unk02a125cc->FreePool(tables[i], 0x6fac, false);
    tables[i] = 0;
  }
}

void RTLHelper::ClearScene() {
  for (i32 i = 0; i < 0x20; i++) {
    if (tables[i] != 0) {
      g_unk02a125cc->FreePool(tables[i], 0x6fac, false);
      tables[i] = 0;
    }
  }
}

i32 RTLHelper::GetObjectCount() {
  i32 n = 0;
  for (i32 i = 0; i < 0x20; i++) {
    char *p = tables[i];
    if (p) {
      p += 0xe8;
      for (i32 j = 0; j < 0x80; j++) {
        if (p[-0x8c])
          n++;
        p += 0x8c;
      }
    }
  }
  return n;
}

void *RTLHelper::GetNextObject(void *current) {
  char *prev = (char *)current;
  if (!prev) {
    for (i32 i = 0; i < 0x20; i++) {
      char *t = tables[i];
      if (t) {
        for (i32 j = 0; j < 0x80; j++) {
          if (t[0x5c + j * 0x8c])
            return t + j * 0x8c + 4;
        }
      }
    }
    return 0;
  }
  i32 i = *(signed char *)(prev + 0x80);
  if (!tables[*(signed char *)(prev + 0x80)])
    return 0;
  char **p = &tables[i];
  char *t = *p;
  if (!t)
    return 0;
  i32 j = (prev - t - 4) / 0x8c + 1;
  for (; i < 0x20; i++, p++, j = 0) {
    t = *p;
    if (t) {
      for (; j < 0x80; j++) {
        if (t[0x5c + j * 0x8c])
          return t + j * 0x8c + 4;
      }
    }
  }
  return 0;
}

void RTLHelper::ClearLevel(i32 level) {
  char *p = tables[level];
  if (p != 0) {
    i32 j = 0;
    char *a = p + 4;
    i32 *b = (i32 *)(p + 0x5c);
    for (; j < 0x80; j++, b = (i32 *)((char *)b + 0x8c), a += 0x8c) {
      if (*(char *)b != 0) {
        theRegistry.DestroyObject(&theRTLHelper, a, 0, 0);
        j--;
        b = (i32 *)((char *)b - 0x8c);
        a -= 0x8c;
      }
    }
  }
}

void RTLHelper::Unk58(i32 a, i32 b) {}

void RTLHelper::GeneratePoints(i32 a, i32 b) {}

void RTLHelper::v24() {}

void RTLHelper::v25() {}

EdRefFog::EdRefFog(char *type_name, char *member_name, i32 offset,
                   i32 member_size, i32 member_attributes, EdControl *control)
    : EdRef(type_name, member_name, offset, member_size, member_attributes,
            control, 0) {}
extern "C" int sprintf(char *dst, const char *fmt, ...);

void EdRefFog::GetMemberData(void *object, i32 requested_type, void *data,
                             i32) {
  RTL_FOG_VIEW *fog = static_cast<RTL_FOG_VIEW *>(object);
  CheckType(requested_type);
  switch (member_offset) {
  case 0x80000002:
    sprintf(static_cast<char *>(data), "Fog%d", ((i32)fog >> 6) & 0xfff);
    break;
  case 0x80000003: {
    f32 *colour = static_cast<f32 *>(data);
    u8 *bytes = fog->colour_bytes;
    f32 channel;
    channel = bytes[0];
    colour[0] = channel * (1.0f / 255.0f);
    channel = bytes[1];
    colour[1] = channel * (1.0f / 255.0f);
    channel = bytes[2];
    colour[2] = channel * (1.0f / 255.0f);
    break;
  }
  case 0x80000004:
    *static_cast<f32 *>(data) = fog->colour_bytes[3] * (1.0f / 128.0f);
    break;
  case 0x80000005: {
    f32 *colour = static_cast<f32 *>(data);
    u8 *bytes = fog->low_quality_colour_bytes;
    f32 channel;
    channel = bytes[0];
    colour[0] = channel * (1.0f / 255.0f);
    channel = bytes[1];
    colour[1] = channel * (1.0f / 255.0f);
    channel = bytes[2];
    colour[2] = channel * (1.0f / 255.0f);
    break;
  }
  case 0x80000006:
    *static_cast<f32 *>(data) =
        fog->low_quality_colour_bytes[3] * (1.0f / 128.0f);
    break;
  case 0x80000007:
    *static_cast<f32 *>(data) = fog->low_quality_density * (1.0f / 128.0f);
    break;
  case 0x80000008:
    *static_cast<f32 *>(data) = fog->depth_of_field_fstop * 0.1f;
    break;
  case 0x80000009: {
    (*(static_cast<nuvec_s *>(data))) = fog->position;
    break;
  }
  }
}

void EdRefFog::SetMemberData(void *object, i32 requested_type, void *data, i32,
                             i16 *) {
  RTL_FOG_VIEW *fog = static_cast<RTL_FOG_VIEW *>(object);
  CheckType(requested_type);
  switch (member_offset) {
  case 0x80000003: {
    f32 *colour = static_cast<f32 *>(data);
    fog->colour = (fog->colour & 0xff000000) |
                  (((static_cast<u32>(colour[2] * 255.0f) & 0xff) << 8 |
                    (static_cast<u32>(colour[1] * 255.0f) & 0xff))
                   << 8) |
                  (static_cast<u32>(colour[0] * 255.0f) & 0xff);
    break;
  }
  case 0x80000004:
    fog->colour_bytes[3] = 0;
    fog->colour |= static_cast<u32>(*static_cast<f32 *>(data) * 128.0f) << 24;
    break;
  case 0x80000005: {
    f32 *colour = static_cast<f32 *>(data);
    fog->low_quality_colour =
        (fog->low_quality_colour & 0xff000000) |
        (((static_cast<u32>(colour[2] * 255.0f) & 0xff) << 8 |
          (static_cast<u32>(colour[1] * 255.0f) & 0xff))
         << 8) |
        (static_cast<u32>(colour[0] * 255.0f) & 0xff);
    break;
  }
  case 0x80000006:
    fog->low_quality_colour_bytes[3] = 0;
    fog->low_quality_colour |=
        static_cast<u32>(*static_cast<f32 *>(data) * 128.0f) << 24;
    break;
  case 0x80000007:
    fog->low_quality_density =
        static_cast<i32>(*static_cast<f32 *>(data) * 128.0f);
    break;
  case 0x80000008:
    fog->depth_of_field_fstop =
        static_cast<u8>(*static_cast<f32 *>(data) * 10.0f);
    break;
  case 0x80000009:
    fog->position = *(static_cast<nuvec_s *>(data));
    break;
  }
}

void __fastcall FUN_0058a880(u32 *prev) {
  EdClass *table = (EdClass *)(&theRegistry)
                       ->AddTable1cEntry((u32) "Fog", prev, 0x8400000, "_rtl");
  table->AddType(
      new EdRefFog("String", "Name", 0x80000002, 0x40, 0x10000002, 0));
  table->AddType(new EdRef("Char", "LEDFile", 0x38, 0, 0x10000100, 0, 0));
  table->AddType(new EdRef("Char", "Platform", 0x39, 0, 0x200, 0, 0));
  table->AddType(new EdRefFog("Colour3", "Fog Colour", 0x80000003, 0, 0, 0));
  table->AddType(
      new EdRefFog("Float", "Fog Alpha", 0x80000004, 0, 0x10000000, 0));
  table->AddType(new EdRef("Float", "Fog Density", 0x2c, 0, 0, 0, 0));
  table->AddType(new EdRef("Float", "Fog Start", 0, 0, 0, 0, 0));
  table->AddType(new EdRef("Float", "Fog End", 4, 0, 0, 0, 0));
  table->AddType(new EdRefFog("Colour3", "Haze Colour", 0x80000005, 0, 0, 0));
  table->AddType(
      new EdRefFog("Float", "Haze Density", 0x80000006, 0, 0x10000000, 0));
  table->AddType(new EdRefFog("Float", "Blur Density", 0x80000007, 0, 0, 0));
  table->AddType(new EdRefFog("Float", "DOF F-Stop", 0x80000008, 0, 0, 0));
  table->AddType(new EdRef("Float", "Range", 0x1c, 0, 0, 0, 0));
  table->AddType(new EdRefFog("VuVec", "Position", 0x80000009, 0, 8, 0));
}

void FogHelper::ClearScene() {}

i32 FogHelper::GetObjectCount() {
  i32 n = 0;
  i32 i;
  for (i = 0; i < 32; i++) {
    char *p = theRTLHelper.tables[i];
    if (p != 0) {
      i32 j;
      char *q = p + 0x4664;
      for (j = 0; j < 32; j++) {
        if (*(i32 *)(q - 0x4c) != 0)
          n++;
        q += 0x4c;
      }
    }
  }
  return n;
}

void *FogHelper::GetNextObject(void *current) {
  char *item = (char *)current;
  i32 i;
  i32 j;
  if (item == 0) {
    for (i = 0; i < 32; i++) {
      char *p = theRTLHelper.tables[i];
      if (p != 0) {
        for (j = 0; j < 32; j++) {
          if (*(i32 *)(p + 0x4618 + j * 0x4c) != 0)
            return p + 0x4604 + j * 0x4c;
        }
      }
    }
    return 0;
  }
  {
    if (theRTLHelper.tables[item[0x38]] == 0)
      return 0;
    i = item[0x38];
    char *p = theRTLHelper.tables[i];
    if (p == 0)
      return 0;
    j = (item - p - 0x4604) / 0x4c + 1;
    for (; i < 32; i++) {
      p = theRTLHelper.tables[i];
      if (p != 0) {
        for (; j < 32; j++) {
          if (*(i32 *)(p + 0x4618 + j * 0x4c) != 0)
            return p + 0x4604 + j * 0x4c;
        }
      }
      j = 0;
    }
    return 0;
  }
}

void FogHelper::ClearLevel(i32 level) {
  char *p = theRTLHelper.tables[level];
  if (p != 0) {
    i32 j = 0;
    char *a = p + 0x4604;
    i32 *b = (i32 *)(p + 0x4618);
    for (; j < 32; j++, b = (i32 *)((char *)b + 0x4c), a += 0x4c) {
      if (*b != 0) {
        theRegistry.DestroyObject(&theFogHelper, a, 0, 0);
        j--;
        b = (i32 *)((char *)b - 0x4c);
        a -= 0x4c;
      }
    }
  }
}

// from saga-pc gameapi/rtl.cpp
void edrtlInitBurnset(BURN_SET *set) {
  i32 i;
  set->parameters.enabled = 1;
  set->parameters.start_angle = 0.0f;
  set->parameters.min_intensity = 0.0f;
  set->parameters.end_angle = 180.0f;
  set->parameters.max_intensity = 1.0f;
  set->parameters.intensity = 0.0f;
  set->parameters.intensity_mode = 0;
  set->parameters.dispersion = 0.0f;
  set->parameters.fragment_glow = 4.0f;
  set->parameters.threshold = 0.0f;
  set->parameters.source_available = 0;
  set->parameters.source_direction_x = 0.577f;
  set->parameters.source_direction_y = 0.577f;
  set->parameters.source_direction_z = 0.577f;
  set->parameters.source_inner_radius = 0.0f;
  set->parameters.source_inner_intensity = 1.0f;
  set->parameters.source_outer_radius = 180.0f;
  set->parameters.source_outer_intensity = 0.0f;
  set->parameters.source_falloff_power = 1.0f;
  set->parameters.source_fade_start = 0.0f;
  set->parameters.source_fade_end = 0.0f;
  set->parameters_copy = set->parameters;
  set->overshooting_up = 0;
  set->overshooting_down = 0;
  set->settling = 0;
  set->snap_next = 1;
  set->normal_rate = 1.0f;
  set->overshoot_rate = 4.0f;
  set->overshoot_cutin = 0.2f;
  set->overshoot_amount = 0.5f;
  set->overbright_cap = 1.9f;
  set->overdark_cap = 0.0f;
  set->active_count = 0;
  set->selected_index = -1;
  set->default_radius = 1.0f;
  set->default_falloff = 0.2f;
  set->loaded = 0;
  for (i = 0; i < 32; ++i) {
    set->burnouts[i].active = 0;
  }
}

// from saga-pc gameapi/rtl.cpp
void rtlSetAssocName(i32 index, char *name) {
  if (index < 16) {
    g_unk0095e268[index] = name;
  }
}

void rtlSetUserIdName(i32 index, char *name) {
  if (index < 16 && index > 0) {
    g_unk0095e2a8[index] = name;
  }
}

struct RtlDirectionEntry { // size 0x8c
  u8 pad00[0x5c];
  u8 active; // 0x5c
  u8 pad5d[0x0f];
  u16 user_id; // 0x6c
  u8 pad6e[0x1e];
};

extern "C" i32 rtlFindByUserId(RtlDirectionEntry *entries, u32 user_id) {
  if (entries != NULL) {
    for (i32 i = 0; i < 0x80; i++) {
      if (entries[i].active != 0 && entries[i].user_id == user_id) {
        return i;
      }
    }
  }
  return -1;
}

extern "C" i32 rtlGetDirection(RtlDirectionEntry *entries, u32 index,
                               void **out) {
  if (entries != NULL && out != NULL && index <= 0x80) {
    *out = (u8 *)&entries[index] + 0x10;
    return 1;
  }
  return 0;
}

struct RtlDynLightUnk {
  f32 px, py, pz;
  f32 dx, dy, dz;
  char pad0[0x24 - 0x18];
  f32 c0, c1, c2;
  f32 s0, s1, s2;
  f32 inner, outer;
  f32 p0, p1, p2, p3;
  f32 phase;
  u8 type;
  u8 flags;
  i16 pitch;
  i16 yaw;
  i16 assoc;
  i16 excl;
  f32 blend;
  char pad1[2];
  i16 uid;
  f32 intensity;
  char pad2[0x79 - 0x70];
  i8 prev;
  i8 next;
  u8 modifier;
  void *chain;
  char pad3[0x82 - 0x80];
  i16 w82;
  f32 f84;
  i16 w88;
};
nulstnode_s *NuLstAllocTail(struct nulst_s *list);

int rtlDynamicAlloc(void) {
  RtlDynLightUnk *light;
  if (rtl_dynamic_pool == 0) {
    return -1;
  }
  light = (RtlDynLightUnk *)NuLstAllocTail((struct nulst_s *)rtl_dynamic_pool);
  if (light != 0) {
    light->px = light->py = light->pz = 0.0f;
    light->inner = 1.0f;
    light->outer = 2.0f;
    light->c0 = 1.0f;
    light->c1 = 1.0f;
    light->c2 = 1.0f;
    light->s0 = 0.5f;
    light->s1 = 0.5f;
    light->s2 = 0.5f;
    light->type = 2;
    light->flags &= 0xfe;
    light->assoc = 0;
    light->excl = 0;
    light->p0 = 0.1f;
    light->p1 = 0.1f;
    light->p2 = 0.1f;
    light->p3 = 0.1f;
    light->phase = 0.0f;
    light->pitch = 0;
    light->yaw = 0;
    light->dx = 0.0f;
    light->dy = 0.0f;
    light->dz = 1.0f;
    light->blend = 0.0f;
    light->intensity = 1.0f;
    light->f84 = 0.5f;
    light->next = -1;
    light->prev = -1;
    light->modifier = 0;
    light->chain = 0;
    light->w82 = 0;
    light->w88 = 0;
    NuVecRotateX((NUVEC *)&light->dx, (NUVEC *)&light->dx, light->pitch);
    NuVecRotateY((NUVEC *)&light->dx, (NUVEC *)&light->dx, light->yaw);
    light->uid = rtl_uid_unk;
    if ((rtl_uid_unk = rtl_uid_unk + 1) == 0) {
      rtl_uid_unk = 1;
    }
    ++rtl_dynamic_cnt;
    return ((u16 *)light)[-2];
  }
  return -1;
}

// from saga legoapi/render/core/rtl.c
extern "C" void rtlDynamicFree(int id) {
  if (rtl_dynamic_pool != 0 && id >= 0 && id < rtl_dynamic_max) {
    struct nulnkhdr_s *light = (struct nulnkhdr_s *)NuLstGetByIdx(
        (struct nulst_s *)rtl_dynamic_pool, id);
    if (light != 0) {
      NuLstFree((nulstnode_s *)light);
      --rtl_dynamic_cnt;
    }
  }
}

struct RtlDirectionEntry;
extern "C" i32 rtlFindByUserId(RtlDirectionEntry *entries, u32 user_id);
i32 rtlDynamicAllocTemplate(char *set, i32 user_id) {
  i32 template_id;
  i32 id;
  RTL_LIGHT *light;
  template_id = rtlFindByUserId((RtlDirectionEntry *)set, user_id);
  if (template_id >= 0) {
    id = rtlDynamicAlloc();
    if (id >= 0) {
      light =
          (RTL_LIGHT *)NuLstGetByIdx((struct nulst_s *)rtl_dynamic_pool, id);
      *light = ((RTL_LIGHT *)(set + 4))[template_id];
      return id;
    }
  }
  return -1;
}

i32 rtlDynamicSetType(i32 id, i32 type) {
  RTL_LIGHT *light;
  if (rtl_dynamic_pool == NULL || id < 0 || id >= rtl_dynamic_max) {
    return 0;
  }
  if ((u32)(type - 1) <= 8) {
    light = (RTL_LIGHT *)NuLstGetByIdx((struct nulst_s *)rtl_dynamic_pool, id);
    if (light != NULL) {
      light->type = (u8)type;
      return 1;
    }
  }
  return 0;
}

i32 rtlDynamicSetPos(i32 id, NUVEC *position) {
  RTL_LIGHT *light;
  if (rtl_dynamic_pool == NULL || id < 0 || id >= rtl_dynamic_max) {
    return 0;
  }
  light = (RTL_LIGHT *)NuLstGetByIdx((struct nulst_s *)rtl_dynamic_pool, id);
  if (light != NULL && position != NULL) {
    light->position = *position;
    return 1;
  }
  return 0;
}

i32 FUN_0058b370(i32 id, NUVEC *position) {
  RTL_LIGHT *light;
  if (rtl_dynamic_pool == NULL || id < 0 || id >= rtl_dynamic_max) {
    return 0;
  }
  light = (RTL_LIGHT *)NuLstGetByIdx((struct nulst_s *)rtl_dynamic_pool, id);
  if (light != NULL && position != NULL) {
    *position = light->position;
    return 1;
  }
  return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
i32 rtlDynamicSetRadii(i32 id, f32 inner, f32 outer) {
  RTL_LIGHT *light;
  if (rtl_dynamic_pool == NULL || id < 0 || id >= rtl_dynamic_max) {
    return 0;
  }
  light = (RTL_LIGHT *)NuLstGetByIdx((struct nulst_s *)rtl_dynamic_pool, id);
  if (light != NULL) {
    light->inner_radius = inner;
    light->outer_radius = inner > outer ? inner : outer;
    return 1;
  }
  return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
i32 rtlDynamicSetColours(i32 id, NUVEC *colour, NUVEC *secondary) {
  RTL_LIGHT *light;
  if (rtl_dynamic_pool == NULL || id < 0 || id >= rtl_dynamic_max) {
    return 0;
  }
  light = (RTL_LIGHT *)NuLstGetByIdx((struct nulst_s *)rtl_dynamic_pool, id);
  if (light == NULL || (colour == NULL && secondary == NULL)) {
    return 0;
  }
  if (colour != NULL) {
    light->colour = *colour;
  }
  if (secondary != NULL) {
    light->secondary_colour = *secondary;
  }
  return 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
i32 rtlDynamicEnable(i32 id, i32 enabled) {
  RTL_LIGHT *light;
  i32 previous;
  if (rtl_dynamic_pool == NULL || id < 0 || id >= rtl_dynamic_max) {
    return 0;
  }
  light = (RTL_LIGHT *)NuLstGetByIdx((struct nulst_s *)rtl_dynamic_pool, id);
  if (light != NULL) {
    previous = !light->disabled;
    light->disabled = enabled == 0;
    return previous;
  }
  return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
i32 rtlDynamicSetDirection(i32 id, NUVEC *direction) {
  RTL_LIGHT *light;
  if (rtl_dynamic_pool == NULL || id < 0 || id >= rtl_dynamic_max) {
    return 0;
  }
  light = (RTL_LIGHT *)NuLstGetByIdx((struct nulst_s *)rtl_dynamic_pool, id);
  if (light != NULL && direction != NULL) {
    light->direction = *direction;
    return 1;
  }
  return 0;
}

i32 Unk_0058b540(i32 id, f32 value) {
  if (rtl_dynamic_pool == NULL || id < 0 || id >= rtl_dynamic_max) {
    return 0;
  }
  RtlDynLightUnk *light =
      (RtlDynLightUnk *)NuLstGetByIdx((struct nulst_s *)rtl_dynamic_pool, id);
  if (light != NULL) {
    *(u16 *)&light->w82 = (u16)(value * 65535.0f);
    return 1;
  }
  return 0;
}

i32 Unk_0058b5b0(i32 id, f32 value) {
  if (rtl_dynamic_pool == NULL || id < 0 || id >= rtl_dynamic_max) {
    return 0;
  }
  RtlDynLightUnk *light =
      (RtlDynLightUnk *)NuLstGetByIdx((struct nulst_s *)rtl_dynamic_pool, id);
  if (light != NULL) {
    value = 0.0f > (value < 2.0f ? value : 2.0f)
                ? 0.0f
                : (value < 2.0f ? value : 2.0f);
    *(u16 *)&light->w88 = (u16)(value * 0.5 * 65535.0);
    return 1;
  }
  return 0;
}

i32 Unk_0058b690(i32 id, f32 value) {
  if (rtl_dynamic_pool == NULL || id < 0 || id >= rtl_dynamic_max) {
    return 0;
  }
  RtlDynLightUnk *light =
      (RtlDynLightUnk *)NuLstGetByIdx((struct nulst_s *)rtl_dynamic_pool, id);
  if (light != NULL) {
    light->f84 = value;
    return 1;
  }
  return 0;
}

// Called with 0/1 around level loading; returns the previous value.
int SetUnk0095e230(int value) {
  int old = g_unk_0095e230;
  g_unk_0095e230 = value;
  return old;
}

struct nulst_s *NuLstCreateBuff(int count, int size, VARIPTR *buffer,
                                VARIPTR end, int alignment);
typedef struct nulsthdr_s NULSTHDR;

nulstnode_s *NuLstGetNext(nulst_s *list, nulstnode_s *node);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
i32 rtlResetDynamic(void) {
  if (rtl_dynamic_pool != NULL) {
    NULNKHDR *entry =
        (NULNKHDR *)NuLstGetNext((nulst_s *)rtl_dynamic_pool, NULL);
    while (entry != NULL) {
      NULNKHDR *next = (NULNKHDR *)NuLstGetNext((nulst_s *)rtl_dynamic_pool,
                                                (nulstnode_s *)entry);
      NuLstFree((nulstnode_s *)entry);
      entry = next;
    }
    rtl_dynamic_cnt = 0;
  }
  return rtl_dynamic_max;
}

// from saga-pc gameapi/rtl.cpp
i32 rtlInitDynamic(VARIPTR *buffer, VARIPTR end, i32 max_lights) {
  rtl_dynamic_pool = (struct nulsthdr_s *)NuLstCreateBuff(
      max_lights, sizeof(RTL_LIGHT), buffer, end, 0x10);
  rtl_dynamic_max = max_lights;
  rtl_dynamic_cnt = 0;
  return max_lights;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
RTL_LIGHT *rtlAlloc(void) {
  i32 i;
  if (curr_set != NULL) {
    for (i = 0; i < 128; ++i) {
      if (curr_set->lights[i].type == 0) {
        return &curr_set->lights[i];
      }
    }
  }
  return NULL;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
void rtlFree(RTL_LIGHT *light) {
  i32 index;
  RTL_LIGHT *entry;
  RTL_LIGHT *next;
  if (light->next_index != -1 && light->previous_index == -1) {
    while (light->next_index != -1) {
      rtlFree(&curr_set->lights[light->next_index]);
    }
  }
  if (light->previous_index != -1) {
    curr_set->lights[light->previous_index].next_index = light->next_index;
    if (light->next_index != -1) {
      curr_set->lights[light->next_index].previous_index =
          light->previous_index;
    }
  }
  index = light - curr_set->lights;
  for (entry = &curr_set->lights[0];
       entry < (RTL_LIGHT *)&curr_set->fog[0].start; ++entry) {
    if (entry->next_index >= index) {
      --entry->next_index;
    }
    if (entry->previous_index >= index) {
      --entry->previous_index;
    }
  }
  next = light + 1;
  while (light < (RTL_LIGHT *)&curr_set->fog[0].start && light->type != 0) {
    *light = *next;
    ++light;
    ++next;
  }
  --light;
  light->type = 0;
}

void Unk_0058b8f0(i32 type) {
  i32 i = 0;
  while (i < 128) {
    if (curr_set->lights[i].type == type) {
      rtlFree(&curr_set->lights[i]);
      i = 0;
    } else {
      i++;
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
RTL_FOG_MIGRATION *fogAlloc(void) {
  i32 i;
  if (curr_set != NULL) {
    for (i = 0; i < 32; ++i) {
      if (curr_set->fog[i].type == 0) {
        return &curr_set->fog[i];
      }
    }
  }
  return NULL;
}

struct Unk0058b970Elem {
  char d[0x4c];
};
struct Unk0058b970Owner {
  char pad[0x4f84];
};

void FUN_0058b970(Unk0058b970Elem *e) {
  *(i32 *)&e->d[20] = 0;
  Unk0058b970Elem *n = e + 1;
  while (n <
         (Unk0058b970Elem *)((char *)(Unk0058b970Owner *)curr_set + 0x4f84)) {
    *e = *n;
    n++;
    e++;
  }
  memset(e, 0, 0x4c);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
void rtlSetShadowFlickerScale(NUVEC *scale) { g_unk0095e23c = *scale; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
void rtlSetShadowFlickerBlendTime(f32 time) {
  if (time != 0.0f) {
    g_unk0095e238 = 1.0f / time;
  } else {
    g_unk0095e238 = 10000.0f;
  }
}

// Lookup grid stored behind an RTL_SET by FUN_0058ba30.
struct RtlIndexGrid { // size 0x28
  i32 enabled;        // 0x00
  u32 pad04[2];
  i32 width;    // 0x0c
  i32 depth;    // 0x10
  f32 scale;    // 0x14
  f32 offset_x; // 0x18
  f32 offset_z; // 0x1c
  i8 **cells;   // 0x20
  u32 pad24;
};
#ifndef MIN
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#endif

void Unk_0058ba20(void) {}

// from saga-pc gameapi/rtl.cpp (IndexLights)
void FUN_0058ba30(RTL_SET *set, VARIPTR *buffer, void *buffer_end) {
  RTL_LIGHT *light;
  f32 minimum_x;
  f32 maximum_x;
  f32 maximum_z;
  f32 minimum_z;
  i32 column;
  i32 row;
  i32 index;
  i32 count;
  RtlIndexGrid *grid;
  f32 size_x;
  f32 size_z;
  i8 *indices;

  grid = (RtlIndexGrid *)buffer->void_ptr;
  buffer->addr += sizeof(RtlIndexGrid);
  memset(grid, 0, sizeof(*grid));
  minimum_x = FLT_MAX;
  maximum_x = -FLT_MAX;
  minimum_z = FLT_MAX;
  maximum_z = -FLT_MAX;
  for (light = &set->lights[0]; light->type != 0; ++light) {
    minimum_x = MIN(minimum_x, light->position.x - light->outer_radius);
    maximum_x = MAX(maximum_x, light->position.x + light->outer_radius);
    minimum_z = MIN(minimum_z, light->position.z - light->outer_radius);
    maximum_z = MAX(maximum_z, light->position.z + light->outer_radius);
  }

  if (minimum_x > maximum_x || minimum_z > maximum_z) {
    return;
  }
  grid->offset_x = -minimum_x;
  grid->offset_z = -minimum_z;
  size_x = maximum_x - minimum_x;
  size_z = maximum_z - minimum_z;
  if (size_x <= 0.0f || size_z <= 0.0f) {
    return;
  }
  if (size_x > size_z) {
    grid->width = 16;
    count = (i32)((size_z * 16.0f) / size_x) + 1;
    grid->depth = count > 16 ? 16 : count;
    grid->scale = 16.0f / size_x;
  } else {
    grid->depth = 16;
    count = (i32)((size_x * 16.0f) / size_z) + 1;
    grid->width = count > 16 ? 16 : count;
    grid->scale = 16.0f / size_z;
  }

  grid->cells = (i8 **)((buffer->addr + 3) & ~3u);
  buffer->addr = (buffer->addr + 3) & ~3u;
  buffer->addr += grid->width * grid->depth * sizeof(char *);

  for (row = 0; row < grid->depth; ++row) {
    minimum_z = (f32)(row) / grid->scale - grid->offset_z;
    maximum_z = (f32)(row + 1) / grid->scale - grid->offset_z;
    for (column = 0; column < grid->width; ++column) {
      grid->cells[row * grid->width + column] = (i8 *)buffer->void_ptr;
      ++buffer->addr;
      indices = grid->cells[row * grid->width + column];
      *indices = 0;
      minimum_x = (f32)(column) / grid->scale - grid->offset_x;
      maximum_x = (f32)(column + 1) / grid->scale - grid->offset_x;
      light = &set->lights[0];
      index = 0;
      while (light->type != 0) {
        if (light->type != 5) {
          if (light->position.x + light->outer_radius < minimum_x) {
            ++index;
            ++light;
            continue;
          }
          if (light->position.x - light->outer_radius > maximum_x) {
            ++index;
            ++light;
            continue;
          }
          if (light->position.z + light->outer_radius < minimum_z) {
            ++index;
            ++light;
            continue;
          }
          if (light->position.z - light->outer_radius > maximum_z) {
            ++index;
            ++light;
            continue;
          }
        }
        ++indices[0];
        indices[indices[0]] = (i8)index;
        ++buffer->addr;
        ++index;
        ++light;
      }
    }
  }
  grid->enabled = 1;
}
void Unk_00588c70(char *path);
extern "C" i32 NuFileLoadBuffer(char *filepath, void *buf, i32 buf_size);

// from saga-pc gameapi/rtl.cpp (rtlLoadSet)
void *rtlLoadSet(const char *path, variptr_u *buffer_, void *buffer_end) {
  u32 *buffer = (u32 *)buffer_;
  RTL_SET *set;
  i32 i;
  *buffer = (*buffer + 3) & ~3u;
  set = (RTL_SET *)*buffer;
  memset(set, 0, sizeof(*set));
  NuFileLoadBuffer((char *)path, (void *)*buffer, (u32)buffer_end - *buffer);
  switch (set->header) {
  case 1:
    Unk_00588c70((char *)path);
    break;
  case 2:
    set->legacy_fog[0].radius = 10.0f;
    NuVecZeroInline(&set->legacy_fog[0].position.x);
    set->legacy_fog[0].type = 1;
    for (i = 1; i < 32; ++i) {
      set->legacy_fog[i].type = 0;
    }
  case 3:
    i = 32;
    while (i--) {
      set->fog[i] = set->legacy_fog[i];
    }
    for (i = 64; i < 128; ++i) {
      set->lights[i].type = 0;
    }
  case 4:
    for (i = 0; i < 128; ++i) {
      set->lights[i].next_index = -1;
      set->lights[i].previous_index = -1;
      set->lights[i].modifier = 0;
      set->lights[i].intensity = 1.0f;
    }
  case 5:
    for (i = 0; i < 32; ++i) {
      if (set->fog[i].type != 0) {
        *(f32 *)set->fog[i].unknown_40 = 0.0f;
        *(f32 *)&set->fog[i].unknown_40[4] = 1.0f;
      }
    }
  case 6:
    for (i = 0; i < 32; ++i) {
      set->fog[i].unknown_19[0] = set->fog[i].depth_of_field_fstop <= 220;
    }
  default:
    for (i = 0; i < 128; ++i) {
      set->lights[i].uid = rtl_uid_unk++;
      if (rtl_uid_unk == 0) {
        rtl_uid_unk = 1;
      }
      set->lights[i].chain_lights = &set->lights[0];
    }
    break;
  }
  set->header = g_unk0095e234;
  *buffer += sizeof(*set);
  FUN_0058ba30(set, (VARIPTR *)buffer, buffer_end);
  return set;
}

extern nuvec_s LightingUnitDirection;

int NuFileOpen(char *path, int mode);
int NuFileWrite(int file, void *data, int size);
void NuFileClose(int file);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
void rtlSaveSet(char *path, RTL_SET *set) {
  int file = NuFileOpen(path, 1);
  if (file != 0) {
    NuFileWrite(file, set, sizeof(RTL_SET));
    NuFileClose(file);
  }
}

Unk0058b970Owner *Unk_0058bf60(void) { return (Unk0058b970Owner *)curr_set; }

void rtlResetEx(RTL_DATA *o, i32 flag) {
  nuvec_s zero;
  zero.x = 0.0f;
  zero.y = 0.0f;
  zero.z = 0.0f;
  for (i32 i = 0; i < 3; i++) {
    o->directional_lights[i] = 0;
    o->directional_strengths[i] = 0.0f;
  }
  for (i32 j = 0; j < 3; j++) {
    o->ambient_strengths[j] = 0.0f;
    o->ambient_lights[j] = 0;
  }
  o->anti_light_count = 0;
  for (i32 k = 0; k < 5; k++) {
    o->point_strengths[k] = 0.0f;
    o->point_lights[k] = 0;
  }
  o->point_light_count = 0;
  for (i32 n = 0; n < 1; n++) {
    o->spot_strengths[n] = 0.0f;
    o->spot_lights[n] = 0;
  }
  o->ambient = zero;
  (*(f32 *)&o->unknown_1bc[67]) = 1.0f;
  o->spot_light_count = 0;
  for (i32 q = 0; q < 3; q++) {
    o->intensity_vectors[q] = zero;
    o->direction[q] = LightingUnitDirection;
  }
  o->specular_direction.x = 1.0f;
  o->specular_direction.y = 0.0f;
  o->specular_direction.z = 0.0f;
  if (flag != 0) {
    o->cached_value = 0.0f;
    o->cached_light = 0;
    o->shadow_blend = 0.0f;
    o->cached_light_uid = 0;
    o->blended_shadow_value = 0.0f;
  }
}

void Unk_0058c0f0(RTL_DATA *o) { rtlResetEx(o, 0); }

// Original: edx = lighting data, edi = light, strength and flag on the stack
// (register convention; callers are in 0x58cc00).
// Top-N insertion sort of a light into the per-kind slot tables of the data.
static void FUN_0058c100(RTL_DATA *d, RTL_LIGHT *light, f32 v, i32 flag) {
  i32 i;
  i32 j;
  switch (light->type) {
  default:
    if (flag != 0) {
      if (light->type == 9) {
        for (i = 0; i < 1; i++) {
          if (d->spot_strengths[i] < v) {
            for (j = 0; j != i; j--) {
              d->spot_lights[j] = d->spot_lights[j - 1];
              d->spot_strengths[j] = d->spot_strengths[j - 1];
            }
            d->spot_lights[i] = light;
            d->spot_strengths[i] = v;
            i32 *n = &d->spot_light_count;
            *n = *n + 1 < 1 ? *n + 1 : 1;
            return;
          }
        }
      } else {
        for (i = 0; i < 5; i++) {
          if (d->point_strengths[i] < v) {
            for (j = 4; j != i; j--) {
              d->point_lights[j] = d->point_lights[j - 1];
              d->point_strengths[j] = d->point_strengths[j - 1];
            }
            d->point_lights[i] = light;
            d->point_strengths[i] = v;
            i32 *n = &d->point_light_count;
            *n = *n + 1 < 5 ? *n + 1 : 5;
            return;
          }
        }
      }
    } else {
      for (i = 0; i < 3; i++) {
        if (d->directional_strengths[i] < v) {
          for (j = 2; j != i; j--) {
            d->directional_lights[j] = d->directional_lights[j - 1];
            d->directional_strengths[j] = d->directional_strengths[j - 1];
          }
          d->directional_lights[i] = light;
          d->directional_strengths[i] = v;
          return;
        }
      }
    }
    break;
  case 1:
    for (i = 0; i < 3; i++) {
      if (d->ambient_strengths[i] < v) {
        for (j = 2; j != i; j--) {
          d->ambient_lights[j] = d->ambient_lights[j - 1];
          d->ambient_strengths[j] = d->ambient_strengths[j - 1];
        }
        d->ambient_lights[i] = light;
        d->ambient_strengths[i] = v;
        return;
      }
    }
    break;
  }
  g_unk00a3747c = 1;
}

// from saga-pc gameapi/rtl.cpp
static __declspec(noinline) void InsertAntiLight(RTL_LIGHT *light,
                                                 RTL_DATA *data, f32 strength) {
  if (data->anti_light_count < 3) {
    data->anti_lights[data->anti_light_count] = light;
    data->anti_strengths[data->anti_light_count] = strength;
    ++data->anti_light_count;
  }
}

// from saga-pc gameapi/rtl.cpp
// from saga-pc gameapi/rtl.cpp
static f32 ApplyAntilights(RTL_LIGHT *light, RTL_DATA *lighting_data,
                           f32 strength) {
  i32 index;
  f32 anti_strength = 0.0f;
  for (index = 0; index < lighting_data->anti_light_count; ++index) {
    if (lighting_data->anti_lights[index]->association_mask == 0 ||
        ((u16)(lighting_data->anti_lights[index]->association_mask) &
         (u16)(light->association_mask)) != 0) {
      anti_strength = anti_strength > lighting_data->anti_strengths[index]
                          ? anti_strength
                          : lighting_data->anti_strengths[index];
    }
  }
  strength *= 1.0f - anti_strength;
  return strength;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
void rtlSetModifiers(f32 *values, char **names, i32 count) {
  if (0) {
    // Something in this object calls these and the call is optimised out: the
    // original has a copy of each. Which function it is isn't known.
    FUN_00588f10(0);
    InsertAntiLight(0, 0, 0);
  }
  modifiers = values;
  modifier_names = names;
  modifier_cnt = count > 32 ? 32 : count;
}
void NuTimeBarSlotReset(i32 a, i32 b);

void FUN_0058c440(RTL_DATA *obj) {
  FUN_00588d90(&obj->direction[0], &obj->intensity_vectors[0],
               &obj->direction[1], &obj->intensity_vectors[1],
               &obj->direction[2], &obj->intensity_vectors[2]);
  i32 *amb = (i32 *)&obj->ambient.x;
  *(i32 *)&PCGlobalLightingState.ambient.x = amb[0];
  *(i32 *)&PCGlobalLightingState.ambient.y = amb[1];
  *(i32 *)&PCGlobalLightingState.ambient.z = amb[2];
  ((i32 (*)(NUVEC *))NuRndrSetAmbientLightPS)((NUVEC *)amb);
}

void FUN_0058c4b0(RTL_DATA *obj) {
  FUN_00588e50(&obj->direction[0], &obj->intensity_vectors[0],
               &obj->direction[1], &obj->intensity_vectors[1],
               &obj->direction[2], &obj->intensity_vectors[2]);
}

void FUN_0058c4f0(char *obj) {
  if (*(f32 *)(obj + 0x2e8) > 0.0f) {
    FUN_00588f40((NUVEC *)(obj + 0x2dc), NULL);
  }
}
extern "C" NUCAMERA global_camera;
extern NUVEC g_unk00969604;
extern NUVEC4 g_unk00ad3b80;

static void rtlCalcLights(NUVEC *position, NUMTX *rotation, f32 scale,
                          RTL_DATA *lighting_data) {
  f32 strength;
  NUVEC zero;
  zero.z = zero.y = zero.x = 0.0f;
  for (i32 slot = 0; slot < 3; ++slot) {
    if (lighting_data->directional_lights[slot] != NULL) {
      i32 invalid = 0;
      switch (lighting_data->directional_lights[slot]->type) {
      case 4:
        lighting_data->direction[slot] =
            lighting_data->directional_lights[slot]->direction;
        break;
      case 2:
        if (position == NULL) {
          invalid = 1;
        } else {
          NuVecSub(&lighting_data->direction[slot],
                   &lighting_data->directional_lights[slot]->position,
                   position);
          NuVecNorm(&lighting_data->direction[slot],
                    &lighting_data->direction[slot]);
        }
        break;
      case 9:
        if (position == NULL) {
          invalid = 1;
        } else {
          NuVecSub(&lighting_data->direction[slot],
                   &lighting_data->directional_lights[slot]->position,
                   position);
          NuVecNorm(&lighting_data->direction[slot],
                    &lighting_data->direction[slot]);
        }
        break;
      case 3:
      case 6:
      case 8:
        if (position == NULL) {
          invalid = 1;
        } else {
          NuVecSub(&lighting_data->direction[slot],
                   &lighting_data->directional_lights[slot]->position,
                   position);
          NuVecNorm(&lighting_data->direction[slot],
                    &lighting_data->direction[slot]);
        }
        break;
      default:
        lighting_data->direction[slot].x = 0.0f;
        lighting_data->direction[slot].y = 0.0f;
        lighting_data->direction[slot].z = 1.0f;
        NuVecRotateX(&lighting_data->direction[slot],
                     &lighting_data->direction[slot],
                     lighting_data->directional_lights[slot]->pitch);
        NuVecRotateY(&lighting_data->direction[slot],
                     &lighting_data->direction[slot],
                     lighting_data->directional_lights[slot]->yaw);
        NuVecMtxRotate(&lighting_data->direction[slot],
                       &lighting_data->direction[slot], &global_camera.mtx);
        lighting_data->directional_strengths[slot] = 1.0f;
        break;
      }
      if (invalid) {
        lighting_data->intensity_vectors[slot] = zero;
      } else {
        strength = lighting_data->directional_strengths[slot] *
                   lighting_data->directional_lights[slot]->intensity;
        strength = ApplyAntilights(lighting_data->directional_lights[slot],
                                   lighting_data, strength);
        lighting_data->intensity_vectors[slot].x =
            lighting_data->directional_lights[slot]->ambient.x * strength;
        lighting_data->intensity_vectors[slot].y =
            lighting_data->directional_lights[slot]->ambient.y * strength;
        lighting_data->intensity_vectors[slot].z =
            lighting_data->directional_lights[slot]->ambient.z * strength;
      }
    } else {
      lighting_data->intensity_vectors[slot] = zero;
      lighting_data->direction[slot] = g_unk00969604;
    }
    if (rotation != NULL) {
      NuVecMtxRotate(&lighting_data->direction[slot],
                     &lighting_data->direction[slot], rotation);
    }
  }
  for (i32 slot = 0; slot < lighting_data->point_light_count; ++slot) {
    if (lighting_data->point_lights[slot] != NULL) {
      i32 invalid = 0;
      switch (lighting_data->point_lights[slot]->type) {
      case 2:
        (*(NUVEC *)&lighting_data->point_positions[slot].x) =
            lighting_data->point_lights[slot]->position;
        lighting_data->point_positions[slot].w =
            MAX(lighting_data->point_lights[slot]->inner_radius,
                lighting_data->point_lights[slot]->outer_radius);
        break;
      default:
        invalid = 1;
        break;
      }
      if (invalid) {
        lighting_data->point_colours[slot] = zero;
      } else {
        strength = lighting_data->point_strengths[slot] *
                   lighting_data->point_lights[slot]->intensity;
        lighting_data->point_colours[slot].x =
            lighting_data->point_lights[slot]->ambient.x * strength;
        lighting_data->point_colours[slot].y =
            lighting_data->point_lights[slot]->ambient.y * strength;
        lighting_data->point_colours[slot].z =
            lighting_data->point_lights[slot]->ambient.z * strength;
      }
    } else {
      lighting_data->point_colours[slot] = zero;
      lighting_data->point_positions[slot] = g_unk00ad3b80;
    }
    if (rotation != NULL) {
      NuVecMtxTransform((NUVEC *)&lighting_data->point_positions[slot].x,
                        (NUVEC *)&lighting_data->point_positions[slot].x,
                        rotation);
    }
  }
  for (i32 slot = 0; slot < lighting_data->spot_light_count; ++slot) {
    if (lighting_data->spot_lights[slot] != NULL) {
      i32 invalid = 0;
      if (lighting_data->spot_lights[slot]->type == 9) {
        (*(NUVEC *)&lighting_data->spot_positions[slot].x) =
            lighting_data->spot_lights[slot]->position;
        strength = MAX(lighting_data->spot_lights[slot]->inner_radius,
                       lighting_data->spot_lights[slot]->outer_radius);
        lighting_data->spot_positions[slot].w = strength;
        (*(NUVEC *)&lighting_data->spot_directions[slot].x) =
            lighting_data->spot_lights[slot]->direction;
        lighting_data->spot_directions[slot].w =
            lighting_data->spot_lights[slot]->cone_cosine;
      } else {
        invalid = 1;
      }
      if (invalid) {
        lighting_data->spot_colours[slot] = zero;
      } else {
        strength = lighting_data->spot_strengths[slot] *
                   lighting_data->spot_lights[slot]->intensity;
        lighting_data->spot_colours[slot].x =
            lighting_data->spot_lights[slot]->ambient.x * strength;
        lighting_data->spot_colours[slot].y =
            lighting_data->spot_lights[slot]->ambient.y * strength;
        lighting_data->spot_colours[slot].z =
            lighting_data->spot_lights[slot]->ambient.z * strength;
      }
    } else {
      lighting_data->spot_colours[slot] = zero;
      lighting_data->spot_positions[slot] = g_unk00ad3b80;
      lighting_data->spot_directions[slot] = g_unk00ad3b80;
    }
    if (rotation != NULL) {
      NuVecMtxTransform((NUVEC *)&lighting_data->spot_positions[slot].x,
                        (NUVEC *)&lighting_data->spot_positions[slot].x,
                        rotation);
      NuVecMtxRotate((NUVEC *)&lighting_data->spot_directions[slot].x,
                     (NUVEC *)&lighting_data->spot_directions[slot].x,
                     rotation);
    }
  }
  if (scale != 1.0f) {
    NuVecScale(&lighting_data->intensity_vectors[0],
               &lighting_data->intensity_vectors[0], scale);
    NuVecScale(&lighting_data->intensity_vectors[1],
               &lighting_data->intensity_vectors[1], scale);
    NuVecScale(&lighting_data->intensity_vectors[2],
               &lighting_data->intensity_vectors[2], scale);
    for (i32 i = 0; i < lighting_data->point_light_count; ++i) {
      NuVecScale(&lighting_data->point_colours[i],
                 &lighting_data->point_colours[i], scale);
    }
    for (i32 i = 0; i < lighting_data->spot_light_count; ++i) {
      NuVecScale(&lighting_data->spot_colours[i],
                 &lighting_data->spot_colours[i], scale);
    }
  }
  NuVecZeroInline(&lighting_data->ambient.x);
  for (i32 i = 0; i < 3; ++i) {
    if (lighting_data->ambient_lights[i] != NULL) {
      strength =
          ApplyAntilights(lighting_data->ambient_lights[i], lighting_data,
                          lighting_data->ambient_lights[i]->intensity *
                              lighting_data->ambient_strengths[i]);
      lighting_data->ambient.x =
          MIN(1.0f, lighting_data->ambient.x +
                        lighting_data->ambient_lights[i]->ambient.x * strength);
      lighting_data->ambient.y =
          MIN(1.0f, lighting_data->ambient.y +
                        lighting_data->ambient_lights[i]->ambient.y * strength);
      lighting_data->ambient.z =
          MIN(1.0f, lighting_data->ambient.z +
                        lighting_data->ambient_lights[i]->ambient.z * strength);
    }
  }
  if (scale != 1.0f) {
    NuVecScale(&lighting_data->ambient, &lighting_data->ambient, scale);
  }
  NuVecNorm(&lighting_data->specular_direction,
            &lighting_data->specular_direction);
}

static RTL_LIGHT *GetNextRTL(RTL_SET *set, RTL_LIGHT *light, i8 *indices,
                             i32 *index) {
  if (set != NULL) {
    if (indices != NULL && index != NULL) {
      if (*index >= *indices) {
        light = NULL;
      } else {
        i32 light_index;
        ++*index;
        light_index = indices[*index];
        light = &set->lights[light_index];
      }
    } else {
      ++light;
    }
  } else {
    light = (RTL_LIGHT *)((NULNKHDR *)NuLstGetNext((nulst_s *)rtl_dynamic_pool,
                                                   (nulstnode_s *)light));
  }
  return light;
}

f32 rtlSpecularValue(char *p) {
  if (p != 0)
    return *(f32 *)(p + 0x2e8);
  return 0.0f;
}

void Unk_0058cbc0(char *p, f32 v) {
  if (p != 0)
    *(f32 *)(p + 0x2e8) = v;
}

void Unk_0058cbe0(i32 v) { g_unk00a3748c = v; }

void Unk_0058cbf0(void) {}

void rtlResetEx(RTL_DATA *o, i32 flag);
static void FUN_0058cc00(RTL_SET *set, RTL_DATA *data, NUVEC *position,
                         NUMTX *view, NUMTX *projection, i32 identity,
                         i32 spots, i32 mode);
void NuTimeBarSlotBegin(i32 bar, i32 slot, i32 value);
i32 NuTimeBarSlotEnd(i32 bar, i32 slot);
extern "C" f32 NuFsqrt(f32 f);
void NuVec4MtxTransform(NUVEC4 *out, const NUVEC *v, const NUMTX *m);
#define MIN(a, b) ((a) < (b) ? (a) : (b))

// Per-object light gather (saga-pc rtlApplySetScaleLoop) with LB1's extra
// arguments. The object is either a point (position) or a box given by its
// world to local matrix and that box's projection (view, projection).
// spots: fill the point and spot tables instead of the directional ones.
static void FUN_0058cc00(RTL_SET *set, RTL_DATA *data, NUVEC *position,
                         NUMTX *view, NUMTX *projection, i32 identity,
                         i32 spots, i32 mode) {

  RTL_LIGHT *light;
  i8 *indices = NULL;
  i32 index;
  i32 restricted;
  f32 distance_sq;
  f32 distance;
  f32 strength;

  data->specular_value = 0.0f;
  if (set != NULL) {
    light = &set->lights[0];
    dbg_rtlindex = (RtlGridView *)((char *)set + 0x4f84);
    RtlGridView *grid = dbg_rtlindex;
    if (grid->enabled != 0 && position != NULL) {
      i32 x = (i32)((position->x + grid->offset_x) * grid->scale);
      if (x < grid->width && x >= 0) {
        i32 z = (i32)((position->z + grid->offset_z) * grid->scale);
        if (z < grid->depth && z >= 0) {
          indices = grid->cells[x + grid->width * z];
          index = 0;
          light = GetNextRTL(set, light, indices, &index);
        }
      }
    }
  } else {
    light = (RTL_LIGHT *)NuLstGetNext((nulst_s *)rtl_dynamic_pool, NULL);
  }
  if (identity < 0) {
    restricted = 0;
  } else {
    restricted = (identity & 0x10) ? 1 : 0;
    identity &= 15;
  }
  if (light != NULL) {
    while (light != NULL) {
      if (light->type == 0)
        break;
      if (light->previous_index != -1) {
        light = GetNextRTL(set, light, indices, &index);
        continue;
      }
      if (mode == 2 && !(light->flags & 4)) {
        light = GetNextRTL(set, light, indices, &index);
        continue;
      }
      if (identity >= 0 && light->type != 7) {
        if ((1 << identity) & (u16)light->exclusion_mask) {
          light = GetNextRTL(set, light, indices, &index);
          continue;
        }
        if (light->association_mask != 0 && light->type == 5 &&
            (identity == -1 ||
             !((1 << identity) & (u16)light->association_mask))) {
          light = GetNextRTL(set, light, indices, &index);
          continue;
        }
        if (spots == 0 && restricted != 0 && light->association_mask == 0) {
          light = GetNextRTL(set, light, indices, &index);
          continue;
        }
      }
      if (!(light->flags & 1)) {
        switch (light->type) {
        case 1:
          if (position != NULL) {
            distance_sq = (position->x - light->position.x) *
                              (position->x - light->position.x) +
                          (position->y - light->position.y) *
                              (position->y - light->position.y) +
                          (position->z - light->position.z) *
                              (position->z - light->position.z);
          } else {
            distance_sq = 0.0f;
          }
          if (distance_sq < light->outer_radius * light->outer_radius) {
            if (light->outer_radius <= light->inner_radius) {
              strength = 1.0f;
            } else {
              distance = NuFsqrt(distance_sq);
              strength =
                  1.0f -
                  MAX(0.0f, MIN(1.0f, NuFdiv(distance - light->inner_radius,
                                             light->outer_radius -
                                                 light->inner_radius)));
            }
            if (light->next_index == -1 && light->previous_index == -1)
              strength *= modifiers[light->modifier];
            if (strength != 0.0f && data->ambient_strengths[2] <= strength)
              FUN_0058c100(data, light, strength, spots);
          }
          break;
        case 2:
        case 3:
        case 4:
        case 6:
        case 8:
        case 9:
          if (position != NULL) {
            distance_sq = (position->x - light->position.x) *
                              (position->x - light->position.x) +
                          (position->y - light->position.y) *
                              (position->y - light->position.y) +
                          (position->z - light->position.z) *
                              (position->z - light->position.z);
          } else if (view != NULL && projection != NULL) {
            f32 radius = MAX(light->inner_radius, light->outer_radius);
            NUVEC centre;
            NUVEC4 v;
            NUVEC4 p;
            distance_sq = 0.0f;
            if (light->type == 9) {
              NuVecScale(&centre, &light->direction, radius * 0.5);
              NuVecAdd(&centre, &centre, &light->position);
            } else {
              centre = light->position;
            }
            NuVec4MtxTransform(&v, &light->position, view);
            if (v.z < -radius) {
              distance_sq = 10000.0f;
            } else if (v.z > radius) {
              v.x -= radius;
              v.y -= radius;
              v.z -= radius;
              NuVec4MtxTransform(&p, (NUVEC *)&v, projection);
              if (p.x > p.w || p.y > p.w) {
                distance_sq = 10000.0f;
              } else {
                v.x += radius * 2.0f;
                v.y += radius * 2.0f;
                v.z += radius * 2.0f;
                NuVec4MtxTransform(&p, (NUVEC *)&v, projection);
                if (p.x < -p.w || p.y < -p.w)
                  distance_sq = 10000.0f;
              }
            }
          } else {
            distance_sq = 0.0f;
          }
          if (distance_sq < light->outer_radius * light->outer_radius) {
            i32 skip = 1;
            if (light->type == 9) {
              strength = 1.0f;
              if (position != NULL) {
                NUVEC to_object;
                f32 dot;
                distance_sq = (position->x - light->position.x) *
                                  (position->x - light->position.x) +
                              (position->y - light->position.y) *
                                  (position->y - light->position.y) +
                              (position->z - light->position.z) *
                                  (position->z - light->position.z);
                distance = NuFsqrt(distance_sq);
                strength =
                    1.0f -
                    MAX(0.0f, MIN(1.0f, NuFdiv(distance - light->inner_radius,
                                               light->outer_radius -
                                                   light->inner_radius)));
                NuVecSub(&to_object, position, &light->position);
                NuVecNorm(&to_object, &to_object);
                dot = NuVecDot(&to_object, &light->direction);
                strength *=
                    MAX(0.0f, MIN(1.0f, (dot - light->cone_cosine) /
                                            (1.0f - light->cone_cosine)));
              }
            } else if (light->outer_radius <= light->inner_radius) {
              strength = 1.0f;
            } else {
              distance = NuFsqrt(distance_sq);
              strength =
                  1.0f -
                  MAX(0.0f, MIN(1.0f, NuFdiv(distance - light->inner_radius,
                                             light->outer_radius -
                                                 light->inner_radius)));
            }

            if (light->next_index == -1 && light->previous_index == -1)
              strength *= modifiers[light->modifier];
            if (strength != 0.0f) {
              if (spots == 0) {
                if (data->directional_strengths[2] <= strength)
                  skip = 0;
              } else if (spots == 1) {
                if (light->type == 2 && data->point_light_count != 0 &&
                    data->point_strengths[data->point_light_count - 1] <=
                        strength)
                  skip = 0;
                if (light->type != 9 || data->spot_light_count == 0 ||
                    data->spot_strengths[data->spot_light_count - 1] <=
                        strength)
                  skip = 0;
              }
            }
            if ((mode != 0 || !(light->flags & 8)) && !skip &&
                (light->ambient.x != 0.0f || light->ambient.y != 0.0f ||
                 light->ambient.z != 0.0f)) {
              if (g_unk00a3748c != 0) {
                if (set != NULL) {
                  if (light->type == 2 && spots != 0)
                    FUN_0058c100(data, light, strength, 1);
                  else
                    FUN_0058c100(data, light, strength, 0);
                } else
                  FUN_0058c100(data, light, strength, spots);
              } else {
                FUN_0058c100(data, light, strength, spots);
              }
            }
            if (position != NULL && (light->flags & 4)) {
              data->specular_direction.x += light->direction.x * strength;
              data->specular_direction.y += light->direction.y * strength;
              data->specular_direction.z += light->direction.z * strength;
              data->specular_value += strength;
              if (light->intensity > 16.0f) {
                data->specular_direction.x +=
                    NuSinApprox((u16)rtltimer1 * ((i32)light->intensity >> 4)) *
                    strength * ((i32)light->intensity & 15) * rtlwob;
                data->specular_direction.y +=
                    NuCosApprox((u16)rtltimer1 * ((i32)light->intensity >> 4)) *
                    strength * ((i32)light->intensity & 15) * rtlwob;
                data->specular_direction.z +=
                    NuCosApprox((u16)rtltimer1 * ((i32)light->intensity >> 4)) *
                    strength * ((i32)light->intensity & 15) * rtlwob;
              }
            }
            if (position != NULL && (light->flags & 2)) {
              if (light != data->cached_light) {
                if (strength != 0.0f && data->cached_value < strength) {
                  data->cached_light = light;
                  data->cached_light_uid = light->uid;
                  data->cached_value = strength;
                  if (light->type == 4) {
                    NuVecScale(&data->shadow_direction, &light->direction,
                               -1.0f);
                    data->shadow_blend = 1.0f;
                  } else {
                    NuVecSub(&data->shadow_direction, position,
                             &light->position);
                    data->shadow_blend = 1.0f;
                  }
                }
              } else {
                data->cached_value = strength;
                if (light->type == 4)
                  NuVecScale(&data->shadow_direction, &light->direction, -1.0f);
                else
                  NuVecSub(&data->shadow_direction, position, &light->position);
              }
            }
          } else if (data->cached_light == light) {
            data->cached_value = 0.0000001f;
          }
          break;
        case 7:
          if (position != NULL &&
              (distance_sq = (position->x - light->position.x) *
                                 (position->x - light->position.x) +
                             (position->y - light->position.y) *
                                 (position->y - light->position.y) +
                             (position->z - light->position.z) *
                                 (position->z - light->position.z)) <
                  light->outer_radius * light->outer_radius) {
            if (light->outer_radius <= light->inner_radius) {
              strength = 1.0f;
            } else {
              distance = NuFsqrt(distance_sq);
              strength =
                  1.0f -
                  MAX(0.0f, MIN(1.0f, NuFdiv(distance - light->inner_radius,
                                             light->outer_radius -
                                                 light->inner_radius)));
            }
            if (light->next_index == -1 && light->previous_index == -1)
              strength *= modifiers[light->modifier];
            if (strength != 0.0f && data->anti_light_count < 3) {
              data->anti_lights[data->anti_light_count] = light;
              data->anti_strengths[data->anti_light_count] = strength;
              data->anti_light_count++;
            }
          }
          break;
        case 5:
          FUN_0058c100(data, light, 2.0f, spots);
          break;
        }
      }
      light = GetNextRTL(set, light, indices, &index);
    }
    if (data->specular_value != 0.0f)
      NuVecNorm(&data->specular_direction, &data->specular_direction);
  }
}
f32 NuRandFloat(void);

// from saga-pc gameapi/rtl.cpp (rtlCalcShadow)
static void FUN_0058dad0(RTL_DATA *data) {
  if (data->cached_light != 0 && g_unk00a37484 != 0.0f &&
      (data->cached_light->type == 3 || data->cached_light->type == 8)) {
    data->shadow_direction.x += (NuRandFloat() - 0.5) * g_unk0095e23c.x;
    data->shadow_direction.y += (NuRandFloat() - 0.5) * g_unk0095e23c.y;
    data->shadow_direction.z += (NuRandFloat() - 0.5) * g_unk0095e23c.z;
  }

  if (data->cached_value != 0.0f) {
    NuVecNorm(&data->shadow_direction, &data->shadow_direction);
  }

  if (data->shadow_blend != 0.0f) {
    if (data->shadow_blend == 1.0f) {
      data->previous_shadow_direction = data->blended_shadow_direction;
      data->previous_shadow_value = data->blended_shadow_value;
      data->shadow_blend = 0.999f;
    }

    if (data->previous_shadow_direction.x == 0.0f &&
        data->previous_shadow_direction.y == 0.0f &&
        data->previous_shadow_direction.z == 0.0f) {
      data->blended_shadow_direction = data->shadow_direction;
    } else {
      NuVecLerp(&data->blended_shadow_direction,
                &data->previous_shadow_direction, &data->shadow_direction,
                data->shadow_blend);
    }
    NuVecNorm(&data->blended_shadow_direction, &data->blended_shadow_direction);
    data->blended_shadow_value =
        data->previous_shadow_value * data->shadow_blend +
        (1.0f - data->shadow_blend) * data->cached_value;
    data->shadow_blend =
        0.0f > data->shadow_blend - g_unk00a37484 * g_unk0095e238
            ? 0.0f
            : data->shadow_blend - g_unk00a37484 * g_unk0095e238;
  } else {
    data->blended_shadow_direction = data->shadow_direction;
    data->blended_shadow_value = data->cached_value;
  }
}

void rtlApplySetScale(void *a, RTL_DATA *p, void *c, i32 d, void *e, f32 f,
                      i32 g) {
  RTL_DATA buf;
  NuTimeBarSlotBegin(0, 6, (i32) "RTL srch");
  if (p == 0) {
    p = &buf;
    rtlResetEx(p, 1);
  } else {
    rtlResetEx(p, 0);
    if (p->cached_light != 0 && p->cached_light->uid != p->cached_light_uid) {
      p->cached_light = 0;
      p->cached_value = 0.0f;
      p->cached_light_uid = 0;
    }
  }
  if (rtl_dynamic_pool != 0 && g_unk_0095e230 != 0) {
    FUN_0058cc00(0, p, (NUVEC *)c, 0, 0, (i32)e, 0, g);
  }
  if (a != 0) {
    FUN_0058cc00((RTL_SET *)a, p, (NUVEC *)c, 0, 0, (i32)e, 0, g);
  }
  rtlCalcLights((NUVEC *)c, (NUMTX *)d, f, p);
  FUN_0058dad0(p);
  NuTimeBarSlotEnd(0, 6);
}

void FUN_0058dde0(void *a, RTL_DATA *p, NUMTX *d, NUMTX *e, void *mtx,
                  void *identity, f32 scale, i32 h) {
  RTL_DATA buf;
  NuTimeBarSlotBegin(0, 6, (i32) "RTL srch");
  if (p == 0) {
    p = &buf;
    rtlResetEx(p, 1);
  } else {
    rtlResetEx(p, 0);
    if (p->cached_light != 0 && p->cached_light->uid != p->cached_light_uid) {
      p->cached_light = 0;
      p->cached_value = 0.0f;
      p->cached_light_uid = 0;
    }
  }
  if (rtl_dynamic_pool != 0 && g_unk_0095e230 != 0) {
    FUN_0058cc00(0, p, 0, d, e, (i32)identity, 1, h);
  }
  if (a != 0) {
    FUN_0058cc00((RTL_SET *)a, p, 0, d, e, (i32)identity, g_unk00a3748c, h);
  }
  rtlCalcLights(NULL, (NUMTX *)mtx, scale, p);
  FUN_0058dad0(p);
  NuTimeBarSlotEnd(0, 6);
}

i32 FUN_00703d20(void *obj, nuvec_s *v, nuvec_s *out, nuvec_s *axes);

i32 FUN_0058df00(void *a, RTL_DATA *p, void *obj, void *v) {
  nuvec_s out[3];
  nuvec_s axes[3];
  i32 i;
  i32 j;
  i32 hit = 0;
  rtlResetEx(p, 1);
  if (a != 0) {
    rtlApplySetScale(a, p, v, 0, (void *)-1, 1.0f, 0);
    if (p->directional_lights[0] != 0 && p->directional_lights[0]->type != 3 &&
        p->directional_lights[0]->type != 8) {
      p->intensity_vectors[0].x = 0.0f;
      p->intensity_vectors[0].y = 0.0f;
      p->intensity_vectors[0].z = 0.0f;
    }
    if (p->directional_lights[1] != 0 && p->directional_lights[1]->type != 3 &&
        p->directional_lights[1]->type != 8) {
      p->intensity_vectors[1].x = 0.0f;
      p->intensity_vectors[1].y = 0.0f;
      p->intensity_vectors[1].z = 0.0f;
    }
    if (p->directional_lights[2] != 0 && p->directional_lights[2]->type != 3 &&
        p->directional_lights[2]->type != 8) {
      p->intensity_vectors[2].x = 0.0f;
      p->intensity_vectors[2].y = 0.0f;
      p->intensity_vectors[2].z = 0.0f;
    }
  }
  if (obj != 0) {
    hit = FUN_00703d20(obj, (nuvec_s *)v, out, axes);
    if (hit != 0) {
      for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
          f32 d = NuVecDot(&axes[i], &p->direction[j]);
          if (d >= 0.0f) {
            out[i].x += p->intensity_vectors[j].x * (1.0f - d);
            out[i].y += p->intensity_vectors[j].y * (1.0f - d);
            out[i].z += p->intensity_vectors[j].z * (1.0f - d);
          }
        }
      }
      p->intensity_vectors[0].x = out->x;
      p->intensity_vectors[0].y = out->y;
      p->intensity_vectors[0].z = out->z;
      p->direction[0].x = axes->x;
      p->direction[0].y = axes->y;
      p->direction[0].z = axes->z;
      p->intensity_vectors[1].x = out[1].x;
      p->intensity_vectors[1].y = out[1].y;
      p->intensity_vectors[1].z = out[1].z;
      p->direction[1].x = axes[1].x;
      p->direction[1].y = axes[1].y;
      p->direction[1].z = axes[1].z;
      p->intensity_vectors[2].x = out[2].x;
      p->intensity_vectors[2].y = out[2].y;
      p->intensity_vectors[2].z = out[2].z;
      p->direction[2].x = axes[2].x;
      p->direction[2].y = axes[2].y;
      p->direction[2].z = axes[2].z;
      p->ambient.x = nuapi.unkb8[0];
      p->ambient.y = nuapi.unkb8[1];
      p->ambient.z = nuapi.unkb8[2];
    }
  }
  return hit;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
static void RtlApplyModifiersToChainPrivate(RTL_LIGHT *light) {
  const NUVEC zero = {0.0f, 0.0f, 0.0f};
  RTL_LIGHT *source;
  if (light->chain_lights != NULL && light->next_index != -1) {
    light->colour = zero;
    light->secondary_colour = zero;
    NuVecZeroInline(&light->direction.x);
    source = &light->chain_lights[light->next_index];
    for (;;) {
      f32 scale = modifiers[source->modifier];
      light->colour.x += source->colour.x * scale;
      light->colour.y += source->colour.y * scale;
      light->colour.z += source->colour.z * scale;
      light->secondary_colour.x += source->secondary_colour.x * scale;
      light->secondary_colour.y += source->secondary_colour.y * scale;
      light->secondary_colour.z += source->secondary_colour.z * scale;
      light->direction.x += source->direction.x * scale;
      light->direction.y += source->direction.y * scale;
      light->direction.z += source->direction.z * scale;
      if (source->next_index == -1) {
        break;
      }
      source = &light->chain_lights[source->next_index];
    }
    NuVecNorm(&light->direction, &light->direction);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
static void RtlApplyModifiersToSinglePrivate(RTL_LIGHT *light) {
  f32 scale;
  if (light->next_index == -1 && light->previous_index == -1) {
    return;
  }
  scale = modifiers[light->modifier];
  light->ambient.x += light->colour.x * scale;
  light->ambient.y += light->colour.y * scale;
  light->ambient.z += light->colour.z * scale;
}
struct RtlUpdItem {
  char pad0[0x18];
  f32 f18[3];
  f32 f24[3];
  f32 f30[3];
  char pad3c[0x44 - 0x3c];
  f32 f44, f48, f4c, f50, f54;
  u8 f58;
  char pad1[0x79 - 0x59];
  u8 f79;
  u8 f7a;
  char pad2[0x81 - 0x7b];
  char f81;
  char pad3[0x8c - 0x82];
};
// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
static __declspec(noinline) void RtlProcessLightPrivate(RTL_LIGHT *light,
                                                        f32 elapsed) {
  f32 blend;
  if (light->next_index != -1 && light->previous_index == -1) {
    RtlApplyModifiersToChainPrivate(light);
  }

  switch (light->type) {
  case 0:
    return;
  case 3:
    if (light->phase_timer >= 0.0f) {
      light->phase_timer -= elapsed;
      light->ambient = light->colour;
      if (light->phase_timer <= 0.0f) {
        light->phase_timer =
            -light->parameters[2] - NuRandFloat() * light->parameters[3];
      }
    } else {
      light->phase_timer += elapsed;
      light->ambient = light->secondary_colour;
      if (light->phase_timer >= 0.0f) {
        light->phase_timer =
            light->parameters[0] + NuRandFloat() * light->parameters[1];
      }
    }
    break;
  case 6:
    if (light->blend_period == 0.0f) {
      light->ambient.x = light->colour.x;
      light->ambient.y = light->colour.y;
      light->ambient.z = light->colour.z;
      break;
    }
    if (light->blend_period > 0.0f) {
      light->phase_timer += elapsed;
      blend = MIN(1.0f, MAX(0.0f, light->phase_timer / light->blend_period));
      light->ambient.x =
          light->colour.x * blend + light->secondary_colour.x * (1.0f - blend);
      light->ambient.y =
          light->colour.y * blend + light->secondary_colour.y * (1.0f - blend);
      light->ambient.z =
          light->colour.z * blend + light->secondary_colour.z * (1.0f - blend);
      if (light->phase_timer >= light->blend_period) {
        light->blend_period =
            -light->parameters[2] - (NuRandFloat() * light->parameters[3]);
        light->phase_timer = 0.0f;
      }
    } else {
      light->phase_timer -= elapsed;
      blend = MIN(1.0f, MAX(0.0f, light->phase_timer / light->blend_period));
      light->ambient.x =
          light->secondary_colour.x * blend + light->colour.x * (1.0f - blend);
      light->ambient.y =
          light->secondary_colour.y * blend + light->colour.y * (1.0f - blend);
      light->ambient.z =
          light->secondary_colour.z * blend + light->colour.z * (1.0f - blend);
      if (light->phase_timer <= light->blend_period) {
        light->blend_period =
            light->parameters[0] + NuRandFloat() * light->parameters[1];
        light->phase_timer = 0.0f;
      }
    }
    break;
  case 8:
    light->ambient.x = light->secondary_colour.x * light->blend +
                       light->colour.x * (1.0f - light->blend);
    light->ambient.y = light->secondary_colour.y * light->blend +
                       light->colour.y * (1.0f - light->blend);
    light->ambient.z = light->secondary_colour.z * light->blend +
                       light->colour.z * (1.0f - light->blend);
    light->blend += light->blend_rate * elapsed;
    light->blend = MAX(0.0f, MIN(1.0f, light->blend));
    light->phase_timer -= elapsed;
    if (light->phase_timer <= 0.0f) {
      light->phase_timer = light->parameters[2];
      if (light->blend_rate >= 0.0f) {
        light->blend_rate =
            -(light->parameters[0] + NuRandFloat() * light->parameters[1]);
      } else {
        light->blend_rate =
            light->parameters[0] + NuRandFloat() * light->parameters[1];
      }
    }
    break;
  default:
    light->ambient = light->colour;
    break;
  }

  if (light->next_index == -1 && light->previous_index == -1) {
    RtlApplyModifiersToSinglePrivate(light);
  }
}
struct RtlUpdView {
  char pad0[4];
  RtlUpdItem items[0x80];
};

void FUN_0058e6f0(RtlUpdView *view, f32 v) {
  g_unk00a37484 = v;
  if (rtl_dynamic_pool != 0 && g_unk_0095e230 != 0) {
    NULNKHDR *n = (NULNKHDR *)NuLstGetNext((nulst_s *)rtl_dynamic_pool, NULL);
    while (n != NULL) {
      RtlProcessLightPrivate((RTL_LIGHT *)n, v);
      n = (NULNKHDR *)NuLstGetNext((nulst_s *)rtl_dynamic_pool,
                                   (nulstnode_s *)n);
    }
  }
  if (view != NULL) {
    RtlUpdItem *it = &view->items[0];
    i32 i;
    for (i = 0; i < 0x80; i++, it++) {
      if (it->f58 == 0)
        break;
      if (it->f7a == 0xff) {
        char m = it->f81;
        if (m == 0 || rtl_light_mask == 0 || (rtl_light_mask & m) != 0) {
          RtlProcessLightPrivate((RTL_LIGHT *)it, v);
        }
      }
    }
  }
}

void rtlFrameUpdate(f32 frame_time) {
  *(u16 *)&rtltimer1 += (u16)(i32)(rtltimer1adv * frame_time);
  NuTimeBarSlotReset(0, 6);
}
struct RtlLightView {
  char pad0[0x14];
  i32 type;
  char pad1[4];
  f32 radius;
  f32 x, y, z;
  char pad2[0x39 - 0x2c];
  char mask;
  char pad3[0x4c - 0x3a];
};

RtlLightView *rtlFindNearestLight(char *base, NUVEC *pos) {
  i32 best = -1;
  if (base == NULL)
    return NULL;
  struct S {
    char pad[0x4604];
    RtlLightView lights[32];
  };
  S *s = (S *)base;
  for (i32 i = 0; i < 32; i++) {
    if (s->lights[i].mask != 0 && rtl_light_mask != 0 &&
        (rtl_light_mask & s->lights[i].mask) == 0)
      continue;
    if (s->lights[i].type == 0 || s->lights[i].type >= 2)
      continue;
    f32 d = (pos->x - s->lights[i].x) * (pos->x - s->lights[i].x) +
            (pos->y - s->lights[i].y) * (pos->y - s->lights[i].y) +
            (pos->z - s->lights[i].z) * (pos->z - s->lights[i].z);
    if (d < s->lights[i].radius * s->lights[i].radius) {
      if (best == -1)
        best = i;
      else if (s->lights[i].radius < s->lights[best].radius)
        best = i;
    }
  }
  switch (best) {
  case -1:
    return NULL;
  default:
    return &s->lights[best];
  }
}

// from saga-pc gameapi/rtl.cpp
void edrtlCalculateBurnout(BURN_SET *set, f32 *threshold, f32 *intensity,
                           f32 *dispersion, NUVEC *camera_position,
                           f32 frame_time) {
  i32 i;
  f32 nearest_distance = -1.0f;
  i32 nearest_index = -1;
  f32 desired_threshold;
  f32 desired_intensity;
  f32 desired_dispersion;
  if (set == NULL) {
    set = edrtl_edit_burnset;
  }
  if (set == NULL) {
    *threshold = 0.0f;
    *intensity = 0.0f;
    *dispersion = 0.0f;
    return;
  }

  for (i = 0; i < 32; ++i) {
    if (set->burnouts[i].active) {
      f32 distance =
          NuVecDist(camera_position, &set->burnouts[i].position, NULL);
      if (distance < set->burnouts[i].radius + set->burnouts[i].falloff &&
          (nearest_distance < 0.0f || distance < nearest_distance)) {
        nearest_index = i;
        nearest_distance = distance;
      }
    }
  }

  if (nearest_index != -1) {
    if (nearest_distance > set->burnouts[nearest_index].radius) {
      f32 fraction = (nearest_distance - set->burnouts[nearest_index].radius) /
                     set->burnouts[nearest_index].falloff;
      desired_threshold =
          (set->burnouts[nearest_index].threshold * (1.0f - fraction)) +
          (set->parameters.threshold * fraction);
      desired_intensity =
          set->burnouts[nearest_index].intensity * (1.0f - fraction) +
          set->parameters.intensity * fraction;
      desired_dispersion =
          set->burnouts[nearest_index].flare * (1.0f - fraction) +
          set->parameters.dispersion * fraction;
    } else {
      desired_threshold = set->burnouts[nearest_index].threshold;
      desired_intensity = set->burnouts[nearest_index].intensity;
      desired_dispersion = set->burnouts[nearest_index].flare;
    }
  } else {
    desired_threshold = set->parameters.threshold;
    desired_intensity = set->parameters.intensity;
    desired_dispersion = set->parameters.dispersion;
  }

  if (set->snap_next) {
    set->parameters_copy.threshold = desired_threshold;
    *threshold = set->parameters_copy.threshold;
    set->parameters_copy.intensity = desired_intensity;
    *intensity = set->parameters_copy.intensity;
    set->parameters_copy.dispersion = desired_dispersion;
    *dispersion = set->parameters_copy.dispersion;
    set->snap_next = 0;
    return;
  } else {
    f32 step = set->normal_rate * frame_time;
    if (desired_threshold > set->parameters_copy.threshold) {
      set->parameters_copy.threshold =
          (set->parameters_copy.threshold + step) > desired_threshold
              ? desired_threshold
              : (set->parameters_copy.threshold + step);
    } else if (desired_threshold < set->parameters_copy.threshold) {
      set->parameters_copy.threshold =
          desired_threshold > (set->parameters_copy.threshold - step)
              ? desired_threshold
              : (set->parameters_copy.threshold - step);
    }
    if (desired_dispersion > set->parameters_copy.dispersion) {
      set->parameters_copy.dispersion =
          desired_dispersion > (set->parameters_copy.dispersion + step)
              ? desired_dispersion
              : (set->parameters_copy.dispersion + step);
    } else if (desired_dispersion < set->parameters_copy.dispersion) {
      set->parameters_copy.dispersion =
          (set->parameters_copy.dispersion - step) > desired_dispersion
              ? desired_dispersion
              : (set->parameters_copy.dispersion - step);
    }

    if (!set->settling && !set->overshooting_up && !set->overshooting_down) {
      if (desired_intensity >=
          set->overshoot_cutin + set->parameters_copy.intensity) {
        set->overshooting_up = 1;
      } else if (set->parameters_copy.intensity - set->overshoot_cutin >=
                 desired_intensity) {
        set->overshooting_down = 1;
      }
    }

    if (set->overshooting_up || set->overshooting_down) {
      f32 intensity_target;
      step = set->overshoot_rate * frame_time;
      if (set->overshooting_up) {
        intensity_target = desired_intensity + set->overshoot_amount;
        if (intensity_target > set->overbright_cap) {
          intensity_target = desired_intensity > set->overbright_cap
                                 ? desired_intensity
                                 : set->overbright_cap;
        }
      } else {
        intensity_target = desired_intensity - set->overshoot_amount;
        if (intensity_target < set->overdark_cap) {
          intensity_target = set->overdark_cap > desired_intensity
                                 ? desired_intensity
                                 : set->overdark_cap;
        }
      }
      desired_intensity = intensity_target;
    }
    if (desired_intensity > set->parameters_copy.intensity) {
      set->parameters_copy.intensity =
          (set->parameters_copy.intensity + step) > desired_intensity
              ? desired_intensity
              : (set->parameters_copy.intensity + step);
    } else if (desired_intensity < set->parameters_copy.intensity) {
      set->parameters_copy.intensity =
          desired_intensity > (set->parameters_copy.intensity - step)
              ? desired_intensity
              : (set->parameters_copy.intensity - step);
    }
    if (set->settling && desired_intensity == set->parameters_copy.intensity) {
      set->settling = 0;
    }
    if ((set->overshooting_up || set->overshooting_down) &&
        desired_intensity == set->parameters_copy.intensity) {
      set->overshooting_up = 0;
      set->overshooting_down = 0;
      set->settling = 1;
    }
  }
  *threshold = set->parameters_copy.threshold;
  *intensity = set->parameters_copy.intensity;
  *dispersion = set->parameters_copy.dispersion;
}
// from saga-pc gameapi/rtl.cpp
void edrtlCalculateBurnoutEx(BURN_SET *set, BURN_PARAMETERS *parameters,
                             NUVEC *camera_position, f32 frame_time) {
  memcpy(parameters, &set->parameters, sizeof(*parameters));
  edrtlCalculateBurnout(set, &parameters->threshold, &parameters->intensity,
                        &parameters->dispersion, camera_position, frame_time);
}

extern "C" void EdFileSetMedia(i32 media);
extern "C" i32 EdFileOpen(char *filepath, i32 mode);
extern "C" void EdFileSetReadWrongEndianess(i32 value);
extern "C" i32 EdFileReadInt(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" i32 EdFileClose(void);
extern "C" void EdFileReadNuVec(nuvec_s *out);

// from saga-pc gameapi/rtl.cpp (edrtlBurnoutLoadSet)
i32 edrtlBurnoutLoadSet(char *filename, BURN_SET *set) {
  i32 i;
  i32 max_version;
  i32 version;
  i32 count;
  i32 slot;
  max_version = 5;
  if (!set) {
    return 0;
  }
  EdFileSetMedia(1);
  if (EdFileOpen(filename, 0)) {
    EdFileSetReadWrongEndianess(1);
    version = EdFileReadInt();
    if (version > max_version) {
      EdFileSetReadWrongEndianess(0);
      EdFileClose();
      return 0;
    }
    count = EdFileReadInt();
    set->parameters.threshold = EdFileReadFloat();
    set->parameters.intensity = EdFileReadFloat();
    set->parameters.dispersion = EdFileReadFloat();
    if (version >= 2) {
      set->normal_rate = EdFileReadFloat();
      set->overshoot_rate = EdFileReadFloat();
      set->overshoot_cutin = EdFileReadFloat();
      set->overshoot_amount = EdFileReadFloat();
      if (version == 2) {
        set->overshoot_amount = set->overshoot_amount - 1.0;
      }
      set->overbright_cap = EdFileReadFloat();
      set->overdark_cap = EdFileReadFloat();
    } else {
      set->normal_rate = 1.0f;
      set->overshoot_rate = 4.0f;
      set->overshoot_cutin = 0.2f;
      set->overshoot_amount = 0.5f;
      set->overbright_cap = 1.9f;
      set->overdark_cap = 0.0f;
    }
    if (set->active_count + count > 32) {
      count = 32 - set->active_count;
    }
    slot = 0;
    for (i = 0; i < count; ++i) {
      while (set->burnouts[slot].active && slot < 32) {
        ++slot;
      }
      if (slot < 32) {
        set->burnouts[slot].active = 1;
        EdFileReadNuVec(&set->burnouts[slot].position);
        set->burnouts[slot].threshold = EdFileReadFloat();
        set->burnouts[slot].intensity = EdFileReadFloat();
        set->burnouts[slot].flare = EdFileReadFloat();
        set->burnouts[slot].radius = EdFileReadFloat();
        set->burnouts[slot].falloff = EdFileReadFloat();
        set->active_count = set->active_count + 1;
      }
    }
    if (version >= 5) {
      set->parameters.start_angle = EdFileReadFloat();
      set->parameters.min_intensity = EdFileReadFloat();
      set->parameters.end_angle = EdFileReadFloat();
      set->parameters.max_intensity = EdFileReadFloat();
      set->parameters.fragment_glow = EdFileReadFloat();
      set->parameters.source_available = EdFileReadInt();
      set->parameters.source_direction_x = EdFileReadFloat();
      set->parameters.source_direction_y = EdFileReadFloat();
      set->parameters.source_direction_z = EdFileReadFloat();
      set->parameters.source_inner_radius = EdFileReadFloat();
      set->parameters.source_inner_intensity = EdFileReadFloat();
      set->parameters.source_outer_radius = EdFileReadFloat();
      set->parameters.source_outer_intensity = EdFileReadFloat();
      set->parameters.source_falloff_power = EdFileReadFloat();
    }
    EdFileSetReadWrongEndianess(0);
    EdFileClose();
    set->snap_next = 1;
    set->selected_index = -1;
    return 1;
  }
  return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
BURN_SET *edrtlBurnoutLoad(char *filename, VARIPTR *buffer, i32 unused_end) {
  BURN_SET *set;
  buffer->addr = (buffer->addr + 3) & ~3u;
  set = (BURN_SET *)buffer->addr;
  edrtlInitBurnset(set);
  set->loaded = edrtlBurnoutLoadSet(filename, set);
  edrtl_edit_burnset = set;
  buffer->addr += sizeof(BURN_SET);
  return set;
}

i32 Unk_0058f040(void) { return 0; }

extern "C" struct numtx_s vumtx_identity;

struct Unk0058f050 {
  f32 m[16];
  void CopyFromGlobal();
  void CopyFromGlobal2();
};

void Unk0058f050::CopyFromGlobal() {
  NuMtxCopyInline(m, (&vumtx_identity.m00));
}

void Unk0058f050::CopyFromGlobal2() {
  NuMtxCopyInline(m, (&vumtx_identity.m00));
}

void EdRefRTL::GetMemberData(void *object, i32 requested_type, void *data,
                             i32) {
  RTL_LIGHT_VIEW *light = static_cast<RTL_LIGHT_VIEW *>(object);
  CheckType(requested_type);
  switch (member_offset) {
  case 0x80000002:
    sprintf(static_cast<char *>(data), "Light%d", ((i32)light >> 6) & 0xfff);
    break;
  case 0x80000003: {
    f32 *matrix = static_cast<f32 *>(data);
    NuMtxCopyInline(matrix, &vumtx_identity.m00);
    (*(reinterpret_cast<nuvec_s *>(matrix + 12))) = light->position;
    NuMtxAlignZ((numtx_s *)matrix, &light->direction);
    break;
  }
  case 0x80000004:
    *static_cast<i32 *>(data) = light->type;
    break;
  case 0x80000005:
    *static_cast<i32 *>(data) = light->flag_disabled;
    break;
  case 0x80000006:
    *static_cast<i32 *>(data) = light->flag_shadow;
    break;
  case 0x80000007:
    *static_cast<i32 *>(data) = light->flag_specular;
    break;
  case 0x80000008:
    *static_cast<i32 *>(data) = light->flag_extra;
    break;
  case 0x80000009:
    *static_cast<f32 *>(data) = light->inner_radius;
    break;
  case 0x8000000a:
    *static_cast<f32 *>(data) = light->outer_radius;
    break;
  case 0x8000000b:
    *static_cast<i32 *>(data) = static_cast<u16>(light->association_mask);
    break;
  case 0x8000000c:
    *static_cast<i32 *>(data) = static_cast<u16>(light->exclusion_mask);
    break;
  case 0x8000000d:
    *static_cast<i32 *>(data) = light->user_id;
    break;
  case 0x8000000e:
    *static_cast<i32 *>(data) = light->group_id;
    break;
  case 0x8000000f:
    *static_cast<i32 *>(data) = light->modifier;
    break;
  }
}

void __stdcall FUN_0058f250(f32 *m, f32 *p) {
  VuVec pos;
  VuVec dir;
  (*(nuvec_s *)&pos.x) = *(nuvec_s *)p;
  (*(nuvec_s *)&dir.x) = *(nuvec_s *)(p + 3);
  dir *= -g_unk0095e224;
  NuMtxCopyInline(m, &vumtx_identity.m00);
  NuMtxAlignZ((numtx_s *)m, (nuvec_s *)&dir);
  ((VuMtx *)m)->SetTranslation(pos + dir * -0.5f);
}

struct RTL_LIGHT;
struct Unk58f350Light;
void FUN_0058ba30(RTL_SET *set, VARIPTR *buffer, void *buffer_end);
void rtlFree(RTL_LIGHT *light);

struct Unk58f350IV3 {
  i32 a, b, c;
};
Unk58f350IV3 g_unk00969610 = {0, 0, 1065353216};
extern i32 g_unk00a37464;

f32 g_unk0095e228 = 2.0f;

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

extern char Placeable_CurrentLedFile;
f32 g_unk0095e22c = 1.0f;
extern nuvec_s APIObjectZeroMomentumPC;

void *RTLHelper::CreateObject(void *data, i32 index, i32 flags) {
  i32 slot = Placeable_CurrentLedFile;
  if (tables[slot] == 0) {
    tables[slot] = g_unk02a125cc->_AllocPool(
        0x6fac, 1, SOURCE_DIR "\\gameapi\\rtl\\rtleditor.cpp", 0x16d);
    *(i32 *)(tables[slot] + 0x4f84) = 0;
  }
  (*(RTL_LIGHT **)&curr_set) = (RTL_LIGHT *)tables[slot];
  Unk58f350Light *light = (Unk58f350Light *)rtlAlloc();
  if (light != NULL) {
    g_unk00a37464 = 0;
    light->pos = (*(Unk58f350IV3 *)&APIObjectZeroMomentumPC.x);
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
    NuVecRotateX((nuvec_s *)&light->dir.a, (nuvec_s *)&light->dir.a,
                 light->w5a);
    NuVecRotateY((nuvec_s *)&light->dir.a, (nuvec_s *)&light->dir.a,
                 light->w5c);
    light->b79 = -1;
    light->b7a = -1;
    light->b7b = 0;
    light->chain = curr_set->lights;
    light->slot = Placeable_CurrentLedFile;
  }
  return light;
}

void RTLHelper::DestroyObject(void *object, i32 flags) {
  char c = ((char *)object)[0x80];
  (*(RTL_LIGHT **)&curr_set) = (RTL_LIGHT *)tables[c];
  if ((*(RTL_LIGHT **)&curr_set)) {
    rtlFree((RTL_LIGHT *)object);
  }
}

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

struct RTL_SET;

extern RTL_SET *curr_set;
void FUN_0058b970(struct Unk0058b970Elem *e);

struct RtlFog0058f540 {
  f32 start;
  f32 end;
  u32 colour;
  i32 low_quality_density;
  i32 low_quality_colour;
  i32 type;
  u8 depth_of_field_fstop;
  char pad19[0x1c - 0x19];
  f32 radius;
  i32 position[3];
  f32 density;
  f32 start_psp;
  f32 end_psp;
  u8 led_file;
  char pad39[0x3c - 0x39];
  f32 density_wii;
  f32 f40;
  f32 f44;
  char pad48[0x4c - 0x48];
};

struct RtlSet0058f540 {
  char pad0[0x4604];
  RtlFog0058f540 fog[32];
};

static __forceinline RtlFog0058f540 *fogAlloc0058f540() {
  i32 slot = Placeable_CurrentLedFile;
  if (theRTLHelper.tables[slot] == 0) {
    theRTLHelper.tables[slot] = g_unk02a125cc->_AllocPool(
        0x6fac, 1, SOURCE_DIR "\\gameapi\\rtl\\rtleditor.cpp", 0x16d);
    *(i32 *)(theRTLHelper.tables[slot] + 0x4f84) = 0;
  }
  (*(char **)&curr_set) = theRTLHelper.tables[slot];
  if ((*(char **)&curr_set) != 0) {
    for (i32 i = 0; i < 32; ++i) {
      if (((RtlSet0058f540 *)(*(char **)&curr_set))->fog[i].type == 0) {
        return &((RtlSet0058f540 *)(*(char **)&curr_set))->fog[i];
      }
    }
  }
  return 0;
}

void *FogHelper::CreateObject(void *data, i32 index, i32 flags) {
  RtlFog0058f540 *fog = fogAlloc0058f540();
  if (fog != 0) {
    fog->type = 1;
    fog->position[0] = *(i32 *)&APIObjectZeroMomentumPC.x;
    fog->position[1] = *(i32 *)&APIObjectZeroMomentumPC.y;
    fog->position[2] = *(i32 *)&APIObjectZeroMomentumPC.z;
    fog->radius = g_unk0095e22c;
    fog->start = 10.0f;
    fog->end = 100.0f;
    fog->start_psp = 10.0f;
    fog->end_psp = 100.0f;
    fog->colour = 0x80808080;
    fog->low_quality_density = 0;
    fog->low_quality_colour = 0;
    fog->density = 0.0f;
    fog->density_wii = 0.0f;
    fog->f40 = 0.0f;
    fog->f44 = 1.0f;
    fog->depth_of_field_fstop = 1;
    fog->led_file = Placeable_CurrentLedFile;
  }
  return fog;
}

void FogHelper::DestroyObject(void *object, i32 flags) {
  char *p = theRTLHelper.tables[((char *)object)[0x38]];
  (*(char **)&curr_set) = p;
  if (p) {
    FUN_0058b970((struct Unk0058b970Elem *)object);
  }
}
