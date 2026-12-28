// nu2api/nu3d, file unknown: NuMotionFilterGen::destroyResources (RTTI
// vtable 0x89842c slot 2; Mac releases four shader handles).

#include "../numath/nuvec_api.h"
#include "pc/pc_types.h"
#include <stdlib.h>

#include "../nucore/common.h"
#include "../numath/nuplane.h"
#include "../numath/nuvec.h"
#include "../numath/nuvec4.h"
#include "nu3d_types.h"
#include "nupostfilter_gen_unk.h"
#include "nuspecial.h"
#include "shader_alloc_unk.h"

// GLOBAL: LEGOBATMAN 0x009a779c
f32 g_unk009a779c = 1.0f;
// GLOBAL: LEGOBATMAN 0x009a77a0
f32 g_unk009a77a0 = 0.5f;
// GLOBAL: LEGOBATMAN 0x009a7828
f32 g_unk009a7828 = 1.0f;
// GLOBAL: LEGOBATMAN 0x009a782c
f32 g_unk009a782c = 1.0f;
// GLOBAL: LEGOBATMAN 0x02a10c60
f32 g_unk02a10c60 = 0.0f;
// GLOBAL: LEGOBATMAN 0x02a10c64
unsigned char g_dynamicLightsInit = 0;
// GLOBAL: LEGOBATMAN 0x02a10c68
NUVEC g_unk02a10c68[256] = {0};
// GLOBAL: LEGOBATMAN 0x02a11868
NUMTX g_unk02a11868 = {0};
// GLOBAL: LEGOBATMAN 0x02a118a8
NUMTX g_unk02a118a8 = {0};
// GLOBAL: LEGOBATMAN 0x02a11910
f32 g_unk02a11910[16] = {0};

struct nueffecttex_s;
struct nushaderprogram_s;
struct UnkGraphicsRenderTexture;
struct UnkRenderTexFilter;
struct UnkRenderTexWrap;
struct PCEffectTexView;
u32 *PCGraphicsEffectTextureSampler(UnkGraphicsRenderTexture *texture);
void PCGraphicsSetSamplerTuple(u32 stage, const u32 *tuple);
void PCGraphicsBindEffectTexture(PCEffectTexView *texture, u32 stage);
void PCGraphicsEffectTextureSetFilterFields(nueffecttex_s *tex, i32 first,
                                            i32 second, i32 third);
void PCGraphicsEffectTextureSetLowNibbles(nueffecttex_s *tex, u32 low,
                                          u32 high);
void PCGraphicsEffectTextureSetWrapFields(nueffecttex_s *tex, i32 first,
                                          i32 second);
void FUN_006f49e0(i32 mode);
void FUN_006e84b0();
void FUN_006e84a0();
void AnimationDiagnosticNoOp(void);
void FUN_006ea620();
struct nuvec_s;
void Unk_006e5f60(i32 unused1, u8 unused2);
i32 Unk_006e5eb0();
void Unk_006e5fc0(void *p);
f32 NuPowCached(f32 x, f32 y);
extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data,
                                                 u32 count);
struct Unk6f3d80Tex;
// GLOBAL: LEGOBATMAN 0x029dcc0c
extern PCEffectTexView *g_unk029dcc0c;
struct Unk6f3d80Tex;
// GLOBAL: LEGOBATMAN 0x00b09808
extern i32 PCDeviceSamplerInvalidation[][2];
// GLOBAL: LEGOBATMAN 0x029dcc24
extern i32 g_unk029dcc24;
// GLOBAL: LEGOBATMAN 0x029f3e2c
extern nushaderprogram_s *g_unk029f3e2c;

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

struct NuFramebuffer;
struct NuProxyAttachment;

// 12-byte port entry; only the reference count is evidenced.

// Entries first.

// Mac NuDataPort<T>: {index, manager}; the Mac assert in unregister is
// compiled out here.
template <class T> class NuDataPort {
public:
  NuDataPort() : index(-1), manager(0) {}
  ~NuDataPort() {
    if (index >= 0)
      unregister();
  }
  NuDataPortEntry *unregister() {
    NuDataPortEntry *e = &manager->ports[index];
    e->refs += -1;
    return e;
  }
  void registerData(char const *name, T data, NuDataPortManager &mgr) {
    if (index >= 0)
      unregister();
    manager = &mgr;
    index = mgr.registerPort(name, data);
  }

  i32 index;                  // 0x00
  NuDataPortManager *manager; // 0x04
};

struct NuMotionFilterGen : NuPostFilterGen {
  NuMotionFilterGen();
  // The part of the constructor the post filter set-up inlines.
  __forceinline NuMotionFilterGen(int) {
    scale = 0.0f;
    maximum = 0.0f;
  }
  // The destructor is implicit: a written one stores the class's own vtable
  // pointer, which the original does not.
  virtual void initResources();
  virtual void destroyResources();
  virtual void render();

  NuDataPort<NuFramebuffer *> out_framebuffer;     // 0x08
  NuDataPort<NuProxyAttachment *> color_buffer;    // 0x10
  NuDataPort<NuProxyAttachment *> velocity_buffer; // 0x18
  NuDataPort<NuProxyAttachment *> depth_buffer;    // 0x20
  Unk006fe540Shaders *programs[1];                 // 0x28
  u8 pad2c[0xb0 - 0x2c];
  f32 scale;   // 0xb0
  f32 maximum; // 0xb4
  f32 falloff; // 0xb8
};

struct NuProxyAttachment {
  UnkGraphicsRenderTexture *texture; // 0x00
  i32 kind;                          // 0x04
  bool enabled;                      // 0x08
  bool resolved;                     // 0x09
};

// FUNCTION: LEGOBATMAN 0x00728920
NuMainFilterGen::NuMainFilterGen() {
  dof_strength = 1.0f;
  dof_near = 1.0f;
  dof_far = 1.0f;
  dof_bias = 0;
  dof_blur = 3.0f;
  dof_mode = 3;
  bloom = 0;
  blur_radius = 5.0f;
  downsample_lod = 0;
  blur_gain = 2.1f;
  motion_scale = 0.0f;
  motion_maximum = 0.0f;
  motion_falloff = 1.0f;
}

// SYNTHETIC: LEGOBATMAN 0x00728990 NuMainFilterGen::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x007289b0
void NuMainFilterGen::initResources() {
  u54 = 0;
  motion_blur_enabled = false;
  active_filter_count = 0;
}

// FUNCTION: LEGOBATMAN 0x007289c0
void NuMainFilterGen::destroyResources() {}

// Inlined in the original: the normalise leaves w at 1.
static inline void NuVec4Normalise(NUVEC4 *out, NUVEC4 *v) {
  NuVecNorm((nuvec_s *)out, (nuvec_s *)v);
  out->w = 1.0f;
}

