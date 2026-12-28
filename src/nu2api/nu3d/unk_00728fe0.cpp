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

  i32 program;                      // 0x08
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

  i32 program;                         // 0x08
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

  i32 program; // 0x08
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

struct DeferredLight7082f0;
struct NuDeferredFilterGen : NuPostFilterGen {
  void FUN_007082f0(DeferredLight7082f0 *light, bool first,
                    nueffecttex_s *normal, nueffecttex_s *depth);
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

  i32 program; // 0x08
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

  i32 program; // 0x08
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

static __forceinline void ShutdownPostFilter(NuPostFilterGen *filter) {
  filter->destroyTextureResources();
  filter->destroyResources();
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

// FUNCTION: LEGOBATMAN 0x0072b040
void NuDynamicLight::destroy(NuDynamicLight *light) {
  for (int i = 0; i < 20; i++) {
    if (&g_dynamicLights[i] == light) {
      g_dynamicLightUsed[i] = 0;
    }
  }
}

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct ANI3_JOINT { // size 0x30
  NUVEC4 translation;       // 0x00
  NUVEC4 rotation;          // 0x10
  NUVEC4 scale;             // 0x20
} ANI3_JOINT;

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

typedef struct ani3_playheader_s {
  i32 magic;
  i16 node_count; // 0x04
} ANI3_PLAYHEADER;

// The InstSurfEntry44 table entry (nuinstsurfgeom_gen.cpp).
struct InstSurfEntry44 {
  void *key;
  u32 pad4;
  i32 matrix_count; // 0x08
  u32 padc[2];
  NUMTX *matrices; // 0x14
  u32 pad18[3];
  i32 frame_stamp; // 0x24
  u32 pad28;
};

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
    matrix_count = animation->node_count + 1;
  }
  InstSurfEntry44 *geometry = FUN_0070a1e0(format);
  if (geometry == NULL) {
    return 0;
  }
  if (matrix_count > geometry->matrix_count) {
    if (geometry->matrices != NULL) {
      NuMemFreeFn(geometry->matrices,
                  SOURCE_DIR "\\nu2api\\nu3d\\nuinstsurfgeom_gen.cpp", 0x159);
    }
    geometry->matrix_count = matrix_count;
    geometry->matrices = (NUMTX *)NuMemAllocFn(
        matrix_count * 3 * sizeof(NUMTX),
        SOURCE_DIR "\\nu2api\\nu3d\\nuinstsurfgeom_gen.cpp", 0x15c);
    if (geometry->matrices == NULL) {
      geometry->matrix_count = 0;
      return 0;
    }
  }
  NuMtxSetIdentity(&geometry->matrices[0]);
  NuMtxSetIdentity(&geometry->matrices[1]);
  NuMtxSetIdentity(&geometry->matrices[2]);
  if (g_unk009a2478 != 0 && geometry->frame_stamp < (i32)nuapi.frame_count &&
      animation != NULL) {
    for (i32 node = 0; node < animation->node_count; ++node) {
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
        NuMtxSetIdentity(&geometry->matrices[(node + 1) * 3 + axis]);
        geometry->matrices[(node + 1) * 3 + axis].m00 = basis[0].x;
        geometry->matrices[(node + 1) * 3 + axis].m01 = basis[0].y;
        geometry->matrices[(node + 1) * 3 + axis].m02 = basis[0].z;
        geometry->matrices[(node + 1) * 3 + axis].m10 = basis[1].x;
        geometry->matrices[(node + 1) * 3 + axis].m11 = basis[1].y;
        geometry->matrices[(node + 1) * 3 + axis].m12 = basis[1].z;
        geometry->matrices[(node + 1) * 3 + axis].m20 = basis[2].x;
        geometry->matrices[(node + 1) * 3 + axis].m21 = basis[2].y;
        geometry->matrices[(node + 1) * 3 + axis].m22 = basis[2].z;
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

// Stand-ins for 0x0070b1f0 and 0x0070b240 (live in nuanim_gen.cpp): the
// original inlines both into NuAnimDataRead.
static inline AnimChunk0072c4a0 *AnimChunkCreate0072c4a0(int curve_set_count) {
  AnimChunk0072c4a0 *chunk = (AnimChunk0072c4a0 *)NuMemAllocFn(
      sizeof(AnimChunk0072c4a0), NUANIM_FILE, 0x51d);
  memset(chunk, 0, sizeof(AnimChunk0072c4a0));
  chunk->curve_set_count = curve_set_count;
  chunk->curve_sets = (AnimCurveSet0072c4a0 **)NuMemAllocFn(
      curve_set_count * sizeof(void *), NUANIM_FILE, 0x521);
  memset(chunk->curve_sets, 0, curve_set_count * sizeof(void *));
  return chunk;
}

static inline AnimData0072c4a0 *AnimDataCreate0072c4a0(int chunk_count) {
  unsigned int size = chunk_count * sizeof(void *) + 0x10;
  AnimData0072c4a0 *animation =
      (AnimData0072c4a0 *)NuMemAllocFn(size, NUANIM_FILE, 0x530);
  memset(animation, 0, size);
  animation->chunks = animation->chunk_data;
  animation->chunk_count = chunk_count;
  return animation;
}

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
  animation = AnimDataCreate0072c4a0(NuFileReadInt(file));
  animation->duration = duration;
  animation->name = name;

  for (chunk_index = 0; chunk_index < animation->chunk_count; ++chunk_index) {
    i32 curve_set_count = NuFileReadInt(file);
    AnimChunk0072c4a0 *chunk;
    i32 count;
    i32 set_index;
    AnimSharedCurve0072c4a0 *shared_cursor;
    u8 *curve_data_cursor;

    animation->chunks[chunk_index] = AnimChunkCreate0072c4a0(curve_set_count);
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
