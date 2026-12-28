// gameapi/characters_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "anim_unk.h"
#include "apiobject_load.h"
#include "area_unk.h"
#include "customiser_settings_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gcdata_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct CHARACTERDATA {
  u32 pad0;
  u32 model_flags; // 0x04
  char *dir;       // 0x08
  char *file;      // 0x0c
  u16 pad10[3];
  i16 level_index;  // 0x16
  void *move_fn;    // 0x18
  void *animate_fn; // 0x1c
  void *draw_fn;    // 0x20
  u32 pad24[(0x48 - 0x24) / 4];
} CHARACTERDATA;
struct GAMECHARACTERDATA_s;
typedef struct nugscn_s NUGSCN;
typedef struct CHARSCENE_s {
  NUGSCN *scene;      // 0x00
  NUHSPECIAL special; // 0x04
} CHARSCENE;
struct HOSEMTL_s {
  u8 pad0[0x40];
  u32 attrib_lo : 4; // 0x40
  u32 attrib_4 : 8;
  u32 alpha_mode : 2; // 0x40 bits 12-13
  u32 attrib_14 : 2;  // 0x40 bits 14-15
  u32 attrib_hi : 16;
  u8 pad44[0x54 - 0x44];
  f32 r; // 0x54
  f32 g; // 0x58
  f32 b; // 0x5c
  u8 pad60[0x70 - 0x60];
  f32 alpha; // 0x70
  u16 tid;   // 0x74
};

