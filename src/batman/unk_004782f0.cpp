// batman/unk_004782f0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"

// FUNCTION: LEGOBATMAN 0x004782f0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004782f0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct Unk_00478320 {
  f32 a;
  f32 b;
  void SetB(f32 v);
};
// FUNCTION: LEGOBATMAN 0x00478320
void Unk_00478320::SetB(f32 v) { b = v; }

struct Unk478810Ent {
  u16 w[12];
  u8 b18;
  u8 b19;
  u8 b1a;
  u8 flags1b;
  u8 pad1c[4];
};
struct Unk478810Obj {
  u8 pad0[0x84];
  u8 b84;
};
extern Unk478810Ent *EDataList;
extern u8 *g_unk009c59cc;

struct WORLDINFO_s;

// STUB: LEGOBATMAN 0x00478330
void Status_SceneName(WORLDINFO_s *world, char *out) {
  char hero[] = "stuff\\status\\hero_";
  char villain[] = "stuff\\status\\villain_";
  char name[4];
  i32 mode = 0;
  u32 flags;
  if (world == 0) {
    return;
  }
  for (i32 k = 0; k < 8; k++) {
    ((i32 *)out)[k] = 0;
  }
  char *p = *(char **)((char *)world + 0x130);
  name[3] = 0;
  name[2] = 0;
  name[1] = 0;
  name[0] = 0;
  flags = *(u32 *)(p + 0x7c);
  if (flags & 4) {
    if (!(flags & 0x4000) && (flags & 0x8000)) {
      mode = 1;
    }
  } else if (flags & 0x4000) {
    mode = 2;
  } else if (flags & 0x8000) {
    mode = 3;
  }
  switch (mode) {
  case 0:
    NuStrCpy(out, hero);
    NuSPrintf(name, "%d", qrand() / 21846 + 1);
    break;
  case 1:
    NuStrCpy(out, villain);
    NuSPrintf(name, "%d", qrand() / 21846 + 1);
    break;
  case 2:
    NuStrCpy(out, hero);
    NuSPrintf(name, "%d",
              *(char *)(*(char **)((char *)world + 0x130) + 0x8e) + 1);
    break;
  case 3:
    NuStrCpy(out, villain);
    NuSPrintf(name, "%d",
              *(char *)(*(char **)((char *)world + 0x130) + 0x8e) - 2);
    break;
  }
  NuStrCat(out, name);
}

struct Unk4785a0Special {
  i32 a;
  i32 b;
  i32 c;
};
struct Unk4785a0Ent {
  i32 id;
  i32 f4;
  char *name;
  Unk4785a0Special *special;
  char pad10[0x2c - 0x10];
};
extern Unk4785a0Ent g_unk0093d7bc[];
extern f32 g_unk0093d774;
extern f32 g_unk0093d778;
extern f32 g_unk009c61ec;
extern f32 g_unk009c61f0;
i32 NuSpecialFind(void *scene, Unk4785a0Special *dest, char *name, i32 flags);
i32 NuSpecialExistsFn(Unk4785a0Special *sp);
i32 NuSpecialCompare(Unk4785a0Special *a, Unk4785a0Special *b);
void NuSpecialGetBounds(Unk4785a0Special *special, f32 *min, f32 *max);

// STUB: LEGOBATMAN 0x004785a0
void FUN_004785a0(char *obj) {
  i32 count = 0;
  if (obj != 0) {
    Unk4785a0Special *specials;
    if (*(Unk4785a0Special **)(obj + 0x53c0) == 0) {
      u32 p = (*(u32 *)(obj + 0x104) + 3) & ~3u;
      *(u32 *)(obj + 0x104) = p;
      if (p + 0x6c <= *(u32 *)(obj + 0x108)) {
        *(u32 *)(obj + 0x53c0) = p;
        *(u32 *)(obj + 0x104) = p + 0x6c;
      }
    }
    specials = *(Unk4785a0Special **)(obj + 0x53c0);
    i32 k = 0;
    i32 j;
    if (g_unk0093d7bc[0].id != -1) {
      do {
        Unk4785a0Special found;
        found.a = 0;
        found.b = 0;
        found.c = 0;
        if (NuSpecialFind(*(void **)(obj + 0x140), &found,
                          g_unk0093d7bc[k].name, 0)) {
          j = 0;
          Unk4785a0Special *s = specials;
          do {
            if (NuSpecialExistsFn(s)) {
              if (NuSpecialCompare(s, &found) != 0) {
                g_unk0093d7bc[k].special = &specials[j];
                break;
              }
              j++;
              s++;
            } else {
              count++;
              specials[j] = found;
              g_unk0093d7bc[k].special = &specials[j];
              break;
            }
          } while (j <= count);
          f32 mn[3];
          f32 mx[3];
          NuSpecialGetBounds(specials, mn, mx);
          g_unk0093d774 = mx[1] - mn[1];
          g_unk0093d778 = mx[0] - mn[0];
          g_unk009c61ec = -g_unk0093d774;
          g_unk009c61f0 = -g_unk0093d778;
        }
        k++;
      } while (g_unk0093d7bc[k].id != -1);
    }
  }
}

