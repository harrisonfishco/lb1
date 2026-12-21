// nu2api/nu3d, file unknown: NuMotionFilterGen::initResources (RTTI vtable
// 0x89842c slot 1; Mac binds four shader parameters by name).

#include "../nu2api_types.h"
#include "../nucore/common.h"
#include "../nucore/nufile.h"
#include "../nucore/nuthread.h"
#include "nu3d_types.h"
#include <stdarg.h>
#include <stdio.h>

struct NuFramebuffer;
struct NuProxyAttachment;

// 12-byte port entry; only the reference count is evidenced.

// Entries first.

// Mac NuDataPort<T>: {index, manager}; the Mac assert in unregister is
// compiled out here.
template <class T> class NuDataPort {
public:
  ~NuDataPort() {
    if (index >= 0)
      unregister();
  }
  NuDataPortEntry *unregister() {
    NuDataPortEntry *e = &manager->ports[index];
    e->refs += -1;
    return e;
  }
  void registerData(char const *name, T data, NuDataPortManager &mgr) {
    if (index >= 0)
      unregister();
    manager = &mgr;
    index = mgr.registerPort(name, data);
  }

  i32 index;                  // 0x00
  NuDataPortManager *manager; // 0x04
};

// GLOBAL: LEGOBATMAN 0x029f82f0
extern NuDataPortManager g_unk029f82f0; // the data port manager

struct NuMotionFilterGen {
  virtual ~NuMotionFilterGen();
  virtual void initResources();
  virtual void destroyResources();

  u8 pad04[8 - 4];
  NuDataPort<NuFramebuffer *> out_framebuffer;     // 0x08
  NuDataPort<NuProxyAttachment *> color_buffer;    // 0x10
  NuDataPort<NuProxyAttachment *> velocity_buffer; // 0x18
  NuDataPort<NuProxyAttachment *> depth_buffer;    // 0x20
};

void NuVpSetPosition2(f32 x, f32 y);

extern i32 PS2_VCNTR_X;

extern i32 PS2_VREZ_W;

extern i32 PS2_REZ_W;

extern i32 PS2_VCNTR_Y;

static f32 NuFdiv(f32 a, f32 b) {
  if (a == 0.0f || b == 0.0f) {
    return 0.0f;
  }
  return a / b;
}

extern i32 PS2_VREZ_H;

extern i32 PS2_REZ_H;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007326e0
void NuVpSetPosition(f32 x, f32 y) {
  f32 pixel_height = (f32)PS2_REZ_H;
  f32 virtual_height = (f32)PS2_VREZ_H;
  f32 y_ratio = NuFdiv(pixel_height, virtual_height);
  f32 y_offset = (f32)((f64)y * 0.0625 - ((f32)PS2_VCNTR_Y - (PS2_REZ_H >> 1)));
  f32 new_y = NuFdiv(y_offset, y_ratio);
  f32 pixel_width = (f32)PS2_REZ_W;
  f32 virtual_width = (f32)PS2_VREZ_W;
  f32 x_ratio = NuFdiv(pixel_width, virtual_width);
  f32 x_offset = (f32)((f64)x * 0.0625 - ((f32)PS2_VCNTR_X - (PS2_REZ_W >> 1)));
  f32 new_x = NuFdiv(x_offset, x_ratio);
  NuVpSetPosition2(new_x, new_y);
}

void NuVpSetSize2(f32 width, f32 height);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00732840
void NuVpSetSize(f32 width, f32 height) {
  f32 new_height = (height * 0.0625) / ((f64)PS2_REZ_H / PS2_VREZ_H);
  f32 new_width = (width * 0.0625) / ((f64)PS2_REZ_W / PS2_VREZ_W);
  NuVpSetSize2(new_width, new_height);
}

void FUN_00728460(int);

void FUN_0071ddc0(f32 *p, f32 r, u16 a, u16 b, u16 c, u16 d, int flag);

// FUNCTION: LEGOBATMAN 0x007328a0
void FUN_007328a0(f32 *p, f32 r, u16 a, u16 b, u16 c, u16 d) {
  FUN_0071ddc0(p, r, a, b, c, d, 0);
}

// FUNCTION: LEGOBATMAN 0x007329e0
void FUN_007329e0(int *obj, int idx) {
  if (obj != 0) {
    if (obj[idx] > 0) {
      FUN_00728460(obj[idx]);
      obj[idx] = -1;
      obj[0x10] = 0;
    }
    if (obj[0x11] != 0) {
      FUN_00728460(obj[idx + 8]);
      obj[idx + 8] = -1;
      obj[0x11] = 0;
    }
  }
}

struct RefEntry734e20 {
  i32 a;
  i32 b;
  i32 cnt;
};

struct Obj734e20 {
  void *vtbl;
  i32 pad4;
  i32 i8;
  RefEntry734e20 *a8;
  i32 i10;
  RefEntry734e20 *a10;
  i32 i18;
  RefEntry734e20 *a18;
  i32 i20;
  RefEntry734e20 *a20;
  void Release();
};

extern void *DAT_0089766c;

struct DrawBucket007330f0 {
  i32 n0;
  void **l0;
  i32 n1;
  void **l1;
};
extern i32 g_unk029f45f4;
extern DrawBucket007330f0 *g_unk029f4594[];
void NuDisplayListDrawItems(void *items);

// STUB: LEGOBATMAN 0x007330f0
void DrawBucketFlush_007330f0(i32 idx, u8 flag) {
  NuThreadCriticalSectionBegin(g_unk029f45f4);
  DrawBucket007330f0 **slot = &g_unk029f4594[idx];
  i32 n;
  void **list;
  if (flag) {
    n = (*slot)->n1;
    list = (*slot)->l1;
  } else {
    n = (*slot)->n0;
    list = (*slot)->l0;
  }
  i32 i = 0;
  if (n != 0) {
    do {
      NuDisplayListDrawItems(((void **)list[i])[1]);
      i++;
    } while (i != n);
  }
  if (!flag) {
    NuDisplayListDrawItems((char *)*slot + 0x10);
  }
  NuThreadCriticalSectionEnd(g_unk029f45f4);
}

struct Pool00734d00 {
  char items[0x2d00];
  char bits[0x20];
  i32 next;
  void *Alloc();
};

struct Unk734c60Entry {
  i32 a, b, count;
};

struct Unk734c60Table {
  i32 FUN_007022b0(const char *name, i32 value);
};

struct Unk734c60Holder {
  i32 idx;
  Unk734c60Entry *entries;
  void Set(const char *name, i32 value, Unk734c60Table *table);
  void Set2(const char *name, i32 value, Unk734c60Table *table);
};

struct NuTexDim734bd0 {
  char pad0[0x18];
  i32 ref_count;
};
struct NuTex734bd0;
extern NuTexDim734bd0 **g_unk029f1884;
void *FUN_006f3890(i32 id);
void FUN_006e47f0(void *p);
void FUN_006e61e0(NuTexDim734bd0 *p);

struct OccList00733bf0 {
  i32 n;
  i32 *ids;
  i32 pad;
};
struct OccBounds00733bf0 {
  f32 c[4];
  f32 e[4];
};
struct OccSet00733bf0 {
  u32 pad00[4];
  i32 count;
  OccList00733bf0 *lists;
  u32 pad18[4];
  f32 *thresholds;
  u32 pad2c;
  u8 *bitsA[2];
  u32 pad38[3];
  OccBounds00733bf0 *bounds;
  u8 *flags;
  u32 pad4c[3];
  u8 *bitsB[2];
  u32 pad60[5];
  u32 f74;
  void FUN_00733bf0();
};
struct OccMgr00733bf0 {
  u32 pad[0x12e8 / 4];
  u32 v;
};
extern OccMgr00733bf0 *nuspecial_shadow_manager_00733bf0;
extern f32 g_unk029f3d50;
extern f32 g_unk029f3d54;
extern f32 g_unk029f3d58;
char FUN_007055c0(f32 *mn, f32 *mx, u32 arg);

