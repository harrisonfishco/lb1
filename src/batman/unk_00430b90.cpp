// batman/unk_00430b90.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/sfx_id.h"
#include "batman_types.h"

// FUNCTION: LEGOBATMAN 0x00430b90
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00430c50
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00430c70
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00430b90(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

#include "../gameapi/gameobject_unk.h"
#include "../nu2api/numath/nurand.h"

struct CHEAT_s;
i32 Cheat_IsOn(CHEAT_s *cheat);
i32 KillGameObject(GameObject_s *obj, i32 a, i32 b);
void ReleaseTakeOver(GameObject_s *obj, i32 a);
i32 ObjHitObj(GameObject_s *a, GameObject_s *b, i32 c, i32 d, i32 e, i32 f);
void FUN_0043de90(GameObject_s *go, i32 animation, i32 excluded, i32 mode,
                  f32 vertical_scale, i32 use_reset_velocity, u16 *angle,
                  f32 amp);
void PlaySfxById(i32 sfx_id, nuvec_s *position);
void AddMiscPickups(nuvec_s *pos, i32 d, i32 type, i32 b, i32 e);
void Hint_SetComplete(i32 id);

// GLOBAL: LEGOBATMAN 0x009372f0
extern CHEAT_s g_unk009372f0;
// GLOBAL: LEGOBATMAN 0x00937230
extern CHEAT_s g_unk00937230;
// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s v000;
// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 VehicleArea;
// GLOBAL: LEGOBATMAN 0x00960ea0
extern i32 g_unk00960ea0;

// FUNCTION: LEGOBATMAN 0x00430ca0
i32 FreezePlayer(GameObject_s *obj, f32 amount, GameObject_s *attacker) {
  i32 delay;

  obj->velocity = v000;
  if ((obj->p54->p24->flags14c & 0x100000) != 0) {
    return 0;
  }
  if ((obj->p54->model_flags & 0x2000) != 0 && VehicleArea == 0) {
    return 0;
  }
  if (obj->p1144 != 0 && (((u8 *)obj->p1144)[0x14] & 1) != 0 &&
      Cheat_IsOn(&g_unk009372f0) != 0) {
    return 0;
  }
  if ((obj->flags1fc & 0x80) != 0 && Cheat_IsOn(&g_unk00937230) != 0) {
    return 0;
  }
  if ((obj->flags140c & 0x80000000) != 0) {
    return 0;
  }
  if (g_unk00960578 == -1 ||
      (obj->b9db != g_unk00960578 && (obj->flags1418 & 0x4000) == 0)) {
    ReleaseTakeOver(obj, 1);
    obj->flags1418 |= 0x4000;
    obj->f988 = 10.0f;
    obj->b9db = 0x1e;
    *(f32 *)((u8 *)obj + 0x99c) = 0.0f;
    PlaySfxById(GetSfxId("FreezeGun_Hit"), &obj->v80);
  } else if (obj->f988 < 9.25f) {
    if (obj->f1534 > 0.0f || (obj->flags1410 & 0x4000000) != 0) {
      ObjHitObj(attacker, obj, 1, 0, 0, 1);
    } else {
      FUN_0043de90(obj, -1, -1, 1, 0.0f, 0, 0, 0.0f);
      KillGameObject(obj, 2, 0);
      PlaySfxById(GetSfxId("FreezeGun_Hit"), &obj->v80);
    }
    if (obj->b24c == -1) {
      delay = (50 - (i32)(qrand() * (f64)(-15.0f / 32767.5f))) / 10 * 10;
    } else {
      delay = 0;
    }
    AddMiscPickups(&obj->v80, -1, delay, 0, 1);
  }
  Hint_SetComplete(g_unk00960ea0);
  return 1;
}

struct Item00430f30 {
  u8 pad0[0x44];
  u8 flags;
  u8 pad45[0x48 - 0x45];
};

struct List00430f30 {
  i32 count;
  Item00430f30 *items;
};

// FUNCTION: LEGOBATMAN 0x00430f30
void List00430f30ClearFlag(List00430f30 *l) {
  if (l) {
    Item00430f30 *p = l->items;
    for (i32 i = 0; i < l->count; i++) {
      p->flags &= 0xfe;
      p++;
    }
  }
}

#include "../gameapi/gameobject_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>

// GLOBAL: LEGOBATMAN 0x00960578
extern i32 g_unk00960578;
// GLOBAL: LEGOBATMAN 0x00ab3980
extern GameObject_s *player;
// GLOBAL: LEGOBATMAN 0x00ab3984
extern GameObject_s *player2;

union variptr_u;
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

struct Sys004316f0 {
  i32 count;
  void *items;
};

struct Owner004316f0 {
  char pad0[0x5300];
  Sys004316f0 *sys;
};

struct Slot00430f60 {
  u8 pad0[0x40];
  f32 f40;
  char active : 1;
  char sfx_played : 1;
  u8 pad45[0x48 - 0x45];
};
struct List00430f60 {
  i32 count;
  Slot00430f60 *items;
};
struct Src00430f60 {
  f32 m[12];
  f32 pos[3];
  f32 pad3c;
};
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

// FUNCTION: LEGOBATMAN 0x00430f60
i32 List00430f60Add(List00430f60 *l, Src00430f60 *src) {
  if (l && src) {
    Slot00430f60 *p = l->items;
    for (i32 i = 0; i < l->count; i++, p++) {
      if (!p->active) {
        p->active = 1;
        p->sfx_played = 0;
        *(Src00430f60 *)p = *src;
        p->f40 = 0.0f;
        GameAudio_PlaySfx(0xb9, (nuvec_s *)src->pos, 0, 0);
        return 1;
      }
    }
  }
  return 0;
}

#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nuvec.h"
struct World00430ff0 {
  char pad0[0x13c];
  void *debris;
};
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
extern f32 g_unk0085241c;
void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);
void NuMtxPreRotateZ(numtx_s *m, i32 angle);
void AddPartDebris(partdebrissys_s *sys, i32 index, nuvec_s *position);

