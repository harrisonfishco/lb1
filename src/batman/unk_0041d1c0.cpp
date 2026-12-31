// batman/unk_0041d1c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet). Runs to 0x0042cbd0:
// calls with register arguments cross 0x004261c0, so it is one source file.

#include "unk_0041d1c0.h"
#include "../gameapi/ai/aisys_unk.h"
#include "../gameapi/anim_unk.h"
#include "../gameapi/apichar_unk.h"
#include "../gameapi/apiobject_load.h"
#include "../gameapi/area_unk.h"
#include "../gameapi/characterdata_unk.h"
#include "../gameapi/charactermodel_unk.h"
#include "../gameapi/cheats_unk.h"
#include "../gameapi/climb_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/fadesys_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/gamecharacterdata_unk.h"
#include "../gameapi/gameobject1144_unk.h"
#include "../gameapi/gameobject_unk.h"
#include "../gameapi/gamepads_unk.h"
#include "../gameapi/gcdata_unk.h"
#include "../gameapi/grabbersys_unk.h"
#include "../gameapi/levelprogress_unk.h"
#include "../gameapi/playeritems_unk.h"
#include "../gameapi/playerprogress_unk.h"
#include "../gameapi/playplane_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/gamelib/socksys_unk.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nu3d/nucamera.h"
#include "../nu2api/nu3d/nudynamiclight_unk.h"
#include "../nu2api/nu3d/nugscn_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "charfixup_unk.h"
#include "gamesave_unk.h"
#include "leveldata_unk.h"
#include "minikitcollection_unk.h"
#include "torpedopacket_unk.h"
#include "unk_0040a860.h"
#include "unk_00431950.h"
#include "worldinfo_type_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
struct RTL_DATA;

f32 DrawGameObjectsFarClip = 20.0f;
f32 DrawGameObjectsVehicleFarClip = 50.0f;

f32 g_unk0093639c = 2.5f;
EXTRAMODEL g_unk009363a0 = {0, -1, 0};
EXTRAMODEL *g_unk009363ac = &g_unk009363a0;
i16 id_DEFAULTCHARACTER[2] = {-1, -1};
i16 id_WEIRDO1 = -1;
i16 id_WEIRDO2 = -1;
i16 id_BATMAN = -1;
i16 id_ROBIN = -1;
u16 id_BATCAR = 65535;
i16 id_ALFRED = -1;
u16 id_HENCHMAN = 65535;
i16 id_BUGGY = -1;
i16 id_GLIDEPACK = -1;
i16 id_RADIOCAR = -1;
i16 id_POLICECAR = -1;
i16 id_TWOFACE = -1;
u16 id_HARLEYQUINN = 65535;
u16 id_CATWOMAN = 65535;
i16 id_CATWOMAN2 = -1;
i16 id_SCARECROW = -1;
i16 id_RIDDLER = -1;
u16 id_MADHATTER = 65535;
i16 id_POISONBATTRAP = -1;
i16 id_CIVVY = -1;
i16 id_WHIP = -1;
i16 id_PENGUIN_BOMB = -1;
i16 id_PENGUIN_GOON = -1;
i16 id_PENGUIN_GOON_GUN = -1;
i16 id_JOKER_GOON = -1;
i16 id_JOKER_GOON_GUN = -1;
i16 id_RIDDLER_GOON = -1;
i16 id_RIDDLER_GOON_GUN = -1;
i16 id_JACKINABOX = -1;
i16 id_MOWER = -1;
u16 id_DODGEM = 65535;
i16 id_GYROCOPTER = -1;
i16 id_CLAYFACE = -1;
i16 id_PENGUIN = -1;
i16 id_UMBRELLA = -1;
u16 id_POISONIVY = 65535;
u16 id_BATBIKE = 65535;
u16 id_BATMOBILE = 65535;
i16 id_RGOON_VAN = -1;
i16 id_RGOON_CAR = -1;
i16 id_MRFREEZE = -1;
i16 id_POLICECHOPPER = -1;
i16 id_FACTORYCANNON = -1;
u16 id_POLICEMAN1 = 65535;
i16 id_POLICEMAN2 = -1;
i16 id_BAT = -1;
i16 id_RAT = -1;
u16 id_BATBOAT = 65535;
u16 id_ROBINJETSKI = 65535;
u16 id_POLICEJETSKI = 65535;
i16 id_HEROSUPERKIT = -1;
i16 id_VILLAINSUPERKIT = -1;
u16 id_ROBINSUB = 65535;
u16 id_PENGUIN_SUB = 65535;
u16 id_PENGUIN_UBOAT = 65535;
u16 id_WATER_CANNON = 65535;
i16 id_PENG_MINES = -1;
i16 id_JOKER = -1;
i16 id_JOKERFORKLIFT = -1;
i16 id_TWO_FACE_TRUCK = -1;
i16 id_DRAGBOMBGROUND = -1;
i16 id_DRAGBOMBAIR = -1;
i16 id_DRAGBOMBWATER = -1;
i16 id_DRAGBOMBBONUS = -1;
i16 id_DRAGBOMBBONUS2 = -1;
u16 id_CROCODILE = 65535;
i16 id_GRABBERCONTROL = -1;
u16 id_BATWING = 65535;
// Keeps FUN_00415c20 alive and static until its address-taking user is in this
// file.

u16 id_SCARECROWPLANE = 65535;
u16 id_BATTANK = 65535;
u16 id_JOKERCOPTER = 65535;
i16 id_JGOONHELI = -1;
u16 id_MANBAT = 65535;
u16 id_KILLERMOTH = 65535;
u16 id_TREX = 65535;
u16 id_RAPTOR = 65535;
u16 id_NIGHTWING = 65535;
i16 id_BATGIRL = -1;
u16 id_JOKERTRUCK = 65535;
u16 id_HARLEY4X4 = 65535;
i16 id_BOMBCAR = -1;
u16 id_STOMPYROBOT = 65535;
u16 id_POLICECHOPPERBOSS = 65535;
i16 id_WRECKINGBALLARM = -1;
u16 id_BATCOPTER = 65535;
u16 id_DUSTBINLORRY = 65535;
u16 id_KILLERCROCJETSKI = 65535;
i16 id_POLICETRUCK = -1;
u16 id_CLOWNWALKER = 65535;
u16 id_CLOWNWALKERP2 = 65535;
i16 id_FBI_AGENT = -1;
i16 id_SWAT_TEAM = -1;
i16 id_RIOT_POLICE = -1;
i16 id_POLICE_MARKSMAN = -1;
i16 id_BANE = -1;
u16 id_COMMIGORDON = 65535;
u16 id_BOSSBOT = 65535;
i16 id_FAIRCRANE = -1;
i16 id_BULLDOZER = -1;
u16 id_WALKERSUIT = 65535;
u16 id_HOVERGUNKER = 65535;
u16 id_RIDDLERJET = 65535;
u16 id_RIDECROC = 65535;
i16 id_DUMMYCHAR = -1;
i16 id_DUMMYCHARB = -1;
i16 id_DUMMYCHARC = -1;
u16 id_POLICEBIKE = 65535;
u16 id_ICECREAMVAN = 65535;
u16 id_BIGMOWER = 65535;
i16 id_FREEZE_GOON = -1;
i16 id_FREEZE_GOON_GUN = -1;
char g_unk00936570[8] = {-1, -1, 0, 0, -1, -1, -1, -1};
CHARFIXUP g_unk00936578[112] = {
    {"weirdo1", &id_WEIRDO1},
    {"weirdo2", &id_WEIRDO2},
    {"batman", &id_BATMAN},
    {"batcar", (i16 *)&id_BATCAR},
    {"robin", &id_ROBIN},
    {"alfred", &id_ALFRED},
    {"henchman", (i16 *)&id_HENCHMAN},
    {"buggy", &id_BUGGY},
    {"glide_pack", &id_GLIDEPACK},
    {"radiocar", &id_RADIOCAR},
    {"policecar", &id_POLICECAR},
    {"twoface", &id_TWOFACE},
    {"harleyquinn", (i16 *)&id_HARLEYQUINN},
    {"catwoman", (i16 *)&id_CATWOMAN},
    {"catwoman2", &id_CATWOMAN2},
    {"scarecrow", &id_SCARECROW},
    {"riddler", &id_RIDDLER},
    {"madhatter", (i16 *)&id_MADHATTER},
    {"poisonbattrap", &id_POISONBATTRAP},
    {"civvy", &id_CIVVY},
    {"whip", &id_WHIP},
    {"PenguinBomb", &id_PENGUIN_BOMB},
    {"p_goon", &id_PENGUIN_GOON},
    {"p_goon_gun", &id_PENGUIN_GOON_GUN},
    {"j_goon", &id_JOKER_GOON},
    {"j_goon_gun", &id_JOKER_GOON_GUN},
    {"r_goon", &id_RIDDLER_GOON},
    {"r_goon_gun", &id_RIDDLER_GOON_GUN},
    {"jackinabox", &id_JACKINABOX},
    {"mower", &id_MOWER},
    {"dodgem", (i16 *)&id_DODGEM},
    {"gyrocopter", &id_GYROCOPTER},
    {"clayface", &id_CLAYFACE},
    {"penguin", &id_PENGUIN},
    {"umbrella", &id_UMBRELLA},
    {"poisonivy", (i16 *)&id_POISONIVY},
    {"batbike", (i16 *)&id_BATBIKE},
    {"batcar", (i16 *)&id_BATMOBILE},
    {"riddlerGoonVan", &id_RGOON_VAN},
    {"riddlerGoonCar", &id_RGOON_CAR},
    {"MrFreeze", &id_MRFREEZE},
    {"policeChopper", &id_POLICECHOPPER},
    {"factoryCannon", &id_FACTORYCANNON},
    {"policeman_1", (i16 *)&id_POLICEMAN1},
    {"policeman_2", &id_POLICEMAN2},
    {"bat", &id_BAT},
    {"rat", &id_RAT},
    {"Bat_Boat", (i16 *)&id_BATBOAT},
    {"RobinJetSki", (i16 *)&id_ROBINJETSKI},
    {"PoliceJetSki", (i16 *)&id_POLICEJETSKI},
    {"mini_waynemansion", &id_HEROSUPERKIT},
    {"mini_arkham", &id_VILLAINSUPERKIT},
    {"robin_sub", (i16 *)&id_ROBINSUB},
    {"PenguinSub", (i16 *)&id_PENGUIN_SUB},
    {"Penguin_uBoat", (i16 *)&id_PENGUIN_UBOAT},
    {"water_cannon", (i16 *)&id_WATER_CANNON},
    {"Penguin_Mine", &id_PENG_MINES},
    {"Joker", &id_JOKER},
    {"jokerforklift", &id_JOKERFORKLIFT},
    {"TwoFaceTruck", &id_TWO_FACE_TRUCK},
    {"dragbombGround", &id_DRAGBOMBGROUND},
    {"dragbombAir", &id_DRAGBOMBAIR},
    {"dragbombWater", &id_DRAGBOMBWATER},
    {"dragBombBonus", &id_DRAGBOMBBONUS},
    {"dragBombBonus2", &id_DRAGBOMBBONUS2},
    {"crocodile", (i16 *)&id_CROCODILE},
    {"GrabberControl", &id_GRABBERCONTROL},
    {"batWing", (i16 *)&id_BATWING},
    {"scarecrowPlane", (i16 *)&id_SCARECROWPLANE},
    {"battank", (i16 *)&id_BATTANK},
    {"JokerHelicopter", (i16 *)&id_JOKERCOPTER},
    {"JGoonHeli", &id_JGOONHELI},
    {"ManBat", (i16 *)&id_MANBAT},
    {"KillerMoth", (i16 *)&id_KILLERMOTH},
    {"t-rex", (i16 *)&id_TREX},
    {"raptor", (i16 *)&id_RAPTOR},
    {"Nightwing", (i16 *)&id_NIGHTWING},
    {"Batgirl", &id_BATGIRL},
    {"jokerVanFP", (i16 *)&id_JOKERTRUCK},
    {"harlequin4x4", (i16 *)&id_HARLEY4X4},
    {"bombCar", &id_BOMBCAR},
    {"stompyRobot", (i16 *)&id_STOMPYROBOT},
    {"policeBossChopper", (i16 *)&id_POLICECHOPPERBOSS},
    {"wrecking_ball_arm", &id_WRECKINGBALLARM},
    {"policeTruckCab", &id_POLICETRUCK},
    {"batCopter", (i16 *)&id_BATCOPTER},
    {"dustbinlorry", (i16 *)&id_DUSTBINLORRY},
    {"killerkrocjetski", (i16 *)&id_KILLERCROCJETSKI},
    {"bossbot", (i16 *)&id_BOSSBOT},
    {"FBI_Agent", &id_FBI_AGENT},
    {"SwatTeam", &id_SWAT_TEAM},
    {"RiotPolice", &id_RIOT_POLICE},
    {"PoliceMarksman", &id_POLICE_MARKSMAN},
    {"Bane", &id_BANE},
    {"CommissionerGordon", (i16 *)&id_COMMIGORDON},
    {"clownWalker", (i16 *)&id_CLOWNWALKER},
    {"clownWalkerP2", (i16 *)&id_CLOWNWALKERP2},
    {"FairCrane", &id_FAIRCRANE},
    {"bulldozer", &id_BULLDOZER},
    {"walkersuit", (i16 *)&id_WALKERSUIT},
    {"hovergunker", (i16 *)&id_HOVERGUNKER},
    {"riddlerJet", (i16 *)&id_RIDDLERJET},
    {"ride_croc", (i16 *)&id_RIDECROC},
    {"dummyChar", &id_DUMMYCHAR},
    {"dummyCharB", &id_DUMMYCHARB},
    {"dummyCharC", &id_DUMMYCHARC},
    {"policebike", (i16 *)&id_POLICEBIKE},
    {"icecreamvan", (i16 *)&id_ICECREAMVAN},
    {"bigmower", (i16 *)&id_BIGMOWER},
    {"f_goon", &id_FREEZE_GOON},
    {"f_goon_gun", &id_FREEZE_GOON_GUN},
    {0, 0},
};
f32 default_mover_extra = 0.05f;
f32 g_unk00936904 = 0.01f;
f32 g_unk00936908 = 10.0f;    // spline_seek_pos
f32 g_unk0093690c = 10.0f;    // spline_seek_ang
f32 g_unk00936910 = 4.0f;     // spline_xoffset_speed_seek
f32 g_unk00936914 = 16384.0f; // spline_xoffset_speed_roll
i32 g_unk00936918 = 1;
i32 g_unk0093691c = 1;
u16 g_unk00936920[6] = {42323, 0, 59038, 65535, 45594, 65535};
nuvec_s g_unk0093692c = {0.0295f, -0.0215f, -0.0548f};
f32 ComplexShadowBase = 25.0f;
i32 g_unk0093693c = 1;
i32 g_unk00936940 = -1;
f32 g_unk00936944 = 0.1f;
u8 g_unk00936b4c[4] = {2, 4, 6};
u8 g_unk00936b50[4] = {1, 3, 5};
u8 g_unk00936b54[4] = {8, 9, 10};
u8 g_unk00936b58[4] = {9, 11, 13};
u8 g_unk00936b5c[4] = {8, 10, 12};
u8 g_unk00936b60[4] = {18, 19, 20};
u8 g_unk00936b64[4] = {3, 5, 7};
u8 g_unk00936b68[4] = {2, 4, 6};
u8 g_unk00936b6c[3] = {15, 16, 17};
u32 g_unk009c5880[8] = {0};
COLLECTION_s g_unk009c58a0 = {0};
COLLECTION_s g_unk009c58b8 = {0};
f32 g_unk009c58d0 = 0.0f;
COLLECTION_s g_unk009c58d4 = {0};
COLLECTION_s g_unk009c58ec = {0};
COLLECTION_s g_unk009c5904 = {0};
struct COLLECTION_s;
COLLECTION_s MiniKitCollection = {0};
COLLECTION_s g_unk009c5934 = {0};
COINPACKET_s g_unk009c594c[2] = {0};
f32 DEFAULT_MOVE_RANGE = 0.0f;
i32 g_unk009c5974 = 0;
i32 addcreature_override_id_check = 0;
i32 g_unk009c5980 = 0;
i32 g_unk009c59c8 = 0;
GAMESAVE_s *Game_ = 0;

static f32 NuFabs(f32 f);
static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);

void FUN_006921e0(NUMTX *m, i32 *a);

static __declspec(noinline) void MtxSetRotationXY_0041d2c0(NUMTX *m, i32 x,
                                                           i32 y) {
  i32 a[3];
  a[0] = x;
  a[1] = y;
  FUN_006921e0(m, a);
}
static void NuVec4Copy(f32 *dst, f32 *src);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static void NuMtxCopyInline(f32 *dst, f32 *src);

struct AIPACKET_s;
struct GameObject_s;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static void NuMtxSetRotationYInline(f32 *m, i32 a);
static void NuMtxRotateXInline(f32 *m, i32 a);
static void NuMtxRotateYInline(f32 *m, i32 a);
static void NuMtxRotateZInline(f32 *m, i32 a);

// Mac order: Collection_CheckDrivingVehicleFn, ..Floating.., ..Flying..,
// VehicleArea_GetCollection, FixUpCharacters (after InitDefaultGame).

extern variptr_u characterbuffer_end;
extern VARIPTR characterbuffer_base;

static i32 Unk0041d780(void) {
  return ((i32)characterbuffer_end.addr) - ((i32)characterbuffer_base.addr);
}

// Collection check callback (address taken), no Mac counterpart.
i32 CollectionCheckUnk0041d790(i32 id) { return id == 2; }

i32 Collection_CheckDrivingVehicleFn(i32 id) {
  if (0) {
    // Called somewhere in this object and optimised out; where isn't known.
    Unk0041d780();
  }
  if (GCDataList[id].floating || GCDataList[id].flying)
    return 0;
  return 1;
}

i32 Collection_CheckFloatingVehicleFn(i32 id) {
  return GCDataList[id].floating;
}

i32 Collection_CheckFlyingVehicleFn(i32 id) { return GCDataList[id].flying; }

typedef struct COLLECTION_s COLLECTION;

COLLECTION *VehicleArea_GetCollection(AREADATA *area) {
  if (area->flags & 4)
    return &MiniKitCollection;
  if ((area->flags & 0x180001) == 0x80001)
    return &g_unk009c5904;
  if ((area->flags & 0x180001) == 0x100001)
    return &g_unk009c5934;
  return &g_unk009c58a0;
}

extern i32 CHARCOUNT;
extern GCDATA g_unk00963cd0;
i32 MakeLayerList_Index(struct CHARACTERMODEL_s *model, i16 *layers, u32 mask);
extern i16 tUNKNOWN;

i32 CharIDFromName(char *name);
void Move_CHARACTER(GameObject_s *);
void Animate_CHARACTER(GameObject_s *);

// from saga legoapi/characters/core/characters.cpp
void FixUpCharacters(CHARFIXUP *fixup) {
  i32 i;

  for (i = 0; i < CHARCOUNT; i++) {
    GCDataList[i] = g_unk00963cd0;
    if (CDataList[i].name_id == -1)
      CDataList[i].name_id = tUNKNOWN;
    if (CDataList[i].move_fn == NULL)
      CDataList[i].move_fn = Move_CHARACTER;
    if (CDataList[i].animate_fn == NULL)
      CDataList[i].animate_fn = (void *)Animate_CHARACTER;
  }

  if (fixup != NULL) {
    while (fixup->name != NULL) {
      if (fixup->id != NULL)
        *fixup->id = (i16)CharIDFromName(fixup->name);
      fixup++;
    }
  }
}

void SetMoveAndAnimateFunctions(u32 a, u32 b, u32 c, u32 d, i32 type,
                                void *move, void *animate, void *postanimate);
void Move_JEDI(GameObject_s *);
void Animate_JEDI(GameObject_s *);
void Move_CANNON(GameObject_s *);
void Animate_CANNON(GameObject_s *obj);
void Move_VEHICLE(GameObject_s *go);
void Animate_VEHICLE(GameObject_s *);
void Move_BEAST(GameObject_s *);
void Animate_BEAST(GameObject_s *);
void Move_CRITTER(GameObject_s *);
void Animate_CRITTER(GameObject_s *);
void Move_DRAGBOMB(GameObject_s *object);

// Batman's version of saga legoapi/characters/core/charconfig.cpp; the
// function names come from the Mac build (same calls, same order).
void ExtraCharacterFixUpAfterConfig(void) {
  SetMoveAndAnimateFunctions(8, 8, 0, 0, -1, (void *)Move_JEDI,
                             (void *)Animate_JEDI, NULL);
  SetMoveAndAnimateFunctions(0, 0, 0x800, 0x800, -1, (void *)Move_CANNON,
                             (void *)Animate_CANNON, NULL);
  SetMoveAndAnimateFunctions(0x2000, 0x2000, 0, 0, -1, (void *)Move_VEHICLE,
                             (void *)Animate_VEHICLE, NULL);
  SetMoveAndAnimateFunctions(0x40000000, 0x40000000, 0, 0, -1,
                             (void *)Move_BEAST, (void *)Animate_BEAST, NULL);
  SetMoveAndAnimateFunctions(0, 0, 0, 0, 7, (void *)Move_CRITTER,
                             (void *)Animate_CRITTER, NULL);
  SetMoveAndAnimateFunctions(0, 0, 0, 0, 7, (void *)Move_CRITTER,
                             (void *)Animate_CRITTER, NULL);
  SetMoveAndAnimateFunctions(0, 0, 0, 0, 13, (void *)Move_VEHICLE,
                             (void *)Animate_VEHICLE, NULL);
  if (id_DRAGBOMBGROUND != -1)
    CDataList[id_DRAGBOMBGROUND].move_fn = Move_DRAGBOMB;
  if (id_DRAGBOMBAIR != -1)
    CDataList[id_DRAGBOMBAIR].move_fn = Move_DRAGBOMB;
  if (id_DRAGBOMBWATER != -1)
    CDataList[id_DRAGBOMBWATER].move_fn = Move_DRAGBOMB;
  if (id_DRAGBOMBBONUS != -1)
    CDataList[id_DRAGBOMBBONUS].move_fn = Move_DRAGBOMB;
  if (id_DRAGBOMBBONUS2 != -1)
    CDataList[id_DRAGBOMBBONUS2].move_fn = Move_DRAGBOMB;
}

void AISysGetCharacterPathPos(AISYS_s *sys, GameObject_s *obj, AIPACKET_s *ai,
                              i32 a, i32 b);

template <class T> static inline T &At(void *base, int off) {
  return *(T *)((char *)base + off);
}

typedef struct CHARACTER_SHADOW_PACKET CHARACTER_SHADOW_PACKET;
struct Unk0062bf20;
void Player_ResetContexts(GameObject_s *object);
void CharShadows_Reset(CHARACTER_SHADOW_PACKET *packet);
void Unk0062bf20_Init(Unk0062bf20 *p);
i32 qrand(void);
struct nuvec_s;
extern nuvec_s v010;

// Batman's version of saga legoapi/characters/core/creature.cpp
// ResetPlayerPacket (the original's character argument is unused).
void FUN_0041db30(GameObject_s *obj, void *unused) {
  i32 i;
  obj->b9ed_lo = 0;
  obj->ground_contact_grace_timer = 0.0f;
  At<f32>(obj, 0x11e4) = 0.0f;
  At<i16>(obj, 0x1304) = 0;
  At<i16>(obj, 0x132e) = 0;
  At<i16>(obj, 0x1306) = 0;
  At<i16>(obj, 0x1308) = 0;
  Player_ResetContexts(obj);
  GAMEPAD_s *pad = obj->p112c;
  At<u32>(obj->p112c, 4) = 0;
  At<u32>(obj->p112c, 8) = 0;
  At<u32>(obj->p112c, 0xc) = 0;
  At<u32>(obj->p112c, 0x10) = 0;
  At<u32>(obj->p112c, 0x14) = 0;
  At<u32>(obj->p112c, 0x18) = 0;
  At<u32>(obj->p112c, 0x1c) = 0;
  At<u32>(obj->p112c, 0x20) = 0;
  At<f32>(obj->p112c, 0x40) = 0.0f;
  At<f32>(obj->p112c, 0x44) = 0.0f;
  At<f32>(obj->p112c, 0x48) = 0.0f;
  At<f32>(obj->p112c, 0x4c) = 0.0f;
  obj->p112c->runtime_flags &= (u16)~2;
  obj->p112c->runtime_flags &= (u16)~4;
  obj->p112c->runtime_flags &= (u16)~0x10;
  obj->flags130c &= ~0x400u;
  At<u32>(obj, 0x11bc) = 0;
  obj->p112c->operator_data = NULL;
  At<f32>(obj, 0x1280) = 0.0f;
  CharShadows_Reset(&obj->shadows);
  for (i = 0; i < 4; ++i) {
    At<u32>(obj, 0x117c + i * 8) = 0;
    At<u32>(obj, 0x1180 + i * 8) = 0;
    At<i8>(obj, 0x1334 + i) = -1;
  }
  obj->terrain_origin_floor_offset = 0.0f;
  obj->fall_recovery_timer = 0.0f;
  Unk0062bf20_Init((Unk0062bf20 *)&obj->glow_position.x);
  At<f32>(obj, 0x1230) = 2000000.0f;
  obj->flags130c &= ~1u;
  At<f32>(obj, 0x1284) = 0.0f;
  At<i16>(obj, 0xb80) = -1;
  At<f32>(obj, 0x1240) = 0.0f;
  At<i16>(obj, 0x12fc) = -1;
  At<i16>(obj, 0x12fe) = qrand() < 0x8000 ? 0x26 : 0x4f;
  At<f32>(obj, 0x1258) = 0.0f;
  for (i = 0; i < 4; ++i) {
    At<u8>(obj, 0x1314 + i) = (u8)(qrand() >> 8);
  }
  obj->flags1310 &= 0xffff9ffbu;
  At<f32>(obj, 0x125c) = 0.0f;
  At<u32>(obj, 0x1150) = 0;
  At<f32>(obj, 0x1260) = 0.0f;
  At<f32>(obj, 0x1268) = 0.0f;
  At<nuvec_s>(obj, 0x1120) = v010;
  // through a pointer: keeps the copy's last store ahead of these
  f32 *v4 = &At<f32>(obj, 0x11f4);
  v4[0] = 0.0f;
  v4[1] = 0.0f;
  v4[2] = 0.0f;
  v4[3] = 0.0f;
  At<u32>(obj, 0x1310) &= 0xfe3fffffu;
  At<f32>(obj, 0x11e8) = 0.0f;
  At<i16>(obj, 0x130a) = -1;
  At<f32>(obj, 0x1338) = 0.0f;
  At<u32>(obj, 0x1344) = 0;
  At<f32>(obj, 0x127c) = 0.0f;
  At<u32>(obj, 0x1348) = 0;
  At<u32>(obj, 0x1350) = 0;
  for (i = 0; i < 2; ++i) {
    if (obj->lights[i].light != NULL) {
      NuDynamicLight::destroy(obj->lights[i].light);
      obj->lights[i].light = NULL;
    }
  }
}

// Batman's version of saga legoapi/characters/core/players.cpp; Mac order
// after ExtraCharacterFixUpAfterConfig and ResetPlayerPacket.
void ResetPlayerAI(GameObject_s *obj) {
  obj->f15d4 = 0.0f;
  obj->b480_5 = 0;
  obj->b480_6 = 0;
  obj->b1410_25 = 0;
  obj->b480_9 = 0;
  obj->p424 = NULL;
  obj->p428 = NULL;
  obj->path_target = 0;
  obj->b15ca = 0;
  obj->b15cb = 0;
  obj->u15d0 = 0;
  obj->b15cc = 0;
  obj->s3b6 = -1;
  obj->s3b8 = -1;
  memset(&obj->u141c, 0, 12);
  obj->u490 = 0;
  obj->u1428 = 0;
  memset(&obj->path, 0, 0x1c);
  obj->b3cd = 0;
  obj->s3b4 = -1;
  obj->b3cc = 0xff;
  AISysGetCharacterPathPos(WORLD->aisys, obj, (AIPACKET_s *)&obj->u290, 0xff,
                           1);
}

void ScaleGameObject(GameObject_s *object);

typedef struct MISSIONSYS_s MISSIONSYS;
struct MISSIONDATA_s;
struct MISSIONSYS_s;
MISSIONDATA_s *Mission_Active(MISSIONSYS_s *ms);
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);
void ReleaseTakeOver(GameObject_s *obj, i32 a);
i32 KillGameObject(GameObject_s *obj, i32 a, i32 b);
void FUN_004c52d0(GameObject_s *obj);

// Batman's version of saga legoapi/characters/core/players.cpp
// DeactivateGameObject (called with 0x41e050 below).
void DeactivateGameObject(GameObject_s *obj) {
  if (obj == NULL)
    return;
  if (obj->p1158 != NULL) {
    if ((obj->flags1f8 & 0x4000) != 0) {
      ReleaseTakeOver(obj, 1);
    } else {
      KillGameObject(obj->p1158, 4, 0);
    }
  }
  FUN_004c52d0(obj);
  obj->flags1fc &= ~0x1000u;
  if (obj->b3c8 != 0xff &&
      AIScriptSetBaseScriptStateByName((AISCRIPTPROCESS_s *)&obj->u290,
                                       "InActive") != 0) {
    obj->b3ce = 0;
    WORLD->aisys->creatures[obj->b3c8].activation_type = 2;
  } else {
    obj->b3ce = 4;
  }
}
extern i32 FreePlay;

void DeactivateCharacter(char *name) {
  if (Mission_Active(NULL) == NULL && name != NULL) {
    GameObject_s *obj = GetNamedGameObject(WORLD->aisys, name);
    if (obj != NULL) {
      if (FreePlay == 0 || (obj->flags1f8 & 0x400) != 0) {
        DeactivateGameObject(obj);
      }
    }
  }
}

void FUN_0041e0c0(GameObject_s *obj) {
  CHARACTERDATA *src = obj->p54;
  obj->scale = src->model_scale;
  obj->f1530 = src->collision_radius;
  obj->bottom1524 = src->bottom;
  obj->top1528 = src->top;
  ScaleGameObject(obj);
}

extern i32 HIGHGAMEOBJECT;
extern GameObject_s *Obj;
void FreeTorpedoPacket(struct TORPEDOPACKET_s **packet);
void RemoveGameObject(GameObject_s *object, i32 unused);

// The original calls this out of line from InitCreature (other file of the
// same unit); the register convention needs a same-TU caller.
static __declspec(noinline) void InitCreatureModelFlags(GameObject_s *obj) {
  if ((obj->p54->game_character->flags13c & 0x8000) != 0) {
    obj->flags1f8 |= 0x20000;
  } else {
    obj->flags1f8 &= ~0x20000u;
  }
}
extern APICHARACTERMODELLIST_s FreePlayModelList[];
extern GameObject_s *Player[8];
extern i16 PlayerList[8];
extern u8 g_unk009cdd08[8];

extern PLAYERPROGRESS PlayerProgress[8];

i32 FUN_0041e150(i32 count) {
  i32 n = 0;
  for (i32 i = 0; i < count; i++) {
    if (g_unk009c5974 == 1 && ((u8 *)FreePlayModelList)[i * 4 + 3] != 4)
      continue;
    char *p = ((char **)Player)[n];
    if (p == 0)
      break;
    if (g_unk009c5974 == 1) {
      PlayerList[n] = *(u16 *)(((u8 *)FreePlayModelList) + i * 4);
    } else if (g_unk009c5974 != 2) {
      PlayerList[n] = *(u16 *)(p + 0x15b0);
    }
    PLAYERPROGRESS *r = &PlayerProgress[n];
    r->active = (*(u32 *)(p + 0x1fc) >> 7) & 1;
    if (p[0x9db] != 6 && p[0x131d] != 2 &&
        ((*(u32 *)(p + 0x130c) & 0x80000) != 0 || p[0x131d] != 0)) {
      r->weapon_out = 1;
    } else {
      r->weapon_out = 0;
    }
    u32 *q = *(u32 **)(p + 0xb88);
    if (q)
      r->coins = *q;
    else
      r->coins = 0;
    r->jump_variant = p[0x131c] == 1;
    if (p[0x257] != 0) {
      r->hitpoints = p[0x15c6];
      r->saved_hitpoints = 4;
    } else {
      r->hitpoints = p[0x15c7];
      r->saved_hitpoints = p[0x1322];
    }
    r->attract_count = *(u32 *)(p + 0x1574);
    r->helmet = *(u16 *)(p + 0x15ac);
    r->powerup_time = *(f32 *)(p + 0x1278);
    g_unk009c5880[n] = *(u32 *)(p + 0x1144);
    u8 *t = *(u8 **)(p + 0x114c);
    if (t)
      g_unk009cdd08[n] = *t;
    else
      g_unk009cdd08[n] = 0;
    n++;
  }
  g_unk009c5974 = 0;
  for (i32 j = n; j < 8; j++)
    PlayerList[j] = 0xffff;
  return n;
}

void FUN_0041e330(char *from, char *to) {
  *(u32 *)(to + 0x112c) = *(u32 *)(from + 0x112c);
  *(u32 *)(to + 0xb88) = *(u32 *)(from + 0xb88);
  *(u32 *)(to + 0xb8c) = *(u32 *)(from + 0xb8c);
  *(u32 *)(to + 0xb94) = *(u32 *)(from + 0xb94);
  *(u32 *)(to + 0x1148) = *(u32 *)(from + 0x1148);
  *(u32 *)(to + 0x114c) = *(u32 *)(from + 0x114c);
  *(u32 *)(to + 0x1130) = *(u32 *)(from + 0x1130);
  *(u8 *)(to + 0x15c6) = *(u8 *)(from + 0x15c6);
  *(u32 *)(to + 0x13c0) = *(u32 *)(from + 0x13c0);
  *(u32 *)(to + 0x1f8) = *(u32 *)(from + 0x1f8);
}

void FUN_0041e3e0() {
  GameObject_s *obj = Obj;
  for (i32 i = 0; i < HIGHGAMEOBJECT; i++, obj++) {
    if ((obj->b1fc & 1) && (obj->flags1f8 & 0x400)) {
      FreeTorpedoPacket(&obj->torpedo);
      RemoveGameObject(obj, 1);
    }
  }
}

i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 unused);
void Hint_SetComplete(i32 id);
extern f32 FRAMETIME;
extern i32 g_unk00960e48;

struct Item41e6f0 {
  i32 f0;
  u32 flags;
};

void FUN_0041e450(LEVELPROGRESS_s *out) {
  if (out) {
    GameObject_s *obj = Obj;
    *(u64 *)((char *)out + 0x2808) = 0;
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, obj++) {
      if ((obj->b1fc & 1) && (obj->flags1f8 & 0x400) && obj->b3ce == 4) {
        *(u64 *)((char *)out + 0x2808) |= (u64)1 << i;
      }
    }
  }
}

struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
void AIScriptProcessorInit(AISYS_s *system, AIPACKET_s *packet,
                           AISCRIPTPROCESS_s *processor, AICREATURE_s *creature,
                           char *script_name, char *start_state_name,
                           i32 can_use_default, AISCRIPT *script,
                           AISTATE *start_state);

void FUN_0041e4f0(GameObject_s *obj) {
  void **slot = (void **)&obj->u290;
  AISCRIPT_s *p = (AISCRIPT_s *)(*slot);
  if (p != 0) {
    if (obj->flags1fc & 0x1000) {
      AIScriptProcessorInit(WORLD->aisys, (AIPACKET_s *)slot,
                            (AISCRIPTPROCESS_s *)slot, 0, 0, 0, 0, p,
                            p->base_state);
    } else {
      AIScriptProcessorInit(WORLD->aisys, (AIPACKET_s *)slot,
                            (AISCRIPTPROCESS_s *)slot, 0, 0, "InActive", 0, p,
                            0);
    }
    obj->u2f4 = 0;
  }
}
// write it here

f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                 f32 end_frame, i32 subtract_blend_out);
extern f32 animduration_blendouttime;
void ResetCharacterIdle(GameObject_s *object, i32 mode, i32 anim) {
  GameObject_s *obj = object;
  if (anim == 0x97 || anim == 0x15f || anim == 0x164)
    return;
  f32 d;
  *(f32 *)((char *)obj + 0x284) = 0.0f;
  CHARACTERMODEL_s *t = obj->p50;
  *(i16 *)((char *)obj + 0x28c) = (i16)anim;
  i32 lo = 0;
  if (((i32 *)t->animations)[(i16)anim] != 0)
    lo = ((u8 **)t->animation_configs)[(i16)anim][0xc];
  if (lo > 0) {
    i32 hi = ((u8 **)t->animation_configs)[(i16)anim][0xd];
    if (hi > lo)
      lo += qrand() / (0xffff / (hi - lo) + 1);
    *(f32 *)((char *)obj + 0x288) =
        AnimDuration(obj->character_id, *(i16 *)((char *)obj + 0x28c), 0.0f,
                     0.0f, 0) *
            lo -
        animduration_blendouttime;
  } else {
    *(f32 *)((char *)obj + 0x288) =
        qrand() * (f64)(1.0f / 65535.0f) * 7.0 + 8.0;
  }
  if (mode > 0) {
    *(f32 *)((char *)obj + 0x280) = 0.0f;
    if (mode > 1)
      *(i16 *)((char *)obj + 0x28e) = -1;
  }
}

void FUN_0041e6f0(i32 *out, i32 *count, i32 a, i32 b, CHARACTERMODEL_s *set) {
  i32 i;
  if (out != 0 && count != 0) {
    *count = 0;
    for (i = 0; i < 0x1a3; i++) {
      if (((i32 *)set->animations)[i] != 0 &&
          (((Item41e6f0 **)set->animation_configs)[i]->flags & 0x10) != 0) {
        if (a == b) {
          if ((((Item41e6f0 **)set->animation_configs)[i]->flags & 0x200000) !=
              0) {
            out[(*count)++] = i;
          }
        } else if ((((Item41e6f0 **)set->animation_configs)[i]->flags &
                    0x200000) == 0) {
          out[(*count)++] = i;
        }
      }
    }
  }
}

static __declspec(noinline) void FUN_0041e790(char *obj, i32 arg) {
  i32 candidates[0x1a3];
  i32 count;
  i32 repetitions;
  i32 minimum;
  i32 maximum;
  CHARACTERMODEL_s *model = *(CHARACTERMODEL_s **)(obj + 0x50);
  u8 *info;
  i32 pick;
  FUN_0041e6f0(candidates, &count, arg, 0x19, model);
  if (count > 0) {
    do {
      pick = count > 1 ? qrand() / (0xffff / count + 1) : 0;
      *(i16 *)(obj + 0x28c) = (i16)candidates[pick];
    } while (count > 1 && (i16)candidates[pick] == *(i16 *)(obj + 0x28e));

    repetitions = 1;
    info = ((u8 **)(*(CHARACTERMODEL_s **)(obj + 0x50))
                ->animation_configs)[*(i16 *)(obj + 0x28c)];
    minimum = info[0xc];

    if (minimum > 0) {
      maximum = info[0xd];
      repetitions = minimum;
      if (maximum > 0 && maximum > minimum) {
        repetitions += qrand() / (0xffff / (maximum - minimum) + 1);
      }
    }
    *(i16 *)(obj + 0x28e) = *(i16 *)(obj + 0x28c);
    if (repetitions > 1 &&
        (*(u32 *)(((u8 **)(*(CHARACTERMODEL_s **)(obj + 0x50))
                       ->animation_configs)[*(i16 *)(obj + 0x28c)] +
                  4) &
         2) == 0) {
      repetitions = 1;
    }
    *(f32 *)(obj + 0x284) = 0.0f;
    *(f32 *)(obj + 0x288) = AnimDuration(*(i16 *)(obj + 0x15b0),
                                         *(i16 *)(obj + 0x28c), 0.0f, 0.0f, 0) *
                                repetitions -
                            animduration_blendouttime;
  } else {
    ResetCharacterIdle((GameObject_s *)obj, 0, arg);
  }
}

struct SGO_Action_s;
extern SGO_Action_s *g_unk00942cb0;

// UpdateCharacterIdle; LB1 has no weapon-idle special case, 0x162c holds the
// forced default idle (-1 when none).
void FUN_0041e930(GameObject_s *obj_) {
  GameObject_s *obj = obj_;
  i32 alternate = 0x19;
  i32 default_idle;
  i32 anim;
  if (obj->p50 == 0) {
    return;
  }
  if (obj->requested_anim != 1 && obj->requested_anim != alternate) {
    default_idle = obj->idle_anim;
  } else if (obj->requested_anim == 1 && obj->previous_animation == alternate) {
    default_idle = 1;
  } else if (obj->requested_anim == alternate && obj->previous_animation == 1) {
    default_idle = obj->requested_anim;
  } else {
    default_idle = -1;
  }
  if (default_idle != -1) {
    ResetCharacterIdle(obj, 1, default_idle);
    return;
  }
  if (obj->requested_anim == 1) {
    *(f32 *)((char *)obj + 0x280) = *(f32 *)((char *)obj + 0x280) + FRAMETIME;
    *(f32 *)((char *)obj + 0x284) = *(f32 *)((char *)obj + 0x284) + FRAMETIME;
    if (*(f32 *)((char *)obj + 0x284) >= *(f32 *)((char *)obj + 0x288) ||
        ((((Unk63a200Ent *)g_unk00942cb0)[*(i16 *)((char *)obj + 0x28c)].flags &
          0x20000) != 0 &&
         obj->idle_anim != *(i16 *)((char *)obj + 0x28c))) {
      if (*(i16 *)((char *)obj + 0x28c) == obj->requested_anim) {
        FUN_0041e790((char *)obj, 1);
      } else {
        ResetCharacterIdle(obj, 1, 1);
      }
    }
    obj->requested_anim = *(i16 *)((char *)obj + 0x28c);
    return;
  }
  anim = obj->requested_anim;
  if (anim == alternate) {
    *(f32 *)((char *)obj + 0x280) = *(f32 *)((char *)obj + 0x280) + FRAMETIME;
    *(f32 *)((char *)obj + 0x284) = *(f32 *)((char *)obj + 0x284) + FRAMETIME;
    if (*(f32 *)((char *)obj + 0x284) >= *(f32 *)((char *)obj + 0x288)) {
      if (*(i16 *)((char *)obj + 0x28c) == anim) {
        FUN_0041e790((char *)obj, anim);
      } else {
        ResetCharacterIdle(obj, 1, anim);
      }
    }
    obj->requested_anim = *(i16 *)((char *)obj + 0x28c);
    return;
  }
  ResetCharacterIdle(obj, 1, obj->idle_anim);
}

extern i32 MiniCutCam;
extern i32 VehicleArea;
extern i32 g_unk009cae58;
extern i32 g_unk009c582c;
i32 GetMenuID();
i32 RotDiff(u16 current, u16 target);
i32 OnOrInsidePlane(nuvec_s *point, nuvec_s *plane_point, nuvec_s *plane_normal,
                    nuvec_s *corrected_point, float normal_offset,
                    float *distance_out);
void FUN_005f9110(nuvec_s *a, nuvec_s *b, nuvec_s *out, i32 mode);
void FUN_0062fce0(GameObject_s *obj);

// KeepOnScreen
void FUN_0041eb50(GameObject_s *obj) {
  f32 previous_keep_time = At<f32>(obj, 0x1238);
  i32 controlled = 0;
  i32 index;
  i32 two_players;
  i32 constrained;
  f32 push_distance;
  nuvec_s movement;
  At<f32>(obj, 0x1238) = 0.0f;
  if (g_unk009cae58 != 0 || (At<u32>(obj, 0x1414) & 0x40000000) != 0) {
    return;
  }
  for (index = 0; index < 8; ++index) {
    char *controller = ((char **)Player)[index];
    if (controller != 0 && At<u8>(controller, 0x9db) == 0x51 &&
        At<char *>(controller, 0x9bc) != 0 &&
        At<void *>(At<char *>(controller, 0x9bc), 0xb8) == obj) {
      controlled = 1;
    }
  }
  if (!(At<u8>(obj, 0x1fc) & 0x80) && !controlled) {
    return;
  }
  if (At<u8>(obj, 0x257) != 0 || At<u8>(obj, 0x9db) == 0x2b) {
    return;
  }
  if (!(At<u32>(obj, 0x1410) & 0x400000)) {
    return;
  }
  if (At<u8>(obj, 0x9db) == 0xf || At<u8>(obj, 0x9db) == 0x68 ||
      At<u8>(obj, 0x9db) == 0x47 || At<u8>(obj, 0x9db) == 0x1f ||
      At<u8>(obj, 0x9db) == 0x46 || At<u8>(obj, 0x9db) == 0x6b ||
      At<u8>(obj, 0x9db) == 0x6c || At<u8>(obj, 0x9db) == 0x51) {
    return;
  }
  if (MiniCutCam != 0 || GetMenuID() != -1) {
    return;
  }
  if (VehicleArea == 0) {
    if (obj == (GameObject_s *)((char **)Player)[0] &&
        ((char **)Player)[1] != 0 &&
        (!(At<u8>(((char **)Player)[1], 0x1fc) & 0x80) ||
         At<u8>(((char **)Player)[1], 0x9db) == 0x2b)) {
      return;
    }
    if (obj == (GameObject_s *)((char **)Player)[1] &&
        ((char **)Player)[0] != 0 &&
        (!(At<u8>(((char **)Player)[0], 0x1fc) & 0x80) ||
         At<u8>(((char **)Player)[0], 0x9db) == 0x2b)) {
      return;
    }
  }
  two_players = ((char **)Player)[0] != 0 &&
                (At<u8>(((char **)Player)[0], 0x1fc) & 0x80) &&
                ((char **)Player)[1] != 0 &&
                (At<u8>(((char **)Player)[1], 0x1fc) & 0x80);
  push_distance = VehicleArea != 0 ? At<f32>(obj->p54->game_character, 0xac)
                                   : At<f32>(obj->p54->game_character, 0xb0);
  movement = At<nuvec_s>(obj, 0x68);
  constrained = 0;
  if (OnOrInsidePlane(&At<nuvec_s>(obj, 0x80), &PlayPlane->point,
                      &PlayPlane->normal, 0, 0.0f, 0)) {
    FUN_005f9110(&PlayPlane->normal, &movement, &movement, 0);
    movement.x += PlayPlane->normal.x * push_distance;
    movement.z += PlayPlane->normal.z * push_distance;
    constrained = 1;
  }
  if (OnOrInsidePlane(&At<nuvec_s>(obj, 0x80), &PlayPlane[2].point,
                      &PlayPlane[2].normal, 0, -At<f32>(obj, 0x1dc), 0)) {
    FUN_005f9110(&PlayPlane[2].normal, &At<nuvec_s>(obj, 0x68), &movement, 0);
    movement.x += PlayPlane[2].normal.x * push_distance;
    movement.z += PlayPlane[2].normal.z * push_distance;
    constrained = 1;
  } else if (OnOrInsidePlane(&At<nuvec_s>(obj, 0x80), &PlayPlane[1].point,
                             &PlayPlane[1].normal, 0, -At<f32>(obj, 0x1dc),
                             0)) {
    FUN_005f9110(&PlayPlane[1].normal, &At<nuvec_s>(obj, 0x68), &movement, 0);
    movement.x += PlayPlane[1].normal.x * push_distance;
    movement.z += PlayPlane[1].normal.z * push_distance;
    constrained = 1;
  }
  if (VehicleArea != 0 || g_unk009c582c == 0 ||
      (two_players && abs(RotDiff(0, At<u16>(GameCam, 0x1f8))) > 0x2000)) {
    if (OnOrInsidePlane(&At<nuvec_s>(obj, 0x80), &PlayPlane[4].point,
                        &PlayPlane[4].normal, 0, -At<f32>(obj, 0x1e0), 0)) {
      index = At<f32>(GameCam, 0x114) <= 0.0f ? 0 : 5;
    } else if (OnOrInsidePlane(&At<nuvec_s>(obj, 0x80), &PlayPlane[3].point,
                               &PlayPlane[3].normal, 0, -At<f32>(obj, 0x1e0),
                               0)) {
      index = At<f32>(GameCam, 0x114) <= 0.0f ? 5 : 0;
    } else {
      index = -1;
    }
    if (index != -1) {
      FUN_005f9110(&PlayPlane[index].normal, &At<nuvec_s>(obj, 0x68), &movement,
                   0);
      movement.x += PlayPlane[index].normal.x * push_distance;
      movement.z += PlayPlane[index].normal.z * push_distance;
      constrained = 1;
    }
  }
  if (constrained) {
    At<f32>(obj, 0x200) = movement.x;
    At<f32>(obj, 0x208) = movement.z;
    At<f32>(obj, 0x1238) = previous_keep_time + FRAMETIME;
    FUN_0062fce0(obj);
  } else {
    At<f32>(obj, 0x1238) = 0.0f;
  }
}
extern f32 g_unk009ca98c;
u16 SeekRot(u16 current, u16 target, f32 rate);
f32 SeekValF(f32 current, f32 target, f32 rate);
void SeekVec(nuvec_s *result, nuvec_s *current, nuvec_s *target, f32 rate);
void MoveSplinePosition(struct SPLINEPOS_s *position, f32 distance);
void PointAlongSpline(nugspline_s *spline, f32 along, nuvec_s *position,
                      u16 *angle, u16 *pitch, i32 looping);
f32 FUN_004b8940(GameObject_s *obj, f32 *out);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);
void APIObjectVelocities(GameObject_s *object);
void GameObjectOrigin(GameObject_s *object);
i32 FUN_00631c30(GameObject_s *o);

// MovePlayerSpline
// Fields of GameObject_s that FUN_0041f150 and MovePlayer use.
struct Unk41f700Techno {
  u8 pad00[0x83];
  u8 target_mode; // 0x83
  u8 pad84[0xb8 - 0x84];
  GameObject_s *controlled_player; // 0xb8
};

void FUN_0041f150(GameObject_s *obj) {
  GameObject_s *object = obj;
  GAMEPAD_s *pad = object->p112c;
  f32 speed;
  f32 distance;
  f32 hover;
  nuvec_s position;
  nuvec_s offset;
  u32 pitch;
  u32 angle;
  i32 diff;
  i32 roll;

  object->previous_floor_height = object->f21c;
  object->start_position = object->position;
  object->v98 = object->collision_position;
  object->previous_ground_flags = object->ground_flags;
  pad->previous_input_angle = pad->input_angle;
  pad->previous_input_magnitude = pad->input_magnitude;
  object->previous_movement_angle = object->movement_angle;
  object->flags1410 &= ~0x40000;

  if (object->b254 != 0) {
    object->offscreen_time = 0.0f;
  } else {
    object->offscreen_time += FRAMETIME;
  }
  if (object->character_context == 0x2b) {
    f32 braking = object->context_timer;
    object->context_timer = braking + FRAMETIME;
  }

  if ((f64)object->run_speed_override != 1000000000.0) {
    speed = object->run_speed_override;
  } else {
    speed = object->p54->game_character->run_speed;
  }
  distance = FRAMETIME * speed;
  MoveSplinePosition(&object->movement_spline_position, distance);
  PointAlongSpline(object->movement_spline_position.spline,
                   object->movement_spline_position.along, &position,
                   (u16 *)&angle, (u16 *)&pitch,
                   object->movement_spline_position.looping);
  if (distance < 0.0f) {
    angle += 0x8000;
    pitch = (u16)-pitch;
  }
  object->movement_facing_angle = angle;
  object->movement_angle = object->facing_angle =
      SeekRot(object->facing_angle, angle, g_unk0093690c);
  object->pitch_angle = SeekRot(object->pitch_angle, -pitch, g_unk0093690c);

  object->movement_spline_lateral_speed =
      SeekValF(object->movement_spline_lateral_speed,
               -object->movement_spline_offset.x, g_unk00936910);
  object->movement_spline_offset.x +=
      object->movement_spline_lateral_speed * FRAMETIME;
  if (object->movement_spline_offset.x != 0.0f ||
      object->movement_spline_offset.y != 0.0f ||
      object->movement_spline_offset.z != 0.0f) {
    NuVecRotateX(&offset, &object->movement_spline_offset, object->pitch_angle);
    NuVecRotateY(&offset, &offset, object->movement_angle);
    NuVecAdd(&position, &position, &offset);
  }

  if ((object->flags1414 & 0x8000) != 0) {
    hover = FUN_004b8940(obj, 0);
    hover += object->collision_position.y - object->lower_position.y;
    object->f21c = GameShadow(obj, &position, g_unk009ca98c, 0x1f);
    if (object->f21c == 2000000.0) {
      position.y = SeekValF(object->position.y, hover, 5.0f);
    } else {
      hover += object->f21c;
      position.y = SeekValF(object->position.y, hover, 5.0f);
      if (position.y < object->f21c) {
        position.y = object->f21c;
      }
    }
  }
  if (object->delayed_turn_timer > 0.0f && FUN_00631c30(obj) == 0 &&
      object->character_context != 0x36 && object->character_context != 0x3a) {
    object->delayed_turn_timer -= FRAMETIME;
  }

  SeekVec(&object->position, &object->position, &position, g_unk00936908);
  NuVecSub(&object->velocity, &object->position, &object->start_position);
  NuVecScale(&object->velocity, &object->velocity, 1.0f / FRAMETIME);
  object->b15c2 = 0;

  if (object->p54->game_character->banking > 0.0f) {
    if (object->character_context != 0x2a &&
        object->character_context != 0x36 &&
        object->character_context != 0x3a) {
      roll = (i32)((f32)(RotDiff(object->previous_movement_angle,
                                 object->movement_angle) *
                         object->p54->game_character->banking) /
                   FRAMETIME);
      f32 lateral = object->movement_spline_lateral_speed;
      roll += (i32)(lateral * g_unk00936914);
    } else {
      roll = 0;
    }
    object->movement_lean_angle =
        SeekRot(object->movement_lean_angle, roll, 5.0f);
  }
  APIObjectVelocities(obj);
  GameObjectOrigin(obj);
}

struct CHARCONTEXTINFO_s;
typedef struct CHARCONTEXTINFO_s CHARCONTEXTINFO;
extern CHARCONTEXTINFO *CInfo;
extern u32 g_unk0095f740; // GAMEPAD_DUP
extern u32 g_unk0095f744; // GAMEPAD_DDOWN
extern u32 g_unk0095f748; // GAMEPAD_DLEFT
extern u32 g_unk0095f74c; // GAMEPAD_DRIGHT
extern u32 GAMEPAD_LIFT;
extern f32 g_unk0095f780;
extern f32 g_unk0093af9c; // OFFSCREEN_CATCHUP_TIME
extern f32 ai_moveradius;
extern f32 drop_back_in_timer;
extern u16 g_unk00a96380[2]; // PlayerPadCurrentAngle
extern f32 g_unk00a97b90[2]; // PlayerPadPreviousSpeed
extern u16 g_unk00a97b98[2]; // PlayerPadPreviousAngle
extern f32 g_unk00a97b9c[2]; // PlayerPadCurrentSpeed
extern f32 g_unk00a97bac[2]; // time left before the pad history may repeat
extern i32 LIFTPLAYER;
extern u16 g_unk00acb6a0[2]; // Hub_PadAngle
extern f32 g_unk00acb6b4[2]; // Hub_PadSpeed
struct GAMEPAD_s;
f32 FUN_005a2b30(GameObject_s *object);
i32 GamePad_Waggle(GAMEPAD_s *pad);
i32 GetUnk0093618c();
NUANG NuAngSub(NUANG a, NUANG b);
extern "C" f32 NuFsqrt(f32 f);
void ShoveSystemCheckGameObject(GameObject_s *game_object);
i32 MovePlayer_Rails(GameObject_s *obj);
void FUN_004bc680(GameObject_s *go);
i32 FUN_004bcae0(GameObject_s *o);
void FUN_004ba1a0(GameObject_s *obj);
void FUN_004d1100(struct Unk4d1100Obj *object);
i32 Unk_004d5280(GameObject_s *obj);

void MovePlayer(GameObject_s *obj) {
  GameObject_s *object = obj;
  GAMEPAD_s *pad = object->p112c;
  i32 analog_x;
  i32 analog_y;
  i32 menu_id;
  i32 index;
  f32 x;
  f32 z;
  f32 magnitude;
  f32 inverse;
  f32 speed;
  f32 run_speed;
  f32 walk_speed;
  nuvec_s input;
  nuvec_s axis;
  nuvec_s delta;
  i32 angle;

  FRAME_PAD *bound_pad = pad->bound_pad;
  object->flags130c &= ~0x800000;
  if (bound_pad != NULL) {
    analog_x = bound_pad->analog_left_x;
    analog_y = bound_pad->analog_left_y;
  } else {
    analog_x = analog_y = 0;
  }
  if (pad->input_magnitude != pad->previous_input_magnitude) {
    pad->magnitude_changed = 1;
  }
  object->previous_floor_height = object->f21c;
  object->start_position = object->position;
  object->v98 = object->collision_position;
  object->previous_ground_flags = object->ground_flags;
  pad->previous_input_angle = pad->input_angle;
  pad->previous_input_magnitude = pad->input_magnitude;
  object->previous_movement_angle = object->movement_angle;
  object->flags1410 &= ~0x40000;
  if (object->b254 != 0) {
    object->offscreen_time = 0.0f;
  } else {
    object->offscreen_time += FRAMETIME;
  }
  if (object->character_context == 0x2b) {
    object->context_timer += FRAMETIME;
  }
  if (!object->b1414_28) {
    if (object->b257) {
      if (object->p54->game_character->on_rails) {
        MovePlayer_Rails(obj);
      }
      return;
    }
    pad->waggle = 0;
    pad->waggle_magnitude = 0.0f;
    object->excluded_platform_id = -1;
    object->catch_up = 0;
    menu_id = GetMenuID();
    if (object->player_active && !object->ai_override_control) {
      if (FadeSys.fade > 0.0f || g_unk009cae58 != 0 || MiniCutCam == 2 ||
          (menu_id != -1 && menu_id != 14 && menu_id != 15 && menu_id != 16)) {
        input.x = input.z = 0.0f;
        pad->input_mode = 1;
        pad->input_direction_x = pad->input_direction_z = pad->input_magnitude =
            0.0f;
      } else if ((i32)object->p112c == GetUnk0093618c()) {
        pad->input_magnitude = 0.0f;
      } else {
        if ((pad->buttons_held & (g_unk0095f740 | g_unk0095f744 |
                                  g_unk0095f748 | g_unk0095f74c)) != 0) {
          x = (pad->buttons_held & g_unk0095f748) != 0   ? -127.5f
              : (pad->buttons_held & g_unk0095f74c) != 0 ? 127.5f
                                                         : 0.0f;
          z = (pad->buttons_held & g_unk0095f744) != 0   ? -127.5f
              : (pad->buttons_held & g_unk0095f740) != 0 ? 127.5f
                                                         : 0.0f;
          if (x != 0.0f || z != 0.0f) {
            pad->input_mode = 1;
          }
        } else {
          x = (f32)((f64)analog_x - 127.5);
          z = (f32) - ((f64)analog_y - 127.5);
          if (x * x + z * z < 1806.25) {
            z = x = 0.0f;
          } else if (x != 0.0f || z != 0.0f) {
            pad->input_mode = 2;
          }
        }
        input.x = (f32)(x * (f64)0.007843138f);
        input.z = (f32)(z * (f64)0.007843138f);
        angle = NuAtan2D(input.x, input.z);
        axis.x = axis.y = 0.0f;
        axis.z = NuFabs(input.x) > NuFabs(input.z) ? NuFabs(input.x)
                                                   : NuFabs(input.z);
        NuVecRotateY(&input, &axis, angle);
        magnitude = NuFsqrt(input.x * input.x + input.z * input.z);
        if (magnitude < (f64)0.2f) {
          speed = 0.0f;
        } else if (object->p54->protocol &&
                   ((object->b24c != -1 && object->shield_state < 3) ||
                    (object->b24c == -1 && object->current_hp < 3))) {
          speed = object->p54->game_character->walk_speed;
        } else if (magnitude < 0.5f &&
                   !object->p54->game_character->no_tiptoe) {
          speed = object->p54->game_character->tiptoe_speed;
        } else if (magnitude < (f64)0.8f) {
          speed = object->p54->game_character->walk_speed;
        } else {
          speed = object->p54->game_character->run_speed;
        }
        index = -1;
        if ((char *)object == ((char **)Player)[0]) {
          index = 0;
        } else if ((char *)object == ((char **)Player)[1]) {
          index = 1;
        }
        if (index != -1) {
          if (pad->input_mode == 1) {
            if (g_unk00a97bac[index] <= 0.0f ||
                (speed != 0.0f && (speed != g_unk00a97b9c[index] ||
                                   pad->input_angle != g_unk00a96380[index]))) {
              g_unk00a97b90[index] = g_unk00a97b9c[index];
              g_unk00a97b98[index] = g_unk00a96380[index];
              g_unk00a97b9c[index] = pad->input_magnitude;
              g_unk00a96380[index] = pad->input_angle;
              g_unk00a97bac[index] = g_unk0095f780;
            }
          } else {
            g_unk00a97b90[index] = g_unk00a97b9c[index];
            g_unk00a97b98[index] = g_unk00a96380[index];
            g_unk00a97b9c[index] = pad->input_magnitude;
            g_unk00a96380[index] = pad->input_angle;
            g_unk00a97bac[index] = 0.0f;
          }
        }
        pad->input_magnitude = speed;
        pad->input_direction_z = input.x;
        pad->input_direction_x = input.z;
        if (pad->input_magnitude > 0.0f) {
          pad->input_angle = NuAtan2D(pad->input_direction_z, input.z);
        }
        pad->waggle = GamePad_Waggle(object->p112c);
        pad->waggle_magnitude = (char *)object == ((char **)Player)[0] ||
                                        (char *)object == ((char **)Player)[1]
                                    ? FUN_005a2b30(object)
                                    : 0.0f;
      }
    } else {
      if (object->dont_move) {
        pad->input_magnitude = 0.0f;
        object->p112c->buttons_held = 0;
        object->p112c->buttons_pressed = 0;
      } else if (object->control_rotational == 1) {
        pad->input_direction_x = pad->input_direction_z = pad->input_magnitude =
            0.0f;
        pad->input_mode = 1;
      } else if (object->character_context == 0x17 &&
                 !object->can_move_when_deactivated) {
        pad->input_magnitude = 0.0f;
      } else {
        if (object->character_context == 0x43 && object->b9dd == 5 &&
            object->p1578 != NULL) {
          if (object->movement_position.x == object->position.x &&
              object->movement_position.y == object->position.y &&
              object->movement_position.z == object->position.z) {
            pad->input_angle = 0;
            pad->input_direction_x = pad->input_direction_z =
                pad->input_magnitude = 0.0f;
          } else {
            magnitude = NuVecDist(&object->movement_position,
                                  &object->launch_origin, NULL);
            pad->input_magnitude = magnitude / ai_moveradius;
            if (pad->input_magnitude > 1.0f) {
              pad->input_magnitude = 1.0f;
            }
            pad->input_angle = 0;
            pad->input_direction_x = pad->input_direction_z = 0.0f;
          }
        } else {
          delta.x = object->movement_position.x - object->position.x;
          delta.z = object->movement_position.z - object->position.z;
          if (delta.x == 0.0f && delta.z == 0.0f) {
            pad->input_angle = 0;
            pad->input_direction_x = pad->input_direction_z =
                pad->input_magnitude = 0.0f;
          } else {
            magnitude = NuFsqrt(delta.x * delta.x + delta.z * delta.z);
            pad->input_magnitude = magnitude / ai_moveradius;
            if (pad->input_magnitude > 1.0f) {
              pad->input_magnitude = 1.0f;
            }
            inverse = 1.0f / magnitude;
            pad->input_direction_x = inverse * delta.x;
            inverse *= delta.z;
            pad->input_direction_z = inverse;
            pad->input_angle = NuAtan2D(pad->input_direction_x, inverse);
            pad->input_angle =
                NuAngSub(pad->input_angle, At<NUANG>(GameCam, 0x1fc));
          }
        }
        pad->input_mode = 1;
      }
      if (object->context_target_position != NULL) {
        pad->input_magnitude = 0.0f;
      } else {
        run_speed = object->run_speed_override != 1000000000.0
                        ? object->run_speed_override
                        : object->p54->game_character->run_speed;
        walk_speed = object->walk_speed_override != 1000000000.0
                         ? object->walk_speed_override
                         : object->p54->game_character->walk_speed;
        if (object->zero_acceleration) {
          pad->input_magnitude = 0.0f;
        } else {
          pad->input_magnitude *= run_speed;
        }
        if (!object->ai_intermediate_target &&
            pad->input_magnitude <
                object->p54->game_character->tiptoe_speed * 0.5) {
          pad->input_magnitude = 0.0f;
        }
        if (!object->ai_following_formation) {
          if (object->goal_speed_mode != 0) {
            if (object->goal_speed_mode == 1) {
              if (pad->input_magnitude > walk_speed) {
                pad->input_magnitude = walk_speed;
              }
            } else if (object->goal_speed_mode == 2) {
              if (pad->input_magnitude >
                  object->p54->game_character->tiptoe_speed) {
                pad->input_magnitude =
                    object->p54->game_character->tiptoe_speed;
              }
            }
          }
        }
        if (!object->creature && !object->catch_up_forbidden &&
            (object->offscreen_time >= g_unk0093af9c ||
             (object->b254 == 0 && !object->tag_disabled &&
              drop_back_in_timer > 0.0f)) &&
            pad->input_magnitude + (f64)0.001f >= walk_speed) {
          object->catch_up = 1;
        }
      }
      object->p112c->operator_data = object->look_target;
    }
    if (object->player_active &&
        ((char *)object == ((char **)Player)[0] ||
         (char *)object == ((char **)Player)[1]) &&
        (menu_id == 14 || menu_id == 15 || menu_id == 16)) {
      index = (char *)object != ((char **)Player)[0];
      g_unk00acb6b4[index] = pad->input_magnitude;
      g_unk00acb6a0[index] = pad->input_angle;
      pad->input_mode = 1;
      pad->input_magnitude = 0.0f;
      pad->input_direction_x = pad->input_direction_z = 0.0f;
    }
    if (pad->input_magnitude > 0.0f) {
      pad->animation_input_magnitude = pad->input_magnitude;
      pad->animation_input_angle = pad->input_angle;
    }
    if (object->character_context == 0x3b ||
        object->character_context == 0x39) {
      return;
    }
    object->b15c2 = 2;
    ShoveSystemCheckGameObject(obj);
    if (object->p54->game_character->b144_3) {
      FUN_004bc680(obj);
    } else if (!Unk_004d5280(obj) && !MovePlayer_Rails(obj) &&
               !FUN_004bcae0(obj)) {
      if (object->p54->vehicle) {
        FUN_004ba1a0(obj);
      } else {
        FUN_004d1100((struct Unk4d1100Obj *)obj);
      }
    }
    if (LIFTPLAYER != 0 && menu_id == -1 && !object->b257 &&
        object->character_context != 0x2b &&
        !object->p54->game_character->dont_move_character &&
        (CInfo[object->character_context].flags & 0x10000000000) == 0 &&
        object->player_active && (pad->buttons_held & GAMEPAD_LIFT) != 0 &&
        (i32)pad != GetUnk0093618c()) {
      if (object->character_context == 0x51 && object->context_object != NULL &&
          ((Unk41f700Techno *)object->context_object)->target_mode == 1 &&
          ((Unk41f700Techno *)object->context_object)->controlled_player !=
              NULL) {
        ((Unk41f700Techno *)object->context_object)
            ->controlled_player->position.y += FRAMETIME * 1.5;
        ((Unk41f700Techno *)object->context_object)
            ->controlled_player->velocity.y = 0.0f;
        ((Unk41f700Techno *)object->context_object)
            ->controlled_player->ground_flags = 0;
        ((Unk41f700Techno *)object->context_object)
            ->controlled_player->terrain_contact_mask = 0;
        if (((Unk41f700Techno *)object->context_object)
                ->controlled_player->character_context == 0x33) {
          ((Unk41f700Techno *)object->context_object)
              ->controlled_player->character_context = -1;
        }
      } else {
        object->position.y += FRAMETIME * 1.5;
        object->velocity.y = 0.0f;
        object->ground_flags = 0;
        object->terrain_contact_mask = 0;
        if (object->character_context == 0x33) {
          object->character_context = -1;
        }
      }
    }
    object->b1fc_16 = 1;
    object->previous_velocity.x = object->velocity.x;
    object->previous_velocity.y = object->velocity.y;
    object->previous_velocity.z = object->velocity.z;
  }
  APIObjectVelocities(obj);
  GameObjectOrigin(obj);
}

static __declspec(noinline) void FUN_00420680(char *obj) {
  obj[0x251] = 0;
  obj[0x132c] = 0;
  *(nuvec_s *)(obj + 0x144c) = v010;
  *(f32 *)(obj + 0x220) = 2000000.0f;
  *(f32 *)(obj + 0x224) = 2000000.0f;
  obj[0x24f] = -1;
  obj[0x250] = -1;
  *(i16 *)(obj + 0x15b8) = -1;
}

static __declspec(noinline) void FUN_00420700(char *obj) {
  if (ParticlesPerSecond(3.0f, FRAMETIME) > 0) {
    NewBuzzFrames((nupad_s *)(**(void ***)(obj + 0x112c)), 1, 0);
  }
  if (*(u32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x148) & 0x1000) {
    Hint_SetComplete(g_unk00960e48);
  }
}
extern struct TERRSURFACE_s SurfaceTypes[32];
i32 Unk_006370f0(f32 *pos, GameObject_s *o);
void FUN_0043eab0(GameObject_s *o, int a, f32 f);
u32 FUN_0048df00(GameObject_s *obj, i32 type);
i32 KillPlayer(GameObject_s *obj, i32 a, i32 force, nuvec_s *pos);
void AddPickups(i32 a, i32 b, i32 c, i32 d, nuvec_s *pos, nuvec_s *dir, f32 e,
                i32 f, f32 g, f32 h, GameObject_s *obj, i32 i, i32 j);

