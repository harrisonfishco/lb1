// nu2api/nu3d/unk_00693bf0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x00693bf0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

#include "../nucore/numem.h"
#include <string.h>

#include "shader_filter_light_unk.h"
#include "shader_filter_vertex_unk.h"

static __forceinline u8 LayerBit(const PC_SHADER_MATERIAL_FILTER *filter,
                                 i32 bit) {
  return (u8)(filter->variant10 == 0 ? (filter->desc->layer_flags >> bit) & 1
                                     : 0);
}

static __forceinline u64 LayerFlags(const PC_SHADER_MATERIAL_FILTER *filter) {
  u64 flags;
  if (filter->variant10) {
    memset(&flags, 0, sizeof(flags));
    ((u32 *)&flags)[0] |= 0x1000;
  } else {
    memcpy(&flags, &filter->desc->layer_flags, sizeof(flags));
    ((u32 *)&flags)[1] &= 0xffbfffff;
    ((u32 *)&flags)[0] &= 0xfffffe3f;
  }
  return flags;
}

static __forceinline u8 Flag14(const PC_SHADER_MATERIAL_FILTER *filter) {
  return (u8)(!filter->variant10 && !filter->variant16
                  ? (filter->desc->layer_flags >> 14) & 1
                  : 0);
}

static __forceinline bool
NormalLayer1(const PC_SHADER_MATERIAL_FILTER *filter) {
  return LayerBit(filter, 1) &&
         filter->desc->lightmap_tids[1] > filter->parameter;
}

struct Unk00693c10View : PC_SHADER_MATERIAL_FILTER {
  i32 FUN_00693c10();
};

// FUNCTION: LEGOBATMAN 0x00693c10
i32 Unk00693c10View::FUN_00693c10() {
  return LayerBit(this, 20) && desc->lightmap_tids[0] > parameter;
}

struct LayerCheck {
  bool Check(i32 idx);
};

class CRC16 {
public:
  static u32 hash(const unsigned char *, i32);
  static u32 hashInverse(const unsigned char *, i32);
};
// GLOBAL: LEGOBATMAN 0x0099a98c
extern u32 ShaderProgramHashPC[4];

union Unk693c70Key { // size 0x68
  u8 b[0x68];
  struct {
    u8 pad0[0xc];
    u32 program_hash[2]; // 0x0c
  } words;
  struct {
    u8 pad0[0x2d];
    u8 has_vertex_colour : 1; // 0x2d
    u8 flag28 : 1;
  } bits;
};

