// gameapi/unk_005d4550.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../batman/interactivedisplaymanager_unk.h"
#include "../batman/leveldata_unk.h"
#include "../batman/unk_00431950.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "area_unk.h"
#include "emptystring_unk.h"
#include "fadesys_unk.h"
#include "gameapi_types.h"
#include "timer_unk.h"
#include <stddef.h>

i32 g_unk0095fd94 = 1;
i32 g_unk0095fd98 = -1;
i32 PushBlockHintId = -1;
i32 g_unk0095fda0 = -1;
i32 g_unk0095fda4 = -1;
i32 g_unk0095fda8 = -1;
i32 g_unk0095fdac = -1;
i32 g_unk0095fdb0 = -1;
i32 g_unk0095fdb4 = -1;
i32 LEGOHINT_FREEPLAYTOGGLE = -1;
i32 g_unk0095fdbc = -1;
i32 g_unk0095fdc0 = -1;
i32 g_unk0095fdc4 = -1;
i32 g_unk0095fdc8 = -1;
i32 g_unk0095fdcc = -1;
i32 g_unk0095fdd0 = -1;
i32 g_unk0095fdd4 = -1;
i32 g_unk0095fdd8 = -1;
i32 g_unk0095fddc = -1; // the zipup hint
i32 g_unk0095fde0 = -1;
i32 g_unk0095fde4 = -1;
i32 g_unk0095fde8 = -1;
i32 g_unk0095fdec = -1;
i32 g_unk0095fdf0 = -1;
i32 g_unk0095fdf4 = -1;
i32 g_unk0095fdf8 = -1;
i32 g_unk0095fdfc = -1;
i32 g_unk0095fe00 = -1;
i32 g_unk0095fe04 = -1;
i32 g_unk0095fe08 = -1;
i32 g_unk0095fe0c = -1;
i32 g_unk0095fe10 = -1;
i32 g_unk0095fe14 = -1;
i32 g_unk0095fe18 = -1;
i32 g_unk0095fe1c = -1;
i32 g_unk0095fe20 = -1;
i32 g_unk0095fe24 = -1;
i32 g_unk0095fe28 = -1;
i32 g_unk0095fe2c = -1;
i32 g_unk0095fe30 = -1;
i32 g_unk0095fe34 = -1;
i32 g_unk0095fe38 = -1;
i32 g_unk0095fe3c = -1;
i32 g_unk0095fe40 = -1;
i32 g_unk0095fe44 = -1;
i32 g_unk0095fe48 = -1;
i32 g_unk0095fe4c = -1;
i32 g_unk0095fe50 = -1;
i32 g_unk0095fe54 = -1;
i32 g_unk0095fe58 = -1;
i32 Unk0095fe5c = -1;
i32 g_unk0095fe60 = -1;
i32 g_unk0095fe68 = -1;
i32 g_unk0095fe6c = -1;
i32 g_unk0095fe70 = -1;
i32 g_unk0095fe74 = -1;
i32 g_unk0095fe78 = -1;
i32 g_unk0095fe7c = -1;
i32 g_unk0095fe80 = -1;
i32 g_unk0095fe84 = -1;
i32 g_unk0095fe88 = -1;
i32 g_unk0095fe8c = -1;
i32 g_unk0095fe90 = -1;
i32 g_unk0095fe94 = -1;
i32 g_unk0095fe98 = -1;
i32 g_unk0095fe9c = -1;
i32 g_unk0095fea0 = -1;
i32 g_unk0095fea4 = -1;
i32 g_unk0095fea8 = -1;
i32 g_unk0095feac = -1;
i32 g_unk0095feb0 = -1;
i32 g_unk0095feb4 = -1;
i32 g_unk0095feb8 = -1;
i32 g_unk0095febc = -1;
i32 g_unk0095fec0 = -1;
i32 g_unk0095fec4 = -1;
i32 g_unk0095fec8 = -1;
i32 g_unk0095fecc = -1;
i32 g_unk0095fed0 = -1;
i32 g_unk0095fed4 = -1;
u8 g_unk0095fed8[62][3] = {
    {255},        {0, 255},      {0, 127, 255}, {127, 0, 255}, {255, 255},
    {0},          {0},           {0},           {0, 0, 128},   {63},
    {0},          {0},           {0, 0, 128},   {63},          {0},
    {0, 128, 63}, {0},           {0},           {128, 63},     {0},
    {0},          {0},           {128, 63},     {0, 128, 63},  {0},
    {0},          {128, 63},     {0},           {0, 0, 128},   {63},
    {0},          {0, 128, 191}, {0},           {0},           {128, 63},
    {0},          {0},           {0},           {0},           {0, 128, 63},
    {0, 0, 128},  {63},          {0},           {0},           {0},
    {0},          {0},           {0, 128, 63},  {0},           {0},
    {0},          {0},           {0},           {0},           {128, 63},
    {0},          {0},           {0},           {0},           {0},
    {0, 0, 128},  {63, 116, 17}}; // HintRGB

