// batman/unk_0060f560.cpp: level name lookup and the level title. Probably one
// original file with unk_0060ce80.cpp: 0x0060f640 calls the NuSinApprox copy at
// 0x0060d030.

#include "../gameapi/unk_0060f560.h"
#include "../gameapi/area_unk.h"
#include "../gameapi/fadesys_unk.h"
#include "../gameapi/streamstate_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_fn_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"
#include <string.h>

struct LEVELDATA_s;
// GLOBAL: LEGOBATMAN 0x009630d0
extern f32 g_unk009630d0;
// GLOBAL: LEGOBATMAN 0x00963274
extern i32 g_unk00963274;

// GLOBAL: LEGOBATMAN 0x00963450
f32 g_unk00963450 = -0.745f;
// GLOBAL: LEGOBATMAN 0x00963454
f32 g_unk00963454 = 0.5f;
// GLOBAL: LEGOBATMAN 0x00963458
f32 g_unk00963458 = 1.0f;
// GLOBAL: LEGOBATMAN 0x0096345c
f32 g_unk0096345c = 1.0f;
// GLOBAL: LEGOBATMAN 0x00aca8b4
extern LEVELDATA_s *BatcaveLevelE;
// GLOBAL: LEGOBATMAN 0x00aca8c0
extern LEVELDATA_s *CREDITS_LDATA;
// GLOBAL: LEGOBATMAN 0x00aca90c
Unk60f560Entry *g_unk00aca90c = 0;
// GLOBAL: LEGOBATMAN 0x00aca910
char g_unk00aca910[64] = {0};
// GLOBAL: LEGOBATMAN 0x00aca950
LEVELDATA_s *Chapter1IntroALevel = 0;
// GLOBAL: LEGOBATMAN 0x00aca954
LEVELDATA_s *GothamStreetsIntroLevel = 0;

static f32 NuSinApprox(i32 angle);

struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
i32 GetMenuID();
struct Unk60f560Obj {
  char pad0[0x12c];
  char *f12c;
  char *f130;
};
struct GAMECAMERA_s;
// GLOBAL: LEGOBATMAN 0x0095f624
extern GAMECAMERA_s *GameCam;
extern char **TTab;
extern i16 *g_unk00a9581c;

static __forceinline char *Unk60f560Find(Unk60f560Obj *obj) {
  Unk60f560Entry *e = g_unk00aca90c;
  if (e) {
    if (((i8 *)GameCam)[1] >= 0 && ((i8 *)GameCam)[1] < 32) {
      u32 bit = 1 << ((i8 *)GameCam)[1];
      for (; e->key; e++) {
        if (*(i32 *)&obj->f12c == *e->key && (e->mask & bit) &&
            (i16)e->idx != -1 &&
            (!(u16 *)g_unk00a9581c || e->idx != *(u16 *)g_unk00a9581c) &&
            TTab[(i16)e->idx] != 0)
          return TTab[(i16)e->idx];
      }
    }
  }
  return 0;
}
char *FUN_0060f560(Unk60f560Obj *obj);

extern f32 g_unk00aca890;
extern LEVELDATA_s *TITLES_LDATA;
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                            f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                            u8 green, u8 blue, f32 max_width, i32 max_lines,
                            void *message_box, i32 suppress_draw, i32 alpha);

// GLOBAL: LEGOBATMAN 0x00aca8a4
extern i32 LEVELCOUNT;

// GLOBAL: LEGOBATMAN 0x00aca894
extern LEVELDATA *LDataList;
void GameDrawMenuEntry(struct menu_s *menu_, char *text);
struct MISSIONDATA_s *Mission_Active(struct MISSIONSYS_s *ms);

// GLOBAL: LEGOBATMAN 0x00aa0568
extern char ConfigBuffer[];

extern "C" i32 NuFileLoadBuffer(char *name, void *buffer, i32 size);
i32 Text_StripComments(char *in, char *out, i32 flag);

