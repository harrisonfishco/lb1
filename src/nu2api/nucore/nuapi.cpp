// Start-up, the command line and the frame loop.

#include "../nu3d/nu3d_types.h"
#include "common.h"
#include "nuapi_unk.h"
#include "numem.h"
#include "nustring.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

void bgSuspendMain(int lines);

struct nucmdline_s {
  int argc;
  char **argv;
};

// GLOBAL: LEGOBATMAN 0x00b038e0
nucmdline_s nucmdline;

// GLOBAL: LEGOBATMAN 0x0099f298
int nuapi_min_delay = 20;

// GLOBAL: LEGOBATMAN 0x00b038d0
void (*nuapi_endframe_callbackfn)(void) = 0;

// GLOBAL: LEGOBATMAN 0x00b038c9
char UseCorrectDeadZoning = 0;

// --- NuAPIInit: nuapi (saga NUAPI) is 0xf4 bytes at 0x00adf648; its fields
// are separate globals in this tree.
// GLOBAL: LEGOBATMAN 0x009d5844
extern volatile i32 nuapi_forced_frame_time;

// GLOBAL: LEGOBATMAN 0x0099f294
int nuapi_padrec_buffersize = 5242880;

// --- NuFrameBegin (Mac body: NuPortalInit, NuWaterReset, NuMouseRead,
// NuKeyboardRead, NuOcclusionManagerBeginFrame, NuRndrFrameLights::Reset).
void NuPortalInit(void);

void NuTexUnk006e6ba0(void); // NuWaterReset
void NuMouseRead(void);
extern "C" void NuKeyboardRead(void);
void NuOcclusionManagerBeginFrame(void);

// GLOBAL: LEGOBATMAN 0x029e6380
extern NuShadowLightManagerUnk nuspecial_shadow_manager;

// --- PrintStartupString: one line of the startup log on screen ------------
void NuQFntPushPrintMode(u32 mode);

void NuQFntPushCoordinateSystem(int mode);
struct vufnt_s;
void NuQFntSet(vufnt_s *font);
void NuQFntSetColour(vufnt_s *font, u32 colour);
void NuQFntSetScale(vufnt_s *font, f32 sx, f32 sy);

void NuQFntPrintEx(vufnt_s *font, i32 x, i32 y, i32 size, const char *text,
                   ...);

void NuQFntPopPrintMode(void);
void NuQFntPopCoordinateSystem(void);

// GLOBAL: LEGOBATMAN 0x029f3f30
extern vufnt_s *system_qfont;

// GLOBAL: LEGOBATMAN 0x00afa238
int g_nuStartupStringY = 0;

const char *GetPCStartupMessage(void);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);
i32 NuRndrBeginScene(i32);
void NuRndrEndScene(void);
void NuMtlAnimate(f32 frame_time);
void NuTexAnimProcess(f32 frame_time);
void NuWindAnimate(struct nuwind_s *wind, f32 frame_time);
extern "C" void NuOcclusionManagerEndFrame();
extern "C" void NuDisplayListBeginCriticalSection();
extern "C" void NuDisplayListEndCriticalSection();
int NuProcessSystemEvents(void);
void NuPCShowWinCursor(int show);
extern "C" i32 NudxInput_SetMouseExclusive(i32 value);
void NuSoundSystemSuspend(void);
void NuSoundSystemResume(void);
extern "C" void NuIsRenderingPossible();
extern "C" void NuTimeBarSetRender(int);
extern "C" i32 NuRndrSwapScreenEx(i32 mode, void (*callback)(void));
void NuTimeBarSlotSetEx(i32 bar, i32 slot, i32 a, i32 value);
f32 NuPostEffectTiming(int *grab);
extern "C" void NuMovieGrabFrame(void);
extern "C" void NuScreenDump(void);
class NuShadowLightManagerUnk;

// GLOBAL: LEGOBATMAN 0x0094d3a0
extern i32 g_unk0094d3a0; // app active

// GLOBAL: LEGOBATMAN 0x009d1334
extern i32 g_unk009d1334;

// GLOBAL: LEGOBATMAN 0x00af6500
f32 elapsedShaderTimeAPI = 0.0f;

// GLOBAL: LEGOBATMAN 0x029f3ee4
extern f32 nu2api_paused;

// GLOBAL: LEGOBATMAN 0x00b03938
i32 g_unk00b03938 = 0;

