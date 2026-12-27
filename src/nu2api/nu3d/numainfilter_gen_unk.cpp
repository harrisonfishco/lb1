// nu2api/nu3d: NuMainFilterGen (RTTI vtable 0x8982bc; saga
// nupostfilter_generic.cpp). File name by analogy with the
// nuprocesscolourfilter_gen.cpp anchor at 0x701e80; unproven.

// Other files call this TU's NuASin and NuSinApprox, so they are external here.
#define NUASIN_LINKAGE
#define NUSINAPPROX_LINKAGE
#include "../nucore/common.h"
#include "../numath/nuinline_unk.h"
#include "../numath/numtx.h"
#include "../numath/numtx_api.h"
#include "../numath/numtx_inline_unk.h"
#include "../numath/nutrig_unk.h"
#include "nu3d_types.h"
#include "nudynamiclight_unk.h"
#include "pc/devicestatecache_unk.h"

#include "../numath/nuvec.h"
#include "../numath/nuvec4.h"
#include "nulightstate_unk.h"
#include <math.h>
#include <string.h>

struct nueffecttex_s;
struct NuPostFilterGen {
  NuPostFilterGen();
  virtual ~NuPostFilterGen() {}
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
  virtual void reset();
  virtual void resetAll();
  virtual bool isEnabled();
  void releaseAllResources();

  bool enabled; // 0x04
  i32 program;  // 0x08
};
struct nushaderprogram_s;
struct Unk006fe540Shaders {
  void *vertex;
  void *pixel;
};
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
// GLOBAL: LEGOBATMAN 0x029f2e4c
i16 NuPortalCameraRoom = 0;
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
extern "C" void PCDeviceCreateVertexDeclaration(const void *elements,
                                                void **out);
struct NUNATIVETEX;
struct nunativetex_s;
i32 NuTexCreateNative(nunativetex_s *tex);
i32 Unk006fc310(i32 count, ...);

struct Nu360DistortTex {
  char pad0[0x74];
  const void *image;
  i32 size;
  char pad1[0x80 - 0x7c];
};

extern i32 PCDeviceHardwareVertexProcessingPC;
extern u32 g_unk00895b70[], g_unk00895ca0[], g_unk00895d50[], g_unk00895eb8[];
extern u32 g_unk008960a8[], g_unk00896208[], g_unk008962e0[], g_unk00896708[];
extern u32 g_unk00896838[], g_unk008969a8[], g_unk00896a58[], g_unk00896b08[];
extern u32 g_unk00896b98[], g_unk00896c48[], g_unk00896db8[], g_unk00896fd8[];
extern u32 g_unk00897090[], g_unk008971b8[], g_unk008972b0[], g_unk008974f0[];
extern u32 g_unk00897590[], g_unk008731b8[], g_unk008733b0[], g_unk00873458[];
// GLOBAL: LEGOBATMAN 0x009a1df8
extern u8 g_unk009a1df8[40];
// GLOBAL: LEGOBATMAN 0x009a1dd8
extern u8 g_unk009a1dd8[32];
// GLOBAL: LEGOBATMAN 0x009a1db8
extern u8 g_unk009a1db8[32];
extern u8 g_unk009a1a80[];
// GLOBAL: LEGOBATMAN 0x029dcd60
extern i32 g_unk029dcd60;
// GLOBAL: LEGOBATMAN 0x029dcd64
extern i32 g_unk029dcd64;
extern i32 g_unk029dcd58, g_unk029dcd5c;
// GLOBAL: LEGOBATMAN 0x029dcd70
extern i32 g_unk029dcd70;
// GLOBAL: LEGOBATMAN 0x029dcd68
extern i32 g_unk029dcd68;
// GLOBAL: LEGOBATMAN 0x029dcd6c
extern i32 g_unk029dcd6c;
// GLOBAL: LEGOBATMAN 0x029dcd74
extern i32 g_unk029dcd74;
// GLOBAL: LEGOBATMAN 0x029dcd78
extern i32 g_unk029dcd78;
// GLOBAL: LEGOBATMAN 0x029dcd7c
extern i32 g_unk029dcd7c;
struct Unk6f5590Shaders;
// GLOBAL: LEGOBATMAN 0x029dcd80
extern Unk6f5590Shaders *g_unk029dcd80;
// GLOBAL: LEGOBATMAN 0x029dcd84
extern i32 g_unk029dcd84;
// GLOBAL: LEGOBATMAN 0x029dcd88
extern i32 g_unk029dcd88;
extern i32 g_unk029dcd8c;
extern i32 g_unk029dcd90;
extern i32 g_unk029dcd94;