// from saga-pc nu2api/nu3d_includes.cpp (NuMainFilterGen::render)
// FUNCTION: LEGOBATMAN 0x007289d0
void NuMainFilterGen::render() {
  i32 mode = g_unk029dcc24;
  UnkGraphicsRenderTexture *color =
      (UnkGraphicsRenderTexture *)((PCEffectTexView *)
                                       g_d3dCoreGrab.textures[0]);
  UnkGraphicsRenderTexture *normal =
      (UnkGraphicsRenderTexture *)((Unk6f3d80Tex *)g_d3dCoreGrab.textures[1]);
  UnkGraphicsRenderTexture *depth =
      (UnkGraphicsRenderTexture *)((Unk6f3d80Tex *)g_d3dCoreGrab.surfaces[2]) !=
              0
          ? (UnkGraphicsRenderTexture *)((Unk6f3d80Tex *)
                                             g_d3dCoreGrab.surfaces[2])
          : (UnkGraphicsRenderTexture *)((UnkRenderTexFilter *)
                                             g_d3dCoreGrab.textures[3]);
  if (bloom_enabled || dof_enabled) {
    preprocessBlurTextures((nueffecttex_s *)color,
                           (UnkRenderTexFilter *)normal);
  }
  if (dof_enabled || motion_blur_enabled) {
    preprocessDofMotionBlur(depth);
  }
  Unk006fe540Shaders *program = 0;
  i32 selection = (bloom_enabled && bloom->directional ? 1 : 0) |
                  (bloom_enabled && !bloom->directional ? 2 : 0) |
                  (dof_enabled ? 4 : 0);
  switch (selection) {
  case 1:
    program = programs[7];
    break;
  case 2:
    program = programs[5];
    break;
  case 4:
    program = programs[4];
    break;
  case 5:
    program = programs[8];
    break;
  case 6:
    program = programs[6];
    break;
  case 9:
    program = programs[12];
    break;
  case 10:
    program = programs[10];
    break;
  case 12:
    program = programs[9];
    break;
  case 13:
    program = programs[13];
    break;
  case 14:
    program = programs[11];
    break;
  default:
    AnimationDiagnosticNoOp();
    break;
  }
  Nu3dSetShaders(program);
  if (dof_enabled) {
    f32 params[4] = {dof_blur, g_unk009a779c, 0.0f, 0.0f};
    f32 jitter[4] = {(f32)(rand() / 32767.0), (f32)(rand() / 32767.0), 0.0f,
                     0.0f};
    PCDeviceSetVertexShaderConstantsF(0x80, params, 1);
    PCDeviceSetVertexShaderConstantsF(0x81, jitter, 1);
    PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)blur_texture, 2, 2,
                                           2);
    PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)blur_texture, 2, 2);
    PCGraphicsEffectTextureSetLowNibbles((nueffecttex_s *)blur_texture, 0, 13);
    BindEffectTexture((UnkGraphicsRenderTexture *)blur_texture, 1);
  }
  if (bloom_enabled) {
    f32 blend = bloom->blend / 10.0;
    f32 params[4] = {bloom->intensity * blur_gain, blend, 0.0f, 0.0f};
    PCDeviceSetVertexShaderConstantsF(0x82, params, 1);
    f32 scale_range = (bloom->far_scale - bloom->near_scale) * bloom->intensity;
    f32 angle_start = bloom->near_angle / 180.0;
    f32 angle_range = 180.0 / (bloom->far_angle - bloom->near_angle);
    f32 angle[4] = {bloom->near_scale * bloom->intensity, scale_range,
                    angle_start, angle_range};
    PCDeviceSetVertexShaderConstantsF(0x88, angle, 1);
    if (bloom->directional) {
      f32 direction_scale_range =
          (bloom->direction_far_scale - bloom->direction_near_scale) *
          bloom->intensity;
      f32 direction_angle_start =
          bloom->direction_near_angle * 3.1415927410125732 / 180.0;
      f32 direction_angle_range =
          180.0 / ((bloom->direction_far_angle - bloom->direction_near_angle) *
                   3.1415927410125732);
      f32 directional[4] = {bloom->direction_near_scale * bloom->intensity,
                            direction_scale_range, direction_angle_start,
                            direction_angle_range};
      PCDeviceSetVertexShaderConstantsF(0x89, directional, 1);
      const f32 *source = bloom->direction;
      f32 direction_y = source[1];
      f32 direction_z = source[2];
      __declspec(align(16)) NUVEC4 direction = {source[0], direction_y,
                                                direction_z, 1.0f};
      NuVec4Normalise(&direction, &direction);
      direction.w = bloom->direction_bias;
      PCDeviceSetVertexShaderConstantsF(0x8a, &direction.x, 1);
    }
    PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)downsample_texture,
                                           2, 2, 0);
    PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)downsample_texture, 2,
                                         2);
    BindEffectTexture((UnkGraphicsRenderTexture *)downsample_texture, 3);
  }
  PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)color, 2, 2, 0);
  PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)color, 2, 2);
  BindEffectTexture(color, 0);
  PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)texture64, 2, 2, 2);
  PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)texture64, 2, 2);
  PCGraphicsEffectTextureSetLowNibbles((nueffecttex_s *)texture64, 0,
                                       texture64_levels);
  BindEffectTexture((UnkGraphicsRenderTexture *)texture64, 4);
  if (normal != 0) {
    PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)normal, 2, 2, 0);
    PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)normal, 2, 2);
    BindEffectTexture((UnkGraphicsRenderTexture *)g_unk029dcc0c, 5);
  }
  if (depth != 0) {
    PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)depth, 1, 1, 0);
    BindEffectTexture(depth, 2);
  }
  if (mode != 3) {
    FUN_006ea620();
  }
  FUN_006f49e0(mode);
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  FUN_006e84b0();
  PCGraphicsBindEffectTexture(0, 0);
  PCGraphicsBindEffectTexture(0, 1);
  PCGraphicsBindEffectTexture(0, 2);
  PCGraphicsBindEffectTexture(0, 3);
  PCGraphicsBindEffectTexture(0, 4);
  PCGraphicsBindEffectTexture(0, 5);
}

// FUNCTION: LEGOBATMAN 0x00728fe0
void NuMotionFilterGen::destroyResources() {
  out_framebuffer.unregister();
  color_buffer.unregister();
  velocity_buffer.unregister();
  depth_buffer.unregister();
}

// from saga-pc nu2api/nu3d_includes.cpp (NuMotionFilterGen::render)
// FUNCTION: LEGOBATMAN 0x00729030
void NuMotionFilterGen::render() {
  NuFramebuffer *output =
      (NuFramebuffer *)out_framebuffer.manager->ports[out_framebuffer.index]
          .u00;
  NuProxyAttachment *color =
      (NuProxyAttachment *)color_buffer.manager->ports[color_buffer.index].u00;
  NuProxyAttachment *velocity =
      (NuProxyAttachment *)velocity_buffer.manager->ports[velocity_buffer.index]
          .u00;
  if (!color->resolved) {
    Unk_006e5f60(color->kind, color->enabled);
    color->resolved = true;
  }
  if (!velocity->resolved) {
    Unk_006e5f60(velocity->kind, velocity->enabled);
    velocity->resolved = true;
  }
  UnkGraphicsRenderTexture *color_texture = color->texture;
  UnkGraphicsRenderTexture *velocity_texture = velocity->texture;
  UnkGraphicsRenderTexture *destination =
      ((UnkGraphicsRenderTexture * (*)(NuFramebuffer *, i32, i32, i32))
           Unk_006e5eb0)(output, 0, 0, 0);
  Nu3dSetShaders(programs[0]);
  f32 ratio = maximum / scale;
  f32 params[4];
  __declspec(align(16)) f32 weights[7][4];
  for (i32 i = 0; i < 7; ++i) {
    f32 *weight = weights[i];
    weight[0] = (NuPowCached((f32)((i + 1.0) / 7.0), falloff) - 0.5) * ratio;
    weight[1] = weight[0];
    weight[3] = weight[2] = 0.0f;
  }
  params[0] = ratio;
  params[1] = g_unk009a77a0;
  params[3] = params[2] = 0.0f;
  PCDeviceSetPixelShaderConstantsF(0x8a, params, 1);
  PCDeviceSetPixelShaderConstantsF(0x8b, &weights[0][0], 7);
  PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)color_texture, 2, 2,
                                         2);
  PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)color_texture, 2, 2);
  BindEffectTexture(color_texture, 0);
  PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)velocity_texture, 2,
                                         2, 0);
  PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)velocity_texture, 2, 2);
  BindEffectTexture(velocity_texture, 2);
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  ((void (*)(NuFramebuffer *))Unk_006e5fc0)(output);
  FUN_006e84a0();
  color->texture = destination;
  color->kind = 4;
  color->enabled = true;
  color->resolved = false;
  color_buffer.manager->ports[color_buffer.index].u00 = (u32)color;
}

// The platform filters derived from the *Gen classes, constructed here with
// their Gen constructors inlined.

struct nueffecttex_s;

struct NuMotionAccumFilter : NuMotionAccumFilterGen {
  NuMotionAccumFilter();
  ~NuMotionAccumFilter();
  virtual void initResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void render();
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007292b0
bool PCFrustumClipSet::TestCenterExtent(const NUVEC *center,
                                        const NUVEC *extent, i32 group_index) {
  __declspec(align(16)) NUVEC maximum;
  __declspec(align(16)) NUVEC minimum;
  minimum.x = center->x - extent->x;
  minimum.y = center->y - extent->y;
  minimum.z = center->z - extent->z;
  maximum.x = center->x + extent->x;
  maximum.y = center->y + extent->y;
  maximum.z = center->z + extent->z;
  return TestBox(&minimum, &maximum, group_index);
}

// FUNCTION: LEGOBATMAN 0x00729310
bool PCFrustumClipSet::Unk_00729310(const NUVEC *center, const NUVEC *extent) {
  return TestCenterExtent(center, extent, *(i32 *)((u8 *)this + 0x12e8));
}

// FUNCTION: LEGOBATMAN 0x00729330
inline NuMotionAccumFilter::NuMotionAccumFilter() {}

// FUNCTION: LEGOBATMAN 0x00729360
inline NuMotionAccumFilter::~NuMotionAccumFilter() {}

// FUNCTION: LEGOBATMAN 0x00729370
inline NuSpeedBlurFilter::NuSpeedBlurFilter() {}

// FUNCTION: LEGOBATMAN 0x00729380
inline NuSpeedBlurFilter::~NuSpeedBlurFilter() {}

struct PC_EFFECT_SURFACE {
  char pad[0x1c];
  PC_EFFECT_SURFACE();
  ~PC_EFFECT_SURFACE();
};

struct NuEdgeAAFilter : NuEdgeAAFilterGen {
  NuEdgeAAFilter();
  virtual void initResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();

