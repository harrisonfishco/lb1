// nu2api/nu3d/unk_006935c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nucore/numem.h"
#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"
#include "shader_filter_vertex_unk.h"
#include <string.h>

// GLOBAL: LEGOBATMAN 0x00ad3c20
extern "C" extern "C" u8 NuShaderKeyHash[16] = {0};

// FUNCTION: LEGOBATMAN 0x006935c0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// TCS layout, from saga-pc nu2api/nu3d/ShaderObjectKey.h
struct PC_SHADER_KEY_VERTEX {
  u8 bytes[4];
  PC_SHADER_KEY_VERTEX(i32 vertex_flags);
};

// FUNCTION: LEGOBATMAN 0x006935e0
bool PC_SHADER_MATERIAL_FILTER::HasLayerVertexFlag8(i32 layer) {
  if ((variant10 && (desc->lighting_flags & 0xf) == 0) || layer != 0)
    return false;
  u32 flag8 = (desc->vertex_flags >> 8) & 1;
  return flag8;
}

// FUNCTION: LEGOBATMAN 0x00693610
bool PC_SHADER_MATERIAL_FILTER::HasLayer(i32 layer) {
  if (layer != 0 && profile <= 1)
    return false;
  bool r = UnfilteredHasLayer(layer);
  if (variant10)
    return r && (layer == 0 ? desc->lighting_flags & 1 : 0);
  return r;
}

