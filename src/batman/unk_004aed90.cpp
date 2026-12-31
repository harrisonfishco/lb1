// batman/unk_004aed90.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/area_unk.h"
#include "../gameapi/cheats_unk.h"
#include "../gameapi/cutscene/cutinfo_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/fadesys_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/gameobject_unk.h"
#include "../gameapi/gamepads_unk.h"
#include "../gameapi/gizaimessage_unk.h"
#include "../gameapi/lightningmanager_unk.h"
#include "../gameapi/menu_unk.h"
#include "../gameapi/mission_unk.h"
#include "../gameapi/playerprogress_unk.h"
#include "../gameapi/rail_unk.h"
#include "../gameapi/statuspacket_unk.h"
#include "../gameapi/streamstate_unk.h"
#include "../gameapi/supercounter_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "adaptivedifficulty_unk.h"
#include "gamesave_unk.h"
#include "leveldata_unk.h"
#include "tempoptions_unk.h"
#include "unk_00431950.h"
#include "worldinfo_unk.h"

struct BlurParams004afd60 {
  f32 f0;
  f32 f4;
  f32 f8;
  f32 fc;
  f32 f10;
  f32 f14;
  i32 f18;
};

char *g_unk0093fef4 = "null.ico";
char g_unk0093fef8[12] = "LEGO Batman";
char *g_unk0093ff38 = "mem_card";
i32 g_unk0093ff40 = 1;
i32 g_unk0093ff44 = 1;
BlurParams004afd60 g_unk009c9bc0 = {0};
char g_unk009c9bdc[16] = {0};
FadeSystem *g_unk009c9bec = 0;
u8 g_unk009c9bf0 = 0;
i32 editor_active = 0;
i32 g_unk009c9bf8 = 0;
i32 g_unk009c9bfc = 0;
i32 g_unk009c9c00 = 0;
i32 g_unk009c9c04 = 0;
i32 g_unk009c9c08 = 0;
i32 g_unk009c9c0c = 0;
i32 g_unk009c9c10 = 0;
i32 g_unk009c9c14 = 0;
i32 g_unk009c9c1c = 0;
i32 g_unk009c9c24 = 0;
i32 g_unk009c9c28 = 0;
i32 g_unk009c9c30 = 0;
i32 g_unk009c9c38 = 0;
i64 g_unk009c9c40 = 0;
i32 g_unk009c9c48 = 0;
i32 g_unk009c9c58 = 0;
i32 g_unk009c9c60 = 0;
u8 g_unk009c9c8c[2] = {0};

static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

extern const i32 g_unk0085ad44 = 0;
extern i32 g_unk029dbac4;
extern i32 g_unk029ed87c;
struct DLVertexGroupCursor;
extern DLVertexGroupCursor *NuDisplayListStreamCursor;
extern char g_unk00b04ffc[];

static __forceinline void NuRndrSwapStreamBuffers004b01d0(void) {
  (*(char **)&NuDisplayListStreamCursor) = g_unk00b04ffc;
  g_unk029ed87c = g_unk029dbac4;
}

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
struct NuCam004aee90 {
  numtx_s mtx;
};
struct Cut004aee90 {
  u8 pad0[0x50];
  u32 b0 : 17; // 0x50
  u32 giz_flow : 1;
  u32 b18 : 14;
};

struct FadeInfo004b01d0 {
  u8 pad0[0xc];
  i32 busy; // 0xc
};
struct NuMusic {
  void SetFader(f32 target, f32 fade_seconds);
  i32 ResumeTrack(u32 class_mask);
  i32 StopAll(i32 mode);
};

struct GIZAIMESSAGESYS_s;
struct LANGUAGEDATA_s;
struct AREADATA_s;
struct Unk5a0940Flag;
struct UnkWorldPage2;
struct LightList005f2800;
struct MISSIONSYS_s;
struct OPTIONSSAVE_s;
struct cutsys_s;
struct Unk005a4690Obj;
struct Unk0060ef70Obj;
struct WORLDINFO_s;
struct MiniKitWorld;
struct nuhspecial_s;
struct RIPPLE_SET;
struct SHADOWMTL_s;
struct Unk714e20Params;
struct nuvec_s;
struct menu_s;
struct GAMECAMERA_s;
struct NUCAMERA;
struct Ai446990Sys;
struct Unk5a0880Obj;
struct MusicOptions005a0ad0;
struct NuWVec;
struct RtlUpdView;
struct Unk6390d0Sys;
struct Unk5f3600Set;
struct Unk5e30d0World;
struct BDSYS_s;
struct SpecialSfxWorld;
struct RUMBLE_PACKET_RESOURCE;
typedef struct level_sfx_pulse_prefix_s LEVEL_SFX_PULSE;
struct Unk0060eee0Obj;
struct LEVEL_DISPLAY_unk;
extern f32 g_unk00acc9a0[2];
extern i32 g_unk0095f8a0;
extern i32 memcard_autosaveenabled;
extern i32 memcard_autosavedisabled;
extern i32 NewMode;
struct LEVELDATA_s;
extern LEVELDATA_s *NewLData;
extern i32 (*g_unk00a96bb4)(void *);
extern i32 MiniCutCam;
extern i32 g_unk00aca788;
extern i32 g_unk0099d384;
extern GAMEMENU_s GameMenu[10];
struct MENUFNINFO;
extern MENUFNINFO MenuInfo[0x64];
struct GameObject_s;
extern GameObject_s *Player[8];
extern i32 g_unk00a27b4c;
struct nucamera_s;
extern nucamera_s *pNuCam;
extern i32 g_unk009cba68;
struct CUTINFO_s;
extern CUTINFO_s *g_unk00aca71c;
extern WORLDINFO_s *WORLD;
extern f32 g_unk00a96bac[2];
extern i32 g_unk00ad00b8;
extern i32 g_unk00ac96b4;
extern CHEAT_s g_unk00935f10[71];
extern f32 g_unk009c2500;
extern i32 g_unk00ac63a8;
extern f32 brickimpactwait;
extern f32 g_unk009c7f30;
extern f32 g_unk009ca094;
extern f32 chattersfxwait;
extern f32 g_unk009c4b30;
extern f32 g_unk009c4b34;
extern AREADATA_s *ADataList;
extern i32 SuperStory;
extern i32 g_unk00aca6c0;
int Ret6_004f6850();
extern i32 (*g_unk009431a4)(void);
extern i32 (*g_unk009431a0)(void);

