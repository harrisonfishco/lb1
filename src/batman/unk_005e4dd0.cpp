// The rest of this TU is the Mac's Tubes file (Tubes_Load ..
// Tubes_RegisterGizmo 0x5e5d70); callbacks named by their RegisterGizmo slot.

#include "../gameapi/anim_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gizmo_unk.h"
#include "../gameapi/headtarget.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

struct Unk005e7ab0Entry {
  short a;
  unsigned short b;
};

// GLOBAL: LEGOBATMAN 0x009617e4
extern "C" extern "C" char *Tube_OutputName = "Active";
// GLOBAL: LEGOBATMAN 0x009618a4
i16 ClimbDefault = -1;
// GLOBAL: LEGOBATMAN 0x009618a8
i16 ClimbAlt = -1;
// GLOBAL: LEGOBATMAN 0x009618ac
i16 g_unk009618ac = -1;
// GLOBAL: LEGOBATMAN 0x009618b0
i16 g_unk009618b0 = -1;
// GLOBAL: LEGOBATMAN 0x009618b4
i16 g_unk009618b4 = -1;
// GLOBAL: LEGOBATMAN 0x009618b8
i16 g_unk009618b8 = -1;
// GLOBAL: LEGOBATMAN 0x009618bc
i16 g_unk009618bc = -1;
// GLOBAL: LEGOBATMAN 0x009618c0
i16 g_unk009618c0 = -1;
// GLOBAL: LEGOBATMAN 0x009618c4
i16 g_unk009618c4 = -1;
// GLOBAL: LEGOBATMAN 0x009618c8
i16 g_unk009618c8 = -1;
// GLOBAL: LEGOBATMAN 0x009618cc
i16 g_unk009618cc = -1;
// GLOBAL: LEGOBATMAN 0x009618d0
i16 g_unk009618d0 = -1;
// GLOBAL: LEGOBATMAN 0x009618d4
i16 g_unk009618d4 = -1;
// GLOBAL: LEGOBATMAN 0x009618d8
i16 g_unk009618d8 = -1;
// GLOBAL: LEGOBATMAN 0x009618e0
i16 g_unk009618e0 = -1;
// GLOBAL: LEGOBATMAN 0x009618e4
i16 g_unk009618e4 = -1;
// GLOBAL: LEGOBATMAN 0x009618e8
i16 g_unk009618e8 = -1;
// GLOBAL: LEGOBATMAN 0x009618ec
i16 g_unk009618ec = -1;
// GLOBAL: LEGOBATMAN 0x009618f0
i16 g_unk009618f0 = -1;
// GLOBAL: LEGOBATMAN 0x009618f4
i16 g_unk009618f4 = -1;
// GLOBAL: LEGOBATMAN 0x009618f8
i16 g_unk009618f8 = -1;
// GLOBAL: LEGOBATMAN 0x009618fc
i16 g_unk009618fc = -1;
// GLOBAL: LEGOBATMAN 0x00961900
i16 g_unk00961900 = -1;
// GLOBAL: LEGOBATMAN 0x00961904
i16 g_unk00961904 = -1;
// GLOBAL: LEGOBATMAN 0x00961908
i16 g_unk00961908 = -1;
// GLOBAL: LEGOBATMAN 0x0096190c
i16 g_unk0096190c = -1;
// GLOBAL: LEGOBATMAN 0x00961910
i16 g_unk00961910 = -1;
// GLOBAL: LEGOBATMAN 0x00961914
i16 g_unk00961914 = -1;
// GLOBAL: LEGOBATMAN 0x00961918
i16 g_unk00961918 = -1;
// GLOBAL: LEGOBATMAN 0x0096191c
i16 g_unk0096191c = -1;
// GLOBAL: LEGOBATMAN 0x00961920
i16 g_unk00961920 = -1;
// GLOBAL: LEGOBATMAN 0x00961924
i16 g_unk00961924 = -1;
// GLOBAL: LEGOBATMAN 0x00961928
i16 g_unk00961928 = -1;
// GLOBAL: LEGOBATMAN 0x0096192c
i16 g_unk0096192c = -1;
// GLOBAL: LEGOBATMAN 0x00961930
i16 g_unk00961930 = -1;
// GLOBAL: LEGOBATMAN 0x00961934
i16 g_unk00961934 = -1;
// GLOBAL: LEGOBATMAN 0x00961938
i16 g_unk00961938 = -1;
// GLOBAL: LEGOBATMAN 0x0096193c
i16 g_unk0096193c = -1;
// GLOBAL: LEGOBATMAN 0x00961940
i16 g_unk00961940 = -1;
// GLOBAL: LEGOBATMAN 0x00961944
i16 g_unk00961944 = -1;
// GLOBAL: LEGOBATMAN 0x00961948
i16 g_unk00961948 = -1;
// GLOBAL: LEGOBATMAN 0x0096194c
i16 g_unk0096194c = -1;
// GLOBAL: LEGOBATMAN 0x00961950
i16 g_unk00961950 = -1;
// GLOBAL: LEGOBATMAN 0x00961954
i16 g_unk00961954 = -1;
// GLOBAL: LEGOBATMAN 0x00961958
i16 g_unk00961958 = -1;
// GLOBAL: LEGOBATMAN 0x0096195c
u16 g_unk0096195c = 65535;
// GLOBAL: LEGOBATMAN 0x00961960
i16 g_unk00961960 = -1;
// GLOBAL: LEGOBATMAN 0x00961964
i16 g_unk00961964 = -1;
// GLOBAL: LEGOBATMAN 0x00961968
i16 g_unk00961968 = -1;
// GLOBAL: LEGOBATMAN 0x0096196c
i16 g_unk0096196c = -1;
// GLOBAL: LEGOBATMAN 0x00961970
i16 g_unk00961970 = -1;
// GLOBAL: LEGOBATMAN 0x00961974
i16 g_unk00961974 = -1;
// GLOBAL: LEGOBATMAN 0x00961978
i16 g_unk00961978 = -1;
// GLOBAL: LEGOBATMAN 0x0096197c
i16 g_unk0096197c = -1;
// GLOBAL: LEGOBATMAN 0x00961980
i16 LEGOACT_SUPERCARRY_IDLE = -1;
// GLOBAL: LEGOBATMAN 0x00961984
i16 LEGOACT_SUPERCARRY_WALK = -1;
// GLOBAL: LEGOBATMAN 0x00961988
i16 LEGOACT_SUPERCARRY_THROW = -1;
// GLOBAL: LEGOBATMAN 0x0096198c
i16 LEGOACT_SUPERCARRY_PUTDOWN = -1;
// GLOBAL: LEGOBATMAN 0x00961990
i16 LEGOACT_SUPERCARRY_BASH = -1;
// GLOBAL: LEGOBATMAN 0x00961994
i16 LEGOACT_SUPERCARRY_JUMP = -1;
// GLOBAL: LEGOBATMAN 0x00961998
i16 LEGOACT_SUPERCARRY_LAND = -1;
// GLOBAL: LEGOBATMAN 0x0096199c
i16 g_unk0096199c = -1;
// GLOBAL: LEGOBATMAN 0x009619a0
i16 LEGOACT_SUPERCARRY_FALLLAND = -1;
// GLOBAL: LEGOBATMAN 0x009619a4
i16 ClimbOverride = -1;
// GLOBAL: LEGOBATMAN 0x009619a8
i16 g_unk009619a8 = -1;
// GLOBAL: LEGOBATMAN 0x009619ac
i16 g_unk009619ac = -1;
// GLOBAL: LEGOBATMAN 0x009619b0
i16 g_unk009619b0 = -1;
// GLOBAL: LEGOBATMAN 0x009619b4
i16 g_unk009619b4 = 1;
// GLOBAL: LEGOBATMAN 0x009619b8
i16 g_unk009619b8 = -1;
// GLOBAL: LEGOBATMAN 0x009619bc
i16 g_unk009619bc = -1;
// GLOBAL: LEGOBATMAN 0x009619c0
i16 g_unk009619c0 = -1;
// GLOBAL: LEGOBATMAN 0x009619c4
i16 g_unk009619c4 = -1;
// GLOBAL: LEGOBATMAN 0x009619c8
i16 g_unk009619c8 = -1;
// GLOBAL: LEGOBATMAN 0x009619cc
i16 g_unk009619cc = -1;
// GLOBAL: LEGOBATMAN 0x009619d0
i16 g_unk009619d0 = -1;
// GLOBAL: LEGOBATMAN 0x009619d4
i16 g_unk009619d4 = -1;
// GLOBAL: LEGOBATMAN 0x009619d8
i16 g_unk009619d8 = -1;
// GLOBAL: LEGOBATMAN 0x009619dc
i16 g_unk009619dc = -1;
// GLOBAL: LEGOBATMAN 0x009619e0
i16 g_unk009619e0 = -1;
// GLOBAL: LEGOBATMAN 0x009619e4
i16 g_unk009619e4 = -1;
// GLOBAL: LEGOBATMAN 0x009619e8
i16 g_unk009619e8 = -1;
// GLOBAL: LEGOBATMAN 0x009619ec
i16 g_unk009619ec = -1;
// GLOBAL: LEGOBATMAN 0x009619f0
i16 g_unk009619f0 = -1;
// GLOBAL: LEGOBATMAN 0x009619f4
i16 g_unk009619f4 = -1;
// GLOBAL: LEGOBATMAN 0x009619f8
i16 g_unk009619f8 = -1;
// GLOBAL: LEGOBATMAN 0x009619fc
i16 g_unk009619fc = -1;
// GLOBAL: LEGOBATMAN 0x00961a00
i16 g_unk00961a00 = -1;
// GLOBAL: LEGOBATMAN 0x00961a04
i16 g_unk00961a04 = -1;
// GLOBAL: LEGOBATMAN 0x00961a08
i16 g_unk00961a08 = -1;
// GLOBAL: LEGOBATMAN 0x00961a10
i16 g_unk00961a10 = -1;
// GLOBAL: LEGOBATMAN 0x00961a14
i16 g_unk00961a14 = -1;
// GLOBAL: LEGOBATMAN 0x00961a18
i16 g_unk00961a18 = -1;
// GLOBAL: LEGOBATMAN 0x00961a1c
i16 g_unk00961a1c = -1;
// GLOBAL: LEGOBATMAN 0x00961a20
i16 g_unk00961a20 = -1;
// GLOBAL: LEGOBATMAN 0x00961a24
i16 g_unk00961a24 = -1;
// GLOBAL: LEGOBATMAN 0x00961a28
i16 g_unk00961a28 = -1;
// GLOBAL: LEGOBATMAN 0x00961a2c
i16 g_unk00961a2c = -1;
// GLOBAL: LEGOBATMAN 0x00961a30
i16 g_unk00961a30 = -1;
// GLOBAL: LEGOBATMAN 0x00961a34
i16 g_unk00961a34 = -1;
// GLOBAL: LEGOBATMAN 0x00961a38
i16 g_unk00961a38 = -1;
// GLOBAL: LEGOBATMAN 0x00961a3c
i16 g_unk00961a3c = -1;
// GLOBAL: LEGOBATMAN 0x00961a40
i16 g_unk00961a40 = -1;
// GLOBAL: LEGOBATMAN 0x00961a44
i16 g_unk00961a44 = -1;
// GLOBAL: LEGOBATMAN 0x00961a48
i16 g_unk00961a48 = -1;
// GLOBAL: LEGOBATMAN 0x00961a4c
i16 g_unk00961a4c = -1;
// GLOBAL: LEGOBATMAN 0x00961a50
i16 g_unk00961a50 = -1;
// GLOBAL: LEGOBATMAN 0x00961a54
i16 g_unk00961a54 = -1;
// GLOBAL: LEGOBATMAN 0x00961a58
i16 g_unk00961a58 = -1;
// GLOBAL: LEGOBATMAN 0x00961a5c
i16 g_unk00961a5c = -1;
// GLOBAL: LEGOBATMAN 0x00961a60
i16 g_unk00961a60 = -1;
// GLOBAL: LEGOBATMAN 0x00961a64
i16 g_unk00961a64 = -1;
// GLOBAL: LEGOBATMAN 0x00961a68
i16 g_unk00961a68 = -1;
// GLOBAL: LEGOBATMAN 0x00961a6c
i16 g_unk00961a6c = -1;
// GLOBAL: LEGOBATMAN 0x00961a70
i16 g_unk00961a70 = -1;
// GLOBAL: LEGOBATMAN 0x00961a74
i16 g_unk00961a74 = -1;
// GLOBAL: LEGOBATMAN 0x00961a78
i16 g_unk00961a78 = -1;
// GLOBAL: LEGOBATMAN 0x00961a7c
i16 g_unk00961a7c = -1;
// GLOBAL: LEGOBATMAN 0x00961a80
i16 g_unk00961a80 = -1;
// GLOBAL: LEGOBATMAN 0x00961a84
i16 g_unk00961a84 = -1;
// GLOBAL: LEGOBATMAN 0x00961a88
i16 g_unk00961a88 = -1;
// GLOBAL: LEGOBATMAN 0x00961a8c
u16 g_unk00961a8c = 65535;
// GLOBAL: LEGOBATMAN 0x00961a90
u16 g_unk00961a90 = 65535;
// GLOBAL: LEGOBATMAN 0x00961a94
i16 g_unk00961a94 = -1;
// GLOBAL: LEGOBATMAN 0x00961a98
i16 g_anim0065cc10 = -1;
// GLOBAL: LEGOBATMAN 0x00961a9c
i16 g_unk00961a9c = -1;
// GLOBAL: LEGOBATMAN 0x00961aa0
i16 g_unk00961aa0 = -1;
// GLOBAL: LEGOBATMAN 0x00961aa4
i16 g_unk00961aa4 = -1;
// GLOBAL: LEGOBATMAN 0x00961aa8
i16 g_unk00961aa8 = -1;
// GLOBAL: LEGOBATMAN 0x00961aac
i16 g_unk00961aac = -1;
// GLOBAL: LEGOBATMAN 0x00961ab0
i16 g_unk00961ab0 = -1;
// GLOBAL: LEGOBATMAN 0x00961ab4
i16 g_unk00961ab4 = -1;
// GLOBAL: LEGOBATMAN 0x00961ab8
i16 g_unk00961ab8 = -1;
// GLOBAL: LEGOBATMAN 0x00961abc
i16 g_unk00961abc = -1;
// GLOBAL: LEGOBATMAN 0x00961ac0
i16 g_unk00961ac0 = -1;
// GLOBAL: LEGOBATMAN 0x00961ac4
i16 g_unk00961ac4 = -1;
// GLOBAL: LEGOBATMAN 0x00961ac8
i16 g_unk00961ac8 = -1;
// GLOBAL: LEGOBATMAN 0x00961acc
i16 g_unk00961acc = -1;
// GLOBAL: LEGOBATMAN 0x00961ad0
i16 g_unk00961ad0 = -1;
// GLOBAL: LEGOBATMAN 0x00961ad4
i16 g_unk00961ad4 = -1;
// GLOBAL: LEGOBATMAN 0x00961ad8
i16 g_unk00961ad8 = -1;
// GLOBAL: LEGOBATMAN 0x00961adc
i16 g_unk00961adc = -1;
// GLOBAL: LEGOBATMAN 0x00961ae0
i16 DAT_00961ae0 = -1;
// GLOBAL: LEGOBATMAN 0x00961ae4
i16 g_unk00961ae4 = -1;
// GLOBAL: LEGOBATMAN 0x00961ae8
i16 g_unk00961ae8 = -1;
// GLOBAL: LEGOBATMAN 0x00961aec
i16 g_unk00961aec = -1;
// GLOBAL: LEGOBATMAN 0x00961af0
i16 g_unk00961af0 = -1;
// GLOBAL: LEGOBATMAN 0x00961af4
i16 g_unk00961af4 = -1;
// GLOBAL: LEGOBATMAN 0x00961af8
i16 DAT_00961af8 = -1;
// GLOBAL: LEGOBATMAN 0x00961afc
i16 g_unk00961afc = -1;
// GLOBAL: LEGOBATMAN 0x00961b00
i16 g_unk00961b00 = -1;
// GLOBAL: LEGOBATMAN 0x00961b04
i16 g_unk00961b04 = -1;
// GLOBAL: LEGOBATMAN 0x00961b08
i16 g_unk00961b08 = -1;
// GLOBAL: LEGOBATMAN 0x00961b0c
i16 g_unk00961b0c = -1;
// GLOBAL: LEGOBATMAN 0x00961b10
u16 g_unk00961b10 = 65535;
// GLOBAL: LEGOBATMAN 0x00961b14
i16 g_unk00961b14 = -1;
// GLOBAL: LEGOBATMAN 0x00961b18
i16 g_unk00961b18 = -1;
// GLOBAL: LEGOBATMAN 0x00961b1c
i16 g_unk00961b1c = -1;
// GLOBAL: LEGOBATMAN 0x00961b20
i16 g_unk00961b20 = -1;
// GLOBAL: LEGOBATMAN 0x00961b24
i16 g_unk00961b24 = -1;
// GLOBAL: LEGOBATMAN 0x00961b28
u16 g_961b28 = 65535;
// GLOBAL: LEGOBATMAN 0x00961b2c
u16 g_961b2c = 65535;
// GLOBAL: LEGOBATMAN 0x00961b30
i32 g_unk00961b30 = 1;
// GLOBAL: LEGOBATMAN 0x00961b34
static f32 HeadMovementThreshold = 0.0017453294f;
// GLOBAL: LEGOBATMAN 0x00961be0
static f32 CloakMovementRecoverRate = 2.0f;
// GLOBAL: LEGOBATMAN 0x00961be4
static f32 CloakMovementFallRate = 2.0f;
// GLOBAL: LEGOBATMAN 0x00961be8
static f32 HairMovementRecoverRate = 2.0f;
// GLOBAL: LEGOBATMAN 0x00961bec
static f32 HairMovementFallRate = 2.0f;
// GLOBAL: LEGOBATMAN 0x00961bf0
static f32 HairMovementFallAngle = -1.8325958f;
// GLOBAL: LEGOBATMAN 0x00ac74fc
u16 g_unk00ac74fc = 0;
// GLOBAL: LEGOBATMAN 0x00ac757c
i32 (*g_unk00ac757c)(char *, i32) = 0;
// GLOBAL: LEGOBATMAN 0x00ac7580
Unk005e7ab0Entry *g_unk00ac7580 = 0;
// GLOBAL: LEGOBATMAN 0x00ac7584
int g_unk00ac7584 = 0;
// GLOBAL: LEGOBATMAN 0x00ac7588
static f32 HairMovementRestAngle = 0.0f;

