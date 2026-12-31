// batman/shop_unk.cpp: placed by tools/new.py; file name unproven.

#include "shop_unk.h"
#include "../gameapi/characterdata_unk.h"
#include "../gameapi/cheat_types.h"
#include "../gameapi/cheatsystem_unk.h"
#include "../gameapi/collection_unk.h"
#include "../gameapi/cutsceneplayer_unk.h"
#include "../gameapi/door_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/nu3d/nugscn_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec4.h"
#include "gamesave_unk.h"
#include "interactivedisplaymanager_unk.h"
#include "leveldata_unk.h"
#include "optionssave_unk.h"
#include "unk_00431950.h"
#include "worldinfo_type_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <string.h>
typedef int (*Unk4ecaa0Fn)(int);

i32 g_unk00942cc4 = -1;
i32 g_unk00942cc8 = -1;
i32 g_unk00942ccc = -1;
i32 g_unk00942cd0 = -1;
i32 g_unk00942cd4 = 128;
static f32 g_unk00942cd8 = 0.35f;
f32 g_unk00942cdc = 0.5f;
static f32 g_unk00942ce0 = 0.9f;
static f32 g_unk00942ce4 = 0.9f;
static f32 g_unk00942ce8 = 0.28f;
static f32 g_unk00942cf0 = 0.9f;
static f32 g_unk00942cf4 = 0.9f;
static f32 g_unk00942cf8 = 1.6f;
static f32 g_unk00942cfc = 1.6f;
static f32 g_unk00942d00 = 1.6f;
static f32 g_unk00942d08 = 1.6f;
static f32 g_unk00942d0c = 1.6f;
static f32 g_unk00942d10 = 0.045f;
static f32 g_unk00942d14 = 0.045f;
static f32 g_unk00942d18 = 0.045f;
static f32 g_unk00942d1c = 0.05f;
static f32 g_unk00942d24 = 0.045f;
static f32 g_unk00942d28 = 0.045f;
static f32 g_unk00942d2c = 0.045f;
static f32 g_unk00942d30 = 0.075f;
f32 g_unk00942d34 = 0.02f;
f32 g_unk00942d38 = 0.05f;
char g_unk00942d3c[37] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
f32 g_unk00942d64 = 0.8f;
f32 g_unk00942d68 = 1.2f;
f32 g_unk00942d6c = 1.0f;
f32 g_unk00942d70 = 0.0125f;
char g_unk00942d74[8] = "AAAAAA";
f32 g_unk00942dd0[4] = {0.0f, 0.0f, 0.0f, 1.0f};
f32 g_unk00942e7c = -0.005f;
f32 g_unk00942e80 = 0.005f;
f32 g_unk00942e84 = -0.006f;
f32 g_unk00942e88 = 0.125f;
f32 g_unk009cbbd0 = 0.0f;
i32 g_unk009cbbd4 = 0;
static i32 g_unk009cbbd8 = 0;
f32 g_unk009cbbdc = 0.0f;
f32 g_unk009cbbe0 = 0.0f;
f32 g_unk009cbbe4 = 0.0f;
f32 g_unk009cbbe8 = 0.0f;
f32 g_unk009cbbec = 0.0f;
f32 g_unk009cbbf0 = 0.0f;
f32 g_unk009cbbf8 = 0.0f;
f32 g_unk009cbbfc = 0.0f;
f32 g_unk009cbc00 = 0.0f;
f32 g_unk009cbc04 = 0.0f;
static i32 g_unk009cbc08 = 0;
static i32 g_unk009cbc10 = 0;
static f32 g_unk009cbc14 = 0.0f;
void (*g_unk009cbc18[3])() = {0};
f32 g_unk009cbc28 = 0.0f;
static i32 g_unk009cbc2c = 0;
i32 g_unk009cbc30 = 0;
static i32 g_unk009cbc34 = 0, g_unk009cbd10 = 0, g_unk009cbc0c = 0,
           g_unk009cbc24 = 0, g_unk009cbc8c = 0;
static Unk4ecaa0Fn g_unk009cbc38 = 0;
char g_unk009cbc48[64] = {0}; // the line below it
static void (*g_unk009cbc88)() = 0;
static int g_unk009cbc90 = 0;
static i32 g_unk009cbc94[3] = {0}, g_unk009cbc3c[3] = {0};
i32 g_unk009cbca0 = 0;
static int g_unk009cbca4 = 0;
char g_unk009cbca8[64] = {0}; // the item's name
i32 g_unk009cbce8 = 0;
f32 g_unk009cbcfc = 0.0f;
Unk4ecaa0Fn g_unk009cbd00[3] = {0};
f32 g_unk009cbd0c = 0.0f;
i32 g_unk009cbd14 = 0;
Unk004e59a0Ent *g_unk009cbd18 = 0;
f32 g_unk009cbd1c = 0.0f;
static i32 g_unk009cbd20 = 0;
static i32 g_unk009cbd24 = 0;
static i32 g_unk009cbd2c = 0;
static i32 g_unk009cbd30 = 0, g_unk009cbd34 = 0, g_unk009cbd38 = 0;
i32 g_unk009cbd48 = 0;
f32 g_unk009cbd98 = 0.0f;
static i32 g_unk009cbda8 = 0;
static f32 g_unk009cbdac = 0.0f;
static i32 g_unk009cbdb0 = 0, g_unk009cbdb4 = 0;

void NuMtxSetRotateXYZVU0(numtx_s *matrix, NUANGVEC *angles);
static void FUN_004e5600(i32 matrix, i32 x, i32 y, i32 z);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);

static void FUN_004e5600(i32 matrix, i32 x, i32 y, i32 z) {
  NUANGVEC angles;
  angles.x = x;
  angles.y = y;
  angles.z = z;
  NuMtxSetRotateXYZVU0((numtx_s *)matrix, &angles);
}
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
static void NuMtxRotateXInline(f32 *m, i32 a);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static void NuMtxRotateYInline(f32 *m, i32 a);
static void NuMtxRotateZInline(f32 *m, i32 a);

#if 0

struct shopitem_s {
    char name[0x40];
    char special_name[0x20];
    i16 item_id;
    u8 type;
    u8 unlocked;
    i32 price;
    nuhspecial_s special;
};

struct GAMESAVE_s Game;

void PlaySfx(char *name, nuvec_s *pos);

static f32 pickedbing;

NUVEC SubShelfPos[7] = {};

#endif
bool FUN_004e5960() { return g_unk009cbc10 != 0; }

void FUN_004e5970(SHOP_s *s, i32 b, f32 t) {
  s->move_time = s->move_duration = t;
  s->move_direction = b;
}
void PlaySfx(char *name, nuvec_s *pos);
void GameCam_HitJudder(void);
void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 flag);

extern i32 g_unk00aaf8fc;
extern i32 COMPLETIONPOINTS;
extern i32 CompletionPointInfo[7];

void Unk_004e59a0(Unk004e59a0Ent *e) {
  g_unk009cbd18 = e;
  g_unk009cbca0 = 0;
  if (e != 0) {
    while (e->id != -1 && g_unk009cbca0 < 0x40) {
      if (e->f8 == 0) {
        e->b2 = 0;
      }
      if (e->f8 > 0 && e->b2 != 3 && e->b2 != 4) {
        COMPLETIONPOINTS += g_unk00aaf8fc;
        CompletionPointInfo[5] += g_unk00aaf8fc;
      }
      g_unk009cbca0++;
      e++;
    }
  }
}

i32 FUN_004e5a30(void) {
  for (i32 i = 0; i < g_unk009cbca0; i++) {
    u8 t = g_unk009cbd18[i].b2;
    if (t != 0 && t != 4) {
      if ((((__int64)1 << (i % 32)) & (u64)Game_->shop_hints[i / 32]) == 0)
        return 0;
    }
  }
  return 1;
}

i32 FUN_004e5ae0(WORLDINFO_s *a) {
  SHOP_s *s = a->shop;
  if (s == 0) {
    return 0;
  }
  if (s->mode == 3) {
    return 0;
  }
  if (s->mode == 4) {
    return 0;
  }
  return InteractiveDisplayManager::IsDisplayOfClassInteractiveMode(
             "ShopComputer") == 0;
}

static void Shop_BuyCheatFx() {
  PlaySfx("Shop_BuyCheat", 0);
  GameCam_HitJudder();
  NewRumbleAllPlayers(0.0f, 0.0f, 2, 1);
}
extern COLLECTION_s g_unk009c48ec;

i32 NuAtan2D(f32 dx, f32 dy);
struct nugspline_s *NuSplineFind(struct nugscn_s *scene, char *name);

static __declspec(noinline) void FUN_004e5b70(char *name) {
  SHOP_s *s = WORLD->shop;
  if (s == 0)
    return;
  s->shelf_top = NuSplineFind(WORLD->current_gscn, name);
  s->shelf_bottom = NuSplineFind(WORLD->current_gscn, name);
  s->shelf_codes = NuSplineFind(WORLD->current_gscn, name);
  if (s->shelf_top == 0 || s->shelf_bottom == 0 || s->shelf_codes == 0)
    return;
  i32 n1 = s->shelf_top->length;
  i32 n2 = s->shelf_bottom->length;
  i32 i;
  nuvec_s first;
  nuvec_s last;
  nuvec_s d;
  memset(s->sub_pos, 0, sizeof(s->sub_pos));
  memset(s->shelf_pos, 0, sizeof(s->shelf_pos));
  for (i = 0; i < n1; i++)
    s->shelf_pos[i] = s->shelf_top->pts[i];
  for (i = 0; i < n2; i++)
    s->sub_pos[i] = s->shelf_bottom->pts[i];
  first = *s->shelf_top->pts;
  last = s->shelf_top->pts[n1];
  NuVecSub(&d, &last, &first);
  s->shelf_angle = (u16)NuAtan2D(d.x, d.z);
}

static void FUN_004e5d80(SHOP_s *o) {
  i32 i = 0;
  for (; i < g_unk009c48ec.count; i++) {
    COLLECTID *s = g_unk009c48ec.list;
    u32 b = s[i].price;
    u16 a = s[i].id;
    o->characters[i].item_id = a;
    o->characters[i].price = b;
  }
}
static void FUN_004e5e00(struct nugscn_s *scene, char *name, i32 count,
                         struct nugspline_s **out, u16 *angle) {
  *out = NuSplineFind(scene, name);
  if (*out != 0) {
    if ((*out)->length != count) {
      *out = 0;
      return;
    }
    nuvec_s *pts = (*out)->pts;
    *angle = NuAtan2D(pts[5].x - pts->x, pts[5].z - pts->z) - 0x4000;
  }
}

i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 flag);
extern "C" void NuSpecialSetVisibility(void *special_ptr, i32 visible);

i32 NuAtan2D(f32 dx, f32 dy);
nugspline_s *NuSplineFind(nugscn_s *scene, char *name);

struct CHEATSYSTEM_s;
extern CHEATSYSTEM_s *CheatSystem;
void UnlockCheat(i32 cheat);
i32 Cheat_SetOn(struct CHEAT_s *cheat, i32 on, i32 unused);

static void __fastcall Shop_Init(SHOP_s *s) {
  char name[32];
  i32 i;
  s->cheat_count = 0;
  for (i = 0; i < CheatSystem->cheats_count; i++) {
    u64 flags = CheatSystem->cheats[i].cheat->flags;
    if ((flags & 0x1000000) == 0 && (flags & 0x2000000) == 0) {
      NuStrCpy(s->cheats[s->cheat_count].special_name,
               CheatSystem->cheats[i].name);
      NuSpecialFind(WORLD->current_gscn, &s->cheats[s->cheat_count].special,
                    s->cheats[s->cheat_count].special_name, 1);
      s->cheats[s->cheat_count].item_id = (u16)i;
      s->cheats[s->cheat_count].type = 2;
      s->cheats[s->cheat_count].unlocked = 0;
      if (((u64)1 << (s->cheat_count % 32)) &
          Game_->shop_cheats[s->cheat_count / 32]) {
        s->cheats[s->cheat_count].unlocked = 1;
        UnlockCheat(i);
        if ((CheatSystem->cheats[i].cheat->flags & 0x4000000) != 0) {
          Cheat_SetOn(CheatSystem->cheats[i].cheat, 1, 1);
        }
      }
      s->cheats[s->cheat_count].price = (u32)CheatSystem->cheats[i].price;
      s->cheat_angles[s->cheat_count] =
          (u16)(10922.0 + qrand() * (f64)(1.0f / 65535.0f) * 10922.0);
      s->cheat_count = s->cheat_count + 1;
    }
  }
  for (i = 0; i < s->cheat_count; i++) {
    NuStrCpy(name, s->cheats[i].special_name);
    NuStrCat(name, "b");
    NuSpecialFind(WORLD->current_gscn, &s->cheat_blanks[i], name, 1);
  }
  {
    nugscn_s *scene = WORLD->current_gscn;
    nugspline_s *spl = NuSplineFind(scene, "extras_spline");
    s->cheats_spline = spl;
    if (spl != 0) {
      if (spl->length != 7) {
        s->cheats_spline = 0;
      } else {
        f32 *pts = (f32 *)spl->pts;
        s->cheats_angle =
            NuAtan2D(pts[0xf] - pts[0], pts[0x11] - pts[2]) - 0x4000;
      }
    }
  }
  s->cheats_cam = NuSplineFind(WORLD->current_gscn, "extras_cam");
  s->cheats_points = NuSplineFind(WORLD->current_gscn, "extras");
  NuSpecialFind(WORLD->current_gscn, &s->cheats_blank, "extras_blank", 1);
}

static void FUN_004e62b0(SHOP_s *s) {
  char name[32];
  i32 i;
  s->suit_count = 0;
  for (i = 0; i < CheatSystem->cheats_count; i++) {
    if ((CheatSystem->cheats[i].cheat->flags & 0x2000000) != 0) {
      NuStrCpy(s->suits[s->suit_count].special_name,
               CheatSystem->cheats[i].name);
      NuSpecialFind(WORLD->current_gscn, &s->suits[s->suit_count].special,
                    s->suits[s->suit_count].special_name, 1);
      s->suits[s->suit_count].item_id = (u16)i;
      s->suits[s->suit_count].type = 5;
      s->suits[s->suit_count].unlocked = 0;
      if (((u64)1 << (s->suit_count % 32)) &
          Game_->shop_suits[s->suit_count / 32]) {
        s->suits[s->suit_count].unlocked = 1;
        UnlockCheat(i);
        if ((CheatSystem->cheats[i].cheat->flags & 0x2000000) != 0) {
          Cheat_SetOn(CheatSystem->cheats[i].cheat, 1, 1);
        }
      }
      s->suits[s->suit_count].price = (u32)CheatSystem->cheats[i].price;
      s->suit_count = s->suit_count + 1;
    }
  }
  for (i = 0; i < s->suit_count; i++) {
    NuStrCpy(name, s->suits[i].special_name);
    NuStrCat(name, "b");
    NuSpecialFind(WORLD->current_gscn, &s->suit_blanks[i], name, 1);
  }
  {
    nugscn_s *scene = WORLD->current_gscn;
    nugspline_s *spl = NuSplineFind(scene, "extras_spline");
    s->suits_spline = spl;
    if (spl != 0) {
      if (spl->length != 7) {
        s->suits_spline = 0;
      } else {
        f32 *pts = (f32 *)spl->pts;
        s->suits_angle =
            NuAtan2D(pts[0xf] - pts[0], pts[0x11] - pts[2]) - 0x4000;
      }
    }
  }
  s->suits_cam = NuSplineFind(WORLD->current_gscn, "extras_cam");
}

