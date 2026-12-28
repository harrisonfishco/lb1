// gameapi/unk_0063feb0.cpp: character collection; TU of unknown name, found by
// its header-static copies.

#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "emptystring_unk.h"
#include "fadesys_unk.h"
#include "gameapi_types.h"
#include "timer_unk.h"
#include <string.h>

struct CollectEntry_s {
  i16 id;
  char pad2[0x1c - 2];
};

// GLOBAL: LEGOBATMAN 0x00965954
f32 g_unk00965954 = 0.15f; // icon dx
// GLOBAL: LEGOBATMAN 0x00965958
f32 g_unk00965958 = -0.2f; // icon dy
// GLOBAL: LEGOBATMAN 0x0096595c
f32 g_unk0096595c = 0.6f;
// GLOBAL: LEGOBATMAN 0x00965960
f32 g_unk00965960 = 0.16f; // icon size
// GLOBAL: LEGOBATMAN 0x00965964
f32 g_unk00965964 = -0.5f;
// GLOBAL: LEGOBATMAN 0x00965968
f32 g_unk00965968 = -0.5f;
// GLOBAL: LEGOBATMAN 0x00ad0bf0
i32 g_unk00ad0bf0 = 0;
// GLOBAL: LEGOBATMAN 0x00ad0bf4
static CollectEntry_s *g_unk00ad0bf4 = 0;
// GLOBAL: LEGOBATMAN 0x00ad0bf8
i32 g_unk00ad0bf8 = 0;
// GLOBAL: LEGOBATMAN 0x00ad0bfc
i32 g_unk00ad0bfc = 0;
// GLOBAL: LEGOBATMAN 0x00ad0c00
void *g_unk00ad0c00 = 0;
// GLOBAL: LEGOBATMAN 0x00ad0c04
f32 g_unk00ad0c04 = 0.0f;
// GLOBAL: LEGOBATMAN 0x00ad0c08
f32 g_unk00ad0c08 = 0.0f;

// FUNCTION: LEGOBATMAN 0x0063feb0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0063ff50
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// TCS layout, from saga-pc legoapi/menus/screens/store.h

// TCS layout, from saga-pc legoapi/items/base/collection.h
struct COLLECTION_s {     // size 0x18
  struct COLLECTID *list; // 0x00
  u16 count_x;            // 0x04
  u16 count_y;            // 0x06
  void *unknown_8;        // 0x08
  void *field_c;          // 0x0c
  f32 unknown_10;         // 0x10
  f32 unknown_14;         // 0x14
};
struct GCDataView_s {
  char pad0[0x13c];
  u32 f13c;
  char pad140[0x1c8 - 0x140];
  i16 s1c8;
  char pad1ca[0x240 - 0x1ca];
};
struct GAMECHARACTERDATA_s;
// GLOBAL: LEGOBATMAN 0x00acb82c
extern GAMECHARACTERDATA_s *GCDataList;

// FUNCTION: LEGOBATMAN 0x0063ff70
i32 InCollectList_Index(i32 id, CollectEntry_s *list, i32 count) {
  if (id == -1)
    return -1;
  if (list && list != g_unk00ad0bf4) {
    for (i32 i = 0; i < count; i++) {
      if (list[i].id == id)
        return i;
    }
    return -1;
  }
  if (!g_unk00ad0bf4)
    return -1;
  return ((GCDataView_s *)GCDataList)[id].s1c8;
}

struct CollectCfg_s {
  i16 id;        // 0x00
  u8 type;       // 0x02
  u8 area_index; // 0x03
  i32 price;     // 0x04
  u8 flags;      // 0x08, bit0 debug, bit1 buy, bit2 counts
  u8 pad9;
  u16 gold_bricks;     // 0x0a
  char cheat_code[16]; // 0x0c
};

extern "C" int abs(int);
NUFPAR *NuFParCreate(char *filename);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
i32 CharIDFromName(char *name);
struct AREADATA_s;
AREADATA_s *Area_FindByName(char *name, i32 *indexDest);
void CollectionConfigDiagnostic(void);

