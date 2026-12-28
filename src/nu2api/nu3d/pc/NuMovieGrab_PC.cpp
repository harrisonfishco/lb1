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
#include "cd3dcore_pc_unk.h"
#include "nupostfilter_pc_unk.h"
#include "pc_types.h"
#include "pcdevice_pc_unk.h"
#include <stdio.h>
#include <windows.h>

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
extern MovieGrabThreads g_movieGrabThreads;
i32 FUN_006e8f40(i32 n, i32 *handles);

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
    g_movieGrabThreads.handles[i] = (i32)CreateThread(
        0, 0, (LPTHREAD_START_ROUTINE)fn, &g_movieGrabThreads.chunks[i], 0, 0);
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

// GLOBAL: LEGOBATMAN 0x029f1b08
extern void *g_unk029f1b08;

// GLOBAL: LEGOBATMAN 0x029f1b0c
extern void *g_unk029f1b0c;

struct PC_DYNAMIC_GEOMETRY {
  u32 pad0[2];
  u32 matrix_count; // 0x08
  u32 padc[2];
  NUMTX *matrices; // 0x14
};

extern PC_DYNAMIC_GEOMETRY *g_unk029f1b14;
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

struct Unk006e9c90Arg {
  char pad0[8];
  i32 f8;
  PC_GEOMETRY_INPUT *elements; // 0x0c
  PC_GEOMETRY_GROUP *groups;   // 0x10
};

extern Unk006e9c90Arg *g_unk029f1b18;
extern i32 g_unk029f1b1c;
// GLOBAL: LEGOBATMAN 0x029f1b20
extern void *g_unk029f1b20;

// GLOBAL: LEGOBATMAN 0x029f1b28
extern void *g_unk029f1b28;

// GLOBAL: LEGOBATMAN 0x029f1b24
extern void *g_unk029f1b24;

// GLOBAL: LEGOBATMAN 0x029f1b2c
extern void *g_unk029f1b2c;

// GLOBAL: LEGOBATMAN 0x029f1b30
extern void *g_unk029f1b30;

// GLOBAL: LEGOBATMAN 0x029f1b34
extern void *g_unk029f1b34;

// GLOBAL: LEGOBATMAN 0x008933b0
extern u32 g_unk008933b0[];

// GLOBAL: LEGOBATMAN 0x00894a68
extern u32 g_unk00894a68[];

// GLOBAL: LEGOBATMAN 0x00893be0
extern u32 g_unk00893be0[];

// GLOBAL: LEGOBATMAN 0x00895a20
extern u32 g_unk00895a20[];

// GLOBAL: LEGOBATMAN 0x00895830
extern u32 g_unk00895830[];

struct VtxElem {
  unsigned short stream;
  unsigned short offset;
  unsigned char type;
  unsigned char method;
  unsigned char usage;
  unsigned char usage_index;
};

extern VtxElem g_unk009a18f0[7];

// FUNCTION: LEGOBATMAN 0x006f3f00
i32 FUN_006f3f00(void) {
  (*(i32 *)&g_movieGrabThreads) = 1;
  (*(void **)&g_unk029f1b04) = 0;
  g_unk029f1b08 = 0;
  g_unk029f1b0c = 0;
  g_unk029f1b14 = 0;
  g_unk029f1b18 = 0;
  g_unk029f1b1c = 0;
  g_unk029f1b20 = 0;
  g_unk029f1b28 = 0;
  g_unk029f1b24 = 0;
  g_unk029f1b2c = 0;
  g_unk029f1b30 = 0;
  g_unk029f1b34 = 0;
  g_nuInstSurfGeomUnk029f1b38 = 0;
  g_nuInstSurfGeomUnk029f1b3c = 0;
  g_nuInstSurfGeomUnk029f1b38 = Unk006f3990(1, 1, 10);
  g_nuInstSurfGeomUnk029f1b3c = Unk006f3990(1, 1, 4);
  PCDeviceCreateVertexShader(g_unk008933b0, &g_unk029f1b20);
  PCDeviceCreatePixelShader(g_unk00894a68, &g_unk029f1b24);
  PCDeviceCreatePixelShader(g_unk00893be0, &g_unk029f1b28);
  PCDeviceCreatePixelShader(g_unk00895a20, &g_unk029f1b2c);
  PCDeviceCreatePixelShader(g_unk00895830, &g_unk029f1b30);
  PCDeviceCreateVertexDeclaration(g_unk009a18f0, &g_unk029f1b34);
  return 1;
}

struct Unk006f3fe0Job {
  i32 unknown_00;
  u32 begin;
  u32 end;
  i32 done;
};

struct Unk006f3fe0Vec {
  NUVEC xyz;
  f32 w;
};

struct Unk006f3fe0Record {
  Unk006f3fe0Vec rows[3];
  f32 u, v;
  NUVEC weights;
  u8 bones[3];
  u8 unknown_47;
};

struct Unk006f3fe0Morph {
  u32 count;
  u32 unknown_04;
  Unk006f3fe0Vec *vectors;
};

struct Unk006f3fe0Source {
  char pad0[0xc];
  u32 morph_sets;
  char pad10[4];
  Unk006f3fe0Record *records;
  Unk006f3fe0Morph *morphs;
};

struct Unk006f3fe0Out {
  Unk006f3fe0Vec rows[4];
};

// Mac: class VuVec (16 bytes, 16-aligned), as far as it is used here.
struct __declspec(align(16)) Unk006f3fe0VecA : Unk006f3fe0Vec {
  Unk006f3fe0VecA() {}
  Unk006f3fe0VecA operator+(const Unk006f3fe0VecA &other) const {
    Unk006f3fe0VecA sum;
    NuVecAddInline(&sum.xyz.x, (f32 *)&xyz, (f32 *)&other.xyz);
    return sum;
  }
  Unk006f3fe0VecA operator*(f32 scale) const {
    Unk006f3fe0VecA product;
    NuVecScaleInline(&product.xyz.x, (f32 *)&xyz, scale);
    return product;
  }
};

// GLOBAL: LEGOBATMAN 0x029f1b10
extern i32 g_unk029f1b10;

