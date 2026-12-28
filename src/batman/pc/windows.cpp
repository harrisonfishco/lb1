// batman/pc/windows.cpp (leaked __FILE__ ".\windows.cpp", anchor 0x00527d60).

#include "../../nu2api/nu3d/pc/pc_types.h"
#include "../../nu2api/nucore/common.h"
#include "../../nu2api/nucore/nustring.h"
#include "../../nu2api/numath/nuinline_unk.h"
#include "../../nu2api/numath/nutrig_unk.h"
#include "../pcsettings_unk.h"
#include "../windowoptions_unk.h"
#include <float.h>
#include <stddef.h>
#include <string.h>

// gameux.h needs windows.h and rpcsal.h before it; the blank lines keep
// clang-format from sorting them back.
#include <windows.h>

#include <rpcsal.h>

#include "../../nu2api/nucore/numem.h"
#include <errno.h>
#include <gameux.h>
#include <stdio.h>

struct PC_STICKYKEYS { // size 0x8
  u32 cbSize;
  u32 dwFlags;
};
struct PC_FILTERKEYS { // size 0x18
  u32 cbSize;
  u32 dwFlags;
  u32 iWaitMSec;
  u32 iDelayMSec;
  u32 iRepeatMSec;
  u32 iBounceMSec;
};
typedef i32(__cdecl *PcWindowCallback)(void *hwnd, u32 msg, u32 wparam,
                                       u32 lparam, i32 *handled);
struct CURSORMTL_s {
  u8 pad0[0x40];
  u32 filter_mode : 4; // 0x40
  u32 alpha_mode : 2;
  u32 attrib6 : 2;
  u32 attrib8 : 2;
  u32 attrib10 : 2;
  u32 attrib12 : 2;
  u32 z_mode : 2;
  u32 attrib16 : 2;
  u32 attrib18 : 1;
  u32 attrib19 : 13;
  u8 pad44[0x54 - 0x44];
  f32 f54; // 0x54
  f32 f58; // 0x58
  f32 f5c; // 0x5c
  u8 pad60[0x70 - 0x60];
  f32 f70; // 0x70
  u16 tid; // 0x74
};
struct HINSTANCE__;
struct PC_WNDCLASSEXA {
  u32 cbSize;
  u32 style;
  i32(__stdcall *lpfnWndProc)(void *hwnd, u32 msg, u32 wparam, u32 lparam);
  i32 cbClsExtra;
  i32 cbWndExtra;
  HINSTANCE__ *hInstance;
  void *hIcon;
  void *hCursor;
  void *hbrBackground;
  const char *lpszMenuName;
  const char *lpszClassName;
  void *hIconSm;
};
struct tagMSG;
typedef tagMSG MSG;

// GLOBAL: LEGOBATMAN 0x0094d3a0
i32 g_unk0094d3a0 = 1;
// GLOBAL: LEGOBATMAN 0x0094d3a4
char *g_unk0094d3a4 = "TitleNotSet";
// GLOBAL: LEGOBATMAN 0x0094d3a8
char *g_unk0094d3a8 = "TTales";
// GLOBAL: LEGOBATMAN 0x0094d3ac
char *g_unk0094d3ac = "GameTitle";
// GLOBAL: LEGOBATMAN 0x0094d3b0
i32 g_unk0094d3b0 = 1;
// GLOBAL: LEGOBATMAN 0x0094d3c0
u32 g_unk0094d3c0 = 800;
// GLOBAL: LEGOBATMAN 0x0094d3c4
u32 g_unk0094d3c4 = 600;
// GLOBAL: LEGOBATMAN 0x0094d3c8
i32 g_mouseCursorTid = -1; // -1 until created
// GLOBAL: LEGOBATMAN 0x0094d3cc
PC_STICKYKEYS PcStickyKeys = {sizeof(PC_STICKYKEYS)};
// GLOBAL: LEGOBATMAN 0x0094d3d4
PC_STICKYKEYS PcToggleKeys = {sizeof(PC_STICKYKEYS)};
// GLOBAL: LEGOBATMAN 0x0094d3dc
PC_FILTERKEYS PcFilterKeys = {sizeof(PC_FILTERKEYS)};
// GLOBAL: LEGOBATMAN 0x0094d3f4
static i32 g_unk0094d3f4 = 1;
// GLOBAL: LEGOBATMAN 0x009d10e8
PcWindowCallback g_pcWindowCallbacks[8] = {0};
// GLOBAL: LEGOBATMAN 0x009d1108
extern "C" extern "C" i32 NuWindowsConfigValues[19] = {0};
// GLOBAL: LEGOBATMAN 0x009d1154
PC_WNDCLASSEXA g_pcWindowClass = {0};
// GLOBAL: LEGOBATMAN 0x009d1184
MSG g_pcWindowMessage = {0};
// GLOBAL: LEGOBATMAN 0x009d11a0
char g_009d11a0[400] = {0};
// GLOBAL: LEGOBATMAN 0x009d1330
i32 g_unk009d1330 = 0;
// GLOBAL: LEGOBATMAN 0x009d1334
i32 g_unk009d1334 = 0;
// GLOBAL: LEGOBATMAN 0x009d1338
i32 g_unk009d1338 = 0;
// GLOBAL: LEGOBATMAN 0x009d133c
i32 g_unk009d133c = 0;
// GLOBAL: LEGOBATMAN 0x009d1340
char g_unk009d1340[16] = {0};
// GLOBAL: LEGOBATMAN 0x009d1350
i32 g_unk009d1350 = 0;
// GLOBAL: LEGOBATMAN 0x009d1354
i32 g_nuWin32Unk009d1354 = 0; // launched from Media Center
// GLOBAL: LEGOBATMAN 0x009d1358
f32 g_pcMouseX = 0.0f;
// GLOBAL: LEGOBATMAN 0x009d135c
f32 g_pcMouseY = 0.0f;
// GLOBAL: LEGOBATMAN 0x009d1360
i32 g_pcClientX = 0;
// GLOBAL: LEGOBATMAN 0x009d1364
i32 g_pcClientY = 0;
// GLOBAL: LEGOBATMAN 0x009d1368
CURSORMTL_s *g_mouseCursorMtl = 0;
// GLOBAL: LEGOBATMAN 0x009d136c
i32 NuHwParameter33 = 0;
// GLOBAL: LEGOBATMAN 0x009d1370
i32 g_unk009d1370 = 0;
// GLOBAL: LEGOBATMAN 0x009d1374
u32 g_unk009d1374 = 0;
// GLOBAL: LEGOBATMAN 0x009d1378
u32 g_unk009d1378 = 0;
// GLOBAL: LEGOBATMAN 0x009d137c
i32 g_pcWindowCallbackCount = 0;
// GLOBAL: LEGOBATMAN 0x009d1380
u32 g_pcScreenSaverEnabled = 0;
// GLOBAL: LEGOBATMAN 0x009d1388
char g_unk009d1388[264] = {0};
// GLOBAL: LEGOBATMAN 0x009d1490
char g_unk009d1490[264] = {0};
// GLOBAL: LEGOBATMAN 0x009d1598
char PcFilePath[256] = {0};
// GLOBAL: LEGOBATMAN 0x009d1698
char PcFileDirectory[256] = {0};
// GLOBAL: LEGOBATMAN 0x02a1a000
extern HWND g_nuPCWindow;

