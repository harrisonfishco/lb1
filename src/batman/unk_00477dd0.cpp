// batman/unk_00477dd0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gamesave_unk.h"
#include <stddef.h>
struct GameObject_s;

struct HINT_s;
struct Unk40c450Obj;
struct Unk5cc8e0Obj;
i32 PlayerToggle_UpdateHint(HINT_s *hint);
i32 FUN_005aae60(void);
i32 FUN_00649e90(void);
i32 Unk_004f0a70(i16 *type);
i32 FUN_00641530(i16 *id);
i32 Tag_UpdateHint(HINT_s *hint);
i32 Batarang_UpdateHint(void *hint);
i32 Fire_UpdateHint(HINT_s *hint);
i32 FUN_004910e0(i16 *arg);
i32 FUN_0062bbd0(i16 *id);
i32 FUN_005d0a40(void);
i32 Unk_004ffa50(u16 *action);
i32 FUN_005cc8e0(Unk5cc8e0Obj *obj);
i32 FUN_0060b9c0(void);
i32 FUN_00646eb0(GameObject_s *obj);
i32 Levers_UpdateHint(void *hint);
i32 FUN_0040c450(Unk40c450Obj *o);
i32 Unk_005f9ee0(void);
i32 Unk5b9880(void);
i32 Unk_PlayerHasPickupType(void);
i32 FUN_00510f50(void);
i32 FUN_00418980(i16 *ability);
i32 FUN_004fdfa0(i16 *id);