// FUNCTION: LEGOBATMAN 0x006f3fe0
i32 __stdcall FUN_006f3fe0(void *a) {
  Unk006f3fe0Job *job = (Unk006f3fe0Job *)a;
  __declspec(align(16)) NUMTX identity;
  i32 morph_count;

  NuMtxCopyInline((f32 *)&identity, ((f32 *)&vumtx_identity));
  morph_count = 0;
  if (g_unk029f1b0c != 0 &&
      ((Unk006f3fe0Source *)(*(void **)&g_unk029f1b04))->morph_sets > 0) {
    morph_count =
        ((Unk006f3fe0Source *)(*(void **)&g_unk029f1b04))->morphs->count;
  }
  for (u32 i = job->begin; i < job->end; ++i) {
    Unk006f3fe0Record *input =
        &((Unk006f3fe0Source *)(*(void **)&g_unk029f1b04))->records[i];
    if (morph_count == 0 && input->bones[0] == 0xff &&
        input->bones[1] == 0xff && input->bones[2] == 0xff) {
      g_nuInstSurfGeomUnk029f3ecc[i].rows[0] = input->rows[0];
      g_nuInstSurfGeomUnk029f3ecc[i].rows[1] = input->rows[1];
      g_nuInstSurfGeomUnk029f3ecc[i].rows[2] = input->rows[2];
      g_nuInstSurfGeomUnk029f3ecc[i].rows[3].xyz.x = input->u;
      g_nuInstSurfGeomUnk029f3ecc[i].rows[3].xyz.y = input->v;
      g_nuInstSurfGeomUnk029f3ecc[i].rows[3].xyz.z = 0.0f;
      g_nuInstSurfGeomUnk029f3ecc[i].rows[3].w = 0.0f;
    } else {
      Unk006f3fe0Vec point = input->rows[0];
      for (i32 j = 0; j < morph_count; ++j) {
        NUVEC delta;
        f32 weight = (*(f32 **)g_unk029f1b0c)[j + 2];
        NuVecScale(&delta,
                   &((Unk006f3fe0Source *)(*(void **)&g_unk029f1b04))
                        ->morphs->vectors[i * morph_count + j]
                        .xyz,
                   weight);
        NuVecAdd(&point.xyz, &point.xyz, &delta);
      }
      Unk006f3fe0VecA t0;
      Unk006f3fe0VecA t1;
      Unk006f3fe0VecA t2;
      NUMTX *matrices[3];
      matrices[0] = input->bones[0] < 0xff
                        ? &((NUMTX *)g_unk029f1b08)[input->bones[0]]
                        : &identity;
      matrices[1] = input->bones[1] < 0xff
                        ? &((NUMTX *)g_unk029f1b08)[input->bones[1]]
                        : &identity;
      matrices[2] = input->bones[2] < 0xff
                        ? &((NUMTX *)g_unk029f1b08)[input->bones[2]]
                        : &identity;
      NuVecMtxTransformInline(&t0.xyz.x, &point.xyz.x, &matrices[0]->m00);
      NuVecMtxTransformInline(&t1.xyz.x, &point.xyz.x, &matrices[1]->m00);
      NuVecMtxTransformInline(&t2.xyz.x, &point.xyz.x, &matrices[2]->m00);
      g_nuInstSurfGeomUnk029f3ecc[i].rows[0] =
          t0 * input->weights.x + t1 * input->weights.y + t2 * input->weights.z;
      g_nuInstSurfGeomUnk029f3ecc[i].rows[3].xyz.x = input->u;
      g_nuInstSurfGeomUnk029f3ecc[i].rows[3].xyz.y = input->v;
      g_nuInstSurfGeomUnk029f3ecc[i].rows[3].xyz.z = 0.0f;
      g_nuInstSurfGeomUnk029f3ecc[i].rows[3].w = 0.0f;
      if (g_unk029f1b10) {
        g_nuInstSurfGeomUnk029f3ecc[i].rows[1].xyz.x = 0.0f;
        g_nuInstSurfGeomUnk029f3ecc[i].rows[1].xyz.y = 0.0f;
        g_nuInstSurfGeomUnk029f3ecc[i].rows[1].xyz.z = 0.0f;
        g_nuInstSurfGeomUnk029f3ecc[i].rows[1].w = 0.0f;
        g_nuInstSurfGeomUnk029f3ecc[i].rows[2].xyz.x = 0.0f;
        g_nuInstSurfGeomUnk029f3ecc[i].rows[2].xyz.y = 0.0f;
        g_nuInstSurfGeomUnk029f3ecc[i].rows[2].xyz.z = 0.0f;
        g_nuInstSurfGeomUnk029f3ecc[i].rows[2].w = 0.0f;
      } else {
        FUN_006e43b0(&t0.xyz, &input->rows[1].xyz, matrices[0]);
        FUN_006e43b0(&t1.xyz, &input->rows[1].xyz, matrices[1]);
        FUN_006e43b0(&t2.xyz, &input->rows[1].xyz, matrices[2]);
        g_nuInstSurfGeomUnk029f3ecc[i].rows[1] = t0 * input->weights.x +
                                                 t1 * input->weights.y +
                                                 t2 * input->weights.z;
        FUN_006e43b0(&t0.xyz, &input->rows[2].xyz, matrices[0]);
        FUN_006e43b0(&t1.xyz, &input->rows[2].xyz, matrices[1]);
        FUN_006e43b0(&t2.xyz, &input->rows[2].xyz, matrices[2]);
        g_nuInstSurfGeomUnk029f3ecc[i].rows[2] = t0 * input->weights.x +
                                                 t1 * input->weights.y +
                                                 t2 * input->weights.z;
      }
    }
  }
  job->done = 1;
  return 1;
}

struct Unk006f4920Arg {
  char pad0[4];
  i32 count;
  u32 count2;
};

// GLOBAL: LEGOBATMAN 0x029f3ec8
extern i32 g_unk029f3ec8;

struct Unk006f4920Job {
  i32 a;
  i32 b;
  u32 c;
  i32 d;
};

i32 __stdcall FUN_006e92e0(struct Unk006e94b0Arg *a);
i32 __stdcall FUN_006e94b0(struct Unk006e94b0Arg *a);

// FUNCTION: LEGOBATMAN 0x006f4920
bool FUN_006f4920(Unk006f4920Arg *arg, void *b, void *c, bool d) {
  if (arg->count > g_unk029f3ec8 || g_nuInstSurfGeomUnk029f3ecc == 0) {
    Unk_006e40d0();
    return false;
  }
  (*(void **)&g_unk029f1b04) = arg;
  g_unk029f1b08 = b;
  g_unk029f1b0c = c;
  g_unk029f1b10 = d;
  ((void (*)(i32, i32, i32, i32(__stdcall *)(void *)))NuMovieGrabRunThreads)(
      0, arg->count, 200, FUN_006f3fe0);
  if (d) {
    Unk006f4920Job j;
    j.a = 0;
    j.b = 0;
    j.c = arg->count2;
    j.d = -1;
    FUN_006e92e0((struct Unk006e94b0Arg *)&j);
    j.a = 0;
    j.b = 0;
    j.c = arg->count;
    j.d = -1;
    FUN_006e94b0((struct Unk006e94b0Arg *)&j);
  }
  return true;
}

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

struct Unk006e9c90Item {
  i32 v;
  i32 pad[3];
};
extern PC_GEOMETRY_OUTPUT *g_nuInstSurfGeomUnk029f3ed8;
i32 NuMovieGrabRunThreads(i32 start, i32 end, i32 minsz,
                          u32(__stdcall *)(void *));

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
      NuVecAddInline(&partial0.x, &p00.x, &p01.x);
      NuVecAddInline(&row0.x, &partial0.x, &p02.x);
      PC_GEOMETRY_BASIS_VECTOR p10;
      PC_GEOMETRY_BASIS_VECTOR p11;
      PC_GEOMETRY_BASIS_VECTOR p12;
      PC_GEOMETRY_BASIS_VECTOR partial1;
      PC_GEOMETRY_BASIS_VECTOR row1;
      PcVecScale(p12.xyz, *(NUVEC *)&m[2]->m10, input->basis_weights.z);
      PcVecScale(p11.xyz, *(NUVEC *)&m[1]->m10, input->basis_weights.y);
      PcVecScale(p10.xyz, *(NUVEC *)&m[0]->m10, input->basis_weights.x);
      NuVecAddInline(&partial1.x, &p10.x, &p11.x);
      NuVecAddInline(&row1.x, &partial1.x, &p12.x);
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
      NuVecAddInline(&partial2.x, &p20.x, &p21.x);
      NuVecAddInline(&row2.x, &partial2.x, &p22.x);
      row2.x = -row2.x;
      row2.y = -row2.y;
      row2.z = -row2.z;
      PC_GEOMETRY_BASIS_VECTOR cross;
      NuVecCrossInline(&cross.x, &row1.x, &row2.x);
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
    NuVecSubInline(&difference.x, &origin.x, &position->x);
    delta.xyz = difference;
    output[i].distance_squared = NuVecMagSqrInline(&delta.x);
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
extern GRAPHICS_RENDER_TEXTURE *g_unk029dcc28;

