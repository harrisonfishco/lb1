// gameapi/, file unknown: the Customiser's saved settings object. Its own file:
// with the size declared in customiser_unk.cpp, FUN_006130b0 compiles
// differently.

#include "customiser_settings_unk.h"

struct Unk672490View {
  void Fn(i32 a, i32 b);
};

inline Cust006130b0Obj::Cust006130b0Obj() {
  ((Unk672490View *)this)->Fn(0, 0xf);
  ((Unk672490View *)this)->Fn(1, 0xf);
  f7c = 0;
  f28 = 0.0f;
  f40[1] = 0;
  f40[0] = 0;
  f2c[1] = 0;
  f2c[0] = 0;
}

// GLOBAL: LEGOBATMAN 0x00acad30
Cust006130b0Obj g_obj00acad30;
