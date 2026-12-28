// batman/unk_004b18d0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/emptystring_unk.h"
#include "../gameapi/fadesys_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamepads_unk.h"
#include "../gameapi/menu_unk.h"
#include "../gameapi/playerprogress_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nu3d/pc/pc_types.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "batman_types.h"
#include "leveldata_unk.h"
#include "pcsettings_unk.h"
#include "tempoptions_unk.h"
#include "windowoptions_unk.h"

// GLOBAL: LEGOBATMAN 0x0095f728
extern u32 g_unk0095f728;
// GLOBAL: LEGOBATMAN 0x0095f72c
extern u32 g_unk0095f72c;
// GLOBAL: LEGOBATMAN 0x0095f730
extern u32 g_unk0095f730;
// GLOBAL: LEGOBATMAN 0x0095f734
extern u32 g_unk0095f734;
struct Unk009cac90Area {
  char pad0[0x60];
  i16 level; // 0x60
  char pad62[0x84 - 0x62];
  u8 index; // 0x84
};
struct MENU_s;
struct CHEATMENU_s;
void MenuDrawExtras(MENU *menu);
void Unk_005ceeb0(CHEATMENU_s *menu);
void MenuInitMissions(MENU *menu);
void MenuDrawMissions(MENU *menu);
void MenuUpdateMissions(MENU *menu);
void MenuDrawEndMission(MENU *menu);
void MenuUpdateEndMission(MENU *menu);
void MenuDrawEndChallenge(MENU_s *menu);
void MenuUpdateEndChallenge(MENU_s *menu);
extern "C" void Arcade_DrawEndMenu(MENU *menu);
void Unk_00494350(MENU *menu);
void FUN_00610110();
void FUN_00612340();
void FUN_00614400(f32 *timer);
void Unk_00499220(void);
void Unk_00499250(void);
void Unk_004a1e10(void);
void Unk_00499850(void);
void FUN_004a2150(void);
void Unk_004a33d0(void);
void Unk_00499860(void);
void FUN_004a2170(void);
void Unk_004a33e0(void);
void Unk_004998c0(void);
void FUN_004a2190(void);
void Unk_004998d0(void);
void Credits_UpdateMenu(MENU_s *menu);
void FUN_004b22b0(void);
void FUN_004b2300(MENU *menu);
void FUN_004b2f10(MENU *menu);
void FUN_004b32d0(MENU *menu);
static void FUN_004b34d0(MENU *menu);
void FUN_004b3a40(MENU *);
void FUN_004b3be0(MENU *unused0);
static void FUN_004b3c60(MENU *menu);
static void FUN_004b3d60(MENU *menu);
static void FUN_004b3e80(MENU *menu);
static void FUN_004b40f0(MENU *menu);
static void FUN_004b42e0(MENU *menu);
static void FUN_004b4480(MENU *menu);
static void FUN_004b46c0(MENU *menu);
static void FUN_004b4a70(MENU *menu);
static void FUN_004b4c50(MENU *menu);
static void FUN_004b54b0(MENU *menu);
static void FUN_004b5790(MENU *menu);
static void FUN_004b58c0(MENU *menu);
static void FUN_004b59c0(MENU *menu);
static void FUN_004b5a70(MENU *menu);
static void FUN_004b5b60(MENU *menu);
static void FUN_004b5c70(MENU *menu);
static void FUN_004b5d20(MENU *menu);
static void MenuDrawBonusComplete(MENU *menu);
static void MenuDrawBonusWin(MENU *unused0);
static void MenuDrawMiniKit(MENU *menu);
void MenuDrawOptions(MENU *menu);
static void MenuDrawPauseRestart(MENU *menu);
static void MenuDrawSelectLanguage(MENU *menu);
static void MenuE3DrawConfirmReset(MENU *menu);
void MenuEnterNewGame(MENU *menu);
void MenuPlayBonusSfx(void);
void MenuUpdateControlSetup(MENU *);
void Unk_004b2a00(void);
void Unk_004b3a70(void);
void Unk_004b3c40(void);
static void Unk_004b3c50(void);
static void Unk_004b4db0(void);
static void Unk_004b4dc0(MENU *menu);

// GLOBAL: LEGOBATMAN 0x00941054
static f32 g_unk00941054 = -0.5f;
// The pause menu's colours: the text's green and blue, then the red, green and
// blue it fades between.
// GLOBAL: LEGOBATMAN 0x00941058
u8 g_unk00941058[8] = {255, 191, 191, 95, 128, 255, 31, 128};
// from saga-pc legogame/menu.cpp
// GLOBAL: LEGOBATMAN 0x00941064
f32 MenuSaveSlotsWidth = 0.5f;
// GLOBAL: LEGOBATMAN 0x0094106c
f32 g_unk0094106c = 1.5f;
// GLOBAL: LEGOBATMAN 0x00941070
i32 g_unk00941070 = -1;
// GLOBAL: LEGOBATMAN 0x00941074
f32 g_unk00941074 = 0.225f;
// GLOBAL: LEGOBATMAN 0x00941078
f32 g_unk00941078 = 0.225f;
// GLOBAL: LEGOBATMAN 0x0094107c
f32 g_unk0094107c = -0.675f;
// GLOBAL: LEGOBATMAN 0x00941080
f32 g_unk00941080 = -0.65f;
// GLOBAL: LEGOBATMAN 0x00941084
f32 g_unk00941084 = -0.175f;
// GLOBAL: LEGOBATMAN 0x00941088
f32 g_unk00941088 = -0.275f;
// GLOBAL: LEGOBATMAN 0x0094108c
f32 g_unk0094108c = -0.375f;
// GLOBAL: LEGOBATMAN 0x00941090
MENUFNINFO g_unk00941090[28] = {
    {0, (MENUFN)Unk_004b3c50, FUN_004b3d60, FUN_004b3c60, 0, -1, -1, 0, 0, 0},
    {1, MenuEnterNewGame, FUN_004b32d0, FUN_004b2f10, 0, -1, -1, 0, 1, 0},
    {2, 0, FUN_004b40f0, FUN_004b3e80, 0, -1, -1, 0, 0, 0},
    {3, 0, MenuDrawPauseRestart, FUN_004b42e0, 0, -1, -1, 0, 0, 0},
    {4, (MENUFN)FUN_004b22b0, MenuDrawOptions, FUN_004b2300,
     (MENUFN)Unk_004b2a00, 0, 0, 0, 1, 1},
    {5, 0, MenuDrawExtras, (MENUFN)Unk_005ceeb0, 0, 0, 0, 0, 0, 0},
    {6, 0, FUN_004b46c0, FUN_004b4480, 0, -1, -1, 0, 0, 0},
    {7, 0, MenuDrawSelectLanguage, FUN_004b34d0, 0, 0, 0, 0, 0, 0},
    {8, MenuInitMissions, MenuDrawMissions, MenuUpdateMissions, 0, -1, -1, 0, 0,
     0},
    {9, 0, MenuDrawEndMission, MenuUpdateEndMission, 0, -1, -1, 0, 0, 0},
    {10, 0, (MENUFN)MenuDrawEndChallenge, (MENUFN)MenuUpdateEndChallenge, 0, -1,
     -1, 0, 0, 0},
    {11, 0, Arcade_DrawEndMenu, Unk_00494350, 0, -1, -1, 0, 0, 0},
    {12, (MENUFN)FUN_00610110, (MENUFN)FUN_00612340, (MENUFN)FUN_00614400, 0,
     -1, -1, 0, 0, 0},
    {13, 0, FUN_004b4c50, FUN_004b4a70, 0, -1, -1, 0, 0, 0},
    {14, 0, MenuDrawMiniKit, (MENUFN)Unk_004b4db0, 0, -1, -1, 0, 0, 0},
    {15, 0, FUN_004b54b0, Unk_004b4dc0, 0, -1, -1, 0, 0, 0},
    {16, (MENUFN)Unk_00499220, (MENUFN)Unk_00499250, (MENUFN)Unk_004a1e10, 0,
     -1, -1, 0, 0, 0},
    {17, (MENUFN)Unk_00499850, (MENUFN)FUN_004a2150, (MENUFN)Unk_004a33d0, 0,
     -1, -1, 0, 0, 0},
    {18, (MENUFN)Unk_00499860, (MENUFN)FUN_004a2170, (MENUFN)Unk_004a33e0, 0,
     -1, -1, 0, 0, 0},
    {19, (MENUFN)Unk_004998c0, (MENUFN)FUN_004a2190, (MENUFN)Unk_004998d0, 0,
     -1, -1, 0, 0, 0},
    {20, 0, 0, (MENUFN)Credits_UpdateMenu, 0, -1, -1, 0, 0, 0},
    {21, 0, MenuDrawBonusWin, FUN_004b5790, 0, -1, -1, 0, 0, 0},
    {22, 0, MenuDrawBonusComplete, FUN_004b58c0, 0, -1, -1, 0, 0, 0},
    {23, FUN_004b3a40, (MENUFN)Unk_004b3a70, MenuUpdateControlSetup,
     (MENUFN)Unk_004b3c40, 0, 0, 0, 0, 0},
    {24, (MENUFN)MenuPlayBonusSfx, (MENUFN)Unk_004b3a70, FUN_004b3be0,
     (MENUFN)Unk_004b3c40, 0, 0, 0, 0, 0},
    {25, 0, FUN_004b5a70, FUN_004b59c0, 0, -1, -1, 0, 0, 0},
    {26, 0, FUN_004b5c70, FUN_004b5b60, 0, -1, -1, 0, 0, 0},
    {27, 0, MenuE3DrawConfirmReset, FUN_004b5d20, 0, -1, -1, 0, 0, 0},
};
// GLOBAL: LEGOBATMAN 0x00941528
f32 g_unk00941528 = -0.07f;
// GLOBAL: LEGOBATMAN 0x0094152c
f32 g_unk0094152c = 0.6f;
// GLOBAL: LEGOBATMAN 0x009cac90
Unk009cac90Area *g_unk009cac90 = 0;
// GLOBAL: LEGOBATMAN 0x009cac94
f32 g_unk009cac94[2] = {0};
// GLOBAL: LEGOBATMAN 0x009caca8
f32 g_unk009caca8[2] = {0};
// GLOBAL: LEGOBATMAN 0x009cacb0
f32 g_unk009cacb0[2] = {0};
// GLOBAL: LEGOBATMAN 0x009cacc4
i32 g_unk009cacc4 = 0;
// GLOBAL: LEGOBATMAN 0x009cacc8
u8 g_unk009cacc8[2] = {0};
// GLOBAL: LEGOBATMAN 0x009cacd8
u8 g_unk009cacd8[2] = {0};
// GLOBAL: LEGOBATMAN 0x009cacdc
f32 g_unk009cacdc[2] = {0};
// GLOBAL: LEGOBATMAN 0x009cace4
f32 g_unk009cace4 = 0.0f;
// GLOBAL: LEGOBATMAN 0x009cade8
u8 g_unk009cade8[2] = {0};
// GLOBAL: LEGOBATMAN 0x009cadec
f32 g_unk009cadec = 0.0f;
// GLOBAL: LEGOBATMAN 0x009cadf0
i32 g_unk009cadf0[15] = {0};
// GLOBAL: LEGOBATMAN 0x009cae2c
i32 g_unk009cae2c = 0; // ShowPlayerCoordinate
// GLOBAL: LEGOBATMAN 0x009cae30
extern "C" extern "C" i32 g_unk009cae30 = 0;
// GLOBAL: LEGOBATMAN 0x009cae34
i32 g_unk009cae34 = 0;
// GLOBAL: LEGOBATMAN 0x009cae38
i32 g_unk009cae38 = 0;
// GLOBAL: LEGOBATMAN 0x009cae40
u8 g_unk009cae40[3] = {0};
// GLOBAL: LEGOBATMAN 0x009cae43
u8 g_unk009cae43 = 0;
// GLOBAL: LEGOBATMAN 0x009cae48
f32 g_unk009cae48 = 0.0f;
// GLOBAL: LEGOBATMAN 0x009cae4c
f32 MenuSaveSlotsStepY = 0.0f;
// GLOBAL: LEGOBATMAN 0x009cae50
i32 g_unk009cae50 = 0;
// GLOBAL: LEGOBATMAN 0x009cae54
i32 g_unk009cae54 = 0;
// GLOBAL: LEGOBATMAN 0x009cae58
i32 g_unk009cae58 = 0;
// GLOBAL: LEGOBATMAN 0x009cae5c
f32 g_unk009cae5c = 0.0f;
// GLOBAL: LEGOBATMAN 0x009cae60
i32 startnewgame_initiated = 0;
// GLOBAL: LEGOBATMAN 0x009cae64
i32 startnewgame = 0;
// GLOBAL: LEGOBATMAN 0x009cae68
i32 g_unk009cae68 = 0;
// GLOBAL: LEGOBATMAN 0x009cae6c
f32 g_unk009cae6c = 0.0f;
// GLOBAL: LEGOBATMAN 0x009cae70
f32 g_unk009cae70 = 0.0f;
// GLOBAL: LEGOBATMAN 0x009cae74
i32 g_unk009cae74 = 0;
// GLOBAL: LEGOBATMAN 0x009cae78
i32 g_unk009cae78 = 0;
// Button masks, filled at start-up from the pad layout.
// GLOBAL: LEGOBATMAN 0x009cae7c
u32 g_unk009cae7c[15] = {
    g_unk0095f734, g_unk0095f730, g_unk0095f730, g_unk0095f728, g_unk0095f728,
    g_unk0095f728, g_unk0095f72c, g_unk0095f72c, g_unk0095f72c, g_unk0095f72c,
    g_unk0095f734, g_unk0095f734, g_unk0095f734, g_unk0095f734, g_unk0095f734};
