// batman/unk_004d5280.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include <stddef.h>
struct WORLDINFO_s;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
// FUNCTION: LEGOBATMAN 0x004d5280
int Unk_004d5280(void) {
  WorldInfo_CurrentlyActive();
  return 0;
}

struct nuvec_s {
  f32 x, y, z;
};
struct GameObject_s;
struct DragWorld {
  char pad0[0x130];
  char *area;
};
extern DragWorld *WORLD;
extern f32 FRAMETIME;
extern char *AREA_9ca8e8, *AREA_9ca928, *AREA_9ca900, *AREA_9ca938;
void DropInOutCode(GameObject_s *o);
void ApplyGravity(GameObject_s *o, void *a, f32 b, f32 c, void *d);
i32 KillGameObject(void *obj, i32 a, i32 b);
void Unk_00401438(GameObject_s *o);
f32 Unk_0065c5b0(char *obj);
f32 SeekValF(f32 current, f32 target, f32 rate);
char *FUN_005de890(WORLDINFO_s *w, nuvec_s *pos, f32 r, i32 flags);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// FUNCTION: LEGOBATMAN 0x004d87c0
void Move_DRAGBOMB(GameObject_s *object) {
  char *o = (char *)object;
  WORLDINFO_s *wi = WorldInfo_CurrentlyActive();
  DropInOutCode(object);
  if (*(u32 *)(o + 0x130c) & 0x20) {
    return;
  }
  if (WORLD->area == AREA_9ca8e8 || WORLD->area == AREA_9ca928 ||
      WORLD->area == AREA_9ca900 ||
      (WORLD->area == AREA_9ca938 && *(u8 *)(o + 0x9db) == 0xff)) {
    f32 a;
    f32 b;
    a = (*(f32 *)(o + 0x188) - *(f32 *)(o + 0x17c)) * Unk_0065c5b0(o) +
        *(f32 *)(o + 0x17c);
    a = *(f32 *)(o + 0x968) + a;
    if (WORLD->area != AREA_9ca938) {
      b = *(f32 *)(o + 0x220);
    } else {
      b = 0.5f;
    }
    if (b < 200.0) {
      *(f32 *)(o + 0x1444) = (b - a) * 3.0;
    }
    *(f32 *)(o + 0x6c) =
        SeekValF(*(f32 *)(o + 0x6c), *(f32 *)(o + 0x1444), 10.0f);
  } else {
    ApplyGravity(object, 0, 0.0f, 0.0f, 0);
  }
  if (!(*(u32 *)(o + 0x1414) & 0x1000)) {
    char *p = FUN_005de890(wi, (nuvec_s *)(o + 0x5c), 5.99f, 0);
    if (p && (*(u32 *)(p + 0xa4) & 0x4000000)) {
      nuvec_s d;
      nuvec_s t;
      t = *(nuvec_s *)(p + 0x58);
      NuVecSub(&d, &t, (nuvec_s *)(o + 0x5c));
      NuVecNorm(&d, &d);
      NuVecScale(&d, &d, 50.0f);
      *(f32 *)(o + 0x68) =
          SeekValF(*(f32 *)(o + 0x68), d.x,
                   *(f32 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0xd8));
      *(f32 *)(o + 0x70) =
          SeekValF(*(f32 *)(o + 0x70), d.z,
                   *(f32 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0xd8));
      if (NuVecDistSqr(&t, (nuvec_s *)(o + 0x80), 0) < 0.5f) {
        KillGameObject(object, 2, 0);
      }
    }
  }
  if (*(i16 *)(o + 0x24a) != -1 && *(u8 *)(o + 0x9db) != 0xff) {
    KillGameObject(object, 2, 0);
  }
  if (WORLD && WORLD->area && (*(u8 *)(WORLD->area + 0x7c) & 4)) {
    Unk_00401438(object);
  }
  if (*(u8 *)(o + 0x9db) == 0x34) {
    f32 timer = *(f32 *)(o + 0x98c) + FRAMETIME;
    *(f32 *)(o + 0x98c) = timer;
    if (timer > 10.0f) {
      KillGameObject(object, 2, 1);
    }
  }
}

