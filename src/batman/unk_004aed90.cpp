// batman/unk_004aed90.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/cheats_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x004aed90
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004aed90(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

// GLOBAL: LEGOBATMAN 0x0085ad44
extern const i32 g_unk0085ad44 = 0;
// GLOBAL: LEGOBATMAN 0x029dcac4
extern i32 g_unk029dcac4;
// GLOBAL: LEGOBATMAN 0x029ee87c
extern i32 g_unk029ee87c;
struct DLVertexGroupCursor;
// GLOBAL: LEGOBATMAN 0x029f3d18
extern DLVertexGroupCursor *NuDisplayListStreamCursor;
// GLOBAL: LEGOBATMAN 0x00b05ffc
extern char g_unk00b05ffc[];

// FUNCTION: LEGOBATMAN 0x004aedc0
static __forceinline void NuRndrSwapStreamBuffers004b01d0(void) {
  (*(char **)&NuDisplayListStreamCursor) = g_unk00b05ffc;
  g_unk029ee87c = g_unk029dcac4;
}

// Keeps an out-of-line copy of the header static above (no direct caller).
void (*Unk_AddrUser_004aedc0(void))(void) {
  return NuRndrSwapStreamBuffers004b01d0;
}

struct World004afd60;
struct LevelFlags004afd60 {
  u32 b0 : 3;
  u32 terrain : 1; // 0x8
  u32 b4 : 6;
  u32 status : 1; // 0x400
  u32 b11 : 21;
};
struct LevelData004afd60 {
  u8 pad0[0x62];
  i16 index; // 0x62
  union {
    i32 flags; // 0x64
    LevelFlags004afd60 bits;
  };
  u8 pad68[0x74 - 0x68];
  void (*update_early)(World004afd60 *); // 0x74
  u8 pad78[0x7c - 0x78];
  void (*always_update)(World004afd60 *); // 0x7c
  u8 pad80[0x88 - 0x80];
  void (*f88)(World004afd60 *); // 0x88
  u8 pad8c[0x90 - 0x8c];
  u8 display[0xab - 0x90]; // 0x90
  i8 area_index;           // 0xab
  u8 padac[0x150 - 0xac];
};
struct AreaData004aee90 {
  u8 pad0[0x7c];
  u32 b0 : 1; // 0x7c
  u32 ending : 1;
  u32 bonus : 1; // 0x4
  u32 b3 : 1;
  u32 minikit : 1; // 0x10
  u32 b5 : 1;
  u32 hub : 1; // 0x40
  u32 b7 : 25;
  u8 pad80[0x8e - 0x80];
  i8 episode_index; // 0x8e
  u8 pad8f[0xbc - 0x8f];
};
struct DebrisEntry004aee90 {
  i32 effect;
  u8 pad4[0x14 - 4];
};
struct DebrisSys004aee90 {
  u8 pad0[8];
  DebrisEntry004aee90 *entries; // 0x8
};
struct Parallax004afd60 {
  u8 pad0[0x10];
  u8 special[0xe]; // 0x10
  u8 active;       // 0x1e
};
struct Obj00656ce0 {
  void Unk_00656db0();
  void Unk_00656f60();
};
struct World004afd60 {
  u8 pad0[0x124];
  i32 area_index; // 0x124
  u8 pad128[0x12c - 0x128];
  LevelData004afd60 *current_level; // 0x12c
  AreaData004aee90 *area;           // 0x130
  u8 pad134[0x138 - 0x134];
  DebrisSys004aee90 *game_debris_sys; // 0x138
  u8 pad13c[0x140 - 0x13c];
  void *current_gscn; // 0x140
  u8 pad144[0x2968 - 0x144];
  struct GAMEANIMSYS *game_anim_sys; // 0x2968
  u8 pad296c[0x2ae8 - 0x296c];
  i32 page_grass; // 0x2ae8
  u8 pad2aec[0x2af0 - 0x2aec];
  struct cutsys_s *cutscene_sys; // 0x2af0
  void *rtl_set;                 // 0x2af4
  u8 pad2af8[0x2b04 - 0x2af8];
  Parallax004afd60 *parallax; // 0x2b04
  u8 pad2b08[0x2b0c - 0x2b08];
  struct GIZMOSYS_s *gizmo_sys; // 0x2b0c
  struct GIZFLOW *giz_flow;     // 0x2b10
  u8 pad2b14[0x2bec - 0x2b14];
  void *f2bec; // 0x2bec
  u8 pad2bf0[0x2bf8 - 0x2bf0];
  void *ai_sys; // 0x2bf8
  u8 pad2bfc[0x4780 - 0x2bfc];
  void *ai_path_cnx_control_sys; // 0x4780
  u8 pad4784[0x51c4 - 0x4784];
  void *pulses_sys; // 0x51c4
  u8 pad51c8[0x528c - 0x51c8];
  void *f528c; // 0x528c
  u8 pad5290[0x52f0 - 0x5290];
  struct TRAFFICANIMSYS_s *trafficanim_sys; // 0x52f0
  u8 *f52f4;                                // 0x52f4
  u8 pad52f8[0x5300 - 0x52f8];
  struct List00430f60 *f5300; // 0x5300
  u8 pad5304[0x53a0 - 0x5304];
  void *f53a0; // 0x53a0
  u8 pad53a4[0x53b4 - 0x53a4];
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
  virtual void ProcessThings(void *p);
  virtual void RenderThings(void *p);
};

#include "../gameapi/gamepads_unk.h"
struct Object004aee90 {
  u8 pad0[0x19c];
  f32 lower_position[3]; // 0x19c
  u8 pad1a8[0x1fc - 0x1a8];
  u32 b0 : 7; // 0x1fc
  u32 active : 1;
  u32 b8 : 24;
  u8 pad200[0x24c - 0x200];
  i8 player_index; // 0x24c
  u8 pad24d[0xb88 - 0x24d];
  struct COINPACKET_s *coin_packet; // 0xb88
  u8 padb8c[0x112c - 0xb8c];
  GAMEPAD_s *pad; // 0x112c
  u8 pad1130[0x15b0 - 0x1130];
  i16 id; // 0x15b0
};
struct ProcessData004aee90 {
  f32 frame_time;
  i32 paused;
  void **pads;
  i32 controller_count;
};
struct Options004aee90 {
  u8 rumble[2];
  u8 dolby_surround : 1; // 0x2
  u8 b1 : 7;
  u8 pad3[6 - 3];
  u8 music_volume;  // 0x6
  u8 music_enabled; // 0x7
  u8 pad8[0xc - 8];
  u8 widescreen; // 0xc
};
struct GameSave004aee90 {
  u8 pad0[4];
  Options004aee90 options; // 0x4
  u8 pad11[0x7be4 - 0x11];
  f32 game_time; // 0x7be4
  u8 pad7be8[0x7e10 - 0x7be8];
  u16 super_counter[1]; // 0x7e10
};
struct Menu004aee90 {
  i16 menu;
  u16 pad2;
  u32 pad4[(0xe0 - 4) / 4];
};
struct MenuInfo004aee90 {
  i32 id;
  u32 pad4[(0x1c - 4) / 4];
};
#include "../gameapi/gamecamera_unk.h"
#include "../nu2api/numath/numtx.h"
struct NuCam004aee90 {
  numtx_s mtx;
};
struct Cut004aee90 {
  u8 pad0[0x50];
  u32 b0 : 17; // 0x50
  u32 giz_flow : 1;
  u32 b18 : 14;
};
struct Mission004aee90 {
  u8 pad0[0xc];
  i32 state; // 0xc
};
struct FADETYPE {
  i32 type;
};
struct FadeSystem {
  i32 SetFade(FADETYPE const &type, u32 frames);
  void SetStage(char stage);
  i32 f0;
  f32 fade; // 0x4
  u8 pad8[0x30 - 8];
  i32 pending_type; // 0x30
};

struct GIZAIMESSAGE_s {
  u8 pad0[0x28];
  f32 value;           // 0x28
  i8 output_values[8]; // 0x2c
  i8 output_count;     // 0x34
  u8 pad35;
  u16 flags; // 0x36
};
struct MissionSys004b01d0 {
  u8 pad0[0x1d];
  i8 state; // 0x1d
};
struct Trailer004b01d0 {
  char *name;
  i32 unk4;
};
struct FadeInfo004b01d0 {
  u8 pad0[0xc];
  i32 busy; // 0xc
};
struct PlayerProgress004b01d0 {
  i32 coins;
  u8 pad4[6 - 4];
  u8 active;     // 0x6
  u8 weapon_out; // 0x7
  u8 pad8[0x14 - 8];
};
struct StatusPacket004b01d0 {
  u8 pad0[0xac];
  i16 player_models[2]; // 0xac
  u8 player_active[2];  // 0xb0
  u8 padb2[0xc0 - 0xb2];
  u8 status_flags; // 0xc0
};
struct BlurParams004afd60 {
  f32 f0;
  f32 f4;
  f32 f8;
  f32 fc;
  f32 f10;
  f32 f14;
  i32 f18;
};
struct NuMusic {
  void SetFader(f32 target, f32 fade_seconds);
  i32 ResumeTrack(u32 class_mask);
  i32 StopAll(i32 mode);
};

struct GIZAIMESSAGESYS_s;
struct MENUFNINFO_s;
struct LANGUAGEDATA_s;
struct AREADATA_s;
struct Unk663300Pool;
struct Unk5a0960Flag;
struct UnkWorldPage2;
struct Unk005f7b30View;
struct LightList005f2830;
struct MISSIONSYS_s;
struct OPTIONSSAVE_s;
struct cutsys_s;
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
struct menu_s;
struct GAMECAMERA_s;
struct NUCAMERA;
struct Ai446990Sys;
struct Ai447fb0System;
struct Unk431ac0Ctr;
struct SockOwnerView;
struct Unk5a08a0Obj;
struct MusicOptions005a0af0;
struct CutWorld;
struct NuWVec;
struct FadePos;
struct RtlUpdView;
struct Unk639100Sys;
struct Unk5f3630Set;
struct Unk5e30f0World;
struct BDSYS_s;
struct SpecialSfxWorld;
struct RUMBLE_PACKET_RESOURCE;
typedef struct level_sfx_pulse_prefix_s LEVEL_SFX_PULSE;
struct Unk0060ef10Obj;
struct List00632480;
struct Unk6425e0Obj;
struct WorldView005c9920;
struct GameTimingWorld;
struct LEVEL_DISPLAY_unk;

// GLOBAL: LEGOBATMAN 0x00940f44
i32 g_unk00940f44 = 1;
// GLOBAL: LEGOBATMAN 0x00acd9a0
f32 g_unk00acd9a0[2];
// GLOBAL: LEGOBATMAN 0x009608a0
extern i32 g_unk009608a0;
// GLOBAL: LEGOBATMAN 0x00ad7400
extern i32 memcard_autosaveenabled;
// GLOBAL: LEGOBATMAN 0x00ad73a4
extern i32 memcard_autosavedisabled;
// GLOBAL: LEGOBATMAN 0x009c5a10
extern i32 NewMode;
struct LEVELDATA_s;
// GLOBAL: LEGOBATMAN 0x00aca89c
extern LEVELDATA_s *NewLData;
// GLOBAL: LEGOBATMAN 0x00a97d6c
extern FadeSystem FadeSys;
// GLOBAL: LEGOBATMAN 0x00a97bb4
i32 (*g_unk00a97bb4)(void *);
// GLOBAL: LEGOBATMAN 0x009c5828
extern i32 MiniCutCam;
// GLOBAL: LEGOBATMAN 0x00acb788
extern i32 g_unk00acb788;
// GLOBAL: LEGOBATMAN 0x0099e384
extern i32 g_unk0099e384;
struct DoInputMenu;
// GLOBAL: LEGOBATMAN 0x00ad69e4
extern DoInputMenu g_unk00ad69e4[];
struct MENUFNINFO;
// GLOBAL: LEGOBATMAN 0x0099e4e0
extern MENUFNINFO MenuInfo[0x64];
struct Unk432ff0Stage;
// GLOBAL: LEGOBATMAN 0x00ad19e0
extern Unk432ff0Stage *g_unk00ad19e0;
// GLOBAL: LEGOBATMAN 0x00ab3960
struct GameObject_s;
extern GameObject_s *Player[8];
// GLOBAL: LEGOBATMAN 0x00a28b4c
extern i32 g_unk00a28b4c;
struct Save4_00434120;
// GLOBAL: LEGOBATMAN 0x009c59f0
extern Save4_00434120 TempOptions;
struct GAMESAVE_s;
// GLOBAL: LEGOBATMAN 0x009c59cc
extern GAMESAVE_s *Game_;
// GLOBAL: LEGOBATMAN 0x00a96128
struct nucamera_s;
extern nucamera_s *pNuCam;
// GLOBAL: LEGOBATMAN 0x009cca68
extern i32 g_unk009cca68;
struct ADAPTIVEDIFFICULTY;
// GLOBAL: LEGOBATMAN 0x009c59d4
extern ADAPTIVEDIFFICULTY adaptivedifficulty;
// GLOBAL: LEGOBATMAN 0x009c59d8
f32 g_unk009c59d8;
struct CutStopInfo_unk;
// GLOBAL: LEGOBATMAN 0x00acb71c
extern CutStopInfo_unk *g_unk00acb71c;
// GLOBAL: LEGOBATMAN 0x00960894
extern WORLDINFO_s *WORLD;
// GLOBAL: LEGOBATMAN 0x00a97bac
extern f32 g_unk00a97bac[2];
// GLOBAL: LEGOBATMAN 0x00a97bb0
f32 g_unk00a97bb0;
// GLOBAL: LEGOBATMAN 0x00ad10b8
extern i32 g_unk00ad10b8;
// GLOBAL: LEGOBATMAN 0x00aca6b4
extern i32 g_unk00aca6b4;
// GLOBAL: LEGOBATMAN 0x00936f10
extern CHEAT_s g_unk00936f10[71];
// GLOBAL: LEGOBATMAN 0x009c3500
extern f32 g_unk009c3500;
// GLOBAL: LEGOBATMAN 0x00ac73a8
extern i32 g_unk00ac73a8;
// GLOBAL: LEGOBATMAN 0x00aca1e4
extern f32 brickimpactwait;
// GLOBAL: LEGOBATMAN 0x009c8f30
f32 g_unk009c8f30;
// GLOBAL: LEGOBATMAN 0x009cb094
extern f32 g_unk009cb094;
// GLOBAL: LEGOBATMAN 0x00a95da4
extern f32 chattersfxwait;
// GLOBAL: LEGOBATMAN 0x009c5b30
extern f32 g_unk009c5b30;
// GLOBAL: LEGOBATMAN 0x009c5b34
extern f32 g_unk009c5b34;
// GLOBAL: LEGOBATMAN 0x00aca554
extern AREADATA_s *ADataList;
// GLOBAL: LEGOBATMAN 0x00ab0898
extern i32 SuperStory;
// GLOBAL: LEGOBATMAN 0x00acb6c0
extern i32 g_unk00acb6c0;
// GLOBAL: LEGOBATMAN 0x009441a4
int Ret6_004f6850();
i32 (*g_unk009441a4)(void) = Ret6_004f6850;
// GLOBAL: LEGOBATMAN 0x009441a0
extern i32 (*g_unk009441a0)(void);

void UpdateFrameCounters(void);
void PortalDoors_Update(WORLDINFO_s *world);
void FUN_006eab80(i32 v);
void GameAISysStartFrame(Ai446990Sys *system);
void FUN_0048e060(void);
void DoInput(WORLDINFO_s *world);
i32 MenuAutosaveBusyCheck(void);
menu_s *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused);
void PauseGame(i32 pad_index);
void Unk_00535a80(i32 dolby_surround, i32 a);
void NuSound3Update();
void UpdateLevelSfx(WORLDINFO_s *world, i32 paused);
void Unk_00535b90(void *pad0, void *pad1);
void Unk_00535b80(f32 frame_time);
void SoundUpdate(f32 frame_time);
void ProcessMusicChanges(Unk5a08a0Obj *level, MusicOptions005a0af0 *options);
void SetUnk009a7284(f32 v);
void SetUnk009a6dd8(u16 v);
void SetUnk029f3f84(i32 v);
void NuCameraSet(i32 a);
void FUN_004b3560(GAMEPAD_s *pad, i32 check_buttons);
void UpdateCoinPacket(COINPACKET_s *packet, i32 active, i32 player_index);
void FUN_005836a0(i32 a);
void rtlFrameUpdate(f32 frame_time);
void SetTexAnimSignals(void);
void CutScenes_Start(CutWorld *world);
void CutScenes_Update(CutWorld *world, i32 arg);
f32 FUN_00431b90(Unk431ac0Ctr *c);
void SockSlotsFixup(SockOwnerView *owner);
extern "C" void TerrainPlatformOldUpdate(void);
void ProcessGizFlow(GIZFLOW *system, f32 delta_time);
void FUN_00448540(Ai447fb0System *system);
void NuGScnUpdate(void *scene, f32 delta);
struct GAMEANIMSYS_s;
void GameAnimSys_Update(GAMEANIMSYS_s *system);
void edanimUpdateObjects(f32 elapsed);
void NuWindUpdateArray(NuWVec **positions);
void NuFadeObjUpdateArray(nuvec_s **positions);
void FUN_0058e6f0(RtlUpdView *view, f32 v);
void FUN_006391b0(Unk639100Sys *sys);
void FUN_006374f0(i32 a, i32 b);
void Unk_005f3630(Unk5f3630Set *set);
void FUN_005e3410(Unk5e30f0World *w);
struct GRVWorld;
void Grabber_Update(GRVWorld *world);
void FUN_006595f0(TRAFFICANIMSYS_s *system);
void FUN_00658990(BDSYS_s *sys);
void GizmoSysEarlyUpdate(GIZMOSYS_s *gizmo_sys, void *world, f32 delta_time);
void PartsRunCallback_005845c0(f32 frame_time);
extern "C" void TerrainPlatformNewUpdate(void);
void UpdateSpecialSfx(SpecialSfxWorld *world);
void Teleports_ClearE8(WORLDINFO_s *world);
void FUN_005f0420(void);
void FUN_0043acd0(void);
void UpdateGameObjects(WORLDINFO_s *world);
void UpdateRumble(RUMBLE_PACKET_RESOURCE *packet);
void ResetShoveSystem(void);
i32 Cheat_IsOn(CHEAT_s *cheat);
void FloorTarget_Update(void);
void FUN_006428f0(i32 flag, f32 s);
void FUN_0066cfc0(WORLDINFO_s *world);
void Pulses_Update(LEVEL_SFX_PULSE *system);
void FUN_005d6000(void *world);
void FUN_00410fe0(char *pl);
void UpdateCables();
void FUN_0060ef10(Unk0060ef10Obj *obj);
void Bolts_Update(struct BTWorld_s *world);
void UpdateParts(f32 time);
void UpdateExplosions(void);
void FUN_006381c0(i32 effect0, i32 effect1, i32 count);
void UpdateRepeatSfx(void);
void GizmoSysLateUpdate(GIZMOSYS_s *gizmo_sys, void *world, f32 delta_time);
void RailSys_Update(List00632480 *list, f32 blend);
void FUN_0065ed40(char *obj);
void FUN_00430ff0(List00430f60 *l, f32 dt);
void UpdateRadios();
void FUN_005d5360(f32 elapsed);
void Cheats_Update(void);
void FUN_004396c0(void);
void UpdateRippleSet(RIPPLE_SET *set);
void FUN_006425e0(Unk6425e0Obj *o, i32 i);
void SetUnk009a7280(int v);
void FUN_0041a080(GAMECAMERA_s *camera);
void GameObjectToCameraDistances();
void SetCameraMatrices(void);
void FUN_005d7ee0(f32 dt);
void BackDrop_Update(f32 dt);
void FUN_005c9920(WorldView005c9920 *w);
void FUN_005a5280(void);
void NuTexUnk006e6fa0(float f);
void NuTexUnk006e6ba0();
void FUN_005a1100(GameTimingWorld *world, f32 *game_time);
void FUN_004dbe70(void);
void GameDisplaySettings(LEVEL_DISPLAY_unk *display, i32 *colours);
void NeedScreenGrab(i32 needed);

