// The vertex tests of PC_SHADER_MATERIAL_FILTER. unk_00693240.cpp holds their
// copies and writes them itself, in address order.
#pragma once

#include "shader_filter_unk.h"

inline bool PC_SHADER_MATERIAL_FILTER::HasVertexRaw() const {
  return desc->vertex.raw;
}
inline bool PC_SHADER_MATERIAL_FILTER::HasVertexSkin() const {
  return (desc->vertex.skin_a || desc->vertex.skin_b) && !desc->vertex.skin_alt;
}
inline bool PC_SHADER_MATERIAL_FILTER::HasVertexSkinAlt() const {
  return (desc->vertex.skin_a || desc->vertex.skin_b) && desc->vertex.skin_alt;
}
inline bool PC_SHADER_MATERIAL_FILTER::HasVertexGroup() const {
  return desc->vertex.group;
}
inline bool PC_SHADER_MATERIAL_FILTER::HasWaterCoefAmplitude() const {
  return desc->vertex.water;
}
inline bool PC_SHADER_MATERIAL_FILTER::HasVertexPlant() const {
  return desc->vertex.plant;
}
inline u8 PC_SHADER_MATERIAL_FILTER::HasPrelightFx() const {
  return variant10 != 0 || variant16 != 0 ? 0 : desc->layer.prelight_fx;
}
