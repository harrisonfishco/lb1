// nu2api/nu3d, file unknown (between nugscn_dlist.cpp and numtl_dlist.cpp,
// after NuPostFilter::copy/blur7x7): NuDeferredFilter (RTTI vtable 0x89835c),
// the PC NuDeferredFilterGen.

#include "../nucore/common.h"
#include <stdexcept>
#include <xutility>

struct nueffecttex_s;
struct nushaderprogram_s;
void Unk00530ca0(i32 state, i32 value); // render state

struct NuPostFilter {
  static void blurSM1(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst,
                      i32 dst_level, i32 a, i32 b, bool c, f32 scale,
                      nushaderprogram_s *program);
  static void blur7x7(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst,
                      i32 dst_level, i32 a, i32 b, bool c, f32 scale,
                      nushaderprogram_s *program);

  // GLOBAL: LEGOBATMAN 0x029dcbf8
  static nushaderprogram_s *blurSM1Program;
};

void Unk007002c0(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst,
                 i32 dst_level, i32 a, i32 b, bool c, f32 scale,
                 nushaderprogram_s *program); // shader model 2 path

// GLOBAL: LEGOBATMAN 0x009d10c4
extern i32 g_unk009d10c4; // pixel shader model

// GLOBAL: LEGOBATMAN 0x029f3e48
extern nushaderprogram_s *g_unk029f3e48; // blur program

// GLOBAL: LEGOBATMAN 0x0094c0bb
extern u8 g_unk0094c0bb;

// RTTI vtable 0x8982bc.
struct NuMainFilterGen {
  virtual ~NuMainFilterGen();
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();

  bool enabled; // 0x04
  u8 pad05[0x55 - 0x5];
  bool bloom_enabled; // 0x55
};

// RTTI vtable 0x8979e4.
struct NuMainFilter : NuMainFilterGen {
  virtual void render();

  void Unk006f7b30(); // the shader model 1 render path
};

// Slot order from the NuDeferredFilterGen vtable 0x897e34
// (src/nu2api/nu3d/nudeferredfilter_gen_unk.cpp).
struct NuDeferredFilter {
  virtual ~NuDeferredFilter();
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
  virtual void reset();
  virtual void resetAll();
  virtual bool isEnabled();
  virtual void template_blurLuminanceMap(); // 9

  bool enabled; // 0x04
  i32 program;  // 0x08, mip levels
  u8 pad0c[0x14 - 0xc];
  nueffecttex_s *tex14; // 0x14
  nueffecttex_s *tex18; // 0x18
};

// FUNCTION: LEGOBATMAN 0x006fa830
void NuPostFilter::blur7x7(nueffecttex_s *src, i32 src_level,
                           nueffecttex_s *dst, i32 dst_level, i32 a, i32 b,
                           bool c, f32 scale, nushaderprogram_s *program) {
  if (g_unk009d10c4 >= 2)
    Unk007002c0(src, src_level, dst, dst_level, a, b, c, scale, program);
  else
    blurSM1(src, src_level, dst, dst_level, a, b, c, scale, blurSM1Program);
}

class Unk6fa8b0Gen {
public:
  ~Unk6fa8b0Gen();
  Unk6fa8b0Gen *ScalarDelete(u32 flags);
};

// FUNCTION: LEGOBATMAN 0x006fa8b0
Unk6fa8b0Gen *Unk6fa8b0Gen::ScalarDelete(u32 flags) {
  this->~Unk6fa8b0Gen();
  if (flags & 1) {
    operator delete(this);
  }
  return this;
}

// FUNCTION: LEGOBATMAN 0x006fa8d0
void NuMainFilter::render() {
  if (g_unk0094c0bb)
    NuMainFilterGen::render();
  else if (bloom_enabled)
    Unk006f7b30();
}