// FUNCTION: LEGOBATMAN 0x005262c0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x005262e0
static void NuPrimPushCoordSystemInline(i32 cs);
// FUNCTION: LEGOBATMAN 0x005262f0
static void NuPrimPopCoordSystemInline(void);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/hardware_dispatch.cpp
// FUNCTION: LEGOBATMAN 0x00526310
i32 PC_WINDOW_OPTIONS::GetWindowX() { return window_x; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/hardware_dispatch.cpp
// FUNCTION: LEGOBATMAN 0x00526320
i32 PC_WINDOW_OPTIONS::GetWindowY() { return window_y; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCore.cpp
// FUNCTION: LEGOBATMAN 0x00526330
i32 PC_WINDOW_OPTIONS::GetRefresh() { return refresh_rate; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCore.cpp
// FUNCTION: LEGOBATMAN 0x00526340
i32 PC_WINDOW_OPTIONS::GetMultisample() { return multisample; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/pc_options.cpp
// FUNCTION: LEGOBATMAN 0x00526350
void PC_WINDOW_OPTIONS::SetWindowX(i32 value) { window_x = value; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/pc_options.cpp
// FUNCTION: LEGOBATMAN 0x00526360
void PC_WINDOW_OPTIONS::SetWindowY(i32 value) { window_y = value; }

__declspec(dllimport) i32 __stdcall
SystemParametersInfoA(u32 action, u32 param, void *data, u32 flags);

struct Unk_00526370_s {
  u8 unk_00[0x484];
  i32 value; // 0x484
  void Set(i32 v);
};

// FUNCTION: LEGOBATMAN 0x00526370
void Unk_00526370_s::Set(i32 v) { value = v; }

struct Unk_00526380_s {
  u8 unk_00[0x160];
  i32 value; // 0x160
  i32 IsOne() const;
};

// FUNCTION: LEGOBATMAN 0x00526380
i32 Unk_00526380_s::IsOne() const { return value == 1; }

// from saga-pc nu2api/pc_window.cpp
// FUNCTION: LEGOBATMAN 0x00526390
extern "C" void RegisterWindowCallback(PcWindowCallback callback) {
  if (0) {
    // Something in this object calls these and the call is optimised out: the
    // original has a copy of each. Which function it is isn't known.
    NuPrimPushCoordSystemInline(0);
    NuPrimPopCoordSystemInline();
  }
  g_pcWindowCallbacks[g_pcWindowCallbackCount++] = callback;
}

// from saga-pc nu2api/pc_window.cpp
// FUNCTION: LEGOBATMAN 0x005263b0
extern "C" void PCUnmaskFloatExceptions(u32 mask) {
  u32 control = _controlfp(0, 0);
  control &= ~mask;
  _controlfp(control, _MCW_EM);
}

// from saga-pc nu2api/pc_window.cpp
// FUNCTION: LEGOBATMAN 0x005263d0
extern "C" void SetAccessibility(u8 restore) {
  if (restore) {
    SystemParametersInfoA(0x3b, sizeof(PcStickyKeys), &PcStickyKeys, 0);
    SystemParametersInfoA(0x35, sizeof(PcToggleKeys), &PcToggleKeys, 0);
    SystemParametersInfoA(0x33, sizeof(PcFilterKeys), &PcFilterKeys, 0);
  } else {
    PC_STICKYKEYS sticky = PcStickyKeys;
    if (!(sticky.dwFlags & 1)) {
      sticky.dwFlags &= ~12;
      SystemParametersInfoA(0x3b, sizeof(sticky), &sticky, 0);
    }
    PC_STICKYKEYS toggle = PcToggleKeys;
    if (!(toggle.dwFlags & 1)) {
      toggle.dwFlags &= ~12;
      SystemParametersInfoA(0x35, sizeof(toggle), &toggle, 0);
    }
    PC_FILTERKEYS filter = PcFilterKeys;
    if (!(filter.dwFlags & 1)) {
      filter.dwFlags &= ~12;
      SystemParametersInfoA(0x33, sizeof(filter), &filter, 0);
    }
  }
}
void NuLanguageSet(int value);
void NuRegionSet(int value);
int NuLanguageGet(void);

// saga-pc PcNativeSelectLanguage; the caller (nufile_pc.cpp) declares the
// argument as i32, it is really the registry configuration name.
// FUNCTION: LEGOBATMAN 0x005264c0
i32 NuPCDetermineLanguage(i32 configuration_name) {
  char path[256];
  DWORD language;
  DWORD bytes = 4;
  HKEY key;

  NuStrCpy(path, "SOFTWARE\\");
  NuStrCat(path, (const char *)configuration_name);
  if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, path, 0, KEY_QUERY_VALUE, &key) ==
      ERROR_SUCCESS) {
    RegQueryValueExA(key, "LanguageVal", NULL, NULL, (LPBYTE)&language, &bytes);
    RegCloseKey(key);
  } else {
    language = GetUserDefaultLangID();
  }
  if (g_unk009d1374 == 0 && language == 0x409) {
    language = 0x809;
  }
  NuRegionSet(3);
  switch (language) {
  case 0x409:
    NuLanguageSet(3);
    NuRegionSet(2);
    break;
  case 0x40b:
    NuLanguageSet(0xd);
    break;
  case 0x406:
    NuLanguageSet(0xa);
    break;
  case 0x415:
    NuLanguageSet(0x10);
    break;
  case 0x419:
    NuLanguageSet(0x11);
    break;
  case 0x408:
    NuLanguageSet(0xe);
    break;
  case 0x405:
    NuLanguageSet(0xf);
    break;
  case 0x411:
    NuLanguageSet(0);
    break;
  case 0x412:
    NuLanguageSet(1);
    break;
  case 0x41d:
    NuLanguageSet(0xc);
    break;
  case 0x414:
    NuLanguageSet(0xb);
    break;
  case 0x416:
    NuLanguageSet(0x12);
    break;
  case 0x410:
  case 0x810:
    NuLanguageSet(7);
    break;
  case 0x80a:
    NuLanguageSet(6);
    NuRegionSet(2);
    break;
  case 0x413:
  case 0x813:
    NuLanguageSet(8);
    break;
  case 0x816:
    NuLanguageSet(9);
    break;
  case 0xc0c:
    NuLanguageSet(5);
    NuRegionSet(2);
    break;
  case 0x40c:
  case 0x80c:
  case 0x100c:
  case 0x140c:
  case 0x180c:
    NuLanguageSet(5);
    break;
  case 0x407:
  case 0x807:
  case 0xc07:
  case 0x1007:
  case 0x1407:
    NuLanguageSet(4);
    break;
  case 0x809:
  case 0xc09:
  case 0x1009:
  case 0x1409:
  case 0x1809:
  case 0x1c09:
  case 0x2009:
  case 0x2409:
  case 0x2809:
  case 0x2c09:
  case 0x3009:
  case 0x3409:
    NuLanguageSet(2);
    break;
  case 0x40a:
  case 0xc0a:
  case 0x100a:
  case 0x140a:
  case 0x180a:
  case 0x1c0a:
  case 0x200a:
  case 0x240a:
  case 0x280a:
  case 0x2c0a:
  case 0x300a:
  case 0x340a:
  case 0x380a:
  case 0x3c0a:
  case 0x400a:
  case 0x440a:
  case 0x480a:
  case 0x4c0a:
  case 0x500a:
    NuLanguageSet(6);
    break;
  default:
    switch (language & 0x3ff) {
    case 9:
      return 2;
    case 12:
      return 5;
    case 16:
      return 7;
    case 7:
      return 4;
    case 10:
      return 6;
    case 6:
      return 0xa;
    case 25:
      return 0x11;
    case 21:
      return 0x10;
    default:
      return 2;
    }
  }
  if (g_unk009d1378 != 0) {
    switch (GetUserGeoID((GEOCLASS)16)) {
    case 0x27:
    case 0xa6:
    case 0xf4:
      NuRegionSet(2);
      break;
    case 0xf2:
      NuRegionSet(3);
      break;
    default:
      NuRegionSet(3);
      break;
    }
  }
  return NuLanguageGet();
}

// FUNCTION: LEGOBATMAN 0x00526ad0
const char *SkipArgumentSpaces(const char *p) {
  while (*p == ' ')
    p++;
  return p;
}

// FUNCTION: LEGOBATMAN 0x00526af0
char *ParseArgumentToken(char *p, char delim, char **out) {
  int n = 0;
  if (*p == delim)
    p++;
  *out = p;
  if (*p) {
    do {
      if (*p == delim) {
        *p = 0;
        p++;
        break;
      }
      p++;
      n++;
    } while (*p);
  }
  if (!n)
    *out = 0;
  return p;
}
// GLOBAL: LEGOBATMAN 0x00ad2db8
extern char PcExecutableFilename[1024];
// GLOBAL: LEGOBATMAN 0x0094c0c4
extern i32 g_unk0094c0c4;

// FUNCTION: LEGOBATMAN 0x00526b40
void NuPCProcessCommandLineArguments(char *cmd) {
  i32 i;
  char c;
  g_unk0094d3f4 = 1;
  GetModuleFileNameA(GetModuleHandleA(0), g_unk009d1388, 0x104);
  ((char **)g_009d11a0)[0] = g_unk009d1388;
  i = 0;
  do {
    c = g_unk009d1388[i];
    PcExecutableFilename[i] = c;
    i++;
  } while (c != 0);
  g_nuWin32Unk009d1354 = 0;
  g_unk009d1334 = 0;
  char *cursor = cmd;
  while (*cursor != 0) {
    cursor = (char *)SkipArgumentSpaces(cursor);
    if (*cursor == '"') {
      cursor = ParseArgumentToken(cursor, '"',
                                  &((char **)g_009d11a0)[g_unk0094d3f4]);
    } else {
      cursor = ParseArgumentToken(cursor, ' ',
                                  &((char **)g_009d11a0)[g_unk0094d3f4]);
    }
    if (NuStrICmp(((char **)g_009d11a0)[g_unk0094d3f4], "-RelaunchMCE") == 0) {
      g_nuWin32Unk009d1354 = 1;
    } else if (NuStrICmp(((char **)g_009d11a0)[g_unk0094d3f4],
                         "-NoFocus_Pause") == 0) {
      g_unk009d1334 = 0;
    } else if (NuStrICmp(((char **)g_009d11a0)[g_unk0094d3f4],
                         "-NoFocus_Process") == 0) {
      g_unk009d1334 = 1;
    } else if (NuStrIStr(((char **)g_009d11a0)[g_unk0094d3f4], "/timeout:") !=
               0) {
      i32 t;
      if (NuStrICmp(((char **)g_009d11a0)[g_unk0094d3f4], "/timeout:") == 0) {
        cursor = ParseArgumentToken(cursor, ' ',
                                    &((char **)g_009d11a0)[g_unk0094d3f4]);
      } else {
        ((char **)g_009d11a0)[g_unk0094d3f4] += 9;
      }
      t = 0x5a;
      if (((char **)g_009d11a0)[g_unk0094d3f4] != 0) {
        t = NuAToI(((char **)g_009d11a0)[g_unk0094d3f4]);
      }
      if (errno == ERANGE || t > 0x5a || t < 0) {
        t = 0x5a;
      }
      g_unk0094c0c4 = t;
    } else if (NuStrICmp(((char **)g_009d11a0)[g_unk0094d3f4],
                         "-AllowCrashDump") != 0) {
      if (NuStrICmp(((char **)g_009d11a0)[g_unk0094d3f4], "-Windowed") == 0) {
        g_unk009d1338 = 1;
      } else if (NuStrICmp(((char **)g_009d11a0)[g_unk0094d3f4],
                           "-Fullscreen") == 0) {
        g_unk009d133c = 1;
      } else if (NuStrICmp(((char **)g_009d11a0)[g_unk0094d3f4],
                           "-openautomate") == 0) {
        cursor = (char *)SkipArgumentSpaces(cursor);
        if (*cursor == '"') {
          cursor = ParseArgumentToken(cursor, '"',
                                      &((char **)g_009d11a0)[g_unk0094d3f4]);
        } else {
          cursor = ParseArgumentToken(cursor, ' ',
                                      &((char **)g_009d11a0)[g_unk0094d3f4]);
        }
      } else if (((char **)g_009d11a0)[g_unk0094d3f4] != 0) {
        g_unk0094d3f4++;
      }
    }
  }
}

extern HWND g_hwnd;
int NuLanguageGet(void);

// FUNCTION: LEGOBATMAN 0x00526e40
extern "C" BOOL PcIsWindowsVistaOrLater(void) {
  OSVERSIONINFOEXA info;
  DWORDLONG condition;
  memset(&info, 0, sizeof(info));
  info.dwOSVersionInfoSize = sizeof(info);
  info.dwMajorVersion = 6;
  info.dwMinorVersion = 0;
  condition = VerSetConditionMask(0, VER_MAJORVERSION, VER_GREATER_EQUAL);
  condition =
      VerSetConditionMask(condition, VER_MINORVERSION, VER_GREATER_EQUAL);
  return VerifyVersionInfoA(&info, VER_MAJORVERSION | VER_MINORVERSION,
                            condition);
}

struct PC_PLATFORM_POLICY;
struct PC_PLATFORM_POLICY_METHODS {
  void *query_interface;
  void *add_ref;
  ULONG(__stdcall *release)(PC_PLATFORM_POLICY *self);
  void *pad0c;
  void *pad10;
  void *pad14;
  HRESULT(__stdcall *check)(PC_PLATFORM_POLICY *self, BSTR name, BOOL *out);
};
struct PC_PLATFORM_POLICY {
  PC_PLATFORM_POLICY_METHODS *methods;
};

// FUNCTION: LEGOBATMAN 0x00526ec0
extern "C" i32 PcPlatformPolicy(u8 report_error) {
  BOOL allowed = TRUE;
  PC_PLATFORM_POLICY *policy = NULL;
  u8 initialized_com = CoInitialize(NULL) >= 0;
  HRESULT result = CoCreateInstance(__uuidof(GameExplorer), NULL, 1,
                                    __uuidof(IGameExplorer), (void **)&policy);
  if (result >= 0 && policy != NULL) {
    WCHAR executable[260] = {0};
    MultiByteToWideChar(0, 0, PcExecutableFilename, 260, executable, 260);
    BSTR name = SysAllocString(executable);
    HRESULT check_result = policy->methods->check(policy, name, &allowed);
    if (name != NULL) {
      SysFreeString(name);
    }
    if (check_result < 0) {
      allowed = FALSE;
    }
  } else {
    allowed = TRUE;
  }
  if (policy != NULL) {
    policy->methods->release(policy);
  }
  if (initialized_com) {
    CoUninitialize();
  }
  if (!allowed && report_error) {
    NuLanguageGet();
    MessageBoxA(g_hwnd,
                "You do not have sufficient permissions to play this game.",
                "Insufficient Permissions", MB_ICONERROR);
  }
  return allowed == TRUE;
}

extern "C" void *NuMemAllocFn(int size, const char *file, int line);

struct CURSORTEX_s {
  u8 pad0[0x74];
  void *bits; // 0x74
  i32 size;   // 0x78
  u8 pad7c[0x80 - 0x7c];
};
// GLOBAL: LEGOBATMAN 0x0094c320
extern u8 g_mouseCursorBits[0x1080];

struct nunativetex_s;
i32 NuTexCreateNative(nunativetex_s *tex);
struct numtl_s;
numtl_s *NuMtlCreate(i32 count);
struct numtl_s;
void NuMtlUpdate(numtl_s *mtl);

extern "C" f32 PcInputMouseX(void);
extern "C" f32 PcInputMouseY(void);
f32 PcInputAspectRatio(void);
void FUN_006ef3d0(i32 cs);
void NuRndrRectUV2dNoScale(f32 x, f32 y, f32 z, f32 w, f32 h, f32 u0, f32 v0,
                           f32 u1, f32 v1, u32 col, void *mtl);
extern f32 NuTimeBarSlotWidth;
extern i32 g_unk029dcd40;
extern i32 g_unk00b0bab8[];

// GLOBAL: LEGOBATMAN 0x00ad31c4
struct HWND__;
extern HWND__ *g_hwnd;
extern "C" {
__declspec(dllimport) void __stdcall CoUninitialize(void);
__declspec(dllimport) i32 __stdcall
SystemParametersInfoA(u32 action, u32 param, void *data, u32 flags);
__declspec(dllimport) void *__stdcall GetCurrentThread(void);
}
void NudxFw_ReleaseThumbnailScreenshotData();
void NuRndrShutdown_00528ea0(void);
void PcDestroyPlatform(void);
void RelaunchMediaCenterIfNecessary();
extern "C" __declspec(noinline) void FUN_00527f00(void);
typedef HINSTANCE__ *HINSTANCE;
// GLOBAL: LEGOBATMAN 0x00ad31c0
extern HINSTANCE g_hinstance;
extern i32 g_ncmdshow_00ad31c8;
extern "C" void SetAccessibility(u8 restore);
extern void NuPCProcessCommandLineArguments(char *);
extern "C" i32 PcPlatformPolicy(u8 report_error);
extern "C" void CpuDetectFeatures(void);
extern void NuLanguageSet(i32 value);
i32 Batte_main(i32 argc, char **argv);
extern "C" void Hub_ResetPanel(void);

extern "C" void FUN_00527f00(void);
extern "C" __declspec(noreturn) void exit(int);

typedef i32(__cdecl *PcWindowCallback)(void *hwnd, u32 msg, u32 wparam,
                                       u32 lparam, i32 *handled);
struct Unk0051e910 {
  void Set(float a, int b);
  void Reset();
};
struct NuKeyboardOwner {
  u8 pad0[0x48];
  NuKeyboardOwner();
  ~NuKeyboardOwner() { ((Unk0051e910 *)this)->Reset(); }
};
// GLOBAL: LEGOBATMAN 0x00ad31bc
extern i32 g_unk00ad31bc;
struct HINSTANCE__;
// GLOBAL: LEGOBATMAN 0x009d0888
NuKeyboardOwner nu_keyboard_owner;
// GLOBAL: LEGOBATMAN 0x00850fe4
extern f32 g_unk00850fe4;
extern "C" {
__declspec(dllimport) void __stdcall PostQuitMessage(i32 code);
}
extern "C" __declspec(noreturn) void __cdecl exit(int);
i32 FUN_0052fee0();
extern "C" i32 PCDeviceShowCursor(i32 show);
extern "C" void PcKeyUp(i32 scan_code);
extern "C" void PcKeyDown(i32 scan_code);
i32 __stdcall FUN_00528060(void *hwnd, u32 msg, u32 wparam, u32 lparam);

struct HWND__;
struct PC_MSG {
  u32 data[7];
};
struct PC_RECT {
  i32 left;
  i32 top;
  i32 right;
  i32 bottom;
};
extern "C" {
__declspec(dllimport) i32 __stdcall MessageBoxA(HWND__ *hwnd, const char *text,
                                                const char *caption, u32 type);
__declspec(dllimport) i32 __stdcall ShowWindow(HWND__ *hwnd, i32 show);
__declspec(dllimport) i32 __stdcall UpdateWindow(HWND__ *hwnd);
}
extern "C" void *memset(void *dst, int value, unsigned int size);
int NuPCCreateWindowFromHWnd(HWND hwnd, int show);

// FUNCTION: LEGOBATMAN 0x00527010
int NuPCCreateWindowFromHWnd(HWND hwnd, int show) {
  HANDLE mutex = CreateMutexA(NULL, TRUE,
                              "TTales-{BB049982-BDFA-42a0-8584-3917255CBA0E} ");
  bool already_running = GetLastError() == ERROR_ALREADY_EXISTS;
  if (mutex)
    ReleaseMutex(mutex);
  if (already_running) {
    HWND other = g_nuPCWindow;
    if (other) {
      SetForegroundWindow(other);
      if (IsIconic(other))
        ShowWindow(other, SW_RESTORE);
    }
    CoUninitialize();
    return 0;
  }
  g_nuPCWindow = hwnd;
  ShowWindow(hwnd, show);
  UpdateWindow(hwnd);
  g_hwnd = hwnd;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005270a0
void RelaunchMediaCenterIfNecessary() {
  char path[MAX_PATH];
  if (GetSystemMetrics(SM_MEDIACENTER) && g_nuWin32Unk009d1354 &&
      ExpandEnvironmentStringsA("%SystemRoot%\\ehome\\ehshell.exe", path,
                                MAX_PATH) &&
      GetFileAttributesA(path) != INVALID_FILE_ATTRIBUTES)
    ShellExecuteA(NULL, "open", path, NULL, NULL, SW_SHOWNORMAL);
}

// GLOBAL: LEGOBATMAN 0x009d1108
extern "C" i32 NuWindowsConfigValues[19];

// FUNCTION: LEGOBATMAN 0x00527120
u8 *Unk_00527120(void) { return (u8 *)NuWindowsConfigValues; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin.c
// FUNCTION: LEGOBATMAN 0x00527130
void NuWindowsSetConfigValue(i32 index, i32 value) {
  NuWindowsConfigValues[index] = value;
}

// GLOBAL: LEGOBATMAN 0x009d136c
extern i32 NuHwParameter33;

// GLOBAL: LEGOBATMAN 0x0094d3b0
extern i32 g_unk0094d3b0;
extern "C" __declspec(dllimport) HRESULT __stdcall
SHGetFolderPathA(HWND, int, HANDLE, DWORD, LPSTR);

extern void NudxFw_D3DBeginCriticalSection(void);
extern void NudxFw_D3DEndCriticalSection(void);
// GLOBAL: LEGOBATMAN 0x009d1184
extern MSG g_pcWindowMessage;

// FUNCTION: LEGOBATMAN 0x00527140
i32 NuWindowsGetConfigValue(i32 index) { return NuWindowsConfigValues[index]; }

// FUNCTION: LEGOBATMAN 0x00527150
i32 NuProcessSystemEvents(void) {
  NudxFw_D3DBeginCriticalSection();
  while (PeekMessageA(&g_pcWindowMessage, NULL, 0, 0, PM_REMOVE)) {
    TranslateMessage(&g_pcWindowMessage);
    DispatchMessageA(&g_pcWindowMessage);
    if (g_pcWindowMessage.message == WM_QUIT) {
      NudxFw_D3DEndCriticalSection();
      return 0;
    }
  }
  NudxFw_D3DEndCriticalSection();
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005271d0
// from saga-pc nu2api/platform_files.cpp
extern "C" char *PcGetUserFolder(const char *unused_company,
                                 const char *unused_product) {
  i32 folder = 0x1c;
  if (g_unk0094d3b0) {
    folder = 5;
  }
  HRESULT result = SHGetFolderPathA(NULL, folder, NULL, 0, g_unk009d1490);
  if (FAILED(result)) {
    return NULL;
  }
  return g_unk009d1490;
}

// FUNCTION: LEGOBATMAN 0x00527210
// from saga-pc nu2api/platform_files.cpp (read counterpart of 0x527440)
extern "C" i32 PcReadUserFile(const char *name, const char *prefix,
                              i32 use_user_folder, void *buffer, i32 size) {
  char path[256];
  if (use_user_folder == 1) {
    strcpy(path, PcGetUserFolder((char *)g_unk0094d3a8, (char *)g_unk0094d3ac));
    strcat(path, "\\");
    strcat(path, (char *)g_unk0094d3a8);
    strcat(path, "\\");
    strcat(path, (char *)g_unk0094d3ac);
    strcat(path, "\\");
    strcat(path, prefix);
  } else {
    strcpy(path, prefix);
  }
  strcat(path, name);
  FILE *file = fopen(path, "rb");
  if (!file) {
    return 0;
  }
  fread(buffer, size, 1, file);
  fclose(file);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00527440
// from saga-pc nu2api/platform_files.cpp
extern "C" i32 PcWriteUserFile(const char *name, const char *prefix,
                               i32 use_user_folder, const void *buffer,
                               i32 size) {
  char path[256];
  if (use_user_folder == 1) {
    strcpy(path, PcGetUserFolder((char *)g_unk0094d3a8, (char *)g_unk0094d3ac));
    strcat(path, "\\");
    strcat(path, (char *)g_unk0094d3a8);
    strcat(path, "\\");
    strcat(path, (char *)g_unk0094d3ac);
    strcat(path, "\\");
    strcat(path, prefix);
  } else {
    strcpy(path, prefix);
  }
  strcat(path, name);
  FILE *file = fopen(path, "wb");
  if (!file) {
    return 0;
  }
  fwrite(buffer, size, 1, file);
  fclose(file);
  return 1;
}

extern "C" __declspec(dllimport) int __stdcall
SHCreateDirectoryExA(HWND, LPCSTR, void *);

// FUNCTION: LEGOBATMAN 0x00527670
void PcCreateUserFolder(char *path) {
  strcpy(path, PcGetUserFolder((char *)g_unk0094d3a8, (char *)g_unk0094d3ac));
  strcat(path, "\\");
  strcat(path, (char *)g_unk0094d3a8);
  strcat(path, "\\");
  strcat(path, (char *)g_unk0094d3ac);
  DWORD attr = GetFileAttributesA(path);
  strcat(path, "\\");
  if (attr == INVALID_FILE_ATTRIBUTES && !g_PCSettings.f408) {
    SHCreateDirectoryExA(NULL, path, NULL);
  }
}

// FUNCTION: LEGOBATMAN 0x005277a0
// from saga-pc nu2api/platform_files.cpp
extern "C" FILE *PcOpenPlatformFile(const char *name, const char *prefix,
                                    i32 use_user_folder, const char *mode) {
  if (use_user_folder == 1) {
    strcpy(PcFileDirectory,
           PcGetUserFolder((char *)g_unk0094d3a8, (char *)g_unk0094d3ac));
    strcat(PcFileDirectory, "\\");
    strcat(PcFileDirectory, (char *)g_unk0094d3a8);
    strcat(PcFileDirectory, "\\");
    strcat(PcFileDirectory, (char *)g_unk0094d3ac);
    strcat(PcFileDirectory, "\\");
    strcat(PcFileDirectory, prefix);
  } else {
    strcpy(PcFileDirectory, prefix);
  }
  strcpy(PcFilePath, PcFileDirectory);
  strcat(PcFilePath, name);
  FILE *file = fopen(PcFilePath, mode);
  if (!file) {
    strcpy(PcFileDirectory,
           PcGetUserFolder((char *)g_unk0094d3a8, (char *)g_unk0094d3ac));
    strcat(PcFileDirectory, "\\");
    strcat(PcFileDirectory, (char *)g_unk0094d3a8);
    CreateDirectoryA(PcFileDirectory, NULL);
    strcat(PcFileDirectory, "\\");
    strcat(PcFileDirectory, (char *)g_unk0094d3ac);
    CreateDirectoryA(PcFileDirectory, NULL);
    strcat(PcFileDirectory, "\\");
    strcat(PcFileDirectory, prefix);
    CreateDirectoryA(PcFileDirectory, NULL);
    file = fopen(PcFilePath, mode);
  }
  return file;
}

// FUNCTION: LEGOBATMAN 0x00527af0
i32 Unk_00527af0(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x00527b00
void SetSaveFolderParam(i32 v) { g_unk0094d3a4 = (char *)v; }
// GLOBAL: LEGOBATMAN 0x0094d3b0
extern i32 g_unk0094d3b0;
// GLOBAL: LEGOBATMAN 0x009d1350
extern i32 g_unk009d1350;

// FUNCTION: LEGOBATMAN 0x00527b10
extern "C" void PcRegisterSaveFolder(i32 a, i32 b, i32 c, i32 d) {
  g_unk0094d3a8 = (char *)a;
  g_unk0094d3ac = (char *)b;
  g_unk0094d3a4 = (char *)c;
  g_unk0094d3b0 = d;
  g_unk009d1350 = 1;
}

// FUNCTION: LEGOBATMAN 0x00527b50
void FUN_00527b50(void *src) {
  if (src)
    NuMemCpy(g_unk009d1340, src, 0x10);
}

// FUNCTION: LEGOBATMAN 0x00527b70
void SetUnk009d136c(i32 v) { NuHwParameter33 = v; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/save_folder.cpp
// FUNCTION: LEGOBATMAN 0x00527b80
extern "C" void NuHwCallParameter33(void) {
  if (NuHwParameter33 != NULL) {
    ((void (*)(void))NuHwParameter33)();
  }
}
// GLOBAL: LEGOBATMAN 0x0094d3a0
extern i32 g_unk0094d3a0;
// GLOBAL: LEGOBATMAN 0x009d1370
extern i32 g_unk009d1370;
// GLOBAL: LEGOBATMAN 0x009d1154
extern PC_WNDCLASSEXA g_pcWindowClass;

// FUNCTION: LEGOBATMAN 0x00527b90
u8 *Unk_00527b90(void) { return ((u8 *)&g_pcWindowClass); }

// FUNCTION: LEGOBATMAN 0x00527ba0
void Unk_00527ba0(i32 value) { g_unk009d1370 = value; }

// GLOBAL: LEGOBATMAN 0x009d1330
extern i32 g_unk009d1330;

// FUNCTION: LEGOBATMAN 0x00527bb0
void Unk_00527bb0(i32 value) { g_unk009d1330 = value; }

// FUNCTION: LEGOBATMAN 0x00527bc0
void NuPCShowWinCursor(i32 show) {
  g_unk009d1370 = show;
  if (show == 1) {
    SetCursor((HCURSOR)g_pcWindowClass.hCursor);
    if (g_unk0094d3a0 != 0) {
      PCDeviceShowCursor(1);
      return;
    }
    if (ShowCursor(1) <= 0) {
      while (ShowCursor(1) <= 0) {
      }
    }
  } else {
    SetCursor(NULL);
    if (g_unk0094d3a0 != 0) {
      PCDeviceShowCursor(0);
      return;
    }
    if (ShowCursor(0) > 0) {
      while (ShowCursor(0) > 0) {
      }
    }
  }
}

// GLOBAL: LEGOBATMAN 0x009d1358
extern f32 g_pcMouseX;

// GLOBAL: LEGOBATMAN 0x009d135c
extern f32 g_pcMouseY;

// FUNCTION: LEGOBATMAN 0x00527c50
void Unk_00527c50(f32 *a, f32 *b) {
  if (a) {
    *a = g_pcMouseX;
  }
  if (b) {
    *b = g_pcMouseY;
  }
}

// GLOBAL: LEGOBATMAN 0x009d1360
extern i32 g_pcClientX;
// GLOBAL: LEGOBATMAN 0x009d1364
extern i32 g_pcClientY;
// GLOBAL: LEGOBATMAN 0x0094d3c0
extern u32 g_unk0094d3c0;
// GLOBAL: LEGOBATMAN 0x0094d3c4
extern u32 g_unk0094d3c4;
extern "C" i32 PCDeviceSetCursorPosition(i32 x, i32 y);

// Moves the system and device cursors to a position given as screen fractions.
// FUNCTION: LEGOBATMAN 0x00527c80
void Unk_00527c80(f32 x, f32 y) {
  g_pcMouseX = x;
  g_pcMouseY = y;
  i32 px = (u32)(g_unk0094d3c0 * x) + g_pcClientX;
  i32 py = (u32)(g_unk0094d3c4 * y) + g_pcClientY;
  SetCursorPos(px, py);
  PCDeviceSetCursorPosition(px, py);
}

// FUNCTION: LEGOBATMAN 0x00527d40
f32 Unk_00527d40(void) { return g_pcMouseX; }

// FUNCTION: LEGOBATMAN 0x00527d50
f32 Unk_00527d50(void) { return g_pcMouseY; }

// FUNCTION: LEGOBATMAN 0x00527d60
void PCCreateMouseCursorMaterial() {
  if (g_mouseCursorTid == -1) {
    CURSORTEX_s *tex =
        (CURSORTEX_s *)NuMemAllocFn(0x80, ".\\windows.cpp", 0x679);
    memset(tex, 0, 0x80);
    tex->bits = g_mouseCursorBits;
    tex->size = 0x1080;
    g_mouseCursorTid = NuTexCreateNative((nunativetex_s *)tex);
  }
  g_mouseCursorMtl = (CURSORMTL_s *)NuMtlCreate(1);
  g_mouseCursorMtl->f54 = 1.0f;
  g_mouseCursorMtl->f58 = 1.0f;
  g_mouseCursorMtl->f5c = 1.0f;
  g_mouseCursorMtl->attrib12 = 2;
  g_mouseCursorMtl->z_mode = 3;
  g_mouseCursorMtl->f70 = 1.0f;
  g_mouseCursorMtl->filter_mode = 1;
  g_mouseCursorMtl->attrib18 = 1;
  g_mouseCursorMtl->tid = g_mouseCursorTid;
  NuMtlUpdate((numtl_s *)g_mouseCursorMtl);
}

// FUNCTION: LEGOBATMAN 0x00527e40
extern "C" void PCRenderMouseCursor(f32 size) {
  f32 x = PcInputMouseX();
  f32 y = PcInputMouseY();
  f32 width;
  size = (f32)(size * (f64)0.025f);
  width = size / PcInputAspectRatio();
  ++g_unk029dcd40;
  FUN_006ef3d0(2);
  NuRndrRectUV2dNoScale(x, y, 0.0f, width, size, 0.0f, 0.0f, 1.0f, 1.0f, -1,
                        g_mouseCursorMtl);
  FUN_006ef3d0(g_unk00b0bab8[--g_unk029dcd40]);
}

// from saga-pc nu2api/pc_window.cpp
// FUNCTION: LEGOBATMAN 0x00527ef0
const char *GetPCStartupMessage(void) { return NULL; }

// FUNCTION: LEGOBATMAN 0x00527f00
extern "C" __declspec(noinline) void FUN_00527f00(void) {
  g_PCSettings.FUN_00524330();
  DestroyWindow(g_hwnd);
  NudxFw_ReleaseThumbnailScreenshotData();
  NuRndrShutdown_00528ea0();
  PcDestroyPlatform();
  CoUninitialize();
  SystemParametersInfoA(0x11, g_pcScreenSaverEnabled, 0, 2);
  SystemParametersInfoA(0x3b, 8, &PcStickyKeys, 0);
  SystemParametersInfoA(0x35, 8, &PcToggleKeys, 0);
  SystemParametersInfoA(0x33, 0x18, &PcFilterKeys, 0);
  RelaunchMediaCenterIfNecessary();
  SetThreadExecutionState(0x80000000);
}
// FUNCTION: LEGOBATMAN 0x00527f80
int __stdcall WinMain(HINSTANCE hinst, HINSTANCE prev, LPSTR cmdline,
                      int ncmdshow) {
  (*(void **)&g_hinstance) = hinst;
  g_ncmdshow_00ad31c8 = ncmdshow;
  SystemParametersInfoA(0x3a, 8, &PcStickyKeys, 0);
  SystemParametersInfoA(0x34, 8, &PcToggleKeys, 0);
  SystemParametersInfoA(0x32, 0x18, &PcFilterKeys, 0);
  SetAccessibility(0);
  SystemParametersInfoA(0x10, 0, &g_pcScreenSaverEnabled, 2);
  SystemParametersInfoA(0x11, 0, 0, 2);
  SetThreadExecutionState(0x80000003);
  CpuDetectFeatures();
  CoInitializeEx(0, 2);
  NuLanguageSet(2);
  NuPCProcessCommandLineArguments(cmdline);
  if ((u8)PcPlatformPolicy(1)) {
    SetThreadAffinityMask(GetCurrentThread(), 1);
    Batte_main((i32)g_unk0094d3f4, (char **)g_009d11a0);
  }
  FUN_00527f00();
  return 0;
}
// from saga-pc nu2api/pc_window.cpp
// FUNCTION: LEGOBATMAN 0x00528050
extern "C" void PcQuitToWindows(void) {
  FUN_00527f00();
  exit(0);
}

// FUNCTION: LEGOBATMAN 0x00528060
i32 __stdcall FUN_00528060(void *hwnd, u32 msg, u32 wparam, u32 lparam) {
  for (i32 i = 0; i < g_pcWindowCallbackCount; i++) {
    i32 handled = 0;
    i32 r = g_pcWindowCallbacks[i](hwnd, msg, wparam, lparam, &handled);
    if (handled != 0) {
      return r;
    }
  }
  switch (msg) {
  case 8:
    g_unk0094d3a0 = 0;
    return 0;
  case 3: {
    u32 w = (u16)lparam;
    u32 h = lparam >> 16;
    g_pcClientX = w;
    g_pcClientY = h;
  }
    return 0;
  case 5: {
    u32 w = (u16)lparam;
    u32 h = lparam >> 16;
    g_unk0094d3c0 = w;
    g_unk0094d3c4 = h;
    g_PCSettings.window_width = w;
    g_PCSettings.window_height = h;
  }
    return 0;
  case 2:
    g_unk00ad31bc = 1;
    PostQuitMessage(0);
    return 0;
  case 0x10:
    g_unk00ad31bc = 1;
    FUN_00527f00();
    exit(0);
  case 0x1c:
    if (wparam == 0) {
      wparam = 0;
    } else {
      wparam = 1;
    }
  case 6:
    if ((u16)wparam != 0) {
      g_unk0094d3a0 = 1;
      if (FUN_0052fee0()) {
        return 0;
      }
      if (g_unk009d1370 == 1) {
        SetCursor((HCURSOR)g_pcWindowClass.hCursor);
        PCDeviceShowCursor(1);
        return 0;
      }
      SetCursor(0);
      PCDeviceShowCursor(0);
      return 0;
    }
    g_unk0094d3a0 = 0;
    return 0;
  case 0x20:
    if (FUN_0052fee0()) {
      return 0;
    }
    if (g_unk009d1370 == 1) {
      SetCursor((HCURSOR)g_pcWindowClass.hCursor);
      PCDeviceShowCursor(1);
      return 0;
    }
    SetCursor(0);
    PCDeviceShowCursor(0);
    return 0;
  case 0x101:
    PcKeyUp((i32)(((i32)lparam >> 1 & 0xff80ffff) | lparam) >> 16 & 0xff);
    return 0;
  case 0x100:
    PcKeyDown((i32)(((i32)lparam >> 1 & 0xff80ffff) | lparam) >> 16 & 0xff);
    return 0;
  default:
    return DefWindowProcA((HWND)hwnd, msg, wparam, lparam);
  case 0x281:
    return DefWindowProcA((HWND)hwnd, 0x281, wparam, 0);
  case 0x219:
    if (wparam == 7 || wparam == 0x8000) {
      ((Unk0051e910 *)&nu_keyboard_owner)->Set(2.0f, 3);
    }
  case 0x104:
    return 1;
  case 0x200:
    g_pcMouseX = (f32)(u16)lparam / (f32)g_unk0094d3c0;
    g_pcMouseY = (f32)(u16)(lparam >> 16) / (f32)g_unk0094d3c4;
    return 0;
  }
}

// from saga-pc nu2api/pc_window.cpp (CreateGameWindow)
// FUNCTION: LEGOBATMAN 0x00528460
i32 NuPCCreateWindow(HINSTANCE__ *instance, i32 show, i32 icon_resource) {
  void *icon = LoadIconA(instance, (const char *)(u32)(u16)icon_resource);
  memset((PC_MSG *)&g_pcWindowMessage, 0,
         sizeof((*(PC_MSG *)&g_pcWindowMessage)));
  g_pcWindowClass.cbSize = sizeof(g_pcWindowClass);
  g_pcWindowClass.style = 3;
  g_pcWindowClass.lpfnWndProc = FUN_00528060;
  g_pcWindowClass.cbClsExtra = 0;
  g_pcWindowClass.cbWndExtra = 0;
  g_pcWindowClass.hInstance = instance;
  g_pcWindowClass.hIcon = icon;
  g_pcWindowClass.hIconSm = icon;
  g_pcWindowClass.hCursor = LoadCursorA(0, (const char *)0x7f00);
  g_pcWindowClass.hbrBackground = (void *)6;
  g_pcWindowClass.lpszMenuName = 0;
  g_pcWindowClass.lpszClassName = "TTalesWindow";
  if (!RegisterClassExA((const WNDCLASSEXA *)&g_pcWindowClass)) {
    MessageBoxA(0, "Window Registration Failed!", "Error!", 0x30);
    return 0;
  }
  u32 style = g_d3dCoreGrab.parameters.windowed == 1 ? 0xcf0000 : 0x90000000;
  PC_RECT rect;
  rect.left = g_PCSettings.window_left;
  rect.top = g_PCSettings.window_top;
  i32 width = g_PCSettings.window_width;
  i32 height = g_PCSettings.window_height;
  if (rect.left < 0) {
    rect.left = (u32)(((i32)g_d3dCoreGrab.desktop_mode.width) - width) >> 1;
  }
  if (rect.top < 0) {
    rect.top = (u32)(((i32)g_d3dCoreGrab.desktop_mode.height) - height) >> 1;
  }
  rect.right = rect.left + width;
  rect.bottom = rect.top + height;
  AdjustWindowRect((LPRECT)&rect, style, 0);
  rect.right -= rect.left;
  rect.bottom -= rect.top;
  HWND__ *window = CreateWindowExA(
      0, "TTalesWindow", (const char *)g_unk0094d3a4, style, rect.left,
      rect.top, rect.right, rect.bottom, 0, 0, instance, 0);
  if (!window) {
    MessageBoxA(window, "Window Creation Failed!", "Error!", 0x30);
    return 0;
  }
  i32 result = NuPCCreateWindowFromHWnd(window, show);
  if (result == 1) {
    ShowWindow(window, show);
    UpdateWindow(window);
  }
  SendMessageA(window, 0x80, 1, (LPARAM)icon);
  SendMessageA(window, 0x80, 0, (LPARAM)icon);
  return result;
}

// FUNCTION: LEGOBATMAN 0x00528660
void Unk_00528660(void) {}

// FUNCTION: LEGOBATMAN 0x00528670
void Unk_00528670(void) {}

// FUNCTION: LEGOBATMAN 0x00528680
void Unk_00528680(void) {}
