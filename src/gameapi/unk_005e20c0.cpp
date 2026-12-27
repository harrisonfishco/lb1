// gameapi/unk_005e20c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "ai/aisys_alloc.h"
#include "emptystring_unk.h"
#include <string.h>

// GLOBAL: LEGOBATMAN 0x00961664
i32 g_unk00961664 = -1;
// GLOBAL: LEGOBATMAN 0x00ac74ec
i32 g_unkac74ec = 0;
// GLOBAL: LEGOBATMAN 0x00ac74f0
i32 g_unk00ac74f0 = 0;

// FUNCTION: LEGOBATMAN 0x005e20c0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct Unk5e22c0Inner {
  i32 id;
  char pad[8];
  u8 b0c;
  u8 b0d;
};
struct Unk5e22c0 {
  char pad0[0x3ec];
  i32 f3ec;
  u8 f3f0;
  char pad1[0x15d0 - 0x3f1];
  Unk5e22c0Inner *inner;
};

struct Unk5e2220Entry {
  i32 id;
  union {
    char pad[8];
    i32 target;
  };
  u8 b0c;
  u8 b0d;
  char pad0e[6];
};
struct Unk5e2220Table {
  i16 f0;
  i16 count;
  Unk5e2220Entry *entries;
};
typedef i32 (*Unk5e2220Cb)(Unk5e2220Entry *, Unk5e22c0 *, i32, u8, u8);

struct Unk5e20e0Buf {
  u16 count;
  void *data;
};

// FUNCTION: LEGOBATMAN 0x005e20e0
Unk5e20e0Buf *FUN_005e20e0(void *cursor, void *end, i32 n) {
  Unk5e20e0Buf *b = 0;
  if (n != 0) {
    b = (Unk5e20e0Buf *)AISysBufferAlloc((VARIPTR *)cursor, (VARIPTR *)end, 8);
    if (b != 0) {
      b->data = AISysBufferAlloc((VARIPTR *)cursor, (VARIPTR *)end, n * 20);
      if (b->data != 0) {
        b->count = (u16)n;
      }
    }
  }
  return b;
}
struct Unk5e2130Buf {
  unsigned short pad0;
  short count;
  void *data;
};

struct WORLDINFO_s;
// FUNCTION: LEGOBATMAN 0x005e2130
void AIPathCnxHelperSysReset(WORLDINFO_s *ctx, Unk5e2130Buf *b) {
  if (b != 0) {
    if (b->count != 0) {
      memset(b->data, 0, b->count * 20);
      b->count = 0;
    }
    if ((*(void (*(*))(void *))&g_unkac74ec) != 0) {
      (*(void (*(*))(void *))&g_unkac74ec)(ctx);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005e2180
struct AIPATHCNXHELPER_s *
AIPathCnxHelperSys_AddHelper(Unk5e2220Table *t, i32 id, u8 b, i32 c, u8 d) {
  Unk5e2220Entry *helper = NULL;
  if (t != NULL) {
    if (t->count < t->f0 && id != 0) {
      Unk5e2220Entry *existing = t->entries;
      i32 index;
      for (index = 0; index < t->count; ++index, ++existing) {
        if (existing->id == id && d == existing->b0d && c == existing->target) {
          if (existing->b0c != b) {
            existing->b0c = 0xff;
          }
          return (struct AIPATHCNXHELPER_s *)existing;
        }
      }
      helper = &t->entries[t->count];
      t->count++;
      helper->id = id;
      helper->b0c = b;
      helper->target = c;
      helper->b0d = d;
    }
  }
  return (struct AIPATHCNXHELPER_s *)helper;
}

// FUNCTION: LEGOBATMAN 0x005e2220
struct Ai445Entry *FUN_005e2220(Unk5e2220Table *t, struct Ai445Obj *p_, i32 id,
                                u8 a, u8 b, Unk5e2220Cb cb) {
  Unk5e22c0 *p = (Unk5e22c0 *)p_;
  if (id == 0 && p != 0) {
    id = p->f3ec;
    a = p->f3f0;
  }
  if (t != 0 && id != 0) {
    Unk5e2220Entry *e = t->entries;
    for (i32 i = 0; i < t->count; i++, e++) {
      if (e->id == id && (e->b0c == 0xff || e->b0c == a) && b == e->b0d) {
        if (cb == 0 || !cb(e, p, id, a, b))
          return (struct Ai445Entry *)e;
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005e22c0
i32 FUN_005e22c0(struct Ai445Obj *p_, u8 v) {
  Unk5e22c0 *p = (Unk5e22c0 *)p_;
  Unk5e22c0Inner *in = p->inner;
  if (in != 0 && p->f3ec == in->id && (in->b0c == 0xff || p->f3f0 == in->b0c)) {
    return v == in->b0d;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005e2300
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x005e2320
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005e23c0
static f32 NuCosApprox(i32 angle);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005e20c0(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
}