typedef struct TUBE_s {
  char name[0x10];  // 0x00
  u32 special[3];   // 0x10, nuhspecial_s
  nuvec_s position; // 0x1c
  f32 f28;          // 0x28
  f32 height;       // 0x2c
  f32 radius;       // 0x30
  f32 f34;          // 0x34
  f32 top;          // 0x38
  f32 radius_sq;    // 0x3c
  f32 f40;          // 0x40
  u8 active : 1;    // 0x44
  u8 visible : 1;   // 0x44 bit 1
  u8 b2 : 1;
  u8 reversed : 1; // 0x44 bit 3
  u8 b4 : 1;       // 0x44 bit 4
  u8 b5 : 1;       // 0x44 bit 5
  u8 pad45[0x48 - 0x45];
  u32 occupied_object_masks[2]; // 0x48
} TUBE;

typedef struct TUBEPROGRESS_s {
  u32 visible[1]; // 0x00
  u32 active[1];  // 0x04
} TUBEPROGRESS;

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

extern "C" i32 EdFileReadInt(void);
extern "C" char EdFileReadChar(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name);
int NuSpecialExistsFn(nuhspecial_s *sp);

// FUNCTION: LEGOBATMAN 0x005e4f80
i32 Tubes_Load(void *world_ptr, void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  i32 i = 0;
  if (world->tube_count == 0) {
    i32 version = EdFileReadInt();
    world->tube_count = EdFileReadInt();
    TUBE *tube = world->tubes;
    for (i = 0; i < world->tube_count; i++, tube++) {
      EdFileRead(tube->name, 0x10);
      EdFileReadNuVec(&tube->position);
      tube->height = EdFileReadFloat();
      tube->radius = EdFileReadFloat();
      if (version >= 2)
        tube->b2 = EdFileReadChar() != 0;
      else
        tube->b2 = 0;
      tube->f34 = 1.25f;
      if (version >= 3) {
        i32 len = EdFileReadChar();
        if (len != 0) {
          char name[0x100] = {0};
          EdFileRead(name, len);
          NuSpecialFind(world->scn140, (nuhspecial_s *)world->tubes[i].special,
                        name, 0);
          if (!NuSpecialExistsFn((nuhspecial_s *)world->tubes[i].special))
            memset(world->tubes[i].special, 0, sizeof(world->tubes[i].special));
        }
      }
      if (version >= 4)
        tube->b4 = EdFileReadChar() != 0;
      else
        tube->b4 = 0;
      if (version >= 5) {
        tube->b5 = EdFileReadChar() != 0;
        tube->f28 = EdFileReadFloat();
      } else {
        tube->b5 = 0;
        tube->f28 = 0.0f;
      }
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005e5140
void *Tubes_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  world->tubes = NULL;
  world->tube_count = 0;
  if (world->current_level->max_tubes > 0) {
    world->buf104.addr = (world->buf104.addr + 0xf) & ~0xf;
    world->tubes = (TUBE *)world->buf104.void_ptr;
    world->buf104.addr += world->current_level->max_tubes * sizeof(TUBE);
  }
  return world->tubes;
}

// FUNCTION: LEGOBATMAN 0x005e5190
void Tube_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo != NULL)
    ((TUBE *)gizmo->object)->active = active != 0;
}