struct Unk006ea3e0Surface {
  char pad0[0x34];
  i32 f34;
};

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
    Unk_006e40d0();
    return;
  default:
    Unk_006e40d0();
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

struct Unk6f9060Entry { // size 0x78
  char pad00[0x14];
  u8 translucent; // 0x14
  char pad15[3];
  i32 segments; // 0x18
  f32 f1c, f20, f24, f28, f2c, f30, f34, f38;
  NUVEC v3c, v48, v54, v60, v6c;
};

struct Unk6f9060List {
  i32 pad0;
  i32 count; // 0x04
  i32 pad8;
  Unk6f9060Entry *entries; // 0x0c
};

struct Unk6f9060Obj {
  Unk6f9060List *list; // 0x00
  i32 instance_count;  // 0x04
  char pad08[0x10];
  void *instance_buffer; // 0x18
  void *vertex_buffer;   // 0x1c
  void *index_buffer;    // 0x20
};

struct Unk6f9060Peel { // size 0x18
  f32 step;            // 0x00
  f32 ratio;           // 0x04
  f32 end;             // 0x08
  i32 pad0c;
  i32 only_layer; // 0x10
  i32 max_layers; // 0x14
};

extern Unk6f9060Peel g_unk009a1940;
extern Unk6f9060Peel g_unk009a1928;
i32 NuInstSurfGeom_GetUnk009a2464(void);
// GLOBAL: LEGOBATMAN 0x029dcbcc
extern f32 g_unk029dcbcc;

// GLOBAL: LEGOBATMAN 0x029dcbd0
extern f32 g_unk029dcbd0;

void NuRndrGetFogParams(f32 *a, f32 *b, f32 *c);

// Draws the last instanced surface of a list, depth-peeled in slabs when
// NuInstSurfGeom asks for it.
// FUNCTION: LEGOBATMAN 0x006f9060
void FUN_006f9060(Unk6f9060Obj *obj) {
  i32 instances = obj->instance_count;
  i32 layer = 0;
  i32 max_layers = 50;
  if (obj->vertex_buffer == 0 || obj->instance_buffer == 0 || obj->list == 0) {
    return;
  }
  Unk6f9060Entry *e = &obj->list->entries[obj->list->count - 1];
  Unk6f9060Peel *peel;
  if (e->translucent > 0) {
    peel = &g_unk009a1940;
  } else {
    peel = &g_unk009a1928;
  }
  f32 ratio;
  f32 end;
  // Exact, but this spelling is a guess: the zeros are dead (every one is
  // assigned before its use), but naming depth and the colours this early
  // decides the order in which the peel loop reloads its floats.
  f32 depth = 0.0f;
  f32 step = 0.0f;
  NUVEC v0 = {0.0f, 0.0f, 0.0f};
  NUVEC v1 = {0.0f, 0.0f, 0.0f};
  NUVEC v2 = {0.0f, 0.0f, 0.0f};
  NUVEC v3 = {0.0f, 0.0f, 0.0f};
  NUVEC v4 = {0.0f, 0.0f, 0.0f};
  bool layered;
  if (!NuInstSurfGeom_GetUnk009a2464()) {
    layered = false;
    ratio = 10.0f;
    end = 100.0f;
    depth = 0.0f;
    step = 100.0f;
  } else {
    ratio = peel->ratio;
    max_layers = peel->max_layers;
    layered = true;
    end = peel->end;
    depth = 0.0f;
    step = peel->step;
  }
  i32 segments = e->segments;
  bool translucent = e->translucent > 0;
  f32 c[4];
  c[0] = (f32)segments;
  c[1] = translucent ? 1.0f : 0.0f;
  c[2] = e->f20;
  c[3] = e->f24;
  PCDeviceSetVertexShaderConstantsF(0xc8, c, 1);
  c[0] = e->f28;
  c[1] = 0.0f;
  c[2] = 0.0f;
  c[3] = 0.0f;
  PCDeviceSetVertexShaderConstantsF(0xc9, c, 1);
  v0 = e->v3c;
  v1 = e->v48;
  v2 = e->v54;
  v3 = e->v60;
  v4 = e->v6c;
  c[0] = v0.x;
  c[1] = v0.y;
  c[2] = v0.z;
  c[3] = 1.0f;
  PCDeviceSetPixelShaderConstantsF(0xca, c, 1);
  c[0] = v1.x;
  c[1] = v1.y;
  c[2] = v1.z;
  c[3] = 1.0f;
  PCDeviceSetPixelShaderConstantsF(0xcb, c, 1);
  c[0] = v2.x;
  c[1] = v2.y;
  c[2] = v2.z;
  c[3] = 1.0f;
  PCDeviceSetPixelShaderConstantsF(0xcc, c, 1);
  c[0] = v3.x;
  c[1] = v3.y;
  c[2] = v3.z;
  c[3] = 1.0f;
  PCDeviceSetPixelShaderConstantsF(0xcd, c, 1);
  c[0] = v4.x;
  c[1] = v4.y;
  c[2] = v4.z;
  c[3] = 1.0f;
  PCDeviceSetPixelShaderConstantsF(0xce, c, 1);
  c[0] = e->f1c;
  if (translucent) {
    c[1] = 100000.0f;
    c[2] = 0.0f;
    c[3] = 0.0f;
  } else {
    c[1] = e->f2c;
    c[2] = e->f30;
    c[3] = e->f34;
  }
  PCDeviceSetPixelShaderConstantsF(0xd3, c, 1);
  c[0] = e->f38;
  c[1] = g_unk029dcbcc;
  c[2] = g_unk029dcbd0;
  c[3] = g_unk009a18b8;
  PCDeviceSetPixelShaderConstantsF(0xd4, c, 1);
  c[0] = translucent ? 1.0f : 0.0f;
  c[1] = c[2] = c[3] = 0.0f;
  PCDeviceSetVertexShaderConstantsF(0xdb, c, 1);
  c[0] = -10000.0f;
  c[1] = 10000.0f;
  c[2] = 1000000.0f;
  c[3] = 1000000.0f;
  PCDeviceSetPixelShaderConstantsF(0xd5, c, 1);
  NUMTX m;
  NuMtxTranspose((numtx_s *)&m, (numtx_s *)&g_unk00b109d0);
  PCDeviceSetPixelShaderConstantsF(0xd6, (f32 *)&m, 4);
  NuRndrGetFogParams(&c[0], &c[1], &c[2]);
  PCDeviceSetPixelShaderConstantsF(0xda, c, 1);
  PCDeviceSetStreamSource(0, obj->vertex_buffer, 0, 0x10);
  PCDeviceSetStreamSourceFreq(0, instances | 0x40000000);
  PCDeviceSetStreamSource(1, obj->instance_buffer, 0, 0x50);
  PCDeviceSetStreamSourceFreq(1, 0x80000001);
  PCDeviceSetIndices(obj->index_buffer);
  i32 vertices = segments * 2 + 2;
  i32 primitives = vertices - 2;
  if (layered) {
    if (translucent) {
      PCDeviceSetPixelShader(g_unk029f1b30);
    } else {
      PCDeviceSetPixelShader(g_unk029f1b2c);
    }
    i32 mode = g_unk029dcc24;
    FUN_006f4a80((Unk006f4a80Tex *)g_nuInstSurfGeomUnk029f1b38,
                 (Unk006f4a80Tex *)g_nuInstSurfGeomUnk029f1b3c, 0);
    NuMovieGrabClear(0x300, 0, 1.0f);
    SetDepthMode(0);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(0xce, 0);
    PCDeviceDrawIndexedPrimitive(5, 0, 0, vertices, 0, primitives);
    PCDeviceSetRenderState(0x1b, 1);
    PCDeviceSetRenderState(0xab, 1);
    PCDeviceSetRenderState(0x13, 5);
    PCDeviceSetRenderState(0x14, 6);
    PCDeviceSetRenderState(0xce, 1);
    PCDeviceSetRenderState(0xd1, 1);
    PCDeviceSetRenderState(0xcf, 2);
    PCDeviceSetRenderState(0xd0, 6);
    FUN_006f49e0(mode);
    PCGraphicsBindStageTexture(5, (StageTexView *)g_nuInstSurfGeomUnk029f1b38);
    if (translucent) {
      PCDeviceSetPixelShader(g_unk029f1b28);
    } else {
      PCDeviceSetPixelShader(g_unk029f1b24);
    }
    SetDepthMode(1);
    while (depth < end && layer < max_layers) {
      layer++;
      depth += step;
      step *= ratio;
    }
    while (layer > 0) {
      step /= ratio;
      layer--;
      depth -= step;
      if (peel->only_layer < 0 || peel->only_layer == layer) {
        f32 inner = step / ratio;
        c[0] = depth - inner;
        c[1] = depth + step;
        c[2] = 1.0f / (inner * 0.5);
        c[3] = 1.0f / (step * 0.5);
        if (layer == 0 && translucent) {
          c[0] = -1.0f;
          c[1] = 0.01f;
          c[2] = 1000000.0f;
          c[3] = 1000000.0f;
        }
        PCDeviceSetPixelShaderConstantsF(0xd5, c, 1);
        PCDeviceDrawIndexedPrimitive(5, 0, 0, vertices, 0, primitives);
      }
    }
  } else {
    if (translucent) {
      PCDeviceSetPixelShader(g_unk029f1b28);
    } else {
      PCDeviceSetPixelShader(g_unk029f1b24);
    }
    c[0] = -10000000.0f;
    c[1] = 10000000.0f;
    c[2] = 1000000.0f;
    c[3] = 1000000.0f;
    PCDeviceSetPixelShaderConstantsF(0xd5, c, 1);
    PCGraphicsBindStageTexture(5, (StageTexView *)g_nuInstSurfGeomUnk029f1b38);
    if (translucent) {
      SetDepthMode(1);
    } else {
      SetDepthMode(0);
    }
    PCDeviceDrawIndexedPrimitive(5, 0, 0, vertices, 0, primitives);
  }
  PCDeviceSetStreamSource(0, 0, 0, 0);
  PCDeviceSetStreamSourceFreq(0, 1);
  PCDeviceSetStreamSourceFreq(1, 1);
}

