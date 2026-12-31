// batman/unk_00430b90.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/cheats_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/sfx_id.h"
#include "batman_types.h"
#include "worldinfo_type_unk.h"

static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

#include "../gameapi/gameobject_unk.h"
#include "../nu2api/numath/nurand.h"

i32 Cheat_IsOn(CHEAT_s *cheat);
i32 KillGameObject(GameObject_s *obj, i32 a, i32 b);
void ReleaseTakeOver(GameObject_s *obj, i32 a);
i32 ObjHitObj(GameObject_s *a, GameObject_s *b, i32 c, i32 d, i32 e, i32 f);
void KillParts(GameObject_s *go, i32 animation, i32 excluded, i32 mode,
               f32 vertical_scale, i32 use_reset_velocity, u16 *angle, f32 amp);
void PlaySfxById(i32 sfx_id, nuvec_s *position);
void AddMiscPickups(nuvec_s *pos, i32 d, i32 type, i32 b, i32 e);
void Hint_SetComplete(i32 id);

extern CHEAT_s g_unk00936f10[71];
extern nuvec_s v000;
extern i32 VehicleArea;
extern i32 g_unk00960ea0;

i32 FreezePlayer(GameObject_s *obj, f32 amount, GameObject_s *attacker) {
  i32 delay;

  obj->velocity = v000;
  if ((obj->p54->game_character->flags14c & 0x100000) != 0) {
    return 0;
  }
  if ((obj->p54->model_flags & 0x2000) != 0 && VehicleArea == 0) {
    return 0;
  }
  if (obj->p1144 != 0 && (((u8 *)obj->p1144)[0x14] & 1) != 0 &&
      Cheat_IsOn(&g_unk00936f10[CHEAT_HEATAURA]) != 0) {
    return 0;
  }
  if ((obj->flags1fc & 0x80) != 0 &&
      Cheat_IsOn(&g_unk00936f10[CHEAT_IMMUNETOFREEZE]) != 0) {
    return 0;
  }
  if ((obj->flags140c & 0x80000000) != 0) {
    return 0;
  }
  if (g_unk00960578 == -1 || (obj->character_context != g_unk00960578 &&
                              (obj->flags1418 & 0x4000) == 0)) {
    ReleaseTakeOver(obj, 1);
    obj->flags1418 |= 0x4000;
    obj->f988 = 10.0f;
    obj->character_context = 0x1e;
    obj->ice_scale = 0.0f;
    PlaySfxById(GetSfxId("FreezeGun_Hit"), &obj->collision_position);
  } else if (obj->f988 < 9.25f) {
    if (obj->f1534 > 0.0f || (obj->flags1410 & 0x4000000) != 0) {
      ObjHitObj(attacker, obj, 1, 0, 0, 1);
    } else {
      KillParts(obj, -1, -1, 1, 0.0f, 0, 0, 0.0f);
      KillGameObject(obj, 2, 0);
      PlaySfxById(GetSfxId("FreezeGun_Hit"), &obj->collision_position);
    }
    if (obj->b24c == -1) {
      delay = (50 - (i32)(qrand() * (f64)(-15.0f / 32767.5f))) / 10 * 10;
    } else {
      delay = 0;
    }
    AddMiscPickups(&obj->collision_position, -1, delay, 0, 1);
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

extern i32 g_unk00960578;
extern GameObject_s *player;
extern GameObject_s *player2;

union variptr_u;
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

struct Sys004316f0 {
  i32 count;
  void *items;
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
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);
void NuMtxPreRotateZ(numtx_s *m, i32 angle);
void AddPartDebris(partdebrissys_s *sys, i32 index, nuvec_s *position);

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
          v.y = 0.175f;
          v.z = 0.0f;
          NuVecMtxRotate(&v, &v, (numtx_s *)p);
          m = *(numtx_s *)p;
          NuMtxPreRotateZ(&m, 0x4000);
          NuMtxTranslate(&m, &v);
          AddPartDebris((partdebrissys_s *)WORLD->part_debris_sys, 3,
                        (nuvec_s *)&m.m30);
          v.x = 1.0f;
          v.y = 0.175f;
          v.z = 0.0f;
          NuVecMtxRotate(&v, &v, (numtx_s *)p);
          m = *(numtx_s *)p;
          NuMtxPreRotateZ(&m, -0x4000);
          NuMtxTranslate(&m, &v);
          AddPartDebris((partdebrissys_s *)WORLD->part_debris_sys, 3,
                        (nuvec_s *)&m.m30);
        }
      }
    }
  }
}

