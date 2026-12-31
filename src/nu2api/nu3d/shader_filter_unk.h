#pragma once
// The shader material filter (Mac PC_SHADER_MATERIAL_FILTER). Its in-class
// tests are emitted by the objects that hold their copies (unk_00693210.cpp,
// unk_00693590.cpp, unk_00699ed0.cpp) and inlined by unk_0069c7c0.cpp. Field
// names follow saga-pc where it has them.

#include "../nu2api_types.h"

struct PC_SHADER_VERTEX_BITS {
  u32 unk0 : 8;
  u32 has_diffuse : 1;
  u32 tex_coord_sets : 2;
  u32 unk11 : 5;
  u32 skin_a : 1;
  u32 skin_b : 1;
  u32 raw : 1;
  u32 group : 1;
  u32 unk20 : 2;
  u32 skin_alt : 1;
  u32 unk23 : 1;
  u32 water : 1;
  u32 plant : 1;
  u32 unk26 : 2;
  u32 fast_blend : 1;
  u32 unk29 : 3;
};

struct PC_SHADER_LAYER_BITS {
  u32 normal_map : 1;
  u32 parallax_map : 1;
  u32 fresnel : 1;
  u32 phong : 1;
  u32 aniso : 1;
  u32 envmap_cube : 1;
  u32 unk6 : 3;
  u32 water : 1;
  u32 refraction : 1;
  u32 unk11 : 2;
  u32 vertex_fetch : 1;
  u32 vtf_normal : 1;
  u32 shinemap : 1;
  u32 unk16 : 1;
  u32 gooch : 1;
  u32 car_paint : 1;
  u32 diffuse_env : 1;
  u32 reflectivity2 : 1;
  u32 dapple : 1;
  u32 wind : 1;
  u32 unk23 : 2;
  u32 aniso_flip : 1;
  u32 lightmapped : 1;
  u32 unk27 : 1;
  u32 fractal : 1;
  u32 refracted_glass : 1;
  u32 lego : 1;
  u32 prelight_fx : 1;
};

struct PC_SHADER_SELECTOR_BITS {
  u32 plant_wind : 1;
  u32 wind_only : 1;
  u32 lightmap_smooth : 1;
  u32 diffuse_env_specular : 1;
  u32 diffuse_env_fresnel : 1;
  u32 smooth_specular : 1;
  u32 modulate_ambient : 1;
  u32 fractal_bump : 1;
  u32 dont_receive_shadow : 1;
  u32 fresnel_edge_alpha : 1;
  u32 fresnel_centre_alpha : 1;
  u32 swizzle_normal_maps : 1;
  u32 fresnel_fin_alpha : 1;
  u32 unk13 : 4;
  u32 flip_parallax : 1;
  u32 lightmap_uv_set : 2;
  u32 unk20 : 12;
};

struct PC_SHADER_MATERIAL_DESC {
  u8 pad0[0x4];
  i32 diffuse_tids[4]; // 0x4
  u8 pad14[0x34 - 0x14];
  i32 lightmap_tids[2]; // 0x34
  u8 pad3c[0x44 - 0x3c];
  u8 blend_ops[3]; // 0x44, layer index, 0xff = layer absent
  u8 pad47;
  i32 specular_tid; // 0x48
  u8 pad4c[0x90 - 0x4c];
  f32 fresnel; // 0x90
  u8 pad94[0xa8 - 0x94];
  u8 lightmap_uv;        // 0xa8, one-based
  u8 sampler_indices[6]; // 0xa9, one-based
  u8 padaf[0x13c - 0xaf];
  union { // 0x13c
    u32 vertex_flags;
    PC_SHADER_VERTEX_BITS vertex;
  };
  u8 pad140[0x1b4 - 0x140];
  union { // 0x1b4
    u8 lighting_flags;
    struct {
      u8 shadow_layers : 4;
      u8 point_lights : 3;
      u8 spot_lights : 1;
    };
  };
  u8 pad1b5[0x1b8 - 0x1b5];
  union { // 0x1b8
    u32 layer_flags;
    PC_SHADER_LAYER_BITS layer;
  };
  union { // 0x1bc
    u32 selector_flags;
    PC_SHADER_SELECTOR_BITS selector;
  };
  u8 pad1c0[0x1e4 - 0x1c0];
  i32 extra_texture;       // 0x1e4
  i32 environment_texture; // 0x1e8
};

struct PC_SHADER_FILTER_MTL {
  u8 pad0[0x40];
  u32 attributes; // 0x40
};

