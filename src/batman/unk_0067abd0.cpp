// batman/unk_0067abd0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// GLOBAL: LEGOBATMAN 0x00968de4
i16 g_unk00968de4 = 1;
// GLOBAL: LEGOBATMAN 0x00968eb4
i32 g_unk00968eb4 = 45;
// GLOBAL: LEGOBATMAN 0x00968f60
i32 PS2_VCNTR_X = 320;
// GLOBAL: LEGOBATMAN 0x00968f64
i32 PS2_VCNTR_Y = 240;
// GLOBAL: LEGOBATMAN 0x00969010
i32 saveload_cardtype = 2;
// GLOBAL: LEGOBATMAN 0x00969014
i32 saveload_freespace = 2048;
// GLOBAL: LEGOBATMAN 0x00969018
i32 saveload_cardformatted = 1;

// FUNCTION: LEGOBATMAN 0x0067abd0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0067abd0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct numtl_s;

struct __declspec(align(16)) PointerVec_s {
  f32 x, y, z, w;
};

struct PointerPos {
  f32 x, y, z, w;
};

struct PointerMtl_s {
  u8 pad0[0x54];
  f32 r, g, b;
};

class DynamicMaterialManager {
public:
  static i32 IsDynamicMaterial(numtl_s *mtl);
};

struct IDVEC2_s;
struct numtl_s;

class InteractiveDisplay {
public:
  void Unk005c47e0(IDVEC2_s *pos, IDVEC2_s *size, u32 colour, numtl_s *mtl,
                   f32 depth, i32 z) const;
};

// Slots 0..16 are other virtuals; 17 is GetDisplayAspectRatio.
class PointerDisplay {
public:
  virtual void V0();
  virtual void V1();
  virtual void V2();
  virtual void V3();
  virtual void V4();
  virtual void V5();
  virtual void V6();
  virtual void V7();
  virtual void V8();
  virtual void V9();
  virtual void V10();
  virtual void V11();
  virtual void V12();
  virtual void V13();
  virtual void V14();
  virtual void V15();
  virtual void V16();
  virtual f32 GetDisplayAspectRatio() const;

  void Unk0067abf0(f32 scale, f32 alpha);

  u8 pad004[0x22c - 4];
  f32 f22c; // 0x22c
  u8 pad230[0x888 - 0x230];
  f32 radius; // 0x888
  u8 pad88c[0x930 - 0x88c];
  PointerPos pos; // 0x930
  u8 pad940[0x958 - 0x940];
  i32 enabled;           // 0x958
  PointerMtl_s *mtls[3]; // 0x95c
  i32 angles[3];         // 0x968
};

static __forceinline u32 RingColour(PointerMtl_s *mtl, u8 bl, u8 g, u8 r,
                                    u8 al) {
  i32 dyn = DynamicMaterialManager::IsDynamicMaterial((numtl_s *)mtl);
  if (mtl != 0 && !dyn) {
    bl = (u8)(r * mtl->r);
    g = (u8)(r * mtl->g);
    r = (u8)(r * mtl->b);
  }
  return ((al << 8 | r) << 8 | g) << 8 | bl;
}

// FUNCTION: LEGOBATMAN 0x0067abf0
void PointerDisplay::Unk0067abf0(f32 scale, f32 alpha) {
  if (enabled != 0) {
    PointerVec_s a = (const PointerVec_s &)pos;
    f32 r = radius;
    a.x = a.x - (f64)r / GetDisplayAspectRatio();
    PointerVec_s b = (const PointerVec_s &)pos;
    a.y = a.y - radius;
    a.z = 0.0f;
    a.w = 0.0f;
    f32 r2 = radius;
    b.x = b.x + (f64)r2 / GetDisplayAspectRatio();
    b.y = radius + b.y;
    b.z = 1.0f;
    b.w = 1.0f;
    u8 base = (u8)(alpha * 255.0);
    static const f32 tbl[3] = {1.0f, 0.5f, 0.8f};
    f64 sc = scale * 128.0;
    for (i32 i = 0; i < 3; i++) {
      f32 depth = f22c;
      PointerMtl_s *mtl = mtls[i];
      ((InteractiveDisplay *)this)
          ->Unk005c47e0((IDVEC2_s *)&a, (IDVEC2_s *)&b,
                        RingColour(mtl, base, base, base,
                                   (i16)(i32)(tbl[i] * sc) / g_unk00968de4),
                        (numtl_s *)mtls[i], depth, angles[i]);
    }
  }
}