static __declspec(noinline) i32 FUN_00420770(i32 idx, char *obj, f32 *p) {
  u32 flags = ClimbTypes[idx].flags;
  i32 ebp = 0;
  if (flags & 0x80000) {
    if (Unk_006370f0((f32 *)(obj + 0x5c), (GameObject_s *)obj) == 0)
      ebp = 1;
  }
  flags = ClimbTypes[idx].flags;
  if (!(flags & 1)) {
    if (flags & 0x20) {
      char *h = *(char **)(obj + 0x1144);
      if (!h || !(h[0x14] & 1))
        goto cont;
    }
    if (ebp)
      goto cont;
    if (flags & 0x4000) {
      char *o = *(char **)(obj + 0x54);
      if (!(o[4] & 0x10) && !(*(u32 *)(*(char **)(o + 0x24) + 0x13c) & 0x8000))
        goto cont;
    }
    if (!(flags & 0x8000))
      goto fail;
    if (*(i8 *)(obj + 0x24c) != -1 && !(p[1] > 0.0f))
      goto fail;
  }
cont:
  if (*(u8 *)(obj + 0x24f) == 6 &&
      (*(u32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x13c) & 0x4000000))
    goto fail;
  FUN_0043eab0((GameObject_s *)obj, 1, 0.0f);
  if ((*(u8 *)(obj + 0x1fc) & 0x80) && BonusWinner == -1) {
    u32 t = FUN_0048df00((GameObject_s *)obj, 1);
    AddPickups(t, 0, 0, 0, (nuvec_s *)(obj + 0x80), 0, 2.0f, -1, 1.0f,
               2000000.0f, (GameObject_s *)obj, 1, 0);
  }
  KillPlayer((GameObject_s *)obj, 2, 1, 0);
  return 1;
fail:
  return 0;
}

struct Unk4208f0Impact { // one TerrainSetImpactData record
  nuvec_s position;      // 0x00
  nuvec_s normal;        // 0x0c
  i8 material[4];        // 0x18, [0] = surface
};
struct Unk4208f0CharPlatform {
  u8 pad00[0x10];
  GameObject_s *object; // 0x10
};
struct Unk4208f0CharPlatformSys {
  i32 pad0;
  i32 count;                          // 0x04
  Unk4208f0CharPlatform platforms[1]; // 0x08
};
struct Unk4208f0Terrain {
  u8 pad00[0x1bac];
  i32 minimum_height; // 0x1bac
};
struct Unk4208f0Blowup {
  u8 pada[0xa0];
  u32 flagsa0; // 0xa0
  u8 pada4[0x10e - 0xa4];
  i16 platform_id; // 0x10e
};
struct Unk4208f0Context9bc {
  u8 pad00[0x78];
  struct {
    u8 pad00[0x12];
    u8 b12; // 0x12
  } *p78;   // 0x78
};
struct TERRSURFACE_s;
extern TERRSURFACE_s SurfaceTypes[32];
struct TERRSURFACE_s;
extern TERRSURFACE_s LayerTypes[17];
extern u32 g_unk0095f734;
extern u32 g_unk009623b4;
extern u32 g_unk00aca1f0;
extern u32 g_unk00aca1f4;
extern u32 g_unk00aca1f8;
struct GameObject_s;
extern GameObject_s *g_unk009cf40c;
extern u32 LEGO_AIPATHCNX_BLOCKAGE;
extern u32 LEGO_AIPATHCNX_WALLSHUFFLE;
extern u32 g_unk00ab0838;
extern "C" nuvec_s ShadNorm;
extern "C" f32 EShadY;
extern const u8 *g_unk00ac6f3c;
extern i32 g_unk00960e88;
extern i32 g_unk00aca208;
extern NUMTX numtx_identity;
extern i32 g_unk00960578;
extern "C" i32 IgnoreWallSplines;
extern i32 g_unk00960584;
extern LEVELDATA_s *g_unk009ca870;
extern "C" i16 TerrImpact;
extern i32 g_unk009cac24;
extern i32 g_unk00aca580;
extern i32 g_unk00acafd0;
extern i32 BonusArea;
extern i32 g_unk00936e34;
extern "C" struct TERRAIN_SET *CurTerr;

struct GAMEPAD_s;
struct nupad_s;
void TakeOverCode(GameObject_s *object, i32 tag_pressed);
void Tag_Check(GameObject_s *object);
TECHNO_s *Technos_FindControllingTechno(GameObject_s *object);
u16 GamePad_InputAngle(GameObject_s *object, GAMEPAD_s *pad);
f32 PushingTowardsAngle(u16 input_angle, u16 direction);
extern "C" i32 EShadowInfo(void);
extern "C" i32 NewShadowOnPlatform(void);
extern "C" i32 TerrainPlatId(void);
extern "C" void TerrainPlatGetMtx(i32 index, NUMTX **previous, NUMTX **current);
extern "C" void PlatOnOff(i32 index, i32 enabled);
extern "C" void TerrainSetPlatConnectTol(f32 tolerance);
extern "C" void TerrainSetImpactData(void *impact_data, i32 *impact_count,
                                     i32 maximum_impacts);
extern void AddVariableShotDebrisEffectTimed5(
    i32 effect_index, nuvec_s *position, nuvec_s *momentum,
    nuvec_s *position_delta, i32 count, f32 duration,
    numtx_s *emitter_orientation, numtx_s *a, u16 b, i8 c);
u32 Unk_GetByte16_005d4830(const u8 *p);
i32 AvailableToPlayer(u32 character_flags, u32 ability_flags, u32 flags1144,
                      i32 weapon, i32 (*fn)(GAMECHARACTERDATA_s *),
                      i32 require_all);
unsigned __int64 Cheats_CheckFlags(unsigned __int64 flags);
i32 CurrentAnim(ANIMPACKET_s *packet);
i32 AnimSpeedXZ(CHARACTERMODEL_s *model, i32 animation, f32 *x, f32 *z);
u32 FUN_0062eed0(GameObject_s *obj);
void FUN_005f9110(nuvec_s *normal, nuvec_s *movement, nuvec_s *result,
                  i32 mode);
void FUN_00501bd0(GameObject_s *obj, i32 *out, i32 *count);
extern "C" void NewTerrainScaleYMask(nuvec_s *position, nuvec_s *movement,
                                     u8 *hit_flags, i32 object_index,
                                     f32 radius, f32 collision_radius,
                                     f32 object_scale, i32 embedded_retry,
                                     i32 scan_flags, i32 terrain_mask);
NUANG NuAngAdd(NUANG a, NUANG b);
void NuVecSinCosScale(f32 *out, f32 scale, i32 angle);
void GetSurfaceInfo(GameObject_s *object, i32 update_fields, f32 floor_height);
i32 FUN_005f9060(GameObject_s *o);
i32 Obj_CheckSurfaceHeight(GameObject_s *obj);
i32 Unk_005f9000(GameObject_s *o);
void FUN_005f9090(struct Unk5f9090View *o, i32 flag);
f32 FindReflectionNoPlatforms(nuvec_s *position);
i32 GameObjectNearFloor(GameObject_s *object, f32 height, f32 *distance);
GameObject_s *CharPlatform_FindObjFromPlatID(struct CharPlatformSys *sys,
                                             i32 plat_id);
void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis,
                    nuvec_s *source);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void ApplyGravity(GameObject_s *obj, f32 *a, f32 b, f32 c, f32 *d);
i32 CannotKill(struct Obj005dfb50 *obj);
i32 NoLayerKill(GameObject_s *obj);
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *victim, i32 a, i32 b, i32 c,
              i32 d);
i32 StartBigJump(GameObject_s *object, nuvec_s *destination, i32 mode,
                 f32 height, f32 duration_scale, i32 animation, i32 use_dest);
void FUN_00638560(GameObject_s *target);
void Player_ClearContext(GameObject_s *object, i32 mode);
void NewBuzz(nupad_s *pad, f32 duration, i32 unused);
void NewRumble(nupad_s *pad, f32 strength, i32 unused);
i32 PlayDoomedSfx(GameObject_s *object);
void PlayDieSfx(GameObject_s *object);
void LoseHitPoints(GameObject_s *obj, i32 count);
void FUN_00439bf0(GameObject_s *obj, nuvec_s *pos, i32 flag);
void GameObjectRotation(struct RotationObject *object, i32 mode);
void FUN_004b8eb0(GameObject_s *obj);
void FUN_004d9290(GameObject_s *o_);
void FUN_005d2c50(GameObject_s *obj);

#define CTX_FLAGS(object) CInfo[(object)->character_context].flags
#define GAMECHAR(object) (object)->p54->game_character

// Terrain movement and hazards of one character per frame, after saga
// TerrainPlayer (legogame/creature.cpp).
void TerrainPlayer(GameObject_s *obj) {
  GameObject_s *object = obj;
  f32 movement_scale = 1.0f;
  GAMEPAD_s *entry_pad = object->p112c;
  i32 entry_underwater = object->is_underwater;
  i32 entry_intersects_water = object->intersects_water;
  i32 entry_surface_flag = object->b1418_28;
  i32 entry_menu_id = GetMenuID();
  i32 entry_platform = object->supporting_platform_id;
  i32 terrain_moved = 0;
  i32 impact_count = -1;
  // One vector for the next-step, probe, shadow and collision positions, as in
  // saga-pc.
  // Exact, but this spelling is a guess: which values below are named locals.
  // The number of locals decides the order of one product (see x87.md).
  nuvec_s test_position;
  Unk4208f0Impact impact_records[8];

  if (object->b257 == 0) {
    if (object->p1158 != NULL && object->character_context == 0x3b) {
      u32 tag_buttons = object->p112c->buttons_pressed & g_unk0095f734;
      TakeOverCode(obj, tag_buttons);
    } else {
      i32 terrain_mask = g_unk009623b4;
      f32 floor;
      i32 excluded_count;
      f32 movement_threshold = 0.0f;
      i32 ai_controlled;
      f32 entry_vertical_velocity;
      i32 special_path_endpoints;
      i32 shadow_grounding;
      i32 retain_floor;
      i32 player_edge_probe;
      nuvec_s incoming_velocity;
      AIPATH_s *path;

      if ((object->p54->model_flags & 0x10) == 0 &&
          (GAMECHAR(object)->flags13c & 0x8000) == 0) {
        terrain_mask |= g_unk00aca1f0;
      }
      if ((GAMECHAR(object)->flags13c & 0x4000000) == 0) {
        terrain_mask |= g_unk00aca1f4;
      }
      if (object->p1144 == NULL || (object->p1144->b14 & 1) == 0) {
        terrain_mask |= g_unk00aca1f8;
      }
      ai_controlled = object->flags1f8 & 0x400;
      if (ai_controlled && (GAMECHAR(object)->flags144 & 8) != 0) {
        terrain_mask |= 0x40;
      }
      entry_vertical_velocity = object->velocity.y;
      object->flags130c &= ~8;
      special_path_endpoints = 0;
      path = object->path;
      if (path != NULL && object->path_connection != NULL) {
        if (((object->path
                  ->nodes[object->path_connection
                              ->node_indices[object->path_direction == 0]]
                  .runtime_flags |
              object->path
                  ->nodes[object->path_connection
                              ->node_indices[object->path_direction]]
                  .runtime_flags) &
             0x82) != 0) {
          special_path_endpoints = 1;
        }
      }
      if (object == g_unk009cf40c) {
        shadow_grounding = 1;
        retain_floor = 0;
      } else if ((GAMECHAR(object)->flags13c & 0x80) != 0 ||
                 (CTX_FLAGS(object) & 0x10000000000) != 0) {
        object->velocity.x = 0.0f;
        object->velocity.z = 0.0f;
        shadow_grounding = 1;
        retain_floor = 0;
      } else if (object->b1fc_6 == 0 && (CTX_FLAGS(object) & 0x8000) == 0 &&
                 (object->flags1418 & 0x2000) == 0) {
        if (ai_controlled) {
          if (object->movement_spline_position.spline == NULL &&
              (object->path_flags3f6 & 1) != 0 &&
              (object->path_flags3f6 & 8) == 0 &&
              object->character_context != 0x1c &&
              (GAMECHAR(object)->flags13c & 0x40) == 0 &&
              object->context_target_position == NULL &&
              !special_path_endpoints &&
              Technos_FindControllingTechno(obj) == NULL &&
              (object->flags1fc & 0x40000) == 0 &&
              !(object->path_connection != NULL &&
                (object->path_connection->original_traversal_flags[0] &
                 LEGO_AIPATHCNX_BLOCKAGE) != 0) &&
              !(object->path_connection != NULL &&
                (object->path_connection->traversal_flags[0] &
                 LEGO_AIPATHCNX_WALLSHUFFLE) != 0) &&
              !(object->path_connection != NULL &&
                (object->path_connection->traversal_flags[0] & g_unk00ab0838) !=
                    0) &&
              (object->character_context != 0x5a ||
               object->context_phase != 0)) {
            retain_floor = object->b1fc_4;
            shadow_grounding = 1;
          } else {
            retain_floor = 0;
            if ((object->flags1414 & 0x200) != 0) {
              object->flags1414 &= ~0x200;
              shadow_grounding = 1;
            } else {
              shadow_grounding = object->b1fc_3;
            }
          }
        } else {
          retain_floor = object->b1fc_4;
          if ((object->flags1414 & 0x200) != 0) {
            object->flags1414 &= ~0x200;
            shadow_grounding = 1;
          } else {
            shadow_grounding = object->b1fc_3;
          }
        }
      } else {
        retain_floor = 0;
        shadow_grounding = 0;
      }

      player_edge_probe = object->player_active != 0 && object->f1534 > 1.25f;

      if (VehicleArea == 0 && object->b257 == 0 &&
          (object->ground_flags != 0 ||
           (player_edge_probe && object->character_context == -1 &&
            object->jump_variant_state != 1)) &&
          object->f21c != 2000000.0f) {
        f32 slope = NuSinApprox(0x471c);
        if (object->surface_normal.y > slope &&
            (player_edge_probe || (CTX_FLAGS(object) & 0x100000000) != 0 ||
             (object->character_context == 0x58 &&
              PushingTowardsAngle(GamePad_InputAngle(obj, object->p112c),
                                  object->movement_facing_angle) < 0.0f)) &&
            object->v200.x == 0.0f && object->v200.z == 0.0f &&
            (object->velocity.x != 0.0f || object->velocity.z != 0.0f)) {

          test_position.x =
              object->position.x + (object->velocity.x * FRAMETIME);
          test_position.y = object->position.y;
          test_position.z =
              object->position.z + (object->velocity.z * FRAMETIME);
          floor = GameShadow(obj, &test_position, g_unk009ca98c,
                             terrain_mask | 0x1f);
          if (floor != 2000000.0f && ShadNorm.y > slope) {
            if ((player_edge_probe ? object->collision_min.y - floor
                                   : object->f21c - floor) > 0.2f) {
              object->velocity.x = object->velocity.z = 0.0f;
            }
            if ((GAMECHAR(object)->flags13c & 0x4000000) == 0 &&
                EShadowInfo() == 6 && object->ground_layer != 6) {
              f32 water = EShadY;
              if (water <
                      (object->top1528 * object->scale) + object->position.y &&
                  (object->bottom1524 * object->scale) + object->position.y -
                          0.1f <
                      water) {
                object->velocity.x = object->velocity.z = 0.0f;
              }
            }
          }
        }
      }

      if (object->player_active != 0 && VehicleArea == 0 &&
          (object->ground_flags & 2) != 0 && object->b257 == 0 &&
          (object->p54->model_flags & 0x40002000) == 0 &&
          (GAMECHAR(object)->flags13c & 0x101000) == 0 &&
          ((GAMECHAR(object)->flags13c & 0x4000000) != 0 ||
           (g_unk00ac6f3c != NULL &&
            Unk_GetByte16_005d4830(g_unk00ac6f3c) == 0 &&
            AvailableToPlayer(0, 0x4000000, 0, -1, NULL, 1) != 0))) {
        if (object->f1280 > 0.0f) {
          object->f1280 -= FRAMETIME;
        }
        if ((object->flags1418 & 0x10000000) != 0) {
          if ((GAMECHAR(object)->flags13c & 0x4000000) != 0 &&
              object->surface >= 0 && object->surface < 32 &&
              (SurfaceTypes[object->surface].flags & 1) != 0) {
            Hint_SetComplete(g_unk00960e88);
          }
          object->f1280 = 0.75f;
        } else {
          f32 distance =
              (qrand() * (1.0f / 65535.0f) * 6.0f + 2.0f) * object->radius;
          u16 angle = (u16)(i32)(GameTimer.time_elapsed_mod_seconds * 65536.0f);

          test_position.x = NuSinApprox(angle) * distance + object->position.x;
          test_position.y = object->position.y;
          test_position.z =
              NuSinApprox(angle + 0x4000) * distance + object->position.z;
          floor = GameShadow(obj, &test_position, g_unk009ca98c,
                             terrain_mask | 0x1f);
          if (floor != 2000000.0f && object->collision_max.y > floor &&
              EShadowInfo() == 6 &&
              object->collision_min.y - EShadY < object->height * 2.0f) {
            object->f1280 = 0.75f;
          }
        }
        if (object->f1280 > 0.0f) {
          g_unk00aca208 = 1;
          if ((GAMECHAR(object)->flags13c & 0x4000000) != 0) {
            AddVariableShotDebrisEffectTimed5(
                *(i32 *)((char *)WORLD->debris_sys->entries + 0xa50),
                &object->lower_position, NULL, &object->velocity, 0x19,
                FRAMETIME, &numtx_identity, 0, 0x4e20, 0);
          } else {
            object->f1280 = 0.0f;
          }
        }
      } else {
        object->f1280 = 0.0f;
      }

      if (!(object->p112c->input_magnitude > 0.0f) &&
          object->character_context != 0x33 &&
          !(object->ground_flags != 0 && object->surface >= 0 &&
            object->surface < 32 &&
            (SurfaceTypes[object->surface].f0 < 1.0f ||
             Cheats_CheckFlags(0x20000000) != 0)) &&
          AnimSpeedXZ(object->p50,
                      CurrentAnim((ANIMPACKET_s *)&object->anim_time), NULL,
                      NULL) == 0 &&
          (object->p54->model_flags & 0x800) == 0) {
        movement_threshold = (GAMECHAR(object)->stop_speed * object->scale);
      } else {
        movement_threshold = 0.0f;
      }

      f32 speed_sq = object->velocity.x * object->velocity.x +
                     object->velocity.y * object->velocity.y +
                     object->velocity.z * object->velocity.z;
      if ((object->flags1410 & 0x200) == 0 && object->b1414_24 != 0 &&
          !special_path_endpoints && object->path_target == 0 &&
          object->player_active == 0 && (object->flags130c & 0x40000000) == 0 &&
          object->jump_variant_state == 0 && object->character_context != 0 &&
          object->character_context != 0x1c && object->surface != 8 &&
          (GameTimer.update_count >= 2 || (object->flags1f8 & 5) != 0) &&
          (object->ground_flags & 3) != 0 &&
          object->supporting_platform_id == -1 &&
          speed_sq <= movement_threshold * movement_threshold &&
          object->character_context != 0xf &&
          object->character_context != 0x68 &&
          object->character_context != 0xb &&
          !(g_unk00960578 != -1 &&
            (object->character_context == g_unk00960578 ||
             object->b1418_14 != 0))) {
        object->flags1fc |= 4;
      } else {
        object->flags1fc &= ~4;
      }
      object->contact_count = 0;
      incoming_velocity = object->velocity;
      if ((object->flags1fc & 0x20) != 0 || (object->flags130c & 0x20) != 0 ||
          object->movement_spline_position.spline != NULL ||
          object->move_callback != NULL ||
          (object->character_context == 0xf &&
           (object->context_phase == 1 || object->context_phase == 0)) ||
          (object->character_context == 0x68 && object->context_phase == 1) ||
          (object->character_context == 0x2c && object->context_phase == 0) ||
          (object->character_context == 0x47 &&
           object->action_movement_state == 1) ||
          (object->character_context == 0x51 &&
           object->context_object != NULL &&
           (((Unk4208f0Context9bc *)object->context_object)->p78->b12 & 0x80) !=
               0)) {
        object->respawn_timer = 0.0f;
        object->flags130c |= 2;
        object->position.x += object->velocity.x * FRAMETIME;
        object->position.y += object->velocity.y * FRAMETIME;
        object->position.z += object->velocity.z * FRAMETIME;
        object->ground_flags = 0;
        object->supporting_platform_id = -1;
        object->contact_material[0] = 0;
      } else if (retain_floor || shadow_grounding ||
                 (WORLD->current_level->flags & 0x10) != 0) {
        object->respawn_timer = 0.0f;
        if ((object->flags1fc & 4) == 0) {
          f32 floor;
          f32 bottom;

          object->flags130c |= 2;
          object->position.x += object->velocity.x * FRAMETIME;
          object->position.y += object->velocity.y * FRAMETIME;
          object->position.z += object->velocity.z * FRAMETIME;
          object->supporting_platform_id = -1;
          if (shadow_grounding) {
            if (g_unk00936918 != 0) {
              test_position.x = object->collision_position.x;
              test_position.z = object->collision_position.z;
              test_position.y = object->v98.y > object->collision_position.y
                                    ? object->v98.y
                                    : object->collision_position.y;
              object->f21c = GameShadow(obj, &test_position, g_unk009ca98c,
                                        terrain_mask | 0x1f);
            } else {
              object->f21c = GameShadow(obj, &object->collision_position,
                                        g_unk009ca98c, terrain_mask | 0x1f);
            }
            object->supporting_platform_id = NewShadowOnPlatform();
            if (object->f21c != 2000000.0f) {
              GetSurfaceInfo(obj, 1, object->f21c);
            } else {
              GetSurfaceInfo(obj, 0, object->f21c);
              FUN_00420680((char *)object);
            }
            object->b1418_28 = FUN_005f9060(object);
            object->is_underwater = Obj_CheckSurfaceHeight(object);
            object->intersects_water = Unk_005f9000(object);
            if (object->supporting_platform_id == -1 &&
                object->ground_flags != 0 && object->s15b8 != -1) {
              object->supporting_platform_id = object->s15b8;
            }
          }
          floor =
              object->f21c != 2000000.0f ? object->f21c + 0.001f : 2000000.0f;
          bottom = object->bottom1524 * object->scale;
          if (floor != 2000000.0f && object->position.y + bottom < floor) {
            object->position.y = floor - bottom;
            object->velocity.y = 0.0f;
          }
          object->ground_flags = 0;
          if (GameObjectNearFloor(obj, 1.0f, NULL) != 0) {
            object->ground_flags |= 2;
          }
          if (object->position.y + bottom <= floor) {
            object->ground_flags |= 1;
          }
          if ((object->ground_flags & 1) != 0) {
            object->contact_count = 1;
            object->contact_position.x = object->position.x;
            object->contact_position.y = object->f21c;
            object->contact_position.z = object->position.z;
            object->contact_material[0] = object->surface;
            if (shadow_grounding) {
              object->contact_normal = object->surface_normal;
            } else {
              object->contact_normal = v010;
            }
            object->terrain_impact_speed = -object->velocity.y;
          } else {
            object->contact_material[0] = 0;
          }
        }
      } else {
        i32 excluded_platforms[32];
        excluded_count = 0;
        i32 i;

        if ((object->flags1fc & 4) != 0) {
          object->velocity.x = object->velocity.y = object->velocity.z = 0.0f;
        } else {
          nuvec_s movement;
          i32 object_index;

          test_position.x = object->position.x;
          test_position.y =
              object->bottom1524 * object->scale + object->position.y;
          test_position.z = object->position.z;
          u32 object_offset = (u32)object - (u32)Obj;
          object_index = object_offset / sizeof(GameObject_s);
          nuvec_s *velocity = &object->velocity;
          NuVecScale(&movement, velocity, FRAMETIME);
          object->contact_material[0] = 0;
          object->contact_material[1] = 0;
          object->contact_material[2] = 0;
          object->contact_material[3] = 0;

          if (object->b15c1 > 0 && object->ground_flags != 0 &&
              (movement.x != 0.0f || movement.z != 0.0f)) {
            i32 mode = 0;
            if (VehicleArea != 0 && (object->p54->model_flags & 0x2000) != 0 &&
                GAMECHAR(object)->hover_height != 0.0f) {
              mode = 2;
            } else if (VehicleArea != 0 &&
                       object->p112c->input_magnitude > 0.0f) {
              mode = 3;
            } else if (object->p112c->input_magnitude > 0.0f &&
                       (object->character_context == -1 ||
                        (object->character_context == 0x74 &&
                         FUN_0062eed0(object) != 0))) {
              mode = 1;
            }
            if (mode != 0) {
              nuvec_s deflected;
              FUN_005f9110(&object->surface_normal, &movement, &deflected,
                           mode);
              if (deflected.y > movement.y) {
                movement = deflected;
                if (mode == 1) {
                  object->flags130c |= 8;
                }
              }
            }
          }
          TerrainSetPlatConnectTol(
              (object->p54->model_flags & 0x800) != 0 ? 0.0f : g_unk00936904);
          if ((object->flags480 & 0x80) != 0) {
            IgnoreWallSplines = 1;
          }
          Unk4208f0Impact *records = impact_records;
          TerrainSetImpactData(records, &impact_count, 8);
          if (object->catch_up != 0) {
            movement_scale = g_unk0093639c / GAMECHAR(object)->run_speed;
            movement.x *= movement_scale;
            movement.z *= movement_scale;
          }
          if (object->excluded_platform_id != -1) {
            excluded_platforms[excluded_count++] = object->excluded_platform_id;
          }
          if (object->platform_id != -1) {
            excluded_platforms[excluded_count++] = object->platform_id;
          }
          if (object->sb54 != -1) {
            excluded_platforms[excluded_count++] = object->sb54;
          }
          if (object->character_context == 0 &&
              object->airborne_collision_target != NULL &&
              object->airborne_collision_target->platform_id != -1) {
            excluded_platforms[excluded_count++] =
                object->airborne_collision_target->platform_id;
          } else if (object->character_context == 0x58 &&
                     object->context_phase == 1 &&
                     ((Unk4208f0Blowup *)object->context_object)->platform_id !=
                         -1 &&
                     (((Unk4208f0Blowup *)object->context_object)->flagsa0 &
                      0x800000) != 0) {
            excluded_platforms[excluded_count++] =
                ((Unk4208f0Blowup *)object->context_object)->platform_id;
          } else if (object->character_context == g_unk00960584 &&
                     object->context_phase == 0 &&
                     object->context_object != NULL &&
                     ((Unk4208f0Blowup *)object->context_object)->platform_id !=
                         -1) {
            excluded_platforms[excluded_count++] =
                ((Unk4208f0Blowup *)object->context_object)->platform_id;
          }
          if (WORLD->char_platform_sys != NULL && VehicleArea == 0) {
            i32 player = object->player_active;
            if (!object->player_active || object->character_context == 0x3d ||
                object->p1158 != NULL || object->character_context == 0x3b ||
                (GAMECHAR(object)->flags13c & 0x8040) != 0) {
              for (i = 0;
                   i < ((Unk4208f0CharPlatformSys *)WORLD->char_platform_sys)
                           ->count;
                   i++) {
                GameObject_s *platform_object =
                    ((Unk4208f0CharPlatformSys *)WORLD->char_platform_sys)
                        ->platforms[i]
                        .object;
                if (platform_object != NULL &&
                    ((object->flags1414 & 0x200000) == 0 || player)) {
                  excluded_platforms[excluded_count++] =
                      platform_object->platform_id;
                }
              }
            }
          }
          LEVELDATA_s *level = WORLD->current_level;
          if (level == g_unk009ca870 && (object->flags140c & 0x80000000) != 0) {
            FUN_00501bd0(object, excluded_platforms, &excluded_count);
          }
          for (i32 i = 0; i < excluded_count; i++) {
            PlatOnOff(excluded_platforms[i], 0);
          }

          if (object->character_context == 0x2b &&
              object->action_movement_state == 2 &&
              object->f988 != 2000000.0f) {
            NuVecAdd(&test_position, &test_position, &movement);
            object->terrain_contact_mask = 0;
            object->ground_flags = 0;
          } else {
            NewTerrainScaleYMask(&test_position, &movement,
                                 object->terrain_contact, object_index,
                                 entry_pad->input_magnitude > 0.0f
                                     ? 0.0f
                                     : movement_threshold * FRAMETIME,
                                 object->collision_radius,
                                 object->collision_y_scale, 0, 0, terrain_mask);
            terrain_moved = 1;
          }
          IgnoreWallSplines = 0;
          if (object->catch_up != 0) {
            movement.x /= movement_scale;
            movement.z /= movement_scale;
          }

          i32 platform = NewShadowOnPlatform();
          object->supporting_platform_id = platform;
          i32 has_contact = TerrImpact != 0;
          object->contact_count = has_contact;
          i32 terrain_platform = TerrainPlatId();
          object->contact_platform = terrain_platform;
          if (object->contact_count != 0 && impact_count > 0) {
            (*(Unk4208f0Impact *)&object->contact_position.x) =
                impact_records[impact_count - 1];
            object->terrain_impact_speed =
                -NuVecDot(&object->contact_normal, &incoming_velocity);
          } else {
            object->contact_count = 0;
          }
          NuVecScale(&object->velocity, &movement, 1.0f / FRAMETIME);
          object->position.x = test_position.x;
          object->position.y =
              test_position.y - object->bottom1524 * object->scale;
          object->position.z = test_position.z;
          if (object->velocity.y == 0.0f && object->terrain_contact[0] == 0 &&
              object->terrain_contact[1] != 0 && object->ground_flags == 1) {
            object->terrain_contact[1] = 0;
            object->velocity.y = -0.01f;
          }

          if (object->b257 == 0 && object->supporting_platform_id != -1) {
            NUMTX *previous = NULL;
            NUMTX *current = NULL;
            TerrainPlatGetMtx(object->supporting_platform_id, &previous,
                              &current);
            if (previous != NULL && current != NULL) {
              nuvec_s forward;
              nuvec_s previous_forward;
              nuvec_s current_forward;
              i32 previous_heading;
              i32 current_heading;
              NUANG rotation;

              forward.x = 0.0f;
              forward.y = 0.0f;
              forward.z = 1.0f;
              NuVecMtxRotate(&previous_forward, &forward, previous);
              previous_heading =
                  NuAtan2D(previous_forward.x, previous_forward.z);
              NuVecMtxRotate(&current_forward, &forward, current);
              current_heading = NuAtan2D(current_forward.x, current_forward.z);
              rotation = NuAngSub(current_heading, previous_heading);
              if (rotation != 0) {
                object->movement_angle =
                    NuAngAdd(rotation, object->movement_angle);
                object->facing_angle = NuAngAdd(rotation, object->facing_angle);
                object->movement_facing_angle =
                    NuAngAdd(rotation, object->movement_facing_angle);
              }
            }
          }
          if (object->b257 == 0) {
            i32 wall_impact = 0;
            if (object->contact_count != 0 && (object->flags1fc & 4) == 0 &&
                object->player_active == 0 &&
                (CTX_FLAGS(object) & 0x8000000000) == 0) {
              for (i32 i = 0; i < impact_count; i++) {
                if (impact_records[i].normal.y < 0.707f) {
                  wall_impact = 1;
                  break;
                }
              }
            }
            if (wall_impact) {
              f32 timer = FRAMETIME + object->respawn_timer;
              object->respawn_timer = timer;
            } else {
              object->respawn_timer -= FRAMETIME;
              if (object->respawn_timer < 0.0f) {
                object->respawn_timer = 0.0f;
              }
            }
          }
        }
        floor = (object->flags1fc & 4) == 0
                    ? GameShadow(obj, &object->position, g_unk009ca98c,
                                 terrain_mask | 0x1f)
                    : object->f21c;
        for (i32 i = 0; i < excluded_count; i++) {
          PlatOnOff(excluded_platforms[i], 1);
        }
        if (floor == 2000000.0f) {
          object->flags130c &= ~2;
          if (g_unk009cac24 != 0) {
            object->position.x = object->start_position.x;
            object->position.z = object->start_position.z;
            object->velocity.z = object->velocity.x = 0.0f;
            goto stopped_here;
          }
        } else {
          object->flags130c |= 2;
          if (terrain_moved) {
            f32 top = object->top1528 * object->scale + object->position.y;
            f32 bottom =
                object->bottom1524 * object->scale + object->position.y;
            if ((top - bottom) * 0.1f + bottom < floor) {
              f32 height = top - bottom;
              if (height + floor - top <= height + 0.01f) {
                f32 grounded_y = floor - object->bottom1524 * object->scale;
                object->position.y = grounded_y;
              }
            }
          }
        }
        if ((object->flags1fc & 4) == 0) {
          object->f21c = 2000000.0f;
          if (floor != 2000000.0f) {
            object->f21c = floor;
            GetSurfaceInfo(obj, 1, floor);
          } else {
            GetSurfaceInfo(obj, 0, floor);
          }
          if (object->supporting_platform_id == -1 &&
              object->ground_flags != 0 && object->s15b8 != -1) {
            object->supporting_platform_id = object->s15b8;
          }
          GAMECHARACTERDATA_s *character = GAMECHAR(object);
          if ((character->flags13c & 0x8000) == 0 &&
              object->f1548 == 2000000.0f && object->s15b8 != -1) {
            f32 reflection = FindReflectionNoPlatforms(&object->position);
            if (reflection != 2000000.0f) {
              object->f1548 = reflection;
              object->reflection_enabled = 2;
            }
          }
        }
      stopped_here:
        object->ground_flags = 0;
        if (object->terrain_contact_mask != 0) {
          object->ground_flags = 1;
        }
        if (GameObjectNearFloor(obj, 1.0f, NULL) != 0) {
          object->ground_flags |= 2;
        }
        if (object->ground_flags != 0) {
          object->flags1410 |= 0x20000000;
        }
      }

      if (object->ground_flags != 0 && entry_platform == -1 &&
          object->supporting_platform_id != -1 &&
          object->s15b8 == object->supporting_platform_id &&
          entry_vertical_velocity < 0.0f) {
        if (WORLD->grabber_sys != NULL &&
            WORLD->grabber_sys->platform_id == object->supporting_platform_id) {
          if (WORLD->grabber_sys->timer <= 0.0f) {
            WORLD->grabber_sys->timer = 0.25f;
          }
        } else {
          GameObject_s *owner = CharPlatform_FindObjFromPlatID(
              (struct CharPlatformSys *)WORLD->char_platform_sys,
              object->supporting_platform_id);
          if (owner != NULL && (GAMECHAR(owner)->hover_height > 0.0f ||
                                owner->character_context == 0x4b)) {
            owner->velocity.y += (entry_vertical_velocity * 0.5f);
          }
        }
      }
      if (object->ground_flags == 0 && entry_platform != -1 &&
          object->supporting_platform_id == -1 &&
          object->s15b8 == entry_platform) {
        if (WORLD->grabber_sys != NULL &&
            WORLD->grabber_sys->platform_id == entry_platform) {
          if (WORLD->grabber_sys->timer <= 0.0f) {
            WORLD->grabber_sys->timer = 0.25f;
          }
        } else {
          GameObject_s *owner = CharPlatform_FindObjFromPlatID(
              (struct CharPlatformSys *)WORLD->char_platform_sys,
              entry_platform);
          if (owner != NULL && (GAMECHAR(owner)->hover_height > 0.0f ||
                                owner->character_context == 0x4b)) {
            owner->velocity.y -= entry_vertical_velocity * 0.5f;
          }
        }
      }

      if (g_unk00aca580 != 0 && object->player_active != 0 &&
          object->ground_flags != 0 && object->previous_ground_flags == 0 &&
          object->position.y < object->start_position.y &&
          entry_vertical_velocity < 0.0f &&
          object->surface_normal.y > NuSinApprox(0x438e)) {
        GameCam_Judder(GameCam, 0.2f, 0, NULL);
        nuvec_s *position = &object->collision_position;
        GameAudio_PlaySfx(0xbc, position, 0, 0);
        object->velocity.y = -10.0f;
      }
      if (g_unk00960578 != -1 &&
          (object->character_context == g_unk00960578 ||
           object->b1418_14 != 0) &&
          !(object->f1534 > 0.0f) && (object->flags1410 & 0x4000000) == 0 &&
          object->ground_flags != 0 && object->previous_ground_flags == 0 &&
          entry_vertical_velocity < -1.0f) {
        FUN_0043eab0(object, 0, 0.0f);
        KillGameObject(obj, 2, 0);
      }

      if (object->b257 != 0) {
        if (object->ground_flags != 0) {
          object->velocity.y = 0.0f;
          object->flags1fc |= 4;
        }
        if ((object->flags1fc & 4) == 0) {
          ApplyGravity((GameObject_s *)object, NULL, 0.0f, 0.0f, NULL);
        }
      } else {
        u32 held_buttons;
        u32 pressed_buttons;

        if (object->character_context == 0x2b) {
          if (object->action_movement_state == 2 &&
              object->player_active != 0) {
            GameAudio_PlaySfx(0xc7, &object->collision_position, 0, 0);
          }
          if (object->b254 == 0 || object->context_timer >= 5.0f ||
              (object->action_movement_state == 2 &&
               object->collision_max.y < object->f988) ||
              (object->action_movement_state != 2 &&
               object->ground_flags != 0) ||
              (object->action_movement_state == 3 &&
               object->contact_count != 0)) {
            if (object->b254 != 0) {
              FUN_0043eab0(object, 0, 0.0f);
            }
            KillPlayer(object, 3, 1, NULL);
          }
        } else if ((object->flags1fc & 4) == 0 && g_unk00acafd0 == 0) {
          Unk4208f0Impact *impacts;
          i32 count;
          i32 i;

          if (impact_count == -1) {
            impacts = (Unk4208f0Impact *)&object->contact_position.x;
            count = 1;
          } else {
            impacts = impact_records;
            count = impact_count;
          }
          if ((object->flags1418 & 0x10000000) != 0 &&
              object->ground_layer == 6 &&
              (GAMECHAR(object)->flags13c & 0x4000000) != 0 &&
              MiniCutCam == 0) {
            FUN_00420700((char *)object);
          }
          if (CannotKill((struct Obj005dfb50 *)object) == 0 &&
              (object->flags140c & 0x400000) == 0 && object->b257 == 0 &&
              object->water_height != 2000000.0f &&
              (object->ground_layer == 3 || object->ground_layer == 5 ||
               ((object->p54->model_flags & 0x2000) == 0 &&
                (GAMECHAR(object)->flags13c & 0x4000000) == 0)) &&
              NoLayerKill(object) == 0 && object->character_context != 0x5d) {
            i32 sinking = 0;
            u32 layer_flags = LayerTypes[object->ground_layer].flags;
            if (((layer_flags & 1) != 0 &&
                 object->position.y < object->water_height &&
                 !(VehicleArea != 0 && BonusArea != 0 &&
                   GAMECHAR(object)->hover_height > 0.0f) &&
                 (object->player_active != 0 ||
                  (object->character_context != 0x47 &&
                   object->character_context != 0x46 &&
                   object->character_context != 0x6b &&
                   object->character_context != 0x6c)))) {
              sinking = 1;
            } else if ((object->ground_layer == 5 &&
                        object->collision_max.y > object->water_height &&
                        (object->player_active != 0 ||
                         (object->character_context != 0x47 &&
                          object->character_context != 0x46 &&
                          object->character_context != 0x6b &&
                          object->character_context != 0x6c)))) {
              sinking = 1;
            }
            if (!sinking) {
              if ((object->p54->model_flags & 0x40) == 0 &&
                  object->ground_layer == 9 &&
                  object->collision_max.y < object->water_height) {
                if (BonusWinner == -1) {
                  i32 coins = FUN_0048df00(object, 2);
                  if (coins > 0) {
                    AddPickups(coins, 0, 0, 0, &object->upper_position, NULL,
                               2.0f, object->b24c, 1.0f, 2000000.0f, NULL, 1,
                               0);
                  }
                }
                FUN_0043eab0(object, 1, 2.0f);
                KillPlayer(object, 3, 1, NULL);
              }
            } else {
              AILOCATOR_s *escape = object->doomed_escape_locator;
              if (escape != NULL && object->player_active == 0) {
                if ((object->flags1410 & 0x8000) != 0) {
                  ObjHitObj(NULL, obj, 1, 0, 0, 1);
                }
                if (object->b257 == 0) {
                  StartBigJump(obj, &object->doomed_escape_locator->position, 0,
                               1.0f, 1.0f, 0, 0);
                }
              } else {
                i32 deadly_surface = 0;
                i32 doom = 1;
                if (g_unk00936e34 != 0 && object->ground_layer == 6 &&
                    object->surface >= 0 && object->surface < 32 &&
                    MiniCutCam == 0) {
                  if ((SurfaceTypes[object->surface].flags & 1) != 0) {
                    deadly_surface = 1;
                  } else {
                    if (object->flicker_time <= 0.0f) {
                      ObjHitObj(NULL, obj, 1, 0, 0, 1);
                    }
                    doom = 0;
                  }
                }
                if (doom) {
                  FUN_00638560(object);
                  Player_ClearContext(obj, 1);
                  object->context_animation = 5;
                  if (object->character_context != -1 &&
                      object->p50->animations[object->requested_anim] != NULL) {
                    object->context_animation = object->requested_anim;
                  }
                  f32 *water = &object->water_height;
                  if (object->ground_layer == 5) {
                    object->character_context = 0x2b;
                    object->jump_variant_state = 0;
                    object->f988 = *water;
                    object->action_movement_state = 3;
                  } else {
                    object->character_context = 0x2b;
                    object->jump_variant_state = 0;
                    object->f988 = *water;
                    if (deadly_surface || object->ground_layer == 6) {
                      object->velocity.y = -0.25f;
                      object->action_movement_state = 2;
                      NewBuzz(((nupad_s *)object->p112c->bound_pad), 0.1f, 0);
                    } else {
                      object->action_movement_state = 1;
                    }
                  }
                  object->context_timer = 0.0f;
                  if (PlayDoomedSfx(obj) == 0) {
                    PlayDieSfx(obj);
                  }
                  LoseHitPoints(obj, object->current_hp);
                  if (object->player_active != 0) {
                    COINPACKET_s *packet = object->coin_packet;
                    if (packet != NULL && packet->coins > 0 &&
                        BonusWinner == -1) {
                      i32 coins = FUN_0048df00(object, 2);
                      if (coins > 0) {
                        AddPickups(
                            coins, 0, 0, 0, &object->collision_position, NULL,
                            2.0f, object->b24c, 1.0f,
                            object->water_height != 2000000.0f &&
                                    (LayerTypes[object->ground_layer].flags &
                                     1) != 0
                                ? object->water_height
                                : 2000000.0f,
                            NULL, 1, 0);
                      }
                      object->coin_packet->scale = 1.5f;
                    }
                  }
                }
              }
            }
          }
          if (CannotKill((struct Obj005dfb50 *)object) == 0 &&
              object->b257 == 0 &&
              (VehicleArea == 0 || object->player_active != 0) &&
              (object->flags1410 & 0x400000) != 0 &&
              (object->flags140c & 0x400000) == 0 &&
              !(object->character_context == 0x2b &&
                object->action_movement_state == 2) &&
              object->character_context != 0x5d) {
            if (object->contact_count != 0 && object->ground_layer != 6) {
              for (i = 0; i < count; i++) {
                i32 surface = impacts[i].material[0];
                nuvec_s *normal = &impacts[i].normal;
                if ((u32)surface <= 31) {
                  if (((object->p54->model_flags & 0x2000) != 0 ||
                       (GAMECHAR(object)->flags13c & 0x4000000) != 0) &&
                      object->ground_layer == 6) {
                    break;
                  }
                  if ((SurfaceTypes[surface].flags & 0x80) != 0) {
                    NewRumble(((nupad_s *)object->p112c->bound_pad), 0.6f, 0);
                    NewBuzz(((nupad_s *)object->p112c->bound_pad), 0.1f, 0);
                    if (object->f11cc != 1.0f &&
                        CannotKill((struct Obj005dfb50 *)object) == 0) {
                      ObjHitObj(NULL, obj, 1, 0, 0, 1);
                    }
                    break;
                  }
                  if (FUN_00420770(surface, (char *)object, &normal->x) != 0) {
                    break;
                  }
                  if ((SurfaceTypes[surface].flags & 0x80) != 0) {
                    NewRumble(((nupad_s *)object->p112c->bound_pad), 0.6f, 0);
                    NewBuzz(((nupad_s *)object->p112c->bound_pad), 0.1f, 0);
                    if (object->f11cc != 1.0f &&
                        CannotKill((struct Obj005dfb50 *)object) == 0) {
                      ObjHitObj(NULL, obj, 1, 0, 0, 1);
                    }
                    break;
                  }
                }
              }
            } else if ((object->ground_flags & 2) != 0) {
              i32 surface = object->surface;
              if ((u32)surface <= 31) {
                FUN_00420770(surface, (char *)object,
                             &object->surface_normal.x);
              }
            }
          }
          object->b1418_28 = FUN_005f9060(object);
          object->is_underwater = Obj_CheckSurfaceHeight(object);
          object->intersects_water = Unk_005f9000(object);
        }

        if ((object->flags1418 & 0x10000000) != 0 && entry_surface_flag == 0) {
          FUN_005f9090((struct Unk5f9090View *)object, 0);
        } else if (object->intersects_water != 0 &&
                   entry_intersects_water == 0 && entry_underwater == 0) {
          i32 splash = object->character_context == 0 ||
                       object->character_context == 0x1f ||
                       (CTX_FLAGS(object) & 4) != 0 ||
                       object->character_context == 0xe ||
                       object->character_context == 0xd;
          if (!splash) {
            i32 animation = CurrentAnim((ANIMPACKET_s *)&object->anim_time);
            splash = animation == 5 || animation == 0x28 || animation == 0x4b ||
                     animation == 0x4c;
          }
          if (splash) {
            FUN_00439bf0(object, &object->collision_position, 0);
          }
        }
        if (object->b254 != 0 && object->character_context != 0x2c &&
            object->character_context != 0x40) {
          GameObjectRotation((struct RotationObject *)object, 2);
        }

        held_buttons = object->p112c->buttons_held;
        pressed_buttons = object->p112c->buttons_pressed;
        if (object->player_active != 0 && (object->flags1fc & 0x100) == 0 &&
            (entry_menu_id != -1 || MiniCutCam == 2)) {
          object->p112c->buttons_held = 0;
          object->p112c->buttons_pressed = 0;
        }
        Tag_Check(obj);
        FUN_004b8eb0(obj);
        object->p54->move_fn(obj);
        FUN_004d9290(object);
        if ((object->p54->model_flags & 0x200000) == 0) {
          FUN_005d2c50(object);
        }
        object->p112c->buttons_held = held_buttons;
        object->p112c->buttons_pressed = pressed_buttons;
      }

      if ((object->flags140c & 0x400000) == 0 &&
          (Unk4208f0Terrain *)CurTerr != NULL && object->b257 == 0 &&
          (WORLD->current_level->flags & 0xe0) == 0 &&
          object->position.y <
              ((Unk4208f0Terrain *)CurTerr)->minimum_height - 5.0f) {
        AILOCATOR_s *escape = object->doomed_escape_locator;
        if (escape != NULL && object->player_active == 0) {
          if ((object->flags1410 & 0x8000) != 0) {
            ObjHitObj(NULL, obj, 1, 0, 0, 1);
          }
          if (object->b257 == 0) {
            StartBigJump(obj, &object->doomed_escape_locator->position, 0, 1.0f,
                         1.0f, 0, 0);
          }
        } else {
          if (object->b254 != 0) {
            FUN_0043eab0(object, 0, 0.0f);
          }
          KillPlayer(object, 3, 1, NULL);
        }
      }
    }
  }

  entry_pad->runtime_flags &= ~0x16;
  object->force_action_target = 0;
  entry_pad->operator_data = NULL;
  NuVecSinCosScale(&object->facing_direction.x, 1.0f, object->movement_angle);
}