// FUNCTION: LEGOBATMAN 0x0060ee60
void Level_LoadConfigFile(WORLDINFO_s *world) {
  char name[128];

  ConfigBuffer[0] = '\0';
  NuSPrintf(name, "%s.txt", world->config_file);

  world->buf104.addr = (world->buf104.addr + 3) & ~3;
  i32 bytesRead = NuFileLoadBuffer(name, world->buf104.void_ptr, 0x10000);
  world->config_count = bytesRead;
  if (bytesRead > 0) {
    ((char *)world->buf104.void_ptr)[bytesRead] = '\0';
    bytesRead =
        Text_StripComments((char *)world->buf104.void_ptr, ConfigBuffer, 1);
    world->config_count = bytesRead;
  }
}

struct Unk0060efa0Vt {
  char pad0[0x80];
  void (*callback)(void *);
};
struct Unk0060efa0Obj {
  char pad0[0x12c];
  Unk0060efa0Vt *vt;
};

extern f32 DoubleScoreTime;
extern i32 g_unk00aca418;
void GameAudio_PlaySfxAndSetVolume(i32 sfx, nuvec_s *position, f32 volume);
u64 Cheats_CheckFlags(u64 flags);

struct Unk0060ef10Vt {
  char pad0[0x78];
  void (*callback)(void *);
};
struct Unk0060ef10Obj {
  char pad0[0x12c];
  Unk0060ef10Vt *vt;
};
// FUNCTION: LEGOBATMAN 0x0060ef10
void FUN_0060ef10(Unk0060ef10Obj *obj) {
  void (*cb)(void *) = obj->vt->callback;
  if (cb != NULL) {
    cb(obj);
  }
  if (DoubleScoreTime > 0.0f) {
    i32 a = (i32)(GameTimer.time_elapsed * 2.0);
    i32 b = (i32)(GameTimer.last_time_elapsed * 2.0);
    if (a != b) {
      GameAudio_PlaySfxAndSetVolume(0x48, 0, DoubleScoreTime);
    }
  }
  if (g_unk00aca418 == 0 && Cheats_CheckFlags(0x2000) != 0) {
    g_unk00aca418 = 1;
  }
}

// FUNCTION: LEGOBATMAN 0x0060efa0
void FUN_0060efa0(Unk0060efa0Obj *obj) {
  void (*cb)(void *) = obj->vt->callback;
  if (cb != NULL) {
    cb(obj);
  }
}

extern i32 g_unk00ab39e0;
// GLOBAL: LEGOBATMAN 0x00aca89c
extern LEVELDATA *NewLData;
// FUNCTION: LEGOBATMAN 0x0060efc0
void GoToNewLevel(i32 level_index) {
  NewLData = &LDataList[level_index];
  if (g_unk00ab39d0.current != -1) {
    g_unk00ab39e0 = 1;
  }
}

extern i32 g_unk00a97d5c;
extern i32 FreePlay;
LEVELDATA *Area_FindStatusLevel(AREADATA *area, i32 *indexDest);

// FUNCTION: LEGOBATMAN 0x0060eff0
void CompleteLevel(WORLDINFO_s *world) {
  LEVELDATA *level;

  level = NewLData;
  g_unk00a97d5c = 1;
  if (level == NULL || ((level->flags & 0xe0) != 0 && FreePlay != 0)) {
    level = Area_FindStatusLevel(world->area, NULL);
    NewLData = level;
  }
  if (g_unk00ab39d0.current != -1) {
    g_unk00ab39e0 = 1;
  }
}

// GLOBAL: LEGOBATMAN 0x00acb710
extern GameObject_s *g_unk00acb710; // CutDeadVehiclePlayer
// GLOBAL: LEGOBATMAN 0x00ab089c
extern u32 ResetBits;
// GLOBAL: LEGOBATMAN 0x00ab3980
extern GameObject_s *player;
// GLOBAL: LEGOBATMAN 0x00ab3984
extern GameObject_s *player2;
// GLOBAL: LEGOBATMAN 0x009c5a5c
extern i32 g_unk009c5a5c;
// GLOBAL: LEGOBATMAN 0x009c5a58
extern i32 g_unk009c5a58;
// GLOBAL: LEGOBATMAN 0x009652c4
extern i32 pickup_gizmotype_id;
void *NewCutScene(void *info, struct cutsys_s *system, char *name);
void NewGameMode();
void GizmoTypeStoreProgress(GIZMOSYS_s *gizmo_sys, void *world,
                            i32 progress_index, i32 type_id, char *name);

