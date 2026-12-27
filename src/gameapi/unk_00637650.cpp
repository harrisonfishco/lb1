// gameapi/unk_00637650.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "anim_unk.h"
#include "gameapi_types.h"
#include "gamemsg_unk.h"
#include "gameobject_unk.h"
#include <stddef.h>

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

// GLOBAL: LEGOBATMAN 0x00965484
i32 g_unk00965484 = 2;
// GLOBAL: LEGOBATMAN 0x00965488
f32 g_unk00965488 = 0.7f;
// GLOBAL: LEGOBATMAN 0x0096548c
f32 g_unk0096548c = 1.0f;
// GLOBAL: LEGOBATMAN 0x00965490
f32 g_unk00965490 = 0.5f;
// GLOBAL: LEGOBATMAN 0x00965494
f32 g_unk00965494 = 1.0f;
// GLOBAL: LEGOBATMAN 0x00965498
i32 g_unk00965498 = 1;
// GLOBAL: LEGOBATMAN 0x0096549c
f32 g_unk0096549c = 1.0f;
// GLOBAL: LEGOBATMAN 0x009654a0
f32 g_unk009654a0 = 0.125f;
// GLOBAL: LEGOBATMAN 0x00965604
f32 PUNCHGAP = 0.3f;
// GLOBAL: LEGOBATMAN 0x00965608
f32 g_unk00965608 = 0.3f;
// GLOBAL: LEGOBATMAN 0x0096560c
f32 g_unk0096560c = 1.0f;
// GLOBAL: LEGOBATMAN 0x00965610
i32 g_unk00965610 = 1;
// GLOBAL: LEGOBATMAN 0x00965614
f32 g_unk00965614 = 1.25f;
// GLOBAL: LEGOBATMAN 0x00965618
i32 DAT_00965618 = 1;
// GLOBAL: LEGOBATMAN 0x0096561c
i32 g_unk0096561c = 10;
// GLOBAL: LEGOBATMAN 0x00965620
f32 g_unk00965620 = 2.0f;
// GLOBAL: LEGOBATMAN 0x00acde98
TagEntry00637c00 g_unk00acde98[8] = {0};
// GLOBAL: LEGOBATMAN 0x00acdff8
TAG_TRANSFER Tag_Transfer[2] = {0};
// GLOBAL: LEGOBATMAN 0x00ace068
i32 g_unk00ace068 = 0;
// GLOBAL: LEGOBATMAN 0x00ace06c
f32 g_unk00ace06c = 0.0f;
// GLOBAL: LEGOBATMAN 0x00ace070
i32 g_unk00ace070 = 0;
// GLOBAL: LEGOBATMAN 0x00ace074
void (*g_unk00ace074)(GameObject_s *obj) = 0;
// GLOBAL: LEGOBATMAN 0x00ace078
i32 (*g_unk00ace078)(void *obj) = 0;
// GLOBAL: LEGOBATMAN 0x00ace07c
char *g_unk00ace07c = 0;
// GLOBAL: LEGOBATMAN 0x00ace080
void (*g_unk00ace080)(char *) = 0;
// GLOBAL: LEGOBATMAN 0x00ace084
i32 (*Fighting_WeaponInActionFn)(GameObject_s *) = 0;
// GLOBAL: LEGOBATMAN 0x00ace088
i32 (*Fighting_WeaponOutActionFn)(GameObject_s *) = 0;
// GLOBAL: LEGOBATMAN 0x00ace08c
i32 WeaponInOut_NoAIJediSfx = 0;
// GLOBAL: LEGOBATMAN 0x00ace090
i32 (*g_unk00ace090)(char *) = 0;
// GLOBAL: LEGOBATMAN 0x00ace094
i32 g_unk00ace094 = 0;
// GLOBAL: LEGOBATMAN 0x00ace098
i32 g_unk00ace098 = 0;
// GLOBAL: LEGOBATMAN 0x00ace09c
i32 g_unk00ace09c = 0;
// GLOBAL: LEGOBATMAN 0x00ace0a4
void *g_unk00ace0a4 = 0;
// GLOBAL: LEGOBATMAN 0x00ace0ac
i32 g_unk00ace0ac = 0;
// GLOBAL: LEGOBATMAN 0x00ace0b0
i32 g_unk00ace0b0 = 0;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006375b0
static f32 NuSinApprox(i32 angle);

