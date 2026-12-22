// gameapi/objectsall_unk.cpp: placed by tools/new.py; file name unproven.

#include <string.h>

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"

struct nugscn_s;
struct nuhspecial_s {
  char pad[0xc];
};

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

// GLOBAL: LEGOBATMAN 0x00aca8dc
extern LevelObjectDef0060ea60 *g_unk00aca8dc;
// GLOBAL: LEGOBATMAN 0x00aca8e0
extern i32 g_unk00aca8e0;
// GLOBAL: LEGOBATMAN 0x00acb820
extern i32 g_unk00acb820;
// GLOBAL: LEGOBATMAN 0x00a958c8
extern nugscn_s *g_unk00a958c8;
// GLOBAL: LEGOBATMAN 0x00a958cc
extern nugscn_s *g_unk00a958cc;
// GLOBAL: LEGOBATMAN 0x00a958b4
extern nugscn_s *g_unk00a958b4;
// GLOBAL: LEGOBATMAN 0x00a958c4
extern nugscn_s *g_unk00a958c4;
// GLOBAL: LEGOBATMAN 0x00a958ac
extern nugscn_s *g_unk00a958ac;

nugscn_s *IconScene_FindById(i32 id);
int NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 flags);
int NuSpecialExistsFn(nuhspecial_s *sp);
extern "C" void NuSpecialSetVisibility(nuhspecial_s *sp, i32 visible);

// from saga legoapi/items/objects/objectsall.cpp
// STUB: LEGOBATMAN 0x0060ea60
void LevelObjects_InitForLevel(World0060ea60 *world) {
  world->giz_buffer = (world->giz_buffer + 3) & ~3;
  world->lev_objs = (LevelObject0060ea60 *)world->giz_buffer;
  u32 size = g_unk00aca8e0 * sizeof(LevelObject0060ea60);
  world->giz_buffer += size;
  memset(world->lev_objs, 0, size);

  if (g_unk00aca8dc == 0) {
    return;
  }

  for (i32 i = 0; i < g_unk00aca8e0; i++) {
    if (g_unk00aca8dc[i].name != 0) {
      nugscn_s *scene;
      i32 overridden = 0;
      i32 found = 0;
      i32 id = 0;
      switch (g_unk00aca8dc[i].kind) {
      case 1:
        scene = world->gscn;
        break;
      case 2:
        scene = g_unk00a958c8;
        if (scene == 0) {
          scene = world->gscn;
        }
        break;
      case 3:
        for (; !found && id < g_unk00acb820; id++) {
          nugscn_s *icon = IconScene_FindById(id);
          if (icon != 0 && NuSpecialFind(icon, &world->lev_objs[i].special,
                                         g_unk00aca8dc[i].name, 1) != 0) {
            found = 1;
          }
        }
        if (found) {
          goto resolved;
        }
        scene = g_unk00a958cc;
        if (scene == 0) {
          scene = world->icons_gscn;
        }
        break;
      case 4:
        scene = g_unk00a958b4;
        break;
      case 5:
        scene = g_unk00a958c4;
        break;
      default:
        if (g_unk00a958c8 != 0 && world->area != 0 &&
            (world->area->flags & 0x400) != 0) {
          scene = g_unk00a958c8;
          overridden = 1;
        } else {
          scene = g_unk00a958ac;
        }
        break;
      }

      if (scene != 0) {
        if (NuSpecialFind(scene, &world->lev_objs[i].special,
                          g_unk00aca8dc[i].name, 1) == 0 &&
            overridden) {
          NuSpecialFind(g_unk00a958ac, &world->lev_objs[i].special,
                        g_unk00aca8dc[i].name, 1);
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
