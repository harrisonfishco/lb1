// batman/unk_004395a0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/apiobject_load.h"
#include "../gameapi/area_unk.h"
#include "../gameapi/cheats_unk.h"
#include "../gameapi/customiser_settings_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gizobstacle_unk.h"
#include "../gameapi/unk_0060f560.h"
#include "../gameapi/zipup_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/gizmoblowup_unk.h"
#include "../nu2api/nu3d/nucamera.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"

// TCS layout, from saga-pc legoapi/legoapi_types.h

void NuLightSpeedBlurOldCameraPos(struct numtx_s *camera);

#include "nufpjmp_unk.h"
#include "unk_004fbc90.h"
#include "unk_004ff120.h"
#include <stddef.h>

extern i16 id_PENGUIN_BOMB;
// GLOBAL: LEGOBATMAN 0x009ca904
extern i32 g_unk009ca904;
// GLOBAL: LEGOBATMAN 0x00aca894
struct LEVELDATA_s;
// GLOBAL: LEGOBATMAN 0x009363d4
extern i16 id_GLIDEPACK;
extern i16 id_BATMAN;
extern i16 id_BATGIRL;
extern i16 id_WHIP;
extern i16 id_PENGUIN;
extern i16 id_UMBRELLA;
// GLOBAL: LEGOBATMAN 0x009363ec
extern i16 id_CATWOMAN2;
extern LEVELDATA_s *BatcaveLevels[6];
extern AREADATA_s *AREA_9ca8f8;
extern AREADATA_s *AREA_9ca8fc;
struct CableWorldInner;
extern CableWorldInner *AREA_9ca900;
extern AREADATA_s *AREA_9ca908;
struct Unk004e59a0Ent {
  i16 id;
  u8 b2;
  i8 b3;
  void *area;
  u32 f8;
};
// GLOBAL: LEGOBATMAN 0x009cd9ac
extern i16 g_unk009cd9ac;
// GLOBAL: LEGOBATMAN 0x009cd9b0
extern i16 g_unk009cd9b0;
// GLOBAL: LEGOBATMAN 0x009cd9b4
extern i16 g_unk009cd9b4;
// GLOBAL: LEGOBATMAN 0x009cd9b8
extern i16 g_unk009cd9b8;
// GLOBAL: LEGOBATMAN 0x009cd9bc
extern i16 g_unk009cd9bc;
// GLOBAL: LEGOBATMAN 0x009cd9c0
extern i16 g_unk009cd9c0;
// GLOBAL: LEGOBATMAN 0x009cd9c4
extern i16 g_unk009cd9c4;
// GLOBAL: LEGOBATMAN 0x009cd9c8
extern i16 g_unk009cd9c8;
// GLOBAL: LEGOBATMAN 0x009cd9cc
extern i16 g_unk009cd9cc;
// GLOBAL: LEGOBATMAN 0x009cd9d0
extern i16 g_unk009cd9d0;
// An entry of the table Unk_InitItemTable works on.
struct Unk00937608Item {
  char *name;
  char *name2;
  char *model;
  char *kind;
  i16 *text_id;
  i32 i14;
  i8 c18[2];
  i16 s1a;
  u32 colour1[4];
  u32 u2c;
  u32 colour2[4];
  i32 i40;
  i32 i44;
  i16 id1;
  i16 id2;
  u8 index;
};
struct Unk5a64b0Entry {
  char *f0;
  i32 i04;
  i32 i08;
  f32 f0c;
  i32 i10;
  i32 i14;
  i32 i18;
  i32 i1c;
  i32 a20[5];
  i32 a34[5];
  i32 a48[5];
  i32 a5c[4];
  struct {
    i32 id;
    f32 v[4];
  } pos[2];
  i32 name1;
  i32 name2;
  i16 sfx1;
  i16 sfx2;
};
struct Unk5a64b0Block {
  Unk5a64b0Entry *entries;
};
struct RIPPLE_SET;
extern i16 id_BAT;
extern i16 id_JOKER_GOON_GUN;
extern i16 id_WEIRDO1;
extern i16 id_WEIRDO2;
extern i16 id_PENGUIN_GOON_GUN;
extern i16 id_RIDDLER_GOON_GUN;
// GLOBAL: LEGOBATMAN 0x009363c8
extern i16 id_ALFRED;
extern i16 g_unk009cd9d8;
extern i16 g_unk009cd9dc;
extern i16 g_unk009cd9e0;
extern i16 g_unk009cd9e4;
extern i16 g_unk009cd9e8;
extern i16 g_unk009cd9ec;
extern i16 g_unk009cd9f0;
extern i16 g_unk009cd9f4;
extern i16 g_unk009cd9f8;
extern i16 g_unk009cd9fc;
extern i16 g_unk009cda00;
extern i16 g_unk009cda04;
extern i16 g_unk009cda08;
extern i16 g_unk009cda0c;
extern i16 g_unk009cda10;
extern i16 g_unk009cda14;
extern i16 g_unk009cda18;
extern i16 g_unk009cda1c;
extern i16 g_unk009cda20;
extern i16 g_unk009cda24;
extern i16 g_unk009cda28;
extern i16 g_unk009cda2c;
extern i16 g_unk009cda30;
extern i16 g_unk009cda34;
extern i16 g_unk009cda38;
extern i16 g_unk009cda3c;
extern i16 g_unk009cda40;
extern i16 g_unk009cda44;
extern i16 g_unk009cda48;
extern i16 g_unk009cda4c;
extern i16 g_unk009cda50;
extern i16 g_unk009cda54;
extern i16 g_unk009cda58;
extern i16 g_unk009cdab4;
extern i16 g_unk009cdab8;
extern i16 g_unk009cdabc;
extern i16 g_unk009cdac8;
extern i16 g_unk009cdacc;
extern i16 g_unk009cdad0;
extern i16 g_unk009cdad4;
extern i16 g_unk009cdad8;
extern i16 g_unk009cdadc;
extern i16 g_unk009cdae0;
extern i16 g_unk009cdae4;
extern i16 g_unk009cdae8;
extern i16 g_unk009cdaec;
extern i16 g_unk009cdaf0;
extern i16 g_unk009cdaf4;
extern i16 g_unk009cdaf8;
extern i16 g_unk009cdafc;
extern i16 g_unk009cdb00;
extern i16 g_unk009cdb04;
extern i16 g_unk009cdb08;
extern i16 g_unk009cdb0c;
extern i16 g_unk009cdb10;
extern i16 g_unk009cdb14;
extern i16 g_unk009cdb18;
extern i16 g_unk009cdb1c;
extern i16 g_unk009cdb20;
extern i16 g_unk009cdb24;
extern i16 g_unk009cdb28;
extern i16 g_unk009cdb2c;
extern i16 g_unk009cdb30;
extern i16 g_unk009cdb34;
extern i16 g_unk009cdb38;
extern i16 g_unk009cdb3c;
extern i16 g_unk009cdb40;
extern i16 g_unk009cdb44;
extern i16 g_unk009cdb48;
extern i16 g_unk009cdb4c;
extern i16 g_unk009cdb50;
extern Unk5a64b0Entry g_unk009373d0[3];