// FUNCTION: LEGOBATMAN 0x006fa8f0
void NuDeferredFilter::template_blurLuminanceMap() {
  Unk00530ca0(0x16, 1);
  Unk00530ca0(0xf, 0);
  Unk00530ca0(0x1b, 0);
  Unk00530ca0(7, 0);
  Unk00530ca0(0x34, 0);
  NuPostFilter::blur7x7(tex14, 0, tex18, 0, 1, program, true, 1.0f,
                        g_unk029f3e48);
}

#include <stdarg.h>
#include <stddef.h>
#include <vector>

i32 NuRndrSwapScreen(i32 mode);

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006fb1c0
extern "C" i32 NuRndrSwapScreenEx(i32 mode, void (*callback)(void)) {
  if (callback != NULL) {
    callback();
  }
  return NuRndrSwapScreen(mode);
}

#include "../numath/numtx.h"

struct numtl_s;
typedef struct numtl_s NUMTL;
void NuMtlUpdate(NUMTL *mtl);
void NuMtxCalcDebrisFaceOn(NUMTX *m);

struct DdMaterial {
  u8 pad0[0x40];
  u32 attribs_low : 16;
  u32 lighting : 2;
  u32 vertex_colour : 1;
  u32 attribs_high : 13;
  u8 pad44[0x99 - 0x44];
  u8 kind;
};

struct Unk7162f0Block {
  u32 d[27]; // starts with the camera matrix
};
void GetUnk7162f0(Unk7162f0Block *out);

struct DebrisPlane {
  f32 x, y, z, w;
};
struct DebrisPacket { // 0x14
  u8 use_system_memory;
  u8 pad1[3];
  u32 buffer_index;
  i32 first_vertex;
  i32 vertex_count;
  void *material;
};
struct DebrisPartHeader {
  u8 pad0[0x14];
  f32 last_render_time;
};
struct DebrisChunk;
struct DebrisMaterial;
struct DebrisVertex;
struct ParticleChunk {
  i8 command;
  ParticleChunk *next;
};
struct Unk006f16d0Cursor {
  u8 *p;
};
struct Unk_VtObj2;
struct PartPacket_s;

void BeginUnk009d58f4Section(void);
void EndUnk009d58f4Section(void);
void FUN_005314f0(i32 a, i32 b, i32 c, i32 d, Unk_VtObj2 *o);
void AddParticleGroupToDisplayList(PartPacket_s *group);
void FUN_006f9d80(DebrisPartHeader *header, DebrisChunk *chunk,
                  DebrisMaterial *material, f32 time, NUMTX *matrix,
                  i32 particle_type, f32 unused_a, f32 unused_b, f32 unused_c,
                  f32 near_clip);

// GLOBAL: LEGOBATMAN 0x00b097c8
extern NUMTX NuRndr_DebrisMtx;
// GLOBAL: LEGOBATMAN 0x00b111d8
extern DebrisPlane NuRndr_DebrisPlane;
// GLOBAL: LEGOBATMAN 0x029dcd0c
extern NUMTX *g_unk_029dcd0c; // NuRndr_DebrisRotMtxPtr
// GLOBAL: LEGOBATMAN 0x029dcd10
extern u32 NuDebrisCurrentBufferIndex;
// GLOBAL: LEGOBATMAN 0x029dcd14
extern i32 NuDebrisUseSystemMemory;
// GLOBAL: LEGOBATMAN 0x029dcd18
extern u32 NuDebrisCurrentVertexCount;
// GLOBAL: LEGOBATMAN 0x029dcd1c
extern i32 NuDebrisVertexBufferSize;
// GLOBAL: LEGOBATMAN 0x029dcd24
extern DebrisVertex *NuDebrisVertexData;
// GLOBAL: LEGOBATMAN 0x029dcd28
extern DebrisPacket *NuDebrisCurrentPacket;
// GLOBAL: LEGOBATMAN 0x029dcd2c
extern DebrisPartHeader *NuDebrisLastHeader;
// GLOBAL: LEGOBATMAN 0x02996158
extern Unk_VtObj2 *NuDebrisVertexBuffers[];
// GLOBAL: LEGOBATMAN 0x029f3d18
extern Unk006f16d0Cursor *g_unk029f3d18;

