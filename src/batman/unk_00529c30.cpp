// batman/unk_00529c30.cpp: the end of the original's d3dApiCalls.cpp (leaked
// __FILE__ anchors 0x00529c30 and 0x00529d40).

#include "../nu2api/nu2api_types.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nucore/common.h"
#include "batman_types.h"
#include <stddef.h>

extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);

// FUNCTION: LEGOBATMAN 0x00529c30
void NudxFw_ReleaseThumbnailScreenshotData() {
  if (g_unk009d58fc != 0) {
    NuMemFreeFn(g_unk009d58fc, ".\\d3dApiCalls.cpp", 0x339);
  }
  g_unk009d58fc = 0;
  g_unk009d5900 = 0;
}

struct NuKeyboardOwner {
  void Shutdown();
};
class CD3DCore {
public:
  void FUN_0052c160();
  void FUN_0052d030();
};
// GLOBAL: LEGOBATMAN 0x009d0380
extern CNuConsole g_nuConsole;
// GLOBAL: LEGOBATMAN 0x009d0888
extern NuKeyboardOwner nu_keyboard_owner;
struct CD3DCoreGrab;
// GLOBAL: LEGOBATMAN 0x009d08d0
extern CD3DCoreGrab g_d3dCoreGrab;
void FUN_00528eb0(int);

// FUNCTION: LEGOBATMAN 0x00529c60
void PcDestroyPlatform(void) {
  g_nuConsole.CloseOutputUnk0052e540();
  nu_keyboard_owner.Shutdown();
  FUN_00528eb0(0);
  (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052c160();
}

struct Unk529c90Obj {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void m3(int a, int b);
};
struct PC_EFFECT_SURFACE {
  static void RestoreResources();
};
struct NuPostFilterGen;
extern NuPostFilterGen *g_unk029f3e18;
extern i32 PS2_REZ_W;
extern i32 PS2_REZ_H;
void FUN_006ff9c0();
void FUN_006e53d0(int a);
void Unk_006ea610(void);
void PCFMVRestoreVideoResources();
void FUN_006ef490(void);
void MovieReleaseTextureAndFinish();
void FUN_006ee350(void);
void Unk_00560a20(void);
i32 ReturnZero_004091d0(void);
void NuTexUnk006e6330();
void NuGScnRestoreDynamicBuffers(void);
void PCDeviceSetDefaultRenderStates(void);
void FUN_006f6d20();

// FUNCTION: LEGOBATMAN 0x00529c90
void FUN_00529c90(int mode) {
  (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052d030();
  if (mode != 0) {
    FUN_006ff9c0();
  }
  FUN_006e53d0(mode == 1);
  PC_EFFECT_SURFACE::RestoreResources();
  Unk_006ea610();
  if ((Unk529c90Obj *)g_unk029f3e18) {
    ((Unk529c90Obj *)g_unk029f3e18)->m3(PS2_REZ_W, PS2_REZ_H);
  }
  PCFMVRestoreVideoResources();
  FUN_006ef490();
  MovieReleaseTextureAndFinish();
  FUN_006ee350();
  Unk_00560a20();
  ReturnZero_004091d0();
  NuTexUnk006e6330();
  NuGScnRestoreDynamicBuffers();
  PCDeviceSetDefaultRenderStates();
  FUN_006f6d20();
}

extern "C" void NudxFw_DrawFrameStats(f32 x, f32 y);

// FUNCTION: LEGOBATMAN 0x00529d20
void FUN_00529d20() { NudxFw_DrawFrameStats(0.0f, 160.0f); }

// FUNCTION: LEGOBATMAN 0x00529d40
void NudxFw_GrabThumbnailScreenshotAsBMP(int width, int height) {
  if (g_unk009d58fc != 0) {
    NuMemFreeFn(g_unk009d58fc, ".\\d3dApiCalls.cpp", 0x339);
  }
  g_unk009d58fc = 0;
  g_unk009d5900 = 0;
  g_unk009d5900 =
      (*(CD3DCoreGrabView *)&g_d3dCoreGrab)
          .SaveBackBufferAsBMPInMemory(width, height, &g_unk009d58fc);
}
