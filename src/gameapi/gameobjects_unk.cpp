// gameapi/gameobjects_unk.cpp: placed by tools/new.py; file name unproven.

#include "../batman/worldinfo_unk.h"
#include "../nu2api/gamelib/socksys_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec_api.h"
#include "emptystring_unk.h"
#include <string.h>

// GLOBAL: LEGOBATMAN 0x00960474
i32 g_unk00960474 = -1;
// GLOBAL: LEGOBATMAN 0x00960478
i32 g_unk00960478 = -1;
// GLOBAL: LEGOBATMAN 0x0096047c
i32 g_unk0096047c = -1;
// GLOBAL: LEGOBATMAN 0x00960480
i32 g_unk00960480 = -1;
// GLOBAL: LEGOBATMAN 0x00960484
i32 g_unk00960484 = -1;
// GLOBAL: LEGOBATMAN 0x00960488
i32 g_unk00960488 = -1;
// GLOBAL: LEGOBATMAN 0x0096048c
i32 g_unk0096048c = -1;
// GLOBAL: LEGOBATMAN 0x00960490
i32 g_unk00960490 = -1;
// GLOBAL: LEGOBATMAN 0x00960494
i32 g_unk00960494 = -1;
// GLOBAL: LEGOBATMAN 0x00960498
i32 g_unk00960498 = -1;
// GLOBAL: LEGOBATMAN 0x0096049c
i32 g_unk0096049c = -1;
// GLOBAL: LEGOBATMAN 0x009604a0
i32 g_unk009604a0 = -1;
// GLOBAL: LEGOBATMAN 0x009604a4
i32 g_unk009604a4 = -1;
// GLOBAL: LEGOBATMAN 0x009604a8
i32 g_unk009604a8 = -1;
// GLOBAL: LEGOBATMAN 0x009604ac
i32 g_unk009604ac = -1;
// GLOBAL: LEGOBATMAN 0x009604b0
i32 g_unk009604b0 = -1;
// GLOBAL: LEGOBATMAN 0x009604b4
i32 g_unk009604b4 = -1;
// GLOBAL: LEGOBATMAN 0x009604b8
i32 g_unk009604b8 = -1;
// GLOBAL: LEGOBATMAN 0x009604bc
i32 g_unk009604bc = -1;
// GLOBAL: LEGOBATMAN 0x009604c0
i32 g_unk009604c0 = -1;
// GLOBAL: LEGOBATMAN 0x009604c4
i32 g_unk009604c4 = -1;
// GLOBAL: LEGOBATMAN 0x009604c8
i32 g_unk009604c8 = -1;
// GLOBAL: LEGOBATMAN 0x009604cc
i32 g_unk009604cc = -1;
// GLOBAL: LEGOBATMAN 0x009604d0
i32 LEGOCONTEXT_WEAPONIN = -1;
// GLOBAL: LEGOBATMAN 0x009604d4
i32 LEGOCONTEXT_WEAPONOUT = -1;
// GLOBAL: LEGOBATMAN 0x009604d8
i32 g_unk009604d8 = -1;
// GLOBAL: LEGOBATMAN 0x009604dc
i32 g_unk009604dc = -1;
// GLOBAL: LEGOBATMAN 0x009604e0
i32 g_unk009604e0 = -1;
// GLOBAL: LEGOBATMAN 0x009604e4
i32 g_unk009604e4 = -1;
// GLOBAL: LEGOBATMAN 0x009604e8
i32 g_unk009604e8 = -1;
// GLOBAL: LEGOBATMAN 0x009604ec
i32 g_unk009604ec = -1;
// GLOBAL: LEGOBATMAN 0x009604f0
i32 g_unk009604f0 = -1;
// GLOBAL: LEGOBATMAN 0x009604f4
i32 g_unk009604f4 = -1;
// GLOBAL: LEGOBATMAN 0x009604f8
i32 g_unk009604f8 = -1;
// GLOBAL: LEGOBATMAN 0x009604fc
i32 LEGOCONTEXT_SUPERCARRY = -1;
// GLOBAL: LEGOBATMAN 0x00960500
i32 g_unk00960500 = -1;
// GLOBAL: LEGOBATMAN 0x00960504
i32 g_unk00960504 = -1;
// GLOBAL: LEGOBATMAN 0x00960508
i32 g_unk00960508 = -1;
// GLOBAL: LEGOBATMAN 0x0096050c
i32 g_unk0096050c = -1;
// GLOBAL: LEGOBATMAN 0x00960510
i32 g_unk00960510 = -1;
// GLOBAL: LEGOBATMAN 0x00960514
i32 g_unk00960514 = -1;
// GLOBAL: LEGOBATMAN 0x00960518
i32 g_unk00960518 = -1;
// GLOBAL: LEGOBATMAN 0x0096051c
i32 g_unk0096051c = -1;
// GLOBAL: LEGOBATMAN 0x00960520
i32 g_unk00960520 = -1;
// GLOBAL: LEGOBATMAN 0x00960524
i32 g_unk00960524 = -1;
// GLOBAL: LEGOBATMAN 0x00960528
i32 LEGOCONTEXT_SPECIALMOVE = -1;
// GLOBAL: LEGOBATMAN 0x0096052c
i32 g_unk0096052c = -1;
// GLOBAL: LEGOBATMAN 0x00960530
i32 g_unk00960530 = -1;
// GLOBAL: LEGOBATMAN 0x00960534
i32 g_unk00960534 = -1;
// GLOBAL: LEGOBATMAN 0x00960538
i32 g_unk00960538 = -1;
// GLOBAL: LEGOBATMAN 0x0096053c
i32 g_unk0096053c = -1;
// GLOBAL: LEGOBATMAN 0x00960540
i32 g_unk00960540 = -1;
// GLOBAL: LEGOBATMAN 0x00960544
i32 g_unk00960544 = -1;
// GLOBAL: LEGOBATMAN 0x00960548
i32 g_unk00960548 = -1;
// GLOBAL: LEGOBATMAN 0x0096054c
i32 g_unk0096054c = -1;
// GLOBAL: LEGOBATMAN 0x00960550
i32 g_unk00960550 = -1;
// GLOBAL: LEGOBATMAN 0x00960554
i32 g_unk00960554 = -1;
// GLOBAL: LEGOBATMAN 0x00960558
i32 LEGOCONTEXT_TECHNO = -1;
// GLOBAL: LEGOBATMAN 0x0096055c
i32 g_unk0096055c = -1;
// GLOBAL: LEGOBATMAN 0x00960560
i32 g_unk00960560 = -1;
// GLOBAL: LEGOBATMAN 0x00960564
i32 g_unk00960564 = -1;
// GLOBAL: LEGOBATMAN 0x00960568
i32 g_unk00960568 = -1;
// GLOBAL: LEGOBATMAN 0x0096056c
i32 g_unk0096056c = -1;
// GLOBAL: LEGOBATMAN 0x00960570
i32 g_unk00960570 = -1;
// GLOBAL: LEGOBATMAN 0x00960574
i32 g_unk00960574 = -1;
// GLOBAL: LEGOBATMAN 0x00960578
i32 g_unk00960578 = -1;
// GLOBAL: LEGOBATMAN 0x0096057c
i32 g_unk0096057c = -1;
// GLOBAL: LEGOBATMAN 0x00960580
i32 g_unk00960580 = -1;
// GLOBAL: LEGOBATMAN 0x00960584
i32 g_unk00960584 = -1;
// GLOBAL: LEGOBATMAN 0x00960588
i32 g_unk00960588 = -1;
// GLOBAL: LEGOBATMAN 0x0096058c
i32 g_unk0096058c = -1;
// GLOBAL: LEGOBATMAN 0x00960590
i32 g_unk00960590 = -1;
// GLOBAL: LEGOBATMAN 0x00960594
i32 g_unk00960594 = -1;
// GLOBAL: LEGOBATMAN 0x00960598
i32 g_unk00960598 = -1;
// GLOBAL: LEGOBATMAN 0x0096059c
i32 g_unk0096059c = -1;
// GLOBAL: LEGOBATMAN 0x009605a0
i32 g_unk009605a0 = -1;
// GLOBAL: LEGOBATMAN 0x009605a4
i32 g_unk009605a4 = -1;
// GLOBAL: LEGOBATMAN 0x009605a8
i32 g_unk009605a8 = -1;
// GLOBAL: LEGOBATMAN 0x009605ac
i32 g_unk009605ac = -1;
// GLOBAL: LEGOBATMAN 0x009605b0
i32 g_unk009605b0 = -1;
// GLOBAL: LEGOBATMAN 0x009605b4
i32 g_unk009605b4 = -1;
// GLOBAL: LEGOBATMAN 0x009605b8
i32 g_unk009605b8 = -1;
// GLOBAL: LEGOBATMAN 0x009605bc
i32 g_unk009605bc = -1;
// GLOBAL: LEGOBATMAN 0x009605c0
i32 g_unk009605c0 = -1;
// GLOBAL: LEGOBATMAN 0x0096067c
i32 PlayerID[2] = {-1, -1};
// GLOBAL: LEGOBATMAN 0x00960684
i32 g_unk00960684[2] = {-1, -1};
// GLOBAL: LEGOBATMAN 0x0096068c
i32 g_unk0096068c[2] = {-1, -1};

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005c11b0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// The NuSinApprox/NuCosApprox copies at 0x5c11d0/0x5c1270 are annotated in
// batman/players_unk.cpp: their callers (0x5c1d80, LoseHitPoints) are there.
static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);

