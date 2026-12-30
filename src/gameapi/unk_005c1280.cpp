// gameapi/unk_005c1280.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../batman/batman_types.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/gamelib/socksys_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec4.h"
#include "../nu2api/numath/nuvec_api.h"
#include "area_unk.h"
#include "customiser_settings_unk.h"
#include "emptystring_unk.h"
#include "fadesys_unk.h"
#include "gameapi_types.h"
#include "gamecamera_unk.h"
#include "gamemsg_unk.h"
#include "gameobject1144_unk.h"
#include "gamepads_unk.h"
#include "hint_unk.h"
#include <stddef.h>
#include <stdio.h>
// GLOBAL: LEGOBATMAN 0x00960674
i32 g_unk00960674 = 4;
// GLOBAL: LEGOBATMAN 0x00960678
i32 g_unk00960678 = 6;
// GLOBAL: LEGOBATMAN 0x0096067c
i32 PlayerID[2] = {-1, -1};
// GLOBAL: LEGOBATMAN 0x00960684
i32 g_unk00960684[2] = {-1, -1};
// GLOBAL: LEGOBATMAN 0x0096068c
i32 g_unk0096068c[2] = {-1, -1};
// GLOBAL: LEGOBATMAN 0x0096069c
f32 TOGGLEHOLDTIME = 1.0f;
// GLOBAL: LEGOBATMAN 0x009606a0
f32 TOGGLEREPEATTIME = 0.25f;
// GLOBAL: LEGOBATMAN 0x009606a4
f32 PANEL_HITPOINTSX = 0.65f;
// GLOBAL: LEGOBATMAN 0x009606a8
f32 PANEL_HEARTY = -0.045f;
// GLOBAL: LEGOBATMAN 0x009606ac
f32 HEARTSIZE = 0.195f;
// GLOBAL: LEGOBATMAN 0x009606b0
f32 g_unk009606b0 = 0.3f;
// GLOBAL: LEGOBATMAN 0x009606b4
f32 g_unk009606b4 = 0.14f;
// GLOBAL: LEGOBATMAN 0x009606b8
f32 BOSSHEARTY = 0.47f;
// GLOBAL: LEGOBATMAN 0x009606bc
f32 BOSSHEARTSIZE = 0.2f;
// GLOBAL: LEGOBATMAN 0x009606c0
f32 g_unk009606c0 = 0.6125f;
// GLOBAL: LEGOBATMAN 0x009606c4
f32 g_unk009606c4 = 0.16f;
// GLOBAL: LEGOBATMAN 0x00960710
f32 LOSEHEARTMSGTIME = 0.4f;
// GLOBAL: LEGOBATMAN 0x00960714
f32 LOSEHEARTMSGSCALE2 = 4.0f;
// GLOBAL: LEGOBATMAN 0x00ab3710
PLAYERSTARTENTRY PlayerStart[8] = {0};
// GLOBAL: LEGOBATMAN 0x00ab3790
nuvec_s plr_lastpos = {0};
// GLOBAL: LEGOBATMAN 0x00ab37a0
char g_unk00ab37a0[8][0x38] = {0};
// GLOBAL: LEGOBATMAN 0x00ab3960
GameObject_s *Player[8] = {0};
// GLOBAL: LEGOBATMAN 0x00ab3980
GameObject_s *player = 0;
// GLOBAL: LEGOBATMAN 0x00ab3984
GameObject_s *player2 = 0;
// GLOBAL: LEGOBATMAN 0x00ab3988
i32 g_unk00ab3988 = 0;
// GLOBAL: LEGOBATMAN 0x00ab398c
i32 UsePlayerList = 0;
// GLOBAL: LEGOBATMAN 0x00ab3990
i32 g_unk00ab3990 = 0;
// GLOBAL: LEGOBATMAN 0x00ab3994
u8 *g_unk00ab3994 = 0;
// GLOBAL: LEGOBATMAN 0x00ab3998
i32 (*g_unk00ab3998)(void *obj) = 0;
// GLOBAL: LEGOBATMAN 0x00ab399c
f32 g_unk00ab399c[2] = {0};
// GLOBAL: LEGOBATMAN 0x00ab39a4
i32 (*g_unk00ab39a4)(char *) = 0;
// GLOBAL: LEGOBATMAN 0x00ab39a8
void (*Player_ClearContextFn)(GameObject_s *object, i32 mode) = 0;
// GLOBAL: LEGOBATMAN 0x00ab39ac
void (*SetPlayerControlFn)(GameObject_s *object) = 0;
// GLOBAL: LEGOBATMAN 0x00ab39b0
i32 FULLDEBUGTOGGLE = 0;
// GLOBAL: LEGOBATMAN 0x00ab39b4
i32 LIFTPLAYER = 0;
// GLOBAL: LEGOBATMAN 0x00ab39b8
i32 (*Player_ToggleSubCharacterFn)(GameObject_s *, i32, i32) = 0;
// GLOBAL: LEGOBATMAN 0x00ab39bc
void (*Player_ToggledCharacterFn)(GameObject_s *, i32) = 0;
// GLOBAL: LEGOBATMAN 0x00ab39c0
i32 g_unk00ab39c0 = 0;
// GLOBAL: LEGOBATMAN 0x00ab39c4
GameObject_s *drawbosshitpoints = 0;
// GLOBAL: LEGOBATMAN 0x00ab39c8
i32 g_unk_00ab39c8 = 0;

struct EDATA_s {
  u8 pad[0x20];
};
struct DOOR_s {
  u8 pad0[0xa0];
  nugspline_s *spline; // 0xa0
};
struct nugscn_s;
struct PLAYER_SOCK_START {
  i32 f0;
  i32 f4;
};
union PLAYER_POSITION_SOCK {
  i32 sock[14];
  PLAYER_SOCK_START start;
};
struct Unk00648d80Obj;
// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s v000;
// GLOBAL: LEGOBATMAN 0x00963194
extern i32 PlayerStartSplineIndex;
// GLOBAL: LEGOBATMAN 0x0096389c
extern i32 hub_from_superstory;
// GLOBAL: LEGOBATMAN 0x009638a0
extern i32 g_unk009638a0;
// GLOBAL: LEGOBATMAN 0x009638a4
extern i32 hub_startoutsidebonusdoor_area;
// GLOBAL: LEGOBATMAN 0x009638a8
extern i32 hub_from_arcade;
// GLOBAL: LEGOBATMAN 0x00aca34c
extern i32 g_unk00aca34c;
// GLOBAL: LEGOBATMAN 0x00acb6bc
extern i32 RenderHubFromCutscenePlayer;
// GLOBAL: LEGOBATMAN 0x00acb6c0
extern i32 g_unk00acb6c0;
// GLOBAL: LEGOBATMAN 0x00aca554
extern AREADATA_s *ADataList;
// GLOBAL: LEGOBATMAN 0x00ad11c0
extern EDATA_s *EDataList;
// GLOBAL: LEGOBATMAN 0x00acb000
extern char Door_ExitName[];
// GLOBAL: LEGOBATMAN 0x00acb040
extern char Door_ExitCameraSplineName[];
// GLOBAL: LEGOBATMAN 0x00acb064
extern nugspline_s *Door_CutSpline;
// GLOBAL: LEGOBATMAN 0x00acb068
extern i32 Door_UseCutCam;
// GLOBAL: LEGOBATMAN 0x00acafd4
extern nuvec_s Door_CutCamPos0;
// GLOBAL: LEGOBATMAN 0x00acafe8
extern nuvec_s Door_CutCamPos1;
extern NUVEC4 g_unk00963900;
// The two players' start positions.
// GLOBAL: LEGOBATMAN 0x00acb6f0
extern __declspec(align(16)) NUVEC4 g_unk00acb6f0[2];

