// nu2api/nu3d: NuMainFilterGen (RTTI vtable 0x897c74; saga
// nupostfilter_generic.cpp). File name by analogy with the
// nuprocesscolourfilter_gen.cpp anchor at 0x701e50; unproven.

// The blocks of nuinline_fn_unk.h only nu3d uses.
#define NU3D_INLINES
// Other files call this TU's NuASin and NuSinApprox, so they are external here.
#define NUASIN_LINKAGE
#define NUSINAPPROX_LINKAGE
#include "../nucore/common.h"
#include "../numath/numtx.h"
#include "../numath/numtx_api.h"
#include "nu3d_types.h"
#include "nudataportmanager_unk.h"
#include "nudynamiclight_unk.h"
#include "nupostfilter_gen_unk.h"
#include "nurndrlibscene.h"
#include "pc/devicestatecache_unk.h"
#include "pc/pcdevice_unk.h"

#include "../numath/nuvec.h"
#include "../numath/nuvec4.h"
#include "nulightstate_unk.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <xmmintrin.h>

struct DLVertexGroupCursor;

NUVEC g_unk029f0bdc = {0};
i32 g_unk029f0be8 = 0;
NUVEC4 g_unk029f0bec = {0};
i32 g_unk029f0bfc = 0;
u8 NuAnimDataBitCount[256] = {0};
i32 g_unk029f1b14 = 0;
i32 g_unk029f1b18 = 0;
NUVEC NuPortalWorldCamera = {0};
u32 g_unk029f1d98 = 0;
i32 NuLgtArcLaserFrame = 0;
__declspec(align(16)) NUMTX VisibilityPrimaryAbsoluteMatrix = {0};
char g_texAnmNames[0x40][0x15] = {0};
f32 zy = 0.0f;
DLVertexGroupCursor *NuDisplayListStreamCursor = 0;
extern "C" extern "C" u16 nta_script_mask = 0;
i32 NuPostEffectsRan = 0;
u8 NuPostLastFrameEffect = 0;
u8 ForcePlayEndFrame = 0;
unsigned char ForceEulerToQuat = 0;
u8 g_unk029f2e03 = 0;
NuPostFilterGen *g_filterParams = 0;
NuPostFilterGen *g_unk029f2e08 = 0;
NuPostFilterGen *g_unk029f2e0c = 0;
NuPostFilterGen *g_v6ff5d0B = 0;
NuPostFilterGen *g_unk029f2e14 = 0;
NuPostFilterGen *g_unk029f2e18 = 0;
NuPostFilterGen *g_unk029f2e1c = 0;
NuPostFilterGen *g_unk029f2e20 = 0;
NuPostFilterGen *g_unk029f2e24 = 0;
u32 g_unk029f2e28 = 0;
nushaderprogram_s *g_unk029f2e2c = 0;
Unk006fe510Shaders *g_unk029f2e30 = 0;
Unk006fe510Shaders *g_unk029f2e34 = 0;
Unk006fe510Shaders *g_unk029f2e38 = 0;
i32 g_unk029f2e3c = 0;
Unk006fe510Shaders *g_unk029f2e40 = 0; // saga: PostCombineProgram
Unk006fe510Shaders *g_unk029f2e44 = 0;
nushaderprogram_s *g_unk029f2e48 = 0;
Unk006fe510Shaders *g_unk029f2e4c = 0; // saga: PostBlur7x7Program
Unk006fe510Shaders *g_unk029f2e50 = 0;
i32 g_unk029f2e54 = 0;
nueffecttex_s *g_unk029f2e5c = 0;

extern "C" void *NuMemAllocFn(int size, const char *file, int line);
#include "nutex.h"
i32 NuTexCreateNative(nunativetex_s *tex);
static i32 Unk_006fce40(const u8 *a, const u8 *b) {
  for (i32 i = 0; i < 16; i++) {
    if (a[i] != b[i])
      return 0;
  }
  return 1;
}

void Unk_006fce70(...) {}

// Variadic, with one call passing an argument: VC8 then keeps the calls to it
// inside this unit.
static void Unk_006fce90(...) {}
// Empty, but called with arguments, so a variadic static.
static void NuDebugUnk006fcea0(...) {}

static __declspec(noinline) void Unk_006fceb0(NUMTX *mtx, NUVEC *eye,
                                              NUVEC *center, NUVEC *up) {
  NuMtxLookAtD3D(mtx, eye, center, up);
}

void NuMtxGetPerspectiveD3D(NUMTX *mtx, f32 *fovy, f32 *aspect, f32 *zNear,
                            f32 *zFar);

static __declspec(noinline) void
Nu3dIncludesMtxGetPerspective(NUMTX *mtx, f32 *fovy, f32 *aspect, f32 *zNear,
                              f32 *zFar) {
  NuMtxGetPerspectiveD3D(mtx, fovy, aspect, zNear, zFar);
}

extern i32 NuRndrDoingScreenGrab;

i32 Unk_006fcef0(void) { return NuRndrDoingScreenGrab; }

#include "../numath/nuinline_scalar_unk.h"

// from saga-pc nu2api/nu3d_includes.cpp
static void Nu3dIncludesMtxFlipZ(NUMTX *matrix) {
  if (0) {
    // Called somewhere in this object and optimised out; where isn't known.
    Unk_006fce90((void *)0);
  }
  matrix->m02 = -matrix->m02;
  matrix->m12 = -matrix->m12;
  matrix->m20 = -matrix->m20;
  matrix->m21 = -matrix->m21;
  matrix->m23 = -matrix->m23;
  matrix->m32 = -matrix->m32;
}

void NuRndrSetDirectionalLightsPS(nuvec_s *a0, nuvec_s *a1, nuvec_s *a2,
                                  nuvec_s *a3, nuvec_s *a4, nuvec_s *a5);
extern PcGlobalLightingState PCGlobalLightingState;

static void SetGlobalsAndCall(nuvec_s *a0, nuvec_s *a1, nuvec_s *a2,
                              nuvec_s *a3, nuvec_s *a4, nuvec_s *a5) {
  PCGlobalLightingState.direction[0] = *a0;
  PCGlobalLightingState.direction[1] = *a2;
  PCGlobalLightingState.direction[2] = *a4;
  PCGlobalLightingState.intensity[0] = *a1;
  PCGlobalLightingState.intensity[1] = *a3;
  PCGlobalLightingState.intensity[2] = *a5;
  NuRndrSetDirectionalLightsPS(a0, a1, a2, a3, a4, a5);
}
void NuRndrSetAmbientLightPS(NUVEC *colour);

static i32 Unk_006fd2b0(NUVEC *colour) {
  PCGlobalLightingState.ambient = *colour;
  return ((i32 (*)(const NUVEC *))NuRndrSetAmbientLightPS)(colour);
}

i32 NuRndrSetSpecularLightPS(const NUVEC *direction, const NUVEC4 *intensity);

// from saga-pc nu2api/nu3d_includes.cpp
static void Unk_006fd2e0(NUVEC *direction, NUVEC4 *intensity) {
  if (direction != 0) {
    g_unk029f0bdc = *direction;
    g_unk029f0be8 = 0;
  } else {
    g_unk029f0be8 = 1;
  }
  if (intensity != 0) {
    g_unk029f0bec = *intensity;
    g_unk029f0bfc = 1;
  } else {
    g_unk029f0bfc = 0;
  }
  NuRndrSetSpecularLightPS(direction, intensity);
}

#define NU_FABS_STORE(destination, source)                                     \
  do {                                                                         \
    union {                                                                    \
      f32 value;                                                               \
      u32 bits;                                                                \
    } storage;                                                                 \
    u32 bits;                                                                  \
    storage.value = (source);                                                  \
    bits = storage.bits;                                                       \
    bits &= 0x7fffffff;                                                        \
    storage.bits = bits;                                                       \
    (destination) = storage.value;                                             \
  } while (0)

static __declspec(noinline) void VisibilityAbsoluteFour(NUVEC4 *destination,
                                                        NUVEC4 *source) {
  NU_FABS_STORE(destination->x, source->x);
  NU_FABS_STORE(destination->y, source->y);
  NU_FABS_STORE(destination->z, source->z);
  NU_FABS_STORE(destination->w, source->w);
}

#define NuVec4FabsStore(destination, source)                                   \
  do {                                                                         \
    union {                                                                    \
      f32 value;                                                               \
      u32 bits;                                                                \
    } storage;                                                                 \
    u32 bits;                                                                  \
    storage.value = (source);                                                  \
    bits = storage.bits;                                                       \
    bits &= 0x7fffffff;                                                        \
    storage.bits = bits;                                                       \
    (destination) = storage.value;                                             \
  } while (0)

extern "C" NUMTX vumtx_identity;

static void NuMtxCopyRaw(f32 *dst, f32 *src);

void __fastcall FUN_007288c0(f32 *dst) {
  NuMtxCopyRaw(dst, ((f32 *)&vumtx_identity));
}

// clang-format off: the order is the exe's.
#include "../numath/nuinline_fn_unk.h"
#include "../numath/numtx_inline_unk.h"
#include "../numath/nuinline_unk.h"
// clang-format on

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuVecMagInline(f32 *v);

static void NuVecMinInline(f32 *out, f32 *a, f32 *b);
static void NuVecMaxInline(f32 *out, f32 *a, f32 *b);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static void NuMtxCopyInline(f32 *dst, f32 *src);
static void NuVecMtxTransformInline(f32 *out, f32 *v, f32 *m);

struct __declspec(align(16)) ScaleVec {
  f32 x, y, z, w;
  __forceinline ScaleVec(f32 s) : w(s) {}
};

struct Vec4Copy {
  f32 v[4];
  Vec4Copy *assign(const Vec4Copy *o);
};

Vec4Copy *Vec4Copy::assign(const Vec4Copy *o) {
  f32 y = o->v[1];
  f32 z = o->v[2];
  f32 w = o->v[3];
  v[0] = o->v[0];
  v[1] = y;
  v[2] = z;
  v[3] = w;
  return this;
}

struct Unk_006fd980_s {
  void Cross(nuvec_s *left, nuvec_s *right);
};

void Unk_006fd980_s::Cross(nuvec_s *left, nuvec_s *right) {
  NuVecCross((nuvec_s *)this, left, right);
}

struct __declspec(align(16)) Unk006fd9a0Vec4 {
  f32 x, y, z, w;
  Unk006fd9a0Vec4 operator-() const;
};

Unk006fd9a0Vec4 Unk006fd9a0Vec4::operator-() const {
  Unk006fd9a0Vec4 result;
  result.x = -x;
  result.y = -y;
  result.z = -z;
  result.w = 1.0f;
  return result;
}

struct Vec3Scale {
  f32 x, y, z;
  void scale(f32 *out, int n);
};

void Vec3Scale::scale(f32 *out, int n) {
  ScaleVec s((f32)n);
  out[0] = x * s.w;
  out[1] = y * s.w;
  out[2] = z * s.w;
}

struct Unk006fda10Mtx {
  f32 m[16];
  Unk006fda10Mtx *Unk_006fda10(f32 *src);
};

Unk006fda10Mtx *Unk006fda10Mtx::Unk_006fda10(f32 *src) {
  NuMtxCopyRaw(m, src);
  return this;
}

struct Unk006fda20Mtx {
  f32 m[12];
  NUVEC4 GetColumn(i32 column) const;
};

NUVEC4 Unk006fda20Mtx::GetColumn(i32 column) const {
  NUVEC4 result;
  result.x = m[column];
  result.y = m[column + 4];
  result.z = m[column + 8];
  result.w = 0.0f;
  return result;
}

void Unk_006fda50(void) {}

#include "../numath/nuinline_prim_unk.h"

static void NuPrim2DAddCLR(u32 c);
static void NuPrim2DAddUVInline(f32 u, f32 v);
static void NuPrim2DAddXYZInline(f32 x, f32 y, f32 z);
static void NuPrimPushCoordSystemInline(i32 cs);
static void NuPrimPopCoordSystemInline(void);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuFabs(f32 f);
static f32 NuFdiv(f32 a, f32 b);
static f32 NuFsign(f32 f);
i16 NuASin(f32 sin);
static i16 NuACos(f32 cos);

static void NuVecZeroInline(f32 *v);
f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);
static void NuVec4Copy(f32 *dst, f32 *src);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
static void NuVec4ZeroW1Inline(f32 *v);
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);

static void Nu3dIncludesVecNeg(NUVEC *destination, const NUVEC *source);
static void AnimQuatNegate(f32 *q);
static f32 Vec4Dot(const f32 *a, const f32 *o);
static void AnimQuatAlign(f32 *quat, const f32 *reference);
static void AnimQuatLerp(f32 *out, const f32 *a, const f32 *b, f32 fraction);
static void VuVecNormaliseSse(f32 *out, f32 *src_);
static void NuQuatMulAligned(f32 *out, const f32 *parent, const f32 *rotation);
static void NuVec4AbsPrivate(f32 *out, const f32 *in);
#include "../../gameapi/gameobject_unk.h"

static void NuMtxCopyRaw(f32 *dst, f32 *src);
static void VisibilityTransformFour(NUVEC4 *out, NUVEC *point, NUMTX *matrix);
static void Unk_006fd8c0(NUVEC *output, const NUVEC *input,
                         const NUMTX *matrix);
static void Unk_006fd920(NUMTX *out, NUMTX *left, NUMTX *right, i32 count);
static void NuVec4NormInline(f32 *out, f32 *v);
static void NuVecCrossInline(f32 *out, f32 *a, f32 *b);
static f32 NuVecDotInline(f32 *a, f32 *b);
static f32 NuVecMagSqrInline(f32 *v);

NuDataPortEntry::NuDataPortEntry() { refs = 0; }

NuDataPortEntry::~NuDataPortEntry() {}

i32 NuDataPortEntry::IsKey(i32 v) { return hash == v; }

void NuDataPortEntry::Push(i32 key, void *value) {
  ++refs;
  hash = key;
  data = value;
}

void NuDataPortEntry::Release() { --refs; }

i32 NuDataPortEntry::GetReferences() { return refs; }

void NuDataPortEntry::SetData(void *value) { data = value; }