// from saga-pc nu2api/nu3d_pc_includes.cpp (NuRndrParticleGroup)
// STUB: LEGOBATMAN 0x006fb1e0
void FUN_006fb1e0(void *chunks, void *header_p, DdMaterial *material, f32 time,
                  NUMTX *matrix, i32 particle_type, f32 a, f32 b, f32 c,
                  f32 near_clip) {
  DebrisPartHeader *header = (DebrisPartHeader *)header_p;
  if (header == NULL) {
    NuDebrisLastHeader = NULL;
    return;
  }
  if (material == NULL || (material->kind == 0x97 && g_unk009d10c4 < 2)) {
    return;
  }
  if (header != NuDebrisLastHeader) {
    Unk7162f0Block camera;
    DebrisPacket *packet;
    if (material->lighting != 2 || material->vertex_colour == 0) {
      material->lighting = 2;
      material->vertex_colour = 1;
      NuMtlUpdate((NUMTL *)material);
    }
    if (g_unk_029dcd0c == NULL) {
      NuMtxCalcDebrisFaceOn(&NuRndr_DebrisMtx);
    } else {
      NuRndr_DebrisMtx = *g_unk_029dcd0c;
    }
    GetUnk7162f0(&camera);
    const NUMTX *m = (const NUMTX *)&camera;
    NuRndr_DebrisPlane.x = m->m20;
    NuRndr_DebrisPlane.y = m->m21;
    NuRndr_DebrisPlane.z = m->m22;
    NuRndr_DebrisPlane.w =
        -(m->m30 * m->m20 + m->m31 * m->m21 + m->m32 * m->m22);
    header->last_render_time = time;
    g_unk029f3d18->p = (u8 *)(((u32)g_unk029f3d18->p + 15) & ~15);
    Unk006f16d0Cursor *buffer = g_unk029f3d18;
    packet = (DebrisPacket *)buffer->p;
    buffer->p += sizeof(*packet);
    packet->use_system_memory = (u8)NuDebrisUseSystemMemory;
    packet->buffer_index = NuDebrisCurrentBufferIndex;
    packet->first_vertex = (i32)NuDebrisCurrentVertexCount;
    packet->material = material;
    packet->vertex_count = 0;
    NuDebrisCurrentPacket = packet;
    if (NuDebrisVertexData == NULL) {
      BeginUnk009d58f4Section();
      FUN_005314f0(0, NuDebrisVertexBufferSize, (i32)&NuDebrisVertexData,
                   0x2000, NuDebrisVertexBuffers[NuDebrisUseSystemMemory]);
      EndUnk009d58f4Section();
    }
    AddParticleGroupToDisplayList((PartPacket_s *)NuDebrisCurrentPacket);
    NuDebrisLastHeader = header;
  }
  i32 done = 0;
  i32 count = 0;
  ParticleChunk *chunk = (ParticleChunk *)chunks;
  ParticleChunk *data = (ParticleChunk *)chunks;
  while (done == 0) {
    i32 command = chunk->command;
    ParticleChunk *next = chunk->next;
    switch (command) {
    case 0x4e:
      if (next != NULL) {
        FUN_006f9d80(header, (DebrisChunk *)data, (DebrisMaterial *)material,
                     time, matrix, particle_type, a, b, c, near_clip);
        data = next;
        chunk = next;
      }
      break;
    case 0x52:
      FUN_006f9d80(header, (DebrisChunk *)data, (DebrisMaterial *)material,
                   time, matrix, particle_type, a, b, c, near_clip);
      done = 1;
      break;
    }
    count++;
    if (count > 0x100) {
      break;
    }
  }
}

extern "C" void __cdecl __invalid_parameter_noinfo(void);

