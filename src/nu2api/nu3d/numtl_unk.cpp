// nu2api/nu3d/numtl_unk.cpp: placed by tools/new.py; file name unproven.

#include "../../batman/pcsettings_unk.h"
#include "../nucore/common.h"
#include "../nucore/nuapi_unk.h"
#include "../nucore/nuthread.h"
#include "../numath/nufloat.h"
#include "../numath/nutrig.h"
#include "../numath/nutrig_unk.h"
#include "../numath/nuvec4_state.h"
#include "nu3d_types.h"
#include "nucamera.h"
#include "nudynamiclight_unk.h"
#include "nurndrstat.h"
#include "pc/pc_types.h"
#include "shader_alloc_unk.h"
#include <string.h>

#include "../numath/numtx.h"
#include "../numath/nuvec.h"
#include "../numath/nuvec4.h"
#include "nudisplaylist_unk.h"
#include "numtl.h"
#include "nutex.h"
#include "pc/devicestatecache_unk.h"
#include <float.h>
#include <stddef.h>

// GLOBAL: LEGOBATMAN 0x00897c08
i32 g_unk00897c08 = 1;
// GLOBAL: LEGOBATMAN 0x009a7280
int g_unk_009a7280 = 16777215;
// GLOBAL: LEGOBATMAN 0x009a7284
f32 FrameMaterialAnimationSpeed = 1.0f;
// GLOBAL: LEGOBATMAN 0x009a74a0
f32 PostShadowSymmetricCorners[8][4] = {
    {-1.0f, -1.0f, -1.0f, 1.0f}, {-1.0f, 1.0f, -1.0f, 1.0f},
    {1.0f, 1.0f, -1.0f, 1.0f},   {1.0f, -1.0f, -1.0f, 1.0f},
    {-1.0f, -1.0f, 1.0f, 1.0f},  {-1.0f, 1.0f, 1.0f, 1.0f},
    {1.0f, 1.0f, 1.0f, 1.0f},    {1.0f, -1.0f, 1.0f, 1.0f},
};
// GLOBAL: LEGOBATMAN 0x009a7520
f32 PostShadowPositiveCorners[8][4] = {
    {-1.0f, -1.0f, 0.0f, 1.0f}, {-1.0f, 1.0f, 0.0f, 1.0f},
    {1.0f, 1.0f, 0.0f, 1.0f},   {1.0f, -1.0f, 0.0f, 1.0f},
    {-1.0f, -1.0f, 1.0f, 1.0f}, {-1.0f, 1.0f, 1.0f, 1.0f},
    {1.0f, 1.0f, 1.0f, 1.0f},   {1.0f, -1.0f, 1.0f, 1.0f},
};
// GLOBAL: LEGOBATMAN 0x009a7620
f32 g_unk009a7620[4] = {1.0f, 1.0f, 0.0f, 0.0f};
// GLOBAL: LEGOBATMAN 0x009a7630
f32 g_unk009a7630 = 1.5f;
// GLOBAL: LEGOBATMAN 0x009a7650
f32 g_unk009a7650 = 1.0f; // saga: PostBlurHighOutputBias
// GLOBAL: LEGOBATMAN 0x009a7654
f32 g_unk009a7654 = -0.5f; // saga: PostBlurHighInputBias
// GLOBAL: LEGOBATMAN 0x009a76c8
f32 PostShadowPlaneExtrusion = 120.0f;
// GLOBAL: LEGOBATMAN 0x009a76f0
NUVEC debris_box_corners[8] = {{-0.2f, -0.2f, -0.05f}, {0.2f, -0.2f, -0.05f},
                               {-0.2f, 0.2f, -0.05f},  {0.2f, 0.2f, -0.05f},
                               {-0.5f, -0.5f, 0.8f},   {0.5f, -0.5f, 0.8f},
                               {-0.5f, 0.5f, 0.8f},    {0.5f, 0.5f, 0.8f}};
// GLOBAL: LEGOBATMAN 0x009a7750
i32 g_unk009a7750 = 1; // saga: PCShadowSurfaceSamplingEnabled

extern "C" void NuMtlUpdatePS(NUMTL *mtl);

#if 0
typedef int32_t i32;
typedef i32 NUCOLOUR32;

struct nushaderobject_s {
    NUSHADEROBJECTGLSL glsl;
    NUSHADERUSAGEMASK *usage_mask;
    i32 last_uniform_frame;   // 0x20
    void *last_light_packet;  // 0x24
    void *last_camera_packet; // 0x28
    GLSLParameter parameters[NUSHADEROBJECT_PARAMETERS_COUNT];
    // Present in both serialized objects and the original manager slot stride.
    u8 unknown_0x304[4];
};
typedef nushaderobject_s NUSHADEROBJECT;

struct nushaderobjectglsl_s {
    NUSHADEROBJECTBASE base;
    GLuint program;
    GLuint vertex_shader;
    GLuint fragment_shader;
};
typedef struct nushaderobjectglsl_s NUSHADEROBJECTGLSL;

struct GLSLParameter {
    i16 location;
    union {
        u8 element_count_and_setter;
        struct {
            u8 setter_class : 2;
            u8 element_count : 6;
        };
    };
    u8 array_size;
    u8 semantic;
    union {
        u8 type_and_flags;
        struct {
            u8 parameter_type : 4;
            u8 flags : 4;
        };
    };
    u8 reserved[2];

#ifdef __cplusplus
    void setElementsMatrix(i32 first_element, i32 count, const f32 *values) __attribute__((weak));
#endif
};

typedef struct nushadermtldesc_s {
    u32 flags; // 0x000

    i32 diffuse_map_tex_id[4];   // 0x004
    NUCOLOUR32 diffuse_color[4]; // 0x014

    f32 unknown_24;         // 0x024
    u8 unknown_28[0x0c];    // 0x028..0x033
    i32 lightmap_tex_id[2]; // 0x034
    u8 unknown_3c[0x08];    // 0x03C..0x043

    u8 blend_op2;  // 0x044 (0xff = no shader retrieval)
    u8 blend_op3;  // 0x045
    u8 blend_op4;  // 0x046
    u8 unknown_47; // 0x047

    i32 specular_map_tid;   // 0x048
    i32 normal_map_tid;     // 0x04C
    i32 envmap_cubic_tid;   // 0x050
    i32 shine_map_ps2_tid;  // 0x054
    i32 vtf_height_map_tid; // 0x058
    i32 vtf_normal_map_tid; // 0x05C

    u8 unknown_60[0x48]; // 0x060..0x0A7
    u8 unknown_a8;       // 0x0A8 (texture-count-ish, forced >= 1)
    u8 unknown_a9[0x63]; // 0x0A9..0x10B

    i32 tex_anim_data[4];       // 0x10C
    f32 tex_anim_offsets[4][2]; // 0x11C

    NUVERTEXDESCRIPTOR vtx_desc; // 0x13C

    union {
        struct {
            i16 shader_id;         // 0x140 - assigned by NuMtlUpdatePS
            i16 shader_variant_id; // 0x142 (-1 when unvarianted)
        };
        i16 shader_ids[2];
    };

    NUTEXANIMDATA tex_anim_desc[4]; // 0x144
    u8 unknown_194[4];              // 0x194..0x197
    i32 unknown_198;                // 0x198

    u8 unknown_19c[0x18]; // 0x19C..0x1B3
    u8 unknown_1b4;       // 0x1B4
    u8 filler_1b5[3];     // 0x1B5..0x1B7

    u8 flagsbits_1b8; // 0x1B8 (bitfield dword, accessed per-byte)
    u8 byte4;         // 0x1B9 (legacy name: alpha-test select bits)
    u8 flagsbits_1ba; // 0x1BA
    u8 flagsbits_1bb; // 0x1BB

    u32 field_1bc;        // 0x1BC
    u8 unknown_1c0[0x24]; // 0x1C0..0x1E3
    i32 field_1e4;        // 0x1E4
    i32 field_1e8;        // 0x1E8
    u8 unknown_1ec[0x1C]; // 0x1EC..0x207
} NUSHADERMTLDESC;

typedef struct nuvertexdescriptor_s {
    union {
        struct {
            u32 has_position : 1;

            u32 unknown_0_2 : 1;

            u32 has_normal : 1;
            u32 has_packed_normal : 1;
            u32 has_tangent : 1;
            u32 has_packed_tangent : 1;
            u32 has_binormal : 1;
            u32 has_packed_binormal : 1;

            u32 has_diffuse : 1;

            u32 unknown_1_2_4 : 2;
            u32 tex_coord_mode : 3;
            u32 unknown_1_64 : 1;
            u32 unknown_1_128 : 1;

            u32 unknown_2_1 : 1;
            u32 unknown_2_2 : 1;

            u32 has_no_transform : 1;

            u32 unknown_2_8 : 1;
            u32 unknown_2_16 : 1;
            u32 unknown_2_32 : 1;
            u32 unknown_2_64 : 1;
            u32 unknown_2_128 : 1;

            u32 unknown_3_1_2_3 : 3;
            u32 has_half_uvs : 1;
        };

        u32 flags;
    };
} NUVERTEXDESCRIPTOR;

struct nushaderobjectbase_s {
    i32 field0;
    i32 field1;
    u32 key;
    i32 field3;
};
typedef struct nushaderobjectbase_s NUSHADEROBJECTBASE;

typedef struct nutexanimdata_s {
    NUTEXANIM_MODE u_mode;
    NUTEXANIM_MODE v_mode;
    u8 padding_02[2];
    f32 u_amplitude;
    f32 v_amplitude;
    f32 u_frequency;
    f32 v_frequency;
} NUTEXANIMDATA;

enum NUTEXANIM_MODE : u8 {
    NUTEXANIM_MODE_NONE = 0,
    NUTEXANIM_MODE_LINEAR = 2,
    NUTEXANIM_MODE_SINE = 3,
    NUTEXANIM_MODE_COSINE = 4,
};

void NuShaderManagerReleaseShader(Unk00693010Shader *shader);

extern "C" NUSHADEROBJECT *NuShaderManagerGetShaderById(i32 id);

extern "C" void *NuShaderManagerRetrieveShader(NUSHADERMTLDESC *desc, void *mtl);

extern "C" void *NuShaderManagerRetrieveShaderVariant(NUSHADERMTLDESC *desc, void *mtl, i32 variant);

NuVertexFormatPS *NuGetVertexDeclaration(NUVERTEXDESCRIPTOR vtx_desc);

#endif

struct Unk00693010Shader;
void NuShaderManagerReleaseShader(Unk00693010Shader *shader);
char *Unk_006930b0(u32 index);
extern "C" void *NuShaderManagerRetrieveShader(const void *desc,
                                               const void *material);
extern "C" void *NuShaderManagerRetrieveShaderVariant(const void *desc,
                                                      const void *material,
                                                      i32 variant);
