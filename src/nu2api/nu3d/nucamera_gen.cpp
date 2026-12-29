// nu2api/nu3d/nucamera_gen.cpp: __FILE__ anchor at 0x007151e0
// (NuCameraDestroy).

#include "../nu2api_types.h"
#include "../numath/nufloat.h"
#include "../numath/numtx.h"
#include "../numath/numtx_api.h"
#include "../numath/nuvec.h"
#include "nu3d_types.h"

#include "../numath/nuinline_fn_unk.h"
#include "../numath/nutrig_unk.h"
#include "../numath/nuvec4.h"
#include "nucamera.h"
#include "nugscn_unk.h"
#include <float.h>
#include <stddef.h>
#include <string.h>

struct Unk6f1e80Vp {
  f32 m[16];
};
struct Cam716b20 {
  int d[27];
};

// GLOBAL: LEGOBATMAN 0x009a6ec0
NUVEC cam_axes = {1.0f, 1.0f, 1.0f};
// GLOBAL: LEGOBATMAN 0x009a6ecc
f32 g_unk009a6ecc = 0.1f;
// GLOBAL: LEGOBATMAN 0x009a6ed0
__declspec(align(16)) NUMTX vmtx = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
                                    0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f,
                                    0.0f, 0.0f, 0.0f, 1.0f};
// GLOBAL: LEGOBATMAN 0x009a6f10
__declspec(align(16)) NUMTX g_unk009a6f10 = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
                                             0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f,
                                             0.0f, 0.0f, 0.0f, 1.0f};
// GLOBAL: LEGOBATMAN 0x009a6f50
Unk6f1e80Vp g_unk009a6f50 = {{
    1.0f,
    0.0f,
    0.0f,
    0.0f,
    0.0f,
    1.0f,
    0.0f,
    0.0f,
    0.0f,
    0.0f,
    1.0f,
    0.0f,
    0.0f,
    0.0f,
    0.0f,
    1.0f,
}};
// GLOBAL: LEGOBATMAN 0x009a6f90
__declspec(align(16)) NUMTX g_unk009a6f90 = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
                                             0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f,
                                             0.0f, 0.0f, 0.0f, 1.0f};
// GLOBAL: LEGOBATMAN 0x009a6fd0
__declspec(align(16)) NUMTX g_unk009a6fd0 = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
                                             0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f,
                                             0.0f, 0.0f, 0.0f, 1.0f};
// GLOBAL: LEGOBATMAN 0x009a7010
__declspec(align(16)) numtx_s vpc_sci_mtx = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
                                             0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f,
                                             0.0f, 0.0f, 0.0f, 1.0f};
// GLOBAL: LEGOBATMAN 0x009a7050
__declspec(align(16)) numtx_s vpc_vport_mtx = {
    1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f};
// GLOBAL: LEGOBATMAN 0x009a7090
__declspec(align(16)) NUMTX g_unk009a7090 = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
                                             0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f,
                                             0.0f, 0.0f, 0.0f, 1.0f};
// GLOBAL: LEGOBATMAN 0x009a70d0
__declspec(align(16)) NUMTX g_unk009a70d0 = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
                                             0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f,
                                             0.0f, 0.0f, 0.0f, 1.0f};
// GLOBAL: LEGOBATMAN 0x009a7110
__declspec(align(16)) NUMTX g_unk009a7110 = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
                                             0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f,
                                             0.0f, 0.0f, 0.0f, 1.0f};
// GLOBAL: LEGOBATMAN 0x009a7150
__declspec(align(16)) NUMTX g_unk009a7150 = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
                                             0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f,
                                             0.0f, 0.0f, 0.0f, 1.0f};
// GLOBAL: LEGOBATMAN 0x029f3fb0
i32 g_unk029f3fb0 = 0;
// GLOBAL: LEGOBATMAN 0x029f3fb4
i32 g_unk029f3fb4 = 0;
// GLOBAL: LEGOBATMAN 0x029f3fb8
Cam716b20 *g_cam29f3fb8 = 0;
// GLOBAL: LEGOBATMAN 0x029f3fbc
i32 g_unk029f3fbc = 0;
// GLOBAL: LEGOBATMAN 0x029f3fc0
i32 g_unk029f3fc0 = 0;
// GLOBAL: LEGOBATMAN 0x029f3fc4
i32 g_unk029f3fc4 = 0;
// GLOBAL: LEGOBATMAN 0x029f3fc8
i32 g_unk029f3fc8 = 0;

extern "C" void *NuMemAllocFn(int size, const char *file, int line);

extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);

// FUNCTION: LEGOBATMAN 0x00715180
NUCAMERA *NuCameraCreate() {
  NUCAMERA *cam = (NUCAMERA *)NuMemAllocFn(
      sizeof(NUCAMERA), SOURCE_DIR "\\nu2api\\nu3d\\nucamera_gen.cpp", 0x12a);

  NuMtxSetIdentity(&cam->mtx);

  cam->fov = 0.75f;
  cam->unknown_44 = 0.0f;
  cam->near_clip = 0.15f;
  cam->portal_nearclip = 0.0f;
  cam->far_clip = 10000.0f;
  cam->aspect = 0.75f;
  cam->scale.z = 1.0f;
  cam->scale.y = 1.0f;
  cam->scale.x = 1.0f;
  cam->far_clip_override = 0.0f;
  cam->near_clip_override = 0.0f;

  return cam;
}

