// batman/, file unknown: CreatureCrate_Stop and its TU's NuSinApprox copy.

#include "../gameapi/cheats_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/sfx_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "batman_types.h"
#include "worldinfo_unk.h"
#include <string.h>

// GLOBAL: LEGOBATMAN 0x0093a4c4
i32 g_unk0093a4c4[2] = {-1, -1};
// GLOBAL: LEGOBATMAN 0x0093a4d0
char *g_unk0093a4d0[400] = {
    "SABRE_RED",      "SABER_GREEN",    "SABER_BLUE",     "SABER_PURPLE",
    "COIN_BLUE",      "R2D2THRUSTER",   "SPLASH",         "BIGSPLASH",
    "MUDSPLASH",      "HEART",          "HEART_BIG",      "MINI_01",
    "MINI_02",        "MINI_03",        "TER_SPARK",      "SPEEDERDUST",
    "EXPLO_05",       "EXPLO_06",       "EXPLO_07",       "EXPLO_11",
    "TAG_BLUE",       "TAG_GREEN",      "BlueTrail",      "PurpleTrail",
    "LavaDie",        "ComboRed",       "ComboGreen",     "ComboBlue",
    "ComboPurple",    "SABER_RED1",     "SABER_GREEN1",   "SABER_BLUE1",
    "SABER_PURPLE1",  "PHOTON",         "EXPLO_ORAN_1AV", "PHOTON_EXPLO_S",
    "EXPLO_ORAN_1B",  "EXPLO_ORAN_1D",  "EXPLO_ORAN_2A",  "EXPLO_ORAN_2B",
    "EXPLO_ORAN_2C",  "BUILD_IT1",      "BUILD_IT2",      "BUILD_IT3",
    "BUILD_IT4",      "BUILD_IT5",      "BUILD_IT6",      "BUILD_IT7",
    "DRAG_POP_1",     "DRAG_POP_2",     "DRAG_POP_4",     "LEVER_SPARK",
    "ZAPPER_1",       "CHAR_SMOKE1",    "CHAR_SMOKE2",    "TIE_HIT1",
    "BUMP_01",        "EXPLO_06",       "EXPLO_06b",      "FORCE_BLUE",
    "FORCE_RED",      "EXPLO_02",       "RAIN",           "CHAR_GHOST",
    "DEATH_1",        "DEATH_2",        "DISH_1",         "DISH_2",
    "PUNCH_1",        "PUNCH_2",        "BLACKSLEEP1",    "BLACKSLEEP2",
    "BLACKSLEEP3",    "FREEZE_1",       "Freeze_2",       "Freeze_3",
    "Grow_1",         "Grow_2",         "Grow_3",         "EXPLO_ICE_1A",
    "EXPLO_ICE_1B",   "SONAR_1",        "TORCH_1",        "TORCH_2",
    "TORCH_3",        "DIG1",           "DIG2",           "MECH1",
    "MECH2",          "JOKER_PAN1",     "ROBIN_TARG",     "SNOW",
    "VEHICLE_DUST",   "VEHICLE_MUD",    "VEHICLE_WATER",  "CHAR_DUST",
    "CHAR_MUD",       "CHAR_WATER",     "PISTOL_F",       "EXPLO_ORAN_1C",
    "DIG_IN",         "CHROME1",        "CHROME2",        "MAGN0_1",
    "MAGN0_2",        "ATTRACTO_1",     "ATTRACTO_2",     "ATTRACTO_3",
    "FREEZE",         "EXPLO_ORAN_1A",  "EXPLO_ORAN_3A",  "EXPLO_ORAN_4A",
    "EXPLO_ORAN_3C",  "TRANS_1A",       "TRANS_1B",       "MIND1",
    "FLARE",          "VEHICLE_G1",     "VEHICLE_G2",     "VEHICLE_G3",
    "EXPLO_ORAN_1AV", "EXPLO_ORAN_1BV", "EXPLO_ORAN_1CV", "EXPLO_ORAN_1C",
    "BATCARJET",      "BATFLAME",       "BATICE",         "DRAG_DUST",
    "DRAG_SPARK",     "MOB_SMOKE",      "MOB_SPARK",      "LOVE",
    "GOOP",           "GOOPSTEP",       "DAMAGE_SMOKE",   "DAMAGE_FLAME",
    "TRANS_IMP",
};
// GLOBAL: LEGOBATMAN 0x0093ab10
char *g_unk0093ab10[64] = {"PART_BLACK_3", "DRAG_PART_1",   "RED_BRICK",
                           "PART_ICE",     "PART_PURPLE_2", "RUBBISH"};
// GLOBAL: LEGOBATMAN 0x0093ae58
i32 g_unk0093ae58 = 1;
// GLOBAL: LEGOBATMAN 0x0093ae60
f32 g_unk0093ae60 = 0.7f;
// GLOBAL: LEGOBATMAN 0x0093ae64
i32 g_unk0093ae64 = 1;
// GLOBAL: LEGOBATMAN 0x0093ae6c
i32 g_unk0093ae6c = 3;
// GLOBAL: LEGOBATMAN 0x0093ae70
f32 g_unk0093ae70 = 3.0f;
// GLOBAL: LEGOBATMAN 0x0093af4c
f32 g_unk0093af4c = 0.1f;
// GLOBAL: LEGOBATMAN 0x0093af50
f32 g_unk0093af50[4] = {0.0f, 0.0f, -0.05f};
// GLOBAL: LEGOBATMAN 0x0093af60
u8 g_unk0093af60[3] = {6, 8, 7};
// GLOBAL: LEGOBATMAN 0x0093af74
f32 g_unk0093af74 = 1.0f;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0043a820
static f32 NuFdiv(f32 a, f32 b);

// Body in nutrig_unk.h: a static that every user TU gets its own copy of.
// FUNCTION: LEGOBATMAN 0x0043a870
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0043a930
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0043a950
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

i32 FindGameDebris(APIDEBRISSYS_s *page, char *name);
i32 AddGameDebris(APIDEBRISSYS_s *page, i32 id, nuvec_s *pos);
i32 PARTLookupType(char *name);
i32 AddFiniteShotPART(i32 effect, nuvec_s *position, i32 count);
void GameCam_Judder(GAMECAMERA_s *cam, f32 amount, i32 a, nuvec_s *pos);
void NewRumbleAllPlayers(f32 a, f32 b, i32 c, i32 d);

// Keeps the static NuSinApprox copy alive until its real caller is matched.
f32 Unk_CreatureCrate_NuSinApproxUser(i32 angle) { return NuSinApprox(angle); }

// FUNCTION: LEGOBATMAN 0x0043a980
void CreatureCrate_Stop(PART_s *part) {
  GameObject_s *obj = part->objd4;
  if (obj) {
    i16 debris = FindGameDebris((APIDEBRISSYS_s *)WORLD->p138, "CRATE_POP");
    if (debris != -1)
      AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, debris, &part->pos);
    i32 type = PARTLookupType("CRATE_PART");
    if (type != -1)
      AddFiniteShotPART(type, &part->pos, 1);
    obj->flags1fc |= 0x1000;
    obj->b3ce = 2;
    GameAudio_PlaySfx(0x83, &part->pos, 0, 0);
    GameCam_Judder(GameCam, 0.1f, 0, 0);
    NewRumbleAllPlayers(0.0f, 0.0f, 2, 0);
  }
}

struct CC_Part_s {
  u8 pad0[0x1b4];
  u32 f1b4;
  u8 pad1b8[0x1d8 - 0x1b8];
  u32 f1d8;
  u8 pad1dc[0x21c - 0x1dc];
  f32 f21c;
  u8 pad220[0x228 - 0x220];
  u32 f228;
};