// GLOBAL: LEGOBATMAN 0x0099f29c
extern unsigned short *g_txt_GAMENAME;

// GLOBAL: LEGOBATMAN 0x0099f2a0
extern unsigned short *g_txt_GAMETITLE;

// GLOBAL: LEGOBATMAN 0x0099f2a4
extern unsigned short *g_txt_GAMESUBTITLE;

// GLOBAL: LEGOBATMAN 0x0099f29c
unsigned short *g_txt_GAMENAME = (unsigned short *)"Game";

// GLOBAL: LEGOBATMAN 0x0099f2a0
unsigned short *g_txt_GAMETITLE = (unsigned short *)"Game";

// GLOBAL: LEGOBATMAN 0x0099f2a4
unsigned short *g_txt_GAMESUBTITLE = (u16 *)"";

// GLOBAL: LEGOBATMAN 0x0099f2a8
static f32 g_configMsgTime = 6.0f;

#define NuTimeGetChecked(t)                                                    \
  do {                                                                         \
    NuTimeGetTicksPS(&(t)->low, (u32 *)&(t)->high);                            \
    if ((t)->high < 0)                                                         \
      Unk006d24b0();                                                           \
  } while (0)

void NuTimeGet(NUTIME *t);
void NuTimeSub(NUTIME *t, NUTIME *a, NUTIME *b);
f32 NuTimeSeconds(NUTIME *t);
void NuPadRecordEndFrame(void);
void NuPadUpdatePads(void);
int NuVideoGetSwapMode(void);
void NuVideoWaitForVSync(void);

#define NuTimeSubInl(t, a, b)                                                  \
  do {                                                                         \
    if ((a)->low >= (b)->low) {                                                \
      (t)->low = (a)->low - (b)->low;                                          \
      (t)->high = (a)->high - (b)->high;                                       \
    } else {                                                                   \
      (t)->low = (a)->low - (b)->low;                                          \
      (t)->high = (a)->high - (b)->high - 1;                                   \
    }                                                                          \
  } while (0)

// The whole struct, for the memset (its fields are declared above).
// FUNCTION: LEGOBATMAN 0x006d5210
void NuAPIInit(void) {
  memset(&nuapi, 0, sizeof(nuapi));
  nuapi.video_mode = 2;
  nuapi.fps = 60.0f;
  nuapi.video_swap_mode = 5;
  nuapi.unk50 = nuapi_forced_frame_time;
  nuapi.language = 2;
  nuapi.unk04 = 0;
  nuapi.video_aspect = 0;
  nuapi.disable_os_menu_freeze = 0;
  nuapi.multi_thread_render = 1;
  nuapi.unkb4 = 0;
  nuapi.pad_record.end_record_buttons = 0;
  nuapi.pad_record.end_play_buttons = 0;
  nuapi.wind = 0;
  nuapi.current_gscene = 0;
  nuapi.pad_record.buf_size = nuapi_padrec_buffersize;
  nuapi.unka8 = 4;
  nuapi.unka4 = 8;
  for (i32 i = 0; i < 4; i++) {
    nuapi.unkb8[i] = 0.0f;
  }
  nuapi.unkf0 = 1.0f;
  memset(nuapi.unke0, 0, sizeof(nuapi.unke0));
}

// FUNCTION: LEGOBATMAN 0x006d52f0
void NuFrameBegin(void) {
  nuapi.nuframe_begin_cnt++;
  NuPortalInit();
  NuTexUnk006e6ba0();
  NuMouseRead();
  NuKeyboardRead();
  NuOcclusionManagerBeginFrame();
  ((InstSurfSlots *)&nuspecial_shadow_manager)->ReleaseAll();
}