// STUB: LEGOBATMAN 0x00733bf0
void OccSet00733bf0::FUN_00733bf0() {
  i32 i = 0;
  for (i32 k = 0; i < count; k++, i++) {
    f32 *th = &thresholds[i];
    OccBounds00733bf0 *b;
    if (*th != 0.0f) {
      if (flags[k] & 0x20) {
        f32 dx = g_unk029f3d50 - bounds[k].c[0];
        f32 dy = g_unk029f3d54 - bounds[k].c[1];
        f32 dz = g_unk029f3d58 - bounds[k].c[2];
        f32 d2 = dz * dz + dx * dx + dy * dy;
        while (d2 < *th) {
          th++;
          i++;
        }
      }
    }
    if (flags[k] & 0x20) {
      b = &bounds[k];
      f32 mn[3], mx[3];
      mn[0] = b->c[0] - b->e[0];
      mn[1] = b->c[1] - b->e[1];
      mn[2] = b->c[2] - b->e[2];
      mx[0] = b->c[0] + b->e[0];
      mx[1] = b->c[1] + b->e[1];
      mx[2] = b->c[2] + b->e[2];
      if (FUN_007055c0(mn, mx, nuspecial_shadow_manager_00733bf0->v)) {
        for (i32 j = 0; j < lists[i].n; j++) {
          u32 id = lists[i].ids[j];
          bitsB[(f74 >> 15) & 1][id >> 3] |= 1 << (id & 7);
        }
        bitsA[(f74 >> 15) & 1][i >> 2] |= 1 << ((i & 3) * 2);
      }
    }
    if (*th != 0.0f) {
      while (*th != 0.0f) {
        th++;
        i++;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00734bd0
void NuTexDestroyId(i32 texture_id) {
  if (texture_id == 0) {
    return;
  }
  bool persistent = false;
  if (texture_id > 0) {
    NuTexDim734bd0 *dimensions = g_unk029f1884[texture_id - 1];
    persistent = dimensions != 0 && dimensions->ref_count == -1;
  }
  if (!persistent) {
    void *render_texture = FUN_006f3890(texture_id);
    if (render_texture != 0) {
      FUN_006e47f0(render_texture);
    }
    FUN_006e61e0(g_unk029f1884[texture_id - 1]);
  }
  g_unk029f1884[texture_id - 1] = 0;
}

// FUNCTION: LEGOBATMAN 0x00734c60
void Unk734c60Holder::Set(const char *name, i32 value, Unk734c60Table *table) {
  if (idx >= 0) {
    Unk734c60Entry *e = &entries[idx];
    e->count--;
    e = entries + idx;
  }
  entries = (Unk734c60Entry *)table;
  idx = table->FUN_007022b0(name, value);
}

// FUNCTION: LEGOBATMAN 0x00734cc0
void Unk734c60Holder::Set2(const char *name, i32 value, Unk734c60Table *table) {
  if (idx >= 0) {
    Unk734c60Entry *e = &entries[idx];
    e->count--;
    e = entries + idx;
  }
  entries = (Unk734c60Entry *)table;
  idx = table->FUN_007022b0(name, value);
}
// FUNCTION: LEGOBATMAN 0x00734d00
void *Pool00734d00::Alloc() {
  i32 i;
  for (i = next; i < 0xf0; i++) {
    if (!((bits[i >> 3] >> (i & 7)) & 1)) {
      bits[i >> 3] |= (u8)(1 << (i & 7));
      next = (i + 1) % 0xf0;
      return items + i * 0x30;
    }
  }
  for (i = 0; i < next; i++) {
    if (!((bits[i >> 3] >> (i & 7)) & 1)) {
      bits[i >> 3] |= (u8)(1 << (i & 7));
      next = (i + 1) % 0xf0;
      return items + i * 0x30;
    }
  }
  return 0;
}

// STUB: LEGOBATMAN 0x00734e20
void Obj734e20::Release() {
  RefEntry734e20 *p;
  i32 d = -1;
  if (i20 >= 0) {
    a20[i20].cnt += d;
    p = &a20[i20];
  }
  if (i18 >= 0) {
    a18[i18].cnt += d;
    p = &a18[i18];
  }
  if (i10 >= 0) {
    a10[i10].cnt += d;
    p = &a10[i10];
  }
  if (i8 >= 0) {
    a8[i8].cnt += d;
    p = &a8[i8];
  }
  vtbl = &DAT_0089766c;
}

// FUNCTION: LEGOBATMAN 0x00734e80
void NuMotionFilterGen::initResources() {
  out_framebuffer.registerData("postEffect.outFramebuffer", 0, g_unk029f82f0);
  color_buffer.registerData("postEffect.colorBuffer", 0, g_unk029f82f0);
  velocity_buffer.registerData("postEffect.velocityBuffer", 0, g_unk029f82f0);
  depth_buffer.registerData("postEffect.depthBuffer", 0, g_unk029f82f0);
}

#include "../numath/numtx.h"

// TCS layout, from saga-pc legoapi/legoapi_types.h
struct OccluderSet { // size 0xa0
  OccluderSet();
  ~OccluderSet();
  static struct numtl_s *ms_pZOnlyMtl3D;
  static struct numtl_s *ms_pZOnlyMtl2D;
  static struct numtl_s *ms_pAlphaMtl2D;
  void Init(u32, VARIPTR *, VARIPTR);
  struct PC_OCCLUDER_RECORD *occluders; // 0x00
  u32 *indices;                         // 0x04
  u32 capacity;                         // 0x08
  u32 count;                            // 0x0c
  u8 unknown_10[4];                     // 0x10
  bool queries_prepared;                // 0x14
  u8 unknown_15[11];                    // 0x15
  NUMTX projection_matrix;              // 0x20
  NUMTX query_matrix;                   // 0x60
  bool IsOccludedOBB(const NUVEC *, const NUVEC *, const NUMTX *);
  void AddOccluder(const NUVEC *, const NUVEC *, const NUVEC *, const NUVEC *);
  void RenderOccluders(bool) const;
  void OnCameraSet();
  bool IsOccludedSphere(const NUVEC *, f32);
  void PrepareForQueries(const NUMTX *, const NUMTX *);
  static i32 SortByDepth(const void *, const void *);
  u32 GetCount();
  u32 GetCapacity();
  bool QueriesPrepared();
  void Clear();
};

// TCS layout, from saga-pc legoapi/legoapi_types.h
struct OcclusionManager { // size 0x170
  OcclusionManager();
  ~OcclusionManager();
  void Init(u32, VARIPTR *, VARIPTR);
  bool initialized;              // 0x000
  bool enabled;                  // 0x001
  u8 unknown_02[14];             // 0x002
  OccluderSet sets[2];           // 0x010
  OccluderSet *building_set;     // 0x150
  OccluderSet *current_set;      // 0x154
  f32 occluder_dot_threshold;    // 0x158
  f32 occluder_screen_threshold; // 0x15c
  u32 occluded_count;            // 0x160
  u32 query_count;               // 0x164
  u8 unknown_168[8];             // 0x168
  bool IsOccludedOBB(const NUVEC *, const NUVEC *, const NUMTX *);
  bool IsOccludedSphere(const NUVEC *, f32);
  void EndFrame();
  void BeginFrame();
  void OnCameraSet();
  void RenderZPass() const;
  void RenderStats() const;
  void AddOccluder(const NUVEC *, const NUVEC *, const NUVEC *, const NUVEC *);
  void AddOccluder(const NUVEC *, f32);
  void AddOccluder(const NUVEC *, const NUVEC *, const NUMTX *);
  bool IsInitialized();
  bool IsActive();
  void SetOccluderDotThreshold(f32 threshold);
  void SetOccluderScreenThreshold(f32 threshold);
  OccluderSet *GetCurrentSet();
  void SetEnabled(bool value);
};

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00734fb0
void OcclusionManager::Init(u32 capacity, VARIPTR *buffer, VARIPTR buffer_end) {
  if (capacity != 0) {
    sets[0].Init(capacity, buffer, buffer_end);
    sets[1].Init(capacity, buffer, buffer_end);
    occluder_dot_threshold = 0.3f;
    building_set = &sets[0];
    current_set = &sets[1];
    occluder_screen_threshold = -1.0f;
    initialized = true;
    enabled = true;
  }
}

#include <stddef.h>

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vufnt_s VUFNT;

void NuQFntPrintCharW(VUFNT *font, u16 *text, u32 flags);

// FUNCTION: LEGOBATMAN 0x00735020
bool OcclusionManager::IsOccludedSphere(const NUVEC *center, f32 radius) {
  if (!initialized || !enabled) {
    return false;
  }
  if (!current_set->queries_prepared) {
    current_set->PrepareForQueries(&vmtx, &g_unk009a6fd0);
  }
  query_count++;
  bool r = current_set->IsOccludedSphere(center, radius);
  if (r) {
    occluded_count++;
  }
  return r;
}

// FUNCTION: LEGOBATMAN 0x00735080
bool OcclusionManager::IsOccludedOBB(const NUVEC *a, const NUVEC *b,
                                     const NUMTX *m) {
  if (!initialized || !enabled) {
    return false;
  }
  if (!current_set->queries_prepared) {
    current_set->PrepareForQueries(&vmtx, &g_unk009a6fd0);
  }
  query_count++;
  bool r = current_set->IsOccludedOBB(a, b, m);
  if (r) {
    occluded_count++;
  }
  return r;
}

// FUNCTION: LEGOBATMAN 0x007350e0
extern "C" void NuOcclusionManagerInit(u32 capacity, VARIPTR *buffer,
                                       VARIPTR buffer_end) {
  g_OcclusionManager.Init(capacity, buffer, buffer_end);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00735100
extern "C" i32 NuOcclusionManagerIsOccludedSphere(const NUVEC *center,
                                                  f32 radius) {
  return g_OcclusionManager.IsOccludedSphere(center, radius) ? 1 : 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00735120
extern "C" i32 NuOcclusionManagerIsOccludedOBB(const NUVEC *minimum,
                                               const NUVEC *maximum,
                                               const NUMTX *matrix) {
  return g_OcclusionManager.IsOccludedOBB(minimum, maximum, matrix) ? 1 : 0;
}

struct FrustumSub00736e20 {
  u32 pad[0x2d0 / 4];
  void FUN_0072b080(void *a, u32 b);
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

extern u32 **g_unk029f3d18;
extern u32 g_unk029ee87c;
extern f32 g_unk029f3d60;
extern f32 g_unk029f3d68;
extern f32 g_unk029f3d6c;
extern f32 g_unk029f3d70;
extern NUMTX g_unk029f3d20;
extern f32 g_unk009a7878[3];
extern i32 g_unk00adf718;
extern i32 g_unk00adf71c;
void NuMtxTranspose(numtx_s *m, numtx_s *m0);
void NuMtxInv(numtx_s *m, numtx_s *m0);
void NuMtxLookAtD3D(void *m, f32 *from, f32 *to, f32 *up);
void FUN_006889b0(NUMTX *mtx, f32 fovy, f32 aspect, f32 zNear, f32 zFar);

// STUB: LEGOBATMAN 0x00736e20
void Frustum00736e20::FUN_00736e20() {
  NUMTX t;
  f32 *m = &t.m00;
  NUMTX *tp = &t;
  i32 i;
  f32 *p;
  f32 inv;
  i1260 = 1;
  f1264 = f3c;
  f1268 = f34;
  *g_unk029f3d18 = (u32 *)(((u32)*g_unk029f3d18 + 15) & ~15);
  {
    u32 g2 = g_unk029ee87c;
    subs[0].FUN_0072b080(g_unk029f3d18, g2);
  }
  NuMtxMulH(&t, &m0e0, &m120);
  NuMtxTranspose(tp, tp);
  count = 6;
  p = &planes[0][0];
  p[0] = m[12] - m[8];
  p[1] = m[13] - m[9];
  p[2] = m[14] - m[10];
  p[3] = m[15] - m[11];
  planes[1][0] = m[0] + m[12];
  planes[1][1] = m[1] + m[13];
  planes[1][2] = m[2] + m[14];
  planes[1][3] = m[3] + m[15];
  planes[2][0] = m[12] - m[0];
  planes[2][1] = m[13] - m[1];
  planes[2][2] = m[14] - m[2];
  planes[2][3] = m[15] - m[3];
  i = 0;
  planes[3][0] = m[12] - m[4];
  planes[3][1] = m[13] - m[5];
  planes[3][2] = m[14] - m[6];
  planes[3][3] = m[15] - m[7];
  planes[4][0] = m[4] + m[12];
  planes[4][1] = m[5] + m[13];
  planes[4][2] = m[6] + m[14];
  planes[4][3] = m[7] + m[15];
  planes[5][0] = m[8];
  planes[5][1] = m[9];
  planes[5][2] = m[10];
  planes[5][3] = m[11];
  p = &planes[0][0];
  if (count != 0) {
    do {
      inv = 1.0f / NuVecMag((nuvec_s *)p);
      i++;
      p[0] = inv * p[0];
      p[1] *= inv;
      p[2] *= inv;
      p[3] = inv * p[3];
      p += 4;
    } while (i != count);
  }
}

// FUNCTION: LEGOBATMAN 0x00737020
void Frustum00736e20::FUN_00737020() {
  if (mode == 2) {
    __declspec(align(16)) nuvec_s t;
    f32 *pp = pos;
    t.x = dir[0] + pp[0];
    t.y = dir[1] + pp[1];
    t.z = dir[2] + pp[2];
    NuMtxLookAtD3D(&m0e0, pp, &t.x, g_unk009a7878);
    m180 = m0e0;
    FUN_006889b0(&m120, f38, f40, f3c, f34);
    m1c0 = m120;
    NuMtxMulH(&m200, &m180, &m1c0);
    FUN_006889b0(&m0a0, g_unk029f3d60 * 180.0 / 3.1415927410125732,
                 1.0f / g_unk029f3d68, g_unk029f3d6c, g_unk029f3d70);
    NuMtxInv(&m060, &g_unk029f3d20);
    if (on != 0) {
      FUN_00736e20();
    }
    return;
  }
  if (mode == 1) {
    FUN_006889b0(&m0a0, g_unk029f3d60 * 180.0 / 3.1415927410125732,
                 1.0f / g_unk029f3d68, g_unk029f3d6c, g_unk029f3d70);
    NuMtxInv(&m060, &g_unk029f3d20);
    if (on != 0) {
      *g_unk029f3d18 = (u32 *)(((u32)*g_unk029f3d18 + 15) & ~15);
      u32 **g = g_unk029f3d18;
      u32 g2 = g_unk029ee87c;
      i32 i = 0;
      if (i1260 != 0) {
        FrustumSub00736e20 *s = &subs[0];
        do {
          s->FUN_0072b080(g, g2);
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
  if (g_unk00adf718 == 0) {
    return;
  }
  if (g_unk00adf71c == 0) {
    return;
  }
  FUN_006889b0(&m0a0, g_unk029f3d60 * 180.0 / 3.1415927410125732,
               1.0f / g_unk029f3d68, g_unk029f3d6c, g_unk029f3d70);
  NuMtxInv(&m060, &g_unk029f3d20);
  if (on != 0) {
    *g_unk029f3d18 = (u32 *)(((u32)*g_unk029f3d18 + 15) & ~15);
    u32 **g = g_unk029f3d18;
    u32 g2 = g_unk029ee87c;
    i32 i = 0;
    if (i1260 != 0) {
      FrustumSub00736e20 *s = &subs[0];
      do {
        s->FUN_0072b080(g, g2);
        i++;
        s++;
      } while (i != i1260);
    }
  }
  i1260 = 0;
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
struct ShadowMtx00737410 {
  f32 m[16];
};
extern u32 g_unk009a1a7c;
extern u32 g_unk009696a0[4];
extern u32 g_unk00b109c0[4];
extern f32 g_unk008510a4;
void FUN_006e7280(void *dst, void *mtx);
void PostShadowSelectHandlers(i32 mode);
void FUN_00692d10(i32 a, void *b);
extern "C" void PCDeviceSetRenderState(i32 state, u32 value);

// Cursor-bump placement allocators (16-byte aligned), as in the callers.
inline void *operator new(size_t sz, char **cur) {
  u32 p = ((u32)*cur + 15) & ~15;
  *cur = (char *)(p + sz);
  return (void *)p;
}
inline void *operator new[](size_t sz, char **cur) {
  u32 p = ((u32)*cur + 15) & ~15;
  *cur = (char *)(p + sz);
  return (void *)p;
}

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
void FUN_0072b170(Out00737320 *out, Src00737320 *src, Item00737320 *in);
void NuMtxInvH(NUMTX *mi, const NUMTX *m0);
extern NUMTX g_unk00897df0;

struct Unk707da0Mtx {
  f32 f[16];
};

// Stand-in for 0x00707da0 (lives in unk_007040c0.cpp): gives FUN_00737320 its
// register convention.
static void FUN_00707da0(Item00737320 *in, Out00737320 *out) {
  Unk707da0Mtx m;
  Unk707da0Mtx a;
  Unk707da0Mtx b;
  Unk707da0Mtx c;
  m.f[0] = 1.0f;
  m.f[1] = 0.0f;
  m.f[2] = 0.0f;
  m.f[3] = 0.0f;
  m.f[4] = 0.0f;
  m.f[5] = 1.0f;
  m.f[6] = 0.0f;
  m.f[7] = 0.0f;
  m.f[8] = 0.0f;
  m.f[9] = 0.0f;
  m.f[10] = 2.0f;
  m.f[11] = 0.0f;
  m.f[12] = 0.0f;
  m.f[13] = 0.0f;
  m.f[14] = -1.0f;
  m.f[15] = 1.0f;
  NuMtxMulH((NUMTX *)&a, (NUMTX *)in, (NUMTX *)in + 1);
  b = a;
  NuMtxMulH((NUMTX *)&c, (NUMTX *)&b, (NUMTX *)&m);
  *(Unk707da0Mtx *)((char *)out + 0x10) = c;
}

// Stand-in for 0x00707e60 (lives in unk_007040c0.cpp): gives FUN_00737320 its
// register convention.
static void FUN_00707e60(Item00737320 *in, Out00737320 *out) {
  Unk707da0Mtx m;
  Unk707da0Mtx a;
  Unk707da0Mtx b;
  Unk707da0Mtx c;
  m.f[0] = 1.0f;
  m.f[1] = 0.0f;
  m.f[2] = 0.0f;
  m.f[3] = 0.0f;
  m.f[4] = 0.0f;
  m.f[5] = 1.0f;
  m.f[6] = 0.0f;
  m.f[7] = 0.0f;
  m.f[8] = 0.0f;
  m.f[9] = 0.0f;
  m.f[10] = 2.0f;
  m.f[11] = 0.0f;
  m.f[12] = 0.0f;
  m.f[13] = 0.0f;
  m.f[14] = -1.0f;
  m.f[15] = 1.0f;
  NuMtxMulH((NUMTX *)&a, (NUMTX *)in, (NUMTX *)in + 1);
  b = a;
  NuMtxMulH((NUMTX *)&c, (NUMTX *)&b, (NUMTX *)&m);
  *(Unk707da0Mtx *)((char *)out + 0x10) = c;
}

// Stand-in for 0x00707f20 (lives in unk_007040c0.cpp): gives FUN_00737320 its
// register convention.
static void FUN_00707f20(Src00737320 *src, Out00737320 *out) {
  NUMTX inv;
  NUMTX copy1;
  NUMTX product;
  NUMTX copy2;
  NUMTX result;
  NuMtxInvH(&inv, (const NUMTX *)((char *)src + 0x60));
  copy1 = inv;
  NuMtxMulH(&product, &copy1, (NUMTX *)((char *)out + 0x10));
  copy2 = product;
  NuMtxMulH(&result, &copy2, &g_unk00897df0);
  *(NUMTX *)((char *)out + 0x50) = result;
}

// STUB: LEGOBATMAN 0x00737320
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
    if (g_unk00adf718 != 0 && g_unk00adf71c != 0) {
      FUN_00707e60(item, out);
    } else {
      FUN_0072b170(out, src, item);
      FUN_00707f20(src, out);
      return out;
    }
  } else {
    FUN_00707da0(item, out);
  }
  FUN_00707f20(src, out);
  return out;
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
  axis.m[10] = g_unk008510a4;
  axis.m[11] = 0.0f;
  axis.m[12] = 0.0f;
  axis.m[13] = 0.0f;
  axis.m[14] = g_unk008510a4;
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
  FUN_006e7280(set->mtx, &axis);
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
      g_unk00b109c0[0] = g_unk009696a0[0];
      g_unk00b109c0[1] = g_unk009696a0[1];
      g_unk00b109c0[2] = g_unk009696a0[2];
      g_unk00b109c0[3] = g_unk009696a0[3];
      FUN_00692d10(0x37, g_unk009696a0);
      NuDisplayListDrawItems(set->lists[i]->first);
    }
  }
  for (i32 i = 0; i < set->count; i++) {
    i32 idx = set->pending[i];
    NuThreadCriticalSectionBegin(g_unk029f45f4);
    DrawBucket007330f0 **slot = &g_unk029f4594[idx];
    i32 n = (*slot)->n0;
    void **list = (*slot)->l0;
    i32 j = 0;
    if (n != 0) {
      do {
        NuDisplayListDrawItems(((void **)list[j])[1]);
        j++;
      } while (j != n);
    }
    NuDisplayListDrawItems((char *)*slot + 0x10);
    NuThreadCriticalSectionEnd(g_unk029f45f4);
  }
  PostShadowSelectHandlers(0);
}

extern "C" void *NuPtrBlockFix(void *block);
extern void FUN_0070b740(void *a, u32 base, u32 extra);
extern void *FUN_0072c390(void *h, u32 base, i32 mode, u32 extra);
extern void Unk_006fceb0(void);

struct Hdr00737650 {
  u32 a;
  u32 off;
  u8 *ptr;
};

// FUNCTION: LEGOBATMAN 0x00737650
void *FUN_00737650(u16 tag, Hdr00737650 **pp) {
  Hdr00737650 *p = *pp;
  u32 a = p->a;
  if ((p->off & 0xffffff00) == 0x414e4900) {
    return NuPtrBlockFix(p);
  }
  if ((a & 0xffffff00) == 0x414e4900) {
    FUN_0070b740(p, (u32)p, 0);
    return p;
  }
  if (a != 2) {
    Unk_006fceb0();
  }
  u32 base = (u32)p - p->off;
  (*pp)->ptr = (u8 *)FUN_0072c390(p->ptr, base, 0, 0);
  *(u16 *)((*pp)->ptr + 0xa) = tag;
  (*pp)->off = (u32)*pp;
  return (*pp)->ptr;
}

extern void FUN_0072d640(i32 a, i32 b, f32 c, i32 d);

extern "C" __int64 NuFileOpenSize(i32 id);
extern "C" i32 NuFileRead(i32 file, void *buf, i32 size);
extern void FUN_006fcea0(...);
extern void FUN_006fcec0(...);

// STUB: LEGOBATMAN 0x00737780
void *FUN_00737780(i32 a, i32 b, i32 c, i32 *out) {
  u32 *cursor = (u32 *)b;
  u32 limit = (u32)c;
  *out = 0;
  u32 start = *cursor;
  u8 *buf;
  i32 size;
  i32 f;
  if (start < limit && start != 0 && limit != 0) {
    f = NuFileOpen((char *)a, 0);
    if (f == 0) {
      FUN_006fcec0(a);
      return 0;
    }
    size = (i32)NuFileOpenSize(f);
    u32 al = *cursor + 0xf;
    u32 end = (al & 0xfffffff0) + size;
    buf = (u8 *)(al & 0xfffffff0);
    *cursor = end;
    if (*cursor > limit) {
      FUN_006fcea0(a);
      *cursor = start;
      NuFileClose(f);
      return 0;
    }
    NuFileRead(f, buf, size);
    NuFileClose(f);
    if ((*(u32 *)(buf + 4) & 0xffffff00) == 0x414e4900) {
      void *r = NuPtrBlockFix(buf);
      *out = (i32)r;
      return r;
    }
    *out = (i32)buf;
    return FUN_00737650(size, (Hdr00737650 **)out);
  }
  FUN_006fcea0(a, start, limit);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00737910
void FUN_00737910(i32 a, i32 b, f32 c, i32 d) { FUN_0072d640(a, b, c, d); }

// FUNCTION: LEGOBATMAN 0x00737880
void FUN_00737880(i32 a, i32 b, i32 c) {
  i32 v = 0;
  FUN_00737780(a, b, c, &v);
}
// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00737930
void NuQFntPrintCharWHook(void *, VUFNT *font, u16 *text, u32 flags) {
  NuQFntPrintCharW(font, text, flags);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00737950
void NuQFntPrintW(VUFNT *font, u16 *text) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font != NULL) {
    NuQFntPrintCharW(font, text, NuQFntMode);
  }
}

void NuQFntUTF8toQCode(VUFNT *font, char *text, u16 *encoded);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00737980
void NuQFntPrintU(VUFNT *font, char *text) {
  u16 encoded[1024];
  if (font == NULL) {
    font = system_qfont;
  }
  if (font != NULL && text != NULL) {
    NuQFntUTF8toQCode(font, text, encoded);
    NuQFntPrintCharW(font, encoded, NuQFntMode);
  }
}

#include "nuspecial.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef void (*ANI3_ROOT_CALLBACK)(NUMTX *, void *, NUVEC *, NUVEC *, NUVEC *,
                                   f32);

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

#include "nuhgobj_unk.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct ANI3_HEADER { // size 0x3c
  i32 magic;                 // 0x00
  u16 node_count;            // 0x04
  u16 key_count;             // 0x06
  u16 key_stride;            // 0x08
  u16 frame_count;           // 0x0a
  u16 curve_count;           // 0x0c
  u16 first_frame;           // 0x0e
  u8 end_frame;              // 0x10
  u8 constant_index;         // 0x11
  u8 fixed_up;               // 0x12 (pointers fixed up after loading)
  u8 format_flags;           // 0x13
  u16 next_block;            // 0x14
  u16 declared_end_frame;    // 0x16
  u8 pad_18[4];              // 0x18
  f32 minimum;               // 0x1c
  f32 scale;                 // 0x20
  ANI3_SCALEMIN *scale_min;  // 0x24
  i16 *constants;            // 0x28
  u16 *curve_types;          // 0x2c
  u8 *keys;                  // 0x30
  u8 *node_flags;            // 0x34
  void *extra_data;          // 0x38
} ANI3_HEADER;

void NuHGobjEvalAnim2Root(NUHGOBJ_EVAL *, ANI3_HEADER *, f32, i32,
                          NUHGOBJ_JOINT_OVERRIDE *, struct numtx_s *,
                          ANI3_ROOT_CALLBACK, void *);

extern i32 g_unk029f3f38;

// FUNCTION: LEGOBATMAN 0x007379f0
void NuQFntPrintVU(VUFNT *font, const char *fmt, va_list args) {
  char buf[0x400];
  vsprintf(buf, fmt, args);
  NuQFntPrintU(font, buf);
}

void NuQFntMoveRS(void *stream, VUFNT *font, f32 x, f32 y, f32 z);
f32 FUN_007106b0(VUFNT *font, char *text);

// FUNCTION: LEGOBATMAN 0x00737a50
void NuQFntPrintEx(VUFNT *font, i32 x, i32 y, i32 alignment, const char *format,
                   ...) {
  char text[1024];
  va_list arguments;
  i32 width;
  i32 left;

  if (g_unk029f3f40 < 16) {
    g_unk029edb20[g_unk029f3f40++] = g_unk029f3f38;
  }
  g_unk029f3f38 = 2;
  va_start(arguments, format);
  vsprintf(text, format, arguments);
  va_end(arguments);
  width = (i32)FUN_007106b0(font, text);
  switch (alignment) {
  case 0x10:
    left = x;
    break;
  case 0x20:
    left = x - width;
    break;
  case 0x40:
    left = x - width / 2;
    break;
  default:
    left = x;
    break;
  }
  {
    VUFNT *f = font;
    if (f == NULL) {
      f = system_qfont;
    }
    if (f != NULL) {
      void *stream;
      if (g_unk029f3f38 & 2) {
        stream = NULL;
      } else {
        stream = (char *)*(void **)((char *)f + 0x40) + 4;
      }
      NuQFntMoveRS(stream, f, (f32)left, (f32)y, 0.0f);
    }
  }
  NuQFntPrintU(font, text);
  if (g_unk029f3f40 > 0) {
    g_unk029f3f38 = g_unk029edb20[--g_unk029f3f40];
  }
}

// FUNCTION: LEGOBATMAN 0x00737c00
void NuQFntPrint2dU(VUFNT *font, char *text) {
  if (g_unk029f3f40 < 16) {
    g_unk029edb20[g_unk029f3f40++] = g_unk029f3f38;
  }
  g_unk029f3f38 = 2;
  NuQFntPrintU(font, text);
  if (g_unk029f3f40 > 0) {
    g_unk029f3f38 = g_unk029edb20[--g_unk029f3f40];
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00737d30
void NuHGobjEvalAnim2(NUHGOBJ_EVAL *object, ANI3_HEADER *animation, f32 time,
                      i32 override_count, NUHGOBJ_JOINT_OVERRIDE *overrides,
                      NUMTX *matrices) {
  NuHGobjEvalAnim2Root(object, animation, time, override_count, overrides,
                       matrices, NULL, NULL);
}

struct Unk7386c0 {
  void FUN_00734e20();
  Unk7386c0 *FUN_007386c0(unsigned int flags);
};

extern void FUN_0073d2ca(void *p);

extern void NuRndrEndScene(void);

void FUN_006fceb0(void);
void FUN_0072ee60(i32 a, u32 *b, f32 c, i32 d, f32 e, f32 f, i32 g, i32 h,
                  i32 i, i32 j, i32 k);

// FUNCTION: LEGOBATMAN 0x00737d60
void FUN_00737d60(i32 a, u32 *b, f32 c, i32 d, f32 e, f32 f, i32 g, i32 h,
                  i32 i) {
  if ((*b & 0xffffff00) == 0x414e4900) {
    FUN_0072ee60(a, b, c, d, e, f, g, h, i, 0, 0);
    return;
  }
  FUN_006fceb0();
}

// FUNCTION: LEGOBATMAN 0x00737e10
void FUN_00737e10(void) { NuRndrEndScene(); }

struct Unk00737dc0Scene {
  i32 scene_id;
  char pad4[0x34];
  i32 dyn_light_count;
  char pad3c[0x25c - 0x3c];
};
extern Unk00737dc0Scene g_unk029f2b30;
extern Unk00737dc0Scene g_unk029e3dc0[];
extern i32 g_unk029df988;
i32 FUN_00732d50(void);

// FUNCTION: LEGOBATMAN 0x00737dc0
void NuRndrEndScene(void) {
  i32 scene_id = FUN_00732d50();
  g_unk029f2b30.scene_id = scene_id;
  if (g_unk029f2b30.dyn_light_count != 0 && scene_id != -1) {
    g_unk029f2b30.scene_id = -1;
  }
  g_unk029e3dc0[g_unk029df988] = g_unk029f2b30;
  g_unk029df988 += 1;
}

struct Unk7380a0Cam {
  char pad0[0x1c];
  i32 f1c;
};
struct Unk7380a0Inner {
  i32 f0;
  char pad4[4];
  Unk7380a0Cam *cam;
  char padc[0x14 - 0xc];
  i32 f14;
  i32 f18;
  char pad1c[0x20 - 0x1c];
  i32 f20;
  i32 f24;
  u32 f28;
};
struct Unk7380a0Obj {
  char pad0[0x1c];
  i32 f1c;
  char pad20[0x120 - 0x20];
  Unk7380a0Inner inner;
};
extern i32 g_unk009a6eb8;
extern i32 g_unk009a7210;
extern void *g_unk029f3fac;
extern i32 g_unk029f3fb8;
extern i32 g_unk029f3d90;
void SetCameraUnk716b20(void *cam);
void FUN_00731560(void *);
void NuVisiInstTree(void *result, void *scene);
void FUN_006f1e80(i32 a);

// STUB: LEGOBATMAN 0x007380a0
void *FUN_007380a0(i32 unused, Unk7380a0Obj *obj) {
  Unk7380a0Inner *in;
  if (obj == 0 || g_unk009a6eb8 == 0) {
    return 0;
  }
  SetCameraUnk716b20(g_unk029f3fac);
  in = &obj->inner;
  in->f20 = 0;
  in->f24 = 0;
  if (in->cam != 0) {
    in->f0 = in->cam->f1c;
  } else {
    in->f0 = obj->f1c;
  }
  in->f28 &= 0xffffffea;
  if (in->f18 != 0 && g_unk009a7214 != 0) {
    FUN_00731560(obj);
  } else if (in->f14 != 0 && g_unk009a7210 != 0) {
    in->f20 = (i32)obj;
    NuVisiInstTree(in, obj);
    in->f28 |= 1;
  }
  if (g_unk029f3fb8 == 1) {
    FUN_006f1e80((i32)&g_unk029f3d90);
  }
  return in;
}

// FUNCTION: LEGOBATMAN 0x007386c0
Unk7386c0 *Unk7386c0::FUN_007386c0(unsigned int flags) {
  FUN_00734e20();
  if (flags & 1) {
    FUN_0073d2ca(this);
  }
  return this;
}

// The post filter set-up: each filter is bump-allocated from the permanent
// buffer (16-byte aligned) and constructed in place.
struct NuPostFilterBase {
  NuPostFilterBase() : enabled(false) {}
  virtual ~NuPostFilterBase() {}
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
  virtual void reset();
  virtual void resetAll();
  virtual bool isEnabled();

  bool enabled; // 0x04
};

struct NuMainFilter : NuPostFilterBase {
  NuMainFilter();
};
struct NuProcessColourFilter : NuPostFilterBase {
  NuProcessColourFilter();
};
struct NuSSAOFilter : NuPostFilterBase {
  NuSSAOFilter();
};
struct Unk729390 : NuPostFilterBase {
  Unk729390();
};

struct PortSlot7386e0 {
  i32 index;
  void *manager;
};
struct NuMotionFilter : NuPostFilterBase {
  __forceinline NuMotionFilter() : f_b8(0.0f) {
    port_out.index = -1;
    port_out.manager = 0;
    port_color.index = -1;
    port_color.manager = 0;
    port_velocity.index = -1;
    port_velocity.manager = 0;
    port_depth.index = -1;
    port_depth.manager = 0;
    f_b0 = 1.0f;
    f_b4 = 1.0f;
  }
  PortSlot7386e0 port_out;      // 0x08
  PortSlot7386e0 port_color;    // 0x10
  PortSlot7386e0 port_velocity; // 0x18
  PortSlot7386e0 port_depth;    // 0x20
  u8 pad28[0xb0 - 0x28];
  f32 f_b0;
  f32 f_b4;
  f32 f_b8;
};
struct NuMotionAccumFilter : NuPostFilterBase {
  NuMotionAccumFilter()
      : f10(0), f14(1.0f), f18(0.0f), f1c(1), f20(0), f24(0), f28(0), f29(0) {}
  u8 pad08[0x10 - 0x8];
  i32 f10;
  f32 f14;
  f32 f18;
  i32 f1c;
  i32 f20;
  i32 f24;
  u8 f28;
  u8 f29;
  u8 pad2a[0xb0 - 0x2a];
};
struct NuSpeedBlurFilter : NuPostFilterBase {
  u8 pad08[0x20 - 0x8];
};
struct NuDeferredFilter : NuPostFilterBase {
  NuDeferredFilter() : f38(0), f3c(0.0f) {}
  u8 pad08[0x38 - 0x8];
  i32 f38;
  f32 f3c;
  u8 pad40[0x54 - 0x40];
};
struct Unk897c70Filter : NuPostFilterBase {
  u8 pad08[0x10 - 0x8];
};

inline void *operator new(size_t, void *p) { return p; }

// GLOBAL: LEGOBATMAN 0x029f1960
extern u32 g_unk029f1960;
// GLOBAL: LEGOBATMAN 0x029f3f74
extern u32 g_unk029f3f74;
// GLOBAL: LEGOBATMAN 0x029f3f78
extern u32 g_unk029f3f78;
// GLOBAL: LEGOBATMAN 0x029f464c
extern u32 g_unk029f464c;
// GLOBAL: LEGOBATMAN 0x029f3e04
extern NuPostFilterBase *g_unk029f3e04;
// GLOBAL: LEGOBATMAN 0x029f3e08
extern NuPostFilterBase *g_unk029f3e08;
// GLOBAL: LEGOBATMAN 0x029f3e0c
extern NuPostFilterBase *g_unk029f3e0c;
// GLOBAL: LEGOBATMAN 0x029f3e10
extern NuPostFilterBase *g_unk029f3e10;
// GLOBAL: LEGOBATMAN 0x029f3e14
extern NuPostFilterBase *g_unk029f3e14;
// GLOBAL: LEGOBATMAN 0x029f3e18
extern NuPostFilterBase *g_unk029f3e18;
// GLOBAL: LEGOBATMAN 0x029f3e1c
extern NuPostFilterBase *g_unk029f3e1c;
// GLOBAL: LEGOBATMAN 0x029f3e20
extern NuPostFilterBase *g_unk029f3e20;
// GLOBAL: LEGOBATMAN 0x029f3e24
extern NuPostFilterBase *g_unk029f3e24;
// GLOBAL: LEGOBATMAN 0x029f3e28
extern u32 g_unk029f3e28;
// GLOBAL: LEGOBATMAN 0x029df984
extern u32 g_unk029df984;
// GLOBAL: LEGOBATMAN 0x029f2d98
extern u32 g_unk029f2d98;
// GLOBAL: LEGOBATMAN 0x029f3dfc
extern i32 g_unk029f3dfc;
// GLOBAL: LEGOBATMAN 0x029f3e00
extern u8 g_unk029f3e00;
void Unk_006e4790(u32 *a, i32 b);
i32 Unk_006e47a0(void);
void FUN_006f6f50(u32 a, u32 b);
void Unk_006fced0(f64 seconds);
void InitPostFilterPrograms(u32 *a, i32 b, u32 w, u32 h);

#define PFPTR g_unk029f464c
#define PFALIGN (PFPTR = (PFPTR + 15) & ~15u)

// STUB: LEGOBATMAN 0x007386e0
void FUN_007386e0(u32 flags, u32 *time, i32 arg2) {
  u32 w = g_unk029f3f74;
  u32 h = g_unk029f3f78;
  g_unk029f1960 = flags;
  if (flags & 0xc) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0x168;
    NuPostFilterBase *r = m ? new (m) NuMainFilter() : 0;
    g_unk029f3e04 = r;
  }
  if (flags & 0x10) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0xbc;
    NuPostFilterBase *r = m ? new (m) NuMotionFilter() : 0;
    g_unk029f3e0c = r;
    g_unk029f3e28 |= 0x20;
  }
  if (flags & 0x40) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0xb0;
    NuPostFilterBase *r = m ? new (m) NuMotionAccumFilter() : 0;
    g_unk029f3e10 = r;
  }
  if (flags & 0x80) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0x20;
    NuPostFilterBase *r = m ? new (m) NuSpeedBlurFilter() : 0;
    g_unk029f3e14 = r;
  }
  if (flags & 0x200) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0x1c;
    NuPostFilterBase *r = m ? new (m) NuProcessColourFilter() : 0;
    g_unk029f3e18 = r;
  }
  if (flags & 0x400) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0x218;
    NuPostFilterBase *r = m ? new (m) NuSSAOFilter() : 0;
    g_unk029f3e1c = r;
  }
  if (flags & 0x100) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0x28;
    NuPostFilterBase *r = m ? new (m) Unk729390() : 0;
    g_unk029f3e20 = r;
  }
  if (flags & 0x20) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0x54;
    NuPostFilterBase *r = m ? new (m) NuDeferredFilter() : 0;
    g_unk029f3e08 = r;
    g_unk029f3e28 |= 0x10;
  }
  PFALIGN;
  void *m = (void *)PFPTR;
  PFPTR += 0x10;
  NuPostFilterBase *r = m ? new (m) Unk897c70Filter() : 0;
  g_unk029f3e24 = r;
  g_unk029df984 = *time;
  Unk_006e4790(time, arg2);
  FUN_006f6f50(w, h);
  if (flags & 0xc) {
    g_unk029f3e04->initTextureResources(w, h);
  }
  if (flags & 0x10) {
    g_unk029f3e0c->initTextureResources(w, h);
  }
  if (flags & 0x40) {
    g_unk029f3e10->initTextureResources(w, h);
  }
  if (flags & 0x80) {
    g_unk029f3e14->initTextureResources(w, h);
  }
  if (flags & 0x200) {
    g_unk029f3e18->initTextureResources(w, h);
  }
  if (flags & 0x400) {
    g_unk029f3e1c->initTextureResources(w, h);
  }
  if (flags & 0x100) {
    g_unk029f3e20->initTextureResources(w, h);
  }
  if (flags & 0x20) {
    g_unk029f3e08->initTextureResources(w, h);
  }
  g_unk029f3e24->initTextureResources(w, h);
  Unk_006e47a0();
  u32 now = *time;
  g_unk029f2d98 = now;
  now -= g_unk029df984;
  Unk_006fced0((f64)now * 9.5367431640625e-07);
  InitPostFilterPrograms(time, arg2, w, h);
  if (flags & 0xc) {
    g_unk029f3e04->initResources();
  }
  if (flags & 0x10) {
    g_unk029f3e0c->initResources();
  }
  if (flags & 0x40) {
    g_unk029f3e10->initResources();
  }
  if (flags & 0x80) {
    g_unk029f3e14->initResources();
  }
  if (flags & 0x200) {
    g_unk029f3e18->initResources();
  }
  if (flags & 0x400) {
    g_unk029f3e1c->initResources();
  }
  if (flags & 0x100) {
    g_unk029f3e20->initResources();
  }
  if (flags & 0x20) {
    g_unk029f3e08->initResources();
  }
  g_unk029f3e24->initResources();
  g_unk029f3dfc = 0;
  g_unk029f3e00 = 0;
}

