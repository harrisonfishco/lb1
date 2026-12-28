// batman/, file unknown: InteractiveDisplayManager (Mac: the tail of
// InteractiveDisplay.cpp), 0x6000c0..0x6009c0.

#include "../gameapi/emptystring_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "interactivedisplaymanager_unk.h"
#include <string.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00600050
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00600070
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x00600090
static void NuPrimPushCoordSystemInline(i32 cs);
// FUNCTION: LEGOBATMAN 0x006000a0
static void NuPrimPopCoordSystemInline(void);

struct WORLDINFO_s;
struct nuvec_s;
union variptr_u;

// Slot order from the PC vtable at 0x0085d75c (src/batman/unk_004f6ca0.cpp).
#include "interactivedisplay_unk.h"

// GLOBAL: LEGOBATMAN 0x00ab093c
extern i32 Paused;

i32 NuRndrBeginScene(i32 flags);
void NuRndrEndScene();
void FUN_006ef3d0(i32 cs); // Mac: NuPrimSetCoordinateSystem at this spot

// GLOBAL: LEGOBATMAN 0x029dcd40
extern i32 g_unk029dcd40; // coordinate-system stack depth
// GLOBAL: LEGOBATMAN 0x00b0bab8
extern i32 g_unk00b0bab8[];

class DynamicMaterialManager {
public:
  static void InitializePerm(variptr_u *buf, variptr_u *end);

  static DynamicMaterialManager m_oSingleton;

  void *a[0x20]; // 0x000
  void *b[0x40]; // 0x080
  void *c[0x40]; // 0x180
};
// GLOBAL: LEGOBATMAN 0x00ad2af8
DynamicMaterialManager DynamicMaterialManager::m_oSingleton;

class HiresTextureManager {
public:
  static void InitializePerm(variptr_u *buf, variptr_u *end);
  static void DumpLevel(WORLDINFO_s *world);

  static HiresTextureManager m_oSingleton;

  void *a[0x10]; // 0x00
};
// GLOBAL: LEGOBATMAN 0x00ad2d78
HiresTextureManager HiresTextureManager::m_oSingleton;

// FUNCTION: LEGOBATMAN 0x006000c0
InteractiveDisplayManager::InteractiveDisplayManager() {
  time = f48 = f4c = f50 = 0.0f;
  i54 = i58 = count = level_load_render = 0;
}

// FUNCTION: LEGOBATMAN 0x006000e0
void InteractiveDisplayManager::AddDisplay(InteractiveDisplay *display) {
  m_oSingleton.level_load_render |= display->GetDoesLevelLoadRender();
  m_oSingleton.displays[m_oSingleton.count++] = display;
}

// FUNCTION: LEGOBATMAN 0x00600110
void InteractiveDisplayManager::InitializeLevel(WORLDINFO_s *world) {
  m_oSingleton.i60 = 0;
  for (i32 i = 0; i < m_oSingleton.count; i++)
    m_oSingleton.displays[i]->InitializeLevel(world);
}

// FUNCTION: LEGOBATMAN 0x00600150
void InteractiveDisplayManager::ActivateLevel(WORLDINFO_s *world) {
  for (i32 i = 0; i < m_oSingleton.count; i++)
    m_oSingleton.displays[i]->ActivateLevel(world);
}

// FUNCTION: LEGOBATMAN 0x00600180
void InteractiveDisplayManager::DumpLevel(WORLDINFO_s *world) {
  HiresTextureManager::DumpLevel(world);
  for (i32 i = 0; i < m_oSingleton.count; i++)
    m_oSingleton.displays[i]->DumpLevel(world);
}

#include "../gameapi/gamepads_unk.h"

// Raw view for UpdateInputs.

struct IDMPLAYER_s {
  u8 pad000[0x1fc];
  u8 flags1fc; // 0x1fc
};