// Menu arrows and the like.
// GLOBAL: LEGOBATMAN 0x00936eb0
EXTRAMODEL g_unk00936eb0[7] = {
    {&id_BATMAN, -1, &id_GLIDEPACK},
    {&id_BATGIRL, -1, &id_GLIDEPACK},
    {0, 0xc, &id_WHIP},
    {&id_CATWOMAN2, -1, &id_WHIP},
    {&id_PENGUIN, -1, &id_UMBRELLA},
    {&id_PENGUIN, -1, &id_PENGUIN_BOMB},
    {0, -1, 0},
};
// The cheats. Code reaches them by number from the first, so they stay together
// and in this order.
// GLOBAL: LEGOBATMAN 0x00936f10
CHEAT_s g_unk00936f10[71] = {
    {"extratoggle", &g_unk009cd9d8, 0x100},
    {"poo", &g_unk009cdabc, 0},
    {"disguises", &g_unk009cd9dc, 0},
    {"daisychains", &g_unk009cdac8, 0},
    {"c3pobits", &g_unk009cdab8, 0},
    {"towdeathstar", &g_unk009cdacc, 0},
    {"silhouettes", &g_unk009cda18, 0x1},
    {"beepbeep", &g_unk009cdae4, 0},
    {"hitbubbles", &g_unk009cdb3c, 0},
    {"icerink", &g_unk009cdb38, 0x20000000},
    {"supergonk", &g_unk009cdae0, 0},
    {"poomoney", &g_unk009cdaec, 0x200000},
    {"walkietalkiedisable", &g_unk009cdb10, 0},
    {"powerbrickdetector", &g_unk009cdaf0, 0x40000},
    {"superslap", &g_unk009cdaf4, 0},
    {"forcezipup", &g_unk009cdafc, 0x800000},
    {"coinmagnet", &g_unk009cdae8, 0x238000},
    {"disarmtroopers", &g_unk009cdb04, 0},
    {"characterstuds", &g_unk009cdb28, 0x200000},
    {"perfectdeflect", &g_unk009cdb14, 0x100000},
    {"explodingblasterbolts", &g_unk009cdb08, 0},
    {"forcepull", &g_unk009cdb18, 0},
    {"vehiclesmartbomb", &g_unk009cdb0c, 0},
    {"superastromech", &g_unk009cdb1c, 0},
    {"superjedislam", &g_unk009cdb24, 0},
    {"superthermaldetonator", &g_unk009cdb00, 0},
    {"deflectbolts", &g_unk009cdaf8, 0xb0000},
    {"darkside", &g_unk009cdb20, 0},
    {"superblasters", &g_unk009cd9e0, 0x32002},
    {"fastforce", &g_unk009cd9e4, 0x412000},
    {"supersabres", &g_unk009cdab4, 0x12400},
    {"tractorbeam", &g_unk009cdad8, 0x20000},
    {"invincibility", &g_unk009cd9e8, 0x32080},
    {"scorex2", &g_unk009cd9ec, 0x230004},
    {"selfdestruct", &g_unk009cdad0, 0},
    {"fastbuild", &g_unk009cd9f0, 0x16000},
    {"scorex4", &g_unk009cd9f4, 0x200008},
    {"regenerate", &g_unk009cd9f8, 0x33000},
    {"minikitdetector", &g_unk009cd9fc, 0x200},
    {"scorex6", &g_unk009cda00, 0x200010},
    {"superzapper", &g_unk009cda04, 0x2000},
    {"rockets", &g_unk009cda08, 0x2000},
    {"scorex8", &g_unk009cda0c, 0x200020},
    {"superewokcatapult", &g_unk009cdadc, 0},
    {"infinitetorpedos", &g_unk009cdad4, 0},
    {"scorex10", &g_unk009cda10, 0x200040},
    {"fastdig", &g_unk009cdb2c, 0x8012000},
    {"fastmechanic", &g_unk009cdb30, 0x10012000},
    {"instantcablezap", &g_unk009cdb40, 0},
    {"superfreeze", &g_unk009cdb44, 0},
    {"immunetofreeze", &g_unk009cdb48, 0},
    {"extrahearts", &g_unk009cdb4c, 0},
    {"alwaysscoremultiply", &g_unk009cdb50, 0x200000},
    {"adaptivedifficulty", &g_unk009cda14, 0x1000000},
    {"sonardisable", &g_unk009cdb34, 0x2000000},
    {"sonar360", &g_unk009cda1c, 0x2000000},
    {"sonarbats", &g_unk009cda48, 0x2000000},
    {"moredetonators", &g_unk009cda20, 0x2000000},
    {"glideslam", &g_unk009cda24, 0x42000000},
    {"magnetmove", &g_unk009cda28, 0x2000000},
    {"attractospeed", &g_unk009cda2c, 0x82000000},
    {"technodecoy", &g_unk009cda30, 0x2000000},
    {"heataura", &g_unk009cda34, 0x2000000},
    {"morebatarangtargets", &g_unk009cda38, 0x2000000},
    {"batarangmaxdmg", &g_unk009cda3c, 0x2000000},
    {"fastbatarangs", &g_unk009cda40, 0x2000000},
    {"sharddetector", &g_unk009cda44, 0x102000000ULL},
    {"fastgrapple", &g_unk009cda4c, 0x202000000ULL},
    {"flamingbatarangs", &g_unk009cda50, 0x2000000},
    {"freezingbatarangs", &g_unk009cda54, 0x2000000},
    {"armourplating", &g_unk009cda58, 0x2000000},
};
// GLOBAL: LEGOBATMAN 0x00937394
CHARVARIANT g_unk00937394[14] = {
    {"weirdo"}, {"stormtrooper"}, {"fett"},     {"battledroid"}, {"clone"},
    {"tie"},    {"luke"},         {"critter"},  {"henchman"},    {"police"},
    {"civvy"},  {"joker"},        {"catwoman"}, {"wreckingball"}};
