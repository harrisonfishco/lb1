// nu2api/nu3d/unk_00692fa0.cpp: the shader manager's public functions
// (0x00692960..0x00693230). A file of its own: it has its own copy of
// NuVec4Set and of the header constants.

#include "../nu2api_types.h"

// GLOBAL: LEGOBATMAN 0x00969d60
char g_unk00969d60[256] = "shaders";

#include "../numath/numath_types.h"
#include <stdlib.h>
#include <string.h>

struct VirtualStackAllocator {
  i32 base;    // 0x0
  i32 current; // 0x4
  i32 end;     // 0x8
  i32 start;   // 0xc

  VirtualStackAllocator();
  ~VirtualStackAllocator() throw();
  void setExternalMemoryPool(void *pool, unsigned long size) throw();
  i32 GetUsed2() const;
  i32 Alloc(i32 size, i32 align);
};
// from saga-pc nu3d/ShaderObjectKey.h: two words of the shader material
// description from layer_flags on, passed by value.
struct PC_SHADER_LAYER_WORD {
  u32 flags;
  u32 selectors;
};
struct ShaderManagerHLSL {
  ShaderManagerHLSL(VirtualStackAllocator &a) throw();
  void BuildPrecompiledShader(PC_SHADER_LAYER_WORD layers,
                              const char *vertex_text, i32 vertex_length,
                              const char *pixel_text, i32 pixel_length);
  void FUN_006954e0(u32 idx, f32 *data);
  void FUN_00695610(u32 idx, u32 off, f32 *data);
  void FUN_00695760(u32 idx, u32 first, i32 count, f32 *data);
  void FUN_00695920(u32 idx, u32 first, i32 count, f32 *data);
  u8 data[0x1637b0];
};

extern f32 g_unk00969f00;
// GLOBAL: LEGOBATMAN 0x00ad3c1c
ShaderManagerHLSL *PCShaderSlots = 0;

// from saga-pc nushadermanager_gen.cpp: ref_count at 0x4 (ShaderManager.h
// NuShaderObject)
struct Unk00693010Shader {
  i32 marker;
  i32 ref_count;
};

// SYNTHETIC: LEGOBATMAN 0x00692960 ShaderMtlDescFilter::ShaderMtlDescFilter

// FUNCTION: LEGOBATMAN 0x00692990
static void Unk_00692990(i32 *p) { *p = 0; }

// FUNCTION: LEGOBATMAN 0x006929a0
static i32 Unk_006929a0(i32 *a, i32 *b) { return *a == *b; }

void FUN_00693c70(u32 *out, class ShaderMtlDescFilter *filter_,
                  i32 pixel_stage);

class ShaderObjectKey {
public:
  u32 key; // 0x0

  ShaderObjectKey(ShaderMtlDescFilter *filter, bool flag);
  bool operator==(const ShaderObjectKey &other) const;
};

// FUNCTION: LEGOBATMAN 0x006929b0
ShaderObjectKey::ShaderObjectKey(ShaderMtlDescFilter *filter, bool flag) {
  Unk_00692990((i32 *)&key);
  FUN_00693c70(&key, filter, flag != 0);
}

// FUNCTION: LEGOBATMAN 0x006929e0
bool ShaderObjectKey::operator==(const ShaderObjectKey &other) const {
  return key == other.key;
}

// FUNCTION: LEGOBATMAN 0x00692a00
i32 VirtualStackAllocator::Alloc(i32 size, i32 align) {
  if (align <= 0) {
    align = size;
    if (size >= 0x10) {
      align = 0x10;
    }
  }
  i32 result = (current + align - 1) & ~(align - 1);
  current = result + size;
  return result;
}

// FUNCTION: LEGOBATMAN 0x00692a40
i32 VirtualStackAllocator::GetUsed2() const { return current - start; }

void *operator new(size_t size, VirtualStackAllocator &allocator,
                   i32 align = 0) throw();

