// gameapi/unk_00637650.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../batman/worldinfo_type_unk.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "anim_unk.h"
#include "characterdata_unk.h"
#include "door_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gamemsg_unk.h"
#include "gameobject_unk.h"
#include <stddef.h>
struct AIGROUP_s;

// TCS layout, from saga-pc legoapi/actions/character/tagging.h
typedef struct tag_transfer_s { // size 0x38
  GameObject_s *source;         // 0x00
  NUVEC previous[3];            // 0x04
  f32 height_fraction[3];       // 0x28
  f32 elapsed;                  // 0x34
} TAG_TRANSFER;
struct TagEntry00637c00 {
  char *obj;
  char pad4[0x14 - 4];
  char name[0x10];
  u16 w24;
  u8 b26;
  i8 b27;
  i8 b28;
  char pad29[3];
};

i32 g_unk00965484 = 2;
f32 g_unk00965488 = 0.7f;
f32 g_unk0096548c = 1.0f;
f32 g_unk00965490 = 0.5f;
f32 g_unk00965494 = 1.0f;
i32 g_unk00965498 = 1;
f32 g_unk0096549c = 1.0f;
f32 g_unk009654a0 = 0.125f;
f32 PUNCHGAP = 0.3f;
f32 g_unk00965608 = 0.3f;
f32 g_unk0096560c = 1.0f;
i32 g_unk00965610 = 1;
f32 g_unk00965614 = 1.25f;
i32 DAT_00965618 = 1;
TagEntry00637c00 g_unk00acde98[8] = {0};
TAG_TRANSFER Tag_Transfer[2] = {0};
i32 g_unk00ace068 = 0;
f32 g_unk00ace06c = 0.0f;
i32 g_unk00ace070 = 0;
void (*g_unk00ace074)(GameObject_s *obj) = 0;
i32 (*g_unk00ace078)(void *obj) = 0;
char *g_unk00ace07c = 0;
void (*g_unk00ace080)(char *) = 0;
i32 (*Fighting_WeaponInActionFn)(GameObject_s *) = 0;
i32 (*Fighting_WeaponOutActionFn)(GameObject_s *) = 0;
i32 WeaponInOut_NoAIJediSfx = 0;
i32 (*g_unk00ace090)(char *) = 0;
i32 g_unk00ace094 = 0;
i32 g_unk00ace098 = 0;
i32 g_unk00ace09c = 0;
i32 (*g_unk00ace0a0)(GameObject_s *, GameObject_s *) = 0;
void *g_unk00ace0a4 = 0;
void (*g_unk00ace0a8)(GameObject_s *, GameObject_s *) = 0;
i32 g_unk00ace0ac = 0;
i32 g_unk00ace0b0 = 0;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuSinApprox(i32 angle);

static f32 NuCosApprox(i32 angle);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

#define Tag_TransferResetTimer 0.5f

void Tag_SetMode(i32 mode, f32 a, i32 b) {
  g_unk00965484 = mode;
  if (mode == 2) {
    g_unk00ace06c = a;
    g_unk00ace070 = b;
  } else {
    g_unk00ace070 = b;
  }
}

i32 GetUnk00ace070() { return g_unk00ace070; }

void Tag_SetDone(GameObject_s *obj) {
  if (obj->flags1fc & 0x80) {
    if (g_unk009c9f54 == 0) {
      g_unk009c9f54 = 1;
    } else if (g_unk009c9f54 == 1) {
      g_unk009c9f54 = 2;
    }
    g_unk009c9f50 = 1;
  }
}
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;

i32 Collection_Got(i32 id);
struct CHARCONTEXTINFO_s;
extern CHARCONTEXTINFO_s *CInfo;
extern i32 g_unk0096058c;
extern i32 g_unk00960590;
extern const f32 g_unk0085948c;
extern i32 HIGHGAMEOBJECT;
extern GameObject_s *Obj;
extern GameObject_s *Player[8];

extern i32 g_unk00960544;

