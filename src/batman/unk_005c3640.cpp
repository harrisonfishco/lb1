// batman/unk_005c3640.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/emptystring_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "worldinfo_unk.h"
#include <string.h>
// GLOBAL: LEGOBATMAN 0x009607d0
f32 g_unk009607d0[4] = {1.0f, 0.0f, 0.0f, 1.0f};
// GLOBAL: LEGOBATMAN 0x00960820
f32 g_unk00960820[4] = {0.0f, 0.0f, 0.0f, 1.0f};
// GLOBAL: LEGOBATMAN 0x00960870
f32 g_unk00960870[4] = {1.0f, 1.0f, 0.0f, 1.0f};
// GLOBAL: LEGOBATMAN 0x00960880
u8 g_unk00960880 = 8;
// This TU's header static (Mac `_NuASin` 't'); body in nuinline_unk.h.
// FUNCTION: LEGOBATMAN 0x005c3640
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x005c3660
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x005c3690
static i16 NuASin(f32 sin);
// FUNCTION: LEGOBATMAN 0x005c37d0
static i16 NuACos(f32 cos);
// FUNCTION: LEGOBATMAN 0x005c37f0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005c3890
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005c38a0
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x005c38c0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x005c38e0
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x005c3900
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x005c3920
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
// FUNCTION: LEGOBATMAN 0x005c3940
static void NuVec4NormInline(f32 *out, f32 *v);
// FUNCTION: LEGOBATMAN 0x005c3960
static void NuVecCrossInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x005c3970
static f32 NuVecDotInline(f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x005c3990
static f32 NuVecMagSqrInline(f32 *v);
// FUNCTION: LEGOBATMAN 0x005c39c0
static f32 NuVecMagInline(f32 *v);
// FUNCTION: LEGOBATMAN 0x005c39f0
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x005c3a50
static void NuVecMtxTransformInline(f32 *out, f32 *v, f32 *m);
// FUNCTION: LEGOBATMAN 0x005c3a60
static void NuMtxSetTransInline(f32 *m, f32 *v);
// FUNCTION: LEGOBATMAN 0x005c3a80
static void NuMtxSetRotX3x3Inline(f32 *m, i32 a);
// FUNCTION: LEGOBATMAN 0x005c3af0
static void NuMtxSetRotY3x3Inline(f32 *m, i32 a);
// FUNCTION: LEGOBATMAN 0x005c3b60
static void NuMtxMulAffineInline(f32 *dst, f32 *a, f32 *b);

// SYNTHETIC: LEGOBATMAN 0x005c3d90 VuVec::operator^
void Unk_InlineUser_VuVec_005c3d90(VuVec *a, const VuVec *b) { *a = *a ^ *b; }

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005c3640(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
  v[3] = NuACos(a);
  NuVecAddInline(v, v + 4, v + 8);
  NuVecSubInline(v, v + 4, v + 8);
  v[12] = NuVecDotInline(v, v + 4);
  v[13] = NuVecMagSqrInline(v);
  NuVec4NormInline(v, v + 4);
  NuVecCrossInline(v, v + 4, v + 8);
  NuVecMtxTransformInline(v, v + 4, v + 8);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_005c3a60(f32 *v, i32 i) {
  NuMtxSetTransInline(v + 16, v);
}

struct Blk64 {
  int d[16];
};

struct Blk64Holder {
  Blk64 b;
  Blk64Holder &operator=(const Blk64Holder &o);
};

// FUNCTION: LEGOBATMAN 0x005c3dd0
Blk64Holder &Blk64Holder::operator=(const Blk64Holder &o) {
  b = o.b;
  return *this;
}

typedef struct vufnt_s VUFNT;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];
// GLOBAL: LEGOBATMAN 0x00ab39cc
VUFNT *InteractiveDisplayQFont3DZ = 0;

struct CHARACTERDATA_s {
  u8 pad0[4];
  u32 model_flags; // 0x04
  u8 pad8[0x16 - 8];
  i16 icon_special; // 0x16
  u8 pad18[0x48 - 0x18];
};

struct CHARACTERDATA;
// GLOBAL: LEGOBATMAN 0x00acb81c
extern CHARACTERDATA *CDataList;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).

// Header static (copies at 0x5129a0, 0x5145f0, 0x60fc10, 0x671e10): dst =
// a * b with an affine result (column 3 = 0, 0, 0, 1), through a 16-byte
// aligned temporary.

// Two 16-byte float types with their copy assignment out of line.
struct Unk005c3d20Vec4 {
  f32 x, y, z, w;
  Unk005c3d20Vec4 &operator=(const Unk005c3d20Vec4 &v);
};

// FUNCTION: LEGOBATMAN 0x005c3d20
Unk005c3d20Vec4 &Unk005c3d20Vec4::operator=(const Unk005c3d20Vec4 &v) {
  x = v.x;
  y = v.y;
  z = v.z;
  w = v.w;
  return *this;
}

struct Unk005c3d40Vec4 {
  f32 x, y, z, w;
  Unk005c3d40Vec4 &operator=(const Unk005c3d40Vec4 &v);
};

// FUNCTION: LEGOBATMAN 0x005c3d40
Unk005c3d40Vec4 &Unk005c3d40Vec4::operator=(const Unk005c3d40Vec4 &v) {
  x = v.x;
  y = v.y;
  z = v.z;
  w = v.w;
  return *this;
}

// FUNCTION: LEGOBATMAN 0x005c3df0
void Unk_005c3df0(void) {}

// SYNTHETIC: LEGOBATMAN 0x005c3d60 VuVec::operator/=

// SYNTHETIC: LEGOBATMAN 0x005c3dc0 VuMtx::SetRotX

extern "C" void *NuSpecialGetMtl(nuhspecial_s *special, int index);

struct IDMTL_s {
  u8 pad0[0x74];
  u16 tid; // 0x74
};

struct VuVec;
struct numtl_s;

struct IDVEC_s {
  f32 x, y, z, w;
};

struct __declspec(align(16)) IDVEC2_s {
  f32 x, y, z, w;
};
struct IDSub0 {
  u8 pad[0x10];
};
struct InteractiveDisplay {
  static void *GetFirstSpecialMaterial(nugscn_s *scene, char *name);
  void RenderSquare(VuVec const &pos, f32 size, u32 const &colour, numtl_s *mtl,
                    f32 depth) const;
  i32 Unk005c3ed0(WORLDINFO_s *world);
  void UpdateWhiteNoise(f32 dt);
  void RenderWhiteNoise(f32 alpha) const;
  void UpdateInGameSurfaceData();

  // vtable 0x0085d75c, see src/batman/unk_004f6ca0.cpp
  virtual void InitializePerm(char *name, variptr_u *buf, variptr_u *end); // 0
  virtual void InitializeLevel(WORLDINFO_s *world);                        // 1
  virtual void ActivateLevel(WORLDINFO_s *world);                          // 2
  virtual void DumpLevel(WORLDINFO_s *world);                              // 3
  virtual i32 GetDoesLevelLoadRender() const;                              // 4
  virtual const char *GetClassNameA() const;                               // 5
  virtual i32 GetUsesStrobePattern() const;                                // 6
  virtual i32 GetUsesWhiteNoise() const;                                   // 7
  virtual i32 GetUsesInterlacePattern() const;                             // 8
  virtual i32 GetUsesOverlayTexture() const;                               // 9
  virtual void Update(f32 dt);                                             // 10
  virtual void Render();                                                   // 11
  virtual i32 ShouldUpdate() const;                                        // 12
  virtual i32 IsVisible() const;                                           // 13
  virtual i32 RenderWhenPaused() const;                                    // 14
  virtual i32 IsCameraTarget() const;                                      // 15
  virtual i32 IsInteractiveMode() const;                                   // 16
  virtual f32 GetDisplayAspectRatio() const;                               // 17
  virtual void LoadSettings(char *name);                                   // 18
  virtual f32 GetTextScaleMultiplier() const;                              // 19
  virtual void Unk005c6df0(f32 *pos, f32 *target);                         // 20
  virtual i32 IsCameraTransitioning() const;                               // 21