// GLOBAL: LEGOBATMAN 0x009373cc
Unk5a64b0Block g_unk009373cc = {g_unk009373d0};
// GLOBAL: LEGOBATMAN 0x009373d0
Unk5a64b0Entry g_unk009373d0[3] = {
    {"Default",
     0,
     0,
     0.2f,
     196761,
     -1,
     63,
     28,
     {0, 0, 0, 0, 65535},
     {0, 0, 0, 0, 65535},
     {0, 0, 0, 0, 65535},
     {0, 0, 0, 0},
     {{29, {0.0f, 0.0991f, 0.0f, 0.0762f}},
      {30, {0.0f, -0.0991f, 0.0f, 0.0762f}}},
     0,
     0,
     0,
     0},
    {"MindControl",
     0,
     0,
     0.5f,
     8454252,
     -1,
     63,
     244,
     {0, 0, 0x3e3851ec, 0, 65535},
     {0, 0, 0, 0, 65535},
     {0, 0, 0, 0, 65535},
     {0, 0, 0, 0},
     {{245, {0.0f, 0.0f, 0.9f, 0.0f}}, {65535, {0.0f, 0.0f, 0.0f, 0.0f}}},
     0,
     0,
     0,
     0},
    {0,
     0,
     0,
     0.0f,
     0,
     0,
     0,
     0,
     {0, 0, 0, 0, 0},
     {0, 0, 0, 0, 0},
     {0, 0, 0, 0, 0},
     {0, 0, 0, 0},
     {{0, {0.0f, 0.0f, 0.0f, 0.0f}}, {0, {0.0f, 0.0f, 0.0f, 0.0f}}},
     0,
     0,
     0,
     0},
};
// GLOBAL: LEGOBATMAN 0x00937608
Unk00937608Item g_unk00937608[10] = {
    {"batman",
     "batgirl",
     "batman",
     0,
     &g_unk009cd9ac,
     0,
     98,
     98,
     -1,
     {0x100919, 0x100919, 0x100919, 0x100919},
     0x110008,
     {0x100900, 0x100900, 0x100900, 0x100900},
     0,
     0,
     0,
     0,
     0},
    {"batman",
     "batgirl",
     "batman_heat",
     "heat",
     &g_unk009cd9b0,
     1,
     98,
     105,
     -1,
     {0x40448c, 0x40448c, 0x40448c, 0x40448c},
     0x480008,
     {0x404400, 0x404400, 0x404400, 0x404400},
     0,
     0,
     0,
     0,
     0},
    {"batman",
     "batgirl",
     "batman_glide",
     "glide",
     &g_unk009cd9b4,
     770,
     98,
     97,
     -1,
     {0x100819, 0x100819, 0x100819, 0x100819},
     0x110008,
     {0x100800, 0x100800, 0x100800, 0x100800},
     0,
     4,
     0,
     0,
     0},
    {"batman",
     "batgirl",
     "batman_demolition",
     "demolition",
     &g_unk009cd9b8,
     772,
     98,
     99,
     -1,
     {0x80a029, 0x80a029, 0x80a029, 0x80a029},
     0x828008,
     {0x80a000, 0x80a000, 0x80a000, 0x80a000},
     0,
     0,
     0,
     0,
     0},
    {"batman",
     "batgirl",
     "batman_sonar",
     "sonar",
     &g_unk009cd9bc,
     8,
     98,
     104,
     -1,
     {0x20124a, 0x20124a, 0x20124a, 0x20124a},
     0x240008,
     {0x201200, 0x201200, 0x201200, 0x201200},
     0,
     0,
     0,
     0,
     0},
    {"robin",
     "nightwing",
     "robin",
     0,
     &g_unk009cd9c0,
     0,
     114,
     114,
     -1,
     {0x200399, 0x200399, 0x200399, 0x200399},
     0x20018,
     {0x2002a0, 0x2002a0, 0x2002a0, 0x2002a0},
     0,
     0,
     0,
     0,
     0},
    {"robin",
     "nightwing",
     "robin_water",
     "scuba",
     &g_unk009cd9c4,
     272,
     114,
     119,
     -1,
     {0x404589, 0x404589, 0x404589, 0x404589},
     0x44008,
     {0x404420, 0x404420, 0x404420, 0x404420},
     0,
     0,
     0,
     0,
     0},
    {"robin",
     "nightwing",
     "robin_technology",
     "techno",
     &g_unk009cd9c8,
     288,
     114,
     116,
     -1,
     {0x9199, 0x9199, 0x9199, 0x9199},
     0x108018,
     {0x9020, 0x9020, 0x9020, 0x9020},
     0,
     0,
     0,
     0,
     0},
    {"robin",
     "nightwing",
     "robin_magnet",
     "magno",
     &g_unk009cd9cc,
     64,
     114,
     109,
     -1,
     {0x2999, 0x2999, 0x2999, 0x2999},
     0x82018,
     {0x2820, 0x2820, 0x2820, 0x2820},
     0,
     2097152,
     0,
     0,
     0},
    {"robin",
     "nightwing",
     "robin_attract",
     "attracto",
     &g_unk009cd9d0,
     384,
     114,
     100,
     -1,
     {0x10399, 0x10399, 0x10399, 0x10399},
     0x30018,
     {0x10220, 0x10220, 0x10220, 0x10220},
     0,
     0,
     0,
     0,
     0},
};
// GLOBAL: LEGOBATMAN 0x00937928
Unk004e59a0Ent g_unk00937928[55] = {
    {860, 0, -1, 0, 0},
    {861, 0, -1, 0, 0},
    {862, 0, -1, 0, 0},
    {863, 0, -1, 0, 1000},
    {864, 0, -1, 0, 2000},
    {865, 0, -1, 0, 3000},
    {866, 0, -1, 0, 4000},
    {867, 0, -1, 0, 5000},
    {868, 0, -1, 0, 6000},
    {869, 0, -1, 0, 7000},
    {870, 0, -1, 0, 8000},
    {871, 0, -1, 0, 9000},
    {872, 0, -1, 0, 10000},
    {873, 1, -1, &g_unk009ca904, 11000},
    {874, 1, -1, &AREA_9ca908, 12000},
    {875, 1, -1, &AREA_9ca8f8, 13000},
    {876, 1, -1, &AREA_9ca8fc, 14000},
    {877, 1, -1, &AREA_9ca900, 15000},
    {878, 1, -1, &g_unk009ca904, 16000},
    {879, 1, -1, &AREA_9ca908, 17000},
    {880, 1, -1, &AREA_9ca8f8, 18000},
    {881, 1, -1, &AREA_9ca8fc, 19000},
    {882, 1, -1, &AREA_9ca900, 20000},
    {883, 1, -1, &g_unk009ca904, 21000},
    {884, 1, -1, &AREA_9ca908, 22000},
    {885, 1, -1, &AREA_9ca8f8, 23000},
    {886, 1, -1, &AREA_9ca8fc, 24000},
    {887, 1, -1, &AREA_9ca900, 25000},
    {888, 1, -1, &g_unk009ca904, 26000},
    {889, 1, -1, &AREA_9ca908, 27000},
    {890, 1, -1, &AREA_9ca8f8, 28000},
    {891, 1, -1, &AREA_9ca8fc, 29000},
    {892, 1, -1, &AREA_9ca900, 30000},
    {893, 1, -1, &g_unk009ca904, 31000},
    {894, 1, -1, &AREA_9ca908, 32000},
    {895, 1, -1, &AREA_9ca8f8, 33000},
    {896, 1, -1, &AREA_9ca8fc, 34000},
    {897, 1, -1, &AREA_9ca900, 35000},
    {898, 1, -1, &g_unk009ca904, 36000},
    {899, 1, -1, &AREA_9ca908, 37000},
    {900, 1, -1, &AREA_9ca908, 38000},
    {901, 1, -1, &AREA_9ca908, 39000},
    {902, 1, -1, &AREA_9ca908, 40000},
    {903, 3, -1, 0, 41000},
    {904, 3, -1, 0, 42000},
    {905, 3, -1, 0, 43000},
    {906, 3, -1, 0, 44000},
    {907, 3, -1, 0, 45000},
    {908, 3, -1, 0, 46000},
    {909, 3, -1, 0, 47000},
    {910, 3, -1, 0, 48000},
    {911, 3, -1, 0, 49000},
    {912, 3, -1, 0, 50000},
    {913, 4, -1, 0, 4000000000u},
    {-1, 0, 0, 0, 0},
};
// GLOBAL: LEGOBATMAN 0x00937bbc
i16 *g_unk00937bbc[8] = {
    &id_BAT,    &id_JOKER_GOON_GUN,   &id_WEIRDO1,          &id_WEIRDO2,
    &id_ALFRED, &id_PENGUIN_GOON_GUN, &id_RIDDLER_GOON_GUN, 0};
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
// GLOBAL: LEGOBATMAN 0x009c5b24
RIPPLE_SET *g_unk009c5b24 = 0;

