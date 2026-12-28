// nu2api/nu3d/pc/nutex_pc.cpp: certain range 0x006e6060..0x006e7bf0.

#include "../../../batman/pcsettings_unk.h"
#include "../../nucore/nuapi_unk.h"
#include "../../nucore/nufile.h"
#include "../../nucore/nustring.h"
#include "../../nucore/nustub.h"
#include "../../numath/nuvec4.h"
#include "../../numath/nuvec4_state.h"
#include "../nu3d_types.h"
#include "../nulightstate_unk.h"
#include "../nuqfnt.h"
#include "../nurndrstat.h"
#include "../nutex.h"
#include "devicestatecache_unk.h"
#include "pc_types.h"
#include <d3d9.h>
#include <stdio.h>
#include <string.h>
#include <vector>

static void NuMtxCopyInline(f32 *dst, f32 *src);
extern "C" struct numtx_s vumtx_identity;
void NuRndrSetAmbientLightPS(const NUVEC *colour);

// GLOBAL: LEGOBATMAN 0x029f1b40
extern PcGlobalLightingState PCGlobalLightingState;

// FUNCTION: LEGOBATMAN 0x006f3650
static void PcSetAmbientLight(const NUVEC *colour) {
  PCGlobalLightingState.ambient = *colour;
  NuRndrSetAmbientLightPS(colour);
}

struct Unk006f36b0 {
  f32 m[16];
  void Reset();
};

// FUNCTION: LEGOBATMAN 0x006f36b0
void Unk006f36b0::Reset() { NuMtxCopyInline(m, ((f32 *)&vumtx_identity)); }

#include "../../numath/nuinline_unk.h"
#include "../../numath/numtx_inline_unk.h"
#include "../../numath/nutrig_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006e42b0
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x006e4310
static void NuVecMtxTransformInline(f32 *out, f32 *v, f32 *m);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006e4100
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x006e4120
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006e41c0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006e41d0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x006e41f0
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x006e4210
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x006e4230
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
// FUNCTION: LEGOBATMAN 0x006e4250
static void NuVec4NormInline(f32 *out, f32 *v);
// FUNCTION: LEGOBATMAN 0x006e4270
static void NuVecCrossInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x006e4280
static f32 NuVecMagSqrInline(f32 *v);

// d3dCalls.cpp / d3dApiCalls.cpp wrappers (batman/), not yet named.
void NudxFw_D3DBeginCriticalSection(void);
void NudxFw_D3DEndCriticalSection(void);
extern "C" void d3dxCreateTextureFromFileInMemory(int data, int size,
                                                  void *out);
#include "pcdevice_pc_unk.h"
extern "C" void NuVpSubmit(const void *viewport);
extern "C" void NuShaderObjectBaseSetWaterSpeed(float f);

struct NuTex {
  int width;
  int height;
  unsigned char pad[0x74 - 8];
  int unk74;
  int unk78;
  IDirect3DTexture9 *d3dtex;
};

// GLOBAL: LEGOBATMAN 0x029dcbd4
extern int g_nutex_029dcbd4;
// GLOBAL: LEGOBATMAN 0x029dcbdc
extern int g_nutex_029dcbdc;
// GLOBAL: LEGOBATMAN 0x029dcbe8
extern IUnknown *g_nutex_029dcbe8;
// GLOBAL: LEGOBATMAN 0x029dcbec
extern void *g_nutex_029dcbec;
// GLOBAL: LEGOBATMAN 0x029dcbf0
extern void *g_nutex_029dcbf0;
// GLOBAL: LEGOBATMAN 0x00b0ba90
extern D3DVIEWPORT9 g_nutex_viewport;

// NuPostFilterGen's inline members (saga NuPostFilterGen.h) are emitted in
// this TU in class order.
#include "../../numath/numtx.h"
#include "../../numath/numtx_api.h"
#include "../nucamera.h"
// The fields of NUMTL the font material set-up writes.
#include "../numtl.h"

struct Unk6e5cf0 {
  i32 enabled;
  i32 color;
  f32 f8, fc, f10, f14;
};
struct Unk006ec850State {
  Unk6e5cf0 tex;
  f32 f18;
};

// GLOBAL: LEGOBATMAN 0x009a18b8
f32 g_unk009a18b8 = 1.0f;
// GLOBAL: LEGOBATMAN 0x009a18bc
f32 g_unk009a18bc = 0.26666668f;
// GLOBAL: LEGOBATMAN 0x009a18c0
f32 g_unk009a18c0 = 0.7f;
// GLOBAL: LEGOBATMAN 0x009a18c8
i32 g_unk009a18c8 = 1;
// GLOBAL: LEGOBATMAN 0x009a18cc
Unk006ec850State g_unk009a18cc = {{0}, 1.0f};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e4320
static void PCSpecialTransposeMatrix(NUMTX *out, NUMTX *matrix) {
  f32 saved;
  out->m00 = matrix->m00;
  saved = matrix->m01;
  out->m01 = matrix->m10;
  out->m10 = saved;
  saved = matrix->m02;
  out->m02 = matrix->m20;
  out->m20 = saved;
  saved = matrix->m03;
  out->m03 = matrix->m30;
  out->m30 = saved;
  out->m11 = matrix->m11;
  saved = matrix->m12;
  out->m12 = matrix->m21;
  out->m21 = saved;
  saved = matrix->m13;
  out->m13 = matrix->m31;
  out->m31 = saved;
  out->m22 = matrix->m22;
  saved = matrix->m23;
  out->m23 = matrix->m32;
  out->m32 = saved;
  out->m33 = matrix->m33;
}

// FUNCTION: LEGOBATMAN 0x006e43b0
static void FUN_006e43b0(NUVEC *out, NUVEC *in, NUMTX *matrix) {
  // the parentheses decide the operand order where this is inlined (6f3fe0)
  f32 x = (in->x * matrix->m00) + (in->y * matrix->m10) + (in->z * matrix->m20);
  f32 y = (in->x * matrix->m01) + (in->y * matrix->m11) + (in->z * matrix->m21);
  out->z =
      (in->x * matrix->m02) + (in->y * matrix->m12) + (in->z * matrix->m22);
  out->x = x;
  out->y = y;
}

struct Unk_006e4410_s {
  Unk_006e4410_s *Get();
};

// FUNCTION: LEGOBATMAN 0x006e4410
Unk_006e4410_s *Unk_006e4410_s::Get() { return this; }

struct Unk_006e4420_s {
  u8 unk_00[0x473];
  u8 unk_473;
  u8 unk_474;
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006e4420
i32 Unk_006e4420_s::Get() {
  if (unk_474 && unk_473) {
    return 1;
  }
  return 0;
}

struct Unk_006e4440_s {
  u8 unk_00[0x620];
  i32 value; // 0x620
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006e4440
i32 Unk_006e4440_s::Get() { return value; }

struct PC_DEVICE_BACKEND { // size 0x700
  u8 unk_00[0x638];
  i32 multisample_index; // 0x638
  u8 unk_63c[4];
  i32 multisample_quality[5]; // 0x640
  u8 unk_654[0x90];
  IDirect3DVertexDeclaration9 *decl; // 0x6e4

