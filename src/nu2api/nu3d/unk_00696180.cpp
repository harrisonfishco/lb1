// nu2api/nu3d/unk_00696180.cpp: TU of unknown name, starting at its NuVec4Set
// copy (0x00695c10). It is one object: 0x006964a0 calls the statics 0x00695cf0,
// 0x00695d50 and 0x00695df0 with register arguments. 0x00696220 is a second
// set4 function with the same bytes.

#include "../nucore/nuapi_unk.h"
#include "../nucore/numem.h"
#include "../nucore/nustring.h"

// TCS layout, from saga-pc gamelib/util/CRC16.h
class CRC16 {
public:
  CRC16();
  static u32 hash(const unsigned char *, i32);
  static u32 hashInverse(const unsigned char *, i32);
};

// GLOBAL: LEGOBATMAN 0x00ad3c30
u32 CRC16TablePC[256] = {0};
// Constructed at start-up to fill the table.
// GLOBAL: LEGOBATMAN 0x00ad4030
CRC16 g_unk00ad4030;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/ShaderManagerHLSL.cpp
// FUNCTION: LEGOBATMAN 0x00695a90
CRC16::CRC16() {
  for (i32 i = 0; i < 256; ++i) {
    i32 value = 0;
    u32 input = i << 8;
    for (i32 bit = 0; bit < 8; ++bit) {
      if ((value ^ input) & 0x8000) {
        value = (value << 1) ^ 0x1021;
      } else {
        value <<= 1;
      }
      input <<= 1;
      value &= 0xffff;
    }
    CRC16TablePC[i] = value;
  }
}

// from saga-pc nu2api/CRC16.cpp
// FUNCTION: LEGOBATMAN 0x00695b90
u32 CRC16::hash(const unsigned char *data, i32 length) {
  i32 crc = 0xffff;
  for (i32 i = 0; i < length; ++i) {
    crc = ((crc << 8) ^ CRC16TablePC[((crc >> 8) ^ *data++) & 0xff]) & 0xffff;
  }
  return crc;
}

// from saga-pc nu2api/CRC16.cpp
// FUNCTION: LEGOBATMAN 0x00695bd0
u32 CRC16::hashInverse(const unsigned char *data, i32 length) {
  data += length;
  i32 crc = 0xffff;
  for (i32 i = 0; i < length; ++i) {
    crc = ((crc << 8) ^ CRC16TablePC[((crc >> 8) ^ *--data) & 0xff]) & 0xffff;
  }
  return crc;
}

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"
#include "../numath/nuvec4.h"
#include "nu3d_types.h"
#include "pc/pc_types.h"
#include "shader_builder_unk.h"
#include "shader_parser_unk.h"
#include <string.h>

struct ShaderUniformRecord {
  const char *vertex_name;   // 0x00
  const char *fragment_name; // 0x04
  u32 pad08[2];
  u32 stage_mask;     // 0x10
  i32 register_index; // 0x14
  i32 binding_scope;  // 0x18
  f32 values[16];     // 0x1c
};

// GLOBAL: LEGOBATMAN 0x0099ac20
const char *g_unk0099ac20[22] = {
    "undefined", "float",     "float",       "float2", "float3", "float4",
    "float3x3",  "float4x4",  "half",        "half",   "half2",  "half3",
    "half4",     "half3x3",   "half4x4",     "bool",   "int",    "sampler1D",
    "sampler2D", "sampler3D", "samplerCUBE", "hook"};
// GLOBAL: LEGOBATMAN 0x0099af10
ShaderUniformRecord ShaderUniformRecords[118] = {
    {"ambientColor", "ambientColor", 1, 1, 7, -1, 0, {0.0f}},
    {"vs_sceneAmbientColor", "sceneAmbientColor", 1, 1, 3, 28, 2, {0.0f}},
    {"incandescentGlow", "incandescentGlow", 1, 1, 7, -1, 0, {0.0f}},
    {"vs_lightColor0", "lightColor0", 1, 1, 3, 29, 2, {0.0f}},
    {"vs_lightColor1", "lightColor1", 1, 1, 3, 30, 2, {0.0f}},
    {"vs_lightColor2", "lightColor2", 1, 1, 3, 31, 2, {0.0f}},
    {"vs_lightPosition0", "lightPosition0", 1, 1, 3, 32, 2, {0.0f}},
    {"vs_lightPosition1", "lightPosition1", 1, 1, 3, 33, 2, {0.0f}},
    {"vs_lightPosition2", "lightPosition2", 1, 1, 3, 34, 2, {0.0f}},
    {"bitangentFlip", 0, 1, 1, 1, -1, 0, {0.0f}},
    {0, "surface_params", 1, 1, 6, -1, 0, {0.0f}},
    {0, "surface_params2", 1, 1, 6, -1, 0, {0.0f}},
    {0, "specular_params", 1, 1, 2, -1, 0, {0.0f}},
    {0, "envmap_params", 1, 1, 6, -1, 0, {0.0f}},
    {"vtf_kHeight", 0, 1, 1, 5, -1, 0, {0.0f}},
    {0, "vtf_kNormal", 1, 1, 6, -1, 0, {0.0f}},
    {0, "gooch_params", 1, 1, 2, -1, 0, {0.0f}},
    {"world", 0, 4, 4, 1, 16, 0, {0.0f}},
    {"vs_view", 0, 4, 4, 1, 12, 1, {0.0f}},
    {"viewProj", 0, 4, 4, 1, 0, 2, {0.0f}},
    {"worldViewProj", 0, 4, 4, 1, 20, 0, {0.0f}},
    {"worldView", 0, 4, 4, 1, 24, 0, {0.0f}},
    {"motion", 0, 4, 4, 1, 41, 0, {0.0f}},
    {"waterTable", 0, 32, 1, 1, -1, 0, {0.0f}},
    {"skinMatrix", 0, 32, 4, 1, -1, 0, {0.0f}},
    {"blendShapesCount", 0, 1, 1, 1, 55, 0, {0.0f}},
    {"blendShapes", 0, 16, 1, 1, -1, 0, {0.0f}},
    {"blendShapes[0]", 0, 1, 1, 1, 56, 0, {0.0f}},
    {"blendShapes[1]", 0, 1, 1, 1, 57, 0, {0.0f}},
    {"blendShapes[2]", 0, 1, 1, 1, 58, 0, {0.0f}},
    {"blendShapes[3]", 0, 1, 1, 1, 69, 0, {0.0f}},
    {"blendShapes[4]", 0, 1, 1, 1, 60, 0, {0.0f}},
    {"blendShapes[5]", 0, 1, 1, 1, 61, 0, {0.0f}},
    {"blendShapes[6]", 0, 1, 1, 1, 62, 0, {0.0f}},
    {"blendShapes[7]", 0, 1, 1, 1, 63, 0, {0.0f}},
    {0, "fs_lightParams", 6, 1, 2, 29, 1, {0.0f}},
    {0, "layer0_sampler", 0, 0, 2, -1, 0, {0.0f}},
    {0, "layer1_sampler", 0, 0, 2, -1, 0, {0.0f}},
    {0, "layer2_sampler", 0, 0, 2, -1, 0, {0.0f}},
    {0, "layer3_sampler", 0, 0, 2, -1, 0, {0.0f}},
    {0, "specular_sampler", 0, 0, 2, -1, 0, {0.0f}},
    {0, "specular2_sampler", 0, 0, 2, -1, 0, {0.0f}},
    {0, "surface_sampler", 0, 0, 2, -1, 0, {0.0f}},
    {0, "surface2_sampler", 0, 0, 2, -1, 0, {0.0f}},
    {0, "detailSurface_sampler", 0, 0, 2, -1, 0, {0.0f}},
    {"vertexFetch_sampler", 0, 0, 0, 1, -1, 0, {0.0f}},
    {0, "envmap_samplerCube", 0, 0, 2, -1, 0, {0.0f}},
    {0, "envmap_samplerSphere", 0, 0, 2, -1, 0, {0.0f}},
    {0, "ps2_shinemap_sampler", 0, 0, 2, -1, 0, {0.0f}},
    {0, "vtfNormal_sampler", 0, 0, 2, -1, 0, {0.0f}},
    {0, "fragmentUniforms_sampler", 0, 0, 2, -1, 0, {0.0f}},
    {"layer0_diffuse", "layer0_diffuse", 1, 1, 6, -1, 0, {0.0f}},
    {0, "layer1_diffuse", 1, 1, 6, -1, 0, {0.0f}},
    {0, "layer2_diffuse", 1, 1, 6, -1, 0, {0.0f}},
    {0, "layer3_diffuse", 1, 1, 6, -1, 0, {0.0f}},
    {"kTint", 0, 1, 1, 1, 40, 2, {0.0f}},
    {0, "specular_specular", 1, 1, 6, -1, 0, {0.0f}},
    {0, "specular2_specular", 1, 1, 6, -1, 0, {0.0f}},
    {0, "refraction_color", 1, 1, 6, -1, 0, {0.0f}},
    {0, "refraction_kIndex", 1, 1, 6, -1, 0, {0.0f}},
    {0, "backBuffer_sampler", 0, 0, 2, -1, 0, {0.0f}},
    {"vs_screenSize", "fs_screenSize", 1, 1, 3, 45, 1, {0.0f}},
    {0, "time", 1, 1, 2, 46, 1, {0.0f}},
    {"uvOffset0", 0, 1, 1, 1, -1, 0, {0.0f}},
    {"uvOffset1", 0, 1, 1, 1, -1, 0, {0.0f}},
    {"uvOffset2", 0, 1, 1, 1, -1, 0, {0.0f}},
    {"uvOffset3", 0, 1, 1, 1, -1, 0, {0.0f}},
    {0, "fog_color", 1, 1, 2, 47, 1, {0.0f}},
    {"fog_params", 0, 1, 1, 1, 48, 1, {0.0f}},
    {"vs_projection_params", "fs_projection_params", 1, 1, 3, 49, 1, {0.0f}},
    {"vs_frustum_params", "fs_frustum_params", 1, 1, 3, 50, 1, {0.0f}},
    {0, "lego_params", 1, 1, 2, -1, 0, {0.0f}},
    {"ps2ShineMtx", 0, 4, 4, 1, 35, 1, {0.0f}},
    {"vs_lightingAdjust", "fs_lightingAdjust", 1, 1, 3, 64, 2, {0.0f}},
    {0, "averageLightColor", 1, 1, 2, 0, 2, {0.0f}},
    {0, "averageLightDir", 1, 1, 2, 1, 2, {0.0f}},
    {"lightRotationMtx", 0, 4, 4, 1, 67, 1, {0.0f}},
    {"offsetTable", 0, 8, 1, 1, 71, 0, {0.0f}},
    {"vertexGroupStates", 0, 32, 1, 1, 79, 0, {0.0f}},
    {"fxAttributes", 0, 1, 1, 1, -1, 0, {0.0f}},
    {"dappleLimit", 0, 1, 1, 1, -1, 0, {0.0f}},
    {0, "diffenvmap_samplerCube", 0, 0, 2, -1, 0, {0.0f}},
    {0, "carpaint_params", 1, 1, 2, -1, 0, {0.0f}},
    {0, "carpaint_tints", 4, 1, 2, -1, 0, {0.0f}},
    {"worldParams", 0, 12, 4, 1, 16, 0, {0.0f}},
    {"wind_sampler", 0, 0, 0, 1, -1, 0, {0.0f}},
    {"wind_params", 0, 1, 1, 1, -1, 0, {0.0f}},
    {"worldViewInverseTranspose", 0, 4, 4, 1, 24, 1, {0.0f}},
    {"vs_viewInverseTranspose", 0, 4, 4, 1, 12, 1, {0.0f}},
    {"worldCamPos", 0, 1, 1, 1, 39, 0, {0.0f}},
    {0, "diffenv_params", 1, 1, 2, -1, 0, {0.0f}},
    {0, "fractal_params", 1, 1, 2, -1, 0, {0.0f}},
    {0, "perm_sampler", 0, 0, 2, -1, 0, {0.0f}},
    {0, "permgrad_sampler", 0, 0, 2, -1, 0, {0.0f}},
    {0, "specularDirection", 1, 1, 2, 51, 2, {0.0f}},
    {"lightmapOffset", 0, 1, 1, 1, 52, 2, {0.0f}},
    {0, "texAnimMap_sampler", 0, 0, 2, -1, 0, {0.0f}},
    {0, "texAnimCurves_sampler", 0, 0, 2, -1, 0, {0.0f}},
    {"shadowCastingObject", 0, 1, 1, 1, 111, 0, {0.0f}},
    {0, "dynamicPointLight_Color", 4, 1, 2, 65, 0, {0.0f}},
    {0, "dynamicPointLight_Position", 4, 1, 2, 69, 0, {0.0f}},
    {0, "dynamicPointLightData", 9, 1, 2, 65, 0, {0.0f}},
    {0, "spotLightColor", 1, 1, 2, 74, 0, {0.0f}},
    {0, "spotLightPosRadius", 1, 1, 2, 75, 0, {0.0f}},
    {0, "spotLightFactors", 1, 1, 2, 76, 0, {0.0f}},
    {0, "spotLightData", 7, 1, 2, 74, 0, {0.0f}},
    {0, "envRotation", 4, 4, 2, -1, 0, {0.0f}},
    {"vs_fastBlendWeights", 0, 1, 1, 1, 4, 2, {0.0f}},
    {"vtf_kOffset", 0, 1, 1, 5, -1, 0, {0.0f}},
    {0, "dynamicPointLight_Ambient", 1, 1, 2, 73, 0, {0.0f}},
    {0, "spotLightViewProj", 4, 4, 2, 77, 0, {0.0f}},
    {0, "specLightColor0", 1, 1, 2, 81, 2, {0.0f}},
    {0, "specLightColor1", 1, 1, 2, 82, 2, {0.0f}},
    {0, "specLightColor2", 1, 1, 2, 83, 2, {0.0f}},
    {0, "specLightPosition0", 1, 1, 2, 84, 2, {0.0f}},
    {0, "specLightPosition1", 1, 1, 2, 85, 2, {0.0f}},
    {0, "specLightPosition2", 1, 1, 2, 86, 2, {0.0f}},
    {0, "specLightData", 6, 1, 2, 81, 2, {0.0f}},
};