// MSVC8 _SECURE_SCL checked vector iterator: the base ctor zeroes the
// container, the derived one validates the pointer and adopts it.
struct IterBase006fb4a0 {
  const void *cont;
  IterBase006fb4a0() : cont(0) {}
};

struct Iter006fb4a0 : IterBase006fb4a0 {
  u32 ptr;
  Iter006fb4a0(u32 p, u32 first, u32 last, const void *c) {
    if (!(first <= p && p <= last)) {
      __invalid_parameter_noinfo();
    }
    cont = c;
    ptr = p;
  }
};

struct Vec006fb4a0 {
  u32 pad0;
  u32 first;
  u32 last;
  Iter006fb4a0 Begin();
  Iter006fb4a0 End();
};

struct Vec006fb500 {
  u32 pad0;
  u32 first;
  u32 last;
  Iter006fb4a0 Begin();
  Iter006fb4a0 End();
};

// FUNCTION: LEGOBATMAN 0x006fb4a0
Iter006fb4a0 Vec006fb4a0::Begin() {
  return Iter006fb4a0(first, first, last, this);
}

// FUNCTION: LEGOBATMAN 0x006fb4d0
Iter006fb4a0 Vec006fb4a0::End() {
  return Iter006fb4a0(last, first, last, this);
}

// FUNCTION: LEGOBATMAN 0x006fb500
Iter006fb4a0 Vec006fb500::Begin() {
  return Iter006fb4a0(first, first, last, this);
}

// FUNCTION: LEGOBATMAN 0x006fb530
Iter006fb4a0 Vec006fb500::End() {
  return Iter006fb4a0(last, first, last, this);
}

struct VecTidy006fb7d0 {
  u32 pad0;
  void *first;
  void *last;
  void *end;
  void Tidy();
  void Tidy2();
  void Tidy3();
};

void operator delete(void *p);

struct Elem8_006fb5d0 {
  u32 a;
  u32 b;
};

// FUNCTION: LEGOBATMAN 0x006fb5d0
Elem8_006fb5d0 *CopyBackward8(Elem8_006fb5d0 *first, Elem8_006fb5d0 *last,
                              Elem8_006fb5d0 *dest_end) {
  return stdext::unchecked_copy_backward(first, last, dest_end);
}

// FUNCTION: LEGOBATMAN 0x006fb620
Elem8_006fb5d0 *MoveBackward8(Elem8_006fb5d0 *first, Elem8_006fb5d0 *last,
                              Elem8_006fb5d0 *dest_end) {
  return stdext::_Unchecked_move_backward(first, last, dest_end);
}

struct Unk006fb6a0Tag {
  char c;
};
// The empty iterator-category tag of the STL's _Ptr_cat: passed uninitialised.
struct Unk006fbCat {};
static inline Unk006fbCat Unk006fbPtrCat() {
  Unk006fbCat cat;
  return cat;
}
void FillPairs(u32 *dest, u32 count, u32 *src, void *self, Unk006fbCat cat,
               Unk006fb6a0Tag t);

struct Unk006fb6a0Obj {
  __declspec(noinline) u32 *Run(u32 *a, u32 b, u32 *c);
};

// FUNCTION: LEGOBATMAN 0x006fb6a0
u32 *Unk006fb6a0Obj::Run(u32 *a, u32 b, u32 *c) {
  Unk006fb6a0Tag t;
  t.c = 0;
  FillPairs(a, b, c, this, Unk006fbPtrCat(), t);
  return a + b * 2;
}

void FillPairs2(u32 *dest, u32 count, u32 *src, void *self, Unk006fbCat cat,
                Unk006fb6a0Tag t);

struct Unk006fb6e0Obj {
  __declspec(noinline) u32 *Run(u32 *a, u32 b, u32 *c);
};

// FUNCTION: LEGOBATMAN 0x006fb6e0
u32 *Unk006fb6e0Obj::Run(u32 *a, u32 b, u32 *c) {
  Unk006fb6a0Tag t;
  t.c = 0;
  FillPairs2(a, b, c, this, Unk006fbPtrCat(), t);
  return a + b * 2;
}