struct Unk738b70 {
  void FUN_00734e20();
  Unk738b70 *FUN_00738b70(unsigned int flags);
};

// FUNCTION: LEGOBATMAN 0x00738b70
Unk738b70 *Unk738b70::FUN_00738b70(unsigned int flags) {
  FUN_00734e20();
  if (flags & 1) {
    FUN_0073d2ca(this);
  }
  return this;
}

extern f32 g_unk008570a4;
extern Pool00734d00 g_pool029f5580;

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

struct DynLight738df0 {
  void *f0;
  char f4;
  char pad[0x12e4 - 5];
  int f12e4;
  char pad2[0x12f0 - 0x12e8];
  void FUN_00737020();
};
extern DynLight738df0 g_dynamicLights[20];
extern char g_dynamicLightUsed[20];
extern DynLight738df0 *nuspecial_shadow_manager;
extern int g_unk029e6384[];
extern int g_unk029e6404;

// STUB: LEGOBATMAN 0x00738df0
void FUN_00738df0() {
  int i = 0;
  DynLight738df0 *l = g_dynamicLights;
  do {
    if (g_dynamicLightUsed[i] && l->f4 && l->f12e4 == 0) {
      if (l->f0 == 0) {
        nuspecial_shadow_manager = l;
      } else {
        g_unk029e6384[g_unk029e6404] = (int)l;
        g_unk029e6404 += 1;
      }
      l->f12e4 = 1;
      l->FUN_00737020();
    }
    l++;
    i++;
  } while (l != g_dynamicLights + 20);
}

