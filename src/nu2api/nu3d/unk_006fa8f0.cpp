// nu2api/nu3d, file unknown (between nugscn_dlist.cpp and numtl_dlist.cpp,
// after NuPostFilter::copy/blur7x7): NuDeferredFilter (RTTI vtable 0x89835c),
// the PC NuDeferredFilterGen.

#include "../nucore/common.h"
#include "../numath/nuvec4_state.h"
#include "nucamera.h"
#include <stdexcept>
#include <xutility>

struct nueffecttex_s;
struct nushaderprogram_s;
extern "C" void PCDeviceSetRenderState(i32 state, i32 value); // render state

struct NuPostFilter {
  static void blurSM1(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst,
                      i32 dst_level, i32 a, i32 b, bool c, f32 scale,
                      nushaderprogram_s *program);
  static void blur7x7(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst,
                      i32 dst_level, i32 a, i32 b, bool c, f32 scale,
                      nushaderprogram_s *program);
};

// GLOBAL: LEGOBATMAN 0x029dcbf8
extern nushaderprogram_s *blurSM1Program;

void Unk007002c0(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst,
                 i32 dst_level, i32 a, i32 b, bool c, f32 scale,
                 nushaderprogram_s *program); // shader model 2 path

// GLOBAL: LEGOBATMAN 0x009d10c4
extern i32 PCDeviceHardwareVertexProcessingPC; // pixel shader model

// GLOBAL: LEGOBATMAN 0x029f3e48
extern nushaderprogram_s *g_unk029f3e48; // blur program

// GLOBAL: LEGOBATMAN 0x0094c0bb
extern u8 g_unk0094c0bb;

// RTTI vtable 0x8982bc.
struct NuMainFilterGen {
  virtual ~NuMainFilterGen();
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();

  bool enabled; // 0x04
  u8 pad05[0x55 - 0x5];
  bool bloom_enabled; // 0x55
};

// RTTI vtable 0x8979e4.
struct NuMainFilter : NuMainFilterGen {
  virtual ~NuMainFilter();
  virtual void render();

  void RenderBloom(); // the shader model 1 render path
};

// Slot order from the NuDeferredFilterGen vtable 0x897e34
// (src/nu2api/nu3d/nudeferredfilter_gen_unk.cpp).
struct NuDeferredFilter {
  virtual ~NuDeferredFilter();
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
  virtual void reset();
  virtual void resetAll();
  virtual bool isEnabled();
  virtual void template_blurLuminanceMap(); // 9

  bool enabled; // 0x04
  i32 program;  // 0x08, mip levels
  u8 pad0c[0x14 - 0xc];
  nueffecttex_s *tex14; // 0x14
  nueffecttex_s *tex18; // 0x18
};

// FUNCTION: LEGOBATMAN 0x006fa830
void NuPostFilter::blur7x7(nueffecttex_s *src, i32 src_level,
                           nueffecttex_s *dst, i32 dst_level, i32 a, i32 b,
                           bool c, f32 scale, nushaderprogram_s *program) {
  if (PCDeviceHardwareVertexProcessingPC >= 2)
    Unk007002c0(src, src_level, dst, dst_level, a, b, c, scale, program);
  else
    blurSM1(src, src_level, dst, dst_level, a, b, c, scale, blurSM1Program);
}

class Unk6fa8b0Gen {
public:
  Unk6fa8b0Gen *ScalarDelete(u32 flags);
};

// FUNCTION: LEGOBATMAN 0x006fa8b0
Unk6fa8b0Gen *Unk6fa8b0Gen::ScalarDelete(u32 flags) {
  ((NuMainFilter *)this)->NuMainFilter::~NuMainFilter();
  if (flags & 1) {
    operator delete(this);
  }
  return this;
}

// FUNCTION: LEGOBATMAN 0x006fa8d0
void NuMainFilter::render() {
  if (g_unk0094c0bb)
    NuMainFilterGen::render();
  else if (bloom_enabled)
    RenderBloom();
}

// FUNCTION: LEGOBATMAN 0x006fa8f0
void NuDeferredFilter::template_blurLuminanceMap() {
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  NuPostFilter::blur7x7(tex14, 0, tex18, 0, 1, program, true, 1.0f,
                        g_unk029f3e48);
}

#include <stdarg.h>
#include <stddef.h>
#include <vector>

i32 NuRndrSwapScreen(i32 mode);

#include "../numath/numtx.h"

struct tagRECT;
typedef tagRECT RECT;
struct HWND__;
typedef HWND__ *HWND;
struct _RGNDATA;
typedef _RGNDATA RGNDATA;

struct _D3DVIEWPORT9 {
  u32 X;
  u32 Y;
  u32 Width;
  u32 Height;
  f32 MinZ;
  f32 MaxZ;
};

struct CD3DCore {
  void FUN_0052b0e0(char flag);
  void FUN_0052d040();
  void FUN_0052ddc0(char skip);
  void FUN_0052df40(u32 color);
};

struct GRAPHICS_RENDER_TEXTURE {
  u8 pad0[0x30];
  u32 f30;
  u32 f34;
};

struct CD3DCoreStretch {
  void FUN_0052d320(GRAPHICS_RENDER_TEXTURE *texture);
};

struct CD3DCoreStretch2 {
  void FUN_0052d240(GRAPHICS_RENDER_TEXTURE *texture);
};

struct CD3DCorePresent {
  void FUN_0052e170(const RECT *a, const RECT *b, HWND c, const RGNDATA *d);
};

struct Unk006f3890Tex {
  u8 pad0[4];
  u16 width;  // 0x04
  u16 height; // 0x06
  u8 pad8[0x80 - 0x8];
  GRAPHICS_RENDER_TEXTURE *target; // 0x80
  u8 pad84[0x90 - 0x84];
};

struct Blk28;
struct FilterParamsSrc;
struct Unk_006ff540Arg;
struct Unk6ff680Params;
struct Unk_VtObj;

// One queued screen of the frame.
struct Unk00737dc0Scene {
  i32 bucket;      // 0x00
  i32 clear_depth; // 0x04
  u32 clear_flags; // 0x08
  u8 colour[4];    // 0x0c
  f32 depth;       // 0x10
  u8 pad14[0x3c - 0x14];
  i32 filter3c[7];                    // 0x3c
  i32 filter58[(0xac - 0x58) / 4];    // 0x58
  i32 filterac[(0x178 - 0xac) / 4];   // 0xac
  i32 filter178;                      // 0x178
  i32 filter17c;                      // 0x17c
  f32 filter180;                      // 0x180
  f32 filter184;                      // 0x184
  i32 filter188;                      // 0x188
  i32 filter18c[(0x218 - 0x18c) / 4]; // 0x18c
  i32 filter218[8];                   // 0x218
  i32 filter238;                      // 0x238
  i32 filter23c[6];                   // 0x23c
  i32 filter254;                      // 0x254
  i32 texture;                        // 0x258
};

