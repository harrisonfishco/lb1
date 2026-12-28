// batman/unk_005a1040.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/emptystring_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "batman_types.h"
#include "framecounters_unk.h"
// FUNCTION: LEGOBATMAN 0x005a0fa0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005a1040
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// from saga legoapi/core/input/timer.cpp
// FUNCTION: LEGOBATMAN 0x005a1060
void ResetTimer(TIMER *timer, f32 reset_time) {
  timer->last_time_elapsed = reset_time;
  timer->time_elapsed = reset_time;
  timer->time_elapsed_mod_seconds = NuFmod(reset_time, 1.0f);
  timer->update_count = 0;
}

extern f32 FRAMETIME;

// from saga-pc legoapi/timing.cpp
// FUNCTION: LEGOBATMAN 0x005a1090
void UpdateTimer(TIMER *timer) {
  timer->last_time_elapsed = timer->time_elapsed;
  timer->time_elapsed += FRAMETIME;
  timer->time_elapsed_mod_seconds += FRAMETIME;

  while (timer->time_elapsed_mod_seconds >= 1.0f) {
    timer->time_elapsed_mod_seconds -= 1.0f;
  }

  if (timer->update_count >= 0xffffffffu) {
    return;
  }

  timer->update_count++;
}

struct GameTimingLevel {
  char pad0[0x64];
  i32 flags;
};
struct GameTimingArea {
  char pad0[0x7c];
  u8 flags;
};
struct GameTimingWorld {
  char pad0[0x124];
  i32 area_index;
  char pad128[4];
  GameTimingLevel *current_level;
  GameTimingArea *area;
};
struct GameTimingMission {
  char pad0[0x10];
  u16 time;
};
struct GameTimingMissionSys {
  i32 pad0;
  GameTimingMission *active_mission;
  TIMER timer;
};
struct GameTimingAreaSave {
  i32 pad0[2];
  f32 challenge_time;
};

struct GameObject_s;
struct MENU;
typedef struct MISSIONSYS_s MISSIONSYS;
struct Unk4b7890Obj;

i32 GetMenuID();
i32 MenuAutosaveBusyCheck(void);
f32 SeekLinearF(f32 current, f32 target, f32 step);
void EndChallenge(i32 mode, i32 b);
i32 Mission_CurrentState(MISSIONSYS_s *ms);
void FUN_004b7890(Unk4b7890Obj *obj, i32 mode, i32 b);
void UpdateGameMessages(void);
i32 qrand(void);

// GLOBAL: LEGOBATMAN 0x00aca83c
extern f32 g_unk00aca83c;
// GLOBAL: LEGOBATMAN 0x009630cc
extern i32 g_unk009630cc;
// GLOBAL: LEGOBATMAN 0x00aca890
extern f32 g_unk00aca890;
// GLOBAL: LEGOBATMAN 0x00aca458
extern i32 g_unk00aca458;
// GLOBAL: LEGOBATMAN 0x00acb078
extern f32 g_unk00acb078;
// GLOBAL: LEGOBATMAN 0x00acb07c
extern f32 g_unk00acb07c;
// GLOBAL: LEGOBATMAN 0x00a96040
extern TIMER g_unk00a96040;
// GLOBAL: LEGOBATMAN 0x00a95fd0
extern TIMER g_unk00a95fd0;
// GLOBAL: LEGOBATMAN 0x009cca68
extern i32 g_unk009cca68;
// GLOBAL: LEGOBATMAN 0x00a9607c
extern f32 g_unk00a9607c;

extern i32 Paused;
extern i32 screendump;
extern TIMER PauseTimer;
extern TIMER g_unk00a96060;
struct TIMER_s;
extern TIMER_s JoinInTimer;
extern i32 CUTSTOPGAME;
extern i32 g_unk00a97d34;
extern GameObject_s *Player[8];
TIMER g_unk00a95fa4 = {0};
TIMER PauseTimer = {0};
// GLOBAL: LEGOBATMAN 0x00a95fd0
TIMER g_unk00a95fd0 = {0};
extern TIMER g_unk00a96050;
extern i32 BonusWinner;
extern TIMER SuperStoryTimer;
extern i32 ChallengeMode;
extern TIMER ChallengeTimer;
struct AREASAVE_s;
extern AREASAVE_s *Game_AreaSave;
// GLOBAL: LEGOBATMAN 0x00acd7f8
extern MISSIONSYS *MissionSys;
extern i32 netclient;
// GLOBAL: LEGOBATMAN 0x00a96008
extern f32 DoubleScoreTime;
TIMER g_unk00a95ff0 = {0};
extern i32 menu_flash;
// GLOBAL: LEGOBATMAN 0x00a97c58
extern f32 MainRenderTargetTime;
extern f32 MainRenderTime;