// Returns the cached target slot in obj+0x9ef (and clears it), otherwise scans
// the object table round-robin from obj+0x259 for the next valid target and
// returns its obj+0x24c; -1 when none qualifies.
i32 Tag_FindGameObject_TOGGLE(GameObject_s *obj) {
  i32 n = HIGHGAMEOBJECT - 1;
  i32 idx = obj->object_id;
  if ((i8)obj->b9ef != -1) {
    u16 r = (i8)obj->b9ef;
    *(i8 *)&obj->b9ef = -1;
    return (i16)r;
  }
  if (n > 0) {
    do {
      idx++;
      if (idx == HIGHGAMEOBJECT)
        idx = 0;
      n--;
      GameObject_s *o = &Obj[idx];
      if (o == 0 || o == obj)
        continue;
      u32 flags = o->flags1fc;
      if (!(flags & 1) || !(flags & 0x1000))
        continue;
      if (o->b257 != 0 || (u8)o->b24c == 0xff || (flags & 0x80))
        continue;
      if ((g_unk00ace070 & 1) && o->b254 == 0)
        continue;
      if ((o->tag_flags & 2) || (o->b1414 & 0x10))
        continue;
      if (CInfo[o->character_context].flags & 0x8800ULL)
        continue;
      if (g_unk00ace06c > 0.0f) {
        f64 range = g_unk00ace06c;
        if (NuVecDistSqr(&o->position, &obj->position, 0) > range * range)
          continue;
      }
      if (g_unk00960544 == -1 || o->character_context != g_unk00960544)
        return o->b24c;
    } while (n > 0);
  }
  return -1;
}

char *Tag_FindGameObject_TRANSFER(GameObject_s *me) {
  f32 dist2;
  if (g_unk0096058c != -1 && me->character_context == g_unk0096058c) {
    dist2 = 1.44f;
  } else {
    dist2 = g_unk00965488 * g_unk00965488;
  }
  f32 dist1 = dist2;
  GameObject_s *best1 = 0;
  GameObject_s *best2 = 0;
  i32 n;
  if (g_unk00965484 == 3) {
    n = HIGHGAMEOBJECT;
  } else {
    n = 8;
  }
  for (i32 i = 0; i < n; i++) {
    GameObject_s *o;
    if (g_unk00965484 == 3) {
      o = &Obj[i];
    } else {
      o = Player[i];
    }
    if (o != 0 && (o->flags1fc & 1) && (o->flags1fc & 0x1000) && o != me &&
        o->b257 == 0 && !(o->tag_flags & 2) &&
        (g_unk0096058c == -1 || o->character_context != g_unk0096058c) &&
        (g_unk00960590 == -1 || o->character_context != g_unk00960590) &&
        !(CInfo[o->character_context].flags & 0x8800ULL) &&
        !(o->b1414 & 0x10)) {
      NUVEC d;
      f32 dist = NuVecDistSqr(&me->position, &o->position, &d);
      if (dist < dist1) {
        NuVecRotateY(&d, &d, -me->movement_angle);
        if (d.z < 0.0f) {
          dist1 = dist;
          best1 = o;
        }
      }
      if (g_unk00ace070 & 0x10) {
        if (dist < dist2) {
          dist2 = dist;
          best2 = o;
        }
      }
    }
  }
  if (best1)
    return (char *)best1;
  return (char *)best2;
}

char *Tag_FindGameObject_HUBTOGGLE(GameObject_s *src) {
  GameObject_s *best = 0;
  i32 n = HIGHGAMEOBJECT;
  for (i32 i = 0; i < n; i++) {
    GameObject_s *o = &Obj[i];
    if (o != 0 && (o->flags1fc & 1) && (o->flags1fc & 0x1000) && o != src &&
        o->b257 == 0 && !(o->tag_flags & 2) &&
        (g_unk0096058c == -1 || o->character_context != g_unk0096058c) &&
        (g_unk00960590 == -1 || o->character_context != g_unk00960590) &&
        !(CInfo[o->character_context].flags & 0x8800ULL) &&
        !(o->b1414 & 0x10) && Collection_Got(o->character_id)) {
      NUVEC d;
      if (NuVecDistSqr(&src->position, &o->position, &d) < 1.2f) {
        best = o;
        if (g_unk00ace07c == 0 ||
            o->character_id != *(i16 *)(g_unk00ace07c + 0x15b0)) {
          g_unk00ace07c = (char *)src;
          return (char *)o;
        }
      }
    }
  }
  g_unk00ace07c = (char *)src;
  return (char *)best;
}

void ClearTakeOverObjectSys(void) {
  memset(g_unk00acde98, 0, 0x160);
  g_unk00ace068 = 0;
}