// FUNCTION: LEGOBATMAN 0x00430ff0
void FUN_00430ff0(List00430f60 *l, f32 dt) {
  nuvec_s v;
  numtx_s m;
  if (l) {
    Slot00430f60 *p = l->items;
    for (i32 i = 0; i < l->count; i++, p++) {
      if (p->active) {
        f32 t = dt + p->f40;
        p->f40 = t;
        if (t > 2.0f) {
          p->active = 0;
          v.x = -1.0f;
          v.y = g_unk0085241c;
          v.z = 0.0f;
          NuVecMtxRotate(&v, &v, (numtx_s *)p);
          m = *(numtx_s *)p;
          NuMtxPreRotateZ(&m, 0x4000);
          NuMtxTranslate(&m, &v);
          AddPartDebris((partdebrissys_s *)((World00430ff0 *)WORLD)->debris, 3,
                        (nuvec_s *)&m.m30);
          v.x = 1.0f;
          v.y = g_unk0085241c;
          v.z = 0.0f;
          NuVecMtxRotate(&v, &v, (numtx_s *)p);
          m = *(numtx_s *)p;
          NuMtxPreRotateZ(&m, -0x4000);
          NuMtxTranslate(&m, &v);
          AddPartDebris((partdebrissys_s *)((World00430ff0 *)WORLD)->debris, 3,
                        (nuvec_s *)&m.m30);
        }
      }
    }
  }
}

struct Eff00431190 {
  char pad0[0x62c];
  i32 effect;
};
struct Fx00431190 {
  char pad0[8];
  Eff00431190 *eff;
};
struct World00431190 {
  char pad0[0x138];
  Fx00431190 *fx;
  char pad13c[0x2b04 - 0x13c];
  u8 *special;
};
extern "C" void AddVariableShotDebrisEffectTimed1(i32 effect, f32 *pos,
                                                  i32 count, f32 time, i32 a,
                                                  i32 b, i32 c);
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
extern f32 FRAMETIME;

