// batman/unk_004e26d0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/cheats_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gameobject_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "worldinfo_type_unk.h"

i32 g_unk009429c4 = 60;
i32 g_unk009429c8 = 5;
i32 g_unk009429cc = 30;
i32 g_unk009429d0 = 30;
f32 g_unk009429d4 = 1.0f;
char g_Unk_009cbafc_bytes[2] = {0};

static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

void Unk_ClearShort_004e27e0(void) { (*(short *)g_Unk_009cbafc_bytes) = 0; }

void Unk_Shift_004e27f0(void) {
  g_Unk_009cbafc_bytes[0] = g_Unk_009cbafc_bytes[1];
  g_Unk_009cbafc_bytes[1] = 0;
}

#ifndef NULL
#define NULL 0
#endif
i32 Cheat_IsOn(CHEAT_s *cheat);
extern CHEAT_s g_unk00935f10[71];
struct nuvec_s;
struct WORLDINFO_s;
struct GameObject_s;
i32 ObjHitObj_Flags(GameObject_s *object);
struct EXPLOSION *Detonate(nuvec_s *position, i32 flags, f32 radius);
void AddFiniteShotDebrisEffect(i32 *handle, i32 effect, nuvec_s *position,
                               i32 count);
i32 AddFiniteShotPART(i32 effect, nuvec_s *position, i32 count);
void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32 b);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

void FUN_004e2810(PLAYERITEMTYPE_s *desc, PART_s *target, GameObject_s *owner) {
  if (desc != NULL && target != NULL) {
    i32 i;
    for (i = 0; i < 3; i++) {
      u16 e = (u16)desc->gdeb_kill[i];
      i32 handle = -1;
      if (e != 0xffff) {
        AddFiniteShotDebrisEffect(&handle, (i16)e, &target->position, 1);
      }
      e = (u16)desc->pdeb_kill[i];
      if (e != 0xffff) {
        AddFiniteShotPART((i16)e, &target->position, 1);
      }
    }
    u16 s = (u16)desc->sfx_smash;
    if (s != 0xffff) {
      GameAudio_PlaySfxById((i16)s, &target->position, 0, 0);
      return;
    }
    u64 fl = desc->flags;
    if ((fl & 0x100) == 0) {
      GameAudio_PlaySfx(0x51, &target->position, 0, 0);
      return;
    }
    if ((fl & 0x1000) != 0) {
      i32 flags = 0;
      if ((u16)desc->level_object == 0x55) {
        if (owner != NULL) {
          flags = 0x200;
          if ((owner->b1fc & 0x80) &&
              Cheat_IsOn(&g_unk00935f10[CHEAT_SUPERTHERMALDETONATOR]))
            flags = 0x1200;
        } else
          flags = 0x200;
      }
      if (owner != NULL)
        flags |= ObjHitObj_Flags(owner);
      u8 *r = (u8 *)Detonate(&target->position, flags, 0.5f);
      if (r != NULL && owner != NULL) {
        u8 c = (u8)owner->b24c;
        if (c == 0 || c == 1)
          r[0x33] = c;
      }
    }
  }
}

struct Unk5f2850Set;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
f32 NuFmin(f32 a, f32 b);
i32 FUN_0073c960(f32 v);
void Unk_005f2850(Unk5f2850Set *set, f32 *pos, f32 r, u32 color);
u32 FUN_005f2a30(int idx);
void FUN_00636f10(f32 *pos, f32 r);
extern const f32 g_unk00851120;
extern GameObject_s *Obj;
extern WORLDINFO_s *WORLD;
extern f32 FRAMETIME;
extern i32 g_unk00962230;
__int64 PlayerItems_GetField64(GameObject_s *p);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
void AddVariableShotDebrisEffectTimed5(i32 effect, nuvec_s *position,
                                       nuvec_s *momentum, nuvec_s *delta,
                                       i32 count, f32 duration,
                                       numtx_s *emitter, numtx_s *particle,
                                       u16 priority, i8 flags);
extern void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *pos,
                                              i32 count, f32 time, i16 a, i16 b,
                                              numtx_s *c);
void AddVariableShotDebrisEffect(i32 effect, nuvec_s *position, i32 count,
                                 i16 z_rotation, i16 y_rotation);

struct GameObject_s;
struct GIZMOBLOWUP_s;
void AlertSurroundingCreatures(GameObject_s *object, nuvec_s *pos, int flag);
GIZMOBLOWUP_s *GizmoBlowUp_FindFromPlatID(WORLDINFO_s *world, i32 platform_id);
i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type,
                      i32 damage, GameObject_s *object, i32 hit_context);
void PlayerItem_ReleaseBlowup(nuvec_s *pos, u32 flag);

