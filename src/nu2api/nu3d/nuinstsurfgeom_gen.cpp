// nu2api/nu3d/nuinstsurfgeom_gen.cpp (leaked __FILE__ in Destroy).

#include "../../gameapi/gameobject_unk.h"
#include "../nucore/common.h"
#include "../nucore/nuapi_unk.h"
#include "../numath/numtx.h"
#include "../numath/numtx_api.h"
#include "nu3d_types.h"
#include <stddef.h>

struct Unk006f3fe0Out;
struct PC_GEOMETRY_OUTPUT;
struct InstSurfEntry44 {
  void *key;
  i32 x4; // element count
  i32 x8;
  void *xc;
  void *x10;
  void *x14;
  char pad18[0x24 - 0x18];
  i32 x24;
  char pad28[0x2c - 0x28];
};

// GLOBAL: LEGOBATMAN 0x029f3ebc
i32 g_nuInstSurfGeomUnk029f3ebc = 0;
// GLOBAL: LEGOBATMAN 0x029f3ec0
i32 g_unk029f3ec0 = 0;
// GLOBAL: LEGOBATMAN 0x029f3ec4
InstSurfEntry44 *g_unk029f3ec4 = 0;
// GLOBAL: LEGOBATMAN 0x029f3ec8
i32 g_unk029f3ec8 = 0;
// GLOBAL: LEGOBATMAN 0x029f3ecc
Unk006f3fe0Out *g_nuInstSurfGeomUnk029f3ecc = 0;
// GLOBAL: LEGOBATMAN 0x029f3ed0
void *g_nuInstSurfGeomUnk029f3ed0 = 0;
// GLOBAL: LEGOBATMAN 0x029f3ed4
i32 g_unk029f3ed4 = 0;
// GLOBAL: LEGOBATMAN 0x029f3ed8
PC_GEOMETRY_OUTPUT *g_nuInstSurfGeomUnk029f3ed8 = 0;
// GLOBAL: LEGOBATMAN 0x029f3edc
void *g_nuInstSurfGeomUnk029f3edc = 0;
// GLOBAL: LEGOBATMAN 0x029f3ee0
i32 NuAnimDataBitCountInitialized = 0;
// from saga nu2api/nu3d/nu3d_includes.cpp
// GLOBAL: LEGOBATMAN 0x029f3ee4
f32 nu2api_paused = 0.0f;

extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);

extern i32 g_nuInstSurfGeomUnk009a2464;

// FUNCTION: LEGOBATMAN 0x00709dc0
i32 NuInstSurfGeom_GetUnk009a2464(void) { return g_nuInstSurfGeomUnk009a2464; }

i32 FUN_006f3f00(void);

// FUNCTION: LEGOBATMAN 0x00709dd0
void Unk_00709dd0(void) { g_nuInstSurfGeomUnk029f3ebc = FUN_006f3f00(); }

// FUNCTION: LEGOBATMAN 0x00709de0
i32 NuInstSurfGeom::Destroy() {
  if (g_nuInstSurfGeomUnk029f3ed0 != NULL)
    NuMemFreeFn(g_nuInstSurfGeomUnk029f3ed0,
                SOURCE_DIR "\\nu2api\\nu3d\\nuinstsurfgeom_gen.cpp", 0x84);
  if (g_nuInstSurfGeomUnk029f3edc != NULL)
    NuMemFreeFn(g_nuInstSurfGeomUnk029f3edc,
                SOURCE_DIR "\\nu2api\\nu3d\\nuinstsurfgeom_gen.cpp", 0x86);
  (*(i32 *)&g_nuInstSurfGeomUnk029f3ecc) = 0;
  g_nuInstSurfGeomUnk029f3ed0 = NULL;
  (*(i32 *)&g_nuInstSurfGeomUnk029f3ed8) = 0;
  g_nuInstSurfGeomUnk029f3edc = NULL;
  DestroyPS();
  g_nuInstSurfGeomUnk029f3ebc = 0;
  return 1;
}

struct RelHolder;
i32 FUN_006e92a0(RelHolder *h);
extern "C" void *NuMemAllocFn(int size, const char *file, int line);

struct IsgMesh {
  u32 skin_id;
  u32 element_count;
  char pad8[0x14 - 8];
  u8 f14;
  char pad15[0x78 - 0x15];
};
struct IsgSurf {
  u32 skin_id;
  i32 record_count;
  char pad8[0x1c - 8];
};
struct IsgKey {
  u32 kind;
  u32 record_count;
  u32 skin_ref_count;
  IsgMesh *records;
  IsgSurf *skin_refs;
};

struct GeomStrip;
i32 PcGeometryBackendAvailable(void);
i32 FUN_006e90b0(GeomStrip *g, i32 count);

struct Item00737320 {
  u8 pad0[0x284];
  i32 f284;
  i32 f288;
  u32 pad28c[(0x2ac - 0x28c) / 4];
  u32 list[8];
  i32 count; // 0x2cc
};
struct Out00737320 {
  i32 f0;
  i32 f4;
  i32 count;
  u32 *list;
  u32 mtx[0x20];
};
struct Src00737320 {
  i32 first;
};
#include "nuspecial.h"

// TCS layout, from saga-pc nu2api/nu3d/nudlist.h
typedef struct nudisplaylistitem_s { // size 0x10
  u8 type;                           // 0x0
  u8 id;                             // 0x1
  u8 unknown_02[2];                  // 0x2
  void *next;                        // 0x4
  u32 data[2];                       // 0x8
} NUDISPLAYLISTITEM;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct nurndrlibstate_s { // size 0x34
  u32 unknown_00[2];              // 0x00
  struct numtl_s *mtl;            // 0x08
  u32 unknown_0c[2];              // 0x0c
  i32 tex_id;                     // 0x14
  u16 unknown_18;                 // 0x18
  u16 unknown_1a;                 // 0x1a
  u16 unknown_1c;                 // 0x1c
  i16 konst_id;                   // 0x1e
  i32 global_id;                  // 0x20
  i16 lights_id;                  // 0x24
  u16 unknown_26;                 // 0x26
  u16 unknown_28;                 // 0x28
  u16 unknown_2a;                 // 0x2a
  i16 camera_id;                  // 0x2c
  i16 fog_id;                     // 0x2e
  i16 vertex_groups_id;           // 0x30
  i16 reflection_id;              // 0x32
} NURNDRLIBSTATE;

// TCS layout, from saga-pc nu2api/nu3d/nudlist.h
typedef struct nudisplaylist_s {       // size 0x44
  struct nudisplay_list_s *scene;      // 0x00
  i32 material_id;                     // 0x04
  struct nurndrlibstate_s *state;      // 0x08
  NUDISPLAYLISTITEM *mtl_item;         // 0x0c
  NUDISPLAYLISTITEM *first;            // 0x10
  NUDISPLAYLISTITEM *mtl_last;         // 0x14
  NUDISPLAYLISTITEM *dynamic_geometry; // 0x18
  u32 texture_slots;                   // 0x1c
  u32 bitfield;                        // 0x20
  NUDISPLAYLISTITEM *items;            // 0x24
  NUDISPLAYLISTITEM *scene_first[2];   // 0x28
  NUDISPLAYLISTITEM *scene_next;       // 0x30
  i32 scene_buffer;                    // 0x34
  i32 scene_item_count;                // 0x38
  u8 unknown_003c[8];                  // 0x3c
} NUDISPLAYLIST;

void NuDisplayListResetMaterialCursor(NUDISPLAYLIST *list);

struct Unk6eaf10;

struct Unk72b080Buf {
  char pad0[8];
  Unk6eaf10 *f8;
  char padc[4];
  u8 *f10;
  u8 *f14;
  char pad18[0x44 - 0x18];
};

// One cascade of a dynamic light (unk_00734e80.cpp), saga NURNDRLIGHTRECORD.
// corners[8] and [9] start as the empty bounds.
struct Unk72b080 {
  NUMTX view;       // 0x000
  NUMTX projection; // 0x040
  NUMTX viewproj;   // 0x080
  u32 padc0[8];
  NUVEC4 corners[10]; // 0x0e0
  NUVEC4 planes[12];  // 0x180
  i32 plane_count;    // 0x240
  u32 pad244[3];
  NUVEC4 far_plane; // 0x250
  NUVEC4 center;    // 0x260
  NUVEC4 endpoint;  // 0x270
  f32 radius;       // 0x280
  Unk72b080Buf *bufs[2];
  Unk6eaf10 *srcs[2];
  char pad294[0x2cc - 0x294];
  i32 f2cc;
  void Init(u32 *mem, u32 end);
};
static inline f32 ClipFabs(f32 v) {
  f32 rv;
  *(i32 *)&rv = *(i32 *)&v & 0x7fffffff;
  return rv;
}

static inline f32 ClipLenSq(const NUVEC *a) {
  return (a->x * a->x) + (a->y * a->y) + (a->z * a->z);
}

struct __declspec(align(16)) ClipV4 {
  f32 x, y, z, w;
  void SumTo(ClipV4 *r, const ClipV4 *o) const {
    r->x = x + o->x;
    r->y = y + o->y;
    r->z = z + o->z;
  }
  void Set(f32 v) {
    x = v;
    y = v;
    z = v;
    w = v;
  }
  ClipV4 &operator=(const ClipV4 &o) {
    x = o.x;
    y = o.y;
    z = o.z;
    w = o.w;
    return *this;
  }
};
struct ClipBox00738e60 {
  ClipV4 mn;
  ClipV4 mx;
};

struct ClipLight738e60 {
  i32 type;
  char pad04[0x2e0 - 4];
  ClipBox00738e60 boxes[1]; // stride 0x2d0
  char pad300[0x1260 - 0x300];
  i32 count;
  int FUN_00738e60(ClipV4 *a, ClipV4 *b);
  int FUN_00735180(ClipV4 *a, ClipV4 *b);
  int FUN_00736250(ClipV4 *a, ClipV4 *b);
};

struct ClipShadowItem { // stride 0x2d0
  NUMTX view;
  NUMTX proj;     // 0x40
  NUMTX viewproj; // 0x80
  f32 fc0;
  f32 fc4;
  char padc8[0x160 - 0xc8];
  ClipV4 mn; // 0x160
  ClipV4 mx; // 0x170
  char pad180[0x2d0 - 0x180];
};
struct ClipSpotLight { // ClipLight738e60 of type 1
  i32 type;
  char pad04[0xc];
  NUVEC pos; // 0x10
  char pad1c[0x34 - 0x1c];
  f32 range; // 0x34
  char pad38[0x180 - 0x38];
  ClipShadowItem items[6]; // 0x180
  i32 count;               // 0x1260
};
__declspec(noinline) static ClipV4 *ClipVec4Max(ClipV4 *out, const ClipV4 *a,
                                                const ClipV4 *b) {
  struct {
    f32 x, y, z, w;
  } r;
  r.w = a->w > b->w ? a->w : b->w;
  r.z = a->z > b->z ? a->z : b->z;
  r.y = a->y > b->y ? a->y : b->y;
  r.x = a->x > b->x ? a->x : b->x;
  out->x = r.x;
  out->y = r.y;
  out->z = r.z;
  out->w = r.w;
  return out;
}

// Local copies of the vec4 min/max statics of unk_007040c0.cpp (register
// convention only reproduces with a same-TU definition).
__declspec(noinline) static ClipV4 *ClipVec4Min(ClipV4 *out, const ClipV4 *a,
                                                const ClipV4 *b) {
  struct {
    f32 x, y, z, w;
  } r;
  r.w = a->w < b->w ? a->w : b->w;
  r.z = a->z < b->z ? a->z : b->z;
  r.y = a->y < b->y ? a->y : b->y;
  r.x = a->x < b->x ? a->x : b->x;
  out->x = r.x;
  out->y = r.y;
  out->z = r.z;
  out->w = r.w;
  return out;
}
void FUN_006889b0(NUMTX *mtx, f32 fovy, f32 aspect, f32 zNear, f32 zFar);
void FUN_00688a70(NUMTX *mtx, f32 w, f32 h, f32 n, f32 f);

i32 FUN_00716930(nuvec_s *pts, i32 count, numtx_s *m);

#define MAX(a, b) ((a) > (b) ? (a) : (b))

#define MIN(a, b) ((a) < (b) ? (a) : (b))