// FUNCTION: LEGOBATMAN 0x007151e0
void NuCameraDestroy(NUCAMERA *camera) {
  if (camera != 0) {
    NuMemFreeFn(camera, SOURCE_DIR "\\nu2api\\nu3d\\nucamera_gen.cpp", 0x147);
  }
}

// TCS layout, from saga-pc nu2api/nu3d_includes.cpp
typedef struct nuvisiboxtreenode_s { // size 0x20
  NUVEC minimum;                     // 0x00
  NUVEC maximum;                     // 0x0c
  u16 children[2];                   // 0x18
  u16 instance_count;                // 0x1c
  u16 first_instance;                // 0x1e
} NUVISIBOXTREENODE;

// TCS layout, from saga-pc nu2api/nu3d_includes.cpp
typedef struct nuvisiboxtree_s { // size 0x1c
  u32 unknown_00;                // 0x00
  u32 root_count;                // 0x04
  u32 *roots;                    // 0x08
  f32 *far_clip;                 // 0x0c
  u16 *instances;                // 0x10
  u32 unknown_14;                // 0x14
  NUVISIBOXTREENODE *nodes;      // 0x18
} NUVISIBOXTREE;

i32 NuCameraClipTestExtents(NUVEC *, NUVEC *, NUMTX *, f32, i32);

f32 NuAtan2DAF(f32 dx, f32 dy);

void NuCameraSet(i32 a);

// GLOBAL: LEGOBATMAN 0x029f3390
NUCAMERAREFLECT global_reflect = {0};

struct Unk7162f0Block {
  u32 d[27];
};

struct CamProjView {
  char pad0[0x40];
  f32 m[16];
  u32 flags;
  f32 near_z;
  f32 far_z;
  f32 f8c;
  f32 f90;
};
struct CamSrcView {
  char pad0[0x40];
  f32 fov;
  f32 pad44;
  f32 aspect;
};
// GLOBAL: LEGOBATMAN 0x02a10b60
extern NUMTX g_unk02a10b60;
void FUN_006922f0(NUMTX *m, NUMTX *m0);

// FUNCTION: LEGOBATMAN 0x00715200
void FUN_00715200(CamProjView *c, CamSrcView *src, int skip) {
  if (!skip || !(c->flags & 1)) {
    f32 a = c->near_z;
    c->flags |= 1;
    f32 b = c->far_z;
    f32 h = src->fov * 0.5;
    i32 ang = (i32)(h * (f64)10430.378f);
    f32 cs = NuSinApprox(ang + 0x4000);
    f32 s = cs / NuSinApprox(ang);
    f32 x = c->f8c * src->aspect * s;
    f32 y = s * c->f90;
    memset(&c->m[0], 0, 0x40);
    c->m[0] = x;
    c->m[5] = y;
    c->m[10] = 2.0 / (a - b);
    c->m[11] = 1.0f;
    c->m[14] = (b * -2.0) / (a - b);
  }
  FUN_006922f0(&g_unk02a10b60, (NUMTX *)src);
  NuMtxMulVU0((NUMTX *)c, &g_unk02a10b60, (NUMTX *)&c->m[0]);
}

// GLOBAL: LEGOBATMAN 0x009a1e48
extern i32 g_unk009a1e48;
// GLOBAL: LEGOBATMAN 0x009a1e4c
extern i32 g_unk009a1e4c;
// GLOBAL: LEGOBATMAN 0x029f3f74
extern i32 PS2_REZ_W;
// GLOBAL: LEGOBATMAN 0x029f3f78
extern i32 PS2_REZ_H;
// GLOBAL: LEGOBATMAN 0x029e3c70
extern f32 g_unk029e3c70[84];

// Gribb/Hartmann extraction of the four side planes (right, left, top,
// bottom) from a clip matrix, four floats per plane, one column at a time.
#define ExtractSidePlanes(planes, m)                                           \
  do {                                                                         \
    (planes)[0].x = (m)->m03 - (m)->m00;                                       \
    (planes)[0].y = (m)->m13 - (m)->m10;                                       \
    (planes)[0].z = (m)->m23 - (m)->m20;                                       \
    (planes)[0].w = (m)->m33 - (m)->m30;                                       \
    (planes)[1].x = (m)->m03 + (m)->m00;                                       \
    (planes)[1].y = (m)->m13 + (m)->m10;                                       \
    (planes)[1].z = (m)->m23 + (m)->m20;                                       \
    (planes)[1].w = (m)->m33 + (m)->m30;                                       \
    (planes)[2].x = (m)->m03 - (m)->m01;                                       \
    (planes)[2].y = (m)->m13 - (m)->m11;                                       \
    (planes)[2].z = (m)->m23 - (m)->m21;                                       \
    (planes)[2].w = (m)->m33 - (m)->m31;                                       \
    (planes)[3].x = (m)->m03 + (m)->m01;                                       \
    (planes)[3].y = (m)->m13 + (m)->m11;                                       \
    (planes)[3].z = (m)->m23 + (m)->m21;                                       \
    (planes)[3].w = (m)->m33 + (m)->m31;                                       \
  } while (0)