extern i32 LEGOCONTEXT_SPECIALMOVE;
extern i32 g_unk0096052c;
extern CHEAT_s g_unk00936f10[71];
extern f32 g_unk00961714;
extern i16 g_unk00961914;
extern i16 g_unk00961918;
extern i16 g_unk0096191c;
extern i16 g_unk00961920;
extern i16 ClimbOverride;
extern f32 g_unk0096560c;
extern f32 FRAMETIME;
void FUN_00423780(GameObject_s *obj, i32 a);
f32 GizBuildItMul(GameObject_s *obj);
f32 GizDig_GetSpeed(GameObject_s *obj);
f32 FUN_0062f230(GameObject_s *obj);
i32 Cheat_IsOn(CHEAT_s *cheat);
i32 FUN_005a7970(struct Unk5a7970Obj *obj, i32 anim, f32 *out);
void UpdateAnimPacket(struct CHARACTERMODEL_s *model, ANIMPACKET_s *packet,
                      f32 frame_step, f32 movement_speed, f32 blend_step,
                      f32 backwards_multiplier);
void FUN_005f4e00(GameObject_s *obj);
void FUN_0063a020(GameObject_s *obj);
void AddFootSteps(struct HeadObj *object);
extern "C" i32 FUN_0073c990(f32 v);
extern "C" float NuAnimEndFrame(void *animation_data);

extern i16 g_unk00961b20;
extern i16 g_unk00961b24;
struct Unk423780Mid {
  i32 pad0[2];
  char *f8;
};
struct Unk5f1330Mid *PlayerItems_CurrentItem(struct Unk5f1330Obj *p);

static __inline void Set423780(char *obj, i16 *slot, i16 v) {
  if (v != -1 && (*(i32 **)(*(char **)(obj + 0x50) + 0xc))[v] != 0) {
    *slot = v;
  }
}

void FUN_00423780(GameObject_s *obj, i32 flag) {
  obj->idle_anim = 1;
  obj->s162e = 4;
  obj->walk_anim = 0;
  obj->run_anim = 3;
  obj->weapon_anim = 0x10;
  obj->s1636 = 0x11;
  obj->shoot_anim = 0x16;
  obj->jump_animation = 6;
  obj->land_animation = 7;
  obj->s163a = 0x5c;
  obj->s163c = 0x5a;
  obj->s163e = 0x5b;
  if (obj->flags1418 & 0x20000) {
    CHARACTERMODEL_s *p50 = obj->p50;
    i16 v = g_unk00961b20;
    if (((i32 *)p50->animations)[v] != 0) {
      obj->idle_anim = v;
    }
    v = g_unk00961b24;
    if (((i32 *)p50->animations)[v] != 0) {
      obj->walk_anim = v;
      obj->s162e = g_unk00961b24;
      obj->run_anim = g_unk00961b24;
    }
  }
  if (flag != 0) {
    return;
  }
  Unk423780Mid *mid =
      (Unk423780Mid *)PlayerItems_CurrentItem((struct Unk5f1330Obj *)obj);
  if (mid != NULL) {
    Set423780((char *)obj, &obj->idle_anim, *(u16 *)(mid->f8 + (0xce)));
    Set423780((char *)obj, &obj->s162e, *(u16 *)(mid->f8 + (0xe0)));
    Set423780((char *)obj, &obj->walk_anim, *(u16 *)(mid->f8 + (0xde)));
    Set423780((char *)obj, &obj->run_anim, *(u16 *)(mid->f8 + (0xdc)));
    Set423780((char *)obj, &obj->jump_animation, *(u16 *)(mid->f8 + (0xe2)));
    Set423780((char *)obj, &obj->land_animation, *(u16 *)(mid->f8 + (0xe4)));
    Set423780((char *)obj, &obj->weapon_anim, *(u16 *)(mid->f8 + (0xd0)));
    Set423780((char *)obj, &obj->s1636, *(u16 *)(mid->f8 + (0xd2)));
    Set423780((char *)obj, &obj->shoot_anim, *(u16 *)(mid->f8 + (0xd4)));
    Set423780((char *)obj, &obj->s163a, *(u16 *)(mid->f8 + (0xd6)));
    Set423780((char *)obj, &obj->s163c, *(u16 *)(mid->f8 + (0xd8)));
    Set423780((char *)obj, &obj->s163e, *(u16 *)(mid->f8 + (0xda)));
  }
  char *h1148 = (char *)obj->p1148;
  if (h1148 != NULL && *(u8 *)(h1148 + 0x189) != 0) {
    obj->idle_anim = 0x97;
    if ((u8)obj->character_context == 0x6b &&
        ((i32 *)obj->p50->animations)[0x57c / 4] != 0) {
      obj->idle_anim = 0xbb;
    } else if ((u8)obj->character_context == 0x6e &&
               ((i32 *)obj->p50->animations)[0x590 / 4] != 0) {
      obj->idle_anim = 0x88;
    }
  } else {
    i32 *p = ((i32 *)obj->p50->animations);
    i32 v4 = p[1];
    if (v4 != 0 && p[0x64 / 4] == 0) {
      obj->idle_anim = 1;
    } else if (p[0x64 / 4] != 0 && v4 == 0) {
      obj->idle_anim = 0x19;
    } else if (((obj->flags130c & 0x80000) || obj->weapon_scale_state == 1) &&
               p[0x64 / 4] != 0) {
      obj->idle_anim = 0x19;
    }
  }
  if (obj->weapon_scale == 1.0f || obj->weapon_scale_state == 1) {
    if (((i32 *)obj->p50->animations)[0xfc / 4] != 0) {
      obj->s162e = 0x3f;
    }
  }
  // re-derive the table per use, as the original does
  if ((obj->weapon_scale == 1.0f || obj->weapon_scale_state == 1) &&
      (*((i32 **)&obj->p50->animations))[0x100 / 4] != 0) {
    obj->walk_anim = 0x40;
  } else if ((*((i32 **)&obj->p50->animations))[0x140 / 4] != 0 &&
             (obj->flags1410 & 0x40000)) {
    obj->walk_anim = 0x50;
  }
  if ((obj->weapon_scale == 1.0f || obj->weapon_scale_state == 1) &&
      (*((i32 **)&obj->p50->animations))[0x5c / 4] != 0) {
    obj->run_anim = 0x17;
  }
  if (obj->flags1418 & 0x800) {
    if ((*((i32 **)&obj->p50->animations))[0x560 / 4] != 0) {
      obj->idle_anim = 0x158;
    }
    if ((*((i32 **)&obj->p50->animations))[0x56c / 4] != 0) {
      obj->s162e = 0x15b;
    }
    if ((*((i32 **)&obj->p50->animations))[0x558 / 4] != 0) {
      obj->walk_anim = 0x156;
    }
    if ((*((i32 **)&obj->p50->animations))[0x55c / 4] != 0) {
      obj->run_anim = 0x157;
    }
  } else {
    SUIT_s *h1144 = obj->p1144;
    if (h1144 == NULL) {
      return;
    }
    u32 t = (u32)h1144->flags14;
    if (t & 0x10) {
      if ((*((i32 **)&obj->p50->animations))[0x5b0 / 4] != 0) {
        obj->s162e = 0x16c;
      }
      if ((*((i32 **)&obj->p50->animations))[0x5b4 / 4] != 0) {
        obj->walk_anim = 0x16d;
      }
      if ((*((i32 **)&obj->p50->animations))[0x5b8 / 4] != 0) {
        obj->run_anim = 0x16e;
      }
      if ((*((i32 **)&obj->p50->animations))[0x5bc / 4] != 0) {
        obj->jump_animation = 0x16f;
      }
      if ((*((i32 **)&obj->p50->animations))[0x5c0 / 4] != 0) {
        obj->land_animation = 0x170;
      }
    } else if (t & 0x40) {
      if ((u8)obj->character_context == 0x43 && obj->b9dd == 5) {
        return;
      }
      if ((*((i32 **)&obj->p50->animations))[0x31c / 4] != 0) {
        obj->s162e = 0xc7;
      }
      if ((*((i32 **)&obj->p50->animations))[0x320 / 4] != 0) {
        obj->walk_anim = 0xc8;
      }
      if ((*((i32 **)&obj->p50->animations))[0x324 / 4] != 0) {
        obj->run_anim = 0xc9;
      }
      if ((*((i32 **)&obj->p50->animations))[0x328 / 4] != 0) {
        obj->jump_animation = 0xca;
      }
      if ((*((i32 **)&obj->p50->animations))[0x32c / 4] != 0) {
        obj->land_animation = 0xcb;
      }
    } else if (t & 0x80) {
      if ((*((i32 **)&obj->p50->animations))[0x60c / 4] != 0) {
        obj->idle_anim = 0x183;
      }
      if ((*((i32 **)&obj->p50->animations))[0x610 / 4] != 0) {
        obj->s162e = 0x184;
      }
      if ((*((i32 **)&obj->p50->animations))[0x614 / 4] != 0) {
        obj->walk_anim = 0x185;
      }
      if ((*((i32 **)&obj->p50->animations))[0x618 / 4] != 0) {
        obj->run_anim = 0x186;
      }
      if ((*((i32 **)&obj->p50->animations))[0x61c / 4] != 0) {
        obj->jump_animation = 0x187;
      }
      if ((*((i32 **)&obj->p50->animations))[0x620 / 4] != 0) {
        obj->land_animation = 0x188;
      }
    } else if (t & 8) {
      if ((*((i32 **)&obj->p50->animations))[0x5cc / 4] != 0) {
        obj->idle_anim = 0x173;
      }
      if ((*((i32 **)&obj->p50->animations))[0x5d0 / 4] != 0) {
        obj->s162e = 0x174;
      }
      if ((*((i32 **)&obj->p50->animations))[0x5d4 / 4] != 0) {
        obj->walk_anim = 0x175;
      }
      if ((*((i32 **)&obj->p50->animations))[0x5d8 / 4] != 0) {
        obj->run_anim = 0x176;
      }
      if ((*((i32 **)&obj->p50->animations))[0x5dc / 4] != 0) {
        obj->jump_animation = 0x177;
      }
      if ((*((i32 **)&obj->p50->animations))[0x5e0 / 4] != 0) {
        obj->land_animation = 0x178;
      }
    } else if (t & 4) {
      if ((*((i32 **)&obj->p50->animations))[0x5ec / 4] != 0) {
        obj->idle_anim = 0x17b;
      }
      if ((*((i32 **)&obj->p50->animations))[0x5f0 / 4] != 0) {
        obj->s162e = 0x17c;
      }
      if ((*((i32 **)&obj->p50->animations))[0x5f4 / 4] != 0) {
        obj->walk_anim = 0x17d;
      }
      if ((*((i32 **)&obj->p50->animations))[0x5f8 / 4] != 0) {
        obj->run_anim = 0x17e;
      }
      if ((*((i32 **)&obj->p50->animations))[0x5fc / 4] != 0) {
        obj->jump_animation = 0x17f;
      }
      if ((*((i32 **)&obj->p50->animations))[0x600 / 4] != 0) {
        obj->land_animation = 0x180;
      }
    } else if (t & 2) {
      if ((*((i32 **)&obj->p50->animations))[0x628 / 4] != 0) {
        obj->jump_animation = 0x18a;
      }
      if ((*((i32 **)&obj->p50->animations))[0x62c / 4] != 0) {
        obj->land_animation = 0x18b;
      }
    }
  }
}

struct Unk00424090Flags {
  u32 low : 15;
  u32 parity : 1;
};

void FUN_00424090(GameObject_s *obj) {
  f32 v18 = 1.0f;
  GAMEPAD_s *ch = obj->p112c;
  if (g_unk00960578 != -1) {
    if (obj->character_context == g_unk00960578)
      return;
    if (obj->flags1418 & 0x4000)
      return;
  }
  FUN_00423780(obj, 0);
  u16 a = (u16)obj->animation_index;
  u16 b = *(u16 *)&obj->mini_anim_packet[30];
  CHARACTERMODEL_s *anim = obj->p50;
  obj->previous_animation = a;
  *(u16 *)&obj->mini_anim_packet[32] = b;
  if (!(obj->flags1f8 & 0x40000))
    ((void (*)(char *))obj->p54->animate_fn)((char *)obj);
  u16 t = (u16)obj->s3b6;
  if (t != 0xffff && ((t == 0x1a3 && (u8)obj->character_context != 0x1c) ||
                      (u16)obj->requested_anim == t))
    obj->requested_anim = (u16)obj->s3b8;
  if (anim == 0)
    return;
  u8 cl = (u8)obj->b257;
  if (cl != 0 && obj->death_delay == 0.0f)
    return;
  if (cl == 1)
    return;
  f32 sign = 1.0f;
  if (obj->flags1410 & 0x40000)
    sign = -1.0f;
  f32 s10;
  if (obj->p50->animations[obj->idle_anim] == 0) {
    GAMECHARACTERDATA_s *c24 = obj->p54->game_character;
    if (c24->flags13c & 0x100000) {
      s10 = obj->facing_direction.z * obj->velocity.z +
            obj->facing_direction.x * obj->velocity.x;
      if (s10 < 0.0f)
        s10 = 0.0f;
    } else {
      s10 = ch->input_magnitude;
    }
  } else if ((u8)obj->character_context == 0x4b) {
    s10 = ch->input_magnitude;
  } else {
    s10 = ch->animation_input_magnitude;
  }
  u8 mode = (u8)obj->character_context;
  f32 m;
  if (mode == 0x2d && obj->big_jump_destination != 0) {
    m = GizBuildItMul(obj);
  } else if ((u8)obj->character_context == 0x64 &&
             obj->big_jump_destination != 0) {
    m = GizDig_GetSpeed(obj);
  } else if (((i8)mode == LEGOCONTEXT_SPECIALMOVE ||
              (i8)mode == g_unk0096052c) &&
             obj->special_move != 0) {
    m = FUN_0062f230(obj);
  } else if (mode == 0x43 && obj->b9dd == 5 &&
             Cheat_IsOn(&g_unk00936f10[CHEAT_MAGNETMOVE]) &&
             (u16)obj->context_animation != 0xffff &&
             ((u16)obj->context_animation == (u16)g_unk00961914 ||
              (u16)obj->context_animation == (u16)g_unk00961918 ||
              (u16)obj->context_animation == (u16)g_unk0096191c ||
              (u16)obj->context_animation == (u16)g_unk00961920 ||
              (u16)obj->context_animation == (u16)ClimbOverride)) {
    m = g_unk00961714;
  } else if ((u8)obj->character_context == 0x4e &&
             Cheat_IsOn(&g_unk00936f10[CHEAT_MAGNETMOVE]) && obj->b9dd == 5 &&
             ((u16)obj->context_animation == 0xc6 ||
              (u16)obj->context_animation == 0xc8)) {
    m = g_unk00961714;
  } else {
    if (FUN_005a7970((struct Unk5a7970Obj *)obj, 0xe2, &m) == 0)
      m = 1.0f;
  }
  if ((obj->p54->game_character->flags14c & 0x80000) && obj->p1158 == 0)
    m = 0.0f;
  f32 big = FRAMETIME * 30.0 * m;
  f32 small = FRAMETIME * m;
  if ((obj->flags1418 & 0x20000) && (u8)obj->character_context == 0x26)
    v18 = g_unk0096560c;
  UpdateAnimPacket(anim, (ANIMPACKET_s *)&obj->anim_time, big * v18, s10 * sign,
                   small, obj->p54->game_character->backwards_factor);
  if (obj->anim_flags & 4) {
    f32 *p = 0;
    if (obj->anim_blending != 0) {
      if ((u16)obj->blend_target_animation == 0x5f)
        p = &obj->blend_target_time;
    } else if ((u16)obj->animation_index == 0x5f) {
      p = &obj->anim_time;
    }
    if (p != 0) {
      f32 dur = AnimDuration(obj->character_id, 0x5f, 0.0f, 0.0f, 0);
      i32 n = (i32)(dur / (f64)0.3f);
      if (NuFmod(dur, 3.0f) > 0.15f)
        n++;
      i32 idx = qrand() / (0xffff / n + 1);
      f32 lim =
          *(i8 *)(*(char **)((char *)obj->p50->animation_configs + 0x17c) +
                  0xe) *
              0.3f * idx +
          1.0f;
      if ((f64)lim <
          NuAnimEndFrame(*(void **)((char *)obj->p50->animations + 0x17c)))
        *p = lim;
      ((Unk00424090Flags *)&obj->b130c)->parity = idx;
    }
  }
  FUN_005f4e00(obj);
  FUN_0063a020(obj);
  AddFootSteps((struct HeadObj *)obj);
}

static __declspec(noinline) void FUN_00424630(char *obj, i32 a, i32 *out, i32 b,
                                              i32 c, i32 d, i32 *out2) {
  if (a == 0 && b == 0 && c == 0 && d == 0)
    return;
  *out2 = 0xc;
  *out = 0xc;
  if (a != 0) {
    if (*(u8 *)(obj + 0x257) != 0)
      return;
    {
      out[1] = 0x5a;
      out[2] = 0x5b;
      if (*(u32 *)(obj + 0x130c) & 0x200000)
        out[3] = 0x5b;
    }
  } else if (b != 0) {
    if (*(u8 *)(obj + 0x257) != 0)
      return;
    {
      out[1] = 0x5c;
      out[2] = 0x5d;
      if (*(u32 *)(obj + 0x130c) & 0x200000)
        out[3] = 0x5d;
    }
  } else if (c != 0) {
    if (*(u8 *)(obj + 0x257) != 0)
      return;
    {
      out[1] = 0x5e;
      out[2] = 0x5f;
      if (*(u32 *)(obj + 0x130c) & 0x200000)
        out[3] = 0x5f;
    }
  } else {
    if (d == 0 || *(u8 *)(obj + 0x257) != 0)
      return;
    {
      out[1] = 0x60;
      out[2] = 0x61;
      if (*(u32 *)(obj + 0x130c) & 0x200000)
        out[3] = 0x61;
    }
  }
}

struct AnimModelView {
  char pad0[0xc];
  void **anims;
};
extern "C" float NuAnimEndFrame(void *animation_data);

i32 Draw3DObjectMtx(WORLDINFO_s *world, i32 object_index, numtx_s *mtx);
i32 MatrixReflection(numtx_s *matrix, i32 axis, f32 plane, f32 override_plane,
                     numtx_s *out);
extern "C" void NuRndrStartReflectionRender(i32 value);
extern "C" void NuRndrEndReflectionRender(void);

extern i32 g_unk00962144;
extern f32 g_unk00965868;
extern f32 g_unk0096586c;
extern f32 g_unk00965870;
extern void (*g_unkac9ffc)(char *, numtx_s *, char *, f32);
f32 NuFmod(f32 a, f32 b);
void DrawObjectOnCharacter(WORLDINFO_s *world, GameObject_s *gobj,
                           i32 object_id, nuhspecial_s *special, i32 locator,
                           i32 second_locator, numtx_s *joints, i32 reflect,
                           u32 layers, numtx_s *rotation, nuvec_s *translation,
                           f32 alpha, f32 scale, i32 extra, numtx_s *out);
struct NUANGVEC;
void NuMtxSetRotateXYZVU0(numtx_s *matrix, NUANGVEC *angles);
extern "C" void FUN_0063e9b0(char *obj);

static __forceinline i32 PulsePeriod_00424720(char *n, f32 *period) {
  char *p = At<char *>(n, 8);
  if (At<i16>(p, 0xc8) == 0x57) {
    if (At<f32>(n, 0x20) < 1.0f) {
      *period = 0.1f;
      return 1;
    }
    if (At<f32>(n, 0x20) < 3.0f) {
      *period = 0.5f;
      return 1;
    }
  } else if ((At<u64>(p, 0x30) & 1) != 0 && (At<u8>(n, 0x25) & 1) == 0 &&
             At<u8>(n, 0x24) <= 2) {
    *period = At<u8>(n, 0x24) == 1 ? 0.5f : 1.0f;
    return 1;
  }
  return 0;
}

i32 Unk_00424710(void) { return 0; }

