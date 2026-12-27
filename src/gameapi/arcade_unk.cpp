// gameapi/arcade_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include "gamemsg_unk.h"
#include <stddef.h>

#include "../batman/worldinfo_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "gameapi_types.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00648080
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00648120
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

#include "gamecamera_unk.h"
#include "timer_unk.h"

i32 Arcade;

// GLOBAL: LEGOBATMAN 0x00966914
static f32 Arcade_NeedTwoPlayers_Scale = 1.0f;

f32 FRAMETIME;

float SeekLinearF(float current, float target, float step);

TIMER GameTimer;

void GameAudio_PlaySfx(i32, nuvec_s *, i32, i32);

struct ARCADE_MODE_s {
  i16 *text;
  i32 target;
  i32 field8_0x8;
};

struct HubArcadeEntry {
  i16 *text;
  i8 index;
  u8 count;
};

ARCADE_MODE_s Arcade_Mode[];

// GLOBAL: LEGOBATMAN 0x009cd918
i16 tLEVEL;
// GLOBAL: LEGOBATMAN 0x009cd80c
i16 tMODE;
// GLOBAL: LEGOBATMAN 0x009cd824
i16 tPLAY;
// GLOBAL: LEGOBATMAN 0x009cd7f8
i16 g_unk009cd7f8;
extern i16 g_unk009cd8f4;

// GLOBAL: LEGOBATMAN 0x0093f544
HubArcadeEntry HubArcadeEntries[5] = {{&tLEVEL, 0, 1},
                                      {&tMODE, 0, 7},
                                      {&tPLAY, 0, 5},
                                      {&g_unk009cd7f8, 0, 2},
                                      {&g_unk009cd8f4, 0, 1}};

i32 Players_BothActive();

// FUNCTION: LEGOBATMAN 0x00648140
bool Arcade_BothPlayersActive(void) { return Players_BothActive() != 0; }

struct ArcLevel {
  char pad0[0x84];
  u8 idx;
};
struct ArcSave {
  char b[12];
};

struct AREASAVE_s;
extern AREASAVE_s *Game_AreaSave;
extern i32 Arcade;

// FUNCTION: LEGOBATMAN 0x00648150
i32 FUN_00648150(void) {
  if (Arcade == 0)
    return HubArcadeEntries[0].index;
  return -1;
}

// FUNCTION: LEGOBATMAN 0x00648170
ArcLevel *FUN_00648170(i32 *out, ArcLevel **tbl[]) {
  ArcLevel *l = *tbl[HubArcadeEntries[0].index];
  if (l && ((ArcSave *)Game_AreaSave) &&
      ((ArcSave *)Game_AreaSave)[l->idx].b[2] != 0)
    return l;
  if (out)
    *out = 1;
  return 0;
}

// from saga legoapi/menus/screens/arcade.cpp
// FUNCTION: LEGOBATMAN 0x006481b0
i32 Arcade_GetMode(u32 *flags) {
  if (Arcade == 0) {
    if (flags != NULL) {
      *flags = 0;
    }
    return -1;
  }
  if (flags != NULL) {
    *flags = Arcade_Mode[HubArcadeEntries[1].index].field8_0x8;
  }
  return HubArcadeEntries[1].index;
}

// name is a Mac pairing hint (order): verify
// from saga legoapi/menus/screens/arcade.cpp
// FUNCTION: LEGOBATMAN 0x006481f0
void Arcade_ResetPanel() { Arcade_NeedTwoPlayers_Scale = 1.0f; }

// from saga legoapi/menus/screens/arcade.cpp
// FUNCTION: LEGOBATMAN 0x00648200
void Arcade_UpdatePanel(i32 paused) {
  if (Arcade == 0 || paused != 0 || Players_BothActive()) {
    Arcade_NeedTwoPlayers_Scale = 1.0f;
  } else {
    Arcade_NeedTwoPlayers_Scale =
        SeekLinearF(Arcade_NeedTwoPlayers_Scale, 1.0f, FRAMETIME);
    if (static_cast<i32>(GameTimer.time_elapsed * 2.0f) !=
        static_cast<i32>(GameTimer.last_time_elapsed * 2.0f)) {
      GameAudio_PlaySfx(0x48, NULL, 0, 0); // saga (TCS) plays 0x35
    }
  }
}

i32 Players_BothActive();
void Arcade_AwardPoint(i32 player_index, i32 a, i32 extra);

// GLOBAL: LEGOBATMAN 0x00aca440
extern i32 Arcade_PlayerKills[2];

extern char **TTab;
// GLOBAL: LEGOBATMAN 0x00ad117c
extern i16 *g_unk00ad117c;

// alpha as i32 here: with u32 VC8 folds the cast into a float-to-unsigned.
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                            f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                            u8 green, u8 blue, f32 max_width, i32 max_lines,
                            void *message_box, i32 suppress_draw, i32 alpha);