// GLOBAL: LEGOBATMAN 0x009caf28
u8 g_unk009caf28 = 0;

// FUNCTION: LEGOBATMAN 0x004b18d0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004b1990
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

extern i32 MenuLoadOccurred;

// from saga-pc nu2api/pc_options.cpp
// FUNCTION: LEGOBATMAN 0x004b19c0
void PC_WINDOW_OPTIONS::SetBloomMethod(i32 value) { bloommethod = value; }

// from saga-pc nu2api/pc_options.cpp
// FUNCTION: LEGOBATMAN 0x004b19d0
void PC_WINDOW_OPTIONS::SetDesiredBloomMethod(i32 value) {
  desiredbloommethod = value;
}

i32 GetMenuID();
i32 NuKeyboard_db(i32 key);
// GLOBAL: LEGOBATMAN 0x00a95ff0
extern TIMER g_unk00a95ff0;
// GLOBAL: LEGOBATMAN 0x00ad7304
extern i32 MenuA;
// GLOBAL: LEGOBATMAN 0x00aca81c
extern i32 PauseMenus_Align;
// GLOBAL: LEGOBATMAN 0x00aca820
extern f32 PauseMenus_X;
// GLOBAL: LEGOBATMAN 0x0099e3c4
extern f32 MenuTextScale;
// GLOBAL: LEGOBATMAN 0x0099e3cc
extern f32 MENUDY;
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                            f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                            u8 green, u8 blue, f32 max_width, i32 max_lines,
                            void *message_box, i32 suppress_draw, i32 alpha);

struct Unk004b1a20Obj {
  char pad0[0x98];
  f32 y; // 0x98
};

struct Unk_004b19e0_s {
  u8 unk_00[0x448];
  i32 value; // 0x448
  void Set(i32 v);
};

// FUNCTION: LEGOBATMAN 0x004b19e0
void Unk_004b19e0_s::Set(i32 v) { value = v; }

struct Unk_004b19f0_s {
  u8 unk_00[0x44c];
  u8 value; // 0x44c
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x004b19f0
void Unk_004b19f0_s::Set(u8 v) { value = v; }

void PCInitStrings(void);
// GLOBAL: LEGOBATMAN 0x009d58f0
extern i32 g_pcStringsInit;
// GLOBAL: LEGOBATMAN 0x009d5850
extern const char *g_pcStringTable[40];

// FUNCTION: LEGOBATMAN 0x004b1a00
static __declspec(noinline) const char *Unk_004b1a00(i32 index) {
  if (g_pcStringsInit == 0) {
    PCInitStrings();
  }
  return g_pcStringTable[index];
}

// Keeps Unk_004b1a00 alive and static: it has no direct caller in the exe.
const char *Unk_InlineUser_004b1a00(i32 *indices) {
  const char *s = 0;
  for (i32 i = 0; i < 4; i++) {
    s = Unk_004b1a00(indices[i]);
  }
  return s;
}

// Draws pulsing menu text (colour and alpha lerp between two palettes).
// FUNCTION: LEGOBATMAN 0x004b1a20
static void FUN_004b1a20(char *text, Unk004b1a20Obj *obj, f32 y_offset,
                         i32 big) {
  f32 t;
  i32 red;
  i32 green;
  i32 blue;
  i32 base;
  i32 alpha;
  f32 k;
  if (text != 0) {
    t = NuSinApprox((u16)(NuFmod(g_unk00a95ff0.time_elapsed_mod_seconds, 0.5f) *
                          2.0 * 65536.0)) *
            0.5 +
        0.5;
    red = (i32)(t * (g_unk00941058[5] - g_unk00941058[2]) + g_unk00941058[2]);
    green = (i32)(t * (g_unk00941058[6] - g_unk00941058[3]) + g_unk00941058[3]);
    blue = (i32)(t * (g_unk009cae40[2] - g_unk009cae40[1]) + g_unk009cae40[1]);
    base = (i32)(t * (g_unk00941058[7] - g_unk00941058[4]) + g_unk00941058[4]);
    alpha = (i32)(base * (MenuA * 0.0078125));
    k = (big != 0) ? 2.0f : 1.0f;
    SmartTextEx(text, PauseMenus_X,
                MENUDY * (big != 0 ? 2.0f : 1.0f) + obj->y + MENUDY * y_offset,
                1.0f, MenuTextScale, MenuTextScale, MenuTextScale,
                PauseMenus_Align, red, green, blue, 1.7f, 1, 0, 0, alpha);
  }
}

// from saga-pc legogame/menu.cpp (MenuUpdateButtonHistory)
// FUNCTION: LEGOBATMAN 0x004b1c60
static void FUN_004b1c60() {
  const i32 menu_id = GetMenuID();
  if (Paused != 0 || menu_id != -1) {
    memset(g_unk009cadf0, 0, sizeof(g_unk009cadf0));
  } else {
    // F5 to F8 pick a command this build no longer has: only its test is left.
    i32 command = 0;
    if (NuKeyboard_db(0x3f) != 0) {
      command = 1;
    }
    if (NuKeyboard_db(0x40) != 0) {
      command = 2;
    }
    if (NuKeyboard_db(0x41) != 0) {
      command = 3;
    }
    if (NuKeyboard_db(0x42) != 0) {
      command = 4;
    }
    const i32 buttons = GamePad[0].buttons_pressed;
    if (buttons != 0) {
      for (i32 index = 14; index > 0; --index) {
        g_unk009cadf0[index] = g_unk009cadf0[index - 1];
      }
      g_unk009cadf0[0] = buttons;
    }
    if (command == 0) {
      return;
    }
  }
}

extern char **TTab;
// GLOBAL: LEGOBATMAN 0x009cd850
extern "C" {
// GLOBAL: LEGOBATMAN 0x009cd850
extern i16 g_unk009cd850;
}
// GLOBAL: LEGOBATMAN 0x009cd854
extern "C" {
// GLOBAL: LEGOBATMAN 0x009cd854
extern i16 g_unk009cd854;
}
// GLOBAL: LEGOBATMAN 0x009cda8c
extern "C" {
// GLOBAL: LEGOBATMAN 0x009cda8c
extern i16 g_unk009cda8c;
}
// GLOBAL: LEGOBATMAN 0x009cda90
extern "C" {
// GLOBAL: LEGOBATMAN 0x009cda90
extern i16 g_unk009cda90;
}
// GLOBAL: LEGOBATMAN 0x00ad6974
extern i32 menu_flash;
// GLOBAL: LEGOBATMAN 0x00ad7351
extern u8 MENUENTRYR;
// GLOBAL: LEGOBATMAN 0x00ad7353
extern u8 MENUWARNG;
// GLOBAL: LEGOBATMAN 0x00ad7354
extern u8 MENUWARNB;
// GLOBAL: LEGOBATMAN 0x00ad7355
extern u8 MENUFLASH0R;
// GLOBAL: LEGOBATMAN 0x00ad7356
extern u8 MENUFLASH1G;
// GLOBAL: LEGOBATMAN 0x0099e3d2
extern u8 MENUENTRYG;
// GLOBAL: LEGOBATMAN 0x0099e3d3
extern u8 MENUENTRYB;
// GLOBAL: LEGOBATMAN 0x0099e3d6
extern u8 MENUWARNR;
// GLOBAL: LEGOBATMAN 0x0099e3d7
extern u8 MENUFLASH0G;
// GLOBAL: LEGOBATMAN 0x0099e3d8
extern u8 MENUFLASH0B;
// GLOBAL: LEGOBATMAN 0x0099e3d9
extern u8 MENUFLASH1R;
// GLOBAL: LEGOBATMAN 0x0099e3da
extern u8 MENUFLASH1B;
// GLOBAL: LEGOBATMAN 0x00969014
extern i32 saveload_freespace;
// GLOBAL: LEGOBATMAN 0x0099efdc
extern i32 SAVESIZE_ADDITIONAL;
// GLOBAL: LEGOBATMAN 0x00ab0904
extern i32 COMPLETIONPOINTS;
// GLOBAL: LEGOBATMAN 0x00ad33f0
extern i32 saveload_slotused[];
// GLOBAL: LEGOBATMAN 0x00ad31d0
extern i32 saveload_slotcode[6];
struct GAMESAVE_s;
// GLOBAL: LEGOBATMAN 0x009c59cc
extern GAMESAVE_s *Game_;
void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
              u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
// The original passes the colours as bytes (no zero extension).
typedef void (*Unk004b1d00TextFn)(char *, f32, f32, f32, f32, f32, f32, u32, u8,
                                  u8, u8, u8);

// FUNCTION: LEGOBATMAN 0x004b1d00
void FUN_004b1d00(f32 x, f32 y, i32 highlight, i32 slot) {
  f32 spacing = (f32)(MENUDY * 0.75);
  f32 scale = (f32)(MenuTextScale * 0.75);
  char progress[32];
  char game_name[256];
  u8 red;
  u8 green;
  u8 blue;
  if (slot == -1) {
    NuStrCpy(game_name, TTab[g_unk009cd850]);
  } else {
    NuSPrintf(game_name, "%s %i", TTab[g_unk009cd854], slot + 1);
  }
  if (highlight != 0 && menu_flash != 0) {
    red = MENUFLASH0R;
    green = MENUFLASH0G;
    blue = MENUFLASH0B;
  } else {
    red = MENUFLASH1R;
    green = MENUFLASH1G;
    blue = MENUFLASH1B;
  }
  ((Unk004b1d00TextFn)Text3DEx)(game_name, x, (f32)(y - spacing * 1.5), 1.0f,
                                scale, scale, scale, 0, red, green, blue,
                                (u8)MenuA);
  if (slot == -1 || saveload_slotused[slot] != 0) {
    i32 completion =
        slot == -1 ? *(u16 *)((char *)Game_ + 0x7bd4) : saveload_slotcode[slot];
    NuSPrintf(progress, "%.1f%%", (f64)(completion * 100) / COMPLETIONPOINTS);
    scale = (f32)(scale * 1.5);
    Text3DEx(progress, x, (f32)(y + spacing * 0.5), 1.0f, scale, scale, scale,
             0, MENUENTRYR, MENUENTRYG, MENUENTRYB, (u8)MenuA);
  } else if (saveload_freespace >= SAVESIZE_ADDITIONAL) {
    SmartTextEx(TTab[g_unk009cda90], x, (f32)(y + spacing * 0.5), 1.0f, scale,
                scale, scale, 0, 0, 0xff, 0, 0.45f, 2, 0, 0, MenuA);
  } else {
    SmartTextEx(TTab[g_unk009cda8c], x, (f32)(y + spacing * 0.5), 1.0f, scale,
                scale, scale, 0, MENUWARNR, MENUWARNG, MENUWARNB, 0.45f, 2, 0,
                0, MenuA);
  }
}
void FUN_004b1d00(f32 x, f32 y, i32 highlight, i32 slot);

// FUNCTION: LEGOBATMAN 0x004b2130
static void DrawSaveSlotsImpl(MENU *menu, f32 y) {
  f32 width = MenuSaveSlotsWidth;
  f32 step_y = MenuSaveSlotsStepY;
  f32 x = (f32)(0.0f - (MenuSaveSlotsWidth + MenuSaveSlotsWidth) * 0.5);
  y = (f32)(y + (f64)0.3f);
  for (i32 slot = 0; slot < 6; ++slot) {
    if (slot == 3) {
      x = (f32)(0.0f - (width + width) * 0.5);
      y = (f32)(y - (f64)0.35f);
    }
    FUN_004b1d00(x, y,
                 menu->selected_row == menu->first_row &&
                     menu->selected_column == slot,
                 slot);
    x += width;
    y += step_y;
  }
}

// FUNCTION: LEGOBATMAN 0x004b2230
void DrawSaveSlots(MENU *menu, f32 y) { DrawSaveSlotsImpl(menu, y); }

extern "C" int memcmp(const void *a, const void *b, unsigned int n);
void GameDrawMenuEntry(MENU *menu, char *text);

extern char **TTab;
extern i32 menu_flash;
extern f32 dme_sy;
// GLOBAL: LEGOBATMAN 0x009cd95c
extern i16 tAUDIOVOLUME;
// GLOBAL: LEGOBATMAN 0x009cd97c
extern i16 tMUSIC;
// GLOBAL: LEGOBATMAN 0x009cd8ac
extern i16 tON;
// GLOBAL: LEGOBATMAN 0x009cd8b0
extern i16 tOFF;
// GLOBAL: LEGOBATMAN 0x009cd8b8
extern i16 tACCEPT;
// GLOBAL: LEGOBATMAN 0x009cd8c0
extern i16 tBACK;
// GLOBAL: LEGOBATMAN 0x009cdab0
extern i16 tOPT_EXTRA;

struct OPTIONSSAVE_s {
  i32 field_0;
  u8 sfx_volume;    // 0x4
  u8 music_volume;  // 0x5
  u8 master_volume; // 0x6
  u8 music_enabled; // 0x7
  i32 field_8;
  i32 field_c;
};

i32 GetParentMenuID(void);
void legoSetMusicVolume(float v);
f32 GameGetMusicVolume(OPTIONSSAVE_s *options);

#define OPTIONSMUSICVOLUME004B2250(options)                                    \
  ((options)->music_enabled == 0                                               \
       ? 0.0f                                                                  \
       : GameGetMusicVolume((OPTIONSSAVE_s *)((char *)&TempOptions)))

// FUNCTION: LEGOBATMAN 0x004b2250
static __declspec(noinline) f32 Unk_004b2250(OPTIONSSAVE_s *options) {
  if (options->music_enabled == 0) {
    return 0.0f;
  }
  return GameGetMusicVolume((OPTIONSSAVE_s *)((char *)&TempOptions));
}

// Keeps Unk_004b2250 alive and static: it has no direct caller in the exe.
f32 Unk_InlineUser_004b2250(OPTIONSSAVE_s *options) {
  return Unk_004b2250(options);
}

// FUNCTION: LEGOBATMAN 0x004b2270
static f32 FUN_004b2270(OPTIONSSAVE_s *options) {
  f32 volume = OPTIONSMUSICVOLUME004B2250(options);
  legoSetMusicVolume(volume);
  return volume;
}

// Keeps FUN_004b2270 alive and static until its caller is in this file.
void Unk_InlineUser_004b2270(OPTIONSSAVE_s *a, OPTIONSSAVE_s *b, f32 *out) {
  out[0] = FUN_004b2270(a);
  out[1] = FUN_004b2270(b);
}

// from saga-pc legogame/menu.cpp
// FUNCTION: LEGOBATMAN 0x004b22b0
void FUN_004b22b0(void) {
  i32 parent = GetParentMenuID();
  if (parent == 2 || parent == 1) {
    *(OPTIONSSAVE_s *)((char *)&TempOptions) =
        *(OPTIONSSAVE_s *)((char *)Game_ + 4);
  }
}
struct CD3DCoreGrab;
// GLOBAL: LEGOBATMAN 0x009d08d0
extern CD3DCoreGrab g_d3dCoreGrab;

f32 SetSfxVolumeFromOptions0059f430(OPTIONSSAVE_s *options);
f32 SetMusicVolumeFromOptions0059f3c0(OPTIONSSAVE_s *options);
i32 GameAudio_GetSfxId(i32 sfx);
MENU *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused);
void BackupMenu(void);
extern "C" int memcmp(const void *a, const void *b, unsigned int n);

