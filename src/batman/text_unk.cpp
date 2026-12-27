// batman/, file unknown (between LoadPerm2 and Text_LoadStrings).

#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamefog_unk.h"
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
#include "pcsettings_unk.h"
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
i32 g_unk0093546c = 1;
// GLOBAL: LEGOBATMAN 0x0093547c
i32 g_unk0093547c = 157286400;
// GLOBAL: LEGOBATMAN 0x0093555c
char *g_unk0093555c[7] = {
    "GAME.DAT",     "HERO1.DAT",    "HERO2.DAT",    "HERO3.DAT",
    "VILLAIN1.DAT", "VILLAIN2.DAT", "VILLAIN3.DAT",
};
// GLOBAL: LEGOBATMAN 0x0095eb64
char *Text_ErrString = "";
// GLOBAL: LEGOBATMAN 0x0095eb68
char *txt_NULL = "?";
// GLOBAL: LEGOBATMAN 0x0095eb6c
char *txt_UNKNOWN = "?";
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
// GLOBAL: LEGOBATMAN 0x0095ebb4
static NUVEC TextCrawlOffset = {0.0f, -1.0f, 10.0f};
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
// GLOBAL: LEGOBATMAN 0x00a957b0
static NUMTX TextCrawlMatrix = {0};
// GLOBAL: LEGOBATMAN 0x00a957f0
VUFNT *app_fnt = 0;
// GLOBAL: LEGOBATMAN 0x00a957f4
static char **TTab_Original = NULL;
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
// GLOBAL: LEGOBATMAN 0x00a95810
static i32 Text_MaxStrings_Overall = 0;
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
// GLOBAL: LEGOBATMAN 0x00a95888
static TEXTCRAWL *TextCrawlCurrent = 0;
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
// GLOBAL: LEGOBATMAN 0x00a958a0
union variptr_u;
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
struct OPTIONSSAVE_s {
  u8 pad0[4];
  u8 sound_volume;  // 0x4
  u8 music_volume;  // 0x5
  u8 master_volume; // 0x6
  u8 music_enabled; // 0x7
  u8 pad8[0xc - 8];
  u8 widescreen; // 0xc
};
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
  ((Unk408900Game *)Game_)->options_save.sound_volume =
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

// FUNCTION: LEGOBATMAN 0x004f9a60
void Text_DecodeButtons(char *in, char *out) {
  if (!NuStrICmp(in, "wibble"))
    NuStrCpy(out, "cross");
}

// GLOBAL: LEGOBATMAN 0x00ad745c
extern i32 create_qfont3dz;

VUFNT *LoadGameFont(char *path, char *name, variptr_u *buf, variptr_u *buf_end,
                    i32 render_plane);
VUFNT *LoadButtonFont(char *path, char *name, variptr_u *buf,
                      variptr_u *buf_end, i32 render_plane);

void TextRegisterButtonMapFn(i32 v);
char *Text_GetLanguagePath(i32 language);
void Text_LoadAndFixUpStrings(unsigned char *filename, unsigned char **buffer,
                              char **table, i32 count);
int NuRegionGet(void);
void MenuLoadTechnicalStrings(char *filepath, char *language, variptr_u *buf,
                              variptr_u buf_end);

// FUNCTION: LEGOBATMAN 0x004f9aa0
void Text_FillInExtendedSaveInfo() {}

// from saga legoapi/menus/core/text.cpp
// FUNCTION: LEGOBATMAN 0x004f9ab0
void Text_LoadStrings(variptr_u *buf, variptr_u *buf_end) {
  unsigned char *string_buffer;
  char language[32];
  char path[256];

  ((void (*)(void (*)(char *, char *)))TextRegisterButtonMapFn)(
      Text_DecodeButtons);
  NuStrCpy(language, Text_GetLanguagePath(Text_Language));
  NuStrCpy(path, "stuff\\text\\");
  NuStrCat(path, language);
  NuStrCat(path, ".txt");
  string_buffer = buf->u8_ptr;
  Text_LoadAndFixUpStrings((unsigned char *)path, &string_buffer, TTab, 1000);
  buf->u8_ptr = string_buffer;
  if (Text_Language == 3 && NuRegionGet() == 2) {
    string_buffer = buf->u8_ptr;
    Text_LoadAndFixUpStrings((unsigned char *)"stuff\\text\\american.txt",
                             &string_buffer, TTab, 1000);
    buf->u8_ptr = string_buffer;
    NuStrCpy(language, "american");
  }
  buf->addr = ((u32)string_buffer + 3) & ~3;
  MenuLoadTechnicalStrings("stuff\\text\\trc.csv", language, buf, *buf_end);
}