// Finds or makes the shadow frustum of a point light that covers the box a-b;
// returns the bit of the frustum used, 0 when there is none.
// FUNCTION: LEGOBATMAN 0x00735180
int ClipLight738e60::FUN_00735180(ClipV4 *a, ClipV4 *b) {
  ClipSpotLight *light = (ClipSpotLight *)this;
  ClipV4 corner[8];
  corner[0].x = a->x;
  corner[0].y = a->y;
  corner[0].z = a->z;
  corner[0].w = 1.0f;
  corner[1].x = a->x;
  corner[1].y = b->y;
  corner[1].z = a->z;
  corner[1].w = 1.0f;
  corner[2].x = b->x;
  corner[2].y = b->y;
  corner[2].z = a->z;
  corner[2].w = 1.0f;
  corner[3].x = b->x;
  corner[3].y = a->y;
  corner[3].z = a->z;
  corner[3].w = 1.0f;
  corner[4].x = a->x;
  corner[4].y = a->y;
  corner[4].z = b->z;
  corner[4].w = 1.0f;
  corner[5].x = a->x;
  corner[5].y = b->y;
  corner[5].z = b->z;
  corner[5].w = 1.0f;
  corner[6].x = b->x;
  corner[6].y = b->y;
  corner[6].z = b->z;
  corner[6].w = 1.0f;
  corner[7].x = b->x;
  corner[7].y = a->y;
  corner[7].z = b->z;
  corner[7].w = 1.0f;

  f32 range_sq = light->range * light->range;
  i32 i;
  bool in_range = false;
  for (i = 0; i != 8; i++) {
    ClipV4 d;
    NuVecSubInline((f32 *)((NUVEC *)&d), (f32 *)((NUVEC *)&corner[i]),
                   (f32 *)(&light->pos));
    f32 dist_sq = ClipLenSq((NUVEC *)&d);
    if (dist_sq < range_sq) {
      in_range = true;
      break;
    }
  }
  if (!in_range) {
    return 0;
  }

  {
    ClipV4 sum;
    ((NUVEC *)&sum)->x = ((NUVEC *)a)->x + ((NUVEC *)b)->x;
    ((NUVEC *)&sum)->y = ((NUVEC *)a)->y + ((NUVEC *)b)->y;
    ((NUVEC *)&sum)->z = ((NUVEC *)a)->z + ((NUVEC *)b)->z;
    ClipV4 centre;
    ((NUVEC *)&centre)->x = ((NUVEC *)&sum)->x * 0.5;
    ((NUVEC *)&centre)->y = ((NUVEC *)&sum)->y * 0.5;
    ((NUVEC *)&centre)->z = ((NUVEC *)&sum)->z * 0.5;
    ClipV4 dir;
    dir.x = centre.x - light->pos.x;
    dir.y = centre.y - light->pos.y;
    dir.z = centre.z - light->pos.z;
    NuVecNorm((nuvec_s *)&dir, (nuvec_s *)&dir);
    dir.w = 1.0f;
    f32 step = light->range / 3.0;
    dir.x = step * dir.x;
    dir.y = step * dir.y;
    dir.z = step * dir.z;
    NUVEC pts[8];
    for (i = 0; i != 8; i++) {
      pts[i] = *(NUVEC *)&corner[i];
    }
    if (FUN_00716930((nuvec_s *)pts, 8, NULL)) {
      bool visible = false;
      for (i = 0; i != 3; i++) {
        for (i32 k = 0; k != 8; k++) {
          pts[k].x += dir.x;
          pts[k].y += dir.y;
          pts[k].z += dir.z;
        }
        if (!FUN_00716930((nuvec_s *)pts, 8, NULL)) {
          visible = true;
          break;
        }
      }
      if (!visible) {
        return 0;
      }
    }
  }

  f32 fov = g_unk009a2340;
  f32 half = fov * 0.5;
  f32 tangent = NuSinApprox((i32)(half * 182.04444885253906)) /
                NuSinApprox(0x4000 - (i32)(half * -182.04444885253906));
  i32 best = -1;
  NUMTX best_view;
  NUMTX best_proj;
  NUMTX best_viewproj;
  for (i = 0; i != light->count; i++) {
    ClipShadowItem *it = &light->items[i];
    ClipV4 t0;
    ClipV4 t1;
    ClipV4 sum;
    ClipVec4Max(&t1, &it->mx, b)->SumTo(&sum, ClipVec4Min(&t0, &it->mn, a));
    ClipV4 at;
    at.x = sum.x * 0.5;
    at.y = sum.y * 0.5;
    at.z = sum.z * 0.5;
    NUVEC up;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    NUMTX view;
    NuMtxLookAtD3D((numtx_s *)&view, (nuvec_s *)&light->pos, (nuvec_s *)&at,
                   (nuvec_s *)&up);
    NUMTX proj;
    FUN_006889b0(&proj, fov, 1.0f, 1.0f, 100.0f);
    NUMTX viewproj;
    NuMtxMulH(&viewproj, &view, &proj);
    ClipV4 mn;
    ClipV4 mx;
    mn.Set(3.4028234663852886e+38f);
    mx.Set(-3.4028234663852886e+38f);
    for (i32 k = 0; k != 8; k++) {
      ClipV4 p;
      NuVec4MtxTransformH((nuvec4_s *)&p, (const nuvec4_s *)&corner[k],
                          &viewproj);
      if (p.w < 0.0f) {
        mx.w = -1.0f;
        break;
      }
      p.x /= p.w;
      p.y /= p.w;
      p.z /= p.w;
      ClipV4 lo;
      mn = *ClipVec4Min(&lo, &mn, &p);
      ClipV4 hi;
      mx = *ClipVec4Max(&hi, &mx, &p);
    }
    if (mx.w <= 0.0f) {
      continue;
    }
    if (mn.w <= 0.0f) {
      return 0;
    }
    if (mx.x > 1.0f || mx.y > 1.0f || mn.x < -1.0f || mn.y < -1.0f) {
      continue;
    }
    ClipV4 mn2;
    ClipV4 mx2;
    mn2.Set(3.4028234663852886e+38f);
    mx2.Set(-3.4028234663852886e+38f);
    ClipV4 corner2[8];
    corner2[0].x = it->mn.x;
    corner2[0].y = it->mn.y;
    corner2[0].z = it->mn.z;
    corner2[0].w = 1.0f;
    corner2[1].x = it->mn.x;
    corner2[1].y = it->mx.y;
    corner2[1].z = it->mn.z;
    corner2[1].w = 1.0f;
    corner2[2].x = it->mx.x;
    corner2[2].y = it->mx.y;
    corner2[2].z = it->mn.z;
    corner2[2].w = 1.0f;
    corner2[3].x = it->mx.x;
    corner2[3].y = it->mn.y;
    corner2[3].z = it->mn.z;
    corner2[3].w = 1.0f;
    corner2[4].x = it->mn.x;
    corner2[4].y = it->mn.y;
    corner2[4].z = it->mx.z;
    corner2[4].w = 1.0f;
    corner2[5].x = it->mn.x;
    corner2[5].y = it->mx.y;
    corner2[5].z = it->mx.z;
    corner2[5].w = 1.0f;
    corner2[6].x = it->mx.x;
    corner2[6].y = it->mx.y;
    corner2[6].z = it->mx.z;
    corner2[6].w = 1.0f;
    corner2[7].x = it->mx.x;
    corner2[7].y = it->mn.y;
    corner2[7].z = it->mx.z;
    corner2[7].w = 1.0f;
    for (i32 k = 0; k != 8; k++) {
      ClipV4 p;
      NuVec4MtxTransformH((nuvec4_s *)&p, (const nuvec4_s *)&corner2[k],
                          &viewproj);
      if (p.w < 0.0f) {
        mn2.w = -1.0f;
        break;
      }
      p.x /= p.w;
      p.y /= p.w;
      p.z /= p.w;
      ClipV4 lo;
      mn2 = *ClipVec4Min(&lo, &mn2, &p);
      ClipV4 hi;
      mx2 = *ClipVec4Max(&hi, &mx2, &p);
    }
    if (mn2.w <= 0.0f) {
      continue;
    }
    if (mx2.x > 1.0f || mx2.y > 1.0f || mn2.x < -1.0f || mn2.y < -1.0f) {
      continue;
    }
    f32 mw = MAX(MAX(mx2.x, mx.x), MAX(ClipFabs(mn2.x), ClipFabs(mn.x)));
    f32 mh = MAX(MAX(mx2.y, mx.y), MAX(ClipFabs(mn2.y), ClipFabs(mn.y)));
    f32 w = mw * tangent;
    f32 h = mh * tangent;
    f32 zn = MAX(0.05f, MIN(mn2.w, mn.w));
    w *= zn;
    h *= zn;
    f32 zf = MAX(mx2.w, mx.w);
    FUN_00688a70(&proj, w * 2.0, h * 2.0, zn, zf);
    if (best >= 0) {
      f32 size = 1.0f / MIN(proj.m00, proj.m11);
      f32 best_size = 1.0f / MIN(best_proj.m00, best_proj.m11);
      if (!(size < best_size)) {
        continue;
      }
    }
    best = i;
    best_view = view;
    best_proj = proj;
    NuMtxMulH(&best_viewproj, &best_view, &best_proj);
  }

  if (best == -1) {
    best = light->count++;
    if (light->count >= 6) {
      light->count--;
      return 0;
    }
    {
      ClipV4 sum;
      sum.x = a->x + b->x;
      sum.y = a->y + b->y;
      sum.z = a->z + b->z;
      ClipV4 at;
      at.x = sum.x * 0.5;
      at.y = sum.y * 0.5;
      at.z = sum.z * 0.5;
      NUVEC up;
      up.x = 0.0f;
      up.y = 1.0f;
      up.z = 0.0f;
      NuMtxLookAtD3D((numtx_s *)&light->items[best].view,
                     (nuvec_s *)&light->pos, (nuvec_s *)&at, (nuvec_s *)&up);
    }
    ClipV4 mn;
    ClipV4 mx;
    mn.Set(3.4028234663852886e+38f);
    mx.Set(-3.4028234663852886e+38f);
    for (i32 k = 0; k != 8; k++) {
      ClipV4 p;
      NuVec4MtxTransform((nuvec4_s *)&p, (NUVEC *)&corner[k],
                         &light->items[best].view);
      ClipV4 lo;
      mn = *ClipVec4Min(&lo, &mn, &p);
      ClipV4 hi;
      mx = *ClipVec4Max(&hi, &mx, &p);
    }
    f32 zn = MAX(0.05f, mn.z);
    f32 w = mx.x - mn.x;
    f32 h = mx.y - mn.y;
    f32 ratio = MAX(w, h) * 0.5 / zn;
    if (ratio > tangent) {
      light->count--;
      return 0;
    }
    FUN_00688a70(&light->items[best].proj, w, h, zn, light->range);
    NuMtxMulH(&light->items[best].viewproj, &light->items[best].view,
              &light->items[best].proj);
    *(u32 **)NuDisplayListStreamCursor =
        (u32 *)(((u32) * (u32 **)NuDisplayListStreamCursor + 15) & ~15);
    VARIPTR end = *(VARIPTR *)&g_unk029ee87c;
    ((Unk72b080 *)&light->items[best])
        ->Init((u32 *)NuDisplayListStreamCursor, end.addr);
    light->items[best].fc0 = g_unk009a2338;
    light->items[best].fc4 = g_unk009a233c;
  } else {
    ClipShadowItem *it = &light->items[best];
    it->view = best_view;
    it->proj = best_proj;
    it->viewproj = best_viewproj;
  }
  ClipShadowItem *it = &light->items[best];
  {
    ClipV4 lo;
    it->mn = *ClipVec4Min(&lo, &it->mn, a);
  }
  {
    ClipV4 hi;
    it->mx = *ClipVec4Max(&hi, &it->mx, b);
  }
  return 1 << best;
}

extern "C" void NuMtxSetOrthoD3D(void *m, f32 a, f32 b, f32 c, f32 d, f32 e,
                                 f32 f);

extern i32 NuQFntCSModeStack[16];
// GLOBAL: LEGOBATMAN 0x029f3f3c
i32 NuQFntCSModeStackIndex = 0;

typedef struct QFntFile_s {
  u8 pad0[6];
  u16 flags; // 0x06
  i32 size;  // 0x08
  u8 padc[0x34 - 0xc];
  u32 glyphs;      // 0x34
  u32 unicode_map; // 0x38
  u8 pad3c[0x40 - 0x3c];
  NUMTL *mtl; // 0x40
} QFNTFILE;

void NuQFntMove2d(QFNTFILE *font, f32 x, f32 y, f32 z);

void NuQFntPrint2dU(VUFNT *font, char *text);
void NuQFntPushPrintMode(u32 mode);
void NuQFntSetColour2d(VUFNT *font, u32 colour);
i32 NuQFntSetCoordinateSystem(i32 mode);
void NuQFntSetPointSize(VUFNT *fontp, f32 width, f32 height);
void NuQFntSetScale(VUFNT *font, f32 x_scale, f32 y_scale);

struct VuFntHead00738b90 {
  u8 pad[0x1c];
  f32 space_width; // 0x1c
  i32 mode;        // 0x20
};
// GLOBAL: LEGOBATMAN 0x029f3f34
i32 nuqfnt_cs_mode = 0;
// GLOBAL: LEGOBATMAN 0x029f3f2c
extern f32 nuqfnt_space_width;
// GLOBAL: LEGOBATMAN 0x009a6dcc
f32 qfnt_height_scale = 1.0f;
// GLOBAL: LEGOBATMAN 0x009a6dc8
f32 qfnt_len_scale = 1.0f;
// GLOBAL: LEGOBATMAN 0x029f3f24
f32 qfnt_offscale_x = 0.0f;
// GLOBAL: LEGOBATMAN 0x029f3f28
f32 qfnt_offscale_y = 0.0f;
// GLOBAL: LEGOBATMAN 0x009a6dc4
f32 qfnt_rezscale_h = 1.0f;
// GLOBAL: LEGOBATMAN 0x009a6dc0
f32 qfnt_rezscale_w = 1.0f;

// FUNCTION: LEGOBATMAN 0x00738b90
void OcclusionManager::RenderStats() const {
  if (!initialized || !enabled || NuRndrDoingScreenGrab != 0) {
    return;
  }
  NuQFntPushPrintMode(2);
  // NuQFntPushCoordinateSystem (lives in nuspecial_unk.cpp) with the
  // NuQFNT_CS_SIXTEENTHS case of NuQFntSetCoordinateSystem folded in.
  if (NuQFntCSModeStackIndex < 16) {
    NuQFntCSModeStack[NuQFntCSModeStackIndex++] = nuqfnt_cs_mode;
  }
  nuqfnt_cs_mode = 1;
  qfnt_rezscale_h = qfnt_rezscale_w = 0.0625f;
  qfnt_offscale_y = qfnt_offscale_x = 0.0f;
  qfnt_height_scale = qfnt_len_scale = 16.0f;
  {
    VUFNT *font = system_qfont;
    if (font == NULL) {
      font = system_qfont;
    }
    if (font != NULL) {
      ((VuFntHead00738b90 *)font)->mode = 1;
      nuqfnt_space_width = ((VuFntHead00738b90 *)font)->space_width;
    }
  }
  NuQFntSetScale(system_qfont, 0.7f, 0.7f);
  NuQFntSetPointSize(system_qfont, 0.7f, 0.7f);
  NuQFntMove2d((QFNTFILE *)system_qfont, 112.0f, 112.0f, 0.0f);
  NuQFntSetColour2d(system_qfont, 0x80000000);
  char text[256];
  sprintf(text, "Occluders : %2d, Queries : %2d, Occluded : %2d, Visible : %2d",
          current_set->count, query_count, occluded_count,
          query_count - occluded_count);
  NuQFntPrint2dU(system_qfont, text);
  NuQFntMove2d((QFNTFILE *)system_qfont, 112.0 - qfnt_len_scale,
               112.0 - qfnt_height_scale, 0.0f);
  NuQFntSetColour2d(system_qfont, 0xff00ffff);
  NuQFntPrint2dU(system_qfont, text);
  if (NuQFntCSModeStackIndex > 0) {
    NuQFntSetCoordinateSystem(NuQFntCSModeStack[--NuQFntCSModeStackIndex]);
  }
  if (g_unk029f3f40 > 0) {
    NuQFntMode = g_unk029edb20[--g_unk029f3f40];
  }
  if (g_unk009a2334 != 0) {
    current_set->RenderOccluders(false);
  }
}

