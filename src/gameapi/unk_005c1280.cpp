// gameapi/unk_005c1280.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/gamelib/socksys_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec4.h"
#include "../nu2api/numath/nuvec_api.h"
#include "gameapi_types.h"
#include <stddef.h>

// FUNCTION: LEGOBATMAN 0x005c1280
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005c1280(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct AREADATA_s {
  u8 pad0[0x7c];
  i32 flags;
  u8 pad80[0x8e - 0x80];
  i8 episode_index; // 0x8e
  u8 pad8f[0xbc - 0x8f];
};
struct EDATA_s {
  u8 pad[0x20];
};
struct DOOR_s {
  u8 pad0[0xa0];
  nugspline_s *spline; // 0xa0
};
struct nugscn_s;
struct WORLDINFO_s {
  u8 pad0[0x124];
  i32 area_index; // 0x124
  u8 pad128[0x130 - 0x128];
  AREADATA_s *area; // 0x130
  u8 pad134[0x140 - 0x134];
  nugscn_s *current_gscn; // 0x140
  u8 pad144[0x29cc - 0x144];
  SOCKSYS *sock_sys; // 0x29cc
  u8 pad29d0[0x2b08 - 0x29d0];
  nugspline_s **camera_splines; // 0x2b08
  u8 pad2b0c[0x47b0 - 0x2b0c];
  DOOR_s *start_door; // 0x47b0
};
struct PLAYER_SOCK_START {
  i32 f0;
  i32 f4;
};
union PLAYER_POSITION_SOCK {
  i32 sock[14];
  PLAYER_SOCK_START start;
};
struct Unk00648d80Obj;

// GLOBAL: LEGOBATMAN 0x00ab3710
extern PLAYERSTARTENTRY PlayerStart[8];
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
// GLOBAL: LEGOBATMAN 0x00963900
__declspec(align(16)) NUVEC4 g_unk00963900 = {0.0f, 0.0f, 0.0f, 1.0f};
// The two players' start positions.
// GLOBAL: LEGOBATMAN 0x00acb6f0
__declspec(align(16)) NUVEC4 g_unk00acb6f0[2] = {g_unk00963900, g_unk00963900};

i32 qrand(void);
i32 FUN_00648d80(Unk00648d80Obj *o, u32 mask, u32 value);
u8 *FindDoorEntry_00615490(WORLDINFO_s *ctx, i32 level, i32 id, nuvec_s *pos);
DOOR_s *Door_FindByName(WORLDINFO_s *world, char *name);
int NuStrCpy(char *dst, const char *src);
i32 StartDoorPositions(void);
nugspline_s *NuSplineFind(nugscn_s *scene, char *name);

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
          (episode = ADataList[g_unk00aca34c].episode_index) != -1) {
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
