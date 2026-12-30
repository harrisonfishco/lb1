// batman/unk_005bd720.cpp: TU of unknown name; saga keeps this code in
// legoapi/menus/screens/gamestructure.cpp (Mac: PauseGame .. Game_Configure).

#include "../gameapi/area_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/supercounter_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/nucore/nuapi_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "batman_types.h"
#include "interactivedisplaymanager_unk.h"
#include "optionssave_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

struct Rec6;

i32 SuperStoryEpisode = -1;
i32 pause_i_pad = -1;
i32 g_unk0096030c = 1;
i32 g_unk00960310 = 1;
i32 BonusWinner = -1;
i32 ChallengeMode = 0;
f32 builduptime = 0.0f;
i32 g_unk00ab0854 = 0;
i32 SuperStoryScore = 0;
TIMER ChallengeTimer = {0};
i32 g_unk00ab086c = 0;
i32 g_unk00ab0870 = 0;
f32 BuildUpScale = 0.0f;
i32 g_unk00ab0878[1] = {0};
i32 g_unk00ab087c = 0;
u32 g_unkab0880 = 0;
i32 NextArea_FreePlay = 0;
i32 g_unk00ab0888 = 0;
i32 BonusWinFlag = 0;
i32 FreePlay = 0;
i32 SuperStory = 0;
u32 ResetBits = 0;
void (*g_unk00ab08a0)(GameObject_s *object) = 0;
i32 (*g_unk00ab08a4)(char *) = 0;
i32 (*g_unk00ab08a8)(char *) = 0;
STATUSCOLLECT_s *Game_CompletionSave = 0;
u8 *g_unk00ab08b0 = 0;
i32 CompletionPointInfo[7] = {0}; // the points behind COMPLETIONPOINTS, by kind
i32 g_unk00ab08d0 = 0;
i32 g_unk00ab08d4 = 0; // points per super story
i32 g_unk00ab08d8 = 0; // points per super bonus
i32 g_unk00ab08dc = 0; // points per time trial
i32 g_unk00ab08e0 = 0; // points per story
i32 g_unk00ab08e4 = 0; // points per challenge
i32 g_unk00ab08e8 = 0; // points per minikit
i32 g_unk00ab08ec = 0; // points per true hero
i32 g_unk00ab08f0 = 0;
i32 g_unk00ab08f4 = 0; // points per mission
i32 g_unk00ab08f8 = 0;
i32 g_unk00ab08fc = 0;
i32 g_unk00ab0900 = 0; // points per gold brick
i32 COMPLETIONPOINTS = 0;
i32 g_unk00ab0908 = 0; // gold bricks in the shop
i32 g_unk00ab090c = 0; // both true hero bricks count
i32 g_unk00ab0910 = 0; // gold brick for story
i32 g_unk00ab0914 = 0; // gold brick for minikit
i32 g_unk00ab0918 = 0; // gold brick for true hero
i32 EpisodeGoldBrickForSuperBonus = 0;
i32 EpisodeGoldBrickForSuperStory = 0;
i32 g_unk00ab0924 = 0; // gold brick for challenge
i32 g_unk00ab0928 = 0; // gold brick for time trial
i32 g_unk00ab092c = 0; // gold brick for mission
i32 GOLDBRICKPOINTS = 0;
i32 g_unk00ab0934 = 0;
i32 g_unk00ab0938 = 0;
i32 Paused = 0;
i32 NetPaused = 0;
i32 g_unk00ab0944 = 0;
void *PauseGame_ExtraCodeFn = 0;
void (*ResumeGame_ExtraCodeFn)(void) = 0;
i32 GAMEDEMO = 0;
i32 g_unk00ab0954 = 0;
void *Game_100PercentFn = 0;
void *Game_AllGoldBricksFn = 0;
i32 g_unk00ab0968 = 0;
SUPERCOUNTER *g_unk00ab096c = 0;
char VersionName[64] = {0};
Rec6 *g_unk00ab09b0 = 0;
i32 g_unk00ab09b4 = 0;

// Header statics: this TU's copies (Game_Configure inlines NuFabs).
static f32 NuFabs(f32 f);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

void Cheats_TurnOff(i32 cheat);

void NuPause(i32 a);
void NuSound3StopRumble(void);
struct menu_s;
extern menu_s *NewMenuBatte(i32 a, i32 b, i32 c);
void ResetTimer(TIMER *timer, f32 reset_time);
struct nuvec_s;
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void PcInput_SetCtrlStringPlayer(i8 pad_index);