extern i32 pause_i_pad;
// GLOBAL: LEGOBATMAN 0x00960894
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
// GLOBAL: LEGOBATMAN 0x00aca8a8
extern LEVELDATA_s *TITLES_LDATA;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x0099e380
extern i32 MenuSFX;
// GLOBAL: LEGOBATMAN 0x00ad343c
extern i32 g_unk00ad343c;

#define WIDESCREEN004B2300                                                     \
  (g_PCSettings.widescreen == 3 ? g_d3dCoreGrab.aspect_mode2                   \
                                : g_PCSettings.widescreen)

// from saga-pc legogame/menu.cpp (MenuUpdateOptions)
// FUNCTION: LEGOBATMAN 0x004b2300
void FUN_004b2300(MENU *menu) {
  OPTIONSSAVE_s *options = (OPTIONSSAVE_s *)((char *)&TempOptions);

  SetSfxVolumeFromOptions0059f430(options);
  if (*(i32 *)(((char *)WORLD) + 0x12c) == (i32)TITLES_LDATA) {
    f64 volume = OPTIONSMUSICVOLUME004B2250(options);
    legoSetMusicVolume(volume);
  } else {
    SetMusicVolumeFromOptions0059f3c0(options);
  }

  g_unk0094106c -= FRAMETIME;
  if (g_unk0094106c <= 0.0f) {
    g_unk0094106c += 1.5;
    g_unk009cae50++;
    if (g_unk009cae50 == 1) {
      g_unk009cae50 = 0;
    }
  }

  if (menu->cancel_pressed != 0) {
    BackupMenu();
    MenuSFX = GameAudio_GetSfxId(0x44);
  } else if (menu->selected_item == 0) {
    menu->selected_item_column = options->master_volume;
    if (menu->left_pressed != 0 && options->master_volume > 0) {
      --options->master_volume;
    } else if (menu->right_pressed != 0 && options->master_volume < 10) {
      ++options->master_volume;
    }
  } else if (menu->selected_item == 1) {
    if (menu->confirm_pressed != 0) {
      options->music_enabled = options->music_enabled == 0;
      MenuSFX = GameAudio_GetSfxId(0x43);
    }
  } else if (menu->selected_item == 2) {
    if (menu->confirm_pressed != 0) {
      NewMenuBatte(0x17, 0, -1);
    }
  } else if (menu->selected_item == 3 && menu->confirm_pressed != 0) {
    NewMenuBatte(0x401, 0, -1);
  } else if (menu->selected_item == 4 && menu->confirm_pressed != 0) {
    NewMenuBatte(0x402, 0, -1);
  } else if (menu->selected_item == 5 && menu->confirm_pressed != 0) {
    i32 different = memcmp(options, (char *)Game_ + 4, sizeof(OPTIONSSAVE_s));
    i32 sound = GameAudio_GetSfxId(different == 0 ? 0x44 : 0x43);
    *(OPTIONSSAVE_s *)((char *)Game_ + 4) = *options;
    g_unk00ad343c = ((u8 *)options)[pause_i_pad] == 0;
    g_PCSettings.sfxvolume = options->sfx_volume;
    g_PCSettings.music_volume = options->music_volume;
    g_PCSettings.master_volume = options->master_volume;
    g_PCSettings.music_enabled = options->music_enabled != 0;
    g_PCSettings.FUN_00524330();
    BackupMenu();
    MenuSFX = sound;
  }

  ((char *)Game_)[0x10] = WIDESCREEN004B2300 != 0;
  ((char *)&TempOptions)[0xc] = WIDESCREEN004B2300 != 0;
}

// FUNCTION: LEGOBATMAN 0x004b2710
void MenuDrawOptions(MENU *menu) {
  char text[256];
  i32 changed;
  menu->item_scale = 1.0f;

  NuSPrintf(text, "%s: %i/%i", TTab[tAUDIOVOLUME], TempOptions.master_volume,
            10);
  dme_sy = menu->item_scale;
  GameDrawMenuEntry(menu, text);

  NuStrCpy(text, TTab[tMUSIC]);
  NuStrCat(text, ": ");
  NuStrCat(text, TempOptions.music_enabled != 0 ? TTab[tON] : TTab[tOFF]);
  dme_sy = menu->item_scale;
  GameDrawMenuEntry(menu, text);

  GameDrawMenuEntry(menu, TTab[tOPT_EXTRA]);
  if (g_pcStringsInit == 0) {
    PCInitStrings();
  }
  GameDrawMenuEntry(menu, (char *)g_pcStringTable[18]);
  if (g_pcStringsInit == 0) {
    PCInitStrings();
  }
  GameDrawMenuEntry(menu, (char *)g_pcStringTable[29]);

  changed = memcmp(((char *)&TempOptions), (char *)Game_ + 4, 16) != 0;
  if (menu->selected_row != menu->draw_item && changed && menu_flash != 0) {
    text[0] = '\0';
  } else if (changed) {
    NuStrCpy(text, TTab[tACCEPT]);
  } else {
    NuStrCpy(text, TTab[tBACK]);
  }
  dme_sy = menu->item_scale;
  GameDrawMenuEntry(menu, text);
}

struct Unk004b2a10CutObj {
  char pad0[0x88];
  u8 flags; // 0x88
  char pad89[0x90 - 0x89];
  f32 speed; // 0x90
  char pad94[4];
  f32 rate; // 0x98
};
struct CUTINFO_s {
  char pad0[4];
  Unk004b2a10CutObj *object; // 0x4
  char pad8[0x54 - 8];
  f32 speed; // 0x54
  f32 time;  // 0x58
  char pad5c[4];
  f32 frames; // 0x60
};
struct cutsys_s;
struct TIMER_s;
struct OPTIONSSAVE_s;
CUTINFO_s *CutScene_Find(cutsys_s *system, char *name);
void ResetTimer(TIMER_s *timer, f32 reset_time);
f32 GameGetMusicVolume(OPTIONSSAVE_s *options);
void legoSetMusicVolume(float v);
void MusicClearAll(void);
void FUN_0055acd0(void);
void FinishLoop(i32 frames);
struct Unk5a08a0Obj;
struct Unk5a0960Flag;
void FUN_005a0960(Unk5a08a0Obj *o, i32 same, Unk5a0960Flag *f, i32 flag);
i32 FUN_00674a00(const char *name, void *buffer, void **end, f32 frameTime,
                 i32 (*callback)(void), f32 volume, i32 flag);
void BackupMenu(void);
struct Unk004b2a10Trailer {
  char *name;
  i32 unk4;
};
struct Trailer004b01d0;
// GLOBAL: LEGOBATMAN 0x00936e80
extern Trailer004b01d0 g_unk00936e80[];
// GLOBAL: LEGOBATMAN 0x00a958bc
extern variptr_u characterbuffer_ptr;
// GLOBAL: LEGOBATMAN 0x00a958c0
extern variptr_u characterbuffer_end;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x00a95fe4
extern f32 g_unk00a95fe4;
// GLOBAL: LEGOBATMAN 0x00a28b4c
extern i32 g_unk00a28b4c;
// GLOBAL: LEGOBATMAN 0x00a28b50
extern i32 NOMUSIC;
// GLOBAL: LEGOBATMAN 0x00960894
extern WORLDINFO_s *WORLD;

void RestoreOptions(void);

// FUNCTION: LEGOBATMAN 0x004b2a00
void Unk_004b2a00(void) { RestoreOptions(); }

// FUNCTION: LEGOBATMAN 0x004b2a10
static i32 FUN_004b2a10(MENU *menu) {
  f32 music_volume;
  if (((char *)Game_)[0xb] == 0) {
    music_volume = 0.0f;
  } else {
    music_volume = GameGetMusicVolume((OPTIONSSAVE_s *)((char *)&TempOptions));
  }
  if (g_unk009cacc4 != 0) {
    if (g_unk009cacc4 == 1) {
      if (g_unk009cace4 > 0.0f) {
        g_unk009cace4 -= FRAMETIME;
      } else {
        g_unk009cadec += FRAMETIME * 2.0f;
        if (g_unk009cadec > 1.0f) {
          g_unk009cadec = 1.0f;
          g_unk009cacc4 = 0;
        }
      }
    } else if (g_unk009cace4 > 0.0f) {
      music_volume = 0.0f;
      g_unk009cace4 -= FRAMETIME;
      if (g_unk009cace4 <= 0.0f) {
        if (g_unk00a28b4c == 0) {
          music_man.StopAll(0);
          MusicClearAll();
          FUN_0055acd0();
        }
        FUN_00674a00(
            (const char *)(((Unk004b2a10Trailer *)g_unk00936e80)[g_unk009cae68]
                               .name),
            &characterbuffer_ptr, (void **)&characterbuffer_end, g_unk00a95fe4,
            0, (f32)(u8)((char *)Game_)[0xa] / 10.0f,
            (u8)((char *)Game_)[0x10]);
        FinishLoop(2);
        g_unk009cae68 = 0;
        ResetTimer(&GameTimer, 0.0f);
        CUTINFO_s *cut =
            CutScene_Find(*(cutsys_s **)(((char *)WORLD) + 0x2af0), "titles");
        if (cut != 0 && cut->object != 0 && (cut->object->flags & 2) != 0) {
          cut->object->speed = 1.0f;
          cut->speed = cut->object->speed;
          cut->time = 0.0f;
          cut->object->rate = cut->frames * g_unk00a95fe4;
        }
        menu->menu_time = 0.0f;
        menu->time_04 = 0.0f;
        if (GetMenuID() == 1) {
          BackupMenu();
        }
        g_unk009cadec = 0.0f;
        g_unk009cacc4 = 1;
        g_unk009cace4 = 0.5f;
        if (g_unk00a28b4c == 0 && NOMUSIC == 0) {
          music_man.StopAll(0);
          FUN_005a0960(*(Unk5a08a0Obj **)(((char *)WORLD) + 0x12c), 0,
                       (Unk5a0960Flag *)((char *)Game_ + 4), 0);
        }
      }
    } else if (g_unk009cacc4 == 2) {
      g_unk009cadec -= FRAMETIME * 2.0f;
      if (g_unk009cadec <= 0.0f) {
        g_unk009cadec = 0.0f;
        g_unk009cace4 = 0.1f;
      }
      music_volume *= g_unk009cadec;
    }
    legoSetMusicVolume(music_volume);
    return 1;
  }
  legoSetMusicVolume(music_volume);
  return 0;
}

