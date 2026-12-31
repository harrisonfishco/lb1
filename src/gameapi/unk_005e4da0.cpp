// gameapi/unk_005e4da0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_type_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "anim_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gamecharacterdata_unk.h"
#include "gameobject_unk.h"
#include "gizmo_unk.h"
#include "headtarget.h"
#include <stddef.h>
#include <string.h>

static f32 NuFabs(f32 f);
static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
static f32 NuVecDotInline(f32 *a, f32 *b);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuVecMagInline(f32 *v);

struct Unk005e4f20 {
  f32 x, y, z;
  f32 Dot(const Unk005e4f20 *o);
};

f32 Unk005e4f20::Dot(const Unk005e4f20 *o) {
  return x * o->x + y * o->y + z * o->z;
}

extern "C" extern "C" char *Tube_OutputName = "Active";
i16 ClimbDefault = -1;
i16 ClimbAlt = -1;
i16 g_unk009608ac = -1;
i16 g_unk009608b0 = -1;
i16 g_unk009608b4 = -1;
i16 g_unk009608b8 = -1;
i16 g_unk009608bc = -1;
i16 g_unk009608c0 = -1;
i16 g_unk009608c4 = -1;
i16 g_unk009608c8 = -1;
i16 g_unk009608cc = -1;
i16 g_unk009608d0 = -1;
i16 g_unk009608d4 = -1;
i16 g_unk009608d8 = -1;
i16 g_unk009608dc = -1;
i16 g_unk009608e0 = -1;
i16 g_unk009608e4 = -1;
i16 g_unk009608e8 = -1;
i16 g_unk009608ec = -1;
i16 g_unk009608f0 = -1;
i16 g_unk009608f4 = -1;
i16 g_unk009608f8 = -1;
i16 g_unk009608fc = -1;
i16 g_unk00960900 = -1;
i16 g_unk00960904 = -1;
i16 g_unk00960908 = -1;
i16 g_unk0096090c = -1;
i16 g_unk00960910 = -1;
i16 g_unk00960914 = -1;
i16 g_unk00960918 = -1;
i16 g_unk0096091c = -1;
i16 g_unk00960920 = -1;
i16 g_unk00960924 = -1;
i16 g_unk00960928 = -1;
i16 g_unk0096092c = -1;
i16 g_unk00960930 = -1;
i16 g_unk00960934 = -1;
i16 g_unk00960938 = -1;
i16 g_unk0096093c = -1;
i16 g_unk00960940 = -1;
i16 g_unk00960944 = -1;
i16 g_unk00960948 = -1;
i16 g_unk0096094c = -1;
i16 g_unk00960950 = -1;
i16 g_unk00960954 = -1;
i16 g_unk00960958 = -1;
u16 g_unk0096095c = 65535;
i16 g_unk00960960 = -1;
i16 g_unk00960964 = -1;
i16 g_unk00960968 = -1;
i16 g_unk0096096c = -1;
i16 g_unk00960970 = -1;
i16 g_unk00960974 = -1;
i16 g_unk00960978 = -1;
i16 g_unk0096097c = -1;
i16 LEGOACT_SUPERCARRY_IDLE = -1;
i16 LEGOACT_SUPERCARRY_WALK = -1;
i16 LEGOACT_SUPERCARRY_THROW = -1;
i16 LEGOACT_SUPERCARRY_PUTDOWN = -1;
i16 LEGOACT_SUPERCARRY_BASH = -1;
i16 LEGOACT_SUPERCARRY_JUMP = -1;
i16 LEGOACT_SUPERCARRY_LAND = -1;
i16 g_unk0096099c = -1;
i16 LEGOACT_SUPERCARRY_FALLLAND = -1;
i16 ClimbOverride = -1;
i16 g_unk009609a8 = -1;
i16 g_unk009609ac = -1;
i16 g_unk009609b0 = -1;
i16 g_unk009609b4 = 1;
i16 g_unk009609b8 = -1;
i16 g_unk009609bc = -1;
i16 g_unk009609c0 = -1;
i16 g_unk009609c4 = -1;
i16 g_unk009609c8 = -1;
i16 g_unk009609cc = -1;
i16 g_unk009609d0 = -1;
i16 g_unk009609d4 = -1;
i16 g_unk009609d8 = -1;
i16 g_unk009609dc = -1;
i16 g_unk009609e0 = -1;
i16 g_unk009609e4 = -1;
i16 g_unk009609e8 = -1;
i16 g_unk009609ec = -1;
i16 g_unk009609f0 = -1;
i16 g_unk009609f4 = -1;
i16 g_unk009609f8 = -1;
i16 g_unk009609fc = -1;
i16 g_unk00960a00 = -1;
i16 g_unk00960a04 = -1;
i16 g_unk00960a08 = -1;
i16 g_unk00960a10 = -1;
i16 g_unk00960a14 = -1;
i16 g_unk00960a18 = -1;
i16 g_unk00960a1c = -1;
i16 g_unk00960a20 = -1;
i16 g_unk00960a24 = -1;
i16 g_unk00960a28 = -1;
i16 g_unk00960a2c = -1;
i16 g_unk00960a30 = -1;
i16 g_unk00960a34 = -1;
i16 g_unk00960a38 = -1;
i16 g_unk00960a3c = -1;
i16 g_unk00960a40 = -1;
i16 g_unk00960a44 = -1;
i16 g_unk00960a48 = -1;
i16 g_unk00960a4c = -1;
i16 g_unk00960a50 = -1;
i16 g_unk00960a54 = -1;
i16 g_unk00960a58 = -1;
i16 g_unk00960a5c = -1;
i16 g_unk00960a60 = -1;
i16 g_unk00960a64 = -1;
i16 g_unk00960a68 = -1;
i16 g_unk00960a6c = -1;
i16 g_unk00960a70 = -1;
i16 g_unk00960a74 = -1;
i16 g_unk00960a78 = -1;
i16 g_unk00960a7c = -1;
i16 g_unk00960a80 = -1;
i16 g_unk00960a84 = -1;
i16 g_unk00960a88 = -1;
u16 g_unk00960a8c = 65535;
u16 g_unk00960a90 = 65535;
i16 g_unk00960a94 = -1;
i16 g_anim0065cbe0 = -1;
i16 g_unk00960a9c = -1;
i16 g_unk00960aa0 = -1;
i16 g_unk00960aa4 = -1;
i16 g_unk00960aa8 = -1;
i16 g_unk00960aac = -1;
i16 g_unk00960ab0 = -1;
i16 g_unk00960ab4 = -1;
i16 g_unk00960ab8 = -1;
i16 g_unk00960abc = -1;
i16 g_unk00960ac0 = -1;
i16 g_unk00960ac4 = -1;
i16 g_unk00960ac8 = -1;
i16 g_unk00960acc = -1;
i16 g_unk00960ad0 = -1;
i16 g_unk00960ad4 = -1;
i16 g_unk00960ad8 = -1;
i16 g_unk00960adc = -1;
i16 DAT_00960ae0 = -1;
i16 g_unk00960ae4 = -1;
i16 g_unk00960ae8 = -1;
i16 g_unk00960aec = -1;
i16 g_unk00960af0 = -1;
i16 g_unk00960af4 = -1;
i16 DAT_00960af8 = -1;
i16 g_unk00960afc = -1;
i16 g_unk00960b00 = -1;
i16 g_unk00960b04 = -1;
i16 g_unk00960b08 = -1;
i16 g_unk00960b0c = -1;
u16 g_unk00960b10 = 65535;
i16 g_unk00960b14 = -1;
i16 g_unk00960b18 = -1;
i16 g_unk00960b1c = -1;
i16 g_unk00960b20 = -1;
i16 g_unk00960b24 = -1;
u16 g_960b28 = 65535;
u16 g_960b2c = 65535;
i32 g_unk00960b30 = 1;
u16 g_unk00ac64fc = 0;
i32 (*g_unk00ac657c)(char *, i32) = 0;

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

