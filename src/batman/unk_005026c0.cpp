// batman/unk_005026c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gizobstacle_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "worldinfo_unk.h"
#include <string.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005025a0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00502660
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00502680
static void NuVecZeroInline(f32 *v);

void FUN_006921e0(NUMTX *m, i32 *a);

// FUNCTION: LEGOBATMAN 0x00502690
static __declspec(noinline) void FUN_00502690(NUMTX *m, i32 x, i32 y) {
  i32 a[3];
  a[0] = x;
  a[1] = y;
  FUN_006921e0(m, a);
}

// FUNCTION: LEGOBATMAN 0x005026c0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_005026c0(f32 *v, f32 a, i32 i) {
  NuVecZeroInline(v + 80);
}

struct AIPATH_s;

struct GIZBUILDIT_s;

struct GIZAIMESSAGE_s {
  u8 pad0[0x28];
  f32 value;
};
extern GIZAIMESSAGE_s *g_unk009ca264[8];
struct Unk00503f10View {
  char pad0[0x28];
  f32 value;
};

struct Unk505b70Entry {
  GameObject_s *obj;
  u8 flag;
  char pad5[3];
};
// GLOBAL: LEGOBATMAN 0x009cea00
extern i32 g_unk009cea00;
extern i16 id_RGOON_VAN;
void FUN_004e07b0(i16 *ids, nuvec_s *flags_, f32 *alphas, i32 count,
                  void *normal, void *special);

extern GIZAIMESSAGESYS_s *gizaimessagesys;
// GLOBAL: LEGOBATMAN 0x009ce908
extern nuhspecial_s g_unk009ce908;
// GLOBAL: LEGOBATMAN 0x009ce8f8
extern nuhspecial_s g_unk009ce8f8;
// GLOBAL: LEGOBATMAN 0x009ce9e0
extern nuhspecial_s g_unk009ce9e0;
// GLOBAL: LEGOBATMAN 0x009ce914
extern nuhspecial_s g_unk009ce914;
// GLOBAL: LEGOBATMAN 0x009ce9a0
extern __declspec(align(16)) numtx_s g_unk009ce9a0;
// GLOBAL: LEGOBATMAN 0x009ce920
extern __declspec(align(16)) numtx_s g_unk009ce920;
// GLOBAL: LEGOBATMAN 0x009ce978
extern nuvec_s g_unk009ce978;
// GLOBAL: LEGOBATMAN 0x009ce8c0
extern GIZAIMESSAGE_s *g_unk009ce8c0;
// GLOBAL: LEGOBATMAN 0x009ce984
extern GIZAIMESSAGE_s *g_unk009ce984;
// GLOBAL: LEGOBATMAN 0x009ce904
extern f32 g_unk009ce904;
// GLOBAL: LEGOBATMAN 0x009ce8f0
extern i32 g_unk009ce8f0;
// GLOBAL: LEGOBATMAN 0x009ce870
extern Unk505b70Entry g_unk009ce870[10];
// GLOBAL: LEGOBATMAN 0x009ce988
extern void *g_unk009ce988;
// GLOBAL: LEGOBATMAN 0x009364a0
extern i16 id_TWO_FACE_TRUCK;
extern u16 id_POLICECHOPPERBOSS;
i32 NuSpecialExistsFn(nuhspecial_s *special);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *special);
void NuMtxSetIdentity(numtx_s *m);
extern void NuMtxGetTranslation(numtx_s *m, nuvec_s *t);
extern "C" void NuSpecialSetVisibility(void *special_ptr, int visible);
GameObject_s *FindGameObject(i32 character_id, u32 required_flags,
                             i32 alive_only, i32 vehicle_only,
                             i32 non_level_only);

// GLOBAL: LEGOBATMAN 0x009ca23c
extern GIZMOBLOWUP_s *g_unk009ca23c[9];
// GLOBAL: LEGOBATMAN 0x009ca264
extern GIZAIMESSAGE_s *g_unk009ca264[8];
// GLOBAL: LEGOBATMAN 0x00ad210c
extern GIZAIMESSAGESYS_s *gizaimessagesys;
// GLOBAL: LEGOBATMAN 0x009ce960
extern nuhspecial_s g_unk009ce960;
// GLOBAL: LEGOBATMAN 0x009ce994
extern nuhspecial_s g_unk009ce994;
// GLOBAL: LEGOBATMAN 0x009ce7a4
extern nuhspecial_s g_unk009ce7a4;
// GLOBAL: LEGOBATMAN 0x009ce8c4
extern nuhspecial_s g_unk009ce8c4;
// GLOBAL: LEGOBATMAN 0x0095fb5c
extern i32 techno_gizmotype_id;

extern u32 g_unk00aca1f8;
static GameObject_s *g_unk009ce7a0 = 0;
// GLOBAL: LEGOBATMAN 0x009ce7a4
nuhspecial_s g_unk009ce7a4 = {0};
struct Unk004fdce0Bolt;
// GLOBAL: LEGOBATMAN 0x009ce7b0
Unk004fdce0Bolt *g_unk009ce7b0 = 0;
// GLOBAL: LEGOBATMAN 0x009ce7b4
Unk004fdce0Bolt *g_unk009ce7b4 = 0;
// GLOBAL: LEGOBATMAN 0x009ce7b8
nuhspecial_s g_unk009ce7b8 = {0};
// GLOBAL: LEGOBATMAN 0x009ce7c4
nuhspecial_s g_unk009ce7c4 = {0};
// GLOBAL: LEGOBATMAN 0x009ce7d0
i32 g_unk009ce7d0 = 0;
// GLOBAL: LEGOBATMAN 0x009ce7d4
i32 g_unk009ce7d4 = 0;
// GLOBAL: LEGOBATMAN 0x009ce7d8
i32 g_unk009ce7d8 = 0;
// GLOBAL: LEGOBATMAN 0x009ce7dc
i32 g_unk009ce7dc = 0;
// GLOBAL: LEGOBATMAN 0x009ce7ec
nuvec_s *g_unk009ce7ec = 0;
// GLOBAL: LEGOBATMAN 0x009ce7f0
nuvec_s g_unk009ce7f0 = {0};
// GLOBAL: LEGOBATMAN 0x009ce808
nuvec_s g_unk009ce808 = {0};
// GLOBAL: LEGOBATMAN 0x009ce814
f32 g_unk009ce814[16] = {0};
// GLOBAL: LEGOBATMAN 0x009ce854
f32 g_unk009ce854 = 0.0f;
// GLOBAL: LEGOBATMAN 0x009ce858
GameObject_s *g_unk009ce858 = 0;
// GLOBAL: LEGOBATMAN 0x009ce864
nuvec_s g_unk009ce864 = {0};
// GLOBAL: LEGOBATMAN 0x009ce870
Unk505b70Entry g_unk009ce870[10] = {0};
// GLOBAL: LEGOBATMAN 0x009ce8c0
GIZAIMESSAGE_s *g_unk009ce8c0 = 0;
// GLOBAL: LEGOBATMAN 0x009ce8c4
nuhspecial_s g_unk009ce8c4 = {0};
// GLOBAL: LEGOBATMAN 0x009ce8d0
f32 g_unk009ce8d0 = 0.0f;
static nuvec_s g_unk009ce8d4 = {0};
// GLOBAL: LEGOBATMAN 0x009ce8e0
nuvec_s g_unk009ce8e0 = {0};
static i32 g_unk009ce8ec = 0;
// GLOBAL: LEGOBATMAN 0x009ce8f0
i32 g_unk009ce8f0 = 0;
static i32 g_unk009ce8f4 = 0;
// GLOBAL: LEGOBATMAN 0x009ce8f8
nuhspecial_s g_unk009ce8f8 = {0};
// GLOBAL: LEGOBATMAN 0x009ce904
f32 g_unk009ce904 = 0.0f;
// GLOBAL: LEGOBATMAN 0x009ce908
nuhspecial_s g_unk009ce908 = {0};
// GLOBAL: LEGOBATMAN 0x009ce914
nuhspecial_s g_unk009ce914 = {0};
// GLOBAL: LEGOBATMAN 0x009ce920
__declspec(align(16)) numtx_s g_unk009ce920 = {0};
// GLOBAL: LEGOBATMAN 0x009ce960
nuhspecial_s g_unk009ce960 = {0};
// GLOBAL: LEGOBATMAN 0x009ce96c
nuvec_s g_unk009ce96c = {0};
// GLOBAL: LEGOBATMAN 0x009ce978
nuvec_s g_unk009ce978 = {0};
// GLOBAL: LEGOBATMAN 0x009ce984
GIZAIMESSAGE_s *g_unk009ce984 = 0;
// GLOBAL: LEGOBATMAN 0x009ce988
void *g_unk009ce988 = 0;
// GLOBAL: LEGOBATMAN 0x009ce98c
static GameObject_s *g_unk009ce98c = 0;
// GLOBAL: LEGOBATMAN 0x009ce990
static i32 g_unk009ce990 = 0;
// GLOBAL: LEGOBATMAN 0x009ce994
nuhspecial_s g_unk009ce994 = {0};
// GLOBAL: LEGOBATMAN 0x009ce9a0
__declspec(align(16)) numtx_s g_unk009ce9a0 = {0};
// GLOBAL: LEGOBATMAN 0x009ce9e0
nuhspecial_s g_unk009ce9e0 = {0};
static i32 g_unk009ce9ec = 0;
// GLOBAL: LEGOBATMAN 0x009ce9f0
static AILOCATOR_s *g_unk009ce9f0 = 0;
// GLOBAL: LEGOBATMAN 0x009ce9f4
static AILOCATOR_s *g_unk009ce9f4 = 0;
// GLOBAL: LEGOBATMAN 0x009ce9f8
static AILOCATOR_s *g_unk009ce9f8 = 0;
// GLOBAL: LEGOBATMAN 0x009ce9fc
static AILOCATOR_s *g_unk009ce9fc = 0;
// GLOBAL: LEGOBATMAN 0x009cea00
i32 g_unk009cea00 = 0;

// FUNCTION: LEGOBATMAN 0x005026f0
void FortBloxHero_B_Init(WORLDINFO_s *wi) {
  g_unk009ce9f0 = AIPathFindLocator(wi->aiSys2bf8, "ElectricFloor_1");
  g_unk009ce9f4 = AIPathFindLocator(wi->aiSys2bf8, "ElectricFloor_2");
  g_unk009ce9f8 = AIPathFindLocator(wi->aiSys2bf8, "ElectricFloor_3");
  g_unk009ce9fc = AIPathFindLocator(wi->aiSys2bf8, "ElectricFloor_4");
  NuSpecialFind(wi->scn140, &g_unk009ce960, "Coils_Lane1", 0);
  NuSpecialFind(wi->scn140, &g_unk009ce994, "Coils_Lane2", 0);
  NuSpecialFind(wi->scn140, &g_unk009ce7a4, "Coils_Lane3", 0);
  NuSpecialFind(wi->scn140, &g_unk009ce8c4, "Coils_Lane4", 0);
  g_unk009ca264[0] = CheckGizAIMessage(gizaimessagesys, "InLaserRoom", 0);
}
extern nuvec_s *g_unk009ce7ec;
struct nuvec_s;
// GLOBAL: LEGOBATMAN 0x009ca128
extern GIZOBSTACLE_s *g_fa0[8];

struct Unk504850Spec {
  char pad0[8];
  u8 count;
  char pad9[0x24 - 9];
  char *items;
};
struct Unk504850Giz {
  char pad0[0x10];
  Unk504850Spec *spec;
};
struct Unk504850Msg {
  char pad0[0x28];
  f32 value;
};
struct HubSpecialView;
extern HubSpecialView *g_unk009c9fc0[12];
// GLOBAL: LEGOBATMAN 0x009ce7ec
extern nuvec_s *g_unk009ce7ec;
// GLOBAL: LEGOBATMAN 0x009364ec
extern u16 id_JOKERTRUCK;
// GLOBAL: LEGOBATMAN 0x009364f0
extern u16 id_HARLEY4X4;

#define UNK_PADCHECK(obj, msg, id)                                             \
  if (obj != NULL && msg != NULL && ((Unk504850Msg *)msg)->value != 0.0f) {    \
    if (((Unk504850Msg *)msg)->value == 1.0f &&                                \
        (u16)player->character_id == id)                                       \
      obj->flags &= 0xffffbfff;                                                \
    if (((Unk504850Msg *)msg)->value == 2.0f &&                                \
        (u16)player2->character_id == id)                                      \
      obj->flags &= 0xffffbfff;                                                \
  }
// GLOBAL: LEGOBATMAN 0x009ce7ec
extern nuvec_s *g_unk009ce7ec;
// GLOBAL: LEGOBATMAN 0x009ce7ec
extern nuvec_s *g_unk009ce7ec;

struct GameObject_s;
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
extern GameObject_s *Player[8];
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);
struct Unk00503f10View;
#define UNK504850_SHOW(G)                                                      \
  if (((Unk504850Msg *)(*(Unk00503f10View **)&g_unk009ca264[1]))->value <      \
      2.0f) {                                                                  \
    i32 i;                                                                     \
    for (i = 0; i < (G)->spec->count; i++) {                                   \
      NuSpecialSetVisibility((G)->spec->items + i * 0x28 + 4, 1);              \
    }                                                                          \
  } else {                                                                     \
    GizBuildit_SetVisibility((GIZBUILDIT_s *)(G), 1);                          \
  }

struct GameObject_s;
struct GameObject_s;

struct GameObject_s;

struct Unk00509fe0PathInfo {
  i32 d[7];
};