extern i32 memcard_autosaveenabled;
extern i32 memcard_autosavedisabled;
extern i32 g_unk0096308c;
extern TIMER PauseTimer;
extern f32 DoubleScoreTime;
struct TIMER_s;
extern TIMER_s JoinInTimer;
extern GameObject_s *Player[8];
extern f32 TOGGLEHOLDTIME;

// from saga legoapi/menus/screens/gamestructure.cpp
void PauseGame(i32 pad_index) {
  if (InteractiveDisplayManager::GetTransitioningDisplay() != NULL)
    return;
  Paused = 1;
  NuPause(1);
  music_man.SetFader(0.0f, 0.5f);
  music_man.PauseTrack(0x10);
  NuSound3StopRumble();
  if (memcard_autosaveenabled != 0 && memcard_autosavedisabled != 0)
    NewMenuBatte(0x3f3, 0, -1);
  else
    NewMenuBatte(g_unk0096308c, 0, -1);
  ResetTimer(&PauseTimer, 0.0f);
  GameAudio_PlaySfx(0x49, NULL, 0, 0);
  DoubleScoreTime = 0.0f;
  ResetTimer(&JoinInTimer, 0.0f);
  pause_i_pad = pad_index;
  PcInput_SetCtrlStringPlayer(pad_index);
  for (i32 i = 0; i < 8; i++) {
    if (Player[i] != NULL) {
      Player[i]->f120c = 0.0f;
      Player[i]->f1234 = TOGGLEHOLDTIME;
      Player[i]->f1400 = 0.0f;
    }
  }
  if ((*(void (*(*))(void))&PauseGame_ExtraCodeFn) != NULL)
    (*(void (*(*))(void))&PauseGame_ExtraCodeFn)();
  g_unk00ab0944 = 1;
}

void NeedScreenGrab(i32 needed);

extern i32 CutInstEndCount;
extern i32 g_unk00963090;

// from saga legoapi/menus/screens/gamestructure.cpp
void NetworkSyncPause() {
  if (Paused == 0)
    NeedScreenGrab(1);
  Paused = 1;
  CutInstEndCount = 0;
  NuPause(1);
  NewMenuBatte(g_unk00963090, 0, -1);
  ResetTimer(&PauseTimer, 0.0f);
  music_man.SetFader(0.0f, 0.5f);
  music_man.PauseTrack(0x10);
  NuSound3StopRumble();
  DoubleScoreTime = 0.0f;
  ResetTimer(&JoinInTimer, 0.0f);
  for (i32 i = 0; i < 8; i++) {
    if (Player[i] != NULL) {
      Player[i]->f120c = 0.0f;
      Player[i]->f1234 = TOGGLEHOLDTIME;
      Player[i]->f1400 = 0.0f;
    }
  }
  if ((*(void (*(*))(void))&PauseGame_ExtraCodeFn) != NULL)
    (*(void (*(*))(void))&PauseGame_ExtraCodeFn)();
}

extern GAMEMENU_s GameMenu[10];
extern i32 g_unk0099e384;

void MenuRememberCursor(menu_s *menu);
void MenuReset(void);
void Unk_ClearHintFloat_005d50e0(void);
void FUN_00647eb0(void);

// from saga legoapi/menus/screens/gamestructure.cpp
void ResumeGame(i32 play_sound) {
  Paused = 0;
  NetPaused = 0;
  NuPause(0);
  MenuRememberCursor((menu_s *)&GameMenu[g_unk0099e384]);
  MenuReset();
  music_man.SetFader(1.0f, 0.5f);
  music_man.ResumeTrack(0x10);
  if (play_sound != 0)
    GameAudio_PlaySfx(0x4a, NULL, 0, 0);
  if (ResumeGame_ExtraCodeFn != NULL)
    ResumeGame_ExtraCodeFn();
  Unk_ClearHintFloat_005d50e0();
  FUN_00647eb0();
}

void ClearPause() {
  Paused = 0;
  NetPaused = 0;
}

extern i32 NewMode;
extern i32 reset_load;

void NewGameMode() {
  NewMode = 1;
  reset_load = 1;
}

extern OPTIONSSAVE_s *Game_OptionsSave;