struct EQUIVALENTOBJECTGROUP_s {
  i16 object_count;
  i16 byte_size;
  nuhspecial_s objects[];
};

i32 NuSpecialExistsFn(nuhspecial_s *sp);

i32 NuSpecialCompare(nuhspecial_s *first, nuhspecial_s *second);

i32 NuSpecialGetVisibilityFn(nuhspecial_s *sp);

// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];
// GLOBAL: LEGOBATMAN 0x00960894
extern WORLDINFO_s *WORLD;

struct RememberLevelData_s {
  u8 pad0[0x64];
  u32 flags; // 0x64
};

struct RememberCharData_s {
  u8 pad0[4];
  u32 model_flags; // 0x04
  u8 pad8[0x48 - 8];
};

struct RememberGameCharData_s {
  u8 pad0[0x148];
  u32 flags148; // 0x148
  u8 pad14c[0x22b - 0x14c];
  u8 b22b; // 0x22b
  u8 pad22c[0x240 - 0x22c];
};

// GLOBAL: LEGOBATMAN 0x00acb6c0
extern i32 g_unk00acb6c0;
// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 VehicleArea;
// GLOBAL: LEGOBATMAN 0x00ab0950
extern i32 GAMEDEMO;
struct CHARACTERDATA;
// GLOBAL: LEGOBATMAN 0x00acb81c
extern CHARACTERDATA *CDataList;
struct GAMECHARACTERDATA_s;
// GLOBAL: LEGOBATMAN 0x00acb82c
extern GAMECHARACTERDATA_s *GCDataList;