struct VecDtor006fb7a0 {
  u32 pad0;
  void *first;
  void *last;
  void *end;
  ~VecDtor006fb7a0();
};

// FUNCTION: LEGOBATMAN 0x006fb7a0
VecDtor006fb7a0::~VecDtor006fb7a0() {
  if (first) {
    operator delete(first);
  }
  first = 0;
  last = 0;
  end = 0;
}

// FUNCTION: LEGOBATMAN 0x006fb7d0
void VecTidy006fb7d0::Tidy() {
  if (first) {
    operator delete(first);
  }
  first = 0;
  last = 0;
  end = 0;
}

struct Unk006fb800Tag {
  char c;
};
u32 *CopyPairs(u32 *first, u32 *last, u32 *dest, void *self, Unk006fbCat cat,
               Unk006fb800Tag t);
// _Insert_n's calls, where the uninitialised tag aliases the count argument.
u32 *CopyPairs(u32 *first, u32 *last, u32 *dest, void *self, u32 *c,
               Unk006fb800Tag t);

struct Unk006fb800Obj {
  __declspec(noinline) u32 *Run(u32 *a, u32 *b, u32 *c);
};

// FUNCTION: LEGOBATMAN 0x006fb800
u32 *Unk006fb800Obj::Run(u32 *a, u32 *b, u32 *c) {
  Unk006fb800Tag t;
  t.c = 0;
  return CopyPairs(a, b, c, this, Unk006fbPtrCat(), t);
}

u32 *CopyPairs2(u32 *first, u32 *last, u32 *dest, void *self, Unk006fbCat cat,
                Unk006fb800Tag t);
u32 *CopyPairs2(u32 *first, u32 *last, u32 *dest, void *self, u32 *c,
                Unk006fb800Tag t);

struct Unk006fb830Obj {
  __declspec(noinline) u32 *Run(u32 *a, u32 *b, u32 *c);
};

// FUNCTION: LEGOBATMAN 0x006fb830
u32 *Unk006fb830Obj::Run(u32 *a, u32 *b, u32 *c) {
  Unk006fb800Tag t;
  t.c = 0;
  return CopyPairs2(a, b, c, this, Unk006fbPtrCat(), t);
}

// FUNCTION: LEGOBATMAN 0x006fb860
void VecTidy006fb7d0::Tidy2() {
  if (first) {
    operator delete(first);
  }
  first = 0;
  last = 0;
  end = 0;
}

// FUNCTION: LEGOBATMAN 0x006fb890
void VecTidy006fb7d0::Tidy3() {
  if (first) {
    operator delete(first);
  }
  first = 0;
  last = 0;
  end = 0;
}

// FUNCTION: LEGOBATMAN 0x006fb8c0
void FUN_006fb8c0(void) { throw std::length_error("vector<T> too long"); }

// FUNCTION: LEGOBATMAN 0x006fb940
void FUN_006fb940(void) { throw std::length_error("vector<T> too long"); }

extern "C" void __invalid_parameter_noinfo(void);

struct Pair006fc060 {
  u32 a;
  u32 b;
};

struct Vec006fc060;
// std::vector<Pair006fc060>::iterator with _SECURE_SCL's checks.
struct Iter006fc060 {
  Vec006fc060 *cont;
  Pair006fc060 *ptr;
  Iter006fc060() {}
  Iter006fc060(Vec006fc060 *c, Pair006fc060 *p) : cont(c), ptr(p) {}
  int operator-(const Iter006fc060 &r) const {
    if (cont == 0 || cont != r.cont) {
      __invalid_parameter_noinfo();
    }
    return ptr - r.ptr;
  }
  Iter006fc060 operator+(int off) const;
};