class PC_SHADER_MATERIAL_FILTER {
public:
  PC_SHADER_MATERIAL_DESC *desc;  // 0x0
  PC_SHADER_FILTER_MTL *material; // 0x4
  i32 profile;                    // 0x8
  u8 flags;                       // 0xc
  u8 padd[0x10 - 0xd];
  u8 variant10;     // 0x10
  u8 unk11;         // 0x11
  u8 normal_path;   // 0x12
  u8 motion_path;   // 0x13
  u8 depth_path;    // 0x14
  u8 deferred_path; // 0x15
  u8 variant16;     // 0x16
  u8 blended_path;  // 0x17
  i8 target_count;  // 0x18
  u8 pad19[3];
  i32 parameter; // 0x1c

  struct LayerWord {
    u32 flags;
    u32 flags4;
  };

  // Force-inlined, defined in unk_00693bc0.cpp.
  bool LightLayer() const;
  // 0x0069ae10
  bool LacksVariantAndLayerFlag12() const;
  // unk_00693210.cpp
  i32 Unk_00693280();
  i32 HasShadowSetLayer(i32 layer);
  bool UnfilteredHasLayer(i32 layer);
  // unk_00693590.cpp
  bool HasLayerVertexFlag8(i32 layer);
  __declspec(noinline) bool HasLayer(i32 layer);
  i32 HasEnoughLayers(i32 layer);
  u32 GetVertexFlags();
  i32 Unk_00693810();
  i32 Unk_00693830();
  i32 Unk_00693860();
  i32 Unk_00693870();
  i32 Unk_00693880();
  i32 Unk_00693890();
  i32 Unk_006938e0();
  i32 Unk_00693900();
  i32 Unk_00693920();
  i32 Unk_00693950();
  i32 Unk_00693970();
  bool HasExtraTexture();
  bool HasEnvironmentTexture();
  LayerWord GetLayerWord();

  // Force-inlined copies of the layer tests GetVertexFlags expands.
  __forceinline bool LayerPresent(i32 layer) {
    switch (layer) {
    case 0:
      return true;
    case 1:
      return (desc->layer_flags & 0x40) && desc->blend_ops[0] != 0xff;
    case 2:
      return (desc->layer_flags & 0x80) && desc->blend_ops[1] != 0xff;
    case 3:
      return (desc->layer_flags & 0x100) && desc->blend_ops[2] != 0xff;
    default:
      return false;
    }
  }
  __forceinline bool LayerUsed(i32 layer) {
    if (layer != 0 && profile <= 1)
      return false;
    if (variant10)
      return LayerPresent(layer) && layer == 0 && (desc->lighting_flags & 1);
    return LayerPresent(layer);
  }
  __forceinline bool EnoughLayers(i32 layer) {
    if (variant10 && (desc->lighting_flags & 0xf) == 0)
      return false;
    return LayerUsed(layer) && (i32)((desc->vertex_flags >> 9) & 3) >= layer;
  }
  __forceinline bool LayerVertexFlag8(i32 layer) {
    if ((variant10 && (desc->lighting_flags & 0xf) == 0) || layer != 0)
      return false;
    return (desc->vertex_flags >> 8) & 1 ? true : false;
  }