// FUNCTION: LEGOBATMAN 0x0060f050
void FUN_0060f050(WORLDINFO_s *world, char *cutscene) {
  g_unk00acb710 = NULL;
  if (world != NULL && ((void *(*)(void *, void *, char *, i32))NewCutScene)(
                           NULL, world->cutscene_sys, cutscene, 0) != NULL) {
    ResetBits |= 7;
    if (player != NULL && ((u8 *)player)[0x257] != 0) {
      g_unk00acb710 = player;
    } else if (player2 != NULL && ((u8 *)player2)[0x257] != 0) {
      g_unk00acb710 = player2;
    }
    g_unk009c5a5c = 1;
  } else {
    NewGameMode();
    ResetBits |= 0x17;
    g_unk009c5a58 = 1;
    g_unk00a97d5c = 1;
    GizmoTypeStoreProgress(WORLD->gizmoSys2b0c, WORLD,
                           ((i8 *)WORLD->current_level)[0xd8],
                           pickup_gizmotype_id, NULL);
  }
}

struct Unk5dfbd0;
Unk5dfbd0 *FUN_005dfbd0(i32 id);
// GLOBAL: LEGOBATMAN 0x00aca880
extern i32 g_unk00aca880[4];
// GLOBAL: LEGOBATMAN 0x00aca840
extern f32 LevTime[16];
extern f32 FRAMETIME;

struct Unk60f100Mission {
  char pad0[0x12];
  i8 v;
};
// GLOBAL: LEGOBATMAN 0x00ac6f40
extern void (*g_unk00ac6f40)(void);
extern i32 g_unk00ab39e4;
extern i32 g_unk009cae34;
// GLOBAL: LEGOBATMAN 0x00aca900
extern i32 g_unk00aca900;
extern i32 SuperStory;
extern i32 SuperStoryEpisode;
// GLOBAL: LEGOBATMAN 0x0096389c
extern i32 hub_from_superstory;
// GLOBAL: LEGOBATMAN 0x009638a0
extern i32 g_unk009638a0;
// GLOBAL: LEGOBATMAN 0x00aca8a0
extern LEVELDATA *PrevLevelData;
void Unk_00719d90Set(i32 v);
void Door_Reset();

// FUNCTION: LEGOBATMAN 0x0060f100
void FUN_0060f100(LEVELDATA *cur, i32 b, i32 c, i32 d) {
  if (g_unk00ac6f40 != NULL) {
    g_unk00ac6f40();
  }
  if (g_unk00ab39e4 == 0) {
    Unk_00719d90Set(1);
    g_unk00ab39d0.abort = 1;
    g_unk00ab39e4 = 1;
  }
  Door_Reset();
  NewLData = cur;
  g_unk009cae34 = 1;
  g_unk00963274 = b;
  g_unk00aca900 = c;
  (*(i32 *)&PrevLevelData) = 0;
  if (WORLD->area == NULL || !(WORLD->area->flags & 0x40)) {
    if (SuperStory != 0) {
      hub_from_superstory = SuperStoryEpisode;
    } else {
      Unk60f100Mission *m = (Unk60f100Mission *)Mission_Active(NULL);
      if (m != NULL && NewLData != NULL &&
          (*(u32 *)((u8 *)NewLData + 0x64) & 0x1000000)) {
        g_unk009638a0 = m->v;
      }
    }
  }
}

i32 Players_AveragePos(struct nuvec_s *position,
                       struct SOCKPOSITION_s *socket_position);
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
extern u8 *FindDoorEntry_00615490(WORLDINFO_s *world, i32 a, i32 b,
                                  nuvec_s *pos);
extern i32 g_unk009608a0;

