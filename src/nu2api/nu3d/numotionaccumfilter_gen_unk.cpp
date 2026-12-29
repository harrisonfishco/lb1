// nu2api/nu3d: NuMotionAccumFilterGen (RTTI vtable 0x897cac; saga
// nupostfilter_generic.cpp). File name by analogy with the
// nuprocesscolourfilter_gen.cpp anchor at 0x701e80; unproven.

#include "../nucore/common.h"
#include "../nucore/nuapi_unk.h"
#include "nupostfilter_gen_unk.h"
#include "pc/pc_types.h"
#include "pc/pcdevice_unk.h"
#include <string.h>

// FUNCTION: LEGOBATMAN 0x00701300
inline NuMotionAccumFilterGen::NuMotionAccumFilterGen() {
  f10 = 0;
  blend = 1.0f;
  f18 = 0.0f;
  frames = 1;
  mode = 0;
  current_frame = 0;
  b28 = false;
  b29 = false;
}

// SYNTHETIC: LEGOBATMAN 0x00701330 NuMotionAccumFilterGen::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x00701350
void NuMotionAccumFilterGen::initResources() {}

// FUNCTION: LEGOBATMAN 0x00701360
void NuMotionAccumFilterGen::destroyResources() {}

// FUNCTION: LEGOBATMAN 0x00701370
void NuMotionAccumFilterGen::initTextureResources(i32 width, i32 height) {
  accumulation_texture = NuEffectTexCreate2D(width, height, 1, 0x21, 2);
}

// FUNCTION: LEGOBATMAN 0x007013a0
void NuMotionAccumFilterGen::destroyTextureResources() {
  NuEffectTexDestroy(accumulation_texture);
}

f32 NuPowCached(f32 x, f32 y);
// GLOBAL: LEGOBATMAN 0x029dcc24
extern i32 g_unk029dcc24;
// GLOBAL: LEGOBATMAN 0x00b09808
extern i32 PCDeviceSamplerInvalidation[][2];

#define MotionAccumSetShaders(shaders)                                         \
  {                                                                            \
    Unk006fe540Shaders *shaders_v = (shaders);                                 \
    if (shaders_v != 0) {                                                      \
      if (g_nutex_029dcbec != shaders_v->vertex) {                             \
        PCDeviceSetVertexShader(shaders_v->vertex);                            \
        g_nutex_029dcbec = shaders_v->vertex;                                  \
      }                                                                        \
      if (g_nutex_029dcbf0 != shaders_v->pixel) {                              \
        PCDeviceSetPixelShader(shaders_v->pixel);                              \
        g_nutex_029dcbf0 = shaders_v->pixel;                                   \
      }                                                                        \
    } else {                                                                   \
      PCDeviceSetVertexShader(0);                                              \
      PCDeviceSetPixelShader(0);                                               \
      g_nutex_029dcbec = 0;                                                    \
      g_nutex_029dcbf0 = 0;                                                    \
    }                                                                          \
  }

#define MotionAccumBindTexture(texture, stage)                                 \
  {                                                                            \
    PCEffectTexView *texture_v = (texture);                                    \
    u32 stage_v = (stage);                                                     \
    if (texture_v != 0) {                                                      \
      u32 *t = PCGraphicsEffectTextureSampler(                                 \
          (UnkGraphicsRenderTexture *)texture_v);                              \
      if (PCDeviceSamplerInvalidation[stage_v][0] != t[0] ||                   \
          PCDeviceSamplerInvalidation[stage_v][1] != t[1]) {                   \
        PCGraphicsSetSamplerTuple(stage_v,                                     \
                                  PCGraphicsEffectTextureSampler(              \
                                      (UnkGraphicsRenderTexture *)texture_v)); \
      }                                                                        \
    }                                                                          \
    PCGraphicsBindEffectTexture(texture_v, stage_v);                           \
  }

#define MOTION_ACCUM_SET_SAMPLING(texture)                                     \
  do {                                                                         \
    PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)(texture), 1, 1,   \
                                           0);                                 \
    PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)(texture), 2, 2);    \
  } while (0)

