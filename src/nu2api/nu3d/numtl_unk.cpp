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
extern i32 NuFileRead(i32 file, void *buf, i32 size);
#include <float.h>
#include <stddef.h>

extern const i32 g_unk00897670 = 0x400;
extern const i32 g_unk00897674 = 0x400;
extern const i32 g_unk00897680 = 2;
int g_unk_009a6280 = 16777215;
f32 FrameMaterialAnimationSpeed = 1.0f;
f32 PostShadowSymmetricCorners[8][4] = {
    {-1.0f, -1.0f, -1.0f, 1.0f}, {-1.0f, 1.0f, -1.0f, 1.0f},
    {1.0f, 1.0f, -1.0f, 1.0f},   {1.0f, -1.0f, -1.0f, 1.0f},
    {-1.0f, -1.0f, 1.0f, 1.0f},  {-1.0f, 1.0f, 1.0f, 1.0f},
    {1.0f, 1.0f, 1.0f, 1.0f},    {1.0f, -1.0f, 1.0f, 1.0f},
};
f32 PostShadowPositiveCorners[8][4] = {
    {-1.0f, -1.0f, 0.0f, 1.0f}, {-1.0f, 1.0f, 0.0f, 1.0f},
    {1.0f, 1.0f, 0.0f, 1.0f},   {1.0f, -1.0f, 0.0f, 1.0f},
    {-1.0f, -1.0f, 1.0f, 1.0f}, {-1.0f, 1.0f, 1.0f, 1.0f},
    {1.0f, 1.0f, 1.0f, 1.0f},   {1.0f, -1.0f, 1.0f, 1.0f},
};
f32 g_unk009a6620[4] = {1.0f, 1.0f, 0.0f, 0.0f};
f32 g_unk009a6630 = 1.5f;
f32 g_unk009a6650 = 1.0f;  // saga: PostBlurHighOutputBias
f32 g_unk009a6654 = -0.5f; // saga: PostBlurHighInputBias
f32 PostShadowPlaneExtrusion = 120.0f;
NUVEC debris_box_corners[8] = {{-0.2f, -0.2f, -0.05f}, {0.2f, -0.2f, -0.05f},
                               {-0.2f, 0.2f, -0.05f},  {0.2f, 0.2f, -0.05f},
                               {-0.5f, -0.5f, 0.8f},   {0.5f, -0.5f, 0.8f},
                               {-0.5f, 0.5f, 0.8f},    {0.5f, 0.5f, 0.8f}};
i32 g_unk009a6750 = 1; // saga: PCShadowSurfaceSamplingEnabled

extern "C" void NuMtlUpdatePS(NUMTL *mtl);

struct Unk00692fe0Shader;
void NuShaderManagerReleaseShader(Unk00692fe0Shader *shader);
extern "C" void *NuShaderManagerRetrieveShader(const void *desc,
                                               const void *material);
extern "C" void *NuShaderManagerRetrieveShaderVariant(const void *desc,
                                                      const void *material,
                                                      i32 variant);
i32 FUN_007a4600(i32 a, i32 b);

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
extern "C" void NuRndrAnglesBetweenPoints(NUVEC *direction, f32 *pitch,
                                          f32 *yaw) {
  *yaw = (f32)NuAtan2D(direction->x, direction->z);
  *pitch = (f32)NuAtan2D(-direction->y, NuFsqrt(direction->x * direction->x +
                                                direction->z * direction->z));
}