// FUNCTION: LEGOBATMAN 0x005e51b0
i32 Tube_ActivateRev(GIZMO *gizmo, i32 value, i32 query) {
  if (gizmo == NULL || gizmo->object == NULL)
    return 0;
  TUBE *tube = (TUBE *)gizmo->object;
  if (query & 1)
    return value != tube->reversed;
  if (value) {
    tube->active = 0;
    tube->reversed = 1;
    return 1;
  }
  tube->reversed = 0;
  tube->active = 1;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005e5210
void Tube_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo != NULL)
    ((TUBE *)gizmo->object)->visible = visible != 0;
}

struct Unk005e5230Obj {
  u8 pad00[0x20];
  f32 f20;
  u8 pad24[0x2c - 0x24];
  f32 f2c;
  f32 f30;
  u8 pad34[4];
  f32 f38;
  f32 f3c;
  u8 pad40[4];
  u8 flags; // 0x44
};

// FUNCTION: LEGOBATMAN 0x005e5230
static __declspec(noinline) void Unk_005e5230(Unk005e5230Obj *obj) {
  obj->flags |= 3;
  obj->f38 = obj->f2c + obj->f20;
  obj->f3c = obj->f30 * obj->f30;
}

// Keeps Unk_005e5230 alive and static until its caller is in this file.
void Unk_InlineUser_005e5230(Unk005e5230Obj *obj) { Unk_005e5230(obj); }

