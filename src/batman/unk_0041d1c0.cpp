// batman/unk_0041d1c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet). Runs to 0x0042cbd0:
// calls with register arguments cross 0x004261c0, so it is one source file.

#include "unk_0041d1c0.h"
#include "../gameapi/ai/aisys_unk.h"
#include "../gameapi/anim_unk.h"
#include "../gameapi/apiobject_load.h"
#include "../gameapi/area_unk.h"
#include "../gameapi/cheats_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/fadesys_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/gameobject_unk.h"
#include "../gameapi/gcdata_unk.h"
#include "../gameapi/playerprogress_unk.h"
#include "../gameapi/playplane_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/gamelib/socksys_unk.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nu3d/nucamera.h"
#include "../nu2api/nu3d/nudynamiclight_unk.h"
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
#include "minikitcollection_unk.h"
#include "unk_0040a860.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

typedef struct CHARFIXUP_s {
  char *name;
  i16 *id;
} CHARFIXUP;
struct GAMESAVE_s;
// GLOBAL: LEGOBATMAN 0x00936394
f32 DrawGameObjectsFarClip = 20.0f;
// GLOBAL: LEGOBATMAN 0x00936398
f32 DrawGameObjectsVehicleFarClip = 50.0f;

// GLOBAL: LEGOBATMAN 0x0093639c
f32 g_unk0093639c = 2.5f;
// GLOBAL: LEGOBATMAN 0x009363a0
EXTRAMODEL g_unk009363a0 = {0, -1, 0};
// GLOBAL: LEGOBATMAN 0x009363ac
EXTRAMODEL *g_unk009363ac = &g_unk009363a0;
// GLOBAL: LEGOBATMAN 0x009363b0
i16 id_DEFAULTCHARACTER[2] = {-1, -1};
// GLOBAL: LEGOBATMAN 0x009363b4
i16 id_WEIRDO1 = -1;
// GLOBAL: LEGOBATMAN 0x009363b8
i16 id_WEIRDO2 = -1;
// GLOBAL: LEGOBATMAN 0x009363bc
i16 id_BATMAN = -1;
// GLOBAL: LEGOBATMAN 0x009363c0
i16 id_ROBIN = -1;
// GLOBAL: LEGOBATMAN 0x009363c4
u16 id_BATCAR = 65535;
// GLOBAL: LEGOBATMAN 0x009363c8
i16 id_ALFRED = -1;
// GLOBAL: LEGOBATMAN 0x009363cc
u16 id_HENCHMAN = 65535;
// GLOBAL: LEGOBATMAN 0x009363d0
i16 id_BUGGY = -1;
// GLOBAL: LEGOBATMAN 0x009363d4
i16 id_GLIDEPACK = -1;
// GLOBAL: LEGOBATMAN 0x009363d8
i16 id_RADIOCAR = -1;
// GLOBAL: LEGOBATMAN 0x009363dc
i16 id_POLICECAR = -1;
// GLOBAL: LEGOBATMAN 0x009363e0
i16 id_TWOFACE = -1;
// GLOBAL: LEGOBATMAN 0x009363e4
u16 id_HARLEYQUINN = 65535;
// GLOBAL: LEGOBATMAN 0x009363e8
u16 id_CATWOMAN = 65535;
// GLOBAL: LEGOBATMAN 0x009363ec
i16 id_CATWOMAN2 = -1;
// GLOBAL: LEGOBATMAN 0x009363f0
i16 id_SCARECROW = -1;
// GLOBAL: LEGOBATMAN 0x009363f4
i16 id_RIDDLER = -1;
// GLOBAL: LEGOBATMAN 0x009363f8
u16 id_MADHATTER = 65535;
// GLOBAL: LEGOBATMAN 0x009363fc
i16 id_POISONBATTRAP = -1;
// GLOBAL: LEGOBATMAN 0x00936400
i16 id_CIVVY = -1;
// GLOBAL: LEGOBATMAN 0x00936404
i16 id_WHIP = -1;
// GLOBAL: LEGOBATMAN 0x00936408
i16 id_PENGUIN_BOMB = -1;
// GLOBAL: LEGOBATMAN 0x0093640c
i16 id_PENGUIN_GOON = -1;
// GLOBAL: LEGOBATMAN 0x00936410
i16 id_PENGUIN_GOON_GUN = -1;
// GLOBAL: LEGOBATMAN 0x00936414
i16 id_JOKER_GOON = -1;
// GLOBAL: LEGOBATMAN 0x00936418
i16 id_JOKER_GOON_GUN = -1;
// GLOBAL: LEGOBATMAN 0x0093641c
i16 id_RIDDLER_GOON = -1;
// GLOBAL: LEGOBATMAN 0x00936420
i16 id_RIDDLER_GOON_GUN = -1;
// GLOBAL: LEGOBATMAN 0x00936424
i16 id_JACKINABOX = -1;
// GLOBAL: LEGOBATMAN 0x00936428
i16 id_MOWER = -1;
// GLOBAL: LEGOBATMAN 0x0093642c
u16 id_DODGEM = 65535;
// GLOBAL: LEGOBATMAN 0x00936430
i16 id_GYROCOPTER = -1;
// GLOBAL: LEGOBATMAN 0x00936434
i16 id_CLAYFACE = -1;
// GLOBAL: LEGOBATMAN 0x00936438
i16 id_PENGUIN = -1;
// GLOBAL: LEGOBATMAN 0x0093643c
i16 id_UMBRELLA = -1;
// GLOBAL: LEGOBATMAN 0x00936440
u16 id_POISONIVY = 65535;
// GLOBAL: LEGOBATMAN 0x00936444
u16 id_BATBIKE = 65535;
// GLOBAL: LEGOBATMAN 0x00936448
u16 id_BATMOBILE = 65535;
// GLOBAL: LEGOBATMAN 0x0093644c
i16 id_RGOON_VAN = -1;
// GLOBAL: LEGOBATMAN 0x00936450
i16 id_RGOON_CAR = -1;
// GLOBAL: LEGOBATMAN 0x00936454
i16 id_MRFREEZE = -1;
// GLOBAL: LEGOBATMAN 0x00936458
i16 id_POLICECHOPPER = -1;
// GLOBAL: LEGOBATMAN 0x0093645c
i16 id_FACTORYCANNON = -1;
// GLOBAL: LEGOBATMAN 0x00936460
u16 id_POLICEMAN1 = 65535;
// GLOBAL: LEGOBATMAN 0x00936464
i16 id_POLICEMAN2 = -1;
// GLOBAL: LEGOBATMAN 0x00936468
i16 id_BAT = -1;
// GLOBAL: LEGOBATMAN 0x0093646c
i16 id_RAT = -1;
// GLOBAL: LEGOBATMAN 0x00936470
u16 id_BATBOAT = 65535;
// GLOBAL: LEGOBATMAN 0x00936474
u16 id_ROBINJETSKI = 65535;
// GLOBAL: LEGOBATMAN 0x00936478
u16 id_POLICEJETSKI = 65535;
// GLOBAL: LEGOBATMAN 0x0093647c
i16 id_HEROSUPERKIT = -1;
// GLOBAL: LEGOBATMAN 0x00936480
i16 id_VILLAINSUPERKIT = -1;
// GLOBAL: LEGOBATMAN 0x00936484
u16 id_ROBINSUB = 65535;
// GLOBAL: LEGOBATMAN 0x00936488
u16 id_PENGUIN_SUB = 65535;
// GLOBAL: LEGOBATMAN 0x0093648c
u16 id_PENGUIN_UBOAT = 65535;
// GLOBAL: LEGOBATMAN 0x00936490
u16 id_WATER_CANNON = 65535;
// GLOBAL: LEGOBATMAN 0x00936494
i16 id_PENG_MINES = -1;
// GLOBAL: LEGOBATMAN 0x00936498
i16 id_JOKER = -1;
// GLOBAL: LEGOBATMAN 0x0093649c
i16 id_JOKERFORKLIFT = -1;
// GLOBAL: LEGOBATMAN 0x009364a0
i16 id_TWO_FACE_TRUCK = -1;
// GLOBAL: LEGOBATMAN 0x009364a4
i16 id_DRAGBOMBGROUND = -1;
// GLOBAL: LEGOBATMAN 0x009364a8
i16 id_DRAGBOMBAIR = -1;
// GLOBAL: LEGOBATMAN 0x009364ac
i16 id_DRAGBOMBWATER = -1;
// GLOBAL: LEGOBATMAN 0x009364b0
i16 id_DRAGBOMBBONUS = -1;
// GLOBAL: LEGOBATMAN 0x009364b4
i16 id_DRAGBOMBBONUS2 = -1;
// GLOBAL: LEGOBATMAN 0x009364b8
u16 id_CROCODILE = 65535;
// GLOBAL: LEGOBATMAN 0x009364bc
i16 id_GRABBERCONTROL = -1;
// GLOBAL: LEGOBATMAN 0x009364c0
u16 id_BATWING = 65535;
// Keeps FUN_00415c20 alive and static until its address-taking user is in this
// file.

// GLOBAL: LEGOBATMAN 0x009364c4
u16 id_SCARECROWPLANE = 65535;
// GLOBAL: LEGOBATMAN 0x009364c8
u16 id_BATTANK = 65535;
// GLOBAL: LEGOBATMAN 0x009364cc
u16 id_JOKERCOPTER = 65535;
// GLOBAL: LEGOBATMAN 0x009364d0
i16 id_JGOONHELI = -1;
// GLOBAL: LEGOBATMAN 0x009364d4
u16 id_MANBAT = 65535;
// GLOBAL: LEGOBATMAN 0x009364d8
u16 id_KILLERMOTH = 65535;
// GLOBAL: LEGOBATMAN 0x009364dc
u16 id_TREX = 65535;
// GLOBAL: LEGOBATMAN 0x009364e0
u16 id_RAPTOR = 65535;
// GLOBAL: LEGOBATMAN 0x009364e4
u16 id_NIGHTWING = 65535;
// GLOBAL: LEGOBATMAN 0x009364e8
i16 id_BATGIRL = -1;
// GLOBAL: LEGOBATMAN 0x009364ec
u16 id_JOKERTRUCK = 65535;
// GLOBAL: LEGOBATMAN 0x009364f0
u16 id_HARLEY4X4 = 65535;
// GLOBAL: LEGOBATMAN 0x009364f4
i16 id_BOMBCAR = -1;
// GLOBAL: LEGOBATMAN 0x009364f8
u16 id_STOMPYROBOT = 65535;
// GLOBAL: LEGOBATMAN 0x009364fc
u16 id_POLICECHOPPERBOSS = 65535;
// GLOBAL: LEGOBATMAN 0x00936500
i16 id_WRECKINGBALLARM = -1;
// GLOBAL: LEGOBATMAN 0x00936504
u16 id_BATCOPTER = 65535;
// GLOBAL: LEGOBATMAN 0x00936508
u16 id_DUSTBINLORRY = 65535;
// GLOBAL: LEGOBATMAN 0x0093650c
u16 id_KILLERCROCJETSKI = 65535;
// GLOBAL: LEGOBATMAN 0x00936510
i16 id_POLICETRUCK = -1;
// GLOBAL: LEGOBATMAN 0x00936514
u16 id_CLOWNWALKER = 65535;
// GLOBAL: LEGOBATMAN 0x00936518
u16 id_CLOWNWALKERP2 = 65535;
// GLOBAL: LEGOBATMAN 0x0093651c
i16 id_FBI_AGENT = -1;
// GLOBAL: LEGOBATMAN 0x00936520
i16 id_SWAT_TEAM = -1;
// GLOBAL: LEGOBATMAN 0x00936524
i16 id_RIOT_POLICE = -1;
// GLOBAL: LEGOBATMAN 0x00936528
i16 id_POLICE_MARKSMAN = -1;
// GLOBAL: LEGOBATMAN 0x0093652c
i16 id_BANE = -1;
// GLOBAL: LEGOBATMAN 0x00936530
u16 id_COMMIGORDON = 65535;
// GLOBAL: LEGOBATMAN 0x00936534
u16 id_BOSSBOT = 65535;
// GLOBAL: LEGOBATMAN 0x00936538
i16 id_FAIRCRANE = -1;
// GLOBAL: LEGOBATMAN 0x0093653c
i16 id_BULLDOZER = -1;
// GLOBAL: LEGOBATMAN 0x00936540
u16 id_WALKERSUIT = 65535;
// GLOBAL: LEGOBATMAN 0x00936544
u16 id_HOVERGUNKER = 65535;
// GLOBAL: LEGOBATMAN 0x00936548
u16 id_RIDDLERJET = 65535;
// GLOBAL: LEGOBATMAN 0x0093654c
u16 id_RIDECROC = 65535;
// GLOBAL: LEGOBATMAN 0x00936550
i16 id_DUMMYCHAR = -1;
// GLOBAL: LEGOBATMAN 0x00936554
i16 id_DUMMYCHARB = -1;
// GLOBAL: LEGOBATMAN 0x00936558
i16 id_DUMMYCHARC = -1;
// GLOBAL: LEGOBATMAN 0x0093655c
u16 id_POLICEBIKE = 65535;
// GLOBAL: LEGOBATMAN 0x00936560
u16 id_ICECREAMVAN = 65535;
// GLOBAL: LEGOBATMAN 0x00936564
u16 id_BIGMOWER = 65535;
// GLOBAL: LEGOBATMAN 0x00936568
i16 id_FREEZE_GOON = -1;
// GLOBAL: LEGOBATMAN 0x0093656c
i16 id_FREEZE_GOON_GUN = -1;
// GLOBAL: LEGOBATMAN 0x00936570
char g_unk00936570[8] = {-1, -1, 0, 0, -1, -1, -1, -1};
// GLOBAL: LEGOBATMAN 0x00936578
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
// GLOBAL: LEGOBATMAN 0x009368f8
f32 default_mover_extra = 0.05f;
// GLOBAL: LEGOBATMAN 0x00936904
f32 g_unk00936904 = 0.01f;
// GLOBAL: LEGOBATMAN 0x00936908
f32 g_unk00936908 = 10.0f; // spline_seek_pos
// GLOBAL: LEGOBATMAN 0x0093690c
f32 g_unk0093690c = 10.0f; // spline_seek_ang
// GLOBAL: LEGOBATMAN 0x00936910
f32 g_unk00936910 = 4.0f; // spline_xoffset_speed_seek
// GLOBAL: LEGOBATMAN 0x00936914
f32 g_unk00936914 = 16384.0f; // spline_xoffset_speed_roll
// GLOBAL: LEGOBATMAN 0x00936918
i32 g_unk00936918 = 1;
// GLOBAL: LEGOBATMAN 0x0093691c
i32 g_unk0093691c = 1;
// GLOBAL: LEGOBATMAN 0x00936920
u16 g_unk00936920[6] = {42323, 0, 59038, 65535, 45594, 65535};
// GLOBAL: LEGOBATMAN 0x0093692c
nuvec_s g_unk0093692c = {0.0295f, -0.0215f, -0.0548f};
// GLOBAL: LEGOBATMAN 0x00936938
f32 ComplexShadowBase = 25.0f;
// GLOBAL: LEGOBATMAN 0x0093693c
i32 g_unk0093693c = 1;
// GLOBAL: LEGOBATMAN 0x00936940
i32 g_unk00936940 = -1;
// GLOBAL: LEGOBATMAN 0x00936944
f32 g_unk00936944 = 0.1f;
// GLOBAL: LEGOBATMAN 0x00936b4c
u8 g_unk00936b4c[4] = {2, 4, 6};
// GLOBAL: LEGOBATMAN 0x00936b50
u8 g_unk00936b50[4] = {1, 3, 5};
// GLOBAL: LEGOBATMAN 0x00936b54
u8 g_unk00936b54[4] = {8, 9, 10};
// GLOBAL: LEGOBATMAN 0x00936b58
u8 g_unk00936b58[4] = {9, 11, 13};
// GLOBAL: LEGOBATMAN 0x00936b5c
u8 g_unk00936b5c[4] = {8, 10, 12};
// GLOBAL: LEGOBATMAN 0x00936b60
u8 g_unk00936b60[4] = {18, 19, 20};
// GLOBAL: LEGOBATMAN 0x00936b64
u8 g_unk00936b64[4] = {3, 5, 7};
// GLOBAL: LEGOBATMAN 0x00936b68
u8 g_unk00936b68[4] = {2, 4, 6};
// GLOBAL: LEGOBATMAN 0x00936b6c
u8 g_unk00936b6c[3] = {15, 16, 17};
// GLOBAL: LEGOBATMAN 0x009c5880
u32 g_unk009c5880[8] = {0};
// GLOBAL: LEGOBATMAN 0x009c58a0
COLLECTION_s g_unk009c58a0;
// GLOBAL: LEGOBATMAN 0x009c58b8
COLLECTION_s g_unk009c58b8;
// GLOBAL: LEGOBATMAN 0x009c58d0
f32 g_unk009c58d0 = 0.0f;
// GLOBAL: LEGOBATMAN 0x009c58d4
UnkCollection4f7920 g_unk009c58d4;
// GLOBAL: LEGOBATMAN 0x009c58ec
UnkCollection4f7920 g_unk009c58ec;
// GLOBAL: LEGOBATMAN 0x009c591c
HubCollectionView MiniKitCollection;
// GLOBAL: LEGOBATMAN 0x009c5904
COLLECTION_s g_unk009c5904;
// GLOBAL: LEGOBATMAN 0x009c5934
COLLECTION_s g_unk009c5934;
// GLOBAL: LEGOBATMAN 0x009c594c
Unk42d220Score g_unk009c594c[2];
// GLOBAL: LEGOBATMAN 0x009c596c
f32 DEFAULT_MOVE_RANGE = 0.0f;
// GLOBAL: LEGOBATMAN 0x009c5974
i32 g_unk009c5974 = 0;
// GLOBAL: LEGOBATMAN 0x009c5978
i32 addcreature_override_id_check = 0;
// GLOBAL: LEGOBATMAN 0x009c5980
i32 g_unk009c5980 = 0;
// GLOBAL: LEGOBATMAN 0x009c59c8
i32 g_unk009c59c8 = 0;
// GLOBAL: LEGOBATMAN 0x009c59cc
GAMESAVE_s *Game_ = 0;

// FUNCTION: LEGOBATMAN 0x0041d1c0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x0041d1e0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0041d2a0
static f32 NuCosApprox(i32 angle);

void FUN_006921e0(NUMTX *m, i32 *a);

// FUNCTION: LEGOBATMAN 0x0041d2c0
static __declspec(noinline) void MtxSetRotationXY_0041d2c0(NUMTX *m, i32 x,
                                                           i32 y) {
  i32 a[3];
  a[0] = x;
  a[1] = y;
  FUN_006921e0(m, a);
}
// FUNCTION: LEGOBATMAN 0x0041d2f0
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x0041d310
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0041d340
static void NuMtxCopyInline(f32 *dst, f32 *src);

struct AIPACKET_s;
struct GameObject_s;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0041d3c0
static void NuMtxSetRotationYInline(f32 *m, i32 a);
// FUNCTION: LEGOBATMAN 0x0041d480
static void NuMtxRotateXInline(f32 *m, i32 a);
// FUNCTION: LEGOBATMAN 0x0041d580
static void NuMtxRotateYInline(f32 *m, i32 a);
// FUNCTION: LEGOBATMAN 0x0041d680
static void NuMtxRotateZInline(f32 *m, i32 a);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0041d1c0(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
}

// Mac order: Collection_CheckDrivingVehicleFn, ..Floating.., ..Flying..,
// VehicleArea_GetCollection, FixUpCharacters (after InitDefaultGame).

struct GAMECHARACTERDATA_s;
// GLOBAL: LEGOBATMAN 0x00acb82c
extern GAMECHARACTERDATA_s *GCDataList;

// GLOBAL: LEGOBATMAN 0x00a958c0
extern variptr_u characterbuffer_end;
// GLOBAL: LEGOBATMAN 0x00a958b8
extern VARIPTR characterbuffer_base;

// FUNCTION: LEGOBATMAN 0x0041d780
i32 Unk0041d780(void) {
  return (*(i32 *)&characterbuffer_end) - (*(i32 *)&characterbuffer_base);
}

// Collection check callback (address taken), no Mac counterpart.
// FUNCTION: LEGOBATMAN 0x0041d790
i32 CollectionCheckUnk0041d790(i32 id) { return id == 2; }

