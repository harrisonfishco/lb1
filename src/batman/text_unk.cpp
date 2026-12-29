// batman/, file unknown (between LoadPerm2 and Text_LoadStrings).

#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamefog_unk.h"
#include "../gameapi/menuview_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/nu3d/pc/pc_types.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/nusound/nusound_types.h"
#include "batman_types.h"
#include "framecounters_unk.h"
#include "optionssave_unk.h"
#include "pcsettings_unk.h"
#include "unk_004f9850.h"
#include "windowoptions_unk.h"
#include <stdio.h>
#include <string.h>

typedef struct vufnt_s VUFNT;
// TCS layout, from saga-pc legoapi/menus/core/text.h
typedef struct textcrawl_s { // size 0x10
  i16 *heading_text;         // 0x0
  i16 *vehicle_bonus_text;   // 0x4
  i16 *character_bonus_text; // 0x8
  u8 paragraph_count;        // 0xc
  i8 area;                   // 0xd
  u8 unknown_0e[2];          // 0xe
} TEXTCRAWL;

// GLOBAL: LEGOBATMAN 0x0093546c
extern i32 g_unk0093546c;
// GLOBAL: LEGOBATMAN 0x0093547c
extern i32 g_unk0093547c;
// GLOBAL: LEGOBATMAN 0x0093555c
extern char *g_unk0093555c[7];
// GLOBAL: LEGOBATMAN 0x0095eb64
char *Text_ErrString = "";
// GLOBAL: LEGOBATMAN 0x0095eb68
char *txt_NULL = "?";
// GLOBAL: LEGOBATMAN 0x0095eb6c
char *txt_UNKNOWN = "?";
// GLOBAL: LEGOBATMAN 0x0095eb70
char *txtpath_ENGLISH = "english";
// GLOBAL: LEGOBATMAN 0x0095eb74
char *txtpath_eb74 = "french";
// GLOBAL: LEGOBATMAN 0x0095eb78
char *txtpath_eb78 = "german";
// GLOBAL: LEGOBATMAN 0x0095eb7c
char *txtpath_eb7c = "italian";
// GLOBAL: LEGOBATMAN 0x0095eb80
char *txtpath_eb80 = "spanish";
// GLOBAL: LEGOBATMAN 0x0095eb84
char *txtpath_eb84 = "danish";
// GLOBAL: LEGOBATMAN 0x0095eb88
char *txtpath_eb88 = "japanese";
// GLOBAL: LEGOBATMAN 0x0095eb8c
i32 Text_Language = 2;
extern LANGUAGEDATA g_unk0095ec80[];
// GLOBAL: LEGOBATMAN 0x0095eb90
LANGUAGEDATA *Text_LanguageList = g_unk0095ec80;
// GLOBAL: LEGOBATMAN 0x0095eb94
i32 LANGUAGECOUNT = 6;
// GLOBAL: LEGOBATMAN 0x0095eb98
i32 INTROTEXT_ID = -1;
// GLOBAL: LEGOBATMAN 0x0095eb9c
f32 INTROTEXT_SCALE = 0.79f;
// GLOBAL: LEGOBATMAN 0x0095eba0
f32 INTROTEXT_Y = 0.175f;
// GLOBAL: LEGOBATMAN 0x0095eba4
f32 TextCrawlScaleX = 0.01f;
// GLOBAL: LEGOBATMAN 0x0095eba8
f32 TextCrawlScaleY = 0.01f;
// GLOBAL: LEGOBATMAN 0x0095ebac
f32 TextCrawlLineWidth = 7.0f;
// GLOBAL: LEGOBATMAN 0x0095ebb0
f32 TextCrawlLineSpacing = 1.3f;
// GLOBAL: LEGOBATMAN 0x0095ebc0
u32 TextCrawlBlue = 255;
// GLOBAL: LEGOBATMAN 0x0095ebc4
u32 TextCrawlGreen = 111;
// GLOBAL: LEGOBATMAN 0x0095ebc8
u16 TextCrawlRotateX = 13107;
// GLOBAL: LEGOBATMAN 0x0095ebcc
f32 g_unk0095ebcc = 1.0f;
// GLOBAL: LEGOBATMAN 0x0095ebd0
f32 g_unk0095ebd0 = 1.0f;
// GLOBAL: LEGOBATMAN 0x0095ebd4
f32 g_unk0095ebd4 = 1.0f;
// GLOBAL: LEGOBATMAN 0x0095ebd8
f32 g_unk0095ebd8 = 1.0f;
// GLOBAL: LEGOBATMAN 0x00a957f0
VUFNT *app_fnt = 0;
// GLOBAL: LEGOBATMAN 0x00a957f8
char **TTab = 0;
// GLOBAL: LEGOBATMAN 0x00a957fc
char *g_unk00a957fc = 0;
// GLOBAL: LEGOBATMAN 0x00a95800
char *g_unk00a95800 = 0;
// GLOBAL: LEGOBATMAN 0x00a95804
char *g_unk00a95804 = 0;
// GLOBAL: LEGOBATMAN 0x00a95808
char *g_unk00a95808 = 0;
// GLOBAL: LEGOBATMAN 0x00a9580c
char *LEGOASCII_BIGARROW = NULL;
// GLOBAL: LEGOBATMAN 0x00a95814
u32 *Text_StringBits = 0;
// GLOBAL: LEGOBATMAN 0x00a95818
void *g_unk00a95818 = 0;
// GLOBAL: LEGOBATMAN 0x00a9581c
i16 *g_unk00a9581c = 0;
// GLOBAL: LEGOBATMAN 0x00a95820
void *g_unk00a95820 = 0;
// GLOBAL: LEGOBATMAN 0x00a95824
i16 *g_unk00a95824 = 0;
// GLOBAL: LEGOBATMAN 0x00a95828
void *g_unk00a95828 = 0;
// GLOBAL: LEGOBATMAN 0x00a9582c
i16 *g_unk00a9582c = 0;
// GLOBAL: LEGOBATMAN 0x00a95830
i16 *g_unk00a95830 = 0;
// GLOBAL: LEGOBATMAN 0x00a95834
i16 *g_unk00a95834 = 0;
// GLOBAL: LEGOBATMAN 0x00a95838
i16 *g_unk00a95838 = 0;
// GLOBAL: LEGOBATMAN 0x00a9583c
void *g_unk00a9583c = 0;
// GLOBAL: LEGOBATMAN 0x00a95840
i16 *g_unk00a95840 = 0;
// GLOBAL: LEGOBATMAN 0x00a95844
i16 *g_unk00a95844 = 0;
// GLOBAL: LEGOBATMAN 0x00a95848
i16 *g_unk00a95848 = 0;
// GLOBAL: LEGOBATMAN 0x00a9584c
i16 *g_unk00a9584c = 0;
// GLOBAL: LEGOBATMAN 0x00a95850
i16 *g_unk00a95850 = 0;
// GLOBAL: LEGOBATMAN 0x00a95854
i16 *g_unk00a95854 = 0;
// GLOBAL: LEGOBATMAN 0x00a95858
i16 *g_unk00a95858 = 0;
// GLOBAL: LEGOBATMAN 0x00a9585c
i16 *g_unk00a9585c = 0;
// GLOBAL: LEGOBATMAN 0x00a95860
i16 *g_unk00a95860 = 0;
// GLOBAL: LEGOBATMAN 0x00a95868
i16 *g_unk00a95868 = 0;
// GLOBAL: LEGOBATMAN 0x00a9586c
i16 *g_unk00a9586c = 0;
// GLOBAL: LEGOBATMAN 0x00a95870
i16 *g_unk00a95870 = 0;
// GLOBAL: LEGOBATMAN 0x00a95874
i16 *g_unk00a95874 = 0;
// GLOBAL: LEGOBATMAN 0x00a95878
i16 *g_unk00a95878 = 0;
// GLOBAL: LEGOBATMAN 0x00a9587c
i16 *g_unk00a9587c = 0;
// GLOBAL: LEGOBATMAN 0x00a95880
i16 *g_unk00a95880 = 0;
// GLOBAL: LEGOBATMAN 0x00a95884
void (*Text_GameSetLanguageFn)(i32 language) = 0;
// GLOBAL: LEGOBATMAN 0x00a9588c
u16 TextCrawlRotateY = 0;
// GLOBAL: LEGOBATMAN 0x00a95890
u16 TextCrawlRotateZ = 0;
// GLOBAL: LEGOBATMAN 0x00a95894
u32 TextCrawlRed = 0;
// GLOBAL: LEGOBATMAN 0x00a95898
i32 permbuffer_size = 0;
// GLOBAL: LEGOBATMAN 0x00a9589c
VARIPTR g_unk00a9589c = {0};
// GLOBAL: LEGOBATMAN 0x00a958a0
union variptr_u;
// GLOBAL: LEGOBATMAN 0x00a958a0
variptr_u permbuffer_base = {0};