  PC_EFFECT_SURFACE attachment; // 0x0c
};

// The base's constructor is implicit: its copy is emitted here, and its members
// are in unk_00702160.cpp.
// SYNTHETIC: LEGOBATMAN 0x00702160 NuEdgeAAFilterGen::NuEdgeAAFilterGen
// SYNTHETIC: LEGOBATMAN 0x00702170 NuEdgeAAFilterGen::`scalar deleting destructor'

// SYNTHETIC: LEGOBATMAN 0x007293f0 NuEdgeAAFilter::~NuEdgeAAFilter

// FUNCTION: LEGOBATMAN 0x00729390
NuEdgeAAFilter::NuEdgeAAFilter() {}

// FUNCTION: LEGOBATMAN 0x00729440
inline NuDeferredFilter::NuDeferredFilter() {}

// FUNCTION: LEGOBATMAN 0x00729460
inline NuDeferredFilter::~NuDeferredFilter() {}

// SYNTHETIC: LEGOBATMAN 0x00729470 NuMotionAccumFilter::`scalar deleting destructor'
// SYNTHETIC: LEGOBATMAN 0x00729490 NuSpeedBlurFilter::`scalar deleting destructor'
// SYNTHETIC: LEGOBATMAN 0x007294b0 NuEdgeAAFilter::`scalar deleting destructor'

// SYNTHETIC: LEGOBATMAN 0x007294d0 NuDeferredFilter::`scalar deleting destructor'

// SYNTHETIC: LEGOBATMAN 0x007294f0 Unk897c70Filter::`scalar deleting destructor'

// GLOBAL: LEGOBATMAN 0x029f3e04
extern NuPostFilterGen *g_filterParams;
extern NuPostFilterGen *g_unk029f3e08;
extern NuPostFilterGen *g_unk029f3e0c;
// GLOBAL: LEGOBATMAN 0x029f3e10
extern NuPostFilterGen *g_v6ff600B;
extern NuPostFilterGen *g_unk029f3e14;
extern NuPostFilterGen *g_unk029f3e18;
extern NuPostFilterGen *g_unk029f3e1c;
extern NuPostFilterGen *g_unk029f3e20;
extern NuPostFilterGen *g_unk029f3e24;
// GLOBAL: LEGOBATMAN 0x029f4648
extern VirtualStackAllocator g_unk029f4648;
void FUN_006e8480();

static __forceinline void ShutdownPostFilter(NuPostFilterGen *filter);

#define DESTROY_POST_FILTER(filter)                                            \
  if (filter != 0) {                                                           \
    ShutdownPostFilter(filter);                                                \
    filter = 0;                                                                \
  }

static __forceinline void ShutdownPostFilter(NuPostFilterGen *filter) {
  filter->destroyTextureResources();
  filter->destroyResources();
}

extern i32 motionBlurAccumActiveThisFrame;
// FUNCTION: LEGOBATMAN 0x00729510
void FUN_00729510() {
  DESTROY_POST_FILTER(g_filterParams);
  DESTROY_POST_FILTER(g_unk029f3e0c);
  DESTROY_POST_FILTER((NuPostFilterGen *)g_v6ff600B);
  DESTROY_POST_FILTER(g_unk029f3e14);
  DESTROY_POST_FILTER(g_unk029f3e18);
  DESTROY_POST_FILTER(g_unk029f3e1c);
  DESTROY_POST_FILTER(g_unk029f3e20);
  DESTROY_POST_FILTER(g_unk029f3e08);
  DESTROY_POST_FILTER(g_unk029f3e24);
  FUN_006e8480();
  g_unk029f4648.cursor = g_unk029f4648.base;
}

// FUNCTION: LEGOBATMAN 0x00729660
i32 NuMotionAccum_Process() {
  if ((NuMotionAccumFilterGen *)g_v6ff600B != 0 &&
      motionBlurAccumActiveThisFrame != 0) {
    return (i32)((NuMotionAccumFilterGen *)g_v6ff600B)->FUN_00701810();
  }
  return 0;
}

extern i32 motionBlurAccumActiveThisFrame;
// FUNCTION: LEGOBATMAN 0x00729680
f32 NuPostEffectTiming(i32 *last_frame) {
  if ((NuMotionAccumFilterGen *)g_v6ff600B != 0 &&
      motionBlurAccumActiveThisFrame != 0) {
    motionBlurAccumActiveThisFrame = 0;
    return ((NuMotionAccumFilterGen *)g_v6ff600B)->FUN_007017a0(last_frame);
  }
  *last_frame = 1;
  return 0.0f;
}

struct GraphicsRenderTexture {
  char pad0[0x38];
};
struct PcEffectTextureInfo;
struct Unk006f4a80Tex;
void FUN_006f4a80(Unk006f4a80Tex *color, Unk006f4a80Tex *depth, u32 level);
void NuTexSetViewport(int x, int y, int w, int h);

// GLOBAL: LEGOBATMAN 0x029f3e44
extern Unk006fe540Shaders *g_unk029f3e44;

// from saga-pc nu2api/nu3d_includes.cpp (PostBlurGaussianChain)
// FUNCTION: LEGOBATMAN 0x007296c0
extern "C" void PostBlurGaussianChain(GraphicsRenderTexture *source,
                                      i32 source_lod,
                                      GraphicsRenderTexture *textures,
                                      i32 first_lod, i32 iterations, i32 levels,
                                      bool mip_chain) {
  Nu3dSetShaders(g_unk029f3e44);
  for (i32 lod = 0; lod < levels; ++lod) {
    GraphicsRenderTexture *input;
    i32 input_lod;
    if (lod == 0) {
      input = source;
      input_lod = source_lod;
    } else {
      input = mip_chain ? textures : &textures[first_lod + lod - 1];
      input_lod = mip_chain ? first_lod + lod - 1 : 0;
    }
    GraphicsRenderTexture *output =
        mip_chain ? textures : &textures[first_lod + lod];
    i32 output_lod = mip_chain ? first_lod + lod : 0;
    for (i32 pass = 0; pass < iterations; ++pass) {
      i32 width;
      i32 height;
      i32 output_width;
      i32 output_height;
      __declspec(align(16)) NUVEC4 taps[13];
      PCGraphicsEffectTextureDimensions(input, (void *)input_lod, &width,
                                        &height);
      PCGraphicsEffectTextureDimensions(output, (void *)output_lod,
                                        &output_width, &output_height);
      PostGaussianKernel(width, height, taps, 1.0f);
      f32 bias[4] = {1.0f, 1.0f, g_unk02a10c60 / (f32)width,
                     g_unk02a10c60 / (f32)height};
      FUN_006f4a80((Unk006f4a80Tex *)output, 0, output_lod);
      NuTexSetViewport(0, 0, output_width, output_height);
      PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)input, 2, 2);
      if (width <= output_width && height <= output_height) {
        PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)input, 1, 1, 1);
      } else {
        PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)input, 2, 2, 1);
      }
      PCGraphicsEffectTextureSetLowNibbles((nueffecttex_s *)input, input_lod,
                                           input_lod);
      BindEffectTexture((UnkGraphicsRenderTexture *)input, 0);
      PCDeviceSetVertexShaderConstantsF(0xa0, &taps[0].x, 13);
      PCDeviceSetVertexShaderConstantsF(0xad, bias, 1);
      FUN_006e84a0();
      Unk_006e5f60(0, 1);
      input = output;
      input_lod = output_lod;
    }
  }
  PCGraphicsBindEffectTexture(0, 0);
}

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

