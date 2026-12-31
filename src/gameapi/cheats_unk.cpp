// gameapi/cheats_unk.cpp: placed by tools/new.py; file name unproven.

#include "cheats_unk.h"
#include "../batman/unk_00431950.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "cheatsystem_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gamemsg_unk.h"
#include "gameobject_unk.h"
#include "gamepads_unk.h"
#include "menu_unk.h"
extern CHEATSYSTEM_s g_unk00abd2a0;

CHEATSYSTEM_s *CheatSystem = &g_unk00abd2a0;
f32 CHEAT_POWERUPTIME = 20.0f;
f32 g_unk0095fafc = 0.05f;
i32 g_unk0095fb00 = -1; // the detonator cheat
i32 g_unk0095fb04 = -1;
i32 g_unk0095fb08 = -1;
i32 g_unk0095fb0c = -1;
i32 g_unk0095fb10 = -1;
i32 ONEPLAYERPOWERUPS = 1;
f32 g_unk0095fb18 = 0.15f;
f32 g_unk0095fb1c = 0.6f;
CHEATSYSTEM_s g_unk00abd2a0 = {0};
static f32 Cheat_PowerUpTime = 0.0f;
i16 POWERUP_TEXTID = 0;
u32 *g_unk00abd2c0 = 0;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuFabs(f32 f);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
extern i32 VehicleArea;

void CheatSys_Init(CHEATENTRY_s *list) {
  CheatSystem->cheats = list;
  CheatSystem->cheats_count = 0;
  CheatSystem->i08 = 0;
  if (list != 0) {
    while (list->cheat != 0) {
      list->enabled = 0;
      list->b0f = -1;
      list->b19 = -1;
      CheatSystem->cheats_count++;
      list++;
    }
  }
}

i32 Cheats_CountUpgrades(i32 *list) {
  i32 count = 0;
  for (i32 i = 0; i < CheatSystem->cheats_count; i++) {
    if ((CheatSystem->cheats[i].cheat->flags & 0x2000000) != 0) {
      if (list != 0)
        list[count] = i;
      count++;
    }
  }
  return count;
}

i32 Cheat_FindByName(char *name) {
  for (i32 i = 0; i < CheatSystem->cheats_count; i++) {
    if (NuStrICmp(CheatSystem->cheats[i].cheat->name, name) == 0)
      return i;
  }
  return -1;
}

void Cheats_SetFlags(void) {
  CheatSystem->flags = 0;
  for (i32 i = 0; i < CheatSystem->cheats_count; i++) {
    if (CheatSystem->cheats[i].enabled != 0 ||
        (ONEPLAYERPOWERUPS == 0 && Cheat_PowerUpTime > 0.0f &&
         (VehicleArea != 0
              ? (CheatSystem->cheats[i].cheat->flags & 0x20000) != 0
              : (CheatSystem->cheats[i].cheat->flags & 0x10000) != 0)))
      CheatSystem->flags |= CheatSystem->cheats[i].cheat->flags;
  }
}

unsigned __int64 Cheats_CheckFlags(unsigned __int64 flags) {
  return CheatSystem->flags & flags;
}

unsigned __int64 Cheat_CheckFlags(i32 index, unsigned __int64 flags) {
  if (index < 0 || index >= CheatSystem->cheats_count) {
    return 0;
  }
  return CheatSystem->cheats[index].cheat->flags & flags;
}

i32 Cheat_SetOn(CHEAT_s *cheat, i32 on, i32 unused) {
  for (i32 i = 0; i < CheatSystem->cheats_count; i++) {
    if (CheatSystem->cheats[i].cheat == cheat) {
      CheatSystem->cheats[i].enabled = on != 0;
      Cheats_SetFlags();
      return i;
    }
  }
  return -1;
}

i32 Cheat_IsOn(CHEAT_s *cheat) {
  for (i32 i = 0; i < CheatSystem->cheats_count; i++) {
    if (CheatSystem->cheats[i].cheat == cheat) {
      if (CheatSystem->cheats[i].enabled != 0) {
        return 1;
      }
      if (ONEPLAYERPOWERUPS == 0 && Cheat_PowerUpTime > 0.0f) {
        if (VehicleArea != 0 ? (cheat->flags & 0x20000) != 0
                             : (cheat->flags & 0x10000) != 0) {
          return 1;
        }
      }
    }
  }
  return 0;
}