void *NuDataPortEntry::GetData() { return data; }

NuDataPortEntry *NuDataPortManager::Release(i32 index) {
  NuDataPortEntry *e = &ports[index];
  e->Release();
  return e;
}

void NuDataPortManager::SetData(i32 index, void *data) {
  ports[index].SetData(data);
}

void *NuDataPortManager::GetData(i32 index) { return ports[index].GetData(); }

u8 Unk_006fdc40(void) { return 0; }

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

inline void NuMainFilterGen::initResources() {
  u54 = 0;
  motion_blur_enabled = false;
  active_filter_count = 0;
}

inline void NuMainFilterGen::destroyResources() {}
#include "pc/pc_types.h"
void AnimationDiagnosticNoOp(void);
void FUN_006ea5f0();
struct UnkGraphicsRenderTexture;

static void Nu3dIncludesBindEffectTexture(UnkGraphicsRenderTexture *texture,
                                          u32 stage);

static void Nu3dSetShaders(Unk006fe510Shaders *shaders);

struct PCEffectTexView;
struct Unk6f3d50Tex;
struct UnkRenderTexFilter;

f32 g_unk009a679c = 1.0f;
extern PCEffectTexView *g_unk029dbc0c;
extern i32 g_unk029dbc24;

struct nueffecttex_s;

// from saga-pc nu2api/nu3d_includes.cpp (NuMainFilterGen::render)
inline void NuMainFilterGen::render() {
  i32 mode = g_unk029dbc24;
  UnkGraphicsRenderTexture *color =
      (UnkGraphicsRenderTexture *)((PCEffectTexView *)
                                       g_d3dCoreGrab.textures[0]);
  UnkGraphicsRenderTexture *normal =
      (UnkGraphicsRenderTexture *)((Unk6f3d50Tex *)g_d3dCoreGrab.textures[1]);
  UnkGraphicsRenderTexture *depth =
      (UnkGraphicsRenderTexture *)((Unk6f3d50Tex *)g_d3dCoreGrab.surfaces[2]) !=
              0
          ? (UnkGraphicsRenderTexture *)((Unk6f3d50Tex *)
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
  Unk006fe510Shaders *program = 0;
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
    f32 params[4] = {dof_blur, g_unk009a679c, 0.0f, 0.0f};
    f32 jitter[4] = {(f32)(rand() / 32767.0), (f32)(rand() / 32767.0), 0.0f,
                     0.0f};
    PCDeviceSetVertexShaderConstantsF(0x80, params, 1);
    PCDeviceSetVertexShaderConstantsF(0x81, jitter, 1);
    PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)blur_texture, 2, 2,
                                           2);
    PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)blur_texture, 2, 2);
    PCGraphicsEffectTextureSetLowNibbles((nueffecttex_s *)blur_texture, 0, 13);
    Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)blur_texture, 1);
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
      // Inlined in the original: the normalise leaves w at 1.
      NuVecNorm((nuvec_s *)(&direction), (nuvec_s *)(&direction));
      (&direction)->w = 1.0f;
      direction.w = bloom->direction_bias;
      PCDeviceSetVertexShaderConstantsF(0x8a, &direction.x, 1);
    }
    PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)downsample_texture,
                                           2, 2, 0);
    PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)downsample_texture, 2,
                                         2);
    Nu3dIncludesBindEffectTexture(
        (UnkGraphicsRenderTexture *)downsample_texture, 3);
  }
  PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)color, 2, 2, 0);
  PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)color, 2, 2);
  Nu3dIncludesBindEffectTexture(color, 0);
  PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)texture64, 2, 2, 2);
  PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)texture64, 2, 2);
  PCGraphicsEffectTextureSetLowNibbles((nueffecttex_s *)texture64, 0,
                                       texture64_levels);
  Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)texture64, 4);
  if (normal != 0) {
    PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)normal, 2, 2, 0);
    PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)normal, 2, 2);
    Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)g_unk029dbc0c, 5);
  }
  if (depth != 0) {
    PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)depth, 1, 1, 0);
    Nu3dIncludesBindEffectTexture(depth, 2);
  }
  if (mode != 3) {
    FUN_006ea5f0();
  }
  FUN_006f49b0(mode);
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  FUN_006e8480();
  PCGraphicsBindEffectTexture(0, 0);
  PCGraphicsBindEffectTexture(0, 1);
  PCGraphicsBindEffectTexture(0, 2);
  PCGraphicsBindEffectTexture(0, 3);
  PCGraphicsBindEffectTexture(0, 4);
  PCGraphicsBindEffectTexture(0, 5);
}

inline NuPostFilterGen::NuPostFilterGen() : enabled(false) {}

void NuPostFilterGen::releaseAllResources() {
  destroyTextureResources();
  destroyResources();
}

// from saga-pc nu2api/nu3d_includes.cpp
void NuMainFilterGen::SetFilterEnabled(i32 filter, bool enable) {
  bool &flag = ((bool *)&u54)[filter];
  if (enable) {
    if (!flag) {
      ++active_filter_count;
      flag = true;
    }
  } else if (flag) {
    --active_filter_count;
    flag = false;
  }
}

void NuMainFilterGen::SetDofParameters(
    const NU_POST_DOF_PARAMETERS *parameters) {
  dof_strength = parameters->strength;
  dof_near = parameters->near_distance;
  dof_far = parameters->far_distance;
  dof_bias = parameters->bias;
  dof_mode = parameters->mode;
}

void NuMainFilterGen::SetBloomParameters(NuBloomParameters *parameters) {
  bloom = parameters;
  if (bloom->iterations <= 1.0f)
    bloom->iterations = 1.0f;
}

void NuMainFilterGen::SetMotion(const NUMTX *previous, const NUMTX *current,
                                f32 scale, f32 maximum, f32 falloff) {
  motion_previous = *previous;
  motion_current = *current;
  motion_scale = scale;
  motion_maximum = maximum;
  motion_falloff = falloff;
}

void NuMainFilterGen::Unk_006fdd70(i32 a, f32 b, f32 c, i32 d) {
  unk124 = a;
  unk128 = b;
  unk12c = c;
  unk130 = d;
}

struct Unk_006fdda0_s {
  i32 a; // 0x0
  i32 b; // 0x4
};

static __declspec(noinline) i32 Unk_006fdda0(const Unk_006fdda0_s *left,
                                             const Unk_006fdda0_s *right) {
  return left->a == right->a && left->b == right->b;
}

void __fastcall Unk_006fddc0(nueffecttex_s *tex) { NuEffectTexDestroy(tex); }

u32 __fastcall Unk_006fddd0(nueffecttex_s *tex) {
  return NuEffectTexGetLevels(tex);
}

struct Unk_006fdde0_s {
  void SetLowNibbles(u32 low, u32 high);
};

void Unk_006fdde0_s::SetLowNibbles(u32 low, u32 high) {
  PCGraphicsEffectTextureSetLowNibbles((nueffecttex_s *)this, low, high);
}

struct Unk_006fde00_s {
  void SetSamplerExtra(i32 value);
};

void Unk_006fde00_s::SetSamplerExtra(i32 value) {
  PCGraphicsEffectTextureSetSamplerExtra((nueffecttex_s *)this, value);
}

i32 Unk_006fde20(void) { return PCDeviceHardwareVertexProcessingPC; }

extern i32 PCDeviceSamplerInvalidation[][2];
// from saga-pc nu2api/nu3d_includes.cpp
static void Nu3dIncludesBindEffectTexture(UnkGraphicsRenderTexture *texture,
                                          u32 stage) {
  if (texture != 0) {
    u32 *sampler_tuple = PCGraphicsEffectTextureSampler(texture);
    if ((u32)((u32(*)[2])PCDeviceSamplerInvalidation)[stage][0] !=
            sampler_tuple[0] ||
        (u32)((u32(*)[2])PCDeviceSamplerInvalidation)[stage][1] !=
            sampler_tuple[1]) {
      PCGraphicsSetSamplerTuple(stage, PCGraphicsEffectTextureSampler(texture));
    }
  }
  PCGraphicsBindEffectTexture((struct PCEffectTexView *)texture, stage);
}

void Unk_006fde70(void) {
  for (i32 i = 0; i != 16; i++) {
    ((u32(*)[2])PCDeviceSamplerInvalidation)[i][0] = 0xffffffff;
    ((u32(*)[2])PCDeviceSamplerInvalidation)[i][1] = 0xffffffff;
  }
}

void FUN_00692d40(i32 a, i32 b, i32 c, i32 d);

static __declspec(noinline) void FUN_006fde90(i32 p) {
  FUN_00692d40(0x11, 0, 1, p);
}

struct NuTexMat16;
extern NuTexMat16 g_unk00b0f9d0;

u8 *Unk_006fdea0(void) { return ((u8 *)&g_unk00b0f9d0); }

extern NUMTX g_unk029955b0;

NUMTX *Unk_006fdeb0(void) { return &g_unk029955b0; }

extern NuTexMat16 g_unk00b07080;

char *Unk_006fdec0(void) { return ((char *)&g_unk00b07080); }

extern NUVEC4 g_rndr_b109c0;
void FUN_00692ce0(i32 id, void *data);

// from saga-pc nu2api/nu3d_pc_includes.cpp
static void Unk_006fded0(const NUVEC4 *tint) {
  g_rndr_b109c0 = *tint;
  ((void (*)(i32, i32))FUN_00692ce0)(0x37, (i32)&tint->x);
}

extern i32 g_unk009a0a7c;

// from saga-pc nu2api/nu3d_pc_includes.cpp
static void Unk_006fdf00(i32 mode) {
  switch (mode) {
  case 0:
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(7, 0);
    PCDeviceSetRenderState(0x34, 0);
    break;
  case 2:
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0xe, 0);
    PCDeviceSetRenderState(0x17, 4);
    break;
  case 1:
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0xe, 1);
    PCDeviceSetRenderState(0x17, 8);
    break;
  case 4:
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 1);
    PCDeviceSetRenderState(0x1b, 1);
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0x17, 4);
    break;
  }
}

static void Unk_006fe000(i32 mode) {
  switch (mode) {
  case 0:
    PCDeviceSetRenderState(0x34, 0);
    break;
  case 1:
    PCDeviceSetRenderState(0x34, 1);
    PCDeviceSetRenderState(0xb9, 1);
    PCDeviceSetRenderState(0x38, 8);
    PCDeviceSetRenderState(0xbd, 8);
    PCDeviceSetRenderState(0x36, 8);
    PCDeviceSetRenderState(0xbb, 7);
    PCDeviceSetRenderState(0x37, 1);
    PCDeviceSetRenderState(0xbc, 1);
    PCDeviceSetRenderState(0x39, 0xff);
    PCDeviceSetRenderState(0x3a, 0xff);
    PCDeviceSetRenderState(0x3b, 0xff);
    break;
  case 2:
    PCDeviceSetRenderState(0x16, 2);
    PCDeviceSetRenderState(0xb9, 0);
    PCDeviceSetRenderState(7, 0);
    PCDeviceSetRenderState(0x38, 3);
    PCDeviceSetRenderState(0x39, 1);
    PCDeviceSetRenderState(0x37, 2);
    PCDeviceSetRenderState(0x36, 1);
    PCDeviceSetRenderState(0x35, 1);
    PCDeviceSetRenderState(0x3a, 0xff);
    PCDeviceSetRenderState(0x3b, 0xff);
    break;
  case 3:
    PCDeviceSetRenderState(0x34, 1);
    PCDeviceSetRenderState(0xb9, 1);
    PCDeviceSetRenderState(0x38, 6);
    PCDeviceSetRenderState(0xbd, 6);
    PCDeviceSetRenderState(0x36, 6);
    PCDeviceSetRenderState(0xbb, 6);
    PCDeviceSetRenderState(0x37, 1);
    PCDeviceSetRenderState(0xbc, 1);
    PCDeviceSetRenderState(0x35, 1);
    PCDeviceSetRenderState(0xba, 1);
    PCDeviceSetRenderState(0x39, 0);
    PCDeviceSetRenderState(0x3a, 0);
    PCDeviceSetRenderState(0x3b, 0);
    break;
  case 4:
    PCDeviceSetRenderState(0x16, 2);
    PCDeviceSetRenderState(0x34, 1);
    PCDeviceSetRenderState(0xb9, 0);
    PCDeviceSetRenderState(0x38, 6);
    PCDeviceSetRenderState(0x36, 6);
    PCDeviceSetRenderState(0x37, 1);
    PCDeviceSetRenderState(0x35, 1);
    PCDeviceSetRenderState(0x39, 0);
    PCDeviceSetRenderState(0x3a, 0);
    PCDeviceSetRenderState(0x3b, 0);
    break;
  case 5:
    PCDeviceSetRenderState(0x16, 3);
    PCDeviceSetRenderState(0x34, 1);
    PCDeviceSetRenderState(0xb9, 0);
    PCDeviceSetRenderState(0x38, 6);
    PCDeviceSetRenderState(0x36, 6);
    PCDeviceSetRenderState(0x37, 1);
    PCDeviceSetRenderState(0x35, 1);
    PCDeviceSetRenderState(0x39, 0);
    PCDeviceSetRenderState(0x3a, 0);
    PCDeviceSetRenderState(0x3b, 0);
    break;
  case 6:
    PCDeviceSetRenderState(0x16, 2);
    PCDeviceSetRenderState(0xb9, 0);
    PCDeviceSetRenderState(7, 0);
    PCDeviceSetRenderState(0x38, 6);
    PCDeviceSetRenderState(0x36, 1);
    PCDeviceSetRenderState(0x37, 3);
    PCDeviceSetRenderState(0x35, 1);
    PCDeviceSetRenderState(0x39, 0);
    PCDeviceSetRenderState(0x3a, 0);
    PCDeviceSetRenderState(0x3b, 0);
    break;
  case 7:
    PCDeviceSetRenderState(0x34, 1);
    PCDeviceSetRenderState(0xb9, 0);
    PCDeviceSetRenderState(7, 0);
    PCDeviceSetRenderState(0x38, 3);
    PCDeviceSetRenderState(0x36, 1);
    PCDeviceSetRenderState(0x37, 2);
    PCDeviceSetRenderState(0x35, 2);
    PCDeviceSetRenderState(0x39, 0);
    PCDeviceSetRenderState(0x3a, 0xff);
    PCDeviceSetRenderState(0x3b, 0xff);
    break;
  }
}

