// gameapi/, file unknown: the Customiser's saved settings object. Its own file:
// with the size declared in customiser_unk.cpp, FUN_00613080 compiles
// differently.

#include "customiser_settings_unk.h"

struct Unk672460View {
  void Fn(i32 a, i32 b);
};

inline Cust00613080Obj::Cust00613080Obj() {
  ((Unk672460View *)this)->Fn(0, 0xf);
  ((Unk672460View *)this)->Fn(1, 0xf);
  f7c = 0;
  f28 = 0.0f;
  f40[1] = 0;
  f40[0] = 0;
  f2c[1] = 0;
  f2c[0] = 0;
}

Cust00613080Obj g_obj00ac9d30;