#define NormalizePlane(p)                                                      \
  {                                                                            \
    NUVEC4 *p_v = (p);                                                         \
    f32 len = NuFsqrt(p_v->x * p_v->x + p_v->y * p_v->y + p_v->z * p_v->z);    \
    if (len > 0.0f) {                                                          \
      len = 1.0f / len;                                                        \
      p_v->x = p_v->x * len;                                                   \
      p_v->y = p_v->y * len;                                                   \
      p_v->z = p_v->z * len;                                                   \
      p_v->w = p_v->w * len;                                                   \
    }                                                                          \
  }

static __forceinline void TransposePlanes(f32 *out, const NUVEC4 *planes) {
  out[0] = planes[0].x;
  out[4] = planes[0].y;
  out[8] = planes[0].z;
  out[12] = planes[0].w;
  out[1] = planes[1].x;
  out[5] = planes[1].y;
  out[9] = planes[1].z;
  out[13] = planes[1].w;
  out[2] = planes[2].x;
  out[6] = planes[2].y;
  out[10] = planes[2].z;
  out[14] = planes[2].w;
  out[3] = planes[3].x;
  out[7] = planes[3].y;
  out[11] = planes[3].z;
  out[15] = planes[3].w;
}

static __forceinline void AbsTable(f32 *ab, const f32 *p) {
  ab[0] = NuFabs(p[0]);
  ab[1] = NuFabs(p[1]);
  ab[2] = NuFabs(p[2]);
  ab[3] = NuFabs(p[3]);
  ab[4] = NuFabs(p[4]);
  ab[5] = NuFabs(p[5]);
  ab[6] = NuFabs(p[6]);
  ab[7] = NuFabs(p[7]);
  ab[8] = NuFabs(p[8]);
  ab[9] = NuFabs(p[9]);
  ab[10] = NuFabs(p[10]);
  ab[11] = NuFabs(p[11]);
  ab[12] = 0.0f;
  ab[13] = 0.0f;
  ab[14] = 0.0f;
  ab[15] = 0.0f;
}

static __forceinline void BuildNearFarPlanes(f32 *out, const NUMTX *m,
                                             f32 near_clip, f32 far_clip) {
  out[0] = -m->m20;
  out[4] = -m->m21;
  out[8] = -m->m22;
  f32 dot = m->m20 * m->m30 + m->m21 * m->m31 + m->m22 * m->m32;
  out[12] = far_clip + dot;
  out[1] = m->m20;
  out[5] = m->m21;
  out[9] = m->m22;
  out[13] = -dot - near_clip;
}

// FUNCTION: LEGOBATMAN 0x00715310
void FUN_00715310() {
  NUVEC4 pa[4];
  NUVEC4 pb[4];
  __declspec(align(16)) NUMTX m;
  __declspec(align(16)) NUMTX r;

  ExtractSidePlanes(pa, &g_unk009a6fd0);

  f32 sx = 1.0f / ((f32)g_unk009a1e48 / PS2_REZ_W);
  f32 sy = 1.0f / ((f32)g_unk009a1e4c / PS2_REZ_H);

  m = g_unk009a6f10;
  m.m00 *= sx;
  m.m10 *= sx;
  m.m20 *= sx;
  m.m30 *= sx;
  m.m01 *= sy;
  m.m11 *= sy;
  m.m21 *= sy;
  m.m21 *= sy; // the game scales m21 twice and leaves m31
  NuMtxMulH(&r, &vmtx, &m);
  ExtractSidePlanes(pb, &r);

  for (i32 i = 0; i < 4; i++) {
    NormalizePlane(&pa[i]);
    NormalizePlane(&pb[i]);
  }

  TransposePlanes(g_unk029e3c70, pa);
  AbsTable(g_unk029e3c70 + 52, g_unk029e3c70);

  NUCAMERA *camera = (NUCAMERA *)(Unk7162f0Block *)&global_camera;
  BuildNearFarPlanes(g_unk029e3c70 + 32, &camera->mtx, global_camera.near_clip,
                     global_camera.far_clip);
  g_unk029e3c70[34] = NuFabs(g_unk029e3c70[32]);
  g_unk029e3c70[38] = NuFabs(g_unk029e3c70[36]);
  g_unk029e3c70[42] = NuFabs(g_unk029e3c70[40]);
  g_unk029e3c70[46] = NuFabs(g_unk029e3c70[44]);
  g_unk029e3c70[35] = NuFabs(g_unk029e3c70[33]);
  g_unk029e3c70[39] = NuFabs(g_unk029e3c70[37]);
  g_unk029e3c70[43] = NuFabs(g_unk029e3c70[41]);
  g_unk029e3c70[47] = NuFabs(g_unk029e3c70[45]);

  TransposePlanes(g_unk029e3c70 + 16, pb);
  AbsTable(g_unk029e3c70 + 68, g_unk029e3c70 + 16);
}

// GLOBAL: LEGOBATMAN 0x029e640c
extern f32 zx;
// GLOBAL: LEGOBATMAN 0x029f3414
extern f32 zy;
// GLOBAL: LEGOBATMAN 0x029e3c6c
extern f32 g_unk029e3c6c;
// GLOBAL: LEGOBATMAN 0x029edc9c
extern f32 g_unk029edc9c;