// from saga-pc legoapi/timing.cpp (GameTiming)
// FUNCTION: LEGOBATMAN 0x005a1100
void FUN_005a1100(GameTimingWorld *world, f32 *game_time) {
  i32 menu = GetMenuID();
  if (g_unk00aca83c > 0.0f)
    g_unk00aca83c -= FRAMETIME;
  g_unk00aca890 =
      SeekLinearF(g_unk00aca890,
                  ((g_unk009630cc != -1 && menu == g_unk009630cc)
                       ? 0.0f
                       : ((MenuAutosaveBusyCheck() != 0)
                              ? 0.0f
                              : (g_unk00aca83c > 0.0f ? 1.0f : 0.0f))),
                  FRAMETIME + FRAMETIME);
  if (g_unk00aca890 == 1.0f)
    g_unk00aca458 |= 1;
  if (g_unk009630cc != -1 && menu == g_unk009630cc && g_unk00aca890 <= 0.0f)
    g_unk00aca83c = 0.0f;

  f32 target;
  if (g_unk00acb078 > 0.0f) {
    g_unk00acb078 -= FRAMETIME;
    target = 1.0f;
  } else {
    target = 0.0f;
  }
  g_unk00acb07c = SeekLinearF(g_unk00acb07c, target, FRAMETIME + FRAMETIME);

  if (Paused != 0) {
    if (screendump == 0) {
      UpdateTimer(&PauseTimer);
      if (g_unk00aca83c < 0.5f)
        g_unk00aca83c = 0.5f;
    }
    DoubleScoreTime = 0.0f;
  } else {
    if (game_time != 0)
      *game_time += FRAMETIME;
    UpdateTimer(&GameTimer);
    UpdateTimer(&g_unk00a96060);
    UpdateTimer((TIMER *)&g_unk00a96040);
    UpdateTimer(&JoinInTimer);
    if (CUTSTOPGAME != 0) {
      DoubleScoreTime = 0.0f;
    } else {
      if (world->current_level != 0 && (world->current_level->flags & 2) != 0 &&
          g_unk00a97d34 == 0 && (Player[0] != 0 || Player[1] != 0)) {
        UpdateTimer(&g_unk00a95fa4);
        UpdateTimer(&g_unk00a96050);
        if (BonusWinner == -1)
          UpdateTimer((TIMER *)&g_unk00a95fd0);
        if ((world->current_level->flags & 0x2000) != 0) {
          UpdateTimer(&SuperStoryTimer);
          if (SuperStoryTimer.time_elapsed > 36000.0f)
            ResetTimer(&SuperStoryTimer, 36000.0f);
        }
        if (world->area != 0 && (world->area->flags & 0x10) != 0) {
          if (ChallengeMode == 1) {
            UpdateTimer(&ChallengeTimer);
            if (((u8 *)Game_AreaSave) != 0 &&
                ChallengeTimer.time_elapsed >=
                    ((GameTimingAreaSave *)((
                        u8 *)Game_AreaSave))[world->area_index]
                        .challenge_time)
              EndChallenge(3, 1);
          } else if (Mission_CurrentState(0) == 1) {
            f32 time_limit =
                (f32)((GameTimingMissionSys *)MissionSys)->active_mission->time;
            UpdateTimer(&((GameTimingMissionSys *)MissionSys)->timer);
            if (((GameTimingMissionSys *)MissionSys)->timer.time_elapsed >=
                    time_limit &&
                netclient == 0)
              FUN_004b7890((Unk4b7890Obj *)MissionSys, 3, 1);
          }
        }
      }
      UpdateGameMessages();
      if (g_unk009cca68 != 0 && GetMenuID() == -1)
        target = 1.0f;
      else
        target = 0.0f;
      DoubleScoreTime = SeekLinearF(DoubleScoreTime, target, FRAMETIME);
    }
  }
  UpdateTimer(&g_unk00a95ff0);
  menu_flash = NuFmod(g_unk00a95ff0.time_elapsed_mod_seconds, 0.2f) < 0.1f;
  g_unk00a96078 = NuSinApprox(
      (u16)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) * 2.0f * 65536.0));
  g_unk00a9607c =
      NuSinApprox((u16)(NuFmod(g_unk00a95ff0.time_elapsed_mod_seconds, 0.5f) *
                        2.0f * 65536.0));
  MainRenderTime = SeekLinearF(MainRenderTime, MainRenderTargetTime, FRAMETIME);
  qrand();
}

// GLOBAL: LEGOBATMAN 0x00a96000
MAINFRAMECOUNTERS MainFrameCounters = {0};
TIMER_s JoinInTimer = {0};
// GLOBAL: LEGOBATMAN 0x00a96040
TIMER g_unk00a96040 = {0};
TIMER g_unk00a96050 = {0};
TIMER g_unk00a96060 = {0};

// from saga-pc legoapi/timing.cpp
// FUNCTION: LEGOBATMAN 0x005a15b0
void ResetFrameCounters(void) {
  MainFrameCounters.warmup_frame = 0;
  MainFrameCounters.every_frame = -1;
  MainFrameCounters.alternate_frame = -1;
  MainFrameCounters.third_frame = -1;
  MainFrameCounters.fourth_frame = -1;
}

// GLOBAL: LEGOBATMAN 0x00a96088
extern i32 do_multiframe_update;

// from saga-pc legoapi/timing.cpp
// FUNCTION: LEGOBATMAN 0x005a15d0
void UpdateFrameCounters(void) {
  if (do_multiframe_update != 0) {
    if (MainFrameCounters.warmup_frame > 0) {
      MainFrameCounters.every_frame = 1;
      MainFrameCounters.alternate_frame =
          (MainFrameCounters.alternate_frame + 1) & 1;
      if (++MainFrameCounters.third_frame == 3) {
        MainFrameCounters.third_frame = 0;
      }
      MainFrameCounters.fourth_frame = (MainFrameCounters.fourth_frame + 1) & 3;
    } else {
      ++MainFrameCounters.warmup_frame;
    }
    return;
  }

  ResetFrameCounters();
}