// FUNCTION: LEGOBATMAN 0x00738dc0
void FUN_00738dc0() { g_OcclusionManager.RenderStats(); }

// Same object as Frustum00736e20, seen as saga PC_SPECIAL_SHADOW_LIGHT.
struct Unk736ba0 {
  u32 pad0[8];
  NUVEC4 direction; // 0x020
  u32 pad30[12];
  NUMTX inverse_view; // 0x060
  NUMTX perspective;  // 0x0a0
  NUMTX view;         // 0x0e0
  NUMTX projection;   // 0x120
  u32 pad160[8];
  Unk72b080 sets[6];      // 0x180
  i32 set_count;          // 0x1260
  f32 distances[7];       // 0x1264
  NUVEC4 split_planes[6]; // 0x1280
  void FUN_00736ba0(void *camera, f32 *splits, i32 count);
};

// FUNCTION: LEGOBATMAN 0x00738dd0
void FUN_00738dd0(Unk736ba0 *self, void *camera_ptr, f32 *splits, i32 count) {
  self->FUN_00736ba0(camera_ptr, splits, count);
}

struct FrustumSub00736e20 {
  u32 pad[0x2d0 / 4];
};
// Light-like object: mode 0/1 use the sub-object array at +0x180, mode 2 the
// matrices and planes that overlap it.
struct Frustum00736e20 {
  i32 mode;
  u16 pad04;
  u8 on;
  u8 pad07;
  u32 pad08[2];
  f32 pos[4];
  f32 dir[4];
  u32 pad30;
  f32 f34;
  f32 f38;
  f32 f3c;
  f32 f40;
  u32 pad44[7];
  NUMTX m060;
  NUMTX m0a0;
  NUMTX m0e0;
  NUMTX m120;
  u32 pad160[8];
  union {
    FrustumSub00736e20 subs[6];
    struct {
      NUMTX m180;
      NUMTX m1c0;
      NUMTX m200;
      u32 pad240[(0x300 - 0x240) / 4];
      f32 planes[6][4];
      u32 pad360[24];
      i32 count;
    };
  };
  i32 i1260;
  f32 f1264;
  f32 f1268;
  void FUN_00736e20();
  void FUN_00737020();
};