struct Unk004b2d90Opts {
  char pad0[0xc];
  u8 flag; // 0xc
};
// GLOBAL: LEGOBATMAN 0x00ab0578
extern OPTIONSSAVE_s *Game_OptionsSave;
struct GIZMOBLOWUP_s;
// GLOBAL: LEGOBATMAN 0x009ca23c
extern GIZMOBLOWUP_s *g_unk009ca23c[9];
// GLOBAL: LEGOBATMAN 0x009ca260
extern f32 g_unk009ca260;
// GLOBAL: LEGOBATMAN 0x009cd85c
extern i16 g_unk009cd85c;

// FUNCTION: LEGOBATMAN 0x004b2d90
static void FUN_004b2d90(void) {
  f32 v[3]; // v[2] pulse, v[0] and v[1] the two screen offsets
  v[2] =
      NuSinApprox((i32)(NuFmod(g_unk00a95ff0.time_elapsed_mod_seconds, 0.25f) *
                        4.0 * 65536.0)) *
          0.25 +
      0.75;
  v[0] = ((Unk004b2d90Opts *)Game_OptionsSave != 0 &&
          ((Unk004b2d90Opts *)Game_OptionsSave)->flag != 0)
             ? g_unk009cae70
             : g_unk009cae6c;
  v[1] = ((Unk004b2d90Opts *)Game_OptionsSave != 0 &&
          ((Unk004b2d90Opts *)Game_OptionsSave)->flag != 0)
             ? g_unk00941078
             : g_unk00941074;
  SmartTextEx(TTab[g_unk009cd85c], v[1], v[0], 1.0f, 0.6f, 0.6f, 0.6f, 0, 0xff,
              0xff, 0xff, 1.0f, 1, 0, 0,
              (i32)(g_unk009cadec * 128.0 * v[2] * (*(f32 *)&g_unk009ca23c[8]) *
                    g_unk009ca260));
}

// from saga-pc legogame/menu.cpp
// FUNCTION: LEGOBATMAN 0x004b2ee0
void MenuEnterNewGame(MENU *menu) {
  if (MenuLoadOccurred == 0 && startnewgame_initiated == 0 &&
      startnewgame == 0) {
    saveload_autosave = -1;
  }
}

// GLOBAL: LEGOBATMAN 0x00aca89c
extern LEVELDATA *NewLData;
// GLOBAL: LEGOBATMAN 0x00aca8b0
extern LEVELDATA *g_unk00aca8b0;
// GLOBAL: LEGOBATMAN 0x00ab398c
extern i32 UsePlayerList;
struct SUPERCOUNTER;
// GLOBAL: LEGOBATMAN 0x00ab096c
extern SUPERCOUNTER *g_unk00ab096c;
// GLOBAL: LEGOBATMAN 0x0095f724
extern u32 g_unk0095f724;
// GLOBAL: LEGOBATMAN 0x0095f738
extern u32 GAMEPAD_TOGGLELEFT;
// GLOBAL: LEGOBATMAN 0x0095f73c
extern u32 g_unk0095f73c;
// GLOBAL: LEGOBATMAN 0x0095f740
extern u32 g_unk0095f740;
// GLOBAL: LEGOBATMAN 0x0095f744
extern u32 g_unk0095f744;
// GLOBAL: LEGOBATMAN 0x0095f748
extern u32 g_unk0095f748;
// GLOBAL: LEGOBATMAN 0x0095f74c
extern u32 g_unk0095f74c;
// GLOBAL: LEGOBATMAN 0x00960310
extern i32 g_unk00960310;
// GLOBAL: LEGOBATMAN 0x00ab0950
extern i32 GAMEDEMO;
void SuperCounters_SetFromSave(char *obj, u16 *mask, i32 n);
f32 SetSfxVolumeFromOptions0059f430(OPTIONSSAVE_s *options);
void Unk_005d5050();
void FUN_00434120(void);
void FUN_0060f830();
void NuVideoSetBrightness(float value);
void NuPadSetStatus(int slot, int state);
i32 GameAudio_GetSfxId(i32 sfx);
MENU *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused);

// from saga-pc legogame/menu.cpp
// FUNCTION: LEGOBATMAN 0x004b2f10
void FUN_004b2f10(MENU *menu) {
  if (MenuLoadOccurred != 0) {
    MenuLoadOccurred = 0;
    (*(i32 *)&NewLData) = (i32)g_unk00aca8b0;
    UsePlayerList = 2;
    SetSfxVolumeFromOptions0059f430((OPTIONSSAVE_s *)((char *)Game_ + 4));
    f32 volume =
        OPTIONSMUSICVOLUME004B2250((OPTIONSSAVE_s *)((char *)Game_ + 4));
    legoSetMusicVolume(volume);
    Unk_005d5050();
    g_unk009cadec = 0.0f;
    if ((u8)((char *)Game_)[0x11] > 20) {
      ((char *)Game_)[0x11] = 10;
    }
    f32 brightness = (f32)((u8)((char *)Game_)[0x11] / 10.0);
    NuVideoSetBrightness(((f32)((u8)((char *)Game_)[0x11] / 10.0)));
    SuperCounters_SetFromSave((char *)g_unk00ab096c,
                              (u16 *)((char *)Game_ + 0x7e10), 1);
    return;
  }
  if (FUN_004b2a10(menu)) {
    return;
  }
  if (menu->time_04 >= 30.0) {
    g_unk009cacc4 = 2;
    return;
  }
  if (GameTimer.time_elapsed < 4.0f) {
    return;
  }

  for (i32 player = 0; player < 2; ++player) {
    if ((GamePad[player].buttons_held & g_unk0095f724) != 0) {
      NuPadSetStatus(GamePad[player].bound_pad->device, 1);
    }
    if (GamePad[player].input_ready == 0 ||
        (GamePad[player].bound_pad->flags & 4) == 0) {
      PlayerProgress[player].active = 0;
    } else if ((GamePad[player].buttons_held &
                (g_unk0095f740 | g_unk0095f744 | g_unk0095f748 | g_unk0095f74c |
                 g_unk0095f724 | g_unk0095f728 | g_unk0095f72c | g_unk0095f730 |
                 g_unk0095f734 | GAMEPAD_TOGGLELEFT | g_unk0095f73c)) != 0 ||
               (GamePad[player].left_held & (g_unk0095f740 | g_unk0095f744 |
                                             g_unk0095f748 | g_unk0095f74c)) !=
                   0) {
      PlayerProgress[player].active = 1;
    }
  }
  startnewgame = 0;
  if (startnewgame_initiated != 0) {
    startnewgame = 1;
    startnewgame_initiated = 0;
  }
  if (menu->confirm_pressed != 0 && startnewgame == 0) {
    MenuSFX = GameAudio_GetSfxId(0x43);
    i32 index = 1;
    if (menu->selected_item == 0) {
      if (GAMEDEMO == 0) {
        NewMenuBatte(0x3fe, -1, -1);
        startnewgame_initiated = 1;
      } else {
        startnewgame = 1;
      }
    } else {
      if (GAMEDEMO == 0) {
        if (menu->selected_item == index++) {
          NewMenuBatte(0x3f4, -1, -1);
          goto done;
        }
        if (g_unk00941070 != -1) {
          if (menu->selected_item == index++) {
            g_unk009cae68 = g_unk00941070;
            g_unk009cacc4 = 2;
            goto done;
          }
        }
      }
      if (menu->selected_item == index) {
        NewMenuBatte(4, -1, -1);
      } else if (menu->selected_item == ++index) {
        if (GAMEDEMO != 0 && g_unk00960310 != 0) {
          GAMEDEMO = 2;
        } else {
          NewMenuBatte(0x405, -1, -1);
        }
      }
    }
  }
done:
  if (startnewgame != 0) {
    startnewgame = 0;
    FUN_00434120();
    FUN_0060f830();
    UsePlayerList = 2;
  }
}
// GLOBAL: LEGOBATMAN 0x00ad11c4
extern i32 EPISODECOUNT;
struct Unk00ad11c0 {
  i32 unk00;
  i16 area; // 0x4
  char pad06[0x24 - 6];
  i16 area_24; // 0x24
  char pad26[0x66 - 0x26];
  i16 area_66; // 0x66
  char pad68[0xa4 - 0x68];
  i16 area_a4; // 0xa4
};
struct EDATA_s;
// GLOBAL: LEGOBATMAN 0x00ad11c0
extern EDATA_s *EDataList;
struct Unk00aca554Area {
  char pad0[0x78];
  i16 name; // 0x78
  char pad7a[0xbc - 0x7a];
};
// GLOBAL: LEGOBATMAN 0x00aca554
struct AREADATA_s;
extern AREADATA_s *ADataList;
extern "C" {
// GLOBAL: LEGOBATMAN 0x009cd858
extern i16 g_unk009cd858;
}
extern "C" {
// GLOBAL: LEGOBATMAN 0x009cd938
extern i16 g_unk009cd938;
}
extern "C" {
// GLOBAL: LEGOBATMAN 0x009cda98
extern i16 g_unk009cda98;
}
extern "C" {
// GLOBAL: LEGOBATMAN 0x009cd884
extern i16 g_unk009cd884;
}

void _DrawMenuEntryEx(MENU *menu, char *text, u8 alpha);

// FUNCTION: LEGOBATMAN 0x004b32d0
void FUN_004b32d0(MENU *menu) {
  i32 menu_alpha = (i32)((f32)MenuA * g_unk009cadec);
  if (MenuLoadOccurred != 0 || g_unk009cae54 != 0) {
    return;
  }
  f32 title_alpha;
  if (GameTimer.time_elapsed < 3.5) {
    title_alpha = 0.0f;
  } else if (GameTimer.time_elapsed < 4.0f) {
    title_alpha =
        NuSinApprox((i32)((GameTimer.time_elapsed - 3.5) * 16384.0 * 2.0));
  } else {
    title_alpha = 1.0f;
  }
  menu->draw_y = g_unk00941054 - menu->centre_offset;
  i32 alpha = (i32)((f32)menu_alpha * title_alpha);
  _DrawMenuEntryEx(
      menu,
      TTab[GAMEDEMO != 0 && EPISODECOUNT > 0
               ? (i32)((Unk00aca554Area *)
                           ADataList)[((Unk00ad11c0 *)EDataList)->area]
                     .name
               : (i32)g_unk009cd858],
      alpha);
  if (GAMEDEMO == 0) {
    _DrawMenuEntryEx(menu, TTab[g_unk009cd938], alpha);
  }
  if (GAMEDEMO == 0 && g_unk00941070 != -1) {
    _DrawMenuEntryEx(menu, TTab[g_unk009cda98], alpha);
  }
  _DrawMenuEntryEx(menu, TTab[g_unk009cd884], alpha);
  if (g_pcStringsInit == 0) {
    PCInitStrings();
  }
  _DrawMenuEntryEx(menu, (char *)g_pcStringTable[1], alpha);
  if (GAMEDEMO != 0) {
    FUN_004b2d90();
  }
}

extern "C" void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                       f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                       u8 green, u8 blue);

extern i32 menu_flash;

void Text_MakeScore(u32 score, char *text);

void BackupMenu(void);

void NuPadMapPlayerToPort(int player, int port);

void ResumeGame(i32 play_sound);

extern i8 DropInPendingPlayer;

struct Unk004b3560Player {
  char pad0[0x1f8];
  u32 flags_1f8; // 0x1f8
  u32 flags_1fc; // 0x1fc
  char pad200[0x112c - 0x200];
  GAMEPAD_s *pad; // 0x112c
};
typedef struct LANGUAGEDATA_s {
  i32 language;
  char *name;
} LANGUAGEDATA;
extern LANGUAGEDATA *Text_LanguageList;
extern i32 LANGUAGECOUNT;
void Text_SetLanguage(i32 language, i32 unused);
void BackupMenu(void);

// from saga-pc legogame/menu.cpp
// FUNCTION: LEGOBATMAN 0x004b34d0
static void FUN_004b34d0(MENU *menu) {
  if (menu->confirm_pressed || menu->time_04 >= 10.0f) {
    Text_SetLanguage(Text_LanguageList[menu->selected_item].language, 1);
    BackupMenu();
  }
}

// from saga-pc legogame/menu.cpp
// FUNCTION: LEGOBATMAN 0x004b3520
static void MenuDrawSelectLanguage(MENU *menu) {
  for (i32 i = 0; i < LANGUAGECOUNT; ++i) {
    GameDrawMenuEntry(menu, Text_LanguageList[i].name);
  }
}

