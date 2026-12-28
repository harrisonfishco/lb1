
struct AIPATH_s;
// batman/, per-level files unknown: small level Init/Reset functions.

#include "../gameapi/anim_unk.h"
#include "../gameapi/area_unk.h"
#include "../gameapi/cheats_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/gizmoblowup_unk.h"
#include "../gameapi/gizobstacle_unk.h"
#include "../gameapi/menuinfo_unk.h"
#include "../gameapi/splinepos_unk.h"
#include "../gameapi/streamstate_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nu3d/nudynamiclight_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

struct GIZBUILDIT_s;

struct GameObject_s;
struct GIZMOBLOWUP_s;
struct TRENCHRUN_s { // size 0x20
  GameObject_s *objects[3];
  GameObject_s *copter;   // 0x0c
  GIZMOBLOWUP_s *safe;    // 0x10
  nuhspecial_s heli_bomb; // 0x14
};

// GLOBAL: LEGOBATMAN 0x009ceacc
extern TRENCHRUN_s trenchrun;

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
static i32 g_unk009ce9ec;
extern i32 g_unk009cea00;
// GLOBAL: LEGOBATMAN 0x00945a08
#ifdef LB1_GOG // GOG's steps a frame, not by dt
extern const f32 g_unk00945a08 = 5.0f;
#else
extern const f32 g_unk00945a08 = 500.0f;
#endif
// GLOBAL: LEGOBATMAN 0x00945a0c
#ifdef LB1_GOG // GOG's steps a frame, not by dt
extern const f32 g_unk00945a0c = 10.0f;
#else
extern const f32 g_unk00945a0c = 1000.0f;
#endif
extern i16 id_RGOON_VAN;
void FUN_004e07b0(i16 *ids, nuvec_s *flags_, f32 *alphas, i32 count,
                  void *normal, void *special);

extern GIZAIMESSAGESYS_s *gizaimessagesys;
extern nuhspecial_s g_unk009ce908;
extern nuhspecial_s g_unk009ce8f8;
extern nuhspecial_s g_unk009ce9e0;
extern nuhspecial_s g_unk009ce914;
extern numtx_s g_unk009ce9a0;
extern numtx_s g_unk009ce920;
extern nuvec_s g_unk009ce978;
extern GIZAIMESSAGE_s *g_unk009ce8c0;
extern GIZAIMESSAGE_s *g_unk009ce984;
extern f32 g_unk009ce904;
static nuvec_s g_unk009ce8d4;
extern i32 g_unk009ce8f0;
static i32 g_unk009ce8f4;
static i32 g_unk009ce8ec;
// GLOBAL: LEGOBATMAN 0x009ce870
extern Unk505b70Entry g_unk009ce870[10];
static GameObject_s *g_unk009ce7a0;
// GLOBAL: LEGOBATMAN 0x009ce990
static i32 g_unk009ce990;
extern void *g_unk009ce988;
// GLOBAL: LEGOBATMAN 0x009ce98c
static GameObject_s *g_unk009ce98c;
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

struct EvilArcticCState {
  void *f00;                  // 0x00
  f32 f04;                    // 0x04
  f32 f08;                    // 0x08
  SPLINEPOS_s f0c;            // 0x0c
  nuhspecial_s f2c;           // 0x2c
  nuhspecial_s f38;           // 0x38
  f32 f44;                    // 0x44
  f32 f48;                    // 0x48
  struct View50b7f0Cam *f4c;  // 0x4c
  f32 f50;                    // 0x50
  nuhspecial_s f54;           // 0x54
  void **f60;                 // 0x60
  u8 *f64;                    // 0x64
  struct Unk0050b6a0Obj *f68; // 0x68
  struct Unk0050b6a0Obj *f6c; // 0x6c
  char *f70;                  // 0x70
  char *f74;                  // 0x74
};
// GLOBAL: LEGOBATMAN 0x009cec00
extern EvilArcticCState g_unk009cec00;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00500e50
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x00500e80
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00500ea0
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x005010a0
static void NuVec4Copy(f32 *dst, f32 *src);

// GLOBAL: LEGOBATMAN 0x009ca23c
extern GIZMOBLOWUP_s *g_unk009ca23c[9];
// GLOBAL: LEGOBATMAN 0x009ca264
extern GIZAIMESSAGE_s *g_unk009ca264[8];
// GLOBAL: LEGOBATMAN 0x00ad210c
extern GIZAIMESSAGESYS_s *gizaimessagesys;
// GLOBAL: LEGOBATMAN 0x009ce9f0
static AILOCATOR_s *g_unk009ce9f0;
// GLOBAL: LEGOBATMAN 0x009ce9f4
static AILOCATOR_s *g_unk009ce9f4;
// GLOBAL: LEGOBATMAN 0x009ce9f8
static AILOCATOR_s *g_unk009ce9f8;
// GLOBAL: LEGOBATMAN 0x009ce9fc
static AILOCATOR_s *g_unk009ce9fc;
// GLOBAL: LEGOBATMAN 0x009ce960
extern nuhspecial_s g_unk009ce960;
// GLOBAL: LEGOBATMAN 0x009ce994
extern nuhspecial_s g_unk009ce994;
// GLOBAL: LEGOBATMAN 0x009ce7a4
extern nuhspecial_s g_unk009ce7a4;
// GLOBAL: LEGOBATMAN 0x009ce8c4
extern nuhspecial_s g_unk009ce8c4;
// GLOBAL: LEGOBATMAN 0x009ca180
extern GIZMO_s *g_unk009ca180[12];
// GLOBAL: LEGOBATMAN 0x0095fb5c
extern i32 techno_gizmotype_id;

extern u32 g_unk00aca1f8;

// GLOBAL: LEGOBATMAN 0x009ce74c
extern u8 g_unk009ce74c;
// GLOBAL: LEGOBATMAN 0x009ce74d
extern u8 g_unk009ce74d;
// GLOBAL: LEGOBATMAN 0x009ce74e
extern u8 g_unk009ce74e;
// GLOBAL: LEGOBATMAN 0x009ce74f
extern u8 g_unk009ce74f;
// GLOBAL: LEGOBATMAN 0x009ce780
extern u8 g_unk009ce780;
// GLOBAL: LEGOBATMAN 0x009ce760
extern i32 g_aabGhostCount;
struct Unk005014a0Obj;
// GLOBAL: LEGOBATMAN 0x009ce764
extern Unk005014a0Obj *g_aabGhosts[7];

GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);

// FUNCTION: LEGOBATMAN 0x005013a0
void ArkhamAsylum_B_Reset(WORLDINFO_s *world) {
  char name[12];
  Unk_WorldInfo5220Entry *item = world->p5220->list;
  g_unk009ce74f = 0;
  g_unk009ce74c = 0;
  g_unk009ce74e = 0;
  g_unk009ce74d = 0;
  g_unk009ce780 = 0;
  for (i32 i = 0; item != NULL && i < world->p5220->count; i++, item++) {
    if (!item->collected) {
      switch (item->b17) {
      case 1:
      case 2:
      case 3:
        item->b24 = 0;
      }
    }
  }
  g_aabGhostCount = 0;
  for (i32 i = 0; i < 7; i++) {
    NuSPrintf(name, "GHOST%d", i + 1);
    ((void **)g_aabGhosts)[i] = GetNamedGameObject(world->aiSys2bf8, name);
    if (((void **)g_aabGhosts)[i] == NULL)
      break;
    g_aabGhostCount++;
  }
}
// FUNCTION: LEGOBATMAN 0x005025a0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00502660
static f32 NuCosApprox(i32 angle);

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
#define UNK504850_SHOW(G)                                                      \
  \ if (((Unk504850Msg *)(*(Unk00503f10View **)&g_unk009ca264[1]))             \
            ->value < \ 2.0f);

struct Unk004fdce0Bolt {
  u8 pad0[0x100];
  i16 platform; // 0x100
};

extern Unk004fdce0Bolt *g_unk009ce7b0;
extern nuvec_s *g_unk009ce7ec;
extern f32 g_unk009ce814[16];
struct nuvec_s;
// GLOBAL: LEGOBATMAN 0x009ca128
extern GIZOBSTACLE_s *g_fa0[8];
i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type,
                      i32 damage, GameObject_s *object, i32 hit_context);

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
// GLOBAL: LEGOBATMAN 0x009cec88
Unk509160State g_unk009cec88;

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
// GLOBAL: LEGOBATMAN 0x009ce7ec
extern nuvec_s *g_unk009ce7ec;
// GLOBAL: LEGOBATMAN 0x009ce814
extern f32 g_unk009ce814[];
// GLOBAL: LEGOBATMAN 0x00961c50
extern i32 g_unk00961c50;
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
// GLOBAL: LEGOBATMAN 0x009ce7b0
extern Unk004fdce0Bolt *g_unk009ce7b0;
// GLOBAL: LEGOBATMAN 0x009ce7b4
extern Unk004fdce0Bolt *g_unk009ce7b4;
// GLOBAL: LEGOBATMAN 0x009ce7ec
extern nuvec_s *g_unk009ce7ec;
// GLOBAL: LEGOBATMAN 0x009ce814
extern f32 g_unk009ce814[16];
// GLOBAL: LEGOBATMAN 0x009cea80
extern ZooDState g_unk009cea80;
// GLOBAL: LEGOBATMAN 0x009ce7b0
Unk004fdce0Bolt *g_unk009ce7b0 = 0;
// GLOBAL: LEGOBATMAN 0x009ce7b4
Unk004fdce0Bolt *g_unk009ce7b4 = 0;
// GLOBAL: LEGOBATMAN 0x009ce7ec
nuvec_s *g_unk009ce7ec = 0;
// GLOBAL: LEGOBATMAN 0x009ce814
f32 g_unk009ce814[16] = {0};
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

struct GameObject_s;
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);
i32 NuSpecialGetInstanceix(nuhspecial_s *handle);
extern "C" i32 FindPlatInst(i32 instance);
// GLOBAL: LEGOBATMAN 0x009c9fd0
extern GameObject_s *g_unk009c9fd0[8];
struct Unk0050db90Obj;
extern GIZMOBLOWUP_s *g_unk009ca23c[9];
// GLOBAL: LEGOBATMAN 0x009ce7b8
extern nuhspecial_s g_unk009ce7b8;
// GLOBAL: LEGOBATMAN 0x009ce7c4
extern nuhspecial_s g_unk009ce7c4;
// GLOBAL: LEGOBATMAN 0x009ce7d0
extern i32 g_unk009ce7d0;
// GLOBAL: LEGOBATMAN 0x009ce7d4
extern i32 g_unk009ce7d4;
// GLOBAL: LEGOBATMAN 0x009ce7d8
extern i32 g_unk009ce7d8;
// GLOBAL: LEGOBATMAN 0x009ce7dc
extern i32 g_unk009ce7dc;

struct BoltSlotFind;
BoltSlotFind *Bolt_Find(i32 type, nuvec_s *pos, void *owner);
void FindAnglesXY(nuvec_s *direction, u16 *x_rotation, u16 *y_rotation);
float SeekLinearF(float current, float target, float step);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecScale(nuvec_s *out, nuvec_s *v, float s);
void FUN_004b5f50(WORLDINFO_s *world, struct Zap4e0Obj *obj_, nuvec_s *a,
                  nuvec_s *b, f32 prob);
void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, f32 *radius);
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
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
// GLOBAL: LEGOBATMAN 0x009ce7f0
extern nuvec_s g_unk009ce7f0;
// GLOBAL: LEGOBATMAN 0x009ce808
extern nuvec_s g_unk009ce808;
// GLOBAL: LEGOBATMAN 0x009ce854
extern f32 g_unk009ce854;
// GLOBAL: LEGOBATMAN 0x00aa0560
extern u16 temp_xrot;
// GLOBAL: LEGOBATMAN 0x00ab0568
extern u16 temp_yrot;

// Stand-in for 0x00502690 (lives in unk_005026c0.cpp): gives
// FortBloxHero_C_Update its register convention.
static __declspec(noinline) void FUN_00502690(numtx_s *m, i32 x, i32 y) {
  i32 a[3];
  a[0] = x;
  a[1] = y;
  FUN_006921e0(m, a);
}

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
extern GameObject_s *Player[8];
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
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);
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
struct Unk00503f10View;
void GizBuildit_SetVisibility(GIZBUILDIT_s *buildit, i32 visible);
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
struct GameObject_s;
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);
// GLOBAL: LEGOBATMAN 0x009456d4
extern f32 g_unk009456d4;

struct GameObject_s;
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

// GLOBAL: LEGOBATMAN 0x009cec7c
static u8 g_unk009cec7c;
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

static inline void Unk0050a8c0Jump(Unk0050a8c0Obj *obj, f32 position) {
  GameAnimSet_JumpToAnimPos(obj->anim, position);
  obj->ratio = GameAnimSet_GetCompletionRatio(obj->anim);
}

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
// GLOBAL: LEGOBATMAN 0x00945620
static f32 g_unk00945620 = 16.0f;
// GLOBAL: LEGOBATMAN 0x00945624
extern f32 g_unk00945624;
// GLOBAL: LEGOBATMAN 0x00945628
static f32 g_unk00945628 = 0.8f;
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