// Draws the objects in a game object's effect list (register convention:
// the owner is in edi).
static __declspec(noinline) void FUN_00424720(char *obj) {
  if (g_unk00962144 != 0) {
    NULISTHDR *list = (NULISTHDR *)(obj + 0xb18);
    for (nulistlnk_s *n = NuListGetHead(list); n != 0;
         n = NuListGetNext(list, n)) {
      char *q = At<char *>(n, 0x14);
      if (At<u8>(n, 0x26) == 0) {
        if (!(At<char *>(n, 0x14) != 0
                  ? At<f32>(n, 0x1c) == At<f32>(At<char *>(n, 0x14), 0x1c)
                  : At<f32>(n, 0x1c) == 0.0f)) {
          q = At<char *>(n, 8) + 0x5c;
        }
      }
      if (q != 0) {
        i32 locator = At<i8>(At<char *>(At<char *>(obj, 0x54), 0x24),
                             At<i16>(q, 0) + 0x1dc);
        u8 qflags = At<u8>(q, 0x20);
        nuvec_s *translation = 0;
        numtx_s rot;
        numtx_s out;
        f32 period;
        if (qflags & 1) {
          translation = (nuvec_s *)(q + 4);
        }
        numtx_s *rotation = 0;
        if (qflags & 2) {
          NuMtxSetRotateXYZVU0(&rot, (NUANGVEC *)(q + 0x10));
          rotation = &rot;
        }
        i32 pulse = 0;
        if (PulsePeriod_00424720((char *)n, &period)) {
          pulse = 1;
          f32 s = (NuSinApprox((
                       i32)(NuFmod(GameTimer.time_elapsed_mod_seconds, period) /
                            period * 65536.0f)) +
                   1.0f) *
                  0.5f;
          f64 r = 1.0f - s;
          f64 d = s;
          g_unk00965868 = d + s + r;
          g_unk00965870 = r + s * 0.5f;
          g_unk0096586c = r + s * 0.5f;
          FUN_0063e9b0(obj);
        }
        DrawObjectOnCharacter(WORLD, (GameObject_s *)obj, -1,
                              (nuhspecial_s *)(At<char *>(n, 8) + 0x100),
                              locator, -1, (numtx_s *)(obj + 0xb98), 0,
                              At<u32>(obj, 0x1584), rotation, translation, 1.0f,
                              At<f32>(n, 0x1c), 1, &out);
        if (g_unkac9ffc != 0) {
          g_unkac9ffc(obj, &out, At<char *>(n, 8), At<f32>(n, 0x20));
        }
        if (pulse != 0) {
          FUN_0063e9b0(obj);
        }
        if ((At<u64>(At<char *>(n, 8), 0x30) & 1) != 0 &&
            At<u8>(n, 0x26) == 2) {
          NuVecMtxTransform((nuvec_s *)(obj + 0xb2c),
                            (nuvec_s *)(At<char *>(n, 8) + 0x50), &out);
        }
      }
    }
  }
}
static __declspec(noinline) void FUN_00424a20(GameObject_s *obj, i32 reflect) {
  GAMECHARACTERDATA_s *ch = obj->p54->game_character;
  i32 idx = ch->shield_locator;
  nuvec_s s;
  if (obj->shield_hitpoints == 0 && ch->shield_hit_points > 0 &&
      obj->f11d0 > 0.0f) {
    if ((GameTimer.update_count & 3) >= 2)
      return;
    s.x = 1.0f;
  } else {
    if (obj->f11cc <= 0.0f)
      return;
    s.x = obj->f11cc;
  }
  numtx_s m;
  s.y = s.z = s.x;
  NuMtxSetScale(&m, &s);
  if (idx != -1 && obj->p50->points_of_interest[idx] != 0)
    NuMtxTranslate(&m, (nuvec_s *)&obj->locator_matrices[idx].m30);
  else
    NuMtxTranslate(&m, &obj->collision_position);
  Draw3DObjectMtx(0, obj->f11d0 > 0.0f ? 0x65 : 0x64, &m);
  if (reflect != 0) {
    numtx_s r;
    if (MatrixReflection(&m, obj->reflection_enabled, obj->f1548,
                         WORLD->current_level->reflect_y, &r) != 0) {
      NuRndrStartReflectionRender(0);
      Draw3DObjectMtx(0, obj->f11d0 > 0.0f ? 0x7b : 0x7a, &r);
      NuRndrEndReflectionRender();
    }
  }
}

struct Unk424bf0Noise {
  char pad0[0x1314];
  u8 noise[4];
};
i32 LevelObject_GetReflection(i32 index);

// ParaphernaliaThrust
static void FUN_00424bf0(GameObject_s *obj, i32 reflect) {
  f32 *noise_scale = &At<f32>(obj, 0x1258);
  i32 locator;
  i32 effect_index;
  if (WORLD->lev_objs[102].active != 0 && WORLD->lev_objs[103].active != 0) {
    effect_index = 0;
    for (locator = 0; locator < 20; ++locator) {
      f32 ratio;
      nuvec_s scaling;
      numtx_s matrix;
      numtx_s reflected;
      i32 first;
      i32 second;
      if ((At<u32>(obj->p54->game_character, 0x178) & (1u << locator)) == 0 ||
          *(i32 *)(At<char *>(obj, 0x50) + 0x14 + locator * 4) == 0) {
        continue;
      }
      ratio =
          (f32)((f64)((Unk424bf0Noise *)obj)->noise[effect_index++] / 255.0);
      scaling.x = (f32)(((f64)ratio - 0.5) * 0.5 * *noise_scale + *noise_scale);
      if (scaling.x <= 0.0f) {
        continue;
      }
      scaling.x *= At<f32>(obj->p54->game_character, 0x138);
      scaling.y = scaling.z = scaling.x;
      matrix = At<numtx_s>(obj, 0xb98 + locator * 0x40);
      NuMtxPreScale(&matrix, &scaling);
      Draw3DObjectMtx(0, 0x66, &matrix);
      Draw3DObjectMtx(0, 0x67, &matrix);
      if (reflect != 0 &&
          MatrixReflection(&matrix, At<u8>(obj, 0x15c3), At<f32>(obj, 0x1548),
                           WORLD->current_level->reflect_y, &reflected) != 0) {
        first = LevelObject_GetReflection(0x66);
        if (WORLD->lev_objs[first].active == 0) {
          first = 0x66;
        }
        second = LevelObject_GetReflection(0x67);
        if (WORLD->lev_objs[second].active == 0) {
          second = 0x66;
        }
        NuRndrStartReflectionRender(0);
        Draw3DObjectMtx(0, first, &matrix);
        Draw3DObjectMtx(0, second, &matrix);
        NuRndrEndReflectionRender();
      }
    }
  }
}

int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

// ParaphernaliaCommunicate
static void FUN_00424e90(GameObject_s *obj, i32 reflect) {
  char *ch = At<char *>(At<char *>(obj, 0x54), 0x24);
  i32 locator = At<i8>(ch, 0x216);
  i32 model;
  i32 reflection_model;
  numtx_s matrix;
  numtx_s reflected;
  nuvec_s scaling;
  nuvec_s blend_scaling;
  u16 angle;
  char *other;

  if (locator == -1) {
    if (At<i32>(obj, 0x1144) == 0 || At<u8>(ch, 0x208) == 0xff) {
      return;
    }
    locator = At<i8>(ch, 0x208);
    if (locator == -1) {
      return;
    }
  }
  if (At<i32>(At<char *>(obj, 0x50), 0x14 + locator * 4) == 0) {
    return;
  }
  model = -1;
  if ((At<u32>(ch, 0x144) & 0x80000) != 0) {
    model = 0xb;
  } else {
    angle = At<u16>(obj, 0x15b0);
    if (angle == id_MADHATTER) {
      model = 0x4c;
    } else {
      other = At<char *>(obj, 0x1144);
      if (other != 0) {
        if (At<u8>(other, 0x4c) == 3) {
          model = 0x48;
        } else if (At<u8>(other, 0x4c) == 4) {
          model = 0x49;
        } else if (At<u8>(other, 0x4c) == 9) {
          model = (angle == id_NIGHTWING) + 0x4a;
        }
      }
    }
  }
  matrix = At<numtx_s>(obj, 0xb98 + locator * 0x40);
  if (At<f32>(obj, 0x11d4) != 1.0f) {
    blend_scaling.z = At<f32>(obj, 0x11d4);
    blend_scaling.x = blend_scaling.y = blend_scaling.z;
    NuMtxPreScale(&matrix, &blend_scaling);
  } else {
    scaling = NuMtxGetScale(&matrix);
    if (scaling.x != 1.0f && scaling.y != 1.0f && scaling.z != 1.0f) {
      scaling.x = 1.0f / scaling.x;
      scaling.y = 1.0f / scaling.y;
      scaling.z = 1.0f / scaling.z;
      NuMtxPreScale(&matrix, &scaling);
    }
  }
  if (model == -1) {
    return;
  }
  if (WORLD->lev_objs[model].active == 0) {
    return;
  }
  angle = At<u16>(obj, 0x1644);
  if (angle != 0) {
    NuMtxPreRotateY(&matrix, angle);
  }
  NuSpecialDrawAt(&WORLD->lev_objs[model].special, &matrix);
  reflection_model = LevelObject_GetReflection(model);
  if (reflection_model != -1 && WORLD->lev_objs[reflection_model].active != 0 &&
      reflect != 0 &&
      MatrixReflection(&matrix, At<u8>(obj, 0x15c3), At<f32>(obj, 0x1548),
                       WORLD->current_level->reflect_y, &reflected) != 0) {
    NuRndrStartReflectionRender(0);
    NuSpecialDrawAt(&WORLD->lev_objs[reflection_model].special, &reflected);
    NuRndrEndReflectionRender();
  }
}

// ParaphernaliaPlace
static __declspec(noinline) void FUN_004251d0(i32 locator, GameObject_s *obj,
                                              i32 model, i32 extra_model,
                                              i32 reflect, i32 normalise) {
  nuvec_s scaling;
  numtx_s matrix;
  numtx_s reflected;
  f32 *frame;
  f32 end;
  f32 start;
  f32 marker;
  if (WORLD->lev_objs[model].active == 0 || locator == -1 ||
      *(i32 *)(At<char *>(obj, 0x50) + 0x14 + locator * 4) == 0) {
    return;
  }
  frame =
      AnimPlaying((ANIMPACKET_s *)&obj->anim_time, At<i16>(obj, 0x9d0), 1, 0);
  if (frame == 0) {
    return;
  }
  end = NuAnimEndFrame(
      (*(void ***)(At<char *>(obj, 0x50) + 0xc))[At<i16>(obj, 0x9d0)]);
  start = AnimListFrame((CHARACTERMODEL_s *)At<AnimModelView *>(obj, 0x50),
                        At<i16>(obj, 0x9d0), 0);
  if (start >= end) {
    return;
  }
  if (start < 1.0f) {
    start = 1.0f;
  }
  if (*frame < start) {
    return;
  }
  marker = AnimListFrame((CHARACTERMODEL_s *)At<AnimModelView *>(obj, 0x50),
                         At<i16>(obj, 0x9d0), 1);
  if (marker <= start) {
    return;
  }
  if (end < marker) {
    marker = end;
  }
  if (*frame < marker) {
    scaling.x = (*frame - start) / (marker - start);
  } else {
    scaling.x = 1.0f;
  }
  scaling.y = scaling.z = scaling.x;
  matrix = At<numtx_s>(obj, 0xb98 + locator * 0x40);
  if (normalise != 0) {
    NuVecNorm((nuvec_s *)&matrix, (nuvec_s *)&matrix);
    NuVecNorm((nuvec_s *)&matrix.m10, (nuvec_s *)&matrix.m10);
    NuVecNorm((nuvec_s *)&matrix.m20, (nuvec_s *)&matrix.m20);
  }
  if (model == 0xd3) {
    NuMtxPreRotateY(&matrix, At<u16>(obj, 0x9ca));
  }
  NuMtxPreScale(&matrix, &scaling);
  NuSpecialDrawAt(&WORLD->lev_objs[model].special, &matrix);
  if (extra_model != -1 && WORLD->lev_objs[extra_model].active != 0) {
    NuSpecialDrawAt(&WORLD->lev_objs[extra_model].special, &matrix);
  }
  if (reflect != 0 &&
      MatrixReflection(&matrix, At<u8>(obj, 0x15c3), At<f32>(obj, 0x1548),
                       WORLD->current_level->reflect_y, &reflected) != 0) {
    NuSpecialDrawAt(&WORLD->lev_objs[model].special, &reflected);
    if (extra_model != -1 && WORLD->lev_objs[extra_model].active != 0) {
      NuSpecialDrawAt(&WORLD->lev_objs[extra_model].special, &matrix);
    }
  }
}

static __declspec(noinline) i32 AnimFrameFraction_00425560(GameObject_s *obj,
                                                           i32 anim, f32 *out) {
  f32 *cur = AnimPlaying((ANIMPACKET_s *)&obj->anim_time, anim, 1, 1);
  f32 end;
  f32 start;
  f32 last;
  if (cur == 0) {
    return 0;
  }
  end = NuAnimEndFrame(obj->p50->animations[anim]);
  start = AnimListFrame(obj->p50, anim, 0);
  if (start < 1.0f) {
    return 0;
  }
  last = AnimListFrame(obj->p50, anim, 1);
  if (last < 1.0f) {
    return 0;
  }
  if (start > end) {
    start = end;
  }
  if (last > end) {
    last = end;
  }
  if (start >= last) {
    return 0;
  }
  if (*cur <= start) {
    *out = 0.0f;
    return 1;
  }
  if (*cur <= last) {
    *out = (*cur - start) / (last - start);
    return 1;
  }
  *out = 1.0f;
  return 1;
}

// ParaphernaliaRemove
static __declspec(noinline) void FUN_004256d0(i32 locator, GameObject_s *obj,
                                              i32 model, i32 extra_model,
                                              i32 reflect, i32 normalise) {
  nuvec_s scaling;
  numtx_s matrix;
  numtx_s reflected;
  f32 *frame;
  f32 end;
  f32 start;
  f32 fade_start;
  f32 fade_end;
  if (WORLD->lev_objs[model].active == 0 || locator == -1 ||
      *(i32 *)(At<char *>(obj, 0x50) + 0x14 + locator * 4) == 0) {
    return;
  }
  frame =
      AnimPlaying((ANIMPACKET_s *)&obj->anim_time, At<i16>(obj, 0x9d0), 1, 0);
  if (frame == 0) {
    return;
  }
  end = NuAnimEndFrame(
      (*(void ***)(At<char *>(obj, 0x50) + 0xc))[At<i16>(obj, 0x9d0)]);
  start = AnimListFrame((CHARACTERMODEL_s *)At<AnimModelView *>(obj, 0x50),
                        At<i16>(obj, 0x9d0), 0);
  if (start >= end) {
    return;
  }
  if (start < 1.0f) {
    start = 1.0f;
  }
  if (*frame < start) {
    return;
  }
  fade_start = AnimListFrame((CHARACTERMODEL_s *)At<AnimModelView *>(obj, 0x50),
                             At<i16>(obj, 0x9d0), 1);
  if (fade_start <= start) {
    return;
  }
  fade_end = AnimListFrame((CHARACTERMODEL_s *)At<AnimModelView *>(obj, 0x50),
                           At<i16>(obj, 0x9d0), 2);
  if (fade_end < fade_start) {
    fade_end = fade_start;
  }
  if (end < fade_start) {
    fade_start = end;
  }
  if (end < fade_end) {
    fade_end = end;
  }
  if (*frame <= fade_start) {
    scaling.x = 1.0f;
  } else {
    if (!(*frame < fade_end) || !(fade_start < fade_end)) {
      return;
    }
    scaling.x = 1.0f - (*frame - fade_start) / (fade_end - fade_start);
  }
  scaling.y = scaling.z = scaling.x;
  matrix = At<numtx_s>(obj, 0xb98 + locator * 0x40);
  if (normalise != 0) {
    NuVecNorm((nuvec_s *)&matrix, (nuvec_s *)&matrix);
    NuVecNorm((nuvec_s *)&matrix.m10, (nuvec_s *)&matrix.m10);
    NuVecNorm((nuvec_s *)&matrix.m20, (nuvec_s *)&matrix.m20);
  }
  if (model == 0xd3) {
    NuMtxPreRotateY(&matrix, At<u16>(obj, 0x9ca));
  }
  NuMtxPreScale(&matrix, &scaling);
  NuSpecialDrawAt(&WORLD->lev_objs[model].special, &matrix);
  if (extra_model != -1 && WORLD->lev_objs[extra_model].active != 0) {
    NuSpecialDrawAt(&WORLD->lev_objs[extra_model].special, &matrix);
  }
  if (reflect != 0 &&
      MatrixReflection(&matrix, At<u8>(obj, 0x15c3), At<f32>(obj, 0x1548),
                       WORLD->current_level->reflect_y, &reflected) != 0) {
    NuSpecialDrawAt(&WORLD->lev_objs[model].special, &reflected);
    if (extra_model != -1 && WORLD->lev_objs[extra_model].active != 0) {
      NuSpecialDrawAt(&WORLD->lev_objs[extra_model].special, &matrix);
    }
  }
}

static __declspec(noinline) i32 AnimFrameFraction_00425af0(GameObject_s *obj,
                                                           i32 anim, f32 *out) {
  f32 *cur = AnimPlaying((ANIMPACKET_s *)&obj->anim_time, anim, 1, 1);
  f32 end;
  f32 start;
  f32 last;
  if (cur == 0) {
    return 0;
  }
  end = NuAnimEndFrame(obj->p50->animations[anim]);
  start = AnimListFrame(obj->p50, anim, 0);
  if (start < 1.0f) {
    return 0;
  }
  last = AnimListFrame(obj->p50, anim, 1);
  if (last < 1.0f) {
    return 0;
  }
  if (start > end) {
    start = end;
  }
  if (last > end) {
    last = end;
  }
  if (start >= last) {
    return 0;
  }
  if (*cur <= start) {
    *out = 1.0f;
    return 1;
  }
  if (*cur <= last) {
    *out = 1.0f - (*cur - start) / (last - start);
    return 1;
  }
  *out = 0.0f;
  return 1;
}

f32 NuFmod(f32 a, f32 b);

static __declspec(noinline) void FUN_00425c60(GameObject_s *obj, i32 reflect) {
  f32 scale;
  nuvec_s scaling;
  numtx_s matrix;
  numtx_s reflected;
  u16 angle;
  i32 model;
  i32 locator;

  scale = At<f32>(obj, 0x998);
  scaling.x = scaling.y = scaling.z = scale;
  model = At<i16>(obj, 0x9d2);
  angle = 0;
  if (WORLD->lev_objs[215].active != 0) {
    angle = (u16)((f64)NuFmod(GameTimer.time_elapsed, 0.4f) /
                  0.4000000059604645 * 65536.0);
  } else if (WORLD->lev_objs[216].active == 0 &&
             WORLD->lev_objs[217].active != 0) {
    angle = (u16)((f64)NuFmod(GameTimer.time_elapsed, 3.0f) / 3.0 * 65536.0);
  }
  locator = At<i8>(At<char *>(At<char *>(obj, 0x54), 0x24), 0x208);
  if (At<u8>(obj, 0x9db) == 0x5d && WORLD->lev_objs[model].active != 0 &&
      locator != -1 &&
      At<i32>(At<char *>(obj, 0x50), 0x14 + locator * 4) != 0) {
    NuMtxSetTranslation(&matrix, &At<nuvec_s>(obj, 0xbc8 + locator * 0x40));
    NuMtxPreRotateY(&matrix, angle);
    NuMtxPreScale(&matrix, &scaling);
    Draw3DObjectMtx(0, model, &matrix);
    if (reflect != 0 &&
        MatrixReflection(&matrix, At<u8>(obj, 0x15c3), At<f32>(obj, 0x1548),
                         WORLD->current_level->reflect_y, &reflected) != 0) {
      NuRndrStartReflectionRender(0);
      Draw3DObjectMtx(0, model, &reflected);
      NuRndrEndReflectionRender();
    }
  }
}
void DrawObjectOnCharacter(WORLDINFO_s *world, GameObject_s *gobj,
                           i32 object_id, nuhspecial_s *special, i32 locator,
                           i32 second_locator, numtx_s *joints, i32 reflect,
                           u32 layers, numtx_s *rotation, nuvec_s *translation,
                           f32 alpha, f32 scale, i32 extra, numtx_s *out);

void FUN_00425ed0(i32 slot, CHARACTERMODEL_s *model, ANIMPACKET_s *packet,
                  i32 anim, u16 angle, nuvec_s *pos, u32 layers,
                  GameObject_s *obj, nuhspecial_s *special, f32 extra_scale) {
  if (slot == id_TWOFACE) {
    f32 *cur = AnimPlaying(packet, anim, 0, 0);
    if (cur != 0) {
      f32 start = AnimListFrame(model, anim, 0);
      if (start >= 1.0f) {
        f32 end = AnimListFrame(model, anim, 1);
        if (end >= start && start < *cur && *cur < end) {
          f32 last = (*cur - start) / (end - start);
          nuvec_s scaling;
          numtx_s m;
          if (last < 0.1f) {
            scaling.x = last / 0.1f;
          } else if (last < 0.9f) {
            scaling.x = 1.0f;
          } else {
            scaling.x = 1.0f - (last - 0.9f) / 0.1f;
          }
          scaling.y = scaling.z = scaling.x;
          NuMtxSetScale(&m, &scaling);
          if (extra_scale != 0.0f) {
            NuMtxScaleU(&m, extra_scale);
          }
          NuMtxRotateX(&m, (u16)(i32)(last * -65536.0f));
          NuMtxRotateY(&m, angle);
          NuMtxTranslate(&m, pos);
          m.m31 = NuSinApprox((i32)(last * 32768.0f)) * 0.2f + m.m31;
          if (special == 0) {
            DrawObjectOnCharacter(WORLD, obj, 0xda, 0, 0, -1, &m,
                                  At<u8>(obj, 0x15c4), At<u32>(obj, 0x1584), 0,
                                  0, 1.0f, 1.0f, 0, 0);
          } else {
            DrawObjectOnCharacter(WORLD, obj, -1, special, 0, -1, &m, 0, layers,
                                  0, 0, 1.0f, 1.0f, 0, 0);
          }
        }
      }
    }
  }
}

void ResetPlayer(GameObject_s *object, i32 reset_moves, nuvec_s *position,
                 i32 snap_to_surface);

extern i32 g_unk00ab3988;

extern i32 VehicleArea;
void NuRndrShadowDirCol(const NUVEC *direction, u32 colour, f32 near_distance,
                        f32 far_distance);

extern i32 Paused;

extern i32 g_unk00961b30;

i32 FUN_0059b990(CHARACTERMODEL_s *model, void *character_data,
                 ANIMPACKET_s *animation, void *matrix, void *secondary,
                 void *reflection, void *unused, void *auxiliary,
                 GameObject_s *object, u32 flags,
                 NUHGOBJ_JOINT_OVERRIDE *joints, i32 joint_count, i32 paused,
                 f32 frametime, void *output, void *callback, void *debris);

void ResetShadowMapRendering(void);

void ConfigureComplexShadow(GameObject_s *object);

extern i32 g_unk0096323c;

f32 FUN_0042e480(struct Unk42e480 *o);

struct Unk429060Out {
  u32 d[0x400];
};

extern i32 g_unk00964e54;

void EnableShadowMapRendering(i32 enable);

extern "C" void NuRndrStartReflectionRender(i32 value);

struct GameObject_s;

struct GameObject_s;

void FUN_00439de0(i32, GameObject_s **);

extern WORLDINFO_s *WORLD;

extern WORLDINFO_s *WORLD;

extern f32 FRAMETIME;

extern f32 FRAMETIME;

extern i32 MakeLayerList;

extern "C" void NuRndrEndReflectionRender(void);

extern i32 drawcharactermodel_keepmergeaction;

i32 GameDrawCharacterModel(char *model, void *animation, numtx_s *matrix,
                           numtx_s *secondary, numtx_s *reflection,
                           numtx_s *auxiliary, char *object, u32 flags,
                           void *character_data);

void FUN_007328a0(nuvec_s *position, f32 radius, i32 alpha, u16 pitch, u16 zero,
                  u16 roll);

void ConfigureComplexShadow(GameObject_s *object) {
  if (0) {
    // Called somewhere in this object and optimised out; where isn't known.
    MtxSetRotationXY_0041d2c0(0, 0, 0);
  }
  NUVEC direction;
  f32 distance;
  if (object != NULL) {
    direction.x = 65536.0f;
    direction.y = object->collision_position.y;
    direction.z = object->f21c - 0.1f;
  } else {
    direction.x = 0.0f;
    direction.y = -ComplexShadowBase * 0.25;
    direction.z = 0.0f;
  }
  distance = VehicleArea != 0 ? 150.0f : 30.0f;
  NuRndrShadowDirCol(&direction, 0x17000000u, distance, distance);
}

struct Unk426270Model {
  char pad0[3];
  u8 loaded;
};
extern i32 g_unk00963c54;
extern i32 g_unk00963fc4;
extern i32 g_unk00a94750;
extern i32 g_unk00a9474c;
extern variptr_u characterbuffer_ptr;
struct EXTRAMODEL_s;
extern i32 LEVELOBJECTCOUNT;
extern Unk426270Sc g_unk00938378[];
struct CHARACTERMODEL_s *APICharacterLoaded(i32 character_id);
void Unk_0061f120(i32 idx);
void ExtraModels_MakeList(APICHARACTERMODELLIST_s *models, i32 count,
                          EXTRAMODEL_s *extra, i16 *out, i32 max);
void IconScenes_Load(APICHARACTERMODELLIST_s *list, i32 unused, VARIPTR *buf_a,
                     VARIPTR *buf_end);
nugscn_s *IconScene_FindById(i32 id);
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 flags);

void FUN_00426270(void) {
  APICHARACTERMODELLIST_s ents[5];
  i32 model;
  i16 list[4];

  ents[1].model_id = -1;
  ents->model_id = (i16)g_unk00963c54;
  i32 first = ents->model_id;
  g_unk00a94750 = g_unk00963fc4 == 0;

  ents[2].model_id = -1;
  ents[3].model_id = -1;
  ents[4].model_id = -1;
  ents->load = 1;
  *(u8 *)((char *)ents + 0x3) = 0;
  *(u16 *)&ents[1].load = 0;
  *(u16 *)&ents[2].load = 0;
  *(u16 *)&ents[3].load = 0;
  *(u16 *)&ents[4].load = 0;
  i32 n = 1;
  g_unk00a9474c = 1;
  APILoadCharacterModels(ents, 0, &characterbuffer_ptr, characterbuffer_end,
                         g_unk0093693c, 0, 0, 0);
  model = (i32)APICharacterLoaded(ents->model_id);
  if (model != 0) {
    ExtraModels_MakeList(ents, 1, g_unk009363ac, list, 4);
    for (i32 i = 0; (u16)list[i] != 0xffff; i++) {
      ents[n].model_id = list[i];
      ents[n].load = 1;
      n++;
    }
    g_unk00a94750 = g_unk00963fc4 == 0;
    ents[n].model_id = -1;
    g_unk00a9474c = 1;
    APILoadCharacterModels(&ents[1], 0, &characterbuffer_ptr,
                           characterbuffer_end, g_unk0093693c, 0, 0, 0);
    IconScenes_Load(ents, 0, &characterbuffer_ptr, &characterbuffer_end);
    nugscn_s *scene = IconScene_FindById(first);
    if (scene != 0) {
      for (i32 i = 0; i < LEVELOBJECTCOUNT; i++) {
        if (g_unk00938378[i].type == 3 && WORLD->lev_objs[i].active == 0 &&
            NuSpecialFind(scene, &WORLD->lev_objs[i].special,
                          g_unk00938378[i].name, 1) != 0) {
          WORLD->lev_objs[i].active = 1;
        }
      }
    }
    ((Unk426270Model *)model)->loaded = 1;
    g_unk00936940 = g_unk00963c54;
  } else {
    Unk_0061f120(ents->model_id);
    g_unk00936940 = g_unk00963c54;
  }
  g_unk00963c54 = -1;
}
struct UnkAnimSceneList;
extern UnkAnimSceneList PCDisplaySceneList;

extern i32 g_unk00960684[2];
extern i32 g_unk0096068c[2];
extern i16 **g_unk00acb6d0;
extern i16 **g_unk00acb6d4;
i32 GetMenuID(void);
struct nulstnode_s *bgGetProcActive(void);
i32 Players_AveragePos(nuvec_s *position, SOCKPOSITION_s *socket_position);
i32 Unk_0061f150(i32 idx);
i32 Collection_Got(i32 id);
struct BGPROCREQ *bgPostRequest(void *fn, void *param, void *data, i32 size);

void FUN_00426510(void) {
  i32 ents[328];
  i32 buf[3];
  i32 idx;
  i32 menu = GetMenuID();
  if (menu == 0xd || menu == 0x11 || menu == 0x12 || menu == 0x13 ||
      menu == 0x10) {
    return;
  }
  if (g_unk00963c54 != -1 || g_unk00936940 != -1) {
    return;
  }
  if (bgGetProcActive() != 0) {
    g_unk00936944 = 0.1f;
    return;
  }
  if (g_unk00936944 > 0.0f) {
    g_unk00936944 = g_unk00936944 - FRAMETIME;
    return;
  }
  if ((*(i32 *)&PCDisplaySceneList) > 0xfd) {
    return;
  }
  if (WORLD->area != 0 && (WORLD->area->flags & 0x40) != 0) {
    if (Players_AveragePos((nuvec_s *)buf, 0) == 0) {
      return;
    }
  }
  i32 cur = ((i32)characterbuffer_end.addr);
  f64 ratio = (f64)(cur - ((i32)characterbuffer_base.addr)) / 7077888.0;
  i32 need = (i32)(ratio * -1048576.0);
  if ((i32)(((i32)characterbuffer_end.addr) - characterbuffer_ptr.addr) <
      (i32)((0x3ff - need) & 0xfffffc00)) {
    return;
  }
  i32 n = 0;
  for (i32 i = 0; i < 4; i++) {
    i32 v = i < 2 ? g_unk00960684[i] : g_unk0096068c[i - 2];
    if (v != -1) {
      if (APICharacterLoaded(v) == 0 && Unk_0061f150(v) == 0) {
        ents[0] = v;
        idx = 0;
        goto pick;
      }
    }
  }
  if (g_unk00acb6d0 != 0) {
    i32 k = 0;
    if (*(i32 *)g_unk00acb6d0 != 0) {
      do {
        i32 c = *g_unk00acb6d0[k];
        if (c != -1) {
          if (APICharacterLoaded(c) == 0 && Unk_0061f150(c) == 0) {
            ents[0] = c;
            idx = 0;
            goto pick;
          }
        }
        k++;
      } while (*(i32 *)(g_unk00acb6d0 + k) != 0);
    }
  }
  if (g_unk00acb6d4 != 0) {
    i32 k = 0;
    if (*(i32 *)g_unk00acb6d4 != 0) {
      do {
        i32 c = *g_unk00acb6d4[k];
        if (c != -1) {
          if (APICharacterLoaded(c) == 0 && Unk_0061f150(c) == 0) {
            ents[0] = c;
            idx = 0;
            goto pick;
          }
        }
        k++;
      } while (*(i32 *)(g_unk00acb6d4 + k) != 0);
    }
  }
  i32 mode = 1;
  do {
    i32 ch = 0;
    if (CHARCOUNT > 0) {
      do {
        if (mode != 0) {
          if (ch != id_BATMAN && ch != id_ROBIN && ch != (i16)id_NIGHTWING &&
              ch != id_BATGIRL) {
            goto next;
          }
        } else if ((GCDataList[ch].flags148 & 0x200000) == 0) {
          goto next;
        }
        if ((CDataList[ch].model_flags & 0x4002000) == 0 &&
            APICharacterLoaded(ch) == 0 &&
            (u16)CDataList[ch].animation_count + apicharsys->i2c <=
                apicharsys->animation_capacity &&
            Collection_Got(ch) != 0) {
          ents[n] = ch;
          n++;
        }
      next:
        ch++;
      } while (ch < CHARCOUNT);
      if (n != 0) {
        if (n <= 0) {
          return;
        }
        if (n > 1) {
          idx = qrand() / (0xffff / n + 1);
        } else {
          idx = 0;
        }
      pick:
        g_unk00963c54 = ents[idx];
        g_unk009c58d0 = 0.0f;
        bgPostRequest((void *)FUN_00426270, 0, 0, 0);
        return;
      }
    }
    mode--;
  } while (mode > -1);
}

struct NUHGOBJ_EVAL;
i32 NuHGobjGetLayerIndex(const char *name, NUHGOBJ_EVAL *object);

struct gameobject_s *GetOtherActivePlayer(struct gameobject_s *object) {
  struct gameobject_s *other = 0;
  if (object == (gameobject_s *)Player[0]) {
    other = (gameobject_s *)Player[1];
  } else if (object == (gameobject_s *)Player[1]) {
    other = (gameobject_s *)Player[0];
  } else {
    return 0;
  }
  if (other != 0) {
    if (((unsigned char *)other)[0x1fc] & 0x80) {
      return other;
    }
  }
  return 0;
}

extern i32 g_unk009ca894;
i32 FUN_005e76b0(struct Unk5e76b0Obj *o);
i32 FUN_005e7810(struct Unk5e76b0Obj *o);
void SpecialMove_AdjustLayerBits(GameObject_s *object, u32 &bits);

u32 FUN_004269a0(u32 bits, GameObject_s *obj) {
  GAMECHARACTERDATA_s *d = obj->p54->game_character;
  u32 a;
  u32 b;
  u32 c;
  i32 sa = d->cape_layer;
  if (sa != -1) {
    a = 1 << sa;
  } else {
    a = 0;
  }
  i32 sb = d->hair_layer;
  if (sb != -1) {
    b = 1 << sb;
  } else {
    b = 0;
  }
  i32 sc = d->hat_layer;
  if (sc != -1) {
    c = 1 << sc;
  } else {
    c = 0;
  }
  if (obj->hat == 0 && obj->character_context != 'a') {
    if ((obj->flags1418 & 0x2000) != 0) {
      bits = (bits & ~c) | b;
    }
  } else {
    bits &= ~c & ~b;
  }
  if (b != 0) {
    i32 r = FUN_005e76b0((struct Unk5e76b0Obj *)obj);
    if (r == 1) {
      bits |= b;
    } else if (r == -1) {
      bits &= ~b;
    }
  }
  if (c != 0 && FUN_005e7810((struct Unk5e76b0Obj *)obj) != 0) {
    bits &= ~c;
  }
  SUIT_s *p = obj->p1144;
  if (p != 0) {
    if ((p->flags14 & 0x200) != 0) {
      bits &= ~a;
    }
    switch (obj->b1590) {
    case 0:
      bits = p->layer_masks[0];
      break;
    case 1:
      bits = p->layer_masks[1];
      break;
    case 2:
      bits = p->layer_masks[2];
      break;
    case 3:
      bits = p->layer_masks[3];
      break;
    case 4:
      bits = p->layer_masks[4];
      break;
    default:
      bits = p->layer_masks[1];
    }
  }
  u32 m = obj->p54->game_character->ride_layers_off;
  if (m != 0 && obj->p1158 != 0 && obj->character_context == ';') {
    bits &= ~m;
  }
  if (*(i32 *)&WORLD->current_level == g_unk009ca894 &&
      obj->character_id == id_POISONBATTRAP) {
    bits = 0xe;
  }
  if ((obj->p1158 != 0 && obj->character_context == ';') ||
      obj->character_context == 'E') {
    GAMECHARACTERDATA_s *e = obj->p54->game_character;
    u32 mk = 0;
    i32 s0 = e->backpack_layers[0];
    if (s0 != -1) {
      mk = 1 << s0;
    }
    i32 s1 = e->backpack_layers[1];
    if (s1 != -1) {
      mk |= 1 << s1;
    }
    i32 s2 = e->backpack_layers[2];
    if (s2 != -1) {
      mk |= 1 << s2;
    }
    i32 s3 = e->backpack_layers[3];
    if (s3 != -1) {
      mk |= 1 << s3;
    }
    bits &= ~mk;
  }
  SpecialMove_AdjustLayerBits(obj, bits);
  return bits;
}

static void FUN_00426c50(GameObject_s *obj) {
  obj->u1584 = 0x81;
  obj->u1584 |= 1 << g_unk00936b54[qrand() / 21846];
  obj->u1584 |= 1 << g_unk00936b50[qrand() / 21846];
  obj->u1584 |= 1 << g_unk00936b4c[qrand() / 21846];
}

