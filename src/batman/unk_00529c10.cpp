// batman/unk_00529c10.cpp: the end of the original's d3dApiCalls.cpp (leaked
// __FILE__ anchors 0x00529c10 and 0x00529d20).

#include "../nu2api/nu2api_types.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nucore/common.h"
#include "batman_types.h"
#include <stddef.h>

extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);

void NudxFw_ReleaseThumbnailScreenshotData() {
  if (g_unk009d48fc != 0) {
    NuMemFreeFn(g_unk009d48fc, ".\\d3dApiCalls.cpp", 0x339);
  }
  g_unk009d48fc = 0;
  g_unk009d4900 = 0;
}

struct NuKeyboardOwner {
  void Shutdown();
};
class CD3DCore {
public:
  void FUN_0052c140();
  void FUN_0052d010();
};
extern CNuConsole g_nuConsole;
extern NuKeyboardOwner nu_keyboard_owner;
struct CD3DCoreGrab;
extern CD3DCoreGrab g_d3dCoreGrab;
void FUN_00528e90(int);

void PcDestroyPlatform(void) {
  g_nuConsole.CloseOutputUnk0052e520();
  nu_keyboard_owner.Shutdown();
  FUN_00528e90(0);
  (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052c140();
}

struct Unk529c70Obj {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void m3(int a, int b);
};
struct PC_EFFECT_SURFACE {
  static void RestoreResources();
};
struct NuPostFilterGen;
extern NuPostFilterGen *g_unk029f2e18;
extern i32 PS2_REZ_W;
extern i32 PS2_REZ_H;
void FUN_006ff990();
void FUN_006e53a0(int a);
void Unk_006ea5e0(void);
void PCFMVRestoreVideoResources();
void FUN_006ef460(void);
void MovieReleaseTextureAndFinish();
void FUN_006ee320(void);
void Unk_00560a00(void);
i32 ReturnZero_004091d0(void);
void NuTexUnk006e6300();
void NuGScnRestoreDynamicBuffers(void);
void PCDeviceSetDefaultRenderStates(void);
void FUN_006f6cf0();

void FUN_00529c70(int mode) {
  (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052d010();
  if (mode != 0) {
    FUN_006ff990();
  }
  FUN_006e53a0(mode == 1);
  PC_EFFECT_SURFACE::RestoreResources();
  Unk_006ea5e0();
  if ((Unk529c70Obj *)g_unk029f2e18) {
    ((Unk529c70Obj *)g_unk029f2e18)->m3(PS2_REZ_W, PS2_REZ_H);
  }
  PCFMVRestoreVideoResources();
  FUN_006ef460();
  MovieReleaseTextureAndFinish();
  FUN_006ee320();
  Unk_00560a00();
  ReturnZero_004091d0();
  NuTexUnk006e6300();
  NuGScnRestoreDynamicBuffers();
  PCDeviceSetDefaultRenderStates();
  FUN_006f6cf0();
}

extern "C" void NudxFw_DrawFrameStats(f32 x, f32 y);

void FUN_00529d00() { NudxFw_DrawFrameStats(0.0f, 160.0f); }

void NudxFw_GrabThumbnailScreenshotAsBMP(int width, int height) {
  if (g_unk009d48fc != 0) {
    NuMemFreeFn(g_unk009d48fc, ".\\d3dApiCalls.cpp", 0x339);
  }
  g_unk009d48fc = 0;
  g_unk009d4900 = 0;
  g_unk009d4900 =
      (*(CD3DCoreGrabView *)&g_d3dCoreGrab)
          .SaveBackBufferAsBMPInMemory(width, height, &g_unk009d48fc);
}
