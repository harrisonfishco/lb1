// batman/unk_0042dc90.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

#include "../nu2api/nu3d/nucamera.h"
extern NUCAMERA global_camera;
extern i32 VehicleArea;
extern f32 DrawGameObjectsVehicleFarClip;
extern f32 DrawGameObjectsFarClip;
extern "C" void NuCameraSet(void *cam);
extern "C" void DrawGameObjectsDraw(i32 a);

// FUNCTION: LEGOBATMAN 0x0042ce40
void DrawGameObjects() {
  const f32 saved_far_clip = global_camera.far_clip_override;
  global_camera.far_clip_override =
      VehicleArea != 0 ? DrawGameObjectsVehicleFarClip : DrawGameObjectsFarClip;
  if (global_camera.far_clip_override > saved_far_clip) {
    global_camera.far_clip_override = saved_far_clip;
  }
  NuCameraSet(&global_camera);
  DrawGameObjectsDraw(0);
  global_camera.far_clip_override = saved_far_clip;
  NuCameraSet(&global_camera);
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
extern char *g_unk00960894;
#define WORLD ((Unk0042World *)g_unk00960894)
// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s v000;
// GLOBAL: LEGOBATMAN 0x00ab3790
extern nuvec_s plr_lastpos;
// GLOBAL: LEGOBATMAN 0x00ab0894
extern i32 FreePlay;
// GLOBAL: LEGOBATMAN 0x009ca890
extern void *g_unk009ca890;
// GLOBAL: LEGOBATMAN 0x009364f8
extern u16 g_unk009364f8;

void *Mission_Active(MISSIONSYS_s *ms);
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);
void AIScriptSetBaseScriptStateByName(struct AISCRIPTPROCESS_s *process,
                                      char *name);
void ResetAICreature(GameObject_s *obj, AISYS_s *sys);
void ResetAnimPacket(void *packet, i32 animation);
void FUN_006b6c40(AISYS_s *system, void *object, void *packet, i32 checks,
                  i32 ground);
void FUN_005f9f20(GameObject_s *obj);
struct Unk5f8e80View;
i32 Unk_005f8e80(Unk5f8e80View *o, i32 mode);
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
        ResetAnimPacket((char *)object + 8, 1);
      }
    }
    if (has_angle != 0) {
      object->f5a = object->f58 = object->angle = angle;
    }
    if (pos != 0) {
      object->position = *(nuvec_s *)pos;
      FUN_006b6c40(WORLD->ai_sys, object, (char *)object + 0x290, 0xff, 1);
      object->collision_position = object->position;
      object->initial_position = object->position;
      plr_lastpos = object->collision_position;
      object->start_position = object->collision_position;
      object->respawn_position = object->position;
      object->last_safe_position = object->position;
      object->ai_update_position = object->position;
      object->reset_velocity = v000;
      object->velocity = object->reset_velocity;
      FUN_005f9f20((GameObject_s *)object);
      Unk_005f8e80((Unk5f8e80View *)object, 0);
    }
    LightGameObject((LgoObj *)object, WORLD->rtl_set);
    return object;
  }
  return 0;
}

struct CharSysModelData {
  char pad0[4];
  u32 model_flags;
  char pad8[0x48 - 8];
};
struct CharSysSpawnView {
  char pad0[0x1c];
  i16 *char_map;
  CharSysModelData *char_data;
};
extern CharSysSpawnView *apicharsys;
GameObject_s *AddGameObject();
void FUN_0040277a(GameObject_s *obj, u32 idx, void *arg);