static void FUN_00426d10(GameObject_s *obj) {
  if ((f64)qrand() * (f64)(1.0f / 65535.0f) < 0.5) {
    obj->u1584 = 0x4001;
    obj->u1584 |= 1 << g_unk00936b6c[qrand() / 21846];
    obj->u1584 |= 1 << g_unk00936b68[qrand() / 21846];
    obj->u1584 |= 1 << g_unk00936b64[qrand() / 21846];
    obj->flags1414 &= 0xffffbfff;
  } else {
    obj->u1584 = 3;
    obj->u1584 |= 1 << g_unk00936b60[qrand() / 21846];
    obj->u1584 |= 1 << g_unk00936b5c[qrand() / 21846];
    obj->u1584 |= 1 << g_unk00936b58[qrand() / 21846];
    obj->flags1414 |= 0x4000;
  }
}

void FUN_00426ec0(void) {
  i32 i = 0;
  if (apicharsys->loaded_model_count > 0) {
    char *c = 0;
    do {
      char *ch = (char *)apicharsys->models + (i32)c;
      GAMECHARACTERDATA_s *d = &GCDataList[*(i16 *)ch];
      i32 j;
      for (j = 0; j < d->layer_count; j++) {
        d->layers[j].hierarchy_layer_index = (i16)NuHGobjGetLayerIndex(
            d->layers[j].name, (NUHGOBJ_EVAL *)(*(void **)(ch + 4)));
      }
      i++;
      c += 0x6c;
    } while (i < apicharsys->loaded_model_count);
  }
}

i32 FUN_00426f80(GameObject_s *obj) {
  if (Cheat_IsOn(&g_unk00936f10[CHEAT_SUPERSABRES])) {
    return 1;
  }
  if (obj != NULL && obj->powerup_time > 0.0f) {
    return 1;
  }
  return 0;
}

extern "C" struct numtx_s vumtx_identity;

static __declspec(noinline) void Unk_00426fc0(f32 *dst) {
  NuMtxCopyInline(dst, &vumtx_identity.m00);
}

extern nuvec_s v000;
extern f32 TOGGLEHOLDTIME;
void FUN_00423780(GameObject_s *object, i32 a);
void FUN_0041db30(GameObject_s *obj, void *unused);
void ResetCharacterIdle(GameObject_s *object, i32 mode, i32 anim);
void FUN_004b8c10(GameObject_s *object, i32 a);
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
void SetAnimTimeRandom(CHARACTERMODEL_s *model, ANIMPACKET_s *packet);

void SetFlicker(GameObject_s *object, f32 duration);
void ResetCoinPacket(COINPACKET_s *packet);

void ResetPlayerMoves(GameObject_s *object_) {
  if (0) {
    // Something in this object calls these and the call is optimised out: the
    // original has a copy of each. Which function it is isn't known.
    NuVec4Copy(0, 0);
    Unk_00426fc0(0);
  }
  GameObject_s *object = object_;
  CHARACTERDATA *character_data;
  FUN_00423780(object, 1);
  FUN_0041db30(object, ((char *)object->p54));
  object->fall_acceleration_timer = 0.0f;
  object->v200 = v000;
  object->f120c = 0.0f;
  object->f1234 = TOGGLEHOLDTIME;
  object->flags1410 |= 0x800;
  ResetCharacterIdle(object, 2, object->idle_anim);
  if ((*(void **)((char *)((char *)object->p50->animations) +
                  (object->idle_anim * 4))) != NULL) {
    ResetAnimPacket((ANIMPACKET_s *)&object->anim_time, object->idle_anim);
    SetAnimTimeRandom(object->p50, (ANIMPACKET_s *)&object->anim_time);
  } else {
    ResetAnimPacket((ANIMPACKET_s *)&object->anim_time, -1);
  }
  character_data = object->p54;
  object->previous_ground_flags = 0;
  object->ground_flags = 0;
  object->scale = character_data->model_scale;
  object->f1530 = character_data->collision_radius;
  object->bottom1524 = character_data->bottom;
  object->top1528 = character_data->top;
  ScaleGameObject(object);
  object->f1534 = 0.0f;
  SetFlicker(object, 0.0f);
  ResetCoinPacket(object->coin_packet);
  object->flags1fc &= ~0x2000u;
  object->respawn_timer = 0.0f;
  FUN_004b8c10(object, 1);
  object->u1598 = 0;
}

struct AISYS_s;
i32 NuStrICmp(const char *a, const char *b);
void AIScriptProcessorInit(AISYS_s *system, AIPACKET_s *packet,
                           AISCRIPTPROCESS_s *processor, AICREATURE_s *creature,
                           char *script_name, char *start_state_name,
                           i32 can_use_default, AISCRIPT *script,
                           AISTATE *start_state);
void ResetAICreature(GameObject_s *obj, AISYS_s *sys);
extern i32 HIGHGAMEOBJECT;

struct AICreatureView {
  char pad0[0x10];
  char script_name[0x54 - 0x10];
  u8 count;
  char pad55[0x84 - 0x55];
  u8 activation_difficulty;
  char pad85[0x87 - 0x85];
  u8 activation_type;
  char pad88[0x90 - 0x88];
  f32 start_stagger;
  char pad94[0xa8 - 0x94];
};

struct AIStateView {
  char pad0[0x18];
  char *name;
};

struct AISystemView {
  char pad0[0x224];
  AICreatureView *creatures;
  char pad228[0x1692 - 0x228];
  u16 reset_flags;
};

struct Unk4283a0PathInfo {
  u32 d[7];
};
extern nuvec_s plr_lastpos;
extern nuvec_s v000;
void FUN_004b8eb0(GameObject_s *object);

void InitPlayerAI(GameObject_s *object);
void ResetPlayerMoves(GameObject_s *object);
void Player_ClearContext(GameObject_s *object, i32 mode);
void Player_ResetContexts(GameObject_s *object);
void PlayerItems_RemoveItems(GameObject_s *obj, i32 a, i32 b, i32 drop,
                             unsigned __int64 mask, i32 e);
struct PLAYERITEMTYPE_s;
struct PLAYERITEM_s;
struct GIZMOBLOWUP_s;
PLAYERITEMTYPE_s *PlayerItemType_FindFromIx(i32 ix);
PLAYERITEM_s *PlayerItems_AddItem(GameObject_s *obj, PLAYERITEMTYPE_s *type,
                                  GIZMOBLOWUP_s *blowup, i32 held, i32 current,
                                  i32 def, f32 f);
void InitSurfaceInfo(GameObject_s *obj);
i32 SetObjOnSurface(GameObject_s *o_, i32 mode);
void NuVecSinCosScale(f32 *out, f32 scale, i32 angle);
void AISysCharacterSetPath(AIPACKET_s *packet, AIPATH_s *path);
void AISysCharacterSetPathCnx(AIPACKET_s *packet, nuvec_s *position,
                              AIPATHCNX_s *connection, i32 direction);
void AISysGetCharacterPathPos(AISYS_s *system, GameObject_s *object,
                              AIPACKET_s *packet, i32 checks, i32 ground);

void PortalGameObject(GameObject_s *object, i32 enabled, i32 update_room,
                      i16 room, nugscn_s *scene);

struct Unk427150Bits {
  u32 lo : 10;
  u32 b10 : 1;
  u32 mid : 16;
  u32 b27 : 1;
  u32 hi : 4;
};
extern i32 FreePlay;
extern u8 (*SpecialRouteCharacterTypeIDFn)(char *name);
extern u64 CharacterMaskAll;
extern i32 g_unk00962144;
void BuildObjectStateFlags(GameObject_s *object);
void ResetPlayerAI(GameObject_s *object);
i32 CanPullLevers(i32 character_id);
i32 NuSpecialExistsFn(nuhspecial_s *special);

void InitPlayerAI(GameObject_s *object_) {
  GameObject_s *object = object_;
  CHARACTERDATA *character;
  u8 type;
  u64 route_mask;
  i32 can_pull_levers;
  SUIT_s *suit;
  BuildObjectStateFlags((GameObject_s *)object);
  object->hat = NULL;
  if (NuSpecialExistsFn(
          (nuhspecial_s *)object->p54->game_character->icon_special)) {
    object->hat = object->p54;
  }
  (*(Unk427150Bits *)&object->flags1418).b10 =
      object->p54->game_character->flags148 >> 24;
  can_pull_levers = CanPullLevers(object->character_id);
  object->flags480 &= ~0x10000u;
  (*(Unk427150Bits *)&object->b1410).b27 = can_pull_levers;
  (*(u32 *)&object->route_mask) = 0;
  (*(u32 *)&object->process290[308]) = 0;
  if (FreePlay != 0 && (object->flags1f8 & 0x400) == 0) {
    (*(u32 *)&object->route_mask) = (u32)CharacterMaskAll;
    (*(u32 *)&object->process290[308]) = (u32)(CharacterMaskAll >> 32);
  } else if (SpecialRouteCharacterTypeIDFn != NULL) {
    suit = object->p1144;
    if (suit != NULL) {
      type = SpecialRouteCharacterTypeIDFn(suit->name);
    } else {
      type = SpecialRouteCharacterTypeIDFn(object->p54->file);
    }
    if (type != 0xff) {
      if (type < 64) {
        route_mask = (u64)1 << type;
        (*(u32 *)&object->route_mask) = (u32)route_mask;
        (*(u32 *)&object->process290[308]) = (u32)(route_mask >> 32);
      } else {
        (*(u32 *)&object->route_mask) = (u32)CharacterMaskAll;
        (*(u32 *)&object->process290[308]) = (u32)(CharacterMaskAll >> 32);
      }
    }
  }
  object->run_speed_override = 1000000000.0f;
  object->walk_speed_override = 1000000000.0f;
  character = object->p54;
  object->process290[180] = 0;
  object->max_y_rot_seek = 0.0f;
  object->flags140c |= 0x20;
  if (g_unk00962144 == 0 && (character->model_flags & 0x80) != 0) {
    object->flags140c |= 0x40;
  } else {
    object->flags140c &= ~0x40u;
  }
  object->doomed_escape_locator = 0;
  object->flags140c = (object->flags140c & 0x5fffc27f) | 0x80;
  object->flags1410 &= 0x7ffe6c02;
  object->hover_height_override = 1000000000.0f;
  object->flags1414 &= 0xc7df4ae4;
  object->scale_override = 1000000000.0f;
  object->flags1418 &= 0xfffffee8;
  if ((object->flags1f8 & 0x400) != 0) {
    object->flags1414 &= ~0x100000u;
  } else {
    object->flags1414 |= 0x100000;
  }
  object->u1588 = 0;
  object->u158c = 0;
  object->move_range = DEFAULT_MOVE_RANGE;
  object->flags480 &= ~0x10000000u;
  if (object->move_range > 0.0f) {
    object->flags480 = (object->flags480 & ~0x8000000u) | 0x4000000;
  } else {
    object->flags480 &= ~0xc000000u;
  }
  object->current_speed_mul = 1.0f;
  object->flags1414 &= 0xf97fffff;
  object->flags1fc &= 0xfffdffff;
  object->flags140c &= 0xff3fffff;
  if ((object->p54->model_flags & 0x8000000) != 0) {
    object->flags140c |= 0x1000000;
  } else {
    object->flags140c &= ~0x1000000u;
  }
  object->tag_flags &= ~2;
  object->alert_target_timer = 0.0f;
  object->flags480 &= 0xffffafff;
  object->pending_nearest_metric = 1000000000.0f;
  object->pending_opponent_metric = 1000000000.0f;
  object->flags140c &= 0xadff7fe0;
  object->antinode_timer = 0.0f;
  object->f13e4 = 0.0f;
  object->flags1410 &= ~0x10000000u;
  object->alert_target = 0;
  object->nearest_opponent = 0;
  object->pending_nearest_opponent = 0;
  object->ai_opponent = 0;
  object->pending_opponent = 0;
  object->awareness_lo = 0;
  object->awareness_hi = 0;
  object->seen_opponents_lo = 0;
  object->seen_opponents_hi = 0;
  object->opponent = 0;
  object->last_attacker = 0;
  object->excluded_opponents_lo = 0;
  object->excluded_opponents_hi = 0;
  object->flags1418 &= 0xff3fffff;
  memset(&object->joint_overrides, 0, 0x68);
  object->b15c5 = 0;
  object->p150c = 0;
  object->dont_avoid_character = 0;
  (*(u32 *)((char *)((char *)object) + (0x264))) = 0;
  (*(u32 *)&object->collision_exclusion_bits) = 0;
  (*(u32 *)((char *)((char *)object) + (0x26c))) = 0;
  if ((object->p54->model_flags & 0x4000) != 0 &&
      (object->b24c == -1 || object->p1158 != 0)) {
    object->flags1fc |= 2;
  } else {
    object->flags1fc &= ~2u;
  }
  if ((object->p54->game_character->flags13c & 0x2000) != 0) {
    object->flags1414 |= 4;
  } else {
    object->flags1414 &= ~4u;
  }
  object->flags1fc &= 0xffe7f7ff;
  object->flags1414 &= ~0x20u;
  object->anim_speed_mul = 1.0f;
  object->flags1410 &= 0xbbffffff;
  object->flags1418 &= 0xffe43f9f;
  object->f156c = 0.0f;
  object->invulnerable_except = 0;
  object->flags1430 = 0;
  object->u15f8 = 0;
  object->b1593 = 0;
  object->gizforce_target = 0;
  object->ignore_trigger_sets = 0;
  object->safe_platform_id = -1;
  if ((object->p54->model_flags & 0x20000000) != 0) {
    object->flags1580 |= 0x10;
  } else {
    object->flags1580 &= ~0x10u;
  }
  object->p15fc = 0;
  object->bolt_type = -1;
  ResetPlayerAI(object);
}

nuvec_s *Player_StartPos(GameObject_s *object);
void GetTopBot(GameObject_s *object);
void GameObjectDimensions(GameObject_s *object);
void FUN_0063e260(void *position, RTL_DATA *lighting, void *rtl);
void GameObjectOrigin(GameObject_s *object);
extern i32 Door_NextSock;
extern i32 complexsockposition_forcesock;
extern i32 movegamecamera_forcesock;
extern u32 ResetBits;
extern PLAYERSTARTENTRY PlayerStart[8];
struct RUMBLE_PACKET_RESOURCE;
void ResetRumble(RUMBLE_PACKET_RESOURCE *packet);
void ResetMiniAnimPacket(MINIANIMPACKET_s *packet, i32 anim);
void CurrentStart(GameObject_s *object, i32 a, i32 b);
f32 FUN_004b87f0(GameObject_s *object);
void FUN_00486120(GameObject_s *object);
void FUN_0040f450(GameObject_s *object);
i32 GetMaxHitPoints(GameObject_s *object);
void SetHitPoints(GameObject_s *object, i32 hp);
i32 FUN_005a2640(GameObject_s *obj_, SOCKSYS_s *system, i32 level_index);
f32 FUN_004ba060(GameObject_s *object, f32 a);
// This file's copy of NuSinApprox: ResetPlayer only matches when the compiler
// does not know the callee. tools/exe.py links the calls to NuSinApprox.
f32 FUN_0041d1e0(i32 angle);

void ResetPlayer(GameObject_s *object, i32 reset_moves, nuvec_s *position,
                 i32 snap_to_surface) {
  GameObject_s *object_ = object;
  i32 restore_hitpoints;
  i32 player_index;
  f32 surface_y;
  u16 facing;
  if (object == NULL) {
    return;
  }
  restore_hitpoints =
      object->b24c != -1 && ((u8)object->character_context) == 0x2b;
  if (reset_moves != 0) {
    if (position == NULL) {
      position = Player_StartPos(object);
    }
    if (position != NULL) {
      object->position = *position;
    }
    if (object->b24c != -1) {
      object->flags1414 |= 0x200;
    }
    ResetPlayerMoves(object_);
    object->collision_position = object->position;
    object->v98 = object->position;
    plr_lastpos = object->collision_position;
    object->start_position = object->collision_position;
    object->reset_velocity = v000;
    object->velocity = object->reset_velocity;
    GetTopBot(object);
    GameObjectDimensions(object);
    object->flags130c &= ~0x20000000u;
    object->b15c1 = 0;
    object->b258 = 0;
    GameObjectOrigin(object);
    ResetRumble(&object->p112c->rumble);
    FUN_0063e260(&object->position, (RTL_DATA *)(&object->lighting_packet),
                 WORLD->rtl_set);
    ResetMiniAnimPacket((MINIANIMPACKET_s *)object->mini_anim_packet, -1);
    object->sock_position.sock_index = -1;
    object->sock_position.segment = -1;
    if (WORLD->sock_sys != NULL) {
      if (Door_NextSock != -1 &&
          WORLD->sock_sys->socks[Door_NextSock].valid != 0) {
        complexsockposition_forcesock = Door_NextSock;
        movegamecamera_forcesock = Door_NextSock;
      }
      ComplexSockPosition(
          WORLD->sock_sys, &object->position, object->sock_position.sock_index,
          object->sock_position.segment, &object->sock_position);
      ComplexSockAngles(&object->sock_angles);
    }
    if (object->b24c >= 0 && object->b24c < 8) {
      player_index = object->b24c;
    } else {
      player_index = object->object_id;
    }
    object->pitch_angle = 0;
    facing = PlayerStart[player_index].angle;
    object->movement_facing_angle = facing;
    object->facing_angle = facing;
    object->movement_angle = facing;
    object->roll_angle = 0;
    NuVecSinCosScale(&object->facing_direction.x, 1.0f, facing);
    object->f10d8 = 1.0f;
    object->f10dc = 0.0f;
    CurrentStart(object_, 0, 1);
    object->flags130c &= ~0x20000000u;
    object->flags1410 &= 0xdfbfffff;
    object->b254 = 1;
    object->b15c1 = 0;
    object->b258 = 0;
    object->contact_count = 0;
    InitSurfaceInfo(object_);
    surface_y = FUN_004b87f0(object_);
    if (snap_to_surface != 0 && (object->p54->model_flags & 0x2000) == 0) {
      SetObjOnSurface(object, 0);
    } else if ((f64)surface_y != 2000000.0) {
      object->position.y = surface_y;
      object->collision_position = object->position;
      object->v98 = object->position;
      plr_lastpos = object->collision_position;
      object->start_position = object->collision_position;
    }
    FUN_00486120(object_);
    FUN_0040f450(object_);
    PortalGameObject(object_, 1, 1, -1, WORLD->current_gscn);
    if ((ResetBits & 2) != 0 || object->b257 != 0 || restore_hitpoints != 0) {
      SetHitPoints(object_, GetMaxHitPoints(object_));
      object->shield_state = 4;
    }
    if ((ResetBits & 8) != 0) {
      player_index = object->b24c;
      if (PlayerProgress[player_index].jump_variant != 0) {
        object->jump_variant_state = 1;
      }
      object->shield_state = PlayerProgress[player_index].saved_hitpoints;
    }
    ResetPlayerAI(object);
    object->last_safe_position = object->position;
    object->saved_position = object->position;
    if ((object->p54->model_flags & 0x2000) != 0) {
      object->in_narrow_socket =
          (u8)FUN_005a2640(object_, WORLD->sock_sys, WORLD->level_idx);
      object->f1254 = FUN_004ba060(object_, 0.0f);
    } else {
      object->f1254 = 0.0f;
    }
    if (object->f1254 > 0.0f) {
      object->velocity.x = FUN_0041d1e0(object->facing_angle) * object->f1254;
      object->velocity.z =
          FUN_0041d1e0(object->facing_angle + 0x4000) * object->f1254;
    }
  } else {
    object->f1254 = 0.0f;
  }
  object->flags1fc &= 0xfffdfa83;
  object->f152c = 1.0f;
  object->flags1410 |= 0x800;
  object->flags130c |= 0x20000;
  object->f1544 = 0.0f;
  object->f1238 = 0.0f;
  object->directional_seek_multiplier = 1.0f;
  object->b257 = 0;
  object->previous_floor_height = 2000000.0f;
  object->effect_flags = 0;
  object->flags1f8 |= 0x100;
  object->flags1f8 ^= 0x100;
  object->flags1418 &= 0xffffbfff;
  object->safe_platform_id = -1;
  (*(f32 *)((char *)((char *)object) + (0x124c))) = 0.0f;
  object->offscreen_time = 0.0f;
  object->camera_screen_position.z = -1.0f;
  object->f126c = 0.0f;
  object->fb84 = 0.0f;
  object->seek_scale133c = 0.0f;
  object->turn_seek = 0.0f;
}

// from saga-pc legogame/creature.cpp
extern "C" void SetPlayerGroupPosition(f32 x, f32 y, f32 z) {
  i32 i;
  NUVEC offset = {0.0f, 0.0f, 0.2f};
  for (i = 0; i < g_unk00ab3988; i++) {
    NUVEC position = {x, y, z};
    NuVecAdd(&position, &position, &offset);
    ResetPlayer(Player[i], 1, &position, 1);
    NuVecRotateY(&offset, &offset, 0x2000);
  }
}

struct Unk428c70Bits {
  u32 lo : 14;
  u32 b14 : 1;
  u32 hi : 17;
};
struct Unk427de0Flags {
  u32 lo : 25;
  u32 b25 : 1;
  u32 hi : 6;
};
SUIT_s *Unk_FindItemByIds(i32 id);
struct Unk427de0F1fc {
  u32 lo : 13;
  u32 b13 : 1;
  u32 hi : 18;
};
struct Unk427de0Path {
  u32 d[7];
};
extern i32 g_unk00966620;
void Shards_HandleLostObj(WORLDINFO_s *world, GameObject_s *object);
i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
void DestroySnakeBody(GameObject_s *object);
void InitPartyCharacterScript(struct Unk432480Obj *obj, i32 flag);
void FUN_005f52c0(GameObject_s *object, i32 current);
i32 FUN_005f9990(GameObject_s *obj, i32 flag);
void FUN_0041e0c0(GameObject_s *object);
void FUN_004c51e0(struct Unk4c51e0 *p);
i32 NewPlayerCharacter(GameObject_s *object, i32 id, i32 old_id, i32 unused) {
  nuvec_s velocity;
  Unk427de0Path path;
  u32 saved_locator;
  u32 saved_frame_state;
  u32 saved_ai_flag;
  u32 lean_enabled;
  i32 saved_flag;
  i32 lean;
  i32 context;
  i32 health;
  i32 hitpoints;
  u8 route;
  u8 next_route;
  i32 on_surface;
  i32 saved_frame;
  i32 saved_sprite;
  if (id == old_id || id < 0 || id >= CHARCOUNT ||
      apicharsys->playermodelids[id] == -1) {
    return 0;
  }
  Shards_HandleLostObj(WORLD, object);
  if (VehicleArea == 0) {
    AddGameDebris(WORLD->debris_sys, g_unk00966620,
                  &object->collision_position);
  }
  context = object->character_context;
  lean = ((i16)object->movement_lean_angle);
  lean_enabled = object->p54->model_flags & 0x2000;
  DestroySnakeBody(object);
  object->character_id = (i16)id;
  object->p50 = &apicharsys->models[apicharsys->playermodelids[id]];
  object->p54 = &apicharsys->char_data[id];
  velocity = object->velocity;
  health = object->current_hp;
  hitpoints = object->hitpoints;
  saved_flag = (object->flags1fc >> 13) & 1;
  saved_sprite = object->safe_platform_id;
  object->last_takeover = 0;
  object->p1144 = Unk_FindItemByIds(id);
  (*(Unk428c70Bits *)&object->b1414).b14 =
      object->p54->game_character->flags13c >> 17;
  FUN_004c51e0((struct Unk4c51e0 *)object);
  saved_ai_flag = (object->flags1410 >> 25) & 1;
  saved_locator = (*(u32 *)&object->doomed_escape_locator);
  route = object->b3cc;
  next_route = object->b3cd;
  path = (*(Unk427de0Path *)&object->path_info.path);
  saved_frame_state = object->u1428;
  saved_frame = object->u490;
  InitPlayerAI(object);
  InitPartyCharacterScript((struct Unk432480Obj *)object, 1);
  ((void (*)(GameObject_s *, i32, i32, i32, i32, i32))PlayerItems_RemoveItems)(
      object, 1, 0, 1, 0, 0);
  FUN_005f52c0(object, 0);
  if (saved_sprite != -1) {
    object->safe_platform_id = (i16)saved_sprite;
  }
  object->f152c = 1.0f;
  (*(Unk427de0Flags *)&object->b1410).b25 = saved_ai_flag;
  object->doomed_escape_locator = (AILOCATOR_s *)saved_locator;
  object->b3cc = route;
  object->b3cd = next_route;
  (*(Unk427de0Path *)&object->path_info.path) = path;
  object->u1428 = saved_frame_state;
  object->u490 = saved_frame;
  object->u1584 = object->p54->game_character->layer_mask;
  object->shield_hitpoints = object->p54->game_character->shield_hit_points;
  object->shield_state = 4;
  Player_ClearContext(object, 1);
  ResetPlayerMoves(object);
  FUN_0041e0c0(object);
  ResetAnimPacket((ANIMPACKET_s *)&object->anim_time, -1);
  Player_ResetContexts(object);
  GetTopBot(object);
  GameObjectDimensions(object);
  object->f120c = 2.0f;
  object->f1234 = TOGGLEHOLDTIME;
  object->flags1410 |= 0x800;
  InitSurfaceInfo(object);
  on_surface = SetObjOnSurface(object, 1);
  FUN_00486120(object);
  FUN_0040f450(object);
  object->f13fc = 0.0f;
  object->f1400 = 0.0f;
  object->flags1410 &= 0xff7fffff;
  (*(Unk427de0F1fc *)&object->b1fc).b13 = saved_flag;
  object->current_hp = (u8)health;
  object->hitpoints = (u8)hitpoints;
  ResetMiniAnimPacket((MINIANIMPACKET_s *)object->mini_anim_packet, -1);
  if (object->torpedo != NULL) {
    object->torpedo->count = 0;
  }
  object->weapon_scale = (object->flags130c & 0x80000) != 0 ? 1.0 : 0.0;
  object->weapon_scale_state = 0;
  if (on_surface == 0) {
    object->velocity.y = velocity.y;
  } else {
    object->ground_contact_grace_timer = 0.2f;
  }
  if (context == 0x33 && FUN_005f9990(object, 0) != 0) {
    object->velocity.x = velocity.x;
    object->velocity.z = velocity.z;
  }
  if (object->velocity.y == 0.0f) {
    object->velocity.y = -0.1f;
  }
  if (lean_enabled != 0 && (object->p54->model_flags & 0x2000) != 0) {
    object->movement_lean_angle = (u16)lean;
  }
  object->view_distance =
      apicharsys->char_data[object->character_id].game_character->viewrange;
  object->hear_distance =
      apicharsys->char_data[object->character_id].game_character->heardistance;
  object->max_view_height = apicharsys->char_data[object->character_id]
                                .game_character->max_viewheight;
  object->min_view_height = apicharsys->char_data[object->character_id]
                                .game_character->min_viewheight;
  if (object->character_id == id_CIVVY) {
    FUN_00426d10(object);
  } else if ((object->p54->game_character->b146 & 1) != 0) {
    FUN_00426c50(object);
  }
  InitCreatureModelFlags(object);
  return 1;
}

void ResetAICreature(GameObject_s *object_, AISYS_s *system) {
  GameObject_s *object = object_;
  AICREATURE_s *creature;
  char *path_info;
  char *row;
  AIGROUP_s *group;
  NUVEC offset;
  i32 angle;
  PLAYERITEMTYPE_s *item;
  if (object == NULL) {
    return;
  }
  FUN_004b8eb0(object_);
  FUN_004d9290(object_);
  object->safe_platform_id = -1;
  if (system == NULL) {
    return;
  }
  InitPlayerAI(object_);
  ResetPlayerMoves(object_);
  Player_ClearContext(object_, 1);
  Player_ResetContexts(object_);
  object->current_hp = object->hitpoints =
      object->p54->game_character->hit_points;
  object->shield_hitpoints = object->p54->game_character->shield_hit_points;
  object->shield_state = 4;
  creature = &system->creatures[object->b3c8];
  ((void (*)(GameObject_s *, i32, i32, i32, i32, i32))PlayerItems_RemoveItems)(
      object_, 1, 1, 1, 0, 0);
  if (creature->variant >= 0 && creature->variant < 5) {
    {
      item = PlayerItemType_FindFromIx(
          object->p54->game_character->default_items[creature->variant]);
      if (item != NULL) {
        PlayerItems_AddItem(object_, item, NULL, 1, 1, 1, item->lifetime);
      }
    }
  }
  object->process290[180] = creature->set;
  if ((creature->flags & 1) != 0) {
    object->flags480 |= 0x80;
  } else {
    object->flags480 &= ~0x80;
  }
  object->flags480 &= ~0x40000;
  object->view_distance = creature->view_distance;
  object->hear_distance = creature->hear_distance;
  object->max_view_height = creature->max_view_height;
  object->min_view_height = creature->min_view_height;
  offset.x = (f32)((object->group_column + 1) / 2) * creature->x_spacing;
  if ((object->group_column & 1) != 0) {
    offset.x = -offset.x;
  }
  offset.y = 0.0f;
  offset.z = -creature->z_spacing * (f32)object->group_row;
  if (object->respawn_count != 0 && object->respawn_locator != NULL) {
    angle = (*(i32 *)((char *)((char *)object->respawn_locator) + (0x1c)));
    NuVecRotateY(&offset, &offset, angle);
    NuVecAdd(&object->position, &offset,
             &(*(NUVEC *)((char *)((char *)object->respawn_locator) + (0x10))));
    path_info = ((char *)object->respawn_locator) + 0x20;
    object->respawn_locator = (void *)NULL;
  } else {
    angle = creature->y_rotation;
    NuVecRotateY(&offset, &offset, angle);
    NuVecAdd(&object->position, &offset, &creature->position);
    path_info = (char *)creature + 0x30;
  }
  object->collision_position = object->position;
  object->v98 = object->collision_position;
  plr_lastpos = object->collision_position;
  object->start_position = object->collision_position;
  object->reset_velocity = v000;
  object->velocity = object->reset_velocity;
  InitSurfaceInfo(object_);
  if (VehicleArea != 0 &&
      (object->p54->game_character->flags14c & 0x6000) != 0) {
    SetObjOnSurface(object, 1);
  } else {
    SetObjOnSurface(object, 0);
  }
  object->movement_facing_angle = object->facing_angle =
      object->movement_angle = (u16)angle;
  NuVecSinCosScale(&object->facing_direction.x, 1.0f, (u16)angle);
  AISysCharacterSetPath((AIPACKET_s *)&object->u290,
                        (AIPATH_s *)(*(void **)((char *)(path_info) + (0))));
  AISysCharacterSetPathCnx(
      (AIPACKET_s *)&object->u290, &object->position,
      (AIPATHCNX_s *)(*(void **)((char *)(path_info) + (4))),
      (*(u8 *)((char *)(path_info) + (8))));
  object->b257 = 0;
  ((void (*)(AISYS_s *, void *, void *, void *, void *, void *, i32, void *,
             void *))AIScriptProcessorInit)(
      WORLD->aisys, (char *)object + 0x290, (char *)object + 0x290,
      (char *)creature, (char *)creature + 0x10, 0, 1, 0, 0);
  object->s3b4 = -1;
  object->b3cc = 0xff;
  object->b3cd = 0;
  AISysGetCharacterPathPos(WORLD->aisys, object, (AIPACKET_s *)&object->u290,
                           0xff, object->ground_flags);
  ResetAnimPacket((ANIMPACKET_s *)&object->anim_time, object->idle_anim);
  SetAnimTimeRandom(object->p50, (ANIMPACKET_s *)&object->anim_time);
  object->movement_destination = object->position;
  object->movement_stopping_distance = 0.0f;
  object->f15d4 = 0.0f;
  object->flags480 &= ~0x1000000;
  object->path_target = 0;
  object->b15ca = 0;
  object->b15cb = 0;
  PortalGameObject(object_, 1, 1, -1, WORLD->current_gscn);
  object->flags1fc |= 0x1000;
  ++object->respawn_count;
  object->b3ce = 2;
  group = object->group;
  if (group != NULL) {
    group->member_is_alive |= (u32)((u64)1 << object->group_member_index);
    row = ((char *)object->group) + 0x54 + object->group_row * 56;
    (*(u8 *)((char *)(row) + (0x31))) |=
        (u8)((u64)1 << (object->group_member_index -
                        creature->count_across * object->group_row));
    if (object->group_column == 0) {
      (*(NUVEC *)((char *)(row) + (0x1c))) = object->position;
      (*(Unk4283a0PathInfo *)((char *)(row) + (0))) =
          (*(Unk4283a0PathInfo *)&object->path_info.path);
      (*(u32 *)((char *)(row) + (0x28))) = object->movement_angle;
      (*(u32 *)((char *)(row) + (0x34))) &= ~2u;
      (*(u32 *)((char *)(row) + (0x2c))) = 0;
    }
  }
  object->last_safe_position = object->position;
  object->saved_position = object->position;
  if ((object->b1580 & 0x10) != 0 &&
      (*(u32 *)((char *)((char *)object->p50->animations) + (0x104))) != 0) {
    object->context_timer = 1000000000.0f;
    object->character_context = 0x17;
    object->context_animation = 0x41;
    ResetAnimPacket((ANIMPACKET_s *)&object->anim_time, 0x41);
  }
}

void ResetAICreatures(AISYS_s *system) {
  GameObject_s *object;
  AICreatureView *creature;
  i32 index;
  if (system == NULL || (((AISystemView *)system)->reset_flags & 1) != 0) {
    return;
  }
  ((AISystemView *)system)->reset_flags |= 1;
  object = Obj;
  for (index = 0; index < HIGHGAMEOBJECT; ++index, ++object) {
    if ((object->flags1fc & 1) == 0 || !object->creature) {
      continue;
    }
    object->flags1fc &= ~0x1000u;
    if (WORLD->level_progress != NULL &&
        (((u64)1 << index) &
         *(u64 *)((char *)WORLD->level_progress + 0x2808)) != 0) {
      object->b257 = 1;
    } else {
      creature = &*(AICreatureView *)system->creatures[object->b3c8].name;
      object->respawn_count = 0;
      object->b3ce = 0;
      ((void (*)(AISYS_s *, void *, void *, void *, void *, void *, i32, void *,
                 void *))AIScriptProcessorInit)(
          WORLD->aisys, ((char *)&object->u290), ((char *)&object->u290),
          creature, creature->script_name, (void *)"InActive", 1, NULL, NULL);
      if (object->ai_state != NULL &&
          ((AIStateView *)object->ai_state)->name != NULL &&
          NuStrICmp(((AIStateView *)object->ai_state)->name, "InActive") == 0) {
        creature->activation_type = 2;
      }
      if (creature->activation_type != 0) {
        continue;
      }
      if ((u8)Game_->adaptive_difficulty >= creature->activation_difficulty) {
        if (creature->count > 1 && creature->start_stagger > 0.0f &&
            object->group_member_index != 0) {
          object->spawn_delay =
              (f32)object->group_member_index * creature->start_stagger;
          object->b3ce = 1;
        } else {
          ResetAICreature(object, system);
        }
        continue;
      }
    }
    object->b3ce = 4;
  }
}
GAMEPAD_s *GamePad_Allocate(void);
void Unk4c51b0_Clear(struct Unk4c51b0 *p);
void FUN_005f1380(nulistlnk_s *o);