// FUNCTION: LEGOBATMAN 0x0059d770
void Text_LoadFont(char *path, variptr_u *buf, variptr_u *buf_end) {
  create_qfont3dz = 1;
  app_fnt = LoadGameFont(path, path, buf, buf_end, 1);
  LoadButtonFont("stuff\\text\\buttons_PC", 0, buf, buf_end, 0);
}

// FUNCTION: LEGOBATMAN 0x0059d7b0
VUFNT *Text_IsFontLoaded(void) { return app_fnt; }

// FUNCTION: LEGOBATMAN 0x0059d7c0
void Text_InitStringTable(i32 count, variptr_u *buf, variptr_u *) {
  buf->addr = (buf->addr + 3) & ~3U;
  u32 table_size = (count + 1) * sizeof(char *);
  TTab_Original = (char **)buf->void_ptr;
  buf->addr = (buf->addr + table_size + 3) & ~3U;
  char **table = TTab_Original;
  memset(table, 0, table_size);
  table[0] = Text_ErrString;
  TTab = table + 1;
  Text_MaxStrings_Overall = count;
  Text_StringBits = (u32 *)buf->void_ptr;
  memset(Text_StringBits, 0, ((count + 31) / 32) * sizeof(u32));
  buf->addr += ((count + 31) / 32) * sizeof(u32);
}

// FUNCTION: LEGOBATMAN 0x0059d840
i32 Text_GetMaxOverallStrings(void) { return Text_MaxStrings_Overall; }

void Text_InsertCommasIntoNumber(char *number, char *text, i32 length);

struct TEXTENTRY {
  i16 *text_id;
  i16 value;
  i16 pad;
};

// FUNCTION: LEGOBATMAN 0x0059db20
void Text_InitTable(TEXTENTRY *entry, i32 first, i32 last) {
  i32 index = 0;
  if (entry == 0)
    return;

  u32 *bits = Text_StringBits;
  do {
    if (entry->text_id != 0 && entry->value != -1) {
      index = entry->value;
      if (index >= first && index <= last) {
        entry->value = index;
        *entry->text_id = index;
      }
      index++;
      entry++;
    }
    while (entry->text_id != 0 && entry->value == -1) {
      if (index >= first && index <= last) {
        entry->value = index;
        *entry->text_id = index;
        bits[index / 32] |= 1 << (index & 0x1f);
      } else {
        entry->value = 0;
        *entry->text_id = 0;
      }
      entry++;
      index++;
    }
  } while (entry->text_id != 0);
}

// FUNCTION: LEGOBATMAN 0x0059dbd0
void Text_InsertCommasIntoNumber(char *number, char *text, i32 length) {
  char separator = ',';
  if (Text_Language == 5 || (Text_Language != 2 && Text_Language != 3)) {
    separator = '.';
  }

  i32 count = length < 0 ? NuStrLen(number) : length;

  i32 output = 0;
  for (i32 digit = 0; digit < count; ++digit) {
    text[output++] = number[digit];
    const i32 remaining = count - digit - 1;
    if (remaining != 0 && remaining % 3 == 0) {
      text[output++] = separator;
    }
  }
  text[output] = '\0';
}

// from saga legoapi/menus/core/text.cpp
// FUNCTION: LEGOBATMAN 0x0059dc80
void Text_MakeScore(u32 score, char *text) {
  char digits[64];
  char *end = &digits[63];
  char *first = end - 1;
  *end = '\0';
  *first = static_cast<char>('0' + score % 10);
  score /= 10;
  while (score != 0) {
    *--first = static_cast<char>('0' + score % 10);
    score /= 10;
  }

  Text_InsertCommasIntoNumber(first, text, static_cast<i32>(end - first));
}

