// gameapi/unk_00648950.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gameapi_types.h"
#include <string.h>

struct EDATA_s;

// GLOBAL: LEGOBATMAN 0x00ad1180
i32 EpBuildUpTotal = 0;
// GLOBAL: LEGOBATMAN 0x00ad1184
i32 EpStoryBuildUpTotal = 0;
// GLOBAL: LEGOBATMAN 0x00ad1188
i32 EpMiniKitTotal = 0;
// GLOBAL: LEGOBATMAN 0x00ad118c
i32 EpBuildUpCount = 0;
// GLOBAL: LEGOBATMAN 0x00ad1190
i32 EpCompleteTotal = 0;
// GLOBAL: LEGOBATMAN 0x00ad1194
i32 EpGoldBrickCount = 0;
// GLOBAL: LEGOBATMAN 0x00ad1198
i32 EpGoldBrickTotal = 0;
// GLOBAL: LEGOBATMAN 0x00ad119c
i32 EpMiniKitCount = 0;
// GLOBAL: LEGOBATMAN 0x00ad11a0
i32 EpStoryBuildUpCount = 0;
// GLOBAL: LEGOBATMAN 0x00ad11a4
i32 EpRedBrickCount = 0;
// GLOBAL: LEGOBATMAN 0x00ad11a8
i32 EpFreePlayBuildUpCount = 0;
// GLOBAL: LEGOBATMAN 0x00ad11ac
i32 EpFreePlayBuildUpTotal = 0;
// GLOBAL: LEGOBATMAN 0x00ad11b0
i32 EpRedBrickTotal = 0;
// GLOBAL: LEGOBATMAN 0x00ad11b4
i32 EpCharKitCount = 0;
// GLOBAL: LEGOBATMAN 0x00ad11b8
i32 EpCharKitTotal = 0;
// GLOBAL: LEGOBATMAN 0x00ad11bc
i32 EpCompleteCount = 0;
// GLOBAL: LEGOBATMAN 0x00ad11c0
EDATA_s *EDataList = 0;
// GLOBAL: LEGOBATMAN 0x00ad11c4
i32 EPISODECOUNT = 0;
// GLOBAL: LEGOBATMAN 0x00ad11c8
struct EPISODESAVE_s *EpisodeSave = 0;
// GLOBAL: LEGOBATMAN 0x00ad11cc
static i32 g_unk00ad11cc = 0; // episode picked in the goto menu
// GLOBAL: LEGOBATMAN 0x00ad11d0
static i32 g_unk00ad11d0 = 0; // area picked in the goto menu