#define NUCAMERA_CLIP_CODE_EX(code, v, near_enabled, far_clip, horizontal,     \
                              vertical)                                        \
  {                                                                            \
    if ((v).z < global_camera.near_clip && (near_enabled))                     \
      (code) |= 0x20;                                                          \
    if ((v).z > (far_clip))                                                    \
      (code) |= 0x10;                                                          \
    if ((v).x < -(v).z * (horizontal))                                         \
      (code) |= 1;                                                             \
    if ((v).x > (v).z * (horizontal))                                          \
      (code) |= 2;                                                             \
    if ((v).y < -(v).z * (vertical))                                           \
      (code) |= 8;                                                             \
    if ((v).y > (v).z * (vertical))                                            \
      (code) |= 4;                                                             \
  }

// from saga-pc nu2api/nu3d_includes.cpp (NuCameraClipTestExtentsGeneric)
// FUNCTION: LEGOBATMAN 0x00715be0
i32 FUN_00715be0(NUVEC *min, NUVEC *max, NUMTX *world_mtx, f32 far_clip,
                 i32 flags, f32 *min_depth) {
  NUMTX transform;
  NUVEC corners[8];
  NUVEC view[8];
  char results[8];
  i32 i;
  if (far_clip == 0.0f) {
    far_clip = global_camera.far_clip;
  }
  if (world_mtx == NULL || world_mtx == &numtx_identity) {
    transform = vmtx;
  } else {
    NuMtxMul(&transform, world_mtx, &vmtx);
  }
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
  NuVecMtxTransform(&view[0], &corners[0], &transform);
  NuVecMtxTransform(&view[1], &corners[1], &transform);
  NuVecMtxTransform(&view[2], &corners[2], &transform);
  NuVecMtxTransform(&view[3], &corners[3], &transform);
  NuVecMtxTransform(&view[4], &corners[4], &transform);
  NuVecMtxTransform(&view[5], &corners[5], &transform);
  NuVecMtxTransform(&view[6], &corners[6], &transform);
  NuVecMtxTransform(&view[7], &corners[7], &transform);
  *min_depth = FLT_MAX;
  ((i32 *)results)[0] = 0;
  ((i32 *)results)[1] = 0;
  for (i = 0; i < 8; ++i) {
    if (view[i].z < *min_depth) {
      *min_depth = view[i].z;
    }
    NUCAMERA_CLIP_CODE_EX(results[i], view[i], (flags & 2) == 0, far_clip, zx,
                          zy);
  }
  if ((results[0] & results[1] & results[2] & results[3] & results[4] &
       results[5] & results[6] & results[7]) != 0) {
    return 0;
  }
  if ((results[0] | results[1] | results[2] | results[3] | results[4] |
       results[5] | results[6] | results[7]) == 0) {
    return 1;
  }
  if ((flags & 1) != 0) {
    return 2;
  }
  ((i32 *)results)[0] = 0;
  ((i32 *)results)[1] = 0;
  for (i = 0; i < 8; i += 4) {
    NUCAMERA_CLIP_CODE_EX(results[i], view[i], (flags & 2) == 0, far_clip,
                          g_unk029e3c6c, g_unk029edc9c);
    NUCAMERA_CLIP_CODE_EX(results[i + 1], view[i + 1], (flags & 2) == 0,
                          far_clip, g_unk029e3c6c, g_unk029edc9c);
    NUCAMERA_CLIP_CODE_EX(results[i + 2], view[i + 2], (flags & 2) == 0,
                          far_clip, g_unk029e3c6c, g_unk029edc9c);
    NUCAMERA_CLIP_CODE_EX(results[i + 3], view[i + 3], (flags & 2) == 0,
                          far_clip, g_unk029e3c6c, g_unk029edc9c);
  }
  if ((results[0] & results[1] & results[2] & results[3] & results[4] &
       results[5] & results[6] & results[7]) != 0 ||
      (results[0] | results[1] | results[2] | results[3] | results[4] |
       results[5] | results[6] | results[7]) == 0) {
    return 1;
  }
  return 2;
}

// FUNCTION: LEGOBATMAN 0x007162e0
void Unk_007162e0(i32 value) { g_unk029f3fc4 = value; }

