// gameapi/terrain_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gamelib/terrain_init.h"
#include "streamstate_unk.h"
#include "timer_unk.h"
#include <stdio.h>
#include <string.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005c8060
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005c8100
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct WORLDINFO_s;

#include "../batman/leveldata_unk.h"
#include "../nu2api/gamelib/socksys_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"

typedef struct AREADATA_s {
  unsigned char pad0[0x7c];
  u32 flags; // 0x7c
  unsigned char pad80[0x8e - 0x80];
  i8 episode_index; // 0x8e
  unsigned char pad8f[0xbc - 0x8f];
} AREADATA;
typedef struct LEVELPROGRESS_s {
  unsigned char scene_progress[0x2800];
  u32 flags; // 0x2800
  unsigned char pad2804[0x2e90 - 0x2804];
} LEVELPROGRESS;
struct CutSceneRecord_unk {
  u32 pad0;
  void *instance;
};
struct cutsys_s {
  CutSceneRecord_unk **records;
  i32 count;
};
struct APIOBJECTSYS_s {
  u32 pad0;
  void *objects; // 0x4
};
struct LightningMtlView {
  void DestroyMtls();
};
typedef struct PORTALDOOR_s {
  nuhspecial_s special; // 0x00
  u16 flags;            // 0x0c
  u8 portal_id;         // 0x0e
  u8 pad_0f;
} PORTALDOOR;
// Only the room table is evidenced (WorldInfo_UpdateRoomVisibility).
struct WorldScene_s {
  unsigned char pad0[0x74];
  i32 num_rooms; // 0x74
  u8 *rooms;     // 0x78, 0x18 bytes per room, byte 0x10 bit 2 = visible
};
struct DOOR_s {
  unsigned char pad0[0xd4];
  nuvec_s pos; // 0xd4
  unsigned char pade0[0x128 - 0xe0];
};
typedef struct WORLDINFO_s {
  char name[0x80];
  char config_file[0x80]; // 0x80
  u32 buffer_start;       // 0x100
  u32 giz_buffer;         // 0x104
  void *giz_buffer_end;   // 0x108
  u32 pad10c;
  i32 unk110;
  i32 loaded;      // 0x114
  i32 initialized; // 0x118
  i32 reset_flags; // 0x11c
  i32 level_idx;   // 0x120
  i32 area_index;  // 0x124
  i32 episode_index;
  LEVELDATA *current_level;      // 0x12c
  AREADATA *area;                // 0x130
  LEVELPROGRESS *level_progress; // 0x134
  unsigned char pad138[0x140 - 0x138];
  struct WorldScene_s *current_gscn; // 0x140
  void *unk144;
  void *unk148;
  unsigned char pad14c[0x164 - 0x14c];
  unsigned char scene_progress[0x2800]; // 0x164
  void *terrain;                        // 0x2964
  unsigned char pad2968[0x2978 - 0x2968];
  void *icons_scene; // 0x2978
  unsigned char pad297c[0x29d0 - 0x297c];
  APIOBJECTSYS_s *object_sys; // 0x29d0
  u8 room_visibility_flag;    // 0x29d4
  u8 rooms_visible[0x100];    // 0x29d5
  unsigned char pad2ad5[3];
  u8 *rooms_visible_ptr; // 0x2ad8
  i32 page_pp;           // 0x2adc
  i32 page_part;         // 0x2ae0
  i32 page_anim;         // 0x2ae4
  i32 page_grass;        // 0x2ae8
  u32 pad2aec;
  struct cutsys_s *cutscene_sys; // 0x2af0
  u32 rtl_set;                   // 0x2af4
  unsigned char pad2af8[0x47a8 - 0x2af8];
  struct DOOR_s *doors; // 0x47a8
  i32 door_count;       // 0x47ac
  unsigned char pad47b0[0x47c4 - 0x47b0];
  struct EQUIVALENTOBJECTGROUP_s *equivalent_groups; // 0x47c4
  i32 equivalent_group_count;                        // 0x47c8
  unsigned char pad47cc[0x51bc - 0x47cc];
  PORTALDOOR *portal_doors; // 0x51bc
  i32 portal_door_count;    // 0x51c0
  unsigned char pad51c4[0x5304 - 0x51c4];
  i32 belt_active; // 0x5304
  u32 ripple_mtls; // 0x5308
  unsigned char pad530c[0x5380 - 0x530c];
  f32 unk5380;
  f32 unk5384;
  f32 unk5388;
  f32 unk538c;
  unsigned char pad5390[0x53ac - 0x5390];
  struct vufnt_s *font; // 0x53ac
  u32 pad53b0;
  LightningMtlView *lightning; // 0x53b4
  unsigned char pad53b8[0x53c8 - 0x53b8];
} WORLDINFO;
extern WORLDINFO WorldInfo[2];

// GLOBAL: LEGOBATMAN 0x00960894
WORLDINFO *WORLD = &WorldInfo[0];
// GLOBAL: LEGOBATMAN 0x00960898
WORLDINFO *LWORLD = WorldInfo;
// GLOBAL: LEGOBATMAN 0x0096089c
i32 g_unk0096089c = -1;
// GLOBAL: LEGOBATMAN 0x009608a0
i32 g_unk009608a0 = -1;
// GLOBAL: LEGOBATMAN 0x009608a8
volatile i32 g_unk009608a8 = -1;
// GLOBAL: LEGOBATMAN 0x009608ac
i32 reset_load = 1;
// GLOBAL: LEGOBATMAN 0x00ab39d0
StreamState00ab39d0 g_unk00ab39d0 = {0};
// GLOBAL: LEGOBATMAN 0x00ab39e0
i32 g_unk00ab39e0 = 0;
// GLOBAL: LEGOBATMAN 0x00ab39e4
i32 g_unk00ab39e4 = 0;
// GLOBAL: LEGOBATMAN 0x00ab39e8
WORLDINFO WorldInfo[2] = {0};
// GLOBAL: LEGOBATMAN 0x00abe178
void *g_unk00abe178 = 0;
// GLOBAL: LEGOBATMAN 0x00abe17c
void *g_unk00abe17c = 0;
// GLOBAL: LEGOBATMAN 0x00abe184
i32 Grass_Available = 0;

