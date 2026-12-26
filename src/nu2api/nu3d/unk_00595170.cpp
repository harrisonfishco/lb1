// nu2api/, file unknown: NuFmvBuffer (RTTI .?AVNuFmvBuffer@@, vtable
// 0x8686f4: deleting dtor, Unlock, Alloc, Free) and NuFmvStream::ReOpen
// (vtable 0x868708 slot 1), 0x595130..0x5951d8.

#include "../nucore/common.h"
#include "../numath/nuinline_unk.h"
#include "nucamera.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00595080
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x005950a0
static void NuPrim2DAddCLR(u32 c);
// FUNCTION: LEGOBATMAN 0x00595110
static void NuPrim2DAddUVInline(f32 u, f32 v);

extern "C" void NuHeapDestroy(void *heap);
extern "C" void *NuHeapAllocAligned(void *heap, u32 size, u32 alignment);
extern "C" void NuHeapFree(void *heap, void *ptr);

class NuFmvBuffer {
public:
  virtual ~NuFmvBuffer();
  virtual void Unlock();
  virtual void *Alloc(i32 size, i32 align);
  virtual void Free(void *ptr);

  u8 pad04[0x10 - 4];
  void *heap; // 0x10
  i32 count;  // 0x14
};

class NuFmvStream {
public:
  virtual void Vfn0() = 0;
  virtual bool ReOpen(char const *name);
};

struct Unk595130Varip {
  char *ptr;
};
extern "C++" void *NuHeapCreate(Unk595130Varip *buffer, void *buffer_end,
                                u32 size);

struct Unk595130 {
  char pad0[8];
  char *start;
  u32 size;
  void *heap;
  i32 f14;
  bool Init(Unk595130Varip *buf, char *end, i32 unused);
};

// FUNCTION: LEGOBATMAN 0x00595130
bool Unk595130::Init(Unk595130Varip *buf, char *end, i32 unused) {
  f14 = 0;
  start = buf->ptr;
  u32 sz = end - buf->ptr;
  Unk595130Varip v;
  v.ptr = start;
  size = sz;
  char *e = v.ptr + sz;
  heap = NuHeapCreate(&v, e, sz);
  return true;
}

// FUNCTION: LEGOBATMAN 0x00595170
void NuFmvBuffer::Unlock() { NuHeapDestroy(heap); }

// FUNCTION: LEGOBATMAN 0x00595180
void *NuFmvBuffer::Alloc(i32 size, i32 align) {
  void *ptr = NuHeapAllocAligned(heap, size, align);
  count++;
  return ptr;
}

// FUNCTION: LEGOBATMAN 0x005951b0
void NuFmvBuffer::Free(void *ptr) {
  count--;
  NuHeapFree(heap, ptr);
}

// FUNCTION: LEGOBATMAN 0x005951d0
bool NuFmvStream::ReOpen(char const *name) { return false; }

struct Unk005951e0Obj {
  virtual void Vfn0() = 0;
  virtual void Vfn1() = 0;
  virtual void Vfn2() = 0;
  virtual void Vfn3() = 0;
  virtual void Vfn4() = 0;
  virtual void Vfn5() = 0;
  virtual i32 GetState() = 0;
  i32 DrawWipe(void *material, f32 x_scale, f32 y_scale, f32 alpha);
};

extern nucamera_s *NuCameraCreate(void);
void NuCameraDestroy(NUCAMERA *camera);
i32 NuRndrBeginScene(i32 flags);
void NuRndrClear(i32 clear_flags, i32 background_colour, f32 alpha);
void NuCameraSet(i32 a);
void NuSpecialConstAlpha(i32 enabled, f32 alpha);
void NuSpecialConstTint(i32 a, nuvec_s *b);
void FUN_006f5b20(u32 primitive_type, u32 vertex_format,
                  struct PrimMtl *material);
void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);
void NuPrimFlushCount(void);
void NuRndrEndScene(void);
// GLOBAL: LEGOBATMAN 0x00a946b8
NUCAMERA g_unk00a946b8;
// GLOBAL: LEGOBATMAN 0x00a94724
u8 g_unk00a94724;

// FUNCTION: LEGOBATMAN 0x005951e0
i32 Unk005951e0Obj::DrawWipe(void *material, f32 x_scale, f32 y_scale,
                             f32 alpha) {
  if (!g_unk00a94724) {
    NUCAMERA *cam = NuCameraCreate();
    g_unk00a946b8 = *cam;
    NuCameraDestroy(cam);
    g_unk00a94724 = 1;
  }
  i32 state = GetState();
  if (state == 1) {
    NuRndrBeginScene(1);
    NuRndrClear(0xb00, 0, 1.0f);
    NuCameraSet((i32)&g_unk00a946b8);
    NuSpecialConstAlpha(0, 0.0f);
    NuSpecialConstTint(0, 0);
    FUN_006f5b20(0x10, 7, (struct PrimMtl *)material);
    u32 colour = (u8)(alpha * 127.0);
    colour |= (colour | ((0x7f00 | colour) << 8)) << 8;
    NuPrim2DAddUVInline(0.0f, 0.0f);
    NuPrim2DAddCLR(colour);
    f64 dy = y_scale * 112.0;
    f64 dx = x_scale * 320.0;
    NuPrim2DAddXYZ((f32)(320.0 - dx), (f32)(112.0 - dy), 0.0f);
    NuPrim2DAddUVInline(1.0f, 1.0f);
    NuPrim2DAddCLR(colour);
    NuPrim2DAddXYZ((f32)(dx + 320.0), (f32)(dy + 112.0), 0.0f);
    NuPrimFlushCount();
    NuRndrEndScene();
  }
  return state;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_00595170(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_005950a0(f32 *v, i32 i) { NuPrim2DAddCLR((u32)i); }

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_00595110(f32 *v, i32 i) {
  NuPrim2DAddUVInline(v[0], v[1]);
}