static f32 NuSinApprox(i32 angle);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

i32 Text_ExpandButtonString(char *input, char *output);

// from saga-pc legoapi/text.cpp
void Text_ExpandAllButtonStrings(char *input, char *output) {
  char token[256];
  char expanded[64];

  *output = '\0';
  while (*input != '\0') {
    i32 token_length;
    if (*input == '[') {
      token[0] = *input;
      token_length = 1;
      while (input[token_length] != '\0' && input[token_length] != ']') {
        token[token_length] = input[token_length];
        ++token_length;
      }
      if (input[token_length] != '\0') {
        token[token_length++] = ']';
        token[token_length] = '\0';
        token_length = NuStrLen(token);
        if (token_length > 0 && Text_ExpandButtonString(token, expanded) != 0) {
          char *character = expanded;
          while (*character != '\0') {
            *output = *character;
            output[1] = '\0';
            ++character;
            ++output;
          }
          NuStrCat(output, expanded);
          input += token_length;
          continue;
        }
      }
      *output = *input;
      output[1] = '\0';
      ++output;
      ++input;
    } else {
      *output = *input;
      output[1] = '\0';
      ++output;
      ++input;
    }
  }
  *output = '\0';
}

// TCS layout, from saga-pc legoapi/menus/core/hint.h

// TCS layout, from saga-pc legoapi/menus/core/hint.h

// from saga-pc legoapi/hint.cpp
i32 Hint_CurrentId(void) {
  return hintsys.active_hint != NULL ? hintsys.active_hint->id : -1;
}

HINT *Hint_FindHint(i32 id) {
  HINT *h;
  if (id != -1) {
    h = hintsys.hints;
    if (h != NULL) {
      while (h->id != -1) {
        if (h->id == id) {
          return h;
        }
        h++;
      }
    }
  }
  return NULL;
}

extern HINT g_unk00ac5f04;
extern char **TTab;

i32 Hint_isAvailable(i32 id) {
  HINT *h;
  if (hintsys.active_hint == NULL || hintsys.active_hint->id != id) {
    if (id >= 0 && TTab[id] != NULL) {
      h = Hint_FindHint(id);
      if (h != NULL && h->unknown_15[1] == 0 && !(h->cooldown > 0.0f)) {
        return 1;
      }
    }
  }
  return 0;
}

u32 Hint_isComplete(i32 id) {
  if (hintsys.hints != NULL) {
    HINT *h = Hint_FindHint(id);
    if (h != NULL) {
      return h->unknown_15[1];
    }
  }
  return 0;
}

unsigned int Unk_GetByte16_005d4810(const unsigned char *p) { return p[0x16]; }

f32 CurrentHintAlpha(void);
void Batman_Text_ExpandAllButtonStrings(char *src, char *dst);
float NuFmod(float a, float b);
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                            f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                            u8 green, u8 blue, f32 max_width, i32 max_lines,
                            void *message_box, i32 suppress_draw, i32 alpha);
i32 DrawPanel3DObjectNoAlpha(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y,
                             f32 scale_z, u16 rotate_x, u16 rotate_y,
                             u16 rotate_z, nuhspecial_s *special,
                             i32 rotate_order);
extern f32 ICONX; // ICONX
extern TIMER g_unk00a94ff0;
extern f32 SmartTextLongestWidth;
extern i32 g_unk009621e0;
extern i32 g_unk009621e4;
extern i32 g_unk009621e8;