void Cheat_GetOnOffBitfield(i32 *onoffs, i32 count) {
  memset(onoffs, 0, ((count + 31) / 32) * 4);
  for (i32 i = 0; i < count; i++) {
    if (CheatSystem->cheats[i].enabled != 0)
      onoffs[(u32)i >> 5] |= 1 << (i & 31);
  }
}

void Cheat_SetOnOffBitfield(i32 *onoffs, i32 count) {
  for (i32 i = 0; i < count; i++) {
    if (onoffs[(u32)i >> 5] & (1 << (i & 31)))
      CheatSystem->cheats[i].enabled = 1;
    else
      CheatSystem->cheats[i].enabled = 0;
  }
}

u32 Cheat_MultiplyScore(u32 score) {
  score = Cheats_CheckFlags(0x4) ? score * 2 : score;
  score = Cheats_CheckFlags(0x8) ? score * 4 : score;
  score = Cheats_CheckFlags(0x10) ? score * 6 : score;
  score = Cheats_CheckFlags(0x20) ? score * 8 : score;
  score = Cheats_CheckFlags(0x40) ? score * 10 : score;
  return score;
}

void Cheats_TurnOff(i32 cheat) {
  for (i32 i = 0; i < CheatSystem->cheats_count; i++) {
    if (cheat == 0 || (CheatSystem->cheats[i].cheat->flags & 0x2200000) != 0)
      CheatSystem->cheats[i].enabled = 0;
  }
  Cheats_SetFlags();
}
extern char **TTab;

void NewRumble(nupad_s *pad, float strength, i32 frames);
void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 flags);
void GameCam_HitRoll(void);
struct GAMEMESSAGE_s *AddGameMessage(char *text, nuvec_s *position, float scale,
                                     nuvec_s *target_position,
                                     float target_scale, unsigned char red,
                                     unsigned char green, unsigned char blue,
                                     u32 flags, float duration);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

void Cheat_StartPowerUp(nuvec_s *position, GameObject_s *object) {
  GAMEMESSAGE_s *display;
  if (ONEPLAYERPOWERUPS != 0) {
    if (object == 0)
      return;
    object->powerup_time = CHEAT_POWERUPTIME;
    NewRumble((nupad_s *)object->p112c->bound_pad, 0.7f, 0);
    GameCam_HitRoll();
  } else {
    NewRumbleAllPlayers(0.7f, 0.0f, 0, 0);
    Cheat_PowerUpTime = CHEAT_POWERUPTIME;
  }
  display = (GAMEMESSAGE_s *)AddGameMessage(TTab[POWERUP_TEXTID], position,
                                            0.5f, position, 0.75f, 0xff, 0xff,
                                            0xff, 0x4023, 1.0f);
  if (display != 0)
    display->clamp = 0.75f;
  display = (GAMEMESSAGE_s *)AddGameMessage(TTab[POWERUP_TEXTID], position,
                                            0.5f, position, 0.25f, 0xff, 0xff,
                                            0xff, 0x4023, 1.0f);
  if (display != 0)
    display->clamp = 0.75f;
  GameAudio_PlaySfx(0x73, 0, 0, 0);
}

extern GameObject_s *Player[8];

i32 Cheat_PowerUpActive(i32 index) {
  if (ONEPLAYERPOWERUPS != 0) {
    if (index == 0 || index == 1) {
      for (i32 i = 0; i < 2; i++) {
        if (Player[i] != 0 && Player[i]->powerup_time > 0.0f &&
            (index == -1 || Player[i]->b24c == index))
          return 1;
      }
    }
  } else if (Cheat_PowerUpTime > 0.0f) {
    return 1;
  }
  return 0;
}

extern f32 FRAMETIME;

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void ConstantRumble(GameObject_s *object, f32 a, f32 b);