f32 SetSfxVolumeFromOptions0059f430(OPTIONSSAVE_s *options);
f32 SetMusicVolumeFromOptions0059f3c0(OPTIONSSAVE_s *options);
void NuVideoSetBrightness(float value);

void RestoreOptions() {
  SetSfxVolumeFromOptions0059f430(Game_OptionsSave);
  SetMusicVolumeFromOptions0059f3c0(Game_OptionsSave);
  if (Game_OptionsSave != NULL)
    NuVideoSetBrightness((f32)Game_OptionsSave->brightness / 10.0f);
}
extern TIMER SuperStoryTimer;

void InitSuperStory(i32 episode) {
  SuperStory = 1;
  SuperStoryEpisode = episode;
  ResetTimer(&SuperStoryTimer, 0.0f);
  SuperStoryScore = 0;
  NextArea_FreePlay = 0;
  FreePlay = 0;
  Cheats_TurnOff(0);
}

typedef struct MISSIONSYS_s MISSIONSYS;
typedef struct MISSIONDATA_s MISSIONDATA;
MISSIONDATA *Mission_Active(MISSIONSYS *ms);
extern i32 Arcade;

i32 InStory() {
  if (FreePlay != 0 || ChallengeMode != 0 || Mission_Active(0) != 0 ||
      Arcade != 0) {
    return 0;
  }
  return 1;
}

extern i32 g_unk00ad31bc;
extern WORLDINFO_s WorldInfo[];
extern nugscn_s *g_unk00a958b4;
extern nugscn_s *big_icon_scene;
extern nugscn_s *area_scene;
extern nugscn_s *things_scene;
extern nugscn_s *vehicle_scene;

void WorldInfo_Dump(WORLDINFO_s *world);
void DumpAreaData(i32 mode, i32 last_area);
void NuGScnRemove(nugscn_s *scene);
void BackDrop_Dump();

i32 Game_Exit(i32 last_area) {
  if (g_unk00ad31bc != 0) {
    if (WorldInfo[0].loaded != 0)
      WorldInfo_Dump(&WorldInfo[0]);
    if (WorldInfo[1].loaded != 0)
      WorldInfo_Dump(&WorldInfo[1]);
    DumpAreaData(1, last_area);
    if (g_unk00a958b4 != NULL)
      NuGScnRemove(g_unk00a958b4);
    if (big_icon_scene != NULL)
      NuGScnRemove(big_icon_scene);
    if (area_scene != NULL)
      NuGScnRemove(area_scene);
    if (things_scene != NULL)
      NuGScnRemove(things_scene);
    if (vehicle_scene != NULL)
      NuGScnRemove(vehicle_scene);
    BackDrop_Dump();
    return last_area;
  }
  return 0;
}
extern AREASAVE_s *Game_AreaSave;
extern i32 g_unk00aca430;
extern i32 g_unk00aca43c;

void *CutScenePlayer_Active(void);
LEVELDATA_s *Area_FindStatusLevel(AREADATA_s *area, i32 *index);

LEVELDATA_s *CanSaveAndExit(WORLDINFO_s *world) {
  if (GAMEDEMO == 0 && SuperStory == 0 && world->area != NULL &&
      (world->area->flags & 0x146) == 0 && Mission_Active(NULL) == NULL &&
      ChallengeMode == 0 && Arcade == 0 && CutScenePlayer_Active() == 0 &&
      Game_AreaSave != NULL &&
      Game_AreaSave[world->area_index].area_complete != 0 &&
      (g_unk00aca430 > 0 || g_unk00aca43c != 0))
    return Area_FindStatusLevel(world->area, NULL);
  return NULL;
}

void AddToCompletionPoints(u32 points) {
  if (Game_CompletionSave != NULL &&
      Game_CompletionSave->completion_points < COMPLETIONPOINTS) {
    Game_CompletionSave->completion_points += points;
    if (Game_CompletionSave->completion_points >= COMPLETIONPOINTS) {
      Game_CompletionSave->completion_points = COMPLETIONPOINTS;
      if ((Game_CompletionSave->flags & 1) == 0) {
        if ((*(void (*(*))(void))&Game_100PercentFn) != NULL)
          (*(void (*(*))(void))&Game_100PercentFn)();
        Game_CompletionSave->flags |= 1;
      }
    }
  }
}

i32 Game_100PercentComplete() {
  if (Game_CompletionSave != NULL && (Game_CompletionSave->flags & 1))
    return 1;
  return 0;
}