// from saga-pc nu2api/nu3d_pc_includes.cpp
static void Unk_006fe2a0(i32 mode) {
  g_unk009a0a7c = mode;
  switch (mode) {
  case 0:
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0xe, 1);
    PCDeviceSetRenderState(0x17, 4);
    break;
  case 1:
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0xe, 0);
    PCDeviceSetRenderState(0x17, 4);
    break;
  case 2:
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0xe, 1);
    PCDeviceSetRenderState(0x17, 8);
    break;
  case 3:
    PCDeviceSetRenderState(7, 0);
    break;
  }
}

extern u8 PCDeviceStateCacheEnabled;

static void Unk_006fe330(i32 mode, u32 value) {
  if (PCDeviceStateCacheEnabled && g_unk009d5978.state_key == mode &&
      mode != 0xa) {
    return;
  }
  PCDeviceSetRenderState(0xce, 0);
  switch (mode) {
  case 0:
  case 0xf:
    PCDeviceSetRenderState(0x1b, 0);
    break;
  case 1:
    PCDeviceSetRenderState(0x1b, 1);
    PCDeviceSetRenderState(0xab, 1);
    PCDeviceSetRenderState(0x13, 5);
    PCDeviceSetRenderState(0x14, 6);
    break;
  case 2:
    PCDeviceSetRenderState(0x1b, 1);
    PCDeviceSetRenderState(0xab, 1);
    PCDeviceSetRenderState(0x13, 5);
    PCDeviceSetRenderState(0x14, 2);
    break;
  case 3:
    PCDeviceSetRenderState(0x1b, 1);
    PCDeviceSetRenderState(0xab, 3);
    PCDeviceSetRenderState(0x13, 5);
    PCDeviceSetRenderState(0x14, 2);
    break;
  case 0xa:
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(0xf, 1);
    PCDeviceSetRenderState(0x18, value);
    PCDeviceSetRenderState(0x19, 7);
    break;
  }
  g_unk009d5978.state_key = mode;
}

void Unk_006fe450(void) {}

void Unk_006fe460(void) {}

static __declspec(noinline) void Unk_006fe470(i32 mode) {
  switch (mode) {
  case 2:
    PCDeviceSetRenderState(0x16, 1);
    break;
  case 1:
    PCDeviceSetRenderState(0x16, 2);
    break;
  case 0:
    PCDeviceSetRenderState(0x16, 3);
    break;
  }
}

i32 Unk_006e5e80(void);

struct Unk_006fe4b0_s {
  i32 Call(i32 a, i32 b, i32 c);
};

i32 Unk_006fe4b0_s::Call(i32 a, i32 b, i32 c) {
  return ((i32 (*)(Unk_006fe4b0_s *, i32, i32, i32))Unk_006e5e80)(this, a, b,
                                                                  c);
}

static void Unk_006fe4d0(u32 reg, const f32 *data, i32 floats) {
  PCDeviceSetVertexShaderConstantsF(reg, data, (floats + 3) / 4);
}

static void Unk_006fe4f0(u32 reg, const f32 *data, i32 floats) {
  PCDeviceSetPixelShaderConstantsF(reg, data, (floats + 3) / 4);
}

static void Nu3dSetShaders(Unk006fe510Shaders *shaders) {
  if (shaders != 0) {
    if (g_nutex_029dbbec != shaders->vertex) {
      PCDeviceSetVertexShader(shaders->vertex);
      g_nutex_029dbbec = shaders->vertex;
    }
    if (g_nutex_029dbbf0 != shaders->pixel) {
      PCDeviceSetPixelShader(shaders->pixel);
      g_nutex_029dbbf0 = shaders->pixel;
    }
  } else {
    PCDeviceSetVertexShader(0);
    PCDeviceSetPixelShader(0);
    g_nutex_029dbbec = 0;
    g_nutex_029dbbf0 = 0;
  }
}

void Unk_006fe580(void) {
  g_nutex_029dbbec = 0;
  g_nutex_029dbbf0 = 0;
}

nueffecttex_s *Unk_006fe590(void) { return (nueffecttex_s *)g_unk029dbc0c; }

NuPostFilter::NuPostFilter() {}

void NuMainFilterGen::initTextureResources(i32 width, i32 height) {
  texture64_size = 0x200;
  texture64_levels = 4;
  blur_texture = NuEffectTexCreate2D(0x200, 0x200, 2, 0x21, 2);
  downsample_lod = 0;
  i32 w = width, h = height;
  for (i32 i = 0; i < 3; ++i) {
    if (w < 128 || h < 128)
      break;
    ++downsample_lod;
    w /= 2;
    h /= 2;
  }
  downsample_texture = NuEffectTexCreate2D(w, h, 1, 0x21, 2);
  texture64 = NuEffectTexCreate2D(texture64_size, texture64_size,
                                  texture64_levels, 0x21, 2);
  texture64_levels = NuEffectTexGetLevels(texture64);
  if (downsample_lod >= texture64_levels)
    downsample_lod = texture64_levels - 1;
  if (height < 704) {
    dof_blur -= 1.0f;
    blur_radius -= 0.85f;
    blur_gain -= 0.5f;
  }
}

void NuMainFilterGen::destroyTextureResources() {
  NuEffectTexDestroy(blur_texture);
  NuEffectTexDestroy(downsample_texture);
  NuEffectTexDestroy(texture64);
}

void NuMainFilterGen::reset() {
  enabled = false;
  u54 = 0;
  motion_blur_enabled = false;
  active_filter_count = 0;
}

extern f32 g_unk009a6620[4];

void NuMainFilterGen::preprocessBlurTextures(nueffecttex_s *color,
                                             UnkRenderTexFilter *normal) {
  if (*(u8 *)&u54 != 0 || *((u8 *)&u54 + 1) != 0) {
    if (normal == 0 || *((u8 *)&u54 + 1) == 0) {
      NuPostFilter::copy(
          texture64, 0, color, 0,
          (nushaderprogram_s *)(Unk006fe510Shaders *)g_unk029f2e2c, 0);
    } else {
      PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)normal, 2, 2, 0);
      PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)normal, 2, 2);
      NuPostFilter::copy(texture64, 0, color, 0, program48,
                         (nueffecttex_s *)g_unk029dbc0c);
    }
    i32 levels;
    if (*(u8 *)&u54 != 0)
      levels = texture64_levels - 1;
    else
      levels = downsample_lod;
    NuPostFilter::blur7x7(texture64, 0, texture64, 1, 1, levels, true, 1.0f,
                          g_unk029f2e48);
    if (*((u8 *)&u54 + 1) != 0) {
      f32 threshold[4];
      threshold[0] = bloom->threshold < 0.0f
                         ? 0.0f
                         : (bloom->threshold > 1.0f ? 1.0f : bloom->threshold);
      threshold[1] = 0.0f;
      threshold[2] = 0.0f;
      threshold[3] = 0.0f;
      Nu3dSetShaders(program50);
      PCDeviceSetVertexShaderConstantsF(0xae, threshold, 1);
      PCDeviceSetVertexShaderConstantsF(0xaf, g_unk009a6620, 1);
      NuPostFilter::copy(downsample_texture, 0, texture64, downsample_lod,
                         (nushaderprogram_s *)program50, 0);
      if (bloom->iterations >= 1.0f) {
        NuPostFilter::blur7x7(downsample_texture, 0, downsample_texture, 0,
                              (i32)bloom->iterations, 1, false, 1.0f,
                              g_unk029f2e48);
      }
    }
  }
}

extern f32 g_unk009a6630;

// from saga-pc nu2api/nu3d_includes.cpp
void NuMainFilterGen::preprocessDofMotionBlur(UnkGraphicsRenderTexture *depth) {
  Unk006fe510Shaders *shaders;
  if (*(u8 *)&u54 != 0) {
    if (dof_bias == 1) {
      shaders = motion_blur_enabled ? programs[3] : programs[2];
    } else {
      shaders =
          motion_blur_enabled ? programs[1] : (Unk006fe510Shaders *)program;
    }
  } else {
    shaders = programs[0];
  }
  Nu3dSetShaders(shaders);
  if (*(u8 *)&u54 != 0) {
    f32 fov;
    f32 aspect;
    f32 near_z;
    f32 far_z;
    NuMtxGetPerspectiveD3D(&g_unk029955b0, &fov, &aspect, &near_z, &far_z);
    f32 projection_scale = far_z / (far_z - near_z);
    f32 product = dof_strength * dof_near * dof_far;
    f32 denominator = near_z * projection_scale * (dof_far - dof_near);
    f32 values[4];
    values[0] = product / denominator;
    values[1] = dof_strength * dof_near / (dof_far - dof_near) -
                projection_scale * product / denominator;
    values[2] = dof_blur;
    values[3] = 0.0f;
    PCDeviceSetVertexShaderConstantsF(0x83, values, 1);
  }
  if (motion_blur_enabled) {
    NUMTX bias = {0.5f, 0.0f, 0.0f, 0.0f, 0.0f, -0.5f, 0.0f, 0.0f,
                  0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.5f,  0.0f, 1.0f};
    NUMTX inverse_bias;
    NUMTX inverse_previous;
    NUMTX transform;
    NuMtxInvH(&inverse_bias, &bias);
    NuMtxInvH(&inverse_previous, &motion_previous);
    NuMtxMulH(&transform, &inverse_bias, &inverse_previous);
    NuMtxMulH(&transform, &transform, &motion_current);
    NuMtxMulH(&transform, &transform, &bias);
    NuMtxTranspose(&transform, &transform);
    PCDeviceSetPixelShaderConstantsF(0x84, (f32 *)&transform, 4);
  }
  if (*(u8 *)&u54 != 0 || motion_blur_enabled) {
    PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)depth, 1, 1, 0);
    Nu3dIncludesBindEffectTexture(depth, 2);
    FUN_006f4a50((struct Unk006f4a50Tex *)blur_texture, 0, (u32)0);
    FUN_006e8470();
    PCGraphicsBindEffectTexture(0, 2);
    if (dof_mode > 0) {
      NuPostFilter::blur7x7(blur_texture, 0, blur_texture, 1, dof_mode, 1, true,
                            g_unk009a6630, program44);
    }
  }
}

struct PC_POST_BUFFER_PROXY {
  i32 unk00;
  i32 kind;
  u8 enabled;
  u8 resolved;
  void Resolve();
  void SetProxy(i32 a, i32 b, u8 c, u8 d);
};

void Unk_006e5f30(i32, u8);

struct Unk_006feb50_s {
  u8 unk_00[0x9];
  u8 value; // 0x9
  u8 Get();
};

void PC_POST_BUFFER_PROXY::SetProxy(i32 a, i32 b, u8 c, u8 d) {
  unk00 = a;
  kind = b;
  enabled = c;
  resolved = d;
}

u8 Unk_006feb50_s::Get() { return value; }

void PC_POST_BUFFER_PROXY::Resolve() {
  Unk_006e5f30(kind, enabled);
  resolved = 1;
}

struct Unk_006feb80_s {
  i32 value; // 0x0
  i32 Get();
};

i32 Unk_006feb80_s::Get() { return value; }

struct Unk_006feb90_s {
  u8 unk_00[0x4];
  u8 value; // 0x4
  void Set(u8 v);
};

void Unk_006feb90_s::Set(u8 v) { value = v; }

struct NuMotionFilterGen_febd0 {
  u8 unk_00[0x30];
  NUMTX previous; // 0x30
  NUMTX current;  // 0x70
  f32 scale;      // 0xb0
  f32 maximum;    // 0xb4
  f32 falloff;    // 0xb8
  void SetMotion(const NUMTX *previous, const NUMTX *current, f32 scale,
                 f32 maximum, f32 falloff);
};

// from saga-pc nu2api/nu3d_includes.cpp
void NuMotionFilterGen_febd0::SetMotion(const NUMTX *previous,
                                        const NUMTX *current, f32 scale,
                                        f32 maximum, f32 falloff) {
  this->previous = *previous;
  this->current = *current;
  this->scale = scale;
  this->maximum = maximum;
  this->falloff = falloff;
}

extern i32 PS2_REZ_W;
extern i32 PS2_REZ_H;

static __declspec(noinline) void Unk_006febf0(i32 *width, i32 *height) {
  *width = PS2_REZ_W;
  *height = PS2_REZ_H;
}

void Unk_006fec10(void) {}

NuDynamicLight::~NuDynamicLight() {}

struct NuPostFilterParams_fee10 {
  char pad0[0x160];
  f32 f160, f164, f168, f16c, f170, f174;
  char pad178[0x240 - 0x178];
  f32 f240;
  char pad244[0x250 - 0x244];
  f32 f250;
  char pad254[0x514 - 0x254];
  f32 f514;
  char pad518[0x520 - 0x518];
  f32 f520;
  f32 Get(i32 which);
};

struct Unk_006fec30_s {
  i32 value; // 0x0
  i32 Get();
};

i32 Unk_006fec30_s::Get() { return value; }

struct Unk_006fec40_s {
  u8 unk_00[0x5];
  u8 value; // 0x5
  u8 Get();
};

u8 Unk_006fec40_s::Get() { return value; }

struct Unk_006fec50_s {
  u8 unk_00[0x6];
  u8 value; // 0x6
  u8 Get();
};

u8 Unk_006fec50_s::Get() { return value; }

struct Unk_006fec60_s {
  u8 unk_00[0x10];
  i32 value; // 0x10
  i32 *Get();
};

i32 *Unk_006fec60_s::Get() { return &value; }

struct Unk_006fec70_s {
  u8 unk_00[0x20];
  i32 value; // 0x20
  i32 *Get();
};

i32 *Unk_006fec70_s::Get() { return &value; }

struct Unk_006fec80_s {
  u8 unk_00[0x30];
  f32 value; // 0x30
  f32 Get();
};

f32 Unk_006fec80_s::Get() { return value; }