// GLOBAL: LEGOBATMAN 0x0099e384
extern i32 g_unk0099e384;
struct GAMEMENU_s;
// GLOBAL: LEGOBATMAN 0x00ad69d0
extern GAMEMENU_s GameMenu[10];
// GLOBAL: LEGOBATMAN 0x009cae30
extern "C" {}
// GLOBAL: LEGOBATMAN 0x00ab093c
extern i32 Paused;
// GLOBAL: LEGOBATMAN 0x00ab0940
extern i32 NetPaused;
// GLOBAL: LEGOBATMAN 0x00960308
extern i32 pause_i_pad;

// GLOBAL: LEGOBATMAN 0x00aca8c0
extern LEVELDATA_s *CREDITS_LDATA;
// GLOBAL: LEGOBATMAN 0x00ab3960
struct GameObject_s;
extern GameObject_s *Player[8];
// GLOBAL: LEGOBATMAN 0x00a97ba8
extern i32 readpads_always;
// GLOBAL: LEGOBATMAN 0x009cabf4
extern i32 editor_active;
// GLOBAL: LEGOBATMAN 0x00936284
extern i32 g_unk00936284;
// GLOBAL: LEGOBATMAN 0x00ad341c
extern i32 saveload_status;
// GLOBAL: LEGOBATMAN 0x009c5a10
extern i32 NewMode;
// GLOBAL: LEGOBATMAN 0x0095f754
extern u32 g_unk0095f754;
// GLOBAL: LEGOBATMAN 0x0095f778
extern u32 g_unk0095f778;
// GLOBAL: LEGOBATMAN 0x0095f77c
extern u32 g_unk0095f77c;
// GLOBAL: LEGOBATMAN 0x00acafd0
extern i32 g_unk00acafd0;
// GLOBAL: LEGOBATMAN 0x00aca570
extern i32 g_unk00aca570;
static void FUN_004b1c60();
i32 Unk_00499190();
extern "C" void TextInputSetKeyboardOverride(i32 value);
void PcInput_SetCtrlStringPlayer(signed char v);
void loadsaveCallEachFrame(void);
void ResumeGame(i32 play_sound);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
i32 FUN_006bfaf0(u32 held, u32 pressed, u32 alternate_held,
                 u32 alternate_pressed, f32 frametime, u32 select, u32 cancel,
                 u32 start, u32 back);

// FUNCTION: LEGOBATMAN 0x004b3560
void FUN_004b3560(GAMEPAD_s *pad, i32 check_buttons) {
  MENU *menu;
  i32 menu_id = GetMenuID();
  i32 menu_active;
  i32 both_pads;
  i32 second_active;
  i32 first_active;
  i32 previous_item;
  i32 previous_column;
  i32 result;
  i32 previous_menu;
  i32 widescreen;
  if (check_buttons != 0 && ((char *)WORLD) != 0) {
    FUN_004b1c60();
  }
  menu_active = GetMenuID() != -1;
  if (((char *)WORLD) != 0 &&
      (*(u32 *)(*(char **)(((char *)WORLD) + 0x12c) + 0x64) & 0x400) != 0) {
    menu_active = 1;
  }
  if (Unk_00499190() == 0 && menu_active != 0) {
    if (g_unk009caf28 == 0) {
      TextInputSetKeyboardOverride(1);
      g_unk009caf28 = 1;
    }
  } else if (g_unk009caf28 != 0) {
    PcInput_SetCtrlStringPlayer(-1);
    TextInputSetKeyboardOverride(0);
    g_unk009caf28 = 0;
    g_unk009cae30 = 0;
  }
  menu = (MENU *)(((char *)GameMenu) + g_unk0099e384 * 0xe0);
  previous_menu = menu->menu;
  both_pads = 0;
  if ((Paused != 0 || NetPaused != 0) && pause_i_pad != -1) {
    pad = &GamePad[pause_i_pad];
  } else if (((char *)WORLD) == 0) {
    both_pads = 1;
  } else if (menu_id != -1 &&
             *(i32 *)(((char *)WORLD) + 0x12c) == (i32)TITLES_LDATA) {
    both_pads = 0;
  } else if ((menu_id == 0x14 && PlayerProgress[0].active != 0 &&
              PlayerProgress[1].active != 0) ||
             (((Unk004b3560Player *)Player[0]) != 0 &&
              (((Unk004b3560Player *)Player[0])->flags_1fc & 0x80) != 0 &&
              ((Unk004b3560Player *)Player[1]) != 0 &&
              (((Unk004b3560Player *)Player[1])->flags_1fc & 0x80) != 0)) {
    both_pads = 1;
  } else if (pad == &GamePad[0]) {
    if (*(i32 *)(((char *)WORLD) + 0x12c) == (i32)CREDITS_LDATA) {
      first_active = PlayerProgress[0].active;
      second_active = PlayerProgress[1].active;
      if (second_active != 0 && first_active == 0) {
        pad = &GamePad[1];
      }
    } else if (((Unk004b3560Player *)Player[0]) != 0 &&
               ((Unk004b3560Player *)Player[1]) != 0) {
      first_active = (((Unk004b3560Player *)Player[0])->flags_1fc >> 7) & 1;
      second_active = (((Unk004b3560Player *)Player[1])->flags_1fc >> 7) & 1;
      if ((((Unk004b3560Player *)Player[0])->flags_1f8 & 0x40000) != 0) {
        first_active = 0;
      }
      if ((((Unk004b3560Player *)Player[1])->flags_1f8 & 0x40000) != 0) {
        second_active = 0;
      }
      if (second_active != 0 && first_active == 0) {
        pad = ((Unk004b3560Player *)Player[1])->pad;
      }
    } else {
      first_active = 0;
      second_active = 0;
    }
    if (first_active == 0 && second_active == 0) {
      both_pads = 1;
      readpads_always = 1;
    }
  }
  if (editor_active == 0) {
    widescreen = (u8)((char *)Game_)[0x10];
    if (g_unk00936284 >= 0 && saveload_status != 1) {
      loadsaveCallEachFrame();
      if (saveload_status == 1) {
        ((char *)Game_)[5] = g_unk00936284 == 0;
        ((char *)Game_)[4] = ((char *)Game_)[5];
      }
    } else {
      loadsaveCallEachFrame();
    }
    ((char *)Game_)[0x10] = widescreen;
  }
  if (!(FadeSys.fade > 0.0f) && NewMode == 0 && (*(i32 *)&NewLData) == 0 &&
      editor_active == 0) {
    u32 held;
    u32 pressed;
    u32 alternate_held;
    u32 alternate_pressed;
    if (menu_id == 1 && GameTimer.time_elapsed < 4.0f) {
      pressed = 0;
      held = 0;
      alternate_pressed = 0;
      alternate_held = 0;
    } else if (both_pads != 0) {
      held = GamePad[0].buttons_held | GamePad[1].buttons_held;
      pressed = GamePad[0].buttons_pressed | GamePad[1].buttons_pressed;
      alternate_held = GamePad[0].left_held | GamePad[1].left_held;
      alternate_pressed = GamePad[0].left_pressed | GamePad[1].left_pressed;
    } else {
      GAMEPAD_s *input = pad;
      held = input->buttons_held;
      pressed = input->buttons_pressed;
      alternate_held = input->left_held;
      alternate_pressed = input->left_pressed;
    }
    previous_item = menu->selected_item;
    previous_column = menu->selected_item_column;
    result = FUN_006bfaf0(held, pressed, alternate_held, alternate_pressed,
                          FRAMETIME, g_unk0095f778, g_unk0095f77c,
                          g_unk0095f724, g_unk0095f754);
    if (MenuSFX == -1 && menu->selected_item != -1 &&
        menu->selected_item_column != -1 && previous_item != -1 &&
        previous_column != -1 &&
        (menu->selected_item != previous_item ||
         menu->selected_item_column != previous_column) &&
        GetMenuID() == menu_id) {
      GameAudio_PlaySfx(0x42, 0, 0, 0);
    }
    if (result == 1 && Paused != 0) {
      ResumeGame(1);
    }
  }
  if (previous_menu != -1 && (*(i32 *)&NewLData) != 0 && g_unk00acafd0 == 0) {
    g_unk00aca570 = 1;
  }
}

void PcControlInit(i32 a, i32 b, i32 c, u8 d);

// FUNCTION: LEGOBATMAN 0x004b3a40
void FUN_004b3a40(MENU *) {
  GameAudio_PlaySfx(0x43, 0, 0, 0);
  PcControlInit(2, -1, -1, 0);
}

extern i8 DropInConfigurationPlayer;

i32 PcControlUpdate(struct FRAME_PAD *, struct FRAME_PAD *, f32);

extern f32 FRAMETIME;

void PcControlDraw(void);

// FUNCTION: LEGOBATMAN 0x004b3a70
void Unk_004b3a70(void) { PcControlDraw(); }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legogame/menu.cpp
// FUNCTION: LEGOBATMAN 0x004b3a80
void MenuUpdateControlSetup(MENU *) {
  i32 result = PcControlUpdate(Game_NuPad[0], Game_NuPad[1], FRAMETIME);
  if (DropInConfigurationPlayer >= 0) {
    if (result == 3) {
      DropInPendingPlayer = DropInConfigurationPlayer;
      DropInConfigurationPlayer = -1;
      ResumeGame(0);
    } else if (result == 2) {
      NuPadMapPlayerToPort(DropInConfigurationPlayer, -1);
      DropInConfigurationPlayer = -1;
      ResumeGame(0);
    }
  } else if (!result) {
    BackupMenu();
  }
}

// FUNCTION: LEGOBATMAN 0x004b3b20
void FUN_004b3b20(MENU *) {
  GameAudio_PlaySfx(0x43, 0, 0, 0);
  PcControlInit(1, -1, -1, 1);
}
extern i32 UsePlayerList;
void FUN_00434120();
void FUN_0060f830();

// FUNCTION: LEGOBATMAN 0x004b3b50
void FUN_004b3b50(MENU *) {
  if (!PcControlUpdate(Game_NuPad[0], Game_NuPad[1], FRAMETIME)) {
    BackupMenu();
    if (g_unk009cae43) {
      g_unk009cae43 = 0;
    } else {
      FUN_00434120();
      FUN_0060f830();
      UsePlayerList = 2;
    }
  }
}

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

// FUNCTION: LEGOBATMAN 0x004b3bb0
void MenuPlayBonusSfx(void) {
  GameAudio_PlaySfx(0x43, 0, 0, 0);
  PcControlInit(1, -1, -1, 0);
}

struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
// GLOBAL: LEGOBATMAN 0x00aca840
extern f32 LevTime[16];
// GLOBAL: LEGOBATMAN 0x00aca82c
extern u8 LevLock[16];
extern f32 DrawCoinTotalTime;

extern const f32 g_unk_00851108;
extern const f32 g_unk_00851120;
i32 FUN_004e5ae0(struct ShopArg *a);
void ReCalculateCompletionPoints(void);
class InteractiveDisplay;
struct InteractiveDisplayManager {
  static InteractiveDisplay *IsDisplayOfClassInteractiveMode(char const *name);
};
void MenuRememberCursor(menu_s *menu);
void MenuReset(void);
void Hint_Reset(void);
extern i32 saveload_savepresent;
i32 PcInput_ScanForAnyInput(u32 mask, u8 flags, i32 *out1, i32 *out2,
                            i32 check);
MENU *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused);
void PcInput_SetCtrlStringPlayer(signed char v);
extern "C" i32 PcInput_RemapVirtualKeyboard(i32 port, i32 slot);
void PcInput_SelectConfiguration(i32 a, i32 b, i32 c);
void NuPadUpdatePads(void);

i32 PcControlUpdate(struct FRAME_PAD *first, struct FRAME_PAD *second,
                    f32 elapsed);
// GLOBAL: LEGOBATMAN 0x00a96384
extern FRAME_PAD **Game_NuPad;

// from saga-pc legogame/menu.cpp
// FUNCTION: LEGOBATMAN 0x004b3be0
void FUN_004b3be0(MENU *unused0) {
  i32 result = PcControlUpdate(Game_NuPad[0], Game_NuPad[1], FRAMETIME);
  if (result == 2) {
    BackupMenu();
  } else if (result == 3) {
    BackupMenu();
    NewMenuBatte(1, saveload_savepresent != 0, -1);
  }
}

// FUNCTION: LEGOBATMAN 0x004b3c40
void Unk_004b3c40(void) {}

// FUNCTION: LEGOBATMAN 0x004b3c50
static void Unk_004b3c50(void) {}