i32 Tubes_Load(void *world, void *unused);
void Tubes_Update(void *world, void *unused, f32 dt);

struct BitsObj005e57c0 {
  u8 pad0[0x48];
  u32 bits[1];
};

struct Unk005e5490A {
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
struct Unk005e5490B {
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

struct GameObject_s;
void Player_ClearContext(struct GameObject_s *obj, i32 mode);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

extern CHARCONTEXTINFO_s *CInfo;
extern i32 g_unk0095f474;
extern i32 g_unk0095f58c;

struct Unk5e59f0Link {
  char pad0[0x44];
  u32 flags;
};

extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;
i32 GameAudio_GetPlrSfxBits(void *object_ptr);
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);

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
          NuSpecialFind(world->current_gscn,
                        (nuhspecial_s *)world->tubes[i].special, name, 0);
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

void *Tubes_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  world->tubes = NULL;
  world->tube_count = 0;
  if (world->current_level->max_tubes > 0) {
    world->buffer_ptr.addr = (world->buffer_ptr.addr + 0xf) & ~0xf;
    world->tubes = (TUBE *)world->buffer_ptr.void_ptr;
    world->buffer_ptr.addr += world->current_level->max_tubes * sizeof(TUBE);
  }
  return world->tubes;
}

void Tube_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo != NULL)
    ((TUBE *)gizmo->object)->active = active != 0;
}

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