// TCS layout, from saga-pc legogame/game.h
struct EPISODESAVE_s {         // size 0xc
  f32 superstory_time_limit;   // 0x0
  i32 superstory_score_target; // 0x4

  union { // size 0x4
    u32 flags;

    struct {                  // size 0x4
      u8 superstory_complete; // 0x8
      u8 reserved_0x9[3];     // 0x9
    };
  }; // 0x8
};

void ReCalculateCompletionPoints(void);

extern struct EPISODESAVE_s *EpisodeSave;
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
extern nuvec_s v010;
struct WORLDINFO_s;
// GLOBAL: LEGOBATMAN 0x00ac73b0
struct WORLDINFO_s;
// GLOBAL: LEGOBATMAN 0x00acb084
struct WORLDINFO_s;

// FUNCTION: LEGOBATMAN 0x004395a0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00439660
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00439680
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// from saga-pc legogame/game_deb.cpp (exact there, same size)
extern u16 temp_xrot;
extern u16 temp_yrot;
void FindAnglesXY(nuvec_s *direction, u16 *x_rotation, u16 *y_rotation);

struct SplashPadView {
  void *pad;
};
struct SplashObjView {
  char pad0[0x80];
  nuvec_s pos80;
  char pad1[0x1e0 - 0x8c];
  f32 f1e0;
  char pad2[0x21c - 0x1e4];
  f32 f21c;
  f32 f220;
  char pad3[0x112c - 0x224];
  SplashPadView *p112c;
};
struct ShadowEd00439fd0;
struct SplashWorldView {
  char pad0[0x138];
  void *debris;
  char pad13c[0x2aec - 0x13c];
  void *burnset;
  char pad2af0[0x5284 - 0x2af0];
  ShadowEd00439fd0 *shadow_editor;
};
extern WORLDINFO_s *WORLD;
extern i32 g_unk009665f0;
i32 AddGameDebrisXYZ(APIDEBRISSYS_s *system, i32 type, f32 x, f32 y, f32 z);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
struct nupad_s;
void NewRumble(nupad_s *pad, f32 strength, i32);
struct nupad_s;
void NewBuzzFrames(nupad_s *pad, i32 frames, i32);