void FUN_00727690(NUVEC *v, f32 a, f32 b) {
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

void FUN_00727740(NUVEC *direction) {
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
  FUN_00727690(direction, angles.x, angles.y);
  for (i = 0; i < 8; i++) {
    i32 angle = i * 0x10000 / 8;
    g_NumtlUnk_29f1968[i].x = NuSinApprox(angle + 0x4000);
    g_NumtlUnk_29f1968[i].y = -NuSinApprox(angle);
    g_NumtlUnk_29f1968[i].z = 0.0f;
    FUN_00727690(&g_NumtlUnk_29f1968[i], angles.x, angles.y);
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

extern struct PC_HG_SHADOW_PACKET PCShadowPackets[280];
extern i32 PCShadowPacketCount;
extern i32 g_unk029f1b14;

struct Unk7258a0Cyl;
struct Unk727280Face;
struct nuvec4_s;
void FUN_007258a0(Unk7258a0Cyl *cylinder, NUMTX *matrix, NUVEC *offset);
void FUN_00726b30(NUVEC *axes, NUMTX *matrix, NUVEC *offset, f32 near_value,
                  f32 far_value);
void FUN_00727280(NUMTX *matrix, Unk727280Face *face, nuvec4_s *verts,
                  NUVEC *light);

void FUN_00727830(i32 unused0, i32 unused1) {
  NUVEC offset;
  f32 near_value;
  f32 far_value;
  f32 distance;
  f32 low;
  f32 high;
  i32 visible = 0;
  g_unk029f1b14 = 0;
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
        FUN_00727740(&offset);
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
        FUN_00727740(&offset);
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
        FUN_007258a0((Unk7258a0Cyl *)(((Unk29e6960Packet *)PCShadowPackets)[i]
                                          .cylinders +
                                      j * 0x40),
                     &((Unk29e6960Packet *)PCShadowPackets)[i].matrix, &offset);
      }
    }
    if (((Unk29e6960Packet *)PCShadowPackets)[i].ellipses != NULL) {
      for (i32 j = 0;
           j < ((Unk29e6960Packet *)PCShadowPackets)[i].ellipse_count; j++) {
        FUN_00726b30(
            (NUVEC *)(((Unk29e6960Packet *)PCShadowPackets)[i].ellipses +
                      j * 0x30),
            &((Unk29e6960Packet *)PCShadowPackets)[i].matrix, &offset, low,
            high);
      }
    }
    if (((Unk29e6960Packet *)PCShadowPackets)[i].edges != NULL) {
      for (i32 j = 0; j < ((Unk29e6960Packet *)PCShadowPackets)[i].edge_count;
           j++) {
        FUN_00727280(
            &((Unk29e6960Packet *)PCShadowPackets)[i].matrix,
            (Unk727280Face *)((Unk29e6960Packet *)PCShadowPackets)[i].edges[0],
            (nuvec4_s *)((Unk29e6960Packet *)PCShadowPackets)[i].edges[1],
            &offset);
      }
    }
  }
}

// The material fields set by the defaults below (saga-pc NUMTL).
struct Unk_00727ac0_Mtl {
  u8 pad0[0x40];
  u32 attribs;  // 0x40
  u32 attribs2; // 0x44
  u8 pad48[0x54 - 0x48];
  f32 diffuse_r, diffuse_g, diffuse_b; // 0x54
  u8 pad60[0x70 - 0x60];
  f32 opacity; // 0x70
};

static void Nu3dIncludesMtlSetDefaults(Unk_00727ac0_Mtl *mtl) {
  mtl->diffuse_r = 1.0f;
  mtl->diffuse_g = 1.0f;
  mtl->diffuse_b = 1.0f;
  mtl->opacity = 1.0f;
  mtl->attribs = (mtl->attribs & 0xbf9e2fd0) | 0x3f962010;
  mtl->attribs2 |= 0x10;
}

void NuMtlUpdate(NUMTL *mtl) {
  NuMtlUpdatePS(mtl);
  mtl->version++;
}

NuDynamicLight g_dynamicLights[20];

struct NUMTL_PS;
void NuMtlCreatePS(NUMTL_PS *mtl, i32 is_3d);
extern i32 g_unk029f35f4;

// The material pool and its size. Only NuMtlInitEx (0x00734990) and the
// allocator below use them; both compile to the original only with them private
// to the file.
static i32 g_unk029f089c = 0;
Blk8 g_unk029f0920 = {0};
numoviegrabinfo_s g_unk029f0940 = {0};
static TbView *g_timeBarTable[16] = {0};

// The word at NUMTL_PS +0x1f0.
struct MtlPSFlags1f0 {
  u32 lo : 18;
  u32 is_2d : 1;
  u32 hi : 13;
};

// An entry of the material pool at 0x029ed864.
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
void FUN_006fce30(...);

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
extern InitMtl *g_defaultMtl29edb64;
extern InitMtl *g_unk029dd420;

