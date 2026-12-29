// nu2api/nu3d/unk_006f3b70.cpp: camera clip tests, special objects and scene
// flushing; part of nu3d_pc_includes.cpp. File name unproven.

#define CLIP_CODE(code, v, far_clip)                                           \
  {                                                                            \
    if ((v).z < global_camera.near_clip)                                       \
      (code) |= 0x20;                                                          \
    if ((v).z > (far_clip))                                                    \
      (code) |= 0x10;                                                          \
    if ((v).x < -(v).z * zx)                                                   \
      (code) |= 1;                                                             \
    if ((v).x > (v).z * zx)                                                    \
      (code) |= 2;                                                             \
    if ((v).y < -(v).z * zy)                                                   \
      (code) |= 8;                                                             \
    if ((v).y > (v).z * zy)                                                    \
      (code) |= 4;                                                             \
  }

// FUNCTION: LEGOBATMAN 0x006f2490
i32 NuCameraClipTestExtents(NUVEC *min, NUVEC *max, NUMTX *world, f32 far_clip,
                            i32 clip_screen) {
  NUVEC corners[8];
  NUVEC transformed[8];
  u8 codes[8];
  i32 i;

  if (PCClipExtentsEnabled == 0) {
    return 1;
  }
  if (clip_screen != 0) {
    Unk_006e40d0();
    for (;;) {
    }
  }
  if (far_clip == 0.0f) {
    far_clip = global_camera.far_clip_override != 0.0f
                   ? global_camera.far_clip_override
                   : global_camera.far_clip;
  }
  if (world == 0 || world == &numtx_identity) {
    clip_test_mtx = vmtx;
  } else {
    NuMtxMul(&clip_test_mtx, world, &vmtx);
  }

  ClipFarLimits[3] = far_clip;
  ClipFarLimits[2] = far_clip;
  ClipFarLimits[1] = far_clip;
  ClipFarLimits[0] = far_clip;
  if (CpuHasSse == 0) {
    corners[0].x = min->x;
    corners[0].y = min->y;
    corners[0].z = min->z;
    corners[1].x = max->x;
    corners[1].y = max->y;
    corners[1].z = max->z;
    corners[2].x = min->x;
    corners[2].y = min->y;
    corners[2].z = max->z;
    corners[3].x = max->x;
    corners[3].y = max->y;
    corners[3].z = min->z;
    corners[4].x = min->x;
    corners[4].y = max->y;
    corners[4].z = min->z;
    corners[5].x = min->x;
    corners[5].y = max->y;
    corners[5].z = max->z;
    corners[6].x = max->x;
    corners[6].y = min->y;
    corners[6].z = min->z;
    corners[7].x = max->x;
    corners[7].y = min->y;
    corners[7].z = max->z;
    NuVecMtxTransformBlock(transformed, corners, &clip_test_mtx, 8);
    memset(codes, 0, sizeof(codes));
    for (i = 0; i < 8; i++) {
      CLIP_CODE(codes[i], transformed[i], far_clip);
    }
    if ((codes[0] & codes[1] & codes[2] & codes[3] & codes[4] & codes[5] &
         codes[6] & codes[7]) != 0) {
      return 0;
    }
    return (codes[0] | codes[1] | codes[2] | codes[3] | codes[4] | codes[5] |
            codes[6] | codes[7]) != 0
               ? 2
               : 1;
  } else {
    u32 *outcode = clip_outcode_workspace_prefix;
    ClipCornerBlocks[0].x[0] = min->x;
    ClipCornerBlocks[0].y[0] = min->y;
    ClipCornerBlocks[0].z[0] = min->z;
    ClipCornerBlocks[0].x[1] = max->x;
    ClipCornerBlocks[0].y[1] = max->y;
    ClipCornerBlocks[0].z[1] = max->z;
    ClipCornerBlocks[0].x[2] = min->x;
    ClipCornerBlocks[0].y[2] = min->y;
    ClipCornerBlocks[0].z[2] = max->z;
    ClipCornerBlocks[0].x[3] = max->x;
    ClipCornerBlocks[0].y[3] = max->y;
    ClipCornerBlocks[0].z[3] = min->z;
    ClipCornerBlocks[1].x[0] = min->x;
    ClipCornerBlocks[1].y[0] = max->y;
    ClipCornerBlocks[1].z[0] = min->z;
    ClipCornerBlocks[1].x[1] = min->x;
    ClipCornerBlocks[1].y[1] = max->y;
    ClipCornerBlocks[1].z[1] = max->z;
    ClipCornerBlocks[1].x[2] = max->x;
    ClipCornerBlocks[1].y[2] = min->y;
    ClipCornerBlocks[1].z[2] = min->z;
    ClipCornerBlocks[1].x[3] = max->x;
    ClipCornerBlocks[1].y[3] = min->y;
    ClipCornerBlocks[1].z[3] = max->z;
    PCVecMtxTransformClipBlocks(ClipTransformedBlocks, ClipCornerBlocks,
                                &clip_test_mtx, 8, outcode);
    if ((clip_outcode_workspace_prefix[0] & clip_outcode_workspace_prefix[1] &
         clip_outcode_workspace_prefix[2] & clip_outcode_workspace_prefix[3] &
         clip_outcode_workspace_prefix[4] & clip_outcode_workspace_prefix[5] &
         clip_outcode_workspace_prefix[6] & clip_outcode_workspace_prefix[7]) !=
        0) {
      return 0;
    }
    return (clip_outcode_workspace_prefix[0] |
            clip_outcode_workspace_prefix[1] |
            clip_outcode_workspace_prefix[2] |
            clip_outcode_workspace_prefix[3] |
            clip_outcode_workspace_prefix[4] |
            clip_outcode_workspace_prefix[5] |
            clip_outcode_workspace_prefix[6] |
            clip_outcode_workspace_prefix[7]) != 0
               ? 2
               : 1;
  }
}

#include "../numath/numtx_api.h"
#include "../numath/nuplane.h"
#include "../numath/nurand.h"
#include "../numath/nutrig.h"
#include "../numath/nutrig_unk.h"
i32 FUN_0073c990(f32 v);
// GLOBAL: LEGOBATMAN 0x029d1278
extern f32 g_unk029d1278;
// GLOBAL: LEGOBATMAN 0x00b0bab0
extern f32 g_unk00b0bab0;
// GLOBAL: LEGOBATMAN 0x00b0baf8
extern f32 g_unk00b0baf8;
// GLOBAL: LEGOBATMAN 0x00b1bf6c
extern f32 g_unk00b1bf6c;

// FUNCTION: LEGOBATMAN 0x006f2ae0
void Unk_006f2ae0(i32 value) { PCClipExtentsEnabled = value; }

struct CameraSavedState {
  NUCAMERA camera;
  NUMTX view;
  NUMTX projection;
  NUMTX screen;
  NUMTX view_projection;
  NUMTX view_projection_scissor;
  NUMTX view_projection_viewport;
  NUMTX viewport;
  NUMTX view_projection_screen;
  NUMTX projection_screen;
  i32 effects;
  f32 zx;
  f32 zy;
  f32 zxs;
  f32 zys;
  char pad2c0[0x150];
};
// GLOBAL: LEGOBATMAN 0x029df990
extern CameraSavedState CameraSavedStates[];
// GLOBAL: LEGOBATMAN 0x029f3fb4
extern i32 g_unk029f3fb4;
// GLOBAL: LEGOBATMAN 0x029f3fb0
extern i32 g_unk029f3fb0;
// GLOBAL: LEGOBATMAN 0x029e3c6c
extern f32 g_unk029e3c6c;
// GLOBAL: LEGOBATMAN 0x029edc9c
extern f32 g_unk029edc9c;
extern NUMTX g_unk009a6fd0;
// GLOBAL: LEGOBATMAN 0x009a6f90
extern NUMTX g_unk009a6f90;
// GLOBAL: LEGOBATMAN 0x009a7090
extern NUMTX g_unk009a7090;
// GLOBAL: LEGOBATMAN 0x009a70d0
extern NUMTX g_unk009a70d0;
// GLOBAL: LEGOBATMAN 0x009a7110
extern NUMTX g_unk009a7110;
i32 NuAtan2D(f32 dx, f32 dy);

// FUNCTION: LEGOBATMAN 0x006f2af0
void FUN_006f2af0(i32 handle) {
  i32 index = handle - 1;
  if (index < g_unk029f3fb4) {
    CameraSavedState *state = &CameraSavedStates[index];
    global_camera = state->camera;
    vmtx = state->view;
    g_unk009a6f10 = state->projection;
    *(NUMTX *)((u8 *)&g_unk009a6f90) = state->screen;
    g_unk009a6fd0 = state->view_projection;
    vpc_sci_mtx = state->view_projection_scissor;
    vpc_vport_mtx = state->view_projection_viewport;
    g_unk009a7090 = state->viewport;
    g_unk009a70d0 = state->view_projection_screen;
    g_unk009a7110 = state->projection_screen;
    g_unk029f3fb0 = state->effects;
    zx = state->zx;
    zy = state->zy;
    g_unk029e3c6c = state->zxs;
    g_unk029edc9c = state->zys;
    NuAtan2D(-global_camera.mtx.m20, -global_camera.mtx.m22);
  }
}

// FUNCTION: LEGOBATMAN 0x006f2c20
u8 *Unk_006f2c20(void) { return ((u8 *)&g_unk009a6f90); }

