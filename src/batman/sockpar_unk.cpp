// batman/sockpar_unk.cpp: SockParBATMAN_* socket config parsers (Mac
// symbols); between pcbatman.cpp and pcapi.cpp by link order, file name
// unproven.

#include "../gameapi/emptystring_unk.h"
#include "../nu2api/gamelib/socksys_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"

typedef struct nufpar_s NUFPAR;
// GLOBAL: LEGOBATMAN 0x00935b14
typedef struct nufpcomjmp_s {
  char *fn_name;
  void (*fn)(NUFPAR *parser);
} NUFPCOMJMP;
static void SockParBATMAN_one_player_only(NUFPAR *parser, void *ctx);
static void SockParBATMAN_two_player_only(NUFPAR *parser, void *ctx);

// GLOBAL: LEGOBATMAN 0x00935b14
NUFPCOMJMP g_unk00935b14[] = {
    {"one_player_only", (void (*)(NUFPAR *))SockParBATMAN_one_player_only},
    {"two_player_only", (void (*)(NUFPAR *))SockParBATMAN_two_player_only},
    {0, 0},
};

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00415940
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// FUNCTION: LEGOBATMAN 0x00415970
static void SockParBATMAN_one_player_only(NUFPAR *parser, void *ctx) {
  if (ctx != 0)
    ((SOCK_s *)ctx)->player_flags |= 1;
}

// FUNCTION: LEGOBATMAN 0x00415990
static void SockParBATMAN_two_player_only(NUFPAR *parser, void *ctx) {
  if (ctx != 0)
    ((SOCK_s *)ctx)->player_flags |= 2;
}

i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParPushComCTX(NUFPAR *parser, void *commands);
i32 NuFParInterpretWordCTX(NUFPAR *parser, void *ctx);
void NuFParPopCom(NUFPAR *parser);

// FUNCTION: LEGOBATMAN 0x004159b0
void FUN_004159b0(NUFPAR *parser, void *ctx) {
  if (ctx != 0) {
    if (NuFParGetWord(parser)) {
      NuFParPushComCTX(parser, g_unk00935b14);
      NuFParInterpretWordCTX(parser, ctx);
      NuFParPopCom(parser);
    }
  }
}

struct SockSlotView {
  unsigned short flags;
  unsigned short bits;
  char pad4[0x184 - 4];
};
struct SockOwnerView {
  char pad0[0x29cc];
  SockSlotView **slots;
};
struct GameObject_s;
// GLOBAL: LEGOBATMAN 0x00ab3984
extern GameObject_s *player2;

#define SOCKSLOTAPPLY00415A00(e)                                               \
  {                                                                            \
    if ((e)->bits & 1) {                                                       \
      if (player2)                                                             \
        (e)->flags |= 0x100;                                                   \
      else                                                                     \
        (e)->flags &= 0xfeff;                                                  \
    }                                                                          \
    if ((e)->bits & 2) {                                                       \
      if (player2)                                                             \
        (e)->flags &= 0xfeff;                                                  \
      else                                                                     \
        (e)->flags |= 0x100;                                                   \
    }                                                                          \
  }

// FUNCTION: LEGOBATMAN 0x00415a00
void SockSlotsFixup(SockOwnerView *owner) {
  if (owner == 0 || owner->slots == 0)
    return;
  SockSlotView *e = (SockSlotView *)((char *)*owner->slots + 0x68);
  for (i32 i = 8; i != 0; i--) {
    SOCKSLOTAPPLY00415A00(&e[0]);
    SOCKSLOTAPPLY00415A00(&e[1]);
    SOCKSLOTAPPLY00415A00(&e[2]);
    SOCKSLOTAPPLY00415A00(&e[3]);
    e += 4;
  }
}