// FUNCTION: LEGOBATMAN 0x00648950
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00648950(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct EpNufpar {
  char pad0[0x910];
  char *word;
};
struct EpArea {
  char pad0[0x7c];
  u32 flags;
};
struct EpisodeRec {
  i16 name_id;
  i16 text_id;
  i16 area_ids[10];
  u8 area_count;
  u8 regular_areas;
  u8 index;
  u8 flags;
  EpArea *intro_area;
};
extern "C++" {
struct nufpar_s;
nufpar_s *NuFParCreate(char *filename);
struct nufpar_s;
i32 NuFParGetLine(nufpar_s *parser);
i32 NuFParGetWord(nufpar_s *parser);
i32 NuFParGetInt(nufpar_s *parser);
void NuFParDestroy(nufpar_s *parser);
struct AREADATA_s;
AREADATA_s *Area_FindByName(char *name, i32 *indexDest);
}
// Stand-in for the empty report function at 0x00648940 (arcade_unk.cpp): the
// callers keep ecx across it, so it is visible and variadic here.
static void Unk_00648940(...) {}

// FUNCTION: LEGOBATMAN 0x00648970
EpisodeRec *Episodes_ConfigureList(char *path, VARIPTR *buffer,
                                   VARIPTR *buffer_end, i32 max_count,
                                   i32 *count_out) {
  EpNufpar *parser = (EpNufpar *)NuFParCreate(path);
  EpisodeRec *episode_base;
  EpisodeRec *episode;
  i32 episode_count;
  i32 in_episode;

  if (parser == 0) {
    Unk_00648940(path);
    if (count_out != 0) {
      *count_out = 0;
    }
    return 0;
  }

  buffer->addr = (buffer->addr + 3) & ~3u;
  episode_base = (EpisodeRec *)buffer->void_ptr;
  episode = episode_base;
  episode_count = 0;
  in_episode = 0;

  while (NuFParGetLine((nufpar_s *)parser) != 0) {
    NuFParGetWord((nufpar_s *)parser);
    if (parser->word[0] == '\0') {
      continue;
    }

    if (in_episode) {
      if (NuStrICmp(parser->word, "episode_end") == 0) {
        in_episode = 0;
        if (episode->area_count > 0) {
          episode_count++;
          episode++;
        }
      } else if (NuStrICmp(parser->word, "area") == 0) {
        if (episode->area_count < 10 &&
            NuFParGetWord((nufpar_s *)parser) != 0) {
          EpArea *area;
          i32 area_index;
          i32 i;
          i32 j;
          i32 found;

          area = (EpArea *)Area_FindByName(parser->word, &area_index);
          if (area_index != -1) {
            for (i = 0; i < episode->area_count; i++) {
              if (episode->area_ids[i] == area_index) {
                break;
              }
            }

            if (i == episode->area_count) {
              found = 0;
              for (i = 0; found == 0 && i < episode_count; i++) {
                for (j = 0; found == 0 && j < episode_base[i].area_count; j++) {
                  if (episode_base[i].area_ids[j] == area_index) {
                    found = 1;
                    break;
                  }
                }
              }

              if (found == 0) {
                episode->area_ids[episode->area_count] = (i16)area_index;
                episode->area_count++;
                if ((area->flags & 6) == 0) {
                  episode->regular_areas++;
                }
              }
            }
          }
        }
      } else if (NuStrICmp(parser->word, "name_id") == 0) {
        episode->name_id = (i16)NuFParGetInt((nufpar_s *)parser);
      } else if (NuStrICmp(parser->word, "text_id") == 0) {
        episode->text_id = (i16)NuFParGetInt((nufpar_s *)parser);
      } else if (NuStrICmp(parser->word, "hero_episode") == 0 ||
                 NuStrICmp(parser->word, "hero") == 0) {
        episode->flags |= 1;
      } else if (NuStrICmp(parser->word, "villain_episode") == 0 ||
                 NuStrICmp(parser->word, "villain") == 0) {
        episode->flags |= 2;
      } else if (NuStrICmp(parser->word, "intro_area") == 0) {
        if (NuFParGetWord((nufpar_s *)parser) != 0) {
          episode->intro_area = (EpArea *)Area_FindByName(parser->word, 0);
        }
      }
    } else if (NuStrICmp(parser->word, "episode_start") == 0 &&
               episode_count < max_count) {
      in_episode = 1;
      memset(episode, 0, 0x1c);
      episode->area_count = 0;
      episode->regular_areas = 0;
      episode->name_id = -1;
      episode->text_id = -1;
      episode->index = (u8)episode_count;
      episode->flags = 0;
      episode->intro_area = 0;
    }
  }

  NuFParDestroy((nufpar_s *)parser);
  if (episode_count > 0) {
    buffer->void_ptr = episode;
    if (count_out != 0) {
      *count_out = episode_count;
    }
    return episode_base;
  }
  Unk_00648940(path);
  return 0;
}

struct Unk00648d80Area {
  char pad0[0x40];
  char name[0x20];
  i16 levels[14];
  u32 flags;
  char pad80[4];
  u8 index;
  u8 level_count;
  char pad86[0x8c - 0x86];
  u16 time_trial_time;
  char pad8e[0xbc - 0x8e];
};
struct Unk00648d80Obj {
  char pad0[4];
  i16 ids[10];
  u8 count;
};
extern AREADATA_s *ADataList;

struct EpLevelEntry {
  i16 name_id;
  i16 text_id;
  i16 levels[10];
  u8 level_count;
  char pad19[0x1b - 0x19];
  u8 flags;
  char pad1c[0x20 - 0x1c];
};

// FUNCTION: LEGOBATMAN 0x00648d00
i32 FindEpisodeOfLevel(i32 level, i32 *level_index_out) {
  for (i32 i = 0; i < EPISODECOUNT; i++) {
    EpLevelEntry *e = &((EpLevelEntry *)EDataList)[i];
    for (i32 j = 0; j < e->level_count; j++) {
      if (e->levels[j] == level) {
        if (level_index_out != 0) {
          *level_index_out = j;
        }
        return i;
      }
    }
  }
  if (level_index_out != 0) {
    *level_index_out = -1;
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x00648d80
i32 FUN_00648d80(Unk00648d80Obj *o, u32 mask, u32 value) {
  i32 i;
  for (i = 0; i < o->count; i++) {
    Unk00648d80Area *a = &((Unk00648d80Area *)ADataList)[o->ids[i]];
    if ((a->flags & mask) == value) {
      return a->index;
    }
  }
  return -1;
}

struct AreaSaveEntry00648de0 {
  u8 story_complete;
  u8 freeplay_complete;
  u8 complete;
  char done;
  u8 pad4;
  u8 minikit_count;
  u8 minikit_complete;
  u8 red_brick_complete : 1;
  u8 challenge_complete : 1;
  f32 time_trial_time;
};
struct AREASAVE_s;
extern AREASAVE_s *Game_AreaSave;

struct AreaList00648de0 {
  char pad0[4];
  short idx[10];
  char pad1[1];
  u8 count;
};

// FUNCTION: LEGOBATMAN 0x00648de0
int Episode_CountOpenAreas(AreaList00648de0 *list, int *num_done) {
  int n = 0;
  if (list && ((AreaSaveEntry00648de0 *)Game_AreaSave)) {
    int i;
    for (i = 0; i < list->count; i++) {
      if (((AreaSaveEntry00648de0 *)Game_AreaSave)[list->idx[i]].done) {
        n++;
      }
    }
    if (num_done) {
      *num_done = n;
    }
    return n == list->count;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00648e40
i32 FUN_00648e40(u8 mask, i32 *total) {
  i32 done = 0;
  i32 dummy;
  if (total == 0) {
    total = &dummy;
  }
  *total = 0;
  for (i32 i = 0; i < EPISODECOUNT; i++) {
    if (mask == 0 ||
        (*((u8 *)(EpLevelEntry *)EDataList + i * 0x20 + 0x1b) & mask) == mask) {
      (*total)++;
      AreaList00648de0 *l = (AreaList00648de0 *)&((EpLevelEntry *)EDataList)[i];
      i32 n = 0;
      if (l && ((AreaSaveEntry00648de0 *)Game_AreaSave)) {
        i32 j;
        for (j = 0; j < l->count; j++) {
          if (((AreaSaveEntry00648de0 *)Game_AreaSave)[l->idx[j]].done) {
            n++;
          }
        }
        if (n == l->count) {
          done++;
        }
      }
    }
  }
  return done;
}

// FUNCTION: LEGOBATMAN 0x00648f00
i32 FUN_00648f00(i32 level) {
  for (i32 episode = 0; episode < EPISODECOUNT; ++episode) {
    for (i32 i = 0; i < ((EpLevelEntry *)EDataList)[episode].level_count; ++i) {
      if (((EpLevelEntry *)EDataList)[episode].levels[i] == level) {
        return episode;
      }
    }
  }
  return -1;
}

struct EpSaveEntry00648f60 {
  char pad0[8];
  u8 superstory_complete;
  char pad9[3];
};
// GLOBAL: LEGOBATMAN 0x00ab090c
extern i32 g_unk00ab090c; // both true hero bricks count
// GLOBAL: LEGOBATMAN 0x00ab0910
extern i32 g_unk00ab0910; // gold brick for story
// GLOBAL: LEGOBATMAN 0x00ab0914
extern i32 g_unk00ab0914; // gold brick for minikit
// GLOBAL: LEGOBATMAN 0x00ab0918
extern i32 g_unk00ab0918; // gold brick for true hero
// GLOBAL: LEGOBATMAN 0x00ab091c
extern i32 EpisodeGoldBrickForSuperBonus;
// GLOBAL: LEGOBATMAN 0x00ab0920
extern i32 EpisodeGoldBrickForSuperStory;
// GLOBAL: LEGOBATMAN 0x00ab0924
extern i32 g_unk00ab0924; // gold brick for challenge
// GLOBAL: LEGOBATMAN 0x00ab0928
extern i32 g_unk00ab0928; // gold brick for time trial

// FUNCTION: LEGOBATMAN 0x00648f60
i32 Episode_CountOpenAreas(i32 episode_index, i32 area_index) {
  AreaSaveEntry00648de0 *saves = (AreaSaveEntry00648de0 *)Game_AreaSave;
  i32 open = 0;
  EpCompleteCount = EpCompleteTotal = 0;
  EpMiniKitCount = EpMiniKitTotal = 0;
  EpCharKitCount = EpCharKitTotal = 0;
  EpBuildUpCount = EpBuildUpTotal = 0;
  EpStoryBuildUpCount = EpStoryBuildUpTotal = 0;
  EpFreePlayBuildUpCount = EpFreePlayBuildUpTotal = 0;
  EpRedBrickCount = EpRedBrickTotal = 0;
  EpGoldBrickCount = EpGoldBrickTotal = 0;
  if (episode_index < 0 || episode_index >= EPISODECOUNT) {
    return 0;
  }
  if (EpisodeGoldBrickForSuperStory != 0) {
    EpGoldBrickTotal = 1;
    if ((EpSaveEntry00648f60 *)EpisodeSave != 0 &&
        ((EpSaveEntry00648f60 *)EpisodeSave)[episode_index]
                .superstory_complete != 0) {
      EpGoldBrickCount = 1;
    }
  }
  for (i32 i = 0; i < ((EpLevelEntry *)EDataList)[episode_index].level_count;
       ++i) {
    i32 id = ((EpLevelEntry *)EDataList)[episode_index].levels[i];
    if (area_index != -1 && id != area_index) {
      continue;
    }
    if ((((Unk00648d80Area *)ADataList)[id].flags & 0x62) != 0) {
      continue;
    }
    if ((((Unk00648d80Area *)ADataList)[id].flags & 0x100) != 0) {
      if (EpisodeGoldBrickForSuperBonus != 0) {
        ++EpGoldBrickTotal;
        if (saves[i].done != 0) {
          ++EpGoldBrickCount;
        }
      }
      continue;
    }
    if ((((Unk00648d80Area *)ADataList)[id].flags & 4) != 0) {
      if (g_unk00ab0928 != 0) {
        ++EpGoldBrickTotal;
        if (saves[id].time_trial_time <
            (f32)((Unk00648d80Area *)ADataList)[id].time_trial_time) {
          ++EpGoldBrickCount;
        }
      }
      continue;
    }
    AreaSaveEntry00648de0 *save = &saves[id];
    ++EpCompleteTotal;
    EpMiniKitTotal += 10;
    if (save->complete != 0) {
      ++open;
    }
    if (g_unk00ab0910 != 0) {
      ++EpGoldBrickTotal;
    }
    if (save->done != 0) {
      ++EpCompleteCount;
      if (g_unk00ab0910 != 0) {
        ++EpGoldBrickCount;
      }
    }
    if ((((Unk00648d80Area *)ADataList)[id].flags & 0x10) == 0) {
      continue;
    }
    if (g_unk00ab0914 != 0) {
      ++EpGoldBrickTotal;
      if (save->minikit_complete != 0) {
        ++EpGoldBrickCount;
      }
    }
    EpMiniKitCount += save->minikit_count;
    if (g_unk00ab090c != 0) {
      EpBuildUpTotal += 2;
      if (g_unk00ab0918 != 0) {
        EpGoldBrickTotal += 2;
      }
      if (save->story_complete != 0) {
        ++EpBuildUpCount;
        ++EpStoryBuildUpCount;
        if (g_unk00ab0918 != 0) {
          ++EpGoldBrickCount;
        }
      }
      if (save->freeplay_complete != 0) {
        ++EpStoryBuildUpCount;
        ++EpBuildUpCount;
        if (g_unk00ab0918 != 0) {
          ++EpGoldBrickCount;
        }
      }
    } else {
      ++EpBuildUpTotal;
      if (g_unk00ab0918 != 0) {
        ++EpGoldBrickTotal;
      }
      if (save->story_complete != 0 || save->freeplay_complete != 0) {
        ++EpBuildUpCount;
        if (g_unk00ab0918 != 0) {
          ++EpGoldBrickCount;
        }
      }
    }
    ++EpRedBrickTotal;
    if (save->red_brick_complete) {
      ++EpRedBrickCount;
    }
    ++EpCharKitTotal;
    if (g_unk00ab0924 != 0) {
      ++EpGoldBrickTotal;
    }
    if (save->challenge_complete) {
      ++EpCharKitCount;
      if (g_unk00ab0924 != 0) {
        ++EpGoldBrickCount;
      }
    }
  }
  return open;
}

struct MENU_s;
void GameDrawMenuEntry(struct menu_s *menu_, char *text);

struct MENU_s {
  char pad0[0xa];
  i16 selected_row; // 0x0a
  char pad0c[2];
  i16 first_row; // 0x0e
  char pad10[2];
  i16 last_row; // 0x12
  char pad14[0x64 - 0x14];
  i32 confirm; // 0x64
  i32 cancel;  // 0x68
};

struct Unk00649250World {
  char pad0[0x120];
  i32 level; // 0x120
  i32 area;  // 0x124
};
// GLOBAL: LEGOBATMAN 0x00960894
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;

typedef struct MISSIONSYS_s MISSIONSYS;
struct MISSIONDATA;
struct MISSIONDATA_s;
MISSIONDATA_s *Mission_Active(MISSIONSYS *ms);
void Mission_Clear(MISSIONSYS *ms);
// GLOBAL: LEGOBATMAN 0x00acd7f8
extern MISSIONSYS *MissionSys;
// GLOBAL: LEGOBATMAN 0x009629c4
extern i32 g_unk009629c4;
// GLOBAL: LEGOBATMAN 0x00ab084c
extern i32 ChallengeMode;
// GLOBAL: LEGOBATMAN 0x009630ac
extern i32 g_unk009630ac;
// GLOBAL: LEGOBATMAN 0x009630b0
extern i32 g_unk009630b0;

struct MENU;
struct menu_s;
menu_s *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused);
void BackupMenu(void);

struct Unk006496c0Level {
  char pad0[0x40];
  char name[0xd8 - 0x40];
  i8 sd8;
  char padd9[0x150 - 0xd9];
};
// GLOBAL: LEGOBATMAN 0x00aca894
struct LEVELDATA_s;
extern LEVELDATA_s *LDataList;

typedef struct LEVELDATA_s LEVELDATA;
void FUN_0060f100(LEVELDATA *cur, i32 b, i32 c, i32 d);

// GLOBAL: LEGOBATMAN 0x00a957f8
extern char **TTab;
// GLOBAL: LEGOBATMAN 0x00a9581c
extern i16 *g_unk00a9581c;

// FUNCTION: LEGOBATMAN 0x00649250
void Unk_00649250(MENU_s *menu) {
  if (menu->confirm != 0) {
    if (Mission_Active((MISSIONSYS *)MissionSys) != 0) {
      g_unk009629c4 = -1;
      Mission_Clear((MISSIONSYS *)MissionSys);
    }
    g_unk00ad11cc = menu->selected_row - menu->first_row;
    i32 level_index;
    if (FindEpisodeOfLevel(((Unk00649250World *)WORLD)->area, &level_index) !=
        g_unk00ad11cc) {
      level_index = -1;
    }
    NewMenuBatte(g_unk009630ac, level_index, -1);
  } else if (menu->cancel != 0) {
    BackupMenu();
  }
}

// FUNCTION: LEGOBATMAN 0x006492f0
void MenuDrawGotoEpisode(MENU_s *menu) {
  char text[0x100];
  for (i32 i = 0; i < EPISODECOUNT; i++) {
    if (((EpLevelEntry *)EDataList)[i].text_id != -1 &&
        (g_unk00a9581c == NULL ||
         ((EpLevelEntry *)EDataList)[i].text_id != *g_unk00a9581c) &&
        TTab[((EpLevelEntry *)EDataList)[i].text_id] != NULL) {
      NuSPrintf(text, "%i. %s", i + 1,
                TTab[((EpLevelEntry *)EDataList)[i].text_id]);
    } else if (((EpLevelEntry *)EDataList)[i].name_id != -1 &&
               (g_unk00a9581c == NULL ||
                ((EpLevelEntry *)EDataList)[i].name_id != *g_unk00a9581c) &&
               TTab[((EpLevelEntry *)EDataList)[i].name_id] != NULL) {
      NuSPrintf(text, "%i. %s", i + 1,
                TTab[((EpLevelEntry *)EDataList)[i].name_id]);
    } else {
      NuSPrintf(text, "Episode %i", i + 1);
    }
    if (((EpLevelEntry *)EDataList)[i].flags & 1) {
      NuStrCat(text, " ~2(Hero)");
    } else if (((EpLevelEntry *)EDataList)[i].flags & 2) {
      NuStrCat(text, " ~1(Villain)");
    }
    GameDrawMenuEntry((menu_s *)menu, text);
  }
}

// FUNCTION: LEGOBATMAN 0x00649410
void MenuUpdateGotoEpisodeArea(MENU_s *menu) {
  if (menu->confirm != 0) {
    i32 count = ((EpLevelEntry *)EDataList)[g_unk00ad11cc].level_count;
    i32 row = menu->selected_row - menu->first_row;
    menu->last_row = (i16)(menu->first_row + count - 1);
    if (row > count - 1) {
      row = count - 1;
    } else if (row < 0) {
      row = 0;
    }
    if (Mission_Active((MISSIONSYS *)MissionSys) != 0) {
      g_unk009629c4 = -1;
      Mission_Clear((MISSIONSYS *)MissionSys);
    }
    g_unk00ad11d0 = ((EpLevelEntry *)EDataList)[g_unk00ad11cc].levels[row];
    i32 y;
    if (g_unk00ad11d0 == ((Unk00649250World *)WORLD)->area) {
      y = ((Unk006496c0Level *)LDataList)[((Unk00649250World *)WORLD)->level]
              .sd8;
    } else {
      y = -1;
    }
    NewMenuBatte(g_unk009630b0, y, -1);
  } else if (menu->cancel != 0) {
    BackupMenu();
  }
}

// FUNCTION: LEGOBATMAN 0x00649500
void MenuDrawGotoEpisodeArea(MENU_s *menu) {
  char text[0x80];
  for (i32 i = 0; i < ((EpLevelEntry *)EDataList)[g_unk00ad11cc].level_count;
       i++) {
    Unk00648d80Area *area =
        &((Unk00648d80Area *)
              ADataList)[((EpLevelEntry *)EDataList)[g_unk00ad11cc].levels[i]];
    NuSPrintf(text, "%i. %s", i + 1, area->name);
    if (area->flags & 0x4000) {
      NuStrCat(text, " ~2(Hero)");
    } else if (area->flags & 0x8000) {
      NuStrCat(text, " ~1(Villain)");
    }
    GameDrawMenuEntry((menu_s *)menu, text);
  }
}

// FUNCTION: LEGOBATMAN 0x006495f0
void Unk_006495f0(MENU_s *menu) {
  if (menu->confirm != 0) {
    i32 count = ((Unk00648d80Area *)ADataList)[g_unk00ad11d0].level_count;
    i32 row = menu->selected_row - menu->first_row;
    menu->last_row = (i16)(menu->first_row + count - 1);
    if (row > count - 1) {
      row = count - 1;
    } else if (row < 0) {
      row = 0;
    }
    if (Mission_Active((MISSIONSYS *)MissionSys) != 0) {
      g_unk009629c4 = -1;
      Mission_Clear((MISSIONSYS *)MissionSys);
    }
    ChallengeMode = 0;
    FUN_0060f100(
        (LEVELDATA *)&((Unk006496c0Level *)LDataList)
            [((Unk00648d80Area *)ADataList)[g_unk00ad11d0].levels[row]],
        -1, -1, 1);
  } else if (menu->cancel != 0) {
    BackupMenu();
  }
}

// FUNCTION: LEGOBATMAN 0x006496c0
void Unk_006496c0(MENU_s *menu) {
  char text[0x80];
  for (i32 i = 0; i < ((Unk00648d80Area *)ADataList)[g_unk00ad11d0].level_count;
       i++) {
    NuStrCpy(
        text,
        ((Unk006496c0Level *)
             LDataList)[((Unk00648d80Area *)ADataList)[g_unk00ad11d0].levels[i]]
            .name);
    GameDrawMenuEntry((menu_s *)menu, text);
  }
}

// FUNCTION: LEGOBATMAN 0x00649770
void Unk_00649770(void) {}