i32 FUN_007a46d0(i32 a, i32 b);

class CD3DCore {
public:
  i32 FUN_0052bac0();
  i32 FUN_0052bae0();
  void FUN_0052bb00(char a, char b, i32 mode);
};
struct CD3DCoreGrab;
// GLOBAL: LEGOBATMAN 0x009d08d0
extern CD3DCoreGrab g_d3dCoreGrab;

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
// inline: keeps VC8 from using this body's register use in NuMtlSpecialSetUV,
// whose callee is in another object in the original.
// FUNCTION: LEGOBATMAN 0x006efa40
__declspec(noinline) inline void NuMtlSetUVOffsetPS(NUMTL *mtl, u32 layer,
                                                    f32 u, f32 v) {
  mtl->shader.animation_offsets[layer][0] = u;
  mtl->shader.animation_offsets[layer][1] = v;
}

// GLOBAL: LEGOBATMAN 0x029de340
extern f32 FrameShaderMaterialAnimationTime;
// GLOBAL: LEGOBATMAN 0x009a21c0
extern i32 FrameShaderMaterialFirstCall;
struct UnkAnimMtl {
  char pad[0x1d0];
  f32 animation_offsets[4][2];
};
struct UnkAnimGScene {
  char pad[0x158];
  i32 shader_texture_animation_enabled;
};
struct UnkAnimDisplay {
  char pad[0x4c];
  i32 material_count;
  UnkAnimMtl **display_materials;
  char pad2[0x24];
  UnkAnimGScene *gscene;
};
// GLOBAL: LEGOBATMAN 0x029f4018
extern UnkAnimSceneList PCDisplaySceneList;

struct MtlShaderDescBlob {
  u32 flags;
  i32 diffuse_map_ids[4];
  u32 diffuse_colours[4];
  f32 default_scale;
  u8 pad28[0x13c - 0x28];
  u32 vertex_format;
  u8 pad140[0x1b8 - 0x140];
  u32 layer_flags;
  u8 pad1bc[0x208 - 0x1bc];
};
struct MtlColourView {
  char pad0[0x54];
  f32 r, g, b;
  char pad60[0xb4 - 0x60];
  MtlShaderDescBlob desc;
};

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
  char pad0[0x74];
  i16 s74;
  char pad76[0xb8 - 0x76];
  i32 f_b8;
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006efb80
i32 Unk006efb80Obj::Get() {
  if (s74 != 0)
    return s74;
  return f_b8;
}

extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
static i32 g_unk_depth_mode;
static void FUN_006e5b20(i32 mode) {
  g_unk_depth_mode = mode;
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
extern u8 PCDeviceStateCacheEnabled;
// Stand-in for 0x006e5bb0 (lives in pc/nutex_pc.cpp): gives FUN_006efba0 its
// register convention.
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
// GLOBAL: LEGOBATMAN 0x009a21c4
extern u32 g_unk009a21c4[4];
struct nuvec4_s;
extern nuvec4_s g_rndr_b109c0;
extern i32 g_unk029dcd9c;
extern f32 g_unk009a195c;

struct Unk006efba0Mtl {
  char pad0[0x40];
  u32 attribs;
  char pad44[0x1f0 - 0x44];
  u32 f1f0;
};

// FUNCTION: LEGOBATMAN 0x006efba0
void FUN_006efba0(Unk006efba0Mtl *m) {
  FUN_006e5b20((m->attribs >> 14) & 3);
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
  ((u32 *)&g_rndr_b109c0)[0] = g_unk009a21c4[0];
  ((u32 *)&g_rndr_b109c0)[1] = g_unk009a21c4[1];
  ((u32 *)&g_rndr_b109c0)[2] = g_unk009a21c4[2];
  ((u32 *)&g_rndr_b109c0)[3] = g_unk009a21c4[3];
  FUN_00692d10(0x37, g_unk009a21c4);
  g_unk009a195c = -1.0f;
}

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
// GLOBAL: LEGOBATMAN 0x009a1e20
extern f32 g_unk009a1e20[4];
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

// The fog part of the render state that starts at render_state.global_id.
struct RenderStateFogView {
  i32 global_id; // 0x00
  u8 pad04[0x0e - 4];
  u16 fog_id; // 0x0e
  u8 pad10[0x240 - 0x10];
  i32 fog_packet;    // 0x240
  i32 fog_enabled;   // 0x244
  f32 fog_near;      // 0x248
  f32 fog_far;       // 0x24c
  i32 fog_colour;    // 0x250
  f32 fog_density;   // 0x254
  f32 fog_value_258; // 0x258
  f32 fog_value_25c; // 0x25c
};

static inline void NuRndrStateSetFogEnabled(i32 enabled) {
  (*(RenderStateFogView *)&render_state.global_id).fog_enabled = enabled;
  ++(*(RenderStateFogView *)&render_state.global_id).global_id;
  ++(*(RenderStateFogView *)&render_state.global_id).fog_id;
  (*(RenderStateFogView *)&render_state.global_id).fog_packet = 0;
}

static inline void NuRndrStateSetFogState(f32 near_distance, f32 far_distance,
                                          i32 colour, f32 density, f32 h,
                                          f32 i) {
  (*(RenderStateFogView *)&render_state.global_id).fog_near = near_distance;
  (*(RenderStateFogView *)&render_state.global_id).fog_far = far_distance;
  (*(RenderStateFogView *)&render_state.global_id).fog_colour = colour;
  (*(RenderStateFogView *)&render_state.global_id).fog_density = density;
  (*(RenderStateFogView *)&render_state.global_id).fog_value_258 = h;
  (*(RenderStateFogView *)&render_state.global_id).fog_value_25c = i;
  (*(RenderStateFogView *)&render_state.global_id).fog_packet = 0;
  ++(*(RenderStateFogView *)&render_state.global_id).global_id;
  ++(*(RenderStateFogView *)&render_state.global_id).fog_id;
}

// FUNCTION: LEGOBATMAN 0x006f01f0
void Unk_006f01f0(void) {}

// FUNCTION: LEGOBATMAN 0x006f0200
void Unk_006f0200(void) {}

// FUNCTION: LEGOBATMAN 0x006f0210
void Unk_006f0210(void) {}

// FUNCTION: LEGOBATMAN 0x006f0220
void FUN_006f0220(f32 a, f32 b, i32 c, i32 d, i32 e, i32 f, f32 g, f32 h,
                  f32 i) {
  NuRndrStateSetFogEnabled(1);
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

// GLOBAL: LEGOBATMAN 0x029dcdbc
extern i32 g_unk029dcdbc;
// GLOBAL: LEGOBATMAN 0x029dcdb8
extern i32 g_unk029dcdb8;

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

typedef struct nugscn_s NUGSCN;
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
// GLOBAL: LEGOBATMAN 0x00897bf0
extern const i32 g_unk00897bf0 = 0x400;
// GLOBAL: LEGOBATMAN 0x00897bf4
extern const i32 g_unk00897bf4 = 0x400;
// GLOBAL: LEGOBATMAN 0x00897c00
extern const i32 g_unk00897c00 = 2;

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
void Unk_006e40e0(void);
extern void Unk_006e40c0(void *a);
extern "C" void PCDeviceUnk005313f0(u32 a, u32 b, u32 c);
extern "C" void PCDeviceCreateTextureFromMemoryEx(
    const void *data, u32 size, u32 width, u32 height, u32 levels, u32 usage,
    i32 format, i32 pool, u32 filter, u32 mip_filter, u32 colour_key,
    void *information, void *palette, void **resource);
extern "C" void PCDeviceCreateVertexBuffer(u32 size, u32 usage,
                                           u32 vertex_format, i32 pool,
                                           void **resource);
extern "C" void PCDeviceCreateIndexBuffer(u32 size, u32 usage, i32 format,
                                          i32 pool, void **resource,
                                          struct HANDLE *shared_handle);
void FUN_006e6920(struct Unk6e6920Info *info, struct Unk6e6920Tex *tex,
                  u32 size, struct IDirect3DTexture9 **out);

// FUNCTION: LEGOBATMAN 0x006f0500
void Unk_006f0500(void) {}

// FUNCTION: LEGOBATMAN 0x006f0510
void Unk_006f0510(void) {}
// Table counts and pointers of the scene being uploaded, cleared as one block.
struct SceneVideoResources {
  u16 vertex_buffer_count;
  void **vertex_buffers; // 0x04
  u16 index_buffer_count;
  void **index_buffers; // 0x0c
  u16 texture_count;
  void **textures; // 0x14
};
// GLOBAL: LEGOBATMAN 0x00b109a8
SceneVideoResources SceneVideoResourcesPC;
// Stand-in for 0x006e40e0 (nufile_pc.cpp): the visible empty
// body lets VC8 keep registers across the call.
static void NuPtlDmaSlotsExhausted006e40e0(...) {
  i32 length;
  i32 *out = &length;
  *out = 0;
}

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
        NuPtlDmaSlotsExhausted006e40e0();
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
        NuPtlDmaSlotsExhausted006e40e0();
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
        NuPtlDmaSlotsExhausted006e40e0();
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

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00727670
extern "C" void NuRndrAnglesBetweenPoints(NUVEC *direction, f32 *pitch,
                                          f32 *yaw) {
  *yaw = (f32)NuAtan2D(direction->x, direction->z);
  *pitch = (f32)NuAtan2D(-direction->y, NuFsqrt(direction->x * direction->x +
                                                direction->z * direction->z));
}

// FUNCTION: LEGOBATMAN 0x007276e0
void FUN_007276e0(NUVEC *v, f32 a, f32 b) {
  i32 ia = (i32)a;
  f32 sA = NuSinApprox(ia);
  f32 cA = NuSinApprox(ia + 0x4000);
  i32 ib = (i32)b;
  f32 sB = NuSinApprox(ib);
  f32 cB = NuSinApprox(ib + 0x4000);
  f32 t = v->y * sA + v->z * cA;
  v->y = v->y * cA - v->z * sA;
  v->z = t * cB - v->x * sB;
  v->x = v->x * cB + t * sB;
}

extern NUVEC g_NumtlUnk_29f1968[8];

// FUNCTION: LEGOBATMAN 0x00727790
void FUN_00727790(NUVEC *direction) {
  NUVEC angles; // x = pitch, y = yaw
  f32 length;
  i32 i;
  NuRndrAnglesBetweenPoints(direction, &angles.x, &angles.y);
  if (angles.x < 8192.0f) {
    angles.x = 8192.0f;
  }
  length = NuFsqrt(direction->x * direction->x + direction->y * direction->y +
                   direction->z * direction->z);
  direction->x = 0.0f;
  direction->y = 0.0f;
  direction->z = length;
  FUN_007276e0(direction, angles.x, angles.y);
  for (i = 0; i < 8; i++) {
    i32 angle = i * 0x10000 / 8;
    g_NumtlUnk_29f1968[i].x = NuSinApprox(angle + 0x4000);
    g_NumtlUnk_29f1968[i].y = -NuSinApprox(angle);
    g_NumtlUnk_29f1968[i].z = 0.0f;
    FUN_007276e0(&g_NumtlUnk_29f1968[i], angles.x, angles.y);
  }
}

// Shadow-volume packet queued per instance; a new sequence starts a new caster.
struct Unk29e6960Packet {
  NUMTX matrix;    // 0x00
  char *ellipses;  // 0x40
  char *cylinders; // 0x44
  void **edges;    // 0x48
  NUVEC direction; // 0x4c
  f32 pad58;
  f32 near_value;    // 0x5c
  f32 far_value;     // 0x60
  u8 ellipse_count;  // 0x64
  u8 cylinder_count; // 0x65
  u8 edge_count;     // 0x66
  u8 sequence;       // 0x67
};

// GLOBAL: LEGOBATMAN 0x029e6960
extern struct PC_HG_SHADOW_PACKET PCShadowPackets[280];
// GLOBAL: LEGOBATMAN 0x029f4630
extern i32 PCShadowPacketCount;
// GLOBAL: LEGOBATMAN 0x029f2b14
extern i32 g_unk029f2b14;

struct Unk7258f0Cyl;
struct Unk7272d0Face;
struct nuvec4_s;
void FUN_007258f0(Unk7258f0Cyl *cylinder, NUMTX *matrix, NUVEC *offset);
void FUN_00726b80(NUVEC *axes, NUMTX *matrix, NUVEC *offset, f32 near_value,
                  f32 far_value);
void FUN_007272d0(NUMTX *matrix, Unk7272d0Face *face, nuvec4_s *verts,
                  NUVEC *light);

// FUNCTION: LEGOBATMAN 0x00727880
void FUN_00727880(i32 unused0, i32 unused1) {
  NUVEC offset;
  f32 near_value;
  f32 far_value;
  f32 distance;
  f32 low;
  f32 high;
  i32 visible = 0;
  g_unk029f2b14 = 0;
  i32 sequence = -1;
  i32 mode = 1;
  for (i32 i = 0; i < PCShadowPacketCount; i++) {
    if (((Unk29e6960Packet *)PCShadowPackets)[i].sequence != sequence) {
      sequence = ((Unk29e6960Packet *)PCShadowPackets)[i].sequence;
      low = 10000000.0f;
      high = -10000000.0f;
      near_value = ((Unk29e6960Packet *)PCShadowPackets)[i].near_value;
      far_value = ((Unk29e6960Packet *)PCShadowPackets)[i].far_value;
      distance = (((Unk29e6960Packet *)PCShadowPackets)[i].matrix.m30 -
                  global_camera.mtx.m30) *
                     (((Unk29e6960Packet *)PCShadowPackets)[i].matrix.m30 -
                      global_camera.mtx.m30) +
                 (((Unk29e6960Packet *)PCShadowPackets)[i].matrix.m31 -
                  global_camera.mtx.m31) *
                     (((Unk29e6960Packet *)PCShadowPackets)[i].matrix.m31 -
                      global_camera.mtx.m31) +
                 (((Unk29e6960Packet *)PCShadowPackets)[i].matrix.m32 -
                  global_camera.mtx.m32) *
                     (((Unk29e6960Packet *)PCShadowPackets)[i].matrix.m32 -
                      global_camera.mtx.m32);
      if (distance >= far_value * far_value) {
        visible = 0;
        continue;
      }
      visible = 1;
      if (((Unk29e6960Packet *)PCShadowPackets)[i].direction.x >= 65536.0f) {
        offset.x = 0.0f;
        offset.y = -1.0f;
        offset.z = 0.0f;
        FUN_00727790(&offset);
        offset.y = -4.0f;
        if (mode != 5 &&
            ((Unk29e6960Packet *)PCShadowPackets)[i].direction.z == 0.0f) {
          mode = 5;
        }
        low = ((Unk29e6960Packet *)PCShadowPackets)[i].direction.y;
        high = ((Unk29e6960Packet *)PCShadowPackets)[i].direction.z;
      } else {
        offset.x = ((Unk29e6960Packet *)PCShadowPackets)[i].direction.x;
        offset.y = ((Unk29e6960Packet *)PCShadowPackets)[i].direction.y;
        offset.z = ((Unk29e6960Packet *)PCShadowPackets)[i].direction.z;
        if (mode != 1) {
          mode = 1;
        }
        FUN_00727790(&offset);
        offset.x *= 4.0;
        offset.y *= 4.0;
        offset.z *= 4.0;
      }
      if (distance > near_value * near_value) {
        distance = NuFsqrt(distance);
      }
    } else if (visible == 0) {
      continue;
    }
    if (((Unk29e6960Packet *)PCShadowPackets)[i].cylinders != NULL) {
      for (i32 j = 0;
           j < ((Unk29e6960Packet *)PCShadowPackets)[i].cylinder_count; j++) {
        FUN_007258f0((Unk7258f0Cyl *)(((Unk29e6960Packet *)PCShadowPackets)[i]
                                          .cylinders +
                                      j * 0x40),
                     &((Unk29e6960Packet *)PCShadowPackets)[i].matrix, &offset);
      }
    }
    if (((Unk29e6960Packet *)PCShadowPackets)[i].ellipses != NULL) {
      for (i32 j = 0;
           j < ((Unk29e6960Packet *)PCShadowPackets)[i].ellipse_count; j++) {
        FUN_00726b80(
            (NUVEC *)(((Unk29e6960Packet *)PCShadowPackets)[i].ellipses +
                      j * 0x30),
            &((Unk29e6960Packet *)PCShadowPackets)[i].matrix, &offset, low,
            high);
      }
    }
    if (((Unk29e6960Packet *)PCShadowPackets)[i].edges != NULL) {
      for (i32 j = 0; j < ((Unk29e6960Packet *)PCShadowPackets)[i].edge_count;
           j++) {
        FUN_007272d0(
            &((Unk29e6960Packet *)PCShadowPackets)[i].matrix,
            (Unk7272d0Face *)((Unk29e6960Packet *)PCShadowPackets)[i].edges[0],
            (nuvec4_s *)((Unk29e6960Packet *)PCShadowPackets)[i].edges[1],
            &offset);
      }
    }
  }
}

// The material fields set by the defaults below (saga-pc NUMTL).
struct Unk_00727b10_Mtl {
  u8 pad0[0x40];
  u32 attribs;  // 0x40
  u32 attribs2; // 0x44
  u8 pad48[0x54 - 0x48];
  f32 diffuse_r, diffuse_g, diffuse_b; // 0x54
  u8 pad60[0x70 - 0x60];
  f32 opacity; // 0x70
};

// FUNCTION: LEGOBATMAN 0x00727b10
static void Nu3dIncludesMtlSetDefaults(Unk_00727b10_Mtl *mtl) {
  mtl->diffuse_r = 1.0f;
  mtl->diffuse_g = 1.0f;
  mtl->diffuse_b = 1.0f;
  mtl->opacity = 1.0f;
  mtl->attribs = (mtl->attribs & 0xbf9e2fd0) | 0x3f962010;
  mtl->attribs2 |= 0x10;
}

// Keeps Nu3dIncludesMtlSetDefaults alive and static until its callers are in
// this file.
void Unk_InlineUser_00727b10(Unk_00727b10_Mtl *mtls) {
  Nu3dIncludesMtlSetDefaults(mtls);
  Nu3dIncludesMtlSetDefaults(mtls + 1);
}

// FUNCTION: LEGOBATMAN 0x00727b40
void NuMtlUpdate(NUMTL *mtl) {
  NuMtlUpdatePS(mtl);
  mtl->version++;
}

// GLOBAL: LEGOBATMAN 0x029f8ef0
NuDynamicLight g_dynamicLights[20];
// GLOBAL: LEGOBATMAN 0x029df970
extern unsigned char g_dynamicLightUsed[20];

// GLOBAL: LEGOBATMAN 0x029edfa0
extern char g_unk029edfa0[0x800];
// GLOBAL: LEGOBATMAN 0x029f4648
VirtualStackAllocator g_unk029f4648(g_unk029edfa0, sizeof(g_unk029edfa0));

// An empty function (0x006fceb0 is a lone `ret`), see nutexanm_gen.cpp.
static void NuErrorUnk006fceb0(...) {}

// Keeps the calls to the empty hook alive.
void Unk_HookUser_006fceb0(void *p) { NuErrorUnk006fceb0(p); }

struct NUMTL_PS;
void NuMtlCreatePS(NUMTL_PS *mtl, i32 is_3d);
extern i32 g_unk029f45f4;

// The material pool and its size. Only NuMtlInitEx (0x007349e0) and the
// allocator below use them; both compile to the original only with them private
// to the file.
// GLOBAL: LEGOBATMAN 0x029ee864
static u8 *g_unk029ee864;
// GLOBAL: LEGOBATMAN 0x029f189c
static i32 g_unk029f189c;

// The word at NUMTL_PS +0x1f0.
struct MtlPSFlags1f0 {
  u32 lo : 18;
  u32 is_2d : 1;
  u32 hi : 13;
};

// An entry of the material pool at 0x029ee864.
struct MtlPoolEntry {
  i16 in_use : 1;
  i16 flag_02 : 1;
  i16 flag_04 : 1;
  i16 flag_08 : 1;
  i16 sort_layer : 8; // the render plane
  i16 rest : 4;
  u8 pad2[0x30 - 2];
  MtlPoolEntry *next; // 0x30
  u8 pad34[0x3c - 0x34];
  void *display_list; // 0x3c
  u32 attribs;        // 0x40
  u32 attribs2;       // 0x44
  u8 pad48[0x54 - 0x48];
  f32 diffuse_r, diffuse_g, diffuse_b; // 0x54
  u8 pad60[0x70 - 0x60];
  f32 opacity; // 0x70
  u8 pad74[0x1f0 - 0x74];
  MtlPSFlags1f0 flags1f0; // 0x1f0
  u8 pad1f4[0x2c4 - 0x1f4];
};

// FUNCTION: LEGOBATMAN 0x00727b60
static __declspec(noinline) NUMTL_PS *FUN_00727b60(i32 is_3d, i32 count,
                                                   u32 plane) {
  MtlPoolEntry *next = NULL;
  MtlPoolEntry *mtl = NULL;
  i32 i;
  for (i = 0; i < count; ++i) {
    i32 j;
    mtl = NULL;
    for (j = 0; j < g_unk029f189c; ++j) {
      if ((((MtlPoolEntry *)g_unk029ee864)[j].in_use) == 0 &&
          ((MtlPoolEntry *)g_unk029ee864)[j].display_list == NULL) {
        mtl = &((MtlPoolEntry *)g_unk029ee864)[j];
        break;
      }
    }
    if (mtl == NULL) {
      NuErrorUnk006fceb0();
    }
    memset(mtl, 0, sizeof(*mtl));
    mtl->diffuse_r = 1.0f;
    mtl->diffuse_g = 1.0f;
    mtl->diffuse_b = 1.0f;
    mtl->opacity = 1.0f;
    mtl->attribs = (mtl->attribs & 0xbf9e2fd0) | 0x3f962010;
    mtl->attribs2 |= 0x10;
    mtl->sort_layer = plane;
    mtl->in_use = 1;
    mtl->flag_04 = 1;
    if (is_3d != 0) {
      NuThreadCriticalSectionBegin(g_unk029f45f4);
      if (PCDisplaySceneList.new_material_count == 0x80) {
        NuErrorUnk006fceb0();
      } else {
        PCDisplaySceneList
            .new_materials[PCDisplaySceneList.new_material_count++] =
            (NUMTL_PS *)mtl;
        NuThreadCriticalSectionEnd(g_unk029f45f4);
      }
    } else {
      mtl->attribs2 |= 0x800000;
    }
    mtl->flags1f0.is_2d = is_3d == 0;
    mtl->next = next;
    next = mtl;
  }
  NuMtlCreatePS((NUMTL_PS *)mtl, is_3d);
  return (NUMTL_PS *)mtl;
}

// FUNCTION: LEGOBATMAN 0x00727cc0
static NUMTL_PS *FUN_00727cc0(VARIPTR *buffer, VARIPTR buffer_end, i32 is_3d) {
  NUMTL_PS *m = (NUMTL_PS *)((buffer->addr + 0xf) & ~0xf);
  buffer->addr = ((buffer->addr + 0xf) & ~0xf) + 0x2c4;
  memset(m, 0, 0x2c4);
  u8 *b = (u8 *)m;
  *(f32 *)(b + 0x54) = 1.0f;
  *(f32 *)(b + 0x58) = 1.0f;
  *(f32 *)(b + 0x5c) = 1.0f;
  *(f32 *)(b + 0x70) = 1.0f;
  *(u32 *)(b + 0x40) = (*(u32 *)(b + 0x40) & 0xbf9e2fd0) | 0x3f962010;
  *(u32 *)(b + 0x44) |= 0x10;
  *(i16 *)b &= ~4;
  if (is_3d != 0) {
    NuThreadCriticalSectionBegin(g_unk029f45f4);
    if (PCDisplaySceneList.new_material_count == 0x80) {
      NuErrorUnk006fceb0();
    } else {
      PCDisplaySceneList.new_materials[PCDisplaySceneList.new_material_count] =
          m;
      PCDisplaySceneList.new_material_count++;
      NuThreadCriticalSectionEnd(g_unk029f45f4);
    }
  } else {
    *(u32 *)(b + 0x44) |= 0x800000;
  }
  ((MtlPSFlags1f0 *)(b + 0x1f0))->is_2d = is_3d == 0;
  NuMtlCreatePS(m, is_3d);
  return m;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00727d90
NUMTL *NuMtlCreate(i32 count) {
  return (NUMTL *)FUN_00727b60(0, count, numtl_renderplane);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00727db0
NUMTL *NuMtlCreateEx(i32 count, u32 plane) {
  return (NUMTL *)FUN_00727b60(0, count, plane);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00727dd0
NUMTL *NuMtlCreate3D(i32 count) {
  return (NUMTL *)FUN_00727b60(1, count, numtl_renderplane);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00727df0
NUMTL *NuMtlCreateEx3D(i32 count, u32 plane) {
  return (NUMTL *)FUN_00727b60(1, count, plane);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00727e10
NUMTL_PS *NuMtlCreateBuff(i32 count, VARIPTR *buffer, VARIPTR buffer_end) {
  return FUN_00727cc0(buffer, buffer_end, 0);
}

// FUNCTION: LEGOBATMAN 0x00727e80
NUMTL_PS *NuMtlCreateBuff3D(i32 count, VARIPTR *buffer, VARIPTR buffer_end) {
  return FUN_00727cc0(buffer, buffer_end, 1);
}

// FUNCTION: LEGOBATMAN 0x00727ea0

void SetUnk009a7284(f32 v) { FrameMaterialAnimationSpeed = v; }

// The parts of a special that NuMtlSpecialSetUV walks.
struct MtlChain00727eb0 {
  u8 pad0[0x30];
  MtlChain00727eb0 *next; // 0x30
};
struct DisplayList00727eb0 {
  u8 pad0[0x50];
  MtlChain00727eb0 **materials; // 0x50
};
struct Scene00727eb0 {
  u8 pad0[0x110];
  DisplayList00727eb0 *display_list; // 0x110
};
struct ClipObject00727eb0 {
  i32 material_count;
  i32 *material_ids;
};
struct DisplaySpecial00727eb0 {
  u8 pad0[0xb0];
  ClipObject00727eb0 *clip_objects; // 0xb0
};
struct HSpecial00727eb0 {
  Scene00727eb0 *scene;
  void *special;
  DisplaySpecial00727eb0 *display_special;
};

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00727eb0
i32 NuMtlSpecialSetUV(HSpecial00727eb0 *special, f32 u, f32 v) {
  if (special->scene != NULL) {
    DisplayList00727eb0 *scene = special->scene->display_list;
    ClipObject00727eb0 *object = special->display_special->clip_objects;
    for (i32 i = 0; i < object->material_count; ++i) {
      MtlChain00727eb0 *material = scene->materials[object->material_ids[i]];
      if (material == NULL) {
        break;
      }
      do {
        NuMtlSetUVOffsetPS((NUMTL *)material, 0, u, v);
        material = material->next;
      } while (material != NULL);
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00727f20
extern "C" i32 NuMtlSetCurrentRenderPlane(i32 render_plane) {
  if (render_plane >= 0x18 || render_plane < 0)
    NuErrorUnk006fceb0();
  i32 previous_render_plane = numtl_renderplane;
  numtl_renderplane = render_plane;
  return previous_render_plane;
}

// from saga nu2api/nu3d/nu3d_includes.cpp
typedef struct nugscn_s NUGSCN;
// GLOBAL: LEGOBATMAN 0x029f1884
static NUNATIVETEX **g_unk029f1884 = 0;

// FUNCTION: LEGOBATMAN 0x00727f40
void SetUnk009a7280(int v) { g_unk_009a7280 = v; }
// GLOBAL: LEGOBATMAN 0x029ee878
extern i32 g_unk029ee878;
// GLOBAL: LEGOBATMAN 0x029f1aac
static i32 *g_unk029f1aac = 0;
// GLOBAL: LEGOBATMAN 0x029e6510
i32 g_unk029e6510;
void NuTexCreatePS(NUNATIVETEX *tex);

struct nulst_s;
struct nulstnode_s;
nulstnode_s *NuLstGetNext(nulst_s *list, nulstnode_s *node);
void NuLstFree(nulstnode_s *node);
struct Unk71fe90Obj;
void NuDisplayListDestroyMtl(Unk71fe90Obj *obj);
struct nulst_s *g_unk029f4644;
struct MtlFlags {
  short in_use : 1;
};
struct MtlVarRec {
  MtlFlags *material;
  void *original;
};

struct Unk728050Obj {
  char pad[0x1f0];
  int key;
};
struct Unk728050Node {
  Unk728050Obj *obj;
  void *tag;
};
void FUN_00727f80(Unk728050Obj *a, void *b);

nulstnode_s *NuLstAlloc(nulst_s *list);
struct Unk727f80Mtl {
  char pad0[0x28];
  i32 f28;
  i32 f2c;
  char pad1[0x1f0 - 0x30];
  i32 key;
  i16 s1f4;
  i16 s1f6;
  char pad2[0x2bc - 0x1f8];
  i32 f2bc;
  i16 s2c0;
};
struct Unk727f80Node {
  Unk727f80Mtl *mtl;
  Unk727f80Mtl *src;
  i32 key;
};
i32 FUN_007a46d0(i32 a, i32 b);

// FUNCTION: LEGOBATMAN 0x00727f80
static void FUN_00727f80(Unk728050Obj *a, void *b) {
  Unk727f80Mtl *src = (Unk727f80Mtl *)b;
  Unk727f80Node *node = (Unk727f80Node *)NuLstAlloc(g_unk029f4644);
  Unk727f80Mtl *m = (Unk727f80Mtl *)FUN_00727b60(1, 1, numtl_renderplane);
  node->mtl = m;
  node->src = src;
  node->key = ((Unk727f80Mtl *)a)->key;
  i32 t2c = node->mtl->f2c;
  i32 t28 = node->mtl->f28;
  *node->mtl = *src;
  if (src->key != ((Unk727f80Mtl *)a)->key) {
    node->mtl->s1f4 = 0;
    node->mtl->s1f6 = 0;
    node->mtl->key = ((Unk727f80Mtl *)a)->key;
  }
  node->mtl->f2c = t2c;
  node->mtl->f28 = t28;
  *(u16 *)node->mtl |= 1;
  node->mtl->f2bc = FUN_007a46d0(node->mtl->key, 0);
  Unk727f80Mtl *u = node->mtl;
  NuMtlUpdatePS((NUMTL *)u);
  u->s2c0 += 1;
}

// FUNCTION: LEGOBATMAN 0x00728050
Unk728050Obj *FUN_00728050(Unk728050Obj *a, void *b) {
  for (;;) {
    Unk728050Node *n = (Unk728050Node *)NuLstGetNext(g_unk029f4644, 0);
    while (n != 0) {
      if (n->tag == b && n->obj->key == a->key) {
        return n->obj;
      }
      n = (Unk728050Node *)NuLstGetNext(g_unk029f4644, (nulstnode_s *)n);
    }
    FUN_00727f80(a, b);
  }
}

// FUNCTION: LEGOBATMAN 0x007280b0
void NuMtlDestroy(MtlFlags *material) {
  material->in_use = 0;
  NuDisplayListDestroyMtl((Unk71fe90Obj *)material);
  MtlVarRec *entry = (MtlVarRec *)NuLstGetNext(g_unk029f4644, 0);
  while (entry != 0) {
    MtlVarRec *next =
        (MtlVarRec *)NuLstGetNext(g_unk029f4644, (nulstnode_s *)entry);
    if (entry->original == material) {
      entry->material->in_use = 0;
      NuDisplayListDestroyMtl((Unk71fe90Obj *)entry->material);
      NuLstFree((nulstnode_s *)entry);
    }
    entry = next;
  }
}
void NuTexInitExPS(void);

// FUNCTION: LEGOBATMAN 0x00728110
void NuShaderMtlDescInit(char *m) {
  if (m == 0) {
    return;
  }
  memset(m, 0, 0x208);
  *(u32 *)(m + 0x1b8) |= 0x1000;
  *(f32 *)(m + 0x24) = 1.0f;
  *(u32 *)m = 0x1000;
  *(i32 *)(m + 0x14) = -1;
  *(u32 *)(m + 0x13c) |= 0x101;
  *(i32 *)(m + 0x10c) = -1;
  *(i32 *)(m + 0x110) = -1;
  *(i32 *)(m + 0x114) = -1;
  *(i32 *)(m + 0x118) = -1;
}

// FUNCTION: LEGOBATMAN 0x00728170
void NuTexInitEx(VARIPTR *buffer, i32 count) {
  NUNATIVETEX **list;
  i32 *order;
  u32 a;
  g_unk029ee878 = count;
  a = buffer->addr + 3;
  list = (NUNATIVETEX **)(a & ~3u);
  g_unk029f1884 = list;
  buffer->addr = (a & ~3u) + count * sizeof(*list);
  memset(list, 0, count * sizeof(*list));
  a = buffer->addr + 3;
  order = (i32 *)(a & ~3u);
  g_unk029f1aac = order;
  buffer->addr = (a & ~3u) + count * sizeof(*order);
  memset(order, 0, count * sizeof(*order));
  g_unk029e6510 = 0;
  ((void (*)(VARIPTR *))NuTexInitExPS)(buffer);
}

// Empty in the retail build (lives in pc/nutex_pc.cpp).
void NuTexUnk006e6310(void *out, void *arg, f32 a, f32 b, f32 c, f32 d, f32 e);

// FUNCTION: LEGOBATMAN 0x007281e0
void FUN_007281e0(void *out, void *arg, f32 a, f32 b, f32 c, f32 d, f32 e) {
  NuTexUnk006e6310(out, arg, a, b, c, d, e);
}

// FUNCTION: LEGOBATMAN 0x00728220
i32 NuTexCreateNative(NUNATIVETEX *tex) {
  if (tex == NULL) {
    return 0;
  }
  for (i32 i = 0; i < g_unk029ee878; i++) {
    if (g_unk029f1884[i] == NULL) {
      i32 *ids = g_unk029f1aac;
      g_unk029f1884[i] = tex;
      i32 n = g_unk029e6510;
      ids[i] = n;
      g_unk029e6510 = n + 1;
      NuTexCreatePS(tex);
      return i + 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00728280
i32 NuTexGetWidth(i32 tex_id) {
  NUNATIVETEX *tex = g_unk029f1884[tex_id - 1];
  return tex->width;
}

// FUNCTION: LEGOBATMAN 0x007282a0
i32 NuTexGetHeight(i32 tex_id) {
  NUNATIVETEX *tex = g_unk029f1884[tex_id - 1];
  return tex->height;
}

// FUNCTION: LEGOBATMAN 0x007282c0
NUNATIVETEX *NuTextureGetDimensions(i32 tex_id) {
  if (tex_id <= 0)
    return 0;
  return g_unk029f1884[tex_id - 1];
}

// FUNCTION: LEGOBATMAN 0x007282e0
void NuTexAddReference(i32 tex_id, NUGSCN *scene) {
  if (tex_id <= 0)
    return;
  NUNATIVETEX *tex = g_unk029f1884[tex_id - 1];
  if (tex != 0) {
    tex->ref_count++;
  }
}

// FUNCTION: LEGOBATMAN 0x00728300
void NuTexRemoveReference(i32 tex_id) {
  NUNATIVETEX *tex = NuTextureGetDimensions(tex_id);
  if (tex != 0) {
    --tex->ref_count;
  }
}

struct Unk00731760Scene {
  i32 *table;
  i32 count;
  NUNATIVETEX **texs;
};

// FUNCTION: LEGOBATMAN 0x00728320
i32 NuTexGetRefCount(i32 tex_id) {
  NUNATIVETEX *tex = NuTextureGetDimensions(tex_id);
  if (tex != 0) {
    return tex->ref_count;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00728340
int FUN_00728340(Unk00731760Scene *scene, int id) {
  i32 index;
  i32 byte;
  i32 same;
  i32 tid = id;
  id = 0;
  u32 latest = 0;
  i32 slot = tid & 0x3fff;
  if ((tid & 0x4000) == 0) {
    return scene->table[tid];
  }
  for (index = 0; index != g_unk029ee878; ++index) {
    NUNATIVETEX *texture = g_unk029f1884[index];
    if (texture == NULL || texture->ref_count < 0) {
      continue;
    }
    same = 1;
    for (byte = 0; byte < 16; ++byte) {
      if (texture->checksum[byte] != scene->texs[slot]->checksum[byte]) {
        same = 0;
        break;
      }
    }
    if (same && (u32)g_unk029f1aac[index] > latest) {
      id = index + 1;
      latest = g_unk029f1aac[index];
    }
  }
  if (id != 0) {
    NuTexAddReference(id, 0);
    scene->table[slot] = id;
  }
  return id;
}

void NuTexDestroyPS(NUNATIVETEX *tex);

// FUNCTION: LEGOBATMAN 0x00728460
void NuTexDestroy(i32 tex_id) {
  i32 index = tex_id - 1;
  if (NuTexGetRefCount(tex_id) <= 0) {
    NuTexDestroyPS(g_unk029f1884[index]);
    g_unk029f1884[index] = 0;
  } else {
    NUNATIVETEX *texture = g_unk029f1884[index];
    if (texture != 0) {
      --texture->ref_count;
    }
  }
}

struct nueffecttex_s;
extern void Unk_006e4790(i32 a, i32 b);
extern i32 Unk_006e47a0(void);
extern void NudxFw_D3DBeginCriticalSection(void);
extern void NudxFw_D3DEndCriticalSection(void);
extern "C" nueffecttex_s *NuEffectTexCreate2D(i32 width, i32 height, i32 levels,
                                              i32 format, i32 usage);
struct Unk006fa630Src;
i32 FUN_006fa630(Unk006fa630Src *src);

// FUNCTION: LEGOBATMAN 0x007284b0
void FUN_007284b0(i32 a, i32 b) {
  Unk_006e4790(a, b);
  i32 w = g_d3dCoreGrab.parameters.back_buffer_width;
  i32 h = g_d3dCoreGrab.parameters.back_buffer_height;
  NudxFw_D3DBeginCriticalSection();
  nueffecttex_s *tex = NuEffectTexCreate2D(w, h, 1, 1, 1);
  NudxFw_D3DEndCriticalSection();
  Unk_006e47a0();
  FUN_006fa630((Unk006fa630Src *)tex);
}

struct Unk_00728510_Item {
  i32 value; // 0x0
  i32 f4;    // 0x4
  i32 refs;  // 0x8
};

struct Unk_00728510_s {
  i32 index;                // 0x0
  Unk_00728510_Item *items; // 0x4
  Unk_00728510_s();
  i32 Get();
  Unk_00728510_Item *Release();
};

// FUNCTION: LEGOBATMAN 0x00728500
Unk_00728510_s::Unk_00728510_s() {
  index = -1;
  items = 0;
}

// FUNCTION: LEGOBATMAN 0x00728510
i32 Unk_00728510_s::Get() { return items[index].value; }

// FUNCTION: LEGOBATMAN 0x00728520
Unk_00728510_Item *Unk_00728510_s::Release() {
  i32 i = index;
  Unk_00728510_Item *p = items;
  p[i].refs--;
  return &p[i];
}

struct Unk_00728570_s {
  i32 index;                // 0x0
  Unk_00728510_Item *items; // 0x4
  Unk_00728570_s();
  void Set(i32 value);
  i32 Get();
  Unk_00728510_Item *Release();
};

// FUNCTION: LEGOBATMAN 0x00728540
Unk_00728570_s::Unk_00728570_s() {
  index = -1;
  items = 0;
}

// FUNCTION: LEGOBATMAN 0x00728550
void Unk_00728570_s::Set(i32 value) { items[index].value = value; }

// FUNCTION: LEGOBATMAN 0x00728570
i32 Unk_00728570_s::Get() { return items[index].value; }

// FUNCTION: LEGOBATMAN 0x00728580
Unk_00728510_Item *Unk_00728570_s::Release() {
  i32 i = index;
  Unk_00728510_Item *p = items;
  p[i].refs--;
  return &p[i];
}

// An object released through slot 4, then freed through slot 2.
struct Unk_007285a0_Obj {
  virtual void Unk00();
  virtual void Unk04();
  virtual void Destroy();
  virtual void Unk0c();
  virtual void Shutdown();
};

// FUNCTION: LEGOBATMAN 0x007285a0
static void FUN_007285a0(Unk_007285a0_Obj **obj) {
  Unk_007285a0_Obj *p = *obj;
  if (p != 0) {
    p->Shutdown();
    p->Destroy();
    *obj = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x007285d0
static void FUN_007285d0(Unk_007285a0_Obj **obj) {
  Unk_007285a0_Obj *p = *obj;
  if (p != 0) {
    p->Shutdown();
    p->Destroy();
    *obj = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00728600
static void FUN_00728600(Unk_007285a0_Obj **obj) {
  Unk_007285a0_Obj *p = *obj;
  if (p != 0) {
    p->Shutdown();
    p->Destroy();
    *obj = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00728630
static void FUN_00728630(Unk_007285a0_Obj **obj) {
  Unk_007285a0_Obj *p = *obj;
  if (p != 0) {
    p->Shutdown();
    p->Destroy();
    *obj = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00728660
static void FUN_00728660(Unk_007285a0_Obj **obj) {
  Unk_007285a0_Obj *p = *obj;
  if (p != 0) {
    p->Shutdown();
    p->Destroy();
    *obj = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00728690
static void FUN_00728690(Unk_007285a0_Obj **obj) {
  Unk_007285a0_Obj *p = *obj;
  if (p != 0) {
    p->Shutdown();
    p->Destroy();
    *obj = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x007286c0
static void FUN_007286c0(Unk_007285a0_Obj **obj) {
  Unk_007285a0_Obj *p = *obj;
  if (p != 0) {
    p->Shutdown();
    p->Destroy();
    *obj = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x007286f0
static void FUN_007286f0(Unk_007285a0_Obj **obj) {
  Unk_007285a0_Obj *p = *obj;
  if (p != 0) {
    p->Shutdown();
    p->Destroy();
    *obj = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00728720
static void FUN_00728720(Unk_007285a0_Obj **obj) {
  Unk_007285a0_Obj *p = *obj;
  if (p != 0) {
    p->Shutdown();
    p->Destroy();
    *obj = 0;
  }
}

// Keeps the releasers alive and static until their callers are in this file.
void Unk_InlineUser_007285a0(Unk_007285a0_Obj **obj) {
  FUN_007285a0(obj);
  FUN_007285d0(obj + 1);
  FUN_00728600(obj + 2);
  FUN_00728630(obj + 3);
  FUN_00728660(obj + 4);
  FUN_00728690(obj + 5);
  FUN_007286c0(obj + 6);
  FUN_007286f0(obj + 7);
  FUN_00728720(obj + 8);
}

// Shader program pools: 240 entries of 0x30 or 0x10 bytes, then one occupied
// bit per entry.
struct Unk_00728750_s {
  u8 entries[240][0x30]; // 0x0
  u8 occupied[240 / 8];  // 0x2d00
  i32 f2d20;             // 0x2d20
  Unk_00728750_s();
  i32 IsOccupied(i32 index);
  void SetOccupied(i32 index, bool set);
};

struct Unk_00728790_s {
  u8 entries[240][0x10]; // 0x0
  u8 occupied[240 / 8];  // 0xf00
  i32 ff20;              // 0xf20
  Unk_00728790_s();
};

// FUNCTION: LEGOBATMAN 0x00728750
Unk_00728750_s::Unk_00728750_s() {
  memset(occupied, 0, sizeof(occupied));
  f2d20 = 0;
}

// FUNCTION: LEGOBATMAN 0x00728790
Unk_00728790_s::Unk_00728790_s() {
  memset(occupied, 0, sizeof(occupied));
  ff20 = 0;
}

// Copied float by float (fld/fstp), not as dwords.
struct Vec4Copy007287d0 {
  f32 x, y, z, w;
  Vec4Copy007287d0 &operator=(const Vec4Copy007287d0 &o) {
    x = o.x;
    y = o.y;
    z = o.z;
    w = o.w;
    return *this;
  }
};

// FUNCTION: LEGOBATMAN 0x007287d0
void FUN_007287d0(Vec4Copy007287d0 *dst, Vec4Copy007287d0 *src, i32 n) {
  Vec4Copy007287d0 *end = src + n;
  while (src < end) {
    *dst++ = *src++;
  }
}

struct Unk_007288a0_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x007288a0
i32 Unk_007288a0_s::Get() { return value >= 0; }

struct Unk_007288b0_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x007288b0
i32 Unk_007288b0_s::Get() { return value >= 0; }

// FUNCTION: LEGOBATMAN 0x007288c0
i32 Unk_00728750_s::IsOccupied(i32 index) {
  return ((i8)occupied[index >> 3] >> (index & 7)) & 1;
}

// from saga-pc nu3d_pc_includes.cpp POST_SHADER_PROGRAM_POOL
// FUNCTION: LEGOBATMAN 0x007288e0
void Unk_00728750_s::SetOccupied(i32 index, bool set) {
  i32 bit = index & 7;
  if (set) {
    occupied[index >> 3] |= 1 << bit;
  } else {
    occupied[index >> 3] &= ~(1 << bit);
  }
}

// Stand-in for 0x006fd7b0 (lives in nuanim_gen.cpp): gives FUN_00728910 its
// register convention.
static __declspec(noinline) void NuMtxCopyRaw(f32 *dst, f32 *src) {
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

// GLOBAL: LEGOBATMAN 0x00969630
extern "C" struct numtx_s vumtx_identity;

// FUNCTION: LEGOBATMAN 0x00728910
void __fastcall FUN_00728910(f32 *dst) {
  NuMtxCopyRaw(dst, ((f32 *)&vumtx_identity));
}

// FUNCTION: LEGOBATMAN 0x0072b040
void NuDynamicLight::destroy(NuDynamicLight *light) {
  for (int i = 0; i < 20; i++) {
    if (&g_dynamicLights[i] == light) {
      g_dynamicLightUsed[i] = 0;
    }
  }
}

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct ANI3_JOINT { // size 0x30
  NUVEC4 translation;       // 0x00
  NUVEC4 rotation;          // 0x10
  NUVEC4 scale;             // 0x20
} ANI3_JOINT;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

extern ANI3_BUFFER *globalbuffer;

extern i32 MaxAnimJoints;

void buildBitCountTable(void);

struct Unk6eaf10;
void NuDisplayListResetStateCache(struct nurndrlibstate_s *state);

struct Unk72b080Buf {
  char pad0[8];
  Unk6eaf10 *f8;
  char padc[4];
  u8 *f10;
  u8 *f14;
  char pad18[0x44 - 0x18];
};

struct Unk72b080 {
  char pad0[0x160];
  f32 minv[4];
  f32 maxv[4];
  char pad180[0x284 - 0x180];
  Unk72b080Buf *bufs[2];
  Unk6eaf10 *srcs[2];
  char pad294[0x2cc - 0x294];
  i32 f2cc;
  void Init(u32 *mem, u32 end);
};

// FUNCTION: LEGOBATMAN 0x0072b070
void Unk_0072b070(void) {}

// FUNCTION: LEGOBATMAN 0x0072b080
void Unk72b080::Init(u32 *mem, u32 end) {
  f2cc = 0;
  u8 *hdr = (u8 *)((*mem + 0xf) & 0xfffffff0);
  *mem = ((*mem + 0xf) & 0xfffffff0) + 0x20;
  u8 *base = (u8 *)((*mem + 0xf) & 0xfffffff0);
  *mem = ((*mem + 0xf) & 0xfffffff0) + 0x88;
  for (i32 i = 0; i < 2; i++, hdr += 0x10, base += 0x44) {
    bufs[i] = (Unk72b080Buf *)base;
    hdr[0] = 0x8d;
    *(u32 *)(hdr + 4) = 0;
    hdr[1] = 1;
    memset(bufs[i], 0, 0x44);
    bufs[i]->f10 = hdr;
    bufs[i]->f14 = hdr;
    bufs[i]->f8 = srcs[i];
    Unk72b080Buf *bf = bufs[i];
    NuDisplayListResetStateCache((struct nurndrlibstate_s *)bf->f8);
    bf->f14 = bf->f10;
  }
  minv[0] = 3.402823466e+38f;
  minv[1] = 3.402823466e+38f;
  minv[2] = 3.402823466e+38f;
  minv[3] = 3.402823466e+38f;
  maxv[0] = -3.402823466e+38f;
  maxv[1] = -3.402823466e+38f;
  maxv[2] = -3.402823466e+38f;
  maxv[3] = -3.402823466e+38f;
}

struct Unk005909e0Obj {
  void Add(i32 a, u32 b, u32 c, void *src, i32 size, u8 f, u8 g);
};
struct Unk005909b0Obj {
  void Fn();
};
struct Unk00590650Obj *Unk_00590970(i32 key);

// GLOBAL: LEGOBATMAN 0x029f3e98
extern i32 g_unk029f3e98;
// GLOBAL: LEGOBATMAN 0x029f557c
extern i32 g_unk029f557c;
// GLOBAL: LEGOBATMAN 0x029f82b0
extern f32 g_unk029f82b0[16];

struct Unk0072bd40Obj {
  u8 pad0[0x10];
  i32 count; // 0x10
  u8 pad14[0x30 - 0x14];
  void *buf30[2]; // 0x30
  i32 f38;
  i32 f3c; // 0x3c
  u8 pad40[4];
  void *f44; // 0x44
  u8 pad48[0x74 - 0x48];
  u32 flags74;                // 0x74
  struct Unk0072bd40Src *p78; // 0x78
};

struct Unk0072bd40Src {
  u8 pad0[0x12c];
  void *f12c;
};

// FUNCTION: LEGOBATMAN 0x0072bd40
void FUN_0072bd40(Unk0072bd40Obj *obj) {
  __declspec(align(16)) f32 m[16];
  i32 n;
  i32 sz;
  Unk005909e0Obj *o;

  if (g_unk029f3e98 != 0) {
    g_unk029f82b0[0] = 5.0f;
    g_unk029f82b0[1] = 5.0f;
    g_unk029f82b0[2] = -10.0f;
    g_unk029f82b0[3] = 1.0f;
    g_unk029f82b0[4] = -5.0f;
    g_unk029f82b0[6] = -5.0f;
    g_unk029f82b0[8] = -5.0f;
    g_unk029f82b0[9] = -5.0f;
    g_unk029f82b0[10] = -5.0f;
    g_unk029f82b0[13] = -5.0f;
    g_unk029f82b0[5] = 5.0f;
    g_unk029f82b0[12] = 5.0f;
    g_unk029f82b0[7] = 1.0f;
    g_unk029f82b0[11] = 1.0f;
    g_unk029f82b0[15] = 1.0f;
    g_unk029f82b0[14] = -10.0f;
    n = (obj->count + 7) / 8;
    sz = (((obj->count + 7) / 8) * 2 + 0xf) & ~0xf;
    {
      f32 *s = (f32 *)&g_unk009a6fd0;
      m[0] = s[0];
      m[1] = s[1];
      m[2] = s[2];
      m[3] = s[3];
      m[4] = s[4];
      m[5] = s[5];
      m[6] = s[6];
      m[7] = s[7];
      m[8] = s[8];
      m[9] = s[9];
      m[10] = s[10];
      m[11] = s[11];
      m[12] = s[12];
      m[13] = s[13];
      m[14] = s[14];
      m[15] = s[15];
    }
    o = (Unk005909e0Obj *)Unk_00590970(g_unk029f557c);
    o->Add((i32)obj->buf30[(obj->flags74 >> 15) & 1], sz, 0, &obj->f3c, 4, 1,
           1);
    o->Add((i32)((Unk0072bd40Src *)obj->p78)->f12c, n, 0, &obj->count, 4, 1, 0);
    o->Add((i32)obj->f44, obj->f3c << 5, 0x100, &m, 0x40, 1, 0);
    o->Add((i32)g_unk029f82b0, 0x40, 0, &g_unk00897c08, 4, 1, 0);
    ((Unk005909b0Obj *)o)->Fn();
  }
}

typedef struct ani3_playheader_s {
  i32 magic;
  i16 node_count; // 0x04
} ANI3_PLAYHEADER;

// The InstSurfEntry44 table entry (nuinstsurfgeom_gen.cpp).
struct InstSurfEntry44 {
  void *key;
  u32 pad4;
  i32 matrix_count; // 0x08
  u32 padc[2];
  NUMTX *matrices; // 0x14
  u32 pad18[3];
  i32 frame_stamp; // 0x24
  u32 pad28;
};

InstSurfEntry44 *FUN_0070a1e0(void *key);
extern "C" void NuMemFreeFn(void *addr, const char *file, int line);
void NuMtxSetIdentity(numtx_s *m);
extern "C" f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
extern "C" void NuVecCross(nuvec_s *out, const nuvec_s *left,
                           const nuvec_s *right);
void ANI_Ani3ExtractAllNodeCurves(ANI3_PLAYHEADER *anim, f32 frame, f32 *values,
                                  i32 node, char *curve_mask);
extern i32 g_unk009a2478;

struct IsgKey;
i32 NuInstSurfGeom_Add(IsgKey *format);
i32 Unk_0070a0a0(void *key);
i32 FUN_0070a220(IsgKey *format, void *palette, void *morph);
InstSurfEntry44 *FUN_0070a3e0(void *key);

// FUNCTION: LEGOBATMAN 0x0072bf30
i32 Unk_0072bf30(IsgKey *format) { return NuInstSurfGeom_Add(format); }

// FUNCTION: LEGOBATMAN 0x0072bf40
i32 Unk_0072bf40(void *key) { return Unk_0070a0a0(key); }

// FUNCTION: LEGOBATMAN 0x0072bf50
i32 Unk_0072bf50(IsgKey *format, void *palette, void *morph) {
  return FUN_0070a220(format, palette, morph);
}

// FUNCTION: LEGOBATMAN 0x0072bf60
InstSurfEntry44 *Unk_0072bf60(void *key) { return FUN_0070a3e0(key); }

// from saga-pc nu2api/nu3d_includes.cpp (NuInstSurfGeom::EvalAnim)
// FUNCTION: LEGOBATMAN 0x0072bf70
i32 FUN_0072bf70(void *format, ANI3_PLAYHEADER *animation, f32 frame) {
  if (format == NULL) {
    return 0;
  }
  i32 matrix_count = 1;
  if (animation != NULL) {
    matrix_count = animation->node_count + 1;
  }
  InstSurfEntry44 *geometry = FUN_0070a1e0(format);
  if (geometry == NULL) {
    return 0;
  }
  if (matrix_count > geometry->matrix_count) {
    if (geometry->matrices != NULL) {
      NuMemFreeFn(geometry->matrices,
                  SOURCE_DIR "\\nu2api\\nu3d\\nuinstsurfgeom_gen.cpp", 0x159);
    }
    geometry->matrix_count = matrix_count;
    geometry->matrices = (NUMTX *)NuMemAllocFn(
        matrix_count * 3 * sizeof(NUMTX),
        SOURCE_DIR "\\nu2api\\nu3d\\nuinstsurfgeom_gen.cpp", 0x15c);
    if (geometry->matrices == NULL) {
      geometry->matrix_count = 0;
      return 0;
    }
  }
  NuMtxSetIdentity(&geometry->matrices[0]);
  NuMtxSetIdentity(&geometry->matrices[1]);
  NuMtxSetIdentity(&geometry->matrices[2]);
  if (g_unk009a2478 != 0 && geometry->frame_stamp < (i32)nuapi.frame_count &&
      animation != NULL) {
    for (i32 node = 0; node < animation->node_count; ++node) {
      f32 curves[9];
      ANI_Ani3ExtractAllNodeCurves(animation, frame, curves, node, NULL);
      for (i32 axis = 0; axis < 3; ++axis) {
        NUVEC basis[3];
        basis[2].x = curves[axis * 3];
        basis[2].y = curves[axis * 3 + 1];
        basis[2].z = curves[axis * 3 + 2];
        basis[0].x = 1.0f;
        basis[0].y = basis[0].z = 0.0f;
        NuVecNorm(&basis[2], &basis[2]);
        NuVecCross(&basis[1], &basis[2], &basis[0]);
        NuVecNorm(&basis[1], &basis[1]);
        NuVecCross(&basis[0], &basis[1], &basis[2]);
        NuMtxSetIdentity(&geometry->matrices[(node + 1) * 3 + axis]);
        geometry->matrices[(node + 1) * 3 + axis].m00 = basis[0].x;
        geometry->matrices[(node + 1) * 3 + axis].m01 = basis[0].y;
        geometry->matrices[(node + 1) * 3 + axis].m02 = basis[0].z;
        geometry->matrices[(node + 1) * 3 + axis].m10 = basis[1].x;
        geometry->matrices[(node + 1) * 3 + axis].m11 = basis[1].y;
        geometry->matrices[(node + 1) * 3 + axis].m12 = basis[1].z;
        geometry->matrices[(node + 1) * 3 + axis].m20 = basis[2].x;
        geometry->matrices[(node + 1) * 3 + axis].m21 = basis[2].y;
        geometry->matrices[(node + 1) * 3 + axis].m22 = basis[2].z;
      }
    }
  }
  return 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0072c1c0
void NuAnimInit(i32 max_joints, VARIPTR *buffer, VARIPTR end) {
  ANI3_BUFFER *header;
  buildBitCountTable();
  MaxAnimJoints = max_joints;

  header = (ANI3_BUFFER *)((buffer->addr + 15u) & ~15u);
  buffer->addr = ((buffer->addr + 15u) & ~15u) + sizeof(ANI3_BUFFER);
  header->joints = (ANI3_JOINT *)((buffer->addr + 15u) & ~15u);
  buffer->addr =
      ((buffer->addr + 15u) & ~15u) + (u32)max_joints * sizeof(ANI3_JOINT);
  header->joint_flags = buffer->u8_ptr;
  buffer->addr += (u32)max_joints;
  header->max_joints = (i16)max_joints;
  header->joint_count = 0;
  globalbuffer = header;
}

// GLOBAL: LEGOBATMAN 0x029ee878
extern i32 g_unk029ee878;

// FUNCTION: LEGOBATMAN 0x00728430
i32 NuTexRegisterDimensions(NUNATIVETEX *tex) {
  for (i32 i = 0; i < g_unk029ee878; i++) {
    if (g_unk029f1884[i] == NULL) {
      g_unk029f1884[i] = tex;
      return i + 1;
    }
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x029f4644
extern struct nulst_s *g_unk029f4644;

struct nulst_s *NuLstCreateBuff(int count, int size, VARIPTR *buffer,
                                VARIPTR end, int alignment);

// FUNCTION: LEGOBATMAN 0x00727f50
void NuMtlInitOverride(int count, VARIPTR *buffer, VARIPTR *end) {
  g_unk029f4644 = NuLstCreateBuff(count, 0xc, buffer, *end, 0x10);
}

// GLOBAL: LEGOBATMAN 0x029f3ee0
extern i32 NuAnimDataBitCountInitialized;
void FUN_0070b740(u32 *a, u32 param, u32 unused);

struct AnimFixHdr0072c390 {
  u32 magic;
  i16 curve_count;
  i16 node_count;
  char pad8[4];
  u32 curves;      // 0x0c
  u32 curve_types; // 0x10
  u32 node_flags;  // 0x14
};
struct AnimFixKeys0072c390 {
  u32 key_mask;
  u32 key_offsets;
  u32 key_data;
};
static inline void AnimFixReloc0072c390(u32 &value, u32 delta) {
  value = value != 0 ? value + delta : 0;
}

struct Fix0072c220C {
  int w0;
  u32 w4;
  u32 *w8;
  char c;
};
struct Fix0072c220B {
  int cnt;
  char pad4[4];
  u32 *arr;
};
struct Fix0072c220A {
  char pad0[4];
  u32 w4;
  i32 cnt;
  u32 *tab;
};

// FUNCTION: LEGOBATMAN 0x0072c220
Fix0072c220A *FUN_0072c220(Fix0072c220A *a, u32 base) {
  if (NuAnimDataBitCountInitialized == 0) {
    buildBitCountTable();
  }
  if (a != NULL) {
    a = (Fix0072c220A *)((u32)a + base);
  } else {
    a = 0;
  }
  a->w4 = a->w4 ? a->w4 + base : 0;
  a->tab = a->tab ? (u32 *)((u32)a->tab + base) : 0;
  if (a->tab != NULL) {
    for (i32 i = 0; i < a->cnt; i++) {
      u32 *t = &a->tab[i];
      *t = a->tab[i] ? *t + base : 0;
      if (a->tab[i] != 0) {
        Fix0072c220B *b = (Fix0072c220B *)a->tab[i];
        b->arr = b->arr ? (u32 *)((u32)b->arr + base) : 0;
        if (b->arr != NULL) {
          for (i32 j = 0; j < b->cnt; j++) {
            u32 *u = &b->arr[j];
            *u = b->arr[j] ? *u + base : 0;
            if (b->arr[j] != 0) {
              Fix0072c220C *c = (Fix0072c220C *)b->arr[j];
              c->w4 = c->w4 ? c->w4 + base : 0;
              c->w8 = c->w8 ? (u32 *)((u32)c->w8 + base) : 0;
              if (c->w8 != NULL) {
                for (i32 k = 0; k < c->c; k++) {
                  u32 *v = &c->w8[k];
                  *v = c->w8[k] ? *v + base : 0;
                  if (c->w8[k] != 0) {
                    u32 *d = (u32 *)c->w8[k];
                    d[1] = d[1] ? d[1] + base : 0;
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  return a;
}

// FUNCTION: LEGOBATMAN 0x0072c390
AnimFixHdr0072c390 *FUN_0072c390(AnimFixHdr0072c390 *data, u32 delta,
                                 i32 external_delta, u32 flags) {
  AnimFixHdr0072c390 *anim;
  AnimFixKeys0072c390 **slot;
  i32 curve_count;
  i32 curve_index;

  if (NuAnimDataBitCountInitialized == 0) {
    buildBitCountTable();
  }
  data = data != NULL ? (AnimFixHdr0072c390 *)((u32)data + delta) : NULL;
  anim = data;
  if (anim != NULL) {
    if ((anim->magic & 0xffffff00) == 0x414e4900) {
      if (external_delta != 0) {
        FUN_0070b740((u32 *)anim, delta, flags);
      } else {
        FUN_0070b740((u32 *)anim, (u32)anim, flags);
      }
      return anim;
    }
    anim->curves = anim->curves != 0 ? anim->curves + delta : 0;
    anim->curve_types = anim->curve_types != 0 ? anim->curve_types + delta : 0;
    anim->node_flags = anim->node_flags != 0 ? anim->node_flags + delta : 0;
    curve_count = anim->node_count * anim->curve_count;
    for (curve_index = 0; curve_index < curve_count; ++curve_index) {
      if (*((u8 *)(anim->curve_types + (u32)curve_index)) != 0) {
        slot = &((AnimFixKeys0072c390 **)anim->curves)[curve_index];
        AnimFixReloc0072c390(*(u32 *)slot, delta);
        AnimFixKeys0072c390 *keys = *slot;
        keys->key_mask = (*slot)->key_mask ? keys->key_mask + delta : 0;
        keys = *slot;
        keys->key_offsets =
            keys->key_offsets != 0 ? keys->key_offsets + delta : 0;
        keys = *slot;
        keys->key_data = keys->key_data != 0 ? keys->key_data + delta : 0;
      }
    }
  }
  return anim;
}

i32 NuFileReadInt(int file);
f32 NuFileReadFloat(int file);
u8 NuFileReadUnsignedChar(int file);

struct AnimSharedCurve0072c4a0 {
  u32 pad0;
  u8 *key_data;  // 0x04
  i32 key_count; // 0x08
  u32 padc;
};
struct AnimCurveSet0072c4a0 {
  i32 constant_count; // 0x00
  f32 *constants;     // 0x04
  void **curves;      // 0x08
  signed char count;  // 0x0c
};
struct AnimChunk0072c4a0 {
  i32 curve_set_count;                  // 0x00
  i32 shared_curve_count;               // 0x04
  AnimCurveSet0072c4a0 **curve_sets;    // 0x08
  void *curve_data;                     // 0x0c
  AnimSharedCurve0072c4a0 *shared_data; // 0x10
};
struct AnimData0072c4a0 {
  f32 duration;               // 0x00
  char *name;                 // 0x04
  i32 chunk_count;            // 0x08
  AnimChunk0072c4a0 **chunks; // 0x0c
  AnimChunk0072c4a0 *chunk_data[1];
};

typedef struct nuanimcurveset_s NUANIMCURVESET;
NUANIMCURVESET *NuAnimCurveSetCreate(int curve_count);

#define NUANIM_FILE SOURCE_DIR "\\nu2api\\nu3d\\nuanim_gen.cpp"

// Stand-ins for 0x0070b1f0 and 0x0070b240 (live in nuanim_gen.cpp): the
// original inlines both into NuAnimDataRead.
static inline AnimChunk0072c4a0 *AnimChunkCreate0072c4a0(int curve_set_count) {
  AnimChunk0072c4a0 *chunk = (AnimChunk0072c4a0 *)NuMemAllocFn(
      sizeof(AnimChunk0072c4a0), NUANIM_FILE, 0x51d);
  memset(chunk, 0, sizeof(AnimChunk0072c4a0));
  chunk->curve_set_count = curve_set_count;
  chunk->curve_sets = (AnimCurveSet0072c4a0 **)NuMemAllocFn(
      curve_set_count * sizeof(void *), NUANIM_FILE, 0x521);
  memset(chunk->curve_sets, 0, curve_set_count * sizeof(void *));
  return chunk;
}

static inline AnimData0072c4a0 *AnimDataCreate0072c4a0(int chunk_count) {
  unsigned int size = chunk_count * sizeof(void *) + 0x10;
  AnimData0072c4a0 *animation =
      (AnimData0072c4a0 *)NuMemAllocFn(size, NUANIM_FILE, 0x530);
  memset(animation, 0, size);
  animation->chunks = animation->chunk_data;
  animation->chunk_count = chunk_count;
  return animation;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0072c4a0
void *_NuAnimDataRead(int file) {
  char *name;
  i32 name_size;
  f32 duration;
  AnimData0072c4a0 *animation;
  i32 chunk_index;

  if (NuAnimDataBitCountInitialized == 0) {
    buildBitCountTable();
  }

  name_size = NuFileReadInt(file);
  if (name_size != 0) {
    name = (char *)NuMemAllocFn(name_size, NUANIM_FILE, 0x4b4);
    NuFileRead(file, name, name_size);
  } else {
    name = NULL;
  }

  duration = NuFileReadFloat(file);
  animation = AnimDataCreate0072c4a0(NuFileReadInt(file));
  animation->duration = duration;
  animation->name = name;

  for (chunk_index = 0; chunk_index < animation->chunk_count; ++chunk_index) {
    i32 curve_set_count = NuFileReadInt(file);
    AnimChunk0072c4a0 *chunk;
    i32 count;
    i32 set_index;
    AnimSharedCurve0072c4a0 *shared_cursor;
    u8 *curve_data_cursor;

    animation->chunks[chunk_index] = AnimChunkCreate0072c4a0(curve_set_count);
    chunk = animation->chunks[chunk_index];
    chunk->curve_set_count = curve_set_count;

    count = NuFileReadInt(file);
    if (count != 0) {
      chunk->curve_data = NuMemAllocFn(count * 0x10, NUANIM_FILE, 0x4ce);
      NuFileRead(file, chunk->curve_data, count * 0x10);
    } else {
      chunk->curve_data = NULL;
    }
    curve_data_cursor = (u8 *)chunk->curve_data;

    count = NuFileReadInt(file);
    if (count != 0) {
      chunk->shared_data = (AnimSharedCurve0072c4a0 *)NuMemAllocFn(
          count * 0x10, NUANIM_FILE, 0x4db);
      NuFileRead(file, chunk->shared_data, count * 0x10);
    } else {
      chunk->shared_data = NULL;
    }

    for (set_index = 0; set_index < curve_set_count; ++set_index) {
      i32 curve_count = (signed char)NuFileReadUnsignedChar(file);
      if (curve_count != 0) {
        i32 curve_index;
        chunk->curve_sets[set_index] =
            (AnimCurveSet0072c4a0 *)NuAnimCurveSetCreate(curve_count);
        chunk->curve_sets[set_index]->constant_count = NuFileReadInt(file);
        for (curve_index = 0; curve_index < chunk->curve_sets[set_index]->count;
             ++curve_index) {
          chunk->curve_sets[set_index]->constants[curve_index] =
              NuFileReadFloat(file);
        }
      }
    }

    shared_cursor = chunk->shared_data;
    for (set_index = 0; set_index < chunk->curve_set_count; ++set_index) {
      i32 curve_index;
      if (chunk->curve_sets[set_index] == NULL) {
        continue;
      }
      for (curve_index = 0; curve_index < chunk->curve_sets[set_index]->count;
           ++curve_index) {
        AnimCurveSet0072c4a0 *curve_set = chunk->curve_sets[set_index];
        if (curve_set->constants[curve_index] == (f64)FLT_MAX) {
          AnimSharedCurve0072c4a0 *shared_curve = shared_cursor;
          curve_set->curves[curve_index] = shared_curve;
          ++chunk->shared_curve_count;
          shared_curve->key_data = curve_data_cursor;
          curve_data_cursor += (u32)shared_curve->key_count << 4;
          ++shared_cursor;
        }
      }
    }
  }
  return animation;
}

struct Unk007325c0Sub {
  char pad0[0x110];
  i32 f110;
};
struct Unk007325c0Obj {
  i32 *ids;
  i32 count;
  NUNATIVETEX **tex;
  char pad0c[0x40 - 0xc];
  Unk007325c0Sub **p40;
  char pad44[0x64 - 0x44];
  i32 key;
  char pad68[0x110 - 0x68];
  i32 f110;
};
void FUN_006f0f50(struct Unk6f0f50Arg *arg);
void FUN_00712d80(i32 key);
void FUN_00720900(struct NUDISPLAY_LIST_VIEW *sc);
struct Unk00731950List;
void FUN_00731a50(Unk00731950List *list);

// Here, not with its neighbours in unk_00734e80.cpp: NuTexDestroy is inlined
// and its texture table is this file's static (one unit in the original).
// FUNCTION: LEGOBATMAN 0x007325c0
void NuGScnRemove(nugscn_s *obj_) {
  Unk007325c0Obj *obj = (Unk007325c0Obj *)obj_;
  if (obj->key != 0) {
    FUN_00712d80(obj->key);
  }
  FUN_00731a50((Unk00731950List *)obj);
  for (i32 i = 0; i < obj->count; i++) {
    if (obj->tex[i]->ref_count >= 0) {
      NuTexDestroy(obj->ids[i]);
    }
  }
  if (obj->p40 != 0) {
    for (i32 i = 0; obj->p40[i] != 0; i++) {
      FUN_00720900((struct NUDISPLAY_LIST_VIEW *)obj->p40[i]->f110);
    }
  }
  FUN_00720900((struct NUDISPLAY_LIST_VIEW *)obj->f110);
  FUN_006f0f50((struct Unk6f0f50Arg *)obj);
}

// FUNCTION: LEGOBATMAN 0x00732690
void NuHGobjDestroy(void *obj) { NuGScnRemove((nugscn_s *)obj); }

struct InitMtl {
  u32 pad0[0x40 / 4];
  u32 f0 : 4;
  u32 f4 : 8;
  u32 f12 : 2;
  u32 f14 : 2;
  u32 f16 : 16;
  u8 pad44[0x2c0 - 0x44];
  u16 version;
};
// GLOBAL: LEGOBATMAN 0x029edb64
extern InitMtl *g_defaultMtl29edb64;
extern InitMtl *g_unk029de420;
// GLOBAL: LEGOBATMAN 0x029e3c5c
extern InitMtl *g_unk029e3c5c;
void FUN_006fce60(u32 *buffer);

// Here, not with its neighbours in unk_00734e80.cpp: it shares the static pool
// globals with FUN_00727b60 (one unit in the original).
// FUNCTION: LEGOBATMAN 0x007349e0
void FUN_007349e0(u32 *buffer, i32 material_count) {
  MtlShaderDescBlob desc2d;
  MtlShaderDescBlob desc3d;
  InitMtl *material;
  FUN_006fce60(buffer);
  g_unk029f189c = material_count;
  u32 addr = *buffer;
  g_unk029ee864 = (u8 *)((addr + 15u) & ~15u);
  *buffer = ((addr + 15u) & ~15u) + material_count * sizeof(InitMtl);
  InitMtl *pool = (InitMtl *)((addr + 15u) & ~15u);
  memset(pool, 0, material_count * sizeof(InitMtl));
  g_unk029de420 = (InitMtl *)FUN_00727b60(1, 1, numtl_renderplane);
  g_unk029e3c5c = (InitMtl *)FUN_00727b60(1, 1, numtl_renderplane);
  g_defaultMtl29edb64 = (InitMtl *)FUN_00727b60(0, 1, numtl_renderplane);
  g_defaultMtl29edb64->f14 = 3;
  memset(&desc2d, 0, sizeof(desc2d));
  desc2d.default_scale = 1.0f;
  desc2d.vertex_format |= 0x40101;
  desc2d.layer_flags |= 0x1000;
  desc2d.flags = 0x1000;
  desc2d.diffuse_map_ids[0] = 0;
  desc2d.diffuse_colours[0] = 0xffffffff;
  memset(&desc3d, 0, sizeof(desc3d));
  desc3d.layer_flags |= 0x1000;
  desc3d.default_scale = 1.0f;
  desc3d.vertex_format |= 0x101;
  desc3d.flags = 0x1000;
  desc3d.diffuse_map_ids[0] = 0;
  desc3d.diffuse_colours[0] = 0xffffffff;
  NuMtlSetShaderDesc((MtlColourView *)g_defaultMtl29edb64, &desc2d);
  NuMtlSetShaderDesc((MtlColourView *)g_unk029de420, &desc3d);
  g_unk029e3c5c->f14 = 1;
  g_unk029e3c5c->f0 = 1;
  g_unk029e3c5c->f12 = 2;
  material = g_defaultMtl29edb64;
  NuMtlUpdatePS((NUMTL *)material);
  ++material->version;
  material = g_unk029de420;
  NuMtlUpdatePS((NUMTL *)material);
  ++material->version;
  material = g_unk029e3c5c;
  NuMtlUpdatePS((NUMTL *)material);
  ++material->version;
}

// GLOBAL: LEGOBATMAN 0x00969630
extern "C" extern struct numtx_s vumtx_identity;
