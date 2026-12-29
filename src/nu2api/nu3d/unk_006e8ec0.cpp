// nu2api/nu3d, file unknown (just before NuMovieGrab_PC.cpp): NuEdgeAAFilter's
// texture resources (RTTI vtable 0x898334, slots 3 and 4).

#include "../nucore/common.h"
#include "../nucore/nuapi_unk.h"
#include "nu3d_types.h"
#include "pc/cd3dcore_pc_unk.h"
#include "pc/nupostfilter_pc_unk.h"
#include "pc/pc_types.h"
#include "pc/pcdevice_pc_unk.h"
#include <math.h>
#include <stdlib.h>
#include <vector>

// GLOBAL: LEGOBATMAN 0x009a18e8
u32 g_unk009a18e8 = 512;
// GLOBAL: LEGOBATMAN 0x009a18ec
u32 g_unk009a18ec = 512;

struct nueffecttex_s;

// GLOBAL: LEGOBATMAN 0x029dcc08
extern nueffecttex_s *g_unk029dcc08; // the back buffer's effect texture

extern nueffecttex_s *g_unk029f3e5c;
struct PCEffectTexView;
// GLOBAL: LEGOBATMAN 0x029dcc0c
extern PCEffectTexView *g_unk029dcc0c;

struct Unk006f4a80Tex {
  char pad0[4];
  u16 width;
  u16 height;
  char pad8[0xc];
  i32 kind;
  char pad1c[0x18];
  i32 f30;
};

void FUN_006f4a80(Unk006f4a80Tex *color, Unk006f4a80Tex *depth, u32 level);
// GLOBAL: LEGOBATMAN 0x029dcc28
extern GRAPHICS_RENDER_TEXTURE *g_unk029dcc28;