struct Fun4396c0Inner {
  char pad0[0x24];
  struct {
    char pad[0x13c];
    u32 f13c;
  } *c;
};
struct Fun4396c0Obj {
  char pad0[0x54];
  Fun4396c0Inner *a;
  char pad1[0x80 - 0x58];
  nuvec_s pos;
  char pad2[0xac - 0x8c];
  f32 f0ac;
  char pad3[0x1fc - 0xb0];
  u32 f1fc;
  char pad4[0x257 - 0x200];
  u8 f257;
  char pad5[0x1410 - 0x258];
  u32 f1410;
  char pad6[0x1534 - 0x1414];
  f32 f1534;
  f32 f1538;
  char pad7[0x154c - 0x153c];
  f32 f154c;
};
extern GameObject_s *Player[8];
extern f32 g_f50;
i32 DebrisPreCheckCollisions(void *position, f32 radius);
i32 DebrisCollisionCheck3(nuvec_s *position, f32 radius, f32 y_scale);
i32 DebrisTorusCollisionCheck3(nuvec_s *position, f32 radius, f32 y_scale);
i32 CannotKill(struct Obj005dfb50 *obj);
extern "C" i32 Player_HasInvincibility(void *object);
i32 ObjHitObj(GameObject_s *a, GameObject_s *target, i32 damage, i32 b, i32 c,
              i32 context);

struct Unk_004396b0_s {
  u8 unk_00[0x4];
  u8 value; // 0x4
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x004396b0
u8 Unk_004396b0_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x004396c0
void FUN_004396c0(void) {
  DebrisPreCheckCollisions((char *)GameCam + 0x11c, 50.0f);
  f32 z = 0.0f;
  for (Fun4396c0Obj **pp = (Fun4396c0Obj **)Player;
       (i32)pp < (i32)(((Fun4396c0Obj **)Player) + 8); pp++) {
    Fun4396c0Obj *p = *pp;
    if (p && (p->f1fc & 0x1000) && p->f257 == 0 && p->f154c <= z &&
        !(p->f1534 > z) && !(p->f1410 & 0x4000000) &&
        CannotKill((struct Obj005dfb50 *)p) == 0 &&
        Player_HasInvincibility(p) == 0 && !(p->a->c->f13c & 0x4008000)) {
      if (DebrisCollisionCheck3(&p->pos, p->f0ac, p->f1538) != -1) {
        ObjHitObj(0, (GameObject_s *)p, 1, 0, 0, 1);
      }
      if (DebrisTorusCollisionCheck3(&p->pos, p->f0ac, p->f1538) != -1) {
        ObjHitObj(0, (GameObject_s *)p, 1, 0, 0, 1);
      }
    }
  }
}

struct TERRSURFACE_s;
// GLOBAL: LEGOBATMAN 0x00962738
extern TERRSURFACE_s LayerTypes[17];
extern f32 FRAMETIME;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
struct CHARACTERMODEL_s;
f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 anim);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
void AddVariableShotDebrisEffectTimed1(i32 effect, NUVEC *position, i32 count,
                                       f32 time, i16 z_rotation, i16 y_rotation,
                                       NUMTX *particle_orientation);