struct ClipV4 {
  f32 x, y, z, w;
};
struct ClipV3 {
  f32 x, y, z;
};
struct ClipBox00738e60 {
  ClipV4 mn;
  ClipV4 mx;
};
// GLOBAL: LEGOBATMAN 0x0094c0a4
extern char g_unk0094c0a4;
// GLOBAL: LEGOBATMAN 0x0094c09c
extern i32 g_shadowMethod;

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
class PCFrustumClipSet {
public:
  bool TestBox(const NUVEC *minimum, const NUVEC *maximum, i32 group_index);
};

void NuMtxLookAtD3D(void *m, f32 *from, f32 *to, f32 *up);
void FUN_00688cf0(void *m, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);
void NuVecMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m);
// GLOBAL: LEGOBATMAN 0x009a2338
extern f32 g_unk009a2338;
// GLOBAL: LEGOBATMAN 0x009a233c
extern f32 g_unk009a233c;

// STUB: LEGOBATMAN 0x00736250
int ClipLight738e60::FUN_00736250(ClipV4 *a, ClipV4 *b) {
  __declspec(align(16)) ClipV4 corner[8];
  ClipV4 tmp;
  ClipV4 v;
  ClipV4 mn;
  ClipV4 mx;
  NUMTX m100s;
  NUMTX m140s;
  char *m100 = (char *)&m100s;
  char *m140 = (char *)&m140s;
  i32 best = -1;
  i32 i = 0;
  bool refit = false;
  f32 lo, hi;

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

  if (count != 0) {
    char *it = (char *)this + 0x180;
    do {
      mn.x = mn.y = mn.z = mn.w = 3.4028234663852886e+38f;
      mx.x = mx.y = mx.z = mx.w = -3.4028234663852886e+38f;
      for (i32 k = 0; k < 8; k++) {
        NuVecMtxTransform((nuvec_s *)&v, (nuvec_s *)&corner[k], (numtx_s *)it);
        ClipV4 *r0 = ClipVec4Min(&tmp, &v, &mn);
        mn = *r0;
        ClipV4 *r1 = ClipVec4Max(&tmp, &v, &mx);
        mx = *r1;
      }
      mx.z += 20.0;
      f32 sx = 1.0f / *(f32 *)(it + 0x40);
      f32 sy = 1.0f / *(f32 *)(it + 0x54);
      f32 nsx = -sx;
      lo = mn.x > nsx ? mn.x : nsx;
      hi = mx.x < sx ? mx.x : sx;
      f32 wx = hi - lo;
      f32 loy = mn.y > -sy ? mn.y : -sy;
      f32 hiy = mx.y < sy ? mx.y : sy;
      f32 wy = hiy - loy;
      f32 dim = wx < wy ? wx : wy;
      if (10.0f > dim) {
        bool take = best < 0;
        if (!take) {
          f32 s0 = *(f32 *)(m140 + 0x00);
          f32 s1 = *(f32 *)(m140 + 0x14);
          f32 bm = s0 < s1 ? s0 : s1;
          take = !(2.0 / bm <= dim);
        }
        if (take) {
          best = i;
          refit = true;
          f32 q = -*(f32 *)(it + 0x78) / *(f32 *)(it + 0x68);
          f32 r = 1.0f / *(f32 *)(it + 0x68);
          for (i32 k = 0; k < 16; k++) {
            ((f32 *)m100)[k] = ((f32 *)(it + 0x40))[k];
          }
          f32 cx = (lo + hi) * 0.5f;
          f32 cy = (loy + hiy) * 0.5f;
          FUN_00688cf0(m140, cx - dim * 0.5f, cx + dim * 0.5f, cy - dim * 0.5f,
                       cy + dim * 0.5f, q, q + r);
        }
      }
      i++;
      it += 0x2d0;
    } while (i != count);
  }

  if (best == -1) {
    best = count;
    count = best + 1;
    if (count >= 6) {
      count--;
      return 0;
    }
    char *it = (char *)this + 0x180 + best * 0x2d0;
    nuvec_s c;
    c.x = (a->x + b->x) * 0.5f;
    c.y = (a->y + b->y) * 0.5f;
    c.z = (a->z + b->z) * 0.5f;
    f32 *dir = (f32 *)((char *)this + 0x20);
    nuvec_s eye;
    eye.x = c.x - dir[0] * 100.0;
    eye.y = c.y - dir[1] * 100.0;
    eye.z = c.z - dir[2] * 100.0;
    nuvec_s up = {0.0f, 0.0f, 0.0f};
    NuMtxLookAtD3D(it, &eye.x, &c.x, &up.x);
    mn.x = mn.y = mn.z = mn.w = 3.4028234663852886e+38f;
    mx.x = mx.y = mx.z = mx.w = -3.4028234663852886e+38f;
    for (i32 k = 0; k < 8; k++) {
      NuVecMtxTransform((nuvec_s *)&v, (nuvec_s *)&corner[k], (numtx_s *)it);
      ClipV4 *r0 = ClipVec4Min(&tmp, &v, &mn);
      mn = *r0;
      ClipV4 *r1 = ClipVec4Max(&tmp, &v, &mx);
      mx = *r1;
    }
    mx.z += 20.0;
    FUN_00688cf0(it + 0x40, mn.x, mx.x, mn.y, mx.y, mn.z, mx.z);
    NuMtxMulH((numtx_s *)(it + 0x80), (numtx_s *)it, (numtx_s *)(it + 0x40));
    *g_unk029f3d18 = (u32 *)(((u32)*g_unk029f3d18 + 15) & ~15);
    ((FrustumSub00736e20 *)it)->FUN_0072b080(g_unk029f3d18, g_unk029ee87c);
    *(f32 *)(it + 0xc0) = g_unk009a2338;
    *(f32 *)(it + 0xc4) = g_unk009a233c;
  } else if (refit) {
    char *it = (char *)this + 0x180 + best * 0x2d0;
    for (i32 k = 0; k < 16; k++) {
      ((f32 *)it)[k] = ((f32 *)m100)[k];
    }
    for (i32 k = 0; k < 16; k++) {
      ((f32 *)(it + 0x40))[k] = ((f32 *)m140)[k];
    }
    NuMtxMulH((numtx_s *)(it + 0x80), (numtx_s *)m100, (numtx_s *)m140);
  }
  {
    char *it = (char *)this + 0x180 + best * 0x2d0;
    ClipV4 *r0 = ClipVec4Min(&tmp, a, (ClipV4 *)(it + 0x160));
    *(ClipV4 *)(it + 0x160) = *r0;
    ClipV4 *r1 = ClipVec4Max(&tmp, b, (ClipV4 *)(it + 0x170));
    *(ClipV4 *)(it + 0x170) = *r1;
  }
  return 1 << best;
}