struct Unk_006fec90_s {
  u8 unk_00[0x34];
  f32 value; // 0x34
  f32 Get();
};

f32 Unk_006fec90_s::Get() { return value; }

struct Unk_006feca0_s {
  u8 unk_00[0x38];
  f32 value; // 0x38
  f32 Get();
};

f32 Unk_006feca0_s::Get() { return value; }

struct Unk_006fecb0_s {
  u8 unk_00[0x3c];
  f32 value; // 0x3c
  f32 Get();
};

f32 Unk_006fecb0_s::Get() { return value; }

struct Unk_006fecc0_s {
  u8 unk_00[0x40];
  f32 value; // 0x40
  f32 Get();
};

f32 Unk_006fecc0_s::Get() { return value; }

struct Unk_006fecd0_s {
  u8 unk_00[0x44];
  i32 value; // 0x44
  i32 Get();
};

i32 Unk_006fecd0_s::Get() { return value; }

struct Unk_006fece0_s {
  u8 unk_00[0x48];
  nuvec_s value; // 0x48
  nuvec_s Get();
};

nuvec_s Unk_006fece0_s::Get() { return value; }

struct Unk_006fed00_s {
  u8 unk_00[0x54];
  f32 value; // 0x54
  f32 Get();
};

f32 Unk_006fed00_s::Get() { return value; }

struct Unk_006fed10_s {
  u8 unk_00[0x58];
  f32 value; // 0x58
  f32 Get();
};

f32 Unk_006fed10_s::Get() { return value; }

struct Unk_006fed20_s {
  u8 unk_00[0x5c];
  f32 value; // 0x5c
  f32 Get();
};

f32 Unk_006fed20_s::Get() { return value; }

struct Unk_006fed30_elem {
  u8 unk_00[0x2d0];
};

struct Unk_006fed30_s {
  u8 unk_00[0x180];
  Unk_006fed30_elem elems[1]; // 0x180
  Unk_006fed30_elem *Get(i32 index);
};

Unk_006fed30_elem *Unk_006fed30_s::Get(i32 index) { return &elems[index]; }

struct Unk_006fed50_elem {
  u8 unk_00[0x284];
  i32 normal; // 0x284
  i32 marked; // 0x288
  u8 unk_28c[0x2d0 - 0x28c];
};

struct Unk_006fed50_obj {
  u8 unk_00[0x268];
  u8 count : 4; // 0x268
};

struct Unk_006fed50_s {
  u8 unk_00[0x180];
  Unk_006fed50_elem elems[1]; // 0x180
  i32 Get(i32 index, Unk_006fed50_obj *obj);
};

i32 Unk_006fed50_s::Get(i32 index, Unk_006fed50_obj *obj) {
  if (obj->count > 0) {
    return elems[index].marked;
  }
  return elems[index].normal;
}

struct Unk_006fed90_s {
  u8 unk_00[0x1260];
  i32 value; // 0x1260
  i32 Get();
};

i32 Unk_006fed90_s::Get() { return value; }

struct Unk_006feda0_s {
  Unk_006feda0_s *Get();
};

Unk_006feda0_s *Unk_006feda0_s::Get() { return this; }

struct Unk_006fedb0_s {
  u8 unk_00[0x1264];
  i32 value; // 0x1264
  i32 *Get();
};

i32 *Unk_006fedb0_s::Get() { return &value; }

struct Unk_006fedc0_s {
  u8 unk_00[0xe0];
  i32 value; // 0xe0
  i32 *Get();
};

i32 *Unk_006fedc0_s::Get() { return &value; }

struct Unk_006fedd0_s {
  u8 unk_00[0x120];
  i32 value; // 0x120
  i32 *Get();
};

i32 *Unk_006fedd0_s::Get() { return &value; }

f32 NuPostFilterParams_fee10::Get(i32 which) {
  switch (which) {
  case 0:
    return f160;
  case 1:
    return f164;
  case 2:
    return f168;
  case 3:
    return f16c;
  case 6:
  case 7:
    return f250;
  case 8:
    return f520;
  case 9:
  case 10:
  case 11:
  case 15:
  case 16:
    return f514;
  case 12:
  case 13:
  case 14:
  case 17:
  case 18:
    return f240;
  case 19:
    return f170;
  case 20:
    return f174;
  }
  return 0.0f;
}

struct Unk_006feea0_s {
  i32 value; // 0x0
  void Set(i32 which, i32 v);
  // Parameter 5 has a setter with nothing to do on PC.
  void SetUnused(i32 v) {}
  i32 Get(i32 which);
  i32 GetUnused() { return 0; }
};

void Unk_006feea0_s::Set(i32 which, i32 v) {
  switch (which) {
  case 4:
    value = v;
    break;
  case 5:
    SetUnused(v);
    break;
  }
}

i32 Unk_006feea0_s::Get(i32 which) {
  switch (which) {
  case 4:
    return value;
  case 5:
    return GetUnused();
  }
  return 0;
}

void __stdcall Unk_006feee0(i32 a, i32 b) {}

struct Unk_006feef0_s {
  u8 unk_00[0x12e0];
  i32 value; // 0x12e0
  i32 Get();
};

i32 Unk_006feef0_s::Get() { return value; }

struct Unk_006fef00_s {
  u8 unk_00[0x12e0];
  i32 value; // 0x12e0
  void Set(i32 v);
};

void Unk_006fef00_s::Set(i32 v) { value = v; }

struct Unk_006fef10_s {
  u8 unk_00[0x12e4];
  i32 value; // 0x12e4
  void Set(i32 v);
};

void Unk_006fef10_s::Set(i32 v) { value = v; }

struct Unk_006fef20_s {
  u8 unk_00[0x12e4];
  i32 value; // 0x12e4
  i32 Get();
};

i32 Unk_006fef20_s::Get() { return value; }

struct Unk_006fef30_s {
  u8 unk_00[0x4];
  u8 value; // 0x4
  void Set(u8 v);
};

void Unk_006fef30_s::Set(u8 v) { value = v; }

struct Unk_006fef40_s {
  u8 unk_00[0x50];
  i32 value; // 0x50
  i32 Get();
};

i32 Unk_006fef40_s::Get() { return value; }

struct Unk_006fef50_s {
  u8 unk_00[0x4c];
  i32 value; // 0x4c
  i32 Get();
};

i32 Unk_006fef50_s::Get() { return value; }

struct Unk_006fef60_params {
  i32 v[7];
};

struct Unk_006fef60_s {
  u8 unk_00[0x38];
  Unk_006fef60_params params; // 0x38
  void Set(const Unk_006fef60_params *p);
};

void Unk_006fef60_s::Set(const Unk_006fef60_params *p) { params = *p; }

extern Unk006fe510Shaders *g_unk029f2e90;

i32 Unk_006fef80(void) { return (i32)g_unk029f2e90; }

extern Unk006fe510Shaders *g_unk029f2e94;

i32 Unk_006fef90(void) { return (i32)g_unk029f2e94; }

struct Unk_006fefa0_s {
  u8 unk_00[0x24];
  i32 value; // 0x24
  void Set();
};

void Unk_006fefa0_s::Set() { value = 0; }

struct Unk_006fefb0_s {
  u8 unk_00[0x4];
  u8 value; // 0x4
  void Set(u8 v);
};

void Unk_006fefb0_s::Set(u8 v) { value = v; }

struct Unk_006fefc0_s {
  u8 unk_00[0x10];
  i32 current;  // 0x10
  f32 minimum;  // 0x14
  f32 maximum;  // 0x18
  i32 step;     // 0x1c
  i32 original; // 0x20
  void Init(i32 value, f32 low, f32 high, i32 count);
};

void Unk_006fefc0_s::Init(i32 value, f32 low, f32 high, i32 count) {
  maximum = high;
  minimum = low;
  current = value;
  step = count < 1 ? 1 : count;
  original = value;
}

struct Unk_006feff0_s {
  u8 unk_00[0x4];
  u8 value; // 0x4
  void Set(u8 v);
};

void Unk_006feff0_s::Set(u8 v) { value = v; }

struct Unk_006ff000_s {
  u8 unk_00[0x18];
  i32 value; // 0x18
  void Set(i32 v);
};

void Unk_006ff000_s::Set(i32 v) { value = v; }

struct Unk_006ff010_s {
  u8 unk_00[0x14];
  u8 value; // 0x14
  void Set(u8 v);
};

void Unk_006ff010_s::Set(u8 v) { value = v; }

struct Unk_006ff020_s {
  u8 unk_00[0x14];
  u8 value; // 0x14
  u8 Get();
};

u8 Unk_006ff020_s::Get() { return value; }

struct Unk_006ff030_s {
  u8 unk_00[0x4];
  u8 value; // 0x4
  void Set(u8 v);
};

void Unk_006ff030_s::Set(u8 v) { value = v; }

struct Unk_006ff040_s {
  u8 unk_00[0xc];
  i32 value; // 0xc
  void Set(i32 v);
};

void Unk_006ff040_s::Set(i32 v) { value = v; }

struct Unk_006ff050_s {
  u8 unk_00[0x4];
  u8 value; // 0x4
  void Set(u8 v);
};

void Unk_006ff050_s::Set(u8 v) { value = v; }

struct Unk_006ff060_s {
  u8 unk_00[0x4];
  u8 value; // 0x4
  void Set(u8 v);
};

void Unk_006ff060_s::Set(u8 v) { value = v; }

struct Unk_006ff070_s {
  u8 unk_00[0x10];
  i32 value; // 0x10
  void Set(i32 v);
};

void Unk_006ff070_s::Set(i32 v) { value = v; }

// NuPostFilterGen's destructor body, as emitted for five filters' destructors.

struct NuFramebuffer;

struct NuProxyAttachment {
  UnkGraphicsRenderTexture *texture; // 0x00
  i32 kind;                          // 0x04
  bool enabled;                      // 0x08
  bool resolved;                     // 0x09
};

struct NuMotionFilterGen : NuPostFilterGen {
  NuMotionFilterGen();
  // The destructor is implicit: a written one stores the class's own vtable
  // pointer, which the original does not.
  virtual void initResources();
  virtual void destroyResources();
  virtual void render();

  NuDataPort<NuFramebuffer *> out_framebuffer;     // 0x08
  NuDataPort<NuProxyAttachment *> color_buffer;    // 0x10
  NuDataPort<NuProxyAttachment *> velocity_buffer; // 0x18
  NuDataPort<NuProxyAttachment *> depth_buffer;    // 0x20
  Unk006fe510Shaders *programs[1];                 // 0x28
  u8 pad2c[0xb0 - 0x2c];
  f32 scale;   // 0xb0
  f32 maximum; // 0xb4
  f32 falloff; // 0xb8
};

NuMotionFilterGen::NuMotionFilterGen()
    : scale(0.0f), maximum(0.0f), falloff(1.0f) {}

NuDataPortManager g_unk029f72f0; // the data port manager

void NuMotionFilterGen::initResources() {
  out_framebuffer.registerData("postEffect.outFramebuffer", 0, g_unk029f72f0);
  color_buffer.registerData("postEffect.colorBuffer", 0, g_unk029f72f0);
  velocity_buffer.registerData("postEffect.velocityBuffer", 0, g_unk029f72f0);
  depth_buffer.registerData("postEffect.depthBuffer", 0, g_unk029f72f0);
}

void NuMotionFilterGen::destroyResources() {
  out_framebuffer.unregister();
  color_buffer.unregister();
  velocity_buffer.unregister();
  depth_buffer.unregister();
}

f32 NuPowCached(f32 x, f32 y);

void Unk_006e5f90(void *p);
f32 g_unk009a67a0 = 0.5f;

// from saga-pc nu2api/nu3d_includes.cpp (NuMotionFilterGen::render)
void NuMotionFilterGen::render() {
  NuFramebuffer *output = out_framebuffer.getData();
  NuProxyAttachment *color = color_buffer.getData();
  NuProxyAttachment *velocity = velocity_buffer.getData();
  if (!color->resolved) {
    Unk_006e5f30(color->kind, color->enabled);
    color->resolved = true;
  }
  if (!velocity->resolved) {
    Unk_006e5f30(velocity->kind, velocity->enabled);
    velocity->resolved = true;
  }
  UnkGraphicsRenderTexture *color_texture = color->texture;
  UnkGraphicsRenderTexture *velocity_texture = velocity->texture;
  UnkGraphicsRenderTexture *destination =
      ((UnkGraphicsRenderTexture * (*)(NuFramebuffer *, i32, i32, i32))
           Unk_006e5e80)(output, 0, 0, 0);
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
  params[1] = g_unk009a67a0;
  params[3] = params[2] = 0.0f;
  PCDeviceSetPixelShaderConstantsF(0x8a, params, 1);
  PCDeviceSetPixelShaderConstantsF(0x8b, &weights[0][0], 7);
  PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)color_texture, 2, 2,
                                         2);
  PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)color_texture, 2, 2);
  Nu3dIncludesBindEffectTexture(color_texture, 0);
  PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)velocity_texture, 2,
                                         2, 0);
  PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)velocity_texture, 2, 2);
  Nu3dIncludesBindEffectTexture(velocity_texture, 2);
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  ((void (*)(NuFramebuffer *))Unk_006e5f90)(output);
  FUN_006e8470();
  color->texture = destination;
  color->kind = 4;
  color->enabled = true;
  color->resolved = false;
  color_buffer.setData(color);
}
#include "../numath/nuplane.h"
#include "nuspecial.h"