// FUNCTION: LEGOBATMAN 0x0042d1c0
GameObject_s *FUN_0042d1c0(u32 idx, void *arg) {
  if (idx <= 0x147 && apicharsys->char_map[idx] != -1) {
    GameObject_s *obj = AddGameObject();
    if (obj == 0) {
      return 0;
    }
    FUN_0040277a(obj, idx, arg);
    return obj;
  }
  return 0;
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
extern i32 g_unk009cac1c;
// GLOBAL: LEGOBATMAN 0x009cb33c
extern i32 netclient;
struct Slot006a7200;
struct AIGROUP;
struct APIOBJECT;
i32 InitCreature(char *object, i32 id, i32 parameter);
Slot006a7200 *FUN_006a7200(char *obj, i32 type, f32 a, f32 b, f32 c);
void AddToAIGroup(AIGROUP *group, APIOBJECT *object);

// FUNCTION: LEGOBATMAN 0x0042d990
void InitAICreatures(Unk0042AiSys *system) {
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
      if ((u32)type > 0x147 || apicharsys->char_map[type] == -1) {
        continue;
      }
      Unk0042Obj *object = (Unk0042Obj *)AddGameObject();
      if (object == 0) {
        continue;
      }
      InitCreature((char *)object, type, 1);
      object->flags1f8 |= 0x400;
      object->flags1fc &= ~0x1000;
      if (WORLD->area != 0 && (WORLD->area->flags & 0x8000) != 0) {
        u32 model_flags = apicharsys->char_data[creature->type].model_flags;
        if ((model_flags & 0x200) != 0) {
          object->flags1f8 |= 4;
        } else if ((model_flags & 4) == 0) {
          object->flags1f8 |= 1;
        }
      } else {
        u32 model_flags = apicharsys->char_data[creature->type].model_flags;
        if ((model_flags & 0x200) != 0) {
          object->flags1f8 |= 4;
        } else if ((model_flags & 4) != 0) {
          object->flags1f8 |= 1;
        }
      }
      object->flags1580 |= 1;
      if ((apicharsys->char_data[creature->type].model_flags & 0x1000) != 0) {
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
        AddToAIGroup((AIGROUP *)group, (APIOBJECT *)object);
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

struct Unk42de40V3 {
  f32 x, y, z;
};
struct Unk42de40Flags {
  int pad0;
  unsigned int flags;
};
struct Unk42de40 {
  char pad0[0x54];
  Unk42de40Flags *fl;
  char pad58[4];
  Unk42de40V3 pos;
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
extern Unk42de40 *Player[8];
extern Unk42de40 *g_unk00ab3964;
extern const f32 g_unk00852304;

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
extern f32 g_unk008510a4;
i32 CurrentAnim(void *packet);

// STUB: LEGOBATMAN 0x0042ddb0
// (the original takes the object in eax; only its caller 0x42e500 is outside
// this file)
static void FUN_0042ddb0(Unk42ddb0 *o) {
  Unk42ddb0Fl *fl = o->f54;
  o->f9db = 0x23;
  i16 t = (i16)(fl->f4 >> 11);
  o->f98c = 0.0f;
  o->f998 = g_unk008510a4;
  t = ~t;
  t &= 4;
  t |= 1;
  o->f9d0 = t;
}

// Keeps FUN_0042ddb0 alive and static until its caller (0x42e500) is in this
// file.
void Unk_InlineUser_0042ddb0(Unk42ddb0 *o) { FUN_0042ddb0(o); }

// STUB: LEGOBATMAN 0x0042de00
static void FUN_0042de00(Unk42ddb0 *o) {
  o->f9db = 0x24;
  i32 anim = CurrentAnim(&o->f8);
  o->f98c = 0.0f;
  o->f998 = g_unk008510a4;
  o->f9d0 = (u16)anim;
}

// FUNCTION: LEGOBATMAN 0x0042de40
void FUN_0042de40(Unk42de40 *o) {
  if (o->type == 0x23 || o->type == 0x24) {
    o->timer = o->timer + FRAMETIME;
    if (o->timer >= o->limit) {
      if (o->type == 0x24) {
        Unk42de40 *p = Player[0];
        if (o == p)
          p = g_unk00ab3964;
        o->pos = p->pos;
      }
      o->type = 0xff;
      if (!(o->fl->flags & 0x2000)) {
        o->f6c = g_unk00852304;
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
extern "C" void FUN_004a3e80(void *a, void *b, i32 c);

// FUNCTION: LEGOBATMAN 0x0042def0
void FUN_0042def0() {
  Unk42de40 **a = Player;
  for (i32 ii = 0; ii < 2; ii++) {
    Unk42de40 **i = &Player[ii];
    if (*i != 0 && !(((Unk42def0A *)*i)->f1fc & 0x1000)) {
      for (i32 jj = 2; jj < 8; jj++) {
        Unk42de40 *o = Player[jj];
        if (o != 0 && !(((Unk42def0C *)o)->f9ed & 2) &&
            !(((Unk42def0C *)o)->f140c & 0x40000000) &&
            ((Unk42def0B *)o)->f9db != 0x24 &&
            ((Unk42def0B *)o)->f9db != 0x1f) {
          if (((Unk42def0C *)o)->f24d != 0 ||
              (((Unk42def0C *)o)->f131c == 1 &&
               (((Unk42def0B *)o)->f54->p24->f_bc > 0.0f))) {
            FUN_004a3e80(*i, o, 1);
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
extern CHARCONTEXTINFO *CInfo;
// GLOBAL: LEGOBATMAN 0x00936b74
extern i32 g_unk00936b74;
// GLOBAL: LEGOBATMAN 0x00936b78
extern i32 g_unk00936b78;
// GLOBAL: LEGOBATMAN 0x00ad1178
extern i32 g_unk00ad1178;
// GLOBAL: LEGOBATMAN 0x00ab3980
extern GameObject_s *player;
// GLOBAL: LEGOBATMAN 0x00966620
extern i32 g_unk00966620;
extern numtx_s numtx_identity;
extern i32 g_unk00ab0938;
i32 NuCameraSphereCulled(nuvec_s *v, f32 r, numtx_s *m);
void ResetPlayerMoves(char *object);
void Player_ClearContext(GameObject_s *object, i32 mode);
void Player_ResetContexts(GameObject_s *object);
void GameObjectOrigin(GameObject_s *object);
extern "C" i32 AddGameDebris(void *system, i32 type, nuvec_s *position);

// FUNCTION: LEGOBATMAN 0x0042e010
i32 FUN_0042e010(Unk0042Obj *object) {
  if (FreePlay != 0 && g_unk00936b74 >= 2 &&
      (VehicleArea == 0 || g_unk00ab0938 == 0) &&
      (g_unk00ad1178 != 0 || g_unk00936b78 != 0) && object->takeover == 0 &&
      (CInfo[object->context].flags & 0x8000) == 0 && object->context != 0x2b &&
      object->draw_result == 0 && (object->tag_flags & 2) == 0) {
    nuvec_s position = ((Unk0042Obj *)player)->last_safe_position;
    if (position.x == ((Unk0042Obj *)player)->position.x &&
        position.y == ((Unk0042Obj *)player)->position.y &&
        position.z == ((Unk0042Obj *)player)->position.z) {
      position.z = (f32)((f64)position.z + (f64)0.01f);
    }
    if (NuCameraSphereCulled(&position, object->radius, &numtx_identity) == 0) {
      ResetPlayerMoves((char *)object);
      Player_ClearContext((GameObject_s *)object, 1);
      Player_ResetContexts((GameObject_s *)object);
      object->start_position = position;
      object->position = position;
      object->velocity = v000;
      object->angle = ((Unk0042Obj *)player)->angle;
      ResetPlayerMoves((char *)object);
      object->respawn_timer = 0.0f;
      FUN_005f9f20((GameObject_s *)object);
      Unk_005f8e80((Unk5f8e80View *)object, 1);
      GameObjectOrigin((GameObject_s *)object);
      AddGameDebris(WORLD->debris, g_unk00966620, &object->collision_position);
      return 1;
    }
  }
  return 0;
}

struct Unk42e280Pad {
  u8 pad[0x60];
};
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
  Unk42e280Pad *f112c;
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
extern Unk42e280Obj *g_unk00ab3960[8];
extern Unk42e280Slot g_unk00ab3660[8];
extern u8 g_unk00aca818[2];
extern Unk42e280Pad g_unk00a96388[];
extern i32 g_unk00ab0938;
extern void *g_unk0095f624;
extern "C" void NuPadSetStatus(i32 slot, i32 state);
extern "C" void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags,
                                  i32 volume);
extern "C" void ReleaseTakeOver(void *obj, i32 a);
extern "C" void FUN_004bf8c0(void *obj);
extern "C" void FUN_0041db30(void *obj, void *p);
extern "C" void SetPlayerControl(void *obj, i32 on);
extern "C" void FUN_0041e4f0(void *obj);
extern "C" void GameCam_Blend(void *camera, f32 duration, f32 curve, i32 mode);
extern "C" void FUN_005bdb90(i32 play_sound);
extern "C" i32 Unk_00499190(void);

// FUNCTION: LEGOBATMAN 0x0042e280
void FUN_0042e280(i32 player, i32 resume, i32 quiet) {
  Unk42e280Obj *o = g_unk00ab3960[player];
  if (o != 0) {
    if (quiet == 0) {
      NuPadSetStatus(o->f112c - g_unk00a96388, 0);
      GameAudio_PlaySfx(0x30, &o->pos80, 0, 0);
    }
    ReleaseTakeOver(o, 1);
    i32 a = o->f1306;
    i32 b = o->f1304;
    i32 c = o->f1308;
    FUN_004bf8c0(o);
    if (VehicleArea != 0 && g_unk00ab0938 != 0) {
      FUN_0041db30(o, o->f54);
      o->f1306 = a;
      o->f1304 = b;
      o->f1308 = c;
    }
    SetPlayerControl(o, 0);
    FUN_0041e4f0(o);
    if (VehicleArea != 0 && g_unk00ab0938 != 0) {
      FUN_0042de00((Unk42ddb0 *)o);
    }
    if (o->f257 == 0 && o->f9db != 0x2b) {
      g_unk00ab3660[player].b0 = o->f15c7;
    } else {
      g_unk00ab3660[player].b0 = o->f15c6;
    }
    o->f1278 = 0.0f;
    if (VehicleArea != 0 && g_unk00ab0938 != 0) {
      GameCam_Blend(g_unk0095f624, g_unk008510a4, 0.0f, 1);
    } else {
      GameCam_Blend(g_unk0095f624, 1.0f, 0.0f, 1);
    }
    if (resume != 0) {
      FUN_005bdb90(1);
    }
    if (Unk_00499190() != 0) {
      g_unk00aca818[player] = 0;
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