// FUNCTION: LEGOBATMAN 0x00637650
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00637660
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00637650(f32 *v, f32 a, i32 i) {
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

#define Tag_TransferResetTimer 0.5f

// FUNCTION: LEGOBATMAN 0x00637680
void Tag_SetMode(i32 mode, f32 a, i32 b) {
  g_unk00965484 = mode;
  if (mode == 2) {
    g_unk00ace06c = a;
    g_unk00ace070 = b;
  } else {
    g_unk00ace070 = b;
  }
}

// FUNCTION: LEGOBATMAN 0x006376b0
i32 GetUnk00ace070() { return g_unk00ace070; }

// FUNCTION: LEGOBATMAN 0x006376c0
void Tag_SetDone(char *obj) {
  if (*(u32 *)(obj + 0x1fc) & 0x80) {
    if (g_unk009c9f54 == 0) {
      g_unk009c9f54 = 1;
    } else if (g_unk009c9f54 == 1) {
      g_unk009c9f54 = 2;
    }
    g_unk009c9f50 = 1;
  }
}
struct TagWorldInner00637c00 {
  char pad0[0x64];
  u32 f64;
  char pad68[0xd8 - 0x68];
  i8 b_d8;
};
struct TagWorld00637c00 {
  char pad0[0x12c];
  TagWorldInner00637c00 *p12c;
};
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;

i32 Collection_Got(i32 id);
struct Unk637a70Info {
  i32 pad0[2];
  u64 f8;
};
struct CHARCONTEXTINFO_s;
extern CHARCONTEXTINFO_s *CInfo;
extern i32 g_unk0096058c;
extern i32 g_unk00960590;
extern const f32 g_unk0085948c;
extern i32 HIGHGAMEOBJECT;
extern GameObject_s *Obj;
extern GameObject_s *Player[8];

// GLOBAL: LEGOBATMAN 0x00960544
extern i32 g_unk00960544;

// FUNCTION: LEGOBATMAN 0x00637710
// Returns the cached target slot in obj+0x9ef (and clears it), otherwise scans
// the object table round-robin from obj+0x259 for the next valid target and
// returns its obj+0x24c; -1 when none qualifies.
i32 Tag_FindGameObject_TOGGLE(char *obj) {
  i32 n = HIGHGAMEOBJECT - 1;
  i32 idx = *(u8 *)(obj + 0x259);
  if (*(i8 *)(obj + 0x9ef) != -1) {
    u16 r = *(i8 *)(obj + 0x9ef);
    *(i8 *)(obj + 0x9ef) = -1;
    return (i16)r;
  }
  if (n > 0) {
    do {
      idx++;
      if (idx == HIGHGAMEOBJECT)
        idx = 0;
      n--;
      char *o = ((char *)Obj) + idx * 0x1648;
      if (o == 0 || o == obj)
        continue;
      u32 flags = *(u32 *)(o + 0x1fc);
      if (!(flags & 1) || !(flags & 0x1000))
        continue;
      if (*(u8 *)(o + 0x257) != 0 || *(u8 *)(o + 0x24c) == 0xff ||
          (flags & 0x80))
        continue;
      if ((g_unk00ace070 & 1) && *(u8 *)(o + 0x254) == 0)
        continue;
      if ((*(u8 *)(o + 0x9ed) & 2) || (*(u8 *)(o + 0x1414) & 0x10))
        continue;
      if (((Unk637a70Info *)CInfo)[*(i8 *)(o + 0x9db)].f8 & 0x8800ULL)
        continue;
      if (g_unk00ace06c > 0.0f) {
        f64 range = g_unk00ace06c;
        if (NuVecDistSqr((NUVEC *)(o + 0x5c), (NUVEC *)(obj + 0x5c), 0) >
            range * range)
          continue;
      }
      if (g_unk00960544 == -1 || *(i8 *)(o + 0x9db) != g_unk00960544)
        return *(i8 *)(o + 0x24c);
    } while (n > 0);
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x00637880
char *Tag_FindGameObject_TRANSFER(char *me) {
  f32 dist2;
  if (g_unk0096058c != -1 && *(i8 *)(me + 0x9db) == g_unk0096058c) {
    dist2 = 1.44f;
  } else {
    dist2 = g_unk00965488 * g_unk00965488;
  }
  f32 dist1 = dist2;
  char *best1 = 0;
  char *best2 = 0;
  i32 n;
  if (g_unk00965484 == 3) {
    n = HIGHGAMEOBJECT;
  } else {
    n = 8;
  }
  for (i32 i = 0; i < n; i++) {
    char *o;
    if (g_unk00965484 == 3) {
      o = ((char *)Obj) + i * 0x1648;
    } else {
      o = (char *)Player[i];
    }
    if (o != 0 && (*(u32 *)(o + 0x1fc) & 1) && (*(u32 *)(o + 0x1fc) & 0x1000) &&
        o != me && *(u8 *)(o + 0x257) == 0 && !(*(u8 *)(o + 0x9ed) & 2) &&
        (g_unk0096058c == -1 || *(i8 *)(o + 0x9db) != g_unk0096058c) &&
        (g_unk00960590 == -1 || *(i8 *)(o + 0x9db) != g_unk00960590) &&
        !(((Unk637a70Info *)CInfo)[*(i8 *)(o + 0x9db)].f8 & 0x8800ULL) &&
        !(*(u8 *)(o + 0x1414) & 0x10)) {
      NUVEC d;
      f32 dist = NuVecDistSqr((NUVEC *)(me + 0x5c), (NUVEC *)(o + 0x5c), &d);
      if (dist < dist1) {
        NuVecRotateY(&d, &d, -*(u16 *)(me + 0x246));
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
    return best1;
  return best2;
}

// FUNCTION: LEGOBATMAN 0x00637a70
char *Tag_FindGameObject_HUBTOGGLE(char *src) {
  char *best = 0;
  i32 n = HIGHGAMEOBJECT;
  for (i32 i = 0; i < n; i++) {
    char *o = (char *)Obj + i * 0x1648;
    if (o != 0 && (*(u32 *)(o + 0x1fc) & 1) && (*(u32 *)(o + 0x1fc) & 0x1000) &&
        o != src && *(u8 *)(o + 0x257) == 0 && !(*(u8 *)(o + 0x9ed) & 2) &&
        (g_unk0096058c == -1 || *(i8 *)(o + 0x9db) != g_unk0096058c) &&
        (g_unk00960590 == -1 || *(i8 *)(o + 0x9db) != g_unk00960590) &&
        !(((Unk637a70Info *)CInfo)[*(i8 *)(o + 0x9db)].f8 & 0x8800ULL) &&
        !(*(u8 *)(o + 0x1414) & 0x10) && Collection_Got(*(i16 *)(o + 0x15b0))) {
      NUVEC d;
      if (NuVecDistSqr((NUVEC *)(src + 0x5c), (NUVEC *)(o + 0x5c), &d) < 1.2f) {
        best = o;
        if (g_unk00ace07c == 0 ||
            *(i16 *)(o + 0x15b0) != *(i16 *)(g_unk00ace07c + 0x15b0)) {
          g_unk00ace07c = src;
          return o;
        }
      }
    }
  }
  g_unk00ace07c = src;
  return best;
}

// FUNCTION: LEGOBATMAN 0x00637be0
void ClearTakeOverObjectSys(void) {
  memset(g_unk00acde98, 0, 0x160);
  g_unk00ace068 = 0;
}

// FUNCTION: LEGOBATMAN 0x00637c00
void RegisterTakeOverObject(GameObject_s *obj_) {
  char *obj = (char *)obj_;
  if (!(*(u8 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x13c) & 0x80) &&
      (*(u32 *)(obj + 0x1f8) & 0x4000) &&
      !(((TagWorld00637c00 *)WORLD)->p12c->f64 & 0x100000)) {
    i32 v = ((TagWorld00637c00 *)WORLD)->p12c->b_d8;
    if (g_unk00ace068 < 8 && (*(u32 *)(obj + 0x1f8) & 0x400)) {
      i32 i;
      for (i = 0; i < g_unk00ace068; i++) {
        if (g_unk00acde98[i].obj == obj) {
          return;
        }
      }
      g_unk00acde98[i].obj = obj;
      char *p = *(char **)(obj + 0x294);
      if (p != 0 && *(char **)(p + 8) != 0) {
        NuStrNCpy(g_unk00acde98[i].name, *(char **)(p + 8), 16);
      }
      g_unk00acde98[i].w24 = *(u16 *)(obj + 0x15b0);
      g_unk00acde98[i].b26 = *(u8 *)(obj + 0x3c8);
      g_unk00acde98[i].b27 = v;
      g_unk00acde98[i].b28 = v;
      g_unk00ace068++;
    }
  }
}

extern u64 CharacterMaskAll;
extern i32 g_unk009604c0;
struct Unk00637cf0Area {
  char pad0[0x108];
  u64 mask;
};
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

#define takeoverobjects ((TakeOver00637e50 *)g_unk00acde98)

// FUNCTION: LEGOBATMAN 0x00637cf0
void FUN_00637cf0(void) {
  i32 index;
  i32 level;
  u8 character_index;
  GameObject_s *object;
  if (netclient != 0) {
    return;
  }
  level = ((TagWorld00637c00 *)WORLD)->p12c->b_d8;
  for (index = 0; index < g_unk00ace068; ++index) {
    object = takeoverobjects[index].object;
    if (object == NULL) {
      continue;
    }
    takeoverobjects[index].position = object->last_safe_position;
    takeoverobjects[index].heading = object->u246;
    if (object->p1158 != NULL && g_unk009604c0 != -1 &&
        object->p1158->b9db == g_unk009604c0 && object->b24c != -1 &&
        (Unk00637cf0Area *)g_unk00acaff8 != NULL &&
        ((Unk00637cf0Area *)g_unk00acaff8)->mask != 0 &&
        (((Unk00637cf0Area *)g_unk00acaff8)->mask == CharacterMaskAll ||
         ((character_index =
               (u8)Area_CharIDInCurrentList((i16)object->type15b0)) < 63 &&
          (((Unk00637cf0Area *)g_unk00acaff8)->mask &
           ((u64)1 << character_index)) != 0))) {
      takeoverobjects[index].contact_index =
          takeoverobjects[index].object->b24c;
    } else {
      takeoverobjects[index].contact_index = 0xff;
    }
    takeoverobjects[index].hitpoints =
        takeoverobjects[index].object->current_hp;
    if (takeoverobjects[index].hitpoints == 0 &&
        takeoverobjects[index].object->hitpoints != 0) {
      takeoverobjects[index].hitpoints =
          takeoverobjects[index].object->hitpoints;
    }
    takeoverobjects[index].current_level = (u8)level;
  }
}

struct nugspline_s;
struct DynPathInfo;
struct DynGroup;
struct PLAYERITEMTYPE_s;
struct AIPATHINFO;
GameObject_s *
AddDynamicCreature(i32 model, NUVEC *position, i32 angle, char *script_name,
                   struct AIPATHINFO_s *path_info_, DynGroup *group,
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

// FUNCTION: LEGOBATMAN 0x00637e50
void FUN_00637e50(i32 restore_progress) {
  if (netclient != 0)
    return;
  i32 level = ((TagWorld00637c00 *)WORLD)->p12c->b_d8;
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
          GameObject_s *candidate = (GameObject_s *)Obj;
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
        SnapCreaturePos(
            takeover[i].object, &controller->position, controller->u246,
            (AIPATHINFO_s *)((AIPATHINFO *)((char *)controller + 0x3e8)), 1);
        InitPlayerAI((GameObject_s *)controller);
        TakeOverGameObject(controller, takeover[i].object, 0, 1);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00638040
static void TagGetPoint(GameObject_s *object, nuvec_s *point, f32 height) {
  f32 lower;
  point->x = object->v80.x;
  point->z = object->v80.z;
  lower = object->collision_min.y;
  point->y = lower + (object->collision_max.y - lower) * height;
}

// Keeps TagGetPoint alive and static until its callers are in this file.
void Unk_InlineUser_00638040(GameObject_s **objects, nuvec_s *points, f32 h) {
  TagGetPoint(objects[0], &points[0], h);
  TagGetPoint(objects[1], &points[1], h);
}

// from saga-pc legoapi/tagging.cpp
// FUNCTION: LEGOBATMAN 0x00638080
void Tag_ResetTransfers(void) {
  Tag_Transfer[0].elapsed = Tag_TransferResetTimer;
  Tag_Transfer[1].elapsed = Tag_TransferResetTimer;
}

struct TagObjDef {
  char pad0[0x144];
  u32 flags;
};
struct TagObjInner {
  char pad0[0x24];
  TagObjDef *def;
};
struct TagObjList {
  char pad0[0xc];
  i32 *entries;
};
struct TagObj {
  char pad0[0x50];
  TagObjList *list;
  TagObjInner *inner;
};

extern i32 g_unk00960530;
extern i16 g_unk009619e8;

struct Unk006380a0Entry {
  void *src;
  nuvec_s pts[3];
  f32 r[3];
  f32 f34;
};
#define g_unk00acdff8 ((Unk006380a0Entry *)Tag_Transfer)
struct Unk006380a0Src {
  char pad0[0x80];
  f32 f80;
  char pad84[4];
  f32 f88;
  char pad8c[0x17c - 0x8c];
  f32 f17c;
  char pad180[8];
  f32 f188;
};
struct Unk006380a0Player {
  char pad0[0x24c];
  i8 b24c;
};

// FUNCTION: LEGOBATMAN 0x006380a0
void FUN_006380a0(Unk006380a0Src *s, Unk006380a0Player *p) {
  if (g_unk00ace070 & 2) {
    if (p->b24c == 0 || p->b24c == 1) {
      g_unk00acdff8[p->b24c].src = s;
      g_unk00acdff8[p->b24c].f34 = 0.0f;
      for (i32 i = 0; i < 3; i++) {
        g_unk00acdff8[p->b24c].r[i] =
            (f32)((f64)qrand() * 1.5259021893143654e-05 * 0.4f + 0.4f);
        f32 r = g_unk00acdff8[p->b24c].r[i];
        nuvec_s *pt = &g_unk00acdff8[p->b24c].pts[i];
        pt->x = s->f80;
        pt->z = s->f88;
        f32 a = s->f17c;
        pt->y = a + (s->f188 - a) * r;
      }
    }
  }
}

void AddVariableShotDebrisEffectTimed1(i32 effect, NUVEC *position, i32 count,
                                       f32 time, i16 z_rotation, i16 y_rotation,
                                       NUMTX *particle_orientation);
extern f32 FRAMETIME;

static inline void TagGetPoint(char *obj, NUVEC *out, f32 fraction) {
  out->x = *(f32 *)(obj + 0x80);
  out->z = *(f32 *)(obj + 0x88);
  f32 bottom = *(f32 *)(obj + 0x17c);
  out->y = (*(f32 *)(obj + 0x188) - bottom) * fraction + bottom;
}

// from saga-pc legoapi/tagging.cpp Tag_UpdateTransfers
// FUNCTION: LEGOBATMAN 0x006381c0
void FUN_006381c0(i32 effect0, i32 effect1, i32 count) {
  f32 phase;
  TAG_TRANSFER *transfer = Tag_Transfer;
  for (i32 player = 0; player < 2; ++player, ++transfer) {
    if (((char *)Player[player]) == 0) {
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
      TagGetPoint((char *)transfer->source, &from,
                  transfer->height_fraction[particle]);
      TagGetPoint((char *)Player[player], &to,
                  transfer->height_fraction[particle]);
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
void FUN_005cf760(char *obj, i32 type, i32 sfx);
void PlayGruntSfx(GameObject_s *object);

// FUNCTION: LEGOBATMAN 0x00638420
void FUN_00638420(char *obj, char *target) {
  u16 a = qrand();
  f32 s = (f32)((f64)qrand() * 1.5259021893143654e-05 * 0.09f + 0.01f);
  *(f32 *)(obj + 0x68) = NuSinApprox(a) * s;
  *(f32 *)(obj + 0x70) = NuSinApprox(a + 0x4000) * s;
  FUN_005cf760(obj, 0, -1);
  *(f32 *)(obj + 0x68) = 0.0f;
  *(u8 *)(obj + 0x9ed) |= 1;
  *(f32 *)(obj + 0x70) = 0.0f;
  *(char **)(obj + 0x11b8) = target;
  *(i32 *)(*(char **)(obj + 0x112c) + 4) = 0;
  *(i32 *)(*(char **)(obj + 0x112c) + 8) = 0;
  f32 h = *(f32 *)(target + 0x194);
  if ((*(u32 *)(*(char **)(*(char **)(target + 0x54) + 0x24) + 0x144) &
       0x20000000) &&
      g_unk00960530 != -1 && *(i8 *)(target + 0x9db) == g_unk00960530) {
    h += g_unk0096549c;
    PlayGruntSfx((GameObject_s *)target);
  }
  h -= *(f32 *)(obj + 0x1a0);
  h += 0.1f;
  Unk00638420Inner *c = *(Unk00638420Inner **)(*(char **)(obj + 0x54) + 0x24);
  if (h > c->fc8) {
    *(f32 *)(obj + 0x6c) = NuFsqrt((f32)(c->fb8 * -2.0 * h));
  }
}

// FUNCTION: LEGOBATMAN 0x00638560
void FUN_00638560(char *target) {
  if (target != 0 && (*(u8 *)(target + 0x140f) & 1) == 0) {
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++) {
      char *o = ((char *)Obj) + i * 0x1648;
      if (o != 0 && (*(u8 *)(o + 0x1580) & 8) == 0) {
        u32 f = *(u32 *)(o + 0x1fc);
        if ((f & 1) != 0 && (f & 0x1000) != 0 &&
            *(char **)(o + 0x115c) == target) {
          *(char **)(o + 0x115c) = 0;
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006385d0
i32 TagHasEntry(TagObj *obj) {
  if (g_unk00960530 != -1 && (obj->inner->def->flags & 0x20000000) &&
      g_unk009619e8 != -1 && obj->list->entries[g_unk009619e8] != 0) {
    return 1;
  }
  return 0;
}

struct nupad_s;
void NewRumble(nupad_s *pad, f32 strength, i32 frames);
f32 AnimDuration(i32 a, i32 b, f32 c, f32 d, i32 e);
// FUNCTION: LEGOBATMAN 0x00638620
i32 FUN_00638620(char *obj, char *player) {
  if (!TagHasEntry((TagObj *)obj)) {
    return 0;
  }
  if (player != 0) {
    NewRumble(**(nupad_s ***)(player + 0x112c), 0.6f, 0);
  }
  *(u8 *)(obj + 0x9db) = (u8)g_unk00960530;
  *(i16 *)(obj + 0x9d0) = g_unk009619e8;
  *(f32 *)(obj + 0x998) = AnimDuration(*(i16 *)(obj + 0x15b0),
                                       *(i16 *)(obj + 0x9d0), 0.0f, 0.0f, 1);
  *(u32 *)(obj + 0x9e4) &= 0xffffffbf;
  *(f32 *)(obj + 0x98c) = 0.0f;
  if (g_unk00ace080 != 0) {
    g_unk00ace080(obj);
  }
  return 1;
}

extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x00960e4c
extern i32 g_unk00960e4c;
void ReleaseTakeOver(GameObject_s *obj, i32 a);
void Hint_SetComplete(i32 id);

// FUNCTION: LEGOBATMAN 0x006386f0
void FUN_006386f0(char *obj, i32 flag) {
  if (g_unk00960530 != -1 && *(i8 *)(obj + 0x9db) == g_unk00960530) {
    i32 playing = 0;
    f32 *p =
        AnimPlaying((ANIMPACKET_s *)(obj + 8), *(i16 *)(obj + 0x9d0), 1, 0);
    if (p != 0) {
      f64 d = *p;
      if (AnimListFrame(*(CHARACTERMODEL_s **)(obj + 0x50),
                        *(i16 *)(obj + 0x9d0), 0) <= d) {
        playing = 1;
      }
    }
    f32 t = FRAMETIME + *(f32 *)(obj + 0x98c);
    *(f32 *)(obj + 0x98c) = t;
    if ((t >= *(f32 *)(obj + 0x998) &&
         (*(i8 *)(obj + 0x9db) = -1, !(*(u32 *)(obj + 0x9e4) & 0x40))) ||
        playing) {
      i32 idx = *(i8 *)(obj + 0x24c);
      *(u32 *)(obj + 0x9e4) |= 0x40;
      ReleaseTakeOver((GameObject_s *)obj, 1);
      if (idx != -1) {
        char *pl = (char *)Player[idx];
        if (pl != 0 && g_unk0096049c != -1 &&
            *(i8 *)(pl + 0x9db) == g_unk0096049c) {
          i32 a = *(u16 *)(pl + 0x5a);
          char *q = *(char **)(pl + 0x54);
          *(f32 *)(pl + 0x68) =
              NuSinApprox(a) * *(f32 *)(*(char **)(q + 0x24) + 0xb0);
          *(f32 *)(pl + 0x70) =
              NuSinApprox(a + 0x4000) * *(f32 *)(*(char **)(q + 0x24) + 0xb0);
          *(f32 *)(pl + 0x133c) = 0.0f;
          Hint_SetComplete(g_unk00960e4c);
        }
      }
    }
  } else if (*(u8 *)(obj + 0x9db) == 0xff && flag != 0) {
    FUN_00638620(obj, *(char **)(obj + 0x1158));
  }
}

// GLOBAL: LEGOBATMAN 0x00960e44
extern i32 g_unk00960e44;
// GLOBAL: LEGOBATMAN 0x00960e48
extern i32 g_unk00960e48;

// Whether a player on a takeover can use the sound effect *sfx.
// FUNCTION: LEGOBATMAN 0x00638860
i32 FUN_00638860(i16 *sfx) {
  for (i32 i = 0; i < 8; i++) {
    char *obj = (char *)Player[i];
    if (obj != 0 && (*(u8 *)(obj + 0x1fc) & 0x80) &&
        *(i32 *)(obj + 0x1158) != 0) {
      char *info = *(char **)(obj + 0x54);
      if (*(u32 *)(info + 4) & 0x40000000) {
        char *data = *(char **)(info + 0x24);
        if ((*(u32 *)(data + 0x144) & 0x20000000) && *sfx == g_unk00960e4c) {
          return 1;
        }
        if ((*(u32 *)(data + 0x148) & 0x1000) &&
            (*sfx == g_unk00960e44 ||
             (*sfx == g_unk00960e48 && (*(u32 *)(data + 0x13c) & 0x4000000)))) {
          return 1;
        }
      }
    }
  }
  return 0;
}

struct Unk638900Ent {
  f32 x, m, y;
  f32 pad[13];
};

struct Unk638900Tab {
  char pad0[0x14];
  i32 present[20];
};

struct Unk638900World {
  char pad0[0x130];
  char *area;
  char pad134[0x2b04 - 0x134];
  char *items;
};

// GLOBAL: LEGOBATMAN 0x00960c98
extern ADDGAMEMSG AddGameMsg_Default;
// GLOBAL: LEGOBATMAN 0x009631b0
extern i32 g_unk009631b0;
// GLOBAL: LEGOBATMAN 0x009631ac
extern i32 g_unk009631ac;
// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 VehicleArea;
// GLOBAL: LEGOBATMAN 0x009604c0
extern i32 g_unk009604c0;
// GLOBAL: LEGOBATMAN 0x00943810
extern f32 MissionPlayerIconSize;
// GLOBAL: LEGOBATMAN 0x00a95800
extern char *g_unk00a95800;
struct CHARACTERDATA;
// GLOBAL: LEGOBATMAN 0x00acb81c
extern CHARACTERDATA *CDataList;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG_s *message);

// FUNCTION: LEGOBATMAN 0x00638900
void FUN_00638900(char *o, i32 alpha) {
  ADDGAMEMSG msg;
  Unk638900World *world = (Unk638900World *)WorldInfo_CurrentlyActive();
  nuvec_s pos;
  f32 half;
  nuvec_s hi, lo;
  nuvec_s sum;
  f32 factor, inv;
  u32 red, green, blue;
  u32 id;
  i32 n;
  msg = AddGameMsg_Default;
  factor = (*(char **)((char *)world + 0x130) != 0
                ? *(f32 *)(*(char **)((char *)world + 0x130) + 0xb8)
                : 1.0f) *
           2.0f;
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
  msg.position = (nuvec_s *)&pos;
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
    msg.icon = *(i16 *)((char *)CDataList + *(i16 *)(o + 0x15b0) * 0x48 + 0x16);
    if (msg.icon != -1) {
      msg.special =
          (nuhspecial_s *)(*(char **)((char *)world + 0x2b04) + msg.icon * 16);
      AddGameMsg(&msg);
    }
  }
  {
    msg.icon = (i16)id;
    if (msg.icon != -1) {
      msg.special =
          (nuhspecial_s *)(*(char **)((char *)world + 0x2b04) + msg.icon * 16);
      AddGameMsg(&msg);
    }
  }
}