struct AILOCATOR_s {
  char name[0x10];          // 0x00
  nuvec_s pos;              // 0x10
  u16 angle;                // 0x1c
  u8 pad1e[2];              // 0x1e
  Unk00509fe0PathInfo path; // 0x20
  u8 pad3c[0x44 - 0x3c];
};

nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);

extern GIZAIMESSAGE_s *g_unk009ca264[8];
extern GameObject_s *player;

void AISysGetPathPos2(AISYS_s *system, nuvec_s *position,
                      struct AIPATHINFO_s *info, nuvec_s *path_position,
                      AIPATH_s *path, i32 a);
// The original pushes a sixth argument (0xff) that the definition never reads.
typedef void (*Unk00449a10Fn)(AISYS_s *, nuvec_s *, void *, nuvec_s *,
                              AIPATH_s *, i32);

// A macro: the original reads the locator global again for every access.
#define UNK_00502810_LANE(special, locator)                                    \
  if (NuSpecialExistsFn(&special)) {                                           \
    locator->pos = *NuSpecialGetDrawPos(&special);                             \
    locator->pos.z -= 1.0;                                                     \
    locator->pos.y = GameShadow(NULL, &locator->pos, 0.2f, -1);                \
    ((Unk00449a10Fn)AISysGetPathPos2)((AISYS_s *)world->aiSys2bf8,             \
                                      &locator->pos, &locator->path,           \
                                      &locator->pos, NULL, 0xff);              \
  }

