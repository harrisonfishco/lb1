// nu2api/nu3d/unk_00693240.cpp: shader material filter tests and
// ShaderMtlDescFilter::Init. A file of its own: 0x00692960
// (numath/nuvec4_unk.cpp) saves `this` around its call to 0x00693340, so it did
// not see that body.

#include "shader_filter_light_unk.h"

struct Unk693340Desc;
struct Unk693340Mtl;

// Layout of ShaderMtlDescFilter (0x20 B); the shared header only models it as
// eight words.
struct Unk693340Filter {
  Unk693340Desc *desc; // 0x00
  Unk693340Mtl *mtl;   // 0x04
  i32 f8;              // 0x08
  i32 a;               // 0x0c
  u8 b10, b11, b12, b13, b14, b15, b16, b17, b18;
  u8 pad19[3];
  i32 b; // 0x1c
};

// FUNCTION: LEGOBATMAN 0x00693240
inline bool PC_SHADER_MATERIAL_FILTER::HasVertexRaw() const {
  return (desc->vertex_flags >> 18) & 1;
}

// FUNCTION: LEGOBATMAN 0x00693250
inline bool PC_SHADER_MATERIAL_FILTER::HasVertexSkin() const {
  u32 f = desc->vertex_flags;
  return (f & 0x30000) != 0 && (f & 0x400000) == 0;
}

// FUNCTION: LEGOBATMAN 0x00693270
inline bool PC_SHADER_MATERIAL_FILTER::HasVertexSkinAlt() const {
  u32 f = desc->vertex_flags;
  return (f & 0x30000) != 0 && (f & 0x400000) != 0;
}

// FUNCTION: LEGOBATMAN 0x00693290
inline bool PC_SHADER_MATERIAL_FILTER::HasVertexGroup() const {
  return (desc->vertex_flags >> 19) & 1;
}

// FUNCTION: LEGOBATMAN 0x006932a0
inline bool PC_SHADER_MATERIAL_FILTER::HasWaterCoefAmplitude() const {
  return (desc->vertex_flags >> 24) & 1;
}

// FUNCTION: LEGOBATMAN 0x006932b0
i32 PC_SHADER_MATERIAL_FILTER::Unk_006932b0() {
  return (desc->lighting_flags & 0xf) != 0;
}

// FUNCTION: LEGOBATMAN 0x006932d0
i32 PC_SHADER_MATERIAL_FILTER::HasShadowSetLayer(i32 layer) {
  if (layer == 0)
    return desc->lighting_flags & 1;
  return 0;
}

struct Unk006932f0Obj {
  u8 pad0[0x10];
  u8 byte10; // 0x10
  i32 Unk006932f0() const;
};

// FUNCTION: LEGOBATMAN 0x006932f0
i32 Unk006932f0Obj::Unk006932f0() const { return byte10 == 0; }

// FUNCTION: LEGOBATMAN 0x00693300
inline bool PC_SHADER_MATERIAL_FILTER::HasVertexPlant() const {
  return (desc->vertex_flags >> 25) & 1;
}

// FUNCTION: LEGOBATMAN 0x00693310
inline u8 PC_SHADER_MATERIAL_FILTER::HasPrelightFx() const {
  return variant10 != 0 || variant16 != 0 ? 0 : desc->layer.prelight_fx;
}

extern i32 PCDeviceHardwareVertexProcessingPC;

// FUNCTION: LEGOBATMAN 0x00693330
i32 FUN_00693330(void) { return PCDeviceHardwareVertexProcessingPC; }

struct Unk693340Desc {
  char pad0[0x13c];
  u32 vf;
};
#define SH18(d) ((u8)((d)->vf >> 0x12))
struct Unk693340Mtl {
  char pad0[0x40];
  u32 word;
  char pad44[0x26e - 0x44];
  u8 f26e;
};