// Scanlines left in this frame at the current refresh (name unknown):
// returns 1 when fewer than min_lines remain, else lets the background
// thread run and returns 0.
// FUNCTION: LEGOBATMAN 0x006d5320
int NuTimeUnk006d5320(int min_lines) {
  NUTIME now;
  NUTIME diff;
  int remaining = 0;
  int lines;
  f32 x;

  NuTimeGet(&now);
  NuTimeSub(&diff, &now, &nuapi.time2);
  x = NuTimeSeconds(&diff) * 272.0f * 60.0f;
  lines = (int)x;
  if (nuapi.fps == 60.0f)
    remaining = 0xff - lines;
  else if (nuapi.fps == 50.0f)
    remaining = 0x131 - lines;
  else if (nuapi.fps == 30.0f)
    remaining = 0x1e0 - lines;
  else if (nuapi.fps == 25.0f)
    remaining = 0x244 - lines;
  if (remaining >= min_lines) {
    bgSuspendMain(remaining);
    return 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006d5420
void NuFrameSetMinDelay(int delay) { nuapi_min_delay = delay; }

// FUNCTION: LEGOBATMAN 0x006d5430
void PrintStartupString(int colour, char *fmt, ...) {
  char buf[256];
  va_list args;

  va_start(args, fmt);
  vsprintf(buf, fmt, args);
  NuQFntPushPrintMode(2);
  NuQFntPushCoordinateSystem(1);
  NuQFntSet((vufnt_s *)system_qfont);
  NuQFntSetColour((vufnt_s *)system_qfont, colour);
  NuQFntSetScale((vufnt_s *)system_qfont, 0.7f, 0.7f);
  NuQFntPrintEx((vufnt_s *)system_qfont, 0x140, g_nuStartupStringY * 8, 0x10,
                buf);
  NuQFntPopPrintMode();
  NuQFntPopCoordinateSystem();
  g_nuStartupStringY += 0x14;
}

// Prints a pending message on the startup screen (name unknown).
// FUNCTION: LEGOBATMAN 0x006d5500
void NuUnk006d5500(void) {
  if ((char *)GetPCStartupMessage() != 0)
    PrintStartupString(-1, (char *)GetPCStartupMessage());
}

// FUNCTION: LEGOBATMAN 0x006d5520
void NuRegisterEndFrameCallBackFn(void (*callback)(void)) {
  nuapi_endframe_callbackfn = callback;
}

// FUNCTION: LEGOBATMAN 0x006d5530
void NuTerminateHardware(void) {}

// __restrict: without it VC8 reloads through argv after the first store,
// unlike the original.
// from saga-pc nu2api/nucore_includes.c
// FUNCTION: LEGOBATMAN 0x006d5540
void NuCommandLine(int *__restrict argc, char ***__restrict argv) {
  nucmdline.argc = *argc;
  nucmdline.argv = *argv;
}

// FUNCTION: LEGOBATMAN 0x006d5560
void NuDisableOSMenuFreeze(void) { nuapi.disable_os_menu_freeze = 1; }

// FUNCTION: LEGOBATMAN 0x006d5570
void NuMultiThreadRender(int state) { nuapi.multi_thread_render = state; }

// FUNCTION: LEGOBATMAN 0x006d5580
void *NuAPIGetCurrentGScene(void) { return nuapi.current_gscene; }

// FUNCTION: LEGOBATMAN 0x006d5590
void NuAPISetCurrentGScene(void *gsc) { nuapi.current_gscene = gsc; }

// FUNCTION: LEGOBATMAN 0x006d55a0
void NuPadUseCorrectDeadZoning(int state) { UseCorrectDeadZoning = state; }

// FUNCTION: LEGOBATMAN 0x006db310
void NuFrameLimitUnk006db310(void) {
  i32 frames;
  NUTIME cur;
  NUTIME delta;
  f32 secs;
  f32 per;
  f32 base;

  switch (NuVideoGetSwapMode()) {
  case 1:
    frames = 0;
    break;
  case 5:
    frames = 1;
    break;
  case 6:
    frames = 2;
    break;
  default:
    Unk006d24b0();
    break;
  }
  base = 1.0f / nuapi.fps;
  per = base * frames;
  if (g_unk00b03938 == 0 || nuapi_forced_frame_time - nuapi.unk50 < frames) {
    if (nuapi_forced_frame_time - nuapi.unk50 < frames) {
      while (nuapi_forced_frame_time - nuapi.unk50 < frames)
        NuVideoWaitForVSync();
    }
  } else {
    NuTimeGetChecked(&cur);
    NuTimeSubInl(&delta, &cur, &nuapi.time);
    secs = NuTimeSeconds(&delta);
    if (secs > per * (1.0 - 0.1f) && secs < per * (1.0 + 0.1f)) {
      while (NuTimeSeconds(&delta) < per * (1.0 + 0.1f)) {
        NuTimeSeconds(&delta);
        NuTimeGetChecked(&cur);
        NuTimeSubInl(&delta, &cur, &nuapi.time);
      }
    }
  }
  nuapi.unk50 = nuapi_forced_frame_time;
}

// Scans the command line for PADRECORD/PADPLAY <file> (name unknown). The
// original reads *argv again for the second comparison; volatile stands in for
// whatever made it do so.
// FUNCTION: LEGOBATMAN 0x006dd5d0
void NuPadUnk006dd5d0(void) {
  int argc = nucmdline.argc;
  char **argv;

  if (argc > 0) {
    argv = nucmdline.argv;
    do {
      if (*argv == 0)
        break;
      if (NuStrICmp(*argv, "PADRECORD") == 0) {
        argv++;
        if (--argc == 0)
          Unk006d24b0();
        nuapi.pad_record.filepath = *argv;
        nuapi.pad_record.mode = 1;
      } else if (NuStrICmp(*(char *volatile *)argv, "PADPLAY") == 0) {
        argv++;
        if (--argc == 0)
          Unk006d24b0();
        nuapi.pad_record.filepath = *argv;
        nuapi.pad_record.mode = 2;
      }
      argc--;
      argv++;
    } while (argc > 0);
    nucmdline.argv = argv;
    nucmdline.argc = argc;
  }
}

// FUNCTION: LEGOBATMAN 0x006e0240
f32 NuFrameEnd(void) {
  int grab = 1;
  NUTIME now;

  if (g_configMsgTime > 0.0f) {
    g_configMsgTime -= nuapi.frametime;
    g_nuStartupStringY = 0x14;
    NuRndrBeginScene(1);
    if ((char *)GetPCStartupMessage())
      PrintStartupString(-1, (char *)GetPCStartupMessage());
    NuRndrEndScene();
  }
  NuMtlAnimate(nuapi.frametime);
  NuTexAnimProcess(nuapi.frametime);
  NuWindAnimate((struct nuwind_s *)nuapi.wind, nuapi.frametime);
  NuOcclusionManagerEndFrame();
  NuDisplayListBeginCriticalSection();
  if (!g_unk0094d3a0) {
    if (g_unk009d1334) {
      Sleep(1);
      NuProcessSystemEvents();
    } else {
      int exclusive;
      NuPCShowWinCursor(1);
      exclusive = NudxInput_SetMouseExclusive(0);
      NuSoundSystemSuspend();
      while (!g_unk0094d3a0) {
        Sleep(10);
        if (!NuProcessSystemEvents())
          break;
      }
      NuIsRenderingPossible();
      NuTimeGetChecked(&nuapi.time);
      NuSoundSystemResume();
      NuPCShowWinCursor(0);
      NudxInput_SetMouseExclusive(exclusive);
    }
  } else {
    NuProcessSystemEvents();
    NuIsRenderingPossible();
  }
  NuPadRecordEndFrame();
  NuTimeBarSetRender(-1);
  NuRndrSwapScreenEx(1, nuapi_endframe_callbackfn);
  {
    NUTIME delta;
    NuTimeGetChecked(&now);
    NuTimeSubInl(&delta, &now, &nuapi.time);
    nuapi.frametime = NuTimeSeconds(&delta);
    nuapi.time = now;
  }
  ((void (*)(int, int, int, char *))NuTimeBarSlotSetEx)(-1, 8, nuapi.unke0[2],
                                                        "GEOMS");
  ((void (*)(int, int, int, char *))NuTimeBarSlotSetEx)(-1, 9, nuapi.unke0[3],
                                                        "VERTS");
  elapsedShaderTimeAPI += nuapi.frametime;
  NuDisplayListEndCriticalSection();
  NuTimeGetChecked(&nuapi.time2);
  bgSuspendMain(nuapi_min_delay);
  NuPadUpdatePads();
  nuapi.frame_count++;
  if (nuapi.forced_frame_time != 0.0f)
    nuapi.frametime = nuapi.forced_frame_time;
  f32 t = NuPostEffectTiming(&grab);
  if (t != 0.0f) {
    nuapi.frametime = t;
    if (grab)
      NuMovieGrabFrame();
  } else {
    NuMovieGrabFrame();
  }
  nuapi.nuframe_begin_cnt--;
  nuapi.disable_os_menu_freeze = 0;
  if (nu2api_paused == 0.0f)
    nuapi.unk4c += nuapi.frametime;
  NuScreenDump();
  ((InstSurfSlots *)&nuspecial_shadow_manager)->ReleaseAll();
  return nuapi.frametime;
}
