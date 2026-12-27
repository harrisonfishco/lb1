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
struct Unk006fe540Shaders {
  void *vertex;
  void *pixel;
};
struct NuPostFilter {
  static void copy(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst,
                   i32 dst_level, nushaderprogram_s *program,
                   nueffecttex_s *depth);
};
extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
extern "C" void PCDeviceSetVertexShaderConstantsF(u32 reg, const f32 *data,
                                                  u32 count);
extern "C" void PCDeviceSetVertexShader(void *shader);
extern "C" void PCDeviceSetPixelShader(void *shader);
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
extern void *g_nutex_029dcbec;
extern void *g_nutex_029dcbf0;

// GLOBAL: LEGOBATMAN 0x009a22e0
extern f32 g_unk009a22e0;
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

// Stand-in for 0x006fe540 (lives in numainfilter_gen_unk.cpp): gives the
// renders their register convention.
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

struct NuFramebuffer;
struct NuProxyAttachment;

// 12-byte port entry; only the reference count is evidenced.

// Entries first.

// Mac NuDataPort<T>: {index, manager}; the Mac assert in unregister is
// compiled out here.
template <class T> class NuDataPort {
public:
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

struct NuMotionFilterGen {
  virtual ~NuMotionFilterGen();
  virtual void initResources();
  virtual void destroyResources();

  u8 pad04[8 - 4];
  NuDataPort<NuFramebuffer *> out_framebuffer;     // 0x08
  NuDataPort<NuProxyAttachment *> color_buffer;    // 0x10
  NuDataPort<NuProxyAttachment *> velocity_buffer; // 0x18
  NuDataPort<NuProxyAttachment *> depth_buffer;    // 0x20
  Unk006fe540Shaders *programs[1];                 // 0x28
  u8 pad2c[0xb0 - 0x2c];
  f32 scale;   // 0xb0
  f32 maximum; // 0xb4
  f32 falloff; // 0xb8
  virtual void render();
};

struct NuProxyAttachment {
  UnkGraphicsRenderTexture *texture; // 0x00
  i32 kind;                          // 0x04
  bool enabled;                      // 0x08
  bool resolved;                     // 0x09
};

// RTTI vtable 0x8982bc; fields as in src/nu2api/nu3d/numainfilter_gen_unk.cpp.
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

struct NuBloomParameters { // only the fields used here
  u32 pad00;
  f32 near_angle; // 0x04
  f32 near_scale; // 0x08
  f32 far_angle;  // 0x0c
  f32 far_scale;  // 0x10
  f32 intensity;  // 0x14
  u32 pad18[2];
  f32 blend; // 0x20
  u32 pad24;
  i32 directional;          // 0x28
  f32 direction[3];         // 0x2c
  f32 direction_near_angle; // 0x38
  f32 direction_far_scale;  // 0x3c
  f32 direction_far_angle;  // 0x40
  f32 direction_near_scale; // 0x44
  f32 direction_bias;       // 0x48
};

struct NuMainFilterGen : NuPostFilterGen {
  NuMainFilterGen();
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
  virtual void reset();
  virtual bool isEnabled();
  void preprocessBlurTextures(nueffecttex_s *color, UnkRenderTexFilter *normal);
  void preprocessDofMotionBlur(UnkGraphicsRenderTexture *depth);

  Unk006fe540Shaders *programs[14]; // 0x0c
  u8 pad44[0x54 - 0x44];
  union {
    u16 u54; // 0x54
    struct {
      bool dof_enabled;   // 0x54
      bool bloom_enabled; // 0x55
    };
  };
  bool motion_blur_enabled;                     // 0x56
  u8 u57;                                       // 0x57
  i32 active_filter_count;                      // 0x58
  UnkGraphicsRenderTexture *blur_texture;       // 0x5c
  UnkGraphicsRenderTexture *downsample_texture; // 0x60
  UnkGraphicsRenderTexture *texture64;          // 0x64
  i32 texture64_size;                           // 0x68
  u32 texture64_levels;                         // 0x6c
  f32 f70;                                      // 0x70, saga's blur_gain
  i32 i74;                                      // 0x74
  f32 f78;                                      // 0x78
  NuBloomParameters *bloom;                     // 0x7c
  f32 f80;                                      // 0x80
  f32 f84;                                      // 0x84
  f32 f88;                                      // 0x88
  f32 f8c;                                      // 0x8c
  i32 i90;                                      // 0x90
  i32 i94;                                      // 0x94
  u8 pad98[0x118 - 0x98];
  f32 f118; // 0x118
  f32 f11c; // 0x11c
  f32 f120; // 0x120
};

// FUNCTION: LEGOBATMAN 0x00728920
NuMainFilterGen::NuMainFilterGen() {
  f80 = 1.0f;
  f84 = 1.0f;
  f88 = 1.0f;
  i94 = 0;
  f8c = 3.0f;
  i90 = 3;
  bloom = 0;
  f78 = 5.0f;
  i74 = 0;
  f70 = 2.1f;
  f118 = 0.0f;
  f11c = 0.0f;
  f120 = 1.0f;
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
    f32 params[4] = {f8c, g_unk009a779c, 0.0f, 0.0f};
    f32 jitter[4] = {(f32)(rand() / 32767.0), (f32)(rand() / 32767.0), 0.0f,
                     0.0f};
    PCDeviceSetVertexShaderConstantsF(0x80, params, 1);
    PCDeviceSetVertexShaderConstantsF(0x81, jitter, 1);
    PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)blur_texture, 2, 2,
                                           2);
    PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)blur_texture, 2, 2);
    PCGraphicsEffectTextureSetLowNibbles((nueffecttex_s *)blur_texture, 0, 13);
    BindEffectTexture(blur_texture, 1);
  }
  if (bloom_enabled) {
    f32 blend = bloom->blend / 10.0;
    f32 params[4] = {bloom->intensity * f70, blend, 0.0f, 0.0f};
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
    BindEffectTexture(downsample_texture, 3);
  }
  PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)color, 2, 2, 0);
  PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)color, 2, 2);
  BindEffectTexture(color, 0);
  PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)texture64, 2, 2, 2);
  PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)texture64, 2, 2);
  PCGraphicsEffectTextureSetLowNibbles((nueffecttex_s *)texture64, 0,
                                       texture64_levels);
  BindEffectTexture(texture64, 4);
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
    ((void (*)(i32, i32))Unk_006e5f60)(color->kind, color->enabled);
    color->resolved = true;
  }
  if (!velocity->resolved) {
    ((void (*)(i32, i32))Unk_006e5f60)(velocity->kind, velocity->enabled);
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

struct NuMotionAccumFilterGen : NuPostFilterGen {
  NuMotionAccumFilterGen() {
    f10 = 0;
    blend = 1.0f;
    f18 = 0.0f;
    frames = 1;
    mode = 0;
    current_frame = 0;
    b28 = false;
    b29 = false;
  }
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();

  nueffecttex_s *accumulation_texture; // 0x0c
  f32 FUN_007017a0(i32 *out);
  f32 *FUN_00701810();
  i32 f10;           // 0x10
  f32 blend;         // 0x14
  f32 f18;           // 0x18
  i32 frames;        // 0x1c
  i32 mode;          // 0x20
  i32 current_frame; // 0x24
  bool b28;          // 0x28
  bool b29;          // 0x29
};

struct NuMotionAccumFilter : NuMotionAccumFilterGen {
  NuMotionAccumFilter();
  ~NuMotionAccumFilter();
  virtual void initResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void render();
};

// TCS layout, from saga-pc nu2api/nudynamiclight_gen.h
typedef struct pc_frustum_group_s { // size 0x380
  u8 unknown_0000[0x1a0];           // 0x000
  NUPLANE planes[12];               // 0x1a0
  i32 plane_count;                  // 0x260
  u8 unknown_0264[0x11c];           // 0x264
} PC_FRUSTUM_GROUP;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
class PCFrustumClipSet { // size 0x714
public:
  PC_FRUSTUM_GROUP first_group; // 0x000
  u8 unknown_0380[0x390];       // 0x380
  i32 active_render_set_count;  // 0x710
  i32 TestBoxes(const NUVEC *, const NUVEC *);
  bool TestBox(const NUVEC *minimum, const NUVEC *maximum, i32 group_index);
  i32 TestSpecial(nuhspecial_s *special, NUMTX *matrix);
  bool TestCenterExtent(const NUVEC *center, const NUVEC *extent,
                        i32 group_index);
  i32 TestCenterExtentBoxes(const NUVEC *center, const NUVEC *extent);
  bool Unk_00729310(const NUVEC *center, const NUVEC *extent);
};

bool TestBox(const NUVEC *minimum, const NUVEC *maximum, i32 group_index);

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

struct NuSpeedBlurFilterGen : NuPostFilterGen {
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();

  u8 pad0c[0x14 - 0xc];
  UnkGraphicsRenderTexture *texture; // 0x14
  struct NuSpeedBlurCam *cam;        // 0x18
  NUVEC4 computeBlurVec();
};

struct NuSpeedBlurCam {
  char pad0[0x88];
  f32 scale; // 0x88
};

struct NuSpeedBlurFilter : NuSpeedBlurFilterGen {
  NuSpeedBlurFilter();
  ~NuSpeedBlurFilter();
  virtual void initResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
};

// FUNCTION: LEGOBATMAN 0x00729370
inline NuSpeedBlurFilter::NuSpeedBlurFilter() {}

// FUNCTION: LEGOBATMAN 0x00729380
inline NuSpeedBlurFilter::~NuSpeedBlurFilter() {}

struct NuDeferredFilterGen : NuPostFilterGen {
  NuDeferredFilterGen() {
    enabled = false;
    i38 = 0;
    f3c = 0.0f;
  }
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
  virtual void resetAll();
  virtual bool isEnabled();
  virtual void template_blurLuminanceMap();

  u8 pad0c[0x38 - 0xc];
  i32 i38; // 0x38
  f32 f3c; // 0x3c
};

struct NuDeferredFilter : NuDeferredFilterGen {
  NuDeferredFilter();
  ~NuDeferredFilter();
  virtual void initResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void template_blurLuminanceMap();
};

struct PC_EFFECT_SURFACE {
  char pad[0x1c];
  PC_EFFECT_SURFACE();
  ~PC_EFFECT_SURFACE();
};

struct NuEdgeAAFilterGen : NuPostFilterGen {
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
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

// Vtable 0x897c70, bodies in numainfilter_gen_unk.cpp.
struct Unk897c70Filter : NuPostFilterGen {
  virtual void initResources();
  virtual void destroyResources();
  virtual void reset();
  virtual void Unk24(i32 a);
};

// Keeps the header-inline destructor below alive: the filter is built in
// unk_00734e80.cpp, but the exe has the destructor here.
NuPostFilterGen *Unk_InlineUser_007294f0() { return new Unk897c70Filter; }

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

static __forceinline void ShutdownPostFilter(NuPostFilterGen *filter) {
  filter->destroyTextureResources();
  filter->destroyResources();
}

#define DESTROY_POST_FILTER(filter)                                            \
  if (filter != 0) {                                                           \
    ShutdownPostFilter(filter);                                                \
    filter = 0;                                                                \
  }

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

extern i32 motionBlurAccumActiveThisFrame;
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
extern "C" void PCGraphicsEffectTextureDimensions(PcEffectTextureInfo *info,
                                                  u16 shift, i32 *width,
                                                  i32 *height);
extern "C" void PostGaussianKernel(i32 width, i32 height, f32 *taps, f32 scale);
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
      PCGraphicsEffectTextureDimensions((PcEffectTextureInfo *)input, input_lod,
                                        &width, &height);
      PCGraphicsEffectTextureDimensions((PcEffectTextureInfo *)output,
                                        output_lod, &output_width,
                                        &output_height);
      PostGaussianKernel(width, height, &taps[0].x, 1.0f);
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
      ((void (*)(i32, i32))Unk_006e5f60)(0, 1);
      input = output;
      input_lod = output_lod;
    }
  }
  PCGraphicsBindEffectTexture(0, 0);
}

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
void NuSpeedBlurFilterGen::render() {
  i32 mode = g_unk029dcc24;
  UnkGraphicsRenderTexture *color =
      (UnkGraphicsRenderTexture *)((PCEffectTexView *)
                                       g_d3dCoreGrab.textures[0]);
  UnkGraphicsRenderTexture *depth =
      (UnkGraphicsRenderTexture *)((Unk6f3d80Tex *)g_d3dCoreGrab.surfaces[2]) !=
              0
          ? (UnkGraphicsRenderTexture *)((Unk6f3d80Tex *)
                                             g_d3dCoreGrab.surfaces[2])
          : (UnkGraphicsRenderTexture *)((UnkRenderTexFilter *)
                                             g_d3dCoreGrab.textures[3]);
  NuSpeedBlurConstants values(this);
  if (texture != 0) {
    NuPostFilter::copy((nueffecttex_s *)texture, 0, (nueffecttex_s *)color, 0,
                       g_unk029f3e2c, 0);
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
  BindEffectTexture(color, 0);
  PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)depth, 2, 2, 1);
  PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)depth, 2, 2);
  BindEffectTexture(depth, 4);
  BindEffectTexture(texture != 0 ? texture : color, 9);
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
NuPostFilterGen *Unk_InlineUser_00729330() { return new NuMotionAccumFilter; }
NuPostFilterGen *Unk_InlineUser_00729370() { return new NuSpeedBlurFilter; }
NuPostFilterGen *Unk_InlineUser_00729440() { return new NuDeferredFilter; }
#pragma inline_depth()