#define NU_ARGB(a, r, g, b)                                                    \
  ((u32)(((((((a) << 8) + (r)) << 8) + (g)) << 8) + (b)))

i32 NuPostEffectIsInitialised(u32 mask);
// GLOBAL: LEGOBATMAN 0x029de408
extern f32 g_unk029de408[4];

extern i32 g_dwa_limit;
extern i32 g_dwa_count;
void Unk_006ede20(void);
void FUN_00733f50(void);
void NuRndrSwapStreamBuffers(void);
void Unk_ResetRndrState(void);
i32 NuTimeBarSlotEnd(i32 bar, i32 slot);
void Unk_007207b0(void);
void NuTimeBarSlotBegin(i32 bar, i32 slot, i32 value);
void NuPostEffectReset(void);
// GLOBAL: LEGOBATMAN 0x029df988
extern i32 g_unk029df988;

// One queued screen of the frame.
struct Unk00737dc0Scene {
  i32 bucket;      // 0x00
  i32 clear_depth; // 0x04
  u32 clear_flags; // 0x08
  u8 colour[4];    // 0x0c
  f32 depth;       // 0x10
  u8 pad14[0x3c - 0x14];
  i32 filter3c[5];                    // 0x3c
  void **items;                       // 0x50
  i32 count;                          // 0x54
  i32 filter58[(0xac - 0x58) / 4];    // 0x58
  i32 filterac[(0x178 - 0xac) / 4];   // 0xac
  i32 filter178;                      // 0x178
  i32 filter17c;                      // 0x17c
  f32 filter180;                      // 0x180
  f32 filter184;                      // 0x184
  i32 filter188;                      // 0x188
  i32 filter18c[(0x218 - 0x18c) / 4]; // 0x18c
  i32 filter218[8];                   // 0x218
  i32 filter238;                      // 0x238
  i32 filter23c[6];                   // 0x23c
  i32 filter254;                      // 0x254
  i32 texture;                        // 0x258
};

// GLOBAL: LEGOBATMAN 0x029e3dc0
extern NURNDRLIBSCENE g_unk029e3dc0[16];

// GLOBAL: LEGOBATMAN 0x029dcc12
extern u8 g_unk029dcc12;

void FUN_0052fef0();
numtx_s *NuCameraGetViewportMtx(void);
numtx_s *NuCameraGetScissorMtx(void);
void NuShaderManagerBindShader(struct ShaderPair *s);
extern i32 g_unk029d1040;
extern void *g_unk029d106c;
// GLOBAL: LEGOBATMAN 0x029f3f14
extern i32 nuspecial_vertex_noffsets;

void FUN_00692d50(i32 a, i32 b, i32 c, i32 d);
// GLOBAL: LEGOBATMAN 0x029f3f18
extern u32 nuspecial_vertex_offsets;

void FUN_006ff1a0(i32 flag);
struct Blk28;
void Unk_006ff500(Blk28 *src);
struct FilterParamsSrc;
void FilterParamsSet(FilterParamsSrc *s);
struct Unk_006ff540Arg;
void Unk_006ff540(Unk_006ff540Arg *a);
void FUN_006ff600(i32 a, f32 b, f32 c, i32 d);
void Unk_006ff660(i32 v);
struct Unk6ff680Params;
void FUN_006ff680(Unk6ff680Params *p);
void SetUnk029f3e1c_v(i32 v);
void DrawBucketFlush_007330f0(i32 idx, u8 flag);
void FUN_006f5590(void);
static void FUN_006f9820(Unk00737dc0Scene *obj, char skip_post);
struct GRAPHICS_RENDER_TEXTURE {
  u8 pad0[0x30];
  u32 f30;
  u32 f34;
};

void FUN_006ea9b0();
void FUN_006ff7c0(i32 final_pass);
bool IsUnk720790Positive(i32 index);
// GLOBAL: LEGOBATMAN 0x029dcd08
extern void (*g_unk029dcd08)(void);

void FUN_00530350();
extern "C" void PcInputEndFrame(void);
struct CD3DCorePresent {
  void FUN_0052e170(const RECT *a, const RECT *b, HWND c, const RGNDATA *d);
};

void NudxInput_Clearflags(void);
void NuPostFiltersResetAll(void);
void Unk_007207c0(void);
void FUN_007216d0(void);
struct DLVertexGroupCursor;
// GLOBAL: LEGOBATMAN 0x029f3d18
extern DLVertexGroupCursor *NuDisplayListStreamCursor;

// GLOBAL: LEGOBATMAN 0x00b05ffc
extern char g_unk00b05ffc[];

// GLOBAL: LEGOBATMAN 0x029ee87c
extern i32 g_unk029ee87c;

// GLOBAL: LEGOBATMAN 0x029dcac4
extern i32 g_unk029dcac4;

// GLOBAL: LEGOBATMAN 0x029f3f84
extern i32 g_unk029f3f84;

// GLOBAL: LEGOBATMAN 0x029f3f80
extern i32 g_unk029f3f80;

void NuTimeBarSlotReset(i32 a, i32 b);