void Tube_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo != NULL)
    ((TUBE *)gizmo->object)->visible = visible != 0;
}

static void Unk_005e5200(TUBE *tube) {
  tube->active = 1;
  tube->visible = 1;
  tube->top = tube->height + tube->position.y;
  tube->radius_sq = tube->radius * tube->radius;
}

void Tubes_Reset(void *world_ptr, void *unused, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  TUBEPROGRESS *progress = (TUBEPROGRESS *)progress_ptr;
  if (world == NULL)
    return;
  TUBE *tube = world->tubes;
  if (tube == NULL)
    return;
  for (i32 i = 0; i < world->tube_count; i++, tube++) {
    Unk_005e5200(tube);
    if (progress != NULL && i < 32) {
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      tube->visible = (progress->visible[word] & bit) != 0;
      tube->active = (progress->active[word] & bit) != 0;
    }
  }
}

void Tubes_Draw(void *world, void *unused, f32 dt) {}

i32 Tubes_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL)
    return world->current_level->max_tubes;
  return 0;
}

void Tubes_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr,
                     void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  for (i32 i = 0; i < world->tube_count; i++) {
    if (NuStrLen(world->tubes[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &world->tubes[i]);
  }
}

char *Tube_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((TUBE *)gizmo->object)->name : NULL;
}

i32 Tube_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
  TUBE *tube = (TUBE *)gizmo->object;
  if (tube->visible && tube->active)
    return 1;
  return 0;
}

char *Tube_GetOutputName(GIZMO *gizmo, i32 output) { return Tube_OutputName; }

i32 Tube_GetNumOutputs(GIZMO *gizmo) { return 1; }

void *Tubes_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(TUBEPROGRESS));
}

void Tubes_ClearProgress(void *world, void *progress_ptr) {
  TUBEPROGRESS *progress = (TUBEPROGRESS *)progress_ptr;
  if (progress != NULL) {
    progress->visible[0] = 0xffffffff;
    progress->active[0] = 0xffffffff;
  }
}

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

nuvec_s *Tube_GetPos(GIZMO *gizmo) {
  if (gizmo == NULL)
    return NULL;
  return &((TUBE *)gizmo->object)->position;
}