// FUNCTION: LEGOBATMAN 0x0041d7a0
i32 Collection_CheckDrivingVehicleFn(i32 id) {
  if (((GCDATA *)GCDataList)[id].floating || ((GCDATA *)GCDataList)[id].flying)
    return 0;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0041d7d0
i32 Collection_CheckFloatingVehicleFn(i32 id) {
  return ((GCDATA *)GCDataList)[id].floating;
}

// FUNCTION: LEGOBATMAN 0x0041d800
i32 Collection_CheckFlyingVehicleFn(i32 id) {
  return ((GCDATA *)GCDataList)[id].flying;
}

typedef struct COLLECTION_s COLLECTION;

struct HubCollectionView;

// FUNCTION: LEGOBATMAN 0x0041d830
COLLECTION *VehicleArea_GetCollection(AREADATA *area) {
  if (area->flags & 4)
    return (COLLECTION *)&MiniKitCollection;
  if ((area->flags & 0x180001) == 0x80001)
    return &g_unk009c5904;
  if ((area->flags & 0x180001) == 0x100001)
    return &g_unk009c5934;
  return &g_unk009c58a0;
}

typedef struct CHARACTERDATA {
  i32 type; // 0x00
  u8 pad04[0x14];
  void *move_fn;    // 0x18
  void *animate_fn; // 0x1c
  u8 pad20[0x48 - 0x20];
} CHARACTERDATA;

// GLOBAL: LEGOBATMAN 0x00acb81c
extern CHARACTERDATA *CDataList;
extern i32 CHARCOUNT;
// GLOBAL: LEGOBATMAN 0x00963cd0
extern GCDATA g_unk00963cd0;
i32 MakeLayerList_Index(struct CHARACTERMODEL_s *model, i16 *layers, u32 mask);
// GLOBAL: LEGOBATMAN 0x009cd6c8
extern i16 tUNKNOWN;

i32 CharIDFromName(char *name);
void Move_CHARACTER(GameObject_s *);
void Animate_CHARACTER(GameObject_s *);

// from saga legoapi/characters/core/characters.cpp
// FUNCTION: LEGOBATMAN 0x0041d880
void FixUpCharacters(CHARFIXUP *fixup) {
  i32 i;

  for (i = 0; i < CHARCOUNT; i++) {
    ((GCDATA *)GCDataList)[i] = g_unk00963cd0;
    if (CDataList[i].type == -1)
      CDataList[i].type = tUNKNOWN;
    if (CDataList[i].move_fn == NULL)
      CDataList[i].move_fn = (void *)Move_CHARACTER;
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
// FUNCTION: LEGOBATMAN 0x0041d960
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
    CDataList[id_DRAGBOMBGROUND].move_fn = (void *)Move_DRAGBOMB;
  if (id_DRAGBOMBAIR != -1)
    CDataList[id_DRAGBOMBAIR].move_fn = (void *)Move_DRAGBOMB;
  if (id_DRAGBOMBWATER != -1)
    CDataList[id_DRAGBOMBWATER].move_fn = (void *)Move_DRAGBOMB;
  if (id_DRAGBOMBBONUS != -1)
    CDataList[id_DRAGBOMBBONUS].move_fn = (void *)Move_DRAGBOMB;
  if (id_DRAGBOMBBONUS2 != -1)
    CDataList[id_DRAGBOMBBONUS2].move_fn = (void *)Move_DRAGBOMB;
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
// FUNCTION: LEGOBATMAN 0x0041db30
void FUN_0041db30(GameObject_s *obj, void *unused) {
  i32 i;
  obj->b9ed_lo = 0;
  obj->f11c0 = 0.0f;
  At<f32>(obj, 0x11e4) = 0.0f;
  At<i16>(obj, 0x1304) = 0;
  At<i16>(obj, 0x132e) = 0;
  At<i16>(obj, 0x1306) = 0;
  At<i16>(obj, 0x1308) = 0;
  Player_ResetContexts(obj);
  void *pad = obj->p112c;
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
  obj->p112c->flags5a &= (u16)~2;
  obj->p112c->flags5a &= (u16)~4;
  obj->p112c->flags5a &= (u16)~0x10;
  obj->flags130c &= ~0x400u;
  At<u32>(obj, 0x11bc) = 0;
  obj->p112c->operator_data = NULL;
  At<f32>(obj, 0x1280) = 0.0f;
  CharShadows_Reset((CHARACTER_SHADOW_PACKET *)((char *)obj + 0x8c8));
  for (i = 0; i < 4; ++i) {
    At<u32>(obj, 0x117c + i * 8) = 0;
    At<u32>(obj, 0x1180 + i * 8) = 0;
    At<i8>(obj, 0x1334 + i) = -1;
  }
  obj->terrain_origin_floor_offset = 0.0f;
  obj->fall_recovery_timer = 0.0f;
  Unk0062bf20_Init((Unk0062bf20 *)((char *)obj + 0xb58));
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
// FUNCTION: LEGOBATMAN 0x0041de50
void ResetPlayerAI(GameObject_s *obj) {
  obj->f15d4 = 0.0f;
  obj->b480_5 = 0;
  obj->b480_6 = 0;
  obj->b1410_25 = 0;
  obj->b480_9 = 0;
  obj->p424 = NULL;
  obj->p428 = NULL;
  obj->u418 = 0;
  obj->b15ca = 0;
  obj->b15cb = 0;
  obj->u15d0 = 0;
  obj->b15cc = 0;
  obj->s3b6 = -1;
  obj->s3b8 = -1;
  memset(&obj->u141c, 0, 12);
  obj->u490 = 0;
  obj->u1428 = 0;
  memset((u8 *)obj + 0x3e8, 0, 0x1c);
  obj->b3cd = 0;
  obj->s3b4 = -1;
  obj->b3cc = 0xff;
  AISysGetCharacterPathPos(WORLD->aiSys2bf8, obj, (AIPACKET_s *)obj->process290,
                           0xff, 1);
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
// FUNCTION: LEGOBATMAN 0x0041df70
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
      AIScriptSetBaseScriptStateByName((AISCRIPTPROCESS_s *)obj->process290,
                                       "InActive") != 0) {
    obj->b3ce = 0;
    *(u8 *)(*(char **)((char *)WORLD->aiSys2bf8 + 0x224) + obj->b3c8 * 0xa8 +
            0x87) = 2;
  } else {
    obj->b3ce = 4;
  }
}
// GLOBAL: LEGOBATMAN 0x00ab0894
extern i32 FreePlay;

// FUNCTION: LEGOBATMAN 0x0041e050
void DeactivateCharacter(char *name) {
  if (Mission_Active(NULL) == NULL && name != NULL) {
    GameObject_s *obj = GetNamedGameObject(WORLD->aiSys2bf8, name);
    if (obj != NULL) {
      if (FreePlay == 0 || (*(u32 *)((char *)obj + 0x1f8) & 0x400) != 0) {
        DeactivateGameObject(obj);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0041e0c0
void FUN_0041e0c0(char *obj) {
  char *src = *(char **)(obj + 0x54);
  *(f32 *)(obj + 0xa8) = *(f32 *)(src + 0x3c);
  *(f32 *)(obj + 0x1530) = *(f32 *)(src + 0x30);
  *(f32 *)(obj + 0x1524) = *(f32 *)(src + 0x34);
  *(f32 *)(obj + 0x1528) = *(f32 *)(src + 0x38);
  ScaleGameObject((GameObject_s *)obj);
}

extern i32 HIGHGAMEOBJECT;
extern GameObject_s *Obj;
void FreeTorpedoPacket(struct TORPEDOPACKET **packet);
void RemoveGameObject(GameObject_s *object, i32 unused);

// The original calls this out of line from InitCreature (other file of the
// same unit); the register convention needs a same-TU caller.
// FUNCTION: LEGOBATMAN 0x0041e110
static __declspec(noinline) void InitCreatureModelFlags(GameObject_s *obj) {
  if ((obj->p54->p24->flags13c & 0x8000) != 0) {
    obj->flags1f8 |= 0x20000;
  } else {
    obj->flags1f8 &= ~0x20000u;
  }
}
struct APICHARACTERMODELLIST;
// GLOBAL: LEGOBATMAN 0x009ca018
extern APICHARACTERMODELLIST FreePlayModelList[];
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];
// GLOBAL: LEGOBATMAN 0x00ab36f8
extern i16 PlayerList[8];
// GLOBAL: LEGOBATMAN 0x009cdd08
extern u8 g_unk009cdd08[8];

extern PLAYERPROGRESS PlayerProgress[8];

// FUNCTION: LEGOBATMAN 0x0041e150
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

// FUNCTION: LEGOBATMAN 0x0041e330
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

// FUNCTION: LEGOBATMAN 0x0041e3e0
void FUN_0041e3e0() {
  char *obj = (char *)Obj;
  for (i32 i = 0; i < HIGHGAMEOBJECT; i++, obj += 0x1648) {
    if ((*(u8 *)(obj + 0x1fc) & 1) && (*(u32 *)(obj + 0x1f8) & 0x400)) {
      FreeTorpedoPacket((struct TORPEDOPACKET **)(obj + 0x114c));
      RemoveGameObject((GameObject_s *)obj, 1);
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
struct Set41e6f0 {
  char pad0[8];
  Item41e6f0 **items;
  i32 *present;
};

// FUNCTION: LEGOBATMAN 0x0041e450
void FUN_0041e450(char *out) {
  if (out) {
    char *obj = (char *)Obj;
    *(u64 *)(out + 0x2808) = 0;
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, obj += 0x1648) {
      if ((*(u8 *)(obj + 0x1fc) & 1) && (*(u32 *)(obj + 0x1f8) & 0x400) &&
          *(u8 *)(obj + 0x3ce) == 4) {
        *(u64 *)(out + 0x2808) |= (u64)1 << i;
      }
    }
  }
}

struct World0041e4f0 {
  char pad0[0x2bf8];
  void *ai;
};
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
void AIScriptProcessorInit(AISYS_s *system, AIPACKET_s *packet,
                           AISCRIPTPROCESS_s *processor, AICREATURE_s *creature,
                           char *script_name, char *start_state_name,
                           i32 can_use_default, AISCRIPT *script,
                           AISTATE *start_state);

// FUNCTION: LEGOBATMAN 0x0041e4f0
void FUN_0041e4f0(char *obj) {
  void **slot = (void **)(obj + 0x290);
  void *p = *slot;
  if (p != 0) {
    if (*(unsigned *)(obj + 0x1fc) & 0x1000) {
      AIScriptProcessorInit((AISYS_s *)(((World0041e4f0 *)WORLD)->ai),
                            (AIPACKET_s *)slot, (AISCRIPTPROCESS_s *)slot, 0, 0,
                            0, 0, (AISCRIPT_s *)p,
                            (AISTATE_s *)(*(int *)((char *)p + 0x3c)));
    } else {
      AIScriptProcessorInit((AISYS_s *)(((World0041e4f0 *)WORLD)->ai),
                            (AIPACKET_s *)slot, (AISCRIPTPROCESS_s *)slot, 0, 0,
                            "InActive", 0, (AISCRIPT_s *)p, 0);
    }
    *(int *)(obj + 0x2f4) = 0;
  }
}
// write it here

f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                 f32 end_frame, i32 subtract_blend_out);
extern f32 animduration_blendouttime;
struct AnimTabs {
  char pad0[8];
  u8 **a;
  i32 *b;
};
// FUNCTION: LEGOBATMAN 0x0041e5a0
void ResetCharacterIdle(GameObject_s *object, i32 mode, i32 anim) {
  char *obj = (char *)object;
  if (anim == 0x97 || anim == 0x15f || anim == 0x164)
    return;
  f32 d;
  *(f32 *)(obj + 0x284) = 0.0f;
  AnimTabs *t = *(AnimTabs **)(obj + 0x50);
  *(i16 *)(obj + 0x28c) = (i16)anim;
  i32 lo = 0;
  if (t->b[(i16)anim] != 0)
    lo = t->a[(i16)anim][0xc];
  if (lo > 0) {
    i32 hi = t->a[(i16)anim][0xd];
    if (hi > lo)
      lo += qrand() / (0xffff / (hi - lo) + 1);
    *(f32 *)(obj + 0x288) = AnimDuration(*(i16 *)(obj + 0x15b0),
                                         *(i16 *)(obj + 0x28c), 0.0f, 0.0f, 0) *
                                lo -
                            animduration_blendouttime;
  } else {
    *(f32 *)(obj + 0x288) = qrand() * (f64)(1.0f / 65535.0f) * 7.0 + 8.0;
  }
  if (mode > 0) {
    *(f32 *)(obj + 0x280) = 0.0f;
    if (mode > 1)
      *(i16 *)(obj + 0x28e) = -1;
  }
}

// FUNCTION: LEGOBATMAN 0x0041e6f0
void FUN_0041e6f0(i32 *out, i32 *count, i32 a, i32 b, Set41e6f0 *set) {
  i32 i;
  if (out != 0 && count != 0) {
    *count = 0;
    for (i = 0; i < 0x1a3; i++) {
      if (set->present[i] != 0 && (set->items[i]->flags & 0x10) != 0) {
        if (a == b) {
          if ((set->items[i]->flags & 0x200000) != 0) {
            out[(*count)++] = i;
          }
        } else if ((set->items[i]->flags & 0x200000) == 0) {
          out[(*count)++] = i;
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0041e790
static __declspec(noinline) void FUN_0041e790(char *obj, i32 arg) {
  i32 candidates[0x1a3];
  i32 count;
  i32 repetitions;
  i32 minimum;
  i32 maximum;
  Set41e6f0 *model = *(Set41e6f0 **)(obj + 0x50);
  u8 *info;
  i32 pick;
  FUN_0041e6f0(candidates, &count, arg, 0x19, model);
  if (count > 0) {
    do {
      pick = count > 1 ? qrand() / (0xffff / count + 1) : 0;
      *(i16 *)(obj + 0x28c) = (i16)candidates[pick];
    } while (count > 1 && (i16)candidates[pick] == *(i16 *)(obj + 0x28e));

    repetitions = 1;
    info = (*(AnimTabs **)(obj + 0x50))->a[*(i16 *)(obj + 0x28c)];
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
        (*(u32 *)((*(AnimTabs **)(obj + 0x50))->a[*(i16 *)(obj + 0x28c)] + 4) &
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

struct CharAnimEnt41e930 {
  i32 f0;
  u32 flags;
};
struct SGO_Action_s;
// GLOBAL: LEGOBATMAN 0x00942cb0
extern SGO_Action_s *g_unk00942cb0;

// FUNCTION: LEGOBATMAN 0x0041e930
// UpdateCharacterIdle; LB1 has no weapon-idle special case, 0x162c holds the
// forced default idle (-1 when none).
void FUN_0041e930(GameObject_s *obj_) {
  char *obj = (char *)obj_;
  i32 alternate = 0x19;
  i32 default_idle;
  i32 anim;
  if (*(i32 *)(obj + 0x50) == 0) {
    return;
  }
  if (*(i16 *)(obj + 0x42) != 1 && *(i16 *)(obj + 0x42) != alternate) {
    default_idle = *(i16 *)(obj + 0x162c);
  } else if (*(i16 *)(obj + 0x42) == 1 && *(i16 *)(obj + 0x40) == alternate) {
    default_idle = 1;
  } else if (*(i16 *)(obj + 0x42) == alternate && *(i16 *)(obj + 0x40) == 1) {
    default_idle = *(i16 *)(obj + 0x42);
  } else {
    default_idle = -1;
  }
  if (default_idle != -1) {
    ResetCharacterIdle((GameObject_s *)obj, 1, default_idle);
    return;
  }
  if (*(i16 *)(obj + 0x42) == 1) {
    *(f32 *)(obj + 0x280) = *(f32 *)(obj + 0x280) + FRAMETIME;
    *(f32 *)(obj + 0x284) = *(f32 *)(obj + 0x284) + FRAMETIME;
    if (*(f32 *)(obj + 0x284) >= *(f32 *)(obj + 0x288) ||
        ((((CharAnimEnt41e930 *)g_unk00942cb0)[*(i16 *)(obj + 0x28c)].flags &
          0x20000) != 0 &&
         *(i16 *)(obj + 0x162c) != *(i16 *)(obj + 0x28c))) {
      if (*(i16 *)(obj + 0x28c) == *(i16 *)(obj + 0x42)) {
        FUN_0041e790(obj, 1);
      } else {
        ResetCharacterIdle((GameObject_s *)obj, 1, 1);
      }
    }
    *(i16 *)(obj + 0x42) = *(i16 *)(obj + 0x28c);
    return;
  }
  anim = *(i16 *)(obj + 0x42);
  if (anim == alternate) {
    *(f32 *)(obj + 0x280) = *(f32 *)(obj + 0x280) + FRAMETIME;
    *(f32 *)(obj + 0x284) = *(f32 *)(obj + 0x284) + FRAMETIME;
    if (*(f32 *)(obj + 0x284) >= *(f32 *)(obj + 0x288)) {
      if (*(i16 *)(obj + 0x28c) == anim) {
        FUN_0041e790(obj, anim);
      } else {
        ResetCharacterIdle((GameObject_s *)obj, 1, anim);
      }
    }
    *(i16 *)(obj + 0x42) = *(i16 *)(obj + 0x28c);
    return;
  }
  ResetCharacterIdle((GameObject_s *)obj, 1, *(i16 *)(obj + 0x162c));
}

struct Unk41eb50Plane {
  nuvec_s point;
  nuvec_s normal;
};
// GLOBAL: LEGOBATMAN 0x009c5828
extern i32 MiniCutCam;
// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 VehicleArea;
// GLOBAL: LEGOBATMAN 0x009cae58
extern i32 g_unk009cae58;
// GLOBAL: LEGOBATMAN 0x009c582c
extern i32 g_unk009c582c;
i32 GetMenuID();
i32 RotDiff(u16 current, u16 target);
i32 OnOrInsidePlane(nuvec_s *point, nuvec_s *plane_point, nuvec_s *plane_normal,
                    nuvec_s *corrected_point, float normal_offset,
                    float *distance_out);
void FUN_005f9110(nuvec_s *a, nuvec_s *b, nuvec_s *out, i32 mode);
void FUN_0062fce0(char *obj);

// KeepOnScreen
// FUNCTION: LEGOBATMAN 0x0041eb50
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
  push_distance = VehicleArea != 0 ? At<f32>(obj->p54->p24, 0xac)
                                   : At<f32>(obj->p54->p24, 0xb0);
  movement = At<nuvec_s>(obj, 0x68);
  constrained = 0;
  if (OnOrInsidePlane(&At<nuvec_s>(obj, 0x80),
                      &((Unk41eb50Plane *)PlayPlane)[0].point,
                      &((Unk41eb50Plane *)PlayPlane)[0].normal, 0, 0.0f, 0)) {
    FUN_005f9110(&((Unk41eb50Plane *)PlayPlane)[0].normal, &movement, &movement,
                 0);
    movement.x += ((Unk41eb50Plane *)PlayPlane)[0].normal.x * push_distance;
    movement.z += ((Unk41eb50Plane *)PlayPlane)[0].normal.z * push_distance;
    constrained = 1;
  }
  if (OnOrInsidePlane(&At<nuvec_s>(obj, 0x80),
                      &((Unk41eb50Plane *)PlayPlane)[2].point,
                      &((Unk41eb50Plane *)PlayPlane)[2].normal, 0,
                      -At<f32>(obj, 0x1dc), 0)) {
    FUN_005f9110(&((Unk41eb50Plane *)PlayPlane)[2].normal,
                 &At<nuvec_s>(obj, 0x68), &movement, 0);
    movement.x += ((Unk41eb50Plane *)PlayPlane)[2].normal.x * push_distance;
    movement.z += ((Unk41eb50Plane *)PlayPlane)[2].normal.z * push_distance;
    constrained = 1;
  } else if (OnOrInsidePlane(&At<nuvec_s>(obj, 0x80),
                             &((Unk41eb50Plane *)PlayPlane)[1].point,
                             &((Unk41eb50Plane *)PlayPlane)[1].normal, 0,
                             -At<f32>(obj, 0x1dc), 0)) {
    FUN_005f9110(&((Unk41eb50Plane *)PlayPlane)[1].normal,
                 &At<nuvec_s>(obj, 0x68), &movement, 0);
    movement.x += ((Unk41eb50Plane *)PlayPlane)[1].normal.x * push_distance;
    movement.z += ((Unk41eb50Plane *)PlayPlane)[1].normal.z * push_distance;
    constrained = 1;
  }
  if (VehicleArea != 0 || g_unk009c582c == 0 ||
      (two_players && abs(RotDiff(0, At<u16>(GameCam, 0x1f8))) > 0x2000)) {
    if (OnOrInsidePlane(&At<nuvec_s>(obj, 0x80),
                        &((Unk41eb50Plane *)PlayPlane)[4].point,
                        &((Unk41eb50Plane *)PlayPlane)[4].normal, 0,
                        -At<f32>(obj, 0x1e0), 0)) {
      index = At<f32>(GameCam, 0x114) <= 0.0f ? 0 : 5;
    } else if (OnOrInsidePlane(&At<nuvec_s>(obj, 0x80),
                               &((Unk41eb50Plane *)PlayPlane)[3].point,
                               &((Unk41eb50Plane *)PlayPlane)[3].normal, 0,
                               -At<f32>(obj, 0x1e0), 0)) {
      index = At<f32>(GameCam, 0x114) <= 0.0f ? 5 : 0;
    } else {
      index = -1;
    }
    if (index != -1) {
      FUN_005f9110(&((Unk41eb50Plane *)PlayPlane)[index].normal,
                   &At<nuvec_s>(obj, 0x68), &movement, 0);
      movement.x +=
          ((Unk41eb50Plane *)PlayPlane)[index].normal.x * push_distance;
      movement.z +=
          ((Unk41eb50Plane *)PlayPlane)[index].normal.z * push_distance;
      constrained = 1;
    }
  }
  if (constrained) {
    At<f32>(obj, 0x200) = movement.x;
    At<f32>(obj, 0x208) = movement.z;
    At<f32>(obj, 0x1238) = previous_keep_time + FRAMETIME;
    FUN_0062fce0((char *)obj);
  } else {
    At<f32>(obj, 0x1238) = 0.0f;
  }
}
// GLOBAL: LEGOBATMAN 0x009ca98c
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
struct Unk631c30Obj;
i32 FUN_00631c30(Unk631c30Obj *o);

// MovePlayerSpline
// Fields of GameObject_s that FUN_0041f150 and MovePlayer use.
struct Unk41f700BoundPad {
  u8 pad00[0x92];
  u8 analog_left_x; // 0x92
  u8 analog_left_y; // 0x93
};
struct Unk41f150Pad {
  Unk41f700BoundPad *bound_pad; // 0x00
  u32 buttons_held;             // 0x04
  u32 buttons_pressed;          // 0x08
  u8 pad0c[0x25 - 0xc];
  u8 input_mode;                 // 0x25
  u16 input_angle;               // 0x26
  f32 input_magnitude;           // 0x28
  f32 input_direction_z;         // 0x2c
  f32 input_direction_x;         // 0x30
  f32 animation_input_magnitude; // 0x34
  f32 previous_input_magnitude;  // 0x38
  f32 waggle_magnitude;          // 0x3c
  u8 pad40[0x54 - 0x40];
  void *operator_data;      // 0x54
  u16 previous_input_angle; // 0x58
  union {
    u16 flags5a; // 0x5a
    struct {
      u16 flags5a_0 : 3;
      u16 waggle : 1;
      u16 flags5a_4 : 2;
      u16 magnitude_changed : 1;
      u16 flags5a_7 : 9;
    };
  };
  u16 animation_input_angle; // 0x5c
};
struct Unk41f150SplinePos {
  void *spline; // 0x00
  u8 pad04[2];
  i8 looping; // 0x06
  u8 pad07[0x1c - 7];
  f32 along; // 0x1c
};
struct Unk41f150GameChar {
  u8 pad00[0xa0];
  f32 stop_speed; // 0xa0
  u8 pada4[4];
  f32 tiptoe_speed; // 0xa8
  f32 walk_speed;   // 0xac
  f32 run_speed;    // 0xb0
  u8 padb4[0xbc - 0xb4];
  f32 hover_height; // 0xbc
  u8 padc0[0x130 - 0xc0];
  f32 banking; // 0x130
  u8 pad134[0x13c - 0x134];
  union {
    u32 flags13c; // 0x13c
    struct {
      u32 flags13c_0 : 3;
      u32 no_tiptoe : 1;
      u32 flags13c_4 : 3;
      u32 dont_move : 1;
      u32 flags13c_8 : 24;
    };
  };
  u8 pad140[4];
  union {
    u32 flags144; // 0x144
    struct {
      u32 flags144_0 : 3;
      u32 flag144_8 : 1;
      u32 flags144_4 : 28;
    };
  };
  u32 flags148_0 : 29; // 0x148
  u32 on_rails : 1;
  u32 flags148_30 : 2;
};
struct Unk41f150CharData {
  u8 pad00[4];
  union {
    u32 model_flags; // 0x04
    struct {
      u32 model_flags_0 : 5;
      u32 protocol : 1;
      u32 model_flags_6 : 7;
      u32 vehicle : 1;
      u32 model_flags_14 : 18;
    };
  };
  u8 pad08[0x18 - 8];
  void (*move_fn)(GameObject_s *obj); // 0x18
  u8 pad1c[0x24 - 0x1c];
  Unk41f150GameChar *game_character; // 0x24
};
struct Unk41f150Obj;
struct Unk41f700Techno {
  u8 pad00[0x83];
  u8 target_mode; // 0x83
  u8 pad84[0xb8 - 0x84];
  Unk41f150Obj *controlled_player; // 0xb8
};
struct Unk4208f0Path;
struct Unk4208f0PathCnx;
struct Unk41f150Model {
  u8 pad00[0xc];
  void **animations; // 0x0c, indexed by animation
};
struct Unk41f150Coins {
  u32 coins; // 0x00
  f32 scale; // 0x04
};
struct Unk41f150Obj {
  u8 pad00[8];
  u8 anim_packet[0x42 - 8]; // 0x08
  i16 requested_animation;  // 0x42
  u8 pad44[0x50 - 0x44];
  Unk41f150Model *character_model;   // 0x50
  Unk41f150CharData *character_data; // 0x54
  u16 facing_angle;                  // 0x58
  u16 movement_facing_angle;         // 0x5a
  nuvec_s position;                  // 0x5c
  nuvec_s velocity;                  // 0x68
  nuvec_s previous_velocity;         // 0x74
  nuvec_s collision_position;        // 0x80
  nuvec_s start_position;            // 0x8c
  nuvec_s initial_position;          // 0x98
  u8 pada4[0xa8 - 0xa4];
  f32 origin_scale;     // 0xa8
  f32 collision_radius; // 0xac
  u8 padb0[0x17c - 0xb0];
  f32 collision_min_y; // 0x17c
  u8 pad180[0x188 - 0x180];
  f32 collision_max_y; // 0x188
  u8 pad18c[0x190 - 0x18c];
  nuvec_s upper_position; // 0x190
  union {
    nuvec_s lower_position; // 0x19c
    struct {
      f32 lower_position_x;
      f32 lower_position_y; // 0x1a0
    };
  };
  u8 pad1a8[0x1d8 - 0x1a8];
  f32 respawn_timer; // 0x1d8
  f32 radius;        // 0x1dc
  f32 height;        // 0x1e0
  u8 pad1e4[0x1f8 - 0x1e4];
  union {
    u32 flags1f8; // 0x1f8
    struct {
      u32 flags1f8_0 : 10;
      u32 creature : 1;
      u32 flags1f8_11 : 21;
    };
  };
  union {
    u32 flags1fc; // 0x1fc
    struct {
      u32 flags1fc_0 : 7;
      u32 player_active : 1;
      u32 flag1fc_100 : 1;
      u32 flags1fc_9 : 7;
      u32 flag1fc_10000 : 1;
      u32 flags1fc_17 : 15;
    };
    struct {
      u32 : 3;
      u32 flag1fc_3 : 1;
      u32 flag1fc_4 : 1;
      u32 : 1;
      u32 flag1fc_6 : 1;
    };
  };
  f32 movement_direction_x; // 0x200
  u8 pad204[0x208 - 0x204];
  f32 movement_direction_z; // 0x208
  u8 pad20c[0x218 - 0x20c];
  f32 previous_floor_height; // 0x218
  f32 floor_height;          // 0x21c
  f32 water_height;          // 0x220
  u8 pad224[0x244 - 0x224];
  u16 pitch_angle;    // 0x244
  u16 movement_angle; // 0x246
  u8 pad248[0x24a - 0x248];
  i16 supporting_platform_id; // 0x24a
  i8 player_index;            // 0x24c
  u8 ground_flags;            // 0x24d
  u8 previous_ground_flags;   // 0x24e
  i8 ground_layer;            // 0x24f
  u8 pad250;
  i8 floor_surface;     // 0x251
  u8 is_underwater;     // 0x252
  u8 water_intersects;  // 0x253
  u8 model_draw_result; // 0x254
  u8 pad255[2];
  u8 dead; // 0x257
  u8 pad258[0x3a4 - 0x258];
  nuvec_s ai_movement_position; // 0x3a4
  u8 pad3b0[0x3cf - 0x3b0];
  u8 ai_goal_speed_mode;  // 0x3cf
  u8 ai_movement_stopped; // 0x3d0
  u8 pad3d1[0x3e8 - 0x3d1];
  Unk4208f0Path *path;               // 0x3e8
  Unk4208f0PathCnx *path_connection; // 0x3ec
  u8 path_direction;                 // 0x3f0
  u8 pad3f1[0x3f6 - 0x3f1];
  u16 path_flags; // 0x3f6
  u8 pad3f8[0x418 - 0x3f8];
  void *ai_path_target; // 0x418
  u8 pad41c[0x47c - 0x41c];
  void *ai_movement_look_target; // 0x47c
  union {
    u32 ai_flags; // 0x480
    struct {
      u32 ai_flags_0 : 3;
      u32 ai_following_formation : 1;
      u32 ai_flags_4 : 14;
      u32 ai_zero_acceleration : 1;
      u32 ai_intermediate_target : 1;
      u32 ai_flags_20 : 12;
    };
  };
  u8 pad484[0x8a8 - 0x484];
  nuvec_s contact_position; // 0x8a8
  nuvec_s contact_normal;   // 0x8b4
  i8 contact_material[4];   // 0x8c0
  i32 i8c4;                 // 0x8c4, TerrainPlatId
  u8 pad8c8[0x958 - 0x8c8];
  nuvec_s context_position; // 0x958
  u8 pad964[0x988 - 0x964];
  f32 f988;         // 0x988
  f32 turn_braking; // 0x98c
  u8 pad990[0x9bc - 0x990];
  Unk41f700Techno *techno; // 0x9bc
  u8 pad9c0[0x9d0 - 0x9c0];
  i16 context_animation; // 0x9d0
  u8 pad9d2[0x9d9 - 0x9d2];
  u8 context_phase; // 0x9d9
  u8 pad9da;
  i8 character_context; // 0x9db
  u8 pad9dc;
  u8 context_state; // 0x9dd
  u8 pad9de;
  u8 action_movement_state; // 0x9df
  u8 pad9e0[0x9ed - 0x9e0];
  u8 tag_flags_0 : 1; // 0x9ed
  u8 tag_disabled : 1;
  u8 tag_flags_2 : 6;
  u8 pad9ee[0xb54 - 0x9ee];
  i16 sb54; // 0xb54, a platform id
  u8 padb56[0xb88 - 0xb56];
  Unk41f150Coins *coin_packet; // 0xb88
  u8 padb8c[0x112c - 0xb8c];
  Unk41f150Pad *pad; // 0x112c
  u8 pad1130[0x1144 - 0x1130];
  u8 *p1144; // 0x1144
  u8 pad1148[0x1158 - 0x1148];
  void *takeover_source; // 0x1158
  u8 pad115c[0x11b8 - 0x115c];
  Unk41f150Obj *p11b8; // 0x11b8
  i32 i11bc;           // 0x11bc
  u8 pad11c0[0x11cc - 0x11c0];
  f32 shield_scale; // 0x11cc
  u8 pad11d0[0x11e4 - 0x11d0];
  f32 delayed_turn_timer; // 0x11e4
  u8 pad11e8[0x1280 - 0x11e8];
  f32 f1280; // 0x1280
  u8 pad1284[0x1304 - 0x1284];
  u16 movement_lean_angle; // 0x1304
  u8 pad1306[0x130c - 0x1306];
  u32 flags130c; // 0x130c
  u8 pad1310[0x131c - 0x1310];
  u8 jump_variant_state; // 0x131c
  u8 pad131d[0x1322 - 0x131d];
  u8 vehicle_secondary_hp; // 0x1322
  u8 pad1323[0x137c - 0x1323];
  Unk41f150SplinePos movement_spline_position; // 0x137c
  nuvec_s movement_spline_offset;              // 0x139c
  f32 movement_spline_lateral_speed;           // 0x13a8
  u8 pad13ac[0x13c4 - 0x13ac];
  void *context_target_position; // 0x13c4
  u8 pad13c8[0x13ec - 0x13c8];
  f32 run_speed_override;  // 0x13ec
  f32 walk_speed_override; // 0x13f0
  u8 pad13f4[0x140c - 0x13f4];
  union {
    u32 flags140c; // 0x140c
    struct {
      u32 portal_flags_0 : 29;
      u32 catch_up_forbidden : 1;
      u32 portal_flags_30 : 2;
    };
  };
  union {
    u32 flags_ef0; // 0x1410
    struct {
      u32 flags1410_0 : 8;
      u32 dont_move : 1;
      u32 flags1410_9 : 5;
      u32 catch_up : 1;
      u32 flags1410_15 : 17;
    };
  };
  union {
    u32 flags_ef4; // 0x1414
    struct {
      u32 flags1414_0 : 24;
      u32 flag1414_24 : 1;
      u32 flags1414_25 : 3;
      u32 flag1414_10000000 : 1;
      u32 flags1414_29 : 3;
    };
  };
  union {
    u32 flags1418; // 0x1418
    struct {
      u8 flags1418_0 : 2;
      u8 can_move_when_deactivated : 1;
      u8 flags1418_3 : 5;
    };
    struct {
      u32 : 14;
      u32 flag1418_14 : 1;
      u32 : 13;
      u32 flag1418_28 : 1; // FUN_005f9060
    };
  };
  u8 pad141c[0x1438 - 0x141c];
  f32 offscreen_time;          // 0x1438
  char *doomed_escape_locator; // 0x143c
  u8 pad1440[0x144c - 0x1440];
  nuvec_s surface_normal; // 0x144c
  u8 pad1458[0x1464 - 0x1458];
  f32 facing_direction[3]; // 0x1464
  u8 pad1470[0x1524 - 0x1470];
  f32 character_bottom; // 0x1524
  f32 character_top;    // 0x1528
  u8 pad152c[0x1534 - 0x152c];
  f32 f1534;             // 0x1534
  f32 collision_y_scale; // 0x1538
  u8 pad153c[0x1548 - 0x153c];
  f32 reflection_height; // 0x1548
  f32 flicker_time;      // 0x154c
  u8 pad1550[0x1564 - 0x1550];
  f32 terrain_impact_speed; // 0x1564
  u8 pad1568[0x1578 - 0x1568];
  void *p1578; // 0x1578
  u8 pad157c[0x159c - 0x157c];
  union {
    u16 lift_clear_state;  // 0x159c
    u8 terrain_contact[2]; // 0x159c, NewTerrainScaleYMask hit flags
  };
  u8 pad159e[0x15aa - 0x159e];
  u16 previous_movement_angle; // 0x15aa
  u8 pad15ac[0x15b8 - 0x15ac];
  i16 terrain_platform_id;  // 0x15b8
  i16 excluded_platform_id; // 0x15ba
  i16 platform_id;          // 0x15bc
  u8 pad15be[0x15c0 - 0x15be];
  u8 contact_count; // 0x15c0
  u8 b15c1;         // 0x15c1
  u8 movement_mode; // 0x15c2
  u8 b15c3;         // 0x15c3
  u8 pad15c4[0x15c7 - 0x15c4];
  i8 current_hp; // 0x15c7
  u8 pad15c8[0x15f4 - 0x15c8];
  void *p15f4; // 0x15f4
};

// FUNCTION: LEGOBATMAN 0x0041f150
void FUN_0041f150(GameObject_s *obj) {
  Unk41f150Obj *object = (Unk41f150Obj *)obj;
  Unk41f150Pad *pad = object->pad;
  f32 speed;
  f32 distance;
  f32 hover;
  nuvec_s position;
  nuvec_s offset;
  u32 pitch;
  u32 angle;
  i32 diff;
  i32 roll;

  object->previous_floor_height = object->floor_height;
  object->start_position = object->position;
  object->initial_position = object->collision_position;
  object->previous_ground_flags = object->ground_flags;
  pad->previous_input_angle = pad->input_angle;
  pad->previous_input_magnitude = pad->input_magnitude;
  object->previous_movement_angle = object->movement_angle;
  object->flags_ef0 &= ~0x40000;

  if (object->model_draw_result != 0) {
    object->offscreen_time = 0.0f;
  } else {
    object->offscreen_time += FRAMETIME;
  }
  if (object->character_context == 0x2b) {
    f32 braking = object->turn_braking;
    object->turn_braking = braking + FRAMETIME;
  }

  if ((f64)object->run_speed_override != 1000000000.0) {
    speed = object->run_speed_override;
  } else {
    speed = object->character_data->game_character->run_speed;
  }
  distance = FRAMETIME * speed;
  MoveSplinePosition((struct SPLINEPOS_s *)&object->movement_spline_position,
                     distance);
  PointAlongSpline((nugspline_s *)object->movement_spline_position.spline,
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

  if ((object->flags_ef4 & 0x8000) != 0) {
    hover = FUN_004b8940(obj, 0);
    hover += object->collision_position.y - object->lower_position_y;
    object->floor_height = GameShadow(obj, &position, g_unk009ca98c, 0x1f);
    if (object->floor_height == 2000000.0) {
      position.y = SeekValF(object->position.y, hover, 5.0f);
    } else {
      hover += object->floor_height;
      position.y = SeekValF(object->position.y, hover, 5.0f);
      if (position.y < object->floor_height) {
        position.y = object->floor_height;
      }
    }
  }
  if (object->delayed_turn_timer > 0.0f &&
      FUN_00631c30((Unk631c30Obj *)obj) == 0 &&
      object->character_context != 0x36 && object->character_context != 0x3a) {
    object->delayed_turn_timer -= FRAMETIME;
  }

  SeekVec(&object->position, &object->position, &position, g_unk00936908);
  NuVecSub(&object->velocity, &object->position, &object->start_position);
  NuVecScale(&object->velocity, &object->velocity, 1.0f / FRAMETIME);
  object->movement_mode = 0;

  if (object->character_data->game_character->banking > 0.0f) {
    if (object->character_context != 0x2a &&
        object->character_context != 0x36 &&
        object->character_context != 0x3a) {
      roll = (i32)((f32)(RotDiff(object->previous_movement_angle,
                                 object->movement_angle) *
                         object->character_data->game_character->banking) /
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
// GLOBAL: LEGOBATMAN 0x0094176c
extern CHARCONTEXTINFO *CInfo;
// GLOBAL: LEGOBATMAN 0x0095f740
extern u32 g_unk0095f740; // GAMEPAD_DUP
// GLOBAL: LEGOBATMAN 0x0095f744
extern u32 g_unk0095f744; // GAMEPAD_DDOWN
// GLOBAL: LEGOBATMAN 0x0095f748
extern u32 g_unk0095f748; // GAMEPAD_DLEFT
// GLOBAL: LEGOBATMAN 0x0095f74c
extern u32 g_unk0095f74c; // GAMEPAD_DRIGHT
// GLOBAL: LEGOBATMAN 0x0095f770
extern u32 GAMEPAD_LIFT;
// GLOBAL: LEGOBATMAN 0x0095f780
extern f32 g_unk0095f780;
// GLOBAL: LEGOBATMAN 0x0093af9c
extern f32 g_unk0093af9c; // OFFSCREEN_CATCHUP_TIME
// GLOBAL: LEGOBATMAN 0x0099e294
extern f32 ai_moveradius;
// GLOBAL: LEGOBATMAN 0x009c600c
extern f32 drop_back_in_timer;
// GLOBAL: LEGOBATMAN 0x00a96380
extern u16 g_unk00a96380[2]; // PlayerPadCurrentAngle
// GLOBAL: LEGOBATMAN 0x00a97b90
extern f32 g_unk00a97b90[2]; // PlayerPadPreviousSpeed
// GLOBAL: LEGOBATMAN 0x00a97b98
extern u16 g_unk00a97b98[2]; // PlayerPadPreviousAngle
// GLOBAL: LEGOBATMAN 0x00a97b9c
extern f32 g_unk00a97b9c[2]; // PlayerPadCurrentSpeed
// GLOBAL: LEGOBATMAN 0x00a97bac
extern f32 g_unk00a97bac[2]; // time left before the pad history may repeat
// GLOBAL: LEGOBATMAN 0x00ab39b4
extern i32 LIFTPLAYER;
// GLOBAL: LEGOBATMAN 0x00acb6a0
extern u16 g_unk00acb6a0[2]; // Hub_PadAngle
// GLOBAL: LEGOBATMAN 0x00acb6b4
extern f32 g_unk00acb6b4[2]; // Hub_PadSpeed
struct PlayerObj005a2b30;
struct GAMEPAD_s;
f32 FUN_005a2b30(PlayerObj005a2b30 *object);
i32 GamePad_Waggle(GAMEPAD_s *pad);
i32 GetUnk0093618c();
NUANG NuAngSub(NUANG a, NUANG b);
extern "C" f32 NuFsqrt(f32 f);
void ShoveSystemCheckGameObject(GameObject_s *game_object);
i32 MovePlayer_Rails(GameObject_s *obj);
void FUN_004bc680(GameObject_s *go);
i32 FUN_004bcae0(char *o);
void FUN_004ba1a0(GameObject_s *obj);
void FUN_004d1100(struct Unk4d1100Obj *object);
i32 Unk_004d5280(GameObject_s *obj);

static __inline f32 PlayersFabs(f32 value) {
  u32 bits = *(u32 *)&value & 0x7fffffff;
  return *(f32 *)&bits;
}

// FUNCTION: LEGOBATMAN 0x0041f700
void MovePlayer(GameObject_s *obj) {
  Unk41f150Obj *object = (Unk41f150Obj *)obj;
  Unk41f150Pad *pad = object->pad;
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

  Unk41f700BoundPad *bound_pad = pad->bound_pad;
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
  object->previous_floor_height = object->floor_height;
  object->start_position = object->position;
  object->initial_position = object->collision_position;
  object->previous_ground_flags = object->ground_flags;
  pad->previous_input_angle = pad->input_angle;
  pad->previous_input_magnitude = pad->input_magnitude;
  object->previous_movement_angle = object->movement_angle;
  object->flags_ef0 &= ~0x40000;
  if (object->model_draw_result != 0) {
    object->offscreen_time = 0.0f;
  } else {
    object->offscreen_time += FRAMETIME;
  }
  if (object->character_context == 0x2b) {
    object->turn_braking += FRAMETIME;
  }
  if (!object->flag1414_10000000) {
    if (object->dead) {
      if (object->character_data->game_character->on_rails) {
        MovePlayer_Rails(obj);
      }
      return;
    }
    pad->waggle = 0;
    pad->waggle_magnitude = 0.0f;
    object->excluded_platform_id = -1;
    object->catch_up = 0;
    menu_id = GetMenuID();
    if (object->player_active && !object->flag1fc_100) {
      if (FadeSys.fade > 0.0f || g_unk009cae58 != 0 || MiniCutCam == 2 ||
          (menu_id != -1 && menu_id != 14 && menu_id != 15 && menu_id != 16)) {
        input.x = input.z = 0.0f;
        pad->input_mode = 1;
        pad->input_direction_x = pad->input_direction_z = pad->input_magnitude =
            0.0f;
      } else if ((i32)object->pad == GetUnk0093618c()) {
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
        axis.z = PlayersFabs(input.x) > PlayersFabs(input.z)
                     ? PlayersFabs(input.x)
                     : PlayersFabs(input.z);
        NuVecRotateY(&input, &axis, angle);
        magnitude = NuFsqrt(input.x * input.x + input.z * input.z);
        if (magnitude < (f64)0.2f) {
          speed = 0.0f;
        } else if (object->character_data->protocol &&
                   ((object->player_index != -1 &&
                     object->vehicle_secondary_hp < 3) ||
                    (object->player_index == -1 && object->current_hp < 3))) {
          speed = object->character_data->game_character->walk_speed;
        } else if (magnitude < 0.5f &&
                   !object->character_data->game_character->no_tiptoe) {
          speed = object->character_data->game_character->tiptoe_speed;
        } else if (magnitude < (f64)0.8f) {
          speed = object->character_data->game_character->walk_speed;
        } else {
          speed = object->character_data->game_character->run_speed;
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
        pad->waggle = GamePad_Waggle((GAMEPAD_s *)object->pad);
        pad->waggle_magnitude = (char *)object == ((char **)Player)[0] ||
                                        (char *)object == ((char **)Player)[1]
                                    ? FUN_005a2b30((PlayerObj005a2b30 *)object)
                                    : 0.0f;
      }
    } else {
      if (object->dont_move) {
        pad->input_magnitude = 0.0f;
        object->pad->buttons_held = 0;
        object->pad->buttons_pressed = 0;
      } else if (object->ai_movement_stopped == 1) {
        pad->input_direction_x = pad->input_direction_z = pad->input_magnitude =
            0.0f;
        pad->input_mode = 1;
      } else if (object->character_context == 0x17 &&
                 !object->can_move_when_deactivated) {
        pad->input_magnitude = 0.0f;
      } else {
        if (object->character_context == 0x43 && object->context_state == 5 &&
            object->p1578 != NULL) {
          if (object->ai_movement_position.x == object->position.x &&
              object->ai_movement_position.y == object->position.y &&
              object->ai_movement_position.z == object->position.z) {
            pad->input_angle = 0;
            pad->input_direction_x = pad->input_direction_z =
                pad->input_magnitude = 0.0f;
          } else {
            magnitude = NuVecDist(&object->ai_movement_position,
                                  &object->context_position, NULL);
            pad->input_magnitude = magnitude / ai_moveradius;
            if (pad->input_magnitude > 1.0f) {
              pad->input_magnitude = 1.0f;
            }
            pad->input_angle = 0;
            pad->input_direction_x = pad->input_direction_z = 0.0f;
          }
        } else {
          delta.x = object->ai_movement_position.x - object->position.x;
          delta.z = object->ai_movement_position.z - object->position.z;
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
                        : object->character_data->game_character->run_speed;
        walk_speed = object->walk_speed_override != 1000000000.0
                         ? object->walk_speed_override
                         : object->character_data->game_character->walk_speed;
        if (object->ai_zero_acceleration) {
          pad->input_magnitude = 0.0f;
        } else {
          pad->input_magnitude *= run_speed;
        }
        if (!object->ai_intermediate_target &&
            pad->input_magnitude <
                object->character_data->game_character->tiptoe_speed * 0.5) {
          pad->input_magnitude = 0.0f;
        }
        if (!object->ai_following_formation) {
          if (object->ai_goal_speed_mode != 0) {
            if (object->ai_goal_speed_mode == 1) {
              if (pad->input_magnitude > walk_speed) {
                pad->input_magnitude = walk_speed;
              }
            } else if (object->ai_goal_speed_mode == 2) {
              if (pad->input_magnitude >
                  object->character_data->game_character->tiptoe_speed) {
                pad->input_magnitude =
                    object->character_data->game_character->tiptoe_speed;
              }
            }
          }
        }
        if (!object->creature && !object->catch_up_forbidden &&
            (object->offscreen_time >= g_unk0093af9c ||
             (object->model_draw_result == 0 && !object->tag_disabled &&
              drop_back_in_timer > 0.0f)) &&
            pad->input_magnitude + (f64)0.001f >= walk_speed) {
          object->catch_up = 1;
        }
      }
      object->pad->operator_data = object->ai_movement_look_target;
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
    object->movement_mode = 2;
    ShoveSystemCheckGameObject(obj);
    if (object->character_data->game_character->flag144_8) {
      FUN_004bc680(obj);
    } else if (!Unk_004d5280(obj) && !MovePlayer_Rails(obj) &&
               !FUN_004bcae0((char *)obj)) {
      if (object->character_data->vehicle) {
        FUN_004ba1a0(obj);
      } else {
        FUN_004d1100((struct Unk4d1100Obj *)obj);
      }
    }
    if (LIFTPLAYER != 0 && menu_id == -1 && !object->dead &&
        object->character_context != 0x2b &&
        !object->character_data->game_character->dont_move &&
        (CInfo[object->character_context].flags & 0x10000000000) == 0 &&
        object->player_active && (pad->buttons_held & GAMEPAD_LIFT) != 0 &&
        (i32)pad != GetUnk0093618c()) {
      if (object->character_context == 0x51 && object->techno != NULL &&
          object->techno->target_mode == 1 &&
          object->techno->controlled_player != NULL) {
        object->techno->controlled_player->position.y += FRAMETIME * 1.5;
        object->techno->controlled_player->velocity.y = 0.0f;
        object->techno->controlled_player->ground_flags = 0;
        object->techno->controlled_player->lift_clear_state = 0;
        if (object->techno->controlled_player->character_context == 0x33) {
          object->techno->controlled_player->character_context = -1;
        }
      } else {
        object->position.y += FRAMETIME * 1.5;
        object->velocity.y = 0.0f;
        object->ground_flags = 0;
        object->lift_clear_state = 0;
        if (object->character_context == 0x33) {
          object->character_context = -1;
        }
      }
    }
    object->flag1fc_10000 = 1;
    object->previous_velocity.x = object->velocity.x;
    object->previous_velocity.y = object->velocity.y;
    object->previous_velocity.z = object->velocity.z;
  }
  APIObjectVelocities(obj);
  GameObjectOrigin(obj);
}

// FUNCTION: LEGOBATMAN 0x00420680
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

// FUNCTION: LEGOBATMAN 0x00420700
static __declspec(noinline) void FUN_00420700(char *obj) {
  if (ParticlesPerSecond(3.0f, FRAMETIME) > 0) {
    NewBuzzFrames((nupad_s *)(**(void ***)(obj + 0x112c)), 1, 0);
  }
  if (*(u32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x148) & 0x1000) {
    Hint_SetComplete(g_unk00960e48);
  }
}

struct ClimbType_s {
  u32 flags;
  char pad[24];
};
// GLOBAL: LEGOBATMAN 0x009623b8
extern struct TERRSURFACE_s SurfaceTypes[32];
i32 Unk_006370f0(f32 *pos, struct Unk00637080Obj *o);
void FUN_0043eab0(struct Unk43eab0Obj *o, int a, f32 f);
u32 FUN_0048df00(struct Unk0048df00Obj *obj, i32 type);
i32 KillPlayer(GameObject_s *obj, i32 a, i32 force, nuvec_s *pos);
void AddPickups(i32 a, i32 b, i32 c, i32 d, nuvec_s *pos, nuvec_s *dir, f32 e,
                i32 f, f32 g, f32 h, GameObject_s *obj, i32 i, i32 j);

// FUNCTION: LEGOBATMAN 0x00420770
static __declspec(noinline) i32 FUN_00420770(i32 idx, char *obj, f32 *p) {
  u32 flags = ClimbTypes[idx].flags;
  i32 ebp = 0;
  if (flags & 0x80000) {
    if (Unk_006370f0((f32 *)(obj + 0x5c), (struct Unk00637080Obj *)obj) == 0)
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
  FUN_0043eab0((struct Unk43eab0Obj *)obj, 1, 0.0f);
  if ((*(u8 *)(obj + 0x1fc) & 0x80) && BonusWinner == -1) {
    u32 t = FUN_0048df00((struct Unk0048df00Obj *)obj, 1);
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
struct Unk4208f0PathNode {
  u8 pad00[0x2b];
  u8 runtime_flags; // 0x2b
  u8 pad2c[0x5c - 0x2c];
};
struct Unk4208f0Path {
  u8 pad00[0x7c];
  Unk4208f0PathNode *nodes; // 0x7c
};
struct Unk4208f0PathCnx {
  u32 traversal_flags; // 0x00
  u8 pad04[4];
  u32 original_traversal_flags; // 0x08
  u8 pad0c[4];
  u8 node_indices[2]; // 0x10
};
struct Unk4208f0CharPlatform {
  u8 pad00[0x10];
  Unk41f150Obj *object; // 0x10
};
struct Unk4208f0CharPlatformSys {
  i32 pad0;
  i32 count;                          // 0x04
  Unk4208f0CharPlatform platforms[1]; // 0x08
};
struct Unk4208f0Grabber {
  u8 pad00[0x670];
  f32 platform_contact_timer; // 0x670
  u8 pad674[0x67e - 0x674];
  i16 platform_id; // 0x67e
};
struct Unk4208f0Level {
  u8 pad00[0x64];
  u32 flags; // 0x64
};
struct Unk4208f0DebrisTab {
  u8 pad00[0xa50];
  i32 ida50; // 0xa50
};
struct Unk4208f0Debris {
  u8 pad00[8];
  Unk4208f0DebrisTab *p08; // 0x08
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
struct Unk4208f0Surface {
  f32 movement_scale; // 0x00
  u32 flags;          // 0x04
  u8 pad08[0x1c - 8];
};
struct TERRSURFACE_s;
// GLOBAL: LEGOBATMAN 0x009623b8
extern TERRSURFACE_s SurfaceTypes[32];
struct TERRSURFACE_s;
// GLOBAL: LEGOBATMAN 0x00962738
extern TERRSURFACE_s LayerTypes[17];
// GLOBAL: LEGOBATMAN 0x0095f734
extern u32 g_unk0095f734;
// GLOBAL: LEGOBATMAN 0x009623b4
extern u32 g_unk009623b4;
// GLOBAL: LEGOBATMAN 0x00aca1f0
extern u32 g_unk00aca1f0;
// GLOBAL: LEGOBATMAN 0x00aca1f4
extern u32 g_unk00aca1f4;
// GLOBAL: LEGOBATMAN 0x00aca1f8
extern u32 g_unk00aca1f8;
struct JObj;
// GLOBAL: LEGOBATMAN 0x009cf40c
extern JObj *g_unk009cf40c;
// GLOBAL: LEGOBATMAN 0x00ab0800
extern u32 LEGO_AIPATHCNX_BLOCKAGE;
// GLOBAL: LEGOBATMAN 0x00ab080c
extern u32 LEGO_AIPATHCNX_WALLSHUFFLE;
// GLOBAL: LEGOBATMAN 0x00ab0838
extern u32 g_unk00ab0838;
// GLOBAL: LEGOBATMAN 0x009f7a44
extern "C" nuvec_s ShadNorm;
// GLOBAL: LEGOBATMAN 0x009e81c4
extern "C" f32 EShadY;
// GLOBAL: LEGOBATMAN 0x00ac6f3c
extern const u8 *g_unk00ac6f3c;
// GLOBAL: LEGOBATMAN 0x00960e88
extern i32 g_unk00960e88;
// GLOBAL: LEGOBATMAN 0x00aca208
extern i32 g_unk00aca208;
// GLOBAL: LEGOBATMAN 0x009696f0
extern NUMTX numtx_identity;
// GLOBAL: LEGOBATMAN 0x00960578
extern i32 g_unk00960578;
// GLOBAL: LEGOBATMAN 0x00a29568
extern "C" i32 IgnoreWallSplines;
// GLOBAL: LEGOBATMAN 0x00960584
extern i32 g_unk00960584;
extern Unk4208f0Level *g_unk009ca870;
// GLOBAL: LEGOBATMAN 0x009e9530
extern "C" i16 TerrImpact;
// GLOBAL: LEGOBATMAN 0x009cac24
extern i32 g_unk009cac24;
// GLOBAL: LEGOBATMAN 0x00aca580
extern i32 g_unk00aca580;
// GLOBAL: LEGOBATMAN 0x00acafd0
extern i32 g_unk00acafd0;
// GLOBAL: LEGOBATMAN 0x00aca578
extern i32 BonusArea;
// GLOBAL: LEGOBATMAN 0x00936e34
extern i32 g_unk00936e34;
// GLOBAL: LEGOBATMAN 0x009f78f4
extern "C" struct TERRAIN_SET *CurTerr;

struct GAMEPAD_s;
struct GAMECHARACTERDATA_s;
struct nupad_s;
struct TECHNO;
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
u32 FUN_0062eed0(struct SMObjView2_s *obj);
void FUN_005f9110(nuvec_s *normal, nuvec_s *movement, nuvec_s *result,
                  i32 mode);
void FUN_00501bd0(struct Obj00501bd0 *obj, i32 *out, i32 *count);
extern "C" void NewTerrainScaleYMask(nuvec_s *position, nuvec_s *movement,
                                     u8 *hit_flags, i32 object_index,
                                     f32 radius, f32 collision_radius,
                                     f32 object_scale, i32 embedded_retry,
                                     i32 scan_flags, i32 terrain_mask);
NUANG NuAngAdd(NUANG a, NUANG b);
void NuVecSinCosScale(f32 *out, f32 scale, i32 angle);
void GetSurfaceInfo(GameObject_s *object, i32 update_fields, f32 floor_height);
i32 FUN_005f9060(struct Unk5f9060View *o);
i32 Obj_CheckSurfaceHeight(struct Obj005f8fb0 *obj);
i32 Unk_005f9000(struct Unk5f9000View *o);
void FUN_005f9090(struct Unk5f9090View *o, i32 flag);
f32 FindReflectionNoPlatforms(nuvec_s *position);
i32 GameObjectNearFloor(GameObject_s *object, f32 height, f32 *distance);
GameObject_s *CharPlatform_FindObjFromPlatID(struct CharPlatformSys *sys,
                                             i32 plat_id);
void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis,
                    nuvec_s *source);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void ApplyGravity(void *obj, f32 *a, f32 b, f32 c, f32 *d);
i32 CannotKill(struct Obj005dfb50 *obj);
i32 NoLayerKill(GameObject_s *obj);
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *victim, i32 a, i32 b, i32 c,
              i32 d);
i32 StartBigJump(GameObject_s *object, nuvec_s *destination, i32 mode,
                 f32 height, f32 duration_scale, i32 animation, i32 use_dest);
void FUN_00638560(char *target);
void Player_ClearContext(GameObject_s *object, i32 mode);
void NewBuzz(nupad_s *pad, f32 duration, i32 unused);
void NewRumble(nupad_s *pad, f32 strength, i32 unused);
i32 PlayDoomedSfx(GameObject_s *object);
void PlayDieSfx(GameObject_s *object);
void LoseHitPoints(GameObject_s *obj, i32 count);
void FUN_00439bf0(struct SplashObjView *obj, nuvec_s *pos, i32 flag);
void GameObjectRotation(struct RotationObject *object, i32 mode);
void FUN_004b8eb0(GameObject_s *obj);
void FUN_004d9290(GameObject_s *o_);
void FUN_005d2c50(char *obj);

#define PAD_BOUND(object) ((nupad_s *)(object)->pad->bound_pad)
#define CTX_FLAGS(object) CInfo[(object)->character_context].flags
#define GAMECHAR(object) (object)->character_data->game_character

// Terrain movement and hazards of one character per frame, after saga
// TerrainPlayer (legogame/creature.cpp).
// FUNCTION: LEGOBATMAN 0x004208f0
void TerrainPlayer(GameObject_s *obj) {
  Unk41f150Obj *object = (Unk41f150Obj *)obj;
  f32 movement_scale = 1.0f;
  Unk41f150Pad *entry_pad = object->pad;
  i32 entry_underwater = object->is_underwater;
  i32 entry_intersects_water = object->water_intersects;
  i32 entry_surface_flag = object->flag1418_28;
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

  if (object->dead == 0) {
    if (object->takeover_source != NULL && object->character_context == 0x3b) {
      u32 tag_buttons = object->pad->buttons_pressed & g_unk0095f734;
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
      Unk4208f0Path *path;

      if ((object->character_data->model_flags & 0x10) == 0 &&
          (GAMECHAR(object)->flags13c & 0x8000) == 0) {
        terrain_mask |= g_unk00aca1f0;
      }
      if ((GAMECHAR(object)->flags13c & 0x4000000) == 0) {
        terrain_mask |= g_unk00aca1f4;
      }
      if (object->p1144 == NULL || (object->p1144[0x14] & 1) == 0) {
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
      if (object == (Unk41f150Obj *)g_unk009cf40c) {
        shadow_grounding = 1;
        retain_floor = 0;
      } else if ((GAMECHAR(object)->flags13c & 0x80) != 0 ||
                 (CTX_FLAGS(object) & 0x10000000000) != 0) {
        object->velocity.x = 0.0f;
        object->velocity.z = 0.0f;
        shadow_grounding = 1;
        retain_floor = 0;
      } else if (object->flag1fc_6 == 0 && (CTX_FLAGS(object) & 0x8000) == 0 &&
                 (object->flags1418 & 0x2000) == 0) {
        if (ai_controlled) {
          if (object->movement_spline_position.spline == NULL &&
              (object->path_flags & 1) != 0 && (object->path_flags & 8) == 0 &&
              object->character_context != 0x1c &&
              (GAMECHAR(object)->flags13c & 0x40) == 0 &&
              object->context_target_position == NULL &&
              !special_path_endpoints &&
              Technos_FindControllingTechno(obj) == NULL &&
              (object->flags1fc & 0x40000) == 0 &&
              !(object->path_connection != NULL &&
                (object->path_connection->original_traversal_flags &
                 LEGO_AIPATHCNX_BLOCKAGE) != 0) &&
              !(object->path_connection != NULL &&
                (object->path_connection->traversal_flags &
                 LEGO_AIPATHCNX_WALLSHUFFLE) != 0) &&
              !(object->path_connection != NULL &&
                (object->path_connection->traversal_flags & g_unk00ab0838) !=
                    0) &&
              (object->character_context != 0x5a ||
               object->context_phase != 0)) {
            retain_floor = object->flag1fc_4;
            shadow_grounding = 1;
          } else {
            retain_floor = 0;
            if ((object->flags_ef4 & 0x200) != 0) {
              object->flags_ef4 &= ~0x200;
              shadow_grounding = 1;
            } else {
              shadow_grounding = object->flag1fc_3;
            }
          }
        } else {
          retain_floor = object->flag1fc_4;
          if ((object->flags_ef4 & 0x200) != 0) {
            object->flags_ef4 &= ~0x200;
            shadow_grounding = 1;
          } else {
            shadow_grounding = object->flag1fc_3;
          }
        }
      } else {
        retain_floor = 0;
        shadow_grounding = 0;
      }

      player_edge_probe = object->player_active != 0 && object->f1534 > 1.25f;

      if (VehicleArea == 0 && object->dead == 0 &&
          (object->ground_flags != 0 ||
           (player_edge_probe && object->character_context == -1 &&
            object->jump_variant_state != 1)) &&
          object->floor_height != 2000000.0f) {
        f32 slope = NuSinApprox(0x471c);
        if (object->surface_normal.y > slope &&
            (player_edge_probe || (CTX_FLAGS(object) & 0x100000000) != 0 ||
             (object->character_context == 0x58 &&
              PushingTowardsAngle(
                  GamePad_InputAngle(obj, (GAMEPAD_s *)object->pad),
                  object->movement_facing_angle) < 0.0f)) &&
            object->movement_direction_x == 0.0f &&
            object->movement_direction_z == 0.0f &&
            (object->velocity.x != 0.0f || object->velocity.z != 0.0f)) {

          test_position.x =
              object->position.x + (object->velocity.x * FRAMETIME);
          test_position.y = object->position.y;
          test_position.z =
              object->position.z + (object->velocity.z * FRAMETIME);
          floor = GameShadow(obj, &test_position, g_unk009ca98c,
                             terrain_mask | 0x1f);
          if (floor != 2000000.0f && ShadNorm.y > slope) {
            if ((player_edge_probe ? object->collision_min_y - floor
                                   : object->floor_height - floor) > 0.2f) {
              object->velocity.x = object->velocity.z = 0.0f;
            }
            if ((GAMECHAR(object)->flags13c & 0x4000000) == 0 &&
                EShadowInfo() == 6 && object->ground_layer != 6) {
              f32 water = EShadY;
              if (water < (object->character_top * object->origin_scale) +
                              object->position.y &&
                  (object->character_bottom * object->origin_scale) +
                          object->position.y - 0.1f <
                      water) {
                object->velocity.x = object->velocity.z = 0.0f;
              }
            }
          }
        }
      }

      if (object->player_active != 0 && VehicleArea == 0 &&
          (object->ground_flags & 2) != 0 && object->dead == 0 &&
          (object->character_data->model_flags & 0x40002000) == 0 &&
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
              object->floor_surface >= 0 && object->floor_surface < 32 &&
              (SurfaceTypes[object->floor_surface].flags & 1) != 0) {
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
          if (floor != 2000000.0f && object->collision_max_y > floor &&
              EShadowInfo() == 6 &&
              object->collision_min_y - EShadY < object->height * 2.0f) {
            object->f1280 = 0.75f;
          }
        }
        if (object->f1280 > 0.0f) {
          g_unk00aca208 = 1;
          if ((GAMECHAR(object)->flags13c & 0x4000000) != 0) {
            AddVariableShotDebrisEffectTimed5(
                ((Unk4208f0Debris *)WORLD->p138)->p08->ida50,
                &object->lower_position, NULL, &object->velocity, 0x19,
                FRAMETIME, &numtx_identity, 0, 0x4e20, 0);
          } else {
            object->f1280 = 0.0f;
          }
        }
      } else {
        object->f1280 = 0.0f;
      }

      if (!(object->pad->input_magnitude > 0.0f) &&
          object->character_context != 0x33 &&
          !(object->ground_flags != 0 && object->floor_surface >= 0 &&
            object->floor_surface < 32 &&
            (SurfaceTypes[object->floor_surface].f0 < 1.0f ||
             Cheats_CheckFlags(0x20000000) != 0)) &&
          AnimSpeedXZ((CHARACTERMODEL_s *)object->character_model,
                      CurrentAnim((ANIMPACKET_s *)&object->anim_packet), NULL,
                      NULL) == 0 &&
          (object->character_data->model_flags & 0x800) == 0) {
        movement_threshold =
            (GAMECHAR(object)->stop_speed * object->origin_scale);
      } else {
        movement_threshold = 0.0f;
      }

      f32 speed_sq = object->velocity.x * object->velocity.x +
                     object->velocity.y * object->velocity.y +
                     object->velocity.z * object->velocity.z;
      if ((object->flags_ef0 & 0x200) == 0 && object->flag1414_24 != 0 &&
          !special_path_endpoints && object->ai_path_target == NULL &&
          object->player_active == 0 && (object->flags130c & 0x40000000) == 0 &&
          object->jump_variant_state == 0 && object->character_context != 0 &&
          object->character_context != 0x1c && object->floor_surface != 8 &&
          (GameTimer.update_count >= 2 || (object->flags1f8 & 5) != 0) &&
          (object->ground_flags & 3) != 0 &&
          object->supporting_platform_id == -1 &&
          speed_sq <= movement_threshold * movement_threshold &&
          object->character_context != 0xf &&
          object->character_context != 0x68 &&
          object->character_context != 0xb &&
          !(g_unk00960578 != -1 &&
            (object->character_context == g_unk00960578 ||
             object->flag1418_14 != 0))) {
        object->flags1fc |= 4;
      } else {
        object->flags1fc &= ~4;
      }
      object->contact_count = 0;
      incoming_velocity = object->velocity;
      if ((object->flags1fc & 0x20) != 0 || (object->flags130c & 0x20) != 0 ||
          object->movement_spline_position.spline != NULL ||
          object->p15f4 != NULL ||
          (object->character_context == 0xf &&
           (object->context_phase == 1 || object->context_phase == 0)) ||
          (object->character_context == 0x68 && object->context_phase == 1) ||
          (object->character_context == 0x2c && object->context_phase == 0) ||
          (object->character_context == 0x47 &&
           object->action_movement_state == 1) ||
          (object->character_context == 0x51 && object->techno != NULL &&
           (((Unk4208f0Context9bc *)object->techno)->p78->b12 & 0x80) != 0)) {
        object->respawn_timer = 0.0f;
        object->flags130c |= 2;
        object->position.x += object->velocity.x * FRAMETIME;
        object->position.y += object->velocity.y * FRAMETIME;
        object->position.z += object->velocity.z * FRAMETIME;
        object->ground_flags = 0;
        object->supporting_platform_id = -1;
        object->contact_material[0] = 0;
      } else if (retain_floor || shadow_grounding ||
                 (((Unk4208f0Level *)WORLD->current_level)->flags & 0x10) !=
                     0) {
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
              test_position.y =
                  object->initial_position.y > object->collision_position.y
                      ? object->initial_position.y
                      : object->collision_position.y;
              object->floor_height = GameShadow(
                  obj, &test_position, g_unk009ca98c, terrain_mask | 0x1f);
            } else {
              object->floor_height =
                  GameShadow(obj, &object->collision_position, g_unk009ca98c,
                             terrain_mask | 0x1f);
            }
            object->supporting_platform_id = NewShadowOnPlatform();
            if (object->floor_height != 2000000.0f) {
              GetSurfaceInfo(obj, 1, object->floor_height);
            } else {
              GetSurfaceInfo(obj, 0, object->floor_height);
              FUN_00420680((char *)object);
            }
            object->flag1418_28 = FUN_005f9060((struct Unk5f9060View *)object);
            object->is_underwater =
                Obj_CheckSurfaceHeight((struct Obj005f8fb0 *)object);
            object->water_intersects =
                Unk_005f9000((struct Unk5f9000View *)object);
            if (object->supporting_platform_id == -1 &&
                object->ground_flags != 0 &&
                object->terrain_platform_id != -1) {
              object->supporting_platform_id = object->terrain_platform_id;
            }
          }
          floor = object->floor_height != 2000000.0f
                      ? object->floor_height + 0.001f
                      : 2000000.0f;
          bottom = object->character_bottom * object->origin_scale;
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
            object->contact_position.y = object->floor_height;
            object->contact_position.z = object->position.z;
            object->contact_material[0] = object->floor_surface;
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
          test_position.y = object->character_bottom * object->origin_scale +
                            object->position.y;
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
            if (VehicleArea != 0 &&
                (object->character_data->model_flags & 0x2000) != 0 &&
                GAMECHAR(object)->hover_height != 0.0f) {
              mode = 2;
            } else if (VehicleArea != 0 &&
                       object->pad->input_magnitude > 0.0f) {
              mode = 3;
            } else if (object->pad->input_magnitude > 0.0f &&
                       (object->character_context == -1 ||
                        (object->character_context == 0x74 &&
                         FUN_0062eed0((struct SMObjView2_s *)object) != 0))) {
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
              (object->character_data->model_flags & 0x800) != 0
                  ? 0.0f
                  : g_unk00936904);
          if ((object->ai_flags & 0x80) != 0) {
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
          if (object->character_context == 0 && object->p11b8 != NULL &&
              object->p11b8->platform_id != -1) {
            excluded_platforms[excluded_count++] = object->p11b8->platform_id;
          } else if (object->character_context == 0x58 &&
                     object->context_phase == 1 &&
                     ((Unk4208f0Blowup *)object->techno)->platform_id != -1 &&
                     (((Unk4208f0Blowup *)object->techno)->flagsa0 &
                      0x800000) != 0) {
            excluded_platforms[excluded_count++] =
                ((Unk4208f0Blowup *)object->techno)->platform_id;
          } else if (object->character_context == g_unk00960584 &&
                     object->context_phase == 0 && object->techno != NULL &&
                     ((Unk4208f0Blowup *)object->techno)->platform_id != -1) {
            excluded_platforms[excluded_count++] =
                ((Unk4208f0Blowup *)object->techno)->platform_id;
          }
          if (WORLD->char_platform_sys != NULL && VehicleArea == 0) {
            i32 player = object->player_active;
            if (!object->player_active || object->character_context == 0x3d ||
                object->takeover_source != NULL ||
                object->character_context == 0x3b ||
                (GAMECHAR(object)->flags13c & 0x8040) != 0) {
              for (i = 0;
                   i < ((Unk4208f0CharPlatformSys *)WORLD->char_platform_sys)
                           ->count;
                   i++) {
                Unk41f150Obj *platform_object =
                    ((Unk4208f0CharPlatformSys *)WORLD->char_platform_sys)
                        ->platforms[i]
                        .object;
                if (platform_object != NULL &&
                    ((object->flags_ef4 & 0x200000) == 0 || player)) {
                  excluded_platforms[excluded_count++] =
                      platform_object->platform_id;
                }
              }
            }
          }
          Unk4208f0Level *level = (Unk4208f0Level *)WORLD->current_level;
          if (level == g_unk009ca870 && (object->flags140c & 0x80000000) != 0) {
            FUN_00501bd0((struct Obj00501bd0 *)object, excluded_platforms,
                         &excluded_count);
          }
          for (i32 i = 0; i < excluded_count; i++) {
            PlatOnOff(excluded_platforms[i], 0);
          }

          if (object->character_context == 0x2b &&
              object->action_movement_state == 2 &&
              object->f988 != 2000000.0f) {
            NuVecAdd(&test_position, &test_position, &movement);
            object->lift_clear_state = 0;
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
          object->i8c4 = terrain_platform;
          if (object->contact_count != 0 && impact_count > 0) {
            *(Unk4208f0Impact *)&object->contact_position =
                impact_records[impact_count - 1];
            object->terrain_impact_speed =
                -NuVecDot(&object->contact_normal, &incoming_velocity);
          } else {
            object->contact_count = 0;
          }
          NuVecScale(&object->velocity, &movement, 1.0f / FRAMETIME);
          object->position.x = test_position.x;
          object->position.y =
              test_position.y - object->character_bottom * object->origin_scale;
          object->position.z = test_position.z;
          if (object->velocity.y == 0.0f && object->terrain_contact[0] == 0 &&
              object->terrain_contact[1] != 0 && object->ground_flags == 1) {
            object->terrain_contact[1] = 0;
            object->velocity.y = -0.01f;
          }

          if (object->dead == 0 && object->supporting_platform_id != -1) {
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
          if (object->dead == 0) {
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
                    : object->floor_height;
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
            f32 top = object->character_top * object->origin_scale +
                      object->position.y;
            f32 bottom = object->character_bottom * object->origin_scale +
                         object->position.y;
            if ((top - bottom) * 0.1f + bottom < floor) {
              f32 height = top - bottom;
              if (height + floor - top <= height + 0.01f) {
                f32 grounded_y =
                    floor - object->character_bottom * object->origin_scale;
                object->position.y = grounded_y;
              }
            }
          }
        }
        if ((object->flags1fc & 4) == 0) {
          object->floor_height = 2000000.0f;
          if (floor != 2000000.0f) {
            object->floor_height = floor;
            GetSurfaceInfo(obj, 1, floor);
          } else {
            GetSurfaceInfo(obj, 0, floor);
          }
          if (object->supporting_platform_id == -1 &&
              object->ground_flags != 0 && object->terrain_platform_id != -1) {
            object->supporting_platform_id = object->terrain_platform_id;
          }
          Unk41f150GameChar *character = GAMECHAR(object);
          if ((character->flags13c & 0x8000) == 0 &&
              object->reflection_height == 2000000.0f &&
              object->terrain_platform_id != -1) {
            f32 reflection = FindReflectionNoPlatforms(&object->position);
            if (reflection != 2000000.0f) {
              object->reflection_height = reflection;
              object->b15c3 = 2;
            }
          }
        }
      stopped_here:
        object->ground_flags = 0;
        if (object->lift_clear_state != 0) {
          object->ground_flags = 1;
        }
        if (GameObjectNearFloor(obj, 1.0f, NULL) != 0) {
          object->ground_flags |= 2;
        }
        if (object->ground_flags != 0) {
          object->flags_ef0 |= 0x20000000;
        }
      }

      if (object->ground_flags != 0 && entry_platform == -1 &&
          object->supporting_platform_id != -1 &&
          object->terrain_platform_id == object->supporting_platform_id &&
          entry_vertical_velocity < 0.0f) {
        if (WORLD->grabber_sys != NULL &&
            ((Unk4208f0Grabber *)WORLD->grabber_sys)->platform_id ==
                object->supporting_platform_id) {
          if (((Unk4208f0Grabber *)WORLD->grabber_sys)
                  ->platform_contact_timer <= 0.0f) {
            ((Unk4208f0Grabber *)WORLD->grabber_sys)->platform_contact_timer =
                0.25f;
          }
        } else {
          Unk41f150Obj *owner = (Unk41f150Obj *)CharPlatform_FindObjFromPlatID(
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
          object->terrain_platform_id == entry_platform) {
        if (WORLD->grabber_sys != NULL &&
            ((Unk4208f0Grabber *)WORLD->grabber_sys)->platform_id ==
                entry_platform) {
          if (((Unk4208f0Grabber *)WORLD->grabber_sys)
                  ->platform_contact_timer <= 0.0f) {
            ((Unk4208f0Grabber *)WORLD->grabber_sys)->platform_contact_timer =
                0.25f;
          }
        } else {
          Unk41f150Obj *owner = (Unk41f150Obj *)CharPlatform_FindObjFromPlatID(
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
           object->flag1418_14 != 0) &&
          !(object->f1534 > 0.0f) && (object->flags_ef0 & 0x4000000) == 0 &&
          object->ground_flags != 0 && object->previous_ground_flags == 0 &&
          entry_vertical_velocity < -1.0f) {
        FUN_0043eab0((struct Unk43eab0Obj *)object, 0, 0.0f);
        KillGameObject(obj, 2, 0);
      }

      if (object->dead != 0) {
        if (object->ground_flags != 0) {
          object->velocity.y = 0.0f;
          object->flags1fc |= 4;
        }
        if ((object->flags1fc & 4) == 0) {
          ApplyGravity(object, NULL, 0.0f, 0.0f, NULL);
        }
      } else {
        u32 held_buttons;
        u32 pressed_buttons;

        if (object->character_context == 0x2b) {
          if (object->action_movement_state == 2 &&
              object->player_active != 0) {
            GameAudio_PlaySfx(0xc7, &object->collision_position, 0, 0);
          }
          if (object->model_draw_result == 0 || object->turn_braking >= 5.0f ||
              (object->action_movement_state == 2 &&
               object->collision_max_y < object->f988) ||
              (object->action_movement_state != 2 &&
               object->ground_flags != 0) ||
              (object->action_movement_state == 3 &&
               object->contact_count != 0)) {
            if (object->model_draw_result != 0) {
              FUN_0043eab0((struct Unk43eab0Obj *)object, 0, 0.0f);
            }
            KillPlayer((GameObject_s *)object, 3, 1, NULL);
          }
        } else if ((object->flags1fc & 4) == 0 && g_unk00acafd0 == 0) {
          Unk4208f0Impact *impacts;
          i32 count;
          i32 i;

          if (impact_count == -1) {
            impacts = (Unk4208f0Impact *)&object->contact_position;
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
              (object->flags140c & 0x400000) == 0 && object->dead == 0 &&
              object->water_height != 2000000.0f &&
              (object->ground_layer == 3 || object->ground_layer == 5 ||
               ((object->character_data->model_flags & 0x2000) == 0 &&
                (GAMECHAR(object)->flags13c & 0x4000000) == 0)) &&
              NoLayerKill((GameObject_s *)object) == 0 &&
              object->character_context != 0x5d) {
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
                        object->collision_max_y > object->water_height &&
                        (object->player_active != 0 ||
                         (object->character_context != 0x47 &&
                          object->character_context != 0x46 &&
                          object->character_context != 0x6b &&
                          object->character_context != 0x6c)))) {
              sinking = 1;
            }
            if (!sinking) {
              if ((object->character_data->model_flags & 0x40) == 0 &&
                  object->ground_layer == 9 &&
                  object->collision_max_y < object->water_height) {
                if (BonusWinner == -1) {
                  i32 coins = FUN_0048df00((struct Unk0048df00Obj *)object, 2);
                  if (coins > 0) {
                    AddPickups(coins, 0, 0, 0, &object->upper_position, NULL,
                               2.0f, object->player_index, 1.0f, 2000000.0f,
                               NULL, 1, 0);
                  }
                }
                FUN_0043eab0((struct Unk43eab0Obj *)object, 1, 2.0f);
                KillPlayer((GameObject_s *)object, 3, 1, NULL);
              }
            } else {
              char *escape = object->doomed_escape_locator;
              if (escape != NULL && object->player_active == 0) {
                if ((object->flags_ef0 & 0x8000) != 0) {
                  ObjHitObj(NULL, obj, 1, 0, 0, 1);
                }
                if (object->dead == 0) {
                  StartBigJump(
                      obj, (nuvec_s *)(object->doomed_escape_locator + 0x10), 0,
                      1.0f, 1.0f, 0, 0);
                }
              } else {
                i32 deadly_surface = 0;
                i32 doom = 1;
                if (g_unk00936e34 != 0 && object->ground_layer == 6 &&
                    object->floor_surface >= 0 && object->floor_surface < 32 &&
                    MiniCutCam == 0) {
                  if ((SurfaceTypes[object->floor_surface].flags & 1) != 0) {
                    deadly_surface = 1;
                  } else {
                    if (object->flicker_time <= 0.0f) {
                      ObjHitObj(NULL, obj, 1, 0, 0, 1);
                    }
                    doom = 0;
                  }
                }
                if (doom) {
                  FUN_00638560((char *)object);
                  Player_ClearContext(obj, 1);
                  object->context_animation = 5;
                  if (object->character_context != -1 &&
                      object->character_model
                              ->animations[object->requested_animation] !=
                          NULL) {
                    object->context_animation = object->requested_animation;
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
                      NewBuzz(PAD_BOUND(object), 0.1f, 0);
                    } else {
                      object->action_movement_state = 1;
                    }
                  }
                  object->turn_braking = 0.0f;
                  if (PlayDoomedSfx(obj) == 0) {
                    PlayDieSfx(obj);
                  }
                  LoseHitPoints(obj, object->current_hp);
                  if (object->player_active != 0) {
                    Unk41f150Coins *packet = object->coin_packet;
                    if (packet != NULL && packet->coins > 0 &&
                        BonusWinner == -1) {
                      i32 coins =
                          FUN_0048df00((struct Unk0048df00Obj *)object, 2);
                      if (coins > 0) {
                        AddPickups(
                            coins, 0, 0, 0, &object->collision_position, NULL,
                            2.0f, object->player_index, 1.0f,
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
              object->dead == 0 &&
              (VehicleArea == 0 || object->player_active != 0) &&
              (object->flags_ef0 & 0x400000) != 0 &&
              (object->flags140c & 0x400000) == 0 &&
              !(object->character_context == 0x2b &&
                object->action_movement_state == 2) &&
              object->character_context != 0x5d) {
            if (object->contact_count != 0 && object->ground_layer != 6) {
              for (i = 0; i < count; i++) {
                i32 surface = impacts[i].material[0];
                nuvec_s *normal = &impacts[i].normal;
                if ((u32)surface <= 31) {
                  if (((object->character_data->model_flags & 0x2000) != 0 ||
                       (GAMECHAR(object)->flags13c & 0x4000000) != 0) &&
                      object->ground_layer == 6) {
                    break;
                  }
                  if ((SurfaceTypes[surface].flags & 0x80) != 0) {
                    NewRumble(PAD_BOUND(object), 0.6f, 0);
                    NewBuzz(PAD_BOUND(object), 0.1f, 0);
                    if (object->shield_scale != 1.0f &&
                        CannotKill((struct Obj005dfb50 *)object) == 0) {
                      ObjHitObj(NULL, obj, 1, 0, 0, 1);
                    }
                    break;
                  }
                  if (FUN_00420770(surface, (char *)object, &normal->x) != 0) {
                    break;
                  }
                  if ((SurfaceTypes[surface].flags & 0x80) != 0) {
                    NewRumble(PAD_BOUND(object), 0.6f, 0);
                    NewBuzz(PAD_BOUND(object), 0.1f, 0);
                    if (object->shield_scale != 1.0f &&
                        CannotKill((struct Obj005dfb50 *)object) == 0) {
                      ObjHitObj(NULL, obj, 1, 0, 0, 1);
                    }
                    break;
                  }
                }
              }
            } else if ((object->ground_flags & 2) != 0) {
              i32 surface = object->floor_surface;
              if ((u32)surface <= 31) {
                FUN_00420770(surface, (char *)object,
                             &object->surface_normal.x);
              }
            }
          }
          object->flag1418_28 = FUN_005f9060((struct Unk5f9060View *)object);
          object->is_underwater =
              Obj_CheckSurfaceHeight((struct Obj005f8fb0 *)object);
          object->water_intersects =
              Unk_005f9000((struct Unk5f9000View *)object);
        }

        if ((object->flags1418 & 0x10000000) != 0 && entry_surface_flag == 0) {
          FUN_005f9090((struct Unk5f9090View *)object, 0);
        } else if (object->water_intersects != 0 &&
                   entry_intersects_water == 0 && entry_underwater == 0) {
          i32 splash = object->character_context == 0 ||
                       object->character_context == 0x1f ||
                       (CTX_FLAGS(object) & 4) != 0 ||
                       object->character_context == 0xe ||
                       object->character_context == 0xd;
          if (!splash) {
            i32 animation = CurrentAnim((ANIMPACKET_s *)&object->anim_packet);
            splash = animation == 5 || animation == 0x28 || animation == 0x4b ||
                     animation == 0x4c;
          }
          if (splash) {
            FUN_00439bf0((struct SplashObjView *)object,
                         &object->collision_position, 0);
          }
        }
        if (object->model_draw_result != 0 &&
            object->character_context != 0x2c &&
            object->character_context != 0x40) {
          GameObjectRotation((struct RotationObject *)object, 2);
        }

        held_buttons = object->pad->buttons_held;
        pressed_buttons = object->pad->buttons_pressed;
        if (object->player_active != 0 && (object->flags1fc & 0x100) == 0 &&
            (entry_menu_id != -1 || MiniCutCam == 2)) {
          object->pad->buttons_held = 0;
          object->pad->buttons_pressed = 0;
        }
        Tag_Check(obj);
        FUN_004b8eb0(obj);
        object->character_data->move_fn(obj);
        FUN_004d9290((GameObject_s *)object);
        if ((object->character_data->model_flags & 0x200000) == 0) {
          FUN_005d2c50((char *)object);
        }
        object->pad->buttons_held = held_buttons;
        object->pad->buttons_pressed = pressed_buttons;
      }

      if ((object->flags140c & 0x400000) == 0 &&
          (Unk4208f0Terrain *)CurTerr != NULL && object->dead == 0 &&
          (((Unk4208f0Level *)WORLD->current_level)->flags & 0xe0) == 0 &&
          object->position.y <
              ((Unk4208f0Terrain *)CurTerr)->minimum_height - 5.0f) {
        char *escape = object->doomed_escape_locator;
        if (escape != NULL && object->player_active == 0) {
          if ((object->flags_ef0 & 0x8000) != 0) {
            ObjHitObj(NULL, obj, 1, 0, 0, 1);
          }
          if (object->dead == 0) {
            StartBigJump(obj, (nuvec_s *)(object->doomed_escape_locator + 0x10),
                         0, 1.0f, 1.0f, 0, 0);
          }
        } else {
          if (object->model_draw_result != 0) {
            FUN_0043eab0((struct Unk43eab0Obj *)object, 0, 0.0f);
          }
          KillPlayer((GameObject_s *)object, 3, 1, NULL);
        }
      }
    }
  }

  entry_pad->flags5a &= ~0x16;
  object->i11bc = 0;
  entry_pad->operator_data = NULL;
  NuVecSinCosScale(object->facing_direction, 1.0f, object->movement_angle);
}

// GLOBAL: LEGOBATMAN 0x00960528
extern i32 LEGOCONTEXT_SPECIALMOVE;
// GLOBAL: LEGOBATMAN 0x0096052c
extern i32 g_unk0096052c;
// GLOBAL: LEGOBATMAN 0x00936f10
extern CHEAT_s g_unk00936f10[71];
// GLOBAL: LEGOBATMAN 0x00961714
extern f32 g_unk00961714;
// GLOBAL: LEGOBATMAN 0x00961914
extern i16 g_unk00961914;
// GLOBAL: LEGOBATMAN 0x00961918
extern i16 g_unk00961918;
// GLOBAL: LEGOBATMAN 0x0096191c
extern i16 g_unk0096191c;
// GLOBAL: LEGOBATMAN 0x00961920
extern i16 g_unk00961920;
// GLOBAL: LEGOBATMAN 0x009619a4
extern i16 ClimbOverride;
// GLOBAL: LEGOBATMAN 0x0096560c
extern f32 g_unk0096560c;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
void FUN_00423780(char *obj, i32 a);
f32 GizBuildItMul(GameObject_s *obj);
f32 GizDig_GetSpeed(struct DigObjView *obj);
f32 FUN_0062f230(char *obj);
i32 Cheat_IsOn(CHEAT_s *cheat);
i32 FUN_005a7970(struct Unk5a7970Obj *obj, i32 anim, f32 *out);
void UpdateAnimPacket(struct CHARACTER_MODEL_LAYERS *model,
                      ANIMPACKET_s *packet, f32 frame_step, f32 movement_speed,
                      f32 blend_step, f32 backwards_multiplier);
void FUN_005f4e00(GameObject_s *obj);
void FUN_0063a020(GameObject_s *obj);
void AddFootSteps(struct HeadObj *object);
extern "C" i32 FUN_0073c990(f32 v);
extern "C" float NuAnimEndFrame(void *animation_data);

// GLOBAL: LEGOBATMAN 0x00961b20
extern i16 g_unk00961b20;
// GLOBAL: LEGOBATMAN 0x00961b24
extern i16 g_unk00961b24;
struct Unk423780Mid {
  i32 pad0[2];
  char *f8;
};
struct Unk5f1330Mid *PlayerItems_CurrentItem(struct Unk5f1330Obj *p);

#define UNK423780_TBL (*(i32 **)(*(char **)(obj + 0x50) + 0xc))
static __inline void Set423780(char *obj, i16 *slot, i16 v) {
  if (v != -1 && UNK423780_TBL[v] != 0) {
    *slot = v;
  }
}
#define UNK423780_SET(slot, off)                                               \
  Set423780(obj, (i16 *)(obj + (slot)), *(u16 *)(mid->f8 + (off)));

// FUNCTION: LEGOBATMAN 0x00423780
void FUN_00423780(char *obj, i32 flag) {
  *(i16 *)(obj + 0x162c) = 1;
  *(i16 *)(obj + 0x162e) = 4;
  *(i16 *)(obj + 0x1630) = 0;
  *(i16 *)(obj + 0x1632) = 3;
  *(i16 *)(obj + 0x1634) = 0x10;
  *(i16 *)(obj + 0x1636) = 0x11;
  *(i16 *)(obj + 0x1638) = 0x16;
  *(i16 *)(obj + 0x1640) = 6;
  *(i16 *)(obj + 0x1642) = 7;
  *(i16 *)(obj + 0x163a) = 0x5c;
  *(i16 *)(obj + 0x163c) = 0x5a;
  *(i16 *)(obj + 0x163e) = 0x5b;
  if (*(u32 *)(obj + 0x1418) & 0x20000) {
    char *p50 = *(char **)(obj + 0x50);
    i16 v = g_unk00961b20;
    if ((*(i32 **)(p50 + 0xc))[v] != 0) {
      *(i16 *)(obj + 0x162c) = v;
    }
    v = g_unk00961b24;
    if ((*(i32 **)(p50 + 0xc))[v] != 0) {
      *(i16 *)(obj + 0x1630) = v;
      *(i16 *)(obj + 0x162e) = g_unk00961b24;
      *(i16 *)(obj + 0x1632) = g_unk00961b24;
    }
  }
  if (flag != 0) {
    return;
  }
  Unk423780Mid *mid =
      (Unk423780Mid *)PlayerItems_CurrentItem((struct Unk5f1330Obj *)obj);
  if (mid != NULL) {
    UNK423780_SET(0x162c, 0xce)
    UNK423780_SET(0x162e, 0xe0)
    UNK423780_SET(0x1630, 0xde)
    UNK423780_SET(0x1632, 0xdc)
    UNK423780_SET(0x1640, 0xe2)
    UNK423780_SET(0x1642, 0xe4)
    UNK423780_SET(0x1634, 0xd0)
    UNK423780_SET(0x1636, 0xd2)
    UNK423780_SET(0x1638, 0xd4)
    UNK423780_SET(0x163a, 0xd6)
    UNK423780_SET(0x163c, 0xd8)
    UNK423780_SET(0x163e, 0xda)
  }
  char *h1148 = *(char **)(obj + 0x1148);
  if (h1148 != NULL && *(u8 *)(h1148 + 0x189) != 0) {
    *(i16 *)(obj + 0x162c) = 0x97;
    if (*(u8 *)(obj + 0x9db) == 0x6b && UNK423780_TBL[0x57c / 4] != 0) {
      *(i16 *)(obj + 0x162c) = 0xbb;
    } else if (*(u8 *)(obj + 0x9db) == 0x6e && UNK423780_TBL[0x590 / 4] != 0) {
      *(i16 *)(obj + 0x162c) = 0x88;
    }
  } else {
    i32 *p = UNK423780_TBL;
    i32 v4 = p[1];
    if (v4 != 0 && p[0x64 / 4] == 0) {
      *(i16 *)(obj + 0x162c) = 1;
    } else if (p[0x64 / 4] != 0 && v4 == 0) {
      *(i16 *)(obj + 0x162c) = 0x19;
    } else if (((*(u32 *)(obj + 0x130c) & 0x80000) ||
                *(u8 *)(obj + 0x131d) == 1) &&
               p[0x64 / 4] != 0) {
      *(i16 *)(obj + 0x162c) = 0x19;
    }
  }
  if (*(f32 *)(obj + 0x11d8) == 1.0f || *(u8 *)(obj + 0x131d) == 1) {
    if (UNK423780_TBL[0xfc / 4] != 0) {
      *(i16 *)(obj + 0x162e) = 0x3f;
    }
  }
#define tp (&UNK423780_TBL) // re-derive the table per use, as the original does
  if ((*(f32 *)(obj + 0x11d8) == 1.0f || *(u8 *)(obj + 0x131d) == 1) &&
      (*tp)[0x100 / 4] != 0) {
    *(i16 *)(obj + 0x1630) = 0x40;
  } else if ((*tp)[0x140 / 4] != 0 && (*(u32 *)(obj + 0x1410) & 0x40000)) {
    *(i16 *)(obj + 0x1630) = 0x50;
  }
  if ((*(f32 *)(obj + 0x11d8) == 1.0f || *(u8 *)(obj + 0x131d) == 1) &&
      (*tp)[0x5c / 4] != 0) {
    *(i16 *)(obj + 0x1632) = 0x17;
  }
  if (*(u32 *)(obj + 0x1418) & 0x800) {
    if ((*tp)[0x560 / 4] != 0) {
      *(i16 *)(obj + 0x162c) = 0x158;
    }
    if ((*tp)[0x56c / 4] != 0) {
      *(i16 *)(obj + 0x162e) = 0x15b;
    }
    if ((*tp)[0x558 / 4] != 0) {
      *(i16 *)(obj + 0x1630) = 0x156;
    }
    if ((*tp)[0x55c / 4] != 0) {
      *(i16 *)(obj + 0x1632) = 0x157;
    }
  } else {
    char *h1144 = *(char **)(obj + 0x1144);
    if (h1144 == NULL) {
      return;
    }
    u32 t = *(u32 *)(h1144 + 0x14);
    if (t & 0x10) {
      if ((*tp)[0x5b0 / 4] != 0) {
        *(i16 *)(obj + 0x162e) = 0x16c;
      }
      if ((*tp)[0x5b4 / 4] != 0) {
        *(i16 *)(obj + 0x1630) = 0x16d;
      }
      if ((*tp)[0x5b8 / 4] != 0) {
        *(i16 *)(obj + 0x1632) = 0x16e;
      }
      if ((*tp)[0x5bc / 4] != 0) {
        *(i16 *)(obj + 0x1640) = 0x16f;
      }
      if ((*tp)[0x5c0 / 4] != 0) {
        *(i16 *)(obj + 0x1642) = 0x170;
      }
    } else if (t & 0x40) {
      if (*(u8 *)(obj + 0x9db) == 0x43 && *(u8 *)(obj + 0x9dd) == 5) {
        return;
      }
      if ((*tp)[0x31c / 4] != 0) {
        *(i16 *)(obj + 0x162e) = 0xc7;
      }
      if ((*tp)[0x320 / 4] != 0) {
        *(i16 *)(obj + 0x1630) = 0xc8;
      }
      if ((*tp)[0x324 / 4] != 0) {
        *(i16 *)(obj + 0x1632) = 0xc9;
      }
      if ((*tp)[0x328 / 4] != 0) {
        *(i16 *)(obj + 0x1640) = 0xca;
      }
      if ((*tp)[0x32c / 4] != 0) {
        *(i16 *)(obj + 0x1642) = 0xcb;
      }
    } else if (t & 0x80) {
      if ((*tp)[0x60c / 4] != 0) {
        *(i16 *)(obj + 0x162c) = 0x183;
      }
      if ((*tp)[0x610 / 4] != 0) {
        *(i16 *)(obj + 0x162e) = 0x184;
      }
      if ((*tp)[0x614 / 4] != 0) {
        *(i16 *)(obj + 0x1630) = 0x185;
      }
      if ((*tp)[0x618 / 4] != 0) {
        *(i16 *)(obj + 0x1632) = 0x186;
      }
      if ((*tp)[0x61c / 4] != 0) {
        *(i16 *)(obj + 0x1640) = 0x187;
      }
      if ((*tp)[0x620 / 4] != 0) {
        *(i16 *)(obj + 0x1642) = 0x188;
      }
    } else if (t & 8) {
      if ((*tp)[0x5cc / 4] != 0) {
        *(i16 *)(obj + 0x162c) = 0x173;
      }
      if ((*tp)[0x5d0 / 4] != 0) {
        *(i16 *)(obj + 0x162e) = 0x174;
      }
      if ((*tp)[0x5d4 / 4] != 0) {
        *(i16 *)(obj + 0x1630) = 0x175;
      }
      if ((*tp)[0x5d8 / 4] != 0) {
        *(i16 *)(obj + 0x1632) = 0x176;
      }
      if ((*tp)[0x5dc / 4] != 0) {
        *(i16 *)(obj + 0x1640) = 0x177;
      }
      if ((*tp)[0x5e0 / 4] != 0) {
        *(i16 *)(obj + 0x1642) = 0x178;
      }
    } else if (t & 4) {
      if ((*tp)[0x5ec / 4] != 0) {
        *(i16 *)(obj + 0x162c) = 0x17b;
      }
      if ((*tp)[0x5f0 / 4] != 0) {
        *(i16 *)(obj + 0x162e) = 0x17c;
      }
      if ((*tp)[0x5f4 / 4] != 0) {
        *(i16 *)(obj + 0x1630) = 0x17d;
      }
      if ((*tp)[0x5f8 / 4] != 0) {
        *(i16 *)(obj + 0x1632) = 0x17e;
      }
      if ((*tp)[0x5fc / 4] != 0) {
        *(i16 *)(obj + 0x1640) = 0x17f;
      }
      if ((*tp)[0x600 / 4] != 0) {
        *(i16 *)(obj + 0x1642) = 0x180;
      }
    } else if (t & 2) {
      if ((*tp)[0x628 / 4] != 0) {
        *(i16 *)(obj + 0x1640) = 0x18a;
      }
      if ((*tp)[0x62c / 4] != 0) {
        *(i16 *)(obj + 0x1642) = 0x18b;
      }
    }
  }
}
#undef tp
#undef UNK423780_TBL
#undef UNK423780_SET

struct Unk00424090Flags {
  u32 low : 15;
  u32 parity : 1;
};

// FUNCTION: LEGOBATMAN 0x00424090
void FUN_00424090(char *obj) {
  f32 v18 = 1.0f;
  char *ch = *(char **)(obj + 0x112c);
  if (g_unk00960578 != -1) {
    if (*(i8 *)(obj + 0x9db) == g_unk00960578)
      return;
    if (*(u32 *)(obj + 0x1418) & 0x4000)
      return;
  }
  FUN_00423780(obj, 0);
  u16 a = *(u16 *)(obj + 0x3e);
  u16 b = *(u16 *)(obj + 0xa16);
  char *anim = *(char **)(obj + 0x50);
  *(u16 *)(obj + 0x40) = a;
  *(u16 *)(obj + 0xa18) = b;
  if (!(*(u32 *)(obj + 0x1f8) & 0x40000))
    (*(void (**)(char *))(*(char **)(obj + 0x54) + 0x1c))(obj);
  u16 t = *(u16 *)(obj + 0x3b6);
  if (t != 0xffff && ((t == 0x1a3 && *(u8 *)(obj + 0x9db) != 0x1c) ||
                      *(u16 *)(obj + 0x42) == t))
    *(u16 *)(obj + 0x42) = *(u16 *)(obj + 0x3b8);
  if (anim == 0)
    return;
  u8 cl = *(u8 *)(obj + 0x257);
  if (cl != 0 && *(f32 *)(obj + 0x1540) == 0.0f)
    return;
  if (cl == 1)
    return;
  f32 sign = 1.0f;
  if (*(u32 *)(obj + 0x1410) & 0x40000)
    sign = -1.0f;
  f32 s10;
  if ((*(void ***)(*(char **)(obj + 0x50) + 0xc))[*(i16 *)(obj + 0x162c)] ==
      0) {
    char *c24 = *(char **)(*(char **)(obj + 0x54) + 0x24);
    if (*(u32 *)(c24 + 0x13c) & 0x100000) {
      s10 = *(f32 *)(obj + 0x146c) * *(f32 *)(obj + 0x70) +
            *(f32 *)(obj + 0x1464) * *(f32 *)(obj + 0x68);
      if (s10 < 0.0f)
        s10 = 0.0f;
    } else {
      s10 = *(f32 *)(ch + 0x28);
    }
  } else if (*(u8 *)(obj + 0x9db) == 0x4b) {
    s10 = *(f32 *)(ch + 0x28);
  } else {
    s10 = *(f32 *)(ch + 0x34);
  }
  u8 mode = *(u8 *)(obj + 0x9db);
  f32 m;
  if (mode == 0x2d && *(i32 *)(obj + 0x9bc) != 0) {
    m = GizBuildItMul((GameObject_s *)obj);
  } else if (*(u8 *)(obj + 0x9db) == 0x64 && *(i32 *)(obj + 0x9bc) != 0) {
    m = GizDig_GetSpeed((struct DigObjView *)obj);
  } else if (((i8)mode == LEGOCONTEXT_SPECIALMOVE ||
              (i8)mode == g_unk0096052c) &&
             *(u8 *)(obj + 0x9de) != 0) {
    m = FUN_0062f230(obj);
  } else if (mode == 0x43 && *(u8 *)(obj + 0x9dd) == 5 &&
             Cheat_IsOn(&g_unk00936f10[CHEAT_MAGNETMOVE]) &&
             *(u16 *)(obj + 0x9d0) != 0xffff &&
             (*(u16 *)(obj + 0x9d0) == (u16)g_unk00961914 ||
              *(u16 *)(obj + 0x9d0) == (u16)g_unk00961918 ||
              *(u16 *)(obj + 0x9d0) == (u16)g_unk0096191c ||
              *(u16 *)(obj + 0x9d0) == (u16)g_unk00961920 ||
              *(u16 *)(obj + 0x9d0) == (u16)ClimbOverride)) {
    m = g_unk00961714;
  } else if (*(u8 *)(obj + 0x9db) == 0x4e &&
             Cheat_IsOn(&g_unk00936f10[CHEAT_MAGNETMOVE]) &&
             *(u8 *)(obj + 0x9dd) == 5 &&
             (*(u16 *)(obj + 0x9d0) == 0xc6 || *(u16 *)(obj + 0x9d0) == 0xc8)) {
    m = g_unk00961714;
  } else {
    if (FUN_005a7970((struct Unk5a7970Obj *)obj, 0xe2, &m) == 0)
      m = 1.0f;
  }
  if ((*(u32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x14c) & 0x80000) &&
      *(i32 *)(obj + 0x1158) == 0)
    m = 0.0f;
  f32 big = FRAMETIME * 30.0 * m;
  f32 small = FRAMETIME * m;
  if ((*(u32 *)(obj + 0x1418) & 0x20000) && *(u8 *)(obj + 0x9db) == 0x26)
    v18 = g_unk0096560c;
  UpdateAnimPacket((struct CHARACTER_MODEL_LAYERS *)anim,
                   (ANIMPACKET_s *)(obj + 8), big * v18, s10 * sign, small,
                   *(f32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0xb4));
  if (*(u8 *)(obj + 0x38) & 4) {
    f32 *p = 0;
    if (*(u8 *)(obj + 0x39) != 0) {
      if (*(u16 *)(obj + 0x3c) == 0x5f)
        p = (f32 *)(obj + 0x1c);
    } else if (*(u16 *)(obj + 0x3e) == 0x5f) {
      p = (f32 *)(obj + 8);
    }
    if (p != 0) {
      f32 dur = AnimDuration(*(i16 *)(obj + 0x15b0), 0x5f, 0.0f, 0.0f, 0);
      i32 n = (i32)(dur / (f64)0.3f);
      if (NuFmod(dur, 3.0f) > 0.15f)
        n++;
      i32 idx = qrand() / (0xffff / n + 1);
      f32 lim =
          *(i8 *)(*(char **)(*(char **)(*(char **)(obj + 0x50) + 8) + 0x17c) +
                  0xe) *
              0.3f * idx +
          1.0f;
      if ((f64)lim <
          NuAnimEndFrame(
              *(void **)(*(char **)(*(char **)(obj + 0x50) + 0xc) + 0x17c)))
        *p = lim;
      ((Unk00424090Flags *)(obj + 0x130c))->parity = idx;
    }
  }
  FUN_005f4e00((GameObject_s *)obj);
  FUN_0063a020((GameObject_s *)obj);
  AddFootSteps((struct HeadObj *)obj);
}

static __forceinline void Set_00424630(i32 *out, char *obj, i32 x, i32 y) {
  out[1] = x;
  out[2] = y;
  if (*(u32 *)(obj + 0x130c) & 0x200000)
    out[3] = y;
}

// FUNCTION: LEGOBATMAN 0x00424630
static __declspec(noinline) void FUN_00424630(char *obj, i32 a, i32 *out, i32 b,
                                              i32 c, i32 d, i32 *out2) {
  if (a == 0 && b == 0 && c == 0 && d == 0)
    return;
  *out2 = 0xc;
  *out = 0xc;
  if (a != 0) {
    if (*(u8 *)(obj + 0x257) != 0)
      return;
    Set_00424630(out, obj, 0x5a, 0x5b);
  } else if (b != 0) {
    if (*(u8 *)(obj + 0x257) != 0)
      return;
    Set_00424630(out, obj, 0x5c, 0x5d);
  } else if (c != 0) {
    if (*(u8 *)(obj + 0x257) != 0)
      return;
    Set_00424630(out, obj, 0x5e, 0x5f);
  } else {
    if (d == 0 || *(u8 *)(obj + 0x257) != 0)
      return;
    Set_00424630(out, obj, 0x60, 0x61);
  }
}

struct AnimModelView {
  char pad0[0xc];
  void **anims;
};
struct AnimObjView {
  char pad0[0x50];
  AnimModelView *model;
};
extern "C" float NuAnimEndFrame(void *animation_data);

struct Unk424a20Ch {
  char pad0[0x213];
  signed char f213;
  char pad214[0x227 - 0x214];
  u8 f227;
};
struct Unk424a20Pl {
  char pad0[0x24];
  Unk424a20Ch *f24;
};
struct Unk424a20Obj {
  char pad0[0x50];
  char *f50;
  Unk424a20Pl *f54;
  char pad58[0x80 - 0x58];
  nuvec_s f80;
  char pad8c[0xbc8 - 0x8c];
  numtx_s fbc8[1];
  char pad_after[0x11cc - 0xbc8 - sizeof(numtx_s)];
  f32 f11cc;
  f32 f11d0;
  char pad11d4[0x1321 - 0x11d4];
  u8 f1321;
  char pad1322[0x1548 - 0x1322];
  f32 f1548;
  char pad154c[0x15c3 - 0x154c];
  u8 f15c3;
};
struct Unk424a20Pw {
  char pad0[0xd0];
  f32 fd0;
};
struct Unk424a20World {
  char pad0[0x12c];
  Unk424a20Pw *f12c;
};
i32 Draw3DObjectMtx(WORLDINFO_s *world, i32 object_index, numtx_s *mtx);
i32 MatrixReflection(numtx_s *matrix, i32 axis, f32 plane, f32 override_plane,
                     numtx_s *out);
extern "C" void NuRndrStartReflectionRender(i32 value);
extern "C" void NuRndrEndReflectionRender(void);

// GLOBAL: LEGOBATMAN 0x00962144
extern i32 g_unk00962144;
// GLOBAL: LEGOBATMAN 0x00965868
extern f32 g_unk00965868;
// GLOBAL: LEGOBATMAN 0x0096586c
extern f32 g_unk0096586c;
// GLOBAL: LEGOBATMAN 0x00965870
extern f32 g_unk00965870;
// GLOBAL: LEGOBATMAN 0x00ac9ffc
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

// FUNCTION: LEGOBATMAN 0x00424710
i32 Unk_00424710(void) { return 0; }

// Draws the objects in a game object's effect list (register convention:
// the owner is in edi).
// FUNCTION: LEGOBATMAN 0x00424720
static __declspec(noinline) void FUN_00424720(char *obj) {
  if (g_unk00962144 != 0) {
    NULISTHDR *list = (NULISTHDR *)(obj + 0xb18);
    for (char *n = (char *)NuListGetHead(list); n != 0;
         n = (char *)NuListGetNext(list, (NULISTLNK *)n)) {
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
        if (PulsePeriod_00424720(n, &period)) {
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
                              At<u32>(obj, 0x1584), (numtx_s *)rotation,
                              translation, 1.0f, At<f32>(n, 0x1c), 1,
                              (numtx_s *)&out);
        if (g_unkac9ffc != 0) {
          g_unkac9ffc(obj, &out, At<char *>(n, 8), At<f32>(n, 0x20));
        }
        if (pulse != 0) {
          FUN_0063e9b0(obj);
        }
        if ((At<u64>(At<char *>(n, 8), 0x30) & 1) != 0 &&
            At<u8>(n, 0x26) == 2) {
          NuVecMtxTransform((nuvec_s *)(obj + 0xb2c),
                            (nuvec_s *)(At<char *>(n, 8) + 0x50),
                            (numtx_s *)&out);
        }
      }
    }
  }
}

void Unk_Caller_00424720(char *obj) { FUN_00424720(obj); }
// FUNCTION: LEGOBATMAN 0x00424a20
static __declspec(noinline) void FUN_00424a20(Unk424a20Obj *obj, i32 reflect) {
  Unk424a20Ch *ch = obj->f54->f24;
  i32 idx = ch->f213;
  nuvec_s s;
  if (obj->f1321 == 0 && ch->f227 > 0 && obj->f11d0 > 0.0f) {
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
  if (idx != -1 && *(i32 *)(obj->f50 + idx * 4 + 0x14) != 0)
    NuMtxTranslate(&m, (nuvec_s *)&obj->fbc8[idx]);
  else
    NuMtxTranslate(&m, &obj->f80);
  Draw3DObjectMtx(0, obj->f11d0 > 0.0f ? 0x65 : 0x64, &m);
  if (reflect != 0) {
    numtx_s r;
    if (MatrixReflection(&m, obj->f15c3, obj->f1548,
                         ((Unk424a20World *)WORLD)->f12c->fd0, &r) != 0) {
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
// FUNCTION: LEGOBATMAN 0x00424bf0
static void FUN_00424bf0(GameObject_s *obj, i32 reflect) {
  f32 *noise_scale = &At<f32>(obj, 0x1258);
  i32 locator;
  i32 effect_index;
  if (WORLD->lev_objs[0x66].active != 0 && WORLD->lev_objs[0x67].active != 0) {
    effect_index = 0;
    for (locator = 0; locator < 20; ++locator) {
      f32 ratio;
      nuvec_s scaling;
      numtx_s matrix;
      numtx_s reflected;
      i32 first;
      i32 second;
      if ((At<u32>(obj->p54->p24, 0x178) & (1u << locator)) == 0 ||
          *(i32 *)(At<char *>(obj, 0x50) + 0x14 + locator * 4) == 0) {
        continue;
      }
      ratio =
          (f32)((f64)((Unk424bf0Noise *)obj)->noise[effect_index++] / 255.0);
      scaling.x = (f32)(((f64)ratio - 0.5) * 0.5 * *noise_scale + *noise_scale);
      if (scaling.x <= 0.0f) {
        continue;
      }
      scaling.x *= At<f32>(obj->p54->p24, 0x138);
      scaling.y = scaling.z = scaling.x;
      matrix = At<numtx_s>(obj, 0xb98 + locator * 0x40);
      NuMtxPreScale(&matrix, &scaling);
      Draw3DObjectMtx(0, 0x66, &matrix);
      Draw3DObjectMtx(0, 0x67, &matrix);
      if (reflect != 0 &&
          MatrixReflection(&matrix, At<u8>(obj, 0x15c3), At<f32>(obj, 0x1548),
                           ((Unk424a20World *)WORLD)->f12c->fd0,
                           &reflected) != 0) {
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
// FUNCTION: LEGOBATMAN 0x00424e90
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
  NuSpecialDrawAt((nuhspecial_s *)&WORLD->lev_objs[model], &matrix);
  reflection_model = LevelObject_GetReflection(model);
  if (reflection_model != -1 && WORLD->lev_objs[reflection_model].active != 0 &&
      reflect != 0 &&
      MatrixReflection(&matrix, At<u8>(obj, 0x15c3), At<f32>(obj, 0x1548),
                       ((Unk424a20World *)WORLD)->f12c->fd0, &reflected) != 0) {
    NuRndrStartReflectionRender(0);
    NuSpecialDrawAt((nuhspecial_s *)&WORLD->lev_objs[reflection_model],
                    &reflected);
    NuRndrEndReflectionRender();
  }
}

// ParaphernaliaPlace
// FUNCTION: LEGOBATMAN 0x004251d0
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
      AnimPlaying((ANIMPACKET_s *)((char *)obj + 8), At<i16>(obj, 0x9d0), 1, 0);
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
    NuVecNorm((nuvec_s *)&matrix.m00, (nuvec_s *)&matrix.m00);
    NuVecNorm((nuvec_s *)&matrix.m10, (nuvec_s *)&matrix.m10);
    NuVecNorm((nuvec_s *)&matrix.m20, (nuvec_s *)&matrix.m20);
  }
  if (model == 0xd3) {
    NuMtxPreRotateY(&matrix, At<u16>(obj, 0x9ca));
  }
  NuMtxPreScale(&matrix, &scaling);
  NuSpecialDrawAt((nuhspecial_s *)&WORLD->lev_objs[model], &matrix);
  if (extra_model != -1 && WORLD->lev_objs[extra_model].active != 0) {
    NuSpecialDrawAt((nuhspecial_s *)&WORLD->lev_objs[extra_model], &matrix);
  }
  if (reflect != 0 &&
      MatrixReflection(&matrix, At<u8>(obj, 0x15c3), At<f32>(obj, 0x1548),
                       ((Unk424a20World *)WORLD)->f12c->fd0, &reflected) != 0) {
    NuSpecialDrawAt((nuhspecial_s *)&WORLD->lev_objs[model], &reflected);
    if (extra_model != -1 && WORLD->lev_objs[extra_model].active != 0) {
      NuSpecialDrawAt((nuhspecial_s *)&WORLD->lev_objs[extra_model], &matrix);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00425560
static __declspec(noinline) i32 AnimFrameFraction_00425560(AnimObjView *obj,
                                                           i32 anim, f32 *out) {
  f32 *cur = AnimPlaying((ANIMPACKET_s *)((char *)obj + 8), anim, 1, 1);
  f32 end;
  f32 start;
  f32 last;
  if (cur == 0) {
    return 0;
  }
  end = NuAnimEndFrame(obj->model->anims[anim]);
  start = AnimListFrame((CHARACTERMODEL_s *)obj->model, anim, 0);
  if (start < 1.0f) {
    return 0;
  }
  last = AnimListFrame((CHARACTERMODEL_s *)obj->model, anim, 1);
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
// FUNCTION: LEGOBATMAN 0x004256d0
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
      AnimPlaying((ANIMPACKET_s *)((char *)obj + 8), At<i16>(obj, 0x9d0), 1, 0);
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
    NuVecNorm((nuvec_s *)&matrix.m00, (nuvec_s *)&matrix.m00);
    NuVecNorm((nuvec_s *)&matrix.m10, (nuvec_s *)&matrix.m10);
    NuVecNorm((nuvec_s *)&matrix.m20, (nuvec_s *)&matrix.m20);
  }
  if (model == 0xd3) {
    NuMtxPreRotateY(&matrix, At<u16>(obj, 0x9ca));
  }
  NuMtxPreScale(&matrix, &scaling);
  NuSpecialDrawAt((nuhspecial_s *)&WORLD->lev_objs[model], &matrix);
  if (extra_model != -1 && WORLD->lev_objs[extra_model].active != 0) {
    NuSpecialDrawAt((nuhspecial_s *)&WORLD->lev_objs[extra_model], &matrix);
  }
  if (reflect != 0 &&
      MatrixReflection(&matrix, At<u8>(obj, 0x15c3), At<f32>(obj, 0x1548),
                       ((Unk424a20World *)WORLD)->f12c->fd0, &reflected) != 0) {
    NuSpecialDrawAt((nuhspecial_s *)&WORLD->lev_objs[model], &reflected);
    if (extra_model != -1 && WORLD->lev_objs[extra_model].active != 0) {
      NuSpecialDrawAt((nuhspecial_s *)&WORLD->lev_objs[extra_model], &matrix);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00425af0
static __declspec(noinline) i32 AnimFrameFraction_00425af0(AnimObjView *obj,
                                                           i32 anim, f32 *out) {
  f32 *cur = AnimPlaying((ANIMPACKET_s *)((char *)obj + 8), anim, 1, 1);
  f32 end;
  f32 start;
  f32 last;
  if (cur == 0) {
    return 0;
  }
  end = NuAnimEndFrame(obj->model->anims[anim]);
  start = AnimListFrame((CHARACTERMODEL_s *)obj->model, anim, 0);
  if (start < 1.0f) {
    return 0;
  }
  last = AnimListFrame((CHARACTERMODEL_s *)obj->model, anim, 1);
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

// FUNCTION: LEGOBATMAN 0x00425c60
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
  if (WORLD->lev_objs[0xd7].active != 0) {
    angle = (u16)((f64)NuFmod(GameTimer.time_elapsed, 0.4f) /
                  0.4000000059604645 * 65536.0);
  } else if (WORLD->lev_objs[0xd8].active == 0 &&
             WORLD->lev_objs[0xd9].active != 0) {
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
                         ((Unk424a20World *)WORLD)->f12c->fd0,
                         &reflected) != 0) {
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

// FUNCTION: LEGOBATMAN 0x00425ed0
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
            DrawObjectOnCharacter(WORLD, obj, 0xda, 0, 0, -1, (numtx_s *)&m,
                                  At<u8>(obj, 0x15c4), At<u32>(obj, 0x1584), 0,
                                  0, 1.0f, 1.0f, 0, 0);
          } else {
            DrawObjectOnCharacter(WORLD, obj, -1, special, 0, -1, (numtx_s *)&m,
                                  0, layers, 0, 0, 1.0f, 1.0f, 0, 0);
          }
        }
      }
    }
  }
}

// Keeps the register-convention statics above alive until their real callers
// are matched.
void Unk_Caller_0041d2c0(NUMTX *m, i32 x, i32 y) {
  MtxSetRotationXY_0041d2c0(m, x, y);
}
i32 Unk_Caller_00425560(AnimObjView *o, i32 a, f32 *out) {
  return AnimFrameFraction_00425560(o, a, out);
}
i32 Unk_Caller_00425af0(AnimObjView *o, i32 a, f32 *out) {
  return AnimFrameFraction_00425af0(o, a, out);
}
void Unk_Caller_00425c60(GameObject_s *o, i32 r) { FUN_00425c60(o, r); }
void Unk_Caller_00424a20(Unk424a20Obj *obj, i32 reflect) {
  FUN_00424a20(obj, reflect);
}
void Unk_Caller_004251d0(i32 l, GameObject_s *o, i32 m, i32 e, i32 r, i32 n) {
  FUN_004251d0(l, o, m, e, r, n);
}
void Unk_Caller_004256d0(i32 l, GameObject_s *o, i32 m, i32 e, i32 r, i32 n) {
  FUN_004256d0(l, o, m, e, r, n);
}

void ResetPlayer(char *object, i32 reset_moves, nuvec_s *position,
                 i32 snap_to_surface);

extern i32 g_unk00ab3988;

struct UnkShadowObj {
  char pad0[0x84];
  f32 y;
  char pad1[0x21c - 0x88];
  f32 floor_height;
};
extern i32 VehicleArea;
void NuRndrShadowDirCol(const NUVEC *direction, u32 colour, f32 near_distance,
                        f32 far_distance);

// GLOBAL: LEGOBATMAN 0x00ab093c
extern i32 Paused;

// GLOBAL: LEGOBATMAN 0x00961b30
extern i32 g_unk00961b30;

i32 FUN_0059b990(void *model, void *character_data, void *animation,
                 void *matrix, void *secondary, void *reflection, void *unused,
                 void *auxiliary, void *object, u32 flags, void *joints,
                 i32 joint_count, i32 paused, f32 frametime, void *output,
                 void *callback, void *debris);

void ResetShadowMapRendering(void);

#define OF(T, p, o) (*(T *)((char *)(p) + (o)))

void ConfigureComplexShadow(UnkShadowObj *object);

struct GCDataView2 {
  char pad0[4];
  char *layers;
  char pad8[0x234];
  u8 layer_count;
  char pad23d[3];
};

// GLOBAL: LEGOBATMAN 0x0096323c
extern i32 g_unk0096323c;

f32 FUN_0042e480(struct Unk42e480 *o);

struct Unk429060Out {
  u32 d[0x400];
};

// GLOBAL: LEGOBATMAN 0x00964e54
extern i32 g_unk00964e54;

void EnableShadowMapRendering(i32 enable);

extern "C" void NuRndrStartReflectionRender(i32 value);

struct GameObject_s;

struct GameObject_s;

void FUN_00439de0(i32, GameObject_s **);

// GLOBAL: LEGOBATMAN 0x00960894
extern WORLDINFO_s *WORLD;

// GLOBAL: LEGOBATMAN 0x00960894
extern WORLDINFO_s *WORLD;

// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;

// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;

// GLOBAL: LEGOBATMAN 0x0095ea64
extern i32 MakeLayerList;

extern "C" void NuRndrEndReflectionRender(void);

// GLOBAL: LEGOBATMAN 0x00a9476c
extern i32 drawcharactermodel_keepmergeaction;

i32 GameDrawCharacterModel(char *model, void *animation, numtx_s *matrix,
                           numtx_s *secondary, numtx_s *reflection,
                           numtx_s *auxiliary, char *object, u32 flags,
                           void *character_data);

void FUN_007328a0(nuvec_s *position, f32 radius, i32 alpha, u16 pitch, u16 zero,
                  u16 roll);

// FUNCTION: LEGOBATMAN 0x004261c0
void ConfigureComplexShadow(UnkShadowObj *object) {
  NUVEC direction;
  f32 distance;
  if (object != NULL) {
    direction.x = 65536.0f;
    direction.y = object->y;
    direction.z = object->floor_height - 0.1f;
  } else {
    direction.x = 0.0f;
    direction.y = -ComplexShadowBase * 0.25;
    direction.z = 0.0f;
  }
  distance = VehicleArea != 0 ? 150.0f : 30.0f;
  NuRndrShadowDirCol(&direction, 0x17000000u, distance, distance);
}

struct Unk426270Ent {
  i16 id;
  u8 flag;
  u8 pad3;
};
struct Unk426270Model {
  char pad0[3];
  u8 loaded;
};
struct Unk426270Sc {
  u8 type;
  char pad1[3];
  char *name;
};
// GLOBAL: LEGOBATMAN 0x00963c54
extern i32 g_unk00963c54;
// GLOBAL: LEGOBATMAN 0x00963fc4
extern i32 g_unk00963fc4;
// GLOBAL: LEGOBATMAN 0x00a94750
extern i32 g_unk00a94750;
// GLOBAL: LEGOBATMAN 0x00a9474c
extern i32 g_unk00a9474c;
// GLOBAL: LEGOBATMAN 0x00a958bc
extern variptr_u characterbuffer_ptr;
struct EXTRAMODEL_s;
// GLOBAL: LEGOBATMAN 0x00aca8e0
extern i32 LEVELOBJECTCOUNT;
// GLOBAL: LEGOBATMAN 0x00938378
extern Unk426270Sc g_unk00938378[];
struct APICHARACTERMODEL *APICharacterLoaded(i32 character_id);
void Unk_0061f120(i32 idx);
void ExtraModels_MakeList(APICHARACTERMODELLIST_s *models, i32 count,
                          EXTRAMODEL_s *extra, i16 *out, i32 max);
void IconScenes_Load(struct ICONLISTENT_s *list, i32 unused, VARIPTR *buf_a,
                     VARIPTR *buf_end);
nugscn_s *IconScene_FindById(i32 id);
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 flags);

struct Unk426270Spec {
  u8 special[0xe];
  u8 found;
  u8 padf;
};

// FUNCTION: LEGOBATMAN 0x00426270
void FUN_00426270(void) {
  Unk426270Ent ents[5];
  i32 model;
  i16 list[4];

  ents[1].id = -1;
  ents[0].id = (i16)g_unk00963c54;
  i32 first = ents[0].id;
  g_unk00a94750 = g_unk00963fc4 == 0;

  ents[2].id = -1;
  ents[3].id = -1;
  ents[4].id = -1;
  ents[0].flag = 1;
  ents[0].pad3 = 0;
  *(u16 *)&ents[1].flag = 0;
  *(u16 *)&ents[2].flag = 0;
  *(u16 *)&ents[3].flag = 0;
  *(u16 *)&ents[4].flag = 0;
  i32 n = 1;
  g_unk00a9474c = 1;
  APILoadCharacterModels((APICHARACTERMODELLIST_s *)ents, 0,
                         (VARIPTR *)(u32 *)&characterbuffer_ptr,
                         *(VARIPTR *)(i32 *)&characterbuffer_end, g_unk0093693c,
                         0, 0, 0);
  model = (i32)APICharacterLoaded(ents[0].id);
  if (model != 0) {
    ExtraModels_MakeList((APICHARACTERMODELLIST_s *)ents, 1,
                         (EXTRAMODEL_s *)g_unk009363ac, list, 4);
    for (i32 i = 0; (u16)list[i] != 0xffff; i++) {
      ents[n].id = list[i];
      ents[n].flag = 1;
      n++;
    }
    g_unk00a94750 = g_unk00963fc4 == 0;
    ents[n].id = -1;
    g_unk00a9474c = 1;
    APILoadCharacterModels((APICHARACTERMODELLIST_s *)&ents[1], 0,
                           (VARIPTR *)(u32 *)&characterbuffer_ptr,
                           *(VARIPTR *)(i32 *)&characterbuffer_end,
                           g_unk0093693c, 0, 0, 0);
    IconScenes_Load((struct ICONLISTENT_s *)ents, 0,
                    (variptr_u *)&characterbuffer_ptr,
                    (variptr_u *)((u32 *)(i32 *)&characterbuffer_end));
    void *scene = IconScene_FindById(first);
    if (scene != 0) {
      for (i32 i = 0; i < LEVELOBJECTCOUNT; i++) {
        if (g_unk00938378[i].type == 3 &&
            (*(Unk426270Spec **)(((char *)WORLD) + 0x2b04))[i].found == 0 &&
            NuSpecialFind((nugscn_s *)scene,
                          (nuhspecial_s *)(&(*(
                              Unk426270Spec **)(((char *)WORLD) + 0x2b04))[i]),
                          g_unk00938378[i].name, 1) != 0) {
          (*(Unk426270Spec **)(((char *)WORLD) + 0x2b04))[i].found = 1;
        }
      }
    }
    ((Unk426270Model *)model)->loaded = 1;
    g_unk00936940 = g_unk00963c54;
  } else {
    Unk_0061f120(ents[0].id);
    g_unk00936940 = g_unk00963c54;
  }
  g_unk00963c54 = -1;
}
struct UnkAnimSceneList;
// GLOBAL: LEGOBATMAN 0x029f4018
extern UnkAnimSceneList PCDisplaySceneList;

// GLOBAL: LEGOBATMAN 0x00960684
extern i32 g_unk00960684[2];
// GLOBAL: LEGOBATMAN 0x0096068c
extern i32 g_unk0096068c[2];
// GLOBAL: LEGOBATMAN 0x00acb6d0
extern i16 **g_unk00acb6d0;
// GLOBAL: LEGOBATMAN 0x00acb6d4
extern i16 **g_unk00acb6d4;
struct APICHARSYS_s;
// GLOBAL: LEGOBATMAN 0x00a94740
extern APICHARSYS_s *apicharsys;
i32 GetMenuID(void);
struct nulstnode_s *bgGetProcActive(void);
i32 Players_AveragePos(nuvec_s *position, SOCKPOSITION_s *socket_position);
i32 Unk_0061f150(i32 idx);
i32 Collection_Got(i32 id);
struct BGPROCREQ *bgPostRequest(void *fn, void *param, void *data, i32 size);

struct Unk426510Model {
  u8 pad0[0x148];
  u32 flags;
  u8 pad14c[0x240 - 0x14c];
};
struct Unk426510Char {
  u32 pad0;
  u32 flags;
  u8 pad8[0x14 - 8];
  u16 size;
  u8 pad16[0x48 - 0x16];
};

// FUNCTION: LEGOBATMAN 0x00426510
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
  if (*(u8 **)(((char *)WORLD) + 0x130) != 0 &&
      ((*(u8 **)(((char *)WORLD) + 0x130))[0x7c] & 0x40) != 0) {
    if (Players_AveragePos((nuvec_s *)buf, 0) == 0) {
      return;
    }
  }
  i32 cur = (*(i32 *)&characterbuffer_end);
  f64 ratio = (f64)(cur - (*(i32 *)&characterbuffer_base)) / 7077888.0;
  i32 need = (i32)(ratio * -1048576.0);
  if ((i32)((*(i32 *)&characterbuffer_end) - (*(u32 *)&characterbuffer_ptr)) <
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
        } else if ((((Unk426510Model *)(GCDATA *)GCDataList)[ch].flags &
                    0x200000) == 0) {
          goto next;
        }
        if ((((Unk426510Char *)CDataList)[ch].flags & 0x4002000) == 0 &&
            APICharacterLoaded(ch) == 0 &&
            (i32)((Unk426510Char *)CDataList)[ch].size +
                    *(i32 *)((char *)apicharsys + 0x2c) <=
                *(i32 *)((char *)apicharsys + 0x14) &&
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

struct Unk426f80Obj {
  char pad0[0x1278];
  f32 powerup_time;
};

struct CharSysView2 {
  char pad0[0x10];
  i32 count;
  char pad14[4];
  char *chars;
};

struct NUHGOBJ_EVAL;
i32 NuHGobjGetLayerIndex(const char *name, NUHGOBJ_EVAL *object);

// FUNCTION: LEGOBATMAN 0x00426960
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

struct Unk4269a0Data {
  char pad0[0x168];
  u32 mask168;
  char pad16c[0x228 - 0x16c];
  signed char b228;
  signed char b229;
  signed char b22a;
  signed char b22b;
  signed char b22c;
  signed char b22d;
  signed char b22e;
  signed char b22f;
};
struct Unk4269a0P54 {
  char pad0[0x24];
  Unk4269a0Data *data;
};
struct Unk4269a0P1144 {
  char pad0[0x14];
  u32 flags14;
  char pad18[4];
  u32 v1c;
  u32 v20;
  u32 v24;
  u32 v28;
  u32 v2c;
};
struct Unk4269a0Obj {
  char pad0[0x54];
  Unk4269a0P54 *p54;
  char pad58[0x9db - 0x58];
  char b9db;
  char pad9dc[0x1144 - 0x9dc];
  Unk4269a0P1144 *p1144;
  char pad1148[0x1158 - 0x1148];
  void *p1158;
  char pad115c[0x1418 - 0x115c];
  u32 flags1418;
  char pad141c[0x1574 - 0x141c];
  i32 v1574;
  char pad1578[0x1590 - 0x1578];
  u8 b1590;
  char pad1591[0x15b0 - 0x1591];
  i16 s15b0;
};
// GLOBAL: LEGOBATMAN 0x009ca894
extern i32 g_unk009ca894;
i32 FUN_005e76b0(struct Unk5e76b0Obj *o);
i32 FUN_005e7810(struct Unk5e76b0Obj *o);
void SpecialMove_AdjustLayerBits(GameObject_s *object, u32 &bits);

// FUNCTION: LEGOBATMAN 0x004269a0
u32 FUN_004269a0(u32 bits, Unk4269a0Obj *obj) {
  Unk4269a0Data *d = obj->p54->data;
  u32 a;
  u32 b;
  u32 c;
  i32 sa = d->b22a;
  if (sa != -1) {
    a = 1 << sa;
  } else {
    a = 0;
  }
  i32 sb = d->b228;
  if (sb != -1) {
    b = 1 << sb;
  } else {
    b = 0;
  }
  i32 sc = d->b229;
  if (sc != -1) {
    c = 1 << sc;
  } else {
    c = 0;
  }
  if (obj->v1574 == 0 && obj->b9db != 'a') {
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
  Unk4269a0P1144 *p = obj->p1144;
  if (p != 0) {
    if ((p->flags14 & 0x200) != 0) {
      bits &= ~a;
    }
    switch (obj->b1590) {
    case 0:
      bits = p->v1c;
      break;
    case 1:
      bits = p->v20;
      break;
    case 2:
      bits = p->v24;
      break;
    case 3:
      bits = p->v28;
      break;
    case 4:
      bits = p->v2c;
      break;
    default:
      bits = p->v20;
    }
  }
  u32 m = obj->p54->data->mask168;
  if (m != 0 && obj->p1158 != 0 && obj->b9db == ';') {
    bits &= ~m;
  }
  if (*(i32 *)(((char *)WORLD) + 0x12c) == g_unk009ca894 &&
      obj->s15b0 == id_POISONBATTRAP) {
    bits = 0xe;
  }
  if ((obj->p1158 != 0 && obj->b9db == ';') || obj->b9db == 'E') {
    Unk4269a0Data *e = obj->p54->data;
    u32 mk = 0;
    i32 s0 = e->b22c;
    if (s0 != -1) {
      mk = 1 << s0;
    }
    i32 s1 = e->b22d;
    if (s1 != -1) {
      mk |= 1 << s1;
    }
    i32 s2 = e->b22e;
    if (s2 != -1) {
      mk |= 1 << s2;
    }
    i32 s3 = e->b22f;
    if (s3 != -1) {
      mk |= 1 << s3;
    }
    bits &= ~mk;
  }
  SpecialMove_AdjustLayerBits((GameObject_s *)obj, bits);
  return bits;
}

// FUNCTION: LEGOBATMAN 0x00426c50
static void FUN_00426c50(char *obj) {
  *(u32 *)(obj + 0x1584) = 0x81;
  *(u32 *)(obj + 0x1584) |= 1 << g_unk00936b54[qrand() / 21846];
  *(u32 *)(obj + 0x1584) |= 1 << g_unk00936b50[qrand() / 21846];
  *(u32 *)(obj + 0x1584) |= 1 << g_unk00936b4c[qrand() / 21846];
}

// FUNCTION: LEGOBATMAN 0x00426d10
static void FUN_00426d10(char *obj) {
  if ((f64)qrand() * (f64)(1.0f / 65535.0f) < 0.5) {
    *(u32 *)(obj + 0x1584) = 0x4001;
    *(u32 *)(obj + 0x1584) |= 1 << g_unk00936b6c[qrand() / 21846];
    *(u32 *)(obj + 0x1584) |= 1 << g_unk00936b68[qrand() / 21846];
    *(u32 *)(obj + 0x1584) |= 1 << g_unk00936b64[qrand() / 21846];
    *(u32 *)(obj + 0x1414) &= 0xffffbfff;
  } else {
    *(u32 *)(obj + 0x1584) = 3;
    *(u32 *)(obj + 0x1584) |= 1 << g_unk00936b60[qrand() / 21846];
    *(u32 *)(obj + 0x1584) |= 1 << g_unk00936b5c[qrand() / 21846];
    *(u32 *)(obj + 0x1584) |= 1 << g_unk00936b58[qrand() / 21846];
    *(u32 *)(obj + 0x1414) |= 0x4000;
  }
}

// FUNCTION: LEGOBATMAN 0x00426ec0
void FUN_00426ec0(void) {
  i32 i = 0;
  if (((CharSysView2 *)apicharsys)->count > 0) {
    char *c = 0;
    do {
      char *ch = ((CharSysView2 *)apicharsys)->chars + (i32)c;
      GCDataView2 *d = &((GCDataView2 *)GCDataList)[*(i16 *)ch];
      i32 j;
      for (j = 0; j < d->layer_count; j++) {
        *(i16 *)(d->layers + j * 0x1c + 0x1a) = (i16)NuHGobjGetLayerIndex(
            d->layers + j * 0x1c, (NUHGOBJ_EVAL *)(*(void **)(ch + 4)));
      }
      i++;
      c += 0x6c;
    } while (i < ((CharSysView2 *)apicharsys)->count);
  }
}

// FUNCTION: LEGOBATMAN 0x00426f80
i32 FUN_00426f80(Unk426f80Obj *obj) {
  if (Cheat_IsOn(&g_unk00936f10[CHEAT_SUPERSABRES])) {
    return 1;
  }
  if (obj != NULL && obj->powerup_time > 0.0f) {
    return 1;
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00969630
extern "C" struct numtx_s vumtx_identity;

// FUNCTION: LEGOBATMAN 0x00426fc0
static __declspec(noinline) void Unk_00426fc0(f32 *dst) {
  NuMtxCopyInline(dst, (f32 *)&vumtx_identity);
}

// Keeps Unk_00426fc0 alive and static until its caller is in this file.
void Unk_InlineUser_00426fc0(f32 *dst) { Unk_00426fc0(dst); }

// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s v000;
// GLOBAL: LEGOBATMAN 0x0096069c
extern f32 TOGGLEHOLDTIME;
void FUN_00423780(char *object, i32 a);
void FUN_0041db30(GameObject_s *obj, void *unused);
void ResetCharacterIdle(GameObject_s *object, i32 mode, i32 anim);
void FUN_004b8c10(GameObject_s *object, i32 a);
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
void SetAnimTimeRandom(CHARACTERMODEL_s *model, ANIMPACKET_s *packet);

void SetFlicker(GameObject_s *object, f32 duration);
void ResetCoinPacket(COINPACKET_s *packet);

// FUNCTION: LEGOBATMAN 0x00426fd0
void ResetPlayerMoves(GameObject_s *object_) {
  char *object = (char *)object_;
  char *character_data;
  FUN_00423780(object, 1);
  FUN_0041db30((GameObject_s *)object, OF(char *, object, 0x54));
  OF(f32, object, 0x1570) = 0.0f;
  OF(nuvec_s, object, 0x200) = v000;
  OF(f32, object, 0x120c) = 0.0f;
  OF(f32, object, 0x1234) = TOGGLEHOLDTIME;
  OF(u32, object, 0x1410) |= 0x800;
  ResetCharacterIdle((GameObject_s *)object, 2, OF(i16, object, 0x162c));
  if (OF(void *, OF(char *, OF(char *, object, 0x50), 0xc),
         OF(i16, object, 0x162c) * 4) != NULL) {
    ResetAnimPacket((ANIMPACKET_s *)(object + 8), OF(i16, object, 0x162c));
    SetAnimTimeRandom((CHARACTERMODEL_s *)OF(void *, object, 0x50),
                      (ANIMPACKET_s *)(object + 8));
  } else {
    ResetAnimPacket((ANIMPACKET_s *)(object + 8), -1);
  }
  character_data = OF(char *, object, 0x54);
  OF(u8, object, 0x24e) = 0;
  OF(u8, object, 0x24d) = 0;
  OF(f32, object, 0xa8) = OF(f32, character_data, 0x3c);
  OF(f32, object, 0x1530) = OF(f32, character_data, 0x30);
  OF(f32, object, 0x1524) = OF(f32, character_data, 0x34);
  OF(f32, object, 0x1528) = OF(f32, character_data, 0x38);
  ScaleGameObject((GameObject_s *)object);
  OF(f32, object, 0x1534) = 0.0f;
  SetFlicker((GameObject_s *)object, 0.0f);
  ResetCoinPacket((COINPACKET_s *)OF(void *, object, 0xb88));
  OF(u32, object, 0x1fc) &= ~0x2000u;
  OF(f32, object, 0x1d8) = 0.0f;
  FUN_004b8c10((GameObject_s *)object, 1);
  OF(u32, object, 0x1598) = 0;
}

struct AISYS_s;
i32 NuStrICmp(const char *a, const char *b);
void AIScriptProcessorInit(AISYS_s *system, AIPACKET_s *packet,
                           AISCRIPTPROCESS_s *processor, AICREATURE_s *creature,
                           char *script_name, char *start_state_name,
                           i32 can_use_default, AISCRIPT *script,
                           AISTATE *start_state);
void ResetAICreature(GameObject_s *obj, AISYS_s *sys);
// GLOBAL: LEGOBATMAN 0x00ab3648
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

struct AIObjView {
  char pad0[0x1f8];
  u32 flags_1f8_lo : 10;
  u32 creature : 1;
  u32 flags_1f8_hi : 21;
  u32 flags_1fc_word;
  char pad200[0x257 - 0x200];
  u8 dead;
  char pad258[0x290 - 0x258];
  char ai_packet[8];
  AIStateView *state;
  char pad29c[0x3c8 - 0x29c];
  u8 creature_index;
  char pad3c9[0x3ce - 0x3c9];
  u8 reset_mode;
  char pad3cf[0x3d8 - 0x3cf];
  u8 group_member_index;
  char pad3d9[0x494 - 0x3d9];
  u32 respawn_count;
  f32 spawn_delay;
  char pad49c[0x1648 - 0x49c];
};

struct AILevelProgressView {
  char pad0[0x2808];
  u64 disabled_ai_objects;
};
struct AIWorldView {
  char pad0[0x134];
  AILevelProgressView *level_progress;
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
// GLOBAL: LEGOBATMAN 0x00ab3790
extern nuvec_s plr_lastpos;
// GLOBAL: LEGOBATMAN 0x00ab056c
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
// GLOBAL: LEGOBATMAN 0x00ab0894
extern i32 FreePlay;
// GLOBAL: LEGOBATMAN 0x00ad68f0
extern u8 (*SpecialRouteCharacterTypeIDFn)(char *name);
// GLOBAL: LEGOBATMAN 0x0095fd48
extern u64 CharacterMaskAll;
// GLOBAL: LEGOBATMAN 0x00962144
extern i32 g_unk00962144;
void BuildObjectStateFlags(void *object);
void ResetPlayerAI(GameObject_s *object);
i32 CanPullLevers(i32 character_id);
i32 NuSpecialExistsFn(nuhspecial_s *special);

// FUNCTION: LEGOBATMAN 0x00427150
void InitPlayerAI(GameObject_s *object_) {
  char *object = (char *)object_;
  char *character;
  u8 type;
  u64 route_mask;
  i32 can_pull_levers;
  char *suit;
  BuildObjectStateFlags(object);
  OF(char *, object, 0x1574) = NULL;
  if (NuSpecialExistsFn((
          nuhspecial_s *)(OF(char *, OF(char *, object, 0x54), 0x24) + 0x14))) {
    OF(char *, object, 0x1574) = OF(char *, object, 0x54);
  }
  OF(Unk427150Bits, object, 0x1418).b10 =
      OF(u32, OF(char *, OF(char *, object, 0x54), 0x24), 0x148) >> 24;
  can_pull_levers = CanPullLevers(OF(i16, object, 0x15b0));
  OF(u32, object, 0x480) &= ~0x10000u;
  OF(Unk427150Bits, object, 0x1410).b27 = can_pull_levers;
  OF(u32, object, 0x3c0) = 0;
  OF(u32, object, 0x3c4) = 0;
  if (FreePlay != 0 && (OF(u32, object, 0x1f8) & 0x400) == 0) {
    OF(u32, object, 0x3c0) = (u32)CharacterMaskAll;
    OF(u32, object, 0x3c4) = (u32)(CharacterMaskAll >> 32);
  } else if (SpecialRouteCharacterTypeIDFn != NULL) {
    suit = OF(char *, object, 0x1144);
    if (suit != NULL) {
      type = SpecialRouteCharacterTypeIDFn(OF(char *, suit, 8));
    } else {
      type = SpecialRouteCharacterTypeIDFn(
          OF(char *, OF(char *, object, 0x54), 0xc));
    }
    if (type != 0xff) {
      if (type < 64) {
        route_mask = (u64)1 << type;
        OF(u32, object, 0x3c0) = (u32)route_mask;
        OF(u32, object, 0x3c4) = (u32)(route_mask >> 32);
      } else {
        OF(u32, object, 0x3c0) = (u32)CharacterMaskAll;
        OF(u32, object, 0x3c4) = (u32)(CharacterMaskAll >> 32);
      }
    }
  }
  OF(f32, object, 0x13ec) = 1000000000.0f;
  OF(f32, object, 0x13f0) = 1000000000.0f;
  character = OF(char *, object, 0x54);
  OF(u8, object, 0x344) = 0;
  OF(f32, object, 0x1404) = 0.0f;
  OF(u32, object, 0x140c) |= 0x20;
  if (g_unk00962144 == 0 && (OF(u32, character, 4) & 0x80) != 0) {
    OF(u32, object, 0x140c) |= 0x40;
  } else {
    OF(u32, object, 0x140c) &= ~0x40u;
  }
  OF(u32, object, 0x143c) = 0;
  OF(u32, object, 0x140c) = (OF(u32, object, 0x140c) & 0x5fffc27f) | 0x80;
  OF(u32, object, 0x1410) &= 0x7ffe6c02;
  OF(f32, object, 0x155c) = 1000000000.0f;
  OF(u32, object, 0x1414) &= 0xc7df4ae4;
  OF(f32, object, 0x1560) = 1000000000.0f;
  OF(u32, object, 0x1418) &= 0xfffffee8;
  if ((OF(u32, object, 0x1f8) & 0x400) != 0) {
    OF(u32, object, 0x1414) &= ~0x100000u;
  } else {
    OF(u32, object, 0x1414) |= 0x100000;
  }
  OF(u32, object, 0x1588) = 0;
  OF(u32, object, 0x158c) = 0;
  OF(f32, object, 0x488) = DEFAULT_MOVE_RANGE;
  OF(u32, object, 0x480) &= ~0x10000000u;
  if (OF(f32, object, 0x488) > 0.0f) {
    OF(u32, object, 0x480) = (OF(u32, object, 0x480) & ~0x8000000u) | 0x4000000;
  } else {
    OF(u32, object, 0x480) &= ~0xc000000u;
  }
  OF(f32, object, 0x13e0) = 1.0f;
  OF(u32, object, 0x1414) &= 0xf97fffff;
  OF(u32, object, 0x1fc) &= 0xfffdffff;
  OF(u32, object, 0x140c) &= 0xff3fffff;
  if ((OF(u32, OF(char *, object, 0x54), 4) & 0x8000000) != 0) {
    OF(u32, object, 0x140c) |= 0x1000000;
  } else {
    OF(u32, object, 0x140c) &= ~0x1000000u;
  }
  OF(u8, object, 0x9ed) &= ~2;
  OF(f32, object, 0x13dc) = 0.0f;
  OF(u32, object, 0x480) &= 0xffffafff;
  OF(f32, object, 0x370) = 1000000000.0f;
  OF(f32, object, 0x380) = 1000000000.0f;
  OF(u32, object, 0x140c) &= 0xadff7fe0;
  OF(f32, object, 0x420) = 0.0f;
  OF(f32, object, 0x13e4) = 0.0f;
  OF(u32, object, 0x1410) &= ~0x10000000u;
  OF(u32, object, 0x13d8) = 0;
  OF(u32, object, 0x364) = 0;
  OF(u32, object, 0x36c) = 0;
  OF(u32, object, 0x374) = 0;
  OF(u32, object, 0x37c) = 0;
  OF(u32, object, 0x270) = 0;
  OF(u32, object, 0x274) = 0;
  OF(u32, object, 0x13c8) = 0;
  OF(u32, object, 0x13cc) = 0;
  OF(u32, object, 0x15e8) = 0;
  OF(u32, object, 0x15ec) = 0;
  OF(u32, object, 0x13d0) = 0;
  OF(u32, object, 0x13d4) = 0;
  OF(u32, object, 0x1418) &= 0xff3fffff;
  memset(object + 0x1470, 0, 0x68);
  OF(u8, object, 0x15c5) = 0;
  OF(u32, object, 0x150c) = 0;
  OF(u32, object, 0x384) = 0;
  OF(u32, object, 0x264) = 0;
  OF(u32, object, 0x268) = 0;
  OF(u32, object, 0x26c) = 0;
  if ((OF(u32, OF(char *, object, 0x54), 4) & 0x4000) != 0 &&
      (OF(i8, object, 0x24c) == -1 || OF(u32, object, 0x1158) != 0)) {
    OF(u32, object, 0x1fc) |= 2;
  } else {
    OF(u32, object, 0x1fc) &= ~2u;
  }
  if ((OF(u32, OF(char *, OF(char *, object, 0x54), 0x24), 0x13c) & 0x2000) !=
      0) {
    OF(u32, object, 0x1414) |= 4;
  } else {
    OF(u32, object, 0x1414) &= ~4u;
  }
  OF(u32, object, 0x1fc) &= 0xffe7f7ff;
  OF(u32, object, 0x1414) &= ~0x20u;
  OF(f32, object, 0x1568) = 1.0f;
  OF(u32, object, 0x1410) &= 0xbbffffff;
  OF(u32, object, 0x1418) &= 0xffe43f9f;
  OF(f32, object, 0x156c) = 0.0f;
  OF(u32, object, 0x142c) = 0;
  OF(u32, object, 0x1430) = 0;
  OF(u32, object, 0x15f8) = 0;
  OF(u8, object, 0x1593) = 0;
  OF(u32, object, 0x1618) = 0;
  OF(u32, object, 0x1408) = 0;
  OF(i16, object, 0x15ce) = -1;
  if ((OF(u32, OF(char *, object, 0x54), 4) & 0x20000000) != 0) {
    OF(u32, object, 0x1580) |= 0x10;
  } else {
    OF(u32, object, 0x1580) &= ~0x10u;
  }
  OF(u32, object, 0x15fc) = 0;
  OF(i16, object, 0x1600) = -1;
  ResetPlayerAI((GameObject_s *)object);
}

nuvec_s *Player_StartPos(GameObject_s *object);
void GetTopBot(GameObject_s *object);
void GameObjectDimensions(GameObject_s *object);
void FUN_0063e260(void *position, void *lighting, void *rtl);
void GameObjectOrigin(GameObject_s *object);
// GLOBAL: LEGOBATMAN 0x00963654
extern i32 Door_NextSock;
// GLOBAL: LEGOBATMAN 0x009693f0
extern i32 complexsockposition_forcesock;
// GLOBAL: LEGOBATMAN 0x00936160
extern i32 movegamecamera_forcesock;
// GLOBAL: LEGOBATMAN 0x00ab089c
extern u32 ResetBits;
// GLOBAL: LEGOBATMAN 0x00ab3710
extern PLAYERSTARTENTRY PlayerStart[8];
struct Unk3661Entry;
struct RUMBLE_PACKET_RESOURCE;
void ResetRumble(RUMBLE_PACKET_RESOURCE *packet);
void ResetMiniAnimPacket(MINIANIMPACKET_s *packet, i32 anim);
struct SOCKROT_s;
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

// FUNCTION: LEGOBATMAN 0x00427660
void ResetPlayer(char *object, i32 reset_moves, nuvec_s *position,
                 i32 snap_to_surface) {
  GameObject_s *object_ = (GameObject_s *)object;
  i32 restore_hitpoints;
  i32 player_index;
  f32 surface_y;
  u16 facing;
  if (object == NULL) {
    return;
  }
  restore_hitpoints =
      OF(i8, object, 0x24c) != -1 && OF(u8, object, 0x9db) == 0x2b;
  if (reset_moves != 0) {
    if (position == NULL) {
      position = (nuvec_s *)Player_StartPos((GameObject_s *)object);
    }
    if (position != NULL) {
      OF(nuvec_s, object, 0x5c) = *position;
    }
    if (OF(i8, object, 0x24c) != -1) {
      OF(u32, object, 0x1414) |= 0x200;
    }
    ResetPlayerMoves(object_);
    OF(nuvec_s, object, 0x80) = OF(nuvec_s, object, 0x5c);
    OF(nuvec_s, object, 0x98) = OF(nuvec_s, object, 0x5c);
    plr_lastpos = OF(nuvec_s, object, 0x80);
    OF(nuvec_s, object, 0x8c) = OF(nuvec_s, object, 0x80);
    OF(nuvec_s, object, 0x128c) = v000;
    OF(nuvec_s, object, 0x68) = OF(nuvec_s, object, 0x128c);
    GetTopBot((GameObject_s *)object);
    GameObjectDimensions((GameObject_s *)object);
    OF(u32, object, 0x130c) &= ~0x20000000u;
    OF(u8, object, 0x15c1) = 0;
    OF(u8, object, 0x258) = 0;
    GameObjectOrigin((GameObject_s *)object);
    ResetRumble((RUMBLE_PACKET_RESOURCE *)(OF(char *, object, 0x112c) + 0x40));
    FUN_0063e260(object + 0x5c, object + 0x530, WORLD->rtl_set);
    ResetMiniAnimPacket((MINIANIMPACKET_s *)(object + 0x9f8), -1);
    OF(i8, object, 0x871) = -1;
    OF(i16, object, 0x872) = -1;
    if (WORLD->sock_sys != NULL) {
      if (Door_NextSock != -1 &&
          WORLD->sock_sys->socks[Door_NextSock].valid != 0) {
        complexsockposition_forcesock = Door_NextSock;
        movegamecamera_forcesock = Door_NextSock;
      }
      ComplexSockPosition(WORLD->sock_sys, (nuvec_s *)(object + 0x5c),
                          OF(i8, object, 0x871), OF(i16, object, 0x872),
                          (SOCKPOSITION_s *)(object + 0x870));
      ComplexSockAngles((SOCKROT_s *)(object + 0x9f4));
    }
    if (OF(i8, object, 0x24c) >= 0 && OF(i8, object, 0x24c) < 8) {
      player_index = OF(i8, object, 0x24c);
    } else {
      player_index = OF(u8, object, 0x259);
    }
    OF(u16, object, 0x244) = 0;
    facing = PlayerStart[player_index].angle;
    OF(u16, object, 0x5a) = facing;
    OF(u16, object, 0x58) = facing;
    OF(u16, object, 0x246) = facing;
    OF(u16, object, 0x248) = 0;
    NuVecSinCosScale(&OF(f32, object, 0x1464), 1.0f, facing);
    OF(f32, object, 0x10d8) = 1.0f;
    OF(f32, object, 0x10dc) = 0.0f;
    CurrentStart(object_, 0, 1);
    OF(u32, object, 0x130c) &= ~0x20000000u;
    OF(u32, object, 0x1410) &= 0xdfbfffff;
    OF(u8, object, 0x254) = 1;
    OF(u8, object, 0x15c1) = 0;
    OF(u8, object, 0x258) = 0;
    OF(u8, object, 0x15c0) = 0;
    InitSurfaceInfo(object_);
    surface_y = FUN_004b87f0(object_);
    if (snap_to_surface != 0 &&
        (OF(u32, OF(char *, object, 0x54), 4) & 0x2000) == 0) {
      SetObjOnSurface((GameObject_s *)object, 0);
    } else if ((f64)surface_y != 2000000.0) {
      OF(f32, object, 0x60) = surface_y;
      OF(nuvec_s, object, 0x80) = OF(nuvec_s, object, 0x5c);
      OF(nuvec_s, object, 0x98) = OF(nuvec_s, object, 0x5c);
      plr_lastpos = OF(nuvec_s, object, 0x80);
      OF(nuvec_s, object, 0x8c) = OF(nuvec_s, object, 0x80);
    }
    FUN_00486120(object_);
    FUN_0040f450(object_);
    PortalGameObject(object_, 1, 1, -1, WORLD->scn140);
    if ((ResetBits & 2) != 0 || OF(u8, object, 0x257) != 0 ||
        restore_hitpoints != 0) {
      SetHitPoints(object_, GetMaxHitPoints(object_));
      OF(u8, object, 0x1322) = 4;
    }
    if ((ResetBits & 8) != 0) {
      player_index = OF(i8, object, 0x24c);
      if (PlayerProgress[player_index].jump_variant != 0) {
        OF(u8, object, 0x131c) = 1;
      }
      OF(u8, object, 0x1322) = PlayerProgress[player_index].saved_hitpoints;
    }
    ResetPlayerAI((GameObject_s *)object);
    OF(nuvec_s, object, 0x1b4) = OF(nuvec_s, object, 0x5c);
    OF(nuvec_s, object, 0x1608) = OF(nuvec_s, object, 0x5c);
    if ((OF(u32, OF(char *, object, 0x54), 4) & 0x2000) != 0) {
      OF(u8, object, 0x1325) =
          (u8)FUN_005a2640(object_, WORLD->sock_sys, WORLD->level_idx);
      OF(f32, object, 0x1254) = FUN_004ba060(object_, 0.0f);
    } else {
      OF(f32, object, 0x1254) = 0.0f;
    }
    if (OF(f32, object, 0x1254) > 0.0f) {
      OF(f32, object, 0x68) =
          FUN_0041d1e0(OF(u16, object, 0x58)) * OF(f32, object, 0x1254);
      OF(f32, object, 0x70) = FUN_0041d1e0(OF(u16, object, 0x58) + 0x4000) *
                              OF(f32, object, 0x1254);
    }
  } else {
    OF(f32, object, 0x1254) = 0.0f;
  }
  OF(u32, object, 0x1fc) &= 0xfffdfa83;
  OF(f32, object, 0x152c) = 1.0f;
  OF(u32, object, 0x1410) |= 0x800;
  OF(u32, object, 0x130c) |= 0x20000;
  OF(f32, object, 0x1544) = 0.0f;
  OF(f32, object, 0x1238) = 0.0f;
  OF(f32, object, 0x1220) = 1.0f;
  OF(u8, object, 0x257) = 0;
  OF(f32, object, 0x218) = 2000000.0f;
  OF(u8, object, 0x255) = 0;
  OF(u32, object, 0x1f8) |= 0x100;
  OF(u32, object, 0x1f8) ^= 0x100;
  OF(u32, object, 0x1418) &= 0xffffbfff;
  OF(i16, object, 0x15ce) = -1;
  OF(f32, object, 0x124c) = 0.0f;
  OF(f32, object, 0x1438) = 0.0f;
  OF(f32, object, 0x10f8) = -1.0f;
  OF(f32, object, 0x126c) = 0.0f;
  OF(f32, object, 0xb84) = 0.0f;
  OF(f32, object, 0x133c) = 0.0f;
  OF(f32, object, 0x1340) = 0.0f;
}

// from saga-pc legogame/creature.cpp
// FUNCTION: LEGOBATMAN 0x00427d30
extern "C" void SetPlayerGroupPosition(f32 x, f32 y, f32 z) {
  i32 i;
  NUVEC offset = {0.0f, 0.0f, 0.2f};
  for (i = 0; i < g_unk00ab3988; i++) {
    NUVEC position = {x, y, z};
    NuVecAdd(&position, &position, &offset);
    ResetPlayer((char *)Player[i], 1, &position, 1);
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
char *Unk_FindItemByIds(i32 id);
struct Unk427de0F1fc {
  u32 lo : 13;
  u32 b13 : 1;
  u32 hi : 18;
};
struct Unk427de0Path {
  u32 d[7];
};
// GLOBAL: LEGOBATMAN 0x00966620
extern i32 g_unk00966620;
void Shards_HandleLostObj(WORLDINFO_s *world, GameObject_s *object);
i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
void DestroySnakeBody(GameObject_s *object);
void InitPartyCharacterScript(struct Unk432480Obj *obj, i32 flag);
void FUN_005f52c0(GameObject_s *object, i32 current);
i32 FUN_005f9990(char *obj, i32 flag);
void FUN_0041e0c0(char *object);
void FUN_004c51e0(struct Unk4c51e0 *p);
// FUNCTION: LEGOBATMAN 0x00427de0
i32 NewPlayerCharacter(char *object, i32 id, i32 old_id, i32 unused) {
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
      OF(i16, OF(char *, (CharSysView2 *)apicharsys, 0x1c), id * 2) == -1) {
    return 0;
  }
  Shards_HandleLostObj(WORLD, (GameObject_s *)object);
  if (VehicleArea == 0) {
    AddGameDebris((APIDEBRISSYS_s *)(WORLD->p138), g_unk00966620,
                  (nuvec_s *)(object + 0x80));
  }
  context = OF(i8, object, 0x9db);
  lean = OF(i16, object, 0x1304);
  lean_enabled = OF(u32, OF(char *, object, 0x54), 4) & 0x2000;
  DestroySnakeBody((GameObject_s *)object);
  OF(i16, object, 0x15b0) = (i16)id;
  OF(char *, object, 0x50) =
      OF(char *, (CharSysView2 *)apicharsys, 0x18) +
      OF(i16, OF(char *, (CharSysView2 *)apicharsys, 0x1c), id * 2) * 0x6c;
  OF(char *, object, 0x54) =
      OF(char *, (CharSysView2 *)apicharsys, 0x20) + id * 0x48;
  velocity = OF(nuvec_s, object, 0x68);
  health = OF(i8, object, 0x15c7);
  hitpoints = OF(u8, object, 0x15c6);
  saved_flag = (OF(u32, object, 0x1fc) >> 13) & 1;
  saved_sprite = OF(i16, object, 0x15ce);
  OF(u32, object, 0x115c) = 0;
  OF(char *, object, 0x1144) = Unk_FindItemByIds(id);
  OF(Unk428c70Bits, object, 0x1414).b14 =
      OF(u32, OF(char *, OF(char *, object, 0x54), 0x24), 0x13c) >> 17;
  FUN_004c51e0((struct Unk4c51e0 *)object);
  saved_ai_flag = (OF(u32, object, 0x1410) >> 25) & 1;
  saved_locator = OF(u32, object, 0x143c);
  route = OF(u8, object, 0x3cc);
  next_route = OF(u8, object, 0x3cd);
  path = OF(Unk427de0Path, object, 0x3e8);
  saved_frame_state = OF(u32, object, 0x1428);
  saved_frame = OF(u32, object, 0x490);
  InitPlayerAI((GameObject_s *)object);
  InitPartyCharacterScript((struct Unk432480Obj *)object, 1);
  ((void (*)(GameObject_s *, i32, i32, i32, i32, i32))PlayerItems_RemoveItems)(
      (GameObject_s *)object, 1, 0, 1, 0, 0);
  FUN_005f52c0((GameObject_s *)object, 0);
  if (saved_sprite != -1) {
    OF(i16, object, 0x15ce) = (i16)saved_sprite;
  }
  OF(f32, object, 0x152c) = 1.0f;
  OF(Unk427de0Flags, object, 0x1410).b25 = saved_ai_flag;
  OF(u32, object, 0x143c) = saved_locator;
  OF(u8, object, 0x3cc) = route;
  OF(u8, object, 0x3cd) = next_route;
  OF(Unk427de0Path, object, 0x3e8) = path;
  OF(u32, object, 0x1428) = saved_frame_state;
  OF(u32, object, 0x490) = saved_frame;
  OF(u32, object, 0x1584) =
      OF(u32, OF(char *, OF(char *, object, 0x54), 0x24), 0x158);
  OF(u8, object, 0x1321) =
      OF(u8, OF(char *, OF(char *, object, 0x54), 0x24), 0x227);
  OF(u8, object, 0x1322) = 4;
  Player_ClearContext((GameObject_s *)object, 1);
  ResetPlayerMoves((GameObject_s *)object);
  FUN_0041e0c0(object);
  ResetAnimPacket((ANIMPACKET_s *)(object + 8), -1);
  Player_ResetContexts((GameObject_s *)object);
  GetTopBot((GameObject_s *)object);
  GameObjectDimensions((GameObject_s *)object);
  OF(f32, object, 0x120c) = 2.0f;
  OF(f32, object, 0x1234) = TOGGLEHOLDTIME;
  OF(u32, object, 0x1410) |= 0x800;
  InitSurfaceInfo((GameObject_s *)object);
  on_surface = SetObjOnSurface((GameObject_s *)object, 1);
  FUN_00486120((GameObject_s *)object);
  FUN_0040f450((GameObject_s *)object);
  OF(f32, object, 0x13fc) = 0.0f;
  OF(f32, object, 0x1400) = 0.0f;
  OF(u32, object, 0x1410) &= 0xff7fffff;
  OF(Unk427de0F1fc, object, 0x1fc).b13 = saved_flag;
  OF(u8, object, 0x15c7) = (u8)health;
  OF(u8, object, 0x15c6) = (u8)hitpoints;
  ResetMiniAnimPacket((MINIANIMPACKET_s *)(object + 0x9f8), -1);
  if (OF(char *, object, 0x114c) != NULL) {
    OF(u8, OF(char *, object, 0x114c), 0) = 0;
  }
  OF(f32, object, 0x11d8) =
      (OF(u32, object, 0x130c) & 0x80000) != 0 ? 1.0 : 0.0;
  OF(u8, object, 0x131d) = 0;
  if (on_surface == 0) {
    OF(f32, object, 0x6c) = velocity.y;
  } else {
    OF(f32, object, 0x11c0) = 0.2f;
  }
  if (context == 0x33 && FUN_005f9990((char *)object, 0) != 0) {
    OF(f32, object, 0x68) = velocity.x;
    OF(f32, object, 0x70) = velocity.z;
  }
  if (OF(f32, object, 0x6c) == 0.0f) {
    OF(f32, object, 0x6c) = -0.1f;
  }
  if (lean_enabled != 0 &&
      (OF(u32, OF(char *, object, 0x54), 4) & 0x2000) != 0) {
    OF(u16, object, 0x1304) = (u16)lean;
  }
  OF(f32, object, 0x230) = OF(f32,
                              OF(char *,
                                 OF(char *, (CharSysView2 *)apicharsys, 0x20) +
                                     OF(i16, object, 0x15b0) * 0x48,
                                 0x24),
                              0xf8);
  OF(f32, object, 0x234) = OF(f32,
                              OF(char *,
                                 OF(char *, (CharSysView2 *)apicharsys, 0x20) +
                                     OF(i16, object, 0x15b0) * 0x48,
                                 0x24),
                              0xfc);
  OF(f32, object, 0x238) = OF(f32,
                              OF(char *,
                                 OF(char *, (CharSysView2 *)apicharsys, 0x20) +
                                     OF(i16, object, 0x15b0) * 0x48,
                                 0x24),
                              0x100);
  OF(f32, object, 0x23c) = OF(f32,
                              OF(char *,
                                 OF(char *, (CharSysView2 *)apicharsys, 0x20) +
                                     OF(i16, object, 0x15b0) * 0x48,
                                 0x24),
                              0x104);
  if (OF(i16, object, 0x15b0) == id_CIVVY) {
    FUN_00426d10(object);
  } else if ((OF(u8, OF(char *, OF(char *, object, 0x54), 0x24), 0x146) & 1) !=
             0) {
    FUN_00426c50(object);
  }
  InitCreatureModelFlags((GameObject_s *)object);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004283a0
void ResetAICreature(GameObject_s *object_, AISYS_s *system) {
  char *object = (char *)object_;
  char *creature;
  char *path_info;
  char *row;
  char *group;
  NUVEC offset;
  i32 angle;
  PLAYERITEMTYPE_s *item;
  if (object == NULL) {
    return;
  }
  FUN_004b8eb0(object_);
  FUN_004d9290((GameObject_s *)object_);
  OF(i16, object, 0x15ce) = -1;
  if (system == NULL) {
    return;
  }
  InitPlayerAI(object_);
  ResetPlayerMoves(object_);
  Player_ClearContext(object_, 1);
  Player_ResetContexts(object_);
  OF(u8, object, 0x15c7) = OF(u8, object, 0x15c6) =
      OF(u8, OF(char *, OF(char *, object, 0x54), 0x24), 0x226);
  OF(u8, object, 0x1321) =
      OF(u8, OF(char *, OF(char *, object, 0x54), 0x24), 0x227);
  OF(u8, object, 0x1322) = 4;
  creature = OF(char *, system, 0x224) + OF(u8, object, 0x3c8) * 0xa8;
  ((void (*)(GameObject_s *, i32, i32, i32, i32, i32))PlayerItems_RemoveItems)(
      object_, 1, 1, 1, 0, 0);
  if (OF(i16, creature, 0x52) >= 0 && OF(i16, creature, 0x52) < 5) {
    {
      item = PlayerItemType_FindFromIx(
          OF(i16, OF(char *, OF(char *, object, 0x54), 0x24),
             0x1cc + OF(i16, creature, 0x52) * 2));
      if (item != NULL) {
        PlayerItems_AddItem(object_, item, NULL, 1, 1, 1, OF(f32, item, 0x40));
      }
    }
  }
  OF(u8, object, 0x344) = OF(u8, creature, 0x56);
  if ((OF(u8, creature, 0x4c) & 1) != 0) {
    OF(u32, object, 0x480) |= 0x80;
  } else {
    OF(u32, object, 0x480) &= ~0x80;
  }
  OF(u32, object, 0x480) &= ~0x40000;
  OF(f32, object, 0x230) = OF(f32, creature, 0x94);
  OF(f32, object, 0x234) = OF(f32, creature, 0x98);
  OF(f32, object, 0x238) = OF(f32, creature, 0x9c);
  OF(f32, object, 0x23c) = OF(f32, creature, 0xa0);
  offset.x = (f32)((OF(u8, object, 0x3d9) + 1) / 2) * OF(f32, creature, 0x5c);
  if ((OF(u8, object, 0x3d9) & 1) != 0) {
    offset.x = -offset.x;
  }
  offset.y = 0.0f;
  offset.z = -OF(f32, creature, 0x60) * (f32)OF(u8, object, 0x3da);
  if (OF(u32, object, 0x494) != 0 && OF(char *, object, 0x444) != NULL) {
    angle = OF(i32, OF(char *, object, 0x444), 0x1c);
    NuVecRotateY(&offset, &offset, angle);
    NuVecAdd(&OF(NUVEC, object, 0x5c), &offset,
             &OF(NUVEC, OF(char *, object, 0x444), 0x10));
    path_info = OF(char *, object, 0x444) + 0x20;
    OF(char *, object, 0x444) = NULL;
  } else {
    angle = OF(i32, creature, 0x2c);
    NuVecRotateY(&offset, &offset, angle);
    NuVecAdd(&OF(NUVEC, object, 0x5c), &offset, &OF(NUVEC, creature, 0x20));
    path_info = creature + 0x30;
  }
  OF(NUVEC, object, 0x80) = OF(NUVEC, object, 0x5c);
  OF(NUVEC, object, 0x98) = OF(NUVEC, object, 0x80);
  plr_lastpos = OF(NUVEC, object, 0x80);
  OF(NUVEC, object, 0x8c) = OF(NUVEC, object, 0x80);
  OF(NUVEC, object, 0x128c) = v000;
  OF(NUVEC, object, 0x68) = OF(NUVEC, object, 0x128c);
  InitSurfaceInfo(object_);
  if (VehicleArea != 0 &&
      (OF(u32, OF(char *, OF(char *, object, 0x54), 0x24), 0x14c) & 0x6000) !=
          0) {
    SetObjOnSurface((GameObject_s *)object, 1);
  } else {
    SetObjOnSurface((GameObject_s *)object, 0);
  }
  OF(u16, object, 0x5a) = OF(u16, object, 0x58) = OF(u16, object, 0x246) =
      (u16)angle;
  NuVecSinCosScale(&OF(f32, object, 0x1464), 1.0f, (u16)angle);
  AISysCharacterSetPath((AIPACKET_s *)(object + 0x290),
                        (AIPATH_s *)OF(void *, path_info, 0));
  AISysCharacterSetPathCnx(
      (AIPACKET_s *)(object + 0x290), &OF(NUVEC, object, 0x5c),
      (AIPATHCNX_s *)OF(void *, path_info, 4), OF(u8, path_info, 8));
  OF(u8, object, 0x257) = 0;
  ((void (*)(AISYS_s *, void *, void *, void *, void *, void *, i32, void *,
             void *))AIScriptProcessorInit)(WORLD->aiSys2bf8, object + 0x290,
                                            object + 0x290, creature,
                                            creature + 0x10, 0, 1, 0, 0);
  OF(i16, object, 0x3b4) = -1;
  OF(u8, object, 0x3cc) = 0xff;
  OF(u8, object, 0x3cd) = 0;
  AISysGetCharacterPathPos(WORLD->aiSys2bf8, (GameObject_s *)object,
                           (AIPACKET_s *)(object + 0x290), 0xff,
                           OF(i8, object, 0x24d));
  ResetAnimPacket((ANIMPACKET_s *)(object + 8), OF(i16, object, 0x162c));
  SetAnimTimeRandom((CHARACTERMODEL_s *)OF(void *, object, 0x50),
                    (ANIMPACKET_s *)(object + 8));
  OF(NUVEC, object, 0x394) = OF(NUVEC, object, 0x5c);
  OF(f32, object, 0x3a0) = 0.0f;
  OF(f32, object, 0x15d4) = 0.0f;
  OF(u32, object, 0x480) &= ~0x1000000;
  OF(u32, object, 0x418) = 0;
  OF(u8, object, 0x15ca) = 0;
  OF(u8, object, 0x15cb) = 0;
  PortalGameObject(object_, 1, 1, -1, WORLD->scn140);
  OF(u32, object, 0x1fc) |= 0x1000;
  ++OF(u32, object, 0x494);
  OF(u8, object, 0x3ce) = 2;
  group = OF(char *, object, 0x3d4);
  if (group != NULL) {
    OF(u32, group, 0x4c) |= (u32)((u64)1 << OF(u8, object, 0x3d8));
    row = OF(char *, object, 0x3d4) + 0x54 + OF(u8, object, 0x3da) * 56;
    OF(u8, row, 0x31) |=
        (u8)((u64)1 << (OF(u8, object, 0x3d8) -
                        OF(u8, creature, 0x55) * OF(u8, object, 0x3da)));
    if (OF(u8, object, 0x3d9) == 0) {
      OF(NUVEC, row, 0x1c) = OF(NUVEC, object, 0x5c);
      OF(Unk4283a0PathInfo, row, 0) = OF(Unk4283a0PathInfo, object, 0x3e8);
      OF(u32, row, 0x28) = OF(u16, object, 0x246);
      OF(u32, row, 0x34) &= ~2u;
      OF(u32, row, 0x2c) = 0;
    }
  }
  OF(NUVEC, object, 0x1b4) = OF(NUVEC, object, 0x5c);
  OF(NUVEC, object, 0x1608) = OF(NUVEC, object, 0x5c);
  if ((OF(u8, object, 0x1580) & 0x10) != 0 &&
      OF(u32, OF(char *, OF(char *, object, 0x50), 0xc), 0x104) != 0) {
    OF(f32, object, 0x98c) = 1000000000.0f;
    OF(u8, object, 0x9db) = 0x17;
    OF(u16, object, 0x9d0) = 0x41;
    ResetAnimPacket((ANIMPACKET_s *)(object + 8), 0x41);
  }
}

// FUNCTION: LEGOBATMAN 0x00428a60
void ResetAICreatures(AISYS_s *system) {
  AIObjView *object;
  AICreatureView *creature;
  i32 index;
  if (system == NULL || (((AISystemView *)system)->reset_flags & 1) != 0) {
    return;
  }
  ((AISystemView *)system)->reset_flags |= 1;
  object = (AIObjView *)Obj;
  for (index = 0; index < HIGHGAMEOBJECT; ++index, ++object) {
    if ((object->flags_1fc_word & 1) == 0 || !object->creature) {
      continue;
    }
    object->flags_1fc_word &= ~0x1000u;
    if (((AIWorldView *)WORLD)->level_progress != NULL &&
        (((u64)1 << index) &
         ((AIWorldView *)WORLD)->level_progress->disabled_ai_objects) != 0) {
      object->dead = 1;
    } else {
      creature = &((AISystemView *)system)->creatures[object->creature_index];
      object->respawn_count = 0;
      object->reset_mode = 0;
      ((void (*)(AISYS_s *, void *, void *, void *, void *, void *, i32, void *,
                 void *))AIScriptProcessorInit)(
          WORLD->aiSys2bf8, object->ai_packet, object->ai_packet, creature,
          creature->script_name, (void *)"InActive", 1, NULL, NULL);
      if (object->state != NULL && object->state->name != NULL &&
          NuStrICmp(object->state->name, "InActive") == 0) {
        creature->activation_type = 2;
      }
      if (creature->activation_type != 0) {
        continue;
      }
      if ((u8)((char *)Game_)[1] >= creature->activation_difficulty) {
        if (creature->count > 1 && creature->start_stagger > 0.0f &&
            object->group_member_index != 0) {
          object->spawn_delay =
              (f32)object->group_member_index * creature->start_stagger;
          object->reset_mode = 1;
        } else {
          ResetAICreature((GameObject_s *)object, system);
        }
        continue;
      }
    }
    object->reset_mode = 4;
  }
}
GAMEPAD_s *GamePad_Allocate(void);
void Unk4c51b0_Clear(struct Unk4c51b0 *p);
void FUN_005f1380(char *o);

// FUNCTION: LEGOBATMAN 0x00428c70
i32 InitCreature(GameObject_s *object_, i32 id, i32 parameter) {
  char *object = (char *)object_;
  char *character;
  nuvec_s start;
  char **animations;
  char *pad;
  i32 animation;
  addcreature_override_id_check = 0;
  if (id < 0) {
    return 0;
  }
  if (id >= 0x148) {
    return 0;
  }
  if (OF(i16, OF(char *, (CharSysView2 *)apicharsys, 0x1c), id * 2) == -1) {
    return 0;
  }
  OF(char *, object, 0x54) =
      OF(char *, (CharSysView2 *)apicharsys, 0x20) + id * 0x48;
  OF(u32, object, 0x1584) =
      OF(u32, OF(char *, OF(char *, object, 0x54), 0x24), 0x158);
  OF(u32, object, 0x1f8) = 0;
  OF(i16, object, 0x15bc) = -1;
  memset(object + 0x8c8, 0, 0xa90);
  OF(i8, object, 0x24c) = -1;
  OF(i8, object, 0x9ef) = -1;
  start = *(nuvec_s *)Player_StartPos((GameObject_s *)object);
  OF(u32, object, 0x1f8) |= 2;
  if (parameter != 0) {
    OF(u32, object, 0x1f8) |= 0x4000;
  }
  if ((OF(u32, (char *)WORLD->current_level, 0x64) & 0x40000) == 0) {
    OF(u32, object, 0x1f8) |= 0x40;
  }
  pad = (char *)GamePad_Allocate();
  OF(char *, object, 0x112c) = pad;
  OF(u8, pad, 0x25) = 1;
  OF(u8, object, 0x15c7) = OF(u8, object, 0x15c6) =
      OF(u8, OF(char *, OF(char *, object, 0x54), 0x24), 0x226);
  Unk4c51b0_Clear((struct Unk4c51b0 *)object);
  FUN_0041db30((GameObject_s *)object, OF(char *, object, 0x54));
  OF(nuvec_s, object, 0x200) = v000;
  OF(u8, object, 0x1321) =
      OF(u8, OF(char *, OF(char *, object, 0x54), 0x24), 0x227);
  OF(u8, object, 0x1322) = 4;
  OF(i16, object, 0x15b0) = (i16)id;
  OF(char *, object, 0x50) =
      OF(char *, (CharSysView2 *)apicharsys, 0x18) +
      OF(i16, OF(char *, (CharSysView2 *)apicharsys, 0x1c), id * 2) * 0x6c;
  OF(char *, object, 0x1144) = Unk_FindItemByIds((i16)id);
  OF(u8, object, 0x3c8) = 0xff;
  FUN_0041e0c0(object);
  OF(f32, object, 0x1540) = 0.5f;
  OF(nuvec_s, object, 0x8c) = start;
  OF(nuvec_s, object, 0x5c) = start;
  OF(nuvec_s, object, 0x98) = start;
  OF(nuvec_s, object, 0x80) = start;
  GetTopBot((GameObject_s *)object);
  GameObjectDimensions((GameObject_s *)object);
  FUN_00423780(object, 1);
  OF(i16, object, 0x3e) = OF(u16, object, 0x162c);
  if (OF(char *, object, 0x50) != NULL) {
    animations = OF(char **, OF(char *, object, 0x50), 0xc);
    if (animations[OF(i16, object, 0x3e)] == NULL) {
      for (animation = 0; animation < 0x1a3; ++animation, ++animations) {
        if (*animations != NULL) {
          break;
        }
      }
      if (animation < 0x1a3) {
        OF(i16, object, 0x3e) = (i16)animation;
      }
    }
  }
  ResetAnimPacket((ANIMPACKET_s *)(object + 8), OF(i16, object, 0x3e));
  ResetCharacterIdle((GameObject_s *)object, 2, OF(i16, object, 0x162c));
  FUN_0063e260(object + 0x5c, object + 0x530, WORLD->rtl_set);
  OF(f32, object, 0x3b0) = OF(f32, object, 0x1dc) + default_mover_extra;
  GameObjectOrigin((GameObject_s *)object);
  OF(nuvec_s, object, 0x1b4) = OF(nuvec_s, object, 0x5c);
  OF(nuvec_s, object, 0x1608) = OF(nuvec_s, object, 0x5c);
  OF(Unk428c70Bits, object, 0x1414).b14 =
      OF(u32, OF(char *, OF(char *, object, 0x54), 0x24), 0x13c) >> 17;
  FUN_004c51e0((struct Unk4c51e0 *)object);
  if (OF(i16, object, 0x15b0) == id_CIVVY) {
    FUN_00426d10(object);
  } else if ((OF(u8, OF(char *, OF(char *, object, 0x54), 0x24), 0x146) & 1) !=
             0) {
    FUN_00426c50(object);
  }
  InitCreatureModelFlags((GameObject_s *)object);
  FUN_005f1380(object + 0xa20);
  return 1;
}

// Called through a constant heavy wrapper that must not inline it.
// FUNCTION: LEGOBATMAN 0x00429060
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
      (OF(u8, OF(char *, OF(char *, object, 0x54), 0x24), 0x144) & 8) != 0 &&
      Cheat_IsOn(&g_unk00936f10[CHEAT_TOWDEATHSTAR]) && g_unk0096323c != -1 &&
      WORLD->lev_objs[g_unk0096323c].active != 0) {
    ResetShadowMapRendering();
    special_matrix = *matrix;
    drag_bomb = 1;
    NuSpecialDrawAt((nuhspecial_s *)&WORLD->lev_objs[g_unk0096323c].special,
                    &special_matrix);
    if (reflection != NULL) {
      special_matrix = *reflection;
      NuRndrStartReflectionRender(1);
      NuSpecialDrawAt((nuhspecial_s *)&WORLD->lev_objs[g_unk0096323c].special,
                      &special_matrix);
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
  if (object != NULL && (OF(u32, OF(char *, object, 0x54), 4) & 0x10000) != 0) {
    OF(u8, OF(char *, model, 4), 0x1a0) = 0;
    if (reflection != NULL) {
      ConfigureComplexShadow((UnkShadowObj *)object);
      complex_shadow = 1;
    }
  } else {
    OF(u8, OF(char *, model, 4), 0x1a0) = 1;
  }
  drawcharactermodel_keepmergeaction = g_unk009c5980;
  (*(void **)&MakeLayerList) =
      OF(void *, (GCDataView2 *)GCDataList, OF(i16, model, 0) * 0x240);
  if (character_data == NULL && object != NULL) {
    character_data = OF(void *, object, 0x54);
  }
  result = FUN_0059b990(
      model, character_data, animation, matrix, secondary, reflection, NULL,
      auxiliary, object, flags,
      object != NULL && g_unk00961b30 != 0 ? object + 0x1470 : NULL,
      object != NULL && g_unk00961b30 != 0 ? OF(u8, object, 0x15c5) : 0, Paused,
      FRAMETIME, &output_matrices, (void *)FUN_00439de0, WORLD->p138);
  if (result == 0) {
    if (object != NULL && auxiliary != NULL && OF(i32, object, 0x1164) == 0) {
      for (i = 0; i < 20; i++) {
        if (OF(void *, model, 0x14 + i * 4) != NULL) {
          auxiliary[i] = OF(numtx_s, object, 0xb8);
          OF(nuvec_s, &auxiliary[i], 0x30) = OF(nuvec_s, object, 0x80);
          auxiliary[i].m31 = auxiliary[i].m31 - (OF(f32, object, 0x1528) +
                                                 OF(f32, object, 0x1524)) *
                                                    OF(f32, object, 0xa8) * 0.5;
        }
      }
    }
  } else if (object == NULL ||
             ((OF(u32, object, 0x1410) & 0x40000000) == 0 &&
              (OF(u32, OF(char *, object, 0x54), 4) & 0x10000) == 0)) {
    if (secondary != NULL && object != NULL) {
      level_alpha = OF(u8, (char *)WORLD->current_level, 0xa9);
      if (level_alpha > 0 && OF(f32, object, 0x1554) > 0.0f &&
          OF(f32, object, 0x1450) > 0.0f &&
          (OF(f32, object, 0x220) == -1.0f ||
           (LayerTypes[OF(i8, object, 0x24f)].flags & 1) == 0) &&
          g_unk00964e54 != 0) {
        config = OF(char *, OF(char *, object, 0x54), 0x24);
        if (OF(u8, config, 0x1da) < 0xff) {
          alpha = OF(u8, config, 0x1da);
        } else {
          alpha = level_alpha;
        }
        if (alpha > 0) {
          if (OF(f32, config, 0x120) < 99.0f) {
            radius = OF(f32, config, 0x120);
          } else {
            radius = OF(f32, OF(char *, object, 0x54), 0x30);
          }
          if (radius > 0.0f) {
            radius = FUN_0042e480((struct Unk42e480 *)object) * radius;
            FUN_007328a0((nuvec_s *)&secondary->m30,
                         OF(f32, object, 0xa8) * radius,
                         (i32)(alpha * OF(f32, object, 0x1554) *
                               OF(f32, object, 0x1450)),
                         OF(u16, object, 0x159e), 0, OF(u16, object, 0x15a0));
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
// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;
// GLOBAL: LEGOBATMAN 0x00aca580
extern i32 g_unk00aca580;
void FUN_005e1ed0(struct Unk5e1ed0 *p, nuvec_s *out_);
void FUN_005adeb0(char *object, nuvec_s *out);
void FUN_00606d60(struct CamPosView *p, nuvec_s *out_);
void NuMtxPreRotateZ(numtx_s *m, i32 a);
void FUN_004be180(JObj *object, numtx_s *m);
void FUN_006928c0(nuvec_s *out, nuvec_s *v, numtx_s *m);
i32 MatrixReflection(void *matrix, i32 axis, f32 plane, f32 override_plane,
                     void *out);

// FUNCTION: LEGOBATMAN 0x00429ab0
i32 DrawGameObjectsProcess(void) {
  char *object;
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
  object = (char *)Obj;
  for (index = 0; index < HIGHGAMEOBJECT; index++, object += 0x1648) {
    OF(u32, object, 0x1f8) |= 0x800;
    if ((OF(u32, object, 0x1fc) & 1) == 0 ||
        (OF(u32, object, 0x1fc) & 0x1000) == 0) {
      continue;
    }
    if (OF(u8, object, 0x15bf) != 0) {
      OF(u8, object, 0x15bf)--;
      continue;
    }
    OF(u32, object, 0x1310) &= ~0x20u;
    OF(Unk429ab0Bits, object, 0x130c).b29 = OF(u8, object, 0x258);
    OF(u8, object, 0x258) = 0;
    OF(u32, object, 0x1fc) &= ~0x200000u;
    if (OF(u8, object, 0x257) != 0 &&
        (OF(f32, object, 0x1544) > 0.0f || OF(f32, object, 0x1540) == 0.0f)) {
      continue;
    }
    if ((OF(u32, object, 0x130c) & 0x20) != 0 &&
        OF(u8, object, 0x9db) != 0x23 && OF(u8, object, 0x9db) != 0x24) {
      continue;
    }
    if (OF(u8, object, 0x9db) == 0xf && OF(u8, object, 0x9d9) == 1 &&
        OF(char *, object, 0x9bc) != NULL &&
        (OF(u8, OF(char *, object, 0x9bc), 0xae) & 4) == 0) {
      continue;
    }
    if (OF(u8, object, 0x9db) == 0x68 && OF(u8, object, 0x9d9) == 1) {
      continue;
    }
    if (OF(u8, object, 0x9db) == 0x3b) {
      continue;
    }
    if (OF(u8, object, 0x9db) == 0x39) {
      continue;
    }
    if (OF(u8, object, 0x9db) == 0x71 && (OF(u8, object, 0x9e4) & 1) != 0) {
      continue;
    }
    if (OF(u8, object, 0x9db) == 0x5b) {
      FUN_005e1ed0((struct Unk5e1ed0 *)object, &position);
    } else if (OF(u8, object, 0x9db) == 0x46 || OF(u8, object, 0x9db) == 0x6b ||
               OF(u8, object, 0x9db) == 0x6c) {
      FUN_005adeb0(object, &position);
    } else if (OF(u8, object, 0x9db) == 0x62) {
      FUN_00606d60((struct CamPosView *)object, &position);
    } else {
      position = OF(nuvec_s, object, 0x5c);
    }
    if ((OF(u32, object, 0x1f8) & 0x100) != 0) {
      position.y = OF(f32, object, 0x1524) * OF(f32, object, 0xa8) + position.y;
    }
    NuVecAdd(&position, &position, &OF(nuvec_s, object, 0x13ac));
    OF(Unk429ab0Bits, object, 0x1414).b11 = OF(u8, object, 0x254);
    OF(u8, object, 0x254) = 1;
    scale.x = OF(f32, object, 0xa8);
    drop_scale = FUN_0042e480((struct Unk42e480 *)object);
    scale.x = drop_scale * scale.x;
    scale.y = scale.z = scale.x;
    NuMtxSetScale(&matrix, &scale);
    switch (OF(u8, object, 0x15c2)) {
    case 0:
      NuMtxSetRotationYInline(&orientation.m00, 0x8000);
      if (OF(u16, object, 0x244) != 0) {
        NuMtxRotateXInline(&orientation.m00, OF(u16, object, 0x244));
      }
      angle = OF(u16, object, 0x246);
      if (angle != 0) {
        NuMtxRotateYInline(&orientation.m00, angle);
      }
      if (OF(u16, object, 0x248) != 0) {
        NuMtxRotateZInline(&orientation.m00, OF(u16, object, 0x248));
      }
      NuMtxMulVU0(&matrix, &matrix, &orientation);
      NuMtxTranslate(&matrix, &position);
      break;
    case 1:
      NuMtxSetRotationYInline(&orientation.m00,
                              OF(u16, object, 0x246) + 0x8000);
      if (OF(u16, object, 0x244) != 0) {
        NuMtxRotateXInline(&orientation.m00, OF(u16, object, 0x244));
      }
      if (OF(u16, object, 0x248) != 0) {
        NuMtxRotateZInline(&orientation.m00, OF(u16, object, 0x248));
      }
      NuMtxMulVU0(&matrix, &matrix, &orientation);
      NuMtxTranslate(&matrix, &position);
      break;
    case 3:
      NuMtxSetRotationYInline(&orientation.m00, 0x8000);
      if (OF(u16, object, 0x248) != 0) {
        NuMtxRotateZInline(&orientation.m00, OF(u16, object, 0x248));
      }
      if (OF(u16, object, 0x244) != 0) {
        NuMtxRotateXInline(&orientation.m00, OF(u16, object, 0x244));
      }
      angle = OF(u16, object, 0x246);
      if (angle != 0) {
        NuMtxRotateYInline(&orientation.m00, angle);
      }
      NuMtxMulVU0(&matrix, &matrix, &orientation);
      NuMtxTranslate(&matrix, &position);
      break;
    case 4:
      matrix = OF(numtx_s, object, 0x1098);
      NuMtxPreScale(&matrix, &scale);
      NuMtxPreRotateY(&matrix, 0x8000);
      NuMtxTranslate(&matrix, &position);
      break;
    case 5:
      matrix = OF(numtx_s, object, 0x1098);
      NuMtxPreScale(&matrix, &scale);
      NuMtxPreRotateY(&matrix, 0x8000);
      break;
    default:
      NuMtxSetRotationYInline(&orientation.m00,
                              OF(u16, object, 0x246) + 0x8000);
      if (OF(u16, object, 0x248) != 0) {
        NuMtxRotateZInline(&orientation.m00, OF(u16, object, 0x248));
      }
      if (OF(u16, object, 0x244) != 0) {
        NuMtxRotateXInline(&orientation.m00, OF(u16, object, 0x244));
      }
      NuMtxMulVU0(&matrix, &matrix, &orientation);
      NuMtxTranslate(&matrix, &position);
      break;
    }
    if (OF(i16, object, 0x1304) != 0) {
      NuMtxPreRotateZ(&matrix, OF(i16, object, 0x1304));
    }
    if (OF(i16, object, 0x1306) != 0) {
      NuMtxPreRotateX(&matrix, OF(i16, object, 0x1306));
    }
    if (OF(i16, object, 0x1308) != 0) {
      NuMtxPreRotateY(&matrix, OF(i16, object, 0x1308));
    }
    FUN_004be180((JObj *)object, &matrix);
    if (OF(u8, object, 0x15c2) != 4 &&
        (OF(u8, object, 0x9db) == 0x23 || OF(u8, object, 0x9db) == 0x24)) {
      offset = OF(f32, OF(char *, object, 0x54), 0x3c) *
               OF(f32, OF(char *, object, 0x54), 0x30) * 7.5;
      if (OF(u8, object, 0x9db) == 0x23) {
        offset = (1.0f - drop_scale) * offset;
      } else {
        offset = -((1.0f - drop_scale) * offset);
      }
      FUN_006928c0(&displacement, &v001, &orientation);
      NuVecScale(&displacement, &displacement, offset);
      NuVecAdd((nuvec_s *)&matrix.m30, (nuvec_s *)&matrix.m30, &displacement);
    }
    OF(numtx_s, object, 0xb8) = matrix;
    if (scale.x == 0.0f && scale.y == 0.0f && scale.z == 0.0f) {
      OF(u8, object, 0x254) = 0;
      continue;
    }
    if (OF(i32, object, 0x1164) == 1 || OF(i32, object, 0x1164) == 2 ||
        (OF(u16, object, 0x15b0) == id_POLICECHOPPERBOSS &&
         g_unk00aca580 != 0)) {
      OF(u32, object, 0x1fc) |= 0x200000;
    }
    OF(u32, object, 0x1f8) ^= 0x800;
    OF(u32, object, 0x1410) &= ~0x200000u;
    OF(u8, object, 0x15c4) = 0;
    if (OF(u8, object, 0x15c3) != 0 && OF(f32, object, 0x1548) != 2000000.0 &&
        OF(f32, object, 0x1550) <
            (f32)OF(u8, (char *)WORLD->current_level, 0xdd)) {
      OF(u8, object, 0x15c4) = (u8)MatrixReflection(
          &matrix, OF(u8, object, 0x15c3), OF(f32, object, 0x1548),
          OF(f32, (char *)WORLD->current_level, 0xd0), &reflected);
      OF(numtx_s, object, 0x138) = reflected;
    }
    if (OF(u8, object, 0x257) == 0 && OF(f32, object, 0x21c) != 2000000.0 &&
        (OF(u32, object, 0x1f8) & 0x40) != 0 &&
        OF(i32, OF(char *, OF(char *, object, 0x54), 0x24), 0x174) == 0) {
      NuMtxCopyInline(&shadow.m00, &vumtx_identity.m00);
      NuMtxRotateYInline(&shadow.m00, OF(u16, object, 0x246) + 0x8000);
      if (OF(u16, object, 0x15a0) != 0) {
        NuMtxRotateZInline(&shadow.m00, OF(u16, object, 0x15a0));
      }
      if (OF(u16, object, 0x159e) != 0) {
        NuMtxRotateXInline(&shadow.m00, OF(u16, object, 0x159e));
      }
      shadow.m30 = OF(f32, object, 0x5c);
      OF(u32, object, 0x1410) |= 0x200000;
      shadow.m31 = OF(f32, object, 0x21c) + (f64)0.005f;
      shadow.m32 = OF(f32, object, 0x64);
      OF(numtx_s, object, 0xf8) = shadow;
    }
  }
  return 0;
}

// Player item holders (4 slots): draws each held item's object at its joint
// matrix, plus an optional reflection pass.
struct Unk42a440P24 {
  char pad0[0x148];
  u8 f148;
  char pad149[0x1ca - 0x149];
  i16 f1ca;
  char pad1cc[0x1ec - 0x1cc];
  i8 slots[4]; // 0x1ec
};
struct Unk42a440P54 {
  char pad0[4];
  u8 f4;
  char pad5[0x24 - 5];
  Unk42a440P24 *f24;
};
struct Unk42a440Obj {
  char pad0[0x50];
  char *f50;
  Unk42a440P54 *f54;
  char pad58[0x24c - 0x58];
  u8 f24c;
  char pad24d[0x9db - 0x24d];
  u8 f9db;
  char pad9dc[0x10e4 - 0x9dc];
  f32 f10e4[3];
  char pad10f0[0x1548 - 0x10f0];
  f32 f1548;
  char pad154c[0x15b0 - 0x154c];
  u16 f15b0;
  char pad15b2[0x15c3 - 0x15b2];
  u8 f15c3;
};
struct Unk42a440World {
  char pad0[0x12c];
  struct {
    char pad[0xd0];
    f32 fd0;
  } *f12c;
  char pad130[0x2b04 - 0x130];
  char *f2b04;
};

i32 LevelObject_GetReflection(i32 index);

i32 FUN_00426f80(Unk426f80Obj *obj);
// FUNCTION: LEGOBATMAN 0x0042a440
static void DrawWeapons(Unk42a440Obj *o, i32 draw_reflection, f32 scale) {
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
  if (scale <= 0.0f || (o->f54->f24->f148 & 2)) {
    return;
  }
  for (slot = 0; slot < 4; slot++) {
    Unk42a440P24 *p24 = o->f54->f24;
    i32 idx = p24->slots[slot];
    i32 count;
    i32 i;
    if (idx == -1 || *(i32 *)(o->f50 + idx * 4 + 0x14) == 0) {
      continue;
    }
    {
      i32 flag_a = 0;
      i32 flag_c = 0;
      i32 flag_b = 0;
      i32 flag_d = 0;
      if (mid == 0) {
        ids[0] = p24->f1ca;
      }
      if (ids[0] != -1) {
        if (ids[0] == 0x5a || ids[0] == 0x5c || ids[0] == 0x5e ||
            ids[0] == 0x60) {
          if (o->f24c != 0xff && Cheat_IsOn(&g_unk00936f10[CHEAT_DARKSIDE])) {
            flag_a = 1;
          } else if (o->f24c != 0xff && FUN_00426f80((Unk426f80Obj *)o) != 0) {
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
      } else if (o->f15b0 == id_HENCHMAN) {
        ids[0] = 9;
      } else if (o->f9db == 0x56) {
        ids[0] = 0xdb;
      } else if (o->f54->f4 & 0x80) {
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
        numtx_s *src = (numtx_s *)((char *)o + idx * 0x40 + 0xb98);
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
              mtx1.m30 = o->f10e4[0] + mtx1.m30;
              mtx1.m31 = o->f10e4[1] + mtx1.m31;
              mtx1.m32 = o->f10e4[2] + mtx1.m32;
            }
            m = (ids[i] == main_id) ? &mtx2 : &mtx1;
            Draw3DObjectMtx(0, ids[i], m);
            if (draw_reflection != 0) {
              i32 r = refl[i];
              if (r == -1 || *(u8 *)(((Unk42a440World *)WORLD)->f2b04 + r * 16 +
                                     0xe) == 0) {
                r = ids[i];
              }
              if (MatrixReflection(m, o->f15c3, o->f1548,
                                   ((Unk42a440World *)WORLD)->f12c->fd0,
                                   &mtx3) != 0) {
                NuRndrStartReflectionRender(0);
                Draw3DObjectMtx(0, r, &mtx3);
                NuRndrEndReflectionRender();
              }
            }
          } else if (spec[i] != 0) {
            if (i == 3) {
              mtx1.m30 = o->f10e4[0] + mtx1.m30;
              mtx1.m31 = o->f10e4[1] + mtx1.m31;
              mtx1.m32 = o->f10e4[2] + mtx1.m32;
            }
            NuSpecialDrawAt((nuhspecial_s *)spec[i], &mtx1);
          }
        }
      }
    }
  }
}

struct Unk42a990Obj {
  char pad0[0x50];
  char *f50;
  char pad54[0x1548 - 0x54];
  f32 f1548;
  char pad154c[0x15c3 - 0x154c];
  u8 f15c3;
  u8 f15c4;
};
struct Unk42a990CharSys {
  char pad0[0x18];
  char *f18;
  u16 *f1c;
};
struct Unk42a990WorldPlayer {
  char padd[0xd0];
  f32 fd0;
};
struct Unk42a990World {
  char pad0[0x12c];
  Unk42a990WorldPlayer *f12c;
};

i32 MatrixReflection(numtx_s *matrix, i32 axis, f32 plane, f32 override_plane,
                     numtx_s *result);

// FUNCTION: LEGOBATMAN 0x0042a990
static void FUN_0042a990(i32 locator, numtx_s *override_matrix,
                         Unk42a990Obj *obj, i32 ci, numtx_s *joints, i32 a4,
                         i32 reflect, i32 a6, i32 a7) {
  i16 model_index;
  char *model;
  numtx_s matrix;
  numtx_s reflected;
  numtx_s *reflection;
  if (override_matrix == 0 &&
      (locator == -1 || *(i32 *)(obj->f50 + locator * 4 + 0x14) == 0)) {
    return;
  }
  model_index = ((Unk42a990CharSys *)(CharSysView2 *)apicharsys)->f1c[ci];
  if (model_index == -1) {
    return;
  }
  model = ((Unk42a990CharSys *)(CharSysView2 *)apicharsys)->f18 +
          model_index * 0x6c;
  if (override_matrix != 0) {
    matrix = *override_matrix;
  } else {
    matrix = joints[locator];
  }
  if (reflect != 0 && obj->f15c4 != 0 && obj->f1548 != 2000000.0 &&
      MatrixReflection(&matrix, obj->f15c3, obj->f1548,
                       ((Unk42a990World *)WORLD)->f12c->fd0, &reflected) != 0) {
    reflection = &reflected;
  } else {
    reflection = 0;
  }
  GameDrawCharacterModel((char *)model, (void *)a6, (numtx_s *)&matrix, 0,
                         (numtx_s *)reflection, (numtx_s *)a4, 0, a7, 0);
}

// FUNCTION: LEGOBATMAN 0x0042aaf0
void FUN_0042aaf0(Unk42a990Obj *obj, i32 a2, i32 locator, numtx_s *a4, i32 a5,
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

// FUNCTION: LEGOBATMAN 0x0042ab30
void FUN_0042ab30(Unk42a990Obj *obj, numtx_s *joints, i32 a3) {
  Unk42ab30Packet packet;
  numtx_s *override_matrix = 0;
  i32 a4 = 0;
  i32 locator = OF(i8, OF(char *, OF(char *, obj, 0x54), 0x24), 0x221);
  i32 ci;
  WorldInfo_CurrentlyActive();
  char *held = OF(char *, obj, 0x1144);
  if (held != 0 && (OF(u8, held, 0x14) & 2)) {
    if (OF(i32, obj, 0x1158) != 0 && OF(u8, obj, 0x9db) == 0x3b)
      return;
    ci = id_GLIDEPACK;
    AnimPacket_MiniToFull((MINIANIMPACKET_s *)((char *)obj + 0x9f8),
                          (ANIMPACKET_s *)&packet);
    a4 = OF(i32, obj, 0x134c);
  } else if (OF(u16, obj, 0x15b0) == (u16)id_PENGUIN) {
    ci = id_UMBRELLA;
    AnimPacket_MiniToFull((MINIANIMPACKET_s *)((char *)obj + 0x9f8),
                          (ANIMPACKET_s *)&packet);
  } else if ((OF(u32, OF(char *, OF(char *, obj, 0x54), 0x24), 0x148) &
              0x200) &&
             !(OF(u32, obj, 0x1418) & 0x400000) &&
             Unk59b640((Unk59b640Info *)((char *)obj + 8), OF(i16, obj, 0x15b0),
                       id_WHIP)) {
    ci = id_WHIP;
    packet = OF(Unk42ab30Packet, obj, 8);
    if (locator == -1 || OF(i32, obj->f50 + locator * 4, 0x14) == 0)
      override_matrix = (numtx_s *)((char *)obj + 0xb8);
  } else {
    return;
  }
  if (ci == -1)
    return;
  i32 anim = CurrentAnim((ANIMPACKET_s *)((char *)obj + 8));
  if (anim == -1)
    return;
  if (OF(u32 **, obj->f50, 8)[anim] != 0 &&
      (OF(u32 **, obj->f50, 8)[anim][1] & 0x2000000))
    return;
  FUN_0042a990(locator, override_matrix, obj, ci, joints, a4, obj->f15c4,
               (i32)&packet, -1);
}

struct GAMECHARACTERDATA_s;
void FUN_00610df0(struct Obj00610df0 *obj, f32 *matrices);
void FUN_0042ab30(Unk42a990Obj *obj, numtx_s *joints, i32 a3);
u32 FUN_004269a0(u32 bits, Unk4269a0Obj *obj);
void CharMiniKit_Draw(i32 id, NUMTX *matrix, i32 reflection_axis,
                      f32 reflection_plane, f32 reflection_height);
void CharScene_Draw(struct CSWORLD_s *world, i32 id, struct numtx_s *mtx,
                    struct numtx_s *reflection_mtx);
i16 Detonators_GetBombLight(i16 bomb);
void GizDrawBuildItPiece(GameObject_s *object, i32 draw_reflection);
i32 Unk_SelectIndex_0040e190(struct Unk0040e190Obj *obj);
void SelectModeValues(i32 mode, i16 *a, i16 *b);
void FUN_005aa370(i32 a, i32 b);
void FUN_006071b0(struct WhipDrawObj *o);
void FUN_006458d0(GameObject_s *obj);
void Unk_004fecd0(struct Unk004fecd0Obj *obj);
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
struct GAMECHARACTERDATA_s;
float NuFloatRand(struct NURAND *rand);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void *AddGameMessage(char *text, nuvec_s *position, float scale,
                     nuvec_s *target_position, float target_scale,
                     unsigned char red, unsigned char green, unsigned char blue,
                     u32 flags, float duration);
void FUN_00430970(struct Unk430970Obj *obj);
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
// GLOBAL: LEGOBATMAN 0x00961974
extern i16 g_unk00961974;
// GLOBAL: LEGOBATMAN 0x00aca578
extern i32 BonusArea;
// GLOBAL: LEGOBATMAN 0x009652cc
extern f32 AreaPickupScale;
// GLOBAL: LEGOBATMAN 0x00ab0598
extern i32 dco_locatorposonly;
// GLOBAL: LEGOBATMAN 0x00ab0594
extern u16 dco_prerotatez;
// GLOBAL: LEGOBATMAN 0x00ab059c
extern i32 dco_normalize;
// GLOBAL: LEGOBATMAN 0x00961c5c
extern f32 BoltShootParameter;
// GLOBAL: LEGOBATMAN 0x00964bc4
extern f32 ForceGlowTime;
// GLOBAL: LEGOBATMAN 0x00a96078
extern f32 g_unk00a96078;
// GLOBAL: LEGOBATMAN 0x0095f730
extern u32 g_unk0095f730;
// GLOBAL: LEGOBATMAN 0x0095f72c
extern u32 g_unk0095f72c;
// GLOBAL: LEGOBATMAN 0x00ab39cc
struct vufnt_s;
extern vufnt_s *InteractiveDisplayQFont3DZ;
// GLOBAL: LEGOBATMAN 0x0095fd58
extern NURAND_s GAMERAND;

static __forceinline i32 RemoteNumberText_Find(char *obj) {
  for (i32 i = 0; i < 3; i++) {
    if (g_unk00935750[i].character != 0 &&
        OF(i16, obj, 0x15b0) == *g_unk00935750[i].character) {
      return i;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x0042ad10
static void FUN_0042ad10(void *object) {
  char *obj = (char *)object;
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
  char *carried = OF(char *, obj, 0x1158);
  if (carried != 0 && OF(u8, obj, 0x9db) != 0x3b &&
      (OF(u32, obj, 0x1418) & 0x800) == 0 && OF(u8, obj, 0x9db) != 0x6a &&
      (OF(u32, OF(char *, OF(char *, obj, 0x54), 0x24), 0x148) & 0x80000) ==
          0) {
    OF(u8, carried, 0x15c4) = OF(u8, obj, 0x15c4);
    OF(u8, carried, 0x15c3) = OF(u8, obj, 0x15c3);
    OF(f32, carried, 0x1548) = OF(f32, obj, 0x1548);
    i32 locator = OF(i8, OF(char *, OF(char *, obj, 0x54), 0x24), 0x21a);
    if (locator != -1 &&
        OF(i32, OF(char *, obj, 0x50) + locator * 4, 0x14) != 0) {
      matrix = OF(numtx_s, obj + locator * 0x40, 0xb98);
    } else {
      carried_pos.y = OF(f32, obj, 0x1e0);
      carried_pos.x = 0.0f;
      NuVecMtxRotate(&carried_pos, &carried_pos, (numtx_s *)(obj + 0xb8));
      NuVecAdd(&carried_pos, &carried_pos, (nuvec_s *)(obj + 0x80));
      matrix = OF(numtx_s, obj, 0xb8);
      *(nuvec_s *)&matrix.m30 = carried_pos;
    }
    numtx_s *reflection;
    if (OF(u8, carried, 0x15c3) != 0 && OF(f32, carried, 0x1548) != 2000000.0 &&
        OF(f32, obj, 0x1550) <
            (f32)OF(u8, OF(char *, ((char *)WORLD), 0x12c), 0xdd) &&
        MatrixReflection(&matrix, OF(u8, carried, 0x15c3),
                         OF(f32, carried, 0x1548),
                         OF(f32, OF(char *, ((char *)WORLD), 0x12c), 0xd0),
                         &reflected) != 0) {
      reflection = &reflected;
    } else {
      reflection = 0;
    }
    u32 layers = OF(u32, OF(char *, OF(char *, carried, 0x54), 0x24), 0x15c);
    layers = FUN_004269a0(layers, (Unk4269a0Obj *)carried);
    if (GameDrawCharacterModel(OF(char *, carried, 0x50), carried + 8,
                               (numtx_s *)&matrix, 0, (numtx_s *)reflection,
                               (numtx_s *)(carried + 0xb98), carried, layers,
                               0) != 0) {
      if (OF(char *, carried, 0x1574) != 0) {
        i32 locator =
            OF(i8, OF(char *, OF(char *, carried, 0x54), 0x24), 0x218);
        if (locator == -1) {
          locator = OF(i8, OF(char *, OF(char *, carried, 0x54), 0x24), 0x217);
        }
        DrawObjectOnCharacter(
            WORLD, (GameObject_s *)carried, -1,
            (nuhspecial_s *)(OF(char *, OF(char *, carried, 0x1574), 0x24) +
                             0x14),
            locator, -1, (numtx_s *)(carried + 0xb98), OF(u8, carried, 0x15c4),
            OF(u32, carried, 0x1584), 0, 0, 1.0f, 1.0f, 0, 0);
      }
      if (Cheat_IsOn(&g_unk00936f10[CHEAT_DISGUISES])) {
        i32 locator;
        if ((id_WEIRDO1 >= 0 && OF(i16, carried, 0x15b0) == id_WEIRDO1) ||
            (id_WEIRDO2 >= 0 && OF(i16, carried, 0x15b0) == id_WEIRDO2)) {
          locator = 2;
        } else {
          locator = OF(i8, OF(char *, OF(char *, carried, 0x54), 0x24), 0x214);
        }
        DrawObjectOnCharacter(WORLD, (GameObject_s *)carried, 0xce, 0, locator,
                              -1, (numtx_s *)(carried + 0xb98),
                              OF(u8, carried, 0x15c4), layers, 0, 0, 1.0f, 1.0f,
                              0, 0);
      }

      ((void (*)(void *, void *))FUN_0042ab30)(carried, carried + 0xb98);
      if (OF(i16, carried, 0x15b0) == id_WEIRDO1 ||
          OF(i16, carried, 0x15b0) == id_WEIRDO2) {
        FUN_00610df0((struct Obj00610df0 *)carried, (f32 *)(carried + 0xb98));
      }
      FUN_00424720(carried);
    }
  } else if ((OF(u8, obj, 0x1310) & 4) != 0) {
    char *rider = OF(char *, obj, 0x9a8);
    if (rider != 0) {
      i32 locator = OF(i8, OF(char *, OF(char *, obj, 0x54), 0x24), 0x1ec);
      if (locator != -1 &&
          OF(i32, OF(char *, obj, 0x50) + locator * 4, 0x14) != 0) {
        matrix = OF(numtx_s, obj + locator * 0x40, 0xb98);
      } else {
        ((i32 *)&offset)[0] = -0x4000;
        ((i32 *)&offset)[1] = OF(u16, obj, 0x246);
        FUN_006921e0((NUMTX *)&matrix, (i32 *)&offset);
        f32 yaw_sin = NuSinApprox(OF(u16, obj, 0x246));
        matrix.m30 = yaw_sin * OF(f32, obj, 0x1dc) * 1.75f + OF(f32, obj, 0x5c);
        matrix.m31 = (OF(f32, obj, 0x188) - OF(f32, obj, 0x17c)) * 0.6f +
                     OF(f32, obj, 0x17c);
        matrix.m32 =
            NuCosApprox(OF(u16, obj, 0x246)) * OF(f32, obj, 0x1dc) * 1.75f +
            OF(f32, obj, 0x64);
      }
      GameDrawCharacterModel(
          OF(char *, rider, 0x50), rider + 8, (numtx_s *)&matrix, 0, 0, 0, 0,
          OF(u32, OF(char *, OF(char *, rider, 0x54), 0x24), 0x15c), 0);
    }
  }
  if ((OF(u32, OF(char *, OF(char *, obj, 0x54), 0x24), 0x144) & 0x800) != 0) {
    if (BonusArea != 0 && VehicleArea != 0) {
      CharMiniKit_Draw(OF(i16, obj, 0x15b0), (NUMTX *)(obj + 0xb8),
                       OF(u8, obj, 0x15c3), OF(f32, obj, 0x1548),
                       OF(f32, OF(char *, ((char *)WORLD), 0x12c), 0xd0));
    }
  } else if ((OF(u32, OF(char *, OF(char *, obj, 0x54), 0x24), 0x144) &
              0x400) != 0) {
    i32 locator = OF(i8, OF(char *, OF(char *, obj, 0x54), 0x24), 0x216);
    matrix = (locator != -1 &&
              OF(i32, OF(char *, obj, 0x50) + locator * 4, 0x14) != 0) &&
                     OF(u8, obj, 0x254) != 0
                 ? OF(numtx_s, obj + locator * 0x40, 0xb98)
                 : OF(numtx_s, obj, 0xb8);
    reflected = OF(numtx_s, obj, 0x138);
    CharScene_Draw((struct CSWORLD_s *)(((char *)WORLD)), OF(i16, obj, 0x15b0),
                   &matrix, OF(u8, obj, 0x15c4) != 0 ? &reflected : 0);
  }
  if (OF(f32, obj, 0x11d8) > 0.0f) {
    DrawWeapons((Unk42a440Obj *)obj, OF(u8, obj, 0x15c4), OF(f32, obj, 0x11d8));
  } else {
    DrawWeapons((Unk42a440Obj *)obj, OF(u8, obj, 0x15c4), 0.0f);
  }
  if (g_unk00962144 == 0) {
    fraction = OF(char *, ((char *)WORLD), 0x130) != 0
                   ? OF(f32, OF(char *, ((char *)WORLD), 0x130), 0xb8)
                   : AreaPickupScale;
    fraction += fraction;
    for (i32 i = 0; i < 4; i++) {
      if (OF(f32, obj + i * 4, 0x11f4) > 0.0f) {
        i32 locator =
            OF(i8, OF(char *, OF(char *, obj, 0x54), 0x24) + i, 0x1f0);
        if (locator == -1 ||
            OF(i32, OF(char *, obj, 0x50) + locator * 4, 0x14) == 0) {
          locator = OF(i8, OF(char *, OF(char *, obj, 0x54), 0x24) + i, 0x1ec);
        }
        dco_locatorposonly = 1;
        i32 id =
            VehicleArea != 0 &&
                    (OF(u32, OF(char *, OF(char *, obj, 0x54), 0x24), 0x14c) &
                     0x400000) != 0
                ? 0x24
                : 0x23;
        DrawObjectOnCharacter(
            WORLD, (GameObject_s *)obj, id, 0, locator, -1,
            (numtx_s *)(obj + 0xb98), OF(u8, obj, 0x15c4), OF(u32, obj, 0x1584),
            0, 0, 1.0f,
            NuSinApprox(0x4000 - (i32)((1.0f - OF(f32, obj + i * 4, 0x11f4) /
                                                   BoltShootParameter) *
                                       -16384.0f)) *
                fraction,
            0, 0);
      }
    }
  }
  if ((OF(u32, obj, 0x130c) & 0x40000) != 0) {
    i16 light = Detonators_GetBombLight(
        OF(i8, OF(char *, OF(char *, obj, 0x54), 0x24), 0x236));
    if (light != -1) {
      nuhspecial_s *special = (nuhspecial_s *)&WORLD->lev_objs[light];
      if (WORLD->lev_objs[light].active != 0 &&
          (OF(char *, obj, 0x1144) == 0 ||
           (OF(u8, OF(char *, obj, 0x1144), 0x14) & 4) != 0) &&
          special != 0 && NuSpecialExistsFn(special) != 0) {
        NuMtxSetIdentity(&matrix);
        if (OF(f32, obj, 0x11d4) > 0.0f) {
          DrawObjectOnCharacter(WORLD, (GameObject_s *)obj, -1, special, 10, -1,
                                (numtx_s *)(obj + 0xb98), OF(u8, obj, 0x15c4),
                                OF(u32, obj, 0x1584), (numtx_s *)&matrix, 0,
                                1.0f, 1.0f, 0, 0);
        }
        DrawObjectOnCharacter(WORLD, (GameObject_s *)obj, -1, special, 11, -1,
                              (numtx_s *)(obj + 0xb98), OF(u8, obj, 0x15c4),
                              OF(u32, obj, 0x1584), (numtx_s *)&matrix, 0, 1.0f,
                              1.0f, 0, 0);
      }
    }
    OF(u32, obj, 0x130c) &= ~0x40000;
  }
  FUN_00424720(obj);
  if (OF(f32, obj, 0x11cc) > 0.0f || OF(f32, obj, 0x11d0) > 0.0f) {
    ResetShadowMapRendering();
    FUN_00424a20((Unk424a20Obj *)obj, OF(u8, obj, 0x15c4));
    EnableShadowMapRendering(0);
  }
  if (OF(f32, obj, 0x11d4) > 0.0f) {
    FUN_00424e90((GameObject_s *)obj, OF(u8, obj, 0x15c4));
  }
  if (OF(u8, obj, 0x9db) == 0x22) {
    if (OF(char *, ((char *)WORLD), 0x130) != 0 &&
        (OF(u8, OF(char *, ((char *)WORLD), 0x130), 0x7c) & 0x40) != 0) {
      nuvec_s pos;
      pos.x = OF(f32, obj, 0x80);
      pos.y = OF(f32, obj, 0xa8) * OF(f32, obj, 0x1524) + OF(f32, obj, 0x60) +
              OF(f32, obj, 0xa8) *
                  ((OF(f32, obj, 0x1528) - OF(f32, obj, 0x1524)) * 0.5f);
      pos.z = OF(f32, obj, 0x88);
      fraction = OF(f32, obj, 0x1dc) > OF(f32, obj, 0x1e0)
                     ? OF(f32, obj, 0x1dc)
                     : OF(f32, obj, 0x1e0);
      fraction *= 1.75f;
      f32 alpha;
      if (OF(f32, obj, 0x988) < 0.2f) {
        alpha = OF(f32, obj, 0x988) / 0.2f;
      } else if (OF(f32, obj, 0x98c) < 0.2f) {
        alpha = OF(f32, obj, 0x98c) / 0.2f;
      } else {
        alpha = 1.0f;
      }
      DrawForceGlowSprite(&pos, fraction, 0xc2, alpha, obj);
    }
  } else if (OF(f32, obj, 0xb6c) > 0.0f && OF(f32, obj, 0xb78) > 0.0f &&
             WORLD->lev_objs[OF(i16, obj, 0xb80)].active != 0 &&
             (OF(u32, OF(char *, OF(char *, obj, 0x54), 0x24), 0x13c) &
              0x400) == 0) {
    DrawForceGlowSprite((nuvec_s *)(obj + 0xb58), OF(f32, obj, 0xb78),
                        OF(i16, obj, 0xb80),
                        OF(f32, obj, 0xb6c) / ForceGlowTime, obj);
  }
  if (Cheat_IsOn(&g_unk00936f10[CHEAT_DISGUISES])) {
    i32 locator;
    if ((id_WEIRDO1 >= 0 && OF(i16, obj, 0x15b0) == id_WEIRDO1) ||
        (id_WEIRDO2 >= 0 && OF(i16, obj, 0x15b0) == id_WEIRDO2)) {
      locator = 2;
    } else {
      locator = OF(i8, OF(char *, OF(char *, obj, 0x54), 0x24), 0x214);
    }
    DrawObjectOnCharacter(WORLD, (GameObject_s *)obj, 0xce, 0, locator, -1,
                          (numtx_s *)(obj + 0xb98), OF(u8, obj, 0x15c4),
                          OF(u32, obj, 0x1584), 0, 0, 1.0f, 1.0f, 0, 0);
  }

  if (OF(char *, obj, 0x1574) != 0) {
    if (OF(u8, obj, 0x9db) == 0x61 && OF(u8, obj, 0x9d8) == 0) {
      NuMtxSetRotateXYZVU0(&matrix2, (NUANGVEC *)g_unk00936920);
      DrawObjectOnCharacter(
          WORLD, (GameObject_s *)obj, -1,
          (nuhspecial_s *)(OF(char *, OF(char *, obj, 0x1574), 0x24) + 0x14),
          OF(i8, OF(char *, OF(char *, obj, 0x54), 0x24), 0x208), -1,
          (numtx_s *)(obj + 0xb98), OF(u8, obj, 0x15c4), OF(u32, obj, 0x1584),
          (numtx_s *)&matrix2, &g_unk0093692c, 1.0f, 1.0f, 0, 0);

    } else {
      i32 locator = OF(i8, OF(char *, OF(char *, obj, 0x54), 0x24), 0x218);
      if (locator == -1) {
        locator = OF(i8, OF(char *, OF(char *, obj, 0x54), 0x24), 0x217);
      }
      DrawObjectOnCharacter(
          WORLD, (GameObject_s *)obj, -1,
          (nuhspecial_s *)(OF(char *, OF(char *, obj, 0x1574), 0x24) + 0x14),
          locator, -1, (numtx_s *)(obj + 0xb98), OF(u8, obj, 0x15c4),
          OF(u32, obj, 0x1584), 0, 0, 1.0f, 1.0f, 0, 0);
    }
  }
  if (OF(u8, obj, 0x254) != 0 &&
      OF(i32, OF(char *, OF(char *, obj, 0x54), 0x24), 0x178) != 0 &&
      OF(f32, obj, 0x1258) > 0.0f) {
    FUN_00424bf0((GameObject_s *)obj, OF(u8, obj, 0x15c4));
  }
  if (OF(u8, obj, 0x9db) == 0x2d) {
    GizDrawBuildItPiece((GameObject_s *)obj, OF(u8, obj, 0x15c4));
  }
  if (OF(u8, obj, 0x9db) == 0x48 &&
      OF(i32 *, OF(char *, obj, 0x50), 0xc)[OF(i16, obj, 0x9d0)] != 0 &&
      OF(u8, obj, 0x9d9) == 0 && (OF(u8, obj, 0x1310) & 0x20) != 0) {
    char *model = 0;
    if (OF(i16, obj, 0x15b0) == id_ROBIN ||
        OF(u16, obj, 0x15b0) == id_NIGHTWING) {
      model = OF(char *, obj, 0x50);
    } else if (OF(u16, obj, 0x15b0) == (u16)id_PENGUIN) {
      model = (char *)APICharacterLoaded(id_PENGUIN_BOMB);
    }
    if (model != 0) {
      if (AnimFrameFraction_00425560((AnimObjView *)obj, OF(i16, obj, 0x9d0),
                                     &fraction) != 0) {
        nuvec_s pos;
        i32 locator = OF(i8, OF(char *, OF(char *, obj, 0x54), 0x24), 0x220);
        if (locator != -1 &&
            OF(i32, OF(char *, obj, 0x50) + locator * 4, 0x14) != 0) {
          pos = OF(nuvec_s, obj + locator * 0x40, 0xbc8);
        } else {
          i32 left = OF(i8, OF(char *, OF(char *, obj, 0x54), 0x24), 0x208);
          if (!(left != -1 &&
                OF(i32, OF(char *, obj, 0x50) + left * 4, 0x14) != 0)) {
            goto drawn;
          }
          i32 right = OF(i8, OF(char *, OF(char *, obj, 0x54), 0x24), 0x209);
          if (!(right != -1 &&
                OF(i32, OF(char *, obj, 0x50) + right * 4, 0x14) != 0)) {
            goto drawn;
          }
          NuVecAdd(&pos, (nuvec_s *)(obj + left * 0x40 + 0xbc8),
                   (nuvec_s *)(obj + right * 0x40 + 0xbc8));
          NuVecScale(&pos, &pos, 0.5f);
        }
        scale.x = scale.y = scale.z = fraction;
        NuMtxSetScale(&matrix, &scale);
        NuMtxRotateY(&matrix, OF(u16, obj, 0x246) + 0x8000);
        NuMtxTranslate(&matrix, &pos);
        ResetAnimPacket((ANIMPACKET_s *)&packet, 1);
        GameDrawCharacterModel(
            (char *)model, &packet, (numtx_s *)&matrix, 0, 0, 0, 0,
            OF(u32, (char *)(GCDATA *)GCDataList + OF(i16, model, 0) * 0x240,
               0x158),
            0);
      }
    } else {
      FUN_004251d0(OF(i8, OF(char *, OF(char *, obj, 0x54), 0x24), 0x220),
                   (GameObject_s *)obj, 0xd3, 0xd4, OF(u8, obj, 0x15c4), 0);
    }
  } else if (OF(u8, obj, 0x9db) == 0x49 &&
             OF(i32 *, OF(char *, obj, 0x50), 0xc)[OF(i16, obj, 0x9d0)] != 0 &&
             OF(u8, obj, 0x9d9) != 0) {
    FUN_004256d0(OF(i8, OF(char *, OF(char *, obj, 0x54), 0x24), 0x220),
                 (GameObject_s *)obj, 0xd3, 0xd4, OF(u8, obj, 0x15c4), 0);
  }
drawn:
  if ((OF(u8, obj, 0x130f) & 1) != 0) {
    i32 locator = Unk_SelectIndex_0040e190((struct Unk0040e190Obj *)obj);
    fraction = 1.0f;
    i16 first;
    i16 second;
    if (AnimFrameFraction_00425af0((AnimObjView *)obj, 0x98, &fraction) == 0 &&
        AnimFrameFraction_00425af0((AnimObjView *)obj, 0x15e, &fraction) == 0) {
      AnimFrameFraction_00425af0((AnimObjView *)obj, 0x163, &fraction);
    }
    SelectModeValues(OF(i16, obj, 0x15b0), &first, &second);
    dco_prerotatez = 0x4000;
    dco_normalize = 1;
    DrawObjectOnCharacter(WORLD, (GameObject_s *)obj, first, 0, locator, -1,
                          (numtx_s *)(obj + 0xb98), OF(u8, obj, 0x15c4),
                          OF(u32, obj, 0x1584), 0, 0, 1.0f, fraction, 0, 0);

    dco_prerotatez = 0x4000;
    dco_normalize = 1;
    DrawObjectOnCharacter(
        WORLD, (GameObject_s *)obj, second, 0, locator, -1,
        (numtx_s *)(obj + 0xb98), OF(u8, obj, 0x15c4), OF(u32, obj, 0x1584), 0,
        0,
        NuSinApprox((i32)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) *
                          2.0f * 65536.0f)) *
                0.15f +
            0.85f,
        fraction, 0, 0);
  }
  if ((OF(u8, obj, 0x9db) == 0x46 || OF(u8, obj, 0x9db) == 0x6b ||
       OF(u8, obj, 0x9db) == 0x6c) &&
      (OF(u8, OF(char *, obj, 0x9bc), 0x1e) & 4) == 0) {
    FUN_005aa370((i32)obj, 0);
    if (g_unk00961974 != -1 && OF(i16, obj, 0x9d0) == g_unk00961974) {
      FUN_004251d0(OF(i8, OF(char *, OF(char *, obj, 0x54), 0x24), 0x1db),
                   (GameObject_s *)obj, 0xdc, -1, OF(u8, obj, 0x15c4), 1);
    } else {
      dco_normalize = 1;
      DrawObjectOnCharacter(
          WORLD, (GameObject_s *)obj, 0xdc, 0,
          OF(i8, OF(char *, OF(char *, obj, 0x54), 0x24), 0x1db), -1,
          (numtx_s *)(obj + 0xb98), OF(u8, obj, 0x15c4), OF(u32, obj, 0x1584),
          0, 0, 1.0f, 1.0f, 0, 0);
    }
  }
  if ((OF(u32, obj, 0x130c) & 0x2000000) != 0 || OF(u8, obj, 0x9db) == 0x58) {
    FUN_006458d0((GameObject_s *)obj);
  } else if (OF(u8, obj, 0x9db) == 0x62) {
    FUN_006071b0((struct WhipDrawObj *)obj);
  }
  ((void (*)(void *, void *))FUN_0042ab30)(obj, obj + 0xb98);
  if (OF(u8, obj, 0x9db) == 0x5d) {
    FUN_00425c60((GameObject_s *)obj, OF(u8, obj, 0x15c4));
  }
  if (OF(u8 *, obj, 0x114c) != 0 && *OF(u8 *, obj, 0x114c) > 0) {
    Unk_004fecd0((struct Unk004fecd0Obj *)obj);
  }
  if (OF(u8, OF(char *, OF(char *, obj, 0x54), 0x24), 0x22b) == 0) {
    FUN_00610df0((struct Obj00610df0 *)obj, 0);
  }
  if ((OF(u32, OF(char *, OF(char *, obj, 0x54), 0x24), 0x13c) & 0x1000000) !=
          0 &&
      OF(f32, obj, 0xb6c) > 0.0f && OF(f32, obj, 0xb78) > 0.0f &&
      OF(u8, obj, 0x9db) == 0x56) {
    nuvec_s *target = 0;
    if (OF(u8, obj, 0x9d9) == 4) {
      target = (nuvec_s *)(OF(char *, obj, 0x9bc) + 0x58);
    } else if (OF(u8, obj, 0x9d9) == 5) {
      target = (nuvec_s *)(OF(char *, obj, 0x9bc) + 0x10);
    }
    if (target != 0) {
      Transform_DrawTarget(
          OF(u8, OF(char *, OF(char *, obj, 0x54), 0x24), 0x237), 1, target,
          (OF(f32, obj, 0xb6c) * 0.20000005f + 1.4f) * OF(f32, obj, 0xb78),
          OF(f32, obj, 0xb6c) * 0.6f + 0.4f);
    }
    // Exact, but this spelling is a guess: the one-pass loop shifts the
    // compiler's numbering of the globals, so that the two button masks are
    // or'ed before the pad is read. Nine more globals above do the same.
    for (i32 i = 0; i < 1; i++) {
      u32 pressed;
      if ((OF(u32, OF(char *, OF(char *, obj, 0x54), 0x24), 0x13c) & 0x800) !=
          0) {
        pressed = (g_unk0095f72c | g_unk0095f730) &
                  OF(u32, OF(char *, obj, 0x112c), 4);
      } else {
        pressed = OF(u32, OF(char *, obj, 0x112c), 4) & g_unk0095f730;
      }
      if (pressed != 0) {
        if (OF(u8, obj, 0x9d9) == 4) {
          Transform_DrawBeam((struct DrawBeamObj *)obj,
                             (nuvec_s *)(OF(char *, obj, 0x9bc) + 0x40));
        } else if (OF(u8, obj, 0x9d9) == 5) {
          Transform_DrawBeam((struct DrawBeamObj *)obj,
                             (nuvec_s *)(OF(char *, obj, 0x9bc) + 0x28));
        }
      }
    }
  }
  if (OF(i16, obj, 0x15b0) == id_TWOFACE) {
    FUN_00425ed0(OF(i16, obj, 0x15b0),
                 (CHARACTERMODEL_s *)OF(void *, obj, 0x50),
                 (ANIMPACKET_s *)(obj + 8), OF(i16, obj, 0x162c),
                 OF(u16, obj, 0x246), (nuvec_s *)(obj + 0xbc8),
                 OF(u32, obj, 0x1584), (GameObject_s *)obj, 0, 0.0f);
  }
  if (OF(i16, obj, 0x15b0) == id_JOKER) {
    f32 *frame = AnimPlaying((ANIMPACKET_s *)(obj + 8), 0xd2, 0, 0);
    if (frame != 0) {
      f32 start = AnimListFrame(OF(CHARACTERMODEL_s *, obj, 0x50), 0xd2, 0);
      if (start >= 1.0f) {
        f32 end = AnimListFrame(OF(CHARACTERMODEL_s *, obj, 0x50), 0xd2, 1);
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
          matrix = OF(numtx_s, obj, 0xb98);
          NuMtxPreScale(&matrix, &scale);
          DrawObjectOnCharacter(WORLD, (GameObject_s *)obj, 11, 0, 0, -1,
                                (numtx_s *)&matrix, OF(u8, obj, 0x15c4),
                                OF(u32, obj, 0x1584), 0, 0, 1.0f, 1.0f, 0, 0);
        }
      }
    }
  }
  if (OF(char *, obj, 0x1144) == 0 ||
      (OF(u8, OF(char *, obj, 0x1144), 0x14) & 0x80) != 0) {
    DrawHose((GameObject_s *)obj);
    if (OF(char *, obj, 0x1144) != 0 &&
        (OF(u8, OF(char *, obj, 0x1144), 0x14) & 0x80) != 0 &&
        (OF(u8, obj, 0x1310) & 0x20) != 0) {
      if (OF(u16, obj, 0x15ac) < 10) {
        NuSPrintf(text, "0%i", OF(u16, obj, 0x15ac));
      } else {
        NuSPrintf(text, "%i", OF(u16, obj, 0x15ac));
      }
      i32 locator = OF(i8, OF(char *, OF(char *, obj, 0x54), 0x24), 0x224);
      if (locator != -1 &&
          OF(i32, OF(char *, obj, 0x50) + locator * 4, 0x14) != 0) {
        i32 index = RemoteNumberText_Find(obj);
        if (index == -1) {
          index = 0;
        }
        f32 scale = g_unk00935750[index].scale;
        if (OF(u8, obj, 0x9db) == 0x52) {
          scale += OF(f32, obj, 0x988) / 0.2f * g_unk00935750[index].scale_add;
        }
        matrix2 = OF(numtx_s, obj + locator * 0x40, 0xb98);
        NuMtxPreRotateY(&matrix2, 0x8000);
        MatrixText(
            InteractiveDisplayQFont3DZ, (unsigned char *)text, 0.0f,
            g_unk00935750[index].y, g_unk00935750[index].z, scale, scale, 0,
            ((u8)((g_unk00a96078 * 0.2f + 0.6f) * 128.0f) << 24) | 0xffffff,
            &matrix2, 0);
      }
    }
  }
  if (g_unk00960578 != -1 && (OF(i8, obj, 0x9db) == g_unk00960578 ||
                              (OF(u32, obj, 0x1418) & 0x4000) != 0)) {
    if (WORLD->lev_objs[0x44].active != 0) {
      matrix2 = OF(numtx_s, obj, 0xb8);
      if (OF(f32, obj, 0x988) > 9.25f) {
        if (VehicleArea == 0) {
          f32 t = (10.0f - OF(f32, obj, 0x988)) / 0.75f;
          OF(f32, obj, 0x99c) = SeekLinearF(
              OF(f32, obj, 0x99c), t,
              1.0f -
                  (NuSinApprox(0x4000 - (i32)(t * -32768.0f)) + 1.0f) * 0.5f);
          ice_scale.x = ice_scale.y = ice_scale.z = OF(f32, obj, 0x99c);
        } else {
          f64 t = (10.0f - OF(f32, obj, 0x988)) / 0.75f;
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
      if (OF(f32, obj, 0x988) < 2.0f) {
        offset.x = (1.0f - OF(f32, obj, 0x988) * 0.5f) *
                   (0.025f - NuFloatRand((struct NURAND *)&GAMERAND) * 0.05f);
        offset.y = 0.0f;
        offset.z = 0.0f;
        NuVecRotateY(&offset, &offset, OF(u16, obj, 0x246));
      } else {
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = 0.0f;
      }
      NuMtxTranslate(&matrix2, &offset);
      NuSpecialDrawAt((nuhspecial_s *)&WORLD->lev_objs[0x44], &matrix2);
      GameAudio_PlaySfx(0xb8, (nuvec_s *)(obj + 0x80), 0, 0);
    } else {
      AddGameMessage("!!!FROZEN!!!", (nuvec_s *)(obj + 0x80), 1.0f, 0, 0.0f,
                     0xff, 0xff, 0xff, 0x87, 0.0f);
    }
  }
  if (OF(u8, obj, 0x9db) == 0x7b) {
    FUN_00430970((struct Unk430970Obj *)obj);
  }
  if ((OF(u32, obj, 0x1418) & 0x2000) != 0 && OF(u8, obj, 0x257) == 0 &&
      OF(u8, obj, 0x9db) != 0x2b && OF(u8, obj, 0x9db) != 0x5f &&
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

// GLOBAL: LEGOBATMAN 0x00a94770
extern i32 drawcharactermodel_locatorsupdated;
// GLOBAL: LEGOBATMAN 0x00ab093c
extern i32 Paused;
// GLOBAL: LEGOBATMAN 0x00964bc4
extern f32 ForceGlowTime;
void EnableShadowMapRendering(i32 enable);
void ResetShadowMapRendering(void);
i32 SetUnk0095e230(i32 value);
void FUN_00641da0(struct SnakeObject_s *object);
static void FUN_0042ad10(void *object);

// FUNCTION: LEGOBATMAN 0x0042cbd0
extern "C" void DrawGameObjectsDraw(i32 pass) {
  char *object;
  i32 index;
  u8 drawn;
  void *model;
  PostAnimateFn post_animate;
  EnableShadowMapRendering(0);
  SetUnk0095e230(0);
  object = (char *)Obj;
  for (index = 0; index < HIGHGAMEOBJECT; index++, object += 0x1648) {
    if ((OF(u32, object, 0x1f8) & 0x800) != 0) {
      if (OF(char *, object, 0x1158) != 0 && OF(u8, object, 0x9db) == 0x3b) {
        OF(u8, object, 0x254) = OF(u8, OF(char *, object, 0x1158), 0x254);
      }
      continue;
    }
    model = OF(void *, object, 0x50);
    drawn = GameDrawCharacterModel(
        (char *)model, object + 8, (numtx_s *)(object + 0xb8),
        (numtx_s *)((OF(u32, object, 0x1410) & 0x200000) != 0 ? object + 0xf8
                                                              : 0),
        (numtx_s *)(OF(u8, object, 0x15c4) != 0 ? object + 0x138 : 0),
        (numtx_s *)(object + 0xb98), object, OF(u32, object, 0x1584), 0);
    OF(u8, object, 0x254) = drawn;
    ((Unk42cbd0Locators *)(object + 0x1310))->locators_updated =
        drawcharactermodel_locatorsupdated;
    if (drawn != 0) {
      FUN_0042ad10(object);
    } else if (((OF(u32, object, 0x130c) & 0x400) != 0 ||
                OF(u8, object, 0x9db) == 8) &&
               OF(f32, object, 0xb6c) > 0.0f && OF(f32, object, 0xb78) > 0.0f &&
               WORLD->lev_objs[OF(i16, object, 0xb80)].active != 0 &&
               (OF(u32, OF(char *, OF(char *, object, 0x54), 0x24), 0x13c) &
                0x400) == 0) {
      DrawForceGlowSprite((nuvec_s *)(object + 0xb58), OF(f32, object, 0xb78),
                          OF(i16, object, 0xb80),
                          OF(f32, object, 0xb6c) / ForceGlowTime, object);
    }
    if (OF(u32, object, 0x15f0) != 0) {
      FUN_00641da0((struct SnakeObject_s *)object);
    }
    OF(u8, object, 0x258) = 1;
    if (OF(u8, object, 0x254) != 0) {
      OF(u32, object, 0x1410) |= 0x400000;
    }
    if (Paused == 0 &&
        (post_animate = OF(PostAnimateFn, OF(char *, object, 0x54), 0x20)) !=
            0) {
      post_animate(object);
    }
  }
  ResetShadowMapRendering();
  SetUnk0095e230(1);
}
// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 VehicleArea;
void NuCameraSet(i32 a);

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
#define WORLD ((Unk0042World *)WORLD)
// GLOBAL: LEGOBATMAN 0x009ca890
extern void *g_unk009ca890;
struct AISCRIPTPROCESS_s;
i32 AIScriptSetBaseScriptStateByName(AISCRIPTPROCESS_s *process, char *name);
void AISysGetCharacterPathPos(AISYS_s *system, GameObject_s *obj,
                              struct AIPACKET_s *packet, i32 checks,
                              i32 ground);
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
      if (WORLD->level == g_unk009ca890 && object->f15b0 == id_STOMPYROBOT) {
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
struct Unk42d220Story {
  u16 model_id;
  u16 pad;
};
extern "C" void *memset(void *dst, int c, unsigned int n);
// GLOBAL: LEGOBATMAN 0x009cb33c
extern i32 netclient;
struct Unk42de40;
#define PLAYER(i) (((Unk42d220Obj **)Player)[i])
// GLOBAL: LEGOBATMAN 0x00ab398c
extern i32 UsePlayerList;
// GLOBAL: LEGOBATMAN 0x00aca274
extern i16 Area_PlayerIDList[];
// GLOBAL: LEGOBATMAN 0x009ca960
extern i32 LevelChangesInArea;
struct APICHARACTERMODELLIST_s;
// GLOBAL: LEGOBATMAN 0x00aca288
extern APICHARACTERMODELLIST_s Area_StoryModelList[];
// GLOBAL: LEGOBATMAN 0x009629c4
extern i32 g_unk009629c4;
// GLOBAL: LEGOBATMAN 0x00aca34c
extern i32 g_unk00aca34c;
// GLOBAL: LEGOBATMAN 0x00ab37a0
extern char g_unk00ab37a0[8][0x38];
struct Group40d5f0;
// GLOBAL: LEGOBATMAN 0x009be678
extern Group40d5f0 DAT_009be678[8];
// GLOBAL: LEGOBATMAN 0x009c5880
extern u32 g_unk009c5880[8];
extern Unk42d220Score g_unk009c594c[2];
// GLOBAL: LEGOBATMAN 0x009631f0
extern i32 g_unk009631f0;
// GLOBAL: LEGOBATMAN 0x009c62d8
extern char g_unk009c62d8[2][0x630];
// GLOBAL: LEGOBATMAN 0x009bf2f8
extern u32 g_unk009bf2f8[8][0x210];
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
        SetPlayerControl((GameObject_s *)object,
                         PlayerProgress[object->player_index].active);
        if (g_unk009629c4 != g_unk00aca34c) {
          object->weapon_out = 0;
          object->helmet = 0;
        } else if (UsePlayerList == 1) {
          object->weapon_out = PlayerProgress[object->player_index].weapon_out;
          SetHitPoints((GameObject_s *)object,
                       PlayerProgress[object->player_index].hitpoints);
          i32 slot = object->player_index;
          object->attract_count = PlayerProgress[slot].attract_count;
          object->helmet = PlayerProgress[slot].helmet;
          object->powerup_time = PlayerProgress[slot].powerup_time;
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
        PlayerProgress[object->object_id].hitpoints = object->hitpoints;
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
        PLAYER(index)->score->coins = PlayerProgress[index].coins;
      } else {
        PLAYER(index)->score->coins = 0;
      }
      PLAYER(index)->fb8c = g_unk009c62d8[index];
      PLAYER(index)->fb94 = (char *)g_unk009bf2f8[index];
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
struct Unk0042AiSys {
  char pad0[0x220];
  i32 creature_count;      // 0x220
  AICREATURE_s *creatures; // 0x224
  char pad228[0x1692 - 0x228];
  i16 reset_flags; // 0x1692
};
// GLOBAL: LEGOBATMAN 0x009cac1c
extern i32 g_unk009cac1c;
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
      if (((u64)(u32)creature->active_mask & ((u64)1 << member)) == 0) {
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
      object->area334 = (i32)creature->area;
      object->locator338 = (i32)creature->locator;
      object->creature_set = (i32)creature->respawn_locator;
      object->area = creature->set;
    }
  }
  system->reset_flags &= ~1;
}