// from saga-pc legogame/gamehint.cpp (DrawHint_LSW)
void DrawHint_005d4820(HINT *hint, i32 max_lines) {
  f32 alpha;
  nuvec_s position;
  f32 icon_x;
  f32 pulse;
  f32 base;
  f32 wave_x;
  i32 alignment;
  i32 colour_index;
  i32 red;
  i32 green;
  i32 blue;
  char expanded[1024];
  if (InteractiveDisplayManager::IsDisplayOfClassInteractiveMode(
          "ShopComputer") ||
      hint == NULL || FadeSys.fade != 0.0f) {
    return;
  }
  alpha = CurrentHintAlpha();
  if (!(alpha > 0.0f)) {
    return;
  }
  position.y = (WORLD->current_level->flags & 0x400) != 0 ? 0.0f : -0.7f;
  if ((hint->flags & 2) != 0) {
    alignment = 0;
    position.x = 0.0f;
  } else {
    alignment = 2;
    position.x = (f32)((f64)(-ICONX) + (f64)0.09f);
  }
  icon_x = -ICONX;
  if (TTab[hint->id] != NULL) {
    Batman_Text_ExpandAllButtonStrings(TTab[hint->id], expanded);
    pulse = NuSinApprox(
                (u16)(i32)((f64)NuFmod(g_unk00a94ff0.time_elapsed_mod_seconds,
                                       0.5f) *
                           2.0 * 65536.0)) *
                0.5 +
            0.5;
    colour_index = hint->colour_index;
    if (hint->colour_index == -1) {
      colour_index = hintsys.state;
    }
    base = (f32)g_unk0095fed8[colour_index][0];
    red =
        (i32)((((f64)base + 255.0) * 0.5 - (f64)base) * (f64)pulse + (f64)base);
    base = (f32)g_unk0095fed8[colour_index][1];
    green =
        (i32)((((f64)base + 255.0) * 0.5 - (f64)base) * (f64)pulse + (f64)base);
    base = (f32)g_unk0095fed8[colour_index][2];
    blue =
        (i32)((((f64)base + 255.0) * 0.5 - (f64)base) * (f64)pulse + (f64)base);
    if (max_lines == -1) {
      max_lines = 3;
    }
    if (alignment == 0) {
      SmartTextEx(expanded, position.x, position.y, 1.0f, 0.5f, 0.5f, 0.5f, 0,
                  red, green, blue, 1.4f, max_lines, NULL, 0,
                  (u8)(i32)((f64)alpha * 128.0));
      icon_x = (f32)(-((f64)SmartTextLongestWidth * 0.5) - (f64)0.075f);
    } else {
      SmartTextEx(expanded, position.x, position.y, 1.0f, 0.5f, 0.5f, 0.5f,
                  alignment, red, green, blue,
                  (f32)(2.0 - (1.0 + (f64)position.x) - (f64)0.15f), max_lines,
                  NULL, 0, (u8)(i32)((f64)alpha * 128.0));
    }
  }
  i32 obj = g_unk009621e0;
  if (obj != -1 && WORLD->lev_objs[g_unk009621e0].active == 0) {
    obj = -1;
  }
  if (WORLD->area != NULL) {
    if ((WORLD->area->flags & 0x4000) != 0 && g_unk009621e4 != -1 &&
        WORLD->lev_objs[g_unk009621e4].active != 0) {
      obj = g_unk009621e4;
    } else if ((WORLD->area->flags & 0x8000) != 0 && g_unk009621e8 != -1 &&
               WORLD->lev_objs[g_unk009621e8].active != 0) {
      obj = g_unk009621e8;
    }
  }
  if (obj == -1) {
    return;
  }
  wave_x = (f32)(((f64)icon_x - (f64)-1.1f) *
                     (f64)NuSinApprox((i32)((f64)alpha * 16384.0)) -
                 (f64)1.1f);
  DrawPanel3DObjectNoAlpha(
      wave_x, position.y, 1.0f, 0.5f, 0.5f, 0.5f, 0,
      (u16)(i32)((f64)NuFmod(GameTimer.time_elapsed, 2.5f) / 2.5 * 65536.0), 0,
      &WORLD->lev_objs[obj].special, 2);
  if (alignment == 0) {
    DrawPanel3DObjectNoAlpha(
        -wave_x, position.y, 1.0f, 0.5f, 0.5f, 0.5f, 0,
        (u16)(i32)((f64)NuFmod(GameTimer.time_elapsed, 2.5f) / 2.5 * 65536.0),
        0, &WORLD->lev_objs[obj].special, 2);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/hint.cpp
extern "C" void HintSys_Dismiss(void) {
  hintsys.state = 2;
  hintsys.display_elapsed = 0.0f;
  hintsys.active_hint = NULL;
}

extern void *g_unk00ac5f00;
void HintSys_Setup_005d4d70(void *fn, i32 a, i32 b, i32 c) {
  g_unk00ac5f00 = fn;
  if (fn == 0) {
    g_unk00ac5f00 = (void *)DrawHint_005d4820;
  }
  hintsys.display_elapsed = 0.0f;
  hintsys.hints = (HINT *)a;
  hintsys.save_bits = (u32 *)b;
  hintsys.save_word_count = c;
  hintsys.state = 2;
  hintsys.active_hint = 0;
}

// from saga-pc legoapi/hint.cpp
void Hint_CancelCurrent(void) {
  HINT *hint = hintsys.active_hint;
  if (hint != NULL) {
    if (hint->display_duration != 0.0f &&
        (f64)hint->display_duration - 0.5 > hintsys.display_elapsed) {
      hintsys.display_elapsed = (f32)((f64)hint->display_duration - 0.5);
    }
    hint->cooldown = 0.0f;
  }
}

// from saga-pc legoapi/hint.cpp
void Hint_Reset(void) {
  HINT *hint = hintsys.hints;
  if (hint == NULL) {
    return;
  }
  while (hint->id != -1) {
    hint->cooldown = 0.0f;
    ++hint;
  }
  hintsys.display_elapsed = 0.0f;
  hintsys.state = 2;
  hintsys.alpha = 0.0f;
  hintsys.active_hint = NULL;
}

struct HintEnt005d4ec0 {
  i16 id;
  char pad2[0x12];
  i16 f14;
  u8 f16;
  char pad17[5];
};

void Hint_ResetHint(i32 hint_id, i32 reset_completed) {
  HintEnt005d4ec0 *hint = (HintEnt005d4ec0 *)hintsys.hints;
  if (hint == 0) {
    return;
  }
  while (hint->id != -1) {
    if (hint->id == hint_id) {
      if (reset_completed == 1) {
        hint->f16 = 0;
      }
      hintsys.display_elapsed = 0.0f;
      return;
    }
    ++hint;
  }
}

void Hint_ClearHintsAndDoneFlags(void) {
  HintEnt005d4ec0 *e = (HintEnt005d4ec0 *)hintsys.hints;
  g_unk009c8f54 = 0;
  g_unk009c8f50 = 0;
  if (e != 0) {
    while (e->id != -1) {
      e->f16 = 0;
      e->f14 = 0;
      e++;
    }
  }
}

void Unk_005d4ec0() {
  HintEnt005d4ec0 *e = (HintEnt005d4ec0 *)hintsys.hints;
  g_unk009c8f54 = 0;
  g_unk009c8f50 = 0;
  if (e != 0) {
    while (e->id != -1) {
      e->f16 = 0;
      e->f14 = 0;
      e++;
    }
  }
}

// from saga-pc legoapi/hint.cpp
extern "C" void Hint_SaveBits(i32 index, i32 set) {
  i32 word = index / 32;
  if (word < hintsys.save_word_count) {
    if (set == 1) {
      hintsys.save_bits[word] |= 1 << (index & 31);
    } else {
      hintsys.save_bits[word] &= ~(1 << (index & 31));
    }
  }
}

// from saga-pc legoapi/hint.cpp
void Hint_SaveGameState(HINT *hint) {
  HINT *candidate;
  i32 index;
  if (hintsys.hints == NULL || hintsys.save_bits == NULL) {
    return;
  }
  for (candidate = hintsys.hints, index = 0; candidate->id != -1;
       ++candidate, ++index) {
    if ((u16)candidate->id == (u16)hint->id) {
      if (index / 32 < hintsys.save_word_count) {
        hintsys.save_bits[index / 32] |= 1u << (index & 31);
      }
      return;
    }
  }
}

// from saga-pc legoapi/hint.cpp
void Hint_SaveAllGameState(void) {
  HINT *hint = hintsys.hints;
  i32 index;
  if (hint == NULL || hintsys.save_bits == NULL) {
    return;
  }
  for (index = 0; hint->id != -1; ++hint, ++index) {
    if (hint->unknown_15[1]) {
      Hint_SaveBits(index, 1);
    } else {
      Hint_SaveBits(index, 0);
    }
  }
}

void Unk_005d5030() {
  HintEnt005d4ec0 *e = (HintEnt005d4ec0 *)hintsys.hints;
  if (e != 0 && hintsys.save_bits != 0) {
    i32 i = 0;
    while (e->id != -1) {
      i32 word = i / 32;
      if (word >= hintsys.save_word_count) {
        break;
      }
      e->f16 = (hintsys.save_bits[word] & (1 << (i % 32))) != 0;
      e++;
      i++;
    }
  }
}

// from saga-pc legoapi/hint.cpp
void Hint_Draw(i32 viewport) {
  if (hintsys.active_hint != NULL && g_unk00ac5f00 != NULL) {
    ((void (*)(HINT *, i32))g_unk00ac5f00)(hintsys.active_hint, viewport);
  }
}

void Hint_SetHint(HINT *h_, i32 force, i32 arg3);

HINT *Hint_FindHint(i32);

extern char **TTab;

void Unk_ClearHintFloat_005d50c0(void) { hintsys.alpha = 0.0f; }

extern HINT g_unk00ac5f04;

void FUN_005d50d0(i32 id, f32 duration, f32 repeat) {
  g_unk00ac5f04.id = id;
  g_unk00ac5f04.display_duration = duration;
  g_unk00ac5f04.repeat_delay = repeat;
  g_unk00ac5f04.flags = 0;
  g_unk00ac5f04.colour_index = -1;
  g_unk00ac5f04.cooldown = 0.0f;
  g_unk00ac5f04.price = 0;
  g_unk00ac5f04.update_fn = 0;
  *(u16 *)&g_unk00ac5f04.completed = 0;
  g_unk00ac5f04.unknown_15[1] = 0;
  hintsys.active_hint = &g_unk00ac5f04;
}

struct Unk5d51c0Hint {
  char pad0[2];
  u8 flags;
  char pad3[0x9];
  f32 repeat_delay;
  char pad10[4];
  u16 count;
  u8 completed;
  char pad17;
  f32 cooldown;
};

struct AREASAVE_s;
extern AREASAVE_s *Game_AreaSave;
i32 Game_100PercentComplete();
COLLECTID *CollectIDUnlocked(i32);
int FUN_004e5a30();

int FUN_005d5130(Unk004e59a0Ent *s) {
  char k = (char)s->b2;
  if (k == 1) {
    if (s->area != 0) {
      char *a = *(char **)s->area;
      if (a != 0) {
        if (Game_AreaSave[(unsigned)(unsigned char)a[0x84]].area_complete ==
            0) {
          return 0;
        }
      }
    }
  } else if (k == 2) {
    unsigned short *q = (unsigned short *)s->area;
    if (q != 0 && *q != 0xffff) {
      if (CollectIDUnlocked((short)*q) == 0) {
        return 0;
      }
    }
  } else if (k == 3) {
    if (Game_100PercentComplete() == 0) {
      return 0;
    }
  } else if (k == 4) {
    if (Game_100PercentComplete() == 0) {
      return 0;
    }
    if (FUN_004e5a30() == 0) {
      return 0;
    }
  }
  return 1;
}
// write it here

void Hint_SetHint(HINT *h_, i32 force, i32 arg3) {
  Unk5d51c0Hint *h = (Unk5d51c0Hint *)h_;
  if (hintsys.active_hint != NULL &&
      (Unk5d51c0Hint *)hintsys.active_hint == h) {
    return;
  }
  if (h != NULL) {
    if (force == 0) {
      if (h->completed != 0 && arg3 == 0) {
        return;
      }
      if (h->cooldown > 0.0f) {
        return;
      }
    }
    hintsys.alpha = hintsys.display_elapsed = 0.0f;
  } else {
    hintsys.active_hint = NULL;
    return;
  }
  hintsys.active_hint = (HINT *)h;
  if (force == 0) {
    h->count += 1;
    if (h->flags & 1) {
      h->completed = 1;
      Hint_SaveGameState((HINT *)h);
    }
  }
  i32 r;
  do {
    r = qrand() / 0x4000;
  } while (r == hintsys.state);
  hintsys.state = (u8)r;
  hintsys.alpha = 0.0f;
  h->cooldown = h->repeat_delay;
}

// from saga-pc legoapi/hint.cpp
void Hint_SetHintFromId(i32 hint_id, i32 force, i32 allow_completed) {
  HINT *hint;
  if (hintsys.active_hint != NULL && hintsys.active_hint->id == hint_id) {
    return;
  }
  if (hint_id < 0 || TTab[hint_id] == NULL) {
    hintsys.active_hint = NULL;
    return;
  }
  hint = Hint_FindHint(hint_id);
  if (hint != NULL) {
    Hint_SetHint(hint, force, allow_completed);
  }
}

struct Unk005d5310View {
  char pad[0x14];
  u16 f14;
  u8 f16;
};

void Hint_SetComplete(i32 id) {
  if (id != -1) {
    Unk005d5310View *h = (Unk005d5310View *)Hint_FindHint(id);
    if (h != NULL && h->f16 == 0 && h->f14 != 0) {
      h->f16 = 1;
      Hint_SaveGameState((HINT *)h);
    }
  }
}

void Unk_005d5310(Unk005d5310View *h) {
  if (h != NULL && h->f16 == 0 && h->f14 != 0) {
    h->f16 = 1;
    Hint_SaveGameState((HINT *)h);
  }
}

struct MISSIONSYS_s;
struct MISSIONDATA_s;
MISSIONDATA_s *Mission_Active(MISSIONSYS_s *ms);
WORLDINFO_s *WorldInfo_CurrentlyActive();
i32 GetMenuID();
float SeekLinearF(float current, float target, float step);
extern i32 CUTSTOPGAME;
extern i32 MiniCutCam;
extern i32 SuperStory;
extern i32 BonusArea;
extern i32 ChallengeMode;
extern f32 g_unk00ac9890;
extern f32 FRAMETIME;
extern i32 (*g_unk00aca6c4)(void);
extern f32 (*g_unk00ac5f44)(void);

// from saga-pc legoapi/hint.cpp (Hint_Process)
void FUN_005d5340(f32 elapsed) {
  i32 available = 1;
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  HINT *hint;
  f32 target;
  f32 step;

  if (hintsys.hints == NULL) {
    return;
  }

  if (g_unk0095fd94 == 0 || CUTSTOPGAME != 0 || MiniCutCam == 1 ||
      MiniCutCam == 2 || MiniCutCam == 3 || SuperStory != 0 || BonusArea != 0 ||
      (world->area != NULL && (world->area->flags & 0x104) != 0) ||
      GetMenuID() != -1 || FadeSys.fade != 0.0f ||
      (world->area != NULL && (world->area->flags & 0x40) != 0 &&
       g_unk00aca6c4 != NULL && g_unk00aca6c4() != 0)) {
    available = 0;
  }
  if (ChallengeMode != 0) {
    available = 0;
  } else if (Mission_Active(NULL) != NULL) {
    available = 0;
  } else if (g_unk00ac9890 > 0.0f) {
    available = 0;
  }
  if (FadeSys.fade != 0.0f) {
    available = 0;
  }

  hint = hintsys.hints;
  while (hint->id != -1) {
    if (hintsys.active_hint != hint && hint->cooldown > 0.0f) {
      hint->cooldown -= elapsed;
    }
    if (available && hintsys.active_hint == NULL && hint->unknown_15[1] == 0 &&
        hint->update_fn != NULL && hint->update_fn(hint) != 0) {
      if (hint->cooldown > 0.0f || hint->unknown_15[1] == 1 ||
          ((world->current_level->flags & 0x1000000) != 0 &&
           (hint->flags & 4) == 0)) {
        ++hint;
        continue;
      }
      Hint_SetHint(hint, 0, 0);
    }
    ++hint;
  }

  target = g_unk00ac9890 > 0.0f
               ? 0.0f
               : (g_unk00ac5f44 != NULL ? g_unk00ac5f44() : 1.0f);
  step = FRAMETIME * 3.0;
  hintsys.alpha = SeekLinearF(hintsys.alpha, target, step);
  hint = hintsys.active_hint;
  if (hint != NULL) {
    hintsys.display_elapsed += elapsed;
    if (hint->display_duration > 0.0f &&
        hintsys.display_elapsed >= hint->display_duration) {
      hintsys.active_hint = NULL;
    }
  }
}