i32 Collection_Got(i32 id);

// FUNCTION: LEGOBATMAN 0x005c16b0
void SetPlayerIDs(i32 id0, i32 id1) {
  PlayerID[0] = id0;
  PlayerID[1] = id1;
  if (id0 != -1) {
    u32 flags = ((RememberGameCharData_s *)GCDataList)[id0].flags148;
    if (flags & 0x100000)
      g_unk00960684[0] = id0;
    else if (flags & 0x200000)
      g_unk0096068c[0] = id0;
  }
  if (id1 != -1) {
    u32 flags = ((RememberGameCharData_s *)GCDataList)[id1].flags148;
    if (flags & 0x100000)
      g_unk00960684[1] = id1;
    else if (flags & 0x200000)
      g_unk0096068c[1] = id1;
  }
}

// FUNCTION: LEGOBATMAN 0x005c1730
void RememberPlayerIDs(i32 a, i32 b, i32 c) {
  if (g_unk00acb6c0 != 0 || VehicleArea != 0 || GAMEDEMO != 0) {
    return;
  }
  if (a == 0) {
    u32 flags = ((RememberLevelData_s *)WORLD->current_level)->flags;
    if (!(flags & 2) || (flags & 0x4e0)) {
      return;
    }
  }
  i32 ids[2];
  ids[0] = b;
  ids[1] = c;
  for (i32 i = 0; i < 2; i++) {
    i32 id = ids[i];
    if (id != -1 &&
        !(((RememberCharData_s *)CDataList)[id].model_flags & 0x2000) &&
        id != PlayerID[i]) {
      i32 got = Collection_Got(id);
      if (got != 0 && got == 1) {
        if (((RememberGameCharData_s *)GCDataList)[id].b22b != 0 &&
            id != PlayerID[(i - 1) & 1]) {
          PlayerID[i] = id;
          if (((RememberGameCharData_s *)GCDataList)[id].flags148 & 0x100000) {
            g_unk00960684[i] = id;
          } else if (((RememberGameCharData_s *)GCDataList)[id].flags148 &
                     0x200000) {
            g_unk0096068c[i] = id;
          }
        }
      }
    }
  }
  if (b != c && b == PlayerID[1] && c == PlayerID[0]) {
    i32 tmp = PlayerID[0];
    PlayerID[0] = PlayerID[1];
    PlayerID[1] = tmp;
  }
}

// FUNCTION: LEGOBATMAN 0x005c18f0
i32 Players_AveragePos(nuvec_s *position, SOCKPOSITION_s *socket_position) {
  nuvec_s total = {0.0f, 0.0f, 0.0f};
  f32 player_count = 0.0f;

  for (i32 i = 0; i < 2; i++) {
    if (Player[i] != 0 && (Player[i]->flags1fc & 0x80)) {
      NuVecAdd(&total, &total, &Player[i]->position);
      player_count += 1.0f;
    }
  }

  if (player_count > 0.0f) {
    NuVecScale(position, &total, 1.0f / player_count);
    if (socket_position != 0) {
      ComplexSockPosition(WORLD->sock_sys, position, -1, -1, socket_position);
    }
    return 1;
  }

  if (socket_position != 0) {
    socket_position->sock_index = -1;
  }
  return 0;
}