// FUNCTION: LEGOBATMAN 0x006f6d20
void FUN_006f6d20(void) {
  for (i32 i = 0; i < 16; ++i) {
    EffectNativeTex *e = &g_Unk029dd080.items[i];
    if (e->id != 0 && e->source != 0) {
      e->f7c = e->source->f0;
      FUN_006f4a80((Unk006f4a80Tex *)e->source, 0, 0);
      u32 flags = 0;
      if (g_unk029dcc24 != 4 || (*(u32 **)&g_unk029dcc28) != 0) {
        flags = 1;
      }
      PCDeviceClear(0, 0, flags, 0, 0.0f, 0);
      i32 m = g_unk029dcc24;
      if (m > 0) {
        if (m > 2) {
          if (m == 4) {
            if ((*(u32 **)&g_unk029dcc28) != 0) {
              (*(u32 **)&g_unk029dcc28)[0x34 / 4] = nuapi.frame_count;
            }
          }
        } else {
          (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052b0e0(m == 2);
        }
      }
    }
  }
}

void NuTexDestroyId(i32 texture_id);

// FUNCTION: LEGOBATMAN 0x006f6dc0
void FUN_006f6dc0(void *, i32 texture_id) {
  EffectNativeTex *texture =
      (EffectNativeTex *)NuTextureGetDimensions(texture_id);
  if (texture != NULL) {
    NuTexDestroyId(texture_id);
    g_Unk029dd080.Free(texture);
  }
}

// GLOBAL: LEGOBATMAN 0x009a228c
extern u8 g_unk009a228c;

struct Unk6f6e20Tex {
  i32 f0;
  char pad4[6];
  u16 levels;
  char pad0c[0x1c];
  i32 f28;
  char pad2c[4];
  i32 f30;
  i32 f34;
};

struct Unk6f6e20Com {
  struct V {
    void *p0, *p1;
    void(__stdcall *Release)(Unk6f6e20Com *);
  } *vtbl;
};

// PC_EFFECT_SURFACE's layout without its destructor: a local of it gets no EH
// frame, and the destructor is written out at the end of FUN_006f6e20.
struct Unk6f6e20Surf {
  Unk6f6e20Tex *texture;
  u8 owns_texture;
  Unk6f6e20Com *surface;
  i32 padc, pad10, pad14;
  i16 registry_index;
};

// FUNCTION: LEGOBATMAN 0x006f6e20
void FUN_006f6e20(void) {
  if (g_unk009a228c) {
    Unk6f6e20Surf raw;
    ((PC_EFFECT_SURFACE *)&raw)->PC_EFFECT_SURFACE::PC_EFFECT_SURFACE();
    CD3DCore *core = (CD3DCore *)&g_d3dCoreGrab;
    core->FUN_0052d130(0, 1);
    core->FUN_0052d130(0, 2);
    core->FUN_0052d130(0, 3);
    core->SetDepthSurfaceFrom(0);
    for (i32 i = 0; i != 32; i++) {
      // No local for the entry: one biases the loop's pointer to `levels`.
      if (g_unk0299656c[i] && ((Unk6f6e20Tex *)g_unk00b10ad8)[i].f0 &&
          ((Unk6f6e20Tex *)g_unk00b10ad8)[i].f34 <=
              ((Unk6f6e20Tex *)g_unk00b10ad8)[i].f30) {
        for (u16 l = 0; l != ((Unk6f6e20Tex *)g_unk00b10ad8)[i].levels; l++) {
          ((PC_EFFECT_SURFACE *)&raw)
              ->Set((PC_EFFECT_TEXTURE *)&g_unk00b10ad8[i], l, 0);
          core->FUN_0052d130((RtView *)&raw, 0);
          PCDeviceClear(0, 0, 1, 0, 1.0f, 0);
        }
      }
    }
    if (raw.texture && raw.texture->f28) {
      raw.surface = 0;
    }
    if (raw.surface) {
      raw.surface->vtbl->Release(raw.surface);
      raw.surface = 0;
    }
    if (raw.texture && raw.owns_texture) {
      NuEffectTexDestroy((nueffecttex_s *)raw.texture);
    }
    PcSurfaceRegistry[raw.registry_index] = 0;
  }
}

extern void Unk_006ffb10(u32 a, u32 b);

// FUNCTION: LEGOBATMAN 0x006f6f50
void FUN_006f6f50(u32 a, u32 b) {
  g_unk009a18e8 = a;
  if (a >= 0x200)
    g_unk009a18e8 = 0x200;
  g_unk009a18ec = b;
  if (b >= 0x200)
    g_unk009a18ec = 0x200;
  if ((((u32)g_d3dCoreGrab.caps.texture_caps) & 2) ||
      (((u32)g_d3dCoreGrab.caps.texture_caps) & 0x100)) {
    u32 p = 1;
    u32 q = 1;
    for (;;) {
      u32 m = a < 0x200 ? a : 0x200;
      if (p > m)
        break;
      p += p;
    }
    g_unk009a18e8 = p >> 1;
    for (;;) {
      u32 m = b < 0x200 ? b : 0x200;
      if (q > m)
        break;
      q += q;
    }
    g_unk009a18ec = q >> 1;
  }
  Unk_006ffb10(a, b);
  g_unk029dcc08 = Unk_006f6d10(g_unk009a18e8, g_unk009a18ec, 0, 1, 2);
  (*(nueffecttex_s **)&g_unk029dcc0c) = Unk_006f6d10(a, b, 1, 1, 2);
}

// FUNCTION: LEGOBATMAN 0x006e83b0
void FUN_006e83b0(u32 width, u32 height) {
  u32 w = width < 0x200 ? width : 0x200;
  g_unk009a18e8 = w;
  u32 h = height < 0x200 ? height : 0x200;
  g_unk009a18ec = h;
  if (((u32)g_d3dCoreGrab.caps.texture_caps) & 2 ||
      ((u32)g_d3dCoreGrab.caps.texture_caps) & 0x100) {
    w = 1;
    h = w;
    while (w <= (width < 0x200 ? width : 0x200)) {
      w += w;
    }
    w >>= 1;
    g_unk009a18e8 = w;
    while (h <= (height < 0x200 ? height : 0x200)) {
      h += h;
    }
    h >>= 1;
    g_unk009a18ec = h;
  }
  PCGraphicsResizeEffectTexture((Unk6e4dd0Tex *)g_unk029f3e5c, w, h, -1);
  PCGraphicsResizeEffectTexture((Unk6e4dd0Tex *)g_unk029dcc08, g_unk009a18e8,
                                g_unk009a18ec, -1);
  PCGraphicsResizeEffectTexture((Unk6e4dd0Tex *)g_unk029dcc0c, width, height,
                                -1);
}

extern void FUN_006ffb50();

// FUNCTION: LEGOBATMAN 0x006e8480
void FUN_006e8480() {
  FUN_006ffb50();
  NuEffectTexDestroy((nueffecttex_s *)g_unk029dcc08);
  NuEffectTexDestroy((nueffecttex_s *)g_unk029dcc0c);
}

// FUNCTION: LEGOBATMAN 0x006e84a0
void FUN_006e84a0() { ((CD3DCore *)&g_d3dCoreGrab)->FUN_0052b200(); }

// FUNCTION: LEGOBATMAN 0x006e84b0
void FUN_006e84b0() { ((CD3DCore *)&g_d3dCoreGrab)->DrawGrid(); }

// FUNCTION: LEGOBATMAN 0x006e84c0
void FUN_006e84c0(char flag) {
  ((CD3DCore *)&g_d3dCoreGrab)->FUN_0052b2f0(flag);
}

// FUNCTION: LEGOBATMAN 0x006e84d0
void FUN_006e84d0(char flag) {
  ((CD3DCore *)&g_d3dCoreGrab)->FUN_0052b3f0(flag);
}

// FUNCTION: LEGOBATMAN 0x006e84e0
void FUN_006e84e0(i32 a, f32 x, f32 y, f32 z, f32 w, bool b) {
  ((CD3DCore *)&g_d3dCoreGrab)->FUN_0052b470((f32 *)a, x, y, z, w, b);
}

void Unk_006e40d0(...);

struct POST_SHADER_PROGRAM {
  u32 vertex_shader;
  u32 pixel_shader;
  u32 pad8[2];
};

typedef NuStaticPool<POST_SHADER_PROGRAM, 64> POST_SHADER_PROGRAM_POOL;

// GLOBAL: LEGOBATMAN 0x029dd988
POST_SHADER_PROGRAM_POOL PostShaderProgramPool;

// FUNCTION: LEGOBATMAN 0x006fc180
i32 Unk006fc180(i32 count, va_list shaders) {
  POST_VERTEX_SHADER_CACHE_ENTRY vertex = {0, va_arg(shaders, const u32 *)};
  POST_PIXEL_SHADER_CACHE_ENTRY pixel = {0, va_arg(shaders, const u32 *)};
  for (std::vector<POST_VERTEX_SHADER_CACHE_ENTRY>::iterator i =
           PostVertexShaderCache.begin();
       i != PostVertexShaderCache.end(); i++) {
    if (i->tokens == vertex.tokens) {
      vertex = *i;
      break;
    }
  }
  if (vertex.shader == 0) {
    PCDeviceCreateVertexShader(vertex.tokens, &vertex.shader);
    PostVertexShaderCache.push_back(vertex);
  }
  for (std::vector<POST_PIXEL_SHADER_CACHE_ENTRY>::iterator j =
           PostPixelShaderCache.begin();
       j != PostPixelShaderCache.end(); j++) {
    if (j->tokens == pixel.tokens) {
      pixel = *j;
      break;
    }
  }
  if (pixel.shader == 0) {
    PCDeviceCreatePixelShader(pixel.tokens, &pixel.shader);
    PostPixelShaderCache.push_back(pixel);
  }
  void *vertex_shader = vertex.Get();
  if (vertex_shader == 0 || pixel.Get() == 0) {
    return 0;
  }
  POST_SHADER_PROGRAM *program =
      new (PostShaderProgramPool) POST_SHADER_PROGRAM;
  program->vertex_shader = (u32)vertex_shader;
  program->pixel_shader = (u32)pixel.shader;
  return (i32)program;
}

// Both take a shader count and that many shader bytecode pointers.
// FUNCTION: LEGOBATMAN 0x006fc310
i32 Unk006fc310(i32 count, ...) {
  va_list args;
  va_start(args, count);
  return Unk006fc180(count, args);
}

// FUNCTION: LEGOBATMAN 0x006fc330
i32 Unk006fc330(i32 count, ...) {
  va_list args;
  va_start(args, count);
  return Unk006fc180(count, args);
}

void Unk_006ffb40(void);
// GLOBAL: LEGOBATMAN 0x029f3e2c
extern nushaderprogram_s *g_unk029f3e2c;

extern u32 g_unk00873120[];
extern u32 g_unk00873640[];
// GLOBAL: LEGOBATMAN 0x029f3e3c
extern i32 g_unk029f3e3c;

struct Unk006fe540Shaders;
// GLOBAL: LEGOBATMAN 0x029f3e44
extern Unk006fe540Shaders *g_unk029f3e44;

// GLOBAL: LEGOBATMAN 0x029f3e48
extern nushaderprogram_s *g_unk029f3e48; // blur program

extern u32 g_unk008736f0[];
extern u32 g_unk00873930[];
extern Unk006fe540Shaders *g_unk029f3e4c;
extern u32 g_unk00873b28[];
extern u32 g_unk00873bf8[];
extern Unk006fe540Shaders *g_unk029f3e38;
// GLOBAL: LEGOBATMAN 0x029f3e54
extern i32 g_unk029f3e54;

extern u32 g_unk00873598[];
extern Unk006fe540Shaders *g_unk029f3e50;
extern u32 g_unk00873268[];
extern u32 g_unk008733b0[];
extern u32 g_unk00873458[];
// GLOBAL: LEGOBATMAN 0x029dcbf8
extern nushaderprogram_s *blurSM1Program;

extern u32 g_unk00873d78[];
extern u32 g_unk00873ef8[];
// GLOBAL: LEGOBATMAN 0x029dcbfc
extern i32 g_unk029dcbfc;

extern u32 g_unk00873ca8[];
// GLOBAL: LEGOBATMAN 0x029dcc00
extern i32 g_unk029dcc00;

// Shader bytecode blobs.
// GLOBAL: LEGOBATMAN 0x008731b8
extern u32 g_unk008731b8[]; // shared fullscreen vertex shader

extern u32 g_unk00874100[];
// GLOBAL: LEGOBATMAN 0x029dcc04
extern i32 g_unk029dcc04;

extern u32 g_unk00874260[];

// FUNCTION: LEGOBATMAN 0x006fc350
void InitPostFilterPrograms(u32 *unused0, i32 unused1, u32 unused2,
                            u32 unused3) {
  Unk_006ffb40();
  (*(i32 *)&g_unk029f3e2c) = Unk006fc310(2, g_unk00873120, g_unk00873640);
  g_unk029f3e3c = 0;
  g_unk029f3e44 = 0;
  if (PCDeviceHardwareVertexProcessingPC > 1) {
    (*(i32 *)&g_unk029f3e48) = Unk006fc310(2, g_unk008736f0, g_unk00873930);
    (*(i32 *)&g_unk029f3e4c) = Unk006fc310(2, g_unk00873b28, g_unk00873bf8);
  }
  g_unk029f3e38 = 0;
  g_unk029f3e54 = Unk006fc310(2, g_unk00873120, g_unk00873598);
  if (PCDeviceHardwareVertexProcessingPC >= 4) {
    (*(i32 *)&g_unk029f3e50) = Unk006fc310(2, g_unk00873268, g_unk008733b0);
  } else {
    (*(i32 *)&g_unk029f3e50) = Unk006fc310(2, g_unk00873458, g_unk00873598);
  }
  (*(i32 *)&blurSM1Program) = Unk006fc310(2, g_unk00873d78, g_unk00873ef8);
  g_unk029dcbfc = Unk006fc310(2, g_unk00873ca8, g_unk00873bf8);
  if (PCDeviceHardwareVertexProcessingPC >= 4) {
    g_unk029dcc00 = Unk006fc310(2, g_unk008731b8, g_unk00874100);
    g_unk029dcc04 = Unk006fc310(2, g_unk008731b8, g_unk00874260);
  }
}

void FUN_007000d0(void *info, void *src, struct UnkGraphicsRenderTexture *tex0,
                  i32 nib, nushaderprogram_s *shaders_,
                  struct UnkGraphicsRenderTexture *tex1);

// Named in full: the statics' atexit thunks also carry "NuPostFilter::copy(".
// SYNTHETIC: LEGOBATMAN 0x006fa6d0 NuPostFilter::copy(struct nueffecttex_s *, int, struct nueffecttex_s *, int, struct nushaderprogram_s *, struct nueffecttex_s *)
void NuPostFilter::copy(nueffecttex_s *a0, i32 a1, nueffecttex_s *a2, i32 a3,
                        nushaderprogram_s *a4, nueffecttex_s *a5) {
  if (a4 == g_unk029f3e2c) {
    static PC_EFFECT_SURFACE s_src;
    static PC_EFFECT_SURFACE s_dst;
    s_src.Set((PC_EFFECT_TEXTURE *)a2, a3, 0);
    s_dst.Set((PC_EFFECT_TEXTURE *)a0, a1, 0);
    bool differs = s_dst.width != s_src.width || s_dst.height != s_src.height;
    PCDeviceStretchRect((void *)s_src.surface, 0, (void *)s_dst.surface, 0,
                        differs ? 2 : 0);
  } else {
    FUN_007000d0(a0, (void *)a1, (struct UnkGraphicsRenderTexture *)a2, a3, a4,
                 (struct UnkGraphicsRenderTexture *)a5);
  }
}

void Unk007002c0(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst,
                 i32 dst_level, i32 a, i32 b, bool c, f32 scale,
                 nushaderprogram_s *program); // shader model 2 path

// FUNCTION: LEGOBATMAN 0x006fa830
void NuPostFilter::blur7x7(nueffecttex_s *src, i32 src_level,
                           nueffecttex_s *dst, i32 dst_level, i32 a, i32 b,
                           bool c, f32 scale, nushaderprogram_s *program) {
  if (PCDeviceHardwareVertexProcessingPC >= 2)
    Unk007002c0(src, src_level, dst, dst_level, a, b, c, scale, program);
  else
    blurSM1(src, src_level, dst, dst_level, a, b, c, scale, blurSM1Program);
}

#define SET_STAGE_LOD(texture_, lo_, hi_)                                      \
  do {                                                                         \
    ((Unk6f7080Lod *)&(texture_)->flags)->min_lod = (lo_);                     \
    ((Unk6f7080Lod *)&(texture_)->flags)->max_lod = (hi_);                     \
  } while (0)

// GLOBAL: LEGOBATMAN 0x009a2294
extern f32 g_unk009a2294;

// GLOBAL: LEGOBATMAN 0x009a2290
extern f32 g_unk009a2290;

struct Unk6f87d0Sampler {
  u32 low : 8;
  u32 address_u : 3; // 8
  u32 pad11 : 6;
  u32 min_filter : 3; // 17
};

// saga's GRAPHICS_SAMPLER_FILTER_PAIR: mag and mip stored as one field
struct Unk6f87d0FilterPair {
  u32 : 20;
  u32 mag_mip_filter : 6; // 20
};

struct Unk6f87d0AddressV {
  u32 : 11;
  u32 address_v : 3; // 11
};

// Defined ahead of every use: no out-of-line copy is emitted then.
static __forceinline void SetStageFilter(StageTexView *texture, u32 min,
                                         u32 mag) {
  ((Unk6f87d0Sampler *)&texture->flags)->min_filter = min;
  ((Unk6f87d0FilterPair *)&texture->flags)->mag_mip_filter = mag;
}

static __forceinline void SetStageAddress(StageTexView *texture, u32 u, u32 v) {
  ((Unk6f87d0Sampler *)&texture->flags)->address_u = u;
  ((Unk6f87d0AddressV *)&texture->flags)->address_v = v;
}

struct Unk6f7080Lod {
  u32 min_lod : 4;
  u32 max_lod : 4;
};

// FUNCTION: LEGOBATMAN 0x006f7080
void NuPostFilter::blurSM1(nueffecttex_s *src, i32 src_level,
                           nueffecttex_s *dst, i32 dst_level, i32 a, i32 b,
                           bool c, f32 scale, nushaderprogram_s *program) {
  f32 weights[4] = {0.25f, 0.25f, 0.25f, 0.25f};
  f32 offset = 1.0f;
  f32 radius = (f32)ceil((f64)scale);
  i32 guard = (i32)radius * 3;
  i32 work_width = ((Unk006f4a80Tex *)g_unk029f3e5c)->width;
  i32 work_height = ((Unk006f4a80Tex *)g_unk029f3e5c)->height;
  FUN_006e7020((void **)program);
  for (i32 lod = 0; lod < b; ++lod) {
    nueffecttex_s *input;
    i32 input_lod;
    if (lod == 0) {
      input = src;
      input_lod = src_level;
    } else {
      input = c ? dst : dst + dst_level + lod - 1;
      input_lod = c ? dst_level + lod - 1 : 0;
    }
    nueffecttex_s *output = c ? dst : dst + dst_level + lod;
    i32 output_lod = c ? dst_level + lod : 0;
    for (i32 pass = 0; pass < a; ++pass) {
      i32 width =
          ((u32)((Unk006f4a80Tex *)input)->width >> (u16)input_lod) & ~1;
      i32 height =
          ((u32)((Unk006f4a80Tex *)input)->height >> (u16)input_lod) & ~1;
      i32 output_width =
          ((u32)((Unk006f4a80Tex *)output)->width >> (u16)output_lod) & ~1;
      i32 output_height =
          ((u32)((Unk006f4a80Tex *)output)->height >> (u16)output_lod) & ~1;
      f32 dx = scale / (f32)width;
      f32 dy = scale / (f32)height;
      __declspec(align(16)) NUVEC4 horizontal[4];
      __declspec(align(16)) NUVEC4 vertical[4];
      horizontal[0].z = 0.0f;
      horizontal[0].w = 0.0f;
      horizontal[1].z = 0.0f;
      horizontal[1].w = 0.0f;
      horizontal[2].z = 0.0f;
      horizontal[2].w = 0.0f;
      horizontal[3].z = 0.0f;
      horizontal[3].w = 0.0f;
      vertical[0].z = 0.0f;
      vertical[0].w = 0.0f;
      vertical[1].z = 0.0f;
      vertical[1].w = 0.0f;
      vertical[2].z = 0.0f;
      vertical[2].w = 0.0f;
      vertical[3].z = 0.0f;
      vertical[3].w = 0.0f;
      horizontal[0].x = dx * -0.5;
      horizontal[0].y = dy * offset;
      vertical[0].x = dx * 0.5;
      vertical[0].y = dy * offset;
      horizontal[1].x = dx * offset;
      horizontal[1].y = dy * 0.5;
      vertical[1].x = dx * offset;
      vertical[1].y = dy * -0.5;
      horizontal[2].x = dx * 0.5;
      horizontal[2].y = dy * -offset;
      vertical[2].x = dx * -0.5;
      vertical[2].y = dy * -offset;
      horizontal[3].x = dx * -offset;
      horizontal[3].y = dy * 0.5;
      vertical[3].x = dx * -offset;
      vertical[3].y = dy * -0.5;
      f32 bias[4] = {1.0f, 1.0f, g_unk009a2294 / (f32)width,
                     g_unk009a2294 / (f32)height};
      f32 output_bias[4] = {(f32)output_width / (f32)work_width,
                            (f32)output_height / (f32)work_height,
                            g_unk009a2290 / (f32)work_width,
                            g_unk009a2290 / (f32)work_height};
      FUN_006f4a80((Unk006f4a80Tex *)g_unk029f3e5c, 0, 0);
      PCDeviceSetVertexShaderConstantsF(0, &horizontal[0].x, 4);
      PCDeviceSetVertexShaderConstantsF(4, bias, 1);
      PCDeviceSetPixelShaderConstantsF(0, weights, 1);
      StageTexView *in = (StageTexView *)input;
      SetStageAddress(in, 3, 3);
      SetStageFilter(in, 2, 10);
      SET_STAGE_LOD(in, input_lod, input_lod);
      PCGraphicsBindStageTexture(0, in);
      PCGraphicsBindStageTexture(1, in);
      PCGraphicsBindStageTexture(2, in);
      PCGraphicsBindStageTexture(3, in);
      (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052b200();
      FUN_006e7020((void **)g_unk029dcbfc);
      PCGraphicsBindStageTexture(0, in);
      if (output_height < work_height) {
        f32 edge[4] = {1.0f, 0.0f, 0.0f, 1.0f};
        PCDeviceSetVertexShaderConstantsF(0, edge, 1);
        NuTexSetViewport(0, output_height, output_width, guard);
        (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052b200();
      }
      if (output_width < work_width) {
        f32 edge[4] = {0.0f, 1.0f, 1.0f, 0.0f};
        NuTexSetViewport(output_width, 0, guard, output_height);
        PCDeviceSetVertexShaderConstantsF(0, edge, 1);
        (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052b200();
      }
      FUN_006f4a80((Unk006f4a80Tex *)output, 0, output_lod);
      FUN_006e7020((void **)program);
      PCDeviceSetVertexShaderConstantsF(0, &vertical[0].x, 4);
      PCDeviceSetVertexShaderConstantsF(4, output_bias, 1);
      PCDeviceSetPixelShaderConstantsF(0, weights, 1);
      StageTexView *out = (StageTexView *)output;
      SetStageAddress(out, 3, 3);
      SetStageFilter(out, 2, 10);
      SET_STAGE_LOD(out, output_lod, output_lod);
      SetStageAddress((StageTexView *)g_unk029f3e5c, 3, 3);
      SetStageFilter((StageTexView *)g_unk029f3e5c, 2, 2);
      PCGraphicsBindStageTexture(0, (StageTexView *)g_unk029f3e5c);
      PCGraphicsBindStageTexture(1, (StageTexView *)g_unk029f3e5c);
      PCGraphicsBindStageTexture(2, (StageTexView *)g_unk029f3e5c);
      PCGraphicsBindStageTexture(3, (StageTexView *)g_unk029f3e5c);
      (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052b200();
      input = output;
      input_lod = output_lod;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006e8520
void Unk_006e8520(void) { Unk_006e40d0(); }

// FUNCTION: LEGOBATMAN 0x006e8530
void Unk_006e8530(void) { Unk_006e40d0(); }

struct Unk006e8540Obj {
  char pad0[0x54];
  u8 flags[1]; // 0x54
  u8 Unk_006e8540(i32 i);
};

// FUNCTION: LEGOBATMAN 0x006e8540
u8 Unk006e8540Obj::Unk_006e8540(i32 i) { return flags[i]; }

// FUNCTION: LEGOBATMAN 0x006f7a40
NuMainFilter::NuMainFilter() {
  if (!g_PCSettings.use_hires)
    program_scale = 0.25f;
}

// SYNTHETIC: LEGOBATMAN 0x006f7ab0 NuMainFilterGen::isEnabled

struct Unk6f3d80Tex {
  void *tex;
  char pad4[0x1c];
  u32 sampler[2];
};

extern u32 g_unk00877448[];
extern u32 g_unk00878668[];
extern u32 g_unk00877540[];
extern u32 g_unk00878890[];
extern u32 g_unk00877810[];
extern u32 g_unk00875a00[];
extern u32 g_unk00876b78[];
extern u32 g_unk00876d38[];
extern u32 g_unk00876fe0[];
extern u32 g_unk008771a0[];
extern u32 g_unk00878138[];
extern u32 g_unk00878360[];
extern u32 g_unk008763c8[];
extern u32 g_unk00876548[];
extern u32 g_unk008767a0[];
extern u32 g_unk00876920[];
extern u32 g_unk00877c08[];
extern u32 g_unk00877e30[];
extern u32 g_unk00875af8[];
extern u32 g_unk00875cb8[];
extern u32 g_unk00875f60[];
extern u32 g_unk00876120[];
extern u32 g_unk00878b98[];
extern u32 g_unk00874418[];
extern u32 g_unk008746b8[];
extern u32 g_unk008749b0[];
extern u32 g_unk00874890[];
extern u32 g_unk00874dc8[];
extern u32 g_unk00874ea8[];
extern u32 g_unk00875000[];
extern u32 g_unk00875118[];
extern u32 g_unk008753c8[];
extern u32 g_unk008755e0[];
extern u32 g_unk008754f0[];

// FUNCTION: LEGOBATMAN 0x006fc470
void NuMainFilter::initResources() {
  NuMainFilterGen::initResources();
  if (g_PCSettings.use_hires) {
    if (((Unk6f3d80Tex *)g_d3dCoreGrab.surfaces[2]) != 0) {
      if (!g_d3dCoreGrab.f751) {
        f1c = Unk006fc310(2, g_unk00877448, g_unk00878668);
        f24 = Unk006fc310(2, g_unk00877540, g_unk00878890);
        f2c = Unk006fc310(2, g_unk00877810, g_unk00878890);
        program = Unk006fc310(2, g_unk00875a00, g_unk00876b78);
        f10 = Unk006fc310(2, g_unk00875a00, g_unk00876d38);
        f14 = Unk006fc310(2, g_unk00875a00, g_unk00876fe0);
        f18 = Unk006fc310(2, g_unk00875a00, g_unk008771a0);
      } else {
        f1c = Unk006fc310(2, g_unk00877448, g_unk00878138);
        f24 = Unk006fc310(2, g_unk00877540, g_unk00878360);
        f2c = Unk006fc310(2, g_unk00877810, g_unk00878360);
        program = Unk006fc310(2, g_unk00875a00, g_unk008763c8);
        f10 = Unk006fc310(2, g_unk00875a00, g_unk00876548);
        f14 = Unk006fc310(2, g_unk00875a00, g_unk008767a0);
        f18 = Unk006fc310(2, g_unk00875a00, g_unk00876920);
      }
    } else if (!g_PCSettings.allow_vendor_extensions || !g_d3dCoreGrab.f751) {
      f1c = Unk006fc310(2, g_unk00877448, g_unk00877c08);
      f24 = Unk006fc310(2, g_unk00877540, g_unk00877e30);
      f2c = Unk006fc310(2, g_unk00877810, g_unk00877e30);
      program = Unk006fc310(2, g_unk00875a00, g_unk00875af8);
      f10 = Unk006fc310(2, g_unk00875a00, g_unk00875cb8);
      f14 = Unk006fc310(2, g_unk00875a00, g_unk00875f60);
      f18 = Unk006fc310(2, g_unk00875a00, g_unk00876120);
    } else {
      Unk_006e40d0();
    }
    f44 = Unk006fc310(2, g_unk008736f0, g_unk00878b98);
    if (g_PCSettings.use_hires) {
      f20 = Unk006fc310(2, g_unk00874418, g_unk008746b8);
      f28 = Unk006fc310(2, g_unk008749b0, g_unk008746b8);
      f150 = Unk006fc310(2, g_unk00874418, g_unk00874890);
      f154 = Unk006fc310(2, g_unk008749b0, g_unk00874890);
      f50 = Unk006fc310(2, g_unk00874dc8, g_unk00874ea8);
      f48 = Unk006fc310(2, g_unk00873120, g_unk00875000);
      f158 = 0x82;
      f15c = 0x88;
      f160 = 0x89;
      f164 = 0x8a;
      return;
    }
  }
  f20 = Unk006fc310(2, g_unk00875118, g_unk008753c8);
  f28 = Unk006fc310(2, g_unk008755e0, g_unk008753c8);
  f150 = Unk006fc310(2, g_unk00875118, g_unk008754f0);
  f154 = Unk006fc310(2, g_unk008755e0, g_unk008754f0);
  f158 = 0;
  f15c = 1;
  f160 = 2;
  f164 = 3;
}

// FUNCTION: LEGOBATMAN 0x006f3b70
void NuMainFilter::initTextureResources(i32 width, i32 height) {
  if (g_PCSettings.use_hires)
    NuMainFilterGen::initTextureResources(width, height);
  attachment.Set((PC_EFFECT_TEXTURE *)g_unk029dcc08, 0, 0);
}

// FUNCTION: LEGOBATMAN 0x006f3bb0
void NuMainFilter::destroyTextureResources() {
  if (g_PCSettings.use_hires)
    NuMainFilterGen::destroyTextureResources();
  attachment.Reset();
}

// FUNCTION: LEGOBATMAN 0x006fa8d0
void NuMainFilter::render() {
  if (g_PCSettings.use_hires)
    NuMainFilterGen::render();
  else if (bloom_enabled)
    RenderBloom();
}

struct Unk6f7b30Params {
  char pad0[4];
  f32 near_angle; // 0x04
  f32 near_scale; // 0x08
  f32 far_angle;  // 0x0c
  f32 far_scale;  // 0x10
  f32 intensity;  // 0x14
  char pad18[8];
  f32 blend; // 0x20
  char pad24[4];
  i32 directional;          // 0x28
  NUVEC direction;          // 0x2c
  f32 direction_near_angle; // 0x38
  f32 direction_far_scale;  // 0x3c
  f32 direction_far_angle;  // 0x40
  f32 direction_near_scale; // 0x44
  f32 direction_bias;       // 0x48
};

struct Unk6f7b30View {
  char pad0[0x20];
  void **directional_plain; // 0x20
  char pad24[4];
  void **directional_program; // 0x28
  char pad2c[0x70 - 0x2c];
  f32 program_scale; // 0x70
  char pad74[0x7c - 0x74];
  Unk6f7b30Params *bloom; // 0x7c
  char pad80[0x150 - 0x80];
  void **plain;    // 0x150
  void **program;  // 0x154
  u32 uniforms[4]; // 0x158
};

void FUN_006f49e0(i32 mode);
struct Unk6f87d0Sampler3 {
  u32 low : 17;
  u32 min_filter : 3; // 17
  u32 mag_filter : 3; // 20
  u32 mip_filter : 3; // 23
};

// FUNCTION: LEGOBATMAN 0x006f7b30
void NuMainFilter::RenderBloom() {
  Unk6f7b30View *self = (Unk6f7b30View *)this;
  i32 mode = g_unk029dcc24;
  Unk6f3d80Tex *src = ((Unk6f3d80Tex *)g_d3dCoreGrab.textures[0]);
  ((CD3DCore *)&g_d3dCoreGrab)
      ->FUN_0052b150((char *)&attachment, D3DTEXF_LINEAR);
  NuPostFilter::blurSM1(g_unk029dcc08, 0, g_unk029dcc08, 0, 2, 1, false, 1.0f,
                        blurSM1Program);
  FUN_006f49e0(mode);
  void **program;
  if (self->bloom->directional) {
    program = mode == 3 && src ? self->directional_program : self->program;
  } else {
    program = mode == 3 && src ? self->directional_plain : self->plain;
  }
  FUN_006e7020(program);
  if (PCDeviceHardwareVertexProcessingPC < 4) {
    NUMTX view_inverse;
    NuMtxInvH(&view_inverse, (NUMTX *)&g_unk00b109d0);
    PCDeviceSetVertexShaderConstantsF(12, &view_inverse.m00, 4);
    f32 fovy;
    f32 aspect;
    f32 z_near;
    f32 z_far;
    NuMtxGetPerspectiveD3D(&g_unk029965b0, &fovy, &aspect, &z_near, &z_far);
    __declspec(align(16)) NUVEC4 depth = {z_near, z_far, z_far - z_near,
                                          1.0f / g_unk029965b0.m22};
    PCDeviceSetVertexShaderConstantsF(49, &depth.x, 1);
    __declspec(align(16)) NUVEC4 frustum;
    NuMtxGetFrustumD3D(&g_unk029965b0, &frustum.x, &frustum.y, &frustum.z,
                       &frustum.w, &z_near, &z_far);
    frustum.y = frustum.y - frustum.x;
    frustum.w = frustum.w - frustum.z;
    PCDeviceSetVertexShaderConstantsF(50, &frustum.x, 1);
  }
  f32 blend = self->bloom->blend / 10.0;
  f32 intensity = self->bloom->intensity * self->program_scale;
  __declspec(align(16)) NUVEC4 primary = {intensity, blend, 0.0f, 0.0f};
  PCDeviceSetVertexShaderConstantsF(self->uniforms[0], &primary.x, 1);
  f32 scale_range = (self->bloom->far_scale - self->bloom->near_scale) *
                    self->bloom->intensity;
  f32 near_angle = self->bloom->near_angle / 180.0;
  f32 angle_range = 180.0 / (self->bloom->far_angle - self->bloom->near_angle);
  __declspec(align(16)) NUVEC4 threshold = {
      (self->bloom->near_scale * self->bloom->intensity), scale_range,
      near_angle, angle_range};
  PCDeviceSetVertexShaderConstantsF(self->uniforms[1], &threshold.x, 1);
  if (self->bloom->directional) {
    f32 directional_range =
        (self->bloom->direction_far_scale - self->bloom->direction_near_scale) *
        self->bloom->intensity;
    f32 direction_angle =
        self->bloom->direction_near_angle * 3.1415927410125732 / 180.0;
    f32 direction_angle_range = 180.0 / ((self->bloom->direction_far_angle -
                                          self->bloom->direction_near_angle) *
                                         3.1415927410125732);
    __declspec(align(16)) NUVEC4 directional = {
        (self->bloom->direction_near_scale * self->bloom->intensity),
        directional_range, direction_angle, direction_angle_range};
    PCDeviceSetVertexShaderConstantsF(self->uniforms[2], &directional.x, 1);
    const NUVEC *source = &self->bloom->direction;
    f32 direction_y = source->y;
    f32 direction_z = source->z;
    VuVec direction(source->x, direction_y, direction_z, 1.0f);
    direction.Normalise();
    direction.w = self->bloom->direction_bias;
    PCDeviceSetVertexShaderConstantsF(self->uniforms[3], &direction.x, 1);
  }
  if (mode == 3 && src) {
    Unk6f87d0Sampler3 *s = (Unk6f87d0Sampler3 *)&((StageTexView *)src)->flags;
    s->min_filter = 2;
    s->mag_filter = 2;
    s->mip_filter = 0;
    PCGraphicsBindStageTexture(0, (StageTexView *)src);
  }
  SetStageFilter((StageTexView *)g_unk029dcc08, 2, 2);
  SetStageAddress((StageTexView *)g_unk029dcc08, 3, 3);
  PCGraphicsBindStageTexture(3, (StageTexView *)g_unk029dcc08);
  FUN_006e5760(0);
  if (mode == 3 && src) {
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(0xf, 0);
  } else {
    PCDeviceSetRenderState(0x1b, 1);
    PCDeviceSetRenderState(0x13, 2);
    PCDeviceSetRenderState(0x14, 2);
    PCDeviceSetRenderState(0xab, 1);
    PCDeviceSetRenderState(0xf, 0);
    ((CD3DCore *)&g_d3dCoreGrab)->FUN_0052bb00(0, 1, 0);
  }
  (*(CD3DCore *)&g_d3dCoreGrab).DrawGrid();
  PCDeviceSetTexture(0, 0);
  PCDeviceSetTexture(3, 0);
  ((CD3DCore *)&g_d3dCoreGrab)->FUN_0052bb00(0, 0, 0);
  if (PCDeviceHardwareVertexProcessingPC >= 4) {
    FUN_006e7280((numtx_s *)&g_unk00b109d0, (numtx_s *)&g_unk029965b0);
  }
}

// NuPostFilterGen's destructor body, as emitted for three filters'
// destructors (the other two are 0x006e8cb0 and 0x006e8cf0).
// FUNCTION: LEGOBATMAN 0x006e8550
void __fastcall Unk_006e8550(NuPostFilterGen *self) {
  self->NuPostFilterGen::~NuPostFilterGen();
}

// FUNCTION: LEGOBATMAN 0x006e8560
void NuMainFilter::destroyResources() { NuMainFilterGen::destroyResources(); }

// FUNCTION: LEGOBATMAN 0x006e8570
void NuMainFilter::FUN_006e8570(i32, i32) {}

// GLOBAL: LEGOBATMAN 0x029dcc10
extern u8 g_pc_surface_registry_init;

// FUNCTION: LEGOBATMAN 0x006f3bd0
PC_EFFECT_SURFACE::PC_EFFECT_SURFACE() {
  texture = 0;
  owns_texture = 0;
  surface = 0;
  level = 0;
  face = 0;
  width = 0;
  height = 0;
  registry_index = -1;
  Reset();
  if (g_pc_surface_registry_init == 0) {
    memset(PcSurfaceRegistry, 0, sizeof(PcSurfaceRegistry));
    g_pc_surface_registry_init = 1;
  }
  for (i32 i = 0; i != 256; i++) {
    if (PcSurfaceRegistry[i] == NULL) {
      PcSurfaceRegistry[i] = this;
      registry_index = (i16)i;
      return;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006f3c50
PC_EFFECT_SURFACE::~PC_EFFECT_SURFACE() {
  Reset();
  PcSurfaceRegistry[registry_index] = NULL;
}

// FUNCTION: LEGOBATMAN 0x006e8580
void PC_EFFECT_SURFACE::Reset() {
  if (texture != 0 && texture->surface != 0) {
    surface = 0;
  }
  if (surface != 0) {
    surface->methods->release(surface);
    surface = 0;
  }
  if (texture != 0 && owns_texture) {
    NuEffectTexDestroy((nueffecttex_s *)texture);
  }
  texture = 0;
  owns_texture = 0;
  level = 0;
  face = 0;
  height = width = 0;
}

// FUNCTION: LEGOBATMAN 0x006e85e0
void PC_EFFECT_SURFACE::Set(PC_EFFECT_TEXTURE *tex, u32 lvl, char owns) {
  if (texture == tex && level == lvl)
    return;
  Reset();
  texture = tex;
  owns_texture = owns;
  surface = 0;
  level = lvl;
  face = 0;
  width = 0;
  height = 0;
  if (tex != 0) {
    if (tex->surface != 0) {
      surface = tex->surface;
      width = tex->width;
      height = tex->height;
    } else {
      PC_TEXLEVEL_DESC description;
      tex->resource->methods->get_surface_level(tex->resource, (u16)lvl,
                                                &surface);
      texture->resource->methods->get_level_desc(texture->resource, level,
                                                 &description);
      width = (u16)description.width;
      height = (u16)description.height;
    }
    if (texture != 0)
      texture->stamp = nuapi.frame_count;
  }
}

// FUNCTION: LEGOBATMAN 0x006e86a0
void PC_EFFECT_SURFACE::CopyFrom(PC_EFFECT_SURFACE *source) {
  bool resize = width != source->width || height != source->height;
  PCDeviceStretchRect(source->surface, 0, surface, 0, resize ? 2 : 0);
}

// FUNCTION: LEGOBATMAN 0x006e86e0
void PC_EFFECT_SURFACE::ReleaseResources() {
  for (u32 index = 0;
       index != sizeof(PcSurfaceRegistry) / sizeof(PcSurfaceRegistry[0]);
       ++index) {
    PC_EFFECT_SURFACE *item = PcSurfaceRegistry[index];
    if (item != 0 && item->surface != 0) {
      if (item->texture->surface == 0) {
        item->surface->methods->release(item->surface);
      }
      PcSurfaceRegistry[index]->surface = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006e8720
// from saga-pc nu2api/nu3d_pc_includes.cpp
void PC_EFFECT_SURFACE::RestoreResources() {
  for (u32 index = 0;
       index != sizeof(PcSurfaceRegistry) / sizeof(PcSurfaceRegistry[0]);
       ++index) {
    if (PcSurfaceRegistry[index] != 0) {
      if (PcSurfaceRegistry[index]->texture != 0) {
        if (PcSurfaceRegistry[index]->texture->surface != 0) {
          PcSurfaceRegistry[index]->surface =
              PcSurfaceRegistry[index]->texture->surface;
          PcSurfaceRegistry[index]->width =
              PcSurfaceRegistry[index]->texture->width;
          PcSurfaceRegistry[index]->height =
              PcSurfaceRegistry[index]->texture->height;
        } else {
          PC_TEXLEVEL_DESC description;
          PcSurfaceRegistry[index]
              ->texture->resource->methods->get_surface_level(
                  PcSurfaceRegistry[index]->texture->resource,
                  PcSurfaceRegistry[index]->level,
                  &PcSurfaceRegistry[index]->surface);
          PcSurfaceRegistry[index]->texture->resource->methods->get_level_desc(
              PcSurfaceRegistry[index]->texture->resource,
              PcSurfaceRegistry[index]->level, &description);
          PcSurfaceRegistry[index]->width = (u16)description.width;
          PcSurfaceRegistry[index]->height = (u16)description.height;
        }
      } else {
        PcSurfaceRegistry[index]->surface = 0;
      }
    }
  }
}

// GLOBAL: LEGOBATMAN 0x029dcc14
extern i32 g_unk029dcc14;
// GLOBAL: LEGOBATMAN 0x029dcc18
extern i32 g_unk029dcc18;
// GLOBAL: LEGOBATMAN 0x029f3e88
extern Unk006fe540Shaders *g_unk029f3e88;

// FUNCTION: LEGOBATMAN 0x006e87e0
void Unk_006e87e0(bool flag) {
  if (flag)
    (*(i32 *)&g_unk029f3e88) = g_unk029dcc18;
  else
    (*(i32 *)&g_unk029f3e88) = g_unk029dcc14;
}

extern u32 g_unk00878fc0[];
extern Unk006fe540Shaders *g_unk029f3e70;
extern u32 g_unk00878e58[];
extern u32 g_unk0087e640[];
extern Unk006fe540Shaders *g_unk029f3e74;
extern u32 g_unk00879248[];
extern u32 g_unk00884e48[];
extern Unk006fe540Shaders *g_unk029f3e78;
extern u32 g_unk0088a558[];
extern Unk006fe540Shaders *g_unk029f3e7c;
extern u32 g_unk0087eeb8[];
extern Unk006fe540Shaders *g_unk029f3e80;
extern u32 g_unk00887858[];
extern Unk006fe540Shaders *g_unk029f3e84;
extern u32 g_unk0088d548[];
extern Unk006fe540Shaders *g_unk029f3e90;
extern u32 g_unk0087f880[];
extern Unk006fe540Shaders *g_unk029f3e94;
extern u32 g_unk00880400[];
extern u32 g_unk0087bf80[];
extern u32 g_unk00884538[];
extern u32 g_unk00889ac8[];
extern u32 g_unk0087c6c0[];
extern u32 g_unk00886e20[];
extern u32 g_unk0088c990[];
extern u32 g_unk0087cf50[];
extern u32 g_unk0087da20[];
extern u32 g_unk008810c8[];
extern u32 g_unk00885890[];
extern u32 g_unk0088b120[];
extern u32 g_unk00881908[];
extern u32 g_unk008883c8[];
extern u32 g_unk0088e238[];
extern u32 g_unk00882298[];
extern u32 g_unk00882e18[];
extern u32 g_unk008794d8[];
extern u32 g_unk00883ae0[];
extern u32 g_unk00888f00[];
extern u32 g_unk00879d60[];
extern u32 g_unk008862a0[];
extern u32 g_unk0088bca0[];
extern u32 g_unk0087a738[];
extern u32 g_unk0087b2b8[];

// FUNCTION: LEGOBATMAN 0x006fc7b0
void NuDeferredFilter::initResources() {
  NuDeferredFilterGen::initResources();
  (*(i32 *)&g_unk029f3e88) = g_unk029dcc14 =
      Unk006fc310(2, g_unk008731b8, g_unk00878fc0);
  if (((Unk6f3d80Tex *)g_d3dCoreGrab.surfaces[2]) != 0) {
    if (!g_d3dCoreGrab.f750) {
      if (!g_d3dCoreGrab.f751) {
        (*(i32 *)&g_unk029f3e70) = Unk006fc310(2, g_unk00878e58, g_unk0087e640);
        (*(i32 *)&g_unk029f3e74) = Unk006fc310(2, g_unk00879248, g_unk00884e48);
        (*(i32 *)&g_unk029f3e78) = Unk006fc310(2, g_unk00879248, g_unk0088a558);
        (*(i32 *)&g_unk029f3e7c) = Unk006fc310(2, g_unk00878e58, g_unk0087eeb8);
        (*(i32 *)&g_unk029f3e80) = Unk006fc310(2, g_unk00879248, g_unk00887858);
        (*(i32 *)&g_unk029f3e84) = Unk006fc310(2, g_unk00879248, g_unk0088d548);
        (*(i32 *)&g_unk029f3e90) = Unk006fc310(2, g_unk00879248, g_unk0087f880);
        (*(i32 *)&g_unk029f3e94) = Unk006fc310(2, g_unk00879248, g_unk00880400);
      } else {
        (*(i32 *)&g_unk029f3e70) = Unk006fc310(2, g_unk00878e58, g_unk0087bf80);
        (*(i32 *)&g_unk029f3e74) = Unk006fc310(2, g_unk00879248, g_unk00884538);
        (*(i32 *)&g_unk029f3e78) = Unk006fc310(2, g_unk00879248, g_unk00889ac8);
        (*(i32 *)&g_unk029f3e7c) = Unk006fc310(2, g_unk00878e58, g_unk0087c6c0);
        (*(i32 *)&g_unk029f3e80) = Unk006fc310(2, g_unk00879248, g_unk00886e20);
        (*(i32 *)&g_unk029f3e84) = Unk006fc310(2, g_unk00879248, g_unk0088c990);
        (*(i32 *)&g_unk029f3e90) = Unk006fc310(2, g_unk00879248, g_unk0087cf50);
        (*(i32 *)&g_unk029f3e94) = Unk006fc310(2, g_unk00879248, g_unk0087da20);
      }
      return;
    }
  } else if (!g_d3dCoreGrab.f750 && !g_d3dCoreGrab.f751) {
    (*(i32 *)&g_unk029f3e70) = Unk006fc310(2, g_unk00878e58, g_unk008810c8);
    (*(i32 *)&g_unk029f3e74) = Unk006fc310(2, g_unk00879248, g_unk00885890);
    (*(i32 *)&g_unk029f3e78) = Unk006fc310(2, g_unk00879248, g_unk0088b120);
    (*(i32 *)&g_unk029f3e7c) = Unk006fc310(2, g_unk00878e58, g_unk00881908);
    (*(i32 *)&g_unk029f3e80) = Unk006fc310(2, g_unk00879248, g_unk008883c8);
    (*(i32 *)&g_unk029f3e84) = Unk006fc310(2, g_unk00879248, g_unk0088e238);
    (*(i32 *)&g_unk029f3e90) = Unk006fc310(2, g_unk00879248, g_unk00882298);
    (*(i32 *)&g_unk029f3e94) = Unk006fc310(2, g_unk00879248, g_unk00882e18);
    return;
  }
  if (g_PCSettings.allow_vendor_extensions &&
      (((Unk6f3d80Tex *)g_d3dCoreGrab.surfaces[2]) != 0 ||
       !g_d3dCoreGrab.f750 || g_d3dCoreGrab.f751)) {
    Unk_006e40d0();
    return;
  }
  (*(i32 *)&g_unk029f3e70) = Unk006fc310(2, g_unk00878e58, g_unk008794d8);
  (*(i32 *)&g_unk029f3e74) = Unk006fc310(2, g_unk00879248, g_unk00883ae0);
  (*(i32 *)&g_unk029f3e78) = Unk006fc310(2, g_unk00879248, g_unk00888f00);
  (*(i32 *)&g_unk029f3e7c) = Unk006fc310(2, g_unk00878e58, g_unk00879d60);
  (*(i32 *)&g_unk029f3e80) = Unk006fc310(2, g_unk00879248, g_unk008862a0);
  (*(i32 *)&g_unk029f3e84) = Unk006fc310(2, g_unk00879248, g_unk0088bca0);
  (*(i32 *)&g_unk029f3e90) = Unk006fc310(2, g_unk00879248, g_unk0087a738);
  (*(i32 *)&g_unk029f3e94) = Unk006fc310(2, g_unk00879248, g_unk0087b2b8);
}

// FUNCTION: LEGOBATMAN 0x006fa8f0
void NuDeferredFilter::template_blurLuminanceMap() {
  FUN_006e5760(0);
  NuPostFilter::blur7x7(tex14, 0, tex18, 0, 1, program, true, 1.0f,
                        g_unk029f3e48);
}

// GLOBAL: LEGOBATMAN 0x00897c00
extern const i32 g_unk00897c00;

// GLOBAL: LEGOBATMAN 0x00897bf0
extern const i32 g_unk00897bf0;

// GLOBAL: LEGOBATMAN 0x00897bf4
extern const i32 g_unk00897bf4;

struct EffectTexFlagsView {
  u32 pad[8];
  i32 flags; // 0x20
};

// FUNCTION: LEGOBATMAN 0x006f7fc0
void NuDeferredFilter::initTextureResources(i32 width, i32 height) {
  if (g_PCSettings.f45c != 2)
    return;
  if (g_d3dCoreGrab.f750) {
    for (i32 i = 0; i < g_unk00897c00; i++) {
      tex28[i] = (EffectTexFlagsView *)Unk_006f6d10(g_unk00897bf0,
                                                    g_unk00897bf4, 1, 1, 0xe);
      tex28[i]->flags = (tex28[i]->flags & 0xfc13ffff) | 0x120000;
    }
    for (i32 i = 0; i < g_unk00897c00; i++) {
      if (i == 0)
        tex20[0] = Unk_006f6d10(g_unk00897bf0, g_unk00897bf4, 1, 1, 0xf);
      else
        tex20[i] = tex20[0];
    }
  } else {
    for (i32 i = 0; i < g_unk00897c00; i++) {
      tex20[i] = Unk_006f6d10(g_unk00897bf0, g_unk00897bf4, 1, 1, 0xf);
    }
    for (i32 i = 0; i < g_unk00897c00; i++) {
      if (i == 0)
        tex28[0] = (EffectTexFlagsView *)Unk_006f6d10(g_unk00897bf0,
                                                      g_unk00897bf4, 1, 1, 0xe);
      else
        tex28[i] = tex28[0];
    }
  }
  NuDeferredFilterGen::initTextureResources(width, height);
}

// FUNCTION: LEGOBATMAN 0x006e8800
void NuDeferredFilter::destroyTextureResources() {
  NuDeferredFilterGen::destroyTextureResources();
}

// GLOBAL: LEGOBATMAN 0x029dcbb8
extern i32 g_unk029dcbb8;
// GLOBAL: LEGOBATMAN 0x008510f4
extern const f32 g_unk008510f4 = 1.5f;

// Releases an effect texture and creates it again.
#define UNK6E8810_RELEASE_TEX(tex)                                             \
  do {                                                                         \
    Unk6e4dd0Tex *t = (tex);                                                   \
    f32 m = t->fmt != 1 ? g_unk008510f4 : 1.0f;                                \
    i32 sz = -(t->w * t->h) * 4;                                               \
    g_unk029dcbb8 += (u32)(sz * m);                                            \
    if (t->f2c == -1 && t->a != 0) {                                           \
      t->a->Release();                                                         \
      t->a = 0;                                                                \
    }                                                                          \
    if (t->b != 0) {                                                           \
      t->b->Release();                                                         \
      t->b = 0;                                                                \
    }                                                                          \
    FUN_006e4eb0(t, t->w, t->h, t->fc, t->f18, t->f1c, t->f14);                \
  } while (0)

// FUNCTION: LEGOBATMAN 0x006e8810
void NuDeferredFilter::FUN_006e8810(i32, i32) {
  i32 i;
  if (g_d3dCoreGrab.f750 != 0) {
    for (i = 0; i < g_unk00897c00; i++) {
      if (slot[2 + i] != 0)
        UNK6E8810_RELEASE_TEX(slot[2 + i]);
    }
    if (slot[0] != 0)
      UNK6E8810_RELEASE_TEX(slot[0]);
  } else {
    for (i = 0; i < g_unk00897c00; i++) {
      if (slot[i] != 0)
        UNK6E8810_RELEASE_TEX(slot[i]);
    }
    if (slot[2] != 0)
      UNK6E8810_RELEASE_TEX(slot[2]);
  }
  if (t0c != 0 && (void *)t0c != (void *)g_unk029dcc08)
    UNK6E8810_RELEASE_TEX(t0c);
  if (t10 != 0 && (void *)t10 != (void *)g_unk029dcc08)
    UNK6E8810_RELEASE_TEX(t10);
}

// GLOBAL: LEGOBATMAN 0x0088eee0
extern u32 g_unk0088eee0[];

// FUNCTION: LEGOBATMAN 0x006fcad0
void NuMotionAccumFilter::initResources() {
  NuMotionAccumFilterGen::initResources();
  program = Unk006fc310(2, g_unk008731b8, g_unk0088eee0);
}

// FUNCTION: LEGOBATMAN 0x006f8210
void NuMotionAccumFilter::initTextureResources(i32 width, i32 height) {
  NuMotionAccumFilterGen::initTextureResources(width, height);
  texture = Unk_006f6d10(width, height, 1, 1, 2);
}

struct Unk6f5590Shaders {
  void *vs;
  void *ps;
};

struct Unk6f5590Tex {
  void *tex;
  char pad4[0x1c];
  u32 sampler[2];
};

// NuMotionAccumFilter as its render() reads it.
struct Unk6f8280Obj {
  char pad0[8];
  Unk6f5590Shaders *shaders; // 0x08
  Unk6f5590Tex *cur;         // 0x0c
  i32 count;                 // 0x10
  char pad14[4];
  f32 exponent; // 0x18
  i32 divisor;  // 0x1c
  i32 limit;    // 0x20
  i32 index;    // 0x24
  char pad28[0xac - 0x28];
  Unk6f5590Tex *accum; // 0xac
};

struct Unk6f3d80Fx {
  char pad0[0x20];
  u32 flags;
};

f32 NuPowCached(f32 base, f32 exponent);
extern PC_EFFECT_SURFACE g_unk029dddd0;
// GLOBAL: LEGOBATMAN 0x029dcc2c
extern i32 g_unk029dcc2c;

// FUNCTION: LEGOBATMAN 0x006f8280
void NuMotionAccumFilter::render() {
  Unk6f8280Obj *self = (Unk6f8280Obj *)this;
  f32 w[256];
  i32 mode = g_unk029dcc24;
  Unk6f5590Tex *src =
      (Unk6f5590Tex *)((Unk6f3d80Tex *)g_d3dCoreGrab.textures[0]);
  if (g_d3dCoreGrab.multisample_index) {
    ((CD3DCoreStretch *)(CD3DCore *)&g_d3dCoreGrab)
        ->FUN_0052d320((GRAPHICS_RENDER_TEXTURE *)src);
  }
  FUN_006e5760(0);
  f32 sum = 0.0f;
  SetStageFilter((StageTexView *)src, 1, 1);
  SetStageAddress((StageTexView *)src, 3, 3);
  SetStageFilter((StageTexView *)self->cur, 1, 1);
  SetStageAddress((StageTexView *)self->cur, 3, 3);
  for (i32 i = 0; i < self->count; i++) {
    f32 x = (f32)(i + 1) / self->count;
    f32 v = NuPowCached(x, self->exponent);
    w[i] = v;
    sum += v;
  }
  for (i32 i = 0; i < self->count; i++) {
    w[i] = w[i] * (1.0f / sum);
  }
  sum = 0.0f;
  for (i32 i = 0; i < self->count; i++) {
    sum += w[i];
    w[i] = w[i] / sum;
  }
  if (self->divisor > 1 && self->limit > self->count) {
    for (i32 i = 0; i < self->count; i++) {
      w[i] = w[i] / (f32)self->divisor;
    }
  }
  if (self->index == 0 && self->divisor > 1) {
    FUN_006f4a80((Unk006f4a80Tex *)self->accum, 0, 0);
    PCDeviceClear(0, 0, 1, 0, 1.0f, 0);
  }
  FUN_006e7020((void **)self->shaders);
  i32 idx = self->index;
  if (self->limit > self->count) {
    idx = idx / self->divisor;
  }
  f32 c[4];
  c[0] = w[idx];
  c[1] = 0.0f;
  c[2] = 0.0f;
  c[3] = 0.0f;
  PCDeviceSetPixelShaderConstantsF(0x8a, c, 1);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(0xf, 0);
  PCGraphicsBindStageTexture(0, (StageTexView *)src);
  PCGraphicsBindStageTexture(1, (StageTexView *)self->accum);
  FUN_006f4a80((Unk006f4a80Tex *)self->cur, 0, 0);
  ((CD3DCore *)&g_d3dCoreGrab)->FUN_0052b200();
  FUN_006e7020((void **)g_unk029f3e2c);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(0xf, 0);
  PCGraphicsBindStageTexture(0, (StageTexView *)self->cur);
  FUN_006f49e0(mode);
  ((CD3DCore *)&g_d3dCoreGrab)->FUN_0052b200();
  Unk6f5590Tex *t = self->accum;
  self->accum = self->cur;
  self->cur = t;
  PCDeviceSetTexture(0, 0);
  PCDeviceSetTexture(1, 0);
  self->index++;
  if (self->index == self->limit)
    self->index = 0;
}

// GLOBAL: LEGOBATMAN 0x0088f030
extern u32 g_unk0088f030[];

// GLOBAL: LEGOBATMAN 0x0088f2f0
extern u32 g_unk0088f2f0[];

// GLOBAL: LEGOBATMAN 0x0088f500
extern u32 g_unk0088f500[];

// GLOBAL: LEGOBATMAN 0x0088f7b8
extern u32 g_unk0088f7b8[];

// FUNCTION: LEGOBATMAN 0x006fcb00
void NuSpeedBlurFilter::initResources() {
  NuSpeedBlurFilterGen::initResources();
  if (PCDeviceHardwareVertexProcessingPC > 1) {
    program = Unk006fc310(2, g_unk0088f030, g_unk0088f2f0);
    reg = 0x80;
  } else {
    program = Unk006fc310(2, g_unk0088f500, g_unk0088f7b8);
    reg = 0;
  }
}

struct Unk6f87d0Cam {
  char pad0[0x88];
  f32 scale; // 0x88
};

// GLOBAL: LEGOBATMAN 0x009a22d4
extern f32 g_unk009a22d4;

// FUNCTION: LEGOBATMAN 0x006f87d0
void NuSpeedBlurFilter::render() {
  __declspec(align(16)) NUVEC4 scale;
  scale.x = 0.0f;
  scale.y = cam->scale * g_unk009a22d4;
  i32 mode = g_unk029dcc24;
  Unk6f3d80Tex *src = ((Unk6f3d80Tex *)g_d3dCoreGrab.textures[0]);
  __declspec(align(16)) NUVEC4 blur = computeBlurVec();
  ((CD3DCoreStretch2 *)(CD3DCore *)&g_d3dCoreGrab)
      ->FUN_0052d240((GRAPHICS_RENDER_TEXTURE *)g_unk029dcc08);
  FUN_006e5760(0);
  if (mode == 3 && src) {
    FUN_006e7020((void **)g_unk029f3e2c);
    PCGraphicsBindStageTexture(0, (StageTexView *)src);
    (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052b200();
  }
  FUN_006e7020((void **)program);
  PCDeviceSetVertexShaderConstantsF(reg, &scale.x, 2);
  SetStageFilter((StageTexView *)g_unk029dcc08, 2, 2);
  SetStageAddress((StageTexView *)g_unk029dcc08, 3, 3);
  PCGraphicsBindStageTexture(0, (StageTexView *)g_unk029dcc08);
  if (PCDeviceHardwareVertexProcessingPC <= 1) {
    PCGraphicsBindStageTexture(1, (StageTexView *)g_unk029dcc08);
    PCGraphicsBindStageTexture(2, (StageTexView *)g_unk029dcc08);
    PCGraphicsBindStageTexture(3, (StageTexView *)g_unk029dcc08);
  }
  PCDeviceSetRenderState(0x1b, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x13, 5);
  PCDeviceSetRenderState(0x14, 6);
  PCDeviceSetRenderState(0xab, 1);
  FUN_006f49e0(mode);
  (*(CD3DCore *)&g_d3dCoreGrab).DrawGrid();
  FUN_006e5760(0);
}

// FUNCTION: LEGOBATMAN 0x006e8c80
void NuSpeedBlurFilter::initTextureResources(i32 width, i32 height) {}

// FUNCTION: LEGOBATMAN 0x006e8c90
void NuSpeedBlurFilter::destroyTextureResources() {}

// FUNCTION: LEGOBATMAN 0x006e8ca0
void NuSpeedBlurFilter::FUN_006e8ca0(i32, i32) {}

// FUNCTION: LEGOBATMAN 0x006e8cb0
void __fastcall Unk_006e8cb0(NuPostFilterGen *self) {
  self->NuPostFilterGen::~NuPostFilterGen();
}

// GLOBAL: LEGOBATMAN 0x0088f948
extern u32 g_unk0088f948[];

// GLOBAL: LEGOBATMAN 0x0088f9e0
extern u32 g_unk0088f9e0[];

// GLOBAL: LEGOBATMAN 0x0088fc60
extern u32 g_unk0088fc60[];

// GLOBAL: LEGOBATMAN 0x0088fd08
extern u32 g_unk0088fd08[];

// FUNCTION: LEGOBATMAN 0x006fcb60
void NuProcessColourFilter::initResources() {
  NuProcessColourFilterGen::initResources();
  if (PCDeviceHardwareVertexProcessingPC > 1) {
    program = Unk006fc310(2, g_unk0088f948, g_unk0088f9e0);
    reg = 0x1e;
  } else {
    program = Unk006fc310(2, g_unk0088fc60, g_unk0088fd08);
    reg = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006f8a70
void NuProcessColourFilter::render() {
  i32 mode = g_unk029dcc24;
  FUN_006e5760(0);
  FUN_006e7020((void **)program);
  PCDeviceSetPixelShaderConstantsF(reg, data, 1);
  PCDeviceSetPixelShaderConstantsF(reg + 1, data + 4, 1);
  ((CD3DCoreStretch2 *)(CD3DCore *)&g_d3dCoreGrab)
      ->FUN_0052d240(*(GRAPHICS_RENDER_TEXTURE **)&g_unk029dcc0c);
  SetStageFilter((StageTexView *)(*(Unk006f4a80Tex **)&g_unk029dcc0c), 1, 1);
  SetStageAddress((StageTexView *)(*(Unk006f4a80Tex **)&g_unk029dcc0c), 3, 3);
  PCGraphicsBindStageTexture(
      0, (StageTexView *)(*(Unk006f4a80Tex **)&g_unk029dcc0c));
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x13, 2);
  PCDeviceSetRenderState(0x14, 1);
  PCDeviceSetRenderState(0xab, 1);
  FUN_006f49e0(mode);
  ((CD3DCore *)&g_d3dCoreGrab)->FUN_0052b200();
  PCDeviceSetTexture(0, 0);
  FUN_006e5760(0);
}

// FUNCTION: LEGOBATMAN 0x006f3c70
NuProcessColourFilter::NuProcessColourFilter() {}

// SYNTHETIC: LEGOBATMAN 0x006f3c90 NuProcessColourFilter::~NuProcessColourFilter
// SYNTHETIC: LEGOBATMAN 0x006f3ca0 NuProcessColourFilter::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x006e8cc0
void NuProcessColourFilter::initTextureResources(i32, i32) {}

// FUNCTION: LEGOBATMAN 0x006e8cd0
void NuProcessColourFilter::destroyTextureResources() {}

// FUNCTION: LEGOBATMAN 0x006e8ce0
void NuProcessColourFilter::FUN_006e8ce0(i32, i32) {}

// FUNCTION: LEGOBATMAN 0x006e8cf0
void __fastcall Unk_006e8cf0(NuPostFilterGen *self) {
  self->NuPostFilterGen::~NuPostFilterGen();
}

#pragma pack(push, 1)
struct Unk006e8d00Tga {
  u8 id_length;     // 0x0
  u8 colormap_type; // 0x1
  u8 image_type;    // 0x2: 2 = uncompressed true colour
  u16 cmap_first;   // 0x3
  u16 cmap_length;  // 0x5
  u8 cmap_bits;     // 0x7
  u16 x_origin;     // 0x8
  u16 y_origin;     // 0xa
  u16 width;        // 0xc
  u16 height;       // 0xe
  u8 bits;          // 0x10
  u8 descriptor;    // 0x11
  u8 pixels[0x4000];
};
#pragma pack(pop)

// GLOBAL: LEGOBATMAN 0x029dcc1c
extern u32 g_unk029dcc1c;
extern "C" void d3dxCreateTextureFromFileInMemory(int data, int size,
                                                  void *out);

// GLOBAL: LEGOBATMAN 0x0088fe58
extern u32 g_unk0088fe58[];

// GLOBAL: LEGOBATMAN 0x0088ff68
extern u32 g_unk0088ff68[];

// GLOBAL: LEGOBATMAN 0x00891028
extern u32 g_unk00891028[];

// GLOBAL: LEGOBATMAN 0x00891f08
extern u32 g_unk00891f08[];

// GLOBAL: LEGOBATMAN 0x00892fc8
extern u32 g_unk00892fc8[];

// FUNCTION: LEGOBATMAN 0x006fcbc0
void NuSSAOFilter::initResources() {
  NuSSAOFilterGen::initResources();
  if (g_PCSettings.use_hires) {
    if (((Unk6f3d80Tex *)g_d3dCoreGrab.surfaces[2])) {
      if (!g_d3dCoreGrab.f751)
        program = Unk006fc310(2, g_unk0088fe58, g_unk0088ff68);
      else
        program = Unk006fc310(2, g_unk0088fe58, g_unk00891028);
    } else if (g_PCSettings.allow_vendor_extensions && g_d3dCoreGrab.f751) {
      Unk_006e40d0();
    } else {
      program = Unk006fc310(2, g_unk0088fe58, g_unk00891f08);
    }
    program2 = Unk006fc310(2, g_unk008731b8, g_unk00892fc8);
  }
  if (program == 0)
    g_PCSettings.f477 = 0;
}

// FUNCTION: LEGOBATMAN 0x006f3cc0
NuSSAOFilter::NuSSAOFilter() {
  sample_count = 8;
  for (i32 i = 0; i != sample_count; i++) {
    f32 angle = i * 0.7853982f;
    samples[i].x = cosf(angle);
    samples[i].y = sinf(angle);
    samples[i].w = samples[i].z = 0.0f;
  }
}

// SYNTHETIC: LEGOBATMAN 0x006f3d50 NuSSAOFilter::~NuSSAOFilter
// SYNTHETIC: LEGOBATMAN 0x006f3d60 NuSSAOFilter::`scalar deleting destructor'

struct Unk6f8c00Params {
  f32 f00, f04, f08, f0c, f10, f14;
};

void Unk_006ea580(i32 *width, i32 *height);
struct Unk6f8c00Size {
  u32 width;
  u32 height;
};

// GLOBAL: LEGOBATMAN 0x029f3f74
extern i32 PS2_REZ_W;

// GLOBAL: LEGOBATMAN 0x029de3c9
extern char g_unk029de3c9;

// FUNCTION: LEGOBATMAN 0x006f8c00
void NuSSAOFilter::render() {
  i32 mode = g_unk029dcc24;
  f32 fovy;
  f32 aspect;
  f32 near_z;
  f32 far_z;
  NuMtxGetPerspectiveD3D(&g_unk029965b0, &fovy, &aspect, &near_z, &far_z);
  f32 tan_half = (f32)tan((f32)(fovy * 3.1415927410125732 / 360.0));
  f32 p0 = params->f00;
  f32 radians = params->f0c * 3.1415927410125732 / 180.0;
  FUN_006e5760(0);
  FUN_006f49e0(mode);
  if (mode == 3) {
    FUN_006e7020((void **)g_unk029f3e2c);
    PCGraphicsBindStageTexture(
        0, (StageTexView *)((Unk6f3d80Tex *)g_d3dCoreGrab.textures[0]));
    ((CD3DCore *)&g_d3dCoreGrab)->FUN_0052b200();
  }
  FUN_006e7020((void **)program);
  f32 c[4];
  c[0] = p0;
  c[1] = params->f04;
  c[2] = params->f08;
  f64 inverse = 1.0 / p0;
  c[3] = inverse;
  PCDeviceSetPixelShaderConstantsF(0x6e, c, 1);
  f32 tan_radians = tanf(radians);
  c[0] = radians;
  c[1] = tan_radians;
  c[2] = p0 * p0;
  c[3] = inverse * inverse;
  PCDeviceSetPixelShaderConstantsF(0x6f, c, 1);
  c[0] = params->f10;
  c[1] = params->f14 + params->f10;
  c[2] = 1.0f / params->f14;
  c[3] = 0.0f;
  PCDeviceSetPixelShaderConstantsF(0x70, c, 1);
  c[0] = aspect * (1.0f / tan_half);
  c[1] = 1.0f / tan_half;
  c[2] = tan_half / aspect;
  c[3] = tan_half;
  PCDeviceSetPixelShaderConstantsF(0x71, c, 1);
  PCDeviceSetVertexShaderConstantsF(0x71, c, 1);
  {
    i32 width, height;
    Unk_006ea580(&width, &height);
  }
  Unk6f8c00Size size = *(Unk6f8c00Size *)&PS2_REZ_W;
  c[0] = (f32)size.width;
  c[1] = (f32)size.height;
  c[2] = 1.0f / c[0];
  c[3] = 1.0f / c[1];
  PCDeviceSetPixelShaderConstantsF(0x72, c, 1);
  Unk_006e7000(0x73, sample_count * 4, &samples[0].x);
  StageTexView *tex = (StageTexView *)g_d3dCoreGrab.textures[1];
  SetStageFilter(tex, 1, 1);
  SetStageAddress(tex, 3, 3);
  PCGraphicsBindStageTexture(1, tex);
  tex = (StageTexView *)g_d3dCoreGrab.surfaces[2];
  if (!tex)
    tex = (StageTexView *)g_d3dCoreGrab.textures[3];
  SetStageFilter(tex, 1, 1);
  SetStageAddress(tex, 3, 3);
  PCGraphicsBindStageTexture(2, tex);
  PCDeviceSetSamplerState(3, 1, 3);
  PCDeviceSetSamplerState(3, 2, 3);
  PCDeviceSetSamplerState(3, 5, 1);
  PCDeviceSetSamplerState(3, 6, 1);
  PCDeviceSetSamplerState(3, 7, 0);
  PCDeviceSetTexture(3, (void *)g_unk029dcc1c);
  if (g_unk029de3c9) {
    PCDeviceSetRenderState(0x34, 1);
    PCDeviceSetRenderState(0xb9, 0);
    PCDeviceSetRenderState(0x38, 6);
    PCDeviceSetRenderState(0x37, 1);
    PCDeviceSetRenderState(0x35, 1);
    PCDeviceSetRenderState(0x36, 1);
    PCDeviceSetRenderState(0x39, 0);
    PCDeviceSetRenderState(0x3a, 0x40);
    PCDeviceSetRenderState(0x3b, -1);
  }
  FUN_006e5bb0(1, 0);
  ((CD3DCore *)&g_d3dCoreGrab)->FUN_0052b200();
  PCDeviceSetRenderState(0x34, 0);
  FUN_006e5760(0);
}

// A 64x64 BGRA image of random unit vectors (x, y in b, g, noise in r).
// FUNCTION: LEGOBATMAN 0x006e8d00
void NuSSAOFilter::initTextureResources(i32 width, i32 height) {
  Unk006e8d00Tga tga;
  i32 i;

  tga.id_length = 0;
  tga.colormap_type = 0;
  tga.image_type = 2;
  tga.cmap_first = 0;
  tga.cmap_length = 0;
  tga.cmap_bits = 0;
  tga.x_origin = 0;
  tga.y_origin = 0;
  tga.width = 0x40;
  tga.height = 0x40;
  tga.bits = 0x20;
  tga.descriptor = 0;
  u8 *p = (u8 *)&tga;
  for (i = 0x12; i < 0x4012; i += 4) {
    f32 r = (f32)rand();
    f32 angle = r * (f64)6.2831855f / 32767.0 / sample_count;
    p[i] = (u8)((f32)cos((f64)angle) * 127.0 + 128.0);
    p[i + 1] = (u8)((f32)sin((f64)angle) * 127.0 + 128.0);
    i32 rv = rand();
    p[i + 3] = 0;
    f32 q = (f32)rv / 32767.0;
    p[i + 2] = (u8)(q * 255.0);
  }
  d3dxCreateTextureFromFileInMemory((int)&tga, 0x4012, &g_unk029dcc1c);
}

// FUNCTION: LEGOBATMAN 0x006e8ea0
void NuSSAOFilter::destroyTextureResources() {}

// FUNCTION: LEGOBATMAN 0x006e8eb0
void __stdcall Unk_006e8eb0(i32 a, i32 b) {}

// GLOBAL: LEGOBATMAN 0x008930b0
extern u32 g_unk008930b0[];

// FUNCTION: LEGOBATMAN 0x006fcc50
void NuEdgeAAFilter::initResources() {
  NuEdgeAAFilterGen::initResources();
  program = Unk006fc310(2, g_unk008731b8, g_unk008930b0);
}

i32 Unk006fc310(i32 count, ...);

struct Nu360DistortTex {
  char pad0[0x74];
  const void *image;
  i32 size;
  char pad1[0x80 - 0x7c];
};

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
void FUN_006fce60(...) { Nu360MtlInit(); }

extern f32 g_unk009a2288;
extern f32 g_unk009a2284;
// GLOBAL: LEGOBATMAN 0x029de3c8
extern char g_unk029de3c8;

extern f32 g_unk009a2280;
// GLOBAL: LEGOBATMAN 0x009a227c
extern f32 g_unk009a227c;

// FUNCTION: LEGOBATMAN 0x006f3d80
void NuEdgeAAFilter::render() {
  Unk6f3d80Tex *tex = ((Unk6f3d80Tex *)g_d3dCoreGrab.textures[0]);
  f32 c[8];
  ((CD3DCore *)&g_d3dCoreGrab)
      ->FUN_0052b150((char *)&attachment, D3DTEXF_LINEAR);
  FUN_006e5760(0);
  FUN_006e7020((void **)program);
  {
    i32 w = 0;
    i32 h = 0;
    Unk_006ea580(&w, &h);
    c[0] = g_unk009a2288 / (f32)(u32)w;
    c[1] = g_unk009a2288 / (f32)(u32)h;
  }
  c[2] = g_unk009a2284;
  c[3] = (f32)(g_unk029de3c8 == 0);
  c[4] = g_unk009a2280;
  c[5] = g_unk009a227c;
  c[6] = 0.0f;
  c[7] = 0.0f;
  PCDeviceSetPixelShaderConstantsF(0, c, 2);
  SetStageFilter((StageTexView *)g_unk029dcc08, 2, 2);
  PCGraphicsBindStageTexture(0, (StageTexView *)tex);
  ((CD3DCore *)&g_d3dCoreGrab)->FUN_0052b200();
  PCDeviceSetTexture(0, 0);
}

// FUNCTION: LEGOBATMAN 0x006e8ec0
void NuEdgeAAFilter::initTextureResources(i32 width, i32 height) {
  NuEdgeAAFilterGen::initTextureResources(width, height);
  attachment.Set((PC_EFFECT_TEXTURE *)g_unk029dcc08, 0, 0);
}

// FUNCTION: LEGOBATMAN 0x006e8ef0
void NuEdgeAAFilter::destroyTextureResources() {
  NuEdgeAAFilterGen::destroyTextureResources();
  attachment.Reset();
}

// FUNCTION: LEGOBATMAN 0x006e8f10
void __stdcall Unk_006e8f10(i32 a, i32 b) {}
