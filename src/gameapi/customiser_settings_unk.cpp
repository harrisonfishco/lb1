// gameapi/, file unknown: the Customiser's saved settings object. Its own file:
// with the size declared in customiser_unk.cpp, FUN_006130b0 compiles
// differently.

#include "../nu2api/nucore/common.h"

struct Unk672490View {
  void Fn(i32 a, i32 b);
};

struct Cust006130b0Obj {
  u8 pad00[0x28];
  f32 f28;
  i32 f2c[2];
  u8 pad34[0x40 - 0x34];
  i32 f40[2];
  u8 pad48[0x7c - 0x48]; // Unk672490View's selections
  i32 f7c;

  Cust006130b0Obj() {
    ((Unk672490View *)this)->Fn(0, 0xf);
    ((Unk672490View *)this)->Fn(1, 0xf);
    f7c = 0;
    f28 = 0.0f;
    f40[1] = 0;
    f40[0] = 0;
    f2c[1] = 0;
    f2c[0] = 0;
  }
};

// GLOBAL: LEGOBATMAN 0x00acad30
Cust006130b0Obj g_obj00acad30;