// FUNCTION: LEGOBATMAN 0x00502810
void FortBloxHero_B_Update(WORLDINFO_s *world) {
  i32 count = 0;
  GameObject_s *found = NULL;
  if (g_unk009ce9f0 != NULL && g_unk009ce9f4 != NULL && g_unk009ce9f8 != NULL &&
      g_unk009ce9fc != NULL) {
    for (i32 i = 0; i < 8; ++i) {
      GameObject_s *player = (GameObject_s *)Player[i];
      if (player != NULL) {
        u32 flags = player->flags1fc;
        if ((flags & 0x1000) && player->b257 == 0 && (flags & 0x80)) {
          if (++count >= 2) {
            return;
          }
          found = player;
        }
      }
    }
    if (found != NULL && g_unk009ca264[0] != NULL &&
        ((Unk504850Msg *)g_unk009ca264[0])->value == 1.0f) {
      UNK_00502810_LANE(g_unk009ce960, g_unk009ce9f0);
      UNK_00502810_LANE(g_unk009ce994, g_unk009ce9f4);
      UNK_00502810_LANE(g_unk009ce7a4, g_unk009ce9f8);
      UNK_00502810_LANE(g_unk009ce8c4, g_unk009ce9fc);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00502b60
void FortBloxHero_B_Reset(WORLDINFO_s *wi) {
  g_unk009ce9f0 = AIPathFindLocator(wi->aiSys2bf8, "ElectricFloor_1");
  g_unk009ce9f4 = AIPathFindLocator(wi->aiSys2bf8, "ElectricFloor_2");
  g_unk009ce9f8 = AIPathFindLocator(wi->aiSys2bf8, "ElectricFloor_3");
  g_unk009ce9fc = AIPathFindLocator(wi->aiSys2bf8, "ElectricFloor_4");
  NuSpecialFind(wi->scn140, &g_unk009ce960, "Coils_Lane1", 0);
  NuSpecialFind(wi->scn140, &g_unk009ce994, "Coils_Lane2", 0);
  NuSpecialFind(wi->scn140, &g_unk009ce7a4, "Coils_Lane3", 0);
  NuSpecialFind(wi->scn140, &g_unk009ce8c4, "Coils_Lane4", 0);
}

struct Unk004fdce0Bolt {
  u8 pad0[0x100];
  i16 platform; // 0x100
};

extern Unk004fdce0Bolt *g_unk009ce7b0;
extern f32 g_unk009ce814[16];
i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type,
                      i32 damage, GameObject_s *object, i32 hit_context);
struct AILOCATORSET_s;
struct Unk509160State {       // size 0x70
  nuvec_s pos;                // 0x00
  f32 descent;                // 0x0c
  i32 drop;                   // 0x10
  GameObject_s *chopper;      // 0x14
  nuhspecial_s flare;         // 0x18
  nuhspecial_s bomb;          // 0x24
  AILOCATORSET_s *chop_locs;  // 0x30
  AILOCATORSET_s *flare_locs; // 0x34
  GIZAIMESSAGE_s *goto_msg;   // 0x38
  GIZAIMESSAGE_s *flare_msg;  // 0x3c
  GIZAIMESSAGE_s *bomb_msg;   // 0x40
  nuvec_s target;             // 0x44
  f32 f50;                    // 0x50
  f32 f54;                    // 0x54
  f32 f58;                    // 0x58
  u16 h60;                    // 0x5c
  u16 h62;                    // 0x5e
  GIZMOBLOWUP_s *blowups[3];  // 0x60
  NuDynamicLight *light;      // 0x6c
};

struct AILOCATORSET_s;

struct AILOCATORSET_s {
  char name[0x10];
  i8 locator_count;
  u8 pad11[3];
  u8 *locator_entries;
};

struct ZooDState {
  nuvec_s f00;         // 0x00
  GameObject_s *f0c;   // 0x0c
  AILOCATORSET_s *f10; // 0x10
  GIZMOBLOWUP_s *f14;  // 0x14
  nuhspecial_s f18;    // 0x18
  nuhspecial_s f24;    // 0x24
  GIZAIMESSAGE_s *f30; // 0x30
  GIZAIMESSAGE_s *f34; // 0x34
  f32 f38;             // 0x38
  u16 f3c;             // 0x3c
  u8 candidates[10];   // 0x3e
  u8 used[4];          // 0x48
};
// GLOBAL: LEGOBATMAN 0x009cea80
extern ZooDState g_unk009cea80;

struct AILOCATORSET_s;

struct Unk004fdce0Bolt;
struct bolt_s *Bolt_Add(struct BoltObj_s *owner, NUVEC *position, NUMTX *matrix,
                        i32 type_id, u32 hit_flags);
// GLOBAL: LEGOBATMAN 0x009ce7b0
extern Unk004fdce0Bolt *g_unk009ce7b0;
// GLOBAL: LEGOBATMAN 0x009ce7b4
extern Unk004fdce0Bolt *g_unk009ce7b4;
// GLOBAL: LEGOBATMAN 0x009ce814
extern f32 g_unk009ce814[];
// GLOBAL: LEGOBATMAN 0x00961c50
extern i32 g_unk00961c50;
// GLOBAL: LEGOBATMAN 0x009ce7b0
extern Unk004fdce0Bolt *g_unk009ce7b0;
// GLOBAL: LEGOBATMAN 0x009ce7b4
extern Unk004fdce0Bolt *g_unk009ce7b4;
// GLOBAL: LEGOBATMAN 0x009ce814
extern f32 g_unk009ce814[16];
// GLOBAL: LEGOBATMAN 0x009cea80
extern ZooDState g_unk009cea80;
// GLOBAL: LEGOBATMAN 0x009cea80
ZooDState g_unk009cea80 = {0};

// FUNCTION: LEGOBATMAN 0x00502c60
void FUN_00502c60(Unk004fdce0Bolt *bolt) {
  if (g_unk009ce7b0 != NULL && g_unk009ce7b0 == bolt && g_unk009ce7ec != NULL &&
      g_unk009ca264[0] != NULL &&
      ((Unk504850Msg *)g_unk009ca264[0])->value == 2.0f) {
    g_unk009ce7b4 = (Unk004fdce0Bolt *)Bolt_Add(
        0, g_unk009ce7ec, (numtx_s *)g_unk009ce814, g_unk00961c50, 0x10);
    ((Unk504850Msg *)g_unk009ca264[0])->value = 3.0f;
  }
  if (g_unk009ce7b4 != NULL && g_unk009ce7b4 == bolt &&
      g_unk009ca264[0] != NULL &&
      ((Unk504850Msg *)g_unk009ca264[0])->value == 3.0f) {
    *(u32 *)((u8 *)g_unk009ca23c[0] + 0xa0) |= 0x800000;
    GizmoBlowupBlowup(g_unk009ca23c[0], 1, 0, 1, 0, 1);
    ((Unk504850Msg *)g_unk009ca264[0])->value = 4.0f;
    g_unk009ce7b0 = NULL;
    g_unk009ce7b4 = NULL;
    return;
  }
  if (g_unk009ce7b0 != NULL && g_unk009ce7b0 == bolt && g_unk009ce7ec != NULL &&
      (*(Unk00503f10View **)&g_unk009ca264[1]) != NULL &&
      ((Unk504850Msg *)(*(Unk00503f10View **)&g_unk009ca264[1]))->value ==
          2.0f) {
    g_unk009ce7b4 = (Unk004fdce0Bolt *)Bolt_Add(
        0, g_unk009ce7ec, (numtx_s *)g_unk009ce814, g_unk00961c50, 0x10);
    ((Unk504850Msg *)(*(Unk00503f10View **)&g_unk009ca264[1]))->value = 3.0f;
  }
  if (g_unk009ce7b4 != NULL && g_unk009ce7b4 == bolt &&
      (*(Unk00503f10View **)&g_unk009ca264[1]) != NULL &&
      ((Unk504850Msg *)(*(Unk00503f10View **)&g_unk009ca264[1]))->value ==
          3.0f) {
    *(u32 *)((u8 *)g_unk009ca23c[1] + 0xa0) |= 0x800000;
    GizmoBlowupBlowup(g_unk009ca23c[1], 1, 0, 1, 0, 1);
    ((Unk504850Msg *)(*(Unk00503f10View **)&g_unk009ca264[1]))->value = 4.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x00502e70
void Unk_00502e70(void) {}
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);
i32 NuSpecialGetInstanceix(nuhspecial_s *handle);
extern "C" i32 FindPlatInst(i32 instance);
// GLOBAL: LEGOBATMAN 0x009c9fd0
extern GameObject_s *g_unk009c9fd0[8];
struct Unk0050db90Obj;
extern GIZMOBLOWUP_s *g_unk009ca23c[9];

struct BoltSlotFind;
BoltSlotFind *Bolt_Find(i32 type, nuvec_s *pos, void *owner);
void FindAnglesXY(nuvec_s *direction, u16 *x_rotation, u16 *y_rotation);
float SeekLinearF(float current, float target, float step);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecScale(nuvec_s *out, nuvec_s *v, float s);
void FUN_004b5f50(WORLDINFO_s *world, struct Zap4e0Obj *obj_, nuvec_s *a,
                  nuvec_s *b, f32 prob);
void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, f32 *radius);
f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
struct Unk4b5ed0Obj;
struct Unk4b5ed0Vec;
void GetUnk4b5ed0Pos(Unk4b5ed0Obj *obj, nuvec_s *out);
void FUN_006921e0(numtx_s *m, i32 *a);
extern f32 FRAMETIME;
struct Unk502e80Slot {
  nuvec_s pos;
  u8 pad[0x40 - 12];
};
struct Unk502e80Data {
  u8 pad0[0x1f0];
  i8 slot; // 0x1f0
};
struct Unk502e80Mid {
  u8 pad0[0x24];
  Unk502e80Data *data;
};
// GLOBAL: LEGOBATMAN 0x00aa0560
extern u16 temp_xrot;
// GLOBAL: LEGOBATMAN 0x00ab0568
extern u16 temp_yrot;

// FUNCTION: LEGOBATMAN 0x00502e80
void FortBloxHero_C_Update(WORLDINFO_s *world) {
  if (g_unk009ca264[0] != 0 && g_unk009ca264[0]->value == 1.0f) {
    g_unk009ce7b0 =
        (Unk004fdce0Bolt *)Bolt_Find(-1, 0, (*(char **)g_unk009c9fd0));
    if (g_unk009ce7b0 != 0 && g_unk009ce7b0->platform != 0 &&
        (g_unk009ce7d0 != 0 || g_unk009ce7d8 != 0) &&
        (g_unk009ce7b0->platform == g_unk009ce7d0 ||
         g_unk009ce7b0->platform == g_unk009ce7d8)) {
      g_unk009ca264[0]->value = 2.0f;
      g_unk009ce7ec = NuSpecialGetDrawPos(&g_unk009ce7b8);
      NuSpecialGetRadius(&g_unk009ce7b8, &g_unk009ce808, &g_unk009ce854);
      NuVecSub(&g_unk009ce7f0, (nuvec_s *)((u8 *)g_unk009ca23c[0] + 0x58),
               g_unk009ce7ec);
      NuVecNorm(&g_unk009ce7f0, &g_unk009ce7f0);
      NuVecScale(&g_unk009ce7f0, &g_unk009ce7f0, g_unk009ce854);
      FindAnglesXY(&g_unk009ce7f0, 0, 0);
      FUN_00502690((numtx_s *)g_unk009ce814, temp_xrot, temp_yrot);
    }
  }
  if ((*(Unk00503f10View **)&g_unk009ca264[1]) != 0 &&
      (*(Unk00503f10View **)&g_unk009ca264[1])->value == 1.0f) {
    g_unk009ce7b0 =
        (Unk004fdce0Bolt *)Bolt_Find(-1, 0, (*(char **)g_unk009c9fd0));
    if (g_unk009ce7b0 != 0 && g_unk009ce7b0->platform != 0 &&
        g_unk009ce7d4 != 0 && g_unk009ce7b0->platform == g_unk009ce7d4) {
      (*(Unk00503f10View **)&g_unk009ca264[1])->value = 2.0f;
      g_unk009ce7ec = NuSpecialGetDrawPos(&g_unk009ce7c4);
      NuSpecialGetRadius(&g_unk009ce7b8, &g_unk009ce808, &g_unk009ce854);
      NuVecSub(&g_unk009ce7f0, (nuvec_s *)((u8 *)g_unk009ca23c[1] + 0x58),
               g_unk009ce7ec);
      NuVecNorm(&g_unk009ce7f0, &g_unk009ce7f0);
      NuVecScale(&g_unk009ce7f0, &g_unk009ce7f0, g_unk009ce854);
      FindAnglesXY(&g_unk009ce7f0, 0, 0);
      FUN_00502690((numtx_s *)g_unk009ce814, temp_xrot, temp_yrot);
    }
  }
  if ((*(char **)&g_unk009c9fd0[1]) == 0) {
    (*(char **)&g_unk009c9fd0[1]) =
        (char *)GetNamedGameObject(world->aiSys2bf8, (char *)"TheRiddler");
  }
  if (g_unk009ca264[3] != 0 && g_unk009ca264[3]->value == 0.0f &&
      g_unk009ca264[4] != 0 && g_unk009ca264[4]->value == 0.0f) {
    g_unk009ce7dc = 0;
  } else {
    g_unk009ce7dc = 1;
  }
  if ((*(char **)&g_unk009c9fd0[1]) != 0 && g_unk009ca264[3] != 0 &&
      g_unk009ca264[4] != 0) {
    if (g_unk009ca264[3]->value == 1.0f || g_unk009ca264[4]->value == 1.0f) {
      *(f32 *)((*(char **)&g_unk009c9fd0[1]) + 0x11d4) =
          SeekLinearF(*(f32 *)((*(char **)&g_unk009c9fd0[1]) + 0x11d4), 1.0f,
                      (f32)(FRAMETIME * 5.0));
      if (g_unk009ce7dc != 0) {
        *(u16 *)((*(char **)&g_unk009c9fd0[1]) + 0x1644) +=
            FRAMETIME * 196608.0;
        f32 dist =
            NuVecDist(&((GameObject_s *)(*(char **)&g_unk009c9fd0[1]))->v80,
                      &g_unk009c9fd0[2]->v80, 0);
        nuvec_s from;
        nuvec_s to;
        i8 s = (*(Unk502e80Mid **)((*(char **)&g_unk009c9fd0[1]) + 0x54))
                   ->data->slot;
        if (s != -1) {
          from =
              ((Unk502e80Slot *)((*(char **)&g_unk009c9fd0[1]) + 0xbc8))[s].pos;
        }
        GetUnk4b5ed0Pos((Unk4b5ed0Obj *)g_unk009c9fd0[2], (nuvec_s *)&to);
        FUN_004b5f50(world, (struct Zap4e0Obj *)((*(char **)&g_unk009c9fd0[1])),
                     &from, &to, dist);
      } else {
        *(u16 *)((*(char **)&g_unk009c9fd0[1]) + 0x1644) += FRAMETIME * 65536.0;
      }
    } else {
      *(f32 *)((*(char **)&g_unk009c9fd0[1]) + 0x11d4) =
          SeekLinearF(*(f32 *)((*(char **)g_unk009c9fd0) + 0x11d4), 0.0f,
                      (f32)(FRAMETIME * 5.0));
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00503420
void FortBloxHero_C_Reset(WORLDINFO_s *world) {
  NuSpecialFind(WORLD->scn140, &g_unk009ce7b8, "Mirror1base", 0);
  g_unk009ce7d0 = FindPlatInst(NuSpecialGetInstanceix(&g_unk009ce7b8));
  NuSpecialFind(WORLD->scn140, &g_unk009ce7b8, "Mirror", 0);
  g_unk009ce7d8 = FindPlatInst(NuSpecialGetInstanceix(&g_unk009ce7b8));
  g_unk009ce7dc = 0;
  NuSpecialFind(WORLD->scn140, &g_unk009ce7c4, "Mirror1", 0);
  g_unk009ce7d4 = FindPlatInst(NuSpecialGetInstanceix(&g_unk009ce7c4));
  g_unk009ca264[0] = CheckGizAIMessage(gizaimessagesys, "FiringAtMirror1", 0);
  (*(Unk00503f10View **)&g_unk009ca264[1]) =
      (Unk00503f10View *)CheckGizAIMessage(gizaimessagesys, "FiringAtMirror2",
                                           0);
  g_unk009ca264[2] = CheckGizAIMessage(gizaimessagesys, "BossPhase", 0);
  g_unk009ca264[3] =
      CheckGizAIMessage(gizaimessagesys, "ShouldBeControlled", 0);
  g_unk009ca264[4] = CheckGizAIMessage(gizaimessagesys, "MoreControlled", 0);
  (*(char **)g_unk009c9fd0) =
      (char *)GetNamedGameObject(world->aiSys2bf8, "BankLaser1");
  (*(char **)&g_unk009c9fd0[1]) =
      (char *)GetNamedGameObject(world->aiSys2bf8, "BobRiddler");
  g_unk009c9fd0[2] = GetNamedGameObject(world->aiSys2bf8, "CheeseMonkey");
  g_unk009ca23c[0] = GizmoBlowUp_FindByName(world, "Core1");
  g_unk009ca23c[1] = GizmoBlowUp_FindByName(world, "Core2");
}

// FUNCTION: LEGOBATMAN 0x00503610
static void StreetsChase_Reset(WORLDINFO_s *world) {
  g_unk009ce8c0 = CheckGizAIMessage(gizaimessagesys, "msgOpenRoadblock", 0);
  g_unk009ce984 = CheckGizAIMessage(gizaimessagesys, "Onspotlight", 0);
  NuSpecialFind(world->scn140, &g_unk009ce908, "helicopter", 0);
  NuSpecialFind(world->scn140, &g_unk009ce8f8, "helicopter_spotlight", 0);
  NuSpecialFind(world->scn140, &g_unk009ce9e0, "exit_terr_dummy", 0);
  NuSpecialFind(world->scn140, &g_unk009ce914, "signal", 0);
  if (NuSpecialExistsFn(&g_unk009ce914)) {
    NuSpecialSetVisibility(&g_unk009ce914, 0);
  }
  if (NuSpecialExistsFn(&g_unk009ce908)) {
    g_unk009ce9a0 = *NuSpecialGetDrawMtx(&g_unk009ce908);
  } else {
    NuMtxSetIdentity(&g_unk009ce9a0);
  }
  if (NuSpecialExistsFn(&g_unk009ce8f8)) {
    g_unk009ce920 = *NuSpecialGetDrawMtx(&g_unk009ce8f8);
  } else {
    NuMtxSetIdentity(&g_unk009ce920);
  }
  NuMtxGetTranslation(&g_unk009ce9a0, &g_unk009ce978);
  g_unk009ce904 = 0.0f;
  g_unk009ce8d4.z = 0.0f;
  g_unk009ce8d4.y = 0.0f;
  g_unk009ce8d4.x = 0.0f;
  g_unk009ce8f0 = 0;
  g_unk009ce9ec = 0;
  g_unk009ce8f4 = 0;
  memset(g_unk009ce870, 0, 0x50);
  g_unk009ce8ec = -1;
  GameObject_s *o = Obj;
  for (i32 i = 0; i < 0x40; i++, o++) {
    if (o != NULL && (o->flags1fc & 1) && (o->flags1fc & 0x1000)) {
      if (*(u16 *)((char *)o + 0x15b0) == id_POLICECHOPPERBOSS) {
        o->flags140c |= 0x400000;
        g_unk009ce7a0 = o;
      }
      if (NuStrICmp(*(char **)((char *)o->p54 + 8), "policeTruckCab") == 0) {
        *(u32 *)((char *)o + 0x1580) &= ~0x10u;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00503870
static void FUN_00503870(void) {
  f32 a[10];
  u16 b[10];
  u8 c[12];
  i32 i;

  if (g_unk009ce9ec != 0) {
    g_unk009cea00 = 0;
    for (i = 0; i < g_unk009ce9ec; i++) {
      b[i] = (u16)id_RGOON_VAN;
      a[i] = 1.0f;
      if (g_unk009ce870[i].flag == 0) {
        g_unk009cea00++;
      }
    }
    ((void (*)(u16 *, NUVEC *, f32 *, i32, i32, i32))FUN_004e07b0)(
        b, (NUVEC *)c, a, g_unk009cea00, 0, 0);
  }
}
GIZOBSTACLE *GizObstacle_FindByName(GIZOBSTACLESYS_s *sys, char *name);
struct AIANTINODE;
AIANTINODE *AIAntinodeCreateSingleFrame(nuvec_s *position, f32 radius);

// FUNCTION: LEGOBATMAN 0x00503940
void Unk_00503940(WORLDINFO_s *world) {
  g_unk009ce990 = 0;
  StreetsChase_Reset(world);
}

// FUNCTION: LEGOBATMAN 0x00503960
void Unk_00503960(void) { FUN_00503870(); }

// FUNCTION: LEGOBATMAN 0x00503970
void StreetsChase_C_Reset(WORLDINFO_s *world) {
  g_unk009ce990 = 2;
  g_fa0[0] = GizObstacle_FindByName(world->giz_obstacle_sys, "HARLQUIN_PAD");
  g_fa0[1] = GizObstacle_FindByName(world->giz_obstacle_sys, "JOKER_PAD");
  g_unk009ca264[0] = CheckGizAIMessage(gizaimessagesys, "isitHarley", 0);
  (*(Unk00503f10View **)&g_unk009ca264[1]) =
      (Unk00503f10View *)CheckGizAIMessage(gizaimessagesys, "isitJoker", 0);
  if (g_fa0[0] != 0) {
    g_fa0[0]->flags |= 0x4000;
  }
  if (g_fa0[1] != 0) {
    g_fa0[1]->flags |= 0x4000;
  }
  StreetsChase_Reset(world);
}

// FUNCTION: LEGOBATMAN 0x00503a30
void Unk_00503a30(void) { FUN_00503870(); }

// FUNCTION: LEGOBATMAN 0x00503a40
void StreetsChase_D_Reset(WORLDINFO_s *world) {
  g_unk009ce988 = AIPathFindLocator(world->aiSys2bf8, "Boss");
  g_unk009ce98c = FindGameObject(id_TWO_FACE_TRUCK, 1, 0, 0, 0);
  g_unk009ca264[0] = CheckGizAIMessage(gizaimessagesys, "DeactivateHits", 0);
  g_unk009ce990 = 3;
  StreetsChase_Reset(world);
}

extern f32 FRAMETIME;
extern WORLDINFO_s *WORLD;
void NuMtxSetRotationX(numtx_s *m, i32 a);
void NuMtxRotateY(numtx_s *m, i32 a);
void AddVariableShotDebrisEffectTimed5(i32 effect_index, NUVEC *position,
                                       NUVEC *momentum, NUVEC *position_delta,
                                       i32 count, f32 duration,
                                       NUMTX *emitter_orientation,
                                       NUMTX *particle_orientation,
                                       u16 render_priority, i8 timed_flags);

struct Unk503ad0Mtx {
  f32 m[12];
  nuvec_s t;
  f32 w;
};
struct Unk503ad0Obj {
  char pad0[0xb98];
  Unk503ad0Mtx mtx[1];
};
static inline nuvec_s *Unk503ad0Set(nuvec_s *d, Unk503ad0Obj *o, i32 i) {
  d->x = o->mtx[i].t.x;
  d->y = o->mtx[i].t.y;
  d->z = o->mtx[i].t.z;
  return d;
}

// FUNCTION: LEGOBATMAN 0x00503ac0
void Unk_00503ac0(void) {}

// FUNCTION: LEGOBATMAN 0x00503ad0
void StreetsChase_VanParticles(char *obj, i32 idx) {
  f32 ab[2];
  u16 v = *(u16 *)(obj + 0x15b0);
  if (v == (u16)id_RGOON_VAN) {
    ab[0] = *(f32 *)(obj + 0x22c) * 10.0;
    ab[1] = *(f32 *)(obj + 0x22c) * 20.0;
    if (ab[0] > 20.0f) {
      ab[0] = 20.0f;
    }
  } else if (v == (u16)id_TWO_FACE_TRUCK) {
    ab[0] = 10.0f;
    ab[1] = 20.0f;
  } else {
    if (ab[0] > 20.0f) {
      ab[0] = 20.0f;
    }
  }
  if (ab[1] > 60.0) {
    ab[1] = 60.0f;
  }
  numtx_s m;
  nuvec_s pos;
  NuMtxSetRotationX(&m, 0x4000);
  NuMtxRotateY(&m, *(u16 *)(obj + 0x246));
  AddVariableShotDebrisEffectTimed5(
      *(i32 *)(*(char **)(*(char **)((char *)WORLD + 0x138) + 8) + 0xa00),
      Unk503ad0Set(&pos, (Unk503ad0Obj *)obj, idx), 0, (nuvec_s *)(obj + 0x68),
      (i32)ab[0], FRAMETIME, &m, 0, 0x4e20, 0);
  AddVariableShotDebrisEffectTimed5(
      *(i32 *)(*(char **)(*(char **)((char *)WORLD + 0x138) + 8) + 0x9ec), &pos,
      0, (nuvec_s *)(obj + 0x68), (i32)ab[1], FRAMETIME, &m, 0, 0x4e20, 0);
}

struct PlayerView_0060cfb0;
extern GIZMOBLOWUP_s *g_unk009ca23c[9];
// GLOBAL: LEGOBATMAN 0x00936540
extern u16 id_WALKERSUIT;
extern u32 g_unk0095f72c;
f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
f32 NuVecDot(nuvec_s *a, nuvec_s *b);
static f32 NuSinApprox(i32 angle);

// FUNCTION: LEGOBATMAN 0x00503ca0
void WayneVillainD_Reset(WORLDINFO_s *wi) {
  g_unk009ca23c[0] = GizmoBlowUp_FindByName(wi, "Electrode1");
  g_unk009ca23c[1] = GizmoBlowUp_FindByName(wi, "Electrode11");
  g_unk009ca23c[2] = GizmoBlowUp_FindByName(wi, "Electrode21");
  g_unk009ca23c[3] = GizmoBlowUp_FindByName(wi, "Electrode31");
  g_unk009ca23c[4] = GizmoBlowUp_FindByName(wi, "Electrode41");
  g_unk009ca23c[5] = GizmoBlowUp_FindByName(wi, "Electrode51");
  g_unk009ca23c[6] = GizmoBlowUp_FindByName(wi, "Electrode61");
  g_unk009ca23c[7] = GizmoBlowUp_FindByName(wi, "Electrode71");
}

// FUNCTION: LEGOBATMAN 0x00503d50
void FUN_00503d50(void) {
  for (char **pp = (char **)Player;
       (i32)pp < (i32)((char **)((PlayerView_0060cfb0 **)Player) + 2); pp++) {
    if (*pp != NULL && *(u8 *)(*pp + 0x257) == 0 &&
        (*(u32 *)(*pp + 0x1fc) & 0x1000) &&
        *(u16 *)(*pp + 0x15b0) == id_WALKERSUIT &&
        (*(u32 *)(*(char **)(*pp + 0x112c) + 4) & g_unk0095f72c)) {
      for (i32 i = 0; i < 8; i++) {
        if (g_unk009ca23c[i] != NULL) {
          f32 dist;
          nuvec_s dir;
          nuvec_s d;
          dist = NuVecDist((nuvec_s *)((char *)g_unk009ca23c[i] + 0x58),
                           (nuvec_s *)(*pp + 0x80), &d);
          dir.x = NuSinApprox(*(u16 *)(*pp + 0x5a));
          dir.z = NuCosApprox(*(u16 *)(*pp + 0x5a));
          dir.y = 0.0f;
          if (dist < *(f32 *)((char *)g_unk009ca23c[i] + 0xb4) + 0.1f &&
              NuVecDot(&dir, &d) > 0.0f) {
            GizmoBlowupBlowup(g_unk009ca23c[i], 3, -1, 10, 0, 0);
            break;
          }
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00503ee0
void WayneVillainE_Update(WORLDINFO_s *world) {
  if (g_unk009ca264[0] == 0) {
    g_unk009ca264[0] = CheckGizAIMessage(gizaimessagesys, "Disco_Complete", 0);
  }
}

// FUNCTION: LEGOBATMAN 0x00503f10
i32 WayneVillainE_DiscoOn(void) {
  Unk00503f10View *m = (Unk00503f10View *)g_unk009ca264[0];
  if (m != NULL && m->value == 1.0f) {
    return 1;
  }
  return 0;
}

struct Unk504740V3 {
  f32 x, y, z;
};
struct Unk504740Obj {
  char pad0[0x3c8];
  u8 idx;
};
struct Unk504740Part {
  char pad0[0x30];
  Unk504740V3 pos;
  char pad3c[0xd4 - 0x3c];
  Unk504740Obj *obj;
};
struct Unk504740Loc {
  char pad0[0x10];
  Unk504740V3 pos;
};
AILOCATOR_s *GetPlantLocator(char *name);
void GameCam_HitJudder(void);
void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 flags);
void PlaySfx(char *name, nuvec_s *position);
void GizmoBlowupAddDefaultExplosionDebris(nuvec_s *position);

#define FACT_ACT(o) ((o) && ((o)->flags & 1) && ((o)->flags & 2))

// FUNCTION: LEGOBATMAN 0x00503f40
void Factory_A_Update(WORLDINFO_s *world) {
  if (g_fa0[0] == 0) {
    g_fa0[0] = GizObstacle_FindByName(world->giz_obstacle_sys, "obstavle8");
  }
  if (g_fa0[1] == 0) {
    g_fa0[1] = GizObstacle_FindByName(world->giz_obstacle_sys, "G_Icecream");
  }
  if (g_fa0[2] == 0) {
    g_fa0[2] = GizObstacle_FindByName(world->giz_obstacle_sys, "DomeB");
  }
  if (g_fa0[3] == 0) {
    g_fa0[3] = GizObstacle_FindByName(world->giz_obstacle_sys, "obstGFloor");
  }
  if ((FACT_ACT(g_fa0[0]) && (g_fa0[0]->parts->flags_low & 1)) ||
      (FACT_ACT(g_fa0[1]) && (g_fa0[1]->parts->flags_low & 1)) ||
      (FACT_ACT(g_fa0[2]) && (g_fa0[2]->parts->flags_low & 1)) ||
      (FACT_ACT(g_fa0[3]) && (g_fa0[3]->parts->flags_low & 1))) {
    NUVEC pos;
    pos.x = -3.28f;
    pos.y = -3.5f;
    pos.z = -0.95f;
    AIAntinodeCreateSingleFrame(&pos, 1.01f);
  }
}
extern "C" void NuSpecialSetVisibility(void *special_ptr, int visible);
void GizBuildit_SetVisibility(GIZBUILDIT_s *buildit, i32 visible);

struct Unk509160Light {
  i32 mode;
  u8 pad4;
  u8 b5;
  u8 b6;
  char pad7[0x29];
  f32 f30;
  f32 f34;
  char pad38[0x10];
  NUVEC pos;
};
struct Unk5103a0Obj;
struct Cam00705500 *NuDynamicLightAlloc(void);

struct Fun509410Part {
  char pad0[0x30];
  f32 x, y, z;
  char pad1[0x44];
  f32 f80, f84, f88;
  char pad2[0x74];
  f32 f100, f104;
  char pad3[0x40];
  u32 flags148;
  char pad4[0xca];
  u8 b216;
};
struct __declspec(align(16)) V4_509410 {
  f32 x, y, z, w;
  V4_509410(f32 x, f32 y, f32 z, f32 w) : x(x), y(y), z(z), w(w) {}
};

struct Fun509410Entry {
  char pad0[0x44];
  u8 flags;
  char pad1[0xb];
};
struct Fun509410World {
  char pad0[0x47a0];
  Fun509410Entry *entries;
  u32 count;
};
i32 FUN_005e54c0(struct Unk005e54c0A *a, struct Unk005e54c0B *b, f32 *out,
                 i32 force);
void KillPart(PART_s *part, i32 reason);
AILOCATORSET_s *AIPathFindLocatorSet(AISYS_s *system, char *name);
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);
// GLOBAL: LEGOBATMAN 0x009456d4
extern f32 g_unk009456d4;
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);
struct AIAREA_s;
AIAREA_s *AISysFindArea(AISYS_s *sys, char *name);
void FUN_005f8b20(int *p);
void SurfaceMaskOn(u32 *surface_mask);
extern u32 g_unk009623b4;

struct Unk0050d450Area;
extern Unk0050d450Area *g_unk009ca160[3];
extern AILOCATOR_s *g_unk009ca2dc[];
// GLOBAL: LEGOBATMAN 0x00aca1f4
extern u32 g_unk00aca1f4;

struct Unk00509fe0AiSys {
  u8 pad0[0x244];
  struct AIAREA_s *areas; // 0x244
};

struct AIAREA_s {
  u8 pad0[0x38];
  Unk00509fe0AiSys *sys; // 0x38
  u8 pad3c[0x40 - 0x3c];
};

i32 KillGameObject(GameObject_s *obj, i32 reason, i32 unused);
void KillParts(GameObject_s *go, i32 animation, i32 excluded, i32 mode,
               f32 vertical_scale, i32 use_reset_velocity, u16 *angle, f32 amp);
struct Unk5f8e80View;
i32 SetObjOnSurface(GameObject_s *o, i32 mode);
void InitSurfaceInfo(GameObject_s *game_object);
extern nuvec_s v000;

GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);
GIZMOBLOWUP_s *GizmoBlowUp_FindByName(WORLDINFO_s *world, char *name);

struct CutStopInfo_unk;
extern CutStopInfo_unk *g_unk00acb71c;
// GLOBAL: LEGOBATMAN 0x009f7808
extern char g_credits_flags[0x80];

struct Unk50b530Part {
  numtx_s *matrix;
  u32 pad4;
  nuvec_s *velocity;
  u32 padc[2];
  f32 start_radius;
  f32 end_radius;
  f32 gravity;
  u32 pad20;
  nuhspecial_s *special;
  u32 pad28;
  u32 flags;
  u32 pad30[3];
  void (*impact_fn)(PART_s *);
  void (*collide)(PART_s *);
  void (*kill_fn)(PART_s *);
  u32 pad48[2];
  u32 pad50;
  u32 pad54;
  u32 f58;
  u32 f5c;
  u32 pad60[(0x9c - 0x60) / 4];
  f32 time_step;
  u32 pada0[(0xb4 - 0xa0) / 4];
  f32 fade_time;
  u32 padb8;
  u32 fbc;
  u32 padc0[2];
  u32 fc8;
  u32 padcc[(0xd4 - 0xcc) / 4];
  u8 flicker;
  u8 padd5;
  u16 padd6;
};
struct Unk50a3e0Part {
  u8 pad0[0x148];
  u32 flags148;
  u8 pad14c[0x210 - 0x14c];
  i32 f210;
  u8 pad214[2];
  u8 b216;
  u8 pad217[0x228 - 0x217];
  i32 f228;
  f32 f22c;
};
struct Unk50a3e0Dims {
  u8 pad0[0x219];
  i8 locator;
};
void PartImpact_ThermalDetonator(PART_s *part);
void PartKill_ThermalDetonator(PART_s *obj_, i32 arg);
struct AddPartParams;
// GLOBAL: LEGOBATMAN 0x0095e070
extern AddPartParams Default_ADDPART;
extern f32 FRAMETIME;

extern void NuMtxSetTranslation(numtx_s *m, nuvec_s *v);
void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, f32 *radius);
struct PART_s;
struct AddPartParams;
PART_s *AddPart(AddPartParams *part);
i32 ObjHitObj_Flags(GameObject_s *obj);
i32 GameAudio_GetPlrSfxBits(void *object_ptr);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 arg);
void PartCollide_2D(PART_s *part);
void PartCollide_3D(PART_s *part);
void PartImpact_Brick(PART_s *part);

extern WORLDINFO_s *WORLD;
struct Unk00492cb0 {
  void SetPos(const f32 *v);
};
extern "C" void FUN_005093e0(PART_s *part);
static void FUN_00509620(PART_s *part);
extern i32 PartDraw_Flickerer(PART_s *part);

void PartKill_ThermalDetonator(PART_s *obj, i32 arg);
void PlayerTakeHit(GameObject_s *obj, GameObject_s *att);
void SetFlicker(GameObject_s *object, float duration);
i32 qrand(void);
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
// GLOBAL: LEGOBATMAN 0x009456d8
extern f32 g_unk009456d8;

extern u32 g_unk0095f730;
extern i32 spinner_gizmotype_id;
extern GIZMO_s *g_unk009ca180[12];

struct GAMEANIMSET_s;
typedef struct GAMEANIMSET_s GAMEANIMSET;
void GameAnimSet_JumpToAnimPos(GAMEANIMSET *set, f32 position);
f32 GameAnimSet_GetCompletionRatio(GAMEANIMSET *set);

struct Unk0050a8c0Obj {
  u8 pad00[0x68];
  GAMEANIMSET *anim; // 0x68
  u8 pad6c[4];
  f32 ratio; // 0x70
  u8 pad74[8];
  u16 i7c; // 0x7c
};

struct GravityLevel;
// GLOBAL: LEGOBATMAN 0x009ca80c
extern GravityLevel *g_unk009ca80c;

struct Unk0050a950Char {
  u8 pad00[0x24c];
  i8 c24c; // 0x24c
};
struct Unk0050a950Obj {
  u8 pad00[0x24];
  Unk0050a950Char *p24; // 0x24
};

struct DETONATOR_s;

struct View_00510220 {
  char pad0[0x28];
  f32 f28;
};
// GLOBAL: LEGOBATMAN 0x009cef58
extern View_00510220 *g_unk009cef58;
// GLOBAL: LEGOBATMAN 0x009cef4c
extern const char *g_unk009cef4c;
// GLOBAL: LEGOBATMAN 0x009cef50
extern nuvec_s *g_unk009cef50;
// GLOBAL: LEGOBATMAN 0x009cef54
extern f32 g_unk009cef54;
// GLOBAL: LEGOBATMAN 0x009cef5c
extern GIZAIMESSAGE_s *g_unk009cef5c;
extern nuvec_s v000;

struct Unk0050b6a0V3 {
  f32 x, y, z;
};
struct Unk0050b6a0Obj {
  i32 mode;
  u8 f4;
  u8 b5;
  u8 b6;
  char pad7[9];
  f32 v10[4];
  f32 v[4];
  f32 f30;
  f32 f34;
  f32 f38;
  char pad3c[4];
  f32 f40;
  char pad44[4];
  Unk0050b6a0V3 c48;
};
// GLOBAL: LEGOBATMAN 0x00945624
extern f32 g_unk00945624;
static i16 NuASin(f32 sin);

static inline void Unk0050b6a0Set(f32 *v, f32 x, f32 y, f32 z, f32 w) {
  __declspec(align(16)) f32 t[4];
  t[0] = x;
  t[1] = y;
  t[2] = z;
  t[3] = w;
  v[0] = t[0];
  v[1] = t[1];
  v[2] = t[2];
  v[3] = t[3];
}

// The original subtracts in 16 bits: its NuASin returns a u16 angle.
static __forceinline i16 Unk0050b6a0Angle(f32 sine) {
  i16 a = 0x4000;
  a -= (u16)NuASin(sine);
  return a;
}

i32 Cheat_IsOn(CHEAT_s *cheat);
// GLOBAL: LEGOBATMAN 0x00936f10
extern CHEAT_s g_unk00936f10[71];
void AlertSurroundingCreatures(GameObject_s *object, nuvec_s *pos, int flag);
struct EXPLOSION *Detonate(nuvec_s *position, i32 flags, f32 radius);
void *GizmoGetPos(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo);
f32 NuVecXZDist(nuvec_s *a, nuvec_s *b, nuvec_s *d);
struct GIZOBSTACLE_s;
void GizObstacle_PlayForwards(GIZOBSTACLE_s *obstacle);

void FUN_0050b410(PART_s *part);

struct Unk5103a0Obj {
  i32 i0;
  u8 pad4;
  u8 b5;
  u8 b6;
  char pad7[9];
  f32 v10[4];
  char pad20[0x10];
  f32 f30;
  f32 f34;
  f32 f38;
  char pad3c[4];
  f32 f40;
  char pad44[4];
  i32 v48[3];
};
extern Unk5103a0Obj *g_unk009cefb8;
extern f32 g_unk00945734;
extern f32 g_unk00945738;
extern f32 g_unk0094573c;
// GLOBAL: LEGOBATMAN 0x0094574c
extern NUVEC g_unk0094574c;

i32 FUN_0050be00(f32 sin);

extern "C" void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                       f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                       u8 green, u8 blue);

struct Unk510930Obj {
  char pad0[0xa0];
  u32 flags : 1;
};
// GLOBAL: LEGOBATMAN 0x009ca300
extern nuhspecial_s LevHSpecial[88];
i32 NuSpecialGetVisibilityFn(nuhspecial_s *sp);
// GLOBAL: LEGOBATMAN 0x0093653c
extern i16 id_BULLDOZER;
// GLOBAL: LEGOBATMAN 0x009cec78
extern Unk0050b6a0Obj *g_unk009cec78;
// GLOBAL: LEGOBATMAN 0x009ceaec
Unk0050b6a0Obj *g_unk009ceaec = 0;
extern f32 g_unk0094562c;

struct __declspec(align(16)) View50b7f0Vec {
  f32 x, y, z, w;
};

struct Cam00705500;
Cam00705500 *NuDynamicLightAlloc(void);

struct Unk510a90W7 {
  u32 w[7];
};
struct Unk510a90State {
  u8 pad0[0x28];
  f32 f28;
};
struct Unk510a90Cam {
  u8 pad0[0x10];
  nuvec_s v10;
  u32 pad1c;
  Unk510a90W7 w20;
};
struct Unk510a90Blow {
  u8 pad0[0x30];
  nuvec_s v30;
  u8 pad3c[0xa0 - 0x3c];
  u32 flags;
  u8 pada4[0xf6 - 0xa4];
  u16 angle;
};
struct Unk510a90Src {
  u8 pad0[0x246];
  u16 angle;
  u8 pad248[0x257 - 0x248];
  u8 b257;
  u8 pad258[0x3e8 - 0x258];
  Unk510a90W7 w3e8;
  u8 pad404[0xbc8 - 0x404];
  nuvec_s vbc8;
  u8 padbd4[0xc08 - 0xbd4];
  nuvec_s vc08;
};
struct Unk510a90S {
  Unk510a90Cam *p0;
  u32 pad4;
  Unk510a90Blow *p8;
  Unk510a90Blow *pc;
  Unk510a90State *p10;
  Unk510a90State *p14;
  Unk510a90State *p18;
  Unk510a90Src *p1c;
  void *p20;
  GIZMO_s *p24;
};

// GLOBAL: LEGOBATMAN 0x009ced8c
extern Unk510a90S g_unk009ced8c;
// GLOBAL: LEGOBATMAN 0x009cefbc
extern Unk510a90S g_unk009cefbc;
// GLOBAL: LEGOBATMAN 0x009cede8
extern Unk510a90S g_unk009cede8;
// GLOBAL: LEGOBATMAN 0x009cedb4
extern i32 g_unk009cedb4;
// GLOBAL: LEGOBATMAN 0x009cef78
extern nugscn_s *g_unk009cef78;
// GLOBAL: LEGOBATMAN 0x00936510
extern i16 id_POLICETRUCK;
extern i32 obstacle_gizmotype_id;
GIZMO_s *GizmoFindByData(GIZMOSYS_s *gizmo_sys, i32 type_id, void *data);
struct nugscn_s *IconScene_FindById(i32 id);

void GizmoSetVisibility(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 visible, i32 a);
void GizmoBlowup_SetVisibility(GIZMOBLOWUP_s *blowup, i32 visible);
void GizmoBlowupUpdateMatrix(GIZMOBLOWUP_s *blowup);

struct Unk00510a30Obj {
  i32 i00, i04, i08, i0c, i10, i14, i18, i1c, i20, i24;
};

void Hint_SetComplete(i32 id);

// GLOBAL: LEGOBATMAN 0x00936514
extern u16 id_CLOWNWALKER;
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

struct Unk508b40Part {
  u8 pad0[0x148];
  u32 flags148;
  u8 pad14c[0x210 - 0x14c];
  i32 f210;
  u8 pad214[2];
  u8 b216;
  u8 pad217[0x228 - 0x217];
  f32 f228;
  f32 f22c;
  f32 f230;
};
extern nuvec_s v000;
static void FUN_00508a10(PART_s *part);
void PartStop_Flickerer(PART_s *part);
void MakeThrowVector(nuvec_s *out_, nuvec_s *from, nuvec_s *q_, nuvec_s *vel,
                     f32 spd, f32 grav);
AILOCATORSET_s *AIPathFindLocatorSet(AISYS_s *system, char *name);
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);

struct Unk00508a10Part {
  u8 pad0[0x228];
  f32 f228;
  f32 f22c;
  f32 f230;
};
struct Unk00508a10Blowup {
  u8 pad0[0x54];
  nuvec_s pos; // 0x54
};

void PartImpact_Seed(Unk504740Part *part);
void PartImpact_BlackSeed(Unk504740Part *part);
void PartKill_BlackSeed(void *part, i32 a2);
extern f32 g_unk009454f8;
float NuRandFloat(void);

// GLOBAL: LEGOBATMAN 0x00967aec
extern i32 gizspecial_gizmotype_id;

i32 GizmoGetOutput(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 a3, i32 a4);
void Unk_0050b6a0();
void Unk0050b7f0(WORLDINFO_s *world);
extern "C" void NuSpecialSetVisibility(void *special_ptr, int visible);

struct SPLINEPOS_s;
// GLOBAL: LEGOBATMAN 0x009455fc
extern nuvec_s g_unk009455fc;
extern f32 g_unk009455ec;
extern i32 MiniCutCam;
extern i32 NuAtan2D(f32 dx, f32 dy);
extern void NuMtxPreRotateX(numtx_s *m, i32 a);
extern void NuMtxPreRotateZ(numtx_s *m, i32 a);
void NuSpecialSetDrawMtx(nuhspecial_s *special_, numtx_s *mtx);
void FUN_0050b530(void);
void MoveSplinePosition(SPLINEPOS_s *position, f32 distance);
struct View50b7f0Obj {
  char pad0[0x80];
  nuvec_s v80;
  char pad8c[0xac - 0x8c];
  f32 fac;
  char pad_b0[0x1fc - 0xb0];
  u32 f1fc;
  char pad200[0x257 - 0x200];
  u8 b257;
};
struct View50b7f0Cam {
  char pad0[0x28];
  f32 f28;
};

extern f32 g_unk009cec80;
extern f32 g_unk009455e8;
extern f32 g_unk009455f0;
extern f32 g_unk009455f4;
extern nuvec_s g_unk00945614;
void *edSpline_SplineFind(WORLDINFO_s *world, char *name);
void InitSplinePosition(SPLINEPOS_s *position, nugspline_s *spline,
                        f32 distance, i32 looping);

struct Unk50af50Vec3 {
  f32 x, y, z;
};

struct Unk0050bc50Obj {
  u8 pad00[0x24];
  GameObject_s *obj; // 0x24
  u8 pad28[0x30 - 0x28];
  f32 f30; // 0x30
};
// GLOBAL: LEGOBATMAN 0x00936438
extern i16 id_PENGUIN;
// GLOBAL: LEGOBATMAN 0x00945714
extern f32 g_unk00945714;

void FUN_00507100(void);
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage,
              i32 flags, i32 probe, i32 ignored);
// GLOBAL: LEGOBATMAN 0x009455e4
extern i32 g_unk009455e4;

// GLOBAL: LEGOBATMAN 0x009608a0
extern i32 g_unk009608a0;
// GLOBAL: LEGOBATMAN 0x00ab0894
extern i32 FreePlay;
// GLOBAL: LEGOBATMAN 0x009ca84c
extern LEVELDATA_s *g_unk009ca84c;

// FUNCTION: LEGOBATMAN 0x00504100
void BotanicGardens_B_Reset(WORLDINFO_s *wi) {
  FUN_005f8b20((int *)&g_unk009623b4);
  SurfaceMaskOn((u32 *)&g_unk00aca1f8);
  g_unk009ca180[0] =
      GizmoFindByName(wi->gizmoSys2b0c, techno_gizmotype_id, "techno1");
  g_unk009ca23c[0] = GizmoBlowUp_FindByName(wi, "bomb_dropb1");
}

extern i16 id_POISONBATTRAP;
struct ANIMPACKET_s;
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
void GizObstacles_AddTrigger(nuvec_s *pos, i32 type);

// FUNCTION: LEGOBATMAN 0x00504160
void FUN_00504160(WORLDINFO_s *wi) {
  for (i32 i = 0; i < HIGHGAMEOBJECT; i++) {
    if ((u16)Obj[i].character_id == (u16)id_POISONBATTRAP &&
        Obj[i].b9db == 0x17) {
      Obj[i].process_when_deactivated = 1;
      Obj[i].b9db = -1;
    } else if ((u16)Obj[i].character_id == (u16)id_POISONBATTRAP &&
               (*(u32 *)((u8 *)g_unk009ca23c[0] + 0xa0) & 0x4000) &&
               Obj[i].b9db == 0x73 && Obj[i].s9d0 == 0xb8) {
      f32 *t =
          AnimPlaying((ANIMPACKET_s *)((u8 *)&Obj[i] + 8), Obj[i].s9d0, 1, 0);
      if (*t > 10.0f)
        NuMtxSetTranslation((numtx_s *)g_unk009ca23c[0],
                            (nuvec_s *)((u8 *)&Obj[i] + 0xc08));
    }
  }
  if (g_unk009ca180[0] != NULL) {
    u8 *o = *(u8 **)g_unk009ca180[0];
    if (o != NULL && wi->grabber_sys != NULL && (o[0x8b] & 1) &&
        *(i32 *)(o + 0x70) != 0)
      GizObstacles_AddTrigger((nuvec_s *)((u8 *)wi->grabber_sys + 0x58c), 0x20);
  }
}

// FUNCTION: LEGOBATMAN 0x005042e0
void FUN_005042e0(WORLDINFO_s *wi) {
  FUN_005f8b20((int *)&g_unk009623b4);
  SurfaceMaskOn((u32 *)&g_unk00aca1f8);
}

// FUNCTION: LEGOBATMAN 0x00504300
void FUN_00504300(void) {
  g_unk009ca264[0] = CheckGizAIMessage(gizaimessagesys, "Phase", 0);
  (*(Unk00503f10View **)&g_unk009ca264[1]) =
      (Unk00503f10View *)CheckGizAIMessage(gizaimessagesys, "Stage", 0);
  for (i32 i = 0; i < 12; i++) {
    ((Unk504850Giz **)&g_unk009c9fc0[0])[i] = NULL;
  }
}

struct Unk00504390Info {
  u8 pad00[0x18];
  i32 i18; // 0x18
};
struct Unk00504390Obj {
  u8 pad00[0x50];
  Unk00504390Info *info; // 0x50
  u8 pad54[0x9db - 0x54];
  i8 state; // 0x9db
  u8 pad9dc[0xc08 - 0x9dc];
  nuvec_s pos; // 0xc08
  u8 padc14[0x1418 - 0xc14];
  u32 flags; // 0x1418
};
struct Unk00504390Out {
  u8 pad00[0x10];
  nuvec_s pos; // 0x10
};

// FUNCTION: LEGOBATMAN 0x00504390
void FUN_00504390(Unk00504390Obj *obj, Unk00504390Out *out) {
  if (obj != NULL) {
    if (obj->info->i18 != 0) {
      out->pos = obj->pos;
    }
    if (obj->state == 0x17) {
      obj->flags |= 8;
      obj->state = -1;
    }
  }
}

char *FUN_005cab70(struct Unk005cab70Obj *obj, const char *name);

// FUNCTION: LEGOBATMAN 0x005043f0
void BotanicGardens_D_Update(WORLDINFO_s *world) {
  AILOCATOR_s *mouth1 = AIPathFindLocator(world->aiSys2bf8, "PLANTMOUTH1");
  AILOCATOR_s *mouth2 = AIPathFindLocator(world->aiSys2bf8, "PLANTMOUTH2");
  AILOCATOR_s *mouth3 = AIPathFindLocator(world->aiSys2bf8, "PLANTMOUTH3");

  if ((*(Unk504850Giz **)&g_unk009c9fc0[0]) == 0 ||
      (*(Unk504850Giz **)&g_unk009c9fc0[1]) == 0 ||
      (*(Unk504850Giz **)&g_unk009c9fc0[2]) == 0) {
    (*(Unk504850Giz **)&g_unk009c9fc0[0]) =
        (Unk504850Giz *)FUN_005cab70((struct Unk005cab70Obj *)world, "BOMB_A");
    (*(Unk504850Giz **)&g_unk009c9fc0[1]) =
        (Unk504850Giz *)FUN_005cab70((struct Unk005cab70Obj *)world, "BOMB_B");
    (*(Unk504850Giz **)&g_unk009c9fc0[2]) =
        (Unk504850Giz *)FUN_005cab70((struct Unk005cab70Obj *)world, "BOMB_C");
    GizBuildit_SetVisibility(
        (GIZBUILDIT_s *)(*(Unk504850Giz **)&g_unk009c9fc0[0]), 0);
    GizBuildit_SetVisibility(
        (GIZBUILDIT_s *)(*(Unk504850Giz **)&g_unk009c9fc0[1]), 0);
    GizBuildit_SetVisibility(
        (GIZBUILDIT_s *)(*(Unk504850Giz **)&g_unk009c9fc0[2]), 0);
  }

  if ((*(GameObject_s **)g_unk009c9fd0) == 0 ||
      (*(char **)&g_unk009c9fd0[1]) == 0 || g_unk009c9fd0[2] == 0) {
    (*(GameObject_s **)g_unk009c9fd0) =
        GetNamedGameObject(world->aiSys2bf8, "Plant1");
    (*(char **)&g_unk009c9fd0[1]) =
        (char *)GetNamedGameObject(world->aiSys2bf8, "Plant2");
    g_unk009c9fd0[2] = GetNamedGameObject(world->aiSys2bf8, "Plant3");
  }

  FUN_00504390((Unk00504390Obj *)(*(GameObject_s **)g_unk009c9fd0),
               (Unk00504390Out *)mouth1);
  FUN_00504390((Unk00504390Obj *)(*(char **)&g_unk009c9fd0[1]),
               (Unk00504390Out *)mouth2);
  FUN_00504390((Unk00504390Obj *)g_unk009c9fd0[2], (Unk00504390Out *)mouth3);
}

// FUNCTION: LEGOBATMAN 0x00504680
AILOCATOR_s *GetPlantLocator(char *name) {
  AILOCATOR_s *locator = NULL;
  if (NuStrICmp(name, "Plant1") == 0)
    locator =
        AIPathFindLocator(WorldInfo_CurrentlyActive()->aiSys2bf8, "SEED1");
  else if (NuStrICmp(name, "Plant2") == 0)
    locator =
        AIPathFindLocator(WorldInfo_CurrentlyActive()->aiSys2bf8, "SEED2");
  else if (NuStrICmp(name, "Plant3") == 0)
    locator =
        AIPathFindLocator(WorldInfo_CurrentlyActive()->aiSys2bf8, "SEED3");
  return locator;
}

// FUNCTION: LEGOBATMAN 0x00504740
void PartImpact_Seed(Unk504740Part *part) {
  Unk504740Obj *o = part->obj;
  char *e = *(char **)((char *)WorldInfo_CurrentlyActive()->aiSys2bf8 + 0x224) +
            o->idx * 0xa8;
  GameCam_HitJudder();
  NewRumbleAllPlayers(0.0f, 0.0f, 2, 0);
  Unk504740V3 *pp = &part->pos;
  PlaySfx("GreenManGrow", (nuvec_s *)pp);
  Unk504740Loc *loc = (Unk504740Loc *)GetPlantLocator(e);
  Unk504740V3 p = *pp;
  p.y += 0.5;
  p.y = GameShadow(0, (nuvec_s *)&p, 2.0f, 0);
  if (p.y != 1000000000.0) {
    loc->pos = p;
    GizmoBlowupAddDefaultExplosionDebris((nuvec_s *)&p);
  }
}

// FUNCTION: LEGOBATMAN 0x00504850
void PartKill_BlackSeed(void *part, i32 a2) {
  PlaySfx("Inflate_Short", (nuvec_s *)((char *)part + 0x30));
  if (((Unk504850Msg *)g_unk009ca264[0])->value == 0.0f) {
    UNK504850_SHOW((*(Unk504850Giz **)&g_unk009c9fc0[0]))
  } else if (((Unk504850Msg *)g_unk009ca264[0])->value == 1.0f) {
    UNK504850_SHOW((*(Unk504850Giz **)&g_unk009c9fc0[1]))
  } else {
    UNK504850_SHOW((*(Unk504850Giz **)&g_unk009c9fc0[2]))
  }
}

// FUNCTION: LEGOBATMAN 0x00504a40
void PartImpact_BlackSeed(Unk504740Part *part) {
  Unk504740Obj *o = part->obj;
  char *e = *(char **)((char *)WorldInfo_CurrentlyActive()->aiSys2bf8 + 0x224) +
            o->idx * 0xa8;
  GameCam_HitJudder();
  NewRumbleAllPlayers(0.0f, 0.0f, 2, 0);
  Unk504740V3 *pp = &part->pos;
  PlaySfx("GreenManGrow", (nuvec_s *)pp);
  if (((Unk504850Msg *)g_unk009ca264[0])->value == 0.0f) {
    UNK504850_SHOW((*(Unk504850Giz **)&g_unk009c9fc0[0]))
  } else if (((Unk504850Msg *)g_unk009ca264[0])->value == 1.0f) {
    UNK504850_SHOW((*(Unk504850Giz **)&g_unk009c9fc0[1]))
  } else {
    UNK504850_SHOW((*(Unk504850Giz **)&g_unk009c9fc0[2]))
  }
  Unk504740Loc *loc = (Unk504740Loc *)GetPlantLocator(e);
  Unk504740V3 p = *pp;
  p.y += 0.5;
  p.y = GameShadow(0, (nuvec_s *)&p, 2.0f, 0);
  if (p.y != 1000000000.0) {
    loc->pos = p;
    GizmoBlowupAddDefaultExplosionDebris((nuvec_s *)&p);
  }
}

// FUNCTION: LEGOBATMAN 0x00504cf0
void BotanicGardens_D_FireSeed(GameObject_s *obj, i32 type) {
  Unk50b530Part part = (*(Unk50b530Part *)&Default_ADDPART);
  nuhspecial_s special;
  numtx_s mtx;
  nuvec_s vec;
  GameCam_HitJudder();
  NewRumbleAllPlayers(0.0f, 0.0f, 1, 0);
  PlaySfx("Chomp_Plant_Spit", &obj->v80);
  if (type == 0) {
    NuSpecialFind(WorldInfo_CurrentlyActive()->scn140, &special, "SEED", 0);
    part.impact_fn = ((void (*)(PART_s *))PartImpact_Seed);
    NuMtxSetIdentity(&mtx);
    NuMtxSetTranslation(&mtx, (nuvec_s *)&obj->locator_mtx[1].m[12]);
    mtx.m31 = mtx.m31 + (f64)0.12f;
    memset(&vec, 0, sizeof(vec));
    vec.x = -0.2f - NuRandFloat() * 0.5;
    vec.y = 0.5f;
    NuVecScale(&vec, &vec, 3.0f);
  } else {
    NuSpecialFind(WorldInfo_CurrentlyActive()->scn140, &special, "BOMB_SEED",
                  0);
    part.impact_fn = ((void (*)(PART_s *))PartImpact_BlackSeed);
    part.kill_fn = ((void (*)(PART_s *))PartKill_BlackSeed);
    NuMtxSetIdentity(&mtx);
    NuMtxSetTranslation(&mtx, (nuvec_s *)&obj->locator_mtx[1].m[12]);
    mtx.m31 = mtx.m31 + (f64)0.12f;
    memset(&vec, 0, sizeof(vec));
    if (((Unk504850Msg *)g_unk009ca264[0])->value == 0.0f)
      NuVecSub(&vec,
               (nuvec_s *)((u8 *)(*(Unk504850Giz **)&g_unk009c9fc0[0]) + 0x28),
               (nuvec_s *)&obj->locator_mtx[1].m[12]);
    if (((Unk504850Msg *)g_unk009ca264[0])->value == 1.0f)
      NuVecSub(&vec,
               (nuvec_s *)((u8 *)(*(Unk504850Giz **)&g_unk009c9fc0[1]) + 0x28),
               (nuvec_s *)&obj->locator_mtx[1].m[12]);
    if (((Unk504850Msg *)g_unk009ca264[0])->value == 2.0f)
      NuVecSub(&vec,
               (nuvec_s *)((u8 *)(*(Unk504850Giz **)&g_unk009c9fc0[2]) + 0x28),
               (nuvec_s *)&obj->locator_mtx[1].m[12]);
    vec.y = g_unk009454f8;
  }
  part.end_radius = part.start_radius;
  part.matrix = &mtx;
  part.start_radius = part.start_radius * 0.75;
  part.gravity = -4.0f;
  part.velocity = &vec;
  part.special = &special;
  part.time_step = FRAMETIME;
  part.padc[0] = (u32)obj;
  part.padc[1] = 0;
  part.flicker = 1;
  part.fade_time = 6.0f;
  part.pad50 = 0;
  part.flags = 0x8800393;
  part.collide = PartCollide_3D;
  AddPart((AddPartParams *)&part);
}

extern i32 blowup_gizmotype_id;
i32 GizmoGetOutput(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 output, i32 a);
GIZMO_s *GizmoFindByData(GIZMOSYS_s *gizmo_sys, i32 type_id, void *data);

extern nuvec_s g_unk009454fc;
extern f32 g_unk00945508;
extern f32 g_unk0094550c;
u32 Techno_GetFlag25(struct TechnoFlagView *t);
i32 Techno_FindOperator(void *target, struct GAMEPAD_s **pad_,
                        GameObject_s **operator_object);

void SeekVec(nuvec_s *result, nuvec_s *current, nuvec_s *target, f32 rate);
f32 NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);
extern "C" void NuVecRotateY(nuvec_s *out, nuvec_s *v, i32 a);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern void NuMtxInvLookAtY(numtx_s *m, nuvec_s *pnt);

// FUNCTION: LEGOBATMAN 0x00505020
void FortBloxVillain_A_Reset(WORLDINFO_s *world) {
  (*(char **)g_unk009c9fd0) =
      (char *)GetNamedGameObject(world->aiSys2bf8, "ai_chopper");
  if ((*(char **)g_unk009c9fd0) != NULL) {
    g_unk009ce96c = g_unk009454fc;
    NuVecRotateY(&g_unk009ce96c, &g_unk009ce96c,
                 ((GameObject_s *)(*(char **)g_unk009c9fd0))->u246);
    NuVecAdd(&g_unk009ce96c, &g_unk009ce96c,
             &((GameObject_s *)(*(char **)g_unk009c9fd0))->v80);
  }
  NuSpecialFind(world->scn140, (nuhspecial_s *)((char *)LevHSpecial),
                "LightCone", 0);
  (*(char **)&g_unk009c9fd0[1]) =
      (char *)GetNamedGameObject(world->aiSys2bf8, "swatvan_1");
}

// FUNCTION: LEGOBATMAN 0x00505100
void FUN_00505100(void) {
  if ((*(char **)&g_unk009c9fd0[1]) != NULL &&
      (*(u32 *)((*(char **)&g_unk009c9fd0[1]) + 0x1fc) & 0x1000) &&
      *(u8 *)((*(char **)&g_unk009c9fd0[1]) + 0x257) == 0) {
    char *node = (char *)AIAntinodeCreateSingleFrame(
        (NUVEC *)((*(char **)&g_unk009c9fd0[1]) + 0x80), 0.35f);
    if (node != NULL) {
      *(f32 *)(node + 0x40) = *(f32 *)(node + 0xc) = 0.35f;
      *(u8 *)(node + 0x4a) = 1;
      *(f32 *)(node + 0x44) = 0.75f;
      *(f32 *)(node + 0x10) = -0.5f;
      *(f32 *)(node + 0x18) = 0.5f;
      *(i32 *)(node + 0x38) = *(u16 *)((*(char **)&g_unk009c9fd0[1]) + 0x246);
      *(u64 *)(node + 0x50) = (u64)1
                              << *(u8 *)((*(char **)&g_unk009c9fd0[1]) + 0x259);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005051d0
void FUN_005051d0(char *self) {
  nuvec_s off;
  nuvec_s tgt;
  nuvec_s pos;
  nuvec_s tmp;
  numtx_s mtx;
  nuvec_s *base;
  if (self != (*(char **)g_unk009c9fd0))
    return;
  f32 best = 4.0f;
  i32 idx = *(i8 *)(*(char **)(*(char **)(self + 0x54) + 0x24) + 0x1f0);
  if (idx != -1 && *(i32 *)(*(char **)(self + 0x50) + idx * 4 + 0x14) != 0) {
    off.x = 0.0f;
    off.y = 0.0f;
    off.z = -2.0f;
    base = (nuvec_s *)(self + idx * 64 + 0xbc8);
    NuVecMtxRotate(&off, &off, (numtx_s *)(self + idx * 64 + 0xb98));
  } else {
    off = g_unk009454fc;
    base = (nuvec_s *)(self + 0x80);
    NuVecRotateY(&off, &off, *(u16 *)(self + 0x246));
  }
  NuVecAdd(&off, &off, base);
  if (Techno_GetFlag25((struct TechnoFlagView *)self) != 0) {
    g_unk009ce96c = off;
    char *op;
    if (Techno_FindOperator(self, 0, (GameObject_s **)&op) != 0 &&
        *(i32 *)(self + 0x1298) != -1) {
      char *q;
      if (*(i32 *)(op + 0x9bc) != 0) {
        q = *(char **)(op + 0x9bc);
        nuvec_s *src = (nuvec_s *)(q + 0x50);
        tgt = *src;
        tgt.y = g_unk00945508 + tgt.y;
        switch (qrand() / 0x4000) {
        case 0:
          tgt.x = g_unk0094550c + tgt.x;
          break;
        case 1:
          tgt.x = tgt.x - g_unk0094550c;
          break;
        case 2:
          tgt.z = g_unk0094550c + tgt.z;
          break;
        case 3:
          tgt.z = tgt.z - g_unk0094550c;
          break;
        }
      } else {
        tgt = *(nuvec_s *)(op + 0x190);
      }
      pos = *(nuvec_s *)(self + 0x80);
      if (*(u8 *)(self + 0x254) != 0) {
        i32 i2 = *(i8 *)(*(char **)(*(char **)(self + 0x54) + 0x24) + 0x21a);
        if (i2 != -1 &&
            *(i32 *)(*(char **)(self + 0x50) + i2 * 4 + 0x14) != 0) {
          pos = *(nuvec_s *)(self + i2 * 64 + 0xbc8);
          tmp.x = 0.0f;
          tmp.y = 0.2f;
          tmp.z = 0.0f;
          NuVecMtxRotate(&tmp, &tmp, (numtx_s *)(self + i2 * 64 + 0xb98));
          NuVecAdd(&pos, &pos, &tmp);
        }
      }
      FUN_004b5f50(WORLD, (struct Zap4e0Obj *)op, &tgt, &pos, 0.0f);
    }
  } else {
    for (char **pp = (char **)Player; (i32)pp < (i32)(((char **)Player) + 2);
         pp++) {
      char *p = *pp;
      if (p != 0) {
        u32 fl = *(u32 *)(p + 0x1fc);
        if ((fl & 0x80) && (fl & 0x1000) && *(f32 *)(p + 0x60) < 2.0f) {
          f32 d = NuVecXZDistSqr((nuvec_s *)(self + 0x80),
                                 (nuvec_s *)(p + 0x80), 0);
          if (d < best) {
            best = d;
            off = *(nuvec_s *)(*pp + 0x80);
            *(u32 *)(*(char **)(self + 0x112c) + 8) |= g_unk0095f72c;
            *(nuvec_s *)(self + 0x1108) = g_unk009ce96c;
            *(u32 *)(self + 0x130c) |= 0x1000;
          }
        }
      }
    }
    SeekVec(&g_unk009ce96c, &g_unk009ce96c, &off, 5.0f);
  }
  *(nuvec_s **)(self + 0x12c4) = &g_unk009ce96c;
  if (NuSpecialExistsFn((nuhspecial_s *)((char *)LevHSpecial))) {
    NuMtxSetTranslation(&mtx, base);
    NuMtxInvLookAtY(&mtx, &g_unk009ce96c);
    NuSpecialSetDrawMtx((nuhspecial_s *)((char *)LevHSpecial), &mtx);
  }
}

// FUNCTION: LEGOBATMAN 0x005056d0
void FUN_005056d0(void) {
  for (i32 i = 0; i < HIGHGAMEOBJECT; i++) {
    if (Obj[i].character_id == (i16)(u16)id_POISONBATTRAP &&
        Obj[i].b9db == 0x17) {
      Obj[i].flags1418 |= 8;
      Obj[i].b9db = -1;
      return;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00505750
void BotanicVillain_B_Update(WORLDINFO_s *world) {
  GIZMOBLOWUP_s *blowup = GizmoBlowUp_FindByName(world, "botanicBarrier1");
  if (blowup != NULL &&
      GizmoGetOutput(
          world->gizmoSys2b0c,
          GizmoFindByData(world->gizmoSys2b0c, blowup_gizmotype_id, blowup), 0,
          0) == 0) {
    for (char **pp = (char **)Player; (i32)pp < (i32)(((char **)Player) + 8);
         pp++) {
      char *p = *pp;
      if (p != NULL && *(u16 *)(p + 0x15b0) == (u16)id_POISONBATTRAP &&
          *(u8 *)(p + 0x257) == 0 && (*(u32 *)(p + 0x1fc) & 0x1000) &&
          (*(u32 *)(*(char **)(p + 0x112c) + 4) & g_unk0095f72c)) {
        f32 dist;
        nuvec_s dir;
        nuvec_s d;
        dist = NuVecDist((nuvec_s *)((char *)blowup + 0x58),
                         (nuvec_s *)(p + 0x80), &d);
        dir.x = NuSinApprox(*(u16 *)(*pp + 0x5a));
        dir.z = NuCosApprox(*(u16 *)(*pp + 0x5a));
        dir.y = 0.0f;
        if (dist < *(f32 *)((char *)blowup + 0xb4) &&
            NuVecDot(&dir, &d) > 0.0f) {
          GizmoBlowupBlowup(blowup, 3, 0, 0, 0, 0);
          break;
        }
      }
    }
  }
  GIZMOBLOWUP_s **bp = g_unk009ca23c;
  do {
    if (*bp != NULL && GizmoGetOutput(world->gizmoSys2b0c,
                                      GizmoFindByData(world->gizmoSys2b0c,
                                                      blowup_gizmotype_id, *bp),
                                      0, 0) == 0) {
      for (char **pp = (char **)Player; (i32)pp < (i32)(((char **)Player) + 8);
           pp++) {
        char *p = *pp;
        if (p != NULL && *(u16 *)(p + 0x15b0) == (u16)id_POISONBATTRAP &&
            *(u8 *)(p + 0x257) == 0 && (*(u32 *)(p + 0x1fc) & 0x1000) &&
            (*(u32 *)(*(char **)(p + 0x112c) + 4) & g_unk0095f72c)) {
          f32 dist;
          nuvec_s dir;
          nuvec_s d;
          dist = NuVecDist((nuvec_s *)((char *)*bp + 0x58),
                           (nuvec_s *)(p + 0x80), &d);
          dir.x = NuSinApprox(*(u16 *)(*pp + 0x5a));
          dir.z = NuCosApprox(*(u16 *)(*pp + 0x5a));
          dir.y = 0.0f;
          if (dist - *(f32 *)(*pp + 0x1530) < *(f32 *)((char *)*bp + 0xb4) &&
              NuVecDot(&dir, &d) > 0.0f) {
            GizmoBlowupBlowup(*bp, 3, 0, 0, 0, 0);
            break;
          }
        }
      }
    }
    bp++;
  } while ((i32)bp <= (i32)&g_unk009ca23c[8]);
}

struct CABLE_s;
// GLOBAL: LEGOBATMAN 0x00936444
extern u16 id_BATBIKE;
// GLOBAL: LEGOBATMAN 0x0095f730
extern u32 g_unk0095f730;
struct ClimbType_s;
// GLOBAL: LEGOBATMAN 0x009623b8
extern struct TERRSURFACE_s SurfaceTypes[32];
// GLOBAL: LEGOBATMAN 0x0085e144
extern const f32 g_unk0085e144[4];
// GLOBAL: LEGOBATMAN 0x0085e154
extern const f32 g_unk0085e154[4] = {0.0f, 50.0f, 50.0f, 0.0f};
// GLOBAL: LEGOBATMAN 0x00851344
extern const f32 g_unk00851344;
void FUN_00416380(CABLE_s *c);
i32 DeactivatePlayer(GameObject_s *obj, f32 time, GameObject_s *by);

void FUN_004cc1e0(GameObject_s *obj, i32 flags, f32 f);
i32 FUN_004fb660(GameObject_s *object, i32 alt);
struct nuinstanim_s;
nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
void SeekVec(nuvec_s *result, nuvec_s *current, nuvec_s *target, f32 speed);
i32 FUN_0073c990(f64 v);

// FUNCTION: LEGOBATMAN 0x00505aa0
void BotanicVillain_B_Reset(WORLDINFO_s *wi) {
  g_unk009ca23c[0] = GizmoBlowUp_FindByName(wi, "tree21");
  g_unk009ca23c[1] = GizmoBlowUp_FindByName(wi, "tree22");
  g_unk009ca23c[2] = GizmoBlowUp_FindByName(wi, "tree24");
  g_unk009ca23c[3] = GizmoBlowUp_FindByName(wi, "tree25");
  g_unk009ca23c[4] = GizmoBlowUp_FindByName(wi, "tree26");
  g_unk009ca23c[5] = GizmoBlowUp_FindByName(wi, "tree27");
  g_unk009ca23c[6] = GizmoBlowUp_FindByName(wi, "tree28");
  g_unk009ca23c[7] = GizmoBlowUp_FindByName(wi, "tree29");
  g_unk009ca23c[8] = GizmoBlowUp_FindByName(wi, "tree210");
}

struct CABLE_s {
  GameObject_s *source; // 0x00
  GameObject_s *target; // 0x04
  u8 pad8[0x14 - 0x8];
  nuvec_s points[2]; // 0x14
  u8 pad2c[0x1f7 - 0x2c];
  u8 point_count; // 0x1f7
};

// FUNCTION: LEGOBATMAN 0x00505b70
static void FUN_00505b70() {
  nuvec_s pos;
  numtx_s m;
  i32 i;
  i32 j;
  GameObject_s *obj;
  if (NuSpecialExistsFn(&g_unk009ce908)) {
    pos = *NuSpecialGetDrawPos(&g_unk009ce908);
  }
  for (i = 0, obj = Obj; i < HIGHGAMEOBJECT; i++, obj++) {
    if (obj != NULL && (obj->flags1fc & 1) && (obj->flags1fc & 0x1000) &&
        obj->b257 == 0) {
      if ((u16)obj->character_id == (u16)id_RGOON_VAN ||
          ((u16)obj->character_id == (u16)id_TWO_FACE_TRUCK &&
           (u8)obj->b24c == 0xff)) {
        for (j = 0; j < g_unk009ce9ec; j++) {
          if (g_unk009ce870[j].obj == obj) {
            if (g_unk009ce870[j].obj->flags1414 & 0x1000) {
              g_unk009ce870[j].obj->s9d0 = 0x42;
            }
            if (g_unk009ce870[j].obj->current_hp <= 0 &&
                g_unk009ce870[j].obj->b9db != 0x17 &&
                g_unk009ce870[j].obj->b9db != 0x34) {
              DeactivatePlayer(g_unk009ce870[j].obj, 1000000000.0f, obj);
            }
            if (g_unk009ce870[j].obj->current_hp <= 0 &&
                NuSpecialExistsFn(&g_unk009ce914) &&
                NuSpecialExistsFn(&g_unk009ce908) && g_unk009ce8f0 < 2 &&
                !NuSpecialGetVisibilityFn(&g_unk009ce914)) {
              NuSpecialSetVisibility(&g_unk009ce914, 1);
              *(f32 *)((char *)NuSpecialGetInstAnim(&g_unk009ce914) + 0x4c) =
                  *(f32 *)((char *)NuSpecialGetInstAnim(&g_unk009ce908) + 0x4c);
            }
            j = -1;
            break;
          }
        }
        if (j >= 0) {
          g_unk009ce870[g_unk009ce9ec].obj = obj;
          obj->flags1418 |= 0x200;
          g_unk009ce9ec++;
        }
      }
      CABLE_s *cable = obj->cable157c;
      if (cable != NULL && cable->target != NULL &&
          (u16)cable->target->character_id == (u16)id_TWO_FACE_TRUCK &&
          cable->target->b9db != 0x17) {
        FUN_00416380(cable);
      }
      if (obj->cable157c != NULL && obj->f1254 > 0.5f) {
        for (j = 0; j < g_unk009ce9ec; j++) {
          cable = obj->cable157c;
          if (cable != NULL && cable->target == g_unk009ce870[j].obj) {
            if ((u16)obj->character_id == id_BATBIKE && obj->b24d != 0 &&
                (obj->surface < 0 || obj->surface >= 0x20 ||
                 !(((u32 *)ClimbTypes)[obj->surface * 7] & 0x200))) {
              *(GameObject_s **)((char *)cable->target->p4 + 0xe4) = obj;
            } else {
              *(GameObject_s **)((char *)cable->target->p4 + 0xe4) = NULL;
            }
            g_unk009ce858 = obj;
            StreetsChase_VanParticles((char *)g_unk009ce870[j].obj, 4);
            StreetsChase_VanParticles((char *)g_unk009ce870[j].obj, 5);
            StreetsChase_VanParticles((char *)g_unk009ce870[j].obj, 6);
          }
        }
      }
    }
  }
  if (g_unk009ce7a0 == NULL) {
    return;
  }
  g_unk009ce8d4.x = 0.0f;
  g_unk009ce8d4.y = 0.0f;
  g_unk009ce8d4.z = 0.0f;
  if (g_unk009ce8f0 == 0) {
    if (g_unk009ce990 == 0) {
      *(u16 *)&g_unk009ce7a0->facing_angle = 0;
    } else if (g_unk009ce990 == 2) {
      *(u16 *)&g_unk009ce7a0->facing_angle = 0x4000;
    } else if (g_unk009ce990 == 3) {
      *(u16 *)&g_unk009ce7a0->facing_angle = 0x8000;
    }
    if (g_unk009ce8ec < 0) {
      for (j = 0; j < g_unk009ce9ec; j++) {
        if (g_unk009ce870[j].obj != NULL &&
            g_unk009ce870[j].obj->b9db == 0x17) {
          f32 dx = g_unk009ce870[j].obj->v80.x - g_unk009ce978.x;
          f32 dz = g_unk009ce870[j].obj->v80.z - g_unk009ce978.z;
          f32 range =
              g_unk009ce870[j].obj->radius * g_unk009ce870[j].obj->radius +
              1.4f * 1.4f;
          if (dx * dx + dz * dz < range) {
            g_unk009ce904 = 0.0f;
            if (g_unk009ce858 != NULL) {
              CABLE_s *cable = g_unk009ce858->cable157c;
              if (cable != NULL) {
                FUN_00416380(cable);
              }
            }
            if ((u16)g_unk009ce870[j].obj->character_id == (u16)id_RGOON_VAN &&
                !(g_unk009ce870[j].obj->flags1414 & 0x1000)) {
              FUN_004cc1e0(g_unk009ce7a0, g_unk0095f730, 0.5f);
              g_unk009ce8f0++;
              g_unk009ce8ec = j;
            } else if ((u16)g_unk009ce870[j].obj->character_id ==
                           (u16)id_TWO_FACE_TRUCK &&
                       g_unk009ce870[j].obj->b9db == 0x17) {
              g_unk009ce7a0->p112c->buttons8 |= g_unk0095f730;
              g_unk009ce870[j].obj->velocity.z = 0.0f;
              g_unk009ce870[j].obj->velocity.x = 0.0f;
              g_unk009ce870[j].obj->velocity.y = 0.0f;
              *(GameObject_s **)((char *)g_unk009ce7a0->p4 + 0xe4) =
                  g_unk009ce870[j].obj;
              FUN_004fb660(g_unk009ce7a0, 0);
            }
            if (g_unk009ce870[j].obj->flags1414 & 0x1000) {
              obj->s9d0 = 0x43;
            }
            g_unk009ce984->value = 1.0f;
          }
        }
      }
    }
  }
  switch (g_unk009ce8f0) {
  case 1:
    g_unk009ce904 += FRAMETIME;
    g_unk009ce8d4.y = g_unk009ce904 / 2.5 * -4.0;
    if (g_unk009ce904 >= 2.5f) {
      g_unk009ce904 = 0.0f;
      g_unk009ce8d4.y = -4.0f;
      if (g_unk009ce8ec >= 0) {
        g_unk009ce870[g_unk009ce8ec].obj->flags140c |= 0x400000;
        g_unk009ce870[g_unk009ce8ec].obj->flags1410 |= 8;
        NuMtxGetTranslation(&g_unk009ce9a0, &g_unk009ce8e0);
        NuVecAdd(&g_unk009ce8e0, &g_unk009ce8e0, &g_unk009ce8d4);
        NuVecSub(&g_unk009ce8e0, &g_unk009ce870[g_unk009ce8ec].obj->v80,
                 &g_unk009ce8e0);
        g_unk009ce8e0.y -= -3.7f;
      }
      CABLE_s *cable = g_unk009ce7a0->cable157c;
      if (cable != NULL && cable->target != NULL &&
          (cable->target->flags1414 & 0x1000)) {
        g_unk009ce8f0++;
      }
    }
    break;
  case 2:
    g_unk009ce904 += FRAMETIME;
    g_unk009ce8d4.y = -4.0 - g_unk009ce904 / 2.5 * -4.0;
    if (g_unk009ce904 >= 2.5f) {
      g_unk009ce904 = 0.0f;
      g_unk009ce8d4.y = 0.0f;
      if (NuSpecialExistsFn(&g_unk009ce914)) {
        NuSpecialSetVisibility(&g_unk009ce914, 0);
      }
      g_unk009ce8f0++;
    }
    break;
  case 3:
    g_unk009ce904 += FRAMETIME;
    g_unk009ce8d4.x = g_unk0085e144[g_unk009ce990] * (g_unk009ce904 / 5.0);
    g_unk009ce8d4.z = g_unk0085e154[g_unk009ce990] * (g_unk009ce904 / 5.0);
    if (g_unk009ce904 < 1.0f) {
      if (g_unk009ce990 == 0) {
        *(u16 *)&g_unk009ce7a0->facing_angle = (u16)(g_unk009ce904 * 16384.0);
      } else {
        *(u16 *)&g_unk009ce7a0->facing_angle =
            (u16)((1.0f - g_unk009ce904) * 16384.0);
      }
    } else {
      if (g_unk009ce990 == 0) {
        *(u16 *)&g_unk009ce7a0->facing_angle = 0x4000;
      } else {
        *(u16 *)&g_unk009ce7a0->facing_angle = 0;
      }
    }
    if (g_unk009ce904 >= 5.0f) {
      g_unk009ce8f0++;
      g_unk009ce904 = 0.0f;
      g_unk009ce8d4.x = g_unk0085e144[g_unk009ce990];
      g_unk009ce8d4.z = g_unk0085e154[g_unk009ce990];
      if (g_unk009ce8ec >= 0) {
        *(u16 *)&g_unk009ce7a0->facing_angle = 0xc000;
        FUN_00416380(g_unk009ce7a0->cable157c);
        KillGameObject(g_unk009ce870[g_unk009ce8ec].obj, 2, 0);
        g_unk009ce870[g_unk009ce8ec].flag = 1;
        g_unk009ce8ec = -1;
        g_unk009ce8f4++;
        if (g_unk009ce8f4 == g_unk009ce9ec) {
          NuSpecialSetVisibility(&g_unk009ce9e0, 0);
          if (g_unk009ce8c0 != NULL) {
            g_unk009ce8c0->value = 1.0f;
          }
        }
      }
    }
    break;
  case 4:
    *(u16 *)&g_unk009ce7a0->facing_angle = g_unk009ce990 != 0 ? 0x8000 : 0xc000;
    g_unk009ce904 += FRAMETIME;
    g_unk009ce8d4.x = g_unk0085e144[g_unk009ce990] -
                      g_unk0085e144[g_unk009ce990] * (g_unk009ce904 / 5.0);
    g_unk009ce8d4.z = g_unk0085e154[g_unk009ce990] -
                      g_unk0085e154[g_unk009ce990] * (g_unk009ce904 / 5.0);
    if (g_unk009ce904 >= 5.0f) {
      g_unk009ce904 = 0.0f;
      g_unk009ce8f0 = 0;
      g_unk009ce8d4.x = 0.0f;
      g_unk009ce8d4.z = 0.0f;
    }
    break;
  }
  m = g_unk009ce9a0;
  NuMtxTranslate((numtx_s *)&m, &g_unk009ce8d4);
  NuSpecialSetDrawMtx(&g_unk009ce908, &m);
  ((f32 *)&m)[12] = pos.x;
  ((f32 *)&m)[13] = pos.y - 0.2f;
  ((f32 *)&m)[14] = pos.z;
  NuMtxGetTranslation(&m, &g_unk009ce7a0->v80);
  g_unk009ce7a0->position = g_unk009ce7a0->v80;
  *(nuvec_s *)((char *)g_unk009ce7a0 + 0x3dc) = g_unk009ce7a0->v80;
  if (g_unk009ce7a0->cable157c != NULL &&
      g_unk009ce7a0->cable157c->point_count != 0) {
    g_unk009ce7a0->cable157c->points[1] = g_unk009ce7a0->v80;
  }
  if (g_unk009ce8f0 != 3 || g_unk009ce904 > 1.0f) {
    g_unk009ce7a0->saved_position = g_unk009ce7a0->v80;
  }
  m = g_unk009ce920;
  ((f32 *)&m)[12] = g_unk009ce9a0.m30;
  ((f32 *)&m)[13] = g_unk009ce9a0.m31 - 3.7f;
  ((f32 *)&m)[14] = g_unk009ce9a0.m32;
  NuMtxTranslate((numtx_s *)&m, &g_unk009ce8d4);
  NuSpecialSetDrawMtx(&g_unk009ce8f8, &m);
  if (g_unk009ce8ec >= 0) {
    if (g_unk009ce8f0 >= 2) {
      NuMtxTranslate((numtx_s *)&m, &g_unk009ce8e0);
      pos.x = ((f32 *)&m)[12];
      pos.y = 0.5f;
      pos.z = ((f32 *)&m)[14];
      SeekVec(&g_unk009ce870[g_unk009ce8ec].obj->position,
              &g_unk009ce870[g_unk009ce8ec].obj->position, &pos, 1.0f);
      g_unk009ce870[g_unk009ce8ec].obj->velocity.z = 0.0f;
      g_unk009ce870[g_unk009ce8ec].obj->velocity.x = 0.0f;
      g_unk009ce870[g_unk009ce8ec].obj->flags1414 &= 0xffdfffff;
      g_unk009ce870[g_unk009ce8ec].obj->flags1418 |= 0x10000;
      g_unk009ce8d0 += FRAMETIME;
      f32 angle = g_unk009ce8d0 * 1.884955644607544;
      g_unk009ce870[g_unk009ce8ec].obj->position.x +=
          NuSinApprox((i32)(angle * 10430.3779296875)) * 0.05f;
      angle = g_unk009ce8d0 * 1.884955644607544;
      g_unk009ce870[g_unk009ce8ec].obj->position.z -=
          NuSinApprox(0x4000 - (i32)(angle * -10430.3779296875)) * 0.05f;
      g_unk009ce870[g_unk009ce8ec].obj->v80 =
          g_unk009ce870[g_unk009ce8ec].obj->position;
      g_unk009ce7a0->cable157c->points[0] =
          g_unk009ce870[g_unk009ce8ec].obj->v80;
      *(nuvec_s *)((char *)g_unk009ce870[g_unk009ce8ec].obj + 0x3dc) =
          g_unk009ce7a0->cable157c->points[0];
      g_unk009ce870[g_unk009ce8ec].obj->saved_position =
          *(nuvec_s *)((char *)g_unk009ce870[g_unk009ce8ec].obj + 0x3dc);
    } else if ((u16)g_unk009ce870[g_unk009ce8ec].obj->character_id ==
               (u16)id_RGOON_VAN) {
      g_unk009ce870[g_unk009ce8ec].obj->velocity.z = 0.0f;
      g_unk009ce870[g_unk009ce8ec].obj->velocity.x = 0.0f;
      g_unk009ce870[g_unk009ce8ec].obj->velocity.y = 0.0f;
    }
  }
}

extern GameObject_s *player;
extern GameObject_s *player2;

// FUNCTION: LEGOBATMAN 0x00506ae0
void Unk_00506ae0(void) { FUN_00505b70(); }

// FUNCTION: LEGOBATMAN 0x00506af0
void FUN_00506af0(void) {
  UNK_PADCHECK(g_fa0[0], g_unk009ca264[0], id_HARLEY4X4);
  UNK_PADCHECK(g_fa0[1], (*(Unk00503f10View **)&g_unk009ca264[1]),
               id_JOKERTRUCK);
  FUN_00505b70();
}

struct Unk00506c50Anim {
  u8 pad0[0x4c];
  f32 f4c;
};

// FUNCTION: LEGOBATMAN 0x00506c50
void FUN_00506c50(void) {
  Unk00504390Out *out = (Unk00504390Out *)g_unk009ce988;
  if (out != NULL && g_unk009ce98c != NULL) {
    g_unk009ce864 = *(nuvec_s *)((u8 *)g_unk009ce98c + 0xc08);
    if (g_unk009ce864.z != 0.0f && g_unk009ce864.x != 0.0f) {
      out->pos = g_unk009ce864;
    }
  }
  if (g_unk009ce98c != NULL) {
    if (*((u8 *)g_unk009ce98c + 0x257) == 0) {
      if (g_unk009ca264[0] != NULL &&
          ((Unk504850Msg *)g_unk009ca264[0])->value <= 0.0f &&
          g_unk009ce98c->b9db != 0x17) {
        DeactivatePlayer(g_unk009ce98c, 15.0f, 0);
        if (NuSpecialExistsFn(&g_unk009ce914) &&
            NuSpecialExistsFn(&g_unk009ce908) &&
            !NuSpecialGetVisibilityFn(&g_unk009ce914)) {
          NuSpecialSetVisibility(&g_unk009ce914, 1);
          ((Unk00506c50Anim *)NuSpecialGetInstAnim(&g_unk009ce914))->f4c =
              ((Unk00506c50Anim *)NuSpecialGetInstAnim(&g_unk009ce908))->f4c;
        }
      }
      if (g_unk009ce98c->b9db == 0x17) {
        ((Unk504850Msg *)g_unk009ca264[0])->value = 15.0f;
        StreetsChase_VanParticles((char *)g_unk009ce98c, 0);
        StreetsChase_VanParticles((char *)g_unk009ce98c, 4);
        StreetsChase_VanParticles((char *)g_unk009ce98c, 5);
      } else if (NuSpecialGetVisibilityFn(&g_unk009ce914)) {
        NuSpecialSetVisibility(&g_unk009ce914, 0);
      }
    }
  } else {
    g_unk009ce98c = FindGameObject(id_TWO_FACE_TRUCK, 1, 0, 0, 0);
  }
  FUN_00505b70();
}
