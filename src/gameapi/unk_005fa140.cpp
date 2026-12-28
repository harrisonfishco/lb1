// gameapi/unk_005fa140.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../batman/leveldata_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "area_unk.h"
#include "bolt_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "timer_unk.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// GLOBAL: LEGOBATMAN 0x009629c4
i32 g_unk009629c4 = -1;

// GLOBAL: LEGOBATMAN 0x009629c8
i16 g_unk009629c8 = 300;
// GLOBAL: LEGOBATMAN 0x009629cc
i16 g_unk009629cc = 600;
// GLOBAL: LEGOBATMAN 0x00aca270
i32 Area_PlayerModelCount = 0;
// GLOBAL: LEGOBATMAN 0x00aca274
i16 Area_PlayerIDList[10] = {0};
// GLOBAL: LEGOBATMAN 0x00aca288
APICHARACTERMODELLIST_s Area_StoryModelList[49] = {0};
// GLOBAL: LEGOBATMAN 0x00aca350
APICHARACTERMODELLIST_s Area_FreePlayModelList[49] = {0};
// GLOBAL: LEGOBATMAN 0x00aca414
i32 Area_FreePlayModelCount = 0;
// GLOBAL: LEGOBATMAN 0x00aca45c
APICHARACTERMODELLIST_s Area_PlayerModelList[9] = {0};
// GLOBAL: LEGOBATMAN 0x00aca480
i32 LevelLoadCount = 0;
// GLOBAL: LEGOBATMAN 0x00aca484
i32 Area_MissionModelCount = 0;
// GLOBAL: LEGOBATMAN 0x00aca488
i32 Area_StoryModelCount = 0;
// GLOBAL: LEGOBATMAN 0x00aca490
APICHARACTERMODELLIST_s Area_MissionModelList[49] = {0};
// GLOBAL: LEGOBATMAN 0x00aca554
AREADATA_s *ADataList = 0;
// GLOBAL: LEGOBATMAN 0x00aca560
i32 AREACOUNT = 0;
// GLOBAL: LEGOBATMAN 0x00aca594
AREASAVE_s *Game_AreaSave = 0;
// GLOBAL: LEGOBATMAN 0x00aca598
i32 g_unk00aca598 = 0;
// GLOBAL: LEGOBATMAN 0x00aca59c
i32 g_unk00aca59c = 0;
// GLOBAL: LEGOBATMAN 0x00aca5a0
struct apicharactermodellist_s *CurrentCList = 0;
// GLOBAL: LEGOBATMAN 0x00aca5a4
struct apicharactermodellist_s *CurrentStoryCList = 0;
// GLOBAL: LEGOBATMAN 0x00aca5a8
i16 *g_AreaIdList_aca5a8 = 0;
// GLOBAL: LEGOBATMAN 0x00aca5ac
i32 g_AreaIdCount_aca5ac = 0;

// FUNCTION: LEGOBATMAN 0x005fa140
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

typedef struct AREAX {
  char dir[0x40];
  char file[0x20];
  i16 levels[12];
  i16 name_id;
  u8 minikits_required;
  u8 pad7b;
  u32 flags;
  f32 mass;
  u8 index;
  u8 level_count;
  i8 cheat;
  u8 pad87;
  u32 pad88;
  u16 trial_time;
  u8 pad8e[2];
  i16 pad90;
  i16 minikit_id;
  i16 boss_id;
  u8 pad96[2];
  u32 pad98;
  u32 pad9c;
  i16 text_id;
  u8 padA2;
  u8 padA3;
  u32 padA4;
  u32 padA8;
  u32 padAC;
  u8 padB0[4];
  u32 coin_total;
  f32 icon_scale;
} AREAX;

