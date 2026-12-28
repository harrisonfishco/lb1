// gameapi/unk_006410f0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "unk_006410f0.h"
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
#include "gamepads_unk.h"
#include "lighting_unk.h"
#include "timer_unk.h"
#include <stdio.h>
#include <string.h>

extern SuitRouteList g_unk00965a68;

// GLOBAL: LEGOBATMAN 0x00965a14
SuitRouteList *g_itemTable = &g_unk00965a68;
// GLOBAL: LEGOBATMAN 0x00965a18
SuitRouteItemData g_unk00965a18[1] = {{{"?", "?", "?"}, {0}, "??", -1}};
// GLOBAL: LEGOBATMAN 0x00965a68
SuitRouteList g_unk00965a68 = {(SuitRouteRecord *)g_unk00965a18, 1};
// GLOBAL: LEGOBATMAN 0x00966474
i32 g_unk00966474 = -1;
// GLOBAL: LEGOBATMAN 0x00966478
i32 g_unk00966478 = -1;
// GLOBAL: LEGOBATMAN 0x00ad0c0c
i32 g_unk00ad0c0c = 0;
// GLOBAL: LEGOBATMAN 0x00ad0c10
u32 *g_unk00ad0c10 = 0;
// GLOBAL: LEGOBATMAN 0x00ad0c18
nuhspecial_s snake_hspecials[3];
// GLOBAL: LEGOBATMAN 0x00ad0c40
SnakeBody_s snakebodies[4];

// FUNCTION: LEGOBATMAN 0x006410f0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct ItemTable {
  char *items;
  i32 count;
};

struct Item {
  char pad0[0x14];
  u32 flags;
  char pad18[0x48 - 0x18];
  i16 id0;
  i16 id1;
  char pad4c[4];
};
// GLOBAL: LEGOBATMAN 0x00aca450
extern u32 g_itemMask;

extern i32 CharIDFromName(char *name);