struct Vec006fc060 {
  int pad0;
  Pair006fc060 *first;
  Pair006fc060 *last;
  Pair006fc060 *end;
  u32 Size() { return first == 0 ? 0 : (u32)(last - first); }
  u32 Cap() { return first == 0 ? 0 : (u32)(end - first); }
  Iter006fc060 Begin() {
    if (first > last) {
      __invalid_parameter_noinfo();
    }
    return Iter006fc060(this, first);
  }
  void FUN_006fbcc0(Vec006fc060 *wc, Pair006fc060 *wp, u32 n, u32 *val);
  Iter006fc060 *FUN_006fbfd0(Iter006fc060 *out, Iter006fc060 where, u32 *val);
  void FUN_006fba60(Vec006fc060 *wc, Pair006fc060 *wp, u32 n, u32 *val);
  Iter006fc060 *FUN_006fbf40(Iter006fc060 *out, Iter006fc060 where, u32 *val);
  void FUN_006fc060(u32 *val);
  void FUN_006fc0f0(u32 *val);
};

inline Iter006fc060 Iter006fc060::operator+(int off) const {
  Iter006fc060 r = *this;
  if (r.ptr + off > r.cont->last || r.ptr + off < r.cont->first) {
    __invalid_parameter_noinfo();
  }
  r.ptr += off;
  return r;
}

struct POST_VERTEX_SHADER_CACHE_ENTRY {
  u32 f0;
  u32 f4;
};
struct Unk006f33b0Entry {
  u32 f0;
  u32 f4;
};
namespace std {
template <class T> T *_Allocate(unsigned int n, T *);
}
struct Pair8 {
  u32 a;
  u32 b;
};
void FUN_006fa470(Pair8 *first, Pair8 *last, const Pair8 *value);

// STUB: LEGOBATMAN 0x006fba60
void Vec006fc060::FUN_006fba60(Vec006fc060 *wc, Pair006fc060 *wp, u32 n,
                               u32 *val) {
  Pair006fc060 tmp = *(Pair006fc060 *)val;
  u32 cap = Cap();
  if (n != 0) {
    if (0x1fffffffu - Size() < n) {
      FUN_006fb8c0();
    }
    if (cap < Size() + n) {
      cap = (0x1fffffff - (cap >> 1) < cap) ? 0 : cap + (cap >> 1);
      if (cap < Size() + n) {
        cap = Size() + n;
      }
      Pair006fc060 *nv = (Pair006fc060 *)std::_Allocate(
          cap, (POST_VERTEX_SHADER_CACHE_ENTRY *)0);
      Unk006fb800Tag t;
      u32 *p;
      try {
        t.c = 0;
        p = CopyPairs((u32 *)first, (u32 *)wp, (u32 *)nv, this, (u32 *)n, t);
        p = ((Unk006fb6a0Obj *)this)->Run(p, n, (u32 *)&tmp);
        t.c = 0;
        CopyPairs((u32 *)wp, (u32 *)last, p, this, (u32 *)n, t);
        n += Size();
      } catch (...) {
        operator delete(nv);
        throw;
      }
      if (first) {
        operator delete(first);
      }
      end = nv + cap;
      last = nv + n;
      first = nv;
      return;
    }
    Pair006fc060 *l = last;
    if ((u32)(l - wp) < n) {
      ((Unk006fb800Obj *)this)->Run((u32 *)wp, (u32 *)l, (u32 *)(wp + n));
      ((Unk006fb6a0Obj *)this)
          ->Run((u32 *)last, n - (u32)(last - wp), (u32 *)&tmp);
      last += n;
      FUN_006fa470((Pair8 *)wp, (Pair8 *)(last - n), (Pair8 *)&tmp);
      return;
    }
    Pair006fc060 *src = l - n;
    last = (Pair006fc060 *)((Unk006fb800Obj *)this)
               ->Run((u32 *)src, (u32 *)l, (u32 *)l);
    CopyBackward8((Elem8_006fb5d0 *)wp, (Elem8_006fb5d0 *)src,
                  (Elem8_006fb5d0 *)l);
    FUN_006fa470((Pair8 *)wp, (Pair8 *)(wp + n), (Pair8 *)&tmp);
  }
}