void RegisterTakeOverObject(GameObject_s *obj_) {
  GameObject_s *obj = obj_;
  if (!(obj->p54->game_character->b13c & 0x80) && (obj->flags1f8 & 0x4000) &&
      !(*(u32 *)((char *)WORLD->current_level + 0x64) & 0x100000)) {
    i32 v = *(i8 *)((char *)WORLD->current_level + 0xd8);
    if (g_unk00ace068 < 8 && (obj->flags1f8 & 0x400)) {
      i32 i;
      for (i = 0; i < g_unk00ace068; i++) {
        if (g_unk00acde98[i].obj == (char *)obj) {
          return;
        }
      }
      g_unk00acde98[i].obj = (char *)obj;
      char *p = (char *)obj->script294;
      if (p != 0 && *(char **)(p + 8) != 0) {
        NuStrNCpy(g_unk00acde98[i].name, *(char **)(p + 8), 16);
      }
      g_unk00acde98[i].w24 = (u16)obj->character_id;
      g_unk00acde98[i].b26 = obj->b3c8;
      g_unk00acde98[i].b27 = v;
      g_unk00acde98[i].b28 = v;
      g_unk00ace068++;
    }
  }
}

extern u64 CharacterMaskAll;
extern i32 g_unk009604c0;
struct DOOR_s;
extern DOOR_s *g_unk00acaff8;
extern "C" i8 Area_CharIDInCurrentList(i32 character_id);

// g_unk00acde98 as the take-over store and restore passes see it.
struct TakeOver00637e50 {
  GameObject_s *object; // 0x00
  NUVEC position;       // 0x04
  i32 heading;          // 0x10
  char script_name[16]; // 0x14
  i16 character_id;     // 0x24
  u8 source_creature;   // 0x26
  u8 registered_level;  // 0x27
  u8 current_level;     // 0x28
  u8 hitpoints;         // 0x29
  u8 contact_index;     // 0x2a
  u8 pad2b;
};

void FUN_00637cf0(void) {
  i32 index;
  i32 level;
  u8 character_index;
  GameObject_s *object;
  if (netclient != 0) {
    return;
  }
  level = *(i8 *)((char *)WORLD->current_level + 0xd8);
  for (index = 0; index < g_unk00ace068; ++index) {
    object = (GameObject_s *)g_unk00acde98[index].obj;
    if (object == NULL) {
      continue;
    }
    (*(TakeOver00637e50 *)&g_unk00acde98[index].obj).position =
        object->last_safe_position;
    (*(TakeOver00637e50 *)&g_unk00acde98[index].obj).heading =
        object->movement_angle;
    if (object->p1158 != NULL && g_unk009604c0 != -1 &&
        object->p1158->character_context == g_unk009604c0 &&
        object->b24c != -1 && g_unk00acaff8 != NULL &&
        g_unk00acaff8->takeover_character_mask != 0 &&
        (g_unk00acaff8->takeover_character_mask == CharacterMaskAll ||
         ((character_index =
               (u8)Area_CharIDInCurrentList((i16)object->character_id)) < 63 &&
          (g_unk00acaff8->takeover_character_mask &
           ((u64)1 << character_index)) != 0))) {
      (*(TakeOver00637e50 *)&g_unk00acde98[index].obj).contact_index =
          ((GameObject_s *)g_unk00acde98[index].obj)->b24c;
    } else {
      (*(TakeOver00637e50 *)&g_unk00acde98[index].obj).contact_index = 0xff;
    }
    (*(TakeOver00637e50 *)&g_unk00acde98[index].obj).hitpoints =
        ((GameObject_s *)g_unk00acde98[index].obj)->current_hp;
    if ((*(TakeOver00637e50 *)&g_unk00acde98[index].obj).hitpoints == 0 &&
        ((GameObject_s *)g_unk00acde98[index].obj)->hitpoints != 0) {
      (*(TakeOver00637e50 *)&g_unk00acde98[index].obj).hitpoints =
          ((GameObject_s *)g_unk00acde98[index].obj)->hitpoints;
    }
    g_unk00acde98[index].b28 = (u8)level;
  }
}

struct nugspline_s;
struct PLAYERITEMTYPE_s;
GameObject_s *
AddDynamicCreature(i32 model, NUVEC *position, i32 angle, char *script_name,
                   struct AIPATHINFO_s *path_info_, AIGROUP_s *group,
                   i32 set_on_surface, struct nugspline_s *spline,
                   NUVEC *spline_offset, i32 spline_mode, i32 creature_set,
                   struct PLAYERITEMTYPE_s *item);
