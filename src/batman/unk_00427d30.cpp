// batman/unk_00427d30.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include <stddef.h>
#include <string.h>

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "worldinfo_unk.h"

void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

void ResetPlayer(struct gameobject_s *arg0, i32 arg1, struct nuvec_s *arg2,
                 i32 arg3);

extern struct gameobject_s *Player[8];

void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

extern i32 PLAYERCOUNT;

struct UnkShadowObj {
  char pad0[0x84];
  f32 y;
  char pad1[0x21c - 0x88];
  f32 floor_height;
};
extern f32 ComplexShadowBase;
extern i32 VehicleArea;
void NuRndrShadowDirCol(const NUVEC *direction, u32 colour, f32 near_distance,
                        f32 far_distance);

// FUNCTION: LEGOBATMAN 0x004261c0
void ConfigureComplexShadow(UnkShadowObj *object) {
  NUVEC direction;
  f32 distance;
  if (object != NULL) {
    direction.x = 65536.0f;
    direction.y = object->y;
    direction.z = object->floor_height - 0.1f;
  } else {
    direction.x = 0.0f;
    direction.y = -ComplexShadowBase * 0.25;
    direction.z = 0.0f;
  }
  distance = VehicleArea != 0 ? 150.0f : 30.0f;
  NuRndrShadowDirCol(&direction, 0x17000000u, distance, distance);
}

struct Unk426270Ent {
  i16 id;
  u8 flag;
  u8 pad3;
};
struct Unk426270Model {
  char pad0[3];
  u8 loaded;
};
struct Unk426270Sc {
  u8 type;
  char pad1[3];
  char *name;
};
// GLOBAL: LEGOBATMAN 0x00963c54
extern i32 g_unk00963c54;
// GLOBAL: LEGOBATMAN 0x00963fc4
extern i32 g_unk00963fc4;
// GLOBAL: LEGOBATMAN 0x00a94750
extern i32 g_unk00a94750;
// GLOBAL: LEGOBATMAN 0x00a9474c
extern i32 g_unk00a9474c;
// GLOBAL: LEGOBATMAN 0x00a958bc
extern u32 g_unk00a958bc;
// GLOBAL: LEGOBATMAN 0x00a958c0
extern u32 g_unk00a958c0;
// GLOBAL: LEGOBATMAN 0x0093693c
extern i32 g_unk0093693c;
// GLOBAL: LEGOBATMAN 0x00936940
extern i32 g_unk00936940;
// GLOBAL: LEGOBATMAN 0x009363ac
extern void *g_unk009363ac;
// GLOBAL: LEGOBATMAN 0x00aca8e0
extern i32 g_unk00aca8e0;
// GLOBAL: LEGOBATMAN 0x00938378
extern Unk426270Sc g_unk00938378[];
// GLOBAL: LEGOBATMAN 0x00960894
extern char *WORLD_;
void FUN_00599350(Unk426270Ent *ents, i32 a, u32 *b, u32 c, i32 d, i32 e, i32 f,
                  i32 g);
Unk426270Model *APICharacterLoaded(i32 character_id);
void FUN_0061f120(i32 idx);
void ExtraModels_MakeList(Unk426270Ent *models, i32 count, void *extra,
                          i16 *out, i32 max);
void FUN_0061f6b0(Unk426270Ent *list, i32 unused, u32 *b, u32 *c);
void *IconScene_FindById(i32 id);
i32 NuSpecialFind(void *scene, void *out, char *name, i32 flags);

struct Unk426270Spec {
  u8 special[0xe];
  u8 found;
  u8 padf;
};

// FUNCTION: LEGOBATMAN 0x00426270
void FUN_00426270(void) {
  Unk426270Ent ents[5];
  i32 model;
  i16 list[4];

  ents[1].id = -1;
  ents[0].id = (i16)g_unk00963c54;
  i32 first = ents[0].id;
  g_unk00a94750 = g_unk00963fc4 == 0;

  ents[2].id = -1;
  ents[3].id = -1;
  ents[4].id = -1;
  ents[0].flag = 1;
  ents[0].pad3 = 0;
  *(u16 *)&ents[1].flag = 0;
  *(u16 *)&ents[2].flag = 0;
  *(u16 *)&ents[3].flag = 0;
  *(u16 *)&ents[4].flag = 0;
  i32 n = 1;
  g_unk00a9474c = 1;
  FUN_00599350(ents, 0, &g_unk00a958bc, g_unk00a958c0, g_unk0093693c, 0, 0, 0);
  model = (i32)APICharacterLoaded(ents[0].id);
  if (model != 0) {
    ExtraModels_MakeList(ents, 1, g_unk009363ac, list, 4);
    for (i32 i = 0; (u16)list[i] != 0xffff; i++) {
      ents[n].id = list[i];
      ents[n].flag = 1;
      n++;
    }
    g_unk00a94750 = g_unk00963fc4 == 0;
    ents[n].id = -1;
    g_unk00a9474c = 1;
    FUN_00599350(&ents[1], 0, &g_unk00a958bc, g_unk00a958c0, g_unk0093693c, 0,
                 0, 0);
    FUN_0061f6b0(ents, 0, &g_unk00a958bc, &g_unk00a958c0);
    void *scene = IconScene_FindById(first);
    if (scene != 0) {
      for (i32 i = 0; i < g_unk00aca8e0; i++) {
        if (g_unk00938378[i].type == 3 &&
            (*(Unk426270Spec **)(WORLD_ + 0x2b04))[i].found == 0 &&
            NuSpecialFind(scene, &(*(Unk426270Spec **)(WORLD_ + 0x2b04))[i],
                          g_unk00938378[i].name, 1) != 0) {
          (*(Unk426270Spec **)(WORLD_ + 0x2b04))[i].found = 1;
        }
      }
    }
    ((Unk426270Model *)model)->loaded = 1;
    g_unk00936940 = g_unk00963c54;
  } else {
    FUN_0061f120(ents[0].id);
    g_unk00936940 = g_unk00963c54;
  }
  g_unk00963c54 = -1;
}

// GLOBAL: LEGOBATMAN 0x009363bc
extern i16 g_unk009363bc;
// GLOBAL: LEGOBATMAN 0x009363c0
extern i16 g_unk009363c0;
// GLOBAL: LEGOBATMAN 0x009364e4
extern i16 g_unk009364e4;
// GLOBAL: LEGOBATMAN 0x009364e8
extern i16 g_unk009364e8;
// GLOBAL: LEGOBATMAN 0x00936944
extern f32 g_unk00936944;
// GLOBAL: LEGOBATMAN 0x009c58d0
extern f32 g_unk009c58d0;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 g_unk00a95fe0;
// GLOBAL: LEGOBATMAN 0x029f4018
extern i32 g_unk029f4018;
// GLOBAL: LEGOBATMAN 0x00a958b8
extern i32 g_unk00a958b8;
// GLOBAL: LEGOBATMAN 0x00960684
extern i32 g_unk00960684[2];
// GLOBAL: LEGOBATMAN 0x0096068c
extern i32 g_unk0096068c[2];
// GLOBAL: LEGOBATMAN 0x00acb6d0
extern i16 **g_unk00acb6d0;
// GLOBAL: LEGOBATMAN 0x00acb6d4
extern i16 **g_unk00acb6d4;
// GLOBAL: LEGOBATMAN 0x00acb81c
extern char *g_unk00acb81c;
// GLOBAL: LEGOBATMAN 0x00acb820
extern i32 g_unk00acb820;
// GLOBAL: LEGOBATMAN 0x00acb82c
extern char *g_unk00acb82c;
// GLOBAL: LEGOBATMAN 0x00a94740
extern char *g_unk00a94740;
i32 GetMenuID(void);
i32 bgGetProcActive(void);
i32 Players_AveragePos(void *position, void *socket);
i32 FUN_0061f150(i32 idx);
i32 Collection_Got(i32 id);
void bgPostRequest(void *fn, void *par, void *a, void *b);
extern "C" i32 FUN_0073c990(void);

struct Unk426510Model {
  u8 pad0[0x148];
  u32 flags;
  u8 pad14c[0x240 - 0x14c];
};
struct Unk426510Char {
  u32 pad0;
  u32 flags;
  u8 pad8[0x14 - 8];
  u16 size;
  u8 pad16[0x48 - 0x16];
};

// FUNCTION: LEGOBATMAN 0x00426510
void FUN_00426510(void) {
  i32 ents[328];
  i32 buf[3];
  i32 idx;
  i32 menu = GetMenuID();
  if (menu == 0xd || menu == 0x11 || menu == 0x12 || menu == 0x13 ||
      menu == 0x10) {
    return;
  }
  if (g_unk00963c54 != -1 || g_unk00936940 != -1) {
    return;
  }
  if (bgGetProcActive() != 0) {
    g_unk00936944 = 0.1f;
    return;
  }
  if (g_unk00936944 > 0.0f) {
    g_unk00936944 = g_unk00936944 - g_unk00a95fe0;
    return;
  }
  if (g_unk029f4018 > 0xfd) {
    return;
  }
  if (*(u8 **)(WORLD_ + 0x130) != 0 &&
      ((*(u8 **)(WORLD_ + 0x130))[0x7c] & 0x40) != 0) {
    if (Players_AveragePos(buf, 0) == 0) {
      return;
    }
  }
  i32 cur = g_unk00a958c0;
  f64 ratio = (f64)(cur - g_unk00a958b8) / 7077888.0;
  i32 need = (i32)(i64)(ratio * -1048576.0);
  if ((i32)(g_unk00a958c0 - g_unk00a958bc) <
      (i32)((0x3ff - need) & 0xfffffc00)) {
    return;
  }
  i32 n = 0;
  for (i32 i = 0; i < 4; i++) {
    i32 v = i < 2 ? g_unk00960684[i] : g_unk0096068c[i - 2];
    if (v != -1) {
      if (APICharacterLoaded(v) == 0 && FUN_0061f150(v) == 0) {
        ents[0] = v;
        idx = 0;
        goto pick;
      }
    }
  }
  if (g_unk00acb6d0 != 0) {
    i32 k = 0;
    if (*(i32 *)g_unk00acb6d0 != 0) {
      do {
        i32 c = *g_unk00acb6d0[k];
        if (c != -1) {
          if (APICharacterLoaded(c) == 0 && FUN_0061f150(c) == 0) {
            ents[0] = c;
            idx = 0;
            goto pick;
          }
        }
        k++;
      } while (*(i32 *)(g_unk00acb6d0 + k) != 0);
    }
  }
  if (g_unk00acb6d4 != 0) {
    i32 k = 0;
    if (*(i32 *)g_unk00acb6d4 != 0) {
      do {
        i32 c = *g_unk00acb6d4[k];
        if (c != -1) {
          if (APICharacterLoaded(c) == 0 && FUN_0061f150(c) == 0) {
            ents[0] = c;
            idx = 0;
            goto pick;
          }
        }
        k++;
      } while (*(i32 *)(g_unk00acb6d4 + k) != 0);
    }
  }
  i32 mode = 1;
  do {
    i32 ch = 0;
    if (g_unk00acb820 > 0) {
      do {
        if (mode != 0) {
          if (ch != g_unk009363bc && ch != g_unk009363c0 &&
              ch != g_unk009364e4 && ch != g_unk009364e8) {
            goto next;
          }
        } else if ((((Unk426510Model *)g_unk00acb82c)[ch].flags & 0x200000) ==
                   0) {
          goto next;
        }
        if ((((Unk426510Char *)g_unk00acb81c)[ch].flags & 0x4002000) == 0 &&
            APICharacterLoaded(ch) == 0 &&
            (i32)((Unk426510Char *)g_unk00acb81c)[ch].size +
                    *(i32 *)(g_unk00a94740 + 0x2c) <=
                *(i32 *)(g_unk00a94740 + 0x14) &&
            Collection_Got(ch) != 0) {
          ents[n] = ch;
          n++;
        }
      next:
        ch++;
      } while (ch < g_unk00acb820);
      if (n != 0) {
        if (n <= 0) {
          return;
        }
        if (n > 1) {
          idx = qrand() / (0xffff / n + 1);
        } else {
          idx = 0;
        }
      pick:
        g_unk00963c54 = ents[idx];
        g_unk009c58d0 = 0.0f;
        bgPostRequest((void *)FUN_00426270, 0, 0, 0);
        return;
      }
    }
    mode--;
  } while (mode > -1);
}

struct CHEAT_s;
i32 Cheat_IsOn(CHEAT_s *cheat);
extern CHEAT_s g_unk009370f0;
struct Unk426f80Obj {
  char pad0[0x1278];
  f32 f1278;
};

struct CharSysView2 {
  char pad0[0x10];
  i32 count;
  char pad14[4];
  char *chars;
};
struct GCDataView2 {
  char pad0[4];
  char *layers;
  char pad8[0x234];
  u8 layer_count;
  char pad23d[3];
};
extern CharSysView2 *apicharsys;
extern GCDataView2 *GCDataList;
i32 NuHGobjGetLayerIndex(const char *name, void *object);

extern u8 g_unk00936b4c[];
extern u8 g_unk00936b50[];
extern u8 g_unk00936b54[];

