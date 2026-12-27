// gameapi/objectsall_unk.cpp: placed by tools/new.py; file name unproven.

#include <string.h>

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"

#include "../nu2api/nu3d/nuhspecial.h"

struct LEVELOBJECT;
struct SC_LEVELSAVE;

// GLOBAL: LEGOBATMAN 0x00aca8dc
LEVELOBJECT *ObjTabList = 0;
// GLOBAL: LEGOBATMAN 0x00aca8e0
i32 LEVELOBJECTCOUNT = 0;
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