NUFPAR *NuFParCreate(char *filename);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);
f32 NuFParGetFloat(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
i32 NuAToI(const char *s);
i32 CharIDFromName(char *name);
struct LEVELDATA_s;
LEVELDATA_s *Level_FindByName(char *name, i32 *idx_out);
i32 Cheat_FindByName(char *name);
void Cheat_SetArea(i32 cheat, i32 area_id);
void Unk_005fa130(char *path);

struct AREADATA_s;
i32 InStory(void);

// FUNCTION: LEGOBATMAN 0x005fa160
i32 FUN_005fa160(i32 area) {
  if (area > -1) {
    if (g_unk00aca598 != 0 && !InStory()) {
      return 0;
    }
    if (g_unk00aca59c != 0 && (((AREAX *)ADataList)[area].flags & 0x40)) {
      return 0;
    }
    if (((AREAX *)ADataList)[area].flags & 0x400000) {
      return 0;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005fa1c0
AREAX *Areas_ConfigureList(char *path, variptr_u *buffer, variptr_u *buffer_end,
                           i32 max_count, i32 *count_out) {
  NUFPAR *parser;
  i32 index;
  i32 area_count;
  i32 in_area;
  AREAX *area_base;
  AREAX *area;

  parser = NuFParCreate(path);
  if (parser == 0) {
    Unk_005fa130(path);
    if (count_out != 0) {
      *count_out = 0;
    }
    return 0;
  }

  area_base = (AREAX *)((*(u32 *)buffer + 3) & ~3u);
  *(AREAX **)buffer = area_base;
  area = area_base;
  area_count = 0;
  in_area = 0;

  while (NuFParGetLine(parser) != 0) {
    NuFParGetWord(parser);
    if (parser->word_buf[0] == '\0') {
      continue;
    }

    if (in_area != 0) {
      if (NuStrICmp(parser->word_buf, "area_end") == 0) {
        in_area = 0;
        if (area->dir[0] != '\0' && area->file[0] != '\0' &&
            area->level_count > 0 && (area->flags & 0x20) == 0) {
          ++area_count;
          ++area;
        }
      } else if (NuStrICmp(parser->word_buf, "psp_only") == 0) {
      } else if (NuStrICmp(parser->word_buf, "dir") == 0) {
        if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 0x40) {
          NuStrCpy(area->dir, parser->word_buf);
        }
      } else if (NuStrICmp(parser->word_buf, "file") == 0) {
        if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 0x20) {
          NuStrCpy(area->file, parser->word_buf);
        }
      } else if (NuStrICmp(parser->word_buf, "level") == 0) {
        if (area->level_count >= 12 || NuFParGetWord(parser) == 0) {
          continue;
        }
        Level_FindByName(parser->word_buf, &index);
        if (index != -1) {
          i32 slot;

          for (slot = 0; slot < area->level_count; ++slot) {
            if (area->levels[slot] == index) {
              break;
            }
          }
          if (slot == area->level_count) {
            area->levels[area->level_count] = (i16)index;
            ++area->level_count;
          }
        }
      } else if (NuStrICmp(parser->word_buf, "single_buffer") == 0) {
        area->flags |= 8;
      } else if (NuStrICmp(parser->word_buf, "minikit") == 0) {
        area->flags |= 0x10;
        if (NuFParGetWord(parser) != 0) {
          area->minikit_id = (i16)CharIDFromName(parser->word_buf);
        }
      } else if (NuStrICmp(parser->word_buf, "boss") == 0) {
        if (NuFParGetWord(parser) != 0) {
          area->boss_id = (i16)CharIDFromName(parser->word_buf);
        }
      } else if (NuStrICmp(parser->word_buf, "test_area") == 0) {
        area->flags |= 0x20;
      } else if (NuStrICmp(parser->word_buf, "hub_area") == 0) {
        area->flags |= 0x40;
      } else if (NuStrICmp(parser->word_buf, "override_things_scene") == 0) {
        area->flags |= 0x400;
      } else if (NuStrICmp(parser->word_buf, "vehicle_area") == 0 ||
                 NuStrICmp(parser->word_buf, "driving_vehicle_area") == 0) {
        area->flags = (area->flags & 0xffe7ffff) | 1;
      } else if (NuStrICmp(parser->word_buf, "flying_vehicle_area") == 0) {
        area->flags = (area->flags & 0xffefffff) | 0x80001;
      } else if (NuStrICmp(parser->word_buf, "floating_vehicle_area") == 0) {
        area->flags = (area->flags & 0xfff7ffff) | 0x100001;
      } else if (NuStrICmp(parser->word_buf, "ending_area") == 0) {
        area->flags |= 2;
      } else if (NuStrICmp(parser->word_buf, "bonus_area") == 0) {
        area->flags |= 4;
      } else if (NuStrICmp(parser->word_buf, "super_bonus_area") == 0) {
        area->flags |= 0x104;
      } else if (NuStrICmp(parser->word_buf, "nocharactercollision") == 0 ||
                 NuStrICmp(parser->word_buf, "nocharactercollisions") == 0 ||
                 NuStrICmp(parser->word_buf, "no_character_collision") == 0 ||
                 NuStrICmp(parser->word_buf, "no_character_collisions") == 0) {
        area->flags |= 0x80;
      } else if (NuStrICmp(parser->word_buf, "nopickupgravity") == 0 ||
                 NuStrICmp(parser->word_buf, "no_pickup_gravity") == 0) {
        area->flags |= 0x200;
      } else if (NuStrICmp(parser->word_buf, "no_gold_brick") == 0) {
        area->flags |= 0x800;
      } else if (NuStrICmp(parser->word_buf, "no_completion_points") == 0) {
        area->flags |= 0x2000;
      } else if (NuStrICmp(parser->word_buf, "never_add_coins") == 0) {
        area->flags |= 0x40000;
      } else if (NuStrICmp(parser->word_buf, "no_freeplay") == 0) {
        area->flags |= 0x1000;
      } else if (NuStrICmp(parser->word_buf, "hero_area") == 0 ||
                 NuStrICmp(parser->word_buf, "hero") == 0) {
        area->flags |= 0x4000;
      } else if (NuStrICmp(parser->word_buf, "villain_area") == 0 ||
                 NuStrICmp(parser->word_buf, "villain") == 0) {
        area->flags |= 0x8000;
      } else if (NuStrICmp(parser->word_buf, "pickups_to_panel") == 0) {
        area->flags |= 0x200000;
      } else if (NuStrICmp(parser->word_buf, "enable_characterbuffergrow") ==
                 0) {
        area->flags |= 0x10000;
      } else if (NuStrICmp(parser->word_buf, "disable_characterbuffershrink") ==
                 0) {
        area->flags &= 0xfffdffff;
      } else if (NuStrICmp(parser->word_buf, "super_character_buffer") == 0) {
        area->flags |= 0x400000;
      } else if (NuStrICmp(parser->word_buf, "no_hubexit_cutscene") == 0) {
        area->flags |= 0x800000;
      } else if (NuStrICmp(parser->word_buf, "coin_total") == 0) {
        area->coin_total = abs(NuFParGetInt(parser));
        if (area->coin_total > 0xee6b2800) {
          area->coin_total = 0xee6b2800;
        }
      } else if (NuStrICmp(parser->word_buf, "name_id") == 0 ||
                 NuStrICmp(parser->word_buf, "name") == 0) {
        area->name_id = (i16)NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "text_id") == 0 ||
                 NuStrICmp(parser->word_buf, "text") == 0) {
        area->text_id = (i16)NuFParGetInt(parser);
        if (NuFParGetWord(parser) != 0) {
          area->padA2 = (u8)abs(NuAToI(parser->word_buf));
        }
      } else if (NuStrICmp(parser->word_buf, "timetrial_time") == 0) {
        area->trial_time = (u16)NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "redbrick_cheat") == 0 ||
                 NuStrICmp(parser->word_buf, "redbrick_extra") == 0) {
        if (NuFParGetWord(parser) != 0) {
          area->cheat = (i8)Cheat_FindByName(parser->word_buf);
        }
      } else if (NuStrICmp(parser->word_buf, "minikits_required") == 0) {
        area->minikits_required = (u8)abs(NuFParGetInt(parser));
      } else if (NuStrICmp(parser->word_buf, "change_mass") == 0 ||
                 NuStrICmp(parser->word_buf, "mass") == 0) {
        area->mass = NuFParGetFloat(parser);
      } else if (NuStrICmp(parser->word_buf, "icon_scale") == 0) {
        area->icon_scale = NuFParGetFloat(parser);
      }
      continue;
    }

    if (NuStrICmp(parser->word_buf, "area_start") == 0 &&
        area_count < max_count) {
      in_area = 1;
      area->dir[0] = '\0';
      area->file[0] = '\0';
      area->levels[0] = -1;
      area->name_id = -1;
      area->flags = 0x20000;
      area->index = (u8)area_count;
      area->level_count = 0;
      area->cheat = -1;
      area->pad87 = 0;
      area->pad88 = 0;
      area->padA3 = 0;
      area->padA4 = 0;
      area->trial_time = 0;
      area->pad8e[0] = 0xff;
      area->pad8e[1] = 0xff;
      area->pad90 = -1;
      area->minikit_id = -1;
      area->boss_id = -1;
      area->pad98 = 0;
      area->pad9c = 0;
      area->text_id = -1;
      area->padA2 = 1;
      area->padA8 = 0;
      area->padAC = 0;
      area->coin_total = 0;
      area->mass = 1.0f;
      area->icon_scale = 1.0f;
    }
  }

  NuFParDestroy(parser);
  if (area_count > 0) {
    *(AREAX **)buffer = area;
    if (count_out != 0) {
      *count_out = area_count;
    }
    for (index = 0; index < area_count; ++index) {
      if (area_base[index].trial_time == 0 &&
          (area_base[index].flags & 0x100) == 0) {
        if ((area_base[index].flags & 4) != 0) {
          area_base[index].trial_time = g_unk009629c8;
        } else if ((area_base[index].flags & 0x10) != 0) {
          area_base[index].trial_time = g_unk009629cc;
        }
      }
      if (area_base[index].cheat != -1) {
        Cheat_SetArea(area_base[index].cheat, index);
      }
      if ((area_base[index].flags & 4) != 0) {
        area_base[index].flags &= 0xffffffef;
      }
    }
    return area_base;
  }
  Unk_005fa130(path);
  return 0;
}
i32 CharIDFromName(char *name);

typedef struct AreaModelEntry {
  i16 id;
  u8 flag;
  u8 attr;
} AreaModelEntry;