// FUNCTION: LEGOBATMAN 0x00738df0
void FUN_00738df0() {
  for (int i = 0; i != 20; i++) {
    DynLight738df0 *l = &((DynLight738df0 *)g_dynamicLights)[i];
    if (g_dynamicLightUsed[i] && l->f4 && l->f12e4 == 0) {
      if (l->f0 == 0) {
        nuspecial_shadow_manager.first = l;
      } else {
        nuspecial_shadow_manager.items[nuspecial_shadow_manager.count] = l;
        nuspecial_shadow_manager.count++;
      }
      l->f12e4 = 1;
      ((Frustum00736e20 *)l)->FUN_00737020();
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00738e60
int ClipLight738e60::FUN_00738e60(ClipV4 *a, ClipV4 *b) {
  i32 i = 0;
  if (g_PCSettings.shadows_enabled == 0 || g_PCSettings.f45c != 2) {
    return 0;
  }
  ClipV4 mn;
  i = 0;

  ClipV4 mx;
  ClipVec4Min(&mn, a, b);
  ClipVec4Max(&mx, a, b);
  if (type == 1) {
    return FUN_00735180(&mn, &mx);
  }
  if (type == 0 && nuapi.unkd0 != 0 && nuapi.unkd4 != 0) {
    return FUN_00736250(&mn, &mx);
  }
  i32 mask = 0;
  if (count != 0) {
    char *box = (char *)this + 0x2e8;
    do {
      if (((PCFrustumClipSet *)this)->TestBox((NUVEC *)&mn, (NUVEC *)&mx, i)) {
        ClipV4 t0;
        ClipV4 t1;
        ClipBox00738e60 *bx = (ClipBox00738e60 *)(box - 8);
        mask |= 1 << i;
        ClipV4 *r0 = ClipVec4Min(&t0, &bx->mn, &mn);
        bx->mn.x = r0->x;
        bx->mn.y = r0->y;
        bx->mn.z = r0->z;
        bx->mn.w = r0->w;
        ClipV4 *r1 = ClipVec4Max(&t1, &bx->mx, &mx);
        bx->mx.x = r1->x;
        bx->mx.y = r1->y;
        bx->mx.z = r1->z;
        bx->mx.w = r1->w;
      }
      i++;
      box += 0x2d0;
    } while (i != count);
  }
  return mask;
}

// FUNCTION: LEGOBATMAN 0x00736250
int ClipLight738e60::FUN_00736250(ClipV4 *a, ClipV4 *b) {
  ClipV4 corner[8];
  NUMTX view;
  NUMTX proj;
  i32 best = -1;
  bool refit = false;

  corner[0].x = a->x;
  corner[0].y = a->y;
  corner[0].z = a->z;
  corner[0].w = 1.0f;
  corner[1].x = a->x;
  corner[1].y = b->y;
  corner[1].z = a->z;
  corner[1].w = 1.0f;
  corner[2].x = b->x;
  corner[2].y = b->y;
  corner[2].z = a->z;
  corner[2].w = 1.0f;
  corner[3].x = b->x;
  corner[3].y = a->y;
  corner[3].z = a->z;
  corner[3].w = 1.0f;
  corner[4].x = a->x;
  corner[4].y = a->y;
  corner[4].z = b->z;
  corner[4].w = 1.0f;
  corner[5].x = a->x;
  corner[5].y = b->y;
  corner[5].z = b->z;
  corner[5].w = 1.0f;
  corner[6].x = b->x;
  corner[6].y = b->y;
  corner[6].z = b->z;
  corner[6].w = 1.0f;
  corner[7].x = b->x;
  corner[7].y = a->y;
  corner[7].z = b->z;
  corner[7].w = 1.0f;

  for (i32 i = 0; i != count; i++) {
    char *it = (char *)this + 0x180 + i * 0x2d0;
    ClipV4 mn;
    ClipV4 mx;
    mn.Set(3.4028234663852886e+38f);
    mx.Set(-3.4028234663852886e+38f);
    for (i32 k = 0; k < 8; k++) {
      ClipV4 v;
      NuVecMtxTransform((nuvec_s *)&v, (nuvec_s *)&corner[k], (numtx_s *)it);
      ClipV4 lo;
      mn = *ClipVec4Min(&lo, &mn, &v);
      ClipV4 hi;
      mx = *ClipVec4Max(&hi, &mx, &v);
    }
    mx.z += 20.0;
    f32 sx = 1.0f / *(f32 *)(it + 0x40);
    f32 sy = 1.0f / *(f32 *)(it + 0x54);
    if (mn.x >= -sx && mn.y >= -sy && mx.x <= sx && mx.y <= sy) {
      best = i;
      refit = false;
      f32 zn = -*(f32 *)(it + 0x78) / *(f32 *)(it + 0x68);
      f32 zf = zn + 1.0f / *(f32 *)(it + 0x68);
      f32 z0 = MIN(zn, mn.z);
      f32 z1 = MAX(zf, mx.z);
      NuMtxSetOrthoD3D(it + 0x40, -sx, sx, -sy, sy, z0, z1);
      break;
    }
    f32 w = MAX(mx.x, sx) - MIN(mn.x, -sx);
    f32 h = MAX(mx.y, sy) - MIN(mn.y, -sy);
    if (MAX(w, h) < 10.0f) {
      if (best >= 0) {
        f32 current = 2.0 / MIN(proj.m00, proj.m11);
        if (!(MAX(w, h) < current)) {
          continue;
        }
      }
      best = i;
      refit = true;
      f32 zn = -*(f32 *)(it + 0x78) / *(f32 *)(it + 0x68);
      f32 zf = zn + 1.0f / *(f32 *)(it + 0x68);
      f32 z0 = MIN(zn, mn.z);
      f32 z1 = MAX(zf, mx.z);
      view = *(NUMTX *)it;
      view.m30 -=
          (MAX(mx.x - sx, 0.0f) + (mn.x + sx < 0.0f ? sx + mn.x : 0.0f)) * 0.5;
      view.m31 -= (MAX(mx.y - sy, 0.0f) + MIN(mn.y + sy, 0.0f)) * 0.5;
      NuMtxSetOrthoD3D(&proj, -w * 0.5, w * 0.5, -h * 0.5, h * 0.5, z0, z1);
    }
  }

  if (best == -1) {
    best = count;
    count = best + 1;
    if (count >= 6) {
      count--;
      return 0;
    }
    char *it = (char *)this + 0x180 + best * 0x2d0;
    {
      ClipV4 sum;
      sum.x = a->x + b->x;
      sum.y = a->y + b->y;
      sum.z = a->z + b->z;
      ClipV4 c;
      c.x = sum.x * 0.5;
      c.y = sum.y * 0.5;
      c.z = sum.z * 0.5;
      f32 *dir = (f32 *)((char *)this + 0x20);
      ClipV4 back;
      back.x = dir[0] * 100.0;
      back.y = dir[1] * 100.0;
      back.z = dir[2] * 100.0;
      ClipV4 eye;
      eye.x = c.x - back.x;
      eye.y = c.y - back.y;
      eye.z = c.z - back.z;
      ClipV4 up;
      up.x = 0.0f;
      up.y = 1.0f;
      up.z = 0.0f;
      NuMtxLookAtD3D((numtx_s *)it, (nuvec_s *)&eye, (nuvec_s *)&c,
                     (nuvec_s *)&up);
    }
    ClipV4 mn;
    ClipV4 mx;
    mn.Set(3.4028234663852886e+38f);
    mx.Set(-3.4028234663852886e+38f);
    for (i32 k = 0; k < 8; k++) {
      ClipV4 v;
      NuVecMtxTransform((nuvec_s *)&v, (nuvec_s *)&corner[k], (numtx_s *)it);
      ClipV4 lo;
      mn = *ClipVec4Min(&lo, &mn, &v);
      ClipV4 hi;
      mx = *ClipVec4Max(&hi, &mx, &v);
    }
    mx.z += 20.0;
    NuMtxSetOrthoD3D(it + 0x40, mn.x, mx.x, mn.y, mx.y, mn.z, mx.z);
    NuMtxMulH((numtx_s *)(it + 0x80), (numtx_s *)it, (numtx_s *)(it + 0x40));
    *(u32 **)NuDisplayListStreamCursor =
        (u32 *)(((u32) * (u32 **)NuDisplayListStreamCursor + 15) & ~15);
    VARIPTR end = *(VARIPTR *)&g_unk029ee87c;
    ((Unk72b080 *)it)->Init((u32 *)NuDisplayListStreamCursor, end.addr);
    *(f32 *)(it + 0xc0) = g_unk009a2338;
    *(f32 *)(it + 0xc4) = g_unk009a233c;
  } else if (refit) {
    char *it = (char *)this + 0x180 + best * 0x2d0;
    *(NUMTX *)it = view;
    *(NUMTX *)(it + 0x40) = proj;
    NuMtxMulH((numtx_s *)(it + 0x80), (numtx_s *)&view, (numtx_s *)&proj);
  }
  char *it = (char *)this + 0x180 + best * 0x2d0;
  {
    ClipV4 lo;
    *(ClipV4 *)(it + 0x160) = *ClipVec4Min(&lo, (ClipV4 *)(it + 0x160), a);
  }
  {
    ClipV4 hi;
    *(ClipV4 *)(it + 0x170) = *ClipVec4Max(&hi, (ClipV4 *)(it + 0x170), b);
  }
  return 1 << best;
}

// from saga-pc nu2api/nu3d_includes.cpp (SetupCustomCameraFrustum)
// FUNCTION: LEGOBATMAN 0x00736ba0
void Unk736ba0::FUN_00736ba0(void *camera_ptr, f32 *splits, i32 count) {
  if (nuapi.unkd0 != 0 && nuapi.unkd4 != 0) {
    return;
  }
  NUCAMERA *camera = (NUCAMERA *)camera_ptr;
  f32 aspect = 1.0f / camera->aspect;
  f32 fov = (f32)(((f64)camera->fov * 180.0) / 3.1415927410125732);
  FUN_006889b0(&perspective, fov, aspect, camera->near_clip, camera->far_clip);
  NuMtxInv(&inverse_view, &camera->mtx);
  i32 cascades = count - 1;
  set_count = cascades;
  for (i32 i = 0; i < count; ++i) {
    distances[i] = splits[i];
  }
  *(u32 *)(u32 **)NuDisplayListStreamCursor =
      (*(u32 *)(u32 **)NuDisplayListStreamCursor + 15) & ~15u;
  f32 near_clip = camera->near_clip;
  u32 *mem = (u32 *)(u32 **)NuDisplayListStreamCursor;
  u32 end = g_unk029ee87c;
  f32 far_clip = camera->far_clip;
  for (i32 j = 0; j < cascades; ++j) {
    Unk72b080 &set = sets[j];
    set.Init(mem, end);
    camera->near_clip = splits[j];
    camera->far_clip = splits[j + 1];
    PostShadowComputeFrustumCube(camera, set.corners, &set.far_plane);
    set.plane_count =
        PostShadowComputePlanes(&direction, set.corners, set.planes);
    set.view = view;
    set.projection = projection;
    NuMtxMulH(&set.viewproj, &set.view, &set.projection);
    PostShadowComputeCapsule(&direction, set.corners, &set.center,
                             &set.endpoint, &set.radius);
  }
  for (i32 k = 0; k < cascades; ++k) {
    split_planes[k].x = 0.0f;
    split_planes[k].y = 0.0f;
    split_planes[k].z = 1.0f / splits[k + 1];
    split_planes[k].w = -1.0f;
  }
  camera->near_clip = near_clip;
  camera->far_clip = far_clip;
}

// FUNCTION: LEGOBATMAN 0x00736e20
void Frustum00736e20::FUN_00736e20() {
  NUMTX t;
  i1260 = 1;
  f1264 = f3c;
  f1268 = f34;
  ((VARIPTR *)(u32 **)NuDisplayListStreamCursor)->addr =
      (((VARIPTR *)(u32 **)NuDisplayListStreamCursor)->addr + 15) & ~15;
  VARIPTR end = *(VARIPTR *)&g_unk029ee87c;
  ((Unk72b080 *)&subs[0])->Init((u32 *)NuDisplayListStreamCursor, end.addr);
  NuMtxMulH(&t, &m0e0, &m120);
  NuMtxTranspose(&t, &t);
  count = 6;
  f32 *p0 = planes[0];
  f32 *p1 = planes[1];
  f32 *p2 = planes[2];
  f32 *p3 = planes[3];
  f32 *p4 = planes[4];
  f32 *p5 = planes[5];
  p0[0] = t.m30 - t.m20;
  p0[1] = t.m31 - t.m21;
  p0[2] = t.m32 - t.m22;
  p0[3] = t.m33 - t.m23;
  p1[0] = t.m00 + t.m30;
  p1[1] = t.m01 + t.m31;
  p1[2] = t.m02 + t.m32;
  p1[3] = t.m03 + t.m33;
  p2[0] = t.m30 - t.m00;
  p2[1] = t.m31 - t.m01;
  p2[2] = t.m32 - t.m02;
  p2[3] = t.m33 - t.m03;
  p3[0] = t.m30 - t.m10;
  p3[1] = t.m31 - t.m11;
  p3[2] = t.m32 - t.m12;
  p3[3] = t.m33 - t.m13;
  p4[0] = t.m10 + t.m30;
  p4[1] = t.m11 + t.m31;
  p4[2] = t.m12 + t.m32;
  p4[3] = t.m13 + t.m33;
  p5[0] = t.m20;
  p5[1] = t.m21;
  p5[2] = t.m22;
  p5[3] = t.m23;
  f32 *q = planes[0];
  for (i32 i = 0; i != count; i++, q += 4) {
    f32 inv = 1.0f / NuVecMag((nuvec_s *)q);
    q[0] *= inv;
    q[1] *= inv;
    q[2] *= inv;
    q[3] *= inv;
  }
}
extern f32 g_unk009a7878[3];

// FUNCTION: LEGOBATMAN 0x00737020
void Frustum00736e20::FUN_00737020() {
  if (mode == 2) {
    __declspec(align(16)) nuvec_s t;
    f32 *pp = pos;
    t.x = dir[0] + pp[0];
    t.y = dir[1] + pp[1];
    t.z = dir[2] + pp[2];
    NuMtxLookAtD3D((numtx_s *)&m0e0, (nuvec_s *)pp, (nuvec_s *)&t.x,
                   (nuvec_s *)g_unk009a7878);
    m180 = m0e0;
    FUN_006889b0(&m120, f38, f40, f3c, f34);
    m1c0 = m120;
    NuMtxMulH(&m200, &m180, &m1c0);
    FUN_006889b0(&m0a0, global_camera.fov * 180.0 / 3.1415927410125732,
                 1.0f / global_camera.aspect, global_camera.near_clip,
                 global_camera.far_clip);
    NuMtxInv(&m060, &global_camera.mtx);
    if (on != 0) {
      FUN_00736e20();
    }
    return;
  }
  if (mode == 1) {
    FUN_006889b0(&m0a0, global_camera.fov * 180.0 / 3.1415927410125732,
                 1.0f / global_camera.aspect, global_camera.near_clip,
                 global_camera.far_clip);
    NuMtxInv(&m060, &global_camera.mtx);
    if (on != 0) {
      *(u32 **)NuDisplayListStreamCursor =
          (u32 *)(((u32) * (u32 **)NuDisplayListStreamCursor + 15) & ~15);
      u32 **g = (u32 **)NuDisplayListStreamCursor;
      VARIPTR g2 = *(VARIPTR *)&g_unk029ee87c;
      i32 i = 0;
      if (i1260 != 0) {
        FrustumSub00736e20 *s = &subs[0];
        do {
          ((Unk72b080 *)s)->Init((u32 *)g, g2.addr);
          i++;
          s++;
        } while (i != i1260);
      }
    }
    i1260 = 0;
    return;
  }
  if (mode != 0) {
    return;
  }
  if (nuapi.unkd0 == 0) {
    return;
  }
  if (nuapi.unkd4 == 0) {
    return;
  }
  FUN_006889b0(&m0a0, global_camera.fov * 180.0 / 3.1415927410125732,
               1.0f / global_camera.aspect, global_camera.near_clip,
               global_camera.far_clip);
  NuMtxInv(&m060, &global_camera.mtx);
  if (on != 0) {
    *(u32 **)NuDisplayListStreamCursor =
        (u32 *)(((u32) * (u32 **)NuDisplayListStreamCursor + 15) & ~15);
    u32 **g = (u32 **)NuDisplayListStreamCursor;
    VARIPTR g2 = *(VARIPTR *)&g_unk029ee87c;
    i32 i = 0;
    if (i1260 != 0) {
      FrustumSub00736e20 *s = &subs[0];
      do {
        ((Unk72b080 *)s)->Init((u32 *)g, g2.addr);
        i++;
        s++;
      } while (i != i1260);
    }
  }
  i1260 = 0;
}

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
    NuDisplayListResetMaterialCursor((NUDISPLAYLIST *)bufs[i]);
  }
  corners[8].x = 3.402823466e+38f;
  corners[8].y = 3.402823466e+38f;
  corners[8].z = 3.402823466e+38f;
  corners[8].w = 3.402823466e+38f;
  corners[9].x = -3.402823466e+38f;
  corners[9].y = -3.402823466e+38f;
  corners[9].z = -3.402823466e+38f;
  corners[9].w = -3.402823466e+38f;
}
void FUN_0072b170(Out00737320 *out, Src00737320 *src, Item00737320 *in);

// Cursor-bump placement allocators (16-byte aligned), as in the callers.
inline void *operator new(size_t sz, char **cur) {
  u32 p = ((u32)*cur + 15) & ~15;
  *cur = (char *)(p + sz);
  return (void *)p;
}
inline void *operator new[](size_t sz, char **cur) {
  *cur = (char *)(((u32)*cur + 15) & ~15);
  void *p = *cur;
  *cur += sz;
  return p;
}

#include "nustaticpool_unk.h"

struct nurndrstate_s {
  u8 pad00[0x30];
};

struct Unk00728790Item {
  u8 pad00[0x10];
};

struct Unk738fb0 {
  char pad0[0xc0];
  f32 f0c0;
  f32 f0c4;
  char pad1[8];
  f32 f0d0;
  char pad2[0x240 - 0xd4];
  i32 f240;
  char pad3[0x284 - 0x244];
  i32 e[2];
  char padx[4];
  char pad4[0x2cc - 0x290];
  i32 f2cc;
  Unk738fb0 *FUN_00738fb0();
};

NuStaticPool<nurndrstate_s, 240> g_pool029f5580;
// Nothing reads it; its constructor's copy is all the exe has of it.
static NuStaticPool<Unk00728790Item, 240> Unk00728790Pool;

// FUNCTION: LEGOBATMAN 0x00738fb0
Unk738fb0 *Unk738fb0::FUN_00738fb0() {
  f0c0 = 0.01f;
  f2cc = 0;
  f240 = 0;
  f0c4 = 0.0f;
  f0d0 = 1.0f;
  i32 *p = e;
  for (int i = 2; i != 0; i--) {
    *(void **)(p + 2) = new (g_pool029f5580) nurndrstate_s;
    *p = 0;
    p++;
  }
  return this;
}

Out00737320 *FUN_00737320(Src00737320 *src, Item00737320 *item, char **cursor,
                          i32 arg);

struct Item739020 {
  numtx_s m0;
  numtx_s proj;
  char pad80[0x2d0 - 0x80];
};
extern "C++" int NuCameraClipTestSphere(nuvec_s *v, f32 r, numtx_s *m);

#define SetCorner739020(v, x_, y_, z_)                                         \
  do {                                                                         \
    (v)->x = (x_);                                                             \
    (v)->y = (y_);                                                             \
    (v)->z = (z_);                                                             \
  } while (0)

struct Unk739020Light {
  i32 type;
  u8 b4;
  u8 b5;
  u8 b6;
  u8 pad7[9];
  nuvec_s pos;
  u32 pad1c;
  nuvec_s dir;
  u32 pad2c;
  f32 f30, f34, f38, f3c, f40;
  i32 i44;
  nuvec_s colour;
  f32 f54, f58, f5c;
  numtx_s m60;
  char pad_a0[0x180 - 0xa0];
  Item739020 items[6];
  i32 count;
};

struct Vec4_739020 {
  f32 x, y, z, w;
};

#ifdef LB1_GOG
// Only the GOG build compiles this block: prototype changes must reach it too.
// 1 when no corner is inside the view on any axis.
static __forceinline i32 ClipCorners739020(nuvec_s *pts, i32 count,
                                           numtx_s *m) {
  for (i32 i = 0; i != count; i++) {
    Vec4_739020 p;
    NuVec4MtxTransform((nuvec4_s *)&p, (NUVEC *)&pts[i], (NUMTX *)m);
    if (ClipFabs(p.x / p.w) <= 1.0f || ClipFabs(p.y / p.w) <= 1.0f ||
        p.z >= 0.0f || p.z / p.w <= 1.0) {
      return 0;
    }
  }
  return 1;
}
#endif

struct Unk739020Out {
  i32 type;
  u8 b4, b5, pad6[2];
  nuvec_s pos;
  nuvec_s dir;
  Vec4_739020 tpos;
  nuvec_s tdir;
  u32 pad3c;
  f32 f40, f44, f48, f4c, f50;
  i32 i54;
  numtx_s inv;
  u8 b98;
  u8 pad99[3];
  nuvec_s colour;
  f32 fa8, fac, fb0;
  Vec4_739020 v_b4;
  f32 fc4, fc8, fcc, fd0, fd4, fd8, fdc, fe0;
  numtx_s sm;
  i32 count;
  i32 *arr;
  char padx[0x23c - 0x12c];
};

// FUNCTION: LEGOBATMAN 0x00739020
void FUN_00739020(Unk739020Light *l, char **cursor, i32 arg, void **arr,
                  i32 *out) {
  *out = 0;
#ifndef LB1_GOG // GOG's does not clip the light's sphere
  f32 radius = l->f34;
  if (NuCameraClipTestSphere(&l->pos, radius, &numtx_identity)) {
    return;
  }
#endif
  if (l->b5 != 0) {
    Unk739020Out *d = (Unk739020Out *)(((u32)*cursor + 0xf) & ~0xf);
    *cursor = (char *)d + 0x23c;
    arr[*out] = d;
    *out += 1;
    d->type = 1;
    d->b4 = 1;
    d->b5 = 0;
    d->pos = l->pos;
    NuVecMtxTransform((nuvec_s *)&d->tpos, &l->pos, &l->m60);
    d->f40 = l->f30;
    d->f44 = l->f34;
    d->colour = l->colour;
    d->fa8 = l->f54;
    d->fac = l->f58;
    d->fb0 = l->f5c;
    d->v_b4 = d->tpos;
    d->v_b4.w = 1.0f / (d->f44 - d->f40);
    d->fc4 = d->colour.x;
    d->fc8 = d->colour.y;
    d->fcc = d->colour.z;
    d->fd0 = d->f40;
    d->fd4 = d->fb0;
    d->fd8 = d->fa8;
    d->fdc = d->fac;
    d->fe0 = 0.0f;
  }
  u8 shadow = l->b6;
  if (g_PCSettings.shadows_enabled == 0 || g_PCSettings.f45c != 2) {
    shadow = 0;
  }
  if (shadow != 0) {
#ifdef LB1_GOG
    numtx_s viewproj;
    NuMtxMulH(&viewproj, &l->m60, (numtx_s *)l->pad_a0);
#endif
    for (i32 i = 0; i != l->count; i++) {
      Item739020 *item = &l->items[i];
      numtx_s invm;
      f32 fovy, aspect, zn, zf;
      NuMtxInv(&invm, &item->m0);
      NuMtxGetPerspectiveD3D(&item->proj, &fovy, &aspect, &zn, &zf);
      i32 ang = (i32)((f32)(fovy * 0.5) * (f64)182.04445f);
      f32 h = (f32)((NuSinApprox(ang) * zn) / NuSinApprox(ang + 0x4000));
      f32 w = h * aspect;
      f32 r = zf / zn;
      nuvec_s pts[8];
      SetCorner739020(&pts[0], -w, -h, zn);
      SetCorner739020(&pts[1], -w, h, zn);
      SetCorner739020(&pts[2], w, h, zn);
      SetCorner739020(&pts[3], w, -h, zn);
      SetCorner739020(&pts[4], -w * r, -h * r, zn * r);
      SetCorner739020(&pts[5], -w * r, h * r, zn * r);
      SetCorner739020(&pts[6], w * r, h * r, zn * r);
      SetCorner739020(&pts[7], w * r, -h * r, zn * r);
#ifdef LB1_GOG // GOG's clips the corners here
      numtx_s clip;
      NuMtxMulH(&clip, &invm, &viewproj);
      if (ClipCorners739020(pts, 8, &clip)) {
        continue;
      }
#else
      if (FUN_00716930(pts, 8, &invm)) {
        continue;
      }
#endif
      Unk739020Out *d = (Unk739020Out *)new (cursor) u8[0x23c];
      arr[*out] = d;
      *out += 1;
      d->type = 2;
      d->b4 = 0;
      d->b5 = 1;
      d->pos = l->pos;
      d->dir.x = *(f32 *)((u8 *)item + 0x00);
      d->dir.y = *(f32 *)((u8 *)item + 0x10);
      d->dir.z = *(f32 *)((u8 *)item + 0x20);
      NuVecMtxTransform((nuvec_s *)&d->tpos, &l->pos, &l->m60);
      NuVecMtxRotate(&d->tdir, &d->dir, &l->m60);
      d->f40 = l->f30;
      d->f44 = l->f34;
      d->colour = l->colour;
      d->fa8 = l->f54;
      d->fac = l->f58;
      d->fb0 = l->f5c;
      d->f48 = fovy;
      d->f50 = aspect;
      d->f4c = zn;
      d->i54 = -1;
      d->inv = invm;
      d->v_b4 = d->tpos;
      d->b98 = 1;
      d->v_b4.w = 1.0f / (d->f44 - d->f40);
      d->fc4 = d->colour.x;
      d->fc8 = d->colour.y;
      d->fcc = d->colour.z;
      d->fd0 = d->f40;
      d->fd4 = d->fb0;
      d->fd8 = d->fa8;
      d->fdc = d->fac;
      d->fe0 = 0.0f;
      NuMtxInv(&d->sm, &l->m60);
      NuMtxMulH(&d->sm, &d->sm, &item->m0);
      NuMtxMulH(&d->sm, &d->sm, &item->proj);
      NuMtxTranspose(&d->sm, &d->sm);
      d->count = 1;
      d->arr = (i32 *)new (cursor) u32[d->count];
      *d->arr = (i32)FUN_00737320((Src00737320 *)l, (Item00737320 *)item,
                                  cursor, arg);
      FUN_00707840((Unk707840Dest *)d, (Unk707840Light *)l, i);
    }
  }
}

struct Dst007395c0 {
  int f0;
  char f4;
  char f5;
  char pad6[2];
  int f8, fc, f10, f14, f18, f1c;
  char pad20[0x124 - 0x20];
  int f124;
  int *f128;
  char pad12c[0x23c - 0x12c];
};

struct Src007395c0 {
  char pad0[6];
  char f6;
  char pad7[0x10 - 7];
  int f10, f14, f18;
  char pad1c[4];
  int f20, f24, f28;
  char pad2c[0x180 - 0x2c];
  char items[1];
  char pad181[0x1260 - 0x181];
  int count;
};

// FUNCTION: LEGOBATMAN 0x007395c0
static void FUN_007395c0(Src007395c0 *src, char **cursor, int arg, void **arr,
                         int *out) {
  *out = 0;
  if (src->f6 == 0) {
    return;
  }
  for (int i = 0; i != src->count; i++) {
    char *item = src->items + i * 0x2d0;
    Dst007395c0 *d = (Dst007395c0 *)(((unsigned)*cursor + 0xf) & ~0xf);
    *cursor = (char *)d + 0x23c;
    arr[*out] = d;
    *out += 1;
    d->f5 = 1;
    d->f0 = 0;
    d->f4 = 0;
    d->f8 = src->f10;
    d->fc = src->f14;
    d->f10 = src->f18;
    d->f14 = src->f20;
    d->f18 = src->f24;
    d->f1c = src->f28;
    d->f124 = 1;
    d->f128 = (int *)new (cursor) u32[d->f124];
    *d->f128 = (int)FUN_00737320((Src00737320 *)src, (Item00737320 *)item,
                                 cursor, arg);
    FUN_00707840((Unk707840Dest *)d, (Unk707840Light *)src, i);
  }
}

struct ShadowItem00737410 {
  u8 type;
  u8 id;
  u16 pad2;
  void *next;
};
struct ShadowList00737410 {
  u32 u0;
  u32 u4;
  u32 u8;
  u32 uc;
  ShadowItem00737410 *first;
  ShadowItem00737410 *last;
};
struct ShadowSet00737410 {
  ShadowList00737410 *lists[2];
  i32 count;
  i32 *pending;
  f32 mtx[16];
};

void FUN_00737410(ShadowSet00737410 *set);

struct Obj007396d0 {
  char pad0[0x128];
  ShadowSet00737410 **sets; // 0x128
};

// FUNCTION: LEGOBATMAN 0x007396d0
void FUN_007396d0(Obj007396d0 *obj, i32 index) {
  FUN_00737410(obj->sets[index]);
}

struct Dst007396f0 {
  char pad0[0x124];
  int count;
  void **arr;
};

struct Src007396f0 {
  char pad0[0x180];
  char items[1];
  char pad1[0x1260 - 0x181];
  int count;
};

// FUNCTION: LEGOBATMAN 0x007396f0
static void FUN_007396f0(Dst007396f0 *self, Src007396f0 *src, char **cursor,
                         int arg) {
  self->count = src->count;
  self->arr = new (cursor) void *[self->count];
  for (int i = 0; i < self->count; i++) {
    void *p =
        FUN_00737320((Src00737320 *)src,
                     (Item00737320 *)(src->items + i * 0x2d0), cursor, arg);
    self->arr[i] = p;
  }
}

// FUNCTION: LEGOBATMAN 0x00737320
Out00737320 *FUN_00737320(Src00737320 *src, Item00737320 *item, char **cursor,
                          i32 arg) {
  Out00737320 *out = new (cursor) Out00737320;
  out->f0 = item->f284;
  out->f4 = item->f288;
  out->count = item->count;
  out->list = new (cursor) u32[item->count];
  for (i32 i = 0; i < item->count; i++) {
    out->list[i] = item->list[i];
  }
  if (src->first == 0) {
    if (nuapi.unkd0 != 0 && nuapi.unkd4 != 0) {
      FUN_00707e60((Unk707da0Mtx *)item, (char *)out);
    } else {
      FUN_0072b170(out, src, item);
    }
  } else {
    FUN_00707da0((Unk707da0Mtx *)item, (char *)out);
  }
  FUN_00707f20((char *)src, (char *)out);
  return out;
}

// Fits the shadow projection of one item to the light: a basis along the light
// that faces the camera, the bounds of the item's corners in it, and with
// nuapi.unkd0 set the bounds of the scene box as well.
// FUNCTION: LEGOBATMAN 0x0072b170
void FUN_0072b170(Out00737320 *out_, Src00737320 *light_, Item00737320 *set_) {
  ShadowOutView *out = (ShadowOutView *)out_;
  ShadowLightView *light = (ShadowLightView *)light_;
  ShadowSetView *set = (ShadowSetView *)set_;
  NUMTX *projection = &light->projection;
  NUMTX combined = ShadowMtxMul(set->view, set->projection);
  NUMTX combined_inverse = ShadowMtxInvH(combined);
  NUMTX original_inverse = ShadowMtxInv(set->view);
  NUMTX captured_inverse = ShadowMtxInvH(light->view);
  NUMTX look;
  NUMTX basis;
  BuildLookMtx_00707cb0((Unk707da0Mtx *)&look, (NUVEC *)&original_inverse.m20,
                        (NUVEC *)&captured_inverse.m20, (Unk707da0Mtx *)&basis);
  ShadowVec4 corners[10];
  CopyArray007287d0((Vec4Copy007287d0 *)corners, set->corners, 8);
  corners[8] = corners[0] + ShadowVecScale(light->direction, 200.0);
  corners[9] = corners[0] - ShadowVecScale(light->direction, 200.0);

  NUVEC minimum;
  minimum.x = 3.402823466e38f;
  minimum.y = 3.402823466e38f;
  minimum.z = 3.402823466e38f;
  NUVEC maximum;
  maximum.x = -3.402823466e38f;
  maximum.y = -3.402823466e38f;
  maximum.z = -3.402823466e38f;
  ShadowVec4 projected[10];
  for (i32 i = 0; i < 10; i++) {
    ShadowVec4 point = ShadowVecTransformH(corners[i].xyz, basis);
    projected[i] = point;
    minimum = ShadowVecMin(point, minimum).xyz;
    maximum = ShadowVecMax(point, maximum).xyz;
  }
  if (nuapi.unkd0) {
    NUVEC &lo = set->box_min;
    NUVEC &hi = set->box_max;
    NUVEC box[8];
    box[0] = lo;
    box[1] = hi;
    box[2].x = lo.x;
    box[2].y = hi.y;
    box[2].z = hi.z;
    box[3].x = hi.x;
    box[3].y = lo.y;
    box[3].z = lo.z;
    box[4].x = lo.x;
    box[4].y = hi.y;
    box[4].z = lo.z;
    box[5].x = hi.x;
    box[5].y = lo.y;
    box[5].z = hi.z;
    box[6].x = lo.x;
    box[6].y = lo.y;
    box[6].z = hi.z;
    box[7].x = hi.x;
    box[7].y = hi.y;
    box[7].z = lo.z;
    NUVEC box_minimum;
    box_minimum.x = 3.402823466e38f;
    box_minimum.y = 3.402823466e38f;
    box_minimum.z = 3.402823466e38f;
    NUVEC box_maximum;
    box_maximum.x = -3.402823466e38f;
    box_maximum.y = -3.402823466e38f;
    box_maximum.z = -3.402823466e38f;
    for (i32 k = 0; k < 8; k++) {
      box[k] = ShadowVecTransformH(box[k], basis);
      box_minimum = ShadowVecMin(box_minimum, box[k]).xyz;
      box_maximum = ShadowVecMax(box_maximum, box[k]).xyz;
    }
    minimum = ShadowVecMax(box_minimum, minimum).xyz;
    maximum = ShadowVecMin(box_maximum, maximum).xyz;
    minimum.z = box_minimum.z;
    maximum.z = box_maximum.z;
  }

  f32 fovy;
  f32 aspect;
  f32 near_plane;
  f32 far_plane;
  NuMtxGetPerspectiveD3D(projection, &fovy, &aspect, &near_plane, &far_plane);
  far_plane = maximum.z - minimum.z;
  f32 dot =
      NuVecDot((NUVEC *)&captured_inverse.m20, (NUVEC *)&original_inverse.m20);
  u32 bits = *(u32 *)&dot & 0x7fffffff;
  f32 absolute = *(f32 *)&bits;
  f32 range = NuFsqrt(near_plane * far_plane) + near_plane;
  f32 distance = set->near_scale * range / (f32)(1.0f - absolute);
  NUVEC camera_position;
  camera_position.x = captured_inverse.m30;
  camera_position.y = captured_inverse.m31;
  camera_position.z = captured_inverse.m32;
  NUVEC position = ShadowVecTransformH(camera_position, basis);
  NUVEC shift;
  shift.x = position.x;
  f32 centre_y = (maximum.y + minimum.y) * 0.5;
  shift.y = centre_y;
  f32 centre_z = minimum.z - distance;
  shift.z = centre_z;
  NUVEC offset = ShadowVecNeg(shift);
  f32 xmin;
  f32 xmax;
  f32 ymin;
  f32 ymax;
  PostShadowProjectBounds((PostVuVec *)projected, 10, &offset, distance, &xmin,
                          &xmax, &ymin, &ymax);
  NUMTX translation;
  NuMtxSetTranslation(&translation, &offset);
  f32 far_distance = maximum.z - minimum.z + distance;
  NUMTX frustum;
  NuMtxSetFrustumBlend(&frustum, xmin, xmax, ymin, ymax, distance,
                       far_distance);
  if (nuapi.unkd0) {
    NUVEC centre;
    centre.x = (maximum.x + minimum.x) * 0.5;
    centre.y = centre_y;
    centre.z = centre_z;
    NUVEC centre_offset = ShadowVecNeg(centre);
    NuMtxSetTranslation(&translation, &centre_offset);
    f32 width = maximum.x - minimum.x;
    f32 height = maximum.y - minimum.y;
    NuMtxSetFrustumBlend(&frustum, -width * g_unk009a7828 * 0.5,
                         width * g_unk009a7828 * 0.5,
                         -height * g_unk009a782c * 0.5,
                         height * g_unk009a782c * 0.5, distance, far_distance);
  }
  out->matrix = ShadowMtxMul(
      ShadowMtxMul(ShadowMtxMul(basis, translation), frustum), g_unk00898390);
}
i32 NuInstSurfGeom_Add(IsgKey *format);
struct Unk005909b0Obj {
  void Fn();
};

struct Unk005909e0Obj {
  void Add(i32 a, u32 b, u32 c, void *src, i32 size, u8 f, u8 g);
};

struct Unk0072bd40Src {
  u8 pad0[0x12c];
  void *f12c;
};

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
struct Unk00590650Obj *Unk_00590970(i32 key);

NUMTX *Unk_00716410(void);
// GLOBAL: LEGOBATMAN 0x00897c08
extern const i32 g_unk00897c08 = 1;
// GLOBAL: LEGOBATMAN 0x029f82b0
extern f32 g_unk029f82b0[16];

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
      f32 *s = (f32 *)Unk_00716410();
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
    o->Add((i32)g_unk029f82b0, 0x40, 0, (void *)&g_unk00897c08, 4, 1, 0);
    ((Unk005909b0Obj *)o)->Fn();
  }
}