i32 qrand(void);
i32 FUN_00648d80(Unk00648d80Obj *o, u32 mask, u32 value);
u8 *FindDoorEntry_00615490(WORLDINFO_s *ctx, i32 level, i32 id, nuvec_s *pos);
DOOR_s *Door_FindByName(WORLDINFO_s *world, char *name);
int NuStrCpy(char *dst, const char *src);
i32 StartDoorPositions(void);
nugspline_s *NuSplineFind(nugscn_s *scene, char *name);
// FUNCTION: LEGOBATMAN 0x005c11b0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x005c11d0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005c1270
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005c1280
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// from saga-pc legoapi/players.cpp
// FUNCTION: LEGOBATMAN 0x005c12a0
void Players_InitPositions(WORLDINFO_s *world) {
  i32 bonus = world->area != NULL && (world->area->flags & 4) != 0;
  nugspline_s *spline;
  i32 first_pair;
  i32 index;
  for (index = 0; index < 8; ++index) {
    PlayerStart[index].pos = &v000;
    PlayerStart[index].angle = 0;
  }
  if (world->start_door != NULL && !bonus) {
    spline = world->start_door->spline;
    first_pair = 2;
  } else {
    if (PlayerStartSplineIndex != -1) {
      spline = world->camera_splines[PlayerStartSplineIndex];
    } else {
      spline = NULL;
    }
    first_pair = 0;
  }
  if (spline != NULL) {
    i32 pair = first_pair;
    for (index = 0; index < 8; ++index) {
      nuvec_s direction;
      i32 point = pair * 2;
      PlayerStart[index].pos = &spline->pts[point];
      NuVecSub(&direction, &spline->pts[point + 1], PlayerStart[index].pos);
      PlayerStart[index].angle = NuAtan2D(direction.x, direction.z);
      ++pair;
      if (pair * 2 + 2 > spline->length) {
        pair = first_pair;
      }
    }
    if (bonus && spline->length >= 4) {
      i32 count = spline->length / 4;
      i32 start = qrand() / (65535 / count + 1) * 4;
      PlayerStart[0].pos = &spline->pts[start];
      PlayerStart[0].angle =
          NuAtan2D(spline->pts[start + 1].x - PlayerStart[0].pos->x,
                   spline->pts[start + 1].z - PlayerStart[0].pos->z);
      PlayerStart[1].pos = &spline->pts[start + 2];
      PlayerStart[1].angle =
          NuAtan2D(spline->pts[start + 3].x - PlayerStart[0].pos->x,
                   spline->pts[start + 3].z - PlayerStart[1].pos->z);
    }
  }
  if ((world->area != NULL && (world->area->flags & 0x40) != 0 &&
       g_unk00aca34c != world->area_index &&
       RenderHubFromCutscenePlayer == 0) ||
      g_unk00acb6c0 != 0) {
    void *door = NULL;
    if (hub_from_superstory != -1) {
      i32 area =
          FUN_00648d80((Unk00648d80Obj *)&EDataList[hub_from_superstory], 5, 5);
      door = FindDoorEntry_00615490((WORLDINFO_s *)world, area, -1, NULL);
    } else if (g_unk009638a0 != -1) {
      door = Door_FindByName(world, "mission_door");
    } else if (hub_from_arcade != -1) {
      door = Door_FindByName(world, "door_to_network");
    } else if (hub_startoutsidebonusdoor_area != -1) {
      door = FindDoorEntry_00615490((WORLDINFO_s *)world,
                                    hub_startoutsidebonusdoor_area, -1, NULL);
    } else if (g_unk00acb6c0 != 0) {
      door = Door_FindByName(world, "door_from_cutscene");
    } else if (g_unk00aca34c != -1) {
      i32 area;
      i32 episode;
      if ((ADataList[g_unk00aca34c].flags & 4) != 0 &&
          (episode = (i8)ADataList[g_unk00aca34c].episode_index) != -1) {
        area = FUN_00648d80((Unk00648d80Obj *)&EDataList[episode], 5, 5);
        if (area == -1) {
          area = g_unk00aca34c;
        }
      } else {
        area = g_unk00aca34c;
      }
      door = FindDoorEntry_00615490((WORLDINFO_s *)world, area, -1, NULL);
    }
    if (door != NULL) {
      NuStrCpy(Door_ExitName, (const char *)door);
    }
  }
  StartDoorPositions();
  Door_CutSpline = NULL;
  if (Door_ExitCameraSplineName[0] != '\0') {
    nugspline_s *camera =
        NuSplineFind(world->current_gscn, Door_ExitCameraSplineName);
    Door_CutSpline = camera;
    if (camera != NULL) {
      Door_CutCamPos0 = camera->pts[0];
      Door_CutCamPos1 = camera->pts[1];
    } else {
      Door_UseCutCam = 0;
    }
  }
  Door_ExitCameraSplineName[0] = '\0';
  if (g_unk00acb6c0 != 0) {
    PlayerStart[0].pos = (nuvec_s *)&g_unk00acb6f0[0];
    PlayerStart[1].pos = (nuvec_s *)&g_unk00acb6f0[1];
  }
  for (index = 0; index < 8; ++index) {
    PLAYER_POSITION_SOCK position;
    ComplexSockPosition(world->sock_sys, PlayerStart[index].pos, -1, -1,
                        (SOCKPOSITION *)position.sock);
    *(PLAYER_SOCK_START *)PlayerStart[index].pad_0x4 = position.start;
  }
  if (world->area != NULL && (world->area->flags & 0x40) != 0) {
    hub_from_superstory = -1;
    g_unk009638a0 = -1;
    hub_from_arcade = -1;
    RenderHubFromCutscenePlayer = 0;
  }
}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// The NuSinApprox/NuCosApprox copies at 0x5c11d0/0x5c1270 are annotated in
// batman/players_unk.cpp: their callers (0x5c1d80, LoseHitPoints) are there.
static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);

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