// FUNCTION: LEGOBATMAN 0x0059dd10
void Text_MakeTime(float time, i32 show_hours, i32 show_minutes,
                   i32 show_centiseconds, char *text) {
  if (time < 0.0f)
    time = 0.0f;

  i32 hours;
  i32 minutes;
  if (show_hours != 0) {
    hours = static_cast<i32>(time / 3600.0f);
    minutes = static_cast<i32>(NuFmod(time / 60.0f, 60.0f));
  } else {
    hours = 0;
    minutes = static_cast<i32>(time / 60.0f);
  }

  i32 seconds;
  if (show_hours != 0 || show_minutes != 0) {
    seconds = static_cast<i32>(NuFmod(time, 60.0f));
  } else {
    seconds = static_cast<i32>(time);
  }
  const i32 centiseconds = static_cast<i32>(NuFmod(time, 1.0f) * 100.0f);

  if (text == 0) {
    return;
  }

  if (show_hours != 0) {
    if (show_centiseconds != 0) {
      sprintf(text, "%i:%.2i:%.2i.%.2i", hours, minutes, seconds, centiseconds);
    } else {
      sprintf(text, "%i:%.2i:%.2i", hours, minutes, seconds);
    }
  } else if (show_minutes != 0) {
    if (show_centiseconds != 0) {
      sprintf(text, "%i:%.2i.%.2i", minutes, seconds, centiseconds);
    } else {
      sprintf(text, "%i:%.2i", minutes, seconds);
    }
  } else if (show_centiseconds != 0) {
    sprintf(text, "%i.%.2i", seconds, centiseconds);
  } else {
    sprintf(text, "%i", seconds);
  }
}

// The library's copy, which reads its own tables, is in
// gameapi/unk_005d4570.cpp.
// FUNCTION: LEGOBATMAN 0x0059dea0
void Batman_Text_ExpandAllButtonStrings(char *src, char *dst) {
  char button[0x40];
  char name[0x100];
  i32 n;
  i32 len;
  *dst = 0;
  while (*src) {
    if (*src == '[') {
      name[0] = *src;
      for (n = 1; src[n] && src[n] != ']'; n++) {
        name[n] = src[n];
      }
      if (src[n]) {
        name[n] = ']';
        name[++n] = 0;
        len = NuStrLen(name);
        if (len > 0 && Text_ExpandButtonString(name, button)) {
          char *b = button;
          while (*b) {
            *dst = *b;
            dst[1] = 0;
            dst++;
            b++;
          }
          NuStrCat(dst, button);
          src += len;
          continue;
        }
      }
      *dst = *src;
      dst[1] = 0;
      dst++;
      src++;
    } else {
      *dst = *src;
      dst[1] = 0;
      dst++;
      src++;
    }
  }
  *dst = 0;
}

// from saga-pc legoapi/text.cpp
// FUNCTION: LEGOBATMAN 0x0059dfc0
i32 Text_StripComments(char *text, char *dest, i32 separators) {
  i32 count = 0;
  char *end = text + NuStrLen(text);

  while (text <= end) {
    char character = *text;
    if (character == ';' || character == '#' ||
        (character == '/' && *++text == '/')) {
      ++text;
      while ((character = *text) != '\r' && character != '\n' &&
             character != '\0') {
        ++text;
      }
    }
    character = *text++;
    if (separators != 0 && (character == '=' || character == ',')) {
      character = ' ';
    }
    *dest++ = character;
    ++count;
  }
  *dest = '\0';
  return count;
}

f32 NuQFntPrintJustifiedW(VUFNT *, u16 *, f32, f32, f32, f32, f32, f32, f32,
                          u32, struct numtx_s *);

void NuQFntSetJustifiedTolerances(f32 squash, f32 stretch);

void Text3DStringEncode(char *source, u16 *destination);

void NuQFntSetSpaceWidth(VUFNT *, f32);

void SetQFont2D(void);

// from saga-pc legoapi/text.cpp
// FUNCTION: LEGOBATMAN 0x0059e050
void IntroText_SetTextID(i32 id) {
  if (id > 0 && TTab[id] != NULL) {
    INTROTEXT_ID = id;
  }
}

// from saga-pc legoapi/text.cpp
// FUNCTION: LEGOBATMAN 0x0059e070
void IntroText_Draw(f32 alpha) {
  u16 encoded[128];
  u32 colour;
  if (INTROTEXT_ID == -1) {
    return;
  }
  SetQFont2D();
  NuQFntSetSpaceWidth(QFont2D, 8.0f);
  Text3DStringEncode(TTab[INTROTEXT_ID], encoded);
  NuQFntSetJustifiedTolerances(1.0f, 1.0f);
  colour = ((u32)((f64)alpha * 128.0) << 24) | 0x7f5f00;
  NuQFntPrintJustifiedW(QFont2D, encoded, -0.85f, INTROTEXT_Y, 1.0f,
                        INTROTEXT_SCALE, INTROTEXT_SCALE, 1.7f, 1.0f, colour,
                        NULL);
}

// GLOBAL: LEGOBATMAN 0x00ad7460
extern f32 TextCrawlTime;

