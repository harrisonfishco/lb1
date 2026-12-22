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

#include <stddef.h>

i32 NuRndrSwapScreen(i32 mode);

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006fb1c0
extern "C" i32 NuRndrSwapScreenEx(i32 mode, void (*callback)(void)) {
  if (callback != NULL) {
    callback();
  }
  return NuRndrSwapScreen(mode);
}

extern "C" void __cdecl __invalid_parameter_noinfo(void);

struct Iter006fb4a0 {
  void *cont;
  u32 ptr;
};

struct Vec006fb4a0 {
  u32 pad0;
  u32 first;
  u32 last;
  Iter006fb4a0 *Iterate(Iter006fb4a0 *out);
};

// STUB: LEGOBATMAN 0x006fb4a0
Iter006fb4a0 *Vec006fb4a0::Iterate(Iter006fb4a0 *out) {
  u32 p = first;
  out->cont = 0;
  if (!(p <= last)) {
    __invalid_parameter_noinfo();
  }
  out->cont = this;
  out->ptr = p;
  return out;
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
