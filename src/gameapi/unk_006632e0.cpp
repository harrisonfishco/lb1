// gameapi/unk_006632e0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/nulist.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

struct GIZAIMESSAGE_s;

// GLOBAL: LEGOBATMAN 0x00ad2110
GIZAIMESSAGE_s *g_unk00ad2110 = 0;

// FUNCTION: LEGOBATMAN 0x006632e0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_006632e0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct Unk663300Item {
  char data[0x38];
};
struct Unk663300Pool {
  i32 count;
  Unk663300Item *items;
  NULISTHDR list;
  NULISTHDR active;
};

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);

// FUNCTION: LEGOBATMAN 0x00663300
void ResetGizAIMessageSys(struct gizaimessagesys_s *sys) {
  Unk663300Pool *p = (Unk663300Pool *)sys;
  i32 i;
  if (p != 0) {
    memset(&p->list, 0, sizeof(p->list));
    memset(&p->active, 0, sizeof(p->active));
    memset(p->items, 0, p->count * sizeof(Unk663300Item));
    for (i = 0; i < p->count; i++) {
      NuListAppend(&p->list, (NULISTLNK *)&p->items[i]);
    }
  }
  g_unk00ad2110 = 0;
}

// FUNCTION: LEGOBATMAN 0x00663380
void Unk_ClearListF28(char *obj) {
  if (obj) {
    NULISTHDR *list = (NULISTHDR *)(obj + 0x10);
    NULISTLNK *n = NuListGetHead(list);
    while (n) {
      *(f32 *)((char *)n + 0x28) = 0.0f;
      n = NuListGetNext(list, n);
    }
  }
}