i32 InitCreature(GameObject_s *object_, i32 id, i32 parameter) {
  GameObject_s *object = object_;
  char *character;
  nuvec_s start;
  char **animations;
  GAMEPAD_s *pad;
  i32 animation;
  addcreature_override_id_check = 0;
  if (id < 0) {
    return 0;
  }
  if (id >= 0x148) {
    return 0;
  }
  if (apicharsys->playermodelids[id] == -1) {
    return 0;
  }
  object->p54 = &apicharsys->char_data[id];
  object->u1584 = object->p54->game_character->layer_mask;
  object->flags1f8 = 0;
  object->platform_id = -1;
  memset(&object->shadows, 0, 0xa90);
  object->b24c = -1;
  *(i8 *)&object->b9ef = -1;
  start = *Player_StartPos(object);
  object->flags1f8 |= 2;
  if (parameter != 0) {
    object->flags1f8 |= 0x4000;
  }
  if ((WORLD->current_level->flags & 0x40000) == 0) {
    object->flags1f8 |= 0x40;
  }
  pad = GamePad_Allocate();
  object->p112c = pad;
  pad->input_mode = 1;
  object->current_hp = object->hitpoints =
      object->p54->game_character->hit_points;
  Unk4c51b0_Clear((struct Unk4c51b0 *)object);
  FUN_0041db30(object, ((char *)object->p54));
  object->v200 = v000;
  object->shield_hitpoints = object->p54->game_character->shield_hit_points;
  object->shield_state = 4;
  object->character_id = (i16)id;
  object->p50 = &apicharsys->models[apicharsys->playermodelids[id]];
  object->p1144 = Unk_FindItemByIds((i16)id);
  object->b3c8 = 0xff;
  FUN_0041e0c0(object);
  object->death_delay = 0.5f;
  object->start_position = start;
  object->position = start;
  object->v98 = start;
  object->collision_position = start;
  GetTopBot(object);
  GameObjectDimensions(object);
  FUN_00423780(object, 1);
  object->animation_index = ((u16)object->idle_anim);
  if (object->p50 != NULL) {
    animations = ((char **)object->p50->animations);
    if (animations[object->animation_index] == NULL) {
      for (animation = 0; animation < 0x1a3; ++animation, ++animations) {
        if (*animations != NULL) {
          break;
        }
      }
      if (animation < 0x1a3) {
        object->animation_index = (i16)animation;
      }
    }
  }
  ResetAnimPacket((ANIMPACKET_s *)&object->anim_time, object->animation_index);
  ResetCharacterIdle(object, 2, object->idle_anim);
  FUN_0063e260(&object->position, (RTL_DATA *)(&object->lighting_packet),
               WORLD->rtl_set);
  object->mover_height = object->radius + default_mover_extra;
  GameObjectOrigin(object);
  object->last_safe_position = object->position;
  object->saved_position = object->position;
  (*(Unk428c70Bits *)&object->b1414).b14 =
      object->p54->game_character->flags13c >> 17;
  FUN_004c51e0((struct Unk4c51e0 *)object);
  if (object->character_id == id_CIVVY) {
    FUN_00426d10(object);
  } else if ((object->p54->game_character->b146 & 1) != 0) {
    FUN_00426c50(object);
  }
  InitCreatureModelFlags(object);
  FUN_005f1380((nulistlnk_s *)&object->mini_anim_packet[40]);
  return 1;
}

// Called through a constant heavy wrapper that must not inline it.
__declspec(noinline) i32 GameDrawCharacterModel(
    char *model, void *animation, numtx_s *matrix, numtx_s *secondary,
    numtx_s *reflection, numtx_s *auxiliary, char *object, u32 flags,
    void *character_data) {
  numtx_s special_matrix;
  numtx_s scaled_matrix;
  numtx_s scaled_reflection;
  Unk429060Out output_matrices;
  i32 drag_bomb;
  i32 complex_shadow;
  i32 result;
  i32 i;
  i32 alpha;
  f32 radius;
  u8 level_alpha;
  char *config;
  drag_bomb = 0;
  if (object != NULL &&
      ((*(u8 *)((char *)((*(
                    char **)((char *)((*(char **)((char *)(object) + (0x54)))) +
                             (0x24)))) +
                (0x144))) &
       8) != 0 &&
      Cheat_IsOn(&g_unk00936f10[CHEAT_TOWDEATHSTAR]) && g_unk0096323c != -1 &&
      WORLD->lev_objs[g_unk0096323c].active != 0) {
    ResetShadowMapRendering();
    special_matrix = *matrix;
    drag_bomb = 1;
    NuSpecialDrawAt(&WORLD->lev_objs[g_unk0096323c].special, &special_matrix);
    if (reflection != NULL) {
      special_matrix = *reflection;
      NuRndrStartReflectionRender(1);
      NuSpecialDrawAt(&WORLD->lev_objs[g_unk0096323c].special, &special_matrix);
      NuRndrEndReflectionRender();
    }
    nuvec_s half_scale;
    half_scale.x = half_scale.y = half_scale.z = 0.5f;
    scaled_matrix = *matrix;
    matrix = &scaled_matrix;
    NuMtxPreScale(matrix, &half_scale);
    if (reflection != NULL) {
      scaled_reflection = *reflection;
      reflection = &scaled_reflection;
      NuMtxPreScale(reflection, &half_scale);
    }
  }
  complex_shadow = 0;
  if (object != NULL &&
      ((*(u32 *)((char *)((*(char **)((char *)(object) + (0x54)))) + (4))) &
       0x10000) != 0) {
    (*(u8 *)((char *)((*(char **)((char *)(model) + (4)))) + (0x1a0))) = 0;
    if (reflection != NULL) {
      ConfigureComplexShadow((GameObject_s *)object);
      complex_shadow = 1;
    }
  } else {
    (*(u8 *)((char *)((*(char **)((char *)(model) + (4)))) + (0x1a0))) = 1;
  }
  drawcharactermodel_keepmergeaction = g_unk009c5980;
  (*(void **)&MakeLayerList) =
      ((void *)GCDataList[*(i16 *)((char *)(model) + (0))].make_layer_list);
  if (character_data == NULL && object != NULL) {
    character_data = (*(void **)((char *)(object) + (0x54)));
  }
  result = FUN_0059b990(
      (CHARACTERMODEL_s *)model, character_data, (ANIMPACKET_s *)animation,
      matrix, secondary, reflection, NULL, auxiliary, (GameObject_s *)object,
      flags,
      (NUHGOBJ_JOINT_OVERRIDE *)(object != NULL && g_unk00961b30 != 0
                                     ? object + 0x1470
                                     : NULL),
      object != NULL && g_unk00961b30 != 0
          ? (*(u8 *)((char *)(object) + (0x15c5)))
          : 0,
      Paused, FRAMETIME, &output_matrices, (void *)FUN_00439de0,
      WORLD->debris_sys);
  if (result == 0) {
    if (object != NULL && auxiliary != NULL &&
        (*(i32 *)((char *)(object) + (0x1164))) == 0) {
      for (i = 0; i < 20; i++) {
        if ((*(void **)((char *)(model) + (0x14 + i * 4))) != NULL) {
          auxiliary[i] = (*(numtx_s *)((char *)(object) + (0xb8)));
          (*(nuvec_s *)&auxiliary[i].m30) =
              (*(nuvec_s *)((char *)(object) + (0x80)));
          auxiliary[i].m31 = auxiliary[i].m31 -
                             ((*(f32 *)((char *)(object) + (0x1528))) +
                              (*(f32 *)((char *)(object) + (0x1524)))) *
                                 (*(f32 *)((char *)(object) + (0xa8))) * 0.5;
        }
      }
    }
  } else if (object == NULL ||
             (((*(u32 *)((char *)(object) + (0x1410))) & 0x40000000) == 0 &&
              ((*(u32 *)((char *)((*(char **)((char *)(object) + (0x54)))) +
                         (4))) &
               0x10000) == 0)) {
    if (secondary != NULL && object != NULL) {
      level_alpha = WORLD->current_level->blobshadow_alpha;
      if (level_alpha > 0 && (*(f32 *)((char *)(object) + (0x1554))) > 0.0f &&
          (*(f32 *)((char *)(object) + (0x1450))) > 0.0f &&
          ((*(f32 *)((char *)(object) + (0x220))) == -1.0f ||
           (LayerTypes[*(i8 *)((char *)(object) + (0x24f))].flags & 1) == 0) &&
          g_unk00964e54 != 0) {
        config = (*(char **)((char *)((*(char **)((char *)(object) + (0x54)))) +
                             (0x24)));
        if ((*(u8 *)((char *)(config) + (0x1da))) < 0xff) {
          alpha = (*(u8 *)((char *)(config) + (0x1da)));
        } else {
          alpha = level_alpha;
        }
        if (alpha > 0) {
          if ((*(f32 *)((char *)(config) + (0x120))) < 99.0f) {
            radius = (*(f32 *)((char *)(config) + (0x120)));
          } else {
            radius =
                (*(f32 *)((char *)((*(char **)((char *)(object) + (0x54)))) +
                          (0x30)));
          }
          if (radius > 0.0f) {
            radius = FUN_0042e480((struct Unk42e480 *)object) * radius;
            FUN_007328a0((nuvec_s *)&secondary->m30,
                         (*(f32 *)((char *)(object) + (0xa8))) * radius,
                         (i32)(alpha * (*(f32 *)((char *)(object) + (0x1554))) *
                               (*(f32 *)((char *)(object) + (0x1450)))),
                         (*(u16 *)((char *)(object) + (0x159e))), 0,
                         (*(u16 *)((char *)(object) + (0x15a0))));
          }
        }
      }
    }
  }
  if (complex_shadow != 0) {
    ConfigureComplexShadow(NULL);
  }
  if (drag_bomb != 0) {
    EnableShadowMapRendering(0);
  }
  return result;
}

struct Unk429ab0Bits {
  u32 lo : 11;
  u32 b11 : 1;
  u32 mid : 17;
  u32 b29 : 1;
  u32 hi : 2;
};
extern nuvec_s v001;
extern i32 g_unk00aca580;
void FUN_005e1ed0(GameObject_s *p, nuvec_s *out_);
void FUN_005adeb0(GameObject_s *object, nuvec_s *out);
void FUN_00606d60(struct CamPosView *p, nuvec_s *out_);
void NuMtxPreRotateZ(numtx_s *m, i32 a);
void FUN_004be180(GameObject_s *object, numtx_s *m);
void FUN_006928c0(nuvec_s *out, nuvec_s *v, numtx_s *m);
i32 MatrixReflection(numtx_s *matrix, i32 axis, f32 plane, f32 override_plane,
                     numtx_s *result);

i32 DrawGameObjectsProcess(void) {
  GameObject_s *object;
  i32 index;
  nuvec_s position;
  nuvec_s scale;
  f32 drop_scale;
  numtx_s matrix;
  numtx_s orientation;
  numtx_s reflected;
  numtx_s shadow;
  nuvec_s displacement;
  f32 offset;
  i32 angle;
  object = Obj;
  for (index = 0; index < HIGHGAMEOBJECT; index++, object++) {
    object->flags1f8 |= 0x800;
    if ((object->flags1fc & 1) == 0 || (object->flags1fc & 0x1000) == 0) {
      continue;
    }
    if (object->dont_draw_frames != 0) {
      object->dont_draw_frames--;
      continue;
    }
    object->flags1310 &= ~0x20u;
    (*(Unk429ab0Bits *)&object->b130c).b29 = object->b258;
    object->b258 = 0;
    object->flags1fc &= ~0x200000u;
    if (object->b257 != 0 &&
        (object->f1544 > 0.0f || object->death_delay == 0.0f)) {
      continue;
    }
    if ((object->flags130c & 0x20) != 0 &&
        ((u8)object->character_context) != 0x23 &&
        ((u8)object->character_context) != 0x24) {
      continue;
    }
    if (((u8)object->character_context) == 0xf && object->context_phase == 1 &&
        object->context_object != NULL &&
        ((*(u8 *)((char *)((char *)object->context_object) + (0xae))) & 4) ==
            0) {
      continue;
    }
    if (((u8)object->character_context) == 0x68 && object->context_phase == 1) {
      continue;
    }
    if (((u8)object->character_context) == 0x3b) {
      continue;
    }
    if (((u8)object->character_context) == 0x39) {
      continue;
    }
    if (((u8)object->character_context) == 0x71 && (object->b9e4 & 1) != 0) {
      continue;
    }
    if (((u8)object->character_context) == 0x5b) {
      FUN_005e1ed0(object, &position);
    } else if (((u8)object->character_context) == 0x46 ||
               ((u8)object->character_context) == 0x6b ||
               ((u8)object->character_context) == 0x6c) {
      FUN_005adeb0(object, &position);
    } else if (((u8)object->character_context) == 0x62) {
      FUN_00606d60((struct CamPosView *)object, &position);
    } else {
      position = object->position;
    }
    if ((object->flags1f8 & 0x100) != 0) {
      position.y = object->bottom1524 * object->scale + position.y;
    }
    NuVecAdd(&position, &position, &object->render_offset);
    (*(Unk429ab0Bits *)&object->b1414).b11 = object->b254;
    object->b254 = 1;
    scale.x = object->scale;
    drop_scale = FUN_0042e480((struct Unk42e480 *)object);
    scale.x = drop_scale * scale.x;
    scale.y = scale.z = scale.x;
    NuMtxSetScale(&matrix, &scale);
    switch (object->b15c2) {
    case 0:
      NuMtxSetRotationYInline(&orientation.m00, 0x8000);
      if (object->pitch_angle != 0) {
        NuMtxRotateXInline(&orientation.m00, object->pitch_angle);
      }
      angle = object->movement_angle;
      if (angle != 0) {
        NuMtxRotateYInline(&orientation.m00, angle);
      }
      if (object->roll_angle != 0) {
        NuMtxRotateZInline(&orientation.m00, object->roll_angle);
      }
      NuMtxMulVU0(&matrix, &matrix, &orientation);
      NuMtxTranslate(&matrix, &position);
      break;
    case 1:
      NuMtxSetRotationYInline(&orientation.m00,
                              object->movement_angle + 0x8000);
      if (object->pitch_angle != 0) {
        NuMtxRotateXInline(&orientation.m00, object->pitch_angle);
      }
      if (object->roll_angle != 0) {
        NuMtxRotateZInline(&orientation.m00, object->roll_angle);
      }
      NuMtxMulVU0(&matrix, &matrix, &orientation);
      NuMtxTranslate(&matrix, &position);
      break;
    case 3:
      NuMtxSetRotationYInline(&orientation.m00, 0x8000);
      if (object->roll_angle != 0) {
        NuMtxRotateZInline(&orientation.m00, object->roll_angle);
      }
      if (object->pitch_angle != 0) {
        NuMtxRotateXInline(&orientation.m00, object->pitch_angle);
      }
      angle = object->movement_angle;
      if (angle != 0) {
        NuMtxRotateYInline(&orientation.m00, angle);
      }
      NuMtxMulVU0(&matrix, &matrix, &orientation);
      NuMtxTranslate(&matrix, &position);
      break;
    case 4:
      matrix = object->vehicle_orientation;
      NuMtxPreScale(&matrix, &scale);
      NuMtxPreRotateY(&matrix, 0x8000);
      NuMtxTranslate(&matrix, &position);
      break;
    case 5:
      matrix = object->vehicle_orientation;
      NuMtxPreScale(&matrix, &scale);
      NuMtxPreRotateY(&matrix, 0x8000);
      break;
    default:
      NuMtxSetRotationYInline(&orientation.m00,
                              object->movement_angle + 0x8000);
      if (object->roll_angle != 0) {
        NuMtxRotateZInline(&orientation.m00, object->roll_angle);
      }
      if (object->pitch_angle != 0) {
        NuMtxRotateXInline(&orientation.m00, object->pitch_angle);
      }
      NuMtxMulVU0(&matrix, &matrix, &orientation);
      NuMtxTranslate(&matrix, &position);
      break;
    }
    if (object->movement_lean_angle != 0) {
      NuMtxPreRotateZ(&matrix, ((i16)object->movement_lean_angle));
    }
    if (object->secondary_lean_angle != 0) {
      NuMtxPreRotateX(&matrix, object->secondary_lean_angle);
    }
    if (object->tertiary_lean_angle != 0) {
      NuMtxPreRotateY(&matrix, ((i16)object->tertiary_lean_angle));
    }
    FUN_004be180(object, &matrix);
    if (object->b15c2 != 4 && (((u8)object->character_context) == 0x23 ||
                               ((u8)object->character_context) == 0x24)) {
      offset = object->p54->model_scale * object->p54->collision_radius * 7.5;
      if (((u8)object->character_context) == 0x23) {
        offset = (1.0f - drop_scale) * offset;
      } else {
        offset = -((1.0f - drop_scale) * offset);
      }
      FUN_006928c0(&displacement, &v001, &orientation);
      NuVecScale(&displacement, &displacement, offset);
      NuVecAdd((nuvec_s *)&matrix.m30, (nuvec_s *)&matrix.m30, &displacement);
    }
    object->world = matrix;
    if (scale.x == 0.0f && scale.y == 0.0f && scale.z == 0.0f) {
      object->b254 = 0;
      continue;
    }
    if (object->i1164 == 1 || object->i1164 == 2 ||
        (((u16)object->character_id) == id_POLICECHOPPERBOSS &&
         g_unk00aca580 != 0)) {
      object->flags1fc |= 0x200000;
    }
    object->flags1f8 ^= 0x800;
    object->flags1410 &= ~0x200000u;
    object->reflection_active = 0;
    if (object->reflection_enabled != 0 && object->f1548 != 2000000.0 &&
        object->camera_distance < (f32)WORLD->current_level->reflect_range) {
      object->reflection_active = (u8)MatrixReflection(
          &matrix, object->reflection_enabled, object->f1548,
          WORLD->current_level->reflect_y, &reflected);
      (*(numtx_s *)((char *)((char *)object) + (0x138))) = reflected;
    }
    if (object->b257 == 0 && object->f21c != 2000000.0 &&
        (object->flags1f8 & 0x40) != 0 &&
        object->p54->game_character->shadow_locators == 0) {
      NuMtxCopyInline(&shadow.m00, &vumtx_identity.m00);
      NuMtxRotateYInline(&shadow.m00, object->movement_angle + 0x8000);
      if (object->shadow_roll != 0) {
        NuMtxRotateZInline(&shadow.m00, object->shadow_roll);
      }
      if (object->shadow_pitch != 0) {
        NuMtxRotateXInline(&shadow.m00, object->shadow_pitch);
      }
      shadow.m30 = object->position.x;
      object->flags1410 |= 0x200000;
      shadow.m31 = object->f21c + (f64)0.005f;
      shadow.m32 = object->position.z;
      (*(numtx_s *)((char *)((char *)object) + (0xf8))) = shadow;
    }
  }
  return 0;
}

// Player item holders (4 slots): draws each held item's object at its joint
// matrix, plus an optional reflection pass.

i32 LevelObject_GetReflection(i32 index);

i32 FUN_00426f80(GameObject_s *obj);
static void DrawWeapons(GameObject_s *o, i32 draw_reflection, f32 scale) {
  i32 ids[4] = {-1, -1, -1, -1};
  i32 main_id = -1;
  i32 refl[4] = {-1, -1, -1, -1};
  void *spec[4] = {0, 0, 0, 0};
  void *mid;
  i32 slot;
  if (g_unk00962144 != 0) {
    return;
  }
  mid = (Unk423780Mid *)PlayerItems_CurrentItem((struct Unk5f1330Obj *)o);
  if (scale <= 0.0f || (o->p54->game_character->b148 & 2)) {
    return;
  }
  for (slot = 0; slot < 4; slot++) {
    GAMECHARACTERDATA_s *p24 = o->p54->game_character;
    i32 idx = p24->weapon_locator[slot];
    i32 count;
    i32 i;
    if (idx == -1 || o->p50->points_of_interest[idx] == 0) {
      continue;
    }
    {
      i32 flag_a = 0;
      i32 flag_c = 0;
      i32 flag_b = 0;
      i32 flag_d = 0;
      if (mid == 0) {
        ids[0] = p24->weapon_model;
      }
      if (ids[0] != -1) {
        if (ids[0] == 0x5a || ids[0] == 0x5c || ids[0] == 0x5e ||
            ids[0] == 0x60) {
          if ((u8)o->b24c != 0xff &&
              Cheat_IsOn(&g_unk00936f10[CHEAT_DARKSIDE])) {
            flag_a = 1;
          } else if ((u8)o->b24c != 0xff && FUN_00426f80(o) != 0) {
            flag_d = 1;
          } else if (ids[0] == 0x5a) {
            flag_a = 1;
          } else if (ids[0] == 0x5c) {
            flag_b = 1;
          } else if (ids[0] == 0x5e) {
            flag_c = 1;
          } else {
            flag_d = 1;
          }
          FUN_00424630((char *)o, flag_a, ids, flag_b, flag_c, flag_d,
                       &main_id);
        }
      } else if ((u16)o->character_id == id_HENCHMAN) {
        ids[0] = 9;
      } else if ((u8)o->character_context == 0x56) {
        ids[0] = 0xdb;
      } else if (o->p54->b4 & 0x80) {
        ids[0] = 9;
      }
      count = 0;
      for (i = 0; i < 4; i++) {
        if (ids[i] != -1) {
          if (i != 3) {
            count++;
          }
          refl[i] = LevelObject_GetReflection(ids[i]);
        } else if (spec[i] != 0 && i != 3) {
          count++;
        }
      }
      if (count > 0) {
        numtx_s *src = &o->locator_matrices[idx];
        numtx_s mtx1;
        numtx_s mtx2;
        numtx_s mtx3;
        nuvec_s v3;
        v3.x = v3.y = v3.z = scale;
        mtx1 = *src;
        if (main_id != -1) {
          nuvec_s v2;
          mtx2 = *src;
          v2.x = scale + scale;
          v2.x = v2.x > 1.0f ? 1.0f : v2.x;
          v2.y = v2.z = v2.x;
          NuMtxPreScale(&mtx2, &v2);
        }
        NuMtxPreScale(&mtx1, &v3);
        for (i = 0; i < 4; i++) {
          if (ids[i] != -1) {
            numtx_s *m;
            if (i == 3) {
              mtx1.m30 = ((f32 *)o->pad10e4)[0] + mtx1.m30;
              mtx1.m31 = ((f32 *)o->pad10e4)[1] + mtx1.m31;
              mtx1.m32 = ((f32 *)o->pad10e4)[2] + mtx1.m32;
            }
            m = (ids[i] == main_id) ? &mtx2 : &mtx1;
            Draw3DObjectMtx(0, ids[i], m);
            if (draw_reflection != 0) {
              i32 r = refl[i];
              if (r == -1 || WORLD->lev_objs[r].active == 0) {
                r = ids[i];
              }
              if (MatrixReflection(m, o->reflection_enabled, o->f1548,
                                   WORLD->current_level->reflect_y,
                                   &mtx3) != 0) {
                NuRndrStartReflectionRender(0);
                Draw3DObjectMtx(0, r, &mtx3);
                NuRndrEndReflectionRender();
              }
            }
          } else if (spec[i] != 0) {
            if (i == 3) {
              mtx1.m30 = ((f32 *)o->pad10e4)[0] + mtx1.m30;
              mtx1.m31 = ((f32 *)o->pad10e4)[1] + mtx1.m31;
              mtx1.m32 = ((f32 *)o->pad10e4)[2] + mtx1.m32;
            }
            NuSpecialDrawAt((nuhspecial_s *)spec[i], &mtx1);
          }
        }
      }
    }
  }
}

i32 MatrixReflection(numtx_s *matrix, i32 axis, f32 plane, f32 override_plane,
                     numtx_s *result);

static void FUN_0042a990(i32 locator, numtx_s *override_matrix,
                         GameObject_s *obj, i32 ci, numtx_s *joints, i32 a4,
                         i32 reflect, i32 a6, i32 a7) {
  i16 model_index;
  CHARACTERMODEL_s *model;
  numtx_s matrix;
  numtx_s reflected;
  numtx_s *reflection;
  if (override_matrix == 0 &&
      (locator == -1 || obj->p50->points_of_interest[locator] == 0)) {
    return;
  }
  model_index = apicharsys->playermodelids[ci];
  if (model_index == -1) {
    return;
  }
  model = &apicharsys->models[model_index];
  if (override_matrix != 0) {
    matrix = *override_matrix;
  } else {
    matrix = joints[locator];
  }
  if (reflect != 0 && obj->reflection_active != 0 && obj->f1548 != 2000000.0 &&
      MatrixReflection(&matrix, obj->reflection_enabled, obj->f1548,
                       WORLD->current_level->reflect_y, &reflected) != 0) {
    reflection = &reflected;
  } else {
    reflection = 0;
  }
  GameDrawCharacterModel((char *)(char *)model, (void *)a6, &matrix, 0,
                         reflection, (numtx_s *)a4, 0, a7, 0);
}

void FUN_0042aaf0(GameObject_s *obj, i32 a2, i32 locator, numtx_s *a4, i32 a5,
                  numtx_s *mtx, i32 a7, i32 a8) {
  FUN_0042a990(locator, mtx, obj, a2, a4, a5, a7, a8, -1);
}

struct Unk42ab30Packet {
  u32 w[0x12];
};
struct MINIANIMPACKET_s;
struct ANIMPACKET_s;
struct Unk59b640Info;
void AnimPacket_MiniToFull(MINIANIMPACKET_s *mini_packet, ANIMPACKET_s *packet);

i32 Unk59b640(Unk59b640Info *info, i32 a, i32 b);

void FUN_0042ab30(GameObject_s *obj, numtx_s *joints, i32 a3) {
  Unk42ab30Packet packet;
  numtx_s *override_matrix = 0;
  i32 a4 = 0;
  i32 locator = obj->p54->game_character->extra_character_locator;
  i32 ci;
  WorldInfo_CurrentlyActive();
  SUIT_s *held = obj->p1144;
  if (held != 0 && (held->b14 & 2)) {
    if (obj->p1158 != 0 && ((u8)obj->character_context) == 0x3b)
      return;
    ci = id_GLIDEPACK;
    AnimPacket_MiniToFull((MINIANIMPACKET_s *)obj->mini_anim_packet,
                          (ANIMPACKET_s *)&packet);
    a4 = (*(i32 *)&obj->p134c);
  } else if (((u16)obj->character_id) == (u16)id_PENGUIN) {
    ci = id_UMBRELLA;
    AnimPacket_MiniToFull((MINIANIMPACKET_s *)obj->mini_anim_packet,
                          (ANIMPACKET_s *)&packet);
  } else if ((obj->p54->game_character->flags148 & 0x200) &&
             !(obj->flags1418 & 0x400000) &&
             Unk59b640((Unk59b640Info *)&obj->anim_time, obj->character_id,
                       id_WHIP)) {
    ci = id_WHIP;
    packet = (*(Unk42ab30Packet *)&obj->anim_time);
    if (locator == -1 || obj->p50->points_of_interest[locator] == 0)
      override_matrix = &obj->world;
  } else {
    return;
  }
  if (ci == -1)
    return;
  i32 anim = CurrentAnim((ANIMPACKET_s *)&obj->anim_time);
  if (anim == -1)
    return;
  if (((u32 **)obj->p50->animation_configs)[anim] != 0 &&
      (((u32 **)obj->p50->animation_configs)[anim][1] & 0x2000000))
    return;
  FUN_0042a990(locator, override_matrix, obj, ci, joints, a4,
               obj->reflection_active, (i32)&packet, -1);
}

void FUN_00610df0(struct Obj00610df0 *obj, f32 *matrices);
void FUN_0042ab30(GameObject_s *obj, numtx_s *joints, i32 a3);
u32 FUN_004269a0(u32 bits, GameObject_s *obj);
void CharMiniKit_Draw(i32 id, NUMTX *matrix, i32 reflection_axis,
                      f32 reflection_plane, f32 reflection_height);
void CharScene_Draw(struct CSWORLD_s *world, i32 id, struct numtx_s *mtx,
                    struct numtx_s *reflection_mtx);
i16 Detonators_GetBombLight(i16 bomb);
void GizDrawBuildItPiece(GameObject_s *object, i32 draw_reflection);
i32 Unk_SelectIndex_0040e190(GameObject_s *obj);
void SelectModeValues(i32 mode, i16 *a, i16 *b);
void FUN_005aa370(i32 a, i32 b);
void FUN_006071b0(struct WhipDrawObj *o);
void FUN_006458d0(GameObject_s *obj);
void Unk_004fecd0(GameObject_s *obj);
void Transform_DrawTarget(i32 type, i32 flag, nuvec_s *pos, f32 a, f32 b);
void Transform_DrawBeam(struct DrawBeamObj *obj, nuvec_s *target);
void FUN_00425ed0(i32 slot, CHARACTERMODEL_s *model, ANIMPACKET_s *packet,
                  i32 anim, u16 angle, nuvec_s *pos, u32 layers,
                  GameObject_s *obj, nuhspecial_s *special, f32 extra_scale);
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
void DrawHose(GameObject_s *object);
extern "C" void MatrixText(void *font, unsigned char *text, f32 x, f32 y, f32 z,
                           f32 x_scale, f32 y_scale, u32 alignment, u32 colour,
                           numtx_s *matrix, i32 camera_relative);
float SeekLinearF(float current, float target, float step);
struct NURAND_s;
float NuFloatRand(struct NURAND *rand);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
struct GAMEMESSAGE_s *AddGameMessage(char *text, nuvec_s *position, float scale,
                                     nuvec_s *target_position,
                                     float target_scale, unsigned char red,
                                     unsigned char green, unsigned char blue,
                                     u32 flags, float duration);
void FUN_00430970(GameObject_s *obj);
u32 GetUnk4b5eb0Flag(GAMECHARACTERDATA_s *p_);
i32 AvailableToPlayer(u32 character_flags, u32 ability_flags, u32 flags1144,
                      i32 weapon, i32 (*fn)(GAMECHARACTERDATA_s *),
                      i32 require_all);
struct Unk5b1ec0Obj;
void DrawText_WOBBLE(Unk5b1ec0Obj *obj, char *text, i32 colour, u8 flag,
                     f32 scale, f32 dz);
void DrawForceGlowSprite(nuvec_s *position, f32 radius, i32 model, f32 alpha,
                         void *object);
void EnableShadowMapRendering(i32 enable);
void ResetShadowMapRendering(void);

extern RemoteNumberText_unk g_unk00935750[3];
extern i16 g_unk00961974;
extern i32 BonusArea;
extern f32 AreaPickupScale;
extern i32 dco_locatorposonly;
extern u16 dco_prerotatez;
extern i32 dco_normalize;
extern f32 BoltShootParameter;
extern f32 ForceGlowTime;
extern f32 g_unk00a96078;
extern u32 g_unk0095f730;
extern u32 g_unk0095f72c;
struct vufnt_s;
extern vufnt_s *InteractiveDisplayQFont3DZ;
extern NURAND_s GAMERAND;

static __forceinline i32 RemoteNumberText_Find(char *obj) {
  for (i32 i = 0; i < 3; i++) {
    if (g_unk00935750[i].character != 0 &&
        *(i16 *)(obj + 0x15b0) == *g_unk00935750[i].character) {
      return i;
    }
  }
  return -1;
}