// FUNCTION: LEGOBATMAN 0x00426960
struct gameobject_s *GetOtherActivePlayer(struct gameobject_s *object) {
  struct gameobject_s *other = 0;
  if (object == Player[0]) {
    other = Player[1];
  } else if (object == Player[1]) {
    other = Player[0];
  } else {
    return 0;
  }
  if (other != 0) {
    if (((unsigned char *)other)[0x1fc] & 0x80) {
      return other;
    }
  }
  return 0;
}

struct Unk4269a0Data {
  char pad0[0x168];
  u32 mask168;
  char pad16c[0x228 - 0x16c];
  signed char b228;
  signed char b229;
  signed char b22a;
  signed char b22b;
  signed char b22c;
  signed char b22d;
  signed char b22e;
  signed char b22f;
};
struct Unk4269a0P54 {
  char pad0[0x24];
  Unk4269a0Data *data;
};
struct Unk4269a0P1144 {
  char pad0[0x14];
  u32 flags14;
  char pad18[4];
  u32 v1c;
  u32 v20;
  u32 v24;
  u32 v28;
  u32 v2c;
};
struct Unk4269a0Obj {
  char pad0[0x54];
  Unk4269a0P54 *p54;
  char pad58[0x9db - 0x58];
  char b9db;
  char pad9dc[0x1144 - 0x9dc];
  Unk4269a0P1144 *p1144;
  char pad1148[0x1158 - 0x1148];
  void *p1158;
  char pad115c[0x1418 - 0x115c];
  u32 flags1418;
  char pad141c[0x1574 - 0x141c];
  i32 v1574;
  char pad1578[0x1590 - 0x1578];
  u8 b1590;
  char pad1591[0x15b0 - 0x1591];
  i16 s15b0;
};
// GLOBAL: LEGOBATMAN 0x009ca894
extern i32 g_unk009ca894;
// GLOBAL: LEGOBATMAN 0x009363fc
extern i16 g_unk009363fc;
i32 FUN_005e76b0(void *obj);
i32 FUN_005e7810(void *obj);
struct GameObject_s;
void SpecialMove_AdjustLayerBits(GameObject_s *object, u32 &bits);

// FUNCTION: LEGOBATMAN 0x004269a0
u32 FUN_004269a0(u32 bits, Unk4269a0Obj *obj) {
  Unk4269a0Data *d = obj->p54->data;
  u32 a;
  u32 b;
  u32 c;
  i32 sa = d->b22a;
  if (sa != -1) {
    a = 1 << sa;
  } else {
    a = 0;
  }
  i32 sb = d->b228;
  if (sb != -1) {
    b = 1 << sb;
  } else {
    b = 0;
  }
  i32 sc = d->b229;
  if (sc != -1) {
    c = 1 << sc;
  } else {
    c = 0;
  }
  if (obj->v1574 == 0 && obj->b9db != 'a') {
    if ((obj->flags1418 & 0x2000) != 0) {
      bits = (bits & ~c) | b;
    }
  } else {
    bits &= ~c & ~b;
  }
  if (b != 0) {
    i32 r = FUN_005e76b0(obj);
    if (r == 1) {
      bits |= b;
    } else if (r == -1) {
      bits &= ~b;
    }
  }
  if (c != 0 && FUN_005e7810(obj) != 0) {
    bits &= ~c;
  }
  Unk4269a0P1144 *p = obj->p1144;
  if (p != 0) {
    if ((p->flags14 & 0x200) != 0) {
      bits &= ~a;
    }
    switch (obj->b1590) {
    case 0:
      bits = p->v1c;
      break;
    case 1:
      bits = p->v20;
      break;
    case 2:
      bits = p->v24;
      break;
    case 3:
      bits = p->v28;
      break;
    case 4:
      bits = p->v2c;
      break;
    default:
      bits = p->v20;
    }
  }
  u32 m = obj->p54->data->mask168;
  if (m != 0 && obj->p1158 != 0 && obj->b9db == ';') {
    bits &= ~m;
  }
  if (*(i32 *)(WORLD_ + 0x12c) == g_unk009ca894 &&
      obj->s15b0 == g_unk009363fc) {
    bits = 0xe;
  }
  if ((obj->p1158 != 0 && obj->b9db == ';') || obj->b9db == 'E') {
    Unk4269a0Data *e = obj->p54->data;
    u32 mk = 0;
    i32 s0 = e->b22c;
    if (s0 != -1) {
      mk = 1 << s0;
    }
    i32 s1 = e->b22d;
    if (s1 != -1) {
      mk |= 1 << s1;
    }
    i32 s2 = e->b22e;
    if (s2 != -1) {
      mk |= 1 << s2;
    }
    i32 s3 = e->b22f;
    if (s3 != -1) {
      mk |= 1 << s3;
    }
    bits &= ~mk;
  }
  SpecialMove_AdjustLayerBits((GameObject_s *)obj, bits);
  return bits;
}

// FUNCTION: LEGOBATMAN 0x00426c50
static void FUN_00426c50(char *obj) {
  *(u32 *)(obj + 0x1584) = 0x81;
  *(u32 *)(obj + 0x1584) |= 1 << g_unk00936b54[qrand() / 21846];
  *(u32 *)(obj + 0x1584) |= 1 << g_unk00936b50[qrand() / 21846];
  *(u32 *)(obj + 0x1584) |= 1 << g_unk00936b4c[qrand() / 21846];
}

extern u8 g_unk00936b58[];
extern u8 g_unk00936b5c[];
extern u8 g_unk00936b60[];
extern u8 g_unk00936b64[];
extern u8 g_unk00936b68[];
extern u8 g_unk00936b6c[];

// FUNCTION: LEGOBATMAN 0x00426d10
static void FUN_00426d10(char *obj) {
  if ((f64)qrand() * (f64)(1.0f / 65535.0f) < 0.5) {
    *(u32 *)(obj + 0x1584) = 0x4001;
    *(u32 *)(obj + 0x1584) |= 1 << g_unk00936b6c[qrand() / 21846];
    *(u32 *)(obj + 0x1584) |= 1 << g_unk00936b68[qrand() / 21846];
    *(u32 *)(obj + 0x1584) |= 1 << g_unk00936b64[qrand() / 21846];
    *(u32 *)(obj + 0x1414) &= 0xffffbfff;
  } else {
    *(u32 *)(obj + 0x1584) = 3;
    *(u32 *)(obj + 0x1584) |= 1 << g_unk00936b60[qrand() / 21846];
    *(u32 *)(obj + 0x1584) |= 1 << g_unk00936b5c[qrand() / 21846];
    *(u32 *)(obj + 0x1584) |= 1 << g_unk00936b58[qrand() / 21846];
    *(u32 *)(obj + 0x1414) |= 0x4000;
  }
}

// FUNCTION: LEGOBATMAN 0x00426ec0
void FUN_00426ec0(void) {
  i32 i = 0;
  if (apicharsys->count > 0) {
    char *c = 0;
    do {
      char *ch = apicharsys->chars + (i32)c;
      GCDataView2 *d = &GCDataList[*(i16 *)ch];
      i32 j;
      for (j = 0; j < d->layer_count; j++) {
        *(i16 *)(d->layers + j * 0x1c + 0x1a) =
            (i16)NuHGobjGetLayerIndex(d->layers + j * 0x1c, *(void **)(ch + 4));
      }
      i++;
      c += 0x6c;
    } while (i < apicharsys->count);
  }
}

// FUNCTION: LEGOBATMAN 0x00426f80
i32 FUN_00426f80(Unk426f80Obj *obj) {
  if (Cheat_IsOn(&g_unk009370f0)) {
    return 1;
  }
  if (obj != NULL && obj->f1278 > 0.0f) {
    return 1;
  }
  return 0;
}

#define OF(T, p, o) (*(T *)((char *)(p) + (o)))

// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s v000;
// GLOBAL: LEGOBATMAN 0x0096069c
extern f32 TOGGLEHOLDTIME;
void FUN_004021bc(char *object, i32 a);
void FUN_0040228e(char *object, void *character_data);
void FUN_004027b1(char *object, i32 a, i32 idle);
void FUN_0040100a(char *object, i32 a);
void ResetAnimPacket(void *packet, i32 anim);
void SetAnimTimeRandom(void *model, void *packet);
void ScaleGameObject(char *object);
void SetFlicker(char *object, f32 duration);
void ResetCoinPacket(void *packet);

// FUNCTION: LEGOBATMAN 0x00426fd0
void ResetPlayerMoves(char *object) {
  char *character_data;
  FUN_004021bc(object, 1);
  FUN_0040228e(object, OF(char *, object, 0x54));
  OF(f32, object, 0x1570) = 0.0f;
  OF(nuvec_s, object, 0x200) = v000;
  OF(f32, object, 0x120c) = 0.0f;
  OF(f32, object, 0x1234) = TOGGLEHOLDTIME;
  OF(u32, object, 0x1410) |= 0x800;
  FUN_004027b1(object, 2, OF(i16, object, 0x162c));
  if (OF(void *, OF(char *, OF(char *, object, 0x50), 0xc),
         OF(i16, object, 0x162c) * 4) != NULL) {
    ResetAnimPacket(object + 8, OF(i16, object, 0x162c));
    SetAnimTimeRandom(OF(void *, object, 0x50), object + 8);
  } else {
    ResetAnimPacket(object + 8, -1);
  }
  character_data = OF(char *, object, 0x54);
  OF(u8, object, 0x24e) = 0;
  OF(u8, object, 0x24d) = 0;
  OF(f32, object, 0xa8) = OF(f32, character_data, 0x3c);
  OF(f32, object, 0x1530) = OF(f32, character_data, 0x30);
  OF(f32, object, 0x1524) = OF(f32, character_data, 0x34);
  OF(f32, object, 0x1528) = OF(f32, character_data, 0x38);
  ScaleGameObject(object);
  OF(f32, object, 0x1534) = 0.0f;
  SetFlicker(object, 0.0f);
  ResetCoinPacket(OF(void *, object, 0xb88));
  OF(u32, object, 0x1fc) &= ~0x2000u;
  OF(f32, object, 0x1d8) = 0.0f;
  FUN_0040100a(object, 1);
  OF(u32, object, 0x1598) = 0;
}

// from saga-pc legogame/creature.cpp
// FUNCTION: LEGOBATMAN 0x00427d30
extern "C" void SetPlayerGroupPosition(f32 x, f32 y, f32 z) {
  i32 i;
  NUVEC offset = {0.0f, 0.0f, 0.2f};
  for (i = 0; i < PLAYERCOUNT; i++) {
    NUVEC position = {x, y, z};
    NuVecAdd(&position, &position, &offset);
    ResetPlayer(Player[i], 1, &position, 1);
    NuVecRotateY(&offset, &offset, 0x2000);
  }
}

struct AISYS_s;
struct GameObject_s;
i32 NuStrICmp(const char *a, const char *b);
void AIScriptProcessorInit(AISYS_s *sys, void *ai, void *process, void *a,
                           void *b, void *c, i32 d, void *script, void *state);
void ResetAICreature(GameObject_s *obj, AISYS_s *sys);
// GLOBAL: LEGOBATMAN 0x00ab3648
extern i32 HIGHGAMEOBJECT;
// GLOBAL: LEGOBATMAN 0x00960894
extern char *WORLD_;
// GLOBAL: LEGOBATMAN 0x009c59cc
extern char *Game_;

struct AICreatureView {
  char pad0[0x10];
  char script_name[0x54 - 0x10];
  u8 count;
  char pad55[0x84 - 0x55];
  u8 activation_difficulty;
  char pad85[0x87 - 0x85];
  u8 activation_type;
  char pad88[0x90 - 0x88];
  f32 start_stagger;
  char pad94[0xa8 - 0x94];
};

struct AIStateView {
  char pad0[0x18];
  char *name;
};

struct AIObjView {
  char pad0[0x1f8];
  u32 flags_1f8_lo : 10;
  u32 creature : 1;
  u32 flags_1f8_hi : 21;
  u32 flags_1fc_word;
  char pad200[0x257 - 0x200];
  u8 dead;
  char pad258[0x290 - 0x258];
  char ai_packet[8];
  AIStateView *state;
  char pad29c[0x3c8 - 0x29c];
  u8 creature_index;
  char pad3c9[0x3ce - 0x3c9];
  u8 reset_mode;
  char pad3cf[0x3d8 - 0x3cf];
  u8 group_member_index;
  char pad3d9[0x494 - 0x3d9];
  u32 respawn_count;
  f32 spawn_delay;
  char pad49c[0x1648 - 0x49c];
};

struct AILevelProgressView {
  char pad0[0x2808];
  u64 disabled_ai_objects;
};
struct AIWorldView {
  char pad0[0x134];
  AILevelProgressView *level_progress;
};

struct AISystemView {
  char pad0[0x224];
  AICreatureView *creatures;
  char pad228[0x1692 - 0x228];
  u16 reset_flags;
};

