// nu2api/nu3d/nuprocesscolourfilter_gen.cpp: leaked __FILE__ at 0x701e80.
// NuProcessColourFilterGen (RTTI vtable 0x897cfc; saga
// nupostfilter_generic.cpp).

#include <math.h>

#include "../nucore/common.h"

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
void PCGraphicsEffectTextureSetFilterFields(UnkRenderTexFilter *texture,
                                            i32 first, i32 second, i32 third);
void PCGraphicsEffectTextureSetLowNibbles(UnkGraphicsRenderTexture *texture,
                                          i32 first, i32 second);
void PCGraphicsEffectTextureSetWrapFields(UnkRenderTexWrap *texture, i32 first,
                                          i32 second);
void FUN_006f49e0(i32 mode);
void FUN_006e84a0();
extern void *g_nutex_029dcbec;
extern void *g_nutex_029dcbf0;

// GLOBAL: LEGOBATMAN 0x009d0fbc
extern UnkGraphicsRenderTexture *g_unk009d0fbc;
// GLOBAL: LEGOBATMAN 0x029dcc24
extern i32 g_unk029dcc24;
// GLOBAL: LEGOBATMAN 0x00b09808
extern i32 g_unk00b09808[][2];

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
    if (g_unk00b09808[stage][0] != (i32)s[0] ||
        g_unk00b09808[stage][1] != (i32)s[1]) {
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
f32 FUN_00689060(f32 f);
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
    v = (f32)log((f64)v);
    f32 g = 1.0f / v;
    for (i32 i = 0; i < width; i++) {
      f32 u = (f32)i / (f32)(width - 1);
      u = (f32)pow(u, g);
      u8 c = (u8)(i32)FUN_00689060(u * (f64)255.99f);
      *p++ = c;
      *p++ = c;
      *p++ = c;
      *p++ = 0xff;
    }
  }
  return buf;
}

// SYNTHETIC: LEGOBATMAN 0x00729ad0 NuProcessColourFilterGen::`scalar deleting destructor'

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
  UnkGraphicsRenderTexture *scene = g_unk009d0fbc;
  i32 mode = g_unk029dcc24;
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  Nu3dSetShaders((Unk006fe540Shaders *)program);
  PCDeviceSetPixelShaderConstantsF(0xa0, constants, 1);
  PCDeviceSetPixelShaderConstantsF(0xa1, constants + 4, 1);
  PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)scene, 2, 2, 1);
  PCGraphicsEffectTextureSetLowNibbles(scene, 0, 2);
  PCGraphicsEffectTextureSetWrapFields((UnkRenderTexWrap *)scene, 2, 2);
  BindEffectTexture(scene, 0);
  if (texture != 0) {
    PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)texture, 2, 2,
                                           1);
    PCGraphicsEffectTextureSetWrapFields((UnkRenderTexWrap *)texture, 2, 2);
    BindEffectTexture(texture, 1);
  }
  FUN_006f49e0(mode);
  FUN_006e84a0();
  PCGraphicsBindEffectTexture(0, 0);
  PCGraphicsBindEffectTexture(0, 1);
}