i32 KillGameObject(GameObject_s *object, i32 reason, i32 a);
struct GameObject_s;
struct nuvec_s;
struct AIPATHINFO_s;
void SnapCreaturePos(GameObject_s *object, nuvec_s *position, i32 angle,
                     AIPATHINFO_s *path_info, i32 set_on_surface);
void InitPlayerAI(GameObject_s *object);
void TakeOverGameObject(GameObject_s *rider, GameObject_s *vehicle,
                        i32 blend_camera, i32 immediate);

void FUN_00637e50(i32 restore_progress) {
  if (netclient != 0)
    return;
  i32 level = *(i8 *)((char *)WORLD->current_level + 0xd8);
  TakeOver00637e50 *takeover = (TakeOver00637e50 *)g_unk00acde98;
  for (i32 i = 0; i < g_unk00ace068; ++i) {
    if (restore_progress != 0 || takeover[i].current_level != level)
      takeover[i].object = 0;
    if (takeover[i].contact_index != 0xff)
      takeover[i].current_level = (u8)level;
    if (takeover[i].registered_level == level) {
      if (takeover[i].object == 0) {
        if (takeover[i].source_creature == 0xff) {
          if (takeover[i].current_level == level) {
            takeover[i].object = AddDynamicCreature(
                takeover[i].character_id, &takeover[i].position,
                takeover[i].heading, takeover[i].script_name, 0, 0, 1, 0, 0, 0,
                0, 0);
          }
        } else {
          GameObject_s *candidate = Obj;
          for (i32 j = 0; j < HIGHGAMEOBJECT; ++j, ++candidate) {
            if (candidate->b3c8 == takeover[i].source_creature) {
              takeover[i].object = candidate;
              break;
            }
          }
        }
      }
      if (takeover[i].object != 0 && takeover[i].current_level != level) {
        KillGameObject(takeover[i].object, 5, 0);
        takeover[i].object = 0;
      }
    } else if (takeover[i].current_level == level && takeover[i].object == 0) {
      takeover[i].object = AddDynamicCreature(
          takeover[i].character_id, &takeover[i].position, takeover[i].heading,
          takeover[i].script_name, 0, 0, 1, 0, 0, 0, 0, 0);
    }
    if (takeover[i].object != 0) {
      takeover[i].object->current_hp = takeover[i].hitpoints;
      GameObject_s *controller;
      if (!(takeover[i].contact_index != 0xff &&
            (controller = (GameObject_s *)((
                 char **)Player)[takeover[i].contact_index]) != 0)) {
        SnapCreaturePos(takeover[i].object, &takeover[i].position,
                        takeover[i].heading, 0, 1);
      } else {
        takeover[i].object->b257 = 0;
        takeover[i].object->flags1fc |= 0x1000;
        takeover[i].object->flags1fc |= 1;
        takeover[i].object->b3ce = 2;
        SnapCreaturePos(takeover[i].object, &controller->position,
                        controller->movement_angle, &controller->path_info, 1);
        InitPlayerAI(controller);
        TakeOverGameObject(controller, takeover[i].object, 0, 1);
      }
    }
  }
}

static void TagGetPoint(GameObject_s *object, nuvec_s *point, f32 height) {
  f32 lower;
  point->x = object->collision_position.x;
  point->z = object->collision_position.z;
  lower = object->collision_min.y;
  point->y = lower + (object->collision_max.y - lower) * height;
}

// from saga-pc legoapi/tagging.cpp
void Tag_ResetTransfers(void) {
  Tag_Transfer->elapsed = Tag_TransferResetTimer;
  Tag_Transfer[1].elapsed = Tag_TransferResetTimer;
}

extern i32 g_unk00960530;
extern i16 g_unk009619e8;

struct Unk006380a0Entry {
  void *src;
  nuvec_s pts[3];
  f32 r[3];
  f32 f34;
};
#define g_unk00acdff8 ((Unk006380a0Entry *)Tag_Transfer)