// FUNCTION: LEGOBATMAN 0x004b3c60
static void FUN_004b3c60(MENU *menu) {
  i32 kind;
  i32 value;
  if (FUN_004b2a10(menu)) {
    return;
  }
  if (menu->menu_time >= 30.0) {
    g_unk009cacc4 = 2;
    return;
  }
  if (!(GameTimer.time_elapsed >= 3.0f)) {
    return;
  }
  PcInput_SetCtrlStringPlayer(0);
  i32 port = PcInput_ScanForAnyInput(0, 26, &kind, &value, 1);
  if (port < 0) {
    return;
  }
  port = PcInput_RemapVirtualKeyboard(port, 0);
  NuPadMapPlayerToPort(0, port);
  NuPadUpdatePads();
  PcInput_SetCtrlStringPlayer(0);
  if (((char (*)(i32, i32, i32))PcInput_SelectConfiguration)(port, 0, -1)) {
    NewMenuBatte(1, saveload_savepresent != 0, -1);
    GameAudio_PlaySfx(0x43, 0, 0, 0);
  } else {
    NewMenuBatte(0x18, 0, -1);
    GameAudio_PlaySfx(0x43, 0, 0, 0);
  }
}

extern i32 Players_BothActive(void);
struct MISSIONDATA_s;
struct MISSIONSYS_s;
extern MISSIONDATA_s *Mission_Active(MISSIONSYS_s *ms);

void FUN_00499f20(i32 unused, i32 *a, i32 *b);
extern "C" {
// GLOBAL: LEGOBATMAN 0x009cd894
extern i16 g_unk009cd894;
}
extern "C" {
// GLOBAL: LEGOBATMAN 0x009cd8d0
extern i16 g_unk009cd8d0;
}
extern "C" {
// GLOBAL: LEGOBATMAN 0x009cd928
extern i16 g_unk009cd928;
}
extern "C" {
// GLOBAL: LEGOBATMAN 0x009cd86c
extern i16 g_unk009cd86c;
}
extern "C" i16 g_unk009cd884;
extern i16 g_unk009cd948;
// GLOBAL: LEGOBATMAN 0x00ab084c
extern i32 ChallengeMode;
// GLOBAL: LEGOBATMAN 0x00ab0898
extern i32 SuperStory;

extern "C" i32 MenuA;
// GLOBAL: LEGOBATMAN 0x00ad6970
extern u8 dme_b;
// GLOBAL: LEGOBATMAN 0x00ad6971
extern u8 dme_r;
// GLOBAL: LEGOBATMAN 0x00ad6972
extern u8 dme_g;
struct WorldView {
  char pad0[0x12c];
  char *p12c;
  char *p130;
};
#define WORLD_V ((WorldView *)WORLD)
// GLOBAL: LEGOBATMAN 0x0099e4a8
extern unsigned short *g_txt_GEN_PCPRESSSTARTFE;

// FUNCTION: LEGOBATMAN 0x004b3d60
static void FUN_004b3d60(MENU *menu) {
  if (GameTimer.time_elapsed >= 3.0f &&
      GameTimer.time_elapsed_mod_seconds < 0.666f) {
    f32 y = (Unk004b2d90Opts *)Game_OptionsSave != 0 &&
                    ((Unk004b2d90Opts *)Game_OptionsSave)->flag != 0
                ? g_unk00941080
                : g_unk0094107c;
    SmartTextEx((char *)g_txt_GEN_PCPRESSSTARTFE, 0.0f, y, 1.0f, MenuTextScale,
                MenuTextScale, MenuTextScale, 0, 255, 255, 255, 1.7f, 1, 0, 0,
                (i32)((f32)MenuA * g_unk009cadec));
  }
  if (GAMEDEMO != 0 && GameTimer.time_elapsed >= 3.0f) {
    FUN_004b2d90();
  }
}

struct Unk004b3e80Player {
  char pad0[0x112c];
  GAMEPAD_s *pad; // 0x112c
  char pad1130[0x1410 - 0x1130];
  u32 flags_1410; // 0x1410
};
// GLOBAL: LEGOBATMAN 0x00ab3960
struct GameObject_s;
void FUN_0042e280(i32 player, i32 resume, i32 quiet, i32 unused);
struct WORLDINFO_s;
struct LEVELDATA_s;
LEVELDATA_s *CanSaveAndExit(WORLDINFO_s *world);
i32 GameAudio_GetSfxId(i32 sfx);

// from saga-pc legogame/menu.cpp (MenuUpdatePauseMain)
// FUNCTION: LEGOBATMAN 0x004b3e80
static void FUN_004b3e80(MENU *menu) {
  if (!menu->confirm_pressed) {
    return;
  }
  i32 both = Players_BothActive();
  if (g_unk009cae30) {
    both = 0;
  }
  MenuSFX = GameAudio_GetSfxId(0x43);
  i32 item = menu->selected_item;
  if (item == 0) {
    ResumeGame(1);
    return;
  }
  i32 next = 2;
  if (item == 1) {
    NewMenuBatte(4, -1, -1);
    return;
  }
  if (!GAMEDEMO) {
    next = 3;
    if (item == 2) {
      if (SuperStory || ChallengeMode || Mission_Active(0)) {
        GameAudio_PlaySfx(0x45, 0, 0, 0);
      } else {
        NewMenuBatte(5, -1, -1);
      }
      return;
    }
  }
  if (both) {
    i32 drop_item = next++;
    if (item == drop_item) {
      i32 player = -1;
      for (i32 i = 0; i < 8; ++i) {
        if (((Unk004b3e80Player *)Player[i]) &&
            ((Unk004b3e80Player *)Player[i])->pad == &GamePad[pause_i_pad]) {
          player = i;
        }
        if ((Unk004b3e80Player *)Player[i]) {
          ((Unk004b3e80Player *)Player[i])->flags_1410 &= ~0x2000000u;
        }
      }
      if (player != -1) {
        FUN_0042e280(player, 1, 0, 0);
      }
      return;
    }
  }
  if (item == next) {
    NewMenuBatte(6, CanSaveAndExit((WORLDINFO_s *)WORLD) != 0 ? 2 : 1, -1);
  }
}

// FUNCTION: LEGOBATMAN 0x004b40f0
static void FUN_004b40f0(MENU *menu) {
  i32 both = Players_BothActive();
  if (g_unk009cae30 != 0) {
    both = 0;
  }
  dme_r = 0;
  dme_g = 0xff;
  dme_b = 0x3f;
  GameDrawMenuEntry(menu, TTab[g_unk009cd86c]);
  GameDrawMenuEntry(menu, TTab[g_unk009cd884]);
  if (GAMEDEMO == 0) {
    if (SuperStory == 0 && ChallengeMode == 0 && Mission_Active(0) == 0) {
      GameDrawMenuEntry(menu, TTab[g_unk009cd948]);
    } else {
      _DrawMenuEntryEx(menu, TTab[g_unk009cd948], (u8)(i32)(MenuA * 0.5));
    }
  }
  if (both) {
    GameDrawMenuEntry(menu, TTab[g_unk009cd8d0]);
  }
  char *last_entry;
  if ((*(u32 *)(WORLD_V->p12c + 0x64) & 0x1000000) == 0) {
    if (GAMEDEMO != 0) {
      last_entry = TTab[g_unk009cd928];
    } else {
      i32 idx;
      FUN_00499f20((i32)WORLD_V->p130, (i32 *)&idx, 0);
      last_entry = TTab[idx];
    }
  } else {
    last_entry = TTab[g_unk009cd894];
  }
  GameDrawMenuEntry(menu, last_entry);
}

struct WORLDINFO_s;
void Door_Reset();
void Players_InitPositions(WORLDINFO_s *world);
void NewGameMode();
i32 GameAudio_GetSfxId(i32 sfx);
void Whippers_RestartSfxUnk006058c0(WORLDINFO_s *world);
// GLOBAL: LEGOBATMAN 0x00ab089c
extern u32 ResetBits;
// GLOBAL: LEGOBATMAN 0x009c5a58
extern i32 g_unk009c5a58;

// FUNCTION: LEGOBATMAN 0x004b42e0
static void FUN_004b42e0(MENU *menu) {
  if (menu->confirm_pressed != 0) {
    if (menu->selected_item == 0) {
      Door_Reset();
      Players_InitPositions((WORLDINFO_s *)WORLD);
      NewGameMode();
      ResetBits |= 0x21;
      g_unk009c5a58 = 1;
      MenuSFX = GameAudio_GetSfxId(0x43);
      Whippers_RestartSfxUnk006058c0((WORLDINFO_s *)WORLD);
    } else {
      BackupMenu();
      MenuSFX = GameAudio_GetSfxId(0x44);
    }
  } else if (menu->cancel_pressed != 0) {
    BackupMenu();
    MenuSFX = GameAudio_GetSfxId(0x44);
  }
}

// GLOBAL: LEGOBATMAN 0x009cd874
extern i16 g_unk009cd874;
// GLOBAL: LEGOBATMAN 0x009cd898
extern i16 g_unk009cd898;
// GLOBAL: LEGOBATMAN 0x009cd8a8
extern i16 g_unk009cd8a8;
// GLOBAL: LEGOBATMAN 0x00ad72c8
extern i32 MenuStopDraw;

// FUNCTION: LEGOBATMAN 0x004b4370
static void MenuDrawPauseRestart(MENU *menu) {
  if (MenuStopDraw == 0) {
    SmartTextEx(TTab[g_unk009cd874], PauseMenus_X,
                (f32)(menu->draw_y - MENUDY * 1.5), 1.0f, MenuTextScale,
                MenuTextScale, MenuTextScale, PauseMenus_Align,
                g_unk00941058[0], g_unk00941058[1], g_unk009cae40[0], 1.7f, 1,
                0, 0, MenuA);
  }
  GameDrawMenuEntry(menu, TTab[g_unk009cd898]);
  GameDrawMenuEntry(menu, TTab[g_unk009cd8a8]);
}

struct LEVELDATA_s;
struct WORLDINFO_s;
LEVELDATA_s *CanSaveAndExit(WORLDINFO_s *world);

// GLOBAL: LEGOBATMAN 0x00ad1178
extern i32 Arcade;
// GLOBAL: LEGOBATMAN 0x00ad1168
extern i32 g_unk00ad1168[2];
// GLOBAL: LEGOBATMAN 0x00ad3444
extern i32 memcard_autosave_blocked;
extern i32 pause_i_pad;
struct HubArcadeEntry {
  i16 *text;
  i8 index;
  u8 count;
};
// GLOBAL: LEGOBATMAN 0x0093f544
extern HubArcadeEntry HubArcadeEntries[5];
// GLOBAL: LEGOBATMAN 0x0093f4dc
extern i32 HubArcadePointGoals[];
// GLOBAL: LEGOBATMAN 0x009cd92c
extern i16 g_unk009cd92c;
// GLOBAL: LEGOBATMAN 0x009cd954
extern i16 g_unk009cd954;
// GLOBAL: LEGOBATMAN 0x009cd958
extern i16 g_unk009cd958;
// GLOBAL: LEGOBATMAN 0x009cd880
extern i16 g_unk009cd880;
// GLOBAL: LEGOBATMAN 0x009cd7c0
extern i16 g_unk009cd7c0;
// GLOBAL: LEGOBATMAN 0x009cd7fc
extern i16 g_unk009cd7fc;
// GLOBAL: LEGOBATMAN 0x009cd800
extern i16 g_unk009cd800;
// GLOBAL: LEGOBATMAN 0x009cd718
extern i16 g_unk009cd718;
// GLOBAL: LEGOBATMAN 0x009cd82c
extern i16 g_unk009cd82c;
// GLOBAL: LEGOBATMAN 0x009cd6c8
extern i16 tUNKNOWN;
// GLOBAL: LEGOBATMAN 0x009cd780
extern i16 g_unk009cd780;
// GLOBAL: LEGOBATMAN 0x009cd8c4
extern i16 g_unk009cd8c4;

void FUN_0060f100(LEVELDATA *cur, i32 b, i32 c, i32 d);
extern LEVELDATA_s *(*g_unk009638ac)(i32);
void NuPadResetState(int keep);
void NuPadSetStatus(int slot, int state);
// GLOBAL: LEGOBATMAN 0x00ad1170
extern i32 HubArcadeScore[2];
typedef void (*LoadLevelFn004b4480)(LEVELDATA_s *, i32, i32, i32);