// STUB: LEGOBATMAN 0x00738e60
int ClipLight738e60::FUN_00738e60(ClipV4 *a, ClipV4 *b) {
  i32 i = 0;
  if (g_unk0094c0a4 == 0 || g_shadowMethod != 2) {
    return 0;
  }
  __declspec(align(16)) ClipV4 mn;
  ClipV4 mx;
  ClipVec4Min(&mn, a, b);
  ClipVec4Max(&mx, a, b);
  if (type == 1) {
    return FUN_00735180(&mn, &mx);
  }
  if (type == 0 && g_unk00adf718 != 0 && g_unk00adf71c != 0) {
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

// FUNCTION: LEGOBATMAN 0x00738fb0
Unk738fb0 *Unk738fb0::FUN_00738fb0() {
  f0c0 = g_unk008570a4;
  f2cc = 0;
  f240 = 0;
  f0c4 = 0.0f;
  f0d0 = 1.0f;
  i32 *p = e;
  for (int i = 2; i != 0; i--) {
    *(void **)(p + 2) = g_pool029f5580.Alloc();
    *p = 0;
    p++;
  }
  return this;
}

struct Item739020 {
  numtx_s m0;
  numtx_s proj;
  char pad80[0x2d0 - 0x80];
};

struct Unk73a5e0Light {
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
  f32 i44, i48, i4c, i50;
  f32 f54, f58, f5c;
  numtx_s m60;
  char pad_a0[0x180 - 0xa0];
  Item739020 items[6];
  i32 count;
};

struct Unk73a5e0Out {
  i32 type;
  u8 b4, b5, pad6[2];
  nuvec_s pos;
  nuvec_s dir;
  nuvec_s tpos;
  u32 pad2c;
  nuvec_s tdir;
  u32 pad3c;
  f32 f40, f44, f48, f4c, f50;
  i32 i54;
  numtx_s inv;
  u8 b98;
  u8 pad99[3];
  f32 i9c, ia0, ia4;
  f32 fa8, fac, fb0;
  nuvec_s v_b4;
  f32 fc0, fc4, fc8, fcc, fd0, fd4, fd8, fdc, fe0;
  numtx_s sm;
  i32 count;
  i32 *arr;
  char padx[0x23c - 0x12c];
};

struct Src007396f0;
void *FUN_00737320(Src007396f0 *src, void *item, char **cursor, int arg);
void FUN_00707840(Unk73a5e0Out *d, int arg);
int FUN_00716930(nuvec_s *pts, int count, numtx_s *m);
extern "C++" int NuCameraSphereCulled(nuvec_s *v, f32 r, numtx_s *m);
f32 NuSinApprox(i32 angle);
void NuVecMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m);
void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);
void NuMtxGetPerspectiveD3D(numtx_s *m, f32 *fovy, f32 *aspect, f32 *zn,
                            f32 *zf);