// FUNCTION: LEGOBATMAN 0x0072bf30
i32 Unk_0072bf30(IsgKey *format) { return NuInstSurfGeom_Add(format); }

// NuInstSurfGeom::Add(NUINSTSURFGEOM_s*)
// FUNCTION: LEGOBATMAN 0x00709e50
i32 NuInstSurfGeom_Add(IsgKey *format) {
  if (!PcGeometryBackendAvailable()) {
    return 0;
  }
  if (format == NULL) {
    return 0;
  }
  if (format->kind != 2) {
    return 0;
  }
  if (format->record_count == 0) {
    return 0;
  }
  g_nuInstSurfGeomUnk029f3ebc = FUN_006f3f00();
  if (g_nuInstSurfGeomUnk029f3ebc == 0) {
    return 0;
  }
  u32 total = 0;
  for (u32 i = 0; i < format->record_count; i++) {
    total += format->records[i].element_count;
  }
  i32 count = total;
  if (count == 0) {
    return 0;
  }

  InstSurfEntry44 *old = g_unk029f3ec4;
  g_unk029f3ec4 = (InstSurfEntry44 *)NuMemAllocFn(
      (g_unk029f3ec0 + 1) * sizeof(InstSurfEntry44),
      SOURCE_DIR "\\nu2api\\nu3d\\nuinstsurfgeom_gen.cpp", 0xbc);
  for (i32 i = 0; i < g_unk029f3ec0; i++) {
    g_unk029f3ec4[i] = old[i];
  }
  if (old != NULL) {
    NuMemFreeFn(old, SOURCE_DIR "\\nu2api\\nu3d\\nuinstsurfgeom_gen.cpp", 0xc1);
  }
  g_unk029f3ec0++;
  InstSurfEntry44 *record = &g_unk029f3ec4[g_unk029f3ec0 - 1];
  record->key = format;
  record->x4 = count;
  record->x24 = 0;
  record->x8 = 0;
  record->x14 = 0;
  record->xc = 0;
  record->x10 = 0;
  if (!FUN_006e90b0((GeomStrip *)record, count)) {
    return 0;
  }
  void *items =
      NuMemAllocFn(count * 12 + 0x10,
                   SOURCE_DIR "\\nu2api\\nu3d\\nuinstsurfgeom_gen.cpp", 0xd3);
  record->x10 = items;
  record->xc = (char *)items - (i32)items % 16 + 16;
  for (i32 i = 0; i < count; i++) {
    *(i32 *)((char *)record->xc + i * 12) = i;
  }

  i32 maximum = 0;
  for (u32 i = 0; i < format->skin_ref_count; i++) {
    if (format->skin_refs[i].record_count > maximum) {
      maximum = format->skin_refs[i].record_count;
    }
  }
  if (g_unk029f3ec8 < maximum || (*(i32 *)&g_nuInstSurfGeomUnk029f3ecc) == 0) {
    g_unk029f3ec8 = maximum;
    g_nuInstSurfGeomUnk029f3ed0 =
        NuMemAllocFn((maximum + 2) * 64,
                     SOURCE_DIR "\\nu2api\\nu3d\\nuinstsurfgeom_gen.cpp", 0xe0);
    (*(i32 *)&g_nuInstSurfGeomUnk029f3ecc) =
        ((i32)g_nuInstSurfGeomUnk029f3ed0 + 0x7f) & 0xffffff00;
    if ((*(i32 *)&g_nuInstSurfGeomUnk029f3ecc) == 0) {
      g_unk029f3ec8 = -1;
    }
  }
  if (g_unk029f3ed4 <= count || (*(i32 *)&g_nuInstSurfGeomUnk029f3ed8) == 0) {
    if (g_nuInstSurfGeomUnk029f3edc != NULL) {
      NuMemFreeFn(g_nuInstSurfGeomUnk029f3edc,
                  SOURCE_DIR "\\nu2api\\nu3d\\nuinstsurfgeom_gen.cpp", 0xed);
    }
    g_unk029f3ed4 = count;
    g_nuInstSurfGeomUnk029f3edc =
        NuMemAllocFn(count * 0x50 + 0x80,
                     SOURCE_DIR "\\nu2api\\nu3d\\nuinstsurfgeom_gen.cpp", 0xf1);
    (*(i32 *)&g_nuInstSurfGeomUnk029f3ed8) =
        ((i32)g_nuInstSurfGeomUnk029f3edc + 0x7f) & 0xffffff00;
    if ((*(i32 *)&g_nuInstSurfGeomUnk029f3ed8) == 0) {
      g_unk029f3ed4 = -1;
    }
  }
  return 1;
}
i32 Unk_0070a0a0(void *key);