// from saga-pc legogame/menu.cpp (MenuUpdatePauseExit)
// FUNCTION: LEGOBATMAN 0x004b4480
static void FUN_004b4480(MENU *menu) {
  if (menu->confirm_pressed) {
    LEVELDATA_s *save_level = CanSaveAndExit((WORLDINFO_s *)WORLD);
    if (save_level) {
      if (menu->selected_item == 0) {
        ((LoadLevelFn004b4480)FUN_0060f100)(
            g_unk009638ac(*(i32 *)((char *)WORLD + 0x12c)), -1, -1, 1);
        MenuSFX = GameAudio_GetSfxId(0x43);
        return;
      }
      if (menu->selected_item == 1) {
        g_unk009cae38 = 1;
        FADETYPE fade_type = {6};
        (*(i32 *)&NewLData) = (i32)save_level;
        FadeSys.SetFade(fade_type, 0);
        MenuSFX = GameAudio_GetSfxId(0x43);
        return;
      }
    } else if (menu->selected_item == 0) {
      if (GAMEDEMO == 0) {
        if ((*(u32 *)(*(i32 *)((char *)WORLD + 0x12c) + 0x64) & 0x1000000) ==
            0) {
          ((LoadLevelFn004b4480)FUN_0060f100)(
              g_unk009638ac(*(i32 *)((char *)WORLD + 0x12c)), -1, -1, 1);
          if (Arcade != 0 && pause_i_pad != -1) {
            i32 other = pause_i_pad == 0;
            if (HubArcadePointGoals[HubArcadeEntries[2].index] > 0 &&
                g_unk00ad1168[pause_i_pad] < g_unk00ad1168[other]) {
              HubArcadeScore[other]++;
            }
          }
        } else {
          NuPadResetState(0);
          NuPadSetStatus(0, 0);
          NuPadSetStatus(1, 0);
          ((LoadLevelFn004b4480)FUN_0060f100)((LEVELDATA_s *)(i32)TITLES_LDATA,
                                              -1, -1, 0);
        }
      } else {
        ((LoadLevelFn004b4480)FUN_0060f100)((LEVELDATA_s *)(i32)TITLES_LDATA,
                                            -1, -1, 1);
      }
      MenuSFX = GameAudio_GetSfxId(0x43);
      return;
    }
  } else if (!menu->cancel_pressed) {
    return;
  }
  BackupMenu();
  MenuSFX = GameAudio_GetSfxId(0x44);
}

// FUNCTION: LEGOBATMAN 0x004b46c0
static void FUN_004b46c0(MENU *menu) {
  i32 big = (i32)CanSaveAndExit((WORLDINFO_s *)WORLD);
  f32 k = 1.5f;
  char *text;
  char *sub;
  i32 idx;

  FUN_00499f20((i32)WORLD_V->p130, 0, (i32 *)((i32)&idx));
  if (big != 0) {
    text = TTab[idx];
    sub = TTab[g_unk009cd954];
    k = 2.0f;
  } else if (GAMEDEMO != 0) {
    text = TTab[g_unk009cd92c];
    sub = TTab[g_unk009cd954];
  } else if ((*(u32 *)(WORLD_V->p12c + 0x64) & 0x1000000) == 0) {
    text = TTab[idx];
    if (Arcade != 0) {
      sub = 0;
      if (pause_i_pad != -1) {
        if (HubArcadePointGoals[HubArcadeEntries[2].index] > 0 &&
            g_unk00ad1168[pause_i_pad] < g_unk00ad1168[pause_i_pad == 0]) {
          sub = TTab[g_unk009cd7fc];
        } else {
          sub = TTab[g_unk009cd800];
        }
      }
    } else {
      if (SuperStory != 0) {
        sub = TTab[g_unk009cd958];
      } else {
        sub = TTab[g_unk009cd954];
      }
    }
  } else {
    text = TTab[g_unk009cd880];
    sub = TTab[g_unk009cd7c0];
  }
  if (MenuStopDraw == 0) {
    SmartTextEx(text, PauseMenus_X, ((Unk004b1a20Obj *)menu)->y - MENUDY * k,
                1.0f, MenuTextScale, MenuTextScale, MenuTextScale,
                PauseMenus_Align, g_unk00941058[0], g_unk00941058[1],
                g_unk009cae40[0], 1.7f, 1, 0, 0, MenuA);
    if (sub != 0 && menu->selected_item == menu->first_row) {
      FUN_004b1a20(sub, (Unk004b1a20Obj *)menu, k, big);
    }
  }
  if (big != 0) {
    GameDrawMenuEntry(menu, TTab[g_unk009cd718]);
    if (memcard_autosave_blocked != 0 && g_unk009cd82c != tUNKNOWN &&
        TTab[g_unk009cd82c] != 0) {
      GameDrawMenuEntry(menu, TTab[g_unk009cd82c]);
    } else {
      GameDrawMenuEntry(menu, TTab[g_unk009cd780]);
    }
    GameDrawMenuEntry(menu, TTab[g_unk009cd8c4]);
  } else {
    GameDrawMenuEntry(menu, TTab[g_unk009cd898]);
    GameDrawMenuEntry(menu, TTab[g_unk009cd8a8]);
  }
}

// FUNCTION: LEGOBATMAN 0x004b49e0
void FUN_004b49e0(void) {
  LevTime[0] = 0.6f;
  LevLock[0] = 1;
  if (FUN_004e5ae0((struct ShopArg *)WORLD) != 0 ||
      InteractiveDisplayManager::IsDisplayOfClassInteractiveMode(
          "ShopComputer") != 0) {
    DrawCoinTotalTime = 2.0f;
  }
  MenuRememberCursor((menu_s *)(((char *)GameMenu) + g_unk0099e384 * 0xe0));
  MenuReset();
  ReCalculateCompletionPoints();
  Hint_Reset();
}

struct IconDrawName;
void FUN_004efca0(void);
void FUN_0061f8f0(i32 id, IconDrawName *name, f32 x, f32 y, f32 z, f32 scale,
                  i32 special_index, f32 alpha_a, f32 alpha_b, i32 draw_icon,
                  NUHSPECIAL *special);
void DrawPlayerIconPrompts(i32 a, i32 b, f32 c, i32 d, i32 e, i32 f, i32 g,
                           i32 h, i32 i, f32 j, i32 k, i32 l, i32 m, i32 n);
i32 Hub_GetUnk009c96cc();
i32 Unk_00499e60(i32 area);
bool Hub_HasUnk009c9130();
i32 FUN_00499d70();
void CoinTotal_Draw(i32 total, f32 y, f32 scale, i32 remember_positions,
                    f32 icon_phase, i32 red, i32 green, i32 blue);
// GLOBAL: LEGOBATMAN 0x00aca818
extern u8 MissionPacket[];
// GLOBAL: LEGOBATMAN 0x009437e8
extern f32 MissionDropInAlpha;
// GLOBAL: LEGOBATMAN 0x00aca814
extern i16 HubFreePlayModel[2];
// GLOBAL: LEGOBATMAN 0x00943810
extern f32 MissionPlayerIconSize;
// GLOBAL: LEGOBATMAN 0x00943814
extern f32 ICONX;
// GLOBAL: LEGOBATMAN 0x00acb6dc
extern i32 g_unk00acb6dc;
// GLOBAL: LEGOBATMAN 0x009c910c
extern i32 HubMiniKitArea;
// GLOBAL: LEGOBATMAN 0x00aca594
struct AREASAVE_s;
extern AREASAVE_s *Game_AreaSave;
// GLOBAL: LEGOBATMAN 0x009cda70
extern i16 g_unk009cda70;
// GLOBAL: LEGOBATMAN 0x009cd878
extern "C" {
// GLOBAL: LEGOBATMAN 0x009cd878
extern i16 g_unk009cd878;
}
// GLOBAL: LEGOBATMAN 0x009cd8f8
extern "C" i16 g_unk009cd8f8;
// GLOBAL: LEGOBATMAN 0x00ad7300
extern f32 MenuAlpha;
// GLOBAL: LEGOBATMAN 0x009c96fc
extern f32 g_unk009c96fc;
// GLOBAL: LEGOBATMAN 0x009cd8bc
extern i16 g_unk009cd8bc;

WORLDINFO_s *WorldInfo_CurrentlyActive(void);
i32 FUN_004ef8e0(i32 x);
extern "C" void Hub_ClearStats(void);
void Text_FillInExtendedSaveInfo();
void Unk_006506b0(void);
i32 TriggerAutoSave(void);
// GLOBAL: LEGOBATMAN 0x009c96e4
extern i32 g_unk009c96e4;
// GLOBAL: LEGOBATMAN 0x009ccbe4
extern f32 g_unk009ccbe4;
// GLOBAL: LEGOBATMAN 0x009ccd14
extern i32 g_unk009ccd14;

// from saga-pc legogame/menu.cpp (MenuUpdateShop)
// FUNCTION: LEGOBATMAN 0x004b4a70
static void FUN_004b4a70(MENU *menu) {
  if (g_unk009cae78 != 0) {
    FUN_004b49e0();
    g_unk009cae78 = 0;
    return;
  }
  if (FUN_004ef8e0((i32)menu) == 0) {
    return;
  }
  GameAudio_PlaySfx(0x44, 0, 0, 0);
  g_unk009ccbe4 = 0.0f;
  g_unk009ccd14 = 0;
  g_unk009cae74 = 1;
  if (g_unk009c96e4 == 0) {
    char *world = (char *)WorldInfo_CurrentlyActive();
    if (world != 0 && *(char **)(world + 0x53c4) != 0) {
      char *saved = *(char **)(world + 0x53c4);
      *(f32 *)(saved + 0x7be4) = *(f32 *)((char *)Game_ + 0x7be4);
      if (memcmp(saved, (char *)Game_, 0x7e18) != 0) {
        ReCalculateCompletionPoints();
        goto save;
      }
    }
  }
  if (g_unk009c96e4 != 0) {
  save:
    g_unk009c96e4 = 0;
    ((void (*)(void *))Unk_006506b0)(0);
    Hub_ClearStats();
    Text_FillInExtendedSaveInfo();
    if (TriggerAutoSave() != 0) {
      FUN_004b49e0();
      return;
    }
    g_unk009cae78 = 1;
    NewMenuBatte(0x3e8, -1, -1);
  } else {
    FUN_004b49e0();
  }
}

// FUNCTION: LEGOBATMAN 0x004b4c50
static void FUN_004b4c50(MENU *menu) {
  if (MenuStopDraw == 0 && g_unk009cae74 == 0) {
    const f32 first_alpha = MissionPacket[0] != 0 ? 1.0f : MissionDropInAlpha;
    FUN_0061f8f0(
        HubFreePlayModel[0],
        ((Unk004b3560Player *)Player[0]) != 0
            ? *(IconDrawName **)((u8 *)((Unk004b3560Player *)Player[0]) +
                                 0x1144)
            : 0,
        -ICONX, STATSPOSY, 0.0f, MissionPlayerIconSize, 0x85, first_alpha,
        first_alpha, 1, 0);
    const f32 second_alpha = MissionPacket[1] != 0 ? 1.0f : MissionDropInAlpha;
    FUN_0061f8f0(
        HubFreePlayModel[1],
        ((Unk004b3560Player *)Player[1]) != 0
            ? *(IconDrawName **)((u8 *)((Unk004b3560Player *)Player[1]) +
                                 0x1144)
            : 0,
        ICONX, STATSPOSY, 0.0f, MissionPlayerIconSize, 0x84, second_alpha,
        second_alpha, 1, 0);
    FUN_004efca0();
  }
}

void Hub_UpdateKit(void);
void FUN_00497c60(MENU *menu);

// FUNCTION: LEGOBATMAN 0x004b4db0
static void Unk_004b4db0(void) { Hub_UpdateKit(); }

// FUNCTION: LEGOBATMAN 0x004b4dc0
static void Unk_004b4dc0(MENU *menu) { FUN_00497c60(menu); }