extern i32 AREACOUNT;

// from saga-pc legoapi/text.cpp
// FUNCTION: LEGOBATMAN 0x0059e180
void TextCrawl_Init(TEXTCRAWL *crawl, i32 id, i32 reset) {
  if (crawl == NULL || QFont3DZ == NULL) {
    return;
  }
  TextCrawlCurrent = crawl;
  crawl->area = (i8)(id >= 0 && id < AREACOUNT ? id : -1);
  NuMtxSetRotationX(&TextCrawlMatrix, TextCrawlRotateX);
  NuMtxRotateY(&TextCrawlMatrix, TextCrawlRotateY);
  NuMtxRotateZ(&TextCrawlMatrix, TextCrawlRotateZ);
  NuMtxTranslate(&TextCrawlMatrix, &TextCrawlOffset);
  if (reset != 0) {
    TextCrawlTime = 0.0f;
  }
}

struct TextCrawlArea { // size 0xbc
  char pad0[0x78];
  i16 name_id; // 0x78
  char pad7a[2];
  i32 flags; // 0x7c
  char pad80[0x8e - 0x80];
  i8 episode_index; // 0x8e
  i8 area_index;    // 0x8f
  char pad90[0xa0 - 0x90];
  i16 text_id;        // 0xa0
  u8 paragraph_count; // 0xa2
  char pada3[0xbc - 0xa3];
};
struct TextCrawlEpisode { // size 0x20
  i16 name_id;            // 0x0
  i16 text_id;            // 0x2
  char pad4[0x20 - 4];
};
struct TextCrawlMission {
  char pad0[4];
  i16 name_id; // 0x4
  i16 text_id; // 0x6
};
struct MISSIONSYS_s;

struct MISSIONDATA_s *Mission_Active(MISSIONSYS_s *ms);
NUMTX *NuCameraGetMtx(void);
void NuQFntSet(VUFNT *font);
void NuQFntSetMtx(VUFNT *font, NUMTX *mtx);
void NuQFntPushPrintMode(u32 mode);
void NuQFntPopPrintMode(void);
i32 NuQFntSetCoordinateSystem(i32 mode);
void NuQFntSetColour(VUFNT *font, u32 colour);
void NuQFntSetScale(VUFNT *font, f32 x_scale, f32 y_scale);
f32 NuQFntPrintLenW(VUFNT *font, u16 *str);
void NuQFntMove(VUFNT *font, f32 x, f32 y, f32 z);
void NuQFntPrintW(VUFNT *font, u16 *text);
f32 NuQFntHeight(VUFNT *font);

// GLOBAL: LEGOBATMAN 0x00aca554
struct AREADATA_s;
extern AREADATA_s *ADataList;
struct EDATA_s;
// GLOBAL: LEGOBATMAN 0x00ad11c0
extern EDATA_s *EDataList;
// GLOBAL: LEGOBATMAN 0x00ad1178
extern i32 Arcade;
// GLOBAL: LEGOBATMAN 0x0093f57c
extern i32 Arcade_TextCrawlID;
// GLOBAL: LEGOBATMAN 0x0093f580
extern i32 Arcade_TextCrawlParagraphs;

