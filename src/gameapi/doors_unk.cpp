// gameapi/doors_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gizmo_unk.h"
#include <stddef.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00614760
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00614780
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00614820
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuplane.h"
#include "playerprogress_unk.h"

typedef struct DOORSPLINE_s {
  i16 length; // 0x00
  u16 pad2;
  u32 pad4;
  nuvec_s *pts; // 0x08
} DOORSPLINE_s;

typedef struct DOOR_s {
  char name[0x80];               // 0x00
  char camera_spline_name[0x20]; // 0x80
  DOORSPLINE_s *spline;          // 0xa0
  nuvec_s point0;                // 0xa4
  nuvec_s point1;                // 0xb0
  nuvec_s opposite_midpoint;     // 0xbc
  nuvec_s point3;                // 0xc8
  nuvec_s pos;                   // 0xd4
  f32 radius;                    // 0xe0
  nuvec_s normal;                // 0xe4
  i16 level;                     // 0xf0
  i16 level_f2;                  // 0xf2
  i16 freeplay_level;            // 0xf4
  u8 teleport_in;                // 0xf6, 0 = "air"
  u8 teleport_out;               // 0xf7, 0 = "air"
  i8 next_sock;                  // 0xf8
  u8 flags;                      // 0xf9
  i8 vehicle;                    // 0xfa
  u8 active;                     // 0xfb
  DOORSPLINE_s *camera_spline;   // 0xfc
  f32 camera_wait;               // 0x100
  f32 camera_blend_time;         // 0x104
  u64 takeover_character_mask;   // 0x108
  NUPLANE plane;                 // 0x110
  void *cutscene;                // 0x120
  u32 pad124;
} DOOR_s;

typedef struct WORLDINFO_s {
  u8 pad0[0x104];
  VARIPTR buf104; // 0x104
  u8 pad108[0x120 - 0x108];
  i32 level_idx; // 0x120
  i32 area_idx;  // 0x124
  u8 pad128[0x12c - 0x128];
  struct LEVELDATA_s *current_level; // 0x12c
  struct AREADATA_s *area;           // 0x130
  u8 pad134[0x140 - 0x134];
  struct nugscn_s *scn140; // 0x140
  u8 pad144[0x2af0 - 0x144];
  void *cutscene_sys; // 0x2af0
  u8 pad2af4[0x2b0c - 0x2af4];
  struct GIZMOSYS_s *gizmo_sys; // 0x2b0c
  u8 pad2b10[0x2bf8 - 0x2b10];
  struct AISYS_s *aisys; // 0x2bf8
  u8 pad2bfc[0x47a8 - 0x2bfc];
  DOOR_s *doors;      // 0x47a8
  i32 door_count;     // 0x47ac
  DOOR_s *start_door; // 0x47b0
} WORLDINFO_s;

#define DOOR_FLAG_USE_AS_START 0x8

void NuPlnEqn(NUPLANE *out, NUVEC *pnt0, NUVEC *pnt1, NUVEC *pnt2);

// Partial view of a menu; only the fields this file touches.
struct MENU_s {
  u8 pad0[0xa];
  i16 selected_row; // 0x0a
  u8 pad0c[2];
  i16 first_row; // 0x0e
  u8 pad10[2];
  i16 last_row; // 0x12
  u8 pad14[0x64 - 0x14];
  i32 confirm; // 0x64
  i32 cancel;  // 0x68
  u8 pad6c[0x90 - 0x6c];
  f32 scale; // 0x90
  u8 pad94[4];
  f32 y; // 0x98
  u8 pad9c[0xa4 - 0x9c];
  f32 row_step; // 0xa4
};

struct GameObject_s;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];
// GLOBAL: LEGOBATMAN 0x00960894
extern WORLDINFO_s *WORLD;
// GLOBAL: LEGOBATMAN 0x00ab093c
extern i32 Paused;
// GLOBAL: LEGOBATMAN 0x00960308
extern i32 pause_i_pad;
void FUN_006158f0(WORLDINFO_s *world, DOOR_s *door, struct GameObject_s *object,
                  i32 mode);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void MenuReset(void);
void BackupMenu(void);
void ResumeGame(i32 play_sound);

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);
i32 NuFParPushCom(NUFPAR *parser, void *commands);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);

// GLOBAL: LEGOBATMAN 0x00963658
void D_spline(NUFPAR *parser);
void D_level(NUFPAR *parser);
void D_level_again(NUFPAR *parser);
void D_level_freeplay(NUFPAR *parser);
void D_cam_spline(NUFPAR *parser);
void D_cam_wait(NUFPAR *parser);
void D_cam_blend_time(NUFPAR *parser);
void D_cam_lookatplayers(NUFPAR *parser);
void D_one_way(NUFPAR *parser);
void D_two_player_only(NUFPAR *parser);
void D_do_not_use(NUFPAR *parser);
void D_next_sock(NUFPAR *parser);
void D_vehicle(NUFPAR *parser);
void D_use_as_start(NUFPAR *parser);
void D_cut_scene(NUFPAR *parser);
void D_teleport_player(NUFPAR *parser);
typedef struct nufpcomjmp_s {
  char *fn_name;
  void (*fn)(NUFPAR *parser);
} NUFPCOMJMP;
// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s v000;
// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;
// GLOBAL: LEGOBATMAN 0x00960894
extern WORLDINFO_s *WORLD;
void Door_SetCutCam(DOOR_s *door);