// FUNCTION: LEGOBATMAN 0x00693660
i32 PC_SHADER_MATERIAL_FILTER::HasEnoughLayers(i32 layer) {
  if (variant10 && (desc->lighting_flags & 0xf) == 0) {
    return 0;
  }
  if (HasLayer(layer) && (i32)((desc->vertex_flags >> 9) & 3) >= layer) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006936b0
u32 PC_SHADER_MATERIAL_FILTER::GetVertexFlags() {
  u32 result = 0;
  if (HasVertexRaw())
    result |= 1;
  if (HasVertexSkin())
    result |= 2;
  if (EnoughLayers(1))
    result |= 4;
  if (EnoughLayers(2))
    result |= 8;
  if (EnoughLayers(3))
    result |= 0x10;
  if (HasVertexSkinAlt())
    result |= 0x40;
  if (HasVertexGroup())
    result |= 0x80;
  if (HasWaterCoefAmplitude())
    result |= 0x100;
  if (HasVertexPlant())
    result |= 0x400;
  if (HasPrelightFx())
    result |= 0x800;
  if (LayerVertexFlag8(0))
    result |= 0x1000;
  return result;
}

struct Unk_00693830_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00693830
i32 Unk_00693830_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x00693840
i32 PC_SHADER_MATERIAL_FILTER::Unk_00693840() { return variant10 != 0; }

// FUNCTION: LEGOBATMAN 0x00693850
u8 Unk_00693850(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x00693860
i32 PC_SHADER_MATERIAL_FILTER::Unk_00693860() {
  if (variant10)
    return 0;
  return desc->specular_tid > parameter;
}

// FUNCTION: LEGOBATMAN 0x00693880
u8 Unk_00693880(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x00693890
i32 PC_SHADER_MATERIAL_FILTER::Unk_00693890() { return normal_path != 0; }

// FUNCTION: LEGOBATMAN 0x006938a0
i32 PC_SHADER_MATERIAL_FILTER::Unk_006938a0() { return depth_path != 0; }

// FUNCTION: LEGOBATMAN 0x006938b0
i32 PC_SHADER_MATERIAL_FILTER::Unk_006938b0() { return motion_path != 0; }

// FUNCTION: LEGOBATMAN 0x006938c0
i32 PC_SHADER_MATERIAL_FILTER::Unk_006938c0() { return blended_path != 0; }

// FUNCTION: LEGOBATMAN 0x006938d0
inline u32 PC_SHADER_MATERIAL_FILTER::GetPointLightCount() const {
  if (variant10)
    return 0;
  return (desc->lighting_flags >> 4) & 7;
}

// FUNCTION: LEGOBATMAN 0x006938f0
inline u32 PC_SHADER_MATERIAL_FILTER::GetSpotLightCount() const {
  if (variant10)
    return 0;
  return desc->lighting_flags >> 7;
}

// FUNCTION: LEGOBATMAN 0x00693910
i32 PC_SHADER_MATERIAL_FILTER::Unk_00693910() {
  if (variant10)
    return 0;
  return (desc->layer_flags >> 20) & 1;
}

// FUNCTION: LEGOBATMAN 0x00693930
i32 PC_SHADER_MATERIAL_FILTER::Unk_00693930() {
  if (variant10)
    return 0;
  return (desc->layer_flags >> 1) & 1;
}

// FUNCTION: LEGOBATMAN 0x00693950
i32 PC_SHADER_MATERIAL_FILTER::Unk_00693950() {
  if (!variant10 && (desc->layer_flags & 2) &&
      desc->lightmap_tids[1] > parameter)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00693980
i32 PC_SHADER_MATERIAL_FILTER::Unk_00693980() {
  if (variant10)
    return 0;
  return desc->layer_flags & 1;
}

// FUNCTION: LEGOBATMAN 0x006939a0
i32 PC_SHADER_MATERIAL_FILTER::Unk_006939a0() {
  if (!variant10 && (desc->layer_flags & 1) &&
      desc->lightmap_tids[1] > parameter)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006939d0
inline u8 PC_SHADER_MATERIAL_FILTER::HasVtfNormal() const {
  return variant10 != 0 || variant16 != 0 ? 0 : desc->layer.vtf_normal;
}

// FUNCTION: LEGOBATMAN 0x006939f0
inline u8 PC_SHADER_MATERIAL_FILTER::HasVertexFetch() const {
  return variant10 != 0 ? 0 : desc->layer.vertex_fetch;
}

// FUNCTION: LEGOBATMAN 0x00693a10
inline u8 PC_SHADER_MATERIAL_FILTER::HasDapple() const {
  return variant10 != 0 ? 0 : desc->layer.dapple;
}

// FUNCTION: LEGOBATMAN 0x00693a30
bool PC_SHADER_MATERIAL_FILTER::HasExtraTexture() {
  return desc->extra_texture > 0;
}

// FUNCTION: LEGOBATMAN 0x00693a40
bool PC_SHADER_MATERIAL_FILTER::HasEnvironmentTexture() {
  return desc->environment_texture > 0;
}

// FUNCTION: LEGOBATMAN 0x00693a50
inline u8 PC_SHADER_MATERIAL_FILTER::SwizzlesNormalMaps() const {
  return (desc->selector_flags >> 11) & 1;
}

// FUNCTION: LEGOBATMAN 0x00693a60
PC_SHADER_MATERIAL_FILTER::LayerWord PC_SHADER_MATERIAL_FILTER::GetLayerWord() {
  if (0) {
    // Something in this object calls these and the call is optimised out: the
    // original has a copy of each. Which function it is isn't known.
    ((const PC_SHADER_MATERIAL_FILTER *)0)->GetPointLightCount();
    ((const PC_SHADER_MATERIAL_FILTER *)0)->GetSpotLightCount();
    ((const PC_SHADER_MATERIAL_FILTER *)0)->HasVtfNormal();
    ((const PC_SHADER_MATERIAL_FILTER *)0)->HasVertexFetch();
    ((const PC_SHADER_MATERIAL_FILTER *)0)->HasDapple();
    ((const PC_SHADER_MATERIAL_FILTER *)0)->SwizzlesNormalMaps();
  }
  LayerWord layers;
  if (variant10) {
    memset(&layers, 0, sizeof(layers));
    layers.flags |= 0x1000;
  } else {
    memcpy(&layers, &desc->layer_flags, sizeof(layers));
    layers.flags &= ~0x1c0;
    layers.flags4 &= ~0x400000;
  }
  return layers;
}

struct Unk00693aa0Pair {
  u32 lo, hi;
};
struct Unk00693aa0Key {
  Unk00693aa0Pair pair;
  Unk00693aa0Key *Set(Unk00693aa0Pair value);
};

// FUNCTION: LEGOBATMAN 0x00693aa0
Unk00693aa0Key *Unk00693aa0Key::Set(Unk00693aa0Pair value) {
  NuMemCpy(this, &value, sizeof(value));
  return this;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/ShaderObjectKey.cpp
// FUNCTION: LEGOBATMAN 0x00693ac0
PC_SHADER_KEY_VERTEX::PC_SHADER_KEY_VERTEX(i32 vertex_flags) {
  bytes[0] = vertex_flags;
  bytes[1] = vertex_flags >> 8;
  bytes[2] = vertex_flags >> 16;
  bytes[3] = vertex_flags >> 24;
}

// TCS layout, from saga-pc nu2api/nu3d/ShaderObjectKey.h
class PC_SHADER_KEY_BYTES {
public:
  u8 bytes[104];
  PC_SHADER_KEY_BYTES();
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/ShaderObjectKey.cpp
// FUNCTION: LEGOBATMAN 0x00693af0
PC_SHADER_KEY_BYTES::PC_SHADER_KEY_BYTES() { memset(this, 0, sizeof(*this)); }

// GLOBAL: LEGOBATMAN 0x0099a98c
extern u32 ShaderProgramHashPC[4];

extern "C" {}

class CRC16 {
public:
  static u32 hash(const unsigned char *, i32);
  static u32 hashInverse(const unsigned char *, i32);
};

struct Unk693b10Key {
  u32 w0;
  u8 b4[8];
  u32 wc;
  u32 w10;
  u8 b14;
  u8 pad15[0x68 - 0x15];
};

// FUNCTION: LEGOBATMAN 0x00693b10
void FUN_00693b10(u32 *out, u32 a, u32 b) {
  u32 tmp[2];
  Unk693b10Key key;
  memset(&key, 0, sizeof(key));
  key.wc = ShaderProgramHashPC[0];
  key.w10 = ShaderProgramHashPC[1];
  tmp[0] = a;
  key.b14 = 1;
  tmp[1] = b;
  NuMemCpy(key.b4, tmp, 8);
  *out = (i16)CRC16::hashInverse((const unsigned char *)&key, 0x68) << 16;
  *out |= (u16)CRC16::hash((const unsigned char *)&key, 0x68);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/ShaderObjectKey.cpp
// FUNCTION: LEGOBATMAN 0x00693bb0
extern "C" void NuShaderObjectKeySetUberShaderHash(const u8 *hash) {
  if (hash == NULL) {
    hash = NuShaderKeyHash;
  }
  for (i32 i = 0; i < 16; i++) {
    reinterpret_cast<u8 *>(ShaderProgramHashPC)[i] = hash[i];
  }
}
