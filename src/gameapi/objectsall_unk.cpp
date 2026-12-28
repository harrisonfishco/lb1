// gameapi/objectsall_unk.cpp: placed by tools/new.py; file name unproven.

#include <string.h>

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"

#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/nuhspecial.h"

struct LEVELOBJECT;
struct SC_LEVELSAVE;
// GLOBAL: LEGOBATMAN 0x00963198
extern i32 LEVOBJREF_FIRSTOBJ;
// GLOBAL: LEGOBATMAN 0x0096319c
extern i32 LEVOBJREF_LASTOBJ;
// GLOBAL: LEGOBATMAN 0x009631a0
extern i32 LEVOBJREF_FIRSTREFOBJ;
// GLOBAL: LEGOBATMAN 0x009631a4
extern i32 LEVOBJREF_LASTREFOBJ;

// GLOBAL: LEGOBATMAN 0x00aca8dc
LEVELOBJECT *ObjTabList = 0;
// GLOBAL: LEGOBATMAN 0x00aca8e0
i32 LEVELOBJECTCOUNT = 0;
// GLOBAL: LEGOBATMAN 0x00aca8e4
static i32 LEVELOBJECTMAX = 0;
// GLOBAL: LEGOBATMAN 0x00aca8e8
i32 EXTRALEVELOBJECTCOUNT = 0;
// GLOBAL: LEGOBATMAN 0x00aca8ec
char *ExtraLevelObject_NameTable = 0;
// GLOBAL: LEGOBATMAN 0x00aca8f0
i32 ExtraLevelObject_NameTableSize = 0;
// GLOBAL: LEGOBATMAN 0x00aca8f4
i32 ExtraLevelObject_NameTableIndex = 0;
// GLOBAL: LEGOBATMAN 0x00aca8f8
i32 g_unk00aca8f8 = 0;
// GLOBAL: LEGOBATMAN 0x00aca8fc
SC_LEVELSAVE *g_unk00aca8fc = 0;
// GLOBAL: LEGOBATMAN 0x00aca900
i32 g_unk00aca900 = 0;
// GLOBAL: LEGOBATMAN 0x00aca904
i32 dat_00aca904 = 0;
// GLOBAL: LEGOBATMAN 0x00aca908
i32 g_unk00aca908 = 0;

struct LevelObjectDef0060ea60 {
  i8 kind;
  char *name;
};

struct LevelObject0060ea60 {
  nuhspecial_s special;
  char pad0c[2];
  u8 active;
  char pad0f;
};

struct AreaData0060ea60 {
  char pad0[0x7c];
  u32 flags;
};

struct World0060ea60 {
  char pad0[0x104];
  u32 giz_buffer; // 0x104
  char pad108[0x130 - 0x108];
  AreaData0060ea60 *area; // 0x130
  char pad134[0x140 - 0x134];
  nugscn_s *gscn; // 0x140
  char pad144[0x2978 - 0x144];
  nugscn_s *icons_gscn; // 0x2978
  char pad297c[0x2b04 - 0x297c];
  LevelObject0060ea60 *lev_objs; // 0x2b04
};
// GLOBAL: LEGOBATMAN 0x00acb820
extern i32 CHARCOUNT;
// GLOBAL: LEGOBATMAN 0x00a958c8
extern nugscn_s *area_scene;
// GLOBAL: LEGOBATMAN 0x00a958cc
extern nugscn_s *big_icon_scene;
// GLOBAL: LEGOBATMAN 0x00a958b4
extern nugscn_s *g_unk00a958b4;
// GLOBAL: LEGOBATMAN 0x00a958c4
extern nugscn_s *vehicle_scene;
// GLOBAL: LEGOBATMAN 0x00a958ac
extern nugscn_s *things_scene;

nugscn_s *IconScene_FindById(i32 id);
int NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 flags);
int NuSpecialExistsFn(nuhspecial_s *sp);
extern "C" void NuSpecialSetVisibility(nuhspecial_s *sp, i32 visible);
int NuStrICmp(const char *a, const char *b);
void Unk_0060d010(...);

i32 NuSpecialGetInstanceix(nuhspecial_s *handle);

typedef struct LEVELOBJECT {
  u8 kind;
  u8 pad_01;
  u16 reflection;
  char *name;
} LEVELOBJECT;

// GLOBAL: LEGOBATMAN 0x00aca8e0
extern i32 LEVELOBJECTCOUNT;
// GLOBAL: LEGOBATMAN 0x00aca8dc
extern LEVELOBJECT *ObjTabList;

