#pragma once
// gameapi/fadesys_unk.h: the screen fade system (Mac: FadeSystem). Defined in
// screen_unk.cpp, methods in unk_006710d0.cpp.

#include "../nu2api/nucore/common.h"

class FadeBase;
struct FADETYPE;

struct FADEINFO_s {
  i32 mask;  // 0x00
  f32 fade;  // 0x04
  f32 rate;  // 0x08
  i32 busy;  // 0x0c
  u32 flags; // 0x10
};

// Starts with the FADEINFO_s handed to every fade.
struct FadeSystem : FADEINFO_s {
  void Init();
  void Update();
  void Draw();
  void SetStage(char stage);
  i32 AddFade(FadeBase *fade);
  i32 SetFade(FADETYPE const &type, u32 frames);

  FadeBase *fades[7]; // 0x14
  i32 current;        // 0x30
  i32 i34;            // 0x34
};

// GLOBAL: LEGOBATMAN 0x00a97d6c
extern FadeSystem FadeSys;