// GLOBAL: LEGOBATMAN 0x00851018
extern f64 g_unk00851018;
// GLOBAL: LEGOBATMAN 0x00856f30
extern f64 g_unk00856f30;

// STUB: LEGOBATMAN 0x00739020
void FUN_00739020(Unk73a5e0Light *l, char **cursor, i32 arg, void **arr,
                  i32 *out) {
  *out = 0;
  if (NuCameraSphereCulled(&l->pos, l->f34, &numtx_identity)) {
    return;
  }
  if (l->b5 != 0) {
    Unk73a5e0Out *d = (Unk73a5e0Out *)(((u32)*cursor + 0xf) & ~0xf);
    *cursor = (char *)d + 0x23c;
    arr[*out] = d;
    *out += 1;
    d->type = 1;
    d->b4 = 1;
    d->b5 = 0;
    d->pos = l->pos;
    NuVecMtxTransform(&d->tpos, &l->pos, &l->m60);
    d->f40 = l->f30;
    d->f44 = l->f34;
    *(i32 *)&d->i9c = *(i32 *)&l->i48;
    *(i32 *)&d->ia0 = *(i32 *)&l->i4c;
    *(i32 *)&d->ia4 = *(i32 *)&l->i50;
    d->fa8 = l->f54;
    d->fac = l->f58;
    d->fb0 = l->f5c;
    d->v_b4 = d->tpos;
    d->fc0 = 1.0f / (d->f44 - d->f40);
    d->fc4 = d->i9c;
    d->fc8 = d->ia0;
    d->fcc = d->ia4;
    d->fd0 = d->f40;
    d->fd4 = d->fb0;
    d->fd8 = d->fa8;
    d->fdc = d->fac;
    d->fe0 = 0.0f;
  }
  if (g_unk0094c0a4 != 0 && g_shadowMethod == 2 && l->b6 != 0 &&
      l->count != 0) {
    Item739020 *item = l->items;
    for (i32 i = 0; i != l->count; i++, item++) {
      numtx_s invm;
      f32 fovy, aspect, zn, zf;
      NuMtxInv(&invm, &item->m0);
      NuMtxGetPerspectiveD3D(&item->proj, &fovy, &aspect, &zn, &zf);
      f32 half = (f32)(fovy * g_unk00851018);
      i32 ang = (i32)(half * g_unk00856f30);
      f64 t = NuSinApprox(ang) * zn;
      f32 h = (f32)(t / NuSinApprox(ang + 0x4000));
      f32 w = h * aspect;
      f32 r = zf / zn;
      nuvec_s pts[8];
      pts[0].x = -w;
      pts[0].y = -h;
      pts[0].z = zn;
      pts[1].x = -w;
      pts[1].y = h;
      pts[1].z = zn;
      pts[2].x = w;
      pts[2].y = h;
      pts[2].z = zn;
      pts[3].x = w;
      pts[3].y = -h;
      pts[3].z = zn;
      pts[4].x = -w * r;
      pts[4].y = -h * r;
      pts[4].z = zf;
      pts[5].x = -w * r;
      pts[5].y = h * r;
      pts[5].z = zf;
      pts[6].x = w * r;
      pts[6].y = h * r;
      pts[6].z = zf;
      pts[7].x = w * r;
      pts[7].y = -h * r;
      pts[7].z = zf;
      if (FUN_00716930(pts, 8, &invm)) {
        continue;
      }
      Unk73a5e0Out *d = (Unk73a5e0Out *)(((u32)*cursor + 0xf) & ~0xf);
      *cursor = (char *)d + 0x23c;
      arr[*out] = d;
      *out += 1;
      d->type = 2;
      d->b4 = 0;
      d->b5 = 1;
      d->pos = l->pos;
      d->dir.x = *(f32 *)((u8 *)item + 0x00);
      d->dir.y = *(f32 *)((u8 *)item + 0x10);
      d->dir.z = *(f32 *)((u8 *)item + 0x20);
      NuVecMtxTransform(&d->tpos, &l->pos, &l->m60);
      NuVecMtxRotate(&d->tdir, &d->dir, &l->m60);
      d->f40 = l->f30;
      d->f44 = l->f34;
      *(i32 *)&d->i9c = *(i32 *)&l->i48;
      *(i32 *)&d->ia0 = *(i32 *)&l->i4c;
      *(i32 *)&d->ia4 = *(i32 *)&l->i50;
      d->fa8 = l->f54;
      d->fac = l->f58;
      d->fb0 = l->f5c;
      d->f48 = h;
      d->f4c = aspect;
      d->f50 = r;
      d->i54 = -1;
      d->inv = invm;
      d->v_b4 = d->tpos;
      d->b98 = 1;
      d->fc0 = 1.0f / (d->f44 - d->f40);
      d->fc4 = d->i9c;
      d->fc8 = d->ia0;
      d->fcc = d->ia4;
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
      i32 *p = (i32 *)(((u32)*cursor + 0xf) & ~0xf);
      *cursor = (char *)(p + 1);
      d->arr = p;
      *d->arr = (i32)FUN_00737320((Src007396f0 *)l, item, cursor, arg);
      FUN_00707840(d, arg);
    }
  }
}

