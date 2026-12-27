// nu2api/nu3d/unk_0069c950.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"

// GLOBAL: LEGOBATMAN 0x0099da20
f32 PCShaderWaterThetaStep = 0.26666668f;

// FUNCTION: LEGOBATMAN 0x0069c950
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0069c950(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct nushaderobjectbase_s {
  i32 field0;
  i32 field1;
  u32 key;
  i32 field3;
};
typedef struct nushaderobjectbase_s NUSHADEROBJECTBASE;

// FUNCTION: LEGOBATMAN 0x0069c970
static void Unk_0069c970(i32 *p) { *p = 0; }

// Keeps Unk_0069c970 alive until its callers are in this file.
void Unk_InlineUser_0069c970(i32 *p) { Unk_0069c970(p); }

// FUNCTION: LEGOBATMAN 0x0069c980
void Unk_0069c980(void) {}

struct Unk0069c990Entry {
  i16 index;
  u8 pad2[12 - 2];
};
struct Unk0069c990Table {
  u8 pad0[0x1c];
  Unk0069c990Entry entries[1];
};

// FUNCTION: LEGOBATMAN 0x0069c990
static i32 Unk_0069c990(Unk0069c990Table *table, i32 i) {
  return table->entries[i].index >= 0;
}

// Keeps Unk_0069c990 alive until its callers are in this file.
i32 Unk_InlineUser_0069c990(Unk0069c990Table **tables, i32 *ids, i32 n) {
  i32 count = 0;
  for (i32 i = 0; i < n; i++) {
    count += Unk_0069c990(tables[i], ids[i]);
    count += Unk_0069c990(tables[i + 1], ids[i + 1]);
  }
  return count;
}

// from saga nu2api/nu3d/nushaderobjectbase.cpp
// FUNCTION: LEGOBATMAN 0x0069c9a0
void NuShaderObjectBaseCreate(NUSHADEROBJECTBASE *shader) {
  shader->field0 = -1;
  shader->field1 = 0;
  shader->field3 = 0;
  shader->key = 0;
}

// from saga nu2api/nu3d/nushaderobjectbase.cpp
// FUNCTION: LEGOBATMAN 0x0069c9c0
void NuShaderObjectBaseDestroy(NUSHADEROBJECTBASE *shader) {
  shader->field1 = 0;
}

// from saga-pc nu2api/nushaderobjectbase.cpp
// FUNCTION: LEGOBATMAN 0x0069c9d0
void NuShaderObjectBaseInit(NUSHADEROBJECTBASE *shader, const u32 *key,
                            i32 index) {
  shader->key = *key;
  shader->field0 = index;
}

struct ShaderObjView0069c9f0 {
  i32 a;
  i32 b;
  union {
    i32 d;
    struct {
      u16 lo;
      u16 hi;
    } w;
  } c;
};

// FUNCTION: LEGOBATMAN 0x0069c9f0
void NuShaderObjectBaseUnInit(struct NuShaderObject *s_) {
  ShaderObjView0069c9f0 *s = (ShaderObjView0069c9f0 *)s_;
  s->c.d = 0;
  s->c.w.hi = 0;
  s->c.w.lo = 0;
  s->b = 0;
  s->a = -1;
}

// from saga-pc nu2api/nushaderobjectbase.cpp
// FUNCTION: LEGOBATMAN 0x0069ca10
extern "C" void NuShaderObjectBaseSetWaterSpeed(f32 speed) {
  PCShaderWaterThetaStep = (f32)((f64)speed * (f64)0.1f);
}