// GLOBAL: LEGOBATMAN 0x00ab3710
extern PLAYERSTARTENTRY PlayerStart[8];

#include "../batman/leveldata_unk.h"
#include "../nu2api/numath/nurand.h"
#include "gamecamera_unk.h"
#include <string.h>

// Partial view of a player/NPC object; only the fields this file touches.
struct GameObject_s {
  u8 pad0[0x58];
  i16 angle58; // 0x58
  i16 angle5a; // 0x5a
  nuvec_s pos; // 0x5c
  f32 vel_x;   // 0x68
  f32 vel_y;   // 0x6c
  f32 vel_z;   // 0x70
  u8 pad74[0x8c - 0x74];
  nuvec_s start_pos; // 0x8c
  u8 pad98[0xa8 - 0x98];
  f32 origin_scale; // 0xa8
  u8 padac[0x1f8 - 0xac];
  u32 flags1f8; // 0x1f8
  u32 flags1fc; // 0x1fc
  f32 move_x;   // 0x200
  f32 move_y;   // 0x204
  f32 move_z;   // 0x208
  u8 pad20c[0x246 - 0x20c];
  i16 angle246; // 0x246
  u8 pad248[5];
  u8 b24d; // 0x24d
  u8 pad24e[9];
  u8 b257; // 0x257
  u8 pad258[0x290 - 0x258];
  u8 packet[1]; // 0x290
  u8 pad291[0x3dc - 0x291];
  nuvec_s pos3dc; // 0x3dc
  u8 pad3e8[0x9db - 0x3e8];
  i8 context; // 0x9db
  u8 pad9dc[0x131c - 0x9dc];
  u8 b131c; // 0x131c
  u8 pad131d[5];
  u8 b1322; // 0x1322
  u8 pad1323[0x1418 - 0x1323];
  u32 flags1418; // 0x1418
  u8 pad141c[0x1524 - 0x141c];
  f32 bottom; // 0x1524
  f32 top;    // 0x1528
};
struct AREADATA_s {
  u8 pad0[0x7c];
  u8 flags7c; // 0x7c
};
// Per-player state at 0x00ab3661, stride 0x14.

struct AISYS_s;
typedef void (*DoorCallback)(WORLDINFO_s *world, DOOR_s *door);
typedef i32 (*DoorCheckCallback)(WORLDINFO_s *world, DOOR_s *door,
                                 GameObject_s *object);
// TCS layout, from saga-pc nu2api/nu3d/nuspline.h
typedef struct nugspline_s { // size 0xc
  i16 length;                // 0x0
  i16 pt_size;               // 0x2
  char *name;                // 0x4
  NUVEC *pts;                // 0x8
} NUGSPLINE;

// GLOBAL: LEGOBATMAN 0x00963654
i32 Door_NextSock = -1;
// GLOBAL: LEGOBATMAN 0x00963658
NUFPCOMJMP Door_ConfigKeywords[] = {
    {"spline", D_spline},
    {"level", D_level},
    {"level_again", D_level_again},
    {"level_freeplay", D_level_freeplay},
    {"cam_spline", D_cam_spline},
    {"cam_wait", D_cam_wait},
    {"cam_blend_time", D_cam_blend_time},
    {"cam_lookatplayers", D_cam_lookatplayers},
    {"1_way", D_one_way},
    {"one_way", D_one_way},
    {"2_player_only", D_two_player_only},
    {"2_players_only", D_two_player_only},
    {"two_player_only", D_two_player_only},
    {"two_players_only", D_two_player_only},
    {"do_not_use", D_do_not_use},
    {"next_sock", D_next_sock},
    {"vehicle", D_vehicle},
    {"use_as_start", D_use_as_start},
    {"cut_scene", D_cut_scene},
    {"cutscene", D_cut_scene},
    {"teleport_player", D_teleport_player},
    {0, 0},
};
// GLOBAL: LEGOBATMAN 0x00963708
i32 door_gizmotype_id = -1;
// GLOBAL: LEGOBATMAN 0x00acafc8
f32 Door_CutCamWaitTime = 0.0f;
// GLOBAL: LEGOBATMAN 0x00acafcc
i32 g_unk00acafcc = 0;
// GLOBAL: LEGOBATMAN 0x00acafd0
i32 g_unk00acafd0 = 0;
// GLOBAL: LEGOBATMAN 0x00acafd4
nuvec_s Door_CutCamPos0 = {0};
// GLOBAL: LEGOBATMAN 0x00acafe0
static DOOR_s *D_door = 0;
// GLOBAL: LEGOBATMAN 0x00acafe4
f32 Door_CutCamWait = 0.0f;
// GLOBAL: LEGOBATMAN 0x00acafe8
nuvec_s Door_CutCamPos1 = {0};
// GLOBAL: LEGOBATMAN 0x00acaff4
f32 Door_CutCamBlendTime = 0.0f;
// GLOBAL: LEGOBATMAN 0x00acaff8
DOOR_s *g_unk00acaff8 = 0;
// GLOBAL: LEGOBATMAN 0x00acaffc
static WORLDINFO_s *D_worldinfo = 0;
// GLOBAL: LEGOBATMAN 0x00acb000
char Door_ExitName[64] = {0};
// GLOBAL: LEGOBATMAN 0x00acb040
char Door_ExitCameraSplineName[32] = {0};
// GLOBAL: LEGOBATMAN 0x00acb060
i32 Door_Start = 0;
// GLOBAL: LEGOBATMAN 0x00acb064
nugspline_s *Door_CutSpline = 0;
// GLOBAL: LEGOBATMAN 0x00acb068
i32 Door_UseCutCam = 0;
// GLOBAL: LEGOBATMAN 0x00acb06c
i32 Door_CutLookAtPlayers = 0;
// GLOBAL: LEGOBATMAN 0x00acb070
i32 g_unk00acb070 = 0;
// GLOBAL: LEGOBATMAN 0x00acb074
DoorCheckCallback g_unk00acb074 = {0};
// GLOBAL: LEGOBATMAN 0x00acb078
f32 g_unk00acb078 = 0.0f;
// GLOBAL: LEGOBATMAN 0x00acb07c
f32 g_unk00acb07c = 0.0f;
// GLOBAL: LEGOBATMAN 0x00acb080
DOOR_s *setlastdoor_last = 0;
// GLOBAL: LEGOBATMAN 0x00acb084
DoorCallback g_unk00acb084 = {0};
// GLOBAL: LEGOBATMAN 0x00acb6a0
u16 g_unk00acb6a0[2] = {0};

