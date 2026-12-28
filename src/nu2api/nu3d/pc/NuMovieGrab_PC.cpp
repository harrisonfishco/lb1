// nu2api/nu3d/pc/NuMovieGrab_PC.cpp: __FILE__ anchors at
// 0x006ea240..0x006ea2d0.

#include "../../../batman/pcsettings_unk.h"
#include "../../nucore/common.h"
#include "../../nucore/nuapi_unk.h"
#include "../../nucore/numem.h"
#include "../../nucore/nustub.h"
#include "../../numath/numtx.h"
#include "../../numath/numtx_api.h"
#include "../../numath/nuvec.h"
#include "../../numath/nuvec4.h"
#include "../nu3d_types.h"
#include "../nudisplaylist_unk.h"
#include "../nurndrlibscene.h"
#include "../nurndrstat.h"
#include "pc_types.h"
#include <stdio.h>

// GLOBAL: LEGOBATMAN 0x009a1958
f32 RndrStateTransformScale = 1.0f;
// GLOBAL: LEGOBATMAN 0x00b05940
__declspec(align(16)) NUMTX RndrStateScaledTransform = {0};
// GLOBAL: LEGOBATMAN 0x00b05984
i32 g_unk00b05984 = 0;

extern "C" void *NuMemAllocFn(int size, const char *file, int line);
extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);

typedef struct numoviegrabinfo_s {
  i32 width;    // 0x00
  i32 height;   // 0x04
  i32 bpp;      // 0x08
  void *buffer; // 0x0c
} NUMOVIEGRABINFO;

typedef struct NUDISPLAYMODE {
  i32 width;
  i32 height;
  i32 f8;
  i32 fc;
} NUDISPLAYMODE;

void NuEffectTexDestroy(struct nueffecttex_s *t_);

struct nueffecttex_s;
// GLOBAL: LEGOBATMAN 0x029f1b38
extern nueffecttex_s *g_nuInstSurfGeomUnk029f1b38;
struct nueffecttex_s;
// GLOBAL: LEGOBATMAN 0x029f1b3c
extern nueffecttex_s *g_nuInstSurfGeomUnk029f1b3c;

// FUNCTION: LEGOBATMAN 0x006e8f20
i32 NuInstSurfGeom::DestroyPS() {
  NuEffectTexDestroy(g_nuInstSurfGeomUnk029f1b38);
  NuEffectTexDestroy(g_nuInstSurfGeomUnk029f1b3c);
  return 1;
}

// GLOBAL: LEGOBATMAN 0x029dcc11
extern char g_nuScreenDumpPending;
// GLOBAL: LEGOBATMAN 0x029d1048
extern char *g_nuScreenDumpName;
// GLOBAL: LEGOBATMAN 0x029d104c
extern i32 g_nuScreenDumpIndex;
// GLOBAL: LEGOBATMAN 0x029d1050
extern i32 g_nuScreenDumpUnk029d1050;
// GLOBAL: LEGOBATMAN 0x029d1054
extern i32 g_nuScreenDumpUnk029d1054;

void NudxFw_GrabThumbnailScreenshotAsBMP(i32 a, i32 b);
int NuFileOpen(char *path, int mode);
i32 PcGetValue009d5900();
i32 PcGetValue009d58fc();
int NuFileWrite(int file, void *data, int size);
void NuFileClose(int file);
void NudxFw_ReleaseThumbnailScreenshotData();

extern i32 PCDeviceHardwareVertexProcessingPC;

struct MovieGrabChunk {
  i32 f0;
  i32 f4;
  i32 f8;
  i32 fc;
};
extern i32 g_unk029f1ab4[];
extern MovieGrabChunk g_unk029f1ac4[];
// The worker thread count, handles and work chunks are one object: writes to
// the chunks reload the count.
struct MovieGrabThreads {
  i32 count;
  i32 handles[4];
  MovieGrabChunk chunks[4];
};
// GLOBAL: LEGOBATMAN 0x029f1ab0
MovieGrabThreads g_movieGrabThreads;
extern "C" __declspec(dllimport) i32 __stdcall
CreateThread(i32 security, i32 stack, void *start, void *param, i32 flags,
             i32 id);
i32 FUN_006e8f40(i32 n, i32 *handles);

extern "C" __declspec(dllimport) unsigned long __stdcall
WaitForMultipleObjectsEx(unsigned long, void *const *, int, unsigned long, int);
extern "C" __declspec(dllimport) int __stdcall
GetExitCodeThread(void *, unsigned long *);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);

