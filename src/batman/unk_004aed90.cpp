// batman/unk_004aed90.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x004aed90
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004aed90(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct LevelData004afd60 {
  u8 pad0[0x64];
  i32 flags; // 0x64
};
struct Parallax004afd60 {
  u8 pad0[0x10];
  u8 special[0xe]; // 0x10
  u8 active;       // 0x1e
};
struct Obj00656ce0 {
  void Unk_00656f60();
};
struct World004afd60 {
  u8 pad0[0x12c];
  LevelData004afd60 *current_level; // 0x12c
  u8 pad130[0x2af4 - 0x130];
  void *rtl_set; // 0x2af4
  u8 pad2af8[0x2b04 - 0x2af8];
  Parallax004afd60 *parallax; // 0x2b04
  u8 pad2b08[0x2b0c - 0x2b08];
  struct GIZMOSYS_s *gizmo_sys; // 0x2b0c
  u8 pad2b10[0x52f0 - 0x2b10];
  struct TRAFFICANIMSYS_s *trafficanim_sys; // 0x52f0
  u8 *f52f4;                                // 0x52f4
  u8 pad52f8[0x5300 - 0x52f8];
  struct List00430f60 *f5300; // 0x5300
  u8 pad5304[0x53b4 - 0x5304];
  Obj00656ce0 *f53b4; // 0x53b4
};
struct GameThings004afd60 {
  virtual void f0();
  virtual void f1();
  virtual void f2();
  virtual void f3();
  virtual void f4();
  virtual void f5();
  virtual void f6();
  virtual void f7();
  virtual void f8();
  virtual void RenderThings(void *p);
};

struct FogWorld_unk;
struct Unk005a46b0Obj;
struct WorldView140;
struct Unk0060efa0Obj;
struct WORLDINFO_s;
struct BoltWorld_s;
struct MiniKitWorld;
struct nuhspecial_s;
struct RIPPLE_SET;
struct SHADOWMTL_s;
struct Unk714e50Params;
struct nuvec_s;

// GLOBAL: LEGOBATMAN 0x00acb714
extern i32 g_unk00acb714;
// GLOBAL: LEGOBATMAN 0x00acb798
extern i32 g_unk00acb798;
// GLOBAL: LEGOBATMAN 0x00a97ce0
extern i32 g_unk00a97ce0[2];
// GLOBAL: LEGOBATMAN 0x00ab093c
extern i32 Paused;
// GLOBAL: LEGOBATMAN 0x00ab0944
extern i32 g_unk00ab0944;
// GLOBAL: LEGOBATMAN 0x00ab0888
extern i32 g_unk00ab0888;
// GLOBAL: LEGOBATMAN 0x00a97d30
extern i32 g_unk00a97d30;
// GLOBAL: LEGOBATMAN 0x009cabf4
extern i32 g_unk009cabf4;
// GLOBAL: LEGOBATMAN 0x009cabc0
extern u8 g_unk009cabc0[];
// GLOBAL: LEGOBATMAN 0x00abe184
extern i32 Grass_Available;
// GLOBAL: LEGOBATMAN 0x00ad2a50
extern GameThings004afd60 *g_unk00ad2a50;
// GLOBAL: LEGOBATMAN 0x00acd7f4
extern SHADOWMTL_s *CharShadowMtl;
// GLOBAL: LEGOBATMAN 0x00aca8a8
extern LevelData004afd60 *g_unk00aca8a8;
// GLOBAL: LEGOBATMAN 0x00aca8c0
extern LevelData004afd60 *g_unk00aca8c0;
// GLOBAL: LEGOBATMAN 0x00aca8bc
extern LevelData004afd60 *g_unk00aca8bc;
// GLOBAL: LEGOBATMAN 0x00ad1964
extern u32 g_unk00ad1964;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x00a97c54
extern f32 MainRenderTime;
// GLOBAL: LEGOBATMAN 0x00acb764
extern i32 g_unk00acb764;
// GLOBAL: LEGOBATMAN 0x009c5b24
extern RIPPLE_SET *g_unk009c5b24;
// GLOBAL: LEGOBATMAN 0x00965850
extern i32 g_unk00965850;
// GLOBAL: LEGOBATMAN 0x00ab3790
extern nuvec_s plr_lastpos;

void GameFog_Update(FogWorld_unk *world);
void FUN_00409140(void);
void HideAllSpecials(Unk005a46b0Obj *obj);
void SetLevelLights(void *set, f32 scale);
extern "C" void SetSpotLightMode(void);
void FUN_00738df0();
i32 DrawGameObjectsProcess(void);
void SetShadowLight(void);
extern "C" void NuRndrBeginScene(i32 hint);
void SetUnk029f2d6c(Unk714e50Params *p);
void SpeedBlur_Update(void);
void NuRndrClear(i32 clear_flags, i32 background_colour, f32 alpha);
void NuRndrGradClear(i32 clear_flags, i32 top_colour, i32 bottom_colour,
                     f32 alpha);
void EnableShadowMapRendering(i32 v);
void DrawParts(i32 keep_offscreen);
void ResetShadowMapRendering(void);
void DrawGameObjects();
void Grabber_Draw(WORLDINFO_s *world);
void FUN_005aabd0(char *world);
void FUN_0062d160(void);
void FUN_004d6360(void);
void FUN_0062d440(void);
u8 IsScreenGrabNeeded(void);
void FUN_005a4780(nuhspecial_s *sp);
void FUN_005c82d0(WorldView140 *w);
void FUN_0060efa0(Unk0060efa0Obj *obj);
void DrawFaders(WORLDINFO_s *world);
void FUN_005d7fe0(void);
void Bolts_Draw(BoltWorld_s *world);
void Unk_005f6ea0(void);
void FUN_005ffe80();
void FUN_00417720(void);
void FUN_005d6870();
void FUN_0040f070(void);
void FUN_00659770(TRAFFICANIMSYS_s *sys);
void Unk00658dc0(u8 *obj);
void GizmoSysDraw(GIZMOSYS_s *gizmo_sys, void *world, f32 delta_time);
void FUN_00431190(List00430f60 *l);
void SpecialMiniKits_Draw(MiniKitWorld *world);
void FUN_00665610(void);
void CutScene_DrawGizmos(char *world);
void FUN_005a4700(char *obj);
void NuWindDraw(void);
void NuFadeObjDraw(void);
void FUN_0061b7f0(char *w);
void FUN_0071de90(i32 material);
void FUN_007228d0(i32 paused);
void ScreenSpecialsDrawJitter(f32 alpha, i32 flag);
void Unk_006ed480(void);
void Unk_SetGlobal_00560b50(i32 v);
void DrawRippleSet(RIPPLE_SET *set);
void Unk004374c0(World004afd60 *world);
void FUN_0063f0f0(void);
void TextNoOp(void);
void FUN_00439fd0(void *view);
void Unk_0058cbf0(void);
void NuRndrEndScene(void);
void FUN_0063faa0(i32 paused);
void NuRndrFx(i32 paused, nuvec_s *position);
void UpdateDebrisRenderStackPriority(void);
void SortDebrisRenderStack(void);
void DebrisDraw(i32 unused, i32 pass);
void FUN_00737e10(i32 v);
void FUN_0057f3e0(void);
void Unk004198d0(void);

// FUNCTION: LEGOBATMAN 0x004afd60
static __declspec(noinline) void NuMainRenderWorld(World004afd60 *world) {
  GameFog_Update((FogWorld_unk *)world);
  FUN_00409140();
  HideAllSpecials((Unk005a46b0Obj *)world);
  SetLevelLights(world->rtl_set, 1.0f);
  SetSpotLightMode();
  FUN_00738df0();
  if (g_unk00acb714 == 0) {
    DrawGameObjectsProcess();
  }
  SetShadowLight();
  NuRndrBeginScene(1);
  SetUnk029f2d6c((Unk714e50Params *)g_unk009cabc0);
  SpeedBlur_Update();
  if (g_unk00a97ce0[0] == g_unk00a97ce0[1]) {
    NuRndrClear(0x1f00, g_unk00a97ce0[0], 1.0f);
  } else {
    NuRndrGradClear(0xf00, g_unk00a97ce0[0], g_unk00a97ce0[1], 1.0f);
  }
  if (g_unk00acb714 == 0) {
    EnableShadowMapRendering(0);
    DrawParts(Paused);
    ResetShadowMapRendering();
    if (g_unk00acb714 == 0) {
      DrawGameObjects();
    }
  }
  Grabber_Draw((WORLDINFO_s *)world);
  FUN_005aabd0((char *)world);
  SetLevelLights(world->rtl_set, 1.0f);
  if (g_unk009cabf4 == 0 && (Paused == 0 || g_unk00ab0944 != 0) &&
      g_unk00acb714 == 0) {
    FUN_0062d160();
    FUN_004d6360();
  }
  if (g_unk00acb714 == 0) {
    FUN_0062d440();
  }
  i32 paused = g_unk00a97d30 != 0 ? g_unk00ab0888 : Paused;
  if (IsScreenGrabNeeded()) {
    paused = 0;
  }
  if ((g_unk00acb714 == 0 || g_unk00acb798 != 0) && world->parallax->active) {
    FUN_005a4780((nuhspecial_s *)world->parallax->special);
  }
  if (g_unk00acb714 == 0) {
    FUN_005c82d0((WorldView140 *)world);
    FUN_0060efa0((Unk0060efa0Obj *)world);
    DrawFaders((WORLDINFO_s *)world);
    FUN_005d7fe0();
    Bolts_Draw((BoltWorld_s *)world);
    Unk_005f6ea0();
    FUN_005ffe80();
    FUN_00417720();
    FUN_005d6870();
    FUN_0040f070();
    FUN_00659770(world->trafficanim_sys);
    Unk00658dc0(world->f52f4);
    GizmoSysDraw(world->gizmo_sys, world, FRAMETIME);
    FUN_00431190(world->f5300);
    SpecialMiniKits_Draw((MiniKitWorld *)world);
    FUN_00665610();
  } else {
    CutScene_DrawGizmos((char *)world);
  }
  if (world->f53b4 != 0) {
    world->f53b4->Unk_00656f60();
  }
  FUN_005a4700((char *)world);
  if (Grass_Available != 0) {
    NuWindDraw();
    NuFadeObjDraw();
  }
  g_unk00ad2a50->RenderThings(0);
  FUN_0061b7f0((char *)world);
  FUN_0071de90((i32)CharShadowMtl);
  FUN_007228d0(paused);
  if (world->current_level == g_unk00aca8a8 ||
      (world->current_level->flags & 0x400) != 0 ||
      world->current_level == g_unk00aca8c0 ||
      (world->current_level == g_unk00aca8bc && (g_unk00ad1964 & 0x400) != 0)) {
    ScreenSpecialsDrawJitter(1.0f, 0);
  }
  if (MainRenderTime != 1.0f) {
    ScreenSpecialsDrawJitter(1.0f - MainRenderTime, 0);
  }
  Unk_006ed480();
  Unk_SetGlobal_00560b50(g_unk00acb764);
  DrawRippleSet(g_unk009c5b24);
  Unk004374c0(world);
  FUN_0063f0f0();
  TextNoOp();
  if (g_unk00965850 != 0) {
    FUN_00439fd0((void *)paused);
  }
  Unk_0058cbf0();
  NuRndrEndScene();
  FUN_0063faa0(Paused);
  NuRndrFx(paused, &plr_lastpos);
  NuRndrBeginScene(1);
  UpdateDebrisRenderStackPriority();
  SortDebrisRenderStack();
  DebrisDraw(g_unk009cabf4 ^ paused, 1);
  DebrisDraw(g_unk009cabf4 ^ paused, 0);
  FUN_00737e10(0);
  FUN_0057f3e0();
  if (g_unk00a97d30 == 0) {
    Unk004198d0();
  }
}

// Stands in for the unmatched caller.
void Unk_StandIn_004afd60(World004afd60 *world) { NuMainRenderWorld(world); }