// FUNCTION: LEGOBATMAN 0x0063ffe0
void Collection_Configure(char *file, VARIPTR *buffer, VARIPTR *end) {
  NUFPAR *parser = NuFParCreate(file);
  CollectCfg_s *entry;
  i32 area;
  if (parser == 0) {
    ((void (*)(char *, ...))CollectionConfigDiagnostic)(file);
    return;
  }

  entry = (CollectCfg_s *)((buffer->addr + 3) & ~3u);
  buffer->void_ptr = entry;
  g_unk00ad0bf4 = (CollectEntry_s *)entry;
  g_unk00ad0bf0 = 0;
  g_unk00ad0bf8 = 0;

  while (NuFParGetLine(parser) != 0) {
    if (NuFParGetWord(parser) == 0 ||
        NuStrICmp(parser->word_buf, "collect") != 0 ||
        NuFParGetWord(parser) == 0) {
      continue;
    }
    entry->id = (i16)CharIDFromName(parser->word_buf);
    if (entry->id == -1) {
      continue;
    }
    if (InCollectList_Index(entry->id, g_unk00ad0bf4, g_unk00ad0bf0) != -1) {
      ((void (*)(char *, ...))CollectionConfigDiagnostic)(file,
                                                          parser->word_buf);
      continue;
    }

    entry->flags &= 0xf8;
    entry->price = 0;
    entry->gold_bricks = 0;
    entry->type = 0;
    entry->area_index = 0xff;
    entry->cheat_code[0] = '\0';

    while (NuFParGetWord(parser) != 0) {
      if (NuStrICmp(parser->word_buf, "story") == 0) {
        entry->type = 1;
      } else if (NuStrICmp(parser->word_buf, "area_complete") == 0) {
        if (NuFParGetWord(parser) != 0 &&
            Area_FindByName(parser->word_buf, &area) != 0) {
          entry->type = 2;
          entry->area_index = (u8)area;
        }
      } else if (NuStrICmp(parser->word_buf, "supercounter_complete") == 0) {
        entry->type = 0xc;
        entry->area_index = (u8)NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "all_episodes_complete") == 0) {
        entry->type = 3;
      } else if (NuStrICmp(parser->word_buf, "all_hero_episodes_complete") ==
                 0) {
        entry->type = 4;
      } else if (NuStrICmp(parser->word_buf, "any_hero_episode_complete") ==
                 0) {
        entry->type = 5;
      } else if (NuStrICmp(parser->word_buf, "all_villain_episodes_complete") ==
                 0) {
        entry->type = 6;
      } else if (NuStrICmp(parser->word_buf, "any_villain_episode_complete") ==
                 0) {
        entry->type = 7;
      } else if (NuStrICmp(parser->word_buf, "100_percent") == 0) {
        entry->type = 0xb;
      } else if (NuStrICmp(parser->word_buf, "gold_bricks") == 0) {
        entry->type = 0xa;
        entry->gold_bricks = (u16)abs(NuFParGetInt(parser));
      } else if (NuStrICmp(parser->word_buf, "all_minikits_complete") == 0) {
        entry->type = 8;
      } else if (NuStrICmp(parser->word_buf, "minikit") == 0) {
        entry->type = 9;
      } else if (NuStrICmp(parser->word_buf, "buy_in_shop") == 0) {
        entry->flags |= 2;
        entry->price = NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "cheat_code") == 0) {
        if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) == 6) {
          NuStrCpy(entry->cheat_code, parser->word_buf);
          NuStrUpr(entry->cheat_code, entry->cheat_code);
        }
      } else if (NuStrICmp(parser->word_buf, "debug") == 0 ||
                 NuStrICmp(parser->word_buf, "debug_only") == 0) {
        entry->flags |= 1;
      }
    }
    if ((entry->type != 0 || (entry->flags & 2) != 0) && entry->type != 0xb) {
      entry->flags |= 4;
      ++g_unk00ad0bf8;
    }
    if ((entry->flags & 1) == 0) {
      ++entry;
      ++g_unk00ad0bf0;
    }
  }
  NuFParDestroy(parser);
  if (g_unk00ad0bf0 > 0) {
    buffer->void_ptr = entry;
  } else {
    g_unk00ad0bf4 = 0;
    ((void (*)(char *, ...))CollectionConfigDiagnostic)(file);
  }
}