// from saga-pc legoapi/text.cpp
// FUNCTION: LEGOBATMAN 0x0059e210
void TextCrawl_Draw(f32 dt, i32 paragraphs, f32 alpha, char *text) {
  TextCrawlArea *area;
  TextCrawlMission *mission;
  i32 body_text_id;
  i32 episode_index;
  i32 area_index;
  i32 paragraph_count;
  char *lines[4];
  char chapter_buffer[0x40];
  NUMTX matrix;
  f32 colour_scale;
  f32 alpha_scale;
  f32 y;
  i32 red;
  i32 green;
  u32 colour;
  u16 encoded[1024];
  i32 i;

  if (TextCrawlCurrent == NULL || QFont3DZ == NULL) {
    return;
  }
  NuQFntSetJustifiedTolerances(1.2f, 1.2f);
  if (paragraphs == 0 && TextCrawlTime >= 60.0) {
    return;
  }
  if (TextCrawlCurrent->area != -1) {
    area = &((TextCrawlArea *)ADataList)[TextCrawlCurrent->area];
    body_text_id = area->text_id;
    episode_index = area->episode_index;
    area_index = area->area_index;
  } else {
    area = NULL;
    body_text_id = -1;
    area_index = -1;
    episode_index = -1;
  }
  lines[0] = NULL;
  lines[1] = NULL;
  lines[2] = NULL;
  lines[3] = NULL;
  paragraph_count = 0;
  if (text != NULL) {
    lines[0] = text;
    body_text_id = -1;
  } else {
    mission = (TextCrawlMission *)Mission_Active(NULL);
    if (mission != NULL) {
      i32 name_id = mission->name_id;
      if (name_id != -1 && TTab[name_id] != NULL) {
        lines[3] = TTab[name_id];
      }
      body_text_id = mission->text_id;
      paragraph_count = 3;
    } else if (Arcade != 0) {
      if (area != NULL && area->name_id != -1) {
        lines[3] = TTab[area->name_id];
      }
      body_text_id = Arcade_TextCrawlID;
      paragraph_count = Arcade_TextCrawlParagraphs;
    } else {
      if (episode_index != -1) {
        if (((TextCrawlEpisode *)EDataList)[episode_index].name_id != -1) {
          lines[0] =
              TTab[((TextCrawlEpisode *)EDataList)[episode_index].name_id];
        }
        if (((TextCrawlEpisode *)EDataList)[episode_index].text_id != -1) {
          lines[1] =
              TTab[((TextCrawlEpisode *)EDataList)[episode_index].text_id];
        }
      } else {
        if (area != NULL && area->name_id != -1) {
          lines[3] = TTab[area->name_id];
        }
      }
      if (episode_index != -1 && area_index != -1) {
        if (area->flags & 4) {
          if (area->flags & 1) {
            if (TextCrawlCurrent->vehicle_bonus_text != NULL) {
              lines[2] = TTab[*TextCrawlCurrent->vehicle_bonus_text];
            }
          } else {
            if (TextCrawlCurrent->character_bonus_text != NULL) {
              lines[2] = TTab[*TextCrawlCurrent->character_bonus_text];
            }
          }
        } else {
          if (TextCrawlCurrent->heading_text != NULL) {
            sprintf(chapter_buffer, "%s %i",
                    TTab[*TextCrawlCurrent->heading_text], area_index + 1);
            lines[2] = chapter_buffer;
          }
        }
        if (area->name_id != -1) {
          lines[3] = TTab[area->name_id];
        }
      }
    }
  }
  TextCrawlTime += dt;
  if (TextCrawlTime >= 60.0) {
    if (paragraphs == 0) {
      return;
    }
    TextCrawlTime = 0.0f;
  }
  NuMtxMul(&matrix, &TextCrawlMatrix, NuCameraGetMtx());
  NuQFntSet(QFont3DZ);
  NuQFntSetMtx(QFont3DZ, &matrix);
  NuQFntPushPrintMode(4);
  NuQFntSetCoordinateSystem(4);
  alpha_scale = 128.0f;
  red = TextCrawlRed;
  green = TextCrawlGreen;
  if (paragraphs == 0 && TextCrawlTime >= 55.0) {
    colour_scale = (f32)(1.0 - (TextCrawlTime - 55.0) / 5.0);
    alpha_scale = (f32)(128.0 * colour_scale);
    green = (i32)(TextCrawlGreen * colour_scale);
    red = (i32)(TextCrawlRed * colour_scale);
  }
  colour = ((((((u32)(alpha_scale * alpha) << 8) | (u8)red) << 8) | (u8)green)
            << 8) |
           (u8)TextCrawlBlue;
  NuQFntSetColour(QFont3DZ, colour);
  y = (f32)(TextCrawlTime * (f64)0.4f - 4.5);
  if (lines[0] != NULL) {
    if (text != NULL && NuStrCmp(text, "?") == 0) {
      NuQFntSetScale(QFont3DZ, (f32)(TextCrawlScaleX * 2.0),
                     (f32)(TextCrawlScaleY * 3.0));
    } else {
      NuQFntSetScale(QFont3DZ, TextCrawlScaleX, TextCrawlScaleY);
    }
    Text3DStringEncode(lines[0], encoded);
    NuQFntMove(QFont3DZ, (f32)(-NuQFntPrintLenW(QFont3DZ, encoded) * 0.5), y,
               0.0f);
    NuQFntPrintW(QFont3DZ, encoded);
    y = (f32)(y + NuQFntHeight(QFont3DZ) * 1.5);
  }
  if (lines[1] != NULL) {
    NuQFntSetScale(QFont3DZ, TextCrawlScaleX, (f32)(TextCrawlScaleY * 2.0));
    Text3DStringEncode(lines[1], encoded);
    NuQFntMove(QFont3DZ, (f32)(-NuQFntPrintLenW(QFont3DZ, encoded) * 0.5), y,
               0.0f);
    NuQFntPrintW(QFont3DZ, encoded);
    y = (f32)(y + NuQFntHeight(QFont3DZ) * 1.5);
  }
  if (lines[2] != NULL) {
    NuQFntSetScale(QFont3DZ, TextCrawlScaleX, TextCrawlScaleY);
    Text3DStringEncode(lines[2], encoded);
    NuQFntMove(QFont3DZ, (f32)(-NuQFntPrintLenW(QFont3DZ, encoded) * 0.5), y,
               0.0f);
    NuQFntPrintW(QFont3DZ, encoded);
    y = (f32)(y + NuQFntHeight(QFont3DZ) * 1.5);
  }
  if (lines[3] != NULL) {
    NuQFntSetScale(QFont3DZ, TextCrawlScaleX, (f32)(TextCrawlScaleY * 2.0));
    Text3DStringEncode(lines[3], encoded);
    NuQFntMove(QFont3DZ, (f32)(-NuQFntPrintLenW(QFont3DZ, encoded) * 0.5), y,
               0.0f);
    NuQFntPrintW(QFont3DZ, encoded);
    y = (f32)(y + NuQFntHeight(QFont3DZ) * 1.5);
  }
  if (body_text_id != -1) {
    NuQFntSetScale(QFont3DZ, TextCrawlScaleX, TextCrawlScaleY);
    if (paragraph_count == 0) {
      if (area != NULL) {
        paragraph_count = area->paragraph_count;
      } else {
        paragraph_count = TextCrawlCurrent->paragraph_count;
      }
    }
    for (i = 0; i < paragraph_count; i++) {
      if (TTab[body_text_id + i] == NULL || *TTab[body_text_id + i] == '\0') {
        break;
      }
      Text3DStringEncode(TTab[body_text_id + i], encoded);
      y += NuQFntPrintJustifiedW(
          QFont3DZ, encoded, (f32)(-TextCrawlLineWidth * 0.5), y, 0.0f,
          TextCrawlScaleX, TextCrawlScaleY, TextCrawlLineWidth,
          TextCrawlLineSpacing, colour, &matrix);
      y += NuQFntHeight(QFont3DZ);
    }
  }
  NuQFntPopPrintMode();
}

