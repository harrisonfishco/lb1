// batman/hirestexturemanager_unk.h: HiresTextureManager, the textures the
// interactive displays load (functions in unk_0067aa10.cpp, defined in
// unk_006000c0.cpp; file name unproven).
#pragma once
#include "../nu2api/nucore/common.h"

struct HiresTexture;
struct WORLDINFO_s;

class HiresTextureManager {
public:
  static void InitializePerm(variptr_u *buf, variptr_u *end);
  static void DumpLevel(WORLDINFO_s *world);
  static HiresTextureManager *FUN_00512f70(); // levels_unk.cpp
  i32 IsLoaded(char *name, WORLDINFO_s *world);
  i32 GetTexture_Internal(char *name, WORLDINFO_s *world);

  // GLOBAL: LEGOBATMAN 0x00ad2d78
  static HiresTextureManager m_oSingleton;

  HiresTexture *textures[0x10]; // 0x00
};
