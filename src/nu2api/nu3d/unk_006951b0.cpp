// nu2api/nu3d/unk_006951b0.cpp: the HLSL shader manager and its shader
// objects, 0x006947c0..0x00695a70.

#include "../nu2api_types.h"
#include "../nucore/common.h"
#include "../nucore/numem.h"
#include "../numath/nuinline_unk.h"
#include "../numath/numtx_api.h"
#include "../numath/nutrig_unk.h"
#include "../numath/nuvec4_state.h"
#include "pc/pc_types.h"
#include <stddef.h>
#include <string.h>

// GLOBAL: LEGOBATMAN 0x0099a98c
u32 ShaderProgramHashPC[4] = {0xd77b321a, 0xcb8728ea, 0x7756387b, 0xa06153ad};

// FUNCTION: LEGOBATMAN 0x006951b0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct nushadermtldesc_s;
struct numtl_s;
typedef struct nushaderobject_s NUSHADEROBJECT;
struct Obj00694660;
void FUN_00694660(Obj00694660 *o) throw();
void PCShaderObjectInitHLSLPc(NUSHADEROBJECT *shader, const u32 *key, i32 index,
                              const char *vertex_source, i32 vertex_length,
                              const char *pixel_source, i32 pixel_length,
                              i32 version);

struct Unk_006947c0_s {
  u8 unk_00[0x15];
  u8 value; // 0x15
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006947c0
i32 Unk_006947c0_s::Get() { return value != 0; }

struct Unk_006947d0Info {
  u8 unk_00[0x1ba];
  u8 flags; // 0x1ba
};

struct Unk_006947d0_s {
  Unk_006947d0Info *info; // 0x0
  u8 unk_04[0xc];
  u8 disabled; // 0x10
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006947d0
i32 Unk_006947d0_s::Get() {
  if (disabled != 0)
    return 0;
  return info->flags & 1;
}

// FUNCTION: LEGOBATMAN 0x006947f0
static void Unk_006947f0(i32 *p) { p[0] = 0; }

// FUNCTION: LEGOBATMAN 0x00694800
static i32 Unk_00694800(i32 *a, i32 *b) { return *a == *b; }

void FUN_00693b10(u32 *out, u32 a, u32 b);

struct ShaderObjectKey {
  u32 value; // 0x0
  ShaderObjectKey(u32 a, u32 b);
};

// FUNCTION: LEGOBATMAN 0x00694810
ShaderObjectKey::ShaderObjectKey(u32 a, u32 b) {
  Unk_006947f0((i32 *)&value);
  FUN_00693b10(&value, a, b);
}

#include "shader_builder_unk.h"

// SYNTHETIC: LEGOBATMAN 0x00694840 ShaderCompilerBufferAllocator::GetLength
// SYNTHETIC: LEGOBATMAN 0x00694850 ShaderCompilerBufferAllocator::GetData
// SYNTHETIC: LEGOBATMAN 0x00694860 ShaderCompilerBufferAllocator::Clear

struct Unk_00694870_s {
  u8 unk_00[0xa60];
  u8 value; // 0xa60
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x00694870
u8 Unk_00694870_s::Get() { return value; }

struct Unk_00694880_s {
  u8 unk_00[0xa64];
  i32 value; // 0xa64
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00694880
i32 Unk_00694880_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x00694890
ShaderBuilderGen::~ShaderBuilderGen() { parsed_source = 0; }

struct Unk_00694910_s : ShaderMtlDescFilter {
  Unk_00694910_s(nushadermtldesc_s const *desc, i32 a, i32 b);
};

// FUNCTION: LEGOBATMAN 0x00694910
Unk_00694910_s::Unk_00694910_s(nushadermtldesc_s const *desc, i32 a, i32 b)
    : ShaderMtlDescFilter(desc, 0, a, b) {}

struct Unk_00694940_s {
  u8 unk_00[0xa60];
  u8 value; // 0xa60
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x00694940
void Unk_00694940_s::Set(u8 v) { value = v; }

// SYNTHETIC: LEGOBATMAN 0x00694950 ShaderBuilderGen::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x00694970
void ShaderBuilderGen::SetIncludeDirectories(char const *dirs) {
  strcpy(include_directories, dirs);
}

// FUNCTION: LEGOBATMAN 0x00694990
void ShaderBuilderGen::SetSaveDirectory(char const *dir) {
  strcpy(save_dir, dir);
}

// FUNCTION: LEGOBATMAN 0x006949b0
void ShaderBuilderGen::SetProfile(i32 profile, i32 major, i32 minor) {
  interp.SetTypeArgs(profile, major, minor);
}

// FUNCTION: LEGOBATMAN 0x006949c0
void ShaderBuilderGen::FUN_006949c0(const char *name, i32 value) {
  interp.FUN_00697f00(name, value);
}

// FUNCTION: LEGOBATMAN 0x006949d0
void ShaderBuilderGen::SetForceMode(char force) { interp.force_mode = force; }

struct Unk_006949e0_s {
  u8 unk_00[0xc6c];
  u8 value; // 0xc6c
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x006949e0
u8 Unk_006949e0_s::Get() { return value; }

struct Unk_006949f0_s {
  u8 unk_00[0xc70];
  i32 value; // 0xc70
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006949f0
i32 Unk_006949f0_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x00694a00
void ShaderBuilderGen::buildHeader(nushadermtldesc_s const *desc,
                                   PreInterpretor &interp) {
  ShaderMtlDescFilter filter(desc, 0, 0, 0);
  buildHeader(&filter, interp);
}

struct Unk_00694a70_s {
  i32 value; // 0x0
  i32 Get();
};

class HLSLShaderBuilder : public ShaderBuilderGen {
public:
  // FUNCTION: LEGOBATMAN 0x00694a40
  HLSLShaderBuilder(VirtualStackAllocator &a) : ShaderBuilderGen(a, 0) {}
  virtual void buildHeader(const ShaderMtlDescFilter *filter,
                           PreInterpretor &interp);
  virtual void buildHeader(const nushadermtldesc_s *desc,
                           PreInterpretor &interp);
};

// SYNTHETIC: LEGOBATMAN 0x00694a60 HLSLShaderBuilder::~HLSLShaderBuilder

// FUNCTION: LEGOBATMAN 0x00694a70
i32 Unk_00694a70_s::Get() { return value >= 0; }

// The vector iterators construct and destroy these with 0x694b70/0x694b80.
struct NuShaderObject { // size 0x5b0
  i32 state;
  i32 refs; // 0x4
  u32 key;  // 0x8
  char pad[0x5ac - 0xc];
  u32 flags; // 0x5ac
  NuShaderObject();
  ~NuShaderObject();
  void InitHLSL(const u32 *key, i32 index, const char *vertex_source,
                i32 vertex_length, const char *pixel_source, i32 pixel_length,
                i32 version);
  i32 GetMarker();
};

// Accessors in three layers, each calling the one below.
// FUNCTION: LEGOBATMAN 0x00694a80
static void NuShaderObjectBaseIncRef(NuShaderObject *shader) { shader->refs++; }

// FUNCTION: LEGOBATMAN 0x00694a90
static i32 NuShaderObjectBaseGetRefCount(NuShaderObject *shader) {
  return shader->refs;
}

// FUNCTION: LEGOBATMAN 0x00694aa0
static i32 NuShaderObjectBaseGetMarker(NuShaderObject *shader) {
  return shader->state;
}

// FUNCTION: LEGOBATMAN 0x00694ab0
static u32 *NuShaderObjectBaseGetKeyAddress(NuShaderObject *shader) {
  return &shader->key;
}

struct Unk_00694ac0_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00694ac0
i32 Unk_00694ac0_s::Get() { return value >= 0; }

// FUNCTION: LEGOBATMAN 0x00694ad0
static i32 PCShaderObjectGetMarkerHLSLPc(NuShaderObject *shader) {
  return NuShaderObjectBaseGetMarker(shader);
}

// FUNCTION: LEGOBATMAN 0x00694ae0
static void PCShaderObjectIncRefHLSLPc(NuShaderObject *shader) {
  NuShaderObjectBaseIncRef(shader);
}

// FUNCTION: LEGOBATMAN 0x00694af0
static i32 PCShaderObjectGetRefCountHLSLPc(NuShaderObject *shader) {
  return NuShaderObjectBaseGetRefCount(shader);
}

// FUNCTION: LEGOBATMAN 0x00694b00
static u32 *PCShaderObjectGetKeyAddressHLSLPc(NuShaderObject *shader) {
  return NuShaderObjectBaseGetKeyAddress(shader);
}

struct Unk_00694b10_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00694b10
i32 Unk_00694b10_s::Get() { return value >= 0; }

// FUNCTION: LEGOBATMAN 0x00694b20
static i32 NuShaderObjectGetMarker(NuShaderObject *shader) {
  return PCShaderObjectGetMarkerHLSLPc(shader);
}

// FUNCTION: LEGOBATMAN 0x00694b30
static void NuShaderObjectIncRef(NuShaderObject *shader) {
  PCShaderObjectIncRefHLSLPc(shader);
}

// FUNCTION: LEGOBATMAN 0x00694b40
static u32 *NuShaderObjectGetKeyAddress(NuShaderObject *shader) {
  return PCShaderObjectGetKeyAddressHLSLPc(shader);
}

// FUNCTION: LEGOBATMAN 0x00694b50
static i32 NuShaderObjectGetRefCount(NuShaderObject *shader) {
  return PCShaderObjectGetRefCountHLSLPc(shader);
}

struct Unk_00694b60Elem { // size 0xc
  i16 value;
  u8 unk_02[0xa];
};

struct Unk_00694b60_s {
  u8 unk_00[0x1c];
  Unk_00694b60Elem elems[1]; // 0x1c
};

// FUNCTION: LEGOBATMAN 0x00694b60
static i32 Unk_00694b60(Unk_00694b60_s *p, i32 index) {
  return p->elems[index].value >= 0;
}

void NuShaderObjectInit(char *shader);

// FUNCTION: LEGOBATMAN 0x00694b70
NuShaderObject::NuShaderObject() { NuShaderObjectInit((char *)this); }

// Incremental-link thunk to NuShaderObjectDestroy.
void FUN_00694290(void *shader);

// FUNCTION: LEGOBATMAN 0x00694b80
NuShaderObject::~NuShaderObject() { FUN_00694290(this); }

// FUNCTION: LEGOBATMAN 0x00694b90
void NuShaderObject::InitHLSL(const u32 *key, i32 index,
                              const char *vertex_source, i32 vertex_length,
                              const char *pixel_source, i32 pixel_length,
                              i32 version) {
  PCShaderObjectInitHLSLPc((NUSHADEROBJECT *)this, key, index, vertex_source,
                           vertex_length, pixel_source, pixel_length, version);
}

void FUN_00693c70(u32 *out, class ShaderMtlDescFilter *filter_,
                  i32 pixel_stage);

// The slots of the shader manager; the derived class compiles into them.
template <class T> class ShaderManagerTemplate {
public:
  T slots[1000];
  i32 current;
  i32 f163788;
  ShaderManagerTemplate() {
    f163788 = 0;
    current = -1;
    NuShaderObjectIncRef(&slots[0]);
  }
  virtual ~ShaderManagerTemplate() {}
  virtual bool CreateShader(ShaderMtlDescFilter *filter, bool c, T *slot,
                            u32 key) {
    return false;
  }
  virtual void AdaptDescriptor(nushadermtldesc_s *shader_desc, numtl_s *mtl) {}
};

// from saga-pc nu3d/ShaderObjectKey.h: two words of the shader material
// description from layer_flags on, passed by value.
struct PC_SHADER_LAYER_WORD {
  u32 flags;
  u32 selectors;
};

struct ShaderManagerHLSL : ShaderManagerTemplate<NuShaderObject> {
  HLSLShaderBuilder *compiler;
  ShaderCompilerBufferAllocator a;
  ShaderCompilerBufferAllocator b;
  ShaderManagerHLSL(VirtualStackAllocator &allocator);
  ~ShaderManagerHLSL();
  bool CreateShader(ShaderMtlDescFilter *filter, bool c, NuShaderObject *slot,
                    u32 key);
  void AdaptDescriptor(nushadermtldesc_s *shader_desc, numtl_s *mtl);
  void BuildPrecompiledShader(PC_SHADER_LAYER_WORD layers,
                              const char *vertex_text, i32 vertex_length,
                              const char *pixel_text, i32 pixel_length);
  void FUN_006954e0(u32 idx, f32 *data);
  void FUN_00695610(u32 idx, u32 off, f32 *data);
  void FUN_00695760(u32 idx, u32 first, i32 count, f32 *data);
  void FUN_00695920(u32 idx, u32 first, i32 count, f32 *data);
};

struct AdaptDesc {
  u32 flags; // 0x00
  char pad4[0x38 - 4];
  i32 lightmap_tid1; // 0x38
  char pad3c[0x88 - 0x3c];
  f32 shininess; // 0x88
  char pad8c[0x13c - 0x8c];
  u32 vertex_format; // 0x13c
  char pad140[0x1b4 - 0x140];
  u8 bits1b4_low : 4; // 0x1b4
  u8 count1b4 : 3;
  u8 bit1b4 : 1;
  char pad1b5[3];
  u32 layer_flags;  // 0x1b8
  u32 layer_flags2; // 0x1bc
};
struct AdaptMaterial {
  char pad0[0x40];
  u32 attribs; // 0x40
};

// FUNCTION: LEGOBATMAN 0x00694bc0
i32 NuShaderObject::GetMarker() { return NuShaderObjectGetMarker(this); }

extern i32 PCDeviceHardwareVertexProcessingPC;

// FUNCTION: LEGOBATMAN 0x00694bd0
i32 Unk_00694bd0(void) { return PCDeviceHardwareVertexProcessingPC; }

// after saga-pc nu2api/ShaderObjectKey_pc.cpp
// FUNCTION: LEGOBATMAN 0x00694be0
void ShaderManagerHLSL::AdaptDescriptor(nushadermtldesc_s *shader_desc,
                                        numtl_s *mtl) {
  AdaptDesc *desc = (AdaptDesc *)shader_desc;
  AdaptMaterial *material = (AdaptMaterial *)mtl;
  if ((desc->vertex_format & 0x4000000) != 0) {
    desc->layer_flags |= 0x80000000;
    desc->flags |= 0x200000;
  }
  desc->flags &= 0xffbfffff;
  desc->layer_flags &= 0xfffdffff;
  switch (*(i32 *)((char *)compiler + 0xc70)) {
  case 3:
    desc->flags &= 0xff77dffb;
    desc->layer_flags &= 0xe7fadffb;
    break;
  case 2:
    desc->flags &= 0xff7efffb;
    desc->layer_flags &= 0xbffbfffb;
    if ((desc->flags & 0x20) != 0) {
      desc->flags &= ~8;
      desc->layer_flags &= ~8;
    }
    if ((desc->flags & 0x20) != 0) {
      desc->flags &= 0xfffdffff;
      desc->layer_flags &= 0xffff7fff;
    }
    if ((desc->flags & 0x20) != 0) {
      desc->flags &= ~3;
      desc->layer_flags &= ~3;
    }
    if ((desc->flags & 0x20000) != 0 || (desc->layer_flags & 0x8000) != 0) {
      desc->flags &= ~8;
      desc->layer_flags &= ~8;
    }
    if ((desc->flags & 3) != 0) {
      desc->flags &= 0xbfffffef;
      desc->layer_flags &= 0xfdffffef;
    }
    if ((desc->flags & 2) != 0) {
      desc->flags = (desc->flags & ~2) | 1;
      desc->layer_flags = (desc->layer_flags & ~2) | 1;
    }
    if ((desc->flags & 0x60) == 0x60) {
      desc->flags &= ~1;
      desc->layer_flags &= ~1;
    }
    if ((desc->flags & 0x80) != 0) {
      desc->flags &= ~1;
      desc->layer_flags &= ~1;
    }
    if ((desc->flags & 0x25) == 0x25) {
      desc->flags &= ~1;
      desc->layer_flags &= ~1;
    }
    if ((desc->flags & 1) != 0 && desc->lightmap_tid1 != 0) {
      desc->flags &= ~1;
      desc->layer_flags &= ~1;
    }
    desc->flags &= 0xffff9bff;
    desc->layer_flags &= 0xffff9bff;
    if ((desc->layer_flags & 8) != 0 && (desc->layer_flags & 0x80000) != 0) {
      desc->layer_flags &= ~3;
    }
    desc->flags &= 0xfdffffef;
    desc->layer_flags &= 0xffefffef;
    if ((desc->flags & 0x49) == 0x49) {
      desc->flags &= ~1;
      desc->layer_flags &= ~1;
    }
    if ((desc->flags & 0x100) != 0 && (desc->flags & 8) != 0) {
      desc->flags &= ~8;
      desc->layer_flags &= ~8;
    }
    if ((desc->flags & 0x80201000) == 0x80201000) {
      desc->flags &= ~9;
      desc->layer_flags &= ~9;
    }
    desc->flags &= 0xfff7ffff;
    desc->layer_flags &= 0xe7feffff;
    desc->layer_flags2 &= 0xffffffe7;
    if ((desc->layer_flags2 & 0x1000) != 0) {
      desc->layer_flags &= ~0x20;
    }
    if (desc->count1b4 > 0 || (desc->bit1b4 > 0) > 0) {
      desc->flags &= ~8;
      desc->layer_flags &= ~8;
    }
    break;
  case 1: {
    bool layer = (desc->layer_flags & 0x400) != 0;
    if ((desc->layer_flags & 0x20000200) == 0) {
      desc->flags &= ~0x400;
      desc->layer_flags &= ~0x400;
    }
    if (layer && (desc->layer_flags & 0x400) == 0 &&
        (material->attribs & 0x700000) != 0x100000) {
      material->attribs &= 0x807fffff;
    }
    if ((desc->flags & 0x4000) != 0) {
      desc->shininess = (f32)(desc->shininess * (f64)0.4f);
    }
    desc->layer_flags &= 0xffff9ffc;
    desc->flags &= 0xffff9ffc;
    if ((desc->flags & 0x10000) == 0) {
      if ((desc->flags & 0x20) != 0) {
        desc->flags &= ~8;
        desc->layer_flags &= ~8;
      }
    } else {
      desc->flags &= ~0x20;
      desc->layer_flags &= ~0x20;
    }
    if ((desc->flags & 3) != 0) {
      desc->flags &= ~8;
      desc->layer_flags &= ~8;
    }
    desc->flags &= 0xf916fffb;
    desc->layer_flags &= 0x27c8fffb;
    if ((desc->layer_flags & 0x4000000) != 0) {
      desc->flags &= ~0x28;
      desc->layer_flags &= ~0x28;
    }
    break;
  }
  }
  if (*((char *)compiler + 0xc6c) != 0) {
    desc->flags &= 0xfffffbd7;
    desc->layer_flags &= 0xfffffbd7;
  }
}

// FUNCTION: LEGOBATMAN 0x00694f70
bool ShaderManagerHLSL::CreateShader(ShaderMtlDescFilter *filter, bool c,
                                     NuShaderObject *slot, u32 key) {
  u32 key2 = 0;
  char *f = (char *)filter;
  FUN_00693c70(&key2, filter, c != 0);
  a.Clear();
  b.Clear();
  compiler->buildShaderCode(filter, &a, &b);
  // The original tests the pixel text here: VC8 removes the branch late, but
  // the text stays in ebp and is loaded before the first push.
  i32 pixel_length = b.GetLength();
  PCShaderObjectInitHLSLPc((NUSHADEROBJECT *)slot, &key2, key, a.GetData(),
                           a.GetLength(),
                           b.GetData() != NULL ? b.GetData() : NULL,
                           pixel_length, *(i32 *)((char *)compiler + 0xc70));
  struct Bits {
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 1;
    u32 b5 : 1;
    u32 b6 : 1;
  };
  Bits *bits = (Bits *)&slot->flags;
  bits->b0 = f[0x10] == 0;
  bits->b1 = f[0x12] != 0;
  u8 v2;
  if (f[0x10]) {
    v2 = 0;
  } else {
    v2 = *(u8 *)(*(char **)f + 0x1ba) & 1;
  }
  bits->b2 = v2;
  bits->b3 = f[0x15] != 0;
  bits->b4 = f[0x14] != 0;
  bits->b5 = f[0x10] != 0;
  bits->b6 = f[0x17] != 0;
  return true;
}

// SYNTHETIC: LEGOBATMAN 0x006950d0 ShaderManagerTemplate<struct NuShaderObject>::ShaderManagerTemplate<struct NuShaderObject>
// SYNTHETIC: LEGOBATMAN 0x00695120 ShaderManagerTemplate<struct NuShaderObject>::~ShaderManagerTemplate<struct NuShaderObject>
// SYNTHETIC: LEGOBATMAN 0x00695140 ShaderManagerTemplate<struct NuShaderObject>::CreateShader
// SYNTHETIC: LEGOBATMAN 0x00695150 ShaderManagerTemplate<struct NuShaderObject>::AdaptDescriptor
// SYNTHETIC: LEGOBATMAN 0x00695160 ShaderManagerTemplate<struct NuShaderObject>::`scalar deleting dtor'

// SYNTHETIC: LEGOBATMAN 0x006951a0 Unk_006951a0<char>

// What is left of a report on uniforms of more than four registers.
template <class T> void Unk_006951a0(T *shader) {}

// SYNTHETIC: LEGOBATMAN 0x006951d0 HLSLShaderBuilder::`scalar deleting dtor'

static __forceinline void *operator new(size_t size, VirtualStackAllocator &a,
                                        i32 = 0) throw() {
  return a.Alloc(size);
}
void operator delete(void *, VirtualStackAllocator &, i32);

// The uber shader source and its length.
// GLOBAL: LEGOBATMAN 0x0096a100
extern char g_unk0096a100[];
extern u8 g_unk009d10c8;

// FUNCTION: LEGOBATMAN 0x006951f0
ShaderManagerHLSL::ShaderManagerHLSL(VirtualStackAllocator &allocator)
    : a(0x10000, true), b(0x10000, true) {
  compiler = new (allocator) HLSLShaderBuilder(allocator);
  compiler->SetSaveDirectory("C:\\genShaders");
  compiler->SetIncludeDirectories(
      "./shaders;../nu2api/shaderBuilder;C:\\projects\\nu2api\\shaderBuilder");
  compiler->compileInto(g_unk0096a100, 0x3088b);
  compiler->SetProfile(PCDeviceHardwareVertexProcessingPC, 8, 2);
  compiler->interp.FUN_00697f00("skinMatrix", 8);
  compiler->interp.FUN_00697f00("blendShapes", 8);
  compiler->SetForceMode(g_unk009d10c8);
}

// FUNCTION: LEGOBATMAN 0x00695380
ShaderManagerHLSL::~ShaderManagerHLSL() {
  for (i32 i = 0; i < 1000; i++) {
    if (slots[i].state >= 0) {
      FUN_00694660((Obj00694660 *)&slots[i]);
    }
  }
}

// from saga-pc nu3d/nushaderobject_access.h (AllocateSlot, a header template
// member): the caller sees that `out_index` does not escape. Matched copy in
// numath/nuvec4_unk.cpp.
struct Unk00692f20Mgr {
  char pad0[4];
  NuShaderObject slots[1000];
  int cur; // 0x163784
  Obj00694660 *Alloc(int *out_index);
};
inline Obj00694660 *Unk00692f20Mgr::Alloc(int *out_index) {
  i32 i;
  for (i = cur + 1; i < 1000; ++i) {
    if (NuShaderObjectGetRefCount(&slots[i]) <= 0) {
      cur = i;
      FUN_00694660((Obj00694660 *)&slots[i]);
      *out_index = i;
      return (Obj00694660 *)&slots[i];
    }
  }
  for (i = 0; i < cur; ++i) {
    if (NuShaderObjectGetRefCount(&slots[i]) <= 0) {
      cur = i;
      FUN_00694660((Obj00694660 *)&slots[i]);
      *out_index = i;
      return (Obj00694660 *)&slots[i];
    }
  }
  return 0;
}
// FUNCTION: LEGOBATMAN 0x00695430
void ShaderManagerHLSL::BuildPrecompiledShader(PC_SHADER_LAYER_WORD layers,
                                               const char *vertex_text,
                                               i32 vertex_length,
                                               const char *pixel_text,
                                               i32 pixel_length) {
  u32 key;
  Unk_006947f0((i32 *)&key);
  FUN_00693b10(&key, layers.flags, layers.selectors);
  NuShaderObject *shader = NULL;
  for (i32 i = 0; i < 1000; i++) {
    if (Unk_00694800((i32 *)&key,
                     (i32 *)NuShaderObjectGetKeyAddress(&slots[i]))) {
      shader = &slots[i];
      break;
    }
  }
  i32 index;
  if (shader != NULL) {
    index = shader->GetMarker();
    FUN_00694660((Obj00694660 *)shader);
  } else {
    shader = (NuShaderObject *)((Unk00692f20Mgr *)this)->Alloc(&index);
  }
  PCShaderObjectInitHLSLPc((struct nushaderobject_s *)shader, &key, index,
                           vertex_text, vertex_length, pixel_text, pixel_length,
                           compiler->interp.profile);
}

struct Unk6954e0Ent {
  char pad0[8];
  i32 count;
  i32 kind;
  u32 flags;
  u32 reg;
  i32 mode;
  char data[0x40];
};
struct ShaderUniformRecord;
// GLOBAL: LEGOBATMAN 0x0099af10
extern ShaderUniformRecord ShaderUniformRecords[118];
void ShaderParamSetValuesByIndex(struct ShaderParamTableView *table, i32 index,
                                 i32 first_element, i32 count,
                                 const f32 *values);
extern "C" void PCDeviceSetVertexShaderConstantsF(u32 reg, const f32 *data,
                                                  u32 count);
extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data,
                                                 u32 count);

// FUNCTION: LEGOBATMAN 0x006954e0
void ShaderManagerHLSL::FUN_006954e0(u32 idx, f32 *data) {
  Unk6954e0Ent *uniform = &((Unk6954e0Ent *)ShaderUniformRecords)[idx];
  if (*(i32 *)((char *)compiler + 0xc70) != 4) {
    if (uniform->mode != 0 || FUN_006930a0() == NULL) {
      if (uniform->count <= 4) {
        memcpy(uniform->data, data, uniform->count * 16);
      } else {
        Unk_006951a0(FUN_006930a0());
      }
    }
    if ((uniform->mode == 0 || uniform->mode == 2) && FUN_006930a0() != NULL) {
      char *bound = FUN_006930a0();
      if (Unk_00694b60((Unk_00694b60_s *)bound, idx)) {
        ShaderParamSetValuesByIndex(
            (struct ShaderParamTableView *)FUN_006930a0(), idx, 0, 1, data);
      }
    }
    return;
  }
  f32 transposed[16];
  const f32 *submitted;
  if (uniform->kind == 4) {
    NuMtxTranspose((numtx_s *)transposed, (numtx_s *)data);
    submitted = transposed;
  } else {
    submitted = data;
  }
  switch (uniform->flags & 3) {
  case 3:
    PCDeviceSetVertexShaderConstantsF(uniform->reg, submitted, uniform->count);
    PCDeviceSetPixelShaderConstantsF(uniform->reg, submitted, uniform->count);
    break;
  case 2:
    PCDeviceSetPixelShaderConstantsF(uniform->reg, submitted, uniform->count);
    break;
  case 1:
    PCDeviceSetVertexShaderConstantsF(uniform->reg, submitted, uniform->count);
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x00695610
void ShaderManagerHLSL::FUN_00695610(u32 idx, u32 off, f32 *data) {
  Unk6954e0Ent *e = &((Unk6954e0Ent *)ShaderUniformRecords)[idx];
  f32 tmp[16];
  if (*(i32 *)((char *)compiler + 0xc70) != 4) {
    if (e->mode != 0 || FUN_006930a0() == 0) {
      if (e->count <= 4) {
        memcpy(e->data, data, e->count << 4);
      } else {
        Unk_006951a0(FUN_006930a0());
      }
    }
    if (e->mode == 0 || e->mode == 2) {
      if (FUN_006930a0() != 0 &&
          Unk_00694b60((Unk_00694b60_s *)FUN_006930a0(), idx)) {
        ShaderParamSetValuesByIndex(
            (struct ShaderParamTableView *)FUN_006930a0(), idx, off, 1, data);
      }
    }
    return;
  }
  f32 *src;
  if (e->kind == 4) {
    NuMtxTranspose((numtx_s *)tmp, (numtx_s *)data);
    src = tmp;
  } else {
    src = data;
  }
  switch (e->flags & 3) {
  case 1:
    PCDeviceSetVertexShaderConstantsF(e->reg + off, src, e->kind);
    break;
  case 2:
    PCDeviceSetPixelShaderConstantsF(e->reg + off, src, e->kind);
    break;
  case 3:
    PCDeviceSetVertexShaderConstantsF(e->reg + off, src, e->kind);
    PCDeviceSetPixelShaderConstantsF(e->reg + off, src, e->kind);
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x00695760
void ShaderManagerHLSL::FUN_00695760(u32 idx, u32 first, i32 count, f32 *data) {
  Unk6954e0Ent *e = &((Unk6954e0Ent *)ShaderUniformRecords)[idx];
  f32 tmp[16][16];
  if (*(i32 *)((char *)compiler + 0xc70) != 4) {
    if (e->mode != 0 || FUN_006930a0() == 0) {
      if (e->count <= 4) {
        memcpy(e->data, data, e->count << 4);
      } else {
        Unk_006951a0(FUN_006930a0());
      }
    }
    if (e->mode == 0 || e->mode == 2) {
      if (FUN_006930a0() != 0 &&
          Unk_00694b60((Unk_00694b60_s *)FUN_006930a0(), idx)) {
        ShaderParamSetValuesByIndex(
            (struct ShaderParamTableView *)FUN_006930a0(), idx, first, count,
            data);
      }
    }
    return;
  }
  f32 *src;
  if (e->kind == 4) {
    f32 *matrices = data;
    for (i32 i = 0; i < count; i++) {
      NuMtxTranspose((numtx_s *)tmp[i], (numtx_s *)matrices);
      matrices += 16;
    }
    first *= 4;
    src = tmp[0];
  } else {
    src = data;
  }
  switch (e->flags & 3) {
  case 1:
    PCDeviceSetVertexShaderConstantsF(e->reg + first, src, e->kind * count);
    break;
  case 2:
    PCDeviceSetPixelShaderConstantsF(e->reg + first, src, e->kind * count);
    break;
  case 3:
    PCDeviceSetVertexShaderConstantsF(e->reg + first, src, e->kind * count);
    PCDeviceSetPixelShaderConstantsF(e->reg + first, src, e->kind * count);
    break;
  }
}

void FUN_00694740(struct ShaderParamTableView *t, i32 index, i32 first_element,
                  i32 count, const f32 *values);

// FUNCTION: LEGOBATMAN 0x00695920
void ShaderManagerHLSL::FUN_00695920(u32 idx, u32 first, i32 count, f32 *data) {
  Unk6954e0Ent *e = &((Unk6954e0Ent *)ShaderUniformRecords)[idx];
  if (*(i32 *)((char *)compiler + 0xc70) != 4) {
    if (e->mode != 0 || FUN_006930a0() == 0) {
      if (e->count <= 4) {
        memcpy(e->data, data, e->count << 4);
      } else {
        Unk_006951a0(FUN_006930a0());
      }
    }
    if (e->mode == 0 || e->mode == 2) {
      if (FUN_006930a0() != 0 &&
          Unk_00694b60((Unk_00694b60_s *)FUN_006930a0(), idx)) {
        FUN_00694740((struct ShaderParamTableView *)FUN_006930a0(), idx, first,
                     count, data);
      }
    }
    return;
  }
  switch (e->flags & 3) {
  case 1:
    PCDeviceSetVertexShaderConstantsF(e->reg + first, data, e->kind * count);
    break;
  case 2:
    PCDeviceSetPixelShaderConstantsF(e->reg + first, data, e->kind * count);
    break;
  case 3:
    PCDeviceSetVertexShaderConstantsF(e->reg + first, data, e->kind * count);
    PCDeviceSetPixelShaderConstantsF(e->reg + first, data, e->kind * count);
    break;
  }
}

// SYNTHETIC: LEGOBATMAN 0x00695a70 ShaderManagerHLSL::`scalar deleting dtor'

// This one belongs to unk_00696180.cpp's object. It stays here because its
// caller there (0x006964a0) inlines it when it can see the body.

static inline f32 ClampF32(f32 x) {
  return x < 0.0f ? 0.0f : (x > 15.96875 ? 15.96875f : x);
}

// FUNCTION: LEGOBATMAN 0x00695db0
i32 ClampPositiveF32(f32 x) {
  f32 r = ClampF32(x);
  return *(i32 *)&r;
}