// FUNCTION: LEGOBATMAN 0x005e5250
void Tubes_Reset(void *world_ptr, void *unused, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  TUBEPROGRESS *progress = (TUBEPROGRESS *)progress_ptr;
  if (world == NULL)
    return;
  TUBE *tube = world->tubes;
  if (tube == NULL)
    return;
  for (i32 i = 0; i < world->tube_count; i++, tube++) {
    tube->top = tube->height + tube->position.y;
    tube->active = 1;
    tube->visible = 1;
    tube->radius_sq = tube->radius * tube->radius;
    if (progress != NULL && i < 32) {
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      tube->visible = (progress->visible[word] & bit) != 0;
      tube->active = (progress->active[word] & bit) != 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005e5300
void Tubes_Draw(void *world, void *unused, f32 dt) {}

// FUNCTION: LEGOBATMAN 0x005e5310
i32 Tubes_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL)
    return world->current_level->max_tubes;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005e5330
void Tubes_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr,
                     void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  for (i32 i = 0; i < world->tube_count; i++) {
    if (NuStrLen(world->tubes[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &world->tubes[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x005e53a0
char *Tube_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((TUBE *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x005e53b0
i32 Tube_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
  TUBE *tube = (TUBE *)gizmo->object;
  if (tube->visible && tube->active)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005e53d0
char *Tube_GetOutputName(GIZMO *gizmo, i32 output) { return Tube_OutputName; }

// FUNCTION: LEGOBATMAN 0x005e53e0
i32 Tube_GetNumOutputs(GIZMO *gizmo) { return 1; }

// FUNCTION: LEGOBATMAN 0x005e53f0
void *Tubes_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(TUBEPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x005e5410
void Tubes_ClearProgress(void *world, void *progress_ptr) {
  TUBEPROGRESS *progress = (TUBEPROGRESS *)progress_ptr;
  if (progress != NULL) {
    progress->visible[0] = 0xffffffff;
    progress->active[0] = 0xffffffff;
  }
}

// FUNCTION: LEGOBATMAN 0x005e5430
void Tubes_StoreProgress(void *world_ptr, void *unused, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  TUBEPROGRESS *progress = (TUBEPROGRESS *)progress_ptr;
  if (progress == NULL)
    return;
  Tubes_ClearProgress(NULL, progress);
  if (world != NULL && world->tubes != NULL) {
    TUBE *tube = world->tubes;
    for (i32 i = 0; i < world->tube_count; i++, tube++) {
      if (i >= 32)
        break;
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      if (!tube->visible)
        progress->visible[word] &= ~bit;
      if (!tube->active)
        progress->active[word] &= ~bit;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005e54b0
nuvec_s *Tube_GetPos(GIZMO *gizmo) {
  if (gizmo == NULL)
    return NULL;
  return &((TUBE *)gizmo->object)->position;
}

i32 Tubes_Load(void *world, void *unused);
void Tubes_Update(void *world, void *unused, f32 dt);

struct BitsObj005e57f0 {
  u8 pad0[0x48];
  u32 bits[1];
};

struct Unk005e54c0A {
  char pad0[0x30];
  f32 f30;
  char pad34[4];
  f32 f38;
  char pad3c[0x90 - 0x3c];
  f32 f90;
  char pad94[0x9c - 0x94];
  f32 f9c;
  char pada0[0xe0 - 0xa0];
  f32 fe0;
};
struct Unk005e54c0B {
  char pad0[0x1c];
  f32 f1c;
  f32 f20;
  f32 f24;
  char pad28[0x30 - 0x28];
  f32 f30;
  char pad34[4];
  f32 f38;
  char pad3c[0x44 - 0x3c];
  u32 flags;
};

// FUNCTION: LEGOBATMAN 0x005e54c0
i32 FUN_005e54c0(Unk005e54c0A *a, Unk005e54c0B *b, f32 *out, i32 force) {
  if (a == 0 || b == 0 || (b->flags & 0x20))
    return 0;
  if (force == 0) {
    if (a->f9c < b->f20)
      return 0;
    if (a->f90 > b->f38)
      return 0;
  }
  f32 dx = a->f30 - b->f1c;
  f32 dz = a->f38 - b->f24;
  f32 d2 = dx * dx + dz * dz;
  f32 r = a->fe0 + b->f30;
  if (d2 > r * r)
    return 0;
  if (out != 0)
    *out = d2;
  return 1;
}

struct Unk5e5570P24 {
  char pad0[0x13c];
  u32 flags; // 0x13c
};
struct Unk5e5570P54 {
  char pad0[0x24];
  Unk5e5570P24 *p24; // 0x24
};
struct Unk5e5570Obj {
  char pad0[0x54];
  Unk5e5570P54 *p54; // 0x54
  char pad58[0x80 - 0x58];
  f32 x80;
  f32 y80;
  f32 z80;
  char pad8c[0x17c - 0x8c];
  f32 f17c;
  char pad180[0x188 - 0x180];
  f32 f188;
  char pad18c[0x1dc - 0x18c];
  f32 radius;
};

struct __declspec(align(16)) NUVEC4 {
  f32 x, y, z, w;

  NUVEC4() {}
  f32 Length() const;
  NUVEC4 operator-(const NUVEC4 &o) const;
};

// Header inline (its out-of-line copy is 0x004b8380).
inline NUVEC4 operator*(f32 s, const NUVEC4 &v) {
  NUVEC4 r;
  r.x = v.x * s;
  r.y = v.y * s;
  r.z = v.z * s;
  return r;
}

// FUNCTION: LEGOBATMAN 0x005e5570
i32 FUN_005e5570(Unk5e5570Obj *player, TUBE *tube, f32 *out, i32 force) {
  if (tube == 0 || player == 0) {
    return 0;
  }
  if (tube->b5 == 0) {
    if (player->p54->p24->flags & 0x2000) {
      return 0;
    }
    if (force == 0) {
      if (player->f188 < tube->position.y) {
        return 0;
      }
      if (player->f17c > tube->top) {
        return 0;
      }
    }
    f32 dx = player->x80 - tube->position.x;
    f32 dz = player->z80 - tube->position.z;
    f32 d2 = dx * dx + dz * dz;
    f32 r = player->radius + tube->radius;
    if (d2 > r * r) {
      return 0;
    }
    if (out != 0) {
      *out = d2;
    }
    return 1;
  }
  NUVEC4 pos;
  NUVEC4 p;
  NUVEC4 delta;
  NUVEC4 dir;
  pos.x = tube->position.x;
  pos.y = tube->position.y;
  pos.z = tube->position.z;
  p.x = player->x80;
  p.y = player->y80;
  p.z = player->z80;
  delta.x = p.x - pos.x;
  delta.y = p.y - pos.y;
  delta.z = p.z - pos.z;
  dir.x = NuSinApprox((i32)(tube->f28 * (f64)182.04445f));
  dir.y = 0.0f;
  dir.z = NuSinApprox(0x4000 - (i32)(tube->f28 * (f64)-182.04445f));
  dir.w = 1.0f;
  f32 dot = dir.x * delta.x + delta.y * 0.0 + dir.z * delta.z;
  if (dot < 0.0f || tube->height < dot) {
    return 0;
  }
  f32 dist = (delta - dot * dir).Length();
  if (dist > tube->radius) {
    return 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005e5790
TUBE *FUN_005e5790(WORLDINFO_s *world, Unk5e5570Obj *object,
                   i32 ignore_height) {
  TUBE *tube = world->tubes;
  i32 index;

  if (tube != NULL) {
    for (index = 0; index < world->tube_count; ++index, ++tube) {
      if (tube->visible && tube->active && !tube->b2 &&
          FUN_005e5570(object, tube, NULL, ignore_height) != 0) {
        return tube;
      }
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x005e57f0
void BitsObj005e57f0Set(BitsObj005e57f0 *o, i32 idx) {
  o->bits[idx / 32] |= 1 << (idx & 0x1f);
}

// FUNCTION: LEGOBATMAN 0x005e5820
i32 BitsObj005e57f0Test(BitsObj005e57f0 *o, i32 idx) {
  return (o->bits[idx / 32] & (1 << (idx & 0x1f))) != 0;
}

struct GameObject_s;
void Player_ClearContext(struct GameObject_s *obj, i32 mode);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

struct Unk5e5850Obj {
  char pad0[0x80];
  nuvec_s v80; // 0x80
  char pad8c[0x1fc - 0x8c];
  u8 b1fc; // 0x1fc
  char pad1fd[0x9bc - 0x1fd];
  TUBE *link; // 0x9bc
  i32 i9c0;   // 0x9c0
  i32 i9c4;   // 0x9c4
  char pad9c8[0x9db - 0x9c8];
  signed char slot; // 0x9db
  char pad9dc[0x131c - 0x9dc];
  u8 b131c; // 0x131c
  char pad131d[0x1418 - 0x131d];
  u32 flags1418; // 0x1418
};

struct HeadCharInfo {
  u32 pad0[2];
  u64 flags; // 0x08
};
// GLOBAL: LEGOBATMAN 0x0094176c
struct CHARCONTEXTINFO_s;
extern CHARCONTEXTINFO_s *CInfo;
// GLOBAL: LEGOBATMAN 0x00960474
extern i32 g_unk00960474;
// GLOBAL: LEGOBATMAN 0x0096058c
extern i32 g_unk0096058c;

// FUNCTION: LEGOBATMAN 0x005e5850
void FUN_005e5850(GameObject_s *obj_, WORLDINFO_s *world) {
  Unk5e5850Obj *obj = (Unk5e5850Obj *)obj_;
  i32 i;
  if (obj == 0 || (obj->flags1418 & 0x8000000) != 0) {
    return;
  }
  if (g_unk00960478 != -1 && obj->slot == g_unk00960478 && obj->link != 0) {
    if (FUN_005e5570((Unk5e5570Obj *)obj, obj->link, 0, 0) == 0) {
      obj->link = 0;
    }
    return;
  }
  if (g_unk00960474 == -1) {
    return;
  }
  if (obj->slot == g_unk00960474) {
    if (FUN_005e5570((Unk5e5570Obj *)obj, obj->link, 0, 0) == 0) {
      obj->slot = -1;
    }
    return;
  }
  if ((((HeadCharInfo *)CInfo)[obj->slot].flags & 0x400000) != 0) {
    return;
  }
  TUBE *t = world->tubes;
  if (t != 0) {
    for (i = 0; i < world->tube_count; i++, t++) {
      if (t->visible && t->active && !t->b2 &&
          (FUN_005e5570((Unk5e5570Obj *)obj, t, 0, 0) != 0 ||
           (obj->i9c0 == 5 && obj->i9c4 != 0))) {
        g_unk00ac74fc = 0;
        if (!t->b5 && g_unk00960478 != -1 && obj->slot == g_unk00960478) {
          obj->link = t;
          g_unk00ac74fc = 1;
          return;
        }
        Player_ClearContext((struct GameObject_s *)obj, 0);
        obj->link = t;
        if (g_unk00ac74fc != 0 || (!t->b4 && obj->slot != g_unk0096058c)) {
          obj->slot = (u8)g_unk00960474;
          obj->b131c = 0;
        }
        if ((obj->b1fc & 0x80) != 0 && t->f40 == 0.0f) {
          t->f40 = 4.0f;
          GameAudio_PlaySfx(6, &obj->v80, 0, 0);
        }
        return;
      }
    }
  }
}

struct Unk5e5a20Link {
  char pad0[0x44];
  u32 flags;
};
struct Unk5e5a20Obj {
  char pad0[0x9bc];
  Unk5e5a20Link *link;
  char pad9c0[0x9db - 0x9c0];
  signed char slot;
};

// FUNCTION: LEGOBATMAN 0x005e5a20
int FUN_005e5a20(Unk5e5a20Obj *o) {
  if (g_unk00960474 != -1 && o->slot == g_unk00960474 && o->link != 0 &&
      (o->link->flags & 0x10) == 0) {
    return 1;
  }
  if (g_unk00960478 != -1 && o->slot == g_unk00960478 && o->link != 0) {
    return 1;
  }
  return 0;
}

struct TubeCharModel {
  u8 pad0[4];
  u8 flags4;
};
struct TubeObj {
  u8 pad0[0x54];
  TubeCharModel *model; // 0x54
  u8 pad58[0x80 - 0x58];
  nuvec_s pos; // 0x80
  u8 pad8c[0x1fc - 0x8c];
  u32 flags1fc; // 0x1fc
  f32 move_x;   // 0x200
  u8 pad204[4];
  f32 move_z; // 0x208
  u8 pad20c[0x257 - 0x20c];
  u8 dead; // 0x257
  u8 pad258;
  u8 object_id; // 0x259
  u8 pad25a[0x8b4 - 0x25a];
  nuvec_s contact_normal; // 0x8b4
  u8 pad8c0[0x13c4 - 0x8c0];
  nuvec_s *context_target; // 0x13c4
  u8 pad13c8[0x15b0 - 0x13c8];
  i16 id; // 0x15b0
  u8 pad15b2[0x15c0 - 0x15b2];
  u8 contact_count; // 0x15c0
  u8 pad15c1[0x1648 - 0x15c1];
};
struct GAMECHARACTERDATA_s {
  u8 pad0[0x144];
  u32 flags144;
  u8 pad148[0x240 - 0x148];
};
extern GAMECHARACTERDATA_s *GCDataList;
struct CableTargetView;
extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;
i32 GameAudio_GetPlrSfxBits(void *object_ptr);
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);

static __forceinline f32 TubesFabs(f32 f) {
  u32 bits = *(u32 *)&f & 0x7fffffff;
  return *(f32 *)&bits;
}

// from saga-pc legoapi/tubes.cpp (Tubes_Update)
// FUNCTION: LEGOBATMAN 0x005e5a80
void Tubes_Update(void *world_ptr, void *unused, f32 dt) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  TUBE *tube;
  i32 i;
  i32 j;
  if (world == NULL || world->tubes == NULL) {
    return;
  }
  tube = world->tubes;
  for (i = 0; i < world->tube_count; ++i, ++tube) {
    if (NuSpecialExistsFn((nuhspecial_s *)tube->special)) {
      tube->position = *NuSpecialGetDrawPos((nuhspecial_s *)tube->special);
    }
    if (tube->f40 > 0.0f) {
      tube->f40 -= dt;
    }
    if (tube->f40 < 0.0f) {
      tube->f40 = 0.0f;
    }
    if (tube->b2 && tube->active && tube->visible) {
      TubeObj *object;
      GameAudio_PlaySfx(0x41, &tube->position, 0, 0);
      object = (TubeObj *)Obj;
      for (j = 0; j < HIGHGAMEOBJECT; ++j, ++object) {
        f32 distance;
        f32 tx;
        f32 tz;
        f32 inverse;
        u16 angle;
        if ((object->flags1fc & 1) == 0 || (object->flags1fc & 0x1000) == 0 ||
            object->dead != 0 || !(object->model->flags4 & 0x10) ||
            (GCDataList[object->id].flags144 & 0x100000)) {
          continue;
        }
        if (FUN_005e5570((Unk5e5570Obj *)object, tube, &distance, 0) == 0) {
          continue;
        }
        nuvec_s *object_pos = &object->pos;
        tx = tube->position.x - object_pos->x;
        tz = tube->position.z - object_pos->z;
        angle = (u16)NuAtan2D(tx, tz);
        object->move_x = NuSinApprox(angle);
        object->move_z = NuSinApprox(angle + 0x4000);
        object->context_target = &tube->position;
        if (BitsObj005e57f0Test((BitsObj005e57f0 *)tube, object->object_id) !=
                0 ||
            object->contact_count == 0 || !(distance < 0.1224999949336052)) {
          continue;
        }
        f32 ny = TubesFabs(object->contact_normal.y);
        if (ny < NuSinApprox(0x78e3)) {
          inverse = 1.0f / NuFsqrt(distance);
          tx *= inverse;
          tz *= inverse;
          if (tx * object->contact_normal.x + tz * object->contact_normal.z <
              -NuSinApprox(0x471c)) {
            GameAudio_PlaySfx(0x41, object_pos, GameAudio_GetPlrSfxBits(object),
                              0);
            BitsObj005e57f0Set((BitsObj005e57f0 *)tube, object->object_id);
          }
        }
      }
    }
    memset(tube->occupied_object_masks, 0, sizeof(tube->occupied_object_masks));
  }
}

// FUNCTION: LEGOBATMAN 0x005e5d70
ADDGIZMOTYPE *Tubes_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00961890
  static char *name = "Tube";
  // GLOBAL: LEGOBATMAN 0x00ac7500
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(TUBEPROGRESS);
  addtype.fns.get_max_gizmos_fn = Tubes_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = Tubes_AddGizmos;
  addtype.fns.early_update_fn = NULL;
  addtype.fns.late_update_fn = Tubes_Update;
  addtype.fns.draw_fn = Tubes_Draw;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = Tube_GetGizmoName;
  addtype.fns.get_output_fn = Tube_GetOutput;
  addtype.fns.get_output_name_fn = Tube_GetOutputName;
  addtype.fns.get_num_outputs_fn = Tube_GetNumOutputs;
  addtype.fns.activate_fn = Tube_Activate;
  addtype.fns.activate_rev_fn = Tube_ActivateRev;
  addtype.fns.set_visibility_fn = Tube_SetVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = Tube_GetPos;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = Tubes_AllocateProgressData;
  addtype.fns.clear_progress_fn = Tubes_ClearProgress;
  addtype.fns.store_progress_fn = Tubes_StoreProgress;
  addtype.fns.reset_fn = Tubes_Reset;
  addtype.fns.reserve_buffer_space_fn = Tubes_ReserveBufferSpace;
  addtype.fns.load_fn = Tubes_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  return &addtype;
}
struct HeadAnimCfg {
  u32 pad0;
  u32 flags; // 0x04
  u32 pad8[7];
  u8 event[4]; // 0x24
};
struct HeadModel {
  u32 pad0[2];
  HeadAnimCfg **configs; // 0x08
  void **anims;          // 0x0c
};
struct HeadGameChar {
  u32 pad0[0x39];
  f32 head_yaw_limit;   // 0xe4
  f32 head_pitch_limit; // 0xe8
  f32 head_turn_rate;   // 0xec
  f32 lean_max;         // 0xf0
  f32 lean_min;         // 0xf4
  u32 padf8[20];
  u32 flags148; // 0x148
  u32 pad14c[50];
  i8 head_locator; // 0x214
  i8 pad215[8];
  i8 head_joint;    // 0x21d
  i8 cloak_joint;   // 0x21e
  i8 cloak_joint_2; // 0x21f
};
struct HeadCharData {
  u32 pad0;
  u32 model_flags; // 0x04
  u32 pad8[7];
  HeadGameChar *gc; // 0x24
};
struct HeadJoint {
  f32 rx, ry, rz;
  u32 pad0c[6];
  i16 rot_max[3]; // 0x24
  i16 rot_min[3]; // 0x2a
  u8 joint;       // 0x30
  u8 flags;       // 0x31
  u16 pad32;
};
struct HeadApiCharSys {
  u32 pad0[2];
  i32 model_id_capacity; // 0x08
};
struct HeadObj {
  u32 pad0[2];
  f32 time_a; // 0x08
  f32 time_b; // 0x0c
  u32 pad10[10];
  u8 pflags;     // 0x38
  u8 blending;   // 0x39
  i16 blend_src; // 0x3a
  i16 blend_tgt; // 0x3c
  i16 anim;      // 0x3e
  u32 pad40[4];
  HeadModel *model;    // 0x50
  HeadCharData *cdata; // 0x54
  u32 pad58[0x260];
  u8 pad9d8[3];
  i8 context; // 0x9db
  u32 pad9dc[0x6f];
  numtx_s loc[32]; // 0xb98
  u32 pad1398[30];
  u32 flags1410; // 0x1410
  u32 pad1414[23];
  HeadJoint ovr[3]; // 0x1470
  nuvec_s *target;  // 0x150c
  nuvec_s pos;      // 0x1510
  f32 f151c;
  f32 f1520;
  u32 pad1524[27];
  i8 pad1590;
  i8 prio; // 0x1591
  u8 pad1592[0x15c5 - 0x1592];
  u8 count; // 0x15c5
};

struct APICHARSYS_s;
// GLOBAL: LEGOBATMAN 0x00a94740
extern APICHARSYS_s *apicharsys;
void PlayFootStepSfx(GameObject_s *object);

// FUNCTION: LEGOBATMAN 0x005e5e90
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// FUNCTION: LEGOBATMAN 0x005e5eb0
void AddFootSteps(HeadObj *object) {
  HeadAnimCfg *config;
  i32 valid_interval;
  i32 crossed;
  f32 frame;
  f32 previous;
  f32 current;
  i32 index;
  if (object->blending != 0) {
    return;
  }
  index = object->anim;
  if (index == -1 || object->model->anims[index] == NULL) {
    return;
  }
  config = object->model->configs[index];
  if ((config->flags & 0x100) == 0) {
    return;
  }
  previous = object->time_b;
  current = object->time_a;
  if (current == previous) {
    return;
  }
  crossed = 0;
  valid_interval = 0;
  if ((object->pflags & 2) != 0) {
    if (previous > current) {
      valid_interval = 1;
    }
  } else if (previous < current) {
    valid_interval = 1;
  }
  if ((config->flags & 0x800) != 0) {
    frame = (f32)config->event[0];
    if (frame >= 1.0f && valid_interval) {
      if (frame <= current) {
        if (previous > current) {
          crossed = 1;
        } else if (frame > previous) {
          crossed = 1;
        }
      } else if (previous > current) {
        if (frame > previous) {
          crossed = 1;
        }
      }
    }
  }
  if ((config->flags & 0x800) != 0) {
    frame = (f32)config->event[1];
    if (frame >= 1.0f && valid_interval) {
      if (frame <= current) {
        if (previous > current) {
          crossed = 1;
        } else if (frame > previous) {
          crossed = 1;
        }
      } else if (previous > current) {
        if (frame > previous) {
          crossed = 1;
        }
      }
    }
  }
  frame = (f32)config->event[2];
  if (frame >= 1.0f && valid_interval) {
    if (frame <= current) {
      if (previous > current) {
        crossed = 1;
      } else if (frame > previous) {
        crossed = 1;
      }
    } else if (previous > current) {
      if (frame > previous) {
        crossed = 1;
      }
    }
  }
  frame = (f32)config->event[3];
  if (frame >= 1.0f && valid_interval) {
    if (frame <= current) {
      if (previous > current) {
        crossed = 1;
      } else if (frame > previous) {
        crossed = 1;
      }
    } else if (previous > current) {
      if (frame > previous) {
        crossed = 1;
      }
    }
  }
  if (crossed) {
    PlayFootStepSfx((GameObject_s *)object);
  }
}

// FUNCTION: LEGOBATMAN 0x005e6150
void SetHeadTarget(HeadObj *o, nuvec_s *target, i8 prio, f32 a4, f32 a5,
                   f32 a6) {
  if (target != 0) {
    if (o->target == 0 || (target != o->target && prio >= o->prio)) {
      i32 q = qrand();
      o->target = target;
      o->prio = prio;
      f32 r = (f32)((f64)q * (f64)(1.0f / 65535.0f));
      f32 v = (1.0f - r) * a5 + r * a6;
      o->f151c = v + a4;
      o->f1520 = v;
    }
    o->pos = *o->target;
  } else {
    o->f151c = 0.0f;
    o->target = 0;
    o->f1520 = 0.0f;
    o->prio = 0;
  }
}

struct Unk5e6220Inner {
  char pad0[0x24];
  char *p24;
};

struct Unk5e6220B {
  char pad0[0x54];
  Unk5e6220Inner *p54;
};

// FUNCTION: LEGOBATMAN 0x005e6220
void SetObjAsHeadTarget(GameObject_s *object, GameObject_s *target,
                        i32 priority, f32, f32, f32) {
  HeadObj *a = (HeadObj *)object;
  Unk5e6220B *b = (Unk5e6220B *)target;
  if (a != 0 && b != 0 && b->p54 != 0) {
    i32 idx = (i8)b->p54->p24[0x214];
    if (idx != -1)
      SetHeadTarget(a, (nuvec_s *)((char *)b + idx * 64 + 0xbc8), 3, 1.0f, 0.0f,
                    0.0f);
    else
      SetHeadTarget(a, (nuvec_s *)((char *)b + 0x80), 3, 1.0f, 0.0f, 0.0f);
  }
}

// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
f32 NuAtan2(f32 x, f32 y);

// FUNCTION: LEGOBATMAN 0x005e6280
static void HeadMovementLegacy(HeadObj *object) {
  f32 first;
  f32 second;
  f32 blend;
  f32 angle;
  i32 allowed;
  i16 animation;
  nuvec_s direction;

  allowed = 1;
  if (object->count >= 3 || object->cdata->gc->head_joint == -1) {
    return;
  }
  first = 0.0f;
  second = 0.0f;
  if (object->blending) {
    animation = object->blend_tgt;
    if (animation >= 0 &&
        animation < ((HeadApiCharSys *)apicharsys)->model_id_capacity &&
        object->model->anims[animation] != NULL &&
        (object->model->configs[animation]->flags & 0x40) != 0) {
      allowed = 0;
    } else {
      animation = object->blend_src;
      if (animation >= 0 &&
          animation < ((HeadApiCharSys *)apicharsys)->model_id_capacity &&
          object->model->anims[animation] != NULL &&
          (object->model->configs[animation]->flags & 0x40) != 0) {
        allowed = 0;
      }
    }
  } else {
    animation = object->anim;
    if (animation >= 0 &&
        animation < ((HeadApiCharSys *)apicharsys)->model_id_capacity &&
        object->model->anims[animation] != NULL &&
        (object->model->configs[animation]->flags & 0x40) != 0) {
      allowed = 0;
    }
  }
  if (object->target != NULL && object->f151c >= object->f1520 &&
      object->cdata->gc->head_locator != -1 && allowed) {
    NuVecInvMtxTransform(&direction, &object->pos,
                         &object->loc[object->cdata->gc->head_locator]);
    if (direction.z < 0.0f) {
      f32 yaw = NuAtan2(-direction.x, -direction.z);
      first = object->ovr[object->count].rx - yaw;
      if (first >= object->cdata->gc->head_yaw_limit) {
        first = object->cdata->gc->head_yaw_limit;
      } else if (first <= -object->cdata->gc->head_yaw_limit) {
        first = -object->cdata->gc->head_yaw_limit;
      }
      angle = NuAtan2(-direction.y, -direction.z);
      second = object->ovr[object->count].ry - angle;
      if (second >= object->cdata->gc->head_pitch_limit) {
        second = object->cdata->gc->head_pitch_limit;
      } else if (second <= -object->cdata->gc->head_pitch_limit) {
        second = -object->cdata->gc->head_pitch_limit;
      }
    }
  }
  object->ovr[object->count].joint = object->cdata->gc->head_joint;
  object->ovr[object->count].flags = 0;
  blend = object->cdata->gc->head_turn_rate * FRAMETIME;
  if (blend > 1.0f) {
    blend = 1.0f;
  }
  object->ovr[object->count].rx =
      first * blend + object->ovr[object->count].rx * (1.0f - blend);
  object->ovr[object->count].rot_max[0] =
      (i32)(object->cdata->gc->head_yaw_limit * 10430.3779296875);
  object->ovr[object->count].rot_min[0] =
      (i32)(object->cdata->gc->head_yaw_limit * -10430.3779296875);
  object->ovr[object->count].ry =
      second * blend + object->ovr[object->count].ry * (1.0f - blend);
  object->ovr[object->count].rot_max[1] =
      (i32)(object->cdata->gc->head_pitch_limit * 10430.3779296875);
  object->ovr[object->count].rot_min[1] =
      (i32)(object->cdata->gc->head_pitch_limit * -10430.3779296875);
  object->ovr[object->count].rz = 0.0f;
  if (object->ovr[object->count].rx > HeadMovementThreshold ||
      object->ovr[object->count].rx < -HeadMovementThreshold ||
      object->ovr[object->count].ry > HeadMovementThreshold ||
      object->ovr[object->count].ry < -HeadMovementThreshold) {
    object->ovr[object->count].flags = 1;
    if (allowed) {
      if (object->ovr[object->count].rx != 0.0f) {
        object->ovr[object->count].flags |= 8;
      }
      if (object->ovr[object->count].ry != 0.0f) {
        object->ovr[object->count].flags |= 0x10;
      }
    }
  }
  if (object->target != NULL) {
    object->f151c -= FRAMETIME;
    if (object->f151c < 0.0f) {
      object->f151c = 0.0f;
      object->f1520 = 0.0f;
      object->target = NULL;
      object->prio = 0;
    }
  }
  object->count = object->count + 1;
}

// FUNCTION: LEGOBATMAN 0x005e6750
static void HeadMovementAlternate(HeadObj *object) {
  f32 first;
  f32 second;
  f32 blend;
  f32 angle;
  i32 allowed;
  i16 animation;
  nuvec_s direction;

  allowed = 1;
  if (object->count < 3 && object->cdata->gc->head_joint != -1) {
    object->flags1410 &= ~0x100000u;
    first = 0.0f;
    second = 0.0f;
    if (object->blending) {
      animation = object->blend_tgt;
      if (animation >= 0 &&
          animation < ((HeadApiCharSys *)apicharsys)->model_id_capacity &&
          object->model->anims[animation] != NULL &&
          (object->model->configs[animation]->flags & 0x40) != 0) {
        allowed = 0;
      } else {
        animation = object->blend_src;
        if (animation >= 0 &&
            animation < ((HeadApiCharSys *)apicharsys)->model_id_capacity &&
            object->model->anims[animation] != NULL &&
            (object->model->configs[animation]->flags & 0x40) != 0) {
          allowed = 0;
        }
      }
    } else {
      animation = object->anim;
      if (animation >= 0 &&
          animation < ((HeadApiCharSys *)apicharsys)->model_id_capacity &&
          object->model->anims[animation] != NULL &&
          (object->model->configs[animation]->flags & 0x40) != 0) {
        allowed = 0;
      }
    }
    if (object->target != NULL && object->f151c >= object->f1520 &&
        object->cdata->gc->head_locator != -1 && allowed) {
      object->flags1410 |= 0x100000u;
      NuVecInvMtxTransform(&direction, &object->pos,
                           &object->loc[object->cdata->gc->head_locator]);
      if (direction.z < 0.0f) {
        f32 pitch = NuAtan2(-direction.y, NuFsqrt(direction.x * direction.x +
                                                  direction.z * direction.z));
        first = pitch - object->ovr[object->count].ry;
        if (first >= object->cdata->gc->head_pitch_limit) {
          first = object->cdata->gc->head_pitch_limit;
        } else if (first <= -object->cdata->gc->head_pitch_limit) {
          first = -object->cdata->gc->head_pitch_limit;
        }
        angle = -NuAtan2(-direction.x, -direction.z);
        second = angle - object->ovr[object->count].rz;
        if (second >= object->cdata->gc->head_yaw_limit) {
          second = object->cdata->gc->head_yaw_limit;
        } else if (second <= -object->cdata->gc->head_yaw_limit) {
          second = -object->cdata->gc->head_yaw_limit;
        } else {
          object->flags1410 &= ~0x100000u;
        }
      }
    }
    object->ovr[object->count].joint = object->cdata->gc->head_joint;
    object->ovr[object->count].flags = 0;
    blend = object->cdata->gc->head_turn_rate * FRAMETIME;
    if (blend > 1.0f) {
      blend = 1.0f;
    }
    object->ovr[object->count].rx = 0.0f;
    object->ovr[object->count].ry =
        first * blend + object->ovr[object->count].ry * (1.0f - blend);
    object->ovr[object->count].rot_max[1] =
        (i32)(object->cdata->gc->head_pitch_limit * 10430.3779296875);
    object->ovr[object->count].rot_min[1] =
        (i32)(object->cdata->gc->head_pitch_limit * -10430.3779296875);
    object->ovr[object->count].rz =
        second * blend + object->ovr[object->count].rz * (1.0f - blend);
    object->ovr[object->count].rot_max[2] =
        (i32)(object->cdata->gc->head_yaw_limit * 10430.3779296875);
    object->ovr[object->count].rot_min[2] =
        (i32)(object->cdata->gc->head_yaw_limit * -10430.3779296875);
    if (object->ovr[object->count].ry > HeadMovementThreshold ||
        object->ovr[object->count].ry < -HeadMovementThreshold ||
        object->ovr[object->count].rz > HeadMovementThreshold ||
        object->ovr[object->count].rz < -HeadMovementThreshold) {
      object->ovr[object->count].flags = 1;
      if (allowed) {
        if (object->ovr[object->count].ry != 0.0f) {
          object->ovr[object->count].flags |= 0x10;
        }
        if (object->ovr[object->count].rz != 0.0f) {
          object->ovr[object->count].flags |= 0x20;
        }
      }
    }
    if (object->target != NULL) {
      object->f151c -= FRAMETIME;
      if (object->f151c < 0.0f) {
        object->f151c = 0.0f;
        object->f1520 = 0.0f;
        object->target = NULL;
        object->prio = 0;
      }
    }
    object->count = object->count + 1;
  }
}

// FUNCTION: LEGOBATMAN 0x005e6c80
static void HeadMovementOrdinary(HeadObj *object) {
  f32 first;
  f32 second;
  f32 blend;
  f32 angle;
  i32 allowed;
  i16 animation;
  nuvec_s direction;

  allowed = 1;
  if (object->count < 3 && object->cdata->gc->head_joint != -1) {
    object->flags1410 &= ~0x100000u;
    first = 0.0f;
    second = 0.0f;
    if (object->blending) {
      animation = object->blend_tgt;
      if (animation >= 0 &&
          animation < ((HeadApiCharSys *)apicharsys)->model_id_capacity &&
          object->model->anims[animation] != NULL &&
          (object->model->configs[animation]->flags & 0x40) != 0) {
        allowed = 0;
      } else {
        animation = object->blend_src;
        if (animation >= 0 &&
            animation < ((HeadApiCharSys *)apicharsys)->model_id_capacity &&
            object->model->anims[animation] != NULL &&
            (object->model->configs[animation]->flags & 0x40) != 0) {
          allowed = 0;
        }
      }
    } else {
      animation = object->anim;
      if (animation >= 0 &&
          animation < ((HeadApiCharSys *)apicharsys)->model_id_capacity &&
          object->model->anims[animation] != NULL &&
          (object->model->configs[animation]->flags & 0x40) != 0) {
        allowed = 0;
      }
    }
    if (object->target != NULL && object->f151c >= object->f1520 &&
        object->cdata->gc->head_locator != -1 && allowed) {
      object->flags1410 |= 0x100000u;
      NuVecInvMtxTransform(&direction, &object->pos,
                           &object->loc[object->cdata->gc->head_locator]);
      if (direction.z < 0.0f) {
        f32 pitch = NuAtan2(-direction.y, NuFsqrt(direction.x * direction.x +
                                                  direction.z * direction.z));
        first = object->ovr[object->count].ry - pitch;
        if (first >= object->cdata->gc->head_pitch_limit) {
          first = object->cdata->gc->head_pitch_limit;
        } else if (first <= -object->cdata->gc->head_pitch_limit) {
          first = -object->cdata->gc->head_pitch_limit;
        }
        angle = -NuAtan2(-direction.x, -direction.z);
        second = object->ovr[object->count].rz - angle;
        if (second >= object->cdata->gc->head_yaw_limit) {
          second = object->cdata->gc->head_yaw_limit;
        } else if (second <= -object->cdata->gc->head_yaw_limit) {
          second = -object->cdata->gc->head_yaw_limit;
        } else {
          object->flags1410 &= ~0x100000u;
        }
      }
    }
    object->ovr[object->count].joint = object->cdata->gc->head_joint;
    object->ovr[object->count].flags = 0;
    blend = object->cdata->gc->head_turn_rate * FRAMETIME;
    if (blend > 1.0f) {
      blend = 1.0f;
    }
    object->ovr[object->count].rx = 0.0f;
    object->ovr[object->count].ry =
        first * blend + object->ovr[object->count].ry * (1.0f - blend);
    object->ovr[object->count].rot_max[1] =
        (i32)(object->cdata->gc->head_pitch_limit * 10430.3779296875);
    object->ovr[object->count].rot_min[1] =
        (i32)(object->cdata->gc->head_pitch_limit * -10430.3779296875);
    object->ovr[object->count].rz =
        second * blend + object->ovr[object->count].rz * (1.0f - blend);
    object->ovr[object->count].rot_max[2] =
        (i32)(object->cdata->gc->head_yaw_limit * 10430.3779296875);
    object->ovr[object->count].rot_min[2] =
        (i32)(object->cdata->gc->head_yaw_limit * -10430.3779296875);
    if (object->ovr[object->count].ry > HeadMovementThreshold ||
        object->ovr[object->count].ry < -HeadMovementThreshold ||
        object->ovr[object->count].rz > HeadMovementThreshold ||
        object->ovr[object->count].rz < -HeadMovementThreshold) {
      object->ovr[object->count].flags = 1;
      if (allowed) {
        if (object->ovr[object->count].ry != 0.0f) {
          object->ovr[object->count].flags |= 0x10;
        }
        if (object->ovr[object->count].rz != 0.0f) {
          object->ovr[object->count].flags |= 0x20;
        }
      }
    }
    if (object->target != NULL) {
      object->f151c -= FRAMETIME;
      if (object->f151c < 0.0f) {
        object->f151c = 0.0f;
        object->f1520 = 0.0f;
        object->target = NULL;
        object->prio = 0;
      }
    }
    object->count = object->count + 1;
  }
}

// FUNCTION: LEGOBATMAN 0x005e71b0
void HeadMovement(GameObject_s *object_) {
  HeadObj *object = (HeadObj *)object_;
  if ((((HeadCharInfo *)CInfo)[object->context].flags & 0x200000) != 0) {
    return;
  }
  if ((object->cdata->gc->flags148 & 0x400) != 0) {
    HeadMovementAlternate(object);
  } else if ((object->cdata->model_flags & 0x20000) != 0) {
    HeadMovementLegacy(object);
  } else {
    HeadMovementOrdinary(object);
  }
}

// FUNCTION: LEGOBATMAN 0x005e7210
void CloakMovement(GameObject_s *object_) {
  HeadObj *object = (HeadObj *)object_;
  f32 phase;

  if (object->count >= 3 || object->cdata->gc->cloak_joint == -1) {
    return;
  }
  phase =
      NuFsqrt((object->ovr[object->count].rz - object->cdata->gc->lean_min) /
              (object->cdata->gc->lean_max - object->cdata->gc->lean_min));
  if (g_unk009618d0 != -1 &&
      ((object->blending && object->blend_tgt == g_unk009618d0) ||
       (!object->blending && object->anim == g_unk009618d0))) {
    phase += FRAMETIME * CloakMovementFallRate;
    if (phase > 1.0f) {
      phase = 1.0f;
    }
  } else {
    phase -= CloakMovementRecoverRate * FRAMETIME;
    if (phase < 0.0f) {
      phase = 0.0f;
    }
  }
  phase *= phase;
  object->ovr[object->count].joint = object->cdata->gc->cloak_joint;
  phase = (1.0f - phase) * object->cdata->gc->lean_min +
          phase * object->cdata->gc->lean_max;
  object->ovr[object->count].rz = phase;
  if (object->ovr[object->count].rz != 0.0f) {
    object->ovr[object->count].flags = 0x21;
    if (object->cdata->gc->lean_min > object->cdata->gc->lean_max) {
      object->ovr[object->count].rot_max[2] =
          (i32)((f64)object->cdata->gc->lean_min * 10430.3779296875);
      object->ovr[object->count].rot_min[2] =
          (i32)((f64)object->cdata->gc->lean_max * 10430.3779296875);
    } else {
      object->ovr[object->count].rot_max[2] =
          (i32)((f64)object->cdata->gc->lean_max * 10430.3779296875);
      object->ovr[object->count].rot_min[2] =
          (i32)((f64)object->cdata->gc->lean_min * 10430.3779296875);
    }
  } else {
    object->ovr[object->count].flags = 0;
  }
  object->count++;
}

// FUNCTION: LEGOBATMAN 0x005e7430
void HairMovement(GameObject_s *object_) {
  HeadObj *object = (HeadObj *)object_;
  f32 phase;

  if (object->count >= 3 || object->cdata->gc->cloak_joint_2 == -1) {
    return;
  }
  phase = NuFsqrt((object->ovr[object->count].rz - HairMovementRestAngle) /
                  (HairMovementFallAngle - HairMovementRestAngle));
  if (g_unk009618d0 != -1 &&
      ((object->blending && object->blend_tgt == g_unk009618d0) ||
       (!object->blending && object->anim == g_unk009618d0))) {
    phase += FRAMETIME * HairMovementFallRate;
    if (phase > 1.0f) {
      phase = 1.0f;
    }
  } else {
    phase -= HairMovementRecoverRate * FRAMETIME;
    if (phase < 0.0f) {
      phase = 0.0f;
    }
  }
  phase *= phase;
  phase =
      (1.0f - phase) * HairMovementRestAngle + phase * HairMovementFallAngle;
  object->ovr[object->count].joint = object->cdata->gc->cloak_joint_2;
  object->ovr[object->count].rz = phase;
  if (object->ovr[object->count].rz != 0.0f) {
    object->ovr[object->count].flags = 0x21;
    if (HairMovementRestAngle > HairMovementFallAngle) {
      object->ovr[object->count].rot_max[2] =
          (i32)((f64)HairMovementRestAngle * 10430.3779296875);
      object->ovr[object->count].rot_min[2] =
          (i32)((f64)HairMovementFallAngle * 10430.3779296875);
    } else {
      object->ovr[object->count].rot_max[2] =
          (i32)((f64)HairMovementFallAngle * 10430.3779296875);
      object->ovr[object->count].rot_min[2] =
          (i32)((f64)HairMovementRestAngle * 10430.3779296875);
    }
  }
  object->count++;
}

// FUNCTION: LEGOBATMAN 0x005e7600
i32 CollectMatching(Unk5e7600Obj *obj, Unk5e7600Ent *ents, i32 n, u32 mask,
                    i16 *out, i32 max) {
  i32 found = 0;
  for (i32 i = 0; i < n; i++) {
    if (mask == 0 || (ents[i].mask & mask) == mask) {
      if (obj->flags[i] != 0 && found < max) {
        out[found] = (i16)i;
        found++;
      }
    }
  }
  return found;
}

// FUNCTION: LEGOBATMAN 0x005e7660
i32 PickRandomExcluding_005e7660(i16 *list, i32 count, i32 exclude) {
  i32 v;
  if (list == 0 || count < 1) {
    return -1;
  }
  if (count == 1) {
    return list[0];
  }
  do {
    v = list[qrand() / (0xffff / count + 1)];
  } while (exclude != -1 && v == exclude);
  return v;
}

struct Unk5e7900Obj {
  char pad0[8];
  char packet[0x50 - 8];
  void *model;
  char pad54[0x9d0 - 0x54];
  i16 anim;
};

struct Unk5e76b0Ent {
  i16 f0;
  char pad2[2];
  i16 anim;
  char pad6[2];
  f32 lo;
  f32 hi;
  char pad10[4];
  u32 flags;
  char pad18[0x2c - 0x18];
};
struct Unk5e76b0Sub {
  char pad0[0x28];
  Unk5e76b0Ent *list;
};
struct Unk5e76b0Obj {
  char pad0[8];
  char packet[0x4c];
  Unk5e76b0Sub *sub;
};
i32 CurrentAnim(ANIMPACKET_s *packet);

// A range with an end past 1.0 and below its start wraps around; an end up to
// 1.0 below the start is open.
static __forceinline i32 Unk5e76b0InRange(f32 t, const Unk5e76b0Ent *e,
                                          f32 first) {
  if (e->hi > first && e->hi < e->lo) {
    if (e->lo <= t || t <= e->hi)
      return 1;
  } else if (e->lo <= t) {
    if (e->hi <= first || (e->hi > e->lo && t <= e->hi))
      return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005e76b0
i32 FUN_005e76b0(Unk5e76b0Obj *o) {
  if (o->sub->list == 0)
    return 0;
  i32 cur = CurrentAnim((ANIMPACKET_s *)o->packet);
  if (cur == -1)
    return 0;
  f32 *pt = AnimPlaying((ANIMPACKET_s *)o->packet, cur, 1, 0);
  if (pt == 0)
    return 0;
  f32 t = *pt;
  Unk5e76b0Ent *e = o->sub->list;
  if (e->f0 == -1)
    return 0;
  f32 first = 1.0f;
  for (; e->f0 != -1; e++) {
    if (e->anim != cur)
      continue;
    if (e->flags & 0x10000000) {
      if (Unk5e76b0InRange(t, e, first))
        return 1;
    } else if (e->flags & 0x20000000) {
      if (Unk5e76b0InRange(t, e, first))
        return -1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005e7810
i32 FUN_005e7810(Unk5e76b0Obj *o) {
  if (o->sub->list == 0)
    return 0;
  i32 cur = CurrentAnim((ANIMPACKET_s *)o->packet);
  if (cur == -1)
    return 0;
  f32 *pt = AnimPlaying((ANIMPACKET_s *)o->packet, cur, 1, 0);
  if (pt == 0)
    return 0;
  f32 t = *pt;
  f32 one = 1.0f;
  Unk5e76b0Ent *e = o->sub->list;
  for (; e->f0 != -1; e++) {
    if (e->anim != cur || !(e->flags & 0x40000000))
      continue;
    if (e->hi > one && e->hi < e->lo) {
      if (e->lo <= t || e->hi >= t)
        return -1;
    } else if (e->lo <= t && (e->hi <= one || (e->hi > e->lo && e->hi >= t))) {
      return -1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005e7900
i32 Unk_AnimState(Unk5e7900Obj *c, f32 *out) {
  f32 frame = AnimListFrame((CHARACTERMODEL_s *)c->model, c->anim, 2);
  f32 *p;
  if (out != NULL) {
    *out = frame;
  }
  if (frame > 0.0f) {
    p = AnimPlaying((ANIMPACKET_s *)c->packet, c->anim, 1, 0);
    if (p != NULL && *p >= frame) {
      return 2;
    }
    return 0;
  }
  return 1;
}

struct Unk5e7980Fpar {
  char pad0[0x910];
  char *word;
};
struct nufpar_s *NuFParCreate(char *filename);
int NuFParGetLine(struct nufpar_s *parser);
int NuFParGetWord(struct nufpar_s *parser);
void NuFParDestroy(struct nufpar_s *p_);
extern i32 ActionFromName(const char *name);

// FUNCTION: LEGOBATMAN 0x005e7980
void Unk_LoadActionIndex(char *filename, char **arena) {
  *arena = (char *)(((u32)*arena + 3) & ~3);
  g_unk00ac7580 = (Unk005e7ab0Entry *)*arena;
  g_unk00ac7584 = 0;
  if (filename) {
    Unk5e7980Fpar *parser = (Unk5e7980Fpar *)NuFParCreate(filename);
    if (parser) {
      while (NuFParGetLine((struct nufpar_s *)parser)) {
        if (NuFParGetWord((struct nufpar_s *)parser) &&
            NuStrICmp(parser->word, "index") == 0 &&
            NuFParGetWord((struct nufpar_s *)parser)) {
          int index = NuAToI(parser->word);
          if (index > 0) {
            g_unk00ac7580[g_unk00ac7584].b = (u16)index;
            if (NuFParGetWord((struct nufpar_s *)parser)) {
              int action = ActionFromName(parser->word);
              g_unk00ac7580[g_unk00ac7584].a = action;
              if ((short)action != -1) {
                g_unk00ac7584++;
              }
            }
          }
        }
      }
      NuFParDestroy((struct nufpar_s *)parser);
      if (g_unk00ac7584 > 0) {
        *arena = (char *)(g_unk00ac7580 + g_unk00ac7584);
        return;
      }
      g_unk00ac7580 = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005e7ab0
int FUN_005e7ab0(int key) {
  int i;
  if (g_unk00ac7580) {
    for (i = 0; i < g_unk00ac7584; i++) {
      if (g_unk00ac7580[i].b == key)
        return g_unk00ac7580[i].a;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x005e7af0
void Unk_005e7af0(void) {}

// FUNCTION: LEGOBATMAN 0x005e7b00
void Unk_005e7b00(void) {}