// FUNCTION: LEGOBATMAN 0x006fa950
i32 NuRndrSwapScreen(i32 mode) {
  i32 first = -1;
  i32 last = -1;
  i32 last3c = -1;
  bool capture = NuPostEffectIsInitialised(0x100) &&
                 g_PCSettings.edge_aaenabled && g_PCSettings.f475;
  f32 time = nuapi.frametime;
  g_unk029de408[0] += time;
  g_dwa_limit = 0xef00;
  g_dwa_count = 0x800;
  Unk_006ede20();
  FUN_00733f50();
  NuRndrSwapStreamBuffers();
  Unk_ResetRndrState();
  NuTimeBarSlotEnd(-1, 0);
  Unk_007207b0();
  NuTimeBarSlotBegin(-1, 4, (i32) "CPU_QUEUE_DRAW");
  NuPostEffectReset();

  i32 i;
  for (i = 0; i < g_unk029df988; i++) {
    Unk00737dc0Scene *s = (Unk00737dc0Scene *)&g_unk029e3dc0[i];
    if (!(NuPostEffectIsInitialised(4) && g_PCSettings.bloom_enabled &&
          g_PCSettings.f456))
      s->filter58[0] = 0;
    if (!(NuPostEffectIsInitialised(8) && g_PCSettings.dof_enabled &&
          g_PCSettings.f459))
      s->filterac[0] = 0;
    if (!(NuPostEffectIsInitialised(0x20) &&
          (g_PCSettings.shadows_enabled ||
           g_PCSettings.desired_dynamic_light_quality == 2)))
      s->filter3c[0] = 0;
    if (!(NuPostEffectIsInitialised(0x80) && g_PCSettings.speed_blur_enabled &&
          g_PCSettings.f471))
      s->filter18c[0] = 0;
    if (!(NuPostEffectIsInitialised(0x200) &&
          g_PCSettings.process_colour_enabled && g_PCSettings.f473))
      s->filter238 = 0;
    if (!(NuPostEffectIsInitialised(0x400) && g_PCSettings.ssaoenabled &&
          g_PCSettings.f477))
      s->filter254 = 0;
    if (!(NuPostEffectIsInitialised(0x40) && g_PCSettings.f479))
      s->filter178 = 0;
    if (s->filter58[0] || s->filterac[0] || s->filter3c[0] || s->filter18c[0] ||
        s->filter238 || s->filter254 || s->filter178) {
      if (first == -1)
        first = i;
      last = i;
    }
    if (s->filter3c[0])
      last3c = i;
  }
  if ((capture || g_unk029dcc12) && last == -1)
    last = 0;

  NudxFw_D3DBeginCriticalSection();
  FUN_0052fef0();
  PCDeviceSetTexture(0, 0);
  PCDeviceSetTexture(1, 0);
  PCDeviceSetTexture(2, 0);
  PCDeviceSetTexture(3, 0);
  PCDeviceSetStreamSource(0, 0, 0, 0);
  PCDeviceSetStreamSource(1, 0, 0, 0);
  PCDeviceSetStreamSource(2, 0, 0, 0);
  PCDeviceSetStreamSource(3, 0, 0, 0);
  PCDeviceSetTransform(2, NuCameraGetViewportMtx());
  PCDeviceSetTransform(3, NuCameraGetScissorMtx());
  NuShaderManagerBindShader(0);
  g_nutex_029dcbec = 0;
  g_nutex_029dcbf0 = 0;
  if (g_unk029d1040) {
    NudxFw_D3DBeginCriticalSection();
    FUN_00531520((Unk_VtObj *)g_unk029d106c);
    NudxFw_D3DEndCriticalSection();
    g_unk029d1040 = 0;
  }
  i32 n = nuspecial_vertex_noffsets;
  if (n > 0) {
    if (n >= 8)
      n = 8;
    FUN_00692d50(0x4d, 0, n, nuspecial_vertex_offsets);
  }
  FUN_00692d10(0x3e, g_unk029de408);
  PCDeviceResetSamplerDefaults();

  for (i = 0; i < g_unk029df988; i++) {
    Unk00737dc0Scene *s = (Unk00737dc0Scene *)&g_unk029e3dc0[i];
    i32 done = 0;
    if (s->filter3c[0]) {
      FUN_006ff1a0(0x20);
      Unk_006ff500((Blk28 *)s->filter3c);
      done = 1;
    }
    if (s->filterac[0]) {
      FUN_006ff1a0(8);
      FilterParamsSet((FilterParamsSrc *)s->filterac);
      done = 1;
    }
    if (s->filter58[0]) {
      FUN_006ff1a0(4);
      Unk_006ff540((Unk_006ff540Arg *)s->filter58);
      done = 1;
    }
    if (s->filter178) {
      FUN_006ff1a0(0x40);
      FUN_006ff600(s->filter17c, s->filter184, s->filter180, s->filter188);
      done = 1;
    }
    if (s->filter18c[0]) {
      FUN_006ff1a0(0x80);
      Unk_006ff660((i32)s->filter18c);
      done = 1;
    }
    if (s->filter238) {
      FUN_006ff1a0(0x200);
      FUN_006ff680((Unk6ff680Params *)s->filter218);
      done = 1;
    }
    if (s->filter254) {
      FUN_006ff1a0(0x400);
      SetUnk029f3e1c_v((i32)s->filter23c);
      done = 1;
    }
    if (capture && i == last) {
      FUN_006ff1a0(0x100);
      done = 1;
    }
    if (last != -1 && i == 0) {
      FUN_006f49e0(1);
    } else if (last != -1 && i <= last) {
      FUN_006f49e0(2);
    } else {
      FUN_006f49e0(3);
    }

    i32 height, width;
    Unk_006ea580(&width, &height);
    f32 v[4];
    f32 w = (f32)(u32)width;
    v[0] = w;
    f32 h = (f32)(u32)height;
    v[1] = h;
    v[2] = 1.0f / w;
    v[3] = 1.0f / h;
    FUN_00692d10(0x3d, v);

    u32 clear = s->clear_flags;
    if (clear) {
      u32 flags = 0;
      if (clear & 0x100)
        flags = 1;
      if (clear & 0x200)
        flags |= 6;

      if (g_unk029dcc24 == 1) {
        u32 colour =
            NU_ARGB(s->colour[3], s->colour[0], s->colour[1], s->colour[2]);
        if (!g_PCSettings.use_hires)
          colour = (colour & 0xffffff) | 0x7f000000;
        (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052df40(colour);
      } else {
        PCDeviceClear(
            0, 0, flags,
            NU_ARGB(s->colour[3], s->colour[0], s->colour[1], s->colour[2]),
            s->depth, 0x60);
      }
    }
    if (s->bucket != -1) {
      DrawBucketFlush_007330f0(s->bucket, 0);
      if (g_unk029dcc24 == 1 && g_PCSettings.use_hires &&
          (last3c != -1 || (g_PCSettings.bloom_enabled && g_PCSettings.f456)))
        FUN_006f5590();
    }
    if (g_PCSettings.f468 < 2 && i == 0)
      FUN_006f9820(s, last == 0 && done == 0);
    if (s->clear_depth) {
      NuMovieGrabClear(0x800, 0, 0.0f);
      FUN_006ea9b0();
      s->clear_depth = 0;
    }
    if (done) {
      NuShaderManagerBindShader(0);
      FUN_006ff7c0(i == last);
      NuShaderManagerBindShader(0);
      PCDeviceResetSamplerDefaults();
    }
    if (s->bucket != -1 && IsUnk720790Positive(s->bucket))
      DrawBucketFlush_007330f0(s->bucket, 1);
    if (s->texture) {
      Unk006ea520Obj *target = (Unk006ea520Obj *)FUN_006f3890(s->texture);
      if (target)
        FUN_006ea4b0(target);
    }
  }

  if (g_unk029dcd08)
    g_unk029dcd08();
  FUN_00530350();
  PcInputEndFrame();
  ((CD3DCorePresent *)(CD3DCore *)&g_d3dCoreGrab)->FUN_0052e170(0, 0, 0, 0);
  NudxFw_D3DEndCriticalSection();
  NudxInput_Clearflags();
  NuTimeBarSlotEnd(-1, 4);
  g_unk029df988 = 0;
  NuPostFiltersResetAll();
  Unk_007207c0();
  FUN_007216d0();
  (*(VARIPTR **)&NuDisplayListStreamCursor) = (VARIPTR *)g_unk00b05ffc;
  g_unk029ee87c = g_unk029dcac4;
  if (!g_unk029f3f84)
    g_unk029f3f80++;
  NuTimeBarSlotReset(-1, 0);
  NuTimeBarSlotBegin(-1, 0, (i32) "CPU");
  return 1;
}

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006fb1c0
extern "C" i32 NuRndrSwapScreenEx(i32 mode, void (*callback)(void)) {
  if (callback != NULL) {
    callback();
  }
  return NuRndrSwapScreen(mode);
}

// GLOBAL: LEGOBATMAN 0x009a2344
extern f32 g_unk009a2344;

void FUN_00707150(struct Unk7150Ctl *p, i32 level);
// GLOBAL: LEGOBATMAN 0x009a22d8
extern char g_unk009a22d8;

// GLOBAL: LEGOBATMAN 0x029dcd84
extern i32 g_unk029dcd84;

// FUNCTION: LEGOBATMAN 0x006f9820
static void FUN_006f9820(Unk00737dc0Scene *obj, char skip_post) {
  f32 v = g_unk009a2344;
  i32 mode = g_PCSettings.f468;
  if (mode == 2) {
    return;
  }
  if (obj->count == 0) {
    union {
      f32 f;
      u32 u;
    } d;
    d.f = v - 1.0;
    u32 bits = d.u;
    bits &= 0x7fffffff;
    d.u = bits;
    if (d.f < 0.001f) {
      return;
    }
  }
  CD3DCore *core = (CD3DCore *)&g_d3dCoreGrab;
  if (mode == 1 && obj->count > 0) {
    if (g_PCSettings.fsaa) {
      ((CD3DCoreStretch2 *)(CD3DCore *)&g_d3dCoreGrab)
          ->FUN_0052d240(*(GRAPHICS_RENDER_TEXTURE **)&g_unk029dcc0c);
    }
    FUN_006f49e0(3);
    u32 b = (u32)(v * 255.0 * 0.5);
    u32 color = (((b | 0xffffff00) << 8 | (b & 0xff)) << 8) | (b & 0xff);
    NuMovieGrabClear(0x900, color, 0.0f);
  } else {
    NuMovieGrabClear(0x800, 0, 0.0f);
  }
  ((CD3DCore *)&g_d3dCoreGrab)->FUN_0052bb00(0, 1, 0);
  for (i32 i = 0; i < obj->count; i++) {
    FUN_00707150((struct Unk7150Ctl *)obj->items[i], i);
  }
  ((CD3DCore *)&g_d3dCoreGrab)->FUN_0052bb00(0, 0, 0);
  if (g_PCSettings.f468 == 1 && obj->count > 0) {
    FUN_006e5760(0);
    FUN_006e5860(0);
    ((CD3DCoreStretch *)(CD3DCore *)&g_d3dCoreGrab)
        ->FUN_0052d320((GRAPHICS_RENDER_TEXTURE *)g_unk029dcc08);
    if (g_unk009a22d8) {
      NuPostFilter::blurSM1(g_unk029dcc08, 0, g_unk029dcc08, 0, 5, 1, false,
                            1.0f, blurSM1Program);
    }
    FUN_006e5760(0);
    FUN_006e5860(0);
    if (!skip_post && !g_PCSettings.fsaa) {
      FUN_006f49e0(1);
      PCDeviceSetRenderState(0x1b, 1);
      PCDeviceSetRenderState(0x13, 9);
      PCDeviceSetRenderState(0x14, 3);
      PCDeviceSetRenderState(0xab, 1);
      FUN_006e7020((void **)g_unk029f3e2c);
      PCGraphicsBindStageTexture(0, (StageTexView *)g_unk029dcc08);
      ((CD3DCore *)&g_d3dCoreGrab)->FUN_0052bb00(0, 1, 0);
      ((CD3DCore *)&g_d3dCoreGrab)->FUN_0052b200();
    } else {
      FUN_006f49e0(3);
      PCDeviceSetRenderState(0x1b, 0);
      FUN_006e7020((void **)g_unk029dcd84);
      if (g_PCSettings.fsaa) {
        PCGraphicsBindStageTexture(
            0, (StageTexView *)(*(Unk006f4a80Tex **)&g_unk029dcc0c));
      } else {
        PCGraphicsBindStageTexture(
            0, (StageTexView *)((Unk6f3d80Tex *)g_d3dCoreGrab.textures[0]));
      }
      PCGraphicsBindStageTexture(1, (StageTexView *)g_unk029dcc08);
      ((CD3DCore *)&g_d3dCoreGrab)->FUN_0052b200();
    }
  } else {
    if (NuFabs((f32)(v - 1.0)) >= 0.001f) {
      FUN_006e5760(0);
      PCDeviceSetRenderState(0x34, 1);
      PCDeviceSetRenderState(0xb9, 0);
      PCDeviceSetRenderState(7, 0);
      PCDeviceSetRenderState(0x38, 3);
      PCDeviceSetRenderState(0x36, 1);
      PCDeviceSetRenderState(0x37, 2);
      PCDeviceSetRenderState(0x35, 2);
      PCDeviceSetRenderState(0x39, 0);
      PCDeviceSetRenderState(0x3a, 0xff);
      PCDeviceSetRenderState(0x3b, 0xff);
      PCDeviceSetRenderState(0x16, 1);
      PCDeviceSetRenderState(0xce, 0);
      PCDeviceSetRenderState(0x1b, 1);
      PCDeviceSetRenderState(0x13, 9);
      PCDeviceSetRenderState(0x14, 3);
      PCDeviceSetRenderState(0xab, 1);
      f32 half = v * 0.5;
      f32 c[4];
      c[0] = half;
      c[1] = half;
      c[2] = half;
      c[3] = 1.0f;
      FUN_006e7020((void **)g_unk029f3e54);
      PCDeviceSetPixelShaderConstantsF(0, c, 1);
      ((CD3DCore *)&g_d3dCoreGrab)->FUN_0052bb00(0, 1, 0);
      ((CD3DCore *)&g_d3dCoreGrab)->FUN_0052b200();
    }
  }
  ((CD3DCore *)&g_d3dCoreGrab)->FUN_0052bb00(0, 0, 0);
  if (PCDeviceHardwareVertexProcessingPC >= 4) {
    FUN_006e7280((numtx_s *)&g_unk00b109d0,
                 (numtx_s *)(((char *)&g_unk029965b0)));
  }
}

// FUNCTION: LEGOBATMAN 0x006f49e0
void FUN_006f49e0(i32 mode) {
  switch (mode) {
  case 1:
    (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052ddc0(0);
    break;
  case 2:
    (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052ddc0(1);
    break;
  case 3:
    (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052d040();
    break;
  default:
    Unk_006e40d0();
    break;
  }
  g_unk029dcc24 = mode;
  {
    i32 width = 0;
    i32 height = 0;
    Unk_006ea580(&width, &height);
    NuTexSetViewport(0, 0, width, height);
  }
}

extern PC_EFFECT_SURFACE g_unk029ddd94;
void Unk_006ea630(void);

// FUNCTION: LEGOBATMAN 0x006f4a80
void FUN_006f4a80(Unk006f4a80Tex *color, Unk006f4a80Tex *depth, u32 level) {
  CD3DCore *core = (CD3DCore *)&g_d3dCoreGrab;
  if (color) {
    color->f30 = nuapi.frame_count;
    g_unk029dddd0.Set((PC_EFFECT_TEXTURE *)color, level, 0);
    core->FUN_0052d130((RtView *)&g_unk029dddd0, 0);
  } else {
    core->FUN_0052d130(0, 0);
  }
  if (depth) {
    if (depth->kind == 2) {
      core->FUN_0052b020();
    } else {
      g_unk029ddd94.Set((PC_EFFECT_TEXTURE *)depth, level, 0);
      core->SetDepthSurfaceFrom((D3DSurfaceHolder *)&g_unk029ddd94);
    }
  } else {
    core->SetDepthSurfaceFrom(0);
  }
  if (g_unk029dcc24 != 4) {
    core->FUN_0052d130(0, 1);
    core->FUN_0052d130(0, 2);
    core->FUN_0052d130(0, 3);
  }
  (*(u32 **)&g_unk029dcc28) = (u32 *)color;
  g_unk029dcc2c = (i32)depth;
  if (color) {
    NuTexSetViewport(0, 0, color->width, color->height);
  } else if (depth) {
    NuTexSetViewport(0, 0, depth->width, depth->height);
  }
  g_unk029dcc24 = 4;
  // Guess: the object's order needs a call to an empty function here.
  Unk_006ea630();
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

extern struct PC_HG_SHADOW_PACKET PCShadowPackets[280];

// GLOBAL: LEGOBATMAN 0x029f4630
extern i32 PCShadowPacketCount;

// GLOBAL: LEGOBATMAN 0x029dcc50
extern i32 g_unk029dcc50;
struct UnkIBuf;
extern UnkIBuf *g_unk029dcc44;

// GLOBAL: LEGOBATMAN 0x029f4634
extern i32 g_unk029f4634;
// GLOBAL: LEGOBATMAN 0x029f4638
extern u32 g_unk029f4638;
// GLOBAL: LEGOBATMAN 0x029f463c
extern u32 g_unk029f463c;
extern u32 *g_unk029e3c58;
extern i32 *g_unk029ee870;

extern MovieVB *g_unk029dcc30_vb;

struct UnkIBufVtbl {
  void *pad0[2];
  u32(__stdcall *Release)(UnkIBuf *self);
  void *pad3[8];
  i32(__stdcall *Lock)(UnkIBuf *self, u32 offset, u32 size, void **data,
                       u32 flags);
  i32(__stdcall *Unlock)(UnkIBuf *self);
};

struct UnkIBuf {
  UnkIBufVtbl *vtbl;
};

extern UnkIBuf *g_unk029dcc48;
void MovieGrab_CreateQuadVB(void);

// FUNCTION: LEGOBATMAN 0x006f4b90
void FUN_006f4b90(void) {
  u16 *indices;
  i32 i;
  u32 base;

  if (g_unk029dcc44 != 0) {
    g_unk029dcc44->vtbl->Release(g_unk029dcc44);
    g_unk029dcc44 = 0;
  }
  if (g_unk029dcc48 != 0) {
    g_unk029dcc48->vtbl->Release(g_unk029dcc48);
    g_unk029dcc48 = 0;
  }
  PCDeviceReleaseTexture(&g_unk029dcc44);
  MovieGrab_CreateQuadVB();
  PCDeviceCreateIndexBuffer(0xc000, 0, 0x65, 1, (void **)&g_unk029dcc48, 0);
  if (g_unk029dcc48->vtbl->Lock(g_unk029dcc48, 0, 0, (void **)&indices, 0) <
      0) {
    return;
  }
  base = 0;
  for (i = 0; i < 0x1000; ++i) {
    *indices++ = (u16)base;
    *indices++ = (u16)(base + 1);
    *indices++ = (u16)(base + 2);
    *indices++ = (u16)base;
    *indices++ = (u16)(base + 2);
    *indices++ = (u16)(base + 3);
    base += 4;
  }
  g_unk029dcc48->vtbl->Unlock(g_unk029dcc48);
}

extern void *g_unk029dcc40;
void FUN_00725880(u32 *cursor, i32 unused);

// FUNCTION: LEGOBATMAN 0x006f4c90
void FUN_006f4c90(int a, int b) {
  VtxElem elems[2] = {{0, 0, 2, 0, 0, 0}, {0xff, 0, 0x11, 0, 0, 0}};
  PCDeviceCreateVertexDeclaration(elems, &g_unk029dcc40);
  MovieGrab_CreateQuadVB();
  FUN_006f4b90();
  FUN_00725880((u32 *)a, (int)b);
}

// FUNCTION: LEGOBATMAN 0x006ea690
void MovieGrab_CreateQuadVB() {
  MovieVtx *v;
  if (g_unk029dcc30_vb) {
    g_unk029dcc30_vb->vtbl->Release(g_unk029dcc30_vb);
    g_unk029dcc30_vb = 0;
  }
  PCDeviceCreateVertexBuffer(0x70, 0, 0, 1, (void **)&g_unk029dcc30_vb);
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

struct PcDlItem { // size 0x10
  u8 type;        // 0x0
  u8 id;          // 0x1
  u8 pad2[2];
  void *next; // 0x4
  u32 data[2];
};

// Item helpers, names from saga-pc nu2api/nu3d_pc_includes.cpp.
// FUNCTION: LEGOBATMAN 0x006eae00
static void PcItemSetNext(PcDlItem *item, void *next) { item->next = next; }

// FUNCTION: LEGOBATMAN 0x006eae10
static void PcItemSetCall(PcDlItem *item) { item->id = 3; }

// FUNCTION: LEGOBATMAN 0x006eae20
static void PcItemSetSkip(PcDlItem *item) { item->id = 0; }

// FUNCTION: LEGOBATMAN 0x006eae30
static void PcItemSetJump(PcDlItem *item) { item->id = 1; }

// FUNCTION: LEGOBATMAN 0x006eae40
static void PcItemSetEnd(PcDlItem *item) { item->id = 4; }

// FUNCTION: LEGOBATMAN 0x006eae50
static void PcItemSetOp(PcDlItem *item, u8 op) {
  switch (op) {
  case 3:
    PcItemSetCall(item);
    break;
  case 0:
    PcItemSetSkip(item);
    break;
  case 1:
    PcItemSetJump(item);
    break;
  case 4:
    PcItemSetEnd(item);
    break;
  }
}

struct PcDlStream {
  u8 pad0[0x24];
  PcDlItem *cursor; // 0x24
};

// FUNCTION: LEGOBATMAN 0x006eae90
static PcDlItem *PcAppendItem(PcDlStream *s, u8 type, void *next) {
  s->cursor->type = type;
  PcItemSetCall(s->cursor);
  PcItemSetNext(s->cursor, next);
  s->cursor++;
  return s->cursor - 1;
}

// FUNCTION: LEGOBATMAN 0x006eaec0
static void PcItemInit(PcDlItem *item, u8 type, u8 op, void *next) {
  item->type = type;
  PcItemSetNext(item, next);
  PcItemSetOp(item, op);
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

// FUNCTION: LEGOBATMAN 0x006eaf40
void Unk_006eaf40(void) {}

// FUNCTION: LEGOBATMAN 0x006eaf50
void NuRndrSetAmbientLightPS(const NUVEC *colour) {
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

// GLOBAL: LEGOBATMAN 0x029f3f78
extern i32 PS2_REZ_H;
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

// FUNCTION: LEGOBATMAN 0x006f4d00
i32 NuRndrSetAmbientLightSpecular(const NUVEC4 *colour) {
  render_state.global_specular = colour->w;
  PcSetAmbientLight((const NUVEC *)colour);
  return 0;
}

struct RndrListState {
  u8 pad0[0xa];
  i16 id0a;
  i32 global_id; // 0x0c
  i16 id10;
  u8 pad12[6];
  i16 id18;
  i16 id1a;
  i16 id1c;
  i16 id1e;
  i16 id20;
};

struct RndrList {
  u8 pad0[8];
  RndrListState *state; // 0x08
};

struct Unk006f16d0Cursor {
  u8 *p;
};

struct Unk006f16d0Cmd {
  u8 pad0[4];
  u8 *next; // 0x04
};

struct Unk006f1650List {
  u8 pad0[0x14];
  Unk006f16d0Cmd *mtl_last; // 0x14
  u8 *dynamic_geometry;     // 0x18
};

Unk006f16d0Cursor *NuDisplayListLinkItem(Unk006f1650List *list, u8 type,
                                         void *target);

struct DLMtx {
  f32 m[16];
};

void *DisplayListBuildVertexGroupPacket(void *unused);
struct Unk006f4d60Blk {
  u32 w[8];
};

struct Blk8;
// GLOBAL: LEGOBATMAN 0x029f1920
extern Blk8 g_unk029f1920;

// FUNCTION: LEGOBATMAN 0x006f4d60
void FUN_006f4d60(PartList_s *list_in, void *global_in) {
  RndrList *list = (RndrList *)list_in;
  NUGLOBALRNDRSTATE *global = (NUGLOBALRNDRSTATE *)global_in;
  if (global == 0) {
    return;
  }
  if (list->state->global_id == global->global_id) {
    return;
  }
  if (list->state->id10 != global->lights_id) {
    if (global->light_packet_cache == 0) {
      global->light_packet_cache = FUN_006eb4c0(global);
    }
    NuDisplayListLinkItem((Unk006f1650List *)list, 0x94,
                          global->light_packet_cache);
    list->state->id10 = global->lights_id;
  }
  if (list->state->id18 != global->camera_id) {
    if (global->camera_packet_cache == 0) {
      DLMtx projection;
      Unk006f16d0Cursor *cursor;
      f32 *viewport;
      memset(&projection.m[1], 0, sizeof(projection) - sizeof(f32));
      projection.m[0] = global->projection_m00;
      projection.m[5] = global->projection_m11;
      projection.m[10] = global->projection_m22;
      projection.m[11] = global->projection_m23;
      projection.m[14] = global->projection_m32;
      projection.m[15] = global->projection_m33;
      (*(Unk006f16d0Cursor **)&NuDisplayListStreamCursor)->p =
          (u8 *)(((u32)(*(Unk006f16d0Cursor **)&NuDisplayListStreamCursor)->p +
                  15) &
                 ~15u);
      cursor = (*(Unk006f16d0Cursor **)&NuDisplayListStreamCursor);
      global->camera_packet_cache = cursor->p;
      *(i32 *)cursor->p =
          ((i16)global->camera_id + 5) * (global->global_id + 13) +
          nuapi.frame_count;
      cursor->p += 4;
      *(DLMtx *)cursor->p = *(DLMtx *)&global->camera_matrix;
      cursor->p += 0x40;
      *(DLMtx *)cursor->p = projection;
      cursor->p += 0x40;
      viewport = (f32 *)cursor->p;
      *viewport++ = global->viewport[0];
      cursor->p = (u8 *)viewport;
      *viewport++ = global->viewport[1];
      cursor->p = (u8 *)viewport;
      *viewport++ = global->viewport[2];
      cursor->p = (u8 *)viewport;
      *viewport++ = global->viewport[3];
      cursor->p = (u8 *)viewport;
    }
    NuDisplayListLinkItem((Unk006f1650List *)list, 0x9a,
                          global->camera_packet_cache);
    list->state->id18 = global->camera_id;
  }
  if (list->state->id1a != global->fog_id) {
    if (global->fog_packet_cache == 0) {
      global->fog_packet_cache = FUN_006eb680(global);
    }
    NuDisplayListLinkItem((Unk006f1650List *)list, 0xa6,
                          global->fog_packet_cache);
    list->state->id1a = global->fog_id;
  }
  if (list->state->id0a != global->konst_id) {
    if (global->konst_packet_cache == 0) {
      global->konst_packet_cache = FUN_006eb5c0(global);
    }
    NuDisplayListLinkItem((Unk006f1650List *)list, 0xa5,
                          global->konst_packet_cache);
    list->state->id0a = global->konst_id;
  }
  if (list->state->id1e != global->reflection_id) {
    if (global->reflection_packet_cache == 0) {
      global->reflection_packet_cache = FUN_006eb650(global);
    }
    NuDisplayListLinkItem((Unk006f1650List *)list, 0xab,
                          global->reflection_packet_cache);
    list->state->id1e = global->reflection_id;
  }
  if (list->state->id1c != global->vertex_groups_id) {
    void *packet = DisplayListBuildVertexGroupPacket(global);
    if (packet != 0) {
      NuDisplayListLinkItem((Unk006f1650List *)list, 0xa9, packet);
    }
    list->state->id1c = global->vertex_groups_id;
  }
  if (list->state->id20 != global->unknown_020) {
    if (global->unknown_298 == 0) {
      (*(Unk006f16d0Cursor **)&NuDisplayListStreamCursor)->p =
          (u8 *)(((u32)(*(Unk006f16d0Cursor **)&NuDisplayListStreamCursor)->p +
                  15) &
                 ~15u);
      Unk006f16d0Cursor *cursor =
          (*(Unk006f16d0Cursor **)&NuDisplayListStreamCursor);
      global->unknown_298 = (void *)(((u32)cursor->p + 3) & ~3u);
      cursor->p = (u8 *)((((u32)cursor->p + 3) & ~3u) + 0x20);
      *(Unk006f4d60Blk *)global->unknown_298 =
          (*(Unk006f4d60Blk *)&g_unk029f1920);
    }
    NuDisplayListLinkItem((Unk006f1650List *)list, 0xb1, global->unknown_298);
    list->state->id20 = global->unknown_020;
  }
  list->state->global_id = global->global_id;
}

struct Unk006f5070State {
  u8 pad0[0xc];
  i32 f0c;
  u8 pad10[0xc];
  i16 f1c;
};

struct Unk006f5070List {
  u8 pad0[8];
  Unk006f5070State *state;
};

// FUNCTION: LEGOBATMAN 0x006f5070
void Unk_006f5070(Unk006f5070List *list, Unk006f5070State *src) {
  if (src == 0) {
    return;
  }
  if (list->state->f0c != src->f0c) {
    if (list->state->f1c != src->f1c) {
      void *packet = DisplayListBuildVertexGroupPacket(src);
      if (packet != 0) {
        NuDisplayListLinkItem((Unk006f1650List *)list, 0xa9, packet);
      }
      list->state->f1c = src->f1c;
    }
    list->state->f0c = src->f0c;
  }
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
// FUNCTION: LEGOBATMAN 0x006eb810
void FUN_006eb810(NUGLOBALRNDRSTATE *p) {
  *p = render_state;
  p->fog_packet_cache = 0;
  p->camera_packet_cache = 0;
  p->light_packet_cache = 0;
  p->konst_packet_cache = 0;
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