// FUNCTION: LEGOBATMAN 0x00641110
void Unk_InitItemTable(char *items, i32 count) {
  if (items != 0 && count >= 1) {
    ((ItemTable *)g_itemTable)->items = items;
    ((ItemTable *)g_itemTable)->count = count;
    if (((ItemTable *)g_itemTable)->count > 0x20) {
      ((ItemTable *)g_itemTable)->count = 0x20;
    }
    for (i32 i = 0; i < ((ItemTable *)g_itemTable)->count; i++) {
      char *it = ((ItemTable *)g_itemTable)->items + i * 0x50;
      *(u8 *)(((ItemTable *)g_itemTable)->items + i * 0x50 + 0x4c) = (u8)i;
      *(i16 *)(((ItemTable *)g_itemTable)->items + i * 0x50 + 0x48) =
          (i16)CharIDFromName(
              *(char **)(((ItemTable *)g_itemTable)->items + i * 0x50));
      *(i16 *)(((ItemTable *)g_itemTable)->items + i * 0x50 + 0x4a) =
          (i16)CharIDFromName(
              *(char **)(((ItemTable *)g_itemTable)->items + i * 0x50 + 4));
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006411c0
i32 Unk_FindItemIndex(char *item) {
  ItemTable *t = (ItemTable *)g_itemTable;
  i32 count = t->count;
  i32 i = 0;
  char *p;
  if (count > 0) {
    p = t->items;
    do {
      if (p == item)
        return i;
      i++;
      p += 0x50;
    } while (i < count);
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x006411f0
char *Unk_FindItemByByte19(char key) {
  ItemTable *t = (ItemTable *)g_itemTable;
  i32 count = t->count;
  i32 i = 0;
  char *p;
  if (count > 0) {
    char *items = t->items;
    p = items + 0x19;
    do {
      if (*p == key)
        return items + i * 0x50;
      i++;
      p += 0x50;
    } while (i < count);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00641230
char *Unk_FindItemByIdsMask(i32 id, u32 mask) {
  ItemTable *t = (ItemTable *)g_itemTable;
  for (i32 i = 0; i < t->count; i++) {
    Item *p;
    if (id == -1 || (p = &((Item *)t->items)[i])->id0 == id || p->id1 == id) {
      if ((((Item *)((ItemTable *)g_itemTable)->items)[i].flags & mask) ==
          mask) {
        return (char *)&((Item *)t->items)[i];
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006412a0
char *Unk_FindItemByIds(i32 id) {
  ItemTable *t = (ItemTable *)g_itemTable;
  i32 i;
  i32 count = t->count;
  char *items;
  char *p;
  i = 0;
  if (count > 0) {
    items = t->items;
    p = items + 0x4a;
    do {
      if (*(i16 *)(p - 2) == id || *(i16 *)p == id) {
        return items + i * 0x50;
      }
      i++;
      p += 0x50;
    } while (i < count);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006412f0
void Unk_006412f0(void) {
  g_itemMask = 0xffffffff;
  if (g_unk00ad0c10)
    *g_unk00ad0c10 = 0xffffffff;
}

// FUNCTION: LEGOBATMAN 0x00641310
i32 Unk_ItemMaskTest(char *item) {
  i32 i = Unk_FindItemIndex(item);
  if (i < 0)
    return 0;
  return (g_itemMask & (1u << i)) != 0;
}

// FUNCTION: LEGOBATMAN 0x00641360
char *Suits_CollectedFlags(u32 mask) {
  i32 i = 0;
  i32 count = ((ItemTable *)g_itemTable)->count;
  if (count > 0) {
    u32 bits = *g_unk00ad0c10;
    i32 off = 0;
    do {
      if ((bits & (1 << i)) &&
          (mask & *(u32 *)(((ItemTable *)g_itemTable)->items + off + 0x14)) ==
              mask)
        return ((ItemTable *)g_itemTable)->items + i * 0x50;
      i++;
      off += 0x50;
    } while (i < count);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006413c0
char *Unk_NextItem(char *obj) {
  return ((ItemTable *)g_itemTable)->items +
         ((*(u8 *)(obj + 0x4c) + 1) % ((ItemTable *)g_itemTable)->count) * 0x50;
}

// FUNCTION: LEGOBATMAN 0x006413e0
char *Unk_FindItemByIdReverse(i32 id, i32 useMask) {
  ItemTable *t = (ItemTable *)g_itemTable;
  i32 i = t->count - 1;
  if (i >= 0) {
    i32 off = i * 0x50;
    do {
      if (!useMask || (g_itemMask & (1 << i))) {
        char *p = t->items + off;
        if (*(i16 *)(p + 0x48) == id || *(i16 *)(p + 0x4a) == id)
          return t->items + i * 0x50;
      }
      i--;
      off -= 0x50;
    } while (i >= 0);
  }
  return 0;
}

struct Unk641450Inner {
  char pad0[0x4c];
  u8 b4c;
};
struct Unk641450Obj {
  char pad0[0x1fc];
  u32 f1fc;
  char pad1[0x1144 - 0x200];
  Unk641450Inner *inner;
  char pad2[0x15b0 - 0x1148];
  i16 s15b0;
};
void Hint_SetComplete(i32 id);
extern i32 g_unk00960db0;
extern i32 g_unk00960db4;

// FUNCTION: LEGOBATMAN 0x00641450
void FUN_00641450(Unk641450Obj *o) {
  if (o->f1fc & 0x80) {
    if (g_unk00ad0c0c == 0) {
      g_unk00ad0c0c = 1;
      g_unk00966474 = o->inner->b4c;
      g_unk00966478 = o->s15b0;
    } else if (o->inner && g_unk00ad0c0c == 1 &&
               o->inner->b4c != g_unk00966474) {
      g_unk00ad0c0c = 2;
    }
    if (g_unk00ad0c0c == 1) {
      Hint_SetComplete(g_unk00960db0);
    } else if (g_unk00ad0c0c == 2) {
      Hint_SetComplete(g_unk00960db4);
    }
  }
}

struct Unk641500Inner {
  char pad0[0x14];
  u32 mask;
};
struct Unk641500Player {
  char pad0[0x80];
  f32 pos[3];
  char pad8c[0x1fc - 0x8c];
  u32 flags;
  char pad200[0x257 - 0x200];
  u8 b257;
  char pad258[0x1144 - 0x258];
  Unk641500Inner *inner;
  char pad1148[0x15b0 - 0x1148];
  u16 s15b0;
};
struct GameObject_s;
extern GameObject_s *Player[8];

// FUNCTION: LEGOBATMAN 0x00641500
static i32 FindPlayerWithMask(u32 mask) {
  for (i32 i = 0; i < 8; i++) {
    Unk641500Player *p = (Unk641500Player *)Player[i];
    u32 flags;
    if (p != 0 && ((flags = p->flags) & 0x1000) != 0 && p->b257 == 0 &&
        (flags & 0x80) != 0 && p->inner != 0 &&
        (p->inner->mask & mask) == mask) {
      FUN_00641450((Unk641450Obj *)Player[i]);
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

struct Unk641560Det {
  char pad0[0x24];
  Unk641500Player *owner;
};
struct Unk641560Gizmo {
  char pad0[0x58];
  f32 pos[3];
  char pad64[0xa0 - 0x64];
  u32 fa0;
  u32 fa4;
  char pada8[0x12c - 0xa8];
};

// GLOBAL: LEGOBATMAN 0x00960e6c
extern i32 g_unk00960e6c;
// GLOBAL: LEGOBATMAN 0x00960e70
extern i32 g_unk00960e70;
// GLOBAL: LEGOBATMAN 0x00960e74
extern i32 g_unk00960e74;
// GLOBAL: LEGOBATMAN 0x00960e78
extern i32 g_unk00960e78;
// GLOBAL: LEGOBATMAN 0x00960e7c
extern i32 g_unk00960e7c;
// GLOBAL: LEGOBATMAN 0x00960e80
extern i32 g_unk00960e80;
// GLOBAL: LEGOBATMAN 0x00960e84
extern i32 g_unk00960e84;
// GLOBAL: LEGOBATMAN 0x00960ecc
extern i32 g_unk00960ecc;
// GLOBAL: LEGOBATMAN 0x00960e68
extern i32 g_unk00960e68;
// GLOBAL: LEGOBATMAN 0x00960dbc
extern i32 g_unk00960dbc;
// GLOBAL: LEGOBATMAN 0x00936438
extern i16 id_PENGUIN;

// FUNCTION: LEGOBATMAN 0x00641560
i32 FUN_00641560(i16 *id) {
  i32 count;
  char *world = (char *)WorldInfo_CurrentlyActive();
  Unk641560Gizmo *gizmos = *(Unk641560Gizmo **)(world + 0x5230);
  if (*id == g_unk00960e6c) {
    return FindPlayerWithMask(0x20);
  }
  if (*id == g_unk00960e70) {
    return FindPlayerWithMask(2);
  }
  if (*id == g_unk00960e74) {
    return FindPlayerWithMask(1);
  }
  if (*id == g_unk00960e78) {
    return FindPlayerWithMask(8);
  }
  if (*id == g_unk00960e7c) {
    return FindPlayerWithMask(0x10);
  }
  if (*id == g_unk00960e80) {
    return FindPlayerWithMask(0x40);
  }
  if (*id == g_unk00960e84) {
    return FindPlayerWithMask(0x80);
  }
  if (*id == g_unk00960ecc || *id == g_unk00960e68) {
    for (i32 i = 0; i < *(i32 *)(world + 0x5228); i++) {
      Unk641560Gizmo *g = &gizmos[i];
      if (!(g->fa0 & 1) && (g->fa0 & 0x4000) && (g->fa0 & 0x800000) &&
          (g->fa0 & 0x8000) && (g->fa4 & 2) && !(g->fa4 & 0x180e9)) {
        for (i32 j = 0; j < 8; j++) {
          Unk641500Player *p = (Unk641500Player *)Player[j];
          if (p != 0 && (p->flags & 0x1000) && p->b257 == 0 &&
              (p->flags & 0x80)) {
            if ((*id == g_unk00960ecc && p->s15b0 == (u16)id_PENGUIN) ||
                (*id == g_unk00960e68 && p->inner != 0 &&
                 (p->inner->mask & 4))) {
              if (NuVecDistSqr((nuvec_s *)g->pos, (nuvec_s *)p->pos, 0) <
                  2.25f) {
                if (((Unk641500Player *)Player[j])->inner != 0) {
                  FUN_00641450((Unk641450Obj *)Player[j]);
                }
                return 1;
              }
            }
          }
        }
      }
    }
  } else if (*id == g_unk00960dbc) {
    Unk641560Det *det = (Unk641560Det *)DetonatorSys_GetList(&count);
    if (det != 0) {
      for (i32 j = 0; j < 8; j++) {
        Unk641500Player *p = (Unk641500Player *)Player[j];
        if (p != 0 && (p->flags & 0x1000) && p->b257 == 0 &&
            (p->flags & 0x80) && det->owner == p && p->inner != 0 &&
            (p->inner->mask & 4)) {
          return 1;
        }
      }
    }
  }
  if (g_unk00ad0c0c == 1) {
    for (i32 j = 0; j < 8; j++) {
      Unk641500Player *p = (Unk641500Player *)Player[j];
      if (p != 0 && (p->flags & 0x1000) && p->b257 == 0 && (p->flags & 0x80)) {
        FUN_00641450((Unk641450Obj *)p);
      }
    }
  }
  return 0;
}