void FUN_006fa4a0(Pair8 *first, Pair8 *last, const Pair8 *value);
Elem8_006fb5d0 *CopyBackward8b(Elem8_006fb5d0 *first, Elem8_006fb5d0 *last,
                               Elem8_006fb5d0 *dest_end);

// STUB: LEGOBATMAN 0x006fbcc0
void Vec006fc060::FUN_006fbcc0(Vec006fc060 *wc, Pair006fc060 *wp, u32 n,
                               u32 *val) {
  Pair006fc060 tmp = *(Pair006fc060 *)val;
  u32 cap = Cap();
  if (n != 0) {
    if (0x1fffffffu - Size() < n) {
      FUN_006fb940();
    }
    if (cap < Size() + n) {
      cap = (0x1fffffff - (cap >> 1) < cap) ? 0 : cap + (cap >> 1);
      if (cap < Size() + n) {
        cap = Size() + n;
      }
      Pair006fc060 *nv =
          (Pair006fc060 *)std::_Allocate(cap, (Unk006f33b0Entry *)0);
      Unk006fb800Tag t;
      u32 *p;
      try {
        t.c = 0;
        p = CopyPairs2((u32 *)first, (u32 *)wp, (u32 *)nv, this, (u32 *)n, t);
        p = ((Unk006fb6e0Obj *)this)->Run(p, n, (u32 *)&tmp);
        t.c = 0;
        CopyPairs2((u32 *)wp, (u32 *)last, p, this, (u32 *)n, t);
        n += Size();
      } catch (...) {
        operator delete(nv);
        throw;
      }
      if (first) {
        operator delete(first);
      }
      end = nv + cap;
      last = nv + n;
      first = nv;
      return;
    }
    Pair006fc060 *l = last;
    if ((u32)(l - wp) < n) {
      ((Unk006fb830Obj *)this)->Run((u32 *)wp, (u32 *)l, (u32 *)(wp + n));
      ((Unk006fb6e0Obj *)this)
          ->Run((u32 *)last, n - (u32)(last - wp), (u32 *)&tmp);
      last += n;
      FUN_006fa4a0((Pair8 *)wp, (Pair8 *)(last - n), (Pair8 *)&tmp);
      return;
    }
    Pair006fc060 *src = l - n;
    last = (Pair006fc060 *)((Unk006fb830Obj *)this)
               ->Run((u32 *)src, (u32 *)l, (u32 *)l);
    CopyBackward8b((Elem8_006fb5d0 *)wp, (Elem8_006fb5d0 *)src,
                   (Elem8_006fb5d0 *)l);
    FUN_006fa4a0((Pair8 *)wp, (Pair8 *)(wp + n), (Pair8 *)&tmp);
  }
}

// STUB: LEGOBATMAN 0x006fbf40
Iter006fc060 *Vec006fc060::FUN_006fbf40(Iter006fc060 *out, Iter006fc060 where,
                                        u32 *val) {
  u32 off;
  if (Size() == 0) {
    off = 0;
  } else {
    off = where - Begin();
  }
  FUN_006fba60(where.cont, where.ptr, 1, val);
  *out = Begin() + off;
  return out;
}

// STUB: LEGOBATMAN 0x006fbfd0
Iter006fc060 *Vec006fc060::FUN_006fbfd0(Iter006fc060 *out, Iter006fc060 where,
                                        u32 *val) {
  u32 off = Size() == 0 ? 0 : where - Begin();
  FUN_006fbcc0(where.cont, where.ptr, 1, val);
  *out = Begin() + off;
  return out;
}