// STUB: LEGOBATMAN 0x00478810
void FUN_00478810(Unk478810Obj *obj) {
  i32 k;
  i32 i;
  i32 n;
  if (obj == 0) {
    return;
  }
  n = EPISODECOUNT;
  i = 0;
  k = -1;
  for (; i < n; i++) {
    if (EDataList[i].flags1b & 1) {
      k++;
      i32 id = obj->b84;
      if (((u16 *)EDataList)[i * 16 + EDataList[i].b19 + 1] == id) {
        i32 j = -1;
        for (i = 0; i < n; i++) {
          if (EDataList[i].flags1b & 2) {
            j++;
            if (j == k) {
              g_unk009c59cc[((i16 *)EDataList)[i * 16 + 2] * 12 + 0x77da] = 1;
              return;
            }
          }
        }
        return;
      }
    }
  }
}

struct Unk478900Sel {
  i32 pad0[3];
  i32 id; // 0xc
  i16 s10;
  char pad12[0x20 - 0x12];
  i32 i20;
  f32 f24;
};
struct Unk478900Obj {
  char pad0[0xbc];
  u8 flagsbc;
  char padbd[0x130 - 0xbd];
  Unk478900Sel *p130;
  Unk478900Sel *p134;
  Unk478900Sel *p138;
};
extern i32 g_unk0093d784;
extern f32 g_unk0093d780;
extern f32 g_unk009c61f4;
extern f32 g_unk00a95fe0;
// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s v000;
void NuMtxSetIdentity(numtx_s *m);
void NuMtxSetRotationX(numtx_s *m, i32 a);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
i32 NuSpecialDrawAtAlpha(Unk4785a0Special *handle, numtx_s *matrix, f32 alpha);
f32 SeekLinearF(f32 current, f32 target, f32 step);

