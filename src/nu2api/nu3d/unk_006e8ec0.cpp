// nu2api/nu3d, file unknown (just before NuMovieGrab_PC.cpp): NuEdgeAAFilter's
// texture resources (RTTI vtable 0x898334, slots 3 and 4).

#include "../nucore/common.h"
#include "../nucore/nuapi_unk.h"
#include "nu3d_types.h"
#include "pc/pc_types.h"
#include <math.h>
#include <stdlib.h>

// GLOBAL: LEGOBATMAN 0x009a18e8
u32 g_unk009a18e8 = 512;
// GLOBAL: LEGOBATMAN 0x009a18ec
u32 g_unk009a18ec = 512;

struct nueffecttex_s;

// GLOBAL: LEGOBATMAN 0x029dcc08
extern nueffecttex_s *g_unk029dcc08; // the back buffer's effect texture

// A render-target attachment (unknown class) embedded in the PC filters.
struct NUATTACH_s {};

struct NuPostFilterGen {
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

struct NuMainFilterGen : NuPostFilterGen {
  virtual void destroyResources();
};

struct NuMainFilter : NuMainFilterGen {
  virtual void destroyResources();
  void FUN_006e8570(i32 width, i32 height);
};

struct NuDeferredFilterGen : NuPostFilterGen {
  virtual void destroyTextureResources();
};

struct Unk6e4dd0Tex;

struct NuDeferredFilter : NuDeferredFilterGen {
  virtual void destroyTextureResources();
  void FUN_006e8810(i32 width, i32 height);

  Unk6e4dd0Tex *t0c;
  Unk6e4dd0Tex *t10;
  char pad14[0xc];
  Unk6e4dd0Tex *slot[8];
};

struct NuSpeedBlurFilter : NuPostFilterGen {
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  void FUN_006e8ca0(i32 width, i32 height);
};

struct NuProcessColourFilter : NuPostFilterGen {
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  void FUN_006e8ce0(i32 width, i32 height);
};

struct NuSSAOFilter : NuPostFilterGen {
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();

  u8 pad0c[0x14 - 0xc];
  i32 sample_count; // 0x14
};

struct NuEdgeAAFilterGen : NuPostFilterGen {
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
};

struct NuEdgeAAFilter : NuEdgeAAFilterGen {
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();