struct TextViewPad {
  u32 pad0;
  u32 buttons_held; // 0x04
};

struct TextViewPlayer {
  u8 pad0[0x112c];
  TextViewPad *pad; // 0x112c
};

struct MENU_s {
  u8 pad0[0x0a];
  i16 selected_row; // 0x0a
  u8 pad0c[2];
  i16 first_row; // 0x0e
  u8 pad10[2];
  i16 last_row; // 0x12
  u8 pad14[0x34 - 0x14];
  i32 selected_item; // 0x34
  u8 pad38[0x68 - 0x38];
  i32 cancel_pressed; // 0x68
  i32 up_held;        // 0x6c
  i32 down_held;      // 0x70
  u8 pad74[0x90 - 0x74];
  f32 item_scale; // 0x90
  f32 draw_x;     // 0x94
  f32 draw_y;     // 0x98
  u8 pad9c[0xa4 - 0x9c];
  f32 centre_offset; // 0xa4
};

struct GameObject_s;
extern GameObject_s *Player[8];
void BackupMenu(void);

// from saga-pc legoapi/text.cpp
// FUNCTION: LEGOBATMAN 0x0059ea40
void MenuUpdateViewTextStrings(MENU_s *menu) {
  if (menu->cancel_pressed != 0) {
    BackupMenu();
    return;
  }
  if ((Player[0] == NULL || (((TextViewPlayer *)Player[0])->pad->buttons_held &
                             g_unk0095f778) == 0) &&
      (Player[1] == NULL || (((TextViewPlayer *)Player[1])->pad->buttons_held &
                             g_unk0095f778) == 0)) {
    return;
  }
  if (menu->up_held != 0) {
    menu->selected_row -= 5;
    if (menu->selected_row < menu->first_row) {
      menu->selected_row = menu->last_row;
    }
    menu->selected_item = menu->selected_row - menu->first_row;
  } else if (menu->down_held != 0) {
    menu->selected_row += 5;
    if (menu->selected_row > menu->last_row) {
      menu->selected_row = menu->first_row;
    }
    menu->selected_item = menu->selected_row - menu->first_row;
  }
}