struct Unk640420View {
  CollectEntry_s *list; // 0x00
  u16 count_x;          // 0x04
  u16 count_y;          // 0x06
  void *p8;             // 0x08
  void *pc;             // 0x0c
  f32 f10;              // 0x10
  u16 w14;              // 0x14
  u8 b16;               // 0x16
};

// FUNCTION: LEGOBATMAN 0x00640420
void Collection_Init(void *a, void *b, Unk640420View *c, u16 count, f32 f) {
  i32 i;
  i32 n;
  c->f10 = f;
  c->list = g_unk00ad0bf4;
  c->b16 &= ~1;
  c->count_x = count;
  c->pc = a;
  n = g_unk00ad0bf0;
  c->p8 = b;
  c->count_y = n;
  c->w14 = n;
  for (i = 0; i < c->count_y; i++) {
    ((GCDataView_s *)GCDataList)[c->list[i].id].s1c8 = (u16)i;
  }
}

struct APICHARDATA_s {
  u8 pad0[4];
  u32 model_flags; // 0x04
  u8 pad8[0x48 - 8];
};
struct APICHARSYS_s {
  u8 pad0[0x20];
  APICHARDATA_s *char_data; // 0x20
};
struct CDATA48_s {
  u8 pad0[4];
  u32 model_flags; // 0x04
  u8 pad8[0x48 - 8];
};
extern APICHARSYS_s *apicharsys;
struct CHARACTERDATA;
// GLOBAL: LEGOBATMAN 0x00acb81c
extern CHARACTERDATA *CDataList;
extern i32 CHARCOUNT;

struct UnkCollection4f7920 {
  COLLECTID *list; // 0x00
  u16 columns;     // 0x04
  u16 count;       // 0x06
  void *title;     // 0x08
  char *name;      // 0x0c
  f32 scale;       // 0x10
  u16 unlisted;    // 0x14
  u8 flags;        // 0x16
};

// FUNCTION: LEGOBATMAN 0x006404a0
void FUN_006404a0(char *name, void *title, UnkCollection4f7920 *collection,
                  i32 model_mask, i32 excluded_mask, i32 game_mask,
                  i32 require_buyable, i32 columns, VARIPTR *buffer,
                  VARIPTR *buffer_end, i32 use_all, f32 scale,
                  i32 (*check)(i32)) {
  collection->list = (COLLECTID *)((buffer->addr + 3) & ~3u);
  collection->columns = (u16)columns;
  if (collection->columns < 1) {
    collection->columns = 1;
  }
  collection->count = 0;
  collection->unlisted = 0;
  collection->name = name;
  collection->title = title;
  collection->scale = scale;
  collection->flags &= ~1;
  if (use_all == 0) {
    for (i32 i = 0; i < g_unk00ad0bf0; i++) {
      i32 id = ((COLLECTID *)g_unk00ad0bf4)[i].id;
      if (excluded_mask != 0 &&
          (apicharsys->char_data[id].model_flags & excluded_mask) != 0) {
        continue;
      }
      if (require_buyable != 0 &&
          (((COLLECTID *)g_unk00ad0bf4)[i].can_buy & 2) == 0) {
        continue;
      }
      if (game_mask != 0 &&
          (((GCDataView_s *)GCDataList)[id].f13c & game_mask) != game_mask) {
        continue;
      }
      if (check != 0 && check(id) == 0) {
        continue;
      }
      if (model_mask != 0 && (((CDATA48_s *)CDataList)[id].model_flags &
                              model_mask) != model_mask) {
        continue;
      }
      collection->list[collection->count] = ((COLLECTID *)g_unk00ad0bf4)[i];
      if ((collection->list[collection->count].can_buy & 1) == 0) {
        collection->unlisted++;
      }
      collection->count++;
    }
  } else {
    for (i32 i = 0; i < CHARCOUNT; i++) {
      if (excluded_mask != 0 &&
          (apicharsys->char_data[i].model_flags & excluded_mask) != 0) {
        continue;
      }
      if (game_mask != 0 &&
          (((GCDataView_s *)GCDataList)[i].f13c & game_mask) != game_mask) {
        continue;
      }
      if (model_mask != 0 && (((CDATA48_s *)CDataList)[i].model_flags &
                              model_mask) != model_mask) {
        continue;
      }
      memset(&collection->list[collection->count], 0, sizeof(COLLECTID));
      collection->list[collection->count].id = (i16)i;
      if ((collection->list[collection->count].can_buy & 1) == 0) {
        collection->unlisted++;
      }
      collection->count++;
    }
  }
  buffer->void_ptr = collection->list + collection->count;
}