// SYNTHETIC: LEGOBATMAN 0x00693c40 PC_SHADER_MATERIAL_FILTER::LightLayer
__forceinline bool PC_SHADER_MATERIAL_FILTER::LightLayer() const {
  return LayerBit(this, 20) && desc->lightmap_tids[0] <= parameter;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/ShaderObjectKey_pc.cpp
// FUNCTION: LEGOBATMAN 0x00693c70
void FUN_00693c70(u32 *out, class ShaderMtlDescFilter *filter_,
                  i32 pixel_stage) {
  PC_SHADER_MATERIAL_FILTER *filter = (PC_SHADER_MATERIAL_FILTER *)filter_;
  const PC_SHADER_MATERIAL_DESC *desc = filter->desc;
  Unk693c70Key key;
  u64 layers;
  i32 vertex_flags;
  memset(&key, 0, sizeof(key));
  key.b[0x14] = 1;
  if (pixel_stage) {
    memset(key.words.program_hash, 0, sizeof(key.words.program_hash));
  } else {
    key.words.program_hash[0] = ShaderProgramHashPC[0];
    key.words.program_hash[1] = ShaderProgramHashPC[1];
  }
  layers = LayerFlags(filter);
  NuMemCpy(&key.b[4], &layers, 8);
  vertex_flags = filter->GetVertexFlags();
  key.b[0] = vertex_flags;
  key.b[1] = vertex_flags >> 8;
  key.b[2] = vertex_flags >> 16;
  key.b[3] = vertex_flags >> 24;
  key.b[0x21] = filter->normal_path != 0;
  key.b[0x23] = filter->depth_path != 0;
  key.b[0x22] = filter->motion_path != 0;
  key.b[0x15] =
      LayerBit(filter, 0) || LayerBit(filter, 1) ? desc->sampler_indices[0] : 0;
  key.b[0x16] = (u8)(filter->variant10 == 0
                         ? filter->desc->specular_tid > filter->parameter
                         : 0)
                    ? desc->sampler_indices[1]
                    : 0;
  key.b[0x17] = ((LayerCheck *)filter)->Check(0) != 0;
  key.b[0x18] = ((LayerCheck *)filter)->Check(1) ? desc->sampler_indices[2] : 0;
  key.b[0x19] = ((LayerCheck *)filter)->Check(2) ? desc->sampler_indices[3] : 0;
  key.b[0x1a] = ((LayerCheck *)filter)->Check(3) ? desc->sampler_indices[4] : 0;
  key.b[0x1b] =
      LayerBit(filter, 13) || Flag14(filter) ? desc->sampler_indices[5] : 0;
  key.b[0x1c] = filter->HasLayer(1) ? desc->blend_ops[0] : 0;
  key.b[0x1d] = filter->HasLayer(2) ? desc->blend_ops[1] : 0;
  key.b[0x1e] = filter->HasLayer(3) ? desc->blend_ops[2] : 0;
  key.b[0x20] = 1;
  key.b[0x1f] = 1;
  if (LayerBit(filter, 0) &&
      filter->desc->lightmap_tids[1] > filter->parameter) {
    key.b[0x24] = 2;
  } else {
    key.b[0x24] = NormalLayer1(filter) != 0;
  }
  if (LayerBit(filter, 20) &&
      filter->desc->lightmap_tids[0] > filter->parameter) {
    key.b[0x25] = 2;
  } else {
    key.b[0x25] = filter->LightLayer() != 0;
  }
  key.b[0x26] = filter->desc->extra_texture > 0;
  key.b[0x27] = filter->desc->environment_texture > 0;
  *(i8 *)&key.b[0x28] =
      (filter->variant10 ? 0 : filter->desc->lighting_flags >> 7) ? -128 : 0;
  key.b[0x28] |=
      (filter->variant10 ? 0 : (filter->desc->lighting_flags >> 4) & 7) << 4;
  if (filter->variant10) {
    key.b[0x29] = 0;
  } else {
    key.b[0x29] = (filter->desc->layer_flags >> 21) & 1;
  }
  key.b[0x2a] = filter->variant10 != 0;
  key.b[0x2b] = (filter->desc->selector_flags >> 11) & 1;
  key.b[0x2c] = filter->blended_path != 0;
  key.bits.has_vertex_colour =
      (desc->vertex_flags & 4) || (desc->vertex_flags & 8) ? 1 : 0;
  key.b[0x2d] =
      ((desc->vertex_flags >> 28) & 1) << 1 | key.bits.has_vertex_colour;
  *out = (i16)CRC16::hashInverse((const unsigned char *)&key, 0x68) << 16;
  *out |= (u16)CRC16::hash((const unsigned char *)&key, 0x68);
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
  i32 GetRegisterIndex();
  PC_SHADER_PARAMETER_LOCAL *GetNext();
  void SetNext(PC_SHADER_PARAMETER_LOCAL *parameter);
  PC_SHADER_PARAMETER_LOCAL *fun_007421b0();
  void SetMatrixValue(i32 first_element, const f32 *values);
  void SetElementValues(i32 index, const f32 *values);
  i32 IsBound();
  void SetClassValues(i32 first_element, i32 count, const f32 *values);
#endif
};

// FUNCTION: LEGOBATMAN 0x00694070
void FUN_00694070(u32 *key, nushadermtldesc_s const *desc,
                  numtl_s const *material, i32 flags, i32 variant,
                  i32 pixel_stage) {
  u32 storage[8]; // constructed by Init alone, not the inline constructor
  ShaderMtlDescFilter *filter = (ShaderMtlDescFilter *)storage;
  filter->Init(desc, material, flags, variant);
  FUN_00693c70(key, filter, pixel_stage);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nushaderobjectbase.cpp
// FUNCTION: LEGOBATMAN 0x006940b0
i32 PC_SHADER_PARAMETER_LOCAL::IsBound() { return register_index >= 0; }

extern "C" void PCDeviceSetVertexShaderConstantsF(u32 reg, const f32 *data,
                                                  u32 count);
extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data,
                                                 u32 count);

// FUNCTION: LEGOBATMAN 0x006940c0
void PC_SHADER_PARAMETER_LOCAL::SetValues(i32 first_element, i32 count,
                                          const f32 *values) {
  if ((metadata & 0xf0000000u) == 0x10000000u) {
    PCDeviceSetVertexShaderConstantsF(register_index + first_element, values,
                                      count);
  } else {
    PCDeviceSetPixelShaderConstantsF(register_index + first_element, values,
                                     count);
  }
}

// FUNCTION: LEGOBATMAN 0x00694100
void PC_SHADER_PARAMETER_LOCAL::SetClassValues(i32 first_element, i32 count,
                                               const f32 *values) {
  if ((metadata & 0xf0000000u) == 0x10000000u) {
    PCDeviceSetVertexShaderConstantsF(register_index + first_element, values,
                                      count);
  } else {
    PCDeviceSetPixelShaderConstantsF(register_index + first_element, values,
                                     count);
  }
}

#include "../numath/numtx.h"
#include "../numath/numtx_api.h"

// FUNCTION: LEGOBATMAN 0x00694140
void PC_SHADER_PARAMETER_LOCAL::SetMatrixValues(i32 first_element, i32 count,
                                                const f32 *values) {
  numtx_s transposed[32];
  for (i32 i = 0; i < count; i++) {
    NuMtxTranspose(&transposed[i], (numtx_s *)values + i);
  }
  i32 vector_count = count * 4 < (i8)register_count - first_element * 4
                         ? count * 4
                         : (i8)register_count - first_element * 4;
  if ((metadata & 0xf0000000u) == 0x10000000u) {
    PCDeviceSetVertexShaderConstantsF(register_index + first_element * 4,
                                      &transposed[0].m00, vector_count);
  } else {
    PCDeviceSetPixelShaderConstantsF(register_index + first_element * 4,
                                     &transposed[0].m00, vector_count);
  }
}

// FUNCTION: LEGOBATMAN 0x00694200
// from saga-pc nu2api/nushaderobjectbase.cpp
void PC_SHADER_PARAMETER_LOCAL::SetTransposedMatrixValues(i32 first_element,
                                                          i32 count,
                                                          const f32 *values) {
  i32 vector_count = (i8)register_count - first_element * 4;
  if (count * 4 < vector_count) {
    vector_count = count * 4;
  }
  if ((metadata & 0xf0000000u) == 0x10000000u) {
    PCDeviceSetVertexShaderConstantsF(register_index + first_element * 4,
                                      values, vector_count);
  } else {
    PCDeviceSetPixelShaderConstantsF(register_index + first_element * 4, values,
                                     vector_count);
  }
}

typedef struct nushaderobject_s NUSHADEROBJECT;
void NuShaderObjectCreate(NUSHADEROBJECT *shader);

// FUNCTION: LEGOBATMAN 0x00694260
void NuShaderObjectInit(char *shader) {
  NuShaderObjectCreate((NUSHADEROBJECT *)shader);
  *(int *)(shader + 0x5a4) = 0;
  *(int *)(shader + 0x5a8) = 0;
  for (int i = 0; i < 0x76; i++) {
    *(char *)(shader + 0x22 + i * 0xc) = (char)i;
  }
}

struct NuShaderObject;
void NuShaderObjectDestroy(NuShaderObject *shader);

// FUNCTION: LEGOBATMAN 0x00694290
void FUN_00694290(void *shader) {
  NuShaderObjectDestroy((NuShaderObject *)shader);
}

// FUNCTION: LEGOBATMAN 0x006942a0
extern "C" PC_SHADER_PARAMETER_LOCAL *
PCShaderAllocateParameter(PC_SHADER_PARAMETER_LOCAL *base, i32 index) {
  return (PC_SHADER_PARAMETER_LOCAL *)((u8 *)base + index * 0xc + 0x1c);
}

// FUNCTION: LEGOBATMAN 0x006942b0
i32 Unk_006942b0(void) { return 0; }