void Cheats_UpdatePowerUp005ced10(void) {
  if (ONEPLAYERPOWERUPS == 0 && Cheat_PowerUpTime > 0.0f) {
    Cheat_PowerUpTime -= FRAMETIME;
    if (Cheat_PowerUpTime <= 0.0f) {
      GameAudio_PlaySfx(0x75, 0, 0, 0);
    } else {
      GameAudio_PlaySfx(0x74, 0, 0, 0);
      ConstantRumble(0, qrand() * 1.5259021893143654e-05f * 0.5f, 0.0f);
    }
  }
}

void Cheats_Reset(void) {
  Cheat_PowerUpTime = 0.0f;
  Cheats_SetFlags();
}

void Cheats_Update(void) {
  Cheats_UpdatePowerUp005ced10();
  Cheats_SetFlags();
}

extern i32 AREACOUNT;

void Cheat_SetArea(i32 cheat, i32 area_id) {
  if (cheat >= 0 && cheat < CheatSystem->cheats_count && area_id >= 0 &&
      area_id < AREACOUNT) {
    CheatSystem->cheats[cheat].b0f = area_id;
    CheatSystem->cheats[cheat].b19 = CheatSystem->i08;
    CheatSystem->i08++;
  }
}

void UnlockCheat(i32 cheat) {
  if (g_unk00abd2c0 != 0)
    g_unk00abd2c0[cheat / 32] |= 1 << (cheat & 31);
}

i32 CheatUnlocked(i32 cheat) {
  if (g_unk00abd2c0 != 0)
    return g_unk00abd2c0[cheat / 32] & (1 << (cheat & 31));
  return 0;
}

#define CHEATHASFLAG005CEEB0(i, mask)                                          \
  ((i) >= 0 && (i) < CheatSystem->cheats_count &&                              \
   (CheatSystem->cheats[i].cheat->flags & (unsigned __int64)(mask)) != 0)

// The fields of the menu this file reads.
typedef struct CHEATMENU_s {
  u8 pad0[0x34];
  i32 selected; // 0x34
  u8 pad38[0x64 - 0x38];
  i32 confirm; // 0x64
  i32 cancel;  // 0x68
} CHEATMENU_s;

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
i32 GameAudio_GetSfxId(i32 sfx);
void Players_UpdateHitPoints(void);
void BackupMenu(void);
extern CHEAT_s g_unk00935f10[71];
extern i32 MenuSFX;

void Unk_005cee90(CHEATMENU_s *menu) {
  if (menu->confirm != 0) {
    // The index of the selected cheat among those the menu lists.
    i32 i;
    {
      i32 count = 0;
      for (i = 0; i < CheatSystem->cheats_count; i++) {
        if (!CHEATHASFLAG005CEEB0(i, 0x6000000)) {
          if (count == menu->selected)
            goto found;
          count++;
        }
      }
      i = -1;
    found:;
    }
    if (i != -1 && CheatUnlocked(i) &&
        (BonusArea == 0 || !CHEATHASFLAG005CEEB0(i, 0x200000))) {
      CHEAT_s *cheat = CheatSystem->cheats[i].cheat;
      Cheat_SetOn(cheat, !Cheat_IsOn(cheat), 1);
      if (g_unk0095fb08 != -1 && cheat == &g_unk00935f10[g_unk0095fb08])
        Players_UpdateHitPoints();
      GameAudio_PlaySfx(0x43, 0, 0, 0);
    } else {
      GameAudio_PlaySfx(0x45, 0, 0, 0);
    }
  } else if (menu->cancel != 0) {
    BackupMenu();
    MenuSFX = GameAudio_GetSfxId(0x44);
  }
}

i32 Cheat_GetRealRedBrickIndex(i32 slot, i32 flag) {
  i32 count = 0;
  for (i32 i = 0; i < CheatSystem->cheats_count; i++) {
    i8 b = CheatSystem->cheats[i].b19;
    if (b == -1)
      continue;
    if (b == slot)
      return count;
    if (CHEATHASFLAG005CEEB0(i, 0x4000000))
      continue;
    if (flag) {
      if (CHEATHASFLAG005CEEB0(i, 0x2000000))
        count++;
    } else {
      if (!CHEATHASFLAG005CEEB0(i, 0x2000000))
        count++;
    }
  }
  return slot;
}