static void FUN_004e6610(SHOP_s *obj) {
  nuhspecial_s *sp = &obj->code_symbols[0];
  nugspline_s *spline;
  for (char c = 'a'; c <= 'z'; c++, sp++) {
    char name[16];
    memset(name, 0, sizeof(name));
    NuSPrintf(name, "shop_%c", c);
    if (NuSpecialFind(WORLD->current_gscn, sp, name, 1)) {
      NuSpecialSetVisibility(sp, 0);
    }
  }
  sp = &obj->code_symbols[26];
  for (char c = '0'; c <= '9'; c++, sp++) {
    char name[16];
    memset(name, 0, sizeof(name));
    NuSPrintf(name, "shop_%c", c);
    if (NuSpecialFind(WORLD->current_gscn, sp, name, 1)) {
      NuSpecialSetVisibility(sp, 0);
    }
  }
  spline = NuSplineFind(WORLD->current_gscn, "codes_spline");
  obj->codes_spline = spline;
  if (spline != 0) {
    if (spline->length != 6) {
      obj->codes_spline = 0;
    } else {
      f32 *pts = (f32 *)spline->pts;
      obj->codes_angle = NuAtan2D(pts[15] - pts[0], pts[17] - pts[2]) - 0x4000;
    }
  }
  WORLDINFO_s *world = WORLD;
  obj->codes_cam = NuSplineFind(world->current_gscn, "codes_cam");
}

static void FUN_004e6800(SHOP_s *obj) {
  nuhspecial_s *sp = &obj->cutscene_digits[0];
  for (char c = '0'; c <= '9'; c++, sp++) {
    char name[16];
    memset(name, 0, sizeof(name));
    NuSPrintf(name, "cutscene_%c", c);
    if (NuSpecialFind(WORLD->current_gscn, sp, name, 1)) {
      NuSpecialSetVisibility(sp, 0);
    }
  }
}
extern f32 FRAMETIME;
extern f32 HubEpisodeTitleY;
extern f32 HubEpisodeSubtitleY;
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                            f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                            u8 green, u8 blue, f32 max_width, i32 max_lines,
                            void *message_box, i32 suppress_draw, i32 alpha);

static void Unk004e68c0() {
  SHOP_s *s = WORLD->shop;
  if (s != 0 && s->unlocked_timer > 0.0f) {
    if (s->unlocked_name != 0 && s->unlocked_timer < 3.1499998569488525 &&
        NuFmod(s->unlocked_timer, 0.35f) < 0.175f) {
      SmartTextEx(s->unlocked_name, 0.0f,
                  (f32)((HubEpisodeTitleY + HubEpisodeSubtitleY) * 0.5), 1.0f,
                  0.8f, 0.8f, 0.8f, 0, 0, 255, 0, 1.7f, 1, 0, 0, 128);
    }
    s->unlocked_timer -= FRAMETIME;
  }
}

void NuMtxScaleVU0(numtx_s *matrix, nuvec_s *scale);
i32 NuSpecialExistsFn(nuhspecial_s *sp);
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

struct COLLECTID;
COLLECTID *CollectIDUnlocked(i32 id);
i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);

static void FUN_004e6a00(shopitem_s *item, nuvec_s *pos, f32 scale, f32 ypush,
                         u16 xrot, u16 yrot, u16 zrot) {
  SHOP_s *s = WORLD->shop;
  if (s != 0) {
    pos->z = (f32)(pos->z + (f64)0.4f);
    if (s->character_count > 0) {
      if (NuSpecialExistsFn(&s->library_icon) != 0) {
        i32 id;
        i32 unavail;
        f32 alpha;
        f32 sc[3];
        f32 m[16];
        i32 icon;
        if (item == &s->categories[1]) {
          item = s->characters -
                 (i32)(NuFmod(GameTimer.time_elapsed,
                              (f32)(s->character_count * (f64)0.2f)) /
                       (f64)-0.2f);
        }
        id = item->item_id;
        unavail = 1;
        if (CollectIDUnlocked(id) != 0 && item->unlocked == 1) {
          unavail = 0;
        }
        alpha = CollectIDUnlocked(id) != 0 ? 1.0f : 0.5f;
        sc[0] = sc[1] = sc[2] = (f32)(scale * 3.0);
        NuMtxSetScale((numtx_s *)m, (nuvec_s *)sc);
        pos->x = (f32)(pos->x - (f64)0.02f);
        pos->z = (f32)(pos->z - (f64)0.4f);
        NuMtxTranslate((numtx_s *)m, pos);
        m[13] = m[13] + ypush;
        NuSpecialDrawAtAlpha(&s->library_icon, (numtx_s *)m, 1.0f);
        sc[0] = sc[1] = sc[2] = scale;
        NuMtxSetScale((numtx_s *)m, (nuvec_s *)sc);
        NuMtxRotateXInline(m, xrot);
        NuMtxRotateYInline(m, yrot);
        NuMtxRotateZInline(m, zrot);
        pos->x = (f32)(pos->x + (f64)0.02f);
        NuMtxTranslate((numtx_s *)m, pos);
        m[13] = m[13] + ypush;
        icon = CDataList[id].icon_model;
        if (icon != -1) {
          if (unavail != 0) {
            icon = icon + 1;
          }
          if (WORLD->lev_objs[icon].active) {
            NuSpecialDrawAtAlpha(&WORLD->lev_objs[icon].special, (numtx_s *)m,
                                 alpha);
          }
        }
      }
    }
  }
}

static void FUN_004e6c90(nuhspecial_s *sp, nuvec_s *pos, f32 scale, f32 ypush,
                         u16 xrot, u16 yrot, u16 zrot, f32 extra) {
  f32 s[3];
  i32 r[3];
  f32 m[16];
  if (pos != 0 && NuSpecialExistsFn(sp) != 0) {
    r[0] = xrot;
    r[1] = yrot;
    r[2] = zrot;
    NuMtxSetRotateXYZVU0((numtx_s *)m, (NUANGVEC *)r);
    s[0] = s[1] = s[2] = scale;
    if (extra != 0.0f) {
      s[0] = extra + scale;
    }
    NuMtxScaleVU0((numtx_s *)m, (nuvec_s *)s);
    *(nuvec_s *)(m + 12) = *pos;
    m[13] = m[13] + ypush;
    NuSpecialDrawAt(sp, (numtx_s *)m);
  }
}
static void Shop_DrawItem(shopitem_s *item, nuvec_s *pos, f32 scale, f32 alpha,
                          i32 opaque, f32 ypush, u16 xrot, u16 yrot, u16 zrot) {
  f32 s[3];
  i32 r[3];
  f32 m[16];
  if (item != 0 && pos != 0 && NuSpecialExistsFn(&item->special) != 0) {
    r[0] = xrot;
    r[1] = yrot;
    r[2] = zrot;
    NuMtxSetRotateXYZVU0((numtx_s *)m, (NUANGVEC *)r);
    s[0] = s[1] = s[2] = scale;
    NuMtxScaleVU0((numtx_s *)m, (nuvec_s *)s);
    *(nuvec_s *)(m + 12) = *pos;
    m[13] = m[13] + ypush;
    if (opaque != 0) {
      NuSpecialDrawAt(&item->special, (numtx_s *)m);
    } else {
      NuSpecialDrawAtAlpha(&item->special, (numtx_s *)m, alpha);
    }
  }
}

void FUN_004e6e80(SHOP_s *s, i32 unused) {
  Shop_DrawItem(&s->categories[0], &s->shelf_pos[0], s->category_scale[0], 1.0f,
                1, s->category_push[0] + g_unk00942e84, 0, s->shelf_angle, 0);
  FUN_004e6a00(&s->categories[1], &s->shelf_pos[1], s->category_scale[1],
               s->category_push[1] + g_unk009cbd98, 0, s->shelf_angle, 0);
  Shop_DrawItem(&s->categories[2], &s->shelf_pos[2], s->category_scale[2], 1.0f,
                1, s->category_push[2] + g_unk00942e80, 0, s->shelf_angle, 0);
  FUN_004e6c90(&s->code_blank, &s->shelf_pos[3], s->category_scale[3],
               s->category_push[3] + g_unk00942e7c, 0, s->shelf_angle, 0, 0.0f);
  Shop_DrawItem(&s->categories[3], &s->shelf_pos[3], s->category_scale[3], 1.0f,
                0, s->category_push[3] + g_unk00942e7c, 0, s->shelf_angle, 0);
  Shop_DrawItem(&s->categories[4], &s->shelf_pos[4], s->category_scale[4], 1.0f,
                1, s->category_push[4], 0, s->shelf_angle, 0);
}

struct Unk5d51c0Hint;
void FUN_005d50d0(i32 id, f32 duration, f32 repeat);
void Hint_SetHint(struct HINT *h_, i32 force, i32 arg3);
extern HINTSYS hintsys;

void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

extern "C" u32 CRC_ProcessStringIgnoreCase(const char *str);
i32 CutScenePlayer_GetId_0061d710(void);
struct CUT_PLAYER_ACTIVE *CutScenePlayer_Active_0061d700(void);
i32 Collection_Got(i32 id);
extern "C" void *__cdecl memset(void *p, int c, size_t n);
extern char **TTab;

extern nugscn_s *things_scene;

extern i32 g_unk00aca6c0;

void FUN_004e70a0(WORLDINFO_s *world) {
  SHOP_s *s = world->shop;
  i32 code_count;
  i32 i;
  if (s == 0) {
    memset(world->saved_game, 0, 0x7e18);
    s = world->shop = (SHOP_s *)GameBufferAlloc(&world->buffer_ptr,
                                                &world->buffer_end, 0x1404);
    memset(s, 0, sizeof(SHOP_s));
    s->hints = (shopitem_s *)GameBufferAlloc(&world->buffer_ptr,
                                             &world->buffer_end, 0x1d00);
    s->characters = (shopitem_s *)GameBufferAlloc(&world->buffer_ptr,
                                                  &world->buffer_end, 0x3a00);
    s->cheats = (shopitem_s *)GameBufferAlloc(&world->buffer_ptr,
                                              &world->buffer_end, 0x202c);
    s->cheat_angles =
        (u16 *)GameBufferAlloc(&world->buffer_ptr, &world->buffer_end, 0x8e);
    s->gold_bricks = (shopitem_s *)GameBufferAlloc(&world->buffer_ptr,
                                                   &world->buffer_end, 0x658);
    s->cutscenes = (shopitem_s *)GameBufferAlloc(&world->buffer_ptr,
                                                 &world->buffer_end, 0x3a00);
    s->suits = (shopitem_s *)GameBufferAlloc(&world->buffer_ptr,
                                             &world->buffer_end, 0x1d00);
  }
  s->categories[0].type = 0;
  NuStrCpy(s->categories[0].name, "Hint");
  NuStrCpy(s->categories[0].special_name, "info");
  NuSpecialFind(things_scene, &s->categories[0].special, "info", 1);
  s->categories[1].type = 1;
  s->categories[1].name[0] = 0;
  s->categories[1].special_name[0] = 0;
  memset(&s->categories[1].special, 0, sizeof(s->categories[1].special));
  s->categories[2].type = 2;
  NuStrCpy(s->categories[2].name, "Extra");
  NuStrCpy(s->categories[2].special_name, "tool_box");
  NuSpecialFind(world->current_gscn, &s->categories[2].special, "tool_box", 1);
  s->categories[3].type = 3;
  NuStrCpy(s->categories[3].name, "Code");
  NuStrCpy(s->categories[3].special_name, "shop_question");
  NuSpecialFind(world->current_gscn, &s->categories[3].special, "shop_question",
                1);
  s->categories[4].type = 4;
  NuStrCpy(s->categories[4].name, "Cut Scenes");
  NuStrCpy(s->categories[4].special_name, "FMV");
  NuSpecialFind(world->current_gscn, &s->categories[4].special, "fmv", 1);
  s->categories[5].type = 5;
  NuStrCpy(s->categories[5].name, "Suit Upgrades");
  NuStrCpy(s->categories[5].special_name, "tool_box");
  NuSpecialFind(world->current_gscn, &s->categories[5].special, "tool_box", 1);
  s->characters_end = 0;
  s->cheats_end = 0;
  s->suits_end = 0;
  memset(s->codes, 0, sizeof(s->codes));
  code_count = 0;
  s->character_count = 0;
  for (i = 0; i < g_unk009c48ec.count; i++) {
    if (i >= 128) {
      break;
    }
    COLLECTID *e = &g_unk009c48ec.list[i];
    if (e != 0) {
      i32 id = e->id;
      s->characters[s->character_count].type = 1;
      s->characters[s->character_count].unlocked = 0;
      if (((u64)1 << (s->character_count % 32)) &
          Game_->shop_characters[s->character_count / 32]) {
        s->characters[s->character_count].unlocked = 1;
      } else if (Collection_Got(id) != 0) {
        s->characters[s->character_count].unlocked = 1;
        Game_->shop_characters[s->character_count / 32] |=
            (u64)1 << (s->character_count % 32);
      }
      CHARACTERDATA *ent = &CDataList[id];
      if (ent->name_id != -1) {
        NuStrCpy(s->characters[s->character_count].name, TTab[ent->name_id]);
      } else {
        NuStrCpy(s->characters[s->character_count].name, ent->file);
      }
      memset(&s->characters[s->character_count].special, 0,
             sizeof(s->characters[s->character_count].special));
      if (code_count < 199) {
        s->codes[code_count] = CRC_ProcessStringIgnoreCase(e->cheat_code);
        code_count++;
      }
      s->character_count++;
    }
  }
  FUN_004e5d80(s);
  FUN_004e5e00(world->current_gscn, "characters", 7, &s->characters_spline,
               &s->characters_angle);
  s->characters_cam = NuSplineFind(world->current_gscn, "char_cam");
  s->characters_points = NuSplineFind(world->current_gscn, "characters");
  Shop_Init(world->shop);
  s->characters_end = code_count;
  for (i = 0; i < s->cheat_count; i++) {
    if (code_count < 199) {
      s->codes[code_count] = CRC_ProcessStringIgnoreCase(
          CheatSystem->cheats[s->cheats[i].item_id].code);
      code_count++;
    }
  }
  s->cheats_end = code_count;
  NuSpecialFind(world->current_gscn, &s->library_icon, "library_icon", 1);
  NuSpecialFind(world->current_gscn, &s->info_blank, "info_blank", 1);
  NuSpecialFind(world->current_gscn, &s->fmv_blank, "fmv_blank", 1);
  NuSpecialFind(world->current_gscn, &s->film, "shop_film1", 1);
  NuSpecialFind(world->current_gscn, &s->film_locked, "shop_film1b", 1);
  NuSpecialFind(world->current_gscn, &s->tool_blank, "tool_blank", 1);
  NuSpecialFind(world->current_gscn, &s->code_blank, "code_blank", 1);
  NuSpecialFind(things_scene, &s->question_icon, "question_icon", 1);
  NuSpecialFind(world->current_gscn, &s->up_arrow, "shop_upArrow", 1);
  NuSpecialFind(world->current_gscn, &s->cutscene_base, "cutscene_base", 1);
  FUN_004e6800(world->shop);
  FUN_004e62b0(world->shop);
  for (i = 0; i < s->suit_count; i++) {
    if (code_count < 199) {
      s->codes[code_count] = CRC_ProcessStringIgnoreCase(
          CheatSystem->cheats[s->suits[i].item_id].code);
      code_count++;
    }
  }
  s->suits_end = code_count;
  FUN_004e6610(world->shop);
  for (i = 0; i < g_unk009cbca0; i++) {
    s->hints[i].type = 0;
    s->hints[i].item_id = i;
    s->hints[i].price = g_unk009cbd18[i].f8;
    s->hints[i].unlocked = 0;
    if (((u64)1 << (i % 32)) & Game_->shop_hints[i / 32]) {
      s->hints[i].unlocked = 1;
    }
    if (s->hints[i].price == 0) {
      s->hints[i].unlocked = 1;
    }
    s->hints[i].special = s->code_symbols[i];
  }
  s->cam = NuSplineFind(world->current_gscn, "shop_cam");
  if (s->cam != 0) {
    s->cam_from = &s->cam->pts[0];
    s->cam_to = &s->cam->pts[1];
  } else {
    s->cam_from = 0;
    s->cam_to = 0;
  }
  FUN_004e5b70("shop_cam1");
  if (s->character_count > 0) {
    for (i = 0; i < 7; i++) {
      s->character_ring[i] = (i + s->character_count - 3) % s->character_count;
      if (s->characters_spline != 0) {
        s->character_pos[i] = s->characters_spline->pts[i];
      } else {
        s->character_pos[i] = s->sub_pos[i];
      }
    }
  }
  if (g_unk009cbca0 > 0) {
    for (i = 0; i < 7; i++) {
      s->hint_ring[i] = (i + g_unk009cbca0 - 3) % g_unk009cbca0;
      s->hint_pos[i] = s->sub_pos[i];
    }
  }
  if (s->cheat_count > 0) {
    for (i = 0; i < 7; i++) {
      s->cheat_ring[i] = (i + s->cheat_count - 3) % s->cheat_count;
      s->cheat_pos[i] = s->sub_pos[i];
    }
  }
  for (i = 0; i < 7; i++) {
    s->letter_ring[i] = (i + 11) % 14;
    s->letter_pos[i] = s->sub_pos[i];
  }
  g_unk00942cd4 = CutScenePlayer_GetId_0061d710();
  for (i = 0; i < g_unk00942cd4; i++) {
    if (i >= 128) {
      break;
    }
    s->cutscenes[i].type = 4;
    s->cutscenes[i].item_id = i;
    s->cutscenes[i].price = 0;
    s->cutscenes[i].special = s->categories[4].special;
    s->cutscenes[i].unlocked = 0;
  }
  s->cutscenes_cam = NuSplineFind(world->current_gscn, "cut_cam");
  s->cutscenes_spline = NuSplineFind(world->current_gscn, "cut_cam");
  if (g_unk00aca6c0 == 0 && g_unk00942cd4 > 0) {
    for (i = 0; i < 7; i++) {
      s->cutscene_ring[i] = (i + g_unk00942cd4 - 3) % g_unk00942cd4;
      s->cutscene_pos[i] = s->sub_pos[i];
    }
  }
  if (s->suit_count > 0) {
    for (i = 0; i < 7; i++) {
      s->suit_ring[i] = (i + s->suit_count - 3) % s->suit_count;
      s->suit_pos[i] = s->sub_pos[i];
    }
  }
  g_unk009cbbd4 = 0;
  g_unk009cbbdc = 0.4f;
  g_unk009cbc14 = 1.0f;
  g_unk009cbcfc = 1.4f;
  g_unk009cbce8 = g_unk00aca6c0 != 0 ? g_unk009cbc30 : 0;
  g_unk009cbd0c = 1.4f;
  g_unk009cbc04 = 1.0f;
  g_unk009cbbd0 = 1.0f;
  s->category_normal_scale[0] = g_unk00942ce0;
  s->category_normal_scale[1] = g_unk00942ce8;
  s->category_normal_scale[2] = g_unk00942ce4;
  s->category_normal_scale[3] = 1.0f;
  s->category_normal_scale[4] = g_unk00942cf0;
  s->category_normal_scale[5] = g_unk00942cf4;
  s->category_selected_scale[0] = g_unk00942ce0 * g_unk00942cf8;
  s->category_selected_scale[1] = g_unk00942ce8 * g_unk00942cfc;
  s->category_selected_scale[2] = g_unk00942ce4 * g_unk00942d00;
  s->category_selected_scale[3] = s->category_normal_scale[3];
  s->category_selected_scale[4] = g_unk00942cf0 * g_unk00942d08;
  s->category_selected_scale[5] = g_unk00942cf4 * g_unk00942d0c;
  s->category_selected_push[0] = g_unk00942d10;
  s->category_selected_push[1] = g_unk00942d14;
  s->category_selected_push[2] = g_unk00942d18;
  s->category_selected_push[3] = g_unk00942d1c;
  s->category_selected_push[4] = g_unk00942d24;
  s->category_selected_push[5] = g_unk00942d28;
  s->category_normal_push[0] = 0.0f;
  s->category_normal_push[1] = 0.0f;
  s->category_normal_push[2] = -0.005f;
  s->category_normal_push[5] = -0.005f;
  s->category_normal_push[3] = 0.0f;
  s->category_normal_push[4] = 0.0f;
  for (i = 0; i < 6; i++) {
    s->category_scale[i] = s->category_normal_scale[i];
    s->category_push[i] = s->category_normal_push[i];
  }
  s->f105c = g_unk00942d2c;
  s->f1060 = g_unk00942d30;
  s->selected_push = 0.05f;
  s->normal_push = 0.02f;
  s->left_push = 0.02f;
  s->right_push = 0.02f;
  s->middle_push = 0.05f;
  memset(s->letter_lift, 0, sizeof(s->letter_lift));
  s->cutscene_player = CutScenePlayer_Active_0061d700();
}