// FUNCTION: LEGOBATMAN 0x0043aa90
void FUN_0043aa90(CC_Part_s *part, f32 elapsed) {
  part->f21c -= elapsed;
  if (part->f21c <= 0.0f) {
    part->f1b4 = 0;
    part->f1d8 = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0043aae0
i32 FUN_0043aae0(CC_Part_s *part) {
  if (part->f21c > 0.0f) {
    return 0;
  }
  return 1;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_creaturecrate_unk(f32 *v, f32 a, i32 i) {
  v[3] = NuFdiv(a, v[4]);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

struct CC_AddPart_s {
  numtx_s *matrix;
  u32 pad4;
  nuvec_s *velocity;
  void *obj;
  u32 pad10;
  f32 f14;
  f32 f18;
  f32 gravity;
  u32 pad20;
  nuhspecial_s *special;
  u32 pad28;
  u32 flags;
  u32 pad30;
  void *fn34;
  u32 pad38[(0x50 - 0x38) / 4];
  void *fn50;
  u32 pad54;
  void *fn58;
  u32 pad5c[(0x9c - 0x5c) / 4];
  f32 time_step;
  u32 pada0[(0xd8 - 0xa0) / 4];
};
struct CC_Obj_s {
  u8 pad0[0x80];
  nuvec_s v80;
  u8 pad8c[0x1fc - 0x8c];
  u32 f1fc;
  u8 pad200[0x3ce - 0x200];
  u8 b3ce;
};
struct AddPartParams;
// GLOBAL: LEGOBATMAN 0x0095e070
extern AddPartParams Default_ADDPART;
extern i32 g_unk00936e34;
extern f32 g_unk008514cc;
extern f32 FRAMETIME;
i32 FUN_0043aae0(CC_Part_s *part);
void FUN_0043aa90(CC_Part_s *part, f32 elapsed);
void CreatureCrate_Stop(PART_s *part);
struct PART_s;
struct AddPartParams;
PART_s *AddPart(AddPartParams *part);
i32 ObjHitObj_Flags(GameObject_s *obj);
int NuSpecialExistsFn(nuhspecial_s *sp);

// FUNCTION: LEGOBATMAN 0x0043ab10
void CreateCrateDebrisPart(CC_Obj_s *obj, f32 y_offset, f32 arg3) {
  nuvec_s velocity = {0.0f, 0.0f, 0.0f};
  numtx_s matrix;
  CC_AddPart_s parameters;
  CC_Part_s *part;
  i32 index = g_unk00936e34 ? 0xb4 : 0xcd;
  if (NuSpecialExistsFn(&WORLD->lev_objs[index].special) == 0) {
    return;
  }
  NuMtxSetTranslation(&matrix, &obj->v80);
  matrix.m31 += y_offset;
  parameters = (*(CC_AddPart_s *)&Default_ADDPART);
  parameters.matrix = &matrix;
  parameters.velocity = &velocity;
  parameters.f14 = 0.1f;
  parameters.f18 = 0.1f;
  parameters.special = &WORLD->lev_objs[index].special;
  parameters.time_step = FRAMETIME;
  parameters.gravity = -2.0f;
  parameters.flags = 0x313;
  parameters.obj = obj;
  parameters.fn58 = (void *)FUN_0043aae0;
  parameters.fn34 = (void *)FUN_0043aa90;
  parameters.fn50 = (void *)CreatureCrate_Stop;
  part = (CC_Part_s *)AddPart((AddPartParams *)&parameters);
  if (part == NULL) {
    return;
  }
  part->f228 = ObjHitObj_Flags((GameObject_s *)obj);
  if (arg3 > 0.0f) {
    part->f21c = arg3;
  } else {
    part->f1b4 = 0;
    part->f1d8 = 0;
    part->f21c = 0.0f;
  }
  obj->f1fc &= ~0x1000;
  obj->b3ce = 3;
}

// ManageGameObjects (FUN_0043acd0) locals: LB1 offsets only.
struct TORPEDOPACKET;
struct MGO_Area_s {
  u8 pad0[0x40];
};
struct MGO_Creature_s {
  u8 pad0[0x54];
  u8 count; // 0x54
  u8 pad55[0x74 - 0x55];
  MGO_Area_s *activate_area; // 0x74
  u8 pad78[0x84 - 0x78];
  u8 activation_difficulty; // 0x84
  i8 min_respawn_count;     // 0x85
  i8 max_respawn_count;     // 0x86
  u8 activation_type;       // 0x87
  f32 min_respawn_time;     // 0x88
  f32 max_respawn_time;     // 0x8c
  f32 start_stagger;        // 0x90
  u8 pad94[0xa8 - 0x94];
};
struct MGO_Sys_s {
  u8 pad0[0x224];
  MGO_Creature_s *creatures; // 0x224
  u8 pad228[0x244 - 0x228];
  MGO_Area_s *areas; // 0x244
};
struct MGO_Obj_s;
struct MGO_Member_s {
  MGO_Obj_s *owner;
};
struct MGO_Row_s {
  u8 pad0[0x31];
  u8 is_alive; // 0x31
  u8 pad32[0x38 - 0x32];
};
struct MGO_Group_s {
  MGO_Member_s *leader; // 0x00
  u8 pad4[7 - 4];
  u8 member_count; // 0x07
  u8 count_across; // 0x08
  u8 pad9[0xc - 9];
  MGO_Member_s *members[16]; // 0x0c
  u32 member_is_alive;       // 0x4c
  u32 flags;                 // 0x50
  MGO_Row_s rows[4];         // 0x54
};
struct MGO_Obj_s {
  u8 pad0[0x54];
  Unk_GameObject54 *p54; // 0x54
  u16 yaw58;             // 0x58
  u16 facing_angle;      // 0x5a
  nuvec_s position;      // 0x5c
  nuvec_s velocity;      // 0x68
  u8 pad74[0x80 - 0x74];
  nuvec_s v80; // 0x80
  nuvec_s v8c; // 0x8c
  u8 pad98[0x190 - 0x98];
  nuvec_s upper_position; // 0x190
  nuvec_s lower_position; // 0x19c
  u8 pad1a8[0x1e8 - 0x1a8];
  unsigned __int64 collide_mask; // 0x1e8
  unsigned __int64 contact_mask; // 0x1f0
  u32 flags1f8;                  // 0x1f8
  union {
    u32 flags1fc; // 0x1fc
    struct {
      u32 : 13;
      u32 b1fc_13 : 1;
    };
    u8 b1fc;
  };
  u8 pad200[0x246 - 0x200];
  u16 u246; // 0x246
  u8 pad248[0x24c - 0x248];
  i8 b24c; // 0x24c
  u8 pad24d[0x257 - 0x24d];
  u8 dead; // 0x257
  u8 pad258;
  u8 index; // 0x259
  u8 pad25a[0x270 - 0x25a];
  unsigned __int64 mask270; // 0x270
  u8 pad278[0x290 - 0x278];
  u8 process290[0x338 - 0x290];
  void *locator; // 0x338
  u8 pad33c[0x344 - 0x33c];
  u8 creature_set; // 0x344
  u8 pad345[0x364 - 0x345];
  u32 u364; // 0x364
  u8 pad368[0x36c - 0x368];
  u32 u36c;         // 0x36c
  f32 alert_timer;  // 0x370
  u32 alert_target; // 0x374
  u8 pad378[0x37c - 0x378];
  u32 u37c;      // 0x37c
  f32 metric380; // 0x380
  u8 pad384[0x3c8 - 0x384];
  u8 creature_index; // 0x3c8
  u8 pad3c9[0x3ce - 0x3c9];
  u8 reset_mode; // 0x3ce
  u8 pad3cf[0x3d4 - 0x3cf];
  MGO_Group_s *group; // 0x3d4
  u8 group_index;     // 0x3d8
  u8 pad3d9;
  u8 group_row; // 0x3da
  u8 pad3db[0x444 - 0x3db];
  void *respawn_locator; // 0x444
  u8 pad448[0x480 - 0x448];
  u32 flags480; // 0x480
  u8 pad484[0x494 - 0x484];
  u32 respawn_count; // 0x494
  f32 spawn_delay;   // 0x498
  u8 pad49c[0x9a8 - 0x49c];
  MGO_Obj_s *force_target; // 0x9a8
  u8 pad9ac[0x9db - 0x9ac];
  i8 context; // 0x9db
  u8 pad9dc[0x112c - 0x9dc];
  Unk_GameObject112c *p112c; // 0x112c
  u8 pad1130[0x114c - 0x1130];
  TORPEDOPACKET *torpedo; // 0x114c
  u8 pad1150[0x1158 - 0x1150];
  MGO_Obj_s *rider;         // 0x1158
  MGO_Obj_s *last_takeover; // 0x115c
  u8 pad1160[0x11b8 - 0x1160];
  MGO_Obj_s *collision_target; // 0x11b8
  u8 pad11bc[0x1304 - 0x11bc];
  u16 lean_angle; // 0x1304
  u8 pad1306[0x130c - 0x1306];
  u32 flags130c; // 0x130c
  u8 pad1310[0x131d - 0x1310];
  u8 weapon_draw_state; // 0x131d
  u8 pad131e[0x1321 - 0x131e];
  u8 shield_hitpoints; // 0x1321
  u8 shield_state;     // 0x1322
  u8 pad1323[0x13bc - 0x1323];
  MGO_Obj_s *reciprocal_target;      // 0x13bc
  void (*tag_callback)(MGO_Obj_s *); // 0x13c0
  u8 pad13c4[0x13c8 - 0x13c4];
  unsigned __int64 mask13c8; // 0x13c8
  unsigned __int64 mask13d0; // 0x13d0
  u32 u13d8;                 // 0x13d8
  f32 f13dc;                 // 0x13dc
  u8 pad13e0[0x140c - 0x13e0];
  union {
    u32 flags140c; // 0x140c
    struct {
      u32 : 24;
      u32 respawnable : 1;
      u32 respawn_at_origin : 1;
    };
  };
  u32 flags1410; // 0x1410
  u8 pad1414[0x1418 - 0x1414];
  u32 flags1418; // 0x1418
  u8 pad141c[0x1534 - 0x141c];
  f32 f1534; // 0x1534
  u8 pad1538[0x153c - 0x1538];
  f32 death_timer;        // 0x153c
  f32 death_delay;        // 0x1540
  f32 invulnerable_timer; // 0x1544
  u8 pad1548[0x1574 - 0x1548];
  void *hat; // 0x1574
  u8 pad1578[0x15b0 - 0x1578];
  i16 id; // 0x15b0
  u8 pad15b2[0x15c6 - 0x15b2];
  u8 hitpoints;  // 0x15c6
  i8 current_hp; // 0x15c7
  u8 pad15c8[0x15e8 - 0x15c8];
  u32 u15e8; // 0x15e8
  u8 pad15ec[0x1608 - 0x15ec];
  nuvec_s saved_position; // 0x1608
  u8 pad1614[0x1648 - 0x1614];
};

// GLOBAL: LEGOBATMAN 0x00ab3648
extern i32 HIGHGAMEOBJECT;
// GLOBAL: LEGOBATMAN 0x00ab364c
extern GameObject_s *Obj;
// GLOBAL: LEGOBATMAN 0x009c5b58
extern u8 aicreature_sets_alive[16];
// GLOBAL: LEGOBATMAN 0x009cb340
extern i32 g_unk009cb340;
struct GAMESAVE_s;
// GLOBAL: LEGOBATMAN 0x009c59cc
extern GAMESAVE_s *Game_;
// GLOBAL: LEGOBATMAN 0x00ab3980
extern GameObject_s *player;
// GLOBAL: LEGOBATMAN 0x00966620
extern i32 g_unk00966620;

struct AISYS;
struct AISYS_s;
struct APIOBJECT;
struct Unk_AIPacketObj;
typedef Unk_AIPacketObj APIOBJECT_s;
struct AIPACKET;
struct AIPACKET_s;
struct AISCRIPTPROCESS_s;
void AIScriptProcess(AISYS_s *system_, GameObject_s *object,
                     AIPACKET_s *packet_, AISCRIPTPROCESS_s *processor,
                     f32 elapsed);
void AISysGetCharacterPathPos(AISYS_s *system, GameObject_s *obj,
                              AIPACKET_s *packet, i32 checks, i32 ground);
void ResetAICreature(GameObject_s *object, AISYS_s *system);
void ResetPlayerMoves(GameObject_s *object);
void AiClear144(void *p);
void FreeTorpedoPacket(TORPEDOPACKET **packet);
void RemoveGameObject(GameObject_s *object, i32 unused);
void SetToLastSafePos(GameObject_s *object);
void GameObjectOrigin(GameObject_s *object);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32);
struct Vec3_004a3fc0;
struct Obj_004a3fc0;
void Obj_GetSlotPos_004a3fc0(Obj_004a3fc0 *o, nuvec_s *out);
void PlaySfx(char *name, struct nuvec_s *position);
void TakeOverGameObject(struct GameObject_s *rider,
                        struct GameObject_s *vehicle, i32 blend_camera,
                        i32 immediate);

static __forceinline void RemoveAIObject(MGO_Obj_s *object) {
  if (object->group) {
    i32 alive = 0;
    i32 j;
    for (j = 0; j < 4; ++j) {
      if (object->group->rows[j].is_alive) {
        alive = 1;
        break;
      }
    }
    if (!alive) {
      AiClear144(object->group);
    } else {
      for (j = 0; j < object->group->member_count; ++j) {
        if (object->group->members[j] == (MGO_Member_s *)object)
          object->group->members[j] = 0;
      }
    }
  }
  FreeTorpedoPacket(&object->torpedo);
  RemoveGameObject((GameObject_s *)object, 1);
}

static __forceinline void ProcessAIScript(MGO_Sys_s *system,
                                          MGO_Obj_s *object) {
  AIScriptProcess((AISYS_s *)system, (GameObject_s *)object,
                  (AIPACKET_s *)object->process290,
                  (AISCRIPTPROCESS_s *)object->process290, FRAMETIME);
}

#define MGO_SYS ((MGO_Sys_s *)WORLD->aiSys2bf8)

// FUNCTION: LEGOBATMAN 0x0043acd0
void FUN_0043acd0(void) {
  i32 i;
  i32 j;
  MGO_Obj_s *object = (MGO_Obj_s *)Obj;
  memset(aicreature_sets_alive, 0, sizeof(aicreature_sets_alive));
  for (i = 0; i < HIGHGAMEOBJECT; ++i) {
    MGO_Obj_s *candidate = &object[i];
    if ((candidate->flags1fc & 0x1000) != 0 && candidate->dead == 0 &&
        candidate->creature_set != 0)
      ++aicreature_sets_alive[candidate->creature_set - 1];
  }
  for (i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
    if ((object->flags1fc & 1) == 0)
      continue;
    if ((object->flags1f8 & 0x40000) == 0) {
      if ((object->flags1fc & 0x1000) == 0) {
        if (object->creature_index == 0xff) {
          if (object->reset_mode == 1) {
            object->spawn_delay -= FRAMETIME;
            if (object->spawn_delay <= 0.0f) {
              object->flags1fc |= 0x1000;
              object->spawn_delay = 0.0f;
              object->reset_mode = 2;
            }
          } else if (object->reset_mode != 3) {
            if ((object->flags1f8 & 0x4000) == 0) {
              RemoveAIObject(object);
            } else {
              ProcessAIScript(MGO_SYS, object);
            }
          }
        } else {
          MGO_Sys_s *system = MGO_SYS;
          MGO_Creature_s *creature = &system->creatures[object->creature_index];
          switch (object->reset_mode) {
          case 0:
            switch (creature->activation_type) {
            case 0:
              if (((u8 *)Game_)[1] >= creature->activation_difficulty)
                ResetAICreature((GameObject_s *)object, (AISYS_s *)system);
              else
                object->reset_mode = 4;
              break;
            case 1:
              if (creature->activate_area != 0) {
                if (player != 0) {
                  i32 area = creature->activate_area - system->areas;
                  unsigned __int64 mask = (unsigned __int64)1 << area;
                  if ((player->area_mask & mask) != 0) {
                    if (((u8 *)Game_)[1] >= creature->activation_difficulty) {
                      if (creature->count > 1 &&
                          creature->start_stagger > 0.0f &&
                          object->group_index != 0) {
                        object->spawn_delay =
                            (f32)object->group_index * creature->start_stagger;
                        object->reset_mode = 1;
                      } else {
                        ResetAICreature((GameObject_s *)object,
                                        (AISYS_s *)system);
                      }
                    } else {
                      object->reset_mode = 4;
                    }
                  }
                }
              } else {
                creature->activation_type = 0;
              }
              break;
            case 2:
              if (((u8 *)Game_)[1] >= creature->activation_difficulty)
                ProcessAIScript(system, object);
              break;
            }
            break;
          case 1: {
            MGO_Group_s *group = object->group;
            if (group != 0 && (group->flags & 2) == 0)
              break;
            i32 alive = 1;
            if (creature->activation_type == 1) {
              if (player == 0 ||
                  (player->area_mask &
                   ((unsigned __int64)1
                    << (i32)(creature->activate_area - system->areas))) == 0 ||
                  ((u8 *)Game_)[1] < creature->activation_difficulty)
                alive = 0;
            }
            if (alive) {
              object->spawn_delay -= FRAMETIME;
              if (object->spawn_delay <= 0.0f) {
                if (group != 0) {
                  void *locator = object->locator;
                  void *respawn_locator = object->respawn_locator;
                  MGO_Group_s *temp49;
                  for (j = 0; j < object->group->member_count; ++j) {
                    if (object->group->members[j] != 0) {
                      MGO_Obj_s *target = object->group->members[j]->owner;
                      target->spawn_delay = 0.0f;
                      target->locator = locator;
                      target->respawn_locator = respawn_locator;
                      ResetAICreature((GameObject_s *)target,
                                      (AISYS_s *)MGO_SYS);
                      if (object->group->leader == 0)
                        object->group->leader = object->group->members[j];
                    }
                  }
                  object->group->flags &= ~8;
                  temp49 = object->group;
                  temp49->flags &= ~4;
                } else {
                  object->spawn_delay = 0.0f;
                  ResetAICreature((GameObject_s *)object, (AISYS_s *)MGO_SYS);
                }
              }
            } else if (creature->count > 1 && creature->start_stagger > 0.0f) {
              object->spawn_delay =
                  (f32)object->group_index * creature->start_stagger;
            }
            break;
          }
          }
        }
      } else if (object->dead != 0) {
        if (object->tag_callback != 0) {
          object->tag_callback(object);
          object->tag_callback = 0;
        }
        if (object->invulnerable_timer > 0.0f) {
          object->invulnerable_timer -= FRAMETIME;
          if (object->invulnerable_timer <= 0.0f) {
            object->invulnerable_timer = 0.0f;
            SetToLastSafePos((GameObject_s *)object);
            GameObjectOrigin((GameObject_s *)object);
            object->velocity.x = object->velocity.z = 0.0f;
            object->velocity.y = -0.1f;
            object->u246 = object->yaw58 = object->facing_angle;
            u32 saved_flags = object->b1fc_13;
            ResetPlayerMoves((GameObject_s *)object);
            object->dead = 0;
            object->b1fc_13 = saved_flags;
            object->current_hp = object->hitpoints;
            object->shield_hitpoints = *((u8 *)object->p54->p24 + 0x227);
            object->shield_state = 4;
            object->hat = 0;
            if (NuSpecialExistsFn(
                    (nuhspecial_s *)((u8 *)object->p54->p24 + 0x14)))
              object->hat = object->p54;
            object->flags1410 |= 0x800;
            object->context = -1;
            if (object->b24c != -1) {
              object->f1534 = 2.5f;
              AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, g_unk00966620,
                            &object->v80);
              if (object->b1fc & 0x80) {
                i32 sfx =
                    (f32)qrand() * (f64)(1.0f / 65535.0f) < 0.5 ? 0x34 : 0x35;
                GameAudio_PlaySfx(sfx, &object->v80, 0, 0);
                NewBuzzFrames(object->p112c->pad0, 1, 0);
              }
            }
            AISysGetCharacterPathPos((AISYS_s *)WORLD->aiSys2bf8,
                                     (GameObject_s *)object,
                                     (AIPACKET_s *)object->process290, 0xff, 1);
            MGO_Obj_s *vehicle = object->last_takeover;
            if (vehicle != 0 &&
                (vehicle->rider == 0 || vehicle->rider == object) &&
                (vehicle->flags1fc & 0x1000) != 0 && vehicle->context != 0x2b &&
                vehicle->dead == 0) {
              Obj_GetSlotPos_004a3fc0((Obj_004a3fc0 *)vehicle,
                                      (nuvec_s *)&object->position);
              TakeOverGameObject((GameObject_s *)object,
                                 (GameObject_s *)object->last_takeover, 0, 1);
            }
          }
        } else {
          if ((object->death_timer += FRAMETIME) >= object->death_delay) {
            object->death_timer = object->death_delay;
            MGO_Obj_s *other = (MGO_Obj_s *)Obj;
            for (j = 0; j < HIGHGAMEOBJECT; ++j, ++other) {
              other->contact_mask &= ~object->collide_mask;
              other->mask270 &= ~((unsigned __int64)1 << object->index);
              other->mask13c8 &= ~((unsigned __int64)1 << object->index);
              other->mask13d0 &= ~((unsigned __int64)1 << object->index);
            }
            if ((object->flags1f8 & 0x4000) != 0) {
              if ((object->flags1f8 & 0x400) == 0) {
                object->invulnerable_timer = 2.0f;
              } else {
                MGO_Creature_s *creature =
                    &MGO_SYS->creatures[object->creature_index];
                u32 persistent = object->respawnable;
                u32 respawn = object->respawn_at_origin;
                if (!persistent) {
                  u32 limit;
                  if (creature->max_respawn_count != -1 &&
                      object->respawn_locator == 0) {
                    limit = creature->min_respawn_count +
                            (((u8 *)Game_)[1] - 1) *
                                (creature->max_respawn_count -
                                 creature->min_respawn_count) /
                                9 +
                            1;
                  } else {
                    limit = object->respawn_count + 1;
                  }
                  if (object->respawn_count < limit) {
                    persistent = 1;
                    respawn = 1;
                  }
                }
                if (!persistent) {
                  object->flags1fc &= ~0x1000;
                  object->reset_mode = 4;
                } else if (respawn) {
                  object->flags1fc &= ~0x1000;
                  object->reset_mode = 1;
                  object->spawn_delay =
                      1.0 - ((f64)((u8 *)Game_)[1] - 1.0) / 9.0;
                  object->spawn_delay =
                      creature->max_respawn_time * object->spawn_delay +
                      creature->min_respawn_time * (1.0f - object->spawn_delay);
                } else {
                  object->invulnerable_timer = 1.0f;
                }
              }
            } else if (object->respawnable) {
              object->invulnerable_timer = 1.0f;
            } else {
              RemoveAIObject(object);
            }
          }
        }
      }
    } else if (g_unk009cb340 != 0 && (object->flags1fc & 0x1000) == 0 &&
               object->creature_index == 0xff && object->reset_mode != 1 &&
               object->reset_mode != 3 && (object->flags1f8 & 0x4000) != 0) {
      ProcessAIScript(MGO_SYS, object);
    }
  }
}

// KillGameObject's own types: LB1 offsets only.
struct TORPEDOPACKET {
  u8 count; // 0x00
  u8 pad1[0x3c - 1];
  nuvec_s positions[1]; // 0x3c
};
struct EXPLOSION {
  u8 pad0[8];
  GameObject_s *target; // 0x08
  u8 pad0c[0x1c - 0xc];
  f32 time;     // 0x1c
  f32 duration; // 0x20
  u8 pad24[0x38 - 0x24];
};
struct BOLT {
  u8 pad0[4];
  GameObject_s *owner; // 0x04
  u8 pad8[0x102 - 8];
  u8 active; // 0x102
  u8 pad103[0x138 - 0x103];
};
struct DETONATOR_s;
struct DETWORLD_s;
struct GAMECAMERA_s;
struct APIDEBRISSYS_s;
struct LightingWorld_s;
struct SnakeObject_s;
struct GRAPPLE;
struct Unk006be0e0Proc;
struct Unk4c6fa0Obj;
// GLOBAL: LEGOBATMAN 0x00aca418
extern i32 g_unk00aca418;
// GLOBAL: LEGOBATMAN 0x009ca95c
extern i32 g_unk009ca95c;
// GLOBAL: LEGOBATMAN 0x00936408
extern i16 g_unk00936408;
// GLOBAL: LEGOBATMAN 0x009363fc
extern i16 g_unk009363fc;
// GLOBAL: LEGOBATMAN 0x009652cc
extern f32 AreaPickupScale;
// GLOBAL: LEGOBATMAN 0x00936f10
extern CHEAT_s g_unk00936f10[71];
// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s v000;
// GLOBAL: LEGOBATMAN 0x009c5a14
extern f32 g_unk009c5a14;
// GLOBAL: LEGOBATMAN 0x00ab08a0
extern void (*g_unk00ab08a0)(GameObject_s *object);
struct bolt_s;
// GLOBAL: LEGOBATMAN 0x00ac75c0
extern bolt_s Bolt[32];
// GLOBAL: LEGOBATMAN 0x00a361b0
extern PART_s *Part;
// GLOBAL: LEGOBATMAN 0x0095e148
extern i32 MAXPARTS;
// GLOBAL: LEGOBATMAN 0x00aca018
extern EXPLOSION Explosion[8];
// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 VehicleArea;

DETONATOR_s *Detonator_FindCharacterDetonator(GameObject_s *character);
void Detonator_Explode(DETWORLD_s *world, DETONATOR_s *det, i32 clear_char);
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
void Unk_00535c90(void);
GRAPPLE_s *DynamicGrapple_Detach(void *object);
void Shards_HandleLostObj(WORLDINFO_s *world, GameObject_s *obj);
void Move_CANNON(GameObject_s *object);
void GameCam_NewShake(GAMECAMERA_s *camera, float amount, float duration,
                      float speed);
EXPLOSION *AddExplosion(nuvec_s *position, float radius, float strength,
                        GameObject_s *object, i32 effect, i32 flags, i32 b);
i32 Cheat_IsOn(CHEAT_s *cheat);
void PlayDieSfx(GameObject_s *object);
void PlayerRumblePulse(GameObject_s *object);
i32 AddGameDebrisMomentum(APIDEBRISSYS_s *system, i32 type, nuvec_s *position,
                          nuvec_s *emitter_momentum,
                          nuvec_s *particle_momentum);
void AddPartDebris(PARTDEBRISSYS *sys, i32 index, nuvec_s *position);
void BlowUpSnakeBody(SnakeObject_s *object);
void DestroySnakeBody(GameObject_s *object);
void LoseHitPoints(GameObject_s *obj, i32 count);
void LoseHat(GameObject_s *object);
void Player_ClearContext(GameObject_s *object, i32 mode);
void Player_ResetContexts(GameObject_s *object);
i32 KillGameObject(GameObject_s *obj, i32 reason, i32 unused);
void AddVariableShotDebrisEffect(i32 effect, nuvec_s *position, i32 count,
                                 i16 z_rotation, i16 y_rotation);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
i32 AIScriptSetBaseScriptStateByName(AISCRIPTPROCESS_s *processor, char *name);
void FUN_004c6fa0(GameObject_s *obj_, i32 arg);
i32 qrand(void);
void DebFreeInstantly(i32 *handle);

#define object ((MGO_Obj_s *)obj)
// FUNCTION: LEGOBATMAN 0x0043b970
i32 KillGameObject(GameObject_s *obj, i32 reason, i32 unused) {
  nuvec_s momentum;
  nuvec_s position;
  i32 debris[4];
  i32 requested_reason;
  i32 terminal_kill;
  MGO_Obj_s *rider;
  MGO_Group_s *group;
  MGO_Obj_s *candidate;
  PART_s *part;
  i32 i;
  terminal_kill = 0;
  if (g_unk0093ae64) {
    requested_reason = reason;
    if (reason == 5) {
      reason = 4;
    }
    if (object->b1fc & 0x80) {
      ++g_unk00aca418;
      ++g_unk009ca95c;
    }
    if (object->id == g_unk00936408) {
      DETONATOR_s *det = Detonator_FindCharacterDetonator(obj);
      if (det) {
        Detonator_Explode((DETWORLD_s *)WorldInfo_CurrentlyActive(), det, 1);
      }
    }
    ((void (*)(nuvec_s *, i32))Unk_00535c90)(&object->upper_position, 0);
    ((void (*)(nuvec_s *, i32))Unk_00535c90)(&object->v80, 0);
    ((void (*)(nuvec_s *, i32))Unk_00535c90)(&object->lower_position, 0);
    DynamicGrapple_Detach(obj);
    Shards_HandleLostObj(WORLD, obj);
    i32 part_debris = -1;
    for (i = 0; i < 4; ++i) {
      debris[i] = -1;
    }
    if (reason != 4) {
      if (object->p54->model_flags & 0x4000000) {
        debris[0] = 0x26;
        debris[1] = 0x27;
        debris[2] = 0x28;
      } else if (*(void **)((u8 *)object->p54 + 0x18) == (void *)Move_CANNON) {
        debris[0] = 0x28;
        debris[1] = 0x3d;
      } else if (*(u8 *)((u8 *)object->p54->p24 + 0x144) & 8) {
        GameCam_NewShake(GameCam, 1.0f, 1.0f, 1.0f);
        NewRumbleAllPlayers(1.0f, 0.1f, 0, 0);
        AddExplosion(&object->v80, (f32)((f64)AreaPickupScale * 0.6f), 0.5f,
                     NULL, -1, 0x27, -1);
        if (Cheat_IsOn(&g_unk00936f10[CHEAT_TOWDEATHSTAR])) {
          debris[0] = 0x40;
          debris[1] = 0x41;
          PlaySfx("exp_thermalDet", &object->v80);
        } else {
          if (WORLD && WORLD->area && (*(u8 *)((u8 *)WORLD->area + 0x7c) & 4)) {
            debris[0] = 0x6d;
            debris[1] = 0x24;
            debris[2] = 0x7b;
          } else {
            debris[0] = 0x78;
            debris[1] = 0x79;
            debris[2] = 0x7a;
          }
          part_debris = 1;
          PlaySfx("exp_thermalDet", &object->v80);
        }
      } else if (object->id == g_unk009363fc) {
        GameCam_NewShake(GameCam, 1.0f, 1.0f, 1.0f);
        NewRumbleAllPlayers(0.35f, 0.0f, 2, 0);
        GameAudio_PlaySfx(0x83, &object->v80, 0, 0);
      }
      if (object->context != 0x2b) {
        PlayDieSfx(obj);
      }
      if (object->b1fc & 0x80) {
        PlayerRumblePulse(obj);
      }
      if (object->p54->model_flags & 0x2000) {
        momentum.x = (f32)((f64)object->velocity.x * 0.5);
        momentum.y = object->velocity.y * 0.5;
        momentum.z = object->velocity.z * 0.5;
      } else {
        momentum = v000;
      }
      for (i = 0; i < 4; ++i) {
        if (debris[i] != -1) {
          if (object->p54->model_flags & 0x2000) {
            AddGameDebrisMomentum((APIDEBRISSYS_s *)WORLD->p138, debris[i],
                                  &object->v80, &momentum, &momentum);
          } else {
            AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, debris[i],
                          &object->v80);
          }
        }
      }
      if (part_debris != -1) {
        AddPartDebris(*(PARTDEBRISSYS **)((u8 *)WORLD + 0x13c), part_debris,
                      &object->v80);
      }
      BlowUpSnakeBody((SnakeObject_s *)obj);
    } else {
      DestroySnakeBody((GameObject_s *)obj);
    }
    if (object->context == 0x2b) {
      object->context = -1;
    }
    if (reason == 4) {
      reason = 2;
      terminal_kill = 1;
    }
    if (!(object->p54->model_flags & 0x2000)) {
      object->velocity.x = 0.0f;
      object->velocity.z = 0.0f;
    } else {
      object->velocity.x = (f32)((f64)object->velocity.x * 0.5);
      object->velocity.y = (f32)(0.5 * ((f64)object->velocity.y));
      object->velocity.z = object->velocity.z * 0.5;
    }
    if (reason == 3) {
      reason = 2;
    }
    object->dead = (u8)reason;
    if (object->current_hp > 0 && requested_reason != 4 &&
        requested_reason != 5) {
      LoseHitPoints(obj, object->current_hp);
    }
    object->current_hp = 0;
    if (object->context == 7 || object->weapon_draw_state == 1) {
      object->flags130c |= 0x80000;
    } else if (object->context == 6 || object->weapon_draw_state == 2) {
      object->flags130c &= ~0x80000;
    }
    LoseHat(obj);
    rider = object->rider;
    Player_ClearContext(obj, 1);
    if (rider != NULL && terminal_kill != 0) {
      KillGameObject((GameObject_s *)rider, 4, 0);
    }
    Player_ResetContexts(obj);
    object->flags1418 &= ~0x4000;
    if (object->b1fc & 0x80) {
      if (object->torpedo != NULL) {
        while (object->torpedo->count > 0) {
          AddVariableShotDebrisEffect(
              *(i32 *)(*(u8 **)((u8 *)WORLD->p138 + 8) + 0x2a8),
              &object->torpedo->positions[object->torpedo->count], 30, 0, 0);
          --object->torpedo->count;
        }
      }
      GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
      if (!(object->flags1f8 & 0x40000)) {
        if (object->last_takeover != NULL &&
            (object->last_takeover->rider == NULL ||
             object->last_takeover->rider == object)) {
          Obj_GetSlotPos_004a3fc0((Obj_004a3fc0 *)object->last_takeover,
                                  (nuvec_s *)&position);
          object->saved_position = object->position = object->v8c = position;
        } else {
          SetToLastSafePos(obj);
        }
      }
      GameObjectOrigin(obj);
      AISysGetCharacterPathPos((AISYS_s *)MGO_SYS, (GameObject_s *)obj,
                               (AIPACKET_s *)object->process290, 0xff, 1);
    }
    object->death_timer = 0.0f;
    if (object->dead != 2) {
      object->dead = 1;
    }
    if (object->dead != 2) {
      object->dead = 1;
    }
    if (object->dead == 1) {
      object->v8c = object->position;
    }
    switch ((i8)object->dead) {
    case 2:
      object->death_delay = 0.0f;
      break;
    default:
      object->death_delay = 0.5f;
      break;
    }
    if (object->death_delay <= 0.0f) {
      object->lean_angle = 0;
    }
    if (AIScriptSetBaseScriptStateByName(
            (AISCRIPTPROCESS_s *)object->process290, "BeenKilled")) {
      ProcessAIScript(MGO_SYS, object);
    }
    group = object->group;
    if (group != NULL) {
      group->member_is_alive &=
          ~(u32)((unsigned __int64)1 << object->group_index);
      MGO_Row_s *row = &object->group->rows[object->group_row];
      row->is_alive &=
          ~(u8)((unsigned __int64)1
                << (object->group_index -
                    object->group_row * object->group->count_across));
      if (object->group->leader == (MGO_Member_s *)object) {
        object->group->leader = NULL;
        if (object->group->flags & 4) {
          for (i = object->group->member_count - 1; i >= 0; --i) {
            if (object->group->members[i] != NULL) {
              candidate = object->group->members[i]->owner;
              if (object != candidate && (candidate->flags1fc & 1) != 0 &&
                  (candidate->flags1fc & 0x1000) != 0 && candidate->dead == 0) {
                object->group->leader = (MGO_Member_s *)candidate;
                break;
              }
            }
          }
        } else {
          for (i = 0; i < object->group->member_count; ++i) {
            if (object->group->members[i] == NULL) {
              continue;
            }
            candidate = object->group->members[i]->owner;
            if (candidate != NULL) {
              if (object != candidate && (candidate->flags1fc & 1) != 0 &&
                  (candidate->flags1fc & 0x1000) != 0 && candidate->dead == 0) {
                object->group->leader = (MGO_Member_s *)candidate;
                break;
              }
            } else {
              object->group->members[i] = NULL;
            }
          }
        }
      }
    }
    object->flags480 &= ~0x1000;
    object->alert_timer = 1000000000.0f;
    object->metric380 = 1000000000.0f;
    object->u364 = 0;
    object->u36c = 0;
    object->u37c = 0;
    object->mask270 = 0;
    object->mask13c8 = 0;
    object->u15e8 = 0;
    if ((object->b1fc & 0x80) && object->alert_target != 0) {
      g_unk009c5a14 = 2.5f;
    }
    object->flags480 &= ~0x4000;
    object->f13dc = 0.0f;
    object->alert_target = 0;
    object->u13d8 = 0;
    if (object->reciprocal_target != NULL) {
      object->reciprocal_target->reciprocal_target = NULL;
      object->reciprocal_target = NULL;
    }
    if (g_unk00ab08a0 != NULL) {
      g_unk00ab08a0(obj);
    }
    candidate = (MGO_Obj_s *)Obj;
    for (i = 0; i < HIGHGAMEOBJECT; ++i, ++candidate) {
      if ((candidate->flags1fc & 1) == 0 ||
          (candidate->flags1fc & 0x1000) == 0 || candidate == object) {
        continue;
      }
      if (candidate->context == 0x1b && candidate->force_target == object) {
        FUN_004c6fa0((GameObject_s *)candidate, 0);
      }
      if (candidate->force_target == object) {
        candidate->force_target = NULL;
      }
      if (candidate->collision_target == object) {
        candidate->collision_target = NULL;
      }
    }
    if (object->b24c == -1) {
      BOLT *bolt = ((BOLT *)Bolt);
      for (i = 0; i < 32; ++i, ++bolt) {
        if (bolt->active != 0 && bolt->owner == obj) {
          bolt->owner = NULL;
        }
      }
      part = Part;
      for (i = 0; i < MAXPARTS; ++i, ++part) {
        if ((part->flags148 & 1) != 0 && part->objd4 == obj) {
          part->objd4 = NULL;
        }
      }
      if (Explosion[0].time < Explosion[0].duration &&
          Explosion[0].target == obj) {
        Explosion[0].target = NULL;
      }
      if (Explosion[1].time < Explosion[1].duration &&
          Explosion[1].target == obj) {
        Explosion[1].target = NULL;
      }
      if (Explosion[2].time < Explosion[2].duration &&
          Explosion[2].target == obj) {
        Explosion[2].target = NULL;
      }
      if (Explosion[3].time < Explosion[3].duration &&
          Explosion[3].target == obj) {
        Explosion[3].target = NULL;
      }
      if (Explosion[4].time < Explosion[4].duration &&
          Explosion[4].target == obj) {
        Explosion[4].target = NULL;
      }
      if (Explosion[5].time < Explosion[5].duration &&
          Explosion[5].target == obj) {
        Explosion[5].target = NULL;
      }
      if (Explosion[6].time < Explosion[6].duration &&
          Explosion[6].target == obj) {
        Explosion[6].target = NULL;
      }
      if (Explosion[7].time < Explosion[7].duration &&
          Explosion[7].target == obj) {
        Explosion[7].target = NULL;
      }
    }
    if (terminal_kill != 0 && object->b24c == -1) {
      MGO_Creature_s *creature;
      i32 respawn;
      i32 persistent = 0;
      if (requested_reason != 5) {
        persistent = object->respawnable;
        respawn = 0;
        creature = NULL;
        if ((object->flags1f8 & 0x4000) != 0 &&
            (object->flags1f8 & 0x400) != 0) {
          creature = &MGO_SYS->creatures[object->creature_index];
          respawn = object->respawn_at_origin;
          if (!persistent) {
            u32 limit;
            if ((u8)creature->max_respawn_count != 0xff &&
                object->respawn_locator == NULL) {
              limit =
                  creature->min_respawn_count +
                  ((creature->max_respawn_count - creature->min_respawn_count) *
                   (((u8 *)Game_)[1] - 1)) /
                      9 +
                  1;
            } else {
              limit = object->respawn_count + 1;
            }
            if (object->respawn_count < limit) {
              persistent = 1;
              respawn = 1;
            }
          }
        }
      }
      if (persistent) {
        if (respawn && creature != NULL) {
          object->flags1fc &= ~0x1000;
          object->reset_mode = 1;
          f32 delay = (f32)(1.0 - ((f64)((u8 *)Game_)[1] - 1.0) / 9.0);
          object->spawn_delay = delay;
          if (creature->min_respawn_time > 0.0f &&
              creature->max_respawn_time > 0.0f) {
            object->spawn_delay = creature->max_respawn_time * delay +
                                  creature->min_respawn_time * (1.0f - delay);
          } else {
            object->spawn_delay = (f32)(qrand() * (f64)(1.0f / 65535.0f) * 2.0 *
                                        (f64)object->spawn_delay);
          }
        } else {
          object->invulnerable_timer = 1.0f;
        }
      } else {
        object->flags1fc &= ~0x1000;
        object->reset_mode = 4;
      }
    }
    if (object->torpedo != NULL && (u8)object->b24c == 0xff) {
      FreeTorpedoPacket(&object->torpedo);
      object->torpedo = NULL;
    }
    if (VehicleArea != 0 && (object->b24c == 0 || object->b24c == 1)) {
      DebFreeInstantly(&g_unk0093a4c4[object->b24c]);
    }
    return 1;
  }
  return 1;
}

#undef object

struct PTH_Tab_s {
  char pad0[4];
  u32 f4;
};
struct PTH_P50_s {
  char pad0[8];
  PTH_Tab_s **p8;
  void **pc;
};
struct PTH_Obj_s {
  char pad0[0x50];
  PTH_P50_s *p50;
  char pad54[0x58 - 0x54];
  i16 s58;
  i16 s5a;
  char pad5c[0x80 - 0x5c];
  f32 x80;
  char pad84[4];
  f32 z88;
  char pad8c[0x246 - 0x8c];
  i16 s246;
  char pad248[0x98c - 0x248];
  f32 f98c;
  char pad990[0x9a8 - 0x990];
  PTH_Obj_s *p9a8;
  char pad9ac[0x9d0 - 0x9ac];
  i16 s9d0;
  char pad9d2[0x9db - 0x9d2];
  i8 b9db;
  char pad9dc[0x1158 - 0x9dc];
  PTH_Obj_s *p1158;
  char pad115c[0x131c - 0x115c];
  u8 b131c;
  char pad131d[0x140c - 0x131d];
  u32 f140c;
  char pad1410[0x1418 - 0x1410];
  u32 f1418;
  char pad141c[0x15b0 - 0x141c];
  i16 s15b0;
};

struct ANIMPACKET_s;
void SetFlicker(GameObject_s *object, float duration);
void Player_ClearContext(GameObject_s *object, i32 mode);
void Player_ResetContexts(GameObject_s *object);
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
extern f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                        f32 end_frame, i32 subtract_blend_out);