// GLOBAL: LEGOBATMAN 0x009a2344
extern f32 g_unk009a2344;
// GLOBAL: LEGOBATMAN 0x029e3dc0
extern Unk00737dc0Scene g_unk029e3dc0[];
// GLOBAL: LEGOBATMAN 0x029df988
extern i32 g_unk029df988;
// GLOBAL: LEGOBATMAN 0x029de408
f32 g_unk029de408[4];
// GLOBAL: LEGOBATMAN 0x00adf688
extern f32 g_unk00adf688;
// GLOBAL: LEGOBATMAN 0x00adf68c
extern i32 g_unkadf68c;
// GLOBAL: LEGOBATMAN 0x009a1970
extern i32 g_dwa_limit;
// GLOBAL: LEGOBATMAN 0x009a1974
extern i32 g_dwa_count;
// GLOBAL: LEGOBATMAN 0x0094c096
extern u8 g_unk0094c096;
// GLOBAL: LEGOBATMAN 0x0094c097
extern u8 g_unk0094c097;
// GLOBAL: LEGOBATMAN 0x0094c099
extern u8 g_unk0094c099;
// GLOBAL: LEGOBATMAN 0x0094c09a
extern u8 g_unk0094c09a;
// GLOBAL: LEGOBATMAN 0x0094c0a4
extern u8 g_shadowsEnabled;
// GLOBAL: LEGOBATMAN 0x0094c0a8
extern i32 g_unk0094c0a8;
// GLOBAL: LEGOBATMAN 0x0094c0ac
extern i32 g_unk0094c0ac;
// GLOBAL: LEGOBATMAN 0x0094c0b1
extern u8 g_unk0094c0b1;
// GLOBAL: LEGOBATMAN 0x0094c0b2
extern u8 g_unk0094c0b2;
// GLOBAL: LEGOBATMAN 0x0094c0b3
extern u8 g_unk0094c0b3;
// GLOBAL: LEGOBATMAN 0x0094c0b4
extern u8 g_unk0094c0b4;
// GLOBAL: LEGOBATMAN 0x0094c0b5
extern u8 g_unk0094c0b5;
// GLOBAL: LEGOBATMAN 0x0094c0b6
extern u8 g_unk0094c0b6;
// GLOBAL: LEGOBATMAN 0x0094c0b7
extern u8 g_unk0094c0b7;
// GLOBAL: LEGOBATMAN 0x0094c0b8
extern u8 g_unk0094c0b8;
// GLOBAL: LEGOBATMAN 0x0094c0b9
extern u8 g_unk0094c0b9;
// GLOBAL: LEGOBATMAN 0x029dcc12
extern u8 g_unk029dcc12;
// GLOBAL: LEGOBATMAN 0x029dcc24
extern i32 g_unk029dcc24;
// GLOBAL: LEGOBATMAN 0x029dcc28
extern GRAPHICS_RENDER_TEXTURE *g_unk029dcc28;
// GLOBAL: LEGOBATMAN 0x029dcc2c
extern i32 g_unk029dcc2c;
// GLOBAL: LEGOBATMAN 0x029d1040
extern i32 g_unk029d1040;
// GLOBAL: LEGOBATMAN 0x029d106c
extern void *g_unk029d106c;
// GLOBAL: LEGOBATMAN 0x029dcbec
extern void *g_nutex_029dcbec;
// GLOBAL: LEGOBATMAN 0x029dcbf0
extern void *g_nutex_029dcbf0;
// GLOBAL: LEGOBATMAN 0x029f3f14
extern i32 nuspecial_vertex_noffsets;
// GLOBAL: LEGOBATMAN 0x029f3f18
extern u32 nuspecial_vertex_offsets;
// GLOBAL: LEGOBATMAN 0x009d0a10
extern u32 g_unk009d0a10;
// GLOBAL: LEGOBATMAN 0x009d0a14
extern u32 g_unk009d0a14;
// GLOBAL: LEGOBATMAN 0x00b0ba90
extern _D3DVIEWPORT9 g_nutex_viewport;
struct CD3DCoreGrab;
// GLOBAL: LEGOBATMAN 0x009d08d0
extern CD3DCoreGrab g_d3dCoreGrab;
// GLOBAL: LEGOBATMAN 0x029dd080
extern Unk006f3890Tex g_Unk029dd080[16];
// GLOBAL: LEGOBATMAN 0x029dcd08
void (*g_unk029dcd08)(void);
// GLOBAL: LEGOBATMAN 0x029dcac4
extern i32 g_unk029dcac4;
// GLOBAL: LEGOBATMAN 0x029ee87c
extern i32 g_unk029ee87c;
struct DLVertexGroupCursor;
// GLOBAL: LEGOBATMAN 0x029f3d18
extern DLVertexGroupCursor *NuDisplayListStreamCursor;
// GLOBAL: LEGOBATMAN 0x00b05ffc
extern char g_unk00b05ffc[];
// GLOBAL: LEGOBATMAN 0x029f3f80
extern i32 g_unk029f3f80;
// GLOBAL: LEGOBATMAN 0x029f3f84
extern i32 g_unk029f3f84;

i32 NuPostEffectIsInitialised(u32 mask);
void NuPostEffectReset(void);
void NuPostFiltersResetAll(void);
void FUN_006ff1a0(i32 flag);
void Unk_006ff500(Blk28 *src);
void FilterParamsSet(FilterParamsSrc *s);
void Unk_006ff540(Unk_006ff540Arg *a);
void FUN_006ff600(i32 a, f32 b, f32 c, i32 d);
void Unk_006ff660(i32 v);
void FUN_006ff680(Unk6ff680Params *p);
void SetUnk029f3e1c_v(i32 v);
void FUN_006ff7c0(i32 final_pass);
void Unk_006ede20(void);
void FUN_00733f50(void);
void NuRndrSwapStreamBuffers(void);
void Unk_ResetRndrState(void);
void NuTimeBarSlotBegin(i32 bar, i32 slot, i32 value);
i32 NuTimeBarSlotEnd(i32 bar, i32 slot);
void Unk_007207b0(void);
void Unk_007207c0(void);
void FUN_007216d0(void);
void NuTimeBarSlotReset(i32 a, i32 b);
void NudxFw_D3DBeginCriticalSection(void);
void NudxFw_D3DEndCriticalSection(void);
void FUN_0052fef0();
void FUN_00530350();
i32 FUN_00531520(Unk_VtObj *o);
extern "C" void PcInputEndFrame(void);
extern "C" void PCDeviceResetSamplerDefaults(void);
extern "C" void PCDeviceClear(u32 count, const RECT *rectangles, u32 flags,
                              u32 colour, f32 depth, u32 stencil);
extern "C" void PCDeviceSetStreamSource(u32 stream, void *buffer, u32 offset,
                                        u32 stride);
extern "C" void PCDeviceSetTexture(u32 stage, void *texture);
extern "C" void PCDeviceSetTransform(i32 state, const void *matrix);
extern "C" void NuVpSubmit(const void *viewport);
NUMTX *NuCameraGetViewportMtx(void);
NUMTX *NuCameraGetScissorMtx(void);
void FUN_00692d50(i32 a, i32 b, i32 c, i32 d);
struct ShaderPair;
void NuShaderManagerBindShader(ShaderPair *s);
void FUN_006ea9b0();
void FUN_006f5590(void);
void NudxInput_Clearflags(void);
void DrawBucketFlush_007330f0(i32 idx, u8 flag);
bool IsUnk720790Positive(i32 index);
struct nunativetex_s;
nunativetex_s *NuTextureGetDimensions(i32 tex_id);

static void Unk_006e40d0(...) {}

void Unk_HookUser_006e40d0_006fa8f0(void *p) { Unk_006e40d0(p); }

