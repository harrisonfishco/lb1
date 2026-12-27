// batman/pc/windows.cpp (leaked __FILE__ ".\windows.cpp", anchor 0x00527d60).

#include "../../nu2api/nu3d/pc/pc_types.h"
#include "../../nu2api/nucore/common.h"
#include "../pcsettings_unk.h"
#include <string.h>

extern "C" void *NuMemAllocFn(int size, const char *file, int line);

struct CURSORTEX_s {
  u8 pad0[0x74];
  void *bits; // 0x74
  i32 size;   // 0x78
  u8 pad7c[0x80 - 0x7c];
};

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

// GLOBAL: LEGOBATMAN 0x0094d3c8
i32 g_mouseCursorTid = -1; // -1 until created
// GLOBAL: LEGOBATMAN 0x0094c320
extern u8 g_mouseCursorBits[0x1080];
// GLOBAL: LEGOBATMAN 0x009d1368
CURSORMTL_s *g_mouseCursorMtl;

struct nunativetex_s;
i32 NuTexCreateNative(nunativetex_s *tex);
struct numtl_s;
numtl_s *NuMtlCreate(i32 count);
struct numtl_s;
void NuMtlUpdate(numtl_s *mtl);

// FUNCTION: LEGOBATMAN 0x00527d60
void PCCreateMouseCursorMaterial() {
  if (g_mouseCursorTid == -1) {
    CURSORTEX_s *tex = (CURSORTEX_s *)NuMemAllocFn(0x80, __FILE__, 0x679);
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

extern "C" f32 PcInputMouseX(void);
extern "C" f32 PcInputMouseY(void);
f32 PcInputAspectRatio(void);
void FUN_006ef3d0(i32 cs);
void NuRndrRectUV2dNoScale(f32 x, f32 y, f32 z, f32 w, f32 h, f32 u0, f32 v0,
                           f32 u1, f32 v1, u32 col, void *mtl);
extern f32 NuTimeBarSlotWidth;
extern i32 g_unk029dcd40;
extern i32 g_unk00b0bab8[];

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

// GLOBAL: LEGOBATMAN 0x00ad31c4
struct HWND__;
extern HWND__ *g_hwnd;
// GLOBAL: LEGOBATMAN 0x009d1380
u32 g_pcScreenSaverEnabled;
struct PC_STICKYKEYS {
  u32 cbSize;
  u32 dwFlags;
};
struct PC_FILTERKEYS {
  u32 cbSize;
  u32 dwFlags;
  u32 iWaitMSec;
  u32 iDelayMSec;
  u32 iRepeatMSec;
  u32 iBounceMSec;
};
extern PC_STICKYKEYS PcStickyKeys;
extern PC_STICKYKEYS PcToggleKeys;
extern PC_FILTERKEYS PcFilterKeys;
extern "C" {
__declspec(dllimport) i32 __stdcall DestroyWindow(void *hwnd);
__declspec(dllimport) void __stdcall CoUninitialize(void);
__declspec(dllimport) i32 __stdcall
SystemParametersInfoA(u32 action, u32 param, void *data, u32 flags);
__declspec(dllimport) u32 __stdcall SetThreadExecutionState(u32 flags);
__declspec(dllimport) void *__stdcall GetCurrentThread(void);
__declspec(dllimport) u32 __stdcall SetThreadAffinityMask(void *thread,
                                                          u32 mask);
__declspec(dllimport) i32 __stdcall CoInitializeEx(void *reserved, u32 flags);
}
void NudxFw_ReleaseThumbnailScreenshotData();
void NuRndrShutdown_00528ea0(void);
void PcDestroyPlatform(void);
void RelaunchMediaCenterIfNecessary();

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

struct HINSTANCE__;
typedef HINSTANCE__ *HINSTANCE;
// GLOBAL: LEGOBATMAN 0x00ad31c0
extern HINSTANCE g_hinstance;
extern i32 g_ncmdshow_00ad31c8;
extern i32 g_unk0094d3f4;
extern char g_009d11a0[];
extern "C" void SetAccessibility(u8 restore);
extern void NuPCProcessCommandLineArguments(char *);
extern "C" i32 PcPlatformPolicy(u8 report_error);
extern "C" void CpuDetectFeatures(void);
extern void NuLanguageSet(i32 value);
i32 Batte_main(i32 argc, char **argv);
extern "C" void Hub_ResetPanel(void);
// FUNCTION: LEGOBATMAN 0x00527f80
extern "C" i32 __stdcall FUN_00527f80(void *hinst, void *prev, char *cmdline,
                                      i32 ncmdshow) {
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

extern "C" void FUN_00527f00(void);
extern "C" __declspec(noreturn) void exit(int);
// from saga-pc nu2api/pc_window.cpp
// FUNCTION: LEGOBATMAN 0x00528050
extern "C" void PcQuitToWindows(void) {
  FUN_00527f00();
  exit(0);
}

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
// GLOBAL: LEGOBATMAN 0x009d10e8
extern PcWindowCallback g_pcWindowCallbacks[];
// GLOBAL: LEGOBATMAN 0x009d137c
i32 g_pcWindowCallbackCount;
// GLOBAL: LEGOBATMAN 0x00ad31bc
extern i32 g_unk00ad31bc;
// GLOBAL: LEGOBATMAN 0x0094d3a0
extern i32 g_unk0094d3a0;
// GLOBAL: LEGOBATMAN 0x009d1360
i32 g_pcClientX;
// GLOBAL: LEGOBATMAN 0x009d1364
i32 g_pcClientY;
// GLOBAL: LEGOBATMAN 0x0094d3c0
u32 g_unk0094d3c0 = 800;
// GLOBAL: LEGOBATMAN 0x0094d3c4
u32 g_unk0094d3c4 = 600;
// GLOBAL: LEGOBATMAN 0x0094c054
extern i32 g_unk0094c054;
// GLOBAL: LEGOBATMAN 0x0094c058
extern i32 g_unk0094c058;
// GLOBAL: LEGOBATMAN 0x009d1358
extern f32 g_pcMouseX;
// GLOBAL: LEGOBATMAN 0x009d135c
extern f32 g_pcMouseY;
// GLOBAL: LEGOBATMAN 0x009d1370
extern i32 g_unk009d1370;
// GLOBAL: LEGOBATMAN 0x009d1170
extern void *g_unk009d1170;
// GLOBAL: LEGOBATMAN 0x009d0888
NuKeyboardOwner nu_keyboard_owner;
// GLOBAL: LEGOBATMAN 0x00850fe4
extern f32 g_unk00850fe4;
extern "C" {
__declspec(dllimport) void __stdcall PostQuitMessage(i32 code);
__declspec(dllimport) i32 __stdcall DefWindowProcA(void *hwnd, u32 msg,
                                                   u32 wparam, u32 lparam);
__declspec(dllimport) void *__stdcall SetCursor(void *cursor);
}
extern "C" __declspec(noreturn) void __cdecl exit(int);
i32 FUN_0052fee0();
extern "C" i32 PCDeviceShowCursor(i32 show);
extern "C" void PcKeyUp(i32 scan_code);
extern "C" void PcKeyDown(i32 scan_code);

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
    g_unk0094c054 = w;
    g_unk0094c058 = h;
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
        SetCursor(g_unk009d1170);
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
      SetCursor(g_unk009d1170);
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
    return DefWindowProcA(hwnd, msg, wparam, lparam);
  case 0x281:
    return DefWindowProcA(hwnd, 0x281, wparam, 0);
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

struct HINSTANCE__;
struct HWND__;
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
__declspec(dllimport) void *__stdcall LoadIconA(HINSTANCE__ *instance,
                                                const char *name);
__declspec(dllimport) void *__stdcall LoadCursorA(HINSTANCE__ *instance,
                                                  const char *name);
__declspec(dllimport) u16 __stdcall
RegisterClassExA(const PC_WNDCLASSEXA *window_class);
__declspec(dllimport) i32 __stdcall MessageBoxA(HWND__ *hwnd, const char *text,
                                                const char *caption, u32 type);
__declspec(dllimport) i32 __stdcall AdjustWindowRect(PC_RECT *rect, u32 style,
                                                     i32 menu);
__declspec(dllimport) HWND__ *__stdcall
CreateWindowExA(u32 ex_style, const char *class_name, const char *window_name,
                u32 style, i32 x, i32 y, i32 width, i32 height, HWND__ *parent,
                void *menu, HINSTANCE__ *instance, void *param);
__declspec(dllimport) i32 __stdcall ShowWindow(HWND__ *hwnd, i32 show);
__declspec(dllimport) i32 __stdcall UpdateWindow(HWND__ *hwnd);
__declspec(dllimport) i32 __stdcall SendMessageA(HWND__ *hwnd, u32 msg,
                                                 u32 wparam, void *lparam);
}
extern "C" void *memset(void *dst, int value, unsigned int size);
i32 NuPCCreateWindowFromHWnd(HWND__ *hwnd, i32 show);
// GLOBAL: LEGOBATMAN 0x009d1154
extern PC_WNDCLASSEXA g_pcWindowClass;
struct tagMSG;
typedef tagMSG MSG;
// GLOBAL: LEGOBATMAN 0x009d1184
extern MSG g_pcWindowMessage;
// GLOBAL: LEGOBATMAN 0x0094c05c
extern i32 g_unk0094c05c;
// GLOBAL: LEGOBATMAN 0x0094c060
extern i32 g_unk0094c060;
// GLOBAL: LEGOBATMAN 0x0094d3a4
extern char *g_unk0094d3a4;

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
  if (!RegisterClassExA(&g_pcWindowClass)) {
    MessageBoxA(0, "Window Registration Failed!", "Error!", 0x30);
    return 0;
  }
  u32 style = g_d3dCoreGrab.parameters.windowed == 1 ? 0xcf0000 : 0x90000000;
  PC_RECT rect;
  rect.left = g_unk0094c05c;
  rect.top = g_unk0094c060;
  i32 width = g_unk0094c054;
  i32 height = g_unk0094c058;
  if (rect.left < 0) {
    rect.left = (u32)(((i32)g_d3dCoreGrab.desktop_mode.width) - width) >> 1;
  }
  if (rect.top < 0) {
    rect.top = (u32)(((i32)g_d3dCoreGrab.desktop_mode.height) - height) >> 1;
  }
  rect.right = rect.left + width;
  rect.bottom = rect.top + height;
  AdjustWindowRect(&rect, style, 0);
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
  SendMessageA(window, 0x80, 1, icon);
  SendMessageA(window, 0x80, 0, icon);
  return result;
}

// FUNCTION: LEGOBATMAN 0x00528660
void Unk_00528660(void) {}

// FUNCTION: LEGOBATMAN 0x00528670
void Unk_00528670(void) {}

// FUNCTION: LEGOBATMAN 0x00528680
void Unk_00528680(void) {}