void AddVariableShotDebrisEffect(i32 effect, nuvec_s *pos, i32 a, i16 b, i16 c);

// FUNCTION: LEGOBATMAN 0x00439850
void FUN_00439850(char *obj) {
  char *world = (char *)WorldInfo_CurrentlyActive();
  if (*(i8 *)(obj + 0x257) != 0 || *(i8 *)(obj + 0x9db) == 0x2b) {
    return;
  }
  i8 c = *(i8 *)(obj + 0x24f);
  if (c != -1 && (LayerTypes[c].flags & 1) != 0) {
    return;
  }
  if (*(f32 *)(obj + 0x21c) == 2000000.0 || c != 4 ||
      !(*(f32 *)(obj + 0x17c) < *(f32 *)(obj + 0x220))) {
    return;
  }
  nuvec_s pos;
  f32 amount = *(f32 *)(obj + 0x22c);
  f32 speed = AnimSpeedZ(*(CHARACTERMODEL_s **)(obj + 0x50), 0xe0);
  f32 zero = 0.0f;
  if (speed <= zero) {
    speed = *(f32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0xb0) * 0.5;
  }
  f32 top = *(f32 *)(obj + 0x220);
  if (*(i32 *)(*(char **)(*(char **)(world + 0x138) + 8) + 0x71c) == -1) {
    return;
  }
  if (!(speed <= zero)) {
    f32 scale = 1.0f;
    f32 rate = (amount / speed) * 50.0;
    if (rate < zero) {
      rate = zero;
    }
    rate *= scale;
    if (2000000.0 != top) {
      pos.x = *(f32 *)(obj + 0x5c);
      pos.y = *(f32 *)(obj + 0x220);
      pos.z = *(f32 *)(obj + 0x64);
      AddVariableShotDebrisEffectTimed1(
          *(i32 *)(*(char **)(*(char **)((char *)WORLD + 0x138) + 8) + 0x71c),
          (nuvec_s *)&pos, (i32)rate, FRAMETIME, 0, 0, 0);
      return;
    }
    nuvec_s a;
    nuvec_s b;
    a.x = *(f32 *)(obj + 0x5c);
    a.y = *(f32 *)(obj + 0x21c);
    a.z = *(f32 *)(obj + 0x64);
    if (*(f32 *)(obj + 0x218) != 2000000.0) {
      b.x = *(f32 *)(obj + 0x8c);
      b.y = *(f32 *)(obj + 0x218);
      b.z = *(f32 *)(obj + 0x94);
    } else {
      b = a;
    }
    i32 n = ParticlesPerSecond(rate, FRAMETIME);
    if (n > 0) {
      f64 dx = a.x - b.x;
      f64 dz = a.z - b.z;
      do {
        f32 r = qrand() * (f64)(1.0f / 65535.0f);
        pos.x = dx * r + b.x;
        if (top == 2000000.0) {
          pos.y = b.y + r * (a.y - b.y);
        } else {
          pos.y = top;
        }
        pos.z = dz * r + b.z;
        AddVariableShotDebrisEffect(
            *(i32 *)(*(char **)(*(char **)(world + 0x138) + 8) + 0x71c),
            (nuvec_s *)&pos, 1, 0, 0);
        n--;
      } while (n > 0);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00439bf0
void FUN_00439bf0(SplashObjView *obj, nuvec_s *pos, i32 flag) {
  f32 diff = obj->f220 - obj->f21c;
  i32 c = diff >= 0.0f && diff < obj->f1e0 * 0.6666666865348816;
  i32 type = g_unk009665f0;
  i32 s2 = flag == 0 ? (c ? 0x63 : 0x61) : (c ? 0x64 : 0x62);
  AddGameDebrisXYZ((APIDEBRISSYS_s *)((SplashWorldView *)WORLD)->debris, type,
                   pos->x, obj->f220, pos->z);
  GameAudio_PlaySfx(s2, &obj->pos80, 0, 0);
  NewRumble((nupad_s *)obj->p112c->pad, 0.3f, 0);
  NewBuzzFrames((nupad_s *)obj->p112c->pad, 1, 0);
}

struct GameObject_s;
struct EXPLOSION;
i32 Cheat_IsOn(CHEAT_s *cheat);
void FUN_005cfc30(struct Unk5cfc30Obj *obj, nuvec_s *start, nuvec_s *end);
EXPLOSION *AddExplosion(nuvec_s *position, float radius, float strength,
                        GameObject_s *object, i32 effect, i32 flags, i32 b);

// FUNCTION: LEGOBATMAN 0x00439d10
void FUN_00439d10(char *obj) {
  f32 pos[3];
  f32 radius;
  f32 strength;
  i32 flags;
  i32 b;
  FUN_005cfc30((struct Unk5cfc30Obj *)obj, (nuvec_s *)pos, NULL);
  flags = 0x17;
  if ((obj[0x1fc] & 0x80) && Cheat_IsOn(&g_unk00936f10[CHEAT_SUPERJEDISLAM])) {
    radius = 1.0f;
    flags = 0x37;
    b = flags - 0x35;
    strength = 0.5f;
  } else {
    radius = 0.6f;
    b = 1;
    strength = 0.3f;
  }
  char *e =
      (char *)AddExplosion((nuvec_s *)pos, radius, strength,
                           (GameObject_s *)obj, (i8)obj[0x132a], flags, -1);
  if (e != NULL) {
    e[0x32] = b;
  }
}

void PlayFootStepSfx(GameObject_s *object_);

// FUNCTION: LEGOBATMAN 0x00439de0
void FUN_00439de0(i32 unused, GameObject_s **object) {
  PlayFootStepSfx(*object);
}

struct MtlView439e00 {
  u8 pad0[0x40];
  u32 f40;
  u8 pad44[0x70 - 0x44];
  f32 f70;
  u16 s74;
};

numtl_s *NuMtlCreateEx3D(i32 count, u32 plane);
void NuMtlUpdate(numtl_s *mtl);
void NuMtlDestroy(struct MtlFlags *material);
int NuTexRead(char *path, struct Unk6e6060Tex **cursor, void *buf_end);

// FUNCTION: LEGOBATMAN 0x00439e00
void InitRippleMtl(char *name, MtlView439e00 **out, variptr_u *buf,
                   void **tex) {
  i32 *cursor = (i32 *)buf;
  char path[0x40] = "stuff\\";
  if (name != NULL) {
    *out = (MtlView439e00 *)NuMtlCreateEx3D(1, 1);
    (*out)->f40 &= 0xfffffcff;
    (*out)->f40 &= 0xfffff3ff;
    (*out)->f70 = 1.0f;
    (*out)->f40 = ((*out)->f40 & 0xffff7fff) | 0x4000;
    (*out)->f40 = ((*out)->f40 & 0xfffffff2) | 2;
    (*out)->f40 = ((*out)->f40 & 0xffffffdf) | 0x10;
    (*out)->f40 = ((*out)->f40 & 0xfffeffff) | 0x20000;
    NuStrCat(path, name);
    *cursor = (*cursor + 0xf) & 0xfffffff0;
    (*out)->s74 = (u16)NuTexRead(path, (struct Unk6e6060Tex **)cursor, *tex);
    if ((*out)->s74 == 0) {
      NuMtlDestroy((struct MtlFlags *)(*out));
      *out = NULL;
    } else {
      NuMtlUpdate((numtl_s *)(*out));
    }
    return;
  }
  *out = NULL;
}

// FUNCTION: LEGOBATMAN 0x00439f80
void BuildRippleMtx(numtx_s *matrix, nuvec_s *normal, nuvec_s *position, u16,
                    u16) {
  FindAnglesXY(normal, NULL, NULL);
  NuMtxSetRotationX(matrix, temp_xrot);
  NuMtxRotateY(matrix, temp_yrot);
  NuMtxTranslate(matrix, position);
}

// 0x28 bytes, the array at world+0x4808
union RippleColor0043a110 {
  u32 value;
  struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
  };
};
struct RippleType0043a110 {
  RippleColor0043a110 start_color;
  RippleColor0043a110 end_color;
  f32 lifetime;
  f32 initial_size;
  f32 end_size;
  char pad14[0x24 - 0x14];
  void *material;
};
struct World0043a110 {
  char pad0[0x4808];
  RippleType0043a110 *ripple_effects;
  i32 ripple_effect_count;
  union {
    struct {
      i32 water_ripple_effect;
      i32 sabre_ripple_effect;
    };
    i32 ripple_effect_of_type[2];
  };
};
struct Obj0043a110 {
  char pad0[0x54];
  struct {
    char pad0[0x24];
    struct {
      char pad0[0xb0];
      f32 run_speed;
    } *game_character;
  } *character_data;
  char pad58[0x68 - 0x58];
  nuvec_s velocity;
  char pad74[0x80 - 0x74];
  nuvec_s collision_position;
  char pad8c[0x1dc - 0x8c];
  f32 bounds_radius;
  char pad1e0[0x220 - 0x1e0];
  f32 water_height;
  char pad224[0x246 - 0x224];
  u16 angle;
  char pad248[0x253 - 0x248];
  u8 water_intersects;
  u8 model_draw_result;
  char pad255[0x257 - 0x255];
  u8 dead;
  char pad258[0x8a8 - 0x258];
  nuvec_s contact_position;
  nuvec_s contact_normal;
  u8 contact_material;
  char pad8c1[0x112c - 0x8c1];
  struct {
    char pad0[0x28];
    f32 input_magnitude;
  } *pad;
  char pad1130[0x15c0 - 0x1130];
  u8 contact_count;
};
// GLOBAL: LEGOBATMAN 0x00aca588
extern i32 g_unk00aca588;
extern "C" f32 NuFsqrt(f32 f);
void PlaySfx(char *name, struct nuvec_s *position);
void VecRotateAxis(nuvec_s *vector, u16 angle, nuvec_s *axis);
struct RIPPLE_SET;
void AddRipple(struct RIPPLE_SET *set, NUMTX *matrix, f32 size, f32 growth,
               f32 lifetime, f32 delay, u32 start_color, u32 end_color,
               i32 flags, void *material, NUVEC *velocity);

// FUNCTION: LEGOBATMAN 0x0043a110
void AddSurfaceRipples(GameObject_s *obj) {
  Obj0043a110 *object = (Obj0043a110 *)obj;
#define RIPPLE_WORLD ((World0043a110 *)WORLD)
  NUVEC position;
  NUVEC normal;
  NUVEC seed;
  NUVEC velocity;
  NUMTX matrix;
  if (RIPPLE_WORLD->ripple_effects == NULL || object->dead != 0) {
    return;
  }
  if (object->contact_count == 1 && object->contact_material == 12) {
    f32 rate = object->pad->input_magnitude /
               object->character_data->game_character->run_speed * 100.0;
    if (rate < 0.5f) {
      rate = 0.5f;
    }
    i32 count = ParticlesPerSecond(rate, FRAMETIME);
    if (count > 0) {
      position = object->contact_position;
      normal = object->contact_normal;
      BuildRippleMtx(&matrix, &normal, &position, 0, 0);
      seed = normal;
      seed.x = FRAMETIME * seed.x;
      seed.y = FRAMETIME * seed.y;
      seed.z = FRAMETIME * seed.z;
      f32 swap_y = seed.y;
      seed.y = -seed.z;
      f32 swap_x = seed.x;
      seed.x = swap_y;
      seed.z = -swap_x;
      for (i32 i = 0; i < count; ++i) {
        u16 angle = (u16)qrand();
        velocity = seed;
        VecRotateAxis(&velocity, angle, &normal);
        ((void (*)(void *, NUMTX *, f32, f32, f32, f32, RippleColor0043a110,
                   RippleColor0043a110, i32, void *, NUVEC *))AddRipple)(
            (struct ripple_set_s *)g_unk009c5b24, &matrix,
            RIPPLE_WORLD->ripple_effects[RIPPLE_WORLD->sabre_ripple_effect]
                .initial_size,
            RIPPLE_WORLD->ripple_effects[RIPPLE_WORLD->sabre_ripple_effect]
                .end_size,
            RIPPLE_WORLD->ripple_effects[RIPPLE_WORLD->sabre_ripple_effect]
                .lifetime,
            0.0f,
            RIPPLE_WORLD->ripple_effects[RIPPLE_WORLD->sabre_ripple_effect]
                .start_color,
            RIPPLE_WORLD->ripple_effects[RIPPLE_WORLD->sabre_ripple_effect]
                .end_color,
            15,
            RIPPLE_WORLD->ripple_effects[RIPPLE_WORLD->sabre_ripple_effect]
                .material,
            &velocity);
      }
    }
    // The position stays unwritten when no particles are emitted.
    if (ParticlesPerSecond(1.0f, FRAMETIME) > 0) {
      PlaySfx("SabFField", &position);
    }
  } else {
    if (object->water_intersects == 0 || object->model_draw_result == 0) {
      return;
    }
    f32 speed = NuFsqrt(object->velocity.x * object->velocity.x +
                        object->velocity.z * object->velocity.z) /
                object->character_data->game_character->run_speed;
    if (speed > 1.0f) {
      speed = 1.0f;
    }
    f32 rate = speed * 7.5;
    if (rate < 1.0f) {
      rate = 1.0f;
    }
    i32 count = ParticlesPerSecond(rate, FRAMETIME);
    if (count <= 0) {
      return;
    }
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    BuildRippleMtx(&matrix, &v010, &position, 0, 0);
    for (i32 i = 0; i < count; ++i) {
      f32 radius = object->bounds_radius;
      f32 size;
      f32 growth;
      matrix.m30 = (qrand() * (f64)(1.0f / 65535.0f) - 0.5) * radius +
                   object->collision_position.x;
      matrix.m31 = object->water_height + (f64)0.001f;
      matrix.m32 = (qrand() * (f64)(1.0f / 65535.0f) - 0.5) * radius +
                   object->collision_position.z;
      f32 offset = object->bounds_radius * 0.75 * speed;
      matrix.m30 += NuSinApprox(object->angle) * offset;
      matrix.m32 += NuCosApprox(object->angle) * offset;
      if (g_unk00aca588 != 0) {
        size = (1.0 - qrand() * (f64)(1.0f / 65535.0f) * 0.5) *
               object->bounds_radius;
        growth = (qrand() * (f64)(1.0f / 65535.0f) * 0.5 + 1.5) *
                 object->bounds_radius;
      } else {
        size = (qrand() * (f64)(1.0f / 65535.0f) * 0.5 + 0.0) *
               object->bounds_radius;
        if (size < (f64)0.2f) {
          size = qrand() * (f64)(1.0f / 65535.0f) * (f64)0.1f + (f64)0.15f;
        }
        growth = (qrand() * (f64)(1.0f / 65535.0f) * 0.5 + 1.25) *
                 object->bounds_radius;
        if (growth < 0.3f) {
          growth = qrand() * (f64)(1.0f / 65535.0f) * (f64)0.1f + 0.25;
        }
      }
      ((void (*)(void *, NUMTX *, f32, f32, f32, f32, RippleColor0043a110,
                 RippleColor0043a110, i32, void *, NUVEC *))AddRipple)(
          (struct ripple_set_s *)g_unk009c5b24, &matrix, size, growth,
          RIPPLE_WORLD->ripple_effects[RIPPLE_WORLD->water_ripple_effect]
              .lifetime,
          0.0f,
          RIPPLE_WORLD->ripple_effects[RIPPLE_WORLD->water_ripple_effect]
              .start_color,
          RIPPLE_WORLD->ripple_effects[RIPPLE_WORLD->water_ripple_effect]
              .end_color,
          7,
          RIPPLE_WORLD->ripple_effects[RIPPLE_WORLD->water_ripple_effect]
              .material,
          NULL);
    }
  }
#undef RIPPLE_WORLD
}

// FUNCTION: LEGOBATMAN 0x0043a810
void Unk_0043a810(void) {}
// GLOBAL: LEGOBATMAN 0x00966a78
extern u16 *g_unk00966a78;
