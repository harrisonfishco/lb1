// The light tests of PC_SHADER_MATERIAL_FILTER. unk_006935c0.cpp holds their
// copies and writes them itself, in address order.
#pragma once

#include "shader_filter_unk.h"

inline u32 PC_SHADER_MATERIAL_FILTER::GetPointLightCount() const {
  return variant10 != 0 ? 0 : desc->point_lights;
}
inline u32 PC_SHADER_MATERIAL_FILTER::GetSpotLightCount() const {
  return variant10 != 0 ? 0 : desc->spot_lights;
}
inline u8 PC_SHADER_MATERIAL_FILTER::HasVtfNormal() const {
  return variant10 != 0 || variant16 != 0 ? 0 : desc->layer.vtf_normal;
}
inline u8 PC_SHADER_MATERIAL_FILTER::HasVertexFetch() const {
  return variant10 != 0 ? 0 : desc->layer.vertex_fetch;
}
inline u8 PC_SHADER_MATERIAL_FILTER::HasDapple() const {
  return variant10 != 0 ? 0 : desc->layer.dapple;
}
inline u8 PC_SHADER_MATERIAL_FILTER::SwizzlesNormalMaps() const {
  return desc->selector.swizzle_normal_maps;
}
