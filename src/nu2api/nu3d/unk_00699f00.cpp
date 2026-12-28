// nu2api/nu3d/unk_00699f00.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nucore/numem.h"
#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"
#include "nu3d_types.h"

// FUNCTION: LEGOBATMAN 0x00699f00
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

#include "shader_builder_unk.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>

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

// SYNTHETIC: LEGOBATMAN 0x0069a040 PC_SHADER_MATERIAL_FILTER::IsAlphaBlended
// SYNTHETIC: LEGOBATMAN 0x0069a050 PC_SHADER_MATERIAL_FILTER::GetTargetCount
// SYNTHETIC: LEGOBATMAN 0x0069a060 PC_SHADER_MATERIAL_FILTER::HasAnisoFlip
// SYNTHETIC: LEGOBATMAN 0x0069a080 PC_SHADER_MATERIAL_FILTER::HasFresnel
// SYNTHETIC: LEGOBATMAN 0x0069a0b0 PC_SHADER_MATERIAL_FILTER::HasFresnelEdgeAlpha
// SYNTHETIC: LEGOBATMAN 0x0069a0d0 PC_SHADER_MATERIAL_FILTER::HasFresnelFinAlpha
// SYNTHETIC: LEGOBATMAN 0x0069a0f0 PC_SHADER_MATERIAL_FILTER::HasFresnelCentreAlpha
// SYNTHETIC: LEGOBATMAN 0x0069a110 PC_SHADER_MATERIAL_FILTER::HasEnvmapCube
// SYNTHETIC: LEGOBATMAN 0x0069a130 PC_SHADER_MATERIAL_FILTER::HasEnvmapShinemap
// SYNTHETIC: LEGOBATMAN 0x0069a160 PC_SHADER_MATERIAL_FILTER::HasShinemap
// SYNTHETIC: LEGOBATMAN 0x0069a180 PC_SHADER_MATERIAL_FILTER::HasRefraction
// SYNTHETIC: LEGOBATMAN 0x0069a1a0 PC_SHADER_MATERIAL_FILTER::HasVertexFastBlend
// SYNTHETIC: LEGOBATMAN 0x0069a1b0 PC_SHADER_MATERIAL_FILTER::HasPhong
// SYNTHETIC: LEGOBATMAN 0x0069a1d0 PC_SHADER_MATERIAL_FILTER::HasAniso
// SYNTHETIC: LEGOBATMAN 0x0069a1f0 PC_SHADER_MATERIAL_FILTER::HasNoExtraLayer
// SYNTHETIC: LEGOBATMAN 0x0069a200 PC_SHADER_MATERIAL_FILTER::HasGooch
// SYNTHETIC: LEGOBATMAN 0x0069a220 PC_SHADER_MATERIAL_FILTER::HasDiffuseEnv
// SYNTHETIC: LEGOBATMAN 0x0069a240 PC_SHADER_MATERIAL_FILTER::HasDiffuseEnvSpecular
// SYNTHETIC: LEGOBATMAN 0x0069a260 PC_SHADER_MATERIAL_FILTER::HasDiffuseEnvFresnel
// SYNTHETIC: LEGOBATMAN 0x0069a280 PC_SHADER_MATERIAL_FILTER::HasSmoothSpecular
// SYNTHETIC: LEGOBATMAN 0x0069a2a0 PC_SHADER_MATERIAL_FILTER::ModulatesAmbient
// SYNTHETIC: LEGOBATMAN 0x0069a2c0 PC_SHADER_MATERIAL_FILTER::HasNoExtraLighting
// SYNTHETIC: LEGOBATMAN 0x0069a2d0 PC_SHADER_MATERIAL_FILTER::HasSmoothLightmap
// SYNTHETIC: LEGOBATMAN 0x0069a310 PC_SHADER_MATERIAL_FILTER::HasSharpLightmap
// SYNTHETIC: LEGOBATMAN 0x0069a350 PC_SHADER_MATERIAL_FILTER::HasDeferredPath
// SYNTHETIC: LEGOBATMAN 0x0069a360 PC_SHADER_MATERIAL_FILTER::ReceivesShadow
// SYNTHETIC: LEGOBATMAN 0x0069a380 PC_SHADER_MATERIAL_FILTER::HasCarPaint
// SYNTHETIC: LEGOBATMAN 0x0069a3a0 PC_SHADER_MATERIAL_FILTER::HasLego
// SYNTHETIC: LEGOBATMAN 0x0069a3c0 PC_SHADER_MATERIAL_FILTER::HasWater
// SYNTHETIC: LEGOBATMAN 0x0069a3e0 PC_SHADER_MATERIAL_FILTER::HasRefractedGlass
// SYNTHETIC: LEGOBATMAN 0x0069a410 PC_SHADER_MATERIAL_FILTER::HasRefractedGlassSm11
// SYNTHETIC: LEGOBATMAN 0x0069a440 PC_SHADER_MATERIAL_FILTER::FlipsParallax
// SYNTHETIC: LEGOBATMAN 0x0069a460 PC_SHADER_MATERIAL_FILTER::HasWind
// SYNTHETIC: LEGOBATMAN 0x0069a470 PC_SHADER_MATERIAL_FILTER::IsVariantOrLayerFlag12
// SYNTHETIC: LEGOBATMAN 0x0069a4a0 PC_SHADER_MATERIAL_FILTER::HasFractal
// SYNTHETIC: LEGOBATMAN 0x0069a4c0 PC_SHADER_MATERIAL_FILTER::HasFractalBump
// SYNTHETIC: LEGOBATMAN 0x0069a4e0 PC_SHADER_MATERIAL_FILTER::HasPlantWind
// SYNTHETIC: LEGOBATMAN 0x0069a4f0 PC_SHADER_MATERIAL_FILTER::HasWindOnly