// FUNCTION: LEGOBATMAN 0x0072bf40
i32 Unk_0072bf40(void *key) { return Unk_0070a0a0(key); }

// FUNCTION: LEGOBATMAN 0x0070a0a0
i32 Unk_0070a0a0(void *key) {
  for (i32 i = 0; i < g_unk029f3ec0; i++) {
    if (key == g_unk029f3ec4[i].key) {
      FUN_006e92a0((RelHolder *)&g_unk029f3ec4[i]);
      if (g_unk029f3ec0 == 1) {
        NuMemFreeFn(g_unk029f3ec4,
                    SOURCE_DIR "\\nu2api\\nu3d\\nuinstsurfgeom_gen.cpp", 0x10b);
        g_unk029f3ec4 = NULL;
        g_unk029f3ec0 = 0;
      } else {
        InstSurfEntry44 *old = g_unk029f3ec4;
        g_unk029f3ec4 = (InstSurfEntry44 *)NuMemAllocFn(
            (g_unk029f3ec0 - 1) * sizeof(InstSurfEntry44),
            SOURCE_DIR "\\nu2api\\nu3d\\nuinstsurfgeom_gen.cpp", 0x113);
        i32 n = 0;
        for (i32 j = 0; j < g_unk029f3ec0; j++) {
          if (key != old[j].key)
            g_unk029f3ec4[n++] = old[j];
        }
        if (old != NULL) {
          if (old->x10 != NULL)
            NuMemFreeFn(old->x10,
                        SOURCE_DIR "\\nu2api\\nu3d\\nuinstsurfgeom_gen.cpp",
                        0x124);
          if (old->x14 != NULL)
            NuMemFreeFn(old->x14,
                        SOURCE_DIR "\\nu2api\\nu3d\\nuinstsurfgeom_gen.cpp",
                        0x126);
          NuMemFreeFn(old, SOURCE_DIR "\\nu2api\\nu3d\\nuinstsurfgeom_gen.cpp",
                      0x128);
        }
        g_unk029f3ec0--;
        return 1;
      }
    }
  }
  if (g_unk029f3ec0 == 0)
    NuInstSurfGeom::Destroy();
  return 0;
}

// GLOBAL: LEGOBATMAN 0x029f1c00
extern u8 NuAnimDataBitCount[256];

// FUNCTION: LEGOBATMAN 0x0070a1e0
InstSurfEntry44 *FUN_0070a1e0(void *key) {
  for (i32 i = 0; i < g_unk029f3ec0; i++) {
    if (key == g_unk029f3ec4[i].key)
      return &g_unk029f3ec4[i];
  }
  return 0;
}

struct IsgEntry {
  IsgKey *format;
  i32 f4;
  char pad8[4];
  void *fc;
  char pad10[0x14];
  i32 f24;
};
extern i32 g_unk009a246c;
extern i32 g_unk009a2470;
extern i32 g_unk009a2474;
bool FUN_006f4920(struct Unk006f4920Arg *arg, void *b, void *c, bool d);
u8 FUN_006e9c90(i32 a, struct Unk006e9c90Arg *b, i32 *c);
i32 PcUpdateGeometryDistances(PC_GEOMETRY_OUTPUT *output,
                              struct PC_GEOMETRY_SORT_ITEM *items, i32 count);
struct MovieSortElem;
int MovieQuickSort(MovieSortElem *arr, int unused, int lo, int hi);
i32 FUN_006e9250(char *p, i32 arg);
i32 NuMovieGrabCopyEntries(struct MovieGrabSrc *src, PC_GEOMETRY_OUTPUT *dest,
                           i32 count);
i32 FUN_006e9280(char *p);
i32 FUN_0070a220(IsgKey *format, void *palette, void *morph);

// FUNCTION: LEGOBATMAN 0x0072bf50
i32 Unk_0072bf50(IsgKey *format, void *palette, void *morph) {
  return FUN_0070a220(format, palette, morph);
}

// FUNCTION: LEGOBATMAN 0x0070a220
i32 FUN_0070a220(IsgKey *format, void *palette, void *morph) {
  IsgEntry *geometry = (IsgEntry *)FUN_0070a1e0(format);
  if (geometry == NULL) {
    return 0;
  }
  if (geometry->f24 >= nuapi.frame_count) {
    return 1;
  }
  if (g_unk009a2470 == 0) {
    return 1;
  }
  bool flag =
      geometry->format->records[geometry->format->record_count - 1].f14 > 0;
  u32 count = 0;
  u32 last_skin_id = -1;
  for (u32 index = 0; index < format->record_count; ++index) {
    IsgMesh *mesh = &format->records[index];
    IsgSurf *skin = NULL;
    for (u32 skin_index = 0; skin_index < format->skin_ref_count;
         ++skin_index) {
      if (format->skin_refs[skin_index].skin_id == mesh->skin_id) {
        skin = &format->skin_refs[skin_index];
      }
    }
    if (skin != NULL) {
      if (g_unk009a246c == 1 && skin->skin_id != last_skin_id) {
        if (!FUN_006f4920((struct Unk006f4920Arg *)skin, palette, morph,
                          flag)) {
          return 0;
        }
        last_skin_id = skin->skin_id;
      }
      if (g_unk009a2470 == 1) {
        if (!FUN_006e9c90((i32)geometry,
                          (struct Unk006e9c90Arg *)&format->records[index],
                          (i32 *)&count)) {
          return 0;
        }
      }
    }
  }
  count = geometry->f4;
  if (!PcUpdateGeometryDistances(
          (PC_GEOMETRY_OUTPUT *)(*(i32 *)&g_nuInstSurfGeomUnk029f3ed8),
          (struct PC_GEOMETRY_SORT_ITEM *)geometry->fc, count)) {
    return 0;
  }
  if (g_unk009a2474) {
    if (!MovieQuickSort((MovieSortElem *)geometry->fc,
                        (*(i32 *)&g_nuInstSurfGeomUnk029f3ed8), 0, count - 1)) {
      return 0;
    }
  }
  void *data = NULL;
  if (!FUN_006e9250((char *)geometry, (i32)((i32 *)&data))) {
    return 0;
  }
  if (!NuMovieGrabCopyEntries((struct MovieGrabSrc *)geometry,
                              (PC_GEOMETRY_OUTPUT *)data, count)) {
    return 0;
  }
  if (!FUN_006e9280((char *)geometry)) {
    return 0;
  }
  geometry->f24 = nuapi.frame_count;
  return 1;
}
InstSurfEntry44 *FUN_0070a3e0(void *key);

// FUNCTION: LEGOBATMAN 0x0072bf60
InstSurfEntry44 *Unk_0072bf60(void *key) { return FUN_0070a3e0(key); }