struct Src007396f0 {
  char pad0[0x180];
  char items[1];
  char pad1[0x1260 - 0x181];
  int count;
};

struct Dst007396f0 {
  char pad0[0x124];
  int count;
  void **arr;
};

void *FUN_00737320(Src007396f0 *src, void *item, char **cursor, int arg);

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

void FUN_00707840(Dst007395c0 *d, int arg);

// STUB: LEGOBATMAN 0x007395c0
void FUN_007395c0(Src007395c0 *src, char **cursor, int arg, void **arr,
                  int *out) {
  *out = 0;
  if (src->f6 == 0) {
    return;
  }
  int i = 0;
  if (src->count == 0) {
    return;
  }
  char *item = src->items;
  do {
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
    int *p = (int *)(((unsigned)*cursor + 0xf) & ~0xf);
    *cursor = (char *)(p + 1);
    d->f128 = p;
    *d->f128 = (int)FUN_00737320((Src007396f0 *)src, item, cursor, arg);
    FUN_00707840(d, arg);
    item += 0x2d0;
    i++;
  } while (i != src->count);
}

// STUB: LEGOBATMAN 0x007396f0
static void FUN_007396f0(Dst007396f0 *self, Src007396f0 *src, char **cursor,
                         int arg) {
  self->count = src->count;
  self->arr = new (cursor) void *[self->count];
  char *item = src->items;
  for (int i = 0; i < self->count; i++) {
    self->arr[i] = FUN_00737320(src, item, cursor, arg);
    item += 0x2d0;
  }
}

