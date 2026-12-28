// The post filters (saga NuPostFilterGen.h and its children). Vtables:
// NuPostFilterGen 0x8982bc, NuMotionAccumFilterGen 0x897cac,
// NuSpeedBlurFilterGen 0x897cd4, NuProcessColourFilterGen 0x897cfc,
// NuEdgeAAFilterGen 0x897d7c, NuSSAOFilterGen 0x897dc4,
// NuDeferredFilterGen 0x897e34.

#pragma once

#include "../nucore/common.h"
#include "../numath/numtx.h"
#include "../numath/nuvec4.h"

struct nueffecttex_s;
struct nushaderprogram_s;
struct IDirect3DVertexShader9;
struct IDirect3DPixelShader9;
struct UnkGraphicsRenderTexture;
struct UnkRenderTexFilter;
struct DeferredLight7082f0;
struct NU_POST_DOF_PARAMETERS; // nurndrlibscene.h

struct Unk006fe540Shaders {
  IDirect3DVertexShader9 *vertex;
  IDirect3DPixelShader9 *pixel;
};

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
  void releaseAllResources();

  bool enabled; // 0x04
  i32 program;  // 0x08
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

struct NuBloomParameters { // only the fields used
  u32 pad0[7];
  f32 iterations; // 0x1c
  f32 blend;      // 0x20
  f32 threshold;  // 0x24
};

struct NuMainFilterGen : NuPostFilterGen {
  void SetFilterEnabled(i32 filter, bool enable);
  void SetDofParameters(const NU_POST_DOF_PARAMETERS *parameters);
  void SetBloomParameters(NuBloomParameters *parameters);
  void SetMotion(const NUMTX *previous, const NUMTX *current, f32 scale,
                 f32 maximum, f32 falloff);
  void Unk_006fdda0(i32 a, f32 b, f32 c, i32 d);
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void reset();
  void preprocessBlurTextures(nueffecttex_s *color, UnkRenderTexFilter *normal);
  void preprocessDofMotionBlur(UnkGraphicsRenderTexture *depth);

  // 0x0c .. 0x18: the dof / motion blur shader variants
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
  NuBloomParameters *bloom;          // 0x7c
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

struct NuMotionAccumFilterGen : NuPostFilterGen {
  NuMotionAccumFilterGen();
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
  f32 FUN_007017a0(i32 *out);
  f32 *FUN_00701810();

  nueffecttex_s *accumulation_texture; // 0x0c
  i32 f10;                             // 0x10
  f32 blend;                           // 0x14
  f32 f18;                             // 0x18
  i32 frames;                          // 0x1c
  i32 mode;                            // 0x20
  i32 current_frame;                   // 0x24
  bool b28;                            // 0x28
  bool b29;                            // 0x29
};

struct NuSpeedBlurCam {
  char pad0[4];
  NUMTX view; // 0x04
  NUMTX proj; // 0x44
  char pad84[4];
  f32 scale; // 0x88
};

struct NuSpeedBlurFilterGen : NuPostFilterGen {
  NuSpeedBlurFilterGen();
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
  NUVEC4 computeBlurVec();

  u8 pad0c[0x14 - 0xc];
  nueffecttex_s *texture; // 0x14
  NuSpeedBlurCam *cam;    // 0x18
};

struct NuProcessColourFilterGen : NuPostFilterGen {
  NuProcessColourFilterGen();
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();

  const f32 *constants;   // 0x0c
  nueffecttex_s *texture; // 0x10
  bool b14;               // 0x14
};

struct NuEdgeAAFilterGen : NuPostFilterGen {
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
};

struct NuSSAOFilterGen : NuPostFilterGen {
  NuSSAOFilterGen();
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
};

struct NuDeferredFilterGen : NuPostFilterGen {
  NuDeferredFilterGen();
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
  virtual void resetAll();
  virtual bool isEnabled();
  virtual void template_blurLuminanceMap(); // 9
  void FUN_007082f0(DeferredLight7082f0 *light, bool first,
                    nueffecttex_s *normal, nueffecttex_s *depth);

  nueffecttex_s *tex0c;    // 0x0c
  nueffecttex_s *i10;      // 0x10
  nueffecttex_s *i14;      // 0x14
  nueffecttex_s *tex18;    // 0x18
  u8 b1c;                  // 0x1c
  nueffecttex_s *tex20[2]; // 0x20
  nueffecttex_s *tex28[2]; // 0x28
  nueffecttex_s *tex30[2]; // 0x30
  i32 i38;                 // 0x38
  union {
    i32 i3c; // 0x3c, zeroed as an int in resetAll
    f32 f3c; // and as a float in the ctor
  };
  i32 i40;                     // 0x40
  i32 i44;                     // 0x44
  i32 dynamic_light_count;     // 0x48
  i32 i4c;                     // 0x4c
  i32 deferred_geometry_count; // 0x50
};

// Vtable 0x897c70, bodies in numainfilter_gen_unk.cpp.
struct Unk897c70Filter : NuPostFilterGen {
  Unk897c70Filter();
  virtual void initResources();
  virtual void destroyResources();
  virtual void reset();
  virtual void Unk24(i32 a);
};