// Waits for the worker threads and closes their handles; 0 on failure.
// FUNCTION: LEGOBATMAN 0x006e8f40
i32 FUN_006e8f40(i32 n, i32 *handles) {
  if (n > 1) {
    if (WaitForMultipleObjectsEx(n, (void *const *)handles, 1, 0xffffffff, 1)) {
      Unk_006e40d0();
      return 0;
    }
    for (i32 i = 0; i < n; i++) {
      i32 code;
      if (GetExitCodeThread((void *)handles[i], (unsigned long *)&code) ==
              0x103 ||
          !CloseHandle((void *)handles[i])) {
        Unk_006e40d0();
        return 0;
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006e8fc0
i32 NuMovieGrabRunThreads(i32 start, i32 end, i32 minsz,
                          u32(__stdcall *fn)(void *)) {
  i32 n = g_movieGrabThreads.count;
  i32 chunk = (end - start) / n;
  if (chunk < minsz) {
    chunk = minsz;
  }
  if (chunk > end - start) {
    chunk = end - start;
  }
  i32 count = 0;
  i32 pos = 0;
  for (i32 i = 0; i < g_movieGrabThreads.count; i++) {

    g_movieGrabThreads.chunks[i].fc = -1;
    g_movieGrabThreads.chunks[i].f4 = pos;
    pos = pos += chunk;

    if (pos > end) {
      g_movieGrabThreads.chunks[i].f0 = -1;
      g_movieGrabThreads.chunks[i].f4 = 0;
      g_movieGrabThreads.chunks[i].f8 = 0;
      break;
    }
    g_movieGrabThreads.chunks[i].f0 = i;
    g_movieGrabThreads.chunks[i].f8 = pos;
    count++;
  }
  g_movieGrabThreads.chunks[count - 1].f8 = end;
  for (i32 i = 1; i < count; i++) {
    g_movieGrabThreads.handles[i] =
        CreateThread(0, 0, (void *)fn, &g_movieGrabThreads.chunks[i], 0, 0);
  }
  fn(&g_movieGrabThreads.chunks[0]);
  return FUN_006e8f40(count - 1, &g_movieGrabThreads.handles[1]) != 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e90a0
i32 PcGeometryBackendAvailable(void) {
  return PCDeviceHardwareVertexProcessingPC >= 4;
}

struct MovieVtx {
  f32 x, y, z, rhw;
  u32 color;
  f32 u, v;
};

struct MovieVB;
struct MovieVBVtbl {
  void *pad0[2];
  u32(__stdcall *Release)(MovieVB *);
  void *pad1[8];
  i32(__stdcall *Lock)(MovieVB *, u32, u32, void **, u32);
  i32(__stdcall *Unlock)(MovieVB *);
};
struct MovieVB {
  MovieVBVtbl *vtbl;
};

extern "C" void PCDeviceCreateVertexBuffer(u32 size, u32 usage, u32 pool,
                                           u32 fvf, void *out);
extern "C" void PCDeviceCreateIndexBuffer(u32 size, u32 usage, i32 format,
                                          i32 pool, void **resource,
                                          struct HANDLE *shared_handle);

struct Unk_VtObj;
i32 FUN_00531520(Unk_VtObj *o);
struct Unk_VtObj2;
void FUN_005314f0(i32 a, i32 b, i32 c, i32 d, Unk_VtObj2 *o);

struct GeomStripEntry { // size 0x78
  u8 pad0[0x18];
  i32 segments; // 0x18
  u8 pad1c[0x78 - 0x1c];
};
struct GeomStripDesc {
  i32 f0;
  i32 count; // 0x04
  i32 f8;
  GeomStripEntry *entries; // 0x0c
};
struct GeomStrip {
  GeomStripDesc *desc; // 0x00
  u8 pad4[0x18 - 4];
  void *instances; // 0x18
  void *vertices;  // 0x1c
  void *indices;   // 0x20
};
struct GeomStripVtx { // size 0x10
  f32 u, v;
  f32 pad8[2];
};

// Creates the instance, strip vertex and strip index buffers.
// FUNCTION: LEGOBATMAN 0x006e90b0
i32 FUN_006e90b0(GeomStrip *g, i32 count) {
  g->instances = 0;
  PCDeviceCreateVertexBuffer(count * 0x50, 0x208, 0, 0, &g->instances);
  i32 segments = g->desc ? g->desc->entries[g->desc->count - 1].segments : 5;
  i32 nverts = segments * 2 + 2;
  PCDeviceCreateVertexBuffer(nverts * 0x10, 0, 0, 0, &g->vertices);
  GeomStripVtx *verts = 0;
  FUN_005314f0(0, 0, (i32)&verts, 0, (Unk_VtObj2 *)g->vertices);
  for (i32 i = 0; i < nverts; i++) {
    verts[i].u = (f32)(i - 1) / (f32)(nverts - 3);
    if (verts[i].u < 0.0f) {
      verts[i].u = 0.0f;
    }
    if (verts[i].u > 1.0f) {
      verts[i].u = 1.0f;
    }
    verts[i].v = (i & 1) == 0 ? 0.5f : -0.5f;
  }
  FUN_00531520((Unk_VtObj *)g->vertices);
  PCDeviceCreateIndexBuffer(nverts * 2, 0, 0x65, 0, &g->indices, 0);
  u16 *idx;
  MovieVB *ib = (MovieVB *)g->indices;
  ib->vtbl->Lock(ib, 0, 0, (void **)&idx, 0);
  for (i32 j = 0; j < nverts; j++) {
    idx[j] = (u16)j;
  }
  ((MovieVB *)g->indices)->vtbl->Unlock((MovieVB *)g->indices);
  return 1;
}

// TCS layout, from saga-pc nu2api/nucore/nuvuvectype.h
struct MovieVec { // size 0x10

  union { // size 0xc

    struct { // size 0xc
      f32 x; // 0x0
      f32 y; // 0x4
      f32 z; // 0x8
    };

    NUVEC xyz;
  }; // 0x0

  f32 w; // 0xc
#ifdef __cplusplus
  f32 Length();
  void SetOrigin();
  void SetUnitX();
  void SetUnitY();
  void SetUnitZ();
  f32 &Component(i32 index);
  MovieVec DividedBy(f32 value) const;
  f32 Dot(const MovieVec &other) const;
#endif
};

// TCS layout, from saga-pc nu2api/nu3d_pc_includes.cpp
typedef __declspec(align(16)) MovieVec PC_GEOMETRY_BASIS_VECTOR;

// TCS layout, from saga-pc nu2api/nu3d_pc_includes.cpp
typedef struct PC_GEOMETRY_CORNER { // size 0x10
  NUVEC position;                   // 0x0
  f32 w;                            // 0xc
} PC_GEOMETRY_CORNER;

// TCS layout, from saga-pc nu2api/nuinstsurfgeom_gen.h
struct PC_GEOMETRY_SORT_ITEM { // size 0xc
  u32 output_index;            // 0x0
  f32 distance_squared;        // 0x4
  u32 unknown_08;              // 0x8
};

// TCS layout, from saga-pc nu2api/nu3d_pc_includes.cpp
typedef struct PC_GEOMETRY_OUTPUT { // size 0x50
  PC_GEOMETRY_CORNER corners[4];    // 0x00
  NUVEC basis_axis;                 // 0x40
  f32 distance_squared;             // 0x4c
} PC_GEOMETRY_OUTPUT;

static f32 Nu3dPcIncludesVuVecLengthSq(const MovieVec &v) {
  return v.x * v.x + v.y * v.y + v.z * v.z;
}

static void PcVecSub(NUVEC &difference, const NUVEC &a, const NUVEC &b) {
  difference.x = a.x - b.x;
  difference.y = a.y - b.y;
  difference.z = a.z - b.z;
}

extern "C" NUVEC4 PcGeometryDistanceOrigin;

struct Unk_VtObj;
i32 FUN_00531520(Unk_VtObj *o);

struct Unk_VtObj2;
void FUN_005314f0(i32 a, i32 b, i32 c, i32 d, Unk_VtObj2 *o);

// FUNCTION: LEGOBATMAN 0x006e9250
i32 FUN_006e9250(char *p, i32 arg) {
  FUN_005314f0(0, 0, arg, 0x2000, *(Unk_VtObj2 **)(p + 0x18));
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006e9280
i32 FUN_006e9280(char *p) {
  FUN_00531520(*(Unk_VtObj **)(p + 0x18));
  return 1;
}

struct RelObj {
  virtual void __stdcall v0();
  virtual void __stdcall v1();
  virtual void __stdcall Release();
};
struct RelHolder {
  char pad0[0x18];
  RelObj *a;
  RelObj *b;
  RelObj *c;
};
// FUNCTION: LEGOBATMAN 0x006e92a0
i32 FUN_006e92a0(RelHolder *h) {
  if (h->c)
    h->c->Release();
  if (h->b)
    h->b->Release();
  if (h->a)
    h->a->Release();
  return 1;
}

struct Unk006e94b0Arg {
  char pad0[4];
  u32 start;
  u32 end;
  u32 done;
};
struct Unk006f3fe0Out;
extern Unk006f3fe0Out *g_nuInstSurfGeomUnk029f3ecc;

struct Unk006e92e0Geom {
  char pad0[0x10];
  u32 *tris;
};
// GLOBAL: LEGOBATMAN 0x029f1b04
extern Unk006e92e0Geom *g_unk029f1b04;

// Accumulates per-vertex normal and tangent over a range of triangles
// (vertices are 0x40 bytes: normal at +0x10, tangent at +0x20, v at +0x34).
// FUNCTION: LEGOBATMAN 0x006e92e0
i32 __stdcall FUN_006e92e0(Unk006e94b0Arg *a) {
  f32 e1[3], e2[3], n1[3], n2[3], c[3], t[3];
  for (u32 i = a->start; i < a->end; i++) {
    struct Tri {
      u32 a, b, c;
    };
    Tri tri = ((Tri *)g_unk029f1b04->tris)[i];
    char *v0 = (char *)g_nuInstSurfGeomUnk029f3ecc + tri.a * 0x40;
    char *v1 = (char *)g_nuInstSurfGeomUnk029f3ecc + tri.b * 0x40;
    char *v2 = (char *)g_nuInstSurfGeomUnk029f3ecc + tri.c * 0x40;
    NuVecSub((nuvec_s *)e1, (nuvec_s *)v1, (nuvec_s *)v0);
    f32 dv1 = *(f32 *)(v1 + 0x34) - *(f32 *)(v0 + 0x34);
    NuVecSub((nuvec_s *)e2, (nuvec_s *)v2, (nuvec_s *)v1);
    f32 dv2 = *(f32 *)(v2 + 0x34) - *(f32 *)(v1 + 0x34);
    NuVecNorm((nuvec_s *)n1, (nuvec_s *)e1);
    NuVecNorm((nuvec_s *)n2, (nuvec_s *)e2);
    NuVecCross((nuvec_s *)c, (nuvec_s *)n2, (nuvec_s *)n1);
    NuVecNorm((nuvec_s *)c, (nuvec_s *)c);
    t[0] = e1[0] * dv2 - e2[0] * dv1;
    t[1] = e1[1] * dv2 - e2[1] * dv1;
    t[2] = e1[2] * dv2 - e2[2] * dv1;
    NuVecNorm((nuvec_s *)t, (nuvec_s *)t);
    NuVecAdd((nuvec_s *)(v0 + 0x10), (nuvec_s *)(v0 + 0x10), (nuvec_s *)c);
    NuVecAdd((nuvec_s *)(v1 + 0x10), (nuvec_s *)(v1 + 0x10), (nuvec_s *)c);
    NuVecAdd((nuvec_s *)(v2 + 0x10), (nuvec_s *)(v2 + 0x10), (nuvec_s *)c);
    NuVecAdd((nuvec_s *)(v0 + 0x20), (nuvec_s *)(v0 + 0x20), (nuvec_s *)t);
    NuVecAdd((nuvec_s *)(v1 + 0x20), (nuvec_s *)(v1 + 0x20), (nuvec_s *)t);
    NuVecAdd((nuvec_s *)(v2 + 0x20), (nuvec_s *)(v2 + 0x20), (nuvec_s *)t);
  }
  a->done = 1;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006e94b0
i32 __stdcall FUN_006e94b0(Unk006e94b0Arg *a) {
  f32 t1[3];
  for (u32 i = a->start; i < a->end; i++) {
    char *p = (char *)g_nuInstSurfGeomUnk029f3ecc + i * 0x40;
    NuVecNorm((nuvec_s *)(p + 0x10), (nuvec_s *)(p + 0x10));
    NuVecNorm((nuvec_s *)(p + 0x20), (nuvec_s *)(p + 0x20));
    NuVecCross((nuvec_s *)t1, (nuvec_s *)(p + 0x10), (nuvec_s *)(p + 0x20));
    NuVecCross((nuvec_s *)(p + 0x20), (nuvec_s *)t1, (nuvec_s *)(p + 0x10));
  }
  a->done = 1;
  return 1;
}

// TCS layout, from saga-pc nu2api/nu3d_pc_includes.cpp
struct PC_GEOMETRY_INPUT {       // size 0x70
  PC_GEOMETRY_CORNER corners[4]; // 0x00
  NUVEC basis_weights;           // 0x40
  u32 pad4c;
  f32 output_w[4];     // 0x50
  i32 skin_indices[3]; // 0x60
  u8 skin_weights[4];  // 0x6c
};
struct PC_GEOMETRY_GROUP { // size 0xc
  u32 element_count;       // 0x0
  u32 first_element;       // 0x4
  u32 transform_index;     // 0x8
};
struct PC_DYNAMIC_GEOMETRY {
  u32 pad0[2];
  u32 matrix_count; // 0x08
  u32 padc[2];
  NUMTX *matrices; // 0x14
};

struct Unk006e9c90Arg {
  char pad0[8];
  i32 f8;
  PC_GEOMETRY_INPUT *elements; // 0x0c
  PC_GEOMETRY_GROUP *groups;   // 0x10
};
struct Unk006e9c90Item {
  i32 v;
  i32 pad[3];
};
extern PC_DYNAMIC_GEOMETRY *g_unk029f1b14;
extern Unk006e9c90Arg *g_unk029f1b18;
extern i32 g_unk029f1b1c;
extern PC_GEOMETRY_OUTPUT *g_nuInstSurfGeomUnk029f3ed8;
i32 NuMovieGrabRunThreads(i32 start, i32 end, i32 minsz,
                          u32(__stdcall *)(void *));

static void PcVecAdd(NUVEC &result, const NUVEC &a, const NUVEC &b) {
  result.x = a.x + b.x;
  result.y = a.y + b.y;
  result.z = a.z + b.z;
}

static void PcVecScale(NUVEC &result, const NUVEC &v, f64 scale) {
  f32 s = (f32)scale;
  result.x = v.x * s;
  result.y = v.y * s;
  result.z = v.z * s;
}

// Thread job: places the surface quads of groups start..end on their triangle
// (weighted sum of its three vertex matrices), skinning the corners first.
// FUNCTION: LEGOBATMAN 0x006e9550
i32 __stdcall FUN_006e9550(void *arg) {
  Unk006e94b0Arg *a = (Unk006e94b0Arg *)arg;
  u32 done = 0;
  for (u32 i = a->start; i < a->end; ++i) {
    PC_GEOMETRY_GROUP *group = &g_unk029f1b18->groups[i];
    NUMTX *matrices = (NUMTX *)(char *)g_nuInstSurfGeomUnk029f3ecc;
    u32 *tri = &g_unk029f1b04->tris[group->transform_index * 3];
    NUMTX *m[3] = {&matrices[tri[0]], &matrices[tri[1]], &matrices[tri[2]]};
    for (u32 element = 0; element < group->element_count; ++element) {
      PC_GEOMETRY_INPUT *input =
          &g_unk029f1b18->elements[group->first_element + element];
      PC_GEOMETRY_OUTPUT *output =
          &g_nuInstSurfGeomUnk029f3ed8[g_unk029f1b1c + group->first_element +
                                       element];
      PC_GEOMETRY_BASIS_VECTOR p00;
      PC_GEOMETRY_BASIS_VECTOR p01;
      PC_GEOMETRY_BASIS_VECTOR p02;
      PC_GEOMETRY_BASIS_VECTOR partial0;
      PC_GEOMETRY_BASIS_VECTOR row0;
      f32 weight_y = input->basis_weights.y;
      // Exact, but this spelling is a guess: both stores are overwritten before
      // they are read and leave no code. They give p00.y a lower symbol number
      // than p01.y and shift the later ones, which orders the operands below.
      p00.y = 0.0f;
      partial0 = p00;
      PcVecScale(p02.xyz, *(NUVEC *)&m[2]->m00, input->basis_weights.z);
      PcVecScale(p01.xyz, *(NUVEC *)&m[1]->m00, weight_y);
      PcVecScale(p00.xyz, *(NUVEC *)&m[0]->m00, input->basis_weights.x);
      PcVecAdd(partial0.xyz, p00.xyz, p01.xyz);
      PcVecAdd(row0.xyz, partial0.xyz, p02.xyz);
      PC_GEOMETRY_BASIS_VECTOR p10;
      PC_GEOMETRY_BASIS_VECTOR p11;
      PC_GEOMETRY_BASIS_VECTOR p12;
      PC_GEOMETRY_BASIS_VECTOR partial1;
      PC_GEOMETRY_BASIS_VECTOR row1;
      PcVecScale(p12.xyz, *(NUVEC *)&m[2]->m10, input->basis_weights.z);
      PcVecScale(p11.xyz, *(NUVEC *)&m[1]->m10, input->basis_weights.y);
      PcVecScale(p10.xyz, *(NUVEC *)&m[0]->m10, input->basis_weights.x);
      PcVecAdd(partial1.xyz, p10.xyz, p11.xyz);
      PcVecAdd(row1.xyz, partial1.xyz, p12.xyz);
      PC_GEOMETRY_BASIS_VECTOR p20;
      PC_GEOMETRY_BASIS_VECTOR p21;
      PC_GEOMETRY_BASIS_VECTOR p22;
      PC_GEOMETRY_BASIS_VECTOR partial2;
      PC_GEOMETRY_BASIS_VECTOR row2;
      PcVecScale(p22.xyz, *(NUVEC *)&m[2]->m20, input->basis_weights.z);
      f32 weight = input->basis_weights.y;
      p21.x = m[1]->m20 * weight;
      p21.y = m[1]->m21 * weight;
      p21.z = m[1]->m22 * weight;
      PcVecScale(p20.xyz, *(NUVEC *)&m[0]->m20, input->basis_weights.x);
      PcVecAdd(partial2.xyz, p20.xyz, p21.xyz);
      PcVecAdd(row2.xyz, partial2.xyz, p22.xyz);
      row2.x = -row2.x;
      row2.y = -row2.y;
      row2.z = -row2.z;
      PC_GEOMETRY_BASIS_VECTOR cross;
      NuVecCross(&cross.xyz, &row1.xyz, &row2.xyz);
      PC_GEOMETRY_CORNER *corners = output->corners;
      if (input->skin_indices[0] >= 0 && g_unk029f1b14->matrix_count > 1) {
        corners[0] = input->corners[0];
        for (i32 corner = 1; corner < 4; ++corner) {
          NUVEC delta;
          NuVecSub(&delta, &input->corners[corner].position,
                   &input->corners[corner - 1].position);
          corners[corner] = corners[corner - 1];
          for (i32 j = 0; j < 3; ++j) {
            i32 index = input->skin_indices[j];
            if (index >= 0 && index < (i32)g_unk029f1b14->matrix_count) {
              NUVEC transformed;
              f32 weight = (f64)input->skin_weights[j] * (1.0f / 255.0f);
              NuVecMtxTransform(
                  &transformed, &delta,
                  &g_unk029f1b14->matrices[index * 3 + corner - 1]);
              NuVecScale(&transformed, &transformed, weight);
              NuVecAdd(&corners[corner].position, &corners[corner].position,
                       &transformed);
            }
          }
        }
      } else {
        for (i32 corner = 0; corner < 4; ++corner) {
          corners[corner] = input->corners[corner];
        }
      }
      NUMTX matrix;
      matrix.m00 = row2.x;
      matrix.m01 = row2.y;
      matrix.m02 = row2.z;
      matrix.m03 = 0;
      matrix.m10 = cross.x;
      matrix.m11 = cross.y;
      matrix.m12 = cross.z;
      matrix.m13 = 0;
      matrix.m20 = row1.x;
      matrix.m21 = row1.y;
      matrix.m22 = row1.z;
      matrix.m23 = 0;
      matrix.m30 = row0.x;
      matrix.m31 = row0.y;
      matrix.m32 = row0.z;
      matrix.m33 = 1;
      for (i32 corner = 0; corner < 4; ++corner) {
        NuVecMtxTransform(&corners[corner].position, &corners[corner].position,
                          &matrix);
      }
      output->basis_axis.x = row1.x;
      output->basis_axis.y = row1.y;
      output->basis_axis.z = row1.z;
      output->distance_squared = 0;
      for (i32 corner = 0; corner < 4; ++corner) {
        corners[corner].w = input->output_w[corner];
      }
      ++done;
    }
  }
  a->done = done;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006e9c90
u8 FUN_006e9c90(i32 a, Unk006e9c90Arg *b, i32 *c) {
  g_unk029f1b14 = (PC_DYNAMIC_GEOMETRY *)a;
  g_unk029f1b18 = b;
  g_unk029f1b1c = *c;
  ((void (*)(i32, i32, i32, i32(__stdcall *)(void *)))NuMovieGrabRunThreads)(
      0, b->f8, 0x64, FUN_006e9550);
  for (i32 i = 0; i < g_movieGrabThreads.count; i++) {
    if (g_movieGrabThreads.chunks[i].fc > 0) {
      *c += g_movieGrabThreads.chunks[i].fc;
    }
  }
  return 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e9cf0
i32 PcUpdateGeometryDistances(PC_GEOMETRY_OUTPUT *output,
                              PC_GEOMETRY_SORT_ITEM *items, i32 count) {
  PC_GEOMETRY_BASIS_VECTOR origin;
  origin.x = PcGeometryDistanceOrigin.x;
  origin.y = PcGeometryDistanceOrigin.y;
  origin.z = PcGeometryDistanceOrigin.z;
  for (i32 i = 0; i < count; ++i) {
    PC_GEOMETRY_BASIS_VECTOR delta;
    NUVEC *position = &output[i].corners[2].position;
    NUVEC difference;
    PcVecSub(difference, origin.xyz, *position);
    delta.xyz = difference;
    output[i].distance_squared = Nu3dPcIncludesVuVecLengthSq(delta);
  }
  for (i32 i = 0; i < count; ++i) {
    items[i].distance_squared = output[items[i].output_index].distance_squared;
  }
  return 1;
}

struct MovieGrabSrc {
  char pad0[0xc];
  i32 *indices;
};

struct MovieSortElem {
  int a;
  float key;
  int c;
};

// FUNCTION: LEGOBATMAN 0x006e9f50
int MovieQuickSort(MovieSortElem *items, int output, int left, int right) {
  MovieSortElem pivot;
  MovieSortElem swap;
  int first = left;
  int last = right;
  int middle = first + (last - first) / 2;
  swap = items[left];
  items[left] = items[middle];
  items[middle] = swap;
  pivot = items[left];
  while (left < right) {
    while (items[right].key < pivot.key && left < right) {
      right--;
    }
    if (left != right) {
      swap = items[left];
      items[left] = items[right];
      items[right] = swap;
      left++;
    }
    while (items[left].key > pivot.key && left < right) {
      left++;
    }
    if (left != right) {
      swap = items[right];
      items[right] = items[left];
      items[left] = swap;
      right--;
    }
    items[left] = pivot;
  }
  middle = left;
  left = first;
  right = last;
  if (left < middle) {
    MovieQuickSort(items, output, left, middle - 1);
  }
  if (right > middle) {
    MovieQuickSort(items, output, middle + 1, right);
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006ea120
i32 NuMovieGrabCopyEntries(MovieGrabSrc *src, PC_GEOMETRY_OUTPUT *dest,
                           i32 count) {
  i32 i;
  for (i = 0; i < count; ++i) {
    dest[i] = g_nuInstSurfGeomUnk029f3ed8[src->indices[i * 3]];
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006ea170
void NuScreenDumpRequest_006ea170(char *name, i32 index, i32 a, i32 b) {
  g_nuScreenDumpName = name;
  g_nuScreenDumpPending = 1;
  g_nuScreenDumpIndex = index;
  g_nuScreenDumpUnk029d1050 = a;
  g_nuScreenDumpUnk029d1054 = b;
}

// FUNCTION: LEGOBATMAN 0x006ea1a0
extern "C" void NuScreenDump(void) {
  char name[0x100];
  if (g_nuScreenDumpPending) {
    sprintf(name, "%s_%d.bmp", g_nuScreenDumpName, g_nuScreenDumpIndex);
    NudxFw_GrabThumbnailScreenshotAsBMP(g_nuScreenDumpUnk029d1050,
                                        g_nuScreenDumpUnk029d1054);
    void *file = (void *)NuFileOpen(name, 1);
    if (file != NULL) {
      ((void (*)(void *, i32, i32))NuFileWrite)(file, PcGetValue009d58fc(),
                                                PcGetValue009d5900());
      NuFileClose((i32)file);
    }
    NudxFw_ReleaseThumbnailScreenshotData();
    g_nuScreenDumpPending = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006ea240
i32 NuMovieGrabAttachFrameBuffer(NUMOVIEGRABINFO *info) {
  NUDISPLAYMODE mode =
      ((NUDISPLAYMODE *)g_d3dCoreGrab.modes)[g_d3dCoreGrab.current_mode];
  info->width = mode.width;
  info->height = mode.height;
  info->buffer =
      NuMemAllocFn(info->bpp * mode.height * mode.width + 0x3c,
                   SOURCE_DIR "\\nu2api\\nu3d\\pc\\NuMovieGrab_PC.cpp", 0x2e);
  return info->buffer != 0;
}

// FUNCTION: LEGOBATMAN 0x006ea2a0
void NuMovieGrabDetachFrameBuffer(NUMOVIEGRABINFO *info) {
  if (info->buffer != 0) {
    NuMemFreeFn(info->buffer,
                SOURCE_DIR "\\nu2api\\nu3d\\pc\\NuMovieGrab_PC.cpp", 0x3f);
    info->buffer = 0;
  }
}

// GLOBAL: LEGOBATMAN 0x009d08d0
extern CD3DCoreGrab g_d3dCoreGrab;

class CD3DCore {
public:
  void FUN_0052b0e0(char flag);
  void FUN_0052bb00(char a, char b, i32 mode);
  void FUN_0052b1c0();
};

// Grabs the back buffer as a .bmp image and copies its pixels out.
// FUNCTION: LEGOBATMAN 0x006ea2d0
i32 NuMovieGrabGetFrame(NUMOVIEGRABINFO *info) {
  if (info->buffer == 0)
    return 0;
  i32 width = info->width;
  i32 height = info->height;
  u8 *bitmap = 0;
  i32 size = ((CD3DCoreGrabView *)&g_d3dCoreGrab)
                 ->SaveBackBufferAsBMPInMemory(width, height, (void **)&bitmap);
  if (size == *(i32 *)(bitmap + 2)) {
    u8 *pixels = bitmap + 0x36;
    if (info->bpp == 4) {
      memcpy(info->buffer, pixels, width * height * 4);
    } else if (info->bpp == 3) {
      for (i32 y = 0; y < info->height; y++) {
        for (i32 x = 0; x < info->width; x++) {
          ((u8 *)info->buffer)[(info->width * y + x) * 3] =
              pixels[(info->width * y + x) * 4];
          ((u8 *)info->buffer)[(info->width * y + x) * 3 + 1] =
              pixels[(info->width * y + x) * 4 + 1];
          ((u8 *)info->buffer)[(info->width * y + x) * 3 + 2] =
              pixels[(info->width * y + x) * 4 + 2];
        }
      }
    }
    NuMemFreeFn(bitmap, SOURCE_DIR "\\nu2api\\nu3d\\pc\\NuMovieGrab_PC.cpp",
                0x87);
    return 1;
  }
  NuMemFreeFn(bitmap, SOURCE_DIR "\\nu2api\\nu3d\\pc\\NuMovieGrab_PC.cpp",
              0x8c);
  return 0;
}

// TCS layout, from saga-pc nu2api/nustencilshadows_PC.h
// (there the colour follows in the same struct; here it is its own variable)
union PC_HG_SHADOW_STATE { // size 0xc

  struct {      // size 0xc
    i32 state0; // 0x0
    i32 state1; // 0x4
    i32 state2; // 0x8
  };

  NUVEC direction;
};

// GLOBAL: LEGOBATMAN 0x029f462c
extern f32 g_rndr_29f462c;

// GLOBAL: LEGOBATMAN 0x029f4628
extern f32 g_rndr_29f4628;

struct RndrV3;
// GLOBAL: LEGOBATMAN 0x029dcc34
extern RndrV3 g_rndr_29dcc34;
extern u32 g_rndr_299658c;

// FUNCTION: LEGOBATMAN 0x006ea3d0
void Unk_006ea3d0(void) {}

struct Unk006ea580Surface {
  char pad0[4];
  u16 width;
  u16 height;
};
// GLOBAL: LEGOBATMAN 0x029dcc24
extern i32 g_unk029dcc24;
struct GRAPHICS_RENDER_TEXTURE;
GRAPHICS_RENDER_TEXTURE *g_unk029dcc28;

struct Unk006ea3e0Surface {
  char pad0[0x34];
  i32 f34;
};
// GLOBAL: LEGOBATMAN 0x029dcc2c
extern i32 g_unk029dcc2c;
extern "C" void PCDeviceClear(u32 count, const struct RECT *rectangles,
                              u32 flags, u32 colour, f32 depth, u32 stencil);

// FUNCTION: LEGOBATMAN 0x006ea3e0
void NuMovieGrabClear(u32 flags, u32 color, f32 z) {
  i32 mode = g_unk029dcc24;
  u32 f = 0;
  if (mode != 4 || (Unk006ea580Surface *)g_unk029dcc28 != 0) {
    if (flags & 0x100)
      f = 1;
  }
  if (mode != 4 || g_unk029dcc2c != 0) {
    if (flags & 0x200)
      f |= 6;
    if (flags & 0x800)
      f |= 4;
  }
  if (flags != 0) {
    PCDeviceClear(0, 0, f,
                  ((color & 0xff) << 16) + ((color >> 16) & 0xff) +
                      (color & 0xff000000) + (color & 0xff00),
                  z, 0);
    mode = g_unk029dcc24;
  }
  if (mode > 0) {
    if (mode > 2) {
      if (mode == 4 && (Unk006ea580Surface *)g_unk029dcc28 != 0) {
        ((Unk006ea3e0Surface *)(Unk006ea580Surface *)g_unk029dcc28)->f34 =
            nuapi.frame_count;
        return;
      }
    } else {
      ((CD3DCore *)&g_d3dCoreGrab)->FUN_0052b0e0(mode == 2);
    }
  }
}

struct Unk006ea520Obj {
  char pad0[0x30];
  i32 f30;
};
// GLOBAL: LEGOBATMAN 0x009a2194
extern i32 g_unk_009a2194;
struct nueffecttex_s;
extern nueffecttex_s *g_unk029dcc08;
void FUN_006ea4b0(Unk006ea520Obj *obj);

struct CD3DCoreStretch2 {
  void FUN_0052d240(GRAPHICS_RENDER_TEXTURE *texture);
};
struct CD3DCoreStretch {
  void FUN_0052d320(GRAPHICS_RENDER_TEXTURE *texture);
};
void Unk_006e40d0(...);

// FUNCTION: LEGOBATMAN 0x006ea4b0
void FUN_006ea4b0(Unk006ea520Obj *obj) {
  switch (g_unk029dcc24) {
  case 1:
  case 2:
    if (obj != 0)
      obj->f30 = nuapi.frame_count;
    ((CD3DCoreStretch2 *)&g_d3dCoreGrab)
        ->FUN_0052d240((GRAPHICS_RENDER_TEXTURE *)obj);
    return;
  case 3:
    if (obj != 0)
      obj->f30 = nuapi.frame_count;
    ((CD3DCoreStretch *)&g_d3dCoreGrab)
        ->FUN_0052d320((GRAPHICS_RENDER_TEXTURE *)obj);
    return;
  case 4:
    Unk_006e40d0(obj);
    return;
  default:
    Unk_006e40d0(obj);
  }
}

// FUNCTION: LEGOBATMAN 0x006ea520
void FUN_006ea520(i32 v) {
  if (g_unk_009a2194 == v) {
    if (v != -1) {
      return;
    }
  } else if (v != -1) {
    g_unk_009a2194 = v;
  }
  if ((Unk006ea520Obj *)g_unk029dcc08 != 0) {
    ((Unk006ea520Obj *)g_unk029dcc08)->f30 = nuapi.frame_count;
  }
  FUN_006ea4b0((Unk006ea520Obj *)g_unk029dcc08);
}

// FUNCTION: LEGOBATMAN 0x006ea560
void FUN_006ea560(char flag) {
  ((CD3DCore *)&g_d3dCoreGrab)->FUN_0052bb00(flag, flag, 0);
}

// FUNCTION: LEGOBATMAN 0x006ea580
void Unk_006ea580(i32 *width, i32 *height) {
  if (g_unk029dcc24 > 0) {
    if (g_unk029dcc24 > 3) {
      if (g_unk029dcc24 == 4) {
        *width = ((Unk006ea580Surface *)g_unk029dcc28)->width;
        *height = ((Unk006ea580Surface *)g_unk029dcc28)->height;
        return;
      }
    } else {
      *width = g_d3dCoreGrab.parameters.back_buffer_width;
      *height = g_d3dCoreGrab.parameters.back_buffer_height;
      return;
    }
  }
  Unk_006e40d0();
  *height = 0;
  *width = 0;
}

struct PC_EFFECT_SURFACE {
  void Reset();
};
extern PC_EFFECT_SURFACE g_unk029dddd0;
extern PC_EFFECT_SURFACE g_unk029ddd94;

// FUNCTION: LEGOBATMAN 0x006ea5f0
void FUN_006ea5f0(void) {
  g_unk029dddd0.Reset();
  g_unk029ddd94.Reset();
}

// FUNCTION: LEGOBATMAN 0x006ea610
void Unk_006ea610(void) {}

// FUNCTION: LEGOBATMAN 0x006ea620
void FUN_006ea620(void) { ((CD3DCore *)&g_d3dCoreGrab)->FUN_0052b1c0(); }

// FUNCTION: LEGOBATMAN 0x006ea630
void Unk_006ea630(void) {}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006ea640
void NuRndrShadowDirCol(const NUVEC *direction, u32 colour, f32 near_distance,
                        f32 far_distance) {
  (*(union PC_HG_SHADOW_STATE *)&g_rndr_29dcc34).direction = *direction;
  g_rndr_29f4628 = near_distance;
  g_rndr_29f462c = far_distance;
  g_rndr_299658c = ((colour >> 1) & 0x007f7f7fu) + (colour & 0xff000000u) * 2u;
}

// TCS layout, from saga-pc nu2api/nustencilshadows_PC.h
struct PC_HG_SHADOW_PACKET { // size 0x68
  NUMTX matrix;              // 0x00
  void *ellipse;             // 0x40
  void *cylinder;            // 0x44
  void *third_shape;         // 0x48
  i32 state0;                // 0x4c
  i32 state1;                // 0x50
  i32 state2;                // 0x54
  i32 state_byte;            // 0x58
  f32 near_value;            // 0x5c
  f32 far_value;             // 0x60
  u8 ellipse_count;          // 0x64
  u8 cylinder_count;         // 0x65
  u8 third_count;            // 0x66
  u8 sequence;               // 0x67
};

// GLOBAL: LEGOBATMAN 0x029f4624
extern i32 PCShadowPacketSequence;

struct PC_HG_SHADOW_PACKET PCShadowPackets[280];

// GLOBAL: LEGOBATMAN 0x029f4630
extern i32 PCShadowPacketCount;

// GLOBAL: LEGOBATMAN 0x029dcc50
extern i32 g_unk029dcc50;
extern "C" void PCDeviceReleaseTexture(void **texture);
struct UnkIBuf;
extern UnkIBuf *g_unk029dcc44;

extern "C" void PCDeviceDrawPrimitiveUPPc(i32 type, u32 count, void *data,
                                          u32 stride);
// GLOBAL: LEGOBATMAN 0x029f4634
extern i32 g_unk029f4634;
// GLOBAL: LEGOBATMAN 0x029f4638
extern u32 g_unk029f4638;
// GLOBAL: LEGOBATMAN 0x029f463c
extern u32 g_unk029f463c;
extern u32 *g_unk029e3c58;
extern i32 *g_unk029ee870;

extern "C" void PCDeviceSetVertexShader(struct IDirect3DVertexShader9 *shader);
extern "C" void PCDeviceSetPixelShader(struct IDirect3DPixelShader9 *shader);
extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
extern "C" void PCDeviceSetTexture(u32 stage, void *texture);
extern "C" void PCDeviceSetTextureStageState(u32 stage, u32 type, u32 value);
extern "C" void PCDeviceSetVertexDeclaration(void *decl);
extern "C" void PCDeviceSetStreamSource(u32 stream, void *buffer, u32 offset,
                                        u32 stride);
extern "C" void PCDeviceDrawPrimitive(i32 type, u32 start, u32 count);
MovieVB *g_unk029dcc30_vb;

// FUNCTION: LEGOBATMAN 0x006ea690
void MovieGrab_CreateQuadVB() {
  MovieVtx *v;
  if (g_unk029dcc30_vb) {
    g_unk029dcc30_vb->vtbl->Release(g_unk029dcc30_vb);
    g_unk029dcc30_vb = 0;
  }
  PCDeviceCreateVertexBuffer(0x70, 0, 0, 1, &g_unk029dcc30_vb);
  if (g_unk029dcc30_vb->vtbl->Lock(g_unk029dcc30_vb, 0, 0, (void **)&v, 0) >=
      0) {
    v[0].x = 0.0f;
    v[0].y = 0.0f;
    v[0].z = 0.5f;
    v[0].rhw = 1.0f;
    v[0].color = 0x80000000;
    v[1].x = (f32)g_d3dCoreGrab.parameters.back_buffer_width;
    v[1].y = 0.0f;
    v[1].z = 0.5f;
    v[1].rhw = 1.0f;
    v[1].color = 0x80000000;
    v[2].x = (f32)g_d3dCoreGrab.parameters.back_buffer_width;
    v[2].y = (f32)g_d3dCoreGrab.parameters.back_buffer_height;
    v[2].z = 0.5f;
    v[2].rhw = 1.0f;
    v[2].color = 0x80000000;
    v[3].x = 0.0f;
    v[3].y = (f32)g_d3dCoreGrab.parameters.back_buffer_height;
    v[3].z = 0.5f;
    v[3].rhw = 1.0f;
    v[3].color = 0x80000000;
    g_unk029dcc30_vb->vtbl->Unlock(g_unk029dcc30_vb);
  }
}

// FUNCTION: LEGOBATMAN 0x006ea7e0
void MovieGrab_SetupQuadState() {
  PCDeviceSetVertexShader(0);
  PCDeviceSetPixelShader(0);
  PCDeviceSetRenderState(0xe, 0);
  PCDeviceSetRenderState(0x89, 0);
  PCDeviceSetRenderState(0x1d, 0);
  PCDeviceSetTexture(0, 0);
  PCDeviceSetTextureStageState(0, 1, 2);
  PCDeviceSetTextureStageState(0, 2, 0);
  PCDeviceSetTextureStageState(0, 4, 2);
  PCDeviceSetTextureStageState(0, 5, 0);
  PCDeviceSetTextureStageState(1, 1, 1);
  PCDeviceSetTextureStageState(1, 4, 1);
  PCDeviceSetRenderState(0x34, 1);
  PCDeviceSetRenderState(0xb9, 0);
  PCDeviceSetRenderState(0x38, 6);
  PCDeviceSetRenderState(0x37, 2);
  PCDeviceSetRenderState(0x35, 2);
  PCDeviceSetRenderState(0x36, 2);
  PCDeviceSetRenderState(0x39, 0);
  PCDeviceSetRenderState(0x3a, 0xff);
  PCDeviceSetRenderState(0x3b, 0xff);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0x1b, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0xab, 1);
  PCDeviceSetRenderState(0x13, 8);
  PCDeviceSetRenderState(0x14, 7);
  PCDeviceSetVertexDeclaration(((void *)g_d3dCoreGrab.counts[8]));
  PCDeviceSetStreamSource(0, g_unk029dcc30_vb, 0, 0x1c);
  PCDeviceDrawPrimitive(6, 0, 2);
}

// FUNCTION: LEGOBATMAN 0x006ea930
void FUN_006ea930() {
  PCDeviceDrawPrimitiveUPPc(4, g_unk029f4634 / 3, (char *)g_unk029f4638, 0xc);
  for (u32 i = 0; i < g_unk029f463c; i++) {
    PCDeviceDrawPrimitiveUPPc(6, g_unk029ee870[i] - 2,
                              (char *)g_unk029f4638 + g_unk029e3c58[i] * 12,
                              0x48);
  }
}

extern "C" void PCDeviceSetWorldIdentity(void);
extern void *g_unk029dcc40;
extern void *g_unk029dcc40;
void FUN_00727880(i32 a, i32 b);

// FUNCTION: LEGOBATMAN 0x006ea9b0
void FUN_006ea9b0() {
  if (!g_PCSettings.shadows_enabled || g_PCSettings.f45c != 1 ||
      !PCShadowPacketCount) {
    PCShadowPacketCount = 0;
    g_unk029f4634 = 0;
    g_unk029f463c = 0;
    return;
  }
  FUN_00727880(0x80, 0);
  PCDeviceSetVertexShader(0);
  PCDeviceSetPixelShader(0);
  PCDeviceSetTexture(0, 0);
  PCDeviceSetWorldIdentity();
  PCDeviceSetVertexDeclaration(g_unk029dcc40);
  PCDeviceSetRenderState(0xe, 0);
  PCDeviceSetRenderState(7, 1);
  PCDeviceSetRenderState(0x17, 4);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 1);
  PCDeviceSetRenderState(0x13, 1);
  PCDeviceSetRenderState(0x14, 2);
  ((CD3DCore *)&g_d3dCoreGrab)->FUN_0052bb00(1, 1, 0);
  PCDeviceSetRenderState(0x34, 1);
  PCDeviceSetRenderState(0xb9, 0);
  PCDeviceSetRenderState(0x38, 8);
  PCDeviceSetRenderState(0x37, 1);
  PCDeviceSetRenderState(0x35, 1);
  PCDeviceSetRenderState(0x36, 1);
  PCDeviceSetRenderState(0x39, 0xff);
  PCDeviceSetRenderState(0x3a, 0xff);
  PCDeviceSetRenderState(0x3b, 0xff);
  PCDeviceSetRenderState(0x16, 2);
  PCDeviceSetRenderState(0x36, 4);
  FUN_006ea930();
  PCDeviceSetRenderState(0x16, 3);
  PCDeviceSetRenderState(0x36, 5);
  FUN_006ea930();
  PCDeviceSetRenderState(0x1b, 0);
  ((CD3DCore *)&g_d3dCoreGrab)->FUN_0052bb00(0, 0, 0);
  MovieGrab_SetupQuadState();
  PCDeviceSetRenderState(7, 1);
  PCDeviceSetRenderState(0x34, 0);
  PCDeviceSetRenderState(0xe, 1);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(0x16, 3);
  g_unk029f463c = 0;
  g_unk029f4634 = 0;
  PCShadowPacketCount = 0;
}

// FUNCTION: LEGOBATMAN 0x006eab50
void FUN_006eab50() { PCDeviceReleaseTexture((void **)&g_unk029dcc44); }

void MovieGrab_CreateQuadVB(void);

// FUNCTION: LEGOBATMAN 0x006eab60
void MovieReleaseTextureAndFinish() {
  PCDeviceReleaseTexture((void **)&g_unk029dcc44);
  MovieGrab_CreateQuadVB();
}

// FUNCTION: LEGOBATMAN 0x006eab80
void FUN_006eab80(i32 v) { g_unk029dcc50 = v; }

// FUNCTION: LEGOBATMAN 0x006eab90
void Unk_006eab90(void) { Unk_006e40d0(); }

// FUNCTION: LEGOBATMAN 0x006eaba0
void Unk_006eaba0(void) { Unk_006e40d0(); }

// FUNCTION: LEGOBATMAN 0x006eabb0
void Unk_006eabb0(void) { Unk_006e40d0(); }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006eabc0
void PCEnqueueHierarchyShadowGroup(NUMTX *matrix, void *ellipse,
                                   i32 ellipse_count, void *cylinder,
                                   i32 cylinder_count, void *third,
                                   i32 third_count) {
  if (PCShadowPacketCount >= 280) {
    return;
  }
  PCShadowPackets[PCShadowPacketCount].near_value = g_rndr_29f4628;
  PCShadowPackets[PCShadowPacketCount].far_value = g_rndr_29f462c;
  PCShadowPackets[PCShadowPacketCount].state0 =
      (*(union PC_HG_SHADOW_STATE *)&g_rndr_29dcc34).state0;
  PCShadowPackets[PCShadowPacketCount].state1 =
      (*(union PC_HG_SHADOW_STATE *)&g_rndr_29dcc34).state1;
  PCShadowPackets[PCShadowPacketCount].state2 =
      (*(union PC_HG_SHADOW_STATE *)&g_rndr_29dcc34).state2;
  PCShadowPackets[PCShadowPacketCount].state_byte = ((i8 *)&g_rndr_299658c)[3];
  PCShadowPackets[PCShadowPacketCount].matrix = *matrix;
  PCShadowPackets[PCShadowPacketCount].ellipse = ellipse;
  PCShadowPackets[PCShadowPacketCount].ellipse_count = (u8)ellipse_count;
  PCShadowPackets[PCShadowPacketCount].cylinder = cylinder;
  PCShadowPackets[PCShadowPacketCount].cylinder_count = (u8)cylinder_count;
  PCShadowPackets[PCShadowPacketCount].third_shape = third;
  PCShadowPackets[PCShadowPacketCount].third_count = (u8)third_count;
  PCShadowPackets[PCShadowPacketCount].sequence = (u8)PCShadowPacketSequence;
  ++PCShadowPacketCount;
  ++PCShadowPacketSequence;
}

struct Unk6eaf10 {
  i32 f0;
  i32 f4;
  char pad8[2];
  i16 fa;
  i32 fc;
  i16 f10;
  char pad12[6];
  i16 f18;
  i16 f1a;
  char pad1c[4];
  i16 f20;
};

struct Unk6eac90Group {
  void *ellipse;
  void *cylinder;
  void *third;
  u8 ellipse_count;
  u8 cylinder_count;
  u8 third_count;
  u8 joint;
};
struct Unk6eac90Obj {
  char pad0[0x19c];
  Unk6eac90Group *groups;
  u8 disabled;
};
// GLOBAL: LEGOBATMAN 0x009a727c
extern i32 g_unk009a727c;

// FUNCTION: LEGOBATMAN 0x006eac90
void FUN_006eac90(Unk6eac90Obj *obj, NUMTX *parent, NUMTX *base, u8 *remap) {
  if (g_PCSettings.shadows_enabled != 0 && g_PCSettings.f45c == 1) {
    Unk6eac90Group *g = obj->groups;
    if (g != NULL && obj->disabled == 0 && g->joint != 0xff) {
      do {
        if (PCShadowPacketCount < 0x118 && g_unk009a727c != 0) {
          NUMTX tmp;
          if (remap != NULL)
            NuMtxMulVU0(&tmp, &base[remap[g->joint]], parent);
          else
            NuMtxMulVU0(&tmp, &base[g->joint], parent);
          PCEnqueueHierarchyShadowGroup(&tmp, g->ellipse, g->ellipse_count,
                                        g->cylinder, g->cylinder_count,
                                        g->third, g->third_count);
          currentScene.clear_flags = 1;
        }
        g++;
      } while (g->joint != 0xff);
    }
  }
}
// GLOBAL: LEGOBATMAN 0x029f4018
extern UnkAnimSceneList PCDisplaySceneList;

// FUNCTION: LEGOBATMAN 0x006ead80
u8 *Unk_006ead80(void) { return ((u8 *)&PCDisplaySceneList.particles); }

// GLOBAL: LEGOBATMAN 0x029ee87c
extern i32 g_unk029ee87c;
// GLOBAL: LEGOBATMAN 0x029dcac4
extern i32 g_unk029dcac4;
struct DLVertexGroupCursor;
// GLOBAL: LEGOBATMAN 0x029f3d18
extern DLVertexGroupCursor *NuDisplayListStreamCursor;
// GLOBAL: LEGOBATMAN 0x00b05ffc
extern char g_unk00b05ffc[];
void Unk_006e40e0(void);

// FUNCTION: LEGOBATMAN 0x006ead90
void Unk_006ead90(void) {
  (*(u32 ***)&NuDisplayListStreamCursor) = (u32 **)g_unk00b05ffc;
  g_unk029ee87c = g_unk029dcac4;
}

// FUNCTION: LEGOBATMAN 0x006eadb0
u32 **Unk_006eadb0(void) {
  *(*(u32 ***)&NuDisplayListStreamCursor) =
      (u32 *)(((u32) * (*(u32 ***)&NuDisplayListStreamCursor) + 15) & ~15);
  return (*(u32 ***)&NuDisplayListStreamCursor);
}

// FUNCTION: LEGOBATMAN 0x006eadd0
i32 Unk_006eadd0(void) { return g_unk029ee87c; }

// FUNCTION: LEGOBATMAN 0x006eade0
void NuDisplayListCheckStreamOverflow(void) {
  if ((u32) * (*(u32 ***)&NuDisplayListStreamCursor) > (u32)g_unk029ee87c) {
    Unk_006e40e0();
  }
}

struct Unk006eae00Obj {
  i32 f0;
  i32 f4;
};

// FUNCTION: LEGOBATMAN 0x006eae00
static __declspec(noinline) void Unk_006eae00(Unk006eae00Obj *o, i32 v) {
  o->f4 = v;
}

// Keeps Unk_006eae00 alive and static; the exe has no reference to it.
void Unk_InlineUser_006eae00(Unk006eae00Obj *o, i32 v) { Unk_006eae00(o, v); }

struct Unk006eae10Obj {
  u8 f0;
  u8 f1;
};

// FUNCTION: LEGOBATMAN 0x006eae10
static __declspec(noinline) void Unk_006eae10(Unk006eae10Obj *o) { o->f1 = 3; }

// Keeps Unk_006eae10 alive and static; the exe has no reference to it.
void Unk_InlineUser_006eae10(Unk006eae10Obj *o) { Unk_006eae10(o); }

// FUNCTION: LEGOBATMAN 0x006eae20
static __declspec(noinline) void Unk_006eae20(Unk006eae10Obj *o) { o->f1 = 0; }

// Keeps Unk_006eae20 alive and static; the exe has no reference to it.
void Unk_InlineUser_006eae20(Unk006eae10Obj *o) { Unk_006eae20(o); }

// FUNCTION: LEGOBATMAN 0x006eae30
static __declspec(noinline) void Unk_006eae30(Unk006eae10Obj *o) { o->f1 = 1; }

// Keeps Unk_006eae30 alive and static; the exe has no reference to it.
void Unk_InlineUser_006eae30(Unk006eae10Obj *o) { Unk_006eae30(o); }

// FUNCTION: LEGOBATMAN 0x006eae40
static __declspec(noinline) void Unk_006eae40(Unk006eae10Obj *o) { o->f1 = 4; }

// Keeps Unk_006eae40 alive and static; the exe has no reference to it.
void Unk_InlineUser_006eae40(Unk006eae10Obj *o) { Unk_006eae40(o); }

struct PcDlItem { // size 0x10
  u8 type;        // 0x0
  u8 id;          // 0x1
  u8 pad2[2];
  void *next; // 0x4
  u32 data[2];
};

static __forceinline void PcItemSetOpCases(PcDlItem *item, u8 op) {
  switch (op) {
  case 3:
    item->id = 3;
    break;
  case 0:
    item->id = 0;
    break;
  case 1:
    item->id = 1;
    break;
  case 4:
    item->id = 4;
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x006eae50
static __declspec(noinline) void PcItemSetOp(PcDlItem *item, u8 op) {
  PcItemSetOpCases(item, op);
}

// Keeps PcItemSetOp alive and static; the exe has no reference to it.
void Unk_InlineUser_006eae50(PcDlItem *item, u8 *op) {
  PcItemSetOp(item, op[0]);
  PcItemSetOp(item + 1, op[1]);
}

// FUNCTION: LEGOBATMAN 0x006eaec0
static __declspec(noinline) void PcItemInit(PcDlItem *item, u8 type, u8 op,
                                            void *next) {
  item->type = type;
  item->next = next;
  PcItemSetOpCases(item, op);
}

struct PcDlStream {
  u8 pad0[0x24];
  PcDlItem *cursor; // 0x24
};

// FUNCTION: LEGOBATMAN 0x006eae90
static __declspec(noinline) PcDlItem *PcStreamAdd(PcDlStream *s, u8 type,
                                                  void *next) {
  s->cursor->type = type;
  s->cursor->id = 3;
  s->cursor->next = next;
  s->cursor++;
  return s->cursor - 1;
}

// Keeps PcStreamAdd alive and static; the exe has no reference to it.
void Unk_InlineUser_006eae90(PcDlStream *s, u8 *type, void **next) {
  PcStreamAdd(s, type[0], next[0]);
  PcStreamAdd(s + 1, type[1], next[1]);
}

// Keeps PcItemInit alive and static; the exe has no reference to it.
void Unk_InlineUser_006eaec0(PcDlItem *item, u8 *op, void **next) {
  PcItemInit(item, op[0], op[1], next[0]);
  PcItemInit(item + 1, op[2], op[3], next[1]);
}

// FUNCTION: LEGOBATMAN 0x006eaf10
void NuDisplayListResetStateCache(struct nurndrlibstate_s *state) {
  Unk6eaf10 *o = (Unk6eaf10 *)state;
  o->f0 = 0;
  o->f4 = -1;
  o->fc = -1;
  o->f10 = -1;
  o->f18 = -1;
  o->f1a = -1;
  o->fa = -1;
  o->f20 = -1;
}
// write it here

// FUNCTION: LEGOBATMAN 0x006eaf40
void Unk_006eaf40(void) {}

// FUNCTION: LEGOBATMAN 0x006eaf50
void NuRndrSetAmbientLightPS(NUVEC *colour) {
  render_state.ambient_intensity.x = colour->x;
  render_state.ambient_intensity.y = colour->y;
  render_state.ambient_intensity.z = colour->z;
  render_state.global_id++;
  render_state.lights_id++;
  render_state.light_packet_cache = 0;
}

struct SpecState {
  numtx_s mtx;
  NUVEC colour;
  NUVEC direction;
};

struct numtx_s;
numtx_s *NuCameraGetViewportMtx(void);

// FUNCTION: LEGOBATMAN 0x006eaf90
void NuRndrSetDirectionalLightsPS(nuvec_s *a0, nuvec_s *a1, nuvec_s *a2,
                                  nuvec_s *a3, nuvec_s *a4, nuvec_s *a5) {
  void *vp = (void *)NuCameraGetViewportMtx();
  render_state.light_intensity[0] = *a1;
  render_state.light_intensity[1] = *a3;
  render_state.light_intensity[2] = *a5;
  NuVecMtxRotate(&render_state.light_direction[0], a0, (numtx_s *)vp);
  NuVecMtxRotate(&render_state.light_direction[1], a2, (numtx_s *)vp);
  NuVecMtxRotate(&render_state.light_direction[2], a4, (numtx_s *)vp);
  NuVecNorm(&render_state.light_direction[0], &render_state.light_direction[0]);
  NuVecNorm(&render_state.light_direction[1], &render_state.light_direction[1]);
  NuVecNorm(&render_state.light_direction[2], &render_state.light_direction[2]);
  ++render_state.global_id;
  ++render_state.lights_id;
  render_state.light_packet_cache = 0;
}

// FUNCTION: LEGOBATMAN 0x006eb080
void FUN_006eb080(nuvec_s *a0, nuvec_s *a1, nuvec_s *a2, nuvec_s *a3,
                  nuvec_s *a4, nuvec_s *a5) {
  void *vp = (void *)NuCameraGetViewportMtx();
  render_state.light_intensity2[0] = *a1;
  render_state.light_intensity2[1] = *a3;
  render_state.light_intensity2[2] = *a5;
  NuVecMtxRotate(&render_state.light_direction2[0], a0, (numtx_s *)vp);
  NuVecMtxRotate(&render_state.light_direction2[1], a2, (numtx_s *)vp);
  NuVecMtxRotate(&render_state.light_direction2[2], a4, (numtx_s *)vp);
  NuVecNorm(&render_state.light_direction2[0],
            &render_state.light_direction2[0]);
  NuVecNorm(&render_state.light_direction2[1],
            &render_state.light_direction2[1]);
  NuVecNorm(&render_state.light_direction2[2],
            &render_state.light_direction2[2]);
  ++render_state.global_id;
  ++render_state.lights_id;
  render_state.light_packet_cache = 0;
}

struct Unk_b1038c {
  nuvec_s pos;
  f32 invw;
};

// FUNCTION: LEGOBATMAN 0x006eb170
i32 FUN_006eb170(nuvec4_s *position, nuvec_s *colour, u32 count) {
  numtx_s *vp = (numtx_s *)NuCameraGetViewportMtx();
  render_state.unknown_1d8 = (u8)count;
  NuMemCpy(render_state.light_colours, colour, count * sizeof(nuvec_s));
  for (u32 i = 0; i != count; i++) {
    NuVecMtxTransform((nuvec_s *)&render_state.lights[i].pos,
                      (nuvec_s *)&position[i], vp);
    render_state.lights[i].invw = 1.0f / position[i].w;
  }
  ++render_state.global_id;
  ++render_state.lights_id;
  render_state.light_packet_cache = 0;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006eb200
void FUN_006eb200(nuvec4_s *position, nuvec4_s *direction, nuvec_s *colour) {
  numtx_s *vp = (numtx_s *)NuCameraGetViewportMtx();
  render_state.unknown_150 = *colour;
  NuVecMtxTransform((nuvec_s *)&render_state.unknown_15c, (nuvec_s *)position,
                    vp);
  NuVecMtxRotate(&render_state.unknown_16c, (nuvec_s *)direction, vp);
  render_state.unknown_168 = 1.0f / position->w;
  render_state.unknown_178 = direction->w;
  ++render_state.global_id;
  ++render_state.lights_id;
  render_state.light_packet_cache = 0;
}

// FUNCTION: LEGOBATMAN 0x006eb280
i32 NuRndrStateSetSpecularLight(const numtx_s *matrix, const NUVEC *colour) {
  (*(SpecState *)&render_state.specular_mtx).mtx = *matrix;
  (*(SpecState *)&render_state.specular_mtx).colour = *colour;
  ++render_state.global_id;
  ++render_state.lights_id;
  render_state.light_packet_cache = 0;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006eb2d0
void NuRndrStateSetSpecularLightEx(const NUVEC *direction,
                                   const numtx_s *matrix, const NUVEC *colour) {
  (*(SpecState *)&render_state.specular_mtx).mtx = *matrix;
  (*(SpecState *)&render_state.specular_mtx).colour = *colour;
  (*(SpecState *)&render_state.specular_mtx).direction = *direction;
  ++render_state.global_id;
  ++render_state.lights_id;
  render_state.light_packet_cache = 0;
}

struct DLVertexGroupCursor {
  union {
    u32 addr;
    u32 *u32_ptr;
    f32 *f32_ptr;
    void *void_ptr;
  };
};

// The render state as 0x006eb680 and 0x006eb840 see it.
struct DLVertexGroupSource {
  u8 count;
  u8 pad1;
  u8 flags;
  u8 pad3;
  i8 *values;
};

extern void *nuspecial_vertex_states;

// GLOBAL: LEGOBATMAN 0x029f3f74
extern i32 PS2_REZ_W;
// GLOBAL: LEGOBATMAN 0x029f3f78
extern i32 PS2_REZ_H;
numtx_s *NuCameraGetScissorMtx(void);
void NuVpGetPosition2(f32 *x, f32 *y);
void NuVpGetSize2(f32 *width, f32 *height);

// FUNCTION: LEGOBATMAN 0x006eb340
void FUN_006eb340(void) {
  f32 *scissor = (f32 *)NuCameraGetScissorMtx();
  render_state.camera_matrix = *NuCameraGetViewportMtx();
  render_state.projection_m00 = scissor[0];
  render_state.projection_m11 = scissor[5];
  render_state.projection_m22 = scissor[10];
  render_state.projection_m23 = scissor[11];
  render_state.projection_m32 = scissor[14];
  render_state.projection_m33 = scissor[15];
  NuVpGetPosition2(&render_state.viewport[0], &render_state.viewport[1]);
  NuVpGetSize2(&render_state.viewport[2], &render_state.viewport[3]);
  {
    f64 sx = (f64)PS2_REZ_W / 640.0;
    render_state.global_id += 1;
    render_state.camera_id += 1;
    render_state.camera_packet_cache = 0;
    render_state.viewport[0] *= sx;
    render_state.viewport[2] *= sx;
  }
  {
    f64 sy = (f64)PS2_REZ_H / 224.0;
    render_state.viewport[1] *= sy;
    render_state.viewport[3] *= sy;
  }
}

// FUNCTION: LEGOBATMAN 0x006eb420
void FUN_006eb420(i32 value) {
  render_state.fog_state_word = value;
  render_state.global_id += 1;
  render_state.fog_id += 1;
  render_state.fog_packet_cache = 0;
}

struct Unk6eb4c0Out {
  MovieVec pos;
  MovieVec a[3];
  MovieVec b[3];
  MovieVec c[3];
  MovieVec d[3];
  numtx_s mtx;
  NUVEC t;
};
struct Unk6eb4c0Src {
  u8 pad0[0x28];
  NUVEC pos;  // 0x28
  NUVEC b[3]; // 0x34
  NUVEC a[3]; // 0x58
  NUVEC d[3]; // 0x7c
  NUVEC c[3]; // 0xa0
  u8 pad_c4[0x180 - 0xc4];
  numtx_s mtx; // 0x180
  NUVEC t;     // 0x1c0
};

// FUNCTION: LEGOBATMAN 0x006eb450
i32 Unk_006eb450(void) { return render_state.fog_state_word; }

// FUNCTION: LEGOBATMAN 0x006eb460
void NuRndrStateSetFogState(f32 near_distance, f32 far_distance, u32 colour,
                            f32 density, f32 a, f32 b) {
  render_state.fog_values[0] = near_distance;
  render_state.fog_values[1] = far_distance;
  render_state.fog_colour = colour;
  render_state.unknown_260[0] = density;
  render_state.fog_packet_cache = 0;
  render_state.unknown_260[1] = a;
  render_state.unknown_260[2] = b;
  ++render_state.global_id;
  ++render_state.fog_id;
}

// FUNCTION: LEGOBATMAN 0x006eb4c0
void *FUN_006eb4c0(NUGLOBALRNDRSTATE *g) {
  Unk6eb4c0Src *o = (Unk6eb4c0Src *)g;
  NuDisplayListStreamCursor->addr =
      (NuDisplayListStreamCursor->addr + 0xf) & ~0xfU;
  DLVertexGroupCursor *cursor = NuDisplayListStreamCursor;
  Unk6eb4c0Out *out = (Unk6eb4c0Out *)cursor->void_ptr;
  cursor->addr += sizeof(Unk6eb4c0Out);
  out->pos.x = o->pos.x;
  out->pos.y = o->pos.y;
  out->pos.z = o->pos.z;
  out->pos.w = 1.0f;
  i32 i;
  for (i = 0; i != 3; i++) {
    out->a[i].x = o->a[i].x;
    out->a[i].y = o->a[i].y;
    out->a[i].z = o->a[i].z;
    out->a[i].w = 1.0f;
    out->b[i].xyz = o->b[i];
    out->b[i].w = 1.0f;
  }
  for (i = 0; i != 3; i++) {
    out->c[i].x = o->c[i].x;
    out->c[i].y = o->c[i].y;
    out->c[i].z = o->c[i].z;
    out->c[i].w = 1.0f;
    out->d[i].xyz = o->d[i];
    out->d[i].w = 1.0f;
  }
  out->mtx = o->mtx;
  out->t = o->t;
  return out;
}

// FUNCTION: LEGOBATMAN 0x006eb5c0
void *FUN_006eb5c0(NUGLOBALRNDRSTATE *o_) {
  char *o = (char *)o_;
  NuDisplayListStreamCursor->addr =
      (NuDisplayListStreamCursor->addr + 0xf) & ~0xfU;
  DLVertexGroupCursor *cursor = NuDisplayListStreamCursor;
  void *packet = cursor->void_ptr;
  *cursor->u32_ptr = *(u8 *)(o + 0x1d9);
  cursor->addr += sizeof(u32);
  f32 *&p = cursor->f32_ptr;
  f32 **c = &p;
  if (*(u8 *)(o + 0x1d9) != 0) {
    *(*c)++ = *(f32 *)(o + 0x1dc);
  } else {
    *(*c)++ = 1.0f;
  }
  if (*(u8 *)(o + 0x1da) != 0) {
    *(*c)++ = *(f32 *)(o + 0x1e4);
    *(*c)++ = *(f32 *)(o + 0x1e8);
    *(*c)++ = *(f32 *)(o + 0x1ec);
  } else {
    *(*c)++ = 1.0f;
    *(*c)++ = 1.0f;
    *(*c)++ = 1.0f;
  }
  return packet;
}

// FUNCTION: LEGOBATMAN 0x006eb650
void *FUN_006eb650(NUGLOBALRNDRSTATE *o_) {
  char *o = (char *)o_;
  NuDisplayListStreamCursor->addr =
      (NuDisplayListStreamCursor->addr + 0xf) & ~0xfU;
  DLVertexGroupCursor *cursor = NuDisplayListStreamCursor;
  void *packet = cursor->void_ptr;
  *cursor->u32_ptr = *(u32 *)(o + 0x280);
  cursor->addr += sizeof(u32);
  return packet;
}

// FUNCTION: LEGOBATMAN 0x006eb680
void *FUN_006eb680(NUGLOBALRNDRSTATE *o) {
  NUGLOBALRNDRSTATE *state = (NUGLOBALRNDRSTATE *)o;
  DLVertexGroupCursor *cursor;
  void *packet;
  f32 *field;
  NuDisplayListStreamCursor->addr =
      (NuDisplayListStreamCursor->addr + 0xf) & ~0xfU;
  cursor = NuDisplayListStreamCursor;
  packet = cursor->void_ptr;
  *cursor->u32_ptr = state->fog_state_word;
  cursor->addr += sizeof(u32);
  if (state->fog_state_word != 0) {
    *cursor->u32_ptr = state->fog_colour;
    cursor->addr += sizeof(u32);
    field = cursor->f32_ptr;
    *field = state->fog_values[0];
    cursor->void_ptr = field + 1;
    field = cursor->f32_ptr;
    *field = state->fog_values[1];
    cursor->void_ptr = field + 1;
    field = cursor->f32_ptr;
    *field = state->unknown_260[0];
    cursor->void_ptr = field + 1;
    field = cursor->f32_ptr;
    *field = state->unknown_260[1];
    cursor->void_ptr = field + 1;
    field = cursor->f32_ptr;
    *field = state->unknown_260[2];
    cursor->void_ptr = field + 1;
  }
  return packet;
}

// FUNCTION: LEGOBATMAN 0x006eb710
void *DisplayListBuildVertexGroupPacket(void *unused) {
  DLVertexGroupCursor *cursor;
  u32 *packet;
  f32 *output;
  i8 *values;
  i32 i;

  if (((DLVertexGroupSource *)nuspecial_vertex_states) != 0) {
    NuDisplayListStreamCursor->addr =
        (NuDisplayListStreamCursor->addr + 0xf) & ~0xfU;
    cursor = NuDisplayListStreamCursor;
    packet = cursor->u32_ptr;
    *packet = ((DLVertexGroupSource *)nuspecial_vertex_states)->count;
    cursor->addr += sizeof(u32);
    *cursor->u32_ptr = ((DLVertexGroupSource *)nuspecial_vertex_states)->flags;
    cursor->addr += sizeof(u32);
    output = cursor->f32_ptr;
    cursor->addr +=
        ((((DLVertexGroupSource *)nuspecial_vertex_states)->count + 3) / 4) *
        0x10;
    values = ((DLVertexGroupSource *)nuspecial_vertex_states)->values;
    for (i = 0; i < ((DLVertexGroupSource *)nuspecial_vertex_states)->count;
         ++i) {
      *output++ = (f32)*values++;
    }
    return packet;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006eb810
void FUN_006eb810(NUGLOBALRNDRSTATE *p) {
  *p = render_state;
  p->fog_packet_cache = 0;
  p->camera_packet_cache = 0;
  p->light_packet_cache = 0;
  p->konst_packet_cache = 0;
}

// GLOBAL: LEGOBATMAN 0x029f3f14
extern i32 nuspecial_vertex_noffsets;
// GLOBAL: LEGOBATMAN 0x029f3f18
extern u32 nuspecial_vertex_offsets;

// FUNCTION: LEGOBATMAN 0x006eb7b0
u32 *NuDisplayListWriteVertexOffsets(void) {
  DLVertexGroupCursor *cursor;
  u32 *packet;

  if (nuspecial_vertex_noffsets > 0) {
    NuDisplayListStreamCursor->addr =
        (NuDisplayListStreamCursor->addr + 15) & ~15;
    cursor = NuDisplayListStreamCursor;
    packet = cursor->u32_ptr;
    *packet = nuspecial_vertex_noffsets;
    cursor->addr += 4;
    NuMemCpy(cursor->u32_ptr, (void *)nuspecial_vertex_offsets,
             nuspecial_vertex_noffsets * 16);
    cursor->addr += nuspecial_vertex_noffsets * 16;
    return packet;
  }
  return 0;
}

void FUN_006eb840(char *p);

// FUNCTION: LEGOBATMAN 0x006eb8a0
void FUN_006eb8a0(void) { FUN_006eb840((char *)&render_state); }

// GLOBAL: LEGOBATMAN 0x029960d0
extern NUMTX RndrStateTransform;

// FUNCTION: LEGOBATMAN 0x006eb8b0
u8 *Unk_006eb8b0(void) { return ((u8 *)&render_state); }

// FUNCTION: LEGOBATMAN 0x006eb8c0
void FUN_006eb8c0(void) {
  memset(&render_state, 0, 0x29c);
  NuMtxSetIdentity(&RndrStateTransform);
  NuMtxSetIdentity(&RndrStateScaledTransform);
  RndrStateTransformScale = 1.0f;
  render_state.global_id += 1;
  render_state.fog_id += 1;
  render_state.fog_state_word = 0;
  render_state.fog_packet_cache = 0;
  FUN_006eb340();
}

// FUNCTION: LEGOBATMAN 0x006eb920
void RndrStateSetConstAlphaTint(u8 a, u8 b, f32 c, nuvec_s *v_) {
  f32 *v = (f32 *)v_;
  render_state.const_alpha = c;
  render_state.const_alpha_enabled = a;
  render_state.const_tint_enabled = b;
  if (v) {
    render_state.const_tint.x = v[0];
    render_state.const_tint.y = v[1];
    render_state.const_tint.z = v[2];
  }
  i32 one = 1;
  render_state.global_id += one;
  render_state.konst_id += one;
  render_state.konst_packet_cache = 0;
}

struct NuRndrStateMtl {
  u8 pad0[0x30];
  NuRndrStateMtl *next; // 0x30
  u8 pad34[0x60 - 0x34];
  f32 transform_scale; // 0x60
  u8 pad64[0x99 - 0x64];
  u8 material_kind; // 0x99
};

// FUNCTION: LEGOBATMAN 0x006eb980
void NuRndrStateGetTransform(NUMTX *output, const NuRndrStateMtl *material) {
  const NuRndrStateMtl *selected = material;
  f32 scale;
  NUVEC scaling;

  if (selected->next != 0) {
    selected = selected->next;
  }
  if (selected->material_kind != 0x81 && selected->material_kind != 0x85) {
    *output = RndrStateTransform;
    return;
  }
  scale = selected->transform_scale != 0.0f ? selected->transform_scale : 1.0f;
  if (scale != RndrStateTransformScale) {
    RndrStateTransformScale = scale;
    RndrStateScaledTransform = RndrStateTransform;
    if (scale != 1.0f) {
      scaling.z = scale;
      scaling.y = scale;
      scaling.x = scale;
      NuMtxPreScale(&RndrStateScaledTransform, &scaling);
    }
  }
  *output = RndrStateScaledTransform;
}

// FUNCTION: LEGOBATMAN 0x006eba50
void NuRndrStateSetTransform(const NUMTX *matrix) {
  f32 temporary;

  RndrStateTransformScale = 1.0f;
  RndrStateTransform = *matrix;
  temporary = RndrStateTransform.m01;
  RndrStateTransform.m01 = RndrStateTransform.m10;
  RndrStateTransform.m10 = temporary;
  temporary = RndrStateTransform.m02;
  RndrStateTransform.m02 = RndrStateTransform.m20;
  RndrStateTransform.m20 = temporary;
  temporary = RndrStateTransform.m21;
  RndrStateTransform.m21 = RndrStateTransform.m12;
  RndrStateTransform.m12 = temporary;
  RndrStateScaledTransform = RndrStateTransform;
}

// FUNCTION: LEGOBATMAN 0x006eb840
void FUN_006eb840(char *p) {
  NUGLOBALRNDRSTATE *state = (NUGLOBALRNDRSTATE *)p;
  state->const_alpha_enabled = 0;
  state->const_tint_enabled = 0;
  state->fog_packet_cache = NULL;
  state->light_packet_cache = NULL;
  state->camera_packet_cache = NULL;
  state->konst_packet_cache = NULL;
  state->reflection_packet_cache = NULL;

  render_state.unknown_000 = 0;
  render_state.unknown_004 = -1;
  render_state.global_id = -1;
  memset(&render_state.lights_id, 0xff, sizeof(render_state.lights_id));
  memset(&render_state.camera_id, 0xff, sizeof(render_state.camera_id));
  memset(&render_state.fog_id, 0xff, sizeof(render_state.fog_id));
  memset(&render_state.konst_id, 0xff, sizeof(render_state.konst_id));
  memset(&render_state.unknown_020, 0xff, sizeof(render_state.unknown_020));
}