static __forceinline void
Unk0050b6a0Aim(Unk0050b6a0Obj **light, const Unk0050b6a0V3 &colour, f32 sine) {
  (*light)->c48 = colour;
  Unk0050b6a0Obj *o = *light;
  o->f38 = (f32)Unk0050b6a0Angle(sine) * 0.0054931640625;
  o->f40 = 1.0f;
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
static f32 g_unk00945728 = 3.5f, g_unk0094572c = 7.0f, g_unk00945730 = 0.98f;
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

nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
i32 NuSpecialGetVisibilityFn(nuhspecial_s *sp);
// GLOBAL: LEGOBATMAN 0x0093653c
extern i16 id_BULLDOZER;
// GLOBAL: LEGOBATMAN 0x009cec78
extern Unk0050b6a0Obj *g_unk009cec78;
// GLOBAL: LEGOBATMAN 0x009ceaec
extern Unk0050b6a0Obj *g_unk009ceaec;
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

extern GIZAIMESSAGE_s *g_unk009ca264[8];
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
extern GameObject_s *player;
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
// GLOBAL: LEGOBATMAN 0x009455f8
static f32 g_unk009455f8 = 0.9925f;
extern nuvec_s g_unk00945614;
void *edSpline_SplineFind(WORLDINFO_s *world, char *name);
void InitSplinePosition(SPLINEPOS_s *position, nugspline_s *spline,
                        f32 distance, i32 looping);
static inline Unk0050b6a0Obj *FUN_0072afd0_Obj(void) {
  return (Unk0050b6a0Obj *)NuDynamicLightAlloc();
}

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
extern nuvec_s g_unk009ce96c;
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
// GLOBAL: LEGOBATMAN 0x009ce8e0
extern nuvec_s g_unk009ce8e0;
// GLOBAL: LEGOBATMAN 0x009ce8d0
extern f32 g_unk009ce8d0;
// GLOBAL: LEGOBATMAN 0x009ce858
extern GameObject_s *g_unk009ce858;
// GLOBAL: LEGOBATMAN 0x00936444
extern u16 id_BATBIKE;
// GLOBAL: LEGOBATMAN 0x0095f730
extern u32 g_unk0095f730;
struct ClimbType_s;
// GLOBAL: LEGOBATMAN 0x009623b8
extern struct TERRSURFACE_s SurfaceTypes[32];
// GLOBAL: LEGOBATMAN 0x0085e144
extern f32 g_unk0085e144[4];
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

// GLOBAL: LEGOBATMAN 0x009ce864
extern nuvec_s g_unk009ce864;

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

// FUNCTION: LEGOBATMAN 0x005088e0
void NastySewersC_Init(WORLDINFO_s *wi) {
  g_unk009ca23c[0] = GizmoBlowUp_FindByName(wi, "sonar_mirror1");
}

// FUNCTION: LEGOBATMAN 0x00508900
void Zoo_D_Init(WORLDINFO_s *wi) {
  memset(&g_unk009cea80, 0, sizeof(g_unk009cea80));
}

// FUNCTION: LEGOBATMAN 0x00508920
void Zoo_D_Reset(WORLDINFO_s *world) {
  g_unk009cea80.f0c = GetNamedGameObject(world->aiSys2bf8, "manbat_1");
  g_unk009cea80.f10 = AIPathFindLocatorSet(world->aiSys2bf8, "BOMB");
  g_unk009cea80.f14 = GizmoBlowUp_FindByName(world, "BoomBomb1");
  NuSpecialFind(world->scn140, &g_unk009cea80.f18, "Bomb11", 0);
  NuSpecialFind(world->scn140, &g_unk009cea80.f24, "Bomb11Lit", 0);
  g_unk009cea80.f30 = CheckGizAIMessage(gizaimessagesys, "Flying", 0);
  g_unk009cea80.f34 = CheckGizAIMessage(gizaimessagesys, "Sabotage", 0);
  g_unk009cea80.f38 = 0.0f;
  g_unk009cea80.f3c = 0;
}

// FUNCTION: LEGOBATMAN 0x00508a10
static void FUN_00508a10(PART_s *part) {
  Unk00508a10Part *view = (Unk00508a10Part *)part;
  f32 t = part->reflection_height - FRAMETIME;
  part->reflection_height = t;
  if (t <= 0.0f) {
    part->reflection_height = part->f100 * (f64)0.1f;
    if (view->f228 == 0.0f) {
      view->f228 = 1.0f;
      *(nuhspecial_s *)&part->special = g_unk009cea80.f24;
    } else {
      view->f228 = 0.0f;
      *(nuhspecial_s *)&part->special = g_unk009cea80.f18;
    }
  }
  if (view->f230 == 1.0f && g_unk009cea80.f14 != 0 &&
      part->pos.x < ((Unk00508a10Blowup *)g_unk009cea80.f14)->pos.y) {
    KillPart((PART_s *)part, 0);
    GizmoBlowupBlowup(g_unk009cea80.f14, 1, 0, 1, 0, 1);
  }
}

// FUNCTION: LEGOBATMAN 0x00508b40
static void FUN_00508b40(i32 mode, GameObject_s *obj, nuvec_s *pos) {
  if (obj != 0 && pos != 0 && NuSpecialExistsFn(&g_unk009cea80.f18) != 0) {
    Unk50b530Part part = (*(Unk50b530Part *)&Default_ADDPART);
    numtx_s mtx;
    nuvec_s vec;
    nuvec_s centre;
    i32 loc = ((Unk50a3e0Dims *)obj->p54->p24)->locator;
    if (loc != -1 && obj->p50->locator_present[loc] != 0) {
      mtx = *(numtx_s *)&obj->locator_mtx[loc];
      NuVecNorm((nuvec_s *)&mtx.m00, (nuvec_s *)&mtx.m00);
      NuVecNorm((nuvec_s *)&mtx.m10, (nuvec_s *)&mtx.m10);
      NuVecNorm((nuvec_s *)&mtx.m20, (nuvec_s *)&mtx.m20);
    } else {
      NuMtxSetTranslation(&mtx, &obj->v80);
    }
    MakeThrowVector((nuvec_s *)&vec, (nuvec_s *)&mtx.m30, (nuvec_s *)pos,
                    (nuvec_s *)&v000, 2.0f, -2.0f);
    if (vec.y < -2.0f)
      vec.y = -2.0f;
    part.matrix = &mtx;
    part.velocity = &vec;
    NuSpecialGetRadius(&g_unk009cea80.f18, &centre, &part.start_radius);
    part.end_radius = part.start_radius;
    part.gravity = -2.0f;
    part.special = &g_unk009cea80.f18;
    part.padc[0] = (u32)obj;
    part.padc[1] = 0;
    part.start_radius = part.start_radius * 0.75;
    part.flicker = 1;
    part.pad48[1] = (u32)FUN_00508a10;
    part.pad50 = (u32)PartStop_Flickerer;
    part.flags = 0x10000390;
    if (mode != 1)
      part.flags = 0x18800392;
    part.impact_fn = 0;
    part.time_step = FRAMETIME;
    part.fade_time = 4.5f;
    part.kill_fn = ((void (*)(PART_s *))PartKill_ThermalDetonator);
    part.collide = PartCollide_2D;
    Unk508b40Part *p = (Unk508b40Part *)AddPart((AddPartParams *)&part);
    if (p != 0) {
      ObjHitObj_Flags(obj);
      p->flags148 &= 0xfffc7fff;
      p->f228 = 0.0f;
      p->f22c = 0.0f;
      p->b216 = 0;
      p->f210 = -1;
      p->f230 = (mode == 1) ? 1.0f : 0.0f;
    }
    GameAudio_PlaySfx(0x91, (nuvec_s *)((u8 *)obj->techno + 0x10),
                      GameAudio_GetPlrSfxBits(obj), 0);
    NewBuzzFrames(obj->p112c->pad0, 2, 0);
  }
}

i32 qrand(void);
// GLOBAL: LEGOBATMAN 0x009456d0
extern f32 g_unk009456d0;
struct Unk00508e60Locator {
  u8 pad00[0x10];
  nuvec_s pos; // 0x10
  u8 pad1c[0x44 - 0x1c];
};
struct Unk00508e60Sys {
  u8 pad00[0x234];
  Unk00508e60Locator *locators; // 0x234
};
struct Unk00508e60Set {
  u8 pad00[0x10];
  i8 count; // 0x10
  u8 pad11[0x14 - 0x11];
  u8 *indices; // 0x14
};
struct Unk00508e60Msg {
  u8 pad00[0x28];
  f32 value; // 0x28
};
struct Unk00508e60Blowup {
  u8 pad00[0x58];
  nuvec_s pos; // 0x58
};

// FUNCTION: LEGOBATMAN 0x00508e60
void FUN_00508e60(WORLDINFO_s *world) {
  if (g_unk009cea80.f0c == 0 || g_unk009cea80.f10 == 0 ||
      g_unk009cea80.f30 == 0)
    return;

  if (((Unk00508e60Msg *)g_unk009cea80.f30)->value == 1.0f) {
    if (g_unk009cea80.f3c < 3) {
      f32 dt = FRAMETIME;
      g_unk009cea80.f38 += dt;
      // The first bomb and the later ones have their own arms, identical here.
      if (g_unk009cea80.f3c == 0) {
        if (!(g_unk009cea80.f38 > 1.0f))
          return;
      } else {
        if (!(g_unk009cea80.f38 > 1.0f))
          return;
      }
      nuvec_s pos = ((GameObject_s *)Player[qrand() % 2])->position;
      i32 n = 0;
      for (i32 i = 0; i < ((Unk00508e60Set *)g_unk009cea80.f10)->count; i++) {
        if (NuVecDistSqr(&pos,
                         &((Unk00508e60Sys *)world->aiSys2bf8)
                              ->locators[((Unk00508e60Set *)g_unk009cea80.f10)
                                             ->indices[i]]
                              .pos,
                         0) < g_unk009456d0) {
          i32 j;
          for (j = 0; j < g_unk009cea80.f3c; j++) {
            if (g_unk009cea80.used[j] == i)
              break;
          }
          if (j == g_unk009cea80.f3c)
            g_unk009cea80.candidates[n++] = i;
        }
      }
      if (n != 0) {
        i32 r = qrand() % n;
        g_unk009cea80.used[g_unk009cea80.f3c] = g_unk009cea80.candidates[r];
        g_unk009cea80.f00 =
            ((Unk00508e60Sys *)world->aiSys2bf8)
                ->locators[((Unk00508e60Set *)g_unk009cea80.f10)
                               ->indices[g_unk009cea80.candidates[r]]]
                .pos;
        FUN_00508b40(0, g_unk009cea80.f0c, &g_unk009cea80.f00);
        g_unk009cea80.f3c++;
        g_unk009cea80.f38 = 0.0f;
      }
    }
  } else {
    g_unk009cea80.f38 = 0.0f;
    g_unk009cea80.f3c = 0;
    if (g_unk009cea80.f34 != 0 &&
        ((Unk00508e60Msg *)g_unk009cea80.f34)->value == 1.0f &&
        g_unk009cea80.f14 != 0) {
      g_unk009cea80.f00 = ((Unk00508e60Blowup *)g_unk009cea80.f14)->pos;
      FUN_00508b40(1, g_unk009cea80.f0c, &g_unk009cea80.f00);
      ((Unk00508e60Msg *)g_unk009cea80.f34)->value = 0.0f;
    }
  }
}

struct Unk_00509130 {
  char pad[0x6c];
  int field_6c;
  Unk_00509130 *Clear6c(void);
};
// FUNCTION: LEGOBATMAN 0x00509130
Unk_00509130 *Unk_00509130::Clear6c(void) {
  field_6c = 0;
  return this;
}

// FUNCTION: LEGOBATMAN 0x00509140
void Unk_DestroyLight_00509140(void *) {
  if (g_unk009cec88.light != NULL) {
    NuDynamicLight::destroy(g_unk009cec88.light);
  }
}

// FUNCTION: LEGOBATMAN 0x00509160
void FUN_00509160(void) {
  NUVEC v;
  memset(&g_unk009cec88, 0, 0x70);
  g_unk009cec88.f50 = 10.0f;
  g_unk009cec88.h62 |= 3;
  g_unk009cec88.h60 = 0xc000;
  if (g_unk009cec88.light != NULL) {
    NuDynamicLight::destroy(g_unk009cec88.light);
  }
  v.x = 0.0f;
  v.y = 0.0f;
  v.z = 2.0f;
  g_unk009cec88.light = (NuDynamicLight *)((
      Unk509160Light *)(Unk5103a0Obj *)NuDynamicLightAlloc());
  ((Unk509160Light *)g_unk009cec88.light)->b5 = 1;
  ((Unk509160Light *)g_unk009cec88.light)->b6 = 0;
  ((Unk509160Light *)g_unk009cec88.light)->mode = 1;
  NUVEC *p = &((Unk509160Light *)g_unk009cec88.light)->pos;
  *p = v;
  Unk509160Light *l = (Unk509160Light *)g_unk009cec88.light;
  l->f30 = 1.0f;
  l->f34 = 1.5f;
}

// FUNCTION: LEGOBATMAN 0x00509240
void RoofBottoms_A_Reset(WORLDINFO_s *world) {
  g_unk009cec88.chopper = GetNamedGameObject(world->aiSys2bf8, "policeChopper");
  if (g_unk009cec88.chopper != NULL) {
    g_unk009cec88.target = g_unk009cec88.chopper->position;
    g_unk009cec88.chopper->hover_height_override = g_unk009456d4;
    g_unk009cec88.chopper->flags1418 |= 0x8000000;
  }
  NuSpecialFind(world->scn140, &g_unk009cec88.flare, "flare", 0);
  NuSpecialFind(world->scn140, &g_unk009cec88.bomb, "policeBomb", 0);
  g_unk009cec88.chop_locs = AIPathFindLocatorSet(world->aiSys2bf8, "Chopper");
  g_unk009cec88.flare_locs = AIPathFindLocatorSet(world->aiSys2bf8, "Flare");
  g_unk009cec88.blowups[0] = GizmoBlowUp_FindByName(world, "HelicopterBLOW1");
  g_unk009cec88.blowups[1] = GizmoBlowUp_FindByName(world, "HelicopterBLOW2");
  g_unk009cec88.blowups[2] = GizmoBlowUp_FindByName(world, "HelicopterBLOW3");
  g_unk009cec88.goto_msg = CheckGizAIMessage(gizaimessagesys, "GoToLocator", 0);
  g_unk009cec88.flare_msg = CheckGizAIMessage(gizaimessagesys, "DropFlare", 0);
  g_unk009cec88.bomb_msg = CheckGizAIMessage(gizaimessagesys, "DropBomb", 0);
  g_unk009cec88.descent = 0.0f;
  g_unk009cec88.drop = 0;
}

// FUNCTION: LEGOBATMAN 0x005093e0
extern "C" void FUN_005093e0(PART_s *part) {
  part->flags148 &= ~0x10;
  if ((part->flags148 & 2) != 0) {
    part->pos.y = part->radius + part->impact_position.y;
  }
}

// FUNCTION: LEGOBATMAN 0x00509410
static void FUN_00509410(Fun509410Part *p) {
  if (p == NULL) {
    return;
  }
  if (p->b216 != 0) {
    NUVEC v = *(NUVEC *)&p->x;
    v.y = v.y + 1.0;
    V4_509410 t(v.x, v.y, v.z, 1.0f);
    f32 *d = (f32 *)((char *)g_unk009cec88.light + 0x10);
    d[0] = t.x;
    d[1] = t.y;
    d[2] = t.z;
    d[3] = t.w;
  }
  if (g_unk009cec88.drop == 0) {
    return;
  }
  Fun509410World *w = (Fun509410World *)WorldInfo_CurrentlyActive();
  if (w == NULL) {
    return;
  }
  Fun509410Entry *e = w->entries;
  if (e == NULL) {
    return;
  }
  for (u32 i = 0; i < w->count; i++, e++) {
    if (e->flags & 2) {
      if (FUN_005e54c0((struct Unk005e54c0A *)p, (struct Unk005e54c0B *)e, 0,
                       1)) {
        if (e->flags & 1) {
          if (p->f100 < p->f104 - 0.4f) {
            p->f80 = 0.0f;
            p->f88 = 0.0f;
            if (p->y < g_unk009cec88.chopper->position.y + 0.2f) {
              p->flags148 &= ~2u;
              p->f84 = 1.0f;
              if (p->b216 == 0) {
                g_unk009cec88.drop = 2;
              }
            } else {
              p->flags148 &= ~2u;
              p->f84 = 0.1f;
              if (p->b216 == 0) {
                if (p->y > g_unk009cec88.chopper->position.y + 0.2f) {
                  KillPart((PART_s *)p, 0);
                }
              }
            }
          }
        } else {
          p->f84 = -1.5f;
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00509620
static void FUN_00509620(PART_s *part) {
  if (part->force_player_mask == 0) {
    PartKill_ThermalDetonator((PART_s *)part, 0);
    if (g_unk009cec88.drop == 2) {
      PlayerTakeHit(g_unk009cec88.chopper, 0);
      SetFlicker(g_unk009cec88.chopper, 0.4f);
      if (g_unk009cec88.chopper->current_hp != 0) {
        g_unk009cec88.chopper->current_hp--;
      }
    }
  } else if (g_unk009cec88.light != NULL) {
    *((u8 *)g_unk009cec88.light + 4) = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x005096b0
static void FUN_005096b0(i32 a, GameObject_s *obj, nuvec_s *pos) {
  if (obj != 0 && pos != 0) {
    nuhspecial_s *sp = &g_unk009cec88.flare;
    if (a != 0) {
      sp = &g_unk009cec88.bomb;
    }
    if (NuSpecialExistsFn(sp) != 0) {
      Unk50b530Part part = (*(Unk50b530Part *)&Default_ADDPART);
      numtx_s mtx;
      nuvec_s vec;
      nuvec_s centre;
      i32 loc = ((Unk50a3e0Dims *)obj->p54->p24)->locator;
      if (loc != -1 && obj->p50->locator_present[loc] != 0) {
        mtx = *(numtx_s *)&obj->locator_mtx[loc];
        NuVecNorm((nuvec_s *)&mtx.m00, (nuvec_s *)&mtx.m00);
        NuVecNorm((nuvec_s *)&mtx.m10, (nuvec_s *)&mtx.m10);
        NuVecNorm((nuvec_s *)&mtx.m20, (nuvec_s *)&mtx.m20);
      } else {
        NuMtxSetTranslation(&mtx, &obj->v80);
      }
      NuVecSub(&vec, pos, (nuvec_s *)&mtx.m30);
      NuVecScale(&vec, &vec, a == 0 ? 1.0f : 1.5f);
      part.matrix = &mtx;
      part.velocity = &vec;
      NuSpecialGetRadius(sp, &centre, &part.start_radius);
      part.end_radius = part.start_radius;
      part.gravity = 0.0f;
      part.special = sp;
      part.padc[0] = (u32)obj;
      part.padc[1] = 0;
      part.flicker = 1;
      part.pad48[1] = (u32)FUN_00509410;
      part.pad50 = (u32)FUN_005093e0;
      part.kill_fn = FUN_00509620;
      if (a == 0) {
        part.start_radius = part.start_radius * (f64)0.15f;
        part.flags = 0x10120310;
        part.f5c =
            *(u32 *)(*(char **)(*(char **)((char *)WORLD + 0x138) + 8) + 0x910);
        part.f58 = (u32)PartDraw_Flickerer;
        part.fc8 = 0xaab;
        part.fbc = 0x8000;
      } else {
        part.start_radius = part.start_radius * 0.75;
        part.flags = 0x18800393;
        part.impact_fn = PartImpact_ThermalDetonator;
      }
      part.fade_time = a == 0 ? 4.0f : 3.0f;
      part.time_step = FRAMETIME;
      part.collide = PartCollide_2D;
      Unk50a3e0Part *p = (Unk50a3e0Part *)AddPart((AddPartParams *)&part);
      if (p != 0) {
        i32 hit = ObjHitObj_Flags(obj);
        p->f22c = 2000000.0f;
        p->flags148 &= 0xfffdffff;
        p->f228 = hit;
        u32 *fl = &p->flags148;
        u32 f = *fl;
        *(i8 *)&p->b216 = (a != 1) ? -1 : 0;
        *fl = f & ~0x18000;
        p->f210 = -1;
      }
      GameAudio_PlaySfx(0x91, (nuvec_s *)((u8 *)obj->techno + 0x10),
                        GameAudio_GetPlrSfxBits(obj), 0);
      NewBuzzFrames(obj->p112c->pad0, 2, 0);
      if (a == 0) {
        if (g_unk009cec88.light != NULL) {
          ((Unk00492cb0 *)g_unk009cec88.light)->SetPos((const f32 *)pos);
          *((u8 *)g_unk009cec88.light + 4) = 1;
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00509a70
void RoofBottoms_A_Update(WORLDINFO_s *world) {
  if (g_unk009cec88.chopper != NULL && g_unk009cec88.flare_locs != NULL) {
    i32 i;
    for (i = 0; i < 3; i++) {
      if (g_unk009cec88.blowups[i] != NULL) {
        g_unk009cec88.blowups[i]->flags &= ~0x800000;
      }
    }
    if (g_unk009cec88.goto_msg != NULL &&
        g_unk009cec88.goto_msg->value > 0.0f) {
      if (g_unk009cec88.goto_msg->value == 1.0f) {
        g_unk009cec88.descent += FRAMETIME * 0.25;
        if (g_unk009cec88.descent > 1.0f) {
          g_unk009cec88.descent = 1.0f;
        }
        g_unk009cec88.chopper->hover_height_override =
            g_unk009456d4 - (g_unk009456d4 - 0.1f) * g_unk009cec88.descent;
      } else if (g_unk009cec88.goto_msg->value == 2.0f) {
        *(nuvec_s **)((u8 *)g_unk009cec88.chopper + 0x15fc) =
            &g_unk009cec88.target;
        AILOCATOR_s *loc =
            *(AILOCATOR_s **)((u8 *)g_unk009cec88.chopper->p4 + 0xa8);
        if (loc != NULL) {
          g_unk009cec88.target = loc->pos;
        }
        g_unk009cec88.f54 = 3.0f;
        g_unk009cec88.f58 = 3.0f;
        g_unk009cec88.chopper->hover_height_override = 0.1f;
      } else {
        *(nuvec_s **)((u8 *)g_unk009cec88.chopper + 0x15fc) =
            &g_unk009cec88.target;
        AILOCATOR_s *loc =
            *(AILOCATOR_s **)((u8 *)g_unk009cec88.chopper->p4 + 0xa8);
        if (loc != NULL) {
          g_unk009cec88.target = loc->pos;
        }
        g_unk009cec88.f54 = 1.0f;
        g_unk009cec88.f58 = 3.0f;
        g_unk009cec88.chopper->hover_height_override = 0.0f;
        if ((g_unk009cec88.chopper->flags1fc & 0x1000) == 0) {
          g_unk009cec88.goto_msg->value = 0.0f;
          for (i = 0; i < 3; i++) {
            if (g_unk009cec88.blowups[i] != NULL) {
              g_unk009cec88.blowups[i]->flags |= 0x800000;
              GizmoBlowupBlowup(g_unk009cec88.blowups[i], 1, -1, -1, 0, 1);
            }
          }
        }
      }
    }
    if (g_unk009cec88.flare_msg != NULL &&
        g_unk009cec88.flare_msg->value == 1.0f) {
      AILOCATOR_s *cur =
          *(AILOCATOR_s **)((u8 *)g_unk009cec88.chopper->p4 + 0xa8);
      u32 j;
      for (j = 0; j < g_unk009cec88.chop_locs->locator_count; j++) {
        if (&(*(AILOCATOR_s *
                    *)((u8 *)world->aiSys2bf8 +
                       0x234))[g_unk009cec88.chop_locs->locator_entries[j]] ==
            cur) {
          break;
        }
      }
      if (j < 4) {
        g_unk009cec88.drop = 1;
        g_unk009cec88.pos =
            (*(AILOCATOR_s *
                   *)((u8 *)world->aiSys2bf8 +
                      0x234))[g_unk009cec88.flare_locs->locator_entries[j]]
                .pos;
      } else {
        g_unk009cec88.drop = 0;
        i32 n = qrand() % 2;
        if ((((GameObject_s *)Player[n])->b1fc & 0x80) == 0) {
          n ^= 1;
        }
        g_unk009cec88.pos = ((GameObject_s *)Player[n])->position;
        for (j = 0; j < 4; j++) {
          if (NuVecDistSqr(&g_unk009cec88.pos,
                           &(*(AILOCATOR_s **)((u8 *)world->aiSys2bf8 +
                                               0x234))[g_unk009cec88.flare_locs
                                                           ->locator_entries[j]]
                                .pos,
                           NULL) < g_unk009456d8) {
            g_unk009cec88.pos = g_unk009cec88.chopper->position;
            g_unk009cec88.pos.y -= 1.0;
            break;
          }
        }
      }
      FUN_005096b0(0, g_unk009cec88.chopper, &g_unk009cec88.pos);
      g_unk009cec88.flare_msg->value = 0.0f;
    }
    if (g_unk009cec88.bomb_msg != NULL &&
        g_unk009cec88.bomb_msg->value == 1.0f) {
      FUN_005096b0(1, g_unk009cec88.chopper, &g_unk009cec88.pos);
      g_unk009cec88.bomb_msg->value = 0.0f;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00509f60
void RoofTops_B_Reset(WORLDINFO_s *world) {
  FUN_005f8b20((int *)&g_unk009623b4);
  SurfaceMaskOn(&g_unk00aca1f4);
  (*(char **)g_unk009c9fd0) =
      (char *)GetNamedGameObject(world->aiSys2bf8, "GyroCopter_1");
  ((i32 *)g_unk009ca160)[0] = (i32)AISysFindArea(world->aiSys2bf8, "NoFlyZone");
  ((i32 *)&g_unk009ca2dc)[0] =
      (i32)AIPathFindLocator(world->aiSys2bf8, "hele_pickup");
}

// FUNCTION: LEGOBATMAN 0x00509fe0
void RoofTops_B_Update(WORLDINFO_s *) {
  GameObject_s *boss = (GameObject_s *)(*(char **)g_unk009c9fd0);
  if (boss != NULL && ((i32 *)g_unk009ca160)[0] != 0 &&
      ((i32 *)&g_unk009ca2dc)[0] != 0 && (boss->flags1fc & 0x1000) &&
      boss->b257 == 0 &&
      ((1i64 << ((AIAREA_s *)((i32 *)g_unk009ca160)[0] -
                 ((AIAREA_s *)((i32 *)g_unk009ca160)[0])->sys->areas)) &
       boss->area_mask)) {
    KillParts(boss, -1, -1, 1, 0.0f, 0, NULL, 0.0f);
    KillGameObject((GameObject_s *)(*(char **)g_unk009c9fd0), 2, 0);
    ((GameObject_s *)(*(char **)g_unk009c9fd0))->position =
        ((AILOCATOR_s *)((i32 *)&g_unk009ca2dc)[0])->pos;
    *(nuvec_s *)((u8 *)(*(char **)g_unk009c9fd0) + 0x3dc) =
        ((GameObject_s *)(*(char **)g_unk009c9fd0))->position;
    ((GameObject_s *)(*(char **)g_unk009c9fd0))->u246 =
        ((AILOCATOR_s *)((i32 *)&g_unk009ca2dc)[0])->angle;
    ((GameObject_s *)(*(char **)g_unk009c9fd0))->yaw58 =
        ((AILOCATOR_s *)((i32 *)&g_unk009ca2dc)[0])->angle;
    ((GameObject_s *)(*(char **)g_unk009c9fd0))->facing_angle =
        ((AILOCATOR_s *)((i32 *)&g_unk009ca2dc)[0])->angle;
    *(Unk00509fe0PathInfo *)((u8 *)(*(char **)g_unk009c9fd0) + 0x3e8) =
        ((AILOCATOR_s *)((i32 *)&g_unk009ca2dc)[0])->path;
    ((GameObject_s *)(*(char **)g_unk009c9fd0))->v98 =
        ((GameObject_s *)(*(char **)g_unk009c9fd0))->position;
    ((GameObject_s *)(*(char **)g_unk009c9fd0))->v80 =
        ((GameObject_s *)(*(char **)g_unk009c9fd0))->v98;
    ((GameObject_s *)(*(char **)g_unk009c9fd0))->v8c =
        ((GameObject_s *)(*(char **)g_unk009c9fd0))->v80;
    ((GameObject_s *)(*(char **)g_unk009c9fd0))->respawn_position =
        ((GameObject_s *)(*(char **)g_unk009c9fd0))->position;
    ((GameObject_s *)(*(char **)g_unk009c9fd0))->last_safe_position =
        ((GameObject_s *)(*(char **)g_unk009c9fd0))->respawn_position;
    *(nuvec_s *)((u8 *)(*(char **)g_unk009c9fd0) + 0x1608) =
        ((GameObject_s *)(*(char **)g_unk009c9fd0))->last_safe_position;
    ((GameObject_s *)(*(char **)g_unk009c9fd0))->velocity = v000;
    InitSurfaceInfo((GameObject_s *)(*(char **)g_unk009c9fd0));
    SetObjOnSurface((GameObject_s *)(*(char **)g_unk009c9fd0), 0);
    ((GameObject_s *)(*(char **)g_unk009c9fd0))->area_mask = 0;
  }
}

// from saga legoapi/world/levels/episodeIV.cpp
// FUNCTION: LEGOBATMAN 0x0050a340
void DeathStarBattleDReset(WORLDINFO_s *) {
  memset(&trenchrun, 0, sizeof(trenchrun));
}
// The rooftop level's copter and the safe it lifts.

// FUNCTION: LEGOBATMAN 0x0050a380
void RoofBottoms_B_Reset(WORLDINFO_s *world) {
  trenchrun.copter = GetNamedGameObject(world->aiSys2bf8, "rcCopter_gre_1");
  trenchrun.safe = GizmoBlowUp_FindByName(world, "SilverSAFE11");
  NuSpecialFind(world->scn140, &trenchrun.heli_bomb, "heli_bomb", 0);
}

// FUNCTION: LEGOBATMAN 0x0050a3e0
static void FUN_0050a3e0(GameObject_s *obj, nuvec_s *pos) {
  if (obj != 0 && pos != 0 && NuSpecialExistsFn(&trenchrun.heli_bomb) != 0) {
    Unk50b530Part part = (*(Unk50b530Part *)&Default_ADDPART);
    numtx_s mtx;
    nuvec_s vec;
    nuvec_s centre;
    i32 loc = ((Unk50a3e0Dims *)obj->p54->p24)->locator;
    if (loc != -1 && obj->p50->locator_present[loc] != 0) {
      mtx = *(numtx_s *)&obj->locator_mtx[loc];
      NuVecNorm((nuvec_s *)&mtx.m00, (nuvec_s *)&mtx.m00);
      NuVecNorm((nuvec_s *)&mtx.m10, (nuvec_s *)&mtx.m10);
      NuVecNorm((nuvec_s *)&mtx.m20, (nuvec_s *)&mtx.m20);
    } else {
      NuMtxSetTranslation(&mtx, &obj->v80);
    }
    NuVecSub(&vec, pos, (nuvec_s *)&mtx.m30);
    NuVecScale(&vec, &vec, 2.0f);
    part.matrix = &mtx;
    part.velocity = &vec;
    NuSpecialGetRadius(&trenchrun.heli_bomb, &centre, &part.start_radius);
    part.end_radius = part.start_radius;
    part.gravity = 0.0f;
    part.special = &trenchrun.heli_bomb;
    part.padc[0] = (u32)obj;
    part.start_radius = part.start_radius * 0.75;
    part.padc[1] = 0;
    part.flicker = 1;
    part.flags = 0x18800393;
    part.pad48[1] = 0;
    part.pad50 = 0;
    part.time_step = FRAMETIME;
    part.impact_fn = PartImpact_ThermalDetonator;
    part.kill_fn = ((void (*)(PART_s *))PartKill_ThermalDetonator);
    part.fade_time = 4.5f;
    part.collide = PartCollide_3D;
    Unk50a3e0Part *p = (Unk50a3e0Part *)AddPart((AddPartParams *)&part);
    if (p != 0) {
      i32 hit = ObjHitObj_Flags(obj);
      p->f22c = 2000000.0f;
      p->flags148 &= 0xfffc7fff;
      p->f228 = hit;
      p->b216 = 0;
      p->f210 = -1;
    }
    GameAudio_PlaySfx(0x91, (nuvec_s *)((u8 *)obj->techno + 0x10),
                      GameAudio_GetPlrSfxBits(obj), 0);
    NewBuzzFrames(obj->p112c->pad0, 2, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x0050a6a0
void FUN_0050a6a0(void) {
  if (trenchrun.copter != NULL) {
    i32 fell = 0;
    if (trenchrun.copter->position.x < -4.2f) {
      trenchrun.copter->position.x = -4.2f;
      *(nuvec_s *)((u8 *)trenchrun.copter + 0x1608) =
          trenchrun.copter->position;
      trenchrun.copter->v8c = *(nuvec_s *)((u8 *)trenchrun.copter + 0x1608);
      trenchrun.copter->facing_angle = 0x4000;
      NuVecZeroInline(&trenchrun.copter->velocity.x);
      fell = 1;
    }
    for (i32 i = 0; i < 2; i++) {
      GameObject_s *p = (GameObject_s *)Player[i];
      if (p != NULL && p->b9db == 0x51 && p->techno != NULL &&
          *(GameObject_s **)((u8 *)p->techno + 0xb8) == trenchrun.copter) {
        if (fell) {
          *(i32 *)((u8 *)((GameObject_s *)Player[i])->techno + 0x70) = 0;
          ((GameObject_s *)Player[i])->b9db = -1;
          return;
        }
        if (*(u32 *)((u8 *)p->p112c + 8) & g_unk0095f730) {
          nuvec_s vec;
          vec.y = GameShadow(trenchrun.copter, &trenchrun.copter->position,
                             1.0f, -1);
          if (trenchrun.copter->position.y > vec.y + (f64)0.2f) {
            vec.x = trenchrun.copter->position.x;
            vec.z = trenchrun.copter->position.z;
            FUN_0050a3e0(trenchrun.copter, &vec);
          }
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0050a880
void Spinner2_Init(WORLDINFO_s *wi) {
  g_unk009ca180[0] =
      GizmoFindByName(wi->gizmoSys2b0c, spinner_gizmotype_id, "spinner2");
  g_unk009cec7c = 1;
}

// FUNCTION: LEGOBATMAN 0x0050a8c0
void FUN_0050a8c0(void) {
  if (g_unk009cec7c != 0 && g_unk009ca180[0] != NULL) {
    Unk0050a8c0Obj *obj = *(Unk0050a8c0Obj **)g_unk009ca180[0];
    if (obj != NULL) {
      Unk0050a8c0Jump(obj, 0.5f);
      obj->i7c = 0x1750;
      g_unk009cec7c = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0050a920
void FUN_0050a920(void) {
  if (g_unk00acb71c != NULL) {
    g_credits_flags[0] = 0;
    g_credits_flags[1] = 0;
    g_credits_flags[2] = 0;
    g_credits_flags[3] = 0;
  }
}
// FUNCTION: LEGOBATMAN 0x0050a950
void FUN_0050a950(DETONATOR_s *obj_, f32 *out) {
  Unk0050a950Obj *obj = (Unk0050a950Obj *)obj_;
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  if ((i32)g_unk009ca80c != 0 && world != NULL &&
      *(i32 *)((u8 *)world + 0x12c) == (i32)g_unk009ca80c && obj->p24 != NULL &&
      obj->p24->c24c == -1) {
    *out = 0.25f;
  }
}

// FUNCTION: LEGOBATMAN 0x0050a9a0
void FUN_0050a9a0(void) {
  if (g_unk009cec78 != NULL) {
    NuDynamicLight::destroy((NuDynamicLight *)g_unk009cec78);
    g_unk009cec78 = NULL;
  }
  if (g_unk009ceaec != NULL) {
    NuDynamicLight::destroy((NuDynamicLight *)g_unk009ceaec);
    g_unk009ceaec = NULL;
  }
}

// FUNCTION: LEGOBATMAN 0x0050a9f0
void EvilArctic_A_Init(WORLDINFO_s *world) {
  NuSpecialFind(world->scn140, (nuhspecial_s *)((char *)LevHSpecial),
                "spotlight1null", 0);
  NuSpecialFind(world->scn140, (nuhspecial_s *)((char *)&LevHSpecial[1]),
                "spotlight2null", 0);
  NuSpecialFind(world->scn140, (nuhspecial_s *)((char *)&LevHSpecial[2]),
                "spotlight1_HL", 0);
  NuSpecialFind(world->scn140, (nuhspecial_s *)&LevHSpecial[3], "spotlight2_HL",
                0);
  NuSpecialFind(world->scn140, (nuhspecial_s *)((char *)&LevHSpecial[4]),
                "arrow_lightson", 0);
  g_unk009cec78 = NULL;
  g_unk009cec78 = (Unk0050b6a0Obj *)NuDynamicLightAlloc();
  if (g_unk009cec78 != NULL) {
    g_unk009cec78->b5 = 1;
    g_unk009cec78->b6 = 0;
    g_unk009cec78->mode = 2;
    g_unk009cec78->f30 = g_unk00945620;
    g_unk009cec78->f34 = g_unk00945624;
  }
  g_unk009ceaec = NULL;
  g_unk009ceaec = (Unk0050b6a0Obj *)NuDynamicLightAlloc();
  if (g_unk009ceaec != NULL) {
    g_unk009ceaec->b5 = 1;
    g_unk009ceaec->b6 = 0;
    g_unk009ceaec->mode = 2;
    g_unk009ceaec->f30 = g_unk00945620;
    g_unk009ceaec->f34 = g_unk00945624;
  }
}

// FUNCTION: LEGOBATMAN 0x0050ab50
void FUN_0050ab50(void) {
  nuvec_s A;
  Unk0050b6a0V3 c;
  nuvec_s d;
  c.x = 0.9f;
  c.y = 0.9f;
  c.z = 0.9f;
  GameObject_s *go = FindGameObject(id_BULLDOZER, 0, 0, 0, 0);
  if (go != NULL)
    *(u32 *)((char *)go + 0x1418) |= 0x8000000;
  if (g_unk009cec78 != NULL &&
      NuSpecialGetVisibilityFn(
          (nuhspecial_s *)(((char *)LevHSpecial) + 0x30))) {
    nuvec_s *from =
        NuSpecialGetDrawPos((nuhspecial_s *)(((char *)LevHSpecial)));
    nuvec_s *to =
        NuSpecialGetDrawPos((nuhspecial_s *)(((char *)LevHSpecial) + 0x18));
    NuVecSub(&d, to, from);
    NuVecNorm(&d, &d);
    View50b7f0Vec e;
    e.y = d.y;
    e.z = d.z;
    Unk0050b6a0Set(g_unk009cec78->v, d.x, e.y, e.z, 1.0f);
    Unk0050b6a0Obj *o = g_unk009cec78;
    o->f38 = (f32)Unk0050b6a0Angle(g_unk00945628) * 0.0054931640625;
    o->f40 = 1.0f;
    g_unk009cec78->f30 = g_unk00945620;
    g_unk009cec78->f34 = g_unk00945624;
    g_unk009cec78->f4 = 1;
    g_unk009cec78->c48 = c;
    *(nuvec_s *)&A =
        *NuSpecialGetDrawPos((nuhspecial_s *)(((char *)LevHSpecial)));
    A.y = A.y + g_unk0094562c;
    Unk0050b6a0Set(g_unk009cec78->v10, A.x, A.y, A.z, 1.0f);
  }
  if (g_unk009ceaec != NULL &&
      NuSpecialGetVisibilityFn(
          (nuhspecial_s *)(((char *)LevHSpecial) + 0x30))) {
    nuvec_s *from =
        NuSpecialGetDrawPos((nuhspecial_s *)(((char *)LevHSpecial) + 0xc));
    nuvec_s *to =
        NuSpecialGetDrawPos((nuhspecial_s *)(((char *)LevHSpecial) + 0x24));
    NuVecSub(&d, to, from);
    NuVecNorm(&d, &d);
    View50b7f0Vec e;
    e.y = d.y;
    e.z = d.z;
    Unk0050b6a0Set(g_unk009ceaec->v, d.x, e.y, e.z, 1.0f);
    Unk0050b6a0Obj *o = g_unk009ceaec;
    o->f38 = (f32)Unk0050b6a0Angle(g_unk00945628) * 0.0054931640625;
    o->f40 = 1.0f;
    g_unk009ceaec->f30 = g_unk00945620;
    g_unk009ceaec->f34 = g_unk00945624;
    g_unk009ceaec->f4 = 1;
    g_unk009ceaec->c48 = c;
    *(nuvec_s *)&A =
        *NuSpecialGetDrawPos((nuhspecial_s *)(((char *)LevHSpecial) + 0xc));
    A.y = A.y + g_unk0094562c;
    Unk0050b6a0Set(g_unk009ceaec->v10, A.x, A.y, A.z, 1.0f);
  }
}

// FUNCTION: LEGOBATMAN 0x0050aef0
void FUN_0050aef0(void) {
  if (g_unk009cec00.f64 != NULL) {
    NuDynamicLight::destroy((NuDynamicLight *)g_unk009cec00.f64);
  }
  g_unk009cec00.f64 = NULL;
  if (g_unk009cec00.f68 != NULL) {
    NuDynamicLight::destroy((NuDynamicLight *)g_unk009cec00.f68);
  }
  g_unk009cec00.f68 = NULL;
  if (g_unk009cec00.f6c != NULL) {
    NuDynamicLight::destroy((NuDynamicLight *)g_unk009cec00.f6c);
  }
  g_unk009cec00.f6c = NULL;
}

// FUNCTION: LEGOBATMAN 0x0050af50
void EvilArctic_C_Init(WORLDINFO_s *world) {
  memset(&g_unk009cec00, 0, sizeof(g_unk009cec00));
  void *path = edSpline_SplineFind(world, "lightpath");
  g_unk009cec00.f04 = 0.0f;
  g_unk009cec00.f00 = path;
  i32 count = *(i16 *)path;
  g_unk009cec00.f0c.spline = (nugspline_s *)path;
  g_unk009cec00.f08 = (f32)count;
  g_unk009cec00.f44 = 0.0f;
  g_unk009cec00.f48 = 0.0f;
  g_unk009cec00.f50 = g_unk009455e8;
  InitSplinePosition(&g_unk009cec00.f0c, (nugspline_s *)path, 0.0f, 1);
  NuSpecialFind(world->scn140, &g_unk009cec00.f2c, "helispot", 0);
  NuSpecialFind(world->scn140, &g_unk009cec00.f54, "dabomb", 0);
  NuSpecialFind(world->scn140, &g_unk009cec00.f38, "helibeam", 0);
  g_unk009cec00.f4c = (View50b7f0Cam *)CheckGizAIMessage(gizaimessagesys,
                                                         "SpawnRappelGoons", 0);
  g_unk009cec00.f60 = (void **)GizmoFindByName(
      world->gizmoSys2b0c, obstacle_gizmotype_id, "ICEBREAK1");
  g_unk009cec80 = 0.0f;
  GIZMO_s *g =
      GizmoFindByName(world->gizmoSys2b0c, spinner_gizmotype_id, "spinner3");
  if (g != 0)
    g_unk009cec00.f70 = *(char **)g;
  g = GizmoFindByName(world->gizmoSys2b0c, spinner_gizmotype_id, "spinner2");
  if (g != 0)
    g_unk009cec00.f74 = *(char **)g;

  g_unk009cec00.f64 = 0;
  Unk0050b6a0Obj *o = FUN_0072afd0_Obj();
  g_unk009cec00.f64 = (u8 *)o;
  o->b5 = 1;
  ((Unk0050b6a0Obj *)g_unk009cec00.f64)->b6 = 0;
  ((Unk0050b6a0Obj *)g_unk009cec00.f64)->mode = 2;
  View50b7f0Vec e;
  e.y = g_unk009455fc.y;
  e.z = g_unk009455fc.z;
  Unk0050b6a0Set(((Unk0050b6a0Obj *)g_unk009cec00.f64)->v10, g_unk009455fc.x,
                 e.y, e.z, 1.0f);
  Unk0050b6a0Aim((Unk0050b6a0Obj **)&g_unk009cec00.f64,
                 *(Unk0050b6a0V3 *)&g_unk00945614, g_unk009455f8);
  o = (Unk0050b6a0Obj *)g_unk009cec00.f64;
  o->f30 = g_unk009455f0;
  o->f34 = g_unk009455f4;

  Unk0050b6a0V3 white;
  white.x = 1.0f;
  white.y = 1.0f;
  white.z = 1.0f;
  g_unk009cec00.f68 = 0;
  g_unk009cec00.f68 = FUN_0072afd0_Obj();
  g_unk009cec00.f68->b5 = 1;
  g_unk009cec00.f68->b6 = 0;
  g_unk009cec00.f68->mode = 2;
  if (g_unk009cec00.f70 != 0) {
    Unk50af50Vec3 p;
    p.x = *(f32 *)(g_unk009cec00.f70 + 0x30);
    p.y = *(f32 *)(g_unk009cec00.f70 + 0x34);
    p.z = *(f32 *)(g_unk009cec00.f70 + 0x38);
    Unk0050b6a0Set(g_unk009cec00.f68->v10, p.x, p.y, p.z, 1.0f);
  }
  Unk0050b6a0Aim(&g_unk009cec00.f68, white, g_unk00945628);
  o = g_unk009cec00.f68;
  o->f30 = g_unk00945620;
  o->f34 = g_unk00945624;

  g_unk009cec00.f6c = 0;
  g_unk009cec00.f6c = FUN_0072afd0_Obj();
  g_unk009cec00.f6c->b5 = 1;
  g_unk009cec00.f6c->b6 = 0;
  g_unk009cec00.f6c->mode = 2;
  if (g_unk009cec00.f74 != 0) {
    Unk50af50Vec3 p;
    p.x = *(f32 *)(g_unk009cec00.f74 + 0x30);
    p.y = *(f32 *)(g_unk009cec00.f74 + 0x34);
    p.z = *(f32 *)(g_unk009cec00.f74 + 0x38);
    Unk0050b6a0Set(g_unk009cec00.f6c->v10, p.x, p.y, p.z, 1.0f);
  }
  Unk0050b6a0Aim(&g_unk009cec00.f6c, white, g_unk00945628);
  o = g_unk009cec00.f6c;
  o->f30 = g_unk00945620;
  o->f34 = g_unk00945624;
}

// FUNCTION: LEGOBATMAN 0x0050b410
void FUN_0050b410(PART_s *obj_) {
  u8 *obj = (u8 *)obj_;
  if (obj != NULL) {
    if (*(u8 **)(obj + 0xd4) != NULL) {
      AlertSurroundingCreatures((GameObject_s *)(*(u8 **)(obj + 0xd4)),
                                (nuvec_s *)(obj + 0x30), 1);
    }
    u8 *p = *(u8 **)(obj + 0xd4);
    i32 id = 0x227;
    if (p != NULL && (p[0x1fc] & 0x80) &&
        Cheat_IsOn(&g_unk00936f10[CHEAT_SUPERTHERMALDETONATOR])) {
      id = 0x1227;
    }
    u8 *r = (u8 *)Detonate((nuvec_s *)(obj + 0x30), id, 0.75f);
    if (r != NULL) {
      u8 *q = *(u8 **)(obj + 0xd4);
      if (q != NULL) {
        u8 c = q[0x24c];
        if (c == 0 || c == 1) {
          r[0x33] = c;
        }
      }
    }
    struct {
      f32 x, y, z;
    } tmp;
    void *pos =
        GizmoGetPos((GIZMOSYS_s *)(*(
                        void **)((char *)WorldInfo_CurrentlyActive() + 0x2b0c)),
                    (GIZMO_s *)g_unk009cec00.f60);
    if (NuVecXZDist((nuvec_s *)pos, (nuvec_s *)(obj + 0x30), (nuvec_s *)&tmp) <
        (f64)0.85f) {
      GizObstacle_PlayForwards((GIZOBSTACLE_s *)(*g_unk009cec00.f60));
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0050b530
void FUN_0050b530(void) {
  nuvec_s vel;
  Unk50b530Part params = (*(Unk50b530Part *)&Default_ADDPART);
  nuvec_s centre;
  numtx_s matrix;
  NuMtxSetIdentity(&matrix);
  NuMtxSetTranslation(&matrix, &g_unk009cec00.f0c.position);
  matrix.m31 = matrix.m31 + 6.0;
  params.matrix = &matrix;
  memset(&vel, 0, sizeof(vel));
  params.matrix = &matrix;
  vel.y = -1.0f;
  params.velocity = &vel;
  NuSpecialGetRadius(&g_unk009cec00.f54, &centre, &params.start_radius);
  params.end_radius = params.start_radius;
  params.special = &g_unk009cec00.f54;
  params.padc[0] = 0;
  params.start_radius = params.start_radius * 0.75;
  params.padc[1] = 0;
  params.gravity = -1.0f;
  params.flicker = 1;
  params.pad50 = 0;
  params.kill_fn = FUN_0050b410;
  params.time_step = FRAMETIME;
  params.flags = 0x8800393;
  params.fade_time = 6.0f;
  params.flags = 0x8800393;
  params.impact_fn = PartImpact_Brick;
  params.collide = PartCollide_3D;

  AddPart((AddPartParams *)&params);
}

// FUNCTION: LEGOBATMAN 0x0050b6a0
void Unk_0050b6a0() {
  Unk0050b6a0Set(g_unk009cec00.f68->v, 0.0f, 0.00001f, 0.99999f, 1.0f);
  g_unk009cec00.f68->f4 = 1;
  Unk0050b6a0Obj *o = g_unk009cec00.f68;
  o->f38 = (f32)Unk0050b6a0Angle(g_unk00945628) * 0.0054931640625;
  o->f40 = 1.0f;
  o = g_unk009cec00.f68;
  o->f30 = g_unk00945620;
  o->f34 = g_unk00945624;
  Unk0050b6a0Set(g_unk009cec00.f6c->v, 0.0f, 0.00001f, 0.99999f, 1.0f);
  g_unk009cec00.f6c->f4 = 1;
  o = g_unk009cec00.f6c;
  o->f38 = (f32)Unk0050b6a0Angle(g_unk00945628) * 0.0054931640625;
  o->f40 = 1.0f;
  o = g_unk009cec00.f6c;
  o->f30 = g_unk00945620;
  o->f34 = g_unk00945624;
}

// FUNCTION: LEGOBATMAN 0x0050b7f0
void Unk0050b7f0(WORLDINFO_s *world) {
  nuvec_s d;
  numtx_s mtx;
  nuvec_s tmp;
  if (g_unk009cec00.f44 <= 0.0f) {
    MoveSplinePosition(&g_unk009cec00.f0c, g_unk009cec00.f50 * FRAMETIME);
    NuVecSub(&d, &g_unk009cec00.f0c.position, &g_unk009455fc);
    NuVecNorm(&d, &d);
    View50b7f0Vec e;
    e.y = d.y;
    e.z = d.z;
    Unk0050b6a0Set(((Unk0050b6a0Obj *)g_unk009cec00.f64)->v, d.x, e.y, e.z,
                   1.0f);
    NuSpecialSetVisibility(&g_unk009cec00.f38, 1);
    NuMtxSetIdentity(&mtx);
    NuMtxSetTranslation(&mtx, &g_unk009455fc);
    NuMtxPreRotateZ(&mtx, NuAtan2D(-d.x, d.y));
    NuMtxPreRotateX(&mtx, NuAtan2D(-d.z, d.y));
    NuSpecialSetDrawMtx(&g_unk009cec00.f38, &mtx);
    if (g_unk009cec00.f48 <= 0.0f) {
      for (i32 i = 0; i < 8; i++) {
        View50b7f0Obj *o = (View50b7f0Obj *)Player[i];
        i32 fl = o ? o->f1fc : 0;
        if (o != 0 && (fl & 0x80) && (fl & 1) && o->b257 == 0) {
          f32 dist = NuVecXZDist(&g_unk009cec00.f0c.position, &o->v80, &tmp);
          if (dist < ((View50b7f0Obj *)Player[i])->fac + g_unk009455ec &&
              MiniCutCam == 0) {
            g_unk009cec00.f44 = 8.0f;
            g_unk009cec00.f48 = 3.0f;
            g_unk009cec00.f4c->f28 = 1.0f;
            g_unk009cec00.f50 = g_unk009cec00.f50 * -1.0;
            FUN_0050b530();
          }
        }
      }
      void *gpos = GizmoGetPos(WorldInfo_CurrentlyActive()->gizmoSys2b0c,
                               (GIZMO_s *)g_unk009cec00.f60);
      f32 dist =
          NuVecXZDist(&g_unk009cec00.f0c.position, (nuvec_s *)gpos, &tmp);
      if (dist < g_unk009455ec && MiniCutCam == 0) {
        g_unk009cec00.f44 = 8.0f;
        g_unk009cec00.f48 = 3.0f;
        g_unk009cec00.f4c->f28 = 1.0f;
        g_unk009cec00.f50 = g_unk009cec00.f50 * -1.0;
        FUN_0050b530();
      }
    } else {
      g_unk009cec00.f48 = g_unk009cec00.f48 - FRAMETIME;
    }
  } else {
    g_unk009cec00.f44 = g_unk009cec00.f44 - FRAMETIME;
  }
}

// FUNCTION: LEGOBATMAN 0x0050bb30
void EvilArctic_C_Update(WORLDINFO_s *world) {
  GIZMO_s *tread1 = GizmoFindByName(
      world->gizmoSys2b0c, gizspecial_gizmotype_id, "qaz_tread1_elecbit");
  GIZMO_s *tread2 = GizmoFindByName(
      world->gizmoSys2b0c, gizspecial_gizmotype_id, "qaz_tread2_elecbit");
  GizmoFindByName(world->gizmoSys2b0c, gizspecial_gizmotype_id,
                  "qaz_tread3_elecbit");
  GizmoFindByName(world->gizmoSys2b0c, gizspecial_gizmotype_id,
                  "qaz_tread4_elecbit");
  Unk_0050b6a0();
  if (GizmoGetOutput(world->gizmoSys2b0c, tread1, 0, 0) &&
      GizmoGetOutput(world->gizmoSys2b0c, tread2, 0, 0)) {
    g_unk009cec00.f64[4] = 1;
    Unk0050b7f0(world);
    return;
  }
  NuSpecialSetVisibility(&g_unk009cec00.f2c, 0);
  NuSpecialSetVisibility(&g_unk009cec00.f38, 0);
  g_unk009cec00.f64[4] = 0;
}

// FUNCTION: LEGOBATMAN 0x0050bc50
void FUN_0050bc50(Unk0050bc50Obj *p) {
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  if (p != NULL && (i32)g_unk009ca80c != 0 &&
      *(i32 *)((u8 *)world + 0x12c) == (i32)g_unk009ca80c) {
    GameObject_s *obj = p->obj;
    if (obj->character_id == id_PENGUIN && (obj->flags140c & 0x80000000) &&
        obj->b24c == -1) {
      p->f30 = g_unk00945714;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0050bcc0
void FUN_0050bcc0(void) {
  FUN_00507100();
  if (g_unk009455e4 < *(i8 *)((*(char **)g_unk009c9fd0) + 0x15c7)) {
    *(i8 *)((*(char **)g_unk009c9fd0) + 0x15c7) = (i8)g_unk009455e4;
  }
  for (i32 i = 0; i < *(u8 *)((*(char **)g_unk009c9fd0) + 0x15c6); i++) {
    if (g_unk009ca23c[i] != NULL &&
        ((*(u32 *)((char *)g_unk009ca23c[i] + 0xa0) & 0x800) ||
         (*(u32 *)((char *)g_unk009ca23c[i] + 0xa0) & 0x200) ||
         *(u8 *)((char *)g_unk009ca23c[i] + 0x11c) == 0)) {
      ObjHitObj(0, (GameObject_s *)((*(char **)g_unk009c9fd0)), 1, 1, 1, 1);
      *(u32 *)((char *)g_unk009ca23c[i] + 0xa0) &= ~0x800;
      *(u32 *)((char *)g_unk009ca23c[i] + 0xa0) &= ~0x200;
      *(u8 *)((char *)g_unk009ca23c[i] + 0x11c) = 1;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005101b0
void Fairground_C_Reset(WORLDINFO_s *wi) {
  g_unk009ca264[0] = CheckGizAIMessage(gizaimessagesys, "BossFightPhase", 0);
}

// FUNCTION: LEGOBATMAN 0x005101e0
void Fairground_C_AlwaysUpdate(WORLDINFO_s *world) {
  if (FreePlay == 0 && g_unk009ca84c != NULL && g_unk009ca264[0] != NULL &&
      *(f32 *)((u8 *)g_unk009ca264[0] + 0x28) > 0.0f) {
    g_unk009608a0 = *(i16 *)((u8 *)g_unk009ca84c + 0x62);
  }
}

// FUNCTION: LEGOBATMAN 0x00510220
void FUN_00510220() {
  View_00510220 *p = g_unk009cef58;
  if (p != NULL) {
    if (p->f28 == 1.0f) {
      g_unk009cef4c = "1/3";
    }
    if (p->f28 == 2.0f) {
      g_unk009cef4c = "2/3";
    }
    if (p->f28 == 3.0f) {
      g_unk009cef4c = "3/3";
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00510290
void EvilSlums_A_Reset(WORLDINFO_s *) {
  g_unk009cef58 =
      (View_00510220 *)CheckGizAIMessage(gizaimessagesys, "LapCounter", 0);
  g_unk009cef5c = CheckGizAIMessage(gizaimessagesys, "RaceComplete", 0);
  g_unk009cef54 = 0.15f;
  g_unk009cef4c = "0/3";
  g_unk009cef50 = &v000;
}

// FUNCTION: LEGOBATMAN 0x00510300
void Unk_00510300(void) {}

// FUNCTION: LEGOBATMAN 0x00510310
void FUN_00510310(void) {
  if (g_unk009cef58 != NULL && g_unk009cef58->f28 > 0.0f &&
      g_unk009cef5c != NULL && ((View_00510220 *)g_unk009cef5c)->f28 == 0.0f) {
    Text3D((char *)g_unk009cef4c, 0.0f, 0.65f, 0.0f, 0.5f, 0.5f, 0.5f, 0, 255,
           255, 255);
  }
}

// FUNCTION: LEGOBATMAN 0x005103a0
void FUN_005103a0(void) {
  g_unk009cefb8 = 0;
  g_unk009cefb8 = (Unk5103a0Obj *)NuDynamicLightAlloc();
  g_unk009cefb8->b5 = 1;
  g_unk009cefb8->b6 = 0;
  g_unk009cefb8->i0 = 2;
  __declspec(align(16)) f32 t[3];
  t[1] = g_unk00945738;
  t[2] = g_unk0094573c;
  f32 *v = g_unk009cefb8->v10;
  v[0] = g_unk00945734;
  v[1] = t[1];
  v[2] = t[2];
  v[3] = 1.0f;
  Unk0050b6a0Aim((Unk0050b6a0Obj **)&g_unk009cefb8,
                 *(Unk0050b6a0V3 *)&g_unk0094574c, g_unk00945730);
  g_unk009cefb8->f30 = g_unk00945728;
  g_unk009cefb8->f34 = g_unk0094572c;
}

// FUNCTION: LEGOBATMAN 0x005104d0
void Unk_005104d0(void) {}

// FUNCTION: LEGOBATMAN 0x005104e0
void Unk_005104e0(void) { g_unk009cefb8->pad4 = 1; }

// FUNCTION: LEGOBATMAN 0x005104f0
void Unk_005104f0(void) {}

// FUNCTION: LEGOBATMAN 0x00510500
void Unk_00510500(void) {
  if (g_unk009cefb8 != 0) {
    NuDynamicLight::destroy((NuDynamicLight *)g_unk009cefb8);
  }
  g_unk009cefb8 = 0;
}

// FUNCTION: LEGOBATMAN 0x00510530
void Unk_00510530(void) {}

// FUNCTION: LEGOBATMAN 0x00510540
void EvilSlums_D_Reset(WORLDINFO_s *world) {
  g_unk009ced8c.pad4 =
      (u32)GizObstacle_FindByName(world->giz_obstacle_sys, "HATCH3");
  g_unk009cefbc.pad4 =
      (u32)GizObstacle_FindByName(world->giz_obstacle_sys, "HATCH2");
  g_unk009cede8.pad4 =
      (u32)GizObstacle_FindByName(world->giz_obstacle_sys, "HATCH1");
  g_unk009ced8c.p8 =
      (Unk510a90Blow *)GizmoBlowUp_FindByName(world, "Truck_blow_up3");
  g_unk009cefbc.p8 =
      (Unk510a90Blow *)GizmoBlowUp_FindByName(world, "Truck_blow_up2");
  g_unk009cede8.p8 =
      (Unk510a90Blow *)GizmoBlowUp_FindByName(world, "Truck_blow_up1");
  g_unk009ced8c.pc =
      (Unk510a90Blow *)GizmoBlowUp_FindByName(world, "truck_carcus1");
  g_unk009cefbc.pc =
      (Unk510a90Blow *)GizmoBlowUp_FindByName(world, "truck_carcus2");
  g_unk009cede8.pc =
      (Unk510a90Blow *)GizmoBlowUp_FindByName(world, "truck_carcus3");
  g_unk009ced8c.p1c =
      (Unk510a90Src *)GetNamedGameObject(world->aiSys2bf8, "CopCab_1");
  g_unk009cefbc.p1c =
      (Unk510a90Src *)GetNamedGameObject(world->aiSys2bf8, "CopCab_2");
  g_unk009cede8.p1c =
      (Unk510a90Src *)GetNamedGameObject(world->aiSys2bf8, "CopCab_3");
  g_unk009ced8c.p20 = GetNamedGameObject(world->aiSys2bf8, "CopTrailer_1");
  g_unk009cefbc.p20 = GetNamedGameObject(world->aiSys2bf8, "CopTrailer_2");
  g_unk009cede8.p20 = GetNamedGameObject(world->aiSys2bf8, "CopTrailer_3");
  g_unk009ced8c.p10 =
      (Unk510a90State *)CheckGizAIMessage(gizaimessagesys, "SwapTrailer1", 0);
  g_unk009cefbc.p10 =
      (Unk510a90State *)CheckGizAIMessage(gizaimessagesys, "SwapTrailer2", 0);
  g_unk009cede8.p10 =
      (Unk510a90State *)CheckGizAIMessage(gizaimessagesys, "SwapTrailer3", 0);
  g_unk009ced8c.p14 =
      (Unk510a90State *)CheckGizAIMessage(gizaimessagesys, "Hatch3Invul", 0);
  g_unk009cefbc.p14 =
      (Unk510a90State *)CheckGizAIMessage(gizaimessagesys, "Hatch2Invul", 0);
  g_unk009cede8.p14 =
      (Unk510a90State *)CheckGizAIMessage(gizaimessagesys, "Hatch1Invul", 0);
  g_unk009ced8c.p18 =
      (Unk510a90State *)CheckGizAIMessage(gizaimessagesys, "CabBlownUp1", 0);
  g_unk009cefbc.p18 =
      (Unk510a90State *)CheckGizAIMessage(gizaimessagesys, "CabBlownUp2", 0);
  g_unk009cede8.p18 =
      (Unk510a90State *)CheckGizAIMessage(gizaimessagesys, "CabBlownUp3", 0);
  g_unk009ced8c.p0 =
      (Unk510a90Cam *)AIPathFindLocator(world->aiSys2bf8, "CabLoc1");
  g_unk009cefbc.p0 =
      (Unk510a90Cam *)AIPathFindLocator(world->aiSys2bf8, "CabLoc2");
  g_unk009cede8.p0 =
      (Unk510a90Cam *)AIPathFindLocator(world->aiSys2bf8, "CabLoc3");
  g_unk009ced8c.p24 = GizmoFindByData(
      world->gizmoSys2b0c, obstacle_gizmotype_id, (void *)g_unk009ced8c.pad4);
  g_unk009cefbc.p24 = GizmoFindByData(
      world->gizmoSys2b0c, obstacle_gizmotype_id, (void *)g_unk009cefbc.pad4);
  g_unk009cede8.p24 = GizmoFindByData(
      world->gizmoSys2b0c, obstacle_gizmotype_id, (void *)g_unk009cede8.pad4);
  g_unk009ca264[0] = CheckGizAIMessage(gizaimessagesys, "Visible", 0);
  (*(Unk00503f10View **)&g_unk009ca264[1]) =
      (Unk00503f10View *)CheckGizAIMessage(gizaimessagesys, "BeginConvoy", 0);
  g_unk009ca264[2] = CheckGizAIMessage(gizaimessagesys, "StopPlayingHint", 0);
  g_unk009cedb4 = id_POLICETRUCK;
  g_unk009cef78 = IconScene_FindById(g_unk009cedb4);
  NuSpecialFind(g_unk009cef78, (nuhspecial_s *)((char *)LevHSpecial),
                "ICON_POLICETRUCK", 0);
}

// FUNCTION: LEGOBATMAN 0x00510930
void FUN_00510930(void) {
  u8 flags[3];
  i16 vols[3];
  vols[0] = -1;
  vols[1] = -1;
  vols[2] = -1;
  flags[0] = 0;
  flags[1] = 0;
  flags[2] = 0;
  if ((*(Unk00503f10View **)&g_unk009ca264[1]) != NULL &&
      (*(Unk00503f10View **)&g_unk009ca264[1])->value > 0.0f) {
    if (((Unk510930Obj *)g_unk009ced8c.p8) != NULL &&
        ((Unk510930Obj *)g_unk009ced8c.p8)->flags) {
      flags[0] = ((Unk510930Obj *)g_unk009ced8c.p8)->flags;
    }
    if (((Unk510930Obj *)g_unk009cefbc.p8) != NULL &&
        ((Unk510930Obj *)g_unk009cefbc.p8)->flags) {
      flags[1] = ((Unk510930Obj *)g_unk009cefbc.p8)->flags;
    }
    if (((Unk510930Obj *)g_unk009cede8.p8) != NULL &&
        ((Unk510930Obj *)g_unk009cede8.p8)->flags) {
      flags[2] = ((Unk510930Obj *)g_unk009cede8.p8)->flags;
    }
    ((void (*)(u16 *, NUVEC *, f32 *, i32, i32, i32))FUN_004e07b0)(
        (u16 *)vols, (NUVEC *)flags, NULL, 3, (i32)((char *)LevHSpecial), 0);
  }
}

// FUNCTION: LEGOBATMAN 0x00510a30
i32 FUN_00510a30(Unk00510a30Obj *p) {
  if (p != NULL && p->i08 != 0 && p->i10 != 0 && p->i14 != 0 && p->i24 != 0 &&
      p->i20 != 0 && p->i1c != 0 && p->i00 != 0 && p->i18 != 0 && p->i0c != 0) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00510a90
void FUN_00510a90(Unk510a90S *s, WORLDINFO_s *wi) {
  nuvec_s *v30;
  if (s == 0)
    return;
  if (s->p8 == 0)
    return;
  if (s->p10 == 0)
    return;
  if (s->p14 == 0)
    return;
  if (s->p24 == 0)
    return;
  if (s->p20 == 0)
    return;
  if (s->p1c == 0)
    return;
  if (s->p0 == 0)
    return;
  if (s->p18 == 0)
    return;
  if (s->pc == 0)
    return;
  if (s->p10->f28 == 2.0f && s->p14->f28 == 1.0f)
    s->p8->flags &= 0xff7fffff;
  if (s->p10->f28 == 2.0f && s->p14->f28 == 0.0f)
    s->p8->flags |= 0x800000;
  if (s->p10->f28 == 3.0f)
    GizmoSetVisibility(wi->gizmoSys2b0c, s->p24, 0, 1);
  if (s->p10->f28 == 1.0f && (s->p8->flags & 1) == 0) {
    s->p8->flags |= 0x10000;
    GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)s->p8, 1);
    GizmoSetVisibility(wi->gizmoSys2b0c, s->p24, 1, 1);
    s->p10->f28 = 2.0f;
  }
  if (s->p1c->b257 != 0)
    s->p18->f28 = 1.0f;
  if (s->p18->f28 == 0.0f) {
    s->p0->v10 = s->p1c->vbc8;
    s->p0->v10.y = s->p0->v10.y + (f64)0.3f;
    s->p0->w20 = s->p1c->w3e8;
  }
  if (gizaimessagesys != 0 && s->p18->f28 == 1.0f) {
    v30 = &s->pc->v30;
    *v30 = s->p1c->vc08;
    s->pc->angle = s->p1c->angle + 0x8000;
    GizmoBlowupUpdateMatrix((GIZMOBLOWUP_s *)s->pc);
    s->p0->v10 = *v30;
    GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)s->pc, 1);
    s->p18->f28 = 2.0f;
  }
  if ((s->pc->flags & 1) != 0)
    GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)s->pc, 0);
}

// FUNCTION: LEGOBATMAN 0x00510d90
void FUN_00510d90(WORLDINFO_s *wi) {
  if (g_unk009ca264[0] != NULL &&
      ((Unk504850Msg *)g_unk009ca264[0])->value == 0.0f) {
    GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)g_unk009ced8c.p8, 0);
    GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)g_unk009cefbc.p8, 0);
    GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)g_unk009cede8.p8, 0);
    GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)g_unk009ced8c.pc, 0);
    GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)g_unk009cefbc.pc, 0);
    GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)g_unk009cede8.pc, 0);
    GizmoSetVisibility(wi->gizmoSys2b0c, g_unk009ced8c.p24, 0, 1);
    GizmoSetVisibility(wi->gizmoSys2b0c, g_unk009cefbc.p24, 0, 1);
    GizmoSetVisibility(wi->gizmoSys2b0c, g_unk009cede8.p24, 0, 1);
    if (g_unk009cede8.p1c != NULL)
      ((GameObject_s *)g_unk009cede8.p1c)->respawnable = 0;
    if (g_unk009cefbc.p1c != NULL)
      ((GameObject_s *)g_unk009cefbc.p1c)->respawnable = 0;
    if (g_unk009ced8c.p1c != NULL)
      ((GameObject_s *)g_unk009ced8c.p1c)->respawnable = 0;
    ((Unk504850Msg *)g_unk009ca264[0])->value = 1.0f;
  }
  if (g_unk009ca264[2] != NULL &&
      ((Unk504850Msg *)g_unk009ca264[2])->value == 1.0f) {
    Hint_SetComplete(0x1e7);
    ((Unk504850Msg *)g_unk009ca264[2])->value = 2.0f;
  }
  FUN_00510a90(&g_unk009ced8c, wi);
  FUN_00510a90(&g_unk009cefbc, wi);
  FUN_00510a90(&g_unk009cede8, wi);
}

// FUNCTION: LEGOBATMAN 0x00510f40
void Unk_00510f40(void) {}

// FUNCTION: LEGOBATMAN 0x00510f50
i32 FUN_00510f50(void) {
  WORLDINFO_s *wi = WorldInfo_CurrentlyActive();
  for (i32 i = 0; i < 8; i++) {
    GameObject_s *obj = ((GameObject_s **)Player)[i];
    if (obj != NULL && (obj->b1fc & 0x80) &&
        *(u16 *)((u8 *)obj + 0x15b0) == id_CLOWNWALKER) {
      GIZMOBLOWUP_s *blowup = GizmoBlowUp_FindByName(wi, "Truck_blow_up3");
      if (blowup != NULL &&
          NuVecDistSqr((nuvec_s *)((u8 *)blowup + 0x58),
                       &((GameObject_s **)Player)[i]->v80, NULL) < 60.0) {
        return 1;
      }
    }
  }
  return 0;
}
// FUNCTION: LEGOBATMAN 0x00512750
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00512780
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x00512800
static void NuMtxSetTransInline(f32 *m, f32 *v);

// GLOBAL: LEGOBATMAN 0x00aca8a4
extern i32 LEVELCOUNT;

// GLOBAL: LEGOBATMAN 0x00aca894
extern LEVELDATA *LDataList;

typedef struct MENU_s {
  u32 pad0[0x94 / 4];
  f32 draw_x; // 0x94
} MENU;

// GLOBAL: LEGOBATMAN 0x00ab093c
extern i32 Paused;
// GLOBAL: LEGOBATMAN 0x00aca81c
extern i32 PauseMenus_Align;
// GLOBAL: LEGOBATMAN 0x00aca820
extern f32 PauseMenus_X;
// GLOBAL: LEGOBATMAN 0x00ad735c
extern i32 dme_align;
// GLOBAL: LEGOBATMAN 0x00ad7304
extern i32 MenuA;

void _DrawMenuEntryEx(struct menu_s *, char *, u8);

// GLOBAL: LEGOBATMAN 0x00960048
extern i32 lever_gizmotype_id;

// Slot order from the PC vtable at 0x0085d75c (src/batman/unk_004f6ca0.cpp).
struct __declspec(align(16)) VuVec {
  f32 x, y, z, w;
  VuVec() {}
  VuVec(f32 a, f32 b, f32 c, f32 d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
};

struct numtl_s;
struct IDVEC2_s;
class InteractiveDisplay {
public:
  virtual void InitializePerm(char *name, variptr_u *buf, variptr_u *end); // 0
  virtual void InitializeLevel(WORLDINFO_s *world);                        // 1
  virtual void ActivateLevel(WORLDINFO_s *world);                          // 2
  virtual void DumpLevel(WORLDINFO_s *world);                              // 3
  virtual i32 GetDoesLevelLoadRender() const;                              // 4
  virtual const char *GetClassNameA() const;                               // 5
  virtual i32 GetUsesStrobePattern() const;                                // 6
  virtual i32 GetUsesWhiteNoise() const;                                   // 7
  virtual i32 GetUsesInterlacePattern() const;                             // 8
  virtual i32 GetUsesOverlayTexture() const;                               // 9
  virtual void Update(f32 dt);                                             // 10
  virtual void Render();                                                   // 11
  virtual i32 ShouldUpdate() const;                                        // 12
  virtual i32 IsVisible() const;                                           // 13
  virtual i32 RenderWhenPaused() const;                                    // 14
  virtual i32 IsCameraTarget() const;                                      // 15
  virtual i32 IsInteractiveMode() const;                                   // 16
  virtual f32 GetDisplayAspectRatio() const;                               // 17
  virtual void LoadSettings(char *name);                                   // 18

  static void *GetFirstSpecialMaterial(nugscn_s *scene, char *name);
  void RenderWhiteNoise(f32 alpha) const;
  void RenderBackground(u8 r, u8 g, u8 b, numtl_s *mtl);
  void FUN_00512eb0(f32 level, numtl_s *mtl);
  void RenderInterlacePattern();
  void RenderStrobePattern();
  void RenderOverlay();
  void RenderSquare(const VuVec &pos, f32 size, const u32 &colour, numtl_s *mtl,
                    f32 depth) const;
  i32 RenderText(char *str, f32 *pos, f32 lh, i32 p5, u8 p6, u8 p7, u8 p8,
                 u8 p9, u8 wrap, i32 nodraw);
  void RenderRectangle(IDVEC2_s *pos, f32 w, f32 h, u32 *color, numtl_s *mtl,
                       f32 depth) const;
  void Unk005c47e0(IDVEC2_s *pos, IDVEC2_s *size, u32 colour, numtl_s *mtl,
                   f32 depth, i32 z) const;
  void RenderSolidCircle(IDVEC2_s *c, f32 r, i32 segs, void *mtl, u32 colour);
  void *GetCharacterIconMaterial(WORLDINFO_s *world, i32 character,
                                 i32 alt) const;
  void *GetFrameMaterial(WORLDINFO_s *world, i32 index) const;
};

void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);

struct numtl_s;
class DynamicMaterialManager {
public:
  static i32 IsDynamicMaterial(numtl_s *mtl);
  numtl_s *GetMaterial(char const *a, char const *b, int c);
  // GLOBAL: LEGOBATMAN 0x00ad2af8
  static DynamicMaterialManager m_oSingleton;
};

// GLOBAL: LEGOBATMAN 0x00960684
extern i32 g_unk00960684[2];
// GLOBAL: LEGOBATMAN 0x0096068c
extern i32 g_unk0096068c[2];

class SecurityCamera : public InteractiveDisplay {
public:
  static f32 m_noFocusCameraTime;

  enum SecurityCameraType {};
  virtual void ActivateLevel(WORLDINFO_s *world);
  virtual void InitializeLevel(WORLDINFO_s *world);
  virtual void DumpLevel(WORLDINFO_s *world);
  virtual void Update(f32 dt);
  virtual void Render();
  void FUN_00513a40();
  void FUN_00513240();
  static i32 AllowPlayerDropOut();
  static f32 FUN_00512f20();
  static i32 AreVillainLevelsAvailable();
  void InitializePerm(SecurityCameraType type, variptr_u *buffer,
                      variptr_u *buffer_end);

  u8 pad004[0x10 - 0x4];
  char level_name[0x40];      // 0x010
  char transition_name[0x40]; // 0x050
  nuhspecial_s screen;        // 0x090
  u8 pad09c[0x22c - 0x9c];
  f32 depth; // 0x22c
  u8 pad230[0x23c - 0x230];
  char background_name[0x40]; // 0x23c
  char frame_name[0x40];      // 0x27c
  u8 pad2bc[0x340 - 0x2bc];
  ANIMPACKET_s anim340; // 0x340
  ANIMPACKET_s anim388; // 0x388
  u8 *p3d0;             // 0x3d0
  void *p3d4;
  void *p3d8;
  void *p3dc;
  void *p3e0;
  f32 f3e4;     // 0x3e4
  f32 f3e8;     // 0x3e8
  i32 kind;     // 0x3ec, 1 = hologram
  void *mtl3f0; // 0x3f0
  void *mtl3f4; // 0x3f4
  u8 b3f8;      // 0x3f8
  u8 pad3f9[3];
  GIZMO_s *lever; // 0x3fc
  i32 i400;       // 0x400
};

// GLOBAL: LEGOBATMAN 0x00945bf4
f32 SecurityCamera::m_noFocusCameraTime = 1000.0f;

struct VuVector {
  f32 x, y, z, w;
};

struct __declspec(align(16)) VuMtx {
  f32 m[12];
  f32 t[4]; // 0x30

  void SetTranslation(const VuVector &v);
  void FUN_00512c00(const VuVector &v);
  VuMtx FUN_00512c90(const VuMtx &b) const;
  void FUN_00512c30(i32 *rot);
  VuMtx &FUN_00512c50(const VuMtx &b);
  VuMtx &FUN_00512c70(const VuMtx &b);
  void FUN_005133e0();
  void FUN_00516690();
};

// FUNCTION: LEGOBATMAN 0x00512830
static void FUN_00512830(f32 *m, i32 *rot) {
  f32 c0 = NuCosApprox(rot[0]);
  f32 s0 = NuSinApprox(rot[0]);
  f32 c1 = NuCosApprox(rot[1]);
  f32 s1 = NuSinApprox(rot[1]);
  f32 c2 = NuCosApprox(rot[2]);
  f32 s2 = NuSinApprox(rot[2]);
  m[0] = c1 * c2;
  m[1] = c1 * s2;
  m[2] = -s1;
  volatile f32 t7 = m[7];
  f64 s0s1 = s0 * s1;
  m[4] = s0s1 * c2 - c0 * s2;
  m[5] = c0 * c2 + s2 * s0s1;
  m[6] = s0 * c1;
  m[7] = t7;
  volatile f32 t11 = m[11];
  m[8] = c2 * (s1 * c0) + s2 * s0;
  m[9] = s2 * (s1 * c0) - s0 * c2;
  m[10] = c1 * c0;
  m[11] = t11;
}

// FUNCTION: LEGOBATMAN 0x00512980
static __declspec(noinline) void FUN_00512980(f32 *dst, const f32 *src) {
  dst[0] = src[0];
  dst[5] = src[1];
  dst[10] = src[2];
  dst[15] = src[3];
}

// Keeps FUN_00512980 alive and static until its caller is in this file.
void Unk_InlineUser_00512980(f32 *m, const f32 *v) { FUN_00512980(m, v); }

// FUNCTION: LEGOBATMAN 0x005129a0
static void FUN_005129a0(f32 *dst, f32 *a, f32 *b) {
  __declspec(align(16)) f32 t[16];
  t[0] = (a[0] * b[0]) + a[1] * b[4] + a[2] * b[8] + a[3] * b[12];
  t[1] = a[1] * b[5] + a[0] * b[1] + a[2] * b[9] + a[3] * b[13];
  t[2] = a[1] * b[6] + a[0] * b[2] + a[2] * b[10] + a[3] * b[14];
  t[3] = 0.0f;
  t[4] = a[5] * b[4] + b[0] * a[4] + a[6] * b[8] + b[12] * a[7];
  t[5] = a[5] * b[5] + a[4] * b[1] + a[6] * b[9] + b[13] * a[7];
  t[6] = a[5] * b[6] + a[4] * b[2] + a[6] * b[10] + b[14] * a[7];
  t[7] = 0.0f;
  t[8] = a[9] * b[4] + b[0] * a[8] + a[10] * b[8] + a[11] * b[12];
  t[9] = a[9] * b[5] + a[8] * b[1] + a[10] * b[9] + a[11] * b[13];
  t[10] = a[9] * b[6] + a[8] * b[2] + a[10] * b[10] + a[11] * b[14];
  t[11] = 0.0f;
  t[12] = a[13] * b[4] + b[0] * a[12] + a[14] * b[8] + a[15] * b[12];
  t[13] = a[13] * b[5] + a[12] * b[1] + a[14] * b[9] + a[15] * b[13];
  t[14] = a[13] * b[6] + a[12] * b[2] + a[14] * b[10] + a[15] * b[14];
  t[15] = 1.0f;
  NuMtxCopyInline(dst, t);
}

// FUNCTION: LEGOBATMAN 0x00512bd0
void VuMtx::SetTranslation(const VuVector &v) {
  const f32 *src = &v.x;
  for (int i = 0; i < 4; i++) {
    t[i] = src[i];
  }
  t[3] = 1.0f;
}

// FUNCTION: LEGOBATMAN 0x00512c00
void VuMtx::FUN_00512c00(const VuVector &v) {
  m[0] = v.x;
  m[5] = v.y;
  m[10] = v.z;
  t[3] = v.w;
}

// FUNCTION: LEGOBATMAN 0x00512c30
void VuMtx::FUN_00512c30(i32 *rot) { FUN_00512830(m, rot); }

// FUNCTION: LEGOBATMAN 0x00512c50
VuMtx &VuMtx::FUN_00512c50(const VuMtx &b) {
  NuMtxCopyInline(m, (f32 *)b.m);
  return *this;
}

struct Unk00512e70 {
  char pad0[0x27c];
  char name[1];
  void SetName(const char *s);
};

struct numtl_s;
struct Unk00512cf0Mtl {
  char pad0[0x54];
  f32 r;
  f32 g;
  f32 b;
};

static void FUN_005129a0(f32 *dst, f32 *a, f32 *b);

// FUNCTION: LEGOBATMAN 0x00512c70
VuMtx &VuMtx::FUN_00512c70(const VuMtx &b) {
  FUN_005129a0(m, m, (f32 *)b.m);
  return *this;
}

// FUNCTION: LEGOBATMAN 0x00512c90
VuMtx VuMtx::FUN_00512c90(const VuMtx &b) const {
  VuMtx r;
  FUN_005129a0(r.m, (f32 *)m, (f32 *)b.m);
  return r;
}

// FUNCTION: LEGOBATMAN 0x00512cc0
void *Unk_00512cc0(void) {
  return (void *)&DynamicMaterialManager::m_oSingleton;
}

struct SCMTL_s;
extern "C" SCMTL_s *NuSpecialGetMtl(nuhspecial_s *special, int index);

// FUNCTION: LEGOBATMAN 0x00512cd0
SCMTL_s *FUN_00512cd0(nuhspecial_s *special) {
  return NuSpecialGetMtl(special, 0);
}

// FUNCTION: LEGOBATMAN 0x00512cf0
u32 Unk_00512cf0(u8 r, u8 g, u8 b, u8 a, Unk00512cf0Mtl *mtl, i32 flag) {
  i32 dyn = DynamicMaterialManager::IsDynamicMaterial((numtl_s *)mtl);
  if (mtl != 0 && (!dyn || flag != 0)) {
    r = (u8)(i32)(mtl->r * (f32)r);
    g = (u8)(i32)(mtl->g * (f32)g);
    b = (u8)(i32)(mtl->b * (f32)b);
  }
  return ((u32)a << 24) | ((u32)b << 16) | ((u32)g << 8) | r;
}

struct Unk_00512e20_s {
  u8 unk_00[0x90];
  i32 value; // 0x90
  i32 *Get();
};

// FUNCTION: LEGOBATMAN 0x00512e20
i32 *Unk_00512e20_s::Get() { return &value; }

struct Unk00512e30 {
  char pad0[0x50];
  char name[1];
  void SetNameOnce(const char *s);
};

// FUNCTION: LEGOBATMAN 0x00512e30
void Unk00512e30::SetNameOnce(const char *s) {
  if (name[0] == 0)
    NuStrCpy(name, s);
}

struct Unk00512e50 {
  char pad0[0x23c];
  char name[1];
  void SetName(const char *s);
};

// FUNCTION: LEGOBATMAN 0x00512e50
void Unk00512e50::SetName(const char *s) { NuStrCpy(name, s); }

// FUNCTION: LEGOBATMAN 0x00512e70
void Unk00512e70::SetName(const char *s) { NuStrCpy(name, s); }

struct Unk00513130Chars {
  char pad0[0x18];
  char *items;
  i16 *map;
};
struct Unk00513130 {
  char pad0[0x340];
  char arr340[2][0x48];
  i32 *ids;
  char *a[2];
  char *b[2];
  void Update(f32 x);
};
struct APICHARSYS_s;
// GLOBAL: LEGOBATMAN 0x00a94740
extern APICHARSYS_s *apicharsys;
struct CHARACTERDATA;
// GLOBAL: LEGOBATMAN 0x00acb81c
extern CHARACTERDATA *CDataList;
extern f32 FRAMETIME;
void UpdateAnimPacket(struct CHARACTER_MODEL_LAYERS *model,
                      ANIMPACKET_s *packet, f32 frame_step, f32 movement_speed,
                      f32 blend_step, f32 backwards_multiplier);

struct Unk_00512e90_s {
  u8 unk_00[0x22c];
  f32 value; // 0x22c
  f32 Get();
};

// FUNCTION: LEGOBATMAN 0x00512e90
f32 Unk_00512e90_s::Get() { return value; }

struct Unk_00512ea0_s {
  u8 unk_00[0x120];
  i32 value; // 0x120
  i32 *Get();
};

// FUNCTION: LEGOBATMAN 0x00512ea0
i32 *Unk_00512ea0_s::Get() { return &value; }

// FUNCTION: LEGOBATMAN 0x00512eb0
void InteractiveDisplay::FUN_00512eb0(f32 level, numtl_s *mtl) {
  u8 c = (u8)(level * 128.0);
  RenderBackground(c, c, c, mtl);
}

struct Unk_00512f10_s {
  u8 unk_00[0x334];
  f32 value; // 0x334
  void Set(f32 v);
};

// FUNCTION: LEGOBATMAN 0x00512f10
void Unk_00512f10_s::Set(f32 v) { value = v; }

// GLOBAL: LEGOBATMAN 0x00969630
extern "C" struct numtx_s vumtx_identity;

class HiresTextureManager {
public:
  i32 GetTexture_Internal(char *name, WORLDINFO_s *world);
  static HiresTextureManager *FUN_00512f70();

  // GLOBAL: LEGOBATMAN 0x00ad2d78
  static HiresTextureManager m_oSingleton;
};

struct SCMTL_s {
  u8 pad0[0x40];
  u32 flags; // 0x40
  u8 pad44[0x54 - 0x44];
  struct {
    f32 x, y, z;
  } v54; // 0x54
  u8 pad60[0x70 - 0x60];
  f32 f70; // 0x70
  u16 tid; // 0x74
  u8 pad76[0xb8 - 0x76];
  u16 tid_b8; // 0xb8
};

void NuMtlUpdate(numtl_s *mtl);

class InteractiveDisplay;

class InteractiveDisplayManager {
public:
  static InteractiveDisplay *GetTransitioningDisplay();
  static InteractiveDisplay *GetCameraTarget();
  static i32 NumDisplaysOfClassRegistered(char const *name);
  static InteractiveDisplay *GetDisplayOfClass(char const *name, i32 index);

  u8 pad00[0x54];
  i32 i54; // 0x54
  static InteractiveDisplayManager m_oSingleton;
};

i32 Episode_CountOpenAreas(i32 episode, i32 area);

// FUNCTION: LEGOBATMAN 0x00512f20
f32 SecurityCamera::FUN_00512f20() { return m_noFocusCameraTime; }

struct Unk_00512f30_s {
  u8 unk_00[0x3d4];
  i32 i3d4;
  i32 i3d8;
  i32 i3dc;
  i32 i3e0;
  i32 AllSet();
};

// FUNCTION: LEGOBATMAN 0x00512f30
i32 Unk_00512f30_s::AllSet() {
  if (i3d4 != 0 && i3d8 != 0 && i3dc != 0 && i3e0 != 0) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00512f70
HiresTextureManager *HiresTextureManager::FUN_00512f70() {
  return &m_oSingleton;
}

// FUNCTION: LEGOBATMAN 0x00512f80
i32 SecurityCamera::AllowPlayerDropOut() {
  if (WORLD != NULL && NuStrIStr((char *)WORLD, "batcave_a")) {
    if (m_noFocusCameraTime < 5.0f)
      return 0;
    if (InteractiveDisplayManager::GetTransitioningDisplay() != NULL)
      return 0;
    return InteractiveDisplayManager::GetCameraTarget() == NULL;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00512fe0
void SecurityCamera::ActivateLevel(WORLDINFO_s *world) {
  if (NuStrICmp((char *)world, level_name) == 0) {
    lever = GizmoFindByName(WORLD->gizmoSys2b0c, lever_gizmotype_id,
                            kind == 1 ? "hologram_lever" : "projectorLever");
    lever = (lever != NULL && ((u8 *)lever)[6] == lever_gizmotype_id) ? lever
                                                                      : NULL;
  }
}

// FUNCTION: LEGOBATMAN 0x00513070
void SecurityCamera::DumpLevel(WORLDINFO_s *world) {
  InteractiveDisplay::DumpLevel(world);
  if (NuStrICmp((char *)world, level_name) == 0) {
    if (mtl3f4 != NULL) {
      ((SCMTL_s *)mtl3f4)->tid = 0;
      NuMtlUpdate((numtl_s *)mtl3f4);
    }
    lever = NULL;
    m_noFocusCameraTime = 1000.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x005130e0
i32 SecurityCamera::AreVillainLevelsAvailable() {
  if (Episode_CountOpenAreas(3, -1))
    return 1;
  if (Episode_CountOpenAreas(4, -1))
    return 1;
  return Episode_CountOpenAreas(5, -1) != 0;
}

// FUNCTION: LEGOBATMAN 0x00513130
void Unk00513130::Update(f32 x) {
  for (i32 i = 0; i < 2; i++) {
    a[i] = 0;
    b[i] = 0;
    if (ids != 0) {
      i32 id = ids[i];
      if (id >= 0) {
        i16 s = ((Unk00513130Chars *)apicharsys)->map[id];
        if (s >= 0) {
          char *item = ((Unk00513130Chars *)apicharsys)->items + s * 0x6c;
          a[i] = item;
          b[i] = (char *)CDataList + id * 0x48;
          if (a[i] != 0 && b[i] != 0) {
            UpdateAnimPacket((struct CHARACTER_MODEL_LAYERS *)a[i],
                             (ANIMPACKET_s *)arr340[i], FRAMETIME * 30.0, 0.0f,
                             x, 0.0f);
          }
        }
      }
    }
  }
}

struct SHOPMENU_s {
  void Init(WORLDINFO_s *world, i32 n, i32 value);
  void SetIcon(i32 index, void *icon) { icons[index] = icon; }
  void ResetScroll() {
    f1c = 1.0f;
    f8 = 0.0f;
  }

  void **icons; // 0x00
  i32 count;    // 0x04
  f32 f8;       // 0x08
  u32 padc;
  f32 *sizes; // 0x10, per icon
  u32 pad14;
  f32 f18;      // 0x18
  f32 f1c;      // 0x1c
  i32 selected; // 0x20
  u32 pad24;
};

void NuGScnRemove(nugscn_s *scene);

class ShopComputer : public InteractiveDisplay {
public:
  static i32 IsAnyMenuChanging();
  i32 IsMenuChanging();
  void RenderWhiteNoise() const;
  void InitializePerm(char *name, variptr_u *buf, variptr_u *end);
  void InitializeLevel(WORLDINFO_s *world);
  void ActivateLevel(WORLDINFO_s *world);
  void DumpLevel(WORLDINFO_s *world);
  static void parse_reversedirection(struct nufpar_s *fp);
  static void parse_levelpath(struct nufpar_s *fp);
  static void parse_bgimagefilename(struct nufpar_s *fp);
  static void parse_overlayimagefilename(struct nufpar_s *fp);
  static void parse_specialobjectname(struct nufpar_s *fp);
  static void parse_villainmode(struct nufpar_s *fp);
  void LoadSettings(char *name);
  i32 FUN_00515200(i32 a, char *s, i32 f);
  void FUN_00516e90(i32 score, f32 x, f32 y, f32 scale, f32 spacing, f32 alpha);
  void Update(f32 dt);
  void FUN_00515540();
  void FUN_005155a0(char *s, f32 *pos, f32 scale, u8 sel);
  void Render();
  void FUN_00517290();
  void FUN_00517ba0();
  void FUN_00517c00();
  void FUN_00515860();
  void FUN_005160a0();
  void FUN_00515dd0();

  u8 pad4[0x10 - 4];
  char level_name[0x40];      // 0x010
  char transition_name[0x40]; // 0x050
  u8 pad090[0x22c - 0x90];
  f32 depth;             // 0x22c
  i32 reverse_direction; // 0x230
  u8 pad234[0x23c - 0x234];
  char bg_name[0x40];      // 0x23c
  char overlay_name[0x40]; // 0x27c
  u8 pad2bc[0x340 - 0x2bc];
  i32 villain_mode; // 0x340
  i32 i344;         // 0x344
  u8 pad348[0x37c - 0x348];
  f32 f37c;                // 0x37c
  f32 f380;                // 0x380
  void *mtl384;            // 0x384
  nugscn_s *icons_scene;   // 0x388
  SHOPMENU_s menu_data[7]; // 0x38c
  SHOPMENU_s *menu;        // 0x4a4
  f32 f4a8;                // 0x4a8
  u8 pad4ac[0x4b0 - 0x4ac];
  f32 f4b0; // 0x4b0
  f32 f4b4; // 0x4b4
  i32 i4b8; // 0x4b8
  i32 i4bc; // 0x4bc
  i32 i4c0; // 0x4c0
  i32 i4c4; // 0x4c4
  i32 i4c8; // 0x4c8
  f32 f4cc; // 0x4cc
  u8 pad4d0[4];
  f32 f4d4;         // 0x4d4
  f32 white_noise;  // 0x4d8
  f32 f4dc[6];      // 0x4dc
  SCMTL_s *mtls[9]; // 0x4f4
  SCMTL_s *mtl518;  // 0x518
  SCMTL_s *mtl51c;  // 0x51c
};

extern "C" i32 NuMtlSetCurrentRenderPlane(i32 render_plane);

i32 Unk004e8d00(i32 menu, WORLDINFO_s *world); // entries in a shop menu
// GLOBAL: LEGOBATMAN 0x009631a8
extern i32 g_unk009631a8;

// GLOBAL: LEGOBATMAN 0x00945ce4
extern char *g_shopIconNames[7];

struct IDProj {
  void Unk005c40b0(f32 *out, f32 *in);
};

extern char **TTab;
// GLOBAL: LEGOBATMAN 0x009cd704
extern i16 g_unk009cd704;
u32 Unk_00512cf0(u8 r, u8 g, u8 b, u8 a, struct Unk00512cf0Mtl *mtl, i32 flag);

// GLOBAL: LEGOBATMAN 0x00945ca0
extern f32 g_unk00945ca0;
// GLOBAL: LEGOBATMAN 0x00945ca4
extern f32 g_unk00945ca4;
// GLOBAL: LEGOBATMAN 0x00945ca8
extern f32 g_unk00945ca8;

// FUNCTION: LEGOBATMAN 0x00513240
void SecurityCamera::FUN_00513240() {
  VuVec pos;
  f32 d;
  pos.x = g_unk00945ca0 * 0.5;
  pos.y = g_unk00945ca4 * 0.5;
  pos.z = 0.5 * g_unk00945ca8;
  Unk00512cf0Mtl *mtl = *(Unk00512cf0Mtl **)((char *)this + 0x3f0);
  u32 color = Unk_00512cf0(0, 0x80, 0, 0x40, mtl, 0);
  d = depth;
  RenderRectangle((IDVEC2_s *)&pos, GetDisplayAspectRatio(), 1.0f, &color,
                  *(numtl_s **)((char *)this + 0x3f0), d);
}

// FUNCTION: LEGOBATMAN 0x005133e0
void VuMtx::FUN_005133e0() { NuMtxCopyInline(m, ((f32 *)&vumtx_identity)); }

// FUNCTION: LEGOBATMAN 0x005133f0
void *FUN_005133f0(const char *a, const char *b, int c) {
  return DynamicMaterialManager::m_oSingleton.GetMaterial(a, b, c);
}

// FUNCTION: LEGOBATMAN 0x00513410
i32 FUN_00513410(char *name, WORLDINFO_s *world) {
  return HiresTextureManager::m_oSingleton.GetTexture_Internal(name, world);
}

// FUNCTION: LEGOBATMAN 0x00513430
void SecurityCamera::InitializePerm(SecurityCameraType type, variptr_u *buffer,
                                    variptr_u *buffer_end) {
  kind = type;
  NuStrCpy(level_name, "levels\\batcave\\batcave_a");
  if (kind == 1) {
    NuStrCpy(background_name,
             "Stuff\\interactivedisplay\\securitycamera\\bg_seevillains");
    NuStrCpy(frame_name, "Stuff\\interactivedisplay\\frames\\frame_hero");
    if (transition_name[0] == 0)
      NuStrCpy(transition_name, "transition_monitor1");
    p3d0 = ((u8 *)g_unk0096068c);
  } else {
    NuStrCpy(background_name,
             "Stuff\\interactivedisplay\\securitycamera\\bg_seeheroes");
    NuStrCpy(frame_name, "Stuff\\interactivedisplay\\frames\\frame_villain");
    if (transition_name[0] == 0)
      NuStrCpy(transition_name, "transition_monitor2");
    p3d0 = ((u8 *)g_unk00960684);
  }
  mtl3f4 = DynamicMaterialManager::m_oSingleton.GetMaterial(
      "Stuff\\interactivedisplay\\securitycamera\\icon_play", level_name, 4);
  mtl3f0 =
      DynamicMaterialManager::m_oSingleton.GetMaterial(NULL, level_name, 3);
  InteractiveDisplay::InitializePerm("", buffer, buffer_end);
  b3f8 = 0;
  lever = NULL;
}

// FUNCTION: LEGOBATMAN 0x00513580
void SecurityCamera::InitializeLevel(WORLDINFO_s *world) {
  InteractiveDisplay::InitializeLevel(world);
  if (NuStrICmp((char *)world, level_name) == 0) {
    SCMTL_s *mtl = NuSpecialGetMtl(&screen, 0);
    if (mtl != NULL) {
      mtl->flags |= 0xc000;
      NuMtlUpdate((numtl_s *)mtl);
    }
    if (mtl3f4 != NULL) {
      ((SCMTL_s *)mtl3f4)->tid =
          HiresTextureManager::m_oSingleton.GetTexture_Internal(
              "Stuff\\interactivedisplay\\securitycamera\\icon_play", world);
      NuMtlUpdate((numtl_s *)mtl3f4);
    }
    ResetAnimPacket(&anim340, 1);
    ResetAnimPacket(&anim388, 1);
    f3e4 = f3e8 = 1.0f;
    b3f8 = 0;
    lever = NULL;
    m_noFocusCameraTime = 1000.0f;
    i400 = 0;
  }
}

// GLOBAL: LEGOBATMAN 0x009cf698
extern i32 g_unk009cf698;
nuvec_s *NuSpecialGetPos(nuhspecial_s *sp);
void GameAudio_PlaySfx(i32 sfx, void *position, i32 flags, i32 volume);

struct GAMESAVE_s;
// GLOBAL: LEGOBATMAN 0x009c59cc
extern GAMESAVE_s *Game_;
// GLOBAL: LEGOBATMAN 0x009cf574
extern i32 g_unk009cf574;
// GLOBAL: LEGOBATMAN 0x009cf578
extern i32 g_unk009cf578[2];
f32 SeekValF(f32 current, f32 target, f32 rate);
void GizmoActivate(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo, i32 active, i32 b);

// FUNCTION: LEGOBATMAN 0x00513690
void SecurityCamera::Update(f32 dt) {
  m_noFocusCameraTime = m_noFocusCameraTime + dt;
  i32 on = kind == 2 || (kind == 1 && AreVillainLevelsAvailable() != 0);
  i32 full = p3d4 && p3d8 && p3dc && p3e0;
  i32 old = i400;
  if (old == 2 && !(f3e8 > (f64)0.99f) && i400 == old) {
  } else {
    if (on && full)
      i400 = 3;
    else if (!on)
      i400 = 0;
    else
      i400 = 1;
  }
  if (i400 == 3 && old == 1)
    i400 = 2;
  f32 target = 1.0f;
  switch (i400) {
  case 0:
  case 2:
    target = 1.0f;
    break;
  case 1:
    target = 0.5f;
    break;
  case 3:
    if (g_unk009cf574 != 0)
      target = 1.0f;
    else
      target = 0.2f;
    break;
  }
  f32 rate;
  if (target > f3e8)
    rate = 110.0f;
  else
    rate = 50.0f;
  f32 v = SeekValF(f3e8, target, rate * dt);
  f3e8 = v;
  f3e4 = v;
  *(f32 *)((char *)this + 0x334) = v;
  i32 idx = kind != 1;
  if (g_unk009cf578[idx] == 1) {
    g_unk009cf578[idx] = 2;
    GameAudio_PlaySfx(0xc3, NuSpecialGetPos(&screen), 0, 0);
  }
  ((InteractiveDisplay *)this)->InteractiveDisplay::Update(dt);
  ((Unk00513130 *)this)->Update(dt);
  f32 flick =
      ((i32)(*(f32 *)((char *)Game_ + 0x7be4) * 2.0f)) % 3 != 0 ? 1.0f : 0.0f;
  f32 level = (f32)((f64)b3f8 / (f64)51.2f);
  f32 fade = (f32)(dt * 575.0);
  b3f8 = (u8)(SeekValF(level, flick, fade) * (f64)0.4f * 128.0);
  if (lever != NULL) {
    char *data = *(char **)lever;
    i32 want = i400 == 3;
    if (data != NULL) {
      if (!want) {
        if (*(u8 *)(data + 0x94) & 0x80)
          goto activate;
        return;
      }
      if (!(*(u8 *)(data + 0x94) & 0x80)) {
      activate:
        GizmoActivate(WORLD->gizmoSys2b0c, lever, want, 1);
      }
    }
  }
}

extern f32 g_unk0085f574[2];
extern i32 g_unk0085f558[6];
i32 GameDrawCharacterModel(char *model, void *animation, numtx_s *matrix,
                           numtx_s *secondary, numtx_s *reflection,
                           numtx_s *auxiliary, char *object, u32 flags,
                           void *character_data);

// FUNCTION: LEGOBATMAN 0x00514080
void SecurityCamera::Render() {
  char *base = (char *)this;
  if (*(i32 *)(base + 0x400) == 3) {
    depth = -0.95f;
    RenderBackground(0x80, 0x80, 0x80, 0);
    depth = -0.5f;
    FUN_00513a40();
    depth = 0.0f;
    FUN_00513240();
    depth += 0.05f;
    static VuVec vs(0.5f, 0.8f, 0.0f, 1.0f);
    if (*(u8 *)(base + 0x3f8) != 0) {
      u32 c = Unk_00512cf0(0xff, 0xff, 0xff, *(u8 *)(base + 0x3f8),
                           *(Unk00512cf0Mtl **)(base + 0x3f4), 0);
      RenderSquare(vs, 0.1f, c, *(numtl_s **)(base + 0x3f4), depth);
    }
  } else {
    depth = 0.0f;
    depth += 0.05f;
    RenderBackground(0x2a, 0x2a, 0x2a, 0);
    i32 st = *(i32 *)(base + 0x400);
    if (st == 1 || st == 2) {
      static VuVec vt(0.5f, 0.66667f, 0.0f, 1.0f);
      depth = 0.5f;
      RenderText(TTab[g_unk009cd704], &vt.x, 0.15f, 0, 0x80, 0x80, 0x80, 0x80,
                 0, 0);
    }
  }
  depth += 0.05f;
  InteractiveDisplay::RenderWhiteNoise(*(f32 *)(base + 0x3e4));
  depth += 0.05f;
  RenderInterlacePattern();
  depth += 0.05f;
  RenderStrobePattern();
  depth += 0.05f;
  RenderOverlay();
}

i32 NuFParGetWord(NUFPAR *parser);
NUFPAR *NuFParCreate(char *filename);
i32 NuFParPushCom(NUFPAR *parser, void *commands);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
static void Unk_00514330(...); // empty in the release build

// GLOBAL: LEGOBATMAN 0x009cf618
extern ShopComputer *g_unk009cf618; // the shop computer being parsed
typedef struct nufpcomjmp_s {
  char *name;
  void (*fn)(NUFPAR *parser);
} nufpcomjmp_s;

extern nufpcomjmp_s g_unk00945d00[]; // ShopComputer keyword table

// FUNCTION: LEGOBATMAN 0x00514330
static void Unk_00514330(...) {}

// FUNCTION: LEGOBATMAN 0x00514bd0
void ShopComputer::InitializeLevel(WORLDINFO_s *world) {
  InteractiveDisplay::InitializeLevel(world);
  if (NuStrICmp((char *)world, level_name) == 0) {
    menu_data[0].Init(world, 6, 0);
    i32 plane = NuMtlSetCurrentRenderPlane(3);
    icons_scene = NuGScnRead(
        &world->buf104, world->bufEnd108,
        "stuff\\interactivedisplay\\shopcomputer\\icons\\computer_icons.gsc");
    NuMtlSetCurrentRenderPlane(plane);
    if (icons_scene != NULL) {
      for (i32 i = 0; g_shopIconNames[i] != NULL; i++)
        menu_data[0].icons[i] = InteractiveDisplay::GetFirstSpecialMaterial(
            icons_scene, g_shopIconNames[i]);
    }
    f4d4 = 0.0f;
    i4c8 = 0;
    f4cc = 0.0f;
    menu = menu_data;
    for (i32 j = 0; j < 6; j++)
      f4dc[j] = 1.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x00514d10
void ShopComputer::ActivateLevel(WORLDINFO_s *world) {
  if (NuStrICmp((char *)world, level_name) == 0 && i4c8++ == 0) {
    menu_data[1].Init(world, Unk004e8d00(0, world), 0);
    menu_data[2].Init(world, Unk004e8d00(1, world), 0);
    menu_data[3].Init(world, Unk004e8d00(2, world), 0);
    menu_data[4].Init(world, 0, 0);
    menu_data[5].Init(world, Unk004e8d00(4, world), 0);
    menu_data[6].Init(world, Unk004e8d00(5, world), 0);
    for (i32 i = 0; i < 6; i++) {
      for (i32 j = 0; j < Unk004e8d00(i, world); j++) {
        char name[32];
        NuSPrintf(name, "%s_%i", g_shopIconNames[i], j);
        void *icon =
            InteractiveDisplay::GetFirstSpecialMaterial(icons_scene, name);
        if (icon == NULL)
          icon = menu_data[0].icons[i];
        menu_data[i + 1].SetIcon(j, icon);
        menu_data[i + 1].ResetScroll();
      }
    }
    SCMTL_s *frame = (SCMTL_s *)GetFrameMaterial(world, g_unk009631a8);
    if (frame != NULL) {
      mtl51c->tid = frame->tid_b8;
      mtl518->tid = mtl51c->tid;
      mtl51c->v54 = frame->v54;
      mtl518->v54 = mtl51c->v54;
      mtl51c->f70 = frame->f70;
      mtl518->f70 = mtl51c->f70;
      NuMtlUpdate((numtl_s *)mtl518);
      NuMtlUpdate((numtl_s *)mtl51c);
    }
    f4d4 = 0.0f;
    i344 = 0;
    f4cc = 0.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x00515010
void ShopComputer::DumpLevel(WORLDINFO_s *world) {
  InteractiveDisplay::DumpLevel(world);
  if (NuStrICmp((char *)world, level_name) == 0) {
    if (icons_scene != NULL) {
      NuGScnRemove(icons_scene);
      icons_scene = NULL;
    }
    if (mtl518 != NULL) {
      mtl518->tid = 0;
      NuMtlUpdate((numtl_s *)mtl518);
    }
    if (mtl51c != NULL) {
      mtl51c->tid = 0;
      NuMtlUpdate((numtl_s *)mtl51c);
    }
    for (i32 i = 0; i < 9; i++) {
      mtls[i]->tid = 0;
      NuMtlUpdate((numtl_s *)mtls[i]);
    }
    i4c8 = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x005150f0
i32 ShopComputer::IsMenuChanging() {
  if (!IsInteractiveMode()) {
    return 0;
  } else if (menu == NULL) {
    return 0;
  } else if (menu->f1c < 0.001f && menu->f8 > (f64)0.999f) {
    return 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00515150
i32 ShopComputer::IsAnyMenuChanging() {
  i32 count =
      InteractiveDisplayManager::NumDisplaysOfClassRegistered("ShopComputer");
  for (i32 i = 0; i < count; i++) {
    ShopComputer *shop =
        (ShopComputer *)InteractiveDisplayManager::GetDisplayOfClass(
            "ShopComputer", i);
    if (shop != NULL && shop->IsInteractiveMode()) {
      SHOPMENU_s *menu = shop->menu;
      if (menu != NULL && (!(menu->f1c < 0.001f) || !(menu->f8 > (f64)0.999f)))
        return 1;
    }
  }
  return 0;
}

extern i32 *GetUnk009ccca8Ptr(void);
extern i32 *GetUnk009ccc48Ptr(void);

extern f32 g_unk00945d60;
extern f32 g_unk00945d64;
extern f32 g_unk00945d68;
extern f32 g_unk00945df0;
extern f32 g_unk00945df4;
extern f32 g_unk00945df8;

// FUNCTION: LEGOBATMAN 0x00515200
i32 ShopComputer::FUN_00515200(i32 a, char *s, i32 f) {
  f32 depth_f = menu ? menu->f8 : 0.0f;
  f32 alpha_f = depth_f;
  depth_f = depth;
  VuVec off;
  VuVec pos;
  char buf[0x80];
  off.x = g_unk00945d60 * depth_f;
  off.y = g_unk00945d64 * depth_f;
  off.z = depth_f * g_unk00945d68;
  pos.x = g_unk00945df0 + off.x;
  pos.y = g_unk00945df4 + off.y;
  pos.z = g_unk00945df8 + off.z;
  i32 has_a = (a != 0 && NuStrLen((char *)a) != 0) ? 1 : 0;
  i32 has_b = (s != 0 && NuStrLen(s) != 0) ? 1 : 0;
  if (has_a != 0) {
    if (has_b != 0) {
      if (f != 0) {
        NuSPrintf(buf, "%s (%s)", (char *)a, s);
      } else {
        NuSPrintf(buf, "%s", (char *)a);
        RenderText(buf, &pos.x, 0.05f, 0, 0x80, 0x80, 0x80,
                   (i32)(alpha_f * 128.0), 0, 0);
        NuSPrintf(buf, "%s", s);
        pos.y = pos.y + (f64)0.05f;
        RenderText(buf, &pos.x, 0.05f, 0, 0x80, 0x80, 0x80,
                   (i32)(alpha_f * 128.0), 0, 0);
        return 1;
      }
    } else {
      NuSPrintf(buf, "%s", (char *)a);
    }
    RenderText(buf, &pos.x, 0.05f, 0, 0x80, 0x80, 0x80, (i32)(alpha_f * 128.0),
               0, 0);
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00515540
void ShopComputer::FUN_00515540() {
  i32 a = (i32)GetUnk009ccca8Ptr();
  char *s = (char *)GetUnk009ccc48Ptr();
  if (s && NuStrLen(s)) {
    FUN_00515200(a, s, 0);
    return;
  }
  FUN_00515200(a, 0, 1);
}

// GLOBAL: LEGOBATMAN 0x00945e3c
extern f32 g_unk00945e3c;
// GLOBAL: LEGOBATMAN 0x00945d40
extern f32 g_unk00945d40;
// GLOBAL: LEGOBATMAN 0x00945d44
extern f32 g_unk00945d44;
// GLOBAL: LEGOBATMAN 0x00945d48
extern f32 g_unk00945d48;
// GLOBAL: LEGOBATMAN 0x00936e6c
extern char *g_unk00936e6c[5];

// FUNCTION: LEGOBATMAN 0x005155a0
void ShopComputer::FUN_005155a0(char *s, f32 *pos, f32 scale, u8 sel) {
  VuVec p;
  VuVec off;
  if (s == 0)
    return;
  union {
    u32 w;
    u8 b;
  } col;
  col.b = (u8)(i32)(*(f32 *)((char *)this + 0x434) * 128.0);
  char ch[2];
  ch[0] = 0;
  ch[1] = 0;
  i32 len = NuStrLen(s);
  u32 i = 0;
  f32 sc = (f32)(len - 1) * scale * g_unk00945e3c;
  sc = sc * 0.5;

  off.x = sc * g_unk00945d40;
  off.y = g_unk00945d44 * sc;
  off.z = sc * g_unk00945d48;
  p.x = pos[0] - off.x;
  p.y = pos[1] - off.y;
  p.z = pos[2] - off.z;
  if (0 < len) {
    do {
      ch[0] = s[i];
      RenderText(ch, &p.x, scale * f4dc[i], 0, 0x80, 0x80, 0x80, col.w, 0, 0);
      if (i == sel) {
        f32 ls = scale * (f64)0.6f;
        f64 d = (f64)1.1f * ls;
        VuVec label = p;
        label.y = p.y - d;
        RenderText(g_unk00936e6c[0], &label.x, ls, 0, 0x80, 0x80, 0x80, col.w,
                   0, 0);
        label.y = (f64)1.2f * ls + d + label.y;
        RenderText(g_unk00936e6c[1], &label.x, ls, 0, 0x80, 0x80, 0x80, col.w,
                   0, 0);
      }
      i++;
      p.x = p.x + scale * g_unk00945e3c;
    } while ((i32)i < len);
  }
}

extern u8 g_unk00945e40[8];

// GLOBAL: LEGOBATMAN 0x009363e0
extern i16 id_TWOFACE;
struct Unk00515dd0Col {
  u32 r, g, b;
};
// GLOBAL: LEGOBATMAN 0x0085f688
extern Unk00515dd0Col g_unk0085f688;
struct Unk00515dd0Mtl {
  char pad0[0x54];
  Unk00515dd0Col col;
  char pad60[0x70 - 0x60];
  f32 f70;
  i16 s74;
};
struct Unk00515dd0Icon {
  char pad0[0x70];
  f32 f70;
  i16 s74;
  char pad76[0xb8 - 0x76];
  i32 fb8;
};

static __forceinline u8 Unk00515dd0Byte(f32 f) { return (u8)(i32)(f * 128.0); }

// FUNCTION: LEGOBATMAN 0x00515dd0
void ShopComputer::FUN_00515dd0() {
  char *base = (char *)this;
  Unk00515dd0Icon *icon =
      (Unk00515dd0Icon *)GetCharacterIconMaterial(WORLD, id_TWOFACE, 0);
  if (icon != 0) {
    i32 id = icon->fb8;
    if (id != (*(Unk00515dd0Mtl **)(base + 0x4f4))->s74) {
      (*(Unk00515dd0Mtl **)(base + 0x4f4))->s74 = (i16)id;
      (*(Unk00515dd0Mtl **)(base + 0x4f4))->col = g_unk0085f688;
      (*(Unk00515dd0Mtl **)(base + 0x4f4))->f70 = icon->f70;
      NuMtlUpdate((numtl_s *)(*(SCMTL_s **)(base + 0x4f4)));
    }
  }
  u8 bg = Unk00515dd0Byte(0.0f);
  RenderBackground(bg, bg, bg, 0);
  static VuVec vs(0.5f, 0.75f, depth, 1.0f);
  depth += 0.05f;
  RenderText(base + 0x4b8, &vs.x, 0.075f, 0, 0x80, 0x80, 0x80, 0x80, 0, 0);
  static VuVec vq(0.5f, 0.45f, 0.0f, 1.0f);
  i32 col =
      Unk_00512cf0(0, 0xff, 0, 0x80, *(Unk00512cf0Mtl **)(base + 0x518), 1);
  RenderSquare(vq, 0.5f, col, *(numtl_s **)(base + 0x518), depth);
  depth += 0.05f;
  col = Unk_00512cf0(0xff, 0xff, 0xff, 0x80, *(Unk00512cf0Mtl **)(base + 0x4f4),
                     1);
  RenderSquare(vq, 0.5f, col, *(numtl_s **)(base + 0x4f4), depth);
}

// FUNCTION: LEGOBATMAN 0x00513a40
void SecurityCamera::FUN_00513a40() {
  static VuVec pos[2] = {VuVec(0.35f, 0.775f, 0.0f, 1.0f),
                         VuVec(0.65f, 0.74f, 0.0f, 1.0f)};
  char *base = (char *)this;
  for (i32 k = 0; k < 2; k++) {
    void **q = &((void **)(base + 0x3dc))[k];
    if (q[-2] == 0 || q[0] == 0)
      continue;
    VuVec a = pos[k];
    a.z = depth;
    VuVec out;
    ((IDProj *)this)->Unk005c40b0(&out.x, &a.x);
    VuMtx m1;
    m1.FUN_00512c50(*(VuMtx *)((f32 *)&vumtx_identity));
    struct Rot {
      i32 x, y, z;
    };
    Rot rot = ((Rot *)g_unk0085f558)[k];
    rot.y += 0x8000;
    m1.FUN_00512c30(&rot.x);
    VuVec s(g_unk0085f574[k], g_unk0085f574[k], g_unk0085f574[k], 1.0f);
    VuMtx m2;
    m2.FUN_00512c50(*(VuMtx *)((f32 *)&vumtx_identity));
    m2.FUN_00512c00(*(VuVector *)&s);
    m1.FUN_00512c50(m2.FUN_00512c90(m1));
    static VuVec sc(1.0f, 1.0f, 0.1f, 1.0f);
    m2.FUN_00512c50(*(VuMtx *)((f32 *)&vumtx_identity));
    m2.FUN_00512c00(*(VuVector *)&sc);
    m1.FUN_00512c70(m2);
    m1.FUN_00512c70(*(VuMtx *)(base + 0x120));
    m1.t[0] = out.x;
    m1.t[1] = out.y;
    m1.t[2] = out.z;
    m1.t[3] = 1.0f;
    char *anim = base + 0x340 + k * 0x48;
    GameDrawCharacterModel((char *)q[-2], anim, (numtx_s *)m1.m, 0, 0, 0, 0,
                           *(i32 *)(*(char **)((char *)q[0] + 0x24) + 0x158),
                           q[0]);
  }
}

// FUNCTION: LEGOBATMAN 0x00515860
void ShopComputer::FUN_00515860() {
  static VuVec lo(0.275f, 0.2f, 0.0f, 0.0f);
  static VuVec hi(0.75f, 0.8f, 0.0f, 0.0f);
  VuVec d;
  f32 right = hi.x;
  d.x = right - lo.x;
  d.y = hi.y - lo.y;
  f32 step = (f32)(d.y / 6.0);
  for (i32 i = 0; i < 6; i++) {
    VuVec v40 = lo;
    v40.y += (f32)i * step;
    VuVec v30 = v40;
    v30.y = (f32)((f32)(v30.y + step) - (f64)0.01f);
    v30.x = ((f32 *)((char *)this + 0x348))[i] * d.x + v30.x;
    f32 z = depth;
    Unk005c47e0((IDVEC2_s *)&v40, (IDVEC2_s *)&v30,
                Unk_00512cf0(g_unk00945e40[7], g_unk00945e40[4],
                             g_unk00945e40[5], (u8)(g_unk00945e40[6] * f380),
                             (Unk00512cf0Mtl *)mtl384, 0),
                (numtl_s *)mtl384, z, 0);
  }
  VuVec v50 = lo;
  v50.y = (f32)((f37c + 0.5) * step + lo.y);
  v50.x = (f32)(v50.x - (f64)0.03f);
  f32 al = g_unk00945e40[2];
  RenderSolidCircle((IDVEC2_s *)&v50, 0.02f, 0x10, mtl384,
                    Unk_00512cf0(g_unk00945e40[3], g_unk00945e40[1],
                                 g_unk00945e40[0], (u8)(al * f380),
                                 (Unk00512cf0Mtl *)mtl384, 0));
}

static __forceinline f32 Unk005160a0Sin(f64 t) {
  t *= -32768.0;
  return NuSinApprox(0x4000 - (i32)t);
}

// FUNCTION: LEGOBATMAN 0x005160a0
void ShopComputer::FUN_005160a0() {
  char *base = (char *)this;
  f32 out;
  *(f32 *)(base + 0x4d8) = 0.0f;
  if (villain_mode == 0)
    return;
  if (!(f4b4 < 3.5)) {
    if (IsInteractiveMode() != 0)
      return;
    if (!(f4b0 < 2.0f))
      return;
  }
  if (f4b4 < 0.6f) {
    out = 1.0f - (Unk005160a0Sin(f4b4 / 0.6f) + 1.0) * 0.5;
  } else if (f4b4 < 2.0f) {
    f64 q = (f4b4 - 0.6f) / 1.4f;
    f32 s = NuFabs(Unk005160a0Sin(q));
    out = 1.0f - (1.0f - s);
    out = 0.5f + out * 0.5;
    if ((f32)q > 0.5f && g_unk009cf698 == 0) {
      g_unk009cf698 = 1;
      GameAudio_PlaySfx(0xc2, NuSpecialGetPos((nuhspecial_s *)(base + 0x90)), 0,
                        0);
    }
  } else {
    if (IsInteractiveMode() != 0)
      g_unk009cf698 = 0;
    out = 1.0f - (1.0f - (Unk005160a0Sin((f4b4 - 2.0) / 1.5) + 1.0) * 0.5);
  }
  if (IsInteractiveMode() == 0 && f4b0 < 2.0f) {
    if (g_unk009cf698 == 0) {
      g_unk009cf698 = 1;
      GameAudio_PlaySfx(0xc2, NuSpecialGetPos((nuhspecial_s *)(base + 0x90)), 0,
                        0);
    }
    f32 s = NuFabs(Unk005160a0Sin(f4b0 * 0.5));
    out = 1.0f - s;
    *(f32 *)(base + 0x4d8) = out;
    *(f32 *)(base + 0x334) = out;
    return;
  }
  if (IsInteractiveMode() == 0)
    g_unk009cf698 = 0;
  *(f32 *)(base + 0x4d8) = out;
  *(f32 *)(base + 0x334) = out;
}

// Stand-in for 0x00514520 (lives in unk_00514340.cpp): that TU's copy of the
// header static.
static __declspec(noinline) void Unk_00514520(f32 *dst, f32 *src) {
  dst[0] = src[0];
  dst[1] = src[1];
  dst[2] = src[2];
  dst[3] = src[3];
  dst[4] = src[4];
  dst[5] = src[5];
  dst[6] = src[6];
  dst[7] = src[7];
  dst[8] = src[8];
  dst[9] = src[9];
  dst[10] = src[10];
  dst[11] = src[11];
  dst[12] = src[12];
  dst[13] = src[13];
  dst[14] = src[14];
  dst[15] = src[15];
}

struct GAMECAMERA_s;
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
extern i32 g_unk009ccce8;
extern i32 g_unk009ccbd4;
// GLOBAL: LEGOBATMAN 0x009cd700
extern i16 g_unk009cd700;
extern char **TTab;
i32 FUN_004e8b50();
bool FUN_004e5960(void);
extern const f32 g_unk0085caec;
i32 GetUnk009ccce8();
i32 GetUnk009ccbd4();
void NuStrCat(char *dst, const char *src);

struct Unk516830Menu {
  void *icons;
  i32 count; // 0x04
  f32 f8;    // 0x08
  u8 padc[0x20 - 0xc];
  i32 i20;  // 0x20
  i32 mode; // 0x24
};
struct Unk00511b40 {
  void Update(f32 dt);
};
struct FloatAt8 {
  void SetIndex(i32 idx, i32 update_ratio);
};
struct SeekSixAt514880 {
  void Update(f32 dt);
};

// FUNCTION: LEGOBATMAN 0x005163f0
void ShopComputer::RenderWhiteNoise() const {
  if (white_noise > 0.001f)
    InteractiveDisplay::RenderWhiteNoise(white_noise);
}

// FUNCTION: LEGOBATMAN 0x00516420
void ShopComputer::parse_reversedirection(NUFPAR *fp) {
  g_unk009cf618->reverse_direction = 1;
}

// FUNCTION: LEGOBATMAN 0x00516440
void ShopComputer::parse_levelpath(NUFPAR *fp) {
  if (NuFParGetWord(fp) && NuStrLen(fp->word_buf) < 0x40)
    NuStrCpy(g_unk009cf618->level_name, fp->word_buf);
}

// FUNCTION: LEGOBATMAN 0x005164a0
void ShopComputer::parse_bgimagefilename(NUFPAR *fp) {
  if (NuFParGetWord(fp) && NuStrLen(fp->word_buf) < 0x40)
    NuStrCpy(g_unk009cf618->bg_name, fp->word_buf);
}

// FUNCTION: LEGOBATMAN 0x00516500
void ShopComputer::parse_overlayimagefilename(NUFPAR *fp) {
  if (NuFParGetWord(fp) && NuStrLen(fp->word_buf) < 0x40)
    NuStrCpy(g_unk009cf618->overlay_name, fp->word_buf);
}

// FUNCTION: LEGOBATMAN 0x00516560
void ShopComputer::parse_specialobjectname(NUFPAR *fp) {
  if (NuFParGetWord(fp) && NuStrLen(fp->word_buf) < 0x40 &&
      g_unk009cf618->transition_name[0] == 0)
    NuStrCpy(g_unk009cf618->transition_name, fp->word_buf);
}

// FUNCTION: LEGOBATMAN 0x005165c0
void ShopComputer::parse_villainmode(NUFPAR *fp) {
  g_unk009cf618->villain_mode = 1;
}

// FUNCTION: LEGOBATMAN 0x005165e0
void ShopComputer::LoadSettings(char *name) {
  NUFPAR *fp = NuFParCreate(name);
  if (fp == NULL) {
    Unk_00514330(name);
    return;
  }
  g_unk009cf618 = this;
  NuFParPushCom(fp, g_unk00945d00);
  while (NuFParGetLine(fp)) {
    if (NuFParGetWord(fp))
      NuFParInterpretWord(fp);
  }
  NuFParDestroy(fp);
  g_unk009cf618 = NULL;
}

// FUNCTION: LEGOBATMAN 0x00516690
void VuMtx::FUN_00516690() { Unk_00514520(m, ((f32 *)&vumtx_identity)); }

// FUNCTION: LEGOBATMAN 0x005166a0
void ShopComputer::InitializePerm(char *name, variptr_u *buf, variptr_u *end) {
  f37c = 0.0f;
  f380 = 0.0f;
  i344 = 0;
  f4b4 = 0.0f;
  villain_mode = 0;
  f4b0 = 100.0f;
  memset(&i4b8, 0, 16);
  LoadSettings(name);
  InteractiveDisplay::InitializePerm(name, buf, end);
  mtl518 = (SCMTL_s *)DynamicMaterialManager::m_oSingleton.GetMaterial(
      "characterFrameMaterial", level_name, 2);
  mtl51c = (SCMTL_s *)DynamicMaterialManager::m_oSingleton.GetMaterial(
      "characterFrameMaterial", level_name, 4);
  for (i32 i = 0; i < 9; i++) {
    char mtl_name[32];
    NuSPrintf(mtl_name, "characterIconMaterial%i", i);
    mtls[i] = (SCMTL_s *)DynamicMaterialManager::m_oSingleton.GetMaterial(
        mtl_name, level_name, 3);
  }
  mtl384 = DynamicMaterialManager::m_oSingleton.GetMaterial(0, 0, 4);
  f4a8 = 0.5f;
  icons_scene = 0;
  menu = menu_data;
  i4c8 = 0;
}

// FUNCTION: LEGOBATMAN 0x00516830
void ShopComputer::Update(f32 dt) {
  char *base = (char *)this;
#define menus ((Unk516830Menu *)(base + 0x38c))
  FUN_005160a0();
  InteractiveDisplay::Update(dt);
  if (*(f32 *)(base + 0x338) == 0.0f)
    GameCam_Blend((GAMECAMERA_s *)GameCam, 1.5f, 0.0f, 0);
  if (IsInteractiveMode() && i344 == 0) {
    i32 hov = GetUnk009ccce8();
    if (hov >= 0) {
      i32 cnt = menus[0].count;
      *(i32 *)(base + 0x3ac) = hov;
      *(i32 *)(base + 0x3ac) = cnt - 1 < hov ? cnt - 1 : hov;
      f32 r = (f32) * (i32 *)(base + 0x3ac) / cnt;
      *(f32 *)(base + 0x3a4) = r;
      *(f32 *)(base + 0x3a0) = r;
    }
  }
  ((SeekSixAt514880 *)(base + 0x348))->Update(dt);
  i32 i378 = *(i32 *)(base + 0x378);
  f37c = SeekValF(f37c, (f32)i378, 5.0f);
  f32 t = IsInteractiveMode() ? 0.0f : 1.0f;
  f380 = SeekValF(f380, t, 5.0f);
  Unk516830Menu *m = (Unk516830Menu *)menu;
  if (IsInteractiveMode()) {
    if (((i32 (*)())FUN_004e5960)()) {
      i32 ix = GetUnk009ccce8();
      if ((Unk516830Menu *)menu != &menus[1] + ix) {
        ((Unk516830Menu *)menu)->mode = 2;
        if (!(((Unk516830Menu *)menu)->f8 > 0.001f)) {
          menu = (SHOPMENU_s *)(&menus[1] + GetUnk009ccce8());
          ((Unk516830Menu *)menu)->mode = 1;
        }
      }
    } else {
      if ((Unk516830Menu *)menu != menus) {
        ((Unk516830Menu *)menu)->mode = 2;
        if (!(((Unk516830Menu *)menu)->f8 > 0.001f)) {
          menu = (SHOPMENU_s *)menus;
          ((Unk516830Menu *)menu)->mode = 1;
        }
      } else if (!(((Unk516830Menu *)menu)->f8 > 0.001f)) {
        ((Unk516830Menu *)menu)->mode = 3;
        i32 v;
        if ((Unk516830Menu *)menu == menus)
          v = GetUnk009ccce8();
        else
          v = GetUnk009ccbd4();
        ((FloatAt8 *)menu)->SetIndex(v, 1);
      }
    }
    m = (Unk516830Menu *)menu;
    if (!(m->f8 > 0.001f)) {
      if (m->mode != 1 && m->mode != 3)
        m->mode = 1;
    }
  } else {
    ((Unk516830Menu *)menu)->mode = 4;
  }
  m = (Unk516830Menu *)menu;
  i32 sel = (m == menus) ? g_unk009ccce8 : g_unk009ccbd4;
  if (sel >= 0) {
    m->i20 = sel;
    m->i20 = m->count - 1 < sel ? m->count - 1 : sel;
  }
  ((Unk00511b40 *)menu)->Update(dt);
  f32 a = ((i32 (*)())FUN_004e5960)() ? 0.3f : 0.5f;
#ifdef LB1_GOG // GOG's steps a frame, not by dt
  f64 rate = 8.0;
#else
  f32 rate = (f32)(dt * 800.0);
#endif
  f4a8 = SeekValF(f4a8, a, rate);
  f32 w = (f32)((0.5 - f4a8) / (f64)(1.0f - 0.8f));
  f32 s = NuFabs(NuSinApprox(0x4000 - (i32)(w * -32768.0)));
  *(f32 *)(base + 0x4ac) = (f32)((2.0 - (1.0f - s)) * (f64)0.8f);
  if (villain_mode != 0) {
    *(f32 *)(base + 0x234) = 1.0f;
    if (IsInteractiveMode())
      f4b0 = 0.0f;
    else
      f4b0 = f4b0 + dt;
    if (IsInteractiveMode() && villain_mode != 0) {
      if (f4b4 == 0.0f)
        GameAudio_PlaySfx(0xc2, NuSpecialGetPos((nuhspecial_s *)(base + 0x90)),
                          0, 0);
      f4b4 = f4b4 + dt;
    } else {
      f4b4 = 0.0f;
    }
    char *str = base + 0x4b8;
    NuStrCpy(str, TTab[g_unk009cd700]);
    i32 n = (i32)(f4b4 + f4b4) % 4;
    for (i32 i = 0; i < n; i++)
      NuStrCat(str, ".");
  }
  if (((i32 (*)())FUN_004e5960)() &&
      InteractiveDisplayManager::m_oSingleton.i54 != 0) {
    f4cc = 0.0f;
    f4d4 = 0.25f;
  } else {
    f32 v = f4cc + dt;
    f4cc = v;
    f4cc = f4d4 > v ? v : f4d4;
  }
  i32 chosen = FUN_004e8b50();
  for (i32 i = 0; i < 6; i++) {
    f32 tgt = (i == chosen) ? 1.2f : 0.8f;
    f4dc[i] = SeekValF(f4dc[i], tgt, rate);
  }
  i344 = IsInteractiveMode() != 0;
#undef menus
}

extern f32 g_unk0085f678;

extern i16 g_unk009cd720;
i32 FUN_0073c990(f32 v);
void Text_MakeScore(u32 score, char *text);
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *m);
// This file's copy of the header static at 0x005145f0 (unk_00514340.cpp).
static void NuMtxMulInline(f32 *dst, f32 *a, f32 *b) {
  __declspec(align(16)) f32 t[16];
  t[0] = (a[0] * b[0]) + a[1] * b[4] + a[2] * b[8] + a[3] * b[12];
  t[1] = a[1] * b[5] + a[0] * b[1] + a[2] * b[9] + a[3] * b[13];
  t[2] = a[1] * b[6] + a[0] * b[2] + a[2] * b[10] + a[3] * b[14];
  t[3] = 0.0f;
  t[4] = a[5] * b[4] + b[0] * a[4] + a[6] * b[8] + b[12] * a[7];
  t[5] = a[5] * b[5] + a[4] * b[1] + a[6] * b[9] + b[13] * a[7];
  t[6] = a[5] * b[6] + a[4] * b[2] + a[6] * b[10] + b[14] * a[7];
  t[7] = 0.0f;
  t[8] = a[9] * b[4] + a[8] * b[0] + a[10] * b[8] + a[11] * b[12];
  t[9] = a[9] * b[5] + a[8] * b[1] + a[10] * b[9] + a[11] * b[13];
  t[10] = a[9] * b[6] + a[8] * b[2] + a[10] * b[10] + a[11] * b[14];
  t[11] = 0.0f;
  t[12] = a[13] * b[4] + a[12] * b[0] + a[14] * b[8] + a[15] * b[12];
  t[13] = a[13] * b[5] + a[12] * b[1] + a[14] * b[9] + a[15] * b[13];
  t[14] = a[13] * b[6] + a[12] * b[2] + a[14] * b[10] + a[15] * b[14];
  t[15] = 1.0f;
  NuMtxCopyInline(dst, t);
}

// FUNCTION: LEGOBATMAN 0x00516e90
void ShopComputer::FUN_00516e90(i32 score, f32 x, f32 y, f32 scale, f32 spacing,
                                f32 alpha) {
  char buf[16];
  VuVec pos;
  pos.x = x;
  pos.y = y;
  pos.z = depth;
  pos.w = 1.0f;
  f32 mod = 1.0f;
  i32 neg = score == -1;
  if (y > 0.5f && f4d4 != 0.0f) {
    mod = 1.0f - NuFabs(NuSinApprox(
                     0x4000 - (i32)((f4cc * 0.5 / f4d4 + 0.5) * -32768.0)));
    mod *= 0.5f;
    mod += 1.0f;
    scale = mod * scale;
  }
  if (neg) {
    NuStrCpy(buf, TTab[g_unk009cd720]);
  } else {
    Text_MakeScore(score, buf);
  }
  RenderText(buf, &pos.x, scale, 0, 0x80, neg ? 0 : 0x80, 0,
             (u8)(alpha * 128.0), 0, 0);
  if (!neg) {
    f32 k = (f32)NuStrLen(buf);
    f32 len = k + (1.0f - k / 9.0) * 2.0f;
    k = len * mod;
    f32 ends[2][4];
    f32 *pp = &pos.x;
    pp[0] = pp[0] - k * spacing;
    ((IDProj *)this)->Unk005c40b0(ends[0], pp);
    pp[0] = spacing * 2.0f * k + pp[0];
    ((IDProj *)this)->Unk005c40b0(ends[1], pp);
    __declspec(align(16)) numtx_s m1, m2, m3;
    NuMtxCopyInline((f32 *)&m1, (f32 *)((char *)this + 0x120));
    NuMtxCopyInline((f32 *)&m2, ((f32 *)&vumtx_identity));
    VuVec v(1.0f, 1.0f, 1.0f, 1.0f);
    v.x *= mod * (f64)0.3f * alpha;
    v.y *= mod * (f64)0.3f * alpha;
    v.z *= mod * (f64)0.3f * alpha;
    m2.m00 = v.x;
    m2.m11 = v.y;
    m2.m22 = v.z;
    m2.m33 = v.w;
    NuMtxMulInline((f32 *)&m3, (f32 *)&m2, (f32 *)&m1);
    NuMtxCopyInline((f32 *)&m1, (f32 *)&m3);
    m1.m30 = ends[0][0];
    m1.m31 = ends[0][1];
    m1.m32 = ends[0][2];
    m1.m33 = 1.0f;
    NuSpecialDrawAt(
        (nuhspecial_s *)(*(char **)((char *)WORLD + 0x2b04) + 0x9e0), &m1);
    m1.m30 = ends[1][0];
    m1.m31 = ends[1][1];
    m1.m32 = ends[1][2];
    m1.m33 = 1.0f;
    NuSpecialDrawAt(
        (nuhspecial_s *)(*(char **)((char *)WORLD + 0x2b04) + 0x9e0), &m1);
  }
}

// GLOBAL: LEGOBATMAN 0x0085caec
extern const f32 g_unk0085caec;
// GLOBAL: LEGOBATMAN 0x0085f694
extern Unk00515dd0Col g_unk0085f694;
i32 GetUnk009ccce8(void);
char *FUN_004e8a50(i32 n);
i32 FUN_004e8d90(i32 kind, i32 idx);
i32 FUN_004ed1e0(i32 index, i32 *out);

// NuFabs with the result in a float of its own: each use keeps its own slot.
static __forceinline f32 ShopFabs(f32 f) {
  f32 rv;
  *(u32 *)&rv = *(u32 *)&f & 0x7fffffff;
  return rv;
}

// FUNCTION: LEGOBATMAN 0x00517290
void ShopComputer::FUN_00517290() {
  u32 col2;
  u32 menuIdx = GetUnk009ccce8();
  i32 flag40;
  if (IsInteractiveMode() != 0 &&
      !(menu_data[0].f1c < 0.001f && menu_data[0].f8 > 0.999f) &&
      menuIdx <= 5) {
    flag40 = 1;
  } else {
    flag40 = 0;
  }
  i32 count = menu->count;
  if (menu->f8 > 0.001f && count != 0) {
    i32 sel = menu->selected;
    if (IsInteractiveMode() != 0 && menu == &menu_data[0]) {
      char *name = FUN_004e8a50(sel);
      FUN_00515200((i32)name, 0, 1);
    }
    i32 isMenu2 = (menu == &menu_data[2]);
    i32 isMenu0 = (menu == &menu_data[0]);
    f32 off0 = sel * (0.13f / 1.8f) - (0.13f / 1.8f) * count * menu->f18;
    for (i32 i = -4; i <= 4; i++) {
      i32 j = sel + i;
      if (j >= count) {
        j -= count;
      }
      if (j < 0) {
        j += count;
      }
      if (menu == &menu_data[0] && flag40 != 0 && j == sel) {
        continue;
      }
      void *mat = 0;
      if (isMenu2 != 0) {
        i32 tmp = 0;
        i32 ch = FUN_004ed1e0(j, &tmp);
        i32 k = i + 4;
        if (k >= 9) {
          k = 9;
        }
        Unk00515dd0Icon *ic =
            (Unk00515dd0Icon *)GetCharacterIconMaterial(WORLD, ch, 0);
        if (ic == 0) {
          mat = menu_data[0].icons[1];
        } else {
          mat = mtls[k];
          ((Unk00515dd0Mtl *)mtls[k])->col =
              (tmp != 0) ? g_unk0085f688 : g_unk0085f694;
          ((Unk00515dd0Mtl *)mtls[k])->f70 = ic->f70;
          ((Unk00515dd0Mtl *)mtls[k])->s74 = (ic->s74 != 0) ? ic->s74 : ic->fb8;
          NuMtlUpdate((numtl_s *)mtls[k]);
        }
      }
      f32 x = i * (0.13f / 1.8f);
      x += off0;
      x += 0.5;
      f32 t = (x > 0.5f && j != sel) ? menu->f1c : -menu->f1c;
      t = t * 0.3f + x;
      f64 d = t - 0.5f;
      if (!(ShopFabs((f32)d) > 0.325f)) {
        VuVec pos(t, 0.5f, 0.0f, 1.0f);
        f32 e = d + 0.325f;
        e /= 0.65f;
        if (0.0 > e) {
          e = 0.0f;
        }
        if (1.0 < e) {
          e = 1.0f;
        }
        f32 sn = NuSinApprox(0x4000 - (i32)(e * -32768.0));
        f32 fade = 1.0f - ShopFabs(sn);
        u8 a = (u8)(i32)(fade * 128.0 * menu->f8);
        f32 savedDepth = depth;
        u32 col =
            Unk_00512cf0(0xff, 0xff, 0xff, a, (Unk00512cf0Mtl *)mtl518, 1);
        i32 available = 1;
        u32 kind = GetUnk009ccce8();
        u32 r = FUN_004e8d90(kind, j);
        if (isMenu0 == 0) {
          if (r == -1) {
            available = 0;
            col = Unk_00512cf0(0xff, 0, 0, a, (Unk00512cf0Mtl *)mtl518, 1);
          } else if (r > 0) {
            available = 0;
            col = Unk_00512cf0(0, 0xff, 0, a, (Unk00512cf0Mtl *)mtl518, 1);
          }
        }
        if (isMenu2 != 0 && mtl518 != 0) {
          RenderSquare(pos, menu->sizes[j] * 0.1f, col, (numtl_s *)mtl518,
                       depth);
          depth += 0.05f;
        }
        void *mat2;
        if (available != 0) {
          mat2 = (isMenu2 != 0) ? mat : menu->icons[j];
        } else {
          mat2 = (isMenu2 != 0) ? mat : menu_data[0].icons[0];
        }
        if (mat2 != 0) {
          if (isMenu2 != 0 && available == 0) {
            col2 = Unk_00512cf0(0, 0, 0, a, (Unk00512cf0Mtl *)mat2, 1);
          } else {
            col2 = Unk_00512cf0(0xff, 0xff, 0xff, a, (Unk00512cf0Mtl *)mat2, 1);
          }
          RenderSquare(pos, menu->sizes[j] * 0.1f, col2, (numtl_s *)mat2,
                       depth);
        }
        if (available == 0 && menu != &menu_data[0] && isMenu2 == 0 &&
            mtl51c != 0) {
          depth += 0.05f;
          RenderSquare(pos, menu->sizes[j] * (0.05f * 2.25), col,
                       (numtl_s *)mtl51c, depth);
        }
        depth = savedDepth;
      }
    }
  }
  char *icn = (char *)menu_data[0].icons[menuIdx];
  if (flag40 != 0 && icn != 0) {
    VuVec pos(0.5f, f4a8, 0.0f, 1.0f);
    u32 col = Unk_00512cf0(0xff, 0xff, 0xff, 0x7f, (Unk00512cf0Mtl *)icn, 0);
    RenderSquare(pos, *(f32 *)(((char *)this) + 0x4ac) * 0.1f, col,
                 (numtl_s *)icn, depth);
  }
}

i32 *GetUnk00943d74Ptr();

// FUNCTION: LEGOBATMAN 0x00517ba0
void ShopComputer::FUN_00517ba0() {
  FUN_00516e90(*(i32 *)((char *)Game_ + 0x7bd0), 0.5f, 0.14f, 0.6f * 0.1f,
               0.008f, 1.0f);
}

// FUNCTION: LEGOBATMAN 0x00517c00
void ShopComputer::FUN_00517c00() {
  if (menu == &menu_data[4]) {
    f32 depth_f = depth;
    VuVec off;
    VuVec pos;
    off.x = g_unk00945d60 * depth_f;
    off.y = g_unk00945d64 * depth_f;
    off.z = depth_f * g_unk00945d68;
    pos.x = g_unk00945df0 + off.x;
    pos.y = g_unk00945df4 + off.y;
    pos.z = g_unk00945df8 + off.z;
    FUN_005155a0((char *)GetUnk00943d74Ptr(), &pos.x, 0.1f, FUN_004e8b50());
  }
}

struct Unk517cd0Menu {
  char pad0[8];
  f32 f8;
};
struct Unk517cd0 {
  char pad0[0x4a4];
  Unk517cd0Menu *menu;
  void FUN_00517cd0(void *arg);
};

// FUNCTION: LEGOBATMAN 0x00517cd0
void Unk517cd0::FUN_00517cd0(void *arg) {
  f32 v = menu ? menu->f8 : 0.0f;
  if (arg)
    ((ShopComputer *)this)
        ->FUN_00516e90((i32)arg, 0.5f, 0.85f, 0.06000000238418579f, 0.008f, v);
}

struct Unk517d90 {
  char pad0[0x22c];
  f32 f22c;
  char pad230[0x4a4 - 0x230];
  Unk517cd0Menu *menu;
  void FUN_00517d90();
  void FUN_00517d40();
};
extern char **TTab;
i32 *GetUnk009ccca8Ptr(void);
i32 *GetUnk009ccc48Ptr(void);
i32 GetUnk009ccd48(void);

// FUNCTION: LEGOBATMAN 0x00517d40
void Unk517d90::FUN_00517d40() {
  i32 a = (i32)GetUnk009ccca8Ptr();
  char *b = (char *)GetUnk009ccc48Ptr();
  if (GetUnk009ccd48() < 0 ||
      ((ShopComputer *)this)->FUN_00515200(a, b, 1) != 0)
    ((Unk517cd0 *)this)->FUN_00517cd0((void *)GetUnk009ccd48());
}

// FUNCTION: LEGOBATMAN 0x00517d90
void Unk517d90::FUN_00517d90() {
  if (hintsys.active_hint != 0 && hintsys.active_hint->id >= 0) {
    VuVec v;
    v.x = 0.5f;
    v.y = 0.75f;
    v.z = 0.0f;
    v.w = 1.0f;
    f22c = (f32)(f22c + (f64)0.05f);
    i32 alpha;
    *(u8 *)&alpha = menu ? (u8)(i32)(menu->f8 * 128.0) : 0;
    i32 r = ((InteractiveDisplay *)this)
                ->RenderText(TTab[hintsys.active_hint->id], &v.x, 0.036000002f,
                             0, 0x80, 0x80, 0x80, alpha, 0x38, 1);
    v.y = v.y - (f32)r * 0.018000001087784767;
    ((InteractiveDisplay *)this)
        ->RenderText(TTab[hintsys.active_hint->id], &v.x, 0.036000002f, 0, 0x80,
                     0x80, 0x80, alpha, 0x38, 0);
  } else {
    i32 a = (i32)GetUnk009ccca8Ptr();
    char *b = (char *)GetUnk009ccc48Ptr();
    i32 c = GetUnk009ccd48();
    if (c < 0 || ((ShopComputer *)this)->FUN_00515200(a, b, 1) != 0)
      ((Unk517cd0 *)this)->FUN_00517cd0((void *)GetUnk009ccd48());
  }
}

// GLOBAL: LEGOBATMAN 0x0085f724
extern const f32 g_unk0085f724;
// GLOBAL: LEGOBATMAN 0x0085caec
extern const f32 g_unk0085caec;

// FUNCTION: LEGOBATMAN 0x00517f60
void ShopComputer::Render() {
  char *base = (char *)this;
  depth = 0.0f;
  if (villain_mode != 0) {
    if (IsInteractiveMode() != 0 && f4b4 < 2.0f && f4b4 > 0.6f) {
      FUN_00515dd0();
      goto tail;
    }
    if (villain_mode != 0 && (IsInteractiveMode() == 0 || !(f4b4 > 2.0f)) &&
        (IsInteractiveMode() != 0 || !(f4b0 < 1.0f)))
      goto tail;
  }
  RenderBackground(0x80, 0x80, 0x80, 0);
  depth = 0.1f;
  FUN_00517290();
  FUN_00516e90(*(i32 *)((char *)Game_ + 0x7bd0), 0.5f, 0.14f, 0.060000002f,
               0.008f, 1.0f);
  if (((i32 (*)())FUN_004e5960)() != 0 &&
      *(void **)(base + 0x4a4) != base + 0x38c) {
    switch (GetUnk009ccce8()) {
    case 0:
      ((Unk517d90 *)this)->FUN_00517d90();
      break;
    case 3:
      FUN_00517c00();
      break;
    case 4:
      FUN_00515540();
      break;
    case 1:
    case 2:
    case 5:
      ((Unk517d90 *)this)->FUN_00517d40();
    }
  }
  if (villain_mode == 0) {
    u8 a = (u8)(i32)(f380 * 128.0);
    if (a > 0) {
      depth += 0.05f;
      FUN_00515860();
    }
  }
tail:
  depth += 0.05f;
  if (white_noise > 0.001f)
    InteractiveDisplay::RenderWhiteNoise(white_noise);
  depth += 0.05f;
  RenderInterlacePattern();
  depth += 0.05f;
  RenderStrobePattern();
  depth += 0.05f;
  RenderOverlay();
}

// FUNCTION: LEGOBATMAN 0x0060cea0
__declspec(noinline) void GameDrawMenuEntry(struct menu_s *menu_, char *text) {
  MENU_s *menu = (MENU_s *)menu_;
  if (Paused != 0) {
    dme_align = PauseMenus_Align;
    menu->draw_x = PauseMenus_X;
  }
  _DrawMenuEntryEx((menu_s *)menu, text, (u8)MenuA);
}

// GLOBAL: LEGOBATMAN 0x0099e384
extern i32 g_unk0099e384;
// GLOBAL: LEGOBATMAN 0x00ad69d0
extern GAMEMENU_s GameMenu[10];
struct MENUFNINFO;
// GLOBAL: LEGOBATMAN 0x0099e4e0
extern MENUFNINFO MenuInfo[0x64];

// FUNCTION: LEGOBATMAN 0x0060cee0
i32 GetMenuID() {
  i16 menu = GameMenu[g_unk0099e384].menu;
  if (menu == -1) {
    return -1;
  }
  return MenuInfo[menu].id;
}

// FUNCTION: LEGOBATMAN 0x0060cf10
i32 GetParentMenuID() {
  i32 i = g_unk0099e384;
  if (i <= 1) {
    return -1;
  }
  i--;
  i16 menu = GameMenu[i].menu;
  if (menu == -1) {
    return -1;
  }
  return MenuInfo[GameMenu[i].menu].id;
}

struct PlayerView_0060cfb0 {
  char pad0[0x1fc];
  u32 flags;
  char pad1[0x15b0 - 0x200];
  u16 w;
};
// GLOBAL: LEGOBATMAN 0x00aca814
extern i16 HubFreePlayModel[2];
// GLOBAL: LEGOBATMAN 0x00aca818
extern u8 MissionPacket[];

// FUNCTION: LEGOBATMAN 0x0060cf50
i32 MenuHasParentWithId(i32 id) {
  i32 i = g_unk0099e384 - 1;
  if (i > 0) {
    do {
      i16 menu = GameMenu[i].menu;
      if (menu >= 0 && MenuInfo[menu].id == id) {
        return 1;
      }
      i--;
    } while (i > 0);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0060cfb0
void MakeMenuPacket() {
  i32 i = 0;
  do {
    PlayerView_0060cfb0 *p = (PlayerView_0060cfb0 *)Player[i];
    if (p != NULL) {
      HubFreePlayModel[i] = p->w;
      MissionPacket[i] = (p->flags >> 7) & 1;
    } else {
      HubFreePlayModel[i] = 0xffff;
      MissionPacket[i] = 0;
    }
    MissionPacket[i + 2] = 0;
    i++;
  } while (i < 2);
}

// FUNCTION: LEGOBATMAN 0x0060d6c0
LEVELDATA *Level_FindByName(char *name, i32 *idx_out) {
  for (i32 i = 0; i < LEVELCOUNT; i++) {
    if (NuStrICmp(LDataList[i].name, name) == 0) {
      if (idx_out != 0) {
        *idx_out = i;
      }

      return &LDataList[i];
    }
  }

  if (idx_out != 0) {
    *idx_out = -1;
  }

  return 0;
}

// FUNCTION: LEGOBATMAN 0x0060d730
LEVELDATA *Level_FindByFlags(u32 mask, u32 value, i32 *idx_out) {
  for (i32 i = 0; i < LEVELCOUNT; i++) {
    if ((LDataList[i].flags & mask) == value) {
      if (idx_out != 0) {
        *idx_out = i;
      }
      return &LDataList[i];
    }
  }

  if (idx_out != 0) {
    *idx_out = -1;
  }
  return 0;
}

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 size);
i32 NuFParPushCom2(nufpar_s *parser, void *a, void *b);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);

// GLOBAL: LEGOBATMAN 0x00aca828
extern LEVELDATA *levelconfig_ldata;
// GLOBAL: LEGOBATMAN 0x0096324c
extern nufpcomjmp_s LevelConfig_BeforeLoad_GenericKeywords[];

typedef void (*LEVELFIXUPFN)(void);

// Batman's table carries ten callbacks (saga has seven), copied to
// LEVELDATA +0x68..+0x8c.
typedef struct LEVELFIXUP {
  char *name;
  LEVELDATA **level;
  LEVELFIXUPFN fns[10]; // 0x08
} LEVELFIXUP;

// from saga legoapi/world/level.cpp
// FUNCTION: LEGOBATMAN 0x0060d7a0
void Levels_FixUp(LEVELFIXUP *fixup) {
  if (fixup == NULL) {
    return;
  }
  for (; fixup->name != NULL; fixup++) {
    if (fixup->level == NULL || *fixup->level != NULL) {
      continue;
    }
    LEVELDATA *level = Level_FindByName(fixup->name, NULL);
    *fixup->level = level;
    if (level == NULL) {
      continue;
    }
    if (fixup->fns[0] != NULL) {
      level->fns[0] = fixup->fns[0];
    }
    if (fixup->fns[1] != NULL) {
      level->fns[1] = fixup->fns[1];
    }
    if (fixup->fns[2] != NULL) {
      level->fns[2] = fixup->fns[2];
    }
    if (fixup->fns[3] != NULL) {
      level->fns[3] = fixup->fns[3];
    }
    if (fixup->fns[4] != NULL) {
      level->fns[4] = fixup->fns[4];
    }
    if (fixup->fns[5] != NULL) {
      level->fns[5] = fixup->fns[5];
    }
    if (fixup->fns[6] != NULL) {
      level->fns[6] = fixup->fns[6];
    }
    if (fixup->fns[7] != NULL) {
      level->fns[7] = fixup->fns[7];
    }
    if (fixup->fns[8] != NULL) {
      level->fns[8] = fixup->fns[8];
    }
    if (fixup->fns[9] != NULL) {
      level->fns[9] = fixup->fns[9];
    }
  }
}

f32 NuFParGetFloat(NUFPAR *parser);

// GLOBAL: LEGOBATMAN 0x00963278
extern nufpcomjmp_s LevelConfig_AfterLoad_GenericKeywords[];

typedef struct LEVELOBJECT {
  u8 kind;
  u8 pad_01;
  u16 reflection;
  char *name;
} LEVELOBJECT;

// GLOBAL: LEGOBATMAN 0x00aca8e0
extern i32 LEVELOBJECTCOUNT;
// GLOBAL: LEGOBATMAN 0x00aca8e4
static i32 LEVELOBJECTMAX;
// GLOBAL: LEGOBATMAN 0x00aca8ec
extern char *ExtraLevelObject_NameTable;
// GLOBAL: LEGOBATMAN 0x00aca8f4
extern i32 ExtraLevelObject_NameTableIndex;
// GLOBAL: LEGOBATMAN 0x00aca8f0
extern i32 ExtraLevelObject_NameTableSize;
// GLOBAL: LEGOBATMAN 0x00aca8dc
extern LEVELOBJECT *ObjTabList;
// GLOBAL: LEGOBATMAN 0x00aca8e8
extern i32 EXTRALEVELOBJECTCOUNT;

void *edSpline_SplineFind(WORLDINFO_s *world, char *name);
// GLOBAL: LEGOBATMAN 0x00aca554
struct AREADATA_s;
extern AREADATA_s *ADataList;

struct LEVELSPLINE {
  struct nugscn_s **scene;
  const char *name;
  u16 min_points;
  u16 max_points;
  i16 level;
  i16 area;
};

// GLOBAL: LEGOBATMAN 0x00aca8d4
LEVELSPLINE *LevSplList;
// GLOBAL: LEGOBATMAN 0x00aca8d8
extern i32 LEVELSPLINECOUNT;
// GLOBAL: LEGOBATMAN 0x00963188
extern i32 levspl_i_start;
// GLOBAL: LEGOBATMAN 0x0096318c
extern i32 levspl_i_startcam;

// GLOBAL: LEGOBATMAN 0x00acb6bc
extern i32 RenderHubFromCutscenePlayer;

struct Unk60f100Mission;
struct MISSIONDATA_s *Mission_Active(struct MISSIONSYS_s *ms);
nugspline_s *NuSplineFind(nugscn_s *scene, char *name);

// GLOBAL: LEGOBATMAN 0x00963198
extern i32 LEVOBJREF_FIRSTOBJ;
// GLOBAL: LEGOBATMAN 0x0096319c
extern i32 LEVOBJREF_LASTOBJ;
// GLOBAL: LEGOBATMAN 0x009631a0
extern i32 LEVOBJREF_FIRSTREFOBJ;
// GLOBAL: LEGOBATMAN 0x009631a4
extern i32 LEVOBJREF_LASTREFOBJ;

// from saga legoapi/world/levelobjects.cpp
void Unk_0060d010(...);

// GLOBAL: LEGOBATMAN 0x00aa0568
extern char ConfigBuffer[];

extern "C" i32 NuFileLoadBuffer(char *name, void *buffer, i32 size);
i32 Text_StripComments(char *in, char *out, i32 flag);

extern "C" int NuSpecialExistsFn(void *sp);

extern "C" i32 FindPlatInst(i32 instance);

i32 NuFParGetInt(NUFPAR *parser);

// FUNCTION: LEGOBATMAN 0x0060d8b0
void LC_BL_mipmapmode(NUFPAR *parser) {
  levelconfig_ldata->mipmapmode = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060d8d0
void LC_BL_fix_strobing_anims(NUFPAR *parser) {
  levelconfig_ldata->flags |= 0x100;
}

// FUNCTION: LEGOBATMAN 0x0060d8e0
void LC_BL_max_ter_groups(NUFPAR *parser) {
  levelconfig_ldata->max_ter_groups = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060d900
void LC_BL_max_ter_platforms(NUFPAR *parser) {
  levelconfig_ldata->max_ter_platforms = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060d920
void LevelConfig_BeforeLoad(LEVELDATA *level, char *buffer,
                            nufpcomjmp_s *keywords) {
  NUFPAR *parser = NuFParCreateMem("levelbeforeload", buffer, 0xffff);
  if (parser == 0) {
    return;
  }

  levelconfig_ldata = level;
  NuFParPushCom2(parser, LevelConfig_BeforeLoad_GenericKeywords, keywords);
  while (NuFParGetLine(parser) != 0) {
    if (NuFParGetWord(parser) != 0) {
      NuFParInterpretWord(parser);
    }
  }
  NuFParDestroy(parser);
}

// FUNCTION: LEGOBATMAN 0x0060d9a0
void LC_AL_backr(NUFPAR *parser) {
  levelconfig_ldata->backr_bottom = NuFParGetInt(parser);
  levelconfig_ldata->backr_top = levelconfig_ldata->backr_bottom;
}

// FUNCTION: LEGOBATMAN 0x0060d9d0
void LC_AL_backg(NUFPAR *parser) {
  levelconfig_ldata->backg_bottom = NuFParGetInt(parser);
  levelconfig_ldata->backg_top = levelconfig_ldata->backg_bottom;
}

// FUNCTION: LEGOBATMAN 0x0060da00
void LC_AL_backb(NUFPAR *parser) {
  levelconfig_ldata->backb_bottom = NuFParGetInt(parser);
  levelconfig_ldata->backb_top = levelconfig_ldata->backb_bottom;
}

// FUNCTION: LEGOBATMAN 0x0060da30
void LC_AL_backr_top(NUFPAR *parser) {
  levelconfig_ldata->backr_top = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060da50
void LC_AL_backg_top(NUFPAR *parser) {
  levelconfig_ldata->backg_top = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060da70
void LC_AL_backb_top(NUFPAR *parser) {
  levelconfig_ldata->backb_top = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060da90
void LC_AL_backr_bottom(NUFPAR *parser) {
  levelconfig_ldata->backr_bottom = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060dab0
void LC_AL_backg_bottom(NUFPAR *parser) {
  levelconfig_ldata->backg_bottom = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060dad0
void LC_AL_backb_bottom(NUFPAR *parser) {
  levelconfig_ldata->backb_bottom = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060daf0
void LC_AL_farclip_hack(NUFPAR *parser) {
  f32 v = NuFParGetFloat(parser);
  if (v < 0.1f)
    v = 0.1f;
  else if (v > 50.0f)
    v = 50.0f;
  levelconfig_ldata->farclip_hack = v;
}

// FUNCTION: LEGOBATMAN 0x0060db70
void LC_AL_farclip(NUFPAR *parser) {
  i32 v = NuFParGetInt(parser);
  if (v < 10)
    v = 10;
  else if (v > 20000)
    v = 20000;
  levelconfig_ldata->farclip = v;
}

// FUNCTION: LEGOBATMAN 0x0060dbb0
void LC_AL_nearclip(NUFPAR *parser) {
  f32 v = NuFParGetFloat(parser);
  if (v < 0.001f)
    v = 0.001f;
  else if (v > 1.0f)
    v = 1.0f;
  levelconfig_ldata->nearclip = v;
}

// FUNCTION: LEGOBATMAN 0x0060dc20
void LC_AL_hover_height(NUFPAR *parser) {
  levelconfig_ldata->hover_height = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x0060dc40
void LC_AL_blobshadow_alpha(NUFPAR *parser) {
  levelconfig_ldata->blobshadow_alpha = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060dc60
void LC_AL_blobshadow_fadenear(NUFPAR *parser) {
  levelconfig_ldata->blob_shadow_fade_near = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060dc80
void LC_AL_blobshadow_fadefar(NUFPAR *parser) {
  levelconfig_ldata->blob_shadow_fade_far = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060dca0
void LC_AL_reflect_range(NUFPAR *parser) {
  levelconfig_ldata->reflect_range = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060dcc0
void LC_AL_reflect_y(NUFPAR *parser) {
  levelconfig_ldata->reflect_y = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x0060dce0
static void LC_AL_SetFlags(NUFPAR *parser, u32 flag) {
  levelconfig_ldata->flags |= flag;
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
    levelconfig_ldata->flags &= ~flag;
}

// FUNCTION: LEGOBATMAN 0x0060dd20
void LC_AL_metal(NUFPAR *parser) {
  levelconfig_ldata->flags |= 0x1000;
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
    levelconfig_ldata->flags &= ~0x1000;
}

// FUNCTION: LEGOBATMAN 0x0060dd70
void LC_AL_in_space(NUFPAR *parser) {
  levelconfig_ldata->flags |= 0x40000;
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
    levelconfig_ldata->flags &= ~0x40000;
}

// FUNCTION: LEGOBATMAN 0x0060ddc0
void LC_AL_override_nopickupgravity(NUFPAR *parser) {
  levelconfig_ldata->flags |= 0x400000;
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
    levelconfig_ldata->flags &= ~0x400000;
}

// FUNCTION: LEGOBATMAN 0x0060de10
void LC_AL_hidden_icons(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "on") == 0) {
      levelconfig_ldata->flags &= ~0x800000;
      return;
    }
    if (NuStrICmp(parser->word_buf, "off") == 0)
      levelconfig_ldata->flags |= 0x800000;
  }
}

// FUNCTION: LEGOBATMAN 0x0060de70
void LC_AL_underwater_hidden_icons(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "on") == 0) {
      levelconfig_ldata->flags |= 0x10000000;
      return;
    }
    if (NuStrICmp(parser->word_buf, "off") == 0)
      levelconfig_ldata->flags &= ~0x10000000;
  }
}

// FUNCTION: LEGOBATMAN 0x0060ded0
void LC_AL_pickups_to_panel(NUFPAR *parser) {
  levelconfig_ldata->flags |= 0x80000;
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
    levelconfig_ldata->flags &= ~0x80000;
}

// FUNCTION: LEGOBATMAN 0x0060df20
void LC_AL_forget_takeovers(NUFPAR *parser) {
  levelconfig_ldata->flags |= 0x100000;
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
    levelconfig_ldata->flags &= ~0x100000;
}

// FUNCTION: LEGOBATMAN 0x0060df70
void LC_AL_narrow_socks(NUFPAR *parser) {
  levelconfig_ldata->flags |= 0x200000;
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
    levelconfig_ldata->flags &= ~0x200000;
}

// FUNCTION: LEGOBATMAN 0x0060dfc0
void LC_AL_camera_rain(NUFPAR *parser) {
  levelconfig_ldata->flags |= 0x4000;
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
    levelconfig_ldata->flags &= ~0x4000;
}

// FUNCTION: LEGOBATMAN 0x0060e010
void LC_AL_terrain_rain(NUFPAR *parser) {
  levelconfig_ldata->flags |= 0x8000;
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
    levelconfig_ldata->flags &= ~0x8000;
}

// FUNCTION: LEGOBATMAN 0x0060e060
void LC_AL_double_score(NUFPAR *parser) {
  levelconfig_ldata->flags |= 0x800;
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
    levelconfig_ldata->flags &= ~0x800;
}

// FUNCTION: LEGOBATMAN 0x0060e0b0
void LC_AL_flat_terrain(NUFPAR *parser) {
  levelconfig_ldata->flags |= 0x10;
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
    levelconfig_ldata->flags &= ~0x10;
}

// FUNCTION: LEGOBATMAN 0x0060e0f0
void LC_AL_cam_tilt(NUFPAR *parser) {
  levelconfig_ldata->cam_tilt = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e110
void LC_AL_raycaststep(NUFPAR *parser) {
  levelconfig_ldata->raycaststep = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e130
void LC_AL_plat_scan_dist(NUFPAR *parser) {
  levelconfig_ldata->plat_scan_dist = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e150
void LC_AL_waterripple_startcol_r(NUFPAR *parser) {
  levelconfig_ldata->waterripple_startcol_r = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e170
void LC_AL_waterripple_startcol_g(NUFPAR *parser) {
  levelconfig_ldata->waterripple_startcol_g = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e190
void LC_AL_waterripple_startcol_b(NUFPAR *parser) {
  levelconfig_ldata->waterripple_startcol_b = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e1b0
void LC_AL_waterripple_startcol_a(NUFPAR *parser) {
  levelconfig_ldata->waterripple_startcol_a = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e1d0
void LC_AL_waterripple_endcol_r(NUFPAR *parser) {
  levelconfig_ldata->waterripple_endcol_r = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e1f0
void LC_AL_waterripple_endcol_g(NUFPAR *parser) {
  levelconfig_ldata->waterripple_endcol_g = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e210
void LC_AL_waterripple_endcol_b(NUFPAR *parser) {
  levelconfig_ldata->waterripple_endcol_b = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e230
void LC_AL_waterripple_endcol_a(NUFPAR *parser) {
  levelconfig_ldata->waterripple_endcol_a = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e250
void LC_AL_waterripple_life(NUFPAR *parser) {
  levelconfig_ldata->waterripple_life = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e270
void LC_AL_cam_pullback_dist(NUFPAR *parser) {
  f32 v = NuFParGetFloat(parser);
  if (v < 0.0f)
    v = 0.0f;
  levelconfig_ldata->cam_pullback_dist = v;
}

// FUNCTION: LEGOBATMAN 0x0060e2c0
void LC_AL_cam_lateral_dist(NUFPAR *parser) {
  f32 v = NuFParGetFloat(parser);
  if (v < 0.0f)
    v = 0.0f;
  levelconfig_ldata->cam_lateral_dist = v;
}

// FUNCTION: LEGOBATMAN 0x0060e310
void LC_AL_cam_look_rot_mul(NUFPAR *parser) {
  f32 v = NuFParGetFloat(parser);
  levelconfig_ldata->cam_look_rot_mul_y = v;
  levelconfig_ldata->cam_look_rot_mul_x = v;
}

// FUNCTION: LEGOBATMAN 0x0060e340
void LC_AL_cam_look_rot_mul_x(NUFPAR *parser) {
  levelconfig_ldata->cam_look_rot_mul_x = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e360
void LC_AL_cam_look_rot_mul_y(NUFPAR *parser) {
  levelconfig_ldata->cam_look_rot_mul_y = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e380
void LC_AL_campos_seek(NUFPAR *parser) {
  levelconfig_ldata->campos_seek = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e3a0
void LC_AL_camang_seek(NUFPAR *parser) {
  levelconfig_ldata->camang_seek = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e3c0
void LC_AL_shadowtype(NUFPAR *parser) {
  levelconfig_ldata->shadowtype = NuFParGetInt(parser);
}

// Keeps LC_AL_SetFlags alive and static until a caller of it is in this file.
void Unk_InlineUser_0060dce0(NUFPAR *parser, u32 a, u32 b) {
  LC_AL_SetFlags(parser, a);
  LC_AL_SetFlags(parser, b);
}

extern "C" i32 GetSfxId(char *name);

// FUNCTION: LEGOBATMAN 0x0060e3e0
void LC_AL_music(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    levelconfig_ldata->music_tracks[0][0] =
        music_man.GetTrackHandle(1, parser->word_buf);
    levelconfig_ldata->music_tracks[1][0] =
        music_man.GetTrackHandle(2, parser->word_buf);
    levelconfig_ldata->music_tracks[2][0] =
        music_man.GetTrackHandle(0x20, parser->word_buf);
  }
}

// FUNCTION: LEGOBATMAN 0x0060e460
void LC_AL_music_other(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    levelconfig_ldata->music_tracks[0][1] =
        music_man.GetTrackHandle(1, parser->word_buf);
    levelconfig_ldata->music_tracks[1][1] =
        music_man.GetTrackHandle(2, parser->word_buf);
    levelconfig_ldata->music_tracks[2][1] =
        music_man.GetTrackHandle(0x20, parser->word_buf);
  }
}

// FUNCTION: LEGOBATMAN 0x0060e4e0
void LC_AL_sfx_ambient(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0)
    levelconfig_ldata->sfx_ambient = GetSfxId(parser->word_buf);
}

// FUNCTION: LEGOBATMAN 0x0060e510
void LC_AL_conveyor(NUFPAR *fp) {
  while (NuFParGetWord(fp) != 0) {
    if (NuStrICmp(fp->word_buf, "xspeed") == 0) {
      levelconfig_ldata->conveyor_x_speed = NuFParGetFloat(fp);
    } else if (NuStrICmp(fp->word_buf, "zspeed") == 0) {
      levelconfig_ldata->conveyor_z_speed = NuFParGetFloat(fp);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0060e590
void LC_AL_char_clip_dist(NUFPAR *parser) {
  levelconfig_ldata->char_clip_dist = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e5b0
void LevelConfig_AfterLoad(LEVELDATA *level, char *buffer,
                           nufpcomjmp_s *keywords) {
  NUFPAR *parser = NuFParCreateMem("levelafterload", buffer, 0xffff);
  if (parser == 0) {
    return;
  }

  levelconfig_ldata = level;
  NuFParPushCom2(parser, LevelConfig_AfterLoad_GenericKeywords, keywords);
  while (NuFParGetLine(parser) != 0) {
    if (NuFParGetWord(parser) != 0) {
      NuFParInterpretWord(parser);
    }
  }
  NuFParDestroy(parser);

  if (level->blob_shadow_fade_near > level->blob_shadow_fade_far) {
    level->blob_shadow_fade_near = level->blob_shadow_fade_far;
  }
  level->flags |= 1;
}

// FUNCTION: LEGOBATMAN 0x0060e640
void LevelSplines_InitForGame(LEVELSPLINE *splines) {
  LevSplList = splines;
  LEVELSPLINECOUNT = 0;

  if (splines == 0) {
    return;
  }

  for (LEVELSPLINE *spline = splines; spline->name != 0; ++spline) {
    if (levspl_i_start == -1 && NuStrICmp(spline->name, "start") == 0) {
      levspl_i_start = LEVELSPLINECOUNT;
    } else if (levspl_i_startcam == -1 &&
               NuStrICmp(spline->name, "start_cam") == 0) {
      levspl_i_startcam = LEVELSPLINECOUNT;
    }
    ++LEVELSPLINECOUNT;
  }
}

// from saga legoapi/levels.cpp
// FUNCTION: LEGOBATMAN 0x0060e6d0
void LevelSplines_InitForLevel(WORLDINFO_s *world) {
  char name[64];
  i32 i;
  u32 size;
// WORLDINFO +0x2b08, saga camera_splines.
#define splines (*(nugspline_s ***)world->pad6)

  world->buf104.addr = (world->buf104.addr + 3u) & ~3u;
  splines = (nugspline_s **)world->buf104.void_ptr;
  size = LEVELSPLINECOUNT * sizeof(*splines);
  world->buf104.addr += size;
  memset(splines, 0, size);
  if (LevSplList == NULL) {
    return;
  }
  for (i = 0; i < LEVELSPLINECOUNT; ++i) {
    nugscn_s *scene;
    nugspline_s *spline;
    if ((LevSplList[i].area != -1 && world->i124 != LevSplList[i].area) ||
        (LevSplList[i].level != -1 &&
         world->level_idx != LevSplList[i].level)) {
      continue;
    }
    scene =
        *(LevSplList[i].scene != NULL ? LevSplList[i].scene : &world->scn140);
    if (scene != NULL) {
      splines[i] =
          (nugspline_s *)edSpline_SplineFind(world, (char *)LevSplList[i].name);
      if (splines[i] != NULL) {
        if (LevSplList[i].min_points > 0 &&
            splines[i]->length < LevSplList[i].min_points) {
          splines[i] = NULL;
        } else if (LevSplList[i].max_points > 0 &&
                   LevSplList[i].max_points >= LevSplList[i].min_points &&
                   splines[i]->length > LevSplList[i].max_points) {
          splines[i] = NULL;
        }
      }
    }
    if (levspl_i_start != -1) {
      name[0] = '\0';
      if ((Unk60f100Mission *)Mission_Active(NULL) != NULL) {
        NuStrCpy(name, "bounty_start");
      } else if (world->i124 != -1 && (ADataList[world->i124].flags & 0x40) &&
                 RenderHubFromCutscenePlayer != 0) {
        NuStrCpy(name, "shop_start");
      }
      if (name[0] != '\0') {
        spline = NuSplineFind(scene, name);
        if (spline != NULL && spline->length >= 2) {
          splines[levspl_i_start] = spline;
          if (levspl_i_startcam != -1) {
            splines[levspl_i_startcam] = NULL;
          }
        }
      }
    }
  }
#undef splines
}

// FUNCTION: LEGOBATMAN 0x0060e8e0
// LEVELOBJECTMAX is a file static (Mac: local bss); as an extern its store
// was scheduled the same wherever it stood.
void LevelObjects_InitForGame(LEVELOBJECT *tab, VARIPTR *buf, VARIPTR *buf_end,
                              i32 max, i32 name_table_size) {
  LEVOBJREF_FIRSTOBJ = -1;
  LEVOBJREF_LASTOBJ = -1;
  LEVOBJREF_FIRSTREFOBJ = -1;
  LEVOBJREF_LASTREFOBJ = -1;
  LEVELOBJECTMAX = max;
  ObjTabList = tab;
  LEVELOBJECTCOUNT = 0;

  for (; tab->kind != 0xff; ++tab, ++LEVELOBJECTCOUNT) {
    if (tab->reflection == 1) {
      LEVOBJREF_LASTOBJ = LEVELOBJECTCOUNT;
      if (LEVOBJREF_FIRSTOBJ == -1) {
        LEVOBJREF_FIRSTOBJ = LEVELOBJECTCOUNT;
      }
    }
    if (tab->reflection == 2) {
      LEVOBJREF_LASTREFOBJ = LEVELOBJECTCOUNT;
      if (LEVOBJREF_FIRSTREFOBJ == -1) {
        LEVOBJREF_FIRSTREFOBJ = LEVELOBJECTCOUNT;
      }
    }
  }

  const i32 object_range = LEVOBJREF_LASTOBJ - LEVOBJREF_FIRSTOBJ;
  const i32 reflection_range = LEVOBJREF_LASTREFOBJ - LEVOBJREF_FIRSTREFOBJ;
  if (reflection_range < object_range) {
    LEVOBJREF_LASTOBJ = LEVOBJREF_FIRSTOBJ + reflection_range;
  } else if (reflection_range > object_range) {
    LEVOBJREF_LASTREFOBJ = LEVOBJREF_FIRSTREFOBJ + object_range;
  }

  if (name_table_size > 0) {
    u8 *table = buf->u8_ptr;
    ExtraLevelObject_NameTable = (char *)table;
    table += name_table_size;
    buf->u8_ptr = table;
    if (table < buf_end->u8_ptr) {
      ExtraLevelObject_NameTableSize = name_table_size;
      return;
    }
    ExtraLevelObject_NameTableSize = name_table_size;
    Unk_0060d010(name_table_size);
  }
}

// FUNCTION: LEGOBATMAN 0x0060e9c0
i32 LevelObject_AddExtra(char *name, i32 kind) {
  if (LEVELOBJECTCOUNT >= LEVELOBJECTMAX)
    return 0;
  if (ExtraLevelObject_NameTable == 0)
    return 0;
  i32 nameLen = NuStrLen(name);
  i32 index = ExtraLevelObject_NameTableIndex;
  if (index + nameLen + 1 >= ExtraLevelObject_NameTableSize)
    return 0;
  ObjTabList[LEVELOBJECTCOUNT].kind = (u8)kind;
  char *nameDest = ExtraLevelObject_NameTable + index;
  ObjTabList[LEVELOBJECTCOUNT].name = nameDest;
  LEVELOBJECTCOUNT++;
  EXTRALEVELOBJECTCOUNT++;
  NuStrCpy(nameDest, name);
  ExtraLevelObject_NameTableIndex += nameLen + 1;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0060ec80
i32 LevelObject_FindIndexFromName(char *name) {
  if (ObjTabList == 0)
    return -1;
  for (i32 i = 0; i < LEVELOBJECTCOUNT; i++) {
    if (NuStrICmp(ObjTabList[i].name, name) == 0) {
      return i;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x0060ecd0
void LevObj_FixUpPlatIDs(WORLDINFO_s *scene) {
  i32 i;
  if (ObjTabList != 0) {
    for (i = 0; i < LEVELOBJECTCOUNT; i++) {
      scene->lev_objs[i].platform_id = (i16)0xffff;
      if (scene->terrain != 0 &&
          NuSpecialExistsFn(&scene->lev_objs[i].special) != 0 &&
          ObjTabList[i].kind == 1) {
        scene->lev_objs[i].platform_id =
            FindPlatInst(NuSpecialGetInstanceix(&scene->lev_objs[i].special));
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0060ed60
void *LevObj_FindByPlatID(WORLDINFO_s *world, i32 platform_id) {
  LEVEL_OBJECT_RUNTIME_s *object = world->lev_objs;
  i32 i;
  for (i = 0; i < LEVELOBJECTCOUNT; ++i, ++object) {
    if (object->platform_id == platform_id) {
      return object;
    }
  }
  return NULL;
}

// from saga-pc legoapi/levels.cpp
// FUNCTION: LEGOBATMAN 0x0060eda0
char *LevelObject_FindNameFromIndex(i32 index) {
  char *name = "";
  if (ObjTabList == NULL || index < 0 || index >= LEVELOBJECTCOUNT) {
    return name;
  }
  name = ObjTabList[index].name;
  return name;
}

// from saga-pc legoapi/levels.cpp
// FUNCTION: LEGOBATMAN 0x0060edd0
i32 LevelObject_GetReflection(i32 index) {
  if (index != -1 && index >= LEVOBJREF_FIRSTOBJ &&
      index <= LEVOBJREF_LASTOBJ) {
    return LEVOBJREF_FIRSTREFOBJ - LEVOBJREF_FIRSTOBJ + index;
  }
  return index;
}

// from saga-pc legoapi/levels.cpp
// FUNCTION: LEGOBATMAN 0x0060ee00
i32 LevelObject_FindIndexFromName_RefOnly(char *name) {
  i32 end;
  i32 i;
  if (ObjTabList == NULL) {
    return -1;
  }
  if (LEVOBJREF_FIRSTOBJ == -1) {
    return -1;
  }
  end = LEVOBJREF_LASTOBJ - LEVOBJREF_FIRSTOBJ + 1;
  for (i = LEVOBJREF_FIRSTOBJ; i < end; ++i) {
    if (NuStrICmp(ObjTabList[i].name, name) == 0) {
      return i;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x0060ee60
void Level_LoadConfigFile(WORLDINFO_s *world) {
  char name[128];

  ConfigBuffer[0] = '\0';
  NuSPrintf(name, "%s.txt", world->config_file);

  world->buf104.addr = (world->buf104.addr + 3) & ~3;
  i32 bytesRead = NuFileLoadBuffer(name, world->buf104.void_ptr, 0x10000);
  world->config_count = bytesRead;
  if (bytesRead > 0) {
    ((char *)world->buf104.void_ptr)[bytesRead] = '\0';
    bytesRead =
        Text_StripComments((char *)world->buf104.void_ptr, ConfigBuffer, 1);
    world->config_count = bytesRead;
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_levels_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
  v[2] = NuFabs(a);
  v[5] = NuFsign(a);
  NuVec4Copy(v + 4, v);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_00512800(f32 *v, i32 i) {
  NuMtxSetTransInline(v + 16, v);
}

struct Unk0060efa0Vt {
  char pad0[0x80];
  void (*callback)(void *);
};
struct Unk0060efa0Obj {
  char pad0[0x12c];
  Unk0060efa0Vt *vt;
};

extern f32 DoubleScoreTime;
extern i32 g_unk00aca418;
void GameAudio_PlaySfxAndSetVolume(i32 sfx, nuvec_s *position, f32 volume);
u64 Cheats_CheckFlags(u64 flags);

struct Unk0060ef10Vt {
  char pad0[0x78];
  void (*callback)(void *);
};
struct Unk0060ef10Obj {
  char pad0[0x12c];
  Unk0060ef10Vt *vt;
};
// FUNCTION: LEGOBATMAN 0x0060ef10
void FUN_0060ef10(Unk0060ef10Obj *obj) {
  void (*cb)(void *) = obj->vt->callback;
  if (cb != NULL) {
    cb(obj);
  }
  if (DoubleScoreTime > 0.0f) {
    i32 a = (i32)(GameTimer.time_elapsed * 2.0);
    i32 b = (i32)(GameTimer.last_time_elapsed * 2.0);
    if (a != b) {
      GameAudio_PlaySfxAndSetVolume(0x48, 0, DoubleScoreTime);
    }
  }
  if (g_unk00aca418 == 0 && Cheats_CheckFlags(0x2000) != 0) {
    g_unk00aca418 = 1;
  }
}

// FUNCTION: LEGOBATMAN 0x0060efa0
void FUN_0060efa0(Unk0060efa0Obj *obj) {
  void (*cb)(void *) = obj->vt->callback;
  if (cb != NULL) {
    cb(obj);
  }
}

extern i32 g_unk00ab39e0;
// GLOBAL: LEGOBATMAN 0x00aca89c
extern LEVELDATA *NewLData;
// FUNCTION: LEGOBATMAN 0x0060efc0
void GoToNewLevel(i32 level_index) {
  NewLData = &LDataList[level_index];
  if (g_unk00ab39d0.current != -1) {
    g_unk00ab39e0 = 1;
  }
}

extern i32 g_unk00a97d5c;
extern i32 FreePlay;
LEVELDATA *Area_FindStatusLevel(AREADATA *area, i32 *indexDest);

// FUNCTION: LEGOBATMAN 0x0060eff0
void CompleteLevel(WORLDINFO_s *world) {
  LEVELDATA *level;

  level = NewLData;
  g_unk00a97d5c = 1;
  if (level == NULL || ((level->flags & 0xe0) != 0 && FreePlay != 0)) {
    level = Area_FindStatusLevel(world->area, NULL);
    NewLData = level;
  }
  if (g_unk00ab39d0.current != -1) {
    g_unk00ab39e0 = 1;
  }
}

// GLOBAL: LEGOBATMAN 0x00acb710
extern GameObject_s *g_unk00acb710; // CutDeadVehiclePlayer
// GLOBAL: LEGOBATMAN 0x00ab089c
extern u32 ResetBits;
// GLOBAL: LEGOBATMAN 0x00ab3980
extern GameObject_s *player;
// GLOBAL: LEGOBATMAN 0x00ab3984
extern GameObject_s *player2;
// GLOBAL: LEGOBATMAN 0x009c5a5c
extern i32 g_unk009c5a5c;
// GLOBAL: LEGOBATMAN 0x009c5a58
extern i32 g_unk009c5a58;
// GLOBAL: LEGOBATMAN 0x009652c4
extern i32 pickup_gizmotype_id;
extern WORLDINFO_s *WORLD;
void *NewCutScene(void *info, struct cutsys_s *system, char *name);
void NewGameMode();
void GizmoTypeStoreProgress(GIZMOSYS_s *gizmo_sys, void *world,
                            i32 progress_index, i32 type_id, char *name);

// FUNCTION: LEGOBATMAN 0x0060f050
void FUN_0060f050(WORLDINFO_s *world, char *cutscene) {
  g_unk00acb710 = NULL;
  if (world != NULL && ((void *(*)(void *, void *, char *, i32))NewCutScene)(
                           NULL, world->cutscene_sys, cutscene, 0) != NULL) {
    ResetBits |= 7;
    if (player != NULL && ((u8 *)player)[0x257] != 0) {
      g_unk00acb710 = player;
    } else if (player2 != NULL && ((u8 *)player2)[0x257] != 0) {
      g_unk00acb710 = player2;
    }
    g_unk009c5a5c = 1;
  } else {
    NewGameMode();
    ResetBits |= 0x17;
    g_unk009c5a58 = 1;
    g_unk00a97d5c = 1;
    GizmoTypeStoreProgress(WORLD->gizmoSys2b0c, WORLD,
                           ((i8 *)WORLD->current_level)[0xd8],
                           pickup_gizmotype_id, NULL);
  }
}

struct Unk5dfbd0;
Unk5dfbd0 *FUN_005dfbd0(i32 id);
// GLOBAL: LEGOBATMAN 0x00aca880
extern i32 g_unk00aca880[4];
// GLOBAL: LEGOBATMAN 0x00aca840
extern f32 LevTime[16];
extern f32 FRAMETIME;

struct Unk60f100Mission {
  char pad0[0x12];
  i8 v;
};
// GLOBAL: LEGOBATMAN 0x00ac6f40
extern void (*g_unk00ac6f40)(void);
extern i32 g_unk00ab39e4;
extern WORLDINFO_s *WORLD;
extern i32 g_unk009cae34;
// GLOBAL: LEGOBATMAN 0x00963274
extern i32 g_unk00963274;
// GLOBAL: LEGOBATMAN 0x00aca900
extern i32 g_unk00aca900;
extern i32 SuperStory;
extern i32 SuperStoryEpisode;
// GLOBAL: LEGOBATMAN 0x0096389c
extern i32 hub_from_superstory;
// GLOBAL: LEGOBATMAN 0x009638a0
extern i32 g_unk009638a0;
// GLOBAL: LEGOBATMAN 0x00aca8a0
extern LEVELDATA *PrevLevelData;
void Unk_00719d90Set(i32 v);
void Door_Reset();

// FUNCTION: LEGOBATMAN 0x0060f100
void FUN_0060f100(LEVELDATA *cur, i32 b, i32 c, i32 d) {
  if (g_unk00ac6f40 != NULL) {
    g_unk00ac6f40();
  }
  if (g_unk00ab39e4 == 0) {
    Unk_00719d90Set(1);
    g_unk00ab39d0.abort = 1;
    g_unk00ab39e4 = 1;
  }
  Door_Reset();
  NewLData = cur;
  g_unk009cae34 = 1;
  g_unk00963274 = b;
  g_unk00aca900 = c;
  (*(i32 *)&PrevLevelData) = 0;
  if (WORLD->area == NULL || !(WORLD->area->flags & 0x40)) {
    if (SuperStory != 0) {
      hub_from_superstory = SuperStoryEpisode;
    } else {
      Unk60f100Mission *m = (Unk60f100Mission *)Mission_Active(NULL);
      if (m != NULL && NewLData != NULL &&
          (*(u32 *)((u8 *)NewLData + 0x64) & 0x1000000)) {
        g_unk009638a0 = m->v;
      }
    }
  }
}

i32 Players_AveragePos(struct nuvec_s *position,
                       struct SOCKPOSITION_s *socket_position);
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
extern u8 *FindDoorEntry_00615490(WORLDINFO_s *world, i32 a, i32 b,
                                  nuvec_s *pos);
extern i32 g_unk009608a0;

// FUNCTION: LEGOBATMAN 0x0060f1d0
void LevelStreaming_DoorOverride(WORLDINFO_s *world, LEVELDATA_s *level,
                                 f32 radius, f32 *distance) {
  nuvec_s position;
  if (level != NULL && Players_AveragePos(&position, NULL) != 0) {
    u8 *door = (u8 *)FindDoorEntry_00615490(
        world, -1, *(i16 *)((u8 *)level + 0x62), &position);
    if (door != NULL) {
      f32 distance_squared =
          NuVecDistSqr(&position, (nuvec_s *)(door + 0xd4), NULL);
      if (distance_squared < radius * radius) {
        g_unk009608a0 = *(i16 *)((u8 *)level + 0x62);
        if (distance != NULL) {
          *distance = NuFsqrt(distance_squared);
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0060f270
i32 FUN_0060f270(void) {
  i32 n = 0;
  for (i32 i = 0; i < LEVELCOUNT; i++) {
    if (*(i8 *)((u8 *)&LDataList[i] + 0xab) == -1) {
      if (*(LEVELDATA **)((u8 *)WORLD + 0x12c) == &LDataList[i]) {
        return n;
      }
      n++;
    }
  }
  return -1;
}

struct Unk0060f2c0Menu {
  u8 pad00[0x34];
  i32 index; // 0x34
  u8 pad38[0x64 - 0x38];
  i32 i64; // 0x64
  i32 i68; // 0x68
};

typedef void (*LoadLevelFn0060f2c0)(LEVELDATA *, i32, i32, i32);
void BackupMenu(void);

// FUNCTION: LEGOBATMAN 0x0060f2c0
void FUN_0060f2c0(Unk0060f2c0Menu *menu) {
  if (menu->i64 != 0) {
    i32 n = 0;
    for (i32 i = 0; i < LEVELCOUNT; i++) {
      if (*(i8 *)((u8 *)&LDataList[i] + 0xab) == -1) {
        if (n == menu->index) {
          ((LoadLevelFn0060f2c0)FUN_0060f100)(&LDataList[i], -1, -1, 1);
          return;
        }
        n++;
      }
    }
  } else if (menu->i68 != 0) {
    BackupMenu();
  }
}

struct Unk0060f330Menu {
  u8 pad0[0xa];
  i16 s0a; // 0x0a
  u8 padc[2];
  i16 s0e; // 0x0e
  u8 pad10[2];
  i16 s12; // 0x12
  u8 pad14[0x90 - 0x14];
  f32 f90; // 0x90
  f32 draw_x;
  f32 f98; // 0x98
  u8 pad9c[0xa4 - 0x9c];
  f32 fa4; // 0xa4
};
// GLOBAL: LEGOBATMAN 0x009630d0
extern f32 g_unk009630d0;
// GLOBAL: LEGOBATMAN 0x0099e3cc
extern f32 MENUDY;
// GLOBAL: LEGOBATMAN 0x0099e3e0
extern f32 dme_sy;

// FUNCTION: LEGOBATMAN 0x0060f330
void FUN_0060f330(Unk0060f330Menu *menu) {
  char buf[0x100];
  menu->f90 = g_unk009630d0;
  menu->fa4 = (f32)(menu->s12 - menu->s0e) * MENUDY * menu->f90 * 0.5;
  menu->f98 = (f32)(-menu->s0a) * MENUDY * menu->f90;
  for (i32 i = 0; i < LEVELCOUNT; i++) {
    if (*(i8 *)((u8 *)&LDataList[i] + 0xab) == -1) {
      dme_sy = menu->f90;
      NuStrCpy(buf, LDataList[i].name);
      GameDrawMenuEntry((struct menu_s *)menu, buf);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0060f420
static i32 FUN_0060f420(i32 id, f32 t, i32 idx) {
  switch (((u8 *)g_unk00aca880)[idx]) {
  case 1: {
    f32 ft = FRAMETIME;
    LevTime[0] = LevTime[0] + ft;
    if (LevTime[0] >= t) {
      goto done;
    }
    return 0;
  }
  case 0:
    if (FUN_005dfbd0(id) != 0) {
      if (t <= 0.0f) {
      done:
        ((u8 *)g_unk00aca880)[idx] = 2;
        return 1;
      }
      ((u8 *)g_unk00aca880)[idx] = 1;
    }
    break;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0060f490
void FUN_0060f490(i32 id, i32 idx, f32 t) {
  if (FUN_0060f420(id, t, idx)) {
    CompleteLevel(WORLD);
  }
}

// FUNCTION: LEGOBATMAN 0x0060f4c0
void FUN_0060f4c0(i32 id, i32 idx, f32 t, i32 level) {
  if (FUN_0060f420(id, t, idx)) {
    NewLData = &LDataList[level];
    if (g_unk00ab39d0.current != -1) {
      g_unk00ab39e0 = 1;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0060f510
i32 FUN_0060f510(i32 id, i32 idx, f32 t, char *name) {
  if (FUN_0060f420(id, t, idx)) {
    ((void *(*)(void *, void *, char *, i32))NewCutScene)(
        NULL, WORLD->cutscene_sys, name, 1);
    return 1;
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00aca950
extern LEVELDATA_s *Chapter1IntroALevel;
// GLOBAL: LEGOBATMAN 0x00aca8b4
extern LEVELDATA_s *BatcaveLevelE;
extern LEVELDATA *g_unk00aca8ac;
// GLOBAL: LEGOBATMAN 0x00aca954
extern LEVELDATA_s *GothamStreetsIntroLevel;

extern i32 g_unk009686d4;
struct Trailer004b01d0 {
  char *name;
  i16 *text_id;
};
// GLOBAL: LEGOBATMAN 0x00936e80
extern Trailer004b01d0 g_unk00936e80[];
void FUN_006748a0(const char *name, char *bik, char *sub);
i32 NuFileExists(char *name);

// GLOBAL: LEGOBATMAN 0x00aca910
extern char g_unk00aca910[64];

// FUNCTION: LEGOBATMAN 0x0060f790
i32 FUN_0060f790(void) {
  if (g_unk00aca910[0] == '\0') {
    return -1;
  }
  for (i32 i = 0; i < LEVELCOUNT; i++) {
    if (NuStrICmp(LDataList[i].name, g_unk00aca910) == 0) {
      return i;
    }
  }
  for (i32 j = 0; j < LEVELCOUNT; j++) {
    if (NuStrIStr(LDataList[j].name, g_unk00aca910) != NULL) {
      return j;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x0060f830
void FUN_0060f830() {
  char buf[128];
  i32 v = (i32)Chapter1IntroALevel;
  if (v == 0) {
    v = (i32)BatcaveLevelE;
  }
  NewLData = g_unk00aca8ac;
  if (v != 0 && g_unk00936e80[2].name != 0) {
    FUN_006748a0(g_unk00936e80[2].name, buf, 0);
    if (NuFileExists(buf) != 0) {
      NewLData = (LEVELDATA *)v;
      g_unk009686d4 = 2;
      (*(i32 *)&PrevLevelData) = (i32)GothamStreetsIntroLevel;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0060f8c0
void Unk_0060f8c0(void) {}

// FUNCTION: LEGOBATMAN 0x0060f8d0
void Unk_0060f8d0(char *unused) {}

extern nufpcomjmp_s LevelConfig_AfterLoad_GenericKeywords[59];

extern nufpcomjmp_s LevelConfig_BeforeLoad_GenericKeywords[5];

// GLOBAL: LEGOBATMAN 0x00945d00
extern nufpcomjmp_s g_unk00945d00[7];

// The level globals and reset/update callbacks of the named levels.
struct GravityLevel;
struct Unk005014a0World;
struct Unk4208f0Level;
struct Unk5073f0Sfx;
struct Unk5081e0World;
struct WORLDINFO_s;
struct World00501100;
extern i32 g_unk009ca7bc;
extern i32 g_unk009ca7c0;
// GLOBAL: LEGOBATMAN 0x009ca7d8
extern LEVELDATA *g_unk009ca7d8;
extern i32 g_unk009ca7dc;
// GLOBAL: LEGOBATMAN 0x009ca7e0
extern LEVELDATA *g_unk009ca7e0;
// GLOBAL: LEGOBATMAN 0x009ca7e4
extern LEVELDATA *g_unk009ca7e4;
// GLOBAL: LEGOBATMAN 0x009ca7e8
extern LEVELDATA *g_unk009ca7e8;
extern LEVELDATA_s *g_unk009ca7c4;
// GLOBAL: LEGOBATMAN 0x009ca7c8
extern LEVELDATA *g_unk009ca7c8;
extern LEVELDATA_s *g_unk009ca7cc;
// GLOBAL: LEGOBATMAN 0x009ca7d0
extern LEVELDATA *g_unk009ca7d0;
// GLOBAL: LEGOBATMAN 0x009ca7d4
extern LEVELDATA *g_unk009ca7d4;
// GLOBAL: LEGOBATMAN 0x009ca7ec
extern LEVELDATA *g_unk009ca7ec;
extern void *g_unk009ca7f0;
extern void *g_unk009ca7f4;
extern char *g_unk009ca7f8;
// GLOBAL: LEGOBATMAN 0x009ca7fc
extern LEVELDATA *g_unk009ca7fc;
// GLOBAL: LEGOBATMAN 0x009ca800
extern LEVELDATA *g_unk009ca800;
extern Unk5073f0Sfx *g_unk009ca804;
extern Unk5073f0Sfx *g_unk009ca808;
extern i32 g_unk009ca814;
extern GravityLevel *g_unk009ca810;
extern GravityLevel *g_unk009ca80c;
extern i32 g_unk009ca854;
// GLOBAL: LEGOBATMAN 0x009ca850
extern LEVELDATA *g_unk009ca850;
// GLOBAL: LEGOBATMAN 0x009ca858
extern LEVELDATA *g_unk009ca858;
// GLOBAL: LEGOBATMAN 0x009ca844
extern LEVELDATA *g_unk009ca844;
// GLOBAL: LEGOBATMAN 0x009ca848
extern LEVELDATA *g_unk009ca848;
extern LEVELDATA_s *g_unk009ca84c;
extern GravityLevel *g_unk009ca85c;
extern GravityLevel *g_unk009ca860;
extern GravityLevel *g_unk009ca864;
extern void *g_unk009ca874;
extern GravityLevel *g_unk009ca878;
extern i32 g_unk009ca868;
// GLOBAL: LEGOBATMAN 0x009ca86c
extern LEVELDATA *g_unk009ca86c;
extern Unk4208f0Level *g_unk009ca870;
// GLOBAL: LEGOBATMAN 0x009ca87c
extern LEVELDATA *g_unk009ca87c;
extern i32 g_unk009ca894;
// GLOBAL: LEGOBATMAN 0x009ca898
extern LEVELDATA *g_unk009ca898;
// GLOBAL: LEGOBATMAN 0x009ca89c
extern LEVELDATA *g_unk009ca89c;
extern void *g_unk009ca8a0;
extern char *g_unk009ca88c;
extern void *g_unk009ca890;
// GLOBAL: LEGOBATMAN 0x009ca82c
extern LEVELDATA *g_unk009ca82c;
extern Unk5073f0Sfx *g_unk009ca830;
extern Unk5073f0Sfx *g_unk009ca834;
// GLOBAL: LEGOBATMAN 0x009ca824
extern LEVELDATA *g_unk009ca824;
extern char *g_unk009ca828;
// GLOBAL: LEGOBATMAN 0x009ca818
extern LEVELDATA *g_unk009ca818;
extern char *g_unk009ca81c;
// GLOBAL: LEGOBATMAN 0x009ca820
extern LEVELDATA *g_unk009ca820;
extern LEVELDATA_s *g_unk009ca838;
// GLOBAL: LEGOBATMAN 0x009ca83c
extern LEVELDATA *g_unk009ca83c;
extern char *g_unk009ca840;
extern char *g_unk009ca880;
// GLOBAL: LEGOBATMAN 0x009ca884
extern LEVELDATA *g_unk009ca884;
// GLOBAL: LEGOBATMAN 0x009ca888
extern LEVELDATA *g_unk009ca888;
extern char *g_unk009ca8a4;
extern i32 g_unk009ca8a8;
// GLOBAL: LEGOBATMAN 0x009ca8ac
extern LEVELDATA *g_unk009ca8ac;
// GLOBAL: LEGOBATMAN 0x009ca8b0
extern LEVELDATA *g_unk009ca8b0;
// GLOBAL: LEGOBATMAN 0x009ca8b4
extern LEVELDATA *g_unk009ca8b4;
extern i32 g_unk009ca8b8;
// GLOBAL: LEGOBATMAN 0x009ca8bc
extern LEVELDATA *g_unk009ca8bc;
extern u32 g_unk009ca8c0;
extern LEVELDATA_s *g_unk009ca8c4;
// GLOBAL: LEGOBATMAN 0x009ca8c8
extern LEVELDATA *g_unk009ca8c8;
extern void *g_unk009ca8cc;
void Unk_005073b0(void);
void TheHarbourC_Reset(WORLDINFO_s *world);
void FUN_00507330(void);
void ChemicalWorks_A_Reset(WORLDINFO_s *world_);
void ChemicalWorks_A_Update(WORLDINFO_s *world_);
void FUN_0050dca0(i32 unused);
void Unk_0050dcc0(void);
void ChemicalWorks_C_Reset(WORLDINFO_s *world);
void ChemicalWorks_C_Update(WORLDINFO_s *world);
void Unk_0050e990(void);
void RooftopFlight_A_Reset(WORLDINFO_s *world_);
void RooftopFlight_A_Update(WORLDINFO_s *world);
void Unk_0050f170(void);
void RooftopFlight_B_Reset(WORLDINFO_s *world_);
void RooftopFlight_B_Update(WORLDINFO_s *world);
void Unk_0050f970(void);
void RooftopFlight_C_Reset(WORLDINFO_s *world_);
void RooftopFlight_C_Update(WORLDINFO_s *world);
void SlumsB_Init(WORLDINFO_s *world_);
void SlumsB_Reset(WORLDINFO_s *world_);
void FUN_0050cc30(WORLDINFO_s *world_);
void FUN_0050d330(void);
void SlumsD_Update(WORLDINFO_s *world_);
void Cathedral_A_Reset(WORLDINFO_s *world);
void Cathedral_A_Draw(WORLDINFO_s *world);
void Unk_00501b70(void);
void Cathedral_C_Reset(WORLDINFO_s *world);
void EvilDocks_C_Reset(WORLDINFO_s *world);
void EvilDocks_C_AlwaysUpdate(WORLDINFO_s *world);
void EvilHarbourA_Reset(WORLDINFO_s *world);
void EvilHarbourA_Update(WORLDINFO_s *world);
void EvilHarbourA_End(WORLDINFO_s *world);
void EvilHarbourB_Reset(WORLDINFO_s *world);
void EvilHarbourB_Update(WORLDINFO_s *world);
void EvilHarbourB_End(void *);
void EvilHarbourC_Reset(WORLDINFO_s *world);
void EvilHarbourC_Update(Unk5081e0World *world);
void EvilHarbourC_End(void *);
void NastySewersA_Reset(WORLDINFO_s *world);
void fairgroundBad_a_Init(WORLDINFO_s *world);
void FUN_00511870(WORLDINFO_s *world);
void Unk_00511a10(void);
void Flight_A_Init(struct FLIGHTWORLD_s *world);
void Flight_A_Reset(struct FLIGHTWORLD_s *world);
void Flight_A_Update(struct FLIGHTWORLD_s *world);
void Flight_B_Init(struct FLIGHTWORLD_s *world);
void Flight_B_Reset(struct FLIGHTWORLD_s *world);
void Flight_B_Update(struct FLIGHTWORLD_s *world);
void Flight_C_Init(struct FLIGHTWORLD_s *world);
void Flight_C_Reset(struct FLIGHTWORLD_s *world);
void Flight_C_Update(struct FLIGHTWORLD_s *world);
void FUN_00501100(World00501100 *world);
void FUN_00501270(void);
void FUN_00501370(void);
void Unk_005014a0(Unk005014a0World *world);
// GLOBAL: LEGOBATMAN 0x0093fc70
LEVELFIXUP LevelFixupTable[70] = {
    {"gothamstreets_a", (LEVELDATA **)&g_unk009ca7bc},
    {"gothamstreets_b", (LEVELDATA **)&g_unk009ca7c0},
    {"Factory_A",
     &g_unk009ca7d8,
     {NULL, NULL, NULL, NULL, (LEVELFIXUPFN)Factory_A_Update}},
    {"Factory_C", (LEVELDATA **)&g_unk009ca7dc},
    {"StreetsChase_A",
     &g_unk009ca7e0,
     {NULL, NULL, (LEVELFIXUPFN)Unk_00503940, NULL, (LEVELFIXUPFN)Unk_00506ae0,
      NULL, NULL, (LEVELFIXUPFN)Unk_00503960}},
    {"StreetsChase_C",
     &g_unk009ca7e4,
     {NULL, NULL, (LEVELFIXUPFN)StreetsChase_C_Reset, NULL,
      (LEVELFIXUPFN)FUN_00506af0, NULL, NULL, (LEVELFIXUPFN)Unk_00503a30}},
    {"StreetsChase_D",
     &g_unk009ca7e8,
     {NULL, NULL, (LEVELFIXUPFN)StreetsChase_D_Reset, NULL,
      (LEVELFIXUPFN)FUN_00506c50, NULL, NULL, (LEVELFIXUPFN)Unk_00503ac0}},
    {"botanicgardens_b",
     &g_unk009ca7c4,
     {NULL, NULL, (LEVELFIXUPFN)BotanicGardens_B_Reset, NULL,
      (LEVELFIXUPFN)FUN_00504160}},
    {"botanicgardens_c",
     &g_unk009ca7c8,
     {NULL, NULL, (LEVELFIXUPFN)FUN_005042e0}},
    {"botanicgardens_d",
     &g_unk009ca7cc,
     {NULL, NULL, (LEVELFIXUPFN)FUN_00504300, NULL,
      (LEVELFIXUPFN)BotanicGardens_D_Update}},
    {"fortblox_b",
     &g_unk009ca7d0,
     {NULL, (LEVELFIXUPFN)FortBloxHero_B_Init,
      (LEVELFIXUPFN)FortBloxHero_B_Reset, NULL,
      (LEVELFIXUPFN)FortBloxHero_B_Update}},
    {"fortblox_c",
     &g_unk009ca7d4,
     {NULL, (LEVELFIXUPFN)Unk_00502e70, (LEVELFIXUPFN)FortBloxHero_C_Reset,
      NULL, (LEVELFIXUPFN)FortBloxHero_C_Update}},
    {"rooftops_a", &g_unk009ca7ec},
    {"rooftops_b",
     (LEVELDATA **)&g_unk009ca7f0,
     {NULL, NULL, (LEVELFIXUPFN)RoofTops_B_Reset, NULL,
      (LEVELFIXUPFN)RoofTops_B_Update}},
    {"rooftops_c", (LEVELDATA **)&g_unk009ca7f4},
    {"TheHarbour_a",
     (LEVELDATA **)&g_unk009ca7f8,
     {NULL, NULL, NULL, NULL, (LEVELFIXUPFN)Unk_005073b0}},
    {"TheHarbour_b",
     &g_unk009ca7fc,
     {NULL, NULL, NULL, NULL, (LEVELFIXUPFN)Unk_005073b0}},
    {"TheHarbour_c",
     &g_unk009ca800,
     {NULL, NULL, (LEVELFIXUPFN)TheHarbourC_Reset, NULL,
      (LEVELFIXUPFN)FUN_0050bcc0, (LEVELFIXUPFN)FUN_00507330}},
    {"TheHarbour_Outro", (LEVELDATA **)&g_unk009ca804},
    {"TheHarbour_status", (LEVELDATA **)&g_unk009ca808},
    {"sewers_d", (LEVELDATA **)&g_unk009ca814},
    {"Zoo_d",
     (LEVELDATA **)&g_unk009ca810,
     {NULL, (LEVELFIXUPFN)Zoo_D_Init, (LEVELFIXUPFN)Zoo_D_Reset, NULL,
      (LEVELFIXUPFN)FUN_00508e60}},
    {"Arctic_d",
     (LEVELDATA **)&g_unk009ca80c,
     {NULL, NULL, (LEVELFIXUPFN)Spinner2_Init, NULL, (LEVELFIXUPFN)FUN_0050a8c0,
      (LEVELFIXUPFN)FUN_0050a920}},
    {"ChemicalWorks_a",
     (LEVELDATA **)&g_unk009ca854,
     {NULL, NULL, (LEVELFIXUPFN)ChemicalWorks_A_Reset, NULL,
      (LEVELFIXUPFN)ChemicalWorks_A_Update}},
    {"ChemicalWorks_b",
     &g_unk009ca850,
     {NULL, NULL, (LEVELFIXUPFN)FUN_0050dca0, NULL,
      (LEVELFIXUPFN)Unk_0050dcc0}},
    {"ChemicalWorks_c",
     &g_unk009ca858,
     {NULL, NULL, (LEVELFIXUPFN)ChemicalWorks_C_Reset, NULL,
      (LEVELFIXUPFN)ChemicalWorks_C_Update}},
    {"fairground_a", &g_unk009ca844},
    {"fairground_c",
     &g_unk009ca848,
     {NULL, NULL, (LEVELFIXUPFN)Fairground_C_Reset, NULL, NULL,
      (LEVELFIXUPFN)Fairground_C_AlwaysUpdate}},
    {"fairground_outro", &g_unk009ca84c},
    {"RooftopFlight_A",
     (LEVELDATA **)&g_unk009ca85c,
     {NULL, (LEVELFIXUPFN)Unk_0050e990, (LEVELFIXUPFN)RooftopFlight_A_Reset,
      NULL, (LEVELFIXUPFN)RooftopFlight_A_Update}},
    {"RooftopFlight_B",
     (LEVELDATA **)&g_unk009ca860,
     {NULL, (LEVELFIXUPFN)Unk_0050f170, (LEVELFIXUPFN)RooftopFlight_B_Reset,
      NULL, (LEVELFIXUPFN)RooftopFlight_B_Update}},
    {"RooftopFlight_C",
     (LEVELDATA **)&g_unk009ca864,
     {NULL, (LEVELFIXUPFN)Unk_0050f970, (LEVELFIXUPFN)RooftopFlight_C_Reset,
      NULL, (LEVELFIXUPFN)RooftopFlight_C_Update}},
    {"Slums_b",
     (LEVELDATA **)&g_unk009ca874,
     {NULL, (LEVELFIXUPFN)SlumsB_Init, (LEVELFIXUPFN)SlumsB_Reset, NULL,
      (LEVELFIXUPFN)FUN_0050cc30, NULL, (LEVELFIXUPFN)FUN_0050d330}},
    {"Slums_d",
     (LEVELDATA **)&g_unk009ca878,
     {NULL, NULL, NULL, NULL, (LEVELFIXUPFN)SlumsD_Update}},
    {"cathedral_a",
     (LEVELDATA **)&g_unk009ca868,
     {NULL, NULL, (LEVELFIXUPFN)Cathedral_A_Reset, NULL, NULL, NULL,
      (LEVELFIXUPFN)Cathedral_A_Draw}},
    {"cathedral_b", &g_unk009ca86c, {NULL, NULL, (LEVELFIXUPFN)Unk_00501b70}},
    {"cathedral_c",
     (LEVELDATA **)&g_unk009ca870,
     {NULL, NULL, (LEVELFIXUPFN)Cathedral_C_Reset}},
    {"evilicecream_a", &g_unk009ca87c},
    {"botanicvillain_b",
     (LEVELDATA **)&g_unk009ca894,
     {NULL, NULL, (LEVELFIXUPFN)BotanicVillain_B_Reset, NULL,
      (LEVELFIXUPFN)BotanicVillain_B_Update}},
    {"botanicvillain_e",
     &g_unk009ca898,
     {NULL, NULL, (LEVELFIXUPFN)FUN_005056d0}},
    {"waynevillain_d",
     &g_unk009ca89c,
     {NULL, NULL, (LEVELFIXUPFN)WayneVillainD_Reset, NULL,
      (LEVELFIXUPFN)FUN_00503d50}},
    {"waynevillain_e",
     (LEVELDATA **)&g_unk009ca8a0,
     {NULL, NULL, NULL, NULL, (LEVELFIXUPFN)WayneVillainE_Update}},
    {"fortbloxvillain_a",
     (LEVELDATA **)&g_unk009ca88c,
     {NULL, NULL, (LEVELFIXUPFN)FortBloxVillain_A_Reset, NULL,
      (LEVELFIXUPFN)FUN_00505100}},
    {"fortbloxvillain_d", (LEVELDATA **)&g_unk009ca890},
    {"evil_docks_c",
     &g_unk009ca82c,
     {NULL, NULL, (LEVELFIXUPFN)EvilDocks_C_Reset, NULL, NULL,
      (LEVELFIXUPFN)EvilDocks_C_AlwaysUpdate}},
    {"Evil_Docks_Outro", (LEVELDATA **)&g_unk009ca830},
    {"Evil_docks_status", (LEVELDATA **)&g_unk009ca834},
    {"RoofBottoms_A",
     &g_unk009ca824,
     {NULL, (LEVELFIXUPFN)FUN_00509160, (LEVELFIXUPFN)RoofBottoms_A_Reset, NULL,
      (LEVELFIXUPFN)RoofBottoms_A_Update, NULL, NULL, NULL,
      (LEVELFIXUPFN)Unk_DestroyLight_00509140}},
    {"RoofBottoms_B",
     (LEVELDATA **)&g_unk009ca828,
     {NULL, (LEVELFIXUPFN)DeathStarBattleDReset,
      (LEVELFIXUPFN)RoofBottoms_B_Reset, NULL, (LEVELFIXUPFN)FUN_0050a6a0}},
    {"EvilHarbour_a",
     &g_unk009ca818,
     {NULL, NULL, (LEVELFIXUPFN)EvilHarbourA_Reset, NULL,
      (LEVELFIXUPFN)EvilHarbourA_Update, NULL, NULL, NULL, NULL,
      (LEVELFIXUPFN)EvilHarbourA_End}},
    {"EvilHarbour_b",
     (LEVELDATA **)&g_unk009ca81c,
     {NULL, NULL, (LEVELFIXUPFN)EvilHarbourB_Reset, NULL,
      (LEVELFIXUPFN)EvilHarbourB_Update, NULL, NULL, NULL, NULL,
      (LEVELFIXUPFN)EvilHarbourB_End}},
    {"EvilHarbour_c",
     &g_unk009ca820,
     {NULL, NULL, (LEVELFIXUPFN)EvilHarbourC_Reset, NULL,
      (LEVELFIXUPFN)EvilHarbourC_Update, NULL, NULL, NULL, NULL,
      (LEVELFIXUPFN)EvilHarbourC_End}},
    {"nastysewers_a",
     &g_unk009ca838,
     {NULL, NULL, (LEVELFIXUPFN)NastySewersA_Reset}},
    {"nastysewers_b", &g_unk009ca83c},
    {"nastysewers_c",
     (LEVELDATA **)&g_unk009ca840,
     {NULL, (LEVELFIXUPFN)NastySewersC_Init}},
    {"evilarctic_a",
     (LEVELDATA **)&g_unk009ca880,
     {NULL, (LEVELFIXUPFN)EvilArctic_A_Init, NULL, NULL,
      (LEVELFIXUPFN)FUN_0050ab50, NULL, NULL, NULL,
      (LEVELFIXUPFN)FUN_0050a9a0}},
    {"evilarctic_b", &g_unk009ca884},
    {"evilarctic_c",
     &g_unk009ca888,
     {NULL, (LEVELFIXUPFN)EvilArctic_C_Init, NULL, NULL,
      (LEVELFIXUPFN)EvilArctic_C_Update, NULL, NULL, NULL,
      (LEVELFIXUPFN)FUN_0050aef0}},
    {"fairgroundbad_a",
     (LEVELDATA **)&g_unk009ca8a4,
     {NULL, (LEVELFIXUPFN)fairgroundBad_a_Init, NULL, NULL,
      (LEVELFIXUPFN)FUN_00511870, NULL, (LEVELFIXUPFN)Unk_00511a10}},
    {"fairgroundbad_c", (LEVELDATA **)&g_unk009ca8a8},
    {"EvilSlums_A",
     &g_unk009ca8ac,
     {NULL, (LEVELFIXUPFN)Unk_00510300, (LEVELFIXUPFN)EvilSlums_A_Reset, NULL,
      (LEVELFIXUPFN)FUN_00510220, NULL, NULL, (LEVELFIXUPFN)FUN_00510310}},
    {"EvilSlums_C",
     &g_unk009ca8b0,
     {NULL, (LEVELFIXUPFN)FUN_005103a0, (LEVELFIXUPFN)Unk_005104d0, NULL,
      (LEVELFIXUPFN)Unk_005104e0, NULL, (LEVELFIXUPFN)Unk_005104f0, NULL, NULL,
      (LEVELFIXUPFN)Unk_00510500}},
    {"EvilSlums_D",
     &g_unk009ca8b4,
     {NULL, (LEVELFIXUPFN)Unk_00510530, (LEVELFIXUPFN)EvilSlums_D_Reset, NULL,
      (LEVELFIXUPFN)FUN_00510d90, NULL, (LEVELFIXUPFN)Unk_00510f40,
      (LEVELFIXUPFN)FUN_00510930}},
    {"Flight_A",
     (LEVELDATA **)&g_unk009ca8b8,
     {NULL, (LEVELFIXUPFN)Flight_A_Init, (LEVELFIXUPFN)Flight_A_Reset, NULL,
      (LEVELFIXUPFN)Flight_A_Update}},
    {"Flight_B",
     &g_unk009ca8bc,
     {NULL, (LEVELFIXUPFN)Flight_B_Init, (LEVELFIXUPFN)Flight_B_Reset, NULL,
      (LEVELFIXUPFN)Flight_B_Update}},
    {"Flight_C",
     (LEVELDATA **)&g_unk009ca8c0,
     {NULL, (LEVELFIXUPFN)Flight_C_Init, (LEVELFIXUPFN)Flight_C_Reset, NULL,
      (LEVELFIXUPFN)Flight_C_Update}},
    {"EvilCathedral_C", &g_unk009ca8c4},
    {"TTBatIdent",
     &g_unk009ca8c8,
     {NULL, (LEVELFIXUPFN)FUN_00501100, NULL, NULL, NULL,
      (LEVELFIXUPFN)FUN_00501270, NULL, NULL, (LEVELFIXUPFN)FUN_00501370}},
    {"ArkhamAsylum_B",
     (LEVELDATA **)&g_unk009ca8cc,
     {NULL, NULL, (LEVELFIXUPFN)ArkhamAsylum_B_Reset, NULL,
      (LEVELFIXUPFN)Unk_005014a0}},
    {NULL}};

// GLOBAL: LEGOBATMAN 0x0085e144
extern f32 g_unk0085e144[4];
// GLOBAL: LEGOBATMAN 0x0085f558
extern i32 g_unk0085f558[6];
// GLOBAL: LEGOBATMAN 0x0085f574
extern f32 g_unk0085f574[2];
// GLOBAL: LEGOBATMAN 0x0085f688
extern Unk00515dd0Col g_unk0085f688;
// GLOBAL: LEGOBATMAN 0x0085f694
extern Unk00515dd0Col g_unk0085f694;
// GLOBAL: LEGOBATMAN 0x009454f8
extern f32 g_unk009454f8;
// GLOBAL: LEGOBATMAN 0x009454fc
extern nuvec_s g_unk009454fc;
// GLOBAL: LEGOBATMAN 0x00945508
extern f32 g_unk00945508;
// GLOBAL: LEGOBATMAN 0x0094550c
extern f32 g_unk0094550c;
// GLOBAL: LEGOBATMAN 0x009455e4
extern i32 g_unk009455e4;
// GLOBAL: LEGOBATMAN 0x009455e8
extern f32 g_unk009455e8;
// GLOBAL: LEGOBATMAN 0x009455ec
extern f32 g_unk009455ec;
// GLOBAL: LEGOBATMAN 0x009455f0
extern f32 g_unk009455f0;
// GLOBAL: LEGOBATMAN 0x009455f4
extern f32 g_unk009455f4;
// GLOBAL: LEGOBATMAN 0x009455fc
extern nuvec_s g_unk009455fc;
// GLOBAL: LEGOBATMAN 0x00945614
extern nuvec_s g_unk00945614;
// GLOBAL: LEGOBATMAN 0x00945624
extern f32 g_unk00945624;
// GLOBAL: LEGOBATMAN 0x0094562c
extern f32 g_unk0094562c;
// GLOBAL: LEGOBATMAN 0x009456d0
extern f32 g_unk009456d0;
// GLOBAL: LEGOBATMAN 0x009456d4
extern f32 g_unk009456d4;
// GLOBAL: LEGOBATMAN 0x009456d8
extern f32 g_unk009456d8;
// GLOBAL: LEGOBATMAN 0x00945714
extern f32 g_unk00945714;
// GLOBAL: LEGOBATMAN 0x00945734
extern f32 g_unk00945734;
// GLOBAL: LEGOBATMAN 0x00945738
extern f32 g_unk00945738;
// GLOBAL: LEGOBATMAN 0x0094573c
extern f32 g_unk0094573c;
// GLOBAL: LEGOBATMAN 0x0094574c
extern NUVEC g_unk0094574c;
// GLOBAL: LEGOBATMAN 0x00945ca0
extern f32 g_unk00945ca0;
// GLOBAL: LEGOBATMAN 0x00945ca4
extern f32 g_unk00945ca4;
// GLOBAL: LEGOBATMAN 0x00945ca8
extern f32 g_unk00945ca8;
// GLOBAL: LEGOBATMAN 0x00945ce4
extern char *g_shopIconNames[7];
// GLOBAL: LEGOBATMAN 0x00945d00
extern nufpcomjmp_s g_unk00945d00[7];
// GLOBAL: LEGOBATMAN 0x00945d40
extern f32 g_unk00945d40;
// GLOBAL: LEGOBATMAN 0x00945d44
extern f32 g_unk00945d44;
// GLOBAL: LEGOBATMAN 0x00945d48
extern f32 g_unk00945d48;
// GLOBAL: LEGOBATMAN 0x00945d60
extern f32 g_unk00945d60;
// GLOBAL: LEGOBATMAN 0x00945d64
extern f32 g_unk00945d64;
// GLOBAL: LEGOBATMAN 0x00945d68
extern f32 g_unk00945d68;
// GLOBAL: LEGOBATMAN 0x00945df0
extern f32 g_unk00945df0;
// GLOBAL: LEGOBATMAN 0x00945df4
extern f32 g_unk00945df4;
// GLOBAL: LEGOBATMAN 0x00945df8
extern f32 g_unk00945df8;
// GLOBAL: LEGOBATMAN 0x00945e3c
extern f32 g_unk00945e3c;
// GLOBAL: LEGOBATMAN 0x00945e40
extern u8 g_unk00945e40[8];
// GLOBAL: LEGOBATMAN 0x009ce7a4
extern nuhspecial_s g_unk009ce7a4;
// GLOBAL: LEGOBATMAN 0x009ce7b8
extern nuhspecial_s g_unk009ce7b8;
// GLOBAL: LEGOBATMAN 0x009ce7c4
extern nuhspecial_s g_unk009ce7c4;
// GLOBAL: LEGOBATMAN 0x009ce7d0
extern i32 g_unk009ce7d0;
// GLOBAL: LEGOBATMAN 0x009ce7d4
extern i32 g_unk009ce7d4;
// GLOBAL: LEGOBATMAN 0x009ce7d8
extern i32 g_unk009ce7d8;
// GLOBAL: LEGOBATMAN 0x009ce7dc
extern i32 g_unk009ce7dc;
// GLOBAL: LEGOBATMAN 0x009ce7f0
extern nuvec_s g_unk009ce7f0;
// GLOBAL: LEGOBATMAN 0x009ce808
extern nuvec_s g_unk009ce808;
// GLOBAL: LEGOBATMAN 0x009ce854
extern f32 g_unk009ce854;
// GLOBAL: LEGOBATMAN 0x009ce858
extern GameObject_s *g_unk009ce858;
// GLOBAL: LEGOBATMAN 0x009ce864
extern nuvec_s g_unk009ce864;
// GLOBAL: LEGOBATMAN 0x009ce870
extern Unk505b70Entry g_unk009ce870[10];
// GLOBAL: LEGOBATMAN 0x009ce8c0
extern GIZAIMESSAGE_s *g_unk009ce8c0;
// GLOBAL: LEGOBATMAN 0x009ce8c4
extern nuhspecial_s g_unk009ce8c4;
// GLOBAL: LEGOBATMAN 0x009ce8d0
extern f32 g_unk009ce8d0;
// GLOBAL: LEGOBATMAN 0x009ce8e0
extern nuvec_s g_unk009ce8e0;
// GLOBAL: LEGOBATMAN 0x009ce8f0
extern i32 g_unk009ce8f0;
// GLOBAL: LEGOBATMAN 0x009ce8f8
extern nuhspecial_s g_unk009ce8f8;
// GLOBAL: LEGOBATMAN 0x009ce904
extern f32 g_unk009ce904;
// GLOBAL: LEGOBATMAN 0x009ce908
extern nuhspecial_s g_unk009ce908;
// GLOBAL: LEGOBATMAN 0x009ce914
extern nuhspecial_s g_unk009ce914;
// GLOBAL: LEGOBATMAN 0x009ce920
extern numtx_s g_unk009ce920;
// GLOBAL: LEGOBATMAN 0x009ce960
extern nuhspecial_s g_unk009ce960;
// GLOBAL: LEGOBATMAN 0x009ce96c
extern nuvec_s g_unk009ce96c;
// GLOBAL: LEGOBATMAN 0x009ce978
extern nuvec_s g_unk009ce978;
// GLOBAL: LEGOBATMAN 0x009ce984
extern GIZAIMESSAGE_s *g_unk009ce984;
// GLOBAL: LEGOBATMAN 0x009ce988
extern void *g_unk009ce988;
// GLOBAL: LEGOBATMAN 0x009ce994
extern nuhspecial_s g_unk009ce994;
// GLOBAL: LEGOBATMAN 0x009ce9a0
extern numtx_s g_unk009ce9a0;
// GLOBAL: LEGOBATMAN 0x009ce9e0
extern nuhspecial_s g_unk009ce9e0;
// GLOBAL: LEGOBATMAN 0x009cea00
extern i32 g_unk009cea00;
// GLOBAL: LEGOBATMAN 0x009ceacc
extern TRENCHRUN_s trenchrun;
// GLOBAL: LEGOBATMAN 0x009ceaec
extern Unk0050b6a0Obj *g_unk009ceaec;
// GLOBAL: LEGOBATMAN 0x009ceb7c
extern i32 g_unk507d70_boss_state;
// GLOBAL: LEGOBATMAN 0x009ceb80
extern AIAREA_s *g_unk507d70_boss_area;
// GLOBAL: LEGOBATMAN 0x009ceb84
extern GIZAIMESSAGE_s *g_unk507d70_attack_message;
// GLOBAL: LEGOBATMAN 0x009cec00
extern EvilArcticCState g_unk009cec00;
// GLOBAL: LEGOBATMAN 0x009cec78
extern Unk0050b6a0Obj *g_unk009cec78;
// GLOBAL: LEGOBATMAN 0x009cec80
extern f32 g_unk009cec80;
// GLOBAL: LEGOBATMAN 0x009ced8c
extern Unk510a90S g_unk009ced8c;
// GLOBAL: LEGOBATMAN 0x009cedb4
extern i32 g_unk009cedb4;
// GLOBAL: LEGOBATMAN 0x009cedb8
extern i32 g_9cedb8;
// GLOBAL: LEGOBATMAN 0x009cede8
extern Unk510a90S g_unk009cede8;
// GLOBAL: LEGOBATMAN 0x009cef4c
extern const char *g_unk009cef4c;
// GLOBAL: LEGOBATMAN 0x009cef50
extern nuvec_s *g_unk009cef50;
// GLOBAL: LEGOBATMAN 0x009cef54
extern f32 g_unk009cef54;
// GLOBAL: LEGOBATMAN 0x009cef58
extern View_00510220 *g_unk009cef58;
// GLOBAL: LEGOBATMAN 0x009cef5c
extern GIZAIMESSAGE_s *g_unk009cef5c;
// GLOBAL: LEGOBATMAN 0x009cef78
extern nugscn_s *g_unk009cef78;
// GLOBAL: LEGOBATMAN 0x009cefb8
extern Unk5103a0Obj *g_unk009cefb8;
// GLOBAL: LEGOBATMAN 0x009cefbc
extern Unk510a90S g_unk009cefbc;
// GLOBAL: LEGOBATMAN 0x009cefe4
extern nuvec_s g_unk009cefe4;
// GLOBAL: LEGOBATMAN 0x009ceff0
extern f32 g_unk009ceff0;
// GLOBAL: LEGOBATMAN 0x009ceff5
extern char g_unk009ceff5;
// GLOBAL: LEGOBATMAN 0x009cf3ec
extern void *g_9cf3ec[3];
// GLOBAL: LEGOBATMAN 0x009cf3f8
extern i16 g_unk009cf3f8;
// GLOBAL: LEGOBATMAN 0x009cf3fa
extern i16 g_unk009cf3fa;
// GLOBAL: LEGOBATMAN 0x009cf3fc
extern i16 g_unk009cf3fc;
// GLOBAL: LEGOBATMAN 0x009cf3fe
extern i16 g_unk009cf3fe;
// GLOBAL: LEGOBATMAN 0x009cf400
extern i16 g_unk009cf400;
// GLOBAL: LEGOBATMAN 0x009cf402
extern i16 g_unk009cf402;
// GLOBAL: LEGOBATMAN 0x009cf404
extern char g_unk009cf404;
// GLOBAL: LEGOBATMAN 0x009cf570
extern i32 g_unk009cf570;
// GLOBAL: LEGOBATMAN 0x009cf574
extern i32 g_unk009cf574;
// GLOBAL: LEGOBATMAN 0x009cf578
extern i32 g_unk009cf578[2];
// GLOBAL: LEGOBATMAN 0x009cf618
extern ShopComputer *g_unk009cf618;
// GLOBAL: LEGOBATMAN 0x009cf698
extern i32 g_unk009cf698;

// GLOBAL: LEGOBATMAN 0x0085e144
f32 g_unk0085e144[4] = {50.0f, 0.0f, 0.0f, 50.0f};
// GLOBAL: LEGOBATMAN 0x0085f558
i32 g_unk0085f558[6] = {0, 26000, 0, 0, 43000};
// GLOBAL: LEGOBATMAN 0x0085f574
f32 g_unk0085f574[2] = {0.75f, 0.65f};
// GLOBAL: LEGOBATMAN 0x0085f688
Unk00515dd0Col g_unk0085f688 = {0x3f000000, 0x3f000000, 0x3f000000};
// GLOBAL: LEGOBATMAN 0x0085f694
Unk00515dd0Col g_unk0085f694 = {0};
// GLOBAL: LEGOBATMAN 0x009454f8
f32 g_unk009454f8 = 1.0f;
// GLOBAL: LEGOBATMAN 0x009454fc
nuvec_s g_unk009454fc = {0.0f, -1.0f, 2.0f};
// GLOBAL: LEGOBATMAN 0x00945508
f32 g_unk00945508 = 0.5f;
// GLOBAL: LEGOBATMAN 0x0094550c
f32 g_unk0094550c = 0.2f;
// GLOBAL: LEGOBATMAN 0x009455e4
i32 g_unk009455e4 = 6;
// GLOBAL: LEGOBATMAN 0x009455e8
f32 g_unk009455e8 = 0.5f;
// GLOBAL: LEGOBATMAN 0x009455ec
f32 g_unk009455ec = 0.35f;
// GLOBAL: LEGOBATMAN 0x009455f0
f32 g_unk009455f0 = 3.5f;
// GLOBAL: LEGOBATMAN 0x009455f4
f32 g_unk009455f4 = 7.0f;
// GLOBAL: LEGOBATMAN 0x009455fc
nuvec_s g_unk009455fc = {15.26f, 6.0f, 0.0f};
// GLOBAL: LEGOBATMAN 0x00945614
nuvec_s g_unk00945614 = {5.0f, 5.0f, 5.0f};
// GLOBAL: LEGOBATMAN 0x00945624
f32 g_unk00945624 = 32.0f;
// GLOBAL: LEGOBATMAN 0x0094562c
f32 g_unk0094562c = 0.2f;
// GLOBAL: LEGOBATMAN 0x009456d0
f32 g_unk009456d0 = 1.44f;
// GLOBAL: LEGOBATMAN 0x009456d4
f32 g_unk009456d4 = 2.1f;
// GLOBAL: LEGOBATMAN 0x009456d8
f32 g_unk009456d8 = 0.36f;
// GLOBAL: LEGOBATMAN 0x00945714
f32 g_unk00945714 = 3.925f;
// GLOBAL: LEGOBATMAN 0x00945734
f32 g_unk00945734 = -102.19f;
// GLOBAL: LEGOBATMAN 0x00945738
f32 g_unk00945738 = 7.0f;
// GLOBAL: LEGOBATMAN 0x0094573c
f32 g_unk0094573c = 26.65f;
// GLOBAL: LEGOBATMAN 0x0094574c
NUVEC g_unk0094574c = {1.0f, 1.0f, 1.0f};
// GLOBAL: LEGOBATMAN 0x00945ca0
f32 g_unk00945ca0 = 1.0f;
// GLOBAL: LEGOBATMAN 0x00945ca4
f32 g_unk00945ca4 = 1.0f;
// GLOBAL: LEGOBATMAN 0x00945ca8
f32 g_unk00945ca8 = 0.0f;
// GLOBAL: LEGOBATMAN 0x00945ce4
char *g_shopIconNames[7] = {"hints_icon", "characters_icon", "extras_icon",
                            "code_icon",  "clips_icon",      "suits_icon"};
// GLOBAL: LEGOBATMAN 0x00945d00
nufpcomjmp_s g_unk00945d00[7] = {
    {"levelpath", ShopComputer::parse_levelpath},
    {"specialobjectname", ShopComputer::parse_specialobjectname},
    {"bgimagefilename", ShopComputer::parse_bgimagefilename},
    {"overlayimagefilename", ShopComputer::parse_overlayimagefilename},
    {"reversedirection", ShopComputer::parse_reversedirection},
    {"villainmode", ShopComputer::parse_villainmode},
    {0, 0}};
// GLOBAL: LEGOBATMAN 0x00945d40
f32 g_unk00945d40 = 1.0f;
// GLOBAL: LEGOBATMAN 0x00945d44
f32 g_unk00945d44 = 0.0f;
// GLOBAL: LEGOBATMAN 0x00945d48
f32 g_unk00945d48 = 0.0f;
// GLOBAL: LEGOBATMAN 0x00945d60
f32 g_unk00945d60 = 0.0f;
// GLOBAL: LEGOBATMAN 0x00945d64
f32 g_unk00945d64 = 0.0f;
// GLOBAL: LEGOBATMAN 0x00945d68
f32 g_unk00945d68 = 1.0f;
// GLOBAL: LEGOBATMAN 0x00945df0
f32 g_unk00945df0 = 0.5f;
// GLOBAL: LEGOBATMAN 0x00945df4
f32 g_unk00945df4 = 0.725f;
// GLOBAL: LEGOBATMAN 0x00945df8
f32 g_unk00945df8 = 0.0f;
// GLOBAL: LEGOBATMAN 0x00945e3c
f32 g_unk00945e3c = 0.4f;
// GLOBAL: LEGOBATMAN 0x00945e40
u8 g_unk00945e40[8] = {32, 128, 64, 32, 95, 128, 75, 95};
// GLOBAL: LEGOBATMAN 0x00963084
i32 g_unk00963084 = -1;
// GLOBAL: LEGOBATMAN 0x00963088
i32 g_unk00963088 = -1;
// GLOBAL: LEGOBATMAN 0x0096308c
i32 g_unk0096308c = -1;
// GLOBAL: LEGOBATMAN 0x00963090
i32 g_unk00963090 = -1;
// GLOBAL: LEGOBATMAN 0x00963094
i32 g_unk00963094 = -1;
// GLOBAL: LEGOBATMAN 0x009630a4
i32 g_unk009630a4 = -1;
// GLOBAL: LEGOBATMAN 0x009630ac
i32 g_unk009630ac = -1;
// GLOBAL: LEGOBATMAN 0x009630b0
i32 g_unk009630b0 = -1;
// GLOBAL: LEGOBATMAN 0x009630b4
i32 g_unk009630b4 = -1;
// GLOBAL: LEGOBATMAN 0x009630b8
i32 g_unk009630b8 = -1;
// GLOBAL: LEGOBATMAN 0x009630bc
i32 g_unk009630bc = -1;
// GLOBAL: LEGOBATMAN 0x009630c0
i32 g_unk009630c0 = -1;
// GLOBAL: LEGOBATMAN 0x009630cc
i32 g_unk009630cc = -1;
// GLOBAL: LEGOBATMAN 0x009630d0
f32 g_unk009630d0 = 0.8f;
// GLOBAL: LEGOBATMAN 0x00963188
i32 levspl_i_start = -1;
// GLOBAL: LEGOBATMAN 0x0096318c
i32 levspl_i_startcam = -1;
// GLOBAL: LEGOBATMAN 0x00963198
i32 LEVOBJREF_FIRSTOBJ = -1;
// GLOBAL: LEGOBATMAN 0x0096319c
i32 LEVOBJREF_LASTOBJ = -1;
// GLOBAL: LEGOBATMAN 0x009631a0
i32 LEVOBJREF_FIRSTREFOBJ = -1;
// GLOBAL: LEGOBATMAN 0x009631a4
i32 LEVOBJREF_LASTREFOBJ = -1;
// GLOBAL: LEGOBATMAN 0x009631a8
i32 g_unk009631a8 = -1; // frame special index
// GLOBAL: LEGOBATMAN 0x0096324c
nufpcomjmp_s LevelConfig_BeforeLoad_GenericKeywords[5] = {
    {"mipmapmode", LC_BL_mipmapmode},
    {"fix_strobing_anims", LC_BL_fix_strobing_anims},
    {"max_ter_groups", LC_BL_max_ter_groups},
    {"max_ter_platforms", LC_BL_max_ter_platforms}};
// GLOBAL: LEGOBATMAN 0x00963274
i32 g_unk00963274 = -1;
// GLOBAL: LEGOBATMAN 0x00963278
nufpcomjmp_s LevelConfig_AfterLoad_GenericKeywords[59] = {
    {"backr", LC_AL_backr},
    {"backg", LC_AL_backg},
    {"backb", LC_AL_backb},
    {"backr_top", LC_AL_backr_top},
    {"backg_top", LC_AL_backg_top},
    {"backb_top", LC_AL_backb_top},
    {"backr_bottom", LC_AL_backr_bottom},
    {"backg_bottom", LC_AL_backg_bottom},
    {"backb_bottom", LC_AL_backb_bottom},
    {"farclip_hack", LC_AL_farclip_hack},
    {"farclip", LC_AL_farclip},
    {"nearclip", LC_AL_nearclip},
    {"farclip_pc", LC_AL_farclip},
    {"nearclip_pc", LC_AL_nearclip},
    {"hover_height", LC_AL_hover_height},
    {"blobshadow_alpha", LC_AL_blobshadow_alpha},
    {"blobshadow_fadenear", LC_AL_blobshadow_fadenear},
    {"blobshadow_fadefar", LC_AL_blobshadow_fadefar},
    {"reflect_range", LC_AL_reflect_range},
    {"reflect_y", LC_AL_reflect_y},
    {"metal", LC_AL_metal},
    {"in_space", LC_AL_in_space},
    {"override_nopickupgravity", LC_AL_override_nopickupgravity},
    {"hidden_icons", LC_AL_hidden_icons},
    {"underwater_hidden_icons", LC_AL_underwater_hidden_icons},
    {"pickups_to_panel", LC_AL_pickups_to_panel},
    {"forget_takeovers", LC_AL_forget_takeovers},
    {"narrow_socks", LC_AL_narrow_socks},
    {"camera_rain", LC_AL_camera_rain},
    {"terrain_rain", LC_AL_terrain_rain},
    {"double_score", LC_AL_double_score},
    {"flat_terrain", LC_AL_flat_terrain},
    {"cam_tilt", LC_AL_cam_tilt},
    {"raycaststep", LC_AL_raycaststep},
    {"plat_scan_dist", LC_AL_plat_scan_dist},
    {"waterripple_startcol_r", LC_AL_waterripple_startcol_r},
    {"waterripple_startcol_g", LC_AL_waterripple_startcol_g},
    {"waterripple_startcol_b", LC_AL_waterripple_startcol_b},
    {"waterripple_startcol_a", LC_AL_waterripple_startcol_a},
    {"waterripple_endcol_r", LC_AL_waterripple_endcol_r},
    {"waterripple_endcol_g", LC_AL_waterripple_endcol_g},
    {"waterripple_endcol_b", LC_AL_waterripple_endcol_b},
    {"waterripple_endcol_a", LC_AL_waterripple_endcol_a},
    {"waterripple_life", LC_AL_waterripple_life},
    {"cam_pullback_dist", LC_AL_cam_pullback_dist},
    {"cam_lateral_dist", LC_AL_cam_lateral_dist},
    {"cam_look_rot_mul", LC_AL_cam_look_rot_mul},
    {"cam_look_rot_mul_x", LC_AL_cam_look_rot_mul_x},
    {"cam_look_rot_mul_y", LC_AL_cam_look_rot_mul_y},
    {"campos_seek", LC_AL_campos_seek},
    {"camang_seek", LC_AL_camang_seek},
    {"shadowtype", LC_AL_shadowtype},
    {"shadow_type", LC_AL_shadowtype},
    {"music", LC_AL_music},
    {"music_other", LC_AL_music_other},
    {"sfx_ambient", LC_AL_sfx_ambient},
    {"conveyor", LC_AL_conveyor},
    {"char_clip_dist", LC_AL_char_clip_dist}};
// GLOBAL: LEGOBATMAN 0x009ce7a4
nuhspecial_s g_unk009ce7a4 = {0};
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
// GLOBAL: LEGOBATMAN 0x009ce7f0
nuvec_s g_unk009ce7f0 = {0};
// GLOBAL: LEGOBATMAN 0x009ce808
nuvec_s g_unk009ce808 = {0};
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
// GLOBAL: LEGOBATMAN 0x009ce8e0
nuvec_s g_unk009ce8e0 = {0};
// GLOBAL: LEGOBATMAN 0x009ce8f0
i32 g_unk009ce8f0 = 0;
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
// GLOBAL: LEGOBATMAN 0x009ce994
nuhspecial_s g_unk009ce994 = {0};
// GLOBAL: LEGOBATMAN 0x009ce9a0
__declspec(align(16)) numtx_s g_unk009ce9a0 = {0};
// GLOBAL: LEGOBATMAN 0x009ce9e0
nuhspecial_s g_unk009ce9e0 = {0};
// GLOBAL: LEGOBATMAN 0x009cea00
i32 g_unk009cea00 = 0;
// GLOBAL: LEGOBATMAN 0x009ceacc
TRENCHRUN_s trenchrun = {0};
// GLOBAL: LEGOBATMAN 0x009ceaec
Unk0050b6a0Obj *g_unk009ceaec = 0;
// GLOBAL: LEGOBATMAN 0x009ceb7c
i32 g_unk507d70_boss_state = 0;
// GLOBAL: LEGOBATMAN 0x009ceb80
AIAREA_s *g_unk507d70_boss_area = 0;
// GLOBAL: LEGOBATMAN 0x009ceb84
GIZAIMESSAGE_s *g_unk507d70_attack_message = 0;
// GLOBAL: LEGOBATMAN 0x009cec00
EvilArcticCState g_unk009cec00 = {0};
// GLOBAL: LEGOBATMAN 0x009cec78
Unk0050b6a0Obj *g_unk009cec78 = 0;
// GLOBAL: LEGOBATMAN 0x009cec80
f32 g_unk009cec80 = 0.0f;
// GLOBAL: LEGOBATMAN 0x009ced8c
Unk510a90S g_unk009ced8c = {0};
// GLOBAL: LEGOBATMAN 0x009cedb4
i32 g_unk009cedb4 = 0;
// GLOBAL: LEGOBATMAN 0x009cedb8
i32 g_9cedb8 = 0;
// GLOBAL: LEGOBATMAN 0x009cede8
Unk510a90S g_unk009cede8 = {0};
// GLOBAL: LEGOBATMAN 0x009cef4c
const char *g_unk009cef4c = 0;
// GLOBAL: LEGOBATMAN 0x009cef50
nuvec_s *g_unk009cef50 = 0;
// GLOBAL: LEGOBATMAN 0x009cef54
f32 g_unk009cef54 = 0.0f;
// GLOBAL: LEGOBATMAN 0x009cef58
View_00510220 *g_unk009cef58 = 0;
// GLOBAL: LEGOBATMAN 0x009cef5c
GIZAIMESSAGE_s *g_unk009cef5c = 0;
// GLOBAL: LEGOBATMAN 0x009cef78
nugscn_s *g_unk009cef78 = 0;
// GLOBAL: LEGOBATMAN 0x009cefb8
Unk5103a0Obj *g_unk009cefb8 = 0;
// GLOBAL: LEGOBATMAN 0x009cefbc
Unk510a90S g_unk009cefbc = {0};
// GLOBAL: LEGOBATMAN 0x009cefe4
nuvec_s g_unk009cefe4 = {0};
// GLOBAL: LEGOBATMAN 0x009ceff0
f32 g_unk009ceff0 = 0.0f;
// GLOBAL: LEGOBATMAN 0x009ceff5
char g_unk009ceff5 = 0;
// GLOBAL: LEGOBATMAN 0x009cf3ec
void *g_9cf3ec[3] = {0};
// GLOBAL: LEGOBATMAN 0x009cf3f8
i16 g_unk009cf3f8 = 0;
// GLOBAL: LEGOBATMAN 0x009cf3fa
i16 g_unk009cf3fa = 0;
// GLOBAL: LEGOBATMAN 0x009cf3fc
i16 g_unk009cf3fc = 0;
// GLOBAL: LEGOBATMAN 0x009cf3fe
i16 g_unk009cf3fe = 0;
// GLOBAL: LEGOBATMAN 0x009cf400
i16 g_unk009cf400 = 0;
// GLOBAL: LEGOBATMAN 0x009cf402
i16 g_unk009cf402 = 0;
// GLOBAL: LEGOBATMAN 0x009cf404
char g_unk009cf404 = 0;
// GLOBAL: LEGOBATMAN 0x009cf570
i32 g_unk009cf570 = 0;
// GLOBAL: LEGOBATMAN 0x009cf574
i32 g_unk009cf574 = 0;
// GLOBAL: LEGOBATMAN 0x009cf578
i32 g_unk009cf578[2] = {0};
// GLOBAL: LEGOBATMAN 0x009cf618
ShopComputer *g_unk009cf618 = 0; // the shop computer being parsed
// GLOBAL: LEGOBATMAN 0x009cf698
i32 g_unk009cf698 = 0;