// FUNCTION: LEGOBATMAN 0x006f2c30
void NuMtxSetPerspectiveUnk(f32 *m, f32 fov, f32 aspect, f32 n, f32 f) {
  fov = (f32)((f64)fov * 0.5);
  i32 angle = (i32)((f64)fov * 10430.3779296875);
  fov = NuCosApprox(angle);
  fov = fov / NuSinApprox(angle);
  f = f / (f - n);
  f32 cot = fov;
  f32 q = f;
  memset(m, 0, 0x40);
  m[0] = cot * aspect;
  m[5] = cot;
  m[10] = q;
  m[11] = 1.0f;
  m[14] = -q * n;
  f32 *g = (f32 *)&g_unk009a6f10;
  g[0] *= g_unk029d1278;
  g[5] *= g_unk00b0bab0;
  g[8] = g_unk00b1bf6c;
  g[9] = g_unk00b0baf8;
}

// FUNCTION: LEGOBATMAN 0x006f2d00
void NuMtxSetOrthoUnk(f32 *m, f32 a, f32 b, f32 n, f32 f) {
  f32 r = 1.0f / (f - n);
  f32 q = n;
  n = r;
  m[0] = (f32)(2.0 / a);
  m[4] = 0.0f;
  m[8] = 0.0f;
  m[12] = 0.0f;
  m[1] = 0.0f;
  f = a * b;
  m[5] = 2.0f / f;
  m[9] = 0.0f;
  m[13] = 0.0f;
  m[2] = 0.0f;
  m[6] = 0.0f;
  m[10] = n;
  m[14] = -q * r;
  m[3] = 0.0f;
  m[7] = 0.0f;
  m[11] = 0.0f;
  m[15] = 1.0f;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006f2d80
i32 NuCameraClipTestExtentsDefault(NUVEC *min, NUVEC *max) {
  return NuCameraClipTestExtents(min, max, NuCameraGetClippingMtx(), 0.0f, 0);
}

NUHGOBJ_EVAL *NuGHGRead(char *, VARIPTR *, VARIPTR);

struct Unk006f2db0Obj {
  char pad[0x1f4];
  i32 f1f4;
  i32 pad1f8;
  i32 f1fc;
};

// FUNCTION: LEGOBATMAN 0x006f2db0
i32 Unk_006f2db0(Unk006f2db0Obj *obj) {
  if (obj->f1f4 >= 4) {
    return obj->f1fc != 0;
  }
  return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006f2dd0
NUHGOBJ_EVAL *fun_00604b80(VARIPTR *buffer, char *name) {
  VARIPTR end;
  end.addr = 0xffffffff;
  return NuGHGRead(name, buffer, end);
}

#define NUHGOBJ_POI_NO_JOINT 0xff

void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006f2df0
void NuHGobjPOILocalMtxFromIX(NUHGOBJ_EVAL *object, u8 index, NUMTX *joints,
                              NUMTX *result) {
  NUHGOBJ_POI *poi = &object->points[index];
  if (poi->joint_index == NUHGOBJ_POI_NO_JOINT) {
    *result = poi->matrix;
  } else {
    NuMtxMulVU0(result, &poi->matrix, &joints[poi->joint_index]);
  }
}

// FUNCTION: LEGOBATMAN 0x006f2e40
void Unk_006f2e40(void) {}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006f2e50
i32 NuHGobjRndr(NUHGOBJ_EVAL *object, NUMTX *matrix, i32 count, i16 *layers) {
  __declspec(align(16)) NUMTX matrices[256];
  NuHGobjEval(object, 0, NULL, matrices);
  return NuHGobjRndrMtxDwa(object, matrix, count, layers, matrices, NULL, 0);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006f2ea0
NUHGOBJ_POI *NuHGobjGetPOI(NUHGOBJ_EVAL *object, u8 index) {
  if (index < object->point_index_count) {
    index = object->point_index_map[index];
    if (index != 0xff) {
      return &object->points[index];
    }
  }
  return NULL;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006f2ee0
i32 fun_00604c90(void) { return 16; }

struct Unk006f2ef0Elem {
  char pad0[0x90];
};
struct Unk006f2ef0 {
  Unk006f2ef0Elem *At(i32 index);
};

// FUNCTION: LEGOBATMAN 0x006f2ef0
Unk006f2ef0Elem *Unk006f2ef0::At(i32 index) {
  return (Unk006f2ef0Elem *)this + index;
}

struct Unk006f2f00 {
  u32 f0;
  u32 f4;
  Unk006f2f00(u32 a, u32 b);
  bool SameF4(const Unk006f2f00 &other) const;
};

// FUNCTION: LEGOBATMAN 0x006f2f00
Unk006f2f00::Unk006f2f00(u32 a, u32 b) {
  f0 = b;
  f4 = a;
}

// FUNCTION: LEGOBATMAN 0x006f2f20
bool Unk006f2f00::SameF4(const Unk006f2f00 &other) const {
  return f4 == other.f4;
}

struct Unk006f2f40 {
  u32 f0;
  u32 f4;
  Unk006f2f40(const Unk006f2f40 &other);
};

// FUNCTION: LEGOBATMAN 0x006f2f40
Unk006f2f40::Unk006f2f40(const Unk006f2f40 &other) {
  f0 = other.f0;
  f4 = other.f4;
}

struct Unk006f2f60 {
  u32 f0;
  u32 f4;
  Unk006f2f60(u32 a, u32 b);
  bool SameF4(const Unk006f2f60 &other) const;
};

// FUNCTION: LEGOBATMAN 0x006f2f60
Unk006f2f60::Unk006f2f60(u32 a, u32 b) {
  f0 = b;
  f4 = a;
}

// FUNCTION: LEGOBATMAN 0x006f2f80
bool Unk006f2f60::SameF4(const Unk006f2f60 &other) const {
  return f4 == other.f4;
}

struct Unk006f2fa0 {
  u32 f0;
  u32 f4;
  Unk006f2fa0(const Unk006f2fa0 &other);
};

// FUNCTION: LEGOBATMAN 0x006f2fa0
Unk006f2fa0::Unk006f2fa0(const Unk006f2fa0 &other) {
  f0 = other.f0;
  f4 = other.f4;
}

extern "C" void __cdecl _invalid_parameter_noinfo(void);

// FUNCTION: LEGOBATMAN 0x006f3350
template POST_VERTEX_SHADER_CACHE_ENTRY *
std::_Allocate<POST_VERTEX_SHADER_CACHE_ENTRY>(
    unsigned int, POST_VERTEX_SHADER_CACHE_ENTRY *);

// FUNCTION: LEGOBATMAN 0x006f33b0
template POST_PIXEL_SHADER_CACHE_ENTRY *
std::_Allocate<POST_PIXEL_SHADER_CACHE_ENTRY>(unsigned int,
                                              POST_PIXEL_SHADER_CACHE_ENTRY *);

struct Unk6e4dd0Tex;

// GLOBAL: LEGOBATMAN 0x00969630
extern "C" struct numtx_s vumtx_identity;

struct UnkRenderTexFilter;

struct UnkRenderTexWrap;

void NuEffectTexDestroy(nueffecttex_s *t_);

// GLOBAL: LEGOBATMAN 0x00b09808
extern i32 PCDeviceSamplerInvalidation[16][2];

struct nunativetex_s *NuTextureGetDimensions(i32 tex_id);

struct Unk6e5060Out;

// the effect texture usage matching the back buffer format

extern void PCGraphicsResizeEffectTexture(Unk6e4dd0Tex *texture, i32 width,
                                          i32 height, i32 levels);

// SYNTHETIC: LEGOBATMAN 0x006f3b60 NuMainFilterGen::~NuMainFilterGen
// SYNTHETIC: LEGOBATMAN 0x006fa8b0 NuMainFilter::`scalar deleting destructor'

// GLOBAL: LEGOBATMAN 0x029dcc10
extern u8 g_pc_surface_registry_init;

// GLOBAL: LEGOBATMAN 0x029dccb4
extern i32 PCFogEnabled;

// GLOBAL: LEGOBATMAN 0x029dcc40
extern void *g_unk029dcc40;
void MovieGrab_CreateQuadVB(void);
void FUN_006f4b90(void);

struct CD3DCoreGrab;
// GLOBAL: LEGOBATMAN 0x009d08d0
extern CD3DCoreGrab g_d3dCoreGrab;
// GLOBAL: LEGOBATMAN 0x029dcc24
extern i32 g_unk029dcc24;
extern "C" void NuVpSubmit(const void *viewport);

// GLOBAL: LEGOBATMAN 0x009a18f0
VtxElem g_unk009a18f0[7] = {{0, 0, 3},           {1, 0, 3, 0, 0, 1},
                            {1, 16, 3, 0, 0, 2}, {1, 32, 3, 0, 0, 3},
                            {1, 48, 3, 0, 0, 4}, {1, 64, 3, 0, 0, 5},
                            {255, 0, 17}};
struct Unk006e92e0Geom;
// GLOBAL: LEGOBATMAN 0x029f1b04
extern Unk006e92e0Geom *g_unk029f1b04;
struct PC_DYNAMIC_GEOMETRY;
// GLOBAL: LEGOBATMAN 0x029f1b14
extern PC_DYNAMIC_GEOMETRY *g_unk029f1b14;
struct Unk006e9c90Arg;
// GLOBAL: LEGOBATMAN 0x029f1b18
extern Unk006e9c90Arg *g_unk029f1b18;
// GLOBAL: LEGOBATMAN 0x029f1b1c
extern i32 g_unk029f1b1c;
// GLOBAL: LEGOBATMAN 0x029f1b38
extern nueffecttex_s *g_nuInstSurfGeomUnk029f1b38;
// GLOBAL: LEGOBATMAN 0x029f1b3c
extern nueffecttex_s *g_nuInstSurfGeomUnk029f1b3c;

struct PCEffectTexView;
void PCGraphicsSetSamplerTuple(u32 stage, const u32 *tuple);

extern void *g_nutex_029dcbec;
extern void *g_nutex_029dcbf0;

struct MovieGrabThreads;
extern MovieGrabThreads g_movieGrabThreads;

// GLOBAL: LEGOBATMAN 0x029f3ecc
extern Unk006f3fe0Out *g_nuInstSurfGeomUnk029f3ecc;
void NuVecScale(NUVEC *out, NUVEC *v, f32 s);
void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecMtxTransform(NUVEC *out, NUVEC *v, NUMTX *m);

i32 NuMovieGrabRunThreads(i32 start, i32 end, i32 minsz,
                          u32(__stdcall *)(void *));

struct UnkIBuf;

extern PC_EFFECT_SURFACE g_unk029dddd0;
extern PC_EFFECT_SURFACE g_unk029ddd94;

struct GRAPHICS_RENDER_TEXTURE;
// GLOBAL: LEGOBATMAN 0x029dcc2c
extern i32 g_unk029dcc2c;
extern "C" void NuVpSubmit(const void *viewport);

struct PartList_s;
void *FUN_006eb4c0(NUGLOBALRNDRSTATE *g);
void *FUN_006eb680(NUGLOBALRNDRSTATE *g);
void *FUN_006eb5c0(NUGLOBALRNDRSTATE *g);
void *FUN_006eb650(NUGLOBALRNDRSTATE *g);

struct Unk006f6410Obj;
struct Unk006effa0Dev;
// GLOBAL: LEGOBATMAN 0x029dcbf4
extern Unk006effa0Dev *g_rndr_29dcbf4;
extern void *g_unk029d106c;
// GLOBAL: LEGOBATMAN 0x029dcc60
extern i32 g_rndr_size_c;
// GLOBAL: LEGOBATMAN 0x029dcc64
extern i32 g_rndr_size_8;
extern i32 g_unk009a1a7c;
char *FUN_006930a0(void);
void FUN_006ec890(void);

// GLOBAL: LEGOBATMAN 0x029dcd1c
extern i32 NuDebrisVertexBufferSize;
// GLOBAL: LEGOBATMAN 0x029dcb08
extern unsigned int NuDebrisSystemBuffers[8];

// GLOBAL: LEGOBATMAN 0x029e3ae0
extern nuvpcurrent_s vpCurrent_29e3ae0;
struct VpDevView;
// GLOBAL: LEGOBATMAN 0x029edbb0
extern VpDevView vpDevice_29edbb0;
// GLOBAL: LEGOBATMAN 0x029de424
extern i32 vport_inval;
// GLOBAL: LEGOBATMAN 0x029f3f74
extern i32 PS2_REZ_W;
// GLOBAL: LEGOBATMAN 0x029f3f78
extern i32 PS2_REZ_H;

// GLOBAL: LEGOBATMAN 0x029dcbf0
extern void *g_nutex_029dcbf0;
struct PCEffectTexView;

void FUN_006f4d60(PartList_s *list, void *state);

struct Unk_VtObj2;
void FUN_005314f0(i32 a, i32 b, i32 c, i32 d, Unk_VtObj2 *o);

// GLOBAL: LEGOBATMAN 0x00b1ba88
Unk006f6660Entry g_unk00b1ba88[8] = {0};
// GLOBAL: LEGOBATMAN 0x029dcdb8
extern i32 g_unk029dcdb8;
// GLOBAL: LEGOBATMAN 0x029dcdbc
extern i32 g_unk029dcdbc;

void FUN_006964a0(char *, Unk006f6410Obj *);

// GLOBAL: LEGOBATMAN 0x0094e324
extern u8 PCDeviceStateCacheEnabled;
void FUN_006f9060(struct Unk6f9060Obj *obj);

struct NuTexMat16;
extern NuTexMat16 g_unk00b109d0;
// GLOBAL: LEGOBATMAN 0x029965b0
extern NUMTX g_unk029965b0;
extern i32 PCDeviceHardwareVertexProcessingPC;
void FUN_00692d10(i32 a, void *b);
i32 NuTexAnm_GetUnk009a6ea4();
void FUN_006ea4b0(struct Unk006ea520Obj *obj);

struct RndrMatView;
// GLOBAL: LEGOBATMAN 0x00b1ba7c
extern RndrMatView *g_rndr_mat_b1ba7c;
struct RndrTexState006ec890;
// GLOBAL: LEGOBATMAN 0x00b10a10
extern RndrTexState006ec890 *g_rndr_tex_state_last;
// GLOBAL: LEGOBATMAN 0x009a1960
extern i32 g_unk009a1960;
// GLOBAL: LEGOBATMAN 0x029dcd9c
extern i32 g_unk029dcd9c;
// GLOBAL: LEGOBATMAN 0x00b08080
struct NuTexMat16;
extern NuTexMat16 g_unk00b08080;
// GLOBAL: LEGOBATMAN 0x009a1e20
extern f32 g_unk009a1e20[4];
// GLOBAL: LEGOBATMAN 0x00b10a18
extern i32 dat_00b10a18[4][12];
// GLOBAL: LEGOBATMAN 0x009a18c8
extern i32 g_unk009a18c8;
struct Unk006ec850State;
// GLOBAL: LEGOBATMAN 0x009a18cc
extern Unk006ec850State g_unk009a18cc;

// GLOBAL: LEGOBATMAN 0x029965ac
extern u32 g_unk029965ac;
// GLOBAL: LEGOBATMAN 0x029dccb8
extern i32 g_unk029dccb8;

// Stand-ins for the fog setters NuRndrSetFog inlines (PCFogSetColour lives in
// nurndrstat_android_unk.cpp).

// GLOBAL: LEGOBATMAN 0x029dcc24
extern i32 g_unk029dcc24;

// GLOBAL: LEGOBATMAN 0x009a18e8
extern u32 g_unk009a18e8;
// GLOBAL: LEGOBATMAN 0x009a18ec
extern u32 g_unk009a18ec;

struct nushaderprogram_s;

// GLOBAL: LEGOBATMAN 0x029f3e5c
extern nueffecttex_s *g_unk029f3e5c; // the blur's work texture
// GLOBAL: LEGOBATMAN 0x029dcbfc
extern i32 g_unk029dcbfc; // program that clears the work texture's border

// SYNTHETIC: LEGOBATMAN 0x006f7ac0 NuMainFilter::~NuMainFilter

void NuMtxInvH(NUMTX *mi, const NUMTX *m0);
void NuMtxGetPerspectiveD3D(NUMTX *mtx, f32 *fovy, f32 *aspect, f32 *zNear,
                            f32 *zFar);
void NuMtxGetFrustumD3D(NUMTX *matrix, f32 *left, f32 *right, f32 *bottom,
                        f32 *top, f32 *z_near_out, f32 *z_far_out);
extern "C" float NuVecNorm(nuvec_s *out, nuvec_s *v);

// GLOBAL: LEGOBATMAN 0x00897c00
extern const i32 g_unk00897c00;

extern "C" f64 tan(f64 x);
void NuMtxGetPerspectiveD3D(NUMTX *mtx, f32 *fovy, f32 *aspect, f32 *zNear,
                            f32 *zFar);

// GLOBAL: LEGOBATMAN 0x029dcc1c
extern u32 g_unk029dcc1c;

struct GRAPHICS_RENDER_TEXTURE;

void NuVecMtxTransform(NUVEC *out, NUVEC *v, NUMTX *m);

// GLOBAL: LEGOBATMAN 0x029dcd24
extern DebrisVertex *NuDebrisVertexData;
// GLOBAL: LEGOBATMAN 0x029dcd30
extern i32 NuDebrisFrameVertexCount;

void NuMovieGrabClear(u32 flags, u32 color, f32 z);

// GLOBAL: LEGOBATMAN 0x009a1928
Unk6f9060Peel g_unk009a1928 = {0.1f, 1.35f, 20.0f, -1, -1, 50};
// GLOBAL: LEGOBATMAN 0x009a1940
Unk6f9060Peel g_unk009a1940 = {0.1f, 1.35f, 20.0f, -1, -1, 50};
// GLOBAL: LEGOBATMAN 0x009a18b8
extern f32 g_unk009a18b8;
// GLOBAL: LEGOBATMAN 0x029dcbcc
extern f32 g_unk029dcbcc;
// GLOBAL: LEGOBATMAN 0x029dcbd0
extern f32 g_unk029dcbd0;
// GLOBAL: LEGOBATMAN 0x00b109d0
struct NuTexMat16;
extern NuTexMat16 g_unk00b109d0;

// GLOBAL: LEGOBATMAN 0x009a2344
extern f32 g_unk009a2344;
// GLOBAL: LEGOBATMAN 0x0085caec
extern f32 g_unk0085caec;

static void Unk6f9820Bind1(Unk6f5590Tex *tex) {
  if (tex) {
    const u32 *tuple = tex->sampler;
    if ((u32)PCDeviceSamplerInvalidation[1][0] != tuple[0] ||
        (u32)PCDeviceSamplerInvalidation[1][1] != tuple[1]) {
      PCGraphicsSetSamplerTuple(1, tuple);
    }
    PCDeviceSetTexture(1, tex->tex);
  } else {
    PCDeviceSetTexture(1, 0);
  }
}

static __forceinline f32 Unk6f9820Abs(f32 f) {
  u32 u = *(u32 *)&f;
  u &= 0x7fffffff;
  return *(f32 *)&u;
}

// Defined after FUN_006f9060: a definition ahead of it changes its code.
// GLOBAL: LEGOBATMAN 0x029dddd0
extern PC_EFFECT_SURFACE g_unk029dddd0;
// GLOBAL: LEGOBATMAN 0x029ddd94
extern PC_EFFECT_SURFACE g_unk029ddd94;

extern Unk006f1ff0Entry *g_unk009a2010;

extern void (**CurrentItemTable)(void *);

// GLOBAL: LEGOBATMAN 0x0099af10
extern ShaderUniformRecord ShaderUniformRecords[118];

// GLOBAL: LEGOBATMAN 0x029dcd0c
extern NUMTX *g_unk029dcd0c; // NuRndr_DebrisRotMtxPtr
// GLOBAL: LEGOBATMAN 0x029dcd1c
extern i32 NuDebrisVertexBufferSize;
// GLOBAL: LEGOBATMAN 0x029dcd2c
extern DebrisPartHeader *NuDebrisLastHeader;
// GLOBAL: LEGOBATMAN 0x02996158
extern Unk_VtObj2 *NuDebrisVertexBuffers[];

struct nunativetex_s;

// GLOBAL: LEGOBATMAN 0x009a1a28
extern unsigned int NuDebrisIdealDynamicVBSize;
// GLOBAL: LEGOBATMAN 0x009a1a30
extern DLMtx g_unk009a1a30;
// GLOBAL: LEGOBATMAN 0x009a1a70
extern f32 NuPrimXScale;
// GLOBAL: LEGOBATMAN 0x009a1a74
extern f32 NuPrimYScale;
// GLOBAL: LEGOBATMAN 0x009a1a78
extern u32 g_unk009a1a78;
// GLOBAL: LEGOBATMAN 0x009a1a7c
extern i32 g_unk009a1a7c;
// GLOBAL: LEGOBATMAN 0x009a1db8
extern u8 g_unk009a1db8[32];
// GLOBAL: LEGOBATMAN 0x009a1dd8
extern u8 g_unk009a1dd8[32];
// GLOBAL: LEGOBATMAN 0x009a1df8
extern u8 g_unk009a1df8[40];
// GLOBAL: LEGOBATMAN 0x009a1e20
extern f32 g_unk009a1e20[4];
// GLOBAL: LEGOBATMAN 0x009a1e30
extern f32 g_unk009a1e30[4];
// GLOBAL: LEGOBATMAN 0x009a1e40
extern i32 PS2_VREZ_W;
// GLOBAL: LEGOBATMAN 0x009a1e44
extern i32 PS2_VREZ_H;
// GLOBAL: LEGOBATMAN 0x009a1e48
extern i32 g_unk009a1e48;
// GLOBAL: LEGOBATMAN 0x009a1e4c
extern i32 g_unk009a1e4c;
// GLOBAL: LEGOBATMAN 0x009a1e50
extern f32 g_unk009a1e50;
// GLOBAL: LEGOBATMAN 0x009a1e5c
extern i32 g_unk009a1e5c;
// GLOBAL: LEGOBATMAN 0x009a1e60
extern i32 g_unk009a1e60;
// GLOBAL: LEGOBATMAN 0x009a1e64
extern i32 g_unk009a1e64;
// GLOBAL: LEGOBATMAN 0x009a1e70
extern i32 g_unk009a1e70;
// GLOBAL: LEGOBATMAN 0x009a1e74
extern void (**CurrentItemTable)(void *);
// GLOBAL: LEGOBATMAN 0x009a2008
extern i32 PCClipExtentsEnabled;
// GLOBAL: LEGOBATMAN 0x009a2010
extern Unk006f1ff0Entry *g_unk009a2010;
// GLOBAL: LEGOBATMAN 0x009a2020
extern u32 ClipOutcodeMask32[4];
// GLOBAL: LEGOBATMAN 0x009a2030
extern u32 ClipOutcodeMask16[4];
// GLOBAL: LEGOBATMAN 0x009a2040
extern u32 ClipOutcodeMask1[4];
// GLOBAL: LEGOBATMAN 0x009a2050
extern u32 ClipOutcodeMask2[4];
// GLOBAL: LEGOBATMAN 0x009a2060
extern u32 ClipOutcodeMask8[4];
// GLOBAL: LEGOBATMAN 0x009a2070
extern u32 ClipOutcodeMask4[4];
// GLOBAL: LEGOBATMAN 0x009a2080
extern f32 ClipOutcodeMinusOne[4];
// GLOBAL: LEGOBATMAN 0x009a20a0
extern f32 ClipFarLimits[4];
// GLOBAL: LEGOBATMAN 0x009a2190
extern int g_nutex_unresolved_tid;
// GLOBAL: LEGOBATMAN 0x009a2194
extern i32 g_unk_009a2194;
// GLOBAL: LEGOBATMAN 0x009a21c0
extern i32 FrameShaderMaterialFirstCall;
// GLOBAL: LEGOBATMAN 0x009a21c4
extern u32 g_unk009a21c4[4];
// GLOBAL: LEGOBATMAN 0x009a21d4
extern i32 g_unk009a21d4;
// GLOBAL: LEGOBATMAN 0x009a227c
extern f32 g_unk009a227c;
// GLOBAL: LEGOBATMAN 0x009a2280
extern f32 g_unk009a2280;
// GLOBAL: LEGOBATMAN 0x009a2284
extern f32 g_unk009a2284;
// GLOBAL: LEGOBATMAN 0x009a2288
extern f32 g_unk009a2288;
// GLOBAL: LEGOBATMAN 0x009a228c
extern u8 g_unk009a228c;
// GLOBAL: LEGOBATMAN 0x009a2290
extern f32 g_unk009a2290;
// GLOBAL: LEGOBATMAN 0x009a2294
extern f32 g_unk009a2294;
// GLOBAL: LEGOBATMAN 0x009a22d4
extern f32 g_unk009a22d4;
// GLOBAL: LEGOBATMAN 0x009a22d8
extern char g_unk009a22d8;
// GLOBAL: LEGOBATMAN 0x009a22e0
extern f32 g_unk009a22e0;
// GLOBAL: LEGOBATMAN 0x029dcd20
extern unsigned int NuDebrisMaxVertexCount;
// GLOBAL: LEGOBATMAN 0x029dcd24
extern DebrisVertex *NuDebrisVertexData;
// GLOBAL: LEGOBATMAN 0x029dcd2c
extern DebrisPartHeader *NuDebrisLastHeader;
// GLOBAL: LEGOBATMAN 0x029dcd30
extern i32 NuDebrisFrameVertexCount;
// GLOBAL: LEGOBATMAN 0x029dcd34
extern struct Unk029dcd34 **g_unk029dcd34;
// GLOBAL: LEGOBATMAN 0x029dcd38
extern i32 g_unk029dcd38;
// GLOBAL: LEGOBATMAN 0x029dcd40
extern i32 g_unk029dcd40;
// GLOBAL: LEGOBATMAN 0x029dcd44
extern f32 NuPrimXBias;
// GLOBAL: LEGOBATMAN 0x029dcd48
extern f32 NuPrimYBias;
// GLOBAL: LEGOBATMAN 0x029dcd4c
extern u32 g_unk029dcd4c;
// GLOBAL: LEGOBATMAN 0x029dcd50
extern u32 g_unk029dcd50;
// GLOBAL: LEGOBATMAN 0x029dcd54
extern i32 g_unk029dcd54;
// GLOBAL: LEGOBATMAN 0x029dcd58
extern i32 g_unk029dcd58;
// GLOBAL: LEGOBATMAN 0x029dcd5c
extern i32 g_unk029dcd5c;
// GLOBAL: LEGOBATMAN 0x029dcd60
extern i32 g_unk029dcd60;
// GLOBAL: LEGOBATMAN 0x029dcd64
extern i32 g_unk029dcd64;
// GLOBAL: LEGOBATMAN 0x029dcd68
extern i32 g_unk029dcd68;
// GLOBAL: LEGOBATMAN 0x029dcd6c
extern i32 g_unk029dcd6c;
// GLOBAL: LEGOBATMAN 0x029dcd70
extern i32 g_unk029dcd70;
// GLOBAL: LEGOBATMAN 0x029dcd74
extern i32 g_unk029dcd74;
// GLOBAL: LEGOBATMAN 0x029dcd78
extern i32 g_unk029dcd78;
// GLOBAL: LEGOBATMAN 0x029dcd7c
extern i32 g_unk029dcd7c;
// GLOBAL: LEGOBATMAN 0x029dcd80
extern Unk6f5590Shaders *g_unk029dcd80;
// GLOBAL: LEGOBATMAN 0x029dcd84
extern i32 g_unk029dcd84;
// GLOBAL: LEGOBATMAN 0x029dcd88
extern i32 g_unk029dcd88;
// GLOBAL: LEGOBATMAN 0x029dcd8c
extern i32 g_unk029dcd8c;
// GLOBAL: LEGOBATMAN 0x029dcd90
extern i32 g_unk029dcd90;
// GLOBAL: LEGOBATMAN 0x029dcd94
extern i32 g_unk029dcd94;
// GLOBAL: LEGOBATMAN 0x029dcd9c
extern i32 g_unk029dcd9c;
// GLOBAL: LEGOBATMAN 0x029dcda4
extern f32 g_unk029dcda4;
// GLOBAL: LEGOBATMAN 0x029dcda8
extern f32 g_unk029dcda8;
// GLOBAL: LEGOBATMAN 0x029dcdac
extern u32 g_unk029dcdac;
// GLOBAL: LEGOBATMAN 0x029dcdb0
extern u32 g_unk029dcdb0;
// GLOBAL: LEGOBATMAN 0x029dcdb8
extern i32 g_unk029dcdb8;
// GLOBAL: LEGOBATMAN 0x029dcdbc
extern i32 g_unk029dcdbc;
// GLOBAL: LEGOBATMAN 0x029dcdd4
extern u32 g_unk029dcdd4;
// Scene upload buffer (nugscn_dlist.cpp): start / cursor / end of the
// temporary read buffer.
// GLOBAL: LEGOBATMAN 0x029dcdd8
extern u8 *g_unk029dcdd8;
// GLOBAL: LEGOBATMAN 0x029dcddc
extern u8 *g_unk029dcddc;
// GLOBAL: LEGOBATMAN 0x029dcde0
extern u8 *g_unk029dcde0;
// GLOBAL: LEGOBATMAN 0x029dcde8
extern struct nugscn_s *PCRegisteredNativeScenes[100];
// GLOBAL: LEGOBATMAN 0x029dcf80
extern NUVEC4BLOCK ClipCornerBlocks[2];
// GLOBAL: LEGOBATMAN 0x029dd000
extern NUVEC4BLOCK ClipTransformedBlocks[2];
// GLOBAL: LEGOBATMAN 0x029dd080
extern NuStaticPool<EffectNativeTex, 16> g_Unk029dd080;
// GLOBAL: LEGOBATMAN 0x029dd988
extern POST_SHADER_PROGRAM_POOL PostShaderProgramPool;
// GLOBAL: LEGOBATMAN 0x029ddd94
extern PC_EFFECT_SURFACE g_unk029ddd94;
// GLOBAL: LEGOBATMAN 0x029dddd0
extern PC_EFFECT_SURFACE g_unk029dddd0;
// GLOBAL: LEGOBATMAN 0x029dddf0
extern char g_unk029dddf0[128];
// GLOBAL: LEGOBATMAN 0x029de270
extern NUMTX g_unk029de270;
// GLOBAL: LEGOBATMAN 0x029de2b0
extern NUMTX g_unk029de2b0;
// GLOBAL: LEGOBATMAN 0x029de2f0
extern NUMTX g_unk029de2f0;
// GLOBAL: LEGOBATMAN 0x029de330
extern f32 g_rndr_f_29de330[4];
// GLOBAL: LEGOBATMAN 0x029de340
extern f32 FrameShaderMaterialAnimationTime;
// GLOBAL: LEGOBATMAN 0x029de348
extern DLMtx g_unk029de348;
// GLOBAL: LEGOBATMAN 0x029de388
extern DLMtx g_unk029de388;
// GLOBAL: LEGOBATMAN 0x029de3c8
extern char g_unk029de3c8;
// GLOBAL: LEGOBATMAN 0x029de3c9
extern char g_unk029de3c9;
// GLOBAL: LEGOBATMAN 0x029de420
extern InitMtl *g_unk029de420;
// GLOBAL: LEGOBATMAN 0x029de424
extern i32 vport_inval;
// GLOBAL: LEGOBATMAN 0x029de428
extern char g_texAnmVars[0x100][0x15];
// GLOBAL: LEGOBATMAN 0x029df928
extern i32 g_unk029df928;
// GLOBAL: LEGOBATMAN 0x029df92c
extern i32 g_unk029df92c;
// GLOBAL: LEGOBATMAN 0x029df930
extern NUMTX NuPortalLocalView;
// GLOBAL: LEGOBATMAN 0x029df970
extern unsigned char g_dynamicLightUsed[20];
// GLOBAL: LEGOBATMAN 0x029df984
extern u32 g_unk029df984;
// GLOBAL: LEGOBATMAN 0x029df988
extern i32 g_unk029df988;
// GLOBAL: LEGOBATMAN 0x029df98c
extern "C" extern "C" u32 nta_sig_old;
// GLOBAL: LEGOBATMAN 0x029df990
extern CameraSavedState CameraSavedStates[16];
// GLOBAL: LEGOBATMAN 0x029e3a90
extern i32 NuQFntCSModeStack[16];
// GLOBAL: LEGOBATMAN 0x029e3ad4
extern i32 g_unk029e3ad4;
// GLOBAL: LEGOBATMAN 0x029e3adc
extern int g_texAnmNumVars;
// GLOBAL: LEGOBATMAN 0x029e3b20
extern int g_texAnmNameOp[0x40];
// GLOBAL: LEGOBATMAN 0x029e3c20
extern "C" extern "C" i32 nta_iframetime;
// GLOBAL: LEGOBATMAN 0x029e3c24
extern i16 NuPortalRoomsVisited[16];
// GLOBAL: LEGOBATMAN 0x029e3c58
extern u32 *g_unk029e3c58;
// GLOBAL: LEGOBATMAN 0x029e3c5c
extern InitMtl *g_unk029e3c5c;
// GLOBAL: LEGOBATMAN 0x029e3c60
extern "C" extern "C" VARIPTR fstack;
// GLOBAL: LEGOBATMAN 0x029e3c64
extern "C" extern "C" i32 *NuPortalFrustumCount;
// GLOBAL: LEGOBATMAN 0x029e3c6c
extern f32 g_unk029e3c6c;
// The camera's clip planes, a CameraClipPlanesBlock: the sides at 0, the wider
// sides at 16, near and far at 32, and the absolute values of the sides at 52
// and 68.
// GLOBAL: LEGOBATMAN 0x029e3c70
extern f32 g_unk029e3c70[84];
// GLOBAL: LEGOBATMAN 0x029e6380
extern NuShadowLightManagerUnk nuspecial_shadow_manager;
// GLOBAL: LEGOBATMAN 0x029e6408
extern i32 g_unk029e6408;
// GLOBAL: LEGOBATMAN 0x029e640c
extern f32 zx;
// GLOBAL: LEGOBATMAN 0x029e6410
extern u8 g_unk029e6410[256];
// GLOBAL: LEGOBATMAN 0x029e6514
extern int nuspecial_nshadowlights;
// GLOBAL: LEGOBATMAN 0x029e6518
extern i32 g_unk029e6518;
// GLOBAL: LEGOBATMAN 0x029e651c
extern "C" extern "C" VARIPTR fstack_limit;
// GLOBAL: LEGOBATMAN 0x029edb20
extern i32 g_unk029edb20[16];
// GLOBAL: LEGOBATMAN 0x029edb64
extern InitMtl *g_defaultMtl29edb64;
// GLOBAL: LEGOBATMAN 0x029edb68
extern "C" extern "C" u32 nta_sig_on;
// GLOBAL: LEGOBATMAN 0x029edb70
extern NUMTX VisibilityPrimaryPlaneMatrix;
// GLOBAL: LEGOBATMAN 0x029edbf0
extern NUMTX VisibilityAlternateWorldMatrix;
// GLOBAL: LEGOBATMAN 0x029edc30
extern NUMTX VisibilityAlternatePlaneMatrix;
// GLOBAL: LEGOBATMAN 0x029edc70
extern int g_texAnmNumNames;
// GLOBAL: LEGOBATMAN 0x029edc74
extern "C" extern "C" VARIPTR fstack_top;
// GLOBAL: LEGOBATMAN 0x029edc78
extern NUVEC NuRndrDebBase;
// GLOBAL: LEGOBATMAN 0x029edc84
extern nulight_s *nuspecial_shadowlights[4];
// GLOBAL: LEGOBATMAN 0x029edc94
extern u32 *g_unk029edc94;
// GLOBAL: LEGOBATMAN 0x029edc98
extern i32 NuLgtLaserCnt;
// GLOBAL: LEGOBATMAN 0x029edc9c
extern f32 g_unk029edc9c;
// GLOBAL: LEGOBATMAN 0x029edca0
extern "C" extern "C" PC_TEXTURE_ANIM_LIST TextureAnimationListBuffer[64];
// A linear pool over a static buffer.
// GLOBAL: LEGOBATMAN 0x029edfa0
extern char g_unk029edfa0[0x800];
// GLOBAL: LEGOBATMAN 0x029ee7a0
extern unsigned char QuatPushes[4];
// GLOBAL: LEGOBATMAN 0x029ee7a4
extern u32 *g_unk029ee7a4;
// GLOBAL: LEGOBATMAN 0x029ee7ac
extern "C" extern "C" u32 nta_sig_off;
// GLOBAL: LEGOBATMAN 0x029ee7b0
extern NUMTX VisibilityPrimaryWorldMatrix;
// GLOBAL: LEGOBATMAN 0x029ee850
extern int nuspecial_shadowLightClipOverrides[4];
// GLOBAL: LEGOBATMAN 0x029ee860
extern i32 NuRndrStopUpdate;
// GLOBAL: LEGOBATMAN 0x029ee864
extern u8 *g_unk029ee864;
// GLOBAL: LEGOBATMAN 0x029ee86c
extern i32 g_unk029ee86c;
// GLOBAL: LEGOBATMAN 0x029ee870
extern i32 *g_unk029ee870;
// GLOBAL: LEGOBATMAN 0x029ee878
extern i32 g_unk029ee878;
// GLOBAL: LEGOBATMAN 0x029ee87c
extern i32 g_unk029ee87c;
// GLOBAL: LEGOBATMAN 0x029ee880
extern "C" extern "C" u8 fstackmem[0x3000];
// GLOBAL: LEGOBATMAN 0x029f1880
extern u32 g_unk029f1880;
// GLOBAL: LEGOBATMAN 0x029f188c
extern NUVEC NuRndrDebRangeInv;
// GLOBAL: LEGOBATMAN 0x029f189c
extern i32 g_unk029f189c;
// GLOBAL: LEGOBATMAN 0x029f18a0
extern i32 g_unk029f18a0[32];
// GLOBAL: LEGOBATMAN 0x029f1960
extern u32 NuPostEffectInitialisedFlags;
// GLOBAL: LEGOBATMAN 0x029f1964
extern int nuspecial_shadowLightHaveClipOverrides;
// GLOBAL: LEGOBATMAN 0x029f1968
extern NUVEC g_NumtlUnk_29f1968[8];
// GLOBAL: LEGOBATMAN 0x029f19d4
extern i32 g_unk029f19d4;
// GLOBAL: LEGOBATMAN 0x029f19d8
extern NUMTX NuCameraScalingTemplate;
// GLOBAL: LEGOBATMAN 0x029f1a18
extern i32 g_unk029f1a18;
// GLOBAL: LEGOBATMAN 0x029f1a1c
extern i32 NuLgtArcLaserCnt;
// GLOBAL: LEGOBATMAN 0x029f1a20
extern NUMTX VisibilityAlternateAbsoluteMatrix;
// GLOBAL: LEGOBATMAN 0x029f1aa0
extern NUVEC NuRndrDebRange;
// GLOBAL: LEGOBATMAN 0x029f1b04
extern Unk006e92e0Geom *g_unk029f1b04;
// GLOBAL: LEGOBATMAN 0x029f1b08
extern void *g_unk029f1b08;
// GLOBAL: LEGOBATMAN 0x029f1b0c
extern void *g_unk029f1b0c;
// GLOBAL: LEGOBATMAN 0x029f1b10
extern i32 g_unk029f1b10;
// GLOBAL: LEGOBATMAN 0x029f1b14
extern PC_DYNAMIC_GEOMETRY *g_unk029f1b14;
// GLOBAL: LEGOBATMAN 0x029f1b18
extern Unk006e9c90Arg *g_unk029f1b18;
// GLOBAL: LEGOBATMAN 0x029f1b1c
extern i32 g_unk029f1b1c;
// GLOBAL: LEGOBATMAN 0x029f1b20
extern void *g_unk029f1b20;
// GLOBAL: LEGOBATMAN 0x029f1b24
extern void *g_unk029f1b24;
// GLOBAL: LEGOBATMAN 0x029f1b28
extern void *g_unk029f1b28;
// GLOBAL: LEGOBATMAN 0x029f1b2c
extern void *g_unk029f1b2c;
// GLOBAL: LEGOBATMAN 0x029f1b30
extern void *g_unk029f1b30;
// GLOBAL: LEGOBATMAN 0x029f1b34
extern void *g_unk029f1b34;
// GLOBAL: LEGOBATMAN 0x029f1b38
extern nueffecttex_s *g_nuInstSurfGeomUnk029f1b38;
// GLOBAL: LEGOBATMAN 0x029f1b3c
extern nueffecttex_s *g_nuInstSurfGeomUnk029f1b3c;
// GLOBAL: LEGOBATMAN 0x029f1b40
extern PcGlobalLightingState PCGlobalLightingState;
// GLOBAL: LEGOBATMAN 0x029f1b94
extern nuvec_s g_unk029f1b94;
// GLOBAL: LEGOBATMAN 0x029f1ba0
extern nuvec_s g_unk029f1ba0;
// GLOBAL: LEGOBATMAN 0x029f1bac
extern nuvec_s g_unk029f1bac;
// GLOBAL: LEGOBATMAN 0x029f1bb8
extern nuvec_s g_unk029f1bb8;
// GLOBAL: LEGOBATMAN 0x029f1bc4
extern nuvec_s g_unk029f1bc4;
// GLOBAL: LEGOBATMAN 0x029f1bd0
extern nuvec_s g_unk029f1bd0;

// GLOBAL: LEGOBATMAN 0x009a1a28
unsigned int NuDebrisIdealDynamicVBSize = 0x40000;
// GLOBAL: LEGOBATMAN 0x009a1a30
DLMtx g_unk009a1a30 = {{1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
                        0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f}};
// GLOBAL: LEGOBATMAN 0x009a1a70
f32 NuPrimXScale = 1.0f;
// GLOBAL: LEGOBATMAN 0x009a1a74
f32 NuPrimYScale = 1.0f;
// GLOBAL: LEGOBATMAN 0x009a1a78
u32 g_unk009a1a78 = 0x80000;
// GLOBAL: LEGOBATMAN 0x009a1a7c
i32 g_unk009a1a7c = -1;
// GLOBAL: LEGOBATMAN 0x009a1db8
u8 g_unk009a1db8[32] = {0, 0, 0, 0,  2, 0, 0, 0, 0, 0,   12, 0, 4, 0, 10,
                        0, 0, 0, 16, 0, 1, 0, 5, 0, 255, 0,  0, 0, 17};
// GLOBAL: LEGOBATMAN 0x009a1dd8
u8 g_unk009a1dd8[32] = {0, 0, 0, 0,  2, 0, 0, 0, 0, 0,   12, 0, 4, 0, 10,
                        0, 0, 0, 16, 0, 1, 0, 5, 0, 255, 0,  0, 0, 17};
// GLOBAL: LEGOBATMAN 0x009a1df8
u8 g_unk009a1df8[40] = {0,  0,  0, 0, 2, 0,  0,   0, 0, 0, 12, 0, 4,
                        0,  10, 0, 0, 0, 16, 0,   1, 0, 5, 0,  0, 0,
                        24, 0,  1, 0, 5, 1,  255, 0, 0, 0, 17};
// GLOBAL: LEGOBATMAN 0x009a1e20
f32 g_unk009a1e20[4] = {1.0f, 1.0f, 1.0f, 1.0f};
// GLOBAL: LEGOBATMAN 0x009a1e30
f32 g_unk009a1e30[4] = {1.0f, -1.0f, 1.0f, 1.0f};
// GLOBAL: LEGOBATMAN 0x009a1e40
i32 PS2_VREZ_W = 640;
// GLOBAL: LEGOBATMAN 0x009a1e44
i32 PS2_VREZ_H = 224;
// GLOBAL: LEGOBATMAN 0x009a1e48
i32 g_unk009a1e48 = 4096;
// GLOBAL: LEGOBATMAN 0x009a1e4c
i32 g_unk009a1e4c = 4096;
// GLOBAL: LEGOBATMAN 0x009a1e50
f32 g_unk009a1e50 = 0.015f;
// GLOBAL: LEGOBATMAN 0x009a1e5c
i32 g_unk009a1e5c = 8;
// GLOBAL: LEGOBATMAN 0x009a1e60
i32 g_unk009a1e60 = -1;
// GLOBAL: LEGOBATMAN 0x009a1e64
i32 g_unk009a1e64 = -1;
// GLOBAL: LEGOBATMAN 0x009a1e70
i32 g_unk009a1e70 = 41943040;
// GLOBAL: LEGOBATMAN 0x009a1e74
void (**CurrentItemTable)(void *) = PCDisplayItemHandlerPrefix;
// GLOBAL: LEGOBATMAN 0x009a2008
i32 PCClipExtentsEnabled = 1;
// GLOBAL: LEGOBATMAN 0x009a2010
Unk006f1ff0Entry *g_unk009a2010 = g_unk029941f8;
// GLOBAL: LEGOBATMAN 0x009a2020
__declspec(align(16)) u32 ClipOutcodeMask32[4] = {32, 32, 32, 32};
// GLOBAL: LEGOBATMAN 0x009a2030
__declspec(align(16)) u32 ClipOutcodeMask16[4] = {16, 16, 16, 16};
// GLOBAL: LEGOBATMAN 0x009a2040
__declspec(align(16)) u32 ClipOutcodeMask1[4] = {1, 1, 1, 1};
// GLOBAL: LEGOBATMAN 0x009a2050
__declspec(align(16)) u32 ClipOutcodeMask2[4] = {2, 2, 2, 2};
// GLOBAL: LEGOBATMAN 0x009a2060
__declspec(align(16)) u32 ClipOutcodeMask8[4] = {8, 8, 8, 8};
// GLOBAL: LEGOBATMAN 0x009a2070
__declspec(align(16)) u32 ClipOutcodeMask4[4] = {4, 4, 4, 4};
// GLOBAL: LEGOBATMAN 0x009a2080
__declspec(align(16)) f32 ClipOutcodeMinusOne[4] = {-1.0f, -1.0f, -1.0f, -1.0f};
// GLOBAL: LEGOBATMAN 0x009a20a0
__declspec(align(16)) f32 ClipFarLimits[4] = {1.0f, 1.0f, 1.0f, 1.0f};
// GLOBAL: LEGOBATMAN 0x009a2190
int g_nutex_unresolved_tid = -1; // initialised to -1
// GLOBAL: LEGOBATMAN 0x009a2194
i32 g_unk_009a2194 = -1;
// GLOBAL: LEGOBATMAN 0x009a21c0
i32 FrameShaderMaterialFirstCall = 1;
// GLOBAL: LEGOBATMAN 0x009a21c4
u32 g_unk009a21c4[4] = {0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000};
// GLOBAL: LEGOBATMAN 0x009a21d4
i32 g_unk009a21d4 = -1;
// GLOBAL: LEGOBATMAN 0x009a227c
f32 g_unk009a227c = 1.0f;
// GLOBAL: LEGOBATMAN 0x009a2280
f32 g_unk009a2280 = 0.99f;
// GLOBAL: LEGOBATMAN 0x009a2284
f32 g_unk009a2284 = 12.0f;
// GLOBAL: LEGOBATMAN 0x009a2288
f32 g_unk009a2288 = 0.5f;
// GLOBAL: LEGOBATMAN 0x009a228c
u8 g_unk009a228c = 1;
// GLOBAL: LEGOBATMAN 0x009a2290
f32 g_unk009a2290 = 1.0f;
// GLOBAL: LEGOBATMAN 0x009a2294
f32 g_unk009a2294 = -1.0f;
// GLOBAL: LEGOBATMAN 0x009a22d4
f32 g_unk009a22d4 = 40000.0f;
// GLOBAL: LEGOBATMAN 0x009a22d8
char g_unk009a22d8 = 1;
// GLOBAL: LEGOBATMAN 0x009a22e0
f32 g_unk009a22e0 = 100000.0f;
// GLOBAL: LEGOBATMAN 0x029dcd20
unsigned int NuDebrisMaxVertexCount = 0;
// GLOBAL: LEGOBATMAN 0x029dcd24
DebrisVertex *NuDebrisVertexData = 0;
// GLOBAL: LEGOBATMAN 0x029dcd2c
DebrisPartHeader *NuDebrisLastHeader = 0;
// GLOBAL: LEGOBATMAN 0x029dcd30
i32 NuDebrisFrameVertexCount = 0;
// GLOBAL: LEGOBATMAN 0x029dcd34
struct Unk029dcd34 **g_unk029dcd34 = 0;
// GLOBAL: LEGOBATMAN 0x029dcd38
i32 g_unk029dcd38 = 0;
// GLOBAL: LEGOBATMAN 0x029dcd40
i32 g_unk029dcd40 = 0;
// GLOBAL: LEGOBATMAN 0x029dcd44
f32 NuPrimXBias = 0.0f;
// GLOBAL: LEGOBATMAN 0x029dcd48
f32 NuPrimYBias = 0.0f;
// GLOBAL: LEGOBATMAN 0x029dcd4c
u32 g_unk029dcd4c = 0;
// GLOBAL: LEGOBATMAN 0x029dcd50
u32 g_unk029dcd50 = 0;
// GLOBAL: LEGOBATMAN 0x029dcd54
i32 g_unk029dcd54 = 0;
// GLOBAL: LEGOBATMAN 0x029dcd58
i32 g_unk029dcd58 = 0;
// GLOBAL: LEGOBATMAN 0x029dcd5c
i32 g_unk029dcd5c = 0;
// GLOBAL: LEGOBATMAN 0x029dcd60
i32 g_unk029dcd60 = 0;
// GLOBAL: LEGOBATMAN 0x029dcd64
i32 g_unk029dcd64 = 0;
// GLOBAL: LEGOBATMAN 0x029dcd68
i32 g_unk029dcd68 = 0;
// GLOBAL: LEGOBATMAN 0x029dcd6c
i32 g_unk029dcd6c = 0;
// GLOBAL: LEGOBATMAN 0x029dcd70
i32 g_unk029dcd70 = 0;
// GLOBAL: LEGOBATMAN 0x029dcd74
i32 g_unk029dcd74 = 0;
// GLOBAL: LEGOBATMAN 0x029dcd78
i32 g_unk029dcd78 = 0;
// GLOBAL: LEGOBATMAN 0x029dcd7c
i32 g_unk029dcd7c = 0;
// GLOBAL: LEGOBATMAN 0x029dcd80
Unk6f5590Shaders *g_unk029dcd80 = 0;
// GLOBAL: LEGOBATMAN 0x029dcd84
i32 g_unk029dcd84 = 0;
// GLOBAL: LEGOBATMAN 0x029dcd88
i32 g_unk029dcd88 = 0;
// GLOBAL: LEGOBATMAN 0x029dcd8c
i32 g_unk029dcd8c = 0;
// GLOBAL: LEGOBATMAN 0x029dcd90
i32 g_unk029dcd90 = 0;
// GLOBAL: LEGOBATMAN 0x029dcd94
i32 g_unk029dcd94 = 0;
// GLOBAL: LEGOBATMAN 0x029dcd9c
i32 g_unk029dcd9c = 0;
// GLOBAL: LEGOBATMAN 0x029dcda4
f32 g_unk029dcda4 = 0.0f;
// GLOBAL: LEGOBATMAN 0x029dcda8
f32 g_unk029dcda8 = 0.0f;
// GLOBAL: LEGOBATMAN 0x029dcdac
u32 g_unk029dcdac = 0;
// GLOBAL: LEGOBATMAN 0x029dcdb0
u32 g_unk029dcdb0 = 0;
// GLOBAL: LEGOBATMAN 0x029dcdb8
i32 g_unk029dcdb8 = 0;
// GLOBAL: LEGOBATMAN 0x029dcdbc
i32 g_unk029dcdbc = 0;
// GLOBAL: LEGOBATMAN 0x029dcdd4
u32 g_unk029dcdd4 = 0;
// GLOBAL: LEGOBATMAN 0x029dcdd8
u8 *g_unk029dcdd8 = 0;
// GLOBAL: LEGOBATMAN 0x029dcddc
u8 *g_unk029dcddc = 0;
// GLOBAL: LEGOBATMAN 0x029dcde0
u8 *g_unk029dcde0 = 0;
// GLOBAL: LEGOBATMAN 0x029dcde8
struct nugscn_s *PCRegisteredNativeScenes[100] = {0};
// GLOBAL: LEGOBATMAN 0x029dcf80
__declspec(align(16)) NUVEC4BLOCK ClipCornerBlocks[2] = {0};
// GLOBAL: LEGOBATMAN 0x029dd000
__declspec(align(16)) NUVEC4BLOCK ClipTransformedBlocks[2] = {0};
// GLOBAL: LEGOBATMAN 0x029ddd94
PC_EFFECT_SURFACE g_unk029ddd94;
// GLOBAL: LEGOBATMAN 0x029dddd0
PC_EFFECT_SURFACE g_unk029dddd0;
// GLOBAL: LEGOBATMAN 0x029dddf0
char g_unk029dddf0[128] = {0};
// GLOBAL: LEGOBATMAN 0x029dde70
NuTexBmpColour g_unk029dde70[256] = {0};
// GLOBAL: LEGOBATMAN 0x029de270
__declspec(align(16)) NUMTX g_unk029de270 = {0};
// GLOBAL: LEGOBATMAN 0x029de2b0
__declspec(align(16)) NUMTX g_unk029de2b0 = {0};
// GLOBAL: LEGOBATMAN 0x029de2f0
__declspec(align(16)) NUMTX g_unk029de2f0 = {0};
// GLOBAL: LEGOBATMAN 0x029de330
f32 g_rndr_f_29de330[4] = {0};
// GLOBAL: LEGOBATMAN 0x029de340
f32 FrameShaderMaterialAnimationTime = 0.0f;
// GLOBAL: LEGOBATMAN 0x029de348
DLMtx g_unk029de348 = {0};
// GLOBAL: LEGOBATMAN 0x029de388
DLMtx g_unk029de388 = {0};
// GLOBAL: LEGOBATMAN 0x029de3c8
char g_unk029de3c8 = 0;
// GLOBAL: LEGOBATMAN 0x029de3c9
char g_unk029de3c9 = 0;
// GLOBAL: LEGOBATMAN 0x029de408
f32 g_unk029de408[4] = {0};
// GLOBAL: LEGOBATMAN 0x029de420
InitMtl *g_unk029de420 = 0;
// GLOBAL: LEGOBATMAN 0x029de424
i32 vport_inval = 0;
// GLOBAL: LEGOBATMAN 0x029de428
char g_texAnmVars[0x100][0x15] = {0};
// GLOBAL: LEGOBATMAN 0x029df928
i32 g_unk029df928 = 0;
// GLOBAL: LEGOBATMAN 0x029df92c
i32 g_unk029df92c = 0;
// GLOBAL: LEGOBATMAN 0x029df930
__declspec(align(16)) NUMTX NuPortalLocalView = {0};
// GLOBAL: LEGOBATMAN 0x029df970
unsigned char g_dynamicLightUsed[20] = {0};
// GLOBAL: LEGOBATMAN 0x029df984
u32 g_unk029df984 = 0;
// GLOBAL: LEGOBATMAN 0x029df988
i32 g_unk029df988 = 0;
// GLOBAL: LEGOBATMAN 0x029df98c
extern "C" extern "C" u32 nta_sig_old = 0;
// GLOBAL: LEGOBATMAN 0x029df990
CameraSavedState CameraSavedStates[16] = {0};
// GLOBAL: LEGOBATMAN 0x029e3a90
i32 NuQFntCSModeStack[16] = {0};
// GLOBAL: LEGOBATMAN 0x029e3ad4
i32 g_unk029e3ad4 = 0;
// GLOBAL: LEGOBATMAN 0x029e3adc
int g_texAnmNumVars = 0;
// GLOBAL: LEGOBATMAN 0x029e3b20
int g_texAnmNameOp[0x40] = {0};
// GLOBAL: LEGOBATMAN 0x029e3c20
extern "C" extern "C" i32 nta_iframetime = 0;
// GLOBAL: LEGOBATMAN 0x029e3c24
i16 NuPortalRoomsVisited[16] = {0};
// GLOBAL: LEGOBATMAN 0x029e3c58
u32 *g_unk029e3c58 = 0;
// GLOBAL: LEGOBATMAN 0x029e3c5c
InitMtl *g_unk029e3c5c = 0;
// GLOBAL: LEGOBATMAN 0x029e3c60
extern "C" extern "C" VARIPTR fstack = {0};
// GLOBAL: LEGOBATMAN 0x029e3c64
extern "C" extern "C" i32 *NuPortalFrustumCount = 0;
// GLOBAL: LEGOBATMAN 0x029e3c6c
f32 g_unk029e3c6c = 0.0f;
// GLOBAL: LEGOBATMAN 0x029e3c70
f32 g_unk029e3c70[84] = {0};
// GLOBAL: LEGOBATMAN 0x029e6380
NuShadowLightManagerUnk nuspecial_shadow_manager = {0};
// GLOBAL: LEGOBATMAN 0x029e6408
i32 g_unk029e6408 = 0;
// GLOBAL: LEGOBATMAN 0x029e640c
f32 zx = 0.0f;
// GLOBAL: LEGOBATMAN 0x029e6410
u8 g_unk029e6410[256] = {0};
// GLOBAL: LEGOBATMAN 0x029e6514
int nuspecial_nshadowlights = 0;
// GLOBAL: LEGOBATMAN 0x029e6518
i32 g_unk029e6518 = 0;
struct PC_HG_SHADOW_PACKET PCShadowPackets[280] = {0};
// GLOBAL: LEGOBATMAN 0x029e651c
extern "C" extern "C" VARIPTR fstack_limit = {0};
// GLOBAL: LEGOBATMAN 0x029edb20
i32 g_unk029edb20[16] = {0};
// GLOBAL: LEGOBATMAN 0x029edb64
InitMtl *g_defaultMtl29edb64 = 0;
// GLOBAL: LEGOBATMAN 0x029edb68
extern "C" extern "C" u32 nta_sig_on = 0;
// GLOBAL: LEGOBATMAN 0x029edb70
__declspec(align(16)) NUMTX VisibilityPrimaryPlaneMatrix = {0};
VpDevView vpDevice_29edbb0 = {0};
// GLOBAL: LEGOBATMAN 0x029edbf0
__declspec(align(16)) NUMTX VisibilityAlternateWorldMatrix = {0};
// GLOBAL: LEGOBATMAN 0x029edc30
__declspec(align(16)) NUMTX VisibilityAlternatePlaneMatrix = {0};
// GLOBAL: LEGOBATMAN 0x029edc70
int g_texAnmNumNames = 0;
// GLOBAL: LEGOBATMAN 0x029edc74
extern "C" extern "C" VARIPTR fstack_top = {0};
// GLOBAL: LEGOBATMAN 0x029edc78
NUVEC NuRndrDebBase = {0};
// GLOBAL: LEGOBATMAN 0x029edc84
nulight_s *nuspecial_shadowlights[4] = {0};
// GLOBAL: LEGOBATMAN 0x029edc94
u32 *g_unk029edc94 = 0;
// GLOBAL: LEGOBATMAN 0x029edc98
i32 NuLgtLaserCnt = 0;
// GLOBAL: LEGOBATMAN 0x029edc9c
f32 g_unk029edc9c = 0.0f;
// GLOBAL: LEGOBATMAN 0x029edca0
extern "C" extern "C" PC_TEXTURE_ANIM_LIST TextureAnimationListBuffer[64] = {0};
// GLOBAL: LEGOBATMAN 0x029edfa0
char g_unk029edfa0[0x800] = {0};
// GLOBAL: LEGOBATMAN 0x029ee7a0
unsigned char QuatPushes[4] = {0};
// GLOBAL: LEGOBATMAN 0x029ee7a4
u32 *g_unk029ee7a4 = 0;
// GLOBAL: LEGOBATMAN 0x029ee7ac
extern "C" extern "C" u32 nta_sig_off = 0;
// GLOBAL: LEGOBATMAN 0x029ee7b0
__declspec(align(16)) NUMTX VisibilityPrimaryWorldMatrix = {0};
// GLOBAL: LEGOBATMAN 0x029ee850
int nuspecial_shadowLightClipOverrides[4] = {0};
// GLOBAL: LEGOBATMAN 0x029ee860
i32 NuRndrStopUpdate = 0;
// GLOBAL: LEGOBATMAN 0x029ee864
u8 *g_unk029ee864 = 0;
// GLOBAL: LEGOBATMAN 0x029ee86c
i32 g_unk029ee86c = 0;
// GLOBAL: LEGOBATMAN 0x029ee870
i32 *g_unk029ee870 = 0;
// GLOBAL: LEGOBATMAN 0x029ee878
i32 g_unk029ee878 = 0;
// GLOBAL: LEGOBATMAN 0x029ee87c
i32 g_unk029ee87c = 0;
// GLOBAL: LEGOBATMAN 0x029ee880
extern "C" extern "C" u8 fstackmem[0x3000] = {0};
// GLOBAL: LEGOBATMAN 0x029f1880
u32 g_unk029f1880 = 0;
// GLOBAL: LEGOBATMAN 0x029f1888
NuTexAnmProg *g_texAnmProg = 0;
// GLOBAL: LEGOBATMAN 0x029f188c
NUVEC NuRndrDebRangeInv = {0};
// GLOBAL: LEGOBATMAN 0x029f189c
i32 g_unk029f189c = 0;
// GLOBAL: LEGOBATMAN 0x029f18a0
i32 g_unk029f18a0[32] = {0};
// GLOBAL: LEGOBATMAN 0x029f1960
u32 NuPostEffectInitialisedFlags = 0;
// GLOBAL: LEGOBATMAN 0x029f1964
int nuspecial_shadowLightHaveClipOverrides = 0;
// GLOBAL: LEGOBATMAN 0x029f1968
NUVEC g_NumtlUnk_29f1968[8] = {0};
// GLOBAL: LEGOBATMAN 0x029f19d4
i32 g_unk029f19d4 = 0;
// GLOBAL: LEGOBATMAN 0x029f19d8
NUMTX NuCameraScalingTemplate = {0};
// GLOBAL: LEGOBATMAN 0x029f1a18
i32 g_unk029f1a18 = 0;
// GLOBAL: LEGOBATMAN 0x029f1a1c
i32 NuLgtArcLaserCnt = 0;
// GLOBAL: LEGOBATMAN 0x029f1a20
__declspec(align(16)) NUMTX VisibilityAlternateAbsoluteMatrix = {0};
// GLOBAL: LEGOBATMAN 0x029f1aa0
NUVEC NuRndrDebRange = {0};
// GLOBAL: LEGOBATMAN 0x029f1ab0
MovieGrabThreads g_movieGrabThreads = {0};
// GLOBAL: LEGOBATMAN 0x029f1b04
Unk006e92e0Geom *g_unk029f1b04 = 0;
// GLOBAL: LEGOBATMAN 0x029f1b08
void *g_unk029f1b08 = 0;
// GLOBAL: LEGOBATMAN 0x029f1b0c
void *g_unk029f1b0c = 0;
// GLOBAL: LEGOBATMAN 0x029f1b10
i32 g_unk029f1b10 = 0;
// GLOBAL: LEGOBATMAN 0x029f1b14
PC_DYNAMIC_GEOMETRY *g_unk029f1b14 = 0;
// GLOBAL: LEGOBATMAN 0x029f1b18
Unk006e9c90Arg *g_unk029f1b18 = 0;
// GLOBAL: LEGOBATMAN 0x029f1b1c
i32 g_unk029f1b1c = 0;
// GLOBAL: LEGOBATMAN 0x029f1b20
void *g_unk029f1b20 = 0;
// GLOBAL: LEGOBATMAN 0x029f1b24
void *g_unk029f1b24 = 0;
// GLOBAL: LEGOBATMAN 0x029f1b28
void *g_unk029f1b28 = 0;
// GLOBAL: LEGOBATMAN 0x029f1b2c
void *g_unk029f1b2c = 0;
// GLOBAL: LEGOBATMAN 0x029f1b30
void *g_unk029f1b30 = 0;
// GLOBAL: LEGOBATMAN 0x029f1b34
void *g_unk029f1b34 = 0;
// GLOBAL: LEGOBATMAN 0x029f1b38
nueffecttex_s *g_nuInstSurfGeomUnk029f1b38 = 0;
// GLOBAL: LEGOBATMAN 0x029f1b3c
nueffecttex_s *g_nuInstSurfGeomUnk029f1b3c = 0;
// GLOBAL: LEGOBATMAN 0x029f1b40
PcGlobalLightingState PCGlobalLightingState = {0};
// GLOBAL: LEGOBATMAN 0x029f1b94
nuvec_s g_unk029f1b94 = {0};
// GLOBAL: LEGOBATMAN 0x029f1ba0
nuvec_s g_unk029f1ba0 = {0};
// GLOBAL: LEGOBATMAN 0x029f1bac
nuvec_s g_unk029f1bac = {0};
// GLOBAL: LEGOBATMAN 0x029f1bb8
nuvec_s g_unk029f1bb8 = {0};
// GLOBAL: LEGOBATMAN 0x029f1bc4
nuvec_s g_unk029f1bc4 = {0};
// GLOBAL: LEGOBATMAN 0x029f1bd0
nuvec_s g_unk029f1bd0 = {0};
