#pragma once
// gameapi/fade_unk.h: the screen fade classes (RTTI FadeBase, Fade, ...).
// Their ctors, dtors, GetFadeType and deleting dtors are in
// screen_unk.cpp, which defines the fade globals; the rest is in
// unk_006710a0.cpp. GetFadeType values from the PC vtables.

#include "../nu2api/nucore/common.h"
#include "fadesys_unk.h"
#include <stddef.h>

class FadeBase {
public:
  FadeBase();
  virtual ~FadeBase();
  virtual void Init(FADEINFO_s *info) = 0;
  virtual void InitFade() = 0;
  virtual void UpdateFade() = 0;
  virtual void DrawFade() = 0;
  virtual i32 GetFadeType() const = 0;

  FADEINFO_s *info; // 0x04
};

class Fade : public FadeBase {
public:
  Fade();
  virtual ~Fade();
  virtual void Init(FADEINFO_s *info);
  virtual void InitFade();
  virtual void UpdateFade();
  virtual void DrawFade();
  virtual i32 GetFadeType() const;
};

class BlackWipe : public Fade {
public:
  BlackWipe();
  virtual ~BlackWipe();
  virtual void Init(FADEINFO_s *info);
  virtual void InitFade();
  virtual void UpdateFade();
  virtual void DrawFade();
  virtual i32 GetFadeType() const;
};

class StillScreenWipe : public Fade {
public:
  StillScreenWipe();
  virtual ~StillScreenWipe();
  virtual void Init(FADEINFO_s *info);
  virtual void InitFade();
  virtual void UpdateFade();
  virtual void DrawFade();
  virtual i32 GetFadeType() const;
};

class CrossFade : public Fade {
public:
  CrossFade();
  virtual ~CrossFade();
  virtual void Init(FADEINFO_s *info);
  virtual void InitFade();
  virtual void UpdateFade();
  virtual void DrawFade();
  virtual i32 GetFadeType() const;
};

class BlackCrossFade : public Fade {
public:
  BlackCrossFade();
  virtual ~BlackCrossFade();
  virtual void Init(FADEINFO_s *info);
  virtual void InitFade();
  virtual void UpdateFade();
  virtual void DrawFade();
  virtual i32 GetFadeType() const;
};

class StillScreen : public Fade {
public:
  StillScreen();
  virtual ~StillScreen();
  virtual void Init(FADEINFO_s *info);
  virtual void InitFade();
  virtual void UpdateFade();
  virtual void DrawFade();
  virtual i32 GetFadeType() const;
};

class SpinWipe : public Fade {
public:
  SpinWipe();
  virtual ~SpinWipe();
  virtual void Init(FADEINFO_s *info);
  virtual void InitFade();
  virtual void UpdateFade();
  virtual void DrawFade();
  virtual i32 GetFadeType() const;
};