// LB1 layout, from tools/disasm.py of 0x705590: groups start at 0x180, stride
// 0x2d0.
struct PcFrustumGroup07055c0 {
  u8 unknown_0000[0x180];
  NUPLANE planes[12]; // 0x180
  i32 plane_count;    // 0x240
  u8 unknown_0244[0x8c];
};
class PCFrustumClipSet {
public:
  u8 unknown_0000[0x180];
  PcFrustumGroup07055c0 first_group; // 0x180
  i32 TestBoxes(const NUVEC *, const NUVEC *);
  bool TestBox(const NUVEC *minimum, const NUVEC *maximum, i32 group_index);
  i32 TestSpecial(nuhspecial_s *special, NUMTX *matrix);
  bool TestCenterExtent(const NUVEC *center, const NUVEC *extent,
                        i32 group_index);
  i32 TestCenterExtentBoxes(const NUVEC *center, const NUVEC *extent);
  bool Unk_007292c0(const NUVEC *center, const NUVEC *extent);
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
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

bool PCFrustumClipSet::Unk_007292c0(const NUVEC *center, const NUVEC *extent) {
  return TestCenterExtent(center, extent, *(i32 *)((u8 *)this + 0x12e8));
}
#include "nuhgobj_unk.h"
#include "nustaticpool_unk.h"
#include "shader_alloc_unk.h"

typedef void (*Unk0072cfb0RootFn)(NUMTX *matrix, void *data, NUVEC *values,
                                  NUVEC *out, NUVEC *translation, f32 blend);

void FUN_0072cfb0(ANI3_BUFFER *buffer, NUHGOBJ_EVAL *object, NUMTX *matrices,
                  Unk0072cfb0RootFn root_fn, NUVEC *root_translation,
                  void *root_data);
void FUN_0072cfb0(ANI3_BUFFER *buf, NUHGOBJ_EVAL *obj, numtx_s *a,
                  void (*b)(numtx_s *, void *, nuvec_s *, nuvec_s *, nuvec_s *,
                            float),
                  nuvec_s *v, void *c);
void FUN_006f6f20(u32 a, u32 b);
void InitPostFilterPrograms(u32 *a, i32 b, u32 w, u32 h);

struct PC_EFFECT_SURFACE {
  char pad[0x1c];
  PC_EFFECT_SURFACE();
  ~PC_EFFECT_SURFACE();
};

struct NuEdgeAAFilter : NuEdgeAAFilterGen {
  virtual void initResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();

  PC_EFFECT_SURFACE attachment; // 0x0c
};

struct NuMainFilter : NuPostFilterGen {
  NuMainFilter();
  void FUN_006e8540(i32 width, i32 height);
};

struct NuMotionAccumFilter : NuMotionAccumFilterGen {
  virtual void initResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void render();
};

// The vtable pointer is stored after the members a constructor sets, so
// those belong to the Gen class of the filter.
struct NuMotionFilter : NuMotionFilterGen {
  NuMotionFilter();
};

extern u32 NuPostEffectInitialisedFlags;
struct NuProcessColourFilter : NuPostFilterGen {
  NuProcessColourFilter();
  void FUN_006e8cb0(i32 width, i32 height);
};

// The post filter set-up: each filter is bump-allocated from the permanent
// buffer (16-byte aligned) and constructed in place.
struct NuSSAOFilter : NuPostFilterGen {
  NuSSAOFilter();
};

extern char g_unk029ecfa0[0x800];
VirtualStackAllocator g_unk029f3648(g_unk029ecfa0, sizeof(g_unk029ecfa0));

#define PFPTR (*(u32 *)&g_unk029f3648.cursor)
#define PFALIGN (PFPTR = (PFPTR + 15) & ~15u)
extern void Unk_006e4760(i32 a, i32 b);
extern i32 Unk_006e4770(void);
extern u32 g_unk029de984;

#pragma inline_depth(0)
inline void *operator new(size_t, void *p) { return p; }
#pragma inline_depth()

void FUN_00738690(u32 flags, u32 *time, i32 arg2) {
  u32 w = PS2_REZ_W;
  u32 h = PS2_REZ_H;
  NuPostEffectInitialisedFlags = flags;
  if (flags & 0xc) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0x168;
    NuPostFilterGen *r = m ? new (m) NuMainFilter() : 0;
    (*(NuPostFilterGen **)&g_filterParams) = r;
  }
  if (flags & 0x10) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0xbc;
    NuPostFilterGen *r = m ? new (m) NuMotionFilter() : 0;
    (*(NuPostFilterGen **)&g_unk029f2e0c) = r;
    g_unk029f2e28 |= 0x20;
  }
  if (flags & 0x40) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0xb0;
    NuPostFilterGen *r = m ? new (m) NuMotionAccumFilter() : 0;
    (*(NuPostFilterGen **)&g_v6ff5d0B) = r;
  }
  if (flags & 0x80) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0x20;
    NuPostFilterGen *r = m ? new (m) NuSpeedBlurFilter() : 0;
    (*(NuPostFilterGen **)&g_unk029f2e14) = r;
  }
  if (flags & 0x200) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0x1c;
    NuPostFilterGen *r = m ? new (m) NuProcessColourFilter() : 0;
    (*(NuPostFilterGen **)&g_unk029f2e18) = r;
  }
  if (flags & 0x400) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0x218;
    NuPostFilterGen *r = m ? new (m) NuSSAOFilter() : 0;
    (*(NuPostFilterGen **)&g_unk029f2e1c) = r;
  }
  if (flags & 0x100) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0x28;
    NuPostFilterGen *r = m ? new (m) NuEdgeAAFilter() : 0;
    (*(NuPostFilterGen **)&g_unk029f2e20) = r;
  }
  if (flags & 0x20) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0x54;
    NuPostFilterGen *r = m ? new (m) NuDeferredFilter() : 0;
    (*(NuPostFilterGen **)&g_unk029f2e08) = r;
    g_unk029f2e28 |= 0x10;
  }
  PFALIGN;
  void *m = (void *)PFPTR;
  PFPTR += 0x10;
  NuPostFilterGen *r = m ? new (m) NuCopyFilter() : 0;
  (*(NuPostFilterGen **)&g_unk029f2e24) = r;
  g_unk029de984 = *time;
  Unk_006e4760((i32)time, arg2);
  FUN_006f6f20(w, h);
  if (flags & 0xc) {
    (*(NuPostFilterGen **)&g_filterParams)->initTextureResources(w, h);
  }
  if (flags & 0x10) {
    (*(NuPostFilterGen **)&g_unk029f2e0c)->initTextureResources(w, h);
  }
  if (flags & 0x40) {
    (*(NuPostFilterGen **)&g_v6ff5d0B)->initTextureResources(w, h);
  }
  if (flags & 0x80) {
    (*(NuPostFilterGen **)&g_unk029f2e14)->initTextureResources(w, h);
  }
  if (flags & 0x200) {
    (*(NuPostFilterGen **)&g_unk029f2e18)->initTextureResources(w, h);
  }
  if (flags & 0x400) {
    (*(NuPostFilterGen **)&g_unk029f2e1c)->initTextureResources(w, h);
  }
  if (flags & 0x100) {
    (*(NuPostFilterGen **)&g_unk029f2e20)->initTextureResources(w, h);
  }
  if (flags & 0x20) {
    (*(NuPostFilterGen **)&g_unk029f2e08)->initTextureResources(w, h);
  }
  (*(NuPostFilterGen **)&g_unk029f2e24)->initTextureResources(w, h);
  Unk_006e4770();
  u32 now = *time;
  g_unk029f1d98 = now;
  now -= g_unk029de984;
  NuDebugUnk006fcea0((f32)now * 9.5367431640625e-07);
  InitPostFilterPrograms(time, arg2, w, h);
  if (flags & 0xc) {
    (*(NuPostFilterGen **)&g_filterParams)->initResources();
  }
  if (flags & 0x10) {
    (*(NuPostFilterGen **)&g_unk029f2e0c)->initResources();
  }
  if (flags & 0x40) {
    (*(NuPostFilterGen **)&g_v6ff5d0B)->initResources();
  }
  if (flags & 0x80) {
    (*(NuPostFilterGen **)&g_unk029f2e14)->initResources();
  }
  if (flags & 0x200) {
    (*(NuPostFilterGen **)&g_unk029f2e18)->initResources();
  }
  if (flags & 0x400) {
    (*(NuPostFilterGen **)&g_unk029f2e1c)->initResources();
  }
  if (flags & 0x100) {
    (*(NuPostFilterGen **)&g_unk029f2e20)->initResources();
  }
  if (flags & 0x20) {
    (*(NuPostFilterGen **)&g_unk029f2e08)->initResources();
  }
  (*(NuPostFilterGen **)&g_unk029f2e24)->initResources();
  NuPostEffectsRan = 0;
  NuPostLastFrameEffect = 0;
}

__forceinline NuMotionFilter::NuMotionFilter() {}

void __fastcall Unk_006ff0a0(NuPostFilterGen *self) {
  if (0) {
    // Something in this object calls these and the call is optimised out: the
    // original has a copy of each. Which function it is isn't known.
    Unk_006fce40(0, 0);
    Unk_006fceb0(0, 0, 0, 0);
    Nu3dIncludesMtxGetPerspective(0, 0, 0, 0, 0);
    Unk_006fd2b0(0);
    Unk_006fd2e0(0, 0);
    AnimQuatAlign(0, 0);
    AnimQuatLerp(0, 0, 0, 0);
    VuVecNormaliseSse(0, 0);
    NuVec4AbsPrivate(0, 0);
    Unk_006fd8c0(0, 0, 0);
    Unk_006fd920(0, 0, 0, 0);
    Nu3dIncludesVecNeg(0, 0);
    Unk_006fdda0(0, 0);
    FUN_006fde90(0);
    Unk_006fded0(0);
    Unk_006fdf00(0);
    Unk_006fe000(0);
    Unk_006fe2a0(0);
    Unk_006fe330(0, 0);
    Unk_006fe470(0);
    Unk_006fe4d0(0, 0, 0);
    Unk_006fe4f0(0, 0, 0);
    NuACos(0);
    NuVecZeroInline(0);
    NuVecDotInline(0, 0);
    NuVecMagSqrInline(0);
    NuVec4NormInline(0, 0);
    NuVecCrossInline(0, 0, 0);
    NuVecMinInline(0, 0, 0);
    NuVecMaxInline(0, 0, 0);
    NuVecMtxTransformInline(0, 0, 0);
    NuVec4ZeroW1Inline(0);
    NuPrimPushCoordSystemInline(0);
    NuPrimPopCoordSystemInline();
    Unk_006febf0(0, 0);
  }
  self->NuPostFilterGen::~NuPostFilterGen();
}

void __fastcall Unk_006ff0b0(NuPostFilterGen *self) {
  self->NuPostFilterGen::~NuPostFilterGen();
}

void __fastcall Unk_006ff0c0(NuPostFilterGen *self) {
  self->NuPostFilterGen::~NuPostFilterGen();
}

void __fastcall Unk_006ff0d0(NuPostFilterGen *self) {
  self->NuPostFilterGen::~NuPostFilterGen();
}
#include "nuhgobj_unk.h"
#include "nustaticpool_unk.h"
#include "shader_alloc_unk.h"