// GLOBAL: LEGOBATMAN 0x00acb714
extern i32 CUTSTOPGAME;
// GLOBAL: LEGOBATMAN 0x00acb798
extern i32 g_unk00acb798;
// GLOBAL: LEGOBATMAN 0x00a97ce0
extern i32 back_rgba[2];
// GLOBAL: LEGOBATMAN 0x00ab093c
extern i32 Paused;
// GLOBAL: LEGOBATMAN 0x00ab0944
extern i32 g_unk00ab0944;
// GLOBAL: LEGOBATMAN 0x00ab0888
i32 g_unk00ab0888;
// GLOBAL: LEGOBATMAN 0x00a97d30
extern i32 screendump;
// GLOBAL: LEGOBATMAN 0x009cabf4
i32 editor_active;
// GLOBAL: LEGOBATMAN 0x009cabc0
BlurParams004afd60 g_unk009cabc0;
// GLOBAL: LEGOBATMAN 0x00abe184
extern i32 Grass_Available;
class SfxThingManager;
// GLOBAL: LEGOBATMAN 0x00ad2a50
extern SfxThingManager *g_sfxThingManager;
// GLOBAL: LEGOBATMAN 0x00acd7f4
SHADOWMTL_s *CharShadowMtl;
// GLOBAL: LEGOBATMAN 0x00aca8a8
struct LEVELDATA_s;
extern LEVELDATA_s *TITLES_LDATA;
// GLOBAL: LEGOBATMAN 0x00aca8c0
extern LEVELDATA_s *CREDITS_LDATA;
// GLOBAL: LEGOBATMAN 0x00aca8bc
extern LEVELDATA_s *STATUS_LDATA;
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
i32 g_unk00965850 = 1;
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
i32 NuRndrBeginScene(i32);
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
void DrawStreaks(void);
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
void BackDrop_Draw(f32 alpha, i32 flag);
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