// from saga-pc legoapi/collection.cpp
// FUNCTION: LEGOBATMAN 0x00640700
void Collection_GetPos(COLLECTION_s *collection, i32 id, float *x, float *y) {
  i32 i;

  for (i = 0; i < collection->count_y; i++) {
    if (collection->list[i].id == id) {
      *x = ((float *)&collection->list[i].cheat_code[8])[0];
      *y = ((float *)&collection->list[i].cheat_code[8])[1];
      return;
    }
  }
}

struct Rec6 {
  char pad0[4];
  u8 b4;
  char pad5;
};
struct CompletionView {
  char pad0[2];
  u8 b2;
};
extern i32 FUN_00648e40(u8 mask, i32 *total);
extern i32 AllMiniKitsDone(char *p, u32 mask);
extern i32 Game_100PercentComplete(void);
// GLOBAL: LEGOBATMAN 0x00aca594
extern AREASAVE_s *Game_AreaSave;
struct STATUSCOLLECT_s;
// GLOBAL: LEGOBATMAN 0x00ab08ac
extern STATUSCOLLECT_s *Game_CompletionSave;
struct SUPERCOUNTER;
extern SUPERCOUNTER *g_unk00ab096c;
extern Rec6 *g_unk00ab09b0;
extern i32 g_unk00ab09b4;

