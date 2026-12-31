// gameapi/menuoptions_unk.h: the options menu's copy of the settings, to see
// what changed.

#pragma once

#include "../nu2api/nucore/common.h"

struct Unk6bef70 {
  i32 f0, f4, f8, fc, f10, f14, f18, f1c, f20, f24;
  void Fill();
  void Apply();
  bool Differs();
};

extern Unk6bef70 g_unk00ad6294;