// GLOBAL: LEGOBATMAN 0x00963c54
i32 g_unk00963c54 = -1;
// GLOBAL: LEGOBATMAN 0x00963c58
char IconPath[64] = "stuff\\icons\\";
// GLOBAL: LEGOBATMAN 0x00963c98
char g_unk00963c98[26] = "stuff\\icons\\icons_all.gsc";
// GLOBAL: LEGOBATMAN 0x00963cc8
i32 drawcharicon_i_panel = -1;
struct CHARACTERMODEL_s;
i32 MakeLayerList_Index(struct CHARACTERMODEL_s *model, i16 *layers, u32 mask);
// GLOBAL: LEGOBATMAN 0x00963cd0
GCDATA g_unk00963cd0 = {
    (void *)MakeLayerList_Index,
    0,
    0,
    {0},
    {0},
    {0.2f, 0.2f, 0.2f, -0.2f},
    -1,
    {0},
    {2.0f, 2.0f, 1.0f, 0.82f},
    {0},
    0x00ff0000,
    {0},
    {2.0f, 2.0f, 1.0f, 0.82f},
    {0},
    0x00ff0000,
    0,
    {0.1f,    0.0f,       1.0f,        2.0f,  3.0f,        0.75f, -5.0f, 0.0f,
     2.0f,    1.0f,       1.0f,        2.0f,  1.0f,        1.0f,  5.0f,  0.0f,
     0.3375f, 1.0471976f, 0.34906587f, 10.0f, -1.8325958f, 0.0f,  6.0f,  3.0f,
     0.5f,    -0.5f,      1.0f,        1.0f,  1.0f,        1.0f,  1.0f},
    0,
    {99.0f, 1.0f, 0.5f},
    {0.0f, 0.0f, 0.0f, 1.0f},
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    {1, 1, 1, 1, 1},
    {0.0f, 2.75f, 5.5f, 0.0f, 0.0f, 0.0f, 10.0f, 5.0f},
    0x204,
    {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
     -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
    0x456,
    -1,
    {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
    {32, 32, 32, 32},
    {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
    -1,
    1,
    {-1, -1, -1},
    -1,
    {-1, -1, -1, -1},
    0,
    {0xff, 0xff, 0xff, 0},
    0xffff};
// GLOBAL: LEGOBATMAN 0x00963fb0
f32 g_unk00963fb0 = 0.03f;
// GLOBAL: LEGOBATMAN 0x00963fb4
i32 g_hoseUseCharTexture = 1;
// GLOBAL: LEGOBATMAN 0x00acb810
static NUGSCN **IconScene = 0;
// GLOBAL: LEGOBATMAN 0x00acb814
HOSEMTL_s *g_hoseMtl = 0;
// GLOBAL: LEGOBATMAN 0x00acb818
HOSEMTL_s *g_hoseMtlTextured = 0;
// GLOBAL: LEGOBATMAN 0x00acb81c
CHARACTERDATA *CDataList = 0;
// GLOBAL: LEGOBATMAN 0x00acb820
i32 CHARCOUNT = 0;
// GLOBAL: LEGOBATMAN 0x00acb824
static CHARSCENE *CharScene_Area = 0;
// GLOBAL: LEGOBATMAN 0x00acb82c
GAMECHARACTERDATA_s *GCDataList = 0;
// GLOBAL: LEGOBATMAN 0x00acb830
u8 *Game_CharacterSave = 0;
// GLOBAL: LEGOBATMAN 0x00acb834
u32 g_unk00acb834 = 0;
// GLOBAL: LEGOBATMAN 0x00acb838
i32 g_unk00acb838 = 0;
// GLOBAL: LEGOBATMAN 0x00acb83c
i32 g_unk00acb83c = 0;
// GLOBAL: LEGOBATMAN 0x00acb840
u32 *g_unk00acb840 = 0;
// GLOBAL: LEGOBATMAN 0x00acb844
i32 g_unk00acb844 = 0;
// GLOBAL: LEGOBATMAN 0x00acb848
CHARVARIANT *CharVariants = 0;
// GLOBAL: LEGOBATMAN 0x00acb84c
i32 CharVariantCount = 0;
// GLOBAL: LEGOBATMAN 0x00acb850
i32 g_unk00acb850 = 0;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0061f0e0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

typedef struct CHARLAYER_s {
  char name[0x18];
  i16 mask_bit;        // 0x18
  i16 hierarchy_layer; // 0x1a
} CHARLAYER;

// FUNCTION: LEGOBATMAN 0x0061f100
void CharacterBitsClear() { memset(g_unk00acb840, 0, 0x2c); }

// FUNCTION: LEGOBATMAN 0x0061f120
void Unk_0061f120(i32 idx) {
  if (idx >= 0 && idx < CHARCOUNT) {
    g_unk00acb840[idx / 32] |= idx & 0x1f;
  }
}

// FUNCTION: LEGOBATMAN 0x0061f150
i32 Unk_0061f150(i32 idx) {
  if (idx >= 0 && idx < CHARCOUNT) {
    if ((g_unk00acb840[idx / 32] & idx) & 0x1f)
      return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0061f190
i32 CharIDFromName(char *name) {
  for (i32 i = 0; i < CHARCOUNT; i++) {
    if (NuStrICmp(CDataList[i].file, name) == 0) {
      return i;
    }
  }

  return -1;
}

// from saga legoapi/characters/core/characters.cpp
// FUNCTION: LEGOBATMAN 0x0061f1e0
CHARACTERDATA *CDataFromName(char *name) {
  for (i32 i = 0; i < CHARCOUNT; i++) {
    if (NuStrICmp(CDataList[i].file, name) == 0)
      return &CDataList[i];
  }
  return NULL;
}

typedef struct ANIMREDIRECT_s {
  char *name;
  i16 animation_id; // 0x04
} ANIMREDIRECT;

typedef struct ANIMLIST_s {
  char *name;       // 0x00
  u32 flags;        // 0x04, 8 = BSA
  i16 animation_id; // 0x08
} ANIMLIST;

// saga legoapi/characters/core/characters.cpp, plus a NULL check; the path
// is built in the last argument here.
// FUNCTION: LEGOBATMAN 0x0061f230
i32 RedirectAnim(char *directory, ANIMREDIRECT *redirects, ANIMLIST *animation,
                 char *path) {
  char *name;

  if (redirects == NULL)
    return 0;
  for (ANIMREDIRECT *redirect = redirects; (name = redirect->name) != NULL;
       ++redirect) {
    if (redirect->animation_id == animation->animation_id &&
        NuStrICmp(name, animation->name) == 0) {
      NuStrCpy(path, directory);
      NuStrCat(path, animation->name);
      animation->flags &= ~8;
      return 1;
    }
  }
  return 0;
}

// from saga legoapi/characters/core/characters.cpp
// FUNCTION: LEGOBATMAN 0x0061f2a0
void CharScenes_Init(VARIPTR *buf, VARIPTR *buf_end) {
  i32 size = CHARCOUNT * sizeof(CHARSCENE);
  CHARSCENE *area = (CHARSCENE *)((buf->addr + 3) & ~3);
  CharScene_Area = area;
  buf->addr = (u32)area + size;
  memset(area, 0, size);
}

extern "C" nugscn_s *NuGScnRead(variptr_u *buf, variptr_u buf_end, char *path);
i32 NuSpecialFind(NUGSCN *scene, NUHSPECIAL *out, char *name, i32 flags);

// Static here (scene in ecx); the Mac name.
// FUNCTION: LEGOBATMAN 0x0061f2d0
static void CharScene_Load(i32 id, CHARSCENE *scene, VARIPTR *buf,
                           VARIPTR buf_end) {
  char path[128];
  NUGSCN *gscn;

  NuSPrintf(path, "chars\\%s\\%s.gsc", CDataList[id].dir, CDataList[id].file);
  gscn = NuGScnRead(buf, buf_end, path);
  scene->scene = gscn;
  if (gscn != NULL)
    NuSpecialFind(gscn, &scene->special, CDataList[id].file, 1);
}

typedef struct CUTSCENESYS_s {
  u8 pad0[8];
  u32 *character_flags; // 0x08, bit per character
} CUTSCENESYS;

typedef struct CSWORLD_s {
  u8 pad0[0x104];
  VARIPTR giz_buffer;     // 0x104
  VARIPTR giz_buffer_end; // 0x108
  u8 pad10c[0x29c4 - 0x10c];
  CHARSCENE *character_scenes; // 0x29c4
  u8 pad29c8[0x2af0 - 0x29c8];
  CUTSCENESYS *cutscene_sys; // 0x2af0
} CSWORLD;

// Batman's form of saga legoapi/characters/core/characters.cpp
// FUNCTION: LEGOBATMAN 0x0061f370
void CharScenes_LevelLoad(CSWORLD *world) {
  for (i32 i = 0; i < CHARCOUNT; i++) {
    world->character_scenes[i].scene = NULL;
    if ((CharScene_Area == NULL || CharScene_Area[i].scene == NULL) &&
        (((GCDATA *)GCDataList)[i].flags144 & 0x400) &&
        world->cutscene_sys != NULL &&
        (world->cutscene_sys->character_flags[i / 32] & (1 << (i & 31))))
      CharScene_Load(i, &world->character_scenes[i], &world->giz_buffer,
                     world->giz_buffer_end);
  }
}

i32 NuSpecialExistsFn(NUHSPECIAL *sp);
i32 NuSpecialDrawAt(NUHSPECIAL *sp, struct numtx_s *mtx);
void NuGScnRemove(nugscn_s *scene);

struct CharSysView {
  char pad0[0x10];
  i32 count;
  char pad14[4];
  char *chars;
};
struct APICHARSYS_s;
// GLOBAL: LEGOBATMAN 0x00a94740
extern APICHARSYS_s *apicharsys;
i32 InModelList(APICHARACTERMODELLIST_s *list, i32 id, i32 *out_index);

// FUNCTION: LEGOBATMAN 0x0061f430
void CharScenes_AreaLoad(u8 *list, VARIPTR *buf, VARIPTR buf_end) {
  if (CharScene_Area == NULL) {
    return;
  }
  for (i32 i = 0; i < ((CharSysView *)apicharsys)->count; i++) {
    i32 id = *(i16 *)(((CharSysView *)apicharsys)->chars + i * 0x6c);
    if (CharScene_Area[id].scene == NULL &&
        (((GCDATA *)GCDataList)[id].flags144 & 0x400)) {
      if (InModelList((APICHARACTERMODELLIST_s *)list, id, &i) != 0 &&
          list[i * 4 + 2] != 0) {
        CharScene_Load(id, &CharScene_Area[id], buf, buf_end);
      }
    }
  }
}

// from saga legoapi/characters/core/characters.cpp
// FUNCTION: LEGOBATMAN 0x0061f4f0
NUHSPECIAL *CharScene_FindHSpecial(struct WORLDINFO_s *world_, i32 id) {
  CSWORLD *world = (CSWORLD *)world_;
  NUHSPECIAL *special;
  if (CharScene_Area != NULL && CharScene_Area[id].scene != NULL) {
    special = &CharScene_Area[id].special;
  } else if (world->character_scenes[id].scene != NULL) {
    special = &world->character_scenes[id].special;
  } else {
    special = NULL;
  }
  if (special != NULL && NuSpecialExistsFn(special) == 0) {
    special = NULL;
  }
  return special;
}

// from saga legoapi/characters/core/characters.cpp
// FUNCTION: LEGOBATMAN 0x0061f540
void CharScene_Draw(CSWORLD *world, i32 id, struct numtx_s *mtx,
                    struct numtx_s *reflection_mtx) {
  NUHSPECIAL *special = CharScene_FindHSpecial((struct WORLDINFO_s *)world, id);
  if (special != NULL) {
    if (mtx != NULL)
      NuSpecialDrawAt(special, mtx);
    if (reflection_mtx != NULL)
      NuSpecialDrawAt(special, reflection_mtx);
  }
}

// FUNCTION: LEGOBATMAN 0x0061f580
void CharScenes_LevelDump(CSWORLD *world) {
  if (world->character_scenes != NULL) {
    for (i32 i = 0; i < CHARCOUNT; i++) {
      if (world->character_scenes[i].scene != NULL)
        NuGScnRemove(world->character_scenes[i].scene);
      world->character_scenes[i].scene = NULL;
    }
  }
}

// from saga legoapi/characters/core/characters.cpp
// FUNCTION: LEGOBATMAN 0x0061f5e0
void CharScenes_AreaDump() {
  CHARSCENE *area = CharScene_Area;
  if (area == NULL)
    return;
  for (i32 i = 0; i < CHARCOUNT; ++i) {
    if (area[i].scene != NULL) {
      NuGScnRemove(area[i].scene);
      area = CharScene_Area;
    }
    area[i].scene = NULL;
  }
}

// from saga legoapi/menus/screens/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x0061f630
void IconScenes_Init(char *path, VARIPTR *buf, VARIPTR *buf_end) {
  i32 size = CHARCOUNT * sizeof(NUGSCN *);
  NUGSCN **table = (NUGSCN **)((buf->addr + 3) & ~3);
  IconScene = table;
  buf->addr = (u32)table + size;
  memset(table, 0, size);

  if (path != NULL && NuStrLen(path) < 0x40)
    NuStrCpy(IconPath, path);
}

// from saga legoapi/menus/screens/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x0061f690
NUGSCN *IconScene_FindById(i32 id) {
  if (id < 0 || id >= CHARCOUNT)
    return NULL;
  return IconScene[id];
}

extern "C" i32 NuMtlSetCurrentRenderPlane(i32 plane);
char *LevelObject_FindNameFromIndex(i32 index);

typedef struct ICONLISTENT_s {
  i16 id;
  u8 enabled; // 0x02
  u8 pad3;
} ICONLISTENT;

typedef struct GSCNIconView_s {
  u8 pad0[0x110];
  u8 *extra; // 0x110, flags dword at +0x74
} GSCNIconView;

// FUNCTION: LEGOBATMAN 0x0061f6b0
void IconScenes_Load(ICONLISTENT *list, i32 unused, VARIPTR *buf_a,
                     VARIPTR *buf_end) {
  char name[96];
  char hat[64];
  char path[256];
  i32 plane;
  i32 id;
  NUGSCN *scene;

  if (list != NULL && IconScene != NULL) {
    plane = NuMtlSetCurrentRenderPlane(0);
    id = list->id;
    while (id != -1) {
      i32 lvl;
      if (IconScene[id] == NULL && list->enabled != 0 &&
          (lvl = CDataList[id].level_index) != -1) {
        memset(((GCDATA *)GCDataList)[id].icon_special, 0, 12);
        NuStrCpy(name, LevelObject_FindNameFromIndex(lvl));
        NuStrCpy(path, IconPath);
        NuStrCat(path, name);
        NuStrCat(path, ".gsc");
        scene = NuGScnRead(buf_a, *buf_end, path);
        IconScene[id] = scene;
        if (scene != NULL) {
          GSCNIconView *view = (GSCNIconView *)scene;
          char *p;
          if (view->extra != NULL)
            *(u32 *)(view->extra + 0x74) |= 0x10;
          char *found = NuStrIStr(name, "icon_");
          p = (found == name) ? name + 5 : name;
          NuStrCpy(hat, "hat_");
          NuStrCat(hat, p);
          NuSpecialFind(IconScene[id],
                        (NUHSPECIAL *)((GCDATA *)GCDataList)[id].icon_special,
                        hat, 1);
        }
      }
      list++;
      id = list->id;
    }
    NuMtlSetCurrentRenderPlane(plane);
  }
}

// saga legoapi/menus/screens/gamemenuall.cpp, plus the icon special reset
// FUNCTION: LEGOBATMAN 0x0061f890
void IconScenes_Dump() {
  if (IconScene == NULL)
    return;
  for (i32 i = 0; i < CHARCOUNT; ++i) {
    if (IconScene[i] != NULL) {
      NuGScnRemove(IconScene[i]);
      IconScene[i] = NULL;
      memset(((GCDATA *)GCDataList)[i].icon_special, 0,
             sizeof(((GCDATA *)GCDataList)[i].icon_special));
    }
  }
}

struct IconDrawWorld {
  u8 pad0[0x2b04];
  u8 *specials; // 0x2b04, 0x10 per special
};
struct IconDrawName {
  u8 pad0[0xc];
  char *text; // 0x0c
};
struct IconObjTab {
  u32 pad0;
  char *name; // 0x04, 8 per entry
};
struct WORLDINFO_s;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
i32 DrawPanel3DObject(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y,
                      f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                      nuhspecial_s *special, i32 rotate_order, f32 alpha);
struct LEVELOBJECT;
// GLOBAL: LEGOBATMAN 0x00aca8dc
extern LEVELOBJECT *ObjTabList;
// GLOBAL: LEGOBATMAN 0x00a958ac
extern nugscn_s *things_scene;
// GLOBAL: LEGOBATMAN 0x009631b4
extern i32 g_unk009631b4;
// GLOBAL: LEGOBATMAN 0x009631b8
extern i32 g_unk009631b8;

// FUNCTION: LEGOBATMAN 0x0061f8f0
void FUN_0061f8f0(i32 id, IconDrawName *name, f32 x, f32 y, f32 z, f32 scale,
                  i32 special_index, f32 alpha_a, f32 alpha_b, i32 draw_icon,
                  NUHSPECIAL *special) {
  NUHSPECIAL local;
  char path[96];
  f32 draw_z;
  f32 draw_z2;
  i32 saved;
  i32 idx;
  NUGSCN *scene;
  IconDrawWorld *world;

  world = (IconDrawWorld *)WorldInfo_CurrentlyActive();
  saved = g_unk00acb844;
  g_unk00acb844 = 0;
  drawcharicon_i_panel = -1;
  if ((IconObjTab *)ObjTabList == 0 || world == 0)
    return;
  if (special_index != -1) {
    if (saved != 0)
      NuSpecialFind(things_scene, &local,
                    ((IconObjTab *)ObjTabList)[special_index].name, 1);
    else
      local = *(NUHSPECIAL *)(world->specials + special_index * 0x10);
    if (NuSpecialExistsFn(&local)) {
      draw_z = z + 1.0;
      DrawPanel3DObject(x, y, draw_z, scale, scale, scale, 0, 0, 0, &local, 0,
                        alpha_b);
    }
  }
  if (draw_icon == 0)
    return;
  if (special != 0 && NuSpecialExistsFn(special) != 0) {
    draw_z = z + 1.0;
    DrawPanel3DObject(x, y, draw_z, scale, scale, scale, 0, 0, 0, special, 0,
                      alpha_a);
  } else {
    if (id == -1) {
      idx = g_unk009631b4;
    } else {
      idx = CDataList[id].level_index;
      if (idx == -1)
        return;
      if (((GCDATA *)GCDataList)[id].movement_type == 0 && idx != g_unk009631b8)
        idx = idx + 1;
    }
    if (idx == -1)
      return;
    if (name != 0 && name->text != 0) {
      scene = IconScene_FindById(id);
      if (scene != 0) {
        NuStrCpy(path, ((IconObjTab *)ObjTabList)[idx].name);
        NuStrCat(path, name->text);
        NuSpecialFind(scene, &local, path, 1);
        goto check;
      }
    }
    if (saved != 0) {
      if (id != -1) {
        scene = IconScene_FindById(id);
        if (scene != 0) {
          NuSpecialFind(scene, &local, ((IconObjTab *)ObjTabList)[idx].name, 1);
          goto check;
        }
      }
      NuSpecialFind(things_scene, &local, ((IconObjTab *)ObjTabList)[idx].name,
                    1);
    } else {
      local = *(NUHSPECIAL *)(world->specials + idx * 0x10);
    }
  check:
    if (NuSpecialExistsFn(&local) == 0)
      return;
    special = &local;
    draw_z2 = z + 1.0;
    DrawPanel3DObject(x, y, draw_z2, scale, scale, scale, 0, 0, 0, special, 0,
                      alpha_a);
  }
}

// from saga legoapi/characters/core/charconfig.cpp
// FUNCTION: LEGOBATMAN 0x0061fc20
i32 LayerFromName(GCDATA *character, char *name) {
  for (i32 i = 0; i < character->layer_count; i++) {
    if (NuStrICmp(name, character->layers[i].name) == 0)
      return character->layers[i].mask_bit;
  }
  return -1;
}

// from saga legoapi/characters/core/charconfig.cpp
// FUNCTION: LEGOBATMAN 0x0061fc90
i32 MakeLayerList_Name(CHARACTERMODEL_s *model, i16 *output, u32 mask) {
  if (model == NULL || output == NULL)
    return 0;
  GCDATA *data = &((GCDATA *)GCDataList)[model->model_id];
  i32 count = 0;
  u32 flag = 1;
  for (i32 bit = 0; bit < 32; ++bit, flag <<= 1) {
    if ((mask & flag) == 0 || bit >= data->layer_count)
      continue;
    i32 layer;
    if (data->layer_lookup != NULL) {
      layer = data->layer_lookup[bit];
    } else {
      for (layer = 0; layer < data->layer_count; ++layer) {
        if (data->layers[layer].mask_bit == bit)
          break;
      }
      if (layer == data->layer_count)
        continue;
    }
    if (layer == -1)
      continue;
    const i16 hierarchy_layer = data->layers[layer].hierarchy_layer;
    if (hierarchy_layer != -1) {
      *output++ = hierarchy_layer;
      ++count;
    }
  }
  return count;
}

// Batman's form of saga legoapi/characters/motion/move.cpp: one loop, every
// test optional.
// FUNCTION: LEGOBATMAN 0x0061fd50
void SetMoveAndAnimateFunctions(u32 model_flag_mask, u32 model_flag_value,
                                u32 game_flag_mask, u32 game_flag_value,
                                i32 movement_type, void *move_function,
                                void *animate_function, void *draw_function) {
  for (i32 i = 0; i < CHARCOUNT; i++) {
    if ((model_flag_mask == 0 ||
         (CDataList[i].model_flags & model_flag_mask) == model_flag_value) &&
        (game_flag_mask == 0 || (((GCDATA *)GCDataList)[i].flags13c &
                                 game_flag_mask) == game_flag_value) &&
        (movement_type == -1 ||
         ((GCDATA *)GCDataList)[i].movement_type == movement_type)) {
      if (move_function != 0)
        CDataList[i].move_fn = move_function;
      if (animate_function != 0)
        CDataList[i].animate_fn = animate_function;
      if (draw_function != 0)
        CDataList[i].draw_fn = draw_function;
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00aca554
extern AREADATA *ADataList;

void *CutScenePlayer_Active(void);

// Batman's form of saga legoapi/items/objects/gameobjects.cpp (two more
// pass-through arguments, an area flag instead of HUB_ADATA); same as the
// Mac's.
// FUNCTION: LEGOBATMAN 0x0061fe10
void GameLoadCharacterModels(APICHARACTERMODELLIST_s *list, i32 append,
                             VARIPTR *buf, VARIPTR *buf_end, i32 area_models,
                             i32 area, void *a, void *b) {
  if (area_models != 0) {
    i32 strip;
    APICHARACTERMODELLIST_s *model;

    if (CutScenePlayer_Active() != 0 && area != -1 &&
        !(ADataList[area].flags & 0x40))
      strip = 1;
    else
      strip = 0;
    for (model = list; model->model_id != -1; model++) {
      if (model->load != 2 && strip)
        model->load = 0;
    }
  }
  APILoadCharacterModels(list, append, buf, *buf_end, area_models, a, b, 1);
}

i32 Collection_Got(i32 id);

// FUNCTION: LEGOBATMAN 0x0061fea0
i32 Ability_InModelList(APICHARACTERMODELLIST_s *list, u32 ability,
                        i32 *index) {
  if (list != NULL) {
    i32 i = 0;
    for (; list->model_id != -1; list++, i++) {
      if ((((GCDATA *)GCDataList)[list->model_id].abilities & ability) ==
              ability &&
          Collection_Got(list->model_id)) {
        if (index != NULL)
          *index = i;
        return 1;
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0061ff20
void CharVariants_Init(CHARVARIANT *variants, i32 count) {
  if (variants != NULL && count > 0) {
    CharVariants = variants;
    CharVariantCount = count;
  }
}

// FUNCTION: LEGOBATMAN 0x0061ff40
i32 CharVariant_Find(char *name) {
  if (CharVariants != NULL) {
    for (i32 i = 0; i < CharVariantCount; i++) {
      if (NuStrICmp(CharVariants[i].name, name) == 0)
        return i;
    }
  }
  return -1;
}

// Inlined into ExtraModels_MakeList, emitted all the same.
// FUNCTION: LEGOBATMAN 0x0061ff90
static i32 IdInList(i32 id, i16 *list, i32 count) {
  for (i32 i = 0; i < count; i++) {
    if (list[i] == id)
      return 1;
  }
  return 0;
}

// Batman's form of the Mac's ExtraModels_MakeList.
// FUNCTION: LEGOBATMAN 0x0061ffc0
void ExtraModels_MakeList(APICHARACTERMODELLIST_s *models, i32 count,
                          EXTRAMODEL *extra, i16 *out, i32 max) {
  i32 n;
  i32 i;
  i16 id;

  if (models == NULL || count < 1 || extra == NULL || out == NULL || max < 2)
    return;
  n = 0;
  while (n < max - 1) {
    if (extra->required == NULL && extra->type == -1)
      break;
    if (extra->list != NULL && (id = *extra->list) != -1 &&
        !IdInList(id, out, n)) {
      if (extra->required != NULL) {
        if (*extra->required != -1) {
          for (i = 0; i < count; i++) {
            if (models[i].model_id == *extra->required) {
              out[n++] = id;
              break;
            }
          }
        }
      } else {
        for (i = 0; i < count; i++) {
          if (((GCDATA *)GCDataList)[models[i].model_id].movement_type ==
              extra->type) {
            out[n++] = id;
            break;
          }
        }
      }
    }
    extra++;
  }
  out[n] = -1;
}

struct GameObject_s;
struct numtl_s;
struct numtx_s;

struct HOSEPART_s {
  u8 pad0[0x9a];
  u8 type; // 0x9a, 5 = hose texture
  u8 pad9b[0xb8 - 0x9b];
  u16 tid; // 0xb8
};

struct HOSEPARTS_s {
  u8 pad0[0xc];
  HOSEPART_s **parts; // 0x0c
  i32 count;          // 0x10
};

struct HOSECHARDATA_s {
  u8 pad0[0x204];
  u8 hose_locator; // 0x204, 0xff = none
};

struct HOSEOBJ_s {
  u8 pad0[0x50];
  struct {
    u8 pad0[4];
    HOSEPARTS_s *parts; // 0x04
  } *p50;               // 0x50
  struct {
    u8 pad0[0x24];
    HOSECHARDATA_s *data; // 0x24
  } *p54;                 // 0x54
  u8 pad58[0xb98 - 0x58];
  u8 locator_mtx[0x11d4 - 0xb98]; // 0xb98
  f32 hose_width;                 // 0x11d4
};

void NuMtlUpdate(numtl_s *mtl);
numtl_s *NuMtlCreate(i32 count);

// same as the Mac's initHose
// FUNCTION: LEGOBATMAN 0x006200e0
void initHose() {
  g_hoseMtl = (HOSEMTL_s *)NuMtlCreate(1);
  g_hoseMtl->r = 1.0f;
  g_hoseMtl->g = 1.0f;
  g_hoseMtl->b = 1.0f;
  g_hoseMtl->alpha_mode = 2;
  g_hoseMtl->attrib_14 = 0;
  g_hoseMtl->alpha = 1.0f;
  g_hoseMtl->attrib_lo = 0;
  NuMtlUpdate((numtl_s *)g_hoseMtl);
  g_hoseMtlTextured = (HOSEMTL_s *)NuMtlCreate(1);
}
extern "C" void NuRndrCurve(f32 *points, i32 count, i32 a, f32 b, f32 c,
                            HOSEMTL_s *material, u32 colour, f32 d);

// FUNCTION: LEGOBATMAN 0x00620160
void DrawHoseEx(HOSECHARDATA_s *data, numtx_s *mtx, HOSEMTL_s *mtl, f32 width) {
  nuvec_s in[4];
  __declspec(align(16)) f32 out[4][4];
  i8 *loc;
  i32 n;
  i32 i;
  if (data != 0 && mtx != 0 && !(width < 1.0f)) {
    if (mtl == 0)
      mtl = g_hoseMtl;
    loc = (i8 *)&data->hose_locator;
    if (loc[0] != -1) {
      n = 0;
      for (i = 0; i < 4; i++) {
        i32 ix = loc[i];
        if (ix != -1) {
          in[n] = *(nuvec_s *)((u8 *)mtx + ix * 0x40 + 0x30);
          n++;
        }
      }
      if (n >= 3) {
        for (i = 0; i < n; i++) {
          nuvec_s *p = &in[i];
          f32 *o = out[i];
          o[0] = p->x;
          o[1] = p->y;
          o[2] = p->z;
          o[3] = 1.0f;
        }
        NuRndrCurve(out[0], n, 3, 10.0f, g_unk00963fb0, mtl, -1, 0.0f);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00620370
void DrawHose(GameObject_s *object) {
  HOSEOBJ_s *obj = (HOSEOBJ_s *)object;
  HOSEMTL_s *mtl = g_hoseMtl;
  if (obj != 0 && obj->p54->data->hose_locator != 0xff) {
    for (i32 i = 0; g_hoseUseCharTexture != 0 && i < obj->p50->parts->count;
         i++) {
      HOSEPART_s *part = obj->p50->parts->parts[i];
      if (part->type == 5) {
        g_hoseMtlTextured->tid = part->tid;
        NuMtlUpdate((numtl_s *)g_hoseMtlTextured);
        mtl = g_hoseMtlTextured;
      }
    }
    DrawHoseEx(obj->p54->data, (numtx_s *)obj->locator_mtx, mtl,
               obj->hose_width);
  }
}

struct CharPlayerView {
  char pad0[0x84];
  i16 a;
  i16 b;
};
struct Unk00acad34;

// FUNCTION: LEGOBATMAN 0x00620410
void CharacterBitsAlloc(u32 *cursor) {
  *cursor = (*cursor + 3) & ~3;
  g_unk00acb840 = (u32 *)*cursor;
  *cursor += 0x2c;
  memset(g_unk00acb840, 0, 0x2c);
}

// FUNCTION: LEGOBATMAN 0x00620440
char *FUN_00620440(u32 mask) {
  i32 i;
  for (i = 0; i < ((CharSysView *)apicharsys)->count; i++) {
    i32 id = *(i16 *)(((CharSysView *)apicharsys)->chars + i * 0x6c);
    if (Collection_Got(id) &&
        (((GCDATA *)GCDataList)[id].abilities & mask) == mask) {
      CharPlayerView *p = (CharPlayerView *)g_obj00acad30.chars;
      if (p == NULL || (id != p->a && id != p->b))
        return ((CharSysView *)apicharsys)->chars + i * 0x6c;
    }
  }
  return NULL;
}

void Move_DEFAULT(struct GameObject_s *object);

// FUNCTION: LEGOBATMAN 0x006204d0
i32 FUN_006204d0(u32 mask, u8 *list, i32 flag) {
  i16 ids[500];
  i32 n = 0;
  CHARACTERDATA *c = CDataList;
  GCDATA *g = (GCDATA *)GCDataList;
  for (i32 i = 0; i < CHARCOUNT; i++, c++, g++) {
    if (list != NULL &&
        InModelList((APICHARACTERMODELLIST_s *)list, i, NULL) != 0)
      continue;
    if (flag != 0 && FUN_00620440(mask) != NULL)
      continue;
    if ((CharPlayerView *)g_obj00acad30.chars != NULL &&
        (i == ((CharPlayerView *)g_obj00acad30.chars)->a ||
         i == ((CharPlayerView *)g_obj00acad30.chars)->b))
      continue;
    if ((void *)c->move_fn == (void *)Move_DEFAULT)
      continue;
    if ((g->abilities & mask) != mask)
      continue;
    if (Collection_Got(i) == 0)
      continue;
    if (n < 500)
      ids[n++] = (i16)i;
  }
  if (n > 0) {
    if (n > 1)
      return ids[qrand() / (0xffff / n + 1)];
    return ids[0];
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x00620640
i32 FUN_00620640(u32 mask, i32 want) {
  i16 ids[500];
  i32 n = 0;
  CHARACTERDATA *c = CDataList;
  GCDATA *g = (GCDATA *)GCDataList;
  for (i32 i = 0; i < CHARCOUNT; i++, c++, g++) {
    CharPlayerView *value4;
    value4 = (CharPlayerView *)g_obj00acad30.chars;
    if (value4 != NULL && (i == value4->a || i == value4->b))
      continue;
    if ((void *)c->move_fn == (void *)Move_DEFAULT)
      continue;
    if ((g->abilities & mask) == mask && Collection_Got(i) != 0 && n < 500)
      ids[n++] = (i16)i;
  }
  if (n > 0) {
    if (n > 1) {
      for (i32 i = 0; i < CHARCOUNT; i++) {
        if (want == ids[i])
          return ids[i];
      }
    }
    return ids[0];
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x00620780
void Unk_00620780(void) {}

// FUNCTION: LEGOBATMAN 0x00620790
void Unk_00620790(void) {}