// FUNCTION: LEGOBATMAN 0x00729d50
void FUN_00729d50(Unk_00704140_buf *buf, NUMTX *out, f32 dt) {
  Unk_00729d50_wind *wind = (Unk_00729d50_wind *)((NUWIND *)nuapi.wind);
  f32 speed = !wind ? 0.0f : wind->speed;
  f32 time = (speed * dt);
  nuvec_s windDir;
  NUMTX *root = buf->src->p170;
  FUN_0071f3f0((Unk71f3f0View *)((NUWIND *)nuapi.wind), &windDir.x, root->m30,
               root->m32);
  for (u8 i = 0; i < buf->src->count; i++) {
    Unk_00704140_src *src = buf->src;
    NUMTX *mtx = &out[i];
    NUMTX *bind = &buf->src->p170[i];
    Unk_00704140_item *item = &buf->items[i];
    if (buf->src->p16c[i].parent == 0xff) {
      *mtx = *bind;
    } else {
      Unk_00704140_bone *bones = src->p16c;
      nuvec_s arm = {1.0f, 0.0f, 0.0f};
      nuvec_s torque = {0.0f, 0.0f, 0.0f};
      f32 damping = 0.0f;
      f32 drag = 0.0f;
      f32 stiffness = 0.0f;
      f32 weight = 0.0f;
      f32 strength = 0.0f;
      NUMTX *parent = &out[bones[i].parent];
      NuMtxMulVU0(mtx, bind, parent);
      nuvec_s offset;
      NuVecSub(&offset, (nuvec_s *)&parent->m30, (nuvec_s *)&bind->m30);
      arm.x *= NuVecMag(&offset);

      if (buf->src->p1f0->stiffness[i] > 0.0f) {
        nuvec_s gust;
        FUN_0071f6b0((Unk71f3f0View *)((NUWIND *)nuapi.wind), &gust.x, mtx->m30,
                     mtx->m32);
        strength = NuVecMag(&gust);
        NuVecInvMtxRotate(&gust, &gust, bind);
        NuVecInvMtxRotate(&gust, &gust, parent);
        NuVecCross(&torque, &arm, &gust);
      }

      nuvec_s local;
      NuVecInvMtxRotate(&local, &windDir, bind);
      NuVecInvMtxRotate(&local, &local, parent);
      nuvec_s push;
      NuVecCross(&push, &arm, &local);

      if (((NUWIND *)nuapi.wind)) {
        Unk_00729d50_wind *w = (Unk_00729d50_wind *)((NUWIND *)nuapi.wind);
        damping = w->damping;
        drag = w->drag;
        stiffness = buf->src->p1f0->stiffness[i];
        weight = w->weight * mtx->m31 / 10.0f;
      }

      nuvec_s acc;
      acc.x = (strength * 0.1f - item->angle.x + push.x * weight) * damping -
              drag * item->velocity.x + torque.x * stiffness;
      acc.y = (strength * 0.1f - item->angle.y + push.y * weight) * damping -
              drag * item->velocity.y + torque.y * stiffness;
      acc.z = (strength * 0.1f - item->angle.z + push.z * weight) * damping -
              drag * item->velocity.z + torque.z * stiffness;

      item->velocity.x += acc.x * time;
      item->velocity.y += acc.y * time;
      item->velocity.z += acc.z * time;
      item->angle.x += item->velocity.x * time;
      item->angle.y += item->velocity.y * time;
      item->angle.z += item->velocity.z * time;

      NuAngVecUnk ang;
      ang.x = Unk_00729d50_Ang(item->angle.x / 6.2831855f);
      ang.y = Unk_00729d50_Ang(item->angle.y / 6.2831855f);
      ang.z = Unk_00729d50_Ang(item->angle.z / 6.2831855f);

      NUMTX rot;
      NuMtxSetRotateXYZUnk(&rot, (struct CutAngVec3 *)&ang);
      NuMtxMulVU0(&rot, bind, &rot);
      NuMtxMulVU0(mtx, &rot, parent);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0072a160
OcclusionManager::OcclusionManager() : initialized(false), enabled(true) {
  occluder_dot_threshold = 0.3f;
  building_set = 0;
  current_set = 0;
  occluder_screen_threshold = -1.0f;
}

// FUNCTION: LEGOBATMAN 0x0072a1c0
OcclusionManager::~OcclusionManager() {}

// FUNCTION: LEGOBATMAN 0x0072a1e0
void OcclusionManager::BeginFrame() {
  if (initialized && enabled) {
    OccluderSet *previous = building_set;
    building_set = current_set;
    current_set = previous;
    building_set->Clear();
    occluded_count = 0;
    query_count = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0072a220
void OcclusionManager::FUN_0072a220() {
  if (initialized && enabled) {
    current_set->queries_prepared = false;
  }
}

// FUNCTION: LEGOBATMAN 0x0072a240
void OcclusionManager::AddOccluder(const NUVEC *a, const NUVEC *b,
                                   const NUVEC *c, const NUVEC *d) {
  if (!initialized || !enabled ||
      building_set->count >= building_set->capacity) {
    return;
  }
  if (occluder_dot_threshold > 0.0f || occluder_screen_threshold > 0.0f) {
    __declspec(align(16)) PostVuVec projected[4];
    NuVec4MtxTransform((nuvec4_s *)&projected[0], a, &g_unk009a6fd0);
    NuVec4MtxTransform((nuvec4_s *)&projected[1], b, &g_unk009a6fd0);
    NuVec4MtxTransform((nuvec4_s *)&projected[2], c, &g_unk009a6fd0);
    if (occluder_dot_threshold > 0.0f) {
      __declspec(align(16)) NUVEC normal;
      OccluderCross(&normal, projected[1] - projected[0],
                    projected[2] - projected[0]);
      NuVecNorm(&normal, &normal);
      if (Nu3dIncludesFabs(normal.z) < occluder_dot_threshold) {
        return;
      }
    }
    NuVec4MtxTransform((nuvec4_s *)&projected[3], d, &g_unk009a6fd0);
    f32 min_x = 1000000.0f;
    f32 min_y = 1000000.0f;
    f32 max_x = -1000000.0f;
    f32 max_y = -1000000.0f;
    f32 min_depth = 1000000.0f;
    for (u32 i = 0; i != 4; ++i) {
      if (projected[i].w < 0.001f) {
        return;
      }
      projected[i].x /= projected[i].w;
      projected[i].y /= projected[i].w;
      projected[i].z /= projected[i].w;
      if (min_x > projected[i].x) {
        min_x = projected[i].x;
      }
      if (projected[i].y < min_y) {
        min_y = projected[i].y;
      }
      if (max_x < projected[i].x) {
        max_x = projected[i].x;
      }
      if (max_y < projected[i].y) {
        max_y = projected[i].y;
      }
      if (projected[i].w < min_depth) {
        min_depth = projected[i].w;
      }
    }
    if (occluder_screen_threshold > 0.0f) {
      f32 area = (max_y - min_y) * (max_x - min_x);
      if (area * 0.25 < occluder_screen_threshold) {
        return;
      }
    }
  }
  building_set->AddOccluder(a, b, c, d);
}

// FUNCTION: LEGOBATMAN 0x0072a4d0
void OcclusionManager::AddOccluder(const NUVEC *center, f32 radius) {
  if (initialized && enabled) {
    __declspec(align(16)) OccCorner v[4];
    __declspec(align(16)) f32 m[16];
    NuMtxCopyInline(m, (f32 *)&vmtx);
    OccCorner r, u, f;
    r.x = m[0] * radius, r.y = m[4] * radius, r.z = m[8] * radius;
    u.x = m[1] * radius, u.y = m[5] * radius, u.z = m[9] * radius;
    f.x = m[2] * radius, f.y = m[6] * radius, f.z = m[10] * radius;
    v[0].x = center->x;
    v[0].y = center->y;
    v[0].z = center->z;
    v[0].w = 1.0f;
    v[1].x = center->x;
    v[1].y = center->y;
    v[1].z = center->z;
    v[1].w = 1.0f;
    v[2].x = center->x;
    v[2].y = center->y;
    v[2].z = center->z;
    v[2].w = 1.0f;
    v[3].x = center->x;
    v[3].y = center->y;
    v[3].z = center->z;
    v[3].w = 1.0f;
    v[0].x += u.x;
    v[0].y += u.y;
    v[0].z += u.z;
    v[0].x -= r.x;
    v[0].y -= r.y;
    v[0].z -= r.z;
    v[0].x -= f.x;
    v[0].y -= f.y;
    v[0].z -= f.z;
    v[1].x += u.x;
    v[1].y += u.y;
    v[1].z += u.z;
    v[1].x += r.x;
    v[1].y += r.y;
    v[1].z += r.z;
    v[1].x += f.x;
    v[1].y += f.y;
    v[1].z += f.z;
    v[2].x -= u.x;
    v[2].y -= u.y;
    v[2].z -= u.z;
    v[2].x += r.x;
    v[2].y += r.y;
    v[2].z += r.z;
    v[2].x += f.x;
    v[2].y += f.y;
    v[2].z += f.z;
    v[3].x -= u.x;
    v[3].y -= u.y;
    v[3].z -= u.z;
    v[3].x -= r.x;
    v[3].y -= r.y;
    v[3].z -= r.z;
    v[3].x -= f.x;
    v[3].y -= f.y;
    v[3].z -= f.z;
    AddOccluder((const NUVEC *)&v[0], (const NUVEC *)&v[1],
                (const NUVEC *)&v[2], (const NUVEC *)&v[3]);
  }
}

// FUNCTION: LEGOBATMAN 0x0072a790
void OcclusionManager::AddOccluder(const NUVEC *min, const NUVEC *max,
                                   const NUMTX *mtx) {
  OccCorner la, lb;
  if (initialized && enabled) {
    __declspec(align(16)) OccCorner c[8];
    OccCorner *p = c;
    OcclusionManager *self = this;
    la.x = min->x;
    la.y = min->y;
    la.z = min->z;
    lb.x = max->x;
    lb.y = max->y;
    lb.z = max->z;
    f32 ax = la.x, ay = la.y, az = la.z;
    f32 bx = lb.x, by = lb.y, bz = lb.z;
    c[0].x = ax;
    c[0].y = by;
    c[0].z = az;
    c[0].w = 1.0f;
    c[1].x = bx;
    c[1].y = by;
    c[1].z = bz;
    c[1].w = 1.0f;
    c[2].x = bx;
    c[2].y = ay;
    c[2].z = bz;
    c[2].w = 1.0f;
    c[3].x = ax;
    c[3].y = ay;
    c[3].z = az;
    c[3].w = 1.0f;
    c[4].x = ax;
    c[4].y = by;
    c[4].z = bz;
    c[4].w = 1.0f;
    c[5].x = bx;
    c[5].y = by;
    c[5].z = az;
    c[5].w = 1.0f;
    c[6].x = bx;
    c[6].y = ay;
    c[6].z = az;
    c[6].w = 1.0f;
    c[7].x = ax;
    c[7].y = ay;
    c[7].z = bz;
    c[7].w = 1.0f;
    i32 i = 8;
    do {
      NuVecMtxTransform((nuvec_s *)p, (nuvec_s *)p, (numtx_s *)mtx);
      ++p;
    } while (--i != 0);
    self->AddOccluder((const NUVEC *)&c[0], (const NUVEC *)&c[1],
                      (const NUVEC *)&c[2], (const NUVEC *)&c[3]);
    self->AddOccluder((const NUVEC *)&c[4], (const NUVEC *)&c[5],
                      (const NUVEC *)&c[6], (const NUVEC *)&c[7]);
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0072a920
void OcclusionManager::RenderZPass() const {
  if (initialized && enabled) {
    current_set->RenderOccluders(true);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0072a940
void OccluderSet::Init(u32 max_occluders, VARIPTR *buffer, VARIPTR buffer_end) {
  capacity = max_occluders;
  count = 0;
  valid_count = 0;
  occluders = (PC_OCCLUDER_RECORD *)((buffer->addr + 15) & ~15);
  buffer->addr = (buffer->addr + 15) & ~15;
  buffer->addr += capacity * 0xa0;
  indices = (u32 *)((buffer->addr + 3) & ~3);
  buffer->addr = (buffer->addr + 3) & ~3;
  buffer->addr += capacity * sizeof(u32);
  if (g_unk029f3e60 == NULL) {
    g_unk029f3e60 = (struct numtl_s *)FUN_00727b60(1, 1, numtl_renderplane);
    g_unk029f3e64 = (struct numtl_s *)FUN_00727b60(0, 1, numtl_renderplane);
    g_unk029f3e68 = (struct numtl_s *)FUN_00727b60(0, 1, numtl_renderplane);
    g_unk029f3e6c = (struct numtl_s *)FUN_00727b60(1, 1, numtl_renderplane);
    OccluderShaderDesc desc2d;
    memset(&desc2d, 0, sizeof(desc2d));
    desc2d.flags = 0x1000;
    desc2d.diffuse_map_id = 0;
    desc2d.vertex_format |= 0x40001;
    NuMtlSetShaderDesc((MtlColourView *)g_unk029f3e64,
                       (MtlShaderDescBlob *)&desc2d);
    ((OccluderMtlView *)g_unk029f3e64)->z_mode = 0;
    ((OccluderMtlView *)g_unk029f3e64)->alpha_mode = 13;
    ((OccluderMtlView *)g_unk029f3e64)->alpha_write = 0;
    ((OccluderMtlView *)g_unk029f3e64)->cull_mode = 2;
    OccluderMtlUpdate(g_unk029f3e64);
    OccluderShaderDesc desc3d;
    memset(&desc3d, 0, sizeof(desc3d));
    desc3d.flags = 0x1000;
    desc3d.diffuse_map_id = 0;
    desc3d.vertex_format |= 1;
    NuMtlSetShaderDesc((MtlColourView *)g_unk029f3e60,
                       (MtlShaderDescBlob *)&desc3d);
    ((OccluderMtlView *)g_unk029f3e60)->z_mode = 0;
    ((OccluderMtlView *)g_unk029f3e60)->alpha_mode = 13;
    ((OccluderMtlView *)g_unk029f3e60)->alpha_write = 0;
    ((OccluderMtlView *)g_unk029f3e60)->cull_mode = 2;
    OccluderMtlUpdate(g_unk029f3e60);
    ((OccluderMtlView *)g_unk029f3e68)->z_mode = 1;
    ((OccluderMtlView *)g_unk029f3e68)->alpha_mode = 1;
    ((OccluderMtlView *)g_unk029f3e68)->cull_mode = 2;
    OccluderMtlUpdate(g_unk029f3e68);
    ((OccluderMtlView *)g_unk029f3e6c)->z_mode = 1;
    ((OccluderMtlView *)g_unk029f3e6c)->alpha_mode = 1;
    ((OccluderMtlView *)g_unk029f3e6c)->cull_mode = 2;
    OccluderMtlUpdate(g_unk029f3e6c);
  }
}

// FUNCTION: LEGOBATMAN 0x0072abf0
void OccluderSet::PrepareForQueries(const NUMTX *query,
                                    const NUMTX *projection) {
  projection_matrix = *projection;
  query_matrix = *query;
  for (u32 index = 0; index != count; ++index) {
    PC_OCCLUDER_RECORD &record = occluders[index];
    record.min_x = 1000000.0f;
    record.min_y = 1000000.0f;
    record.min_depth = 1000000.0f;
    record.max_x = -1000000.0f;
    record.max_y = -1000000.0f;
    record.depth = -1000000.0f;
    bool valid = true;
    for (u32 vertex = 0; vertex != 4; ++vertex) {
      NuVec4MtxTransform((nuvec4_s *)&record.transformed[vertex],
                         (NUVEC *)&record.vertices[vertex], &projection_matrix);
      if (!(record.transformed[vertex].w > 0.0f)) {
        valid = false;
        break;
      }
      record.transformed[vertex].x /= record.transformed[vertex].w;
      record.transformed[vertex].y /= record.transformed[vertex].w;
      record.transformed[vertex].z /= record.transformed[vertex].w;
      record.min_x = record.transformed[vertex].x < record.min_x
                         ? record.transformed[vertex].x
                         : record.min_x;
      record.min_y = record.transformed[vertex].y < record.min_y
                         ? record.transformed[vertex].y
                         : record.min_y;
      record.max_x = record.transformed[vertex].x > record.max_x
                         ? record.transformed[vertex].x
                         : record.max_x;
      record.max_y = record.transformed[vertex].y > record.max_y
                         ? record.transformed[vertex].y
                         : record.max_y;
      record.min_depth = record.transformed[vertex].w < record.min_depth
                             ? record.transformed[vertex].w
                             : record.min_depth;
      record.depth = record.transformed[vertex].w > record.depth
                         ? record.transformed[vertex].w
                         : record.depth;
    }
    if (valid && (record.depth < 0.0f || record.min_depth < 0.0f ||
                  record.max_x < -1.0f || record.min_x > 1.0f ||
                  record.max_y < -1.0f || record.min_y > 1.0f)) {
      valid = false;
    }
    if (valid) {
      indices[index] = index;
    } else {
      indices[index] = 0xffffffffu;
    }
  }
  qsort(indices, count, sizeof(*indices), SortByDepth);
  valid_count = count;
  for (u32 i = 0; i != count; ++i) {
    if (indices[i] == 0xffffffffu) {
      valid_count = i;
      break;
    }
  }
  queries_prepared = true;
}

// FUNCTION: LEGOBATMAN 0x0072aec0
void NuOcclusionManagerBeginFrame(void) {
  if (g_OcclusionManager.initialized && g_OcclusionManager.enabled) {
    OccluderSet *old_building = g_OcclusionManager.building_set;
    OccluderSet *s = g_OcclusionManager.current_set;
    g_OcclusionManager.building_set = s;
    g_OcclusionManager.current_set = old_building;
    s->count = 0;
    s->valid_count = 0;
    s->queries_prepared = false;
    g_OcclusionManager.occluded_count = 0;
    g_OcclusionManager.query_count = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0072af00
void Unk_0072af00(void) {
  if (g_OcclusionManager.initialized && g_OcclusionManager.enabled) {
    g_OcclusionManager.current_set->queries_prepared = false;
  }
}

// FUNCTION: LEGOBATMAN 0x0072af20
void Unk_0072af20(const NUVEC *a, const NUVEC *b, const NUVEC *c,
                  const NUVEC *d) {
  g_OcclusionManager.AddOccluder(a, b, c, d);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0072af40
void NuOcclusionManagerAddOccluderSphere(const NUVEC *center, f32 radius) {
  g_OcclusionManager.AddOccluder(center, radius);
}

// FUNCTION: LEGOBATMAN 0x0072af60
void FUN_0072af60(const NUVEC *min, const NUVEC *max, const NUMTX *mtx) {
  ((OcclusionManager *)&g_OcclusionManager)->AddOccluder(min, max, mtx);
}

// FUNCTION: LEGOBATMAN 0x0072af80
void NuOcclusionManagerRenderZPass(void) {
  if (g_OcclusionManager.initialized && g_OcclusionManager.enabled) {
    g_OcclusionManager.current_set->RenderOccluders(true);
  }
}

// FUNCTION: LEGOBATMAN 0x0072afa0
void NuShadowSlotAdd(ShadowSlotView *slot, int value) {
  if (slot->flag) {
    (*(InstSurfSlots *)&nuspecial_shadow_manager).Add((InstSurfSlot *)slot);
    slot->value = value;
    currentScene.dyn_light_count = 1;
  }
}

// FUNCTION: LEGOBATMAN 0x0072afd0
Cam00705500 *NuDynamicLightAlloc(void) {
  if (!g_dynamicLightsInit) {
    memset(g_dynamicLightUsed, 0, 20);
    g_dynamicLightsInit = 1;
  }
  int i = 0;
  do {
    if (!g_dynamicLightUsed[i]) {
      g_dynamicLightUsed[i] = 1;
      ((DynLight *)g_dynamicLights)[i].Init();
      return &((DynLight *)g_dynamicLights)[i];
    }
    i++;
  } while (i != 20);
  AnimationDiagnosticNoOp();
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0072b040
void NuDynamicLight::destroy(NuDynamicLight *light) {
  for (int i = 0; i < 20; i++) {
    if (&g_dynamicLights[i] == light) {
      g_dynamicLightUsed[i] = 0;
    }
  }
}

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

extern ANI3_BUFFER *globalbuffer;

extern i32 MaxAnimJoints;

void buildBitCountTable(void);

struct Unk6eaf10;
void NuDisplayListResetStateCache(struct nurndrlibstate_s *state);

struct Unk72b080Buf {
  char pad0[8];
  Unk6eaf10 *f8;
  char padc[4];
  u8 *f10;
  u8 *f14;
  char pad18[0x44 - 0x18];
};

// One cascade of a dynamic light (unk_00734e80.cpp), saga NURNDRLIGHTRECORD.
// corners[8] and [9] start as the empty bounds.
struct Unk72b080 {
  NUMTX view;       // 0x000
  NUMTX projection; // 0x040
  NUMTX viewproj;   // 0x080
  u32 padc0[8];
  NUVEC4 corners[10]; // 0x0e0
  NUVEC4 planes[12];  // 0x180
  i32 plane_count;    // 0x240
  u32 pad244[3];
  NUVEC4 far_plane; // 0x250
  NUVEC4 center;    // 0x260
  NUVEC4 endpoint;  // 0x270
  f32 radius;       // 0x280
  Unk72b080Buf *bufs[2];
  Unk6eaf10 *srcs[2];
  char pad294[0x2cc - 0x294];
  i32 f2cc;
  void Init(u32 *mem, u32 end);
};

// FUNCTION: LEGOBATMAN 0x0072b070
void Unk_0072b070(void) {}

// FUNCTION: LEGOBATMAN 0x0072b080
void Unk72b080::Init(u32 *mem, u32 end) {
  f2cc = 0;
  u8 *hdr = (u8 *)((*mem + 0xf) & 0xfffffff0);
  *mem = ((*mem + 0xf) & 0xfffffff0) + 0x20;
  u8 *base = (u8 *)((*mem + 0xf) & 0xfffffff0);
  *mem = ((*mem + 0xf) & 0xfffffff0) + 0x88;
  for (i32 i = 0; i < 2; i++, hdr += 0x10, base += 0x44) {
    bufs[i] = (Unk72b080Buf *)base;
    hdr[0] = 0x8d;
    *(u32 *)(hdr + 4) = 0;
    hdr[1] = 1;
    memset(bufs[i], 0, 0x44);
    bufs[i]->f10 = hdr;
    bufs[i]->f14 = hdr;
    bufs[i]->f8 = srcs[i];
    Unk72b080Buf *bf = bufs[i];
    NuDisplayListResetStateCache((struct nurndrlibstate_s *)bf->f8);
    bf->f14 = bf->f10;
  }
  corners[8].x = 3.402823466e+38f;
  corners[8].y = 3.402823466e+38f;
  corners[8].z = 3.402823466e+38f;
  corners[8].w = 3.402823466e+38f;
  corners[9].x = -3.402823466e+38f;
  corners[9].y = -3.402823466e+38f;
  corners[9].z = -3.402823466e+38f;
  corners[9].w = -3.402823466e+38f;
}

struct Unk005909e0Obj {
  void Add(i32 a, u32 b, u32 c, void *src, i32 size, u8 f, u8 g);
};
struct Unk005909b0Obj {
  void Fn();
};
struct Unk00590650Obj *Unk_00590970(i32 key);

// GLOBAL: LEGOBATMAN 0x029f3e98
extern i32 g_unk029f3e98;
// GLOBAL: LEGOBATMAN 0x029f557c
extern i32 g_unk029f557c;
// GLOBAL: LEGOBATMAN 0x029f82b0
extern f32 g_unk029f82b0[16];

struct Unk0072bd40Obj {
  u8 pad0[0x10];
  i32 count; // 0x10
  u8 pad14[0x30 - 0x14];
  void *buf30[2]; // 0x30
  i32 f38;
  i32 f3c; // 0x3c
  u8 pad40[4];
  void *f44; // 0x44
  u8 pad48[0x74 - 0x48];
  u32 flags74;                // 0x74
  struct Unk0072bd40Src *p78; // 0x78
};

struct Unk0072bd40Src {
  u8 pad0[0x12c];
  void *f12c;
};

// Fits the shadow projection of one item to the light: a basis along the light
// that faces the camera, the bounds of the item's corners in it, and with
// nuapi.unkd0 set the bounds of the scene box as well.
// FUNCTION: LEGOBATMAN 0x0072b170
void FUN_0072b170(Out00737320 *out_, Src00737320 *light_, Item00737320 *set_) {
  ShadowOutView *out = (ShadowOutView *)out_;
  ShadowLightView *light = (ShadowLightView *)light_;
  ShadowSetView *set = (ShadowSetView *)set_;
  NUMTX *projection = &light->projection;
  NUMTX combined = ShadowMtxMul(set->view, set->projection);
  NUMTX combined_inverse = ShadowMtxInvH(combined);
  NUMTX original_inverse = ShadowMtxInv(set->view);
  NUMTX captured_inverse = ShadowMtxInvH(light->view);
  NUMTX look;
  NUMTX basis;
  BuildLookMtx_00707cb0((Unk707da0Mtx *)&look, (NUVEC *)&original_inverse.m20,
                        (NUVEC *)&captured_inverse.m20, (Unk707da0Mtx *)&basis);
  ShadowVec4 corners[10];
  FUN_007287d0((Vec4Copy007287d0 *)corners, set->corners, 8);
  corners[8] = corners[0] + ShadowVecScale(light->direction, 200.0);
  corners[9] = corners[0] - ShadowVecScale(light->direction, 200.0);

  NUVEC minimum;
  minimum.x = 3.402823466e38f;
  minimum.y = 3.402823466e38f;
  minimum.z = 3.402823466e38f;
  NUVEC maximum;
  maximum.x = -3.402823466e38f;
  maximum.y = -3.402823466e38f;
  maximum.z = -3.402823466e38f;
  ShadowVec4 projected[10];
  for (i32 i = 0; i < 10; i++) {
    ShadowVec4 point = ShadowVecTransformH(corners[i].xyz, basis);
    projected[i] = point;
    minimum = ShadowVecMin(point, minimum).xyz;
    maximum = ShadowVecMax(point, maximum).xyz;
  }
  if (nuapi.unkd0) {
    NUVEC &lo = set->box_min;
    NUVEC &hi = set->box_max;
    NUVEC box[8];
    box[0] = lo;
    box[1] = hi;
    box[2].x = lo.x;
    box[2].y = hi.y;
    box[2].z = hi.z;
    box[3].x = hi.x;
    box[3].y = lo.y;
    box[3].z = lo.z;
    box[4].x = lo.x;
    box[4].y = hi.y;
    box[4].z = lo.z;
    box[5].x = hi.x;
    box[5].y = lo.y;
    box[5].z = hi.z;
    box[6].x = lo.x;
    box[6].y = lo.y;
    box[6].z = hi.z;
    box[7].x = hi.x;
    box[7].y = hi.y;
    box[7].z = lo.z;
    NUVEC box_minimum;
    box_minimum.x = 3.402823466e38f;
    box_minimum.y = 3.402823466e38f;
    box_minimum.z = 3.402823466e38f;
    NUVEC box_maximum;
    box_maximum.x = -3.402823466e38f;
    box_maximum.y = -3.402823466e38f;
    box_maximum.z = -3.402823466e38f;
    for (i32 k = 0; k < 8; k++) {
      box[k] = ShadowVecTransformH(box[k], basis);
      box_minimum = ShadowVecMin(box_minimum, box[k]).xyz;
      box_maximum = ShadowVecMax(box_maximum, box[k]).xyz;
    }
    minimum = ShadowVecMax(box_minimum, minimum).xyz;
    maximum = ShadowVecMin(box_maximum, maximum).xyz;
    minimum.z = box_minimum.z;
    maximum.z = box_maximum.z;
  }

  f32 fovy;
  f32 aspect;
  f32 near_plane;
  f32 far_plane;
  NuMtxGetPerspectiveD3D(projection, &fovy, &aspect, &near_plane, &far_plane);
  far_plane = maximum.z - minimum.z;
  f32 dot =
      NuVecDot((NUVEC *)&captured_inverse.m20, (NUVEC *)&original_inverse.m20);
  u32 bits = *(u32 *)&dot & 0x7fffffff;
  f32 absolute = *(f32 *)&bits;
  f32 range = NuFsqrt(near_plane * far_plane) + near_plane;
  f32 distance = set->near_scale * range / (f32)(1.0f - absolute);
  NUVEC camera_position;
  camera_position.x = captured_inverse.m30;
  camera_position.y = captured_inverse.m31;
  camera_position.z = captured_inverse.m32;
  NUVEC position = ShadowVecTransformH(camera_position, basis);
  NUVEC shift;
  shift.x = position.x;
  f32 centre_y = (maximum.y + minimum.y) * 0.5;
  shift.y = centre_y;
  f32 centre_z = minimum.z - distance;
  shift.z = centre_z;
  NUVEC offset = ShadowVecNeg(shift);
  f32 xmin;
  f32 xmax;
  f32 ymin;
  f32 ymax;
  PostShadowProjectBounds((PostVuVec *)projected, 10, &offset, distance, &xmin,
                          &xmax, &ymin, &ymax);
  NUMTX translation;
  NuMtxSetTranslation(&translation, &offset);
  f32 far_distance = maximum.z - minimum.z + distance;
  NUMTX frustum;
  NuMtxSetFrustumBlend(&frustum, xmin, xmax, ymin, ymax, distance,
                       far_distance);
  if (nuapi.unkd0) {
    NUVEC centre;
    centre.x = (maximum.x + minimum.x) * 0.5;
    centre.y = centre_y;
    centre.z = centre_z;
    NUVEC centre_offset = ShadowVecNeg(centre);
    NuMtxSetTranslation(&translation, &centre_offset);
    f32 width = maximum.x - minimum.x;
    f32 height = maximum.y - minimum.y;
    NuMtxSetFrustumBlend(&frustum, -width * g_unk009a7828 * 0.5,
                         width * g_unk009a7828 * 0.5,
                         -height * g_unk009a782c * 0.5,
                         height * g_unk009a782c * 0.5, distance, far_distance);
  }
  out->matrix = ShadowMtxMul(
      ShadowMtxMul(ShadowMtxMul(basis, translation), frustum), g_unk00898390);
}

// FUNCTION: LEGOBATMAN 0x0072bd40
void FUN_0072bd40(Unk0072bd40Obj *obj) {
  __declspec(align(16)) f32 m[16];
  i32 n;
  i32 sz;
  Unk005909e0Obj *o;

  if (g_unk029f3e98 != 0) {
    g_unk029f82b0[0] = 5.0f;
    g_unk029f82b0[1] = 5.0f;
    g_unk029f82b0[2] = -10.0f;
    g_unk029f82b0[3] = 1.0f;
    g_unk029f82b0[4] = -5.0f;
    g_unk029f82b0[6] = -5.0f;
    g_unk029f82b0[8] = -5.0f;
    g_unk029f82b0[9] = -5.0f;
    g_unk029f82b0[10] = -5.0f;
    g_unk029f82b0[13] = -5.0f;
    g_unk029f82b0[5] = 5.0f;
    g_unk029f82b0[12] = 5.0f;
    g_unk029f82b0[7] = 1.0f;
    g_unk029f82b0[11] = 1.0f;
    g_unk029f82b0[15] = 1.0f;
    g_unk029f82b0[14] = -10.0f;
    n = (obj->count + 7) / 8;
    sz = (((obj->count + 7) / 8) * 2 + 0xf) & ~0xf;
    {
      f32 *s = (f32 *)&g_unk009a6fd0;
      m[0] = s[0];
      m[1] = s[1];
      m[2] = s[2];
      m[3] = s[3];
      m[4] = s[4];
      m[5] = s[5];
      m[6] = s[6];
      m[7] = s[7];
      m[8] = s[8];
      m[9] = s[9];
      m[10] = s[10];
      m[11] = s[11];
      m[12] = s[12];
      m[13] = s[13];
      m[14] = s[14];
      m[15] = s[15];
    }
    o = (Unk005909e0Obj *)Unk_00590970(g_unk029f557c);
    o->Add((i32)obj->buf30[(obj->flags74 >> 15) & 1], sz, 0, &obj->f3c, 4, 1,
           1);
    o->Add((i32)((Unk0072bd40Src *)obj->p78)->f12c, n, 0, &obj->count, 4, 1, 0);
    o->Add((i32)obj->f44, obj->f3c << 5, 0x100, &m, 0x40, 1, 0);
    o->Add((i32)g_unk029f82b0, 0x40, 0, (void *)&g_unk00897c08, 4, 1, 0);
    ((Unk005909b0Obj *)o)->Fn();
  }
}

InstSurfEntry44 *FUN_0070a1e0(void *key);
extern "C" void NuMemFreeFn(void *addr, const char *file, int line);
void NuMtxSetIdentity(numtx_s *m);
extern "C" f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
extern "C" void NuVecCross(nuvec_s *out, const nuvec_s *left,
                           const nuvec_s *right);
void ANI_Ani3ExtractAllNodeCurves(ANI3_PLAYHEADER *anim, f32 frame, f32 *values,
                                  i32 node, char *curve_mask);
extern i32 g_unk009a2478;

struct IsgKey;
i32 NuInstSurfGeom_Add(IsgKey *format);
i32 Unk_0070a0a0(void *key);
i32 FUN_0070a220(IsgKey *format, void *palette, void *morph);
InstSurfEntry44 *FUN_0070a3e0(void *key);

// FUNCTION: LEGOBATMAN 0x0072bf30
i32 Unk_0072bf30(IsgKey *format) { return NuInstSurfGeom_Add(format); }

// FUNCTION: LEGOBATMAN 0x0072bf40
i32 Unk_0072bf40(void *key) { return Unk_0070a0a0(key); }

// FUNCTION: LEGOBATMAN 0x0072bf50
i32 Unk_0072bf50(IsgKey *format, void *palette, void *morph) {
  return FUN_0070a220(format, palette, morph);
}

// FUNCTION: LEGOBATMAN 0x0072bf60
InstSurfEntry44 *Unk_0072bf60(void *key) { return FUN_0070a3e0(key); }

// from saga-pc nu2api/nu3d_includes.cpp (NuInstSurfGeom::EvalAnim)
// FUNCTION: LEGOBATMAN 0x0072bf70
i32 FUN_0072bf70(void *format, ANI3_PLAYHEADER *animation, f32 frame) {
  if (format == NULL) {
    return 0;
  }
  i32 matrix_count = 1;
  if (animation != NULL) {
    matrix_count = (i16)animation->node_count + 1;
  }
  InstSurfEntry44 *geometry = FUN_0070a1e0(format);
  if (geometry == NULL) {
    return 0;
  }
  if (matrix_count > geometry->x8) {
    if (geometry->x14 != NULL) {
      NuMemFreeFn(geometry->x14,
                  SOURCE_DIR "\\nu2api\\nu3d\\nuinstsurfgeom_gen.cpp", 0x159);
    }
    geometry->x8 = matrix_count;
    geometry->x14 = NuMemAllocFn(
        matrix_count * 3 * sizeof(NUMTX),
        SOURCE_DIR "\\nu2api\\nu3d\\nuinstsurfgeom_gen.cpp", 0x15c);
    if (geometry->x14 == NULL) {
      geometry->x8 = 0;
      return 0;
    }
  }
  NuMtxSetIdentity(&((NUMTX *)geometry->x14)[0]);
  NuMtxSetIdentity(&((NUMTX *)geometry->x14)[1]);
  NuMtxSetIdentity(&((NUMTX *)geometry->x14)[2]);
  if (g_unk009a2478 != 0 && geometry->x24 < (i32)nuapi.frame_count &&
      animation != NULL) {
    for (i32 node = 0; node < (i16)animation->node_count; ++node) {
      f32 curves[9];
      ANI_Ani3ExtractAllNodeCurves(animation, frame, curves, node, NULL);
      for (i32 axis = 0; axis < 3; ++axis) {
        NUVEC basis[3];
        basis[2].x = curves[axis * 3];
        basis[2].y = curves[axis * 3 + 1];
        basis[2].z = curves[axis * 3 + 2];
        basis[0].x = 1.0f;
        basis[0].y = basis[0].z = 0.0f;
        NuVecNorm(&basis[2], &basis[2]);
        NuVecCross(&basis[1], &basis[2], &basis[0]);
        NuVecNorm(&basis[1], &basis[1]);
        NuVecCross(&basis[0], &basis[1], &basis[2]);
        NuMtxSetIdentity(&((NUMTX *)geometry->x14)[(node + 1) * 3 + axis]);
        ((NUMTX *)geometry->x14)[(node + 1) * 3 + axis].m00 = basis[0].x;
        ((NUMTX *)geometry->x14)[(node + 1) * 3 + axis].m01 = basis[0].y;
        ((NUMTX *)geometry->x14)[(node + 1) * 3 + axis].m02 = basis[0].z;
        ((NUMTX *)geometry->x14)[(node + 1) * 3 + axis].m10 = basis[1].x;
        ((NUMTX *)geometry->x14)[(node + 1) * 3 + axis].m11 = basis[1].y;
        ((NUMTX *)geometry->x14)[(node + 1) * 3 + axis].m12 = basis[1].z;
        ((NUMTX *)geometry->x14)[(node + 1) * 3 + axis].m20 = basis[2].x;
        ((NUMTX *)geometry->x14)[(node + 1) * 3 + axis].m21 = basis[2].y;
        ((NUMTX *)geometry->x14)[(node + 1) * 3 + axis].m22 = basis[2].z;
      }
    }
  }
  return 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0072c1c0
void NuAnimInit(i32 max_joints, VARIPTR *buffer, VARIPTR end) {
  ANI3_BUFFER *header;
  buildBitCountTable();
  MaxAnimJoints = max_joints;

  header = (ANI3_BUFFER *)((buffer->addr + 15u) & ~15u);
  buffer->addr = ((buffer->addr + 15u) & ~15u) + sizeof(ANI3_BUFFER);
  header->joints = (ANI3_JOINT *)((buffer->addr + 15u) & ~15u);
  buffer->addr =
      ((buffer->addr + 15u) & ~15u) + (u32)max_joints * sizeof(ANI3_JOINT);
  header->joint_flags = buffer->u8_ptr;
  buffer->addr += (u32)max_joints;
  header->max_joints = (i16)max_joints;
  header->joint_count = 0;
  globalbuffer = header;
}

// GLOBAL: LEGOBATMAN 0x029ee878
extern i32 g_unk029ee878;

// GLOBAL: LEGOBATMAN 0x029f4644
extern struct nulst_s *g_unk029f4644;

struct nulst_s *NuLstCreateBuff(int count, int size, VARIPTR *buffer,
                                VARIPTR end, int alignment);

// GLOBAL: LEGOBATMAN 0x029f3ee0
extern i32 NuAnimDataBitCountInitialized;
void FUN_0070b740(u32 *a, u32 param, u32 unused);

struct AnimFixHdr0072c390 {
  u32 magic;
  i16 curve_count;
  i16 node_count;
  char pad8[4];
  u32 curves;      // 0x0c
  u32 curve_types; // 0x10
  u32 node_flags;  // 0x14
};
struct AnimFixKeys0072c390 {
  u32 key_mask;
  u32 key_offsets;
  u32 key_data;
};
static inline void AnimFixReloc0072c390(u32 &value, u32 delta) {
  value = value != 0 ? value + delta : 0;
}

struct Fix0072c220C {
  int w0;
  u32 w4;
  u32 *w8;
  char c;
};
struct Fix0072c220B {
  int cnt;
  char pad4[4];
  u32 *arr;
};
struct Fix0072c220A {
  char pad0[4];
  u32 w4;
  i32 cnt;
  u32 *tab;
};

// FUNCTION: LEGOBATMAN 0x0072c220
Fix0072c220A *FUN_0072c220(Fix0072c220A *a, u32 base) {
  if (NuAnimDataBitCountInitialized == 0) {
    buildBitCountTable();
  }
  if (a != NULL) {
    a = (Fix0072c220A *)((u32)a + base);
  } else {
    a = 0;
  }
  a->w4 = a->w4 ? a->w4 + base : 0;
  a->tab = a->tab ? (u32 *)((u32)a->tab + base) : 0;
  if (a->tab != NULL) {
    for (i32 i = 0; i < a->cnt; i++) {
      u32 *t = &a->tab[i];
      *t = a->tab[i] ? *t + base : 0;
      if (a->tab[i] != 0) {
        Fix0072c220B *b = (Fix0072c220B *)a->tab[i];
        b->arr = b->arr ? (u32 *)((u32)b->arr + base) : 0;
        if (b->arr != NULL) {
          for (i32 j = 0; j < b->cnt; j++) {
            u32 *u = &b->arr[j];
            *u = b->arr[j] ? *u + base : 0;
            if (b->arr[j] != 0) {
              Fix0072c220C *c = (Fix0072c220C *)b->arr[j];
              c->w4 = c->w4 ? c->w4 + base : 0;
              c->w8 = c->w8 ? (u32 *)((u32)c->w8 + base) : 0;
              if (c->w8 != NULL) {
                for (i32 k = 0; k < c->c; k++) {
                  u32 *v = &c->w8[k];
                  *v = c->w8[k] ? *v + base : 0;
                  if (c->w8[k] != 0) {
                    u32 *d = (u32 *)c->w8[k];
                    d[1] = d[1] ? d[1] + base : 0;
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  return a;
}

// FUNCTION: LEGOBATMAN 0x0072c390
AnimFixHdr0072c390 *FUN_0072c390(AnimFixHdr0072c390 *data, u32 delta,
                                 i32 external_delta, u32 flags) {
  AnimFixHdr0072c390 *anim;
  AnimFixKeys0072c390 **slot;
  i32 curve_count;
  i32 curve_index;

  if (NuAnimDataBitCountInitialized == 0) {
    buildBitCountTable();
  }
  data = data != NULL ? (AnimFixHdr0072c390 *)((u32)data + delta) : NULL;
  anim = data;
  if (anim != NULL) {
    if ((anim->magic & 0xffffff00) == 0x414e4900) {
      if (external_delta != 0) {
        FUN_0070b740((u32 *)anim, delta, flags);
      } else {
        FUN_0070b740((u32 *)anim, (u32)anim, flags);
      }
      return anim;
    }
    anim->curves = anim->curves != 0 ? anim->curves + delta : 0;
    anim->curve_types = anim->curve_types != 0 ? anim->curve_types + delta : 0;
    anim->node_flags = anim->node_flags != 0 ? anim->node_flags + delta : 0;
    curve_count = anim->node_count * anim->curve_count;
    for (curve_index = 0; curve_index < curve_count; ++curve_index) {
      if (*((u8 *)(anim->curve_types + (u32)curve_index)) != 0) {
        slot = &((AnimFixKeys0072c390 **)anim->curves)[curve_index];
        AnimFixReloc0072c390(*(u32 *)slot, delta);
        AnimFixKeys0072c390 *keys = *slot;
        keys->key_mask = (*slot)->key_mask ? keys->key_mask + delta : 0;
        keys = *slot;
        keys->key_offsets =
            keys->key_offsets != 0 ? keys->key_offsets + delta : 0;
        keys = *slot;
        keys->key_data = keys->key_data != 0 ? keys->key_data + delta : 0;
      }
    }
  }
  return anim;
}

i32 NuFileReadInt(int file);
f32 NuFileReadFloat(int file);
u8 NuFileReadUnsignedChar(int file);

struct AnimSharedCurve0072c4a0 {
  u32 pad0;
  u8 *key_data;  // 0x04
  i32 key_count; // 0x08
  u32 padc;
};
struct AnimCurveSet0072c4a0 {
  i32 constant_count; // 0x00
  f32 *constants;     // 0x04
  void **curves;      // 0x08
  signed char count;  // 0x0c
};
struct AnimChunk0072c4a0 {
  i32 curve_set_count;                  // 0x00
  i32 shared_curve_count;               // 0x04
  AnimCurveSet0072c4a0 **curve_sets;    // 0x08
  void *curve_data;                     // 0x0c
  AnimSharedCurve0072c4a0 *shared_data; // 0x10
};
struct AnimData0072c4a0 {
  f32 duration;               // 0x00
  char *name;                 // 0x04
  i32 chunk_count;            // 0x08
  AnimChunk0072c4a0 **chunks; // 0x0c
  AnimChunk0072c4a0 *chunk_data[1];
};

typedef struct nuanimcurveset_s NUANIMCURVESET;
NUANIMCURVESET *NuAnimCurveSetCreate(int curve_count);

#define NUANIM_FILE SOURCE_DIR "\\nu2api\\nu3d\\nuanim_gen.cpp"

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0072c4a0
void *_NuAnimDataRead(int file) {
  char *name;
  i32 name_size;
  f32 duration;
  AnimData0072c4a0 *animation;
  i32 chunk_index;

  if (NuAnimDataBitCountInitialized == 0) {
    buildBitCountTable();
  }

  name_size = NuFileReadInt(file);
  if (name_size != 0) {
    name = (char *)NuMemAllocFn(name_size, NUANIM_FILE, 0x4b4);
    NuFileRead(file, name, name_size);
  } else {
    name = NULL;
  }

  duration = NuFileReadFloat(file);
  animation = (AnimData0072c4a0 *)NuAnimDataCreate(NuFileReadInt(file));
  animation->duration = duration;
  animation->name = name;

  for (chunk_index = 0; chunk_index < animation->chunk_count; ++chunk_index) {
    i32 curve_set_count = NuFileReadInt(file);
    AnimChunk0072c4a0 *chunk;
    i32 count;
    i32 set_index;
    AnimSharedCurve0072c4a0 *shared_cursor;
    u8 *curve_data_cursor;

    animation->chunks[chunk_index] =
        (AnimChunk0072c4a0 *)NuAnimDataChunkCreate(curve_set_count);
    chunk = animation->chunks[chunk_index];
    chunk->curve_set_count = curve_set_count;

    count = NuFileReadInt(file);
    if (count != 0) {
      chunk->curve_data = NuMemAllocFn(count * 0x10, NUANIM_FILE, 0x4ce);
      NuFileRead(file, chunk->curve_data, count * 0x10);
    } else {
      chunk->curve_data = NULL;
    }
    curve_data_cursor = (u8 *)chunk->curve_data;

    count = NuFileReadInt(file);
    if (count != 0) {
      chunk->shared_data = (AnimSharedCurve0072c4a0 *)NuMemAllocFn(
          count * 0x10, NUANIM_FILE, 0x4db);
      NuFileRead(file, chunk->shared_data, count * 0x10);
    } else {
      chunk->shared_data = NULL;
    }

    for (set_index = 0; set_index < curve_set_count; ++set_index) {
      i32 curve_count = (signed char)NuFileReadUnsignedChar(file);
      if (curve_count != 0) {
        i32 curve_index;
        chunk->curve_sets[set_index] =
            (AnimCurveSet0072c4a0 *)NuAnimCurveSetCreate(curve_count);
        chunk->curve_sets[set_index]->constant_count = NuFileReadInt(file);
        for (curve_index = 0; curve_index < chunk->curve_sets[set_index]->count;
             ++curve_index) {
          chunk->curve_sets[set_index]->constants[curve_index] =
              NuFileReadFloat(file);
        }
      }
    }

    shared_cursor = chunk->shared_data;
    for (set_index = 0; set_index < chunk->curve_set_count; ++set_index) {
      i32 curve_index;
      if (chunk->curve_sets[set_index] == NULL) {
        continue;
      }
      for (curve_index = 0; curve_index < chunk->curve_sets[set_index]->count;
           ++curve_index) {
        AnimCurveSet0072c4a0 *curve_set = chunk->curve_sets[set_index];
        if (curve_set->constants[curve_index] == (f64)FLT_MAX) {
          AnimSharedCurve0072c4a0 *shared_curve = shared_cursor;
          curve_set->curves[curve_index] = shared_curve;
          ++chunk->shared_curve_count;
          shared_curve->key_data = curve_data_cursor;
          curve_data_cursor += (u32)shared_curve->key_count << 4;
          ++shared_cursor;
        }
      }
    }
  }
  return animation;
}

struct Unk007325c0Sub {
  char pad0[0x110];
  i32 f110;
};
struct Unk007325c0Obj {
  i32 *ids;
  i32 count;
  NUNATIVETEX **tex;
  char pad0c[0x40 - 0xc];
  Unk007325c0Sub **p40;
  char pad44[0x64 - 0x44];
  i32 key;
  char pad68[0x110 - 0x68];
  i32 f110;
};
void FUN_006f0f50(struct Unk6f0f50Arg *arg);
void FUN_00712d80(i32 key);
void FUN_00720900(struct NUDISPLAY_LIST_VIEW *sc);
struct Unk00731950List;
void FUN_00731a50(Unk00731950List *list);