extern "C" i32 FindPlatInst(i32 instance);

// FUNCTION: LEGOBATMAN 0x0060e8e0
// LEVELOBJECTMAX is a file static (Mac: local bss); as an extern its store
// was scheduled the same wherever it stood.
void LevelObjects_InitForGame(LEVELOBJECT *tab, VARIPTR *buf, VARIPTR *buf_end,
                              i32 max, i32 name_table_size) {
  LEVOBJREF_FIRSTOBJ = -1;
  LEVOBJREF_LASTOBJ = -1;
  LEVOBJREF_FIRSTREFOBJ = -1;
  LEVOBJREF_LASTREFOBJ = -1;
  LEVELOBJECTMAX = max;
  ObjTabList = tab;
  LEVELOBJECTCOUNT = 0;

  for (; tab->kind != 0xff; ++tab, ++LEVELOBJECTCOUNT) {
    if (tab->reflection == 1) {
      LEVOBJREF_LASTOBJ = LEVELOBJECTCOUNT;
      if (LEVOBJREF_FIRSTOBJ == -1) {
        LEVOBJREF_FIRSTOBJ = LEVELOBJECTCOUNT;
      }
    }
    if (tab->reflection == 2) {
      LEVOBJREF_LASTREFOBJ = LEVELOBJECTCOUNT;
      if (LEVOBJREF_FIRSTREFOBJ == -1) {
        LEVOBJREF_FIRSTREFOBJ = LEVELOBJECTCOUNT;
      }
    }
  }

  const i32 object_range = LEVOBJREF_LASTOBJ - LEVOBJREF_FIRSTOBJ;
  const i32 reflection_range = LEVOBJREF_LASTREFOBJ - LEVOBJREF_FIRSTREFOBJ;
  if (reflection_range < object_range) {
    LEVOBJREF_LASTOBJ = LEVOBJREF_FIRSTOBJ + reflection_range;
  } else if (reflection_range > object_range) {
    LEVOBJREF_LASTREFOBJ = LEVOBJREF_FIRSTREFOBJ + object_range;
  }

  if (name_table_size > 0) {
    u8 *table = buf->u8_ptr;
    ExtraLevelObject_NameTable = (char *)table;
    table += name_table_size;
    buf->u8_ptr = table;
    if (table < buf_end->u8_ptr) {
      ExtraLevelObject_NameTableSize = name_table_size;
      return;
    }
    ExtraLevelObject_NameTableSize = name_table_size;
    Unk_0060d010(name_table_size);
  }
}

// FUNCTION: LEGOBATMAN 0x0060e9c0
i32 LevelObject_AddExtra(char *name, i32 kind) {
  if (LEVELOBJECTCOUNT >= LEVELOBJECTMAX)
    return 0;
  if (ExtraLevelObject_NameTable == 0)
    return 0;
  i32 nameLen = NuStrLen(name);
  i32 index = ExtraLevelObject_NameTableIndex;
  if (index + nameLen + 1 >= ExtraLevelObject_NameTableSize)
    return 0;
  ObjTabList[LEVELOBJECTCOUNT].kind = (u8)kind;
  char *nameDest = ExtraLevelObject_NameTable + index;
  ObjTabList[LEVELOBJECTCOUNT].name = nameDest;
  LEVELOBJECTCOUNT++;
  EXTRALEVELOBJECTCOUNT++;
  NuStrCpy(nameDest, name);
  ExtraLevelObject_NameTableIndex += nameLen + 1;
  return 1;
}

