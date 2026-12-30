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
extern f32 g_unk029d1278;
extern f32 g_unk00b0bab0;
extern f32 g_unk00b0baf8;
extern f32 g_unk00b1bf6c;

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
extern CameraSavedState CameraSavedStates[];
extern i32 g_unk029f3fb4;
extern i32 g_unk029f3fb0;
extern f32 g_unk029e3c6c;
extern f32 g_unk029edc9c;
extern NUMTX g_unk009a6fd0;
extern NUMTX g_unk009a6f90;
extern NUMTX g_unk009a7090;
extern NUMTX g_unk009a70d0;
extern NUMTX g_unk009a7110;
i32 NuAtan2D(f32 dx, f32 dy);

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

u8 *Unk_006f2c20(void) { return ((u8 *)&g_unk009a6f90); }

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

i32 Unk_006f2db0(Unk006f2db0Obj *obj) {
  if (obj->f1f4 >= 4) {
    return obj->f1fc != 0;
  }
  return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
NUHGOBJ_EVAL *fun_00604b80(VARIPTR *buffer, char *name) {
  VARIPTR end;
  end.addr = 0xffffffff;
  return NuGHGRead(name, buffer, end);
}

#define NUHGOBJ_POI_NO_JOINT 0xff

void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
void NuHGobjPOILocalMtxFromIX(NUHGOBJ_EVAL *object, u8 index, NUMTX *joints,
                              NUMTX *result) {
  NUHGOBJ_POI *poi = &object->points[index];
  if (poi->joint_index == NUHGOBJ_POI_NO_JOINT) {
    *result = poi->matrix;
  } else {
    NuMtxMulVU0(result, &poi->matrix, &joints[poi->joint_index]);
  }
}

void Unk_006f2e40(void) {}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
i32 NuHGobjRndr(NUHGOBJ_EVAL *object, NUMTX *matrix, i32 count, i16 *layers) {
  __declspec(align(16)) NUMTX matrices[256];
  NuHGobjEval(object, 0, NULL, matrices);
  return NuHGobjRndrMtxDwa(object, matrix, count, layers, matrices, NULL, 0);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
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
i32 fun_00604c90(void) { return 16; }

struct Unk006f2ef0Elem {
  char pad0[0x90];
};
struct Unk006f2ef0 {
  Unk006f2ef0Elem *At(i32 index);
};

Unk006f2ef0Elem *Unk006f2ef0::At(i32 index) {
  return (Unk006f2ef0Elem *)this + index;
}

struct Unk006f2f00 {
  u32 f0;
  u32 f4;
  Unk006f2f00(u32 a, u32 b);
  bool SameF4(const Unk006f2f00 &other) const;
};

Unk006f2f00::Unk006f2f00(u32 a, u32 b) {
  f0 = b;
  f4 = a;
}

bool Unk006f2f00::SameF4(const Unk006f2f00 &other) const {
  return f4 == other.f4;
}

struct Unk006f2f40 {
  u32 f0;
  u32 f4;
  Unk006f2f40(const Unk006f2f40 &other);
};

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

Unk006f2f60::Unk006f2f60(u32 a, u32 b) {
  f0 = b;
  f4 = a;
}

bool Unk006f2f60::SameF4(const Unk006f2f60 &other) const {
  return f4 == other.f4;
}

struct Unk006f2fa0 {
  u32 f0;
  u32 f4;
  Unk006f2fa0(const Unk006f2fa0 &other);
};

Unk006f2fa0::Unk006f2fa0(const Unk006f2fa0 &other) {
  f0 = other.f0;
  f4 = other.f4;
}

extern "C" void __cdecl _invalid_parameter_noinfo(void);

template POST_VERTEX_SHADER_CACHE_ENTRY *
std::_Allocate<POST_VERTEX_SHADER_CACHE_ENTRY>(
    unsigned int, POST_VERTEX_SHADER_CACHE_ENTRY *);

template POST_PIXEL_SHADER_CACHE_ENTRY *
std::_Allocate<POST_PIXEL_SHADER_CACHE_ENTRY>(unsigned int,
                                              POST_PIXEL_SHADER_CACHE_ENTRY *);

struct Unk6e4dd0Tex;

extern "C" struct numtx_s vumtx_identity;

struct UnkRenderTexFilter;

struct UnkRenderTexWrap;

void NuEffectTexDestroy(nueffecttex_s *t_);

extern i32 PCDeviceSamplerInvalidation[16][2];

struct nunativetex_s *NuTextureGetDimensions(i32 tex_id);

struct Unk6e5060Out;

// the effect texture usage matching the back buffer format

extern void PCGraphicsResizeEffectTexture(Unk6e4dd0Tex *texture, i32 width,
                                          i32 height, i32 levels);

extern u8 g_pc_surface_registry_init;

extern i32 PCFogEnabled;

extern void *g_unk029dcc40;
void MovieGrab_CreateQuadVB(void);
void FUN_006f4b90(void);

struct CD3DCoreGrab;
extern CD3DCoreGrab g_d3dCoreGrab;
extern i32 g_unk029dcc24;
extern "C" void NuVpSubmit(const void *viewport);

VtxElem g_unk009a18f0[7] = {{0, 0, 3},           {1, 0, 3, 0, 0, 1},
                            {1, 16, 3, 0, 0, 2}, {1, 32, 3, 0, 0, 3},
                            {1, 48, 3, 0, 0, 4}, {1, 64, 3, 0, 0, 5},
                            {255, 0, 17}};
struct Unk006e92e0Geom;
extern Unk006e92e0Geom *g_unk029f1b04;
struct PC_DYNAMIC_GEOMETRY;
extern PC_DYNAMIC_GEOMETRY *g_unk029f1b14;
struct Unk006e9c90Arg;
extern Unk006e9c90Arg *g_unk029f1b18;
extern i32 g_unk029f1b1c;
extern nueffecttex_s *g_nuInstSurfGeomUnk029f1b38;
extern nueffecttex_s *g_nuInstSurfGeomUnk029f1b3c;

struct PCEffectTexView;
void PCGraphicsSetSamplerTuple(u32 stage, const u32 *tuple);

extern void *g_nutex_029dcbec;
extern void *g_nutex_029dcbf0;

struct MovieGrabThreads;
extern MovieGrabThreads g_movieGrabThreads;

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
extern i32 g_unk029dcc2c;
extern "C" void NuVpSubmit(const void *viewport);

struct PartList_s;
void *FUN_006eb4c0(NUGLOBALRNDRSTATE *g);
void *FUN_006eb680(NUGLOBALRNDRSTATE *g);
void *FUN_006eb5c0(NUGLOBALRNDRSTATE *g);
void *FUN_006eb650(NUGLOBALRNDRSTATE *g);

struct Unk006f6410Obj;
struct Unk006effa0Dev;
extern Unk006effa0Dev *g_rndr_29dcbf4;
extern void *g_unk029d106c;
extern i32 g_rndr_size_c;
extern i32 g_rndr_size_8;
extern i32 g_unk009a1a7c;
char *FUN_006930a0(void);
void FUN_006ec890(void);

extern i32 NuDebrisVertexBufferSize;
extern unsigned int NuDebrisSystemBuffers[8];

extern nuvpcurrent_s vpCurrent_29e3ae0;
struct VpDevView;
extern VpDevView vpDevice_29edbb0;
extern i32 vport_inval;
extern i32 PS2_REZ_W;
extern i32 PS2_REZ_H;

extern void *g_nutex_029dcbf0;
struct PCEffectTexView;

void FUN_006f4d60(PartList_s *list, void *state);

struct Unk_VtObj2;
void FUN_005314f0(i32 a, i32 b, i32 c, i32 d, Unk_VtObj2 *o);

Unk006f6660Entry g_unk00b1ba88[8] = {0};
extern i32 g_unk029dcdb8;
extern i32 g_unk029dcdbc;

void FUN_006964a0(char *, Unk006f6410Obj *);

extern u8 PCDeviceStateCacheEnabled;
void FUN_006f9060(struct Unk6f9060Obj *obj);

struct NuTexMat16;
extern NuTexMat16 g_unk00b109d0;
extern NUMTX g_unk029965b0;
extern i32 PCDeviceHardwareVertexProcessingPC;
void FUN_00692d10(i32 a, void *b);
i32 NuTexAnm_GetUnk009a6ea4();
void FUN_006ea4b0(struct Unk006ea520Obj *obj);

struct RndrMatView;
extern RndrMatView *g_rndr_mat_b1ba7c;
struct RndrTexState006ec890;
extern RndrTexState006ec890 *g_rndr_tex_state_last;
extern i32 g_unk009a1960;
extern i32 g_unk029dcd9c;
struct NuTexMat16;
extern NuTexMat16 g_unk00b08080;
extern f32 g_unk009a1e20[4];
extern i32 dat_00b10a18[4][12];
extern i32 g_unk009a18c8;
struct Unk006ec850State;
extern Unk006ec850State g_unk009a18cc;

extern u32 g_unk029965ac;
extern i32 g_unk029dccb8;

// Stand-ins for the fog setters NuRndrSetFog inlines (PCFogSetColour lives in
// nurndrstat_android_unk.cpp).

extern i32 g_unk029dcc24;

extern u32 g_unk009a18e8;
extern u32 g_unk009a18ec;

struct nushaderprogram_s;

extern nueffecttex_s *g_unk029f3e5c; // the blur's work texture
extern i32 g_unk029dcbfc; // program that clears the work texture's border

void NuMtxInvH(NUMTX *mi, const NUMTX *m0);
void NuMtxGetPerspectiveD3D(NUMTX *mtx, f32 *fovy, f32 *aspect, f32 *zNear,
                            f32 *zFar);
void NuMtxGetFrustumD3D(NUMTX *matrix, f32 *left, f32 *right, f32 *bottom,
                        f32 *top, f32 *z_near_out, f32 *z_far_out);
extern "C" float NuVecNorm(nuvec_s *out, nuvec_s *v);

extern const i32 g_unk00897c00;

extern "C" f64 tan(f64 x);
void NuMtxGetPerspectiveD3D(NUMTX *mtx, f32 *fovy, f32 *aspect, f32 *zNear,
                            f32 *zFar);

extern u32 g_unk029dcc1c;

struct GRAPHICS_RENDER_TEXTURE;

void NuVecMtxTransform(NUVEC *out, NUVEC *v, NUMTX *m);

extern DebrisVertex *NuDebrisVertexData;
extern i32 NuDebrisFrameVertexCount;

void NuMovieGrabClear(u32 flags, u32 color, f32 z);

Unk6f9060Peel g_unk009a1928 = {0.1f, 1.35f, 20.0f, -1, -1, 50};
Unk6f9060Peel g_unk009a1940 = {0.1f, 1.35f, 20.0f, -1, -1, 50};
extern f32 g_unk009a18b8;
extern f32 g_unk029dcbcc;
extern f32 g_unk029dcbd0;
struct NuTexMat16;
extern NuTexMat16 g_unk00b109d0;

extern f32 g_unk009a2344;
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
extern PC_EFFECT_SURFACE g_unk029dddd0;
extern PC_EFFECT_SURFACE g_unk029ddd94;

extern Unk006f1ff0Entry *g_unk009a2010;

extern void (**CurrentItemTable)(void *);

extern ShaderUniformRecord ShaderUniformRecords[118];

extern NUMTX *g_unk029dcd0c; // NuRndr_DebrisRotMtxPtr
extern i32 NuDebrisVertexBufferSize;
extern DebrisPartHeader *NuDebrisLastHeader;
extern Unk_VtObj2 *NuDebrisVertexBuffers[];

struct nunativetex_s;

extern unsigned int NuDebrisIdealDynamicVBSize;
extern DLMtx g_unk009a1a30;
extern f32 NuPrimXScale;
extern f32 NuPrimYScale;
extern u32 g_unk009a1a78;
extern i32 g_unk009a1a7c;
extern u8 g_unk009a1db8[32];
extern u8 g_unk009a1dd8[32];
extern u8 g_unk009a1df8[40];
extern f32 g_unk009a1e20[4];
extern f32 g_unk009a1e30[4];
extern i32 PS2_VREZ_W;
extern i32 PS2_VREZ_H;
extern i32 g_unk009a1e48;
extern i32 g_unk009a1e4c;
extern f32 g_unk009a1e50;
extern i32 g_unk009a1e5c;
extern i32 g_unk009a1e60;
extern i32 g_unk009a1e64;
extern i32 g_unk009a1e70;
extern void (**CurrentItemTable)(void *);
extern i32 PCClipExtentsEnabled;
extern Unk006f1ff0Entry *g_unk009a2010;
extern u32 ClipOutcodeMask32[4];
extern u32 ClipOutcodeMask16[4];
extern u32 ClipOutcodeMask1[4];
extern u32 ClipOutcodeMask2[4];
extern u32 ClipOutcodeMask8[4];
extern u32 ClipOutcodeMask4[4];
extern f32 ClipOutcodeMinusOne[4];
extern f32 ClipFarLimits[4];
extern int g_nutex_unresolved_tid;
extern i32 g_unk_009a2194;
extern i32 FrameShaderMaterialFirstCall;
extern u32 g_unk009a21c4[4];
extern i32 g_unk009a21d4;
extern f32 g_unk009a227c;
extern f32 g_unk009a2280;
extern f32 g_unk009a2284;
extern f32 g_unk009a2288;
extern u8 g_unk009a228c;
extern f32 g_unk009a2290;
extern f32 g_unk009a2294;
extern f32 g_unk009a22d4;
extern char g_unk009a22d8;
extern f32 g_unk009a22e0;
extern unsigned int NuDebrisMaxVertexCount;
extern DebrisVertex *NuDebrisVertexData;
extern DebrisPartHeader *NuDebrisLastHeader;
extern i32 NuDebrisFrameVertexCount;
extern struct Unk029dcd34 **g_unk029dcd34;
extern i32 g_unk029dcd38;
extern i32 g_unk029dcd40;
extern f32 NuPrimXBias;
extern f32 NuPrimYBias;
extern u32 g_unk029dcd4c;
extern u32 g_unk029dcd50;
extern i32 g_unk029dcd54;
extern i32 g_unk029dcd58;
extern i32 g_unk029dcd5c;
extern i32 g_unk029dcd60;
extern i32 g_unk029dcd64;
extern i32 g_unk029dcd68;
extern i32 g_unk029dcd6c;
extern i32 g_unk029dcd70;
extern i32 g_unk029dcd74;
extern i32 g_unk029dcd78;
extern i32 g_unk029dcd7c;
extern Unk6f5590Shaders *g_unk029dcd80;
extern i32 g_unk029dcd84;
extern i32 g_unk029dcd88;
extern i32 g_unk029dcd8c;
extern i32 g_unk029dcd90;
extern i32 g_unk029dcd94;
extern i32 g_unk029dcd9c;
extern f32 g_unk029dcda4;
extern f32 g_unk029dcda8;
extern u32 g_unk029dcdac;
extern u32 g_unk029dcdb0;
extern i32 g_unk029dcdb8;
extern i32 g_unk029dcdbc;
extern u32 g_unk029dcdd4;
// Scene upload buffer (nugscn_dlist.cpp): start / cursor / end of the
// temporary read buffer.
extern u8 *g_unk029dcdd8;
extern u8 *g_unk029dcddc;
extern u8 *g_unk029dcde0;
extern struct nugscn_s *PCRegisteredNativeScenes[100];
extern NUVEC4BLOCK ClipCornerBlocks[2];
extern NUVEC4BLOCK ClipTransformedBlocks[2];
extern NuStaticPool<EffectNativeTex, 16> g_Unk029dd080;
extern POST_SHADER_PROGRAM_POOL PostShaderProgramPool;
extern PC_EFFECT_SURFACE g_unk029ddd94;
extern PC_EFFECT_SURFACE g_unk029dddd0;
extern char g_unk029dddf0[128];
extern NUMTX g_unk029de270;
extern NUMTX g_unk029de2b0;
extern NUMTX g_unk029de2f0;
extern f32 g_rndr_f_29de330[4];
extern f32 FrameShaderMaterialAnimationTime;
extern DLMtx g_unk029de348;
extern DLMtx g_unk029de388;
extern char g_unk029de3c8;
extern char g_unk029de3c9;
extern InitMtl *g_unk029de420;
extern i32 vport_inval;
extern char g_texAnmVars[0x100][0x15];
extern i32 g_unk029df928;
extern i32 g_unk029df92c;
extern NUMTX NuPortalLocalView;
extern unsigned char g_dynamicLightUsed[20];
extern u32 g_unk029df984;
extern i32 g_unk029df988;
extern "C" extern "C" u32 nta_sig_old;
extern CameraSavedState CameraSavedStates[16];
extern i32 NuQFntCSModeStack[16];
extern i32 g_unk029e3ad4;
extern int g_texAnmNumVars;
extern int g_texAnmNameOp[0x40];
extern "C" extern "C" i32 nta_iframetime;
extern i16 NuPortalRoomsVisited[16];
extern u32 *g_unk029e3c58;
extern InitMtl *g_unk029e3c5c;
extern "C" extern "C" VARIPTR fstack;
extern "C" extern "C" i32 *NuPortalFrustumCount;
extern f32 g_unk029e3c6c;
// The camera's clip planes, a CameraClipPlanesBlock: the sides at 0, the wider
// sides at 16, near and far at 32, and the absolute values of the sides at 52
// and 68.
extern f32 g_unk029e3c70[84];
extern NuShadowLightManagerUnk nuspecial_shadow_manager;
extern i32 g_unk029e6408;
extern f32 zx;
extern u8 g_unk029e6410[256];
extern int nuspecial_nshadowlights;
extern i32 g_unk029e6518;
extern "C" extern "C" VARIPTR fstack_limit;
extern i32 g_unk029edb20[16];
extern InitMtl *g_defaultMtl29edb64;
extern "C" extern "C" u32 nta_sig_on;
extern NUMTX VisibilityPrimaryPlaneMatrix;
extern NUMTX VisibilityAlternateWorldMatrix;
extern NUMTX VisibilityAlternatePlaneMatrix;
extern int g_texAnmNumNames;
extern "C" extern "C" VARIPTR fstack_top;
extern NUVEC NuRndrDebBase;
extern nulight_s *nuspecial_shadowlights[4];
extern u32 *g_unk029edc94;
extern i32 NuLgtLaserCnt;
extern f32 g_unk029edc9c;
extern "C" extern "C" PC_TEXTURE_ANIM_LIST TextureAnimationListBuffer[64];
// A linear pool over a static buffer.
extern char g_unk029edfa0[0x800];
extern unsigned char QuatPushes[4];
extern u32 *g_unk029ee7a4;
extern "C" extern "C" u32 nta_sig_off;
extern NUMTX VisibilityPrimaryWorldMatrix;
extern int nuspecial_shadowLightClipOverrides[4];
extern i32 NuRndrStopUpdate;
extern u8 *g_unk029ee864;
extern i32 g_unk029ee86c;
extern i32 *g_unk029ee870;
extern i32 g_unk029ee878;
extern i32 g_unk029ee87c;
extern "C" extern "C" u8 fstackmem[0x3000];
extern u32 g_unk029f1880;
extern NUVEC NuRndrDebRangeInv;
extern i32 g_unk029f189c;
extern i32 g_unk029f18a0[32];
extern u32 NuPostEffectInitialisedFlags;
extern int nuspecial_shadowLightHaveClipOverrides;
extern NUVEC g_NumtlUnk_29f1968[8];
extern i32 g_unk029f19d4;
extern NUMTX NuCameraScalingTemplate;
extern i32 g_unk029f1a18;
extern i32 NuLgtArcLaserCnt;
extern NUMTX VisibilityAlternateAbsoluteMatrix;
extern NUVEC NuRndrDebRange;
extern Unk006e92e0Geom *g_unk029f1b04;
extern void *g_unk029f1b08;
extern void *g_unk029f1b0c;
extern i32 g_unk029f1b10;
extern PC_DYNAMIC_GEOMETRY *g_unk029f1b14;
extern Unk006e9c90Arg *g_unk029f1b18;
extern i32 g_unk029f1b1c;
extern void *g_unk029f1b20;
extern void *g_unk029f1b24;
extern void *g_unk029f1b28;
extern void *g_unk029f1b2c;
extern void *g_unk029f1b30;
extern void *g_unk029f1b34;
extern nueffecttex_s *g_nuInstSurfGeomUnk029f1b38;
extern nueffecttex_s *g_nuInstSurfGeomUnk029f1b3c;
extern PcGlobalLightingState PCGlobalLightingState;
extern nuvec_s g_unk029f1b94;
extern nuvec_s g_unk029f1ba0;
extern nuvec_s g_unk029f1bac;
extern nuvec_s g_unk029f1bb8;
extern nuvec_s g_unk029f1bc4;
extern nuvec_s g_unk029f1bd0;

unsigned int NuDebrisIdealDynamicVBSize = 0x40000;
DLMtx g_unk009a1a30 = {{1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
                        0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f}};
f32 NuPrimXScale = 1.0f;
f32 NuPrimYScale = 1.0f;
u32 g_unk009a1a78 = 0x80000;
i32 g_unk009a1a7c = -1;
u8 g_unk009a1db8[32] = {0, 0, 0, 0,  2, 0, 0, 0, 0, 0,   12, 0, 4, 0, 10,
                        0, 0, 0, 16, 0, 1, 0, 5, 0, 255, 0,  0, 0, 17};
u8 g_unk009a1dd8[32] = {0, 0, 0, 0,  2, 0, 0, 0, 0, 0,   12, 0, 4, 0, 10,
                        0, 0, 0, 16, 0, 1, 0, 5, 0, 255, 0,  0, 0, 17};
u8 g_unk009a1df8[40] = {0,  0,  0, 0, 2, 0,  0,   0, 0, 0, 12, 0, 4,
                        0,  10, 0, 0, 0, 16, 0,   1, 0, 5, 0,  0, 0,
                        24, 0,  1, 0, 5, 1,  255, 0, 0, 0, 17};
f32 g_unk009a1e20[4] = {1.0f, 1.0f, 1.0f, 1.0f};
f32 g_unk009a1e30[4] = {1.0f, -1.0f, 1.0f, 1.0f};
i32 PS2_VREZ_W = 640;
i32 PS2_VREZ_H = 224;
i32 g_unk009a1e48 = 4096;
i32 g_unk009a1e4c = 4096;
f32 g_unk009a1e50 = 0.015f;
i32 g_unk009a1e5c = 8;
i32 g_unk009a1e60 = -1;
i32 g_unk009a1e64 = -1;
i32 g_unk009a1e70 = 41943040;
void (**CurrentItemTable)(void *) = PCDisplayItemHandlerPrefix;
i32 PCClipExtentsEnabled = 1;
Unk006f1ff0Entry *g_unk009a2010 = g_unk029941f8;
__declspec(align(16)) u32 ClipOutcodeMask32[4] = {32, 32, 32, 32};
__declspec(align(16)) u32 ClipOutcodeMask16[4] = {16, 16, 16, 16};
__declspec(align(16)) u32 ClipOutcodeMask1[4] = {1, 1, 1, 1};
__declspec(align(16)) u32 ClipOutcodeMask2[4] = {2, 2, 2, 2};
__declspec(align(16)) u32 ClipOutcodeMask8[4] = {8, 8, 8, 8};
__declspec(align(16)) u32 ClipOutcodeMask4[4] = {4, 4, 4, 4};
__declspec(align(16)) f32 ClipOutcodeMinusOne[4] = {-1.0f, -1.0f, -1.0f, -1.0f};
__declspec(align(16)) f32 ClipFarLimits[4] = {1.0f, 1.0f, 1.0f, 1.0f};
int g_nutex_unresolved_tid = -1; // initialised to -1
i32 g_unk_009a2194 = -1;
i32 FrameShaderMaterialFirstCall = 1;
u32 g_unk009a21c4[4] = {0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000};
i32 g_unk009a21d4 = -1;
f32 g_unk009a227c = 1.0f;
f32 g_unk009a2280 = 0.99f;
f32 g_unk009a2284 = 12.0f;
f32 g_unk009a2288 = 0.5f;
u8 g_unk009a228c = 1;
f32 g_unk009a2290 = 1.0f;
f32 g_unk009a2294 = -1.0f;
f32 g_unk009a22d4 = 40000.0f;
char g_unk009a22d8 = 1;
f32 g_unk009a22e0 = 100000.0f;
unsigned int NuDebrisMaxVertexCount = 0;
DebrisVertex *NuDebrisVertexData = 0;
DebrisPartHeader *NuDebrisLastHeader = 0;
i32 NuDebrisFrameVertexCount = 0;
struct Unk029dcd34 **g_unk029dcd34 = 0;
i32 g_unk029dcd38 = 0;
i32 g_unk029dcd40 = 0;
f32 NuPrimXBias = 0.0f;
f32 NuPrimYBias = 0.0f;
u32 g_unk029dcd4c = 0;
u32 g_unk029dcd50 = 0;
i32 g_unk029dcd54 = 0;
i32 g_unk029dcd58 = 0;
i32 g_unk029dcd5c = 0;
i32 g_unk029dcd60 = 0;
i32 g_unk029dcd64 = 0;
i32 g_unk029dcd68 = 0;
i32 g_unk029dcd6c = 0;
i32 g_unk029dcd70 = 0;
i32 g_unk029dcd74 = 0;
i32 g_unk029dcd78 = 0;
i32 g_unk029dcd7c = 0;
Unk6f5590Shaders *g_unk029dcd80 = 0;
i32 g_unk029dcd84 = 0;
i32 g_unk029dcd88 = 0;
i32 g_unk029dcd8c = 0;
i32 g_unk029dcd90 = 0;
i32 g_unk029dcd94 = 0;
i32 g_unk029dcd9c = 0;
f32 g_unk029dcda4 = 0.0f;
f32 g_unk029dcda8 = 0.0f;
u32 g_unk029dcdac = 0;
u32 g_unk029dcdb0 = 0;
i32 g_unk029dcdb8 = 0;
i32 g_unk029dcdbc = 0;
u32 g_unk029dcdd4 = 0;
u8 *g_unk029dcdd8 = 0;
u8 *g_unk029dcddc = 0;
u8 *g_unk029dcde0 = 0;
struct nugscn_s *PCRegisteredNativeScenes[100] = {0};
__declspec(align(16)) NUVEC4BLOCK ClipCornerBlocks[2] = {0};
__declspec(align(16)) NUVEC4BLOCK ClipTransformedBlocks[2] = {0};
PC_EFFECT_SURFACE g_unk029ddd94;
PC_EFFECT_SURFACE g_unk029dddd0;
char g_unk029dddf0[128] = {0};
NuTexBmpColour g_unk029dde70[256] = {0};
__declspec(align(16)) NUMTX g_unk029de270 = {0};
__declspec(align(16)) NUMTX g_unk029de2b0 = {0};
__declspec(align(16)) NUMTX g_unk029de2f0 = {0};
f32 g_rndr_f_29de330[4] = {0};
f32 FrameShaderMaterialAnimationTime = 0.0f;
DLMtx g_unk029de348 = {0};
DLMtx g_unk029de388 = {0};
char g_unk029de3c8 = 0;
char g_unk029de3c9 = 0;
f32 g_unk029de408[4] = {0};
InitMtl *g_unk029de420 = 0;
i32 vport_inval = 0;
char g_texAnmVars[0x100][0x15] = {0};
i32 g_unk029df928 = 0;
i32 g_unk029df92c = 0;
__declspec(align(16)) NUMTX NuPortalLocalView = {0};
unsigned char g_dynamicLightUsed[20] = {0};
u32 g_unk029df984 = 0;
i32 g_unk029df988 = 0;
extern "C" extern "C" u32 nta_sig_old = 0;
CameraSavedState CameraSavedStates[16] = {0};
i32 NuQFntCSModeStack[16] = {0};
i32 g_unk029e3ad4 = 0;
int g_texAnmNumVars = 0;
int g_texAnmNameOp[0x40] = {0};
extern "C" extern "C" i32 nta_iframetime = 0;
i16 NuPortalRoomsVisited[16] = {0};
u32 *g_unk029e3c58 = 0;
InitMtl *g_unk029e3c5c = 0;
extern "C" extern "C" VARIPTR fstack = {0};
extern "C" extern "C" i32 *NuPortalFrustumCount = 0;
f32 g_unk029e3c6c = 0.0f;
f32 g_unk029e3c70[84] = {0};
NuShadowLightManagerUnk nuspecial_shadow_manager = {0};
i32 g_unk029e6408 = 0;
f32 zx = 0.0f;
u8 g_unk029e6410[256] = {0};
int nuspecial_nshadowlights = 0;
i32 g_unk029e6518 = 0;
struct PC_HG_SHADOW_PACKET PCShadowPackets[280] = {0};
extern "C" extern "C" VARIPTR fstack_limit = {0};
i32 g_unk029edb20[16] = {0};
InitMtl *g_defaultMtl29edb64 = 0;
extern "C" extern "C" u32 nta_sig_on = 0;
__declspec(align(16)) NUMTX VisibilityPrimaryPlaneMatrix = {0};
VpDevView vpDevice_29edbb0 = {0};
__declspec(align(16)) NUMTX VisibilityAlternateWorldMatrix = {0};
__declspec(align(16)) NUMTX VisibilityAlternatePlaneMatrix = {0};
int g_texAnmNumNames = 0;
extern "C" extern "C" VARIPTR fstack_top = {0};
NUVEC NuRndrDebBase = {0};
nulight_s *nuspecial_shadowlights[4] = {0};
u32 *g_unk029edc94 = 0;
i32 NuLgtLaserCnt = 0;
f32 g_unk029edc9c = 0.0f;
extern "C" extern "C" PC_TEXTURE_ANIM_LIST TextureAnimationListBuffer[64] = {0};
char g_unk029edfa0[0x800] = {0};
unsigned char QuatPushes[4] = {0};
u32 *g_unk029ee7a4 = 0;
extern "C" extern "C" u32 nta_sig_off = 0;
__declspec(align(16)) NUMTX VisibilityPrimaryWorldMatrix = {0};
int nuspecial_shadowLightClipOverrides[4] = {0};
i32 NuRndrStopUpdate = 0;
u8 *g_unk029ee864 = 0;
i32 g_unk029ee86c = 0;
i32 *g_unk029ee870 = 0;
i32 g_unk029ee878 = 0;
i32 g_unk029ee87c = 0;
extern "C" extern "C" u8 fstackmem[0x3000] = {0};
u32 g_unk029f1880 = 0;
NuTexAnmProg *g_texAnmProg = 0;
NUVEC NuRndrDebRangeInv = {0};
i32 g_unk029f189c = 0;
i32 g_unk029f18a0[32] = {0};
u32 NuPostEffectInitialisedFlags = 0;
int nuspecial_shadowLightHaveClipOverrides = 0;
NUVEC g_NumtlUnk_29f1968[8] = {0};
i32 g_unk029f19d4 = 0;
NUMTX NuCameraScalingTemplate = {0};
i32 g_unk029f1a18 = 0;
i32 NuLgtArcLaserCnt = 0;
__declspec(align(16)) NUMTX VisibilityAlternateAbsoluteMatrix = {0};
NUVEC NuRndrDebRange = {0};
MovieGrabThreads g_movieGrabThreads = {0};
Unk006e92e0Geom *g_unk029f1b04 = 0;
void *g_unk029f1b08 = 0;
void *g_unk029f1b0c = 0;
i32 g_unk029f1b10 = 0;
PC_DYNAMIC_GEOMETRY *g_unk029f1b14 = 0;
Unk006e9c90Arg *g_unk029f1b18 = 0;
i32 g_unk029f1b1c = 0;
void *g_unk029f1b20 = 0;
void *g_unk029f1b24 = 0;
void *g_unk029f1b28 = 0;
void *g_unk029f1b2c = 0;
void *g_unk029f1b30 = 0;
void *g_unk029f1b34 = 0;
nueffecttex_s *g_nuInstSurfGeomUnk029f1b38 = 0;
nueffecttex_s *g_nuInstSurfGeomUnk029f1b3c = 0;
PcGlobalLightingState PCGlobalLightingState = {0};
nuvec_s g_unk029f1b94 = {0};
nuvec_s g_unk029f1ba0 = {0};
nuvec_s g_unk029f1bac = {0};
nuvec_s g_unk029f1bb8 = {0};
nuvec_s g_unk029f1bc4 = {0};
nuvec_s g_unk029f1bd0 = {0};