struct Unk4283a0PathInfo {
  u32 d[7];
};
// GLOBAL: LEGOBATMAN 0x00ab3790
extern nuvec_s plr_lastpos;
// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s v000;
void FUN_0040235b(GameObject_s *object);
void FUN_004019b0(GameObject_s *object);
void FUN_00401e88(GameObject_s *object);
void FUN_00402716(GameObject_s *object);
void Player_ClearContext(GameObject_s *object, i32 mode);
void Player_ResetContexts(GameObject_s *object);
void FUN_005f3670(GameObject_s *object, i32 a, i32 b, i32 c, i32 d, i32 e);
struct PLAYERITEMTYPE_s;
struct PLAYERITEM_s;
struct GIZMOBLOWUP_s;
PLAYERITEMTYPE_s *PlayerItemType_FindFromIx(i32 ix);
PLAYERITEM_s *PlayerItems_AddItem(GameObject_s *obj, PLAYERITEMTYPE_s *type,
                                  GIZMOBLOWUP_s *blowup, i32 held, i32 current,
                                  i32 def, f32 f);
void FUN_005f9f20(GameObject_s *obj);
i32 Unk_005f8e80(struct Unk5f8e80View *o, i32 mode);
void NuVecSinCosScale(f32 *out, f32 scale, i32 angle);
void FUN_006a9670(void *packet, void *path);
void AISysCharacterSetPathCnx(void *packet, NUVEC *position, void *connection,
                              i32 direction);
void FUN_006b6c40(AISYS_s *system, void *object, void *packet, i32 checks,
                  i32 ground);
void ResetAnimPacket(void *packet, i32 anim);
void SetAnimTimeRandom(void *model, void *packet);
void PortalGameObject(GameObject_s *object, i32 enabled, i32 update_room,
                      i16 room, void *scene);

struct Unk427150Bits {
  u32 lo : 10;
  u32 b10 : 1;
  u32 mid : 16;
  u32 b27 : 1;
  u32 hi : 4;
};
// GLOBAL: LEGOBATMAN 0x00ab0894
extern i32 FreePlay;
// GLOBAL: LEGOBATMAN 0x00ad68f0
extern u8 (*SpecialRouteCharacterTypeIDFn)(char *name);
// GLOBAL: LEGOBATMAN 0x0095fd48
extern u64 CharacterMaskAll;
// GLOBAL: LEGOBATMAN 0x00962144
extern i32 g_unk00962144;
// GLOBAL: LEGOBATMAN 0x009c596c
extern f32 DEFAULT_MOVE_RANGE;
void FUN_004024b9(char *object);
void FUN_00401fb4(char *object);
i32 CanPullLevers(i32 character_id);
i32 NuSpecialExistsFn(void *special);

// FUNCTION: LEGOBATMAN 0x00427150
void InitPlayerAI(char *object) {
  char *character;
  u8 type;
  u64 route_mask;
  i32 can_pull_levers;
  char *suit;
  FUN_004024b9(object);
  OF(char *, object, 0x1574) = NULL;
  if (NuSpecialExistsFn(OF(char *, OF(char *, object, 0x54), 0x24) + 0x14)) {
    OF(char *, object, 0x1574) = OF(char *, object, 0x54);
  }
  OF(Unk427150Bits, object, 0x1418).b10 =
      OF(u32, OF(char *, OF(char *, object, 0x54), 0x24), 0x148) >> 24;
  can_pull_levers = CanPullLevers(OF(i16, object, 0x15b0));
  OF(u32, object, 0x480) &= ~0x10000u;
  OF(Unk427150Bits, object, 0x1410).b27 = can_pull_levers;
  OF(u32, object, 0x3c0) = 0;
  OF(u32, object, 0x3c4) = 0;
  if (FreePlay != 0 && (OF(u32, object, 0x1f8) & 0x400) == 0) {
    OF(u32, object, 0x3c0) = (u32)CharacterMaskAll;
    OF(u32, object, 0x3c4) = (u32)(CharacterMaskAll >> 32);
  } else if (SpecialRouteCharacterTypeIDFn != NULL) {
    suit = OF(char *, object, 0x1144);
    if (suit != NULL) {
      type = SpecialRouteCharacterTypeIDFn(OF(char *, suit, 8));
    } else {
      type = SpecialRouteCharacterTypeIDFn(
          OF(char *, OF(char *, object, 0x54), 0xc));
    }
    if (type != 0xff) {
      if (type < 64) {
        route_mask = (u64)1 << type;
        OF(u32, object, 0x3c0) = (u32)route_mask;
        OF(u32, object, 0x3c4) = (u32)(route_mask >> 32);
      } else {
        OF(u32, object, 0x3c0) = (u32)CharacterMaskAll;
        OF(u32, object, 0x3c4) = (u32)(CharacterMaskAll >> 32);
      }
    }
  }
  OF(f32, object, 0x13ec) = 1000000000.0f;
  OF(f32, object, 0x13f0) = 1000000000.0f;
  character = OF(char *, object, 0x54);
  OF(u8, object, 0x344) = 0;
  OF(f32, object, 0x1404) = 0.0f;
  OF(u32, object, 0x140c) |= 0x20;
  if (g_unk00962144 == 0 && (OF(u32, character, 4) & 0x80) != 0) {
    OF(u32, object, 0x140c) |= 0x40;
  } else {
    OF(u32, object, 0x140c) &= ~0x40u;
  }
  OF(u32, object, 0x143c) = 0;
  OF(u32, object, 0x140c) = (OF(u32, object, 0x140c) & 0x5fffc27f) | 0x80;
  OF(u32, object, 0x1410) &= 0x7ffe6c02;
  OF(f32, object, 0x155c) = 1000000000.0f;
  OF(u32, object, 0x1414) &= 0xc7df4ae4;
  OF(f32, object, 0x1560) = 1000000000.0f;
  OF(u32, object, 0x1418) &= 0xfffffee8;
  if ((OF(u32, object, 0x1f8) & 0x400) != 0) {
    OF(u32, object, 0x1414) &= ~0x100000u;
  } else {
    OF(u32, object, 0x1414) |= 0x100000;
  }
  OF(u32, object, 0x1588) = 0;
  OF(u32, object, 0x158c) = 0;
  OF(f32, object, 0x488) = DEFAULT_MOVE_RANGE;
  OF(u32, object, 0x480) &= ~0x10000000u;
  if (OF(f32, object, 0x488) > 0.0f) {
    OF(u32, object, 0x480) = (OF(u32, object, 0x480) & ~0x8000000u) | 0x4000000;
  } else {
    OF(u32, object, 0x480) &= ~0xc000000u;
  }
  OF(f32, object, 0x13e0) = 1.0f;
  OF(u32, object, 0x1414) &= 0xf97fffff;
  OF(u32, object, 0x1fc) &= 0xfffdffff;
  OF(u32, object, 0x140c) &= 0xff3fffff;
  if ((OF(u32, OF(char *, object, 0x54), 4) & 0x8000000) != 0) {
    OF(u32, object, 0x140c) |= 0x1000000;
  } else {
    OF(u32, object, 0x140c) &= ~0x1000000u;
  }
  OF(u8, object, 0x9ed) &= ~2;
  OF(f32, object, 0x13dc) = 0.0f;
  OF(u32, object, 0x480) &= 0xffffafff;
  OF(f32, object, 0x370) = 1000000000.0f;
  OF(f32, object, 0x380) = 1000000000.0f;
  OF(u32, object, 0x140c) &= 0xadff7fe0;
  OF(f32, object, 0x420) = 0.0f;
  OF(f32, object, 0x13e4) = 0.0f;
  OF(u32, object, 0x1410) &= ~0x10000000u;
  OF(u32, object, 0x13d8) = 0;
  OF(u32, object, 0x364) = 0;
  OF(u32, object, 0x36c) = 0;
  OF(u32, object, 0x374) = 0;
  OF(u32, object, 0x37c) = 0;
  OF(u32, object, 0x270) = 0;
  OF(u32, object, 0x274) = 0;
  OF(u32, object, 0x13c8) = 0;
  OF(u32, object, 0x13cc) = 0;
  OF(u32, object, 0x15e8) = 0;
  OF(u32, object, 0x15ec) = 0;
  OF(u32, object, 0x13d0) = 0;
  OF(u32, object, 0x13d4) = 0;
  OF(u32, object, 0x1418) &= 0xff3fffff;
  memset(object + 0x1470, 0, 0x68);
  OF(u8, object, 0x15c5) = 0;
  OF(u32, object, 0x150c) = 0;
  OF(u32, object, 0x384) = 0;
  OF(u32, object, 0x264) = 0;
  OF(u32, object, 0x268) = 0;
  OF(u32, object, 0x26c) = 0;
  if ((OF(u32, OF(char *, object, 0x54), 4) & 0x4000) != 0 &&
      (OF(i8, object, 0x24c) == -1 || OF(u32, object, 0x1158) != 0)) {
    OF(u32, object, 0x1fc) |= 2;
  } else {
    OF(u32, object, 0x1fc) &= ~2u;
  }
  if ((OF(u32, OF(char *, OF(char *, object, 0x54), 0x24), 0x13c) & 0x2000) !=
      0) {
    OF(u32, object, 0x1414) |= 4;
  } else {
    OF(u32, object, 0x1414) &= ~4u;
  }
  OF(u32, object, 0x1fc) &= 0xffe7f7ff;
  OF(u32, object, 0x1414) &= ~0x20u;
  OF(f32, object, 0x1568) = 1.0f;
  OF(u32, object, 0x1410) &= 0xbbffffff;
  OF(u32, object, 0x1418) &= 0xffe43f9f;
  OF(f32, object, 0x156c) = 0.0f;
  OF(u32, object, 0x142c) = 0;
  OF(u32, object, 0x1430) = 0;
  OF(u32, object, 0x15f8) = 0;
  OF(u8, object, 0x1593) = 0;
  OF(u32, object, 0x1618) = 0;
  OF(u32, object, 0x1408) = 0;
  OF(i16, object, 0x15ce) = -1;
  if ((OF(u32, OF(char *, object, 0x54), 4) & 0x20000000) != 0) {
    OF(u32, object, 0x1580) |= 0x10;
  } else {
    OF(u32, object, 0x1580) &= ~0x10u;
  }
  OF(u32, object, 0x15fc) = 0;
  OF(i16, object, 0x1600) = -1;
  FUN_00401fb4(object);
}

char *Player_StartPos(char *object);
void GetTopBot(char *object);
void GameObjectDimensions(char *object);
void FUN_0063e260(void *position, void *lighting, void *rtl);
void GameObjectOrigin(char *object);
// GLOBAL: LEGOBATMAN 0x00963654
extern i32 Door_NextSock;
// GLOBAL: LEGOBATMAN 0x009693f0
extern i32 complexsockposition_forcesock;
// GLOBAL: LEGOBATMAN 0x00936160
extern i32 movegamecamera_forcesock;
// GLOBAL: LEGOBATMAN 0x00ab089c
extern u8 ResetBits;
// GLOBAL: LEGOBATMAN 0x00ab371c
extern u8 g_unk00ab371c[];
// GLOBAL: LEGOBATMAN 0x00ab3661
extern u8 g_unk00ab3661[];
void ResetRumble(void *packet);
void ResetMiniAnimPacket(void *packet, i32 anim);
void ComplexSockPosition(void *sock_sys, void *position, i32 sock_index,
                         i32 segment, void *out);
void ComplexSockAngles(void *angles);
void FUN_004017a3(GameObject_s *object, i32 a, i32 b);
f32 FUN_00402892(GameObject_s *object);
void FUN_00401d43(GameObject_s *object);
void FUN_00402162(GameObject_s *object);
i32 GetMaxHitPoints(GameObject_s *object);
void SetHitPoints(GameObject_s *object, i32 hp);
i32 FUN_005a2640(GameObject_s *object, void *sock_sys, i32 level);
f32 FUN_00402702(GameObject_s *object, f32 a);
f32 FUN_0041d1e0(i32 angle);

