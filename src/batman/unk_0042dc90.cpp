// batman/unk_0042dc90.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

#include "../nu2api/nu3d/nucamera.h"
extern "C" NUCAMERA global_camera;
// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 VehicleArea;
f32 DrawGameObjectsVehicleFarClip = 50.0f;
f32 DrawGameObjectsFarClip = 20.0f;
void NuCameraSet(i32 a);
extern "C" void DrawGameObjectsDraw(i32 a);

// FUNCTION: LEGOBATMAN 0x0042ce40
void DrawGameObjects() {
  const f32 saved_far_clip = global_camera.far_clip_override;
  global_camera.far_clip_override =
      VehicleArea != 0 ? DrawGameObjectsVehicleFarClip : DrawGameObjectsFarClip;
  if (global_camera.far_clip_override > saved_far_clip) {
    global_camera.far_clip_override = saved_far_clip;
  }
  NuCameraSet((i32)&global_camera);
  DrawGameObjectsDraw(0);
  global_camera.far_clip_override = saved_far_clip;
  NuCameraSet((i32)&global_camera);
}

struct GameObject_s;
struct AISYS_s;
struct MISSIONSYS_s;
struct Unk0042Char24 {
  char pad0[0xb0];
  f32 run_speed; // 0xb0
};
struct Unk0042Char {
  char pad0[0x24];
  Unk0042Char24 *game; // 0x24
};
struct Unk0042Obj {
  char pad0[0x54];
  Unk0042Char *character; // 0x54
  u16 f58;
  u16 f5a;
  nuvec_s position; // 0x5c
  nuvec_s velocity; // 0x68
  char pad74[0x80 - 0x74];
  nuvec_s collision_position; // 0x80
  nuvec_s start_position;     // 0x8c
  nuvec_s initial_position;   // 0x98
  char pada4[0x1b4 - 0xa4];
  nuvec_s last_safe_position; // 0x1b4
  char pad1c0[0x1cc - 0x1c0];
  nuvec_s respawn_position; // 0x1cc
  f32 respawn_timer;        // 0x1d8
  char pad1dc[0x1e0 - 0x1dc];
  f32 radius; // 0x1e0
  char pad1e4[0x1f8 - 0x1e4];
  u32 flags1f8;
  u32 flags1fc;
  char pad200[0x246 - 0x200];
  u16 angle; // 0x246
  char pad248[0x254 - 0x248];
  u8 draw_result; // 0x254
  char pad255[0x334 - 0x255];
  i32 area334;
  i32 locator338;
  char pad33c[0x344 - 0x33c];
  u8 area; // 0x344
  char pad345[0x3c8 - 0x345];
  u8 creature_index; // 0x3c8
  char pad3c9[0x444 - 0x3c9];
  i32 creature_set; // 0x444
  char pad448[0x9db - 0x448];
  i8 context; // 0x9db
  char pad9dc[0x9ed - 0x9dc];
  u8 tag_flags; // 0x9ed
  char pad9ee[0x1158 - 0x9ee];
  void *takeover; // 0x1158
  char pad115c[0x128c - 0x115c];
  nuvec_s reset_velocity; // 0x128c
  char pad1298[0x1580 - 0x1298];
  u32 flags1580;
  char pad1584[0x15b0 - 0x1584];
  u16 f15b0;
  char pad15b2[0x1608 - 0x15b2];
  nuvec_s ai_update_position; // 0x1608
};
struct Unk0042Area {
  char pad0[0x7c];
  u32 flags; // 0x7c
};
struct Unk0042World {
  char pad0[0x12c];
  void *level;       // 0x12c
  Unk0042Area *area; // 0x130
  char pad134[4];
  void *debris; // 0x138
  char pad13c[0x2af4 - 0x13c];
  void *rtl_set; // 0x2af4
  char pad2af8[0x2bf8 - 0x2af8];
  AISYS_s *ai_sys; // 0x2bf8
};
// GLOBAL: LEGOBATMAN 0x00960894
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
#define WORLD ((Unk0042World *)WORLD)
// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s v000;
// GLOBAL: LEGOBATMAN 0x00ab3790
nuvec_s plr_lastpos;
// GLOBAL: LEGOBATMAN 0x00ab0894
extern i32 FreePlay;
// GLOBAL: LEGOBATMAN 0x009ca890
void *g_unk009ca890;
// GLOBAL: LEGOBATMAN 0x009364f8
extern u16 g_unk009364f8;

struct MISSIONDATA_s;
MISSIONDATA_s *Mission_Active(MISSIONSYS_s *ms);
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);
struct AISCRIPTPROCESS_s;
i32 AIScriptSetBaseScriptStateByName(AISCRIPTPROCESS_s *process, char *name);
void ResetAICreature(GameObject_s *obj, AISYS_s *sys);
struct ANIMPACKET_s;
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
void AISysGetCharacterPathPos(AISYS_s *system, GameObject_s *obj,
                              struct AIPACKET_s *packet, i32 checks,
                              i32 ground);
void InitSurfaceInfo(GameObject_s *obj);
struct Unk5f8e80View;
i32 SetObjOnSurface(GameObject_s *o, i32 mode);
struct LgoObj;
void LightGameObject(LgoObj *object, void *set);

// FUNCTION: LEGOBATMAN 0x0042ced0
void *ActivateCharacter(char *name, void *pos, i32 has_angle, i32 angle) {
  if (Mission_Active((MISSIONSYS_s *)0) != 0) {
    return 0;
  }
  Unk0042Obj *object;
  if (name != 0 &&
      (object = (Unk0042Obj *)GetNamedGameObject(WORLD->ai_sys, name)) != 0 &&
      (object->flags1fc & 0x1000) == 0 &&
      (FreePlay == 0 || (object->flags1f8 & 0x400) != 0)) {
    if (object->creature_index == 0xff) {
      object->flags1fc |= 0x1000;
      AIScriptSetBaseScriptStateByName(
          (AISCRIPTPROCESS_s *)((char *)object + 0x290), "Base");
    } else {
      ResetAICreature((GameObject_s *)object, WORLD->ai_sys);
      if (WORLD->level == g_unk009ca890 && object->f15b0 == g_unk009364f8) {
        object->context = -1;
        ResetAnimPacket((ANIMPACKET_s *)((char *)object + 8), 1);
      }
    }
    if (has_angle != 0) {
      object->f5a = object->f58 = object->angle = angle;
    }
    if (pos != 0) {
      object->position = *(nuvec_s *)pos;
      AISysGetCharacterPathPos(WORLD->ai_sys, (GameObject_s *)object,
                               (struct AIPACKET_s *)((char *)object + 0x290),
                               0xff, 1);
      object->collision_position = object->position;
      object->initial_position = object->position;
      plr_lastpos = object->collision_position;
      object->start_position = object->collision_position;
      object->respawn_position = object->position;
      object->last_safe_position = object->position;
      object->ai_update_position = object->position;
      object->reset_velocity = v000;
      object->velocity = object->reset_velocity;
      InitSurfaceInfo((GameObject_s *)object);
      SetObjOnSurface((GameObject_s *)object, 0);
    }
    LightGameObject((LgoObj *)object, WORLD->rtl_set);
    return object;
  }
  return 0;
}