// FUNCTION: LEGOBATMAN 0x0043c900
void PlayerTakeHit(GameObject_s *obj, GameObject_s *att) {
  PTH_Obj_s *object = (PTH_Obj_s *)obj;
  i32 animation;
  i32 n;
  i32 list[8];
  i32 state;
  if (*(u8 *)&((char *)object)[0x1fc] & 0x80) {
    return;
  }
  u8 variant = object->b131c;
  animation = -1;
  n = 0;
  if (object->b131c == 1 && object->p50->pc[0x3e] != 0) {
    animation = 0x3e;
  } else if (variant != 1) {
    u32 mask;
    PTH_P50_s *p;
    void *a;
    void *b;
    void *c;
    void *d;
    if (((PTH_Obj_s *)att) != 0 && ((PTH_Obj_s *)att)->b9db == 0x26 &&
        ((PTH_Obj_s *)att)->p9a8 == object) {
      mask = ((PTH_Obj_s *)att)->p50->p8[((PTH_Obj_s *)att)->s9d0]->f4 &
             0x1c000000;
    } else {
      mask = 0;
    }
    p = object->p50;
    a = p->pc[0x3d];
    if (a != 0 && (mask == 0 || (p->p8[0x3d]->f4 & mask & 0x1c000000))) {
      list[n++] = 0x3d;
    }
    b = p->pc[0x3e];
    if (b != 0 && (mask == 0 || (p->p8[0x3e]->f4 & mask & 0x1c000000))) {
      list[n++] = 0x3e;
    }
    c = p->pc[0x165];
    if (c != 0 && (mask == 0 || (p->p8[0x165]->f4 & mask & 0x1c000000))) {
      list[n++] = 0x165;
    }
    d = p->pc[0xb8];
    if (d != 0 && (mask == 0 || (p->p8[0xb8]->f4 & mask & 0x1c000000))) {
      list[n++] = 0xb8;
    }
    if (n <= 0) {
      if (a != 0) {
        list[n++] = 0x3d;
      }
      if (b != 0) {
        list[n++] = 0x3e;
      }
      if (c != 0) {
        list[n++] = 0x165;
      }
      if (d != 0) {
        list[n++] = 0xb8;
      }
    }
    if (n > 0) {
      animation = list[qrand() / (0xffff / n + 1)];
    }
  } else {
    animation = -1;
  }
  state = object->b9db;
  if (state == g_unk0096052c) {
    SetFlicker(obj, 0.4f);
    return;
  }
  if (animation != -1 && (g_unk00960578 == -1 || (state != g_unk00960578 &&
                                                  !(object->f1418 & 0x4000)))) {
    i32 saved = object->b131c;
    f32 duration;
    if (object->b9db == 0x1b && object->p9a8 != 0 &&
        object->p9a8->b9db == 0x1c) {
      object->p9a8->b9db = (i8)0xff;
    }
    if ((object->f1418 & 0x800) ||
        (object->p1158 != 0 && (object->p1158->f1418 & 0x800))) {
      Player_ClearContext(obj, 1);
    }
    Player_ResetContexts(obj);
    object->b9db = 0x15;
    object->s9d0 = (i16)animation;
    ResetAnimPacket((ANIMPACKET_s *)((char *)object + 8), animation);
    duration = AnimDuration(object->s15b0, object->s9d0, 0.0f, 0.0f, 1);
    object->f98c = duration;
    if (duration <= 0.0f) {
      object->f98c = 1.0f;
    }
    object->b131c = (u8)saved;
    SetFlicker(obj, 0.4f);
    if (((PTH_Obj_s *)att) != 0) {
      object->s58 = object->s5a = object->s246 =
          (i16)NuAtan2D(((PTH_Obj_s *)att)->x80 - object->x80,
                        ((PTH_Obj_s *)att)->z88 - object->z88);
    }
  } else {
    if (object->f140c & 0x80000000) {
      Player_ClearContext(obj, 1);
      Player_ResetContexts(obj);
    }
  }
}