// FUNCTION: LEGOBATMAN 0x006fcc80
extern "C" void Nu360MtlInit(void) {
  g_unk029dcd58 = Unk006fc310(2, g_unk00895b70, g_unk00895ca0);
  if (PCDeviceHardwareVertexProcessingPC > 1) {
    g_unk029dcd5c = Unk006fc310(2, g_unk00895d50, g_unk00895eb8);
  } else {
    g_unk029dcd5c = Unk006fc310(2, g_unk008960a8, g_unk00896208);
  }
  if (PCDeviceHardwareVertexProcessingPC > 1) {
    g_unk029dcd60 = Unk006fc310(2, g_unk008962e0, g_unk00896838);
  }
  g_unk029dcd64 = Unk006fc310(2, g_unk008962e0, g_unk00896708);
  if (PCDeviceHardwareVertexProcessingPC >= 4) {
    g_unk029dcd6c = Unk006fc310(2, g_unk00896b98, g_unk00896db8);
    g_unk029dcd68 = Unk006fc310(2, g_unk00896c48, g_unk00896db8);
  } else {
    g_unk029dcd6c = Unk006fc310(2, g_unk00896b98, g_unk00896fd8);
    g_unk029dcd68 = Unk006fc310(2, g_unk00896c48, g_unk00896fd8);
  }
  g_unk029dcd70 = Unk006fc310(2, g_unk008969a8, g_unk00896a58);
  g_unk029dcd74 = Unk006fc310(2, g_unk00873458, g_unk00896b08);
  g_unk029dcd78 = Unk006fc310(2, g_unk00897090, g_unk008971b8);
  if (PCDeviceHardwareVertexProcessingPC >= 4) {
    g_unk029dcd7c = Unk006fc310(2, g_unk008731b8, g_unk008972b0);
    (*(i32 *)&g_unk029dcd80) = Unk006fc310(2, g_unk008731b8, g_unk008733b0);
  }
  g_unk029dcd84 = Unk006fc310(2, g_unk008974f0, g_unk00897590);
  PCDeviceCreateVertexDeclaration(g_unk009a1df8, (void **)&g_unk029dcd8c);
  PCDeviceCreateVertexDeclaration(g_unk009a1dd8, (void **)&g_unk029dcd88);
  PCDeviceCreateVertexDeclaration(g_unk009a1db8, (void **)&g_unk029dcd90);
  Nu360DistortTex *tex = (Nu360DistortTex *)NuMemAllocFn(
      0x80, SOURCE_DIR "\\nu2api\\nu3d\\pc\\numtl_dlist.cpp", 0x14d);
  memset(tex, 0, 0x80);
  tex->image = g_unk009a1a80;
  tex->size = 0x338;
  g_unk029dcd94 = NuTexCreateNative((nunativetex_s *)tex);
}

// FUNCTION: LEGOBATMAN 0x006fce60
void FUN_006fce60(u32 *) { Nu360MtlInit(); }

// FUNCTION: LEGOBATMAN 0x006fce70
static i32 Unk_006fce70(const u8 *a, const u8 *b) {
  for (i32 i = 0; i < 16; i++) {
    if (a[i] != b[i])
      return 0;
  }
  return 1;
}

// Keeps Unk_006fce70 alive until its real caller is matched.
i32 Unk_InlineUser_006fce70(const u8 *a, const u8 *b) {
  return Unk_006fce70(a, b) + Unk_006fce70(b + 16, a + 16);
}

// FUNCTION: LEGOBATMAN 0x006fcea0
void Unk_006fcea0(char *unused) {}

// FUNCTION: LEGOBATMAN 0x006fceb0
void AnimationDiagnosticNoOp(void) {}

// FUNCTION: LEGOBATMAN 0x006fcec0
void Unk_006fcec0(void) {}

// FUNCTION: LEGOBATMAN 0x006fced0
void Unk_006fced0(void) {}

// FUNCTION: LEGOBATMAN 0x006fcee0
static __declspec(noinline) void Unk_006fcee0(NUMTX *mtx, NUVEC *eye,
                                              NUVEC *center, NUVEC *up) {
  NuMtxLookAtD3D(mtx, eye, center, up);
}

// Keeps Unk_006fcee0 alive and static until its caller is in this file.
void Unk_InlineUser_006fcee0(NUMTX *mtx, NUVEC *eye, NUVEC *center, NUVEC *up) {
  Unk_006fcee0(mtx, eye, center, up);
}

void NuMtxGetPerspectiveD3D(NUMTX *mtx, f32 *fovy, f32 *aspect, f32 *zNear,
                            f32 *zFar);

// FUNCTION: LEGOBATMAN 0x006fcf00
static __declspec(noinline) void
Nu3dIncludesMtxGetPerspective(NUMTX *mtx, f32 *fovy, f32 *aspect, f32 *zNear,
                              f32 *zFar) {
  NuMtxGetPerspectiveD3D(mtx, fovy, aspect, zNear, zFar);
}

// Keeps Nu3dIncludesMtxGetPerspective alive until its real caller is matched.
void Unk_InlineUser_006fcf00(NUMTX *mtx) {
  f32 fovy;
  f32 aspect;
  f32 zNear;
  f32 zFar;
  Nu3dIncludesMtxGetPerspective(mtx, &fovy, &aspect, &zNear, &zFar);
}

// GLOBAL: LEGOBATMAN 0x029f3f9c
extern i32 NuRndrDoingScreenGrab;

// FUNCTION: LEGOBATMAN 0x006fcf20
i32 Unk_006fcf20(void) { return NuRndrDoingScreenGrab; }

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006fd1d0
static void NuVecZeroInline(f32 *v);
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x006fd1e0
static void Nu3dIncludesMtxFlipZ(NUMTX *matrix) {
  matrix->m02 = -matrix->m02;
  matrix->m12 = -matrix->m12;
  matrix->m20 = -matrix->m20;
  matrix->m21 = -matrix->m21;
  matrix->m23 = -matrix->m23;
  matrix->m32 = -matrix->m32;
}