i32 NuFileExists(char *name);
struct NUGSCN_s;
i32 edanimLoadPage(char *path, struct NUGSCN_s *scene, void *terrain);

// FUNCTION: LEGOBATMAN 0x005c8120
void Unk_005c8120(void) {}

// FUNCTION: LEGOBATMAN 0x005c8130
void WorldInfo_InitOnce(void) { memset(WorldInfo, 0, 0xa790); }

// from saga legoapi/world/world.cpp
// FUNCTION: LEGOBATMAN 0x005c8150
WORLDINFO *WorldInfo_CurrentlyActive(void) { return WORLD; }

// FUNCTION: LEGOBATMAN 0x005c8160
WORLDINFO *WorldInfo_CurrentlyLoading(void) { return LWORLD; }

// FUNCTION: LEGOBATMAN 0x005c8170
i32 WorldInfo_OtherLevel(WORLDINFO *world) {
  WORLDINFO *other = &WorldInfo[0];
  if (world == &WorldInfo[0])
    other = &WorldInfo[1];
  if (other->loaded != 0)
    return other->level_idx;
  return -1;
}

extern "C" void SetUnk00a28d00(void *value);
void Unk_00560bb0(void);
extern "C" void SetUnk00a28d08(void *value);

// FUNCTION: LEGOBATMAN 0x005c81a0
void WorldInfo_Register(WORLDINFO *world) {
  SetUnk00a28d00(world->current_gscn);
  ((void (*)(void *))Unk_00560bb0)(world->current_gscn);
  SetUnk00a28d08(world->terrain);
}

