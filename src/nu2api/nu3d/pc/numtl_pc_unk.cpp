// nu2api/nu3d/pc: the PC half of numtl.cpp (file name unproven), 0x6ef910 to
// 0x6f0520.

#include "numtl_pc_unk.h"
#include "../../../batman/pcsettings_unk.h"
#include "../../nucore/common.h"
#include "../../nucore/nuapi_unk.h"
#include "../../nucore/nustub.h"
#include "../../nucore/nuthread.h"
#include "../../numath/nufloat.h"
#include "../../numath/numtx.h"
#include "../../numath/nutrig.h"
#include "../../numath/nutrig_unk.h"
#include "../../numath/nuvec.h"
#include "../../numath/nuvec4.h"
#include "../../numath/nuvec4_state.h"
#include "../nu3d_types.h"
#include "../nucamera.h"
#include "../nudisplaylist_unk.h"
#include "../nudynamiclight_unk.h"
#include "../numtl.h"
#include "../nurndrstat.h"
#include "../nutex.h"
#include "../shader_alloc_unk.h"
#include "cd3dcore_pc_unk.h"
#include "devicestatecache_unk.h"
#include "pc_types.h"
#include "pcdevice_pc_unk.h"
#include <float.h>
#include <stddef.h>
#include <string.h>

struct Unk00693010Shader;
void NuShaderManagerReleaseShader(Unk00693010Shader *shader);
char *Unk_006930b0(u32 index);
extern "C" void *NuShaderManagerRetrieveShader(const void *desc,
                                               const void *material);
extern "C" void *NuShaderManagerRetrieveShaderVariant(const void *desc,
                                                      const void *material,
                                                      i32 variant);
i32 FUN_007a46d0(i32 a, i32 b);

struct MtlShaderFlags1f0 {
  u32 lo : 11;
  u32 tex_units : 3;
  u32 mid : 4;
  u32 is_2d : 1;
  u32 hi : 13;
};

// The fields of the material that NuMtlUpdatePS reads.
struct MtlUpdateView {
  char pad00[0x3c];
  i32 f3c;
  u32 flags40;
  u32 flags44;
  char pad48[0x74 - 0x48];
  i16 tex_id;
  char pad76[0x15c - 0x76];
  u8 b15c;
  char pad15d[0x1f0 - 0x15d];
  MtlShaderFlags1f0 flags1f0;
  i16 shader_id;
  i16 shader_variant_id;
  char pad1f8[0x270 - 0x1f8];
  u32 flags270;
  char pad274[0x2bc - 0x274];
  i32 f2bc;
};