  void UpdateBackgroundAlpha(f32 dt);
  void *GetCharacterIconMaterial(WORLDINFO_s *world, i32 character,
                                 i32 alt) const;
  void Unk005c5e50(i32 slot, f32 x, f32 y, f32 depth, f32 h, i32 frame,
                   f32 alpha, f32 alpha2, i32 u0, i32 u1);
  i32 RenderText(char *str, f32 *pos, f32 lh, i32 p5, u8 p6, u8 p7, u8 p8,
                 u8 p9, u8 wrap, i32 nodraw);
  void Unk005c5070(f32 *c, f32 r, f32 width, i32 segs, void *mtl, u32 colour);
  void RenderSolidCircle(IDVEC2_s *c, f32 r, i32 segs, void *mtl, u32 colour);
  void Unk005c5660(f32 *pts, i32 count, i32 p3, f32 width, f32 p5, void *mtl,
                   u32 colour, i32 closed, i32 aspect, f32 *cap_a, f32 *cap_b);
  void Unk005c7400(f32 *a, f32 *b, f32 f, i32 c, void *d, f32 *e, f32 *g);
  void *GetFrameMaterial(WORLDINFO_s *world, i32 index) const;
  void Unk005c3f20(const IDVEC_s &v);
  static const char *Unk005c3f50();
  char *Unk005c3f60();
  IDMTL_s *Unk005c3f70() const;
  char *Unk005c3f80();
  void RenderStrobePattern();
  void RenderInterlacePattern();
  void RenderOverlay();
  void RenderBackground(u8 p2, u8 p3, u8 p4, numtl_s *mtl);
  u8 Unk005c3f90() const;
  void Unk005c47e0(IDVEC2_s *pos, IDVEC2_s *size, u32 colour, numtl_s *mtl,
                   f32 depth, i32 flag) const;
  void RenderRectangle(IDVEC2_s *pos, f32 a, f32 b, u32 *colour, numtl_s *mtl,
                       f32 depth) const;
  void Unk005c3fd0(void *a, void *b);
  __declspec(noinline) void Unk005c45a0(f32 x, f32 y, f32 z) const;

  u8 pad4[0x10 - 4];
  char level_name[0x40];      // 0x010
  char transition_name[0x40]; // 0x050
  nuhspecial_s special90;     // 0x090
  f32 f9c;                    // 0x09c
  f32 fa0;                    // 0x0a0
  u8 pad0a4[0xb0 - 0xa4];
  f32 vb0[4];    // 0x0b0
  f32 vc0[4];    // 0x0c0
  IDSub0 sub0d0; // 0x0d0
  f32 e0[4];     // 0x0e0
  f32 f0[4];     // 0x0f0
  IDVEC_s v100;  // 0x100
  f32 v110[4];   // 0x110
  f32 m120[16];  // 0x120
  f32 m160[16];  // 0x160
  f32 f1a0;      // 0x1a0
  u8 pad1a4[0x1b0 - 0x1a4];
  f32 v1b0[4];               // 0x1b0
  f32 v1c0[4];               // 0x1c0
  f32 v1d0[4];               // 0x1d0
  f32 v1e0[4];               // 0x1e0
  f32 v1f0[4];               // 0x1f0
  IDVEC_s v200;              // 0x200
  IDVEC_s v210;              // 0x210
  f32 f220;                  // 0x220
  i32 i224;                  // 0x224
  i32 i228;                  // 0x228
  f32 f22c;                  // 0x22c
  i32 i230;                  // 0x230
  f32 f234;                  // 0x234
  f32 f238;                  // 0x238, strobe phase
  char texture_name_a[0x40]; // 0x23c
  char texture_name_b[0x40]; // 0x27c
  IDMTL_s *mtl_a;            // 0x2bc
  IDMTL_s *mtl_b;            // 0x2c0
  IDMTL_s *interlace_mtl;    // 0x2c4
  IDMTL_s *strobe_mtl;       // 0x2c8
  IDMTL_s *white_noise_mtl;  // 0x2cc
  u16 noise[50];             // 0x2d0
  f32 f334;                  // 0x334
  f32 f338;                  // 0x338
  i32 i33c;                  // 0x33c
};

struct IDWorldScene_s {
  u8 pad0[0x140];
  nugscn_s *scene; // 0x140
};

i32 NuSpecialExistsFn(nuhspecial_s *sp);
// FUNCTION: LEGOBATMAN 0x005c3e00
static __declspec(noinline) void NuPrim2DAddCLR(u32 c);
// FUNCTION: LEGOBATMAN 0x005c3e70
static void NuPrim2DAddUVInline(f32 u, f32 v);
// FUNCTION: LEGOBATMAN 0x005c3e90
static void NuPrim2DAddXYZInline(f32 x, f32 y, f32 z);

// FUNCTION: LEGOBATMAN 0x005c3ed0
i32 InteractiveDisplay::Unk005c3ed0(WORLDINFO_s *world) {
  nuhspecial_s *sp = &special90;
  if (!NuSpecialExistsFn(sp) || ((IDWorldScene_s *)world)->scene != sp->scene) {
    if (!NuSpecialFind(((IDWorldScene_s *)world)->scene, sp, transition_name,
                       1))
      return 0;
  }
  return 1;
}

class HiresTextureManager {
public:
  i32 GetTexture_Internal(char *name, WORLDINFO_s *world);

  // GLOBAL: LEGOBATMAN 0x00ad2d78
  static HiresTextureManager m_oSingleton;
};

void NuMtlUpdate(numtl_s *mtl);

// FUNCTION: LEGOBATMAN 0x005c3f20
void InteractiveDisplay::Unk005c3f20(const IDVEC_s &v) {
  v100.x = v.x;
  v100.y = v.y;
  v100.z = v.z;
  v100.w = v.w;
}

// FUNCTION: LEGOBATMAN 0x005c3f50
const char *InteractiveDisplay::Unk005c3f50() {
  return "stuff/interactivedisplay/common/interlacepattern";
}

// FUNCTION: LEGOBATMAN 0x005c3f60
char *InteractiveDisplay::Unk005c3f60() { return texture_name_a; }

// FUNCTION: LEGOBATMAN 0x005c3f70
IDMTL_s *InteractiveDisplay::Unk005c3f70() const { return mtl_a; }

// FUNCTION: LEGOBATMAN 0x005c3f80
char *InteractiveDisplay::Unk005c3f80() { return texture_name_b; }

// FUNCTION: LEGOBATMAN 0x005c3f90
u8 InteractiveDisplay::Unk005c3f90() const { return (u8)(f234 * 128.0f); }

void NuCameraTransformScreenClip(NUVEC *screen, NUVEC *world, i32 count,
                                 NUMTX *matrix);

// FUNCTION: LEGOBATMAN 0x005c3fd0
void InteractiveDisplay::Unk005c3fd0(void *a, void *b) {
  NuCameraTransformScreenClip((nuvec_s *)a, (nuvec_s *)b, 1, 0);
}