// GLOBAL: LEGOBATMAN 0x00aca894
extern LEVELDATA *LDataList;

i32 FUN_0061b460(i32 *key);
static void *Door_UnplayedCutScene(DOOR_s *door);

// Keeps Door_UnplayedCutScene alive and static until its caller is found.
void *Unk_InlineUser_006152c0(DOOR_s *a, DOOR_s *b) {
  void *first = Door_UnplayedCutScene(a);
  if (first != NULL) {
    return first;
  }
  return Door_UnplayedCutScene(b);
}

// 0x2e90 bytes per entry; only the completion flag byte is evidenced.
struct Unk009ca958 {
  u8 pad0000[0x2800];
  u8 flags2800; // 0x2800, bit 0 = completed
  u8 pad2801[0x2e90 - 0x2801];
};

struct GRVLevelEnt;
// GLOBAL: LEGOBATMAN 0x009ca958
extern GRVLevelEnt *LevelProgressData;

i32 InStory(void);
i32 Door_DestinationLevel(DOOR_s *door);

// Same layout as LEVELDATA_s, but the name Hub_ActivateDoorMenu mangles.
struct HIDOORLEVEL_s {
  u8 pad00[0x64];
  u32 flags; // 0x64
  u8 pad68[0xab - 0x68];
  i8 area_index; // 0xab
};
struct GAMECAMERA_s;
struct Unk5f8e80View;

// GLOBAL: LEGOBATMAN 0x00aca89c
extern LEVELDATA *NewLData;
// GLOBAL: LEGOBATMAN 0x00ab0894
extern i32 FreePlay;
// GLOBAL: LEGOBATMAN 0x00ab084c
extern i32 ChallengeMode;
// GLOBAL: LEGOBATMAN 0x00ab089c
extern u32 ResetBits;
// GLOBAL: LEGOBATMAN 0x00acb7a8
extern void *g_unk00acb7a8;
void Player_ClearContext(GameObject_s *object, i32 mode);
void Player_ResetContexts(GameObject_s *object);
i32 SetObjOnSurface(GameObject_s *o, i32 mode);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
void AISysGetCharacterPathPos(AISYS_s *system, GameObject_s *obj,
                              struct AIPACKET_s *packet, i32 checks,
                              i32 ground);
void *NewCutScene(void *info, struct cutsys_s *system, char *name);
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
LEVELDATA_s *Area_FindStatusLevel(AREADATA_s *area, i32 *index);
void Hub_ActivateDoorMenu(WORLDINFO_s *world, DOOR_s *door,
                          HIDOORLEVEL_s **level);
void NewGameMode(void);

// GLOBAL: LEGOBATMAN 0x009630d0
extern f32 g_unk009630d0;
// GLOBAL: LEGOBATMAN 0x0099e3cc
extern f32 MENUDY;
// GLOBAL: LEGOBATMAN 0x0099e3e0
extern f32 dme_sy;
void GameDrawMenuEntry(struct menu_s *menu_, char *text);

typedef struct MISSIONSYS_s MISSIONSYS;
typedef struct MISSIONDATA_s MISSIONDATA;
MISSIONDATA *Mission_Active(MISSIONSYS *ms);
i32 NuPtInPoly(NUVEC *pnt, NUVEC *t0, NUVEC *t1, NUVEC *t2, NUPLANE *plane);
// GLOBAL: LEGOBATMAN 0x00960488
extern i32 g_unk00960488;
// GLOBAL: LEGOBATMAN 0x00960544
extern i32 g_unk00960544;
// GLOBAL: LEGOBATMAN 0x00960548
extern i32 g_unk00960548;

i32 NuFParGetInt(NUFPAR *parser);
f32 NuFParGetFloat(NUFPAR *parser);

LEVELDATA *Level_FindByName(char *name, i32 *idx_out);

struct nugspline_s;
nugspline_s *NuSplineFind(nugscn_s *scene, char *name);