// FUNCTION: LEGOBATMAN 0x005facd0
static void Area_ShuffleModelList(AreaModelEntry *list, i32 count) {
  AreaModelEntry tmp[48];
  i32 i;
  i32 n;
  AreaModelEntry *out;

  NuMemCpy(tmp, list, count * 4);
  n = 0;
  for (i = 0; i < count; i++) {
    if (tmp[i].attr & 0x10) {
      list[n] = tmp[i];
      n++;
    }
  }
  i = 0;
  if (0 < count) {
    out = list + n;
    do {
      if ((tmp[i].attr & 0x10) == 0) {
        *out = tmp[i];
        out++;
      }
      i++;
    } while (i < count);
  }
}

// FUNCTION: LEGOBATMAN 0x005fad40
void Areas_ConfigurePlayersAndResidents(variptr_u *buffer) {
  i32 a;
  AREAX *area;
  char path[0x100];
  AreaModelEntry players[8];
  AreaModelEntry residents[64];
  i32 player_count;
  i32 resident_count;
  NUFPAR *parser;
  AreaModelEntry *res;
  i32 id;

  if (((AREAX *)ADataList) == 0) {
    return;
  }
  *(u32 *)buffer = (*(u32 *)buffer + 3) & ~3u;
  area = (AREAX *)ADataList;
  for (a = 0; a < AREACOUNT; a++, area++) {
    area->padA8 = 0;
    area->padAC = 0;
    if (area->flags & 2) {
      continue;
    }
    player_count = 0;
    resident_count = 0;
    res = residents;
    NuStrCpy(path, "levels\\");
    NuStrCat(path, area->dir);
    NuStrCat(path, "\\");
    NuStrCat(path, area->file);
    NuStrCat(path, ".txt");
    parser = NuFParCreate(path);
    if (parser == 0) {
      continue;
    }
    while (NuFParGetLine(parser) != 0) {
      if (NuFParGetWord(parser) == 0 ||
          NuStrICmp(parser->word_buf, "character") != 0 ||
          NuFParGetWord(parser) == 0) {
        continue;
      }
      id = CharIDFromName(parser->word_buf);
      if (id == -1 || NuFParGetWord(parser) == 0) {
        continue;
      }
      if (NuStrICmp(parser->word_buf, "player") == 0) {
        players[player_count].id = (i16)id;
        players[player_count].flag = 1;
        players[player_count].attr = 4;
        player_count++;
      } else if (NuStrICmp(parser->word_buf, "resident") == 0) {
        res->id = (i16)id;
        res->flag = 1;
        res->attr = 0;
        while (NuFParGetWord(parser) != 0) {
          if (NuStrICmp(parser->word_buf, "expendable") == 0) {
            res->attr |= 1;
          } else if (NuStrICmp(parser->word_buf, "boss") == 0) {
            res->attr |= 0x10;
          }
        }
        resident_count++;
        res++;
      }
    }
    NuFParDestroy(parser);
    if (area->padA8 == 0 && player_count > 0) {
      area->padA8 = *(u32 *)buffer;
      NuMemCpy((void *)area->padA8, players, player_count * 4);
      *(i16 *)(area->padA8 + player_count * 4) = -1;
      *(u32 *)buffer = area->padA8 + player_count * 4 + 4;
    }
    if (area->padAC == 0 && resident_count > 0) {
      area->padAC = *(u32 *)buffer;
      NuMemCpy((void *)area->padAC, residents, resident_count * 4);
      Area_ShuffleModelList((AreaModelEntry *)area->padAC, resident_count);
      *(i16 *)(area->padAC + resident_count * 4) = -1;
      *(u32 *)buffer = area->padAC + resident_count * 4 + 4;
    }
  }
}

typedef struct nugscn_s NUGSCN;

void NuGScnRemove(NUGSCN *scene);
i32 Customiser_GetUnk00acacf4(void);
void CustomiserFlushMaterials(i32 a);
void FUN_00612c20(struct CustOwner00612c20 *owner);
void IconScenes_Dump(void);
void CharScenes_AreaDump(void);
void APIDumpCharacterModels(i32 mode);
void Particles_DumpAreaPage(void);
// GLOBAL: LEGOBATMAN 0x00a958cc
NUGSCN *big_icon_scene;
// GLOBAL: LEGOBATMAN 0x00a958c8
NUGSCN *area_scene;
// GLOBAL: LEGOBATMAN 0x00a958c4
NUGSCN *vehicle_scene;

// GLOBAL: LEGOBATMAN 0x00aca894
extern LEVELDATA *LDataList;

struct AreaLevelLoad {
  i16 level;  // 0x0
  i16 first;  // 0x2
  i16 second; // 0x4
  u8 story : 1;
  u8 freeplay : 1;
};
// TCS layout, from saga-pc legoapi/characters/core/characters.h
typedef struct apicharactermodellist_s { // size 0x4
  i16 model_id;                          // 0x0
  i16 count;                             // 0x2
} APICHARACTERMODELLIST;
// GLOBAL: LEGOBATMAN 0x00aca210
AreaLevelLoad LevelLoad[12] = {0};

struct WORLDINFO_s {
  u8 pad0[0x80];
  char config_file[0x84]; // 0x80
  variptr_u giz_buffer;   // 0x104
  variptr_u giz_end;      // 0x108
  u8 pad10c[0x12c - 0x10c];
  LEVELDATA *current_level; // 0x12c
  u8 pad130[0x13c - 0x130];
  void *part_debris_sys; // 0x13c
  void *current_gscn;    // 0x140
  u8 pad144[0x2adc - 0x144];
  i32 page_pp;   // 0x2adc
  i32 page_part; // 0x2ae0
};
extern WORLDINFO_s *WORLD;

// FUNCTION: LEGOBATMAN 0x005fb060
AREADATA *Area_FindByName(char *name, i32 *indexDest) {
  if (name != 0) {
    for (i32 i = 0; i < AREACOUNT; i++) {
      if (NuStrICmp(ADataList[i].file, name) == 0) {
        if (indexDest != 0) {
          *indexDest = i;
        }
        return &ADataList[i];
      }
    }
  }

  if (indexDest != 0) {
    *indexDest = -1;
  }

  return 0;
}

typedef struct AREAFIXUP {
  char *name;
  AREADATA **area;
} AREAFIXUP;