void UpdateFrameCounters(void);
void PortalDoors_Update(WORLDINFO_s *world);
void FUN_006eab50(i32 v);
void GameAISysStartFrame(Ai446990Sys *system);
void FUN_0048e060(void);
void DoInput(WORLDINFO_s *world);
i32 MenuAutosaveBusyCheck(void);
menu_s *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused);
void PauseGame(i32 pad_index);
void Unk_00535a60(i32 dolby_surround, i32 a);
void NuSound3Update();
void UpdateLevelSfx(WORLDINFO_s *world, i32 paused);
void Unk_00535b70(void *pad0, void *pad1);
void Unk_00535b60(f32 frame_time);
void SoundUpdate(f32 frame_time);
void ProcessMusicChanges(Unk5a0880Obj *level, MusicOptions005a0ad0 *options);
void SetUnk009a6284(f32 v);
void SetUnk009a5dd8(u16 v);
void SetUnk029f2f84(i32 v);
void NuCameraSet(i32 a);
void FUN_004b3560(GAMEPAD_s *pad, i32 check_buttons);
void UpdateCoinPacket(COINPACKET_s *packet, i32 active, i32 player_index);
void FUN_00583680(i32 a);
void rtlFrameUpdate(f32 frame_time);
void SetTexAnimSignals(void);
void CutScenes_Start(WORLDINFO_s *world);
void CutScenes_Update(WORLDINFO_s *world, i32 arg);
f32 FUN_00431b90(ADAPTIVEDIFFICULTY *c);
void SockSlotsFixup(WORLDINFO_s *owner);
extern "C" void TerrainPlatformOldUpdate(void);
void ProcessGizFlow(struct GIZFLOW *system, f32 delta_time);
void FUN_00448540(struct ai_control_system_s *system);
void NuGScnUpdate(void *scene, f32 delta);
struct GAMEANIMSYS_s;
void GameAnimSys_Update(GAMEANIMSYS_s *system);
void edanimUpdateObjects(f32 elapsed);
void NuWindUpdateArray(NuWVec **positions);
void NuFadeObjUpdateArray(nuvec_s **positions);
void FUN_0058e6d0(RtlUpdView *view, f32 v);
void FUN_00639180(Unk6390d0Sys *sys);
void FUN_006374c0(i32 a, i32 b);
void Unk_005f3600(Unk5f3600Set *set);
void FUN_005e33f0(WORLDINFO_s *w);
void Grabber_Update(struct WORLDINFO_s *world);
void FUN_006595c0(struct TRAFFICANIMSYS_s *system);
void FUN_00658960(BDSYS_s *sys);
void GizmoSysEarlyUpdate(struct GIZMOSYS_s *gizmo_sys, void *world,
                         f32 delta_time);
void PartsRunCallback_005845a0(f32 frame_time);
extern "C" void TerrainPlatformNewUpdate(void);
void UpdateSpecialSfx(WORLDINFO_s *world);
void Teleports_ClearE8(WORLDINFO_s *world);
void FUN_005f03f0(void);
void FUN_0043acd0(void);
void UpdateGameObjects(WORLDINFO_s *world);
void UpdateRumble(RUMBLE_PACKET_RESOURCE *packet);
void ResetShoveSystem(void);
i32 Cheat_IsOn(CHEAT_s *cheat);
void FloorTarget_Update(void);
void FUN_006428c0(i32 flag, f32 s);
void FUN_0066cf90(WORLDINFO_s *world);
void Pulses_Update(LEVEL_SFX_PULSE *system);
void FUN_005d5fe0(WORLDINFO_s *world);
void FUN_00410fe0(WORLDINFO_s *pl);
void UpdateCables();
void FUN_0060eee0(Unk0060eee0Obj *obj);
void Bolts_Update(struct BTWorld_s *world);
void UpdateParts(f32 time);
void UpdateExplosions(void);
void FUN_00638190(i32 effect0, i32 effect1, i32 count);
void UpdateRepeatSfx(void);
void GizmoSysLateUpdate(struct GIZMOSYS_s *gizmo_sys, void *world,
                        f32 delta_time);
void FUN_0065ed10(WORLDINFO_s *obj);
void FUN_00430ff0(struct List00430f60 *l, f32 dt);
void UpdateRadios();
void FUN_005d5340(f32 elapsed);
void Cheats_Update(void);
void FUN_004396c0(void);
void UpdateRippleSet(RIPPLE_SET *set);
void FUN_006425b0(WORLDINFO_s *o, i32 i);
void SetUnk009a6280(int v);
void MoveGameCamera(GAMECAMERA_s *camera);
void GameObjectToCameraDistances();
void SetCameraMatrices(void);
void FUN_005d7ec0(f32 dt);
void BackDrop_Update(f32 dt);
void FUN_005c9900(WORLDINFO_s *w);
void FUN_005a5260(void);
void NuTexUnk006e6f70(float f);
void NuTexUnk006e6b70();
void FUN_005a10e0(WORLDINFO_s *world, f32 *game_time);
void FUN_004dbe70(void);
void GameDisplaySettings(LEVEL_DISPLAY_unk *display, i32 *colours);
void NeedScreenGrab(i32 needed);

extern i32 CUTSTOPGAME;
extern i32 g_unk00aca798;
extern i32 back_rgba[2];
extern i32 Paused;
extern i32 g_unk00aaf944;
extern i32 g_unk00aaf888;
extern i32 screendump;
extern i32 Grass_Available;
class SfxThingManager;
extern SfxThingManager *g_sfxThingManager;
extern SHADOWMTL_s *CharShadowMtl;
struct LEVELDATA_s;
extern LEVELDATA_s *TITLES_LDATA;
extern LEVELDATA_s *CREDITS_LDATA;
extern LEVELDATA_s *STATUS_LDATA;
extern f32 FRAMETIME;
extern f32 MainRenderTime;
extern i32 CUTCAM;
extern RIPPLE_SET *g_unk009c4b24;
extern i32 g_unk00964850;
extern nuvec_s plr_lastpos;

void GameFog_Update(WORLDINFO_s *world);
void FUN_00409140(void);
void HideAllSpecials(WORLDINFO_s *obj);
void SetLevelLights(void *set, f32 scale);
extern "C" void SetSpotLightMode(void);
void FUN_00738da0();
i32 DrawGameObjectsProcess(void);
void SetShadowLight(void);
i32 NuRndrBeginScene(i32);
void SetUnk029f1d6c(Unk714e20Params *p);
void SpeedBlur_Update(void);
void NuRndrClear(i32 clear_flags, i32 background_colour, f32 alpha);
void NuRndrGradClear(i32 clear_flags, i32 top_colour, i32 bottom_colour,
                     f32 alpha);
void EnableShadowMapRendering(i32 v);
void DrawParts(i32 keep_offscreen);
void ResetShadowMapRendering(void);
void DrawGameObjects();
void Grabber_Draw(WORLDINFO_s *world);
void FUN_005aabb0(WORLDINFO_s *world);
void FUN_0062d130(void);
void FUN_004d6360(void);
void FUN_0062d410(void);
u8 IsScreenGrabNeeded(void);
void FUN_005a4760(nuhspecial_s *sp);
void FUN_005c82b0(WORLDINFO_s *w);
void FUN_0060ef70(Unk0060ef70Obj *obj);
void DrawFaders(WORLDINFO_s *world);
void DrawStreaks(void);
void Bolts_Draw(WORLDINFO_s *world);
void Unk_005f6e70(void);
void FUN_005ffe50();
void FUN_00417720(void);
void FUN_005d6850();
void FUN_0040f070(void);
void FUN_00659740(TRAFFICANIMSYS_s *sys);
void Unk00658d90(BDSYS_s *sys);
void GizmoSysDraw(GIZMOSYS_s *gizmo_sys, void *world, f32 delta_time);
void FUN_00431190(struct List00430f60 *l);
void SpecialMiniKits_Draw(WORLDINFO_s *world);
void FUN_006655e0(void);
void CutScene_DrawGizmos(WORLDINFO_s *world);
void FUN_005a46e0(WORLDINFO_s *obj);
void NuWindDraw(void);
void NuFadeObjDraw(void);
void FUN_0061b7c0(WORLDINFO_s *w);
void FUN_0071de40(i32 material);
void FUN_00722880(i32 paused);
void BackDrop_Draw(f32 alpha, i32 flag);
void Unk_006ed450(void);
void Unk_SetGlobal_00560b30(i32 v);
void DrawRippleSet(RIPPLE_SET *set);
void Unk004374c0(WORLDINFO_s *world);
void FUN_0063f0c0(void);
void TextNoOp(void);
void FUN_00439fd0(void *view);
void Unk_0058cbd0(void);
void NuRndrEndScene(void);
void FUN_0063fa70(i32 paused);
void NuRndrFx(i32 paused, nuvec_s *position);
void UpdateDebrisRenderStackPriority(void);
void SortDebrisRenderStack(void);
void DebrisDraw(i32 unused, i32 pass);
void FUN_00737dc0(i32 v);
void FUN_0057f3c0(void);
void Unk004198d0(void);