struct SGO_Action_s {
  char *name;
  u32 flags;
};
// GLOBAL: LEGOBATMAN 0x00942cb0
extern SGO_Action_s *g_unk00942cb0;
struct SGO_Obj_s {
  char pad0[8];
  char anim_packet[0x50 - 8];
  PTH_P50_s *p50;
  struct {
    char pad0[0x24];
    struct {
      char pad0[0x128];
      f32 f128;
    } *p24;
  } *p54;
  i16 s58;
  i16 s5a;
  char pad5c[0x80 - 0x5c];
  nuvec_s v80;
  char pad8c[0x1fc - 0x8c];
  u8 b1fc;
  char pad1fd[0x246 - 0x1fd];
  i16 s246;
  char pad248[0x24c - 0x248];
  i8 b24c;
  char pad24d[0x954 - 0x24d];
  f32 f954;
  char pad958[0x988 - 0x958];
  f32 f988;
  f32 f98c;
  char pad990[0x9d0 - 0x990];
  i16 s9d0;
  char pad9d2[0x9d9 - 0x9d2];
  u8 b9d9;
  char pad9da;
  i8 b9db;
  char pad9dc[0x131c - 0x9dc];
  u8 b131c;
  char pad131d[0x1418 - 0x131d];
  u32 f1418;
  char pad141c[0x15b0 - 0x141c];
  i16 s15b0;
  char pad15b2[0x162c - 0x15b2];
  i16 s162c;
};
struct CHARACTERMODEL_s;
f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);
i32 SpecialMove_VictimIgnoreAttacks(GameObject_s *obj);
int ReturnZero_00433140(i32 character_id);