void _DrawMenuEntryEx(MENU *menu, char *text, u8 alpha);
extern f32 MENUDY;
extern f32 dme_sy;
extern i16 *g_unk00a9486c;
extern i16 *g_unk00a94870;
extern i16 *g_unk00a94874;
extern i16 *g_unk00a94878;
extern i16 *g_unk00a9487c;
extern i32 Paused;
extern i32 BonusArea;
struct AREASAVE_s;
extern AREASAVE_s *Game_AreaSave;
extern i32 PauseMenus_Align;
extern f32 PauseMenus_X;
extern u8 dme_b;
extern u8 dme_r;
extern u8 dme_g;
extern i32 MenuA;
extern i32 dme_rgb;
extern i32 dme_align;

void MenuDrawExtras(MENU *menu) {
  char text[256];
  char number[64];
  menu->draw_y = -menu->selected_row * MENUDY * menu->item_scale;
  for (i32 i = 0; i < CheatSystem->cheats_count; i++) {
    if (CHEATHASFLAG005CEEB0(i, 0x6000000))
      continue;
    f32 alpha;
    CHEAT_s *cheat = CheatSystem->cheats[i].cheat;
    if (!CheatUnlocked(i) && CheatSystem->cheats[i].b0f != -1 &&
        !(Game_AreaSave[CheatSystem->cheats[i].b0f].flags7 & 1)) {
      alpha = 0.5f;
      NuStrCpy(text, g_unk00a9486c ? TTab[*g_unk00a9486c] : "Power Brick");
      NuSPrintf(number, " %i: ",
                Cheat_GetRealRedBrickIndex(CheatSystem->cheats[i].b19, 0) + 1);
      NuStrCat(text, number);
      NuStrCat(text, g_unk00a94870 ? TTab[*g_unk00a94870] : "Locked");
    } else {
      if ((CheatUnlocked(i) ||
           (CheatSystem->cheats[i].cheat->flags & 0x1000000) != 0) &&
          (CheatSystem->cheats[i].cheat->flags & 0x2000000) == 0 &&
          !CHEATHASFLAG005CEEB0(i, 0x4000000)) {
        alpha = 1.0f;
        if (Cheat_IsOn(cheat))
          NuStrCpy(number, g_unk00a94874 ? TTab[*g_unk00a94874] : "On");
        else
          NuStrCpy(number, g_unk00a94878 ? TTab[*g_unk00a94878] : "Off");
        if (BonusArea && CHEATHASFLAG005CEEB0(i, 0x200000))
          alpha = 0.5f;
      } else if (!CHEATHASFLAG005CEEB0(i, 0x2000000) &&
                 !CHEATHASFLAG005CEEB0(i, 0x4000000)) {
        alpha = 0.5f;
        NuStrCpy(number,
                 g_unk00a9487c ? TTab[*g_unk00a9487c] : "Available To Buy");
      }
      if (!CHEATHASFLAG005CEEB0(i, 0x2000000) &&
          !CHEATHASFLAG005CEEB0(i, 0x4000000))
        NuSPrintf(text, "%s: %s", TTab[*cheat->text_id], number);
    }
    dme_sy = menu->item_scale;
    if ((CheatSystem->cheats[i].cheat->flags & 0x1000000) != 0) {
      dme_r = 0xbf;
      dme_g = 0;
      dme_b = 0x7f;
      dme_rgb = 1;
    } else if (CheatSystem->cheats[i].b0f != -1) {
      dme_r = 0xdf;
      dme_g = 0x3f;
      dme_b = 0;
      dme_rgb = 1;
    }
    f32 magnitude = NuFabs(menu->draw_y);
    if (magnitude > g_unk0095fb18) {
      if (magnitude > g_unk0095fb1c)
        alpha = 0.0f;
      else
        alpha *= 1.0f -
                 (magnitude - g_unk0095fb18) / (g_unk0095fb1c - g_unk0095fb18);
    }
    if (Paused) {
      dme_align = PauseMenus_Align;
      menu->draw_x = PauseMenus_X;
    }
    if (!CHEATHASFLAG005CEEB0(i, 0x2000000) &&
        !CHEATHASFLAG005CEEB0(i, 0x4000000))
      _DrawMenuEntryEx(menu, text, (u8)(MenuA * alpha));
  }
}