// FUNCTION: LEGOBATMAN 0x005c3ff0
void InteractiveDisplay::DumpLevel(WORLDINFO_s *world) {
  if (NuStrICmp((char *)world, level_name) == 0) {
    if (GetUsesInterlacePattern() && interlace_mtl != 0) {
      interlace_mtl->tid = 0;
      NuMtlUpdate((numtl_s *)interlace_mtl);
    }
    if (mtl_a != 0) {
      mtl_a->tid = 0;
      NuMtlUpdate((numtl_s *)mtl_a);
    }
    if (mtl_b != 0) {
      mtl_b->tid = 0;
      NuMtlUpdate((numtl_s *)mtl_b);
    }
    i228 = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x005c4080
void *InteractiveDisplay::GetFirstSpecialMaterial(nugscn_s *scene, char *name) {
  nuhspecial_s special;
  NuSpecialFind(scene, &special, name, 0);
  return NuSpecialGetMtl(&special, 0);
}

extern WORLDINFO_s *WORLD;

unsigned int NuRandInt(void);

struct IDProj {
  u32 pad0[0x9c / 4];
  f32 f9c, fa0;
  u32 pad1[3];
  f32 pos[3];
  u32 pad2;
  f32 c[3];
  u32 pad3;
  f32 d[3];
  u32 pad4;
  f32 e[3];
  u32 pad5;
  f32 fallback[4];
  u32 pad6[4];
  f32 g[3];
  u32 pad7[0x94 / 4];
  f32 pos2[3];
  u32 pad8;
  f32 c2[3];
  u32 pad9;
  f32 d2[3];
  u32 pad10;
  f32 e2[3];
  u32 pad11;
  f32 g2[3];
  void Unk005c40b0(f32 *out, f32 *in);
  void Unk005c4310(f32 *out, f32 x, f32 y, f32 z);
  void Unk005c4550(f32 *screen, f32 x, f32 y, f32 z);
};

// FUNCTION: LEGOBATMAN 0x005c40b0
void IDProj::Unk005c40b0(f32 *out, f32 *in) {
  f32 len = e[0] * e[0] + e[1] * e[1] + e[2] * e[2];
  if (f9c != 0.0f && fa0 != 0.0f && len != 0.0f) {
    __declspec(align(16)) f32 v[4];
    __declspec(align(16)) f32 p[4];
    __declspec(align(16)) f32 a[4];
    NuVecScaleInline(v, d, in[1]);
    NuVecScaleInline(a, c, in[0]);
    NuVecAddInline(p, a, v);
    NuVecSubInline(v, g, p);
    NuVecNorm((nuvec_s *)v, (nuvec_s *)v);
    f32 inv = 1.0f / NuVecDotInline(v, e);
    NuVecScaleInline(v, v, inv);
    __declspec(align(16)) f32 r[4];
    NuVecAddInline(r, pos, p);
    out[0] = r[0];
    out[1] = r[1];
    out[2] = r[2];
    out[3] = r[3];
    f32 f = (f64)0.05f + in[2] * (f64)0.05f;
    __declspec(align(16)) f32 q[4];
    NuVecScaleInline(q, v, f);
    NuVecAddInline(out, out, q);
    out[3] = 1.0f;
    return;
  }
  out[0] = fallback[0];
  out[1] = fallback[1];
  out[2] = fallback[2];
  out[3] = fallback[3];
}

// FUNCTION: LEGOBATMAN 0x005c4310
void IDProj::Unk005c4310(f32 *out, f32 x, f32 y, f32 z) {
  f32 len = e[0] * e[0] + e[1] * e[1] + e[2] * e[2];
  if (f9c != 0.0f && fa0 != 0.0f && len != 0.0f) {
    __declspec(align(16)) f32 v[4];
    __declspec(align(16)) f32 p[4];
    __declspec(align(16)) f32 a[4];
    NuVecScaleInline(v, d2, y);
    NuVecScaleInline(a, c2, x);
    NuVecAddInline(p, a, v);
    NuVecSubInline(v, g2, p);
    NuVecNorm((nuvec_s *)v, (nuvec_s *)v);
    *(VuVec *)v /= NuVecDotInline(v, e2);
    NuVecAddInline(a, pos2, p);
    out[3] = a[3];
    f32 f = (f64)0.05f + z * (f64)0.05f;
    NuVecScaleInline(p, v, f);
    NuVecAddInline(out, p, a);
    return;
  }
  out[0] = g_unk00960820[0];
  out[1] = g_unk00960820[1];
  out[2] = g_unk00960820[2];
  out[3] = g_unk00960820[3];
}

// FUNCTION: LEGOBATMAN 0x005c4550
void IDProj::Unk005c4550(f32 *screen, f32 x, f32 y, f32 z) {
  __declspec(align(16)) f32 out[4];
  __declspec(align(16)) f32 in[4];
  in[0] = x;
  in[1] = y;
  in[2] = z;
  in[3] = 1.0f;
  Unk005c40b0(out, in);
  NuCameraTransformScreenClip((nuvec_s *)screen, (nuvec_s *)out, 1, 0);
}

// FUNCTION: LEGOBATMAN 0x005c45a0
void InteractiveDisplay::Unk005c45a0(f32 x, f32 y, f32 z) const {
  __declspec(align(16)) f32 out[4];
  ((IDProj *)this)->Unk005c4310(out, x, y, z);
  NuPrim2DAddXYZInline(out[0], out[1], out[2]);
}

// FUNCTION: LEGOBATMAN 0x005c4610
int FUN_005c4610(float *a, float *b) {
  __declspec(align(16)) float d[4];
  d[0] = b[0] - a[0];
  d[1] = b[1] - a[1];
  d[2] = b[2] - a[2];
  d[3] = b[3] - a[3];
  if (a[0] > 1.0f || a[1] > 1.0f || b[0] < 0.0f || b[1] < 0.0f)
    return 1;
  if (b[0] > 1.0f) {
    b[0] = 1.0f;
    b[2] = (1.0f - a[0]) * d[2] / d[0] + a[2];
  }
  if (b[1] > 1.0f) {
    b[1] = 1.0f;
    b[3] = (1.0f - a[1]) * d[3] / d[1] + a[3];
  }
  if (a[0] < 0.0f) {
    a[0] = 0.0f;
    a[2] = b[2] - b[0] * d[2] / d[0];
  }
  if (a[1] < 0.0f) {
    a[1] = 0.0f;
    a[3] = b[3] - b[1] * d[3] / d[1];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005c4740
void Unk_RotateScaledAround(f32 *v, f32 *c, i32 angle, f32 k) {
  v[0] -= c[0];
  v[1] -= c[1];
  f32 x = v[0] * k;
  v[0] = x;
  f32 a = NuCosApprox(angle);
  f32 b = NuSinApprox(angle);
  x = a * x - b * v[1];
  v[1] = b * v[0] + a * v[1];
  v[0] = x / k;
  v[0] += c[0];
  v[1] += c[1];
}

void FUN_006f5cc0(u32 primitive_type, u32 vertex_format,
                  struct PrimMtl *material, struct DLMtx *world_matrix);
void NuPrimFlushCount2(void);

struct IDV4 {
  f32 x, y, z, w;
};

// Mac: RenderRectangle too; make match cannot tell a call to it from 0x5c4b20.
// FUNCTION: LEGOBATMAN 0x005c47e0
void InteractiveDisplay::Unk005c47e0(IDVEC2_s *pos, IDVEC2_s *size, u32 colour,
                                     numtl_s *mtl, f32 depth, i32 flag) const {
  IDVEC2_s a = *pos;
  IDVEC2_s b = *size;
  IDVEC2_s p0, p2;
  IDVEC2_s center, ah, bh;
  f32 m[16];
  p0.x = a.x;
  p0.y = b.y;
  p0.z = a.z;
  p0.w = b.w;
  p2.x = b.x;
  p2.y = a.y;
  p2.z = b.z;
  p2.w = a.w;
  bh.x = b.x * 0.5;
  bh.y = b.y * 0.5;
  ah.x = a.x * 0.5;
  ah.y = a.y * 0.5;
  center.x = ah.x + bh.x;
  center.y = ah.y + bh.y;
  center.z = center.w = 0.0f;
  if (flag) {
    f32 k = GetDisplayAspectRatio();
    Unk_RotateScaledAround(&a.x, &center.x, flag, k);
    Unk_RotateScaledAround(&b.x, &center.x, flag, k);
    Unk_RotateScaledAround(&p0.x, &center.x, flag, k);
    Unk_RotateScaledAround(&p2.x, &center.x, flag, k);
  } else {
    if (FUN_005c4610(&a.x, &b.x))
      return;
    p0.x = a.x;
    p0.y = b.y;
    p2.x = b.x;
    p2.y = a.y;
  }
  NuMtxCopyInline(m, (f32 *)((char *)this + 0x160));
  FUN_006f5cc0(0xc, 7, (struct PrimMtl *)mtl, (struct DLMtx *)m);
  NuPrim2DAddUVInline(a.z, a.w);
  NuPrim2DAddCLR(colour);
  Unk005c45a0(a.x, a.y, depth);
  NuPrim2DAddUVInline(b.z, a.w);
  NuPrim2DAddCLR(colour);
  Unk005c45a0(p2.x, p2.y, depth);
  NuPrim2DAddUVInline(a.z, b.w);
  NuPrim2DAddCLR(colour);
  Unk005c45a0(p0.x, p0.y, depth);
  NuPrim2DAddUVInline(b.z, a.w);
  NuPrim2DAddCLR(colour);
  Unk005c45a0(p2.x, p2.y, depth);
  NuPrim2DAddUVInline(b.z, b.w);
  NuPrim2DAddCLR(colour);
  Unk005c45a0(b.x, b.y, depth);
  NuPrim2DAddUVInline(a.z, b.w);
  NuPrim2DAddCLR(colour);
  Unk005c45a0(p0.x, p0.y, depth);
  NuPrimFlushCount2();
}

// FUNCTION: LEGOBATMAN 0x005c4b20
void InteractiveDisplay::RenderRectangle(IDVEC2_s *pos, f32 a, f32 b,
                                         u32 *colour, numtl_s *mtl,
                                         f32 depth) const {
  f64 width = g_unk00960870[0];
  __declspec(align(16)) IDV4 e = *(IDV4 *)g_unk00960870;
  IDVEC2_s *centre = pos;
  f32 k = width / GetDisplayAspectRatio();
  e.x = k * a;
  e.y = e.y * b;
  __declspec(align(16)) IDV4 half;
  half.x = e.x * 0.5;
  half.y = e.y * 0.5;
  __declspec(align(16)) IDV4 min;
  min.x = centre->x - half.x;
  min.y = centre->y - half.y;
  min.z = min.w = 0.0f;
  half.x = e.x * 0.5;
  half.y = e.y * 0.5;
  e.x = centre->x + half.x;
  e.y = centre->y + half.y;
  e.z = e.w = 1.0f;
  Unk005c47e0((IDVEC2_s *)&min, (IDVEC2_s *)&e, *colour, mtl, depth, 0);
}

// Mac order: RenderRectangle(VuVec const&, float, float, ...), RenderSquare.
// FUNCTION: LEGOBATMAN 0x005c4c30
void InteractiveDisplay::RenderSquare(VuVec const &pos, f32 size,
                                      u32 const &colour, numtl_s *mtl,
                                      f32 depth) const {
  RenderRectangle((IDVEC2_s *)&pos, size, size, (u32 *)&colour, mtl, depth);
}

// FUNCTION: LEGOBATMAN 0x005c4c60
i32 FUN_005c4c60(f32 *pa, f32 *pb) {
  VuVec &a = *(VuVec *)pa;
  VuVec &b = *(VuVec *)pb;
  VuVec d = b - a;
  if ((a.x > 1.0f && b.x > 1.0f) || (a.y > 1.0f && b.y > 1.0f) ||
      (a.x < 0.0f && b.x < 0.0f) || (a.y < 0.0f && b.y < 0.0f)) {
    return 1;
  }
  if (a.y >= 0.0f && b.y < 0.0f) {
    b = d * (0.0f - a.y) / (b.y - a.y) + a;
  } else if (b.y >= 0.0f && a.y < 0.0f) {
    a = d * (0.0f - b.y) / (a.y - b.y) + b;
  } else if (a.y <= 1.0f && b.y > 1.0f) {
    b = a + d * (1.0f - a.y) / (b.y - a.y);
  } else if (b.y <= 1.0f && a.y > 1.0f) {
    a = b + d * (1.0f - b.y) / (a.y - b.y);
  } else if (a.x >= 0.0f && b.x < 0.0f) {
    b = a + d * (0.0f - a.x) / (b.x - a.x);
  } else if (b.x >= 0.0f && a.x < 0.0f) {
    a = b + d * (0.0f - b.x) / (a.x - b.x);
  } else if (a.x <= 1.0f && b.x > 1.0f) {
    b = a + d * (1.0f - a.x) / (b.x - a.x);
  } else if (b.x <= 1.0f && a.x > 1.0f) {
    a = b + d * (1.0f - b.x) / (a.x - b.x);
  } else {
    return 0;
  }
  return 2;
}

// FUNCTION: LEGOBATMAN 0x005c5070
void InteractiveDisplay::Unk005c5070(f32 *c, f32 r, f32 width, i32 segs,
                                     void *mtl, u32 colour) {
  if (!(r <= 0.0f)) {
    i32 step = 0x10000 / segs;
    FUN_006f5cc0(0xe, 5, (struct PrimMtl *)mtl,
                 (struct DLMtx *)((char *)this + 0x160));
    i32 a = 0;
    i32 b = step;
    do {
      __declspec(align(16)) f32 p[4];
      f32 q[4];
      p[0] = c[0];
      p[1] = c[1];
      p[2] = c[2];
      p[3] = c[3];
      q[0] = c[0];
      q[1] = c[1];
      q[2] = c[2];
      q[3] = c[3];
      p[0] = (f64)(NuSinApprox((0x4000 - step) + b) * r) /
                 GetDisplayAspectRatio() +
             p[0];
      p[1] = NuSinApprox(a) * r + p[1];
      q[0] = (f64)(NuCosApprox(b) * r) / GetDisplayAspectRatio() + q[0];
      q[1] = NuSinApprox(b) * r + q[1];
      if (FUN_005c4c60(p, q) != 1) {
        NuPrim2DAddCLR(colour);
        Unk005c45a0(p[0], p[1], f22c);
        NuPrim2DAddCLR(colour);
        Unk005c45a0(q[0], q[1], f22c);
      }
      a += step;
      b += step;
    } while (a < 0x10000);
    NuPrimFlushCount2();
  }
}

// FUNCTION: LEGOBATMAN 0x005c5220
void InteractiveDisplay::RenderSolidCircle(IDVEC2_s *c, f32 r, i32 segs,
                                           void *mtl, u32 colour) {
  __declspec(align(16)) f32 m[16];
  if (segs < 3) {
    segs = 3;
  }
  NuMtxCopyInline(m, (f32 *)((char *)this + 0x160));
  FUN_006f5cc0(0xc, 5, (struct PrimMtl *)mtl, (struct DLMtx *)m);
  i32 step = 0x10000 / segs;
  i32 a = 0;
  i32 b = step;
  do {
    __declspec(align(16)) f32 cc[4];
    __declspec(align(16)) f32 p[4];
    __declspec(align(16)) f32 q[4];
    cc[0] = c->x;
    cc[1] = c->y;
    cc[2] = c->z;
    cc[3] = c->w;
    p[0] = c->x;
    p[1] = c->y;
    p[2] = c->z;
    p[3] = c->w;
    q[0] = c->x;
    q[1] = c->y;
    q[2] = c->z;
    q[3] = c->w;
    p[0] =
        (f64)(NuSinApprox((0x4000 - step) + b) * r) / GetDisplayAspectRatio() +
        p[0];
    p[1] = NuSinApprox(a) * r + p[1];
    q[0] = (f64)(NuCosApprox(b) * r) / GetDisplayAspectRatio() + q[0];
    q[1] = NuSinApprox(b) * r + q[1];
    __declspec(align(16)) IDV4 pb = *(IDV4 *)p;
    __declspec(align(16)) IDV4 qb = *(IDV4 *)q;
    if (FUN_005c4c60(cc, p) == 0 || FUN_005c4c60(cc, q) == 0) {
      p[0] = pb.x;
      p[1] = pb.y;
      p[2] = pb.z;
      p[3] = pb.w;
      q[0] = qb.x;
      q[1] = qb.y;
      q[2] = qb.z;
      q[3] = qb.w;
    }
    __declspec(align(16)) f32 out0[4];
    NuPrim2DAddCLR(colour);
    ((IDProj *)this)->Unk005c4310(out0, cc[0], cc[1], f22c);
    NuPrim2DAddXYZInline(out0[0], out0[1], out0[2]);
    __declspec(align(16)) f32 out1[4];
    NuPrim2DAddCLR(colour);
    ((IDProj *)this)->Unk005c4310(out1, p[0], p[1], f22c);
    NuPrim2DAddXYZInline(out1[0], out1[1], out1[2]);
    __declspec(align(16)) f32 out2[4];
    NuPrim2DAddCLR(colour);
    ((IDProj *)this)->Unk005c4310(out2, q[0], q[1], f22c);
    NuPrim2DAddXYZInline(out2[0], out2[1], out2[2]);
    a += step;
    b += step;
  } while (a < 0x10000);
  NuPrimFlushCount2();
}

// FUNCTION: LEGOBATMAN 0x005c55a0
void FUN_005c55a0(i32 unused, f32 *dir, f32 *p1, f32 *p2) {
  f32 t;
  __declspec(align(16)) f32 v[3];
  p2[2] = p1[2];
  t = p1[1] + p2[1];
  t = t * 0.5;
  t = (t - p2[1]) / dir[1];
  v[0] = dir[0] * t;
  v[1] = dir[1] * t;
  v[2] = dir[2] * t;
  p2[0] = p2[0] + v[0];
  p2[1] = p2[1] + v[1];
  p2[2] = p2[2] + v[2];
  v[0] = dir[0] * t;
  v[1] = dir[1] * t;
  v[2] = dir[2] * t;
  p1[0] = p1[0] - v[0];
  p1[1] = p1[1] - v[1];
  p1[2] = p1[2] - v[2];
}

// Draws a thick line strip: per segment, two triangles offset sideways by
// width.
// FUNCTION: LEGOBATMAN 0x005c5660
void InteractiveDisplay::Unk005c5660(f32 *pts, i32 count, i32 p3, f32 width,
                                     f32 p5, void *mtl, u32 colour, i32 closed,
                                     i32 aspect, f32 *cap_a, f32 *cap_b) {
  i32 started = 0;
  f32 *p = pts;
  for (i32 i = 0;; i++, p += 4) {
    i32 last = count;
    if (!closed) {
      last = count - 1;
    }
    if (i >= last) {
      break;
    }
    VuVec a, b;
    a = *(VuVec *)(p);
    b = *(VuVec *)(pts + ((i + 1) % count) * 4);
    if (FUN_005c4c60(&b.x, &a.x) == 1) {
      continue;
    }
    VuVec d;
    d.x = b.x - a.x;
    d.y = b.y - a.y;
    d.z = b.z - a.z;
    if (d.x == 0.0f && d.y == 0.0f && d.z == 0.0f) {
      continue;
    }
    NuVecNorm((nuvec_s *)&d.x, (nuvec_s *)&d.x);
    d.w = 1.0f;
    VuVec dir = d;
    if (aspect) {
      dir.x = (f64)d.x / GetDisplayAspectRatio();
      a += dir * width;
      b += dir * width;
      dir.x = GetDisplayAspectRatio() * dir.x;
    }
    f32 k = dir.x;
    VuVec a2 = a;
    VuVec b2 = b;
    dir.x = dir.y * -1.0;
    dir.y = k;
    dir.x = (f64)dir.x / GetDisplayAspectRatio();
    a -= dir * width;
    b -= dir * width;
    a2 += dir * width;
    b2 += dir * width;
    if (cap_a) {
      FUN_005c55a0((i32)cap_a, &d.x, &a.x, &a2.x);
    }
    if (cap_b) {
      FUN_005c55a0((i32)cap_b, &d.x, &b.x, &b2.x);
    }
    if (!started) {
      FUN_006f5cc0(0xc, 5, (struct PrimMtl *)mtl,
                   (struct DLMtx *)((char *)this + 0x160));
      started = 1;
    }
    f32 z = f22c;
    {
      f32 x = a2.x;
      f32 y = a2.y;
      f32 out[4];
      NuPrim2DAddCLR(colour);
      ((IDProj *)this)->Unk005c4310(out, x, y, z);
      NuPrim2DAddXYZInline(out[0], out[1], out[2]);
    }
    {
      f32 x = a.x;
      f32 y = a.y;
      f32 out[4];
      NuPrim2DAddCLR(colour);
      ((IDProj *)this)->Unk005c4310(out, x, y, z);
      NuPrim2DAddXYZInline(out[0], out[1], out[2]);
    }
    {
      f32 x = b.x;
      f32 y = b.y;
      f32 out[4];
      NuPrim2DAddCLR(colour);
      ((IDProj *)this)->Unk005c4310(out, x, y, z);
      NuPrim2DAddXYZInline(out[0], out[1], out[2]);
    }
    {
      f32 x = a2.x;
      f32 y = a2.y;
      f32 out[4];
      NuPrim2DAddCLR(colour);
      ((IDProj *)this)->Unk005c4310(out, x, y, z);
      NuPrim2DAddXYZInline(out[0], out[1], out[2]);
    }
    {
      f32 x = b.x;
      f32 y = b.y;
      f32 out[4];
      NuPrim2DAddCLR(colour);
      ((IDProj *)this)->Unk005c4310(out, x, y, z);
      NuPrim2DAddXYZInline(out[0], out[1], out[2]);
    }
    {
      f32 x = b2.x;
      f32 y = b2.y;
      f32 out[4];
      NuPrim2DAddCLR(colour);
      ((IDProj *)this)->Unk005c4310(out, x, y, z);
      NuPrim2DAddXYZInline(out[0], out[1], out[2]);
    }
  }
  if (started) {
    NuPrimFlushCount2();
  }
}

i32 NuSpecialExistsFn(nuhspecial_s *sp);

// FUNCTION: LEGOBATMAN 0x005c5d80
void *InteractiveDisplay::GetCharacterIconMaterial(WORLDINFO_s *world,
                                                   i32 character,
                                                   i32 alt) const {
  void *mtl = 0;
  i32 index = ((CHARACTERDATA_s *)CDataList)[character].icon_special;
  if (alt)
    index++;
  if (index != -1 && NuSpecialExistsFn(&world->lev_objs[index].special))
    mtl = NuSpecialGetMtl(&world->lev_objs[index].special, 0);
  return mtl;
}

// FUNCTION: LEGOBATMAN 0x005c5df0
void *InteractiveDisplay::GetFrameMaterial(WORLDINFO_s *world,
                                           i32 index) const {
  void *mtl = 0;
  if (index > -1 && NuSpecialExistsFn(&world->lev_objs[index].special))
    mtl = NuSpecialGetMtl(&world->lev_objs[index].special, 0);
  return mtl;
}

struct Unk00512cf0Mtl;
u32 Unk_00512cf0(u8 r, u8 g, u8 b, u8 a, Unk00512cf0Mtl *mtl, i32 flag);

// FUNCTION: LEGOBATMAN 0x005c5e50
void InteractiveDisplay::Unk005c5e50(i32 slot, f32 x, f32 y, f32 depth, f32 h,
                                     i32 frame, f32 alpha, f32 alpha2, i32 u0,
                                     i32 u1) {
  if (WORLD != 0) {
    u8 a = (u8)(alpha * 255.0);
    f32 hh = h * 0.5;
    f32 w = hh / GetDisplayAspectRatio();
    IDVEC2_s pos, size;
    pos.x = x - w;
    pos.y = y - hh;
    pos.z = 0.0f;
    pos.w = 0.0f;
    size.x = w + x;
    size.y = hh + y;
    size.z = 1.0f;
    size.w = 1.0f;
    void *m = GetFrameMaterial(WORLD, frame);
    if (m != 0) {
      Unk005c47e0(&pos, &size,
                  Unk_00512cf0(0xff, 0xff, 0xff, (u8)(alpha2 * 255.0),
                               (Unk00512cf0Mtl *)m, 0),
                  (numtl_s *)m, depth, 0);
    }
    i32 idx =
        *(i16 *)((char *)(CHARACTERDATA_s *)CDataList + slot * 0x48 + 0x16);
    if (idx != -1) {
      LEVEL_OBJECT_RUNTIME_s **pp = &WORLD->lev_objs;
      i32 off = idx * 16;
      if (NuSpecialExistsFn((nuhspecial_s *)((char *)*pp + off))) {
        void *m2 = NuSpecialGetMtl((nuhspecial_s *)((char *)*pp + off), 0);
        if (m2 != 0) {
          Unk005c47e0(
              &pos, &size,
              Unk_00512cf0(0xff, 0xff, 0xff, a, (Unk00512cf0Mtl *)m2, 0),
              (numtl_s *)m2, depth, 0);
        }
      }
    }
  }
}

class DynamicMaterialManager {
public:
  numtl_s *GetMaterial(char const *a, char const *b, int c);
  static i32 IsDynamicMaterial(numtl_s *mtl);
  // GLOBAL: LEGOBATMAN 0x00ad2af8
  static DynamicMaterialManager m_oSingleton;
};

struct vufnt_s;
extern "C" void MatrixText(VUFNT *font, char *text, f32 a, f32 b, f32 c, f32 d,
                           f32 e, i32 f, u32 colour, numtx_s *mtx, i32 g);

// FUNCTION: LEGOBATMAN 0x005c6020
i32 InteractiveDisplay::RenderText(char *str, f32 *pos, f32 lh, i32 p5, u8 p6,
                                   u8 p7, u8 p8, u8 p9, u8 wrap, i32 nodraw) {
  char buf[128];
  i32 count = 0;
  if (str == 0)
    return 0;
  if (wrap != 0) {
    i32 len = NuStrLen(str);
    IDV4 curv = *(IDV4 *)pos;
    f32 *cur = &curv.x;
    if (len > 0) {
      i32 w = wrap;
      do {
        count++;
        i32 n;
        if (w < len) {
          n = w;
        } else {
          n = len;
          if (len != w)
            goto copy;
        }
        {
          i32 k = n - 1;
          char c = str[n - 1];
          while (c != ' ' && k > 0) {
            k--;
            c = str[k];
          }
          if (k != 0)
            n = k + 1;
        }
      copy:
        NuStrNCpy(buf, str, n + 1);
        if (nodraw == 0)
          RenderText(buf, cur, lh, p5, p6, p7, p8, p9, 0, 0);
        len -= n;
        cur[1] = cur[1] + lh;
        str += n;
      } while (len > 0);
    }
    return count;
  }
  __declspec(align(16)) IDV4 v = *(IDV4 *)pos;
  __declspec(align(16)) f32 out[4];
  __declspec(align(16)) f32 m[16];
  v.z = f22c;
  ((IDProj *)this)->Unk005c40b0(out, &v.x);
  NuMtxCopyInline(m, (f32 *)this + 0x48);
  m[12] = out[0];
  m[13] = out[1];
  m[14] = out[2];
  m[15] = 1.0f;
  f32 s = GetTextScaleMultiplier() * *(f32 *)((char *)this + 0xa0) * lh;
  if (nodraw == 0) {
    DynamicMaterialManager::IsDynamicMaterial(0);
    MatrixText(InteractiveDisplayQFont3DZ, str, 0.0f, 0.0f, 0.0f, s, s, p5,
               (((p9 << 8 | p8) << 8) | p7) << 8 | p6, (numtx_s *)m, 0);
  }
  return 1;
}

struct NearestPlayerView {
  char pad0[0xb0];
  NUVEC pos;
  f32 NearestPlayerDist();
};

// FUNCTION: LEGOBATMAN 0x005c6270
f32 NearestPlayerView::NearestPlayerDist() {
  f32 a = 0.0f;
  __declspec(align(16)) NUVEC p;
  if (Player[0]) {
    __declspec(align(16)) NUVEC d;
    p = Player[0]->position;
    NuVecSubInline(&d.x, &pos.x, &p.x);
    a = NuFsqrt(d.y * d.y + d.x * d.x + d.z * d.z);
  }
  if (Player[1]) {
    __declspec(align(16)) NUVEC d;
    p = Player[1]->position;
    NuVecSubInline(&d.x, &pos.x, &p.x);
    f32 b = NuFsqrt(NuVecDotInline(&d.x, &d.x));
    if (Player[0]) {
      a = a < b ? a : b;
    } else {
      a = b;
    }
  }
  return a;
}

struct nucamera_s *NuCameraGetAxes(void);
i32 FUN_0073c990(f64 v);

struct __declspec(align(16)) Unk005c63c0V {
  f32 x, y, z, w;
};

// FUNCTION: LEGOBATMAN 0x005c63c0
void __stdcall FUN_005c63c0(f32 *m, f32 *out) {
  f32 s1 = NuSinApprox(
      0x4000 - (i32)((f32)(((f32 * (*)()) NuCameraGetAxes)()[16] * 0.5) *
                     (f64)-10430.378f));
  Unk005c63c0V v[2];
  f32 temp16;
  f64 r;

  temp16 =
      NuSinApprox((i32)((f32)(((f32 * (*)()) NuCameraGetAxes)()[16] * 0.5) *
                        (f64)10430.378f)) /
      s1;
  r = temp16;
  v[0].x = r * (f64)-1.7777778f;
  v[0].y = r;
  v[1].x = r * (f64)1.7777778f;
  v[1].y = r * (-1.0);
  f32 *p = &v[0].x;
  m[0] = p[0];
  m[1] = p[1];
  m[2] = 1.0f;
  m[3] = 1.0f;
  m[8] = v[1].x;
  m[9] = v[1].y;
  m[10] = 1.0f;
  m[11] = 1.0f;
  NuVec4Copy(m + 4, m + 8);
  m[5] = m[1];
  NuVec4Copy(m + 12, m);
  m[13] = m[9];
  memcpy(out, ((f32 * (*)()) NuCameraGetAxes)(), 64);
}

// FUNCTION: LEGOBATMAN 0x005c64e0
i32 InteractiveDisplay::IsVisible() const {
  if (WORLD == 0)
    return 0;
  if (NuStrICmp(level_name, (char *)WORLD) != 0)
    return 0;
  if (i228 == 0)
    return 0;
  if (i224 == 0)
    return 0;
  if ((v200.x < -1.0f && v210.x < -1.0f) || (v200.x > 1.0f && v210.x > 1.0f) ||
      (v200.y < -1.0f && v210.y < -1.0f) || (v200.y > 1.0f && v210.y > 1.0f) ||
      (v200.z < 0.0f && v210.z < 0.0f) || (v200.z > 1.0f && v210.z > 1.0f))
    return 0;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005c65f0
void InteractiveDisplay::UpdateWhiteNoise(f32 dt) {
  if (GetUsesWhiteNoise()) {
    for (i32 i = 0; i < 50; i++) {
      noise[i] = 0;
      if (!(f334 < 1.0f && NuRandFloat() > f334))
        noise[i] = (i32)(NuRandInt() >> 25) * 64 / 128 + 64;
    }
  }
}

struct IDSTROBEMTL_s {
  u8 pad0[0x54];
  f32 r, g, b;
};

// Vertex colour tinted by the material unless it is dynamic.
static __forceinline u32 TintedColour(IDSTROBEMTL_s *m, u8 r, u8 g, u8 b,
                                      u8 a) {
  i32 dyn = DynamicMaterialManager::IsDynamicMaterial((numtl_s *)m);
  if (m != 0 && !dyn) {
    r = (u8)(r * m->r);
    g = (u8)(g * m->g);
    b = (u8)(b * m->b);
  }
  return ((a << 8 | b) << 8 | g) << 8 | r;
}

// FUNCTION: LEGOBATMAN 0x005c6660
void InteractiveDisplay::RenderWhiteNoise(f32 alpha) const {
  if (GetUsesWhiteNoise()) {
    u8 a = (u8)(alpha * 128.0);
    f32 y = 0.0f;
    for (i32 i = 0; i < 50; i++, y = y + (f64)0.02f) {
      if (noise[i] != 0) {
        u16 s = noise[i];
        IDSTROBEMTL_s *m = (IDSTROBEMTL_s *)white_noise_mtl;
        u32 colour = TintedColour(m, (u8)s, (u8)s, (u8)s, a);
        IDVEC2_s pos, size;
        pos.x = 0.0f;
        pos.y = y;
        pos.z = 0.0f;
        pos.w = y;
        size.x = pos.x + 1.0;
        f32 h = pos.y + (f64)0.02f;
        size.y = h;
        size.z = pos.z + (f64)0.02f;
        size.w = h;
        Unk005c47e0(&pos, &size, colour, (numtl_s *)white_noise_mtl, f22c, 0);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005c6840
void InteractiveDisplay::RenderBackground(u8 p2, u8 p3, u8 p4, numtl_s *mtl) {
  if (mtl == 0)
    mtl = (numtl_s *)mtl_a;
  u8 a = (u8)(f234 * 128.0);
  u32 colour = TintedColour((IDSTROBEMTL_s *)mtl, p2, p3, p4, a);
  IDVEC2_s pos = {0.0f, 0.0f, 0.0f, 0.0f};
  IDVEC2_s size = {1.0f, 1.0f, 1.0f, 1.0f};
  Unk005c47e0(&pos, &size, colour, mtl, f22c, 0);
}

// FUNCTION: LEGOBATMAN 0x005c69c0
void InteractiveDisplay::RenderOverlay() {
  if (mtl_b->tid != 0) {
    u8 a = (u8)(f234 * 128.0);
    u32 colour = TintedColour((IDSTROBEMTL_s *)mtl_b, 128, 128, 128, a);
    IDVEC2_s pos = {0.0f, 0.0f, 0.0f, 0.0f};
    IDVEC2_s size = {1.0f, 1.0f, 1.0f, 1.0f};
    Unk005c47e0(&pos, &size, colour, (numtl_s *)mtl_b, f22c, 0);
    f22c = f22c + (f64)0.05f;
  }
}

// FUNCTION: LEGOBATMAN 0x005c6b30
void InteractiveDisplay::RenderInterlacePattern() {
  if (GetUsesInterlacePattern()) {
    u32 colour = TintedColour((IDSTROBEMTL_s *)interlace_mtl, 128, 128, 128,
                              g_unk00960880);
    IDVEC2_s pos = {0.0f, 0.0f, 0.0f, 0.0f};
    IDVEC2_s size = {1.0f, 1.0f, 1.0f, 100.0f};
    Unk005c47e0(&pos, &size, colour, (numtl_s *)interlace_mtl, f22c, 0);
    f22c = f22c + (f64)0.05f;
  }
}

// (f64)1.2f in the original's constant pool; a literal narrows to a dword load.

// FUNCTION: LEGOBATMAN 0x005c6c80
void InteractiveDisplay::RenderStrobePattern() {
  u32 colour = TintedColour((IDSTROBEMTL_s *)strobe_mtl, 16, 16, 16, 4);
  f32 t = -0.2f;
  do {
    IDVEC2_s pos = {0.0f, 0.0f, 0.0f, 0.0f};
    IDVEC2_s size = {1.0f, 1.0f, 1.0f, 1.0f};
    f32 y = t + f238;
    pos.y = y;
    size.y = y + (f64)0.075f;
    Unk005c47e0(&pos, &size, colour, (numtl_s *)strobe_mtl, f22c, 0);
    t = t + (f64)0.2f;
  } while (t < 1.2000000029802322);
}

// FUNCTION: LEGOBATMAN 0x005c6de0
void InteractiveDisplay::UpdateBackgroundAlpha(f32 dt) { f234 = 1.0f; }

nuvec_s *NuSpecialGetPos(nuhspecial_s *sp);

// FUNCTION: LEGOBATMAN 0x005c6df0
void InteractiveDisplay::Unk005c6df0(f32 *pos, f32 *target) {
  IDVEC2_s v;
  IDVEC2_s tg;
  IDVEC2_s u;
  if (i228 == 0) {
    return;
  }
  tg.x = v100.x;
  tg.y = v100.y;
  tg.z = v100.z;
  if (fa0 > 0.001f && f9c > 0.001f) {
    f32 t = ((VuVec *)&sub0d0)->Length();
    f32 s1;
    t = t > 0.01f ? t : 0.01f;
    s1 = NuSinApprox(0x4000 -
                     (i32)((f32)(((f32 * (*)()) NuCameraGetAxes)()[16] * 0.5) *
                           (f64)-10430.378f));
    t = (f64)t /
        (NuSinApprox((i32)((f32)(((f32 * (*)()) NuCameraGetAxes)()[16] * 0.5) *
                           (f64)10430.378f)) /
         s1 * 2.0);
    IDVEC2_s s;
    NuVecScaleInline(&s.x, e0, f220 * t);
    NuVecAddInline(&u.x, f0, &s.x);
    v.x = u.x;
    v.y = u.y;
    v.z = u.z;
    v.w = u.w;
  } else {
    IDVEC2_s p;
    f32 *sp = (f32 *)NuSpecialGetPos(&special90);
    p.x = sp[0];
    p.y = sp[1];
    p.z = sp[2];
    tg.x = p.x;
    tg.y = p.y;
    tg.z = p.z;
    NuVec4Set(&v.x, pos[0], pos[1], pos[2], 1.0f);
    NuVecSubInline(&v.x, &v.x, &p.x);
    NuVec4NormInline(&v.x, &v.x);
    NuVecAddInline(&v.x, &p.x, &v.x);
  }
  if (IsCameraTransitioning()) {
    f32 t = 1.0f < f338 / 1.0f ? 1.0f : f338 / 1.0f;
    t = IsInteractiveMode() ? 1.0f - t : t;
    IDVEC2_s to;
    IDVEC2_s from;
    IDVEC2_s dt;
    IDVEC2_s st;
    IDVEC2_s nt;
    IDVEC2_s df;
    IDVEC2_s sf;
    IDVEC2_s nf;
    to.x = target[0];
    to.z = target[2];
    from.x = pos[0];
    from.y = pos[1];
    from.z = pos[2];
    dt.x = to.x - tg.x;
    dt.z = to.z - tg.z;
    st.x = dt.x * t;
    st.z = dt.z * t;
    nt.x = tg.x + st.x;
    nt.z = tg.z + st.z;
    tg.x = nt.x;
    tg.z = nt.z;
    NuVecSubInline(&df.x, &from.x, &v.x);
    NuVecScaleInline(&sf.x, &df.x, t);
    NuVecAddInline(&nf.x, &v.x, &sf.x);
    v.x = nf.x;
    v.y = nf.y;
    v.z = nf.z;
    tg.y = v.y;
  }
  *(nuvec_s *)pos = *(nuvec_s *)&v.x;
  *(nuvec_s *)target = *(nuvec_s *)&tg.x;
}

struct vufnt_s;
typedef struct vufnt_s VUFNT;
VUFNT *NuQFntDuplicate(VUFNT *font, i32 flags, i32 render_plane, variptr_u *buf,
                       variptr_u *buf_end);
// GLOBAL: LEGOBATMAN 0x00ad7434
extern vufnt_s *QFont2D;

// GLOBAL: LEGOBATMAN 0x00969630
extern "C" struct numtx_s vumtx_identity;

// FUNCTION: LEGOBATMAN 0x005c71c0
void __fastcall Unk_005c71c0(f32 *dst) {
  NuMtxCopyInline(dst, ((f32 *)&vumtx_identity));
}

// FUNCTION: LEGOBATMAN 0x005c71d0
void InteractiveDisplay::InitializePerm(char *name, variptr_u *buf,
                                        variptr_u *end) {
  if (InteractiveDisplayQFont3DZ == 0 && QFont2D != 0)
    InteractiveDisplayQFont3DZ = NuQFntDuplicate(QFont2D, 0x4c, 2, buf, end);
  if (GetUsesWhiteNoise())
    white_noise_mtl =
        (IDMTL_s *)DynamicMaterialManager::m_oSingleton.GetMaterial(0, 0, 4);
  if (GetUsesStrobePattern())
    strobe_mtl =
        (IDMTL_s *)DynamicMaterialManager::m_oSingleton.GetMaterial(0, 0, 6);
  if (GetUsesInterlacePattern())
    interlace_mtl = (IDMTL_s *)DynamicMaterialManager::m_oSingleton.GetMaterial(
        "stuff/interactivedisplay/common/interlacepattern", level_name, 5);
  mtl_a = (IDMTL_s *)DynamicMaterialManager::m_oSingleton.GetMaterial(
      texture_name_a, level_name, 1);
  if (GetUsesOverlayTexture())
    mtl_b = (IDMTL_s *)DynamicMaterialManager::m_oSingleton.GetMaterial(
        texture_name_b, level_name, 7);
  f238 = 0.0f;
  i224 = 0;
  i228 = 0;
  f338 = 1000.0f;
  i33c = 0;
  f220 = 1.0f;
  f334 = 1.0f;
}

// FUNCTION: LEGOBATMAN 0x005c7300
void InteractiveDisplay::InitializeLevel(WORLDINFO_s *world) {
  if (NuStrICmp((char *)world, level_name) == 0) {
    if (GetUsesInterlacePattern() && interlace_mtl != 0) {
      interlace_mtl->tid =
          HiresTextureManager::m_oSingleton.GetTexture_Internal(
              "stuff/interactivedisplay/common/interlacepattern", world);
      NuMtlUpdate((numtl_s *)interlace_mtl);
    }
    if (mtl_a != 0) {
      mtl_a->tid = HiresTextureManager::m_oSingleton.GetTexture_Internal(
          texture_name_a, world);
      NuMtlUpdate((numtl_s *)mtl_a);
    }
    if (mtl_b != 0) {
      mtl_b->tid = HiresTextureManager::m_oSingleton.GetTexture_Internal(
          texture_name_b, world);
      NuMtlUpdate((numtl_s *)mtl_b);
    }
    i224 = 0;
    i228 = Unk005c3ed0(world);
    f338 = 1000.0f;
    i33c = 0;
    f334 = 1.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x005c7400
void InteractiveDisplay::Unk005c7400(f32 *a, f32 *b, f32 f, i32 c, void *d,
                                     f32 *e, f32 *g) {
  __declspec(align(16)) f32 v[8];
  v[0] = a[0];
  v[1] = a[1];
  v[2] = a[2];
  v[3] = a[3];
  v[4] = b[0];
  v[5] = b[1];
  v[6] = b[2];
  v[7] = b[3];
  Unk005c5660(v, 2, 1, f, 1.0f, d, c, 0, 0, e, g);
}

// FUNCTION: LEGOBATMAN 0x005c7480
void InteractiveDisplay::Render() { RenderWhiteNoise(1.0f); }
extern "C" void NuSpecialGetBounds(nuhspecial_s *special, f32 *a, f32 *b);
extern numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
void GetUnk716ae0(nuvec_s *out);

struct IDU4 {
  u32 a, b, c, d;
};

// A 16-byte vector member viewed as the class.
#define IDV(v) (*(VuVec *)(v))

// FUNCTION: LEGOBATMAN 0x005c7490
// Rebuilds the in-game screen quad: transforms the four corners of the
// special's bounds, derives the edge/normal vectors, the camera facing flag
// and the yaw/pitch matrix that places the surface in view space.
void InteractiveDisplay::UpdateInGameSurfaceData() {
  VuVec P[4];
  VuVec Q[4];
  i32 i;
  if (i228 != 0) {
    NuSpecialGetBounds(&special90, &P[3].x, &P[1].x);
    P[2] = P[1];
    P[2].y = P[3].y;
    P[0] = P[3];
    P[0].y = P[1].y;
    *(numtx_s *)m160 = *(numtx_s *)NuSpecialGetDrawMtx(&special90);
  } else {
    FUN_005c63c0(&P[0].x, m160);
  }
  for (i = 0; i < 4; i++) {
    P[i].w = 1.0f;
    Q[i] = P[i] * *(VuMtx *)m160;
  }
  IDV(v1b0) = i230 != 0 ? P[1] : P[0];
  IDV(v1c0) = P[1] - P[0];
  IDV(v1d0) = P[3] - P[0];
  IDV(vb0) = i230 != 0 ? Q[1] : Q[0];
  IDV(vc0) = Q[1] - Q[0];
  IDV(&sub0d0) = Q[3] - Q[0];
  if (i230 != 0) {
    IDV(v1c0) *= -1.0f;
    IDV(vc0) *= -1.0f;
  }
  IDV(f0) = IDV(vb0) + (IDV(vc0) + IDV(&sub0d0)) * 0.5f;
  IDV(&v100) = IDV(f0);
  VuVec cam;
  GetUnk716ae0((nuvec_s *)&cam);
  IDV(v1e0) = IDV(v1c0) ^ IDV(v1d0);
  IDV(v1e0).Normalise();
  IDV(v110) = cam - IDV(vb0);
  v110[3] = 1.0f;
  IDV(e0) = IDV(vc0) ^ IDV(&sub0d0);
  IDV(e0).Normalise();
  i224 = IDV(e0).Dot(IDV(v110)) > 0.0f ? 1 : 0;
  VuVec corner = IDV(&sub0d0) + (IDV(vb0) + IDV(vc0));
  NuCameraTransformScreenClip((nuvec_s *)&v200.x, (nuvec_s *)vb0, 1, 0);
  NuCameraTransformScreenClip((nuvec_s *)&v210.x, (nuvec_s *)&corner.x, 1, 0);
  f1a0 = IDV(v1d0).Length();
  fa0 = IDV(&sub0d0).Length();
  f9c = IDV(vc0).Length();
  VuVec n(e0[0], 0.0f, e0[2], 1.0f);
  n.Normalise();
  i32 yaw = NuACos(n.Dot(IDV(g_unk009607d0)));
  yaw = (e0[2] < 0.0f ? 1 : -1) * yaw - 0x4000;
  VuMtx yaw_mtx(((f32 *)&vumtx_identity));
  yaw_mtx.SetRotY(yaw);
  f32 cos_pitch = n.Dot(IDV(e0));
  i32 pitch = NuACos(cos_pitch);
  pitch = (e0[1] > 0.0f ? 1 : -1) * pitch;
  VuMtx pitch_mtx(((f32 *)&vumtx_identity));
  pitch_mtx.SetRotX(pitch);
  *(VuMtx *)m120 = pitch_mtx * yaw_mtx;
  VuMtx local, inverse;
  NuMtxCopyInline(local.m, m160);
  *(IDU4 *)&local.m[12] = *(IDU4 *)g_unk00960820;
  local.m[15] = 1.0f;
  NuMtxTranspose((numtx_s *)inverse.m, (numtx_s *)local.m);
  IDV(v1f0) = IDV(v110) * *(VuMtx *)inverse.m;
  if (IsInteractiveMode() != 0 ||
      (IsCameraTarget() != 0 && IsCameraTransitioning() == 0)) {
    VuVec origin;
    origin = IDV(m160 + 12);
    VuVec world;
    world = IDV(v1f0) * *(VuMtx *)m160;
    f32 dy = world.y - origin.y;
    v1f0[1] += v110[1] - dy;
  }
}

// FUNCTION: LEGOBATMAN 0x005c7fa0
void InteractiveDisplay::Update(f32 dt) {
  UpdateInGameSurfaceData();
  f234 = 1.0f;
  UpdateWhiteNoise(dt);
  if (GetUsesStrobePattern()) {
    f238 += dt * 0.2f;
    f238 = f238 > 0.2f ? 0.0f : f238;
  }
  if (IsInteractiveMode() != i33c) {
    f338 = 0.0f;
    i33c = IsInteractiveMode();
  } else {
    f338 += dt;
  }
}

// FUNCTION: LEGOBATMAN 0x005c8050
void Unk_005c8050(void) {}
