// batman/pcsettingsmanager_unk.cpp: PCSettingsManager (Mac symbols);
// between pcbatman.cpp and pcapi.cpp by link order, file name unproven.

#include <stdio.h>

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "batman_types.h"

struct PadAutoCfgDevice {
  char pad0[0x4e34];
};
struct PadAutoCfg {
  char pad0[0x5e];
  i16 key;
};
struct PadAutoCfgRuntime {
  char pad0[0x4e34];
  struct Dev {
    i32 kind;
    char pad4[0x28 - 4];
    u8 action_keys_active;
    char pad29[0x17c - 0x29];
  } devices[14];
  char pad_after[0x6604 - 0x4e34 - 14 * 0x17c];
  i32 preferred_key;
  PadAutoCfg *FindConfig(u8 mask, i32 port, i32 key);
  void InstallConfig(PadAutoCfg *c, i32 pad, i32 key, i32 a, i32 b);
  void AutoConfigurePads(i32 count);
};
extern PadAutoCfgRuntime *g_inputRemap_pad;
int NuPadUnk006d5df0(int i);
void NuPadMapPlayerToPort(int player, int port);
void NuPadSetConnected(int pad, char connected);

// FUNCTION: LEGOBATMAN 0x00523b60
void PadAutoCfgRuntime::AutoConfigurePads(i32 count) {
  i32 device = 0;
  for (i32 pad = 0; pad < count; ++pad) {
    i32 linked = NuPadUnk006d5df0(pad);
    for (; device < 14; ++device) {
      if (devices[device].kind != 0 &&
          (device < 10 || device > 13 || devices[device].action_keys_active)) {
        if (device != linked) {
          NuPadMapPlayerToPort(pad, device);
          NuPadSetConnected(device, 1);
          PadAutoCfg *config = FindConfig(7, device, preferred_key);
          if (!config) {
            config = FindConfig(7, device, -1);
          }
          if (config) {
            InstallConfig(config, device, config->key, 0, 0);
          }
        }
        ++device;
        break;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005240c0
extern "C" void NuPadAutoConfigure(i32 count) {
  g_inputRemap_pad->AutoConfigurePads(count);
}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005240e0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

typedef struct nufpar_s NUFPAR;

// 0x006dd150; the legacy keys point straight at it. Name by Mac order
// (NuFParGetInt, NuFParGetOptionalInt, NuFParGetIntRDP).
i32 NuFParGetIntRDP(NUFPAR *parser);

// Settings the xRead* keyword parsers fill. The base is inferred: FileVersion
// is read first and the rest follow from +0x40c.
struct PCSettingsManager {
  i32 file_version; // 0x0
  u8 pad4[0x40c - 0x4];
  i32 screen_width;        // 0x40c
  i32 screen_height;       // 0x410
  i32 window_width;        // 0x414
  i32 window_height;       // 0x418
  i32 window_left;         // 0x41c
  i32 window_top;          // 0x420
  i32 screen_refresh_rate; // 0x424
  bool vertical_sync;      // 0x428
  u8 pad429[0x42c - 0x429];
  i32 fsaa;                      // 0x42c
  i32 widescreen;                // 0x430
  i32 texture_quality;           // 0x434
  bool force_multithreaded_d3_d; // 0x438
  bool ignore_vendor_presets;    // 0x439
  u8 pad43a[0x440 - 0x43a];
  i32 sfxvolume;      // 0x440
  i32 music_volume;   // 0x444
  i32 master_volume;  // 0x448
  bool music_enabled; // 0x44c
  u8 pad44d[0x450 - 0x44d];
  i32 mouse_sensitivity; // 0x450
  bool invert_y;         // 0x454
  bool vibration;        // 0x455
  u8 pad456[0x457 - 0x456];
  bool bloom_enabled; // 0x457
  u8 pad458[0x45a - 0x458];
  bool dof_enabled; // 0x45a
  u8 pad45b[0x460 - 0x45b];
  i32 desired_shadow_method; // 0x460
  bool shadows_enabled;      // 0x464
  u8 pad465[0x46c - 0x465];
  i32 desired_dynamic_light_quality; // 0x46c
  u8 pad470[0x472 - 0x470];
  bool speed_blur_enabled; // 0x472
  u8 pad473[0x474 - 0x473];
  bool process_colour_enabled; // 0x474
  u8 pad475[0x476 - 0x475];
  bool edge_aaenabled; // 0x476
  u8 pad477[0x478 - 0x477];
  bool ssaoenabled; // 0x478
  u8 pad479[0x47a - 0x479];
  bool allow_vendor_extensions; // 0x47a
  bool use_hires;               // 0x47b
  bool use_hires_pending;       // 0x47c
  u8 pad47d[0x480 - 0x47d];
  i32 force_shader_model; // 0x480

  static void xReadFileVersion(NUFPAR *parser);
  static void xReadScreenWidth(NUFPAR *parser);
  static void xReadScreenHeight(NUFPAR *parser);
  static void xReadWindowWidth(NUFPAR *parser);
  static void xReadWindowHeight(NUFPAR *parser);
  static void xReadWindowLeft(NUFPAR *parser);
  static void xReadWindowTop(NUFPAR *parser);
  static void xReadScreenRefreshRate(NUFPAR *parser);
  static void xReadVerticalSync(NUFPAR *parser);
  static void xReadFSAA(NUFPAR *parser);
  static void xReadWidescreen(NUFPAR *parser);
  static void xReadTextureQuality(NUFPAR *parser);
  static void xReadForceMultithreadedD3D(NUFPAR *parser);
  static void xReadIgnoreVendorPresets(NUFPAR *parser);
  static void xReadSFXVolume(NUFPAR *parser);
  static void xReadMusicVolume(NUFPAR *parser);
  static void xReadMasterVolume(NUFPAR *parser);
  static void xReadMusicEnabled(NUFPAR *parser);
  static void xReadMouseSensitivity(NUFPAR *parser);
  static void xReadInvertY(NUFPAR *parser);
  static void xReadVibration(NUFPAR *parser);
  static void xReadBloomEnabled(NUFPAR *parser);
  static void xReadDofEnabled(NUFPAR *parser);
  static void xReadDesiredShadowMethod(NUFPAR *parser);
  static void xReadShadowsEnabled(NUFPAR *parser);
  static void xReadDesiredDynamicLightQuality(NUFPAR *parser);
  static void xReadSpeedBlurEnabled(NUFPAR *parser);
  static void xReadProcessColourEnabled(NUFPAR *parser);
  static void xReadEdgeAAEnabled(NUFPAR *parser);
  static void xReadSSAOEnabled(NUFPAR *parser);
  static void xReadAllowVendorExtensions(NUFPAR *parser);
  static void xReadUseHires(NUFPAR *parser);
  static void xReadUseHiresPending(NUFPAR *parser);
  static void xReadForceShaderModel(NUFPAR *parser);
};

// GLOBAL: LEGOBATMAN 0x0094bc40
extern PCSettingsManager g_PCSettings;

// GLOBAL: LEGOBATMAN 0x009cfaf4
extern InputRemapClass *g_inputRemap;
// GLOBAL: LEGOBATMAN 0x009d0300
extern char g_pcInputName[];
// FUNCTION: LEGOBATMAN 0x00523740
void FUN_00523740(void) { g_inputRemap->FUN_00522d00(); }

// FUNCTION: LEGOBATMAN 0x00524070
extern "C" i32 NuPadReadOutputs(i32 port, u8 *lx, u8 *ly, u8 *rx, u8 *ry,
                                u8 *l1, u8 *l2, u8 *r1, u8 *r2, u32 *buttons,
                                u8 *unknown, i32 *flags) {
  if (g_inputRemap != 0) {
    return g_inputRemap->FUN_00523c30(port, lx, ly, rx, ry, l1, l2, r1, r2,
                                      buttons, unknown, flags);
  }
  return 0;
}

int NuPadUnk006d5df0(int i);

// FUNCTION: LEGOBATMAN 0x005235c0
extern "C" char *PcInput_GetInputName(int pad, int ctrl, int a3, int a4) {
  g_inputRemap->MakeCtrlStringEx(pad, ctrl, g_pcInputName, a3, a4, 1, 1, "()");
  return g_pcInputName;
}

// FUNCTION: LEGOBATMAN 0x00523600
extern "C" i32 PcInput_GetCtrlInputString(int pad, int ctrl, char *out) {
  InputRemapClass *remap = g_inputRemap;
  if (pad < 0)
    pad = 0;
  pad = NuPadUnk006d5df0(pad);
  if (ctrl >= 0)
    return remap->MakeCtrlStringEx(pad, ctrl, out, 0, 0, 1, 1, "()");
  *out = 0;
  return 0;
}

struct PCSettingsView {
  char pad0[0x456];
  bool flag456;
  char pad457;
  bool flag458;
  void SetFlag(bool v);
};

struct PCSettingsView2 {
  char pad0[0x430];
  i32 v430;
  void SetV(i32 v);
};
extern i32 g_unk0094c070;
extern i32 g_unk009d0efc;
extern i32 g_unk00adf658;

// FUNCTION: LEGOBATMAN 0x005246d0
void PCSettingsView2::SetV(i32 v) {
  v430 = v;
  i32 t = g_unk0094c070;
  if (t == 3)
    t = g_unk009d0efc;
  g_unk00adf658 = t;
}

// FUNCTION: LEGOBATMAN 0x00524700
void PCSettingsView::SetFlag(bool v) {
  flag456 = v;
  if (!v)
    flag458 = v;
}

// FUNCTION: LEGOBATMAN 0x00524720
void PCSettingsManager::xReadFileVersion(NUFPAR *parser) {
  g_PCSettings.file_version = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524740
void PCSettingsManager::xReadScreenWidth(NUFPAR *parser) {
  g_PCSettings.screen_width = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524760
void PCSettingsManager::xReadScreenHeight(NUFPAR *parser) {
  g_PCSettings.screen_height = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524780
void PCSettingsManager::xReadWindowWidth(NUFPAR *parser) {
  g_PCSettings.window_width = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x005247a0
void PCSettingsManager::xReadWindowHeight(NUFPAR *parser) {
  g_PCSettings.window_height = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x005247c0
void PCSettingsManager::xReadWindowLeft(NUFPAR *parser) {
  g_PCSettings.window_left = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x005247e0
void PCSettingsManager::xReadWindowTop(NUFPAR *parser) {
  g_PCSettings.window_top = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524800
void PCSettingsManager::xReadScreenRefreshRate(NUFPAR *parser) {
  g_PCSettings.screen_refresh_rate = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524820
void PCSettingsManager::xReadVerticalSync(NUFPAR *parser) {
  g_PCSettings.vertical_sync = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524840
void PCSettingsManager::xReadFSAA(NUFPAR *parser) {
  g_PCSettings.fsaa = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524860
void PCSettingsManager::xReadWidescreen(NUFPAR *parser) {
  g_PCSettings.widescreen = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524880
void PCSettingsManager::xReadTextureQuality(NUFPAR *parser) {
  g_PCSettings.texture_quality = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x005248a0
void PCSettingsManager::xReadForceMultithreadedD3D(NUFPAR *parser) {
  g_PCSettings.force_multithreaded_d3_d = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x005248c0
void PCSettingsManager::xReadIgnoreVendorPresets(NUFPAR *parser) {
  g_PCSettings.ignore_vendor_presets = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x005248e0
void PCSettingsManager::xReadSFXVolume(NUFPAR *parser) {
  g_PCSettings.sfxvolume = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524900
void PCSettingsManager::xReadMusicVolume(NUFPAR *parser) {
  g_PCSettings.music_volume = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524920
void PCSettingsManager::xReadMasterVolume(NUFPAR *parser) {
  g_PCSettings.master_volume = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524940
void PCSettingsManager::xReadMusicEnabled(NUFPAR *parser) {
  g_PCSettings.music_enabled = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524960
void PCSettingsManager::xReadMouseSensitivity(NUFPAR *parser) {
  g_PCSettings.mouse_sensitivity = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524980
void PCSettingsManager::xReadInvertY(NUFPAR *parser) {
  g_PCSettings.invert_y = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x005249a0
void PCSettingsManager::xReadVibration(NUFPAR *parser) {
  g_PCSettings.vibration = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x005249c0
void PCSettingsManager::xReadBloomEnabled(NUFPAR *parser) {
  g_PCSettings.bloom_enabled = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x005249e0
void PCSettingsManager::xReadDofEnabled(NUFPAR *parser) {
  g_PCSettings.dof_enabled = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524a00
void PCSettingsManager::xReadDesiredShadowMethod(NUFPAR *parser) {
  g_PCSettings.desired_shadow_method = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524a20
void PCSettingsManager::xReadShadowsEnabled(NUFPAR *parser) {
  g_PCSettings.shadows_enabled = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524a40
void PCSettingsManager::xReadDesiredDynamicLightQuality(NUFPAR *parser) {
  g_PCSettings.desired_dynamic_light_quality = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524a60
void PCSettingsManager::xReadSpeedBlurEnabled(NUFPAR *parser) {
  g_PCSettings.speed_blur_enabled = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524a80
void PCSettingsManager::xReadProcessColourEnabled(NUFPAR *parser) {
  g_PCSettings.process_colour_enabled = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524aa0
void PCSettingsManager::xReadEdgeAAEnabled(NUFPAR *parser) {
  g_PCSettings.edge_aaenabled = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524ac0
void PCSettingsManager::xReadSSAOEnabled(NUFPAR *parser) {
  g_PCSettings.ssaoenabled = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524ae0
void PCSettingsManager::xReadAllowVendorExtensions(NUFPAR *parser) {
  g_PCSettings.allow_vendor_extensions = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524b00
void PCSettingsManager::xReadUseHires(NUFPAR *parser) {
  g_PCSettings.use_hires = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524b20
void PCSettingsManager::xReadUseHiresPending(NUFPAR *parser) {
  g_PCSettings.use_hires_pending = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524b40
void PCSettingsManager::xReadForceShaderModel(NUFPAR *parser) {
  g_PCSettings.force_shader_model = NuFParGetIntRDP(parser);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_pcsettingsmanager_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
}

extern u8 g_unk0094c0bb;

extern i32 g_unk009d0ed8;
extern i32 g_unk009d0edc;
extern i32 g_unk009d0ee0;

struct UnkSettingsClamp {
  char pad0[0x40c];
  i32 f40c;
  i32 f410;
  i32 f414;
  i32 f418;
  char pad41c[8];
  i32 f424;
  char pad428[4];
  i32 f42c;
  i32 f430;
  i32 f434;
  char pad438[8];
  i32 f440;
  i32 f444;
  i32 f448;
  char pad44c[0x10];
  i32 f45c;
  i32 f460;
  char pad464[4];
  i32 f468;
  i32 f46c;
  char pad470[0x10];
  i32 f480;
  void Validate();
};

// FUNCTION: LEGOBATMAN 0x00524b70
void UnkSettingsClamp::Validate() {
  if (f40c <= 0)
    f40c = g_unk009d0ed8;
  if (f410 <= 0)
    f410 = g_unk009d0edc;
  if (f414 <= 0)
    f414 = f40c;
  if (f418 <= 0)
    f418 = f410;
  if (f424 < 0)
    f424 = g_unk009d0ee0;
  if (f42c < 0 || f42c >= 5)
    f42c = 0;
  if (f430 < 0 || f430 > 3)
    f430 = 3;
  if (f434 < 0 || f434 >= 2)
    f434 = 1;
  if (f440 < 0 || f440 > 10)
    f440 = 10;
  if (f444 < 0 || f444 > 10)
    f444 = 10;
  if (f448 < 0 || f448 > 10)
    f448 = 10;
  if (f45c < 0 || f45c >= 3)
    f45c = 2;
  if (f460 < 0 || f460 >= 3)
    f460 = 2;
  if (f468 < 0 || f468 >= 3)
    f468 = 2;
  if (f46c < 0 || f46c >= 3)
    f46c = 2;
  if (f480 < 0 || f480 > 3)
    f480 = 0;
}

// FUNCTION: LEGOBATMAN 0x00524cf0
bool IsUnk0094c0bbSet(void) { return g_unk0094c0bb != 0; }

#include <string.h>

void PcCreateUserFolder(char *path);
struct PcCfgView {
  char pad0[4];
  char path[0x400];
  void *p404;
  u8 f408;
  char pad409[0x47e - 0x409];
  u8 f47e;
  void FUN_00524140();
  void FUN_00524d80(void *a, int b, u8 c);
};

// STUB: LEGOBATMAN 0x00524d80
void PcCfgView::FUN_00524d80(void *a, int b, u8 c) {
  f408 = c;
  if (!c) {
    PcCreateUserFolder(path);
    strcat(path, "pcconfig.txt");
  }
  f47e = c;
  p404 = a;
  FUN_00524140();
}

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"

NUFPAR *NuFParCreate(char *filename);
i32 NuFParPushCom(NUFPAR *parser, void *commands);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
void NuFileGetAppDirectory(char *dest);
extern "C" __declspec(dllimport) long __stdcall
RegOpenKeyExA(void *key, const char *sub, unsigned long opt, unsigned long sam,
              void **out);
extern "C" __declspec(dllimport) long __stdcall
RegQueryValueExA(void *key, const char *name, unsigned long *reserved,
                 unsigned long *type, unsigned char *data, unsigned long *size);
extern "C" __declspec(dllimport) long __stdcall RegCloseKey(void *key);
extern "C" __declspec(dllimport) long __stdcall
RegSetValueExA(void *key, const char *name, unsigned long reserved,
               unsigned long type, const unsigned char *data,
               unsigned long size);

// GLOBAL: LEGOBATMAN 0x0094ba60
extern char g_pcConfigKeywords[];

struct PcCfgLoadView {
  char pad0[4];
  char path[0x400];
  const char *p404;
  u8 f408;
  char pad409[3];
  i32 f40c;
  i32 f410;
  i32 f414;
  i32 f418;
  i32 f41c;
  i32 f420;
  i32 f424;
  u8 f428;
  char pad429[3];
  i32 f42c;
  i32 f430;
  i32 f434;
  u8 f438;
  u8 f439;
  char pad43a[2];
  i32 f43c;
  i32 f440;
  i32 f444;
  i32 f448;
  u8 f44c;
  char pad44d[3];
  i32 f450;
  u8 f454;
  u8 f455;
  char pad456;
  u8 f457;
  char pad458[2];
  u8 f45a;
  char pad45b;
  i32 f45c;
  i32 f460;
  u8 f464;
  char pad465[3];
  i32 f468;
  i32 f46c;
  char pad470[2];
  u8 f472;
  char pad473;
  u8 f474;
  char pad475;
  u8 f476;
  char pad477;
  u8 f478;
  char pad479;
  u8 f47a;
  u8 f47b;
  u8 f47c;
  char pad47d;
  u8 f47e;
  char pad47f;
  i32 f480;
  void FUN_00524140();
  void FUN_00524330();
  void FUN_00524b70();
  void FUN_00524df0();
};

// GLOBAL: LEGOBATMAN 0x0094bb90
extern i32 g_unk0094bb90; // config file version

// Writes the settings back to the config file (and the Hires registry value).
// FUNCTION: LEGOBATMAN 0x00524330
void PcCfgLoadView::FUN_00524330() {
  char buf[0x100];
  void *key;
  i32 value;
  FILE *fp;
  if (f408 != 0)
    return;
  fp = fopen(path, "w");
  if (fp == 0)
    return;
  fprintf(fp, "FileVersion                 %d\n", g_unk0094bb90);
  fprintf(fp, "ScreenWidth                 %d\n", f40c);
  fprintf(fp, "ScreenHeight                %d\n", f410);
  fprintf(fp, "WindowWidth                 %d\n", f414);
  fprintf(fp, "WindowHeight                %d\n", f418);
  fprintf(fp, "WindowLeft                  %d\n", f41c);
  fprintf(fp, "WindowTop                   %d\n", f420);
  fprintf(fp, "ScreenRefreshRate           %d\n", f424);
  fprintf(fp, "VerticalSync                %d\n", f428);
  fprintf(fp, "FSAA                        %d\n", f42c);
  fprintf(fp, "Widescreen                  %d\n", f430);
  fprintf(fp, "TextureQuality              %d\n", f434);
  fprintf(fp, "ForceMultithreadedD3D       %d\n", f438);
  fprintf(fp, "IgnoreVendorPresets         %d\n", f439);
  fprintf(fp, "SFXVolume                   %d\n", f440);
  fprintf(fp, "MusicVolume                 %d\n", f444);
  fprintf(fp, "MasterVolume                %d\n", f448);
  fprintf(fp, "MusicEnabled                %d\n", f44c != 0);
  fprintf(fp, "MouseSensitivity            %d\n", f450);
  fprintf(fp, "InvertY                     %d\n", f454);
  fprintf(fp, "Vibration                   %d\n", f455);
  fprintf(fp, "BloomEnabled                %d\n", f457 != 0);
  fprintf(fp, "DofEnabled                  %d\n", f45a != 0);
  fprintf(fp, "DesiredShadowMethod         %d\n", f460);
  fprintf(fp, "ShadowsEnabled              %d\n", f464 != 0);
  fprintf(fp, "DesiredDynamicLightQuality  %d\n", f46c);
  fprintf(fp, "SpeedBlurEnabled            %d\n", f472 != 0);
  fprintf(fp, "ProcessColourEnabled        %d\n", f474 != 0);
  fprintf(fp, "EdgeAAEnabled               %d\n", f476 != 0);
  fprintf(fp, "SSAOEnabled                 %d\n", f478 != 0);
  fprintf(fp, "AllowVendorExtensions       %d\n", f47a != 0);
  fprintf(fp, "UseHires                    %d\n", f47b != 0);
  fprintf(fp, "UseHiresPending             %d\n", f47c != 0);
  fprintf(fp, "ForceShaderModel            %d\n", f480);
  if (p404 != 0 && f47e != 0) {
    NuStrCpy(buf, "SOFTWARE\\");
    NuStrCat(buf, p404);
    if (RegOpenKeyExA((void *)0x80000001, buf, 0, 2, &key) == 0) {
      value = f47c != 0;
      RegSetValueExA(key, "Hires", 0, 4, (const unsigned char *)&value, 4);
      RegCloseKey(key);
    }
  }
  fclose(fp);
}

// FUNCTION: LEGOBATMAN 0x00524df0
void PcCfgLoadView::FUN_00524df0() {
  char buf[0x104];
  void *key;
  unsigned long size;
  u32 value;
  NUFPAR *fp;
  if (f408 != 0)
    return;
  fp = NuFParCreate(path);
  if (fp == 0) {
    NuFileGetAppDirectory(buf);
    strcat(buf, "pcconfig.txt");
    fp = NuFParCreate(buf);
    if (fp == 0) {
      FUN_00524140();
      FUN_00524330();
      return;
    }
  }
  NuFParPushCom(fp, g_pcConfigKeywords);
  NuFParGetLine(fp);
  while (*fp->line_buf != 0) {
    NuFParGetWord(fp);
    NuFParInterpretWord(fp);
    NuFParGetLine(fp);
  }
  NuFParDestroy(fp);
  if (f47c != f47b)
    f47b = f47c;
  if (p404 != 0 && f47e != 0) {
    NuStrCpy(buf, "SOFTWARE\\");
    NuStrCat(buf, p404);
    if (RegOpenKeyExA((void *)0x80000001, buf, 0, 1, &key) == 0) {
      size = 4;
      if (RegQueryValueExA(key, "Hires", 0, 0, (unsigned char *)&value,
                           &size) == 0) {
        f47b = value == 1;
        f47c = value == 1;
      }
      RegCloseKey(key);
    }
  }
  FUN_00524b70();
}

struct CD3DCore {
  i32 DetermineNominalAspectRatio(unsigned int width,
                                  unsigned int height) const;
};
// GLOBAL: LEGOBATMAN 0x009d08d0
extern CD3DCore g_d3dCoreGrab;

struct PcCfgDefaultsView {
  char pad0[0x404];
  const char *p404;
  char pad408[0x40c - 0x408];
  i32 f40c;
  i32 f410;
  i32 f414;
  i32 f418;
  i32 f41c;
  i32 f420;
  i32 f424;
  u8 f428;
  char pad429[3];
  i32 f42c;
  i32 f430;
  i32 f434;
  u8 f438;
  u8 f439;
  char pad43a[2];
  i32 f43c;
  i32 f440;
  i32 f444;
  i32 f448;
  u8 f44c;
  char pad44d[3];
  i32 f450;
  u8 f454;
  u8 f455;
  char pad456;
  u8 f457;
  char pad458[2];
  u8 f45a;
  char pad45b;
  i32 f45c;
  i32 f460;
  u8 f464;
  char pad465[3];
  i32 f468;
  i32 f46c;
  char pad470[2];
  u8 f472;
  char pad473;
  u8 f474;
  char pad475;
  u8 f476;
  char pad477;
  u8 f478;
  char pad479;
  u8 f47a;
  u8 f47b;
  u8 f47c;
  char pad47d;
  u8 f47e;
  char pad47f;
  i32 f480;
  void FUN_00524140();
};

// STUB: LEGOBATMAN 0x00524140
void PcCfgDefaultsView::FUN_00524140() {
  char buf[0x100];
  void *key;
  unsigned long size;
  i32 value;
  i32 w = g_unk009d0ed8;
  i32 h;
  i32 w2;
  i32 h2;
  f40c = w;
  h = g_unk009d0edc;
  w2 = w;
  h2 = h;
  f410 = h;
  f414 = w2;
  f418 = h2;
  f41c = 0;
  f420 = 0;
  f424 = g_unk009d0ee0;
  f428 = 0;
  f42c = 0;
  f430 =
      g_d3dCoreGrab.DetermineNominalAspectRatio(g_unk009d0ed8, g_unk009d0edc);
  f440 = 10;
  f448 = 10;
  f450 = 10;
  f434 = 1;
  f438 = 0;
  f439 = 0;
  f43c = 1;
  f444 = 8;
  f44c = 1;
  f454 = 0;
  f455 = 0;
  f457 = 1;
  f45a = 1;
  f45c = 2;
  f460 = 2;
  f464 = 1;
  f468 = 2;
  f46c = 2;
  f472 = 1;
  f474 = 1;
  f476 = 0;
  f478 = 0;
  f47a = 1;
  f47b = 1;
  f47c = 1;
  if (p404 != 0 && f47e != 0) {
    NuStrCpy(buf, "SOFTWARE\\");
    NuStrCat(buf, p404);
    if (RegOpenKeyExA((void *)0x80000001, buf, 0, 1, &key) == 0) {
      size = 4;
      if (RegQueryValueExA(key, "Hires", 0, 0, (unsigned char *)&value,
                           &size) == 0) {
        f47b = value == 1;
        f47c = value == 1;
      }
      RegCloseKey(key);
    }
  }
  f480 = 0;
}