// GLOBAL: LEGOBATMAN 0x00ab3960
struct GameObject_s;
extern GameObject_s *Player[8];
// GLOBAL: LEGOBATMAN 0x0095f740
extern u32 g_unk0095f740;
// GLOBAL: LEGOBATMAN 0x0095f744
extern u32 g_unk0095f744;
// GLOBAL: LEGOBATMAN 0x0095f748
extern u32 g_unk0095f748;
// GLOBAL: LEGOBATMAN 0x0095f74c
extern u32 g_unk0095f74c;
// GLOBAL: LEGOBATMAN 0x0095f778
extern u32 g_unk0095f778;
// GLOBAL: LEGOBATMAN 0x0095f77c
extern u32 g_unk0095f77c;

// FUNCTION: LEGOBATMAN 0x006001c0
void InteractiveDisplayManager::UpdateInputs() {
  static const f32 deadzone = 0.3f;
  f4c = f50 = 0.0f;
  i54 = i58 = 0;
  for (i32 i = 0; i < 2; i++) {
    if (GamePad[i].input_ready && ((IDMPLAYER_s *)Player[i]) &&
        (((IDMPLAYER_s *)Player[i])->flags1fc & 0x80)) {
      if (GamePad[i].bound_pad->digital_buttons_pressed & g_unk0095f778) {
        i54 = 1;
      } else if (GamePad[i].bound_pad->digital_buttons_pressed &
                 g_unk0095f77c) {
        i58 = 1;
      } else {
        f32 x = GamePad[i].bound_pad->analog_left_x * 0.0078125 - 1.0;
        f32 y = GamePad[i].bound_pad->analog_left_y * 0.0078125 - 1.0;
        y *= -1.0;
        f32 ax = NuFabs(x);
        if (ax < deadzone)
          x = 0.0f;
        f32 ay = NuFabs(y);
        if (ay < deadzone)
          y = 0.0f;
        if (GamePad[i].bound_pad->digital_buttons & g_unk0095f740)
          f50 = f50 + 1.0f;
        else if (GamePad[i].bound_pad->digital_buttons & g_unk0095f744)
          f50 = f50 - 1.0f;
        else
          f50 = y + f50;
        if (GamePad[i].bound_pad->digital_buttons & g_unk0095f748)
          f4c = f4c - 1.0f;
        else if (GamePad[i].bound_pad->digital_buttons & g_unk0095f74c)
          f4c = f4c + 1.0f;
        else
          f4c = f4c + x;
      }
      if (i54 || i58 || f4c != 0.0f || f50 != 0.0f)
        f48 = time;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00600370
void InteractiveDisplayManager::UpdateInternal(f32 dt) {
  if (Paused == 0) {
    time += dt;
    UpdateInputs();
    for (i32 i = 0; i < count; i++) {
      if (displays[i] != 0 && displays[i]->ShouldUpdate())
        displays[i]->Update(dt);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006003d0
InteractiveDisplay *InteractiveDisplayManager::GetTransitioningDisplay() {
  for (i32 i = 0; i < m_oSingleton.count; i++) {
    if (m_oSingleton.displays[i]->IsCameraTransitioning())
      return m_oSingleton.displays[i];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00600410
InteractiveDisplay *InteractiveDisplayManager::GetCameraTarget() {
  for (i32 i = 0; i < m_oSingleton.count; i++) {
    if (m_oSingleton.displays[i]->IsCameraTarget())
      return m_oSingleton.displays[i];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00600450
void InteractiveDisplayManager::UpdateCamera_Internal(nuvec_s &pos,
                                                      nuvec_s &target) {
  InteractiveDisplay *display = GetCameraTarget();
  if (display != 0)
    display->UpdateGameCamera(pos, target);
}

// clang-format off: match.py needs the name on the signature's first line.
// FUNCTION: LEGOBATMAN 0x00600470
InteractiveDisplay *InteractiveDisplayManager::IsDisplayOfClassInteractiveMode(
    char const *name) {
  // clang-format on
  i32 n = m_oSingleton.count;
  for (i32 i = 0; i < n; i++) {
    InteractiveDisplay *display = m_oSingleton.displays[i];
    if (display != 0 && NuStrICmp(display->GetClassNameA(), name) == 0 &&
        display->IsInteractiveMode())
      return display;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006004d0
i32 InteractiveDisplayManager::NumDisplaysOfClassRegistered(char const *name) {
  i32 found = 0;
  i32 n = m_oSingleton.count;
  for (i32 i = 0; i < n; i++) {
    InteractiveDisplay *display = m_oSingleton.displays[i];
    if (display != 0 && NuStrICmp(display->GetClassNameA(), name) == 0)
      found++;
  }
  return found;
}

// FUNCTION: LEGOBATMAN 0x00600530
InteractiveDisplay *
InteractiveDisplayManager::GetDisplayOfClass(char const *name, i32 index) {
  i32 found = 0;
  i32 n = m_oSingleton.count;
  for (i32 i = 0; i < n; i++) {
    InteractiveDisplay *display = m_oSingleton.displays[i];
    if (display != 0 && NuStrICmp(display->GetClassNameA(), name) == 0) {
      if (found == index)
        return display;
      found++;
    }
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00960894
extern WORLDINFO_s *WORLD;

// FUNCTION: LEGOBATMAN 0x00600590
InteractiveDisplay *
InteractiveDisplayManager::IsDisplayOfClassPresent(char const *name) {
  if (WORLD == 0)
    return 0;
  i32 n = m_oSingleton.count;
  for (i32 i = 0; i < n; i++) {
    InteractiveDisplay *display = m_oSingleton.displays[i];
    if (display != 0 && NuStrICmp(display->GetClassNameA(), name) == 0 &&
        NuStrICmp(display->level_name, (char *)WORLD) == 0)
      return display;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00600600
void InteractiveDisplayManager::Render(i32 scene) {
  if (scene)
    NuRndrBeginScene(1);
  g_unk029dcd40++;
  FUN_006ef3d0(1);
  for (i32 i = 0; i < m_oSingleton.count; i++) {
    if (m_oSingleton.displays[i] != 0 &&
        ((Paused == 0 && m_oSingleton.i60 == 0) ||
         m_oSingleton.displays[i]->RenderWhenPaused()) &&
        m_oSingleton.displays[i]->IsVisible())
      m_oSingleton.displays[i]->Render();
  }
  g_unk029dcd40--;
  FUN_006ef3d0(g_unk00b0bab8[g_unk029dcd40]);
  if (scene)
    NuRndrEndScene();
  m_oSingleton.i60 = Paused;
}

// FUNCTION: LEGOBATMAN 0x006006d0
void DynamicMaterialManager::InitializePerm(variptr_u *buf, variptr_u *end) {
  memset(m_oSingleton.a, 0, sizeof(m_oSingleton.a));
  memset(m_oSingleton.b, 0, sizeof(m_oSingleton.b));
  memset(m_oSingleton.c, 0, sizeof(m_oSingleton.c));
}

// FUNCTION: LEGOBATMAN 0x00600710
void HiresTextureManager::InitializePerm(variptr_u *buf, variptr_u *end) {
  memset(m_oSingleton.a, 0, sizeof(m_oSingleton.a));
}

// FUNCTION: LEGOBATMAN 0x00600730
void InteractiveDisplayManager::InitializePerm(variptr_u *buf, variptr_u *end) {
  m_oSingleton.i60 = 0;
  HiresTextureManager::InitializePerm(buf, end);
  DynamicMaterialManager::InitializePerm(buf, end);
}

// FUNCTION: LEGOBATMAN 0x00600780
InteractiveDisplay *
InteractiveDisplayManager::IsDisplayOfClassRegistered(char const *name) {
  return GetDisplayOfClass(name, 0);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_00600090(f32 *v, i32 i) {
  NuPrimPushCoordSystemInline(i);
  NuPrimPopCoordSystemInline();
}