// FUNCTION: LEGOBATMAN 0x00693340
void ShaderMtlDescFilter::Init(nushadermtldesc_s const *desc_,
                               numtl_s const *mtl_, i32 a, i32 b) {
  if (0) {
    // Something in this object calls these and the call is optimised out: the
    // original has a copy of each. Which function it is isn't known.
    ((const PC_SHADER_MATERIAL_FILTER *)0)->HasVertexRaw();
    ((const PC_SHADER_MATERIAL_FILTER *)0)->HasVertexSkin();
    ((const PC_SHADER_MATERIAL_FILTER *)0)->HasVertexSkinAlt();
    ((const PC_SHADER_MATERIAL_FILTER *)0)->HasVertexGroup();
    ((const PC_SHADER_MATERIAL_FILTER *)0)->HasWaterCoefAmplitude();
    ((const PC_SHADER_MATERIAL_FILTER *)0)->HasVertexPlant();
    ((const PC_SHADER_MATERIAL_FILTER *)0)->HasPrelightFx();
  }
  Unk693340Filter *f = (Unk693340Filter *)this;
  Unk693340Desc *desc = (Unk693340Desc *)desc_;
  Unk693340Mtl *mtl = (Unk693340Mtl *)mtl_;
  f->desc = desc;
  f->mtl = mtl;
  f->f8 = PCDeviceHardwareVertexProcessingPC;
  f->b = b;
  f->a = a;
  u8 b10;
  if ((SH18(desc) & 1) == 0 && (a & 1) != 0) {
    b10 = 1;
  } else {
    b10 = 0;
  }
  f->b10 = b10;
  u8 b15;
  u32 m;
  if ((SH18(desc) & 1) == 0 && b10 == 0 &&
      ((m = mtl->word >> 0xe & 3) == 0 || m == 2) && (a & 0x10) != 0) {
    b15 = 1;
  } else {
    b15 = 0;
  }
  f->b15 = b15;
  f->b16 = 0;
  if (b15) {
    f->b11 = 1;
    f->b12 = 1;
    f->b13 = 0;
    f->b14 = 1;
  } else {
    f->b11 = 0;
    u8 b12;
    if ((SH18(desc) & 1) == 0 && b10 == 0 &&
        ((m = mtl->word >> 0xe & 3) == 0 || m == 2) && (a & 0x10) != 0) {
      b12 = 1;
    } else {
      b12 = 0;
    }
    f->b12 = b12;
    u8 b13;
    if ((SH18(desc) & 1) == 0 && b10 == 0 &&
        ((m = mtl->word >> 0xe & 3) == 0 || m == 2) && (a & 0x20) != 0) {
      b13 = 1;
    } else {
      b13 = 0;
    }
    f->b14 = b12;
    f->b13 = b13;
  }
  f->b17 = (mtl->word & 0xf) != 0 && (mtl->f26e & 1) == 0;
  f->b18 = b10 == 0;
  if (f->b12) {
    f->b18++;
  }
  if (f->b11) {
    f->b18++;
  }
  if (f->b14) {
    f->b18++;
  }
  if (f->b13) {
    f->b18++;
  }
  if (b10) {
    f->b18 = 1;
  }
}

// from saga-pc nu2api/nushadermanager_gen.cpp
// FUNCTION: LEGOBATMAN 0x006934a0
bool PC_SHADER_MATERIAL_FILTER::UnfilteredHasLayer(i32 layer) {
  switch (layer) {
  case 0:
    return true;
  case 1:
    return (desc->layer_flags & 0x40) != 0 && desc->blend_ops[0] != 0xff;
  case 2:
    return (desc->layer_flags & 0x80) != 0 && desc->blend_ops[1] != 0xff;
  case 3:
    return (desc->layer_flags & 0x100) != 0 && desc->blend_ops[2] != 0xff;
  default:
    return false;
  }
}

struct LayerOwnerView {
  char pad0[4];
  i32 f4, f8, fc, f10;
  char pad14[0x1b4 - 0x14];
  u8 flags1b4;
};
struct LayerOtherView {
  char pad0[0x74];
  i16 s74;
};
struct LayerCheck {
  LayerOwnerView *owner;
  LayerOtherView *other;
  i32 f8;
  char padc[4];
  u8 b10;
  char pad11[0x1c - 0x11];
  i32 f1c;
  bool Check(i32 idx);
};

// FUNCTION: LEGOBATMAN 0x00693520
bool LayerCheck::Check(i32 idx) {
  if (idx == 0 || f8 > 1) {
    if (b10 == 0 || (owner->flags1b4 & 0xf) != 0) {
      switch (idx) {
      case 0:
        return owner->f4 > f1c || (other != 0 && other->s74 > f1c);
      case 1:
        return owner->f8 > f1c;
      case 2:
        return owner->fc > f1c;
      case 3:
        return owner->f10 > f1c;
      }
    }
  }
  return false;
}