struct CharSysModelData {
  char pad0[4];
  u32 model_flags;
  char pad8[0x24 - 8];
  char *game; // 0x24
  char pad28[0x48 - 0x28];
};
struct CharSysSpawnView {
  char pad0[0x1c];
  i16 *char_map;
  CharSysModelData *char_data;
};
struct APICHARSYS_s;
// GLOBAL: LEGOBATMAN 0x00a94740
extern APICHARSYS_s *apicharsys;
GameObject_s *AddGameObject();
int InitCreature(GameObject_s *obj, int idx, int arg);

// FUNCTION: LEGOBATMAN 0x0042d1c0
GameObject_s *FUN_0042d1c0(u32 idx, void *arg) {
  if (idx <= 0x147 && ((CharSysSpawnView *)apicharsys)->char_map[idx] != -1) {
    GameObject_s *obj = AddGameObject();
    if (obj == 0) {
      return 0;
    }
    InitCreature(obj, idx, (int)arg);
    return obj;
  }
  return 0;
}

struct Unk42d220Torpedo {
  u8 count;
};
struct Unk42d220Score {
  i32 coins;
  i32 pad4;
  u16 last_coin; // 8
  char padA[0x10 - 0xa];
};
struct Unk42d220Obj {
  char pad0[0x230];
  f32 view_distance;   // 0x230
  f32 hear_distance;   // 0x234
  f32 max_view_height; // 0x238
  f32 min_view_height; // 0x23c
  char pad240[0x24c - 0x240];
  i8 player_index; // 0x24c
  char pad24d[0x259 - 0x24d];
  u8 object_id; // 0x259
  char pad25a[0x270 - 0x25a];
  i32 awareness;      // 0x270
  i32 seen_opponents; // 0x274
  char pad278[0x364 - 0x278];
  void *nearest_opponent; // 0x364
  char pad368[4];
  void *pending_nearest_opponent; // 0x36c
  f32 pending_nearest_metric;     // 0x370
  void *opponent;                 // 0x374
  char pad378[4];
  void *pending_opponent;      // 0x37c
  f32 pending_opponent_metric; // 0x380
  char pad384[0x420 - 0x384];
  f32 antinode_timer; // 0x420
  char pad424[0x480 - 0x424];
  u32 ai_flags; // 0x480
  char pad484[0xb88 - 0x484];
  Unk42d220Score *score; // 0xb88
  void *fb8c;
  char padb90[4];
  void *fb94;
  char padb98[0x1130 - 0xb98];
  void *batarang; // 0x1130
  char pad1134[0x1144 - 0x1134];
  i32 suit;                  // 0x1144
  void *sock_pos;            // 0x1148
  Unk42d220Torpedo *torpedo; // 0x114c
  char pad1150[0x1278 - 0x1150];
  f32 powerup_time; // 0x1278
  char pad127c[0x130c - 0x127c];
  u32 : 19;
  u32 weapon_out : 1; // 0x130c bit 19
  u32 : 12;
  char pad1310[0x134c - 0x1310];
  char *items; // 0x134c
  char pad1350[0x13c8 - 0x1350];
  void *ai_opponent;   // 0x13c8
  void *last_attacker; // 0x13cc
  void *f13d0;
  void *f13d4;
  void *f13d8;
  f32 alert_timer; // 0x13dc
  char pad13e0[4];
  f32 timer_13e4; // 0x13e4
  char pad13e8[0x140c - 0x13e8];
  u32 portal_flags; // 0x140c
  char pad1410[4];
  u32 flags1414;
  char pad1418[0x1574 - 0x1418];
  i32 attract_count; // 0x1574
  char pad1578[0x1580 - 0x1578];
  u32 flags1580;
  char pad1584[0x15ac - 0x1584];
  u16 helmet; // 0x15ac
  char pad15ae[0x15b0 - 0x15ae];
  i16 id; // 0x15b0
  char pad15b2[0x15c6 - 0x15b2];
  i8 max_hitpoints; // 0x15c6
  u8 hitpoints;     // 0x15c7
  char pad15c8[0x15e8 - 0x15c8];
  void *f15e8;
  void *f15ec;
};
struct Unk42d220Progress {
  i32 coins;
  u16 helmet;        // 4
  u8 active;         // 6
  u8 weapon_out;     // 7
  u8 hitpoints;      // 8
  f32 powerup_time;  // 0xc
  i32 attract_count; // 0x10
};
struct Unk42d220Story {
  u16 model_id;
  u16 pad;
};
extern "C" void *memset(void *dst, int c, unsigned int n);
// GLOBAL: LEGOBATMAN 0x009cb33c
extern i32 netclient;
struct Unk42de40;
struct GameObject_s;
extern GameObject_s *Player[8];
#define PLAYER(i) (((Unk42d220Obj **)Player)[i])
struct Unk0041e150Rec;
// GLOBAL: LEGOBATMAN 0x00ab3658
extern Unk0041e150Rec PlayerProgress[8];
// GLOBAL: LEGOBATMAN 0x00ab3988
extern i32 g_unk00ab3988;
// GLOBAL: LEGOBATMAN 0x00ab398c
i32 UsePlayerList;
// GLOBAL: LEGOBATMAN 0x00ab36f8
i16 PlayerList[8];
// GLOBAL: LEGOBATMAN 0x00aca274
extern i16 Area_PlayerIDList[];
// GLOBAL: LEGOBATMAN 0x009ca960
i32 LevelChangesInArea;
struct APICHARACTERMODELLIST_s;
// GLOBAL: LEGOBATMAN 0x00aca288
extern APICHARACTERMODELLIST_s Area_StoryModelList[];
// GLOBAL: LEGOBATMAN 0x009629c4
extern i32 g_unk009629c4;
// GLOBAL: LEGOBATMAN 0x00aca34c
extern i32 g_unk00aca34c;
// GLOBAL: LEGOBATMAN 0x00ab37a0
char g_unk00ab37a0[8][0x38];
struct Group40d5f0;
// GLOBAL: LEGOBATMAN 0x009be678
extern Group40d5f0 DAT_009be678[8];
// GLOBAL: LEGOBATMAN 0x009c5880
extern u32 g_unk009c5880[8];
// GLOBAL: LEGOBATMAN 0x009cdd08
extern u8 g_unk009cdd08[8];
// GLOBAL: LEGOBATMAN 0x009c594c
Unk42d220Score g_unk009c594c[2];
// GLOBAL: LEGOBATMAN 0x009631f0
extern u16 g_unk009631f0;
// GLOBAL: LEGOBATMAN 0x009c62d8
extern char g_unk009c62d8[][0x630];
// GLOBAL: LEGOBATMAN 0x009bf2f8
extern u32 g_unk009bf2f8[];
struct SuitRouteList;
// GLOBAL: LEGOBATMAN 0x00965a14
extern SuitRouteList *g_itemTable;
i32 InitCreature(GameObject_s *object, i32 id, i32 parameter);
void FUN_004b8eb0(GameObject_s *go);
struct Unk4d9290;
void FUN_004d9290(GameObject_s *o);
struct TORPEDOPACKET_s;
struct TORPEDOPACKET *GetTorpedoPacket(void);
i32 GetMaxHitPoints(GameObject_s *obj);
void SetHitPoints(GameObject_s *obj, i32 hp);
void RememberPlayerIDs(i32 a, i32 b, i32 c);
void SetPlayerControl(GameObject_s *object, i32 on);