static __declspec(noinline) i32 FUN_004e8160(shopitem_s *items, i32 index) {
  return Game_->coins >= items[index].price;
}
static i32 BuyShopItem(SHOP_s *shop, shopitem_s *items, i32 index, i32 charge) {
  u32 *bits = NULL;
  u8 *type = &items[index].type;
  u8 t = *type;
  if (items[index].type == 0) {
    bits = Game_->shop_hints;
  } else if (*type == 1) {
    bits = Game_->shop_characters;
  } else if (*type == 2) {
    bits = Game_->shop_cheats;
    if ((CheatSystem->cheats[shop->cheats[index].item_id].cheat->flags &
         0x4000000) != 0) {
      Cheat_SetOn(CheatSystem->cheats[shop->cheats[index].item_id].cheat, 1, 1);
    }
  } else if (t == 4) {
    PlaySfx("MenuSelect", 0);
    return 1;
  } else if (t == 5) {
    bits = Game_->shop_suits;
    Cheat_SetOn(CheatSystem->cheats[shop->suits[index].item_id].cheat, 1, 1);
  }
  if (bits != NULL) {
    bits[index / 32] |= (u32)((u64)1 << (index % 32));
  }
  if (charge != 0) {
    Game_->coins -= items[index].price;
  }
  items[index].unlocked = 1;
  shop->bought_timer = g_unk00942cd8;
  if (*type == 0) {
    hintsys.display_elapsed = 0.0f;
    hintsys.alpha = 0.0f;
    FUN_005d50d0(g_unk009cbd18[shop->hints[shop->hint_ring[3]].item_id].id,
                 6.0f, 2.0f);
    Hint_SetHint(hintsys.active_hint, 1, 1);
  }
  if (charge != 0) {
    PlaySfx("Shop_BuyCheat", 0);
    GameCam_HitJudder();
    NewRumbleAllPlayers(0.0f, 0.0f, 2, 1);
  }
  return 1;
}

int FUN_005d5130(Unk004e59a0Ent *s);

static __declspec(noinline) i32 FUN_004e83f0(shopitem_s *o) {
  Unk004e59a0Ent *e = (g_unk009cbd18 ? &g_unk009cbd18[o->item_id] : 0);
  if (e == 0) {
    return 1;
  }
  return FUN_005d5130(e);
}

void AddToCompletionPoints(u32 points);
i32 AddToCollection(i32 id);
i32 FUN_0061d740(i32 index);
i32 FUN_0061d8a0(i32 index);
i32 Hub_CheckPlayerFlag(WORLDINFO_s *o_);

i32 CheatUnlocked(i32 cheat);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
extern f32 CoinTotalScale;
extern i32 CHARCOUNT;
extern i32 g_unk00aca6c0;
extern i32 g_unk009c86e4;
extern i32 g_unk00aaf8f8;
extern i32 g_unk00aaf8d0;
extern NUVEC4 g_unk00aca6f0[2];
struct GameObject_s;
extern GameObject_s *Player[8];
struct GameObject_s;

static i32 SelectSubItem(SHOP_s *shop, shopitem_s *items, i32 idx) {
  if (0) {
    // Something in this object calls these and the call is optimised out: the
    // original has a copy of each. Which function it is isn't known.
    FUN_004e5600(0, 0, 0, 0);
    FUN_004e8160(0, 0);
  }
  i32 bought = 0;
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  shopitem_s *it = &items[idx];
  i32 id;
  switch (it->type) {
  case 1:
    if (it->unlocked == 1) {
      return 0;
    }
    id = it->item_id;
    if (id < 0 || id >= (i32)CHARCOUNT || Collection_Got(id) != 0) {
      return 0;
    }
    if (CollectIDUnlocked(id) == 0) {
      GameAudio_PlaySfx(0x45, 0, 0, 0);
      g_unk009cbc28 = 1.5f;
      return 0;
    }
    if (Game_->coins < it->price) {
      CoinTotalScale = 1.5f;
      return -1;
    }
    bought = AddToCollection(id);
    if (bought != 0) {
      AddToCompletionPoints(g_unk00aaf8d0);
    }
    break;
  case 0: {
    id = it->item_id;
    if (items[idx].unlocked == 1 || it->price == 0) {
      break;
    }
    if (FUN_004e83f0(it) == 0) {
      GameAudio_PlaySfx(0x45, 0, 0, 0);
      g_unk009cbc28 = 1.5f;
      return 0;
    }
    if (Game_->coins < it->price) {
      CoinTotalScale = 1.5f;
      return -1;
    }
    char type = g_unk009cbd18[id].b2;
    if (type != 0 && type != 3 && type != 4) {
      AddToCompletionPoints(g_unk00aaf8fc);
    }
    bought = 1;
    break;
  }
  case 2: {
    id = it->item_id;
    if (it->unlocked == 1 || CheatUnlocked(id) != 0) {
      return 0;
    }
    char area = CheatSystem->cheats[id].b0f;
    if (area != -1 && (Game_->areas[area].flags7 & 1) == 0) {
      GameAudio_PlaySfx(0x45, 0, 0, 0);
      g_unk009cbc28 = 1.5f;
      return 0;
    }
    if (Game_->coins < it->price) {
      CoinTotalScale = 1.5f;
      return -1;
    }
    UnlockCheat(id);
    AddToCompletionPoints(g_unk00aaf8f8);
    bought = 1;
    break;
  }
  case 4: {
    char *p;
    if (FUN_0061d740(idx) == 0) {
      PlaySfx("MenuNoEntry", 0);
      g_unk009cbc28 = 1.5f;
      return 0;
    }
    g_unk00aca6c0 = (Hub_CheckPlayerFlag(world) != 0) + 1;
    p = (char *)Player[0] ? (char *)Player[0] + 0x5c : (char *)g_unk00942dd0;
    ((u32 *)&g_unk00aca6f0[0])[0] = ((u32 *)p)[0];
    ((u32 *)&g_unk00aca6f0[0])[1] = ((u32 *)p)[1];
    ((u32 *)&g_unk00aca6f0[0])[2] = ((u32 *)p)[2];
    p = (char *)Player[1] ? (char *)Player[1] + 0x5c : (char *)g_unk00942dd0;
    ((u32 *)&g_unk00aca6f0[1])[0] = ((u32 *)p)[0];
    ((u32 *)&g_unk00aca6f0[1])[1] = ((u32 *)p)[1];
    ((u32 *)&g_unk00aca6f0[1])[2] = ((u32 *)p)[2];
    g_unk009cbc34 = (i32)g_unk009cbc38;
    for (i32 i = 0; i < 3; i++) {
      g_unk009cbc94[i] = (i32)g_unk009cbc18[i];
      g_unk009cbc3c[i] = (i32)g_unk009cbd00[i];
    }
    g_unk009cbd10 = (i32)g_unk009cbc88;
    g_unk009cbc0c = g_unk009cbc10;
    g_unk009cbc24 = g_unk009cbc90;
    g_unk009cbc8c = g_unk009cbca4;
    g_unk009cbc30 = g_unk009cbce8;
    shop->saved_suit_scale = shop->category_scale[4];
    shop->saved_suit_push = shop->category_push[4];
    g_unk009cbc38 = 0;
    g_unk009cbc18[0] = 0;
    g_unk009cbd00[0] = 0;
    g_unk009cbc18[1] = 0;
    g_unk009cbd00[1] = 0;
    g_unk009cbc18[2] = 0;
    g_unk009cbd00[2] = 0;
    g_unk009cbc90 = 0;
    g_unk009cbca4 = 0;
    g_unk009cbd14 = 0;
    BuyShopItem(shop, items, idx, 0);
    shop->bought_timer = 0.0f;
    if (world != 0 && world->saved_game != 0) {
      GAMESAVE_s *saved = world->saved_game;
      saved->game_time = Game_->game_time;
      if (memcmp(saved, Game_, 0x7e18) != 0) {
        g_unk009c86e4 = 1;
      }
      FUN_0061d8a0(idx);
      return 1;
    }
    break;
  }
  case 5: {
    id = it->item_id;
    if (it->unlocked == 1 || CheatUnlocked(id) != 0) {
      return 0;
    }
    char area = CheatSystem->cheats[id].b0f;
    if (area != -1 && (Game_->areas[area].flags7 & 1) == 0) {
      GameAudio_PlaySfx(0x45, 0, 0, 0);
      g_unk009cbc28 = 1.5f;
      return 0;
    }
    if (Game_->coins < it->price) {
      CoinTotalScale = 1.5f;
      return -1;
    }
    UnlockCheat(id);
    AddToCompletionPoints(g_unk00aaf8f8);
    bought = 1;
    break;
  }
  default:
    return -1;
  }
  if (bought != 0) {
    BuyShopItem(shop, items, idx, 1);
  }
  return 1;
}

i32 GetUnk009cbce8() { return g_unk009cbce8; }
i32 GetUnk009cbbd4() { return g_unk009cbbd4; }

extern i16 g_unk009cc940;
extern i16 g_unk009cc944;
extern i16 g_unk009cc94c;
extern i16 g_unk009cc724;
extern i16 g_unk009cc830;
extern i16 g_unk009cc948;
extern i16 tUNKNOWN;
extern char **TTab;

char *FUN_004e8a50(i32 n) {
  if (n == 0) {
    return TTab[g_unk009cc940];
  }
  if (n == 1) {
    return TTab[g_unk009cc724];
  }
  if (n == 2) {
    return TTab[g_unk009cc948];
  }
  if (n == 3) {
    return TTab[g_unk009cc944];
  }
  if (n == 4) {
    return TTab[g_unk009cc830];
  }
  if (n == 5) {
    return TTab[g_unk009cc94c];
  }
  return TTab[tUNKNOWN];
}

static void Unk_004e8b10(void) {}
i32 *GetUnk009cbca8Ptr() { return (i32 *)g_unk009cbca8; }
i32 *GetUnk009cbc48Ptr() { return (i32 *)g_unk009cbc48; }
i32 *GetUnk00942d74Ptr() { return (i32 *)g_unk00942d74; }
i32 FUN_004e8b50() {
  if (g_unk009cbc88 == Unk004e68c0)
    return g_unk009cbd2c;
  return -1;
}

i32 FUN_004e8b70(i32 kind, i32 index, WORLDINFO_s *obj) {
  SHOP_s *p = obj->shop;
  if (p != 0) {
    switch (kind) {
    case 0:
      return p->hints[index].item_id;
    case 1:
      return p->characters[index].item_id;
    case 2:
      return p->cheats[index].item_id;
    case 4:
      return p->cutscenes[index].item_id;
    case 5:
      return p->suits[index].item_id;
    }
  }
  return -1;
}

char *FUN_004e8c40(i32 kind, i32 index, WORLDINFO_s *obj) {
  SHOP_s *p = obj->shop;
  if (p != 0) {
    switch (kind) {
    case 0:
      return (char *)&p->hints[index].special.scene;
    case 1:
      return (char *)&p->characters[index].special.scene;
    case 2:
      return (char *)&p->cheats[index].special.scene;
    case 4:
      return (char *)&p->cutscenes[index].special.scene;
    case 5:
      return (char *)&p->suits[index].special.scene;
    }
  }
  return 0;
}

i32 Unk004e8d00(i32 kind, WORLDINFO_s *obj_) {
  WORLDINFO_s *obj = obj_;
  SHOP_s *p = obj->shop;
  if (p == 0) {
    return 0;
  }
  switch (kind) {
  case 0:
    return g_unk009cbca0;
  case 1:
    return p->character_count;
  case 2:
    return p->cheat_count;
  case 4:
    return g_unk00942cd4;
  case 5:
    return p->suit_count;
  }
  return 0;
}

i32 GetUnk009cbd48() { return g_unk009cbd48; }

typedef int (*Unk4ecaa0Fn)(int);
f32 SeekLinearF(f32 current, f32 target, f32 step);
extern char g_str00859e14[];

COLLECTID *CollectIDUnlocked(i32 id);

