// nu2api/nu3d: NuSpeedBlurFilterGen (RTTI vtable 0x897cd4; saga
// nupostfilter_generic.cpp). File name by analogy with the
// nuprocesscolourfilter_gen.cpp anchor at 0x701e80; unproven.

#include "../nucore/common.h"
#include "../numath/numtx.h"
#include "../numath/numtx_api.h"
#include "../numath/nuvec4.h"
#include "nupostfilter_gen_unk.h"
#include "pc/pc_types.h"
#include "pc/pcdevice_unk.h"

// GLOBAL: LEGOBATMAN 0x009a22e4
static f32 motionFactorPan = 0.01f;
// GLOBAL: LEGOBATMAN 0x009a22e8
static f32 motionFactorPanClamp = 0.02f;
// GLOBAL: LEGOBATMAN 0x009a22ec
static f32 motionFactorPull = -0.024f;

void NuVec4Scale(NUVEC4 *out, NUVEC4 *input, f32 scale);

// FUNCTION: LEGOBATMAN 0x00701bf0
inline NuSpeedBlurFilterGen::NuSpeedBlurFilterGen() {}

// SYNTHETIC: LEGOBATMAN 0x00701c00 NuSpeedBlurFilterGen::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x00701c20
void NuSpeedBlurFilterGen::initResources() {}

// FUNCTION: LEGOBATMAN 0x00701c30
void NuSpeedBlurFilterGen::destroyResources() {}

// FUNCTION: LEGOBATMAN 0x00701c40
void NuSpeedBlurFilterGen::initTextureResources(i32 width, i32 height) {
  texture = NuEffectTexCreate2D(width / 2, height / 2, 1, 0x21, 2);
  PCGraphicsEffectTextureSetFilterFields(texture, 2, 2, 0);
  PCGraphicsEffectTextureSetWrapFields(texture, 2, 2);
}

// FUNCTION: LEGOBATMAN 0x00701c90
void NuSpeedBlurFilterGen::destroyTextureResources() {
  NuEffectTexDestroy(texture);
}

void NuVec4MtxTransformH(NUVEC4 *out, const NUVEC4 *v, const NUMTX *m);

// FUNCTION: LEGOBATMAN 0x00701ca0
NUVEC4 NuSpeedBlurFilterGen::computeBlurVec() {
  NUMTX previous_inverse;
  NUMTX current_inverse;
  NUVEC4 motion;
  NuMtxInvH(&previous_inverse, &cam->view);
  NuMtxInvH(&current_inverse, &cam->proj);
  NuVec4MtxTransformH(&motion, (NUVEC4 *)&previous_inverse.m30, &cam->proj);
  if (motion.z < 0.0f) {
    NuVec4MtxTransformH(&motion, (NUVEC4 *)&current_inverse.m30, &cam->view);
    motion.x = motion.x * -1.0;
    motion.y = motion.y * -1.0;
    motion.z = motion.z * -1.0;
  }
  NuVec4Scale(&motion, &motion, 1.0f / motion.w);
  motion.x *= motionFactorPan;
  motion.y *= motionFactorPan;
  motion.z *= motionFactorPull;
  NuVec4Scale(&motion, &motion, cam->scale);
  motion.x =
      motion.x < -motionFactorPanClamp
          ? -motionFactorPanClamp
          : (motion.x > motionFactorPanClamp ? motionFactorPanClamp : motion.x);
  motion.y =
      motion.y < -motionFactorPanClamp
          ? -motionFactorPanClamp
          : (motion.y > motionFactorPanClamp ? motionFactorPanClamp : motion.y);
  NUVEC4 result = motion;
  result.w = 0.0f;
  return result;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00701e20
void NuSpeedBlurSetMotionFactors(f32 pan, f32 pull, f32 clamp) {
  motionFactorPan = pan;
  motionFactorPull = pull;
  motionFactorPanClamp = clamp;
}

// GLOBAL: LEGOBATMAN 0x009a22e0
extern f32 g_unk009a22e0;
// GLOBAL: LEGOBATMAN 0x029dcc24
extern i32 g_unk029dcc24;

struct __declspec(align(16)) NuSpeedBlurConstants {
  NuSpeedBlurConstants(NuSpeedBlurFilterGen *filter)
      : zero(0.0f), scale(filter->cam->scale * g_unk009a22e0),
        blur(filter->computeBlurVec()) {}
  f32 zero;
  f32 scale;
  f32 pad[2];
  NUVEC4 blur;
};

// from saga-pc nu2api/nu3d_includes.cpp (NuSpeedBlurFilterGen::render)
// FUNCTION: LEGOBATMAN 0x007298d0
inline void NuSpeedBlurFilterGen::render() {
  i32 mode = g_unk029dcc24;
  UnkGraphicsRenderTexture *color =
      (UnkGraphicsRenderTexture *)g_d3dCoreGrab.textures[0];
  UnkGraphicsRenderTexture *depth =
      (UnkGraphicsRenderTexture *)g_d3dCoreGrab.surfaces[2] != 0
          ? (UnkGraphicsRenderTexture *)g_d3dCoreGrab.surfaces[2]
          : (UnkGraphicsRenderTexture *)g_d3dCoreGrab.textures[3];
  NuSpeedBlurConstants values(this);
  if (texture != 0) {
    NuPostFilter::copy(texture, 0, (nueffecttex_s *)color, 0, g_unk029f3e2c, 0);
  }
  Unk006fe540Shaders *shaders = (Unk006fe540Shaders *)program;
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  Nu3dSetShaders(shaders);
  PCDeviceSetVertexShaderConstantsF(0x80, &values.zero, 2);
  PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)color, 2, 2, 1);
  PCGraphicsEffectTextureSetLowNibbles((nueffecttex_s *)color, 0, 2);
  PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)color, 2, 2);
  Nu3dIncludesBindEffectTexture(color, 0);
  PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)depth, 2, 2, 1);
  PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)depth, 2, 2);
  Nu3dIncludesBindEffectTexture(depth, 4);
  Nu3dIncludesBindEffectTexture(
      texture != 0 ? (UnkGraphicsRenderTexture *)texture : color, 9);
  FUN_006f49e0(mode);
  FUN_006e84b0();
  PCGraphicsBindEffectTexture(0, 0);
  PCGraphicsBindEffectTexture(0, 1);
  PCGraphicsBindEffectTexture(0, 4);
  PCGraphicsBindEffectTexture(0, 9);
}

// Keeps the header-inline copies above alive until their real callers are
// matched.
#pragma inline_depth(0)
NuPostFilterGen *Unk_InlineUser_00701bf0() { return new NuSpeedBlurFilterGen; }
#pragma inline_depth()