// FUNCTION: LEGOBATMAN 0x00614840
void D_spline(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 64) {
    NuStrCpy(D_door->name, parser->word_buf);
    D_door->spline =
        (DOORSPLINE_s *)NuSplineFind(D_worldinfo->scn140, D_door->name);
    if (D_door->spline == 0 || D_door->spline->length < 4) {
      D_door->spline = 0;
    } else {
      i32 i;
      for (i = 0; i < D_worldinfo->door_count; i++) {
        if (D_worldinfo->doors[i].spline == D_door->spline)
          break;
      }
      if (i < D_worldinfo->door_count)
        D_door->spline = 0;
    }
    if (D_door->spline == 0)
      D_door->name[0] = '\0';
  }
}

// FUNCTION: LEGOBATMAN 0x00614900
void D_level(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    i32 index;
    Level_FindByName(parser->word_buf, &index);
    if (index != -1)
      D_door->level = (i16)index;
  }
}

// FUNCTION: LEGOBATMAN 0x00614940
void D_level_again(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    i32 index;
    Level_FindByName(parser->word_buf, &index);
    if (index != -1)
      D_door->level_f2 = (i16)index;
  }
}

// FUNCTION: LEGOBATMAN 0x00614980
void D_level_freeplay(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    i32 index;
    Level_FindByName(parser->word_buf, &index);
    if (index != -1 && (LDataList[index].flags & 0xe0) == 0)
      D_door->freeplay_level = (i16)index;
  }
}

WORLDINFO_s *WorldInfo_CurrentlyLoading(void);
struct CUTINFO_s *CutScene_Find(struct cutsys_s *system, char *name);

// GLOBAL: LEGOBATMAN 0x0095fd48
extern u64 CharacterMaskAll;