// FUNCTION: LEGOBATMAN 0x0042d220
void Players_Init() {
  i16 *list;
  i32 index;
  memset(Player, 0, sizeof(Player));
  if (netclient != 0) {
    return;
  }
  g_unk00ab3988 = 0;
  if ((*((u8 *)WORLD->level + 0x64) & 2) != 0) {
    if (FreePlay == 0 &&
        (WORLD->area == 0 || (WORLD->area->flags & 0x40) == 0)) {
      if (UsePlayerList == 1) {
        list = PlayerList;
        if (PlayerList[0] != -1) {
          if (((CharSysSpawnView *)apicharsys)->char_map[PlayerList[0]] == -1) {
            list = Area_PlayerIDList;
          } else if (PlayerList[1] != -1 &&
                     ((CharSysSpawnView *)apicharsys)
                             ->char_map[PlayerList[1]] == -1) {
            list = Area_PlayerIDList;
          }
        }
      } else {
        list = Area_PlayerIDList;
      }
    } else {
      list = PlayerList;
    }
    if (LevelChangesInArea == 0 && UsePlayerList != 0 &&
        ((Unk42d220Progress *)PlayerProgress)[0].active == 0 &&
        ((Unk42d220Progress *)PlayerProgress)[1].active != 0 && FreePlay == 0 &&
        (WORLD->area->flags & 5) == 1 && list[0] != -1 &&
        (u16)list[0] == ((Unk42d220Story *)Area_StoryModelList)[0].model_id &&
        list[1] != -1 &&
        (u16)list[1] == ((Unk42d220Story *)Area_StoryModelList)[1].model_id &&
        list[0] != list[1]) {
      i16 first = list[0];
      list[0] = list[1];
      list[1] = first;
    }
    for (index = 0; list[index] != -1 && index < 8; ++index) {
      i32 id = list[index];
      if ((u32)id > 0x147 ||
          ((CharSysSpawnView *)apicharsys)->char_map[id] == -1) {
        continue;
      }
      Unk42d220Obj *object = (Unk42d220Obj *)AddGameObject();
      if (object == 0) {
        continue;
      }
      InitCreature((GameObject_s *)object, id, 1);
      FUN_004b8eb0((GameObject_s *)object);
      FUN_004d9290((GameObject_s *)object);
      PLAYER(g_unk00ab3988) = object;
      object->batarang = g_unk00ab37a0[g_unk00ab3988];
      PLAYER(g_unk00ab3988)->player_index = (i8)g_unk00ab3988;
      PLAYER(g_unk00ab3988)->sock_pos =
          ((char (*)[0x190])DAT_009be678)[g_unk00ab3988];
      PLAYER(g_unk00ab3988)->torpedo = (Unk42d220Torpedo *)GetTorpedoPacket();
      ++g_unk00ab3988;
      object->flags1580 |= 1;
      object->max_hitpoints = GetMaxHitPoints((GameObject_s *)object);
      object->attract_count = 0;
      if (UsePlayerList != 0) {
        SetPlayerControl(
            (GameObject_s *)object,
            ((Unk42d220Progress *)PlayerProgress)[object->player_index].active);
        if (g_unk009629c4 != g_unk00aca34c) {
          object->weapon_out = 0;
          object->helmet = 0;
        } else if (UsePlayerList == 1) {
          object->weapon_out =
              ((Unk42d220Progress *)PlayerProgress)[object->player_index]
                  .weapon_out;
          SetHitPoints(
              (GameObject_s *)object,
              ((Unk42d220Progress *)PlayerProgress)[object->player_index]
                  .hitpoints);
          i32 slot = object->player_index;
          object->attract_count =
              ((Unk42d220Progress *)PlayerProgress)[slot].attract_count;
          object->helmet = ((Unk42d220Progress *)PlayerProgress)[slot].helmet;
          object->powerup_time =
              ((Unk42d220Progress *)PlayerProgress)[slot].powerup_time;
          object->suit = g_unk009c5880[slot];
          if (object->torpedo != 0) {
            object->torpedo->count = g_unk009cdd08[slot];
          }
        }
      } else {
        if (object->object_id == 0) {
          SetPlayerControl((GameObject_s *)object, 1);
        } else {
          SetPlayerControl((GameObject_s *)object, 0);
        }
        ((Unk42d220Progress *)PlayerProgress)[object->object_id].hitpoints =
            object->hitpoints;
        object->helmet = 0;
      }
      object->view_distance = *(
          f32 *)(((CharSysSpawnView *)apicharsys)->char_data[object->id].game +
                 0xf8);
      object->hear_distance = *(
          f32 *)(((CharSysSpawnView *)apicharsys)->char_data[object->id].game +
                 0xfc);
      object->max_view_height = *(
          f32 *)(((CharSysSpawnView *)apicharsys)->char_data[object->id].game +
                 0x100);
      object->min_view_height = *(
          f32 *)(((CharSysSpawnView *)apicharsys)->char_data[object->id].game +
                 0x104);
      object->ai_flags &= ~0x5000u;
      object->portal_flags &= ~0x801fu;
      object->flags1414 |= 0x200;
      object->pending_nearest_metric = 1.0e9f;
      object->pending_opponent_metric = 1.0e9f;
      object->nearest_opponent = 0;
      object->pending_nearest_opponent = 0;
      object->opponent = 0;
      object->pending_opponent = 0;
      object->alert_timer = 0.0f;
      object->antinode_timer = 0.0f;
      object->awareness = 0;
      object->seen_opponents = 0;
      object->ai_opponent = 0;
      object->last_attacker = 0;
      object->f15e8 = 0;
      object->f15ec = 0;
      object->f13d8 = 0;
      object->f13d0 = 0;
      object->f13d4 = 0;
      object->timer_13e4 = 0.0f;
    }
  }
  UsePlayerList = 0;
  for (index = 0; index < 2; ++index) {
    if (PLAYER(index) != 0) {
      PLAYER(index)->score = &g_unk009c594c[index];
      PLAYER(index)->score->last_coin = g_unk009631f0;
      if (g_unk009629c4 == g_unk00aca34c) {
        PLAYER(index)->score->coins =
            ((Unk42d220Progress *)PlayerProgress)[index].coins;
      } else {
        PLAYER(index)->score->coins = 0;
      }
      PLAYER(index)->fb8c = g_unk009c62d8[index];
      PLAYER(index)->fb94 = ((char (*)[0x840])g_unk009bf2f8)[index];
    }
  }
  if ((char *)g_itemTable != 0) {
    for (index = 0; index < 2; ++index) {
      if (PLAYER(index) != 0) {
        PLAYER(index)->items = (char *)g_itemTable + 8 + index * 0x500;
      }
    }
  }
  RememberPlayerIDs(0, PLAYER(0) != 0 ? PLAYER(0)->id : -1,
                    PLAYER(1) != 0 ? PLAYER(1)->id : -1);
}