// SYNTHETIC: LEGOBATMAN 0x00692a50 operator new
void *operator new(size_t size, VirtualStackAllocator &allocator,
                   i32 align) throw() {
  if (align <= 0)
    align = (i32)size < 0x10 ? (i32)size : 0x10;
  allocator.current = (allocator.current + align - 1) & ~(align - 1);
  i32 result = allocator.current;
  allocator.current += (i32)size;
  return (void *)result;
}

// SYNTHETIC: LEGOBATMAN 0x00692a90 operator delete
void operator delete(void *, VirtualStackAllocator &, i32) {}

extern "C" void PCDeviceSetVertexShader(void *shader);
extern "C" void PCDeviceSetPixelShader(void *shader);

struct NuShaderObject {
  i32 marker;    // 0x0, < 0 = unused
  i32 ref_count; // 0x4
  u32 key;       // 0x8
  char padc[0x5a4 - 0xc];
  void *vertex_shader; // 0x5a4
  void *pixel_shader;  // 0x5a8
  i32 pad5ac;
  void IncRefCount();
  void DecRefCount();
  i32 GetRefCount();
  u32 *GetKey();
  void Bind();
};

struct Unk_00692aa0_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00692aa0
i32 Unk_00692aa0_s::Get() { return value >= 0; }

// Accessors in three layers, each calling the one below.
// FUNCTION: LEGOBATMAN 0x00692ab0
static void Unk_00692ab0(NuShaderObject *p) { p->ref_count++; }

// FUNCTION: LEGOBATMAN 0x00692ac0
static void Unk_00692ac0(NuShaderObject *p) { p->ref_count--; }

// FUNCTION: LEGOBATMAN 0x00692ad0
static i32 Unk_00692ad0(NuShaderObject *p) { return p->ref_count; }

// FUNCTION: LEGOBATMAN 0x00692ae0
static u32 *Unk_00692ae0(NuShaderObject *p) { return &p->key; }

struct Unk_00692af0_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00692af0
i32 Unk_00692af0_s::Get() { return value >= 0; }

// FUNCTION: LEGOBATMAN 0x00692b00
void Unk_00692b00(void) {}

// FUNCTION: LEGOBATMAN 0x00692b10
void Unk_00692b10(void) {}

// FUNCTION: LEGOBATMAN 0x00692b20
static void Unk_00692b20(NuShaderObject *p) { Unk_00692ab0(p); }

// FUNCTION: LEGOBATMAN 0x00692b30
static void Unk_00692b30(NuShaderObject *p) { Unk_00692ac0(p); }

// FUNCTION: LEGOBATMAN 0x00692b40
static i32 Unk_00692b40(NuShaderObject *p) { return Unk_00692ad0(p); }

// FUNCTION: LEGOBATMAN 0x00692b50
static u32 *Unk_00692b50(NuShaderObject *p) { return Unk_00692ae0(p); }

struct Unk_00692b60_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00692b60
i32 Unk_00692b60_s::Get() { return value >= 0; }

// FUNCTION: LEGOBATMAN 0x00692b70
static void Unk_00692b70(NuShaderObject *s) {
  PCDeviceSetVertexShader(s->vertex_shader);
  PCDeviceSetPixelShader(s->pixel_shader);
}

// FUNCTION: LEGOBATMAN 0x00692b90
void Unk_00692b90(void) {}

// FUNCTION: LEGOBATMAN 0x00692ba0
static void Unk_00692ba0(NuShaderObject *p) { Unk_00692b20(p); }

// FUNCTION: LEGOBATMAN 0x00692bb0
static void Unk_00692bb0(NuShaderObject *p) { Unk_00692b30(p); }

// FUNCTION: LEGOBATMAN 0x00692bc0
static u32 *Unk_00692bc0(NuShaderObject *p) { return Unk_00692b50(p); }

// FUNCTION: LEGOBATMAN 0x00692bd0
static i32 Unk_00692bd0(NuShaderObject *p) { return Unk_00692b40(p); }

struct Unk_00692bf0_s {
  i32 value; // 0x0
  i32 Get();
};

struct Obj00694660;
void FUN_00694660(Obj00694660 *o);