void FUN_00734990(u32 *buffer, i32 material_count) {
  MtlShaderDescBlob desc2d;
  MtlShaderDescBlob desc3d;
  InitMtl *material;
  FUN_006fce30(buffer);
  g_unk029f089c = material_count;
  u32 addr = *buffer;
  g_unk029ed864 = (u8 *)((addr + 15u) & ~15u);
  *buffer = ((addr + 15u) & ~15u) + material_count * sizeof(InitMtl);
  InitMtl *pool = (InitMtl *)((addr + 15u) & ~15u);
  memset(pool, 0, material_count * sizeof(InitMtl));
  g_unk029dd420 = (InitMtl *)FUN_00727b10(1, 1, numtl_renderplane);
  g_unk029e2c5c = (InitMtl *)FUN_00727b10(1, 1, numtl_renderplane);
  g_defaultMtl29edb64 = (InitMtl *)FUN_00727b10(0, 1, numtl_renderplane);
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
  NuMtlSetShaderDesc((MtlColourView *)g_unk029dd420, &desc3d);
  g_unk029e2c5c->f14 = 1;
  g_unk029e2c5c->f0 = 1;
  g_unk029e2c5c->f12 = 2;
  material = g_defaultMtl29edb64;
  NuMtlUpdatePS((NUMTL *)material);
  ++material->version;
  material = g_unk029dd420;
  NuMtlUpdatePS((NUMTL *)material);
  ++material->version;
  material = g_unk029e2c5c;
  NuMtlUpdatePS((NUMTL *)material);
  ++material->version;
}

