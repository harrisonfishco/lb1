// batman/interactivedisplaymanager_unk.h: InteractiveDisplayManager, the list
// of the level's displays (functions in unk_006000c0.cpp; Mac: the tail of
// InteractiveDisplay.cpp; file name unproven).
#pragma once
#include "../nu2api/nucore/common.h"

class InteractiveDisplay;
struct WORLDINFO_s;
struct nuvec_s;

class InteractiveDisplayManager {
public:
  InteractiveDisplayManager();
  static void AddDisplay(InteractiveDisplay *display);
  static void InitializeLevel(WORLDINFO_s *world);
  static void ActivateLevel(WORLDINFO_s *world);
  static void DumpLevel(WORLDINFO_s *world);
  void UpdateInputs();
  void UpdateInternal(f32 dt);
  static InteractiveDisplay *GetTransitioningDisplay();
  static InteractiveDisplay *GetCameraTarget();
  void UpdateCamera_Internal(nuvec_s &pos, nuvec_s &target);
  static InteractiveDisplay *IsDisplayOfClassInteractiveMode(char const *name);
  static i32 NumDisplaysOfClassRegistered(char const *name);
  static InteractiveDisplay *GetDisplayOfClass(char const *name, i32 index);
  static InteractiveDisplay *IsDisplayOfClassPresent(char const *name);
  static void Render(i32 scene);
  static void InitializePerm(variptr_u *buf, variptr_u *end);
  static InteractiveDisplay *IsDisplayOfClassRegistered(char const *name);

  // Defined in credits_unk.cpp.
  // GLOBAL: LEGOBATMAN 0x00aca638
  static InteractiveDisplayManager m_oSingleton;

  InteractiveDisplay *displays[16]; // 0x00
  i32 count;                        // 0x40
  f32 time;                         // 0x44
  f32 f48;                          // 0x48
  f32 f4c;                          // 0x4c
  f32 f50;                          // 0x50
  i32 i54;                          // 0x54, confirm pressed
  i32 i58;                          // 0x58, cancel pressed
  i32 level_load_render;            // 0x5c
  i32 i60;                          // 0x60
};