// STUB: LEGOBATMAN 0x00478900
void FUN_00478900(Unk478900Obj *obj) {
  nuvec_s v = v000;
  i32 hit = 0;
  i32 slot = -1;
  i32 i;
  f32 w;
  f32 z = 0.0f;
  if (g_unk009c61f4 < z) {
    f32 t = (f32)((g_unk009c61f4 - -3.0) / 3.0);
    w = NuSinApprox((i32)(t * 16384.0 + 49152.0) + 0x4000);
  } else {
    f32 t = (f32)(1.0 - (g_unk009c61f4 - z) / (0.5 - z));
    w = (f32)(NuSinApprox((i32)(t * 16384.0 + 49152.0) + 0x4000) * 0.75 + 0.25);
  }
  for (i = 0; g_unk0093d7bc[i].id != -1; i++) {
    i32 s = i % 9;
    Unk478900Sel *a = obj->p138;
    if (a->s10 == -1 && obj->p134 != 0) {
      Unk478900Sel *b = obj->p134;
      if (b->s10 == -1 && obj->p130 != 0) {
        if (g_unk0093d7bc[i].id == obj->p130->id) {
          hit = 1;
          slot = s;
        }
      } else if (g_unk0093d7bc[i].id == b->id) {
        hit = 1;
        slot = s;
      }
    } else if (g_unk0093d7bc[i].id == a->id) {
      slot = s;
    }
    if (i < 9) {
      numtx_s m;
      i32 row = s % g_unk0093d784;
      i32 col = -(s / g_unk0093d784);
      NuMtxSetIdentity(&m);
      NuMtxSetRotationX(&m, -0x4000);
      v.x = row * g_unk0093d774 + g_unk009c61ec;
      v.y = col * g_unk0093d778 - g_unk009c61f0;
      v.z = (f32)(0.88f - g_unk009c61f4);
      NuMtxTranslate(&m, &v);
      NuSpecialDrawAtAlpha(g_unk0093d7bc[i].special, &m, w);
    }
  }
  if (obj->p138->i20 == -1) {
    Unk478900Sel *a = obj->p138;
    f32 lim = 3.1f;
    if (hit != 0 && lim > a->f24) {
      a->f24 = lim;
    }
    obj->p138->f24 = obj->p138->f24 + g_unk00a95fe0;
    a = obj->p138;
    if (a->f24 < 1.0f) {
      f32 q =
          (f32)(1.0 -
                (NuSinApprox(0x4000 - (i32)(a->f24 * -32768.0)) + 1.0) * 0.5);
      q = (f32)(q * 0.25);
      g_unk009c61f4 = SeekLinearF(g_unk009c61f4, 0.0f, q);
    } else if (a->f24 < 2.0f) {
      f32 q = (f32)(a->f24 - 1.0);
      q = (f32)(NuSinApprox((i32)(q * 16384.0 + 32768.0) + 0x4000) + 1.0);
      g_unk009c61ec =
          g_unk009c61ec +
          ((f32)(-slot % g_unk0093d784) * g_unk0093d774 - g_unk009c61ec) * q;
      g_unk009c61f0 =
          g_unk009c61f0 +
          ((f32) - (slot / g_unk0093d784) * g_unk0093d778 - g_unk009c61f0) * q;
    } else if (a->f24 < 2.1f && !(obj->flagsbc & 2)) {
      f32 q = (f32)(a->f24 - 2.0);
      q = (f32)(1.0 - q / 0.1);
      q = NuSinApprox((i32)(q * 16384.0 + 49152.0) + 0x4000);
      g_unk009c61ec =
          g_unk009c61ec +
          ((f32)(-slot % g_unk0093d784) * g_unk0093d774 - g_unk009c61ec) * q;
      g_unk009c61f0 =
          g_unk009c61f0 +
          ((f32) - (slot / g_unk0093d784) * g_unk0093d778 - g_unk009c61f0) * q;
    } else if (a->f24 < 2.1f && !(obj->flagsbc & 2)) {
      f32 q = (f32)(a->f24 - 2.1);
      if (g_unk0093d780 == 1.1f) {
        a->f24 = 1.1f;
        return;
      }
      q = (f32)(1.0 - (NuSinApprox(0x4000 - (i32)(q * -32768.0)) + 1.0) * 0.5);
      q = (f32)(q * 0.25);
      g_unk009c61f4 = SeekLinearF(g_unk009c61f4, 0.5f, q);
    } else {
      a->f24 = 0.0f;
      obj->p138->i20 = 0;
      obj->p130 = 0;
    }
  }
}

struct Unk0047c3c0Obj {
  char pad0[0x28];
  u32 *total;
  char pad2c[0x90 - 0x2c];
  u32 f90;
  u32 f94;
};
void IncreaseScore(u32 *total, unsigned __int64 amount, i32 apply_multiplier);
void FUN_0064d030(Unk0047c3c0Obj *obj);

// FUNCTION: LEGOBATMAN 0x0047c3c0
void FUN_0047c3c0(i32 unused, Unk0047c3c0Obj *obj) {
  IncreaseScore(obj->total, obj->f90 + obj->f94, 0);
  obj->f90 = 0;
  obj->f94 = 0;
  FUN_0064d030(obj);
}

struct Unk47e300Char {
  u32 pad0[0x21];
  u8 index; // 0x84
};
struct Unk47e300Player {
  u32 pad0[8];
  Unk47e300Char *chr; // 0x20
  u32 pad24;
  u32 *total; // 0x28
  u32 pad2c[0x1b];
  u8 prompt0; // 0xb0
  u8 prompt1; // 0xb1
};
struct Unk47e300State {
  u32 pad0[8];
  i32 state;    // 0x20
  f32 time;     // 0x24
  f32 duration; // 0x28
};