void AddVariableShotDebrisEffectTimed1(i32 effect, NUVEC *position, i32 count,
                                       f32 time, i16 z_rotation, i16 y_rotation,
                                       NUMTX *particle_orientation);
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
extern f32 FRAMETIME;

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
          a = NuCosApprox((i32)(p->f40 / 0.2f * 16384.0 + 32768.0)) + 1.0;
          ang = (i32)(a * 1820.0);
        } else if (p->f40 < 0.4f) {
          f32 x = p->f40 - 0.2f;
          a = 1.0f - NuCosApprox((i32)(x / 0.2f * 16384.0 + 49152.0));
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
          a = NuCosApprox((i32)(x / 0.3f * 16384.0 + 32768.0)) + 1.0;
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
          b = NuCosApprox((i32)(p->f40 / 1.5 * 16384.0 + 49152.0)) * 0.5;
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
        NuSpecialDrawAt((nuhspecial_s *)((u8 *)WORLD->lev_objs + 0x450), &m);
        if (fin) {
          AddVariableShotDebrisEffectTimed1(
              *(i32 *)((char *)WORLD->debris_sys->entries + 0x62c),
              (nuvec_s *)&m.m30, 0x43, FRAMETIME, 0, 0, 0);
        }
        v.x = b;
        v.y = a;
        v.z = 0.0f;
        NuVecMtxRotate(&v, &v, (numtx_s *)p);
        m = *(numtx_s *)p;
        NuMtxPreRotateZ(&m, -ang);
        NuMtxTranslate(&m, &v);
        NuSpecialDrawAt((nuhspecial_s *)((u8 *)WORLD->lev_objs + 0x460), &m);
        if (fin) {
          AddVariableShotDebrisEffectTimed1(
              *(i32 *)((char *)WORLD->debris_sys->entries + 0x62c),
              (nuvec_s *)&m.m30, 0x43, FRAMETIME, 0, 0, 0);
        }
        if (sfx) {
          GameAudio_PlaySfx(0xb9, (nuvec_s *)&m.m30, 0, 0);
        }
      }
    }
  }
}

Sys004316f0 *Unk004316f0(WORLDINFO_s *o, variptr_u *buf, variptr_u *buf_end,
                         u32 count) {
  if (o && buf && buf_end && count > 0) {
    o->f5300 = (List00430f60 *)GameBufferAlloc(buf, buf_end, 8);
    o->f5300->items =
        (Slot00430f60 *)GameBufferAlloc(buf, buf_end, count * 0x48);
    o->f5300->count = count;
  }
  return (Sys004316f0 *)o->f5300;
}

i32 Unk_PlayerHasPickupType(void) {
  WorldInfo_CurrentlyActive();
  i32 type = g_unk00960578;
  if (type != -1) {
    if ((player != NULL &&
         (player->character_context == type || (player->flags1418 & 0x4000))) ||
        (player2 != NULL &&
         (player2->character_context == type || (player2->flags1418 & 0x4000))))
      return 1;
  }
  return 0;
}

extern f32 FRAMETIME;

void Hint_SetComplete(i32 id);
i32 List00430f60Add(List00430f60 *l, Src00430f60 *src);

void FUN_004317e0(GameObject_s *obj_, f32 dt) {
  GameObject_s *obj = obj_;
  if (obj == 0)
    return;
  if (g_unk00960578 == -1)
    return;
  if (obj->character_context != g_unk00960578 && (obj->flags1418 & 0x4000) == 0)
    return;
  char *pad = (char *)obj->p112c;
  if (pad[0x5a] & 8) {
    obj->f988 = obj->f988 - dt * 20.0;
    Hint_SetComplete(0x1bd);
  } else {
    obj->f988 = obj->f988 - dt;
  }
  f32 *pos = &obj->collision_position.x;
  AddVariableShotDebrisEffectTimed1(
      *(i32 *)((char *)WORLD->debris_sys->entries + 0x640), (nuvec_s *)pos,
      0x39, FRAMETIME, 0, 0, 0);
  if (obj->f988 < 0.0f) {
    if (obj->character_context == 0x1e)
      obj->character_context = (char)0xff;
    obj->flags1418 &= 0xffffbfff;
    List00430f60Add(WORLD->f5300, (Src00430f60 *)&obj->world.m00);
    AddVariableShotDebrisEffectTimed1(
        *(i32 *)((char *)WORLD->debris_sys->entries + 0x62c), (nuvec_s *)pos,
        0x43, FRAMETIME, 0, 0, 0);
  }
}