i32 FUN_005e5490(Unk005e5490A *a, Unk005e5490B *b, f32 *out, i32 force) {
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

i32 FUN_005e5540(GameObject_s *player, TUBE *tube, f32 *out, i32 force) {
  if (tube == 0 || player == 0) {
    return 0;
  }
  if (tube->b5 == 0) {
    if (player->p54->game_character->flags13c & 0x2000) {
      return 0;
    }
    if (force == 0) {
      if (player->collision_max.y < tube->position.y) {
        return 0;
      }
      if (player->collision_min.y > tube->top) {
        return 0;
      }
    }
    f32 dx = player->collision_position.x - tube->position.x;
    f32 dz = player->collision_position.z - tube->position.z;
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
  VuVec pos;
  VuVec p;
  VuVec delta;
  VuVec dir;
  pos.x = tube->position.x;
  pos.y = tube->position.y;
  pos.z = tube->position.z;
  p.x = player->collision_position.x;
  p.y = player->collision_position.y;
  p.z = player->collision_position.z;
  delta.x = p.x - pos.x;
  delta.y = p.y - pos.y;
  delta.z = p.z - pos.z;
  dir.x = NuSinApprox((i32)(tube->f28 * (f64)182.04445f));
  dir.y = 0.0f;
  dir.z = NuSinApprox(0x4000 - (i32)(tube->f28 * (f64)-182.04445f));
  dir.w = 1.0f;
  f32 dot = dir.Dot(delta);
  if (dot < 0.0f || tube->height < dot) {
    return 0;
  }
  f32 dist = (delta - dot * dir).Length();
  if (dist > tube->radius) {
    return 0;
  }
  return 1;
}

TUBE *FUN_005e5760(WORLDINFO_s *world, GameObject_s *object,
                   i32 ignore_height) {
  TUBE *tube = world->tubes;
  i32 index;

  if (tube != NULL) {
    for (index = 0; index < world->tube_count; ++index, ++tube) {
      if (tube->visible && tube->active && !tube->b2 &&
          FUN_005e5540(object, tube, NULL, ignore_height) != 0) {
        return tube;
      }
    }
  }
  return NULL;
}

void BitsObj005e57c0Set(BitsObj005e57c0 *o, i32 idx) {
  o->bits[idx / 32] |= 1 << (idx & 0x1f);
}

i32 BitsObj005e57c0Test(BitsObj005e57c0 *o, i32 idx) {
  return (o->bits[idx / 32] & (1 << (idx & 0x1f))) != 0;
}

void FUN_005e5820(GameObject_s *obj_, WORLDINFO_s *world) {
  GameObject_s *obj = obj_;
  i32 i;
  if (obj == 0 || (obj->flags1418 & 0x8000000) != 0) {
    return;
  }
  if (g_unk0095f478 != -1 && obj->character_context == g_unk0095f478 &&
      obj->tube != 0) {
    if (FUN_005e5540(obj, obj->tube, 0, 0) == 0) {
      obj->tube = 0;
    }
    return;
  }
  if (g_unk0095f474 == -1) {
    return;
  }
  if (obj->character_context == g_unk0095f474) {
    if (FUN_005e5540(obj, obj->tube, 0, 0) == 0) {
      obj->character_context = -1;
    }
    return;
  }
  if ((CInfo[obj->character_context].flags & 0x400000) != 0) {
    return;
  }
  TUBE *t = world->tubes;
  if (t != 0) {
    for (i = 0; i < world->tube_count; i++, t++) {
      if (t->visible && t->active && !t->b2 &&
          (FUN_005e5540(obj, t, 0, 0) != 0 ||
           (obj->i9c0 == 5 && obj->p9c4 != 0))) {
        g_unk00ac64fc = 0;
        if (!t->b5 && g_unk0095f478 != -1 &&
            obj->character_context == g_unk0095f478) {
          obj->tube = t;
          g_unk00ac64fc = 1;
          return;
        }
        Player_ClearContext(obj, 0);
        obj->tube = t;
        if (g_unk00ac64fc != 0 ||
            (!t->b4 && obj->character_context != g_unk0095f58c)) {
          obj->character_context = (u8)g_unk0095f474;
          obj->jump_variant_state = 0;
        }
        if ((obj->b1fc & 0x80) != 0 && t->f40 == 0.0f) {
          t->f40 = 4.0f;
          GameAudio_PlaySfx(6, &obj->collision_position, 0, 0);
        }
        return;
      }
    }
  }
}

int FUN_005e59f0(GameObject_s *o) {
  if (g_unk0095f474 != -1 && o->character_context == g_unk0095f474 &&
      o->context_object != 0 &&
      (((Unk5e59f0Link *)o->context_object)->flags & 0x10) == 0) {
    return 1;
  }
  if (g_unk0095f478 != -1 && o->character_context == g_unk0095f478 &&
      o->context_object != 0) {
    return 1;
  }
  return 0;
}

// from saga-pc legoapi/tubes.cpp (Tubes_Update)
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
      GameObject_s *object;
      GameAudio_PlaySfx(0x41, &tube->position, 0, 0);
      object = Obj;
      for (j = 0; j < HIGHGAMEOBJECT; ++j, ++object) {
        f32 distance;
        f32 tx;
        f32 tz;
        f32 inverse;
        u16 angle;
        if ((object->flags1fc & 1) == 0 || (object->flags1fc & 0x1000) == 0 ||
            object->b257 != 0 || !(object->p54->b4 & 0x10) ||
            (GCDataList[object->character_id].flags144 & 0x100000)) {
          continue;
        }
        if (FUN_005e5540(object, tube, &distance, 0) == 0) {
          continue;
        }
        nuvec_s *object_pos = &object->collision_position;
        tx = tube->position.x - object_pos->x;
        tz = tube->position.z - object_pos->z;
        angle = (u16)NuAtan2D(tx, tz);
        object->v200.x = NuSinApprox(angle);
        object->v200.z = NuCosApprox(angle);
        object->context_target_position = &tube->position;
        if (BitsObj005e57c0Test((BitsObj005e57c0 *)tube, object->object_id) !=
                0 ||
            object->contact_count == 0 || !(distance < 0.1224999949336052)) {
          continue;
        }
        f32 ny = NuFabs(object->contact_normal.y);
        if (ny < NuSinApprox(0x78e3)) {
          inverse = 1.0f / NuFsqrt(distance);
          tx *= inverse;
          tz *= inverse;
          if (tx * object->contact_normal.x + tz * object->contact_normal.z <
              -NuSinApprox(0x471c)) {
            GameAudio_PlaySfx(0x41, object_pos, GameAudio_GetPlrSfxBits(object),
                              0);
            BitsObj005e57c0Set((BitsObj005e57c0 *)tube, object->object_id);
          }
        }
      }
    }
    memset(tube->occupied_object_masks, 0, sizeof(tube->occupied_object_masks));
  }
}

ADDGIZMOTYPE *Tubes_RegisterGizmo(i32 type_id) {
  static char *name = "Tube";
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
