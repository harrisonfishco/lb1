// batman/dynamicmaterialmanager_unk.h: DynamicMaterialManager, the materials
// the interactive displays share (functions in unk_0067a810.cpp, defined in
// unk_006000c0.cpp; file name unproven).
#pragma once
#include "../nu2api/nucore/common.h"

struct numtl_s;

class DynamicMaterialManager {
public:
  static void InitializePerm(variptr_u *buf, variptr_u *end);
  static u32 StringToHash(char const *str);
  static i32 IsDynamicMaterial(numtl_s *mtl);
  numtl_s *GetMaterial(char const *a, char const *b, i32 plane);

  // GLOBAL: LEGOBATMAN 0x00ad2af8
  static DynamicMaterialManager m_oSingleton;

  numtl_s *mtls[0x20]; // 0x000
  u32 b[0x40];         // 0x080
  u32 c[0x40];         // 0x180
};