struct Unk_004e29d0_Info {
  u8 pad0[0x30];
  u64 flags; // 0x30
};
struct Unk_004e29d0_Obj {
  u8 pad0[0x30];
  u8 pos[0xd4 - 0x30]; // 0x30
  GameObject_s *alert; // 0xd4
  u8 padd8[0x148 - 0xd8];
  u32 f148; // 0x148
  u8 pad14c[0x210 - 0x14c];
  i32 platform_id; // 0x210
  u8 pad214[0x21a - 0x214];
  u8 f21a; // 0x21a
  u8 pad21b[0x230 - 0x21b];
  u32 item_blowup[5];      // 0x230
  Unk_004e29d0_Info *info; // 0x244
};
struct Unk_004e29d0_Type {
  u8 pad0[0x7c];
  u32 flags; // 0x7c
};
struct Unk_004e29d0_Blowup {
  u8 pad0[0xa4];
  u32 flags; // 0xa4
  u8 pada8[0xb0 - 0xa8];
  Unk_004e29d0_Type *type; // 0xb0
};

extern i32 g_unk009c4a00;
extern void *g_unk00ac9004;

void FUN_004e29d0(Unk_004e29d0_Obj *obj) {
  if (obj == NULL) {
    return;
  }
  Unk_004e29d0_Info *info = obj->info;
  GameObject_s *alert = obj->alert;
  if ((obj->f21a & 8) != 0) {
    if (alert != NULL) {
      AlertSurroundingCreatures(alert, (nuvec_s *)obj->pos, 0);
    }
    if (info != NULL) {
      if (obj->platform_id != -1) {
        Unk_004e29d0_Blowup *blowup =
            (Unk_004e29d0_Blowup *)GizmoBlowUp_FindFromPlatID(WORLD,
                                                              obj->platform_id);
        if (blowup != NULL) {
          i32 blowable = (g_unk009c4a00 != 0 && (blowup->flags & 0x42)) ||
                         (g_unk009c4a00 == 0 && (blowup->flags & 2));
          if ((blowable && (info->flags & 0x800000)) ||
              (!(g_unk009c4a00 != 0 && (blowup->flags & 0x42)) &&
               (blowup->type->flags & 0x8080) && (info->flags & 2))) {
            GizmoBlowupBlowup((GIZMOBLOWUP_s *)blowup, 1, -1, 0, NULL, 0);
          }
        }
      }
      if ((*(void (*(*))(Unk_004e29d0_Info *, Unk_004e29d0_Obj *,
                         GameObject_s *))&g_unk00ac9004) != NULL) {
        (*(void (*(*))(Unk_004e29d0_Info *, Unk_004e29d0_Obj *,
                       GameObject_s *))&g_unk00ac9004)(info, obj, alert);
      }
    }
  }
  PlayerItem_ReleaseBlowup((nuvec_s *)obj->item_blowup, 1);
  obj->f148 &= ~1;
}