static __forceinline i32 Collection_IsUnlocked(CollectEntry_s *list, i32 idx,
                                               i32 id) {
  i32 total;
  COLLECTID *e;
  if (Game_CharacterSave && (Game_CharacterSave[id] & 2)) {
    return 1;
  }
  e = (COLLECTID *)list + idx;
  switch (e->type) {
  case 0:
    return 1;
  case 2: {
    i32 a = (signed char)e->area_index;
    if (a == -1) {
      return 0;
    }
    if (!Game_AreaSave[a].area_complete) {
      return 0;
    }
    return 1;
  }
  case 12: {
    i32 a = (signed char)e->area_index;
    if (g_unk00ab096c == 0 || g_unk00ab09b0 == 0 || a >= g_unk00ab09b4) {
      return 1;
    }
    return g_unk00ab09b0[a].b4 & 1;
  }
  case 3:
    if (FUN_00648e40(0, &total) != total) {
      return 0;
    }
    return 1;
  case 4:
    if (FUN_00648e40(1, &total) != total) {
      return 0;
    }
    return 1;
  case 5:
    if (FUN_00648e40(1, 0) <= 0) {
      return 0;
    }
    return 1;
  case 6:
    if (FUN_00648e40(2, &total) != total) {
      return 0;
    }
    return 1;
  case 7:
    if (FUN_00648e40(2, 0) <= 0) {
      return 0;
    }
    return 1;
  case 10:
    if ((CompletionView *)Game_CompletionSave == 0) {
      return 0;
    }
    if ((u16)((CompletionView *)Game_CompletionSave)->b2 < e->gold_bricks) {
      return 0;
    }
    return 1;
  case 11:
    return Game_100PercentComplete();
  case 8:
    return AllMiniKitsDone((char *)Game_AreaSave, 0);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00640760
COLLECTID *CollectIDUnlocked(i32 id) {
  i32 idx;
  i32 n;
  CollectEntry_s *list;
  n = g_unk00ad0bf0;
  list = g_unk00ad0bf4;
  idx = InCollectList_Index(id, list, n);
  if (idx != -1 && Collection_IsUnlocked(list, idx, id)) {
    return (COLLECTID *)g_unk00ad0bf4 + idx;
  }
  return 0;
}

i32 AreaFromMiniKitID(i32 minikitId);

#define INLIST006408D0(id)                                                     \
  ((id) == -1 || g_unk00ad0bf4 == 0 ? -1                                       \
                                    : ((GCDataView_s *)GCDataList)[id].s1c8)

// FUNCTION: LEGOBATMAN 0x006408d0
i32 Collection_Got(i32 id) {
  i32 result;
  i32 area;
  if ((((CDATA48_s *)CDataList)[id].model_flags & 0x4000000) &&
      (area = AreaFromMiniKitID(id)) != -1) {
    if (Game_AreaSave == 0 || Game_AreaSave[area].minikit_complete == 0)
      return 0;
    result = 2;
  } else {
    if (Game_CharacterSave != 0 && (Game_CharacterSave[id] & 1) == 0)
      return 0;
    result = 1;
  }
  if (INLIST006408D0(id) == -1)
    return 0;
  return result;
}

// FUNCTION: LEGOBATMAN 0x00640950
i32 FUN_00640950(i32 a, u32 mask) {
  if (g_unk00ad0bf4 == 0) {
    return 0;
  }
  for (i32 i = 0; i < g_unk00ad0bf0; i++) {
    i32 id = *(i16 *)((char *)g_unk00ad0bf4 + i * 0x1c);
    if (a == -1 ||
        *((i8 *)(GCDataView_s *)GCDataList + id * 0x240 + 0x22b) == a) {
      if (mask == 0 ||
          (*(u32 *)((char *)(CDATA48_s *)CDataList + id * 0x48 + 4) & mask) ==
              mask) {
        if (Collection_Got(id) != 0) {
          return 1;
        }
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006409e0
i32 AddToCollection(i32 id) {
  if (id > 0 && id < CHARCOUNT && INLIST006408D0(id) != -1 &&
      Collection_Got(id) == 0) {
    if (Game_CharacterSave != 0) {
      Game_CharacterSave[id] |= 2;
      Game_CharacterSave[id] |= 1;
    }
    return 1;
  }
  return 0;
}

i32 AddToCollection(i32);

// from saga-pc legoapi/collection.cpp
// FUNCTION: LEGOBATMAN 0x00640a50
extern "C" void CollectAllCharacters(i32 only_story) {
  i32 i;

  for (i = 0; i < g_unk00ad0bf0; i++) {
    if (only_story == 0 || ((COLLECTID *)g_unk00ad0bf4)[i].type == 1) {
      AddToCollection(((COLLECTID *)g_unk00ad0bf4)[i].id);
    }
  }
}

struct Unk640aa0List {
  char *entries;
  char pad4[2];
  u16 count;
};

// FUNCTION: LEGOBATMAN 0x00640aa0
i32 FUN_00640aa0(Unk640aa0List *list, u32 mask, u32 value, i16 *out, i32 *first,
                 i32 *second, i32 unused) {
  i32 n = 0;
  if (first != NULL) {
    *first = -1;
  }
  if (second != NULL) {
    *second = -1;
  }
  for (i32 i = 0; i < list->count; i++) {
    i32 id = *(i16 *)(list->entries + i * 0x1c);
    if ((*(u32 *)((char *)(CDATA48_s *)CDataList + id * 0x48 + 4) & mask) ==
            value &&
        Collection_Got(id) != 0) {
      if (out != NULL) {
        out[n] = (i16)id;
      }
      n++;
      if (first != NULL) {
        if (*first == -1) {
          *first = id;
        } else if (second != NULL && *second == -1) {
          *second = id;
        }
      }
    }
  }
  if (out != NULL) {
    out[n] = -1;
  }
  return n;
}

// FUNCTION: LEGOBATMAN 0x00640b60
int DivCeil(int a, int b) {
  int q = a / b;
  if (a % b != 0)
    q++;
  return q;
}
// GLOBAL: LEGOBATMAN 0x009631a8
extern i32 g_unk009631a8; // neutral frame
// GLOBAL: LEGOBATMAN 0x009631ac
extern i32 g_unk009631ac; // green frame
// GLOBAL: LEGOBATMAN 0x009631b0
extern i32 g_unk009631b0; // blue frame
// GLOBAL: LEGOBATMAN 0x00a95ff0
extern TIMER g_unk00a95ff0;
struct OPTIONSSAVE_s;
// GLOBAL: LEGOBATMAN 0x00ab0578
extern OPTIONSSAVE_s *Game_OptionsSave;

struct PC_DEVICE_BACKEND {
  f32 GetActiveAspect();
};
struct CD3DCoreGrab;
// GLOBAL: LEGOBATMAN 0x009d08d0
extern CD3DCoreGrab g_d3dCoreGrab;

struct Unk00640b80Collection {
  COLLECTID *list;
  u16 columns; // 0x04
  u16 count;   // 0x06
  u8 pad8[0x14 - 0x8];
  u16 layout_count; // 0x14
};

struct APICHARACTERMODELLIST_s;
struct IconDrawName;
i32 InModelList(APICHARACTERMODELLIST_s *list, i32 id, i32 *out_index);
float NuFmod(float a, float b);
void FUN_0061f8f0(i32 id, IconDrawName *name, f32 x, f32 y, f32 z, f32 scale,
                  i32 special_index, f32 alpha_a, f32 alpha_b, i32 draw_icon,
                  nuhspecial_s *special);

// from saga-pc legoapi/collection.cpp Collection_Draw
// FUNCTION: LEGOBATMAN 0x00640b80
void Collection_Draw(Unk00640b80Collection *collection, f32 x, f32 y, f32 scale,
                     APICHARACTERMODELLIST_s *models, f32 alpha,
                     i32 hide_selected) {
  f32 dx = g_unk00965954 * scale;
  const f32 dy = g_unk00965958 * scale;
  f32 size = g_unk00965960 * scale;
  i32 saved = g_unk00ad0bfc;
  g_unk00ad0bfc = 0;
  if (collection->list == 0 || FadeSys.fade > 0.0f) {
    return;
  }
  const i32 count = collection->count;
  const i32 columns = collection->columns;
  if (columns <= 0 || count <= 0) {
    return;
  }
  const i32 rows = DivCeil(count, columns);
  const i32 layout_rows = DivCeil(collection->layout_count, columns);
  if ((char *)Game_OptionsSave != 0 && ((char *)Game_OptionsSave)[0xc] != 0) {
    dx = (f32)(1.3333333730697632 /
               (*(PC_DEVICE_BACKEND *)&g_d3dCoreGrab).GetActiveAspect() * dx);
    size = (f32)(size * .875);
  }
  i32 found = 0;
  i32 selected_x[2];
  i32 selected_y[2];
  selected_x[0] = selected_x[1] = -1;
  selected_y[0] = selected_y[1] = -1;
  if (models != 0 && (*(void (*(*))(i16 *ids))&g_unk00ad0c00) != 0) {
    i16 ids[2] = {-1, -1};
    (*(void (*(*))(i16 *ids))&g_unk00ad0c00)(ids);
    if (ids[0] != -1 || ids[1] != -1) {
      for (i32 row = 0; row < rows; ++row) {
        for (i32 col = 0; col < columns; ++col) {
          if (found != 2 && row * columns + col < count) {
            const i16 id = collection->list[row * columns + col].id;
            if (id == ids[0] || id == ids[1]) {
              selected_x[found] = col;
              selected_y[found] = row;
              ++found;
            }
          }
        }
      }
    }
  }
  if (alpha > 1.0f) {
    alpha = 1.0f;
  }
  f32 py = (f32)(y - (layout_rows - 1) * dy * .5);
  const f32 first_x = (f32)(x - (columns - 1) * dx * .5);
  for (i32 row = 0; row < rows; ++row, py += dy) {
    f32 px = first_x;
    for (i32 col = 0; col < columns; ++col, px += dx) {
      const i32 index = row * columns + col;
      if (index < count) {
        COLLECTID *item = &collection->list[index];
        i32 id = item->id;
        item->grid_x = px;
        item->grid_y = py;
        if (!(alpha <= 0.0f)) {
          i32 frame = g_unk009631a8;
          f32 opacity = 1.0f;
          i32 model_index;
          if (models != 0 && InModelList(models, id, &model_index) != 0) {
            if (hide_selected != 0) {
              continue;
            }
            i32 other_model = 0;
            if (model_index == 0) {
              frame = g_unk009631b0;
            } else if (model_index == 1) {
              frame = g_unk009631ac;
            } else {
              other_model = 1;
            }
            if (other_model != 0) {
              opacity = .25f;
            } else {
              opacity = (f32)(NuSinApprox(
                                  (i32)(g_unk00a95ff0.time_elapsed_mod_seconds *
                                        65536.0)) *
                                  .125 +
                              .375);
            }
          }
          if (Collection_Got(id) == 0 || saved != 0) {
            opacity = (f32)(opacity * .25);
            id = -1;
          }
          opacity *= alpha;
          if (opacity > 0.0f) {
            u32 neighbours = 0;
            for (i32 i = 0; i < 2; ++i) {
              if (selected_x[i] != -1 && selected_y[i] != -1) {
                if (col == selected_x[i] &&
                    (row == selected_y[i] - 1 || row == selected_y[i] + 1)) {
                  neighbours |= 1;
                } else if (row == selected_y[i] && (col == selected_x[i] - 1 ||
                                                    col == selected_x[i] + 1)) {
                  neighbours |= 1;
                } else if ((col == selected_x[i] - 1 &&
                            row == selected_y[i] - 1) ||
                           (col == selected_x[i] - 1 &&
                            row == selected_y[i] + 1) ||
                           (col == selected_x[i] + 1 &&
                            row == selected_y[i] - 1) ||
                           (col == selected_x[i] + 1 &&
                            row == selected_y[i] + 1)) {
                  neighbours |= 2;
                } else if (col == selected_x[i] && (row == selected_y[i] - 2 ||
                                                    row == selected_y[i] + 2)) {
                  neighbours |= 4;
                } else if (row == selected_y[i] && (col == selected_x[i] - 2 ||
                                                    col == selected_x[i] + 2)) {
                  neighbours |= 4;
                }
              }
            }
            if ((neighbours & 1) != 0) {
              opacity = (f32)(opacity * .3330000042915344);
            } else if ((neighbours & 2) != 0) {
              opacity = (f32)(opacity * .5);
            } else if ((neighbours & 4) != 0) {
              opacity = (f32)(opacity * .6660000085830688);
            }
            if ((item->can_buy & 1) == 0 ||
                !(NuFmod(g_unk00a95ff0.time_elapsed_mod_seconds, .25f) <
                  0.125f)) {
              FUN_0061f8f0(id, 0, px, py, .002f, size, frame, opacity, opacity,
                           1, 0);
            }
          }
        }
      }
    }
  }
}
