// nu2api/nu3d/unk_0069c920.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"

f32 PCShaderWaterThetaStep = 0.26666668f;

static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct nushaderobjectbase_s {
  i32 field0;
  i32 field1;
  u32 key;
  i32 field3;
};
typedef struct nushaderobjectbase_s NUSHADEROBJECTBASE;

static void Unk_0069c940(i32 *p) { *p = 0; }

void Unk_0069c950(void) {}

struct Unk0069c960Entry {
  i16 index;
  u8 pad2[12 - 2];
};
struct Unk0069c960Table {
  u8 pad0[0x1c];
  Unk0069c960Entry entries[1];
};

static i32 Unk_0069c960(Unk0069c960Table *table, i32 i) {
  return table->entries[i].index >= 0;
}

// from saga nu2api/nu3d/nushaderobjectbase.cpp
void NuShaderObjectBaseCreate(NUSHADEROBJECTBASE *shader) {
  if (0) {
    // Something in this object calls these and the call is optimised out: the
    // original has a copy of each. Which function it is isn't known.
    Unk_0069c960(0, 0);
  }
  shader->field0 = -1;
  shader->field1 = 0;
  shader->field3 = 0;
  Unk_0069c940((i32 *)&shader->key);
}

// from saga nu2api/nu3d/nushaderobjectbase.cpp
void NuShaderObjectBaseDestroy(NUSHADEROBJECTBASE *shader) {
  shader->field1 = 0;
}

// from saga-pc nu2api/nushaderobjectbase.cpp
void NuShaderObjectBaseInit(NUSHADEROBJECTBASE *shader, const u32 *key,
                            i32 index) {
  shader->key = *key;
  shader->field0 = index;
}

struct ShaderObjView0069c9c0 {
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

void NuShaderObjectBaseUnInit(struct NuShaderObject *s_) {
  ShaderObjView0069c9c0 *s = (ShaderObjView0069c9c0 *)s_;
  s->c.d = 0;
  s->c.w.hi = 0;
  s->c.w.lo = 0;
  s->b = 0;
  s->a = -1;
}

// from saga-pc nu2api/nushaderobjectbase.cpp
extern "C" void NuShaderObjectBaseSetWaterSpeed(f32 speed) {
  PCShaderWaterThetaStep = (f32)((f64)speed * (f64)0.1f);
}