// FUNCTION: LEGOBATMAN 0x006149e0
void D_cam_spline(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 32) {
    NuStrCpy(D_door->camera_spline_name, parser->word_buf);
    D_door->camera_spline = (DOORSPLINE_s *)NuSplineFind(
        D_worldinfo->scn140, D_door->camera_spline_name);
    if (D_door->camera_spline != 0 && D_door->camera_spline->length != 2) {
      D_door->camera_spline = 0;
      D_door->camera_spline_name[0] = '\0';
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00614a70
void D_cam_wait(NUFPAR *parser) {
  D_door->camera_wait = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00614a90
void D_cam_blend_time(NUFPAR *parser) {
  D_door->camera_blend_time = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00614ab0
void D_cam_lookatplayers(NUFPAR *parser) { D_door->flags |= 2; }

// FUNCTION: LEGOBATMAN 0x00614ac0
void D_one_way(NUFPAR *parser) { D_door->flags |= 1; }

// FUNCTION: LEGOBATMAN 0x00614ad0
void D_two_player_only(NUFPAR *parser) { D_door->flags |= 0x10; }

// FUNCTION: LEGOBATMAN 0x00614ae0
void D_do_not_use(NUFPAR *parser) { D_door->flags |= 4; }

// FUNCTION: LEGOBATMAN 0x00614af0
void D_next_sock(NUFPAR *parser) {
  i32 next_sock = NuFParGetInt(parser);
  if ((u32)next_sock <= 31)
    D_door->next_sock = next_sock;
}

// FUNCTION: LEGOBATMAN 0x00614b10
void D_vehicle(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "all") == 0) {
      D_door->takeover_character_mask = CharacterMaskAll;
    } else {
      i32 type = g_unk00ad68ec(parser->word_buf);
      if (type < 64)
        D_door->takeover_character_mask |= (u64)1 << type;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00614ba0
void D_use_as_start(NUFPAR *parser) { D_door->flags |= 8; }

// FUNCTION: LEGOBATMAN 0x00614bb0
void D_cut_scene(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    D_door->cutscene = (void *)CutScene_Find(
        (struct cutsys_s *)(WorldInfo_CurrentlyLoading()->cutscene_sys),
        parser->word_buf);
  }
}

// FUNCTION: LEGOBATMAN 0x00614bf0
static i32 D_ParseGround(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "air") == 0)
    return 0;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00614c20
void D_teleport_player(NUFPAR *parser) {
  D_door->flags |= 0x20;
  D_door->teleport_in = 1;
  D_door->teleport_out = 1;
  while (NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "in") == 0) {
      D_door->teleport_in = D_ParseGround(parser);
    } else if (NuStrICmp(parser->word_buf, "out") == 0) {
      D_door->teleport_out = D_ParseGround(parser);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00614d10
void Doors_Configure(WORLDINFO_s *world, char *config) {
  NUFPAR *parser;
  DOOR_s *door;
  i32 in_door;
  world->doors = NULL;
  if (world->scn140 == NULL) {
    return;
  }
  parser = NuFParCreateMem("doors", config, 0xffff);
  if (parser == NULL) {
    return;
  }
  world->buf104.addr = (world->buf104.addr + 15) & ~15u;
  world->doors = door = (DOOR_s *)world->buf104.addr;
  NuFParPushCom(parser, Door_ConfigKeywords);
  in_door = 0;
  while (NuFParGetLine(parser) != 0) {
    if (NuFParGetWord(parser) == 0) {
      continue;
    }
    if (in_door) {
      if (NuStrICmp(parser->word_buf, "door_end") == 0) {
        in_door = 0;
        if (door->spline != NULL && door->level != -1) {
          if (door->freeplay_level == -1) {
            door->freeplay_level = door->level;
          }
          ++door;
          ++world->door_count;
        }
      } else {
        NuFParInterpretWord(parser);
      }
    } else if (NuStrICmp(parser->word_buf, "door_start") == 0) {
      in_door = 1;
      D_worldinfo = world;
      D_door = door;
      door->name[0] = '\0';
      door->camera_spline_name[0] = '\0';
      door->spline = NULL;
      door->pos = v000;
      door->radius = 1.0f;
      door->normal = v001;
      door->level = -1;
      door->level_f2 = -1;
      door->freeplay_level = -1;
      door->next_sock = -1;
      door->flags = 0;
      door->vehicle = -1;
      door->active = 0;
      door->camera_spline = NULL;
      door->camera_wait = 0.0f;
      door->camera_blend_time = 1.0f;
      door->takeover_character_mask = 0;
    }
  }
  NuFParDestroy(parser);
  if (world->door_count > 0) {
    world->buf104.addr = ((u32)door + 15) & ~15u;
  } else {
    world->doors = NULL;
  }
}

// name is a Mac pairing hint (order): verify
// from saga legoapi/props/doors/doors.cpp
// FUNCTION: LEGOBATMAN 0x00614f20
void Door_Reset() {
  Door_ExitName[0] = '\0';
  Door_Start = 0;
  Door_NextSock = -1;
}

// from saga-pc legoapi/doors.cpp
// FUNCTION: LEGOBATMAN 0x00614f40
void Doors_Init(WORLDINFO_s *world) {
  DOOR_s *door;
  i32 index;
  setlastdoor_last = NULL;
  world->start_door = NULL;
  door = world->doors;
  if (door == NULL) {
    return;
  }
  for (index = 0; index < world->door_count; ++index, ++door) {
    f32 distance;
    NuVecAdd(&door->pos, &door->spline->pts[0], &door->spline->pts[1]);
    NuVecAdd(&door->pos, &door->pos, &door->spline->pts[2]);
    NuVecAdd(&door->pos, &door->pos, &door->spline->pts[3]);
    NuVecScale(&door->pos, &door->pos, 0.25f);
    door->radius = NuVecDist(&door->pos, &door->spline->pts[0], NULL);
    distance = NuVecDist(&door->pos, &door->spline->pts[1], NULL);
    if (distance > door->radius) {
      door->radius = distance;
    }
    distance = NuVecDist(&door->pos, &door->spline->pts[2], NULL);
    if (distance > door->radius) {
      door->radius = distance;
    }
    distance = NuVecDist(&door->pos, &door->spline->pts[3], NULL);
    if (distance > door->radius) {
      door->radius = distance;
    }
    door->radius *= 1.01f;
    NuVecSurfaceNormal(&door->normal, &door->spline->pts[0],
                       &door->spline->pts[1], &door->spline->pts[3]);
    door->point0 = door->spline->pts[0];
    door->point1 = door->spline->pts[1];
    door->point3 = door->spline->pts[3];
    NuVecAdd(&door->opposite_midpoint, &door->point1, &door->point3);
    NuVecScale(&door->opposite_midpoint, &door->opposite_midpoint, 0.5f);
    NuVecSub(&door->opposite_midpoint, &door->opposite_midpoint, &door->point0);
    NuVecScale(&door->opposite_midpoint, &door->opposite_midpoint, 2.0f);
    NuVecAdd(&door->opposite_midpoint, &door->opposite_midpoint, &door->point0);
    NuVecSurfaceNormal(&door->normal, &door->point0, &door->point1,
                       &door->point3);
    NuPlnEqn(&door->plane, &door->point0, &door->point1, &door->point3);
    if (world->start_door == NULL &&
        (door->flags & DOOR_FLAG_USE_AS_START) != 0 &&
        door->spline->length >= 6) {
      world->start_door = door;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00615190
DOOR_s *Door_FindByName(WORLDINFO_s *world, char *name) {
  DOOR_s *door = world->doors;
  if (door != 0) {
    for (i32 i = 0; i < world->door_count; i++, door++) {
      if (NuStrICmp(name, door->name) == 0) {
        return door;
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006151e0
void Door_SetCutCam(DOOR_s *door) {
  Door_UseCutCam = 0;
  if (door->camera_spline != 0) {
    Door_UseCutCam = 1;
    Door_CutCamPos0 = door->camera_spline->pts[0];
    Door_CutCamPos1 = door->camera_spline->pts[1];
  } else {
    if (door->camera_spline_name[0] == '\0' ||
        door->level == WORLD->level_idx) {
      return;
    }
    Door_UseCutCam = 1;
    NuStrCpy(Door_ExitCameraSplineName, door->camera_spline_name);
  }
  Door_CutCamWait = Door_CutCamWaitTime = door->camera_wait;
  Door_CutCamBlendTime = door->camera_blend_time;
  Door_CutLookAtPlayers = door->flags & 2;
}

// FUNCTION: LEGOBATMAN 0x006152c0
static void *Door_UnplayedCutScene(DOOR_s *door) {
  if (door->cutscene != NULL && FUN_0061b460((i32 *)door->cutscene) == 0) {
    return door->cutscene;
  }
  g_unk00acafcc = 0;
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x006152f0
i32 Door_DestinationLevel(DOOR_s *door) {
  if (InStory() == 0 && door->freeplay_level != -1)
    return door->freeplay_level;
  if (door->level_f2 != -1) {
    if (LDataList[door->level].area_index != -1 &&
        LDataList[door->level_f2].area_index ==
            LDataList[door->level].area_index &&
        LDataList[door->level].area_level_index != -1 &&
        (((Unk009ca958 *)
              LevelProgressData)[LDataList[door->level].area_level_index]
             .flags2800 &
         1))
      return door->level_f2;
  }
  return door->level;
}

// FUNCTION: LEGOBATMAN 0x00615390
i32 StartDoorPositions(void) {
  Door_Start = 0;
  if (Door_ExitName[0] != '\0') {
    DOOR_s *door = WORLD->doors;
    if (door != 0) {
      for (i32 i = 0; i < WORLD->door_count; i++, door++) {
        if (door->spline != 0 && NuStrICmp(door->name, Door_ExitName) == 0) {
          for (i32 i = 0; i < 8; i++) {
            i32 k = i * 2 + 4;
            if (door->spline->length > k + 1) {
              nuvec_s tmp;
              PlayerStart[i].pos = &door->spline->pts[k];
              NuVecSub(&tmp, &door->spline->pts[k + 1], PlayerStart[i].pos);
              PlayerStart[i].angle = NuAtan2D(tmp.x, tmp.z);
            } else {
              PlayerStart[i].pos = PlayerStart[i - 1].pos;
              PlayerStart[i].angle = PlayerStart[i - 1].angle;
            }
          }
          Door_Start = 1;
          return 1;
        }
      }
    }
    Door_ExitName[0] = '\0';
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00615490
u8 *FindDoorEntry_00615490(WORLDINFO_s *ctx_, i32 level, i32 id, nuvec_s *pos) {
  u8 *ctx = (u8 *)ctx_;
  u8 *e = *(u8 **)(ctx + 0x47a8);
  u8 *best;
  if (e == 0) {
    return 0;
  }
  f32 bestDist = 1000000.0f;
  best = 0;
  for (i32 i = 0; i < *(i32 *)(ctx + 0x47ac); i++, e += 0x128) {
    if (e[0xf9] & 4) {
      continue;
    }
    i16 a = *(i16 *)(e + 0xf0);
    if ((u16)a == 0xffff) {
      continue;
    }
    // The `!pos` return is written in both arms: c2 merges the copies, but
    // counts both uses of pos when it hands out ebp and ebx.
    if (id != -1 && a == id) {
      if (!pos) {
        return e;
      }
    } else {
      if (level == -1 ||
          (i32) * (i8 *)((u8 *)LDataList + a * 0x150 + 0xab) != level) {
        continue;
      }
      if (!pos) {
        return e;
      }
    }
    f32 d = NuVecDistSqr(pos, (nuvec_s *)(e + 0xd4), 0);
    if (d < bestDist) {
      bestDist = d;
      best = e;
    }
  }
  return best;
}

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);
i32 GizmoGetUniqueName(GIZMOSYS_s *gizmo_sys, char *prefix, char *name,
                       char *result, i32 result_size);

// FUNCTION: LEGOBATMAN 0x00615580
i32 Door_GetMaxGizmos(void *door) {
  WORLDINFO_s *world = (WORLDINFO_s *)door;
  return world != NULL ? world->current_level->max_doors : 0;
}

// FUNCTION: LEGOBATMAN 0x006155a0
void Door_AddGizmos(struct GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr,
                    void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL && world->doors != NULL) {
    for (i32 i = 0; i < world->door_count; i++) {
      GizmoGetUniqueName(world->gizmo_sys, "Door_", world->doors[i].name,
                         &world->doors[i].name[0x40], 0x40);
      AddGizmo(gizmo_sys, type_id, NULL, &world->doors[i]);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00615620
char *Door_GetGizmoName(GIZMO *gizmo) {
  if (gizmo == NULL || gizmo->object == NULL)
    return NULL;
  DOOR_s *door = (DOOR_s *)gizmo->object;
  return &door->name[0x40];
}

// FUNCTION: LEGOBATMAN 0x00615640
i32 Door_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
  if (gizmo == NULL || gizmo->object == NULL)
    return 0;
  DOOR_s *door = (DOOR_s *)gizmo->object;
  return door->active == 0;
}

// FUNCTION: LEGOBATMAN 0x00615660
i32 Door_GetNumOutputs(GIZMO *gizmo) { return 1; }

// FUNCTION: LEGOBATMAN 0x00615670
char *Door_GetOutputName(GIZMO *gizmo, i32 output) { return "Active"; }

// FUNCTION: LEGOBATMAN 0x00615680
void Door_Activate(GIZMO *gizmo, i32 value) {
  if (gizmo == NULL || gizmo->object == NULL)
    return;
  DOOR_s *door = (DOOR_s *)gizmo->object;
  door->active = value == 0;
}

// FUNCTION: LEGOBATMAN 0x006156a0
ADDGIZMOTYPE *Door_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00acb088
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = "Door";
  addtype.prefix = "";
  addtype.progress_size = 0;
  addtype.fns.get_max_gizmos_fn = Door_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = Door_AddGizmos;
  addtype.fns.early_update_fn = NULL;
  addtype.fns.late_update_fn = NULL;
  addtype.fns.draw_fn = NULL;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = Door_GetGizmoName;
  addtype.fns.get_output_fn = Door_GetOutput;
  addtype.fns.get_output_name_fn = Door_GetOutputName;
  addtype.fns.get_num_outputs_fn = Door_GetNumOutputs;
  addtype.fns.activate_fn = Door_Activate;
  addtype.fns.activate_rev_fn = NULL;
  addtype.fns.set_visibility_fn = NULL;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = NULL;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = NULL;
  addtype.fns.clear_progress_fn = NULL;
  addtype.fns.store_progress_fn = NULL;
  addtype.fns.reset_fn = NULL;
  addtype.fns.reserve_buffer_space_fn = NULL;
  addtype.fns.load_fn = NULL;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  door_gizmotype_id = type_id;
  return &addtype;
}

// FUNCTION: LEGOBATMAN 0x00615790
void MenuDrawGotoDoor(MENU_s *menu) {
  char text[0x80];
  i32 i;
  menu->scale = g_unk009630d0;
  menu->row_step =
      (menu->last_row - menu->first_row) * MENUDY * menu->scale * 0.5;
  menu->y = -menu->selected_row * MENUDY * menu->scale;
  for (i = 0; i < WORLD->door_count; i++) {
    dme_sy = menu->scale;
    NuStrCpy(text, WORLD->doors[i].name);
    if ((u16)WORLD->doors[i].level != 0xffff &&
        WORLD->doors[i].level != WORLD->level_idx) {
      NuStrCat(text, "~2 >>> ~0");
      NuStrCat(text, LDataList[WORLD->doors[i].level].name);
    }
    GameDrawMenuEntry((struct menu_s *)menu, text);
  }
}

// FUNCTION: LEGOBATMAN 0x006158f0
void FUN_006158f0(WORLDINFO_s *world, DOOR_s *door, GameObject_s *object,
                  i32 mode) {
  HIDOORLEVEL_s *level;
  void *cutscene;
  i32 dest;
  i32 i;

  if (door->flags & 0x10) {
    if (Player[0] == NULL || !(Player[0]->flags1fc & 0x80) ||
        Player[1] == NULL || !(Player[1]->flags1fc & 0x80)) {
      return;
    }
  }
  if ((*(HIDOORLEVEL_s **)&NewLData) != NULL) {
    return;
  }
  if ((u16)door->level != 0xffff) {
    if (object != NULL && door->level == world->level_idx &&
        (door->flags & 0x20) && door->spline->length >= 6) {
      nuvec_s *pts = door->spline->pts;
      object->pos = door->spline->pts[4];
      object->vel_z = object->vel_x = 0.0f;
      object->pos3dc = object->pos;
      AISysGetCharacterPathPos(WORLD->aisys, (GameObject_s *)object,
                               (struct AIPACKET_s *)object->packet, 0xff, 1);
      if (door->teleport_out == 1) {
        object->angle5a = object->angle58 = object->angle246 =
            NuAtan2D(pts[5].x - pts[4].x, pts[5].z - pts[4].z);
        Player_ClearContext(object, 1);
        Player_ResetContexts(object);
        SetObjOnSurface((GameObject_s *)object, 0);
      } else {
        object->angle5a = object->angle58 = object->angle246 = qrand();
        object->vel_y = 0.0f;
        object->b24d = 0;
      }
      GameCam_Blend(NULL, 1.0f, 0.0f, 1);
      return;
    }
    NuStrCpy(Door_ExitName, door->name);
    cutscene = NULL;
    if (door->cutscene != NULL && FUN_0061b460((i32 *)door->cutscene) == 0) {
      cutscene = door->cutscene;
    } else {
      g_unk00acafcc = 0;
    }
    if (cutscene != NULL) {
      if (g_unk00acafcc != 0) {
        ((void *(*)(void *, void *, char *, i32))NewCutScene)(
            cutscene, WorldInfo_CurrentlyActive()->cutscene_sys, NULL, 0);
      } else {
        g_unk00acb7a8 = cutscene;
        StartDoorPositions();
        NewGameMode();
      }
      goto done;
    }
    dest = Door_DestinationLevel(door);
    if (dest != world->level_idx) {
      (*(HIDOORLEVEL_s **)&NewLData) = (HIDOORLEVEL_s *)&LDataList[dest];
      if (FreePlay != 0 && ((*(HIDOORLEVEL_s **)&NewLData)->flags & 0x80)) {
        (*(HIDOORLEVEL_s **)&NewLData) =
            (HIDOORLEVEL_s *)Area_FindStatusLevel(WORLD->area, NULL);
        if ((*(HIDOORLEVEL_s **)&NewLData) != NULL) {
          if (ChallengeMode != 0) {
            ChallengeMode = 4;
          }
        } else {
          (*(HIDOORLEVEL_s **)&NewLData) = (HIDOORLEVEL_s *)&LDataList[dest];
        }
      }
    } else {
      StartDoorPositions();
      NewGameMode();
      for (i = 0; i < 8; i++) {
        if (Player[i] != NULL) {
          PlayerProgress[i].jump_variant = Player[i]->b131c == 1;
          PlayerProgress[i].saved_hitpoints =
              Player[i]->b257 ? 4 : Player[i]->b1322;
        }
      }
      g_unk00acb070 = 1;
    }
  done:
    Door_NextSock = door->next_sock;
    Door_SetCutCam(door);
  }
  ResetBits |= 8;
  level = (*(HIDOORLEVEL_s **)&NewLData);
  if (level != NULL && (void *)level != (void *)world->current_level) {
    if (world->area != NULL && (world->area->flags7c & 0x40) &&
        !(level->flags & 0x1000000)) {
      Hub_ActivateDoorMenu(world, door, (HIDOORLEVEL_s **)&NewLData);
    } else if (level->area_index == world->area_idx) {
      g_unk00acafd0 = 1;
    }
  }
  g_unk00acaff8 = door;
  if (g_unk00acb084 != NULL) {
    g_unk00acb084(world, door);
  }
}

// FUNCTION: LEGOBATMAN 0x00615d00
void Doors_SetLastDoor(DOOR_s *door) {
  if (door != NULL && door != setlastdoor_last) {
    NuStrCpy(Door_ExitName, door->name);
    StartDoorPositions();
    setlastdoor_last = door;
    g_unk00acaff8 = door;
  }
}

// from saga-pc legoapi/doors.cpp
// FUNCTION: LEGOBATMAN 0x00615d40
void Doors_Check(WORLDINFO_s *world, GameObject_s *object) {
  DOOR_s *door;
  NUVEC previous;
  NUVEC current;
  NUVEC previous_offset;
  NUVEC current_offset;
  NUVEC intersection;
  NUVEC block_normal;
  f32 centre_height;
  f32 previous_distance;
  f32 current_distance;
  f32 ratio;
  i32 index;
  i32 direction;
  i32 two_players;
  i32 allow = 1;
  if (object->b257 != 0 ||
      (g_unk00960488 != -1 && object->context == g_unk00960488) ||
      (*(HIDOORLEVEL_s **)&NewLData) != NULL ||
      (g_unk00960544 != -1 && object->context == g_unk00960544) ||
      (g_unk00960548 != -1 && object->context == g_unk00960548)) {
    return;
  }
  door = WORLD->doors;
  if (door == NULL || (object->flags1f8 & 0x40000) != 0) {
    return;
  }
  if ((object->flags1418 & 0x800) != 0) {
    allow = 0;
  }
  two_players = Player[0] != NULL && (Player[0]->flags1fc & 0x80) != 0 &&
                Player[1] != NULL && (Player[1]->flags1fc & 0x80) != 0;
  centre_height = (object->bottom + object->top) * object->origin_scale * 0.5;
  previous.x = object->start_pos.x;
  previous.y = object->start_pos.y + centre_height;
  previous.z = object->start_pos.z;
  current.x = object->pos.x;
  current.y = object->pos.y + centre_height;
  current.z = object->pos.z;
  for (index = 0; index < WORLD->door_count; ++index, ++door) {
    if ((door->flags & 4) != 0 || door->active != 0) {
      continue;
    }
    if (Mission_Active(NULL) != NULL && door->level != world->level_idx) {
      continue;
    }
    NuVecSub(&previous_offset, &previous, &door->pos);
    NuVecSub(&current_offset, &current, &door->pos);
    previous_distance = NuVecDot(&door->normal, &previous_offset);
    current_distance = NuVecDot(&door->normal, &current_offset);
    if (previous_distance < 0.0f && current_distance >= 0.0f) {
      direction = 1;
    } else if ((door->flags & 1) == 0 && previous_distance >= 0.0f &&
               current_distance < 0.0f) {
      direction = 2;
    } else {
      continue;
    }
    previous_distance = NuFabs(previous_distance);
    current_distance = NuFabs(current_distance);
    ratio = previous_distance / (current_distance + previous_distance);
    intersection.x = previous.x + (current.x - previous.x) * ratio;
    intersection.y = previous.y + (current.y - previous.y) * ratio;
    intersection.z = previous.z + (current.z - previous.z) * ratio;
    if (NuPtInPoly(&intersection, &door->point0, &door->point1, &door->point3,
                   &door->plane) == 0 &&
        NuPtInPoly(&intersection, &door->point1, &door->opposite_midpoint,
                   &door->point3, &door->plane) == 0) {
      continue;
    }
    if ((((object->flags1fc >> 7) & 1) && allow) ||
        (!((object->flags1fc >> 7) & 1) && (door->flags & 0x20) != 0 &&
         ((door->flags & 0x10) == 0 || two_players))) {
      if (g_unk00acb074 == NULL || !g_unk00acb074(world, door, object)) {
        FUN_006158f0(world, door, object, 1);
        return;
      }
    }
    if (!(NuFabs(door->normal.y) < NuSinApprox(0x1555))) {
      return;
    }
    object->pos = object->start_pos;
    block_normal = door->normal;
    if (direction == 2) {
      NuVecRotateY(&block_normal, &block_normal, 0x8000);
    }
    object->move_x = object->move_x - block_normal.x * 10.0;
    object->move_z = object->move_z - block_normal.z * 10.0;
    return;
  }
}

// FUNCTION: LEGOBATMAN 0x006161c0
void FUN_006161c0(MENU_s *menu) {
  if (menu->confirm != 0) {
    DOOR_s *door = &WORLD->doors[menu->selected_row - menu->first_row];
    if (door->flags & 0x20) {
      if (Paused != 0 && pause_i_pad != -1 && Player[pause_i_pad] != NULL) {
        FUN_006158f0(WORLD, door, Player[pause_i_pad], 1);
        MenuReset();
        ResumeGame(0);
      } else {
        GameAudio_PlaySfx(0x45, NULL, 0, 0);
      }
    } else {
      FUN_006158f0(WORLD, door, NULL, 1);
    }
  } else if (menu->cancel != 0) {
    BackupMenu();
  }
}

// FUNCTION: LEGOBATMAN 0x00616260
void Unk_00616260(void) {}

// FUNCTION: LEGOBATMAN 0x00616270
void Unk_00616270(void) {}