// GLOBAL: LEGOBATMAN 0x009cd8bc
extern i16 g_unk009cd8bc;
// GLOBAL: LEGOBATMAN 0x00ad1280
extern f32 g_unk00ad1280;
// GLOBAL: LEGOBATMAN 0x00ad1274
extern i32 g_unk00ad1274;
// GLOBAL: LEGOBATMAN 0x00ad12b4
extern i32 g_unk00ad12b4;
// GLOBAL: LEGOBATMAN 0x00ad1a08
extern i32 g_unk00ad1a08;
// GLOBAL: LEGOBATMAN 0x00966b58
extern i32 g_unk00966b58;
// GLOBAL: LEGOBATMAN 0x00966b5c
extern i32 g_unk00966b5c;
// GLOBAL: LEGOBATMAN 0x00943808
extern f32 g_unk00943808;
// GLOBAL: LEGOBATMAN 0x0094380c
extern f32 g_unk0094380c;

void FUN_0064f500(Unk47e300Player *player, i32 mode, f32 value);
void FUN_0064e8a0(f32 a, f32 b, f32 c, f32 d, f32 e, i32 index,
                  Unk47e300Player *player, f32 f);
void FUN_00650790(f32 a, f32 b, f32 c, f32 d, f32 e, i32 index,
                  Unk47e300Player *player, f32 f, i32 g);
void FUN_00635e30(i32 total, f32 y, f32 scale, i32 remember, f32 phase, i32 red,
                  i32 green, i32 blue);
i32 DrawPlayerIconPrompts(i32 a, i32 b, f32 c, i32 d, i32 e, i32 f, i32 g,
                          i32 h, i32 i, f32 j, i32 k, i32 l, i32 m, i32 n);

// STUB: LEGOBATMAN 0x0047e300
void FUN_0047e300(Unk47e300State *ctx, Unk47e300Player *player, f32 x) {
  f32 y;
  if (*(i32 *)&x == 0) {
    return;
  }
  switch (ctx->state) {
  case -1:
    break;
  case 0:
    if (ctx->time < 0.5f) {
      x = NuSinApprox((i32)(ctx->time * 2.0f * 16384.0));
      FUN_0064f500(player, 0, x);
    } else {
      x = 1.0f;
      FUN_0064f500(player, 1, x);
      DrawPlayerIconPrompts(player->prompt0, g_unk009cd8bc, 1.0f, -1, -1, -1,
                            -1, player->prompt1, g_unk009cd8bc, 1.0f, -1, -1,
                            -1, -1);
    }
    y = NuSinApprox((i32)(x * 16384.0));
    if (x > 0.0f) {
      g_unk00ad1280 = 0.0f;
      y = (f32)(y * (f64)0.2f);
      g_unk00ad1274 = ((u8 *)g_unk009c59cc)[player->chr->index * 12 + 0x77dd];
      FUN_0064e8a0(-0.62f, -0.65f, 1.1f, y, y,
                   ((u8 *)g_unk009c59cc)[player->chr->index * 12 + 0x77dd],
                   player, 0.0f);
      FUN_00650790(0.65f, -0.65f, 1.1f, y, y,
                   ((u8 *)g_unk009c59cc)[g_unk00ad12b4 + 0x7bdc], player, 0.0f,
                   g_unk00ad12b4);
      x = (g_unk00943808 - g_unk0094380c) + g_unk0094380c;
      FUN_00635e30(*player->total, x, 1.0f, 1, x, g_unk00966b58, g_unk00966b5c,
                   g_unk00ad1a08);
    }
    break;
  case 1:
  case 2:
    x = 1.0f - NuSinApprox((i32)(ctx->time / ctx->duration * 16384.0));
    FUN_0064f500(player, 0, x);
    y = NuSinApprox((i32)(x * 16384.0));
    if (x > 0.0f) {
      g_unk00ad1280 = 0.0f;
      y = (f32)(y * (f64)0.2f);
      g_unk00ad1274 = ((u8 *)g_unk009c59cc)[player->chr->index * 12 + 0x77dd];
      FUN_0064e8a0(-0.62f, -0.65f, 1.1f, y, y,
                   ((u8 *)g_unk009c59cc)[player->chr->index * 12 + 0x77dd],
                   player, 0.0f);
      FUN_00650790(0.65f, -0.65f, 1.1f, y, y,
                   ((u8 *)g_unk009c59cc)[g_unk00ad12b4 + 0x7bdc], player, 0.0f,
                   g_unk00ad12b4);
      x = (g_unk00943808 - g_unk0094380c) + g_unk0094380c;
      FUN_00635e30(*player->total, x, 1.0f, 1, x, g_unk00966b58, g_unk00966b5c,
                   g_unk00ad1a08);
    }
    break;
  default:
    return;
  }
}
