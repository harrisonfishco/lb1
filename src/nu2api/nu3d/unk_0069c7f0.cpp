// nu2api/nu3d, file unknown: HLSLShaderBuilder (RTTI vtable 0x86f85c; Mac
// HLSLShaderBuilder::*), buildHeader overloads.

#include "../../batman/pcsettings_unk.h"
#include "../../gameapi/emptystring_unk.h"
#include "../nu2api_types.h"
#include "../nucore/common.h"
#include "../nucore/numem.h"
#include "../numath/nuinline_unk.h"
#include "pc/pc_types.h"
#include "shader_builder_unk.h"
#include "shader_filter_light_unk.h"
#include "shader_filter_vertex_unk.h"
#include <stdio.h>
#include <string.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0069ae20
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

#define SHADER_FILTER_LAYER_BIT(filter, bit)                                   \
  ((filter)->variant10 == 0 ? ((filter)->desc->layer_flags >> (bit)) & 1 : 0)

struct LayerCheck {
  bool Check(i32 idx);
};

// FUNCTION: LEGOBATMAN 0x0069ae40
bool PC_SHADER_MATERIAL_FILTER::LacksVariantAndLayerFlag12() const {
  i32 flagged =
      variant10 != 0 || variant16 != 0 || (desc->layer_flags & 0x1000) != 0;
  return (u8)flagged == 0;
}

struct numtl_s;

class ShaderCompilerParser { // size 0x45c
public:
  ShaderCompilerParser();
  ~ShaderCompilerParser();
  void SetIncludeDirectories(const char *src);
  ShaderParserNode *Parse(ShaderCompilerBufferAllocator *input, i32 offset,
                          u8 emit, VirtualStackAllocator *memory);

  u8 data[0x45c];
};

extern "C" struct NUDATHDR *NuDatGet(void);
extern "C" void *NuDatSet(void *header);
int NuFileOpen(char *path, int mode);
__int64 NuFileOpenSize(int id);
int NuFileRead(int file, void *buf, int size);
void NuFileClose(int file);
bool ShaderNextDirectory(const char *list, i32 *position, char *entry);
// Stand-in for 0x0069a950 (unk_00699f00.cpp), an empty debug print: an
// extern declaration gives another argument order.
static void Unk_0069a950(...) {}

class HLSLShaderBuilder : public ShaderBuilderGen {
public:
  // MSVC lays overloaded virtuals out in reverse: desc is slot 5, filter 6.
  virtual void buildHeader(ShaderMtlDescFilter const *filter,
                           PreInterpretor &interp);
  virtual void buildHeader(nushadermtldesc_s const *desc,
                           PreInterpretor &interp);
};