void FUN_006380a0(GameObject_s *s, GameObject_s *p) {
  if (g_unk00ace070 & 2) {
    if (p->b24c == 0 || p->b24c == 1) {
      g_unk00acdff8[p->b24c].src = s;
      g_unk00acdff8[p->b24c].f34 = 0.0f;
      for (i32 i = 0; i < 3; i++) {
        g_unk00acdff8[p->b24c].r[i] =
            (f32)((f64)qrand() * 1.5259021893143654e-05 * 0.4f + 0.4f);
        f32 r = g_unk00acdff8[p->b24c].r[i];
        nuvec_s *pt = &g_unk00acdff8[p->b24c].pts[i];
        pt->x = s->collision_position.x;
        pt->z = s->collision_position.z;
        f32 a = s->collision_min.y;
        pt->y = a + (s->collision_max.y - a) * r;
      }
    }
  }
}

void AddVariableShotDebrisEffectTimed1(i32 effect, NUVEC *position, i32 count,
                                       f32 time, i16 z_rotation, i16 y_rotation,
                                       NUMTX *particle_orientation);
extern f32 FRAMETIME;

// from saga-pc legoapi/tagging.cpp Tag_UpdateTransfers
void FUN_006381c0(i32 effect0, i32 effect1, i32 count) {
  f32 phase;
  TAG_TRANSFER *transfer = Tag_Transfer;
  for (i32 player = 0; player < 2; ++player, ++transfer) {
    if (Player[player] == 0) {
      transfer->elapsed = Tag_TransferResetTimer;
      continue;
    }
    if (!(transfer->elapsed < Tag_TransferResetTimer))
      continue;
    f64 t = transfer->elapsed + FRAMETIME;
    phase = t;
    transfer->elapsed = t;
    if (phase > Tag_TransferResetTimer) {
      transfer->elapsed = Tag_TransferResetTimer;
      continue;
    }
    phase = phase + phase;
    for (i32 particle = 0; particle < 3; ++particle) {
      NUVEC from;
      NUVEC to;
      TagGetPoint(transfer->source, &from, transfer->height_fraction[particle]);
      TagGetPoint(Player[player], &to, transfer->height_fraction[particle]);
      if (particle == 1) {
        phase = NuSinApprox((i32)(phase * 16384.0));
      } else if (particle == 2) {
        phase = 1.0f - NuSinApprox((i32)(phase * 16384.0 + 16384.0));
      }
      to.x = from.x + (to.x - from.x) * phase;
      to.y = from.y + (to.y - from.y) * phase;
      f32 target_z = to.z;
      to.z = from.z + (target_z - from.z) * phase;
      if (particle == 1) {
        to.y += NuSinApprox((i32)(phase * 65536.0)) * (f64)0.005f;
      } else if (particle == 2) {
        to.y += NuSinApprox(0x4000 - (i32)(phase * -32768.0)) * (f64)0.01f;
      }
      AddVariableShotDebrisEffectTimed1(player == 0 ? effect0 : effect1, &to,
                                        count, FRAMETIME, 0, 0, 0);
      transfer->previous[particle] = to;
    }
  }
}
struct Unk00638420Inner {
  char padb8[0xb8];
  f32 fb8;
  char padbc[0xc8 - 0xbc];
  f32 fc8;
};
void FUN_005cf760(GameObject_s *obj, i32 type, i32 sfx);
void PlayGruntSfx(GameObject_s *object);

void FUN_00638420(GameObject_s *obj, GameObject_s *target) {
  u16 a = qrand();
  f32 s = (f32)((f64)qrand() * 1.5259021893143654e-05 * 0.09f + 0.01f);
  obj->velocity.x = NuSinApprox(a) * s;
  obj->velocity.z = NuCosApprox(a) * s;
  FUN_005cf760(obj, 0, -1);
  obj->velocity.x = 0.0f;
  obj->tag_flags |= 1;
  obj->velocity.z = 0.0f;
  obj->airborne_collision_target = target;
  *(i32 *)((char *)obj->p112c + 4) = 0;
  *(i32 *)((char *)obj->p112c + 8) = 0;
  f32 h = target->upper_position.y;
  if ((target->p54->game_character->flags144 & 0x20000000) &&
      g_unk00960530 != -1 && target->character_context == g_unk00960530) {
    h += g_unk0096549c;
    PlayGruntSfx(target);
  }
  h -= obj->lower_position.y;
  h += 0.1f;
  Unk00638420Inner *c = (Unk00638420Inner *)obj->p54->game_character;
  if (h > c->fc8) {
    obj->velocity.y = NuFsqrt((f32)(c->fb8 * -2.0 * h));
  }
}