HINT g_unk0093bde8[59] = {
    {{400, 0, -1, 0, 7.5f},
     15.0f,
     {(i32 (*)(HINT *))PlayerToggle_UpdateHint},
     0,
     {0, 0, 0},
     0.0f},
    {{401, 0, -1, 0, 7.5f},
     1e+01f,
     {(i32 (*)(HINT *))FUN_005aae60},
     0,
     {0, 0, 0},
     0.0f},
    {{402, 0, -1, 0, 5.0f},
     1e+01f,
     {(i32 (*)(HINT *))FUN_00649e90},
     0,
     {0, 0, 0},
     0.0f},
    {{403, 1, -1, 0, 7.5f},
     1e+01f,
     {(i32 (*)(HINT *))Unk_004f0a70},
     0,
     {0, 0, 0},
     0.0f},
    {{404, 0, -1, 0, 7.5f},
     1e+01f,
     {(i32 (*)(HINT *))Unk_004f0a70},
     0,
     {0, 0, 0},
     0.0f},
    {{405, 0, -1, 0, 7.5f},
     1e+01f,
     {(i32 (*)(HINT *))Unk_004f0a70},
     0,
     {0, 0, 0},
     0.0f},
    {{406, 0, -1, 0, 1e+01f},
     1e+01f,
     {(i32 (*)(HINT *))FUN_00641530},
     0,
     {0, 0, 0},
     0.0f},
    {{407, 0, -1, 0, 7.5f},
     1e+01f,
     {(i32 (*)(HINT *))FUN_00641530},
     0,
     {0, 0, 0},
     0.0f},
    {{408, 0, -1, 0, 7.5f},
     1e+01f,
     {(i32 (*)(HINT *))Tag_UpdateHint},
     0,
     {0, 0, 0},
     0.0f},
    {{410, 0, -1, 0, 7.5f},
     1e+01f,
     {(i32 (*)(HINT *))Tag_UpdateHint},
     0,
     {0, 0, 0},
     0.0f},
    {{411, 0, -1, 0, 7.5f},
     3e+01f,
     {(i32 (*)(HINT *))Batarang_UpdateHint},
     0,
     {0, 0, 0},
     0.0f},
    {{434, 0, -1, 0, 7.5f},
     1e+01f,
     {(i32 (*)(HINT *))Fire_UpdateHint},
     0,
     {0, 0, 0},
     0.0f},
    {{435, 0, -1, 0, 7.5f},
     1e+01f,
     {(i32 (*)(HINT *))FUN_004910e0},
     0,
     {0, 0, 0},
     0.0f},
    {{436, 0, -1, 0, 7.5f},
     1e+01f,
     {(i32 (*)(HINT *))FUN_0062bbd0},
     0,
     {0, 0, 0},
     0.0f},
    {{437, 0, -1, 0, 7.5f},
     1e+01f,
     {(i32 (*)(HINT *))FUN_005d0a40},
     0,
     {0, 0, 0},
     0.0f},
    {{438, 0, -1, 0, 7.5f},
     1e+01f,
     {(i32 (*)(HINT *))Fire_UpdateHint},
     0,
     {0, 0, 0},
     0.0f},
    {{439, 0, -1, 0, 7.5f},
     1e+01f,
     {(i32 (*)(HINT *))Unk_004ffa50},
     0,
     {0, 0, 0},
     0.0f},
    {{420, 1, -1, 0, 7.5f},
     1e+01f,
     {(i32 (*)(HINT *))FUN_005cc8e0},
     0,
     {0, 0, 0},
     0.0f},
    {{421, 1, -1, 0, 7.5f},
     1e+01f,
     {(i32 (*)(HINT *))Tag_UpdateHint},
     0,
     {0, 0, 0},
     0.0f},
    {{422, 1, -1, 0, 7.5f},
     1e+01f,
     {(i32 (*)(HINT *))Tag_UpdateHint},
     0,
     {0, 0, 0},
     0.0f},
    {{424, 1, -1, 0, 7.5f},
     1e+01f,
     {(i32 (*)(HINT *))FUN_0060b9c0},
     0,
     {0, 0, 0},
     0.0f},
    {{425, 1, -1, 0, 7.5f},
     1e+01f,
     {(i32 (*)(HINT *))FUN_00646eb0},
     0,
     {0, 0, 0},
     0.0f},
    {{426, 1, -1, 0, 1e+01f},
     1e+01f,
     {(i32 (*)(HINT *))Levers_UpdateHint},
     0,
     {0, 0, 0},
     0.0f},
    {{409, 1, -1, 0, 1e+01f},
     1e+01f,
     {(i32 (*)(HINT *))FUN_00641530},
     0,
     {0, 0, 0},
     0.0f},
    {{427, 1, -1, 0, 1e+01f},
     1e+01f,
     {(i32 (*)(HINT *))FUN_00641530},
     0,
     {0, 0, 0},
     0.0f},
    {{428, 1, -1, 0, 1e+01f},
     1e+01f,
     {(i32 (*)(HINT *))FUN_00641530},
     0,
     {0, 0, 0},
     0.0f},
    {{429, 1, -1, 0, 1e+01f},
     1e+01f,
     {(i32 (*)(HINT *))FUN_00641530},
     0,
     {0, 0, 0},
     0.0f},
    {{430, 1, -1, 0, 1e+01f},
     1e+01f,
     {(i32 (*)(HINT *))FUN_00641530},
     0,
     {0, 0, 0},
     0.0f},
    {{431, 1, -1, 0, 1e+01f},
     1e+01f,
     {(i32 (*)(HINT *))FUN_00641530},
     0,
     {0, 0, 0},
     0.0f},
    {{432, 1, -1, 0, 1e+01f},
     1e+01f,
     {(i32 (*)(HINT *))FUN_00641530},
     0,
     {0, 0, 0},
     0.0f},
    {{419, 0, -1, 0, 7.5f},
     1e+01f,
     {(i32 (*)(HINT *))FUN_0040c450},
     0,
     {0, 0, 0},
     0.0f},
    {{433, 0, -1, 0, 6.0f},
     5.0f,
     {(i32 (*)(HINT *))Unk_005f9ee0},
     0,
     {0, 0, 0},
     0.0f},
    {{440, 0, -1, 0, 7.5f},
     1e+01f,
     {(i32 (*)(HINT *))Fire_UpdateHint},
     0,
     {0, 0, 0},
     0.0f},
    {{441, 0, -1, 0, 7.5f},
     1e+01f,
     {(i32 (*)(HINT *))Unk_004ffa50},
     0,
     {0, 0, 0},
     0.0f},
    {{443, 0, -1, 0, 1e+01f},
     1e+01f,
     {(i32 (*)(HINT *))FUN_00641530},
     0,
     {0, 0, 0},
     0.0f},
    {{444, 0, -1, 0, 1e+01f},
     1e+01f,
     {(i32 (*)(HINT *))FUN_00641530},
     0,
     {0, 0, 0},
     0.0f},
    {{447, 0, -1, 0, 7.5f},
     1e+01f,
     {(i32 (*)(HINT *))Unk5b9880},
     0,
     {0, 0, 0},
     0.0f},
    {{446, 0, -1, 0, 7.5f}, 1e+01f, {0}, 0, {0, 0, 0}, 0.0f},
    {{445, 0, -1, 0, 7.5f},
     1e+01f,
     {(i32 (*)(HINT *))Unk_PlayerHasPickupType},
     0,
     {0, 0, 0},
     0.0f},
    {{412, 0, -1, 0, 7.5f},
     1e+01f,
     {(i32 (*)(HINT *))Fire_UpdateHint},
     0,
     {0, 0, 0},
     0.0f},
    {{413, 0, -1, 0, 7.5f}, 1e+01f, {0}, 0, {0, 0, 0}, 0.0f},
    {{448, 0, -1, 0, 7.5f},
     1e+01f,
     {(i32 (*)(HINT *))Fire_UpdateHint},
     0,
     {0, 0, 0},
     0.0f},
    {{449, 1, -1, 0, 7.5f}, 1e+01f, {0}, 0, {0, 0, 0}, 0.0f},
    {{487, 0, -1, 0, 7.5f},
     1e+01f,
     {(i32 (*)(HINT *))FUN_00510f50},
     0,
     {0, 0, 0},
     0.0f},
    {{488, 0, -1, 0, 7.5f}, 1e+01f, {0}, 0, {0, 0, 0}, 0.0f},
    {{489, 0, -1, 0, 7.5f},
     1e+01f,
     {(i32 (*)(HINT *))FUN_00418980},
     0,
     {0, 0, 0},
     0.0f},
    {{490, 0, -1, 0, 7.5f},
     1e+01f,
     {(i32 (*)(HINT *))FUN_00418980},
     0,
     {0, 0, 0},
     0.0f},
    {{492, 0, -1, 0, 7.5f},
     1e+01f,
     {(i32 (*)(HINT *))FUN_00418980},
     0,
     {0, 0, 0},
     0.0f},
    {{493, 0, -1, 0, 7.5f},
     1e+01f,
     {(i32 (*)(HINT *))FUN_004fdfa0},
     0,
     {0, 0, 0},
     0.0f},
    {{494, 0, -1, 0, 7.5f},
     1e+01f,
     {(i32 (*)(HINT *))FUN_004fdfa0},
     0,
     {0, 0, 0},
     0.0f},
    {{495, 0, -1, 0, 7.5f},
     1e+01f,
     {(i32 (*)(HINT *))FUN_00418980},
     0,
     {0, 0, 0},
     0.0f},
    {{496, 0, -1, 0, 7.5f},
     1e+01f,
     {(i32 (*)(HINT *))FUN_004fdfa0},
     0,
     {0, 0, 0},
     0.0f},
    {{497, 0, -1, 0, 7.5f}, 1e+01f, {0}, 0, {0, 0, 0}, 0.0f},
    {{498, 0, -1, 0, 7.5f},
     1e+01f,
     {(i32 (*)(HINT *))FUN_004fdfa0},
     0,
     {0, 0, 0},
     0.0f},
    {{499, 0, -1, 0, 7.5f}, 1e+01f, {0}, 0, {0, 0, 0}, 0.0f},
    {{380, 0, -1, 0, 7.5f}, 1e+01f, {0}, 0, {0, 0, 0}, 0.0f},
    {{381, 0, -1, 0, 7.5f}, 1e+01f, {0}, 0, {0, 0, 0}, 0.0f},
    {{400, 0, -1, 100, 1e+01f}, 3.0f, {0}, 0, {0, 0, 0}, 0.0f},
    {{-1, 0, -1, 1000, 1.0f}, 1.0f, {0}, 0, {0, 0, 0}, 0.0f},
};

