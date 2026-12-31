// gameapi/unk_006410c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "unk_006410c0.h"
#include "../batman/pcsettings_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nu3d/nucamera.h"
#include "../nu2api/nu3d/nulightstate_unk.h"
#include "../nu2api/nu3d/nurndrlibscene.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec4.h"
#include "../nu2api/numath/nuvec_api.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gamecamera_unk.h"
#include "gameobject1144_unk.h"
#include "gameobject_unk.h"
#include "gamepads_unk.h"
#include "lighting_unk.h"
#include "timer_unk.h"
#include <stdio.h>
#include <string.h>

extern SUITTABLE_s g_unk00964a68;

SUITTABLE_s *g_itemTable = &g_unk00964a68;
extern SUIT_s g_unk00964a18[1];
extern SUITTABLE_s g_unk00964a68;
extern i32 g_unk00965474;
extern i32 g_unk00965478;
i32 g_unk00acfc0c = 0;
u32 *g_unk00acfc10 = 0;
nuhspecial_s snake_hspecials[3] = {0};
SnakeBody_s snakebodies[4] = {0};

static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

extern u32 g_itemMask;

extern i32 CharIDFromName(char *name);

void Unk_InitItemTable(SUIT_s *items, i32 count) {
  if (items != 0 && count >= 1) {
    g_itemTable->items = items;
    g_itemTable->count = count;
    if (g_itemTable->count > 0x20) {
      g_itemTable->count = 0x20;
    }
    for (i32 i = 0; i < g_itemTable->count; i++) {
      SUIT_s *it = &g_itemTable->items[i];
      g_itemTable->items[i].b4c = (u8)i;
      g_itemTable->items[i].character_id =
          (i16)CharIDFromName(g_itemTable->items[i].character);
      g_itemTable->items[i].other_character_id =
          (i16)CharIDFromName(g_itemTable->items[i].other_character);
    }
  }
}

i32 Unk_FindItemIndex(SUIT_s *item) {
  SUITTABLE_s *t = g_itemTable;
  i32 count = t->count;
  i32 i = 0;
  SUIT_s *p;
  if (count > 0) {
    p = t->items;
    do {
      if (p == item)
        return i;
      i++;
      p++;
    } while (i < count);
  }
  return -1;
}

SUIT_s *Unk_FindItemByByte19(char key) {
  SUITTABLE_s *t = g_itemTable;
  i32 count = t->count;
  i32 i = 0;
  char *p;
  if (count > 0) {
    SUIT_s *items = t->items;
    p = &items->key;
    do {
      if (*p == key)
        return items + i;
      i++;
      p += sizeof(SUIT_s);
    } while (i < count);
  }
  return 0;
}

SUIT_s *Unk_FindItemByIdsMask(i32 id, u32 mask) {
  SUITTABLE_s *t = g_itemTable;
  for (i32 i = 0; i < t->count; i++) {
    SUIT_s *p;
    if (id == -1 || (p = &t->items[i])->character_id == id ||
        p->other_character_id == id) {
      if ((g_itemTable->items[i].flags14 & mask) == mask) {
        return &t->items[i];
      }
    }
  }
  return 0;
}

SUIT_s *Unk_FindItemByIds(i32 id) {
  SUITTABLE_s *t = g_itemTable;
  i32 i;
  i32 count = t->count;
  SUIT_s *items;
  char *p;
  i = 0;
  if (count > 0) {
    items = t->items;
    p = (char *)&items->other_character_id;
    do {
      if (*(i16 *)(p - 2) == id || *(i16 *)p == id) {
        return items + i;
      }
      i++;
      p += sizeof(SUIT_s);
    } while (i < count);
  }
  return 0;
}

void Unk_006412c0(void) {
  g_itemMask = 0xffffffff;
  if (g_unk00acfc10)
    *g_unk00acfc10 = 0xffffffff;
}

i32 Unk_ItemMaskTest(SUIT_s *item) {
  i32 i = Unk_FindItemIndex(item);
  if (i < 0)
    return 0;
  return (g_itemMask & (1u << i)) != 0;
}

SUIT_s *Suits_CollectedFlags(u32 mask) {
  i32 i = 0;
  i32 count = g_itemTable->count;
  if (count > 0) {
    u32 bits = *g_unk00acfc10;
    i32 off = 0;
    do {
      if ((bits & (1 << i)) &&
          (mask & *(u32 *)((char *)g_itemTable->items + off + 0x14)) == mask)
        return g_itemTable->items + i;
      i++;
      off += 0x50;
    } while (i < count);
  }
  return 0;
}

SUIT_s *Unk_NextItem(SUIT_s *obj) {
  return g_itemTable->items + ((obj->b4c + 1) % g_itemTable->count);
}

SUIT_s *Unk_FindItemByIdReverse(i32 id, i32 useMask) {
  SUITTABLE_s *t = g_itemTable;
  i32 i = t->count - 1;
  if (i >= 0) {
    i32 off = i * 0x50;
    do {
      if (!useMask || (g_itemMask & (1 << i))) {
        SUIT_s *p = (SUIT_s *)((char *)t->items + off);
        if (p->character_id == id || p->other_character_id == id)
          return t->items + i;
      }
      i--;
      off -= 0x50;
    } while (i >= 0);
  }
  return 0;
}

void Hint_SetComplete(i32 id);
extern i32 g_unk0095fdb0;
extern i32 g_unk0095fdb4;