i32 FUN_004e8d90(i32 kind, i32 idx) {
  SHOP_s *p;
  i32 r = 0;
  if (WORLD == 0) {
    return -1;
  }
  p = WORLD->shop;
  if (p == 0) {
    return -1;
  }
  switch (kind) {
  case 0:
    if (p->hints[idx].unlocked == 1) {
      r = 0;
    } else {
      r = p->hints[idx].price;
    }
    if (!FUN_004e83f0(&p->hints[idx])) {
      r = -1;
    }
    break;
  case 1:
    if (p->characters[idx].unlocked != 1 &&
        !Collection_Got(p->characters[idx].item_id)) {
      r = p->characters[idx].price;
    } else {
      r = 0;
    }
    if (!CollectIDUnlocked(p->characters[idx].item_id)) {
      r = -1;
    }
    break;
  case 2:
    if (p->cheats[idx].unlocked == 1) {
      r = 0;
    } else {
      r = p->cheats[idx].price;
    }
    {
      u32 id = p->cheats[idx].item_id;
      char c = CheatSystem->cheats[id].b0f;
      if (c != (char)-1 && !(Game_->areas[c].flags7 & 1)) {
        r = -1;
      }
    }
    break;
  case 4:
    r = FUN_0061d740(p->cutscenes[idx].item_id) ? 0 : -1;
    break;
  case 5:
    if (p->suits[idx].unlocked == 1) {
      r = 0;
    } else {
      r = p->suits[idx].price;
    }
    {
      u32 id = p->suits[idx].item_id;
      char c = CheatSystem->cheats[id].b0f;
      if (c != (char)-1 && !(Game_->areas[c].flags7 & 1)) {
        r = -1;
      }
    }
    break;
  }
  return r;
}

void CutScenePlayer_GetText(i32 id, char *title, char *subtitle, i32 mode);
i32 Cheat_GetRealRedBrickIndex(i32 slot, i32 flag);
extern i16 tUNKNOWN;
extern i16 g_unk009cc770;

// Fills the name and subtitle lines of the highlighted shelf item and notes
// its price.
static void DrawSubItemMenu2D(void) {
  char title[128];
  char subtitle[128];
  i32 buyable = 0;
  i32 show_name = 0;
  i32 has_sub = 0;
  memset(title, 0, sizeof(title));
  memset(subtitle, 0, sizeof(subtitle));
  g_unk009cbd48 = 0;
  SHOP_s *p = WORLD->shop;
  if (p == 0) {
    return;
  }
  shopitem_s *item = 0;
  char *name = 0;
  char *sub = 0;
  if (g_unk009cbce8 == 1) {
    i32 idx = g_unk009cbd34;
    item = &p->characters[idx];
    g_unk009cbbd4 = idx;
    name = item->name;
    if (item->unlocked == 1 || Collection_Got(item->item_id)) {
      show_name = 1;
      buyable = 0;
    } else {
      if (CollectIDUnlocked(item->item_id)) {
        show_name = 1;
        buyable = 1;
      } else {
        show_name = 1;
        g_unk009cbd48 = -1;
      }
    }
  } else if (g_unk009cbce8 == 0) {
    i32 idx = p->hint_ring[3];
    item = &p->hints[idx];
    g_unk009cbbd4 = idx;
    name = title;
    NuSPrintf(name, "- %i -", p->hint_ring[3] + 1);
    show_name = 1;
    has_sub = 0;
    if (item->unlocked == 1) {
      show_name = 0;
      buyable = 0;
    } else if ((u32)item->price > 0) {
      if (FUN_004e83f0(item)) {
        buyable = 1;
      } else {
        g_unk009cbd48 = -1;
      }
    } else {
      buyable = 0;
    }
  } else if (g_unk009cbce8 == 2) {
    i32 idx = g_unk009cbd30;
    item = &p->cheats[idx];
    g_unk009cbbd4 = idx;
    i32 id = item->item_id;
    NuStrCpy(subtitle, TTab[CheatSystem->cheats[id].cheat->text_id
                                ? *CheatSystem->cheats[id].cheat->text_id
                                : tUNKNOWN]);
    name = subtitle;
    if (item->unlocked == 1) {
      show_name = 1;
      buyable = 0;
    } else {
      i8 c = CheatSystem->cheats[id].b0f;
      if (c != -1 && !(Game_->areas[c].flags7 & 1)) {
        NuSPrintf(title, "%s %i", TTab[g_unk009cc770],
                  Cheat_GetRealRedBrickIndex(CheatSystem->cheats[id].b19, 0) +
                      1);
        show_name = 1;
        g_unk009cbd48 = -1;
      } else {
        show_name = 1;
        buyable = 1;
      }
    }
  } else if (g_unk009cbce8 == 4) {
    i32 id;
    g_unk009cbbd4 = id = g_unk009cbd38;
    i32 available = FUN_0061d740(id);
    g_unk009cbd48 = 0;
    CutScenePlayer_GetText(id, title, subtitle, available);
    show_name = 1;
    name = title;
    sub = subtitle[0] ? subtitle : 0;
    if (available && p->cutscene_player != 0) {
      has_sub = 1;
    } else {
      has_sub = 0;
      g_unk009cbd48 = -1;
    }
  } else if (g_unk009cbce8 == 5) {
    i32 idx = p->suit_ring[3];
    item = &p->suits[idx];
    i32 id = item->item_id;
    g_unk009cbbd4 = idx;
    NuStrCpy(
        title,
        TTab[CheatSystem->cheats[id].text_id ? *CheatSystem->cheats[id].text_id
                                             : tUNKNOWN]);
    sub = title;
    NuStrCpy(subtitle, TTab[CheatSystem->cheats[id].cheat->text_id
                                ? *CheatSystem->cheats[id].cheat->text_id
                                : tUNKNOWN]);
    name = subtitle;
    if (item->unlocked == 1) {
      show_name = 1;
      has_sub = 1;
      buyable = 0;
    } else {
      i8 c = CheatSystem->cheats[id].b0f;
      if (c != -1 && !(Game_->areas[c].flags7 & 1)) {
        NuSPrintf(title, "%s %i", TTab[g_unk009cc770],
                  Cheat_GetRealRedBrickIndex(CheatSystem->cheats[id].b19, 1) +
                      1);
        show_name = 1;
        g_unk009cbd48 = -1;
      } else {
        show_name = 1;
        has_sub = 1;
        buyable = 1;
      }
    }
  }
  g_unk009cbc48[0] = 0;
  g_unk009cbca8[0] = 0;
  if (g_unk009cbbe4 > 0.0f) {
    if (show_name) {
      if (sub && has_sub) {
        NuStrCpy(g_unk009cbc48, sub);
      }
      NuStrCpy(g_unk009cbca8, name);
    }
    if (buyable && item) {
      g_unk009cbd48 = item->price;
    }
  }
}

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