// FUNCTION: LEGOBATMAN 0x0060f1d0
void LevelStreaming_DoorOverride(WORLDINFO_s *world, LEVELDATA_s *level,
                                 f32 radius, f32 *distance) {
  nuvec_s position;
  if (level != NULL && Players_AveragePos(&position, NULL) != 0) {
    u8 *door = (u8 *)FindDoorEntry_00615490(
        world, -1, *(i16 *)((u8 *)level + 0x62), &position);
    if (door != NULL) {
      f32 distance_squared =
          NuVecDistSqr(&position, (nuvec_s *)(door + 0xd4), NULL);
      if (distance_squared < radius * radius) {
        g_unk009608a0 = *(i16 *)((u8 *)level + 0x62);
        if (distance != NULL) {
          *distance = NuFsqrt(distance_squared);
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0060f270
i32 FUN_0060f270(void) {
  i32 n = 0;
  for (i32 i = 0; i < LEVELCOUNT; i++) {
    if (*(i8 *)((u8 *)&LDataList[i] + 0xab) == -1) {
      if (*(LEVELDATA **)((u8 *)WORLD + 0x12c) == &LDataList[i]) {
        return n;
      }
      n++;
    }
  }
  return -1;
}

struct Unk0060f2c0Menu {
  u8 pad00[0x34];
  i32 index; // 0x34
  u8 pad38[0x64 - 0x38];
  i32 i64; // 0x64
  i32 i68; // 0x68
};

typedef void (*LoadLevelFn0060f2c0)(LEVELDATA *, i32, i32, i32);
void BackupMenu(void);

// FUNCTION: LEGOBATMAN 0x0060f2c0
void FUN_0060f2c0(Unk0060f2c0Menu *menu) {
  if (menu->i64 != 0) {
    i32 n = 0;
    for (i32 i = 0; i < LEVELCOUNT; i++) {
      if (*(i8 *)((u8 *)&LDataList[i] + 0xab) == -1) {
        if (n == menu->index) {
          ((LoadLevelFn0060f2c0)FUN_0060f100)(&LDataList[i], -1, -1, 1);
          return;
        }
        n++;
      }
    }
  } else if (menu->i68 != 0) {
    BackupMenu();
  }
}

struct Unk0060f330Menu {
  u8 pad0[0xa];
  i16 s0a; // 0x0a
  u8 padc[2];
  i16 s0e; // 0x0e
  u8 pad10[2];
  i16 s12; // 0x12
  u8 pad14[0x90 - 0x14];
  f32 f90; // 0x90
  f32 draw_x;
  f32 f98; // 0x98
  u8 pad9c[0xa4 - 0x9c];
  f32 fa4; // 0xa4
};
// GLOBAL: LEGOBATMAN 0x0099e3cc
extern f32 MENUDY;
// GLOBAL: LEGOBATMAN 0x0099e3e0
extern f32 dme_sy;

// FUNCTION: LEGOBATMAN 0x0060f330
void FUN_0060f330(Unk0060f330Menu *menu) {
  char buf[0x100];
  menu->f90 = g_unk009630d0;
  menu->fa4 = (f32)(menu->s12 - menu->s0e) * MENUDY * menu->f90 * 0.5;
  menu->f98 = (f32)(-menu->s0a) * MENUDY * menu->f90;
  for (i32 i = 0; i < LEVELCOUNT; i++) {
    if (*(i8 *)((u8 *)&LDataList[i] + 0xab) == -1) {
      dme_sy = menu->f90;
      NuStrCpy(buf, LDataList[i].name);
      GameDrawMenuEntry((struct menu_s *)menu, buf);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0060f420
static i32 FUN_0060f420(i32 id, f32 t, i32 idx) {
  switch (((u8 *)g_unk00aca880)[idx]) {
  case 1: {
    f32 ft = FRAMETIME;
    LevTime[0] = LevTime[0] + ft;
    if (LevTime[0] >= t) {
      goto done;
    }
    return 0;
  }
  case 0:
    if (FUN_005dfbd0(id) != 0) {
      if (t <= 0.0f) {
      done:
        ((u8 *)g_unk00aca880)[idx] = 2;
        return 1;
      }
      ((u8 *)g_unk00aca880)[idx] = 1;
    }
    break;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0060f490
void FUN_0060f490(i32 id, i32 idx, f32 t) {
  if (FUN_0060f420(id, t, idx)) {
    CompleteLevel(WORLD);
  }
}

// FUNCTION: LEGOBATMAN 0x0060f4c0
void FUN_0060f4c0(i32 id, i32 idx, f32 t, i32 level) {
  if (FUN_0060f420(id, t, idx)) {
    NewLData = &LDataList[level];
    if (g_unk00ab39d0.current != -1) {
      g_unk00ab39e0 = 1;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0060f510
i32 FUN_0060f510(i32 id, i32 idx, f32 t, char *name) {
  if (FUN_0060f420(id, t, idx)) {
    ((void *(*)(void *, void *, char *, i32))NewCutScene)(
        NULL, WORLD->cutscene_sys, name, 1);
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0060f560
char *FUN_0060f560(Unk60f560Obj *obj) {
  char *r = Unk60f560Find(obj);
  if (r)
    return r;
  char *o = obj->f12c;
  u16 i = *(u16 *)(o + 0x60);
  if (i == 0xffff || ((u16 *)g_unk00a9581c && i == *(u16 *)g_unk00a9581c) ||
      TTab[(i16)i] == 0) {
    if (obj->f130) {
      u16 j = *(u16 *)(obj->f130 + 0x78);
      if (j != 0xffff &&
          (!(u16 *)g_unk00a9581c || j != *(u16 *)g_unk00a9581c) &&
          TTab[(i16)j] != 0)
        return TTab[(i16)j];
    }
    return o + 0x40;
  }
  return TTab[(i16)i];
}

// FUNCTION: LEGOBATMAN 0x0060f640
void FUN_0060f640(void) {
  GetMenuID();
  if (g_unk00aca890 > 0.0f) {
    if ((*(u8 *)(((Unk60f560Obj *)WORLD)->f12c + 0x64) & 0xe0) == 0 &&
        ((Unk60f560Obj *)WORLD)->f12c != ((char *)TITLES_LDATA) &&
        ((Unk60f560Obj *)WORLD)->f12c != (char *)CREDITS_LDATA) {
      char *text = FUN_0060f560((Unk60f560Obj *)WORLD);
      if (text != 0) {
        f32 s = NuSinApprox((i32)(g_unk00aca890 * 16384.0));
        if (FadeSys.fade > 0.0f) {
          s = (f32)((1.0 - (FadeSys.fade - 0.0)) * s);
        }
        u8 alpha = (u8)(s * 64.0);
        SmartTextEx(text, 0.0f, g_unk00963450, 1.0f,
                    g_unk00963454 * g_unk00963458, g_unk00963454, g_unk00963454,
                    0, 0xff, 0xff, 0xff, g_unk0096345c, 1, 0, 0, alpha);
      }
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00aca950
extern LEVELDATA_s *Chapter1IntroALevel;
extern LEVELDATA *g_unk00aca8ac;
// GLOBAL: LEGOBATMAN 0x00aca954
extern LEVELDATA_s *GothamStreetsIntroLevel;

extern i32 g_unk009686d4;
struct Trailer004b01d0 {
  char *name;
  i16 *text_id;
};
// GLOBAL: LEGOBATMAN 0x00936e80
extern Trailer004b01d0 g_unk00936e80[];
void FUN_006748a0(const char *name, char *bik, char *sub);
i32 NuFileExists(char *name);

// GLOBAL: LEGOBATMAN 0x00aca910
extern char g_unk00aca910[64];

// FUNCTION: LEGOBATMAN 0x0060f790
i32 FUN_0060f790(void) {
  if (g_unk00aca910[0] == '\0') {
    return -1;
  }
  for (i32 i = 0; i < LEVELCOUNT; i++) {
    if (NuStrICmp(LDataList[i].name, g_unk00aca910) == 0) {
      return i;
    }
  }
  for (i32 j = 0; j < LEVELCOUNT; j++) {
    if (NuStrIStr(LDataList[j].name, g_unk00aca910) != NULL) {
      return j;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x0060f830
void FUN_0060f830() {
  char buf[128];
  i32 v = (i32)Chapter1IntroALevel;
  if (v == 0) {
    v = (i32)BatcaveLevelE;
  }
  NewLData = g_unk00aca8ac;
  if (v != 0 && g_unk00936e80[2].name != 0) {
    FUN_006748a0(g_unk00936e80[2].name, buf, 0);
    if (NuFileExists(buf) != 0) {
      NewLData = (LEVELDATA *)v;
      g_unk009686d4 = 2;
      (*(i32 *)&PrevLevelData) = (i32)GothamStreetsIntroLevel;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0060f8c0
void Unk_0060f8c0(void) {}

// FUNCTION: LEGOBATMAN 0x0060f8d0
void Unk_0060f8d0(char *unused) {}