struct PlayerPad {
  u32 pad0;
  u32 lo;
  u32 hi;
};
// GLOBAL: LEGOBATMAN 0x0095f728
extern u32 g_unk0095f728;
// GLOBAL: LEGOBATMAN 0x0095f72c
extern u32 g_unk0095f72c;
// GLOBAL: LEGOBATMAN 0x0095f730
extern u32 g_unk0095f730;
// GLOBAL: LEGOBATMAN 0x0095f734
extern u32 g_unk0095f734;
// GLOBAL: LEGOBATMAN 0x00936454
extern u16 g_unk00936454;
// GLOBAL: LEGOBATMAN 0x00aca578
extern i32 BonusArea;
// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 g_unk00aca574;
// GLOBAL: LEGOBATMAN 0x0094345c
extern f32 g_unk0094345c;
// GLOBAL: LEGOBATMAN 0x009ca828
extern char *g_unk009ca828;
// GLOBAL: LEGOBATMAN 0x009364dc
extern u16 g_unk009364dc;
// GLOBAL: LEGOBATMAN 0x009364e0
extern u16 g_unk009364e0;
// GLOBAL: LEGOBATMAN 0x009c5a00
extern i32 g_unk009c5a00;
// GLOBAL: LEGOBATMAN 0x00ac74f0
extern i32 g_unk00ac74f0;
// GLOBAL: LEGOBATMAN 0x009ca7b4
extern char *g_unk009ca7b4;
// GLOBAL: LEGOBATMAN 0x009ca7b8
extern char *g_unk009ca7b8;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern char *Player[8];
// GLOBAL: LEGOBATMAN 0x00936438
extern u16 g_unk00936438;
// GLOBAL: LEGOBATMAN 0x009372e0
extern char g_unk009372e0[];
// GLOBAL: LEGOBATMAN 0x00962144
extern i32 g_unk00962144;
// GLOBAL: LEGOBATMAN 0x00936440
extern u16 g_unk00936440;
// GLOBAL: LEGOBATMAN 0x00936434
extern u16 g_unk00936434;
// GLOBAL: LEGOBATMAN 0x00961c20
extern i32 g_unk00961c20;
// GLOBAL: LEGOBATMAN 0x009364f8
extern u16 g_unk009364f8;
// GLOBAL: LEGOBATMAN 0x00960574
extern i32 g_unk00960574;
// GLOBAL: LEGOBATMAN 0x00960528
extern i32 g_unk00960528;

