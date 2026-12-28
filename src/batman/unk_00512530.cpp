// batman/unk_00512530.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/emptystring_unk.h"
#include "../nu2api/nu3d/numtl.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00512530(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
}

struct WORLDINFO_s;

// Slot order from the PC vtable at 0x0085d75c (src/batman/unk_004f6ca0.cpp).
#include "interactivedisplay_unk.h"

// Mac: LoadScreenDisplay (same file on the Mac, right after
// LightFlickerOverlay).
class LoadScreenDisplay : public InteractiveDisplay {
public:
  void Unk00512560();
  virtual void InitializePerm(char *name, variptr_u *buf, variptr_u *end);
  virtual void Update(f32 dt);
  virtual void Render();
};
// FUNCTION: LEGOBATMAN 0x00512530
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// FUNCTION: LEGOBATMAN 0x00512560
void LoadScreenDisplay::Unk00512560() { depth += 0.05f; }

// FUNCTION: LEGOBATMAN 0x00512580
void LoadScreenDisplay::InitializePerm(char *name, variptr_u *buf,
                                       variptr_u *end) {
  LoadSettings(name);
  InteractiveDisplay::InitializePerm(name, buf, end);
}

// FUNCTION: LEGOBATMAN 0x005125b0
void LoadScreenDisplay::Update(f32 dt) { InteractiveDisplay::Update(dt); }

// FUNCTION: LEGOBATMAN 0x005125d0
void LoadScreenDisplay::Render() {
  depth = 0.0f;
  RenderBackground(0, 0, 0, 0);
  depth += 0.05f;
  m_bForceAllVisible = 0;
}
// FUNCTION: LEGOBATMAN 0x00512620
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005126e0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00512700
static void NuVec4Copy(f32 *dst, f32 *src);