// Stand-in for 0x006f9820 (lives in unk_006f3b70.cpp): gives NuRndrSwapScreen
// its register convention.
static void FUN_006f9820(Unk00737dc0Scene *obj, char skip_post) {
  f32 v = g_unk009a2344;
  i32 mode = g_unk0094c0a8;
  if (mode == 2) {
    return;
  }
  if (obj->filter3c[6] == 0) {
    f32 d = v - 1.0;
    *(u32 *)&d &= 0x7fffffff;
    if (0.001f > d) {
      return;
    }
  }
  if (mode == 1 && obj->filter3c[6] > 0) {
    (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052d040();
    g_unk029dcc24 = 3;
    g_nutex_viewport.MinZ = 0.0f;
    g_nutex_viewport.MaxZ = 1.0f;
    g_nutex_viewport.X = 0;
    g_nutex_viewport.Y = 0;
    g_nutex_viewport.Width = g_unk009d0a10;
    g_nutex_viewport.Height = g_unk009d0a14;
    NuVpSubmit(&g_nutex_viewport);
    if (!skip_post) {
      PCDeviceSetTexture(0, 0);
      PCDeviceSetTexture(1, 0);
      (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052b0e0(1);
    }
  } else {
    u32 flags = 0;
    if (g_unk029dcc24 != 4 || g_unk029dcc2c != 0) {
      flags = 4;
    }
    PCDeviceClear(0, 0, flags, 0, 0.0f, 0);
    (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052b0e0(0);
  }
}

static __inline u32 Argb006fa950(u8 a, u8 r, u8 g, u8 b) {
  return (((((a << 8) + r) << 8) + g) << 8) + b;
}

// FUNCTION: LEGOBATMAN 0x006fa950
i32 NuRndrSwapScreen(i32 mode) {
  i32 first = -1;
  i32 last = -1;
  i32 last3c = -1;
  bool capture =
      NuPostEffectIsInitialised(0x100) && g_unk0094c0b6 && g_unk0094c0b5;
  f32 time = g_unk00adf688;
  g_unk029de408[0] += time;
  g_dwa_limit = 0xef00;
  g_dwa_count = 0x800;
  Unk_006ede20();
  FUN_00733f50();
  NuRndrSwapStreamBuffers();
  Unk_ResetRndrState();
  NuTimeBarSlotEnd(-1, 0);
  Unk_007207b0();
  NuTimeBarSlotBegin(-1, 4, (i32) "CPU_QUEUE_DRAW");
  NuPostEffectReset();

  i32 i;
  for (i = 0; i < g_unk029df988; i++) {
    Unk00737dc0Scene *s = &g_unk029e3dc0[i];
    if (!(NuPostEffectIsInitialised(4) && g_unk0094c097 && g_unk0094c096))
      s->filter58[0] = 0;
    if (!(NuPostEffectIsInitialised(8) && g_unk0094c09a && g_unk0094c099))
      s->filterac[0] = 0;
    if (!(NuPostEffectIsInitialised(0x20) &&
          (g_shadowsEnabled || g_unk0094c0ac == 2)))
      s->filter3c[0] = 0;
    if (!(NuPostEffectIsInitialised(0x80) && g_unk0094c0b2 && g_unk0094c0b1))
      s->filter18c[0] = 0;
    if (!(NuPostEffectIsInitialised(0x200) && g_unk0094c0b4 && g_unk0094c0b3))
      s->filter238 = 0;
    if (!(NuPostEffectIsInitialised(0x400) && g_unk0094c0b8 && g_unk0094c0b7))
      s->filter254 = 0;
    if (!(NuPostEffectIsInitialised(0x40) && g_unk0094c0b9))
      s->filter178 = 0;
    if (s->filter58[0] || s->filterac[0] || s->filter3c[0] || s->filter18c[0] ||
        s->filter238 || s->filter254 || s->filter178) {
      if (first == -1)
        first = i;
      last = i;
    }
    if (s->filter3c[0])
      last3c = i;
  }
  if ((capture || g_unk029dcc12) && last == -1)
    last = 0;

  NudxFw_D3DBeginCriticalSection();
  FUN_0052fef0();
  PCDeviceSetTexture(0, 0);
  PCDeviceSetTexture(1, 0);
  PCDeviceSetTexture(2, 0);
  PCDeviceSetTexture(3, 0);
  PCDeviceSetStreamSource(0, 0, 0, 0);
  PCDeviceSetStreamSource(1, 0, 0, 0);
  PCDeviceSetStreamSource(2, 0, 0, 0);
  PCDeviceSetStreamSource(3, 0, 0, 0);
  PCDeviceSetTransform(2, NuCameraGetViewportMtx());
  PCDeviceSetTransform(3, NuCameraGetScissorMtx());
  NuShaderManagerBindShader(0);
  g_nutex_029dcbec = 0;
  g_nutex_029dcbf0 = 0;
  if (g_unk029d1040) {
    NudxFw_D3DBeginCriticalSection();
    FUN_00531520((Unk_VtObj *)g_unk029d106c);
    NudxFw_D3DEndCriticalSection();
    g_unk029d1040 = 0;
  }
  i32 n = nuspecial_vertex_noffsets;
  if (n > 0) {
    if (n >= 8)
      n = 8;
    FUN_00692d50(0x4d, 0, n, nuspecial_vertex_offsets);
  }
  FUN_00692d10(0x3e, g_unk029de408);
  PCDeviceResetSamplerDefaults();

  for (i = 0; i < g_unk029df988; i++) {
    Unk00737dc0Scene *s = &g_unk029e3dc0[i];
    i32 done = 0;
    if (s->filter3c[0]) {
      FUN_006ff1a0(0x20);
      Unk_006ff500((Blk28 *)s->filter3c);
      done = 1;
    }
    if (s->filterac[0]) {
      FUN_006ff1a0(8);
      FilterParamsSet((FilterParamsSrc *)s->filterac);
      done = 1;
    }
    if (s->filter58[0]) {
      FUN_006ff1a0(4);
      Unk_006ff540((Unk_006ff540Arg *)s->filter58);
      done = 1;
    }
    if (s->filter178) {
      FUN_006ff1a0(0x40);
      FUN_006ff600(s->filter17c, s->filter184, s->filter180, s->filter188);
      done = 1;
    }
    if (s->filter18c[0]) {
      FUN_006ff1a0(0x80);
      Unk_006ff660((i32)s->filter18c);
      done = 1;
    }
    if (s->filter238) {
      FUN_006ff1a0(0x200);
      FUN_006ff680((Unk6ff680Params *)s->filter218);
      done = 1;
    }
    if (s->filter254) {
      FUN_006ff1a0(0x400);
      SetUnk029f3e1c_v((i32)s->filter23c);
      done = 1;
    }
    if (capture && i == last) {
      FUN_006ff1a0(0x100);
      done = 1;
    }
    u32 vw, vh;
    if (last != -1 && i == 0) {
      (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052ddc0(0);
      g_unk029dcc24 = 1;
      vw = g_unk009d0a10;
      vh = g_unk009d0a14;
    } else if (last != -1 && i <= last) {
      (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052ddc0(1);
      g_unk029dcc24 = 2;
      vw = g_unk009d0a10;
      vh = g_unk009d0a14;
    } else {
      (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052d040();
      g_unk029dcc24 = 3;
      vw = g_unk009d0a10;
      vh = g_unk009d0a14;
    }

    g_nutex_viewport.MinZ = 0.0f;
    g_nutex_viewport.MaxZ = 1.0f;
    g_nutex_viewport.X = 0;
    g_nutex_viewport.Y = 0;
    g_nutex_viewport.Width = vw;
    g_nutex_viewport.Height = vh;
    NuVpSubmit(&g_nutex_viewport);

    u32 height, width;
    switch (g_unk029dcc24) {
    case 4:
      width = ((Unk006f3890Tex *)g_unk029dcc28)->width;
      height = ((Unk006f3890Tex *)g_unk029dcc28)->height;
      break;
    case 1:
    case 2:
    case 3:
      width = g_unk009d0a10;
      height = g_unk009d0a14;
      break;
    default:
      Unk_006e40d0();
      width = height = 0;
      break;
    }
    f32 v[4];
    f32 w = (f32)width;
    v[0] = w;
    f32 h = (f32)height;
    v[1] = h;
    v[2] = 1.0f / w;
    v[3] = 1.0f / h;
    FUN_00692d10(0x3d, v);

    u32 clear = s->clear_flags;
    if (clear) {
      u32 flags = 0;
      if (clear & 0x100)
        flags = 1;
      if (clear & 0x200)
        flags |= 6;

      if (g_unk029dcc24 == 1) {
        u32 colour = Argb006fa950(s->colour[3], s->colour[0], s->colour[1],
                                  s->colour[2]);
        if (!g_unk0094c0bb)
          colour = (colour & 0xffffff) | 0x7f000000;
        (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052df40(colour);
      } else {
        PCDeviceClear(0, 0, flags,
                      Argb006fa950(s->colour[3], s->colour[0], s->colour[1],
                                   s->colour[2]),
                      s->depth, 0x60);
      }
    }
    if (s->bucket != -1) {
      DrawBucketFlush_007330f0(s->bucket, 0);
      if (g_unk029dcc24 == 1 && g_unk0094c0bb &&
          (last3c != -1 || (g_unk0094c097 && g_unk0094c096)))
        FUN_006f5590();
    }
    if (g_unk0094c0a8 < 2 && i == 0)
      FUN_006f9820(s, last == 0 && done == 0);
    if (s->clear_depth) {
      u32 flags = 0;
      if (g_unk029dcc24 != 4 || g_unk029dcc2c != 0)
        flags = 4;
      PCDeviceClear(0, 0, flags, 0, 0.0f, 0);
      switch (g_unk029dcc24) {
      case 4:
        if (g_unk029dcc28)
          g_unk029dcc28->f34 = g_unkadf68c;
        break;
      case 1:
      case 2:
        (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052b0e0(g_unk029dcc24 == 2);
        break;
      }
      FUN_006ea9b0();
      s->clear_depth = 0;
    }
    if (done) {
      NuShaderManagerBindShader(0);
      FUN_006ff7c0(i == last);
      NuShaderManagerBindShader(0);
      PCDeviceResetSamplerDefaults();
    }
    if (s->bucket != -1 && IsUnk720790Positive(s->bucket))
      DrawBucketFlush_007330f0(s->bucket, 1);
    if (s->texture) {
      Unk006f3890Tex *tex =
          (Unk006f3890Tex *)NuTextureGetDimensions(s->texture);
      i32 index = tex - g_Unk029dd080;
      if (index >= 0 && index < 16) {
        GRAPHICS_RENDER_TEXTURE *target = tex->target;
        if (target) {
          switch (g_unk029dcc24) {
          case 1:
          case 2:
            target->f30 = g_unkadf68c;
            ((CD3DCoreStretch2 *)(CD3DCore *)&g_d3dCoreGrab)
                ->FUN_0052d240(target);
            break;
          case 3:
            target->f30 = g_unkadf68c;
            ((CD3DCoreStretch *)(CD3DCore *)&g_d3dCoreGrab)
                ->FUN_0052d320(target);
            break;
          case 4:
            Unk_006e40d0();
            break;
          default:
            Unk_006e40d0();
            break;
          }
        }
      }
    }
  }

  if (g_unk029dcd08)
    g_unk029dcd08();
  FUN_00530350();
  PcInputEndFrame();
  ((CD3DCorePresent *)(CD3DCore *)&g_d3dCoreGrab)->FUN_0052e170(0, 0, 0, 0);
  NudxFw_D3DEndCriticalSection();
  NudxInput_Clearflags();
  NuTimeBarSlotEnd(-1, 4);
  g_unk029df988 = 0;
  NuPostFiltersResetAll();
  Unk_007207c0();
  FUN_007216d0();
  (*(VARIPTR **)&NuDisplayListStreamCursor) = (VARIPTR *)g_unk00b05ffc;
  g_unk029ee87c = g_unk029dcac4;
  if (!g_unk029f3f84)
    g_unk029f3f80++;
  NuTimeBarSlotReset(-1, 0);
  NuTimeBarSlotBegin(-1, 0, (i32) "CPU");
  return 1;
}

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006fb1c0
extern "C" i32 NuRndrSwapScreenEx(i32 mode, void (*callback)(void)) {
  if (callback != NULL) {
    callback();
  }
  return NuRndrSwapScreen(mode);
}

#include "../numath/numtx.h"

struct numtl_s;
typedef struct numtl_s NUMTL;
void NuMtlUpdate(NUMTL *mtl);
void NuMtxCalcDebrisFaceOn(NUMTX *m);

struct DdMaterial {
  u8 pad0[0x40];
  u32 attribs_low : 16;
  u32 lighting : 2;
  u32 vertex_colour : 1;
  u32 attribs_high : 13;
  u8 pad44[0x99 - 0x44];
  u8 kind;
};

struct Unk7162f0Block {
  u32 d[27]; // starts with the camera matrix
};
void GetUnk7162f0(Unk7162f0Block *out);

struct DebrisPlane {
  f32 x, y, z, w;
};
struct DebrisPacket { // 0x14
  u8 use_system_memory;
  u8 pad1[3];
  u32 buffer_index;
  i32 first_vertex;
  i32 vertex_count;
  void *material;
};
struct DebrisPartHeader {
  u8 pad0[0x14];
  f32 last_render_time;
};
struct DebrisChunk;
struct DebrisMaterial;
struct DebrisVertex;
struct ParticleChunk {
  i8 command;
  ParticleChunk *next;
};
struct Unk_VtObj2;
struct PartPacket_s;

void NudxFw_D3DBeginCriticalSection(void);
void NudxFw_D3DEndCriticalSection(void);
void FUN_005314f0(i32 a, i32 b, i32 c, i32 d, Unk_VtObj2 *o);
void AddParticleGroupToDisplayList(PartPacket_s *group);
void BuildDebrisVerts(DebrisPartHeader *header, DebrisChunk *chunk,
                      DebrisMaterial *material, f32 time, NUMTX *matrix,
                      i32 particle_type, f32 unused_a, f32 unused_b,
                      f32 unused_c, f32 near_clip);

// GLOBAL: LEGOBATMAN 0x00b097c8
extern NUMTX NuRndr_DebrisMtx;
// GLOBAL: LEGOBATMAN 0x00b111d8
extern DebrisPlane NuRndr_DebrisPlane;
// GLOBAL: LEGOBATMAN 0x029dcd0c
NUMTX *g_unk029dcd0c; // NuRndr_DebrisRotMtxPtr
// These four are also defined static in unk_006f3b70.cpp, whose
// BuildDebrisVerts shares them: one unit in the original. Static is needed for
// the match, and with both functions in one file the last three arguments load
// in another order.
// GLOBAL: LEGOBATMAN 0x029dcd10
static u32 NuDebrisCurrentBufferIndex;
// GLOBAL: LEGOBATMAN 0x029dcd14
static i32 NuDebrisUseSystemMemory = 0;
// GLOBAL: LEGOBATMAN 0x029dcd18
static u32 NuDebrisCurrentVertexCount = 0;
// GLOBAL: LEGOBATMAN 0x029dcd1c
extern i32 NuDebrisVertexBufferSize;
// GLOBAL: LEGOBATMAN 0x029dcd24
extern DebrisVertex *NuDebrisVertexData;
// GLOBAL: LEGOBATMAN 0x029dcd28
static DebrisPacket *NuDebrisCurrentPacket = 0;
// GLOBAL: LEGOBATMAN 0x029dcd2c
DebrisPartHeader *NuDebrisLastHeader;
// GLOBAL: LEGOBATMAN 0x02996158
extern Unk_VtObj2 *NuDebrisVertexBuffers[];

// from saga-pc nu2api/nu3d_pc_includes.cpp (NuRndrParticleGroup)
// FUNCTION: LEGOBATMAN 0x006fb1e0
void FUN_006fb1e0(void *chunks, void *header_p, DdMaterial *material, f32 time,
                  NUMTX *matrix, i32 particle_type, f32 a, f32 b, f32 c,
                  f32 near_clip) {
  DebrisPartHeader *header = (DebrisPartHeader *)header_p;
  ParticleChunk *chunk;
  ParticleChunk *data;
  i32 count;
  i32 done;
  i32 command;
  ParticleChunk *next;
  if (header == NULL) {
    NuDebrisLastHeader = NULL;
    return;
  }
  if (material == NULL ||
      (material->kind == 0x97 && PCDeviceHardwareVertexProcessingPC < 2)) {
    return;
  }
  if (header != NuDebrisLastHeader) {
    NUCAMERA camera;
    VARIPTR *buffer;
    if (material->lighting != 2 || material->vertex_colour == 0) {
      material->lighting = 2;
      material->vertex_colour = 1;
      NuMtlUpdate((NUMTL *)material);
    }
    if (g_unk029dcd0c == NULL) {
      NuMtxCalcDebrisFaceOn(&NuRndr_DebrisMtx);
    } else {
      NuRndr_DebrisMtx = *g_unk029dcd0c;
    }
    GetUnk7162f0((Unk7162f0Block *)&camera);
    NuRndr_DebrisPlane.x = camera.mtx.m20;
    NuRndr_DebrisPlane.y = camera.mtx.m21;
    NuRndr_DebrisPlane.z = camera.mtx.m22;
    NuRndr_DebrisPlane.w =
        -(camera.mtx.m30 * camera.mtx.m20 + camera.mtx.m31 * camera.mtx.m21 +
          camera.mtx.m32 * camera.mtx.m22);
    header->last_render_time = time;
    (*(VARIPTR **)&NuDisplayListStreamCursor)->addr =
        ((*(VARIPTR **)&NuDisplayListStreamCursor)->addr + 15) & ~15;
    buffer = (*(VARIPTR **)&NuDisplayListStreamCursor);
    NuDebrisCurrentPacket = (DebrisPacket *)buffer->void_ptr;
    buffer->addr += sizeof(DebrisPacket);
    NuDebrisCurrentPacket->use_system_memory = NuDebrisUseSystemMemory;
    NuDebrisCurrentPacket->buffer_index = NuDebrisCurrentBufferIndex;
    NuDebrisCurrentPacket->first_vertex = (i32)NuDebrisCurrentVertexCount;
    NuDebrisCurrentPacket->material = material;
    NuDebrisCurrentPacket->vertex_count = 0;
    if (NuDebrisVertexData == NULL) {
      NudxFw_D3DBeginCriticalSection();
      FUN_005314f0(0, NuDebrisVertexBufferSize, (i32)&NuDebrisVertexData,
                   0x2000, NuDebrisVertexBuffers[NuDebrisUseSystemMemory]);
      NudxFw_D3DEndCriticalSection();
    }
    AddParticleGroupToDisplayList((PartPacket_s *)NuDebrisCurrentPacket);
    NuDebrisLastHeader = header;
  }
  done = 0;
  count = 0;
  chunk = (ParticleChunk *)chunks;
  data = (ParticleChunk *)chunks;
  while (done == 0) {
    command = (i8)chunk->command;
    next = chunk->next;
    switch (command) {
    case 0x4e:
      if (next != NULL) {
        BuildDebrisVerts(header, (DebrisChunk *)data,
                         (DebrisMaterial *)material, time, matrix,
                         particle_type, a, b, c, near_clip);
        data = next;
        chunk = next;
      }
      break;
    case 0x52:
      BuildDebrisVerts(header, (DebrisChunk *)data, (DebrisMaterial *)material,
                       time, matrix, particle_type, a, b, c, near_clip);
      done = 1;
      break;
    }
    count++;
    if (count > 0x100) {
      break;
    }
  }
}

extern "C" void __cdecl _invalid_parameter_noinfo(void);

// MSVC8 _SECURE_SCL checked vector iterator: the base ctor zeroes the
// container, the derived one validates the pointer and adopts it.
struct IterBase006fb4a0 {
  const void *cont;
  IterBase006fb4a0() : cont(0) {}
};

struct Iter006fb4a0 : IterBase006fb4a0 {
  u32 ptr;
  Iter006fb4a0(u32 p, u32 first, u32 last, const void *c) {
    if (!(first <= p && p <= last)) {
      _invalid_parameter_noinfo();
    }
    cont = c;
    ptr = p;
  }
};

struct Vec006fb4a0 {
  u32 pad0;
  u32 first;
  u32 last;
  Iter006fb4a0 Begin();
  Iter006fb4a0 End();
};

struct Vec006fb500 {
  u32 pad0;
  u32 first;
  u32 last;
  Iter006fb4a0 Begin();
  Iter006fb4a0 End();
};

// FUNCTION: LEGOBATMAN 0x006fb4a0
Iter006fb4a0 Vec006fb4a0::Begin() {
  return Iter006fb4a0(first, first, last, this);
}

// FUNCTION: LEGOBATMAN 0x006fb4d0
Iter006fb4a0 Vec006fb4a0::End() {
  return Iter006fb4a0(last, first, last, this);
}

// FUNCTION: LEGOBATMAN 0x006fb500
Iter006fb4a0 Vec006fb500::Begin() {
  return Iter006fb4a0(first, first, last, this);
}

// FUNCTION: LEGOBATMAN 0x006fb530
Iter006fb4a0 Vec006fb500::End() {
  return Iter006fb4a0(last, first, last, this);
}

// The empty iterator-category tag of the STL's _Ptr_cat: passed uninitialised.
struct Unk006fbCat {};
static inline Unk006fbCat Unk006fbPtrCat() {
  Unk006fbCat cat;
  return cat;
}
struct Unk006fb6a0Tag {
  char c;
};
void FillPairs(u32 *dest, u32 count, u32 *src);
void FillPairs2(u32 *dest, u32 count, u32 *src);

// FUNCTION: LEGOBATMAN 0x006fb560
void FUN_006fb560(u32 *dest, u32 count, u32 *src, void *al) {
  Unk006fb6a0Tag t;
  t.c = 0;
  ((void (*)(u32 *, u32, u32 *, void *, Unk006fbCat, Unk006fb6a0Tag))FillPairs)(
      dest, count, src, al, Unk006fbPtrCat(), t);
}

// FUNCTION: LEGOBATMAN 0x006fb590
void FUN_006fb590(u32 *dest, u32 count, u32 *src, void *al) {
  Unk006fb6a0Tag t;
  t.c = 0;
  ((void (*)(u32 *, u32, u32 *, void *, Unk006fbCat,
             Unk006fb6a0Tag))FillPairs2)(dest, count, src, al, Unk006fbPtrCat(),
                                         t);
}

struct VecTidy006fb7d0 {
  u32 pad0;
  void *first;
  void *last;
  void *end;
  void Tidy();
  void Tidy2();
  void Tidy3();
};

void operator delete(void *p);

struct Elem8_006fb5d0 {
  u32 a;
  u32 b;
};

// FUNCTION: LEGOBATMAN 0x006fb5c0
void Unk_006fb5c0(void) {}

// FUNCTION: LEGOBATMAN 0x006fb5d0
Elem8_006fb5d0 *CopyBackward8(Elem8_006fb5d0 *first, Elem8_006fb5d0 *last,
                              Elem8_006fb5d0 *dest_end) {
  return stdext::unchecked_copy_backward(first, last, dest_end);
}

// FUNCTION: LEGOBATMAN 0x006fb610
void Unk_006fb610(void) {}

// FUNCTION: LEGOBATMAN 0x006fb620
Elem8_006fb5d0 *MoveBackward8(Elem8_006fb5d0 *first, Elem8_006fb5d0 *last,
                              Elem8_006fb5d0 *dest_end) {
  return stdext::_Unchecked_move_backward(first, last, dest_end);
}

struct Unk006fb800Tag {
  char c;
};
u32 *CopyPairs(u32 *first, u32 *last, u32 *dest);
u32 *CopyPairs2(u32 *first, u32 *last, u32 *dest);

// VC8 <memory>: _Unchecked_uninitialized_move passes _Move_cat(dest) and a tag
// to _Uninit_move, which drops both for unchecked_uninitialized_copy.
static inline Unk006fbCat Unk006fbMoveCat(u32 *const &) {
  Unk006fbCat cat;
  return cat;
}
static inline u32 *Unk006fbCopyCat(u32 *first, u32 *last, u32 *dest, void *al,
                                   Unk006fbCat cat) {
  Unk006fb800Tag t;
  t.c = 0;
  return ((u32 * (*)(u32 *, u32 *, u32 *, void *, Unk006fbCat, Unk006fb800Tag))
              CopyPairs)(first, last, dest, al, cat, t);
}
static inline u32 *Unk006fbCopyCat2(u32 *first, u32 *last, u32 *dest, void *al,
                                    Unk006fbCat cat) {
  Unk006fb800Tag t;
  t.c = 0;
  return ((u32 * (*)(u32 *, u32 *, u32 *, void *, Unk006fbCat, Unk006fb800Tag))
              CopyPairs2)(first, last, dest, al, cat, t);
}

// FUNCTION: LEGOBATMAN 0x006fb660
u32 *FUN_006fb660(u32 *first, u32 *last, u32 *dest, void *al, Unk006fbCat,
                  Unk006fb800Tag) {
  return Unk006fbCopyCat(first, last, dest, al, Unk006fbMoveCat(dest));
}

// FUNCTION: LEGOBATMAN 0x006fb680
u32 *FUN_006fb680(u32 *first, u32 *last, u32 *dest, void *al, Unk006fbCat,
                  Unk006fb800Tag) {
  return Unk006fbCopyCat2(first, last, dest, al, Unk006fbMoveCat(dest));
}

struct Unk006fb6a0Obj {
  __declspec(noinline) u32 *Run(u32 *a, u32 b, u32 *c);
};

// FUNCTION: LEGOBATMAN 0x006fb6a0
u32 *Unk006fb6a0Obj::Run(u32 *a, u32 b, u32 *c) {
  Unk006fb6a0Tag t;
  t.c = 0;
  ((void (*)(u32 *, u32, u32 *, void *, Unk006fbCat, Unk006fb6a0Tag))FillPairs)(
      a, b, c, this, Unk006fbPtrCat(), t);
  return a + b * 2;
}

struct Unk006fb6e0Obj {
  __declspec(noinline) u32 *Run(u32 *a, u32 b, u32 *c);
};

// FUNCTION: LEGOBATMAN 0x006fb6e0
u32 *Unk006fb6e0Obj::Run(u32 *a, u32 b, u32 *c) {
  Unk006fb6a0Tag t;
  t.c = 0;
  ((void (*)(u32 *, u32, u32 *, void *, Unk006fbCat,
             Unk006fb6a0Tag))FillPairs2)(a, b, c, this, Unk006fbPtrCat(), t);
  return a + b * 2;
}

struct VecDtor006fb7a0 {
  u32 pad0;
  void *first;
  void *last;
  void *end;
  ~VecDtor006fb7a0();
};

// FUNCTION: LEGOBATMAN 0x006fb720
void __stdcall Unk_006fb720(i32 a, i32 b) {}

// FUNCTION: LEGOBATMAN 0x006fb730
void __stdcall Unk_006fb730(i32 a, i32 b) {}

static inline u32 *Unk006fbUninitCopy(u32 *first, u32 *last, u32 *dest,
                                      void *al) {
  Unk006fb800Tag t;
  t.c = 0;
  return ((u32 * (*)(u32 *, u32 *, u32 *, void *, Unk006fbCat, Unk006fb800Tag))
              CopyPairs)(first, last, dest, al, Unk006fbPtrCat(), t);
}
static inline u32 *Unk006fbUninitMove(u32 *first, u32 *last, u32 *dest,
                                      void *al, Unk006fbCat) {
  return Unk006fbUninitCopy(first, last, dest, al);
}
static inline u32 *Unk006fbUninitCopy2(u32 *first, u32 *last, u32 *dest,
                                       void *al) {
  Unk006fb800Tag t;
  t.c = 0;
  return ((u32 * (*)(u32 *, u32 *, u32 *, void *, Unk006fbCat, Unk006fb800Tag))
              CopyPairs2)(first, last, dest, al, Unk006fbPtrCat(), t);
}
static inline u32 *Unk006fbUninitMove2(u32 *first, u32 *last, u32 *dest,
                                       void *al, Unk006fbCat) {
  return Unk006fbUninitCopy2(first, last, dest, al);
}

// FUNCTION: LEGOBATMAN 0x006fb740
u32 *FUN_006fb740(u32 *first, u32 *last, u32 *dest, void *al) {
  return Unk006fbUninitMove(first, last, dest, al, Unk006fbMoveCat(dest));
}

// FUNCTION: LEGOBATMAN 0x006fb770
u32 *FUN_006fb770(u32 *first, u32 *last, u32 *dest, void *al) {
  return Unk006fbUninitMove2(first, last, dest, al, Unk006fbMoveCat(dest));
}

// FUNCTION: LEGOBATMAN 0x006fb7a0
VecDtor006fb7a0::~VecDtor006fb7a0() {
  if (first) {
    operator delete(first);
  }
  first = 0;
  last = 0;
  end = 0;
}

// FUNCTION: LEGOBATMAN 0x006fb7d0
void VecTidy006fb7d0::Tidy() {
  if (first) {
    operator delete(first);
  }
  first = 0;
  last = 0;
  end = 0;
}

struct Unk006fb800Obj {
  __declspec(noinline) u32 *Run(u32 *a, u32 *b, u32 *c);
};

// FUNCTION: LEGOBATMAN 0x006fb800
u32 *Unk006fb800Obj::Run(u32 *a, u32 *b, u32 *c) {
  Unk006fb800Tag t;
  t.c = 0;
  return ((u32 * (*)(u32 *, u32 *, u32 *, void *, Unk006fbCat, Unk006fb800Tag))
              CopyPairs)(a, b, c, this, Unk006fbPtrCat(), t);
}

struct Unk006fb830Obj {
  __declspec(noinline) u32 *Run(u32 *a, u32 *b, u32 *c);
};

// FUNCTION: LEGOBATMAN 0x006fb830
u32 *Unk006fb830Obj::Run(u32 *a, u32 *b, u32 *c) {
  Unk006fb800Tag t;
  t.c = 0;
  return ((u32 * (*)(u32 *, u32 *, u32 *, void *, Unk006fbCat, Unk006fb800Tag))
              CopyPairs2)(a, b, c, this, Unk006fbPtrCat(), t);
}

// FUNCTION: LEGOBATMAN 0x006fb860
void VecTidy006fb7d0::Tidy2() {
  if (first) {
    operator delete(first);
  }
  first = 0;
  last = 0;
  end = 0;
}

// FUNCTION: LEGOBATMAN 0x006fb890
void VecTidy006fb7d0::Tidy3() {
  if (first) {
    operator delete(first);
  }
  first = 0;
  last = 0;
  end = 0;
}

// FUNCTION: LEGOBATMAN 0x006fb8c0
void FUN_006fb8c0(void) { throw std::length_error("vector<T> too long"); }

// FUNCTION: LEGOBATMAN 0x006fb940
void FUN_006fb940(void) { throw std::length_error("vector<T> too long"); }

struct POST_VERTEX_SHADER_CACHE_ENTRY {
  u32 f0;
  u32 f4;
};
struct Unk006f33b0Entry {
  u32 f0;
  u32 f4;
};

// std::vector<T>::_Buy for two 8-byte element types.
struct Vec006fb9c0 {
  u32 pad0;
  POST_VERTEX_SHADER_CACHE_ENTRY *first;
  POST_VERTEX_SHADER_CACHE_ENTRY *last;
  POST_VERTEX_SHADER_CACHE_ENTRY *end;
  bool Buy(u32 n);
};

struct Vec006fba10 {
  u32 pad0;
  Unk006f33b0Entry *first;
  Unk006f33b0Entry *last;
  Unk006f33b0Entry *end;
  bool Buy(u32 n);
};

// FUNCTION: LEGOBATMAN 0x006fb9c0
bool Vec006fb9c0::Buy(u32 n) {
  first = 0;
  last = 0;
  end = 0;
  if (n == 0)
    return false;
  if (n > 0x1fffffff)
    FUN_006fb8c0();
  first = std::_Allocate(n, (POST_VERTEX_SHADER_CACHE_ENTRY *)0);
  last = first;
  end = first + n;
  return true;
}

// FUNCTION: LEGOBATMAN 0x006fba10
bool Vec006fba10::Buy(u32 n) {
  first = 0;
  last = 0;
  end = 0;
  if (n == 0)
    return false;
  if (n > 0x1fffffff)
    FUN_006fb940();
  first = std::_Allocate(n, (Unk006f33b0Entry *)0);
  last = first;
  end = first + n;
  return true;
}

extern "C" void _invalid_parameter_noinfo(void);

struct Pair006fc060 {
  u32 a;
  u32 b;
};

struct Vec006fc060;
// std::vector<Pair006fc060>::iterator with _SECURE_SCL's checks.
struct Iter006fc060 {
  Vec006fc060 *cont;
  Pair006fc060 *ptr;
  Iter006fc060() {}
  Iter006fc060(Pair006fc060 *p, Vec006fc060 *c);
  int operator-(const Iter006fc060 &r) const {
    if (cont == 0 || cont != r.cont) {
      _invalid_parameter_noinfo();
    }
    return ptr - r.ptr;
  }
  Iter006fc060 &operator+=(int off);
  Iter006fc060 operator+(int off) const;
};

struct Vec006fc060 {
  int pad0;
  Pair006fc060 *first;
  Pair006fc060 *last;
  Pair006fc060 *end;
  u32 Size() { return first == 0 ? 0 : (u32)(last - first); }
  u32 Cap() { return first == 0 ? 0 : (u32)(end - first); }
  Iter006fc060 Begin() { return Iter006fc060(first, this); }
  Pair006fc060 *Umove006fba60(Pair006fc060 *f, Pair006fc060 *l,
                              Pair006fc060 *dest);
  Pair006fc060 *Umove006fbcc0(Pair006fc060 *f, Pair006fc060 *l,
                              Pair006fc060 *dest);
  void FUN_006fbcc0(Iter006fc060 where, u32 n, u32 *val);
  Iter006fc060 FUN_006fbfd0(Iter006fc060 where, u32 *val);
  void FUN_006fba60(Iter006fc060 where, u32 n, u32 *val);
  Iter006fc060 FUN_006fbf40(Iter006fc060 where, u32 *val);
  void FUN_006fc060(u32 *val);
  void FUN_006fc0f0(u32 *val);
};

inline Iter006fc060::Iter006fc060(Pair006fc060 *p, Vec006fc060 *c) : ptr(p) {
  if (!(c == 0 || (c->first <= p && p <= c->last))) {
    _invalid_parameter_noinfo();
  }
  cont = c;
}

inline Iter006fc060 Iter006fc060::operator+(int off) const {
  Iter006fc060 r = *this;
  return r += off;
}

inline Iter006fc060 &Iter006fc060::operator+=(int off) {
  if (cont == 0) {
    _invalid_parameter_noinfo();
  }
  if (ptr + off > cont->last || ptr + off < cont->first) {
    _invalid_parameter_noinfo();
  }
  ptr += off;
  return *this;
}

namespace std {
template <class T> T *_Allocate(unsigned int n, T *);
}
struct Pair8 {
  u32 a;
  u32 b;
};
void FUN_006fa470(Pair8 *first, Pair8 *last, const Pair8 *value);

// The two are std::vector<8-byte T>::_Insert_n of VC8's <vector>, with _Umove
// written again here: it is inlined on the growing path only.
__forceinline Pair006fc060 *Vec006fc060::Umove006fba60(Pair006fc060 *f,
                                                       Pair006fc060 *l,
                                                       Pair006fc060 *dest) {
  Unk006fb800Tag t;
  t.c = 0;
  return (Pair006fc060 *)((u32 * (*)(u32 *, u32 *, u32 *, void *, Unk006fbCat,
                                     Unk006fb800Tag)) CopyPairs)(
      (u32 *)f, (u32 *)l, (u32 *)dest, this, Unk006fbPtrCat(), t);
}

__forceinline Pair006fc060 *Vec006fc060::Umove006fbcc0(Pair006fc060 *f,
                                                       Pair006fc060 *l,
                                                       Pair006fc060 *dest) {
  Unk006fb800Tag t;
  t.c = 0;
  return (Pair006fc060 *)((u32 * (*)(u32 *, u32 *, u32 *, void *, Unk006fbCat,
                                     Unk006fb800Tag)) CopyPairs2)(
      (u32 *)f, (u32 *)l, (u32 *)dest, this, Unk006fbPtrCat(), t);
}

// FUNCTION: LEGOBATMAN 0x006fba60
void Vec006fc060::FUN_006fba60(Iter006fc060 where, u32 n, u32 *val) {
  Pair006fc060 tmp = *(Pair006fc060 *)val;
  u32 cap = Cap();
  if (n == 0) {
  } else if (0x1fffffffu - Size() < n) {
    FUN_006fb8c0();
  } else if (cap < Size() + n) {
    cap = 0x1fffffff - cap / 2 < cap ? 0 : cap + cap / 2;
    if (cap < Size() + n) {
      cap = Size() + n;
    }
    Pair006fc060 *nv = (Pair006fc060 *)std::_Allocate(
        cap, (POST_VERTEX_SHADER_CACHE_ENTRY *)0);
    Pair006fc060 *p = nv;
    try {
      p = Umove006fba60(first, where.ptr, nv);
      p = (Pair006fc060 *)((Unk006fb6a0Obj *)this)
              ->Run((u32 *)p, n, (u32 *)&tmp);
      Umove006fba60(where.ptr, last, p);
    } catch (...) {
      operator delete(nv);
      throw;
    }
    n += Size();
    if (first) {
      operator delete(first);
    }
    end = nv + cap;
    last = nv + n;
    first = nv;
  } else if ((u32)(last - where.ptr) < n) {
    ((Unk006fb800Obj *)this)
        ->Run((u32 *)where.ptr, (u32 *)last, (u32 *)(where.ptr + n));
    try {
      ((Unk006fb6a0Obj *)this)
          ->Run((u32 *)last, n - (u32)(last - where.ptr), (u32 *)&tmp);
      last += n;
      FUN_006fa470((Pair8 *)where.ptr, (Pair8 *)(last - n), (Pair8 *)&tmp);
    } catch (...) {
      throw;
    }
  } else {
    Pair006fc060 *oldend = last;
    last = (Pair006fc060 *)((Unk006fb800Obj *)this)
               ->Run((u32 *)(oldend - n), (u32 *)oldend, (u32 *)last);
    CopyBackward8((Elem8_006fb5d0 *)where.ptr, (Elem8_006fb5d0 *)(oldend - n),
                  (Elem8_006fb5d0 *)oldend);
    FUN_006fa470((Pair8 *)where.ptr, (Pair8 *)(where.ptr + n), (Pair8 *)&tmp);
  }
}

void FUN_006fa4a0(struct Pair8B *first, struct Pair8B *last,
                  const struct Pair8B *value);
Elem8_006fb5d0 *MoveBackward8(Elem8_006fb5d0 *first, Elem8_006fb5d0 *last,
                              Elem8_006fb5d0 *dest_end);

// FUNCTION: LEGOBATMAN 0x006fbcc0
void Vec006fc060::FUN_006fbcc0(Iter006fc060 where, u32 n, u32 *val) {
  Pair006fc060 tmp = *(Pair006fc060 *)val;
  u32 cap = Cap();
  if (n == 0) {
  } else if (0x1fffffffu - Size() < n) {
    FUN_006fb940();
  } else if (cap < Size() + n) {
    cap = 0x1fffffff - cap / 2 < cap ? 0 : cap + cap / 2;
    if (cap < Size() + n) {
      cap = Size() + n;
    }
    Pair006fc060 *nv =
        (Pair006fc060 *)std::_Allocate(cap, (Unk006f33b0Entry *)0);
    Pair006fc060 *p = nv;
    try {
      p = Umove006fbcc0(first, where.ptr, nv);
      p = (Pair006fc060 *)((Unk006fb6e0Obj *)this)
              ->Run((u32 *)p, n, (u32 *)&tmp);
      Umove006fbcc0(where.ptr, last, p);
    } catch (...) {
      operator delete(nv);
      throw;
    }
    n += Size();
    if (first) {
      operator delete(first);
    }
    end = nv + cap;
    last = nv + n;
    first = nv;
  } else if ((u32)(last - where.ptr) < n) {
    ((Unk006fb830Obj *)this)
        ->Run((u32 *)where.ptr, (u32 *)last, (u32 *)(where.ptr + n));
    try {
      ((Unk006fb6e0Obj *)this)
          ->Run((u32 *)last, n - (u32)(last - where.ptr), (u32 *)&tmp);
      last += n;
      FUN_006fa4a0((struct Pair8B *)where.ptr, (struct Pair8B *)(last - n),
                   (const struct Pair8B *)&tmp);
    } catch (...) {
      throw;
    }
  } else {
    Pair006fc060 *oldend = last;
    last = (Pair006fc060 *)((Unk006fb830Obj *)this)
               ->Run((u32 *)(oldend - n), (u32 *)oldend, (u32 *)last);
    MoveBackward8((Elem8_006fb5d0 *)where.ptr, (Elem8_006fb5d0 *)(oldend - n),
                  (Elem8_006fb5d0 *)oldend);
    FUN_006fa4a0((struct Pair8B *)where.ptr, (struct Pair8B *)(where.ptr + n),
                 (const struct Pair8B *)&tmp);
  }
}

struct Unk_006fbf20_s {
  u8 unk_00[0x4];
  i32 field_04; // 0x4
  i32 field_08; // 0x8
  i32 field_0c; // 0xc
  Unk_006fbf20_s();
};

// FUNCTION: LEGOBATMAN 0x006fbf20
Unk_006fbf20_s::Unk_006fbf20_s() {
  field_04 = 0;
  field_08 = 0;
  field_0c = 0;
}

struct Unk_006fbf30_s {
  u8 unk_00[0x4];
  i32 field_04; // 0x4
  i32 field_08; // 0x8
  i32 field_0c; // 0xc
  Unk_006fbf30_s();
};

// FUNCTION: LEGOBATMAN 0x006fbf30
Unk_006fbf30_s::Unk_006fbf30_s() {
  field_04 = 0;
  field_08 = 0;
  field_0c = 0;
}

// FUNCTION: LEGOBATMAN 0x006fbf40
Iter006fc060 Vec006fc060::FUN_006fbf40(Iter006fc060 where, u32 *val) {
  u32 off = Size() == 0 ? 0 : where - Begin();
  FUN_006fba60(where, 1, val);
  return Begin() + off;
}

// FUNCTION: LEGOBATMAN 0x006fbfd0
Iter006fc060 Vec006fc060::FUN_006fbfd0(Iter006fc060 where, u32 *val) {
  u32 off = Size() == 0 ? 0 : where - Begin();
  FUN_006fbcc0(where, 1, val);
  return Begin() + off;
}

// FUNCTION: LEGOBATMAN 0x006fc060
void Vec006fc060::FUN_006fc060(u32 *val) {
  if (Size() < Cap()) {
    Pair006fc060 *w = last;
    Unk006fb6a0Tag t;
    t.c = 0;
    ((void (*)(u32 *, u32, u32 *, void *, Unk006fbCat,
               Unk006fb6a0Tag))FillPairs)((u32 *)w, 1, val, this,
                                          Unk006fbPtrCat(), t);
    last = w + 1;
    return;
  }
  Pair006fc060 *w = last;
  if (first > w) {
    _invalid_parameter_noinfo();
  }
  Iter006fc060 wi;
  wi.cont = this;
  wi.ptr = w;
  FUN_006fbf40(wi, val);
}

// FUNCTION: LEGOBATMAN 0x006fc0f0
void Vec006fc060::FUN_006fc0f0(u32 *val) {
  if (Size() < Cap()) {
    Pair006fc060 *w = last;
    Unk006fb6a0Tag t;
    t.c = 0;
    ((void (*)(u32 *, u32, u32 *, void *, Unk006fbCat,
               Unk006fb6a0Tag))FillPairs2)((u32 *)w, 1, val, this,
                                           Unk006fbPtrCat(), t);
    last = w + 1;
    return;
  }
  Pair006fc060 *w = last;
  if (first > w) {
    _invalid_parameter_noinfo();
  }
  Iter006fc060 wi;
  wi.cont = this;
  wi.ptr = w;
  FUN_006fbfd0(wi, val);
}

struct POST_SHADER_PROGRAM {
  u32 vertex_shader;
  u32 pixel_shader;
  u32 pad8[2];
};
struct POST_SHADER_PROGRAM_POOL {
  POST_SHADER_PROGRAM *Allocate(void);
};

// GLOBAL: LEGOBATMAN 0x029dd988
extern POST_SHADER_PROGRAM_POOL PostShaderProgramPool;
// A shader cache entry: {compiled shader, its token stream}.
struct ShaderEntry006fc180 {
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
std::vector<ShaderEntry006fc180> PostVertexShaderCache;
// GLOBAL: LEGOBATMAN 0x029dddc0
std::vector<ShaderEntry006fc180> PostPixelShaderCache;

extern "C" void PCDeviceCreateVertexShader(const u32 *function, void **shader);
extern "C" void PCDeviceCreatePixelShader(const u32 *function, void **shader);

// FUNCTION: LEGOBATMAN 0x006fc180
i32 Unk006fc180(i32 count, va_list shaders) {
  ShaderEntry006fc180 vertex = {0, va_arg(shaders, const u32 *)};
  ShaderEntry006fc180 pixel = {0, va_arg(shaders, const u32 *)};
  for (std::vector<ShaderEntry006fc180>::iterator i =
           PostVertexShaderCache.begin();
       i != PostVertexShaderCache.end(); ++i) {
    if (i->tokens == vertex.tokens) {
      vertex = *i;
      break;
    }
  }
  if (vertex.shader == 0) {
    PCDeviceCreateVertexShader(vertex.tokens, &vertex.shader);
    ((Vec006fc060 *)&PostVertexShaderCache)->FUN_006fc060((u32 *)&vertex);
  }
  for (std::vector<ShaderEntry006fc180>::iterator j =
           PostPixelShaderCache.begin();
       j != PostPixelShaderCache.end(); ++j) {
    if (j->tokens == pixel.tokens) {
      pixel = *j;
      break;
    }
  }
  if (pixel.shader == 0) {
    PCDeviceCreatePixelShader(pixel.tokens, &pixel.shader);
    ((Vec006fc060 *)&PostPixelShaderCache)->FUN_006fc0f0((u32 *)&pixel);
  }
  void *vertex_shader = vertex.Get();
  if (vertex_shader == 0 || pixel.Get() == 0) {
    return 0;
  }
  POST_SHADER_PROGRAM *program = PostShaderProgramPool.Allocate();
  program->vertex_shader = (u32)vertex_shader;
  program->pixel_shader = (u32)pixel.shader;
  return (i32)program;
}