void FUN_00638560(GameObject_s *target) {
  if (target != 0 && (*(u8 *)((char *)target + 0x140f) & 1) == 0) {
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++) {
      GameObject_s *o = &Obj[i];
      if (o != 0 && (o->b1580 & 8) == 0) {
        u32 f = o->flags1fc;
        if ((f & 1) != 0 && (f & 0x1000) != 0 && o->last_takeover == target) {
          o->last_takeover = 0;
        }
      }
    }
  }
}

i32 TagHasEntry(GameObject_s *obj) {
  if (g_unk00960530 != -1 &&
      (obj->p54->game_character->flags144 & 0x20000000) &&
      g_unk009619e8 != -1 &&
      ((i32 *)obj->p50->animations)[g_unk009619e8] != 0) {
    return 1;
  }
  return 0;
}

struct nupad_s;
void NewRumble(nupad_s *pad, f32 strength, i32 frames);
f32 AnimDuration(i32 a, i32 b, f32 c, f32 d, i32 e);
i32 FUN_00638620(GameObject_s *obj, char *player) {
  if (!TagHasEntry(obj)) {
    return 0;
  }
  if (player != 0) {
    NewRumble(**(nupad_s ***)(player + 0x112c), 0.6f, 0);
  }
  obj->character_context = (u8)g_unk00960530;
  obj->context_animation = g_unk009619e8;
  obj->context_duration =
      AnimDuration(obj->character_id, obj->context_animation, 0.0f, 0.0f, 1);
  obj->context_variant_flags &= 0xffffffbf;
  obj->context_timer = 0.0f;
  if (g_unk00ace080 != 0) {
    g_unk00ace080((char *)obj);
  }
  return 1;
}

extern f32 FRAMETIME;
extern i32 g_unk00960e4c;
void ReleaseTakeOver(GameObject_s *obj, i32 a);
void Hint_SetComplete(i32 id);

void FUN_006386f0(GameObject_s *obj, i32 flag) {
  if (g_unk00960530 != -1 && obj->character_context == g_unk00960530) {
    i32 playing = 0;
    f32 *p = AnimPlaying((ANIMPACKET_s *)&obj->anim_time,
                         obj->context_animation, 1, 0);
    if (p != 0) {
      f64 d = *p;
      if (AnimListFrame(obj->p50, obj->context_animation, 0) <= d) {
        playing = 1;
      }
    }
    f32 t = FRAMETIME + obj->context_timer;
    obj->context_timer = t;
    if ((t >= obj->context_duration &&
         (obj->character_context = -1, !(obj->context_variant_flags & 0x40))) ||
        playing) {
      i32 idx = obj->b24c;
      obj->context_variant_flags |= 0x40;
      ReleaseTakeOver(obj, 1);
      if (idx != -1) {
        GameObject_s *pl = Player[idx];
        if (pl != 0 && g_unk0096049c != -1 &&
            pl->character_context == g_unk0096049c) {
          i32 a = pl->movement_facing_angle;
          CHARACTERDATA *q = pl->p54;
          pl->velocity.x = NuSinApprox(a) * q->game_character->run_speed;
          pl->velocity.z = NuCosApprox(a) * q->game_character->run_speed;
          pl->seek_scale133c = 0.0f;
          Hint_SetComplete(g_unk00960e4c);
        }
      }
    }
  } else if ((u8)obj->character_context == 0xff && flag != 0) {
    FUN_00638620(obj, (char *)obj->p1158);
  }
}

extern i32 g_unk00960e44;
extern i32 g_unk00960e48;

// Whether a player on a takeover can use the sound effect *sfx.
i32 FUN_00638860(i16 *sfx) {
  for (i32 i = 0; i < 8; i++) {
    GameObject_s *obj = Player[i];
    if (obj != 0 && (obj->b1fc & 0x80) && obj->p1158 != 0) {
      CHARACTERDATA *info = obj->p54;
      if (info->model_flags & 0x40000000) {
        GAMECHARACTERDATA_s *data = info->game_character;
        if ((data->flags144 & 0x20000000) && *sfx == g_unk00960e4c) {
          return 1;
        }
        if ((data->flags148 & 0x1000) &&
            (*sfx == g_unk00960e44 ||
             (*sfx == g_unk00960e48 && (data->flags13c & 0x4000000)))) {
          return 1;
        }
      }
    }
  }
  return 0;
}

struct Unk638900Tab {
  char pad0[0x14];
  i32 present[20];
};

