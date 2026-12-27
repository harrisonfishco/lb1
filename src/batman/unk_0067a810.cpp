// batman/, file unknown: DynamicMaterialManager (Mac: StringToHash,
// IsDynamicMaterial, GetMaterial_Internal), 0x67a7f0..0x67aa00.

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0067a7f0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct WORLDINFO_s;
#include "../nu2api/nu3d/numtl.h"

class DynamicMaterialManager {
public:
  static u32 StringToHash(char const *str);
  static i32 IsDynamicMaterial(numtl_s *mtl);
  numtl_s *GetMaterial(char const *a, char const *b, i32 plane);

  // GLOBAL: LEGOBATMAN 0x00ad2af8
  static DynamicMaterialManager m_oSingleton;

  numtl_s *mtls[0x20]; // 0x000
  u32 b[0x40];         // 0x080
  u32 c[0x40];         // 0x180
};

// FUNCTION: LEGOBATMAN 0x0067a810
u32 DynamicMaterialManager::StringToHash(char const *str) {
  u32 hash = 0x811c9dc5;
  while (*str != 0) {
    hash = (hash ^ *str) * 0x199933;
    str++;
  }
  return hash;
}

// FUNCTION: LEGOBATMAN 0x0067a840
i32 DynamicMaterialManager::IsDynamicMaterial(numtl_s *mtl) {
  if (mtl != 0) {
    for (i32 i = 0; i < 0x20; i++) {
      if (m_oSingleton.mtls[i] == mtl)
        return 1;
    }
  }
  return 0;
}

numtl_s *NuMtlCreateEx3D(i32 count, u32 plane);
void NuMtlUpdate(numtl_s *mtl);

// FUNCTION: LEGOBATMAN 0x0067a870
numtl_s *DynamicMaterialManager::GetMaterial(char const *a, char const *b,
                                             i32 plane) {
  u32 hash_b = 1;
  u32 hash_a = 1;
  if (a != 0 && b != 0) {
    hash_b = StringToHash(b);
    hash_a = StringToHash(a);
  }
  i32 free_slot = 0x20;
  for (i32 i = 0; i < 0x20; i++) {
    numtl_s *m = mtls[i];
    if (m == 0) {
      if (free_slot == 0x20)
        free_slot = i;
    } else if (m->sort_layer == plane) {
      for (i32 j = 0; j < 2; j++) {
        if (c[i * 2 + j] == hash_b && this->b[i * 2 + j] == hash_a)
          return mtls[i];
      }
      if (c[i * 2] != 1 && hash_b != 1 && c[i * 2] != hash_b &&
          c[i * 2 + 1] <= 0) {
        c[i * 2 + 1] = hash_b;
        this->b[i * 2 + 1] = hash_a;
        return mtls[i];
      }
    }
  }
  if (free_slot >= 0x20)
    return 0;
  numtl_s *m = NuMtlCreateEx3D(1, plane);
  mtls[free_slot] = m;
  mtls[free_slot]->diffuse_r = 0.0f;
  mtls[free_slot]->diffuse_g = 0.0f;
  mtls[free_slot]->diffuse_b = 0.0f;
  mtls[free_slot]->attribs.word &= 0xffff3fff;
  mtls[free_slot]->attribs.word =
      (mtls[free_slot]->attribs.word & 0xfffffff1) | 1;
  mtls[free_slot]->attribs.word =
      (mtls[free_slot]->attribs.word & 0xffffffef) | 0x20;
  mtls[free_slot]->tex_id = 0;
  NuMtlUpdate(mtls[free_slot]);
  c[free_slot * 2] = hash_b;
  this->b[free_slot * 2] = hash_a;
  return mtls[free_slot];
}

// FUNCTION: LEGOBATMAN 0x0067aa00
void NuSevereWarning(const char *fmt, ...) {}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_0067a810(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
}