static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// TCS layout, from saga-pc legoapi/menus/core/hint.h

// TCS layout, from saga-pc legoapi/menus/core/hint.h

// from saga-pc legogame/gamehint.cpp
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

extern const u8 *g_unk00ac5f3c;
extern i32 g_unk0095feac;
extern i32 g_unk0095feb0;
extern i32 g_unk0095feb8;
extern i32 g_unk0095fed0;
extern i32 g_unk0095fda8;
extern i32 g_unk0095fdac;
extern i32 g_unk0095fdb0;
extern i32 g_unk0095fdb4;
extern i32 g_unk0095fdbc;
extern i32 g_unk0095fe38;
extern i32 g_unk0095fe3c;
extern i32 g_unk0095fda4;
extern i32 g_unk0095fdc8;
extern i32 g_unk0095fdcc;
extern i32 PushBlockHintId;
extern i32 g_unk0095fe0c;
extern i32 g_unk0095fe08;
extern i32 g_unk0095fe68;
extern i32 g_unk0095fe6c;
extern i32 g_unk0095fe70;
extern i32 g_unk0095fe74;
extern i32 g_unk0095fe78;
extern i32 g_unk0095fe7c;
extern i32 g_unk0095fe80;
extern i32 g_unk0095fe84;
extern i32 g_unk0095fe8c;
extern i32 g_unk0095fe90;
extern i32 g_unk0095fe94;
extern i32 g_unk0095fe98;
extern i32 g_unk0095fe9c;
extern i32 g_unk0095fea0;
extern i32 g_unk0095fea4;
extern i32 g_unk0095fea8;
extern i32 g_unk0095feb4;
extern i32 g_unk0095febc;
extern i32 g_unk0095fec0;
extern i32 g_unk0095fec8;
extern i32 g_unk0095fec4;
extern i32 g_unk0095fe88;
extern i32 LEGOHINT_FREEPLAYTOGGLE;
extern i32 g_unk0095fecc;
extern i32 g_unk0095fed4;
void HintSys_Setup_005d4d70(void *fn, i32 a, i32 b, i32 c);
HINT *Hint_FindHint(i32 id);