// FUNCTION: LEGOBATMAN 0x006fc060
void Vec006fc060::FUN_006fc060(u32 *val) {
  if (Size() < Cap()) {
    Pair006fc060 *w = last;
    Unk006fb6a0Tag t;
    t.c = 0;
    FillPairs((u32 *)w, 1, val, this, Unk006fbPtrCat(), t);
    last = w + 1;
    return;
  }
  Pair006fc060 *w = last;
  if (first > w) {
    __invalid_parameter_noinfo();
  }
  Iter006fc060 tmp;
  Iter006fc060 wi;
  wi.cont = this;
  wi.ptr = w;
  FUN_006fbf40(&tmp, wi, val);
}

// FUNCTION: LEGOBATMAN 0x006fc0f0
void Vec006fc060::FUN_006fc0f0(u32 *val) {
  if (Size() < Cap()) {
    Pair006fc060 *w = last;
    Unk006fb6a0Tag t;
    t.c = 0;
    FillPairs2((u32 *)w, 1, val, this, Unk006fbPtrCat(), t);
    last = w + 1;
    return;
  }
  Pair006fc060 *w = last;
  if (first > w) {
    __invalid_parameter_noinfo();
  }
  Iter006fc060 tmp;
  Iter006fc060 wi;
  wi.cont = this;
  wi.ptr = w;
  FUN_006fbfd0(&tmp, wi, val);
}

struct POST_SHADER_PROGRAM {
  u32 vertex_shader;
  u32 pixel_shader;
  u32 pad8[2];
};
struct POST_SHADER_PROGRAM_POOL {
  POST_SHADER_PROGRAM *Allocate(void);
};

// GLOBAL: LEGOBATMAN 0x029dd988
extern POST_SHADER_PROGRAM_POOL PostShaderProgramPool;
// A shader cache entry: {compiled shader, its token stream}.
struct ShaderEntry006fc180 {
  void *shader;
  const u32 *tokens;
};

// GLOBAL: LEGOBATMAN 0x029dddb0
extern std::vector<ShaderEntry006fc180> PostVertexShaderCache;
// GLOBAL: LEGOBATMAN 0x029dddc0
extern std::vector<ShaderEntry006fc180> PostPixelShaderCache;

extern "C" void PCDeviceCreateVertexShader(const u32 *function, void **shader);
extern "C" void PCDeviceCreatePixelShader(const u32 *function, void **shader);

// STUB: LEGOBATMAN 0x006fc180
i32 Unk006fc180(i32 count, va_list shaders) {
  ShaderEntry006fc180 vertex = {0, va_arg(shaders, const u32 *)};
  ShaderEntry006fc180 pixel = {0, va_arg(shaders, const u32 *)};
  for (std::vector<ShaderEntry006fc180>::iterator i =
           PostVertexShaderCache.begin();
       i != PostVertexShaderCache.end(); ++i) {
    if (i->tokens == vertex.tokens) {
      vertex = *i;
      break;
    }
  }
  if (vertex.shader == 0) {
    PCDeviceCreateVertexShader(vertex.tokens, &vertex.shader);
    ((Vec006fc060 *)&PostVertexShaderCache)->FUN_006fc060((u32 *)&vertex);
  }
  for (std::vector<ShaderEntry006fc180>::iterator j =
           PostPixelShaderCache.begin();
       j != PostPixelShaderCache.end(); ++j) {
    if (j->tokens == pixel.tokens) {
      pixel = *j;
      break;
    }
  }
  if (pixel.shader == 0) {
    PCDeviceCreatePixelShader(pixel.tokens, &pixel.shader);
    ((Vec006fc060 *)&PostPixelShaderCache)->FUN_006fc0f0((u32 *)&pixel);
  }
  void *vertex_shader = vertex.shader;
  if (vertex_shader == 0 || pixel.shader == 0) {
    return 0;
  }
  POST_SHADER_PROGRAM *program = PostShaderProgramPool.Allocate();
  program->vertex_shader = (u32)vertex_shader;
  program->pixel_shader = (u32)pixel.shader;
  return (i32)program;
}