  NUATTACH_s attachment; // 0x0c
};

struct PC_SURFACE_OBJ;
struct PC_TEXLEVEL_DESC {
  u32 d0, d1, d2, d3, d4, d5;
  u32 width;
  u32 height;
};
struct PC_RESOURCE_OBJ;
struct PC_RESOURCE_VTBL {
  u8 pad0[0x44];
  i32(__stdcall *get_level_desc)(PC_RESOURCE_OBJ *self, u32 level,
                                 PC_TEXLEVEL_DESC *desc);
  i32(__stdcall *get_surface_level)(PC_RESOURCE_OBJ *self, u32 level,
                                    PC_SURFACE_OBJ **out);
};
struct PC_RESOURCE_OBJ {
  PC_RESOURCE_VTBL *methods;
};
struct PC_SURFACE_VTBL {
  void *query;
  void *addref;
  void(__stdcall *release)(void *self);
};
struct PC_SURFACE_OBJ {
  PC_SURFACE_VTBL *methods;
};
struct PC_EFFECT_TEXTURE {
  PC_RESOURCE_OBJ *resource;
  u16 width;
  u16 height;
  char pad[0x20];
  PC_SURFACE_OBJ *surface;
  char pad2c[4];
  i32 stamp;
};
struct PC_EFFECT_SURFACE {
  PC_EFFECT_TEXTURE *texture;
  u8 owns_texture;
  u8 pad5[3];
  PC_SURFACE_OBJ *surface;
  u16 level;
  u8 padE[2];
  i32 face;
  u16 width;
  u16 height;
  void Reset();
  void Set(PC_EFFECT_TEXTURE *tex, u32 lvl, char owns);
  void CopyFrom(PC_EFFECT_SURFACE *source);
  static void ReleaseResources();
  static void RestoreResources();
};

struct CD3DCoreGrab;
// GLOBAL: LEGOBATMAN 0x009d08d0
extern CD3DCoreGrab g_d3dCoreGrab;

class CD3DCore {
public:
  void FUN_0052b200();
  void DrawGrid();
  void FUN_0052b2f0(char flag);
  void FUN_0052b3f0(char flag);
  void FUN_0052b470(f32 *mtx, f32 fov, f32 width, f32 depth, f32 farDepth,
                    char flag);
};

struct Unk6e4dd0Tex;
extern void PCGraphicsResizeEffectTexture(Unk6e4dd0Tex *texture, i32 width,
                                          i32 height, i32 levels);
extern nueffecttex_s *g_unk029f3e5c;
struct PCEffectTexView;
// GLOBAL: LEGOBATMAN 0x029dcc0c
extern PCEffectTexView *g_unk029dcc0c;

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

void NuEffectTexDestroy(nueffecttex_s *t_);
extern void FUN_006ffb50();

// FUNCTION: LEGOBATMAN 0x006e8480
void FUN_006e8480() {
  FUN_006ffb50();
  NuEffectTexDestroy((nueffecttex_s *)g_unk029dcc08);
  NuEffectTexDestroy((nueffecttex_s *)g_unk029dcc0c);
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

extern "C" void PCDeviceStretchRect(PC_SURFACE_OBJ *src, const void *src_rect,
                                    PC_SURFACE_OBJ *dst, const void *dst_rect,
                                    i32 filter);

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
struct Unk006fe540Shaders;
// GLOBAL: LEGOBATMAN 0x029f3e88
extern Unk006fe540Shaders *g_unk029f3e88;

// FUNCTION: LEGOBATMAN 0x006e87e0
void Unk_006e87e0(bool flag) {
  if (flag)
    (*(i32 *)&g_unk029f3e88) = g_unk029dcc18;
  else
    (*(i32 *)&g_unk029f3e88) = g_unk029dcc14;
}

// FUNCTION: LEGOBATMAN 0x006e8800
void NuDeferredFilter::destroyTextureResources() {
  NuDeferredFilterGen::destroyTextureResources();
}

struct Unk6e4dd0Tex {
  PC_SURFACE_OBJ *a;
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
  PC_SURFACE_OBJ *b;
  i32 f2c;
  i32 f30;
  i32 f34;
};
void FUN_006e4eb0(Unk6e4dd0Tex *t, i32 w, i32 h, i32 levels, i32 a, i32 b,
                  i32 format);
// GLOBAL: LEGOBATMAN 0x00897c00
extern const i32 g_unk00897c00;
// GLOBAL: LEGOBATMAN 0x029dcbb8
extern i32 g_unk029dcbb8;
// GLOBAL: LEGOBATMAN 0x008510f4
extern const f32 g_unk008510f4 = 1.5f;

static __forceinline void Unk6e8810ReleaseTex(Unk6e4dd0Tex *t) {
  f32 m = t->fmt != 1 ? g_unk008510f4 : 1.0f;
  i32 sz = -(t->w * t->h) * 4;
  g_unk029dcbb8 += (u32)(sz * m);
  if (t->f2c == -1 && t->a != 0) {
    t->a->methods->release(t->a);
    t->a = 0;
  }
  if (t->b != 0) {
    t->b->methods->release(t->b);
    t->b = 0;
  }
  FUN_006e4eb0(t, t->w, t->h, t->fc, t->f18, t->f1c, t->f14);
}

// FUNCTION: LEGOBATMAN 0x006e8810
void NuDeferredFilter::FUN_006e8810(i32, i32) {
  i32 i;
  if (g_d3dCoreGrab.f750 != 0) {
    for (i = 0; i < g_unk00897c00; i++) {
      if (slot[2 + i] != 0)
        Unk6e8810ReleaseTex(slot[2 + i]);
    }
    if (slot[0] != 0)
      Unk6e8810ReleaseTex(slot[0]);
  } else {
    for (i = 0; i < g_unk00897c00; i++) {
      if (slot[i] != 0)
        Unk6e8810ReleaseTex(slot[i]);
    }
    if (slot[2] != 0)
      Unk6e8810ReleaseTex(slot[2]);
  }
  if (t0c != 0 && (void *)t0c != (void *)g_unk029dcc08)
    Unk6e8810ReleaseTex(t0c);
  if (t10 != 0 && (void *)t10 != (void *)g_unk029dcc08)
    Unk6e8810ReleaseTex(t10);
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
extern "C" void d3dxCreateTextureFromFileInMemory(void *data, u32 size,
                                                  void *dest);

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
    p[i] = (u8)(cosf(angle) * 127.0 + 128.0);
    p[i + 1] = (u8)(sinf(angle) * 127.0 + 128.0);
    i32 rv = rand();
    p[i + 3] = 0;
    f32 q = (f32)rv / 32767.0;
    p[i + 2] = (u8)(q * 255.0);
  }
  d3dxCreateTextureFromFileInMemory(&tga, 0x4012, &g_unk029dcc1c);
}

// FUNCTION: LEGOBATMAN 0x006e8ea0
void NuSSAOFilter::destroyTextureResources() {}

// FUNCTION: LEGOBATMAN 0x006e8eb0
void __stdcall Unk_006e8eb0(i32 a, i32 b) {}

// FUNCTION: LEGOBATMAN 0x006e8ec0
void NuEdgeAAFilter::initTextureResources(i32 width, i32 height) {
  NuEdgeAAFilterGen::initTextureResources(width, height);
  ((PC_EFFECT_SURFACE *)&attachment)
      ->Set((PC_EFFECT_TEXTURE *)g_unk029dcc08, 0, 0);
}

// FUNCTION: LEGOBATMAN 0x006e8ef0
void NuEdgeAAFilter::destroyTextureResources() {
  NuEdgeAAFilterGen::destroyTextureResources();
  ((PC_EFFECT_SURFACE *)&attachment)->Reset();
}

// FUNCTION: LEGOBATMAN 0x006e8f10
void __stdcall Unk_006e8f10(i32 a, i32 b) {}