struct AICREATURE_s {
  char pad0[0x50];
  i16 type; // 0x50
  char pad52[2];
  u8 count;        // 0x54
  u8 count_across; // 0x55
  u8 area;         // 0x56
  u8 pad57;
  u32 active_mask; // 0x58
  f32 x_spacing;   // 0x5c
  f32 z_spacing;   // 0x60
  char pad64[0x78 - 0x64];
  i32 locator;         // 0x78
  i32 respawn_locator; // 0x7c
  i32 set;             // 0x80
  char pad84[0x90 - 0x84];
  f32 start_stagger; // 0x90
  char pad94[0xa8 - 0x94];
};
struct Unk0042AiSys {
  char pad0[0x220];
  i32 creature_count;      // 0x220
  AICREATURE_s *creatures; // 0x224
  char pad228[0x1692 - 0x228];
  i16 reset_flags; // 0x1692
};
// GLOBAL: LEGOBATMAN 0x009cac1c
i32 g_unk009cac1c;
struct Slot006a7200;
struct AIGROUP_s;
struct Unk_AIPacketObj;
typedef Unk_AIPacketObj APIOBJECT_s;
Slot006a7200 *FUN_006a7200(char *obj, i32 type, f32 a, f32 b, f32 c);
void AddToAIGroup(AIGROUP_s *group, APIOBJECT_s *object);

// FUNCTION: LEGOBATMAN 0x0042d990
void InitAICreatures(AISYS_s *system_) {
  Unk0042AiSys *system = (Unk0042AiSys *)system_;
  if (g_unk009cac1c != 0 || Mission_Active((MISSIONSYS_s *)0) != 0 ||
      netclient != 0 || system == 0) {
    return;
  }
  for (i32 i = 0; i < system->creature_count; ++i) {
    AICREATURE_s *creature = &system->creatures[i];
    Slot006a7200 *group = 0;
    for (i32 member = 0; member < creature->count; ++member) {
      if (((u64)creature->active_mask & ((u64)1 << member)) == 0) {
        continue;
      }
      i32 type = creature->type;
      if ((u32)type > 0x147 ||
          ((CharSysSpawnView *)apicharsys)->char_map[type] == -1) {
        continue;
      }
      Unk0042Obj *object = (Unk0042Obj *)AddGameObject();
      if (object == 0) {
        continue;
      }
      InitCreature((GameObject_s *)object, type, 1);
      object->flags1f8 |= 0x400;
      object->flags1fc &= ~0x1000;
      if (WORLD->area != 0 && (WORLD->area->flags & 0x8000) != 0) {
        u32 model_flags = ((CharSysSpawnView *)apicharsys)
                              ->char_data[creature->type]
                              .model_flags;
        if ((model_flags & 0x200) != 0) {
          object->flags1f8 |= 4;
        } else if ((model_flags & 4) == 0) {
          object->flags1f8 |= 1;
        }
      } else {
        u32 model_flags = ((CharSysSpawnView *)apicharsys)
                              ->char_data[creature->type]
                              .model_flags;
        if ((model_flags & 0x200) != 0) {
          object->flags1f8 |= 4;
        } else if ((model_flags & 4) != 0) {
          object->flags1f8 |= 1;
        }
      }
      object->flags1580 |= 1;
      if ((((CharSysSpawnView *)apicharsys)
               ->char_data[creature->type]
               .model_flags &
           0x1000) != 0) {
        object->flags1580 |= 4;
      }
      object->creature_index = (u8)i;
      if (member == 0 && creature->count > 1 &&
          creature->start_stagger == 0.0f) {
        group = FUN_006a7200((char *)system, creature->count_across,
                             creature->x_spacing, creature->z_spacing,
                             object->character->game->run_speed);
      }
      if (group != 0) {
        AddToAIGroup((AIGROUP_s *)group, (APIOBJECT_s *)object);
      }
      object->area334 = creature->locator;
      object->locator338 = creature->respawn_locator;
      object->creature_set = creature->set;
      object->area = creature->area;
    }
  }
  system->reset_flags &= ~1;
}