// FUNCTION: LEGOBATMAN 0x0043cd40
i32 StunGameObject(GameObject_s *obj, GameObject_s *att, float duration,
                   i32 flags) {
  SGO_Obj_s *object = (SGO_Obj_s *)obj;
  SGO_Obj_s *attacker = (SGO_Obj_s *)att;
  i32 list[32];
  i32 n = 0;
  i32 animation = -1;
  if (object == NULL) {
    return 0;
  }
  if (g_unk00960578 != -1 &&
      (object->b9db == g_unk00960578 || (object->f1418 & 0x4000))) {
    return 0;
  }
  if (flags & 0x10000) {
    return 0;
  }
  if (SpecialMove_VictimIgnoreAttacks((GameObject_s *)object)) {
    return 0;
  }
  if (ReturnZero_00433140(object->s15b0)) {
    return 0;
  }
  if (object->b24c == -1 || (flags & 0x80000)) {
    if (flags & 0x8000) {
      if (object->p50->pc[0x123] != 0) {
        list[n++] = 0x123;
      }
    } else if (attacker != NULL && (attacker->b1fc & 0x80) &&
               !(flags & 0x200) && NuRandFloat() < object->p54->p24->f128) {
      if (object->p50->pc[0xba] != 0) {
        list[n++] = 0xba;
      }
      if (object->p50->pc[0x10b] != 0) {
        list[n++] = 0x10b;
      }
      if (object->p50->pc[0x10c] != 0) {
        list[n++] = 0x10c;
      }
    }
    if (animation == -1) {
      if (n == 0) {
        if (object->p50->pc[0xa7] != 0 && object->p50->pc[0xaa] != 0) {
          list[n++] = 0xa7;
        } else if (object->p50->pc[0xa7] != 0) {
          list[n++] = 0xa7;
        } else if (object->p50->pc[0xaa] != 0) {
          list[n++] = 0xaa;
        }
        if (object->p50->pc[0xa8] != 0 && object->p50->pc[0xab] != 0) {
          list[n++] = 0xa8;
        } else if (object->p50->pc[0xa8] != 0) {
          list[n++] = 0xa8;
        } else if (object->p50->pc[0xab] != 0) {
          list[n++] = 0xab;
        }
        if (object->p50->pc[0xa9] != 0 && object->p50->pc[0xac] != 0) {
          list[n++] = 0xa9;
        } else if (object->p50->pc[0xa9] != 0) {
          list[n++] = 0xa9;
        } else if (object->p50->pc[0xac] != 0) {
          list[n++] = 0xac;
        }
        if (!(flags & 0x200) && object->p50->pc[0x3d] != 0) {
          list[n++] = 0x3d;
        }
      }
      if (n > 1) {
        animation = list[qrand() / (0xffff / n + 1)];
      } else if (n == 1) {
        animation = list[0];
      } else {
        animation = object->s162c;
      }
    }
    if (animation != -1) {
      i32 saved = object->b131c;
      object->s9d0 = (i16)animation;
      f32 speed = AnimSpeedZ((CHARACTERMODEL_s *)object->p50, object->s9d0);
      object->f954 = speed;
      if (!(g_unk00942cb0[object->s9d0].flags & 0x20) && object->s9d0 != 0x3d) {
        if (speed <= 0.0f) {
          object->f954 = 1.0f;
        } else if (speed <= (f64)0.8f) {
          object->f954 = 0.8f;
        }
      }
      if (g_unk00942cb0[object->s9d0].flags & 0x20) {
        LoseHat(obj);
      }
      ResetAnimPacket((ANIMPACKET_s *)object->anim_packet, -1);
      Player_ClearContext(obj, 1);
      Player_ResetContexts(obj);
      object->f988 = duration;
      object->b9db = 0x5a;
      if (g_unk00942cb0[object->s9d0].flags & 0x100) {
        object->b9d9 = 1;
        if (object->p50->pc[object->s9d0] != 0 &&
            !(object->p50->p8[object->s9d0]->f4 & 2)) {
          object->f98c =
              AnimDuration(object->s15b0, object->s9d0, 0.0f, 0.0f, 1);
        } else {
          object->f98c = duration;
        }
      } else {
        object->b9d9 = 0;
        if (attacker != NULL) {
          object->s58 = object->s5a = object->s246 = (i16)NuAtan2D(
              attacker->v80.x - object->v80.x, attacker->v80.z - object->v80.z);
        }
        if (object->p50->pc[object->s9d0] != 0 &&
            (object->p50->p8[object->s9d0]->f4 & 2)) {
          if (object->f988 > 0.0f) {
            object->f98c = object->f988;
          } else {
            object->f98c = qrand() * (f64)(1.0f / 65535.0f) * 0.5 + 1.0;
          }
        } else {
          f32 length =
              AnimDuration(object->s15b0, object->s9d0, 0.0f, 0.0f,
                           !((g_unk00942cb0[object->s9d0].flags >> 5) & 1));
          object->f98c = length;
          if (length <= 0.0f) {
            object->f98c = 0.6f;
          }
        }
        if (attacker != NULL) {
          f32 dx = object->v80.x - attacker->v80.x;
          f32 dz = object->v80.z - attacker->v80.z;
          object->s5a = (i16)NuAtan2D(-dx, -dz);
        }
      }
      object->b131c = (u8)saved;
      if (g_unk00942cb0[object->s9d0].flags & 0x20) {
        return 2;
      }
      return 1;
    }
  }
  return 0;
}