void FUN_004e2b10(GameObject_s *owner, numtx_s *src, PLAYERITEMTYPE_s *hit,
                  f32 scale) {
  numtx_s m;
  if (hit == NULL || src == NULL) {
    return;
  }
  u64 fl = hit->flags;
  if ((fl & 0x80) != 0) {
    if (!(scale > 0.0f)) {
      return;
    }
    m = *src;
    NuMtxPreTranslate(&m, &hit->special_offset);
    if (owner != NULL) {
      if ((PlayerItems_GetField64(owner) & 0x80) != 0) {
        AddVariableShotDebrisEffectTimed5(
            WORLD->debris_sys->entries[82].effect, (nuvec_s *)&m.m30,
            &owner->velocity, NULL, g_unk009429c4, FRAMETIME, NULL, NULL, 0, 0);
        AddVariableShotDebrisEffectTimed5(
            WORLD->debris_sys->entries[83].effect, (nuvec_s *)&m.m30,
            &owner->velocity, NULL, g_unk009429c8, FRAMETIME, NULL, NULL, 0, 0);
      }
    } else {
      AddVariableShotDebrisEffectTimed1(WORLD->debris_sys->entries[82].effect,
                                        (nuvec_s *)&m.m30, g_unk009429c4,
                                        FRAMETIME, 0, 0, 0);
      AddVariableShotDebrisEffectTimed1(WORLD->debris_sys->entries[83].effect,
                                        (nuvec_s *)&m.m30, g_unk009429c8,
                                        FRAMETIME, 0, 0, 0);
    }
    AddVariableShotDebrisEffectTimed1(WORLD->debris_sys->entries[84].effect,
                                      (nuvec_s *)&m.m30, g_unk009429cc,
                                      FRAMETIME, 0, 0, 0);
    return;
  }
  u16 type = (u16)hit->level_object;
  if (type == 0x57) {
    if (!(scale > 0.0f) || !(scale < 1e9)) {
      return;
    }
    m = *src;
    NuMtxPreTranslate(&m, &hit->special_offset);
    if (owner != NULL) {
      if (scale > 2.0f) {
        AddVariableShotDebrisEffectTimed5(
            WORLD->debris_sys->entries[82].effect, (nuvec_s *)&m.m30,
            &owner->velocity, NULL, g_unk009429c4, FRAMETIME, NULL, NULL, 0, 0);
        AddVariableShotDebrisEffectTimed5(
            WORLD->debris_sys->entries[83].effect, (nuvec_s *)&m.m30,
            &owner->velocity, NULL, g_unk009429c8, FRAMETIME, NULL, NULL, 0, 0);
      } else {
        AddVariableShotDebrisEffectTimed1(WORLD->debris_sys->entries[84].effect,
                                          (nuvec_s *)&m.m30, g_unk009429cc,
                                          FRAMETIME, 0, 0, 0);
      }
    } else {
      if (scale > 2.0f) {
        AddVariableShotDebrisEffectTimed1(WORLD->debris_sys->entries[82].effect,
                                          (nuvec_s *)&m.m30, g_unk009429c4,
                                          FRAMETIME, 0, 0, 0);
        AddVariableShotDebrisEffectTimed1(WORLD->debris_sys->entries[83].effect,
                                          (nuvec_s *)&m.m30, g_unk009429c8,
                                          FRAMETIME, 0, 0, 0);
      } else {
        AddVariableShotDebrisEffectTimed1(WORLD->debris_sys->entries[84].effect,
                                          (nuvec_s *)&m.m30, g_unk009429cc,
                                          FRAMETIME, 0, 0, 0);
      }
    }
    return;
  }
  if (g_unk00962230 != -1 && (i16)type == g_unk00962230) {
    m = *src;
    NuMtxPreTranslate(&m, &hit->special_offset);
    if (g_unk009429d0 == 0) {
      return;
    }
    AddVariableShotDebrisEffectTimed1(WORLD->debris_sys->entries[72].effect,
                                      (nuvec_s *)&m.m30, g_unk009429d0,
                                      FRAMETIME, 0, 0, 0);
    return;
  }
  if ((fl & 0x4000000000ULL) == 0) {
    return;
  }
  if (hit->gdeb_kill[0] == -1) {
    return;
  }
  i32 n = ParticlesPerSecond(g_unk009429d4, FRAMETIME);
  m = *src;
  NuMtxPreTranslate(&m, &hit->special_offset);
  AddVariableShotDebrisEffect(hit->gdeb_kill[0], (nuvec_s *)&m.m30, n, 0, 0);
}

void FUN_004e3060(GameObject_s *actor, PLAYERITEM_s *state, PART_s *src,
                  PLAYERITEMTYPE_s *desc, f32 amount, char *limit, u32 index) {
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  if (desc == NULL) {
    return;
  }
  if (src != NULL && desc->sfx_update != -1 &&
      (amount > 0.0f || desc->lifetime == 0.0f)) {
    GameAudio_PlaySfxById(desc->sfx_update, &src->position, 0, 0);
  }
  u64 fl = desc->flags;
  if ((fl & 0x2000000) != 0) {
    g_Unk_009cbafc_bytes[1]++;
    return;
  }
  if ((fl & 0x80) == 0) {
    return;
  }
  f32 t = limit != NULL && *(f32 *)(limit + 0x100) > 0.0f
              ? NuFmin(*(f32 *)(limit + 0x100), amount)
              : amount;
  amount = t;
  f32 scale;
  if (g_unk00851120 > amount) {
    scale = NuCosApprox((i32)(amount * 0.5 * 16384.0 + 49152.0));
  } else {
    scale = 1.0f;
  }
  if (actor != NULL && state != NULL) {
    u8 sf = state->flags;
    if ((sf & 4) == 0 && state->state != 0) {
      i32 slot = actor->p54->game_character->hand_locators[0];
      if (slot != -1 && actor->p50->points_of_interest[slot] != 0) {
        Unk_005f2850(
            (Unk5f2850Set *)world->f53a0, &actor->locator_matrices[slot].m30,
            scale,
            FUN_005f2a30((((char *)actor - ((char *)Obj)) / 0x1648) % 4));
        return;
      }
      Unk_005f2850(
          (Unk5f2850Set *)world->f53a0, &actor->collision_position.x, scale,
          FUN_005f2a30((((char *)actor - ((char *)Obj)) / 0x1648) % 4));
      return;
    }
    state->flags = sf & 0xfb;
    return;
  }
  if (src != NULL) {
    FUN_00636f10(&src->transform.m30, 1.0f);
    if (state != NULL && (state->flags & 4) != 0) {
      state->flags = state->flags & 0xfb;
      return;
    }
    Unk_005f2850((Unk5f2850Set *)world->f53a0, &src->transform.m30, scale,
                 FUN_005f2a30((i32)index % 4));
  }
}

int Unk_ReturnZero_004e3370() { return 0; }

i32 Unk_004e3380(void) { return 0; }