extern "C" char *getbutton(i32 button, char *a, char *b);

struct Unk_00408730_s {
  u8 unk_00[0x430];
  i32 value; // 0x430
  i32 Get();
};

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00408700
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// FUNCTION: LEGOBATMAN 0x00408730
i32 Unk_00408730_s::Get() { return value; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCore.cpp
// FUNCTION: LEGOBATMAN 0x00408740
i32 PC_WINDOW_OPTIONS::GetBloomMethod() { return bloommethod; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCore.cpp
// FUNCTION: LEGOBATMAN 0x00408750
i32 PC_WINDOW_OPTIONS::GetDesiredBloomMethod() { return desiredbloommethod; }

extern "C" i32 PcInput_PortIsKeyboard(i32 port);

struct Unk_00408760_s {
  u8 unk_00[0x448];
  i32 value; // 0x448
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00408760
i32 Unk_00408760_s::Get() { return value; }

struct Unk_00408770_s {
  u8 unk_00[0x44c];
  u8 value; // 0x44c
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x00408770
u8 Unk_00408770_s::Get() { return value; }

struct PC_DEVICE_BACKEND {
  u8 unk_00[0x62c];
  u32 aspect_mode; // 0x62c
  u32 GetAspectMode();
};

// FUNCTION: LEGOBATMAN 0x00408780
u32 PC_DEVICE_BACKEND::GetAspectMode() {
  u32 mode = g_PCSettings.widescreen;
  if (mode == 3)
    mode = aspect_mode;
  return mode;
}
// GLOBAL: LEGOBATMAN 0x00a958d8
extern variptr_u superbuffer_end;
extern "C" void *NuMemAllocFn(int size, const char *file, int line);

// from saga-pc legogame/pcbatman.cpp
// FUNCTION: LEGOBATMAN 0x004087e0
void FUN_004087e0(void) {
  permbuffer_base.void_ptr =
      NuMemAllocFn(g_unk0093547c, ".\\pcbatman.cpp", 0x66);
  superbuffer_end.addr = permbuffer_base.addr + (u32)g_unk0093547c;
  g_unk00a9589c = permbuffer_base;
}

// FUNCTION: LEGOBATMAN 0x00408820
void Unk_00408820(void) {}

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

// from saga-pc legogame/pcbatman.cpp
// FUNCTION: LEGOBATMAN 0x00408830
void FUN_00408830(i32 sound) {
  switch (sound) {
  case 6:
    GameAudio_PlaySfx(0x45, NULL, 0, 0);
    break;
  case 0:
    GameAudio_PlaySfx(0x44, NULL, 0, 0);
    break;
  case 1:
  case 2:
    GameAudio_PlaySfx(0x43, NULL, 0, 0);
    break;
  case 3:
  case 4:
  case 5:
    GameAudio_PlaySfx(0x42, NULL, 0, 0);
    break;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legogame/pcbatman.cpp
// FUNCTION: LEGOBATMAN 0x004088c0
i32 PcInputCommandAllowed(i32 port, i32 command) {
  if (PcInput_PortIsKeyboard(port) &&
      ((command >= 4 && command <= 7) || (u32)(command - 8) <= 3)) {
    return 0;
  }
  return 1;
}
extern "C" char __ImageBase;
extern "C" void *NuMemAllocFn(int size, const char *file, int line);
extern "C" void NuFileSetAppDirectory(char *path);
extern "C" i32 NuInitHardware(VARIPTR *buffer, VARIPTR *end, ...);
int NuRegionGet(void);
extern "C" void InitPadDescriptors(const u16 *first, const u16 *second,
                                   const u16 *third, const u16 *fourth,
                                   const i8 *order);
void InitGameBeforeConfig(void);
void InitPanel(i32 widescreen);
void Unk_006f11e0(void);
void NuTimeBarInit(void);
struct NUCAMERA;
struct nucamera_s *NuCameraCreate(void);
i32 NuTimeBarCreateSet(i32 *colours);
struct Unk408900Game {
  u8 pad0[4];
  OPTIONSSAVE_s options_save; // 0x04
};
// View of the PCSettingsManager fields InitOnce reads.
struct Unk408900Settings {
  u8 pad0[0x430];
  i32 widescreen; // 0x430
  u8 pad434[0x440 - 0x434];
  i32 sfxvolume;     // 0x440
  i32 music_volume;  // 0x444
  i32 master_volume; // 0x448
  u8 music_enabled;  // 0x44c

  i32 GetSfxVolume() { return sfxvolume; }
  i32 GetMusicVolume() { return music_volume; }
  i32 GetMasterVolume() { return master_volume; }
};
f32 SetSfxVolumeFromOptions0059f430(OPTIONSSAVE_s *options);
f32 SetMusicVolumeFromOptions0059f3c0(OPTIONSSAVE_s *options);
void saveloadInit(VARIPTR *buffer, VARIPTR end, i32 size, const char *product,
                  const char *icon, const char *title, i32 flags);

extern variptr_u permbuffer_end;
// GLOBAL: LEGOBATMAN 0x009be490
extern char g_unk009be490[260];
struct FRAME_PAD;
// GLOBAL: LEGOBATMAN 0x00a97b88
extern i32 g_unk00a97b88[2];
// GLOBAL: LEGOBATMAN 0x009be48c
extern i32 g_unk009be48c;
// GLOBAL: LEGOBATMAN 0x009be594
extern i32 g_unk009be594;
// GLOBAL: LEGOBATMAN 0x009be5a0
extern i32 g_unk009be5a0;
// GLOBAL: LEGOBATMAN 0x009be59c
extern i32 g_unk009be59c;
struct GAMESAVE_s;
// GLOBAL: LEGOBATMAN 0x009c59cc
extern GAMESAVE_s *Game_;
// GLOBAL: LEGOBATMAN 0x00940ef4
extern char *g_unk00940ef4;
// GLOBAL: LEGOBATMAN 0x00940ef8
extern char g_unk00940ef8[12];
struct nucamera_s;
extern nucamera_s *pNuCam;
// GLOBAL: LEGOBATMAN 0x00a95fe8
extern i32 g_unk00a95fe8;
// GLOBAL: LEGOBATMAN 0x00a95fb4
extern i32 g_unk00a95fb4;
// GLOBAL: LEGOBATMAN 0x00a95fb8
extern i32 g_unk00a95fb8;
// GLOBAL: LEGOBATMAN 0x00a95fbc
extern i32 g_unk00a95fbc;

// FUNCTION: LEGOBATMAN 0x00408900
extern "C" void InitOnce(i32 argc, char **argv) {
  permbuffer_base.void_ptr =
      NuMemAllocFn(g_unk0093547c, ".\\pcbatman.cpp", 0x66);
  superbuffer_end.addr = permbuffer_base.addr + (u32)g_unk0093547c;
  g_unk00a9589c = permbuffer_base;
  InitGameBeforeConfig();
  NuFileSetAppDirectory(g_unk009be490);
  NuFileSetAppDirectory(g_unk009be490);
  ((void (*)(f32, f32, i32))Unk_006f11e0)(1.0f, 0.5f, 0);
  Game_NuPad = (FRAME_PAD **)(g_unk00a97b88);
  i16 first[] = {0x1e, 0x20, 0x11, 0x1f, -1,   -1,   -1,   -1, -1,
                 -1,   0x1d, 0x39, 0x25, 0x24, 0x16, 0x23, -1, -1,
                 -1,   0x1c, -1,   -1,   -1,   -1,   -1};
  i16 third[] = {0xcb, 0xcd, 0xc8, 0xd0, -1,   -1,   -1,   -1, -1,
                 -1,   0x9d, 0x52, 0x51, 0x50, 0x4c, 0x4f, -1, -1,
                 -1,   0x9c, -1,   -1,   -1,   -1,   -1};
  i8 order[] = {0,  1, 2, 3, 12, 13, 14, 15, 16, 18,
                23, 4, 5, 6, 7,  8,  10, 11, 9,  -1};
  InitPadDescriptors((const u16 *)first, NULL, (const u16 *)third, NULL, order);

  NuInitHardware(&permbuffer_base, &superbuffer_end, 4, g_unk009be59c, 0x18,
                 g_unk0093555c, 7, 6, g_unk0093546c, 7, g_unk009be5a0, 0x19,
                 "game.dat", 8, &__ImageBase, 0x12, g_unk00a96070 ? 8 : 0, 0x21,
                 0x200, g_unk00a96070 ? 0x100 : 0xe0, 0x1a, 0x602, 0x15, 1, 5,
                 &g_unk009be594, g_unk00a28b4c ? 0x1c : 0xa, 0, 0x640, 0, 0,
                 0xb, 5, 0x1fff, 0xe, (i32 *)Game_NuPad, 0xf,
                 ((i32 *)Game_NuPad) + 1, 0x2e, "LEGO\xae Batman\x99", 0x2d,
                 "LEGO\xae Batman\x99", 0x2f,
                 "Warner Bros Interactive Entertainment\\LEGOBatman", 0x30,
                 "Warner Bros. Interactive Entertainment", 0x31, "LEGO Batman",
                 0x35, g_unk009be48c, 0x33, 0, 0x48, 1, 0x49, 1, 0x4b, 1, 0x4d,
                 1, 0x5b, 8, 0x54, 1, 0x5c, 0x65, 0);

  if (NuRegionGet() != 2) {
    g_unk00a96070 = 1;
  }
  i32 m = (*(Unk408900Settings *)&g_PCSettings).widescreen;
  if (m == 3) {
    m = g_d3dCoreGrab.aspect_mode2;
  }
  ((Unk408900Game *)Game_)->options_save.widescreen = (m != 0);
  NuTimeBarInit();
  pNuCam = (nucamera_s *)(NuCameraCreate());
  InitPanel(((Unk408900Game *)Game_)->options_save.widescreen);
  g_unk00a95fe8 = NuTimeBarCreateSet(NULL);
  g_unk00a95fb4 = NuTimeBarCreateSet(NULL);
  g_unk00a95fb8 = NuTimeBarCreateSet(NULL);
  g_unk00a95fbc = NuTimeBarCreateSet(NULL);
  ((Unk408900Game *)Game_)->options_save.sfx_volume =
      (u8)(*(Unk408900Settings *)&g_PCSettings).GetSfxVolume();
  ((Unk408900Game *)Game_)->options_save.music_volume =
      (u8)(*(Unk408900Settings *)&g_PCSettings).GetMusicVolume();
  ((Unk408900Game *)Game_)->options_save.master_volume =
      (u8)(*(Unk408900Settings *)&g_PCSettings).GetMasterVolume();
  ((Unk408900Game *)Game_)->options_save.music_enabled =
      ((*(Unk408900Settings *)&g_PCSettings).music_enabled != 0);
  SetSfxVolumeFromOptions0059f430(&((Unk408900Game *)Game_)->options_save);
  SetMusicVolumeFromOptions0059f3c0(&((Unk408900Game *)Game_)->options_save);
  saveloadInit(&permbuffer_base, permbuffer_end, 0x7e18, g_unk009cabdc,
               g_unk00940ef4, g_unk00940ef8, 4);
}

// FUNCTION: LEGOBATMAN 0x00408e60
i32 Text_ExpandButtonString(char *input, char *output) {
  if (NuStrICmp(input, "[TAG]") == 0 || NuStrICmp(input, "[TRIANGLE]") == 0 ||
      NuStrICmp(input, "[T]") == 0) {
    NuStrCpy(output, getbutton(0xc, TTab[0x330], TTab[0x331]));
    return 1;
  }
  if (NuStrICmp(input, "[ACTION]") == 0 || NuStrICmp(input, "[SQUARE]") == 0 ||
      NuStrICmp(input, "[S]") == 0) {
    NuStrCpy(output, getbutton(0xf, TTab[0x330], TTab[0x331]));
    return 1;
  }
  if (NuStrICmp(input, "[SPECIAL]") == 0 || NuStrICmp(input, "[CIRCLE]") == 0 ||
      NuStrICmp(input, "[O]") == 0) {
    NuStrCpy(output, getbutton(0xd, TTab[0x330], TTab[0x331]));
    return 1;
  }
  if (NuStrICmp(input, "[JUMP]") == 0 || NuStrICmp(input, "[CROSS]") == 0 ||
      NuStrICmp(input, "[X]") == 0) {
    NuStrCpy(output, getbutton(0xe, TTab[0x330], TTab[0x331]));
    return 1;
  }
  if (NuStrICmp(input, "[TOGGLELEFT]") == 0) {
    NuStrCpy(output, getbutton(0x10, TTab[0x330], TTab[0x331]));
    return 1;
  }
  if (NuStrICmp(input, "[TOGGLERIGHT]") == 0) {
    NuStrCpy(output, getbutton(0x12, TTab[0x330], TTab[0x331]));
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004090b0
void TextNoOp(void) {}

extern u32 g_unk0095f728;
extern u32 g_unk0095f72c;
extern u32 g_unk0095f730;
extern u32 g_unk0095f734;
// GLOBAL: LEGOBATMAN 0x0095f778
extern u32 g_unk0095f778;
// GLOBAL: LEGOBATMAN 0x0095f77c
extern u32 g_unk0095f77c;

// FUNCTION: LEGOBATMAN 0x004090c0
void FUN_004090c0(void) {
  g_unk0095f728 = 0x40;
  g_unk0095f72c = 0x80;
  g_unk0095f730 = 0x20;
  g_unk0095f734 = 0x10;
  g_unk0095f750 = 0x840;
  g_unk0095f77c = 0x120;
  g_unk0095f778 = 0x20;
  if (Text_Language != 0) {
    g_unk0095f778 = 0x40;
  }
}

void FUN_006f0220(f32 a, f32 b, i32 c, i32 d, i32 e, i32 f, f32 g, f32 h,
                  f32 i);

// FUNCTION: LEGOBATMAN 0x00409130
void Unk_00409130(void) {}

// FUNCTION: LEGOBATMAN 0x00409140
void FUN_00409140(void) {
  FUN_006f0220(GameFog.start, GameFog.end, (i32)GameFog.colour, 0, 0, 1,
               GameFog.density, GameFog.f38, GameFog.f3c);
}
