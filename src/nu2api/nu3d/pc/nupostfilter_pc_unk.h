#pragma once

// The PC post filters and their render targets (RTTI names; slot order from
// saga's NuPostFilterGen.h).

#include "../../nucore/common.h"
#include "../../numath/nuvec4.h"
#include "pc_types.h"

struct nueffecttex_s;
struct nushaderprogram_s;

struct NuPostFilter {
  static void copy(nueffecttex_s *a0, i32 a1, nueffecttex_s *a2, i32 a3,
                   nushaderprogram_s *a4, nueffecttex_s *a5);
  static void blurSM1(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst,
                      i32 dst_level, i32 a, i32 b, bool c, f32 scale,
                      nushaderprogram_s *program);
  static void blur7x7(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst,
                      i32 dst_level, i32 a, i32 b, bool c, f32 scale,
                      nushaderprogram_s *program);
};

struct NuPostFilterGen {
  NuPostFilterGen() : enabled(false) {}
  virtual ~NuPostFilterGen() {}
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height) {}
  virtual void destroyTextureResources() {}
  virtual void render() {}
  virtual void reset();
  virtual void resetAll();
  virtual bool isEnabled();

  bool enabled; // 0x04
  i32 program;  // 0x08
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

// A render-target attachment (unknown class name) embedded in the PC filters.
struct PC_EFFECT_SURFACE { // size 0x1c
  PC_EFFECT_TEXTURE *texture;
  u8 owns_texture;
  u8 pad5[3];
  PC_SURFACE_OBJ *surface;
  u16 level;
  u8 padE[2];
  i32 face;
  u16 width;
  u16 height;
  i16 registry_index; // 0x18
  u8 pad1a[2];
  PC_EFFECT_SURFACE();
  ~PC_EFFECT_SURFACE();
  void Reset();
  void Set(PC_EFFECT_TEXTURE *tex, u32 lvl, char owns);
  void CopyFrom(PC_EFFECT_SURFACE *source);
  static void ReleaseResources();
  static void RestoreResources();
};

struct NuMainFilterGen : NuPostFilterGen {
  NuMainFilterGen();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void reset();
  virtual bool isEnabled() { return active_filter_count != 0; }
  virtual void initResources();
  virtual void render();

  // Shader programs, from 0x0c.
  i32 f0c, f10, f14, f18, f1c, f20, f24, f28, f2c;
  u8 pad30[0x44 - 0x30];
  i32 f44, f48;
  u8 pad4c[0x50 - 0x4c];
  i32 f50;
  u8 pad54[0x55 - 0x54];
  bool bloom_enabled; // 0x55
  u8 pad56[0x58 - 0x56];
  i32 active_filter_count; // 0x58
  u8 pad5c[0x70 - 0x5c];
  f32 program_scale; // 0x70
  u8 pad74[0x134 - 0x74];
};

struct NuMainFilter : NuMainFilterGen {
  NuMainFilter();
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
  void RenderBloom(); // the shader model 1 render path
  void FUN_006e8540(i32 width, i32 height);

  PC_EFFECT_SURFACE attachment; // 0x134
  i32 f150, f154, f158, f15c, f160, f164;
};

struct EffectTexFlagsView;
struct Unk6e4da0Tex;

struct NuDeferredFilterGen : NuPostFilterGen {
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();

  Unk6e4da0Tex *t0c;
  Unk6e4da0Tex *t10;
  nueffecttex_s *tex14; // 0x14
  nueffecttex_s *tex18; // 0x18
  char pad1c[4];
  union {
    Unk6e4da0Tex *slot[8]; // 0x20
    struct {
      nueffecttex_s *tex20[2];      // 0x20
      EffectTexFlagsView *tex28[2]; // 0x28
    };
  };
};

struct NuDeferredFilter : NuDeferredFilterGen {
  virtual void initResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void template_blurLuminanceMap(); // slot 9
  void FUN_006e87e0(i32 width, i32 height);
};

struct Unk6f87a0Cam;

struct NuSpeedBlurFilterGen : NuPostFilterGen {
  virtual void initResources();
  NUVEC4 computeBlurVec();
};

struct NuSpeedBlurFilter : NuSpeedBlurFilterGen {
  virtual void initResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
  void FUN_006e8c70(i32 width, i32 height);

  char pad0c[0x18 - 0xc];
  Unk6f87a0Cam *cam; // 0x18
  u32 reg;           // 0x1c
};

struct NuMotionAccumFilterGen : NuPostFilterGen {
  virtual void initResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();

  nueffecttex_s *accumulation_texture; // 0x0c
};

struct NuMotionAccumFilter : NuMotionAccumFilterGen {
  virtual void initResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void render();

  u8 pad10[0xac - 0x10];
  nueffecttex_s *texture; // 0xac
};

struct NuProcessColourFilterGen : NuPostFilterGen {
  NuProcessColourFilterGen();
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
};

struct NuProcessColourFilter : NuProcessColourFilterGen {
  NuProcessColourFilter();
  virtual void initResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
  void FUN_006e8cb0(i32 width, i32 height);

  f32 *data; // 0x0c
  char pad10[8];
  u32 reg; // 0x18
};

struct NuSSAOFilterGen : NuPostFilterGen {
  NuSSAOFilterGen();
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
};

struct NuSSAOFilter : NuSSAOFilterGen {
  NuSSAOFilter();
  virtual void initResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();

  i32 program2;                   // 0x0c
  struct Unk6f8bd0Params *params; // 0x10
  i32 sample_count;               // 0x14
  struct {
    f32 x, y, z, w;
  } samples[8]; // 0x18
};

struct NuEdgeAAFilterGen : NuPostFilterGen {
  virtual void initResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
};

struct NuEdgeAAFilter : NuEdgeAAFilterGen {
  virtual void initResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();

  PC_EFFECT_SURFACE attachment; // 0x0c
};