struct Unk00ad2110 {
  u32 pad0[0x28 / 4];
  f32 f28; // 0x28
};

struct GIZAIMESSAGE_s;
// GLOBAL: LEGOBATMAN 0x00ad2110
extern GIZAIMESSAGE_s *g_unk00ad2110;

// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
struct APICHARSYS_s;
// GLOBAL: LEGOBATMAN 0x00a94740
extern APICHARSYS_s *apicharsys;
extern f32 FRAMETIME;
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
u64 Cheats_CheckFlags(u64 flags);
extern i32 MiniCutCam;
u64 Cheats_CheckFlags(u64 flags);
extern i32 FreePlay;
extern f32 FRAMETIME;
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

// GLOBAL: LEGOBATMAN 0x00ab0894
extern i32 FreePlay;
// The players TU's sin/cos copies (callers 0x5c1d80 and LoseHitPoints; the
// copies sit before SetPlayerIDs, which is in gameapi/gameobjects_unk.cpp).

// FUNCTION: LEGOBATMAN 0x005c1860
GameObject_s *Player_FindByID(i32 id) {
  for (i32 i = 0; i < 8; i++) {
    GameObject_s *object = Player[i];
    if (object != 0 && (object->flags1fc & 1) && (object->flags1fc & 0x1000) &&
        object->character_id == id)
      return object;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005c18b0
nuvec_s *Player_StartPos(GameObject_s *obj) {
  i32 index;
  if (obj->b24c >= 0 && obj->b24c < 8) {
    index = obj->b24c;
  } else {
    index = obj->object_id;
  }
  index %= 8;
  return PlayerStart[index].pos != 0 ? PlayerStart[index].pos
                                     : PlayerStart[0].pos;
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

struct CHARACTERDATA_s {
  u8 pad0[4];
  u32 model_flags; // 0x04
  u8 pad8[0x16 - 8];
  i16 icon_special; // 0x16
  u8 pad18[0x48 - 0x18];
};

struct Unk00a94740Entry {
  u8 pad0[0xc];
  i32 *abilities; // 0x0c
  u8 pad10[0x6c - 0x10];
};

struct Unk00a94740 {
  i32 count; // 0x00, AvailableToPlayer loop bound
  u8 pad4[0x18 - 4];
  Unk00a94740Entry *entries; // 0x18
  i16 *character_entry;      // 0x1c, -1 = none
};

// GLOBAL: LEGOBATMAN 0x00961a44
extern i16 g_unk00961a44;

// FUNCTION: LEGOBATMAN 0x005c1aa0
i32 CanPullLevers(i32 character_id) {
  u32 flags = ((CHARACTERDATA_s *)CDataList)[character_id].model_flags;
  if ((flags & 0x01000010) == 0x01000010)
    return 0;
  if (flags & 0x00040088)
    return 1;
  if (g_unk00961a44 != 0) {
    i16 entry = ((Unk00a94740 *)apicharsys)->character_entry[character_id];
    if (entry != -1 &&
        ((Unk00a94740 *)apicharsys)->entries[entry].abilities[g_unk00961a44] !=
            0)
      return 1;
  }
  return 0;
}

void ReleaseBuildIt(GameObject_s *object, i32 a);
void FUN_00659fb0(GameObject_s *object);
void FUN_00606d20(GameObject_s *object);
void SuperCarry_Release(GameObject_s *object);
i32 FUN_0062fc50(GameObject_s *object);
void ClearInnerFlag4(GameObject_s *object);
void Unk005f1f50(GameObject_s *object);
void Lever_Release(GameObject_s *object);
void ZipUp_Release(GameObject_s *object);

// FUNCTION: LEGOBATMAN 0x005c1b10
void Player_ClearContext(GameObject_s *object, i32 mode) {
  ReleaseBuildIt(object, 0);
  FUN_00659fb0(object);
  if (Player_ClearContextFn != 0)
    Player_ClearContextFn(object, mode);
  FUN_00606d20(object);
  SuperCarry_Release(object);
  FUN_0062fc50(object);
  object->flags1310 &= ~0x6000;
  ClearInnerFlag4(object);
  Unk005f1f50(object);
  Lever_Release(object);
  ZipUp_Release(object);
}

// GLOBAL: LEGOBATMAN 0x009604c0
extern i32 g_unk009604c0;

void ReleaseTakeOver(GameObject_s *object, i32 unk);

// FUNCTION: LEGOBATMAN 0x005c1b80
void Player_ResetContexts(GameObject_s *object) {
  object->f9e8 = 0.0f;
  object->b9ec = -1;
  if (object->flags130c & 0x80000)
    object->weapon_scale = 1.0f;
  else
    object->weapon_scale = 0.0f;
  object->weapon_scale_rate = 5.0f;
  object->f11cc = 0.0f;
  object->weapon_scale_state = 0;
  object->communicate_blend = 0.0f;
  object->character_context = -1;
  object->jump_reentry_timer = 0.0f;
  object->jump_sequence = 0;
  object->action_movement_state = 0;
  object->p112c->runtime_flags &= ~4;
  object->p112c->runtime_flags &= ~0x10;
  object->flags130c &= ~0x400;
  object->force_action_target = 0;
  object->i11b0 = 0;
  i32 r = qrand();
  object->f11f0 = 0.0f;
  object->quick_shoot_timer = 0.0f;
  object->f1208 = 0.0f;
  object->f11d0 = 0.0f;
  object->combo_style = r / 0x8000;
  object->f1228 = 0.0f;
  object->fall_animation_timer = 0.0f;
  object->s12fc = -1;
  object->s1300 = -1;
  object->s1302 = -1;
  object->s9d2 = 0;
  object->b9d8 = 0;
  object->jump_variant_state = 0;
  if (object->character_context == g_unk009604c0)
    ReleaseTakeOver(object, 1);
  object->f1250 = 0.0f;
  object->f1264 = 0.0f;
  object->f1270 = 0.0f;
  object->f1274 = 0.0f;
}

struct Flags1fc {
  u32 low : 7;
  u32 active : 1; // bit 7
  u32 high : 24;
};

// FUNCTION: LEGOBATMAN 0x005c1cc0
void SetPlayerControl(GameObject_s *object, i32 on) {
  ((Flags1fc *)&object->flags1fc)->active = on;
  if (SetPlayerControlFn != 0)
    SetPlayerControlFn(object);
  if ((object->flags1fc & 0x80) && (object->b24c == 0 || object->b24c == 1))
    g_unk00ab399c[object->b24c] = 0.0f;
}

i32 RotDiff(u16 current, u16 target);

// FUNCTION: LEGOBATMAN 0x005c1d20
i32 MovingBackwards(GameObject_s *object) {
  GAMEPAD_s *pad = object->p112c;
  i32 difference;
  if (pad->operator_data != 0 && pad->input_magnitude != 0.0f) {
    difference = RotDiff(object->p112c->input_angle + GameCam->input_yaw,
                         object->movement_angle);
    if (difference < -0x4000 || difference > 0x4000) {
      return 1;
    }
  }
  return 0;
}

extern CHARCONTEXTINFO *CInfo;
extern i32 HIGHGAMEOBJECT;
f32 SeekValF(f32 current, f32 target, f32 rate);

// from saga-pc legoapi/players.cpp (PushAway)
// FUNCTION: LEGOBATMAN 0x005c1d80
void PushAway(nuvec_s *position, f32 radius, i32 minimum, i32 maximum,
              i32 object_, i32 excluded, i32 excluded_count,
              f32 speed_multiplier, i32 flags) {
  GameObject_s *object = (GameObject_s *)object_;
  i32 count;
  nuvec_s bounds_min;
  nuvec_s bounds_max;
  nuvec_s target;
  if (object == NULL) {
    object = Obj;
    count = HIGHGAMEOBJECT;
  } else {
    count = 1;
  }
  if (minimum == 0 || maximum == 0) {
    bounds_min.x = position->x - radius;
    bounds_min.y = position->y - radius;
    bounds_min.z = position->z - radius;
    bounds_max.x = position->x + radius;
    bounds_max.y = position->y + radius;
    bounds_max.z = position->z + radius;
    minimum = (i32)&bounds_min;
    maximum = (i32)&bounds_max;
  }
  for (i32 i = 0; i < count; ++i, ++object) {
    i32 found = 0;
    if (excluded != 0) {
      for (i32 j = 0; j < excluded_count; ++j) {
        if (object == ((GameObject_s **)excluded)[j]) {
          found = 1;
        }
      }
    }
    if (found) {
      continue;
    }
    u32 state = object->flags1fc;
    if (!(state & 1) || !(state & 0x1000) || object->b257 != 0 ||
        (object->flags130c & 0x20) != 0) {
      continue;
    }
    if ((state & 2) && !(flags & 0x40)) {
      continue;
    }
    if (flags & 4) {
      if (!(state & 0x80)) {
        continue;
      }
    } else if (flags & 8) {
      if (state & 0x80) {
        continue;
      }
    }
    if (flags & 0x10) {
      if (object->b24c == -1) {
        continue;
      }
    } else if (flags & 0x20) {
      if (object->b24c != -1) {
        continue;
      }
    }
    if ((flags & 2) && object->ground_flags == 0) {
      continue;
    }
    if (CInfo[object->character_context].flags & 0x40000000) {
      continue;
    }
    if (object->p54->p24->flags13c & 0x8000) {
      continue;
    }
    nuvec_s *low = (nuvec_s *)minimum;
    nuvec_s *high = (nuvec_s *)maximum;
    if (low->x > object->collision_max.x || high->x < object->collision_min.x ||
        low->z > object->collision_max.z || high->z < object->collision_min.z) {
      continue;
    }
    if ((flags & 1) && (low->y > object->collision_max.y ||
                        high->y < object->collision_min.y)) {
      continue;
    }
    f32 combined_radius = object->radius + radius;
    f32 dx = object->position.x - position->x;
    f32 dz = object->position.z - position->z;
    combined_radius *= combined_radius;
    if (dx * dx + dz * dz < combined_radius) {
      u16 angle;
      if (dx == 0.0f && dz == 0.0f) {
        angle = qrand();
      } else {
        angle = NuAtan2D(dx, dz);
      }
      f32 speed = object->p54->p24->run_speed * speed_multiplier;
      if (speed < 1.0f) {
        speed = 1.0f;
      } else if (speed > 5.0f) {
        speed = 5.0f;
      }
      target.x = speed * NuSinApprox(angle);
      target.z = speed * NuCosApprox(angle);
      object->velocity.x = SeekValF(object->velocity.x, target.x, 10.0f);
      object->velocity.z = SeekValF(object->velocity.z, target.z, 10.0f);
    }
  }
}

// from saga-pc legoapi/players.cpp (FindNearestPlayerToVec)
// FUNCTION: LEGOBATMAN 0x005c2110
bool FindNearestPlayerToVec(nuvec_s *position, GameObject_s **found,
                            f32 &distance, bool check_ability, u32 ability) {
  *found = NULL;
  distance = 0.0f;
  for (i32 i = 0; i < 8; i++) {
    if (Player[i] != NULL && (Player[i]->b1fc & 0x80)) {
      f32 d = NuVecDistSqr(&Player[i]->position, position, NULL);
      if (d < distance || *found == NULL) {
        if (!check_ability || (Player[i]->p54->p24->flags13c & ability)) {
          distance = d;
          *found = Player[i];
        }
      }
    }
  }
  return *found ? true : false;
}

// Mac body compared: furthest active player, optionally with an ability bit.
// FUNCTION: LEGOBATMAN 0x005c21b0
bool FindFurthestPlayerFromVec(nuvec_s *position, GameObject_s **found,
                               f32 &distance, bool check_ability, u32 ability) {
  *found = NULL;
  distance = 0.0f;
  for (i32 i = 0; i < 8; i++) {
    if (Player[i] != NULL && (Player[i]->b1fc & 0x80)) {
      f32 d = NuVecDistSqr(&Player[i]->position, position, NULL);
      if (d > distance || *found == NULL) {
        if (!check_ability || (Player[i]->p54->p24->flags13c & ability)) {
          distance = d;
          *found = Player[i];
        }
      }
    }
  }
  return *found ? true : false;
}

struct Unk005c2250Area {
  u8 pad0[0x7c];
  u8 flags7c; // 0x7c
};
struct Unk005c2250World {
  u8 pad0[0x130];
  Unk005c2250Area *area; // 0x130
};
struct Unk005c2250Pad {
  u32 pad0;
  u32 buttons_held;    // 0x04
  u32 buttons_pressed; // 0x08
};
struct Unk005c2250Model {
  i16 id;     // 0x00
  u8 flags02; // 0x02
  u8 pad3[0x6c - 3];
};
struct Unk005c2250CharSys {
  u8 pad0[0x10];
  i32 count; // 0x10
  u8 pad14[4];
  Unk005c2250Model *models; // 0x18
};
struct Unk005c2250CharData {
  u8 pad0[4];
  u32 model_flags; // 0x04
  u8 pad8[4];
  char *file; // 0x0c
  u8 pad10[0x34 - 0x10];
  f32 bottom; // 0x34
  f32 top;    // 0x38
  u8 pad3c[0x48 - 0x3c];
};
struct Unk005c2250GameChar {
  u8 pad0[0xbc];
  f32 hover_height; // 0xbc
  u8 padc0[0x13c - 0xc0];
  u32 flags13c; // 0x13c
  u8 pad140[0x148 - 0x140];
  u32 flags148; // 0x148
  u8 pad14c[0x240 - 0x14c];
};
struct Unk005c2250CharData54 {
  u8 pad0[0x18];
  void (*move_fn)(GameObject_s *); // 0x18
};
struct Unk005c2250AreaSave {
  u8 pad0[6];
  u8 minikit_complete; // 0x06
  u8 pad7[5];
};
struct Unk005c2250FreePlay {
  i16 id;
  i16 pad2;
};
struct Unk005c2250Block {
  u32 words[0x27];
};

WORLDINFO_s *WorldInfo_CurrentlyActive(void);
i32 Customiser_GetSlotState_00610300(i32 i);
struct Unk631c30Obj;
i32 FUN_00631c30(Unk631c30Obj *o);
i32 GetUnk0093618c(void);
void Hint_SetComplete(i32 id);
struct CollectEntry_s;
i32 InCollectList_Index(i32 id, CollectEntry_s *list, i32 count);
i32 AreaFromMiniKitID(i32 minikitId);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
i32 NewPlayerCharacter(char *object, i32 id, i32 old_id, i32 unused);
void RememberPlayerIDs(i32 a, i32 b, i32 c);
void Move_DEFAULT(GameObject_s *object);
extern struct GAMECHARACTERDATA_s *GCDataList;
// GLOBAL: LEGOBATMAN 0x009604fc
extern i32 LEGOCONTEXT_SUPERCARRY;
// GLOBAL: LEGOBATMAN 0x0096049c
extern i32 g_unk0096049c;
// GLOBAL: LEGOBATMAN 0x009604e0
extern i32 g_unk009604e0;
// GLOBAL: LEGOBATMAN 0x0095f738
extern u32 GAMEPAD_TOGGLELEFT;
// GLOBAL: LEGOBATMAN 0x0095f73c
extern u32 g_unk0095f73c;
// GLOBAL: LEGOBATMAN 0x0095f770
extern u32 GAMEPAD_LIFT;
// GLOBAL: LEGOBATMAN 0x00960db8
extern i32 LEGOHINT_FREEPLAYTOGGLE;
// GLOBAL: LEGOBATMAN 0x009ca950
extern i32 FreePlayModelCount;
struct APICHARACTERMODELLIST;
// GLOBAL: LEGOBATMAN 0x009ca018
extern APICHARACTERMODELLIST FreePlayModelList[];
// GLOBAL: LEGOBATMAN 0x00aca578
extern i32 BonusArea;
// GLOBAL: LEGOBATMAN 0x00aca594
struct AREASAVE_s;
extern AREASAVE_s *Game_AreaSave;
// GLOBAL: LEGOBATMAN 0x00962738
extern TERRSURFACE_s LayerTypes[17];

// from saga-pc legoapi/players.cpp
// FUNCTION: LEGOBATMAN 0x005c2250
void Player_ToggleCharacter(GameObject_s *object, i32 direction, i32 sound) {
  f32 hold_time = object->f1234;
  Unk005c2250World *world = (Unk005c2250World *)WorldInfo_CurrentlyActive();
  i32 old_id;
  i32 left;
  i32 right;
  i32 index;
  i32 attempts;
  i32 id;
  i32 collected;
  i32 area;
  i32 allowed;
  u32 left_mask;
  u32 right_mask;
  i32 saved;
  Unk005c2250Block block;
  i32 in_freeplay;
  i32 i;

  FULLDEBUGTOGGLE = 0;
  if ((world->area != NULL && (world->area->flags7c & 0x40) &&
       Customiser_GetSlotState_00610300(0) != 2 &&
       Customiser_GetSlotState_00610300(1) != 2) ||
      FadeSys.fade != 0.0f ||
      (CInfo[object->character_context].flags & 0x100) != 0 ||
      FUN_00631c30((Unk631c30Obj *)object) != 0 || object->p1158 != NULL ||
      (object->p54->p24->flags148 & 0x20000000) != 0 || FreePlay == 0) {
    return;
  }
  if ((MiniCutCam != 0 && (object->flags1fc & 0x80) &&
       !(object->flags1fc & 0x100)) ||
      object->b257 != 0 || (i32)object->p112c == GetUnk0093618c()) {
    object->f1234 = TOGGLEHOLDTIME;
    return;
  }
  if (LEGOCONTEXT_SUPERCARRY != -1 &&
      object->character_context == LEGOCONTEXT_SUPERCARRY &&
      (object->context_phase == 1 || object->context_phase == 0 ||
       object->context_phase == 4)) {
    return;
  }
  if ((object->p54->p24->flags13c & 0x400000) && g_unk0096049c != -1 &&
      object->character_context == g_unk0096049c && object->jump_sequence > 1) {
    return;
  }
  old_id = object->character_id;
  if (direction != 0) {
    left = 0;
    right = 0;
    if (direction >= 1) {
      right = 1;
    } else {
      left = 1;
    }
  } else {
    left_mask = GAMEPAD_TOGGLELEFT;
    right_mask = g_unk0095f73c;
    if (LIFTPLAYER != 0) {
      left_mask &= ~GAMEPAD_LIFT;
      right_mask &= ~GAMEPAD_LIFT;
    }
    left = ((Unk005c2250Pad *)object->p112c)->buttons_pressed & left_mask;
    right = ((Unk005c2250Pad *)object->p112c)->buttons_pressed & right_mask;
    if (left != 0 && right != 0) {
      right = 0;
      left = 0;
    }
    if (left == 0 && right == 0 && (object->flags1fc & 0x80)) {
      left = ((Unk005c2250Pad *)object->p112c)->buttons_held & left_mask;
      right = ((Unk005c2250Pad *)object->p112c)->buttons_held & right_mask;
      if (left != 0 && right != 0) {
        right = 0;
        left = 0;
      }
      if (left == 0 && right == 0) {
        object->f1234 = TOGGLEHOLDTIME;
      } else {
        hold_time = object->f1234 - FRAMETIME;
        object->f1234 = hold_time;
        if (object->f1234 <= 0.0f) {
          object->f1234 = TOGGLEREPEATTIME;
        } else {
          right = 0;
          left = 0;
        }
      }
    }
    hold_time = object->f1234;
    if (left == 0 && right == 0) {
      return;
    }
  }
  allowed = 0;
  if (Player_ToggleSubCharacterFn != NULL &&
      Player_ToggleSubCharacterFn(object, left, sound) != 0) {
    if (object->flags1fc & 0x80) {
      Hint_SetComplete(LEGOHINT_FREEPLAYTOGGLE);
    }
    return;
  }
  for (index = 0;
       index < ((Unk005c2250CharSys *)(Unk00a94740 *)apicharsys)->count;
       ++index) {
    if (object->character_id ==
        ((Unk005c2250CharSys *)(Unk00a94740 *)apicharsys)->models[index].id) {
      break;
    }
  }
  if (index == ((Unk005c2250CharSys *)(Unk00a94740 *)apicharsys)->count) {
    return;
  }
  attempts = 0;
  do {
    if (left != 0) {
      if (--index == -1) {
        index = ((Unk005c2250CharSys *)(Unk00a94740 *)apicharsys)->count - 1;
      }
    } else if (++index ==
               ((Unk005c2250CharSys *)(Unk00a94740 *)apicharsys)->count) {
      index = 0;
    }
    id = ((Unk005c2250CharSys *)(Unk00a94740 *)apicharsys)->models[index].id;
    ++attempts;
    if (NuStrICmp(
            "Clown_Goon",
            ((Unk005c2250CharData *)(CHARACTERDATA_s *)CDataList)[id].file) ==
        0) {
      printf("Way-hay\n");
    }
    in_freeplay = 0;
    for (i = 0; i < FreePlayModelCount; i++) {
      if (((Unk005c2250FreePlay *)FreePlayModelList)[i].id == id) {
        in_freeplay = 1;
        break;
      }
    }
    collected = InCollectList_Index(id, NULL, 0);
    if (!(((Unk005c2250CharSys *)(Unk00a94740 *)apicharsys)
              ->models[index]
              .flags02 &
          1)) {
      continue;
    }
    if (collected == -1 &&
        !(((Unk005c2250GameChar *)GCDataList)[id].flags13c & 0x80000000) &&
        !(((Unk005c2250GameChar *)GCDataList)[id].flags148 & 0x10) &&
        !(VehicleArea != 0 && BonusArea != 0 && Cheats_CheckFlags(0x100) != 0 &&
          (((Unk005c2250GameChar *)GCDataList)[id].flags148 & 0x20))) {
      continue;
    }
    if (VehicleArea != 0) {
      if (!(((Unk005c2250CharData *)(CHARACTERDATA_s *)CDataList)[id]
                .model_flags &
            0x2000) &&
          !(BonusArea != 0 &&
            (((Unk005c2250CharData *)(CHARACTERDATA_s *)CDataList)[id]
                 .model_flags &
             0x4000000)) &&
          !(((Unk005c2250GameChar *)GCDataList)[id].flags13c & 0x80000000) &&
          !(BonusArea != 0 && Cheats_CheckFlags(0x100) != 0 &&
            (((Unk005c2250GameChar *)GCDataList)[id].flags148 & 0x20))) {
        continue;
      }
      if (BonusArea != 0) {
        area = AreaFromMiniKitID(id);
        if (area != -1) {
          if (((u8 *)Game_AreaSave) == NULL ||
              ((Unk005c2250AreaSave *)Game_AreaSave)[area].minikit_complete ==
                  0) {
            continue;
          }
        } else if (!(((Unk005c2250GameChar *)GCDataList)[id].flags13c &
                     0x80000000) &&
                   !(BonusArea != 0 && Cheats_CheckFlags(0x100) != 0 &&
                     (((Unk005c2250GameChar *)GCDataList)[id].flags148 &
                      0x20))) {
          continue;
        }
        if (object->ground_layer >= 0 && object->ground_layer < 17 &&
            (LayerTypes[object->ground_layer].flags & 1) &&
            ((Unk005c2250GameChar *)GCDataList)[id].hover_height <= 0.0f) {
          continue;
        }
      }
    } else if ((((Unk005c2250CharData *)(CHARACTERDATA_s *)CDataList)[id]
                    .model_flags &
                0x2000) ||
               (((Unk005c2250GameChar *)GCDataList)[id].flags13c & 0x40)) {
      continue;
    }
    if (BonusArea == 0 || VehicleArea == 0) {
      if (!in_freeplay &&
          (((Unk005c2250GameChar *)GCDataList)[id].flags13c & 0x80000000)) {
        if (!(object->flags1fc & 0x80)) {
          continue;
        }
        if (Cheats_CheckFlags(0x100) == 0) {
          continue;
        }
      } else {
        if (!(object->flags1fc & 0x80) && collected == -1 &&
            !(((Unk005c2250GameChar *)GCDataList)[id].flags148 & 0x10)) {
          continue;
        }
        if (!(((Unk005c2250GameChar *)GCDataList)[id].flags148 & 0x10) &&
            (collected == -1 || Collection_Got(id) == 0)) {
          continue;
        }
      }
    }
    if (object->f21c != 2000000.0f && object->f224 != 2000000.0f &&
        ((Unk005c2250CharData54 *)object->p54)->move_fn != Move_DEFAULT &&
        ((Unk005c2250CharData *)(CHARACTERDATA_s *)CDataList)[id].top -
                ((Unk005c2250CharData *)(CHARACTERDATA_s *)CDataList)[id]
                    .bottom >=
            (f32)((f64)object->f224 - object->f21c)) {
      GameAudio_PlaySfx(0x45, &object->collision_position, 0, 0);
      continue;
    }
    allowed = 1;
  } while (attempts <=
               ((Unk005c2250CharSys *)(Unk00a94740 *)apicharsys)->count &&
           allowed == 0 && id != object->character_id);
  if (attempts >= ((Unk005c2250CharSys *)(Unk00a94740 *)apicharsys)->count ||
      allowed == 0) {
    return;
  }
  if (object->flags1fc & 0x80) {
    Hint_SetComplete(LEGOHINT_FREEPLAYTOGGLE);
    if (VehicleArea == 0) {
      GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
    }
  }
  saved = 0;
  if (object->character_context == g_unk009604e0 &&
      (((Unk005c2250CharData *)(CHARACTERDATA_s *)CDataList)[id].model_flags &
       0x100000)) {
    saved = 1;
    block = *(Unk005c2250Block *)((char *)object + 0x94c);
  }
  NewPlayerCharacter((char *)object, id, old_id, 1);
  RememberPlayerIDs(0, Player[0] != NULL ? Player[0]->character_id : -1,
                    Player[1] != NULL ? Player[1]->character_id : -1);
  if (Player_ToggledCharacterFn != NULL) {
    Player_ToggledCharacterFn(object, left);
  }
  if (saved) {
    *(Unk005c2250Block *)((char *)object + 0x94c) = block;
  }
  object->f1234 = hold_time;
  if (sound != 0) {
    if (left != 0) {
      GameAudio_PlaySfx(0x34, &object->collision_position, 0, 0);
    } else if (right != 0) {
      GameAudio_PlaySfx(0x35, &object->collision_position, 0, 0);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005c2b40
i32 PlayerToggle_UpdateHint(HINT_s *hint) {
  if ((WORLD->area != NULL && (WORLD->area->flags & 0x40)) || hint->b16 != 0 ||
      FreePlay == 0 ||
      (player != NULL && (player->b1fc & 0x80) && player->p1158 != NULL) ||
      (player2 != NULL && (player2->b1fc & 0x80) && player2->p1158 != NULL))
    return 0;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005c2bb0
i32 Players_BothActive() {
  if (Player[0] != 0 && (Player[0]->flags1fc & 0x80) && Player[1] != 0 &&
      (Player[1]->flags1fc & 0x80)) {
    return 1;
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00960b08
extern i32 g_unk00960b08;

i32 Cheat_IsOn(CHEAT_s *cheat);

unsigned __int64 Cheats_CheckFlags(unsigned __int64 flags);

// GLOBAL: LEGOBATMAN 0x00960b10
extern i32 g_unk00960b10;

// FUNCTION: LEGOBATMAN 0x005c2be0
i32 Player_HasInvincibility(GameObject_s *object) {
  if (Cheats_CheckFlags(0x80) != 0)
    return 1;
  if (object != 0 && object->powerup_time > 0.0f)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005c2c20
i32 Player_HasFastBuild(GameObject_s *player) {
  if (Cheats_CheckFlags(0x4000) != 0)
    return 1;
  if (player != 0 && player->powerup_time > 0.0f)
    return 1;
  return (player->p54->p24->b150 >> 1) & 1;
}

// FUNCTION: LEGOBATMAN 0x005c2c70
i32 Player_HasDeflectBolts(GameObject_s *object) {
  if (Cheats_CheckFlags(0x80000) != 0)
    return 1;
  if (object->p1144 != 0 && (object->p1144->flags14 & 4) &&
      g_unk00960b10 != 0 && Cheat_IsOn(&g_unk00936f10[g_unk00960b10]))
    return 1;
  if (object->powerup_time > 0.0f)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005c2ce0
i32 Player_HasDoubleBoltDamage(GameObject_s *object) {
  if (Cheats_CheckFlags(2) != 0)
    return 1;
  if (object != 0 && object->powerup_time > 0.0f)
    return 1;
  return 0;
}

typedef struct BOLT_s {
  u8 pad0[0xf0];
  unsigned __int64 flags; // 0xf0
} BOLT_s;

// FUNCTION: LEGOBATMAN 0x005c2d10
i32 Player_HasDoubleBoltDamage_FromBolt(BOLT_s *bolt) {
  i32 player;
  if (bolt->flags & 1)
    player = 0;
  else if (bolt->flags & 2)
    player = 1;
  else
    return 0;
  return Player_HasDoubleBoltDamage(Player[player]);
}

// FUNCTION: LEGOBATMAN 0x005c2d90
i32 Player_HasDoubleWeaponDamage(GameObject_s *object) {
  if (Cheats_CheckFlags(0x400) != 0)
    return 1;
  if (object != 0 && object->powerup_time > 0.0f)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005c2dd0
i32 Player_HasFastDig(GameObject_s *object) {
  if (Cheats_CheckFlags(0x8000000) != 0)
    return 1;
  if (object != 0 && object->powerup_time > 0.0f)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005c2e10
i32 Player_HasFastMech(GameObject_s *object) {
  if (Cheats_CheckFlags(0x10000000) != 0)
    return 1;
  if (object != 0 && object->powerup_time > 0.0f)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005c2e50
i32 ActivePlayerInRange(nuvec_s *position, float range_squared,
                        float *distance_squared) {
  f32 distance;
  i32 i;
  for (i = 0; i < 8; i++) {
    if (Player[i] != 0 && (Player[i]->flags1fc & 0x80) &&
        (distance = NuVecDistSqr(&Player[i]->collision_position, position, 0)) <
            range_squared) {
      if (distance_squared != 0)
        *distance_squared = distance;
      return 1;
    }
  }
  return 0;
}

// Mac: GAMECHARACTERDATA_s, 0x240 bytes. CanPullLevers gates on flags13c
// bit 4; AvailableToPlayer tests flags13c bit 31 and the weapon byte.
typedef struct GAMECHARACTERDATA_s {
  u8 pad0[0x13c];
  u32 flags13c; // 0x13c
  u8 pad140[0x22b - 0x140];
  i8 weapon22b; // 0x22b
  u8 pad22c[0x240 - 0x22c];
} GCDATA;

// GLOBAL: LEGOBATMAN 0x00acb82c
extern GCDATA *GCDataList;

i32 InStory(void);
char *Suits_CollectedFlags(u32 flags);

// FUNCTION: LEGOBATMAN 0x005c2ed0
i32 AvailableToPlayer(u32 character_flags, u32 ability_flags, u32 flags1144,
                      i32 weapon, i32 (*fn)(GAMECHARACTERDATA_s *),
                      i32 require_all) {
  i32 i;
  for (i = 0; i < 8; i++) {
    GameObject_s *obj = Player[i];
    Unk_GameObject54 *cd;
    if (obj == NULL || (cd = obj->p54) == NULL)
      continue;
    if (flags1144 != 0) {
      if (obj->p1144 != NULL &&
          (*(u32 *)&obj->p1144->flags14 & flags1144) == flags1144) {
        if (!require_all)
          return 1;
      } else if (require_all)
        continue;
    }
    if (character_flags != 0) {
      if ((cd->model_flags & character_flags) == character_flags) {
        if (!require_all)
          return 1;
      } else if (require_all)
        continue;
    }
    if (ability_flags != 0) {
      if ((cd->p24->flags13c & ability_flags) == ability_flags) {
        if (!require_all)
          return 1;
      } else if (require_all)
        continue;
    }
    if (weapon != -1) {
      if (((GCDATA *)cd->p24)->weapon22b == weapon) {
        if (!require_all)
          return 1;
      } else if (require_all)
        continue;
    }
    if (fn != NULL) {
      if (fn((GCDATA *)cd->p24))
        return 1;
    } else if (require_all)
      return 1;
  }
  if (!InStory()) {
    for (i = 0; i < ((Unk00a94740 *)apicharsys)->count; i++) {
      if (((Unk00a94740 *)apicharsys)->character_entry[i] == -1)
        continue;
      if ((GCDataList[i].flags13c & 0x80000000) && !Cheats_CheckFlags(0x100))
        continue;
      if (flags1144 != 0) {
        if (Suits_CollectedFlags(flags1144)) {
          if (!require_all)
            return 1;
        } else if (require_all)
          continue;
      }
      if (character_flags != 0) {
        if ((((CHARACTERDATA_s *)CDataList)[i].model_flags & character_flags) ==
            character_flags) {
          if (!require_all)
            return 1;
        } else if (require_all)
          continue;
      }
      if (ability_flags != 0) {
        if ((GCDataList[i].flags13c & ability_flags) == ability_flags) {
          if (!require_all)
            return 1;
        } else if (require_all)
          continue;
      }
      if (weapon != -1) {
        if (GCDataList[i].weapon22b == weapon) {
          if (!require_all)
            return 1;
        } else if (require_all)
          continue;
      }
      if (fn != NULL) {
        if (fn(&GCDataList[i]))
          return 1;
      } else if (require_all)
        return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005c30e0
i32 GetMaxHitPoints(GameObject_s *obj) {
  if (obj->b24c != -1 && g_unk00960b08 != -1 &&
      Cheat_IsOn(&g_unk00936f10[g_unk00960b08]))
    return g_unk00960678;
  return g_unk00960674;
}

// FUNCTION: LEGOBATMAN 0x005c3120
void SetHitPoints(GameObject_s *obj, i32 hp) {
  obj->current_hp = (u8)hp;
  if ((i8)hp > (i32)(u32)obj->hitpoints) {
    obj->current_hp = obj->hitpoints;
  }
}

// FUNCTION: LEGOBATMAN 0x005c3150
void Players_UpdateHitPoints(void) {
  i32 maxhp;
  i32 i;
  if (g_unk00960b08 != -1 && Cheat_IsOn(&g_unk00936f10[g_unk00960b08]))
    maxhp = g_unk00960678;
  else
    maxhp = g_unk00960674;
  for (i = 0; i < 8; i++) {
    if (Player[i] != 0) {
      if (maxhp > Player[i]->hitpoints)
        Player[i]->current_hp =
            Player[i]->current_hp * maxhp / Player[i]->hitpoints;
      Player[i]->hitpoints = (u8)maxhp;
      if (Player[i]->current_hp > Player[i]->hitpoints)
        Player[i]->current_hp = Player[i]->hitpoints;
    }
  }
}

struct GAMEMESSAGE_s {
  u8 pad000[0x101];
  i8 player; // 0x101, 0/1 = that player's pad, else all players
};

void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 flags);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 flags);

// FUNCTION: LEGOBATMAN 0x005c32c0
void LoseHP_EndDelay(GAMEMESSAGE_s *message) {
  i8 player = message->player;
  if (player != 0 && player != 1)
    NewRumbleAllPlayers(0.0f, 0.0f, 1, 0);
  else
    NewBuzzFrames((nupad_s *)GamePad[player].bound_pad, 1, 0);
}

// Mac: struct HEARTPOS (0x18 bytes: the heart LoseHitPoints sends flying).
typedef struct HEARTPOS_s {
  u32 pad00[3];
  f32 scale; // 0x0c
  u32 pad10;
  i32 index; // 0x14, into WORLD->lev_objs
} HEARTPOS;

// GLOBAL: LEGOBATMAN 0x00960c98
extern ADDGAMEMSG AddGameMsg_Default;
// GLOBAL: LEGOBATMAN 0x009cca6c
extern f32 statstime;
// GLOBAL: LEGOBATMAN 0x00943808
extern f32 STATSPOSY;
// GLOBAL: LEGOBATMAN 0x0094380c
extern f32 g_unk0094380c;
// GLOBAL: LEGOBATMAN 0x00ab093c
extern i32 Paused;
// GLOBAL: LEGOBATMAN 0x00960308
extern i32 pause_i_pad;

struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG *message);
i32 CanDrawCoins(u32 arg);
i32 DrawHitPoints(GameObject_s *obj, f32 x, f32 y, f32 size, f32 a, i32 type,
                  f32 scale, i32 b, HEARTPOS *pos);

// FUNCTION: LEGOBATMAN 0x005c3310
void LoseHitPoints(GameObject_s *obj, i32 count) {
  ADDGAMEMSG msg;
  HEARTPOS heart;
  HEARTPOS *pos;
  f32 bob, x, y, size, scale, delay;
  i32 coins, type, player;

  if (count < 1)
    return;
  delay = 0.0f;
  msg = AddGameMsg_Default;
  bob = g_unk0094380c;
  bob += (STATSPOSY - g_unk0094380c) * NuSinApprox((i32)(statstime * 16384.0f));
  coins = CanDrawCoins((u32)WORLD);
  heart.index = -1;
  if (obj == Player[0] && (obj->flags1fc & 0x80)) {
    player = 0;
    x = -PANEL_HITPOINTSX;
    pos = &heart;
    type = 2;
    y = coins ? bob : PANEL_HEARTY + bob;
    size = HEARTSIZE;
    scale = 1.0f;
    if (Paused && pause_i_pad != player)
      scale = 0.5f;
  } else if (obj == Player[1] && (obj->flags1fc & 0x80)) {
    player = 1;
    x = PANEL_HITPOINTSX;
    pos = &heart;
    type = 8;
    y = coins ? bob : PANEL_HEARTY + bob;
    size = HEARTSIZE;
    scale = 1.0f;
    if (Paused && pause_i_pad != player)
      scale = 0.5f;
  } else if ((obj->flags140c & 0x80000000) && obj == drawbosshitpoints) {
    x = 0.0f;
    pos = &heart;
    type = 0;
    y = BOSSHEARTY;
    size = BOSSHEARTSIZE;
    scale = 1.0f;
    player = -1;
  } else {
    pos = NULL;
  }
  for (; count > 0; count--) {
    if (obj->current_hp <= 0)
      return;
    if (pos != NULL) {
      if (DrawHitPoints(obj, x, y, size, 1.0f, type, scale, 1, pos) == 2) {
        void *gm;
        msg.special = (nuhspecial_s *)&WORLD->lev_objs[pos->index];
        msg.position = (nuvec_s *)pos;
        msg.scale = pos->scale;
        msg.target_scale = LOSEHEARTMSGSCALE2 * pos->scale;
        msg.flags = 0x1c020;
        msg.alpha = 0x80;
        msg.duration = LOSEHEARTMSGTIME;
        msg.delay_fn = LoseHP_EndDelay;
        msg.delay = delay;
        msg.player = player;
        gm = AddGameMsg(&msg);
        if (gm != NULL && delay == 0.0f)
          LoseHP_EndDelay((GAMEMESSAGE_s *)gm);
        delay += 0.1f;
      }
    }
    obj->current_hp--;
  }
}

// FUNCTION: LEGOBATMAN 0x005c35b0
i32 CanPullLeversUnk005c35b0(i32 character_id) {
  if (GCDataList[character_id].flags13c & 0x10)
    return 0;
  return CanPullLevers(character_id) != 0;
}

// GLOBAL: LEGOBATMAN 0x00ab08ac
extern STATUSCOLLECT_s *Game_CompletionSave;

// The two customisable character ids (saga CharacterCustomiser).

// saga misc/supportall.cpp body (player, 100% flag, customiser ids) behind
// one more Batman global; Mac file order puts SuperWeirdo here.
// FUNCTION: LEGOBATMAN 0x005c35e0
i32 SuperWeirdo(GameObject_s *object) {
  if (g_unk00ab39c0 != 0 && (object->b1fc & 0x80) &&
      Game_CompletionSave != NULL && (Game_CompletionSave->flags & 1) &&
      g_obj00acad30.chars != NULL &&
      (object->character_id == g_obj00acad30.chars->id_weirdo1 ||
       object->character_id == g_obj00acad30.chars->id_weirdo2))
    return 1;
  return 0;
}
