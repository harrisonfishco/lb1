// nu2api/nu3d/nuprocesscolourfilter_gen.cpp: leaked __FILE__ at 0x701e80.
// NuProcessColourFilterGen (RTTI vtable 0x897cfc; saga
// nupostfilter_generic.cpp).

#include "pc/pc_types.h"
#include <math.h>

#include "../nucore/common.h"
#include "../numath/nutrig_unk.h"
#include "../numath/nuvec.h"

#include "nupostfilter_gen_unk.h"
#include "pc/pcdevice_unk.h"

// GLOBAL: LEGOBATMAN 0x029dcc24
extern i32 g_unk029dcc24;
// GLOBAL: LEGOBATMAN 0x00b09808
extern i32 PCDeviceSamplerInvalidation[][2];

// FUNCTION: LEGOBATMAN 0x00701e40
NuProcessColourFilterGen::NuProcessColourFilterGen() {
  b14 = false;
  texture = 0;
}

// FUNCTION: LEGOBATMAN 0x00701e60
void NuProcessColourFilterGen::initResources() {}

// FUNCTION: LEGOBATMAN 0x00701e70
void NuProcessColourFilterGen::destroyResources() {}

extern "C" void *NuMemAllocFn(int size, const char *file, int line);
f32 NuFloorF(f32 f);
// FUNCTION: LEGOBATMAN 0x00701e80
u8 *__stdcall NuProcessColourBuildGradient(i32 width, i32 height) {
  u8 *buf = (u8 *)NuMemAllocFn(
      width * height * 4,
      SOURCE_DIR "\\nu2api\\nu3d\\nuprocesscolourfilter_gen.cpp", 0x23);
  u8 *p = buf;
  for (i32 j = 0; j < height; j++) {
    f32 v = (f32)j / (f32)(height - 1);
    v = (v - 0.5) / 0.3606737554073334;
    v = (f32)exp((f64)v);
    f32 g = 1.0f / v;
    for (i32 i = 0; i < width; i++) {
      f32 u = (f32)i / (f32)(width - 1);
      u = (f32)pow(u, g);
      u8 c = (u8)(i32)NuFloorF(u * (f64)255.99f);
      *p++ = c;
      *p++ = c;
      *p++ = c;
      *p++ = 0xff;
    }
  }
  return buf;
}

// SYNTHETIC: LEGOBATMAN 0x00729ad0 NuProcessColourFilterGen::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x00701fe0
void NuProcessColourFilterGen::initTextureResources(i32 width, i32 height) {}

// FUNCTION: LEGOBATMAN 0x00701ff0
void NuProcessColourFilterGen::destroyTextureResources() {}

// FUNCTION: LEGOBATMAN 0x00702000
void NuProcessColourFilterGen::render() {
  UnkGraphicsRenderTexture *scene =
      (UnkGraphicsRenderTexture *)((PCEffectTexView *)
                                       g_d3dCoreGrab.textures[0]);
  i32 mode = g_unk029dcc24;
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  Nu3dSetShaders((Unk006fe540Shaders *)program);
  PCDeviceSetPixelShaderConstantsF(0xa0, constants, 1);
  PCDeviceSetPixelShaderConstantsF(0xa1, constants + 4, 1);
  PCGraphicsEffectTextureSetFilterFields((struct nueffecttex_s *)scene, 2, 2,
                                         1);
  PCGraphicsEffectTextureSetLowNibbles((struct nueffecttex_s *)scene, 0, 2);
  PCGraphicsEffectTextureSetWrapFields((struct nueffecttex_s *)scene, 2, 2);
  Nu3dIncludesBindEffectTexture(scene, 0);
  if (texture != 0) {
    PCGraphicsEffectTextureSetFilterFields((struct nueffecttex_s *)texture, 2,
                                           2, 1);
    PCGraphicsEffectTextureSetWrapFields((struct nueffecttex_s *)texture, 2, 2);
    Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)texture, 1);
  }
  FUN_006f49e0(mode);
  FUN_006e84a0();
  PCGraphicsBindEffectTexture(0, 0);
  PCGraphicsBindEffectTexture(0, 1);
}

extern "C" f32 NuFsqrt(f32 f);
void FUN_0071b5e0(f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1, u32 colour);
