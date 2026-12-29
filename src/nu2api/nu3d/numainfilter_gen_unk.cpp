// nu2api/nu3d: NuMainFilterGen (RTTI vtable 0x8982bc; saga
// nupostfilter_generic.cpp). File name by analogy with the
// nuprocesscolourfilter_gen.cpp anchor at 0x701e80; unproven.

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

// GLOBAL: LEGOBATMAN 0x029f1bdc
NUVEC g_unk029f1bdc = {0};
// GLOBAL: LEGOBATMAN 0x029f1be8
i32 g_unk029f1be8 = 0;
// GLOBAL: LEGOBATMAN 0x029f1bec
NUVEC4 g_unk029f1bec = {0};
// GLOBAL: LEGOBATMAN 0x029f1bfc
i32 g_unk029f1bfc = 0;
// GLOBAL: LEGOBATMAN 0x029f1c00
u8 NuAnimDataBitCount[256] = {0};
// GLOBAL: LEGOBATMAN 0x029f2b14
i32 g_unk029f2b14 = 0;
// GLOBAL: LEGOBATMAN 0x029f2b18
i32 g_unk029f2b18 = 0;
// GLOBAL: LEGOBATMAN 0x029f2d8c
NUVEC NuPortalWorldCamera = {0};
// GLOBAL: LEGOBATMAN 0x029f2d98
u32 g_unk029f2d98 = 0;
// GLOBAL: LEGOBATMAN 0x029f2d9c
i32 NuLgtArcLaserFrame = 0;
// GLOBAL: LEGOBATMAN 0x029f2da0
__declspec(align(16)) NUMTX VisibilityPrimaryAbsoluteMatrix = {0};
// GLOBAL: LEGOBATMAN 0x029f2e50
char g_texAnmNames[0x40][0x15] = {0};
// GLOBAL: LEGOBATMAN 0x029f3414
f32 zy = 0.0f;
// GLOBAL: LEGOBATMAN 0x029f3d18
DLVertexGroupCursor *NuDisplayListStreamCursor = 0;
// GLOBAL: LEGOBATMAN 0x029f3d1c
extern "C" extern "C" u16 nta_script_mask = 0;
// GLOBAL: LEGOBATMAN 0x029f3dfc
i32 NuPostEffectsRan = 0;
// GLOBAL: LEGOBATMAN 0x029f3e00
u8 NuPostLastFrameEffect = 0;
// GLOBAL: LEGOBATMAN 0x029f3e01
u8 ForcePlayEndFrame = 0;
// GLOBAL: LEGOBATMAN 0x029f3e02
unsigned char ForceEulerToQuat = 0;
// GLOBAL: LEGOBATMAN 0x029f3e03
u8 g_unk029f3e03 = 0;
// GLOBAL: LEGOBATMAN 0x029f3e04
NuPostFilterGen *g_filterParams = 0;
// GLOBAL: LEGOBATMAN 0x029f3e08
NuPostFilterGen *g_unk029f3e08 = 0;
// GLOBAL: LEGOBATMAN 0x029f3e0c
NuPostFilterGen *g_unk029f3e0c = 0;
// GLOBAL: LEGOBATMAN 0x029f3e10
NuPostFilterGen *g_v6ff600B = 0;
// GLOBAL: LEGOBATMAN 0x029f3e14
NuPostFilterGen *g_unk029f3e14 = 0;
// GLOBAL: LEGOBATMAN 0x029f3e18
NuPostFilterGen *g_unk029f3e18 = 0;
// GLOBAL: LEGOBATMAN 0x029f3e1c
NuPostFilterGen *g_unk029f3e1c = 0;
// GLOBAL: LEGOBATMAN 0x029f3e20
NuPostFilterGen *g_unk029f3e20 = 0;
// GLOBAL: LEGOBATMAN 0x029f3e24
NuPostFilterGen *g_unk029f3e24 = 0;
// GLOBAL: LEGOBATMAN 0x029f3e28
u32 g_unk029f3e28 = 0;
// GLOBAL: LEGOBATMAN 0x029f3e2c
nushaderprogram_s *g_unk029f3e2c = 0;
// GLOBAL: LEGOBATMAN 0x029f3e30
Unk006fe540Shaders *g_unk029f3e30 = 0;
// GLOBAL: LEGOBATMAN 0x029f3e34
Unk006fe540Shaders *g_unk029f3e34 = 0;
// GLOBAL: LEGOBATMAN 0x029f3e38
Unk006fe540Shaders *g_unk029f3e38 = 0;
// GLOBAL: LEGOBATMAN 0x029f3e3c
i32 g_unk029f3e3c = 0;
// GLOBAL: LEGOBATMAN 0x029f3e40
Unk006fe540Shaders *g_unk029f3e40 = 0; // saga: PostCombineProgram
// GLOBAL: LEGOBATMAN 0x029f3e44
Unk006fe540Shaders *g_unk029f3e44 = 0;
// GLOBAL: LEGOBATMAN 0x029f3e48
nushaderprogram_s *g_unk029f3e48 = 0;
// GLOBAL: LEGOBATMAN 0x029f3e4c
Unk006fe540Shaders *g_unk029f3e4c = 0; // saga: PostBlur7x7Program
// GLOBAL: LEGOBATMAN 0x029f3e50
Unk006fe540Shaders *g_unk029f3e50 = 0;
// GLOBAL: LEGOBATMAN 0x029f3e54
i32 g_unk029f3e54 = 0;
// GLOBAL: LEGOBATMAN 0x029f3e5c
nueffecttex_s *g_unk029f3e5c = 0;