// FUNCTION: LEGOBATMAN 0x004aede0
static __forceinline void Unk_004aede0(void) {
  g_unk009cabc0.f0 = 0.025f;
  g_unk009cabc0.f18 = 0;
  g_unk009cabc0.fc = 10.0f;
  g_unk009cabc0.f4 = 1.0f;
  g_unk009cabc0.f10 = 4.0f;
  g_unk009cabc0.f14 = 2.0f;
  g_unk009cabc0.f8 = 1.25f;
}

// Keeps an out-of-line copy of the header static above (no direct caller).
void (*Unk_AddrUser_004aede0(void))(void) { return Unk_004aede0; }

// from saga-pc batman.cpp
// FUNCTION: LEGOBATMAN 0x004aee50
static void DrawSortedDebris(i32 paused) {
  UpdateDebrisRenderStackPriority();
  SortDebrisRenderStack();
  DebrisDraw(paused ^ editor_active, 1);
  DebrisDraw(paused ^ editor_active, 0);
}

// Keeps DrawSortedDebris alive and static; its caller is not known.
void Unk_InlineUser_004aee50(i32 paused) {
  DrawSortedDebris(paused);
  DrawSortedDebris(paused);
  DrawSortedDebris(paused);
}

// FUNCTION: LEGOBATMAN 0x004aee90
static __declspec(noinline) void NuMainUpdateFrame(World004afd60 *world,
                                                   i32 *frame_flag) {
  Object004aee90 *object;
  LevelData004afd60 *level;
  i32 i;
  void (*callback)(World004afd60 *);
  void *wind_objects[8];
  void *pads[2];
  ProcessData004aee90 packet;

  UpdateFrameCounters();
  PortalDoors_Update((WORLDINFO_s *)world);
  FUN_006eab80(g_unk00940f44);
  if (Paused == 0) {
    GameAISysStartFrame((Ai446990Sys *)world->ai_sys);
  }
  g_unk00acd9a0[1] = 0.0f;
  g_unk00acd9a0[0] = 0.0f;
  g_unk009608a0 = -1;
  FUN_0048e060();
  DoInput((WORLDINFO_s *)world);
  if (memcard_autosaveenabled != 0 && memcard_autosavedisabled != 0 &&
      (world == 0 || world->area == 0 || !world->area->ending) &&
      NewMode == 0 && (LevelData004afd60 *)NewLData == 0 &&
      FadeSys.fade == 0.0f && editor_active == 0 &&
      (g_unk00a97bb4 == 0 || g_unk00a97bb4(world) == 0)) {
    if (CUTSTOPGAME == 0 && MiniCutCam == 0 && g_unk00acb788 == 0) {
      if (((Menu004aee90 *)g_unk00ad69e4)[g_unk0099e384].menu != -1) {
        if (MenuAutosaveBusyCheck() == 0 &&
            ((MenuInfo004aee90 *)
                 MenuInfo)[((Menu004aee90 *)g_unk00ad69e4)[g_unk0099e384].menu]
                    .id != 1 &&
            ((MenuInfo004aee90 *)
                 MenuInfo)[((Menu004aee90 *)g_unk00ad69e4)[g_unk0099e384].menu]
                    .id != 4) {
          NewMenuBatte(0x3f3, 0, -1);
        } else {
          memcard_autosavedisabled = 0;
          memcard_autosaveenabled = 0;
        }
      } else if (world != 0 && world->current_level->bits.status) {
        if (((Mission004aee90 *)g_unk00ad19e0)->state == 0xb) {
          NewMenuBatte(0x3f3, 0, -1);
        }
      } else if (Paused == 0) {
        for (i = 0; i < 2; ++i) {
          object = ((Object004aee90 **)Player)[i];
          if (object != 0 && object->active) {
            PauseGame(object->pad - GamePad);
            break;
          }
        }
      }
    }
  }
  pads[0] = GamePad[0].bound_pad;
  pads[1] = GamePad[1].bound_pad;
  packet.frame_time = FRAMETIME;
  packet.paused = Paused;
  packet.pads = pads;
  packet.controller_count = 2;
  ((GameThings004afd60 *)g_sfxThingManager)->ProcessThings(&packet);
  if (g_unk00a28b4c == 0) {
    if (Paused != 0 &&
        ((Menu004aee90 *)g_unk00ad69e4)[g_unk0099e384].menu == 4) {
      Unk_00535a80((*(Options004aee90 *)&TempOptions).dolby_surround, 0);
    } else {
      Unk_00535a80(((GameSave004aee90 *)Game_)->options.dolby_surround, 0);
    }
    NuSound3Update();
    UpdateLevelSfx((WORLDINFO_s *)world, Paused);
    Unk_00535b90(
        ((GameSave004aee90 *)Game_)->options.rumble[0] != 0 && Player[0] != 0 &&
                ((Object004aee90 **)Player)[0]->active
            ? ((Object004aee90 **)Player)[0]->pad->bound_pad
            : 0,
        ((GameSave004aee90 *)Game_)->options.rumble[1] != 0 && Player[1] != 0 &&
                ((Object004aee90 **)Player)[1]->active
            ? ((Object004aee90 **)Player)[1]->pad->bound_pad
            : 0);
    Unk_00535b80(FRAMETIME);
    SoundUpdate(FRAMETIME);
    ProcessMusicChanges(
        (Unk5a08a0Obj *)world->current_level,
        (MusicOptions005a0af0 *)&((GameSave004aee90 *)Game_)->options);
  }
  for (i = 0; i < 8; ++i) {
    if (Player[i] != 0) {
      wind_objects[i] = &((Object004aee90 **)Player)[i]->lower_position;
    } else {
      wind_objects[i] = 0;
    }
  }
  if (Paused != 0 && screendump == 0 && !IsScreenGrabNeeded()) {
    SetUnk009a7284(0.0f);
    SetUnk009a6dd8(2);
    SetUnk029f3f84(1);
    ((NuCam004aee90 *)pNuCam)->mtx = GameCam->render_mtx;
    NuCameraSet((i32)((NUCAMERA *)pNuCam));
    FUN_004b3560(GamePad, 1);
    for (i = 0; i < 2; ++i) {
      object = ((Object004aee90 **)Player)[i];
      if (object != 0) {
        UpdateCoinPacket(object->coin_packet, object->active,
                         object->player_index);
      }
    }
    FUN_005836a0(1);
  } else {
    SetUnk029f3f84(0);
    rtlFrameUpdate(FRAMETIME);
    g_unk009cca68 = 0;
    SetTexAnimSignals();
    SetUnk009a6dd8(0xffff);
    CutScenes_Start((CutWorld *)world);
    CutScenes_Update((CutWorld *)world, Paused != 0 && !IsScreenGrabNeeded());
    FUN_00431b90((Unk431ac0Ctr *)&adaptivedifficulty);
    SockSlotsFixup((SockOwnerView *)world);
    if (world->current_level->bits.terrain) {
      TerrainPlatformOldUpdate();
    }
    if (world->giz_flow != 0 && ((Cut004aee90 *)g_unk00acb71c == 0 ||
                                 ((Cut004aee90 *)g_unk00acb71c)->giz_flow)) {
      ProcessGizFlow(world->giz_flow, FRAMETIME);
    }
    if (world->ai_path_cnx_control_sys != 0) {
      FUN_00448540((Ai447fb0System *)world->ai_path_cnx_control_sys);
    }
    if (world->current_gscn != 0) {
      NuGScnUpdate(world->current_gscn, FRAMETIME * 60.0f);
    }
    GameAnimSys_Update((GAMEANIMSYS_s *)world->game_anim_sys);
    edanimUpdateObjects(FRAMETIME);
    if (Grass_Available != 0) {
      NuWindUpdateArray((NuWVec **)wind_objects);
      NuFadeObjUpdateArray((nuvec_s **)wind_objects);
    }
    FUN_0058e6f0((RtlUpdView *)world->rtl_set, FRAMETIME);
    FUN_006391b0((Unk639100Sys *)world->f2bec);
    FUN_006374f0(-1, -1);
    Unk_005f3630((Unk5f3630Set *)((World004afd60 *)WORLD)->f53a0);
    FUN_005e3410((Unk5e30f0World *)world);
    Grabber_Update((GRVWorld *)world);
    FUN_006595f0(world->trafficanim_sys);
    FUN_00658990((BDSYS_s *)world->f52f4);
    GizmoSysEarlyUpdate(world->gizmo_sys, world, FRAMETIME);
    PartsRunCallback_005845c0(FRAMETIME);
    callback = world->current_level->update_early;
    if (callback != 0) {
      callback(world);
    }
    if (world->current_level->bits.terrain) {
      TerrainPlatformNewUpdate();
    }
    UpdateSpecialSfx((SpecialSfxWorld *)world);
    Teleports_ClearE8((WORLDINFO_s *)world);
    FUN_005f0420();
    if (g_unk00a97bac[0] > 0.0f) {
      g_unk00a97bac[0] -= FRAMETIME;
    }
    if (g_unk00a97bb0 > 0.0f) {
      g_unk00a97bb0 -= FRAMETIME;
    }
    g_unk00ad10b8 = 0;
    g_unk00aca6b4 = 0;
    if (CUTSTOPGAME == 0) {
      FUN_0043acd0();
      UpdateGameObjects((WORLDINFO_s *)world);
    } else {
      for (i = 0; i < 8; ++i) {
        object = ((Object004aee90 **)Player)[i];
        if (object != 0 && object->active && object->pad->bound_pad != 0) {
          UpdateRumble(&object->pad->rumble);
        }
      }
    }
    ResetShoveSystem();
    if (CUTSTOPGAME == 0) {
      if (Cheat_IsOn(&g_unk00936f10[CHEAT_ADAPTIVEDIFFICULTY]) == 0) {
        g_unk009c59d8 = 0.0f;
      }
      FloorTarget_Update();
      FUN_006428f0(g_unk00ac73a8, g_unk009c3500);
      FUN_0066cfc0((WORLDINFO_s *)world);
      Pulses_Update((LEVEL_SFX_PULSE *)world->pulses_sys);
      FUN_005d6000(world);
      FUN_00410fe0((char *)world);
      UpdateCables();
      FUN_0060ef10((Unk0060ef10Obj *)world);
      Bolts_Update((struct BTWorld_s *)world);
      UpdateParts(FRAMETIME);
      if (brickimpactwait > 0.0f) {
        brickimpactwait -= FRAMETIME;
      }
      if (g_unk009c8f30 > 0.0f) {
        g_unk009c8f30 -= FRAMETIME;
      }
      if (g_unk009cb094 > 0.0f) {
        g_unk009cb094 -= FRAMETIME;
      }
      if (chattersfxwait > 0.0f) {
        chattersfxwait -= FRAMETIME;
      }
      if (g_unk009c5b30 > 0.0f) {
        g_unk009c5b30 -= FRAMETIME;
      }
      if (g_unk009c5b34 > 0.0f) {
        g_unk009c5b34 -= FRAMETIME;
      }
      UpdateExplosions();
      FUN_006381c0(world->game_debris_sys->entries[20].effect,
                   world->game_debris_sys->entries[21].effect, 180);
      UpdateRepeatSfx();
      GizmoSysLateUpdate(world->gizmo_sys, world, FRAMETIME);
      RailSys_Update((List00632480 *)world->f528c, FRAMETIME);
      FUN_0065ed40((char *)world);
      FUN_00430ff0(world->f5300, FRAMETIME);
      UpdateRadios();
      FUN_005d5360(FRAMETIME);
      Cheats_Update();
    }
    if (world->f53b4 != 0) {
      world->f53b4->Unk_00656db0();
    }
    FUN_004b3560(GamePad, 1);
    FUN_005836a0(0);
    if (CUTSTOPGAME == 0) {
      FUN_004396c0();
    }
    UpdateRippleSet(g_unk009c5b24);
    FUN_006425e0((Unk6425e0Obj *)world, 0x3e);
    SetUnk009a7284(1.0f);
    SetUnk009a7280(0xffff);
    FUN_0041a080((GAMECAMERA_s *)GameCam);
    GameObjectToCameraDistances();
    SetCameraMatrices();
    if (CUTSTOPGAME == 0) {
      FUN_005d7ee0(FRAMETIME);
    }
    if ((world->area != 0 && world->area->hub) ||
        world->current_level == ((LevelData004afd60 *)TITLES_LDATA) ||
        world->current_level == ((LevelData004afd60 *)STATUS_LDATA) ||
        world->current_level->bits.status ||
        world->current_level == (LevelData004afd60 *)CREDITS_LDATA) {
      BackDrop_Update(FRAMETIME);
    }
  }
  callback = world->current_level->always_update;
  if (callback != 0) {
    callback(world);
  }
  FUN_005c9920((WorldView005c9920 *)world);
  FUN_005a5280();
  if (Paused != 0 && editor_active == 0) {
    NuTexUnk006e6fa0(0.0f);
  } else {
    NuTexUnk006e6fa0(FRAMETIME / (1.0f / 60.0f));
  }
  NuTexUnk006e6ba0();
  FUN_005a1100((GameTimingWorld *)world,
               &((GameSave004aee90 *)Game_)->game_time);
  FUN_004dbe70();
  *frame_flag = 0;
  GameDisplaySettings((LEVEL_DISPLAY_unk *)world->current_level->display,
                      back_rgba);
  if ((NewMode == 0 && (LevelData004afd60 *)NewLData == 0) ||
      FadeSys.fade != 0.0f) {
    return;
  }
  level = world->current_level;
  if (level != 0 && level->bits.status &&
      (((LevelData004afd60 *)NewLData)->flags & 0x1000000) == 0 &&
      ((LevelData004afd60 *)NewLData)->area_index != -1 &&
      !((AreaData004aee90 *)
            ADataList)[((LevelData004afd60 *)NewLData)->area_index]
           .ending) {
    FadeSys.fade = 1.0f;
    NeedScreenGrab(0);
    return;
  }
  if (FadeSys.pending_type == -1 || ((LevelData004afd60 *)NewLData != 0 &&
                                     ((World004afd60 *)WORLD)->current_level !=
                                         (LevelData004afd60 *)NewLData)) {
    FADETYPE fade_type;

    if ((((World004afd60 *)WORLD)->current_level != 0 &&
         (LevelData004afd60 *)NewLData != 0 &&
         ((World004afd60 *)WORLD)->current_level !=
             (LevelData004afd60 *)NewLData &&
         ((LevelData004afd60 *)NewLData ==
              ((LevelData004afd60 *)TITLES_LDATA) ||
          ((World004afd60 *)WORLD)->current_level ==
              ((LevelData004afd60 *)TITLES_LDATA) ||
          (LevelData004afd60 *)NewLData ==
              ((LevelData004afd60 *)CREDITS_LDATA) ||
          (SuperStory != 0 &&
           ((World004afd60 *)WORLD)->current_level->bits.status &&
           ((AreaData004aee90 *)
                ADataList)[((LevelData004afd60 *)NewLData)->area_index]
               .ending)) &&
         g_unk00acb6c0 == 0) ||
        ((LevelData004afd60 *)NewLData != 0 &&
         ((LevelData004afd60 *)NewLData)->area_index !=
             ((World004afd60 *)WORLD)->area_index &&
         (SuperStory == 0 || ((World004afd60 *)WORLD)->area->ending) &&
         g_unk00acb6c0 == 0)) {
      fade_type.type = g_unk009441a4();
      FadeSys.SetFade(fade_type, 0);
    } else {
      fade_type.type = g_unk009441a0();
      FadeSys.SetFade(fade_type, 0);
    }
  }
  FadeSys.SetStage(2);
}

