// gameapi/unk_006754a0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numusic/debris_types.h"
#include "../nu2api/numusic/numusic_types.h"
#include "../nu2api/numusic/sfx_id.h"
#include "anim_unk.h"
#include "basething_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include <stdio.h>
#include <string.h>

// FUNCTION: LEGOBATMAN 0x006754a0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

NUFPAR *NuFParCreate(char *file);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);
f32 NuFParGetFloat(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
i32 CharIDFromName(char *name);
i32 ActionFromName(const char *name);

typedef struct CHARPIVOT_s {
  i16 action;       // 0x00
  i16 locator;      // 0x02
  f32 start_frame;  // 0x04
  f32 end_frame;    // 0x08
  i16 character_id; // 0x0c
  u16 pad;
} CHARPIVOT;

// GLOBAL: LEGOBATMAN 0x00ad2a54
static CHARPIVOT *CharPivot;

// FUNCTION: LEGOBATMAN 0x006754c0
void CharPivot_Init(char *file, VARIPTR *buf) {
  i32 count = 0;
  CharPivot = 0;
  if (file == 0)
    return;
  NUFPAR *parser = NuFParCreate(file);
  if (parser == 0)
    return;
  buf->addr = (buf->addr + 3) & ~3;
  CharPivot = (CHARPIVOT *)buf->addr;
  while (NuFParGetLine(parser)) {
    CharPivot[count].start_frame = 0.0f;
    CharPivot[count].end_frame = 0.0f;
    CharPivot[count].character_id = -1;
    CharPivot[count].action = -1;
    CharPivot[count].locator = -1;
    while (NuFParGetWord(parser)) {
      if (NuStrICmp(parser->word_buf, "character") == 0) {
        if (NuFParGetWord(parser))
          CharPivot[count].character_id = CharIDFromName(parser->word_buf);
      } else if (NuStrICmp(parser->word_buf, "action") == 0) {
        if (NuFParGetWord(parser))
          CharPivot[count].action = ActionFromName(parser->word_buf);
      } else if (NuStrICmp(parser->word_buf, "locator") == 0) {
        i32 locator = NuFParGetInt(parser);
        if (locator >= 0 && locator < 20)
          CharPivot[count].locator = locator;
      } else if (NuStrICmp(parser->word_buf, "start_frame") == 0) {
        CharPivot[count].start_frame = NuFParGetFloat(parser);
      } else if (NuStrICmp(parser->word_buf, "end_frame") == 0) {
        CharPivot[count].end_frame = NuFParGetFloat(parser);
      }
    }
    if (CharPivot[count].character_id != -1 && CharPivot[count].action != -1)
      count++;
  }
  NuFParDestroy(parser);
  if (count > 0) {
    CharPivot[count].character_id = -1;
    buf->addr += (count + 1) * sizeof(CHARPIVOT);
  } else {
    CharPivot = 0;
  }
}

struct Unk675ab0B {
  char pad0[0x24];
  char *p24;
};
struct Unk675ab0Obj {
  char pad0[0x50];
  int *p50;
  Unk675ab0B *p54;
};

i32 RotDiff(u16 current, u16 target);
void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
extern "C" void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);
void NuVecScale(NUVEC *out, NUVEC *v, f32 s);
extern f32 FRAMETIME;

// FUNCTION: LEGOBATMAN 0x006756d0
static void Unk_006756d0(char *obj, NUVEC *in, NUVEC *out) {
  NUVEC a;
  NUVEC b;
  NUVEC c;
  i32 d = RotDiff(*(u16 *)(obj + 0x15aa), *(u16 *)(obj + 0x246));
  a = *in;
  NuVecSub(&b, &a, (NUVEC *)(obj + 0x5c));
  NuVecRotateY(&c, &b, -d);
  NuVecAdd(&c, &c, (NUVEC *)(obj + 0x8c));
  NuVecSub(&b, &a, &c);
  NuVecScale(&b, &b, 1.0f / FRAMETIME);
  out->x -= b.x;
  out->z -= b.z;
}

void Unk631040(struct Unk631040Obj *obj, f32 *m, nuvec_s *out);