i32 Techno_FindOperator(void *object, PlayerPad **pad, GameObject_s **out);
void KeepWeaponOut(GameObject_s *o);
void FUN_0042de40(GameObject_s *o);
void FUN_00637200(GameObject_s *o);
void FUN_004ccc30(void);
void FUN_004cdfd0(GameObject_s *o);
void FUN_004cffa0(GameObject_s *o, i32 a, f32 b, f32 c, i32 d);
void FUN_004c11f0(GameObject_s *o, i32 a);
void NewTerrPlatformsOff(void);
f32 GameShadow(GameObject_s *o, nuvec_s *pos, f32 h, i32 mask);
i32 ShadowInfo(void);
void FUN_00663fb0(void *w, GameObject_s *o);
void FUN_004f2340(void *w, GameObject_s *o);
void FUN_004be910(GameObject_s *o);
void FUN_0065cc60(GameObject_s *o);
i32 SuperCarry_Carrying(GameObject_s *o);
void FUN_00645660(GameObject_s *o, i32 a);
void FUN_005f9b90(GameObject_s *o);
void FUN_00631960(GameObject_s *o);
void FUN_005e4500(GameObject_s *o);
void FUN_005e1490(void *w, GameObject_s *o);
void FUN_005e25e0(GameObject_s *o);
void FUN_005e3850(GameObject_s *o);
void FUN_0064b630(GameObject_s *o, u32 a);
void ForcePushCode(GameObject_s *o, i32 a, i32 b);
void FUN_004c8de0(GameObject_s *o);
void FUN_004c9e70(GameObject_s *o);
void FUN_005e5850(GameObject_s *o, void *w);
void FUN_004bf320(GameObject_s *o);
void FUN_004317e0(GameObject_s *o, f32 dt);
i32 FUN_0065a100(GameObject_s *o, PlayerPad *pad);
void FUN_0065a600(GameObject_s *o, i32 a);
void FUN_005d0160(GameObject_s *o);
void TakeOverCode(GameObject_s *o, i32 a);
void FUN_0062fd70(GameObject_s *o);
void FUN_00630910(GameObject_s *o, u32 a, u32 b, i32 c, f32 d);
void FUN_005d0400(GameObject_s *o);
void FUN_005fd990(GameObject_s *o, u32 a, u32 b);
void FUN_005d0dd0(GameObject_s *o, u32 a, u32 b, i32 c, u32 d, u32 e, i32 f);
void GizPanel_MoveCode(void *w, GameObject_s *o, u32 a);
void FUN_005ac180(GameObject_s *o);
void FUN_004fb2d0(GameObject_s *o);
void FUN_00645f20(void *w, GameObject_s *o);
void FUN_00665380(GameObject_s *o);
void FUN_005de070(void *w, GameObject_s *o);
void WeaponOutCode(GameObject_s *o);
void FUN_00639dd0(GameObject_s *o);
void FUN_0063a110(GameObject_s *o);
void FUN_0063a690(GameObject_s *o);
void FUN_0062b9a0(void *w, GameObject_s *o);
void FUN_006073a0(GameObject_s *o, i32 a);
void FUN_005f56d0(GameObject_s *o, u32 a, u32 b, i32 c);
void HatTimerUpdate(GameObject_s *o);
void FUN_005a8400(void *w, GameObject_s *o);
void BuildIt_MoveCode(GameObject_s *o);
void FUN_0063ca10(GameObject_s *o);
void FUN_00676fc0(GameObject_s *o, u32 a);
void Lever_MoveCode(void *w, GameObject_s *o);
i32 Cheat_IsOn(void *cheat);
void FUN_005d6d10(void *w, GameObject_s *o);
void FUN_004f37e0(void *w, GameObject_s *o);
void FUN_00500590(void *w, GameObject_s *o, u32 a, f32 b);
void FUN_0066d190(GameObject_s *o, u32 a);
u64 PlayerItems_GetAllCarriedItemFlags(GameObject_s *o);
void FUN_004c1c60(GameObject_s *o, u32 a, u32 b, i32 c, i32 d);
void FUN_004c2340(GameObject_s *o, u32 a, u32 b, i32 c, i32 d, f32 e);
void FUN_004d5af0(GameObject_s *o, u32 a, u32 b);
void FUN_0040ca00(void *w, GameObject_s *o);
i32 PlayerItems_GetSlotValue(GameObject_s *o, i32 fallback);
struct BoltTypeKw_s;
BoltTypeKw_s *BoltType_FindByID(i32 id, void *world);
i32 FUN_004d9330(GameObject_s *o, u32 a, i32 b, i32 c, i32 d, i32 e);
void FUN_0040fc20(GameObject_s *o);
void FUN_004cc4b0(GameObject_s *o, u32 a, i32 b);
void FUN_004cb910(void);
void FUN_004ccb30(void);
void FUN_004bfd50(void);
void FUN_004bfa00(void);
void ElectricShock_MoveCode(GameObject_s *o, u32 a, u32 b);
void FUN_004b6540(GameObject_s *o, u32 a);
void FUN_0042f4e0(GameObject_s *o, u32 a, u32 b);
void FUN_004ca4a0(GameObject_s *o, i32 a);
void FUN_00675b60(GameObject_s *o, i32 a, i32 b, i32 c);
void HeadMovement(GameObject_s *o);
void CloakMovement(GameObject_s *o);
void HairMovement(GameObject_s *o);