// GLOBAL: LEGOBATMAN 0x0099e3cc
extern f32 MENUDY;
// GLOBAL: LEGOBATMAN 0x0099e3dc
extern f32 dme_sx;
// GLOBAL: LEGOBATMAN 0x0099e3e0
extern f32 dme_sy;
// GLOBAL: LEGOBATMAN 0x00ad735c
extern i32 dme_align;
// GLOBAL: LEGOBATMAN 0x00ad72c8
extern i32 MenuStopDraw;
// GLOBAL: LEGOBATMAN 0x00ad6974
extern i32 menu_flash;
// GLOBAL: LEGOBATMAN 0x00ad7314
extern f32 menu_pulsate;
// GLOBAL: LEGOBATMAN 0x00ad7355
extern u8 MENUFLASH0R;
// GLOBAL: LEGOBATMAN 0x0099e3d7
extern u8 MENUFLASH0G;
// GLOBAL: LEGOBATMAN 0x0099e3d8
extern u8 MENUFLASH0B;
// GLOBAL: LEGOBATMAN 0x0099e3d9
extern u8 MENUFLASH1R;
// GLOBAL: LEGOBATMAN 0x00ad7356
extern u8 MENUFLASH1G;
// GLOBAL: LEGOBATMAN 0x0099e3da
extern u8 MENUFLASH1B;
// GLOBAL: LEGOBATMAN 0x00ad7351
extern u8 MENUENTRYR;
// GLOBAL: LEGOBATMAN 0x0099e3d2
extern u8 MENUENTRYG;
// GLOBAL: LEGOBATMAN 0x0099e3d3
extern u8 MENUENTRYB;
// GLOBAL: LEGOBATMAN 0x00ad6971
extern u8 dme_r;
// GLOBAL: LEGOBATMAN 0x00ad6972
extern u8 dme_g;
// GLOBAL: LEGOBATMAN 0x00ad6970
extern u8 dme_b;
// GLOBAL: LEGOBATMAN 0x00ad7358
extern i32 dme_rgb;
// GLOBAL: LEGOBATMAN 0x0099e3c4
extern f32 MenuTextScale;
// GLOBAL: LEGOBATMAN 0x00ad7304
extern i32 MenuA;

void GameDrawMenuEntry(struct menu_s *menu_, char *text);
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                            f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                            u8 green, u8 blue, f32 max_width, i32 max_lines,
                            void *message_box, i32 suppress_draw, i32 alpha);

// from saga-pc legoapi/text.cpp
// FUNCTION: LEGOBATMAN 0x0059eae0
void MenuDrawViewTextStrings(MENU_s *menu) {
  char text[2048];
  i32 i;
  menu->item_scale = 2.0f;
  menu->centre_offset = MENUDY * 2.0f;
  menu->draw_x = -0.75f;
  menu->draw_y = (f32)-menu->selected_row * menu->centre_offset;
  for (i = 0; i < Text_MaxStrings_Overall; ++i) {
    f32 y;
    i32 red;
    i32 green;
    i32 blue;
    dme_sx = 0.6f;
    dme_sy = menu->item_scale;
    dme_align = 0;
    GameDrawMenuEntry((struct menu_s *)menu, " ");
    y = menu->draw_y - menu->centre_offset;
    if (MenuStopDraw != 0) {
      continue;
    }
    if (!(y >= -1.25f && y < 1.25f)) {
      continue;
    }
    if ((Text_StringBits[i / 32] & (1U << (i & 31))) != 0) {
      if (i == menu->selected_item) {
        if (menu_flash != 0) {
          red = MENUFLASH0R;
          green = MENUFLASH0G;
          blue = MENUFLASH0B;
        } else {
          red = MENUFLASH1R;
          green = MENUFLASH1G;
          blue = MENUFLASH1B;
        }
        if (menu_pulsate > 0.0f) {
          red = (i32)(MENUFLASH0R * (f64)menu_pulsate +
                      MENUFLASH1R * (1.0 - menu_pulsate));
          green = (i32)(MENUFLASH0G * (f64)menu_pulsate +
                        MENUFLASH1G * (1.0 - menu_pulsate));
          blue = (i32)(MENUFLASH0B * (f64)menu_pulsate +
                       MENUFLASH1B * (1.0 - menu_pulsate));
        }
      } else {
        red = MENUENTRYR;
        green = MENUENTRYG;
        blue = MENUENTRYB;
      }
    } else {
      if (i == menu->selected_item) {
        if (menu_flash != 0) {
          red = green = blue = 255;
        } else {
          red = 255;
          green = 191;
          blue = 0;
        }
      } else {
        red = 255;
        green = blue = 0;
      }
    }
    dme_r = (u8)red;
    dme_g = (u8)green;
    dme_b = (u8)blue;
    dme_rgb = 1;
    sprintf(text, "%i", i);
    SmartTextEx(text, -0.76f, y, 1.0f, MenuTextScale, MenuTextScale,
                MenuTextScale, 8, red, green, blue, 0.09000003f, 1, NULL, 0,
                MenuA);
    if (TTab[i] != NULL) {
      dme_rgb = 1;
      Batman_Text_ExpandAllButtonStrings(TTab[i], text);
      SmartTextEx(text, -0.74f, y, 1.0f, MenuTextScale, MenuTextScale,
                  MenuTextScale, 2, red, green, blue, 1.59f, 2, NULL, 0, MenuA);
    }
  }
}

