// nu2api/nu3d/unk_00694a00.cpp: compiles and releases the shader objects of
// the PC (0x006942c0..0x00694740).

#include "../nu2api_types.h"
#include "../nucore/common.h"
#include <string.h>

struct D3dxUnknown {
  virtual long __stdcall QueryInterface(const void *iid, void **object);
  virtual u32 __stdcall AddRef();
  virtual u32 __stdcall Release();
};
struct D3dxBuffer : public D3dxUnknown {
  virtual void *__stdcall GetBufferPointer();
};
struct ID3DXConstantTable : public D3dxUnknown {};

struct IDirect3DVertexShader9 : public D3dxUnknown {};
struct IDirect3DPixelShader9 : public D3dxUnknown {};

// FUNCTION: LEGOBATMAN 0x006942c0
static void ReleaseCom(D3dxBuffer **p) {
  if (*p) {
    (*p)->Release();
    *p = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006942e0
static void ReleaseCom(ID3DXConstantTable **p) {
  if (*p) {
    (*p)->Release();
    *p = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00694300
static void ReleaseCom(IDirect3DVertexShader9 **p) {
  if (*p) {
    (*p)->Release();
    *p = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00694320
static void ReleaseCom(IDirect3DPixelShader9 **p) {
  if (*p) {
    (*p)->Release();
    *p = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00694340
void Unk_00694340(void) {}

#include "../numath/nuinline_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00694350
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct numtl_s;

struct PC_SHADER_PARAMETER_LOCAL {
  i16 register_index;
  u16 unknown_02;
  u32 metadata;
  PC_SHADER_PARAMETER_LOCAL *next;
  void SetValuesByType(i32 first_element, i32 count, const f32 *values);
  void SetTransposedMatrixValues(i32 first_element, i32 count,
                                 const f32 *values);
  void SetValues(i32 first_element, i32 count, const f32 *values);
  void SetClassValues(i32 first_element, i32 count, const f32 *values);
  void SetMatrixValues(i32 first_element, i32 count, const f32 *values);
  void FUN_006943b0(i32 first_element, i32 count, const f32 *values);
};

struct ShaderParamTableView {
  char pad0[0x1c];
  PC_SHADER_PARAMETER_LOCAL params[1];
};

// FUNCTION: LEGOBATMAN 0x00694370
void PC_SHADER_PARAMETER_LOCAL::SetValuesByType(i32 first_element, i32 count,
                                                const f32 *values) {
  PC_SHADER_PARAMETER_LOCAL *p = this;
  switch ((i32)(p->metadata << 4) >> 28) {
  case 1:
    p->SetValues(first_element, count, values);
    return;
  case 2:
    p->SetClassValues(first_element, count, values);
    return;
  case 3:
    p->SetMatrixValues(first_element, count, values);
    return;
  case 4:
    return;
  }
}

// FUNCTION: LEGOBATMAN 0x006943b0
void PC_SHADER_PARAMETER_LOCAL::FUN_006943b0(i32 first_element, i32 count,
                                             const f32 *values) {
  switch ((i32)(metadata << 4) >> 28) {
  case 1:
    SetValues(first_element, count, values);
    return;
  case 2:
    SetClassValues(first_element, count, values);
    return;
  case 3:
    SetTransposedMatrixValues(first_element, count, values);
    return;
  case 4:
    return;
  }
}

extern void NudxFw_D3DBeginCriticalSection(void);
extern void NudxFw_D3DEndCriticalSection(void);
void FUN_00696130(void *p);

struct Obj00694660 {
  char pad0[0x5a4];
  IDirect3DVertexShader9 *a;
  IDirect3DPixelShader9 *b;
};

typedef struct nushaderobject_s NUSHADEROBJECT;
struct PCShaderObjectView {
  char pad0[0x5a4];
  IDirect3DVertexShader9 *vertex_shader; // 0x5a4
  IDirect3DPixelShader9 *pixel_shader;   // 0x5a8
};

extern "C" long __stdcall
D3DXCompileShader(const char *source, u32 length, const void *defines,
                  void *include, const char *function_name, const char *profile,
                  u32 flags, D3dxBuffer **shader, D3dxBuffer **errors,
                  ID3DXConstantTable **constants);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);
extern "C" void PCDeviceCreateVertexShader(const unsigned long *function,
                                           IDirect3DVertexShader9 **shader);
extern "C" void PCDeviceCreatePixelShader(const unsigned long *function,
                                          IDirect3DPixelShader9 **shader);
void NuShaderObjectInit(NUSHADEROBJECT *shader, const u32 *key, i32 index,
                        const char *vertex_source, i32 vertex_length,
                        const char *pixel_source, i32 pixel_length,
                        i32 version);
void PCShaderProbeHLSLConstants(NUSHADEROBJECT *shader,
                                ID3DXConstantTable *vertex_constants,
                                ID3DXConstantTable *pixel_constants);
int bgProcIsBgThread(void);
u8 PcGetFlag009d58f8(void);

// FUNCTION: LEGOBATMAN 0x006943f0
void PCShaderObjectInitHLSLPc(NUSHADEROBJECT *shader, const u32 *key, i32 index,
                              const char *vertex_source, i32 vertex_length,
                              const char *pixel_source, i32 pixel_length,
                              i32 version) {
  NuShaderObjectInit(shader, key, index, vertex_source, vertex_length,
                     pixel_source, pixel_length, version);
  D3dxBuffer *vertex_code = NULL;
  D3dxBuffer *pixel_code = NULL;
  D3dxBuffer *errors = NULL;
  ID3DXConstantTable *vertex_constants = NULL;
  ID3DXConstantTable *pixel_constants = NULL;
  const char *vertex_profile;
  const char *pixel_profile;
  u32 flags;
  switch (version) {
  case 1:
    vertex_profile = "vs_1_1";
    pixel_profile = "ps_1_1";
    break;
  case 2:
    vertex_profile = "vs_2_0";
    pixel_profile = "ps_2_0";
    break;
  case 3:
    vertex_profile = "vs_2_a";
    pixel_profile = "ps_2_a";
    break;
  default:
    vertex_profile = "vs_3_0";
    pixel_profile = "ps_3_0";
    break;
  }
  flags = 0x200;
  if (version < 2) {
    flags = 0x10200;
  }
  if (D3DXCompileShader(vertex_source, vertex_length, NULL, NULL,
                        "vertexProgram", vertex_profile, flags, &vertex_code,
                        &errors, &vertex_constants) != 0) {
    ReleaseCom(&vertex_code);
    ReleaseCom(&errors);
    ReleaseCom(&vertex_constants);
    return;
  }
  if (pixel_source != NULL) {
    if (D3DXCompileShader(pixel_source, pixel_length, NULL, NULL,
                          "fragmentProgram", pixel_profile, flags, &pixel_code,
                          &errors, &pixel_constants) != 0) {
      errors->GetBufferPointer();
      ReleaseCom(&vertex_code);
      ReleaseCom(&pixel_code);
      ReleaseCom(&errors);
      ReleaseCom(&pixel_constants);
      return;
    }
  }
  NudxFw_D3DBeginCriticalSection();
  PCDeviceCreateVertexShader(
      (const unsigned long *)vertex_code->GetBufferPointer(),
      &((PCShaderObjectView *)shader)->vertex_shader);
  NudxFw_D3DEndCriticalSection();
  if (pixel_source != NULL) {
    if (bgProcIsBgThread() && PcGetFlag009d58f8()) {
      Sleep(10);
    }
    NudxFw_D3DBeginCriticalSection();
    PCDeviceCreatePixelShader(
        (const unsigned long *)pixel_code->GetBufferPointer(),
        &((PCShaderObjectView *)shader)->pixel_shader);
    NudxFw_D3DEndCriticalSection();
  }
  PCShaderProbeHLSLConstants(shader, vertex_constants, pixel_constants);
  ReleaseCom(&vertex_code);
  ReleaseCom(&pixel_code);
  ReleaseCom(&errors);
  ReleaseCom(&vertex_constants);
  ReleaseCom(&pixel_constants);
}

// FUNCTION: LEGOBATMAN 0x00694660
void FUN_00694660(Obj00694660 *o) {
  NudxFw_D3DBeginCriticalSection();
  ReleaseCom(&o->a);
  ReleaseCom(&o->b);
  NudxFw_D3DEndCriticalSection();
  FUN_00696130(o);
}

// FUNCTION: LEGOBATMAN 0x006946c0
void ShaderParamSetValuesByIndex(ShaderParamTableView *table, i32 index,
                                 i32 first_element, i32 count,
                                 const f32 *values) {
  PC_SHADER_PARAMETER_LOCAL *p = &table->params[index];
  if (p->register_index >= 0) {
    switch ((i32)(p->metadata << 4) >> 28) {
    case 1:
      p->SetValues(first_element, count, values);
      return;
    case 2:
      p->SetClassValues(first_element, count, values);
      return;
    case 3:
      p->SetMatrixValues(first_element, count, values);
      return;
    case 4:
      return;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00694740
void FUN_00694740(ShaderParamTableView *t, i32 index, i32 first_element,
                  i32 count, const f32 *values) {
  PC_SHADER_PARAMETER_LOCAL *p = &t->params[index];
  if (p->register_index >= 0) {
    switch ((i32)(p->metadata << 4) >> 28) {
    case 1:
      p->SetValues(first_element, count, values);
      break;
    case 2:
      p->SetClassValues(first_element, count, values);
      break;
    case 3:
      p->SetTransposedMatrixValues(first_element, count, values);
      break;
    case 4:
      return;
    default:
      break;
    }
  }
}
