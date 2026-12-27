// nu2api/nu3d/unk_00699f00.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nucore/numem.h"
#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"
#include "nu3d_types.h"

// FUNCTION: LEGOBATMAN 0x00699f00
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00699f00(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

#include "shader_builder_unk.h"
#include <stddef.h>
#include <string.h>

// FUNCTION: LEGOBATMAN 0x00699cc0
__declspec(noinline)
ShaderCompilerBufferAllocator::ShaderCompilerBufferAllocator(
    VirtualStackAllocator &memory, i32 size) {
  i32 s = size;
  i32 align = (s < 0x10) ? s : 0x10;
  u32 p = ((u32)memory.cursor + align - 1) & ~(align - 1);
  memory.cursor = (u8 *)(p + s);
  data = (char *)p;
  capacity = s;
  length = 0;
  owns_memory = 0;
}

// FUNCTION: LEGOBATMAN 0x00699d00
ShaderCompilerBufferAllocator::~ShaderCompilerBufferAllocator() {
  if (data != NULL && owns_memory) {
    ::operator delete(data);
    data = NULL;
  }
}

// FUNCTION: LEGOBATMAN 0x00699c90
ShaderCompilerBufferAllocator::ShaderCompilerBufferAllocator(i32 size,
                                                             bool owns) {
  data = (char *)::operator new(size);
  capacity = size;
  owns_memory = owns;
  length = 0;
}

// FUNCTION: LEGOBATMAN 0x00699d20
char *ShaderCompilerBufferAllocator::CopyTerminated() {
  char *copy = (char *)::operator new(length + 1);
  memcpy(copy, data, length);
  copy[length] = 0;
  return copy;
}

__forceinline void ShaderCompilerBufferAllocator::Grow(i32 size) {
  char *memory = (char *)::operator new(size);
  i32 copied = length < size ? length : size;
  memcpy(memory, data, copied);
  ::operator delete(data);
  data = memory;
  capacity = size;
  if (length > size) {
    length = size;
  }
}

// FUNCTION: LEGOBATMAN 0x00699d50
__declspec(noinline) void ShaderCompilerBufferAllocator::Resize(i32 size) {
  Grow(size);
}

// FUNCTION: LEGOBATMAN 0x00699da0
__declspec(noinline) void
ShaderCompilerBufferAllocator::AppendBytes(const char *source, i32 count) {
  if (length + count > capacity) {
    Grow((3 * (length + count)) / 2);
  }
  strncpy(data + length, source, count);
  length += count;
}

// FUNCTION: LEGOBATMAN 0x00699e20
i32 ShaderCompilerBufferAllocator::Find(const char *text, i32 start) {
  const char *match = text;
  char *cursor = data + start;
  for (; start < length; ++start, ++cursor) {
    if (*match == 0) {
      return start - (match - text);
    }
    if (*cursor != *match) {
      if (match != text) {
        match = text;
      }
    } else {
      ++match;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x00699e70
bool ShaderCompilerBufferAllocator::MatchesAt(i32 start, const char *text) {
  char *cursor = data + start;
  for (; start < length && *text != 0; ++start, ++cursor, ++text) {
    if (*cursor != *text) {
      return false;
    }
  }
  return true;
}

// FUNCTION: LEGOBATMAN 0x00699eb0
void ShaderCompilerBufferAllocator::OverwriteText(i32 start, const char *text) {
  char *cursor = data + start;
  for (; start < length && *text != 0; ++start, ++cursor, ++text) {
    *cursor = *text;
  }
}

// FUNCTION: LEGOBATMAN 0x00699ee0
void ShaderCompilerBufferAllocator::WriteBytes(i32 offset, const void *source,
                                               i32 count) {
  memcpy(data + offset, source, count);
}

struct Unk_0069a240 {
  u32 FUN_0069a0b0();
  u32 FUN_0069a0d0();
  u32 FUN_0069a0f0();
  u32 FUN_0069a110();
  u32 FUN_0069a160();
  u32 FUN_0069a240();
  u32 FUN_0069a260();
  u32 FUN_0069a280();
  u32 FUN_0069a2a0();
  u32 FUN_0069a360();
  u32 FUN_0069a380();
  u32 FUN_0069a3a0();
  u32 FUN_0069a3c0();
  u32 FUN_0069a440();
  u32 FUN_0069a4a0();
  u32 FUN_0069a4c0();
  u32 FUN_0069a080();
  u32 FUN_0069a2d0();
  u32 FUN_0069a3e0();
  u32 FUN_0069a410();
  char *p;
  char pad[4];
  i32 f8;   // 0x8
  u8 flags; // 0xc
  char pad2[3];
  u8 flag; // 0x10
};

struct Unk_0069a060 {
  u32 FUN_0069a060();
  u32 FUN_0069a1d0();
  u32 FUN_0069a200();
  u32 FUN_0069a220();
  u32 FUN_0069a470();
  char *p;
  char pad[0xc];
  u8 flag;
  char pad2[5];
  u8 flag2;
};

// FUNCTION: LEGOBATMAN 0x00699f20
void ShaderCompilerBufferAllocator::Append(const char *s) {
  AppendBytes(s, strlen(s));
}

extern "C" int sprintf(char *, const char *, ...);

// FUNCTION: LEGOBATMAN 0x00699f50
void ShaderCompilerBufferAllocator::AppendInt(i32 v) {
  char buf[64];
  sprintf(buf, "%d", v);
  AppendBytes(buf, strlen(buf));
}

// FUNCTION: LEGOBATMAN 0x00699fb0
void ShaderCompilerBufferAllocator::SetLength(i32 n) {
  if (capacity < n) {
    Resize(n);
  }
  length = n;
}

struct Unk_00699fd0 {
  u8 unk_00[4];
  i32 f4; // 0x4
  u8 unk_08[4];
  i32 fc; // 0xc
  void FUN_00699fd0();
};

// FUNCTION: LEGOBATMAN 0x00699fd0
void Unk_00699fd0::FUN_00699fd0() { f4 = fc; }

struct Unk_00699fe0_s {
  u8 unk_00[0xa6c];
  i32 value; // 0xa6c
  void Set(i32 v);
};

// FUNCTION: LEGOBATMAN 0x00699fe0
void Unk_00699fe0_s::Set(i32 v) { value = v; }

struct Unk_00699ff0 {
  u8 unk_00[0x578];
  i32 f578; // 0x578
  u8 unk_57c[0xa38 - 0x57c];
  i32 fa38; // 0xa38
  u8 unk_a3c[4];
  i32 fa40; // 0xa40
  void FUN_00699ff0();
};

// FUNCTION: LEGOBATMAN 0x00699ff0
void Unk_00699ff0::FUN_00699ff0() {
  fa38 = fa40;
  f578 = 0;
}

struct Unk_0069a010_def {
  u8 unk_00[0x20];
  i32 expansion_state; // 0x20
};
struct Unk_0069a010 {
  u8 unk_00[0x57c];
  Unk_0069a010_def *definitions[0x104]; // 0x57c
  i32 definition_count;                 // 0x98c
  void ResetDefinitionExpansion();
};

// FUNCTION: LEGOBATMAN 0x0069a010
void Unk_0069a010::ResetDefinitionExpansion() {
  for (i32 i = 0; i < definition_count; ++i) {
    definitions[i]->expansion_state = 0;
  }
}

struct Unk_0069a040 {
  u32 FUN_0069a040();
  u8 unk_00[4];
  char *p; // 0x4
};

// FUNCTION: LEGOBATMAN 0x0069a040
u32 Unk_0069a040::FUN_0069a040() { return (*(u32 *)(p + 0x40) & 0xf) != 0; }

struct Unk_0069a050 {
  i32 FUN_0069a050();
  u8 unk_00[0x18];
  signed char f18; // 0x18
};

// FUNCTION: LEGOBATMAN 0x0069a050
i32 Unk_0069a050::FUN_0069a050() { return f18; }

// FUNCTION: LEGOBATMAN 0x0069a060
u32 Unk_0069a060::FUN_0069a060() {
  if (flag == 0 && flag2 == 0) {
    return (*(u32 *)(p + 0x1b8) >> 25) & 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0069a080
u32 Unk_0069a240::FUN_0069a080() {
  if (flag == 0 && (*(u8 *)(p + 0x1b8) & 4)) {
    return *(f32 *)(p + 0x90) < 1.0f;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0069a0b0
u32 Unk_0069a240::FUN_0069a0b0() {
  if (flag)
    return 0;
  return (*(u32 *)(p + 0x1bc) >> 9) & 1;
}

// FUNCTION: LEGOBATMAN 0x0069a0d0
u32 Unk_0069a240::FUN_0069a0d0() {
  if (flag)
    return 0;
  return (*(u32 *)(p + 0x1bc) >> 12) & 1;
}

// FUNCTION: LEGOBATMAN 0x0069a0f0
u32 Unk_0069a240::FUN_0069a0f0() {
  if (flag)
    return 0;
  return (*(u32 *)(p + 0x1bc) >> 10) & 1;
}

// FUNCTION: LEGOBATMAN 0x0069a110
u32 Unk_0069a240::FUN_0069a110() {
  if (flag)
    return 0;
  return (*(u32 *)(p + 0x1b8) >> 5) & 1;
}

struct Unk_0069a130 {
  u32 FUN_0069a130();
  char *p;
  char pad[0xc];
  u8 flag;
};

// FUNCTION: LEGOBATMAN 0x0069a130
u32 Unk_0069a130::FUN_0069a130() {
  if (flag == 0) {
    u32 v = *(u32 *)(p + 0x1b8);
    if ((v & 0x20) && (v & 0x8000)) {
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0069a160
u32 Unk_0069a240::FUN_0069a160() {
  if (flag)
    return 0;
  return (*(u32 *)(p + 0x1b8) >> 15) & 1;
}

struct Unk_0069a180 {
  u32 FUN_0069a180();
  char *p;
  char pad[0xc];
  u8 flag;
  char pad2[5];
  u8 flag2;
};

// FUNCTION: LEGOBATMAN 0x0069a180
u32 Unk_0069a180::FUN_0069a180() {
  if (flag == 0 && flag2 == 0) {
    return (*(u32 *)(p + 0x1b8) >> 10) & 1;
  }
  return 0;
}

struct Unk_0069a1a0 {
  u32 FUN_0069a1a0();
  char *p;
};

// FUNCTION: LEGOBATMAN 0x0069a1a0
u32 Unk_0069a1a0::FUN_0069a1a0() { return (*(u32 *)(p + 0x13c) >> 28) & 1; }

struct Unk_0069a1b0 {
  u32 FUN_0069a1b0();
  char *p;
  char pad[0xc];
  u8 flag;
  char pad2[5];
  u8 flag2;
};

// FUNCTION: LEGOBATMAN 0x0069a1b0
u32 Unk_0069a1b0::FUN_0069a1b0() {
  if (flag == 0 && flag2 == 0) {
    return (*(u32 *)(p + 0x1b8) >> 3) & 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0069a1d0
u32 Unk_0069a060::FUN_0069a1d0() {
  if (flag == 0 && flag2 == 0) {
    return (*(u32 *)(p + 0x1b8) >> 4) & 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0069a1f0
u8 Unk_0069a1f0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x0069a200
u32 Unk_0069a060::FUN_0069a200() {
  if (flag == 0 && flag2 == 0) {
    return (*(u32 *)(p + 0x1b8) >> 17) & 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0069a220
u32 Unk_0069a060::FUN_0069a220() {
  if (flag == 0 && flag2 == 0) {
    return (*(u32 *)(p + 0x1b8) >> 19) & 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0069a240
u32 Unk_0069a240::FUN_0069a240() {
  if (flag)
    return 0;
  return (*(u32 *)(p + 0x1bc) >> 3) & 1;
}

// FUNCTION: LEGOBATMAN 0x0069a260
u32 Unk_0069a240::FUN_0069a260() {
  if (flag)
    return 0;
  return (*(u32 *)(p + 0x1bc) >> 4) & 1;
}

// FUNCTION: LEGOBATMAN 0x0069a280
u32 Unk_0069a240::FUN_0069a280() {
  if (flag)
    return 0;
  return (*(u32 *)(p + 0x1bc) >> 5) & 1;
}

// FUNCTION: LEGOBATMAN 0x0069a2a0
u32 Unk_0069a240::FUN_0069a2a0() {
  if (flag)
    return 0;
  return (*(u32 *)(p + 0x1bc) >> 6) & 1;
}

struct Unk_0069a310 {
  u32 FUN_0069a310();
  char *p;
  char pad[8];
  u8 flags;
  char pad2[3];
  u8 flag;
};

// FUNCTION: LEGOBATMAN 0x0069a2c0
u8 Unk_0069a2c0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x0069a2d0
u32 Unk_0069a240::FUN_0069a2d0() {
  if (flag == 0 && (*(u32 *)(p + 0x1b8) & 0x4000000) &&
      ((*(u8 *)(p + 0x1bc) & 4) || (flags & 0x40)) && *(u8 *)(p + 0xa8) > 0) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0069a310
u32 Unk_0069a310::FUN_0069a310() {
  if (flag == 0 && (*(u32 *)(p + 0x1b8) & 0x4000000) &&
      !(*(u8 *)(p + 0x1bc) & 4) && !(flags & 0x40) && *(u8 *)(p + 0xa8) > 0) {
    return 1;
  }
  return 0;
}

struct Unk_0069a350 {
  u32 FUN_0069a350();
  u8 unk_00[0x15];
  u8 f15; // 0x15
};

// FUNCTION: LEGOBATMAN 0x0069a350
u32 Unk_0069a350::FUN_0069a350() { return f15 != 0; }

// FUNCTION: LEGOBATMAN 0x0069a360
u32 Unk_0069a240::FUN_0069a360() { return ~(*(u32 *)(p + 0x1bc) >> 8) & 1; }

// FUNCTION: LEGOBATMAN 0x0069a380
u32 Unk_0069a240::FUN_0069a380() {
  if (flag)
    return 0;
  return (*(u32 *)(p + 0x1b8) >> 18) & 1;
}

// FUNCTION: LEGOBATMAN 0x0069a3a0
u32 Unk_0069a240::FUN_0069a3a0() {
  if (flag)
    return 0;
  return (*(u32 *)(p + 0x1b8) >> 30) & 1;
}

// FUNCTION: LEGOBATMAN 0x0069a3c0
u32 Unk_0069a240::FUN_0069a3c0() {
  if (flag)
    return 0;
  return (*(u32 *)(p + 0x1b8) >> 9) & 1;
}

// FUNCTION: LEGOBATMAN 0x0069a3e0
u32 Unk_0069a240::FUN_0069a3e0() {
  if (flag == 0 && (*(u32 *)(p + 0x1b8) & 0x20000000) && f8 > 1) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0069a410
u32 Unk_0069a240::FUN_0069a410() {
  if (flag == 0 && (*(u32 *)(p + 0x1b8) & 0x20000000) && f8 == 1) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0069a440
u32 Unk_0069a240::FUN_0069a440() {
  if (flag)
    return 0;
  return (*(u32 *)(p + 0x1bc) >> 17) & 1;
}

class PC_SHADER_MATERIAL_FILTER {
public:
  u32 HasUnfilteredLayerFlag22() const;
  u32 HasSelector0() const;
  u32 HasSelector1() const;
  char *descriptor;
};

// name is a pairing hint (saga-pc-guess): verify
// FUNCTION: LEGOBATMAN 0x0069a460
u32 PC_SHADER_MATERIAL_FILTER::HasUnfilteredLayerFlag22() const {
  return (*(u32 *)(descriptor + 0x1b8) >> 22) & 1;
}

// FUNCTION: LEGOBATMAN 0x0069a470
u32 Unk_0069a060::FUN_0069a470() {
  if (flag == 0 && flag2 == 0 && !(*(u32 *)(p + 0x1b8) & 0x1000)) {
    return 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0069a4a0
u32 Unk_0069a240::FUN_0069a4a0() {
  if (flag)
    return 0;
  return (*(u32 *)(p + 0x1b8) >> 28) & 1;
}

// FUNCTION: LEGOBATMAN 0x0069a4c0
u32 Unk_0069a240::FUN_0069a4c0() {
  if (flag)
    return 0;
  return (*(u32 *)(p + 0x1bc) >> 7) & 1;
}

// name is a pairing hint (saga-pc-guess): verify
// FUNCTION: LEGOBATMAN 0x0069a4e0
u32 PC_SHADER_MATERIAL_FILTER::HasSelector0() const {
  return *(u32 *)(descriptor + 0x1bc) & 1;
}

// name is a pairing hint (saga-pc-guess): verify
// FUNCTION: LEGOBATMAN 0x0069a4f0
u32 PC_SHADER_MATERIAL_FILTER::HasSelector1() const {
  return (*(u32 *)(descriptor + 0x1bc) >> 1) & 1;
}

// FUNCTION: LEGOBATMAN 0x0069a500
static void FUN_0069a500(char *buf, f32 v) { sprintf(buf, "%f", v); }

// FUNCTION: LEGOBATMAN 0x0069a520
static void FormatFloat2(char *buf, const f32 *v) {
  sprintf(buf, "float2(%f, %f)", v[0], v[1]);
}

// FUNCTION: LEGOBATMAN 0x0069a550
static void FormatFloat4(char *buf, f32 x, f32 y, f32 z, f32 w) {
  sprintf(buf, "float4(%f, %f, %f, %f)", x, y, z, w);
}

// FUNCTION: LEGOBATMAN 0x0069a590
static void FormatColour4(u32 colour, char *buf) {
  sprintf(buf, "float4(%f, %f, %f, %f)", (f32)(colour & 0xff) / 255.0f,
          (f32)((colour >> 8) & 0xff) / 255.0f,
          (f32)((colour >> 16) & 0xff) / 255.0f,
          (f32)((colour >> 24) & 0xff) / 255.0f);
}

// FUNCTION: LEGOBATMAN 0x0069a610
ShaderBuilderGen::ShaderBuilderGen(VirtualStackAllocator &alloc, i32 lang)
    : f204(0), parsed_source(0), interp(alloc, lang),
      source_buffer(alloc, 0x51400), parser_memory(alloc, 0x48800) {
  save_dir[0] = 0;
}

extern const char s_ShaderBuilderDebug[];

class ShaderCompilerParser {
public:
  ShaderCompilerParser();
  ~ShaderCompilerParser();
  void SetIncludeDirectories(const char *dirs);
  ShaderParserNode *Parse(ShaderCompilerBufferAllocator *input, i32 offset,
                          u8 emit, VirtualStackAllocator *memory);

  char pad[0x45c];
};
extern "C" char *strncpy(char *, const char *, unsigned);

// FUNCTION: LEGOBATMAN 0x0069a6b0
ShaderParserNode *ShaderBuilderGen::loadShaderGraphFromString(
    const char *src, i32 len, ShaderCompilerBufferAllocator *buf, i32 off,
    VirtualStackAllocator *memory) {
  i32 length = len < 0 ? (i32)strlen(src) : len;
  i32 size = off + length;
  buf->Clear();
  buf->SetLength(size);
  strncpy(buf->GetData() + off, src, length);
  memset(buf->GetData(), 0x20, off);
  for (i32 i = 0; i < off; i += 100) {
    buf->GetData()[i] = 10;
  }
  ShaderCompilerParser parser;
  parser.SetIncludeDirectories(include_directories);
  return parser.Parse(buf, off, 1, memory);
}

// FUNCTION: LEGOBATMAN 0x0069a800
void ShaderBuilderGen::buildShaderCode(const ShaderMtlDescFilter *filter,
                                       ShaderCompilerBufferAllocator *vs,
                                       ShaderCompilerBufferAllocator *ps) {
  PreInterpretor::Variable *temp;
  ShaderCompilerBufferAllocator *ps2 = ps;
  ShaderParserNode *temp4;
  PreInterpretor *in = &interp;
  ShaderCompilerBufferAllocator *vs2 = vs;
  const ShaderMtlDescFilter *filter_local = filter;
  for (i32 i = 0; i < in->count; i++) {
    PreInterpretor::Variable *temp2 = in->vars[i];

    temp = temp2;
    temp->flag = 0;
  }
  in->pool_a.cursor = in->pool_a.base;
  in->macro_count = 0;
  buildHeader(filter_local, *in);
  in->Expand(parsed_source, 0);
  temp4 = parsed_source;
  in->Expand(temp4, 0);
  in->addSymbol(s_ShaderBuilderDebug, 0, false);
  if (vs2 != 0) {
    vs2->length = 0;
    interp.output_stage = 0;
    in->FUN_00697fb0(vs2);
    in->Expand(parsed_source, vs2);
    if (vs2->length > 0 && vs2->data[vs2->length - 1] != 0) {
      if (vs2->length + 1 > vs2->capacity) {
        vs2->Resize((3 + (vs2->length * 3)) / 2);
      }
      i32 n = vs2->length;
      vs2->data[n] = 0;
      vs2->length++;
    }
  }
  if (ps2 != 0) {
    ps2->length = 0;
    interp.output_stage = 1;
    in->FUN_00697fb0(ps2);
    in->Expand(parsed_source, ps2);
    if (ps2->length > 0 && ps2->data[ps2->length - 1] != 0) {
      if (ps2->length + 1 > ps2->capacity) {
        int temp22 = ps2->length * 3 + 3;

        ps2->Resize((temp22) / 2);
      }
      i32 n = ps2->length;
      char *d = ps2->data;
      d[n] = 0;
      ps2->length = ps2->length++;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0069a950
void Unk_0069a950(void) {}

extern "C" int sprintf(char *, const char *, ...);
int NuFileOpen(char *path, int mode);
int NuFileWrite(int file, void *data, int size);
void NuFileClose(int file);

// FUNCTION: LEGOBATMAN 0x0069a960
void ShaderBuilderGen::printFile(char *suffix, const char *name,
                                 const char *data, i32 size) {
  char path[0x100];
  sprintf(path, "%s\\%s%s", save_dir, name, suffix);
  i32 file = NuFileOpen(path, 1);
  if (file != 0) {
    NuFileWrite(file, (void *)data, size);
    NuFileClose(file);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_compiler.cpp
// FUNCTION: LEGOBATMAN 0x0069a9f0
bool ShaderNextDirectory(const char *list, i32 *position, char *entry) {
  if (*position >= (i32)strlen(list)) {
    return false;
  }
  list += *position;
  while (*list != 0 && *list != ';') {
    *entry++ = *list++;
    ++*position;
  }
  *entry = 0;
  if (*list == ';') {
    ++*position;
  }
  return true;
}

struct Unk_0069aa50_Material {
  u8 pad0[0x14];
  u32 colour14; // 0x14
  u32 colour18;
  u32 colour1c;
  u32 colour20;
  u8 pad24[0x3c - 0x24];
  f32 f3c;
  u8 pad40[0x47 - 0x40];
  u8 flag47;
  u8 pad48[0x64 - 0x48];
  f32 f64_;
  u32 colour68;
  u8 r;
  u8 g;
  u8 b;
  u8 pad6f;
  u32 colour70;
  u32 colour74;
  f32 f78;
  f32 f7c;
  f32 f80;
  f32 f84;
  f32 f88;
  f32 f8c;
  f32 f90;
  f32 f94;
  f32 f98;
  f32 f9c;
  u8 pada0[0x100 - 0xa0];
  f32 f100;
  f32 f104;
  f32 f108;
  u8 pad10c[0x11c - 0x10c];
  f32 v11c[2];
  f32 v124[2];
  f32 v12c[2];
  f32 v134[2];
};

// FUNCTION: LEGOBATMAN 0x0069aa50
void __stdcall FUN_0069aa50(Unk_0069aa50_Material *m, u32 id, char *buf,
                            i32 size) {
  switch (id) {
  case 0:
    FormatColour4(m->colour68, buf);
    break;
  case 2:
    FormatFloat4(buf, ((f32)m->r) / 255.0f, ((f32)m->g) / 255.0f,
                 ((f32)m->b) / 255.0f, m->f100);
    break;
  case 9:
    FUN_0069a500(buf, m->flag47 ? 1.0f : 0.0f);
    break;
  case 10:
    FormatFloat4(buf, m->f80, m->f84 * 0.035f * m->f3c,
                 m->f84 * 0.035f * m->f80, m->f98 - 1.0f);
    break;
  case 11:
    FormatFloat4(buf, m->f3c, 0.0f, 0.0f, 0.0f);
    break;
  case 12:
    FormatFloat4(buf, m->f7c, m->f78, m->f90, m->f94);
    break;
  case 13:
    FormatFloat4(buf, m->f88, m->f8c, 0.0f, 0.0f);
    break;
  case 15:
    FUN_0069a500(buf, m->f64_);
    break;
  case 51:
    FormatColour4(m->colour14, buf);
    break;
  case 52:
    FormatColour4(m->colour18, buf);
    break;
  case 53:
    FormatColour4(m->colour1c, buf);
    break;
  case 54:
    FormatColour4(m->colour20, buf);
    break;
  case 56:
    FormatColour4(m->colour74, buf);
    break;
  case 58:
    FormatColour4(m->colour70, buf);
    break;
  case 59:
    FUN_0069a500(buf, (m->f9c - 1.0f) * 0.1f);
    break;
  case 63:
    FormatFloat2(buf, m->v11c);
    break;
  case 64:
    FormatFloat2(buf, m->v124);
    break;
  case 65:
    FormatFloat2(buf, m->v12c);
    break;
  case 66:
    FormatFloat2(buf, m->v134);
    break;
  case 16:
    FormatFloat4(buf, m->f104, m->f108, 0.0f, 0.0f);
    break;
  }
}