struct TextResetView {
  char pad0[0x53ac];
  i32 enabled;
};
// GLOBAL: LEGOBATMAN 0x00ad7434
extern struct vufnt_s *QFont2D;
// GLOBAL: LEGOBATMAN 0x0099efe4
extern f32 TextScaleX;
// GLOBAL: LEGOBATMAN 0x0099efe8
extern f32 TextScaleY;
extern i32 Unk0099f070;
extern i32 g_unk0099f074;
extern i32 Unk0099f078;
void SetUnk00ad7448(i32 v);

struct TextFontView {
  char pad0[0x53ac];
  VUFNT *font;
};
void NuQFntSet(VUFNT *font);

// FUNCTION: LEGOBATMAN 0x0059ee70
i32 Text_SelectFont(TextFontView *t) {
  if (t->font) {
    NuQFntSet(t->font);
    SetUnk00ad7448((i32)t->font);
    NuQFntSetSpaceWidth(t->font, 24.0f);
    g_unk0095ebcc = TextScaleX;
    g_unk0095ebd0 = TextScaleY;
    Unk0099f070 = 0xff;
    g_unk0099f074 = 0xff;
    Unk0099f078 = 0xff;
    TextScaleX = TextScaleX * g_unk0095ebd4;
    TextScaleY = TextScaleY * g_unk0095ebd8;
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0059ef00
void TextResetState_0059ef00(TextResetView *view) {
  if (view->enabled != 0) {
    SetUnk00ad7448((i32)QFont2D);
    SetQFont2D();
    TextScaleX = g_unk0095ebcc;
    Unk0099f070 = -1;
    TextScaleY = g_unk0095ebd0;
    g_unk0099f074 = -1;
    Unk0099f078 = -1;
  }
}

// FUNCTION: LEGOBATMAN 0x005a0fa0
static f32 NuSinApprox(i32 angle);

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
TIMER g_unk00a96040;
// GLOBAL: LEGOBATMAN 0x00a95fd0
TIMER g_unk00a95fd0;
// GLOBAL: LEGOBATMAN 0x009cca68
extern i32 g_unk009cca68;
// GLOBAL: LEGOBATMAN 0x00a9607c
extern f32 g_unk00a9607c;

extern i32 Paused;
extern i32 screendump;
TIMER PauseTimer;
TIMER g_unk00a96060;
struct TIMER_s;
TIMER_s JoinInTimer;
extern i32 CUTSTOPGAME;
extern i32 g_unk00a97d34;
extern GameObject_s *Player[8];
TIMER g_unk00a95fa4;
TIMER g_unk00a96050;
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
TIMER g_unk00a95ff0;
extern i32 menu_flash;
// GLOBAL: LEGOBATMAN 0x00a97c58
extern f32 MainRenderTargetTime;
extern f32 MainRenderTime;

static inline f32 GameTimingPromptTarget(i32 menu) {
  if (g_unk009630cc != -1 && menu == g_unk009630cc)
    return 0.0f;
  if (MenuAutosaveBusyCheck() != 0)
    return 0.0f;
  return g_unk00aca83c > 0.0f ? 1.0f : 0.0f;
}

// from saga-pc legoapi/timing.cpp (GameTiming)
// FUNCTION: LEGOBATMAN 0x005a1100
void FUN_005a1100(GameTimingWorld *world, f32 *game_time) {
  i32 menu = GetMenuID();
  if (g_unk00aca83c > 0.0f)
    g_unk00aca83c -= FRAMETIME;
  g_unk00aca890 = SeekLinearF(g_unk00aca890, GameTimingPromptTarget(menu),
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
MAINFRAMECOUNTERS MainFrameCounters;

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