// FUNCTION: LEGOBATMAN 0x0070a3e0
InstSurfEntry44 *FUN_0070a3e0(void *key) {
  for (i32 i = 0; i < g_unk029f3ec0; i++) {
    if (key == g_unk029f3ec4[i].key)
      return &g_unk029f3ec4[i];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070a420
bool InstSurfSlots::Add(InstSurfSlot *slot) {
  if (slot != NULL && slot->owner == 0 && slot->b4 != 0) {
    bool ok = true;
    if (slot->x0 == NULL) {
      first = slot;
    } else {
      items[count++] = slot;
    }
    slot->owner = ok;
    return ok;
  }
  return false;
}

// FUNCTION: LEGOBATMAN 0x0070a470
void InstSurfSlots::ReleaseAll() {
  i32 i;
  if (first != NULL) {
    first->owner = NULL;
    first = NULL;
  }
  for (i = 0; i != count; ++i) {
    items[i]->owner = NULL;
    items[i] = NULL;
  }
  count = 0;
}

// FUNCTION: LEGOBATMAN 0x0070a4c0
void NuPause(i32 paused) { nu2api_paused = (f32)paused; }
typedef struct ani3_playheader_s { // size 0x3c
  i32 magic;                       // 0x00
  u16 node_count;                  // 0x04
  u16 key_count;                   // 0x06
  u16 key_stride;                  // 0x08
  u16 frame_count;                 // 0x0a
  u16 curve_count;                 // 0x0c
  u16 first_frame;                 // 0x0e
  u8 end_frame;                    // 0x10
  u8 constant_index;               // 0x11
  u8 fixed_up;                     // 0x12
  u8 format_flags;                 // 0x13
  u16 next_block;                  // 0x14
  u16 declared_end_frame;          // 0x16
  u32 pad18;                       // 0x18
  f32 minimum;                     // 0x1c
  f32 scale;                       // 0x20
  ANI3_SCALEMIN *scale_min;        // 0x24
  i16 *constants;                  // 0x28
  u16 *curve_types;                // 0x2c
  u8 *keys;                        // 0x30
  u8 *node_flags;                  // 0x34
  void *extra_data;                // 0x38
} ANI3_PLAYHEADER;
void ANI_Ani3ExtractAllNodeCurves(ANI3_PLAYHEADER *anim, f32 frame, f32 *values,
                                  i32 node, char *curve_mask);

// from saga-pc nu2api/nu3d_includes.cpp (NuInstSurfGeom::EvalAnim)
// FUNCTION: LEGOBATMAN 0x0072bf70
i32 FUN_0072bf70(void *format, ANI3_PLAYHEADER *animation, f32 frame) {
  if (format == NULL) {
    return 0;
  }
  i32 matrix_count = 1;
  if (animation != NULL) {
    matrix_count = (i16)animation->node_count + 1;
  }
  InstSurfEntry44 *geometry = FUN_0070a1e0(format);
  if (geometry == NULL) {
    return 0;
  }
  if (matrix_count > geometry->x8) {
    if (geometry->x14 != NULL) {
      NuMemFreeFn(geometry->x14,
                  SOURCE_DIR "\\nu2api\\nu3d\\nuinstsurfgeom_gen.cpp", 0x159);
    }
    geometry->x8 = matrix_count;
    geometry->x14 = NuMemAllocFn(
        matrix_count * 3 * sizeof(NUMTX),
        SOURCE_DIR "\\nu2api\\nu3d\\nuinstsurfgeom_gen.cpp", 0x15c);
    if (geometry->x14 == NULL) {
      geometry->x8 = 0;
      return 0;
    }
  }
  NuMtxSetIdentity(&((NUMTX *)geometry->x14)[0]);
  NuMtxSetIdentity(&((NUMTX *)geometry->x14)[1]);
  NuMtxSetIdentity(&((NUMTX *)geometry->x14)[2]);
  if (g_unk009a2478 != 0 && geometry->x24 < (i32)nuapi.frame_count &&
      animation != NULL) {
    for (i32 node = 0; node < (i16)animation->node_count; ++node) {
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
        NuMtxSetIdentity(&((NUMTX *)geometry->x14)[(node + 1) * 3 + axis]);
        ((NUMTX *)geometry->x14)[(node + 1) * 3 + axis].m00 = basis[0].x;
        ((NUMTX *)geometry->x14)[(node + 1) * 3 + axis].m01 = basis[0].y;
        ((NUMTX *)geometry->x14)[(node + 1) * 3 + axis].m02 = basis[0].z;
        ((NUMTX *)geometry->x14)[(node + 1) * 3 + axis].m10 = basis[1].x;
        ((NUMTX *)geometry->x14)[(node + 1) * 3 + axis].m11 = basis[1].y;
        ((NUMTX *)geometry->x14)[(node + 1) * 3 + axis].m12 = basis[1].z;
        ((NUMTX *)geometry->x14)[(node + 1) * 3 + axis].m20 = basis[2].x;
        ((NUMTX *)geometry->x14)[(node + 1) * 3 + axis].m21 = basis[2].y;
        ((NUMTX *)geometry->x14)[(node + 1) * 3 + axis].m22 = basis[2].z;
      }
    }
  }
  return 1;
}

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct ANI3_JOINT { // size 0x30
  NUVEC4 translation;       // 0x00
  NUVEC4 rotation;          // 0x10
  NUVEC4 scale;             // 0x20
} ANI3_JOINT;

// GLOBAL: LEGOBATMAN 0x029f3ee8
extern i32 MaxAnimJoints;

void buildBitCountTable(void);
// GLOBAL: LEGOBATMAN 0x029f3ef8
extern ANI3_BUFFER *globalbuffer;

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
struct Fix0072c220A {
  char pad0[4];
  u32 w4;
  i32 cnt;
  u32 *tab;
};
struct Fix0072c220B {
  int cnt;
  char pad4[4];
  u32 *arr;
};
struct Fix0072c220C {
  int w0;
  u32 w4;
  u32 *w8;
  char c;
};

void DrawBucketFlush_007330f0(i32 idx, u8 flag);
void FUN_006e7280(numtx_s *dst, numtx_s *mtx);
void NuDisplayListDrawItems(void *items);
void PostShadowSelectHandlers(i32 mode);
struct ShadowMtx00737410 {
  f32 m[16];
};
// GLOBAL: LEGOBATMAN 0x009696a0
extern u32 g_unk009696a0[4];

struct M16_00739780 {
  f32 m[16];
};
void NuShaderManagerBindShader(struct ShaderPair *s);
struct Set00739780 {
  char pad00[0x124];
  i32 count;
  i32 *sets;
};
struct Pass00739780 {
  char pad00[0x20];
  void *depth[2];
  void *color[2];
  void FUN_00739780(Set00739780 *set);
};

// FUNCTION: LEGOBATMAN 0x00739780
void Pass00739780::FUN_00739780(Set00739780 *set) {
  M16_00739780 saved_a = (*(M16_00739780 *)&g_unk00b109d0);
  M16_00739780 saved_b = (*(M16_00739780 *)&g_unk029965b0);
  Set00739780 *set_local = set;
  g_nutex_029dcbec = 0;
  g_nutex_029dcbf0 = 0;
  NuShaderManagerBindShader(0);
  for (i32 i = 0; i < set_local->count; i++) {
    FUN_006f4a80((struct Unk006f4a80Tex *)color[i],
                 (struct Unk006f4a80Tex *)depth[i], 0);
    if (g_d3dCoreGrab.f750 == 0) {
      FUN_006ea560(1);
    }
    NuMovieGrabClear(0x300, 0xffffffff, 1.0f);
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 1);
    PCDeviceSetRenderState(0x1b, 1);
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0x17, 4);
    FUN_00737410((ShadowSet00737410 *)set_local->sets[i]);
    if (g_d3dCoreGrab.f750 == 0) {
      FUN_006ea560(0);
    }
  }
  PCDeviceSetRenderState(0x34, 0);
  FUN_006e7280((numtx_s *)&saved_a, (numtx_s *)&saved_b);
}

// FUNCTION: LEGOBATMAN 0x00737410
void FUN_00737410(ShadowSet00737410 *set) {
  ShadowMtx00737410 axis;
  axis.m[0] = 1.0f;
  axis.m[1] = 0.0f;
  axis.m[2] = 0.0f;
  axis.m[3] = 0.0f;
  axis.m[4] = 0.0f;
  axis.m[5] = 1.0f;
  axis.m[6] = 0.0f;
  axis.m[7] = 0.0f;
  axis.m[8] = 0.0f;
  axis.m[9] = 0.0f;
  axis.m[10] = 0.5f;
  axis.m[11] = 0.0f;
  axis.m[12] = 0.0f;
  axis.m[13] = 0.0f;
  axis.m[14] = 0.5f;
  axis.m[15] = 1.0f;
  if (set->count <= 0) {
    i32 k;
    ShadowList00737410 *p;
    for (k = 0; k < 2; k++) {
      p = set->lists[k];
      if (p != 0 && p->first != p->last) {
        goto go;
      }
    }
    return;
  }
go:
  FUN_006e7280((numtx_s *)set->mtx, (numtx_s *)&axis);
  PostShadowSelectHandlers(1);
  for (i32 i = 0; i < 2; i++) {
    if (set->lists[i]->last != set->lists[i]->first) {
      ShadowItem00737410 *it = set->lists[i]->last;
      it->type = 0x84;
      it->next = 0;
      it->id = 4;
      g_unk009a1a7c = 0;
      PCDeviceSetRenderState(7, 1);
      PCDeviceSetRenderState(0xe, 1);
      PCDeviceSetRenderState(0x17, 4);
      ((u32 *)&g_rndr_b109c0)[0] = g_unk009696a0[0];
      ((u32 *)&g_rndr_b109c0)[1] = g_unk009696a0[1];
      ((u32 *)&g_rndr_b109c0)[2] = g_unk009696a0[2];
      ((u32 *)&g_rndr_b109c0)[3] = g_unk009696a0[3];
      FUN_00692d10(0x37, g_unk009696a0);
      NuDisplayListDrawItems(set->lists[i]->first);
    }
  }
  for (i32 i = 0; i < set->count; i++) {
    DrawBucketFlush_007330f0(set->pending[i], 0);
  }
  PostShadowSelectHandlers(0);
}

struct AnimHeader007375e0 {
  i32 size;
  u32 base;
  Fix0072c220A *animation;
};
extern Fix0072c220A *FUN_0072c220(Fix0072c220A *a, u32 base);
extern "C" int NuFileLoadBuffer(char *filepath, void *buf, int buf_size);

// FUNCTION: LEGOBATMAN 0x007375e0
extern "C" void *NuAnimData2Load(char *path, VARIPTR *buffer,
                                 VARIPTR *buffer_end) {
  buffer->addr = (buffer->addr + 15) & ~15u;
  i32 size = NuFileLoadBuffer(path, buffer->void_ptr,
                              (i32)(buffer_end->addr - buffer->addr));
  if (size == 0) {
    // The empty diagnostic stub leaves the caller's EAX, reused as the size.
    size = ((i32 (*)(char *))AnimationDiagnosticNoOp)(path);
  }
  AnimHeader007375e0 *header = (AnimHeader007375e0 *)buffer->void_ptr;
  buffer->addr += size;
  if (header->size != 1) {
    ((void (*)(char *))AnimationDiagnosticNoOp)(path);
  }
  header->base = (u32)header - header->base;
  header->animation = FUN_0072c220(header->animation, header->base);
  return header->animation;
}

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

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070a4d0
void buildBitCountTable(void) {
  i32 value;
  for (value = 0; value < 256; ++value) {
    u32 bit;
    NuAnimDataBitCount[value] = 0;
    for (bit = 0; bit < 8; ++bit) {
      if ((value >> bit) & 1) {
        ++NuAnimDataBitCount[value];
      }
    }
  }
  NuAnimDataBitCountInitialized = 1;
}

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// height first (as it does for radius in collision_max.x/z). Swaps, locals,
// chained stores, declaration order and later statements don't move it.
void GameObjectOrigin(GameObject_s *object);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070a550
f32 NuAnimCurveCalcVal2(NUANIM_LEGACY_CURVE *curve, NUANIM_TIME2 *time) {
  i32 key = 0;
  NUANIM_LEGACY_KEY *first;
  f32 t;
  f32 span;
  f32 tangent0;
  f32 tangent1;
  f32 polynomial;
  f32 result;
  f64 delta;
  switch (time->time_byte) {
  case 0:
    key = NuAnimDataBitCount[curve->key_mask[0] & time->time_mask];
    break;
  case 1:
    key = NuAnimDataBitCount[curve->key_mask[1] & time->time_mask] +
          NuAnimDataBitCount[curve->key_mask[0]];
    break;
  case 2:
    key = NuAnimDataBitCount[curve->key_mask[2] & time->time_mask] +
          NuAnimDataBitCount[curve->key_mask[1]] +
          NuAnimDataBitCount[curve->key_mask[0]];
    break;
  case 3:
    key = NuAnimDataBitCount[curve->key_mask[3] & time->time_mask] +
          NuAnimDataBitCount[curve->key_mask[2]] +
          NuAnimDataBitCount[curve->key_mask[1]] +
          NuAnimDataBitCount[curve->key_mask[0]];
    break;
  }
  first = &curve->keys[key - 1];
  if (curve->flags & 1) {
    if ((curve->flags & 2) && key - 1 < curve->key_count &&
        (f64)time->time - first->time > (f64)first[1].time - time->time) {
      result = first[1].value;
    } else {
      result = first->value;
    }
    return result;
  }
  t = (time->time - first->time) * first->reciprocal_span;
  span = first[1].time - first->time;
  tangent0 = first->tangent * span;
  tangent1 = first[1].tangent * span;
  delta = first->value - first[1].value;
  polynomial = (delta * 2.0 + tangent0 + tangent1) * t - delta * 3.0 -
               tangent0 * 2.0 - tangent1;
  result = (polynomial * (f64)t + tangent0) * t + first->value;
  return result;
}

#define ANI3_NODE_SCALE 0x8

#define ANI3_NODE_ROTATION 0x1

// TCS layout, from saga-pc nu2api/numath/nuang.h
typedef i32 NUANG;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

void NuMtxPreScaleVU0(NUMTX *matrix, NUVEC *scale);

void NuMtxSetRotateXYZVU0(NUMTX *matrix, struct NUANGVEC *angles);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070a6c0
void NuAnimCurveSetApplyToMatrix(NUANIM_LEGACY_SET *set, NUANIM_TIME2 *time,
                                 NUMTX *matrix) {
  NUVEC rotation;
  NUVEC translation;
  NUVEC scale;
  NUANGVEC angles;
  if (set->flags & ANI3_NODE_ROTATION) {
    if (set->curves[3] != NULL) {
      rotation.x = NuAnimCurveCalcVal2(set->curves[3], time);
    } else {
      rotation.x = set->constants[3];
    }
    if (set->curves[4] != NULL) {
      rotation.y = NuAnimCurveCalcVal2(set->curves[4], time);
    } else {
      rotation.y = set->constants[4];
    }
    if (set->curves[5] != NULL) {
      rotation.z = NuAnimCurveCalcVal2(set->curves[5], time);
    } else {
      rotation.z = set->constants[5];
    }
    angles.x = (i32)(rotation.x * 10430.378f);
    angles.y = (i32)(rotation.y * 10430.378f);
    angles.z = (i32)(rotation.z * 10430.378f);
    NuMtxSetRotateXYZVU0(matrix, &angles);
  } else {
    NuMtxSetIdentity(matrix);
  }
  if (set->flags & ANI3_NODE_SCALE) {
    if (set->curves[6] != NULL) {
      scale.x = NuAnimCurveCalcVal2(set->curves[6], time);
    } else {
      scale.x = set->constants[6];
    }
    if (set->curves[7] != NULL) {
      scale.y = NuAnimCurveCalcVal2(set->curves[7], time);
    } else {
      scale.y = set->constants[7];
    }
    if (set->curves[8] != NULL) {
      scale.z = NuAnimCurveCalcVal2(set->curves[8], time);
    } else {
      scale.z = set->constants[8];
    }
    NuMtxPreScaleVU0(matrix, &scale);
  }
  if (set->curves[0] != NULL) {
    translation.x = NuAnimCurveCalcVal2(set->curves[0], time);
  } else {
    translation.x = set->constants[0];
  }
  if (set->curves[1] != NULL) {
    translation.y = NuAnimCurveCalcVal2(set->curves[1], time);
  } else {
    translation.y = set->constants[1];
  }
  if (set->curves[2] != NULL) {
    translation.z = NuAnimCurveCalcVal2(set->curves[2], time);
  } else {
    translation.z = set->constants[2];
  }
  NuMtxTranslate(matrix, &translation);
  matrix->m02 = -matrix->m02;
  matrix->m12 = -matrix->m12;
  matrix->m20 = -matrix->m20;
  matrix->m21 = -matrix->m21;
  matrix->m23 = -matrix->m23;
  matrix->m32 = -matrix->m32;
}

