// nu2api/nucore/nucmdline_unk.cpp: between gcutscn.cpp (0x006ceef0) and
// nupad_gen.cpp (0x006d5700). The two globals are adjacent; saga keeps nuapi
// state in one struct (ref/saga/src/nu2api/nucore/nuapi.h), so model it so.

#include "../nu3d/nu3d_types.h"
#include "nuapi_unk.h"
#include "nustring.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

struct nucmdline_s {
  int argc;
  char **argv;
};

// GLOBAL: LEGOBATMAN 0x00b038e0
nucmdline_s nucmdline;

// __restrict: without it VC8 reloads through argv after the first store,
// unlike the original.
// from saga-pc nu2api/nucore_includes.c
// FUNCTION: LEGOBATMAN 0x006d5540
void NuCommandLine(int *__restrict argc, char ***__restrict argv) {
  nucmdline.argc = *argc;
  nucmdline.argv = *argv;
}

// Mac order after NuTimeScanlines: NuLanguageGet, NuFrameBegin,
// NuFrameSetMinDelay, PrintStartupString, NuPadRecordEndFrame,
// NuRegisterEndFrameCallBackFn, NuTerminateHardware, NuCommandLine,
// NuDisableOSMenuFreeze, NuMultiThreadRender, NuAPI{Get,Set}CurrentGScene,
// NuPadUseCorrectDeadZoning.

// GLOBAL: LEGOBATMAN 0x0099f298
extern int nuapi_min_delay;
// GLOBAL: LEGOBATMAN 0x00b038d0
extern void (*nuapi_endframe_callbackfn)(void);
// GLOBAL: LEGOBATMAN 0x00b038c9
extern char UseCorrectDeadZoning;

// --- NuAPIInit: nuapi (saga NUAPI) is 0xf4 bytes at 0x00adf648; its fields
// are separate globals in this tree.
// GLOBAL: LEGOBATMAN 0x009d5844
extern volatile i32 nuapi_forced_frame_time;
// GLOBAL: LEGOBATMAN 0x0099f294
extern int nuapi_padrec_buffersize;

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

// --- NuFrameBegin (Mac body: NuPortalInit, NuWaterReset, NuMouseRead,
// NuKeyboardRead, NuOcclusionManagerBeginFrame, NuRndrFrameLights::Reset).
void NuPortalInit(void);
void NuTexUnk006e6ba0(void); // NuWaterReset
void NuMouseRead(void);
extern "C" void NuKeyboardRead(void);
void NuOcclusionManagerBeginFrame(void);
// GLOBAL: LEGOBATMAN 0x029e6380
extern NuShadowLightManagerUnk nuspecial_shadow_manager;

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

// FUNCTION: LEGOBATMAN 0x006d5420
void NuFrameSetMinDelay(int delay) { nuapi_min_delay = delay; }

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
extern int g_nuStartupStringY;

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

const char *GetPCStartupMessage(void);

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

void Unk006d24b0(...);

// Scans the command line for PADRECORD/PADPLAY <file> (name unknown). The
// original reloads *argv after NuStrICmp, so it did not see that function's
// body: it is not in nupad_gen.cpp's TU.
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
      } else if (NuStrICmp(*argv, "PADPLAY") == 0) {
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