static void FUN_0042ad10(void *object) {
  GameObject_s *obj = (GameObject_s *)object;
  f32 fraction;
  nuvec_s offset;
  nuvec_s carried_pos;
  nuvec_s scale;
  nuvec_s ice_scale;
  numtx_s matrix;
  numtx_s matrix2;
  numtx_s reflected;
  Unk42ab30Packet packet;
  char text[8];
  if (g_unk0093691c == 0) {
    return;
  }
  GameObject_s *carried = obj->p1158;
  if (carried != 0 && ((u8)obj->character_context) != 0x3b &&
      (obj->flags1418 & 0x800) == 0 && ((u8)obj->character_context) != 0x6a &&
      (obj->p54->game_character->flags148 & 0x80000) == 0) {
    carried->reflection_active = obj->reflection_active;
    carried->reflection_enabled = obj->reflection_enabled;
    carried->f1548 = obj->f1548;
    i32 locator = obj->p54->game_character->ride_locator;
    if (locator != -1 && obj->p50->points_of_interest[locator] != 0) {
      matrix = obj->locator_matrices[locator];
    } else {
      carried_pos.y = obj->height;
      carried_pos.x = 0.0f;
      NuVecMtxRotate(&carried_pos, &carried_pos, &obj->world);
      NuVecAdd(&carried_pos, &carried_pos, &obj->collision_position);
      matrix = obj->world;
      *(nuvec_s *)&matrix.m30 = carried_pos;
    }
    numtx_s *reflection;
    if (carried->reflection_enabled != 0 && carried->f1548 != 2000000.0 &&
        obj->camera_distance < (f32)WORLD->current_level->reflect_range &&
        MatrixReflection(&matrix, carried->reflection_enabled, carried->f1548,
                         WORLD->current_level->reflect_y, &reflected) != 0) {
      reflection = &reflected;
    } else {
      reflection = 0;
    }
    u32 layers = carried->p54->game_character->layer_mask_medium;
    layers = FUN_004269a0(layers, carried);
    if (GameDrawCharacterModel(((char *)carried->p50), &carried->anim_packet,
                               &matrix, 0, reflection,
                               &carried->locator_matrices[0], (char *)carried,
                               layers, 0) != 0) {
      if (carried->hat != 0) {
        i32 locator = carried->p54->game_character->hat_locator;
        if (locator == -1) {
          locator = carried->p54->game_character->helmet_locator;
        }
        DrawObjectOnCharacter(
            WORLD, carried, -1,
            (nuhspecial_s *)carried->hat->game_character->icon_special, locator,
            -1, &carried->locator_matrices[0], carried->reflection_active,
            carried->u1584, 0, 0, 1.0f, 1.0f, 0, 0);
      }
      if (Cheat_IsOn(&g_unk00936f10[CHEAT_DISGUISES])) {
        i32 locator;
        if ((id_WEIRDO1 >= 0 && carried->character_id == id_WEIRDO1) ||
            (id_WEIRDO2 >= 0 && carried->character_id == id_WEIRDO2)) {
          locator = 2;
        } else {
          locator = carried->p54->game_character->head_locator;
        }
        DrawObjectOnCharacter(
            WORLD, carried, 0xce, 0, locator, -1, &carried->locator_matrices[0],
            carried->reflection_active, layers, 0, 0, 1.0f, 1.0f, 0, 0);
      }

      ((void (*)(void *, void *))FUN_0042ab30)((char *)carried,
                                               (char *)carried + 0xb98);
      if (carried->character_id == id_WEIRDO1 ||
          carried->character_id == id_WEIRDO2) {
        FUN_00610df0((struct Obj00610df0 *)carried,
                     &carried->locator_matrices[0].m00);
      }
      FUN_00424720((char *)carried);
    }
  } else if ((obj->b1310 & 4) != 0) {
    GameObject_s *rider = obj->force_target;
    if (rider != 0) {
      i32 locator = obj->p54->game_character->weapon_locator[0];
      if (locator != -1 && obj->p50->points_of_interest[locator] != 0) {
        matrix = obj->locator_matrices[locator];
      } else {
        *(i32 *)&offset.x = -0x4000;
        *(i32 *)&offset.y = obj->movement_angle;
        FUN_006921e0(&matrix, (i32 *)&offset.x);
        f32 yaw_sin = NuSinApprox(obj->movement_angle);
        matrix.m30 = yaw_sin * obj->radius * 1.75f + obj->position.x;
        matrix.m31 = (obj->collision_max.y - obj->collision_min.y) * 0.6f +
                     obj->collision_min.y;
        matrix.m32 = NuCosApprox(obj->movement_angle) * obj->radius * 1.75f +
                     obj->position.z;
      }
      GameDrawCharacterModel(((char *)rider->p50), &rider->anim_packet, &matrix,
                             0, 0, 0, 0,
                             rider->p54->game_character->layer_mask_medium, 0);
    }
  }
  if ((obj->p54->game_character->flags144 & 0x800) != 0) {
    if (BonusArea != 0 && VehicleArea != 0) {
      CharMiniKit_Draw(obj->character_id, &obj->world, obj->reflection_enabled,
                       obj->f1548, WORLD->current_level->reflect_y);
    }
  } else if ((obj->p54->game_character->flags144 & 0x400) != 0) {
    i32 locator = obj->p54->game_character->thingy_locator;
    matrix = (locator != -1 && obj->p50->points_of_interest[locator] != 0) &&
                     obj->b254 != 0
                 ? obj->locator_matrices[locator]
                 : obj->world;
    reflected = (*(numtx_s *)((char *)((char *)obj) + (0x138)));
    CharScene_Draw((struct CSWORLD_s *)WORLD, obj->character_id, &matrix,
                   obj->reflection_active != 0 ? &reflected : 0);
  }
  if (obj->weapon_scale > 0.0f) {
    DrawWeapons(obj, obj->reflection_active, obj->weapon_scale);
  } else {
    DrawWeapons(obj, obj->reflection_active, 0.0f);
  }
  if (g_unk00962144 == 0) {
    fraction = WORLD->area != 0
                   ? (*(f32 *)((char *)((char *)WORLD->area) + (0xb8)))
                   : AreaPickupScale;
    fraction += fraction;
    for (i32 i = 0; i < 4; i++) {
      if (obj->hit_cooldown[i] > 0.0f) {
        i32 locator = obj->p54->game_character->weapon_shoot_locator[i];
        if (locator == -1 || obj->p50->points_of_interest[locator] == 0) {
          locator = obj->p54->game_character->weapon_locator[i];
        }
        dco_locatorposonly = 1;
        i32 id = VehicleArea != 0 &&
                         (obj->p54->game_character->flags14c & 0x400000) != 0
                     ? 0x24
                     : 0x23;
        DrawObjectOnCharacter(
            WORLD, obj, id, 0, locator, -1, &obj->locator_matrices[0],
            obj->reflection_active, obj->u1584, 0, 0, 1.0f,
            NuSinApprox(0x4000 - (i32)((1.0f - obj->hit_cooldown[i] /
                                                   BoltShootParameter) *
                                       -16384.0f)) *
                fraction,
            0, 0);
      }
    }
  }
  if ((obj->flags130c & 0x40000) != 0) {
    i16 light =
        Detonators_GetBombLight(obj->p54->game_character->detonator_type);
    if (light != -1) {
      nuhspecial_s *special = &WORLD->lev_objs[light].special;
      if (WORLD->lev_objs[light].active != 0 &&
          (obj->p1144 == 0 || (obj->p1144->b14 & 4) != 0) && special != 0 &&
          NuSpecialExistsFn(special) != 0) {
        NuMtxSetIdentity(&matrix);
        if (obj->communicate_blend > 0.0f) {
          DrawObjectOnCharacter(
              WORLD, obj, -1, special, 10, -1, &obj->locator_matrices[0],
              obj->reflection_active, obj->u1584, &matrix, 0, 1.0f, 1.0f, 0, 0);
        }
        DrawObjectOnCharacter(WORLD, obj, -1, special, 11, -1,
                              &obj->locator_matrices[0], obj->reflection_active,
                              obj->u1584, &matrix, 0, 1.0f, 1.0f, 0, 0);
      }
    }
    obj->flags130c &= ~0x40000;
  }
  FUN_00424720((char *)obj);
  if (obj->f11cc > 0.0f || obj->f11d0 > 0.0f) {
    ResetShadowMapRendering();
    FUN_00424a20(obj, obj->reflection_active);
    EnableShadowMapRendering(0);
  }
  if (obj->communicate_blend > 0.0f) {
    FUN_00424e90(obj, obj->reflection_active);
  }
  if (((u8)obj->character_context) == 0x22) {
    if (WORLD->area != 0 && (WORLD->area->flags & 0x40) != 0) {
      nuvec_s pos;
      pos.x = obj->collision_position.x;
      pos.y = obj->scale * obj->bottom1524 + obj->position.y +
              obj->scale * ((obj->top1528 - obj->bottom1524) * 0.5f);
      pos.z = obj->collision_position.z;
      fraction = obj->radius > obj->height ? obj->radius : obj->height;
      fraction *= 1.75f;
      f32 alpha;
      if (obj->f988 < 0.2f) {
        alpha = obj->f988 / 0.2f;
      } else if (obj->context_timer < 0.2f) {
        alpha = obj->context_timer / 0.2f;
      } else {
        alpha = 1.0f;
      }
      DrawForceGlowSprite(&pos, fraction, 0xc2, alpha, obj);
    }
  } else if (obj->glow_alpha > 0.0f && obj->glow_radius > 0.0f &&
             WORLD->lev_objs[obj->glow_model].active != 0 &&
             (obj->p54->game_character->flags13c & 0x400) == 0) {
    DrawForceGlowSprite(&obj->glow_position, obj->glow_radius, obj->glow_model,
                        obj->glow_alpha / ForceGlowTime, obj);
  }
  if (Cheat_IsOn(&g_unk00936f10[CHEAT_DISGUISES])) {
    i32 locator;
    if ((id_WEIRDO1 >= 0 && obj->character_id == id_WEIRDO1) ||
        (id_WEIRDO2 >= 0 && obj->character_id == id_WEIRDO2)) {
      locator = 2;
    } else {
      locator = obj->p54->game_character->head_locator;
    }
    DrawObjectOnCharacter(WORLD, obj, 0xce, 0, locator, -1,
                          &obj->locator_matrices[0], obj->reflection_active,
                          obj->u1584, 0, 0, 1.0f, 1.0f, 0, 0);
  }

  if (obj->hat != 0) {
    if (((u8)obj->character_context) == 0x61 && obj->b9d8 == 0) {
      NuMtxSetRotateXYZVU0(&matrix2, (NUANGVEC *)g_unk00936920);
      DrawObjectOnCharacter(
          WORLD, obj, -1,
          (nuhspecial_s *)obj->hat->game_character->icon_special,
          obj->p54->game_character->hand_locators[0], -1,
          &obj->locator_matrices[0], obj->reflection_active, obj->u1584,
          &matrix2, &g_unk0093692c, 1.0f, 1.0f, 0, 0);

    } else {
      i32 locator = obj->p54->game_character->hat_locator;
      if (locator == -1) {
        locator = obj->p54->game_character->helmet_locator;
      }
      DrawObjectOnCharacter(
          WORLD, obj, -1,
          (nuhspecial_s *)obj->hat->game_character->icon_special, locator, -1,
          &obj->locator_matrices[0], obj->reflection_active, obj->u1584, 0, 0,
          1.0f, 1.0f, 0, 0);
    }
  }
  if (obj->b254 != 0 && obj->p54->game_character->thrust_locators != 0 &&
      obj->thrust_effect_scale > 0.0f) {
    FUN_00424bf0(obj, obj->reflection_active);
  }
  if (((u8)obj->character_context) == 0x2d) {
    GizDrawBuildItPiece(obj, obj->reflection_active);
  }
  if (((u8)obj->character_context) == 0x48 &&
      ((i32 *)obj->p50->animations)[obj->context_animation] != 0 &&
      obj->context_phase == 0 && (obj->b1310 & 0x20) != 0) {
    CHARACTERMODEL_s *model = 0;
    if (obj->character_id == id_ROBIN ||
        ((u16)obj->character_id) == id_NIGHTWING) {
      model = obj->p50;
    } else if (((u16)obj->character_id) == (u16)id_PENGUIN) {
      model = APICharacterLoaded(id_PENGUIN_BOMB);
    }
    if (model != 0) {
      if (AnimFrameFraction_00425560(obj, obj->context_animation, &fraction) !=
          0) {
        nuvec_s pos;
        i32 locator = obj->p54->game_character->place_locator;
        if (locator != -1 && obj->p50->points_of_interest[locator] != 0) {
          pos = (*(nuvec_s *)&obj->locator_matrices[locator].m30);
        } else {
          i32 left = obj->p54->game_character->hand_locators[0];
          if (!(left != -1 && obj->p50->points_of_interest[left] != 0)) {
            goto drawn;
          }
          i32 right = obj->p54->game_character->hand_locators[1];
          if (!(right != -1 && obj->p50->points_of_interest[right] != 0)) {
            goto drawn;
          }
          NuVecAdd(&pos, (nuvec_s *)&obj->locator_matrices[left].m30,
                   (nuvec_s *)&obj->locator_matrices[right].m30);
          NuVecScale(&pos, &pos, 0.5f);
        }
        scale.x = scale.y = scale.z = fraction;
        NuMtxSetScale(&matrix, &scale);
        NuMtxRotateY(&matrix, obj->movement_angle + 0x8000);
        NuMtxTranslate(&matrix, &pos);
        ResetAnimPacket((ANIMPACKET_s *)&packet, 1);
        GameDrawCharacterModel((char *)(char *)model, &packet, &matrix, 0, 0, 0,
                               0, GCDataList[model->model_id].layer_mask, 0);
      }
    } else {
      FUN_004251d0(obj->p54->game_character->place_locator, obj, 0xd3, 0xd4,
                   obj->reflection_active, 0);
    }
  } else if (((u8)obj->character_context) == 0x49 &&
             ((i32 *)obj->p50->animations)[obj->context_animation] != 0 &&
             obj->context_phase != 0) {
    FUN_004256d0(obj->p54->game_character->place_locator, obj, 0xd3, 0xd4,
                 obj->reflection_active, 0);
  }
drawn:
  if (((*(u8 *)((char *)((char *)obj) + (0x130f))) & 1) != 0) {
    i32 locator = Unk_SelectIndex_0040e190(obj);
    fraction = 1.0f;
    i16 first;
    i16 second;
    if (AnimFrameFraction_00425af0(obj, 0x98, &fraction) == 0 &&
        AnimFrameFraction_00425af0(obj, 0x15e, &fraction) == 0) {
      AnimFrameFraction_00425af0(obj, 0x163, &fraction);
    }
    SelectModeValues(obj->character_id, &first, &second);
    dco_prerotatez = 0x4000;
    dco_normalize = 1;
    DrawObjectOnCharacter(WORLD, obj, first, 0, locator, -1,
                          &obj->locator_matrices[0], obj->reflection_active,
                          obj->u1584, 0, 0, 1.0f, fraction, 0, 0);

    dco_prerotatez = 0x4000;
    dco_normalize = 1;
    DrawObjectOnCharacter(
        WORLD, obj, second, 0, locator, -1, &obj->locator_matrices[0],
        obj->reflection_active, obj->u1584, 0, 0,
        NuSinApprox((i32)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) *
                          2.0f * 65536.0f)) *
                0.15f +
            0.85f,
        fraction, 0, 0);
  }
  if ((((u8)obj->character_context) == 0x46 ||
       ((u8)obj->character_context) == 0x6b ||
       ((u8)obj->character_context) == 0x6c) &&
      ((*(u8 *)((char *)((char *)obj->context_object) + (0x1e))) & 4) == 0) {
    FUN_005aa370((i32)(char *)obj, 0);
    if (g_unk00961974 != -1 && obj->context_animation == g_unk00961974) {
      FUN_004251d0(obj->p54->game_character->grapple_gun_locator, obj, 0xdc, -1,
                   obj->reflection_active, 1);
    } else {
      dco_normalize = 1;
      DrawObjectOnCharacter(WORLD, obj, 0xdc, 0,
                            obj->p54->game_character->grapple_gun_locator, -1,
                            &obj->locator_matrices[0], obj->reflection_active,
                            obj->u1584, 0, 0, 1.0f, 1.0f, 0, 0);
    }
  }
  if ((obj->flags130c & 0x2000000) != 0 ||
      ((u8)obj->character_context) == 0x58) {
    FUN_006458d0(obj);
  } else if (((u8)obj->character_context) == 0x62) {
    FUN_006071b0((struct WhipDrawObj *)obj);
  }
  ((void (*)(void *, void *))FUN_0042ab30)((char *)obj, (char *)obj + 0xb98);
  if (((u8)obj->character_context) == 0x5d) {
    FUN_00425c60(obj, obj->reflection_active);
  }
  if (obj->torpedo != 0 && obj->torpedo->count > 0) {
    Unk_004fecd0(obj);
  }
  if (obj->p54->game_character->hover_fall_mode == 0) {
    FUN_00610df0((struct Obj00610df0 *)obj, 0);
  }
  if ((obj->p54->game_character->flags13c & 0x1000000) != 0 &&
      obj->glow_alpha > 0.0f && obj->glow_radius > 0.0f &&
      ((u8)obj->character_context) == 0x56) {
    nuvec_s *target = 0;
    if (obj->context_phase == 4) {
      target = (nuvec_s *)(((char *)obj->context_object) + 0x58);
    } else if (obj->context_phase == 5) {
      target = (nuvec_s *)(((char *)obj->context_object) + 0x10);
    }
    if (target != 0) {
      Transform_DrawTarget(
          obj->p54->game_character->transformatron_type, 1, target,
          (obj->glow_alpha * 0.20000005f + 1.4f) * obj->glow_radius,
          obj->glow_alpha * 0.6f + 0.4f);
    }
    // Exact, but this spelling is a guess: the one-pass loop shifts the
    // compiler's numbering of the globals, so that the two button masks are
    // or'ed before the pad is read. Nine more globals above do the same.
    for (i32 i = 0; i < 1; i++) {
      u32 pressed;
      if ((obj->p54->game_character->flags13c & 0x800) != 0) {
        pressed = (g_unk0095f72c | g_unk0095f730) & obj->p112c->buttons_held;
      } else {
        pressed = obj->p112c->buttons_held & g_unk0095f730;
      }
      if (pressed != 0) {
        if (obj->context_phase == 4) {
          Transform_DrawBeam((struct DrawBeamObj *)obj,
                             (nuvec_s *)(((char *)obj->context_object) + 0x40));
        } else if (obj->context_phase == 5) {
          Transform_DrawBeam((struct DrawBeamObj *)obj,
                             (nuvec_s *)(((char *)obj->context_object) + 0x28));
        }
      }
    }
  }
  if (obj->character_id == id_TWOFACE) {
    FUN_00425ed0(obj->character_id, obj->p50, (ANIMPACKET_s *)&obj->anim_time,
                 obj->idle_anim, obj->movement_angle,
                 (nuvec_s *)&obj->locator_matrices[0].m30, obj->u1584, obj, 0,
                 0.0f);
  }
  if (obj->character_id == id_JOKER) {
    f32 *frame = AnimPlaying((ANIMPACKET_s *)&obj->anim_time, 0xd2, 0, 0);
    if (frame != 0) {
      f32 start = AnimListFrame(obj->p50, 0xd2, 0);
      if (start >= 1.0f) {
        f32 end = AnimListFrame(obj->p50, 0xd2, 1);
        if (end >= start && *frame > start && *frame < end) {
          f32 t = (*frame - start) / (end - start);
          if (t < 0.1f) {
            scale.x = t / 0.1f;
          } else if (t < 0.9f) {
            scale.x = 1.0f;
          } else {
            scale.x = 1.0f - (t - 0.9f) / 0.1f;
          }
          scale.y = scale.z = scale.x;
          matrix = obj->locator_matrices[0];
          NuMtxPreScale(&matrix, &scale);
          DrawObjectOnCharacter(WORLD, obj, 11, 0, 0, -1, &matrix,
                                obj->reflection_active, obj->u1584, 0, 0, 1.0f,
                                1.0f, 0, 0);
        }
      }
    }
  }
  if (obj->p1144 == 0 || (obj->p1144->b14 & 0x80) != 0) {
    DrawHose(obj);
    if (obj->p1144 != 0 && (obj->p1144->b14 & 0x80) != 0 &&
        (obj->b1310 & 0x20) != 0) {
      if (obj->s15ac < 10) {
        NuSPrintf(text, "0%i", obj->s15ac);
      } else {
        NuSPrintf(text, "%i", obj->s15ac);
      }
      i32 locator = obj->p54->game_character->attracto_count_locator;
      if (locator != -1 && obj->p50->points_of_interest[locator] != 0) {
        i32 index = RemoteNumberText_Find((char *)obj);
        if (index == -1) {
          index = 0;
        }
        f32 scale = g_unk00935750[index].scale;
        if (((u8)obj->character_context) == 0x52) {
          scale += obj->f988 / 0.2f * g_unk00935750[index].scale_add;
        }
        matrix2 = obj->locator_matrices[locator];
        NuMtxPreRotateY(&matrix2, 0x8000);
        MatrixText(
            InteractiveDisplayQFont3DZ, (unsigned char *)text, 0.0f,
            g_unk00935750[index].y, g_unk00935750[index].z, scale, scale, 0,
            ((u8)((g_unk00a96078 * 0.2f + 0.6f) * 128.0f) << 24) | 0xffffff,
            &matrix2, 0);
      }
    }
  }
  if (g_unk00960578 != -1 && (obj->character_context == g_unk00960578 ||
                              (obj->flags1418 & 0x4000) != 0)) {
    if (WORLD->lev_objs[68].active != 0) {
      matrix2 = obj->world;
      if (obj->f988 > 9.25f) {
        if (VehicleArea == 0) {
          f32 t = (10.0f - obj->f988) / 0.75f;
          obj->ice_scale = SeekLinearF(
              obj->ice_scale, t,
              1.0f -
                  (NuSinApprox(0x4000 - (i32)(t * -32768.0f)) + 1.0f) * 0.5f);
          ice_scale.x = ice_scale.y = ice_scale.z = obj->ice_scale;
        } else {
          f64 t = (10.0f - obj->f988) / 0.75f;
          f64 k =
              1.0f - (NuSinApprox(0x4000 - (i32)(t * -32768.0f)) + 1.0f) * 0.5f;
          ice_scale.x = ice_scale.z = 3.5f * k;
          ice_scale.y = k * 1.5f;
        }
        NuMtxPreScale(&matrix2, &ice_scale);
      } else if (VehicleArea != 0) {
        ice_scale.x = ice_scale.z = 3.5f;
        ice_scale.y = 1.5f;
        NuMtxPreScale(&matrix2, &ice_scale);
      }
      if (obj->f988 < 2.0f) {
        offset.x = (1.0f - obj->f988 * 0.5f) *
                   (0.025f - NuFloatRand((struct NURAND *)&GAMERAND) * 0.05f);
        offset.y = 0.0f;
        offset.z = 0.0f;
        NuVecRotateY(&offset, &offset, obj->movement_angle);
      } else {
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = 0.0f;
      }
      NuMtxTranslate(&matrix2, &offset);
      NuSpecialDrawAt(&WORLD->lev_objs[68].special, &matrix2);
      GameAudio_PlaySfx(0xb8, &obj->collision_position, 0, 0);
    } else {
      AddGameMessage("!!!FROZEN!!!", &obj->collision_position, 1.0f, 0, 0.0f,
                     0xff, 0xff, 0xff, 0x87, 0.0f);
    }
  }
  if (((u8)obj->character_context) == 0x7b) {
    FUN_00430970(obj);
  }
  if ((obj->flags1418 & 0x2000) != 0 && obj->b257 == 0 &&
      ((u8)obj->character_context) != 0x2b &&
      ((u8)obj->character_context) != 0x5f &&
      AvailableToPlayer(0, 0, 0, -1,
                        ((i32 (*)(GAMECHARACTERDATA_s *))GetUnk4b5eb0Flag),
                        0) != 0) {
    i32 colour = (i32)((g_unk00a96078 * 0.2f + 0.8f) * 128.0f) << 24;
    DrawText_WOBBLE((Unk5b1ec0Obj *)obj, "?", colour | 0xdc00c8, 4, 2.0f,
                    -0.085f);
  }
}

typedef void (*PostAnimateFn)(char *);
struct Unk42cbd0Locators {
  u32 unknown_0 : 5;
  u32 locators_updated : 1;
};

extern i32 drawcharactermodel_locatorsupdated;
extern i32 Paused;
extern f32 ForceGlowTime;
void EnableShadowMapRendering(i32 enable);
void ResetShadowMapRendering(void);
i32 SetUnk0095e230(i32 value);
void FUN_00641da0(struct SnakeObject_s *object);
static void FUN_0042ad10(void *object);

extern "C" void DrawGameObjectsDraw(i32 pass) {
  GameObject_s *object;
  i32 index;
  u8 drawn;
  CHARACTERMODEL_s *model;
  PostAnimateFn post_animate;
  EnableShadowMapRendering(0);
  SetUnk0095e230(0);
  object = Obj;
  for (index = 0; index < HIGHGAMEOBJECT; index++, object++) {
    if ((object->flags1f8 & 0x800) != 0) {
      if (object->p1158 != 0 && ((u8)object->character_context) == 0x3b) {
        object->b254 = object->p1158->b254;
      }
      continue;
    }
    model = object->p50;
    drawn = GameDrawCharacterModel(
        (char *)(void *)model, &object->anim_packet, &object->world,
        (numtx_s *)((object->flags1410 & 0x200000) != 0 ? (char *)object + 0xf8
                                                        : 0),
        (numtx_s *)(object->reflection_active != 0 ? (char *)object + 0x138
                                                   : 0),
        &object->locator_matrices[0], (char *)object, object->u1584, 0);
    object->b254 = drawn;
    ((Unk42cbd0Locators *)&object->b1310)->locators_updated =
        drawcharactermodel_locatorsupdated;
    if (drawn != 0) {
      FUN_0042ad10((GameObject_s *)object);
    } else if (((object->flags130c & 0x400) != 0 ||
                ((u8)object->character_context) == 8) &&
               object->glow_alpha > 0.0f && object->glow_radius > 0.0f &&
               WORLD->lev_objs[object->glow_model].active != 0 &&
               (object->p54->game_character->flags13c & 0x400) == 0) {
      DrawForceGlowSprite(&object->glow_position, object->glow_radius,
                          object->glow_model,
                          object->glow_alpha / ForceGlowTime, object);
    }
    if (object->u15f0 != 0) {
      FUN_00641da0((struct SnakeObject_s *)object);
    }
    object->b258 = 1;
    if (object->b254 != 0) {
      object->flags1410 |= 0x400000;
    }
    if (Paused == 0 &&
        (post_animate = ((PostAnimateFn)object->p54->post_animate_fn)) != 0) {
      post_animate((char *)object);
    }
  }
  ResetShadowMapRendering();
  SetUnk0095e230(1);
}
extern i32 VehicleArea;
void NuCameraSet(i32 a);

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
#define WORLD ((Unk0042World *)WORLD)
extern void *g_unk009ca890;
struct AISCRIPTPROCESS_s;
i32 AIScriptSetBaseScriptStateByName(AISCRIPTPROCESS_s *process, char *name);
void AISysGetCharacterPathPos(AISYS_s *system, GameObject_s *obj,
                              struct AIPACKET_s *packet, i32 checks,
                              i32 ground);
i32 SetObjOnSurface(GameObject_s *o, i32 mode);
struct LgoObj;
void LightGameObject(LgoObj *object, void *set);

void *ActivateCharacter(char *name, void *pos, i32 has_angle, i32 angle) {
  if (Mission_Active((MISSIONSYS_s *)0) != 0) {
    return 0;
  }
  GameObject_s *object;
  if (name != 0 && (object = GetNamedGameObject(WORLD->ai_sys, name)) != 0 &&
      (object->flags1fc & 0x1000) == 0 &&
      (FreePlay == 0 || (object->flags1f8 & 0x400) != 0)) {
    if (object->b3c8 == 0xff) {
      object->flags1fc |= 0x1000;
      AIScriptSetBaseScriptStateByName((AISCRIPTPROCESS_s *)&object->u290,
                                       "Base");
    } else {
      ResetAICreature(object, WORLD->ai_sys);
      if (WORLD->level == g_unk009ca890 &&
          (u16)object->character_id == id_STOMPYROBOT) {
        object->character_context = -1;
        ResetAnimPacket((ANIMPACKET_s *)&object->anim_time, 1);
      }
    }
    if (has_angle != 0) {
      object->movement_facing_angle = object->facing_angle =
          object->movement_angle = angle;
    }
    if (pos != 0) {
      object->position = *(nuvec_s *)pos;
      AISysGetCharacterPathPos(WORLD->ai_sys, object,
                               (struct AIPACKET_s *)&object->u290, 0xff, 1);
      object->collision_position = object->position;
      object->v98 = object->position;
      plr_lastpos = object->collision_position;
      object->start_position = object->collision_position;
      object->respawn_position = object->position;
      object->last_safe_position = object->position;
      object->saved_position = object->position;
      object->reset_velocity = v000;
      object->velocity = object->reset_velocity;
      InitSurfaceInfo(object);
      SetObjOnSurface(object, 0);
    }
    LightGameObject((LgoObj *)object, WORLD->rtl_set);
    return object;
  }
  return 0;
}

GameObject_s *AddGameObject();
int InitCreature(GameObject_s *obj, int idx, int arg);

GameObject_s *FUN_0042d1c0(u32 idx, void *arg) {
  if (idx <= 0x147 && apicharsys->playermodelids[idx] != -1) {
    GameObject_s *obj = AddGameObject();
    if (obj == 0) {
      return 0;
    }
    InitCreature(obj, idx, (int)arg);
    return obj;
  }
  return 0;
}

struct Unk42d220Story {
  u16 model_id;
  u16 pad;
};
extern "C" void *memset(void *dst, int c, unsigned int n);
extern i32 netclient;
extern i32 UsePlayerList;
extern i16 Area_PlayerIDList[];
extern i32 LevelChangesInArea;
struct APICHARACTERMODELLIST_s;
extern APICHARACTERMODELLIST_s Area_StoryModelList[];
extern i32 g_unk009629c4;
extern i32 g_unk00aca34c;
extern char g_unk00ab37a0[8][0x38];
struct Group40d5f0;
extern Group40d5f0 DAT_009be678[8];
extern u32 g_unk009c5880[8];
extern COINPACKET_s g_unk009c594c[2];
extern i32 g_unk009631f0;
extern char g_unk009c62d8[2][0x630];
extern u32 g_unk009bf2f8[8][0x210];
struct SUITTABLE_s;
extern SUITTABLE_s *g_itemTable;
i32 InitCreature(GameObject_s *object, i32 id, i32 parameter);
void FUN_004b8eb0(GameObject_s *go);
void FUN_004d9290(GameObject_s *o);
struct TORPEDOPACKET_s;
struct TORPEDOPACKET_s *GetTorpedoPacket(void);
i32 GetMaxHitPoints(GameObject_s *obj);
void SetHitPoints(GameObject_s *obj, i32 hp);
void RememberPlayerIDs(i32 a, i32 b, i32 c);
void SetPlayerControl(GameObject_s *object, i32 on);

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
          if (apicharsys->playermodelids[PlayerList[0]] == -1) {
            list = Area_PlayerIDList;
          } else if (PlayerList[1] != -1 &&
                     apicharsys->playermodelids[PlayerList[1]] == -1) {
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
        PlayerProgress[0].active == 0 && PlayerProgress[1].active != 0 &&
        FreePlay == 0 && (WORLD->area->flags & 5) == 1 && list[0] != -1 &&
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
      if ((u32)id > 0x147 || apicharsys->playermodelids[id] == -1) {
        continue;
      }
      GameObject_s *object = (GameObject_s *)AddGameObject();
      if (object == 0) {
        continue;
      }
      InitCreature(object, id, 1);
      FUN_004b8eb0(object);
      FUN_004d9290(object);
      (((GameObject_s **)Player)[g_unk00ab3988]) = object;
      object->previous_sock = (SOCKPOSITION_s *)g_unk00ab37a0[g_unk00ab3988];
      (((GameObject_s **)Player)[g_unk00ab3988])->b24c = (i8)g_unk00ab3988;
      (((GameObject_s **)Player)[g_unk00ab3988])->p1148 =
          ((char (*)[0x190])DAT_009be678)[g_unk00ab3988];
      (((GameObject_s **)Player)[g_unk00ab3988])->torpedo = GetTorpedoPacket();
      ++g_unk00ab3988;
      object->flags1580 |= 1;
      object->hitpoints = GetMaxHitPoints(object);
      object->hat = 0;
      if (UsePlayerList != 0) {
        SetPlayerControl(object, PlayerProgress[object->b24c].active);
        if (g_unk009629c4 != g_unk00aca34c) {
          object->weapon_animation = 0;
          object->s15ac = 0;
        } else if (UsePlayerList == 1) {
          object->weapon_animation = PlayerProgress[object->b24c].weapon_out;
          SetHitPoints(object, PlayerProgress[object->b24c].hitpoints);
          i32 slot = object->b24c;
          object->hat = (CHARACTERDATA *)PlayerProgress[slot].attract_count;
          object->s15ac = PlayerProgress[slot].helmet;
          object->powerup_time = PlayerProgress[slot].powerup_time;
          object->p1144 = (struct SUIT_s *)g_unk009c5880[slot];
          if (object->torpedo != 0) {
            object->torpedo->count = g_unk009cdd08[slot];
          }
        }
      } else {
        if (object->object_id == 0) {
          SetPlayerControl(object, 1);
        } else {
          SetPlayerControl(object, 0);
        }
        PlayerProgress[object->object_id].hitpoints = object->current_hp;
        object->s15ac = 0;
      }
      object->view_distance =
          apicharsys->char_data[object->character_id].game_character->viewrange;
      object->hear_distance = apicharsys->char_data[object->character_id]
                                  .game_character->heardistance;
      object->max_view_height = apicharsys->char_data[object->character_id]
                                    .game_character->max_viewheight;
      object->min_view_height = apicharsys->char_data[object->character_id]
                                    .game_character->min_viewheight;
      object->flags480 &= ~0x5000u;
      object->flags140c &= ~0x801fu;
      object->flags1414 |= 0x200;
      object->pending_nearest_metric = 1.0e9f;
      object->pending_opponent_metric = 1.0e9f;
      object->nearest_opponent = 0;
      object->pending_nearest_opponent = 0;
      object->ai_opponent = 0;
      object->pending_opponent = 0;
      object->alert_target_timer = 0.0f;
      object->antinode_timer = 0.0f;
      object->awareness = 0;
      object->seen_opponents = 0;
      object->seen_opponents_lo = 0;
      object->seen_opponents_hi = 0;
      object->opponent = 0;
      object->last_attacker = 0;
      object->alert_target = 0;
      object->excluded_opponents_lo = 0;
      object->excluded_opponents_hi = 0;
      object->f13e4 = 0.0f;
    }
  }
  UsePlayerList = 0;
  for (index = 0; index < 2; ++index) {
    if ((((GameObject_s **)Player)[index]) != 0) {
      (((GameObject_s **)Player)[index])->coin_packet = &g_unk009c594c[index];
      (((GameObject_s **)Player)[index])->coin_packet->lastcoin = g_unk009631f0;
      if (g_unk009629c4 == g_unk00aca34c) {
        (((GameObject_s **)Player)[index])->coin_packet->coins =
            PlayerProgress[index].coins;
      } else {
        (((GameObject_s **)Player)[index])->coin_packet->coins = 0;
      }
      (((GameObject_s **)Player)[index])->los_info = g_unk009c62d8[index];
      (((GameObject_s **)Player)[index])->pb94 = (char *)g_unk009bf2f8[index];
    }
  }
  if (g_itemTable != 0) {
    for (index = 0; index < 2; ++index) {
      if ((((GameObject_s **)Player)[index]) != 0) {
        (((GameObject_s **)Player)[index])->p134c =
            (char *)g_itemTable + 8 + index * 0x500;
      }
    }
  }
  RememberPlayerIDs(0,
                    (((GameObject_s **)Player)[0]) != 0
                        ? (((GameObject_s **)Player)[0])->character_id
                        : -1,
                    (((GameObject_s **)Player)[1]) != 0
                        ? (((GameObject_s **)Player)[1])->character_id
                        : -1);
}
struct Unk0042AiSys {
  char pad0[0x220];
  i32 creature_count;      // 0x220
  AICREATURE_s *creatures; // 0x224
  char pad228[0x1692 - 0x228];
  i16 reset_flags; // 0x1692
};
extern i32 g_unk009cac1c;
struct Slot006a7200;
struct AIGROUP_s;
struct Unk_AIPacketObj;
typedef Unk_AIPacketObj APIOBJECT_s;
Slot006a7200 *FUN_006a7200(char *obj, i32 type, f32 a, f32 b, f32 c);
void AddToAIGroup(AIGROUP_s *group, APIOBJECT_s *object);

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
      if (((u64)(u32)creature->active_mask & ((u64)1 << member)) == 0) {
        continue;
      }
      i32 type = creature->type;
      if ((u32)type > 0x147 || apicharsys->playermodelids[type] == -1) {
        continue;
      }
      GameObject_s *object = AddGameObject();
      if (object == 0) {
        continue;
      }
      InitCreature(object, type, 1);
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
      object->b3c8 = (u8)i;
      if (member == 0 && creature->count > 1 &&
          creature->start_stagger == 0.0f) {
        group = FUN_006a7200((char *)system, creature->count_across,
                             creature->x_spacing, creature->z_spacing,
                             object->p54->game_character->run_speed);
      }
      if (group != 0) {
        AddToAIGroup((AIGROUP_s *)group, (APIOBJECT_s *)object);
      }
      object->ai_area = (i32)creature->area;
      object->ai_locator = (void *)creature->locator;
      object->respawn_locator = (void *)creature->respawn_locator;
      object->creature_set = creature->set;
    }
  }
  system->reset_flags &= ~1;
}
