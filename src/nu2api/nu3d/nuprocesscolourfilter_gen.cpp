// nu2api/nu3d/nuprocesscolourfilter_gen.cpp: leaked __FILE__ at 0x701e80.
// NuProcessColourFilterGen (RTTI vtable 0x897cfc; saga
// nupostfilter_generic.cpp).

#include "pc/pc_types.h"
#include <math.h>

#include "../nucore/common.h"
#include "../numath/nutrig_unk.h"
#include "../numath/nuvec.h"

struct UnkGraphicsRenderTexture;
struct UnkRenderTexFilter;
struct UnkRenderTexWrap;
struct PCEffectTexView;
struct Unk006fe540Shaders {
  void *vertex;
  void *pixel;
};
extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data,
                                                 u32 count);
extern "C" void PCDeviceSetVertexShader(void *shader);
extern "C" void PCDeviceSetPixelShader(void *shader);
u32 *PCGraphicsEffectTextureSampler(UnkGraphicsRenderTexture *texture);
void PCGraphicsSetSamplerTuple(u32 stage, const u32 *tuple);
void PCGraphicsBindEffectTexture(PCEffectTexView *texture, u32 stage);
void PCGraphicsEffectTextureSetFilterFields(struct nueffecttex_s *tex,
                                            i32 first, i32 second, i32 third);
void PCGraphicsEffectTextureSetLowNibbles(struct nueffecttex_s *tex, u32 low,
                                          u32 high);
void PCGraphicsEffectTextureSetWrapFields(struct nueffecttex_s *tex, i32 first,
                                          i32 second);
void FUN_006f49e0(i32 mode);
void FUN_006e84a0();
extern void *g_nutex_029dcbec;
extern void *g_nutex_029dcbf0;

// GLOBAL: LEGOBATMAN 0x029dcc24
extern i32 g_unk029dcc24;
// GLOBAL: LEGOBATMAN 0x00b09808
extern i32 PCDeviceSamplerInvalidation[][2];

// Stand-in for 0x006fe540 (lives in numainfilter_gen_unk.cpp): gives render
// its register convention.
static void Nu3dSetShaders(Unk006fe540Shaders *shaders) {
  if (shaders != 0) {
    if (g_nutex_029dcbec != shaders->vertex) {
      PCDeviceSetVertexShader(shaders->vertex);
      g_nutex_029dcbec = shaders->vertex;
    }
    if (g_nutex_029dcbf0 != shaders->pixel) {
      PCDeviceSetPixelShader(shaders->pixel);
      g_nutex_029dcbf0 = shaders->pixel;
    }
  } else {
    PCDeviceSetVertexShader(0);
    PCDeviceSetPixelShader(0);
    g_nutex_029dcbec = 0;
    g_nutex_029dcbf0 = 0;
  }
}

static __forceinline void BindEffectTexture(UnkGraphicsRenderTexture *texture,
                                            u32 stage) {
  if (texture != 0) {
    u32 *s = PCGraphicsEffectTextureSampler(texture);
    if (PCDeviceSamplerInvalidation[stage][0] != (i32)s[0] ||
        PCDeviceSamplerInvalidation[stage][1] != (i32)s[1]) {
      PCGraphicsSetSamplerTuple(stage, PCGraphicsEffectTextureSampler(texture));
    }
  }
  PCGraphicsBindEffectTexture((PCEffectTexView *)texture, stage);
}

struct NuPostFilterGen {
  NuPostFilterGen() : enabled(false) {}
  virtual ~NuPostFilterGen() {}
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
  virtual void reset();
  virtual void resetAll();
  virtual bool isEnabled();

  bool enabled; // 0x04
  i32 program;  // 0x08
};

struct NuProcessColourFilterGen : NuPostFilterGen {
  NuProcessColourFilterGen();
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();

  const f32 *constants;              // 0x0c, two float4
  UnkGraphicsRenderTexture *texture; // 0x10
  bool b14;                          // 0x14
};

// FUNCTION: LEGOBATMAN 0x00701e40
NuProcessColourFilterGen::NuProcessColourFilterGen() {
  b14 = false;
  texture = 0;
}

extern "C" void *NuMemAllocFn(int size, const char *file, int line);
f32 NuFloorF(f32 f);
// FUNCTION: LEGOBATMAN 0x00701e80
u8 *__stdcall NuProcessColourBuildGradient(i32 width, i32 height) {
  u8 *buf =
      (u8 *)NuMemAllocFn(width * height * 4,
                         "c:\\tt\\legobatman1_clean\\batman_"
                         "resub2\\nu2api\\nu3d\\nuprocesscolourfilter_gen.cpp",
                         0x23);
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

extern "C" f32 NuFsqrt(f32 f);
void FUN_0071b5e0(f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1, u32 colour);

// Draws a wireframe sphere of radius 0.1 around center.
// FUNCTION: LEGOBATMAN 0x00729af0
void Unk_00729af0(NUVEC *center, u32 colour) {
  const f32 radius = 0.1f;
  NUVEC first;
  NUVEC second;
  f64 radius_squared = radius * radius;
  f32 first_radius;
  f32 second_radius;
  f32 first_height;
  f32 second_height;
  i32 latitude;
  i32 angle;
  f32 cosine;
  f32 sine;

  for (latitude = 0; latitude < 8; latitude++) {
    if (latitude < 4) {
      first_radius = radius * NuSinApprox(latitude * 0x1000);
    } else {
      first_radius = radius * NuSinApprox((8 - latitude) * 0x1000);
    }
    if (latitude < 3) {
      second_radius = radius * NuSinApprox((latitude + 1) * 0x1000);
    } else {
      second_radius = radius * NuSinApprox((7 - latitude) * 0x1000);
    }
    first_height = NuFsqrt(radius_squared - first_radius * first_radius);
    second_height = NuFsqrt((radius * radius) - second_radius * second_radius);
    if (latitude > 4) {
      first_height = -first_height;
    }
    if (latitude > 3) {
      second_height = -second_height;
    }
    first_height += center->y;
    second_height += center->y;
    for (angle = 0; angle < 0x10000; angle += 0x2000) {
      cosine = NuSinApprox(angle + 0x4000);
      sine = NuSinApprox(angle);
      first.x = center->x + first_radius * cosine;
      first.y = first_height;
      first.z = center->z + first_radius * sine;
      second.x = center->x + second_radius * cosine;
      second.y = second_height;
      second.z = center->z + second_radius * sine;
      FUN_0071b5e0(first.x, first.y, first.z, second.x, second.y, second.z,
                   colour);
      if (latitude != 0) {
        second.x = center->x + first_radius * NuSinApprox(angle + 0x6000);
        second.y = first_height;
        second.z = center->z + first_radius * NuSinApprox(angle + 0x2000);
        FUN_0071b5e0(first.x, first.y, first.z, second.x, second.y, second.z,
                     colour);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00701e60
void NuProcessColourFilterGen::initResources() {}

// FUNCTION: LEGOBATMAN 0x00701e70
void NuProcessColourFilterGen::destroyResources() {}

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
  BindEffectTexture(scene, 0);
  if (texture != 0) {
    PCGraphicsEffectTextureSetFilterFields((struct nueffecttex_s *)texture, 2,
                                           2, 1);
    PCGraphicsEffectTextureSetWrapFields((struct nueffecttex_s *)texture, 2, 2);
    BindEffectTexture(texture, 1);
  }
  FUN_006f49e0(mode);
  FUN_006e84a0();
  PCGraphicsBindEffectTexture(0, 0);
  PCGraphicsBindEffectTexture(0, 1);
}