// FUNCTION: LEGOBATMAN 0x0069ae80
bool ShaderBuilderGen::compileInto(const char *src, i32 len) {
  parsed_source = loadShaderGraphFromString(src, len, &source_buffer, 0x10400,
                                            &parser_memory);
  return parsed_source != 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_compiler.cpp
// FUNCTION: LEGOBATMAN 0x0069aec0
ShaderParserNode *
ShaderBuilderGen::ParseFile(const char *filename,
                            ShaderCompilerBufferAllocator *input, i32 offset,
                            VirtualStackAllocator *memory) {
  char directory[0x100];
  char path[0x100];
  i32 position = 0;
  int file = 0;
  void *dat = NuDatGet();
  i32 size;
  NuDatSet(0);
  do {
    if (!ShaderNextDirectory(include_directories, &position, directory)) {
      break;
    }
    sprintf(path, "%s\\%s", directory, filename);
    file = NuFileOpen(path, 0);
  } while (file == 0);
  NuDatSet(dat);
  if (file == 0) {
    Unk_0069a950(path, include_directories);
  }
  size = (i32)NuFileOpenSize(file);
  if (size <= 0) {
    Unk_0069a950();
    return 0;
  }
  input->Clear();
  // SetLength, which this caller has inline
  i32 length = offset + size;
  if (input->capacity < length) {
    input->Resize(length);
  }
  input->length = length;
  NuFileRead(file, input->GetData() + offset, size);
  NuFileClose(file);
  memset(input->GetData(), ' ', offset);
  for (i32 i = 0; i < offset; i += 100) {
    input->GetData()[i] = '\n';
  }
  ShaderCompilerParser parser;
  parser.SetIncludeDirectories(directory);
  return parser.Parse(input, offset, 1, memory);
}

// The filter overload, called non-virtually from HLSLShaderBuilder's
// (0x69c830): describes the material to the shader preprocessor.
// FUNCTION: LEGOBATMAN 0x0069b0a0
void ShaderBuilderGen::buildHeader(ShaderMtlDescFilter const *filter_,
                                   PreInterpretor &interp) {
  PC_SHADER_MATERIAL_FILTER *filter = (PC_SHADER_MATERIAL_FILTER *)filter_;
  const PC_SHADER_MATERIAL_DESC *desc = filter->desc;
  u8 used_uvs[4] = {0, 0, 0, 0};
  const char *uv_functions[4] = {"FUNC_UVSET_0", "FUNC_UVSET_1", "FUNC_UVSET_2",
                                 "FUNC_UVSET_3"};
  const char *uv_names[4] = {"varying_uvSet0", "varying_uvSet1",
                             "varying_uvSet2", "varying_uvSet3"};
  const char *vertex_uvs[4] = {"vs_uvSet0", "vs_uvSet1", "vs_uvSet2",
                               "vs_uvSet3"};
  const char *combine[5] = {"DISABLE", "COMBINE_OVER", "COMBINE_ADD",
                            "COMBINE_SUBTRACT", "COMBINE_MULTIPLY"};
  const char *numbers[17] = {"0", "1",  "2",  "3",  "4",  "5",  "6",  "7", "8",
                             "9", "10", "11", "12", "13", "14", "15", "16"};
  const i32 profile = interp.profile;
  if (profile == 4) {
    interp.addSymbol("VERTEX_SHADER_VERSION", "30", false);
    interp.addSymbol("PIXEL_SHADER_VERSION", "30", false);
  } else if (profile == 3) {
    interp.addSymbol("VERTEX_SHADER_VERSION", "21", false);
    interp.addSymbol("PIXEL_SHADER_VERSION", "21", false);
  } else if (profile == 2) {
    interp.addSymbol("VERTEX_SHADER_VERSION", "20", false);
    interp.addSymbol("PIXEL_SHADER_VERSION", "20", false);
  } else if (profile == 1) {
    interp.addSymbol("VERTEX_SHADER_VERSION", "11", false);
    interp.addSymbol("PIXEL_SHADER_VERSION", "11", false);
  } else {
    interp.addSymbol("VERTEX_SHADER_VERSION", "0", false);
    interp.addSymbol("PIXEL_SHADER_VERSION", "0", false);
  }
  interp.addSymbol("BUILD_EFFECT", NULL, false);
  if (filter->IsAlphaBlended()) {
    interp.addSymbol("ALPHA_BLENDED", NULL, false);
  }
  if (!filter->IsVariantOrLayerFlag12() && !filter->HasPrelightFx()) {
    interp.addSymbol("INCORPORATE_VERTEX_COLOURS", NULL, false);
  }
  bool nvidia_profile =
      profile == 4 && g_d3dCoreGrab.identifier.vendor_id == 0x10de;
  interp.addSymbol("BACKBUFFER_INVERTED", NULL, false);
  if (g_d3dCoreGrab.identifier.vendor_id == 0x1002) {
    interp.addSymbol("ATI", NULL, false);
  }
  interp.addSymbol("ADJUSTED_LIGHTING_SUPPORTED", NULL, false);
  if (filter->HasVtfNormal()) {
    used_uvs[desc->sampler_indices[5] - 1] = 1;
    interp.addSymbol(uv_functions[desc->sampler_indices[5] - 1],
                     "UVSET_ANIMATION", false);
    interp.addSymbol("VTF_NORMAL_UVSET", uv_names[desc->sampler_indices[5] - 1],
                     true);
    interp.addSymbol("FUNC_fs_computeVTFNormal", "VTF_SURFACE_NORMAL_MAP",
                     false);
  }
  if (filter->HasLego()) {
    interp.addSymbol("LEGO", NULL, false);
  }
  if (nvidia_profile) {
    if (filter->HasWind() && filter->HasVertexPlant()) {
      if (filter->HasCarPaint()) {
        interp.addSymbol("FUNC_pipePosition", "VERTEX_TRANSFORM_PLANT2", false);
      } else {
        interp.addSymbol("FUNC_pipePosition", "VERTEX_TRANSFORM_PLANT", false);
      }
      interp.addSymbol("WIND", NULL, false);
    }
    if (filter->HasPlantWind() && filter->HasVertexPlant()) {
      interp.addSymbol("FUNC_pipePosition", "VERTEX_TRANSFORM_PLANT2", false);
      interp.addSymbol("WIND", NULL, false);
    }
    if (filter->HasWindOnly() && filter->HasVertexPlant()) {
      interp.addSymbol("WIND", NULL, false);
    }
  }
  if (filter->HasVertexFastBlend()) {
    interp.addSymbol("FUNC_pipePosition", "VERTEX_FAST_BLEND", false);
  } else if (nvidia_profile && filter->HasVertexFetch()) {
    used_uvs[desc->sampler_indices[5] - 1] = 1;
    interp.addSymbol(uv_functions[desc->sampler_indices[5] - 1],
                     "UVSET_ANIMATION", false);
    interp.addSymbol("VERTEX_FETCH_UVSET",
                     vertex_uvs[desc->sampler_indices[5] - 1], true);
    interp.addSymbol("FUNC_pipePosition", "VERTEX_FETCH_DISPLACEMENT", false);
  } else if (filter->HasRefractedGlass() && filter->HasVertexSkin()) {
    interp.addSymbol("FUNC_pipePosition",
                     "VERTEX_TRANSFORM_REFRACTED_GLASS_SKINNING", false);
    interp.addSymbol("FUNC_computeNormal", "VERTEX_TRANSFORM_SKINNING", false);
    interp.addSymbol("FUNC_computeTangent", "VERTEX_TRANSFORM_SKINNING", false);
  } else if (filter->HasRefractedGlass() || filter->HasRefractedGlassSm11()) {
    interp.addSymbol("FUNC_pipePosition", "VERTEX_TRANSFORM_REFRACTED_GLASS",
                     false);
  } else if (filter->HasWater()) {
    interp.addSymbol("FUNC_pipePosition", "VERTEX_TRANSFORM_WATER", false);
  } else if (filter->HasVertexRaw()) {
    interp.addSymbol("FUNC_pipePosition", "VERTEX_RAW", false);
  } else if (filter->HasVertexSkin()) {
    interp.addSymbol("FUNC_pipePosition", "VERTEX_TRANSFORM_SKINNING", false);
    interp.addSymbol("FUNC_computeNormal", "VERTEX_TRANSFORM_SKINNING", false);
    interp.addSymbol("FUNC_computeTangent", "VERTEX_TRANSFORM_SKINNING", false);
  } else if (filter->HasVertexSkinAlt()) {
    interp.addSymbol("FUNC_pipePosition", "VERTEX_TRANSFORM_SKINNING", false);
    interp.addSymbol("FUNC_computeNormal", "VERTEX_TRANSFORM_SKINNING", false);
    interp.addSymbol("FUNC_computeTangent", "VERTEX_TRANSFORM_SKINNING", false);
  }
  if (filter->HasVertexGroup()) {
    interp.addSymbol("VERTEX_GROUP", NULL, false);
  }
  if (filter->HasWaterCoefAmplitude()) {
    interp.addSymbol("FUNC_WATERCOEF", "WATERCOEF_AMPLITUDE", true);
  }
  if (SHADER_FILTER_LAYER_BIT(filter, 1)) {
    used_uvs[desc->sampler_indices[0] - 1] = 1;
    interp.addSymbol("SURFACE_UVSET", uv_names[desc->sampler_indices[0] - 1],
                     true);
    interp.addSymbol("SURFACE_TYPE", "SURFACE_PARALLAX_MAP", false);
  } else if (SHADER_FILTER_LAYER_BIT(filter, 0)) {
    used_uvs[desc->sampler_indices[0] - 1] = 1;
    interp.addSymbol("SURFACE_UVSET", uv_names[desc->sampler_indices[0] - 1],
                     true);
    interp.addSymbol("SURFACE_TYPE", "SURFACE_NORMAL_MAP", false);
  } else {
    interp.addSymbol("SURFACE_TYPE", "SURFACE_SMOOTH", false);
  }
  if (SHADER_FILTER_LAYER_BIT(filter, 1) &&
      filter->desc->lightmap_tids[1] > filter->parameter) {
    interp.addSymbol("SURFACE_TYPE2", "SURFACE_PARALLAX_MAP", false);
    interp.addSymbol("LAYER1_UVSET", uv_names[desc->sampler_indices[2] - 1],
                     true);
  } else if (SHADER_FILTER_LAYER_BIT(filter, 0) &&
             filter->desc->lightmap_tids[1] > filter->parameter) {
    interp.addSymbol("SURFACE_TYPE2", "SURFACE_NORMAL_MAP", false);
    interp.addSymbol("LAYER1_UVSET", uv_names[desc->sampler_indices[2] - 1],
                     true);
  } else {
    interp.addSymbol("SURFACE_TYPE2", "SURFACE_SMOOTH", false);
  }
  if (filter->HasLayerVertexFlag8()) {
    interp.addSymbol("LAYER0_COLORSET", "0", false);
  }
  if (filter->HasLayer(0)) {
    interp.addSymbol("COMBINE_OP_0", "COMBINE_BASE", false);
    if (((LayerCheck *)filter)->Check(0)) {
      interp.addSymbol("LAYER0_UVSET", "varying_uvSet0", true);
      used_uvs[0] = 1;
      if (filter->desc->extra_texture > 0 &&
          filter->desc->environment_texture > 0) {
        interp.addSymbol("TEXTURE_ANIMATION_MAP", NULL, false);
      }
    } else {
      interp.addSymbol("LAYER0_DIFFUSEENABLE", NULL, false);
    }
  }
  if (filter->HasLayer(1)) {
    interp.addSymbol("COMBINE_OP_1", combine[desc->blend_ops[0]], true);
    if ((u8)filter->HasEnoughLayers(1)) {
      interp.addSymbol("LAYER1_ALPHA", NULL, false);
      interp.addSymbol("LAYER1_COLORSET", "varying_colorSet1", true);
    }
    if (((LayerCheck *)filter)->Check(1)) {
      interp.addSymbol("LAYER1_UVSET", uv_names[desc->sampler_indices[2] - 1],
                       true);
      used_uvs[desc->sampler_indices[2] - 1] = 1;
    } else {
      interp.addSymbol("LAYER1_DIFFUSEENABLE", NULL, false);
    }
  }
  if (filter->HasLayer(2)) {
    interp.addSymbol("COMBINE_OP_2", combine[desc->blend_ops[1]], true);
    if ((u8)filter->HasEnoughLayers(2)) {
      interp.addSymbol("LAYER2_ALPHA", NULL, false);
      interp.addSymbol("LAYER1_COLORSET", "varying_colorSet1", true);
    }
    if (((LayerCheck *)filter)->Check(2)) {
      interp.addSymbol("LAYER2_UVSET", uv_names[desc->sampler_indices[3] - 1],
                       true);
      used_uvs[desc->sampler_indices[3] - 1] = 1;
    } else {
      interp.addSymbol("LAYER2_DIFFUSEENABLE", NULL, false);
    }
  }
  if (filter->HasLayer(3)) {
    interp.addSymbol("COMBINE_OP_3", combine[desc->blend_ops[2]], true);
    if ((u8)filter->HasEnoughLayers(3)) {
      interp.addSymbol("LAYER3_ALPHA", NULL, false);
      interp.addSymbol("LAYER1_COLORSET", "varying_colorSet1", true);
    }
    if (((LayerCheck *)filter)->Check(3)) {
      interp.addSymbol("LAYER3_UVSET", uv_names[desc->sampler_indices[4] - 1],
                       true);
      used_uvs[desc->sampler_indices[4] - 1] = 1;
    } else {
      interp.addSymbol("LAYER3_DIFFUSEENABLE", NULL, false);
    }
  }
  if (filter->HasSmoothSpecular()) {
    interp.addSymbol("SMOOTH_SPECULAR", NULL, false);
  }
  if (filter->HasDiffuseEnv() && filter->HasDiffuseEnvSpecular()) {
    interp.addSymbol("DIFFUSE_ENV_SPECULAR", NULL, false);
    if (filter->HasDiffuseEnvFresnel()) {
      interp.addSymbol("DIFFUSE_ENV_FRESNEL", NULL, false);
    }
  }
  if (!filter->IsVariantOrLayerFlag12()) {
    if (filter->HasDiffuseEnv()) {
      interp.addSymbol("DIFFUSE_ENV", NULL, false);
    }
    if (filter->ModulatesAmbient()) {
      interp.addSymbol("MODULATE_AMB_INC", NULL, false);
    }
    if (filter->HasGooch()) {
      interp.addSymbol("LIGHTING_STAGE", "LIGHTING_GOOCH", false);
    } else if (filter->HasAniso()) {
      interp.addSymbol("LIGHTING_STAGE", "LIGHTING_ANISO", false);
      if (filter->HasAnisoFlip()) {
        interp.addSymbol("ANISO_FLIP", NULL, false);
      }
    } else if (!filter->HasNoExtraLighting()) {
      if (filter->HasPhong()) {
        interp.addSymbol("LIGHTING_STAGE", "LIGHTING_PHONG", false);
      } else {
        interp.addSymbol("LIGHTING_STAGE", "LIGHTING_LAMBERT", false);
      }
    }
  } else if (filter->HasPrelightFx()) {
    interp.addSymbol("PRELIGHT_FX", NULL, false);
    if (filter->HasPhong() || filter->HasAniso()) {
      interp.addSymbol("PRELIGHT_FX_LIVE_SPECULAR", NULL, false);
    }
    if (filter->HasGooch()) {
      interp.addSymbol("LIGHTING_STAGE", "DISABLE", false);
    } else if (filter->HasAniso()) {
      interp.addSymbol("LIGHTING_STAGE", "LIGHTING_ANISO", false);
      if (filter->HasAnisoFlip()) {
        interp.addSymbol("ANISO_FLIP", NULL, false);
      }
    } else if (filter->HasPhong()) {
      interp.addSymbol("LIGHTING_STAGE", "LIGHTING_PHONG", false);
    } else {
      interp.addSymbol("LIGHTING_STAGE", "LIGHTING_LAMBERT", false);
    }
  } else {
    interp.addSymbol("LIGHTING_STAGE", "DISABLE", false);
  }
  if (filter->HasCarPaint() && !filter->HasWind() &&
      !filter->HasSmoothLightmap()) {
    interp.addSymbol("CAR_PAINT", NULL, false);
  }
  interp.addSymbol("LIGHTING_LIGHTS_COUNT", "3", false);
  if (filter->GetPointLightCount()) {
    interp.addSymbol("DYNAMIC_POINT_LIGHTS", NULL, false);
    interp.addSymbol("g_pointLightCount", numbers[filter->GetPointLightCount()],
                     true);
  }
  if (filter->GetSpotLightCount()) {
    interp.addSymbol("DYNAMIC_SPOT_LIGHTS", NULL, false);
    interp.addSymbol("g_spotLightCount", numbers[filter->GetSpotLightCount()],
                     true);
  }
  if (filter->HasSmoothLightmap() || (u8)filter->HasSharpLightmap()) {
    if (profile == 1) {
      if (desc->selector.lightmap_uv_set <= 0) {
        interp.addSymbol("LIGHTMAP_UVSET", uv_names[desc->lightmap_uv - 1],
                         true);
        used_uvs[desc->lightmap_uv - 1] = 1;
      } else {
        interp.addSymbol("LIGHTMAP_UVSET",
                         uv_names[desc->selector.lightmap_uv_set], true);
        used_uvs[desc->selector.lightmap_uv_set] = 1;
      }
    } else {
      interp.addSymbol("LIGHTMAP_UVSET", uv_names[desc->lightmap_uv - 1], true);
    }
    bool smooth = false;
    if ((u8)filter->HasSharpLightmap() && !g_PCSettings.use_hires) {
      smooth = true;
    }
    if (filter->HasSmoothLightmap() || smooth) {
      interp.addSymbol("LIGHTMAP_STAGE", "LIGHTMAP_SMOOTH", false);
    } else if ((u8)filter->HasSharpLightmap()) {
      interp.addSymbol("LIGHTMAP_STAGE", "LIGHTMAP_DIRECTIONAL", false);
    }
  } else {
    interp.addSymbol("LIGHTMAP_STAGE", "DISABLE", false);
  }
  bool environment = false;
  if (filter->HasEnvmapCube() || filter->HasLego() ||
      filter->HasRefractedGlass() || filter->HasRefractedGlassSm11()) {
    environment = true;
    if (profile <= 1) {
      interp.addSymbol("ENVMAP_STAGE", "ENVMAP_CUBE_SM11", false);
    } else {
      interp.addSymbol("ENVMAP_STAGE", "ENVMAP_CUBE", false);
    }
    if (filter->HasRefractedGlass() || filter->HasRefractedGlassSm11()) {
      interp.addSymbol("SPECULAR_STAGE", "SPECULAR_PHONG", false);
    }
  } else if (filter->HasShinemap()) {
    environment = true;
    interp.addSymbol("ENVMAP_STAGE", "PS2_SHINEMAP", false);
  } else if ((u8)filter->HasEnvmapShinemap()) {
    environment = true;
    interp.addSymbol("ENVMAP_STAGE", "ENVMAP_SPHERE", false);
  }
  bool lighting = filter->HasPhong() || filter->HasAniso() ||
                  filter->HasNoExtraLayer() || filter->HasNoExtraLighting() ||
                  filter->HasDiffuseEnvFresnel() ||
                  filter->HasDiffuseEnvSpecular();
  if (environment || lighting) {
    if (profile != 1) {
      interp.addSymbol("REFLECTIVITY_STAGE", NULL, false);
    }
    if (filter->HasSpecular()) {
      interp.addSymbol("SPECULAR_UVSET", uv_names[desc->sampler_indices[1] - 1],
                       true);
      used_uvs[desc->sampler_indices[1] - 1] = 1;
    } else {
      interp.addSymbol("SPECULAR_SPECULARENABLE", NULL, false);
    }
    if (SHADER_FILTER_LAYER_BIT(filter, 20) &&
        filter->desc->lightmap_tids[0] > filter->parameter) {
      interp.addSymbol("REFLECTIVITY_STAGE2", NULL, false);
      interp.addSymbol("LAYER1_UVSET", uv_names[desc->sampler_indices[2] - 1],
                       true);
    } else if (SHADER_FILTER_LAYER_BIT(filter, 20) &&
               filter->desc->lightmap_tids[0] <= filter->parameter) {
      interp.addSymbol("REFLECTIVITY_STAGE2", NULL, false);
      interp.addSymbol("SPECULAR_SPECULARENABLE2", NULL, false);
    }
  }
  if ((filter->HasFresnelCentreAlpha() || filter->HasFresnelFinAlpha() ||
       environment || lighting || filter->HasRefraction()) &&
      filter->HasFresnel()) {
    interp.addSymbol("FRESNEL_STAGE", "YES", false);
  } else {
    interp.addSymbol("FRESNEL_STAGE", "DISABLE", false);
  }
  if (filter->HasFresnelEdgeAlpha()) {
    interp.addSymbol("FRESNEL_EDGE_ALPHA", NULL, false);
  }
  if (filter->HasFresnelFinAlpha()) {
    interp.addSymbol("FRESNEL_FIN_ALPHA", NULL, false);
  }
  if (filter->HasFresnelCentreAlpha()) {
    interp.addSymbol("FRESNEL_CENTRE_ALPHA", NULL, false);
  }
  if (filter->HasRefraction()) {
    if (filter->HasWater()) {
      if (profile == 1) {
        interp.addSymbol("REFRACTION_STAGE", "REFRACTION_WATER_SM11", false);
      } else {
        interp.addSymbol("REFRACTION_STAGE", "REFRACTION_WATER", false);
      }
    } else if (filter->HasRefractedGlass()) {
      interp.addSymbol("REFRACTION_STAGE", "REFRACTION_GLASS", false);
    } else if (filter->HasRefractedGlassSm11()) {
      interp.addSymbol("REFRACTION_STAGE", "REFRACTION_GLASS_SM11", false);
    } else {
      interp.addSymbol("REFRACTION_STAGE", "REFRACTION_DEFAULT", false);
    }
    interp.addSymbol("HORIZONTAL_ONLY_REFRACTION", NULL, false);
  } else {
    interp.addSymbol("REFRACTION_STAGE", "DISABLE", false);
  }
  i32 uv_count = 0;
  for (i32 i = 0; i < 4; ++i) {
    if (used_uvs[i]) {
      interp.addSymbol(uv_functions[i], "UVSET_ANIMATION", false);
      uv_count = i + 1;
    }
  }
  interp.addSymbol("UVSET_COUNT", numbers[uv_count], false);
  if (!(u8)filter->ReceivesShadow()) {
    interp.addSymbol("DONT_RECEIVE_SHADOW", NULL, false);
  }
  if (filter->deferred_path) {
    interp.addSymbol("DEFERRED_MATERIAL", NULL, false);
    interp.addSymbol("ALBEDO_OUTPUT", "2", true);
  }
  if (filter->normal_path) {
    interp.addSymbol("NORMAL_OUTPUT", "1", true);
    if (!(filter->desc->vertex_flags & 0xc)) {
      interp.addSymbol("NORMAL_OUTPUT_IS_NULL", NULL, false);
    }
  }
  if (filter->HasSmoothLightmap() || (u8)filter->HasSharpLightmap() ||
      filter->HasPrelightFx() || filter->IsVariantOrLayerFlag12()) {
    interp.addSymbol("DONT_SELF_SHADOW", NULL, false);
  }
  if (filter->motion_path) {
    interp.addSymbol("MOTION_OUTPUT", "2", true);
  }
  if (filter->depth_path) {
    interp.addSymbol("DEPTHRT_OUTPUT", "3", true);
  }
  if (filter->blended_path) {
    interp.addSymbol("MRT_ALPHABLEND", NULL, false);
  }
  if (filter->variant10) {
    interp.addSymbol("RENDER_FOR_SHADOW", NULL, false);
    interp.addSymbol("DEPTHRT_OUTPUT", "0", true);
  }
  interp.addSymbol("RENDER_TARGET_COUNT",
                   numbers[filter->target_count < 1 ? 1 : filter->target_count],
                   true);
  if (filter->motion_path &&
      (filter->HasVertexSkin() || filter->HasVertexSkinAlt())) {
    interp.addSymbol("HACK_MOTION_VECTOR_NULL", NULL, false);
  }
  interp.addSymbol("COLOR_FACTOR", "1.0", true);
  if (!filter->HasVertexRaw() && filter->variant10 == 0 && profile != 1) {
    interp.addSymbol("FOG_STAGE", "FOG_VERTEX_PLANAR_EXPONENTIAL2", false);
  }
  if (filter->FlipsParallax()) {
    interp.addSymbol("FLIP_PARALLAX", NULL, false);
  }
  if (filter->HasDapple()) {
    interp.addSymbol("DAPPLE", NULL, false);
  }
  if (filter->HasFractal()) {
    interp.addSymbol("FRACTAL", NULL, false);
    if (g_d3dCoreGrab.identifier.vendor_id != 0x1002 &&
        filter->HasFractalBump()) {
      interp.addSymbol("FRACTAL_BUMP", NULL, false);
    }
  }
  interp.addSymbol("_WINPC", NULL, false);
  if (filter->SwizzlesNormalMaps()) {
    interp.addSymbol("SWIZZLE_NORMAL_MAPS", NULL, false);
  }
  interp.addSymbol("SWIZZLE_PARALLAX_MAPS", NULL, false);
  interp.addSymbol("PACKED_NORMAL", NULL, false);
  interp.addSymbol("PACKED_TANGENT", NULL, false);
  interp.addSymbol("PACKED_TANGENT2", NULL, false);
  interp.addSymbol("PACKED_VECTOR", NULL, false);
  interp.addSymbol("SKIN_WORLD", NULL, false);
}

// FUNCTION: LEGOBATMAN 0x0069c710
bool ShaderBuilderGen::LoadFile(const char *name) {
  parsed_source = ParseFile(name, &source_buffer, 0x10400, &parser_memory);
  return parsed_source != NULL;
}

struct ShaderBlob;

struct ShaderBlobVtbl {
  void *pad[2];
  void(__stdcall *Release)(ShaderBlob *self);
  void *(__stdcall *GetData)(ShaderBlob *self);
  i32(__stdcall *GetSize)(ShaderBlob *self);
};

struct ShaderBlob {
  ShaderBlobVtbl *vtbl;
};

struct ShaderCompiler;

struct ShaderCompilerVtbl {
  void *pad[2];
  void(__stdcall *Release)(ShaderCompiler *self);
  void *pad2[56];
  void(__stdcall *Run)(ShaderCompiler *self, i32 a, ShaderBlob **out, i32 b);
};

struct ShaderCompiler {
  ShaderCompilerVtbl *vtbl;
};

extern "C" i32 __stdcall D3DXCreateBuffer(u32 size, ShaderBlob **out);
extern "C" i32 __stdcall D3DXCreateEffectCompiler(const char *src, u32 len,
                                                  const void *defines,
                                                  void *include, u32 flags,
                                                  ShaderCompiler **compiler,
                                                  ShaderBlob **errors);

// FUNCTION: LEGOBATMAN 0x0069c750
i32 __stdcall ShaderBlob_Compile(const char *src, i32 len, void *dest,
                                 i32 unused) {
  ShaderBlob *blob;
  ShaderCompiler *compiler;
  D3DXCreateBuffer(0x80, &blob);
  D3DXCreateEffectCompiler(src, len, 0, 0, 0, &compiler, 0);
  compiler->vtbl->Run(compiler, 0, &blob, 0);
  i32 size = blob->vtbl->GetSize(blob);
  NuMemCpy(dest, blob->vtbl->GetData(blob), size);
  blob->vtbl->Release(blob);
  if (compiler)
    compiler->vtbl->Release(compiler);
  return size;
}

// FUNCTION: LEGOBATMAN 0x0069c7f0
void HLSLShaderBuilder::buildHeader(nushadermtldesc_s const *desc,
                                    PreInterpretor &interp) {
  ShaderMtlDescFilter filter(desc, 0, 0, 0);
  buildHeader(&filter, interp);
}

// FUNCTION: LEGOBATMAN 0x0069c830
void HLSLShaderBuilder::buildHeader(ShaderMtlDescFilter const *filter,
                                    PreInterpretor &interp) {
  ShaderBuilderGen::buildHeader(filter, interp);
  interp.addSymbol("BUILD_VERTEX_SHADER", 0, false);
  interp.addSymbol("BUILD_PIXEL_SHADER", 0, false);
  interp.addSymbol("HLSL_LANGUAGE", 0, false);
  interp.addSymbol("COLOR_FACTOR", "2.0", true);
}