static __forceinline void Unk_004aede0(void) {
  g_unk009c9bc0.f0 = 0.025f;
  g_unk009c9bc0.f18 = 0;
  g_unk009c9bc0.fc = 10.0f;
  g_unk009c9bc0.f4 = 1.0f;
  g_unk009c9bc0.f10 = 4.0f;
  g_unk009c9bc0.f14 = 2.0f;
  g_unk009c9bc0.f8 = 1.25f;
}

// from saga-pc batman.cpp
static void DrawSortedDebris(i32 paused) {
  UpdateDebrisRenderStackPriority();
  SortDebrisRenderStack();
  DebrisDraw(paused ^ editor_active, 1);
  DebrisDraw(paused ^ editor_active, 0);
}

static __declspec(noinline) void NuMainUpdateFrame(WORLDINFO_s *world,
                                                   i32 *frame_flag) {
  GameObject_s *object;
  LEVELDATA_s *level;
  i32 i;
  void (*callback)(WORLDINFO_s *);
  void *wind_objects[8];
  void *pads[2];
  ProcessData004aee90 packet;

  UpdateFrameCounters();
  PortalDoors_Update(world);
  FUN_006eab50(g_unk0093ff44);
  if (Paused == 0) {
    GameAISysStartFrame((Ai446990Sys *)world->aisys);
  }
  g_unk00acc9a0[1] = 0.0f;
  g_unk00acc9a0[0] = 0.0f;
  g_unk0095f8a0 = -1;
  FUN_0048e060();
  DoInput(world);
  if (memcard_autosaveenabled != 0 && memcard_autosavedisabled != 0 &&
      (world == 0 || world->area == 0 || !(world->area->flags & 2)) &&
      NewMode == 0 && NewLData == 0 && FadeSys.fade == 0.0f &&
      editor_active == 0 && (g_unk00a96bb4 == 0 || g_unk00a96bb4(world) == 0)) {
    if (CUTSTOPGAME == 0 && MiniCutCam == 0 && g_unk00aca788 == 0) {
      if (GameMenu[g_unk0099d384].menu != -1) {
        if (MenuAutosaveBusyCheck() == 0 &&
            MenuInfo[GameMenu[g_unk0099d384].menu].id != 1 &&
            MenuInfo[GameMenu[g_unk0099d384].menu].id != 4) {
          NewMenuBatte(0x3f3, 0, -1);
        } else {
          memcard_autosavedisabled = 0;
          memcard_autosaveenabled = 0;
        }
      } else if (world != 0 && world->current_level->flags & 0x400) {
        if (g_unk00ad08a8.stage->type == 0xb) {
          NewMenuBatte(0x3f3, 0, -1);
        }
      } else if (Paused == 0) {
        for (i = 0; i < 2; ++i) {
          object = ((GameObject_s **)Player)[i];
          if (object != 0 && object->player_active) {
            PauseGame(object->p112c - GamePad);
            break;
          }
        }
      }
    }
  }
  pads[0] = GamePad->bound_pad;
  pads[1] = GamePad[1].bound_pad;
  packet.frame_time = FRAMETIME;
  packet.paused = Paused;
  packet.pads = pads;
  packet.controller_count = 2;
  ((GameThings004afd60 *)g_sfxThingManager)->ProcessThings(&packet);
  if (g_unk00a27b4c == 0) {
    if (Paused != 0 && GameMenu[g_unk0099d384].menu == 4) {
      Unk_00535a60((*(Options004aee90 *)&TempOptions.a).dolby_surround, 0);
    } else {
      Unk_00535a60((*(Options004aee90 *)&Game_->options.field_0).dolby_surround,
                   0);
    }
    NuSound3Update();
    UpdateLevelSfx(world, Paused);
    Unk_00535b70(*(u8 *)&Game_->options.field_0 != 0 && Player[0] != 0 &&
                         ((GameObject_s **)Player)[0]->player_active
                     ? ((GameObject_s **)Player)[0]->p112c->bound_pad
                     : 0,
                 *(u8 *)((char *)Game_ + 0x5) != 0 && Player[1] != 0 &&
                         ((GameObject_s **)Player)[1]->player_active
                     ? ((GameObject_s **)Player)[1]->p112c->bound_pad
                     : 0);
    Unk_00535b60(FRAMETIME);
    SoundUpdate(FRAMETIME);
    ProcessMusicChanges((Unk5a0880Obj *)world->current_level,
                        (MusicOptions005a0ad0 *)&Game_->options.field_0);
  }
  for (i = 0; i < 8; ++i) {
    if (Player[i] != 0) {
      wind_objects[i] = &((GameObject_s **)Player)[i]->lower_position;
    } else {
      wind_objects[i] = 0;
    }
  }
  if (Paused != 0 && screendump == 0 && !IsScreenGrabNeeded()) {
    SetUnk009a6284(0.0f);
    SetUnk009a5dd8(2);
    SetUnk029f2f84(1);
    ((NuCam004aee90 *)pNuCam)->mtx = GameCam->render_mtx;
    NuCameraSet((i32)((NUCAMERA *)pNuCam));
    FUN_004b3560(GamePad, 1);
    for (i = 0; i < 2; ++i) {
      object = ((GameObject_s **)Player)[i];
      if (object != 0) {
        UpdateCoinPacket(object->coin_packet, object->player_active,
                         object->b24c);
      }
    }
    FUN_00583680(1);
  } else {
    SetUnk029f2f84(0);
    rtlFrameUpdate(FRAMETIME);
    g_unk009cba68 = 0;
    SetTexAnimSignals();
    SetUnk009a5dd8(0xffff);
    CutScenes_Start(world);
    CutScenes_Update(world, Paused != 0 && !IsScreenGrabNeeded());
    FUN_00431b90(&adaptivedifficulty);
    SockSlotsFixup(world);
    if (world->current_level->flags & 8) {
      TerrainPlatformOldUpdate();
    }
    if (world->giz_flow != 0 && ((Cut004aee90 *)g_unk00aca71c == 0 ||
                                 ((Cut004aee90 *)g_unk00aca71c)->giz_flow)) {
      ProcessGizFlow(world->giz_flow, FRAMETIME);
    }
    if (world->ai_path_cnx_control_sys != 0) {
      FUN_00448540(world->ai_path_cnx_control_sys);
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
    FUN_0058e6d0((RtlUpdView *)world->rtl_set, FRAMETIME);
    FUN_00639180((Unk6390d0Sys *)world->char_platform_sys);
    FUN_006374c0(-1, -1);
    Unk_005f3600((Unk5f3600Set *)WORLD->f53a0);
    FUN_005e33f0(world);
    Grabber_Update(world);
    FUN_006595c0(world->trafficanim_sys);
    FUN_00658960(world->bd_sys);
    GizmoSysEarlyUpdate(world->gizmo_sys, world, FRAMETIME);
    PartsRunCallback_005845a0(FRAMETIME);
    callback = (void (*)(WORLDINFO_s *))world->current_level->fns[3];
    if (callback != 0) {
      callback(world);
    }
    if (world->current_level->flags & 8) {
      TerrainPlatformNewUpdate();
    }
    UpdateSpecialSfx(world);
    Teleports_ClearE8(world);
    FUN_005f03f0();
    if (g_unk00a96bac[0] > 0.0f) {
      g_unk00a96bac[0] -= FRAMETIME;
    }
    if (g_unk00a96bac[1] > 0.0f) {
      g_unk00a96bac[1] -= FRAMETIME;
    }
    g_unk00ad00b8 = 0;
    g_unk00ac96b4 = 0;
    if (CUTSTOPGAME == 0) {
      FUN_0043acd0();
      UpdateGameObjects(world);
    } else {
      for (i = 0; i < 8; ++i) {
        object = ((GameObject_s **)Player)[i];
        if (object != 0 && object->player_active &&
            object->p112c->bound_pad != 0) {
          UpdateRumble(&object->p112c->rumble);
        }
      }
    }
    ResetShoveSystem();
    if (CUTSTOPGAME == 0) {
      if (Cheat_IsOn(&g_unk00935f10[CHEAT_ADAPTIVEDIFFICULTY]) == 0) {
        adaptivedifficulty.accumulator = 0.0f;
      }
      FloorTarget_Update();
      FUN_006428c0(g_unk00ac63a8, g_unk009c2500);
      FUN_0066cf90(world);
      Pulses_Update((LEVEL_SFX_PULSE *)world->pulses_sys);
      FUN_005d5fe0(world);
      FUN_00410fe0(world);
      UpdateCables();
      FUN_0060eee0((Unk0060eee0Obj *)world);
      Bolts_Update((struct BTWorld_s *)world);
      UpdateParts(FRAMETIME);
      if (brickimpactwait > 0.0f) {
        brickimpactwait -= FRAMETIME;
      }
      if (g_unk009c7f30 > 0.0f) {
        g_unk009c7f30 -= FRAMETIME;
      }
      if (g_unk009ca094 > 0.0f) {
        g_unk009ca094 -= FRAMETIME;
      }
      if (chattersfxwait > 0.0f) {
        chattersfxwait -= FRAMETIME;
      }
      if (g_unk009c4b30 > 0.0f) {
        g_unk009c4b30 -= FRAMETIME;
      }
      if (g_unk009c4b34 > 0.0f) {
        g_unk009c4b34 -= FRAMETIME;
      }
      UpdateExplosions();
      FUN_00638190(world->debris_sys->entries[20].effect,
                   world->debris_sys->entries[21].effect, 180);
      UpdateRepeatSfx();
      GizmoSysLateUpdate(world->gizmo_sys, world, FRAMETIME);
      RailSys_Update(world->rail_sys, FRAMETIME);
      FUN_0065ed10(world);
      FUN_00430ff0(world->f5300, FRAMETIME);
      UpdateRadios();
      FUN_005d5340(FRAMETIME);
      Cheats_Update();
    }
    if (world->lightning != 0) {
      world->lightning->Update();
    }
    FUN_004b3560(GamePad, 1);
    FUN_00583680(0);
    if (CUTSTOPGAME == 0) {
      FUN_004396c0();
    }
    UpdateRippleSet(g_unk009c4b24);
    FUN_006425b0(world, 0x3e);
    SetUnk009a6284(1.0f);
    SetUnk009a6280(0xffff);
    MoveGameCamera(GameCam);
    GameObjectToCameraDistances();
    SetCameraMatrices();
    if (CUTSTOPGAME == 0) {
      FUN_005d7ec0(FRAMETIME);
    }
    if ((world->area != 0 && world->area->flags & 0x40) ||
        world->current_level == TITLES_LDATA ||
        world->current_level == STATUS_LDATA ||
        world->current_level->flags & 0x400 ||
        world->current_level == CREDITS_LDATA) {
      BackDrop_Update(FRAMETIME);
    }
  }
  callback = (void (*)(WORLDINFO_s *))world->current_level->fns[5];
  if (callback != 0) {
    callback(world);
  }
  FUN_005c9900(world);
  FUN_005a5260();
  if (Paused != 0 && editor_active == 0) {
    NuTexUnk006e6f70(0.0f);
  } else {
    NuTexUnk006e6f70(FRAMETIME / (1.0f / 60.0f));
  }
  NuTexUnk006e6b70();
  FUN_005a10e0(world, &Game_->game_time);
  FUN_004dbe70();
  *frame_flag = 0;
  GameDisplaySettings((LEVEL_DISPLAY_unk *)&world->current_level->farclip_hack,
                      back_rgba);
  if ((NewMode == 0 && NewLData == 0) || FadeSys.fade != 0.0f) {
    return;
  }
  level = world->current_level;
  if (level != 0 && level->flags & 0x400 &&
      (NewLData->flags & 0x1000000) == 0 && NewLData->area_index != -1 &&
      !(ADataList[NewLData->area_index].flags & 2)) {
    FadeSys.fade = 1.0f;
    NeedScreenGrab(0);
    return;
  }
  if (FadeSys.current == -1 ||
      (NewLData != 0 && WORLD->current_level != NewLData)) {
    FADETYPE fade_type;

    if ((WORLD->current_level != 0 && NewLData != 0 &&
         WORLD->current_level != NewLData &&
         (NewLData == TITLES_LDATA || WORLD->current_level == TITLES_LDATA ||
          NewLData == CREDITS_LDATA ||
          (SuperStory != 0 && WORLD->current_level->flags & 0x400 &&
           ADataList[NewLData->area_index].flags & 2)) &&
         g_unk00aca6c0 == 0) ||
        (NewLData != 0 && NewLData->area_index != WORLD->area_index &&
         (SuperStory == 0 || WORLD->area->flags & 2) && g_unk00aca6c0 == 0)) {
      fade_type.type = g_unk009431a4();
      FadeSys.SetFade(fade_type, 0);
    } else {
      fade_type.type = g_unk009431a0();
      FadeSys.SetFade(fade_type, 0);
    }
  }
  FadeSys.SetStage(2);
}

static __declspec(noinline) void NuMainRenderWorld(WORLDINFO_s *world) {
  GameFog_Update(world);
  FUN_00409140();
  HideAllSpecials(world);
  SetLevelLights(world->rtl_set, 1.0f);
  SetSpotLightMode();
  FUN_00738da0();
  if (CUTSTOPGAME == 0) {
    DrawGameObjectsProcess();
  }
  SetShadowLight();
  NuRndrBeginScene(1);
  SetUnk029f1d6c((Unk714e20Params *)&g_unk009c9bc0);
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
  Grabber_Draw(world);
  FUN_005aabb0(world);
  SetLevelLights(world->rtl_set, 1.0f);
  if (editor_active == 0 && (Paused == 0 || g_unk00aaf944 != 0) &&
      CUTSTOPGAME == 0) {
    FUN_0062d130();
    FUN_004d6360();
  }
  if (CUTSTOPGAME == 0) {
    FUN_0062d410();
  }
  i32 paused = screendump != 0 ? g_unk00aaf888 : Paused;
  if (IsScreenGrabNeeded()) {
    paused = 0;
  }
  if ((CUTSTOPGAME == 0 || g_unk00aca798 != 0) && world->lev_objs[1].active) {
    FUN_005a4760(&world->lev_objs[1].special);
  }
  if (CUTSTOPGAME == 0) {
    FUN_005c82b0(world);
    FUN_0060ef70((Unk0060ef70Obj *)world);
    DrawFaders(world);
    DrawStreaks();
    Bolts_Draw(world);
    Unk_005f6e70();
    FUN_005ffe50();
    FUN_00417720();
    FUN_005d6850();
    FUN_0040f070();
    FUN_00659740(world->trafficanim_sys);
    Unk00658d90(world->bd_sys);
    GizmoSysDraw(world->gizmo_sys, world, FRAMETIME);
    FUN_00431190(world->f5300);
    SpecialMiniKits_Draw(world);
    FUN_006655e0();
  } else {
    CutScene_DrawGizmos(world);
  }
  if (world->lightning != 0) {
    world->lightning->Render();
  }
  FUN_005a46e0(world);
  if (Grass_Available != 0) {
    NuWindDraw();
    NuFadeObjDraw();
  }
  ((GameThings004afd60 *)g_sfxThingManager)->RenderThings(0);
  FUN_0061b7c0(world);
  FUN_0071de40((i32)CharShadowMtl);
  FUN_00722880(paused);
  if (world->current_level == TITLES_LDATA ||
      (world->current_level->flags & 0x400) != 0 ||
      world->current_level == CREDITS_LDATA ||
      (world->current_level == STATUS_LDATA &&
       (g_unk00ad08a8.flag_bits & 0x400) != 0)) {
    BackDrop_Draw(1.0f, 0);
  }
  if (MainRenderTime != 1.0f) {
    BackDrop_Draw(1.0f - MainRenderTime, 0);
  }
  Unk_006ed450();
  Unk_SetGlobal_00560b30(CUTCAM);
  DrawRippleSet(g_unk009c4b24);
  Unk004374c0(world);
  FUN_0063f0c0();
  TextNoOp();
  if (g_unk00964850 != 0) {
    FUN_00439fd0((void *)paused);
  }
  Unk_0058cbd0();
  NuRndrEndScene();
  FUN_0063fa70(Paused);
  NuRndrFx(paused, &plr_lastpos);
  NuRndrBeginScene(1);
  UpdateDebrisRenderStackPriority();
  SortDebrisRenderStack();
  DebrisDraw(editor_active ^ paused, 1);
  DebrisDraw(editor_active ^ paused, 0);
  FUN_00737dc0(0);
  FUN_0057f3c0();
  if (screendump == 0) {
    Unk004198d0();
  }
}

extern MENUFNINFO g_unk00940090[];
extern i32 LANGUAGECOUNT;
extern LANGUAGEDATA_s g_unk00943cd0[];
extern i32 GAMEDEMO;
extern i32 g_unk00ab2988;
extern i16 g_unk009cc838;
extern Trailer004b01d0 g_unk00935e80[6];
extern VARIPTR characterbuffer_base;
extern variptr_u characterbuffer_ptr;
extern variptr_u characterbuffer_end;
extern f32 g_unk00a94fe4;
extern i32 g_unk00ac98c4;
struct LEVELDATA_s;
extern LEVELDATA_s *LDataList;
extern i32 g_unk009619c4;
extern i32 g_unk00ac934c;
extern struct AREADATA_s *LastAData;
extern i32 NextArea_FreePlay;
extern i32 FreePlay;
extern i32 g_unk009c91dc;
extern i32 g_unk00935e34;
extern LEVELDATA_s *LastLData;
extern i32 highallocaddr;
extern GIZAIMESSAGESYS_s *gizaimessagesys;
extern i32 g_unk00ac9570;
extern GIZAIMESSAGE_s *g_unk00ad1110;
struct GameObject_s;
extern GameObject_s *player2;
extern i32 g_unk009c4a04;
typedef struct MISSIONSYS_s MISSIONSYS;
extern MISSIONSYS *MissionSys;
extern i32 ChallengeMode;
extern i32 g_unk009676d4;
extern volatile i32 g_unk0095f8a8;
extern i32 g_unk009c51c4;
extern i32 party_cant_be_under_cover;
extern i32 g_unk00acfbc8;
extern NuMusic music_man;
extern i32 g_unk009c9e34;
extern i32 g_unk009c4a58;
extern i32 g_unk00ab29e4;
extern i32 BonusWinner;
extern i32 reset_load;
extern f32 MainRenderTargetTime;
extern i32 g_unk00962954;
extern volatile i32 nuapi_forced_frame_time;
extern i32 g_unk0095f89c;
extern i32 g_unk00ac9fd0;
extern i32 g_unk00ab29e0;
extern i32 g_unk00962c54;
extern i32 g_unk00ac9438;
extern f32 g_unk009c48d0;
extern i32 g_unk0094c3a0;
extern i32 g_unk00a96d34;
extern i32 g_unk0095e84c;
extern i32 g_unk00b04984;
extern f32 g_unk00a9501c;
extern i32 g_unk00ad21bc;
extern i32 g_unk0095e834;
extern i32 netclient;
extern i32 g_unk00ac98c8;
extern OPTIONSSAVE_s *Game_OptionsSave;
extern i32 LevelChangesInArea;
extern i32 Arcade;
extern i32 hub_from_arcade;
extern u8 g_unk00ad02ac[8];
extern i16 PlayerList[8];
extern i32 UsePlayerList;
extern i32 g_unk00aaf954;
extern i32 Door_UseCutCam;

extern "C" void *memset(void *dst, int value, unsigned int size);
#pragma intrinsic(memset)

void NuCommandLine(int *__restrict argc, char ***__restrict argv);
void WorldInfo_InitOnce(void);
extern "C" void InitOnce(i32 argc, char **argv);
void DrawSaveSlots(menu_s *menu, f32 y);
void MenuInitialise(MENUFNINFO *menu_info, i32 menu_id_count,
                    i32 language_count,
                    void (*draw_save_slots_fn)(menu_s *, f32),
                    i32 is_fade_enabled, i32 is_shadow_enabled);
void MenuReset(void);
i32 FUN_00719fc0(i32 v);
i32 FUN_00719fd0(i32 v);
void FUN_00447d00();
void APITransparentInit(void);
void NuSoundSetScaledValue(f32 v);
void FUN_0063f310(void);
void GamePads_Init(void);
void bgProcInit(void);
void FinishLoop(i32 frames);
void Text_InitLanguageList(LANGUAGEDATA_s *language_list);
void Text_SetLanguage(i32 language, i32 unused);
void StartPerm(void);
void FUN_004f84b0(void);
void EndPerm(void);
i32 FUN_006749d0(const char *name, void *buffer, void **end, f32 frameTime,
                 i32 (*callback)(void), f32 volume, i32 flag);
void Unk004091f0(void);
void Areas_OpenAll(i32 flag);
void Hub_MakeModelList(AREADATA_s *area);
void ReCalculateCompletionPoints();
void NuFrameBegin(void);
f32 NuFrameEnd(void);
void SetUnk00ad1590(u8 v);
void SetUnk00ad1594(u16 v);
void ResetAndInitGameAISys(void);
void InitObstacleCallbacks(void);
extern "C" void NuMemDumpFn(int min_size);
void ResetGizAIMessageSys(struct gizaimessagesys_s *sys);
void Unk_ClearListF28(char *obj);
GIZAIMESSAGE_s *CheckGizAIMessage(GIZAIMESSAGESYS_s *sys, char const *name,
                                  GIZAIMESSAGE_s *message);
void SuperCounter_CreateAIMessages(i32 area, i32 level, SUPERCOUNTER *counter,
                                   u16 *save, i32 n);
void Mission_Clear(MISSIONSYS_s *ms);
i32 FUN_0059f080(i32 force);
void CharacterBitsClear();
void FUN_004ac000(void);
void FUN_00426ec0(void);
void FUN_005c9840(i32 unused);
void ClearLevData(void);
void WorldInfo_Activate(void);
void FUN_00437280();
void DebrisGlassInit(void);
void CableInitScale(void);
void InitSnakes(WORLDINFO_s *world);
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
void FUN_004785a0(WORLDINFO_s *obj);
int NuSound3SetReverb(int v);
void FUN_004abda0(void);
void FUN_005a0940(Unk5a0880Obj *o, i32 same, Unk5a0940Flag *f, i32 flag);
void legoSetMusicVolume(float v);
void ResetFrameCounters(void);
void FUN_00642490(WORLDINFO_s *w);
void edgraStartPage(i8 page);
void edgraStopPage(i8 page);
void FUN_005f7b00(WORLDINFO_s *a);
void FUN_005f7b20(WORLDINFO_s *a);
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
void FUN_005a5000(i32 widescreen);
void Unk_005a0e00(void);
extern "C" void NoRender(void);
void FUN_005a5310(i32 widescreen);
void FUN_005a57b0(void);
extern "C" void HandleStillRender(void);
void FUN_004e2520(void);
void FUN_0061e470();
void LightList_DestroyAll(LightList005f2800 *list);
void ViewCamSetActive(void *cam, i32 flag);
void NuSound3StopRumble(void);
void Unk_005289f0(void);
void FUN_006424e0(WORLDINFO_s *w);
void CutScenes_Stop(cutsys_s *system);
void NuSound3FlushLoops(void);
struct CreditsObj_s;
void CreditsObjRelease(WORLDINFO_s *obj);
void FUN_00637cc0(void);
void ReleaseAllTakeOvers(void);
void FUN_004abac0(i32 area, i32 flag);
f32 SetMusicVolumeFromOptions0059f3a0(OPTIONSSAVE_s *options);
void Door_Reset();
void MusicClearAll(void);
void FUN_0055acb0(void);
void FUN_0064d290(WORLDINFO_s *world);
void Unk_00650680(void);
i32 FUN_0041e150(i32 count);
void RememberPlayerIDs(i32 a, i32 b, i32 c);
void FreeGameObjectLights();
void FUN_004a9b20();
void WorldInfo_ClearAllIfScreenFaded(void);
i32 Game_Exit(i32 last_area);

#define SETMESSAGEOUTPUTS004B01D0(message)                                     \
  {                                                                            \
    (message)->flags |= 1;                                                     \
    (message)->output_values[0] = 1;                                           \
    (message)->output_values[1] = 0;                                           \
    (message)->output_count = 2;                                               \
  }

i32 Batte_main(i32 argc, char **argv) {
  if (0) {
    // Something in this object calls these and the call is optimised out: the
    // original has a copy of each. Which function it is isn't known.
    DrawSortedDebris(0);
  }
  WORLDINFO_s *saved_world;
  WORLDINFO_s *active;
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
  MenuInitialise(g_unk00940090, 0x1c, LANGUAGECOUNT, DrawSaveSlots, 1, 0);
  MenuReset();
  FUN_00719fc0(1);
  FUN_00719fd0(1);
  FUN_00447d00();
  APITransparentInit();
  NuSoundSetScaledValue(0.5f);
  FUN_0063f310();
  GamePads_Init();
  bgProcInit();
  FinishLoop(2);
  Text_InitLanguageList(g_unk00943cd0);
  ((void (*)(i32, i32))Text_SetLanguage)(-1, 0);
  StartPerm();
  FUN_004f84b0();
  EndPerm();

  if (GAMEDEMO != 0) {
    saved_world = WORLD;
    WORLD = 0;
    g_unk00ab2988 = 0;
    ((i32 (*)(const char *, void *, void **, f32, i32 (*)(void), f32,
              i32))FUN_006749d0)(g_unk00935e80->name, &characterbuffer_ptr.addr,
                                 &characterbuffer_end.void_ptr, g_unk00a94fe4,
                                 0, (f32)(Game_->options.master_volume / 10.0),
                                 Game_->options.widescreen);
    FinishLoop(2);
    Unk004091f0();
    WORLD = saved_world;
  }
  if (g_unk009c9c00 != 0) {
    Areas_OpenAll(0);
  }
  if (g_unk00ac98c4 == -1) {
    g_unk00ac98c4 = 0;
  }
  if (TITLES_LDATA != 0 && g_unk00ac98c4 == TITLES_LDATA->index) {
    NextArea_FreePlay = 0;
    FreePlay = 0;
    g_unk009c91dc = 0;
  }

  g_unk009619c4 = LDataList[g_unk00ac98c4].area_index;
  g_unk00ac934c = -1;
  LastAData = 0;
  if (g_unk009619c4 != -1 && ADataList[g_unk009619c4].flags & 4) {
    NextArea_FreePlay = 1;
    FreePlay = 1;
  } else if (GAMEDEMO > 1 || (GAMEDEMO != 0 && FreePlay != 0)) {
    GAMEDEMO = 2;
    FreePlay = 1;
  }
  g_unk009c91dc = 0;
  g_unk009c9c00 = 0;
  g_unk009c9c10 = 0;
  g_unk009c9c04 = 0;
  g_unk009c9c08 = 0;
  g_unk009c9c14 = 0;
  g_unk009c9c0c = 0;
  if (g_unk009619c4 != -1 && ADataList[g_unk009619c4].flags & 0x40) {
    Hub_MakeModelList(&ADataList[g_unk009619c4]);
  } else if (FreePlay != 0) {
    NextArea_FreePlay = 0;
    FreePlay = 0;
  }
  ReCalculateCompletionPoints();
  NuFrameBegin();
  NuFrameEnd();
  if (g_unk00935e34 != 0) {
    SetUnk00ad1590(2);
    SetUnk00ad1594(0x32);
  }

  for (;;) {
    if (g_unk00ac934c != -1 && LastLData != 0 &&
        (LastLData->flags & 0x400) != 0 &&
        (g_unk009619c4 == -1 || (!(ADataList[g_unk009619c4].flags & 2) &&
                                 !(ADataList[g_unk009619c4].flags & 0x40)))) {
      FinishLoop(2);
    }
    ResetAndInitGameAISys();
    InitObstacleCallbacks();
    highallocaddr = 0;
    current_episode =
        g_unk009619c4 != -1 ? ADataList[g_unk009619c4].episode_index : -1;
    previous_episode =
        g_unk00ac934c != -1 ? ADataList[g_unk00ac934c].episode_index : -1;
    if (g_unk009619c4 == -1 || current_episode == -1 ||
        (previous_episode != -1 && current_episode != previous_episode)) {
      SuperStory = 0;
    }
    if (g_unk009c9bf0 != 0) {
      NuMemDumpFn(0);
    }
    if (g_unk009619c4 != -1 && g_unk009619c4 != g_unk00ac934c) {
      if (gizaimessagesys != 0) {
        ResetGizAIMessageSys((struct gizaimessagesys_s *)gizaimessagesys);
      }
    } else if (g_unk00ac9570 != 0 && gizaimessagesys != 0) {
      Unk_ClearListF28((char *)gizaimessagesys);
    }

    message = CheckGizAIMessage(gizaimessagesys, "FreePlay", 0);
    if (message != 0) {
      message->value = (f32)FreePlay;
      SETMESSAGEOUTPUTS004B01D0(message);
    }
    g_unk00ad1110 = CheckGizAIMessage(gizaimessagesys, "Player2Active", 0);
    if (g_unk00ad1110 != 0) {
      g_unk00ad1110->value = player2 != 0 ? 1.0f : 0.0f;
      g_unk00ad1110->flags |= 1;
      g_unk00ad1110->output_values[0] = 1;
      g_unk00ad1110->output_values[1] = 0;
      g_unk00ad1110->output_count = 2;
    }
    if (g_unk009c4a04 != 0) {
      message = CheckGizAIMessage(gizaimessagesys, "MissionMode", 0);
      if (message != 0) {
        if (MissionSys != 0 && MissionSys->state != 0) {
          message->value = 1.0f;
        }
        SETMESSAGEOUTPUTS004B01D0(message);
      }
      message = CheckGizAIMessage(gizaimessagesys, "ChallengeMode", 0);
      if (message != 0) {
        if (ChallengeMode != 0) {
          message->value = 1.0f;
        }
        SETMESSAGEOUTPUTS004B01D0(message);
      }
    }
    SuperCounter_CreateAIMessages(g_unk009619c4, g_unk00ac98c4, g_unk00aaf96c,
                                  Game_->super_counters, 1);
    if (g_unk009619c4 == -1 || ADataList[g_unk009619c4].episode_index == -1 ||
        !(ADataList[g_unk009619c4].flags & 0x10) ||
        ADataList[g_unk009619c4].flags & 4) {
      ChallengeMode = 0;
      Mission_Clear(0);
    }
    if (FUN_0059f080(0) != 0) {
      CharacterBitsClear();
    }
    memset(Player, 0, sizeof(Player));
    if (g_unk009676d4 != -1 &&
        characterbuffer_ptr.addr == characterbuffer_base.addr) {
      ((i32 (*)(const char *, void *, void **, f32, i32 (*)(void), f32,
                i32))FUN_006749d0)(
          g_unk00935e80[g_unk009676d4].name, &characterbuffer_ptr.addr,
          &characterbuffer_end.void_ptr, g_unk00a94fe4, 0,
          (f32)Game_->options.master_volume / 10.0, Game_->options.widescreen);
    }
    g_unk009676d4 = -1;
    FUN_004ac000();
    FUN_00426ec0();
    if (g_unk0095f8a8 == -1 || g_unk0095f8a8 != g_unk00ac98c4) {
      g_unk00ab29d0.target = g_unk00ac98c4;
      g_unk00ab29d0.abort = 0;
      ((void (*)(i32))FUN_005c9840)(0);
    }
    g_unk0095f8a8 = -1;
    ClearLevData();
    g_unk009c51c4 = 0;
    party_cant_be_under_cover = g_unk00935e34 != 0;
    WorldInfo_Activate();
    FUN_00437280();
    DebrisGlassInit();
    ((void (*)(WORLDINFO_s *))CableInitScale)(WORLD);
    InitSnakes(WORLD);
    active = WorldInfo_CurrentlyActive();
    if (active != 0 && active->area != 0 && active->current_level != 0 &&
        (active->current_level->flags & 0x400) != 0) {
      FUN_004785a0(active);
    }
    g_unk00acfbc8 = 1;
    music_man.SetFader(1.0f, 0.0f);
    g_unk009c9e34 = 0;
    NuSound3SetReverb(0);
    if ((g_unk009619c4 != -1 && g_unk009619c4 != g_unk00ac934c) ||
        g_unk00ac9570 != 0) {
      FUN_004abda0();
    }
    FUN_005a0940((Unk5a0880Obj *)WORLD->current_level, 0,
                 (Unk5a0940Flag *)&Game_->options.field_0, 0);
    if (WORLD->current_level == TITLES_LDATA &&
        Game_->options.music_enabled == 0) {
      legoSetMusicVolume(0.0f);
    }
    g_unk00ac9570 = 0;
    g_unk009c4a58 = 1;
    g_unk00ab29e4 = 0;
    BonusWinner = -1;
    ResetFrameCounters();

    for (;;) {
      if (NewMode == 0) {
        reset_load = 1;
      }
      FUN_00642490(WORLD);
      if (WORLD->page_grass != -1) {
        edgraStartPage((u8)WORLD->page_grass);
      }
      FUN_005f7b00(WORLD);
      if (g_unk00a27b4c == 0) {
        NuSound3Update();
      }
      ClearPause();
      NuPause(0);
      if (g_unk00a27b4c == 0) {
        NuSound3Update();
      }
      if (FadeSys.current == -1) {
        fade_type.type = g_unk009431a0();
        FadeSys.SetFade(fade_type, 0);
      }
      FadeSys.SetStage(1);
      MainRenderTargetTime = 1.0f;
      MainRenderTime = 1.0f;
      CheckResetBits();
      music_man.SetFader(1.0f, 0.0f);
      FUN_005a0940((Unk5a0880Obj *)WORLD->current_level, 1,
                   (Unk5a0940Flag *)&Game_->options.field_0, 0);
      if (WORLD->current_level == TITLES_LDATA &&
          Game_->options.music_enabled == 0) {
        legoSetMusicVolume(0.0f);
      }
      if (g_unk00962954 != 0) {
        RestoreGameCut();
        music_man.ResumeTrack(0x10);
        NuSound3Update();
        g_unk00962954 = 0;
      }
      frame_flag = 0;
      NuRndrSwapStreamBuffers004b01d0();
      (void)nuapi_forced_frame_time;
      (void)nuapi_forced_frame_time;
      (void)nuapi_forced_frame_time;
      FRAMETIME = g_unk00a94fe4;
      g_unk009c9c40 = 0;
      g_unk009c9c48 = 0;
      if (reset_load != 0) {
        g_unk0095f89c = -1;
        g_unk00ab29d0.current = -1;
        g_unk00ac9fd0 = 0;
        g_unk00ab29e0 = 0;
      }
      reset_load = 1;
      NuVideoRollingFrameRateReset();

      while (((NewMode == 0 && NewLData == 0) || FadeSys.fade < 1.0f ||
              ((FadeInfo004b01d0 *)g_unk009c9bec)->busy != 0 ||
              (g_unk00ab29d0.current != -1 &&
               (reset_load != 0 || g_unk00ab29d0.abort != 0) && NewMode == 0) ||
              (g_unk00962c54 != -1 && NewMode == 0)) &&
             (CutScenes_BGLoadManager(), NuProcessSystemEvents() != 0)) {
        NuIsRenderingPossible();
        NuVideoGetSwapMode();
        NuTimeBarSlotReset(0, 0xf);
        NuTimeBarSlotBegin(0, 0xf, (i32) "frmtmr");
        SetDebrisF32(FRAMETIME);
        InitPanel(GetMenuID() == 4 ? TempOptions.widescreen
                                   : Game_->options.widescreen);
        saved_frametime = FRAMETIME;
        g_unk00aaf944 = 0;
        if ((g_unk00ab29d0.current == -1 || g_unk00ac9fd0 == 0) &&
            screendump == 0) {
          if (ChallengeMode == 1 && g_unk00ac9438 >= 10 &&
              (WORLD->current_level->flags & 0x1000000) == 0 &&
              MiniCutCam == 0 && CutScene_PlayingOrRequested(0) == 0 &&
              FadeSys.fade == 0.0f) {
            EndChallenge(2, 1);
          }
          NuMainUpdateFrame(WORLD, &frame_flag);
        }
        if (g_unk00ab29d0.current != -1 && screendump == 0) {
          g_unk00ab29d0.timer += FRAMETIME;
        }
        if (g_unk00962c54 != -1 && screendump == 0) {
          g_unk009c48d0 += FRAMETIME;
        }
        FRAMETIME = saved_frametime;
        FUN_005a5000(GetMenuID() == 4 ? TempOptions.widescreen
                                      : Game_->options.widescreen);
        Unk_005a0e00();
        NuFrameBegin();
        if (g_unk0094c3a0 != 0) {
          if (g_unk00a96d34 == 0 || FadeSys.current == 1) {
            if (MainRenderTime > 0.0f) {
              NuMainRenderWorld(WORLD);
            } else {
              NoRender();
            }
          }
        }
        if (g_unk009c9c30 == 0) {
          FUN_005a5310(Game_->options.widescreen);
        }
        if (MainRenderTime != 1.0f) {
          g_unk0095e84c = 0;
        }
        FUN_005a57b0();
        HandleStillRender();
        if (g_unk009c9c58 != 0) {
          g_unk009c9c58 = 0;
          MainRenderTargetTime = 1.0f;
          MainRenderTime = 1.0f;
        }
        if (g_unk0094c3a0 != 0) {
          ((void (*)(WORLDINFO_s *))FUN_004e2520)(WORLD);
        }
        FUN_0061e470();
        vbcnt = nuapi_forced_frame_time;
        previous_vbcnt = (i32)g_unk009c9c40;
        g_unk009c9c40 = vbcnt;
        g_unk009c9c48 = vbcnt - previous_vbcnt - 1 < 0
                            ? 0
                            : (i32)(vbcnt - previous_vbcnt - 1);
        if (g_unk00b04984 > g_unk009c9bf8) {
          g_unk009c9bf8 = g_unk00b04984;
        }
        g_unk009c9bfc = g_unk00b04984;
        FRAMETIME = NuFrameEnd();
        if (FRAMETIME > g_unk00a9501c && CUTSTOPGAME == 0) {
          FRAMETIME = g_unk00a9501c;
        }
        if (g_unk009c9c48 > 2) {
          g_unk009c9c48 = 2;
        }
        if (frame_flag != 0) {
          frame_flag = 0;
        }
        if (screendump != 0) {
          if (screendump == 1) {
            Paused = g_unk00aaf888;
          }
          screendump--;
        }
      }

      void (*level_fn)(WORLDINFO_s *) =
          (void (*)(WORLDINFO_s *))WORLD->current_level->fns[8];
      if (level_fn != 0) {
        level_fn(WORLD);
      }
      LightList_DestroyAll((LightList005f2800 *)WORLD->f53a0);
      NuVideoRollingFrameRateReset();
      ClearPause();
      NuPause(0);
      ViewCamSetActive(0, 0);
      if (NewMode == 0 && g_unk00ad21bc == 0) {
        FinishLoop(2);
      }
      g_unk0095e834 = 1;
      NuSound3StopRumble();
      Unk_005289f0();
      if (WORLD->page_grass != -1) {
        edgraStopPage((u8)WORLD->page_grass);
      }
      FUN_005f7b20(WORLD);
      FUN_006424e0(WORLD);
      CutScenes_Stop(WORLD->cutscene_sys);
      if (g_unk00a27b4c == 0) {
        NuSound3FlushLoops();
        NuSound3Update();
      }
      CreditsObjRelease(WORLD);
      if (netclient == 0) {
        FUN_00637cc0();
      }
      ReleaseAllTakeOvers();
      if (NewMode == 0 || g_unk00ad21bc != 0) {
        break;
      }
      reset_load = 0;
      g_unk00ac98c8 = 0;
    }

    reset_load = 1;
    if (g_unk009c9e34 != 0 && GAMEDEMO != 2) {
      FUN_004abac0(WORLD->area_index, 1);
    }
    LastLData = WORLD->current_level;
    if (g_unk009676d4 != -1) {
      g_unk00ac934c = -1;
    } else {
      g_unk00ac934c = g_unk009619c4;
      LastAData = &ADataList[g_unk009619c4];
    }
    if (LastLData == CREDITS_LDATA) {
      legoSetMusicVolume(
          Game_OptionsSave != 0
              ? SetMusicVolumeFromOptions0059f3a0(Game_OptionsSave)
              : 1.0f);
    }
    g_unk009619c4 = NewLData->area_index;
    g_unk00ac98c4 = NewLData->index;
    if (g_unk009619c4 == g_unk00ac934c && g_unk009619c4 != -1) {
      ++LevelChangesInArea;
    } else {
      LevelChangesInArea = 0;
      Door_Reset();
    }
    g_unk00ac98c8 = NewLData->index != LastLData->index;
    if (g_unk009619c4 != g_unk00ac934c || g_unk009c9e34 != 0) {
      if (g_unk00a27b4c == 0) {
        music_man.StopAll(0);
        MusicClearAll();
        FUN_0055acb0();
      }
      if ((g_unk00ac934c == -1 || !(ADataList[g_unk00ac934c].flags & 0x40)) &&
          Arcade != 0) {
        if (g_unk009619c4 != -1 && ADataList[g_unk009619c4].flags & 0x40) {
          hub_from_arcade = g_unk00ac934c;
        }
        Arcade = 0;
      }
    }
    if (NewLData == STATUS_LDATA || (NewLData->flags & 0x400) != 0) {
      FUN_0064d290(WORLD);
      if (NewLData != STATUS_LDATA && g_unk00ad08a8.status_flags != 0) {
        ((void (*)(STATUSPACKET_s *))Unk_00650680)(&g_unk00ad08a8);
      }
    }
    if (netclient != 0) {
      UsePlayerList = 2;
      for (i = 0; i < 8; ++i) {
        PlayerProgress[i].active = g_unk00ad02ac[i];
      }
    } else if (g_unk009619c4 != -1 && g_unk009619c4 == g_unk00ac934c) {
      if (g_unk009c9e34 != 0) {
        FUN_0041e150(8);
        UsePlayerList = 2;
      } else {
        FUN_0041e150(8);
        UsePlayerList = 1;
      }
    } else {
      if (g_unk00ab2988 > 0 || g_unk00aaf954 != 0) {
        UsePlayerList = 2;
      }
      FUN_0041e150(8);
      Door_UseCutCam = 0;
    }
    g_unk00aaf954 = 0;
    if (g_unk009619c4 != -1) {
      if (ADataList[g_unk009619c4].flags & 4) {
        FreePlay = NextArea_FreePlay = 1;
      }
    } else {
      NextArea_FreePlay = 0;
      FreePlay = 0;
    }
    if (g_unk009619c4 > -1 && ADataList[g_unk009619c4].flags & 0x40) {
      NextArea_FreePlay = 0;
      FreePlay = 0;
    } else if (g_unk009c9e34 != 0 &&
               (g_unk009619c4 == -1 || g_unk009619c4 != g_unk00ac934c)) {
      if (g_unk009619c4 != -1 && ADataList[g_unk009619c4].flags & 0x40) {
        NextArea_FreePlay = 0;
      }
      FreePlay = NextArea_FreePlay;
      if (FreePlay != 0) {
        if (Player[0] != 0) {
          ((GameObject_s **)Player)[0]->character_id = -1;
        }
        if (Player[1] != 0) {
          ((GameObject_s **)Player)[1]->character_id = -1;
        }
        g_unk009c91dc = 1;
      }
    }
    if (g_unk00ad08a8.status_flags != 0 &&
        ((STATUS_LDATA != 0 && LastLData == STATUS_LDATA) ||
         (LastLData->flags & 0x400) != 0 ||
         (CREDITS_LDATA != 0 && LastLData == CREDITS_LDATA))) {
      for (i = 0; i < 8; ++i) {
        if (i < 2) {
          PlayerList[i] = g_unk00ad08a8.player_models[i];
          PlayerProgress[i].active = g_unk00ad08a8.player_active[i];
        } else {
          PlayerList[i] = -1;
          PlayerProgress[i].active = 0;
        }
        PlayerProgress[i].weapon_out = 0;
        PlayerProgress[i].coins = 0;
      }
      UsePlayerList = g_unk009619c4 != -1 &&
                              ADataList[g_unk009619c4].flags & 0x40 &&
                              LastLData != TITLES_LDATA
                          ? 1
                          : 2;
    }
    if (g_unk009619c4 != -1 && ADataList[g_unk009619c4].flags & 0x40 &&
        g_unk00ac934c != g_unk009619c4) {
      if (CREDITS_LDATA != 0 && LastLData == CREDITS_LDATA &&
          g_unk00ad08a8.status_flags != 0) {
        RememberPlayerIDs(1, g_unk00ad08a8.player_models[0],
                          g_unk00ad08a8.player_models[1]);
      }
      Hub_MakeModelList(&ADataList[g_unk009619c4]);
    }
    NuSound3StopRumble();
    FreeGameObjectLights();
    FUN_004a9b20();
    if (g_unk009c9bf0 != 0) {
      NuMemDumpFn(0);
    }
    MenuReset();
    WorldInfo_ClearAllIfScreenFaded();
    if (Game_Exit(g_unk00ac934c) != 0) {
      break;
    }
  }
  return 0;
}