struct Unk6757a0Ctx {
  char pad0[0xa8];
  f32 fa8;
  char padac[4];
  f32 fb0;
  char padb4[0x13c - 0xb4];
  u32 flags;
  char pad140[0x20c - 0x140];
  signed char loc0;
  signed char loc1;
  char pad20e[0x230 - 0x20e];
  u8 state;
};
struct Unk6757a0Data {
  char pad0[0x24];
  Unk6757a0Ctx *ctx;
};
// FUNCTION: LEGOBATMAN 0x006757a0
void FUN_006757a0(struct GameObject_s *object, NUVEC *out) {
  char *obj = (char *)object;
  NUVEC a;
  NUVEC b;
  f32 bb[12];
  i32 s;
  f32 t;
  i32 k;
  if (*(u16 *)(obj + 0x246) == *(u16 *)(obj + 0x15aa)) {
    return;
  }
  s = 0;
  if (((Unk6757a0Data *)*(char **)(obj + 0x54))->ctx->state != 0 &&
      (((Unk6757a0Data *)*(char **)(obj + 0x54))->ctx->flags & 0x200000) != 0) {
    Unk631040((struct Unk631040Obj *)obj, 0, (nuvec_s *)bb);
    b.x = (bb[0] + bb[3]) * 0.5;
    s = ((Unk6757a0Data *)*(char **)(obj + 0x54))->ctx->state;
    b.z = (bb[2] + bb[5]) * 0.5;
    a.x = (bb[6] + bb[9]) * 0.5;
    a.z = (bb[8] + bb[11]) * 0.5;
  } else {
    k = ((Unk6757a0Data *)*(char **)(obj + 0x54))->ctx->loc0;
    if (k != -1) {
      if (*(i32 *)(*(char **)(obj + 0x50) + 0x14 + k * 4) == 0) {
        return;
      }
      if ((obj[0x1310] & 0x20) == 0) {
        return;
      }
      a.x = *(f32 *)(obj + k * 0x40 + 0xbc8);
      s = 2;
      a.z = *(f32 *)(obj + k * 0x40 + 0xbd0);
      b = a;
      k = ((Unk6757a0Data *)*(char **)(obj + 0x54))->ctx->loc1;
      if (k != -1 && *(i32 *)(*(char **)(obj + 0x50) + 0x14 + k * 4) != 0) {
        b.x = *(f32 *)(obj + k * 0x40 + 0xbc8);
        s = 4;
        b.z = *(f32 *)(obj + k * 0x40 + 0xbd0);
      }
    }
  }
  if (s != 0) {
    if (s == 1) {
      t = 0.5f;
    } else if (s == 2) {
      t = 0.0f;
    } else if (s == 3) {
      t = 1.0f;
    } else {
      t = (NuFsqrt(*(f32 *)(obj + 0x68) * *(f32 *)(obj + 0x68) +
                   *(f32 *)(obj + 0x70) * *(f32 *)(obj + 0x70)) -
           ((Unk6757a0Data *)*(char **)(obj + 0x54))->ctx->fa8) /
          (((Unk6757a0Data *)*(char **)(obj + 0x54))->ctx->fb0 -
           ((Unk6757a0Data *)*(char **)(obj + 0x54))->ctx->fa8);
      t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
      if (s == 5) {
        t = 1.0f - t;
      }
    }
    a.x = t * (b.x - a.x) + a.x;
    a.z = a.z + (b.z - a.z) * t;
    Unk_006756d0(obj, &a, out);
  }
  if (s == 0) {
    if (CharPivot != 0) {
      CHARPIVOT *e = CharPivot;
      if (e->character_id != -1) {
        for (;;) {
          if (*(i16 *)(obj + 0x15b0) == e->character_id) {
            if (e->action == -1) {
              break;
            }
            f32 *f = AnimPlaying((ANIMPACKET_s *)(obj + 8), e->action, 1, 1);
            if (f != 0 && *f >= e->start_frame && *f <= e->end_frame) {
              break;
            }
          }
          e++;
          if (e->character_id == -1) {
            return;
          }
        }
        if (e->locator == -1) {
          u16 v = *(u16 *)(obj + 0x15aa);
          *(u16 *)(obj + 0x246) = v;
          *(u16 *)(obj + 0x5a) = v;
          *(u16 *)(obj + 0x58) = v;
          return;
        }
        if (*(i32 *)(*(char **)(obj + 0x50) + 0x14 + e->locator * 4) != 0 &&
            (obj[0x1310] & 0x20) != 0) {
          Unk_006756d0(obj, (NUVEC *)(obj + e->locator * 0x40 + 0xbc8), out);
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00675ab0
int FUN_00675ab0(Unk675ab0Obj *obj, void **out, int *flags, f32 *vals,
                 int count) {
  int n = 0;
  int j = 0;
  int off = 0x38;
  do {
    if (n >= count)
      break;
    char *d = obj->p54->p24;
    int idx = d[j + 0x30];
    if (idx == -1)
      break;
    if (obj->p50[idx + 5] != 0) {
      out[n] = (char *)obj + idx * 64 + 0xbc8;
      if (flags)
        flags[n] = (unsigned char)obj->p54->p24[j + 0x34];
      if (vals)
        vals[n] = *(f32 *)(obj->p54->p24 + off);
      n++;
    }
    j++;
    off += 4;
  } while (off < 0x48);
  return n;
}

struct Obj0065cc10;
// GLOBAL: LEGOBATMAN 0x009605a8
extern i32 g_unk009605a8;
// GLOBAL: LEGOBATMAN 0x009605ac
extern i32 g_unk009605ac;
// GLOBAL: LEGOBATMAN 0x00960574
extern i32 g_unk00960574;
// GLOBAL: LEGOBATMAN 0x00960528
extern i32 LEGOCONTEXT_SPECIALMOVE;
// GLOBAL: LEGOBATMAN 0x0093648c
extern u16 id_PENGUIN_UBOAT;
// GLOBAL: LEGOBATMAN 0x00aca588
extern i32 g_unk00aca588;
// GLOBAL: LEGOBATMAN 0x009623b4
extern u32 g_unk009623b4;
extern "C" f32 NuVecNorm(NUVEC *out, NUVEC *v);
i32 ClimbType_Allowed(void *obj, u32 type);
f32 Obj_GetAnimSpeed(Obj0065cc10 *obj);
extern "C" i32 NewRayCastGetImpactTerrainType(void);
extern "C" i32 NewRayCastScaleYMask(NUVEC *position, NUVEC *movement,
                                    f32 radius, f32 scale_y, i32 scan_flags,
                                    u32 terrain_mask);
extern "C" void PlatOnOff(i32 index, i32 enabled);
void FUN_00643e20(char *obj, f32 *out, f32 *add);
void PushAway(NUVEC *pos, f32 a, i32 b, i32 c, i32 d, i32 e, i32 f, f32 g,
              i32 h);

// Vehicle/beast/cannon contact pass: gathers up to 8 contact points (the held
// object, the grabbed item, the linked object's hit points) and pushes the
// object away from each one with a ray cast.
struct GameObject_s;
// FUNCTION: LEGOBATMAN 0x00675b60
void FUN_00675b60(GameObject_s *obj_, i32 a2, i32 a3, i32 a4) {
  char *obj = (char *)obj_;
  f32 vals[8] = {0, 0, 0, 0, 0, 0, 0, 0};
  void *ptrs[8] = {0, 0, 0, 0, 0, 0, 0, 0};
  i32 flags[8] = {0, 0, 0, 0, 0, 0, 0, 0};
  i32 kind[8] = {0, 0, 0, 0, 0, 0, 0, 0};
  void *list2[3] = {obj, 0, 0};
  i32 count2 = 1;
  i32 n;
  NUVEC v, d, nrm, hit, out;
  NUVEC points[8];
  f32 t;

  if (*(u8 *)(obj + 0x258) == 0 || *(u8 *)(obj + 0x254) == 0)
    return;
  n = 0;
  signed char hold = *(signed char *)(obj + 0x9db);
  if (hold != -1 && (hold == g_unk009605a8 || hold == g_unk009605ac))
    return;
  if (a3 != 0) {
    if (!(*(u8 *)(obj + 0x1fc) & 0x80))
      return;
    if (g_unk00960574 == -1 || hold != g_unk00960574)
      return;
    signed char s =
        *(signed char *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x214);
    if (s == -1 || (*(i32 **)(obj + 0x50))[s + 5] == 0)
      return;
    vals[0] = 0.075f;
    ptrs[0] = obj + s * 64 + 0xbc8;
    flags[0] = 1;
    n = 1;
  } else if (a2 != 0) {
    FUN_00643e20(obj, &out.x, &points[0].x);
    vals[0] = 0.1f;
    ptrs[0] = &points[0];
    flags[0] = 1;
    n = 1;
  } else {
    if (a4 != 0 ||
        ((*(u8 *)(obj + 0x1fc) & 0x80) && LEGOCONTEXT_SPECIALMOVE != -1 &&
         hold == LEGOCONTEXT_SPECIALMOVE && *(u8 *)(obj + 0x9d9) != -1)) {
      char *held = *(char **)(obj + 0x9a8);
      if (held != 0 && (*(u8 *)(held + 0x1310) & 0x20)) {
        i32 s = *(signed char *)(*(char **)(*(char **)(held + 0x54) + 0x24) +
                                 0x214);
        if (s != -1 && (*(i32 **)(held + 0x50))[s + 5] != 0) {
          vals[0] = 0.125f;
          ptrs[0] = held + s * 64 + 0xbc8;
          flags[0] = 3;
          n = 1;
        }
      }
      list2[1] = held;
      count2 = 2;
    }
  }
  if ((*(u8 *)(obj + 0x1fc) & 0x80) &&
      *(u16 *)(obj + 0x15b0) == id_PENGUIN_UBOAT && g_unk00aca588 != 0) {
    if (*(u8 **)(obj + 0x114c) != 0 && (*(u8 **)(obj + 0x114c))[0] != 0 &&
        *(f32 *)(*(u8 **)(obj + 0x114c) + 8) >= 0.4f) {
      for (i32 k = 0; k < (*(u8 **)(obj + 0x114c))[0]; k++) {
        if (n < 8) {
          ptrs[n] = *(u8 **)(obj + 0x114c) + (n * 3 + 15) * 4;
          vals[n] = 0.0f;
          flags[n] = 2;
          kind[n] = 1;
          n++;
        }
      }
    }
  }
  if (*(i32 *)(obj + 0x1164) != 0 && *(void **)(obj + 0x1160) != 0)
    list2[count2++] = *(void **)(obj + 0x1160);
  n += FUN_00675ab0((Unk675ab0Obj *)obj, ptrs + n, flags + n, vals + n, 8 - n);
  for (i32 i = 0; i < n; i++) {
    char *p = (char *)ptrs[i];
    if ((f32)kind[i] <= 0.0f)
      kind[i] = 3;
    if (p == 0)
      continue;
    i32 mode = 1;
    if (*(i16 *)(obj + 0x15bc) != -1) {
      signed char s =
          *(signed char *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x222);
      if (s != -1 && (*(i32 **)(obj + 0x50))[s + 5] != 0)
        mode = 0x21;
    }
    PushAway((NUVEC *)p, vals[i], 0, 0, 0, (i32)list2, count2, 2.0f, mode);
    if (flags[i] == 0)
      continue;
    if (!(*(u8 *)(obj + 0x1fc) & 0x80) && !(*(u32 *)(obj + 0x1414) & 0x400) &&
        !(*(u32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x14c) &
          0x1000)) {
      if (*(i32 *)(obj + 0x1164) != 2 || *(i32 *)(obj + 0x1160) == 0)
        continue;
    }
    i32 flat;
    if (flags[i] == 1) {
      v = *(NUVEC *)(obj + 0x80);
      if (*(f32 *)(obj + 0x21c) != 2000000.0) {
        f32 half = vals[i] * 0.5;
        if (((NUVEC *)p)->y - half < *(f32 *)(obj + 0x21c))
          continue;
      }
      flat = 0;
    } else {
      v.x = *(f32 *)(obj + 0x80);
      v.y = flags[i] == 4 ? ((NUVEC *)p)->y : *(f32 *)(obj + 0x84);
      flat = 1;
      v.z = *(f32 *)(obj + 0x88);
    }
    NuVecSub(&d, (NUVEC *)p, &v);
    if (flat)
      d.y = 0.0f;
    NuVecNorm(&nrm, &d);
    NuVecScale(&nrm, &nrm, vals[i]);
    NuVecAdd(&d, &d, &nrm);
    u16 plat = *(u16 *)(obj + 0x15bc);
    if (plat != 0xffff)
      PlatOnOff((i16)plat, 0);
    if (NewRayCastScaleYMask(&v, &d, 0.0f, 1.0f, 0, g_unk009623b4 | 0x1f)) {
      NuVecAdd(&hit, &v, &d);
      t = (f32)kind[i];
      if (a3 != 0) {
        if (ClimbType_Allowed(obj, NewRayCastGetImpactTerrainType()) != 0)
          continue;
        t = Obj_GetAnimSpeed((Obj0065cc10 *)obj) /
            *(f32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0xb0) * 1.25;
      }
      char *who = obj;
      if (*(i32 *)(obj + 0x1164) == 2 && *(char **)(obj + 0x1160) != 0)
        who = *(char **)(obj + 0x1160);
      PushAway(&hit, 10.0f, 0, 0, (i32)who, 0, 0, t, 0x41);
    }
    plat = *(u16 *)(obj + 0x15bc);
    if (plat != 0xffff)
      PlatOnOff((i16)plat, 1);
  }
}