// STUB: LEGOBATMAN 0x004dabe0
void FUN_004dabe0(GameObject_s *object) {
  char *c = (char *)object;
  PlayerPad *pad = *(PlayerPad **)(c + 0x112c);
  GameObject_s *op;
  u32 pa;
  u32 pb;
  u32 pa_2c;
  u32 pb_28;
  u32 pa_28;
  u32 pa_30;
  u32 pb_2c;
  u32 pb_30;
  u32 pb_34;
  char *k;
  char *w;
  u32 bit;
  u32 carried;
  Techno_FindOperator(object, &pad, 0);
  pa = pad->lo;
  pb = pad->hi;
  pa_2c = pa & g_unk0095f72c;
  pb_2c = pb & g_unk0095f72c;
  pb_28 = pb & g_unk0095f728;
  pa_28 = pa & g_unk0095f728;
  pb_30 = pb & g_unk0095f730;
  pa_30 = pa & g_unk0095f730;
  pb_34 = pb & g_unk0095f734;
  if (*(u16 *)(c + 0x15b0) == g_unk00936454) {
    KeepWeaponOut(object);
  }
  FUN_0042de40(object);
  FUN_00637200(object);
  FUN_004ccc30();
  FUN_004cdfd0(object);
  if (*(u8 *)(c + 0x9db) == 0x73) {
    f32 t = *(f32 *)(c + 0x98c) - FRAMETIME;
    *(f32 *)(c + 0x98c) = t;
    if (t <= 0.0f) {
      *(u8 *)(c + 0x9db) = 0xff;
    }
  }
  if (BonusArea && g_unk00aca574 &&
      (*(u32 *)(*(char **)(c + 0x54) + 4) & 0x4000000) &&
      *(char **)(c + 0x114c)) {
    **(char **)(c + 0x114c) = 0;
  }
  if (*(u32 *)(c + 0x130c) & 0x20) {
    return;
  }
  bit = (*(u32 *)(c + 0x1fc) >> 7) & 1;
  if (bit) {
    k = *(char **)(*(char **)(c + 0x54) + 0x24);
    if (k[0x22b] == 2 && *(u8 *)(c + 0x9db) != 0x2b &&
        *(u8 *)(c + 0x131c) == 1) {
      f32 v = *(f32 *)(c + 0x22c) / *(f32 *)(k + 0xb0) * FRAMETIME +
              *(f32 *)(c + 0x1210);
      *(f32 *)(c + 0x1210) = v;
      if (*(u8 *)(c + 0x24d)) {
        *(u8 *)(c + 0x131c) = 0;
        *(u8 *)(c + 0x9db) = 0xff;
      } else {
        k = *(char **)(*(char **)(c + 0x54) + 0x24);
        if (v >= *(f32 *)(k + 0xdc) || *(u8 *)(c + 0x251) == 0x1a) {
          FUN_004c11f0(object, 0);
        } else {
          *(f32 *)(c + 0x6c) = 0.0f;
          goto after_move;
        }
      }
    }
  }
  k = *(char **)(*(char **)(c + 0x54) + 0x24);
  if (k[0x22b] == 2 && *(u8 *)(c + 0x131c) == 1) {
    FUN_004cffa0(object, 0, *(f32 *)(k + 0xbc), 8.0f, 0);
  } else {
    FUN_004cffa0(object, 0, 0.0f, 8.0f, 0);
  }
  bit = (*(u32 *)(c + 0x1fc) >> 7) & 1;
  if (!bit && *(u8 *)(c + 0x9db) == 0x35) {
    if (*(f32 *)(c + 0x6c) < g_unk0094345c) {
      *(f32 *)(c + 0x6c) = g_unk0094345c;
    }
  }
after_move:
  w = (char *)WORLD;
  if (*(char **)(w + 0x12c) == g_unk009ca828 &&
      (*(u16 *)(c + 0x15b0) == g_unk009364dc ||
       *(u16 *)(c + 0x15b0) == g_unk009364e0) &&
      bit) {
    NewTerrPlatformsOff();
    if (GameShadow(0, (nuvec_s *)(c + 0x5c), 5.0f, -1) != 2000000.0) {
      if (ShadowInfo() == 0xe) {
        *(f32 *)(c + 0x6c) = -3.0f;
      }
    }
  }
  FUN_00663fb0(w, object);
  FUN_004f2340(w, object);
  FUN_004be910(object);
  FUN_0065cc60(object);
  if (g_unk009c5a00 && (*(u8 *)(c + 0x1fc) & 0x80) &&
      *(u8 *)(c + 0x9db) == 0x58 && SuperCarry_Carrying(object)) {
    FUN_00645660(object, 1);
  }
  FUN_005f9b90(object);
  FUN_00631960(object);
  FUN_005e4500(object);
  FUN_005e1490(w, object);
  if (g_unk00ac74f0) {
    FUN_005e25e0(object);
  }
  FUN_005e3850(object);
  FUN_0064b630(object, pa_30);
  ForcePushCode(object, pb_30, pb_34);
  FUN_004c8de0(object);
  FUN_004c9e70(object);
  FUN_005e5850(object, w);
  FUN_004bf320(object);
  FUN_004317e0(object, FRAMETIME);
  if (FUN_0065a100(object, pad)) {
    pb_30 = 0;
  }
  FUN_0065a600(object, 0);
  FUN_005d0160(object);
  if (w && (*(char **)(w + 0x12c) == g_unk009ca7b4 ||
            *(char **)(w + 0x12c) == g_unk009ca7b8)) {
    if ((Player[0] && *(u8 *)(Player[0] + 0x9db) == 0x3c) ||
        (Player[1] && *(u8 *)(Player[1] + 0x9db) == 0x3c)) {
      TakeOverCode(object, 0);
    } else {
      TakeOverCode(object, pb_34);
    }
  } else if (*(u8 *)(c + 0x9db) != 0x72) {
    TakeOverCode(object, pb_34);
  }
  FUN_0062fd70(object);
  FUN_00630910(object,
               (g_unk0095f730 | g_unk0095f728 | g_unk0095f72c) & pad->hi,
               (g_unk0095f728 | g_unk0095f72c) & pad->lo, 0, 0.0f);
  FUN_005d0400(object);
  FUN_005fd990(object, pb_30, pa_30);
  k = *(char **)(*(char **)(c + 0x54) + 0x24);
  if (*(u32 *)(k + 0x144) & 0x2000) {
    FUN_005d0dd0(object, 0, 0, 0x80, 0, 0, -1);
  } else {
    i32 f = (*(u32 *)(k + 0x13c) & 0x400000) ? 0x109 : 8;
    FUN_005d0dd0(object, pa_30, pa_28, f, pb_2c, pa_2c, -1);
  }
  GizPanel_MoveCode(w, object, pb_30);
  if (*(u32 *)(*(char **)(c + 0x54) + 4) & 0x100000) {
    FUN_005ac180(object);
  }
  FUN_004fb2d0(object);
  FUN_00645f20(w, object);
  FUN_00665380(object);
  FUN_005de070(w, object);
  WeaponOutCode(object);
  FUN_00639dd0(object);
  FUN_0063a110(object);
  FUN_0063a690(object);
  FUN_0062b9a0(w, object);
  k = *(char **)(*(char **)(c + 0x54) + 0x24);
  if ((*(u32 *)(k + 0x148) & 0x200) && !(*(u32 *)(c + 0x1418) & 0x400000)) {
    FUN_006073a0(object, 0);
  }
  FUN_005f56d0(object, pb_2c, pb_30, 0);
  HatTimerUpdate(object);
  FUN_005a8400(w, object);
  BuildIt_MoveCode(object);
  FUN_0063ca10(object);
  FUN_00676fc0(object, pb_30);
  Lever_MoveCode(w, object);
  {
    char *e = *(char **)(c + 0x1144);
    if ((e && (e[0x14] & 4)) || *(u16 *)(c + 0x15b0) == g_unk00936438 ||
        (e && (e[0x14] & 0x20) && Cheat_IsOn(g_unk009372e0))) {
      FUN_005d6d10(w, object);
    }
    e = *(char **)(c + 0x1144);
    if (e && (e[0x14] & 8)) {
      FUN_004f37e0(w, object);
    }
  }
  if (!(*(u8 *)(*(char **)(c + 0x54) + 4) & 8)) {
    FUN_00500590(w, object, pa_30 | pb_30, 2.0f);
  }
  FUN_0066d190(object, pb_30);
  FUN_005f56d0(object, pb_2c, pb_30, 1);
  k = *(char **)(*(char **)(c + 0x54) + 0x24);
  if (*(u32 *)(k + 0x148) & 0x800000) {
    FUN_004f37e0(w, object);
  }
  carried = 0;
  if (g_unk00962144) {
    if (PlayerItems_GetAllCarriedItemFlags(object) & 1) {
      carried = 1;
    }
  } else {
    carried = (*(u32 *)(c + 0x140c) >> 6) & 1;
  }
  FUN_004c1c60(object, pb_2c, pa_2c, 0, carried);
  {
    i32 flag = carried && *(u16 *)(c + 0x15b0) != g_unk00936454 &&
               *(u16 *)(c + 0x15b0) != g_unk00936440 &&
               *(u16 *)(c + 0x15b0) != g_unk00936434;
    FUN_004c2340(object, pb_2c, pa_2c, flag, 0, 0.0f);
  }
  FUN_004d5af0(object, pb_2c, pb_28);
  FUN_0040ca00(w, object);
  {
    BoltTypeKw_s *bolt =
        BoltType_FindByID(PlayerItems_GetSlotValue(object, g_unk00961c20), w);
    u64 bf;
    if (bolt && (bf = *(u64 *)((char *)bolt + 0x58), (bf & 0x40080000000ULL)) &&
        ((*(u8 *)(c + 0x1fc) & 0x80) || *(u8 *)(c + 0x1420) == 9)) {
      u8 st = *(u8 *)(c + 0x9db);
      if (st == 0xff) {
        FUN_004d9330(object, pb_30, 0, 0, 1, 0);
      } else if (st == 0xa) {
        if ((u32)(bf >> 32) & 0x400) {
          FUN_004d9330(object, pb_30, 0, 0, 1, 0);
        } else if (st == 0xa) {
          FUN_004d9330(object, pa_30 | pb_30, 0, 0, 1, 0);
        }
      }
    } else {
      u32 nf;
      k = *(char **)(*(char **)(c + 0x54) + 0x24);
      nf = (~(*(u32 *)(k + 0x14c) >> 0x1c)) & 1;
      if (*(u16 *)(c + 0x15b0) == g_unk009364f8) {
        u8 st = *(u8 *)(c + 0x9db);
        if (st == 0xff || st == 0xa) {
          FUN_004d9330(object, carried | pb_2c, 0, 0, 1, 0);
        }
      } else {
        if (!FUN_004d9330(object, pb_2c, nf, pb_30, 1, 0) &&
            *(u32 *)(c + 0x1148)) {
          FUN_0040fc20(object);
        }
      }
    }
  }
  k = *(char **)(*(char **)(c + 0x54) + 0x24);
  if (*(u32 *)(k + 0x144) & 0x80000) {
    FUN_004cc4b0(object, pad->hi & g_unk0095f730, 0);
  }
  FUN_004cb910();
  FUN_004ccb30();
  FUN_004bfd50();
  FUN_004bfa00();
  ElectricShock_MoveCode(object, pb_2c, pb_30);
  FUN_004b6540(object, pb_30);
  FUN_0042f4e0(object, pb_2c, pb_30);
  FUN_004ca4a0(object, 0xca);
  k = *(char **)(*(char **)(c + 0x54) + 0x24);
  if ((*(u32 *)(k + 0x148) & 0x200) && !(*(u32 *)(c + 0x1418) & 0x400000)) {
    FUN_006073a0(object, 1);
  }
  FUN_005f56d0(object, pb_2c, pb_30, 2);
  k = *(char **)(*(char **)(c + 0x54) + 0x24);
  if ((*(u32 *)(k + 0x148) & 0x200) && !(*(u32 *)(c + 0x1418) & 0x400000)) {
    FUN_006073a0(object, 2);
  }
  if (*(u8 *)(c + 0x1fc) & 0x80) {
    if (g_unk00960574 != -1 && *(i8 *)(c + 0x9db) == g_unk00960574) {
      FUN_00675b60(object, 0, 1, 0);
    } else if (g_unk00960528 != -1 && *(i8 *)(c + 0x9db) == g_unk00960528 &&
               (i32) * (u8 *)(c + 0x9d9) != -1) {
      FUN_00675b60(object, 0, 0, 1);
    } else {
      k = *(char **)(*(char **)(c + 0x54) + 0x24);
      if (*(u32 *)(k + 0x14c) & 0x40000000) {
        FUN_00675b60(object, 0, 0, 0);
      }
    }
  } else {
    k = *(char **)(*(char **)(c + 0x54) + 0x24);
    if (*(u32 *)(k + 0x14c) & 0x40000000) {
      FUN_00675b60(object, 0, 0, 0);
    }
  }
  HeadMovement(object);
  CloakMovement(object);
  HairMovement(object);
  if (*(u8 *)(c + 0x9db) == 0x5d && *(u8 *)(c + 0x9d9) == 2) {
    f32 v = *(f32 *)(c + 0x998) - (FRAMETIME + FRAMETIME);
    *(f32 *)(c + 0x998) = v;
    if (v <= 0.0f) {
      *(u8 *)(c + 0x9db) = 0xff;
    }
  }
}