// from saga legoapi/menus/screens/arcade.cpp
// FUNCTION: LEGOBATMAN 0x00648290
void Arcade_DrawPanel(i32 paused) {
  if (Arcade != 0 && paused == 0 && Players_BothActive() == 0 &&
      g_unk00ad117c != 0) {
    f32 pulse =
        NuSinApprox((i32)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) *
                          2.0f * 65536.0)) *
            (f64)0.2f +
        (f64)0.8f;
    SmartTextEx(TTab[*g_unk00ad117c], 0.0f, -0.55f, 1.0f,
                Arcade_NeedTwoPlayers_Scale * (f64)0.6f,
                Arcade_NeedTwoPlayers_Scale * (f64)0.6f,
                Arcade_NeedTwoPlayers_Scale * (f64)0.6f, 0, 255, 0, 0,
                Arcade_NeedTwoPlayers_Scale * (f64)1.7f, 1, 0, 0,
                (i32)(pulse * 128.0));
  }
}

struct ArcCData {
  char pad0[0x16];
  i16 icon_model;
  char pad18[0x30];
};
struct ArcGCData {
  char pad0[0x22b];
  u8 variant;
  char pad22c[0x240 - 0x22c];
};
struct ArcPlayer;
struct GameObject_s;
extern GameObject_s *Player[8];
extern ADDGAMEMSG AddGameMsg_Default;
struct CHARACTERDATA;
// GLOBAL: LEGOBATMAN 0x00acb81c
extern CHARACTERDATA *CDataList;
struct GAMECHARACTERDATA_s;
// GLOBAL: LEGOBATMAN 0x00acb82c
extern GAMECHARACTERDATA_s *GCDataList;
extern WORLDINFO_s *WORLD;
extern i32 g_unk00ad1168[2];
extern i32 HubArcadeScore[2];
i32 HubArcadePointGoals[5] = {5, 10, 25, 50};

extern i32 g_unk009630a4;
f32 g_unk00966918 = -0.55f;
extern i32 g_unk009631b0;
extern i32 g_unk009631ac;
void SetBonusWinner(i32 player);
struct menu_s;
menu_s *NewMenuBatte(i32, i32, i32);
void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 flag);
void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis, NUVEC *source);
void GameCam_NewShake(struct GAMECAMERA_s *camera, f32 amount, f32 duration,
                      f32 extra);
struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG_s *message);