// name is a pairing hint (saga-pc-guess): verify
// FUNCTION: LEGOBATMAN 0x007013b0
void NuMotionAccumFilterGen::render() {
  i32 saved = g_unk029dcc24;
  PCEffectTexView *color = ((PCEffectTexView *)g_d3dCoreGrab.textures[0]);
  f32 weights[256];
  f32 sum = 0.0f;
  i32 i;
  for (i = 0; i < f10; i++) {
    f32 position = (f32)(i + 1) / f10;
    weights[i] = NuPowCached(position, f18);
    sum += weights[i];
  }
  for (i = 0; i < f10; i++) {
    weights[i] *= 1.0f / sum;
  }
  sum = 0.0f;
  for (i = 0; i < f10; i++) {
    sum += weights[i];
    weights[i] /= sum;
  }
  i32 divisor = frames;
  if (divisor > 1) {
    for (i = 0; i < f10; i++) {
      weights[i] /= divisor;
    }
  }
  if (++current_frame == mode) {
    current_frame = 0;
  }
  MotionAccumSetShaders((Unk006fe540Shaders *)program);
  f32 params[4];
  params[1] = 0.0f;
  params[2] = 0.0f;
  params[3] = 0.0f;
  params[0] = weights[current_frame / frames];
  PCDeviceSetPixelShaderConstantsF(0x8a, params, 1);
  MOTION_ACCUM_SET_SAMPLING(color);
  MotionAccumBindTexture(color, 0);
  MOTION_ACCUM_SET_SAMPLING(accumulation_texture);
  MotionAccumBindTexture((PCEffectTexView *)accumulation_texture, 1);
  FUN_006f4a80((Unk006f4a80Tex *)accumulation_texture, 0, 0);
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  FUN_006e84a0();
  MotionAccumSetShaders((Unk006fe540Shaders *)program);
  PCDeviceSetPixelShaderConstantsF(0x8a, params, 1);
  MOTION_ACCUM_SET_SAMPLING(color);
  MotionAccumBindTexture((PCEffectTexView *)accumulation_texture, 0);
  MOTION_ACCUM_SET_SAMPLING(accumulation_texture);
  MotionAccumBindTexture((PCEffectTexView *)accumulation_texture, 1);
  FUN_006f49e0(saved);
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  FUN_006e84a0();
}

// FUNCTION: LEGOBATMAN 0x007017a0
f32 NuMotionAccumFilterGen::FUN_007017a0(i32 *out) {
  i32 n = f10;
  if (n == 0 || nuapi.forced_frame_time == 0.0f) {
    *out = 1;
    return 0.0f;
  }
  if (blend > 1.0f) {
    blend = 1.0f;
  }
  if (blend < 0.0f) {
    blend = 0.0f;
  }
  f32 r = nuapi.forced_frame_time / n;
  *out = current_frame == 0;
  return r;
}

void Unk_006ea580(i32 *width, i32 *height);
// GLOBAL: LEGOBATMAN 0x009a7680
static f32 g_unk009a7680 = 0.5f;
// GLOBAL: LEGOBATMAN 0x02a109e0
extern f32 g_unk02a109e0[16];