// FUNCTION: LEGOBATMAN 0x00695c10
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct Unk_00695c30_s {
  u8 unk_00[0x14];
  i32 value; // 0x14
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00695c30
i32 Unk_00695c30_s::Get() { return value >= 0; }

typedef struct nunativetex_s NUNATIVETEX;
struct nunativetex_s {
  u8 pad0[0x7c];
  void *resource; // 0x7c
};
NUNATIVETEX *NuTextureGetDimensions(i32 tex_id);

struct Unk00695c40Obj {
  u8 pad0[0x74];
  i16 tex74; // 0x74
  u8 pad76[0xb8 - 0x76];
  i32 tex[1]; // 0xb8
};

// FUNCTION: LEGOBATMAN 0x00695c40
i32 __fastcall FUN_00695c40(Unk00695c40Obj *obj, u8 layer) {
  if (layer == 0 && obj->tex74 != 0) {
    return (i32)NuTextureGetDimensions(obj->tex74)->resource;
  } else {
    i32 id = obj->tex[layer];
    return id != 0 ? (i32)NuTextureGetDimensions(id)->resource : 0;
  }
}

// TCS layout, from saga-pc nu2api/nu3d/nushaderobject.h
struct PC_SHADER_PARAMETER_LOCAL { // size 0xc
  i16 register_index;              // 0x0
  u16 unknown_02;                  // 0x2

  union { // size 0x4
    u32 metadata;

    struct {             // size 0x4
      u8 register_count; // 0x4
      u8 array_count;    // 0x5
      u8 semantic;       // 0x6
      u8 type_stage;     // 0x7
    };
  }; // 0x4

  PC_SHADER_PARAMETER_LOCAL *next; // 0x8
#ifdef __cplusplus
  void SetScalarValues(i32 first_element, i32 count, const f32 *values);
  void SetVectorValues(i32 first_element, i32 count, const f32 *values);
  void SetMatrixValues(i32 first_element, i32 count, const f32 *values);
  void SetTransposedMatrixValues(i32 first_element, i32 count,
                                 const f32 *values);
  void SetScalar(f32 value);
  void SetVector(const f32 *values);
  void SetVectorElement(i32 index, const f32 *values);
  void SetFloat2(const f32 *values);
  void SetFloat3(const f32 *values);
  void SetValues(i32 first_element, i32 count, const f32 *values);
  void SetValuesByType(i32 first_element, i32 count, const f32 *values);
  i32 GetRegisterIndex();
  PC_SHADER_PARAMETER_LOCAL *GetNext();
  void SetNext(PC_SHADER_PARAMETER_LOCAL *parameter);
  PC_SHADER_PARAMETER_LOCAL *fun_007421b0();
  void SetMatrixValue(i32 first_element, const f32 *values);
  void SetElementValues(i32 index, const f32 *values);
  i32 IsBound();
  void SetClassValues(i32 first_element, i32 count, const f32 *values);
  void SetFirstMatrix(const f32 *values);
#endif
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nushaderobject.cpp
// FUNCTION: LEGOBATMAN 0x00695c70
i32 PC_SHADER_PARAMETER_LOCAL::GetRegisterIndex() { return register_index; }

// TCS layout, from saga-pc nu2api/nu3d/ShaderManager.h (only the fields up
// to 0x18, which is what's written here; full size 0x4d8)
struct nushaderobject_s {
  i32 field0;                                   // 0x00
  i32 field1;                                   // 0x04
  u32 key;                                      // 0x08
  i32 field3;                                   // 0x0c
  PC_SHADER_PARAMETER_LOCAL *active_parameters; // 0x10
  i32 version;                                  // 0x14
  u32 compiled_state;                           // 0x18
};
typedef nushaderobject_s NUSHADEROBJECT;

struct nushaderobjectbase_s; // defined in unk_0069c950.cpp
typedef struct nushaderobjectbase_s NUSHADEROBJECTBASE;
void NuShaderObjectBaseCreate(NUSHADEROBJECTBASE *shader);
void NuShaderObjectBaseInit(NUSHADEROBJECTBASE *shader, const u32 *key,
                            i32 index);

extern "C" PC_SHADER_PARAMETER_LOCAL *
PCShaderAllocateParameter(PC_SHADER_PARAMETER_LOCAL *base, i32 index);

struct D3DX_CONSTANT_DESCRIPTION {
  const char *name;
  i32 register_set;
  u32 register_index;
  u32 register_count;
  i32 class_kind;
  i32 type_kind;
  u32 rows;
  u32 columns;
  u32 elements;
  u32 struct_members;
  u32 bytes;
  const void *default_value;
};

struct ID3DXConstantTable {
  virtual long __stdcall v0();
  virtual long __stdcall v1();
  virtual long __stdcall v2();
  virtual long __stdcall v3();
  virtual long __stdcall v4();
  virtual long __stdcall v5();
  virtual long __stdcall GetConstantDesc(const char *handle,
                                         D3DX_CONSTANT_DESCRIPTION *desc,
                                         u32 *count);
  virtual long __stdcall v7();
  virtual long __stdcall v8();
  virtual const char *__stdcall GetConstantByName(const char *parent,
                                                  const char *name);
};

extern "C" void PCDeviceSetSamplerState(u32 stage, i32 state, u32 value);

struct Unk_00695c80_s {
  u8 unk_00[0x8];
  i32 value; // 0x8
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00695c80
i32 Unk_00695c80_s::Get() { return value; }

struct Unk_00695c90_s {
  u8 unk_00[0x8];
  i32 value; // 0x8
  void Set(i32 v);
};

// FUNCTION: LEGOBATMAN 0x00695c90
void Unk_00695c90_s::Set(i32 v) { value = v; }

struct PCShaderColour : NUVEC4 {
  // FUNCTION: LEGOBATMAN 0x00695ca0
  PCShaderColour() {}
};

// GLOBAL: LEGOBATMAN 0x009d10c4
extern i32 PCDeviceHardwareVertexProcessingPC;

// FUNCTION: LEGOBATMAN 0x00695cb0
i32 Unk_00695cb0(void) { return PCDeviceHardwareVertexProcessingPC; }

struct NuTexMat16;
// GLOBAL: LEGOBATMAN 0x00b109d0
extern NuTexMat16 g_unk00b109d0;

// FUNCTION: LEGOBATMAN 0x00695cc0
u8 *Unk_00695cc0(void) { return ((u8 *)&g_unk00b109d0); }

struct nueffecttex_s;
// GLOBAL: LEGOBATMAN 0x029dcc08
extern nueffecttex_s *g_unk029dcc08;

// FUNCTION: LEGOBATMAN 0x00695cd0
i32 Unk_00695cd0(void) { return (i32)g_unk029dcc08; }

// FUNCTION: LEGOBATMAN 0x00695ce0
void Unk_00695ce0(void) {}

// FUNCTION: LEGOBATMAN 0x00695cf0
static PCShaderColour PCShaderUnpackColour(u32 colour) {
  PCShaderColour result;
  result.x = (f32)(colour & 0xff) / 255.0;
  result.y = (f32)((colour >> 8) & 0xff) / 255.0;
  result.z = (f32)((colour >> 16) & 0xff) / 255.0;
  result.w = (f32)(colour >> 24) / 255.0;
  return result;
}

// FUNCTION: LEGOBATMAN 0x00695d50
static PCShaderColour PCShaderUnpackColour(u32 colour, f32 alpha) {
  PCShaderColour result;
  result.x = (f32)(colour & 0xff) / 255.0;
  result.y = (f32)((colour >> 8) & 0xff) / 255.0;
  result.z = (f32)((colour >> 16) & 0xff) / 255.0;
  result.w = alpha;
  return result;
}

// 0x00695db0 belongs to this object but is defined in unk_006951b0.cpp: with
// its body in this file the compiler inlines it into 0x006964a0.
i32 ClampPositiveF32(f32 x);

// FUNCTION: LEGOBATMAN 0x00695da0
i32 Unk_00695da0(i32 a) { return a; }

// FUNCTION: LEGOBATMAN 0x00695df0
// from saga-pc nu2api/nushaderobject.cpp
static void PCShaderSamplerWrap(i32 u_mode, u32 stage, i32 v_mode) {
  switch (u_mode) {
  case 1:
    PCDeviceSetSamplerState(stage, 1, 3);
    break;
  case 2:
    PCDeviceSetSamplerState(stage, 1, 2);
    break;
  case 3:
    PCDeviceSetSamplerState(stage, 1, 4);
    break;
  default:
    PCDeviceSetSamplerState(stage, 1, 1);
    break;
  }
  switch (v_mode) {
  case 1:
    PCDeviceSetSamplerState(stage, 2, 3);
    break;
  case 2:
    PCDeviceSetSamplerState(stage, 2, 2);
    break;
  case 3:
    PCDeviceSetSamplerState(stage, 2, 4);
    break;
  default:
    PCDeviceSetSamplerState(stage, 2, 1);
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x00695e70
// from saga-pc nu2api/nushaderobject.cpp
static const char *PCShaderFindConstant(ShaderUniformRecord *uniform,
                                        ID3DXConstantTable *table,
                                        const char *name, i32 stage) {
  const char *handle;
  if (name != NULL && table != NULL) {
    handle = table->GetConstantByName(NULL, name);
  } else {
    handle = NULL;
  }
  if (handle != NULL && uniform->register_index >= 0) {
    uniform->stage_mask |= stage;
  }
  return handle;
}

// FUNCTION: LEGOBATMAN 0x00695ea0
void PCShaderProbeHLSLConstants(NUSHADEROBJECT *shader,
                                ID3DXConstantTable *vertex_constants,
                                ID3DXConstantTable *pixel_constants) {
  i32 i;
  shader->active_parameters = NULL;
  for (i = 0; i < 118; ++i) {
    ShaderUniformRecord *uniform = &ShaderUniformRecords[i];
    ID3DXConstantTable *table = vertex_constants;
    const char *handle;
    i32 stage = 1;
    PC_SHADER_PARAMETER_LOCAL *parameter;
    D3DX_CONSTANT_DESCRIPTION description;
    u32 description_count;
    handle = PCShaderFindConstant(uniform, table, uniform->vertex_name, stage);
    if (handle == NULL) {
      table = pixel_constants;
      stage = 2;
      handle =
          PCShaderFindConstant(uniform, table, uniform->fragment_name, stage);
    }
    if (handle == NULL) {
      continue;
    }
    if (PCDeviceHardwareVertexProcessingPC == 4 &&
        uniform->register_index >= 0) {
      continue;
    }
    parameter =
        PCShaderAllocateParameter((PC_SHADER_PARAMETER_LOCAL *)shader, i);
    parameter->metadata =
        (parameter->metadata & 0x0fffffff) | ((u32)stage << 28);
    description_count = 1;
    table->GetConstantDesc(handle, &description, &description_count);
    if (description.type_kind == 3) {
      if (description.class_kind == 0) {
        parameter->metadata = (parameter->metadata & 0xf1ffffff) | 0x01000000;
      } else if (description.class_kind == 1) {
        parameter->metadata = (parameter->metadata & 0xf2ffffff) | 0x02000000;
      } else if (description.class_kind == 3 || description.class_kind == 2) {
        parameter->metadata = (parameter->metadata & 0xf3ffffff) | 0x03000000;
      }
    } else if (description.type_kind == 10 || description.type_kind == 11 ||
               description.type_kind == 12 || description.type_kind == 13 ||
               description.type_kind == 14) {
      parameter->metadata = (parameter->metadata & 0xf4ffffff) | 0x04000000;
    }
    parameter->register_index = (i16)description.register_index;
    parameter->register_count = (u8)description.register_count;
    parameter->array_count = (u8)description.elements;
    if ((uniform->stage_mask & 1) != 0 &&
        (description.type_kind == 10 || description.type_kind == 11 ||
         description.type_kind == 12 || description.type_kind == 13 ||
         description.type_kind == 14)) {
      parameter->register_index = (i16)(description.register_index + 0x101);
    }
    if ((PCDeviceHardwareVertexProcessingPC != 4 &&
         uniform->binding_scope != 0) ||
        uniform->register_index < 0) {
      PC_SHADER_PARAMETER_LOCAL *previous = shader->active_parameters;
      if (previous != NULL &&
          parameter->register_index > previous->register_index) {
        while (previous->next != NULL &&
               previous->next->register_index <= parameter->register_index) {
          previous = previous->next;
        }
        parameter->next = previous->next;
        previous->next = parameter;
      } else {
        parameter->next = previous;
        shader->active_parameters = parameter;
      }
    }
  }
}

// from saga-pc nu2api/nushaderobject.cpp
// FUNCTION: LEGOBATMAN 0x006960e0
void NuShaderObjectCreate(NUSHADEROBJECT *shader) {
  NuShaderObjectBaseCreate((NUSHADEROBJECTBASE *)shader);
  shader->active_parameters = 0;
  shader->compiled_state = 0;
}

// from saga-pc nu2api/nushaderobject.cpp
// FUNCTION: LEGOBATMAN 0x00696100
void NuShaderObjectInit(NUSHADEROBJECT *shader, const u32 *key, i32 index,
                        const char *vertex_source, i32 vertex_length,
                        const char *pixel_source, i32 pixel_length,
                        i32 version) {
  NuShaderObjectBaseInit((NUSHADEROBJECTBASE *)shader, key, index);
  shader->version = version;
}

struct NuShaderObject;
void NuShaderObjectBaseUnInit(NuShaderObject *);

// FUNCTION: LEGOBATMAN 0x00696130
void FUN_00696130(void *shader) {
  NuShaderObjectBaseUnInit((NuShaderObject *)shader);
}

// FUNCTION: LEGOBATMAN 0x00696140
u32 Unk_00696140(void) {
  return (((u32)g_d3dCoreGrab.caps.texture_filter_caps) & 0x400) != 0 ? 3 : 2;
}

// FUNCTION: LEGOBATMAN 0x00696160
u32 Unk_00696160(void) {
  return (((u32)g_d3dCoreGrab.caps.texture_filter_caps) & 0x4000000) != 0 ? 3
                                                                          : 2;
}

// FUNCTION: LEGOBATMAN 0x00696180
static f32 NuSinApprox(i32 angle);

// FUNCTION: LEGOBATMAN 0x00696220
static void NuVec4Set696220(f32 *v, f32 x, f32 y, f32 z, f32 w) {
  v[0] = x;
  v[1] = y;
  v[2] = z;
  v[3] = w;
}

// Takes lo in eax and hi in edx.
// FUNCTION: LEGOBATMAN 0x00696240
static i32 Unk_00696240(i32 value, i32 lo, i32 hi) {
  if (0) {
    // Something in this object calls these and the call is optimised out: the
    // original has a copy of each. Which function it is isn't known.
    NuVec4Set696220(0, 0, 0, 0, 0);
  }
  return value < lo ? lo : value > hi ? hi : value;
}

void SetMatrixValues(i32 first_element, i32 count, const f32 *values);

extern "C" void PCDeviceSetVertexShaderConstantsF(u32 reg, const f32 *data,
                                                  u32 count);
extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data,
                                                 u32 count);

// FUNCTION: LEGOBATMAN 0x00696260
// from saga-pc nu2api/nushaderobject.cpp
void PC_SHADER_PARAMETER_LOCAL::SetScalar(f32 value) {
  if ((metadata & 0xf0000000U) == 0x10000000U) {
    PCDeviceSetVertexShaderConstantsF(register_index, &value, 1);
  } else {
    PCDeviceSetPixelShaderConstantsF(register_index, &value, 1);
  }
}

// FUNCTION: LEGOBATMAN 0x00696290
void PC_SHADER_PARAMETER_LOCAL::SetVector(const f32 *values) {
  if ((metadata & 0xf0000000U) == 0x10000000U) {
    PCDeviceSetVertexShaderConstantsF(register_index, values, 1);
  } else {
    PCDeviceSetPixelShaderConstantsF(register_index, values, 1);
  }
}

// FUNCTION: LEGOBATMAN 0x006962c0
// from saga-pc nu2api/nushaderobject.cpp
void PC_SHADER_PARAMETER_LOCAL::SetVectorElement(i32 index, const f32 *values) {
  if ((metadata & 0xf0000000U) == 0x10000000U) {
    PCDeviceSetVertexShaderConstantsF(register_index + index, values, 1);
  } else {
    PCDeviceSetPixelShaderConstantsF(register_index + index, values, 1);
  }
}

// FUNCTION: LEGOBATMAN 0x00696300
void PC_SHADER_PARAMETER_LOCAL::SetFirstMatrix(const f32 *values) {
  SetMatrixValues(0, 1, values);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nushaderobject.cpp
// FUNCTION: LEGOBATMAN 0x00696320
void PC_SHADER_PARAMETER_LOCAL::SetMatrixValue(i32 first_element,
                                               const f32 *values) {
  SetMatrixValues(first_element, 1, values);
}

struct NuShaderObject {                         // size 0x4d8
  i32 marker;                                   // 0x000
  i32 ref_count;                                // 0x004
  u32 key;                                      // 0x008
  u32 base_state;                               // 0x00c
  PC_SHADER_PARAMETER_LOCAL *active_parameters; // 0x010
  i32 version;                                  // 0x014
  u32 compiled_state;                           // 0x018
  PC_SHADER_PARAMETER_LOCAL parameters[100];    // 0x01c
  struct PC_TEXTURE_RESOURCE *vertex_shader;    // 0x4cc
  struct PC_TEXTURE_RESOURCE *pixel_shader;     // 0x4d0
  u32 stage_flags;                              // 0x4d4
};

void NuShaderObjectBaseDestroy(struct nushaderobjectbase_s *shader);

// FUNCTION: LEGOBATMAN 0x00696340
static void SetSamplerAnisotropy(i32 index, i32 **textures, i16 *stage,
                                 f32 bias) {
  i32 *tex = textures[index];
  i32 value;
  i32 level;
  if (tex) {
    value = *tex;
  } else {
    value = nuapi.unka8;
  }
  if (!(bias < 0.0f) && !((f32)value > 1.0f)) {
    level = nuapi.unka8;
  } else {
    level = nuapi.unka4;
  }
  PCDeviceSetSamplerState(
      *stage, 10,
      Unk_00696240(level, 1, (i32)g_d3dCoreGrab.caps.max_anisotropy));
}

// from saga-pc nu2api/nushaderobject.cpp
// FUNCTION: LEGOBATMAN 0x006963c0
void NuShaderObjectDestroy(NuShaderObject *shader) {
  NuShaderObjectBaseUnInit(shader);
  NuShaderObjectBaseDestroy((struct nushaderobjectbase_s *)shader);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nushaderobject.cpp
// FUNCTION: LEGOBATMAN 0x006963e0
void PC_SHADER_PARAMETER_LOCAL::SetElementValues(i32 index, const f32 *values) {
  switch ((i32)(metadata << 4) >> 28) {
  case 1:
    SetValuesByType(index, 1, values);
    break;
  case 2:
    SetVectorElement(index, values);
    break;
  case 3:
    SetMatrixValues(index, 1, values);
    break;
  case 4:
    return;
  }
}

extern "C" void ShaderLexicalClassesInit(void);
struct ShaderLexicalClassesHolder {
  ShaderLexicalClassesHolder();
};

// FUNCTION: LEGOBATMAN 0x00696440
void PC_SHADER_PARAMETER_LOCAL::SetFloat2(const f32 *values) {
  if ((metadata & 0xf0000000U) == 0x10000000U) {
    PCDeviceSetVertexShaderConstantsF(register_index, values, 1);
  } else {
    PCDeviceSetPixelShaderConstantsF(register_index, values, 1);
  }
}

// FUNCTION: LEGOBATMAN 0x00696470
void PC_SHADER_PARAMETER_LOCAL::SetFloat3(const f32 *values) {
  if ((metadata & 0xf0000000U) == 0x10000000U) {
    PCDeviceSetVertexShaderConstantsF(register_index, values, 1);
  } else {
    PCDeviceSetPixelShaderConstantsF(register_index, values, 1);
  }
}

// Shader part of the material, only the fields the constants come from (names
// after saga-pc's NUSHADERMTLDESC; parameter_* carry the offset).
struct Unk006964a0Desc {
  u32 flags;             // 0x0
  i32 tex[4];            // 0x4
  u32 layer_colours[4];  // 0x14
  f32 layer_alphas[4];   // 0x24
  i32 lightmap_tids[2];  // 0x34
  f32 texture_lerp;      // 0x3c
  u32 reflection_colour; // 0x40
  u8 pad44[3];
  u8 flip_sign;           // 0x47
  i32 specular_map_tid;   // 0x48
  i32 normal_map_tid;     // 0x4c
  i32 envmap_cubic_tid;   // 0x50
  i32 shine_map_tid;      // 0x54
  i32 vtf_height_map_tid; // 0x58
  i32 vtf_normal_map_tid; // 0x5c
  f32 parameter_060;      // 0x60
  f32 parameter_064;      // 0x64
  u32 diffuse_colour;     // 0x68
  u32 specular_colour;    // 0x6c
  u32 tint_colour;        // 0x70
  u32 shadow_colour;      // 0x74
  f32 parameter_078;      // 0x78
  f32 parameter_07c;      // 0x7c
  f32 parameter_080;      // 0x80
  f32 parameter_084;      // 0x84
  f32 shininess;          // 0x88
  f32 parameter_08c;      // 0x8c
  f32 parameter_090;      // 0x90
  f32 parameter_094;      // 0x94
  f32 parameter_098;      // 0x98
  f32 parameter_09c;      // 0x9c
  f32 parameter_0a0;      // 0xa0
  f32 parameter_0a4;      // 0xa4
  u8 pada8[0xb0 - 0xa8];
  i32 *anisotropy[10];  // 0xb0
  f32 texture_bias[10]; // 0xd8
  f32 parameter_100;    // 0x100
  f32 parameter_104;    // 0x104
  f32 parameter_108;    // 0x108
  u8 pad10c[0x11c - 0x10c];
  f32 animation_offsets[4][2]; // 0x11c
  u8 pad13c[0x194 - 0x13c];
  f32 parameter_194;      // 0x194
  i32 clamp_map_tid;      // 0x198
  u32 palette_colours[4]; // 0x19c
  f32 parameter_1ac;      // 0x1ac
  f32 parameter_1b0;      // 0x1b0
  u8 pad1b4[4];
  u32 layer_flags; // 0x1b8
  u8 pad1bc[4];
  f32 parameter_1c0;       // 0x1c0
  f32 parameter_1c4;       // 0x1c4
  f32 parameter_1c8;       // 0x1c8
  f32 parameter_1cc;       // 0x1cc
  f32 parameter_1d0;       // 0x1d0
  f32 parameter_1d4;       // 0x1d4
  f32 rotation[3];         // 0x1d8
  i32 extra_texture;       // 0x1e4
  i32 environment_texture; // 0x1e8
  f32 parameter_1ec;       // 0x1ec
  f32 parameter_1f0;       // 0x1f0
  f32 parameter_1f4;       // 0x1f4
  f32 parameter_1f8;       // 0x1f8
  f32 parameter_1fc;       // 0x1fc
  f32 parameter_200;       // 0x200
};

struct Unk006f6410Obj {
  u8 pad0[0x40];
  u32 attribs; // 0x40
  u8 pad44[0x60 - 0x44];
  f32 transform_scale; // 0x60
  f32 effect_scale;    // 0x64
  f32 effect_factor;   // 0x68
  u8 pad6c[0x74 - 0x6c];
  i16 tex74; // 0x74
  u8 pad76[0xb4 - 0x76];
  Unk006964a0Desc shader; // 0xb4
};

struct NuAngVecUnk {
  i32 x, y, z;
};
void NuMtxSetRotateXYZUnk2(numtx_s *m, NuAngVecUnk *a);

struct NUWIND {
  u8 pad0[0x4c];
  f32 f4c; // 0x4c
  u8 pad50[4];
  f32 f54; // 0x54
  u8 pad58[4];
  f32 f5c; // 0x5c
  f32 f60; // 0x60
  u8 pad64[4];
  f32 f68; // 0x68
};

struct ShaderParamTableView;
struct Unk0069cb00Material;
struct PCEffectTexView;
void FUN_0069cb00(ShaderParamTableView *shader, Unk0069cb00Material *material);
void FUN_006ea520(i32 v);
void PCGraphicsBindEffectTexture(PCEffectTexView *texture, u32 stage);
extern "C" void PCDeviceSetTexture(u32 stage, void *texture);
f32 NuVec4Unk00969f00(void);
// GLOBAL: LEGOBATMAN 0x029f3f7c
extern f32 g_unk029f3f7c;
struct IDirect3DBaseTexture9;
struct IDirect3DTexture9;
// GLOBAL: LEGOBATMAN 0x029dcbbc
extern IDirect3DBaseTexture9 *g_LegoEnvTexture;
// GLOBAL: LEGOBATMAN 0x029dcbc0
extern IDirect3DBaseTexture9 *g_PhongEnvTexture;
// GLOBAL: LEGOBATMAN 0x00b0988c
extern IDirect3DTexture9 *g_permTexture2d;
// GLOBAL: LEGOBATMAN 0x02996568
extern IDirect3DTexture9 *g_permGradTexture;

// D3DSAMP_MIPMAPLODBIAS, with the global offset added.
#define SetSamplerLodBias(parameter, texture_bias)                             \
  {                                                                            \
    PC_SHADER_PARAMETER_LOCAL *parameter_v = (parameter);                      \
    f32 texture_bias_v = (texture_bias);                                       \
    f32 bias = texture_bias_v + g_unk029f3f7c;                                 \
    PCDeviceSetSamplerState(parameter_v->register_index, 8,                    \
                            ClampPositiveF32(bias));                           \
  }

// Sends the material's values to every shader constant and sampler the shader
// uses. Case numbers are the shader uniform semantics.
// from saga-pc nu2api/nushaderobject.cpp (_PCShaderSetMaterialParameters)
// FUNCTION: LEGOBATMAN 0x006964a0
void FUN_006964a0(char *p, Unk006f6410Obj *material) {
  NuShaderObject *shader = (NuShaderObject *)p;
  Unk006964a0Desc *desc = &material->shader;
  PC_SHADER_PARAMETER_LOCAL *parameter = shader->active_parameters;
  NUVEC4 wind_vector;
  while (parameter != NULL) {
    i32 semantic = (i8)parameter->semantic;
    switch (semantic) {
    // ambient color
    case 0: {
      PCShaderColour colour = PCShaderUnpackColour(desc->diffuse_colour);
      parameter->SetVector(&colour.x);
      break;
    }
    // incandescent glow
    case 2: {
      PCShaderColour colour = PCShaderUnpackColour(desc->specular_colour);
      colour.w = desc->parameter_100;
      parameter->SetVector(&colour.x);
      break;
    }
    // bitangent flip
    case 9: {
      f32 sign = desc->flip_sign == 0 ? 1.0f : -1.0f;
      parameter->SetScalar(sign);
      break;
    }
    // normal height factor
    case 15: {
      parameter->SetScalar(desc->parameter_064);
      break;
    }
    // gooch
    case 16: {
      NUVEC4 v;
      v.x = desc->parameter_104;
      v.y = desc->parameter_108;
      v.z = desc->parameter_1fc;
      v.w = 0.0f;
      parameter->SetVector(&v.x);
      break;
    }
    // car paint
    case 82: {
      NUVEC4 v;
      v.x = desc->parameter_1ac;
      v.y = desc->parameter_1b0;
      v.z = 0.0f;
      v.w = 0.0f;
      parameter->SetVector(&v.x);
      break;
    }
    // car paint tints
    case 83: {
      PCShaderColour palette[4];
      for (i32 i = 0; i < 4; i++) {
        palette[i] = PCShaderUnpackColour(desc->palette_colours[i]);
      }
      if ((parameter->metadata & 0xf0000000U) == 0x10000000U) {
        PCDeviceSetVertexShaderConstantsF(parameter->register_index,
                                          &palette[0].x, 4);
      } else {
        PCDeviceSetPixelShaderConstantsF(parameter->register_index,
                                         &palette[0].x, 4);
      }
      break;
    }
    // surface
    case 10: {
      NUVEC4 v;
      v.x = desc->parameter_080;
      v.y = desc->texture_lerp * (desc->parameter_084 * (f64)0.035f);
      v.z = desc->parameter_084 * (f64)0.035f * desc->parameter_080;
      v.w = desc->parameter_098 - 1.0;
      parameter->SetVector(&v.x);
      break;
    }
    // surface 2
    case 11: {
      NUVEC4 v;
      v.x = desc->texture_lerp;
      v.y = desc->parameter_1d4 / desc->parameter_1c0;
      v.z = desc->parameter_1c8;
      v.w = 0.0f;
      parameter->SetVector(&v.x);
      break;
    }
    // edge light
    case 90: {
      NUVEC4 v;
      v.x = desc->parameter_1ec;
      v.y = desc->parameter_1f0;
      v.z = desc->parameter_1f4;
      v.w = desc->parameter_1f8;
      parameter->SetVector(&v.x);
      break;
    }
    // fractal
    case 91: {
      NUVEC4 v;
      v.x = (f64)0.1f * desc->parameter_1c0;
      v.y = desc->parameter_1cc;
      v.z = desc->parameter_1d0;
      v.w = desc->parameter_1c4;
      parameter->SetVector(&v.x);
      break;
    }
    // texture animation map
    case 96: {
      i32 id = desc->extra_texture;
      void *texture;
      if (id != 0) {
        texture = NuTextureGetDimensions(id)->resource;
      } else {
        texture = NULL;
      }
      PCDeviceSetTexture(parameter->register_index, texture);
      PCDeviceSetSamplerState(parameter->register_index, 1, 1);
      PCDeviceSetSamplerState(parameter->register_index, 2, 1);
      PCDeviceSetSamplerState(parameter->register_index, 5, 1);
      PCDeviceSetSamplerState(parameter->register_index, 6, 1);
      PCDeviceSetSamplerState(parameter->register_index, 7, 0);
      break;
    }
    // texture animation curves
    case 97: {
      i32 id = desc->environment_texture;
      void *texture;
      if (id != 0) {
        texture = NuTextureGetDimensions(id)->resource;
      } else {
        texture = NULL;
      }
      PCDeviceSetTexture(parameter->register_index, texture);
      PCDeviceSetSamplerState(parameter->register_index, 1, 3);
      PCDeviceSetSamplerState(parameter->register_index, 2, 3);
      PCDeviceSetSamplerState(parameter->register_index, 5, 1);
      PCDeviceSetSamplerState(parameter->register_index, 6, 1);
      PCDeviceSetSamplerState(parameter->register_index, 7, 0);
      break;
    }
    // height factor
    case 14: {
      parameter->SetScalar(desc->parameter_060);
      break;
    }
    // unknown
    case 108: {
      parameter->SetScalar(desc->parameter_200);
      break;
    }
    // specular
    case 12: {
      NUVEC4 v;
      v.x = NuVec4Unk00969f00() * desc->parameter_07c;
      v.y = desc->parameter_078;
      v.z = desc->parameter_090;
      v.w = desc->parameter_094;
      parameter->SetVector(&v.x);
      break;
    }
    // environment map
    case 13: {
      if (desc->layer_flags & 0x8000) {
        NUVEC4 v;
        v.x = desc->parameter_08c;
        v.y = desc->shininess * (f64)1.33f;
        v.z = desc->parameter_194;
        v.w = 0.0f;
        parameter->SetVector(&v.x);
      } else {
        NUVEC4 v;
        v.x = desc->parameter_08c;
        v.y = desc->shininess;
        v.z = desc->parameter_194;
        v.w = 0.0f;
        parameter->SetVector(&v.x);
      }
      break;
    }
    // effect attributes
    case 79: {
      if ((desc->layer_flags & 0x8000) && material->transform_scale == 0.0f) {
        NUVEC4 v;
        v.x = 1.0f;
        v.y = material->effect_scale;
        v.z = material->effect_factor;
        v.w =
            (material->effect_scale * (f64)material->effect_factor) * (f64)0.2f;
        parameter->SetVector(&v.x);
      } else {
        NUVEC4 v;
        v.x = material->transform_scale;
        v.y = material->effect_scale;
        v.z = material->effect_factor;
        v.w =
            (material->effect_scale * (f64)material->effect_factor) * (f64)0.2f;
        parameter->SetVector(&v.x);
      }
      break;
    }
    // rotation
    case 106: {
      if (desc->rotation[0] == 0.0f && desc->rotation[1] == 0.0f &&
          desc->rotation[2] == 0.0f) {
        parameter->SetMatrixValues(0, 1, (f32 *)((u8 *)&g_unk00b109d0));
      } else {
        NuAngVecUnk angles;
        NUMTX rotation;
        NUMTX result;
        angles.x = (i32)(desc->rotation[0] * 182.04444885253906);
        angles.y = (i32)(desc->rotation[1] * 182.04444885253906);
        angles.z = (i32)(desc->rotation[2] * 182.04444885253906);
        NuMtxSetRotateXYZUnk2(&rotation, &angles);
        NuMtxMulH(&result, &rotation, (NUMTX *)((u8 *)&g_unk00b109d0));
        parameter->SetMatrixValues(0, 1, (f32 *)&result);
      }
      break;
    }
    // water table
    case 23: {
      FUN_0069cb00((ShaderParamTableView *)p, (Unk0069cb00Material *)material);
      break;
    }
    // layer 0 sampler
    case 36: {
      PCDeviceSetTexture(parameter->register_index,
                         (void *)FUN_00695c40((Unk00695c40Obj *)material, 0));
      PCShaderSamplerWrap((material->attribs >> 8) & 3,
                          parameter->register_index,
                          (material->attribs >> 10) & 3);
      u32 min_filter;
      if (((u32)g_d3dCoreGrab.caps.texture_filter_caps) & 0x400) {
        min_filter = 3;
      } else {
        min_filter = 2;
      }
      PCDeviceSetSamplerState(parameter->register_index, 6, min_filter);
      u32 mag_filter;
      if (((u32)g_d3dCoreGrab.caps.texture_filter_caps) & 0x4000000) {
        mag_filter = 3;
      } else {
        mag_filter = 2;
      }
      PCDeviceSetSamplerState(parameter->register_index, 5, mag_filter);
      PCDeviceSetSamplerState(parameter->register_index, 7, 2);
      SetSamplerLodBias(parameter, desc->texture_bias[0]);
      SetSamplerAnisotropy(0, desc->anisotropy, &parameter->register_index,
                           desc->texture_bias[0]);
      break;
    }
    // layer 1 sampler
    case 37: {
      PCDeviceSetTexture(parameter->register_index,
                         (void *)FUN_00695c40((Unk00695c40Obj *)material, 1));
      PCShaderSamplerWrap((material->attribs >> 8) & 3,
                          parameter->register_index,
                          (material->attribs >> 10) & 3);
      u32 min_filter;
      if (((u32)g_d3dCoreGrab.caps.texture_filter_caps) & 0x400) {
        min_filter = 3;
      } else {
        min_filter = 2;
      }
      PCDeviceSetSamplerState(parameter->register_index, 6, min_filter);
      u32 mag_filter;
      if (((u32)g_d3dCoreGrab.caps.texture_filter_caps) & 0x4000000) {
        mag_filter = 3;
      } else {
        mag_filter = 2;
      }
      PCDeviceSetSamplerState(parameter->register_index, 5, mag_filter);
      PCDeviceSetSamplerState(parameter->register_index, 7, 2);
      SetSamplerLodBias(parameter, desc->texture_bias[1]);
      SetSamplerAnisotropy(1, desc->anisotropy, &parameter->register_index,
                           desc->texture_bias[1]);
      break;
    }
    // layer 2 sampler
    case 38: {
      PCDeviceSetTexture(parameter->register_index,
                         (void *)FUN_00695c40((Unk00695c40Obj *)material, 2));
      PCShaderSamplerWrap((material->attribs >> 8) & 3,
                          parameter->register_index,
                          (material->attribs >> 10) & 3);
      u32 min_filter;
      if (((u32)g_d3dCoreGrab.caps.texture_filter_caps) & 0x400) {
        min_filter = 3;
      } else {
        min_filter = 2;
      }
      PCDeviceSetSamplerState(parameter->register_index, 6, min_filter);
      u32 mag_filter;
      if (((u32)g_d3dCoreGrab.caps.texture_filter_caps) & 0x4000000) {
        mag_filter = 3;
      } else {
        mag_filter = 2;
      }
      PCDeviceSetSamplerState(parameter->register_index, 5, mag_filter);
      PCDeviceSetSamplerState(parameter->register_index, 7, 2);
      SetSamplerLodBias(parameter, desc->texture_bias[2]);
      SetSamplerAnisotropy(2, desc->anisotropy, &parameter->register_index,
                           desc->texture_bias[2]);
      break;
    }
    // layer 3 sampler
    case 39: {
      PCDeviceSetTexture(parameter->register_index,
                         (void *)FUN_00695c40((Unk00695c40Obj *)material, 3));
      PCShaderSamplerWrap((material->attribs >> 8) & 3,
                          parameter->register_index,
                          (material->attribs >> 10) & 3);
      u32 min_filter;
      if (((u32)g_d3dCoreGrab.caps.texture_filter_caps) & 0x400) {
        min_filter = 3;
      } else {
        min_filter = 2;
      }
      PCDeviceSetSamplerState(parameter->register_index, 6, min_filter);
      u32 mag_filter;
      if (((u32)g_d3dCoreGrab.caps.texture_filter_caps) & 0x4000000) {
        mag_filter = 3;
      } else {
        mag_filter = 2;
      }
      PCDeviceSetSamplerState(parameter->register_index, 5, mag_filter);
      PCDeviceSetSamplerState(parameter->register_index, 7, 2);
      SetSamplerLodBias(parameter, desc->texture_bias[3]);
      SetSamplerAnisotropy(3, desc->anisotropy, &parameter->register_index,
                           desc->texture_bias[3]);
      break;
    }
    // specular sampler
    case 40: {
      i32 id = desc->specular_map_tid;
      void *texture;
      if (id != 0) {
        texture = NuTextureGetDimensions(id)->resource;
      } else {
        texture = NULL;
      }
      PCDeviceSetTexture(parameter->register_index, texture);
      PCDeviceSetSamplerState(parameter->register_index, 1, 1);
      PCDeviceSetSamplerState(parameter->register_index, 2, 1);
      PCDeviceSetSamplerState(parameter->register_index, 5, 2);
      PCDeviceSetSamplerState(parameter->register_index, 6, 2);
      PCDeviceSetSamplerState(parameter->register_index, 7, 2);
      SetSamplerLodBias(parameter, desc->texture_bias[4]);
      SetSamplerAnisotropy(4, desc->anisotropy, &parameter->register_index,
                           desc->texture_bias[4]);
      break;
    }
    // specular 2 sampler
    case 41: {
      i32 id = desc->lightmap_tids[0];
      void *texture;
      if (id != 0) {
        texture = NuTextureGetDimensions(id)->resource;
      } else {
        texture = NULL;
      }
      PCDeviceSetTexture(parameter->register_index, texture);
      PCDeviceSetSamplerState(parameter->register_index, 1, 1);
      PCDeviceSetSamplerState(parameter->register_index, 2, 1);
      PCDeviceSetSamplerState(parameter->register_index, 5, 2);
      PCDeviceSetSamplerState(parameter->register_index, 6, 2);
      PCDeviceSetSamplerState(parameter->register_index, 7, 2);
      SetSamplerLodBias(parameter, desc->texture_bias[9]);
      SetSamplerAnisotropy(9, desc->anisotropy, &parameter->register_index,
                           desc->texture_bias[9]);
      break;
    }
    // surface sampler
    case 42: {
      i32 id = desc->normal_map_tid;
      void *texture;
      if (id != 0) {
        texture = NuTextureGetDimensions(id)->resource;
      } else {
        texture = NULL;
      }
      PCDeviceSetTexture(parameter->register_index, texture);
      PCDeviceSetSamplerState(parameter->register_index, 1, 1);
      PCDeviceSetSamplerState(parameter->register_index, 2, 1);
      PCDeviceSetSamplerState(parameter->register_index, 6, 3);
      PCDeviceSetSamplerState(parameter->register_index, 5, 2);
      PCDeviceSetSamplerState(parameter->register_index, 7, 2);
      SetSamplerLodBias(parameter, desc->texture_bias[5]);
      SetSamplerAnisotropy(5, desc->anisotropy, &parameter->register_index,
                           desc->texture_bias[5]);
      break;
    }
    // surface 2 sampler
    case 43: {
      i32 id = desc->lightmap_tids[1];
      void *texture;
      if (id != 0) {
        texture = NuTextureGetDimensions(id)->resource;
      } else {
        texture = NULL;
      }
      PCDeviceSetTexture(parameter->register_index, texture);
      PCDeviceSetSamplerState(parameter->register_index, 1, 1);
      PCDeviceSetSamplerState(parameter->register_index, 2, 1);
      PCDeviceSetSamplerState(parameter->register_index, 6, 3);
      PCDeviceSetSamplerState(parameter->register_index, 5, 2);
      PCDeviceSetSamplerState(parameter->register_index, 7, 2);
      SetSamplerLodBias(parameter, desc->texture_bias[8]);
      SetSamplerAnisotropy(8, desc->anisotropy, &parameter->register_index,
                           desc->texture_bias[8]);
      break;
    }
    // vertex fetch sampler
    case 45: {
      i32 id = desc->vtf_height_map_tid;
      void *texture;
      if (id != 0) {
        texture = NuTextureGetDimensions(id)->resource;
      } else {
        texture = NULL;
      }
      PCDeviceSetTexture(parameter->register_index, texture);
      PCDeviceSetSamplerState(parameter->register_index, 1, 1);
      PCDeviceSetSamplerState(parameter->register_index, 2, 1);
      PCDeviceSetSamplerState(parameter->register_index, 5, 1);
      PCDeviceSetSamplerState(parameter->register_index, 6, 1);
      PCDeviceSetSamplerState(parameter->register_index, 7, 0);
      break;
    }
    // permutation sampler
    case 92: {
      if (g_permTexture2d != NULL) {
        PCDeviceSetTexture(parameter->register_index, g_permTexture2d);
        PCDeviceSetSamplerState(parameter->register_index, 1, 1);
        PCDeviceSetSamplerState(parameter->register_index, 2, 1);
        PCDeviceSetSamplerState(parameter->register_index, 5, 1);
        PCDeviceSetSamplerState(parameter->register_index, 6, 1);
        PCDeviceSetSamplerState(parameter->register_index, 7, 0);
      }
      break;
    }
    // permutation gradient sampler
    case 93: {
      if (g_permGradTexture != NULL) {
        PCDeviceSetTexture(parameter->register_index, g_permGradTexture);
        PCDeviceSetSamplerState(parameter->register_index, 1, 1);
        PCDeviceSetSamplerState(parameter->register_index, 2, 3);
        PCDeviceSetSamplerState(parameter->register_index, 5, 1);
        PCDeviceSetSamplerState(parameter->register_index, 6, 1);
        PCDeviceSetSamplerState(parameter->register_index, 7, 0);
      }
      break;
    }
    // vertex fetch normal sampler
    case 49: {
      i32 id = desc->vtf_normal_map_tid;
      void *texture;
      if (id != 0) {
        texture = NuTextureGetDimensions(id)->resource;
      } else {
        texture = NULL;
      }
      PCDeviceSetTexture(parameter->register_index, texture);
      PCDeviceSetSamplerState(parameter->register_index, 1, 1);
      PCDeviceSetSamplerState(parameter->register_index, 2, 1);
      SetSamplerLodBias(parameter, desc->texture_bias[7]);
      break;
    }
    // diffuse environment cube sampler
    case 81: {
      i32 id = desc->clamp_map_tid;
      void *texture;
      if (id != 0) {
        texture = NuTextureGetDimensions(id)->resource;
      } else {
        texture = NULL;
      }
      PCDeviceSetTexture(parameter->register_index, texture);
      PCDeviceSetSamplerState(parameter->register_index, 1, 3);
      PCDeviceSetSamplerState(parameter->register_index, 2, 3);
      PCDeviceSetSamplerState(parameter->register_index, 3, 3);
      PCDeviceSetSamplerState(parameter->register_index, 5, 2);
      PCDeviceSetSamplerState(parameter->register_index, 6, 2);
      PCDeviceSetSamplerState(parameter->register_index, 7, 0);
      break;
    }
    // environment cube sampler
    case 46: {
      void *texture;
      if (PCDeviceHardwareVertexProcessingPC == 1 &&
          ((desc->flags & 8) != 0 || (desc->flags & 0x50000) != 0)) {
        texture = g_PhongEnvTexture;
      } else if (PCDeviceHardwareVertexProcessingPC != 1 &&
                 (desc->flags & 0x50000) != 0) {
        texture = g_LegoEnvTexture;
      } else {
        texture = desc->envmap_cubic_tid > 0
                      ? NuTextureGetDimensions(desc->envmap_cubic_tid)->resource
                      : NULL;
      }
      PCDeviceSetTexture(parameter->register_index, texture);
      PCDeviceSetSamplerState(parameter->register_index, 1, 3);
      PCDeviceSetSamplerState(parameter->register_index, 2, 3);
      PCDeviceSetSamplerState(parameter->register_index, 3, 3);
      PCDeviceSetSamplerState(parameter->register_index, 5, 2);
      PCDeviceSetSamplerState(parameter->register_index, 6, 2);
      PCDeviceSetSamplerState(parameter->register_index, 7, 0);
      break;
    }
    // shine map sampler
    case 48: {
      i32 id = desc->shine_map_tid;
      void *texture;
      if (id != 0) {
        texture = NuTextureGetDimensions(id)->resource;
      } else {
        texture = NULL;
      }
      PCDeviceSetTexture(parameter->register_index, texture);
      PCDeviceSetSamplerState(parameter->register_index, 1, 3);
      PCDeviceSetSamplerState(parameter->register_index, 2, 3);
      PCDeviceSetSamplerState(parameter->register_index, 5, 2);
      PCDeviceSetSamplerState(parameter->register_index, 6, 2);
      PCDeviceSetSamplerState(parameter->register_index, 7, 2);
      break;
    }
    // layer 0 diffuse
    case 51: {
      PCShaderColour colour =
          PCShaderUnpackColour(desc->layer_colours[0], desc->layer_alphas[0]);
      parameter->SetVector(&colour.x);
      break;
    }
    // layer 1 diffuse
    case 52: {
      PCShaderColour colour =
          PCShaderUnpackColour(desc->layer_colours[1], desc->layer_alphas[1]);
      parameter->SetVector(&colour.x);
      break;
    }
    // layer 2 diffuse
    case 53: {
      PCShaderColour colour =
          PCShaderUnpackColour(desc->layer_colours[2], desc->layer_alphas[2]);
      parameter->SetVector(&colour.x);
      break;
    }
    // layer 3 diffuse
    case 54: {
      PCShaderColour colour =
          PCShaderUnpackColour(desc->layer_colours[3], desc->layer_alphas[3]);
      parameter->SetVector(&colour.x);
      break;
    }
    // specular colour
    case 56: {
      PCShaderColour colour = PCShaderUnpackColour(desc->shadow_colour);
      parameter->SetVector(&colour.x);
      break;
    }
    // specular 2 colour
    case 57: {
      PCShaderColour colour = PCShaderUnpackColour(desc->reflection_colour);
      parameter->SetVector(&colour.x);
      break;
    }
    // refraction colour
    case 58: {
      PCShaderColour colour = PCShaderUnpackColour(desc->tint_colour);
      colour.w = desc->parameter_0a4;
      parameter->SetVector(&colour.x);
      break;
    }
    // refraction index
    case 59: {
      f32 value = (desc->parameter_09c - 1.0) * (f64)0.1f;
      parameter->SetScalar(value);
      break;
    }
    // back buffer sampler
    case 60: {
      FUN_006ea520(nuapi.frame_count);
      PCGraphicsBindEffectTexture((PCEffectTexView *)g_unk029dcc08,
                                  parameter->register_index);
      PCDeviceSetSamplerState(parameter->register_index, 1, 3);
      PCDeviceSetSamplerState(parameter->register_index, 2, 3);
      PCDeviceSetSamplerState(parameter->register_index, 7, 0);
      PCDeviceSetSamplerState(parameter->register_index, 5, 2);
      PCDeviceSetSamplerState(parameter->register_index, 6, 2);
      break;
    }
    // uv offset 0
    case 63: {
      parameter->SetFloat2(desc->animation_offsets[0]);
      break;
    }
    // uv offset 1
    case 64: {
      parameter->SetFloat2(desc->animation_offsets[1]);
      break;
    }
    // uv offset 2
    case 65: {
      parameter->SetFloat2(desc->animation_offsets[2]);
      break;
    }
    // uv offset 3
    case 66: {
      parameter->SetFloat2(desc->animation_offsets[3]);
      break;
    }
    // lego
    case 71: {
      NUVEC4 v;
      v.x = 0.05f;
      v.y = material->transform_scale * (f64)0.32f;
      v.z = 0.2f;
      v.w = 0.8f;
      parameter->SetFloat3(&v.x);
      break;
    }
    // wind
    case 86: {
      NUWIND *wind = ((NUWIND *)nuapi.wind);
      if (wind != NULL) {
        f32 parameter4c = wind->f4c;
        f32 component0 =
            NuSinApprox((i32)(wind->f5c * 10430.3779296875)) / 10.0;
        f32 component1 =
            NuSinApprox((i32)(wind->f60 * 10430.3779296875)) / wind->f68;
        wind_vector.x = wind->f54;
        wind_vector.y = parameter4c;
        wind_vector.z = component0;
        wind_vector.w = component1;
        parameter->SetFloat3(&wind_vector.x);
      }
      break;
    }
    // dapple limit
    case 80: {
      parameter->SetScalar(desc->parameter_0a0);
      break;
    }
    }
    if (shader->version != 4) {
      ShaderUniformRecord *uniform = &ShaderUniformRecords[semantic];
      if (uniform->binding_scope != 0) {
        parameter->SetElementValues(0, uniform->values);
      }
    }
    parameter = parameter->next;
  }
}

// Bump allocator with the cursor at 0x4.
struct Unk00697a90Buffer {
  i32 f0;
  u32 cursor;
};

// FUNCTION: LEGOBATMAN 0x00697a90
u32 Unk_00697a90(i32 size, Unk00697a90Buffer *buffer, i32 align) {
  if (align <= 0) {
    align = size < 0x10 ? size : 0x10;
  }
  u32 ptr = (buffer->cursor + align - 1) & ~(align - 1);
  buffer->cursor = ptr + size;
  return ptr;
}

// FUNCTION: LEGOBATMAN 0x00697ad0
ShaderLexicalClassesHolder::ShaderLexicalClassesHolder() {
  ShaderLexicalClassesInit();
}

// FUNCTION: LEGOBATMAN 0x00697ae0
bool __stdcall Unk_IsClassDigit(char c);

// FUNCTION: LEGOBATMAN 0x00697b00
void ShaderCompilerBufferAllocator::AppendChar(char value) {
  if (length + 1 > capacity) {
    Resize((3 * (length + 1)) / 2);
  }
  data[length] = value;
  ++length;
}

// FUNCTION: LEGOBATMAN 0x00697b40
char *ShaderCompilerBufferAllocator::TerminatedText() {
  if (length > 0 && data[length - 1] != 0) {
    AppendChar(0);
  }
  return data;
}

// FUNCTION: LEGOBATMAN 0x00697b90
ShaderCompilerBufferAllocator &
ShaderCompilerBufferAllocator::AppendStr(const char *str) {
  Append(str);
  return *this;
}

// FUNCTION: LEGOBATMAN 0x00697bb0
ShaderCompilerBufferAllocator &
ShaderCompilerBufferAllocator::operator<<(i32 v) {
  AppendInt(v);
  return *this;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_dictionary.cpp
// FUNCTION: LEGOBATMAN 0x00697bd0
extern "C" i32 fun_00746520(u32 flags) { return (flags >> 5) & 1; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_dictionary.cpp
// FUNCTION: LEGOBATMAN 0x00697be0
extern "C" bool fun_00746530(u32 flags) { return (flags & 0x4020) == 0x4020; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_dictionary.cpp
// FUNCTION: LEGOBATMAN 0x00697c00
extern "C" i32 fun_00746550(u32 flags) { return (flags >> 13) & 1; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_dictionary.cpp
// FUNCTION: LEGOBATMAN 0x00697c10
extern "C" i32 fun_00746560(u32 flags) { return (flags >> 12) & 1; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_dictionary.cpp
// FUNCTION: LEGOBATMAN 0x00697c20
char *ShaderCloneArenaString(const char *source, VirtualStackAllocator *arena) {
  i32 length = (i32)strlen(source);
  char *result = reinterpret_cast<char *>(arena->cursor);
  arena->cursor += length + 1;
  memcpy(result, source, length + 1);
  return result;
}

struct ShaderSourceNode {      // size 0x24
  u32 flags;                   // 0x00
  i32 type;                    // 0x04
  i32 array_count;             // 0x08
  const char *name;            // 0x0c
  i32 semantic;                // 0x10
  const char *custom_semantic; // 0x14
  i32 vertex_register;         // 0x18
  i32 pixel_register;          // 0x1c
  i32 expansion_state;         // 0x20
  ShaderSourceNode(u32, i32, i32, const char *, i32, const char *, i32, i32);
  const char *SemanticName();
  i32 GetComponentCount();
  const char *GetTypeName();
};

struct ShaderMacroDefinition { // size 0xc
  const char *name;            // 0x0
  const char *value;           // 0x4
  u8 emit;                     // 0x8
  ShaderMacroDefinition(const char *, const char *, u8);
};

// FUNCTION: LEGOBATMAN 0x00697c60
ShaderMacroDefinition::ShaderMacroDefinition(const char *input_name,
                                             const char *input_value,
                                             u8 input_emit) {
  name = input_name;
  value = input_value;
  emit = input_emit;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_dictionary.cpp
// FUNCTION: LEGOBATMAN 0x00697c80
ShaderSourceNode::ShaderSourceNode(u32 input_flags, i32 input_type,
                                   i32 input_array_count,
                                   const char *input_name, i32 input_semantic,
                                   const char *input_custom_semantic,
                                   i32 input_vertex_register,
                                   i32 input_pixel_register) {
  flags = input_flags;
  type = input_type;
  array_count = input_array_count;
  name = input_name;
  semantic = input_semantic;
  custom_semantic = input_custom_semantic;
  vertex_register = input_vertex_register;
  pixel_register = input_pixel_register;
  expansion_state = 0;
}

struct ShaderConditionNode {
  ShaderConditionNode *first; // 0x00
  ShaderConditionNode *next;  // 0x04
  const char *text;           // 0x08
};

// GLOBAL: LEGOBATMAN 0x0086f9d0
extern const i32 g_unk0086f9d0[22] = {
    -1, 1, 1, 2,  3, 4, 9,  16, 1,  1,  2,
    3,  4, 9, 16, 1, 1, -1, -1, -1, -1, -1}; // component count per type

// FUNCTION: LEGOBATMAN 0x00697cd0
i32 ShaderSourceNode::GetComponentCount() { return g_unk0086f9d0[type]; }

// FUNCTION: LEGOBATMAN 0x00697ce0
const char *ShaderSourceNode::GetTypeName() { return g_unk0099ac20[type]; }

// FUNCTION: LEGOBATMAN 0x00697cf0
const char *PreInterpretor::Variable::getSemanticString() const {
  switch (semantic) {
  case 0:
    return custom_semantic;
  case 1:
    return "DEFAULT";
  case 2:
    return "POSITION";
  case 3:
    return "POSITION1";
  case 4:
    return "VPOS";
  case 5:
    return "NORMAL";
  case 6:
    return "TANGENT";
  case 7:
    return "BINORMAL";
  case 8:
    return "TANGENT1";
  case 9:
    return "COLORX";
  case 10:
    return "COLOR0";
  case 11:
    return "COLOR1";
  case 12:
    return "FOG";
  case 13:
    return "TEXCOORDX";
  case 14:
    return "TEXCOORD0";
  case 15:
    return "TEXCOORD1";
  case 16:
    return "TEXCOORD2";
  case 17:
    return "TEXCOORD3";
  case 20:
    return "TEXCOORD6";
  case 21:
    return "TEXCOORD7";
  case 22:
    return "BLENDINDICES0";
  case 23:
    return "BLENDWEIGHT0";
  case 24:
    return "INDEX";
  default:
    return "INVALID";
  }
}

struct ShaderRegisterBlock {
  char name[0x10];    // 0x00
  i32 register_count; // 0x10
  ShaderRegisterBlock();
  void SetRegisterBlock(const char *block_name, i32 count);
};

// FUNCTION: LEGOBATMAN 0x00697e00
ShaderRegisterBlock::ShaderRegisterBlock() {
  name[0] = 0;
  register_count = 0;
}

// FUNCTION: LEGOBATMAN 0x00697e10
void ShaderRegisterBlock::SetRegisterBlock(const char *block_name, i32 count) {
  NuMemCpy(name, block_name, NuStrLen(block_name) + 1);
  register_count = count;
}

// FUNCTION: LEGOBATMAN 0x00697e40
PreInterpretor::~PreInterpretor() {}

// FUNCTION: LEGOBATMAN 0x00697eb0
void PreInterpretor::SetTypeArgs(i32 new_profile, i32 major, i32 minor) {
  profile = new_profile;
  texcoord_count = major;
  color_count = minor;
  if (language == 0) {
    if (new_profile == 2 || new_profile == 3 || new_profile == 4) {
      profile_name = "_centroid";
    } else {
      profile_name = "";
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00697f00
void PreInterpretor::FUN_00697f00(const char *name, i32 value) {
  char *e = (char *)entries + entry_count * 20;
  entry_count++;
  NuMemCpy(e, name, NuStrLen(name) + 1);
  *(i32 *)(e + 0x10) = value;
}

// FUNCTION: LEGOBATMAN 0x00697f40
i32 PreInterpretor::FUN_00697f40(const char *name) {
  char *e = (char *)entries;
  char *end = (char *)entries + entry_count * 20;
  for (; e < end; e += 20) {
    if (strcmp(name, e) == 0) {
      return *(i32 *)(e + 0x10);
    }
  }
  return 0;
}

struct Unk00697fb0Entry {
  const char *name;
  const char *value;
  char enabled;
};

// FUNCTION: LEGOBATMAN 0x00697fb0
void PreInterpretor::FUN_00697fb0(ShaderCompilerBufferAllocator *out) {
  Unk00697fb0Entry **cursor = (Unk00697fb0Entry **)pad0;
  Unk00697fb0Entry **end = cursor + macro_count;
  for (; cursor != end; ++cursor) {
    Unk00697fb0Entry *definition = *cursor;
    if (definition->enabled != 0) {
      const char *value = definition->value != NULL ? definition->value : "";
      out->Append("#define ");
      out->Append(definition->name);
      out->Append(" ");
      out->Append(value);
      out->Append("\r\n");
    }
  }
}

// from saga-pc nu2api/shader_dictionary.cpp
// FUNCTION: LEGOBATMAN 0x00698030
void ShaderCompilerDictionary::AppendConditionText(ShaderConditionNode *node,
                                                   char *buffer) {
  while (true) {
    if (node->first != NULL) {
      AppendConditionText(node->first, buffer);
    }
    strcat(buffer, node->text);
    if (node->next == NULL) {
      break;
    }
    node = node->next;
  }
}

// FUNCTION: LEGOBATMAN 0x006980a0
bool ShaderCompilerDictionary::IsNumericToken(const char *text) {
  if (!Unk_IsClassDigit(*text)) {
    return false;
  }
  while (*++text != 0) {
    if (!Unk_IsClassDigit(*text)) {
      return false;
    }
  }
  return true;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_dictionary.cpp
// FUNCTION: LEGOBATMAN 0x006980f0
const char *ShaderRegisterComponents(i32 first, i32 count) {
  switch (first) {
  case 0:
    if (count == 1) {
      return ".x";
    }
    if (count == 2) {
      return ".xy";
    }
    if (count == 3) {
      return ".xyz";
    }
    if (count == 4) {
      return ".xyzw";
    }
    return "????";
  case 1:
    if (count == 1) {
      return ".y";
    }
    if (count == 2) {
      return ".yz";
    }
    if (count == 3) {
      return ".yzw";
    }
    return "????";
  case 2:
    if (count == 1) {
      return ".z";
    }
    if (count == 2) {
      return ".zw";
    }
    return "????";
  case 3:
    if (count == 1) {
      return ".w";
    }
    return "????";
  default:
    return "??????";
  }
}

struct Table698350 {
  ShaderMacroDefinition *items[0x15e];
  i32 count;
  void Remove(const char *name);
};

// FUNCTION: LEGOBATMAN 0x006981a0
const char *PreInterpretor::getDefineMarker(const Variable &v) {
  marker.length = 0;
  switch (v.type) {
  case 0x1004:
    marker.Append("USE_");
    marker.AppendStr(v.name);
    break;
  case 0x2002:
    marker.Append("USE_");
    marker.Append(v.name);
    break;
  case 0x2010:
    marker.Append("USE_attribute_");
    marker.Append(v.name);
    break;
  case 0x3008:
    marker.Append("USE_");
    marker.Append(v.name);
    break;
  case 0x1020:
  case 0x2020:
  case 0x3020:
  case 0x5020:
  case 0x6020:
  case 0x7020:
    marker.Append("USE_uniform_");
    marker.Append(v.name);
    break;
  }
  return marker.TerminatedText();
}

// FUNCTION: LEGOBATMAN 0x006982e0
void Table698350::Remove(const char *name) {
  i32 i;
  for (i = 0; i < count; ++i) {
    if (strcmp(items[i]->name, name) == 0) {
      break;
    }
  }
  if (i < count - 1) {
    items[i] = items[count - 1];
  }
  count--;
}

// FUNCTION: LEGOBATMAN 0x00698350
ShaderMacroDefinition *
ShaderCompilerDictionary::FindDefinition(const char *name) {
  Table698350 *table = (Table698350 *)this;
  for (i32 i = 0; i < table->count; i++) {
    if (strcmp(table->items[i]->name, name) == 0) {
      return table->items[i];
    }
  }
  return 0;
}

struct Unk00698450Entry {
  i32 key;
  char pad4[8];
  const char *name;
};

struct Unk00698450Table {
  char pad0[0x57c];
  Unk00698450Entry *entries[0x104];
  i32 count;
  Unk00698450Entry *Find(const char *name, i32 key);
  Unk00698450Entry *FindFlagged(const char *name);
  void InsertSorted(Unk00698450Entry *entry);
};

struct Unk006983c0Entry {
  char pad0[4];
  i32 key;
};

// FUNCTION: LEGOBATMAN 0x006983c0
void Unk00698450Table::InsertSorted(Unk00698450Entry *entry) {
  i32 i;
  i32 j;
  for (i = 0; i < count; i++) {
    if (g_unk0086f9d0[((Unk006983c0Entry *)entries[i])->key] <
        g_unk0086f9d0[((Unk006983c0Entry *)entry)->key]) {
      for (j = count; j > i; j--) {
        entries[j] = entries[j - 1];
      }
      entries[i] = entry;
      count++;
      return;
    }
  }
  entries[count] = entry;
  count++;
}

// FUNCTION: LEGOBATMAN 0x00698450
Unk00698450Entry *Unk00698450Table::Find(const char *name, i32 key) {
  for (i32 i = 0; i < count; i++) {
    Unk00698450Entry *e = entries[i];
    if (e->key == key && strcmp(e->name, name) == 0) {
      return e;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006984c0
Unk00698450Entry *Unk00698450Table::FindFlagged(const char *name) {
  for (i32 i = 0; i < count; i++) {
    Unk00698450Entry *e = entries[i];
    if ((e->key & 0x4020) == 0x4020 && strcmp(e->name, name) == 0) {
      return e;
    }
  }
  return 0;
}