f32 NuFloorF(f32 x);

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef union DWA_CURVE_CELL { // size 0x4
  f32 constant;
  struct PCCurveBlock *encoded;
} DWA_CURVE_CELL;

typedef struct PCCurveFullKey { // size 0x10
  f32 frame;                    // 0x00
  f32 inverse_duration;         // 0x04
  f32 value;                    // 0x08
  f32 tangent;                  // 0x0c
} PCCurveFullKey;

typedef struct PCCurvePacked6Key { // size 0x6
  i16 value;                       // 0x0
  i8 tangent;                      // 0x2
  u8 unknown_3;                    // 0x3
  u16 frame;                       // 0x4
} PCCurvePacked6Key;

typedef struct PCCurvePacked4Key { // size 0x4
  i16 value;                       // 0x0
  i8 tangent;                      // 0x2
  u8 frame;                        // 0x3
} PCCurvePacked4Key;

typedef struct PCCurvePacked6 {
  f32 tangent_scale;         // 0x0
  f32 value_scale;           // 0x4
  f32 value_offset;          // 0x8
  PCCurvePacked6Key keys[1]; // 0xc
} PCCurvePacked6;

typedef struct PCCurveScaled4 {
  f32 tangent_scale;         // 0x0
  f32 value_scale;           // 0x4
  f32 value_offset;          // 0x8
  f32 time_scale;            // 0xc
  PCCurvePacked4Key keys[1]; // 0x10
} PCCurveScaled4;

typedef struct PCCurvePacked4 {
  f32 tangent_scale;         // 0x0
  f32 value_scale;           // 0x4
  PCCurvePacked4Key keys[1]; // 0x8
} PCCurvePacked4;

typedef struct PCCurveStepKey { // size 0x8
  f32 value;                    // 0x0
  f32 unknown_4;                // 0x4
} PCCurveStepKey;

typedef struct PCCurveBlock {
  u32 *chunk_bits;   // 0x0
  u16 *chunk_starts; // 0x4
  union {
    PCCurveFullKey *full;
    PCCurvePacked6 *packed6;
    PCCurveScaled4 *scaled4;
    PCCurvePacked4 *packed4;
    PCCurveStepKey *step;
  } values; // 0x8
} PCCurveBlock;

// name from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070a8b0
f32 NuAnimCurve2CalcValEx(DWA_CURVE_CELL *curve, NUANIM_TIME2 *time,
                          u32 format) {
  u32 *key_mask;
  const u8 *key_bytes;
  i32 key = 0;
  i32 key_offset;
  key_mask = curve->encoded->chunk_bits + time->chunk;
  if (format == 4) {
    i32 shift = (i32)NuFloorF(time->time_offset) - 1;
    return (f32)((*key_mask >> shift) & 1);
  }
  key_bytes = (const u8 *)key_mask;
  switch (time->time_byte) {
  case 0:
    key = NuAnimDataBitCount[key_bytes[0] & time->time_mask];
    break;
  case 1:
    key = NuAnimDataBitCount[key_bytes[1] & time->time_mask] +
          NuAnimDataBitCount[key_bytes[0]];
    break;
  case 2:
    key = NuAnimDataBitCount[key_bytes[2] & time->time_mask] +
          NuAnimDataBitCount[key_bytes[1]] + NuAnimDataBitCount[key_bytes[0]];
    break;
  case 3:
    key = NuAnimDataBitCount[key_bytes[3] & time->time_mask] +
          NuAnimDataBitCount[key_bytes[2]] + NuAnimDataBitCount[key_bytes[1]] +
          NuAnimDataBitCount[key_bytes[0]];
    break;
  }
  key_offset = curve->encoded->chunk_starts[time->chunk];
  switch (format) {
  case 1: {
    PCCurveFullKey *first = &curve->encoded->values.full[key + key_offset - 1];
    f32 t = (time->time - first[0].frame) * first[0].inverse_duration;
    f32 span = first[1].frame - first[0].frame;
    f32 tangent0 = first[0].tangent * span;
    f32 tangent1 = first[1].tangent * span;
    f32 coefficient =
        (((first[0].value - first[1].value) * 2.0 + tangent0 + tangent1) * t -
         (first[0].value - first[1].value) * 3.0) -
        tangent0 * 2.0 - tangent1;
    return (coefficient * t + tangent0) * t + first[0].value;
  }
  case 5: {
    PCCurvePacked6 *data = curve->encoded->values.packed6;
    f32 tangent_scale = data->tangent_scale;
    f32 value_scale = data->value_scale;
    f32 value_offset = data->value_offset;
    PCCurvePacked6Key *first = &data->keys[key + key_offset];
    f32 first_time = (f32)first[0].frame;
    f32 span = (f32)first[1].frame - first_time;
    f32 tangent0 = (f32)first[0].tangent * tangent_scale * span;
    f32 tangent1 = (f32)first[1].tangent * tangent_scale * span;
    f32 value0 = (f32)first[0].value * value_scale + value_offset;
    f32 value1 = (f32)first[1].value * value_scale + value_offset;
    f32 inverse_span = 1.0f / span;
    f32 t = ((time->time - 1.0f) - first_time) * inverse_span;
    f32 coefficient = (((value0 - value1) * 2.0 + tangent0 + tangent1) * t -
                       (value0 - value1) * 3.0) -
                      tangent0 * 2.0 - tangent1;
    return (coefficient * t + tangent0) * t + value0;
  }
  case 6: {
    PCCurveScaled4 *data = curve->encoded->values.scaled4;
    PCCurvePacked4Key *first = &data->keys[key + key_offset - 1];
    PCCurvePacked4Key *next = first + 1;
    f32 tangent_scale = data->tangent_scale;
    f32 value_scale = data->value_scale;
    f32 value_offset = data->value_offset;
    f32 time_scale = data->time_scale;
    f32 first_time = (f32)first->frame * time_scale;
    f32 next_time = (f32)next->frame * time_scale;
    f32 span;
    f32 inverse_span;
    if (next_time == first_time) {
      next_time = first_time + 1.0f;
    }
    span = next_time - first_time;
    inverse_span = 1.0f / span;
    f32 tangent0 = (f32)first->tangent * tangent_scale * span;
    f32 tangent1 = (f32)next->tangent * tangent_scale * span;
    f32 value0 = (f32)first->value * value_scale + value_offset;
    f32 value1 = (f32)next->value * value_scale + value_offset;
    f32 t = ((time->time - 1.0f) - first_time) * inverse_span;
    f32 coefficient = (((value0 - value1) * 2.0 + tangent0 + tangent1) * t -
                       (value0 - value1) * 3.0) -
                      tangent0 * 2.0 - tangent1;
    return (coefficient * t + tangent0) * t + value0;
  }
  case 2: {
    PCCurvePacked4Key *first =
        &curve->encoded->values.packed4->keys[key + key_offset - 1];
    PCCurvePacked4Key *next = first + 1;
    f32 first_time = (f32)first->frame;
    f32 span = (f32)next->frame - first_time;
    f32 inverse_span;
    if (span == 0.0f) {
      inverse_span = 0.0f;
    } else {
      inverse_span = 1.0f / span;
    }
    f32 tangent_scale = curve->encoded->values.packed4->tangent_scale;
    f32 value_scale = curve->encoded->values.packed4->value_scale;
    f32 tangent0 = (f32)first->tangent * tangent_scale * span;
    f32 tangent1 = (f32)next->tangent * tangent_scale * span;
    f32 value0 = (f32)first->value * value_scale;
    f32 value1 = (f32)next->value * value_scale;
    f32 t = ((time->time - 1.0f) - first_time) * inverse_span;
    f32 coefficient = (((value0 - value1) * 2.0 + tangent0 + tangent1) * t -
                       (value0 - value1) * 3.0) -
                      tangent0 * 2.0 - tangent1;
    return (coefficient * t + tangent0) * t + value0;
  }
  case 3:
    return curve->encoded->values.step[key + key_offset - 1].value;
  case 0:
    return 0.0f;
  default:
    return 0.0f;
  }
}

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUANIM_LEGACY_HEADER {  // size 0x10
  f32 duration;                        // 0x0
  u32 unknown_04;                      // 0x4
  i32 chunk_count;                     // 0x8
  struct NUANIM_LEGACY_CHUNK **chunks; // 0xc
} NUANIM_LEGACY_HEADER;

struct HdrView {
  u32 magic;
  u16 w4;
  char pad6[0x34 - 6];
  u32 f34;
  u32 pad38;
  i32 f3c;
};
struct SubView {
  i16 count;
  char pad2[2];
  char *base;
};

// FUNCTION: LEGOBATMAN 0x0070ae40
i32 FUN_0070ae40(HdrView *h) {
  u32 r;
  char *start = (char *)h;
  if (h->magic < 0x414e4938) {
    while (h->f3c != 0)
      h = (HdrView *)((char *)h + h->f3c);
    r = h->f34;
    if (r == 0)
      return r;
    r += h->w4;
  } else {
    h = (HdrView *)h->f3c;
    r = (u32)(((SubView *)h)->base + ((SubView *)h)->count * 4);
  }
  return r - (u32)start;
}

struct RelocHdr {
  u32 magic;
  char pad4[0x20];
  u32 f24, f28, f2c, f30, f34, f38;
  i32 f3c;
};
struct RelocSub {
  i16 count;
  char pad2[2];
  u32 *items;
};

// FUNCTION: LEGOBATMAN 0x0070ae80
void FUN_0070ae80(RelocHdr *h, i32 d) {
  if (h->magic < 0x414e4938) {
    while (1) {
      if (h->f24)
        h->f24 += d;
      if (h->f28)
        h->f28 += d;
      if (h->f2c)
        h->f2c += d;
      if (h->f30)
        h->f30 += d;
      if (h->f34)
        h->f34 += d;
      if (h->f38)
        h->f38 += d;
      if (h->f3c == 0)
        return;
      h = (RelocHdr *)((char *)h + h->f3c);
    }
  }
  h->f3c += d;
  RelocSub *s = (RelocSub *)h->f3c;
  s->items = (u32 *)((char *)s->items + d);
  s = (RelocSub *)h->f3c;
  u32 *items = s->items;
  i32 n = s->count;
  i32 i = 0;
  for (i = 0; i < n; i++) {
    items[i] += d;
    *((char *)items[i] + 0x12) = 0;
  }
  for (i = 0; i < n; i++) {
    char *e = (char *)items[i];
    if (e[0x12] == 0) {
      e[0x12] = 1;
      u32 *q = (u32 *)e;
      if (q[9])
        q[9] += d;
      if (q[10])
        q[10] += d;
      if (q[11])
        q[11] += d;
      if (q[12])
        q[12] += d;
      if (q[13])
        q[13] += d;
      if (q[14])
        q[14] += d;
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070af80
void NuAnimDataCalcTime(NUANIM_LEGACY_HEADER *animation, f32 frame,
                        NUANIM_TIME2 *time) {
  i32 chunk_frame;
  u32 shift;
  if (frame >= animation->duration) {
    if (animation->duration == 1.0f) {
      time->time = 1.0f;
      time->chunk = 0;
      time->time_byte = 0;
      time->time_mask = 1;
      return;
    }
    time->time = animation->duration - (f64)0.01f;
  } else if (frame < 1.0f) {
    time->time = 1.0f;
  } else {
    time->time = frame;
  }
  time->chunk = ((i32)time->time - 1) >> 5;
  if (time->chunk >= animation->chunk_count) {
    time->chunk = animation->chunk_count - 1;
  }
  time->time_offset = time->time - (i32)((u32)time->chunk << 5);
  chunk_frame = (i32)NuFloorF(time->time_offset) - 1;
  time->chunk_frame = chunk_frame;
  time->time_byte = (u8)(chunk_frame / 8);
  shift = (u32)(chunk_frame % 8 + 1);
  time->time_mask = (u8)((1 << shift) - 1);
}

struct AnimHdrView {
  f32 duration;
  u32 unknown_04;
  i16 chunk_count;
  u16 frames;
};

// FUNCTION: LEGOBATMAN 0x0070b060
void NuAnimData2CalcTime(struct NUANIMDATA2 *anim, f32 frame,
                         NUANIM_TIME2 *time) {
  AnimHdrView *animation = (AnimHdrView *)anim;
  i32 chunk_frame;
  u32 shift;
  if (((*(u32 *)animation) & 0xffffff00) == 0x414e4900) {
    if (frame < 1.0f) {
      time->time = 1.0f;
    } else if ((f32)animation->frames <= frame) {
      time->time = (f32)animation->frames - (f64)0.01f;
    } else {
      time->time = frame;
    }
    return;
  }
  if (frame >= animation->duration) {
    if (animation->duration == 1.0f) {
      time->time = 1.0f;
      time->chunk = 0;
      time->time_byte = 0;
      time->time_mask = 1;
      return;
    }
    time->time = animation->duration - (f64)0.01f;
  } else if (frame < 1.0f) {
    time->time = 1.0f;
  } else {
    time->time = frame;
  }
  time->chunk = ((i32)time->time - 1) >> 5;
  if (time->chunk >= animation->chunk_count) {
    time->chunk = animation->chunk_count - 1;
  }
  time->time_offset = time->time - (i32)((u32)time->chunk << 5);
  chunk_frame = (i32)NuFloorF(time->time_offset) - 1;
  time->chunk_frame = chunk_frame;
  time->time_byte = (u8)(chunk_frame / 8);
  shift = (u32)(chunk_frame % 8 + 1);
  time->time_mask = (u8)((1 << shift) - 1);
}