// Keeps FUN_007396f0 alive and static until its caller (0x0073a5e0) is in this
// file.
void Unk_InlineUser_007396f0(Dst007396f0 *self, Src007396f0 *src, char **cursor,
                             int arg) {
  FUN_007396f0(self, src, cursor, arg);
  self->count = 0;
  FUN_007396f0(self, src, cursor, arg);
}

struct M16_00739780 {
  f32 m[16];
};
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
// GLOBAL: LEGOBATMAN 0x00b109d0
extern M16_00739780 g_unkb109d0;
// GLOBAL: LEGOBATMAN 0x029965b0
extern M16_00739780 g_unk029965b0;
// GLOBAL: LEGOBATMAN 0x029dcbec
extern void *g_nutex_029dcbec;
// GLOBAL: LEGOBATMAN 0x029dcbf0
extern void *g_nutex_029dcbf0;
// GLOBAL: LEGOBATMAN 0x009d1020
extern char g_unk009d1020;
void FUN_006930d0(char *s);
void FUN_006f4a80(void *color, void *depth, u32 level);
void FUN_006ea560(char flag);
void NuMovieGrabClear(u32 flags, u32 color, f32 z);

// STUB: LEGOBATMAN 0x00739780
void Pass00739780::FUN_00739780(Set00739780 *set) {
  M16_00739780 saved_a = g_unkb109d0;
  M16_00739780 saved_b = g_unk029965b0;
  g_nutex_029dcbec = 0;
  g_nutex_029dcbf0 = 0;
  FUN_006930d0(0);
  for (i32 i = 0; i < set->count; i++) {
    FUN_006f4a80(color[i], depth[i], 0);
    if (g_unk009d1020 == 0) {
      FUN_006ea560(1);
    }
    NuMovieGrabClear(0x300, 0xffffffff, 1.0f);
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 1);
    PCDeviceSetRenderState(0x1b, 1);
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0x17, 4);
    FUN_00737410((ShadowSet00737410 *)set->sets[i]);
    if (g_unk009d1020 == 0) {
      FUN_006ea560(0);
    }
  }
  PCDeviceSetRenderState(0x34, 0);
  FUN_006e7280(&saved_a, &saved_b);
}

// FUNCTION: LEGOBATMAN 0x007398c0
void *FUN_007398c0(Hdr00737650 *block, int tag) {
  int fixed = 0;
  void *r = block;
  if (tag == 0) {
    return 0;
  }
  if ((*(u32 *)((char *)block + 4) & 0xffffff00) == 0x414e4900) {
    fixed = 1;
    r = NuPtrBlockFix(block);
  }
  block = (Hdr00737650 *)r;
  if (fixed == 0) {
    r = FUN_00737650(tag, &block);
  }
  return r;
}

extern int nuspecial_nshadowlights;
extern void *nuspecial_shadowlights[4];
extern int nuspecial_shadowLightClipOverrides[4];
extern int nuspecial_shadowLightHaveClipOverrides;

// STUB: LEGOBATMAN 0x00739910
extern "C" i32 _NuSpecialClipTestShadowLights(ClipV3 *minimum, ClipV3 *maximum,
                                              i32 force) {
  i32 any = 0;
  if (force) {
    nuspecial_shadowLightHaveClipOverrides = 0;
  }
  if (nuspecial_shadowLightHaveClipOverrides) {
    for (i32 light = 0; light != nuspecial_nshadowlights; ++light) {
      if (nuspecial_shadowLightClipOverrides[light] > 0) {
        any = 1;
        break;
      }
    }
  } else {
    ClipV4 min_copy;
    ClipV4 max_copy;
    for (i32 light = 0; light != nuspecial_nshadowlights; ++light) {
      *(ClipV3 *)&min_copy = *minimum;
      *(ClipV3 *)&max_copy = *maximum;
      ClipV4 min_box;
      __declspec(align(16)) ClipV4 max_box;
      max_box.x = max_copy.x;
      max_box.y = max_copy.y;
      max_box.z = max_copy.z;
      max_box.w = max_copy.w;
      min_box.x = min_copy.x;
      min_box.y = min_copy.y;
      min_box.z = min_copy.z;
      min_box.w = min_copy.w;
      i32 result = ((ClipLight738e60 *)nuspecial_shadowlights[light])
                       ->FUN_00738e60(&min_box, &max_box);
      nuspecial_shadowLightClipOverrides[light] = result;
      if (result > 0) {
        any = 1;
      }
    }
    nuspecial_shadowLightHaveClipOverrides = 1;
  }
  return any;
}