// Shifts the sub-shelf one item right and slides the items across
// (MoveSubItemsRight in saga).
static i32 FUN_004e94e0(SHOP_s *shop, nuvec_s *positions, i32 *ids, i32 count) {
  f32 t;
  f32 phase;
  f32 reverse_phase;
  if (shop->move_time <= 0.0f) {
    for (i32 i = 0; i < 6; ++i) {
      ids[i] = ids[i + 1];
    }
    ++ids[6];
    if (ids[6] >= count) {
      ids[6] = 0;
    }
    positions[0] = shop->sub_pos[0];
    positions[1] = shop->sub_pos[1];
    positions[2] = shop->sub_pos[2];
    positions[3] = shop->sub_pos[3];
    positions[4] = shop->sub_pos[4];
    positions[5] = shop->sub_pos[5];
    positions[6] = shop->sub_pos[6];
    shop->move_time = 0.0f;
    g_unk009cbc04 = g_unk009cbc14;
    g_unk009cbbd8 = 0;
    g_unk009cbd0c = g_unk009cbcfc;
    g_unk009cbbd0 = g_unk009cbc14;
    shop->left_push = shop->normal_push;
    shop->middle_push = shop->selected_push;
    shop->right_push = shop->normal_push;
    g_unk009cbbe8 = 0.0f;
    g_unk009cbbec = 0.4f;
    g_unk009cbbf0 = 0.8f;
    g_unk009cbbf8 = 0.8f;
    g_unk009cbbfc = 0.4f;
    g_unk009cbc00 = 0.0f;
    return 1;
  }
  t = 1.0f - shop->move_time / shop->move_duration;
  phase = t;
  reverse_phase = 1.0f - t;
  t = 1.0f - (NuSinApprox(0x4000 - (i32)((f64)t * -32768.0)) + 1.0f) * 0.5f;
  nuvec_s *shelf = &shop->sub_pos[0];
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[1].x = shelf[1].x + (shelf->x - shelf[1].x) * t;
  positions[1].y = shelf[1].y + (shelf->y - shelf[1].y) * t;
  positions[1].z = shelf[1].z + (shelf->z - shelf[1].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[2].x = shelf[2].x + (shelf[1].x - shelf[2].x) * t;
  positions[2].y = shelf[2].y + (shelf[1].y - shelf[2].y) * t;
  positions[2].z = shelf[2].z + (shelf[1].z - shelf[2].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[3].x = shelf[3].x + (shelf[2].x - shelf[3].x) * t;
  positions[3].y = shelf[3].y + (shelf[2].y - shelf[3].y) * t;
  positions[3].z = shelf[3].z + (shelf[2].z - shelf[3].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[4].x = shelf[4].x + (shelf[3].x - shelf[4].x) * t;
  positions[4].y = shelf[4].y + (shelf[3].y - shelf[4].y) * t;
  positions[4].z = shelf[4].z + (shelf[3].z - shelf[4].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[5].x = shelf[5].x + (shelf[4].x - shelf[5].x) * t;
  positions[5].y = shelf[5].y + (shelf[4].y - shelf[5].y) * t;
  positions[5].z = shelf[5].z + (shelf[4].z - shelf[5].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[6].x = shelf[6].x + (shelf[5].x - shelf[6].x) * t;
  positions[6].y = shelf[6].y + (shelf[5].y - shelf[6].y) * t;
  positions[6].z = shelf[6].z + (shelf[5].z - shelf[6].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  g_unk009cbd0c = g_unk009cbcfc + (g_unk009cbc14 - g_unk009cbcfc) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  g_unk009cbbd0 = g_unk009cbc14 + (g_unk009cbcfc - g_unk009cbc14) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  shop->middle_push =
      shop->selected_push + (shop->normal_push - shop->selected_push) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  shop->right_push =
      shop->normal_push + (shop->selected_push - shop->normal_push) * t;
  g_unk009cbbe8 = reverse_phase;
  g_unk009cbc00 = phase;
  return 0;
}

// Shifts the sub-shelf one item left and slides the items across
// (MoveSubItemsLeft in saga).
static i32 FUN_004e9d70(SHOP_s *shop, nuvec_s *positions, i32 *ids, i32 count) {
  f32 t;
  f32 phase;
  f32 reverse_phase;
  if (shop->move_time <= 0.0f) {
    for (i32 i = 6; i > 0; --i) {
      ids[i] = ids[i - 1];
    }
    --ids[0];
    if (ids[0] < 0) {
      ids[0] = count - 1;
    }
    positions[0] = shop->sub_pos[0];
    positions[1] = shop->sub_pos[1];
    positions[2] = shop->sub_pos[2];
    positions[3] = shop->sub_pos[3];
    positions[4] = shop->sub_pos[4];
    positions[5] = shop->sub_pos[5];
    positions[6] = shop->sub_pos[6];
    shop->move_time = 0.0f;
    g_unk009cbc04 = g_unk009cbc14;
    g_unk009cbbd8 = 0;
    g_unk009cbd0c = g_unk009cbcfc;
    g_unk009cbbd0 = g_unk009cbc14;
    shop->left_push = shop->normal_push;
    shop->middle_push = shop->selected_push;
    shop->right_push = shop->normal_push;
    g_unk009cbbe8 = 0.0f;
    g_unk009cbbec = 0.4f;
    g_unk009cbbf0 = 0.8f;
    g_unk009cbbf8 = 0.8f;
    g_unk009cbbfc = 0.4f;
    g_unk009cbc00 = 0.0f;
    return 1;
  }
  t = 1.0f - shop->move_time / shop->move_duration;
  phase = t;
  reverse_phase = 1.0f - t;
  t = 1.0f - (NuSinApprox(0x4000 - (i32)((f64)t * -32768.0)) + 1.0f) * 0.5f;
  nuvec_s *shelf = &shop->sub_pos[0];
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[5].x = shelf[5].x + (shelf[6].x - shelf[5].x) * t;
  positions[5].y = shelf[5].y + (shelf[6].y - shelf[5].y) * t;
  positions[5].z = shelf[5].z + (shelf[6].z - shelf[5].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[4].x = shelf[4].x + (shelf[5].x - shelf[4].x) * t;
  positions[4].y = shelf[4].y + (shelf[5].y - shelf[4].y) * t;
  positions[4].z = shelf[4].z + (shelf[5].z - shelf[4].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[3].x = shelf[3].x + (shelf[4].x - shelf[3].x) * t;
  positions[3].y = shelf[3].y + (shelf[4].y - shelf[3].y) * t;
  positions[3].z = shelf[3].z + (shelf[4].z - shelf[3].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[2].x = shelf[2].x + (shelf[3].x - shelf[2].x) * t;
  positions[2].y = shelf[2].y + (shelf[3].y - shelf[2].y) * t;
  positions[2].z = shelf[2].z + (shelf[3].z - shelf[2].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[1].x = shelf[1].x + (shelf[2].x - shelf[1].x) * t;
  positions[1].y = shelf[1].y + (shelf[2].y - shelf[1].y) * t;
  positions[1].z = shelf[1].z + (shelf[2].z - shelf[1].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions->x = shelf->x + (shelf[1].x - shelf->x) * t;
  positions->y = shelf->y + (shelf[1].y - shelf->y) * t;
  positions->z = shelf->z + (shelf[1].z - shelf->z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  g_unk009cbc04 = g_unk009cbc14 + (g_unk009cbcfc - g_unk009cbc14) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  g_unk009cbd0c = g_unk009cbcfc + (g_unk009cbc14 - g_unk009cbcfc) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  shop->left_push =
      shop->normal_push + (shop->selected_push - shop->normal_push) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  shop->middle_push =
      shop->selected_push + (shop->normal_push - shop->selected_push) * t;
  g_unk009cbbe8 = phase;
  g_unk009cbc00 = reverse_phase;
  return 0;
}

// Shifts the grid down one row and slides the items across.
static i32 FUN_004ea600(SHOP_s *shop, nuvec_s *positions, i32 *ids, i32 count) {
  f32 t;
  f32 reverse_phase;
  f32 phase;
  if (shop->move_time <= 0.0f) {
    for (i32 i = 0; i < 6; ++i) {
      ids[i] = ids[i + 1] + 5;
      if (ids[i] >= count) {
        ids[i] = ids[i - 1] - 5;
      }
    }
    if (ids[0] != ids[3] - 3) {
      ids[0] = ids[3] - 3;
    }
    if (ids[6] != ids[3] + 3) {
      ids[6] = ids[3] + 3;
    }
    positions[0] = shop->sub_pos[0];
    positions[1] = shop->sub_pos[1];
    positions[2] = shop->sub_pos[2];
    positions[3] = shop->sub_pos[3];
    positions[4] = shop->sub_pos[4];
    positions[5] = shop->sub_pos[5];
    positions[6] = shop->sub_pos[6];
    shop->move_time = 0.0f;
    g_unk009cbc04 = g_unk009cbc14;
    g_unk009cbbd8 = 0;
    g_unk009cbd0c = g_unk009cbcfc;
    g_unk009cbbd0 = g_unk009cbc14;
    shop->left_push = shop->normal_push;
    shop->middle_push = shop->selected_push;
    shop->right_push = shop->normal_push;
    g_unk009cbbe8 = 0.0f;
    g_unk009cbbec = 0.4f;
    g_unk009cbbf0 = 0.8f;
    g_unk009cbbf8 = 0.8f;
    g_unk009cbbfc = 0.4f;
    g_unk009cbc00 = 0.0f;
    return 1;
  }
  t = 1.0f - shop->move_time / shop->move_duration;
  phase = t;
  reverse_phase = 1.0f - t;
  t = 1.0f - (NuSinApprox(0x4000 - (i32)((f64)t * -32768.0)) + 1.0f) * 0.5f;
  nuvec_s *shelf = &shop->sub_pos[0];
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[1].x = shelf[1].x + (shelf->x - shelf[1].x) * t;
  positions[1].y = shelf[1].y + (shelf->y - shelf[1].y) * t;
  positions[1].z = shelf[1].z + (shelf->z - shelf[1].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[2].x = shelf[2].x + (shelf[1].x - shelf[2].x) * t;
  positions[2].y = shelf[2].y + (shelf[1].y - shelf[2].y) * t;
  positions[2].z = shelf[2].z + (shelf[1].z - shelf[2].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[3].x = shelf[3].x + (shelf[2].x - shelf[3].x) * t;
  positions[3].y = shelf[3].y + (shelf[2].y - shelf[3].y) * t;
  positions[3].z = shelf[3].z + (shelf[2].z - shelf[3].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[4].x = shelf[4].x + (shelf[3].x - shelf[4].x) * t;
  positions[4].y = shelf[4].y + (shelf[3].y - shelf[4].y) * t;
  positions[4].z = shelf[4].z + (shelf[3].z - shelf[4].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[5].x = shelf[5].x + (shelf[4].x - shelf[5].x) * t;
  positions[5].y = shelf[5].y + (shelf[4].y - shelf[5].y) * t;
  positions[5].z = shelf[5].z + (shelf[4].z - shelf[5].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[6].x = shelf[6].x + (shelf[5].x - shelf[6].x) * t;
  positions[6].y = shelf[6].y + (shelf[5].y - shelf[6].y) * t;
  positions[6].z = shelf[6].z + (shelf[5].z - shelf[6].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  g_unk009cbd0c = g_unk009cbcfc + (g_unk009cbc14 - g_unk009cbcfc) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  g_unk009cbbd0 = g_unk009cbc14 + (g_unk009cbcfc - g_unk009cbc14) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  shop->middle_push =
      shop->selected_push + (shop->normal_push - shop->selected_push) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  shop->right_push =
      shop->normal_push + (shop->selected_push - shop->normal_push) * t;
  g_unk009cbbe8 = reverse_phase;
  g_unk009cbc00 = phase;
  return 0;
}

// Shifts the grid up one row and slides the items across.
static i32 FUN_004eaf10(SHOP_s *shop, nuvec_s *positions, i32 *ids) {
  f32 t;
  f32 phase;
  f32 reverse_phase;
  if (shop->move_time <= 0.0f) {
    for (i32 i = 6; i > 0; --i) {
      ids[i] = ids[i - 1] - 5;
      if (ids[i] < 0) {
        ids[i] = ids[i + 1] + 5;
      }
    }
    if (ids[0] != ids[3] - 3) {
      ids[0] = ids[3] - 3;
    }
    if (ids[6] != ids[3] + 3) {
      ids[6] = ids[3] + 3;
    }
    positions[0] = shop->sub_pos[0];
    positions[1] = shop->sub_pos[1];
    positions[2] = shop->sub_pos[2];
    positions[3] = shop->sub_pos[3];
    positions[4] = shop->sub_pos[4];
    positions[5] = shop->sub_pos[5];
    positions[6] = shop->sub_pos[6];
    shop->move_time = 0.0f;
    g_unk009cbc04 = g_unk009cbc14;
    g_unk009cbbd8 = 0;
    g_unk009cbd0c = g_unk009cbcfc;
    g_unk009cbbd0 = g_unk009cbc14;
    shop->left_push = shop->normal_push;
    shop->middle_push = shop->selected_push;
    shop->right_push = shop->normal_push;
    g_unk009cbbe8 = 0.0f;
    g_unk009cbbec = 0.4f;
    g_unk009cbbf0 = 0.8f;
    g_unk009cbbf8 = 0.8f;
    g_unk009cbbfc = 0.4f;
    g_unk009cbc00 = 0.0f;
    return 1;
  }
  t = 1.0f - shop->move_time / shop->move_duration;
  phase = t;
  reverse_phase = 1.0f - t;
  t = 1.0f - (NuSinApprox(0x4000 - (i32)((f64)t * -32768.0)) + 1.0f) * 0.5f;
  nuvec_s *shelf = &shop->sub_pos[0];
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[5].x = shelf[5].x + (shelf[6].x - shelf[5].x) * t;
  positions[5].y = shelf[5].y + (shelf[6].y - shelf[5].y) * t;
  positions[5].z = shelf[5].z + (shelf[6].z - shelf[5].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[4].x = shelf[4].x + (shelf[5].x - shelf[4].x) * t;
  positions[4].y = shelf[4].y + (shelf[5].y - shelf[4].y) * t;
  positions[4].z = shelf[4].z + (shelf[5].z - shelf[4].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[3].x = shelf[3].x + (shelf[4].x - shelf[3].x) * t;
  positions[3].y = shelf[3].y + (shelf[4].y - shelf[3].y) * t;
  positions[3].z = shelf[3].z + (shelf[4].z - shelf[3].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[2].x = shelf[2].x + (shelf[3].x - shelf[2].x) * t;
  positions[2].y = shelf[2].y + (shelf[3].y - shelf[2].y) * t;
  positions[2].z = shelf[2].z + (shelf[3].z - shelf[2].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[1].x = shelf[1].x + (shelf[2].x - shelf[1].x) * t;
  positions[1].y = shelf[1].y + (shelf[2].y - shelf[1].y) * t;
  positions[1].z = shelf[1].z + (shelf[2].z - shelf[1].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions->x = shelf->x + (shelf[1].x - shelf->x) * t;
  positions->y = shelf->y + (shelf[1].y - shelf->y) * t;
  positions->z = shelf->z + (shelf[1].z - shelf->z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  g_unk009cbc04 = g_unk009cbc14 + (g_unk009cbcfc - g_unk009cbc14) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  g_unk009cbd0c = g_unk009cbcfc + (g_unk009cbc14 - g_unk009cbcfc) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  shop->left_push =
      shop->normal_push + (shop->selected_push - shop->normal_push) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  shop->middle_push =
      shop->selected_push + (shop->normal_push - shop->selected_push) * t;
  g_unk009cbbe8 = phase;
  g_unk009cbc00 = reverse_phase;
  return 0;
}

void FUN_004eb810(SHOP_s *s) {
  shopitem_s *a;
  i32 b;
  switch (g_unk009cbce8) {
  case 1:
    a = s->characters;
    b = g_unk009cbd34;
    break;
  case 2:
    a = s->cheats;
    b = g_unk009cbd30;
    break;
  case 4:
    a = s->cutscenes;
    b = g_unk009cbd38;
    break;
  case 0:
    a = s->hints;
    b = s->hint_ring[3];
    break;
  case 5:
    a = s->suits;
    b = s->suit_ring[3];
    break;
  default:
    return;
  }
  if (a == 0 || b == -1)
    return;
  i32 r = SelectSubItem(s, a, b);
  if (r == -1) {
    PlaySfx("Shop_NotEnufMuny", 0);
    return;
  }
  if (r == 1)
    g_unk009cbbe4 = 0.0f;
}

struct LEVELDATA_s;
extern LEVELDATA_s *LDataList;

i32 FUN_0061d740(i32 id);

// name is a pairing hint (saga-pc-guess, DrawSubItems): verify
static void FUN_004eb900(void) {
  f32 bing = 0.0f;
  f32 bing_scale;
  f32 item_scale = 0.0f;
  f32 normal_push = 0.0f;
  f32 scale;
  f32 ypush;
  shopitem_s *items = 0;
  i32 *ids = 0;
  nuvec_s *positions = 0;
  u16 rotation = 0;
  i32 slot;
  SHOP_s *s = WORLD->shop;
  if (s == 0)
    return;
  if (s->bought_timer > 0.0f) {
    bing = s->bought_timer / g_unk00942cd8;
    s->bought_timer = s->bought_timer - FRAMETIME;
  } else {
    s->bought_timer = 0.0f;
  }
  bing_scale =
      (f32)(1.0 -
            ((f64)NuSinApprox(0x4000 - (i32)((f64)s->bought_timer * -32768.0)) +
             1.0) *
                0.5);
  switch (g_unk009cbce8) {
  case 0:
    items = s->hints;
    item_scale = g_unk00942ce0;
    ids = s->hint_ring;
    positions = &s->hint_pos[0];
    normal_push = s->normal_push;
    break;
  case 4:
    items = s->cutscenes;
    item_scale = g_unk00942cf0;
    ids = s->cutscene_ring;
    positions = &s->cutscene_pos[0];
    normal_push = s->normal_push;
    break;
  case 5:
    items = s->suits;
    item_scale = g_unk00942cf4;
    ids = s->suit_ring;
    positions = &s->suit_pos[0];
    normal_push = s->normal_push;
    break;
  }
  for (slot = 0; slot < 7; slot++) {
    shopitem_s *item;
    if ((g_unk009cbbd8 == 1 && slot == 6) || (g_unk009cbbd8 == 2 && slot == 0))
      continue;
    rotation = 0;
    if (slot == 0) {
      scale = g_unk009cbbe0 * item_scale * g_unk009cbbe8;
      ypush = normal_push * g_unk009cbbe8;
    } else if (slot == 6) {
      scale = g_unk009cbbe0 * item_scale * g_unk009cbc00;
      ypush = normal_push * g_unk009cbc00;
    } else if (g_unk009cbbd8 == 1 && slot == 5) {
      scale = g_unk009cbbe0 * item_scale * g_unk009cbc00;
      ypush = normal_push * g_unk009cbc00;
    } else if (g_unk009cbbd8 == 2 && slot == 1) {
      scale = g_unk009cbbe0 * item_scale * g_unk009cbbe8;
      ypush = normal_push * g_unk009cbbe8;
    } else if (slot == 2) {
      scale = g_unk009cbc04 * item_scale * g_unk009cbbe0;
      ypush = s->left_push;
    } else if (slot == 3) {
      if (s->bought_timer >= 0.0f)
        rotation = (u16)(i32)((f64)(-bing) * 65536.0);
      scale = g_unk009cbd0c * item_scale * g_unk009cbbe0 +
              g_unk00942cdc * bing_scale;
      ypush = s->middle_push;
    } else if (slot == 4) {
      scale = g_unk009cbbd0 * item_scale * g_unk009cbbe0;
      ypush = s->right_push;
    } else {
      scale = g_unk009cbbe0 * item_scale;
      ypush = normal_push;
    }
    item = &items[ids[slot]];
    switch (g_unk009cbce8) {
    case 0:
      if (item->unlocked == 1) {
        if (s->bought_timer > 0.0f) {
          if (slot == 3)
            rotation += (u16)(i32)((f64)NuFmod(GameTimer.time_elapsed, 4.0f) *
                                   0.25 * 65536.0);
          else
            rotation = (u16)(i32)((f64)NuFmod(GameTimer.time_elapsed, 4.0f) *
                                  0.25 * 65536.0);
        } else {
          rotation = (u16)(i32)((f64)NuFmod(GameTimer.time_elapsed, 4.0f) *
                                0.25 * 65536.0);
        }
      }
      if (item->unlocked != 1)
        rotation = 0;
      rotation += s->shelf_angle;
      if (items[ids[slot]].unlocked == 1) {
        FUN_004e6c90(&s->categories[0].special, &positions[slot], scale, ypush,
                     0, rotation, 0, 0.0f);
      } else {
        FUN_004e6c90(&s->info_blank, &positions[slot], scale, ypush, 0,
                     rotation, 0, 0.0f);
        FUN_004e6c90(&s->categories[3].special, &positions[slot], scale, ypush,
                     0, rotation, 0, 0.0f);
      }
      break;
    case 4: {
      i32 id = item->item_id;
      nuhspecial_s *blank;
      nuhspecial_s *film;
      if (s->cutscene_player != 0 && FUN_0061d740(id) != 0) {
        i32 episode =
            LDataList[s->cutscene_player->clips[id].level_id].episode_index;
        if (episode != -1 && (episode & 1)) {
          blank = &s->code_blank;
        } else {
          blank = &s->tool_blank;
        }
        film = &s->film;
        rotation = (u16)(id * 0x1555 -
                         (u16)(i32)((f64)(NuFmod(GameTimer.time_elapsed, 4.0f) *
                                          0.25f) *
                                    -65536.0));
      } else {
        blank = &s->fmv_blank;
        film = &s->film_locked;
      }
      if (item->unlocked != 1)
        rotation = 0;
      rotation += s->shelf_angle;
      FUN_004e6c90(blank, &positions[slot], scale, ypush, 0, rotation, 0, 0.0f);
      FUN_004e6c90(film, &positions[slot], scale, ypush, 0, rotation, 0, 0.0f);
      break;
    }
    case 5:
      if (items[ids[slot]].unlocked == 1) {
        if (s->bought_timer > 0.0f) {
          if (slot == 3)
            rotation += (u16)(i32)((f64)NuFmod(GameTimer.time_elapsed, 4.0f) *
                                   0.25 * 65536.0);
          else
            rotation = (u16)(i32)((f64)NuFmod(GameTimer.time_elapsed, 4.0f) *
                                  0.25 * 65536.0);
        } else {
          rotation = (u16)(i32)((f64)NuFmod(GameTimer.time_elapsed, 4.0f) *
                                0.25 * 65536.0);
        }
        if (item->unlocked != 1)
          rotation = 0;
        rotation += s->shelf_angle;
        FUN_004e6c90(&s->tool_blank, &positions[slot], scale, ypush, 0,
                     rotation, 0, 0.0f);
        Shop_DrawItem(&items[ids[slot]], &positions[slot], scale, 1.0f, 1,
                      ypush, 0, rotation, 0);
      } else {
        if (item->unlocked != 1)
          rotation = 0;
        rotation += s->shelf_angle;
        FUN_004e6c90(&s->tool_blank, &positions[slot], scale, ypush, 0,
                     rotation, 0, 0.0f);
        i32 id = items[ids[slot]].item_id;
        i8 area;
        i32 owned;
        owned = CheatUnlocked(id) != 0 ||
                (area = CheatSystem->cheats[id].b0f) == -1 ||
                (Game_->areas[area].flags7 & 1) != 0;
        if (owned) {
          Shop_DrawItem(&items[ids[slot]], &positions[slot], scale, 1.0f, 1,
                        ypush, 0, rotation, 0);
        } else if (NuSpecialExistsFn(&s->cheat_blanks[ids[slot]]) != 0) {
          FUN_004e6c90(&s->cheat_blanks[ids[slot]], &positions[slot], scale,
                       ypush, 0, rotation, 0, 0.0f);
        }
      }
      break;
    }
  }
}

static void FUN_004ec310(void) {
  SHOP_s *s = WORLD->shop;
  if (s != 0 && s->cutscenes_spline != 0) {
    nuvec_s pos = *s->cutscenes_spline->pts;
    i32 n = g_unk009cbd38;
    pos.z = (f32)(pos.z - (f64)4.4838f);
    pos.y = (f32)(pos.y - (f64)0.1f);
    n++;
    FUN_004e6c90(&s->cutscene_base, &pos, 1.375f, 0.0f, 0, 0x8000, 0, 0.201f);
    if (n < 10) {
      if (n == 1) {
        pos.x = (f32)(pos.x + (f64)0.04f);
        FUN_004e6c90(&s->cutscene_digits[n], &pos, 1.375f, 0.0f, 0, 0x8000, 0,
                     0.0f);
      } else {
        FUN_004e6c90(&s->cutscene_digits[n], &pos, 1.375f, 0.0f, 0, 0x8000, 0,
                     0.0f);
      }
    } else {
      pos.x = (f32)(pos.x - (f64)0.23f);
      FUN_004e6c90(&s->cutscene_digits[n % 10], &pos, 1.375f, 0.0f, 0, 0x8000,
                   0, 0.0f);
      pos.x = (f32)(pos.x + (f64)0.5f);
      FUN_004e6c90(&s->cutscene_digits[n / 10], &pos, 1.375f, 0.0f, 0, 0x8000,
                   0, 0.0f);
    }
  }
}

static void FUN_004ec4d0(void) {
  WORLDINFO_s *w = WorldInfo_CurrentlyActive();
  SHOP_s *p = WORLD->shop;
  if (p != 0 && p->cheats_points != 0) {
    i32 n = p->cheats_points->length;
    i32 ang;
    i32 k;
    if (n > p->cheat_count) {
      n = p->cheat_count;
    }
    ang = (u16)(i32)(NuFmod(GameTimer.time_elapsed, 5.0f) / 5.0 * 65536.0);
    for (k = 0; k < n; k++, ang += 0xaaa) {
      shopitem_s *e = &p->cheats[k];
      void *sp[2];
      struct M {
        f32 a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, q;
      } mtx;
      u32 id = e->item_id;
      u16 a;
      sp[0] = 0;
      sp[1] = 0;
      if (e->unlocked == 1) {
        sp[0] = &e->special;
        sp[1] = &p->cheats_blank;
        a = (u16)ang;
      } else {
        if (!CheatUnlocked(id)) {
          char c = CheatSystem->cheats[id].b0f;
          if (c != -1 && !(Game_->areas[c].flags7 & 1)) {
            continue;
          }
        }
        sp[0] = &w->lev_objs[180].special;
        a = p->cheat_angles[k];
      }
      NuMtxSetRotationY((numtx_s *)&mtx, a);
      NuMtxTranslate((numtx_s *)&mtx, &p->cheats_points->pts[k]);
      for (i32 j = 0; j < 2; j++) {
        if (sp[j] != 0 && NuSpecialExistsFn((nuhspecial_s *)sp[j]) != 0) {
          NuSpecialDrawAt((nuhspecial_s *)sp[j], (numtx_s *)&mtx);
        }
      }
    }
  }
}

static void FUN_004ec710(void) {
  SHOP_s *p = WORLD->shop;
  if (p != 0 && p->characters_spline != 0) {
    i32 cur = (p->character_count + g_unk009cbd34 - 3) % p->character_count;
    for (i32 i = 0; i < 7; i++, cur = (cur + 1) % p->character_count) {
      nuvec_s *c = &p->characters_spline->pts[i];
      nuvec_s pos = *c;
      i32 mode;
      if (g_unk009cbd14 != 0 && p->move_time > 0.0f &&
          ((mode = p->move_direction) == 1 || mode == 2)) {
        i32 t = (i32)(p->move_time / p->move_duration * -32768.0);
        f32 k = (f32)(1.0 - (1.0 - ((f64)NuSinApprox(0x4000 - t) + 1.0) * 0.5));
        if (mode == 1) {
          if (i == 0) {
            continue;
          }
          nuvec_s *o = &p->characters_spline->pts[i - 1];
          pos.x = (p->characters_spline->pts[i - 1].x - c->x) * k + c->x;
          pos.y = (o->y - c->y) * k + c->y;
          pos.z = (o->z - c->z) * k + c->z;
        } else {
          if (i == 6) {
            continue;
          }
          nuvec_s *o = &p->characters_spline->pts[i + 1];
          pos.x = (p->characters_spline->pts[i + 1].x - c->x) * k + c->x;
          pos.y = (o->y - c->y) * k + c->y;
          pos.z = (o->z - c->z) * k + c->z;
        }
      } else if (i == 0 || i == 6) {
        continue;
      }
      FUN_004e6a00(&p->characters[cur], &pos, 0.4f, 0.0f, 0,
                   p->characters_angle, 0);
    }
  }
}

static void FUN_004ec990(void) {
  if (WORLD->shop != 0) {
    switch (g_unk009cbce8) {
    default:
      FUN_004eb900();
      break;
    case 4:
      FUN_004ec310();
      break;
    case 2:
      FUN_004ec4d0();
      break;
    case 1:
      FUN_004ec710();
      break;
    }
  }
}

void FUN_004ec9e0(WORLDINFO_s *a) {
  SHOP_s *p = a->shop;
  if (p) {
    f32 *f;
    i32 i;
    for (i = 0, f = p->letter_lift; i < 6; i++, f++) {
      f32 t = (g_unk009cbd14 && i == g_unk009cbd2c) ? 1.0f : 0.0f;
      f32 s = (*f < t) ? 10.0f : 5.0f;
      s = FRAMETIME * s;
      *f = SeekLinearF(*f, t, s);
    }
  }
}

static int FUN_004ecaa0(int x, SHOP_s *p) {
  i32 result;
  if (g_unk009cbc38 != 0) {
    result = g_unk009cbc38(x);
    switch (result) {
    case 0:
      return 1;
    case 1:
      if (p->mode != -1)
        return 1;
      g_unk009cbc38 = g_unk009cbd00[g_unk009cbc90];
      g_unk009cbd00[g_unk009cbc90] = 0;
      --g_unk009cbc90;
      if (g_unk009cbc90 < 0) {
        g_unk009cbc90 = 0;
      }
      g_unk009cbc88 = g_unk009cbc18[g_unk009cbca4];
      g_unk009cbc18[g_unk009cbca4] = 0;
      g_unk009cbc10 = 0;
      --g_unk009cbca4;
      if (g_unk009cbca4 < 0) {
        g_unk009cbca4 = 0;
      }
      break;
    }
  }
  return 0;
}

void Unk004ecb50() {
  if (g_unk009cbd14 != 0) {
    void (*fn)() = g_unk009cbc88;
    g_unk009cbc48[0] = 0;
    g_unk009cbca8[0] = 0;
    if (fn != 0) {
      fn();
    }
  }
}

static i32 __fastcall FUN_004ecb80(SHOP_s *s) {
  shopitem_s *e;
  u32 id;
  i32 index;
  switch (g_unk009cbce8) {
  case 1:
    e = &s->characters[g_unk009cbd34];
    id = e->item_id;
    if (e->unlocked != 1 && Game_->coins >= (u32)e->price &&
        !Collection_Got(id) && CollectIDUnlocked(id)) {
      return 1;
    }
    break;
  case 0:
    index = s->hint_ring[3];
    e = &s->hints[index];
    if ((Game_->coins >= (u32)s->hints[index].price) && e->unlocked != 1) {
      return FUN_004e83f0(e) != 0;
    }
    break;
  case 2:
    index = s->cheat_ring[3];
    e = &s->cheats[index];
    if (Game_->coins >= (u32)s->cheats[index].price) {
      char c = CheatSystem->cheats[e->item_id].b0f;
      if (c == -1 || (Game_->areas[c].flags7 & 1)) {
        if (CheatUnlocked(e->item_id) || e->unlocked == 1) {
          return 0;
        }
        return 1;
      }
    }
    break;
  default:
    break;
  case 4:
    index = s->cutscene_ring[3];
    if (FUN_0061d740(index)) {
      return 1;
    }
    break;
  case 5:
    index = s->suit_ring[3];
    e = &s->suits[index];
    if (Game_->coins >= (u32)s->suits[index].price) {
      char c = CheatSystem->cheats[e->item_id].b0f;
      if (c == -1 || (Game_->areas[c].flags7 & 1)) {
        if (CheatUnlocked(e->item_id) || e->unlocked == 1) {
          return 0;
        }
        return 1;
      }
    }
    break;
  }
  return 0;
}

void Unk004ecdb0() {
  g_unk009cbd2c = 0;
  g_unk009cbd30 = 0;
  g_unk009cbd34 = 0;
  g_unk009cbd38 = 0;
  memset(g_unk00942d74, 'A', 6);
}

void Unk004ecde0(i32 mode, WORLDINFO_s *world) {
  SHOP_s *p = world != 0 ? world->shop : 0;
  if (mode != 0)
    return;
  for (i32 i = 0; i < g_unk009c48ec.count && i < 128; i++) {
    if (p != 0)
      p->characters[i].unlocked = 1;
    Game_->shop_characters[i / 32] |= (u32)((u64)1 << (i % 32));
  }
}

void Unk004ecea0(i32 index) {
  SHOP_s *p = WORLD->shop;
  if (p != 0) {
    p->cheats[index].unlocked = 1;
  }
}

void Unk004eced0(i32 index) {
  SHOP_s *p = WORLD->shop;
  if (p != 0) {
    p->suits[index].unlocked = 1;
  }
}

void FUN_004ecf00(i32 i) {
  u8 t = g_unk009cbd18[i].b2;
  if (t == 3 || t == 4)
    return;
  Game_->shop_hints[i / 32] |= (u32)((__int64)1 << (i % 32));
  SHOP_s *p = WORLD->shop;
  if (p)
    p->hints[i].unlocked = 1;
}

COLLECTID *CollectIDUnlocked(i32 id);
extern i32 Collection_Got(i32 id);

static __forceinline i32 Unk004ed1e0Help(i32 index) {
  if (WORLD == 0) {
    return -1;
  }
  SHOP_s *p = WORLD->shop;
  if (p == 0) {
    return -1;
  }
  i32 r;
  if (p->characters[index].unlocked != 1 &&
      !Collection_Got(p->characters[index].item_id)) {
    r = p->characters[index].price;
  } else {
    r = 0;
  }
  if (!CollectIDUnlocked(p->characters[index].item_id)) {
    r = -1;
  }
  return r;
}

struct ShopStickEdges {
  u8 pressed[4];
  u8 held[4];
  u8 menu_a;
  u8 menu_b;
};
extern f32 FRAMETIME;
extern f32 g_unk008510a4;
struct ShopComputer {
  static i32 IsAnyMenuChanging();
};

// The auto-repeat delay; its constructor gives the guarded static init.
struct ShopRepeatDelay {
  f32 time;
  ShopRepeatDelay() : time(0.0f) {}
};

void FUN_004ecf90(void) {
  for (i32 i = 0; i < g_unk009cbca0; i++) {
    FUN_004ecf00(i);
  }
}

void FUN_004ecfc0(i32 i) {
  SHOP_s *p = WORLD->shop;
  if (p != 0) {
    p->gold_bricks[i].unlocked = 1;
  }
}

f32 Unk_004ecff0(void) { return InteractiveDisplayManager::m_oSingleton.f4c; }

f32 Unk_004ed000(void) { return InteractiveDisplayManager::m_oSingleton.f50; }

static void ShopStickEdges_Get(ShopStickEdges *out) {
  memset(out, 0, 10);
  static f32 timer;
  static ShopRepeatDelay delay;
  timer = FRAMETIME + timer;
  out->menu_a = InteractiveDisplayManager::m_oSingleton.i54 != 0;
  out->menu_b = InteractiveDisplayManager::m_oSingleton.i58 != 0;
  f32 x = InteractiveDisplayManager::m_oSingleton.f4c;
  f32 y = InteractiveDisplayManager::m_oSingleton.f50;
  if (timer >= delay.time && ShopComputer::IsAnyMenuChanging() == 0) {
    if (x < 0.0f) {
      out->pressed[0] = 1;
      out->held[0] = 1;
    } else if (x > 0.0f) {
      out->pressed[1] = 1;
      out->held[1] = 1;
    } else if (y < 0.0f) {
      out->pressed[3] = 1;
      out->held[3] = 1;
    } else if (y > 0.0f) {
      out->pressed[2] = 1;
      out->held[2] = 1;
    }
    if (out->pressed[0] || out->pressed[1] || out->pressed[2] ||
        out->pressed[3]) {
      if (delay.time == 0.0f) {
        delay.time = 0.5f;
      } else if (delay.time == 0.5f) {
        delay.time = 0.2f;
      }
      timer = 0.0f;
    } else {
      delay.time = 0.0f;
    }
  } else if (x == 0.0f && y == 0.0f) {
    delay.time = 0.0f;
  }
}

i32 FUN_004ed1e0(i32 index, i32 *out) {
  *out = 0;
  if (WORLD == 0 || WORLD->shop == 0) {
    return -1;
  }
  SHOP_s *p = WORLD->shop;
  if (p->characters == 0) {
    return -1;
  }
  *out = (FUN_004e8d90(1, index) == 0);
  return p->characters[index].item_id;
}

struct Unk5d51c0Hint;
struct ShopStickIn {
  u8 p0, p1, p2, p3, h0, h1, h2, h3, a, b;
};
void GameCam_Blend(GAMECAMERA_s *cam, f32 duration, f32 curve, i32 mode);
void FUN_004eb810(SHOP_s *shop);
void FUN_005d50d0(i32 id, f32 duration, f32 repeat);

void Hint_CancelCurrent(void);
struct APIDEBRISSYS_s;
struct nuvec_s;
i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
int qrand(void);
struct HINT;
extern HINT g_unk00ac5f04;
extern i32 g_unk0095fa28;
extern i16 g_unk0095fa2c[];
static const f32 wait = 0.001f;

static i32 FUN_004ed2d0(void) {
  SHOP_s *s = WORLD->shop;
  shopitem_s *items;
  i32 *grid;
  nuvec_s *pos;
  i32 *cnt;
  f32 factor;
  f32 scale = 0.0f;
  i32 moved = 0, left = 0, right = 0, confirm = 0, cancel = 0;
  ShopStickIn in;
  nuvec_s v;
  if (s == 0) {
    return 1;
  }
  ShopStickEdges_Get((ShopStickEdges *)&in);
  if (s->hint_delay > 0.0f) {
    s->hint_delay = s->hint_delay - FRAMETIME;
    g_unk009cbbe4 = 0.0f;
  }
  if (s->leaving != 0) {
    g_unk009cbbe4 = 0.0f;
  }
  if (g_unk009cbce8 == 0) {
    grid = s->hint_ring;
    items = s->hints;
    pos = &s->hint_pos[0];
    cnt = &g_unk009cbca0;
    if (s->hint_delay <= 0.0f &&
        (items[grid[3]].unlocked == 1 || items[grid[3]].price == 0)) {
      if (g_unk00ac5f04.id != g_unk009cbd18[items[grid[3]].item_id].id) {
        hintsys.display_elapsed = 0.0f;
        hintsys.alpha = 0.0f;
        FUN_005d50d0(g_unk009cbd18[s->hints[s->hint_ring[3]].item_id].id, 6.0f,
                     2.0f);
      }
      Hint_SetHint(&g_unk00ac5f04, 1, 1);
    } else {
      Hint_CancelCurrent();
    }
    scale = s->normal_push;
  } else if (g_unk009cbce8 == 1) {
    grid = s->character_ring;
    pos = &s->character_pos[0];
    items = s->characters;
    cnt = &s->character_count;
    scale = s->normal_push;
  } else if (g_unk009cbce8 == 2) {
    grid = s->cheat_ring;
    pos = &s->cheat_pos[0];
    items = s->cheats;
    cnt = &s->cheat_count;
    scale = s->normal_push;
  } else if (g_unk009cbce8 == 4) {
    grid = s->cutscene_ring;
    pos = &s->cutscene_pos[0];
    items = s->cutscenes;
    cnt = &g_unk00942cd4;
    scale = s->normal_push;
  } else if (g_unk009cbce8 == 5) {
    grid = s->suit_ring;
    pos = &s->suit_pos[0];
    items = s->suits;
    cnt = &s->suit_count;
    scale = s->normal_push;
  } else {
    grid = 0;
    items = 0;
    pos = 0;
    cnt = 0;
  }
  if (s->move_time >= 0.0f) {
    factor = s->move_time - FRAMETIME;
    s->move_time = factor;
    if (factor < 0.0f) {
      g_unk009cbbe4 = 0.0f;
    }
  }
  if (s->fade_direction != 0) {
    factor = 1.0f - s->move_time / s->move_duration;
    factor =
        1.0f -
        (NuSinApprox(0x4000 - (i32)((f64)factor * -32768.0)) + 1.0f) * 0.5f;
    if (s->fade_direction == 1) {
      factor = MAX(0.0f, MIN(factor, 1.0f));
      g_unk009cbbe0 = 0.0f + factor;
    } else if (s->fade_direction == -1) {
      factor = MAX(0.0f, MIN(factor, 1.0f));
      g_unk009cbbe0 = (f32)(1.0f + (factor * -1.0));
    }
  }
  if (g_unk009cbbd8 != 0) {
    if (g_unk009cbbd8 == 1) {
      moved = FUN_004e9d70(s, pos, grid, *cnt);
      if (s->move_time == 0.0f) {
        GameAudio_PlaySfx(0x42, 0, 0, 0);
        if (moved != 0 && items != 0 && items[grid[3]].type == 0 &&
            items[grid[3]].unlocked == 1) {
          FUN_004eb810(s);
        }
        if (g_unk009cbce8 == 2) {
          g_unk009cbd30--;
          if (g_unk009cbd30 < 0) {
            g_unk009cbd30 = s->cheat_count - 1;
          }
          GameCam_Blend(GameCam, 0.3f, 0.0f, 1);
        } else if (g_unk009cbce8 == 1) {
          g_unk009cbd34--;
          if (g_unk009cbd34 < 0) {
            g_unk009cbd34 = s->character_count - 1;
          }
          GameCam_Blend(GameCam, 0.3f, 0.0f, 1);
        } else if (g_unk009cbce8 == 4) {
          g_unk009cbd38--;
          if (g_unk009cbd38 < 0) {
            g_unk009cbd38 = g_unk00942cd4 - 1;
          }
          GameCam_Blend(GameCam, 0.3f, 0.0f, 1);
        }
      }
    } else if (g_unk009cbbd8 == 2) {
      moved = FUN_004e94e0(s, pos, grid, *cnt);
      if (s->move_time == 0.0f) {
        GameAudio_PlaySfx(0x42, 0, 0, 0);
        if (moved != 0 && items != 0 && items[grid[3]].type == 0 &&
            items[grid[3]].unlocked == 1) {
          FUN_004eb810(s);
        }
        if (g_unk009cbce8 == 2) {
          if (++g_unk009cbd30 >= s->cheat_count) {
            g_unk009cbd30 = 0;
          }
          GameCam_Blend(GameCam, 0.3f, 0.0f, 1);
        } else if (g_unk009cbce8 == 1) {
          if (++g_unk009cbd34 >= s->character_count) {
            g_unk009cbd34 = 0;
          }
          GameCam_Blend(GameCam, 0.3f, 0.0f, 1);
        } else if (g_unk009cbce8 == 4) {
          if (++g_unk009cbd38 >= g_unk00942cd4) {
            g_unk009cbd38 = 0;
          }
          GameCam_Blend(GameCam, 0.3f, 0.0f, 1);
        }
      }
    } else if (g_unk009cbbd8 == 4) {
      if (g_unk009cbce8 == 2) {
        moved = FUN_004ea600(s, pos, grid, *cnt);
      } else if (g_unk009cbce8 == 4) {
        moved = FUN_004e9d70(s, pos, grid, *cnt);
      }
      if (s->move_time == 0.0f) {
        GameAudio_PlaySfx(0x42, 0, 0, 0);
        if (moved != 0 && items != 0 && items[grid[3]].type == 0 &&
            items[grid[3]].unlocked == 1) {
          FUN_004eb810(s);
        }
        if (g_unk009cbce8 == 2) {
          g_unk009cbd30 += 6;
          GameCam_Blend(GameCam, 0.3f, 0.0f, 1);
        }
      }
    } else if (g_unk009cbbd8 == 3) {
      if (g_unk009cbce8 == 2) {
        moved = FUN_004eaf10(s, pos, grid);
      } else if (g_unk009cbce8 == 4) {
        moved = FUN_004e94e0(s, pos, grid, *cnt);
      }
      if (s->move_time == 0.0f) {
        GameAudio_PlaySfx(0x42, 0, 0, 0);
        if (moved != 0 && items != 0 && items[grid[3]].type == 0 &&
            items[grid[3]].unlocked == 1) {
          FUN_004eb810(s);
        }
        if (g_unk009cbce8 == 2) {
          g_unk009cbd30 -= 6;
          GameCam_Blend(GameCam, 0.3f, 0.0f, 1);
        }
      }
    }
  }
  if (s->move_time < 0.0f) {
    s->fade_direction = 0;
    if (in.h0) {
      left = 1;
    } else if (in.h1) {
      right = 1;
    } else if (in.h3) {
    } else if (in.h2) {
    } else if (in.a) {
      confirm = 1;
    } else if (in.b) {
      cancel = 1;
    }
  }
  if (s->leaving == 0) {
    if (left) {
      g_unk009cbbe8 = 0.0f;
      g_unk009cbc00 = 1.0f;
      g_unk009cbbec = 0.4f;
      g_unk009cbbf0 = 0.8f;
      g_unk009cbbf8 = 0.8f;
      g_unk009cbbfc = 0.4f;
      v = s->sub_pos[0];
      v.y += scale;
      AddGameDebris(WORLD->debris_sys,
                    g_unk0095fa2c[qrand() / (0xffff / g_unk0095fa28 + 1)], &v);
      v = s->sub_pos[6];
      v.y += scale;
      AddGameDebris(WORLD->debris_sys,
                    g_unk0095fa2c[qrand() / (0xffff / g_unk0095fa28 + 1)], &v);
      g_unk009cbbd8 = 1;
      s->move_time = s->move_duration = wait;
      s->move_direction = 2;
      s->hint_delay = 0.2f;
    } else if (right) {
      g_unk009cbbe8 = 1.0f;
      g_unk009cbc00 = 0.0f;
      g_unk009cbbec = 0.4f;
      g_unk009cbbf0 = 0.8f;
      g_unk009cbbf8 = 0.8f;
      g_unk009cbbfc = 0.4f;
      v = s->sub_pos[6];
      v.y += scale;
      AddGameDebris(WORLD->debris_sys,
                    g_unk0095fa2c[qrand() / (0xffff / g_unk0095fa28 + 1)], &v);
      v = s->sub_pos[0];
      v.y += scale;
      AddGameDebris(WORLD->debris_sys,
                    g_unk0095fa2c[qrand() / (0xffff / g_unk0095fa28 + 1)], &v);
      g_unk009cbbd8 = 2;
      s->move_duration = wait;
      s->move_direction = 1;
      s->move_time = wait;
      s->hint_delay = 0.2f;
    }
    if (cancel) {
      s->move_duration = wait;
      s->move_time = wait;
      s->fade_direction = -1;
      s->move_direction = 0;
      s->leaving = 1;
      GameAudio_PlaySfx(0x44, 0, 0, 0);
    }
    if (confirm) {
      FUN_004eb810(s);
    }
  }
  if (s->leaving != 0 && s->move_time < 0.0f) {
    s->move_duration = wait;
    s->move_time = wait;
    s->leaving = 0;
    s->fade_direction = -1;
    s->move_direction = 0;
    g_unk009cbd20 = -1;
    GameCam_Blend(GameCam, 0.6f, 0.0f, 1);
    g_unk009cbbe4 = 0.0f;
    return 1;
  }
  return 2;
}
extern i32 g_unk00aaf8f0;
extern u8 *Game_CharacterSave;
extern "C" u32 CRC_ProcessStringIgnoreCase(const char *str);
void AddToCompletionPoints(u32 points);

static void Shop_BuyCheatFx();
extern i32 g_unk00aaf8d0, g_unk00aaf8f8;

extern char **TTab;

static i32 FUN_004ee0a0(void) {
  ShopStickIn in;
  char code[7];
  i32 i;
  i32 down = 0, up = 0, right = 0, left = 0, confirm = 0, cancel = 0;
  SHOP_s *s = WORLD->shop;
  if (s == 0) {
    return 1;
  }
  ShopStickEdges_Get((ShopStickEdges *)&in);
  if (s->move_time >= 0.0f) {
    s->move_time -= FRAMETIME;
  }
  if (s->bought_timer > 0.0f) {
    s->bought_timer -= FRAMETIME;
  }
  if (g_unk009cbdac >= 0.0f) {
    g_unk009cbdac -= FRAMETIME;
  }
  g_unk009cbda8 = 0;
  i32 ease = s->fade_direction;
  if (ease != 0) {
    f32 factor = 1.0f - s->move_time / s->move_duration;
    factor =
        1.0f -
        (NuSinApprox(0x4000 - (i32)((f64)factor * -32768.0)) + 1.0f) * 0.5f;
    if (ease == 1) {
      factor = MAX(0.0f, MIN(factor, 1.0f));
      g_unk009cbbe0 = 0.0f + factor;
    } else if (ease == -1) {
      factor = MAX(0.0f, MIN(factor, 1.0f));
      g_unk009cbbe0 = (f32)(1.0f + (factor * -1.0));
    }
  }
  if (s->move_time <= 0.0f) {
    g_unk009cbd24 = 0;
    s->fade_direction = 0;
    if (in.h0) {
      left = 1;
    } else if (in.h1) {
      right = 1;
    } else if (in.h3) {
      if (g_unk009cbdac <= 0.0f || in.p3) {
        down = 1;
      }
    } else if (in.h2) {
      if (g_unk009cbdac <= 0.0f || in.p2) {
        up = 1;
      }
    }
    if (in.a) {
      confirm = 1;
    } else if (in.b) {
      cancel = 1;
    }
    if (down) {
      g_unk009cbc08--;
      g_unk009cbdac = g_unk00942e88;
      if (g_unk009cbc08 < 0) {
        g_unk009cbc08 = 0x23;
      }
      g_unk009cbd24 = 0;
      g_unk00942d74[g_unk009cbd2c] = g_unk00942d3c[g_unk009cbc08];
      GameAudio_PlaySfx(0x42, 0, 0, 0);
    } else if (up) {
      g_unk009cbc08++;
      g_unk009cbdac = g_unk00942e88;
      if (g_unk009cbc08 >= 0x24) {
        g_unk009cbc08 = 0;
      }
      g_unk009cbd24 = 0;
      g_unk00942d74[g_unk009cbd2c] = g_unk00942d3c[g_unk009cbc08];
      GameAudio_PlaySfx(0x42, 0, 0, 0);
    } else if (left) {
      g_unk009cbd20 = g_unk009cbd2c;
      g_unk009cbd2c--;
      if (g_unk009cbd2c < 0) {
        g_unk009cbd2c = 0;
      }
      char c = g_unk00942d74[g_unk009cbd2c];
      g_unk009cbd24 = 0;
      if (c == 0) {
        g_unk009cbc08 = 0;
      } else {
        for (i = 0; i < 0x24; i++) {
          if (c == g_unk00942d3c[i]) {
            g_unk009cbc08 = i;
            break;
          }
        }
      }
      if (g_unk009cbd20 != g_unk009cbd2c) {
        s->move_direction = 1;
        s->move_duration = wait;
        s->move_time = wait;
        GameAudio_PlaySfx(0x42, 0, 0, 0);
      }
    } else if (right) {
      g_unk009cbd20 = g_unk009cbd2c;
      g_unk009cbd2c++;
      if (g_unk009cbd2c >= 6) {
        g_unk009cbd2c = 5;
      }
      char c = g_unk00942d74[g_unk009cbd2c];
      g_unk009cbd24 = 0;
      if (c == 0) {
        g_unk009cbc08 = 0;
      } else {
        for (i = 0; i < 0x24; i++) {
          if (c == g_unk00942d3c[i]) {
            g_unk009cbc08 = i;
            break;
          }
        }
      }
      if (g_unk009cbd20 != g_unk009cbd2c) {
        s->move_direction = 2;
        s->move_duration = wait;
        s->move_time = wait;
        GameAudio_PlaySfx(0x42, 0, 0, 0);
      }
    }
    if (cancel) {
      s->move_duration = wait;
      s->move_time = wait;
      g_unk009cbd24 = 0;
      g_unk009cbc08 = 0;
      s->fade_direction = -1;
      s->move_direction = 0;
      s->leaving = 1;
      GameAudio_PlaySfx(0x44, 0, 0, 0);
    } else if (confirm) {
      u32 crc;
      i32 accepted;
      g_unk00942d74[g_unk009cbd2c] = g_unk00942d3c[g_unk009cbc08];
      memcpy(code, &g_unk00942d74, 6);
      code[6] = 0;
      crc = CRC_ProcessStringIgnoreCase(code);
      for (i = 0; i < 0xc7; i++) {
        if (s->codes[i] && crc == s->codes[i]) {
          g_unk009cbd24 = 1;
          break;
        }
      }
      if (i >= 0xc7) {
        PlaySfx("Shop_NotEnufMuny", 0);
        s->unlocked_name = 0;
        accepted = 0;
      } else {
        if (i < s->characters_end) {
          if (Game_CharacterSave != 0 &&
              (Game_CharacterSave[s->characters[i].item_id] & 2) == 0) {
            if (AddToCollection(s->characters[i].item_id) != 0) {
              AddToCompletionPoints(g_unk00aaf8d0);
            }
            PlaySfx("Shop_BuyCheat", 0);
            GameCam_HitJudder();
            NewRumbleAllPlayers(0.0f, 0.0f, 2, 1);
          } else {
            PlaySfx("Shop_NotEnufMuny", 0);
          }
          i32 id = s->characters[i].item_id;
          s->unlocked_name = TTab[CDataList[id].name_id];
        } else if (i < s->cheats_end) {
          i32 id = s->cheats[i - s->characters_end].item_id;
          if (CheatUnlocked(id) == 0) {
            UnlockCheat(id);
            s->cheats[i - s->characters_end].unlocked = 1;
            AddToCompletionPoints(g_unk00aaf8f8);
            if (CheatSystem->cheats[id].b0f != -1 &&
                (Game_->areas[CheatSystem->cheats[id].b0f].flags7 & 1) == 0) {
              Game_->areas[CheatSystem->cheats[id].b0f].flags7 |= 1;
              AddToCompletionPoints(g_unk00aaf8f0);
            }
            Game_->shop_cheats[(i - s->characters_end) / 32] |=
                (u32)((u64)1 << ((i - s->characters_end) % 32));
            PlaySfx("Shop_BuyCheat", 0);
            GameCam_HitJudder();
            NewRumbleAllPlayers(0.0f, 0.0f, 2, 1);
          } else {
            PlaySfx("Shop_NotEnufMuny", 0);
          }
          i16 *tp = CheatSystem->cheats[id].cheat->text_id;
          if (tp) {
            s->unlocked_name = TTab[*tp];
          } else {
            s->unlocked_name = TTab[tUNKNOWN];
          }
        } else if (i < s->suits_end) {
          i32 id = s->suits[i - s->cheats_end].item_id;
          if (CheatUnlocked(id) == 0) {
            UnlockCheat(id);
            s->suits[i - s->cheats_end].unlocked = 1;
            AddToCompletionPoints(g_unk00aaf8f8);
            if (CheatSystem->cheats[id].b0f != -1 &&
                (Game_->areas[CheatSystem->cheats[id].b0f].flags7 & 1) == 0) {
              Game_->areas[CheatSystem->cheats[id].b0f].flags7 |= 1;
              AddToCompletionPoints(g_unk00aaf8f0);
            }
            Game_->shop_suits[(i - s->cheats_end) / 32] |=
                (u32)((u64)1 << ((i - s->cheats_end) % 32));
            Cheat_SetOn(CheatSystem->cheats[id].cheat, 1, 1);
            Shop_BuyCheatFx();
          } else {
            PlaySfx("Shop_NotEnufMuny", 0);
          }
          i16 *tp = CheatSystem->cheats[id].cheat->text_id;
          if (tp) {
            s->unlocked_name = TTab[*tp];
          } else {
            s->unlocked_name = TTab[tUNKNOWN];
          }
        }
        accepted = 1;
      }
      if (accepted) {
        s->bought_timer = g_unk00942cd8;
        s->unlocked_timer = 3.1499999f;
      }
    }
  }
  if (s->leaving != 0 && s->move_time < 0.0f) {
    s->move_duration = wait;
    s->move_time = wait;
    s->leaving = 0;
    s->fade_direction = -1;
    s->move_direction = 0;
    g_unk009cbbe4 = 0.0f;
    g_unk009cbd20 = -1;
    GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
    return 1;
  }
  return 2;
}
extern i32 menu_flash;

static void FUN_004eebe0(void) {
  SHOP_s *s = WORLD->shop;
  if (s != 0 && s->codes_spline != 0) {
    i32 i;
    i32 idx[6];
    for (i = 0; i < 6; i++) {
      f32 f;
      nuvec_s pos;
      if (g_unk00942d74[i] <= 'Z' && g_unk00942d74[i] >= 'A') {
        idx[i] = g_unk00942d74[i] - 'A';
      } else if (g_unk00942d74[i] <= '9' && g_unk00942d74[i] >= '0') {
        idx[i] = g_unk00942d74[i] - 0x16;
      } else {
        idx[i] = 0;
      }
      f = g_unk00942d64 + s->letter_lift[i] * (g_unk00942d68 - g_unk00942d64);
      pos = s->codes_spline->pts[i];
      f32 p = s->letter_lift[i];
      pos.y = p * g_unk00942d70 + pos.y;
      FUN_004e6c90(&s->code_blank, &pos, f, 0.0f, 0, s->codes_angle, 0, 0.0f);
      FUN_004e6c90(&s->code_symbols[idx[i]], &pos, f, 0.0f, 0, s->codes_angle,
                   0, 0.0f);
      if (g_unk009cbd14 != 0 && i == g_unk009cbd2c &&
          g_unk009cbc38 == (Unk4ecaa0Fn)FUN_004ee0a0 && s->leaving == 0) {
        nuvec_s pos2 = pos;
        f32 t = s->move_duration == 0.0f
                    ? 1.0f
                    : 1.0f - s->move_time / s->move_duration;
        t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
        if (t > 0.0f) {
          pos.y = (f32)(pos.y + (f64)0.1f + (menu_flash != 0 ? 0.005f : 0.0f));
          FUN_004e6c90(&s->up_arrow, &pos, g_unk00942d6c, 0.0f, 0,
                       s->codes_angle, 0, 0.0f);
          pos.y =
              (f32)(pos2.y - (f64)0.12f - (menu_flash != 0 ? 0.005f : 0.0f));
          FUN_004e6c90(&s->up_arrow, &pos, g_unk00942d6c, 0.0f, 0,
                       (u16)(s->codes_angle + 0x8000), 0x8000, 0.0f);
        }
      }
    }
  }
}

static i32 FUN_004eef50(i32 x) {
  SHOP_s *s = WORLD->shop;
  i32 entry = g_unk009cbce8;
  i32 picked = g_unk009cbce8;
  i32 selection = -1;
  i32 cancel = 0;
  if (s == 0) {
    return 0;
  }
  ShopStickIn in;
  ShopStickEdges_Get((ShopStickEdges *)&in);
  if (s->move_time >= 0.0f) {
    s->move_time -= FRAMETIME;
    g_unk009cbbe4 = 0.0f;
  }
  if (s->leaving != 0) {
    g_unk009cbbe4 = 0.0f;
  }
  g_unk009cbdb4 = 0;
  Hint_CancelCurrent();
  s->hint_delay = 0.2f;
  if (s->move_time < 0.0f) {
    if (in.p0) {
      picked = g_unk009cbce8 - 1 < 0 ? 5 : g_unk009cbce8 - 1;
    } else if (in.p1) {
      picked = g_unk009cbce8 + 1 >= 6 ? 0 : g_unk009cbce8 + 1;
    } else if (in.a) {
      selection = g_unk009cbce8;
    } else if (in.b) {
      cancel = 1;
    }
  }
  if (picked != entry) {
    g_unk009cbdb0 = 0;
    g_unk009cbd20 = g_unk009cbce8;
    g_unk009cbce8 = picked;
    if (picked < 0) {
      g_unk009cbce8 = 0;
    } else if (picked > 5) {
      g_unk009cbce8 = 5;
    }
    s->move_duration = wait;
    s->move_time = wait;
    s->move_direction = 0;
    GameAudio_PlaySfx(0x42, 0, 0, 0);
    g_unk009cbbe4 = 0.0f;
    GameCam_Blend(GameCam, 0.3f, 0.0f, 1);
  }
  if (selection != -1) {
    if (selection != g_unk009cbce8) {
      g_unk009cbce8 = selection;
      GameAudio_PlaySfx(0x42, 0, 0, 0);
      g_unk009cbbe4 = 0.0f;
    }
    s->move_duration = wait;
    s->move_time = wait;
    s->move_direction = 0;
    g_unk009cbd20 = g_unk009cbce8;
    g_unk009cbce8 = -1;
    g_unk009cbdb0 = 1;
    GameAudio_PlaySfx(0x43, 0, 0, 0);
    GameCam_Blend(GameCam, 0.6f, 0.0f, 1);
    g_unk009cbbe4 = 0.0f;
  }
  if (cancel != 0) {
    s->move_duration = wait;
    s->leaving = 1;
    s->move_time = wait;
    s->move_direction = 0;
    g_unk009cbd20 = g_unk009cbce8;
    g_unk009cbce8 = -1;
    GameAudio_PlaySfx(0x44, 0, 0, 0);
  }
  if (s->move_time >= 0.0f) {
    i32 last = g_unk009cbd20;
    if ((last != g_unk009cbce8 || g_unk009cbc2c != 0) && g_unk009cbdb0 == 0) {
      f32 forward = s->move_time / s->move_duration;
      f32 t = 1.0f - forward;
      f32 factor =
          1.0f - (NuSinApprox(0x4000 - (i32)(t * -32768.0)) + 1.0f) * 0.5;
      forward =
          1.0f - (NuSinApprox(0x4000 - (i32)(forward * -32768.0)) + 1.0f) * 0.5;
      if (last != -1 && last <= 6) {
        factor = MAX(0.0f, MIN(factor, 1.0f));
        s->category_scale[last] = (s->category_normal_scale[last] -
                                   s->category_selected_scale[last]) *
                                      factor +
                                  s->category_selected_scale[last];
        forward = MAX(0.0f, MIN(forward, 1.0f));
        s->category_push[last] =
            (s->category_selected_push[last] - s->category_normal_push[last]) *
                forward +
            s->category_normal_push[last];
      }
      if (g_unk009cbce8 != -1 && last != -1) {
        factor = MAX(0.0f, MIN(factor, 1.0f));
        s->category_scale[g_unk009cbce8] =
            (s->category_selected_scale[g_unk009cbce8] -
             s->category_normal_scale[g_unk009cbce8]) *
                factor +
            s->category_normal_scale[g_unk009cbce8];
        forward = MAX(0.0f, MIN(forward, 1.0f));
        s->category_push[g_unk009cbce8] =
            (s->category_normal_push[g_unk009cbce8] -
             s->category_selected_push[g_unk009cbce8]) *
                forward +
            s->category_selected_push[g_unk009cbce8];
      }
    }
  } else {
    g_unk009cbc2c = 0;
  }
  if (g_unk009cbdb0 != 0 && s->move_time <= 0.0f) {
    g_unk009cbbe0 = 0.0f;
    g_unk009cbce8 = g_unk009cbd20;
    g_unk009cbdb0 = 0;
    if (s->categories[g_unk009cbce8].type == 3) {
      g_unk009cbd00[++g_unk009cbc90] = g_unk009cbc38;
      s->move_duration = wait;
      s->move_time = wait;
      s->fade_direction = 1;
      s->move_direction = 0;
      s->unlocked_name = 0;
      g_unk009cbd20 = -1;
      g_unk009cbc38 = (Unk4ecaa0Fn)FUN_004ee0a0;
      g_unk009cbc18[++g_unk009cbca4] = g_unk009cbc88;
      g_unk009cbc88 = Unk004e68c0;
      g_unk009cbc10 = (i32)FUN_004eebe0;
    } else {
      s->move_duration = wait;
      s->fade_direction = 1;
      s->move_time = wait;
      s->move_direction = 0;
      g_unk009cbd00[++g_unk009cbc90] = g_unk009cbc38;
      g_unk009cbc38 = (Unk4ecaa0Fn)FUN_004ed2d0;
      g_unk009cbc18[++g_unk009cbca4] = g_unk009cbc88;
      g_unk009cbc88 = DrawSubItemMenu2D;
      g_unk009cbc10 = (i32)FUN_004ec990;
    }
  }
  if (s->leaving != 0 && s->move_time < 0.0f) {
    g_unk009cbc38 = 0;
    return 0;
  }
  return 2;
}

i32 FUN_004ef7a0(i32 a) {
  SHOP_s *p = WORLD->shop;
  if (p == 0) {
    return 0;
  }
  p->mode = a;
  if (a == -1) {
    return 0;
  }
  g_unk009cbce8 = a;
  g_unk009cbd20 = a;
  g_unk009cbd1c = 0.25f;
  g_unk009cbbe0 = 0.0f;
  i32 i = g_unk009cbc90 + 1;
  p->move_time = 0.0f;
  p->fade_direction = 0;
  g_unk009cbd00[i] = 0;
  g_unk009cbc90 = i;
  i = g_unk009cbca4 + 1;
  g_unk009cbc18[i] = 0;
  g_unk009cbca4 = i;
  g_unk009cbbd8 = 0;
  if (p->categories[g_unk009cbce8].type == 3) {
    if (p->codes_spline == 0) {
      return 0;
    }
    p->unlocked_name = 0;
    g_unk009cbd20 = -1;
    g_unk009cbc38 = (Unk4ecaa0Fn)FUN_004ee0a0;
    g_unk009cbc10 = (i32)FUN_004eebe0;
    g_unk009cbc88 = Unk004e68c0;
    return 1;
  }
  g_unk009cbc38 = (Unk4ecaa0Fn)FUN_004ed2d0;
  g_unk009cbc10 = (i32)FUN_004ec990;
  g_unk009cbc88 = DrawSubItemMenu2D;
  return 1;
}

i32 FUN_004ef8e0(i32 x) {
  SHOP_s *s = WORLD->shop;
  if (s == 0) {
    return 1;
  }
  FUN_004e5d80(s);
  g_unk009cbbe8 = 0.0f;
  g_unk009cbbec = 0.4f;
  g_unk009cbbf0 = 0.8f;
  g_unk009cbbf8 = 0.8f;
  g_unk009cbbfc = 0.4f;
  g_unk009cbc00 = 0.0f;
  if (g_unk009cbbe4 < 1.0f) {
    g_unk009cbbe4 += FRAMETIME * 2.0f;
    if (g_unk009cbbe4 > 1.0f) {
      g_unk009cbbe4 = 1.0f;
    }
  }
  g_unk009cbc28 = SeekLinearF(g_unk009cbc28, 1.0f, (f32)(FRAMETIME * 3.0));
  s->normal_push = g_unk00942d34;
  s->selected_push = g_unk00942d38;
  if (g_unk009cbc38 == 0 || g_unk00aca6c0 != 0) {
    if (g_unk00aca6c0 != 0) {
      g_unk00aca6c0 = 0;
      g_unk009cbc38 = (Unk4ecaa0Fn)g_unk009cbc34;
      for (i32 i = 0; i < 3; i++) {
        g_unk009cbc18[i] = (void (*)())g_unk009cbc94[i];
        g_unk009cbd00[i] = (Unk4ecaa0Fn)g_unk009cbc3c[i];
      }
      g_unk009cbc88 = (void (*)())g_unk009cbd10;
      g_unk009cbc10 = g_unk009cbc0c;
      g_unk009cbc90 = g_unk009cbc24;
      g_unk009cbca4 = g_unk009cbc8c;
      g_unk009cbce8 = g_unk009cbc30;
      s->category_scale[4] = s->saved_suit_scale;
      s->category_push[4] = s->saved_suit_push;
    } else {
      i32 picked = g_unk009cbd20;
      s->move_duration = 0.001f;
      s->leaving = 0;
      s->move_time = 0.001f;
      s->move_direction = 0;
      g_unk009cbc38 = FUN_004eef50;
      g_unk009cbc2c = 1;
      g_unk009cbce8 = picked;
      g_unk009cbd20 = 0;
      g_unk009cbc88 = Unk_004e8b10;
      g_unk009cbc90 = 0;
      g_unk009cbca4 = 0;
      g_unk009cbd00[0] = 0;
      g_unk009cbc18[0] = 0;
    }
  }
  return FUN_004ecaa0(x, s) != 0;
}
void FUN_004e6e80(SHOP_s *p, i32 a);
static void FUN_004eebe0(void);
static void FUN_004ec4d0(void);
static void FUN_004ec710(void);
static void FUN_004ec310(void);
void SetLevelLights(void *set, f32 scale);

void FUN_004efba0(WORLDINFO_s *w) {
  SHOP_s *p = w->shop;
  if (p == 0) {
    return;
  }
  if (InteractiveDisplayManager::IsDisplayOfClassRegistered("ShopComputer") !=
      0) {
    return;
  }
  if (g_unk009cbd14 != 0) {
    if (g_unk009cbc10 != 0) {
      ((void (*)())g_unk009cbc10)();
    }
    FUN_004e6e80(p, g_unk009cbce8);
  } else if (g_unk00942ccc != -1 &&
             GameCam->sock_position.sock_index == g_unk00942ccc) {
    FUN_004eebe0();
  } else if (g_unk00942cd0 != -1 &&
             GameCam->sock_position.sock_index == g_unk00942cd0) {
    FUN_004ec4d0();
  } else if (g_unk00942cc4 != -1 &&
             GameCam->sock_position.sock_index == g_unk00942cc4) {
    FUN_004ec710();
  } else if (g_unk00942cc8 != -1 &&
             GameCam->sock_position.sock_index == g_unk00942cc8) {
    FUN_004ec310();
  }
  SetLevelLights(w->rtl_set, 1.0f);
}

extern "C" i16 g_unk009cc878;
extern i16 g_unk009cc8bc;
extern i16 tBACK;
extern i16 g_unk009cc8f4;
extern "C" {
extern i16 g_unk009cc8f8;
}
extern i16 g_unk009cca70;
extern u8 MissionPacket[];

void DrawPlayerIconPrompts(i32 active0, i32 select0, f32 alpha0, i32 other0,
                           i32 back0, i32 alternate0, i32 selecting0,
                           i32 active1, i32 select1, f32 alpha1, i32 other1,
                           i32 back1, i32 alternate1, i32 selecting1);

void FUN_004efca0(void) {
  i32 select = -1;
  i32 back = -1;
  f32 alpha = 1.0f;
  SHOP_s *s = WORLD->shop;
  if (s == 0) {
    return;
  }
  if (g_unk009cbc38 == FUN_004eef50) {
    back = g_unk009cc878;
    select = g_unk009cc8bc;
  } else if (g_unk009cbc38 == (Unk4ecaa0Fn)FUN_004ed2d0) {
    if (g_unk009cbce8 == 4) {
      select = g_unk009cc8f4;
    } else {
      select = g_unk009cc8f8;
    }
    if (!FUN_004ecb80(s)) {
      alpha = 0.25f;
    }
    back = tBACK;
  } else if (g_unk009cbc38 == (Unk4ecaa0Fn)FUN_004ee0a0) {
    back = tBACK;
    select = g_unk009cc8bc;
  }
  if (select != -1 || back != -1) {
    DrawPlayerIconPrompts(MissionPacket[0], select, alpha, -1, back, -1,
                          g_unk009cca70, MissionPacket[1], select, alpha, -1,
                          back, -1, g_unk009cca70);
  }
}

static void Unk_004efee0(void);

i32 FUN_004efda0(nuvec_s *pos, nuvec_s *target) {
  if (0) {
    // Called somewhere in this object and optimised out; where isn't known.
    Unk_004efee0();
  }
  SHOP_s *p = WORLD->shop;
  if (p == 0) {
    return 0;
  }
  i32 mode = p->mode;
  if (mode != -1) {
    nugspline_s *obj;
    if (mode == 1) {
      obj = p->characters_cam;
    } else if (mode == 4) {
      obj = p->cutscenes_cam;
    } else if (mode == 2) {
      obj = p->cheats_cam;
      nugspline_s *list = p->cheats_points;
      if (list != 0 && g_unk009cbd30 < list->length) {
        if (target != 0) {
          *target = list->pts[g_unk009cbd30];
        }
        if (pos != 0) {
          *pos = *obj->pts;
        }
        return 1;
      }
    } else if (mode == 3) {
      obj = p->codes_cam;
    } else {
      return 0;
    }
    if (obj == 0) {
      return 0;
    }
    if (pos != 0) {
      *pos = obj->pts[0];
    }
    if (target != 0) {
      *target = obj->pts[1];
    }
    return 1;
  }
  return 1;
}

static void Unk_004efee0(void) {}