// The first row is for action -1.
// GLOBAL: LEGOBATMAN 0x00941f90
SGO_Action_s g_unk00941f90[420] = {{"?", 0},
                                   {"walk", 2},
                                   {"idle", 0x200},
                                   {"fire", 0},
                                   {"run", 4},
                                   {"tiptoe", 1},
                                   {"fall", 0},
                                   {"jump", 0x400},
                                   {"land", 0x800},
                                   {"idle4", 0x200},
                                   {"jump2", 0x400},
                                   {"land2", 0x800},
                                   {"force", 0},
                                   {"flip", 0},
                                   {"flipland", 0},
                                   {"jump3", 0x400},
                                   {"idle2", 0x200},
                                   {"weaponin", 0},
                                   {"weaponout", 0},
                                   {"combojump", 0},
                                   {"comboland", 0},
                                   {"idle3", 0x200},
                                   {"land3", 0x800},
                                   {"shoot", 0x1000},
                                   {"run2", 4},
                                   {"interface", 0},
                                   {"weaponidle", 0},
                                   {"block1", 8},
                                   {"block2", 8},
                                   {"block3", 8},
                                   {"run3", 4},
                                   {"crawl", 0},
                                   {"lunge", 0},
                                   {"lungeland", 0},
                                   {"slam", 0},
                                   {"slamland", 0},
                                   {"open", 0},
                                   {"hover", 0},
                                   {"fly", 0},
                                   {"left", 0},
                                   {"force2", 0},
                                   {"fall2", 0},
                                   {"weaponback", 0},
                                   {"up", 0},
                                   {"pushed", 0},
                                   {"in", 0},
                                   {"out", 0},
                                   {"combo1_1", 0},
                                   {"combo1_2a", 0},
                                   {"combo1_2b", 0},
                                   {"combo1_3a", 0},
                                   {"combo1_3b", 0},
                                   {"combo1_3c", 0},
                                   {"combo1_3d", 0},
                                   {"combo2_1", 0},
                                   {"combo2_2a", 0},
                                   {"combo2_2b", 0},
                                   {"combo2_3a", 0},
                                   {"combo2_3b", 0},
                                   {"combo2_3c", 0},
                                   {"combo2_3d", 0},
                                   {"shoot2", 0x1000},
                                   {"takehit", 0},
                                   {"takehit2", 0},
                                   {"tiptoe2", 1},
                                   {"walk2", 2},
                                   {"deactivated", 0},
                                   {"deactivated2", 0},
                                   {"deactivated3", 0},
                                   {"deactivated4", 0},
                                   {"interface2", 0},
                                   {"interface3", 0},
                                   {"interface4", 0},
                                   {"hoverup", 0},
                                   {"hoverdown", 0},
                                   {"land4", 0x800},
                                   {"fall3", 0},
                                   {"fall4", 0},
                                   {"fire2", 0},
                                   {"eat", 0},
                                   {"right", 0},
                                   {"walkbackwards", 0},
                                   {"punch1_1", 0x40},
                                   {"push", 0},
                                   {"choked", 0},
                                   {"zapped", 0},
                                   {"punch1_2", 0x40},
                                   {"punch1_3", 0x40},
                                   {"combatroll_fire", 0},
                                   {"forwards", 0},
                                   {"fallland", 0},
                                   {"shootleft", 0x2000},
                                   {"shootright", 0x4000},
                                   {"shootback", 0x8000},
                                   {"pulllever", 0},
                                   {"helmeton", 0},
                                   {"build", 0},
                                   {"idle5", 0x200},
                                   {"idle6", 0x200},
                                   {"idle7", 0x200},
                                   {"idle8", 0x200},
                                   {"attack", 0},
                                   {"throw", 0},
                                   {"pickup", 0},
                                   {"drop", 0},
                                   {"grabbed", 0},
                                   {"attacked", 0},
                                   {"slide", 0},
                                   {"communicate", 0},
                                   {"ride", 0},
                                   {"helmeton2", 0},
                                   {"throw2", 0},
                                   {"throw3", 0},
                                   {"ride2", 0},
                                   {"extra_tiptoe", 1},
                                   {"extra_walk", 2},
                                   {"extra_run", 4},
                                   {"extra_fall", 0},
                                   {"extra_idle", 0},
                                   {"extra_weaponidle", 0},
                                   {"backflip", 0},
                                   {"extra_jump", 0},
                                   {"extra_jump2", 0},
                                   {"extra_land", 0},
                                   {"extra_land2", 0},
                                   {"extra_lunge", 0},
                                   {"extra_lungeland", 0},
                                   {"extra_weaponin", 0},
                                   {"extra_weaponout", 0},
                                   {"activate", 0},
                                   {"deactivate", 0},
                                   {"walk3", 2},
                                   {"ride3", 0},
                                   {"ride4", 0},
                                   {"splat", 0},
                                   {"ride5", 0},
                                   {"climb_idle", 0},
                                   {"tightrope_idle", 0},
                                   {"tightrope_move", 0},
                                   {"wallshuffle_idle", 0},
                                   {"wallshuffle_left", 0},
                                   {"wallshuffle_right", 0},
                                   {"putdown", 0},
                                   {"float", 0},
                                   {"tightrope_geton", 0},
                                   {"target", 0},
                                   {"hang_idle", 0},
                                   {"hang_move", 0},
                                   {"glide", 0},
                                   {"punch_behind", 0},
                                   {"tightrope_getoff", 0},
                                   {"change", 0},
                                   {"throw_wait", 0},
                                   {"catch", 0},
                                   {"techno", 0},
                                   {"attract", 0},
                                   {"transfer", 0},
                                   {"sonar", 0},
                                   {"ledge_idle", 0},
                                   {"ledge_left", 0},
                                   {"ledge_right", 0},
                                   {"transform", 0},
                                   {"walljump_wait", 0},
                                   {"walljump", 0},
                                   {"supercarry_pickup", 0},
                                   {"supercarry_idle", 0},
                                   {"supercarry_walk", 0},
                                   {"supercarry_throw", 0},
                                   {"stun", 0},
                                   {"stun2", 0},
                                   {"stun3", 0},
                                   {"stunned", 0x100},
                                   {"stunned2", 0x100},
                                   {"stunned3", 0x100},
                                   {"security", 0},
                                   {"superpush_idle", 0},
                                   {"superpush_push", 0},
                                   {"superpush_pull", 0},
                                   {"superpush_fail", 0},
                                   {"ballooning", 0},
                                   {"throw_quick", 0},
                                   {"backpackfallland", 0},
                                   {"combatroll_jump", 0},
                                   {"combatroll_fall", 0},
                                   {"combatroll_land", 0},
                                   {"recoil", 0},
                                   {"die_air", 0},
                                   {"stun_die1", 0x20},
                                   {"grapple_idle", 0},
                                   {"grapple_up", 0},
                                   {"grapple_down", 0},
                                   {"grapple_hang", 0},
                                   {"idle9", 0x200},
                                   {"idle10", 0x200},
                                   {"ride6", 0},
                                   {"ride7", 0},
                                   {"ride8", 0},
                                   {"ride9", 0},
                                   {"ride10", 0},
                                   {"magnet_walk_metal", 2},
                                   {"magnet_tiptoe", 1},
                                   {"magnet_walk", 2},
                                   {"magnet_run", 4},
                                   {"magnet_jump", 0},
                                   {"magnet_land", 0},
                                   {"dropin", 0},
                                   {"dropout", 0},
                                   {"climb_up", 0},
                                   {"climb_down", 0},
                                   {"climb_left", 0},
                                   {"climb_right", 0},
                                   {"ai_override1", 0},
                                   {"ai_override2", 0},
                                   {"ai_override3", 0},
                                   {"ai_override4", 0},
                                   {"supercarry_putdown", 0},
                                   {"supercarry_bash", 0},
                                   {"supercarry_jump", 0},
                                   {"supercarry_land", 0},
                                   {"supercarry_fallland", 0},
                                   {"ledge_grab", 0},
                                   {"teeter", 0},
                                   {"crawl_idle", 0},
                                   {"crawl_move", 0},
                                   {"swim", 0},
                                   {"wade", 0},
                                   {"spade_dig", 0},
                                   {"winch", 0},
                                   {"attack1", 0},
                                   {"attack2", 0},
                                   {"attack3", 0},
                                   {"attack4", 0},
                                   {"attack5", 0},
                                   {"attack6", 0},
                                   {"attack7", 0},
                                   {"attack8", 0},
                                   {"attack9", 0},
                                   {"attack10", 0},
                                   {"attack11", 0},
                                   {"attack12", 0},
                                   {"attacked1", 0},
                                   {"attacked2", 0},
                                   {"attacked3", 0},
                                   {"attacked4", 0},
                                   {"attacked5", 0},
                                   {"attacked6", 0},
                                   {"attacked7", 0},
                                   {"attacked8", 0},
                                   {"attacked9", 0},
                                   {"attacked10", 0},
                                   {"attacked11", 0},
                                   {"attacked12", 0},
                                   {"fight1", 0x10},
                                   {"fight2", 0x10},
                                   {"fight3", 0x10},
                                   {"fight4", 0x10},
                                   {"fight5", 0x10},
                                   {"fight6", 0x10},
                                   {"fight7", 0x10},
                                   {"fight8", 0x10},
                                   {"fight9", 0x10},
                                   {"fight10", 0x10},
                                   {"fight11", 0x10},
                                   {"fight12", 0x10},
                                   {"fight13", 0x10},
                                   {"fight14", 0x10},
                                   {"fight15", 0x10},
                                   {"jump_trampoline", 0x400},
                                   {"stun_die2", 0x20},
                                   {"stun_die3", 0x20},
                                   {"throw_bottle", 0},
                                   {"bash_bottle", 0},
                                   {"punch2_1", 0x80},
                                   {"punch2_2", 0x80},
                                   {"punch2_3", 0x80},
                                   {"spade_paddle", 0},
                                   {"access_yes", 0},
                                   {"access_no", 0},
                                   {"cannot_paddle", 0},
                                   {"spade_paddle_idle", 0x20200},
                                   {"electriczap", 0},
                                   {"mindcontrol", 0},
                                   {"swim_attack", 0},
                                   {"electricaccess", 0},
                                   {"wheelie", 0},
                                   {"buck", 0},
                                   {"puzzle", 0},
                                   {"key_in_crank", 0},
                                   {"supercarry_fall", 0},
                                   {"ledge_snatch", 0},
                                   {"pickup_hat", 0},
                                   {"dive", 0},
                                   {"whip_stunned", 0x100},
                                   {"security2", 0},
                                   {"monkey_catchthroweat", 0},
                                   {"security3", 0},
                                   {"ride_wheelie", 0},
                                   {"grapple_swing", 0},
                                   {"ride11", 0},
                                   {"ride12", 0},
                                   {"ride13", 0},
                                   {"ride14", 0},
                                   {"ride15", 0},
                                   {"ride16", 0},
                                   {"ride17", 0},
                                   {"ride18", 0},
                                   {"ride19", 0},
                                   {"ride20", 0},
                                   {"ride21", 0},
                                   {"ride22", 0},
                                   {"ride23", 0},
                                   {"ride24", 0},
                                   {"ride25", 0},
                                   {"ride26", 0},
                                   {"attack13", 0},
                                   {"attack14", 0},
                                   {"attack15", 0},
                                   {"attack16", 0},
                                   {"attack17", 0},
                                   {"attack18", 0},
                                   {"attack19", 0},
                                   {"attack20", 0},
                                   {"attack21", 0},
                                   {"attack22", 0},
                                   {"attack23", 0},
                                   {"attack24", 0},
                                   {"attacked13", 0},
                                   {"attacked14", 0},
                                   {"attacked15", 0},
                                   {"attacked16", 0},
                                   {"attacked17", 0},
                                   {"attacked18", 0},
                                   {"attacked19", 0},
                                   {"attacked20", 0},
                                   {"attacked21", 0},
                                   {"attacked22", 0},
                                   {"attacked23", 0},
                                   {"attacked24", 0},
                                   {"superstrength_throw", 0},
                                   {"grapple_grab", 0},
                                   {"sonar2", 0},
                                   {"signal_hover", 0},
                                   {"barge", 0},
                                   {"mc_walk", 0},
                                   {"mc_run", 0},
                                   {"mc_idle", 0},
                                   {"mc_release", 0},
                                   {"mc_zapped", 0},
                                   {"mc_tiptoe", 0},
                                   {"grappleaim", 0},
                                   {"grapplethrow", 0},
                                   {"grapplecatch", 0},
                                   {"grapplewait", 0},
                                   {"grapple_gunout", 0},
                                   {"tightropeaim", 0},
                                   {"tightropethrow", 0},
                                   {"tightropecatch", 0},
                                   {"tightropewait", 0},
                                   {"takehit3", 0},
                                   {"access_open", 0},
                                   {"access_openidle", 0},
                                   {"access_close", 0},
                                   {"access_mindcontrolled", 0},
                                   {"access_scared", 0},
                                   {"access_lovedup", 0},
                                   {"scuba_tiptoe", 0},
                                   {"scuba_walk", 0},
                                   {"scuba_run", 0},
                                   {"scuba_jump", 0},
                                   {"scuba_land", 0},
                                   {"scuba_up", 0},
                                   {"scuba_down", 0},
                                   {"sonar_idle", 0},
                                   {"sonar_tiptoe", 0},
                                   {"sonar_walk", 0},
                                   {"sonar_run", 0},
                                   {"sonar_jump", 0},
                                   {"sonar_land", 0},
                                   {"sonar_fallland", 0},
                                   {"sonar_turn", 0},
                                   {"bomb_idle", 0},
                                   {"bomb_tiptoe", 0},
                                   {"bomb_walk", 0},
                                   {"bomb_run", 0},
                                   {"bomb_jump", 0},
                                   {"bomb_land", 0},
                                   {"bomb_fallland", 0},
                                   {"bomb_detonate", 0},
                                   {"attract_idle", 0},
                                   {"attract_tiptoe", 0},
                                   {"attract_walk", 0},
                                   {"attract_run", 0},
                                   {"attract_jump", 0},
                                   {"attract_land", 0},
                                   {"attract_fallland", 0},
                                   {"glide_jump", 0},
                                   {"glide_land", 0},
                                   {"gasmask_on", 0},
                                   {"gasmask_off", 0},
                                   {"attacked25", 0},
                                   {"attacked26", 0},
                                   {"attacked27", 0},
                                   {"attacked28", 0},
                                   {"attacked29", 0},
                                   {"attacked30", 0},
                                   {"attacked31", 0},
                                   {"attacked32", 0},
                                   {"attacked33", 0},
                                   {"attacked34", 0},
                                   {"attacked35", 0},
                                   {"attacked36", 0},
                                   {"attacked37", 0},
                                   {"attacked38", 0},
                                   {"attacked39", 0},
                                   {"attacked40", 0},
                                   {"whip_crack", 0},
                                   {"whip_crack_left", 0},
                                   {"whip_crack_right", 0},
                                   {"cower", 0},
                                   {"zap_em", 0}};
// GLOBAL: LEGOBATMAN 0x00942cb0
SGO_Action_s *g_unk00942cb0 = &g_unk00941f90[1];
