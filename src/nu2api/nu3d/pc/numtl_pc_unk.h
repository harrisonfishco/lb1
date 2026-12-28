// Declarations numtl_pc_unk.cpp shares with numtl_unk.cpp.
#pragma once

#include "../../nucore/common.h"
#include "../nudisplaylist_unk.h"

struct UnkAnimMtl {
  char pad[0x1d0];
  f32 animation_offsets[4][2];
};
struct UnkAnimGScene {
  char pad[0x158];
  i32 shader_texture_animation_enabled;
};
struct UnkAnimDisplay {
  char pad[0x4c];
  i32 material_count;
  UnkAnimMtl **display_materials;
  char pad2[0x24];
  UnkAnimGScene *gscene;
};
// GLOBAL: LEGOBATMAN 0x029f4018
extern UnkAnimSceneList PCDisplaySceneList;

struct MtlShaderDescBlob {
  u32 flags;
  i32 diffuse_map_ids[4];
  u32 diffuse_colours[4];
  f32 default_scale;
  u8 pad28[0x13c - 0x28];
  u32 vertex_format;
  u8 pad140[0x1b8 - 0x140];
  u32 layer_flags;
  u8 pad1bc[0x208 - 0x1bc];
};
struct MtlColourView {
  char pad0[0x54];
  f32 r, g, b;
  char pad60[0xb4 - 0x60];
  MtlShaderDescBlob desc;
};

void NuMtlSetShaderDesc(MtlColourView *mtl, MtlShaderDescBlob *src);