void AddToGoldBricks() {
  if (GOLDBRICKPOINTS > 0 && Game_CompletionSave != NULL &&
      Game_CompletionSave->gold_bricks < GOLDBRICKPOINTS) {
    Game_CompletionSave->gold_bricks++;
    if (Game_CompletionSave->gold_bricks == GOLDBRICKPOINTS &&
        (Game_CompletionSave->flags & 2) == 0) {
      if ((*(void (*(*))(void))&Game_AllGoldBricksFn) != NULL)
        (*(void (*(*))(void))&Game_AllGoldBricksFn)();
      Game_CompletionSave->flags |= 2;
    }
  }
}

i32 Game_GotAllGoldBricks() {
  if (Game_CompletionSave != NULL && (Game_CompletionSave->flags & 2))
    return 1;
  return 0;
}

extern i32 memcard_autosaveneeded;
extern i32 memcard_autosaveinprogress;

i32 Game_AutoSaving() {
  if (memcard_autosaveneeded != 0 || memcard_autosaveinprogress != 0)
    return 1;
  return 0;
}

struct GAMECAMERA_s;
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
extern i32 LookAtBoth;

void SetBonusWinner(i32 player) {
  BonusWinner = player;
  GameCam_Blend(GameCam, 1.5f, 0.0f, 1);
  LookAtBoth = 1;
}
extern i32 g_unk00aca434;

void InitChallenge(i32 area) {
  ChallengeMode = 1;
  ResetTimer(&ChallengeTimer, 0.0f);
  Cheats_TurnOff(0);
  g_unk00aca434 = 0;
}

void ResetGameMessages(void);

extern i32 netclient;
extern i32 g_unk009630c0;

// from saga legoapi/world/missions.cpp
void EndChallenge(i32 mode, i32 b) {
  if (netclient == 0 || b == 0) {
    ChallengeMode = mode;
    SetBonusWinner(qrand() / 0x8000);
    if (Player[BonusWinner] == NULL || !(Player[BonusWinner]->b1fc & 0x80))
      BonusWinner = BonusWinner == 0;
    BonusWinFlag = 0;
    NewMenuBatte(g_unk009630c0, -1, -1);
    ResetGameMessages();
    if (mode == 3)
      GameAudio_PlaySfx(0x39, NULL, 0, 0);
  }
}

typedef struct MENU_s {
  f32 menu_time; // 0x00
} MENU_s;

void CompleteLevel(WORLDINFO_s *world);
void PlaySfx(char *name, nuvec_s *position);

// from saga legoapi/menus/screens/gamemenuall.cpp
void MenuUpdateEndChallenge(MENU_s *menu) {
  if (menu->menu_time >= 5.0f) {
    CompleteLevel(WORLD);
  } else if (menu->menu_time >= 1.5f && BonusWinFlag == 0) {
    PlaySfx("Victory", NULL);
    BonusWinFlag = 1;
  }
}

void Text_MakeTime(float time, i32 show_hours, i32 show_minutes,
                   i32 show_centiseconds, char *text);
extern "C" void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                       f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                       u8 green, u8 blue);
extern "C" void SmartText(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy,
                          f32 sz, i32 align, i32 red, i32 green, i32 blue,
                          f32 max_width, i32 center);
void DrawMiniKitCount(f32 time, f32 scale, i32 count, i32 max);

extern i32 MenuStopDraw;
extern AREADATA_s *ADataList;
extern f32 STATSPOSY;
extern i16 *g_unk00a95880;
extern char **TTab;
extern i32 menu_flash;
extern i32 g_unk00aca438;
extern f32 MiniKitScale;
extern f32 minikittime;

// from saga legoapi/menus/screens/gamemenuall.cpp
void MenuDrawEndChallenge(MENU_s *menu) {
  if (MenuStopDraw != 0)
    return;
  if (ChallengeMode == 2) {
    if (NuFmod(GameTimer.time_elapsed, 0.3f) < 0.2f) {
      char text[64];
      f32 remaining =
          (f32)(i32)ADataList[WORLD->area_index].challenge_trial_time -
          ChallengeTimer.time_elapsed;
      if (remaining < 0.0f)
        remaining = 0.0f;
      Text_MakeTime(remaining, 0, 1, 1, text);
      Text3D(text, 0.0f, STATSPOSY, 1.0f, 0.6f, 0.6f, 0.6f, 0, 255, 191, 0);
    }
  } else if (g_unk00a95880 != NULL) {
    i32 red = 255;
    i32 green = 63;
    if (menu_flash != 0) {
      red = 191;
      green = 31;
    }
    SmartText(TTab[*g_unk00a95880], 0.0f, STATSPOSY, 1.0f, 1.0f, 1.0f, 1.0f, 0,
              red, green, 0, 1.7f, 1);
  }
  DrawMiniKitCount(minikittime, MiniKitScale, g_unk00aca438, 10);
}

