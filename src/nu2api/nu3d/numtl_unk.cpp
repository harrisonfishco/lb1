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
#include "nugscn_unk.h"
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
#include "pc/numtl_pc_unk.h"
extern "C" void *NuMemAllocFn(int size, const char *file, int line);
extern i32 NuFileRead(i32 file, void *buf, i32 size);
#include <float.h>
#include <stddef.h>

// GLOBAL: LEGOBATMAN 0x00897bf0
extern const i32 g_unk00897bf0 = 0x400;
// GLOBAL: LEGOBATMAN 0x00897bf4
extern const i32 g_unk00897bf4 = 0x400;
// GLOBAL: LEGOBATMAN 0x00897c00
extern const i32 g_unk00897c00 = 2;
// GLOBAL: LEGOBATMAN 0x00897c08
extern const i32 g_unk00897c08 = 1;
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
// GLOBAL: LEGOBATMAN 0x029f1884
static NUNATIVETEX **g_unk029f1884 = 0;

// FUNCTION: LEGOBATMAN 0x00727f40
void SetUnk009a7280(int v) { g_unk_009a7280 = v; }
// GLOBAL: LEGOBATMAN 0x029ee878
extern i32 g_unk029ee878;
// GLOBAL: LEGOBATMAN 0x029f1aac
static i32 *g_unk029f1aac = 0;
// GLOBAL: LEGOBATMAN 0x029e6510
static i32 g_unk029e6510 = 0;
void NuTexCreatePS(NUNATIVETEX *tex);

struct nulst_s;
struct nulstnode_s;
nulstnode_s *NuLstGetNext(nulst_s *list, nulstnode_s *node);
void NuLstFree(nulstnode_s *node);
struct Unk71fe90Obj;
void NuDisplayListDestroyMtl(Unk71fe90Obj *obj);
struct nulst_s *g_unk029f4644;
struct nulst_s *NuLstCreateBuff(int count, int size, VARIPTR *buffer,
                                VARIPTR end, int alignment);

// FUNCTION: LEGOBATMAN 0x00727f50
void NuMtlInitOverride(int count, VARIPTR *buffer, VARIPTR *end) {
  g_unk029f4644 = NuLstCreateBuff(count, 0xc, buffer, *end, 0x10);
}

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
  u8 padc[0x110 - 0xc];
  i32 *p110;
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