void FUN_00641420(GameObject_s *o) {
  if (o->flags1fc & 0x80) {
    if (g_unk00acfc0c == 0) {
      g_unk00acfc0c = 1;
      g_unk00965474 = o->p1144->b4c;
      g_unk00965478 = o->character_id;
    } else if (o->p1144 && g_unk00acfc0c == 1 &&
               o->p1144->b4c != g_unk00965474) {
      g_unk00acfc0c = 2;
    }
    if (g_unk00acfc0c == 1) {
      Hint_SetComplete(g_unk0095fdb0);
    } else if (g_unk00acfc0c == 2) {
      Hint_SetComplete(g_unk0095fdb4);
    }
  }
}

struct GameObject_s;
extern GameObject_s *Player[8];

static i32 FindPlayerWithMask(u32 mask) {
  for (i32 i = 0; i < 8; i++) {
    GameObject_s *p = (GameObject_s *)Player[i];
    u32 flags;
    if (p != 0 && ((flags = p->flags1fc) & 0x1000) != 0 && (u8)p->b257 == 0 &&
        (flags & 0x80) != 0 && p->p1144 != 0 &&
        ((u32)p->p1144->flags14 & mask) == mask) {
      FUN_00641420((GameObject_s *)Player[i]);
      return 1;
    }
  }
  return 0;
}

struct WORLDINFO_s;
struct DETONATOR_s;
struct nuvec_s;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
DETONATOR_s *DetonatorSys_GetList(i32 *count);

struct Unk641530Det {
  char pad0[0x24];
  GameObject_s *owner;
};
struct Unk641530Gizmo {
  char pad0[0x58];
  f32 pos[3];
  char pad64[0xa0 - 0x64];
  u32 fa0;
  u32 fa4;
  char pada8[0x12c - 0xa8];
};

extern i32 g_unk0095fe6c;
extern i32 g_unk0095fe70;
extern i32 g_unk0095fe74;
extern i32 g_unk0095fe78;
extern i32 g_unk0095fe7c;
extern i32 g_unk0095fe80;
extern i32 g_unk0095fe84;
extern i32 g_unk0095fecc;
extern i32 g_unk0095fe68;
extern i32 g_unk0095fdbc;
extern i16 id_PENGUIN;

i32 FUN_00641530(i16 *id) {
  i32 count;
  char *world = (char *)WorldInfo_CurrentlyActive();
  Unk641530Gizmo *gizmos = *(Unk641530Gizmo **)(world + 0x5230);
  if (*id == g_unk0095fe6c) {
    return FindPlayerWithMask(0x20);
  }
  if (*id == g_unk0095fe70) {
    return FindPlayerWithMask(2);
  }
  if (*id == g_unk0095fe74) {
    return FindPlayerWithMask(1);
  }
  if (*id == g_unk0095fe78) {
    return FindPlayerWithMask(8);
  }
  if (*id == g_unk0095fe7c) {
    return FindPlayerWithMask(0x10);
  }
  if (*id == g_unk0095fe80) {
    return FindPlayerWithMask(0x40);
  }
  if (*id == g_unk0095fe84) {
    return FindPlayerWithMask(0x80);
  }
  if (*id == g_unk0095fecc || *id == g_unk0095fe68) {
    for (i32 i = 0; i < *(i32 *)(world + 0x5228); i++) {
      Unk641530Gizmo *g = &gizmos[i];
      if (!(g->fa0 & 1) && (g->fa0 & 0x4000) && (g->fa0 & 0x800000) &&
          (g->fa0 & 0x8000) && (g->fa4 & 2) && !(g->fa4 & 0x180e9)) {
        for (i32 j = 0; j < 8; j++) {
          GameObject_s *p = (GameObject_s *)Player[j];
          if (p != 0 && (p->flags1fc & 0x1000) && (u8)p->b257 == 0 &&
              (p->flags1fc & 0x80)) {
            if ((*id == g_unk0095fecc &&
                 (u16)p->character_id == (u16)id_PENGUIN) ||
                (*id == g_unk0095fe68 && p->p1144 != 0 &&
                 ((u32)p->p1144->flags14 & 4))) {
              if (NuVecDistSqr((nuvec_s *)g->pos, &p->collision_position, 0) <
                  2.25f) {
                if (((GameObject_s *)Player[j])->p1144 != 0) {
                  FUN_00641420((GameObject_s *)Player[j]);
                }
                return 1;
              }
            }
          }
        }
      }
    }
  } else if (*id == g_unk0095fdbc) {
    Unk641530Det *det = (Unk641530Det *)DetonatorSys_GetList(&count);
    if (det != 0) {
      for (i32 j = 0; j < 8; j++) {
        GameObject_s *p = (GameObject_s *)Player[j];
        if (p != 0 && (p->flags1fc & 0x1000) && (u8)p->b257 == 0 &&
            (p->flags1fc & 0x80) && det->owner == p && p->p1144 != 0 &&
            ((u32)p->p1144->flags14 & 4)) {
          return 1;
        }
      }
    }
  }
  if (g_unk00acfc0c == 1) {
    for (i32 j = 0; j < 8; j++) {
      GameObject_s *p = (GameObject_s *)Player[j];
      if (p != 0 && (p->flags1fc & 0x1000) && (u8)p->b257 == 0 &&
          (p->flags1fc & 0x80)) {
        FUN_00641420((GameObject_s *)p);
      }
    }
  }
  return 0;
}