// FUNCTION: LEGOBATMAN 0x00648390
void Arcade_AwardPoint(i32 player_index, i32 reset_score, i32 unused) {
  ADDGAMEMSG message = AddGameMsg_Default;
  NUVEC position;
  char text[32];
  i32 earned;
  i32 goal;
  i32 icon;
  i32 character_id;
  if (reset_score != 0) {
    HubArcadeScore[player_index] = 0;
    earned = 1;
  } else {
    if (BonusWinner != -1) {
      return;
    }
    if (Players_BothActive()) {
      earned = 1;
      goal = HubArcadePointGoals[HubArcadeEntries[2].index];
      g_unk00ad1168[player_index]++;
      if (goal > 0 && g_unk00ad1168[player_index] >= goal) {
        SetBonusWinner(player_index);
        BonusWinFlag = 0;
        NewMenuBatte(g_unk009630a4, -1, -1);
        HubArcadeScore[player_index]++;
      }
    } else {
      earned = 0;
      GameAudio_PlaySfx(0x45, NULL, 0, 0);
      NewRumbleAllPlayers(0.0f, 0.2f, 0, 1);
    }
  }
  if (earned != 0) {
    GameCam_Judder(NULL, qrand() < 0x8000 ? -0.6f : 0.6f, 2, 0);
    NewRumbleAllPlayers(1.0f, 0.1f, 0, 1);
    GameCam_NewShake(GameCam, 1.0f, 1.0f, 1.0f);
    GameAudio_PlaySfx(0x3f, NULL, 0, 0);
    GameAudio_PlaySfx(0x39, NULL, 0, 0);
  }
  if (reset_score != 0) {
    NuSPrintf(text, "%i", HubArcadeScore[player_index]);
  } else {
    NuSPrintf(text, "%i", g_unk00ad1168[player_index]);
  }
  if (player_index == 0) {
    position.x = -0.015f;
    message.b4f = 8;
  } else {
    position.x = 0.015f;
    message.b4f = 2;
  }
  position.y = STATSPOSY;
  position.z = 1.0f;
  message.text = text;
  message.target_position = message.position = &position;
  message.scale = 0.7f;
  message.target_scale = 2.1f;
  message.flags = 0x4028;
  message.duration = 2.0f;
  AddGameMsg(&message);
  if (reset_score != 0) {
    return;
  }
  if (earned == 0) {
    Arcade_NeedTwoPlayers_Scale = 1.5f;
    return;
  }
  character_id = *(i16 *)((char *)((ArcPlayer *)Player[player_index]) + 0x15b0);
  icon = ((ArcCData *)CDataList)[character_id].icon_model;
  if (icon == -1) {
    return;
  }
  if (((ArcGCData *)GCDataList)[character_id].variant == 0 &&
      icon != g_unk009631b8) {
    icon++;
  }
  position.x = 0.0f;
  position.y = g_unk00966918;
  position.z = 1.0f;
  message = AddGameMsg_Default;
  message.scale = 0.333f;
  message.target_scale = 0.555f;
  message.position = &position;
  message.special = &WORLD->lev_objs[icon].special;
  message.flags = 0x14120;
  message.duration = 2.5f;
  AddGameMsg(&message);
  {
    i32 marker = player_index == 0 ? g_unk009631b0 : g_unk009631ac;
    if (WORLD->lev_objs[marker].active != 0) {
      message.special = &WORLD->lev_objs[marker].special;
      AddGameMsg(&message);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006486e0
void Arcade_PlayerKilled(i32 player_index, i32 extra) {
  if ((player_index == 0 || player_index == 1) &&
      (Arcade_Mode[HubArcadeEntries[1].index].field8_0x8 & 1) != 0) {
    if (Players_BothActive()) {
      ++Arcade_PlayerKills[player_index];
      Arcade_AwardPoint(player_index, 0, extra);
    } else {
      Arcade_AwardPoint(player_index, 0, 0);
    }
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_arcade_unk(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  NuVec4Set(v, a, a, a, a);
}

struct ArcPlayerB88 {
  u32 count;
  f32 f4;
};
struct ArcPlayer {
  char pad0[0xb88];
  ArcPlayerB88 *b88;
};
struct ArcThreshold {
  u32 threshold;
  u32 flags;
  u32 pad;
};
extern ArcThreshold g_unk0093f4f4[];

extern i32 g_unk00aca448[2];
void PlaySfx(char *name, nuvec_s *position);

// FUNCTION: LEGOBATMAN 0x00648740
void Arcade_AIKilled(i32 p) {
  if ((p == 0 || p == 1) &&
      (g_unk0093f4f4[HubArcadeEntries[1].index].flags & 2)) {
    if (Players_BothActive()) {
      g_unk00aca448[p] += 1;
      PlaySfx("env_padLight_on", NULL);
      if (((ArcPlayer *)Player[p]) && ((ArcPlayer *)Player[p])->b88) {
        ((ArcPlayer *)Player[p])->b88->f4 = 1.5f;
      }
      if (g_unk00aca448[p] >=
          g_unk0093f4f4[HubArcadeEntries[1].index].threshold) {
        Arcade_AwardPoint(p, 0, 0);
        g_unk00aca448[0] = 0;
        g_unk00aca448[1] = 0;
        if (((ArcPlayer *)Player[p == 0]) &&
            ((ArcPlayer *)Player[p == 0])->b88) {
          ((ArcPlayer *)Player[p == 0])->b88->f4 = 1.5f;
        }
      }
    } else {
      GameAudio_PlaySfx(0x45, NULL, 0, 0);
      if (((ArcPlayer *)Player[p]) && ((ArcPlayer *)Player[p])->b88) {
        ((ArcPlayer *)Player[p])->b88->f4 = 1.5f;
      }
      Arcade_NeedTwoPlayers_Scale = 1.5f;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00648850
void FUN_00648850(i32 player_index, u32 *score, u32 previous_score) {
  ArcPlayer *object;
  ArcPlayerB88 *packet;
  i32 other;
  if ((player_index != 0 && player_index != 1) ||
      (g_unk0093f4f4[HubArcadeEntries[1].index].flags & 4) == 0) {
    return;
  }
  if (Players_BothActive()) {
    object = (ArcPlayer *)Player[player_index];
    if (object == NULL || object->b88 == NULL) {
      return;
    }
    packet = object->b88;
    if (packet->count < g_unk0093f4f4[HubArcadeEntries[1].index].threshold) {
      return;
    }
    Arcade_AwardPoint(player_index, 0, 0);
    object = (ArcPlayer *)Player[0];
    if (object != NULL && object->b88 != NULL) {
      object->b88->count = 0;
    }
    object = (ArcPlayer *)Player[1];
    if (object != NULL && object->b88 != NULL) {
      object->b88->count = 0;
    }
    if (player_index == 0) {
      other = 1;
    } else {
      other = 0;
    }
    object = (ArcPlayer *)Player[other];
    if (object != NULL && object->b88 != NULL) {
      object->b88->f4 = 1.5f;
    }
  } else {
    *score = previous_score;
    Arcade_NeedTwoPlayers_Scale = 1.25f;
  }
}

// FUNCTION: LEGOBATMAN 0x00648940
void Unk_00648940(void) {}