extern "C" void *NuMemAllocFn(int size, const char *file, int line);
#include "nutex.h"
i32 NuTexCreateNative(nunativetex_s *tex);
// FUNCTION: LEGOBATMAN 0x006fce70
static i32 Unk_006fce70(const u8 *a, const u8 *b) {
  for (i32 i = 0; i < 16; i++) {
    if (a[i] != b[i])
      return 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006fcea0
void Unk_006fcea0(...) {}

// Variadic, with one call passing an argument: VC8 then keeps the calls to it
// inside this unit.
// FUNCTION: LEGOBATMAN 0x006fcec0
static void Unk_006fcec0(...) {}
// Empty, but called with arguments, so a variadic static.
// FUNCTION: LEGOBATMAN 0x006fced0
static void NuDebugUnk006fced0(...) {}

// FUNCTION: LEGOBATMAN 0x006fcee0
static __declspec(noinline) void Unk_006fcee0(NUMTX *mtx, NUVEC *eye,
                                              NUVEC *center, NUVEC *up) {
  NuMtxLookAtD3D(mtx, eye, center, up);
}

void NuMtxGetPerspectiveD3D(NUMTX *mtx, f32 *fovy, f32 *aspect, f32 *zNear,
                            f32 *zFar);

// FUNCTION: LEGOBATMAN 0x006fcf00
static __declspec(noinline) void
Nu3dIncludesMtxGetPerspective(NUMTX *mtx, f32 *fovy, f32 *aspect, f32 *zNear,
                              f32 *zFar) {
  NuMtxGetPerspectiveD3D(mtx, fovy, aspect, zNear, zFar);
}

// GLOBAL: LEGOBATMAN 0x029f3f9c
extern i32 NuRndrDoingScreenGrab;

// FUNCTION: LEGOBATMAN 0x006fcf20
i32 Unk_006fcf20(void) { return NuRndrDoingScreenGrab; }

#include "../numath/nuinline_scalar_unk.h"

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x006fd1e0
static void Nu3dIncludesMtxFlipZ(NUMTX *matrix) {
  if (0) {
    // Called somewhere in this object and optimised out; where isn't known.
    Unk_006fcec0((void *)0);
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
// GLOBAL: LEGOBATMAN 0x029f1b40
extern PcGlobalLightingState PCGlobalLightingState;

// FUNCTION: LEGOBATMAN 0x006fd220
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

// FUNCTION: LEGOBATMAN 0x006fd2e0
static i32 Unk_006fd2e0(NUVEC *colour) {
  PCGlobalLightingState.ambient = *colour;
  return ((i32 (*)(const NUVEC *))NuRndrSetAmbientLightPS)(colour);
}

i32 NuRndrSetSpecularLightPS(const NUVEC *direction, const NUVEC4 *intensity);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x006fd310
static void Unk_006fd310(NUVEC *direction, NUVEC4 *intensity) {
  if (direction != 0) {
    g_unk029f1bdc = *direction;
    g_unk029f1be8 = 0;
  } else {
    g_unk029f1be8 = 1;
  }
  if (intensity != 0) {
    g_unk029f1bec = *intensity;
    g_unk029f1bfc = 1;
  } else {
    g_unk029f1bfc = 0;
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

// FUNCTION: LEGOBATMAN 0x006fd3a0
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

// FUNCTION: LEGOBATMAN 0x00728910
void __fastcall FUN_00728910(f32 *dst) {
  NuMtxCopyRaw(dst, ((f32 *)&vumtx_identity));
}

// clang-format off: the order is the exe's.
#include "../numath/nuinline_fn_unk.h"
#include "../numath/numtx_inline_unk.h"
#include "../numath/nuinline_unk.h"
// clang-format on

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006fd700
static f32 NuVecMagInline(f32 *v);

// FUNCTION: LEGOBATMAN 0x006fd790
static void NuVecMinInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x006fd7a0
static void NuVecMaxInline(f32 *out, f32 *a, f32 *b);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006fd810
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x006fd870
static void NuVecMtxTransformInline(f32 *out, f32 *v, f32 *m);

struct __declspec(align(16)) ScaleVec {
  f32 x, y, z, w;
  __forceinline ScaleVec(f32 s) : w(s) {}
};

struct Vec4Copy {
  f32 v[4];
  Vec4Copy *assign(const Vec4Copy *o);
};

// FUNCTION: LEGOBATMAN 0x006fd970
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

struct Unk_006fd9b0_s {
  void Cross(nuvec_s *left, nuvec_s *right);
};

// FUNCTION: LEGOBATMAN 0x006fd9b0
void Unk_006fd9b0_s::Cross(nuvec_s *left, nuvec_s *right) {
  NuVecCross((nuvec_s *)this, left, right);
}

struct __declspec(align(16)) Unk006fd9d0Vec4 {
  f32 x, y, z, w;
  Unk006fd9d0Vec4 operator-() const;
};

// FUNCTION: LEGOBATMAN 0x006fd9d0
Unk006fd9d0Vec4 Unk006fd9d0Vec4::operator-() const {
  Unk006fd9d0Vec4 result;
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

// FUNCTION: LEGOBATMAN 0x006fda00
void Vec3Scale::scale(f32 *out, int n) {
  ScaleVec s((f32)n);
  out[0] = x * s.w;
  out[1] = y * s.w;
  out[2] = z * s.w;
}

struct Unk006fda40Mtx {
  f32 m[16];
  Unk006fda40Mtx *Unk_006fda40(f32 *src);
};

// FUNCTION: LEGOBATMAN 0x006fda40
Unk006fda40Mtx *Unk006fda40Mtx::Unk_006fda40(f32 *src) {
  NuMtxCopyRaw(m, src);
  return this;
}

struct Unk006fda50Mtx {
  f32 m[12];
  NUVEC4 GetColumn(i32 column) const;
};

// FUNCTION: LEGOBATMAN 0x006fda50
NUVEC4 Unk006fda50Mtx::GetColumn(i32 column) const {
  NUVEC4 result;
  result.x = m[column];
  result.y = m[column + 4];
  result.z = m[column + 8];
  result.w = 0.0f;
  return result;
}

// FUNCTION: LEGOBATMAN 0x006fda80
void Unk_006fda80(void) {}

#include "../numath/nuinline_prim_unk.h"

// FUNCTION: LEGOBATMAN 0x006fda90
static void NuPrim2DAddCLR(u32 c);
// FUNCTION: LEGOBATMAN 0x006fdb00
static void NuPrim2DAddUVInline(f32 u, f32 v);
// FUNCTION: LEGOBATMAN 0x006fdb20
static void NuPrim2DAddXYZInline(f32 x, f32 y, f32 z);
// FUNCTION: LEGOBATMAN 0x006fdb60
static void NuPrimPushCoordSystemInline(i32 cs);
// FUNCTION: LEGOBATMAN 0x006fdb70
static void NuPrimPopCoordSystemInline(void);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006fcf30
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x006fcf50
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x006fcf90
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x006fcfc0
i16 NuASin(f32 sin);
// FUNCTION: LEGOBATMAN 0x006fd100
static i16 NuACos(f32 cos);

// FUNCTION: LEGOBATMAN 0x006fd1d0
static void NuVecZeroInline(f32 *v);
// FUNCTION: LEGOBATMAN 0x006fd120
f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006fd1c0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006fd400
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x006fd420
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x006fd440
static void NuVec4ZeroW1Inline(f32 *v);
// FUNCTION: LEGOBATMAN 0x006fd450
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x006fd470
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x006fd490
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);

// FUNCTION: LEGOBATMAN 0x006fd4b0
static void Nu3dIncludesVecNeg(NUVEC *destination, const NUVEC *source);
// FUNCTION: LEGOBATMAN 0x006fd500
static void AnimQuatNegate(f32 *q);
// FUNCTION: LEGOBATMAN 0x006fd520
static f32 Vec4Dot(const f32 *a, const f32 *o);
// FUNCTION: LEGOBATMAN 0x006fd560
static void AnimQuatAlign(f32 *quat, const f32 *reference);
// FUNCTION: LEGOBATMAN 0x006fd5b0
static void AnimQuatLerp(f32 *out, const f32 *a, const f32 *b, f32 fraction);
// FUNCTION: LEGOBATMAN 0x006fd5e0
static void VuVecNormaliseSse(f32 *out, f32 *src_);
// FUNCTION: LEGOBATMAN 0x006fd630
static void NuQuatMulAligned(f32 *out, const f32 *parent, const f32 *rotation);
// FUNCTION: LEGOBATMAN 0x006fd730
static void NuVec4AbsPrivate(f32 *out, const f32 *in);
#include "../../gameapi/gameobject_unk.h"

// FUNCTION: LEGOBATMAN 0x006fd7b0
static void NuMtxCopyRaw(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x006fd880
static void VisibilityTransformFour(NUVEC4 *out, NUVEC *point, NUMTX *matrix);
// FUNCTION: LEGOBATMAN 0x006fd8f0
static void Unk_006fd8f0(NUVEC *output, const NUVEC *input,
                         const NUMTX *matrix);
// FUNCTION: LEGOBATMAN 0x006fd950
static void Unk_006fd950(NUMTX *out, NUMTX *left, NUMTX *right, i32 count);
// FUNCTION: LEGOBATMAN 0x006fd4d0
static void NuVec4NormInline(f32 *out, f32 *v);
// FUNCTION: LEGOBATMAN 0x006fd4f0
static void NuVecCrossInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x006fd6b0
static f32 NuVecDotInline(f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x006fd6d0
static f32 NuVecMagSqrInline(f32 *v);

// FUNCTION: LEGOBATMAN 0x006fdb90
NuDataPortEntry::NuDataPortEntry() { refs = 0; }

// FUNCTION: LEGOBATMAN 0x006fdba0
NuDataPortEntry::~NuDataPortEntry() {}

// FUNCTION: LEGOBATMAN 0x006fdbb0
i32 NuDataPortEntry::IsKey(i32 v) { return hash == v; }

// FUNCTION: LEGOBATMAN 0x006fdbc0
void NuDataPortEntry::Push(i32 key, void *value) {
  ++refs;
  hash = key;
  data = value;
}

// FUNCTION: LEGOBATMAN 0x006fdbe0
void NuDataPortEntry::Release() { --refs; }

// FUNCTION: LEGOBATMAN 0x006fdbf0
i32 NuDataPortEntry::GetReferences() { return refs; }

// FUNCTION: LEGOBATMAN 0x006fdc00
void NuDataPortEntry::SetData(void *value) { data = value; }

// FUNCTION: LEGOBATMAN 0x006fdc10
void *NuDataPortEntry::GetData() { return data; }

// FUNCTION: LEGOBATMAN 0x006fdc20
NuDataPortEntry *NuDataPortManager::Release(i32 index) {
  NuDataPortEntry *e = &ports[index];
  e->Release();
  return e;
}

// FUNCTION: LEGOBATMAN 0x006fdc40
void NuDataPortManager::SetData(i32 index, void *data) {
  ports[index].SetData(data);
}

// FUNCTION: LEGOBATMAN 0x006fdc60
void *NuDataPortManager::GetData(i32 index) { return ports[index].GetData(); }

// FUNCTION: LEGOBATMAN 0x006fdc70
u8 Unk_006fdc70(void) { return 0; }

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

// FUNCTION: LEGOBATMAN 0x007289b0
inline void NuMainFilterGen::initResources() {
  u54 = 0;
  motion_blur_enabled = false;
  active_filter_count = 0;
}

// FUNCTION: LEGOBATMAN 0x007289c0
inline void NuMainFilterGen::destroyResources() {}
#include "pc/pc_types.h"
void AnimationDiagnosticNoOp(void);
void FUN_006ea620();
struct UnkGraphicsRenderTexture;

static void Nu3dIncludesBindEffectTexture(UnkGraphicsRenderTexture *texture,
                                          u32 stage);

static void Nu3dSetShaders(Unk006fe540Shaders *shaders);

struct PCEffectTexView;
struct Unk6f3d80Tex;
struct UnkRenderTexFilter;

// GLOBAL: LEGOBATMAN 0x009a779c
f32 g_unk009a779c = 1.0f;
// GLOBAL: LEGOBATMAN 0x029dcc0c
extern PCEffectTexView *g_unk029dcc0c;
// GLOBAL: LEGOBATMAN 0x029dcc24
extern i32 g_unk029dcc24;

struct nueffecttex_s;

// from saga-pc nu2api/nu3d_includes.cpp (NuMainFilterGen::render)
// FUNCTION: LEGOBATMAN 0x007289d0
inline void NuMainFilterGen::render() {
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
    Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)g_unk029dcc0c, 5);
  }
  if (depth != 0) {
    PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)depth, 1, 1, 0);
    Nu3dIncludesBindEffectTexture(depth, 2);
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

// FUNCTION: LEGOBATMAN 0x006fdc80
inline NuPostFilterGen::NuPostFilterGen() : enabled(false) {}

// FUNCTION: LEGOBATMAN 0x006fdc90
void NuPostFilterGen::releaseAllResources() {
  destroyTextureResources();
  destroyResources();
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x006fdcb0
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

// FUNCTION: LEGOBATMAN 0x006fdcf0
void NuMainFilterGen::SetDofParameters(
    const NU_POST_DOF_PARAMETERS *parameters) {
  dof_strength = parameters->strength;
  dof_near = parameters->near_distance;
  dof_far = parameters->far_distance;
  dof_bias = parameters->bias;
  dof_mode = parameters->mode;
}

// FUNCTION: LEGOBATMAN 0x006fdd30
void NuMainFilterGen::SetBloomParameters(NuBloomParameters *parameters) {
  bloom = parameters;
  if (bloom->iterations <= 1.0f)
    bloom->iterations = 1.0f;
}

// FUNCTION: LEGOBATMAN 0x006fdd50
void NuMainFilterGen::SetMotion(const NUMTX *previous, const NUMTX *current,
                                f32 scale, f32 maximum, f32 falloff) {
  motion_previous = *previous;
  motion_current = *current;
  motion_scale = scale;
  motion_maximum = maximum;
  motion_falloff = falloff;
}

// FUNCTION: LEGOBATMAN 0x006fdda0
void NuMainFilterGen::Unk_006fdda0(i32 a, f32 b, f32 c, i32 d) {
  unk124 = a;
  unk128 = b;
  unk12c = c;
  unk130 = d;
}

struct Unk_006fddd0_s {
  i32 a; // 0x0
  i32 b; // 0x4
};

// FUNCTION: LEGOBATMAN 0x006fddd0
static __declspec(noinline) i32 Unk_006fddd0(const Unk_006fddd0_s *left,
                                             const Unk_006fddd0_s *right) {
  return left->a == right->a && left->b == right->b;
}

// FUNCTION: LEGOBATMAN 0x006fddf0
void __fastcall Unk_006fddf0(nueffecttex_s *tex) { NuEffectTexDestroy(tex); }

// FUNCTION: LEGOBATMAN 0x006fde00
u32 __fastcall Unk_006fde00(nueffecttex_s *tex) {
  return NuEffectTexGetLevels(tex);
}

struct Unk_006fde10_s {
  void SetLowNibbles(u32 low, u32 high);
};

// FUNCTION: LEGOBATMAN 0x006fde10
void Unk_006fde10_s::SetLowNibbles(u32 low, u32 high) {
  PCGraphicsEffectTextureSetLowNibbles((nueffecttex_s *)this, low, high);
}

struct Unk_006fde30_s {
  void SetSamplerExtra(i32 value);
};

// FUNCTION: LEGOBATMAN 0x006fde30
void Unk_006fde30_s::SetSamplerExtra(i32 value) {
  PCGraphicsEffectTextureSetSamplerExtra((nueffecttex_s *)this, value);
}

// FUNCTION: LEGOBATMAN 0x006fde50
i32 Unk_006fde50(void) { return PCDeviceHardwareVertexProcessingPC; }

// GLOBAL: LEGOBATMAN 0x00b09808
extern i32 PCDeviceSamplerInvalidation[][2];
// FUNCTION: LEGOBATMAN 0x006fde60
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

// FUNCTION: LEGOBATMAN 0x006fdea0
void Unk_006fdea0(void) {
  for (i32 i = 0; i != 16; i++) {
    ((u32(*)[2])PCDeviceSamplerInvalidation)[i][0] = 0xffffffff;
    ((u32(*)[2])PCDeviceSamplerInvalidation)[i][1] = 0xffffffff;
  }
}

void FUN_00692d70(i32 a, i32 b, i32 c, i32 d);

// FUNCTION: LEGOBATMAN 0x006fdec0
static __declspec(noinline) void FUN_006fdec0(i32 p) {
  FUN_00692d70(0x11, 0, 1, p);
}

struct NuTexMat16;
// GLOBAL: LEGOBATMAN 0x00b109d0
extern NuTexMat16 g_unk00b109d0;

// FUNCTION: LEGOBATMAN 0x006fded0
u8 *Unk_006fded0(void) { return ((u8 *)&g_unk00b109d0); }

// GLOBAL: LEGOBATMAN 0x029965b0
extern NUMTX g_unk029965b0;

// FUNCTION: LEGOBATMAN 0x006fdee0
NUMTX *Unk_006fdee0(void) { return &g_unk029965b0; }

// GLOBAL: LEGOBATMAN 0x00b08080
extern NuTexMat16 g_unk00b08080;

// FUNCTION: LEGOBATMAN 0x006fdef0
char *Unk_006fdef0(void) { return ((char *)&g_unk00b08080); }

// GLOBAL: LEGOBATMAN 0x00b109c0
extern NUVEC4 g_rndr_b109c0;
void FUN_00692d10(i32 id, void *data);

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006fdf00
static void Unk_006fdf00(const NUVEC4 *tint) {
  g_rndr_b109c0 = *tint;
  ((void (*)(i32, i32))FUN_00692d10)(0x37, (i32)&tint->x);
}

// GLOBAL: LEGOBATMAN 0x009a1a7c
extern i32 g_unk009a1a7c;

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006fdf30
static void Unk_006fdf30(i32 mode) {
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

// FUNCTION: LEGOBATMAN 0x006fe030
static void Unk_006fe030(i32 mode) {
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
// FUNCTION: LEGOBATMAN 0x006fe2d0
static void Unk_006fe2d0(i32 mode) {
  g_unk009a1a7c = mode;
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

// GLOBAL: LEGOBATMAN 0x0094e324
extern u8 PCDeviceStateCacheEnabled;

// FUNCTION: LEGOBATMAN 0x006fe360
static void Unk_006fe360(i32 mode, u32 value) {
  if (PCDeviceStateCacheEnabled && g_unk009d6978.state_key == mode &&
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
  g_unk009d6978.state_key = mode;
}

// FUNCTION: LEGOBATMAN 0x006fe480
void Unk_006fe480(void) {}

// FUNCTION: LEGOBATMAN 0x006fe490
void Unk_006fe490(void) {}

// FUNCTION: LEGOBATMAN 0x006fe4a0
static __declspec(noinline) void Unk_006fe4a0(i32 mode) {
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

i32 Unk_006e5eb0(void);

struct Unk_006fe4e0_s {
  i32 Call(i32 a, i32 b, i32 c);
};

// FUNCTION: LEGOBATMAN 0x006fe4e0
i32 Unk_006fe4e0_s::Call(i32 a, i32 b, i32 c) {
  return ((i32 (*)(Unk_006fe4e0_s *, i32, i32, i32))Unk_006e5eb0)(this, a, b,
                                                                  c);
}

// FUNCTION: LEGOBATMAN 0x006fe500
static void Unk_006fe500(u32 reg, const f32 *data, i32 floats) {
  PCDeviceSetVertexShaderConstantsF(reg, data, (floats + 3) / 4);
}

// FUNCTION: LEGOBATMAN 0x006fe520
static void Unk_006fe520(u32 reg, const f32 *data, i32 floats) {
  PCDeviceSetPixelShaderConstantsF(reg, data, (floats + 3) / 4);
}

// FUNCTION: LEGOBATMAN 0x006fe540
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

// FUNCTION: LEGOBATMAN 0x006fe5b0
void Unk_006fe5b0(void) {
  g_nutex_029dcbec = 0;
  g_nutex_029dcbf0 = 0;
}

// FUNCTION: LEGOBATMAN 0x006fe5c0
nueffecttex_s *Unk_006fe5c0(void) { return (nueffecttex_s *)g_unk029dcc0c; }

// FUNCTION: LEGOBATMAN 0x006fe5d0
NuPostFilter::NuPostFilter() {}

// SYNTHETIC: LEGOBATMAN 0x006fe5e0 NuPostFilter::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x006fe600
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

// FUNCTION: LEGOBATMAN 0x006fe6f0
void NuMainFilterGen::destroyTextureResources() {
  NuEffectTexDestroy(blur_texture);
  NuEffectTexDestroy(downsample_texture);
  NuEffectTexDestroy(texture64);
}

// FUNCTION: LEGOBATMAN 0x006fe720
void NuMainFilterGen::reset() {
  enabled = false;
  u54 = 0;
  motion_blur_enabled = false;
  active_filter_count = 0;
}

// GLOBAL: LEGOBATMAN 0x009a7620
extern f32 g_unk009a7620[4];

// FUNCTION: LEGOBATMAN 0x006fe730
void NuMainFilterGen::preprocessBlurTextures(nueffecttex_s *color,
                                             UnkRenderTexFilter *normal) {
  if (*(u8 *)&u54 != 0 || *((u8 *)&u54 + 1) != 0) {
    if (normal == 0 || *((u8 *)&u54 + 1) == 0) {
      NuPostFilter::copy(
          texture64, 0, color, 0,
          (nushaderprogram_s *)(Unk006fe540Shaders *)g_unk029f3e2c, 0);
    } else {
      PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)normal, 2, 2, 0);
      PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)normal, 2, 2);
      NuPostFilter::copy(texture64, 0, color, 0, program48,
                         (nueffecttex_s *)g_unk029dcc0c);
    }
    i32 levels;
    if (*(u8 *)&u54 != 0)
      levels = texture64_levels - 1;
    else
      levels = downsample_lod;
    NuPostFilter::blur7x7(texture64, 0, texture64, 1, 1, levels, true, 1.0f,
                          g_unk029f3e48);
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
      PCDeviceSetVertexShaderConstantsF(0xaf, g_unk009a7620, 1);
      NuPostFilter::copy(downsample_texture, 0, texture64, downsample_lod,
                         (nushaderprogram_s *)program50, 0);
      if (bloom->iterations >= 1.0f) {
        NuPostFilter::blur7x7(downsample_texture, 0, downsample_texture, 0,
                              (i32)bloom->iterations, 1, false, 1.0f,
                              g_unk029f3e48);
      }
    }
  }
}

// GLOBAL: LEGOBATMAN 0x009a7630
extern f32 g_unk009a7630;

// FUNCTION: LEGOBATMAN 0x006fe8b0
// from saga-pc nu2api/nu3d_includes.cpp
void NuMainFilterGen::preprocessDofMotionBlur(UnkGraphicsRenderTexture *depth) {
  Unk006fe540Shaders *shaders;
  if (*(u8 *)&u54 != 0) {
    if (dof_bias == 1) {
      shaders = motion_blur_enabled ? programs[3] : programs[2];
    } else {
      shaders =
          motion_blur_enabled ? programs[1] : (Unk006fe540Shaders *)program;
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
    NuMtxGetPerspectiveD3D(&g_unk029965b0, &fov, &aspect, &near_z, &far_z);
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
    FUN_006f4a80((struct Unk006f4a80Tex *)blur_texture, 0, (u32)0);
    FUN_006e84a0();
    PCGraphicsBindEffectTexture(0, 2);
    if (dof_mode > 0) {
      NuPostFilter::blur7x7(blur_texture, 0, blur_texture, 1, dof_mode, 1, true,
                            g_unk009a7630, program44);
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

void Unk_006e5f60(i32, u8);

struct Unk_006feb80_s {
  u8 unk_00[0x9];
  u8 value; // 0x9
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x006feb60
void PC_POST_BUFFER_PROXY::SetProxy(i32 a, i32 b, u8 c, u8 d) {
  unk00 = a;
  kind = b;
  enabled = c;
  resolved = d;
}

// FUNCTION: LEGOBATMAN 0x006feb80
u8 Unk_006feb80_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x006feb90
void PC_POST_BUFFER_PROXY::Resolve() {
  Unk_006e5f60(kind, enabled);
  resolved = 1;
}

struct Unk_006febb0_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006febb0
i32 Unk_006febb0_s::Get() { return value; }

struct Unk_006febc0_s {
  u8 unk_00[0x4];
  u8 value; // 0x4
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x006febc0
void Unk_006febc0_s::Set(u8 v) { value = v; }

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
// FUNCTION: LEGOBATMAN 0x006febd0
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

// FUNCTION: LEGOBATMAN 0x006fec20
static __declspec(noinline) void Unk_006fec20(i32 *width, i32 *height) {
  *width = PS2_REZ_W;
  *height = PS2_REZ_H;
}

// FUNCTION: LEGOBATMAN 0x006fec40
void Unk_006fec40(void) {}

// FUNCTION: LEGOBATMAN 0x006fec50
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

struct Unk_006fec60_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006fec60
i32 Unk_006fec60_s::Get() { return value; }

struct Unk_006fec70_s {
  u8 unk_00[0x5];
  u8 value; // 0x5
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x006fec70
u8 Unk_006fec70_s::Get() { return value; }

struct Unk_006fec80_s {
  u8 unk_00[0x6];
  u8 value; // 0x6
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x006fec80
u8 Unk_006fec80_s::Get() { return value; }

struct Unk_006fec90_s {
  u8 unk_00[0x10];
  i32 value; // 0x10
  i32 *Get();
};

// FUNCTION: LEGOBATMAN 0x006fec90
i32 *Unk_006fec90_s::Get() { return &value; }

struct Unk_006feca0_s {
  u8 unk_00[0x20];
  i32 value; // 0x20
  i32 *Get();
};

// FUNCTION: LEGOBATMAN 0x006feca0
i32 *Unk_006feca0_s::Get() { return &value; }

struct Unk_006fecb0_s {
  u8 unk_00[0x30];
  f32 value; // 0x30
  f32 Get();
};

// FUNCTION: LEGOBATMAN 0x006fecb0
f32 Unk_006fecb0_s::Get() { return value; }

struct Unk_006fecc0_s {
  u8 unk_00[0x34];
  f32 value; // 0x34
  f32 Get();
};

// FUNCTION: LEGOBATMAN 0x006fecc0
f32 Unk_006fecc0_s::Get() { return value; }

struct Unk_006fecd0_s {
  u8 unk_00[0x38];
  f32 value; // 0x38
  f32 Get();
};

// FUNCTION: LEGOBATMAN 0x006fecd0
f32 Unk_006fecd0_s::Get() { return value; }

struct Unk_006fece0_s {
  u8 unk_00[0x3c];
  f32 value; // 0x3c
  f32 Get();
};

// FUNCTION: LEGOBATMAN 0x006fece0
f32 Unk_006fece0_s::Get() { return value; }

struct Unk_006fecf0_s {
  u8 unk_00[0x40];
  f32 value; // 0x40
  f32 Get();
};

// FUNCTION: LEGOBATMAN 0x006fecf0
f32 Unk_006fecf0_s::Get() { return value; }

struct Unk_006fed00_s {
  u8 unk_00[0x44];
  i32 value; // 0x44
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006fed00
i32 Unk_006fed00_s::Get() { return value; }

struct Unk_006fed10_s {
  u8 unk_00[0x48];
  nuvec_s value; // 0x48
  nuvec_s Get();
};

// FUNCTION: LEGOBATMAN 0x006fed10
nuvec_s Unk_006fed10_s::Get() { return value; }

struct Unk_006fed30_s {
  u8 unk_00[0x54];
  f32 value; // 0x54
  f32 Get();
};

// FUNCTION: LEGOBATMAN 0x006fed30
f32 Unk_006fed30_s::Get() { return value; }

struct Unk_006fed40_s {
  u8 unk_00[0x58];
  f32 value; // 0x58
  f32 Get();
};

// FUNCTION: LEGOBATMAN 0x006fed40
f32 Unk_006fed40_s::Get() { return value; }

struct Unk_006fed50_s {
  u8 unk_00[0x5c];
  f32 value; // 0x5c
  f32 Get();
};

// FUNCTION: LEGOBATMAN 0x006fed50
f32 Unk_006fed50_s::Get() { return value; }

struct Unk_006fed60_elem {
  u8 unk_00[0x2d0];
};

struct Unk_006fed60_s {
  u8 unk_00[0x180];
  Unk_006fed60_elem elems[1]; // 0x180
  Unk_006fed60_elem *Get(i32 index);
};

// FUNCTION: LEGOBATMAN 0x006fed60
Unk_006fed60_elem *Unk_006fed60_s::Get(i32 index) { return &elems[index]; }

struct Unk_006fed80_elem {
  u8 unk_00[0x284];
  i32 normal; // 0x284
  i32 marked; // 0x288
  u8 unk_28c[0x2d0 - 0x28c];
};

struct Unk_006fed80_obj {
  u8 unk_00[0x268];
  u8 count : 4; // 0x268
};

struct Unk_006fed80_s {
  u8 unk_00[0x180];
  Unk_006fed80_elem elems[1]; // 0x180
  i32 Get(i32 index, Unk_006fed80_obj *obj);
};

// FUNCTION: LEGOBATMAN 0x006fed80
i32 Unk_006fed80_s::Get(i32 index, Unk_006fed80_obj *obj) {
  if (obj->count > 0) {
    return elems[index].marked;
  }
  return elems[index].normal;
}

struct Unk_006fedc0_s {
  u8 unk_00[0x1260];
  i32 value; // 0x1260
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006fedc0
i32 Unk_006fedc0_s::Get() { return value; }

struct Unk_006fedd0_s {
  Unk_006fedd0_s *Get();
};

// FUNCTION: LEGOBATMAN 0x006fedd0
Unk_006fedd0_s *Unk_006fedd0_s::Get() { return this; }

struct Unk_006fede0_s {
  u8 unk_00[0x1264];
  i32 value; // 0x1264
  i32 *Get();
};

// FUNCTION: LEGOBATMAN 0x006fede0
i32 *Unk_006fede0_s::Get() { return &value; }

struct Unk_006fedf0_s {
  u8 unk_00[0xe0];
  i32 value; // 0xe0
  i32 *Get();
};

// FUNCTION: LEGOBATMAN 0x006fedf0
i32 *Unk_006fedf0_s::Get() { return &value; }

struct Unk_006fee00_s {
  u8 unk_00[0x120];
  i32 value; // 0x120
  i32 *Get();
};

// FUNCTION: LEGOBATMAN 0x006fee00
i32 *Unk_006fee00_s::Get() { return &value; }

// FUNCTION: LEGOBATMAN 0x006fee10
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

struct Unk_006feed0_s {
  i32 value; // 0x0
  void Set(i32 which, i32 v);
  // Parameter 5 has a setter with nothing to do on PC.
  void SetUnused(i32 v) {}
  i32 Get(i32 which);
  i32 GetUnused() { return 0; }
};

// FUNCTION: LEGOBATMAN 0x006feed0
void Unk_006feed0_s::Set(i32 which, i32 v) {
  switch (which) {
  case 4:
    value = v;
    break;
  case 5:
    SetUnused(v);
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x006feef0
i32 Unk_006feed0_s::Get(i32 which) {
  switch (which) {
  case 4:
    return value;
  case 5:
    return GetUnused();
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006fef10
void __stdcall Unk_006fef10(i32 a, i32 b) {}

struct Unk_006fef20_s {
  u8 unk_00[0x12e0];
  i32 value; // 0x12e0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006fef20
i32 Unk_006fef20_s::Get() { return value; }

struct Unk_006fef30_s {
  u8 unk_00[0x12e0];
  i32 value; // 0x12e0
  void Set(i32 v);
};

// FUNCTION: LEGOBATMAN 0x006fef30
void Unk_006fef30_s::Set(i32 v) { value = v; }

struct Unk_006fef40_s {
  u8 unk_00[0x12e4];
  i32 value; // 0x12e4
  void Set(i32 v);
};

// FUNCTION: LEGOBATMAN 0x006fef40
void Unk_006fef40_s::Set(i32 v) { value = v; }

struct Unk_006fef50_s {
  u8 unk_00[0x12e4];
  i32 value; // 0x12e4
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006fef50
i32 Unk_006fef50_s::Get() { return value; }

struct Unk_006fef60_s {
  u8 unk_00[0x4];
  u8 value; // 0x4
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x006fef60
void Unk_006fef60_s::Set(u8 v) { value = v; }

struct Unk_006fef70_s {
  u8 unk_00[0x50];
  i32 value; // 0x50
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006fef70
i32 Unk_006fef70_s::Get() { return value; }

struct Unk_006fef80_s {
  u8 unk_00[0x4c];
  i32 value; // 0x4c
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006fef80
i32 Unk_006fef80_s::Get() { return value; }

struct Unk_006fef90_params {
  i32 v[7];
};

struct Unk_006fef90_s {
  u8 unk_00[0x38];
  Unk_006fef90_params params; // 0x38
  void Set(const Unk_006fef90_params *p);
};

// FUNCTION: LEGOBATMAN 0x006fef90
void Unk_006fef90_s::Set(const Unk_006fef90_params *p) { params = *p; }

// GLOBAL: LEGOBATMAN 0x029f3e90
extern Unk006fe540Shaders *g_unk029f3e90;

// FUNCTION: LEGOBATMAN 0x006fefb0
i32 Unk_006fefb0(void) { return (i32)g_unk029f3e90; }

// GLOBAL: LEGOBATMAN 0x029f3e94
extern Unk006fe540Shaders *g_unk029f3e94;

// FUNCTION: LEGOBATMAN 0x006fefc0
i32 Unk_006fefc0(void) { return (i32)g_unk029f3e94; }

struct Unk_006fefd0_s {
  u8 unk_00[0x24];
  i32 value; // 0x24
  void Set();
};

// FUNCTION: LEGOBATMAN 0x006fefd0
void Unk_006fefd0_s::Set() { value = 0; }

struct Unk_006fefe0_s {
  u8 unk_00[0x4];
  u8 value; // 0x4
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x006fefe0
void Unk_006fefe0_s::Set(u8 v) { value = v; }

struct Unk_006feff0_s {
  u8 unk_00[0x10];
  i32 current;  // 0x10
  f32 minimum;  // 0x14
  f32 maximum;  // 0x18
  i32 step;     // 0x1c
  i32 original; // 0x20
  void Init(i32 value, f32 low, f32 high, i32 count);
};

// FUNCTION: LEGOBATMAN 0x006feff0
void Unk_006feff0_s::Init(i32 value, f32 low, f32 high, i32 count) {
  maximum = high;
  minimum = low;
  current = value;
  step = count < 1 ? 1 : count;
  original = value;
}

struct Unk_006ff020_s {
  u8 unk_00[0x4];
  u8 value; // 0x4
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x006ff020
void Unk_006ff020_s::Set(u8 v) { value = v; }

struct Unk_006ff030_s {
  u8 unk_00[0x18];
  i32 value; // 0x18
  void Set(i32 v);
};

// FUNCTION: LEGOBATMAN 0x006ff030
void Unk_006ff030_s::Set(i32 v) { value = v; }

struct Unk_006ff040_s {
  u8 unk_00[0x14];
  u8 value; // 0x14
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x006ff040
void Unk_006ff040_s::Set(u8 v) { value = v; }

struct Unk_006ff050_s {
  u8 unk_00[0x14];
  u8 value; // 0x14
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x006ff050
u8 Unk_006ff050_s::Get() { return value; }

struct Unk_006ff060_s {
  u8 unk_00[0x4];
  u8 value; // 0x4
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x006ff060
void Unk_006ff060_s::Set(u8 v) { value = v; }

struct Unk_006ff070_s {
  u8 unk_00[0xc];
  i32 value; // 0xc
  void Set(i32 v);
};

// FUNCTION: LEGOBATMAN 0x006ff070
void Unk_006ff070_s::Set(i32 v) { value = v; }

struct Unk_006ff080_s {
  u8 unk_00[0x4];
  u8 value; // 0x4
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x006ff080
void Unk_006ff080_s::Set(u8 v) { value = v; }

struct Unk_006ff090_s {
  u8 unk_00[0x4];
  u8 value; // 0x4
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x006ff090
void Unk_006ff090_s::Set(u8 v) { value = v; }

struct Unk_006ff0a0_s {
  u8 unk_00[0x10];
  i32 value; // 0x10
  void Set(i32 v);
};

// FUNCTION: LEGOBATMAN 0x006ff0a0
void Unk_006ff0a0_s::Set(i32 v) { value = v; }

// SYNTHETIC: LEGOBATMAN 0x006ff0b0 NuCopyFilter::NuCopyFilter

// NuPostFilterGen's destructor body, as emitted for five filters' destructors.
// SYNTHETIC: LEGOBATMAN 0x006ff0c0 NuCopyFilter::~NuCopyFilter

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
  Unk006fe540Shaders *programs[1];                 // 0x28
  u8 pad2c[0xb0 - 0x2c];
  f32 scale;   // 0xb0
  f32 maximum; // 0xb4
  f32 falloff; // 0xb8
};

// FUNCTION: LEGOBATMAN 0x00734de0
NuMotionFilterGen::NuMotionFilterGen()
    : scale(0.0f), maximum(0.0f), falloff(1.0f) {}

// GLOBAL: LEGOBATMAN 0x029f82f0
NuDataPortManager g_unk029f82f0; // the data port manager

// FUNCTION: LEGOBATMAN 0x00734e80
void NuMotionFilterGen::initResources() {
  out_framebuffer.registerData("postEffect.outFramebuffer", 0, g_unk029f82f0);
  color_buffer.registerData("postEffect.colorBuffer", 0, g_unk029f82f0);
  velocity_buffer.registerData("postEffect.velocityBuffer", 0, g_unk029f82f0);
  depth_buffer.registerData("postEffect.depthBuffer", 0, g_unk029f82f0);
}

// FUNCTION: LEGOBATMAN 0x00728fe0
void NuMotionFilterGen::destroyResources() {
  out_framebuffer.unregister();
  color_buffer.unregister();
  velocity_buffer.unregister();
  depth_buffer.unregister();
}

f32 NuPowCached(f32 x, f32 y);

void Unk_006e5fc0(void *p);
// GLOBAL: LEGOBATMAN 0x009a77a0
f32 g_unk009a77a0 = 0.5f;

// from saga-pc nu2api/nu3d_includes.cpp (NuMotionFilterGen::render)
// FUNCTION: LEGOBATMAN 0x00729030
void NuMotionFilterGen::render() {
  NuFramebuffer *output = out_framebuffer.getData();
  NuProxyAttachment *color = color_buffer.getData();
  NuProxyAttachment *velocity = velocity_buffer.getData();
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
  ((void (*)(NuFramebuffer *))Unk_006e5fc0)(output);
  FUN_006e84a0();
  color->texture = destination;
  color->kind = 4;
  color->enabled = true;
  color->resolved = false;
  color_buffer.setData(color);
}
#include "../numath/nuplane.h"
#include "nuspecial.h"

// LB1 layout, from tools/disasm.py of 0x7055c0: groups start at 0x180, stride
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
  bool Unk_00729310(const NUVEC *center, const NUVEC *extent);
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
#include "nuhgobj_unk.h"
#include "nustaticpool_unk.h"
#include "shader_alloc_unk.h"

typedef void (*Unk0072d000RootFn)(NUMTX *matrix, void *data, NUVEC *values,
                                  NUVEC *out, NUVEC *translation, f32 blend);

void FUN_0072d000(ANI3_BUFFER *buffer, NUHGOBJ_EVAL *object, NUMTX *matrices,
                  Unk0072d000RootFn root_fn, NUVEC *root_translation,
                  void *root_data);
void FUN_0072d000(ANI3_BUFFER *buf, NUHGOBJ_EVAL *obj, numtx_s *a,
                  void (*b)(numtx_s *, void *, nuvec_s *, nuvec_s *, nuvec_s *,
                            float),
                  nuvec_s *v, void *c);
void FUN_006f6f50(u32 a, u32 b);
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
  void FUN_006e8570(i32 width, i32 height);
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
  void FUN_006e8ce0(i32 width, i32 height);
};

// The post filter set-up: each filter is bump-allocated from the permanent
// buffer (16-byte aligned) and constructed in place.
struct NuSSAOFilter : NuPostFilterGen {
  NuSSAOFilter();
};

// GLOBAL: LEGOBATMAN 0x029edfa0
extern char g_unk029edfa0[0x800];
// GLOBAL: LEGOBATMAN 0x029f4648
VirtualStackAllocator g_unk029f4648(g_unk029edfa0, sizeof(g_unk029edfa0));

#define PFPTR (*(u32 *)&g_unk029f4648.cursor)
#define PFALIGN (PFPTR = (PFPTR + 15) & ~15u)
extern void Unk_006e4790(i32 a, i32 b);
extern i32 Unk_006e47a0(void);
// GLOBAL: LEGOBATMAN 0x029df984
extern u32 g_unk029df984;

#pragma inline_depth(0)
inline void *operator new(size_t, void *p) { return p; }
#pragma inline_depth()

// FUNCTION: LEGOBATMAN 0x007386e0
void FUN_007386e0(u32 flags, u32 *time, i32 arg2) {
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
    (*(NuPostFilterGen **)&g_unk029f3e0c) = r;
    g_unk029f3e28 |= 0x20;
  }
  if (flags & 0x40) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0xb0;
    NuPostFilterGen *r = m ? new (m) NuMotionAccumFilter() : 0;
    (*(NuPostFilterGen **)&g_v6ff600B) = r;
  }
  if (flags & 0x80) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0x20;
    NuPostFilterGen *r = m ? new (m) NuSpeedBlurFilter() : 0;
    (*(NuPostFilterGen **)&g_unk029f3e14) = r;
  }
  if (flags & 0x200) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0x1c;
    NuPostFilterGen *r = m ? new (m) NuProcessColourFilter() : 0;
    (*(NuPostFilterGen **)&g_unk029f3e18) = r;
  }
  if (flags & 0x400) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0x218;
    NuPostFilterGen *r = m ? new (m) NuSSAOFilter() : 0;
    (*(NuPostFilterGen **)&g_unk029f3e1c) = r;
  }
  if (flags & 0x100) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0x28;
    NuPostFilterGen *r = m ? new (m) NuEdgeAAFilter() : 0;
    (*(NuPostFilterGen **)&g_unk029f3e20) = r;
  }
  if (flags & 0x20) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0x54;
    NuPostFilterGen *r = m ? new (m) NuDeferredFilter() : 0;
    (*(NuPostFilterGen **)&g_unk029f3e08) = r;
    g_unk029f3e28 |= 0x10;
  }
  PFALIGN;
  void *m = (void *)PFPTR;
  PFPTR += 0x10;
  NuPostFilterGen *r = m ? new (m) NuCopyFilter() : 0;
  (*(NuPostFilterGen **)&g_unk029f3e24) = r;
  g_unk029df984 = *time;
  Unk_006e4790((i32)time, arg2);
  FUN_006f6f50(w, h);
  if (flags & 0xc) {
    (*(NuPostFilterGen **)&g_filterParams)->initTextureResources(w, h);
  }
  if (flags & 0x10) {
    (*(NuPostFilterGen **)&g_unk029f3e0c)->initTextureResources(w, h);
  }
  if (flags & 0x40) {
    (*(NuPostFilterGen **)&g_v6ff600B)->initTextureResources(w, h);
  }
  if (flags & 0x80) {
    (*(NuPostFilterGen **)&g_unk029f3e14)->initTextureResources(w, h);
  }
  if (flags & 0x200) {
    (*(NuPostFilterGen **)&g_unk029f3e18)->initTextureResources(w, h);
  }
  if (flags & 0x400) {
    (*(NuPostFilterGen **)&g_unk029f3e1c)->initTextureResources(w, h);
  }
  if (flags & 0x100) {
    (*(NuPostFilterGen **)&g_unk029f3e20)->initTextureResources(w, h);
  }
  if (flags & 0x20) {
    (*(NuPostFilterGen **)&g_unk029f3e08)->initTextureResources(w, h);
  }
  (*(NuPostFilterGen **)&g_unk029f3e24)->initTextureResources(w, h);
  Unk_006e47a0();
  u32 now = *time;
  g_unk029f2d98 = now;
  now -= g_unk029df984;
  NuDebugUnk006fced0((f32)now * 9.5367431640625e-07);
  InitPostFilterPrograms(time, arg2, w, h);
  if (flags & 0xc) {
    (*(NuPostFilterGen **)&g_filterParams)->initResources();
  }
  if (flags & 0x10) {
    (*(NuPostFilterGen **)&g_unk029f3e0c)->initResources();
  }
  if (flags & 0x40) {
    (*(NuPostFilterGen **)&g_v6ff600B)->initResources();
  }
  if (flags & 0x80) {
    (*(NuPostFilterGen **)&g_unk029f3e14)->initResources();
  }
  if (flags & 0x200) {
    (*(NuPostFilterGen **)&g_unk029f3e18)->initResources();
  }
  if (flags & 0x400) {
    (*(NuPostFilterGen **)&g_unk029f3e1c)->initResources();
  }
  if (flags & 0x100) {
    (*(NuPostFilterGen **)&g_unk029f3e20)->initResources();
  }
  if (flags & 0x20) {
    (*(NuPostFilterGen **)&g_unk029f3e08)->initResources();
  }
  (*(NuPostFilterGen **)&g_unk029f3e24)->initResources();
  NuPostEffectsRan = 0;
  NuPostLastFrameEffect = 0;
}

// FUNCTION: LEGOBATMAN 0x00734f40
__forceinline NuMotionFilter::NuMotionFilter() {}

// FUNCTION: LEGOBATMAN 0x006ff0d0
void __fastcall Unk_006ff0d0(NuPostFilterGen *self) {
  if (0) {
    // Something in this object calls these and the call is optimised out: the
    // original has a copy of each. Which function it is isn't known.
    Unk_006fce70(0, 0);
    Unk_006fcee0(0, 0, 0, 0);
    Nu3dIncludesMtxGetPerspective(0, 0, 0, 0, 0);
    Unk_006fd2e0(0);
    Unk_006fd310(0, 0);
    AnimQuatAlign(0, 0);
    AnimQuatLerp(0, 0, 0, 0);
    VuVecNormaliseSse(0, 0);
    NuVec4AbsPrivate(0, 0);
    Unk_006fd8f0(0, 0, 0);
    Unk_006fd950(0, 0, 0, 0);
    Nu3dIncludesVecNeg(0, 0);
    Unk_006fddd0(0, 0);
    FUN_006fdec0(0);
    Unk_006fdf00(0);
    Unk_006fdf30(0);
    Unk_006fe030(0);
    Unk_006fe2d0(0);
    Unk_006fe360(0, 0);
    Unk_006fe4a0(0);
    Unk_006fe500(0, 0, 0);
    Unk_006fe520(0, 0, 0);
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
    Unk_006fec20(0, 0);
  }
  self->NuPostFilterGen::~NuPostFilterGen();
}

// FUNCTION: LEGOBATMAN 0x006ff0e0
void __fastcall Unk_006ff0e0(NuPostFilterGen *self) {
  self->NuPostFilterGen::~NuPostFilterGen();
}

// FUNCTION: LEGOBATMAN 0x006ff0f0
void __fastcall Unk_006ff0f0(NuPostFilterGen *self) {
  self->NuPostFilterGen::~NuPostFilterGen();
}

// FUNCTION: LEGOBATMAN 0x006ff100
void __fastcall Unk_006ff100(NuPostFilterGen *self) {
  self->NuPostFilterGen::~NuPostFilterGen();
}
#include "nuhgobj_unk.h"
#include "nustaticpool_unk.h"
#include "shader_alloc_unk.h"

// FUNCTION: LEGOBATMAN 0x006ff110
void FUN_006ff110(void) {
  if ((NuPostFilterGen *)g_v6ff600B) {
    *(i32 *)((u8 *)(NuPostFilterGen *)g_v6ff600B + 0x24) = 0;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x006ff130
void NuPostEffectReset(void) {
  NuPostEffectsRan = 0;
  NuPostLastFrameEffect = 0;
}

// FUNCTION: LEGOBATMAN 0x006ff140
void NuPostFiltersResetAll(void) {
  if (g_unk029f3e08) {
    g_unk029f3e08->resetAll();
  }
  if ((NuPostFilterGen *)g_filterParams) {
    ((NuPostFilterGen *)g_filterParams)->resetAll();
  }
  if (g_unk029f3e0c) {
    g_unk029f3e0c->resetAll();
  }
  if ((NuPostFilterGen *)g_v6ff600B) {
    ((NuPostFilterGen *)g_v6ff600B)->resetAll();
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x006ff190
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

struct Unk006ff7c0Filter18 : NuPostFilterGen {
  u8 pad08[0x14 - 0x8];
  u8 f14; // 0x14
};

static __inline void Mark6ff1a0(char *base, char *b) {
  if (*b == 0) {
    *(i32 *)(base + 0x58) += 1;
    *b = 1;
  }
}

// FUNCTION: LEGOBATMAN 0x006ff1a0
void FUN_006ff1a0(i32 flag) {
  if ((NuPostEffectInitialisedFlags & flag) == 0) {
    return;
  }
  switch (flag) {
  case 4:
    Mark6ff1a0((char *)(NuPostFilterGen *)g_filterParams,
               &((char *)(NuPostFilterGen *)g_filterParams)[0x55]);
    return;
  case 8:
    Mark6ff1a0((char *)(NuPostFilterGen *)g_filterParams,
               &((char *)(NuPostFilterGen *)g_filterParams)[0x54]);
    return;
  case 0x20:
    g_unk029f3e08->enabled = true;
    break;
  case 0x10:
    g_unk029f3e0c->enabled = true;
    break;
  case 0x40:
    ((NuPostFilterGen *)g_v6ff600B)->enabled = true;
    break;
  case 0x80:
    g_unk029f3e14->enabled = true;
    break;
  case 0x100:
    g_unk029f3e20->enabled = true;
    break;
  case 0x200:
    ((Unk006ff7c0Filter18 *)g_unk029f3e18)->enabled = true;
    break;
  case 0x400:
    g_unk029f3e1c->enabled = true;
    break;
  }
}

static __inline void Unmark6ff290(char *base, char *b) {
  if (*b != 0) {
    *(i32 *)(base + 0x58) -= 1;
    *b = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006ff290
void FUN_006ff290(i32 flag) {
  switch (flag) {
  case 4:
    Unmark6ff290((char *)(NuPostFilterGen *)g_filterParams,
                 &((char *)(NuPostFilterGen *)g_filterParams)[0x55]);
    return;
  case 8:
    Unmark6ff290((char *)(NuPostFilterGen *)g_filterParams,
                 &((char *)(NuPostFilterGen *)g_filterParams)[0x54]);
    return;
  case 0x20:
    g_unk029f3e08->enabled = false;
    break;
  case 0x10:
    g_unk029f3e0c->enabled = false;
    break;
  case 0x40:
    // the original clears the 0x10 filter here, not the 0x40 one
    g_unk029f3e0c->enabled = false;
    break;
  case 0x80:
    g_unk029f3e14->enabled = false;
    break;
  case 0x100:
    g_unk029f3e20->enabled = false;
    break;
  case 0x200:
    ((Unk006ff7c0Filter18 *)g_unk029f3e18)->enabled = false;
    break;
  case 0x400:
    g_unk029f3e1c->enabled = false;
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x006ff380
i32 FUN_006ff380(i32 flag) {
  if ((NuPostEffectInitialisedFlags & flag) == 0) {
    return 0;
  }
  switch (flag) {
  case 4:
    return ((char *)(NuPostFilterGen *)g_filterParams)[0x55] != 0;
  case 8:
    return ((char *)(NuPostFilterGen *)g_filterParams)[0x54] != 0;
  case 0x20:
    return g_unk029f3e08->isEnabled() ? 1 : 0;
  case 0x10:
    return g_unk029f3e0c->isEnabled() ? 1 : 0;
  case 1:
  case 2:
    return 1;
  case 0x40:
    return ((NuPostFilterGen *)g_v6ff600B)->isEnabled() ? 1 : 0;
  case 0x80:
    return g_unk029f3e14->isEnabled() ? 1 : 0;
  case 0x100:
    return g_unk029f3e20->isEnabled() ? 1 : 0;
  case 0x200:
    return ((Unk006ff7c0Filter18 *)g_unk029f3e18)->isEnabled() ? 1 : 0;
  case 0x400:
    return g_unk029f3e1c->isEnabled() ? 1 : 0;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006ff4c0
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

// FUNCTION: LEGOBATMAN 0x006ff500
void Unk_006ff500(Blk28 *src) {
  if (g_unk029f3e08 != 0)
    *(Blk28 *)((char *)g_unk029f3e08 + 0x38) = *src;
}

// FUNCTION: LEGOBATMAN 0x006ff520
i32 Unk_006ff520(void) {
  if (g_unk029f3e08 != 0)
    return *(i32 *)((char *)g_unk029f3e08 + 0x50);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006ff530
i32 Unk_006ff530(void) {
  if (g_unk029f3e08 != 0)
    return *(i32 *)((char *)g_unk029f3e08 + 0x4c);
  return 0;
}

struct Unk_006ff540Arg {
  char pad0[0x1c];
  f32 v;
};

// FUNCTION: LEGOBATMAN 0x006ff540
void Unk_006ff540(Unk_006ff540Arg *a) {
  Unk_006ff540Arg **slot =
      (Unk_006ff540Arg **)(NuPostFilterGen *)g_filterParams;
  if (slot) {
    slot += 0x7c / 4;
    *slot = a;
    if ((*slot)->v <= 1.0f) {
      (*slot)->v = 1.0f;
    }
  }
}

struct Unk_006ff570Main {
  char pad0[0x98];
  NUMTX previous; // 0x98
  NUMTX current;  // 0xd8
  f32 scale;      // 0x118
  f32 maximum;    // 0x11c
  f32 falloff;    // 0x120
};

struct Unk_006ff570Motion {
  char pad0[0x30];
  NUMTX previous; // 0x30
  NUMTX current;  // 0x70
  f32 scale;      // 0xb0
  f32 maximum;    // 0xb4
  f32 falloff;    // 0xb8
};

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x006ff570
void Unk_006ff570(const NUMTX *previous, const NUMTX *current, f32 scale,
                  f32 maximum, f32 falloff) {
  Unk_006ff570Main *main =
      (Unk_006ff570Main *)(NuPostFilterGen *)g_filterParams;
  if (main == 0) {
    return;
  }
  main->previous = *previous;
  main->current = *current;
  main->scale = scale;
  main->maximum = maximum;
  main->falloff = falloff;
  Unk_006ff570Motion *motion = (Unk_006ff570Motion *)g_unk029f3e0c;
  motion->previous = *previous;
  motion->current = *current;
  motion->scale = scale;
  motion->maximum = maximum;
  motion->falloff = falloff;
}

struct View6ff600A {
  char pad0[0x124];
  i32 f124;
  f32 f128;
  f32 f12c;
  i32 f130;
};

struct View6ff600B {
  char pad0[0x10];
  i32 f10;
  f32 f14;
  f32 f18;
  i32 f1c;
  i32 f20;
};

// FUNCTION: LEGOBATMAN 0x006ff600
void FUN_006ff600(i32 a, f32 b, f32 c, i32 d) {
  View6ff600A *p = (View6ff600A *)g_filterParams;
  if (p != 0) {
    p->f124 = a;
    p->f128 = b;
    p->f12c = c;
    p->f130 = d;
    if ((View6ff600B *)g_v6ff600B != 0) {
      View6ff600B *q = (View6ff600B *)g_v6ff600B;
      i32 *r = (i32 *)(View6ff600B *)g_v6ff600B + 0x10 / 4;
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

// FUNCTION: LEGOBATMAN 0x006ff660
void Unk_006ff660(i32 v) {
  if (g_unk029f3e14 != 0)
    *(i32 *)((char *)g_unk029f3e14 + 0x18) = v;
}

extern u32 g_unk009a18ec;
extern u32 g_unk009a18e8;

extern "C" void PCDisplayHandlerSetZModeHook(i32 mode);
void FUN_006e83b0(u32 width, u32 height);

struct Unk6ff680Params {
  f32 f0, f4, f8, fc, f10, f14, f18, f1c;
  i32 f20;
};
struct Unk6ff680Obj {
  char pad0[0xc];
  void *ptr;
  char pad1[0x14 - 0x10];
  u8 flag;
};
struct Unk6ff680Dst {
  f32 f0, f4, f8, fc, f10, f14, f18, f1c;
  i32 f20;
};
extern Unk6ff680Dst g_unk02a109b0;

// FUNCTION: LEGOBATMAN 0x006ff680
void FUN_006ff680(Unk6ff680Params *p) {
  u8 ok = 0;
  if (p->f20 != 0) {
    if (p->f0 == 1.0f && p->f4 == 1.0f && p->f8 == 1.0f && p->fc == 1.0f &&
        p->f10 == 0.5f && p->f14 == 0.5f && p->f18 == 0.5f) {
      ok = 1;
    }
  }
  Unk6ff680Obj *o = (Unk6ff680Obj *)(Unk006ff7c0Filter18 *)g_unk029f3e18;
  if (o != 0) {
    o->flag = ok;
    if (!ok) {
      g_unk02a109b0.f0 = p->f0 - 1.0;
      g_unk02a109b0.f4 = p->f4;
      g_unk02a109b0.f8 = p->f8;
      f32 v = 0.25f > p->fc ? 0.25f : p->fc;
      v = (f32)log((f64)v);
      g_unk02a109b0.fc = v * 0.3606737554073334 + 0.50390625;
      g_unk02a109b0.f10 = p->f10;
      g_unk02a109b0.f14 = p->f14;
      g_unk02a109b0.f18 = p->f18;
      g_unk02a109b0.f1c = p->f1c;
      g_unk02a109b0.f20 = p->f20;
      ((Unk6ff680Obj *)(Unk006ff7c0Filter18 *)g_unk029f3e18)->ptr =
          &g_unk02a109b0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006ff7a0
i32 Unk_006ff7a0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006ff7b0
i32 Unk_006ff7b0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006ff7c0
void FUN_006ff7c0(i32 final_pass) {
  NuPostFilterGen *active[10];
  i32 n = 0;
  i32 i;
  active[0] = 0;
  if (g_unk029f3e14 && g_unk029f3e14->isEnabled()) {
    active[0] = g_unk029f3e14;
    n = 1;
  }
  if (g_unk029f3e1c && g_unk029f3e1c->isEnabled()) {
    active[n] = g_unk029f3e1c;
    n++;
  }
  if (g_unk029f3e08 && g_unk029f3e08->isEnabled()) {
    active[n] = g_unk029f3e08;
    n++;
  }
  if ((Unk006ff7c0Filter18 *)g_unk029f3e18 &&
      ((Unk006ff7c0Filter18 *)g_unk029f3e18)->isEnabled() &&
      ((Unk006ff7c0Filter18 *)g_unk029f3e18)->f14 == 0) {
    active[n] = (Unk006ff7c0Filter18 *)g_unk029f3e18;
    n++;
  }
  if ((NuPostFilterGen *)g_filterParams &&
      ((NuPostFilterGen *)g_filterParams)->isEnabled()) {
    active[n] = (NuPostFilterGen *)g_filterParams;
    n++;
  }
  if (g_unk029f3e0c && g_unk029f3e0c->isEnabled()) {
    active[n] = g_unk029f3e0c;
    n++;
  }
  if ((NuPostFilterGen *)g_v6ff600B &&
      ((NuPostFilterGen *)g_v6ff600B)->isEnabled()) {
    active[n] = (NuPostFilterGen *)g_v6ff600B;
    n++;
  }
  if (g_unk029f3e20 && g_unk029f3e20->isEnabled()) {
    active[n] = g_unk029f3e20;
    n++;
  }
  g_nutex_029dcbec = 0;
  g_nutex_029dcbf0 = 0;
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
      FUN_006f49e0(2);
    else
      FUN_006f49e0(3);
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

// FUNCTION: LEGOBATMAN 0x006ff9c0
void FUN_006ff9c0() {
  i32 a = PS2_REZ_W;
  i32 b = PS2_REZ_H;
  if ((NuPostFilterGen *)g_filterParams) {
    ((NuMainFilter *)(NuPostFilterGen *)g_filterParams)->FUN_006e8570(a, b);
  }
  if (g_unk029f3e14) {
    ((NuSpeedBlurFilter *)g_unk029f3e14)->FUN_006e8ca0(a, b);
  }
  if ((Unk006ff7c0Filter18 *)g_unk029f3e18) {
    ((NuProcessColourFilter *)(Unk006ff7c0Filter18 *)g_unk029f3e18)
        ->FUN_006e8ce0(a, b);
  }
  if (g_unk029f3e08) {
    ((NuDeferredFilter *)g_unk029f3e08)->FUN_006e8810(a, b);
  }
  FUN_006e83b0(a, b);
}

// FUNCTION: LEGOBATMAN 0x006ffa20
NuDataPortManager::NuDataPortManager() {}

// FUNCTION: LEGOBATMAN 0x006ffa40
NuDataPortManager::~NuDataPortManager() {}

// FUNCTION: LEGOBATMAN 0x006ffa60
void FUN_006ffa60(UnkGraphicsRenderTexture *texture, f32 x, f32 y) {
  f32 v[4];
  PCDeviceSetRenderState(0xa8, 0);
  Nu3dSetShaders(g_unk029f3e38);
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
  FUN_006e84a0();
  PCDeviceSetRenderState(0xa8, -1);
}

// FUNCTION: LEGOBATMAN 0x006ffb10
void Unk_006ffb10(u32 unused0, u32 unused1) {
  i32 w = g_unk009a18e8;
  i32 h = g_unk009a18ec;
  g_unk029f3e5c = NuEffectTexCreate2D(w, h, 1, 0x11, 2);
}

// FUNCTION: LEGOBATMAN 0x006ffb40
void Unk_006ffb40(void) {}
i32 Unk_006e5ec0(void *p);
i32 Unk_006e5ed0(void *p);

// FUNCTION: LEGOBATMAN 0x006ffb50
void FUN_006ffb50() {
  if (g_unk029f3e5c != 0) {
    NuEffectTexDestroy(g_unk029f3e5c);
    g_unk029f3e5c = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006ffb70
void Unk_006ffb70(void) {}

// FUNCTION: LEGOBATMAN 0x006ffb80
void FUN_006ffb80(UnkGraphicsRenderTexture *texture, void *src) {
  Unk_006e5fc0(src);
  i32 w = Unk_006e5ec0(src);
  i32 h = Unk_006e5ed0(src);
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
  Nu3dSetShaders((Unk006fe540Shaders *)g_unk029f3e2c);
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
  FUN_006e84a0();
  PCGraphicsBindEffectTexture(0, 0);
}

void Unk_006e5ef0(void *p, i32 a, i32 *b);

// FUNCTION: LEGOBATMAN 0x006ffc40
void FUN_006ffc40(UnkGraphicsRenderTexture *texture, void *src) {
  i32 d[2];
  f32 v[4];
  d[0] = 4;
  Unk_006e5ef0(src, 1, d);
  Unk_006e5fc0(src);
  i32 w = Unk_006e5ec0(src);
  d[1] = Unk_006e5ed0(src);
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
  Nu3dSetShaders(g_unk029f3e38);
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
  FUN_006e84a0();
  Unk_006e5ef0(src, 0, 0);
  PCGraphicsBindEffectTexture(0, 5);
}

void Unk_006e5f60(void);

// FUNCTION: LEGOBATMAN 0x006ffd40
void FUN_006ffd40(UnkGraphicsRenderTexture *tex0,
                  UnkGraphicsRenderTexture *tex1, void *src) {
  f32 v[4];
  Unk_006e5fc0(src);
  Nu3dSetShaders(g_unk029f3e30);
  i32 tw = PCGraphicsEffectTextureWidth((struct GRAPHICS_RENDER_TEXTURE *)tex0);
  i32 th =
      PCGraphicsEffectTextureHeight((struct GRAPHICS_RENDER_TEXTURE *)tex0);
  i32 filter;
  if (Unk_006e5ec0(src) == tw && Unk_006e5ed0(src) == th) {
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
  FUN_006e84a0();
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  PCGraphicsBindEffectTexture(0, 0);
  PCGraphicsBindEffectTexture(0, 5);
}

// FUNCTION: LEGOBATMAN 0x006ffee0
void FUN_006ffee0(UnkGraphicsRenderTexture *tex0,
                  UnkGraphicsRenderTexture *tex1,
                  UnkGraphicsRenderTexture *tex2, void *src) {
  f32 v[4];
  Unk_006e5fc0(src);
  Nu3dSetShaders(g_unk029f3e34);
  i32 tw = PCGraphicsEffectTextureWidth((struct GRAPHICS_RENDER_TEXTURE *)tex0);
  i32 th =
      PCGraphicsEffectTextureHeight((struct GRAPHICS_RENDER_TEXTURE *)tex0);
  i32 filter;
  if (Unk_006e5ec0(src) == tw && Unk_006e5ed0(src) == th) {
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
  FUN_006e84a0();
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  PCGraphicsBindEffectTexture(0, 0);
  PCGraphicsBindEffectTexture(0, 2);
  PCGraphicsBindEffectTexture(0, 5);
}

// FUNCTION: LEGOBATMAN 0x007000d0
void FUN_007000d0(void *info, void *src, UnkGraphicsRenderTexture *tex0,
                  i32 nib, nushaderprogram_s *shaders_,
                  UnkGraphicsRenderTexture *tex1) {
  Unk006fe540Shaders *shaders = (Unk006fe540Shaders *)shaders_;
  i32 w, h;
  PCGraphicsEffectTextureDimensions(info, src, &w, &h);
  FUN_006f4a80((struct Unk006f4a80Tex *)info, 0, (u32)src);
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
  FUN_006e84a0();
  Unk_006e5f60(0, 1);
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
// GLOBAL: LEGOBATMAN 0x02a109d8
extern f32 g_unk02a109d8; // saga: PostBlurDirectInputBias
// GLOBAL: LEGOBATMAN 0x02a109d4
extern f32 g_unk02a109d4; // saga: PostBlurDirectOutputBias

// GLOBAL: LEGOBATMAN 0x009a7654
extern f32 g_unk009a7654;
// GLOBAL: LEGOBATMAN 0x009a7650
extern f32 g_unk009a7650;

// from saga-pc nu2api/nu3d_includes.cpp (PostFilterCombineTextures)
// FUNCTION: LEGOBATMAN 0x00700200
void FUN_00700200(UnkGraphicsRenderTexture *tex0,
                  UnkGraphicsRenderTexture *tex1, void *framebuffer) {
  Unk_006e5fc0(framebuffer);
  Nu3dSetShaders(g_unk029f3e40);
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
  FUN_006e84a0();
  PCGraphicsBindEffectTexture(0, 0);
  PCGraphicsBindEffectTexture(0, 1);
}

// FUNCTION: LEGOBATMAN 0x007002c0
// from saga-pc nu2api/nu3d_includes.cpp (PostBlur7x7High)
void Unk007002c0(nueffecttex_s *source, i32 source_lod, nueffecttex_s *textures,
                 i32 first_lod, i32 iterations, i32 levels, bool mip_chain,
                 f32 radius, nushaderprogram_s *program) {
  f32 offset = 0.0f;
  f32 rounded_radius = (f32)ceil((f64)radius);
  i32 guard = (i32)rounded_radius * 3;
  i32 work_width = PCGraphicsEffectTextureWidth(
      (struct GRAPHICS_RENDER_TEXTURE *)g_unk029f3e5c);
  i32 work_height = PCGraphicsEffectTextureHeight(
      (struct GRAPHICS_RENDER_TEXTURE *)g_unk029f3e5c);
  for (i32 stage = 0; stage != 8; ++stage) {
    PCGraphicsBindEffectTexture(0, stage);
  }
  Nu3dSetShaders((Unk006fe540Shaders *)program);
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
      f32 bias[4] = {1, 1, g_unk009a7654 / (f32)width,
                     g_unk009a7654 / (f32)height};
      f32 output_bias[4] = {(f32)output_width / (f32)work_width,
                            (f32)output_height / (f32)work_height,
                            g_unk009a7650 / (f32)work_width,
                            g_unk009a7650 / (f32)work_height};
      FUN_006f4a80((struct Unk006f4a80Tex *)g_unk029f3e5c, 0, (u32)0);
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
      FUN_006e84a0();
      Nu3dSetShaders(g_unk029f3e4c);
      Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)input, 0);
      if (output_height < work_height) {
        f32 edge[4] = {1, 0, 0, 1};
        PCDeviceSetVertexShaderConstantsF(0x80, edge, 1);
        NuTexSetViewport(0, output_height, output_width, guard);
        FUN_006e84a0();
      }
      if (output_width < work_width) {
        f32 edge[4] = {0, 1, 1, 0};
        NuTexSetViewport(output_width, 0, guard, output_height);
        PCDeviceSetVertexShaderConstantsF(0x80, edge, 1);
        FUN_006e84a0();
      }
      Unk_006e5f60(0, 1);
      FUN_006f4a80((struct Unk006f4a80Tex *)output, 0,
                   (u32)((void *)output_lod));
      NuTexSetViewport(0, 0, output_width, output_height);
      Nu3dSetShaders((Unk006fe540Shaders *)program);
      PCDeviceSetVertexShaderConstantsF(0xa0, &vertical[0].x, 7);
      PCDeviceSetVertexShaderConstantsF(0xad, output_bias, 1);
      PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)output, 2, 2);
      PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)output, 1, 1, 1);
      PCGraphicsEffectTextureSetLowNibbles((nueffecttex_s *)output, output_lod,
                                           output_lod);
      PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)g_unk029f3e5c, 2,
                                           2);
      PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)g_unk029f3e5c, 1,
                                             1, 0);
      Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)g_unk029f3e5c,
                                    0);
      FUN_006e84a0();
      Unk_006e5f60(0, 1);
      input = output;
      input_lod = output_lod;
    }
  }
  PCGraphicsBindEffectTexture(0, 0);
}

// FUNCTION: LEGOBATMAN 0x00700ac0
// from saga-pc nu2api/nu3d_includes.cpp
extern "C" void PostBlur7x7Direct(UnkPostBlurTex *source, i32 source_lod,
                                  UnkPostBlurTex *textures, i32 first_lod,
                                  i32 iterations, i32 levels, bool mip_chain,
                                  f32 radius, Unk006fe540Shaders *program) {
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
      f32 bias[4] = {1, 1, g_unk02a109d8 / (f32)width,
                     g_unk02a109d8 / (f32)height};
      f32 output_bias[4] = {1, 1, g_unk02a109d4 / output_width,
                            g_unk02a109d4 / output_height};
      FUN_006f4a80((struct Unk006f4a80Tex *)output, 0,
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
      FUN_006e84a0();
      Unk_006e5f60(0, 1);
      FUN_006f4a80((struct Unk006f4a80Tex *)output, 0,
                   (u32)((void *)output_lod));
      NuTexSetViewport(0, 0, output_width, output_height);
      PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)output, 2, 2);
      PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)output, 1, 1, 1);
      PCGraphicsEffectTextureSetLowNibbles((nueffecttex_s *)output, output_lod,
                                           output_lod);
      Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)output, 0);
      PCDeviceSetVertexShaderConstantsF(0xa0, &vertical[0].x, 7);
      PCDeviceSetVertexShaderConstantsF(0xad, output_bias, 1);
      FUN_006e84a0();
      Unk_006e5f60(0, 1);
      input = output;
      input_lod = output_lod;
    }
  }
  PCGraphicsBindEffectTexture(0, 0);
}

// FUNCTION: LEGOBATMAN 0x00701000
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
// GLOBAL: LEGOBATMAN 0x029f3f5c
i32 motionBlurAccumActiveThisFrame = 0;
#include "shader_alloc_unk.h"
void FUN_006e8480();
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

// SYNTHETIC: LEGOBATMAN 0x00729330 NuMotionAccumFilter::NuMotionAccumFilter

// SYNTHETIC: LEGOBATMAN 0x00729360 NuMotionAccumFilter::~NuMotionAccumFilter

// SYNTHETIC: LEGOBATMAN 0x00729370 NuSpeedBlurFilter::NuSpeedBlurFilter

// SYNTHETIC: LEGOBATMAN 0x00729380 NuSpeedBlurFilter::~NuSpeedBlurFilter

// SYNTHETIC: LEGOBATMAN 0x00729390 NuEdgeAAFilter::NuEdgeAAFilter

// SYNTHETIC: LEGOBATMAN 0x00729440 NuDeferredFilter::NuDeferredFilter

// SYNTHETIC: LEGOBATMAN 0x00729460 NuDeferredFilter::~NuDeferredFilter

// FUNCTION: LEGOBATMAN 0x00729510
void FUN_00729510() {
  DestroyPostFilter((NuMainFilter *&)g_filterParams);
  DestroyPostFilter((NuMotionFilter *&)g_unk029f3e0c);
  DestroyPostFilter((NuMotionAccumFilter *&)g_v6ff600B);
  DestroyPostFilter((NuSpeedBlurFilter *&)g_unk029f3e14);
  DestroyPostFilter((NuProcessColourFilter *&)g_unk029f3e18);
  DestroyPostFilter((NuSSAOFilter *&)g_unk029f3e1c);
  DestroyPostFilter((NuEdgeAAFilter *&)g_unk029f3e20);
  DestroyPostFilter((NuDeferredFilter *&)g_unk029f3e08);
  DestroyPostFilter((NuCopyFilter *&)g_unk029f3e24);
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

extern "C" void PostGaussianKernel(i32 width, i32 height, NUVEC4 *taps,
                                   f32 scale);
struct Unk006f4a80Tex;
// GLOBAL: LEGOBATMAN 0x02a10c60
f32 g_unk02a10c60 = 0.0f;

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
      Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)input, 0);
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

// FUNCTION: LEGOBATMAN 0x00701070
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

// FUNCTION: LEGOBATMAN 0x00701270
void Unk_00701270(void) {}

// FUNCTION: LEGOBATMAN 0x00701280
void Unk_00701280(void) {}

// FUNCTION: LEGOBATMAN 0x00701290
void Unk_00701290(void) {}

// FUNCTION: LEGOBATMAN 0x007012a0
void NuPostFilterGen::initResources() {}

// FUNCTION: LEGOBATMAN 0x007012b0
void NuPostFilterGen::destroyResources() {}

// FUNCTION: LEGOBATMAN 0x007012c0
void NuCopyFilter::initResources() {}

// FUNCTION: LEGOBATMAN 0x007012d0
void NuCopyFilter::destroyResources() {}

// FUNCTION: LEGOBATMAN 0x007012e0
void NuCopyFilter::Unk24(i32 a) {}

// FUNCTION: LEGOBATMAN 0x007012f0
void NuCopyFilter::reset() {}

// Keeps the header-inline copies above alive until their real callers are
// matched.
#pragma inline_depth(0)
#pragma inline_depth()

// Made by the compiler for the filters above.
// SYNTHETIC: LEGOBATMAN 0x00728990 NuMainFilterGen::`scalar deleting destructor'
// SYNTHETIC: LEGOBATMAN 0x007293f0 NuEdgeAAFilter::~NuEdgeAAFilter
// SYNTHETIC: LEGOBATMAN 0x00729470 NuMotionAccumFilter::`scalar deleting destructor'
// SYNTHETIC: LEGOBATMAN 0x00729490 NuSpeedBlurFilter::`scalar deleting destructor'
// SYNTHETIC: LEGOBATMAN 0x007294b0 NuEdgeAAFilter::`scalar deleting destructor'
// SYNTHETIC: LEGOBATMAN 0x007294d0 NuDeferredFilter::`scalar deleting destructor'
// SYNTHETIC: LEGOBATMAN 0x007294f0 NuCopyFilter::`scalar deleting destructor'