// FUNCTION: LEGOBATMAN 0x006ef910
extern "C" void NuMtlUpdatePS(NUMTL *material) {
  MtlUpdateView *mtl = (MtlUpdateView *)material;
  if (mtl->tex_id > 0) {
    if (mtl->b15c <= 0) {
      mtl->b15c = 1;
    }
    if (mtl->flags1f0.tex_units <= 0) {
      mtl->flags1f0.tex_units = 1;
    }
  }
  if ((mtl->flags44 & 0x800000) && mtl->f3c == 0) {
    mtl->flags1f0.is_2d = 1;
  }
  if (mtl->shader_id > 0) {
    NuShaderManagerReleaseShader(
        (Unk00693010Shader *)Unk_006930b0(mtl->shader_id));
  }
  if (mtl->shader_variant_id > 0) {
    NuShaderManagerReleaseShader(
        (Unk00693010Shader *)Unk_006930b0(mtl->shader_variant_id));
  }
  if (mtl->flags270 & 0x2000) {
    mtl->flags40 &= 0xffff3fff;
  }
  if ((mtl->flags44 & 0x800000) && mtl->f3c == 0) {
    mtl->shader_id =
        *(i16 *)NuShaderManagerRetrieveShader((char *)mtl + 0xb4, mtl);
  } else {
    i16 *a = (i16 *)NuShaderManagerRetrieveShaderVariant(
        (char *)mtl + 0xb4, mtl, (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052bac0());
    i16 *b = (i16 *)NuShaderManagerRetrieveShaderVariant(
        (char *)mtl + 0xb4, mtl, (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052bae0());
    mtl->shader_id = *a;
    mtl->shader_variant_id = *b;
  }
  mtl->f2bc = FUN_007a46d0(*(i32 *)&mtl->flags1f0, 0);
}

void NuMtlAnimateShaderMtlTextures(f32 frame_time);

void NuDisplayListAnimateMtls(f32 frame_time);

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006efa40
void NuMtlSetUVOffsetPS(NUMTL *mtl, u32 layer, f32 u, f32 v) {
  mtl->shader.animation_offsets[layer][0] = u;
  mtl->shader.animation_offsets[layer][1] = v;
}

// GLOBAL: LEGOBATMAN 0x029de340
extern f32 FrameShaderMaterialAnimationTime;
// GLOBAL: LEGOBATMAN 0x009a21c0
extern i32 FrameShaderMaterialFirstCall;
// FUNCTION: LEGOBATMAN 0x006efa60
void NuMtlSetShaderDesc(MtlColourView *mtl, MtlShaderDescBlob *src) {
  mtl->desc = *src;
  f64 k = 255.0;
  f64 r = mtl->desc.diffuse_colours[0] & 0xff;
  f64 g = (mtl->desc.diffuse_colours[0] >> 8) & 0xff;
  f64 b = (mtl->desc.diffuse_colours[0] >> 16) & 0xff;
  mtl->r = (f32)(r / k);
  mtl->g = (f32)(g / k);
  mtl->b = (f32)(b / k);
}

// FUNCTION: LEGOBATMAN 0x006efac0
void NuMtlAnimateShaderMtlTextures(f32 frame_time) {
  i32 i;
  FrameShaderMaterialAnimationTime += frame_time;
  if (FrameShaderMaterialFirstCall != 0) {
    for (i = 0; i < PCDisplaySceneList.count; ++i) {
      UnkAnimDisplay *scene = (UnkAnimDisplay *)PCDisplaySceneList.scenes[i];
      if (scene->gscene->shader_texture_animation_enabled != 0) {
        i32 j;
        for (j = 0; j < scene->material_count; ++j) {
          UnkAnimMtl *material = scene->display_materials[j];
          i32 layer;
          for (layer = 0; layer < 4; ++layer) {
            material->animation_offsets[layer][0] = 0.0f;
            material->animation_offsets[layer][1] = 0.0f;
          }
        }
      }
    }
    FrameShaderMaterialFirstCall = 0;
  }
}

extern f32 FrameMaterialAnimationSpeed;

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006efb50
void NuMtlAnimate(f32 frame_time) {
  NuDisplayListAnimateMtls(frame_time * FrameMaterialAnimationSpeed);
  NuMtlAnimateShaderMtlTextures(frame_time);
}

struct PS {
  u32 d[9];
};
struct MtlView {
  union {
    u16 flags;
    struct {
      i16 in_use : 1;
      i16 flag_02 : 1;
      i16 flag_04 : 1;
      i16 flag_08 : 1;
      i16 sort_layer : 8;
    };
  };
  u16 unknown_002;
  PS print_stream;
  u32 r28, r2c;
  MtlView *next;
  u32 r34, r38;
  void *display_list;
  char pad[0x2c4 - 0x40];
};

struct Unk006efb80Obj {
  char pad0[0x3c];
  i32 f3c;
  u32 f40;
  char pad44[0x74 - 0x44];
  i16 f74;
  char pad76[0x80 - 0x76];
  f32 f80;
  f32 f84;
  f32 f88;
  f32 f8c;
  char pad90[0x99 - 0x90];
  u8 f99;
  char pad9a[0xb8 - 0x9a];
  i32 fb8;
  i32 fbc;
  i32 fc0;
  char padc4[0xe8 - 0xc4];
  i32 fe8;
  char padec[0x1f0 - 0xec];
  u32 f1f0;
  i16 f1f4;
  char pad1f6[0x268 - 0x1f6];
  u32 f268;
  u32 f26c;
  u32 f270;
  char pad274[0x2bc - 0x274];
  i32 f2bc;
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006efb80
i32 Unk006efb80Obj::Get() {
  if (f74 != 0)
    return f74;
  return fb8;
}

extern u8 PCDeviceStateCacheEnabled;
// GLOBAL: LEGOBATMAN 0x009a21c4
extern u32 g_unk009a21c4[4];
struct nuvec4_s;
extern nuvec4_s g_rndr_b109c0;
extern i32 g_unk029dcd9c;
extern f32 g_unk009a195c;

#define UPLOAD_MTX_6F5E60()                                                    \
  do {                                                                         \
    f32 a[16];                                                                 \
    NuMtxTranspose((numtx_s *)a, (numtx_s *)&g_unk00b08080);                   \
    PCDeviceSetVertexShaderConstantsF(0, a, 4);                                \
    NuMtxTranspose((numtx_s *)a, (numtx_s *)&g_unk00b109d0);                   \
    PCDeviceSetVertexShaderConstantsF(0xc, a, 4);                              \
    PCDeviceSetVertexShaderConstantsF(0x30, ShaderUniformRecords[68].values,   \
                                      1);                                      \
  } while (0)

#define Unk6f5e60Res(id)                                                       \
  (((Unk6f5e60Tex *)NuTextureGetDimensions(id))->resource)

struct Unk006f6410Obj {
  char pad0[0x3c];
  i32 f3c;
  u32 f40;
  char pad44[0x1f0 - 0x44];
  u32 f1f0;
  i16 f1f4;
  i16 f1f6;
  char pad1f8[0x270 - 0x1f8];
  u32 f270;
  char pad274[0x2bc - 0x274];
  i32 f2bc;
};

// GLOBAL: LEGOBATMAN 0x029dcd88
extern i32 g_unk029dcd88;

// GLOBAL: LEGOBATMAN 0x029dcd5c
extern i32 g_unk029dcd5c;

// GLOBAL: LEGOBATMAN 0x029dcd58
extern i32 g_unk029dcd58;

typedef struct ShaderUniformRecord { // size 0x5c
  const char *vertex_name;           // 0x00
  const char *fragment_name;         // 0x04
  i32 value_count;                   // 0x08
  i32 register_count;                // 0x0c
  i32 stage_mask;                    // 0x10
  i32 register_index;                // 0x14
  i32 binding_scope;                 // 0x18
  f32 values[16];                    // 0x1c
} ShaderUniformRecord;

// GLOBAL: LEGOBATMAN 0x0099af10
extern ShaderUniformRecord ShaderUniformRecords[118];

struct Unk6f5e60Tex {
  char pad0[0x7c];
  void *resource;
};

// GLOBAL: LEGOBATMAN 0x029dcd94
extern i32 g_unk029dcd94;

// GLOBAL: LEGOBATMAN 0x029dcd8c
extern i32 g_unk029dcd8c;

// GLOBAL: LEGOBATMAN 0x029dcd60
extern i32 g_unk029dcd60;

// GLOBAL: LEGOBATMAN 0x029dcd64
extern i32 g_unk029dcd64;

// GLOBAL: LEGOBATMAN 0x029dcd74
extern i32 g_unk029dcd74;

// GLOBAL: LEGOBATMAN 0x029dcd78
extern i32 g_unk029dcd78;

// GLOBAL: LEGOBATMAN 0x029dcd90
extern i32 g_unk029dcd90;

// GLOBAL: LEGOBATMAN 0x029dcd68
extern i32 g_unk029dcd68;

// GLOBAL: LEGOBATMAN 0x029dcd6c
extern i32 g_unk029dcd6c;

// GLOBAL: LEGOBATMAN 0x009a1e20
extern f32 g_unk009a1e20[4];

struct Unk006efcf0Obj {
  u8 pad0[0x40];
  u8 f40; // 0x40
  u8 pad41[0x9c - 0x41];
  u32 f9c; // 0x9c
  u8 pada0[0x130 - 0xa0];
  f32 f130; // 0x130
  u8 pad134[0x1b4 - 0x134];
  f32 f1b4; // 0x1b4
  u8 pad1b8[0x1f4 - 0x1b8];
  i16 f1f4; // 0x1f4
  u8 pad1f6[0x26e - 0x1f6];
  u8 f26e; // 0x26e
  u8 pad26f;
  u32 f270; // 0x270
};

void FUN_006efcf0(struct Unk006efcf0Obj *obj);

// FUNCTION: LEGOBATMAN 0x006f5e60
void FUN_006f5e60(Unk006efb80Obj *o) {
  char *p = Unk_006930b0(o->f1f4);
  (*(void **)&g_rndr_mat_b1ba7c) = o;
  PcDisplaySetHandlerMaterial((i32)o);
  (*(i32 *)&g_rndr_tex_state_last) = -1;
  g_unk009a1960 = -1;
  bool generic = false;
  bool tail_tex = true;
  if (o->f1f0 & 0x100000) {
    NuShaderManagerBindShader(0);
    PCDeviceSetVertexDeclaration((void *)g_unk029dcd88);
    void *sh = (void *)g_unk029dcd5c;
    if (o->f99 != 0x97) {
      sh = (void *)g_unk029dcd58;
    }
    FUN_006e7020((void **)sh);
    if (g_PCSettings.use_hires == 0 ||
        PCDeviceHardwareVertexProcessingPC != 4) {
      UPLOAD_MTX_6F5E60();
    }
    PCDeviceSetPixelShaderConstantsF(0, ShaderUniformRecords[67].values, 1);
    if (o->f99 == 0x97) {
      if (g_unk029dcc08) {
        ((u32 *)g_unk029dcc08)[0x30 / 4] = nuapi.frame_count;
      }
      FUN_006ea4b0((struct Unk006ea520Obj *)g_unk029dcc08);
      if (g_unk029dcc08) {
        PCDeviceSetTexture(0, *(void **)g_unk029dcc08);
      } else {
        PCDeviceSetTexture(0, 0);
      }
      PCDeviceSetSamplerState(0, 1, 3);
      PCDeviceSetSamplerState(0, 2, 3);
      PCDeviceSetSamplerState(0, 7, 0);
      PCDeviceSetTexture(1, Unk6f5e60Res(g_unk029dcd94));
    } else {
      i32 id = o->f74 ? (i32)o->f74 : o->fb8;
      if (id) {
        PCDeviceSetTexture(0, Unk6f5e60Res(o->f74 ? (i32)o->f74 : o->fb8));
      }
    }
  } else if (o->f1f0 & 0x200000) {
    FUN_006e5480(p, (Unk006f6410Obj *)o);
    NuShaderManagerBindShader(0);
    PCDeviceSetVertexShader(0);
    PCDeviceSetPixelShader(0);
    g_nutex_029dcbec = 0;
    g_nutex_029dcbf0 = 0;
    PCDeviceSetVertexDeclaration((void *)g_unk029dcd8c);
    void *sh = ((Unk6f3d80Tex *)g_d3dCoreGrab.textures[1]) && (o->f268 & 0xf)
                   ? (void *)g_unk029dcd60
                   : (void *)g_unk029dcd64;
    FUN_006e7020((void **)sh);
    if (PCDeviceHardwareVertexProcessingPC != 4) {
      UPLOAD_MTX_6F5E60();
    }
    PCDeviceSetPixelShaderConstantsF(0, ShaderUniformRecords[67].values, 1);
    i32 id = o->f74 ? (i32)o->f74 : o->fb8;
    if (id) {
      PCDeviceSetTexture(0, Unk6f5e60Res(o->f74 ? (i32)o->f74 : o->fb8));
    }
  } else if (o->f270 & 0x2000) {
    PCDeviceSetVertexDeclaration((void *)o->f2bc);
    if (PCDeviceHardwareVertexProcessingPC != 4) {
      FUN_006e7280((numtx_s *)&g_unk00b109d0,
                   (numtx_s *)(((char *)&g_unk029965b0)));
      PCDeviceSetVertexShaderConstantsF(0x10, ShaderUniformRecords[17].values,
                                        4);
    }
    NuShaderManagerBindShader(0);
    FUN_006e7020((void **)g_unk029dcd74);
  } else if (o->f99 == 0xab) {
    NuShaderManagerBindShader(0);
    g_unk029dcbec = 0;
    g_nutex_029dcbf0 = 0;
    FUN_006e7020((void **)g_unk029dcd78);
    PCDeviceSetVertexDeclaration((void *)g_unk029dcd90);
    f32 c[4];
    c[0] = o->f80;
    c[1] = o->f84;
    c[2] = o->f88;
    c[3] = o->f8c;
    PCDeviceSetVertexShaderConstantsF(0x5f, c, 1);
    i32 id = o->f74 ? (i32)o->f74 : o->fb8;
    if (id) {
      PCDeviceSetTexture(0, Unk6f5e60Res(o->Get()));
    }
    if (NuTextureGetDimensions(o->fe8)) {
      PCDeviceSetTexture(1, Unk6f5e60Res(o->fe8));
    }
  } else if (o->f3c != 0) {
    PCDeviceSetVertexDeclaration((void *)o->f2bc);
    if (o->f99 == 0xa8) {
      NuShaderManagerBindShader(0);
      FUN_006e7020((void **)g_unk029dcd68);
      if (PCDeviceHardwareVertexProcessingPC != 4) {
        FUN_006e7280((numtx_s *)&g_unk00b109d0,
                     (numtx_s *)(((char *)&g_unk029965b0)));
        PCDeviceSetVertexShaderConstantsF(0x10, ShaderUniformRecords[17].values,
                                          4);
      }
    } else {
      generic = true;
    }
  } else {
    PCDeviceSetVertexDeclaration((void *)o->f2bc);
    if (o->f99 == 0xa8) {
      NuShaderManagerBindShader(0);
      FUN_006e7020((void **)g_unk029dcd6c);
    } else {
      generic = true;
    }
  }
  if (generic) {
    NuShaderManagerBindShader((struct ShaderPair *)p);
    FUN_006e5480(p, (Unk006f6410Obj *)o);
  }
  if (o->f99 == 0xa8) {
    PCDeviceSetTexture(0, Unk6f5e60Res(o->fb8));
    if (PCDeviceHardwareVertexProcessingPC >= 4) {
      PCDeviceSetTexture(1, Unk6f5e60Res(o->fbc));
      PCDeviceSetTexture(2, Unk6f5e60Res(o->fc0));
    }
  }
  if ((o->f26c & 0x1000) > 0u) {
    if (PCDeviceHardwareVertexProcessingPC >= 4) {
      FUN_00692d10(0x75, ((char *)dat_00b10a18[2]));
    }
  } else {
    if (PCDeviceHardwareVertexProcessingPC >= 4) {
      FUN_00692d10(0x23, ((char *)dat_00b10a18[0]));
    } else {
      FUN_00692d10(3, ((char *)dat_00b10a18[0]));
      FUN_00692d10(4, (char *)(dat_00b10a18[0] + 4));
      FUN_00692d10(5, (char *)(dat_00b10a18[0] + 8));
      FUN_00692d10(6, dat_00b10a18[1]);
      FUN_00692d10(7, (char *)(dat_00b10a18[1] + 4));
      FUN_00692d10(8, (char *)(dat_00b10a18[1] + 8));
    }
    char *sel = NuTexAnm_GetUnk009a6ea4() ? ((char *)dat_00b10a18[2])
                                          : ((char *)dat_00b10a18[0]);
    if (PCDeviceHardwareVertexProcessingPC >= 4) {
      FUN_00692d10(0x75, sel);
    }
  }
  g_unk029dcd9c = 0;
  FUN_00692d10(0x49, (char *)g_unk009a1e20);
  Unk_006e5e10((o->f40 & 0xf) == 2);
  FUN_006efba0((struct Unk006efba0Mtl *)o);
  FUN_006efcf0((struct Unk006efcf0Obj *)o);
}

// FUNCTION: LEGOBATMAN 0x006f6410
void FUN_006f6410(Unk006f6410Obj *o) {
  char *p = Unk_006930b0(o->f1f6);
  if (p == NULL) {
    return;
  }
  PcDisplaySetHandlerMaterial((i32)o);
  if ((o->f1f0 & 0x300000) == 0 && o->f3c != 0) {
    FUN_006e5480(p, o);
    NuShaderManagerBindShader((struct ShaderPair *)p);
    PCDeviceSetVertexDeclaration((void *)o->f2bc);
  }
  u32 m = o->f40 & 0xc000;
  if (m == 0x4000) {
    o->f40 = (o->f40 & 0xffff7fff) | 0x4000;
  }
  FUN_006efba0((struct Unk006efba0Mtl *)o);
  FUN_006e5bb0(0, 0);
  u32 a = (o->f270 & 0x400000) ? 0xff : 0;
  PCDeviceSetRenderState(0x34, 1);
  PCDeviceSetRenderState(0xb9, 0);
  PCDeviceSetRenderState(0x38, 8);
  PCDeviceSetRenderState(0x37, 3);
  PCDeviceSetRenderState(0x35, 1);
  PCDeviceSetRenderState(0x36, 1);
  PCDeviceSetRenderState(0x39, a);
  PCDeviceSetRenderState(0x3a, -1);
  PCDeviceSetRenderState(0x3b, -1);
}

#define SET_FOG_COLOUR(colour_)                                                \
  do {                                                                         \
    g_unk029965ac = (colour_) & 0xffffff;                                      \
    PCDeviceSetRenderState(0x22, (colour_));                                   \
    g_unk029dccb8 = 0;                                                         \
  } while (0)

#define SET_FOG_DENSITY(density_)                                              \
  do {                                                                         \
    f32 set_fog_density_density = (density_);                                  \
    PCDeviceSetRenderState(0x26, *(u32 *)&set_fog_density_density);            \
  } while (0)

#define SET_FOG_RANGE(start_, end_)                                            \
  do {                                                                         \
    f32 set_fog_range_start = (start_);                                        \
    f32 set_fog_range_end = (end_);                                            \
    PCDeviceSetRenderState(0x24, *(u32 *)&set_fog_range_start);                \
    PCDeviceSetRenderState(0x25, *(u32 *)&set_fog_range_end);                  \
  } while (0)

// GLOBAL: LEGOBATMAN 0x029dcda4
extern f32 g_unk029dcda4;

// GLOBAL: LEGOBATMAN 0x029dcda8
extern f32 g_unk029dcda8;

// GLOBAL: LEGOBATMAN 0x029dcdb0
extern u32 g_unk029dcdb0;

// GLOBAL: LEGOBATMAN 0x029dcdd4
extern u32 g_unk029dcdd4;

// GLOBAL: LEGOBATMAN 0x029dcdac
extern u32 g_unk029dcdac;

// GLOBAL: LEGOBATMAN 0x009a1e50
extern f32 g_unk009a1e50;

// FUNCTION: LEGOBATMAN 0x006f6530
void NuRndrSetFog(f32 near_distance, f32 far_distance, u32 colour, u32 alpha,
                  i32 mode) {
  g_unk029dcda4 = near_distance;
  g_unk029dcda8 = far_distance;
  g_unk029dcdb0 = alpha << 24;
  g_unk029dcdd4 = (mode >> 24) & 0xff;
  g_unk029dcdac = ((colour >> 16) & 0xff) + ((colour & 0xff) << 16) +
                  (colour & 0xff000000) + (colour & 0xff00);
  if (near_distance != far_distance && colour >> 24 > 2) {
    PCFogSetMode(1, 1);
    SET_FOG_COLOUR(g_unk029dcdac);
    SET_FOG_RANGE(g_unk029dcda4, g_unk029dcda8);
    SET_FOG_DENSITY(g_unk009a1e50);
  } else {
    PCFogSetMode(0, 0);
  }
}

// GLOBAL: LEGOBATMAN 0x029dcdbc
extern i32 g_unk029dcdbc;

// GLOBAL: LEGOBATMAN 0x009a1e5c
extern i32 g_unk009a1e5c;

struct Unk006f6660Entry {
  char pad0[0x94];
  i32 a;
  i32 b;
};

extern Unk006f6660Entry g_unk00b1ba88[8];
// GLOBAL: LEGOBATMAN 0x009a1e60
extern i32 g_unk009a1e60;

// GLOBAL: LEGOBATMAN 0x009a1e64
extern i32 g_unk009a1e64;

// GLOBAL: LEGOBATMAN 0x029dcdb8
extern i32 g_unk029dcdb8;

void Unk_006f02f0(void);

// FUNCTION: LEGOBATMAN 0x006f6660
void FUN_006f6660(void) {
  i32 i;
  Unk_006f02f0();
  g_unk009a1e5c = 8;
  memset(g_unk00b1ba88, 0, sizeof(g_unk00b1ba88));
  for (i = 0; i < 8; ++i) {
    g_unk00b1ba88[i].b = i - 1;
    g_unk00b1ba88[i].a = i + 1;
  }
  g_unk00b1ba88[7].a = -1;
  g_unk009a1e60 = 0;
  g_unk009a1e64 = -1;
  g_unk029dcdb8 = 1;
}

// FUNCTION: LEGOBATMAN 0x006efba0
void FUN_006efba0(Unk006efba0Mtl *m) {
  SetDepthMode((m->attribs >> 14) & 3);
  if (m->f1f0 & 0x100000) {
    PCDeviceSetRenderState(0xf, 1);
    PCDeviceSetRenderState(0x18, 2);
    PCDeviceSetRenderState(0x19, 5);
  } else {
    switch ((m->attribs >> 20) & 7) {
    case 5: {
      PCDeviceSetRenderState(0xf, 1);
      u32 a = ((m->attribs >> 23) & 0xff) * 2;
      if (a >= 0xff) {
        a = 0xff;
      }
      PCDeviceSetRenderState(0x18, a);
      PCDeviceSetRenderState(0x19, 7);
      break;
    }
    case 0:
    case 1:
      PCDeviceSetRenderState(0xf, 0);
      break;
    default:
      PCDeviceSetRenderState(0xf, 1);
      PCDeviceSetRenderState(0x18, 0);
      PCDeviceSetRenderState(0x19, 5);
      break;
    }
  }
  u32 flags = m->attribs;
  FUN_006e5bb0(flags & 0xf, (flags >> 23) & 0xff);
  switch ((m->attribs >> 12) & 3) {
  case 2:
    PCDeviceSetRenderState(0x16, 1);
    break;
  case 1:
    if (g_unk029dcd9c != 0) {
      PCDeviceSetRenderState(0x16, 3);
    } else {
      PCDeviceSetRenderState(0x16, 2);
    }
    break;
  case 0:
    if (g_unk029dcd9c != 0) {
      PCDeviceSetRenderState(0x16, 2);
    } else {
      PCDeviceSetRenderState(0x16, 3);
    }
    break;
  }
  PcDisplaySetTint((NUVEC4 *)g_unk009a21c4);
  g_unk009a195c = -1.0f;
}

struct Unk006efcf0Mtl {
  u8 pad[0x5ac];
  i32 b0 : 1;
  i32 b1 : 1;
  i32 b2 : 1;
  i32 b3 : 1;
  i32 b4 : 1;
  i32 b5 : 1;
};

// FUNCTION: LEGOBATMAN 0x006efcf0
void FUN_006efcf0(Unk006efcf0Obj *obj) {
  Unk006efcf0Mtl *mtl = (Unk006efcf0Mtl *)Unk_006930b0(obj->f1f4);
  char a = (obj->f9c & 0xffffff) != 0;

  if ((obj->f270 & 0x2000) != 0) {
    (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052bb00(1, 1, 0);
    (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052bb00(1, 1, 1);
    (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052bb00(1, 1, 3);
    (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052bb00(1, 1, 4);
  } else if ((obj->f40 & 0xf) == 0) {
    (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052bb00(a, 0, 0);
    (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052bb00(!mtl->b1, 0, 1);
    (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052bb00(!mtl->b3, !mtl->b3, 3);
    (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052bb00(mtl->b5 != 0, mtl->b5 != 0, 4);
  } else if ((obj->f26e & 1) != 0) {
    (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052bb00(a, 1, 0);
    (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052bb00(1, 0, 1);
    (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052bb00(1, 1, 3);
    (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052bb00(1, 1, 4);
  } else {
    (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052bb00(a, 1, 0);
    (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052bb00(!mtl->b1, 0, 1);
    (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052bb00(!mtl->b3, 1, 3);
    (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052bb00(mtl->b5 != 0, 1, 4);
  }
  if (g_PCSettings.use_hires != 0) {
    u32 f = obj->f270;
    if ((f & 0x100000) != 0) {
      PCDeviceSetRenderState(0x34, 0);
      return;
    }
    i32 v = (i32)(obj->f130 / 100.0 * 15.0 + 0.5);
    u32 lvl = 0;
    if (v > 0xf) {
      v = 0xf;
    }
    lvl |= v;
    if (obj->f1b4 > 0.0f) {
      if (obj->f1b4 > 0.6666667f) {
        lvl |= 0x30;
      } else if (obj->f1b4 > 1.0f / 3.0f) {
        lvl |= 0x20;
      } else {
        lvl |= 0x10;
      }
    }
    u32 y = (f >> 0x16) & 1;
    if (y != 0) {
      lvl |= 0x40;
    }
    if ((f & 0x100) != 0) {
      lvl |= 0x80;
    }
    if ((obj->f40 & 0xf) != 0 && y == 0) {
      PCDeviceSetRenderState(0x34, 0);
      return;
    }
    PCDeviceSetRenderState(0x34, 1);
    PCDeviceSetRenderState(0xb9, 0);
    PCDeviceSetRenderState(0x38, 8);
    PCDeviceSetRenderState(0x37, 3);
    PCDeviceSetRenderState(0x35, 1);
    PCDeviceSetRenderState(0x36, 1);
    PCDeviceSetRenderState(0x39, lvl);
    PCDeviceSetRenderState(0x3a, -1);
    PCDeviceSetRenderState(0x3b, -1);
  } else {
    PCDeviceSetRenderState(0x34, 0);
    if ((obj->f270 & 0x100) != 0) {
      (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052bb00(0, 0, 0);
    } else {
      (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052bb00(0, 1, 0);
    }
  }
}

struct Unk006effa0Dev {
  char pad0[0x40];
  u32 f40; // 0x40
  char pad44[0x270 - 0x44];
  u32 f270; // 0x270
};
// GLOBAL: LEGOBATMAN 0x029dcbf4
extern Unk006effa0Dev *g_rndr_29dcbf4;
// GLOBAL: LEGOBATMAN 0x009a1e30
extern f32 g_unk009a1e30[4];

// FUNCTION: LEGOBATMAN 0x006effa0
void FUN_006effa0(i32 *p) {
  g_unk029dcd9c = *p;
  Unk006effa0Dev *dev = g_rndr_29dcbf4;
  if (dev != NULL) {
    switch ((dev->f40 >> 12) & 3) {
    case 0:
      if (g_unk029dcd9c) {
        PCDeviceSetRenderState(0x16, 2);
      } else {
        PCDeviceSetRenderState(0x16, 3);
      }
      break;
    case 1:
      if (!g_unk029dcd9c) {
        PCDeviceSetRenderState(0x16, 2);
      } else {
        PCDeviceSetRenderState(0x16, 3);
      }
      break;
    }
    if (g_PCSettings.use_hires && !g_unk029dcd9c && !(dev->f270 & 0x100000) &&
        (!(dev->f40 & 0xf) || (dev->f270 & 0x400000))) {
      PCDeviceSetRenderState(0x34, 1);
    } else {
      PCDeviceSetRenderState(0x34, 0);
    }
    FUN_00692d10(0x49,
                 (char *)(g_unk029dcd9c == 1 ? g_unk009a1e30 : g_unk009a1e20));
  }
}

// FUNCTION: LEGOBATMAN 0x006f0050
void fun_00601630(MtlView *material, MtlView *source) {
  u16 in_use = material->in_use;
  u16 flag_02 = material->flag_02;
  u16 flag_04 = material->flag_04;
  u16 flag_08 = material->flag_08;
  u16 sort_layer = material->sort_layer;
  u16 unknown_002 = material->unknown_002;
  PS print_stream = material->print_stream;
  u32 r28 = material->r28;
  u32 r2c = material->r2c;
  MtlView *next = material->next;
  u32 r34 = material->r34;
  u32 r38 = material->r38;
  void *display_list = material->display_list;
  *material = *source;
  material->in_use = in_use;
  material->flag_02 = flag_02;
  material->flag_04 = flag_04;
  material->flag_08 = flag_08;
  material->sort_layer = sort_layer;
  material->unknown_002 = unknown_002;
  material->print_stream = print_stream;
  material->r28 = r28;
  material->r2c = r2c;
  material->next = next;
  material->r34 = r34;
  material->r38 = r38;
  material->display_list = display_list;
}

// FUNCTION: LEGOBATMAN 0x006f0190
void Unk_006f0190(void) {}

// FUNCTION: LEGOBATMAN 0x006f01a0
void Unk_006f01a0(void) {}

// FUNCTION: LEGOBATMAN 0x006f01b0
void Unk_006f01b0(void) {}

// FUNCTION: LEGOBATMAN 0x006f01c0
void Unk_006f01c0(void) {}

// FUNCTION: LEGOBATMAN 0x006f01d0
void Unk_006f01d0(void) {}

// FUNCTION: LEGOBATMAN 0x006f01e0
void Unk_006f01e0(struct QfMtl *mtl, i32 plane) {}

// FUNCTION: LEGOBATMAN 0x006f01f0
void Unk_006f01f0(void) {}

// FUNCTION: LEGOBATMAN 0x006f0200
void Unk_006f0200(void) {}

// FUNCTION: LEGOBATMAN 0x006f0210
void Unk_006f0210(void) {}

// FUNCTION: LEGOBATMAN 0x006f0220
void FUN_006f0220(f32 a, f32 b, i32 c, i32 d, i32 e, i32 f, f32 g, f32 h,
                  f32 i) {
  FUN_006eb420(1);
  NuRndrStateSetFogState(a, b, c, g, h, i);
}

struct StartupMtl {
  char pad0[0x40];
  u32 word;
  u32 word2;
  char pad48[0x54 - 0x48];
  f32 diffuse_r, diffuse_g, diffuse_b;
  char pad60[0x70 - 0x60];
  f32 opacity;
  u16 tex_id;
  u16 sort_priority;
};
__declspec(noinline) NUMTL *NuMtlCreate(i32 count);
__declspec(noinline) void NuMtlUpdate(NUMTL *mtl);
StartupMtl *PCStartupMaterial1;
StartupMtl *PCStartupMaterial2;

// FUNCTION: LEGOBATMAN 0x006f02a0
void Unk_006f02a0(void) {}

// FUNCTION: LEGOBATMAN 0x006f02b0
void Unk_006f02b0(void) {}

// FUNCTION: LEGOBATMAN 0x006f02c0
void Unk_006f02c0(void) {}

// GLOBAL: LEGOBATMAN 0x00b097c0
extern f32 g_unk00b097c0;
// GLOBAL: LEGOBATMAN 0x02995e4c
extern f32 g_unk02995e4c;

// FUNCTION: LEGOBATMAN 0x006f02d0
void Unk_006f02d0(f32 a, f32 b) {
  g_unk00b097c0 = a;
  g_unk02995e4c = b;
}

// FUNCTION: LEGOBATMAN 0x006f02f0
void Unk_006f02f0(void) {
  g_unk029dcdbc = 0;
  g_unk029dcdb8 = 0;
}

// FUNCTION: LEGOBATMAN 0x006f0300
void NuRndrInitStartupMaterials(void) {
  PCStartupMaterial1 = (StartupMtl *)(StartupMtl *)NuMtlCreate(1);
  PCStartupMaterial1->diffuse_b = PCStartupMaterial1->diffuse_g =
      PCStartupMaterial1->diffuse_r = 1.0f;
  PCStartupMaterial1->word = (PCStartupMaterial1->word & ~0x1000u) | 0x2000u;
  PCStartupMaterial1->word = (PCStartupMaterial1->word & ~0x8000u) | 0x4000u;
  PCStartupMaterial1->opacity = 0.999f;
  PCStartupMaterial1->word = (PCStartupMaterial1->word & 0xfffffff1u) | 1u;
  PCStartupMaterial1->word2 = (PCStartupMaterial1->word2 & ~2u) | 1u;
  PCStartupMaterial1->word = (PCStartupMaterial1->word & ~0x200u) | 0x100u;
  PCStartupMaterial1->word = (PCStartupMaterial1->word & ~0x800u) | 0x400u;
  PCStartupMaterial1->word = (PCStartupMaterial1->word & ~0x10000u) | 0x20000u;
  PCStartupMaterial1->tex_id = 0;
  PCStartupMaterial1->sort_priority = 0x100;
  NuMtlUpdate((NUMTL *)PCStartupMaterial1);

  PCStartupMaterial2 = (StartupMtl *)(StartupMtl *)NuMtlCreate(1);
  PCStartupMaterial2->diffuse_b = PCStartupMaterial2->diffuse_g =
      PCStartupMaterial2->diffuse_r = 1.0f;
  PCStartupMaterial2->word = (PCStartupMaterial2->word & ~0x1000u) | 0x2000u;
  PCStartupMaterial2->word = (PCStartupMaterial2->word & ~0x8000u) | 0x4000u;
  PCStartupMaterial2->opacity = 0.999f;
  PCStartupMaterial2->word = (PCStartupMaterial2->word & 0xfffffff2u) | 2u;
  PCStartupMaterial2->word2 = (PCStartupMaterial2->word2 & ~2u) | 1u;
  PCStartupMaterial2->word = (PCStartupMaterial2->word & ~0x200u) | 0x100u;
  PCStartupMaterial2->word = (PCStartupMaterial2->word & ~0x800u) | 0x400u;
  PCStartupMaterial2->word = (PCStartupMaterial2->word & ~0x10000u) | 0x20000u;
  PCStartupMaterial2->tex_id = 0;
  PCStartupMaterial2->sort_priority = 0x100;
  NuMtlUpdate((NUMTL *)PCStartupMaterial2);
}

// FUNCTION: LEGOBATMAN 0x006f04e0
i32 Unk_006f04e0(void) { return 0; }

struct NUGSCN_s;
void NuGScnRndr(NUGSCN_s *scene);

// FUNCTION: LEGOBATMAN 0x006f04f0
void FUN_006f04f0(NUGSCN *scene) { NuGScnRndr((NUGSCN_s *)scene); }

// GLOBAL: LEGOBATMAN 0x029dcdd8
extern u8 *g_unk029dcdd8;
// GLOBAL: LEGOBATMAN 0x029dcddc
extern u8 *g_unk029dcddc;
// GLOBAL: LEGOBATMAN 0x029dcde0
extern u8 *g_unk029dcde0;
// GLOBAL: LEGOBATMAN 0x009a1e70
extern i32 g_unk009a1e70;
// Defined in numtl_unk.cpp: with the value in sight the unit's loops unroll.
extern const i32 g_unk00897c00;

struct Unk6f0520Buf;
struct Unk6f0520BufVtbl {
  void *pad0[11];
  i32(__stdcall *Lock)(Unk6f0520Buf *self, u32 offset, u32 size, void **data,
                       u32 flags);
  i32(__stdcall *Unlock)(Unk6f0520Buf *self);
};
struct Unk6f0520Buf {
  Unk6f0520BufVtbl *vtbl;
};
struct Unk6f0520Entry {
  u8 pad0[0x2c];
  u32 flags; // 0x2c
  u8 pad30[0x44 - 0x30];
  u32 size; // 0x44
};
struct Unk6f0520Scene {
  u8 pad0[4];
  u32 count;              // 0x04
  Unk6f0520Entry **items; // 0x08
};
struct Unk6f0520Hdr {
  i32 width;
  u32 words[4];
  u32 size; // 0x14
};

extern "C" void *NuMemAllocFn(int size, const char *file, int line);
extern i32 NuFileRead(i32 file, void *buf, i32 size);
extern void NudxFw_D3DBeginCriticalSection(void);
extern void NudxFw_D3DEndCriticalSection(void);
extern void Unk_006e40c0(void *a);
void FUN_006e6920(struct Unk6e6920Info *info, struct Unk6e6920Tex *tex,
                  u32 size, struct IDirect3DTexture9 **out);

// FUNCTION: LEGOBATMAN 0x006f0500
void Unk_006f0500(void) {}

// FUNCTION: LEGOBATMAN 0x006f0510
void Unk_006f0510(void) {}
// FUNCTION: LEGOBATMAN 0x006f0520
i32 FUN_006f0520(VARIPTR *cursor, VARIPTR end, i32 file, void *a4,
                 Unk6f0520Scene *scene) {
  i32 section_size;
  i32 bytes_read;
  u32 i;
  u8 *data;
  i32 total_size;
  section_size = 0;
  // Exact, but this spelling is a guess: the last error path (the index data
  // does not fit) jumps back to a block up here. Written in place like the
  // other six, the merged error tail ends up in the middle of the function
  // instead of at its end.
  if (false) {
  fail:
    Unk_006e40c0(a4);
    return -1;
  }
  if (g_unk029dcdd8 == 0) {
    g_unk029dcdd8 = (u8 *)NuMemAllocFn(
        g_unk009a1e70, SOURCE_DIR "\\nu2api\\nu3d\\pc\\nugscn_dlist.cpp", 0x49);
    g_unk029dcde0 = g_unk029dcdd8 + g_unk009a1e70;
  }
  g_unk029dcddc = g_unk029dcdd8;
  memset(&SceneVideoResourcesPC, 0, sizeof(SceneVideoResourcesPC));
  bytes_read = NuFileRead(file, &section_size, 4);
  if (scene != 0) {
    SceneVideoResourcesPC.texture_count = (u16)scene->count;
    SceneVideoResourcesPC.textures = (void **)g_unk029dcddc;
    g_unk029dcddc += scene->count * 4;
    memset(SceneVideoResourcesPC.textures, 0, scene->count * 4);
    for (i = 0; i != scene->count; i++) {
      Unk6f0520Entry *entry = scene->items[i];
      data = g_unk029dcddc;
      g_unk029dcddc += entry->size;
      bytes_read += NuFileRead(file, data, entry->size);
      if (entry->flags & 8) {
        SceneVideoResourcesPC.textures[i] = 0;
        NudxFw_D3DBeginCriticalSection();
        PCDeviceUnk005313f0((u32)data, entry->size,
                            (u32)&SceneVideoResourcesPC.textures[i]);
        NudxFw_D3DEndCriticalSection();
        i += 5;
      } else {
        SceneVideoResourcesPC.textures[i] = 0;
        FUN_006e6920(
            (struct Unk6e6920Info *)entry, (struct Unk6e6920Tex *)data,
            entry->size,
            (struct IDirect3DTexture9 **)&SceneVideoResourcesPC.textures[i]);
      }
      g_unk029dcddc -= entry->size;
    }
  } else {
    bytes_read += NuFileRead(file, &SceneVideoResourcesPC.texture_count, 2);
    SceneVideoResourcesPC.textures = (void **)g_unk029dcddc;
    g_unk029dcddc += SceneVideoResourcesPC.texture_count * 4;
    if (g_unk029dcddc >= g_unk029dcde0) {
      Unk_006e40c0(a4);
      return -1;
    }
    memset(SceneVideoResourcesPC.textures, 0,
           SceneVideoResourcesPC.texture_count * 4);
    for (i = 0; i != SceneVideoResourcesPC.texture_count; i++) {
      Unk6f0520Hdr hdr;
      bytes_read += NuFileRead(file, &hdr, 0x18);
      if (hdr.size == 0) {
        SceneVideoResourcesPC.textures[i] = 0;
        if (hdr.width < 0) {
          SceneVideoResourcesPC.textures[i + 1] = 0;
          SceneVideoResourcesPC.textures[i + 2] = 0;
          SceneVideoResourcesPC.textures[i + 3] = 0;
          SceneVideoResourcesPC.textures[i + 4] = 0;
          SceneVideoResourcesPC.textures[i + 5] = 0;
          i += 5;
        }
      } else if (hdr.width == 0) {
        Unk_006e40e0();
        SceneVideoResourcesPC.textures[i] = 0;
      } else {
        data = g_unk029dcddc;
        g_unk029dcddc += hdr.size;
        if (g_unk029dcddc >= g_unk029dcde0) {
          Unk_006e40c0(a4);
          return -1;
        }
        bytes_read += NuFileRead(file, data, hdr.size);
        if (hdr.width < 0) {
          hdr.width = -hdr.width;
          NudxFw_D3DBeginCriticalSection();
          PCDeviceUnk005313f0((u32)data, hdr.size,
                              (u32)&SceneVideoResourcesPC.textures[i]);
          NudxFw_D3DEndCriticalSection();
          SceneVideoResourcesPC.textures[i + 1] = 0;
          SceneVideoResourcesPC.textures[i + 2] = 0;
          SceneVideoResourcesPC.textures[i + 3] = 0;
          SceneVideoResourcesPC.textures[i + 4] = 0;
          SceneVideoResourcesPC.textures[i + 5] = 0;
          i += 5;
        } else {
          i32 skip = 0;
          if (g_PCSettings.texture_quality == 0)
            skip = 1;
          SceneVideoResourcesPC.textures[i] = 0;
          NudxFw_D3DBeginCriticalSection();
          PCDeviceCreateTextureFromMemoryEx(data, hdr.size, -3, -3, -1, 0, 0, 1,
                                            -1, ((skip & 0x1f) << 26) | 5, 0, 0,
                                            0,
                                            &SceneVideoResourcesPC.textures[i]);
          NudxFw_D3DEndCriticalSection();
          if (SceneVideoResourcesPC.textures[i] == 0) {
            Unk_006e40c0(a4);
            return -1;
          }
        }
        g_unk029dcddc -= hdr.size;
      }
    }
  }
  {
    void *locked = 0;
    bytes_read +=
        NuFileRead(file, &SceneVideoResourcesPC.vertex_buffer_count, 2);
    SceneVideoResourcesPC.vertex_buffers = (void **)g_unk029dcddc;
    g_unk029dcddc += SceneVideoResourcesPC.vertex_buffer_count * 4;
    if (g_unk029dcddc >= g_unk029dcde0) {
      Unk_006e40c0(a4);
      return -1;
    }
    for (i = 0; i != SceneVideoResourcesPC.vertex_buffer_count; i++) {
      u32 size = 0;
      bytes_read += NuFileRead(file, &size, 4);
      if (size == 0) {
        Unk_006e40e0();
        SceneVideoResourcesPC.vertex_buffers[i] = 0;
      } else {
        data = g_unk029dcddc;
        g_unk029dcddc += size;
        if (g_unk029dcddc >= g_unk029dcde0) {
          Unk_006e40c0(a4);
          return -1;
        }
        bytes_read += NuFileRead(file, data, size);
        NudxFw_D3DBeginCriticalSection();
        PCDeviceCreateVertexBuffer(size, 0, 0, 1,
                                   &SceneVideoResourcesPC.vertex_buffers[i]);
        ((Unk6f0520Buf *)SceneVideoResourcesPC.vertex_buffers[i])
            ->vtbl->Lock(
                (Unk6f0520Buf *)SceneVideoResourcesPC.vertex_buffers[i], 0, 0,
                &locked, 0);
        memcpy(locked, data, size);
        ((Unk6f0520Buf *)SceneVideoResourcesPC.vertex_buffers[i])
            ->vtbl->Unlock(
                (Unk6f0520Buf *)SceneVideoResourcesPC.vertex_buffers[i]);
        NudxFw_D3DEndCriticalSection();
        g_unk029dcddc -= size;
      }
    }
  }
  {
    void *locked = 0;
    bytes_read +=
        NuFileRead(file, &SceneVideoResourcesPC.index_buffer_count, 2);
    SceneVideoResourcesPC.index_buffers = (void **)g_unk029dcddc;
    g_unk029dcddc += SceneVideoResourcesPC.index_buffer_count * 4;
    if (g_unk029dcddc >= g_unk029dcde0) {
      Unk_006e40c0(a4);
      return -1;
    }
    for (i = 0; i != SceneVideoResourcesPC.index_buffer_count; i++) {
      u32 size = 0;
      bytes_read += NuFileRead(file, &size, 4);
      if (size == 0) {
        Unk_006e40e0();
        SceneVideoResourcesPC.index_buffers[i] = 0;
      } else {
        data = g_unk029dcddc;
        g_unk029dcddc += size;
        if (g_unk029dcddc >= g_unk029dcde0) {
          goto fail;
        }
        bytes_read += NuFileRead(file, data, size);
        NudxFw_D3DBeginCriticalSection();
        PCDeviceCreateIndexBuffer(size, 0, 0x65, 1,
                                  &SceneVideoResourcesPC.index_buffers[i], 0);
        ((Unk6f0520Buf *)SceneVideoResourcesPC.index_buffers[i])
            ->vtbl->Lock((Unk6f0520Buf *)SceneVideoResourcesPC.index_buffers[i],
                         0, 0, &locked, 0);
        memcpy(locked, data, size);
        ((Unk6f0520Buf *)SceneVideoResourcesPC.index_buffers[i])
            ->vtbl->Unlock(
                (Unk6f0520Buf *)SceneVideoResourcesPC.index_buffers[i]);
        NudxFw_D3DEndCriticalSection();
        g_unk029dcddc -= size;
      }
    }
  }
  total_size = section_size + 4;
  if (bytes_read < total_size) {
    for (i32 n = 0; n != total_size - bytes_read; n++) {
      u8 padding;
      NuFileRead(file, &padding, 1);
    }
  }
  return total_size;
}