  // Annotated in unk_00693210.cpp.
  bool HasVertexRaw() const;
  bool HasVertexSkin() const;
  bool HasVertexSkinAlt() const;
  bool HasVertexGroup() const;
  bool HasWaterCoefAmplitude() const;
  bool HasVertexPlant() const;
  u8 HasPrelightFx() const;
  // Annotated in unk_00693590.cpp.
  u32 GetPointLightCount() const;
  u32 GetSpotLightCount() const;
  u8 HasVtfNormal() const;
  u8 HasVertexFetch() const;
  u8 HasDapple() const;
  u8 SwizzlesNormalMaps() const;
  // Copies in unk_00699ed0.cpp. Declaration order is emission order.
  i32 IsAlphaBlended() const { return (material->attributes & 0xf) != 0; }
  i32 GetTargetCount() const { return target_count; }
  u8 HasAnisoFlip() const {
    return variant10 != 0 || variant16 != 0 ? 0 : desc->layer.aniso_flip;
  }
  i32 HasFresnel() const {
    if (variant10 == 0 && desc->layer.fresnel) {
      return desc->fresnel < 1.0f;
    }
    return 0;
  }
  u8 HasFresnelEdgeAlpha() const {
    return variant10 != 0 ? 0 : desc->selector.fresnel_edge_alpha;
  }
  u8 HasFresnelFinAlpha() const {
    return variant10 != 0 ? 0 : desc->selector.fresnel_fin_alpha;
  }
  u8 HasFresnelCentreAlpha() const {
    return variant10 != 0 ? 0 : desc->selector.fresnel_centre_alpha;
  }
  u8 HasEnvmapCube() const {
    return variant10 != 0 ? 0 : desc->layer.envmap_cube;
  }
  i32 HasEnvmapShinemap() const {
    if (variant10 == 0) {
      u32 v = desc->layer_flags;
      if ((v & 0x20) && (v & 0x8000)) {
        return 1;
      }
    }
    return 0;
  }
  u8 HasShinemap() const { return variant10 != 0 ? 0 : desc->layer.shinemap; }
  u8 HasRefraction() const {
    return variant10 != 0 || variant16 != 0 ? 0 : desc->layer.refraction;
  }
  u8 HasVertexFastBlend() const { return desc->vertex.fast_blend; }
  u8 HasPhong() const {
    return variant10 != 0 || variant16 != 0 ? 0 : desc->layer.phong;
  }
  u8 HasAniso() const {
    return variant10 != 0 || variant16 != 0 ? 0 : desc->layer.aniso;
  }
  // Always false on PC.
  bool HasNoExtraLayer() const { return false; }
  u8 HasGooch() const {
    return variant10 != 0 || variant16 != 0 ? 0 : desc->layer.gooch;
  }
  u8 HasDiffuseEnv() const {
    return variant10 != 0 || variant16 != 0 ? 0 : desc->layer.diffuse_env;
  }
  u8 HasDiffuseEnvSpecular() const {
    return variant10 != 0 ? 0 : desc->selector.diffuse_env_specular;
  }
  u8 HasDiffuseEnvFresnel() const {
    return variant10 != 0 ? 0 : desc->selector.diffuse_env_fresnel;
  }
  u8 HasSmoothSpecular() const {
    return variant10 != 0 ? 0 : desc->selector.smooth_specular;
  }
  u8 ModulatesAmbient() const {
    return variant10 != 0 ? 0 : desc->selector.modulate_ambient;
  }
  bool HasNoExtraLighting() const { return false; }
  i32 HasSmoothLightmap() const {
    if (variant10 == 0 && desc->layer.lightmapped &&
        (desc->selector.lightmap_smooth || (flags & 0x40)) &&
        desc->lightmap_uv > 0) {
      return 1;
    }
    return 0;
  }
  i32 HasSharpLightmap() const {
    if (variant10 == 0 && desc->layer.lightmapped &&
        !desc->selector.lightmap_smooth && !(flags & 0x40) &&
        desc->lightmap_uv > 0) {
      return 1;
    }
    return 0;
  }
  i32 HasDeferredPath() const { return deferred_path != 0; }
  i32 ReceivesShadow() const { return !desc->selector.dont_receive_shadow; }
  u8 HasCarPaint() const { return variant10 != 0 ? 0 : desc->layer.car_paint; }
  u8 HasLego() const { return variant10 != 0 ? 0 : desc->layer.lego; }
  u8 HasWater() const { return variant10 != 0 ? 0 : desc->layer.water; }
  i32 HasRefractedGlass() const {
    if (variant10 == 0 && desc->layer.refracted_glass && profile > 1) {
      return 1;
    }
    return 0;
  }
  i32 HasRefractedGlassSm11() const {
    if (variant10 == 0 && desc->layer.refracted_glass && profile == 1) {
      return 1;
    }
    return 0;
  }
  u8 FlipsParallax() const {
    return variant10 != 0 ? 0 : desc->selector.flip_parallax;
  }
  u8 HasWind() const { return desc->layer.wind; }
  i32 IsVariantOrLayerFlag12() const {
    if (variant10 == 0 && variant16 == 0 && !(desc->layer_flags & 0x1000)) {
      return 0;
    }
    return 1;
  }
  u8 HasFractal() const { return variant10 != 0 ? 0 : desc->layer.fractal; }
  u8 HasFractalBump() const {
    return variant10 != 0 ? 0 : desc->selector.fractal_bump;
  }
  u8 HasPlantWind() const { return desc->selector.plant_wind; }
  u8 HasWindOnly() const { return desc->selector.wind_only; }
  // Copies in unk_0069c7c0.cpp only. Declaration order is emission order.
  bool HasLayerVertexFlag8() const {
    if (variant10 != 0 && desc->shadow_layers == 0) {
      return false;
    }
    return desc->vertex.has_diffuse;
  }
  bool HasSpecular() const {
    return variant10 == 0 ? desc->specular_tid > parameter : false;
  }
};