// FUNCTION: LEGOBATMAN 0x005fb0e0
void Areas_FixUp(AREAFIXUP *fixup) {
  if (fixup != 0) {
    char *name = fixup->name;
    while (name != 0) {
      if (fixup->area != 0) {
        *fixup->area = Area_FindByName(name, 0);
      }
      fixup++;
      name = fixup->name;
    }
  }
  for (i32 i = 0; i < AREACOUNT; i++) {
    if (ADataList[i].flags & 0x40) {
      for (i32 j = 0; j < ADataList[i].level_count; j++) {
        LDataList[ADataList[i].levels[j]].flags |= 0x1000000;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005fb1e0
LEVELDATA *Area_FindStatusLevel(AREADATA *area, i32 *indexDest) {
  if (indexDest != 0) {
    *indexDest = -1;
  }

  if (area != 0) {
    for (i32 i = 0; i < area->level_count; i++) {
      if (LDataList[area->levels[i]].flags & 0x400) {
        if (indexDest != 0) {
          *indexDest = area->levels[i];
        }
        return &LDataList[area->levels[i]];
      }
    }
  }

  return 0;
}

// FUNCTION: LEGOBATMAN 0x005fb260
// close: orig keeps `level` in ebx (spilled) and the 0xe0 mask in bl;
// this recomputes level from levelIdx*0x150 and tests with an immediate.
LEVELDATA *Area_FindNextPlayLevel(i32 levelIdx) {
  LEVELDATA *list = LDataList;
  LEVELDATA *level = &list[levelIdx];
  i32 areaIdx = list[levelIdx].area_index;
  i32 i = list[levelIdx].area_level_index;
  const u8 mask = 0xe0;

  if (areaIdx != -1) {
    for (; i < ADataList[areaIdx].level_count - 1; i++) {
      i32 idx = ADataList[areaIdx].levels[i];
      if ((list[idx].flags & mask) == 0) {
        return &list[idx];
      }
    }
  }
  return level;
}

struct AreaExtraModel {
  i16 *model_list; // 0x0
  i32 type;        // 0x4
  i16 *extra_id;   // 0x8
};

struct AreaGCDataView {
  char pad0[0x22b];
  i8 movement_type; // 0x22b
  char pad22c[0x240 - 0x22c];
};

extern i32 InModelList(APICHARACTERMODELLIST_s *list, i32 id, i32 *out_index);
struct GAMECHARACTERDATA_s;
// GLOBAL: LEGOBATMAN 0x00acb82c
extern GAMECHARACTERDATA_s *GCDataList;

// FUNCTION: LEGOBATMAN 0x005fb300
static void AddToModelList(APICHARACTERMODELLIST_s *list, i32 *count, i32 max,
                           i32 id, i32 type, AreaExtraModel *extra, u8 flag) {
  i32 index;
  i32 sel;
  i16 *m;
  i16 *e;
  i16 v;

  if (InModelList(list, id, &index) != 0) {
    if (type == 2) {
      list[index].load = 2;
    }
  } else if (*count < max) {
    list[*count].model_id = (i16)id;
    list[*count].load = (u8)type;
    list[*count].pad03 = flag;
    *count = *count + 1;
    list[*count].model_id = -1;
  }
  if (extra != 0 && list != Area_PlayerModelList && type != 0) {
    sel = -1;
    for (; (m = extra->model_list) != 0 || extra->type != -1; extra++) {
      if ((e = extra->extra_id) != 0 && (v = *e) != -1) {
        if (m != 0) {
          if (*m != -1 && id == *m) {
            sel = v;
          }
        } else if (((AreaGCDataView *)GCDataList)[id].movement_type ==
                   extra->type) {
          sel = v;
        }
        if (sel != -1 && *count < max) {
          if (InModelList(list, sel, 0) == 0) {
            list[*count].model_id = (i16)sel;
            list[*count].load = (u8)type;
            list[*count].pad03 = 2;
            *count = *count + 1;
            list[*count].model_id = -1;
          }
        }
      }
    }
  }
}

typedef struct SUPERCOUNTER {
  u8 data[0x51c];
} SUPERCOUNTER;

void SuperCounterConfig_Reset(SUPERCOUNTER *counter);
i32 SuperCounterConfig_ParseLine(SUPERCOUNTER *counter, NUFPAR *parser);

struct AreaConfigView {
  char dir[0x40];           // 0x00
  char file[0x20];          // 0x40
  i16 levels[0xe];          // 0x60
  u32 flags;                // 0x7c
  f32 object_scale;         // 0x80
  u8 index;                 // 0x84
  u8 level_count;           // 0x85
  u8 pad86;                 // 0x86
  u8 super_counter_count;   // 0x87
  void *super_counters;     // 0x88
  u16 challenge_trial_time; // 0x8c
  u8 pad8e[2];
  i16 area_music; // 0x90
  u8 pad92[0x98 - 0x92];
  i32 story_coins;    // 0x98
  i32 freeplay_coins; // 0x9c
  u8 pada0[3];
  u8 alternative_count; // 0xa3
  void *alternatives;   // 0xa4
  u8 pada8[0xb8 - 0xa8];
  f32 icon_scale; // 0xb8
};

#define AreaList ((AreaConfigView *)ADataList)

struct AreaAlternative {
  i16 character;
  i16 alternative;
};

struct AreaMissionData {
  i16 find_character;
};

struct AreaMissionSys {
  u32 pad0;
  AreaMissionData *mission; // 0x4
  u8 pad8[0x1f - 8];
  u8 party_count; // 0x1f
  i16 party[1];   // 0x20
};

struct GIZAIMESSAGESYS_s;
struct GIZAIMESSAGE_s {
  u8 pad0[0x2c];
  i8 output_values[8]; // 0x2c
  i8 output_count;     // 0x34
  u8 pad35;
  u16 flags; // 0x36
};

GIZAIMESSAGE_s *CheckGizAIMessage(GIZAIMESSAGESYS_s *sys, char const *name,
                                  GIZAIMESSAGE_s *message);
// GLOBAL: LEGOBATMAN 0x00ad210c
extern GIZAIMESSAGESYS_s *gizaimessagesys;

struct NuPadUnk006dd5b0;
void NuFParDestroy(nufpar_s *p);
LEVELDATA *Level_FindByName(char *name, i32 *idx_out);
struct MISSIONDATA_s *Mission_Active(struct MISSIONSYS_s *ms);

typedef struct MISSIONSYS_s MISSIONSYS;
// GLOBAL: LEGOBATMAN 0x00acd7f8
extern MISSIONSYS *MissionSys;
// GLOBAL: LEGOBATMAN 0x00acb7e4
extern i32 g_unk00acb7e4;
// GLOBAL: LEGOBATMAN 0x00a95900
extern i32 AreaMusic;
// GLOBAL: LEGOBATMAN 0x00a958bc
extern variptr_u characterbuffer_ptr;

// FUNCTION: LEGOBATMAN 0x005fb430
void Area_Configure(i32 area, i32 param, AreaExtraModel *models, i16 *s) {
  i32 index;
  i32 level_index;
  Area_PlayerModelCount = 0;
  Area_PlayerModelList[0].model_id = -1;
  Area_StoryModelCount = 0;
  Area_StoryModelList[0].model_id = -1;
  Area_FreePlayModelCount = 0;
  Area_FreePlayModelList[0].model_id = -1;
  Area_MissionModelCount = 0;
  Area_MissionModelList[0].model_id = -1;
  LevelLoad[0].level = -1;
  LevelLoadCount = 0;

  if (area != -1) {
    AreaMusic = AreaList[area].area_music;
    AreaList[area].super_counters = 0;
    AreaList[area].super_counter_count = 0;
    AreaList[area].alternatives = 0;
    AreaList[area].alternative_count = 0;
  } else {
    AreaMusic = -1;
  }

  if ((void *)Mission_Active((struct MISSIONSYS_s *)MissionSys) != 0 &&
      ((AreaMissionSys *)(void *)MissionSys)->party_count > 0) {
    i16 mission_characters[48];
    NuMemCpy(mission_characters, ((AreaMissionSys *)(void *)MissionSys)->party,
             ((AreaMissionSys *)(void *)MissionSys)->party_count * sizeof(i16));
    const u8 shuffle_count =
        ((AreaMissionSys *)(void *)MissionSys)->party_count;
    if (shuffle_count > 2) {
      for (index = 0; index < shuffle_count * 3; ++index) {
        const i32 first =
            qrand() /
            (0xffff / ((AreaMissionSys *)(void *)MissionSys)->party_count + 1);
        const i32 second =
            (qrand() /
                 (0xffff /
                      (((AreaMissionSys *)(void *)MissionSys)->party_count -
                       1) +
                  1) +
             first) %
            ((AreaMissionSys *)(void *)MissionSys)->party_count;
        const i16 held = mission_characters[first];
        mission_characters[first] = mission_characters[second];
        mission_characters[second] = held;
      }
    }
    for (index = 0; index < ((AreaMissionSys *)(void *)MissionSys)->party_count;
         ++index) {
      if (Area_MissionModelCount < 0x30) {
        Area_MissionModelList[Area_MissionModelCount].model_id =
            mission_characters[index];
        Area_MissionModelList[Area_MissionModelCount].load = 1;
        ++Area_MissionModelCount;
      }
      if (Area_PlayerModelCount < 8) {
        Area_PlayerModelList[Area_PlayerModelCount].model_id =
            mission_characters[index];
        Area_PlayerModelList[Area_PlayerModelCount].load = 1;
        ++Area_PlayerModelCount;
      }
    }
    if (Area_MissionModelCount < 0x30) {
      Area_MissionModelList[Area_MissionModelCount].model_id =
          ((AreaMissionSys *)(void *)MissionSys)->mission->find_character;
      Area_MissionModelList[Area_MissionModelCount].load = 1;
      ++Area_MissionModelCount;
    }
    Area_MissionModelList[Area_MissionModelCount].model_id = -1;
  }

  char path[128];
  if (area != -1) {
    NuStrCpy(path, "levels\\");
    NuStrCat(path, AreaList[area].dir);
    NuStrCat(path, "\\");
    NuStrCat(path, AreaList[area].file);
    NuStrCat(path, ".txt");
  } else {
    NuStrCpy(path, "levels\\");
    NuStrCat(path, LDataList[param].dir);
    NuStrCat(path, "\\");
    NuStrCat(path, LDataList[param].name);
    NuStrCat(path, ".txt");
  }

  NUFPAR *fp = NuFParCreate(path);
  if (fp == 0) {
    Area_PlayerModelList[0].model_id = s[0];
    Area_PlayerModelList[0].load = 1;
    Area_PlayerModelList[1].model_id = s[1];
    Area_PlayerModelList[1].load = 1;
    Area_PlayerModelList[2].model_id = -1;
    Area_PlayerModelCount = 2;
    Area_StoryModelList[0].model_id = Area_PlayerModelList[0].model_id;
    Area_StoryModelList[0].load = 1;
    Area_StoryModelList[1].model_id = Area_PlayerModelList[1].model_id;
    Area_StoryModelList[1].load = 1;
    Area_StoryModelList[2].model_id = -1;
    Area_StoryModelCount = 2;
    Area_PlayerIDList[0] = Area_PlayerModelList[0].model_id;
    Area_PlayerIDList[1] = Area_PlayerModelList[1].model_id;
    Area_PlayerIDList[2] = -1;
    return;
  }

  SUPERCOUNTER counters[10];
  AreaAlternative alternatives[16];
  i32 in_counter = 0;
  i32 counter_count = 0;
  i32 alternative_count = 0;
  while (NuFParGetLine(fp) != 0) {
    if (NuFParGetWord(fp) == 0) {
      continue;
    }
    if (in_counter != 0) {
      i32 result = SuperCounterConfig_ParseLine(&counters[counter_count], fp);
      if (result != 0) {
        if (result == 2) {
          ++counter_count;
        }
        in_counter = 0;
      }
    } else if (NuStrICmp(fp->word_buf, "supercounter_start") == 0) {
      if (counter_count < 10) {
        SuperCounterConfig_Reset(&counters[counter_count]);
        in_counter = 1;
      }
    } else if (NuStrICmp(fp->word_buf, "character") == 0) {
      if (NuFParGetWord(fp) == 0) {
        continue;
      }
      const i32 character_id = CharIDFromName(fp->word_buf);
      if (character_id == -1 || NuFParGetWord(fp) == 0) {
        continue;
      }
      if (NuStrICmp(fp->word_buf, "player") == 0) {
        if (Area_MissionModelCount == 0) {
          AddToModelList(Area_PlayerModelList, &Area_PlayerModelCount, 8,
                         character_id, 1, models, 0);
        }
        AddToModelList(Area_StoryModelList, &Area_StoryModelCount, 0x30,
                       character_id, 1, models, 0);
      } else if (NuStrICmp(fp->word_buf, "resident") == 0) {
        u8 flags = 0;
        while (NuFParGetWord(fp) != 0) {
          if (NuStrICmp(fp->word_buf, "expendable") == 0) {
            flags |= 1;
          } else if (NuStrICmp(fp->word_buf, "boss") == 0) {
            flags |= 0x10;
          }
        }
        AddToModelList(Area_StoryModelList, &Area_StoryModelCount, 0x30,
                       character_id, 1, models, 0);
        AddToModelList(Area_FreePlayModelList, &Area_FreePlayModelCount, 0x30,
                       character_id, 1, models, flags);
        AddToModelList(Area_MissionModelList, &Area_MissionModelCount, 0x30,
                       character_id, 1, models, 0);
      } else if (NuStrICmp(fp->word_buf, "cutscene") == 0) {
        i32 add = 1;
        i32 load_type = 0;
        while (NuFParGetWord(fp) != 0) {
          if (NuStrICmp(fp->word_buf, "load_anims_anyway") == 0) {
            load_type = 2;
          } else if (g_unk00acb7e4 != 0 &&
                     NuStrICmp(fp->word_buf, "alternative") == 0) {
            if (NuFParGetWord(fp) != 0) {
              const i32 other = CharIDFromName(fp->word_buf);
              if (other != -1 &&
                  InModelList(Area_StoryModelList, other, 0) != 0 &&
                  alternative_count < 16) {
                alternatives[alternative_count].character = (i16)character_id;
                alternatives[alternative_count].alternative = (i16)other;
                ++alternative_count;
                add = 0;
              }
            }
          }
        }
        if (add != 0) {
          AddToModelList(Area_StoryModelList, &Area_StoryModelCount, 0x30,
                         character_id, load_type, models, 0);
        }
      }
    } else if (NuStrICmp(fp->word_buf, "streaming") == 0) {
      if (LevelLoadCount >= 12 || NuFParGetWord(fp) == 0) {
        continue;
      }
      if (NuStrICmp(fp->word_buf, "story_only") == 0) {
        LevelLoad[LevelLoadCount].story = 1;
        LevelLoad[LevelLoadCount].freeplay = 0;
        if (NuFParGetWord(fp) == 0) {
          continue;
        }
        goto found_word;
      }
      if (NuStrICmp(fp->word_buf, "freeplay_only") == 0) {
        LevelLoad[LevelLoadCount].story = 0;
        LevelLoad[LevelLoadCount].freeplay = 1;
        if (NuFParGetWord(fp) == 0) {
          continue;
        }
      } else {
        LevelLoad[LevelLoadCount].story = 1;
        LevelLoad[LevelLoadCount].freeplay = 1;
      }
    found_word:
      Level_FindByName(fp->word_buf, &level_index);
      if (level_index == -1 || LDataList[level_index].area_index != area) {
        continue;
      }
      for (index = 0; index < LevelLoadCount; ++index) {
        if (LevelLoad[index].level == level_index &&
            LevelLoad[index].story == LevelLoad[LevelLoadCount].story &&
            LevelLoad[index].freeplay == LevelLoad[LevelLoadCount].freeplay) {
          break;
        }
      }
      if (index != LevelLoadCount) {
        continue;
      }
      LevelLoad[LevelLoadCount].level = (i16)level_index;
      if (NuFParGetWord(fp) == 0) {
        continue;
      }
      Level_FindByName(fp->word_buf, &level_index);
      if (level_index == -1 || LDataList[level_index].area_index != area) {
        continue;
      }
      LevelLoad[LevelLoadCount].first = (i16)level_index;
      LevelLoad[LevelLoadCount].second = -1;
      if (NuFParGetWord(fp) != 0) {
        Level_FindByName(fp->word_buf, &level_index);
        if (level_index != -1 && LDataList[level_index].area_index == area) {
          LevelLoad[LevelLoadCount].second = (i16)level_index;
        }
      }
      if (LevelLoad[LevelLoadCount].second == -1) {
        LevelLoad[LevelLoadCount].second = LevelLoad[LevelLoadCount].first;
      }
      ++LevelLoadCount;
    } else if (area != -1 && NuStrICmp(fp->word_buf, "music") == 0) {
      if (NuFParGetWord(fp) != 0) {
        AreaConfigView *area_data = &AreaList[area];
        const i32 quiet = music_man.GetTrackHandle(1, fp->word_buf);
        const i32 action = music_man.GetTrackHandle(2, fp->word_buf);
        const i32 silence = music_man.GetTrackHandle(32, fp->word_buf);
        for (index = 0; index < area_data->level_count; ++index) {
          if ((LDataList[area_data->levels[index]].flags & 0xe2) == 2) {
            LDataList[area_data->levels[index]].music_tracks[0][0] = quiet;
            LDataList[area_data->levels[index]].music_tracks[1][0] = action;
            LDataList[area_data->levels[index]].music_tracks[2][0] = silence;
            LDataList[area_data->levels[index]].music_tracks[0][1] = quiet;
            LDataList[area_data->levels[index]].music_tracks[1][1] = action;
            LDataList[area_data->levels[index]].music_tracks[2][1] = silence;
          }
        }
      }
    } else if (NuStrICmp(fp->word_buf, "AIMessage") == 0) {
      if (NuFParGetWord(fp) != 0) {
        GIZAIMESSAGE_s *message =
            CheckGizAIMessage(gizaimessagesys, fp->word_buf, 0);
        if (message != 0) {
          message->flags |= 1;
          while (NuFParGetWord(fp) != 0) {
            char *output = NuStrIStr(fp->word_buf, "output");
            if (output != 0) {
              i32 slot = NuAToI(output + 6);
              if (NuFParGetWord(fp) != 0 && (u32)slot <= 7) {
                message->output_values[slot] = (i8)NuAToI(fp->word_buf);
                if (slot + 1 > message->output_count) {
                  message->output_count = (i8)(slot + 1);
                }
              }
            }
          }
        }
      }
    } else if (area != -1 && NuStrICmp(fp->word_buf, "story_coins") == 0) {
      AreaList[area].story_coins = NuFParGetInt(fp);
    } else if (area != -1 && NuStrICmp(fp->word_buf, "freeplay_coins") == 0) {
      AreaList[area].freeplay_coins = NuFParGetInt(fp);
    } else if (area != -1 && NuStrICmp(fp->word_buf, "timetrial_time") == 0) {
      AreaList[area].challenge_trial_time = (u16)NuFParGetInt(fp);
    } else if (NuStrICmp(fp->word_buf, "change_mass") != 0 &&
               NuStrICmp(fp->word_buf, "mass") != 0) {
      if (NuStrICmp(fp->word_buf, "icon_scale") == 0) {
        AreaList[area].icon_scale = NuFParGetFloat(fp);
      }
    } else {
      AreaList[area].object_scale = NuFParGetFloat(fp);
    }
  }
  NuFParDestroy((nufpar_s *)((struct NuPadUnk006dd5b0 *)fp));

  if (Area_PlayerModelCount == 0) {
    i32 player_id;
    if (Area_StoryModelList[0].model_id != -1) {
      player_id = Area_StoryModelList[0].model_id;
    } else if (Area_FreePlayModelList[0].model_id != -1) {
      player_id = Area_FreePlayModelList[0].model_id;
    } else {
      player_id = s[0];
    }
    if (player_id != -1) {
      Area_PlayerModelList[0].model_id = (i16)player_id;
      Area_PlayerModelList[0].load = 0;
      Area_PlayerModelList[1].model_id = (i16)player_id;
      Area_PlayerModelList[1].load = 0;
      Area_PlayerModelList[2].model_id = -1;
      Area_PlayerModelCount = 2;
    }
  } else if (Area_PlayerModelCount == 1) {
    Area_PlayerModelList[1].model_id = Area_PlayerModelList[0].model_id;
    Area_PlayerModelList[1].load = 1;
    Area_PlayerModelCount = 2;
  }

  Area_PlayerModelList[Area_PlayerModelCount].model_id = -1;
  Area_StoryModelList[Area_StoryModelCount].model_id = -1;
  Area_FreePlayModelList[Area_FreePlayModelCount].model_id = -1;
  Area_MissionModelList[Area_MissionModelCount].model_id = -1;
  Area_ShuffleModelList((AreaModelEntry *)Area_StoryModelList,
                        Area_StoryModelCount);
  Area_ShuffleModelList((AreaModelEntry *)Area_FreePlayModelList,
                        Area_FreePlayModelCount);
  Area_ShuffleModelList((AreaModelEntry *)Area_MissionModelList,
                        Area_MissionModelCount);
  for (index = 0; index < Area_PlayerModelCount; ++index) {
    Area_PlayerIDList[index] = Area_PlayerModelList[index].model_id;
  }
  Area_PlayerIDList[index] = -1;

  if (area != -1) {
    if (counter_count > 0) {
      characterbuffer_ptr.addr = (characterbuffer_ptr.addr + 3) & ~3u;
      AreaList[area].super_counters = (void *)characterbuffer_ptr.addr;
      NuMemCpy(AreaList[area].super_counters, counters,
               counter_count * sizeof(SUPERCOUNTER));
      AreaList[area].super_counter_count = (u8)counter_count;
      characterbuffer_ptr.addr += counter_count * sizeof(SUPERCOUNTER);
    }
    if (alternative_count > 0) {
      characterbuffer_ptr.addr = (characterbuffer_ptr.addr + 3) & ~3u;
      AreaList[area].alternatives = (void *)characterbuffer_ptr.addr;
      NuMemCpy(AreaList[area].alternatives, alternatives,
               alternative_count * sizeof(AreaAlternative));
      AreaList[area].alternative_count = (u8)alternative_count;
      characterbuffer_ptr.addr += alternative_count * sizeof(AreaAlternative);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005fc2b0
void DumpAreaData(i32 mode, i32) {
  if (big_icon_scene != 0) {
    NuGScnRemove(big_icon_scene);
  }
  big_icon_scene = 0;
  if (area_scene != 0) {
    NuGScnRemove(area_scene);
  }
  area_scene = 0;
  if (vehicle_scene != 0) {
    NuGScnRemove(vehicle_scene);
  }
  vehicle_scene = 0;
  if (Customiser_GetUnk00acacf4() & 1) {
    CustomiserFlushMaterials(0);
  }
  if (Customiser_GetUnk00acacf4() & 2) {
    FUN_00612c20(0);
  }
  IconScenes_Dump();
  CharScenes_AreaDump();
  APIDumpCharacterModels(mode);
  Particles_DumpAreaPage();
}

// FUNCTION: LEGOBATMAN 0x005fc350
i32 AreaFromMiniKitID(i32 minikitId) {
  i32 i;

  for (i = 0; i < AREACOUNT; i++) {
    if (ADataList[i].minikit_id == minikitId) {
      return i;
    }
  }

  return -1;
}

struct AreaBuildUpSave {
  u8 true_hero_complete[2]; // 0x0
  u8 pad2[0xc - 2];
};

// FUNCTION: LEGOBATMAN 0x005fc390
void Areas_CompleteAllBuildUps(AreaBuildUpSave *save) {
  if (save == NULL) {
    return;
  }
  for (i32 i = 0; i < AREACOUNT; ++i) {
    save[i].true_hero_complete[0] = 1;
    save[i].true_hero_complete[1] = 1;
  }
}

// from saga-pc legoapi/areas.cpp
// FUNCTION: LEGOBATMAN 0x005fc3c0
extern "C" i8 Area_CharIDInCurrentList(i32 character_id) {
  i32 index;
  if (CurrentCList != NULL) {
    for (index = 0; CurrentStoryCList[index].model_id != -1; ++index) {
      if (index >= 64) {
        break;
      }
      if (CurrentStoryCList[index].model_id == character_id) {
        return (i8)index;
      }
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x005fc400
void FUN_005fc400(variptr_u *cursor_, variptr_u end) {
  u32 *cursor = (u32 *)cursor_;
  i32 i;
  *cursor = (*cursor + 3) & ~3;
  g_AreaIdList_aca5a8 = (i16 *)*cursor;
  g_AreaIdCount_aca5ac = 0;
  for (i = 0; i < AREACOUNT; i++) {
    if (*((char *)ADataList + i * 0xbc + 0x8e) == -1) {
      g_AreaIdList_aca5a8[g_AreaIdCount_aca5ac] = (i16)i;
      g_AreaIdCount_aca5ac++;
    }
  }
  if (g_AreaIdCount_aca5ac > 0) {
    *cursor = ((u32)(g_AreaIdList_aca5a8 + g_AreaIdCount_aca5ac) + 3) & ~3;
  } else {
    g_AreaIdList_aca5a8 = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x005fc490
i32 Area_FindIdInList(i32 id) {
  if (g_AreaIdList_aca5a8 == NULL) {
    return -1;
  }
  for (i32 i = 0; i < g_AreaIdCount_aca5ac; i++) {
    if (g_AreaIdList_aca5a8[i] == id) {
      return i;
    }
  }
  return -1;
}

struct AreaView5fcbd0 {
  char pad0[0x7a];
  u8 req7a;
  char pad7b[0xbc - 0x7b];
};

struct AreaSaveView5fcbd0 {
  char pad0[2];
  u8 f2;
  char pad3[9];
};

struct AREASAVE_s;

struct AreaPosView5fc4d0 {
  char pad0[8];
  i16 s8;
  i16 sa;
  i16 sc;
  i16 se;
  i16 s10;
  i16 s12;
  char pad14[0xdc - 0x14];
  i32 fdc;
};
struct AreaEntView5fc4d0 {
  char pad0[0x60];
  i16 s60[1];
  char pad62[0x85 - 0x62];
  u8 b85;
  char pad86[0xbc - 0x86];
};
struct AreaWorldInner5fc4d0 {
  char pad0[0xab];
  i8 bab;
};
struct AreaWorld5fc4d0 {
  char pad0[0x120];
  i32 f120;
  char pad124[8];
  AreaWorldInner5fc4d0 *p12c;
};
extern WORLDINFO_s *WORLD;

// FUNCTION: LEGOBATMAN 0x005fc4d0
static void FUN_005fc4d0(AreaPosView5fc4d0 *v, i32 flag) {
  i32 id;
  v->fdc = 1;
  v->s12 = 0xb;
  id = ((AreaWorld5fc4d0 *)WORLD)->p12c->bab;
  if (flag != 0 && g_AreaIdList_aca5a8 != 0) {
    v->s10 = (i16)(g_AreaIdCount_aca5ac - 1);
    if (id != -1) {
      i32 r = Area_FindIdInList(id);
      if (r != -1) {
        v->s8 = v->sc + r;
        goto found;
      }
    }
  } else {
    v->s10 = (i16)(AREACOUNT - 1);
    if (id != -1) {
      v->s8 = v->sc + id;
      goto found;
    }
  }
  goto done;
found: {
  AREADATA *a = &ADataList[id];
  i32 n = a->level_count;
  i32 i;
  for (i = 0; i < n; i++) {
    if (ADataList[id].levels[i] == ((AreaWorld5fc4d0 *)WORLD)->f120) {
      v->sa = v->se + i;
      return;
    }
  }
}
done:
  v->s8 = v->sc;
  v->sa = v->se;
}

// FUNCTION: LEGOBATMAN 0x005fc5c0
void Unk005fc5c0(AreaPosView5fc4d0 *v) { FUN_005fc4d0(v, 0); }

// FUNCTION: LEGOBATMAN 0x005fc5e0
void Unk005fc5e0(AreaPosView5fc4d0 *v) { FUN_005fc4d0(v, 1); }

struct AreaMenuView5fc600 {
  char pad0[8];
  i16 s8;
  i16 sa;
  u16 sc;
  u16 se;
  char pad10[0x34 - 0x10];
  i32 f34;
  i32 f38;
  char pad3c[0x64 - 0x3c];
  i32 f64;
  i32 f68;
};
extern i32 ChallengeMode;

extern LEVELDATA *LDataList;

void Mission_Clear(struct MISSIONSYS_s *);
void BackupMenu(void);
void FUN_0060f100(LEVELDATA *cur, i32 b, i32 c, i32 d);

// FUNCTION: LEGOBATMAN 0x005fc600
static void FUN_005fc600(AreaMenuView5fc600 *v, i32 flag) {
  i32 x = v->s8 - (i16)v->sc;
  i32 y = v->sa - (i16)v->se;
  i32 id;
  v->f34 = x;
  v->f38 = y;
  if (flag != 0 && g_AreaIdList_aca5a8 != 0) {
    id = g_AreaIdList_aca5a8[x];
  } else {
    id = x;
  }
  i32 n = ((AreaEntView5fc4d0 *)ADataList)[id].b85;
  if (y >= n) {
    v->f38 = n - 1;
  }
  v->s8 = (i16)(v->f34 + v->sc);
  v->sa = (i16)(v->f38 + v->se);
  if (v->f64 != 0) {
    if ((void *)Mission_Active((struct MISSIONSYS_s *)MissionSys) != 0) {
      g_unk009629c4 = -1;
      Mission_Clear((struct MISSIONSYS_s *)MissionSys);
    }
    ChallengeMode = 0;
    FUN_0060f100(&LDataList[((AreaEntView5fc4d0 *)ADataList)[id].s60[v->f38]],
                 -1, -1, 1);
  } else if (v->f68 != 0) {
    BackupMenu();
  }
}

// FUNCTION: LEGOBATMAN 0x005fc6f0
void Unk005fc6f0(AreaMenuView5fc600 *v) { FUN_005fc600(v, 0); }

// FUNCTION: LEGOBATMAN 0x005fc710
void Unk005fc710(AreaMenuView5fc600 *v) { FUN_005fc600(v, 1); }

struct MENU_s {
  char pad0[8];
  i16 selected_column; // 0x08
  i16 selected_row;    // 0x0a
  i16 first_column;    // 0x0c
  i16 first_row;       // 0x0e
  i16 last_column;     // 0x10
  char pad12[0x90 - 0x12];
  f32 f90;
  f32 x; // 0x94
  f32 y; // 0x98
  f32 f9c;
  f32 col_step; // 0xa0
  f32 row_step; // 0xa4
};
struct AreaDraw5fc730 {
  char pad0[0x40];
  char file[0x20]; // 0x40
  i16 levels[0xe]; // 0x60
  u32 flags;       // 0x7c
  char pad80[4];
  u8 index;       // 0x84
  u8 level_count; // 0x85
  char pad86[9];
  i8 area_no; // 0x8f
};
struct AreaMark5fc730 {
  u8 b0, b1, b2, b3;
  u32 pad4[2];
};

// GLOBAL: LEGOBATMAN 0x009630d0
extern f32 g_unk009630d0;
// GLOBAL: LEGOBATMAN 0x00ad6974
extern i32 menu_flash;
// GLOBAL: LEGOBATMAN 0x00ad7314
extern f32 menu_pulsate;
// GLOBAL: LEGOBATMAN 0x00ad7351
extern u8 MENUENTRYR;
// GLOBAL: LEGOBATMAN 0x00ad7355
extern u8 MENUFLASH0R;
// GLOBAL: LEGOBATMAN 0x00ad7356
extern u8 MENUFLASH1G;
// GLOBAL: LEGOBATMAN 0x0099e3c4
extern f32 MenuTextScale;
// GLOBAL: LEGOBATMAN 0x0099e3cc
extern f32 MENUDY;
// GLOBAL: LEGOBATMAN 0x0099e3d2
extern u8 MENUENTRYG;
// GLOBAL: LEGOBATMAN 0x0099e3d3
extern u8 MENUENTRYB;
// GLOBAL: LEGOBATMAN 0x0099e3d7
extern u8 MENUFLASH0G;
// GLOBAL: LEGOBATMAN 0x0099e3d8
extern u8 MENUFLASH0B;
// GLOBAL: LEGOBATMAN 0x0099e3d9
extern u8 MENUFLASH1R;
// GLOBAL: LEGOBATMAN 0x0099e3da
extern u8 MENUFLASH1B;
void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
              u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
// FUNCTION: LEGOBATMAN 0x005fc730
static void DrawGoToArea(MENU_s *menu, i32 filtered) {
  char name[0x20];
  char file[0x40];
  char text[0x100];
  i32 col;
  f32 scale;
  f32 temp13;
  menu->f90 = g_unk009630d0;
  scale = MenuTextScale * menu->f90;
  menu->col_step = 0.85f;
  menu->x = (f32)((f64)(-(i32)menu->selected_column) * (f64)0.85f);
  temp13 = menu->f90;
  menu->row_step = MENUDY * temp13;
  for (col = menu->first_column; col <= menu->last_column; col++) {
    i32 id;
    i32 n;
    i32 row;
    AreaDraw5fc730 *area;
    if (filtered != 0 && g_AreaIdList_aca5a8 != 0) {
      id = ((i16 *)g_AreaIdList_aca5a8)[col - menu->first_column];
    } else {
      id = col - menu->first_column;
    }
    area = (AreaDraw5fc730 *)((u8 *)ADataList + id * 0xbc);
    menu->y = (f32)(menu->row_step * 13.0 * -0.5);
    n = area->area_no;
    NuStrCpy(name, "?");
    if (n >= 0) {
      n += 1;
    }
    NuStrCpy(file, area->file);
    if (filtered != 0 && g_AreaIdList_aca5a8 != 0) {
      NuSPrintf(text, "%s", file);
    } else {
      NuSPrintf(text, "%s: %i: %s", name, n, file);
    }
    if (area->flags & 0x4000) {
      NuStrCat(text, " ~2(Hero)");
    } else if (area->flags & 0x8000) {
      NuStrCat(text, " ~1(Vill)");
    }
    {
      AreaMark5fc730 *mark = ((AreaMark5fc730 *)Game_AreaSave) + area->index;
      NuSPrintf(text, "%s[%c%c]", text, mark->b2 != 0 ? 'o' : '-',
                mark->b3 != 0 ? 's' : '-');
    }
    Text3DEx(text, menu->x, menu->y, 1.0f, scale, scale, scale, 0, 255, 255, 0,
             128);
    menu->y = (f32)(menu->row_step + menu->y);
    menu->y = menu->y + menu->row_step;
    for (row = 0; row < area->level_count; row++) {
      i32 red;
      i32 green;
      i32 blue;
      if (menu->selected_column - (i32)menu->first_column == col &&
          menu->selected_row - (i32)menu->first_row == row) {
        if (menu_flash != 0) {
          red = MENUFLASH0R;
          green = MENUFLASH0G;
          blue = MENUFLASH0B;
        } else {
          red = MENUFLASH1R;
          green = MENUFLASH1G;
          blue = MENUFLASH1B;
        }
        if (menu_pulsate > 0.0f) {
          red = (i32)(MENUFLASH0R * (f64)menu_pulsate +
                      MENUFLASH1R * (1.0 - menu_pulsate));
          green = (i32)(MENUFLASH0G * (f64)menu_pulsate +
                        MENUFLASH1G * (1.0 - menu_pulsate));
          blue = (i32)(MENUFLASH0B * (f64)menu_pulsate +
                       MENUFLASH1B * (1.0 - menu_pulsate));
        }
      } else {
        red = MENUENTRYR;
        green = MENUENTRYG;
        blue = MENUENTRYB;
      }
      NuStrCpy(text, (char *)LDataList + area->levels[row] * 0x150 + 0x40);
      Text3DEx(text, menu->x, menu->y, 1.0f, scale, scale, scale, 0, red, green,
               blue, 128);
      menu->y = menu->row_step + menu->y;
    }
    menu->x = menu->col_step + menu->x;
  }
}

// FUNCTION: LEGOBATMAN 0x005fcb90
void Unk005fcb90(MENU_s *menu) { DrawGoToArea(menu, 0); }

// FUNCTION: LEGOBATMAN 0x005fcbb0
void Unk005fcbb0(MENU_s *menu) { DrawGoToArea(menu, 1); }

// FUNCTION: LEGOBATMAN 0x005fcbd0
void FUN_005fcbd0(i32 v) {
  AreaSaveView5fcbd0 *save = (AreaSaveView5fcbd0 *)Game_AreaSave;
  if (save != NULL) {
    for (i32 i = 0; i < AREACOUNT; i++) {
      u8 r = ((AreaView5fcbd0 *)ADataList)[i].req7a;
      if (r != 0 && v >= r && save[i].f2 == 0) {
        save[i].f2 = 1;
        save = (AreaSaveView5fcbd0 *)Game_AreaSave;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005fcc30
void Unk_005fcc30(void) {}