NUFPAR *NuFParCreate(char *filename);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
f32 NuFParGetFloat(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);

void LoadVersionName(char *file) {
  NUFPAR *parser = NuFParCreate(file);
  if (parser != NULL) {
    if (NuFParGetLine(parser) != 0 && NuStrLen(parser->line_buf) < 64)
      NuStrCpy(VersionName, parser->line_buf);
    NuFParDestroy(parser);
  }
}

i32 TrueHeroBarActive() {
  i32 mode = GAMEDEMO == 0 ? FreePlay : 0;
  if (SuperStory == 0 && ChallengeMode == 0 && Mission_Active(NULL) == NULL &&
      Arcade == 0 && WORLD->area != NULL &&
      (WORLD->area->flags & 0x76) == 0x10 && Game_AreaSave != NULL) {
    if (g_unk00ab090c != 0) {
      if (Game_AreaSave[WORLD->area_index].done[mode] != 0)
        return 0;
    } else if (Game_AreaSave[WORLD->area_index].done[0] != 0 ||
               Game_AreaSave[WORLD->area_index].done[1] != 0) {
      return 0;
    }
    return WORLD->area->true_hero_targets[mode];
  }
  return 0;
}

i32 SuperCounterConfig_ParseLine(SUPERCOUNTER *counter, NUFPAR *parser);
void SuperCounterConfig_Reset(SUPERCOUNTER *counter);
extern f32 g_unk0096549c;
extern i32 g_unk0095ed7c[];

void Game_Configure(char *file, variptr_u *buf, variptr_u buf_end,
                    i32 max_supercounters) {
  NUFPAR *parser = NuFParCreate(file);
  i32 in_supercounter = 0;
  if (parser != NULL) {
    i32 supercounter_count = 0;
    g_unk00ab096c = NULL;
    g_unk00ab09b4 = max_supercounters;
    if (max_supercounters > 0) {
      buf->addr = (buf->addr + 3) & ~3;
      g_unk00ab096c = (SUPERCOUNTER *)buf->addr;
      i32 size = g_unk00ab09b4 * sizeof(SUPERCOUNTER);
      memset(g_unk00ab096c, 0, size);
      buf->addr += size;
    }
    while (NuFParGetLine(parser) != 0) {
      if (NuFParGetWord(parser) == 0)
        continue;
      if (in_supercounter) {
        i32 result = SuperCounterConfig_ParseLine(
            &g_unk00ab096c[supercounter_count], parser);
        if (result != 0) {
          if (result == 2)
            supercounter_count++;
          in_supercounter = 0;
        }
      } else if (NuStrICmp(parser->word_buf, "supercounter_start") == 0) {
        if (g_unk00ab096c != NULL && supercounter_count < g_unk00ab09b4) {
          SuperCounterConfig_Reset(&g_unk00ab096c[supercounter_count]);
          in_supercounter = 1;
        }
      } else if (NuStrICmp(parser->word_buf, "buck_clearance") == 0) {
        g_unk0096549c = NuFabs(NuFParGetFloat(parser));
      } else if (NuStrICmp(parser->word_buf, "music") == 0) {
        if (NuFParGetWord(parser) != 0) {
          g_unk0095ed7c[0] = g_unk0095ed7c[1] =
              music_man.GetTrackHandle(1, parser->word_buf);
          g_unk0095ed7c[2] = g_unk0095ed7c[3] =
              music_man.GetTrackHandle(2, parser->word_buf);
          g_unk0095ed7c[4] = g_unk0095ed7c[5] =
              music_man.GetTrackHandle(0x20, parser->word_buf);
        }
      } else if (NuStrICmp(parser->word_buf, "specular_spread_scale") == 0) {
        nuapi.unkf0 = NuFabs(NuFParGetFloat(parser));
      }
    }
    NuFParDestroy(parser);
  }
}