// FUNCTION: LEGOBATMAN 0x00431190
void FUN_00431190(List00430f60 *l) {
  if (l) {
    Slot00430f60 *p = l->items;
    for (i32 i = 0; i < l->count; i++, p++) {
      if (p->active) {
        f32 a;
        i32 ang;
        i32 fin = 0;
        i32 sfx = 0;
        if (p->f40 < 0.2f) {
          a = NuSinApprox((i32)(p->f40 / 0.2f * 16384.0 + 32768.0) + 0x4000) +
              1.0;
          ang = (i32)(a * 1820.0);
        } else if (p->f40 < 0.4f) {
          f32 x = p->f40 - 0.2f;
          a = 1.0f - NuSinApprox((i32)(x / 0.2f * 16384.0 + 49152.0) + 0x4000);
          ang = 0x71c;
        } else if (p->f40 < 0.54f) {
          f32 x = p->f40 - 0.4f;
          a = NuSinApprox((i32)(x / 0.14f * 32768.0)) * 0.25;
          ang = 0x71c;
        } else if (p->f40 < 0.64f) {
          f32 x = p->f40 - 0.54f;
          a = NuSinApprox((i32)(x / 0.1f * 32768.0)) * 0.1f;
          ang = 0x71c;
        } else if (p->f40 < 1.5f) {
          a = 0.11f;
          ang = 0x71c;
        } else if (p->f40 < 1.8f) {
          f32 x = p->f40 - 1.5f;
          a = NuSinApprox((i32)(x / 0.3f * 16384.0 + 32768.0) + 0x4000) + 1.0;
          ang = (i32)(a * 14563.0 + 1820.0);
        } else {
          if (!p->sfx_played) {
            sfx = 1;
            p->sfx_played = 1;
          }
          a = 1.0f;
          fin = 1;
          ang = 0x4000;
        }
        f32 b;
        if (p->f40 < 1.5f) {
          b = NuSinApprox((i32)(p->f40 / 1.5 * 16384.0 + 49152.0) + 0x4000) *
              0.5;
        } else {
          b = 0.5f;
        }
        nuvec_s v;
        numtx_s m;
        a = NuSinApprox((i32)(a * 16384.0)) * 0.175f;
        v.x = -b;
        v.y = a;
        v.z = 0.0f;
        NuVecMtxRotate(&v, &v, (numtx_s *)p);
        m = *(numtx_s *)p;
        NuMtxPreRotateZ(&m, ang);
        NuMtxTranslate(&m, &v);
        NuSpecialDrawAt(
            (nuhspecial_s *)(((World00431190 *)WORLD)->special + 0x450), &m);
        if (fin) {
          AddVariableShotDebrisEffectTimed1(
              ((World00431190 *)WORLD)->fx->eff->effect, &m.m30, 0x43,
              FRAMETIME, 0, 0, 0);
        }
        v.x = b;
        v.y = a;
        v.z = 0.0f;
        NuVecMtxRotate(&v, &v, (numtx_s *)p);
        m = *(numtx_s *)p;
        NuMtxPreRotateZ(&m, -ang);
        NuMtxTranslate(&m, &v);
        NuSpecialDrawAt(
            (nuhspecial_s *)(((World00431190 *)WORLD)->special + 0x460), &m);
        if (fin) {
          AddVariableShotDebrisEffectTimed1(
              ((World00431190 *)WORLD)->fx->eff->effect, &m.m30, 0x43,
              FRAMETIME, 0, 0, 0);
        }
        if (sfx) {
          GameAudio_PlaySfx(0xb9, (nuvec_s *)&m.m30, 0, 0);
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004316f0
Sys004316f0 *Unk004316f0(Owner004316f0 *o, variptr_u *buf, variptr_u *buf_end,
                         u32 count) {
  if (o && buf && buf_end && count > 0) {
    o->sys = (Sys004316f0 *)GameBufferAlloc(buf, buf_end, 8);
    o->sys->items = GameBufferAlloc(buf, buf_end, count * 0x48);
    o->sys->count = count;
  }
  return o->sys;
}

// FUNCTION: LEGOBATMAN 0x00431770
i32 Unk_PlayerHasPickupType(void) {
  WorldInfo_CurrentlyActive();
  i32 type = g_unk00960578;
  if (type != -1) {
    if ((player != NULL &&
         (player->b9db == type || (player->flags1418 & 0x4000))) ||
        (player2 != NULL &&
         (player2->b9db == type || (player2->flags1418 & 0x4000))))
      return 1;
  }
  return 0;
}

extern f32 FRAMETIME;
extern "C" void AddVariableShotDebrisEffectTimed1(i32 effect, f32 *pos,
                                                  i32 count, f32 time, i32 a,
                                                  i32 b, i32 c);
void Hint_SetComplete(i32 id);
void List00430f60Add(i32 a, void *b);

// FUNCTION: LEGOBATMAN 0x004317e0
void FUN_004317e0(GameObject_s *obj_, f32 dt) {
  char *obj = (char *)obj_;
  if (obj == 0)
    return;
  if (g_unk00960578 == -1)
    return;
  if (obj[0x9db] != g_unk00960578 && (*(u32 *)(obj + 0x1418) & 0x4000) == 0)
    return;
  char *pad = *(char **)(obj + 0x112c);
  if (pad[0x5a] & 8) {
    *(f32 *)(obj + 0x988) = *(f32 *)(obj + 0x988) - dt * 20.0;
    Hint_SetComplete(0x1bd);
  } else {
    *(f32 *)(obj + 0x988) = *(f32 *)(obj + 0x988) - dt;
  }
  f32 *pos = (f32 *)(obj + 0x80);
  AddVariableShotDebrisEffectTimed1(
      *(i32 *)(*(char **)(*(char **)((char *)WORLD + 0x138) + 8) + 0x640), pos,
      0x39, FRAMETIME, 0, 0, 0);
  if (*(f32 *)(obj + 0x988) < 0.0f) {
    if (obj[0x9db] == 0x1e)
      obj[0x9db] = (char)0xff;
    *(u32 *)(obj + 0x1418) &= 0xffffbfff;
    List00430f60Add(*(i32 *)((char *)WORLD + 0x5300), obj + 0xb8);
    AddVariableShotDebrisEffectTimed1(
        *(i32 *)(*(char **)(*(char **)((char *)WORLD + 0x138) + 8) + 0x62c),
        pos, 0x43, FRAMETIME, 0, 0, 0);
  }
}