// Included here so the filter's inline copies are emitted at this point.
#include "shader_filter_light_unk.h"
#include "shader_filter_vertex_unk.h"

// FUNCTION: LEGOBATMAN 0x0069a500
static void FUN_0069a500(char *buf, f32 v) { sprintf(buf, "%f", v); }

// FUNCTION: LEGOBATMAN 0x0069a520
static void FormatFloat2(char *buf, const f32 *v) {
  if (0) {
    // Something in this object calls these and the call is optimised out: the
    // original has a copy of each. Which function it is isn't known.
    ((PC_SHADER_MATERIAL_FILTER *)0)->IsAlphaBlended();
    ((PC_SHADER_MATERIAL_FILTER *)0)->GetTargetCount();
    ((PC_SHADER_MATERIAL_FILTER *)0)->HasAnisoFlip();
    ((PC_SHADER_MATERIAL_FILTER *)0)->HasFresnel();
    ((PC_SHADER_MATERIAL_FILTER *)0)->HasFresnelEdgeAlpha();
    ((PC_SHADER_MATERIAL_FILTER *)0)->HasFresnelFinAlpha();
    ((PC_SHADER_MATERIAL_FILTER *)0)->HasFresnelCentreAlpha();
    ((PC_SHADER_MATERIAL_FILTER *)0)->HasEnvmapCube();
    ((PC_SHADER_MATERIAL_FILTER *)0)->HasEnvmapShinemap();
    ((PC_SHADER_MATERIAL_FILTER *)0)->HasShinemap();
    ((PC_SHADER_MATERIAL_FILTER *)0)->HasRefraction();
    ((PC_SHADER_MATERIAL_FILTER *)0)->HasVertexFastBlend();
    ((PC_SHADER_MATERIAL_FILTER *)0)->HasPhong();
    ((PC_SHADER_MATERIAL_FILTER *)0)->HasAniso();
    ((PC_SHADER_MATERIAL_FILTER *)0)->HasNoExtraLayer();
    ((PC_SHADER_MATERIAL_FILTER *)0)->HasGooch();
    ((PC_SHADER_MATERIAL_FILTER *)0)->HasDiffuseEnv();
    ((PC_SHADER_MATERIAL_FILTER *)0)->HasDiffuseEnvSpecular();
    ((PC_SHADER_MATERIAL_FILTER *)0)->HasDiffuseEnvFresnel();
    ((PC_SHADER_MATERIAL_FILTER *)0)->HasSmoothSpecular();
    ((PC_SHADER_MATERIAL_FILTER *)0)->ModulatesAmbient();
    ((PC_SHADER_MATERIAL_FILTER *)0)->HasNoExtraLighting();
    ((PC_SHADER_MATERIAL_FILTER *)0)->HasSmoothLightmap();
    ((PC_SHADER_MATERIAL_FILTER *)0)->HasSharpLightmap();
    ((PC_SHADER_MATERIAL_FILTER *)0)->HasDeferredPath();
    ((PC_SHADER_MATERIAL_FILTER *)0)->ReceivesShadow();
    ((PC_SHADER_MATERIAL_FILTER *)0)->HasCarPaint();
    ((PC_SHADER_MATERIAL_FILTER *)0)->HasLego();
    ((PC_SHADER_MATERIAL_FILTER *)0)->HasWater();
    ((PC_SHADER_MATERIAL_FILTER *)0)->HasRefractedGlass();
    ((PC_SHADER_MATERIAL_FILTER *)0)->HasRefractedGlassSm11();
    ((PC_SHADER_MATERIAL_FILTER *)0)->FlipsParallax();
    ((PC_SHADER_MATERIAL_FILTER *)0)->HasWind();
    ((PC_SHADER_MATERIAL_FILTER *)0)->IsVariantOrLayerFlag12();
    ((PC_SHADER_MATERIAL_FILTER *)0)->HasFractal();
    ((PC_SHADER_MATERIAL_FILTER *)0)->HasFractalBump();
    ((PC_SHADER_MATERIAL_FILTER *)0)->HasPlantWind();
    ((PC_SHADER_MATERIAL_FILTER *)0)->HasWindOnly();
  }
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
  in->addSymbol("_SHADERBUILDER_DEBUG", 0, false);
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
void Unk_0069a950(...) {}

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