void FUN_006ff0e0(void) {
  if ((NuPostFilterGen *)g_v6ff5d0B) {
    *(i32 *)((u8 *)(NuPostFilterGen *)g_v6ff5d0B + 0x24) = 0;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
void NuPostEffectReset(void) {
  NuPostEffectsRan = 0;
  NuPostLastFrameEffect = 0;
}

void NuPostFiltersResetAll(void) {
  if (g_unk029f2e08) {
    g_unk029f2e08->resetAll();
  }
  if ((NuPostFilterGen *)g_filterParams) {
    ((NuPostFilterGen *)g_filterParams)->resetAll();
  }
  if (g_unk029f2e0c) {
    g_unk029f2e0c->resetAll();
  }
  if ((NuPostFilterGen *)g_v6ff5d0B) {
    ((NuPostFilterGen *)g_v6ff5d0B)->resetAll();
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
i32 NuPostEffectIsInitialised(u32 mask) {
  return (NuPostEffectInitialisedFlags & mask) != 0;
}

struct Blk28 {
  i32 d[7];
};

struct FilterParamsSrc {
  char pad0[4];
  f32 a, b, c;
  u32 d, e;
};
struct FilterParamsDst {
  char pad0[0x80];
  f32 a, b, c;
  f32 pad1;
  u32 d, e;
};

struct Unk006ff790Filter18 : NuPostFilterGen {
  u8 pad08[0x14 - 0x8];
  u8 f14; // 0x14
};

static __inline void Mark6ff170(char *base, char *b) {
  if (*b == 0) {
    *(i32 *)(base + 0x58) += 1;
    *b = 1;
  }
}

void FUN_006ff170(i32 flag) {
  if ((NuPostEffectInitialisedFlags & flag) == 0) {
    return;
  }
  switch (flag) {
  case 4:
    Mark6ff170((char *)(NuPostFilterGen *)g_filterParams,
               &((char *)(NuPostFilterGen *)g_filterParams)[0x55]);
    return;
  case 8:
    Mark6ff170((char *)(NuPostFilterGen *)g_filterParams,
               &((char *)(NuPostFilterGen *)g_filterParams)[0x54]);
    return;
  case 0x20:
    g_unk029f2e08->enabled = true;
    break;
  case 0x10:
    g_unk029f2e0c->enabled = true;
    break;
  case 0x40:
    ((NuPostFilterGen *)g_v6ff5d0B)->enabled = true;
    break;
  case 0x80:
    g_unk029f2e14->enabled = true;
    break;
  case 0x100:
    g_unk029f2e20->enabled = true;
    break;
  case 0x200:
    ((Unk006ff790Filter18 *)g_unk029f2e18)->enabled = true;
    break;
  case 0x400:
    g_unk029f2e1c->enabled = true;
    break;
  }
}

static __inline void Unmark6ff260(char *base, char *b) {
  if (*b != 0) {
    *(i32 *)(base + 0x58) -= 1;
    *b = 0;
  }
}

void FUN_006ff260(i32 flag) {
  switch (flag) {
  case 4:
    Unmark6ff260((char *)(NuPostFilterGen *)g_filterParams,
                 &((char *)(NuPostFilterGen *)g_filterParams)[0x55]);
    return;
  case 8:
    Unmark6ff260((char *)(NuPostFilterGen *)g_filterParams,
                 &((char *)(NuPostFilterGen *)g_filterParams)[0x54]);
    return;
  case 0x20:
    g_unk029f2e08->enabled = false;
    break;
  case 0x10:
    g_unk029f2e0c->enabled = false;
    break;
  case 0x40:
    // the original clears the 0x10 filter here, not the 0x40 one
    g_unk029f2e0c->enabled = false;
    break;
  case 0x80:
    g_unk029f2e14->enabled = false;
    break;
  case 0x100:
    g_unk029f2e20->enabled = false;
    break;
  case 0x200:
    ((Unk006ff790Filter18 *)g_unk029f2e18)->enabled = false;
    break;
  case 0x400:
    g_unk029f2e1c->enabled = false;
    break;
  }
}

i32 FUN_006ff350(i32 flag) {
  if ((NuPostEffectInitialisedFlags & flag) == 0) {
    return 0;
  }
  switch (flag) {
  case 4:
    return ((char *)(NuPostFilterGen *)g_filterParams)[0x55] != 0;
  case 8:
    return ((char *)(NuPostFilterGen *)g_filterParams)[0x54] != 0;
  case 0x20:
    return g_unk029f2e08->isEnabled() ? 1 : 0;
  case 0x10:
    return g_unk029f2e0c->isEnabled() ? 1 : 0;
  case 1:
  case 2:
    return 1;
  case 0x40:
    return ((NuPostFilterGen *)g_v6ff5d0B)->isEnabled() ? 1 : 0;
  case 0x80:
    return g_unk029f2e14->isEnabled() ? 1 : 0;
  case 0x100:
    return g_unk029f2e20->isEnabled() ? 1 : 0;
  case 0x200:
    return ((Unk006ff790Filter18 *)g_unk029f2e18)->isEnabled() ? 1 : 0;
  case 0x400:
    return g_unk029f2e1c->isEnabled() ? 1 : 0;
  }
  return 0;
}

void FilterParamsSet(FilterParamsSrc *s) {
  FilterParamsDst *p = (FilterParamsDst *)g_filterParams;
  if (p != 0) {
    p->a = s->a;
    p->b = s->b;
    p->c = s->c;
    p->e = s->e;
    p->d = s->d;
  }
}

void Unk_006ff4d0(Blk28 *src) {
  if (g_unk029f2e08 != 0)
    *(Blk28 *)((char *)g_unk029f2e08 + 0x38) = *src;
}

i32 Unk_006ff4f0(void) {
  if (g_unk029f2e08 != 0)
    return *(i32 *)((char *)g_unk029f2e08 + 0x50);
  return 0;
}

i32 Unk_006ff500(void) {
  if (g_unk029f2e08 != 0)
    return *(i32 *)((char *)g_unk029f2e08 + 0x4c);
  return 0;
}

struct Unk_006ff510Arg {
  char pad0[0x1c];
  f32 v;
};

void Unk_006ff510(Unk_006ff510Arg *a) {
  Unk_006ff510Arg **slot =
      (Unk_006ff510Arg **)(NuPostFilterGen *)g_filterParams;
  if (slot) {
    slot += 0x7c / 4;
    *slot = a;
    if ((*slot)->v <= 1.0f) {
      (*slot)->v = 1.0f;
    }
  }
}

struct Unk_006ff540Main {
  char pad0[0x98];
  NUMTX previous; // 0x98
  NUMTX current;  // 0xd8
  f32 scale;      // 0x118
  f32 maximum;    // 0x11c
  f32 falloff;    // 0x120
};

struct Unk_006ff540Motion {
  char pad0[0x30];
  NUMTX previous; // 0x30
  NUMTX current;  // 0x70
  f32 scale;      // 0xb0
  f32 maximum;    // 0xb4
  f32 falloff;    // 0xb8
};

// from saga-pc nu2api/nu3d_includes.cpp
void Unk_006ff540(const NUMTX *previous, const NUMTX *current, f32 scale,
                  f32 maximum, f32 falloff) {
  Unk_006ff540Main *main =
      (Unk_006ff540Main *)(NuPostFilterGen *)g_filterParams;
  if (main == 0) {
    return;
  }
  main->previous = *previous;
  main->current = *current;
  main->scale = scale;
  main->maximum = maximum;
  main->falloff = falloff;
  Unk_006ff540Motion *motion = (Unk_006ff540Motion *)g_unk029f2e0c;
  motion->previous = *previous;
  motion->current = *current;
  motion->scale = scale;
  motion->maximum = maximum;
  motion->falloff = falloff;
}

struct View6ff5d0A {
  char pad0[0x124];
  i32 f124;
  f32 f128;
  f32 f12c;
  i32 f130;
};

struct View6ff5d0B {
  char pad0[0x10];
  i32 f10;
  f32 f14;
  f32 f18;
  i32 f1c;
  i32 f20;
};

void FUN_006ff5d0(i32 a, f32 b, f32 c, i32 d) {
  View6ff5d0A *p = (View6ff5d0A *)g_filterParams;
  if (p != 0) {
    p->f124 = a;
    p->f128 = b;
    p->f12c = c;
    p->f130 = d;
    if ((View6ff5d0B *)g_v6ff5d0B != 0) {
      View6ff5d0B *q = (View6ff5d0B *)g_v6ff5d0B;
      i32 *r = (i32 *)(View6ff5d0B *)g_v6ff5d0B + 0x10 / 4;
      q->f18 = c;
      q->f14 = b;
      q->f10 = a;
      if (d < 1) {
        d = 1;
      }
      q->f1c = d;
      q->f20 = *r;
    }
  }
}

void Unk_006ff630(i32 v) {
  if (g_unk029f2e14 != 0)
    *(i32 *)((char *)g_unk029f2e14 + 0x18) = v;
}

extern u32 g_unk009a08ec;
extern u32 g_unk009a08e8;

extern "C" void PCDisplayHandlerSetZModeHook(i32 mode);
void FUN_006e8380(u32 width, u32 height);

struct Unk6ff650Params {
  f32 f0, f4, f8, fc, f10, f14, f18, f1c;
  i32 f20;
};
struct Unk6ff650Obj {
  char pad0[0xc];
  void *ptr;
  char pad1[0x14 - 0x10];
  u8 flag;
};
struct Unk6ff650Dst {
  f32 f0, f4, f8, fc, f10, f14, f18, f1c;
  i32 f20;
};
extern Unk6ff650Dst g_unk02a0f9b0;

void FUN_006ff650(Unk6ff650Params *p) {
  u8 ok = 0;
  if (p->f20 != 0) {
    if (p->f0 == 1.0f && p->f4 == 1.0f && p->f8 == 1.0f && p->fc == 1.0f &&
        p->f10 == 0.5f && p->f14 == 0.5f && p->f18 == 0.5f) {
      ok = 1;
    }
  }
  Unk6ff650Obj *o = (Unk6ff650Obj *)(Unk006ff790Filter18 *)g_unk029f2e18;
  if (o != 0) {
    o->flag = ok;
    if (!ok) {
      g_unk02a0f9b0.f0 = p->f0 - 1.0;
      g_unk02a0f9b0.f4 = p->f4;
      g_unk02a0f9b0.f8 = p->f8;
      f32 v = 0.25f > p->fc ? 0.25f : p->fc;
      v = (f32)log((f64)v);
      g_unk02a0f9b0.fc = v * 0.3606737554073334 + 0.50390625;
      g_unk02a0f9b0.f10 = p->f10;
      g_unk02a0f9b0.f14 = p->f14;
      g_unk02a0f9b0.f18 = p->f18;
      g_unk02a0f9b0.f1c = p->f1c;
      g_unk02a0f9b0.f20 = p->f20;
      ((Unk6ff650Obj *)(Unk006ff790Filter18 *)g_unk029f2e18)->ptr =
          &g_unk02a0f9b0;
    }
  }
}

i32 Unk_006ff770(void) { return 0; }

i32 Unk_006ff780(void) { return 0; }

void FUN_006ff790(i32 final_pass) {
  NuPostFilterGen *active[10];
  i32 n = 0;
  i32 i;
  active[0] = 0;
  if (g_unk029f2e14 && g_unk029f2e14->isEnabled()) {
    active[0] = g_unk029f2e14;
    n = 1;
  }
  if (g_unk029f2e1c && g_unk029f2e1c->isEnabled()) {
    active[n] = g_unk029f2e1c;
    n++;
  }
  if (g_unk029f2e08 && g_unk029f2e08->isEnabled()) {
    active[n] = g_unk029f2e08;
    n++;
  }
  if ((Unk006ff790Filter18 *)g_unk029f2e18 &&
      ((Unk006ff790Filter18 *)g_unk029f2e18)->isEnabled() &&
      ((Unk006ff790Filter18 *)g_unk029f2e18)->f14 == 0) {
    active[n] = (Unk006ff790Filter18 *)g_unk029f2e18;
    n++;
  }
  if ((NuPostFilterGen *)g_filterParams &&
      ((NuPostFilterGen *)g_filterParams)->isEnabled()) {
    active[n] = (NuPostFilterGen *)g_filterParams;
    n++;
  }
  if (g_unk029f2e0c && g_unk029f2e0c->isEnabled()) {
    active[n] = g_unk029f2e0c;
    n++;
  }
  if ((NuPostFilterGen *)g_v6ff5d0B &&
      ((NuPostFilterGen *)g_v6ff5d0B)->isEnabled()) {
    active[n] = (NuPostFilterGen *)g_v6ff5d0B;
    n++;
  }
  if (g_unk029f2e20 && g_unk029f2e20->isEnabled()) {
    active[n] = g_unk029f2e20;
    n++;
  }
  g_nutex_029dbbec = 0;
  g_nutex_029dbbf0 = 0;
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  for (i = 0; i != 8; i++) {
    PCGraphicsBindEffectTexture(0, i);
  }
  for (i = 0; i < n; i++) {
    if (final_pass == 0 || i != n - 1)
      FUN_006f49b0(2);
    else
      FUN_006f49b0(3);
    active[i]->render();
    active[i]->reset();
  }
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 1);
  PCDeviceSetRenderState(0x1b, 1);
  PCDeviceSetRenderState(7, 1);
  PCDeviceSetRenderState(0x17, 4);
  NuPostEffectsRan++;
}

void FUN_006ff990() {
  i32 a = PS2_REZ_W;
  i32 b = PS2_REZ_H;
  if ((NuPostFilterGen *)g_filterParams) {
    ((NuMainFilter *)(NuPostFilterGen *)g_filterParams)->FUN_006e8540(a, b);
  }
  if (g_unk029f2e14) {
    ((NuSpeedBlurFilter *)g_unk029f2e14)->FUN_006e8c70(a, b);
  }
  if ((Unk006ff790Filter18 *)g_unk029f2e18) {
    ((NuProcessColourFilter *)(Unk006ff790Filter18 *)g_unk029f2e18)
        ->FUN_006e8cb0(a, b);
  }
  if (g_unk029f2e08) {
    ((NuDeferredFilter *)g_unk029f2e08)->FUN_006e87e0(a, b);
  }
  FUN_006e8380(a, b);
}

NuDataPortManager::NuDataPortManager() {}

NuDataPortManager::~NuDataPortManager() {}

void FUN_006ffa30(UnkGraphicsRenderTexture *texture, f32 x, f32 y) {
  f32 v[4];
  PCDeviceSetRenderState(0xa8, 0);
  Nu3dSetShaders(g_unk029f2e38);
  v[0] = x;
  v[1] = y;
  v[2] = 0.0f;
  v[3] = 0.0f;
  PCDeviceSetPixelShaderConstantsF(0xaf, v, 1);
  if (texture != 0) {
    u32 *sampler_tuple = PCGraphicsEffectTextureSampler(texture);
    if ((u32)((u32(*)[2])PCDeviceSamplerInvalidation)[5][0] !=
            sampler_tuple[0] ||
        (u32)((u32(*)[2])PCDeviceSamplerInvalidation)[5][1] !=
            sampler_tuple[1]) {
      PCGraphicsSetSamplerTuple(5, PCGraphicsEffectTextureSampler(texture));
    }
  }
  PCGraphicsBindEffectTexture((PCEffectTexView *)texture, 5);
  PCDisplayHandlerSetZModeHook(2);
  FUN_006e8470();
  PCDeviceSetRenderState(0xa8, -1);
}

void Unk_006ffae0(u32 unused0, u32 unused1) {
  i32 w = g_unk009a08e8;
  i32 h = g_unk009a08ec;
  g_unk029f2e5c = NuEffectTexCreate2D(w, h, 1, 0x11, 2);
}

void Unk_006ffb10(void) {}
i32 Unk_006e5e90(void *p);
i32 Unk_006e5ea0(void *p);

void FUN_006ffb20() {
  if (g_unk029f2e5c != 0) {
    NuEffectTexDestroy(g_unk029f2e5c);
    g_unk029f2e5c = 0;
  }
}

void Unk_006ffb40(void) {}

void FUN_006ffb50(UnkGraphicsRenderTexture *texture, void *src) {
  Unk_006e5f90(src);
  i32 w = Unk_006e5e90(src);
  i32 h = Unk_006e5ea0(src);
  i32 tw =
      PCGraphicsEffectTextureWidth((struct GRAPHICS_RENDER_TEXTURE *)texture);
  i32 th =
      PCGraphicsEffectTextureHeight((struct GRAPHICS_RENDER_TEXTURE *)texture);
  i32 filter;
  if (tw == w && th == h) {
    filter = 1;
  } else {
    filter = 2;
  }
  Nu3dSetShaders((Unk006fe510Shaders *)g_unk029f2e2c);
  PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)texture, filter,
                                         filter, 0);
  if (texture != 0) {
    u32 *sampler_tuple = PCGraphicsEffectTextureSampler(texture);
    if ((u32)((u32(*)[2])PCDeviceSamplerInvalidation)[0][0] !=
            sampler_tuple[0] ||
        (u32)((u32(*)[2])PCDeviceSamplerInvalidation)[0][1] !=
            sampler_tuple[1]) {
      PCGraphicsSetSamplerTuple(0, PCGraphicsEffectTextureSampler(texture));
    }
  }
  PCGraphicsBindEffectTexture((PCEffectTexView *)texture, 0);
  FUN_006e8470();
  PCGraphicsBindEffectTexture(0, 0);
}

void Unk_006e5ec0(void *p, i32 a, i32 *b);

void FUN_006ffc10(UnkGraphicsRenderTexture *texture, void *src) {
  i32 d[2];
  f32 v[4];
  d[0] = 4;
  Unk_006e5ec0(src, 1, d);
  Unk_006e5f90(src);
  i32 w = Unk_006e5e90(src);
  d[1] = Unk_006e5ea0(src);
  i32 tw =
      PCGraphicsEffectTextureWidth((struct GRAPHICS_RENDER_TEXTURE *)texture);
  i32 th =
      PCGraphicsEffectTextureHeight((struct GRAPHICS_RENDER_TEXTURE *)texture);
  i32 filter;
  if (tw == w && th == d[1]) {
    filter = 1;
  } else {
    filter = 2;
  }
  Nu3dSetShaders(g_unk029f2e38);
  PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)texture, filter,
                                         filter, 0);
  if (texture != 0) {
    u32 *sampler_tuple = PCGraphicsEffectTextureSampler(texture);
    if ((u32)((u32(*)[2])PCDeviceSamplerInvalidation)[5][0] !=
            sampler_tuple[0] ||
        (u32)((u32(*)[2])PCDeviceSamplerInvalidation)[5][1] !=
            sampler_tuple[1]) {
      PCGraphicsSetSamplerTuple(5, PCGraphicsEffectTextureSampler(texture));
    }
  }
  PCGraphicsBindEffectTexture((PCEffectTexView *)texture, 5);
  v[0] = 1.0f;
  v[1] = 0.0f;
  v[2] = 0.0f;
  v[3] = 0.0f;
  PCDeviceSetPixelShaderConstantsF(0xaf, v, 1);
  FUN_006e8470();
  Unk_006e5ec0(src, 0, 0);
  PCGraphicsBindEffectTexture(0, 5);
}