// FUNCTION: LEGOBATMAN 0x00692be0
void __fastcall Unk_00692be0(Obj00694660 *o) { FUN_00694660(o); }

// FUNCTION: LEGOBATMAN 0x00692bf0
i32 Unk_00692bf0_s::Get() { return value >= 0; }

// FUNCTION: LEGOBATMAN 0x00692c00
void NuShaderObject::Bind() { Unk_00692b70(this); }

struct Obj00694660;
void FUN_00694660(Obj00694660 *o);

struct Unk00692f20Mgr {
  char pad0[4];
  NuShaderObject slots[1000];
  int cur;               // 0x163784
  NuShaderObject *bound; // 0x163788
  Obj00694660 *Alloc(int *out_index);
  void DestroyShaders();
  void BindShader(NuShaderObject *slot);
  NuShaderObject *FindShader(const u32 *key);
  void DestroyShader(u32 index);
  NuShaderObject *GetShader(u32 index);
};

// FUNCTION: LEGOBATMAN 0x00692c20
void Unk_00692c20(void) {}

// FUNCTION: LEGOBATMAN 0x00692c30
void NuShaderObject::IncRefCount() { Unk_00692ba0(this); }

// FUNCTION: LEGOBATMAN 0x00692c40
void NuShaderObject::DecRefCount() { Unk_00692bb0(this); }

// FUNCTION: LEGOBATMAN 0x00692c50
i32 NuShaderObject::GetRefCount() { return Unk_00692bd0(this); }

// FUNCTION: LEGOBATMAN 0x00692c60
u32 *NuShaderObject::GetKey() { return Unk_00692bc0(this); }

// FUNCTION: LEGOBATMAN 0x00692c70
void FUN_00692c70(char **mem, char *end) {
  VirtualStackAllocator a;
  a.setExternalMemoryPool(*mem, end - *mem);
  ShaderManagerHLSL *r = new (a) ShaderManagerHLSL(a);
  *mem += a.current - a.start;
  (ShaderManagerHLSL *)PCShaderSlots = r;
}

// name is a pairing hint (saga-pc-guess): verify
// FUNCTION: LEGOBATMAN 0x00692ce0
extern "C" void NuShaderManagerBuildPrecompiledShader(
    PC_SHADER_LAYER_WORD layers, const char *vertex_text, i32 vertex_length,
    const char *pixel_text, i32 pixel_length) {
  ((ShaderManagerHLSL *)PCShaderSlots)
      ->BuildPrecompiledShader(layers, vertex_text, vertex_length, pixel_text,
                               pixel_length);
}

// FUNCTION: LEGOBATMAN 0x00692d10
void FUN_00692d10(i32 id, void *data) {
  ((ShaderManagerHLSL *)(char *)PCShaderSlots)->FUN_006954e0(id, (f32 *)data);
}

// FUNCTION: LEGOBATMAN 0x00692d30
void FUN_00692d30(i32 a, i32 b, i32 c) {
  ((ShaderManagerHLSL *)(char *)PCShaderSlots)->FUN_00695610(a, b, (f32 *)c);
}

// FUNCTION: LEGOBATMAN 0x00692d50
void FUN_00692d50(i32 a, i32 b, i32 c, i32 d) {
  ((ShaderManagerHLSL *)(char *)PCShaderSlots)->FUN_00695760(a, b, c, (f32 *)d);
}

// FUNCTION: LEGOBATMAN 0x00692d70
void FUN_00692d70(i32 a, i32 b, i32 c, i32 d) {
  ((ShaderManagerHLSL *)(char *)PCShaderSlots)->FUN_00695920(a, b, c, (f32 *)d);
}

// FUNCTION: LEGOBATMAN 0x00692d90
char *FUN_00692d90(void) { return (char *)PCShaderSlots; }

// FUNCTION: LEGOBATMAN 0x00692da0
void Unk_00692da0(const char *src) { strcpy(g_unk00969d60, src); }

// FUNCTION: LEGOBATMAN 0x00692dc0
void __stdcall Unk_00692dc0(i32 a, i32 b, i32 c) {}