extern ADDGAMEMSG AddGameMsg_Default;
extern i32 g_unk009631b0;
extern i32 g_unk009631ac;
extern i32 VehicleArea;
extern i32 g_unk009604c0;
extern f32 MissionPlayerIconSize;
extern char *g_unk00a95800;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG_s *message);

void FUN_00638900(char *o, i32 alpha) {
  ADDGAMEMSG msg;
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  nuvec_s pos;
  f32 half;
  nuvec_s hi, lo;
  nuvec_s sum;
  f32 factor, inv;
  u32 red, green, blue;
  u32 id;
  i32 n;
  msg = AddGameMsg_Default;
  factor =
      (world->area != 0 ? *(f32 *)((char *)world->area + 0xb8) : 1.0f) * 2.0f;
  f32 sc;
  if (*(u8 *)(o + 0x24c) == 0) {
    red = 0;
    green = 0x7f;
    blue = 0xff;
    id = g_unk009631b0;
    sc = 0.002f;
  } else {
    red = 0x3f;
    green = 0xff;
    blue = 0;
    id = g_unk009631ac;
    sc = 0.0f;
  }
  if (*(char **)(o + 0x1158) != 0 && g_unk009604c0 != -1 &&
      *(i8 *)(*(char **)(o + 0x1158) + 0x9db) == g_unk009604c0) {
    o = *(char **)(o + 0x1158);
  }
  pos.x = *(f32 *)(o + 0x190);
  pos.y = *(f32 *)(o + 0x1528) * *(f32 *)(o + 0xa8) + *(f32 *)(o + 0x60) +
          factor * 0.5 * (f64)0.05f;
  pos.z = *(f32 *)(o + 0x198);
  if (*(u8 *)(o + 0x1310) & 0x20) {
    n = 0;
    half = *(f32 *)(o + 0x1dc);
    if (*(f32 *)(o + 0x1e0) > half) {
      half = *(f32 *)(o + 0x1e0);
    }
    half = half + (VehicleArea != 0 ? 3.0f : 1.0f);
    lo.x = ((nuvec_s *)(o + 0x80))->x - half;
    lo.y = ((nuvec_s *)(o + 0x80))->y - half;
    lo.z = ((nuvec_s *)(o + 0x80))->z - half;
    hi.x = ((nuvec_s *)(o + 0x80))->x + half;
    hi.y = ((nuvec_s *)(o + 0x80))->y + half;
    hi.z = ((nuvec_s *)(o + 0x80))->z + half;
    sum.z = 0.0f;
    sum.x = 0.0f;
    sum.y = *(f32 *)(o + 0x84);
    for (i32 k = 0; k < 20; k++) {
      nuvec_s *p = (nuvec_s *)(o + 0xbc8 + k * 0x40);
      if ((*(Unk638900Tab **)(o + 0x50))->present[k] && !(p->x < lo.x) &&
          !(p->x > hi.x) && !(p->y < lo.y) && !(p->y > hi.y) &&
          !(p->z < lo.z) && !(p->z > hi.z)) {
        n++;
        sum.x += p->x;
        sum.z += p->z;
        if (p->y > sum.y) {
          sum.y = p->y;
        }
      }
    }
    if (n > 0) {
      inv = 1.0f / (f32)n;
      pos.x = (inv * sum.x + pos.x) * 0.5;
      pos.z = (pos.z + inv * sum.z) * 0.5;
      pos.y = (sum.y + (f64)0.05f + pos.y) * 0.5;
    }
  }
  msg = AddGameMsg_Default;
  msg.position = &pos;
  msg.red = red;
  msg.green = green;
  msg.blue = blue;
  msg.c8 = sc;
  msg.scale = factor;
  msg.b4e = 2;
  msg.alpha = alpha;
  msg.text = g_unk00a95800;
  msg.flags = 0x1087;
  AddGameMsg(&msg);
  msg.text = 0;
  msg.flags = 0x11087;
  pos.y = g_unk009654a0 * factor * 0.5 + pos.y;
  msg.scale = factor * MissionPlayerIconSize;
  {
    msg.icon = CDataList[*(i16 *)(o + 0x15b0)].icon_model;
    if (msg.icon != -1) {
      msg.special = &world->lev_objs[msg.icon].special;
      AddGameMsg(&msg);
    }
  }
  {
    msg.icon = (i16)id;
    if (msg.icon != -1) {
      msg.special = &world->lev_objs[msg.icon].special;
      AddGameMsg(&msg);
    }
  }
}