// FUNCTION: LEGOBATMAN 0x004afd60
static __declspec(noinline) void NuMainRenderWorld(World004afd60 *world) {
  GameFog_Update((FogWorld_unk *)world);
  FUN_00409140();
  HideAllSpecials((Unk005a46b0Obj *)world);
  SetLevelLights(world->rtl_set, 1.0f);
  SetSpotLightMode();
  FUN_00738df0();
  if (CUTSTOPGAME == 0) {
    DrawGameObjectsProcess();
  }
  SetShadowLight();
  NuRndrBeginScene(1);
  SetUnk029f2d6c((Unk714e50Params *)&g_unk009cabc0);
  SpeedBlur_Update();
  if (back_rgba[0] == back_rgba[1]) {
    NuRndrClear(0x1f00, back_rgba[0], 1.0f);
  } else {
    NuRndrGradClear(0xf00, back_rgba[0], back_rgba[1], 1.0f);
  }
  if (CUTSTOPGAME == 0) {
    EnableShadowMapRendering(0);
    DrawParts(Paused);
    ResetShadowMapRendering();
    if (CUTSTOPGAME == 0) {
      DrawGameObjects();
    }
  }
  Grabber_Draw((WORLDINFO_s *)world);
  FUN_005aabd0((char *)world);
  SetLevelLights(world->rtl_set, 1.0f);
  if (editor_active == 0 && (Paused == 0 || g_unk00ab0944 != 0) &&
      CUTSTOPGAME == 0) {
    FUN_0062d160();
    FUN_004d6360();
  }
  if (CUTSTOPGAME == 0) {
    FUN_0062d440();
  }
  i32 paused = screendump != 0 ? g_unk00ab0888 : Paused;
  if (IsScreenGrabNeeded()) {
    paused = 0;
  }
  if ((CUTSTOPGAME == 0 || g_unk00acb798 != 0) && world->parallax->active) {
    FUN_005a4780((nuhspecial_s *)world->parallax->special);
  }
  if (CUTSTOPGAME == 0) {
    FUN_005c82d0((WorldView140 *)world);
    FUN_0060efa0((Unk0060efa0Obj *)world);
    DrawFaders((WORLDINFO_s *)world);
    DrawStreaks();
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
  ((GameThings004afd60 *)g_sfxThingManager)->RenderThings(0);
  FUN_0061b7f0((char *)world);
  FUN_0071de90((i32)CharShadowMtl);
  FUN_007228d0(paused);
  if (world->current_level == ((LevelData004afd60 *)TITLES_LDATA) ||
      (world->current_level->flags & 0x400) != 0 ||
      world->current_level == ((LevelData004afd60 *)CREDITS_LDATA) ||
      (world->current_level == ((LevelData004afd60 *)STATUS_LDATA) &&
       (g_unk00ad1964 & 0x400) != 0)) {
    BackDrop_Draw(1.0f, 0);
  }
  if (MainRenderTime != 1.0f) {
    BackDrop_Draw(1.0f - MainRenderTime, 0);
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
  DebrisDraw(editor_active ^ paused, 1);
  DebrisDraw(editor_active ^ paused, 0);
  FUN_00737e10(0);
  FUN_0057f3e0();
  if (screendump == 0) {
    Unk004198d0();
  }
}

// GLOBAL: LEGOBATMAN 0x00941090
extern MENUFNINFO_s g_unk00941090[];
// GLOBAL: LEGOBATMAN 0x0095eb94
extern i32 LANGUAGECOUNT;
// GLOBAL: LEGOBATMAN 0x00944cd0
extern LANGUAGEDATA_s g_unk00944cd0[];
// GLOBAL: LEGOBATMAN 0x00ab0950
extern i32 GAMEDEMO;
// GLOBAL: LEGOBATMAN 0x00ab3988
extern i32 g_unk00ab3988;
// GLOBAL: LEGOBATMAN 0x00936e80
extern Trailer004b01d0 g_unk00936e80[];
// GLOBAL: LEGOBATMAN 0x00a958b8
extern VARIPTR characterbuffer_base;
// GLOBAL: LEGOBATMAN 0x00a958bc
extern variptr_u characterbuffer_ptr;
// GLOBAL: LEGOBATMAN 0x00a958c0
extern variptr_u characterbuffer_end;
// GLOBAL: LEGOBATMAN 0x00a95fe4
extern f32 g_unk00a95fe4;
// GLOBAL: LEGOBATMAN 0x009cac00
i32 g_unk009cac00;
// GLOBAL: LEGOBATMAN 0x009cac04
i32 g_unk009cac04;
// GLOBAL: LEGOBATMAN 0x009cac08
i32 g_unk009cac08;
// GLOBAL: LEGOBATMAN 0x009cac0c
i32 g_unk009cac0c;
// GLOBAL: LEGOBATMAN 0x009cac10
i32 g_unk009cac10;
// GLOBAL: LEGOBATMAN 0x009cac14
i32 g_unk009cac14;
// GLOBAL: LEGOBATMAN 0x00aca8c4
extern i32 g_unk00aca8c4;
// GLOBAL: LEGOBATMAN 0x00aca894
struct LEVELDATA_s;
extern LEVELDATA_s *LDataList;
// GLOBAL: LEGOBATMAN 0x009629c4
extern i32 g_unk009629c4;
// GLOBAL: LEGOBATMAN 0x00aca34c
extern i32 g_unk00aca34c;
struct Unk_LastAData;
// GLOBAL: LEGOBATMAN 0x00aca558
extern Unk_LastAData *LastAData;
// GLOBAL: LEGOBATMAN 0x00ab0884
extern i32 NextArea_FreePlay;
// GLOBAL: LEGOBATMAN 0x00ab0894
extern i32 FreePlay;
// GLOBAL: LEGOBATMAN 0x009ca1dc
extern i32 g_unk009ca1dc;
// GLOBAL: LEGOBATMAN 0x00936e34
extern i32 g_unk00936e34;
// GLOBAL: LEGOBATMAN 0x00aca898
extern LEVELDATA_s *LastLData;
// GLOBAL: LEGOBATMAN 0x00b03964
extern i32 highallocaddr;
// GLOBAL: LEGOBATMAN 0x009cabf0
u8 g_unk009cabf0;
// GLOBAL: LEGOBATMAN 0x00ad210c
extern GIZAIMESSAGESYS_s *gizaimessagesys;
// GLOBAL: LEGOBATMAN 0x00aca570
extern i32 g_unk00aca570;
// GLOBAL: LEGOBATMAN 0x00ad2110
GIZAIMESSAGE_s *g_unk00ad2110;
struct GameObject_s;
// GLOBAL: LEGOBATMAN 0x00ab3984
extern GameObject_s *player2;
// GLOBAL: LEGOBATMAN 0x009c5a04
extern i32 g_unk009c5a04;
struct MISSIONSYS;
// GLOBAL: LEGOBATMAN 0x00acd7f8
MISSIONSYS *MissionSys;
// GLOBAL: LEGOBATMAN 0x00ab084c
extern i32 ChallengeMode;
struct SUPERCOUNTER;
// GLOBAL: LEGOBATMAN 0x00ab096c
SUPERCOUNTER *g_unk00ab096c;
// GLOBAL: LEGOBATMAN 0x009686d4
extern i32 g_unk009686d4;
// GLOBAL: LEGOBATMAN 0x009608a8
extern volatile i32 g_unk009608a8;
// GLOBAL: LEGOBATMAN 0x00ab39d8
i32 g_unk00ab39d8;
struct StreamState00ab39d0;
// GLOBAL: LEGOBATMAN 0x00ab39d0
extern StreamState00ab39d0 g_unk00ab39d0;
// GLOBAL: LEGOBATMAN 0x009c61c4
extern i32 g_unk009c61c4;
// GLOBAL: LEGOBATMAN 0x009c5fe8
extern i32 party_cant_be_under_cover;
// GLOBAL: LEGOBATMAN 0x00ad0bc8
extern i32 g_unk00ad0bc8;
// GLOBAL: LEGOBATMAN 0x00a95dc0
extern NuMusic music_man;
// GLOBAL: LEGOBATMAN 0x009cae34
i32 g_unk009cae34;
// GLOBAL: LEGOBATMAN 0x009c5a58
extern i32 g_unk009c5a58;
// GLOBAL: LEGOBATMAN 0x00ab39e4
i32 g_unk00ab39e4;
// GLOBAL: LEGOBATMAN 0x00960314
extern i32 BonusWinner;
// GLOBAL: LEGOBATMAN 0x009608ac
extern i32 reset_load;
// GLOBAL: LEGOBATMAN 0x00a97c58
extern f32 MainRenderTargetTime;
// GLOBAL: LEGOBATMAN 0x00963954
extern i32 g_unk00963954;
// GLOBAL: LEGOBATMAN 0x009d5844
extern volatile i32 nuapi_forced_frame_time;
// GLOBAL: LEGOBATMAN 0x009cac40
i64 g_unk009cac40;
// GLOBAL: LEGOBATMAN 0x009cac48
i32 g_unk009cac48;
// GLOBAL: LEGOBATMAN 0x0096089c
extern i32 g_unk0096089c;
// GLOBAL: LEGOBATMAN 0x00ab39dc
volatile i32 g_unk00ab39dc;
// GLOBAL: LEGOBATMAN 0x00acafd0
extern i32 g_unk00acafd0;
// GLOBAL: LEGOBATMAN 0x00ab39e0
i32 g_unk00ab39e0;
// GLOBAL: LEGOBATMAN 0x009cabec
FadeSystem *g_unk009cabec;
// GLOBAL: LEGOBATMAN 0x00963c54
extern i32 g_unk00963c54;
// GLOBAL: LEGOBATMAN 0x00aca438
extern i32 g_unk00aca438;
// GLOBAL: LEGOBATMAN 0x00ab39d4
f32 g_unk00ab39d4;
// GLOBAL: LEGOBATMAN 0x009c58d0
extern f32 g_unk009c58d0;
// GLOBAL: LEGOBATMAN 0x0094d3a0
extern i32 g_unk0094d3a0;
// GLOBAL: LEGOBATMAN 0x00a97d34
extern i32 g_unk00a97d34;
// GLOBAL: LEGOBATMAN 0x009cac30
i32 g_unk009cac30;
// GLOBAL: LEGOBATMAN 0x0095f84c
extern i32 g_unk0095f84c;
// GLOBAL: LEGOBATMAN 0x009cac58
i32 g_unk009cac58;
// GLOBAL: LEGOBATMAN 0x00b05984
i32 g_unk00b05984;
// GLOBAL: LEGOBATMAN 0x009cabf8
i32 g_unk009cabf8;
// GLOBAL: LEGOBATMAN 0x009cabfc
i32 g_unk009cabfc;
// GLOBAL: LEGOBATMAN 0x00a9601c
extern f32 g_unk00a9601c;
// GLOBAL: LEGOBATMAN 0x00ad31bc
i32 g_unk00ad31bc;
// GLOBAL: LEGOBATMAN 0x0095f834
extern i32 g_unk0095f834;
// GLOBAL: LEGOBATMAN 0x009cb33c
extern i32 netclient;
// GLOBAL: LEGOBATMAN 0x00aca8c8
extern i32 g_unk00aca8c8;
// GLOBAL: LEGOBATMAN 0x00ab0578
extern OPTIONSSAVE_s *Game_OptionsSave;
// GLOBAL: LEGOBATMAN 0x009ca960
extern i32 LevelChangesInArea;
// GLOBAL: LEGOBATMAN 0x00ad1178
extern i32 Arcade;
// GLOBAL: LEGOBATMAN 0x009638a8
i32 hub_from_arcade = -1;
struct StatusPacket64d2c0;
// GLOBAL: LEGOBATMAN 0x00ad18a8
extern StatusPacket64d2c0 g_unk00ad18a8;
// GLOBAL: LEGOBATMAN 0x00ad12ac
u8 g_unk00ad12ac[8];
struct Unk0041e150Rec;
// GLOBAL: LEGOBATMAN 0x00ab3658
extern Unk0041e150Rec PlayerProgress[8];
// GLOBAL: LEGOBATMAN 0x00ab36f8
extern i16 PlayerList[8];
// GLOBAL: LEGOBATMAN 0x00ab398c
extern i32 UsePlayerList;
// GLOBAL: LEGOBATMAN 0x00ab0954
i32 g_unk00ab0954;
// GLOBAL: LEGOBATMAN 0x00acb068
extern i32 Door_UseCutCam;

extern "C" void *memset(void *dst, int value, unsigned int size);
#pragma intrinsic(memset)

void NuCommandLine(int *__restrict argc, char ***__restrict argv);
void WorldInfo_InitOnce(void);
extern "C" void InitOnce(i32 argc, char **argv);
void DrawSaveSlots(menu_s *menu, f32 y);
void MenuInitialise(MENUFNINFO_s *menu_info, i32 menu_id_count,
                    i32 language_count,
                    void (*draw_save_slots_fn)(menu_s *, f32),
                    i32 is_fade_enabled, i32 is_shadow_enabled);
void MenuReset(void);
i32 FUN_0071a010(i32 v);
i32 FUN_0071a020(i32 v);
void FUN_00447d00();
void APITransparentInit(void);
void NuSoundSetScaledValue(f32 v);
void FUN_0063f340(void);
void GamePads_Init(void);
void bgProcInit(void);
void FinishLoop(i32 frames);
void Text_InitLanguageList(LANGUAGEDATA_s *language_list);
void Text_SetLanguage(i32 language, i32 unused);
void StartPerm(void);
void FUN_004f84b0(void);
void EndPerm(void);
i32 FUN_00674a00(const char *name, void *buffer, void **end, f32 frameTime,
                 i32 (*callback)(void), f32 volume, i32 flag);
void Unk004091f0(void);
void Areas_OpenAll(i32 flag);
void Hub_MakeModelList(AREADATA_s *area);
void ReCalculateCompletionPoints();
void NuFrameBegin(void);
f32 NuFrameEnd(void);
void SetUnk00ad2590(u8 v);
void SetUnk00ad2594(u16 v);
void ResetAndInitGameAISys(void);
void InitObstacleCallbacks(void);
extern "C" void NuMemDumpFn(int min_size);
void ResetGizAIMessageSys(struct gizaimessagesys_s *sys);
void Unk_ClearListF28(char *obj);
GIZAIMESSAGE_s *CheckGizAIMessage(GIZAIMESSAGESYS_s *sys, char const *name,
                                  GIZAIMESSAGE_s *message);
void SuperCounter_CreateAIMessages(i32 area, i32 level, u8 *counter, u16 *save,
                                   i32 n);
void Mission_Clear(MISSIONSYS_s *ms);
i32 FUN_0059f0a0(i32 force);
void CharacterBitsClear();
void FUN_004ac000(void);
void FUN_00426ec0(void);
void FUN_005c9860(i32 unused);
void ClearLevData(void);
void WorldInfo_Activate(void);
void FUN_00437280();
void DebrisGlassInit(void);
void CableInitScale(void);
void InitSnakes(WORLDINFO_s *world);
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
void FUN_004785a0(char *obj);
int NuSound3SetReverb(int v);
void FUN_004abda0(void);
void FUN_005a0960(Unk5a08a0Obj *o, i32 same, Unk5a0960Flag *f, i32 flag);
void legoSetMusicVolume(float v);
void ResetFrameCounters(void);
void FUN_006424c0(UnkWorldPage2 *w);
void edgraStartPage(i8 page);
void edgraStopPage(i8 page);
void FUN_005f7b30(Unk005f7b30View *a);
void FUN_005f7b50(Unk005f7b30View *a);
void ClearPause();
void NuPause(i32 paused);
void CheckResetBits();
void RestoreGameCut(void);
void NuVideoRollingFrameRateReset(void);
void CutScenes_BGLoadManager();
i32 NuProcessSystemEvents(void);
extern "C" void NuIsRenderingPossible();
int NuVideoGetSwapMode(void);
void NuTimeBarSlotReset(i32 set, i32 slot);
void NuTimeBarSlotBegin(i32 bar, i32 slot, i32 value);
void SetDebrisF32(f32 v);
i32 GetMenuID();
void InitPanel(i32 flag);
i32 CutScene_PlayingOrRequested(void *cutscene);
void EndChallenge(i32 mode, i32 b);
void FUN_005a5020(i32 widescreen);
void Unk_005a0e20(void);
extern "C" void NoRender(void);
void FUN_005a5330(i32 widescreen);
void FUN_005a57d0(void);
extern "C" void HandleStillRender(void);
void FUN_004e2520(void);
void FUN_0061e4a0();
void LightList_DestroyAll(LightList005f2830 *list);
void ViewCamSetActive(void *cam, i32 flag);
void NuSound3StopRumble(void);
void Unk_00528a10(void);
void FUN_00642510(UnkWorldPage2 *w);
void CutScenes_Stop(cutsys_s *system);
void NuSound3FlushLoops(void);
struct CreditsObj_s;
void CreditsObjRelease(CreditsObj_s *obj);
void FUN_00637cf0(void);
void ReleaseAllTakeOvers(void);
void FUN_004abac0(i32 area, i32 flag);
f32 SetMusicVolumeFromOptions0059f3c0(OPTIONSSAVE_s *options);
void Door_Reset();
void MusicClearAll(void);
void FUN_0055acd0(void);
void FUN_0064d2c0(void *world);
void Unk_006506b0(void);
i32 FUN_0041e150(i32 count);
void RememberPlayerIDs(i32 a, i32 b, i32 c);
void FreeGameObjectLights();
void FUN_004a9b20();
void WorldInfo_ClearAllIfScreenFaded(void);
i32 Game_Exit(i32 last_area);

static __forceinline void SetMessageOutputs004b01d0(GIZAIMESSAGE_s *message) {
  message->flags |= 1;
  message->output_values[0] = 1;
  message->output_values[1] = 0;
  message->output_count = 2;
}

// FUNCTION: LEGOBATMAN 0x004b01d0
i32 Batte_main(i32 argc, char **argv) {
  World004afd60 *saved_world;
  World004afd60 *active;
  GIZAIMESSAGE_s *message;
  FADETYPE fade_type;
  i32 current_episode;
  i32 previous_episode;
  f32 saved_frametime;
  i32 frame_flag;
  i64 vbcnt;
  i32 previous_vbcnt;
  i32 i;

  NuCommandLine(&argc, &argv);
  Unk_004aede0();
  WorldInfo_InitOnce();
  InitOnce(argc, argv);
  MenuInitialise(g_unk00941090, 0x1c, LANGUAGECOUNT, DrawSaveSlots, 1, 0);
  MenuReset();
  FUN_0071a010(1);
  FUN_0071a020(1);
  FUN_00447d00();
  APITransparentInit();
  NuSoundSetScaledValue(0.5f);
  FUN_0063f340();
  GamePads_Init();
  bgProcInit();
  FinishLoop(2);
  Text_InitLanguageList(g_unk00944cd0);
  ((void (*)(i32, i32))Text_SetLanguage)(-1, 0);
  StartPerm();
  FUN_004f84b0();
  EndPerm();

  if (GAMEDEMO != 0) {
    saved_world = ((World004afd60 *)WORLD);
    WORLD = 0;
    g_unk00ab3988 = 0;
    ((i32 (*)(const char *, void *, void **, f32, i32 (*)(void), f32,
              i32))FUN_00674a00)(
        g_unk00936e80[0].name, (u32 *)&characterbuffer_ptr,
        (void **)&characterbuffer_end, g_unk00a95fe4, 0,
        (f32)(((GameSave004aee90 *)Game_)->options.music_volume / 10.0),
        ((GameSave004aee90 *)Game_)->options.widescreen);
    FinishLoop(2);
    Unk004091f0();
    WORLD = (WORLDINFO_s *)saved_world;
  }
  if (g_unk009cac00 != 0) {
    Areas_OpenAll(0);
  }
  if (g_unk00aca8c4 == -1) {
    g_unk00aca8c4 = 0;
  }
  if (((LevelData004afd60 *)TITLES_LDATA) != 0 &&
      g_unk00aca8c4 == ((LevelData004afd60 *)TITLES_LDATA)->index) {
    NextArea_FreePlay = 0;
    FreePlay = 0;
    g_unk009ca1dc = 0;
  }

  g_unk009629c4 = ((LevelData004afd60 *)LDataList)[g_unk00aca8c4].area_index;
  g_unk00aca34c = -1;
  (*(AreaData004aee90 **)&LastAData) = 0;
  if (g_unk009629c4 != -1 &&
      ((AreaData004aee90 *)ADataList)[g_unk009629c4].bonus) {
    NextArea_FreePlay = 1;
    FreePlay = 1;
  } else if (GAMEDEMO > 1 || (GAMEDEMO != 0 && FreePlay != 0)) {
    GAMEDEMO = 2;
    FreePlay = 1;
  }
  g_unk009ca1dc = 0;
  g_unk009cac00 = 0;
  g_unk009cac10 = 0;
  g_unk009cac04 = 0;
  g_unk009cac08 = 0;
  g_unk009cac14 = 0;
  g_unk009cac0c = 0;
  if (g_unk009629c4 != -1 &&
      ((AreaData004aee90 *)ADataList)[g_unk009629c4].hub) {
    Hub_MakeModelList(
        (AREADATA_s *)&((AreaData004aee90 *)ADataList)[g_unk009629c4]);
  } else if (FreePlay != 0) {
    NextArea_FreePlay = 0;
    FreePlay = 0;
  }
  ReCalculateCompletionPoints();
  NuFrameBegin();
  NuFrameEnd();
  if (g_unk00936e34 != 0) {
    SetUnk00ad2590(2);
    SetUnk00ad2594(0x32);
  }

  for (;;) {
    if (g_unk00aca34c != -1 && ((LevelData004afd60 *)LastLData) != 0 &&
        (((LevelData004afd60 *)LastLData)->flags & 0x400) != 0 &&
        (g_unk009629c4 == -1 ||
         (!((AreaData004aee90 *)ADataList)[g_unk009629c4].ending &&
          !((AreaData004aee90 *)ADataList)[g_unk009629c4].hub))) {
      FinishLoop(2);
    }
    ResetAndInitGameAISys();
    InitObstacleCallbacks();
    highallocaddr = 0;
    current_episode =
        g_unk009629c4 != -1
            ? ((AreaData004aee90 *)ADataList)[g_unk009629c4].episode_index
            : -1;
    previous_episode =
        g_unk00aca34c != -1
            ? ((AreaData004aee90 *)ADataList)[g_unk00aca34c].episode_index
            : -1;
    if (g_unk009629c4 == -1 || current_episode == -1 ||
        (previous_episode != -1 && current_episode != previous_episode)) {
      SuperStory = 0;
    }
    if (g_unk009cabf0 != 0) {
      NuMemDumpFn(0);
    }
    if (g_unk009629c4 != -1 && g_unk009629c4 != g_unk00aca34c) {
      if (gizaimessagesys != 0) {
        ResetGizAIMessageSys((struct gizaimessagesys_s *)gizaimessagesys);
      }
    } else if (g_unk00aca570 != 0 && gizaimessagesys != 0) {
      Unk_ClearListF28((char *)gizaimessagesys);
    }

    message = CheckGizAIMessage(gizaimessagesys, "FreePlay", 0);
    if (message != 0) {
      message->value = (f32)FreePlay;
      SetMessageOutputs004b01d0(message);
    }
    g_unk00ad2110 = CheckGizAIMessage(gizaimessagesys, "Player2Active", 0);
    if (g_unk00ad2110 != 0) {
      g_unk00ad2110->value = player2 != 0 ? 1.0f : 0.0f;
      g_unk00ad2110->flags |= 1;
      g_unk00ad2110->output_values[0] = 1;
      g_unk00ad2110->output_values[1] = 0;
      g_unk00ad2110->output_count = 2;
    }
    if (g_unk009c5a04 != 0) {
      message = CheckGizAIMessage(gizaimessagesys, "MissionMode", 0);
      if (message != 0) {
        if ((MissionSys004b01d0 *)MissionSys != 0 &&
            ((MissionSys004b01d0 *)MissionSys)->state != 0) {
          message->value = 1.0f;
        }
        SetMessageOutputs004b01d0(message);
      }
      message = CheckGizAIMessage(gizaimessagesys, "ChallengeMode", 0);
      if (message != 0) {
        if (ChallengeMode != 0) {
          message->value = 1.0f;
        }
        SetMessageOutputs004b01d0(message);
      }
    }
    SuperCounter_CreateAIMessages(
        g_unk009629c4, g_unk00aca8c4, (u8 *)g_unk00ab096c,
        ((GameSave004aee90 *)Game_)->super_counter, 1);
    if (g_unk009629c4 == -1 ||
        ((AreaData004aee90 *)ADataList)[g_unk009629c4].episode_index == -1 ||
        !((AreaData004aee90 *)ADataList)[g_unk009629c4].minikit ||
        ((AreaData004aee90 *)ADataList)[g_unk009629c4].bonus) {
      ChallengeMode = 0;
      Mission_Clear(0);
    }
    if (FUN_0059f0a0(0) != 0) {
      CharacterBitsClear();
    }
    memset(Player, 0, sizeof(Player));
    if (g_unk009686d4 != -1 &&
        (*(u32 *)&characterbuffer_ptr) == (*(u32 *)&characterbuffer_base)) {
      ((i32 (*)(const char *, void *, void **, f32, i32 (*)(void), f32,
                i32))FUN_00674a00)(
          g_unk00936e80[g_unk009686d4].name, (u32 *)&characterbuffer_ptr,
          (void **)&characterbuffer_end, g_unk00a95fe4, 0,
          (f32)((GameSave004aee90 *)Game_)->options.music_volume / 10.0,
          ((GameSave004aee90 *)Game_)->options.widescreen);
    }
    g_unk009686d4 = -1;
    FUN_004ac000();
    FUN_00426ec0();
    if (g_unk009608a8 == -1 || g_unk009608a8 != g_unk00aca8c4) {
      g_unk00ab39d8 = g_unk00aca8c4;
      (*(i32 *)&g_unk00ab39d0) = 0;
      ((void (*)(i32))FUN_005c9860)(0);
    }
    g_unk009608a8 = -1;
    ClearLevData();
    g_unk009c61c4 = 0;
    party_cant_be_under_cover = g_unk00936e34 != 0;
    WorldInfo_Activate();
    FUN_00437280();
    DebrisGlassInit();
    ((void (*)(World004afd60 *))CableInitScale)(((World004afd60 *)WORLD));
    InitSnakes((WORLDINFO_s *)WORLD);
    active = (World004afd60 *)WorldInfo_CurrentlyActive();
    if (active != 0 && active->area != 0 && active->current_level != 0 &&
        (active->current_level->flags & 0x400) != 0) {
      FUN_004785a0((char *)active);
    }
    g_unk00ad0bc8 = 1;
    music_man.SetFader(1.0f, 0.0f);
    g_unk009cae34 = 0;
    NuSound3SetReverb(0);
    if ((g_unk009629c4 != -1 && g_unk009629c4 != g_unk00aca34c) ||
        g_unk00aca570 != 0) {
      FUN_004abda0();
    }
    FUN_005a0960((Unk5a08a0Obj *)((World004afd60 *)WORLD)->current_level, 0,
                 (Unk5a0960Flag *)&((GameSave004aee90 *)Game_)->options, 0);
    if (((World004afd60 *)WORLD)->current_level ==
            ((LevelData004afd60 *)TITLES_LDATA) &&
        ((GameSave004aee90 *)Game_)->options.music_enabled == 0) {
      legoSetMusicVolume(0.0f);
    }
    g_unk00aca570 = 0;
    g_unk009c5a58 = 1;
    g_unk00ab39e4 = 0;
    BonusWinner = -1;
    ResetFrameCounters();

    for (;;) {
      if (NewMode == 0) {
        reset_load = 1;
      }
      FUN_006424c0((UnkWorldPage2 *)WORLD);
      if (((World004afd60 *)WORLD)->page_grass != -1) {
        edgraStartPage((u8)((World004afd60 *)WORLD)->page_grass);
      }
      FUN_005f7b30((Unk005f7b30View *)WORLD);
      if (g_unk00a28b4c == 0) {
        NuSound3Update();
      }
      ClearPause();
      NuPause(0);
      if (g_unk00a28b4c == 0) {
        NuSound3Update();
      }
      if (FadeSys.pending_type == -1) {
        fade_type.type = g_unk009441a0();
        FadeSys.SetFade(fade_type, 0);
      }
      FadeSys.SetStage(1);
      MainRenderTargetTime = 1.0f;
      MainRenderTime = 1.0f;
      CheckResetBits();
      music_man.SetFader(1.0f, 0.0f);
      FUN_005a0960((Unk5a08a0Obj *)((World004afd60 *)WORLD)->current_level, 1,
                   (Unk5a0960Flag *)&((GameSave004aee90 *)Game_)->options, 0);
      if (((World004afd60 *)WORLD)->current_level ==
              ((LevelData004afd60 *)TITLES_LDATA) &&
          ((GameSave004aee90 *)Game_)->options.music_enabled == 0) {
        legoSetMusicVolume(0.0f);
      }
      if (g_unk00963954 != 0) {
        RestoreGameCut();
        music_man.ResumeTrack(0x10);
        NuSound3Update();
        g_unk00963954 = 0;
      }
      frame_flag = 0;
      NuRndrSwapStreamBuffers004b01d0();
      (void)nuapi_forced_frame_time;
      (void)nuapi_forced_frame_time;
      (void)nuapi_forced_frame_time;
      FRAMETIME = g_unk00a95fe4;
      g_unk009cac40 = 0;
      g_unk009cac48 = 0;
      if (reset_load != 0) {
        g_unk0096089c = -1;
        g_unk00ab39dc = -1;
        g_unk00acafd0 = 0;
        g_unk00ab39e0 = 0;
      }
      reset_load = 1;
      NuVideoRollingFrameRateReset();

      while (((NewMode == 0 && (LevelData004afd60 *)NewLData == 0) ||
              FadeSys.fade < 1.0f ||
              ((FadeInfo004b01d0 *)g_unk009cabec)->busy != 0 ||
              (g_unk00ab39dc != -1 &&
               (reset_load != 0 || (*(i32 *)&g_unk00ab39d0) != 0) &&
               NewMode == 0) ||
              (g_unk00963c54 != -1 && NewMode == 0)) &&
             (CutScenes_BGLoadManager(), NuProcessSystemEvents() != 0)) {
        NuIsRenderingPossible();
        NuVideoGetSwapMode();
        NuTimeBarSlotReset(0, 0xf);
        NuTimeBarSlotBegin(0, 0xf, (i32) "frmtmr");
        SetDebrisF32(FRAMETIME);
        InitPanel(GetMenuID() == 4
                      ? (*(Options004aee90 *)&TempOptions).widescreen
                      : ((GameSave004aee90 *)Game_)->options.widescreen);
        saved_frametime = FRAMETIME;
        g_unk00ab0944 = 0;
        if ((g_unk00ab39dc == -1 || g_unk00acafd0 == 0) && screendump == 0) {
          if (ChallengeMode == 1 && g_unk00aca438 >= 10 &&
              (((World004afd60 *)WORLD)->current_level->flags & 0x1000000) ==
                  0 &&
              MiniCutCam == 0 && CutScene_PlayingOrRequested(0) == 0 &&
              FadeSys.fade == 0.0f) {
            EndChallenge(2, 1);
          }
          NuMainUpdateFrame(((World004afd60 *)WORLD), &frame_flag);
        }
        if (g_unk00ab39dc != -1 && screendump == 0) {
          g_unk00ab39d4 += FRAMETIME;
        }
        if (g_unk00963c54 != -1 && screendump == 0) {
          g_unk009c58d0 += FRAMETIME;
        }
        FRAMETIME = saved_frametime;
        FUN_005a5020(GetMenuID() == 4
                         ? (*(Options004aee90 *)&TempOptions).widescreen
                         : ((GameSave004aee90 *)Game_)->options.widescreen);
        Unk_005a0e20();
        NuFrameBegin();
        if (g_unk0094d3a0 != 0) {
          if (g_unk00a97d34 == 0 || FadeSys.pending_type == 1) {
            if (MainRenderTime > 0.0f) {
              NuMainRenderWorld(((World004afd60 *)WORLD));
            } else {
              NoRender();
            }
          }
        }
        if (g_unk009cac30 == 0) {
          FUN_005a5330(((GameSave004aee90 *)Game_)->options.widescreen);
        }
        if (MainRenderTime != 1.0f) {
          g_unk0095f84c = 0;
        }
        FUN_005a57d0();
        HandleStillRender();
        if (g_unk009cac58 != 0) {
          g_unk009cac58 = 0;
          MainRenderTargetTime = 1.0f;
          MainRenderTime = 1.0f;
        }
        if (g_unk0094d3a0 != 0) {
          ((void (*)(World004afd60 *))FUN_004e2520)(((World004afd60 *)WORLD));
        }
        FUN_0061e4a0();
        vbcnt = nuapi_forced_frame_time;
        previous_vbcnt = (i32)g_unk009cac40;
        g_unk009cac40 = vbcnt;
        g_unk009cac48 = vbcnt - previous_vbcnt - 1 < 0
                            ? 0
                            : (i32)(vbcnt - previous_vbcnt - 1);
        if (g_unk00b05984 > g_unk009cabf8) {
          g_unk009cabf8 = g_unk00b05984;
        }
        g_unk009cabfc = g_unk00b05984;
        FRAMETIME = NuFrameEnd();
        if (FRAMETIME > g_unk00a9601c && CUTSTOPGAME == 0) {
          FRAMETIME = g_unk00a9601c;
        }
        if (g_unk009cac48 > 2) {
          g_unk009cac48 = 2;
        }
        if (frame_flag != 0) {
          frame_flag = 0;
        }
        if (screendump != 0) {
          if (screendump == 1) {
            Paused = g_unk00ab0888;
          }
          screendump--;
        }
      }

      if (((World004afd60 *)WORLD)->current_level->f88 != 0) {
        ((World004afd60 *)WORLD)->current_level->f88(((World004afd60 *)WORLD));
      }
      LightList_DestroyAll(
          (LightList005f2830 *)((World004afd60 *)WORLD)->f53a0);
      NuVideoRollingFrameRateReset();
      ClearPause();
      NuPause(0);
      ViewCamSetActive(0, 0);
      if (NewMode == 0 && g_unk00ad31bc == 0) {
        FinishLoop(2);
      }
      g_unk0095f834 = 1;
      NuSound3StopRumble();
      Unk_00528a10();
      if (((World004afd60 *)WORLD)->page_grass != -1) {
        edgraStopPage((u8)((World004afd60 *)WORLD)->page_grass);
      }
      FUN_005f7b50((Unk005f7b30View *)WORLD);
      FUN_00642510((UnkWorldPage2 *)WORLD);
      CutScenes_Stop(((World004afd60 *)WORLD)->cutscene_sys);
      if (g_unk00a28b4c == 0) {
        NuSound3FlushLoops();
        NuSound3Update();
      }
      CreditsObjRelease((CreditsObj_s *)WORLD);
      if (netclient == 0) {
        FUN_00637cf0();
      }
      ReleaseAllTakeOvers();
      if (NewMode == 0 || g_unk00ad31bc != 0) {
        break;
      }
      reset_load = 0;
      g_unk00aca8c8 = 0;
    }

    reset_load = 1;
    if (g_unk009cae34 != 0 && GAMEDEMO != 2) {
      FUN_004abac0(((World004afd60 *)WORLD)->area_index, 1);
    }
    LastLData = (LEVELDATA_s *)(((World004afd60 *)WORLD)->current_level);
    if (g_unk009686d4 != -1) {
      g_unk00aca34c = -1;
    } else {
      g_unk00aca34c = g_unk009629c4;
      (*(AreaData004aee90 **)&LastAData) =
          &((AreaData004aee90 *)ADataList)[g_unk009629c4];
    }
    if (((LevelData004afd60 *)LastLData) ==
        ((LevelData004afd60 *)CREDITS_LDATA)) {
      legoSetMusicVolume(
          Game_OptionsSave != 0
              ? SetMusicVolumeFromOptions0059f3c0(Game_OptionsSave)
              : 1.0f);
    }
    g_unk009629c4 = ((LevelData004afd60 *)NewLData)->area_index;
    g_unk00aca8c4 = ((LevelData004afd60 *)NewLData)->index;
    if (g_unk009629c4 == g_unk00aca34c && g_unk009629c4 != -1) {
      ++LevelChangesInArea;
    } else {
      LevelChangesInArea = 0;
      Door_Reset();
    }
    g_unk00aca8c8 = ((LevelData004afd60 *)NewLData)->index !=
                    ((LevelData004afd60 *)LastLData)->index;
    if (g_unk009629c4 != g_unk00aca34c || g_unk009cae34 != 0) {
      if (g_unk00a28b4c == 0) {
        music_man.StopAll(0);
        MusicClearAll();
        FUN_0055acd0();
      }
      if ((g_unk00aca34c == -1 ||
           !((AreaData004aee90 *)ADataList)[g_unk00aca34c].hub) &&
          Arcade != 0) {
        if (g_unk009629c4 != -1 &&
            ((AreaData004aee90 *)ADataList)[g_unk009629c4].hub) {
          hub_from_arcade = g_unk00aca34c;
        }
        Arcade = 0;
      }
    }
    if ((LevelData004afd60 *)NewLData == ((LevelData004afd60 *)STATUS_LDATA) ||
        (((LevelData004afd60 *)NewLData)->flags & 0x400) != 0) {
      FUN_0064d2c0(((World004afd60 *)WORLD));
      if ((LevelData004afd60 *)NewLData !=
              ((LevelData004afd60 *)STATUS_LDATA) &&
          (*(StatusPacket004b01d0 *)&g_unk00ad18a8).status_flags != 0) {
        ((void (*)(StatusPacket004b01d0 *))Unk_006506b0)(
            (StatusPacket004b01d0 *)&g_unk00ad18a8);
      }
    }
    if (netclient != 0) {
      UsePlayerList = 2;
      for (i = 0; i < 8; ++i) {
        ((PlayerProgress004b01d0 *)PlayerProgress)[i].active = g_unk00ad12ac[i];
      }
    } else if (g_unk009629c4 != -1 && g_unk009629c4 == g_unk00aca34c) {
      if (g_unk009cae34 != 0) {
        FUN_0041e150(8);
        UsePlayerList = 2;
      } else {
        FUN_0041e150(8);
        UsePlayerList = 1;
      }
    } else {
      if (g_unk00ab3988 > 0 || g_unk00ab0954 != 0) {
        UsePlayerList = 2;
      }
      FUN_0041e150(8);
      Door_UseCutCam = 0;
    }
    g_unk00ab0954 = 0;
    if (g_unk009629c4 != -1) {
      if (((AreaData004aee90 *)ADataList)[g_unk009629c4].bonus) {
        FreePlay = NextArea_FreePlay = 1;
      }
    } else {
      NextArea_FreePlay = 0;
      FreePlay = 0;
    }
    if (g_unk009629c4 > -1 &&
        ((AreaData004aee90 *)ADataList)[g_unk009629c4].hub) {
      NextArea_FreePlay = 0;
      FreePlay = 0;
    } else if (g_unk009cae34 != 0 &&
               (g_unk009629c4 == -1 || g_unk009629c4 != g_unk00aca34c)) {
      if (g_unk009629c4 != -1 &&
          ((AreaData004aee90 *)ADataList)[g_unk009629c4].hub) {
        NextArea_FreePlay = 0;
      }
      FreePlay = NextArea_FreePlay;
      if (FreePlay != 0) {
        if (Player[0] != 0) {
          ((Object004aee90 **)Player)[0]->id = -1;
        }
        if (Player[1] != 0) {
          ((Object004aee90 **)Player)[1]->id = -1;
        }
        g_unk009ca1dc = 1;
      }
    }
    if ((*(StatusPacket004b01d0 *)&g_unk00ad18a8).status_flags != 0 &&
        ((((LevelData004afd60 *)STATUS_LDATA) != 0 &&
          ((LevelData004afd60 *)LastLData) ==
              ((LevelData004afd60 *)STATUS_LDATA)) ||
         (((LevelData004afd60 *)LastLData)->flags & 0x400) != 0 ||
         (((LevelData004afd60 *)CREDITS_LDATA) != 0 &&
          ((LevelData004afd60 *)LastLData) ==
              ((LevelData004afd60 *)CREDITS_LDATA)))) {
      for (i = 0; i < 8; ++i) {
        if (i < 2) {
          PlayerList[i] =
              (*(StatusPacket004b01d0 *)&g_unk00ad18a8).player_models[i];
          ((PlayerProgress004b01d0 *)PlayerProgress)[i].active =
              (*(StatusPacket004b01d0 *)&g_unk00ad18a8).player_active[i];
        } else {
          PlayerList[i] = -1;
          ((PlayerProgress004b01d0 *)PlayerProgress)[i].active = 0;
        }
        ((PlayerProgress004b01d0 *)PlayerProgress)[i].weapon_out = 0;
        ((PlayerProgress004b01d0 *)PlayerProgress)[i].coins = 0;
      }
      UsePlayerList =
          g_unk009629c4 != -1 &&
                  ((AreaData004aee90 *)ADataList)[g_unk009629c4].hub &&
                  ((LevelData004afd60 *)LastLData) !=
                      ((LevelData004afd60 *)TITLES_LDATA)
              ? 1
              : 2;
    }
    if (g_unk009629c4 != -1 &&
        ((AreaData004aee90 *)ADataList)[g_unk009629c4].hub &&
        g_unk00aca34c != g_unk009629c4) {
      if (((LevelData004afd60 *)CREDITS_LDATA) != 0 &&
          ((LevelData004afd60 *)LastLData) ==
              ((LevelData004afd60 *)CREDITS_LDATA) &&
          (*(StatusPacket004b01d0 *)&g_unk00ad18a8).status_flags != 0) {
        RememberPlayerIDs(
            1, (*(StatusPacket004b01d0 *)&g_unk00ad18a8).player_models[0],
            (*(StatusPacket004b01d0 *)&g_unk00ad18a8).player_models[1]);
      }
      Hub_MakeModelList(
          (AREADATA_s *)&((AreaData004aee90 *)ADataList)[g_unk009629c4]);
    }
    NuSound3StopRumble();
    FreeGameObjectLights();
    FUN_004a9b20();
    if (g_unk009cabf0 != 0) {
      NuMemDumpFn(0);
    }
    MenuReset();
    WorldInfo_ClearAllIfScreenFaded();
    if (Game_Exit(g_unk00aca34c) != 0) {
      break;
    }
  }
  return 0;
}
