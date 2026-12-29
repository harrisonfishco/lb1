// gameapi/, file unknown: HubAreaInfo_* / HubEpisodeInfo_* (Mac order:
// HubAreaInfo_Set, _Get, _Init, _FindFromAreaIndex, _IsAreaOpen,
// HubEpisodeInfo_Set, _Get, _Init, _FindFromEpisodeIndex).

#include "../batman/worldinfo_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nuvec4.h"
#include "../nu2api/numath/nuvec_api.h"
#include "door_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include <stddef.h>
#include <string.h>

struct nugspline_s {
  i16 len; // 0x00
  u8 pad02[8 - 2];
  nuvec_s *pts; // 0x08
};
// Raw view: only the area index is evidenced.
struct HIAREADATA_s {
  u8 pad00[0x84];
  u8 index; // 0x84
};
// Raw view of LEVELDATA_s: only the episode is evidenced.
struct HILEVELDATA_s {
  u8 pad00[0x1a];
  u8 episode; // 0x1a
  u8 pad1b[0x20 - 0x1b];
};
// 0x40 bytes, terminated by a NULL area name.
typedef struct HUBAREAINFO_s {
  char *area;    // 0x00
  char *gizmo;   // 0x04
  char *special; // 0x08
  char *gizmo2;  // 0x0c
  char *camera;  // 0x10
  u8 pad14[4];
  f32 f18; // 0x18
  u8 b1c;  // 0x1c
  u8 b1d;  // 0x1d
  u8 pad1e[0x20 - 0x1e];
  HIAREADATA_s *areadata;     // 0x20
  GIZMO_s *gizmo_ptr;         // 0x24
  nuhspecial_s *sp_dummy[3];  // 0x28, an nuhspecial_s
  GIZMO_s *gizmo2_ptr;        // 0x34
  GIZMO_s *camera_gizmo;      // 0x38
  nugspline_s *camera_spline; // 0x3c
} HUBAREAINFO;
// 0x3c bytes, terminated by episode -1.
typedef struct HUBEPISODEINFO_s {
  i16 episode;             // 0x00
  i16 h02;                 // 0x02
  char *gizmo;             // 0x04
  char *special;           // 0x08
  char *special2;          // 0x0c
  char *spline;            // 0x10
  i32 b14;                 // 0x14
  HILEVELDATA_s *level;    // 0x18
  GIZMO_s *gizmo_ptr;      // 0x1c
  u32 sp[3];               // 0x20, an nuhspecial_s
  u32 sp2[3];              // 0x2c, an nuhspecial_s
  nugspline_s *spline_ptr; // 0x38
} HUBEPISODEINFO;
struct LEVELDATA_s;
struct Hub4988f0Obj;
i32 GetUnk00aca8b4();

// GLOBAL: LEGOBATMAN 0x00963894
i32 hub_new_level = -1;
// GLOBAL: LEGOBATMAN 0x00963898
i32 last_hub_area = -1;
// GLOBAL: LEGOBATMAN 0x0096389c
i32 hub_from_superstory = -1;
// GLOBAL: LEGOBATMAN 0x009638a0
i32 g_unk009638a0 = -1;
// GLOBAL: LEGOBATMAN 0x009638a4
i32 hub_startoutsidebonusdoor_area = -1;
// GLOBAL: LEGOBATMAN 0x009638a8
i32 hub_from_arcade = -1;
// GLOBAL: LEGOBATMAN 0x009638ac
LEVELDATA_s *(*g_unk009638ac)(i32) = (LEVELDATA_s * (*)(i32)) GetUnk00aca8b4;
// GLOBAL: LEGOBATMAN 0x00963900
__declspec(align(16)) NUVEC4 g_unk00963900 = {0.0f, 0.0f, 0.0f, 1.0f};
// GLOBAL: LEGOBATMAN 0x00acb6a4
f32 HubEpisodeTime = 0.0f;
// GLOBAL: LEGOBATMAN 0x00acb6a8
i32 HubArea = 0;
// GLOBAL: LEGOBATMAN 0x00acb6ac
f32 HubAreaTime = 0.0f;
// GLOBAL: LEGOBATMAN 0x00acb6b0
i32 HubLastArea = 0;
// GLOBAL: LEGOBATMAN 0x00acb6b4
f32 g_unk00acb6b4[2] = {0};
// GLOBAL: LEGOBATMAN 0x00acb6bc
i32 RenderHubFromCutscenePlayer = 0;
// GLOBAL: LEGOBATMAN 0x00acb6c0
i32 g_unk00acb6c0 = 0;
// GLOBAL: LEGOBATMAN 0x00acb6c4
i32 (*g_unk00acb6c4)(void) = 0;
// GLOBAL: LEGOBATMAN 0x00acb6c8
Hub4988f0Obj *g_unk00acb6c8 = 0;
// GLOBAL: LEGOBATMAN 0x00acb6d0
i16 **g_unk00acb6d0 = 0;
// GLOBAL: LEGOBATMAN 0x00acb6d4
i16 **g_unk00acb6d4 = 0;
// GLOBAL: LEGOBATMAN 0x00acb6d8
i32 g_unk00acb6d8 = 0;
// GLOBAL: LEGOBATMAN 0x00acb6dc
i32 g_unk00acb6dc = 0;
// GLOBAL: LEGOBATMAN 0x00acb6e0
LEVELDATA_s *g_unk00acb6e0 = 0;
// GLOBAL: LEGOBATMAN 0x00acb6e4
HUBAREAINFO *g_unk00acb6e4 = 0;
// GLOBAL: LEGOBATMAN 0x00acb6e8
HUBEPISODEINFO *g_unk00acb6e8 = 0;
// GLOBAL: LEGOBATMAN 0x00acb6f0
__declspec(align(16)) NUVEC4 g_unk00acb6f0[2] = {g_unk00963900, g_unk00963900};
// GLOBAL: LEGOBATMAN 0x00acb710
GameObject_s *g_unk00acb710 = 0; // CutDeadVehiclePlayer

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00618070
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