struct Unk00ad2110 {
  u32 pad0[0x28 / 4];
  f32 f28; // 0x28
};

// GLOBAL: LEGOBATMAN 0x00ab3980
extern GameObject_s *player;
// GLOBAL: LEGOBATMAN 0x00ab3984
extern GameObject_s *player2;
struct GIZAIMESSAGE_s;
// GLOBAL: LEGOBATMAN 0x00ad2110
extern GIZAIMESSAGE_s *g_unk00ad2110;

// FUNCTION: LEGOBATMAN 0x005c19c0
void SetPlayer() {
  if (Player[0] != 0 && (Player[0]->flags1fc & 0x80)) {
    player = Player[0];
    if (Player[0]->flags1418 & 0x800)
      player = Player[0]->p1158;
    if (Player[1] != 0 && (Player[1]->flags1fc & 0x80)) {
      player2 = Player[1];
      if (Player[1]->flags1418 & 0x800)
        player2 = Player[1]->p1158;
    } else {
      player2 = 0;
    }
  } else if (Player[1] != 0 && (Player[1]->flags1fc & 0x80)) {
    player = Player[1];
    player2 = 0;
    if (Player[1]->flags1418 & 0x800)
      player = Player[1]->p1158;
  } else {
    player = 0;
  }
  if ((Unk00ad2110 *)g_unk00ad2110 != 0) {
    f32 v = player2 != 0 ? 1.0f : 0.0f;
    ((Unk00ad2110 *)g_unk00ad2110)->f28 = v;
  }
}

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);

typedef struct PORTALDOOR_s {
  nuhspecial_s special; // 0x00
  u16 flags;            // 0x0c
  u8 portal_id;         // 0x0e
  u8 pad_0f;
} PORTALDOOR;

// from saga legoapi/gizmos/transport/gizportal.cpp
// FUNCTION: LEGOBATMAN 0x005c8a00
void PortalDoors_Configure(WORLDINFO_s *world, char *config) {
  world->portal_doors = NULL;
  world->portal_door_count = 0;
  if (world->scn140 == NULL)
    return;

  NUFPAR *parser = NuFParCreateMem("portaldoors", config, 0xffff);
  if (parser == NULL)
    return;

  world->buf104.addr = (world->buf104.addr + 3) & ~3;
  PORTALDOOR *portal_door = (PORTALDOOR *)world->buf104.void_ptr;
  world->portal_doors = portal_door;

  while (NuFParGetLine(parser) != 0) {
    NuFParGetWord(parser);
    if (NuStrICmp(parser->word_buf, "portaldoor") != 0)
      continue;

    memset(portal_door, 0, sizeof(PORTALDOOR));
    if (NuFParGetWord(parser) == 0 ||
        NuSpecialFind(world->scn140, &portal_door->special, parser->word_buf,
                      1) == 0)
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
    world->buf104.addr = ((u32)portal_door + 15) & ~15;
  else
    world->portal_doors = NULL;
}

nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *special);
extern "C" f32 NuAnimEndFrameOld(void *animation);
struct NUGSCN_s;
void NuPortalSetActive(NUGSCN_s *scene, i32 portal_id, i32 active);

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
        NuPortalSetActive((NUGSCN_s *)world->scn140, door->portal_id, 1);
        door->flags = (door->flags & ~4) | 2;
      }
    } else if ((flags & 2) || !(flags & 4)) {
      NuPortalSetActive((NUGSCN_s *)world->scn140, door->portal_id, 0);
      door->flags = (door->flags & ~2) | 4;
    }
  }
}

// from saga legoapi/items/objects/objectsall.cpp
// FUNCTION: LEGOBATMAN 0x005c8c90
void EquivalentObjects_Configure(WORLDINFO_s *world, char *config) {
  world->equivalent_groups = NULL;
  world->equivalent_group_count = 0;
  if (world->scn140 == NULL)
    return;

  NUFPAR *parser = NuFParCreateMem("equivalentobjects", config, 0xffff);
  if (parser == NULL)
    return;

  world->buf104.addr = (world->buf104.addr + 3) & ~3;
  u8 *cursor = world->buf104.u8_ptr;
  world->equivalent_groups = (EQUIVALENTOBJECTGROUP_s *)cursor;
  while (NuFParGetLine(parser) != 0) {
    NuFParGetWord(parser);
    if (NuStrICmp(parser->word_buf, "equivalentobjects") != 0)
      continue;

    EQUIVALENTOBJECTGROUP_s *group = (EQUIVALENTOBJECTGROUP_s *)cursor;
    group->object_count = 0;
    group->byte_size = 4;
    while (NuFParGetWord(parser) != 0) {
      if (NuSpecialFind(world->scn140, &group->objects[group->object_count],
                        parser->word_buf, 1) != 0) {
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
    world->buf104.addr = ((u32)cursor + 15) & ~15;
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