// FUNCTION: LEGOBATMAN 0x004b4dd0
static void MenuDrawMiniKit(MENU *menu) {
  f32 alpha;
  f32 pulse;
  f32 scale;
  i32 colour;
  i32 opacity;
  f32 prompt_scale;
  i32 text_id;
  if (MenuStopDraw != 0) {
    return;
  }
  alpha = MissionPacket[0] != 0 ? 1.0f : MissionDropInAlpha;
  FUN_0061f8f0(
      HubFreePlayModel[0],
      ((Unk004b3560Player *)Player[0]) != 0
          ? *(IconDrawName **)((char *)((Unk004b3560Player *)Player[0]) +
                               0x1144)
          : 0,
      -ICONX, STATSPOSY, 0.0f, MissionPlayerIconSize, 0x85, alpha, alpha, 1, 0);
  alpha = MissionPacket[1] != 0 ? 1.0f : MissionDropInAlpha;
  FUN_0061f8f0(
      HubFreePlayModel[1],
      ((Unk004b3560Player *)Player[1]) != 0
          ? *(IconDrawName **)((char *)((Unk004b3560Player *)Player[1]) +
                               0x1144)
          : 0,
      ICONX, STATSPOSY, 0.0f, MissionPlayerIconSize, 0x84, alpha, alpha, 1, 0);
  if (g_unk00acb6dc != 0) {
    prompt_scale = FUN_00499d70() != 0 ? 1.0f : 0.25f;
    if (Unk_00499e60(HubMiniKitArea) == 0 &&
        ((u8 *)Game_AreaSave)[HubMiniKitArea * 12 + 6] == 0) {
      DrawCoinTotalTime = 1.0f;
      text_id = g_unk009cd8f8;
    } else {
      text_id = -1;
    }
  } else {
    prompt_scale = 0.0f;
    text_id = -1;
  }
  DrawPlayerIconPrompts(MissionPacket[0], text_id, prompt_scale, -1,
                        g_unk009cd878, -1, g_unk009cda70, MissionPacket[1],
                        text_id, prompt_scale, -1, g_unk009cd878, -1,
                        g_unk009cda70);
  if (g_unk00acb6dc != 0 && MenuStopDraw == 0 && FUN_00499d70() != 0) {
    CoinTotal_Draw(Hub_GetUnk009c96cc(), g_unk009cae48, 1.5f, 0, MenuAlpha,
                   0xff, 0xbf, 0);
  }
  // The original tests the whole of eax here.
  if (((i32 (*)())Hub_HasUnk009c9130)() != 0) {
    NuFmod(g_unk00a95ff0.time_elapsed_mod_seconds, 0.5f);
    pulse =
        NuSinApprox((u16)(NuFmod(g_unk00a95ff0.time_elapsed_mod_seconds, 0.5f) *
                          2.0 * 65536.0)) *
        0.05f;
    colour = menu_flash != 0 ? 191 : 255;
    opacity = (i32)(MenuAlpha * 128.0);
    if (g_unk009c96fc > 0.0f) {
      opacity =
          (i32)((1.0 - NuSinApprox((i32)(g_unk009c96fc * 32768.0))) * opacity);
    }
    if (MissionPacket[0] != 0) {
      scale = (f32)(0.5 - pulse);
      Text3DEx("[[lb]]", -ICONX, g_unk00941084 + STATSPOSY, 1.0f, scale, scale,
               scale, 0, 0xff, 0xff, 0xff, opacity);
      scale = (f32)(pulse + 0.5);
      Text3DEx("[[rb]]", -ICONX, g_unk00941088 + STATSPOSY, 1.0f, scale, scale,
               scale, 0, 0xff, 0xff, 0xff, opacity);
      SmartTextEx(TTab[g_unk009cd8bc], -ICONX, g_unk0094108c + STATSPOSY, 1.0f,
                  0.3f, 0.3f, 0.3f, 0, colour, colour, colour, 0.15f, 1, 0, 0,
                  opacity);
    }
    if (MissionPacket[1] != 0) {
      scale = (f32)(0.5 - pulse);
      Text3DEx("[[lb]]", ICONX, g_unk00941084 + STATSPOSY, 1.0f, scale, scale,
               scale, 0, 0xff, 0xff, 0xff, opacity);
      scale = (f32)(pulse + 0.5);
      Text3DEx("[[rb]]", ICONX, g_unk00941088 + STATSPOSY, 1.0f, scale, scale,
               scale, 0, 0xff, 0xff, 0xff, opacity);
      SmartTextEx(TTab[g_unk009cd8bc], ICONX, g_unk0094108c + STATSPOSY, 1.0f,
                  0.3f, 0.3f, 0.3f, 0, colour, colour, colour, 0.15f, 1, 0, 0,
                  opacity);
    }
  }
}

struct WORLDINFO_s;
struct nuvec_s;
void CompleteLevel(WORLDINFO_s *world);
void PlaySfx(char *name, struct nuvec_s *position);

// GLOBAL: LEGOBATMAN 0x009cd9a4
extern i16 g_unk009cd9a4;
// GLOBAL: LEGOBATMAN 0x009cd9a8
extern i16 g_unk009cd9a8;

// FUNCTION: LEGOBATMAN 0x004b54b0
static void FUN_004b54b0(MENU *menu) {
  if (MenuStopDraw == 0) {
    SmartTextEx(TTab[g_unk009cd9a4], PauseMenus_X,
                (f32)(menu->draw_y - MENUDY * 1.5), 1.0f, MenuTextScale,
                MenuTextScale, MenuTextScale, PauseMenus_Align,
                g_unk00941058[0], g_unk00941058[1], g_unk009cae40[0], 1.7f, 1,
                0, 0, MenuA);
    if (menu->selected_item == menu->first_row) {
      FUN_004b1a20(TTab[g_unk009cd9a8], (Unk004b1a20Obj *)menu, 1.5f, 0);
    }
    DrawCoinTotalTime = 1.0f;
    const f32 first_alpha = MissionPacket[0] != 0 ? 1.0f : MissionDropInAlpha;
    FUN_0061f8f0(
        HubFreePlayModel[0],
        ((Unk004b3560Player *)Player[0]) != 0
            ? *(IconDrawName **)((u8 *)((Unk004b3560Player *)Player[0]) +
                                 0x1144)
            : 0,
        -ICONX, STATSPOSY, 0.0f, MissionPlayerIconSize, 0x85, first_alpha,
        first_alpha, 1, 0);
    const f32 second_alpha = MissionPacket[1] != 0 ? 1.0f : MissionDropInAlpha;
    FUN_0061f8f0(
        HubFreePlayModel[1],
        ((Unk004b3560Player *)Player[1]) != 0
            ? *(IconDrawName **)((u8 *)((Unk004b3560Player *)Player[1]) +
                                 0x1144)
            : 0,
        ICONX, STATSPOSY, 0.0f, MissionPlayerIconSize, 0x84, second_alpha,
        second_alpha, 1, 0);
    DrawPlayerIconPrompts(MissionPacket[0], g_unk009cd8bc, 1.0f, -1, tBACK, -1,
                          g_unk009cda70, MissionPacket[1], g_unk009cd8bc, 1.0f,
                          -1, tBACK, -1, g_unk009cda70);
  }
  GameDrawMenuEntry(menu, TTab[g_unk009cd898]);
  GameDrawMenuEntry(menu, TTab[g_unk009cd8a8]);
}

// from saga-pc legogame/missions.cpp
// FUNCTION: LEGOBATMAN 0x004b5790
static void FUN_004b5790(MENU *menu) {
  if (menu->menu_time >= 5.0f) {
    CompleteLevel((WORLDINFO_s *)WORLD);
  } else if (menu->menu_time >= 1.5f && BonusWinFlag == 0) {
    PlaySfx("Victory", 0);
    BonusWinFlag = 1;
  }
}

// from saga-pc legogame/menu.cpp
// FUNCTION: LEGOBATMAN 0x004b5800
static void MenuDrawBonusWin(MENU *unused0) {
  if (MenuStopDraw == 0) {
    i32 green;
    i32 red;
    char text[256];
    Text_MakeScore(1000000, text);
    red = 255;
    green = 191;
    if (menu_flash != 0) {
      red = 191;
      green = 143;
    }
    Text3D(text, 0.0f, STATSPOSY, 1.0f, 1.0f, 1.0f, 1.0f, 0, red, green, 0);
  }
}

extern "C" void SmartText(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy,
                          f32 sz, i32 align, i32 red, i32 green, i32 blue,
                          f32 max_width, i32 center);

// GLOBAL: LEGOBATMAN 0x009cda9c
extern i16 g_unk009cda9c;

extern char **TTab;

// from saga-pc legogame/missions.cpp
// FUNCTION: LEGOBATMAN 0x004b58c0
static void FUN_004b58c0(MENU *menu) {
  if (menu->menu_time >= 5.0f) {
    CompleteLevel((WORLDINFO_s *)WORLD);
  } else if (menu->menu_time >= 1.5f && BonusWinFlag == 0) {
    PlaySfx("Victory", 0);
    BonusWinFlag = 1;
  }
}

// from saga-pc legogame/menu.cpp
// FUNCTION: LEGOBATMAN 0x004b5930
static void MenuDrawBonusComplete(MENU *menu) {
  i32 red;
  i32 green;
  if (MenuStopDraw != 0) {
    return;
  }
  red = 255;
  green = 191;
  if (menu_flash != 0) {
    red = 191;
    green = 143;
  }
  SmartText(TTab[g_unk009cda9c], 0.0f, STATSPOSY, 1.0f, 1.0f, 1.0f, 1.0f, 0,
            red, green, 0, 1.7f, 1);
}
// GLOBAL: LEGOBATMAN 0x009ca8e4
extern Unk009cac90Area *g_unk009ca8e4;
// GLOBAL: LEGOBATMAN 0x009ca910
extern Unk009cac90Area *g_unk009ca910;
// GLOBAL: LEGOBATMAN 0x009ca934
extern Unk009cac90Area *g_unk009ca934;

// FUNCTION: LEGOBATMAN 0x004b59c0
static void FUN_004b59c0(MENU *menu) {
  if (menu->cancel_pressed) {
    BackupMenu();
    return;
  }
  if (menu->confirm_pressed) {
    MenuSFX = GameAudio_GetSfxId(0x43);
    if (menu->selected_item == 0) {
      g_unk009cac90 = g_unk009ca8e4;
      NewMenuBatte(0x1a, -1, -1);
    } else if (menu->selected_item == 1) {
      g_unk009cac90 = g_unk009ca910;
      NewMenuBatte(0x1a, -1, -1);
    } else if (menu->selected_item == 2) {
      g_unk009cac90 = g_unk009ca934;
      NewMenuBatte(0x1a, -1, -1);
    }
  }
}

// GLOBAL: LEGOBATMAN 0x009cd8d8
extern i16 g_unk009cd8d8;
// GLOBAL: LEGOBATMAN 0x009cd8dc
extern i16 g_unk009cd8dc;

// FUNCTION: LEGOBATMAN 0x004b5a70
static void FUN_004b5a70(MENU *menu) {
  i32 alpha = (i32)((f32)MenuA * g_unk009cadec);
  menu->draw_y = g_unk00941054 - menu->centre_offset;
  _DrawMenuEntryEx(
      menu,
      TTab[((Unk00aca554Area *)ADataList)[((Unk00ad11c0 *)EDataList)->area_24]
               .name],
      alpha);
  _DrawMenuEntryEx(
      menu,
      TTab[((Unk00aca554Area *)ADataList)[((Unk00ad11c0 *)EDataList)->area_66]
               .name],
      alpha);
  _DrawMenuEntryEx(
      menu,
      TTab[((Unk00aca554Area *)ADataList)[((Unk00ad11c0 *)EDataList)->area_a4]
               .name],
      alpha);
}

// GLOBAL: LEGOBATMAN 0x00ab0894
extern i32 FreePlay;
// GLOBAL: LEGOBATMAN 0x00ab0884
extern i32 NextArea_FreePlay;
// GLOBAL: LEGOBATMAN 0x00aca894
extern LEVELDATA_s *LDataList;
extern "C" void CollectAllCharacters(i32 only_story);
LEVELDATA_s *Area_FindNextPlayLevel(i32 levelIdx);
void FUN_0060f100(LEVELDATA_s *cur, i32 b, i32 c, i32 d);

// FUNCTION: LEGOBATMAN 0x004b5b60
static void FUN_004b5b60(MENU *menu) {
  if (menu->cancel_pressed) {
    BackupMenu();
    return;
  }
  if (menu->confirm_pressed) {
    MenuSFX = GameAudio_GetSfxId(0x43);
    if (menu->selected_item == 0) {
      FreePlay = 0;
      FUN_0060f100(&LDataList[g_unk009cac90->level], -1, -1, 1);
    } else if (menu->selected_item == 1 &&
               ((char *)Game_)[g_unk009cac90->index * 12 + 0x77db]) {
      CollectAllCharacters(0);
      FreePlay = 1;
      NextArea_FreePlay = 1;
      FUN_0060f100(Area_FindNextPlayLevel(*(
                       i16 *)((char *)&LDataList[g_unk009cac90->level] + 0x62)),
                   -1, -1, 1);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004b5c70
static void FUN_004b5c70(MENU *menu) {
  i32 alpha = (i32)((f32)MenuA * g_unk009cadec);
  menu->draw_y = g_unk00941054 - menu->centre_offset;
  _DrawMenuEntryEx(menu, TTab[g_unk009cd8d8], alpha);
  if (!((char *)Game_)[g_unk009cac90->index * 12 + 0x77db] && alpha >= 0x40) {
    alpha = 0x40;
  }
  _DrawMenuEntryEx(menu, TTab[g_unk009cd8dc], alpha);
}

// FUNCTION: LEGOBATMAN 0x004b5d20
static void FUN_004b5d20(MENU *menu) {
  if (menu->cancel_pressed) {
    BackupMenu();
    return;
  }
  if (menu->confirm_pressed) {
    MenuSFX = GameAudio_GetSfxId(0x43);
    if (menu->selected_item == 0) {
      BackupMenu();
      return;
    }
    if (menu->selected_item == 1) {
      FUN_00434120();
      BackupMenu();
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004b5d80
static void MenuE3DrawConfirmReset(MENU *menu) {
  i32 alpha = (i32)((f32)MenuA * g_unk009cadec);
  menu->draw_y = g_unk00941054 - menu->centre_offset;
  SmartTextEx("Are You Sure?", 0.0f, g_unk00941528, g_unk0094152c, 0.6f, 0.6f,
              1.0f, 0, 0, 0xff, 0, 1.7f, 5, 0, 0, alpha);
  _DrawMenuEntryEx(menu, TTab[g_unk009cd8a8], alpha);
  _DrawMenuEntryEx(menu, TTab[g_unk009cd898], alpha);
}

// FUNCTION: LEGOBATMAN 0x004b5e70
void Unk_004b5e70(void) {}