GIZMO_s *GizmoFindByName(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name);
nugspline_s *NuSplineFind(nugscn_s *scene, char *name);
AREADATA_s *Area_FindByName(char *name, i32 *index);
i32 GizmoGetOutput(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo, i32 a, i32 b);
struct AREASAVE_s;
// GLOBAL: LEGOBATMAN 0x00aca594
extern AREASAVE_s *Game_AreaSave; // per-area progress, 12 bytes each
// GLOBAL: LEGOBATMAN 0x00ad11c4
extern i32 EPISODECOUNT;
struct EDATA_s;
// GLOBAL: LEGOBATMAN 0x00ad11c0
extern EDATA_s *EDataList; // level data list, 0x20 bytes each
// GLOBAL: LEGOBATMAN 0x00aca8b4
extern LEVELDATA_s *BatcaveLevelE;

// FUNCTION: LEGOBATMAN 0x00618090
i32 GetUnk00aca8b4() { return (i32)BatcaveLevelE; }

// FUNCTION: LEGOBATMAN 0x006180a0
void HubAreaInfo_Set(HUBAREAINFO *info) { g_unk00acb6e4 = info; }

// FUNCTION: LEGOBATMAN 0x006180b0
HUBAREAINFO *HubAreaInfo_Get() { return g_unk00acb6e4; }

// FUNCTION: LEGOBATMAN 0x006180c0
void HubAreaInfo_Init(WORLDINFO_s *world) {
  HUBAREAINFO *info = g_unk00acb6e4;
  if (info != NULL && info->area != NULL) {
    HUBAREAINFO *e = info;
    do {
      e->gizmo_ptr = e->gizmo != NULL
                         ? GizmoFindByName(world->gizmo_sys, -1, e->gizmo)
                         : NULL;
      e->gizmo2_ptr = e->gizmo2 != NULL
                          ? GizmoFindByName(world->gizmo_sys, -1, e->gizmo2)
                          : NULL;
      e->camera_gizmo = NULL;
      e->camera_spline = NULL;
      if (e->camera != NULL) {
        char name[32];
        e->camera_gizmo = GizmoFindByName(world->gizmo_sys, -1, e->camera);
        NuSPrintf(name, "cam_%s", e->camera);
        e->camera_spline = NuSplineFind(world->current_gscn, name);
        if (e->camera_spline != NULL && e->camera_spline->len < 2)
          e->camera_spline = NULL;
      }
      e->areadata = (HIAREADATA_s *)Area_FindByName(e->area, NULL);
      if (e->special != NULL)
        NuSpecialFind(world->current_gscn, (nuhspecial_s *)e->sp_dummy,
                      e->special, 1);
      else
        memset(e->sp_dummy, 0, sizeof(e->sp_dummy));
      e++;
    } while (e->area != NULL);
  }
}