// FUNCTION: LEGOBATMAN 0x00427660
void ResetPlayer(char *object, i32 reset_moves, nuvec_s *position,
                 i32 snap_to_surface) {
  GameObject_s *object_ = (GameObject_s *)object;
  i32 restore_hitpoints;
  i32 player_index;
  f32 surface_y;
  u16 facing;
  if (object == NULL) {
    return;
  }
  restore_hitpoints =
      OF(i8, object, 0x24c) != -1 && OF(u8, object, 0x9db) == 0x2b;
  if (reset_moves != 0) {
    if (position == NULL) {
      position = (nuvec_s *)Player_StartPos(object);
    }
    if (position != NULL) {
      OF(nuvec_s, object, 0x5c) = *position;
    }
    if (OF(i8, object, 0x24c) != -1) {
      OF(u32, object, 0x1414) |= 0x200;
    }
    FUN_00402716(object_);
    OF(nuvec_s, object, 0x80) = OF(nuvec_s, object, 0x5c);
    OF(nuvec_s, object, 0x98) = OF(nuvec_s, object, 0x5c);
    plr_lastpos = OF(nuvec_s, object, 0x80);
    OF(nuvec_s, object, 0x8c) = OF(nuvec_s, object, 0x80);
    OF(nuvec_s, object, 0x128c) = v000;
    OF(nuvec_s, object, 0x68) = OF(nuvec_s, object, 0x128c);
    GetTopBot(object);
    GameObjectDimensions(object);
    OF(u32, object, 0x130c) &= ~0x20000000u;
    OF(u8, object, 0x15c1) = 0;
    OF(u8, object, 0x258) = 0;
    GameObjectOrigin(object);
    ResetRumble(OF(char *, object, 0x112c) + 0x40);
    FUN_0063e260(object + 0x5c, object + 0x530,
                 ((WORLDINFO_s *)WORLD_)->rtl_set);
    ResetMiniAnimPacket(object + 0x9f8, -1);
    OF(i8, object, 0x871) = -1;
    OF(i16, object, 0x872) = -1;
    if (((WORLDINFO_s *)WORLD_)->sock_sys != NULL) {
      if (Door_NextSock != -1 &&
          OF(u8,
             OF(char *, (char *)((WORLDINFO_s *)WORLD_)->sock_sys, 0) +
                 Door_NextSock * 0x184,
             0x32) != 0) {
        complexsockposition_forcesock = Door_NextSock;
        movegamecamera_forcesock = Door_NextSock;
      }
      ComplexSockPosition((char *)((WORLDINFO_s *)WORLD_)->sock_sys,
                          object + 0x5c, OF(i8, object, 0x871),
                          OF(i16, object, 0x872), object + 0x870);
      ComplexSockAngles(object + 0x9f4);
    }
    if (OF(i8, object, 0x24c) >= 0 && OF(i8, object, 0x24c) < 8) {
      player_index = OF(i8, object, 0x24c);
    } else {
      player_index = OF(u8, object, 0x259);
    }
    OF(u16, object, 0x244) = 0;
    facing = OF(u16, g_unk00ab371c, player_index * 16);
    OF(u16, object, 0x5a) = facing;
    OF(u16, object, 0x58) = facing;
    OF(u16, object, 0x246) = facing;
    OF(u16, object, 0x248) = 0;
    NuVecSinCosScale(&OF(f32, object, 0x1464), 1.0f, facing);
    OF(f32, object, 0x10d8) = 1.0f;
    OF(f32, object, 0x10dc) = 0.0f;
    FUN_004017a3(object_, 0, 1);
    OF(u32, object, 0x130c) &= ~0x20000000u;
    OF(u32, object, 0x1410) &= 0xdfbfffff;
    OF(u8, object, 0x254) = 1;
    OF(u8, object, 0x15c1) = 0;
    OF(u8, object, 0x258) = 0;
    OF(u8, object, 0x15c0) = 0;
    FUN_005f9f20(object_);
    surface_y = FUN_00402892(object_);
    if (snap_to_surface != 0 &&
        (OF(u32, OF(char *, object, 0x54), 4) & 0x2000) == 0) {
      Unk_005f8e80((Unk5f8e80View *)object, 0);
    } else if ((f64)surface_y != 2000000.0) {
      OF(f32, object, 0x60) = surface_y;
      OF(nuvec_s, object, 0x80) = OF(nuvec_s, object, 0x5c);
      OF(nuvec_s, object, 0x98) = OF(nuvec_s, object, 0x5c);
      plr_lastpos = OF(nuvec_s, object, 0x80);
      OF(nuvec_s, object, 0x8c) = OF(nuvec_s, object, 0x80);
    }
    FUN_00401d43(object_);
    FUN_00402162(object_);
    PortalGameObject(object_, 1, 1, -1, ((WORLDINFO_s *)WORLD_)->scn140);
    if ((ResetBits & 2) != 0 || OF(u8, object, 0x257) != 0 ||
        restore_hitpoints != 0) {
      SetHitPoints(object_, GetMaxHitPoints(object_));
      OF(u8, object, 0x1322) = 4;
    }
    if ((ResetBits & 8) != 0) {
      player_index = OF(i8, object, 0x24c);
      if (g_unk00ab3661[player_index * 20 + 1] != 0) {
        OF(u8, object, 0x131c) = 1;
      }
      OF(u8, object, 0x1322) = g_unk00ab3661[player_index * 20];
    }
    FUN_00401fb4(object);
    OF(nuvec_s, object, 0x1b4) = OF(nuvec_s, object, 0x5c);
    OF(nuvec_s, object, 0x1608) = OF(nuvec_s, object, 0x5c);
    if ((OF(u32, OF(char *, object, 0x54), 4) & 0x2000) != 0) {
      OF(u8, object, 0x1325) =
          (u8)FUN_005a2640(object_, ((WORLDINFO_s *)WORLD_)->sock_sys,
                           ((WORLDINFO_s *)WORLD_)->level_idx);
      OF(f32, object, 0x1254) = FUN_00402702(object_, 0.0f);
    } else {
      OF(f32, object, 0x1254) = 0.0f;
    }
    if (OF(f32, object, 0x1254) > 0.0f) {
      OF(f32, object, 0x68) =
          FUN_0041d1e0(OF(u16, object, 0x58)) * OF(f32, object, 0x1254);
      OF(f32, object, 0x70) = FUN_0041d1e0(OF(u16, object, 0x58) + 0x4000) *
                              OF(f32, object, 0x1254);
    }
  } else {
    OF(f32, object, 0x1254) = 0.0f;
  }
  OF(u32, object, 0x1fc) &= 0xfffdfa83;
  OF(f32, object, 0x152c) = 1.0f;
  OF(u32, object, 0x1410) |= 0x800;
  OF(u32, object, 0x130c) |= 0x20000;
  OF(f32, object, 0x1544) = 0.0f;
  OF(f32, object, 0x1238) = 0.0f;
  OF(f32, object, 0x1220) = 1.0f;
  OF(u8, object, 0x257) = 0;
  OF(f32, object, 0x218) = 2000000.0f;
  OF(u8, object, 0x255) = 0;
  OF(u32, object, 0x1f8) |= 0x100;
  OF(u32, object, 0x1f8) ^= 0x100;
  OF(u32, object, 0x1418) &= 0xffffbfff;
  OF(i16, object, 0x15ce) = -1;
  OF(f32, object, 0x124c) = 0.0f;
  OF(f32, object, 0x1438) = 0.0f;
  OF(f32, object, 0x10f8) = -1.0f;
  OF(f32, object, 0x126c) = 0.0f;
  OF(f32, object, 0xb84) = 0.0f;
  OF(f32, object, 0x133c) = 0.0f;
  OF(f32, object, 0x1340) = 0.0f;
}

struct Unk428c70Bits {
  u32 lo : 14;
  u32 b14 : 1;
  u32 hi : 17;
};
struct Unk427de0Flags {
  u32 lo : 25;
  u32 b25 : 1;
  u32 hi : 6;
};
// GLOBAL: LEGOBATMAN 0x00936400
extern i16 g_unk00936400;
char *Unk_FindItemByIds(i32 id);
struct Unk427de0F1fc {
  u32 lo : 13;
  u32 b13 : 1;
  u32 hi : 18;
};
struct Unk427de0Path {
  u32 d[7];
};
// GLOBAL: LEGOBATMAN 0x00acb820
extern i32 CHARCOUNT;
// GLOBAL: LEGOBATMAN 0x00966620
extern i32 g_unk00966620;
void Shards_HandleLostObj(char *world, char *object);
i32 AddGameDebris(void *system, i32 type, void *position);
void FUN_00641ad0(char *object);
void FUN_0040149c(char *object, i32 a);
void FUN_005f52c0(GameObject_s *object, i32 current);
i32 FUN_005f9990(GameObject_s *object, i32 a);
void FUN_00401799(char *object);
void FUN_0040206d(char *object);
// Stand-in for 0x41e110 (lives in unk_0041d1c0.cpp): gives NewPlayerCharacter
// its register convention.
static __declspec(noinline) void InitCreatureModelFlags(char *object) {
  if ((OF(u32, OF(char *, OF(char *, object, 0x54), 0x24), 0x13c) & 0x8000) !=
      0) {
    OF(u32, object, 0x1f8) |= 0x20000;
  } else {
    OF(u32, object, 0x1f8) &= ~0x20000u;
  }
}

