// batman/unk_00477dd0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/gameapi_types.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x00477dd0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00477dd0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

#include <stddef.h>

// TCS layout, from saga-pc legoapi/menus/core/hint.h

// TCS layout, from saga-pc legoapi/menus/core/hint.h

// from saga-pc legogame/gamehint.cpp
// FUNCTION: LEGOBATMAN 0x00477e00
f32 CurrentHintAlpha(void) {
  f32 alpha;
  f32 fade_start;
  if (hintsys.active_hint == NULL) {
    return 0.0f;
  }
  alpha = 1.0f;
  if (hintsys.active_hint->display_duration > 0.0f) {
    fade_start = (f32)((f64)hintsys.active_hint->display_duration - 0.5);
    if (hintsys.display_elapsed >= fade_start) {
      alpha = 1.0f - (hintsys.display_elapsed - fade_start) /
                         (hintsys.active_hint->display_duration - fade_start);
      if (alpha <= 0.0f) {
        alpha = 0.0f;
      }
    }
  }
  return alpha * hintsys.alpha;
}

struct GAMESAVE_s;
// GLOBAL: LEGOBATMAN 0x009c59cc
extern GAMESAVE_s *Game_;
extern char g_unk0093cde8[];
extern const u8 *g_unk00ac6f3c;
i32 g_unk00960eac = -1;
i32 g_unk00960eb0 = -1;
i32 g_unk00960eb8 = -1;
i32 g_unk00960ed0 = -1;
extern i32 g_unk00960da8;
extern i32 g_unk00960dac;
extern i32 g_unk00960db0;
extern i32 g_unk00960db4;
extern i32 g_unk00960dbc;
extern i32 g_unk00960e38;
extern i32 g_unk00960e3c;
extern i32 g_unk00960da4;
extern i32 g_unk00960dc8;
extern i32 g_unk00960dcc;
// GLOBAL: LEGOBATMAN 0x00960d9c
extern i32 PushBlockHintId;
extern i32 g_unk00960e0c;
extern i32 g_unk00960e08;
extern i32 g_unk00960e68;
extern i32 g_unk00960e6c;
extern i32 g_unk00960e70;
extern i32 g_unk00960e74;
extern i32 g_unk00960e78;
extern i32 g_unk00960e7c;
extern i32 g_unk00960e80;
extern i32 g_unk00960e84;
extern i32 g_unk00960e8c;
extern i32 g_unk00960e90;
extern i32 g_unk00960e94;
extern i32 g_unk00960e98;
extern i32 g_unk00960e9c;
extern i32 g_unk00960ea0;
extern i32 g_unk00960ea4;
extern i32 g_unk00960ea8;
extern i32 g_unk00960eb4;
extern i32 g_unk00960ebc;
extern i32 g_unk00960ec0;
extern i32 g_unk00960ec8;
extern i32 g_unk00960ec4;
extern i32 g_unk00960e88;
// GLOBAL: LEGOBATMAN 0x00960db8
extern i32 LEGOHINT_FREEPLAYTOGGLE;
extern i32 g_unk00960ecc;
extern i32 g_unk00960ed4;
void HintSys_Setup_005d4d90(void *fn, i32 a, i32 b, i32 c);
HINT *Hint_FindHint(i32 id);

// FUNCTION: LEGOBATMAN 0x00477ec0
void FUN_00477ec0(void) {
  g_unk00960da8 = 0x191;
  g_unk00960dac = 0x192;
  g_unk00960db0 = 0x194;
  g_unk00960db4 = 0x195;
  g_unk00960dbc = 0x197;
  g_unk00960e38 = 0x198;
  g_unk00960e3c = 0x19a;
  g_unk00960da4 = 0x1a4;
  g_unk00960dc8 = 0x1a5;
  g_unk00960dcc = 0x1a6;
  PushBlockHintId = 0x1a8;
  g_unk00960e0c = 0x1a9;
  g_unk00960e08 = 0x1aa;
  g_unk00960e68 = 0x196;
  g_unk00960e6c = 0x199;
  g_unk00960e70 = 0x1ab;
  g_unk00960e74 = 0x1ac;
  g_unk00960e78 = 0x1ad;
  g_unk00960e7c = 0x1ae;
  g_unk00960e80 = 0x1af;
  g_unk00960e84 = 0x1b0;
  g_unk00960e8c = 0x1b2;
  g_unk00960e90 = 0x1b3;
  g_unk00960e94 = 0x1b4;
  g_unk00960e98 = 0x1b5;
  g_unk00960e9c = 0x1b7;
  g_unk00960ea0 = 0x1b6;
  g_unk00960ea4 = 0x1b8;
  g_unk00960ea8 = 0x19c;
  g_unk00960eac = 0x1c0;
  g_unk00960eb0 = 0x1c1;
  g_unk00960eb4 = 0x1bf;
  g_unk00960eb8 = 0x1f1;
  g_unk00960ebc = 0x1e9;
  g_unk00960ec0 = 0x1ea;
  g_unk00960ec8 = 0x1ec;
  g_unk00960ec4 = 0x1ef;
  g_unk00960e88 = 0x1b1;
  LEGOHINT_FREEPLAYTOGGLE = 0x190;
  g_unk00960ecc = 0x1bb;
  g_unk00960ed0 = 0x1bc;
  g_unk00960ed4 = 0x1b9;
  HintSys_Setup_005d4d90(0, (i32)g_unk0093cde8, (i32)((u8 *)Game_ + 0x7bc4), 3);
  (*(void **)&g_unk00ac6f3c) = Hint_FindHint(g_unk00960e88);
}