// from saga legoapi/items/objects/objectsall.cpp
// FUNCTION: LEGOBATMAN 0x0060ea60
void LevelObjects_InitForLevel(World0060ea60 *world) {
  world->giz_buffer = (world->giz_buffer + 3) & ~3;
  world->lev_objs = (LevelObject0060ea60 *)world->giz_buffer;
  u32 size = LEVELOBJECTCOUNT * sizeof(LevelObject0060ea60);
  world->giz_buffer += size;
  memset(world->lev_objs, 0, size);

  if ((LevelObjectDef0060ea60 *)ObjTabList == 0) {
    return;
  }

  for (i32 i = 0; i < LEVELOBJECTCOUNT; i++) {
    if (((LevelObjectDef0060ea60 *)ObjTabList)[i].name != 0) {
      nugscn_s *scene;
      i32 overridden = 0;
      i32 found = 0;
      i32 id;
      switch (((LevelObjectDef0060ea60 *)ObjTabList)[i].kind) {
      case 1:
        scene = world->gscn;
        break;
      case 2:
        scene = area_scene != 0 ? area_scene : world->gscn;
        break;
      case 3:
        for (id = 0; !found && id < CHARCOUNT; ++id) {
          scene = IconScene_FindById(id);
          if (scene != 0 &&
              NuSpecialFind(scene, &world->lev_objs[i].special,
                            ((LevelObjectDef0060ea60 *)ObjTabList)[i].name,
                            1) != 0) {
            found = 1;
          }
        }
        if (found) {
          goto resolved;
        }
        scene = big_icon_scene != 0 ? big_icon_scene : world->icons_gscn;
        break;
      case 4:
        scene = g_unk00a958b4;
        break;
      case 5:
        scene = vehicle_scene;
        break;
      default:
        if (area_scene != 0 && world->area != 0 &&
            (world->area->flags & 0x400) != 0) {
          scene = area_scene;
          overridden = 1;
        } else {
          scene = things_scene;
        }
        break;
      }

      if (scene != 0) {
        if (NuSpecialFind(scene, &world->lev_objs[i].special,
                          ((LevelObjectDef0060ea60 *)ObjTabList)[i].name,
                          1) == 0 &&
            overridden) {
          NuSpecialFind(things_scene, &world->lev_objs[i].special,
                        ((LevelObjectDef0060ea60 *)ObjTabList)[i].name, 1);
        }
      resolved:
        world->lev_objs[i].active =
            (u8)NuSpecialExistsFn(&world->lev_objs[i].special);
        if (world->lev_objs[i].active != 0) {
          NuSpecialSetVisibility(&world->lev_objs[i].special, 0);
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0060ec80
i32 LevelObject_FindIndexFromName(char *name) {
  if (ObjTabList == 0)
    return -1;
  for (i32 i = 0; i < LEVELOBJECTCOUNT; i++) {
    if (NuStrICmp(ObjTabList[i].name, name) == 0) {
      return i;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x0060ecd0
void LevObj_FixUpPlatIDs(WORLDINFO_s *scene) {
  i32 i;
  if (ObjTabList != 0) {
    for (i = 0; i < LEVELOBJECTCOUNT; i++) {
      scene->lev_objs[i].platform_id = (i16)0xffff;
      if (scene->terrain != 0 &&
          NuSpecialExistsFn(&scene->lev_objs[i].special) != 0 &&
          ObjTabList[i].kind == 1) {
        scene->lev_objs[i].platform_id =
            FindPlatInst(NuSpecialGetInstanceix(&scene->lev_objs[i].special));
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0060ed60
void *LevObj_FindByPlatID(WORLDINFO_s *world, i32 platform_id) {
  LEVEL_OBJECT_RUNTIME_s *object = world->lev_objs;
  i32 i;
  for (i = 0; i < LEVELOBJECTCOUNT; ++i, ++object) {
    if (object->platform_id == platform_id) {
      return object;
    }
  }
  return NULL;
}

// from saga-pc legoapi/levels.cpp
// FUNCTION: LEGOBATMAN 0x0060eda0
char *LevelObject_FindNameFromIndex(i32 index) {
  char *name = "";
  if (ObjTabList == NULL || index < 0 || index >= LEVELOBJECTCOUNT) {
    return name;
  }
  name = ObjTabList[index].name;
  return name;
}

// from saga-pc legoapi/levels.cpp
// FUNCTION: LEGOBATMAN 0x0060edd0
i32 LevelObject_GetReflection(i32 index) {
  if (index != -1 && index >= LEVOBJREF_FIRSTOBJ &&
      index <= LEVOBJREF_LASTOBJ) {
    return LEVOBJREF_FIRSTREFOBJ - LEVOBJREF_FIRSTOBJ + index;
  }
  return index;
}

// from saga-pc legoapi/levels.cpp
// FUNCTION: LEGOBATMAN 0x0060ee00
i32 LevelObject_FindIndexFromName_RefOnly(char *name) {
  i32 end;
  i32 i;
  if (ObjTabList == NULL) {
    return -1;
  }
  if (LEVOBJREF_FIRSTOBJ == -1) {
    return -1;
  }
  end = LEVOBJREF_LASTOBJ - LEVOBJREF_FIRSTOBJ + 1;
  for (i = LEVOBJREF_FIRSTOBJ; i < end; ++i) {
    if (NuStrICmp(ObjTabList[i].name, name) == 0) {
      return i;
    }
  }
  return -1;
}