// FUNCTION: LEGOBATMAN 0x005c81d0
void WorldInfo_UpdateRoomVisibility(WORLDINFO *world, i32 param) {
  u8 *vis = world->rooms_visible;
  world->room_visibility_flag = 1;
  world->rooms_visible_ptr = vis;
  memset(vis, 0, 0x100);
  WorldScene_s *gscn;
  i32 count;
  if (param == 0 && (gscn = world->current_gscn) != 0 &&
      (count = gscn->num_rooms) > 0) {
    u8 *room = gscn->rooms;
    u8 *out = world->rooms_visible_ptr;
    for (i32 i = 0; i < count; i++) {
      *out = (room[0x10] >> 2) & 1;
      room += 0x18;
      out++;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005c8240
void WorldInfo_LoadObjectAnimFile(WORLDINFO *world) {
  if (world->page_anim == -1) {
    char path[256];
    sprintf(path, "%s.anm", world->config_file);
    if (NuFileExists(path)) {
      world->page_anim = ((i32 (*)(char *, void *, i32))edanimLoadPage)(
          path, world->current_gscn, world->page_pp);
    }
  }
}
struct Line005c8350 {
  f32 x0, y0, z0, x1, y1, z1;
};
struct Wall005c8350 {
  char pad0[8];
  Line005c8350 *line;
};
struct World005c8350 {
  char pad0[0x2b08];
  Wall005c8350 **walls;
};
extern i32 g_unk00963190;
i32 InsideLineXZ(f32 x, f32 z, f32 x0, f32 z0, f32 x1, f32 z1);
i32 Players_AveragePos(struct nuvec_s *position,
                       struct SOCKPOSITION_s *socket_position);

struct Obj005c8340 {
  Obj005c8340 *Fn(int a);
};
void FUN_00657270(void);

struct WorldScene110 {
  char pad0[0x110];
  i32 f110;
};
struct WorldView140 {
  char pad0[0x140];
  WorldScene110 *scene;
};
extern i32 CUTCAM;
void NuPortalInit(void);
i32 NuPortalVisibility(struct PortalScene *scene);
struct nugscn_s;
void FUN_006f04f0(nugscn_s *);

// FUNCTION: LEGOBATMAN 0x005c82d0
void FUN_005c82d0(WorldView140 *w) {
  if (w->scene != 0) {
    if (CUTCAM == 0 && w->scene->f110 == 0) {
      NuPortalInit();
      NuPortalVisibility((struct PortalScene *)w->scene);
      WorldInfo_UpdateRoomVisibility((WORLDINFO *)w, 0);
    }
    FUN_006f04f0((nugscn_s *)w->scene);
    if (w->scene->f110 != 0) {
      WorldInfo_UpdateRoomVisibility((WORLDINFO *)w, 0);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005c8340
Obj005c8340 *Obj005c8340::Fn(int a) {
  ((LightningMtlView *)this)->DestroyMtls();
  return this;
}

// FUNCTION: LEGOBATMAN 0x005c8350
static i32 FUN_005c8350(World005c8350 *world, i32 *out, nuvec_s *in_pos, i32 a,
                        i32 b) {
  Wall005c8350 *wall;
  nuvec_s pos;
  if (g_unk00963190 != -1 && (wall = world->walls[g_unk00963190]) != NULL) {
    if (in_pos != NULL) {
      pos = *in_pos;
    } else if (!Players_AveragePos(&pos, NULL)) {
      return 0;
    }
    Line005c8350 *l = wall->line;
    if (InsideLineXZ(pos.x, pos.z, l->x0, l->z0, l->x1, l->z1))
      *out = a;
    else
      *out = b;
    return 1;
  }
  return 0;
}

struct CutStopInfo_unk {
  unsigned char pad0[0xf4];
  i16 skip_level; // 0xf4
};

struct LevelLoad_unk {
  i16 level;
  i16 first_level;
  i16 second_level;
  u8 flags; // 0x6
  u8 pad7;
};

i32 Door_DestinationLevel(DOOR_s *door);
i32 InStory(void);
LEVELDATA_s *Area_FindStatusLevel(AREADATA_s *area, i32 *index);
void *CutScenePlayer_Active(void);
extern i32 CUTSTOPGAME;
// GLOBAL: LEGOBATMAN 0x00acb71c
extern CutStopInfo_unk *g_unk00acb71c;
// GLOBAL: LEGOBATMAN 0x00aca480
extern i32 LevelLoadCount;
struct AreaLevelLoad;
// GLOBAL: LEGOBATMAN 0x00aca210
extern AreaLevelLoad LevelLoad[];
extern LEVELDATA *LDataList;

// from saga-pc legoapi/worldinfo.cpp LevelStreaming_Update
// FUNCTION: LEGOBATMAN 0x005c8410
i32 FUN_005c8410(WORLDINFO *world) {
  i32 other_level = -1;
  CutStopInfo_unk *cut;
  nuvec_s position;
  if (g_unk009608a0 != -1) {
    other_level = g_unk009608a0;
  } else if (CUTSTOPGAME != 0 && (cut = g_unk00acb71c) != NULL &&
             cut->skip_level != -1 && cut->skip_level != world->level_idx &&
             LDataList[cut->skip_level].area_index ==
                 LDataList[world->level_idx].area_index) {
    other_level = cut->skip_level;
  } else if ((world->current_level->flags & 0xe0) == 0 &&
             Players_AveragePos(&position, NULL) != 0) {
    other_level = -1;
    f32 best_distance = 1000000000.0f;
    for (i32 i = 0; i < world->door_count; ++i) {
      i32 level = Door_DestinationLevel(&world->doors[i]);
      if (level != world->level_idx) {
        f32 distance = NuVecDistSqr(&world->doors[i].pos, &position, NULL);
        if (distance < best_distance) {
          best_distance = distance;
          other_level = level;
        }
      }
    }
    if (LevelLoadCount > 0) {
      LevelLoad_unk *load = ((LevelLoad_unk *)LevelLoad);
      i32 i;
      for (i = 0; i < LevelLoadCount; ++i, ++load) {
        if (load->level == world->level_idx &&
            (((load->flags & 1) && InStory() != 0) ||
             ((load->flags & 2) && InStory() == 0))) {
          break;
        }
      }
      if (i < LevelLoadCount) {
        if (load->first_level == load->second_level) {
          other_level = load->first_level;
        } else {
          FUN_005c8350((World005c8350 *)world, &other_level, &position,
                       load->first_level, load->second_level);
        }
      }
    }
    if (other_level != -1 && InStory() == 0 &&
        (LDataList[other_level].flags & 0x80)) {
      LEVELDATA *status = Area_FindStatusLevel(world->area, NULL);
      if (status != NULL) {
        other_level = status->index;
      }
    }
    if (other_level != -1 && InStory() == 0 &&
        (LDataList[other_level].flags & 0xe0)) {
      other_level = -1;
    }
    if (other_level != -1 && CutScenePlayer_Active() != NULL &&
        (LDataList[other_level].flags & 0x400)) {
      other_level = -1;
    }
  }
  return other_level;
}
struct nulstnode_s *bgGetProcActive(void);
extern "C" void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                       f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                       u8 green, u8 blue);
// GLOBAL: LEGOBATMAN 0x009cac28
extern i32 g_unk009cac28;

// FUNCTION: LEGOBATMAN 0x005c8670
void LevelStreaming_DrawDebugText(int idx, float time) {
  char buf[128];
  u32 r, g;
  if (g_unk009cac28 != 0 && bgGetProcActive() != 0) {
    if (g_unk00ab39d0.abort != 0) {
      NuSPrintf(buf, "Aborting ''%s''", (char *)LDataList + idx * 0x150 + 0x40);
      r = 0xff;
      g = 0;
    } else {
      NuSPrintf(buf, "Loading ''%s''", (char *)LDataList + idx * 0x150 + 0x40);
      r = 0;
      g = 0xff;
    }
    Text3D(buf,
           (f32)NuSinApprox(
               (u16)(i32)(NuFmod(time, 0.479f) / (f64)0.479f * 65536.0)) *
               (f64)0.035f,
           NuSinApprox((u16)(i32)(NuFmod(time, 0.43f) / (f64)0.43f * 65536.0)) *
                   (f64)0.035f -
               STATSPOSY,
           1.0f, 0.3f, 0.3f, 0.3f, 0, r, g, 0);
  }
}

struct AreaView005c9920 {
  char pad0[0x7c];
  u8 flags; // 0x7c
  char pad7d[7];
  u8 area; // 0x84
};
struct LevelView005c9920 {
  char pad0[0x64];
  u32 flags; // 0x64
};
struct LDataView005c9920 {
  char pad0[0xab];
  char area; // 0xab
  char pad0ac[0x150 - 0xac];
};
struct WorldView005c9920 {
  char pad0[0x124];
  i32 unk124; // 0x124
  char pad128[4];
  LevelView005c9920 *level; // 0x12c
  AreaView005c9920 *area;   // 0x130
};

// GLOBAL: LEGOBATMAN 0x00aca89c
extern LEVELDATA *NewLData;
// GLOBAL: LEGOBATMAN 0x00acb6d8
extern i32 g_unk00acb6d8;
// GLOBAL: LEGOBATMAN 0x00a95ff0
extern TIMER g_unk00a95ff0;
extern i32 FUN_005fa160(i32 area);

// FUNCTION: LEGOBATMAN 0x005c8820
void LevelStreaming_DrawDebugDestination(WorldView005c9920 *world) {
  char buf[256];
  i32 idx;
  if (g_unk009cac28 != 0 && NewLData == 0 && world->area != NULL &&
      (world->area->flags & 8) == 0) {
    if (FUN_005fa160(world->area->area) != 0 &&
        ((world->level->flags & 0x1000000) == 0 || g_unk00acb6d8 == 0)) {
      idx = FUN_005c8410((WORLDINFO *)world);
      if (idx != -1) {
        NuSPrintf(buf, "''%s''", (char *)LDataList + idx * 0x150 + 0x40);
        Text3D(
            buf,
            (f32)NuSinApprox(
                (u16)(i32)(NuFmod(g_unk00a95ff0.time_elapsed, 0.479f) /
                           (f64)0.479f * 65536.0)) *
                (f64)0.035f,
            NuSinApprox((u16)(i32)(NuFmod(g_unk00a95ff0.time_elapsed, 0.43f) /
                                   (f64)0.43f * 65536.0)) *
                    (f64)0.035f -
                STATSPOSY,
            1.0f, 0.3f, 0.3f, 0.3f, 0, 0xff, 0xff, 0xff);
      }
    }
  }
}

struct EQUIVALENTOBJECTGROUP_s {
  i16 object_count;
  i16 byte_size;
  nuhspecial_s objects[];
};

i32 NuSpecialExistsFn(nuhspecial_s *sp);

i32 NuSpecialCompare(nuhspecial_s *first, nuhspecial_s *second);

i32 NuSpecialGetVisibilityFn(nuhspecial_s *sp);

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);

nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *special);
extern "C" f32 NuAnimEndFrameOld(void *animation);
void NuPortalSetActive(NUGSCN_s *scene, i32 portal_id, i32 active);

// from saga legoapi/gizmos/transport/gizportal.cpp
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);

// FUNCTION: LEGOBATMAN 0x005c8a00
void PortalDoors_Configure(WORLDINFO_s *world, char *config) {
  world->portal_doors = NULL;
  world->portal_door_count = 0;
  if (world->current_gscn == NULL)
    return;

  NUFPAR *parser = NuFParCreateMem("portaldoors", config, 0xffff);
  if (parser == NULL)
    return;

  world->giz_buffer = (world->giz_buffer + 3) & ~3;
  PORTALDOOR *portal_door = (PORTALDOOR *)world->giz_buffer;
  world->portal_doors = portal_door;

  while (NuFParGetLine(parser) != 0) {
    NuFParGetWord(parser);
    if (NuStrICmp(parser->word_buf, "portaldoor") != 0)
      continue;

    memset(portal_door, 0, sizeof(PORTALDOOR));
    if (NuFParGetWord(parser) == 0 ||
        NuSpecialFind((nugscn_s *)world->current_gscn, &portal_door->special,
                      parser->word_buf, 1) == 0)
      continue;

    portal_door->portal_id = (u8)NuFParGetInt(parser);
    while (NuFParGetWord(parser) != 0) {
      if (NuStrICmp(parser->word_buf, "trigger_at_end") == 0) {
        portal_door->flags |= 1;
      }
    }

    ++world->portal_door_count;
    ++portal_door;
  }

  NuFParDestroy(parser);
  if (world->portal_door_count > 0)
    world->giz_buffer = ((u32)portal_door + 15) & ~15;
  else
    world->portal_doors = NULL;
}

// FUNCTION: LEGOBATMAN 0x005c8b60
void PortalDoors_Update(WORLDINFO_s *world) {
  PORTALDOOR *door = world->portal_doors;
  if (door == NULL)
    return;

  for (i32 i = 0; i < world->portal_door_count; i++, door++) {
    nuinstanim_s *anim = NuSpecialGetInstAnim(&door->special);
    if (anim == NULL)
      continue;
    f32 end_frame = NuAnimEndFrameOld(
        door->special.scene->instance_animation_data[anim->anim_ix]);
    u16 flags = door->flags;
    bool closed;
    if (flags & 1)
      closed = !(anim->ltime >= end_frame);
    else
      closed = !(anim->ltime > 1.0f);
    if (!closed) {
      if (!(flags & 2)) {
        NuPortalSetActive((NUGSCN_s *)world->current_gscn, door->portal_id, 1);
        door->flags = (door->flags & ~4) | 2;
      }
    } else if ((flags & 2) || !(flags & 4)) {
      NuPortalSetActive((NUGSCN_s *)world->current_gscn, door->portal_id, 0);
      door->flags = (door->flags & ~2) | 4;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005c8c50
void PortalDoors_Reset(WORLDINFO *world_info) {
  PORTALDOOR *door = world_info->portal_doors;
  if (door != 0) {
    for (i32 i = 0; i < world_info->portal_door_count; i++, door++) {
      door->flags &= ~6;
    }
  }
}

// from saga legoapi/items/objects/objectsall.cpp
// FUNCTION: LEGOBATMAN 0x005c8c90
void EquivalentObjects_Configure(WORLDINFO_s *world, char *config) {
  world->equivalent_groups = NULL;
  world->equivalent_group_count = 0;
  if (world->current_gscn == NULL)
    return;

  NUFPAR *parser = NuFParCreateMem("equivalentobjects", config, 0xffff);
  if (parser == NULL)
    return;

  world->giz_buffer = (world->giz_buffer + 3) & ~3;
  u8 *cursor = (u8 *)world->giz_buffer;
  world->equivalent_groups = (EQUIVALENTOBJECTGROUP_s *)cursor;
  while (NuFParGetLine(parser) != 0) {
    NuFParGetWord(parser);
    if (NuStrICmp(parser->word_buf, "equivalentobjects") != 0)
      continue;

    EQUIVALENTOBJECTGROUP_s *group = (EQUIVALENTOBJECTGROUP_s *)cursor;
    group->object_count = 0;
    group->byte_size = 4;
    while (NuFParGetWord(parser) != 0) {
      if (NuSpecialFind((nugscn_s *)world->current_gscn,
                        &group->objects[group->object_count], parser->word_buf,
                        1) != 0) {
        ++group->object_count;
        group->byte_size += sizeof(nuhspecial_s);
      }
    }
    if (group->object_count > 0) {
      cursor += group->byte_size;
      ++world->equivalent_group_count;
    }
  }
  NuFParDestroy(parser);
  if (world->equivalent_group_count > 0)
    world->giz_buffer = ((u32)cursor + 15) & ~15;
  else
    world->equivalent_groups = NULL;
}

// FUNCTION: LEGOBATMAN 0x005c8de0
i32 EquivalentObject_Find(WORLDINFO_s *world, nuhspecial_s *special) {
  if (special != 0 && NuSpecialExistsFn(special)) {
    EQUIVALENTOBJECTGROUP_s *group = world->equivalent_groups;
    if (group != 0) {
      for (i32 group_index = 0; group_index < world->equivalent_group_count;
           ++group_index) {
        for (i32 i = 0; i < group->object_count; ++i) {
          if (NuSpecialCompare(special, &group->objects[i])) {
            for (i32 j = 0; j < group->object_count; ++j) {
              if (NuSpecialGetVisibilityFn(&group->objects[j])) {
                *special = group->objects[j];
                return 1;
              }
            }
            return 0;
          }
        }
        group = (EQUIVALENTOBJECTGROUP_s *)((u8 *)group + group->byte_size);
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005c8eb0
void LoadTerrainFile(WORLDINFO *world) {
  world->terrain = 0;
  if ((world->current_level->flags & 8) != 0) {
    LEVELDATA *level = world->current_level;
    world->giz_buffer = (world->giz_buffer + 3) & ~3;
    world->terrain = TerrainInitEx(
        world->level_idx, &world->giz_buffer, world->giz_buffer_end, 0,
        world->config_file, world->current_gscn, 0, level->max_ter_groups,
        level->max_ter_groups, level->max_ter_platforms);
  }
}

i32 edgraLoadPage(char *path, nugscn_s *scene, void *terrain, variptr_u *buffer,
                  void **buffer_end);

// FUNCTION: LEGOBATMAN 0x005c8f30
void LoadGrassFile(WORLDINFO *world) {
  char path[256];

  world->page_grass = -1;
  if (Grass_Available) {
    sprintf(path, "%s.gra", world->config_file);
    if (NuFileExists(path)) {
      world->page_grass = edgraLoadPage(
          path, (nugscn_s *)world->current_gscn, world->terrain,
          (variptr_u *)&world->giz_buffer, &world->giz_buffer_end);
    }
  }
}

#define LOG_INFO(...)

struct CustomiserOwnerView;
struct CustOwner00612c20;
struct Unk665f10;
struct Unk647660Obj;
struct Unk00648040Obj;
struct CSWORLD_s;
struct CutsceneOwner_s;
struct Unk007325c0Obj;
struct RippleMtlOwner;
struct ShadowObjView;
struct BTWorld_s;
struct Unk5e30f0World;
struct TIMER_s;

i32 CustomiserEntryLoaded(CustomiserOwnerView *o);
void FUN_00612c20(CustOwner00612c20 *owner);
class InteractiveDisplayManager {
public:
  static void ActivateLevel(WORLDINFO_s *world);
  static void DumpLevel(WORLDINFO_s *world);
};
void NuQFntDestroy(struct vufnt_s *fontp);
void FUN_00665f10(Unk665f10 *o);
void ClearLinkedCutSceneMusic(void *context);
void CharacterMiniKits_Dump(Unk647660Obj *o);
void FUN_00648040(Unk00648040Obj *o);
void CharScenes_LevelDump(CSWORLD_s *world);
void CutScenes_Destroy(cutsys_s *system);
void NuGScnRemove(nugscn_s *obj);
void edppStopPage(i8 page);
void edppClearPage(i8 page);
void edpartStopPage(char page);
void FUN_00585e20(char page);
void edgraStopPage(i8 page);
void edgraClearPage(i8 page);
extern "C" void edanimStopPage(i32 page);
void FUN_0057fa50(i32 page);
void FUN_0061e040(CutsceneOwner_s *o);
void FUN_007329e0(int *obj, int idx);
void FUN_00656610(RippleMtlOwner *owner);

void ShadowLightSetFlag(ShadowObjView *obj);
void GizmoPickups_SetAreaGlobals(WORLDINFO_s *world);
extern "C" void SfxBitsCopyGlobalToGlobal(void);
void SetLevelSfxBits(WORLDINFO_s *a);
void NuSound3Update();
void FUN_005818d0(i32 page);
void edpartStartPage(char page);
extern "C" void noterraininit(void);
extern "C" void TerrainSetCur(void *terrain);
extern "C" void TerrSetPlatScanDist(f32 dist);
void edgraStartPage(i8 page);
extern "C" void TerrainPlatformOldUpdate(void);
extern "C" void TerrainPlatformNewUpdate(void);
extern "C" void TerrainSetWallDeflectYScale(f32 scale);
void LevObj_FixUpPlatIDs(WORLDINFO_s *scene);
void Unk_006ece40(void);
void NuGScnUpdate(void *scene, f32 t);
void FUN_00663910(void);
void BoltSys_FixUpBoltTypes(BTWorld_s *world);
void Doors_Init(WORLDINFO_s *world);
void Players_InitPositions(WORLDINFO_s *world);
void ClearGameObjects(APIOBJECTSYS_s *api_object_sys);
void FUN_005e30f0(Unk5e30f0World *w, u32 *mem, void **unused);
void FUN_005edf00(BTWorld_s *world);
void Players_Init(void);
i32 rtlResetDynamic(void);
void SetPartRTLSet(u32 rtl_set);
void FUN_005f98d0(char *obj);
void MenuReset(void);
struct menu_s;
extern menu_s *NewMenuBatte(i32 a, i32 b, i32 c);
void ResetTimer(TIMER_s *timer, f32 reset_time);
void InitGameObjectLights(void);
void ResetLevSfx(WORLDINFO_s *world);

// GLOBAL: LEGOBATMAN 0x00a94738
extern f32 g_unk00a94738;
// GLOBAL: LEGOBATMAN 0x00a9637c
extern i32 g_unk00a9637c;
// GLOBAL: LEGOBATMAN 0x009c61c8
struct nugspline_s;
extern nugspline_s *script_spline_selected;
// GLOBAL: LEGOBATMAN 0x009cced4
extern i32 g_unk009cced4;
// GLOBAL: LEGOBATMAN 0x009cced0
extern APIOBJECTSYS_s *g_unk009cced0;
// GLOBAL: LEGOBATMAN 0x00ab089c
extern u32 ResetBits;
// GLOBAL: LEGOBATMAN 0x00a28b4c
extern i32 g_unk00a28b4c;
struct GizForceBoltSys;
// GLOBAL: LEGOBATMAN 0x00962094
extern GizForceBoltSys *BoltSys;
// GLOBAL: LEGOBATMAN 0x00ab364c
struct GameObject_s;
extern GameObject_s *Obj;
// GLOBAL: LEGOBATMAN 0x00963274
extern i32 g_unk00963274;
// GLOBAL: LEGOBATMAN 0x00aca900
extern i32 g_unk00aca900;
// GLOBAL: LEGOBATMAN 0x00ab0884
extern i32 NextArea_FreePlay;
// GLOBAL: LEGOBATMAN 0x00ab0894
extern i32 FreePlay;
// GLOBAL: LEGOBATMAN 0x00aca8a0
extern LEVELDATA *PrevLevelData;
// GLOBAL: LEGOBATMAN 0x00a96060
extern TIMER g_unk00a96060;
// GLOBAL: LEGOBATMAN 0x009c5a58
extern i32 g_unk009c5a58;
// GLOBAL: LEGOBATMAN 0x00a0fa1c
extern i32 g_unk00a0fa1c[];
// GLOBAL: LEGOBATMAN 0x00a29590
extern i32 edpart_page_stop[];
struct GRVLevelEnt;
// GLOBAL: LEGOBATMAN 0x009ca958
extern GRVLevelEnt *LevelProgressData;
extern AREADATA_s *ADataList;
// GLOBAL: LEGOBATMAN 0x00aca8a8
extern LEVELDATA_s *TITLES_LDATA;
extern int g_unk009cae34;
extern int g_unk00940f40;

void WorldInfo_Init(WORLDINFO *);
void WorldInfo_Dump(WORLDINFO *world);

// from saga-pc legoapi/worldinfo.cpp WorldInfo_Init
// FUNCTION: LEGOBATMAN 0x005c8fd0
void WorldInfo_Init(WORLDINFO *world) {
  i32 menu_id = -1;
  i32 menu_y = -1;
  world->reset_flags = 0;
  g_unk00a94738 = 0.0f;
  g_unk00a9637c = 0;
  script_spline_selected = 0;
  if (world->current_level != NULL) {
    g_unk00a94738 = world->current_level->char_clip_dist;
  }
  if (g_unk009cced4 == 0) {
    world->object_sys = g_unk009cced0;
  }
  if ((i32)world->current_level == (int)TITLES_LDATA) {
    world->current_level->shadowtype = 2;
  }
  ShadowLightSetFlag((ShadowObjView *)world);
  GizmoPickups_SetAreaGlobals(world);
  SfxBitsCopyGlobalToGlobal();
  SetLevelSfxBits((WORLDINFO_s *)((i32)world));
  ResetBits |= 1;
  if (g_unk00a28b4c == 0) {
    NuSound3Update();
  }
  SetUnk00a28d00(world->current_gscn);
  ((void (*)(void *))Unk_00560bb0)(world->current_gscn);
  SetUnk00a28d08(world->terrain);
  if (world->page_pp != -1) {
    FUN_005818d0((u8)world->page_pp);
  }
  if (world->page_part != -1) {
    edpartStartPage((u8)world->page_part);
  }
  noterraininit();
  TerrainSetCur(world->terrain);
  TerrSetPlatScanDist((f32)world->current_level->plat_scan_dist);
  if (world->page_grass != -1) {
    edgraStartPage((u8)world->page_grass);
  }
  TerrainPlatformOldUpdate();
  TerrainPlatformNewUpdate();
  TerrainSetWallDeflectYScale(1.0f);
  LevObj_FixUpPlatIDs(world);
  if (g_unk00a28b4c == 0) {
    NuSound3Update();
  }
  Unk_006ece40();
  TerrainPlatformOldUpdate();
  if (world->current_gscn != NULL) {
    NuGScnUpdate(world->current_gscn, 0.0f);
  }
  TerrainPlatformNewUpdate();
  if (g_unk00a28b4c == 0) {
    NuSound3Update();
  }
  if (world->level_progress != NULL &&
      (world->level_progress->flags & 1) == 0) {
    memcpy(world->level_progress->scene_progress, world->scene_progress,
           sizeof(world->scene_progress));
    world->level_progress->flags |= 1;
  }
  FUN_00663910();
  if (BoltSys != 0) {
    BoltSys_FixUpBoltTypes((BTWorld_s *)world);
  }
  Doors_Init(world);
  Players_InitPositions(world);
  Obj = (GameObject_s *)(world->object_sys->objects);
  ClearGameObjects(world->object_sys);
  FUN_005e30f0((Unk5e30f0World *)world, &world->giz_buffer,
               &world->giz_buffer_end);
  FUN_005edf00((BTWorld_s *)world);
  Players_Init();
  if (g_unk00a28b4c == 0) {
    NuSound3Update();
  }
  rtlResetDynamic();
  SetPartRTLSet(world->rtl_set);
  if (g_unk00a28b4c == 0) {
    NuSound3Update();
  }
  world->room_visibility_flag = 1;
  world->rooms_visible_ptr = world->rooms_visible;
  memset(world->rooms_visible, 0, sizeof(world->rooms_visible));
  FUN_005f98d0((char *)world);
  void (*init_fn)(WORLDINFO *) =
      (void (*)(WORLDINFO *))world->current_level->fns[1];
  if (init_fn != NULL) {
    init_fn(world);
  }
  if (g_unk00a28b4c == 0) {
    NuSound3Update();
  }
  if ((*(void (*(*))(WORLDINFO_s *, i32 *, i32 *))&g_unk00abe178) != NULL) {
    (*(void (*(*))(WORLDINFO_s *, i32 *, i32 *))&g_unk00abe178)(world, &menu_id,
                                                                &menu_y);
  }
  if (g_unk00963274 != -1) {
    menu_id = g_unk00963274;
    menu_y = g_unk00aca900;
    g_unk00963274 = -1;
    g_unk00aca900 = -1;
  }
  if (world->area != NULL) {
    if (world->area->flags & 4) {
      NextArea_FreePlay = 1;
      FreePlay = 1;
    } else if (world->area->flags & 0x40) {
      NextArea_FreePlay = 0;
      FreePlay = 0;
    }
  }
  MenuReset();
  NewMenuBatte(menu_id, menu_y, -1);
  if (g_unk00a28b4c == 0) {
    NuSound3Update();
  }
  if (PrevLevelData != 0 && (world->current_level->flags & 0xe0) == 0) {
    PrevLevelData = 0;
  }
  ResetTimer(&g_unk00a96060, 0.0f);
  if ((world->current_level->flags & 0xe0) == 0) {
    WorldInfo_LoadObjectAnimFile(world);
  }
  world->initialized = 1;
  g_unk009c5a58 = 1;
  InitGameObjectLights();
  world->belt_active = 1;
  world->unk5380 = 0.0f;
  world->unk5384 = 0.0f;
  world->unk5388 = 0.0f;
  world->unk538c = 1.0f;
  if ((*(void (*(*))(WORLDINFO_s *))&g_unk00abe17c) != NULL) {
    (*(void (*(*))(WORLDINFO_s *))&g_unk00abe17c)(world);
  }
  if (g_unk00a28b4c == 0) {
    NuSound3Update();
  }
  InteractiveDisplayManager::ActivateLevel(world);
}

// from saga-pc legoapi/worldinfo.cpp WorldInfo_Dump
// FUNCTION: LEGOBATMAN 0x005c93b0
void WorldInfo_Dump(WORLDINFO *world) {
  if (world->unk110 == 0) {
    return;
  }
  if (CustomiserEntryLoaded((CustomiserOwnerView *)world)) {
    FUN_00612c20((CustOwner00612c20 *)world);
  }
  InteractiveDisplayManager::DumpLevel(world);
  if (world->current_level != NULL) {
    void (*dump_fn)(WORLDINFO *) =
        (void (*)(WORLDINFO *))world->current_level->fns[9];
    if (dump_fn != NULL) {
      dump_fn(world);
    }
  }
  if (world->font != NULL) {
    NuQFntDestroy(world->font);
    world->font = NULL;
  }
  FUN_00665f10((Unk665f10 *)world);
  if (world->cutscene_sys != NULL) {
    for (i32 i = 0; i < world->cutscene_sys->count; ++i) {
      ClearLinkedCutSceneMusic(world->cutscene_sys->records[i]->instance);
    }
  }
  CharacterMiniKits_Dump((Unk647660Obj *)world);
  FUN_00648040((Unk00648040Obj *)world);
  CharScenes_LevelDump((CSWORLD_s *)world);
  CutScenes_Destroy(world->cutscene_sys);
  if (world->icons_scene != NULL) {
    NuGScnRemove((nugscn_s *)world->icons_scene);
    world->icons_scene = NULL;
  }
  if (world->page_pp != -1) {
    edppStopPage((i8)(u8)world->page_pp);
    edppClearPage((i8)(u8)world->page_pp);
  }
  if (world->page_part != -1) {
    edpartStopPage((u8)world->page_part);
    FUN_00585e20((u8)world->page_part);
  }
  if (world->page_grass != -1) {
    edgraStopPage((i8)(u8)world->page_grass);
    edgraClearPage((i8)(u8)world->page_grass);
  }
  if (world->page_anim != -1) {
    edanimStopPage(world->page_anim);
    FUN_0057fa50(world->page_anim);
  }
  FUN_0061e040((CutsceneOwner_s *)world);
  if (g_unk00940f40 == 0) {
    for (i32 i = 2; i < 8; ++i) {
      if (g_unk00a0fa1c[i] != 0) {
        edppStopPage((i8)i);
        edppClearPage((i8)i);
      }
    }
    for (i32 j = 1; j < 8; ++j) {
      if (edpart_page_stop[j] != 0) {
        edpartStopPage((u8)j);
        FUN_00585e20((u8)j);
      }
    }
  }
  if (world->lightning != NULL) {
    world->lightning->DestroyMtls();
  }
  FUN_007329e0((int *)&world->ripple_mtls, 0);
  FUN_00656610((RippleMtlOwner *)world);
  if (world->current_gscn != NULL) {
    NuGScnRemove((nugscn_s *)world->current_gscn);
    world->current_gscn = NULL;
  }
  if (world->unk148 != NULL) {
    NuGScnRemove((nugscn_s *)world->unk148);
    world->unk148 = NULL;
  }
  if (world->unk144 != NULL) {
    NuGScnRemove((nugscn_s *)world->unk144);
    world->unk144 = NULL;
  }
  world->unk110 = 0;
}

// from saga-pc legoapi/worldinfo.cpp
// FUNCTION: LEGOBATMAN 0x005c9600
void WorldInfo_Activate(void) {
  LOG_INFO("World activate begin: previous=%p next=%p", WORLD, LWORLD);
  WORLD = LWORLD;
  WorldInfo_Init(LWORLD);
  LOG_INFO("WorldInfo_Activate complete: world=%p", WORLD);
}

// from saga-pc legoapi/worldinfo.cpp WorldInfo_Reset
// FUNCTION: LEGOBATMAN 0x005c9620
i32 FUN_005c9620(WORLDINFO *world, i32 level_index) {
  if (world->loaded != 0 && world->level_idx == level_index &&
      LDataList[level_index].area_index != -1 && g_unk009cae34 == 0) {
    return 0;
  }
  WorldInfo_Dump(world);
  if (g_unk009cae34 != 0) {
    WORLDINFO *other = world == &WorldInfo[0] ? &WorldInfo[1] : &WorldInfo[0];
    if (other->loaded != 0 && other->level_idx == level_index) {
      WorldInfo_Dump(other);
    }
  }
  u32 start = world->buffer_start;
  void *end = world->giz_buffer_end;
  memset(world, 0, sizeof(*world));
  world->giz_buffer_end = end;
  world->buffer_start = start;
  world->giz_buffer = start;
  i32 buffer_size = (i32)end - (i32)start;
  if (buffer_size > 0) {
    memset((void *)start, 0, buffer_size);
  }
  world->level_idx = level_index;
  world->area_index = -1;
  world->episode_index = -1;
  if (level_index != -1) {
    world->current_level = &LDataList[level_index];
    world->area_index = world->current_level->area_index;
    if (world->area_index != -1) {
      world->area = &((AREADATA *)ADataList)[world->area_index];
      world->episode_index =
          ((AREADATA *)ADataList)[world->area_index].episode_index;
    }
    world->page_pp = -1;
    world->page_anim = -1;
    world->page_grass = -1;
    world->page_part = -1;
    i32 progress_index = LDataList[level_index].area_level_index;
    if (progress_index != -1 && progress_index < 12) {
      world->level_progress =
          &((LEVELPROGRESS *)LevelProgressData)[progress_index];
    } else {
      world->level_progress = NULL;
    }
    NuStrCpy(world->name, "levels\\");
    NuStrCat(world->name, world->current_level->dir);
    NuStrCpy(world->config_file, world->name);
    NuStrCat(world->config_file, "\\");
    NuStrCat(world->config_file, world->current_level->name);
    ResetLevSfx(world);
  }
  return 1;
}

// GLOBAL: LEGOBATMAN 0x00aca898
extern LEVELDATA_s *LastLData;
extern int g_unk009629c4;
extern int g_unk00aca34c;

// FUNCTION: LEGOBATMAN 0x005c9800
void WorldInfo_ClearAllIfScreenFaded(void) {
  if ((int)LastLData == (int)TITLES_LDATA || g_unk009cae34 != 0 ||
      g_unk009629c4 != g_unk00aca34c || g_unk00940f40 == 0) {
    FUN_005c9620(WorldInfo, -1);
    FUN_005c9620(&WorldInfo[1], -1);
    g_unk009608a8 = -1;
  }
}

extern void NudxFw_D3DBeginCriticalSection(void);
extern void NudxFw_D3DEndCriticalSection(void);
extern void PCDeviceSetDefaultRenderStates(void);
void WorldInfo_Load(WORLDINFO_s *w);
// FUNCTION: LEGOBATMAN 0x005c9860
void FUN_005c9860(i32 unused) {
  NudxFw_D3DBeginCriticalSection();
  PCDeviceSetDefaultRenderStates();
  NudxFw_D3DEndCriticalSection();
  i32 a = g_unk009629c4;
  if (a == -1 || (!(*(u8 *)(((char *)ADataList) + a * 0xbc + 0x7c) & 8) &&
                  FUN_005fa160(a) != 0)) {
    if (LWORLD == WORLD) {
      LWORLD = (LWORLD == &WorldInfo[0]) ? &WorldInfo[1] : &WorldInfo[0];
    }
  } else {
    LWORLD = &WorldInfo[0];
  }
  if (FUN_005c9620(LWORLD, g_unk00ab39d0.target) != 0) {
    g_unk00ab39d0.current = g_unk00ab39d0.target;
    WorldInfo_Load(LWORLD);
  }
  g_unk00ab39d0.current = -1;
  if (*(i32 *)((char *)LWORLD + 0x114) != 0) {
    g_unk009608a8 = g_unk00ab39d0.target;
  }
}

// GLOBAL: LEGOBATMAN 0x009cac38
extern i32 g_unk009cac38;
struct MISSIONDATA_s;
struct MISSIONSYS_s;
MISSIONDATA_s *Mission_Active(MISSIONSYS_s *ms);
struct BGPROCREQ *bgPostRequest(void *fn, void *param, void *data, int size);
void Unk_00719d90Set(i32 v);

// FUNCTION: LEGOBATMAN 0x005c9920
void FUN_005c9920(WorldView005c9920 *w) {
  if (g_unk009cac38 != 0 || g_unk00940f40 == 0) {
    return;
  }
  AreaView005c9920 *area = w->area;
  if (area == NULL) {
    return;
  }
  if ((area->flags & 8) != 0) {
    return;
  }
  if (FUN_005fa160(area->area) == 0) {
    return;
  }
  if (NewLData != 0) {
    return;
  }
  if (Mission_Active(NULL) != NULL) {
    return;
  }
  if ((w->level->flags & 0x1000000) != 0 && g_unk00acb6d8 != 0) {
    return;
  }
  g_unk0096089c = -1;
  if (g_unk00ab39e4 == 0) {
    g_unk0096089c = FUN_005c8410((WORLDINFO *)w);
  }
  if (g_unk00ab39d0.current == -1 && bgGetProcActive() == 0 &&
      g_unk0096089c != -1 &&
      g_unk0096089c != WorldInfo_OtherLevel((WORLDINFO *)w) &&
      ((LDataView005c9920 *)LDataList)[g_unk0096089c].area == w->unk124) {
    g_unk00ab39d0.timer = 0.0f;
    g_unk00ab39d0.current = g_unk0096089c;
    g_unk00ab39d0.target = g_unk0096089c;
    g_unk00ab39d0.abort = 0;
    bgPostRequest((void *)FUN_005c9860, NULL, NULL, NULL);
    return;
  }
  if (g_unk00ab39d0.current != -1 && bgGetProcActive() != 0 &&
      g_unk0096089c != -1 && g_unk0096089c != g_unk00ab39d0.current &&
      ((LDataView005c9920 *)LDataList)[g_unk0096089c].area == w->unk124) {
    Unk_00719d90Set(1);
    g_unk00ab39d0.abort = 1;
  }
}

// FUNCTION: LEGOBATMAN 0x005c9ab0
void Unk_005c9ab0(void) {}