// FUNCTION: LEGOBATMAN 0x0042dc90
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0042dd50
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0042dd70
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0042dc90(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

#include "../nu2api/numath/nuvec.h"
struct Unk42de40Flags {
  int pad0;
  unsigned int flags;
};
struct Unk42de40 {
  char pad0[0x54];
  Unk42de40Flags *fl;
  char pad58[4];
  nuvec_s pos;
  f32 f68;
  f32 f6c;
  char pad70[0x24d - 0x70];
  char f24d;
  char pad24e[0x98c - 0x24e];
  f32 timer;
  char pad990[8];
  f32 limit;
  char pad99c[0x9db - 0x99c];
  unsigned char type;
};
extern f32 FRAMETIME;
struct JObj;
// GLOBAL: LEGOBATMAN 0x00ab3964
JObj *g_ab3964;

struct Unk42ddb0Fl {
  u32 f0;
  u32 f4;
};
struct Unk42ddb0 {
  u32 f0;
  u32 f4;
  u32 f8;
  char pad0[0x54 - 0xc];
  Unk42ddb0Fl *f54;
  char pad1[0x98c - 0x58];
  f32 f98c;
  char pad2[0x998 - 0x990];
  f32 f998;
  char pad3[0x9d0 - 0x99c];
  u16 f9d0;
  char pad4[0x9db - 0x9d2];
  u8 f9db;
};
i32 CurrentAnim(ANIMPACKET_s *packet);

struct Unk_0042dda0_s {
  u8 unk_00[0x30];
  i32 value; // 0x30
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0042dda0
i32 Unk_0042dda0_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x0042ddb0
// (takes the object in eax, as called by 0x42e500)
static __declspec(noinline) void FUN_0042ddb0(Unk42ddb0 *o) {
  Unk42ddb0Fl *fl = o->f54;
  o->f9db = 0x23;
  if (fl->f4 & 0x2000)
    o->f9d0 = 1;
  else
    o->f9d0 = 5;
  o->f98c = 0.0f;
  o->f998 = 0.5f;
}

// FUNCTION: LEGOBATMAN 0x0042de00
static void FUN_0042de00(Unk42ddb0 *o) {
  o->f9db = 0x24;
  i32 anim = CurrentAnim((ANIMPACKET_s *)&o->f8);
  o->f98c = 0.0f;
  o->f998 = 0.5f;
  o->f9d0 = (u16)anim;
}

// FUNCTION: LEGOBATMAN 0x0042de40
void DropInOutCode(Unk42de40 *o) {
  if (o->type == 0x23 || o->type == 0x24) {
    o->timer = o->timer + FRAMETIME;
    if (o->timer >= o->limit) {
      if (o->type == 0x24) {
        Unk42de40 *p = (Unk42de40 *)Player[0];
        if (o == p)
          p = (Unk42de40 *)g_ab3964;
        o->pos = p->pos;
      }
      o->type = 0xff;
      if (!(o->fl->flags & 0x2000)) {
        o->f6c = -0.1f;
        o->f24d = 0;
      }
    }
  }
}

struct Unk42e480 {
  char pad0[0x98c];
  f32 a;
  char pad1[0x998 - 0x990];
  f32 b;
  char pad2[0x9db - 0x99c];
  char kind;
};

struct Unk42def0Fl {
  char pad0[0xbc];
  f32 f_bc;
};
struct Unk42def0Mid {
  char pad0[0x24];
  Unk42def0Fl *p24;
};
struct Unk42def0B {
  char pad0[0x54];
  Unk42def0Mid *f54;
  char pad1[0x9db - 0x58];
  u8 f9db;
};
struct Unk42def0A {
  char pad0[0x1fc];
  u32 f1fc;
};
struct Unk42def0C {
  char pad0[0x24d];
  u8 f24d;
  char pad1[0x9ed - 0x24e];
  u8 f9ed;
  char pad2[0x131c - 0x9ee];
  u8 f131c;
  char pad3[0x140c - 0x131d];
  u32 f140c;
};
i32 TagCharacter(char *a, char *b, i32 c);

// from saga-pc legogame/dropinout.cpp
// FUNCTION: LEGOBATMAN 0x0042dfc0
i32 GetNumLocalPlayers(void) {
  i32 count = 0;
  if (Player[0] != 0 && (((Unk42def0A *)Player[0])->f1fc & 0x80)) {
    count = 1;
  }
  if (Player[1] != 0 && (((Unk42def0A *)Player[1])->f1fc & 0x80)) {
    count++;
  }
  return count < 0 ? 0 : count;
}

// FUNCTION: LEGOBATMAN 0x0042def0
void FUN_0042def0() {
  Unk42de40 **a = (Unk42de40 **)Player;
  for (i32 ii = 0; ii < 2; ii++) {
    Unk42de40 **i = (Unk42de40 **)&Player[ii];
    if (*i != 0 && !(((Unk42def0A *)*i)->f1fc & 0x1000)) {
      for (i32 jj = 2; jj < 8; jj++) {
        Unk42de40 *o = (Unk42de40 *)Player[jj];
        if (o != 0 && !(((Unk42def0C *)o)->f9ed & 2) &&
            !(((Unk42def0C *)o)->f140c & 0x40000000) &&
            ((Unk42def0B *)o)->f9db != 0x24 &&
            ((Unk42def0B *)o)->f9db != 0x1f) {
          if (((Unk42def0C *)o)->f24d != 0 ||
              (((Unk42def0C *)o)->f131c == 1 &&
               (((Unk42def0B *)o)->f54->p24->f_bc > 0.0f))) {
            TagCharacter((char *)(*i), (char *)o, 1);
          }
        }
      }
    }
  }
}

struct CHARCONTEXTINFO {
  char pad0[8];
  u64 flags; // 0x08
};
// GLOBAL: LEGOBATMAN 0x0094176c
struct CHARCONTEXTINFO_s;
extern CHARCONTEXTINFO_s *CInfo;
// GLOBAL: LEGOBATMAN 0x00936b74
i32 g_unk00936b74 = 3;
// GLOBAL: LEGOBATMAN 0x00936b78
i32 g_unk00936b78 = 1;
// GLOBAL: LEGOBATMAN 0x00ad1178
extern i32 Arcade;
// GLOBAL: LEGOBATMAN 0x00ab3980
extern GameObject_s *player;
// GLOBAL: LEGOBATMAN 0x00966620
extern i32 g_unk00966620;
extern numtx_s numtx_identity;
extern i32 g_unk00ab0938;
i32 NuCameraClipTestSphere(nuvec_s *v, f32 r, numtx_s *m);
void ResetPlayerMoves(GameObject_s *object);
void Player_ClearContext(GameObject_s *object, i32 mode);
void Player_ResetContexts(GameObject_s *object);
void GameObjectOrigin(GameObject_s *object);
i32 AddGameDebris(struct APIDEBRISSYS_s *system, i32 type, nuvec_s *position);

// FUNCTION: LEGOBATMAN 0x0042e010
i32 FUN_0042e010(Unk0042Obj *object) {
  if (FreePlay != 0 && g_unk00936b74 >= 2 &&
      (VehicleArea == 0 || g_unk00ab0938 == 0) &&
      (Arcade != 0 || g_unk00936b78 != 0) && object->takeover == 0 &&
      (((CHARCONTEXTINFO *)CInfo)[object->context].flags & 0x8000) == 0 &&
      object->context != 0x2b && object->draw_result == 0 &&
      (object->tag_flags & 2) == 0) {
    nuvec_s position = ((Unk0042Obj *)player)->last_safe_position;
    if (position.x == ((Unk0042Obj *)player)->position.x &&
        position.y == ((Unk0042Obj *)player)->position.y &&
        position.z == ((Unk0042Obj *)player)->position.z) {
      position.z = (f32)((f64)position.z + (f64)0.01f);
    }
    if (NuCameraClipTestSphere(&position, object->radius, &numtx_identity) ==
        0) {
      ResetPlayerMoves((GameObject_s *)object);
      Player_ClearContext((GameObject_s *)object, 1);
      Player_ResetContexts((GameObject_s *)object);
      object->start_position = position;
      object->position = position;
      object->velocity = v000;
      object->angle = ((Unk0042Obj *)player)->angle;
      ResetPlayerMoves((GameObject_s *)object);
      object->respawn_timer = 0.0f;
      InitSurfaceInfo((GameObject_s *)object);
      SetObjOnSurface((GameObject_s *)object, 1);
      GameObjectOrigin((GameObject_s *)object);
      AddGameDebris((struct APIDEBRISSYS_s *)WORLD->debris, g_unk00966620,
                    &object->collision_position);
      return 1;
    }
  }
  return 0;
}

#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/gamepads_unk.h"
struct Unk42e280Slot {
  u8 b0;
  u8 pad[19];
};
struct Unk42e280Obj {
  char pad0[0x54];
  void *f54;
  char pad1[0x80 - 0x58];
  nuvec_s pos80;
  char pad2[0x257 - 0x8c];
  u8 f257;
  char pad3[0x9db - 0x258];
  u8 f9db;
  char pad4[0x112c - 0x9dc];
  GAMEPAD_s *f112c;
  char pad5[0x1278 - 0x1130];
  f32 f1278;
  char pad6[0x1304 - 0x127c];
  i16 f1304;
  i16 f1306;
  i16 f1308;
  char pad7[0x15c6 - 0x130a];
  u8 f15c6;
  u8 f15c7;
};

struct Unk14;
extern Unk14 g_unk00ab3660[8];
// GLOBAL: LEGOBATMAN 0x00aca818
extern u8 MissionPacket[2];
extern i32 g_unk00ab0938;
void NuPadSetStatus(int slot, int state);
extern void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags,
                              i32 volume);
void ReleaseTakeOver(GameObject_s *obj, i32 a);
void ReleaseEat(GameObject_s *o_);
void FUN_0041db30(GameObject_s *obj, void *unused);

void FUN_0041e4f0(char *obj);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
void ResumeGame(i32 play_sound);
extern i32 Unk_00499190(void);

// FUNCTION: LEGOBATMAN 0x0042e280
void FUN_0042e280(i32 player, i32 resume, i32 quiet, i32 unused) {
  Unk42e280Obj *o = (Unk42e280Obj *)Player[player];
  if (o != 0) {
    if (quiet == 0) {
      NuPadSetStatus(o->f112c - GamePad, 0);
      GameAudio_PlaySfx(0x30, &o->pos80, 0, 0);
    }
    ReleaseTakeOver((GameObject_s *)o, 1);
    i32 a = o->f1306;
    i32 b = o->f1304;
    i32 c = o->f1308;
    ReleaseEat((GameObject_s *)o);
    if (VehicleArea != 0 && g_unk00ab0938 != 0) {
      FUN_0041db30((GameObject_s *)o, o->f54);
      o->f1306 = a;
      o->f1304 = b;
      o->f1308 = c;
    }
    SetPlayerControl((GameObject_s *)o, 0);
    FUN_0041e4f0((char *)o);
    if (VehicleArea != 0 && g_unk00ab0938 != 0) {
      FUN_0042de00((Unk42ddb0 *)o);
    }
    if (o->f257 == 0 && o->f9db != 0x2b) {
      ((Unk42e280Slot *)g_unk00ab3660)[player].b0 = o->f15c7;
    } else {
      ((Unk42e280Slot *)g_unk00ab3660)[player].b0 = o->f15c6;
    }
    o->f1278 = 0.0f;
    if (VehicleArea != 0 && g_unk00ab0938 != 0) {
      GameCam_Blend(GameCam, 0.5f, 0.0f, 1);
    } else {
      GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
    }
    if (resume != 0) {
      ResumeGame(1);
    }
    if (Unk_00499190() != 0) {
      MissionPacket[player] = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0042e480
f32 FUN_0042e480(Unk42e480 *o) {
  if (o->kind == 0x23) {
    return NuSinApprox((i32)(o->a / o->b * 16384.0));
  }
  if (o->kind == 0x24) {
    return NuSinApprox(0x4000 - (i32)(o->a / o->b * -16384.0));
  }
  return 1.0f;
}

struct Unk42e500Obj {
  char pad0[0x54];
  Unk42def0Mid *f54;
  char pad1[0x80 - 0x58];
  nuvec_s pos80;
  char pad2[0x1fc - 0x8c];
  union {
    u32 flags1fc;
    u8 b1fc;
    struct {
      u32 : 7;
      u32 active : 1;
    };
  };
  char pad3[0x24d - 0x200];
  u8 f24d;
  char pad4[0x254 - 0x24e];
  u8 f254;
  char pad5[0x257 - 0x255];
  u8 f257;
  char pad6[0x9db - 0x258];
  u8 context;
  char pad7[0x9ed - 0x9dc];
  u8 tag_flags;
  char pad8[0x10f0 - 0x9ee];
  f32 screen_x; // 0x10f0
  f32 screen_y;
  f32 screen_z;
  char pad9[0x120c - 0x10fc];
  f32 f120c;
  char pad10[0x1234 - 0x1210];
  f32 f1234;
  f32 keep_time; // 0x1238
  char pad11[0x131c - 0x123c];
  u8 f131c;
  char pad12[0x13fc - 0x131d];
  f32 f13fc;
  f32 f1400;
  char pad13[0x140c - 0x1404];
  u32 flags140c;
  u32 flags1410;
};
struct Unk42def0Fl148 {
  char pad0[0x148];
  u32 flags148;
};
#include "../gameapi/timer_unk.h"
struct menu_s;
struct Unk486120View;
struct Obj0040f450;
class SecurityCamera {
public:
  static i32 AllowPlayerDropOut();
};

// GLOBAL: LEGOBATMAN 0x009cae58
extern i32 g_unk009cae58;
// GLOBAL: LEGOBATMAN 0x00ab093c
extern i32 Paused;
// GLOBAL: LEGOBATMAN 0x009c600c
extern f32 drop_back_in_timer;
// GLOBAL: LEGOBATMAN 0x00936c58
u8 g_unk00936c58[2] = {5, 5};
// GLOBAL: LEGOBATMAN 0x00936c5c
i16 g_unk00936c5c[2] = {-1, -1};
// GLOBAL: LEGOBATMAN 0x00936b7c
i8 DropInPendingPlayer = -1;
// GLOBAL: LEGOBATMAN 0x00936b7d
i8 DropInConfigurationPlayer = -1;
// GLOBAL: LEGOBATMAN 0x009c5828
extern i32 MiniCutCam;

// GLOBAL: LEGOBATMAN 0x00acb714
extern i32 CUTSTOPGAME;
// GLOBAL: LEGOBATMAN 0x00acb7b4
extern i32 g_unk00acb7b4;
// GLOBAL: LEGOBATMAN 0x00a97d9c
extern i32 g_unk00a97d9c;
// GLOBAL: LEGOBATMAN 0x00960314
extern i32 BonusWinner;
// GLOBAL: LEGOBATMAN 0x0093af98
f32 g_unk0093af98 = 2.0f;
// GLOBAL: LEGOBATMAN 0x0096069c
extern f32 TOGGLEHOLDTIME;
// GLOBAL: LEGOBATMAN 0x00a9600c
struct TIMER_s;
extern TIMER_s JoinInTimer;

i32 NuPadGetPort(i32 player);
void NuPadMapPlayerToPort(int player, int port);
i32 PcInput_ScanForAnyInput(u32 mask, u8 flags, i32 *out1, i32 *out2,
                            i32 check);
extern "C" i32 PcInput_GetFirstKeyboardPort(void);
extern "C" i32 PcInput_PortIsKeyboard(i32 port);
extern "C" i32 PcInput_RemapVirtualKeyboard(i32 port, i32 slot);
void PcInput_Call520530(i32 a, i32 b);
void PauseGame(i32 pad_index);
void PcControlInit(i32 a, i32 b, i32 c, u8 d);
menu_s *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused);
i32 PC_CtrlConfigGetPlayerPort(i32 player);
i32 GetMenuID();
void NuSound3StopRumble(void);
void ResetTimer(TIMER_s *timer, f32 reset_time);
void FUN_00486120(GameObject_s *p);
void FUN_0040f450(GameObject_s *o);

#define PLAYERS ((Unk42e500Obj **)Player)
#define ON_SCREEN(o)                                                           \
  ((o)->screen_x > -0.8500000238418579 &&                                      \
   (o)->screen_x < 0.8500000238418579 &&                                       \
   (o)->screen_y > -0.8500000238418579 && (o)->screen_y < 0.8500000238418579)
#define OFF_SCREEN(o)                                                          \
  ((o)->screen_x < -1.0f || (o)->screen_x > 1.0f || (o)->screen_y < -1.0f ||   \
   (o)->screen_y > 1.0f)

// Drops players in and out (saga PlayersDropInOut).
// FUNCTION: LEGOBATMAN 0x0042e500
i32 PlayersDropInOut() {
  Unk42e500Obj *object;
  i32 force_join = 0;
  i32 changed = 0;
  i32 menu;
  i32 drop_index;
  i32 index;
  FUN_0042def0();
  if (g_unk009cae58 != 0) {
    return 0;
  }
  menu = GetMenuID();
  if (Paused == 0 && menu == -1 && drop_back_in_timer > 0.0f) {
    drop_back_in_timer -= FRAMETIME;
    if (drop_back_in_timer < 0.0f) {
      drop_back_in_timer = 0.0f;
      for (index = 0; index < 8; ++index) {
        object = PLAYERS[index];
        if (object == 0 || (object->b1fc & 0x80)) {
          continue;
        }
        if (object->flags1410 & 0x2000000) {
          if (FUN_0042e010((Unk0042Obj *)PLAYERS[index]) ||
              PLAYERS[index]->screen_z < 1.0f) {
            force_join = 1;
          }
          break;
        }
        if (g_unk00936b74 == 3 && FUN_0042e010((Unk0042Obj *)object)) {
          force_join = 1;
          break;
        }
      }
    }
  }
  for (index = 0; index < 2; ++index) {
    i32 input_join;
    i32 port0;
    i32 port;
    u8 join;
    u32 excluded;
    object = PLAYERS[index];
    if (object == 0) {
      continue;
    }
    excluded = 0;
    input_join = 0;
    port0 = NuPadGetPort(0);
    if (port0 >= 0) {
      g_unk00936c5c[0] = (i16)port0;
    }
    port = NuPadGetPort(1);
    if (port >= 0) {
      g_unk00936c5c[1] = (i16)port;
    }
    if (GetMenuID() == -1) {
      i32 kind;
      i32 value;
      if (object->active == 0 && g_unk00936c58[index]) {
        --g_unk00936c58[index];
        if (g_unk00936c5c[index] >= 0) {
          u32 mask = 1u << g_unk00936c5c[index];
          port = PcInput_ScanForAnyInput(~mask, 0x1a, &kind, &value, 1);
          if (port >= 0) {
            g_unk00936c58[index] = 5;
          }
        }
      } else if (object->active == 0) {
        i32 port1;
        port0 = NuPadGetPort(0);
        if (port0 >= 0) {
          excluded = 1u << port0;
        }
        port1 = NuPadGetPort(1);
        if (port1 >= 0) {
          excluded |= 1u << port1;
        }
        excluded &= ~(1u << PcInput_GetFirstKeyboardPort());
        port = PcInput_ScanForAnyInput(excluded, 0x1a, &kind, &value, 1);
        if (port >= 0 && port != port0 && port != port1) {
          g_unk00936c5c[index] = (i16)port;
          g_unk00936c58[index] = 5;
          input_join = 1;
          if (PcInput_PortIsKeyboard(port)) {
            port = PcInput_RemapVirtualKeyboard(port, index);
            input_join = index != 0 ? value == 0x3c : value == 0x3b;
            if (input_join &&
                !((u8 (*)(i32, i32))PcInput_Call520530)(port, index)) {
              NuPadMapPlayerToPort(index, port);
              PauseGame(index);
              PcControlInit(2, index, index, 0);
              NewMenuBatte(0x17, 0, -1);
              input_join = 0;
              DropInConfigurationPlayer = (i8)index;
            }
          }
        }
      }
    }
    if (index == DropInPendingPlayer) {
      input_join = 1;
      port = PC_CtrlConfigGetPlayerPort(index);
      DropInPendingPlayer = -1;
    }
    if (!((input_join && MiniCutCam == 0) || drop_back_in_timer > 0.0f ||
          force_join || index == -1)) {
      continue;
    }
    if (input_join) {
      NuPadMapPlayerToPort(index, port);
    }
    if (Paused != 0 || menu != -1 || (object->b1fc & 0x80)) {
      continue;
    }
    join = VehicleArea != 0 && g_unk00ab0938 != 0 && object->context != 0x24;
    if (!join && CUTSTOPGAME == 0 && MiniCutCam != 2 &&
        !(object->tag_flags & 2) && !(object->flags140c & 0x40000000) &&
        object->context != 0x24 && object->context != 0x1f &&
        ((object->f254 != 0 && ON_SCREEN(object)) || force_join) &&
        (force_join || object->f24d != 0 ||
         (object->f131c == 1 && object->f54->p24->f_bc > 0.0f) ||
         object->context == 0x4b ||
         (((Unk42def0Fl148 *)object->f54->p24)->flags148 & 0x20000000) ||
         object->context == 0x5b)) {
      join = 1;
    }
    if (!join) {
      i32 target_index;
      for (target_index = 2; target_index < 8; ++target_index) {
        Unk42e500Obj *target = PLAYERS[target_index];
        u8 tag;
        if (target == 0) {
          continue;
        }
        tag = VehicleArea != 0 && g_unk00ab0938 != 0 && object->context != 0x24;
        if (!tag && CUTSTOPGAME == 0 && MiniCutCam != 2 &&
            !(target->tag_flags & 2) && !(target->flags140c & 0x40000000) &&
            target->context != 0x24 && target->context != 0x1f &&
            target->f254 != 0 &&
            (target->f24d != 0 ||
             (target->f131c == 1 && target->f54->p24->f_bc > 0.0f) ||
             target->context == 0x4b ||
             (((Unk42def0Fl148 *)target->f54->p24)->flags148 & 0x20000000)) &&
            ON_SCREEN(target)) {
          tag = 1;
        }
        if (tag && TagCharacter((char *)object, (char *)target, 1)) {
          object = target;
          join = 1;
          break;
        }
      }
    }
    if (join) {
      SetPlayerControl((GameObject_s *)object, 1);
      object->f120c = 2.0f;
      object->f1234 = TOGGLEHOLDTIME;
      NuSound3StopRumble();
      ResetTimer(&JoinInTimer, 0.0f);
      changed = 1;
      SetHitPoints((GameObject_s *)object,
                   ((Unk42e280Slot *)g_unk00ab3660)[index].b0);
      FUN_00486120((GameObject_s *)object);
      FUN_0040f450((GameObject_s *)object);
      object->flags1410 &= 0xfe7fffff;
      object->f13fc = 0.0f;
      object->f1400 = 0.0f;
      if (MiniCutCam != 2 && (VehicleArea == 0 || g_unk00ab0938 == 0)) {
        GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
      }
      if (VehicleArea != 0 && g_unk00ab0938 != 0 && object->context != 0x24) {
        FUN_0042ddb0((Unk42ddb0 *)object);
      }
      object->flags1410 |= 0x800;
      GameAudio_PlaySfx(0x2f, &object->pos80, 0, 0);
      drop_back_in_timer = 0.0f;
      force_join = 0;
    } else if (VehicleArea == 0 || g_unk00ab0938 == 0) {
      if (drop_back_in_timer == 0.0f && !force_join) {
        drop_back_in_timer = g_unk0093af98;
      }
      object->flags1410 |= 0x2000000;
    }
  }
  if ((VehicleArea == 0 || g_unk00ab0938 == 0) && CUTSTOPGAME == 0 &&
      MiniCutCam == 0 && g_unk00acb7b4 == 0 && g_unk00a97d9c == -1 &&
      menu != 0xd && menu != 0xc && menu != 0xe && menu != 0xf &&
      menu != 0x11 && menu != 0x12 && menu != 0x13 && menu != 0x10 &&
      menu != 8 && SecurityCamera::AllowPlayerDropOut()) {
    drop_index = -1;
    for (index = 0; index < 2; ++index) {
      object = PLAYERS[index];
      if (object == 0 || object->f257 != 0 || object->context == 0x2b ||
          object->context == 0x51 || object->context == 0x1f) {
        continue;
      }
      if (object->flags1410 & 0x2000000) {
        if (ON_SCREEN(object) && object->screen_z < 1.0f) {
          i32 clear_index;
          for (clear_index = 0; clear_index < 8; ++clear_index) {
            if (PLAYERS[clear_index] != 0) {
              PLAYERS[clear_index]->flags1410 &= ~0x2000000;
            }
          }
        } else if (!(object->keep_time >= 2.0f) &&
                   (object->f254 != 0 || !OFF_SCREEN(object)) &&
                   !(object->tag_flags & 2) &&
                   !(object->flags140c & 0x40000000)) {
          drop_back_in_timer = 0.000001f;
        }
      } else if (PLAYERS[0] != 0 && (PLAYERS[0]->b1fc & 0x80) &&
                 PLAYERS[1] != 0 && (PLAYERS[1]->b1fc & 0x80)) {
        if (object->keep_time >= 2.0f ||
            (object->f254 == 0 && OFF_SCREEN(object))) {
          drop_index = index;
        }
      }
    }
    if (drop_index != -1 && BonusWinner == -1) {
      drop_back_in_timer = g_unk0093af98;
      FUN_0042e280(drop_index, 0, 1, 0);
    }
  }
  return changed;
}