void FUN_00477ec0(void) {
  g_unk0095fda8 = 0x191;
  g_unk0095fdac = 0x192;
  g_unk0095fdb0 = 0x194;
  g_unk0095fdb4 = 0x195;
  g_unk0095fdbc = 0x197;
  g_unk0095fe38 = 0x198;
  g_unk0095fe3c = 0x19a;
  g_unk0095fda4 = 0x1a4;
  g_unk0095fdc8 = 0x1a5;
  g_unk0095fdcc = 0x1a6;
  PushBlockHintId = 0x1a8;
  g_unk0095fe0c = 0x1a9;
  g_unk0095fe08 = 0x1aa;
  g_unk0095fe68 = 0x196;
  g_unk0095fe6c = 0x199;
  g_unk0095fe70 = 0x1ab;
  g_unk0095fe74 = 0x1ac;
  g_unk0095fe78 = 0x1ad;
  g_unk0095fe7c = 0x1ae;
  g_unk0095fe80 = 0x1af;
  g_unk0095fe84 = 0x1b0;
  g_unk0095fe8c = 0x1b2;
  g_unk0095fe90 = 0x1b3;
  g_unk0095fe94 = 0x1b4;
  g_unk0095fe98 = 0x1b5;
  g_unk0095fe9c = 0x1b7;
  g_unk0095fea0 = 0x1b6;
  g_unk0095fea4 = 0x1b8;
  g_unk0095fea8 = 0x19c;
  g_unk0095feac = 0x1c0;
  g_unk0095feb0 = 0x1c1;
  g_unk0095feb4 = 0x1bf;
  g_unk0095feb8 = 0x1f1;
  g_unk0095febc = 0x1e9;
  g_unk0095fec0 = 0x1ea;
  g_unk0095fec8 = 0x1ec;
  g_unk0095fec4 = 0x1ef;
  g_unk0095fe88 = 0x1b1;
  LEGOHINT_FREEPLAYTOGGLE = 0x190;
  g_unk0095fecc = 0x1bb;
  g_unk0095fed0 = 0x1bc;
  g_unk0095fed4 = 0x1b9;
  HintSys_Setup_005d4d70(0, (i32)g_unk0093bde8, (i32)Game_->hints_done, 3);
  (*(void **)&g_unk00ac5f3c) = Hint_FindHint(g_unk0095fe88);
}