// Keeps Nu3dIncludesMtxFlipZ alive until its real caller is matched.
void Unk_InlineUser_006fd1e0(NUMTX *matrix) { Nu3dIncludesMtxFlipZ(matrix); }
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

// Keeps Unk_006fd2e0 alive until its real caller is matched.
void Unk_InlineUser_006fd2e0(NUVEC *a, NUVEC *b) {
  Unk_006fd2e0(a);
  Unk_006fd2e0(b);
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

// Keeps Unk_006fd310 alive until its real caller is matched.
void Unk_InlineUser_006fd310(NUVEC *direction, NUVEC4 *intensity) {
  Unk_006fd310(direction, intensity);
}

// Keeps SetGlobalsAndCall alive and static until its caller (0x00703f10) is in
// this file.
void Unk_InlineUser_006fd220(nuvec_s *a, nuvec_s *b, nuvec_s *c, nuvec_s *d,
                             nuvec_s *e, nuvec_s *f) {
  SetGlobalsAndCall(a, b, c, d, e, f);
}

// FUNCTION: LEGOBATMAN 0x006fd500
static void AnimQuatNegate(f32 *q) {
  _mm_store_ps(q, _mm_sub_ps(_mm_setzero_ps(), _mm_load_ps(q)));
}

// FUNCTION: LEGOBATMAN 0x006fd520
static f32 Vec4Dot(const f32 *a, const f32 *o) {
  __m128 b = _mm_mul_ps(_mm_load_ps(o), _mm_load_ps(a));
  __m128 t = _mm_add_ps(_mm_shuffle_ps(b, b, 0x4e), b);
  t = _mm_add_ss(_mm_shuffle_ps(t, t, 0xb1), t);
  return t.m128_f32[0];
}

// FUNCTION: LEGOBATMAN 0x006fd560
// from saga-pc nu2api/nu3d_includes.cpp
static void AnimQuatAlign(f32 *quat, const f32 *reference) {
  if (Vec4Dot(reference, quat) < 0.0f) {
    AnimQuatNegate(quat);
  }
}

// Keeps AnimQuatAlign (and Vec4Dot) alive, emitted out-of-line with the
// original's convention, until its real caller is matched.
void Unk_InlineUser_006fd560(f32 *quat, const f32 *reference) {
  AnimQuatAlign(quat, reference);
}

// FUNCTION: LEGOBATMAN 0x006fd5b0
// from saga-pc nu2api/nu3d_includes.cpp (AnimQuatLerp)
static void AnimQuatLerp(f32 *out, const f32 *a, const f32 *b, f32 fraction) {
  _mm_store_ps(out,
               _mm_add_ps(_mm_mul_ps(_mm_sub_ps(_mm_load_ps(b), _mm_load_ps(a)),
                                     _mm_set1_ps(fraction)),
                          _mm_load_ps(a)));
}

// Keeps AnimQuatLerp alive, emitted out-of-line with the original's
// convention, until its real caller is matched.
void Unk_InlineUser_006fd5b0(f32 *out, const f32 *a, const f32 *b,
                             f32 fraction) {
  AnimQuatLerp(out, a, b, fraction);
}

// FUNCTION: LEGOBATMAN 0x006fd5e0
static void VuVecNormaliseSse(f32 *out, f32 *src_) {
  __m128 v = _mm_load_ps(src_);
  __m128 sq = _mm_mul_ps(v, v);
  __m128 t = _mm_add_ps(_mm_shuffle_ps(sq, sq, 0x4e), sq);
  t = _mm_add_ps(_mm_shuffle_ps(t, t, 0xb1), t);
  __m128 inv = _mm_div_ss(_mm_load_ps((f32 *)&vumtx_identity), _mm_sqrt_ss(t));
  _mm_store_ps(out, _mm_mul_ps(_mm_shuffle_ps(inv, inv, 0), v));
}

// Keeps VuVecNormaliseSse alive, emitted out-of-line with the original's
// convention, until its real caller is matched.
void Unk_InlineUser_006fd5e0(f32 *out, f32 *src_) {
  VuVecNormaliseSse(out, src_);
}

// FUNCTION: LEGOBATMAN 0x006fd630
// from saga-pc nu2api/nu3d_includes.cpp (NuQuatMulAligned)
static void NuQuatMulAligned(f32 *out, const f32 *parent, const f32 *rotation) {
  __m128 p = _mm_load_ps(parent);
  __m128 q = _mm_load_ps(rotation);
  __m128 a = _mm_mul_ps(q, p);
  q = _mm_shuffle_ps(q, q, 0x1b);
  __m128 b = _mm_mul_ps(q, p);
  q = _mm_shuffle_ps(q, q, 0xb1);
  __m128 c = _mm_mul_ps(q, p);
  a = _mm_sub_ps(_mm_setzero_ps(), a);
  q = _mm_shuffle_ps(q, q, 0x1b);
  __m128 d = _mm_mul_ps(q, p);
  c = _mm_shuffle_ps(c, c, 0x36);
  d = _mm_shuffle_ps(d, d, 0x6c);
  b = _mm_shuffle_ps(b, b, 0xb4);
  __m128 t0 = _mm_unpacklo_ps(b, c);
  __m128 t1 = _mm_unpacklo_ps(d, a);
  b = _mm_unpackhi_ps(b, c);
  d = _mm_unpackhi_ps(d, a);
  c = _mm_movelh_ps(b, d);
  a = _mm_movelh_ps(t0, t1);
  a = _mm_add_ps(a, _mm_movehl_ps(t1, t0));
  a = _mm_add_ps(a, c);
  d = _mm_movehl_ps(d, b);
  _mm_store_ps(out, _mm_sub_ps(a, d));
}

// Keeps NuQuatMulAligned alive, emitted out-of-line with the original's
// convention, until its caller (0x0072c870) is matched.
void Unk_InlineUser_006fd630(f32 *out, const f32 *parent, const f32 *rotation) {
  NuQuatMulAligned(out, parent, rotation);
}

static __forceinline void NuVec4FabsStore(f32 &destination, f32 source) {
  union {
    f32 value;
    u32 bits;
  } storage;
  u32 bits;
  storage.value = source;
  bits = storage.bits;
  bits &= 0x7fffffff;
  storage.bits = bits;
  destination = storage.value;
}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006fd700
static f32 NuVecMagInline(f32 *v);

// FUNCTION: LEGOBATMAN 0x006fd730
static void NuVec4AbsPrivate(f32 *out, const f32 *in) {
  NuVec4FabsStore(out[0], in[0]);
  NuVec4FabsStore(out[1], in[1]);
  NuVec4FabsStore(out[2], in[2]);
  NuVec4FabsStore(out[3], in[3]);
}

// Keeps NuVec4AbsPrivate alive, emitted out-of-line with the original's
// convention, until its caller (0x00720f40) can call it across files.
void Unk_InlineUser_006fd730(f32 *out, const f32 *in) {
  NuVec4AbsPrivate(out, in);
}

// FUNCTION: LEGOBATMAN 0x006fd790
static void NuVecMinInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x006fd7a0
static void NuVecMaxInline(f32 *out, f32 *a, f32 *b);

// FUNCTION: LEGOBATMAN 0x006fd7b0
static void NuMtxCopyRaw(f32 *dst, f32 *src) {
  dst[0] = src[0];
  dst[1] = src[1];
  dst[2] = src[2];
  dst[3] = src[3];
  dst[4] = src[4];
  dst[5] = src[5];
  dst[6] = src[6];
  dst[7] = src[7];
  dst[8] = src[8];
  dst[9] = src[9];
  dst[10] = src[10];
  dst[11] = src[11];
  dst[12] = src[12];
  dst[13] = src[13];
  dst[14] = src[14];
  dst[15] = src[15];
}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006fd810
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x006fd870
static void NuVecMtxTransformInline(f32 *out, f32 *v, f32 *m);

struct VuVec { // size 0x10

  union { // size 0xc

    struct { // size 0xc
      f32 x; // 0x0
      f32 y; // 0x4
      f32 z; // 0x8
    };

    NUVEC xyz;
  }; // 0x0

  f32 w; // 0xc
#ifdef __cplusplus
  f32 Length();
  void SetOrigin();
  void SetUnitX();
  void SetUnitY();
  void SetUnitZ();
  f32 &Component(i32 index);
  VuVec DividedBy(f32 value) const;
  f32 Dot(const VuVec &other) const;
#endif
};

/* Unit-length copy of a direction, as a point (w = 1). */
static inline void VuVecNormalise(VuVec &destination, VuVec &source);

struct __declspec(align(16)) ScaleVec {
  f32 x, y, z, w;
  __forceinline ScaleVec(f32 s) : w(s) {}
};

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
i16 Unk_006fd100(f32 value) { return 0x4000 - NuASin(value); }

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
static __declspec(noinline) void Nu3dIncludesVecNeg(NUVEC *destination,
                                                    const NUVEC *source) {
  destination->x = -source->x;
  destination->y = -source->y;
  destination->z = -source->z;
}

// Keeps Nu3dIncludesVecNeg alive and static until its caller is in this file.
void Unk_InlineUser_006fd4b0(NUVEC *destination, const NUVEC *source) {
  Nu3dIncludesVecNeg(destination, source);
}

// FUNCTION: LEGOBATMAN 0x006fd4d0
static void NuVec4NormInline(f32 *out, f32 *v);
// FUNCTION: LEGOBATMAN 0x006fd4f0
static void NuVecCrossInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x006fd6b0
static f32 NuVecDotInline(f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x006fd6d0
static f32 NuVecMagSqrInline(f32 *v);

extern "C" nueffecttex_s *NuEffectTexCreate2D(i32 width, i32 height, i32 levels,
                                              i32 format, i32 usage);
i32 NuEffectTexGetLevels(nueffecttex_s *tex); // NuEffectTexGetLevels
void NuEffectTexDestroy(nueffecttex_s *tex);  // releases the effect texture
struct UnkRenderTexFilter;
struct UnkRenderTexWrap;
struct UnkGraphicsRenderTexture;
struct Unk006fe540Shaders;
struct Unk006fe5bloom { // bloom parameters, only the fields used here
  u32 pad0[7];
  f32 iterations; // 0x1c
  u32 pad20;
  f32 threshold; // 0x24
};

struct NU_POST_DOF_PARAMETERS {
  u32 unk0;
  f32 strength;      // 0x04
  f32 near_distance; // 0x08
  f32 far_distance;  // 0x0c
  i32 mode;          // 0x10
  i32 bias;          // 0x14
};

struct NuMainFilterGen : NuPostFilterGen {
  void SetFilterEnabled(i32 filter, bool enable);
  void SetDofParameters(const NU_POST_DOF_PARAMETERS *parameters);
  void SetBloomParameters(Unk006fe5bloom *parameters);
  void SetMotion(const NUMTX *previous, const NUMTX *current, f32 scale,
                 f32 maximum, f32 falloff);
  void Unk_006fdda0(i32 a, f32 b, f32 c, i32 d);
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void reset();
  void preprocessBlurTextures(nueffecttex_s *color, UnkRenderTexFilter *normal);
  void preprocessDofMotionBlur(UnkGraphicsRenderTexture *depth);

  // +8 (program) .. +0x18: the dof / motion blur shader variants
  Unk006fe540Shaders *program0c;
  Unk006fe540Shaders *program10;
  Unk006fe540Shaders *program14;
  Unk006fe540Shaders *program18;
  u8 pad1c[0x44 - 0x1c];
  nushaderprogram_s *program44; // 0x44
  nushaderprogram_s *program48; // 0x48
  u8 pad4c[4];
  Unk006fe540Shaders *program50; // 0x50
  u16 u54; // 0x54, saga's dof_enabled/bloom_enabled (one word store here)
  bool motion_blur_enabled;          // 0x56
  u8 u57;                            // 0x57
  i32 active_filter_count;           // 0x58
  nueffecttex_s *blur_texture;       // 0x5c
  nueffecttex_s *downsample_texture; // 0x60
  nueffecttex_s *texture64;          // 0x64
  i32 texture64_size;                // 0x68
  u32 texture64_levels;              // 0x6c
  f32 blur_gain;                     // 0x70
  u32 downsample_lod;                // 0x74
  f32 blur_radius;                   // 0x78
  Unk006fe5bloom *bloom;             // 0x7c
  f32 dof_strength;                  // 0x80
  f32 dof_near;                      // 0x84
  f32 dof_far;                       // 0x88
  f32 dof_blur;                      // 0x8c
  i32 dof_mode;                      // 0x90
  i32 dof_bias;                      // 0x94
  NUMTX motion_previous;             // 0x98
  NUMTX motion_current;              // 0xd8
  f32 motion_scale;                  // 0x118
  f32 motion_maximum;                // 0x11c
  f32 motion_falloff;                // 0x120
  i32 unk124;                        // 0x124
  f32 unk128;                        // 0x128
  f32 unk12c;                        // 0x12c
  i32 unk130;                        // 0x130
};

struct NuPostFilter : NuPostFilterGen {
  NuPostFilter();
  static void copy(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst,
                   i32 dst_level, nushaderprogram_s *program,
                   nueffecttex_s *extra);
  static void blur7x7(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst,
                      i32 dst_level, i32 a, i32 b, bool c, f32 scale,
                      nushaderprogram_s *program);
};

// FUNCTION: LEGOBATMAN 0x006fdb90
NuDataPortEntry::NuDataPortEntry() { refs = 0; }

// FUNCTION: LEGOBATMAN 0x006fdba0
NuDataPortEntry::~NuDataPortEntry() {}

// FUNCTION: LEGOBATMAN 0x006fdbb0
i32 NuDataPortEntry::IsKey(i32 v) { return u04 == v; }

// FUNCTION: LEGOBATMAN 0x006fdbc0
void NuDataPortEntry::Push(i32 v, i32 k) {
  ++refs;
  u04 = v;
  u00 = k;
}

struct Unk_006fdbe0_s {
  u8 unk_00[0x8];
  i32 value; // 0x8
  void Dec();
};

// FUNCTION: LEGOBATMAN 0x006fdbe0
void Unk_006fdbe0_s::Dec() { --value; }

struct Unk_006fdbf0_s {
  u8 unk_00[0x8];
  i32 value; // 0x8
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006fdbf0
i32 Unk_006fdbf0_s::Get() { return value; }

struct Unk_006fdc00_s {
  i32 value; // 0x0
  void Set(i32 v);
};

// FUNCTION: LEGOBATMAN 0x006fdc00
void Unk_006fdc00_s::Set(i32 v) { value = v; }

struct Unk_006fdc10_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006fdc10
i32 Unk_006fdc10_s::Get() { return value; }

struct Unk_006fdc60_s {
  struct Entry {
    i32 value;
    i32 unk_04[2];
  };
  i32 Unk_006fdc60(i32 i);
  Entry *Unk_006fdc20(i32 i);
  void Unk_006fdc40(i32 i, i32 v);
};

// FUNCTION: LEGOBATMAN 0x006fdc20
Unk_006fdc60_s::Entry *Unk_006fdc60_s::Unk_006fdc20(i32 i) {
  Entry *e = &((Entry *)this)[i];
  --e->unk_04[1];
  return e;
}

// FUNCTION: LEGOBATMAN 0x006fdc40
void Unk_006fdc60_s::Unk_006fdc40(i32 i, i32 v) {
  ((Entry *)this)[i].value = v;
}

// FUNCTION: LEGOBATMAN 0x006fdc60
i32 Unk_006fdc60_s::Unk_006fdc60(i32 i) { return ((Entry *)this)[i].value; }

// FUNCTION: LEGOBATMAN 0x006fdc70
u8 Unk_006fdc70(void) { return 0; }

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
void NuMainFilterGen::SetBloomParameters(Unk006fe5bloom *parameters) {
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

// Keeps Unk_006fddd0 alive and static until its caller is in this file.
i32 Unk_InlineUser_006fddd0(const Unk_006fddd0_s *left,
                            const Unk_006fddd0_s *right) {
  return Unk_006fddd0(left, right);
}

// FUNCTION: LEGOBATMAN 0x006fddf0
void __fastcall Unk_006fddf0(nueffecttex_s *tex) { NuEffectTexDestroy(tex); }

// FUNCTION: LEGOBATMAN 0x006fde00
u32 __fastcall Unk_006fde00(nueffecttex_s *tex) {
  return NuEffectTexGetLevels(tex);
}

struct UnkGraphicsRenderTexture;
void PCGraphicsEffectTextureSetLowNibbles(nueffecttex_s *tex, u32 low,
                                          u32 high);
struct Unk_006fde10_s {
  void SetLowNibbles(u32 low, u32 high);
};

// FUNCTION: LEGOBATMAN 0x006fde10
void Unk_006fde10_s::SetLowNibbles(u32 low, u32 high) {
  PCGraphicsEffectTextureSetLowNibbles((nueffecttex_s *)this, low, high);
}

void PCGraphicsEffectTextureSetSamplerExtra(nueffecttex_s *tex, i32 value);
struct Unk_006fde30_s {
  void SetSamplerExtra(i32 value);
};

// FUNCTION: LEGOBATMAN 0x006fde30
void Unk_006fde30_s::SetSamplerExtra(i32 value) {
  PCGraphicsEffectTextureSetSamplerExtra((nueffecttex_s *)this, value);
}

// FUNCTION: LEGOBATMAN 0x006fde50
i32 Unk_006fde50(void) { return PCDeviceHardwareVertexProcessingPC; }

struct UnkGraphicsRenderTexture;
u32 *PCGraphicsEffectTextureSampler(UnkGraphicsRenderTexture *texture);
void PCGraphicsSetSamplerTuple(u32 stage, const u32 *tuple);
void PCGraphicsBindEffectTexture(struct PCEffectTexView *texture, u32 stage);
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

// Keeps FUN_006fdec0 alive and static until its caller is in this file.
void Unk_InlineUser_006fdec0(i32 p) { FUN_006fdec0(p); }
extern "C" void PCDeviceSetPixelShader(void *shader);
extern "C" void PCDeviceSetVertexShader(void *shader);
extern void *g_nutex_029dcbec;
extern void *g_nutex_029dcbf0;

struct NuTexMat16;
// GLOBAL: LEGOBATMAN 0x00b109d0
extern NuTexMat16 g_unk00b109d0;

// FUNCTION: LEGOBATMAN 0x006fded0
u8 *Unk_006fded0(void) { return ((u8 *)&g_unk00b109d0); }

// GLOBAL: LEGOBATMAN 0x029965b0
extern NUMTX g_unk029965b0;

// FUNCTION: LEGOBATMAN 0x006fdee0
NUMTX *Unk_006fdee0(void) { return &g_unk029965b0; }

struct NuTexMat16;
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

// Keeps Unk_006fdf00 alive until its real caller is matched.
void Unk_InlineUser_006fdf00(const NUVEC4 *tint) { Unk_006fdf00(tint); }

// GLOBAL: LEGOBATMAN 0x009a1a7c
extern i32 g_unk009a1a7c;
extern "C" void PCDeviceSetRenderState(i32 state, u32 value);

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

// Keeps Unk_006fdf30 alive and static until its real caller is matched.
void Unk_InlineUser_006fdf30(i32 mode) { Unk_006fdf30(mode); }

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

// Keeps Unk_006fe030 alive and static until its real caller is matched.
void Unk_InlineUser_006fe030(i32 mode) { Unk_006fe030(mode); }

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

// Keeps Unk_006fe2d0 alive until its real caller is matched.
void Unk_InlineUser_006fe2d0(i32 mode) { Unk_006fe2d0(mode); }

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

// Keeps Unk_006fe360 alive and static until its real caller is matched.
void Unk_InlineUser_006fe360(i32 mode, u32 value) { Unk_006fe360(mode, value); }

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

// Keeps Unk_006fe4a0 alive until its real caller is matched.
void Unk_InlineUser_006fe4a0(i32 mode) { Unk_006fe4a0(mode); }

i32 Unk_006e5eb0(void);

struct Unk_006fe4e0_s {
  i32 Call(i32 a, i32 b, i32 c);
};

// FUNCTION: LEGOBATMAN 0x006fe4e0
i32 Unk_006fe4e0_s::Call(i32 a, i32 b, i32 c) {
  return ((i32 (*)(Unk_006fe4e0_s *, i32, i32, i32))Unk_006e5eb0)(this, a, b,
                                                                  c);
}

extern "C" void PCDeviceSetVertexShaderConstantsF(u32 reg, const f32 *data,
                                                  u32 count);
extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data,
                                                 u32 count);

// FUNCTION: LEGOBATMAN 0x006fe500
static void Unk_006fe500(u32 reg, const f32 *data, i32 floats) {
  PCDeviceSetVertexShaderConstantsF(reg, data, (floats + 3) / 4);
}

// FUNCTION: LEGOBATMAN 0x006fe520
static void Unk_006fe520(u32 reg, const f32 *data, i32 floats) {
  PCDeviceSetPixelShaderConstantsF(reg, data, (floats + 3) / 4);
}

// Keeps Unk_006fe500 and Unk_006fe520 alive until their real callers are
// matched.
void Unk_InlineUser_006fe500(u32 reg, const f32 *data, i32 floats) {
  Unk_006fe500(reg, data, floats);
  Unk_006fe500(reg + 1, data + 4, floats + 1);
  Unk_006fe520(reg, data, floats);
  Unk_006fe520(reg + 1, data + 4, floats + 1);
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

struct PCEffectTexView;
// GLOBAL: LEGOBATMAN 0x029dcc0c
extern PCEffectTexView *g_unk029dcc0c;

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

extern "C" void PCDeviceSetVertexShaderConstantsF(u32 reg, const f32 *data,
                                                  u32 count);
void PCGraphicsEffectTextureSetFilterFields(nueffecttex_s *tex, i32 first,
                                            i32 second, i32 third);
void PCGraphicsEffectTextureSetWrapFields(nueffecttex_s *tex, i32 first,
                                          i32 second);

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

extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data,
                                                 u32 count);
void FUN_006f4a80(struct Unk006f4a80Tex *color, struct Unk006f4a80Tex *depth,
                  u32 level);
void FUN_006e84a0();
extern NUMTX g_unk029965b0;
// GLOBAL: LEGOBATMAN 0x009a7630
extern f32 g_unk009a7630;

// FUNCTION: LEGOBATMAN 0x006fe8b0
// from saga-pc nu2api/nu3d_includes.cpp
void NuMainFilterGen::preprocessDofMotionBlur(UnkGraphicsRenderTexture *depth) {
  Unk006fe540Shaders *shaders;
  if (*(u8 *)&u54 != 0) {
    if (dof_bias == 1) {
      shaders = motion_blur_enabled ? program18 : program14;
    } else {
      shaders = motion_blur_enabled ? program10 : (Unk006fe540Shaders *)program;
    }
  } else {
    shaders = program0c;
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

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_numainfilter_gen_unk(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[3] = NuFdiv(a, v[4]);
  v[5] = NuFsign(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
  NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_numainfilter_gen_unk(f32 *v, f32 a, i32 i) {
  NuMtxCopyInline(v + 32, v + 16);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_3_numainfilter_gen_unk(f32 *v, f32 a, i32 i) {
  v[48] = NuVecMagInline(v);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_4_numainfilter_gen_unk(f32 *v, f32 a, i32 i) {
  NuVecZeroInline(v + 80);
}

// Keeps the vector add/sub copies above alive.
void Unk_InlineUser_AddSub_006fd450(f32 *v) {
  NuVecAddInline(v, v + 4, v + 8);
  NuVecSubInline(v, v + 4, v + 8);
}

// Keeps the vector dot/magnitude copies above alive.
void Unk_InlineUser_Dot_006fd6b0(f32 *v) {
  v[12] = NuVecDotInline(v, v + 4);
  v[13] = NuVecMagSqrInline(v);
}

// Keeps the vector wrapper copies above alive.
void Unk_InlineUser_VecWrap_006fd4d0(f32 *v) {
  NuVec4NormInline(v, v + 4);
  NuVecCrossInline(v, v + 4, v + 8);
  NuVecMinInline(v, v + 4, v + 8);
  NuVecMaxInline(v, v + 4, v + 8);
  NuVecMtxTransformInline(v, v + 4, v + 8);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_006fd440(f32 *v, i32 i) { NuVec4ZeroW1Inline(v + 12); }

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_006fda90(f32 *v, i32 i) { NuPrim2DAddCLR((u32)i); }

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_006fdb00(f32 *v, i32 i) {
  NuPrim2DAddUVInline(v[0], v[1]);
  NuPrim2DAddXYZInline(v[0], v[1], v[2]);
  NuPrimPushCoordSystemInline(i);
  NuPrimPopCoordSystemInline();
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

// Keeps Unk_006fec20 alive and static until its caller is in this file.
void Unk_InlineUser_006fec20(i32 *width, i32 *height) {
  Unk_006fec20(width, height);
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

struct Unk897c70Filter : NuPostFilterGen {
  Unk897c70Filter();
  virtual void initResources();
  virtual void destroyResources();
  virtual void reset();
  virtual void Unk24(i32 a);
};

// FUNCTION: LEGOBATMAN 0x006ff0b0
inline Unk897c70Filter::Unk897c70Filter() {}

// NuPostFilterGen's destructor body, as emitted for five filters' destructors.
// FUNCTION: LEGOBATMAN 0x006ff0c0
void __fastcall Unk_006ff0c0(NuPostFilterGen *self) {
  self->NuPostFilterGen::~NuPostFilterGen();
}

// FUNCTION: LEGOBATMAN 0x006ff0d0
void __fastcall Unk_006ff0d0(NuPostFilterGen *self) {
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

extern u32 NuPostEffectInitialisedFlags;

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
  u8 pad0c[0x14 - 0xc];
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

struct nueffecttex_s;
extern "C" nueffecttex_s *NuEffectTexCreate2D(i32 width, i32 height, i32 levels,
                                              i32 format, i32 usage);
extern u32 g_unk009a18ec;
extern u32 g_unk009a18e8;

extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data,
                                                 u32 count);
extern "C" void PCDisplayHandlerSetZModeHook(i32 mode);
void FUN_006e84a0();

struct NuMainFilter {
  void FUN_006e8570(i32 width, i32 height);
};
struct NuSpeedBlurFilter {
  void FUN_006e8ca0(i32 width, i32 height);
};
struct NuProcessColourFilter {
  void FUN_006e8ce0(i32 width, i32 height);
};
struct NuDeferredFilter {
  void FUN_006e8810(i32 width, i32 height);
};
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
Unk6ff680Dst g_unk02a109b0;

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

void FUN_006f49e0(i32 mode);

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

struct Unk_006ffa40_s {
  NuDataPortEntry entries[256];
  Unk_006ffa40_s();
  ~Unk_006ffa40_s();
};

// FUNCTION: LEGOBATMAN 0x006ffa20
Unk_006ffa40_s::Unk_006ffa40_s() {}

// FUNCTION: LEGOBATMAN 0x006ffa40
Unk_006ffa40_s::~Unk_006ffa40_s() {}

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

struct UnkRenderTexFilter;
i32 PCGraphicsEffectTextureWidth(struct GRAPHICS_RENDER_TEXTURE *texture_);
i32 PCGraphicsEffectTextureHeight(struct GRAPHICS_RENDER_TEXTURE *texture_);

void Unk_006e5fc0(void *p);
i32 Unk_006e5ec0(void *p);
i32 Unk_006e5ed0(void *p);

void NuEffectTexDestroy(nueffecttex_s *p);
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

extern "C" void PCGraphicsEffectTextureDimensions(void *info, void *tex, i32 *a,
                                                  i32 *b);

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

static __forceinline void PostBlurTapSet(UnkPostBlurVec4 *v, f32 x, f32 y,
                                         f32 z, f32 w) {
  v->x = x;
  v->y = y;
  v->z = z;
  v->w = w;
}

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
      PostBlurTapSet(&horizontal[0], dx * offset, 0, .34f, 0);
      PostBlurTapSet(&vertical[0], 0, dy * offset, .34f, 0);
      PostBlurTapSet(&horizontal[1], dx, 0, .18f, 0);
      PostBlurTapSet(&vertical[1], 0, dy, .18f, 0);
      PostBlurTapSet(&horizontal[2], (f32)(dx * 2.0), 0, .10f, 0);
      PostBlurTapSet(&vertical[2], 0, (f32)(dy * 2.0), .10f, 0);
      PostBlurTapSet(&horizontal[3], (f32)(dx * 3.0), 0, .05f, 0);
      PostBlurTapSet(&vertical[3], 0, (f32)(dy * 3.0), .05f, 0);
      PostBlurTapSet(&horizontal[4], (f32) - (dx * (offset + 1.0)), 0, .18f, 0);
      PostBlurTapSet(&vertical[4], 0, (f32) - (dy * (offset + 1.0)), .18f, 0);
      PostBlurTapSet(&horizontal[5], (f32) - (dx * 2.0), 0, .10f, 0);
      PostBlurTapSet(&vertical[5], 0, (f32) - (dy * 2.0), .10f, 0);
      PostBlurTapSet(&horizontal[6], (f32) - (dx * 3.0), 0, .05f, 0);
      PostBlurTapSet(&vertical[6], 0, (f32) - (dy * 3.0), .05f, 0);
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
      PostBlurTapSet(&horizontal[0], dx * offset, 0, .34f, 0);
      PostBlurTapSet(&vertical[0], 0, dy * offset, .34f, 0);
      PostBlurTapSet(&horizontal[1], (f32)(dx * step), 0, .18f, 0);
      PostBlurTapSet(&vertical[1], 0, dy, .18f, 0);
      PostBlurTapSet(&horizontal[2], (f32)(dx * 2.0), 0, .10f, 0);
      PostBlurTapSet(&vertical[2], 0, (f32)(dy * 2.0), .10f, 0);
      PostBlurTapSet(&horizontal[3], (f32)(dx * 3.0), 0, .05f, 0);
      PostBlurTapSet(&vertical[3], 0, (f32)(dy * 3.0), .05f, 0);
      PostBlurTapSet(&horizontal[4], (f32) - (dx * (offset + step)), 0, .18f,
                     0);
      PostBlurTapSet(&vertical[4], 0, (f32) - (dy * (offset + step)), .18f, 0);
      PostBlurTapSet(&horizontal[5], (f32) - (dx * 2.0), 0, .10f, 0);
      PostBlurTapSet(&vertical[5], 0, (f32) - (dy * 2.0), .10f, 0);
      PostBlurTapSet(&horizontal[6], (f32) - (dx * 3.0), 0, .05f, 0);
      PostBlurTapSet(&vertical[6], 0, (f32) - (dy * 3.0), .05f, 0);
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
void Unk897c70Filter::initResources() {}

// FUNCTION: LEGOBATMAN 0x007012d0
void Unk897c70Filter::destroyResources() {}

// FUNCTION: LEGOBATMAN 0x007012e0
void Unk897c70Filter::Unk24(i32 a) {}

// FUNCTION: LEGOBATMAN 0x007012f0
void Unk897c70Filter::reset() {}

// Keeps the header-inline copies above alive until their real callers are
// matched.
#pragma inline_depth(0)
NuPostFilterGen *Unk_InlineUser_006ff0b0() { return new Unk897c70Filter; }
#pragma inline_depth()