// FUNCTION: LEGOBATMAN 0x00701810
f32 *NuMotionAccumFilterGen::FUN_00701810() {
  if (frames <= 1)
    return 0;
  f32 t;
  f32 dx = 0.0f;
  f32 dy = 0.0f;
  i32 idx = current_frame % frames;
  i32 n = frames;
  if (n == 1) {
  } else if (frames == 2) {
    switch (current_frame % (frames * 2)) {
    case 0:
      dx = -g_unk009a7680;
      dy = g_unk009a7680;
      break;
    case 1:
      dx = g_unk009a7680;
      dy = -g_unk009a7680;
      break;
    case 2:
      t = -g_unk009a7680;
      dx = t;
      dy = t;
      break;
    case 3: {
      f32 v = g_unk009a7680;
      dx = v;
      dy = v;
    } break;
    }
  } else if (frames == 3) {
    switch (current_frame % (frames * 2)) {
    case 0:
      t = -g_unk009a7680;
      dx = t;
      dy = t;
      break;
    case 1:
      dx = g_unk009a7680;
      dy = -g_unk009a7680;
      break;
    case 2:
      dx = 0.0f;
      dy = g_unk009a7680;
      break;
    case 3:
      dx = -g_unk009a7680;
      dy = g_unk009a7680;
      break;
    case 4: {
      f32 v = g_unk009a7680;
      dx = v;
      dy = v;
    } break;
    case 5:
      dx = 0.0f;
      dy = -g_unk009a7680;
      break;
    }
  } else if (frames == 4) {
    switch (idx) {
    case 0:
      dx = -g_unk009a7680;
      dy = g_unk009a7680;
      break;
    case 1: {
      f32 v = g_unk009a7680;
      dx = v;
      dy = v;
    } break;
    case 2:
      t = -g_unk009a7680;
      dx = t;
      dy = t;
      break;
    case 3:
      dx = g_unk009a7680;
      dy = -g_unk009a7680;
      break;
    }
  } else if (frames == 8) {
    switch (idx) {
    case 0:
      dx = -g_unk009a7680;
      dy = g_unk009a7680;
      break;
    case 1: {
      f32 v = g_unk009a7680;
      dx = v;
      dy = v;
    } break;
    case 2:
      t = -g_unk009a7680;
      dx = t;
      dy = t;
      break;
    case 3:
      dx = g_unk009a7680;
      dy = -g_unk009a7680;
      break;
    case 4:
      dx = g_unk009a7680 * -2.0;
      dy = 0.0f;
      break;
    case 5:
      dx = 0.0f;
      dy = g_unk009a7680 + g_unk009a7680;
      break;
    case 6:
      dx = g_unk009a7680 + g_unk009a7680;
      dy = 0.0f;
      break;
    case 7:
      dx = 0.0f;
      dy = g_unk009a7680 * -2.0;
      break;
    }
  } else if (frames == 16) {
    switch (idx) {
    case 0:
      dx = -g_unk009a7680;
      dy = 0.0f;
      break;
    case 1:
      dx = -g_unk009a7680;
      dy = g_unk009a7680;
      break;
    case 2:
      dx = 0.0f;
      dy = g_unk009a7680;
      break;
    case 3: {
      f32 v = g_unk009a7680;
      dx = v;
      dy = v;
    } break;
    case 4:
      dx = g_unk009a7680;
      dy = 0.0f;
      break;
    case 5:
      dx = g_unk009a7680;
      dy = -g_unk009a7680;
      break;
    case 6:
      dx = 0.0f;
      dy = -g_unk009a7680;
      break;
    case 7:
      t = -g_unk009a7680;
      dx = t;
      dy = t;
      break;
    case 8:
      dx = g_unk009a7680 * -2.0;
      dy = 0.0f;
      break;
    case 9:
      dx = g_unk009a7680 * -2.0;
      dy = g_unk009a7680 + g_unk009a7680;
      break;
    case 10:
      dx = 0.0f;
      dy = g_unk009a7680 + g_unk009a7680;
      break;
    case 11: {
      f32 v = g_unk009a7680 + g_unk009a7680;
      dx = v;
      dy = v;
    } break;
    case 12:
      dx = g_unk009a7680 + g_unk009a7680;
      dy = 0.0f;
      break;
    case 13:
      t = g_unk009a7680;
      dx = g_unk009a7680 + t;
      dy = g_unk009a7680 * -2.0;
      break;
    case 14:
      dx = 0.0f;
      dy = g_unk009a7680 * -2.0;
      break;
    case 15: {
      f32 v = g_unk009a7680 * -2.0;
      dx = v;
      dy = v;
    } break;
    }
  }
  u32 w = 0;
  u32 h = 0;
  Unk_006ea580((i32 *)&w, (i32 *)&h);
  memset(g_unk02a109e0, 0, 0x40);
  g_unk02a109e0[0] = 1.0f;
  g_unk02a109e0[5] = 1.0f;
  g_unk02a109e0[10] = 1.0f;
  g_unk02a109e0[15] = 1.0f;
  g_unk02a109e0[12] = dx / w;
  g_unk02a109e0[13] = dy / h;
  return g_unk02a109e0;
}

// Keeps the header-inline copies above alive until their real callers are
// matched.
#pragma inline_depth(0)
#pragma inline_depth()