// FUNCTION: LEGOBATMAN 0x006181e0
HUBAREAINFO *HubAreaInfo_FindFromAreaIndex(i32 index) {
  HUBAREAINFO *info = g_unk00acb6e4;
  if (info != NULL && info->area != NULL) {
    do {
      if (info->areadata != NULL && info->areadata->index == index)
        return info;
      info++;
    } while (info->area != NULL);
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x00618210
i32 HubAreaInfo_IsAreaOpen(WORLDINFO_s *world, HUBAREAINFO *info) {
  if (((u8 *)Game_AreaSave)[info->areadata->index * 12 + 2])
    return 1;
  if (info->gizmo2_ptr != NULL &&
      GizmoGetOutput(world->gizmo_sys, info->gizmo2_ptr, 0, 0))
    return 1;
  return info->b1d == 1;
}

// FUNCTION: LEGOBATMAN 0x00618270
void HubEpisodeInfo_Set(HUBEPISODEINFO *info) { g_unk00acb6e8 = info; }

// FUNCTION: LEGOBATMAN 0x00618280
HUBEPISODEINFO *HubEpisodeInfo_Get() { return g_unk00acb6e8; }

// FUNCTION: LEGOBATMAN 0x00618290
void HubEpisodeInfo_Init(WORLDINFO_s *world) {
  HUBEPISODEINFO *info = g_unk00acb6e8;
  if (info != NULL && info->episode != -1) {
    HUBEPISODEINFO *e = info;
    do {
      if (e->episode >= 0 && e->episode < EPISODECOUNT)
        e->level = &((HILEVELDATA_s *)EDataList)[e->episode];
      else
        e->level = NULL;
      e->gizmo_ptr = e->gizmo != NULL
                         ? GizmoFindByName(world->gizmo_sys, -1, e->gizmo)
                         : NULL;
      if (e->special != NULL)
        NuSpecialFind(world->current_gscn, (nuhspecial_s *)e->sp, e->special,
                      1);
      else
        memset(e->sp, 0, sizeof(e->sp));
      if (e->special2 != NULL)
        NuSpecialFind(world->current_gscn, (nuhspecial_s *)e->sp2, e->special2,
                      1);
      else
        memset(e->sp2, 0, sizeof(e->sp2));
      e->spline_ptr = e->spline != NULL
                          ? NuSplineFind(world->current_gscn, e->spline)
                          : NULL;
      e++;
    } while (e->episode != -1);
  }
}

// FUNCTION: LEGOBATMAN 0x00618380
HUBEPISODEINFO *HubEpisodeInfo_FindFromEpisodeIndex(i32 index) {
  if (index < 0)
    return NULL;
  HUBEPISODEINFO *info = g_unk00acb6e8;
  if (info != NULL && info->episode != -1) {
    HUBEPISODEINFO *e = info;
    do {
      if (e->level != NULL) {
        if (e->level->episode == e->episode && e->episode == index)
          return e;
      } else if (e->episode >= EPISODECOUNT && e->episode == index) {
        return e;
      }
      e++;
    } while (e->episode != -1);
  }
  return NULL;
}

i32 NuSpecialExistsFn(nuhspecial_s *sp);
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *special);
extern GameObject_s *Player[8];

// FUNCTION: LEGOBATMAN 0x006183e0
// nearest episode special to the given players (mask)
HUBEPISODEINFO *HubEpisodeInfo_FindNearestMapToPlayers(u32 players) {
  HUBEPISODEINFO *best = NULL;
  HUBEPISODEINFO *info = g_unk00acb6e8;
  if (g_unk00acb6e8 != NULL) {
    f32 best_dist = 25.0f;
    if (g_unk00acb6e8->episode != -1) {
      do {

        if (NuSpecialExistsFn((nuhspecial_s *)info->sp2)) {
          HUBEPISODEINFO *temp9 = 1 + info;

          {
            for (i32 i = 0; i < 2; i++) {
              if (players & (1 << i)) {
                f32 d =
                    NuVecDistSqr(NuSpecialGetDrawPos((nuhspecial_s *)info->sp2),
                                 &Player[i]->position, NULL);
                if (d < best_dist) {
                  best_dist = d;
                  best = info;
                }
              }
            }
          }
          info = temp9;
        } else {
          info++;
        }
      } while (info->episode != -1);
    }
  }
  return best;
}

// Raw view of AREADATA_s (0xbc bytes, area_unk.cpp).
struct HIADATA_s {
  u8 pad00[0x60];
  i16 levels[0xe]; // 0x60
  u32 flags;       // 0x7c
  u8 pad80[0xbc - 0x80];
};
struct DOOR_s;
extern AREADATA_s *ADataList;
// GLOBAL: LEGOBATMAN 0x009630b4
extern i32 g_unk009630b4; // door menu for bonus areas
// GLOBAL: LEGOBATMAN 0x009630b8
extern i32 g_unk009630b8; // door menu otherwise
// GLOBAL: LEGOBATMAN 0x00a97c58
extern f32 MainRenderTargetTime;
void MakeMenuPacket();
void NeedScreenGrab(i32 needed);
void BackDrop_ResetColours();
void Hint_CancelCurrent();
struct menu_s;
extern menu_s *NewMenuBatte(i32 a, i32 b, i32 c);

// FUNCTION: LEGOBATMAN 0x006184a0
void Hub_ActivateDoorMenu(WORLDINFO_s *world, DOOR_s *door,
                          HIDOORLEVEL_s **level) {
  i32 area = (*level)->area_index;
  i32 menu;

  if (area == -1)
    return;
  if (last_hub_area == -1) {
    HUBAREAINFO *info = HubAreaInfo_FindFromAreaIndex(area);
    if (info != NULL && info->gizmo_ptr == NULL &&
        HubAreaInfo_IsAreaOpen(world, info))
      last_hub_area = area;
  }
  if (last_hub_area != area) {
    *level = NULL;
    return;
  }
  menu = (((HIADATA_s *)ADataList)[area].flags & 4) ? g_unk009630b4
                                                    : g_unk009630b8;
  if (menu == -1)
    return;
  MakeMenuPacket();
  hub_new_level = ((HIADATA_s *)ADataList)[area].levels[0];
  *level = NULL;
  HubAreaTime = 0.0f;
  HubEpisodeTime = 0.0f;
  MainRenderTargetTime = 0.0f;
  NeedScreenGrab(1);
  BackDrop_ResetColours();
  Hint_CancelCurrent();
  NewMenuBatte(menu, -1, -1);
}

extern TERRSURFACE_s SurfaceTypes[32];
i32 ObjLandReady(GameObject_s *obj);
// GLOBAL: LEGOBATMAN 0x0096057c
extern i32 g_unk0096057c;
// GLOBAL: LEGOBATMAN 0x00960580
extern i32 g_unk00960580;

// FUNCTION: LEGOBATMAN 0x00618580
u32 Hub_CanStartMenu(u32 mask, u32 *out) {
  u32 players = 0;
  i32 i;

  if (out != NULL)
    *out = 0;
  for (i = 0; i < 2; i++) {
    GameObject_s *obj = Player[i];
    if (obj == NULL || !(obj->flags1fc & 0x80))
      continue;
    if (obj->ground_flags == 0 && !(obj->ground_contact_grace_timer > 0.0f))
      continue;
    if (!ObjLandReady(obj) &&
        (g_unk0096057c == -1 || obj->character_context != g_unk0096057c) &&
        (g_unk00960580 == -1 || obj->character_context != g_unk00960580))
      continue;
    i32 surface = obj->surface;
    u32 flags = SurfaceTypes[surface].flags;
    if (surface == 12) {
      if (mask == 0x10) {
        players |= 1 << i;
        if (out != NULL)
          *out |= 0x10;
        continue;
      }
    }
    if ((u32)surface < 32 && (mask & flags)) {
      players |= 1 << i;
      if (out != NULL)
        *out |= SurfaceTypes[obj->surface].flags & mask;
    }
  }
  return players;
}

// FUNCTION: LEGOBATMAN 0x00618690
i32 Hub_GetSelectAreaCamPos(nuvec_s *start, nuvec_s *next) {
  if ((HUBEPISODEINFO *)g_unk00acb6c8 != NULL &&
      ((HUBEPISODEINFO *)g_unk00acb6c8)->spline_ptr != NULL) {
    if (start != NULL)
      *start = ((HUBEPISODEINFO *)g_unk00acb6c8)->spline_ptr->pts[0];
    if (next != NULL)
      *next = ((HUBEPISODEINFO *)g_unk00acb6c8)->spline_ptr->pts[1];
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006186f0
void Unk_006186f0(void) {}

// FUNCTION: LEGOBATMAN 0x00618700
void Unk_00618700(char *name, char *unused2, char *unused3) {}

// GLOBAL: LEGOBATMAN 0x0093ea80
HUBAREAINFO g_unk0093ea80[33] = {
    {"gothamstreets", "h1_1", 0, 0, "mini_01", {0}, 1.0f, 1},
    {"factory", "h1_2", 0, 0, "mini_02", {0}, 1.0f, 1},
    {"streetschase", "h1_3", 0, 0, "mini_03", {0}, 1.0f, 1},
    {"botanicgardens", "h1_4", 0, 0, "mini_04", {0}, 1.0f, 1},
    {"fortblox", "h1_5", 0, 0, "mini_05", {0}, 1.0f, 1},
    {"rooftops", "h2_1", 0, 0, "mini_06", {0}, 1.0f, 1},
    {"theharbour", "h2_2", 0, 0, "mini_07", {0}, 1.0f, 1},
    {"sewers", "h2_3", 0, 0, "mini_08", {0}, 1.0f, 1},
    {"zoo", "h2_4", 0, 0, "mini_09", {0}, 1.0f, 1},
    {"arctic", "h2_5", 0, 0, "mini_10", {0}, 1.0f, 1},
    {"chemicalworks", "h3_1", 0, 0, "mini_11", {0}, 1.0f, 1},
    {"fairground", "h3_2", 0, 0, "mini_12", {0}, 1.0f, 1},
    {"rooftopflight", "h3_3", 0, 0, "mini_13", {0}, 1.0f, 1},
    {"slums", "h3_4", 0, 0, "mini_14", {0}, 1.0f, 1},
    {"cathedral", "h3_5", 0, 0, "mini_15", {0}, 1.0f, 1},
    {"evilstreets", "v1_1", 0, 0, "mini_16", {0}, 1.0f, 1},
    {"evilicecream", "v1_2", 0, 0, "mini_17", {0}, 1.0f, 1},
    {"botanicvillain", "v1_3", 0, 0, "mini_18", {0}, 1.0f, 1},
    {"waynevillain", "v1_4", 0, 0, "mini_19", {0}, 1.0f, 1},
    {"fortbloxvillain", "v1_5", 0, 0, "mini_20", {0}, 1.0f, 1},
    {"evil_docks", "v2_1", 0, 0, "mini_21", {0}, 1.0f, 1},
    {"roofbottoms", "v2_2", 0, 0, "mini_22", {0}, 1.0f, 1},
    {"evilharbour", "v2_3", 0, 0, "mini_23", {0}, 1.0f, 1},
    {"nastysewers", "v2_4", 0, 0, "mini_24", {0}, 1.0f, 1},
    {"evilarctic", "v2_5", 0, 0, "mini_25", {0}, 1.0f, 1},
    {"fairgroundbad", "v3_1", 0, 0, "mini_26", {0}, 1.0f, 1},
    {"flight", "v3_2", 0, 0, "mini_27", {0}, 1.0f, 1},
    {"gallery", "v3_3", 0, 0, "mini_28", {0}, 1.0f, 1},
    {"evilslums", "v3_4", 0, 0, "mini_29", {0}, 1.0f, 1},
    {"evilcathedral", "v3_5", 0, 0, "mini_30", {0}, 1.0f, 1},
    {"WayneManor", "herobonus", 0, 0, "super_01", {0}, 1.0f, 1},
    {"ArkhamAsylum", "villainbonus", 0, 0, "super_02", {0}, 1.0f, 1},
    {0}};
// GLOBAL: LEGOBATMAN 0x0093f2c0
HUBEPISODEINFO g_unk0093f2c0[9] = {
    {0, 1, "DE_1", "lock_1_on", "herolevselect1_on", "level_cam1"},
    {1, 1, "DE_2", "lock_2_on", "herolevselect2_on", "level_cam2"},
    {2, 1, "DE_3", "lock_3_on", "herolevselect3_on", "level_cam3"},
    {3, 1, "DE_4", "lock_4_on", "villevselect1_on", "level_cam4"},
    {4, 1, "DE_5", "lock_5_on", "villevselect2_on", "level_cam5"},
    {5, 1, "DE_6", "lock_6_on", "villevselect3_on", "level_cam6"},
    {102, 1, "DE_7", "lock_7_on", 0, 0, 1},
    {100, 2, "stats", 0, 0, 0, 1},
    {-1, 0, 0, 0, 0, 0}};