  u32 GetMultisampleType();
  i32 GetMultisampleQuality();
  void Unk_006e44f0();
};

// FUNCTION: LEGOBATMAN 0x006e4450
i32 PC_DEVICE_BACKEND::GetMultisampleQuality() {
  return multisample_quality[multisample_index];
}

struct Unk_006e4460_s {
  u8 unk_00[0x6ec];
  i32 value[1]; // 0x6ec
  i32 Get(u16 index);
};

// FUNCTION: LEGOBATMAN 0x006e4460
i32 Unk_006e4460_s::Get(u16 index) { return value[index]; }

struct Unk_006e4470_s {
  u8 unk_00[0x728];
  i32 value; // 0x728
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006e4470
i32 Unk_006e4470_s::Get() { return value; }

struct Unk_006e4480_s {
  u8 unk_00[0x4c];
  u32 flags; // 0x4c
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006e4480
i32 Unk_006e4480_s::Get() {
  if ((flags & 2) || (flags & 0x100)) {
    return 0;
  }
  return 1;
}

struct Unk_006e44a0_s {
  u8 unk_00[0x744];
  i32 value; // 0x744
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006e44a0
i32 Unk_006e44a0_s::Get() { return value; }

struct Unk_006e44b0_s {
  u8 unk_00[0x748];
  i32 value; // 0x748
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006e44b0
i32 Unk_006e44b0_s::Get() { return value; }

struct Unk_006e44c0_s {
  u8 unk_00[0x74c];
  i32 value; // 0x74c
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006e44c0
i32 Unk_006e44c0_s::Get() { return value; }

struct Unk_006e44d0_s {
  u8 unk_00[0x750];
  u8 value; // 0x750
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x006e44d0
u8 Unk_006e44d0_s::Get() { return value; }

struct Unk_006e44e0_s {
  u8 unk_00[0x751];
  u8 value; // 0x751
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x006e44e0
u8 Unk_006e44e0_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x006e44f0
void PC_DEVICE_BACKEND::Unk_006e44f0() { PCDeviceSetVertexDeclaration(decl); }

struct Unk_006e4500_s {
  char *name;
  i32 value;
};

// GLOBAL: LEGOBATMAN 0x012449d0
extern char g_unk012449d0[24309152];

// FUNCTION: LEGOBATMAN 0x006e4500
static void FUN_006e4500(Unk_006e4500_s *tuple) {
  tuple->value = 0;
  tuple->name = g_unk012449d0;
}

struct Unk_006e4510_s {
  i32 a;
  i32 b;
};

// FUNCTION: LEGOBATMAN 0x006e4510
static i32 Unk_006e4510(Unk_006e4510_s *lhs, Unk_006e4510_s *rhs) {
  if (lhs->a == rhs->a && lhs->b == rhs->b) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006e4530
static i32 PCGraphicsFilterMode(i32 mode) {
  switch (mode) {
  case 0:
    return 0;
  case 1:
    return 1;
  case 2:
    return 2;
  case 3:
    return 3;
  default:
    return -1;
  }
}

// FUNCTION: LEGOBATMAN 0x006e4570
static i32 PCGraphicsAddressMode(i32 mode) {
  switch (mode) {
  case 0:
    return 1;
  case 1:
    return 2;
  case 2:
    return 3;
  case 3:
    return 4;
  default:
    return -1;
  }
}

// FUNCTION: LEGOBATMAN 0x006e45b0
static i32 PCGraphicsFormatToD3d(i32 format) {
  switch (format) {
  case 2:
    return 21;
  case 1:
    return 22;
  case 4:
    return 75;
  case 10:
    return 114;
  case 13:
    return g_d3dCoreGrab.f744;
  case 14:
    return g_d3dCoreGrab.f748;
  case 15:
    return g_d3dCoreGrab.f74c;
  default:
    return -1;
  }
}

// FUNCTION: LEGOBATMAN 0x006e4630
static i32 Unk_006e4630(i32 format) {
  if (format == g_d3dCoreGrab.f744) {
    return 13;
  }
  if (format == g_d3dCoreGrab.f74c) {
    return 15;
  }
  switch (format) {
  case 0x15:
  case 0x16:
    return 2;
  case 0x4b:
    return 4;
  default:
    Unk_006e40d0();
    return 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006e4670
static u32 PCGraphicsUsageToD3d(i32 format, i32 usage) {
  u32 d3d_usage = 0;
  if (usage == 1) {
    d3d_usage = format == 4 || format == 5 || format == 6 || format == 7 ||
                        format == 13 || format == 15
                    ? 2
                    : 1;
  }
  return d3d_usage;
}

#include "nupostfilter_pc_unk.h"

// SYNTHETIC: LEGOBATMAN 0x006e46b0 NuPostFilterGen::~NuPostFilterGen
// SYNTHETIC: LEGOBATMAN 0x006e46c0 NuPostFilterGen::initTextureResources
// SYNTHETIC: LEGOBATMAN 0x006e46d0 NuPostFilterGen::destroyTextureResources
// SYNTHETIC: LEGOBATMAN 0x006e46e0 NuPostFilterGen::render
// SYNTHETIC: LEGOBATMAN 0x006e46f0 NuPostFilterGen::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x006e4710
void NuPostFilterGen::reset() { enabled = false; }

// FUNCTION: LEGOBATMAN 0x006e4720
void NuPostFilterGen::resetAll() {}

// FUNCTION: LEGOBATMAN 0x006e4730
bool NuPostFilterGen::isEnabled() { return enabled; }

// Minimal GRAPHICS_RENDER_TEXTURE view (saga-pc nu3d_includes.h): u16
// width/height/mip_count near the top, flags union at 0x20 (verified by match).
struct UnkGraphicsRenderTexture {
  void *resource;    // 0x00
  u16 width;         // 0x04
  u16 height;        // 0x06
  u16 depth;         // 0x08
  u16 mip_count;     // 0x0a
  u8 pad0c[0x14];    // 0x0c
  u32 flags;         // 0x20
  u32 sampler_extra; // 0x24
};

// GLOBAL: LEGOBATMAN 0x029dcc24
extern i32 g_unk029dcc24;

// FUNCTION: LEGOBATMAN 0x006e4740
i32 Unk_006e4740(void) { return g_unk029dcc24; }

struct PCEffectTexView;

// FUNCTION: LEGOBATMAN 0x006e4750
i32 Unk_006e4750(void) {
  return (i32)((PCEffectTexView *)g_d3dCoreGrab.textures[0]);
}

struct Unk6f3d80Tex;

// FUNCTION: LEGOBATMAN 0x006e4760
i32 Unk_006e4760(void) {
  return (i32)((Unk6f3d80Tex *)g_d3dCoreGrab.textures[1]);
}

struct UnkRenderTexFilter;

// FUNCTION: LEGOBATMAN 0x006e4770
i32 Unk_006e4770(void) {
  return (i32)((UnkRenderTexFilter *)g_d3dCoreGrab.textures[2]);
}

struct UnkRenderTexFilter;
struct Unk6f3d80Tex;

// FUNCTION: LEGOBATMAN 0x006e4780
void *Unk_006e4780(void) {
  if (((Unk6f3d80Tex *)g_d3dCoreGrab.surfaces[2])) {
    return ((Unk6f3d80Tex *)g_d3dCoreGrab.surfaces[2]);
  }
  return ((UnkRenderTexFilter *)g_d3dCoreGrab.textures[3]);
}

// FUNCTION: LEGOBATMAN 0x006e4790
void Unk_006e4790(i32 unused0, i32 unused1) {}

// FUNCTION: LEGOBATMAN 0x006e47a0
i32 Unk_006e47a0(void) { return 0; }

struct Unk6e47f0Tex {
  IUnknown *a;
  u16 w;
  u16 h;
  u16 pad8;
  u16 fmt;
  char padc[0x28 - 0xc];
  IUnknown *b;
  i32 f2c;
  char pad30[0x38 - 0x30];
};
struct nueffecttex_s;
extern nueffecttex_s g_unk00b10ad8[32];
// GLOBAL: LEGOBATMAN 0x029dcbb8
extern i32 g_unk029dcbb8;

// FUNCTION: LEGOBATMAN 0x006e47b0
i32 Unk_006e47b0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006e47c0
i32 Unk_006e47c0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006e47d0
i32 Unk_006e47d0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006e47e0
i32 Unk_006e47e0(void) { return 0; }

struct GRAPHICS_RENDER_TEXTURE;
i32 PCGraphicsEffectTextureWidth(GRAPHICS_RENDER_TEXTURE *texture);
i32 PCGraphicsEffectTextureHeight(GRAPHICS_RENDER_TEXTURE *texture);

// 56-byte effect texture; layout unknown here.
struct nueffecttex_s {
  u8 pad[0x38];
  i32 GetWidth() const;
  i32 GetHeight() const;
  void SetFilter(i32 first, i32 second, i32 third);
  void SetWrap(i32 first, i32 second);
};

// FUNCTION: LEGOBATMAN 0x006f36c0
i32 nueffecttex_s::GetWidth() const {
  return PCGraphicsEffectTextureWidth((GRAPHICS_RENDER_TEXTURE *)this);
}

// FUNCTION: LEGOBATMAN 0x006f36d0
i32 nueffecttex_s::GetHeight() const {
  return PCGraphicsEffectTextureHeight((GRAPHICS_RENDER_TEXTURE *)this);
}

void PCGraphicsEffectTextureSetFilterFields(nueffecttex_s *tex, i32 first,
                                            i32 second, i32 third);

// FUNCTION: LEGOBATMAN 0x006f36e0
void nueffecttex_s::SetFilter(i32 first, i32 second, i32 third) {
  PCGraphicsEffectTextureSetFilterFields(this, first, second, third);
}

void PCGraphicsEffectTextureSetWrapFields(nueffecttex_s *tex, i32 first,
                                          i32 second);

// FUNCTION: LEGOBATMAN 0x006f3700
void nueffecttex_s::SetWrap(i32 first, i32 second) {
  PCGraphicsEffectTextureSetWrapFields(this, first, second);
}

extern "C" nueffecttex_s *NuEffectTexCreate2D(i32 width, i32 height, i32 levels,
                                              i32 format, i32 usage);

// FUNCTION: LEGOBATMAN 0x006f6d10
nueffecttex_s *Unk_006f6d10(i32 width, i32 height, i32 levels, i32 format,
                            i32 usage) {
  return NuEffectTexCreate2D(width, height, levels, format, usage);
}

struct Unk6e4dd0Tex {
  IUnknown *a;
  u16 w;
  u16 h;
  u16 f8;
  u16 fmt;
  u16 fc;
  char pade[0x10 - 0xe];
  i32 f10;
  i32 f14;
  i32 f18;
  i32 f1c;
  void *f20;
  i32 f24;
  IUnknown *b;
  i32 f2c;
  i32 f30;
  i32 f34;
};

extern void FUN_006e4dd0(Unk6e4dd0Tex *t);

// FUNCTION: LEGOBATMAN 0x006f3720
void FUN_006f3720(void) {
  memset(g_unk00b10ad8, 0, 0x700);
  for (int i = 0; i != 32; i++) {
    g_unk0299656c[i] = 0;
    FUN_006e4dd0((Unk6e4dd0Tex *)&g_unk00b10ad8[i]);
  }
}

void NuEffectTexDestroy(nueffecttex_s *t_);

// FUNCTION: LEGOBATMAN 0x006f3770
void FUN_006f3770(void) {
  for (i32 i = 0; i != 32; ++i) {
    g_unk0299656c[i] = 0;
    NuEffectTexDestroy((nueffecttex_s *)&g_unk00b10ad8[i]);
  }
}

nueffecttex_s *Unk_006e4da0(void);

extern void FUN_006e4eb0(Unk6e4dd0Tex *t, i32 w, i32 h, i32 levels, i32 a,
                         i32 b, i32 c);

// FUNCTION: LEGOBATMAN 0x006f37b0
extern "C" nueffecttex_s *NuEffectTexCreate2D(i32 width, i32 height, i32 levels,
                                              i32 format, i32 usage) {
  nueffecttex_s *tex = Unk_006e4da0();
  format &= ~0x30;
  switch (format) {
  case 0:
    break;
  case 1:
    break;
  default:
    Unk_006e40d0();
    return 0;
  }
  FUN_006e4eb0((Unk6e4dd0Tex *)tex, width, height, levels, format, 0, usage);
  return tex;
}

struct Unk6e5060Out {
  IDirect3DTexture9 *tex;
  u16 w;
  u16 h;
  u16 f8;
  u16 fa;
  u16 fc;
  char pade[0x10 - 0xe];
  i32 f10;
  i32 f14;
  i32 f18;
  i32 f1c;
  void *f20;
  i32 f24;
  char pad28[4];
  i32 f2c;
  i32 f30;
  i32 f34;
};

void FUN_006e5060(Unk6e5060Out *out, i32 tex_id);

// FUNCTION: LEGOBATMAN 0x006f3830
nueffecttex_s *FUN_006f3830(i32 tex_id) {
  nueffecttex_s *tex = Unk_006e4da0();
  FUN_006e5060((Unk6e5060Out *)tex, tex_id);
  return tex;
}

// What FUN_006fa630 reads of an effect texture.
struct Unk006fa630Src {
  i32 f0;
  u16 f4;
  u16 f6;
};

// A native texture that wraps an effect texture.
struct EffectNativeTex {
  i32 width;
  i32 height;
  u32 checksum[4];
  i32 ref_count;
  char pad1c[0x74 - 0x1c];
  i32 f74;
  i32 f78;
  i32 f7c;                // 0x7c: source->f0
  Unk006fa630Src *source; // 0x80
  i32 id;                 // 0x84
  char pad88[0x90 - 0x88];
};

template <class T, int N> struct FixedPool {
  T items[N];
  i8 occupied[(N + 7) / 8];
  i32 cursor;

  FixedPool();
  bool Contains(const T *item) const;
  bool IsOccupied(i32 index) const;
  void SetOccupied(i32 index, bool set);
  void Free(T *item);
  T *Alloc();
};

// Out of the class: the members' order in the object needs it.
template <class T, int N> FixedPool<T, N>::FixedPool() {
  memset(occupied, 0, sizeof(occupied));
  cursor = 0;
}

template <class T, int N> bool FixedPool<T, N>::Contains(const T *item) const {
  i32 index = item - items;
  return index >= 0 && index < N;
}

template <class T, int N> bool FixedPool<T, N>::IsOccupied(i32 index) const {
  return (occupied[index >> 3] >> (index & 7)) & 1;
}

template <class T, int N>
void FixedPool<T, N>::SetOccupied(i32 index, bool set) {
  i32 bit = index & 7;
  if (set) {
    occupied[index >> 3] |= 1 << bit;
  } else {
    occupied[index >> 3] &= ~(1 << bit);
  }
}

template <class T, int N> void FixedPool<T, N>::Free(T *item) {
  i32 index = item - items;
  SetOccupied(index, false);
  cursor = index;
}

template <class T, int N> T *FixedPool<T, N>::Alloc() {
  i32 start = cursor;
  i32 i;
  for (i = cursor; i < N; ++i) {
    if (!IsOccupied(i)) {
      goto found;
    }
  }
  for (i = 0; i < start; ++i) {
    if (!IsOccupied(i)) {
      goto found;
    }
  }
  return NULL;
found:
  SetOccupied(i, true);
  cursor = (i + 1) % N;
  return &items[i];
}

template <class T, int N>
inline void *operator new(size_t size, FixedPool<T, N> &pool) {
  return pool.Alloc();
}

struct nunativetex_s *NuTextureGetDimensions(i32 tex_id);

// Shader cache entries: {compiled shader, its token stream}.
struct POST_VERTEX_SHADER_CACHE_ENTRY {
  void *shader;
  const u32 *tokens;
  void *Get() const {
    if (shader) {
      return shader;
    }
    return 0;
  }
};

struct POST_PIXEL_SHADER_CACHE_ENTRY {
  void *shader;
  const u32 *tokens;
  void *Get() const {
    if (shader) {
      return shader;
    }
    return 0;
  }
};

// GLOBAL: LEGOBATMAN 0x029dddb0
std::vector<POST_VERTEX_SHADER_CACHE_ENTRY> PostVertexShaderCache;
// GLOBAL: LEGOBATMAN 0x029dddc0
std::vector<POST_PIXEL_SHADER_CACHE_ENTRY> PostPixelShaderCache;

// GLOBAL: LEGOBATMAN 0x029dd080
FixedPool<EffectNativeTex, 16> g_Unk029dd080;

// FUNCTION: LEGOBATMAN 0x006f3890
void *FUN_006f3890(i32 tex_id) {
  EffectNativeTex *texture = (EffectNativeTex *)NuTextureGetDimensions(tex_id);
  if (!g_Unk029dd080.Contains(texture)) {
    return NULL;
  }
  return texture->source;
}

i32 NuTexRegisterDimensions(nunativetex_s *tex);

// FUNCTION: LEGOBATMAN 0x006fa630
i32 FUN_006fa630(Unk006fa630Src *src) {
  EffectNativeTex *item = new (g_Unk029dd080) EffectNativeTex;
  item->source = src;
  item->id = NuTexRegisterDimensions((nunativetex_s *)item);
  if (item->id == 0) {
    g_Unk029dd080.Free(item);
    return 0;
  }
  item->width = src->f4;
  item->height = src->f6;
  item->ref_count = 1;
  memset(item->checksum, 0, sizeof(item->checksum));
  item->f74 = 0;
  item->f78 = 0;
  item->f7c = src->f0;
  return item->id;
}

struct Unk6f3990Tex {
  char pad0[0x20];
  u32 flags;
};

// FUNCTION: LEGOBATMAN 0x006f38d0
nueffecttex_s *Unk006f38d0(u32 div, i32 levels) {
  i32 usage = Unk_006e4630(g_d3dCoreGrab.parameters.back_buffer_format);
  u32 h = g_d3dCoreGrab.parameters.back_buffer_height / div;
  u32 w = g_d3dCoreGrab.parameters.back_buffer_width / div;
  nueffecttex_s *tex = Unk_006e4da0();
  FUN_006e4eb0((Unk6e4dd0Tex *)tex, w, h, levels, 1, 0, usage);
  Unk6f3990Tex *t = (Unk6f3990Tex *)tex;
  t->flags = (t->flags & 0xffffdbff) | 0x1b00;
  return tex;
}

// FUNCTION: LEGOBATMAN 0x006f3990
nueffecttex_s *Unk006f3990(u32 div, i32 levels, i32 usage) {
  u32 h = g_d3dCoreGrab.parameters.back_buffer_height / div;
  u32 w = g_d3dCoreGrab.parameters.back_buffer_width / div;
  nueffecttex_s *tex = Unk_006e4da0();
  FUN_006e4eb0((Unk6e4dd0Tex *)tex, w, h, levels, 1, 0, usage);
  Unk6f3990Tex *t = (Unk6f3990Tex *)tex;
  t->flags = (t->flags & 0xffffdbff) | 0x1b00;
  return tex;
}

// FUNCTION: LEGOBATMAN 0x006f3a10
nueffecttex_s *Unk006f3a10(i32 w, i32 h, i32 levels) {
  i32 usage = Unk_006e4630(g_d3dCoreGrab.parameters.back_buffer_format);
  nueffecttex_s *tex = Unk_006e4da0();
  FUN_006e4eb0((Unk6e4dd0Tex *)tex, w, h, levels, 1, 0, usage);
  Unk6f3990Tex *t = (Unk6f3990Tex *)tex;
  t->flags = (t->flags & 0xffffdbff) | 0x1b00;
  return tex;
}

// FUNCTION: LEGOBATMAN 0x006e47f0
void NuEffectTexDestroy(nueffecttex_s *t_) {
  Unk6e47f0Tex *t = (Unk6e47f0Tex *)t_;
  if (t == 0) {
    return;
  }
  i32 i;
  for (i = 0; i != 32; i++) {
    if (&((Unk6e47f0Tex *)g_unk00b10ad8)[i] == t) {
      goto found;
    }
  }
  return;
found:
  if (t->f2c == -1) {
    if (((Unk6e47f0Tex *)g_unk00b10ad8)[i].a != 0) {
      ((Unk6e47f0Tex *)g_unk00b10ad8)[i].a->Release();
      ((Unk6e47f0Tex *)g_unk00b10ad8)[i].a = 0;
    }
    if (((Unk6e47f0Tex *)g_unk00b10ad8)[i].b != 0) {
      ((Unk6e47f0Tex *)g_unk00b10ad8)[i].b->Release();
      ((Unk6e47f0Tex *)g_unk00b10ad8)[i].b = 0;
    }
  }
  f32 m = t->fmt != 1 ? 1.5f : 1.0f;
  i32 sz = -(t->w * t->h) * 4;
  g_unk029dcbb8 += (u32)(sz * m);
  memset(&((Unk6e47f0Tex *)g_unk00b10ad8)[i], 0, 0x38);
  g_unk0299656c[i] = 0;
}

// from saga-pc nu3d_pc_includes.cpp
struct GRAPHICS_RENDER_TEXTURE;
// FUNCTION: LEGOBATMAN 0x006e4900
i32 PCGraphicsEffectTextureWidth(GRAPHICS_RENDER_TEXTURE *texture_) {
  UnkGraphicsRenderTexture *texture = (UnkGraphicsRenderTexture *)texture_;
  return texture->width;
}

// FUNCTION: LEGOBATMAN 0x006e4910
i32 PCGraphicsEffectTextureHeight(GRAPHICS_RENDER_TEXTURE *texture_) {
  UnkGraphicsRenderTexture *texture = (UnkGraphicsRenderTexture *)texture_;
  return texture->height;
}

struct PcEffectTextureInfo {
  u8 pad00[4];
  u16 width;  // 0x4
  u16 height; // 0x6
};

// FUNCTION: LEGOBATMAN 0x006e4920
extern "C" void PCGraphicsEffectTextureDimensions(PcEffectTextureInfo *info,
                                                  u16 shift, i32 *width,
                                                  i32 *height) {
  *width = (info->width >> shift) & ~1;
  *height = (info->height >> shift) & ~1;
}

// FUNCTION: LEGOBATMAN 0x006e4950
i32 NuEffectTexGetLevels(nueffecttex_s *texture_) {
  UnkGraphicsRenderTexture *texture = (UnkGraphicsRenderTexture *)texture_;
  return texture->mip_count;
}

typedef struct Unk_006e4960_s {
  u8 unk_00[0x10];
  i32 value; // 0x10
} Unk_006e4960_t;

// FUNCTION: LEGOBATMAN 0x006e4960
i32 Unk_006e4960(Unk_006e4960_t *p) { return p->value; }

typedef struct Unk_006e4970_s {
  u8 unk_00[0x14];
  i32 value; // 0x14
} Unk_006e4970_t;

// FUNCTION: LEGOBATMAN 0x006e4970
i32 Unk_006e4970(Unk_006e4970_t *p) { return p->value; }

// FUNCTION: LEGOBATMAN 0x006e4980
void PCGraphicsEffectTextureSetLowNibbles(nueffecttex_s *tex, u32 low,
                                          u32 high) {
  UnkGraphicsRenderTexture *texture = (UnkGraphicsRenderTexture *)tex;
  texture->flags =
      (texture->flags & 0xffffff00) | ((high & 0xf) << 4) | (low & 0xf);
}

// from saga-pc nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e49b0
void PCGraphicsEffectTextureSetSamplerExtra(nueffecttex_s *tex, i32 value) {
  UnkGraphicsRenderTexture *texture = (UnkGraphicsRenderTexture *)tex;
  texture->sampler_extra = (u32)value;
}

struct UnkRenderTexFilter {
  u8 pad00[0x20];
  u32 low : 17;
  u32 min_filter : 3;
  u32 mag_filter : 3;
  u32 mip_filter : 3;
};

// FUNCTION: LEGOBATMAN 0x006e49c0
void PCGraphicsEffectTextureSetFilterFields(nueffecttex_s *tex, i32 first,
                                            i32 second, i32 third) {
  UnkRenderTexFilter *texture = (UnkRenderTexFilter *)tex;
  texture->min_filter = PCGraphicsFilterMode(first);
  texture->mag_filter = PCGraphicsFilterMode(second);
  texture->mip_filter = PCGraphicsFilterMode(third);
}

struct UnkRenderTexWrap {
  u8 pad00[0x20];
  u32 low : 8;
  u32 address_u : 3;
  u32 address_v : 3;
  u32 address_w : 3;
};

// FUNCTION: LEGOBATMAN 0x006e4af0
void PCGraphicsTextureSetAddressU(UnkRenderTexWrap *texture, i32 mode) {
  texture->address_u = PCGraphicsAddressMode(mode);
}

// FUNCTION: LEGOBATMAN 0x006e4b90
void PCGraphicsEffectTextureSetWrapFields(nueffecttex_s *tex, i32 first,
                                          i32 second) {
  UnkRenderTexWrap *texture = (UnkRenderTexWrap *)tex;
  texture->address_u = PCGraphicsAddressMode(first);
  texture->address_v = PCGraphicsAddressMode(second);
}

// FUNCTION: LEGOBATMAN 0x006e4c70
void PCGraphicsTextureSetAddressModes(UnkRenderTexWrap *texture, i32 u, i32 v,
                                      i32 w) {
  texture->address_u = PCGraphicsAddressMode(u);
  texture->address_v = PCGraphicsAddressMode(v);
  texture->address_w = PCGraphicsAddressMode(w);
}

// FUNCTION: LEGOBATMAN 0x006e4da0
nueffecttex_s *Unk_006e4da0(void) {
  for (i32 i = 0; i != 32; ++i) {
    if (!g_unk0299656c[i]) {
      g_unk0299656c[i] = 1;
      return &g_unk00b10ad8[i];
    }
  }
  Unk_006e40d0();
  return 0;
}

extern char g_unk012449d0[];
extern i32 g_unk029dcbb8;

// FUNCTION: LEGOBATMAN 0x006e4dd0
void FUN_006e4dd0(Unk6e4dd0Tex *t) {
  f32 m = t->fmt != 1 ? 1.5f : 1.0f;
  i32 sz = -(t->w * t->h) * 4;
  g_unk029dcbb8 += (u32)(sz * m);
  if (t->f2c == -1 && t->a != 0) {
    t->a->Release();
    t->a = 0;
  }
  t->w = 0;
  t->h = 0;
  t->f8 = 0;
  t->fmt = 0;
  t->fc = 0;
  t->f10 = 1;
  t->f14 = 0;
  t->f18 = 0;
  t->f1c = 0;
  t->a = 0;
  t->f2c = -1;
  t->f30 = 0;
  t->f34 = 0;
  FUN_006e4500((Unk_006e4500_s *)&t->f20);
  IUnknown **surface = &t->b;
  if (*surface != 0) {
    (*surface)->Release();
    *surface = 0;
  }
}

struct Unk6e5060Src {
  char pad0[0x7c];
  IDirect3DTexture9 *d3dtex;
};
struct NuTexUnk006e6880Tex;

// GLOBAL: LEGOBATMAN 0x009d08d0
extern CD3DCoreGrab g_d3dCoreGrab;

// FUNCTION: LEGOBATMAN 0x006e4ea0
void Unk_006e4ea0(void) {}

// FUNCTION: LEGOBATMAN 0x006e4eb0
void FUN_006e4eb0(Unk6e4dd0Tex *t, i32 w, i32 h, i32 levels, i32 usage,
                  i32 pool, i32 format) {
  u32 d3d_usage;
  i32 memory_delta;
  f32 multiplier;
  t->w = (u16)w;
  t->h = (u16)h;
  t->fmt = (u16)levels;
  t->fc = (u16)levels;
  t->f8 = 0;
  t->f10 = 1;
  t->f14 = format;
  t->f18 = usage;
  t->f1c = pool;
  t->f2c = -1;
  t->b = NULL;
  t->f30 = 0;
  t->f34 = 0;
  FUN_006e4500((Unk_006e4500_s *)&t->f20);
  if (PCGraphicsFormatToD3d(format) == D3DFMT_D24S8) {
    t->f1c = 0;
    t->fmt = 1;
    PCDeviceCreateDepthSurface(
        t->w, t->h, PCGraphicsFormatToD3d(format),
        (*(PC_DEVICE_BACKEND *)&g_d3dCoreGrab).GetMultisampleType(),
        (*(PC_DEVICE_BACKEND *)&g_d3dCoreGrab).GetMultisampleQuality(), TRUE,
        (void **)&t->b, NULL);
    g_unk029dcbb8 += (i32)((u32)t->w * t->h * 4u);
    return;
  }
  d3d_usage = PCGraphicsUsageToD3d(format, t->f18);
  PCDeviceCreateTexture(t->w, t->h, t->fmt, d3d_usage,
                        PCGraphicsFormatToD3d(format), t->f1c, (void **)&t->a);
  t->fmt = (u16)((IDirect3DTexture9 *)t->a)->GetLevelCount();
  multiplier = t->fmt != 1 ? 1.5f : 1.0f;
  memory_delta = (i32)((u32)t->w * t->h * 4u);
  g_unk029dcbb8 += (u32)(memory_delta * multiplier);
}

// FUNCTION: LEGOBATMAN 0x006e5040
void Unk_006e5040(void) {}

// FUNCTION: LEGOBATMAN 0x006e5050
void Unk_006e5050(void) {}

// FUNCTION: LEGOBATMAN 0x006e5060
void FUN_006e5060(Unk6e5060Out *out, i32 tex_id) {
  IDirect3DTexture9 *tex =
      ((Unk6e5060Src *)((NuTexUnk006e6880Tex * (*)(i32))
                            NuTextureGetDimensions)(tex_id))
          ->d3dtex;
  out->tex = tex;
  if (tex == 0) {
    memset(out, 0, 0x38);
    return;
  }
  D3DSURFACE_DESC desc;
  tex->GetLevelDesc(0, &desc);
  out->w = (u16)desc.Width;
  out->h = (u16)desc.Height;
  out->f8 = 0;
  out->fa = (u16)out->tex->GetLevelCount();
  out->fc = out->fa;
  out->f10 = 1;
  out->f14 = Unk_006e4630(desc.Format);
  out->f2c = tex_id;
  out->f30 = 0;
  out->f34 = 0;
  out->f18 = desc.Usage & 1;
  out->f1c = desc.Pool;
  FUN_006e4500((Unk_006e4500_s *)&out->f20);
}

typedef struct Unk_006e5150_s {
  u8 unk_00[0x2c];
  i32 value; // 0x2c
} Unk_006e5150_t;

// FUNCTION: LEGOBATMAN 0x006e5150
i32 Unk_006e5150(Unk_006e5150_t *p) { return p->value; }

// FUNCTION: LEGOBATMAN 0x006e5160
u32 *PCGraphicsEffectTextureSampler(UnkGraphicsRenderTexture *texture) {
  return &texture->flags;
}

struct PCEffectTexView {
  void *resource;
};

struct Unk6e5270View {
  char pad0[0x30];
  i32 value;
};

typedef struct Unk_006e5170_s {
  u8 unk_00[0x30];
  i32 value; // 0x30
} Unk_006e5170_t;

// FUNCTION: LEGOBATMAN 0x006e5170
i32 Unk_006e5170(Unk_006e5170_t *p) { return p->value; }

typedef struct Unk_006e5180_s {
  u8 unk_00[0x34];
  i32 value; // 0x34
} Unk_006e5180_t;

// FUNCTION: LEGOBATMAN 0x006e5180
i32 Unk_006e5180(Unk_006e5180_t *p) { return p->value; }

extern void PCGraphicsResizeEffectTexture(Unk6e4dd0Tex *texture, i32 width,
                                          i32 height, i32 levels);

// FUNCTION: LEGOBATMAN 0x006f3ad0
void PCGraphicsResizeEffectTextureToScreen(Unk6e4dd0Tex *texture, u32 divisor,
                                           i32 levels) {
  PCGraphicsResizeEffectTexture(
      texture, g_d3dCoreGrab.parameters.back_buffer_width / divisor,
      g_d3dCoreGrab.parameters.back_buffer_height / divisor, levels);
}

// FUNCTION: LEGOBATMAN 0x006f3b00
void Unk_006f3b00(Unk6e4dd0Tex *texture, i32 width, i32 height, i32 levels) {
  PCGraphicsResizeEffectTexture(texture, width, height, levels);
}

// FUNCTION: LEGOBATMAN 0x006e5190
void PCGraphicsResizeEffectTexture(Unk6e4dd0Tex *texture, i32 width, i32 height,
                                   i32 levels) {
  if (texture == NULL) {
    return;
  }
  f32 m = texture->fmt != 1 ? 1.5f : 1.0f;
  i32 sz = (i32)((0u - (u32)texture->w * texture->h) * 4u);
  g_unk029dcbb8 += (u32)(sz * m);
  if (texture->f2c == -1 && texture->a != NULL) {
    texture->a->Release();
    texture->a = NULL;
  }
  if (texture->b != NULL) {
    texture->b->Release();
    texture->b = NULL;
  }
  FUN_006e4eb0(texture, width > 0 ? width : texture->w,
               height > 0 ? height : texture->h,
               levels > 0 ? levels : texture->fc, texture->f18, texture->f1c,
               texture->f14);
}

// FUNCTION: LEGOBATMAN 0x006e5270
void SetUnk6e5270Value(Unk6e5270View *p) {
  if (p != NULL) {
    p->value = nuapi.frame_count;
  }
}

// FUNCTION: LEGOBATMAN 0x006e5290
void SetUnk6e5290Value(Unk6e5270View *p) {
  if (p != NULL) {
    *(i32 *)((char *)p + 0x34) = nuapi.frame_count;
  }
}

// FUNCTION: LEGOBATMAN 0x006e52b0
void PCGraphicsBindEffectTexture(PCEffectTexView *texture, u32 stage) {
  if (texture != NULL) {
    PCDeviceSetTexture(stage, texture->resource);
  } else {
    PCDeviceSetTexture(stage, NULL);
  }
}

// ID3DXEffect, down to the one method used here.
struct PCTexEffect;
struct PCTexEffectVt {
  u8 pad00[0xd0];
  i32(__stdcall *SetTexture)(PCTexEffect *, const char *, void *);
};
struct PCTexEffect {
  PCTexEffectVt *vt;
};

// FUNCTION: LEGOBATMAN 0x006e52e0
void PCGraphicsEffectSetTexture(PCEffectTexView *texture, PCTexEffect *effect,
                                const char *parameter) {
  effect->vt->SetTexture(effect, parameter, texture->resource);
}

// GLOBAL: LEGOBATMAN 0x00b10a18
extern i32 dat_00b10a18[4][12];

struct Unk6e5300Entry {
  IUnknown *a;
  u16 w;
  u16 h;
  u16 pad8;
  u16 fmt;
  char padc[0x28 - 0xc];
  IUnknown *b;
  i32 f2c;
  char pad30[0x38 - 0x30];
};

extern i32 g_unk029dcbb8;

// FUNCTION: LEGOBATMAN 0x006e5300
void FUN_006e5300(void) {
  for (i32 i = 0; i != 32; i++) {
    if (g_unk0299656c[i] != 0 &&
        ((Unk6e5300Entry *)g_unk00b10ad8)[i].f2c == -1) {
      if (((Unk6e5300Entry *)g_unk00b10ad8)[i].a != 0) {
        ((Unk6e5300Entry *)g_unk00b10ad8)[i].a->Release();
        ((Unk6e5300Entry *)g_unk00b10ad8)[i].a = 0;
      }
      if (((Unk6e5300Entry *)g_unk00b10ad8)[i].b != 0) {
        ((Unk6e5300Entry *)g_unk00b10ad8)[i].b->Release();
        ((Unk6e5300Entry *)g_unk00b10ad8)[i].b = 0;
      }
      f32 m = ((Unk6e5300Entry *)g_unk00b10ad8)[i].fmt != 1 ? 1.5f : 1.0f;
      i32 sz = -(((Unk6e5300Entry *)g_unk00b10ad8)[i].w *
                 ((Unk6e5300Entry *)g_unk00b10ad8)[i].h) *
               4;
      g_unk029dcbb8 += (u32)(sz * m);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006e53d0
void FUN_006e53d0(i32 unused) {
  for (i32 i = 0; i != 32; i++) {
    Unk6e4dd0Tex *e = &((Unk6e4dd0Tex *)g_unk00b10ad8)[i];
    if (g_unk0299656c[i] != 0 && e->f10 - 1 == 0 && e->f2c == -1 && e->a == 0 &&
        e->b == 0) {
      FUN_006e4eb0(e, e->w, e->h, e->fmt, e->f18, e->f1c, e->f14);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006e5440
static __declspec(noinline) void FUN_006e5440(i32 *value) { value[1]--; }

// Keeps FUN_006e5440 alive and static: its callers are not known.
void Unk_InlineUser_006e5440(i32 *value) { FUN_006e5440(value); }

// FUNCTION: LEGOBATMAN 0x006e5450
static __declspec(noinline) i32 FUN_006e5450(i32 *value) { return *value; }

// Keeps FUN_006e5450 alive and static: its callers are not known.
i32 Unk_InlineUser_006e5450(i32 *value) { return FUN_006e5450(value); }

// FUNCTION: LEGOBATMAN 0x006e5460
static __declspec(noinline) i32 FUN_006e5460(i32 *value) { return *value; }

// Keeps FUN_006e5460 alive and static: its callers are not known.
i32 Unk_InlineUser_006e5460(i32 *value) { return FUN_006e5460(value); }

// FUNCTION: LEGOBATMAN 0x006e5470
static __declspec(noinline) void FUN_006e5470(i32 *value) { value[1]--; }

// Keeps FUN_006e5470 alive and static: its callers are not known.
void Unk_InlineUser_006e5470(i32 *value) { FUN_006e5470(value); }

struct Unk006f6410Obj;
void FUN_006964a0(char *, Unk006f6410Obj *);

// FUNCTION: LEGOBATMAN 0x006e5480
static void FUN_006e5480(char *p, Unk006f6410Obj *o) { FUN_006964a0(p, o); }

// FUNCTION: LEGOBATMAN 0x006e5490
static __declspec(noinline) i32 FUN_006e5490(i32 *value) { return *value; }

// Keeps FUN_006e5490 alive and static: its callers are not known.
i32 Unk_InlineUser_006e5490(i32 *value) { return FUN_006e5490(value); }

// FUNCTION: LEGOBATMAN 0x006e54a0
static __declspec(noinline) void FUN_006e54a0(i32 *value) { value[1]--; }

// Keeps FUN_006e54a0 alive and static: its callers are not known.
void Unk_InlineUser_006e54a0(i32 *value) { FUN_006e54a0(value); }

// GLOBAL: LEGOBATMAN 0x009d10c4
extern i32 PCDeviceHardwareVertexProcessingPC;

// FUNCTION: LEGOBATMAN 0x006e54b0
i32 Unk_006e54b0(void) { return PCDeviceHardwareVertexProcessingPC; }

// FUNCTION: LEGOBATMAN 0x006e54c0
static void FUN_006e54c0(i32 value) { FUN_00692d10(0x11, (void *)value); }

void FUN_00692d70(i32 a, i32 b, i32 c, i32 d);

// FUNCTION: LEGOBATMAN 0x006e54d0
static void FUN_006e54d0(i32 value) { FUN_00692d70(0x11, 0, 1, value); }

// FUNCTION: LEGOBATMAN 0x006e54e0
u8 *Unk_006e54e0(void) { return ((u8 *)dat_00b10a18[1]); }

// FUNCTION: LEGOBATMAN 0x006e54f0
char *Unk_006e54f0(void) { return ((char *)dat_00b10a18[0]); }

// FUNCTION: LEGOBATMAN 0x006e5500
u8 *Unk_006e5500(void) { return ((u8 *)dat_00b10a18[3]); }

// FUNCTION: LEGOBATMAN 0x006e5510
u8 *Unk_006e5510(void) { return ((u8 *)dat_00b10a18[2]); }

// FUNCTION: LEGOBATMAN 0x006e5520
static void FUN_006e5520(i32 *s) {
  dat_00b10a18[1][0] = s[0];
  dat_00b10a18[1][1] = s[1];
  dat_00b10a18[1][2] = s[2];
  dat_00b10a18[1][3] = s[3];
  dat_00b10a18[1][4] = s[4];
  dat_00b10a18[1][5] = s[5];
  dat_00b10a18[1][6] = s[6];
  dat_00b10a18[1][7] = s[7];
  dat_00b10a18[1][8] = s[8];
  dat_00b10a18[1][9] = s[9];
  dat_00b10a18[1][10] = s[10];
  dat_00b10a18[1][11] = s[11];
}

// FUNCTION: LEGOBATMAN 0x006e5590
static void FUN_006e5590(i32 *s) {
  dat_00b10a18[0][0] = s[0];
  dat_00b10a18[0][1] = s[1];
  dat_00b10a18[0][2] = s[2];
  dat_00b10a18[0][3] = s[3];
  dat_00b10a18[0][4] = s[4];
  dat_00b10a18[0][5] = s[5];
  dat_00b10a18[0][6] = s[6];
  dat_00b10a18[0][7] = s[7];
  dat_00b10a18[0][8] = s[8];
  dat_00b10a18[0][9] = s[9];
  dat_00b10a18[0][10] = s[10];
  dat_00b10a18[0][11] = s[11];
}

// FUNCTION: LEGOBATMAN 0x006e5600
static void FUN_006e5600(i32 *s) {
  dat_00b10a18[3][0] = s[0];
  dat_00b10a18[3][1] = s[1];
  dat_00b10a18[3][2] = s[2];
  dat_00b10a18[3][3] = s[3];
  dat_00b10a18[3][4] = s[4];
  dat_00b10a18[3][5] = s[5];
  dat_00b10a18[3][6] = s[6];
  dat_00b10a18[3][7] = s[7];
  dat_00b10a18[3][8] = s[8];
  dat_00b10a18[3][9] = s[9];
  dat_00b10a18[3][10] = s[10];
  dat_00b10a18[3][11] = s[11];
}

// FUNCTION: LEGOBATMAN 0x006e5670
static void FUN_006e5670(i32 *s) {
  dat_00b10a18[2][0] = s[0];
  dat_00b10a18[2][1] = s[1];
  dat_00b10a18[2][2] = s[2];
  dat_00b10a18[2][3] = s[3];
  dat_00b10a18[2][4] = s[4];
  dat_00b10a18[2][5] = s[5];
  dat_00b10a18[2][6] = s[6];
  dat_00b10a18[2][7] = s[7];
  dat_00b10a18[2][8] = s[8];
  dat_00b10a18[2][9] = s[9];
  dat_00b10a18[2][10] = s[10];
  dat_00b10a18[2][11] = s[11];
}

struct NuTexMat16 {
  u32 d[16];
};
// GLOBAL: LEGOBATMAN 0x00b109d0
NuTexMat16 g_unk00b109d0;
// GLOBAL: LEGOBATMAN 0x029965b0
extern NUMTX g_unk029965b0;
// GLOBAL: LEGOBATMAN 0x00b08080
NuTexMat16 g_unk00b08080;
// GLOBAL: LEGOBATMAN 0x0299659c
extern "C" extern NUVEC4 PcGeometryDistanceOrigin;

// FUNCTION: LEGOBATMAN 0x006e56e0
NuTexMat16 *Unk_006e56e0(void) { return &g_unk00b109d0; }

// FUNCTION: LEGOBATMAN 0x006e56f0
NuTexMat16 *Unk_006e56f0(void) { return (NuTexMat16 *)&g_unk029965b0; }

// FUNCTION: LEGOBATMAN 0x006e5700
NuTexMat16 *Unk_006e5700(void) { return &g_unk00b08080; }

// FUNCTION: LEGOBATMAN 0x006e5710
u32 *Unk_006e5710(void) { return (u32 *)&PcGeometryDistanceOrigin; }

extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
extern i32 g_unk009a1a7c;

// GLOBAL: LEGOBATMAN 0x00b109c0
extern NUVEC4 g_rndr_b109c0;

// FUNCTION: LEGOBATMAN 0x006e5720
static void PcDisplaySetTint(const NUVEC4 *tint) {
  *(NUVEC4 *)((u8 *)&g_rndr_b109c0) = *tint;
  FUN_00692d10(0x37, (NUVEC4 *)tint);
}

// FUNCTION: LEGOBATMAN 0x006e5750
u8 *Unk_006e5750(void) { return ((u8 *)&g_rndr_b109c0); }

struct Unk006effa0Dev;
// GLOBAL: LEGOBATMAN 0x029dcbf4
extern Unk006effa0Dev *g_rndr_29dcbf4;

// FUNCTION: LEGOBATMAN 0x006e5760
static void FUN_006e5760(i32 mode) {
  switch (mode) {
  case 0:
    PCDeviceSetRenderState(D3DRS_CULLMODE, 1);
    PCDeviceSetRenderState(D3DRS_ALPHATESTENABLE, 0);
    PCDeviceSetRenderState(D3DRS_ALPHABLENDENABLE, 0);
    PCDeviceSetRenderState(D3DRS_ZENABLE, 0);
    PCDeviceSetRenderState(D3DRS_STENCILENABLE, 0);
    break;
  case 2:
    PCDeviceSetRenderState(D3DRS_CULLMODE, 1);
    PCDeviceSetRenderState(D3DRS_ALPHATESTENABLE, 0);
    PCDeviceSetRenderState(D3DRS_ALPHABLENDENABLE, 0);
    PCDeviceSetRenderState(D3DRS_ZENABLE, 1);
    PCDeviceSetRenderState(D3DRS_ZWRITEENABLE, 0);
    PCDeviceSetRenderState(D3DRS_ZFUNC, 4);
    break;
  case 1:
    PCDeviceSetRenderState(D3DRS_CULLMODE, 1);
    PCDeviceSetRenderState(D3DRS_ALPHATESTENABLE, 0);
    PCDeviceSetRenderState(D3DRS_ALPHABLENDENABLE, 0);
    PCDeviceSetRenderState(D3DRS_ZENABLE, 1);
    PCDeviceSetRenderState(D3DRS_ZWRITEENABLE, 1);
    PCDeviceSetRenderState(D3DRS_ZFUNC, 8);
    break;
  case 4:
    PCDeviceSetRenderState(D3DRS_CULLMODE, 1);
    PCDeviceSetRenderState(D3DRS_ALPHATESTENABLE, 1);
    PCDeviceSetRenderState(D3DRS_ALPHABLENDENABLE, 1);
    PCDeviceSetRenderState(D3DRS_ZENABLE, 1);
    PCDeviceSetRenderState(D3DRS_ZFUNC, 4);
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x006e5860
static void FUN_006e5860(u32 mode) {
  switch (mode) {
  case 0:
    PCDeviceSetRenderState(D3DRS_STENCILENABLE, 0);
    break;
  case 1:
    PCDeviceSetRenderState(D3DRS_STENCILENABLE, 1);
    PCDeviceSetRenderState(D3DRS_TWOSIDEDSTENCILMODE, 1);
    PCDeviceSetRenderState(D3DRS_STENCILFUNC, 8);
    PCDeviceSetRenderState(D3DRS_CCW_STENCILFUNC, 8);
    PCDeviceSetRenderState(D3DRS_STENCILZFAIL, 8);
    PCDeviceSetRenderState(D3DRS_CCW_STENCILZFAIL, 7);
    PCDeviceSetRenderState(D3DRS_STENCILPASS, 1);
    PCDeviceSetRenderState(D3DRS_CCW_STENCILPASS, 1);
    PCDeviceSetRenderState(D3DRS_STENCILREF, 0xff);
    PCDeviceSetRenderState(D3DRS_STENCILMASK, 0xff);
    PCDeviceSetRenderState(D3DRS_STENCILWRITEMASK, 0xff);
    break;
  case 2:
    PCDeviceSetRenderState(D3DRS_CULLMODE, 2);
    PCDeviceSetRenderState(D3DRS_TWOSIDEDSTENCILMODE, 0);
    PCDeviceSetRenderState(D3DRS_ZENABLE, 0);
    PCDeviceSetRenderState(D3DRS_STENCILFUNC, 3);
    PCDeviceSetRenderState(D3DRS_STENCILREF, 1);
    PCDeviceSetRenderState(D3DRS_STENCILPASS, 2);
    PCDeviceSetRenderState(D3DRS_STENCILZFAIL, 1);
    PCDeviceSetRenderState(D3DRS_STENCILFAIL, 1);
    PCDeviceSetRenderState(D3DRS_STENCILMASK, 0xff);
    PCDeviceSetRenderState(D3DRS_STENCILWRITEMASK, 0xff);
    break;
  case 3:
    PCDeviceSetRenderState(D3DRS_STENCILENABLE, 1);
    PCDeviceSetRenderState(D3DRS_TWOSIDEDSTENCILMODE, 1);
    PCDeviceSetRenderState(D3DRS_STENCILFUNC, 6);
    PCDeviceSetRenderState(D3DRS_CCW_STENCILFUNC, 6);
    PCDeviceSetRenderState(D3DRS_STENCILZFAIL, 6);
    PCDeviceSetRenderState(D3DRS_CCW_STENCILZFAIL, 6);
    PCDeviceSetRenderState(D3DRS_STENCILPASS, 1);
    PCDeviceSetRenderState(D3DRS_CCW_STENCILPASS, 1);
    PCDeviceSetRenderState(D3DRS_STENCILFAIL, 1);
    PCDeviceSetRenderState(D3DRS_CCW_STENCILFAIL, 1);
    PCDeviceSetRenderState(D3DRS_STENCILREF, 0);
    PCDeviceSetRenderState(D3DRS_STENCILMASK, 0);
    PCDeviceSetRenderState(D3DRS_STENCILWRITEMASK, 0);
    break;
  case 4:
    PCDeviceSetRenderState(D3DRS_CULLMODE, 2);
    PCDeviceSetRenderState(D3DRS_STENCILENABLE, 1);
    PCDeviceSetRenderState(D3DRS_TWOSIDEDSTENCILMODE, 0);
    PCDeviceSetRenderState(D3DRS_STENCILFUNC, 6);
    PCDeviceSetRenderState(D3DRS_STENCILZFAIL, 6);
    PCDeviceSetRenderState(D3DRS_STENCILPASS, 1);
    PCDeviceSetRenderState(D3DRS_STENCILFAIL, 1);
    PCDeviceSetRenderState(D3DRS_STENCILREF, 0);
    PCDeviceSetRenderState(D3DRS_STENCILMASK, 0);
    PCDeviceSetRenderState(D3DRS_STENCILWRITEMASK, 0);
    break;
  case 5:
    PCDeviceSetRenderState(D3DRS_CULLMODE, 3);
    PCDeviceSetRenderState(D3DRS_STENCILENABLE, 1);
    PCDeviceSetRenderState(D3DRS_TWOSIDEDSTENCILMODE, 0);
    PCDeviceSetRenderState(D3DRS_STENCILFUNC, 6);
    PCDeviceSetRenderState(D3DRS_STENCILZFAIL, 6);
    PCDeviceSetRenderState(D3DRS_STENCILPASS, 1);
    PCDeviceSetRenderState(D3DRS_STENCILFAIL, 1);
    PCDeviceSetRenderState(D3DRS_STENCILREF, 0);
    PCDeviceSetRenderState(D3DRS_STENCILMASK, 0);
    PCDeviceSetRenderState(D3DRS_STENCILWRITEMASK, 0);
    break;
  case 6:
    PCDeviceSetRenderState(D3DRS_CULLMODE, 2);
    PCDeviceSetRenderState(D3DRS_TWOSIDEDSTENCILMODE, 0);
    PCDeviceSetRenderState(D3DRS_ZENABLE, 0);
    PCDeviceSetRenderState(D3DRS_STENCILFUNC, 6);
    PCDeviceSetRenderState(D3DRS_STENCILZFAIL, 1);
    PCDeviceSetRenderState(D3DRS_STENCILPASS, 3);
    PCDeviceSetRenderState(D3DRS_STENCILFAIL, 1);
    PCDeviceSetRenderState(D3DRS_STENCILREF, 0);
    PCDeviceSetRenderState(D3DRS_STENCILMASK, 0);
    PCDeviceSetRenderState(D3DRS_STENCILWRITEMASK, 0);
    break;
  case 7:
    PCDeviceSetRenderState(D3DRS_STENCILENABLE, 1);
    PCDeviceSetRenderState(D3DRS_TWOSIDEDSTENCILMODE, 0);
    PCDeviceSetRenderState(D3DRS_ZENABLE, 0);
    PCDeviceSetRenderState(D3DRS_STENCILFUNC, 3);
    PCDeviceSetRenderState(D3DRS_STENCILZFAIL, 1);
    PCDeviceSetRenderState(D3DRS_STENCILPASS, 2);
    PCDeviceSetRenderState(D3DRS_STENCILFAIL, 2);
    PCDeviceSetRenderState(D3DRS_STENCILREF, 0);
    PCDeviceSetRenderState(D3DRS_STENCILMASK, 0xff);
    PCDeviceSetRenderState(D3DRS_STENCILWRITEMASK, 0xff);
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x006e5b00
static void PcDisplaySetHandlerMaterial(i32 material) {
  (*(i32 *)&g_rndr_29dcbf4) = material;
}

// FUNCTION: LEGOBATMAN 0x006e5b10
i32 Unk_006e5b10(void) { return (*(i32 *)&g_rndr_29dcbf4); }

// FUNCTION: LEGOBATMAN 0x006e5b20
static void SetDepthMode(i32 mode) {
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

// FUNCTION: LEGOBATMAN 0x006e5bb0
static void FUN_006e5bb0(i32 mode, u32 arg) {
  if (PCDeviceStateCacheEnabled != 0 && g_unk009d6978.state_key == mode &&
      mode != 10) {
    return;
  }
  PCDeviceSetRenderState(0xce, 0);
  switch (mode) {
  case 0:
  case 15:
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
  case 10:
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(0xf, 1);
    PCDeviceSetRenderState(0x18, arg);
    PCDeviceSetRenderState(0x19, 7);
    break;
  }
  g_unk009d6978.state_key = mode;
}

// FUNCTION: LEGOBATMAN 0x006e5cd0
void Unk_006e5cd0(void) {}

// FUNCTION: LEGOBATMAN 0x006e5ce0
void Unk_006e5ce0(void) {}

// FUNCTION: LEGOBATMAN 0x006e5cf0
static void FUN_006e5cf0(Unk6e5cf0 *t, i32 zero) {
  if (t->enabled != 0) {
    i32 packed = (i32)t->color;
    NUVEC4 colour;
    NUVEC4 params;
    colour.x = (f32)((f32)(packed & 255) / 255.0);
    colour.y = (f32)((f32)((packed >> 8) & 255) / 255.0);
    colour.z = (f32)((f32)((packed >> 16) & 255) / 255.0);
    colour.w = (f32)((f32)((packed >> 24) & 255) / 255.0);
    params.x = t->f8;
    params.y = t->fc;
    params.z = t->f14;
    params.w = t->f10;
    NUVEC4 black = {0.0f, 0.0f, 0.0f, 1.0f};
    FUN_00692d10(0x43, (zero != 0 ? &black.x : &colour.x));
    FUN_00692d10(0x44, &params.x);
  } else {
    NUVEC4 params = {0.0f, 0.0f, 0.0f, 0.0f};
    FUN_00692d10(0x44, &params.x);
  }
}

// FUNCTION: LEGOBATMAN 0x006e5de0
static void Unk_006e5de0(const Unk006ec850State *src) {
  g_unk009a18cc = *src;
  if (g_unk009a18c8 == 0) {
    FUN_006e5cf0(&g_unk009a18cc.tex, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x006e5e10
static void Unk_006e5e10(i32 value) {
  if (g_unk009a18c8 != value) {
    g_unk009a18c8 = value;
    FUN_006e5cf0(&g_unk009a18cc.tex, value);
  }
}

// FUNCTION: LEGOBATMAN 0x006e5e30
void Unk_006e5e30(void) {}

// FUNCTION: LEGOBATMAN 0x006e5e40
void Unk_006e5e40(void) {}

// FUNCTION: LEGOBATMAN 0x006e5e50
i32 Unk_006e5e50(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006e5e60
void Unk_006e5e60(void) {}

// FUNCTION: LEGOBATMAN 0x006e5e70
i32 Unk_006e5e70(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006e5e80
i32 Unk_006e5e80(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006e5e90
i32 Unk_006e5e90(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006e5ea0
i32 Unk_006e5ea0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006e5eb0
i32 Unk_006e5eb0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006e5ec0
i32 Unk_006e5ec0(void *unused) { return 0; }

// FUNCTION: LEGOBATMAN 0x006e5ed0
i32 Unk_006e5ed0(void *unused) { return 0; }

// FUNCTION: LEGOBATMAN 0x006e5ee0
i32 Unk_006e5ee0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006e5ef0
void Unk_006e5ef0(void *unused0, i32 unused1, i32 *unused2) {}

// FUNCTION: LEGOBATMAN 0x006e5f00
void Unk_006e5f00(void) {}

// FUNCTION: LEGOBATMAN 0x006e5f10
void Unk_006e5f10(void) {}

// FUNCTION: LEGOBATMAN 0x006e5f20
void Unk_006e5f20(void) {}

// FUNCTION: LEGOBATMAN 0x006e5f30
void Unk_006e5f30(void) {}

// FUNCTION: LEGOBATMAN 0x006e5f40
void Unk_006e5f40(void) {}

// FUNCTION: LEGOBATMAN 0x006e5f50
void Unk_006e5f50(void) {}

// FUNCTION: LEGOBATMAN 0x006e5f60
void Unk_006e5f60(i32 unused1, u8 unused2) {}

// FUNCTION: LEGOBATMAN 0x006e5f70
void Unk_006e5f70(void) {}

// FUNCTION: LEGOBATMAN 0x006e5f80
void Unk_006e5f80(void) {}

// FUNCTION: LEGOBATMAN 0x006e5f90
i32 Unk_006e5f90(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x006e5fa0
void Unk_006e5fa0(void) {}

// FUNCTION: LEGOBATMAN 0x006e5fb0
void Unk_006e5fb0(void) {}

// FUNCTION: LEGOBATMAN 0x006e5fc0
void Unk_006e5fc0(void *p) {}

extern "C" void *NuMemAllocFn(int size, const char *file, int line);
extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);
extern i64 NuFileOpenSize(i32 id);
extern i32 NuFileRead(i32 file, void *buf, i32 size);
struct nunativetex_s;
i32 NuTexCreateNative(nunativetex_s *tex);
struct Unk6e6060Tex {
  u8 pad0[0x74];
  void *data;
  int size;
  u8 pad7c[4];
};

// FUNCTION: LEGOBATMAN 0x006e5fd0
void Unk_006e5fd0(void) {}

// FUNCTION: LEGOBATMAN 0x006e5fe0
void Unk_006e5fe0(void) {}

struct Unk_006e5ff0_Target {
  u8 unk_00[0x1c];
};

struct Unk_006e5ff0_Frame {
  Unk_006e5ff0_Target targets[5];
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e5ff0
Unk_006e5ff0_Target *PCGraphicsFramebufferTarget(Unk_006e5ff0_Frame *frame,
                                                 i32 index) {
  return &frame->targets[index];
}

// FUNCTION: LEGOBATMAN 0x006e6010
void Unk_006e6010(void) {}

// FUNCTION: LEGOBATMAN 0x006e6020
void Unk_006e6020(void) {}

// FUNCTION: LEGOBATMAN 0x006e6030
void Unk_006e6030(void) {}

// FUNCTION: LEGOBATMAN 0x006e6040
void Unk_006e6040(void) {}

// FUNCTION: LEGOBATMAN 0x006e6050
void Unk_006e6050(void) {}

// FUNCTION: LEGOBATMAN 0x006e6060
int NuTexRead(char *path, Unk6e6060Tex **cursor, void *buf_end) {
  char buf[0x400];
  if (*path == 0) {
    return 0;
  }
  if (NuStrFixExt(buf, path, "dds", 0x400) == 0) {
    Unk_006e40e0();
    return 0;
  }
  int file = NuFileOpen(buf, 0);
  if (file == 0) {
    return 0;
  }
  int size = (int)NuFileOpenSize(file);
  void *data =
      NuMemAllocFn(size, SOURCE_DIR "\\nu2api\\nu3d\\pc\\nutex_pc.cpp", 0x45);
  NuFileRead(file, data, size);
  NuFileClose(file);
  Unk6e6060Tex *tex = *cursor;
  *cursor = tex + 1;
  memset(tex, 0, 0x80);
  tex->data = data;
  tex->size = size;
  int id = NuTexCreateNative((nunativetex_s *)tex);
  NuMemFreeFn(data, SOURCE_DIR "\\nu2api\\nu3d\\pc\\nutex_pc.cpp", 0x5c);
  return id;
}

// FUNCTION: LEGOBATMAN 0x006e6170
void NuTexCreatePS(nunativetex_s *tex_) {
  NuTex *tex = (NuTex *)tex_;
  D3DSURFACE_DESC desc;
  if (tex && tex->unk74 && tex->unk78) {
    NudxFw_D3DBeginCriticalSection();
    d3dxCreateTextureFromFileInMemory(tex->unk74, tex->unk78, &tex->d3dtex);
    tex->d3dtex->GetLevelDesc(0, &desc);
    NudxFw_D3DEndCriticalSection();
    tex->width = desc.Width;
    tex->height = desc.Height;
  }
}

// FUNCTION: LEGOBATMAN 0x006e61d0
void Unk_006e61d0(void) {}

// FUNCTION: LEGOBATMAN 0x006e61e0
void NuTexDestroyPS(nunativetex_s *tex_) {
  NuTex *tex = (NuTex *)tex_;
  if (tex && tex->unk74 && tex->unk78) {
    NudxFw_D3DBeginCriticalSection();
    PCDeviceReleaseTexture(&tex->d3dtex);
    NudxFw_D3DEndCriticalSection();
  }
}

// FUNCTION: LEGOBATMAN 0x006e6210
i32 Unk_006e6210(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006e6220
int NuTexUnk006e6220(i32 unused0, i32 unused1) { return 0; }

// FUNCTION: LEGOBATMAN 0x006e6230
int NuTexUnk006e6230(i32 unused) { return -1; }

// FUNCTION: LEGOBATMAN 0x006e6240
void NuTexUnk006e6240(i32 unused) {}

// GLOBAL: LEGOBATMAN 0x029dcbbc
extern IDirect3DBaseTexture9 *g_LegoEnvTexture;
// GLOBAL: LEGOBATMAN 0x029dcbc0
extern IDirect3DBaseTexture9 *g_PhongEnvTexture;
// GLOBAL: LEGOBATMAN 0x00b0988c
extern IDirect3DTexture9 *g_permTexture2d;
// GLOBAL: LEGOBATMAN 0x02996568
extern IDirect3DTexture9 *g_permGradTexture;

// FUNCTION: LEGOBATMAN 0x006e6250
void Unk_006e6250(void) {}

// FUNCTION: LEGOBATMAN 0x006e6260
void _NuTexSetTextureWithStagePS(NuTex *tex, u32 stage) {
  PCDeviceSetTexture(stage, tex->d3dtex);
}

// FUNCTION: LEGOBATMAN 0x006e6280
i32 Unk_006e6280(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006e6290
void NuTexInitExPS() {
  PCDeviceLoadFileUnk("pc\\stuff\\LegoCubeMap.dds", &g_LegoEnvTexture);
  PCDeviceLoadFileUnk("pc\\stuff\\PhongMap.dds", &g_PhongEnvTexture);
  PCDeviceLoadFileLockedUnk("c:\\cutviewer\\permTexture2d.dds",
                            &g_permTexture2d);
  if (g_permTexture2d == 0) {
    PCDeviceLoadFileLockedUnk("c:\\_PC GSCs\\permTexture2d.dds",
                              &g_permTexture2d);
  }
  PCDeviceLoadFileLockedUnk("c:\\cutviewer\\permGradTexture.dds",
                            &g_permGradTexture);
  if (g_permGradTexture == 0) {
    PCDeviceLoadFileLockedUnk("c:\\_PC GSCs\\permGradTexture.dds",
                              &g_permGradTexture);
  }
}

// FUNCTION: LEGOBATMAN 0x006e6310
void NuTexUnk006e6310(void *unused0, void *unused1, f32 unused2, f32 unused3,
                      f32 unused4, f32 unused5, f32 unused6) {}

// FUNCTION: LEGOBATMAN 0x006e6320
void Unk_006e6320(void) {}

// FUNCTION: LEGOBATMAN 0x006e6330
void NuTexUnk006e6330() {}

extern "C" void *NuMemAllocFn(int size, const char *file, int line);
int NuTexCreateNative(nunativetex_s *tex);

// GLOBAL: LEGOBATMAN 0x009a2190
extern int g_nutex_unresolved_tid;
// GLOBAL: LEGOBATMAN 0x0099f830
extern unsigned char g_nutex_unresolved_bits[];

// FUNCTION: LEGOBATMAN 0x006e6340
int NuTexGetUnresolvedTextureTIDPS() {
  if (g_nutex_unresolved_tid == -1) {
    NuTex *tex = (NuTex *)NuMemAllocFn(
        0x80, SOURCE_DIR "\\nu2api\\nu3d\\pc\\nutex_pc.cpp", 0x107);
    memset(tex, 0, 0x80);
    tex->unk74 = (int)g_nutex_unresolved_bits;
    tex->unk78 = 0x2080;
    g_nutex_unresolved_tid = NuTexCreateNative((nunativetex_s *)tex);
  }
  return g_nutex_unresolved_tid;
}

// Bits per pixel by texture format; case bodies are in source order, the
// jump table is by case value.
// FUNCTION: LEGOBATMAN 0x006e6390
int NuTexFormatBpp(int format) {
  switch (format) {
  case 0:
  case 1:
    return 16;
  case 2:
    return 24;
  case 3:
    return 32;
  case 5:
  case 20:
    return 8;
  case 4:
    return 4;
  default:
    return 0;
  }
}

i32 NuTexFormatBpp(i32 type);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e6400
i32 NuTexImageSize(i32 type, i32 width, i32 height) {
  return NuTexFormatBpp(type) * width * height / 8;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e6430
i32 NuTexImageSizeMips(i32 type, i32 width, i32 height, i32 mips) {
  i32 bits = NuTexFormatBpp(type);
  i32 size = (bits * width * height) >> 3;
  i32 level;

  for (level = 0; level < mips;) {
    level++;
    size += ((width >> level) * (height >> level) * bits) >> 3;
  }
  return size;
}

__int64 NuFilePos(int file);
__int64 NuFileSeek(int file, __int64 offset, int whence);

struct NuTexBmpColour {
  u8 blue, green, red, reserved;
};
struct NuTexBmpFileHeader { // 2 + the 14 file bytes
  u16 pad;
  u16 type;
  u32 size;
  u16 reserved1;
  u16 reserved2;
  u32 data_offset;
};
struct NuTexBmpInfoHeader { // 40
  u32 size;
  i32 width;
  i32 height;
  u16 planes;
  u16 bit_count;
  u32 compression;
  u32 image_size;
  i32 x_pels;
  i32 y_pels;
  u32 colours_used;
  u32 colours_important;
};
struct NuTexBmp { // 0x24
  i32 type;
  i32 width;
  i32 height;
  i32 mips;
  u8 *data;    // 0x10
  u8 *palette; // 0x14
  i32 unk18[3];
};

// GLOBAL: LEGOBATMAN 0x029dddf0
extern char g_unk029dddf0[128];
// GLOBAL: LEGOBATMAN 0x029dde70
extern NuTexBmpColour g_unk029dde70[256];

// FUNCTION: LEGOBATMAN 0x006e6490
i32 _NuTexReadBitmapMM2(char *path, i32 mips, NuTexBmp *bitmap) {
  i32 file;
  NuTexBmpFileHeader file_header;
  NuTexBmpInfoHeader info_header;
  i32 palette_size;
  i32 width;
  i32 height;
  i32 levels;
  i32 row_size;
  i32 size;
  u8 *row;
  u8 *top;
  u8 *bottom;
  NuTexBmpColour swapped;
  u8 blue;
  i32 i;

  file = NuFileOpen(path, 0);
  if (file != 0) {
    if (bitmap != NULL) {
      memset(bitmap, 0, sizeof(*bitmap));
      NuFilePos(file);
      NuFileRead(file, &file_header.type, 14);
      NuFileRead(file, &info_header, sizeof(info_header));
      switch (info_header.bit_count) {
      case 32:
        bitmap->type = 3;
        palette_size = 0;
        break;
      case 24:
        bitmap->type = 2;
        palette_size = 0;
        break;
      case 4:
        bitmap->type = 4;
        palette_size = 0x40;
        NuFileRead(file, g_unk029dde70, 0x40);
        for (i = 0; i < 0x10; i++) {
          swapped = g_unk029dde70[i];
          blue = swapped.blue;
          swapped.blue = swapped.red;
          swapped.red = blue;
          g_unk029dde70[i] = swapped;
        }
        break;
      case 8:
        bitmap->type = 5;
        palette_size = 0x400;
        NuFileRead(file, g_unk029dde70, 0x400);
        for (i = 0; i < 0x100; i++) {
          swapped = g_unk029dde70[i];
          blue = swapped.blue;
          swapped.blue = swapped.red;
          swapped.red = blue;
          g_unk029dde70[i] = swapped;
        }
        break;
      default:
        Unk_006e40d0(info_header.bit_count, path);
        break;
      }
      bitmap->width = info_header.width;
      bitmap->height = info_header.height;
      bitmap->mips = mips;
      row_size = (NuTexFormatBpp(bitmap->type) * info_header.width + 7) / 8;
      width = info_header.width;
      height = info_header.height;
      levels = mips + 1;
      size = 0;
      do {
        i32 level_size = NuTexFormatBpp(bitmap->type) * height * width / 8;
        width >>= 1;
        height >>= 1;
        levels--;
        size += level_size;
      } while (levels != 0);
      bitmap->data = (u8 *)NuMemAllocFn(
          size, SOURCE_DIR "\\nu2api\\nu3d\\pc\\nutex_pc.cpp", 0x1c3);
      if (palette_size != 0) {
        bitmap->palette = (u8 *)NuMemAllocFn(
            palette_size, SOURCE_DIR "\\nu2api\\nu3d\\pc\\nutex_pc.cpp", 0x1c6);
      } else {
        bitmap->palette = NULL;
      }
      _flushall();
      NuFileSeek(file, file_header.data_offset, 0);
      NuFileRead(file, bitmap->data,
                 NuTexFormatBpp(bitmap->type) * bitmap->height * bitmap->width /
                     8);
      row = (u8 *)NuMemAllocFn(
          row_size, SOURCE_DIR "\\nu2api\\nu3d\\pc\\nutex_pc.cpp", 0x1ce);
      top = bitmap->data;
      bottom =
          top +
          NuTexFormatBpp(bitmap->type) * bitmap->height * bitmap->width / 8 -
          row_size;
      while (bottom > top) {
        memcpy(row, top, row_size);
        memcpy(top, bottom, row_size);
        memcpy(bottom, row, row_size);
        top += row_size;
        bottom -= row_size;
      }
      NuMemFreeFn(row, SOURCE_DIR "\\nu2api\\nu3d\\pc\\nutex_pc.cpp", 0x1dd);
      if (palette_size != 0) {
        memcpy(bitmap->palette, g_unk029dde70, palette_size);
      }
    }
    NuFileClose(file);
    return 1;
  }
  sprintf(g_unk029dddf0, "Cannot open file: %s", path);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006e6830
NuTexBmp *FUN_006e6830(char *path) {
  NuTexBmp *bitmap = (NuTexBmp *)NuMemAllocFn(
      sizeof(NuTexBmp), SOURCE_DIR "\\nu2api\\nu3d\\pc\\nutex_pc.cpp", 0x20f);
  if (!_NuTexReadBitmapMM2(path, 0, bitmap)) {
    NuMemFreeFn(bitmap, SOURCE_DIR "\\nu2api\\nu3d\\pc\\nutex_pc.cpp", 0x213);
    return NULL;
  }
  return bitmap;
}

struct NuTexUnk006e6880Tex {
  char pad0[0x7c];
  IDirect3DTexture9 *d3dtex;
};

static inline void *Alloc(u32 *p, i32 size) {
  void *r = (void *)((*p + 0x7f) & ~0x7f);
  *p = ((*p + 0x7f) & ~0x7f) + size;
  return r;
}

// FUNCTION: LEGOBATMAN 0x006e6880
u32 NuTexUnk006e6880(u32 *offset, i32 unused, i32 tex_id, i32 w, i32 h,
                     i32 mode) {
  u32 ret = 0;
  IDirect3DTexture9 *tex =
      ((NuTexUnk006e6880Tex * (*)(i32)) NuTextureGetDimensions)(tex_id)->d3dtex;
  D3DLOCKED_RECT lr;
  tex->LockRect(0, &lr, 0, 0x10);
  switch (mode) {
  case 0: {
    void *dst = Alloc(offset, w * h * 4);
    memcpy(dst, lr.pBits, w * h * 4);
    ret = (u32)dst;
    break;
  }
  case 1: {
    void *dst = Alloc(offset, w * h * 16);
    memcpy(dst, lr.pBits, w * h * 16);
    ret = (u32)dst;
    break;
  }
  }
  tex->UnlockRect(0);
  return ret;
}

struct Unk6e6920Info {
  i32 w; // 0x00
  i32 h; // 0x04
  char pad8[0x38 - 8];
  i32 fmt; // 0x38
};
struct Unk6e6920Tex {
  char pad0[0xc];
  u32 w; // 0x0c
  u32 h; // 0x10
  char pad14[0x1c - 0x14];
  u32 mips; // 0x1c
  char pad20[0x80 - 0x20];
  char data[1]; // 0x80
};
void NudxFw_D3DBeginCriticalSection(void);
void NudxFw_D3DEndCriticalSection(void);
u8 PcGetFlag009d58f8(void);
int bgProcIsBgThread(void);

// FUNCTION: LEGOBATMAN 0x006e6920
void FUN_006e6920(Unk6e6920Info *info, Unk6e6920Tex *tex, u32 size,
                  IDirect3DTexture9 **out) {
  *out = 0;
  i32 format = 0;
  u32 skip = 0;
  i32 type = info->fmt;
  if ((type == 1 || type == 2 || type == 6) && info->w > 16 && info->h > 16) {
    if (g_PCSettings.texture_quality == 0) {
      skip = 1;
    }
    const char *data = tex->data;
    u32 levels = tex->mips < 1 ? 1 : tex->mips;
    switch (type) {
    case 1:
    case 2:
      format = 0x31545844;
      break;
    case 6:
      format = 0x35545844;
      break;
    default:
      Unk_006e40d0();
      break;
    }
    if (skip >= levels) {
      skip = 0;
    }
    NudxFw_D3DBeginCriticalSection();
    u32 w = tex->w >> skip < 1 ? 1 : tex->w >> skip;
    u32 h = tex->h >> skip < 1 ? 1 : tex->h >> skip;
    PCDeviceCreateTexture(h, w, levels - skip, 0, format, 1, (void **)out);
    NudxFw_D3DEndCriticalSection();
    if (bgProcIsBgThread() != 0 && PcGetFlag009d58f8() != 0) {
      Sleep(10);
    }
    const char *src = data;
    u32 hh = tex->h;
    u32 ww = tex->w;
    for (u32 i = 0; i != levels; i++) {
      u32 bh = hh >> 2 < 1 ? 1 : hh >> 2;
      u32 bw = ww >> 2 < 1 ? 1 : ww >> 2;
      u32 row = bh * (format == 0x31545844 ? 8 : 16);
      if (i < skip) {
        src += row * bw;
      } else {
        D3DLOCKED_RECT lr;
        NudxFw_D3DBeginCriticalSection();
        HRESULT hr = (*out)->LockRect(i - skip, &lr, 0, 0);
        NudxFw_D3DEndCriticalSection();
        if (hr >= 0) {
          char *dst = (char *)lr.pBits;
          for (u32 n = 0; n != bw; n++) {
            memcpy(dst, src, row);
            src += row;
            dst += lr.Pitch;
          }
          NudxFw_D3DBeginCriticalSection();
          (*out)->UnlockRect(i - skip);
          NudxFw_D3DEndCriticalSection();
        }
      }
      hh = hh >> 1 >= 1 ? hh >> 1 : 1;
      ww = ww >> 1 >= 1 ? ww >> 1 : 1;
    }
  } else {
    NudxFw_D3DBeginCriticalSection();
    PCDeviceCreateTextureFromMemoryEx(tex, size, -3, -3, -1, 0, 0, 1, -1, -1, 0,
                                      0, 0, (void **)out);
    NudxFw_D3DEndCriticalSection();
  }
}

// GLOBAL: LEGOBATMAN 0x029dcbd8
extern i32 g_unk029dcbd8;

// FUNCTION: LEGOBATMAN 0x006e6b90
void Unk_006e6b90(void) {
  g_unk029dcbd8 = 0;
  g_nutex_029dcbdc = 0;
}

// FUNCTION: LEGOBATMAN 0x006e6ba0
void NuTexUnk006e6ba0() {
  g_nutex_029dcbd4 = 1;
  g_nutex_029dcbdc = 0;
}

float NuRandFloatSeeded(unsigned int *seed);

// The fields of NUMTL the water table update reads.
struct WaterMaterial {
  u8 pad00[0x60];
  f32 transform_scale; // 0x60
  u8 pad64[0x6c - 0x64];
  f32 amplitude; // 0x6c
};

// GLOBAL: LEGOBATMAN 0x029dcbe0
extern WaterMaterial *g_nutex_029dcbe0;
// GLOBAL: LEGOBATMAN 0x029dcbe4
extern i32 g_nutex_029dcbe4;
// GLOBAL: LEGOBATMAN 0x00ad31b8
extern i32 g_unk00ad31b8;
// GLOBAL: LEGOBATMAN 0x029be638
extern NUVEC4 g_unk029be638[32];
// GLOBAL: LEGOBATMAN 0x029f3d20
extern "C" NUCAMERA global_camera;

// FUNCTION: LEGOBATMAN 0x006e6bc0
void FUN_006e6bc0(f32 time, i32 unused, WaterMaterial *material) {
  NUMTX matrix;
  NUVEC scale;
  u32 seed;
  f32 radius;
  i32 i;
  scale.x = 0.5f;
  scale.y = 0.5f;
  scale.z = 0.5f;
  if (g_nutex_029dcbe0 == NULL) {
    g_nutex_029dcbe0 = material;
  }
  if (g_nutex_029dcbe4 != g_unk00ad31b8) {
    g_unk009a18c0 += material->transform_scale * g_unk009a18bc;
  }
  if (g_nutex_029dcbe0 == material && g_nutex_029dcbe4 == g_unk00ad31b8) {
    return;
  }
  g_nutex_029dcbe4 = g_unk00ad31b8;
  g_nutex_029dcbe0 = material;
  NuMtxInvR(&matrix, &global_camera.mtx);
  NuMtxScale(&matrix, &scale);
  matrix.m03 = matrix.m13 = matrix.m23 = 0.0f;
  seed = 0x11;
  radius = material->amplitude * time;
  NuRandFloatSeeded(&seed);
  for (i = 0; i < 32; ++i) {
    NUVEC point;
    NUVEC transformed;
    f64 speed =
        (NuRandFloatSeeded(&seed) * (f64)0.4f + (f64)0.8f) * g_unk009a18c0;
    point.x = NuRandFloatSeeded(&seed) * (f64)6.283f + speed;
    point.x = NuSinApprox((i32)(point.x * (f64)10430.378f)) * radius;
    point.y = 0.0f;
    speed = (NuRandFloatSeeded(&seed) * (f64)0.4f + (f64)0.7f) * g_unk009a18c0;
    point.z = NuRandFloatSeeded(&seed) * (f64)6.283f + speed;
    point.z = NuSinApprox((i32)(point.z * (f64)10430.378f)) * radius;
    NuVecMtxTransformH(&transformed, &point, &matrix);
    g_unk029be638[i].x = transformed.x;
    g_unk029be638[i].y = transformed.y;
    g_unk029be638[i].z = 1.0f;
    g_unk029be638[i].w = point.x;
  }
}

// FUNCTION: LEGOBATMAN 0x006e6d80
void NuTexUnk006e6d80() {
  if (g_nutex_029dcbe8) {
    g_nutex_029dcbe8->Release();
    g_nutex_029dcbe8 = 0;
  }
}

// ID3DXEffect, down to the one method used here.
struct WaterEffect;
struct WaterEffectVt {
  u8 pad00[0x90];
  i32(__stdcall *SetVectorArray)(WaterEffect *, const char *, const void *,
                                 u32);
};
struct WaterEffect {
  WaterEffectVt *vt;
};
struct WaterSurface {
  u8 pad00[0x3c];
  i32 first_vertex; // 0x3c
};
struct WaterGeom {
  u8 pad00[0x10];
  i32 vertex_count; // 0x10
  u8 pad14[0x2c - 0x14];
  WaterSurface *surface; // 0x2c
  u8 pad30[0x48 - 0x30];
  void *vertex_buffer; // 0x48
  u8 pad4c[0x6c - 0x4c];
  i32 stream_format; // 0x6c
};
struct WaterVertex { // 0x24
  NUVEC position;
  u8 pad0c[0x24 - 0xc];
};
struct Unk_VtObj2;
struct Unk_VtObj;
void FUN_005314f0(i32 a, i32 b, i32 c, i32 d, Unk_VtObj2 *o);
i32 FUN_00531520(Unk_VtObj *o);
void NudxFw_D3DBeginCriticalSection(void);
void NudxFw_D3DEndCriticalSection(void);

// FUNCTION: LEGOBATMAN 0x006e6da0
void _NuWaterPrepareVertexData(i32 unused, WaterGeom *geom,
                               WaterEffect *effect) {
  u32 seed;
  WaterVertex *vertices;
  f32 *indices;
  f32 *index;
  WaterVertex *vertex;
  i32 i;
  effect->vt->SetVectorArray(effect, "mtxWaterTable", g_unk029be638, 32);
  if (g_nutex_029dcbe8 == NULL) {
    PCDeviceCreateVertexBuffer(0x17700, 0x208, 0, 0,
                               (void **)&g_nutex_029dcbe8);
  }
  NudxFw_D3DBeginCriticalSection();
  FUN_005314f0(geom->surface->first_vertex * 0x24, geom->vertex_count * 0x24,
               (i32)&vertices, 0, (Unk_VtObj2 *)geom->vertex_buffer);
  FUN_005314f0(0, 0, (i32)&indices, 0x2000, (Unk_VtObj2 *)g_nutex_029dcbe8);
  index = indices;
  vertex = vertices;
  for (i = 0; i < geom->vertex_count; ++i) {
    f32 x = vertex[i].position.x;
    f32 z = vertex[i].position.z;
    u32 cell_x = (u32)x;
    u32 cell_z = (u32)z;

    seed = (((cell_z << 2) ^ cell_x) << 3) ^ (cell_z * cell_x);
    index[i] = (f32)(((i32)(NuRandFloatSeeded(&seed) * 1.5 + z) +
                      (i32)(NuRandFloatSeeded(&seed) * 1.5 + x)) &
                     0x1f);
  }
  FUN_00531520((Unk_VtObj *)geom->vertex_buffer);
  FUN_00531520((Unk_VtObj *)g_nutex_029dcbe8);
  if (geom->stream_format == 0x400 || geom->stream_format == 0x480) {
    PCDeviceSetStreamSource(2, g_nutex_029dcbe8, 0, 4);
  } else {
    PCDeviceSetStreamSource(1, g_nutex_029dcbe8, 0, 4);
  }
  NudxFw_D3DEndCriticalSection();
}

// FUNCTION: LEGOBATMAN 0x006e6f90
void Unk_006e6f90(void) { Unk_006e40e0(); }

// FUNCTION: LEGOBATMAN 0x006e6fa0
void NuTexUnk006e6fa0(float f) { NuShaderObjectBaseSetWaterSpeed(f); }

// FUNCTION: LEGOBATMAN 0x006e6fb0
void Unk_006e6fb0(void) {}

// FUNCTION: LEGOBATMAN 0x006e6fc0
void FUN_006e6fc0(void) { Unk_006e40e0(); }

// FUNCTION: LEGOBATMAN 0x006e6fd0
void Unk_006e6fd0(void) { Unk_006e40e0(); }

// FUNCTION: LEGOBATMAN 0x006e6fe0
static void Unk_006e6fe0(u32 reg, i32 floats, const f32 *data) {
  PCDeviceSetVertexShaderConstantsF(reg, data, (floats + 3) / 4);
}

// FUNCTION: LEGOBATMAN 0x006e7000
static void Unk_006e7000(u32 reg, i32 floats, const f32 *data) {
  PCDeviceSetPixelShaderConstantsF(reg, data, (floats + 3) / 4);
}

// FUNCTION: LEGOBATMAN 0x006e7020
static void FUN_006e7020(void **pair) {
  if (pair) {
    if (g_nutex_029dcbec != pair[0]) {
      PCDeviceSetVertexShader(pair[0]);
      g_nutex_029dcbec = pair[0];
    }
    if (g_nutex_029dcbf0 != pair[1]) {
      PCDeviceSetPixelShader(pair[1]);
      g_nutex_029dcbf0 = pair[1];
    }
  } else {
    PCDeviceSetVertexShader(0);
    PCDeviceSetPixelShader(0);
    g_nutex_029dcbec = 0;
    g_nutex_029dcbf0 = 0;
  }
}

extern NuTexMat16 g_unk029965f8;
extern NuTexMat16 g_unk02996118;
extern NUVEC4 g_unk00ad3b80;

extern i32 PCDeviceSamplerInvalidation[][2];
// GLOBAL: LEGOBATMAN 0x02993f74
extern u8 g_unk02993f74;
extern char g_unk012449d0[];

// FUNCTION: LEGOBATMAN 0x006e7090
void Unk_006e7090(void) {
  g_nutex_029dcbec = 0;
  g_nutex_029dcbf0 = 0;
}

// FUNCTION: LEGOBATMAN 0x006e70a0
void __stdcall Unk_006e70a0(u32 reg, const f32 *data, i32 floats) {
  PCDeviceSetVertexShaderConstantsF(reg, data, (floats + 3) / 4);
}

// FUNCTION: LEGOBATMAN 0x006e70d0
void __stdcall Unk_006e70d0(u32 reg, const f32 *data, i32 floats) {
  PCDeviceSetPixelShaderConstantsF(reg, data, (floats + 3) / 4);
}

// FUNCTION: LEGOBATMAN 0x006e7100
void Unk_006e7100(void **pair) { FUN_006e7020(pair); }

// FUNCTION: LEGOBATMAN 0x006e7110
void Unk_006e7110(void) {
  g_nutex_029dcbec = 0;
  g_nutex_029dcbf0 = 0;
}

// FUNCTION: LEGOBATMAN 0x006e7120
void NuTexResetState(void) {
  g_unk00b109d0 = *(NuTexMat16 *)&numtx_identity;
  (*(NuTexMat16 *)&g_unk029965b0) = *(NuTexMat16 *)&numtx_identity;
  g_unk00b08080 = *(NuTexMat16 *)&numtx_identity;
  g_unk029965f8 = *(NuTexMat16 *)&numtx_identity;
  g_unk02996118 = *(NuTexMat16 *)&numtx_identity;
  (*(u32 *)&PcGeometryDistanceOrigin) = (*(u32 *)&g_unk00ad3b80);
  (*(u32 *)&PcGeometryDistanceOrigin.y) = (*(u32 *)&g_unk00ad3b80.y);
  (*(u32 *)&PcGeometryDistanceOrigin.z) = (*(u32 *)&g_unk00ad3b80.z);
  (*(u32 *)&PcGeometryDistanceOrigin.w) = (*(u32 *)&g_unk00ad3b80.w);
  for (i32 i = 0; i != 16; i++) {
    PCDeviceSamplerInvalidation[i][1] = 0;
    PCDeviceSamplerInvalidation[i][0] = (i32)g_unk012449d0;
  }
  memset(PCDeviceSamplerInvalidation, 0xff, 0x80);
  memset(dat_00b10a18, 0, sizeof(dat_00b10a18));
  g_unk02993f74 = 0;
}

// The six dwords at 0x00b0ba90 are a D3DVIEWPORT9 (MinZ 0, MaxZ 1).
// FUNCTION: LEGOBATMAN 0x006e7200
void NuTexSetViewport(int x, int y, int w, int h) {
  g_nutex_viewport.X = x;
  g_nutex_viewport.Y = y;
  g_nutex_viewport.Width = w;
  g_nutex_viewport.Height = h;
  g_nutex_viewport.MinZ = 0.0f;
  g_nutex_viewport.MaxZ = 1.0f;
  NuVpSubmit(&g_nutex_viewport);
}

// FUNCTION: LEGOBATMAN 0x006e7250
void FUN_006e7250(i32 *x, i32 *y, i32 *width, i32 *height) {
  *x = g_nutex_viewport.X;
  *y = g_nutex_viewport.Y;
  *width = g_nutex_viewport.Width;
  *height = g_nutex_viewport.Height;
}

struct RPV_PREFIX {
  f32 source_x, source_y, source_right, source_bottom;
  f32 dest_x, dest_y, dest_right, dest_bottom;
  f32 width_scale, height_scale, x_offset, y_offset;
  struct {
    f32 x_scale, y_scale, x_offset, y_offset;
  } projection_adjust;
};
// GLOBAL: LEGOBATMAN 0x009a19e8
extern RPV_PREFIX RenderPostViewportPrefix;
// GLOBAL: LEGOBATMAN 0x029de270
extern NUMTX g_unk029de270;
// GLOBAL: LEGOBATMAN 0x029de2b0
extern NUMTX g_unk029de2b0;
// GLOBAL: LEGOBATMAN 0x029de2f0
extern NUMTX g_unk029de2f0;

// FUNCTION: LEGOBATMAN 0x006e7280
void FUN_006e7280(NUMTX *view, NUMTX *projection) {
  NUVEC scale;
  NUVEC translation;
  scale.z = 1.0f;
  translation.z = translation.y = translation.x = 0.0f;
  scale.x = RenderPostViewportPrefix.projection_adjust.x_scale;
  scale.y = RenderPostViewportPrefix.projection_adjust.y_scale;
  NuMtxSetScale(&g_unk029de2f0, &scale);
  translation.x = RenderPostViewportPrefix.projection_adjust.x_offset;
  translation.y = RenderPostViewportPrefix.projection_adjust.y_offset;
  NuMtxSetTranslation(&g_unk029de2b0, &translation);
  NuMtxMulH(&g_unk029de270, projection, &g_unk029de2f0);
  NuMtxMulH(&g_unk029de270, &g_unk029de270, &g_unk029de2b0);
  *(NUMTX *)&g_unk00b109d0 = *view;
  *(NUMTX *)(NuTexMat16 *)&g_unk029965b0 = g_unk029de270;
  NUMTX view_inverse;
  NuMtxInvH(&view_inverse, (NUMTX *)&g_unk00b109d0);
  NUVEC4 *origin = (NUVEC4 *)(u32 *)&PcGeometryDistanceOrigin;
  origin->x = view_inverse.m30 / view_inverse.m33;
  origin->y = view_inverse.m31 / view_inverse.m33;
  origin->z = view_inverse.m32 / view_inverse.m33;
  origin->w = g_unk009a18cc.f18;
  FUN_00692d10(0x59, (u32 *)&PcGeometryDistanceOrigin);
  NuMtxMulH((NUMTX *)&g_unk00b08080, (NUMTX *)&g_unk00b109d0,
            (NUMTX *)(NuTexMat16 *)&g_unk029965b0);
  NuMtxInvH((NUMTX *)&g_unk029965f8, (NUMTX *)&g_unk00b08080);
  FUN_00692d10(0x12, &g_unk00b109d0);
  FUN_00692d10(0x13, &g_unk00b08080);
  f32 fovy;
  f32 aspect;
  f32 z_near;
  f32 z_far;
  NuMtxGetPerspectiveD3D((NUMTX *)(NuTexMat16 *)&g_unk029965b0, &fovy, &aspect,
                         &z_near, &z_far);
  NUVEC4 depth = {z_near, z_far, z_far - z_near,
                  1.0f / ((NUMTX *)(NuTexMat16 *)&g_unk029965b0)->m22};
  FUN_00692d10(0x45, &depth);
  NUVEC4 frustum;
  NuMtxGetFrustumD3D((NUMTX *)(NuTexMat16 *)&g_unk029965b0, &frustum.x,
                     &frustum.y, &frustum.z, &frustum.w, &z_near, &z_far);
  frustum.y -= frustum.x;
  frustum.w -= frustum.z;
  FUN_00692d10(0x46, &frustum);
}

// GLOBAL: LEGOBATMAN 0x00b09808
extern i32 PCDeviceSamplerInvalidation[][2];

// FUNCTION: LEGOBATMAN 0x006e7480
i32 Unk_006e7480(i32 a) { return a; }

// A render-target attachment (unknown class) embedded in the PC filters.
struct StageTexView {
  void *resource;
  char pad[0x1c];
  u32 flags;
};

void PCGraphicsSetSamplerTuple(u32 stage, const u32 *tuple);

// FUNCTION: LEGOBATMAN 0x006f3b10
static void PCGraphicsBindStageTexture(u32 stage, StageTexView *texture) {
  if (texture != 0) {
    const u32 *tuple = &texture->flags;
    if (!Unk_006e4510((Unk_006e4510_s *)PCDeviceSamplerInvalidation[stage],
                      (Unk_006e4510_s *)tuple)) {
      PCGraphicsSetSamplerTuple(stage, tuple);
    }
    PCDeviceSetTexture(stage, texture->resource);
  } else {
    PCDeviceSetTexture(stage, 0);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e7490
void PCGraphicsSetSamplerTuple(u32 stage, const u32 *tuple) {
  union {
    f32 value;
    u32 bits;
  } bias;

  PCDeviceSetSamplerState(stage, D3DSAMP_MAXMIPLEVEL, tuple[0] & 15);
  if ((((tuple[0] >> 4) ^ tuple[0]) & 15) == 0) {
    bias.value = -10.0f;
    PCDeviceSetSamplerState(stage, D3DSAMP_MIPMAPLODBIAS, bias.bits);
  } else {
    bias.value = 0.0f;
    PCDeviceSetSamplerState(stage, D3DSAMP_MIPMAPLODBIAS, bias.bits);
  }
  PCDeviceSetSamplerState(stage, D3DSAMP_ADDRESSU, (tuple[0] >> 8) & 7);
  PCDeviceSetSamplerState(stage, D3DSAMP_ADDRESSV, (tuple[0] >> 11) & 7);
  PCDeviceSetSamplerState(stage, D3DSAMP_ADDRESSW, (tuple[0] >> 14) & 7);
  PCDeviceSetSamplerState(stage, D3DSAMP_MAGFILTER, (tuple[0] >> 17) & 7);
  PCDeviceSetSamplerState(stage, D3DSAMP_MINFILTER, (tuple[0] >> 20) & 7);
  PCDeviceSetSamplerState(stage, D3DSAMP_MIPFILTER, (tuple[0] >> 23) & 7);
  PCDeviceSetSamplerState(stage, D3DSAMP_BORDERCOLOR, tuple[1]);
  PCDeviceSamplerInvalidation[stage][0] = tuple[0];
  PCDeviceSamplerInvalidation[stage][1] = tuple[1];
}

#define NUMTL_ZMODE_OFF 3 /* no z buffer */

#define NUMTL_ZMODE_ALWAYS 2 /* z write without a z test */

#define NUMTL_ZMODE_READ_ONLY 1 /* z test, no z write */

#define NUMTL_ZMODE_NORMAL 0 /* z test (less or equal) and z write */

extern "C" void PCDeviceSetRenderState(i32 state, u32 value);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e7570
extern "C" void PCDisplayHandlerSetZModeHook(i32 mode) { SetDepthMode(mode); }

// TCS layout, from saga-pc nu2api/nustencilshadows_PC.h
typedef struct nutexbmp_s { // size 0x24
  i32 type;                 // 0x00
  i32 width;                // 0x04
  i32 height;               // 0x08
  i32 mips;                 // 0x0c
  u8 *data;                 // 0x10
  u8 *palette;              // 0x14
  u32 unknown_18[3];        // 0x18
} NUTEXBMP;

// GLOBAL: LEGOBATMAN 0x00b1ba78
extern i32 NuQFntScanY;

// GLOBAL: LEGOBATMAN 0x029d1070
extern i32 NuQFntScanX;

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h

// FUNCTION: LEGOBATMAN 0x006e7580
void Unk_006e7580(i32 mode, u32 arg) { FUN_006e5bb0(mode, arg); }

// FUNCTION: LEGOBATMAN 0x006e75a0
void Unk_006e75a0(void) { Unk_006e40d0(); }

u16 UnicodeToIndexFast(VUCHARIDX *map, i32 count, u16 unicode);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e75b0
void NuQFntAsciiToQCode(VUFNT *font, u16 *encoded, const char *text) {
  while (*text != '\0') {
    *encoded = UnicodeToIndexFast(font->unicode_map, font->unicode_count,
                                  (u16)(i16)*text);
    text++;
    encoded++;
  }
  *encoded = 0;
}

// FUNCTION: LEGOBATMAN 0x006e7600
static i32 NuQFntColumnDiffers8(NUTEXBMP *bitmap, i32 x, i32 y, i32 count,
                                i32 value) {
  i32 width = bitmap->width;
  u8 *texel = bitmap->data + width * y + x;
  i32 i;

  for (i = 0; i < count; i++) {
    if (*texel != value) {
      return 1;
    }
    texel += width;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006e7640
static i32 NuQFntColumnOpaque32(NUTEXBMP *bitmap, i32 x, i32 y, i32 count) {
  i32 width = bitmap->width;
  u8 *alpha = bitmap->data + (width * y + x) * 4 + 3;
  i32 i;

  for (i = 0; i < count && y + i < bitmap->height; i++) {
    if (*alpha != 0) {
      return 1;
    }
    alpha += width * 4;
  }
  return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e7690
static i32 NuQFntFindGlyphStart8(NUTEXBMP *bitmap, i32 count, i32 *x, i32 *y,
                                 i32 value) {
  while (1) {
    if (NuQFntColumnDiffers8(bitmap, *x, *y, count, value)) {
      return 1;
    }
    (*x)++;
    if (*x >= bitmap->width) {
      *x = 0;
      *y += count;
      if (*y + count >= bitmap->height) {
        return 0;
      }
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e7700
static i32 NuQFntFindGlyphEnd8(NUTEXBMP *bitmap, i32 count, i32 *x, i32 *y,
                               i32 value) {
  while (1) {
    if (!NuQFntColumnDiffers8(bitmap, *x, *y, count, value)) {
      return 1;
    }
    (*x)++;
    if (*x >= bitmap->width) {
      *x = 0;
      *y += count;
      if (*y + count >= bitmap->height) {
        return 0;
      }
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e7770
static i32 NuQFntFindGlyphStart32(NUTEXBMP *bitmap, i32 count, i32 *x, i32 *y) {
  while (1) {
    if (NuQFntColumnOpaque32(bitmap, *x, *y, count)) {
      return 1;
    }
    (*x)++;
    if (*x >= bitmap->width) {
      *x = 0;
      *y += count;
      if (*y + count >= bitmap->height) {
        return 0;
      }
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e77f0
static i32 NuQFntFindGlyphEnd32(NUTEXBMP *bitmap, i32 count, i32 *x, i32 *y) {
  while (1) {
    if (!NuQFntColumnOpaque32(bitmap, *x, *y, count)) {
      return 1;
    }
    (*x)++;
    if (*x >= bitmap->width) {
      *x = 0;
      *y += count;
      if (*y + count >= bitmap->height) {
        return 0;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006e7880
void Unk_006e7880(void) {
  NuQFntScanY = 0;
  NuQFntScanX = 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e7890
i32 NuQFntNextGlyph8(NUTEXBMP *bitmap, i32 count, i32 value, f32 *x, f32 *y,
                     f32 *width) {
  i32 exhausted = 0;
  i32 start;

  if (!NuQFntFindGlyphStart8(bitmap, count, &NuQFntScanX, &NuQFntScanY,
                             value)) {
    exhausted = 1;
    NuQFntScanX = 0;
    NuQFntScanY = 0;
  }
  *x = (f32)NuQFntScanX;
  *y = (f32)NuQFntScanY;
  start = NuQFntScanX;
  if (!NuQFntFindGlyphEnd8(bitmap, count, &NuQFntScanX, &NuQFntScanY, value)) {
    exhausted = 1;
    NuQFntScanX = bitmap->width;
    NuQFntScanY = bitmap->height;
  }
  *width = (f32)(NuQFntScanX - start);
  return exhausted;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e7950
i32 NuQFntNextGlyph32(NUTEXBMP *bitmap, i32 count, f32 *x, f32 *y, f32 *width) {
  i32 exhausted = 0;
  i32 start;

  if (!NuQFntFindGlyphStart32(bitmap, count, &NuQFntScanX, &NuQFntScanY)) {
    exhausted = 1;
    NuQFntScanY = 0;
    NuQFntScanX = 0;
  }
  *x = (f32)NuQFntScanX;
  *y = (f32)NuQFntScanY;
  start = NuQFntScanX;
  if (!NuQFntFindGlyphEnd32(bitmap, count, &NuQFntScanX, &NuQFntScanY)) {
    exhausted = 1;
    NuQFntScanX = bitmap->width;
    NuQFntScanY = bitmap->height;
  }
  *width = (f32)(NuQFntScanX - start);
  return exhausted;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e7a00
static u16 NuQFntMapLookup(VUCHARIDX *map, i32 count, u16 unicode) {
  for (u16 i = 0; i < count; i++) {
    if (map[i].unicode == unicode) {
      return map[i].index;
    }
  }
  return 0xffff;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e7a30
static i32 NuQFntMapAdd(VUCHARIDX *map, i32 slot, u16 unicode, u16 index) {
  if (slot > 808 || slot < 0) {
    Unk_006e40d0();
  }
  map[slot].unicode = unicode;
  map[slot].index = index;
  return slot + 1;
}

struct numtl_s *NuMtlCreateEx(i32 count, u32 plane);
void NuMtlUpdate(struct numtl_s *mtl);
i32 NuTexGetWidth(i32 tex_id);
i32 NuTexGetHeight(i32 tex_id);

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e7a60
static i32 NuQFntAtlasReadPS(VUFNT *font, i32 texture_id, i32 flags, i32 plane,
                             VARIPTR *buffer, VARIPTR end) {
  struct nuqfnt_render_data_s *platform;
  struct numtl_s *material;

  NuTexGetWidth(texture_id);
  NuTexGetHeight(texture_id);
  buffer->addr = (buffer->addr + 15) & ~15U;
  font->platform_data = (struct nuqfnt_render_data_s *)buffer->void_ptr;
  buffer->addr += sizeof(struct nuqfnt_render_data_s);
  platform = font->platform_data;
  font->x_scale = &platform->x_scale;
  font->y_scale = &platform->y_scale;
  font->color_abgr = &platform->colour;
  font->material = NuMtlCreateEx(1, plane);
  if (font->material != NULL) {
    font->material->diffuse_r = 1.0f;
    font->material->diffuse_g = 1.0f;
    font->material->diffuse_b = 1.0f;
    font->material->attribs.word =
        (font->material->attribs.word & ~0x1000U) | 0x2000U;
    font->material->attribs.word |= 0xc000U;
    font->material->opacity = 1.0f;
    font->material->attribs.word = (font->material->attribs.word & ~14U) | 1U;
    font->material->attribs.word |= 0x40000U;
    font->material->tex_id = (i16)texture_id;
    material = font->material;
    if (flags & 8) {
      material->attribs.word2 &= ~4U;
    } else {
      material->attribs.word2 |= 4U;
    }
    font->material->attribs.word =
        (font->material->attribs.word & ~0x10000U) | 0x20000U;
    if (flags & 2) {
      font->material->attribs.word &= ~15U;
    } else {
      font->material->attribs.word = (font->material->attribs.word & ~14U) | 1U;
    }
    if (flags & 0x40) {
      font->material->attribs.word &= ~0xc000U;
    } else if (flags & 0x20) {
      font->material->attribs.word =
          (font->material->attribs.word & ~0x8000U) | 0x4000U;
    } else {
      font->material->attribs.word |= 0xc000U;
    }
    if (flags & 4) {
      font->material->attribs.word =
          (font->material->attribs.word & ~0x20U) | 0x10U;
    } else if (flags & 0x10) {
      font->material->attribs.word =
          (font->material->attribs.word & ~0x10U) | 0x20U;
    } else {
      font->material->attribs.word &= ~0x30U;
    }
    NuMtlUpdate(font->material);
    return 1;
  }
  return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e7bc0
int NuQFntMapCompare(const void *a, const void *b) {
  u16 left = ((const VUCHARIDX *)a)->unicode;
  u16 right = ((const VUCHARIDX *)b)->unicode;

  if (left < right) {
    return -1;
  }
  return left != right;
}

int NuStrLenW(const unsigned short *s);
unsigned char NuToUpper(unsigned char c);
extern "C" void qsort(void *base, size_t count, size_t size,
                      int (*compare)(const void *, const void *));

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e7bf0
VUFNT *NuQFntCreateBitmap(char *path, i32 cell_height, i32 baseline,
                          i32 key_colour, u16 *text, i32 flags, i32 plane,
                          VARIPTR *buffer, VARIPTR end) {
  f32 width;
  f32 y;
  f32 x;
  i32 max_count;
  i32 count;
  NUTEXBMP *bitmap;
  VUCHARIDX map[808];
  VUFNTCHAR glyphs[750];
  NuTex *texture;
  VUFNT *font;
  i32 index;
  i32 next;
  i32 c;
  i32 size;
  u16 glyph;
  i32 texture_id;
  u16 *str;

  font = NULL;
  NuStrLenW(text);
  memset(glyphs, 0, sizeof(glyphs));
  memset(map, 0xff, sizeof(map));
  bitmap = (NUTEXBMP *)FUN_006e6830(path);
  if (bitmap != NULL) {
    if (bitmap->type != 5) {
      if (bitmap->type != 3) {
        Unk_006e40d0();
      }
    } else {
      for (c = 0; c < 256; c++) {
        if (c == key_colour) {
          bitmap->palette[c * 4 + 3] = 0;
        } else {
          ((u32 *)bitmap->palette)[c] |= 0x7f000000;
        }
      }
    }

    index = 1;
    NuQFntScanY = 0;
    NuQFntScanX = 0;
    max_count = 0;
    for (str = text; *str != 0; str++) {
      // Skip the slots that characters with their own fixed slot occupy.
      if (index == ' ') {
        index = '!';
      }
      if (index == '!') {
        index = '"';
      }
      if (index == '%') {
        index = '&';
      }
      if (index == '?') {
        index = '@';
      }
      if (index == '.') {
        index = '/';
      }
      if (index == ',') {
        index = '-';
      }
      if (index == '0') {
        index = ':';
      }
      if (index == 'A') {
        index = '[';
      }
      if (index == 'a') {
        index = '{';
      }
      if (index == '[') {
        index = '\\';
      }
      if (index == ']') {
        index = '^';
      }
      if (*str == ' ') {
        continue;
      }
      if ((*str >= 'a' && *str <= 'z') || (*str >= 'A' && *str <= 'Z') ||
          (*str >= '0' && *str <= '9') || *str == '!' || *str == '?' ||
          *str == '.' || *str == ',' || *str == '%' || *str == '[' ||
          *str == ']') {
        if (bitmap->type == 5) {
          NuQFntNextGlyph8(bitmap, cell_height, key_colour, &x, &y, &width);
        } else {
          NuQFntNextGlyph32(bitmap, cell_height, &x, &y, &width);
        }
        glyphs[*str].x = x;
        glyphs[*str].y = y;
        glyphs[*str].width = width;
        next = NuQFntMapAdd(map, *str, *str, *str);
        if (max_count <= next) {
          max_count = next;
        }
      } else {
        if (bitmap->type == 5) {
          NuQFntNextGlyph8(bitmap, cell_height, key_colour, &x, &y, &width);
        } else {
          NuQFntNextGlyph32(bitmap, cell_height, &x, &y, &width);
        }
        glyphs[index].x = x;
        glyphs[index].y = y;
        glyphs[index].width = width;
        index = NuQFntMapAdd(map, index, *str, (u16)index);
        next = index + 1;
        if (max_count <= next) {
          max_count = next;
        }
      }
    }

    glyphs[' '].x = 0.0f;
    glyphs[' '].y = 0.0f;
    glyphs[' '].width = (f32)(cell_height >> 2);
    count = max_count;
    map[' '].unicode = ' ';
    map[' '].index = ' ';

    // Lower case letters without a cell borrow the upper case glyph.
    for (c = 'a'; c <= 'z'; c++) {
      if (map[c].unicode == 0xffff) {
        glyph = NuQFntMapLookup(map, count, NuToUpper((u8)c));
        if (glyph != 0xffff) {
          NuQFntMapAdd(map, c, (u16)c, glyph);
          if (max_count <= c) {
            max_count = c;
          }
        }
      }
    }
    // Accented lower case letters fall back to their upper case forms.
    for (c = 0xe0; c <= 0xff; c++) {
      if (NuQFntMapLookup(map, index, (u16)c) == 0xffff) {
        glyph = NuQFntMapLookup(map, count, NuToUpper((u8)c));
        if (glyph != 0xffff) {
          index = NuQFntMapAdd(map, index, (u16)c, glyph);
        }
      }
    }
    // Curly quotes reuse the apostrophe.
    if (NuQFntMapLookup(map, index, 0x91) == 0xffff) {
      glyph = NuQFntMapLookup(map, count, '\'');
      if (glyph != 0xffff) {
        index = NuQFntMapAdd(map, index, 0x91, glyph);
      }
    }
    if (NuQFntMapLookup(map, index, 0x92) == 0xffff) {
      glyph = NuQFntMapLookup(map, count, '\'');
      if (glyph != 0xffff) {
        index = NuQFntMapAdd(map, index, 0x92, glyph);
      }
    }
    if (index <= 'z') {
      index = '{';
    }
    qsort(map, index, sizeof(VUCHARIDX), NuQFntMapCompare);

    texture = (NuTex *)buffer->void_ptr;
    buffer->addr += 0x80;
    memset(texture, 0, 0x80);
    texture->width = bitmap->width;
    texture->height = bitmap->height;
    PCDeviceCreateTexture(bitmap->width, bitmap->height, bitmap->mips, 0, 0x15,
                          1, (void **)&texture->d3dtex);
    texture_id = NuTexCreateNative((nunativetex_s *)texture);
    if (texture_id == 0) {
      Unk_006e40d0();
    }
    {
      D3DLOCKED_RECT locked;
      IDirect3DTexture9 *resource =
          ((NuTexUnk006e6880Tex * (*)(i32)) NuTextureGetDimensions)(texture_id)
              ->d3dtex;
      if (resource->LockRect(0, &locked, NULL, 0) >= 0) {
        u8 *source = bitmap->data;
        i32 row_size = bitmap->width * 4;
        u8 *destination = (u8 *)locked.pBits;
        for (i32 row = 0; row < bitmap->height; row++) {
          memcpy(destination, source, row_size);
          destination += locked.Pitch;
          source += row_size;
        }
        resource = ((NuTexUnk006e6880Tex * (*)(i32))
                        NuTextureGetDimensions)(texture_id)
                       ->d3dtex;
        resource->UnlockRect(0);
      }
    }
    NuMemFreeFn(bitmap->data, SOURCE_DIR "\\nu2api\\nu3d\\pc\\nuqfnt_PC.cpp",
                0x264);
    NuMemFreeFn(bitmap, SOURCE_DIR "\\nu2api\\nu3d\\pc\\nuqfnt_PC.cpp", 0x265);
    NuTexGetWidth(texture_id);
    NuTexGetHeight(texture_id);

    font = (VUFNT *)((buffer->addr + 15) & ~15U);
    buffer->addr = ((buffer->addr + 15) & ~15U) + sizeof(VUFNT);
    memset(font, 0, sizeof(VUFNT));
    font->glyph_count = count;
    font->height = (f32)cell_height;
    font->unicode_count = index;
    font->legacy_font = NULL;
    font->baseline = (f32)baseline;
    font->ic_gap = 0.0f;
    font->space_width = glyphs[' '].width;

    buffer->addr = (buffer->addr + 15) & ~15U;
    font->glyphs = (VUFNTCHAR *)buffer->void_ptr;
    buffer->addr += font->glyph_count * sizeof(VUFNTCHAR);
    memcpy(font->glyphs, glyphs, font->glyph_count * sizeof(VUFNTCHAR));
    for (size = font->glyph_count * sizeof(VUFNTCHAR); size & 15; size += 4) {
      *(u32 *)buffer->void_ptr = 0;
      buffer->addr += 4;
    }

    buffer->addr = (buffer->addr + 15) & ~15U;
    font->unicode_map = (VUCHARIDX *)buffer->void_ptr;
    buffer->addr += font->unicode_count * sizeof(VUCHARIDX);
    memcpy(font->unicode_map, map, font->unicode_count * sizeof(VUCHARIDX));
    buffer->addr = (buffer->addr + 15) & ~15U;
    font->size = buffer->addr - (u32)font;
    NuQFntAtlasReadPS(font, texture_id, flags, plane, buffer, end);
  }
  return font;
}