// STUB: LEGOBATMAN 0x00427de0
i32 NewPlayerCharacter(char *object, i32 id, i32 old_id, i32 unused) {
  nuvec_s velocity;
  Unk427de0Path path;
  u32 saved_locator;
  u32 saved_frame_state;
  u32 saved_ai_flag;
  u32 lean_enabled;
  i32 saved_flag;
  i32 lean;
  i32 context;
  i32 health;
  i32 hitpoints;
  u8 route;
  u8 next_route;
  i32 on_surface;
  i32 saved_frame;
  i32 saved_sprite;
  if (id == old_id || id < 0 || id >= CHARCOUNT ||
      OF(i16, OF(char *, apicharsys, 0x1c), id * 2) == -1) {
    return 0;
  }
  Shards_HandleLostObj(WORLD_, object);
  if (VehicleArea == 0) {
    AddGameDebris(((WORLDINFO_s *)WORLD_)->p138, g_unk00966620, object + 0x80);
  }
  context = OF(i8, object, 0x9db);
  lean = OF(i16, object, 0x1304);
  lean_enabled = OF(u32, OF(char *, object, 0x54), 4) & 0x2000;
  FUN_00641ad0(object);
  OF(i16, object, 0x15b0) = (i16)id;
  OF(char *, object, 0x50) =
      OF(char *, apicharsys, 0x18) +
      OF(i16, OF(char *, apicharsys, 0x1c), id * 2) * 0x6c;
  OF(char *, object, 0x54) = OF(char *, apicharsys, 0x20) + id * 0x48;
  velocity = OF(nuvec_s, object, 0x68);
  health = OF(i8, object, 0x15c7);
  hitpoints = OF(u8, object, 0x15c6);
  saved_flag = (OF(u32, object, 0x1fc) >> 13) & 1;
  saved_sprite = OF(i16, object, 0x15ce);
  OF(u32, object, 0x115c) = 0;
  OF(char *, object, 0x1144) = Unk_FindItemByIds(id);
  OF(Unk428c70Bits, object, 0x1414).b14 =
      OF(u32, OF(char *, OF(char *, object, 0x54), 0x24), 0x13c) >> 17;
  FUN_0040206d(object);
  saved_ai_flag = (OF(u32, object, 0x1410) >> 25) & 1;
  saved_locator = OF(u32, object, 0x143c);
  route = OF(u8, object, 0x3cc);
  saved_frame_state = OF(u32, object, 0x1428);
  path = OF(Unk427de0Path, object, 0x3e8);
  next_route = OF(u8, object, 0x3cd);
  saved_frame = OF(u32, object, 0x490);
  FUN_00401e88((GameObject_s *)object);
  FUN_0040149c(object, 1);
  FUN_005f3670((GameObject_s *)object, 1, 0, 1, 0, 0);
  FUN_005f52c0((GameObject_s *)object, 0);
  if (saved_sprite != -1) {
    OF(i16, object, 0x15ce) = (i16)saved_sprite;
  }
  OF(f32, object, 0x152c) = 1.0f;
  OF(Unk427de0Flags, object, 0x1410).b25 = saved_ai_flag;
  OF(u32, object, 0x143c) = saved_locator;
  OF(u32, object, 0x1428) = saved_frame_state;
  OF(u8, object, 0x3cc) = route;
  OF(Unk427de0Path, object, 0x3e8) = path;
  OF(u32, object, 0x490) = saved_frame;
  OF(u8, object, 0x3cd) = next_route;
  OF(u32, object, 0x1584) =
      OF(u32, OF(char *, OF(char *, object, 0x54), 0x24), 0x158);
  OF(u8, object, 0x1321) =
      OF(u8, OF(char *, OF(char *, object, 0x54), 0x24), 0x227);
  OF(u8, object, 0x1322) = 4;
  Player_ClearContext((GameObject_s *)object, 1);
  FUN_00402716((GameObject_s *)object);
  FUN_00401799(object);
  ResetAnimPacket(object + 8, -1);
  Player_ResetContexts((GameObject_s *)object);
  GetTopBot(object);
  GameObjectDimensions(object);
  OF(f32, object, 0x120c) = 2.0f;
  OF(f32, object, 0x1234) = TOGGLEHOLDTIME;
  OF(u32, object, 0x1410) |= 0x800;
  FUN_005f9f20((GameObject_s *)object);
  on_surface = Unk_005f8e80((Unk5f8e80View *)object, 1);
  FUN_00401d43((GameObject_s *)object);
  FUN_00402162((GameObject_s *)object);
  OF(f32, object, 0x13fc) = 0.0f;
  OF(f32, object, 0x1400) = 0.0f;
  OF(u32, object, 0x1410) &= 0xff7fffff;
  OF(Unk427de0F1fc, object, 0x1fc).b13 = saved_flag;
  OF(u8, object, 0x15c7) = (u8)health;
  OF(u8, object, 0x15c6) = (u8)hitpoints;
  ResetMiniAnimPacket(object + 0x9f8, -1);
  if (OF(char *, object, 0x114c) != NULL) {
    OF(u8, OF(char *, object, 0x114c), 0) = 0;
  }
  OF(f32, object, 0x11d8) =
      (OF(u32, object, 0x130c) & 0x80000) != 0 ? 1.0 : 0.0;
  OF(u8, object, 0x131d) = 0;
  if (on_surface == 0) {
    OF(f32, object, 0x6c) = velocity.y;
  } else {
    OF(f32, object, 0x11c0) = 0.2f;
  }
  if (context == 0x33 && FUN_005f9990((GameObject_s *)object, 0) != 0) {
    OF(f32, object, 0x68) = velocity.x;
    OF(f32, object, 0x70) = velocity.z;
  }
  if (OF(f32, object, 0x6c) == 0.0f) {
    OF(f32, object, 0x6c) = -0.1f;
  }
  if (lean_enabled != 0 &&
      (OF(u32, OF(char *, object, 0x54), 4) & 0x2000) != 0) {
    OF(u16, object, 0x1304) = (u16)lean;
  }
  OF(f32, object, 0x230) = OF(
      f32,
      OF(char *, OF(char *, apicharsys, 0x20) + OF(i16, object, 0x15b0) * 0x48,
         0x24),
      0xf8);
  OF(f32, object, 0x234) = OF(
      f32,
      OF(char *, OF(char *, apicharsys, 0x20) + OF(i16, object, 0x15b0) * 0x48,
         0x24),
      0xfc);
  OF(f32, object, 0x238) = OF(
      f32,
      OF(char *, OF(char *, apicharsys, 0x20) + OF(i16, object, 0x15b0) * 0x48,
         0x24),
      0x100);
  OF(f32, object, 0x23c) = OF(
      f32,
      OF(char *, OF(char *, apicharsys, 0x20) + OF(i16, object, 0x15b0) * 0x48,
         0x24),
      0x104);
  if (OF(i16, object, 0x15b0) == g_unk00936400) {
    FUN_00426d10(object);
  } else if ((OF(u8, OF(char *, OF(char *, object, 0x54), 0x24), 0x146) & 1) !=
             0) {
    FUN_00426c50(object);
  }
  InitCreatureModelFlags(object);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004283a0
void ResetAICreature(GameObject_s *object_, AISYS_s *system) {
  char *object = (char *)object_;
  char *creature;
  char *path_info;
  char *row;
  char *group;
  NUVEC offset;
  i32 angle;
  PLAYERITEMTYPE_s *item;
  if (object == NULL) {
    return;
  }
  FUN_0040235b(object_);
  FUN_004019b0(object_);
  OF(i16, object, 0x15ce) = -1;
  if (system == NULL) {
    return;
  }
  FUN_00401e88(object_);
  FUN_00402716(object_);
  Player_ClearContext(object_, 1);
  Player_ResetContexts(object_);
  OF(u8, object, 0x15c7) = OF(u8, object, 0x15c6) =
      OF(u8, OF(char *, OF(char *, object, 0x54), 0x24), 0x226);
  OF(u8, object, 0x1321) =
      OF(u8, OF(char *, OF(char *, object, 0x54), 0x24), 0x227);
  OF(u8, object, 0x1322) = 4;
  creature = OF(char *, system, 0x224) + OF(u8, object, 0x3c8) * 0xa8;
  FUN_005f3670(object_, 1, 1, 1, 0, 0);
  if (OF(i16, creature, 0x52) >= 0 && OF(i16, creature, 0x52) < 5) {
    {
      item = PlayerItemType_FindFromIx(
          OF(i16, OF(char *, OF(char *, object, 0x54), 0x24),
             0x1cc + OF(i16, creature, 0x52) * 2));
      if (item != NULL) {
        PlayerItems_AddItem(object_, item, NULL, 1, 1, 1, OF(f32, item, 0x40));
      }
    }
  }
  OF(u8, object, 0x344) = OF(u8, creature, 0x56);
  if ((OF(u8, creature, 0x4c) & 1) != 0) {
    OF(u32, object, 0x480) |= 0x80;
  } else {
    OF(u32, object, 0x480) &= ~0x80;
  }
  OF(u32, object, 0x480) &= ~0x40000;
  OF(f32, object, 0x230) = OF(f32, creature, 0x94);
  OF(f32, object, 0x234) = OF(f32, creature, 0x98);
  OF(f32, object, 0x238) = OF(f32, creature, 0x9c);
  OF(f32, object, 0x23c) = OF(f32, creature, 0xa0);
  offset.x = (f32)((OF(u8, object, 0x3d9) + 1) / 2) * OF(f32, creature, 0x5c);
  if ((OF(u8, object, 0x3d9) & 1) != 0) {
    offset.x = -offset.x;
  }
  offset.y = 0.0f;
  offset.z = -OF(f32, creature, 0x60) * (f32)OF(u8, object, 0x3da);
  if (OF(u32, object, 0x494) != 0 && OF(char *, object, 0x444) != NULL) {
    angle = OF(i32, OF(char *, object, 0x444), 0x1c);
    NuVecRotateY(&offset, &offset, angle);
    NuVecAdd(&OF(NUVEC, object, 0x5c), &offset,
             &OF(NUVEC, OF(char *, object, 0x444), 0x10));
    path_info = OF(char *, object, 0x444) + 0x20;
    OF(char *, object, 0x444) = NULL;
  } else {
    angle = OF(i32, creature, 0x2c);
    NuVecRotateY(&offset, &offset, angle);
    NuVecAdd(&OF(NUVEC, object, 0x5c), &offset, &OF(NUVEC, creature, 0x20));
    path_info = creature + 0x30;
  }
  OF(NUVEC, object, 0x80) = OF(NUVEC, object, 0x5c);
  OF(NUVEC, object, 0x98) = OF(NUVEC, object, 0x80);
  plr_lastpos = OF(NUVEC, object, 0x80);
  OF(NUVEC, object, 0x8c) = OF(NUVEC, object, 0x80);
  OF(NUVEC, object, 0x128c) = v000;
  OF(NUVEC, object, 0x68) = OF(NUVEC, object, 0x128c);
  FUN_005f9f20(object_);
  if (VehicleArea != 0 &&
      (OF(u32, OF(char *, OF(char *, object, 0x54), 0x24), 0x14c) & 0x6000) !=
          0) {
    Unk_005f8e80((struct Unk5f8e80View *)object, 1);
  } else {
    Unk_005f8e80((struct Unk5f8e80View *)object, 0);
  }
  OF(u16, object, 0x5a) = OF(u16, object, 0x58) = OF(u16, object, 0x246) =
      (u16)angle;
  NuVecSinCosScale(&OF(f32, object, 0x1464), 1.0f, (u16)angle);
  FUN_006a9670(object + 0x290, OF(void *, path_info, 0));
  AISysCharacterSetPathCnx(object + 0x290, &OF(NUVEC, object, 0x5c),
                           OF(void *, path_info, 4), OF(u8, path_info, 8));
  OF(u8, object, 0x257) = 0;
  AIScriptProcessorInit(((WORLDINFO_s *)WORLD_)->aiSys2bf8, object + 0x290,
                        object + 0x290, creature, creature + 0x10, 0, 1, 0, 0);
  OF(i16, object, 0x3b4) = -1;
  OF(u8, object, 0x3cc) = 0xff;
  OF(u8, object, 0x3cd) = 0;
  FUN_006b6c40(((WORLDINFO_s *)WORLD_)->aiSys2bf8, object, object + 0x290, 0xff,
               OF(i8, object, 0x24d));
  ResetAnimPacket(object + 8, OF(i16, object, 0x162c));
  SetAnimTimeRandom(OF(void *, object, 0x50), object + 8);
  OF(NUVEC, object, 0x394) = OF(NUVEC, object, 0x5c);
  OF(f32, object, 0x3a0) = 0.0f;
  OF(f32, object, 0x15d4) = 0.0f;
  OF(u32, object, 0x480) &= ~0x1000000;
  OF(u32, object, 0x418) = 0;
  OF(u8, object, 0x15ca) = 0;
  OF(u8, object, 0x15cb) = 0;
  PortalGameObject(object_, 1, 1, -1, ((WORLDINFO_s *)WORLD_)->scn140);
  OF(u32, object, 0x1fc) |= 0x1000;
  ++OF(u32, object, 0x494);
  OF(u8, object, 0x3ce) = 2;
  group = OF(char *, object, 0x3d4);
  if (group != NULL) {
    OF(u32, group, 0x4c) |= (u32)((u64)1 << OF(u8, object, 0x3d8));
    row = OF(char *, object, 0x3d4) + 0x54 + OF(u8, object, 0x3da) * 56;
    OF(u8, row, 0x31) |=
        (u8)((u64)1 << (OF(u8, object, 0x3d8) -
                        OF(u8, creature, 0x55) * OF(u8, object, 0x3da)));
    if (OF(u8, object, 0x3d9) == 0) {
      OF(NUVEC, row, 0x1c) = OF(NUVEC, object, 0x5c);
      OF(Unk4283a0PathInfo, row, 0) = OF(Unk4283a0PathInfo, object, 0x3e8);
      OF(u32, row, 0x28) = OF(u16, object, 0x246);
      OF(u32, row, 0x34) &= ~2u;
      OF(u32, row, 0x2c) = 0;
    }
  }
  OF(NUVEC, object, 0x1b4) = OF(NUVEC, object, 0x5c);
  OF(NUVEC, object, 0x1608) = OF(NUVEC, object, 0x5c);
  if ((OF(u8, object, 0x1580) & 0x10) != 0 &&
      OF(u32, OF(char *, OF(char *, object, 0x50), 0xc), 0x104) != 0) {
    OF(f32, object, 0x98c) = 1000000000.0f;
    OF(u8, object, 0x9db) = 0x17;
    OF(u16, object, 0x9d0) = 0x41;
    ResetAnimPacket(object + 8, 0x41);
  }
}

// FUNCTION: LEGOBATMAN 0x00428a60
void ResetAICreatures(AISYS_s *system) {
  AIObjView *object;
  AICreatureView *creature;
  i32 index;
  if (system == NULL || (((AISystemView *)system)->reset_flags & 1) != 0) {
    return;
  }
  ((AISystemView *)system)->reset_flags |= 1;
  object = (AIObjView *)Obj;
  for (index = 0; index < HIGHGAMEOBJECT; ++index, ++object) {
    if ((object->flags_1fc_word & 1) == 0 || !object->creature) {
      continue;
    }
    object->flags_1fc_word &= ~0x1000u;
    if (((AIWorldView *)WORLD_)->level_progress != NULL &&
        (((u64)1 << index) &
         ((AIWorldView *)WORLD_)->level_progress->disabled_ai_objects) != 0) {
      object->dead = 1;
    } else {
      creature = &((AISystemView *)system)->creatures[object->creature_index];
      object->respawn_count = 0;
      object->reset_mode = 0;
      AIScriptProcessorInit(((WORLDINFO_s *)WORLD_)->aiSys2bf8,
                            object->ai_packet, object->ai_packet, creature,
                            creature->script_name, (void *)"InActive", 1, NULL,
                            NULL);
      if (object->state != NULL && object->state->name != NULL &&
          NuStrICmp(object->state->name, "InActive") == 0) {
        creature->activation_type = 2;
      }
      if (creature->activation_type != 0) {
        continue;
      }
      if ((u8)Game_[1] >= creature->activation_difficulty) {
        if (creature->count > 1 && creature->start_stagger > 0.0f &&
            object->group_member_index != 0) {
          object->spawn_delay =
              (f32)object->group_member_index * creature->start_stagger;
          object->reset_mode = 1;
        } else {
          ResetAICreature((GameObject_s *)object, system);
        }
        continue;
      }
    }
    object->reset_mode = 4;
  }
}

struct Unk429060Mtx {
  f32 m[16];
};
struct Unk429060Out {
  u32 d[0x400];
};
struct Unk429060TerLayer {
  u32 flags;
  u32 pad4[6];
};
// GLOBAL: LEGOBATMAN 0x00936f60
extern CHEAT_s g_unk00936f60;
// GLOBAL: LEGOBATMAN 0x0096323c
extern i32 g_unk0096323c;
// GLOBAL: LEGOBATMAN 0x009c5980
extern i32 g_unk009c5980;
// GLOBAL: LEGOBATMAN 0x00a9476c
extern i32 drawcharactermodel_keepmergeaction;
// GLOBAL: LEGOBATMAN 0x0095ea64
extern void *g_unk0095ea64;
// GLOBAL: LEGOBATMAN 0x00961b30
extern i32 g_unk00961b30;
// GLOBAL: LEGOBATMAN 0x00964e54
extern i32 g_unk00964e54;
// GLOBAL: LEGOBATMAN 0x0096274c
extern Unk429060TerLayer g_unk0096274c[];
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 g_unk00a95fe0;
// GLOBAL: LEGOBATMAN 0x00ab093c
extern i32 Paused;
void EnableShadowMapRendering(i32 enable);
void ResetShadowMapRendering(void);
i32 NuSpecialDrawAt(void *special, void *matrix);
void NuRndrStartReflectionRender(i32 value);
void NuRndrEndReflectionRender(void);
void NuMtxPreScale(void *m, nuvec_s *s);
void FUN_004023fb(void);
f32 FUN_0040238d(void *object);
i32 FUN_0059b990(void *model, void *character_data, void *animation,
                 void *matrix, void *secondary, void *reflection, void *unused,
                 void *auxiliary, void *object, u32 flags, void *joints,
                 i32 joint_count, i32 paused, f32 frametime, void *output,
                 void *callback, void *debris);
void FUN_007328a0(void *position, f32 radius, i32 alpha, u16 pitch, u16 zero,
                  u16 roll);

// GLOBAL: LEGOBATMAN 0x009c5978
extern i32 addcreature_override_id_check;
// GLOBAL: LEGOBATMAN 0x009368f8
extern f32 default_mover_extra;
char *GamePad_Allocate(void);
void FUN_0040298c(char *object);
void FUN_005f1380(char *o);

// FUNCTION: LEGOBATMAN 0x00428c70
i32 InitCreature(char *object, i32 id, i32 parameter) {
  char *character;
  nuvec_s start;
  char **animations;
  char *pad;
  i32 animation;
  addcreature_override_id_check = 0;
  if (id < 0) {
    return 0;
  }
  if (id >= 0x148) {
    return 0;
  }
  if (OF(i16, OF(char *, apicharsys, 0x1c), id * 2) == -1) {
    return 0;
  }
  OF(char *, object, 0x54) = OF(char *, apicharsys, 0x20) + id * 0x48;
  OF(u32, object, 0x1584) =
      OF(u32, OF(char *, OF(char *, object, 0x54), 0x24), 0x158);
  OF(u32, object, 0x1f8) = 0;
  OF(i16, object, 0x15bc) = -1;
  memset(object + 0x8c8, 0, 0xa90);
  OF(i8, object, 0x24c) = -1;
  OF(i8, object, 0x9ef) = -1;
  start = *(nuvec_s *)Player_StartPos(object);
  OF(u32, object, 0x1f8) |= 2;
  if (parameter != 0) {
    OF(u32, object, 0x1f8) |= 0x4000;
  }
  if ((OF(u32, (char *)((WORLDINFO_s *)WORLD_)->current_level, 0x64) &
       0x40000) == 0) {
    OF(u32, object, 0x1f8) |= 0x40;
  }
  pad = GamePad_Allocate();
  OF(char *, object, 0x112c) = pad;
  OF(u8, pad, 0x25) = 1;
  OF(u8, object, 0x15c7) = OF(u8, object, 0x15c6) =
      OF(u8, OF(char *, OF(char *, object, 0x54), 0x24), 0x226);
  FUN_0040298c(object);
  FUN_0040228e(object, OF(char *, object, 0x54));
  OF(nuvec_s, object, 0x200) = v000;
  OF(u8, object, 0x1321) =
      OF(u8, OF(char *, OF(char *, object, 0x54), 0x24), 0x227);
  OF(u8, object, 0x1322) = 4;
  OF(i16, object, 0x15b0) = (i16)id;
  OF(char *, object, 0x50) =
      OF(char *, apicharsys, 0x18) +
      OF(i16, OF(char *, apicharsys, 0x1c), id * 2) * 0x6c;
  OF(char *, object, 0x1144) = Unk_FindItemByIds((i16)id);
  OF(u8, object, 0x3c8) = 0xff;
  FUN_00401799(object);
  OF(f32, object, 0x1540) = 0.5f;
  OF(nuvec_s, object, 0x8c) = start;
  OF(nuvec_s, object, 0x5c) = start;
  OF(nuvec_s, object, 0x98) = start;
  OF(nuvec_s, object, 0x80) = start;
  GetTopBot(object);
  GameObjectDimensions(object);
  FUN_004021bc(object, 1);
  OF(i16, object, 0x3e) = OF(u16, object, 0x162c);
  if (OF(char *, object, 0x50) != NULL) {
    animations = OF(char **, OF(char *, object, 0x50), 0xc);
    if (animations[OF(i16, object, 0x3e)] == NULL) {
      for (animation = 0; animation < 0x1a3; ++animation, ++animations) {
        if (*animations != NULL) {
          break;
        }
      }
      if (animation < 0x1a3) {
        OF(i16, object, 0x3e) = (i16)animation;
      }
    }
  }
  ResetAnimPacket(object + 8, OF(i16, object, 0x3e));
  FUN_004027b1(object, 2, OF(i16, object, 0x162c));
  FUN_0063e260(object + 0x5c, object + 0x530, ((WORLDINFO_s *)WORLD_)->rtl_set);
  OF(f32, object, 0x3b0) = OF(f32, object, 0x1dc) + default_mover_extra;
  GameObjectOrigin(object);
  OF(nuvec_s, object, 0x1b4) = OF(nuvec_s, object, 0x5c);
  OF(nuvec_s, object, 0x1608) = OF(nuvec_s, object, 0x5c);
  OF(Unk428c70Bits, object, 0x1414).b14 =
      OF(u32, OF(char *, OF(char *, object, 0x54), 0x24), 0x13c) >> 17;
  FUN_0040206d(object);
  if (OF(i16, object, 0x15b0) == g_unk00936400) {
    FUN_00426d10(object);
  } else if ((OF(u8, OF(char *, OF(char *, object, 0x54), 0x24), 0x146) & 1) !=
             0) {
    FUN_00426c50(object);
  }
  InitCreatureModelFlags(object);
  FUN_005f1380(object + 0xa20);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00429060
i32 GameDrawCharacterModel(char *model, void *animation, Unk429060Mtx *matrix,
                           Unk429060Mtx *secondary, Unk429060Mtx *reflection,
                           Unk429060Mtx *auxiliary, char *object, u32 flags,
                           void *character_data) {
  Unk429060Mtx special_matrix;
  Unk429060Mtx scaled_matrix;
  Unk429060Mtx scaled_reflection;
  Unk429060Out output_matrices;
  i32 drag_bomb;
  i32 complex_shadow;
  i32 result;
  i32 i;
  i32 alpha;
  f32 radius;
  u8 level_alpha;
  char *config;
  drag_bomb = 0;
  if (object != NULL &&
      (OF(u8, OF(char *, OF(char *, object, 0x54), 0x24), 0x144) & 8) != 0 &&
      Cheat_IsOn(&g_unk00936f60) && g_unk0096323c != -1 &&
      ((WORLDINFO_s *)WORLD_)->lev_objs[g_unk0096323c].active != 0) {
    ResetShadowMapRendering();
    special_matrix = *matrix;
    drag_bomb = 1;
    NuSpecialDrawAt(&((WORLDINFO_s *)WORLD_)->lev_objs[g_unk0096323c].special,
                    &special_matrix);
    if (reflection != NULL) {
      special_matrix = *reflection;
      NuRndrStartReflectionRender(1);
      NuSpecialDrawAt(&((WORLDINFO_s *)WORLD_)->lev_objs[g_unk0096323c].special,
                      &special_matrix);
      NuRndrEndReflectionRender();
    }
    nuvec_s half_scale;
    half_scale.x = half_scale.y = half_scale.z = 0.5f;
    scaled_matrix = *matrix;
    matrix = &scaled_matrix;
    NuMtxPreScale(matrix, &half_scale);
    if (reflection != NULL) {
      scaled_reflection = *reflection;
      reflection = &scaled_reflection;
      NuMtxPreScale(reflection, &half_scale);
    }
  }
  complex_shadow = 0;
  if (object != NULL && (OF(u32, OF(char *, object, 0x54), 4) & 0x10000) != 0) {
    OF(u8, OF(char *, model, 4), 0x1a0) = 0;
    if (reflection != NULL) {
      ConfigureComplexShadow((UnkShadowObj *)object);
      complex_shadow = 1;
    }
  } else {
    OF(u8, OF(char *, model, 4), 0x1a0) = 1;
  }
  drawcharactermodel_keepmergeaction = g_unk009c5980;
  g_unk0095ea64 = OF(void *, GCDataList, OF(i16, model, 0) * 0x240);
  if (character_data == NULL && object != NULL) {
    character_data = OF(void *, object, 0x54);
  }
  result = FUN_0059b990(
      model, character_data, animation, matrix, secondary, reflection, NULL,
      auxiliary, object, flags,
      object != NULL && g_unk00961b30 != 0 ? object + 0x1470 : NULL,
      object != NULL && g_unk00961b30 != 0 ? OF(u8, object, 0x15c5) : 0, Paused,
      g_unk00a95fe0, &output_matrices, (void *)FUN_004023fb,
      ((WORLDINFO_s *)WORLD_)->p138);
  if (result == 0) {
    if (object != NULL && auxiliary != NULL && OF(i32, object, 0x1164) == 0) {
      for (i = 0; i < 20; i++) {
        if (OF(void *, model, 0x14 + i * 4) != NULL) {
          auxiliary[i] = OF(Unk429060Mtx, object, 0xb8);
          OF(nuvec_s, &auxiliary[i], 0x30) = OF(nuvec_s, object, 0x80);
          auxiliary[i].m[13] =
              auxiliary[i].m[13] -
              (OF(f32, object, 0x1528) + OF(f32, object, 0x1524)) *
                  OF(f32, object, 0xa8) * 0.5;
        }
      }
    }
  } else if (object == NULL ||
             ((OF(u32, object, 0x1410) & 0x40000000) == 0 &&
              (OF(u32, OF(char *, object, 0x54), 4) & 0x10000) == 0)) {
    if (secondary != NULL && object != NULL) {
      level_alpha =
          OF(u8, (char *)((WORLDINFO_s *)WORLD_)->current_level, 0xa9);
      if (level_alpha > 0 && OF(f32, object, 0x1554) > 0.0f &&
          OF(f32, object, 0x1450) > 0.0f &&
          (OF(f32, object, 0x220) == -1.0f ||
           (g_unk0096274c[OF(i8, object, 0x24f)].flags & 1) == 0) &&
          g_unk00964e54 != 0) {
        config = OF(char *, OF(char *, object, 0x54), 0x24);
        if (OF(u8, config, 0x1da) < 0xff) {
          alpha = OF(u8, config, 0x1da);
        } else {
          alpha = level_alpha;
        }
        if (alpha > 0) {
          if (OF(f32, config, 0x120) < 99.0f) {
            radius = OF(f32, config, 0x120);
          } else {
            radius = OF(f32, OF(char *, object, 0x54), 0x30);
          }
          if (radius > 0.0f) {
            radius = FUN_0040238d(object) * radius;
            FUN_007328a0(&secondary->m[12], OF(f32, object, 0xa8) * radius,
                         (i32)(alpha * OF(f32, object, 0x1554) *
                               OF(f32, object, 0x1450)),
                         OF(u16, object, 0x159e), 0, OF(u16, object, 0x15a0));
          }
        }
      }
    }
  }
  if (complex_shadow != 0) {
    ConfigureComplexShadow(NULL);
  }
  if (drag_bomb != 0) {
    EnableShadowMapRendering(0);
  }
  return result;
}

struct Unk429ab0Bits {
  u32 lo : 11;
  u32 b11 : 1;
  u32 mid : 17;
  u32 b29 : 1;
  u32 hi : 2;
};
// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;
// GLOBAL: LEGOBATMAN 0x00969630
extern numtx_s g_unk00969630;
// GLOBAL: LEGOBATMAN 0x009364fc
extern u16 g_unk009364fc;
// GLOBAL: LEGOBATMAN 0x00aca580
extern i32 g_unk00aca580;
void FUN_005e1ed0(char *object, nuvec_s *out);
void FUN_005adeb0(char *object, nuvec_s *out);
void FUN_00606d60(char *object, nuvec_s *out);
void NuMtxSetScale(numtx_s *m, nuvec_s *s);
void NuMtxMulVU0(numtx_s *result, numtx_s *left, numtx_s *right);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
void NuMtxPreRotateX(numtx_s *m, i32 a);
void NuMtxPreRotateY(numtx_s *m, i32 a);
void FUN_00686340(numtx_s *m, i32 a);
void FUN_004021b2(char *object, numtx_s *m);
void FUN_006928c0(nuvec_s *out, nuvec_s *v, numtx_s *m);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
i32 MatrixReflection(void *matrix, i32 axis, f32 plane, f32 override_plane,
                     void *out);

// FUNCTION: LEGOBATMAN 0x00429ab0
i32 DrawGameObjectsProcess(void) {
  char *object;
  i32 index;
  nuvec_s position;
  nuvec_s scale;
  f32 drop_scale;
  numtx_s matrix;
  numtx_s orientation;
  numtx_s reflected;
  numtx_s shadow;
  nuvec_s displacement;
  f32 offset;
  i32 angle;
  object = (char *)Obj;
  for (index = 0; index < HIGHGAMEOBJECT; index++, object += 0x1648) {
    OF(u32, object, 0x1f8) |= 0x800;
    if ((OF(u32, object, 0x1fc) & 1) == 0 ||
        (OF(u32, object, 0x1fc) & 0x1000) == 0) {
      continue;
    }
    if (OF(u8, object, 0x15bf) != 0) {
      OF(u8, object, 0x15bf)--;
      continue;
    }
    OF(u32, object, 0x1310) &= ~0x20u;
    OF(Unk429ab0Bits, object, 0x130c).b29 = OF(u8, object, 0x258);
    OF(u8, object, 0x258) = 0;
    OF(u32, object, 0x1fc) &= ~0x200000u;
    if (OF(u8, object, 0x257) != 0 &&
        (OF(f32, object, 0x1544) > 0.0f || OF(f32, object, 0x1540) == 0.0f)) {
      continue;
    }
    if ((OF(u32, object, 0x130c) & 0x20) != 0 &&
        OF(u8, object, 0x9db) != 0x23 && OF(u8, object, 0x9db) != 0x24) {
      continue;
    }
    if (OF(u8, object, 0x9db) == 0xf && OF(u8, object, 0x9d9) == 1 &&
        OF(char *, object, 0x9bc) != NULL &&
        (OF(u8, OF(char *, object, 0x9bc), 0xae) & 4) == 0) {
      continue;
    }
    if (OF(u8, object, 0x9db) == 0x68 && OF(u8, object, 0x9d9) == 1) {
      continue;
    }
    if (OF(u8, object, 0x9db) == 0x3b) {
      continue;
    }
    if (OF(u8, object, 0x9db) == 0x39) {
      continue;
    }
    if (OF(u8, object, 0x9db) == 0x71 && (OF(u8, object, 0x9e4) & 1) != 0) {
      continue;
    }
    if (OF(u8, object, 0x9db) == 0x5b) {
      FUN_005e1ed0(object, &position);
    } else if (OF(u8, object, 0x9db) == 0x46 || OF(u8, object, 0x9db) == 0x6b ||
               OF(u8, object, 0x9db) == 0x6c) {
      FUN_005adeb0(object, &position);
    } else if (OF(u8, object, 0x9db) == 0x62) {
      FUN_00606d60(object, &position);
    } else {
      position = OF(nuvec_s, object, 0x5c);
    }
    if ((OF(u32, object, 0x1f8) & 0x100) != 0) {
      position.y = OF(f32, object, 0x1524) * OF(f32, object, 0xa8) + position.y;
    }
    NuVecAdd(&position, &position, &OF(nuvec_s, object, 0x13ac));
    OF(Unk429ab0Bits, object, 0x1414).b11 = OF(u8, object, 0x254);
    OF(u8, object, 0x254) = 1;
    scale.x = OF(f32, object, 0xa8);
    drop_scale = FUN_0040238d(object);
    scale.x = drop_scale * scale.x;
    scale.y = scale.z = scale.x;
    NuMtxSetScale(&matrix, &scale);
    switch (OF(u8, object, 0x15c2)) {
    case 0:
      NuMtxSetRotationYInline(&orientation.m00, 0x8000);
      if (OF(u16, object, 0x244) != 0) {
        NuMtxRotateXInline(&orientation.m00, OF(u16, object, 0x244));
      }
      angle = OF(u16, object, 0x246);
      if (angle != 0) {
        NuMtxRotateYInline(&orientation.m00, angle);
      }
      if (OF(u16, object, 0x248) != 0) {
        NuMtxRotateZInline(&orientation.m00, OF(u16, object, 0x248));
      }
      NuMtxMulVU0(&matrix, &matrix, &orientation);
      NuMtxTranslate(&matrix, &position);
      break;
    case 1:
      NuMtxSetRotationYInline(&orientation.m00,
                              OF(u16, object, 0x246) + 0x8000);
      if (OF(u16, object, 0x244) != 0) {
        NuMtxRotateXInline(&orientation.m00, OF(u16, object, 0x244));
      }
      if (OF(u16, object, 0x248) != 0) {
        NuMtxRotateZInline(&orientation.m00, OF(u16, object, 0x248));
      }
      NuMtxMulVU0(&matrix, &matrix, &orientation);
      NuMtxTranslate(&matrix, &position);
      break;
    case 3:
      NuMtxSetRotationYInline(&orientation.m00, 0x8000);
      if (OF(u16, object, 0x248) != 0) {
        NuMtxRotateZInline(&orientation.m00, OF(u16, object, 0x248));
      }
      if (OF(u16, object, 0x244) != 0) {
        NuMtxRotateXInline(&orientation.m00, OF(u16, object, 0x244));
      }
      angle = OF(u16, object, 0x246);
      if (angle != 0) {
        NuMtxRotateYInline(&orientation.m00, angle);
      }
      NuMtxMulVU0(&matrix, &matrix, &orientation);
      NuMtxTranslate(&matrix, &position);
      break;
    case 4:
      matrix = OF(numtx_s, object, 0x1098);
      NuMtxPreScale(&matrix, &scale);
      NuMtxPreRotateY(&matrix, 0x8000);
      NuMtxTranslate(&matrix, &position);
      break;
    case 5:
      matrix = OF(numtx_s, object, 0x1098);
      NuMtxPreScale(&matrix, &scale);
      NuMtxPreRotateY(&matrix, 0x8000);
      break;
    default:
      NuMtxSetRotationYInline(&orientation.m00,
                              OF(u16, object, 0x246) + 0x8000);
      if (OF(u16, object, 0x248) != 0) {
        NuMtxRotateZInline(&orientation.m00, OF(u16, object, 0x248));
      }
      if (OF(u16, object, 0x244) != 0) {
        NuMtxRotateXInline(&orientation.m00, OF(u16, object, 0x244));
      }
      NuMtxMulVU0(&matrix, &matrix, &orientation);
      NuMtxTranslate(&matrix, &position);
      break;
    }
    if (OF(i16, object, 0x1304) != 0) {
      FUN_00686340(&matrix, OF(i16, object, 0x1304));
    }
    if (OF(i16, object, 0x1306) != 0) {
      NuMtxPreRotateX(&matrix, OF(i16, object, 0x1306));
    }
    if (OF(i16, object, 0x1308) != 0) {
      NuMtxPreRotateY(&matrix, OF(i16, object, 0x1308));
    }
    FUN_004021b2(object, &matrix);
    if (OF(u8, object, 0x15c2) != 4 &&
        (OF(u8, object, 0x9db) == 0x23 || OF(u8, object, 0x9db) == 0x24)) {
      offset = OF(f32, OF(char *, object, 0x54), 0x3c) *
               OF(f32, OF(char *, object, 0x54), 0x30) * 7.5;
      if (OF(u8, object, 0x9db) == 0x23) {
        offset = (1.0f - drop_scale) * offset;
      } else {
        offset = -((1.0f - drop_scale) * offset);
      }
      FUN_006928c0(&displacement, &v001, &orientation);
      NuVecScale(&displacement, &displacement, offset);
      NuVecAdd((nuvec_s *)&matrix.m30, (nuvec_s *)&matrix.m30, &displacement);
    }
    OF(numtx_s, object, 0xb8) = matrix;
    if (scale.x == 0.0f && scale.y == 0.0f && scale.z == 0.0f) {
      OF(u8, object, 0x254) = 0;
      continue;
    }
    if (OF(i32, object, 0x1164) == 1 || OF(i32, object, 0x1164) == 2 ||
        (OF(u16, object, 0x15b0) == g_unk009364fc && g_unk00aca580 != 0)) {
      OF(u32, object, 0x1fc) |= 0x200000;
    }
    OF(u32, object, 0x1f8) ^= 0x800;
    OF(u32, object, 0x1410) &= ~0x200000u;
    OF(u8, object, 0x15c4) = 0;
    if (OF(u8, object, 0x15c3) != 0 && OF(f32, object, 0x1548) != 2000000.0 &&
        OF(f32, object, 0x1550) <
            (f32)OF(u8, (char *)((WORLDINFO_s *)WORLD_)->current_level, 0xdd)) {
      OF(u8, object, 0x15c4) = (u8)MatrixReflection(
          &matrix, OF(u8, object, 0x15c3), OF(f32, object, 0x1548),
          OF(f32, (char *)((WORLDINFO_s *)WORLD_)->current_level, 0xd0),
          &reflected);
      OF(numtx_s, object, 0x138) = reflected;
    }
    if (OF(u8, object, 0x257) == 0 && OF(f32, object, 0x21c) != 2000000.0 &&
        (OF(u32, object, 0x1f8) & 0x40) != 0 &&
        OF(i32, OF(char *, OF(char *, object, 0x54), 0x24), 0x174) == 0) {
      NuMtxCopyInline(&shadow.m00, &g_unk00969630.m00);
      NuMtxRotateYInline(&shadow.m00, OF(u16, object, 0x246) + 0x8000);
      if (OF(u16, object, 0x15a0) != 0) {
        NuMtxRotateZInline(&shadow.m00, OF(u16, object, 0x15a0));
      }
      if (OF(u16, object, 0x159e) != 0) {
        NuMtxRotateXInline(&shadow.m00, OF(u16, object, 0x159e));
      }
      shadow.m30 = OF(f32, object, 0x5c);
      OF(u32, object, 0x1410) |= 0x200000;
      shadow.m31 = OF(f32, object, 0x21c) + (f64)0.005f;
      shadow.m32 = OF(f32, object, 0x64);
      OF(numtx_s, object, 0xf8) = shadow;
    }
  }
  return 0;
}

// Player item holders (4 slots): draws each held item's object at its joint
// matrix, plus an optional reflection pass.
struct Unk42a440P24 {
  char pad0[0x148];
  u8 f148;
  char pad149[0x1ca - 0x149];
  i16 f1ca;
  char pad1cc[0x1ec - 0x1cc];
  i8 slots[4]; // 0x1ec
};
struct Unk42a440P54 {
  char pad0[4];
  u8 f4;
  char pad5[0x24 - 5];
  Unk42a440P24 *f24;
};
struct Unk42a440Obj {
  char pad0[0x50];
  char *f50;
  Unk42a440P54 *f54;
  char pad58[0x24c - 0x58];
  u8 f24c;
  char pad24d[0x9db - 0x24d];
  u8 f9db;
  char pad9dc[0x10e4 - 0x9dc];
  f32 f10e4[3];
  char pad10f0[0x1548 - 0x10f0];
  f32 f1548;
  char pad154c[0x15b0 - 0x154c];
  u16 f15b0;
  char pad15b2[0x15c3 - 0x15b2];
  u8 f15c3;
};
struct Unk42a440Mtx {
  f32 m[16];
};
struct Unk42a440World {
  char pad0[0x12c];
  struct {
    char pad[0xd0];
    f32 fd0;
  } *f12c;
  char pad130[0x2b04 - 0x130];
  char *f2b04;
};
// GLOBAL: LEGOBATMAN 0x00960894
extern Unk42a440World *g_unk42a440_world;
// GLOBAL: LEGOBATMAN 0x009363cc
extern u16 g_unk009363cc;
// GLOBAL: LEGOBATMAN 0x009370c0
extern CHEAT_s g_unk009370c0;
void *PlayerItems_GetMidIfSet(void *player);
i32 LevelObject_GetReflection(i32 index);
i32 Draw3DObjectMtx(void *world, i32 object_index, void *matrix);
i32 FUN_00402973(void *obj);
// Stand-in for 0x424630 (lives in unk_0041d1c0.cpp): gives FUN_0042a440 its
// register convention.
static __declspec(noinline) void FUN_00424630(i32 *out, i32 a, i32 b, i32 c,
                                              char *obj, i32 d, i32 *out2) {
  if (a == 0 && b == 0 && c == 0 && d == 0)
    return;
  *out2 = 0xc;
  *out = 0xc;
  i32 v;
  if (a != 0) {
    if (*(u8 *)(obj + 0x257) != 0)
      return;
    out[1] = 0x5a;
    v = 0x5b;
  } else if (b != 0) {
    if (*(u8 *)(obj + 0x257) != 0)
      return;
    out[1] = 0x5c;
    v = 0x5d;
  } else if (c != 0) {
    if (*(u8 *)(obj + 0x257) != 0)
      return;
    out[1] = 0x5e;
    v = 0x5f;
  } else {
    if (d == 0 || *(u8 *)(obj + 0x257) != 0)
      return;
    out[1] = 0x60;
    v = 0x61;
  }
  out[2] = v;
  if (*(u32 *)(obj + 0x130c) & 0x200000)
    out[3] = v;
}

// STUB: LEGOBATMAN 0x0042a440
void FUN_0042a440(Unk42a440Obj *o, i32 draw_reflection, f32 scale) {
  i32 ids[4] = {-1, -1, -1, -1};
  i32 main_id = -1;
  i32 refl[4] = {-1, -1, -1, -1};
  void *spec[4] = {0, 0, 0, 0};
  void *mid;
  i32 slot;
  if (g_unk00962144 != 0) {
    return;
  }
  mid = PlayerItems_GetMidIfSet(o);
  if (scale > 0.0f && !(o->f54->f24->f148 & 2))
    for (slot = 0; slot < 4; slot++) {
      Unk42a440P24 *p24 = o->f54->f24;
      i32 idx = p24->slots[slot];
      i32 count;
      i32 i;
      if (idx == -1 || *(i32 *)(o->f50 + idx * 4 + 0x14) == 0) {
        continue;
      }
      {
        i32 flag_a = 0;
        i32 flag_b = 0;
        i32 flag_c = 0;
        i32 flag_d = 0;
        if (mid == 0) {
          ids[0] = p24->f1ca;
        }
        if (ids[0] != -1) {
          if (ids[0] == 0x5a || ids[0] == 0x5c || ids[0] == 0x5e ||
              ids[0] == 0x60) {
            bool plain = true;
            if (o->f24c != 0xff) {
              if (Cheat_IsOn(&g_unk009370c0)) {
                flag_a = 1;
                plain = false;
              } else if (o->f24c != 0xff && FUN_00402973(o) != 0) {
                flag_d = 1;
                plain = false;
              }
            }
            if (plain) {
              if (ids[0] == 0x5a) {
                flag_a = 1;
              } else if (ids[0] == 0x5c) {
                flag_b = 1;
              } else if (ids[0] == 0x5e) {
                flag_c = 1;
              } else {
                flag_d = 1;
              }
            }
            FUN_00424630(ids, flag_a, flag_b, flag_c, (char *)o, flag_d,
                         &main_id);
          }
        } else if (o->f15b0 == g_unk009363cc) {
          ids[0] = 9;
        } else if (o->f9db == 0x56) {
          ids[0] = 0xdb;
        } else if (o->f54->f4 & 0x80) {
          ids[0] = 9;
        }
        count = 0;
        for (i = 0; i < 4; i++) {
          if (ids[i] != -1) {
            if (i != 3) {
              count++;
            }
            refl[i] = LevelObject_GetReflection(ids[i]);
          } else if (spec[i] != 0 && i != 3) {
            count++;
          }
        }
        if (count > 0) {
          Unk42a440Mtx *src = (Unk42a440Mtx *)((char *)o + idx * 0x40 + 0xb98);
          Unk42a440Mtx mtx1;
          Unk42a440Mtx mtx2;
          Unk42a440Mtx mtx3;
          nuvec_s v3;
          v3.x = scale;
          v3.y = scale;
          v3.z = scale;
          mtx1 = *src;
          if (main_id != -1) {
            nuvec_s v2;
            f32 s2 = scale + scale;
            mtx2 = *src;
            if (1.0f < s2) {
              s2 = 1.0f;
            }
            v2.x = s2;
            v2.y = s2;
            v2.z = s2;
            NuMtxPreScale(&mtx2, &v2);
          }
          NuMtxPreScale(&mtx1, &v3);
          for (i = 0; i < 4; i++) {
            if (ids[i] != -1) {
              Unk42a440Mtx *m;
              if (i == 3) {
                mtx1.m[12] = o->f10e4[0] + mtx1.m[12];
                mtx1.m[13] = o->f10e4[1] + mtx1.m[13];
                mtx1.m[14] = o->f10e4[2] + mtx1.m[14];
              }
              m = (ids[i] == main_id) ? &mtx2 : &mtx1;
              Draw3DObjectMtx(0, ids[i], m);
              if (draw_reflection != 0) {
                i32 r = refl[i];
                if (r == -1 ||
                    *(u8 *)(g_unk42a440_world->f2b04 + r * 16 + 0xe) == 0) {
                  r = ids[i];
                }
                if (MatrixReflection(m, o->f15c3, o->f1548,
                                     g_unk42a440_world->f12c->fd0,
                                     &mtx3) != 0) {
                  NuRndrStartReflectionRender(0);
                  Draw3DObjectMtx(0, r, &mtx3);
                  NuRndrEndReflectionRender();
                }
              }
            } else if (spec[i] != 0) {
              if (i == 3) {
                mtx1.m[12] = o->f10e4[0] + mtx1.m[12];
                mtx1.m[13] = o->f10e4[1] + mtx1.m[13];
                mtx1.m[14] = o->f10e4[2] + mtx1.m[14];
              }
              NuSpecialDrawAt(spec[i], &mtx1);
            }
          }
        }
      }
    }
}

struct Unk42a990Obj {
  char pad0[0x50];
  char *f50;
  char pad54[0x1548 - 0x54];
  f32 f1548;
  char pad154c[0x15c3 - 0x154c];
  u8 f15c3;
  u8 f15c4;
};
struct Unk42a990CharSys {
  char pad0[0x18];
  char *f18;
  u16 *f1c;
};
struct Unk42a990WorldPlayer {
  char padd[0xd0];
  f32 fd0;
};
struct Unk42a990World {
  char pad0[0x12c];
  Unk42a990WorldPlayer *f12c;
};
struct Unk42a990Mtx {
  f32 m[16];
};

extern Unk42a990World *WORLD;
i32 MatrixReflection(void *matrix, i32 axis, f32 plane, f32 override_plane,
                     void *out);
void FUN_00401c58(void *a, i32 b, void *c, i32 d, void *e, i32 f, i32 g, i32 h,
                  i32 i);

// FUNCTION: LEGOBATMAN 0x0042a990
static void FUN_0042a990(i32 locator, Unk42a990Mtx *override_matrix,
                         Unk42a990Obj *obj, i32 ci, Unk42a990Mtx *joints,
                         i32 a4, i32 reflect, i32 a6, i32 a7) {
  i16 model_index;
  char *model;
  Unk42a990Mtx matrix;
  Unk42a990Mtx reflected;
  Unk42a990Mtx *reflection;
  if (override_matrix == 0 &&
      (locator == -1 || *(i32 *)(obj->f50 + locator * 4 + 0x14) == 0)) {
    return;
  }
  model_index = ((Unk42a990CharSys *)apicharsys)->f1c[ci];
  if (model_index == -1) {
    return;
  }
  model = ((Unk42a990CharSys *)apicharsys)->f18 + model_index * 0x6c;
  if (override_matrix != 0) {
    matrix = *override_matrix;
  } else {
    matrix = joints[locator];
  }
  if (reflect != 0 && obj->f15c4 != 0 && obj->f1548 != 2000000.0 &&
      MatrixReflection(&matrix, obj->f15c3, obj->f1548, WORLD->f12c->fd0,
                       &reflected) != 0) {
    reflection = &reflected;
  } else {
    reflection = 0;
  }
  FUN_00401c58(model, a6, &matrix, 0, reflection, a4, 0, a7, 0);
}

// FUNCTION: LEGOBATMAN 0x0042aaf0
void FUN_0042aaf0(Unk42a990Obj *obj, i32 a2, i32 locator, Unk42a990Mtx *a4,
                  i32 a5, Unk42a990Mtx *mtx, i32 a7, i32 a8) {
  FUN_0042a990(locator, mtx, obj, a2, a4, a5, a7, a8, -1);
}

struct Unk42ab30Packet {
  u32 w[0x12];
};
struct MINIANIMPACKET_s;
struct ANIMPACKET_s;
struct Unk59b640Info;
void AnimPacket_MiniToFull(MINIANIMPACKET_s *mini_packet, ANIMPACKET_s *packet);
extern "C" i32 CurrentAnim(void *packet);
i32 Unk59b640(Unk59b640Info *info, i32 a, i32 b);
// GLOBAL: LEGOBATMAN 0x009363d4
extern i16 g_unk009363d4;
// GLOBAL: LEGOBATMAN 0x00936438
extern u16 g_unk00936438;
// GLOBAL: LEGOBATMAN 0x0093643c
extern i16 g_unk0093643c;
// GLOBAL: LEGOBATMAN 0x00936404
extern i16 g_unk00936404;

// FUNCTION: LEGOBATMAN 0x0042ab30
void FUN_0042ab30(Unk42a990Obj *obj, Unk42a990Mtx *joints, i32 a3) {
  Unk42ab30Packet packet;
  Unk42a990Mtx *override_matrix = 0;
  i32 a4 = 0;
  i32 locator = OF(i8, OF(char *, OF(char *, obj, 0x54), 0x24), 0x221);
  i32 ci;
  WorldInfo_CurrentlyActive();
  char *held = OF(char *, obj, 0x1144);
  if (held != 0 && (OF(u8, held, 0x14) & 2)) {
    if (OF(i32, obj, 0x1158) != 0 && OF(u8, obj, 0x9db) == 0x3b)
      return;
    ci = g_unk009363d4;
    AnimPacket_MiniToFull((MINIANIMPACKET_s *)((char *)obj + 0x9f8),
                          (ANIMPACKET_s *)&packet);
    a4 = OF(i32, obj, 0x134c);
  } else if (OF(u16, obj, 0x15b0) == g_unk00936438) {
    ci = g_unk0093643c;
    AnimPacket_MiniToFull((MINIANIMPACKET_s *)((char *)obj + 0x9f8),
                          (ANIMPACKET_s *)&packet);
  } else if ((OF(u32, OF(char *, OF(char *, obj, 0x54), 0x24), 0x148) &
              0x200) &&
             !(OF(u32, obj, 0x1418) & 0x400000) &&
             Unk59b640((Unk59b640Info *)((char *)obj + 8), OF(i16, obj, 0x15b0),
                       g_unk00936404)) {
    ci = g_unk00936404;
    packet = OF(Unk42ab30Packet, obj, 8);
    if (locator == -1 || OF(i32, obj->f50 + locator * 4, 0x14) == 0)
      override_matrix = (Unk42a990Mtx *)((char *)obj + 0xb8);
  } else {
    return;
  }
  if (ci == -1)
    return;
  i32 anim = CurrentAnim((char *)obj + 8);
  if (anim == -1)
    return;
  if (OF(u32 **, obj->f50, 8)[anim] != 0 &&
      (OF(u32 **, obj->f50, 8)[anim][1] & 0x2000000))
    return;
  FUN_0042a990(locator, override_matrix, obj, ci, joints, a4, obj->f15c4,
               (i32)&packet, -1);
}

typedef void (*PostAnimateFn)(char *);
struct Unk42cbd0Locators {
  u32 unknown_0 : 5;
  u32 locators_updated : 1;
};

// GLOBAL: LEGOBATMAN 0x00a94770
extern i32 drawcharactermodel_locatorsupdated;
// GLOBAL: LEGOBATMAN 0x00ab093c
extern i32 Paused;
// GLOBAL: LEGOBATMAN 0x00964bc4
extern f32 ForceGlowTime;
void EnableShadowMapRendering(i32 enable);
void ResetShadowMapRendering(void);
i32 SetUnk0095e230(i32 value);
u8 FUN_00401c58(void *model, void *anim, void *matrix, void *secondary,
                void *tertiary, void *locators, void *object, u32 mask,
                i32 extra);
void FUN_00401bae(void *position, f32 radius, i32 model, f32 alpha,
                  void *object);
void FUN_00641da0(void *object);
void FUN_0042ad10(void *object);

// FUNCTION: LEGOBATMAN 0x0042cbd0
extern "C" void DrawGameObjectsDraw(i32 pass) {
  char *object;
  i32 index;
  u8 drawn;
  void *model;
  PostAnimateFn post_animate;
  EnableShadowMapRendering(0);
  SetUnk0095e230(0);
  object = (char *)Obj;
  for (index = 0; index < HIGHGAMEOBJECT; index++, object += 0x1648) {
    if ((OF(u32, object, 0x1f8) & 0x800) != 0) {
      if (OF(char *, object, 0x1158) != 0 && OF(u8, object, 0x9db) == 0x3b) {
        OF(u8, object, 0x254) = OF(u8, OF(char *, object, 0x1158), 0x254);
      }
      continue;
    }
    model = OF(void *, object, 0x50);
    drawn = FUN_00401c58(
        model, object + 8, object + 0xb8,
        (OF(u32, object, 0x1410) & 0x200000) != 0 ? object + 0xf8 : 0,
        OF(u8, object, 0x15c4) != 0 ? object + 0x138 : 0, object + 0xb98,
        object, OF(u32, object, 0x1584), 0);
    OF(u8, object, 0x254) = drawn;
    ((Unk42cbd0Locators *)(object + 0x1310))->locators_updated =
        drawcharactermodel_locatorsupdated;
    if (drawn != 0) {
      FUN_0042ad10(object);
    } else if (((OF(u32, object, 0x130c) & 0x400) != 0 ||
                OF(u8, object, 0x9db) == 8) &&
               OF(f32, object, 0xb6c) > 0.0f && OF(f32, object, 0xb78) > 0.0f &&
               ((WORLDINFO_s *)WORLD_)
                       ->lev_objs[OF(i16, object, 0xb80)]
                       .active != 0 &&
               (OF(u32, OF(char *, OF(char *, object, 0x54), 0x24), 0x13c) &
                0x400) == 0) {
      FUN_00401bae(object + 0xb58, OF(f32, object, 0xb78),
                   OF(i16, object, 0xb80),
                   OF(f32, object, 0xb6c) / ForceGlowTime, object);
    }
    if (OF(u32, object, 0x15f0) != 0) {
      FUN_00641da0(object);
    }
    OF(u8, object, 0x258) = 1;
    if (OF(u8, object, 0x254) != 0) {
      OF(u32, object, 0x1410) |= 0x400000;
    }
    if (Paused == 0 &&
        (post_animate = OF(PostAnimateFn, OF(char *, object, 0x54), 0x20)) !=
            0) {
      post_animate(object);
    }
  }
  ResetShadowMapRendering();
  SetUnk0095e230(1);
}