// FUNCTION: LEGOBATMAN 0x007162f0
void GetUnk7162f0(Unk7162f0Block *out) {
  *out = (*(Unk7162f0Block *)&global_camera);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00716310
extern "C" void NuCameraSetReflect(NUCAMERA *camera, NUCAMERAREFLECT *reflect) {
  global_reflect = *reflect;
  NuCameraSet((i32)camera);
  *reflect = global_reflect;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00716350
void NuCameraSetAxes(NUVEC *axes) { cam_axes = *axes; }

// FUNCTION: LEGOBATMAN 0x00716370
void Unk_00716370(NUVEC *out) { *out = cam_axes; }

// The names of the next four are guesses that don't fit; going by the mac
// names and what each returns, they are NuCameraGetCam, NuCameraGetMtx,
// NuCameraGetViewMtx and NuCameraGetProjectionMtx.
// FUNCTION: LEGOBATMAN 0x00716390
NUCAMERA *NuCameraGetAxes(void) { return &global_camera; }

// FUNCTION: LEGOBATMAN 0x007163a0
NUMTX *NuCameraGetMtx(void) { return &global_camera.mtx; }

// FUNCTION: LEGOBATMAN 0x007163b0
NUMTX *NuCameraGetViewportMtx(void) { return &vmtx; }

// FUNCTION: LEGOBATMAN 0x007163c0
NUMTX *NuCameraGetScissorMtx(void) { return &g_unk009a6f10; }

// FUNCTION: LEGOBATMAN 0x007163d0
numtx_s *NuCameraGetClippingMtx(void) {
  return (numtx_s *)(((u8 *)&g_unk009a6f50));
}

// FUNCTION: LEGOBATMAN 0x007163e0
u8 *Unk_007163e0(void) { return ((u8 *)&g_unk009a6f90); }

// FUNCTION: LEGOBATMAN 0x007163f0
u8 *Unk_007163f0(void) { return ((u8 *)&g_unk009a70d0); }

// FUNCTION: LEGOBATMAN 0x00716400
u8 *Unk_00716400(void) { return ((u8 *)&vpc_vport_mtx); }

// FUNCTION: LEGOBATMAN 0x00716410
NUMTX *Unk_00716410(void) { return &g_unk009a6fd0; }

// FUNCTION: LEGOBATMAN 0x00716420
u8 *Unk_00716420(void) { return (u8 *)&g_unk009a7090; }

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00716430
void NuCameraGetClipMtx(NUMTX *viewport, NUMTX *scissor) {
  if (viewport != NULL) {
    *viewport = vpc_vport_mtx;
  }
  if (scissor != NULL) {
    *scissor = vpc_sci_mtx;
  }
}

// FUNCTION: LEGOBATMAN 0x00716460
NUMTX *Unk_00716460(void) { return &g_unk009a7150; }

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00716470
extern "C" void NuCameraRayCast(NUVEC *point, f32 x, f32 y) {
  point->x = x * zx;
  point->y = y * zy;
  point->z = 1.0f;
  NuVecMtxRotate(point, point, &global_camera.mtx);
}

// FUNCTION: LEGOBATMAN 0x007164b0
void Unk_007164b0(void) { g_unk029f3fb4 = 0; }

// The six clip-plane tables from 0x29e3c70, saved as one block
struct CameraClipPlanesBlock {
  f32 m[0x54];
};

// TCS layout, from saga-pc CAMERA_SAVED_STATE
struct CameraSavedState { // size 0x410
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
  CameraClipPlanesBlock planes;
};

// GLOBAL: LEGOBATMAN 0x029df990
extern CameraSavedState CameraSavedStates[16];
// GLOBAL: LEGOBATMAN 0x009a7010
struct numtx_s;

// from saga-pc nu2api/nu3d_includes.cpp (NuCameraSaveState)
// FUNCTION: LEGOBATMAN 0x007164c0
i32 FUN_007164c0(void) {
  i32 index = -1;
  if (g_unk029f3fb4 < 16) {
    CameraSavedState *state;
    index = g_unk029f3fb4++;
    state = &CameraSavedStates[index];
    state->zx = zx;
    state->camera = global_camera;
    state->zy = zy;
    state->zxs = g_unk029e3c6c;
    state->zys = g_unk029edc9c;
    state->view = vmtx;
    state->projection = g_unk009a6f10;
    state->screen = *(NUMTX *)((u8 *)&g_unk009a6f90);
    state->view_projection = g_unk009a6fd0;
    state->view_projection_scissor = vpc_sci_mtx;
    state->view_projection_viewport = *(NUMTX *)((u8 *)&vpc_vport_mtx);
    state->viewport = g_unk009a7090;
    state->view_projection_screen = *(NUMTX *)((u8 *)&g_unk009a70d0);
    state->projection_screen = g_unk009a7110;
    state->effects = g_unk029f3fb0;
    state->planes = *(CameraClipPlanesBlock *)g_unk029e3c70;
  }
  return index + 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007165f0
void NuCameraTransformView(NUVEC *view, NUVEC *world, i32 count,
                           NUMTX *matrix) {
  NUMTX transform;
  NUVEC *end = world + count;
  if (matrix != NULL) {
    NuMtxMul(&transform, matrix, &vmtx);
  } else {
    transform = vmtx;
  }
  while (world < end) {
    NuVecMtxTransform(view++, world++, &transform);
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00716660
void NuCameraTransformScreenClip(NUVEC *screen, NUVEC *world, i32 count,
                                 NUMTX *matrix) {
  NUMTX transform;
  NUVEC *end = world + count;
  if (matrix != NULL) {
    NuMtxMulH(&transform, matrix, &vpc_vport_mtx);
    while (world < end) {
      NuVecMtxTransformH(screen++, world++, &transform);
    }
  } else {
    while (world < end) {
      NuVecMtxTransformH(screen++, world++, &vpc_vport_mtx);
    }
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007166f0
void FUN_007166f0(NUVEC *screen, NUVEC *world, i32 count, NUMTX *matrix) {
  NUMTX transform;
  NUVEC *end = world + count;
  if (matrix != NULL) {
    NuMtxMulH(&transform, matrix, &vpc_sci_mtx);
  } else {
    transform = vpc_sci_mtx;
  }
  while (world < end) {
    NuVecMtxTransformH(screen++, world++, &transform);
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00716770
void FUN_00716770(NUVEC *screen, NUVEC *world, i32 count, NUMTX *matrix) {
  NUMTX transform;
  NUVEC *end = world + count;
  if (matrix != NULL) {
    NuMtxMulH(&transform, matrix, (NUMTX *)((u8 *)&g_unk009a70d0));
  } else {
    transform = *(NUMTX *)((u8 *)&g_unk009a70d0);
  }
  while (world < end) {
    NuVecMtxTransformH(screen++, world++, &transform);
  }
}

// 0x00692950 is a jmp thunk to NuVec4MtxTransformVU0.
void FUN_00692950(NUVEC4 *out, NUVEC4 *in, NUMTX *m);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007167f0
extern "C" void NuCameraTransformScreenVU0(NUVEC4 *screen, NUVEC4 *world,
                                           i32 count, NUMTX *matrix) {
  NUMTX transform;
  NUVEC4 *end = world + count;
  if (matrix != NULL) {
    NuMtxMulVU0(&transform, matrix, (NUMTX *)((u8 *)&g_unk009a70d0));
  } else {
    transform = *(NUMTX *)((u8 *)&g_unk009a70d0);
  }
  while (world < end) {
    FUN_00692950(screen++, world++, &transform);
  }
}
void NuVec4MtxTransform(NUVEC4 *out, const NUVEC *v, const NUMTX *m);

// FUNCTION: LEGOBATMAN 0x00716860
i32 NuCameraClipTestSphere(NUVEC *v, f32 r, NUMTX *m) {
  NUVEC a;
  NUVEC4 b;
  NuVecMtxTransform(&a, v, m);
  NuVecMtxTransform(&a, &a, &vmtx);
  if (!(0.0f > (a.z - global_camera.near_clip) + r) &&
      !(0.0f > (global_camera.far_clip - a.z) + r)) {
    NuVec4MtxTransform(&b, &a, &g_unk009a7150);
    r = -r;
    if (!(b.x < r) && !(b.y < r) && !(b.z < r) && !(b.w < r))
      return 0;
  }
  return 1;
}

i32 Unk_00691d00(void);

// FUNCTION: LEGOBATMAN 0x00716930
int FUN_00716930(NUVEC *pts, int count, NUMTX *m) {
  NUMTX mtx;
  int common;
  int i;
  if (m != 0) {
    NuMtxMulH(&mtx, m, &vmtx);
  } else {
    mtx = vmtx;
  }
  common = -1;
  for (i = 0; i < count; ++i) {
    NUVEC t;
    int flags;
    NuVecMtxTransform(&t, &pts[i], &mtx);
    flags = 0;
    if (t.z < global_camera.near_clip) {
      flags |= 0x20;
    }
    if (t.z > global_camera.far_clip) {
      flags |= 0x10;
    }
    if (t.x < -t.z * zx) {
      flags |= 1;
    }
    if (t.x > t.z * zx) {
      flags |= 2;
    }
    if (t.y < -t.z * zy) {
      flags |= 8;
    }
    if (t.y > t.z * zy) {
      flags |= 4;
    }
    common &= flags;
  }
  return common;
}

// FUNCTION: LEGOBATMAN 0x00716a40
i32 Unk_00716a40(const void *a) {
  return ((i32 (*)(const void *, const void *))Unk_00691d00)(
             a, ((u8 *)&vpc_vport_mtx)) == 0;
}

// FUNCTION: LEGOBATMAN 0x00716a60
i32 Unk_00716a60(const void *a) {
  return ((i32 (*)(const void *, const void *))Unk_00691d00)(a, &vpc_sci_mtx) ==
         0;
}

// FUNCTION: LEGOBATMAN 0x00716a80
f32 DistSqrToUnk716a80(nuvec_s *a) {
  return NuVecDistSqr(a, (NUVEC *)&global_camera.mtx.m30, 0);
}

// FUNCTION: LEGOBATMAN 0x00716aa0
f32 DistToUnk716aa0(nuvec_s *a) {
  return NuVecDist(a, (NUVEC *)&global_camera.mtx.m30, 0);
}

// FUNCTION: LEGOBATMAN 0x00716ac0
void GetUnk716ac0(nuvec_s *out) { *out = (*(NUVEC *)&global_camera.mtx.m30); }

// FUNCTION: LEGOBATMAN 0x00716ae0
void GetUnk716ae0(nuvec_s *out) { *out = (*(NUVEC *)&global_camera.mtx.m30); }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00716b00
extern "C" void NuCameraGetClippingRatios(f32 *horizontal, f32 *vertical) {
  *horizontal = zx;
  *vertical = zy;
}
Cam716b20 g_cam29f2de0 = {0};
// GLOBAL: LEGOBATMAN 0x029f2e4c
static i16 NuPortalCameraRoom = 0;
Cam716b20 g_cam29f3d90 = {0};

// FUNCTION: LEGOBATMAN 0x00716b20
void SetCameraUnk716b20(Cam716b20 *cam) {
  if (cam != g_cam29f3fb8 && g_cam29f3fb8 == 0) {
    g_cam29f2de0 = *(Cam716b20 *)&global_camera;
  }
  if (cam != 0) {
    g_cam29f3d90 = *(Cam716b20 *)&global_camera;
    NuCameraSet((i32)((i32)&g_cam29f2de0));
  }
  g_cam29f3fb8 = cam;
}

// FUNCTION: LEGOBATMAN 0x00716b80
void Unk_00716b80(void) {
  if ((i32)g_cam29f3fb8 == 1) {
    NuCameraSet((i32)((i32)&g_cam29f3d90));
  }
}

// FUNCTION: LEGOBATMAN 0x00716ba0
void Unk_00716ba0(void) {
  if ((i32)g_cam29f3fb8 == 1) {
    NuCameraSet((i32)((i32)&g_cam29f2de0));
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00716bc0
i32 NuCameraClipTestExtentsAxisAligned(nuvec_s *center, nuvec_s *extent,
                                       f32 far_clip) {
  struct __declspec(align(16)) BoundProjection {
    nuvec_s sides;
    f32 fourth;
    f32 far_plane;
    f32 near_plane;
  } distance;
  struct BoundProjection radius;

  f32 saved_far = g_unk029e3c70[44];
  if (far_clip != 0.0f) {
    g_unk029e3c70[44] -= global_camera.far_clip;
    g_unk029e3c70[44] += far_clip;
  }
  NuVecMtxTransform(&distance.sides, center, (numtx_s *)g_unk029e3c70);
  distance.fourth = (center->x * g_unk029e3c70[3]) +
                    (center->y * g_unk029e3c70[7]) +
                    (center->z * g_unk029e3c70[11]) + g_unk029e3c70[15];
  distance.far_plane = (center->x * g_unk029e3c70[32]) +
                       (center->y * g_unk029e3c70[36]) +
                       (center->z * g_unk029e3c70[40]) + g_unk029e3c70[44];
  distance.near_plane = (center->x * g_unk029e3c70[33]) +
                        (center->y * g_unk029e3c70[37]) +
                        (center->z * g_unk029e3c70[41]) + g_unk029e3c70[45];
  NuVecMtxTransform(&radius.sides, extent, (numtx_s *)&g_unk029e3c70[52]);
  radius.fourth = (extent->x * g_unk029e3c70[55]) +
                  (extent->y * g_unk029e3c70[59]) +
                  (extent->z * g_unk029e3c70[63]);
  radius.far_plane = (extent->x * g_unk029e3c70[34]) +
                     (extent->y * g_unk029e3c70[38]) +
                     (extent->z * g_unk029e3c70[42]);
  radius.near_plane = (extent->x * g_unk029e3c70[35]) +
                      (extent->y * g_unk029e3c70[39]) +
                      (extent->z * g_unk029e3c70[43]);
  g_unk029e3c70[44] = saved_far;

  if (distance.sides.x < -radius.sides.x ||
      distance.sides.y < -radius.sides.y ||
      distance.sides.z < -radius.sides.z || distance.fourth < -radius.fourth ||
      distance.far_plane < -radius.far_plane ||
      distance.near_plane < -radius.near_plane) {
    return 0;
  }
  if (distance.sides.x < radius.sides.x || distance.sides.y < radius.sides.y ||
      distance.sides.z < radius.sides.z || distance.fourth < radius.fourth) {
    NuVecMtxTransform(&distance.sides, center, (numtx_s *)&g_unk029e3c70[16]);
    distance.fourth = center->x * g_unk029e3c70[19] +
                      center->y * g_unk029e3c70[23] +
                      center->z * g_unk029e3c70[27] + g_unk029e3c70[31];
    NuVecMtxTransform(&radius.sides, extent, (numtx_s *)&g_unk029e3c70[68]);
    radius.fourth = extent->x * g_unk029e3c70[71] +
                    extent->y * g_unk029e3c70[75] +
                    extent->z * g_unk029e3c70[79] + g_unk029e3c70[83];
    if (distance.sides.x < radius.sides.x ||
        distance.sides.y < radius.sides.y ||
        distance.sides.z < radius.sides.z || distance.fourth < radius.fourth) {
      return 2;
    }
  }
  return 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00716ee0
f32 NuCameraFocalLenToFOV(f32 focal_length) {
  // 17.5 here; TCS (saga-pc) has 18.0
  f32 ratio = (f32)(17.5 / focal_length);
  f32 result = (f32)(NuAtan2DAF(ratio, 1.0f) * 9.58738019107841e-5 * 2.0);
  return result;
}

// FUNCTION: LEGOBATMAN 0x00716f20
f32 NuCameraFOVToFocalLen(f32 fov) {
  fov = (f32)(fov * 0.5);
  f32 s = NuSinApprox((i32)(fov * 10430.3779296875));
  return (f32)(17.5 /
               (s / NuSinApprox(0x4000 - (i32)(fov * -10430.3779296875))));
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00716f80
extern "C" f32 NuCameraCalcAperture(f32 focal_length, f32 root_fstop) {
  f32 aperture;

  root_fstop = root_fstop * root_fstop;
  if (focal_length == 0.0f || root_fstop == 0.0f) {
    aperture = 0.0f;
  } else {
    aperture = focal_length / root_fstop;
  }
  return aperture;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00716fd0
extern "C" f32 NuCameraCalcRootFStop(f32 focal_length, f32 aperture) {
  f32 ratio;

  if (focal_length == 0.0f || aperture == 0.0f) {
    ratio = 0.0f;
  } else {
    ratio = focal_length / aperture;
  }
  return NuFsqrt(ratio);
}

// FUNCTION: LEGOBATMAN 0x00717030
void FUN_00717030(f32 x, f32 y, NUVEC *out_near, NUVEC *out_far,
                  NUCAMERA *cam) {
  NUVEC a, b;
  if (cam == 0) {
    cam = (NUCAMERA *)(Unk7162f0Block *)&global_camera;
  }
  f32 half = cam->fov * 0.5;
  i32 ang = (i32)(half * 10430.3779296875);
  f32 s = NuSinApprox(ang);
  f32 t = s / NuSinApprox(ang + 0x4000);
  f32 vx = (x * 2.0 - 1.0) * t / cam->aspect;
  f32 vy = (1.0 - y * 2.0) * t;
  a.x = vx * cam->near_clip;
  a.y = vy * cam->near_clip;
  a.z = cam->near_clip;
  b.x = vx * cam->far_clip;
  b.y = vy * cam->far_clip;
  b.z = cam->far_clip;
  if (cam->unknown_44 > 0.0f) {
    VuVec c, d;
    c.x = cam->unknown_44 * (x - 0.5);
    c.y = -((y - 0.5) * cam->unknown_44 * cam->aspect);
    c.z = cam->near_clip;
    a = *(NUVEC *)&c;
    d = VuVec(0.0f, 0.0f, 1.0f, 1.0f) * cam->far_clip;
    d = d + c;
    b = *(NUVEC *)&d;
  }
  NuVecMtxTransform(out_near, &a, (NUMTX *)cam);
  NuVecMtxTransform(out_far, &b, (NUMTX *)cam);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00717200
void BoxTreeRndrRec(NUVISIBOXTREE *tree, u8 *results, NUVISIBOXTREENODE *node,
                    i32 instance_count, f32 far_clip, NUGSCN *scene) {
  if (node->children[0] == 0xffff) {
    i32 clip = NuCameraClipTestExtents(&node->minimum, &node->maximum,
                                       &numtx_identity, far_clip, 0);
    u32 instance = tree->instances[node->first_instance];
    results[instance >> 2] |= clip << ((instance & 3) * 2);
  } else {
    i32 clip = NuCameraClipTestExtents(&node->minimum, &node->maximum,
                                       &numtx_identity, far_clip, 1);
    if (clip == 0) {
      return;
    }
    if (clip == 1) {
      for (i32 i = 0; i < node->instance_count; ++i) {
        u32 instance = tree->instances[node->first_instance + i];
        results[instance >> 2] |= 1 << ((instance & 3) * 2);
      }
    } else {
      BoxTreeRndrRec(tree, results, &tree->nodes[node->children[0]],
                     instance_count, far_clip, scene);
      BoxTreeRndrRec(tree, results, &tree->nodes[node->children[1]],
                     instance_count, far_clip, scene);
    }
  }
}

struct NuBoxTreeVisibility {
  i32 instance_count;  // 0x00
  u32 unknown_04;      // 0x04
  NUVISIBOXTREE *tree; // 0x08
  u32 unknown_0c[5];   // 0x0c
  u8 *clip_results;    // 0x20
  u32 unknown_24;      // 0x24
  u32 state;           // 0x28
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00717300
void NuVisiBoxTree(NuBoxTreeVisibility *visibility, NUGSCN *scene) {
  if (visibility->tree != NULL && g_unk029f3fc8 != 0) {
    for (u32 i = 0; i < visibility->tree->root_count; ++i) {
      NUVISIBOXTREE *tree = visibility->tree;
      BoxTreeRndrRec(tree, visibility->clip_results,
                     &tree->nodes[tree->roots[i]], visibility->instance_count,
                     tree->far_clip[i], scene);
    }
    visibility->state |= 8;
  } else {
    visibility->state &= ~8;
  }
}

struct TbView;
// GLOBAL: LEGOBATMAN 0x029f1a60
extern TbView *g_timeBarTable[16];
void AnimationDiagnosticNoOp(void);

static __declspec(noinline) void *TimeBarGetSet(i32 set);

static __declspec(noinline) void TimeBarRemoveSet(i32 set);

// FUNCTION: LEGOBATMAN 0x00717370
i32 TimeBarAddSet(void *timebar) {
  if (0) {
    // Called somewhere in this object and optimised out; where isn't known.
    TimeBarRemoveSet(0);
    TimeBarGetSet(0);
  }
  for (i32 i = 0; i < 16; ++i) {
    if (((void **)g_timeBarTable)[i] == NULL) {
      ((void **)g_timeBarTable)[i] = timebar;
      return i - 1;
    }
  }
  AnimationDiagnosticNoOp();
  return 0;
}

// g_timeBarTable[0] is the slot TimeBarAddSet reports as -1.
// FUNCTION: LEGOBATMAN 0x007173a0
static __declspec(noinline) void TimeBarRemoveSet(i32 set) {
  ((void **)g_timeBarTable)[set + 1] = NULL;
}

// FUNCTION: LEGOBATMAN 0x007173b0
static __declspec(noinline) void *TimeBarGetSet(i32 set) {
  return ((void **)g_timeBarTable)[set + 1];
}