// FUNCTION: LEGOBATMAN 0x00692dd0
void __stdcall ReleaseShader(Unk00693010Shader *shader) { --shader->ref_count; }

// FUNCTION: LEGOBATMAN 0x00692de0
void Unk00692f20Mgr::DestroyShaders() {
  NuShaderObject *slot = slots;
  for (i32 i = 0; i < 1000; ++i, ++slot) {
    if (slot->marker >= 0) {
      FUN_00694660((Obj00694660 *)slot);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00692e10
void Unk00692f20Mgr::DestroyShader(u32 index) {
  if (index <= 999) {
    NuShaderObject *slot = &slots[index];
    if (slot->marker >= 0) {
      FUN_00694660((Obj00694660 *)slot);
    }
  }
}

struct Unk_00692e40_s {
  u8 unk_00[0x163788];
  i32 value; // 0x163788
  void Set(i32 v);
};

// FUNCTION: LEGOBATMAN 0x00692e40
void Unk_00692e40_s::Set(i32 v) { value = v; }

struct Unk_00692e50_s {
  u8 unk_00[0x163788];
  i32 value; // 0x163788
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00692e50
i32 Unk_00692e50_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x00692e60
NuShaderObject *Unk00692f20Mgr::GetShader(u32 index) {
  if (index <= 1000) {
    return &slots[index];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00692e80
void Unk00692f20Mgr::BindShader(NuShaderObject *slot) {
  if (bound == slot) {
    return;
  }
  bound = slot;
  if (slot != 0) {
    slot->Bind();
  }
}

// FUNCTION: LEGOBATMAN 0x00692ec0
void Unk_00692ec0(f32 value) { g_unk00969f00 = value; }

// FUNCTION: LEGOBATMAN 0x00692ed0
f32 Unk_00692ed0(void) { return g_unk00969f00; }

// FUNCTION: LEGOBATMAN 0x00692ee0
NuShaderObject *Unk00692f20Mgr::FindShader(const u32 *key) {
  for (i32 i = 0; i < 1000; ++i) {
    if (Unk_006929a0((i32 *)key, (i32 *)&slots[i].key)) {
      return &slots[i];
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00692f20
inline Obj00694660 *Unk00692f20Mgr::Alloc(int *out_index) {
  i32 i;
  for (i = cur + 1; i < 1000; ++i) {
    if (slots[i].ref_count <= 0) {
      cur = i;
      FUN_00694660((Obj00694660 *)&slots[i]);
      *out_index = i;
      return (Obj00694660 *)&slots[i];
    }
  }
  for (i = 0; i < cur; ++i) {
    if (slots[i].ref_count <= 0) {
      cur = i;
      FUN_00694660((Obj00694660 *)&slots[i]);
      *out_index = i;
      return (Obj00694660 *)&slots[i];
    }
  }
  return 0;
}

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"

// GLOBAL: LEGOBATMAN 0x00969f00
f32 g_unk00969f00 = 1.0f;

// FUNCTION: LEGOBATMAN 0x00692fa0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// FUNCTION: LEGOBATMAN 0x00692fc0
void FUN_00692fc0(void) {
  ((Unk00692f20Mgr *)(ShaderManagerHLSL *)PCShaderSlots)->DestroyShaders();
  (ShaderManagerHLSL *)PCShaderSlots = 0;
}

// FUNCTION: LEGOBATMAN 0x00693000
void Unk_00693000(void) {}

// FUNCTION: LEGOBATMAN 0x00693010
void NuShaderManagerReleaseShader(Unk00693010Shader *shader) {
  --shader->ref_count;
}

// FUNCTION: LEGOBATMAN 0x00693020
void FUN_00693020(void) {
  ((Unk00692f20Mgr *)(ShaderManagerHLSL *)PCShaderSlots)->DestroyShaders();
}

// FUNCTION: LEGOBATMAN 0x00693050
void FUN_00693050(u32 index) {
  if (index <= 999) {
    i32 *slot = (i32 *)((char *)PCShaderSlots + index * 0x5b0 + 4);
    if (*slot >= 0)
      FUN_00694660((Obj00694660 *)slot);
  }
}

// FUNCTION: LEGOBATMAN 0x00693080
void FUN_00693080(i32 value) {
  *(i32 *)((char *)(ShaderManagerHLSL *)PCShaderSlots + 0x163788) = value;
}

// FUNCTION: LEGOBATMAN 0x006930a0
char *FUN_006930a0(void) {
  return *(char **)((char *)PCShaderSlots + 0x163788);
}

// FUNCTION: LEGOBATMAN 0x006930b0
char *Unk_006930b0(u32 index) {
  if (index <= 1000) {
    return (char *)PCShaderSlots + index * 0x5b0 + 4;
  }
  return 0;
}

struct ShaderPair {
  char pad0[0x5a4];
  void *vs;
  void *ps;
};
extern "C" void PCDeviceSetVertexShader(void *shader);
extern "C" void PCDeviceSetPixelShader(void *shader);
// FUNCTION: LEGOBATMAN 0x006930d0
void NuShaderManagerBindShader(ShaderPair *s) {
  Unk00692f20Mgr *r = (Unk00692f20Mgr *)PCShaderSlots;
  if ((ShaderPair *)r->bound != s) {
    r->bound = (NuShaderObject *)s;
    if (s) {
      PCDeviceSetVertexShader(s->vs);
      PCDeviceSetPixelShader(s->ps);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00693110
void Unk_00693110(f32 value) { g_unk00969f00 = value; }

// FUNCTION: LEGOBATMAN 0x00693120
f32 NuVec4Unk00969f00(void) { return g_unk00969f00; }

struct nushadermtldesc_s;
struct numtl_s;
struct ShaderSlotEntry {
  i32 unk0;
  i32 refcount;
  u32 key;
  char pad[0x5b0 - 12];
};
class ShaderSlotsRetr {
public:
  virtual void v0();
  virtual bool v1(ShaderMtlDescFilter *filter, char c, ShaderSlotEntry *slot,
                  u32 key);
  virtual void v2(nushadermtldesc_s const *desc, numtl_s const *mtl);
  ShaderSlotEntry entries[1000];
  ShaderSlotEntry *Retrieve(nushadermtldesc_s const *desc, numtl_s const *mtl,
                            i32 a, i32 b, char c);
};

// FUNCTION: LEGOBATMAN 0x00693130
ShaderSlotEntry *ShaderSlotsRetr::Retrieve(nushadermtldesc_s const *desc,
                                           numtl_s const *mtl, i32 a, i32 b,
                                           char c) {
  ShaderSlotsRetr *self = this;
  self->v2(desc, mtl);
  ShaderMtlDescFilter filter(desc, mtl, a, b);
  u32 key = 0;
  u32 out;
  ShaderSlotEntry *slot;
  i32 i;
  FUN_00693c70(&key, &filter, c != 0);
  for (i = 0; i < 1000; i++) {
    if (key == self->entries[i].key) {
      slot = &self->entries[i];
      if (slot) {
        slot->refcount++;
        return slot;
      }
      break;
    }
  }
  slot = (ShaderSlotEntry *)((Unk00692f20Mgr *)self)->Alloc((int *)&out);
  if (self->v1(&filter, c, slot, out)) {
    slot->refcount++;
    return slot;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00693200
extern "C" void *NuShaderManagerRetrieveShader(const void *desc,
                                               const void *material) {
  return ((ShaderSlotsRetr *)PCShaderSlots)
      ->Retrieve((const nushadermtldesc_s *)desc, (const numtl_s *)material, 0,
                 0, false);
}

// FUNCTION: LEGOBATMAN 0x00693220
extern "C" void *NuShaderManagerRetrieveShaderVariant(const void *desc,
                                                      const void *material,
                                                      i32 variant) {
  return ((ShaderSlotsRetr *)PCShaderSlots)
      ->Retrieve((const nushadermtldesc_s *)desc, (const numtl_s *)material,
                 variant, 0, false);
}