void Unk_006e5f30(void);

void FUN_006ffd10(UnkGraphicsRenderTexture *tex0,
                  UnkGraphicsRenderTexture *tex1, void *src) {
  f32 v[4];
  Unk_006e5f90(src);
  Nu3dSetShaders(g_unk029f2e30);
  i32 tw = PCGraphicsEffectTextureWidth((struct GRAPHICS_RENDER_TEXTURE *)tex0);
  i32 th =
      PCGraphicsEffectTextureHeight((struct GRAPHICS_RENDER_TEXTURE *)tex0);
  i32 filter;
  if (Unk_006e5e90(src) == tw && Unk_006e5ea0(src) == th) {
    filter = 1;
  } else {
    filter = 2;
  }
  PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)tex0, filter, filter,
                                         0);
  PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)tex1, filter, filter,
                                         0);
  if (tex0 != 0) {
    u32 *t = PCGraphicsEffectTextureSampler(tex0);
    if (((u32 *)PCDeviceSamplerInvalidation)[0] != t[0] ||
        ((u32 *)PCDeviceSamplerInvalidation)[1] != t[1]) {
      PCGraphicsSetSamplerTuple(0, PCGraphicsEffectTextureSampler(tex0));
    }
  }
  PCGraphicsBindEffectTexture((PCEffectTexView *)tex0, 0);
  if (tex1 != 0) {
    u32 *t = PCGraphicsEffectTextureSampler(tex1);
    if (((u32(*)[2])PCDeviceSamplerInvalidation)[5][0] != t[0] ||
        ((u32(*)[2])PCDeviceSamplerInvalidation)[5][1] != t[1]) {
      PCGraphicsSetSamplerTuple(5, PCGraphicsEffectTextureSampler(tex1));
    }
  }
  PCGraphicsBindEffectTexture((PCEffectTexView *)tex1, 5);
  v[0] = 1.0f;
  v[1] = 0.0f;
  v[2] = 0.0f;
  v[3] = 0.0f;
  PCDeviceSetPixelShaderConstantsF(0xaf, v, 1);
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 1);
  PCDeviceSetRenderState(0xe, 1);
  PCDeviceSetRenderState(0x17, 8);
  FUN_006e8470();
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  PCGraphicsBindEffectTexture(0, 0);
  PCGraphicsBindEffectTexture(0, 5);
}

void FUN_006ffeb0(UnkGraphicsRenderTexture *tex0,
                  UnkGraphicsRenderTexture *tex1,
                  UnkGraphicsRenderTexture *tex2, void *src) {
  f32 v[4];
  Unk_006e5f90(src);
  Nu3dSetShaders(g_unk029f2e34);
  i32 tw = PCGraphicsEffectTextureWidth((struct GRAPHICS_RENDER_TEXTURE *)tex0);
  i32 th =
      PCGraphicsEffectTextureHeight((struct GRAPHICS_RENDER_TEXTURE *)tex0);
  i32 filter;
  if (Unk_006e5e90(src) == tw && Unk_006e5ea0(src) == th) {
    filter = 1;
  } else {
    filter = 2;
  }
  PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)tex0, filter, filter,
                                         0);
  PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)tex1, filter, filter,
                                         0);
  PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)tex2, filter, filter,
                                         0);
  if (tex0 != 0) {
    u32 *t = PCGraphicsEffectTextureSampler(tex0);
    if (((u32 *)PCDeviceSamplerInvalidation)[0] != t[0] ||
        ((u32 *)PCDeviceSamplerInvalidation)[1] != t[1]) {
      PCGraphicsSetSamplerTuple(0, PCGraphicsEffectTextureSampler(tex0));
    }
  }
  PCGraphicsBindEffectTexture((PCEffectTexView *)tex0, 0);
  if (tex1 != 0) {
    u32 *t = PCGraphicsEffectTextureSampler(tex1);
    if (((u32(*)[2])PCDeviceSamplerInvalidation)[2][0] != t[0] ||
        ((u32(*)[2])PCDeviceSamplerInvalidation)[2][1] != t[1]) {
      PCGraphicsSetSamplerTuple(2, PCGraphicsEffectTextureSampler(tex1));
    }
  }
  PCGraphicsBindEffectTexture((PCEffectTexView *)tex1, 2);
  if (tex2 != 0) {
    u32 *t = PCGraphicsEffectTextureSampler(tex2);
    if (((u32(*)[2])PCDeviceSamplerInvalidation)[5][0] != t[0] ||
        ((u32(*)[2])PCDeviceSamplerInvalidation)[5][1] != t[1]) {
      PCGraphicsSetSamplerTuple(5, PCGraphicsEffectTextureSampler(tex2));
    }
  }
  PCGraphicsBindEffectTexture((PCEffectTexView *)tex2, 5);
  v[0] = 1.0f;
  v[1] = 0.0f;
  v[2] = 0.0f;
  v[3] = 0.0f;
  PCDeviceSetPixelShaderConstantsF(0xaf, v, 1);
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 1);
  PCDeviceSetRenderState(0xe, 1);
  PCDeviceSetRenderState(0x17, 8);
  FUN_006e8470();
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  PCGraphicsBindEffectTexture(0, 0);
  PCGraphicsBindEffectTexture(0, 2);
  PCGraphicsBindEffectTexture(0, 5);
}

void FUN_007000a0(void *info, void *src, UnkGraphicsRenderTexture *tex0,
                  i32 nib, nushaderprogram_s *shaders_,
                  UnkGraphicsRenderTexture *tex1) {
  Unk006fe510Shaders *shaders = (Unk006fe510Shaders *)shaders_;
  i32 w, h;
  PCGraphicsEffectTextureDimensions(info, src, &w, &h);
  FUN_006f4a50((struct Unk006f4a50Tex *)info, 0, (u32)src);
  Nu3dSetShaders(shaders);
  PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)tex0, 2, 2, 1);
  PCGraphicsEffectTextureSetLowNibbles((nueffecttex_s *)tex0, nib, nib);
  if (tex0 != 0) {
    u32 *t = PCGraphicsEffectTextureSampler(tex0);
    if (((u32 *)PCDeviceSamplerInvalidation)[0] != t[0] ||
        ((u32 *)PCDeviceSamplerInvalidation)[1] != t[1]) {
      PCGraphicsSetSamplerTuple(0, PCGraphicsEffectTextureSampler(tex0));
    }
  }
  PCGraphicsBindEffectTexture((PCEffectTexView *)tex0, 0);
  if (tex1 != 0) {
    u32 *t = PCGraphicsEffectTextureSampler(tex1);
    if (((u32(*)[2])PCDeviceSamplerInvalidation)[1][0] != t[0] ||
        ((u32(*)[2])PCDeviceSamplerInvalidation)[1][1] != t[1]) {
      PCGraphicsSetSamplerTuple(1, PCGraphicsEffectTextureSampler(tex1));
    }
    PCGraphicsBindEffectTexture((PCEffectTexView *)tex1, 1);
  }
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  FUN_006e8470();
  Unk_006e5f30(0, 1);
  PCGraphicsBindEffectTexture(0, 0);
  if (tex1 != 0) {
    PCGraphicsBindEffectTexture(0, 1);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
struct UnkPostBlurTex { // the effect texture array element
  u8 pad[0x38];
};
struct UnkPostBlurVec4 {
  f32 x, y, z, w;
};
void NuTexSetViewport(int x, int y, int w, int h);
extern f32 g_unk02a0f9d8; // saga: PostBlurDirectInputBias
extern f32 g_unk02a0f9d4; // saga: PostBlurDirectOutputBias

extern f32 g_unk009a6654;
extern f32 g_unk009a6650;

// from saga-pc nu2api/nu3d_includes.cpp (PostFilterCombineTextures)
void FUN_007001d0(UnkGraphicsRenderTexture *tex0,
                  UnkGraphicsRenderTexture *tex1, void *framebuffer) {
  Unk_006e5f90(framebuffer);
  Nu3dSetShaders(g_unk029f2e40);
  if (tex0 != 0) {
    u32 *t = PCGraphicsEffectTextureSampler(tex0);
    if (((u32 *)PCDeviceSamplerInvalidation)[0] != t[0] ||
        ((u32 *)PCDeviceSamplerInvalidation)[1] != t[1]) {
      PCGraphicsSetSamplerTuple(0, PCGraphicsEffectTextureSampler(tex0));
    }
  }
  PCGraphicsBindEffectTexture((PCEffectTexView *)tex0, 0);
  if (tex1 != 0) {
    u32 *t = PCGraphicsEffectTextureSampler(tex1);
    if (((u32(*)[2])PCDeviceSamplerInvalidation)[1][0] != t[0] ||
        ((u32(*)[2])PCDeviceSamplerInvalidation)[1][1] != t[1]) {
      PCGraphicsSetSamplerTuple(1, PCGraphicsEffectTextureSampler(tex1));
    }
  }
  PCGraphicsBindEffectTexture((PCEffectTexView *)tex1, 1);
  FUN_006e8470();
  PCGraphicsBindEffectTexture(0, 0);
  PCGraphicsBindEffectTexture(0, 1);
}

// from saga-pc nu2api/nu3d_includes.cpp (PostBlur7x7High)
void Unk00700290(nueffecttex_s *source, i32 source_lod, nueffecttex_s *textures,
                 i32 first_lod, i32 iterations, i32 levels, bool mip_chain,
                 f32 radius, nushaderprogram_s *program) {
  f32 offset = 0.0f;
  f32 rounded_radius = (f32)ceil((f64)radius);
  i32 guard = (i32)rounded_radius * 3;
  i32 work_width = PCGraphicsEffectTextureWidth(
      (struct GRAPHICS_RENDER_TEXTURE *)g_unk029f2e5c);
  i32 work_height = PCGraphicsEffectTextureHeight(
      (struct GRAPHICS_RENDER_TEXTURE *)g_unk029f2e5c);
  for (i32 stage = 0; stage != 8; ++stage) {
    PCGraphicsBindEffectTexture(0, stage);
  }
  Nu3dSetShaders((Unk006fe510Shaders *)program);
  for (i32 lod = 0; lod < levels; ++lod) {
    UnkPostBlurTex *input =
        lod == 0    ? (UnkPostBlurTex *)source
        : mip_chain ? (UnkPostBlurTex *)textures
                    : (UnkPostBlurTex *)textures + first_lod + lod - 1;
    i32 input_lod = lod == 0 ? source_lod : mip_chain ? first_lod + lod - 1 : 0;
    UnkPostBlurTex *output = mip_chain
                                 ? (UnkPostBlurTex *)textures
                                 : (UnkPostBlurTex *)textures + first_lod + lod;
    i32 output_lod = mip_chain ? first_lod + lod : 0;
    for (i32 pass = 0; pass < iterations; ++pass) {
      i32 width;
      i32 height;
      i32 output_width;
      i32 output_height;
      PCGraphicsEffectTextureDimensions(input, (void *)input_lod, &width,
                                        &height);
      PCGraphicsEffectTextureDimensions(output, (void *)output_lod,
                                        &output_width, &output_height);
      f32 dx = radius / (f32)width;
      f32 dy = radius / (f32)height;
      __declspec(align(16)) UnkPostBlurVec4 horizontal[7];
      UnkPostBlurVec4 vertical[7];
      NuVec4Set((f32 *)&horizontal[0], dx * offset, 0, .34f, 0);
      NuVec4Set((f32 *)&vertical[0], 0, dy * offset, .34f, 0);
      NuVec4Set((f32 *)&horizontal[1], dx, 0, .18f, 0);
      NuVec4Set((f32 *)&vertical[1], 0, dy, .18f, 0);
      NuVec4Set((f32 *)&horizontal[2], (f32)(dx * 2.0), 0, .10f, 0);
      NuVec4Set((f32 *)&vertical[2], 0, (f32)(dy * 2.0), .10f, 0);
      NuVec4Set((f32 *)&horizontal[3], (f32)(dx * 3.0), 0, .05f, 0);
      NuVec4Set((f32 *)&vertical[3], 0, (f32)(dy * 3.0), .05f, 0);
      NuVec4Set((f32 *)&horizontal[4], (f32) - (dx * (offset + 1.0)), 0, .18f,
                0);
      NuVec4Set((f32 *)&vertical[4], 0, (f32) - (dy * (offset + 1.0)), .18f, 0);
      NuVec4Set((f32 *)&horizontal[5], (f32) - (dx * 2.0), 0, .10f, 0);
      NuVec4Set((f32 *)&vertical[5], 0, (f32) - (dy * 2.0), .10f, 0);
      NuVec4Set((f32 *)&horizontal[6], (f32) - (dx * 3.0), 0, .05f, 0);
      NuVec4Set((f32 *)&vertical[6], 0, (f32) - (dy * 3.0), .05f, 0);
      f32 bias[4] = {1, 1, g_unk009a6654 / (f32)width,
                     g_unk009a6654 / (f32)height};
      f32 output_bias[4] = {(f32)output_width / (f32)work_width,
                            (f32)output_height / (f32)work_height,
                            g_unk009a6650 / (f32)work_width,
                            g_unk009a6650 / (f32)work_height};
      FUN_006f4a50((struct Unk006f4a50Tex *)g_unk029f2e5c, 0, (u32)0);
      NuTexSetViewport(0, 0, output_width, output_height);
      PCDeviceSetVertexShaderConstantsF(0xa0, &horizontal[0].x, 7);
      PCDeviceSetVertexShaderConstantsF(0xad, bias, 1);
      PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)input, 2, 2);
      if (width <= output_width && height <= output_height) {
        PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)input, 1, 1, 1);
      } else {
        PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)input, 2, 2, 1);
      }
      PCGraphicsEffectTextureSetLowNibbles((nueffecttex_s *)input, input_lod,
                                           input_lod);
      Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)input, 0);
      FUN_006e8470();
      Nu3dSetShaders(g_unk029f2e4c);
      Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)input, 0);
      if (output_height < work_height) {
        f32 edge[4] = {1, 0, 0, 1};
        PCDeviceSetVertexShaderConstantsF(0x80, edge, 1);
        NuTexSetViewport(0, output_height, output_width, guard);
        FUN_006e8470();
      }
      if (output_width < work_width) {
        f32 edge[4] = {0, 1, 1, 0};
        NuTexSetViewport(output_width, 0, guard, output_height);
        PCDeviceSetVertexShaderConstantsF(0x80, edge, 1);
        FUN_006e8470();
      }
      Unk_006e5f30(0, 1);
      FUN_006f4a50((struct Unk006f4a50Tex *)output, 0,
                   (u32)((void *)output_lod));
      NuTexSetViewport(0, 0, output_width, output_height);
      Nu3dSetShaders((Unk006fe510Shaders *)program);
      PCDeviceSetVertexShaderConstantsF(0xa0, &vertical[0].x, 7);
      PCDeviceSetVertexShaderConstantsF(0xad, output_bias, 1);
      PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)output, 2, 2);
      PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)output, 1, 1, 1);
      PCGraphicsEffectTextureSetLowNibbles((nueffecttex_s *)output, output_lod,
                                           output_lod);
      PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)g_unk029f2e5c, 2,
                                           2);
      PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)g_unk029f2e5c, 1,
                                             1, 0);
      Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)g_unk029f2e5c,
                                    0);
      FUN_006e8470();
      Unk_006e5f30(0, 1);
      input = output;
      input_lod = output_lod;
    }
  }
  PCGraphicsBindEffectTexture(0, 0);
}