static __declspec(noinline) NUMTL_PS *FUN_00727b10(i32 is_3d, i32 count,
                                                   u32 plane) {
  MtlPoolEntry *next = NULL;
  MtlPoolEntry *mtl = NULL;
  i32 i;
  for (i = 0; i < count; ++i) {
    i32 j;
    mtl = NULL;
    for (j = 0; j < g_unk029f089c; ++j) {
      if ((((MtlPoolEntry *)g_unk029ed864)[j].in_use) == 0 &&
          ((MtlPoolEntry *)g_unk029ed864)[j].display_list == NULL) {
        mtl = &((MtlPoolEntry *)g_unk029ed864)[j];
        break;
      }
    }
    if (mtl == NULL) {
      NuErrorUnk006fce80();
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
      NuThreadCriticalSectionBegin(g_unk029f35f4);
      if (PCDisplaySceneList.new_material_count == 0x80) {
        NuErrorUnk006fce80();
      } else {
        PCDisplaySceneList
            .new_materials[PCDisplaySceneList.new_material_count++] =
            (NUMTL_PS *)mtl;
        NuThreadCriticalSectionEnd(g_unk029f35f4);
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

static NUMTL_PS *FUN_00727c70(VARIPTR *buffer, VARIPTR buffer_end, i32 is_3d) {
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
    NuThreadCriticalSectionBegin(g_unk029f35f4);
    if (PCDisplaySceneList.new_material_count == 0x80) {
      NuErrorUnk006fce80();
    } else {
      PCDisplaySceneList.new_materials[PCDisplaySceneList.new_material_count] =
          m;
      PCDisplaySceneList.new_material_count++;
      NuThreadCriticalSectionEnd(g_unk029f35f4);
    }
  } else {
    *(u32 *)(b + 0x44) |= 0x800000;
  }
  ((MtlPSFlags1f0 *)(b + 0x1f0))->is_2d = is_3d == 0;
  NuMtlCreatePS(m, is_3d);
  return m;
}

// from saga-pc nu2api/nu3d_includes.cpp
NUMTL *NuMtlCreate(i32 count) {
  return (NUMTL *)FUN_00727b10(0, count, numtl_renderplane);
}

// from saga-pc nu2api/nu3d_includes.cpp
NUMTL *NuMtlCreateEx(i32 count, u32 plane) {
  return (NUMTL *)FUN_00727b10(0, count, plane);
}

// from saga-pc nu2api/nu3d_includes.cpp
NUMTL *NuMtlCreate3D(i32 count) {
  return (NUMTL *)FUN_00727b10(1, count, numtl_renderplane);
}

// from saga-pc nu2api/nu3d_includes.cpp
NUMTL *NuMtlCreateEx3D(i32 count, u32 plane) {
  return (NUMTL *)FUN_00727b10(1, count, plane);
}

// from saga-pc nu2api/nu3d_includes.cpp
NUMTL_PS *NuMtlCreateBuff(i32 count, VARIPTR *buffer, VARIPTR buffer_end) {
  return FUN_00727c70(buffer, buffer_end, 0);
}

NUMTL_PS *NuMtlCreateBuff3D(i32 count, VARIPTR *buffer, VARIPTR buffer_end) {
  return FUN_00727c70(buffer, buffer_end, 1);
}

void SetUnk009a6284(f32 v) { FrameMaterialAnimationSpeed = v; }

// The parts of a special that NuMtlSpecialSetUV walks.
struct MtlChain00727e60 {
  u8 pad0[0x30];
  MtlChain00727e60 *next; // 0x30
};
struct DisplayList00727e60 {
  u8 pad0[0x50];
  MtlChain00727e60 **materials; // 0x50
};
struct Scene00727eb0 {
  u8 pad0[0x110];
  DisplayList00727e60 *display_list; // 0x110
};
struct ClipObject00727e60 {
  i32 material_count;
  i32 *material_ids;
};
struct DisplaySpecial00727e60 {
  u8 pad0[0xb0];
  ClipObject00727e60 *clip_objects; // 0xb0
};
struct HSpecial00727e60 {
  Scene00727eb0 *scene;
  void *special;
  DisplaySpecial00727e60 *display_special;
};

// from saga-pc nu2api/nu3d_includes.cpp
i32 NuMtlSpecialSetUV(HSpecial00727e60 *special, f32 u, f32 v) {
  if (special->scene != NULL) {
    DisplayList00727e60 *scene = special->scene->display_list;
    ClipObject00727e60 *object = special->display_special->clip_objects;
    for (i32 i = 0; i < object->material_count; ++i) {
      MtlChain00727e60 *material = scene->materials[object->material_ids[i]];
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

extern "C" i32 NuMtlSetCurrentRenderPlane(i32 render_plane) {
  if (render_plane >= 0x18 || render_plane < 0)
    NuErrorUnk006fce80();
  i32 previous_render_plane = numtl_renderplane;
  numtl_renderplane = render_plane;
  return previous_render_plane;
}

void SetUnk009a6280(int v) { g_unk_009a6280 = v; }
Unk00723d50Entry g_unk029e5520[16] = {0};

struct nulst_s;
struct nulstnode_s;
nulstnode_s *NuLstGetNext(nulst_s *list, nulstnode_s *node);
void NuLstFree(nulstnode_s *node);
struct Unk71fe40Obj;
void NuDisplayListDestroyMtl(Unk71fe40Obj *obj);
struct nulst_s *NuLstCreateBuff(int count, int size, VARIPTR *buffer,
                                VARIPTR end, int alignment);

void NuMtlInitOverride(int count, VARIPTR *buffer, VARIPTR *end) {
  g_unk029f3644 = NuLstCreateBuff(count, 0xc, buffer, *end, 0x10);
}
struct MtlVarRec {
  MtlFlags *material;
  void *original;
};

struct Unk728000Obj {
  char pad[0x1f0];
  int key;
};
struct Unk728000Node {
  Unk728000Obj *obj;
  void *tag;
};
void FUN_00727f30(Unk728000Obj *a, void *b);

nulstnode_s *NuLstAlloc(nulst_s *list);
struct Unk727f30Mtl {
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
struct Unk727f30Node {
  Unk727f30Mtl *mtl;
  Unk727f30Mtl *src;
  i32 key;
};

static void FUN_00727f30(Unk728000Obj *a, void *b) {
  Unk727f30Mtl *src = (Unk727f30Mtl *)b;
  Unk727f30Node *node = (Unk727f30Node *)NuLstAlloc(g_unk029f3644);
  Unk727f30Mtl *m = (Unk727f30Mtl *)FUN_00727b10(1, 1, numtl_renderplane);
  node->mtl = m;
  node->src = src;
  node->key = ((Unk727f30Mtl *)a)->key;
  i32 t2c = node->mtl->f2c;
  i32 t28 = node->mtl->f28;
  *node->mtl = *src;
  if (src->key != ((Unk727f30Mtl *)a)->key) {
    node->mtl->s1f4 = 0;
    node->mtl->s1f6 = 0;
    node->mtl->key = ((Unk727f30Mtl *)a)->key;
  }
  node->mtl->f2c = t2c;
  node->mtl->f28 = t28;
  *(u16 *)node->mtl |= 1;
  node->mtl->f2bc = FUN_007a4600(node->mtl->key, 0);
  Unk727f30Mtl *u = node->mtl;
  NuMtlUpdatePS((NUMTL *)u);
  u->s2c0 += 1;
}

Unk728000Obj *FUN_00728000(Unk728000Obj *a, void *b) {
  for (;;) {
    Unk728000Node *n = (Unk728000Node *)NuLstGetNext(g_unk029f3644, 0);
    while (n != 0) {
      if (n->tag == b && n->obj->key == a->key) {
        return n->obj;
      }
      n = (Unk728000Node *)NuLstGetNext(g_unk029f3644, (nulstnode_s *)n);
    }
    FUN_00727f30(a, b);
  }
}

void NuMtlDestroy(MtlFlags *material) {
  if (0) {
    // Called somewhere in this object and optimised out; where isn't known.
    Nu3dIncludesMtlSetDefaults(0);
  }
  material->in_use = 0;
  NuDisplayListDestroyMtl((Unk71fe40Obj *)material);
  MtlVarRec *entry = (MtlVarRec *)NuLstGetNext(g_unk029f3644, 0);
  while (entry != 0) {
    MtlVarRec *next =
        (MtlVarRec *)NuLstGetNext(g_unk029f3644, (nulstnode_s *)entry);
    if (entry->original == material) {
      entry->material->in_use = 0;
      NuDisplayListDestroyMtl((Unk71fe40Obj *)entry->material);
      NuLstFree((nulstnode_s *)entry);
    }
    entry = next;
  }
}
void NuTexInitExPS(void);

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

void NuTexInitEx(VARIPTR *buffer, i32 count) {
  NUNATIVETEX **list;
  i32 *order;
  u32 a;
  g_unk029ed878 = count;
  a = buffer->addr + 3;
  list = (NUNATIVETEX **)(a & ~3u);
  g_unk029f0884 = list;
  buffer->addr = (a & ~3u) + count * sizeof(*list);
  memset(list, 0, count * sizeof(*list));
  a = buffer->addr + 3;
  order = (i32 *)(a & ~3u);
  g_unk029f0aac = order;
  buffer->addr = (a & ~3u) + count * sizeof(*order);
  memset(order, 0, count * sizeof(*order));
  g_unk029e5510 = 0;
  ((void (*)(VARIPTR *))NuTexInitExPS)(buffer);
}

// Empty in the retail build (lives in pc/nutex_pc.cpp).
void NuTexUnk006e62e0(void *out, void *arg, f32 a, f32 b, f32 c, f32 d, f32 e);

void FUN_00728190(void *out, void *arg, f32 a, f32 b, f32 c, f32 d, f32 e) {
  NuTexUnk006e62e0(out, arg, a, b, c, d, e);
}

i32 NuTexCreateNative(NUNATIVETEX *tex) {
  if (tex == NULL) {
    return 0;
  }
  for (i32 i = 0; i < g_unk029ed878; i++) {
    if (g_unk029f0884[i] == NULL) {
      i32 *ids = g_unk029f0aac;
      g_unk029f0884[i] = tex;
      i32 n = g_unk029e5510;
      ids[i] = n;
      g_unk029e5510 = n + 1;
      NuTexCreatePS(tex);
      return i + 1;
    }
  }
  return 0;
}

i32 NuTexGetWidth(i32 tex_id) {
  NUNATIVETEX *tex = g_unk029f0884[tex_id - 1];
  return tex->width;
}

i32 NuTexGetHeight(i32 tex_id) {
  NUNATIVETEX *tex = g_unk029f0884[tex_id - 1];
  return tex->height;
}

NUNATIVETEX *NuTextureGetDimensions(i32 tex_id) {
  if (tex_id <= 0)
    return 0;
  return g_unk029f0884[tex_id - 1];
}

void NuTexAddReference(i32 tex_id, NUGSCN *scene) {
  if (tex_id <= 0)
    return;
  NUNATIVETEX *tex = g_unk029f0884[tex_id - 1];
  if (tex != 0) {
    tex->ref_count++;
  }
}

void NuTexRemoveReference(i32 tex_id) {
  NUNATIVETEX *tex = NuTextureGetDimensions(tex_id);
  if (tex != 0) {
    --tex->ref_count;
  }
}
void *FUN_006f3860(i32 id);

void NuTexDestroyId(i32 texture_id) {
  if (texture_id == 0) {
    return;
  }
  if (NuTexGetRefCount(texture_id) != -1) {
    void *render_texture = FUN_006f3860(texture_id);
    if (render_texture != 0) {
      NuEffectTexDestroy((struct nueffecttex_s *)render_texture);
    }
    NuTexDestroyPS(
        (nunativetex_s *)(((NuTexDim734b80 **)g_unk029f0884)[texture_id - 1]));
  }
  ((NuTexDim734b80 **)g_unk029f0884)[texture_id - 1] = 0;
}

i32 NuTexGetRefCount(i32 tex_id) {
  NUNATIVETEX *tex = NuTextureGetDimensions(tex_id);
  if (tex != 0) {
    return tex->ref_count;
  }
  return 0;
}

int FUN_007282f0(Unk00731710Scene *scene, int id) {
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
  for (index = 0; index != g_unk029ed878; ++index) {
    NUNATIVETEX *texture = g_unk029f0884[index];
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
    if (same && (u32)g_unk029f0aac[index] > latest) {
      id = index + 1;
      latest = g_unk029f0aac[index];
    }
  }
  if (id != 0) {
    NuTexAddReference(id, 0);
    scene->table[slot] = id;
  }
  return id;
}

i32 NuTexRegisterDimensions(NUNATIVETEX *tex) {
  for (i32 i = 0; i < g_unk029ed878; i++) {
    if (g_unk029f0884[i] == NULL) {
      g_unk029f0884[i] = tex;
      return i + 1;
    }
  }
  return 0;
}

void NuTexDestroy(i32 tex_id) {
  i32 index = tex_id - 1;
  if (NuTexGetRefCount(tex_id) <= 0) {
    NuTexDestroyPS(g_unk029f0884[index]);
    g_unk029f0884[index] = 0;
  } else {
    NUNATIVETEX *texture = g_unk029f0884[index];
    if (texture != 0) {
      --texture->ref_count;
    }
  }
}
extern void NudxFw_D3DBeginCriticalSection(void);
extern void NudxFw_D3DEndCriticalSection(void);
extern "C" nueffecttex_s *NuEffectTexCreate2D(i32 width, i32 height, i32 levels,
                                              i32 format, i32 usage);
struct Unk006fa600Src;
i32 FUN_006fa600(Unk006fa600Src *src);

void FUN_00728460(i32 a, i32 b) {
  Unk_006e4760(a, b);
  i32 w = g_d3dCoreGrab.parameters.back_buffer_width;
  i32 h = g_d3dCoreGrab.parameters.back_buffer_height;
  NudxFw_D3DBeginCriticalSection();
  nueffecttex_s *tex = NuEffectTexCreate2D(w, h, 1, 1, 1);
  NudxFw_D3DEndCriticalSection();
  Unk_006e4770();
  FUN_006fa600((Unk006fa600Src *)tex);
}

f32 g_unk009a6828 = 1.0f;
f32 g_unk009a682c = 1.0f;
unsigned char g_dynamicLightsInit = 0;
NUVEC g_unk02a0fc68[256] = {0};
NUMTX g_unk02a10868 = {0};
NUMTX g_unk02a108a8 = {0};
f32 g_unk02a10910[16] = {0};