// from saga-pc nu2api/nu3d_includes.cpp
extern "C" void PostBlur7x7Direct(UnkPostBlurTex *source, i32 source_lod,
                                  UnkPostBlurTex *textures, i32 first_lod,
                                  i32 iterations, i32 levels, bool mip_chain,
                                  f32 radius, Unk006fe510Shaders *program) {
  f32 offset = 0.0f;
  f64 step = 1.0;
  Nu3dSetShaders(program);
  for (i32 lod = 0; lod < levels; ++lod) {
    UnkPostBlurTex *input;
    i32 input_lod;
    if (lod == 0) {
      input = source;
      input_lod = source_lod;
    } else {
      input = mip_chain ? textures : textures + first_lod + lod - 1;
      input_lod = mip_chain ? first_lod + lod - 1 : 0;
    }
    UnkPostBlurTex *output = mip_chain ? textures : textures + first_lod + lod;
    i32 output_lod = mip_chain ? first_lod + lod : 0;
    for (i32 pass = 0; pass < iterations; ++pass) {
      i32 width;
      i32 height;
      i32 output_width;
      i32 output_height;
      PCGraphicsEffectTextureDimensions(input, (void *)input_lod, &width,
                                        &height);
      PCGraphicsEffectTextureDimensions(output, (void *)output_lod,
                                        &output_width, &output_height);
      f32 dx = radius / (f32)width;
      f32 dy = radius / (f32)height;
      __declspec(align(16)) UnkPostBlurVec4 horizontal[7];
      UnkPostBlurVec4 vertical[7];
      NuVec4Set((f32 *)&horizontal[0], dx * offset, 0, .34f, 0);
      NuVec4Set((f32 *)&vertical[0], 0, dy * offset, .34f, 0);
      NuVec4Set((f32 *)&horizontal[1], (f32)(dx * step), 0, .18f, 0);
      NuVec4Set((f32 *)&vertical[1], 0, dy, .18f, 0);
      NuVec4Set((f32 *)&horizontal[2], (f32)(dx * 2.0), 0, .10f, 0);
      NuVec4Set((f32 *)&vertical[2], 0, (f32)(dy * 2.0), .10f, 0);
      NuVec4Set((f32 *)&horizontal[3], (f32)(dx * 3.0), 0, .05f, 0);
      NuVec4Set((f32 *)&vertical[3], 0, (f32)(dy * 3.0), .05f, 0);
      NuVec4Set((f32 *)&horizontal[4], (f32) - (dx * (offset + step)), 0, .18f,
                0);
      NuVec4Set((f32 *)&vertical[4], 0, (f32) - (dy * (offset + step)), .18f,
                0);
      NuVec4Set((f32 *)&horizontal[5], (f32) - (dx * 2.0), 0, .10f, 0);
      NuVec4Set((f32 *)&vertical[5], 0, (f32) - (dy * 2.0), .10f, 0);
      NuVec4Set((f32 *)&horizontal[6], (f32) - (dx * 3.0), 0, .05f, 0);
      NuVec4Set((f32 *)&vertical[6], 0, (f32) - (dy * 3.0), .05f, 0);
      f32 bias[4] = {1, 1, g_unk02a0f9d8 / (f32)width,
                     g_unk02a0f9d8 / (f32)height};
      f32 output_bias[4] = {1, 1, g_unk02a0f9d4 / output_width,
                            g_unk02a0f9d4 / output_height};
      FUN_006f4a50((struct Unk006f4a50Tex *)output, 0,
                   (u32)((void *)output_lod));
      NuTexSetViewport(0, 0, output_width, output_height);
      PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)input, 2, 2);
      if (width <= output_width && height <= output_height) {
        PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)input, 1, 1, 1);
      } else {
        PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)input, 2, 2, 1);
      }
      PCGraphicsEffectTextureSetLowNibbles((nueffecttex_s *)input, input_lod,
                                           input_lod);
      Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)input, 0);
      PCDeviceSetVertexShaderConstantsF(0xa0, &horizontal[0].x, 7);
      PCDeviceSetVertexShaderConstantsF(0xad, bias, 1);
      FUN_006e8470();
      Unk_006e5f30(0, 1);
      FUN_006f4a50((struct Unk006f4a50Tex *)output, 0,
                   (u32)((void *)output_lod));
      NuTexSetViewport(0, 0, output_width, output_height);
      PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)output, 2, 2);
      PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)output, 1, 1, 1);
      PCGraphicsEffectTextureSetLowNibbles((nueffecttex_s *)output, output_lod,
                                           output_lod);
      Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)output, 0);
      PCDeviceSetVertexShaderConstantsF(0xa0, &vertical[0].x, 7);
      PCDeviceSetVertexShaderConstantsF(0xad, output_bias, 1);
      FUN_006e8470();
      Unk_006e5f30(0, 1);
      input = output;
      input_lod = output_lod;
    }
  }
  PCGraphicsBindEffectTexture(0, 0);
}

extern "C" f32 PostGaussianWeight(f32 x, f32 y, f32 sigma) {
  f32 exponent = -(x * x + y * y) / (2.0f * sigma * sigma);
  f32 numerator = (f32)exp((f64)exponent);
  f32 variance = 6.2831855f * sigma * sigma;
  f32 denominator = (f32)sqrt((f64)variance);
  return numerator / denominator;
}

/* The SDK's inline NuFabs (nufloat.h): a masked copy of the float bits. */
static f32 Nu3dIncludesFabs(f32 f) {
  f32 rv;

  *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
  return rv;
}
i32 motionBlurAccumActiveThisFrame = 0;
#include "shader_alloc_unk.h"
void FUN_006e8450();
template <class T> static void DestroyPostFilter(T *&filter) {
  if (filter != 0) {
    filter->releaseAllResources();
    filter = 0;
  }
}

struct NuMainFilter;
struct NuMotionFilter;
struct NuMotionAccumFilter;
struct NuSpeedBlurFilter;
struct NuProcessColourFilter;
struct NuSSAOFilter;
struct NuEdgeAAFilter;
struct NuDeferredFilter;
struct NuCopyFilter;
#include "../numath/nuplane.h"
#include "nuspecial.h"
#include "pc/pc_types.h"

void FUN_007294c0() {
  DestroyPostFilter((NuMainFilter *&)g_filterParams);
  DestroyPostFilter((NuMotionFilter *&)g_unk029f2e0c);
  DestroyPostFilter((NuMotionAccumFilter *&)g_v6ff5d0B);
  DestroyPostFilter((NuSpeedBlurFilter *&)g_unk029f2e14);
  DestroyPostFilter((NuProcessColourFilter *&)g_unk029f2e18);
  DestroyPostFilter((NuSSAOFilter *&)g_unk029f2e1c);
  DestroyPostFilter((NuEdgeAAFilter *&)g_unk029f2e20);
  DestroyPostFilter((NuDeferredFilter *&)g_unk029f2e08);
  DestroyPostFilter((NuCopyFilter *&)g_unk029f2e24);
  FUN_006e8450();
  g_unk029f3648.cursor = g_unk029f3648.base;
}

i32 NuMotionAccum_Process() {
  if ((NuMotionAccumFilterGen *)g_v6ff5d0B != 0 &&
      motionBlurAccumActiveThisFrame != 0) {
    return (i32)((NuMotionAccumFilterGen *)g_v6ff5d0B)->FUN_007017e0();
  }
  return 0;
}
f32 NuPostEffectTiming(i32 *last_frame) {
  if ((NuMotionAccumFilterGen *)g_v6ff5d0B != 0 &&
      motionBlurAccumActiveThisFrame != 0) {
    motionBlurAccumActiveThisFrame = 0;
    return ((NuMotionAccumFilterGen *)g_v6ff5d0B)->FUN_00701770(last_frame);
  }
  *last_frame = 1;
  return 0.0f;
}

struct GraphicsRenderTexture {
  char pad0[0x38];
};

extern "C" void PostGaussianKernel(i32 width, i32 height, NUVEC4 *taps,
                                   f32 scale);
struct Unk006f4a50Tex;
f32 g_unk02a0fc60 = 0.0f;

// from saga-pc nu2api/nu3d_includes.cpp (PostBlurGaussianChain)
extern "C" void PostBlurGaussianChain(GraphicsRenderTexture *source,
                                      i32 source_lod,
                                      GraphicsRenderTexture *textures,
                                      i32 first_lod, i32 iterations, i32 levels,
                                      bool mip_chain) {
  Nu3dSetShaders(g_unk029f2e44);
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
      f32 bias[4] = {1.0f, 1.0f, g_unk02a0fc60 / (f32)width,
                     g_unk02a0fc60 / (f32)height};
      FUN_006f4a50((Unk006f4a50Tex *)output, 0, output_lod);
      NuTexSetViewport(0, 0, output_width, output_height);
      PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)input, 2, 2);
      if (width <= output_width && height <= output_height) {
        PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)input, 1, 1, 1);
      } else {
        PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)input, 2, 2, 1);
      }
      PCGraphicsEffectTextureSetLowNibbles((nueffecttex_s *)input, input_lod,
                                           input_lod);
      Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)input, 0);
      PCDeviceSetVertexShaderConstantsF(0xa0, &taps[0].x, 13);
      PCDeviceSetVertexShaderConstantsF(0xad, bias, 1);
      FUN_006e8470();
      Unk_006e5f30(0, 1);
      input = output;
      input_lod = output_lod;
    }
  }
  PCGraphicsBindEffectTexture(0, 0);
}

// from saga-pc nu2api/nu3d_includes.cpp (PostGaussianKernel)
// The 13 diamond taps (|x| + |y| <= 2) of a unit-sigma Gaussian, z weights
// normalised to scale.
extern "C" void PostGaussianKernel(i32 width, i32 height, NUVEC4 *taps,
                                   f32 scale) {
  f32 texel_width = 1.0f / (f32)width;
  f32 texel_height = 1.0f / (f32)height;
  f32 total = 0.0f;
  i32 count = 0;
  i32 i;
  i32 j;
  __declspec(align(16)) NUVEC4 white = {1.0f, 1.0f, 1.0f, 1.0f};

  for (i = -2; i <= 2; i++) {
    for (j = -2; j <= 2; j++) {
      if (Nu3dIncludesFabs((f32)i) + Nu3dIncludesFabs((f32)j) > 2.0) {
        continue;
      }
      taps[count].x = (f32)i * texel_width;
      taps[count].y = (f32)j * texel_height;
      taps[count].z = white.x * PostGaussianWeight((f32)i, (f32)j, 1.0f);
      taps[count].w = 0.0f;
      total += taps[count].z;
      count++;
    }
  }
  for (i = 0; i < count; i++) {
    f32 normalised = taps[i].z / total;
    taps[i].z = normalised * scale;
  }
}

void Unk_00701240(void) {}

void Unk_00701250(void) {}

void Unk_00701260(void) {}

void NuPostFilterGen::initResources() {}

void NuPostFilterGen::destroyResources() {}

void NuCopyFilter::initResources() {}

void NuCopyFilter::destroyResources() {}

void NuCopyFilter::Unk24(i32 a) {}

void NuCopyFilter::reset() {}

// Keeps the header-inline copies above alive until their real callers are
// matched.
#pragma inline_depth(0)
#pragma inline_depth()

// Made by the compiler for the filters above.
