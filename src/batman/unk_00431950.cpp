// batman/unk_00431950.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "unk_00431950.h"
#include "../gameapi/apiobject_load.h"
#include "../gameapi/area_unk.h"
#include "../gameapi/cheats_unk.h"
#include "../gameapi/customiser_settings_unk.h"
#include "../gameapi/cutscene/cutscene_types.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/fadesys_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/gamemsg_unk.h"
#include "../gameapi/gizmoblowup_unk.h"
#include "../gameapi/gizobstacle_unk.h"
#include "../gameapi/lighting_unk.h"
#include "../gameapi/statuspacket_unk.h"
#include "../gameapi/timer_unk.h"
#include "../gameapi/unk_0060f560.h"
#include "../gameapi/zipup_unk.h"
#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "adaptivedifficulty_unk.h"
#include "batman_types.h"
#include "nufpjmp_unk.h"
#include "tempoptions_unk.h"
#include <stddef.h>

// Points per kind: 0 super story, 1 area, 2 character, 3 mission, 4 cheat,
// 5 hint, 6 gold brick.
struct PointInfo00434630 {
  i32 total[7];
  i32 got[7];
};

// GLOBAL: LEGOBATMAN 0x00936e34
i32 g_unk00936e34 = 1;
// GLOBAL: LEGOBATMAN 0x00936e38
i32 g_unk00936e38 = 1;
// GLOBAL: LEGOBATMAN 0x00936e3c
f32 g_unk00936e3c = 0.01f;
// GLOBAL: LEGOBATMAN 0x00936e40
f32 g_unk00936e40 = -0.025f;
// Settings by adaptive difficulty level.
// GLOBAL: LEGOBATMAN 0x00936e54
i8 g_unk00936e54[5][4] = {
    {0, 0, 0, 0}, {1, 0, 0, 0}, {1, 1, 0, 0}, {1, 1, 1, 0}, {1, 1, 1, 1}};
// GLOBAL: LEGOBATMAN 0x00936e68
i8 (*g_unk00936e68)[4] = g_unk00936e54;
// Menu arrows and the like.
extern i16 g_unk009cd838;
extern CHEAT_s g_unk00936f10[71];
extern i16 g_unk009cd950;
extern i16 g_unk009cd9b0;
extern i16 g_unk009cd9b4;
extern i16 g_unk009cd9b8;
extern i16 g_unk009cd9bc;
extern i16 g_unk009cd9c4;
extern i16 g_unk009cd9c8;
extern i16 g_unk009cd9cc;
extern i16 g_unk009cd9d0;
struct Unk433910Obj;
struct Unk433b50Obj;
u32 Unk_00433910(void *context, Unk433910Obj *obj, u32 flags);
void FUN_00433970(Unk433b50Obj *obj, NUVEC *position);
void FUN_00433b50(Unk433b50Obj *obj, NUVEC *position);
// GLOBAL: LEGOBATMAN 0x00936e6c
char *g_unk00936e6c[5] = {"\xc2\xab", "\xc2\xa3", "<", ">", "\xc2\xa4"};
// The videos, with their names in the menu.
// GLOBAL: LEGOBATMAN 0x00936e80
Trailer004b01d0 g_unk00936e80[6] = {
    {"demointro", &g_unk009cd838},
    {"guinness", 0},
    {"mainintro", 0},
    {"?", 0},
    {"mainoutro", 0},
    {"tt", 0},
};
extern i16 id_PENGUIN;
extern i16 id_BATMAN;
extern i16 id_GLIDEPACK;
extern i16 id_BATGIRL;
extern i16 id_WHIP;
extern i16 id_CATWOMAN2;
extern i16 id_UMBRELLA;
extern i16 id_PENGUIN_BOMB;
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
extern CHEAT_s g_unk00936f10[71];
// GLOBAL: LEGOBATMAN 0x00936f04
CutDrawSystem g_unk00936f04 = {&g_unk00936f10[CHEAT_DISGUISES], 0xffffffff,
                               0xce};
struct CHEAT_s;
extern i16 g_unk009cd9d8;
extern i16 g_unk009cdabc;
extern i16 g_unk009cd9dc;
extern i16 g_unk009cdac8;
extern i16 g_unk009cdab8;
extern i16 g_unk009cdacc;
extern i16 g_unk009cda18;
extern i16 g_unk009cdae4;
extern i16 g_unk009cdb3c;
extern i16 g_unk009cdb38;
extern i16 g_unk009cdae0;
extern i16 g_unk009cdaec;
extern i16 g_unk009cdb10;
extern i16 g_unk009cdaf0;
extern i16 g_unk009cdaf4;
extern i16 g_unk009cdafc;
extern i16 g_unk009cdae8;
extern i16 g_unk009cdb04;
extern i16 g_unk009cdb28;
extern i16 g_unk009cdb14;
extern i16 g_unk009cdb08;
extern i16 g_unk009cdb18;
extern i16 g_unk009cdb0c;
extern i16 g_unk009cdb1c;
extern i16 g_unk009cdb24;
extern i16 g_unk009cdb00;
extern i16 g_unk009cdaf8;
extern i16 g_unk009cdb20;
extern i16 g_unk009cd9e0;
extern i16 g_unk009cd9e4;
extern i16 g_unk009cdab4;
extern i16 g_unk009cdad8;
extern i16 g_unk009cd9e8;
extern i16 g_unk009cd9ec;
extern i16 g_unk009cdad0;
extern i16 g_unk009cd9f0;
extern i16 g_unk009cd9f4;
extern i16 g_unk009cd9f8;
extern i16 g_unk009cd9fc;
extern i16 g_unk009cda00;
extern i16 g_unk009cda04;
extern i16 g_unk009cda08;
extern i16 g_unk009cda0c;
extern i16 g_unk009cdadc;
extern i16 g_unk009cdad4;
extern i16 g_unk009cda10;
extern i16 g_unk009cdb2c;
extern i16 g_unk009cdb30;
extern i16 g_unk009cdb40;
extern i16 g_unk009cdb44;
extern i16 g_unk009cdb48;
extern i16 g_unk009cdb4c;
extern i16 g_unk009cdb50;
extern i16 g_unk009cda14;
extern i16 g_unk009cdb34;
extern i16 g_unk009cda1c;
extern i16 g_unk009cda48;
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
extern i16 g_unk009cda4c;
extern i16 g_unk009cda50;
extern i16 g_unk009cda54;
extern i16 g_unk009cda58;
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
extern Unk5a64b0Entry g_unk009373d0[3];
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
// GLOBAL: LEGOBATMAN 0x009375b0
i16 g_unk009375b0[8] = {'0', '1', '2', '3', '4', '5', '6', -1};
struct Unk0040c390Obj;
static void Unk_004335f0(Unk0040c390Obj *obj, u32 *out);
// GLOBAL: LEGOBATMAN 0x009375c0
SHARDSYS g_unk009375c0 = {g_unk009375b0, (void *)Unk_004335f0, 0};
// GLOBAL: LEGOBATMAN 0x009375cc
ZIPUPSTATE g_unk009375cc = {
    61,      63,   65,      0xffff, 0xffff, 0xffff, {0.0f, -0.1143f, -0.0859f},
    0.8896f, 0.0f, 1.9884f, 0.0f,   1.439f, 0.84f,  {1},
    -1};
// GLOBAL: LEGOBATMAN 0x00937604
u16 g_unk00937604[2] = {46, 47};
extern i16 g_unk009cd9b0;
extern i16 g_unk009cd9b4;
extern i16 g_unk009cd9b8;
extern i16 g_unk009cd9bc;
extern i16 g_unk009cd9c4;
extern i16 g_unk009cd9c8;
extern i16 g_unk009cd9cc;
extern i16 g_unk009cd9d0;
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
extern i16 g_unk009cd9ac;
extern i16 g_unk009cd9c0;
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
struct Unk004e59a0Ent {
  i16 id;
  u8 b2;
  i8 b3;
  void *area;
  u32 f8;
};
struct AREADATA_s;
struct CableWorldInner;
extern i32 g_unk009ca904;
extern AREADATA_s *AREA_9ca908;
extern AREADATA_s *AREA_9ca8f8;
extern AREADATA_s *AREA_9ca8fc;
extern CableWorldInner *AREA_9ca900;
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
// GLOBAL: LEGOBATMAN 0x009363b4
extern i16 id_WEIRDO1;
// GLOBAL: LEGOBATMAN 0x009363b8
extern i16 id_WEIRDO2;
extern i16 id_BAT;
extern i16 id_JOKER_GOON_GUN;
extern i16 id_ALFRED;
extern i16 id_PENGUIN_GOON_GUN;
extern i16 id_RIDDLER_GOON_GUN;
// GLOBAL: LEGOBATMAN 0x00937bbc
i16 *g_unk00937bbc[8] = {
    &id_BAT,    &id_JOKER_GOON_GUN,   &id_WEIRDO1,          &id_WEIRDO2,
    &id_ALFRED, &id_PENGUIN_GOON_GUN, &id_RIDDLER_GOON_GUN, 0};
// GLOBAL: LEGOBATMAN 0x00937bdc
char *g_unk00937bdc = "credits";
// The last entry ends the table.
// GLOBAL: LEGOBATMAN 0x00937be0
SECURITYDOORTYPE_s g_unk00937be0[3] = {
    {"NoDoor",
     1,
     56,
     65535,
     58,
     65535,
     57,
     65535,
     -1,
     65535,
     -1,
     65535,
     0,
     {0.15f, 0.0f, 0.05f},
     {0.0f, 0.0f, 0.0f},
     {0.0f, -0.2f, 0.1f},
     0,
     0,
     {"Umbrella_Open", "Umbrella_Close"},
     65535,
     -1,
     {0.0f, 0.0f, 0.0f},
     65535,
     0,
     Unk_00433910,
     FUN_00433970,
     0,
     {0.0f, 0.0f, 0.0f, 0.0f},
     0,
     0,
     0.0f,
     0.0f},
    {"LoveHearts",
     1,
     56,
     65535,
     59,
     65535,
     60,
     65535,
     -1,
     65535,
     -1,
     65535,
     0,
     {0.15f, 0.0f, 0.05f},
     {0.0f, 0.0f, 0.0f},
     {0.0f, -0.2f, 0.1f},
     0,
     0,
     {"Umbrella_Open", "Umbrella_Close"},
     65535,
     -1,
     {0.0f, 0.0f, 0.0f},
     65535,
     0,
     0,
     FUN_00433b50,
     0,
     {0.0f, 0.0f, 0.0f, 0.0f},
     0,
     0,
     0.0f,
     0.0f},
    {0},
};
struct LEVELDATA_s;
// GLOBAL: LEGOBATMAN 0x009ca7a4
extern LEVELDATA_s *BatcaveLevels[6];
// GLOBAL: LEGOBATMAN 0x00937d84
Unk60f560Entry g_unk00937d84[5] = {
    {(i32 *)BatcaveLevels, 4, 0x232},
    {(i32 *)BatcaveLevels, 8, 0x16d},
    {(i32 *)BatcaveLevels, 0x10, 0x16d},
    {(i32 *)BatcaveLevels, 0x20, 0x16d},
    {0, 0, 0},
};
// GLOBAL: LEGOBATMAN 0x00937dc0
u32 g_937dc0 = 204;
// GLOBAL: LEGOBATMAN 0x00937dc4
u32 g_937dc4 = 205;
extern i16 g_unk009cd950;
// GLOBAL: LEGOBATMAN 0x00937dc8
CHEATENTRY_s g_unk00937dc8[37] = {
    {&g_unk00936f10[53], 0, "------", -1, 0, 0, 0, 0},
    {&g_unk00936f10[6], 10000, "YK4TPH", -1, "shopextra01", 0, 0, 0},
    {&g_unk00936f10[7], 20000, "RAFTU8", -1, "shopextra02", 0, 0, 0},
    {&g_unk00936f10[9], 30000, "KLKL4G", -1, "shopextra03", 0, 0, 0},
    {&g_unk00936f10[2], 40000, "GEC3MD", -1, "shopextra04", 0, 0, 0},
    {&g_unk00936f10[0], 50000, "EWAW7W", -1, "shopextra05", 0, 0, 0},
    {&g_unk00936f10[33], 1000000, "N4NR3E", -1, "brickextra01", 0, 0, 0},
    {&g_unk00936f10[36], 2000000, "CX9MAT", -1, "brickextra02", 0, 0, 0},
    {&g_unk00936f10[39], 3000000, "MLVNF2", -1, "brickextra03", 0, 0, 0},
    {&g_unk00936f10[42], 4000000, "WCCDB9", -1, "brickextra04", 0, 0, 0},
    {&g_unk00936f10[45], 5000000, "18HW07", -1, "brickextra05", 0, 0, 0},
    {&g_unk00936f10[16], 100000, "LK2DY4", -1, "brickextra07", 0, 0, 0},
    {&g_unk00936f10[18], 200000, "DY13BD", -1, "brickextra08", 0, 0, 0},
    {&g_unk00936f10[38], 300000, "ZXGH9J", -1, "brickextra09", 0, 0, 0},
    {&g_unk00936f10[13], 400000, "MMN786", -1, "brickextra10", 0, 0, 0},
    {&g_unk00936f10[52], 500000, "9LRGNB", -1, "brickextra10", 0, 0, 0},
    {&g_unk00936f10[35], 100000, "GHJ2DY", -1, "brickextra06", 0, 0, 0},
    {&g_unk00936f10[50], 200000, "JXUDY6", -1, "brickextra11", 0, 0, 0},
    {&g_unk00936f10[37], 300000, "HJH7HJ", -1, "brickextra13", 0, 0, 0},
    {&g_unk00936f10[51], 400000, "ML3KHP", -1, "brickextra14", 0, 0, 0},
    {&g_unk00936f10[32], 500000, "WYD5CP", -1, "brickextra15", 0, 0, 0},
    {&g_unk00936f10[67], 10000, "RM4PR8", -1, "suitupgrade01", &g_unk009cd950,
     0, 0},
    {&g_unk00936f10[65], 20000, "JRBDCB", -1, "suitupgrade02", &g_unk009cd950,
     0, 0},
    {&g_unk00936f10[63], 30000, "XWP645", -1, "suitupgrade03", &g_unk009cd950,
     0, 0},
    {&g_unk00936f10[68], 40000, "D8NYWH", -1, "suitupgrade04", &g_unk009cd9b0,
     0, 0},
    {&g_unk00936f10[58], 50000, "BBD7BY", -1, "suitupgrade05", &g_unk009cd9b4,
     0, 0},
    {&g_unk00936f10[57], 10000, "TNTN6B", -1, "suitupgrade06", &g_unk009cd9b8,
     0, 0},
    {&g_unk00936f10[70], 20000, "N8JZEK", -1, "suitupgrade07", &g_unk009cd9b8,
     0, 0},
    {&g_unk00936f10[54], 30000, "THTL4X", -1, "suitupgrade08", &g_unk009cd9bc,
     0, 0},
    {&g_unk00936f10[55], 40000, "TL3EKT", -1, "suitupgrade09", &g_unk009cd9bc,
     0, 0},
    {&g_unk00936f10[56], 50000, "XFP4E2", -1, "suitupgrade10", &g_unk009cd9bc,
     0, 0},
    {&g_unk00936f10[69], 10000, "XPN4NG", -1, "suitupgrade11", &g_unk009cd9c4,
     0, 0},
    {&g_unk00936f10[61], 20000, "TQ09K3", -1, "suitupgrade12", &g_unk009cd9c8,
     0, 0},
    {&g_unk00936f10[59], 30000, "ZOLM6N", -1, "suitupgrade13", &g_unk009cd9cc,
     0, 0},
    {&g_unk00936f10[60], 40000, "EVG26J", -1, "suitupgrade14", &g_unk009cd9d0,
     0, 0},
    {&g_unk00936f10[66], 50000, "KHJ544", -1, "suitupgrade15", &g_unk009cd9d0,
     0, 0},
    {0, 0, "", 0, 0, 0, 0, 0},
};
// GLOBAL: LEGOBATMAN 0x009381d8
LEVELSPLINE g_unk009381d8[26] = {
    {0, "start", 2, 0, -1, -1},
    {0, "start_cam", 2, 0, -1, -1},
    {0, "point_cam", 2, 2, -1, -1},
    {0, "finish_line", 2, 2, -1, -1},
    {0, "cam_start", 2, 2, -1, -1},
    {0, "split", 2, 2, -1, -1},
    {0, "map_cam", 2, 0, -1, -1},
    {0, "map_look", 2, 0, -1, -1},
    {0, "e1_entrance", 2, 2, -1, -1},
    {0, "e2_entrance", 2, 2, -1, -1},
    {0, "e3_entrance", 2, 2, -1, -1},
    {0, "e4_entrance", 2, 2, -1, -1},
    {0, "e5_entrance", 2, 2, -1, -1},
    {0, "e6_entrance", 2, 2, -1, -1},
    {0, "jabba_entrance1", 2, 2, -1, -1},
    {0, "custom_cam", 2, 2, -1, -1},
    {0, "Turn_Around_1", 2, 1024, -1, -1},
    {0, "Turn_Around_2", 2, 1024, -1, -1},
    {0, "custard", 4, 4, -1, -1},
    {0, "bonus_zone_1", 3, 0, -1, -1},
    {0, "bonus_zone_2", 3, 0, -1, -1},
    {0, "bonus_zone_3", 3, 0, -1, -1},
    {0, "bonus_zone_4", 3, 0, -1, -1},
    {0, "bonus_zone_5", 3, 0, -1, -1},
    {0, "mission_cam", 2, 2, -1, -1},
    {0, 0, 0, 0, 0, 0},
};
// The level objects, ended by type 0xff;
// LevelObject_AddExtra puts the ones of the level files after them.
// GLOBAL: LEGOBATMAN 0x00938378
Unk426270Sc g_unk00938378[750] = {
    {4, {0, 0, 0}, "save_icon"},
    {1, {0, 0, 0}, "parallax"},
    {1, {0, 0, 0}, "legal"},
    {1, {0, 0, 0}, "status_01"},
    {1, {0, 0, 0}, "status_02"},
    {1, {0, 0, 0}, "status_03"},
    {1, {0, 0, 0}, "status_04"},
    {1, {0, 0, 0}, "status_05"},
    {1, {0, 0, 0}, "status_06"},
    {0, {0, 0, 0}, "machinegun"},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, "walkie_talkie"},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, "lever"},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, "lever_base"},
    {0, {0, 0, 0}, "lever_nob1"},
    {0, {0, 0, 0}, "lever_nob2"},
    {0, {0, 0, 0}, "lever_nob3"},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, "lever_on"},
    {0, {0, 0, 0}, "lever_off"},
    {0, {0, 0, 0}, "hack_control"},
    {0, {0, 0, 0}, "hack_door1"},
    {0, {0, 0, 0}, "hack_door2"},
    {0, {0, 0, 0}, "batarang"},
    {0, {1, 0, 0}, "batarang_glow"},
    {0, {0, 0, 0}, "robinarang"},
    {0, {1, 0, 0}, "robinarang_glow"},
    {0, {1, 0, 0}, "pistolflash"},
    {5, {1, 0, 0}, "freezeflash"},
    {0, {0, 0, 0}, "signal_base"},
    {0, {0, 0, 0}, "bat_signal_off"},
    {0, {0, 0, 0}, "bat_signal_on"},
    {0, {0, 0, 0}, "bat_signal_light"},
    {0, {0, 0, 0}, "robin_signal_off"},
    {0, {0, 0, 0}, "robin_signal_on"},
    {0, {0, 0, 0}, "robin_signal_light"},
    {0, {0, 0, 0}, "grapple_point"},
    {0, {0, 0, 0}, "grapple_point1"},
    {0, {0, 0, 0}, "tightrope_base1"},
    {0, {0, 0, 0}, "tightrope_base2"},
    {0, {0, 0, 0}, "metal_bit1"},
    {0, {0, 0, 0}, "metal_bit2"},
    {0, {0, 0, 0}, "metal_bit3"},
    {0, {0, 0, 0}, "metal_bit4"},
    {0, {0, 0, 0}, "metal_bit5"},
    {0, {0, 0, 0}, "metal_bit6"},
    {0, {0, 0, 0}, "metal_bit7"},
    {0, {0, 0, 0}, "attract_o_matic"},
    {0, {0, 0, 0}, "accessbase"},
    {0, {0, 0, 0}, "access1"},
    {0, {0, 0, 0}, "access2"},
    {0, {0, 0, 0}, "Access3"},
    {0, {0, 0, 0}, "Access4"},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, "jokertarget"},
    {0, {0, 0, 0}, "target"},
    {0, {0, 0, 0}, "Spinner_default_Base"},
    {0, {0, 0, 0}, "Spinner_default_Arm"},
    {0, {0, 0, 0}, "ice_cube"},
    {0, {0, 0, 0}, "ice_1"},
    {0, {0, 0, 0}, "ice_2"},
    {1, {0, 0, 0}, "Water_droplet"},
    {3, {0, 0, 0}, "Detonator"},
    {3, {0, 0, 0}, "SonicGun"},
    {3, {0, 0, 0}, "VacuumGun"},
    {3, {0, 0, 0}, "VacuumGun1"},
    {3, {0, 0, 0}, "MadHatterThing"},
    {0, {0, 0, 0}, "orange_1x1_brick"},
    {0, {0, 0, 0}, "yellow_1x1_brick"},
    {0, {0, 0, 0}, "brown_1x1_brick"},
    {0, {0, 0, 0}, "sand_1x1_brick"},
    {0, {0, 0, 0}, "lite_grey_1x1_brick"},
    {0, {0, 0, 0}, "blue_1x1_brick"},
    {0, {0, 0, 0}, "grey_brick"},
    {0, {0, 0, 0}, "purple_brick"},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, 0},
    {2, {0, 0, 0}, 0},
    {0, {0, 1, 0}, 0},
    {0, {0, 1, 0}, 0},
    {0, {0, 1, 0}, 0},
    {0, {0, 1, 0}, 0},
    {0, {0, 1, 0}, 0},
    {0, {0, 1, 0}, 0},
    {0, {0, 1, 0}, 0},
    {0, {0, 1, 0}, 0},
    {0, {0, 1, 0}, 0},
    {0, {0, 1, 0}, 0},
    {3, {0, 1, 0}, 0},
    {3, {0, 1, 0}, 0},
    {5, {0, 1, 0}, "vehicle_thruster"},
    {5, {0, 1, 0}, "vehicle_thruster_glow"},
    {5, {0, 1, 0}, "wingMissile"},
    {5, {0, 1, 0}, "torpGood"},
    {5, {0, 1, 0}, "torpBad"},
    {5, {0, 1, 0}, "scareBomb"},
    {5, {0, 1, 0}, "photontorpedo"},
    {5, {0, 1, 0}, "weaponGlow"},
    {5, {0, 1, 0}, "photontorpedoglow1"},
    {5, {0, 1, 0}, "weaponGlowSC"},
    {0, {0, 2, 0}, 0},
    {0, {0, 2, 0}, 0},
    {0, {0, 2, 0}, 0},
    {0, {0, 2, 0}, 0},
    {0, {0, 2, 0}, 0},
    {0, {0, 2, 0}, 0},
    {0, {0, 2, 0}, 0},
    {0, {0, 2, 0}, 0},
    {0, {0, 2, 0}, 0},
    {0, {0, 2, 0}, 0},
    {3, {0, 2, 0}, 0},
    {3, {0, 2, 0}, 0},
    {0, {0, 2, 0}, 0},
    {0, {0, 2, 0}, 0},
    {0, {0, 2, 0}, 0},
    {0, {0, 2, 0}, 0},
    {0, {0, 2, 0}, 0},
    {3, {0, 0, 0}, "icon_question"},
    {3, {0, 0, 0}, "silhouette_icon"},
    {3, {0, 0, 0}, "silhouette_icon"},
    {0, {0, 0, 0}, "icon_back_green"},
    {0, {0, 0, 0}, "icon_back_blue"},
    {0, {0, 0, 0}, "icon_back_neutral"},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, "coin_side1"},
    {0, {0, 0, 0}, "coin_side2"},
    {0, {0, 0, 0}, "coin_side3"},
    {0, {0, 0, 0}, "coin_side4"},
    {0, {0, 0, 0}, "coin_side5"},
    {0, {0, 0, 0}, "coin_side6"},
    {0, {0, 0, 0}, "coin_side7"},
    {0, {0, 0, 0}, "coin_side8"},
    {0, {0, 0, 0}, "coin_side9"},
    {0, {0, 0, 0}, "coin_side10"},
    {0, {0, 0, 0}, "silver_pan_coin1"},
    {0, {0, 0, 0}, "silver_pan_coin2"},
    {0, {0, 0, 0}, "silver_pan_coin3"},
    {0, {0, 0, 0}, "silver_pan_coin4"},
    {0, {0, 0, 0}, "silver_coin1"},
    {0, {0, 0, 0}, "silver_coin2"},
    {0, {0, 0, 0}, "silver_coin3"},
    {0, {0, 0, 0}, "silver_coin4"},
    {0, {0, 0, 0}, "gold_pan_coin1"},
    {0, {0, 0, 0}, "gold_pan_coin2"},
    {0, {0, 0, 0}, "gold_pan_coin3"},
    {0, {0, 0, 0}, "gold_pan_coin4"},
    {0, {0, 0, 0}, "gold_coin1"},
    {0, {0, 0, 0}, "gold_coin2"},
    {0, {0, 0, 0}, "gold_coin3"},
    {0, {0, 0, 0}, "gold_coin4"},
    {0, {0, 0, 0}, "blue_pan_coin1"},
    {0, {0, 0, 0}, "blue_pan_coin2"},
    {0, {0, 0, 0}, "blue_pan_coin3"},
    {0, {0, 0, 0}, "blue_pan_coin4"},
    {0, {0, 0, 0}, "blue_coin1"},
    {0, {0, 0, 0}, "blue_coin2"},
    {0, {0, 0, 0}, "blue_coin3"},
    {0, {0, 0, 0}, "blue_coin4"},
    {0, {0, 0, 0}, "heart"},
    {0, {0, 0, 0}, "flat_heart"},
    {0, {0, 0, 0}, "silver_heart"},
    {0, {0, 0, 0}, "mini_kit_pickup"},
    {0, {0, 0, 0}, "minikit_glow"},
    {0, {0, 0, 0}, "minikit_glow2"},
    {0, {0, 0, 0}, "itemglow1"},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, "red_brick"},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, "hint1"},
    {0, {0, 0, 0}, "hint2"},
    {0, {0, 0, 0}, "purple_coin1"},
    {0, {0, 0, 0}, "purple_coin2"},
    {0, {0, 0, 0}, "purple_coin3"},
    {0, {0, 0, 0}, "purple_coin4"},
    {0, {0, 0, 0}, "purple_pan_coin1"},
    {0, {0, 0, 0}, "purple_pan_coin2"},
    {0, {0, 0, 0}, "purple_pan_coin3"},
    {0, {0, 0, 0}, "purple_pan_coin4"},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, "signalglow1a"},
    {0, {0, 0, 0}, "signalglow1b"},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, "moustache"},
    {0, {0, 0, 0}, "rocket"},
    {2, {0, 0, 0}, "thermal"},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, "bomb_main"},
    {0, {0, 0, 0}, "bomb_off"},
    {0, {0, 0, 0}, "bomb_red_off"},
    {0, {0, 0, 0}, "bomb_red_on"},
    {3, {0, 0, 0}, "IconObject_RGoon"},
    {3, {0, 0, 0}, "IconObject_JGoon"},
    {3, {0, 0, 0}, "IconObject_PGoon"},
    {3, {0, 0, 0}, "twoface_coin"},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, "BatGrapple"},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, 0},
    {0, {0, 0, 0}, "joker_base"},
    {0, {0, 0, 0}, "joker_ant_1"},
    {0, {0, 0, 0}, "joker_ant_2"},
    {0, {0, 0, 0}, "Joker_Spin"},
    {0, {0, 0, 0}, "Joker_lightOff"},
    {0, {0, 0, 0}, "Joker_lightOn"},
    {3, {0, 0, 0}, "skeleton_base"},
    {1, {0, 0, 0}, "Mind_Control"},
    {1, {0, 0, 0}, "Question_Mark"},
    {255, {0, 0, 0}, 0},
};
// GLOBAL: LEGOBATMAN 0x0093a4a4
f32 g_unk0093a4a4 = 30.0f;
// GLOBAL: LEGOBATMAN 0x0093a4a8
f32 g_unk0093a4a8 = 0.1f;
// GLOBAL: LEGOBATMAN 0x0093a4ac
i32 g_unk0093a4ac = 5;
// GLOBAL: LEGOBATMAN 0x0093a4b0
f32 g_unk0093a4b0 = 0.5f;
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
struct Unk0040c390Obj;
struct AREADATA_s;
struct CableWorldInner;
struct Unk433910Data {
  char pad0[0x228];
  i8 set_bit;   // 0x228
  i8 clear_bit; // 0x229
};
struct Unk433910Obj {
  char pad0[0x24];
  Unk433910Data *data;
};
u32 Unk_00433910(void *context, Unk433910Obj *obj, u32 flags);
struct Unk433b50Obj {
  char pad0[0x16c];
  u16 flags;
  char pad16e[0x180 - 0x16e];
  NUVEC position;
  char pad18c[0x1bc - 0x18c];
  f32 f1bc;
};
void FUN_00433970(Unk433b50Obj *obj, NUVEC *position);
void FUN_00433b50(Unk433b50Obj *obj, NUVEC *position);
struct LEVELDATA_s;
struct Unk433910Obj;
struct Unk433b50Obj;
u32 Unk_00433910(void *context, Unk433910Obj *obj, u32 flags);
void FUN_00433970(Unk433b50Obj *obj, NUVEC *position);
void FUN_00433b50(Unk433b50Obj *obj, NUVEC *position);
// GLOBAL: LEGOBATMAN 0x009c59d0
u8 *g_unk009c59d0 = 0;
// GLOBAL: LEGOBATMAN 0x009c59d4
ADAPTIVEDIFFICULTY adaptivedifficulty = {0};
// GLOBAL: LEGOBATMAN 0x009c59e0
char *g_unk009c59e0 = 0;
// GLOBAL: LEGOBATMAN 0x009c59e4
nuvec_s g_unk009c59e4 = {0};
// GLOBAL: LEGOBATMAN 0x009c59f0
Save4_00434120 TempOptions = {0};
// GLOBAL: LEGOBATMAN 0x009c5a00
i32 g_unk009c5a00 = 0;
// GLOBAL: LEGOBATMAN 0x009c5a04
i32 g_unk009c5a04 = 0;
// GLOBAL: LEGOBATMAN 0x009c5a08
i32 LSW1 = 0;
// GLOBAL: LEGOBATMAN 0x009c5a0c
i32 g_unk009c5a0c = 0;
// GLOBAL: LEGOBATMAN 0x009c5a10
i32 NewMode = 0;
// GLOBAL: LEGOBATMAN 0x009c5a14
f32 g_unk009c5a14 = 0.0f;
// GLOBAL: LEGOBATMAN 0x009c5a18
i16 *g_unk009c5a18[1] = {0};
// GLOBAL: LEGOBATMAN 0x009c5a1c
PointInfo00434630 g_unk009c5a1c = {0};
// GLOBAL: LEGOBATMAN 0x009c5a54
i32 g_unk009c5a54 = 0;
// GLOBAL: LEGOBATMAN 0x009c5a58
i32 g_unk009c5a58 = 0;
// GLOBAL: LEGOBATMAN 0x009c5a5c
i32 g_unk009c5a5c = 0;
// GLOBAL: LEGOBATMAN 0x009c5a60
i32 g_unk009c5a60 = 0;
// GLOBAL: LEGOBATMAN 0x009c5a64
i32 g_unk009c5a64 = 0;
struct RIPPLE_SET;
// GLOBAL: LEGOBATMAN 0x009c5b24
RIPPLE_SET *g_unk009c5b24 = 0;
// GLOBAL: LEGOBATMAN 0x009c5b30
f32 g_unk009c5b30 = 0.0f;
// GLOBAL: LEGOBATMAN 0x009c5b34
f32 g_unk009c5b34 = 0.0f;

// FUNCTION: LEGOBATMAN 0x00431950
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00431a10
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00431a30
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct Get4_00431a60 {
  int pad0;
  int v;
  int Get();
};

// FUNCTION: LEGOBATMAN 0x00431a60
int Get4_00431a60::Get() { return v; }

struct EpisodeCheckGame {
  char pad0[0x7bd4];
  u16 v;
  u8 gold_bricks; // 0x7bd6
  char pad1[0x7be1 - 0x7bd7];
  u8 flag;
};
struct GAMESAVE_s;
// GLOBAL: LEGOBATMAN 0x009c59cc
extern GAMESAVE_s *Game_;

struct APIDEBRISSYS_s;
struct SOCKPOSITION_s;
i32 Cheat_IsOn(CHEAT_s *cheat);
extern i32 GAMEDEMO;
struct Unk431ac0Ctr {
  i32 i;
  f32 f;
  f32 g;
};

struct Cust006130b0Obj;
// GLOBAL: LEGOBATMAN 0x00acad30
extern "C" Cust006130b0Obj g_obj00acad30;

// FUNCTION: LEGOBATMAN 0x00431a70
u8 *Unk_00431a70(void) { return ((u8 *)&g_obj00acad30); }

extern "C" void *memset(void *dst, int c, unsigned int n);

// FUNCTION: LEGOBATMAN 0x00431a80
void AdaptiveDifficultyReset(void) {
  memset(&adaptivedifficulty, 0, sizeof(adaptivedifficulty));
  adaptivedifficulty.level = 0;
  adaptivedifficulty.accumulator = 0.5f;
  adaptivedifficulty.time_elapsed = 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00431ac0
f32 FUN_00431ac0(Unk431ac0Ctr *c, f32 delta) {
  if (c) {
    if (Cheat_IsOn(&g_unk00936f10[CHEAT_ADAPTIVEDIFFICULTY]) &&
        BonusArea == 0 && GAMEDEMO == 0) {
      f32 v = delta + c->f;
      c->f = v;
      if (v >= 1.0f) {
        if (c->i < 4) {
          c->i++;
          c->f = 0.5f;
          c->g = 0.0f;
        }
      } else if (v <= 0.0f) {
        if (c->i > -4) {
          c->i--;
          c->f = 0.5f;
          c->g = 0.0f;
        }
      }
    }
    return c->f;
  }
  return 0.0f;
}
extern f32 FRAMETIME;

// FUNCTION: LEGOBATMAN 0x00431b90
f32 FUN_00431b90(Unk431ac0Ctr *c) {
  if (c != 0) {
    if (Cheat_IsOn(&g_unk00936f10[CHEAT_ADAPTIVEDIFFICULTY]) &&
        BonusArea == 0 && GAMEDEMO == 0) {
      i32 inc;
      if (c->f < 1.0f && c->f > 1.0f - g_unk0093a4a8) {
        inc = 1;
      } else {
        inc = 0;
        if (!(c->f > 0.0f && c->f < g_unk0093a4a8 + 0.0)) {
          return c->f;
        }
      }
      c->g += FRAMETIME;
      if (c->g >= g_unk0093a4a4) {
        c->f = 0.5f;
        if (inc) {
          c->i += 1;
        } else {
          c->i += -1;
        }
        c->g = 0.0f;
      }
    }
    return c->f;
  }
  return 1.0f;
}

// FUNCTION: LEGOBATMAN 0x00431cb0
void *FUN_00431cb0(char **p) {
  char *a = (char *)(((u32)*p + 0xf) & ~0xf);
  *p = a + 0x7e18;
  return a;
}

// FUNCTION: LEGOBATMAN 0x00431cd0
void Unk_00431cd0(char **p) {
  char *a = (char *)(((u32)*p + 0xf) & ~0xf);
  *p = a + 0x7e18;
  (*(EpisodeCheckGame **)&Game_) = (EpisodeCheckGame *)a;
  a = (char *)(((u32)*p + 0xf) & ~0xf);
  *p = a + 0x7e18;
  (*(u8 **)&g_unk009c59e0) = (u8 *)a;
  g_unk009c59d0 = (u8 *)(*(EpisodeCheckGame **)&Game_) + 0x7be8;
}

struct Unk431d20Options {
  u8 rumble_player1;
  u8 rumble_player2;
  u8 dolby_surround : 1;
  u8 flag2_1 : 1;
  u8 flag2_rest : 6;
  u8 pad3;
  u8 sound_volume;
  u8 music_volume;
  u8 master_volume;
  u8 music_enabled;
  u8 option_0008;
  u8 option_0009;
  u8 pada[2];
  u8 widescreen;
  u8 brightness;
};

i32 NuVideoGetAspect(void);

// FUNCTION: LEGOBATMAN 0x00431d20
static void InitOptionsSaveDefaults_00431d20(Unk431d20Options *options) {
  i32 aspect = NuVideoGetAspect();

  options->rumble_player1 = 0;
  options->rumble_player2 = 0;
  options->dolby_surround = 0;
  options->flag2_1 = 0;
  options->music_volume = 10;
  options->sound_volume = 10;
  options->option_0008 = 0;
  options->option_0009 = 0;
  options->master_volume = 10;
  options->music_enabled = 1;
  if (aspect == 0 || aspect == 3) {
    options->widescreen = 0;
  } else {
    options->widescreen = 1;
  }
  options->brightness = 10;
}

// Keeps InitOptionsSaveDefaults_00431d20 alive and static until its caller is
// in this file.
void Unk_InlineUser_00431d20(Unk431d20Options *a, Unk431d20Options *b) {
  InitOptionsSaveDefaults_00431d20(a);
  InitOptionsSaveDefaults_00431d20(b);
}

// FUNCTION: LEGOBATMAN 0x00431d70
i32 GetGameU16_00431d70() { return (*(EpisodeCheckGame **)&Game_)->v; }

struct AnimSfxObj {
  char pad0[0x50];
  void *model;
  char pad1[0x80 - 0x54];
  char position[0x9d0 - 0x80];
  i16 anim;
};
struct CHARACTERMODEL_s;
u32 AnimFlags(CHARACTERMODEL_s *model, i32 animation);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

struct Unk432380Obj {
  char pad0[0x24c];
  u8 b24c;
};
// GLOBAL: LEGOBATMAN 0x00941770
extern i16 g_unk00941770[4][8];
i32 Cheat_IsOn(CHEAT_s *cheat);
i32 FUN_00426f80(struct Unk426f80Obj *obj);

extern i32 g_unk00a96070;
extern f32 FRAMETIME, g_unk00a95fe4;
// GLOBAL: LEGOBATMAN 0x00a958a0
extern VARIPTR permbuffer_base; // permanent buffer cursor
extern f32 DEFAULTFPS;
// GLOBAL: LEGOBATMAN 0x00a9601c
extern f32 g_unk00a9601c;
struct OPTIONSSAVE_s;
// GLOBAL: LEGOBATMAN 0x00ab0578
extern OPTIONSSAVE_s *Game_OptionsSave;
struct SC_LEVELSAVE;
extern SC_LEVELSAVE *g_unk00aca8fc;
struct AREASAVE_s;
extern AREASAVE_s *Game_AreaSave;
// GLOBAL: LEGOBATMAN 0x00ad11c8
extern struct EPISODESAVE_s *EpisodeSave;
extern u8 *Game_CharacterSave;
struct STATUSCOLLECT_s;
// GLOBAL: LEGOBATMAN 0x00ab08ac
extern STATUSCOLLECT_s *Game_CompletionSave;
// GLOBAL: LEGOBATMAN 0x00acd7fc
extern u8 *g_unk00acd7fc;
// GLOBAL: LEGOBATMAN 0x00ab08b0
extern u8 *g_unk00ab08b0;
// GLOBAL: LEGOBATMAN 0x00ab3994
extern u8 *g_unk00ab3994;
// GLOBAL: LEGOBATMAN 0x00ad0c10
extern u32 *g_unk00ad0c10;
extern u32 *g_unk00abe2c0;
// GLOBAL: LEGOBATMAN 0x00ad115c
extern u8 *g_unk00ad115c;
struct Rec6;
// GLOBAL: LEGOBATMAN 0x00ab09b0
extern Rec6 *g_unk00ab09b0;
// GLOBAL: LEGOBATMAN 0x00ad1160
extern u8 *g_unk00ad1160;
// GLOBAL: LEGOBATMAN 0x00ad1164
extern u8 *g_unk00ad1164;
// GLOBAL: LEGOBATMAN 0x00ab0934
extern i32 g_unk00ab0934;
extern TIMER g_unk00a95ff0;
// GLOBAL: LEGOBATMAN 0x00a96050
extern TIMER g_unk00a96050;
extern i32 Text_Language;
// GLOBAL: LEGOBATMAN 0x00a95884
extern void (*Text_GameSetLanguageFn)(i32 language);
// GLOBAL: LEGOBATMAN 0x00a95820
extern void *g_unk00a95820;
extern i16 g_unk009cd6f8;
struct WORLDINFO_s {
  u8 pad0[0x53c8];
};
extern WORLDINFO_s WorldInfo[2];
// GLOBAL: LEGOBATMAN 0x00ad05d8
extern char ZeroRTL[];
// GLOBAL: LEGOBATMAN 0x00961b30
extern i32 g_unk00961b30;
extern u8 g_unk00941058[];
extern u8 g_unk009cae40[];

extern "C" void SaveSystemInitialiseEx(i32 slots, i32 (*make_save_hash)(void),
                                       void *save, i32 save_size, i32 arg5,
                                       i32 arg6);
extern "C" void *memset(void *dst, int c, unsigned int n);
void Unk_004dbe60(void);
void ResetSeeds(void);
struct TIMER_s;
void ResetTimer(TIMER_s *timer, f32 reset_time);
void SetAnimBlendMode(i32 mode);
void SetAPIObjPlaySfxByIdFn(void (*play_sfx)(i32, nuvec_s *));
void PlaySfxById(i32 sfx_id, nuvec_s *position);
void SetUnk009a6ea4(i32 v);
i32 NuVideoGetAspect(void);
struct OPTIONSSAVE_s;
f32 SetSfxVolumeFromOptions0059f430(OPTIONSSAVE_s *options);
f32 SetMusicVolumeFromOptions0059f3c0(OPTIONSSAVE_s *options);
void Text_SetLanguage_Game(i32 language);
i32 NuLanguageGet(void);
void Text_SetLanguage(i32 language, i32 unused);
void SetGizActionDefsDefault(void);
i32 FUN_005c9620(WORLDINFO_s *world, i32 index);
void UnlockCheat(i32 cheat);
void InitPartTable(char **names);
void GameAudio_Reset();
unsigned char NuAnimSetUseQuatsFlag(unsigned char enabled);
void MenuSetColours(u8 normal_r, u8 normal_g, u8 normal_b, u8 entry_r,
                    u8 entry_g, u8 entry_b, u8 a6, u8 a7, u8 a8, u8 a9, u8 a10,
                    u8 a11, u8 a12, u8 a13, u8 a14, u8 a15, u8 a16, u8 a17);

#define SAVE_AT(off) ((u8 *)(*(EpisodeCheckGame **)&Game_) + (off))

// FUNCTION: LEGOBATMAN 0x00431d80
void InitGameBeforeConfig(void) {
  if (g_unk00a96070 != 0) {
    NuStrCpy(g_unk009cabdc, "BESLES-55135");
    g_unk00a95fe4 = 0.02f;
  } else {
    NuStrCpy(g_unk009cabdc, "BASLUS-21785");
    g_unk00a95fe4 = 1.0f / 60.0f;
  }
  FRAMETIME = g_unk00a95fe4;
  DEFAULTFPS = 1.0f / g_unk00a95fe4;
  g_unk00a95fe4 = 1.0f / 60.0f;
  g_unk00a9601c = 0.1f;
  (*(u32 *)&permbuffer_base) = ((*(u32 *)&permbuffer_base) + 15) & ~15;
  (*(EpisodeCheckGame **)&Game_) =
      (EpisodeCheckGame *)(*(u32 *)&permbuffer_base);
  (*(u32 *)&permbuffer_base) += 0x7e18;
  (*(u32 *)&permbuffer_base) = ((*(u32 *)&permbuffer_base) + 15) & ~15;
  u8 *second = (u8 *)(*(u32 *)&permbuffer_base);
  (*(u32 *)&permbuffer_base) += 0x7e18;
  (*(u8 **)&g_unk009c59e0) = second;
  g_unk009c59d0 = SAVE_AT(0x7be8);
  SaveSystemInitialiseEx(6, GetGameU16_00431d70, (*(EpisodeCheckGame **)&Game_),
                         0x7e18, 1, (i32)Unk_004dbe60);
  (*(u8 **)&Game_OptionsSave) = SAVE_AT(4);
  (*(u8 **)&g_unk00aca8fc) = SAVE_AT(0x14);
  Game_AreaSave = (AREASAVE_s *)(SAVE_AT(0x77d8));
  (*(u8 **)&EpisodeSave) = SAVE_AT(0x7b38);
  Game_CharacterSave = SAVE_AT(0x7cc4);
  (*(u8 **)&Game_CompletionSave) = SAVE_AT(0x7bd4);
  g_unk00acd7fc = SAVE_AT(0x7c60);
  g_unk00ab08b0 = SAVE_AT(0x7bd0);
  g_unk00ab3994 = SAVE_AT(0x7e0c);
  (*(u8 **)&g_unk00ad0c10) = SAVE_AT(0x7bb4);
  (*(u8 **)&g_unk00abe2c0) = SAVE_AT(0x7bb8);
  g_unk00ad115c = SAVE_AT(0x7bda);
  (*(u8 **)&g_unk00ab09b0) = SAVE_AT(0x7e10);
  g_unk00ad1160 = SAVE_AT(0x7be0);
  g_unk00ab0934 = 1;
  g_unk00ad1164 = SAVE_AT(0x7bdc);
  ResetSeeds();
  ResetTimer(&g_unk00a95ff0, 0.0f);
  ResetTimer(&g_unk00a96050, 0.0f);
  SetAnimBlendMode(2);
  SetAPIObjPlaySfxByIdFn(PlaySfxById);
  SetUnk009a6ea4(0);
  u8 *options = SAVE_AT(4);
  i32 aspect = NuVideoGetAspect();
  options[2] &= 0xfc;
  options[0] = 0;
  options[1] = 0;
  options[5] = 10;
  options[4] = 10;
  options[8] = 0;
  options[9] = 0;
  options[6] = 10;
  options[7] = 1;
  if (aspect != 0 && aspect != 3) {
    options[0xc] = 1;
  } else {
    options[0xc] = 0;
  }
  options[0xd] = 10;
  SetSfxVolumeFromOptions0059f430((OPTIONSSAVE_s *)SAVE_AT(4));
  SetMusicVolumeFromOptions0059f3c0((OPTIONSSAVE_s *)SAVE_AT(4));
  i32 language = Text_Language;
  Text_GameSetLanguageFn = Text_SetLanguage_Game;
  if (language != 0 && language != 1 && g_unk00a96070 != 0) {
    Text_SetLanguage(NuLanguageGet(), 0);
  }
  g_unk00a95820 = &g_unk009cd6f8;
  SetGizActionDefsDefault();
  FUN_005c9620(WorldInfo, -1);
  FUN_005c9620(&WorldInfo[1], -1);
  UnlockCheat(0x35);
  memset(&ZeroRTL, 0, 0x2ec);
  memset(GameCam, 0, 0x240);
  InitPartTable(g_unk0093ab10);
  GameAudio_Reset();
  if (g_unk009c5a00 != 0 || g_unk00936e34 != 0) {
    NuAnimSetUseQuatsFlag(1);
    g_unk00961b30 = 0;
  }
  MenuSetColours(0, 0xff, 0, 0xff, 0xbf, 0, 0, 0x7f, 0xff, 0xff, 0, 0x1f, 0xff,
                 0xff, 0xff, 0xaf, 0xaf, 0xaf);
  g_unk00941058[0] = 0;
  g_unk00941058[1] = 0xff;
  g_unk00941058[2] = 0xff;
  g_unk009cae40[0] = 0;
  g_unk00941058[3] = 0;
  g_unk00941058[4] = 0x80;
  g_unk00941058[5] = 0xff;
  g_unk009cae40[1] = 0;
  g_unk00941058[6] = 0;
  g_unk00941058[7] = 0x50;
  g_unk009cae40[2] = 0;
}

// GLOBAL: LEGOBATMAN 0x009cb090
extern f32 g_unk009cb090;
f32 FUN_004b9f70(void);

// FUNCTION: LEGOBATMAN 0x004321c0
void Unk_004321c0(void) { g_unk009cb090 = FUN_004b9f70(); }

struct Unk4321d0Obj {
  char pad0[0x94];
  u32 flags94;
  char pad98[0xc5 - 0x98];
  u8 type;
};

// FUNCTION: LEGOBATMAN 0x004321d0
void Unk_004321d0(Unk4321d0Obj *obj, i32 n) {
  if (n < 0x14 && obj->type == 7) {
    obj->flags94 |= 4;
  }
}

struct Unk432200Data {
  char pad0[0x14];
  u32 flags14;
};
struct Unk432200Obj {
  char pad0[0x1144];
  Unk432200Data *data1144;
};

// FUNCTION: LEGOBATMAN 0x00432200
i32 Unk_00432200(Unk432200Obj *obj) {
  if (obj->data1144 != 0 && (obj->data1144->flags14 & 0x40) != 0) {
    return 1;
  }
  return 0;
}

struct Unk432230Data {
  char pad0[0x13c];
  u32 flags;
};
struct Unk432230Char {
  char pad0[0x24];
  Unk432230Data *data;
};
struct Unk432230Obj {
  char pad0[0x54];
  Unk432230Char *chr;
};

// FUNCTION: LEGOBATMAN 0x00432230
i32 Unk_00432230(Unk432230Obj *obj, Unk4321d0Obj *other) {
  if (g_unk009c5a00 != 0) {
    return 3;
  }
  if (other->flags94 & 4) {
    return (obj->chr->data->flags & 0x800000) ? 3 : 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00432280
i32 Unk_00432280(void) { return 0; }

struct Unk432290Data {
  char pad0[0x13c];
  u32 flags;
};
struct Unk432290Char {
  char pad0[0x24];
  Unk432290Data *data;
};
struct Unk432290Obj {
  char pad0[0x54];
  Unk432290Char *chr;
};

// FUNCTION: LEGOBATMAN 0x00432290
u32 FUN_00432290(Unk432290Obj *obj) {
  if (g_unk009c5a00 != 0) {
    return 1;
  }
  if (g_unk009c5a04 != 0) {
    return 1;
  }
  return (obj->chr->data->flags & 0x800000) != 0;
}

struct Unk4322d0Data {
  char pad0[0x144];
  u32 flags144;
};
struct Unk4322d0Char {
  char pad0[0x24];
  Unk4322d0Data *data;
};
struct Unk4322d0Ride {
  char pad0[0x14];
  u8 flags14;
};
struct Unk4322d0Obj {
  char pad0[0x54];
  Unk4322d0Char *chr;
  char pad58[0x1144 - 0x58];
  Unk4322d0Ride *p1144;
};

// FUNCTION: LEGOBATMAN 0x004322d0
i32 Unk_004322d0(Unk4322d0Obj *obj) {
  if (obj->p1144 != 0 && (obj->p1144->flags14 & 2)) {
    return 1;
  }
  return (obj->chr->data->flags144 >> 18) & 1;
}

struct EXTRAACTIONDATA_s;
extern EXTRAACTIONDATA_s g_unk00942cb8[];

// FUNCTION: LEGOBATMAN 0x00432310
i32 FUN_00432310(i32 a, char **name) {
  if (name != 0) {
    *name = (char *)g_unk00942cb8;
  }
  return 0;
}

struct Unk40f840Obj;
i32 Unk_0040f840(Unk40f840Obj *obj);

// FUNCTION: LEGOBATMAN 0x00432330
i32 FUN_00432330(Unk432290Obj *obj) {
  if (g_unk00936e34 != 0) {
    return 1;
  }
  if ((obj->chr->data->flags & 0x20000000) != 0 &&
      Unk_0040f840((Unk40f840Obj *)obj)) {
    return 0;
  }
  return 2;
}

// FUNCTION: LEGOBATMAN 0x00432380
i32 Unk_GetDefaultSfx(Unk432380Obj *obj, i32 sfx) {
  if (obj->b24c != 0xff) {
    if (Cheat_IsOn(&g_unk00936f10[CHEAT_DARKSIDE]))
      return g_unk00941770[0][2];
    if (obj->b24c != 0xff && FUN_00426f80((struct Unk426f80Obj *)obj))
      return g_unk00941770[3][2];
  }
  if (sfx == -1)
    return g_unk00941770[1][2];
  return sfx;
}

// FUNCTION: LEGOBATMAN 0x004323f0
i32 Unk_004323f0(Unk432200Obj *obj) {
  if (obj->data1144 != 0 && (obj->data1144->flags14 & 0x100) != 0) {
    return 1;
  }
  return 0;
}

struct GameObject_s;
void ReleaseTakeOver(GameObject_s *obj, i32 a);
struct Unk4bf8c0Obj;
void ReleaseEat(GameObject_s *o);
void TightRope_Release(GameObject_s *obj);
void Obj00490af0ClearFlag(GameObject_s *obj);
void Unk_ResetGlowState(GameObject_s *obj);
void ReleaseTakeOverIfFlagged(GameObject_s *obj);
void FUN_004c6fa0(GameObject_s *obj, i32 arg);

// FUNCTION: LEGOBATMAN 0x00432420
void GameObject_Release_00432420(GameObject_s *obj, i32 flag) {
  FUN_004c6fa0(obj, 0);
  ReleaseEat((GameObject_s *)obj);
  TightRope_Release(obj);
  Obj00490af0ClearFlag(obj);
  Unk_ResetGlowState(obj);
  if (flag != 0) {
    ReleaseTakeOverIfFlagged(obj);
    ReleaseTakeOver(obj, 1);
  }
}

struct AISYS_s;
struct AISCRIPT;
struct Unk432480Char {
  char pad0[4];
  u32 flags4;
  char pad8[4];
  char *scriptName;
};
struct Unk432480Obj {
  char pad0[0x54];
  Unk432480Char *chr;
  char pad58[0x1fc - 0x58];
  u32 f1fc;
  char pad200[0x24c - 0x200];
  u8 b24c;
  char pad24d[0x290 - 0x24d];
  u32 f290;
  char pad294[0x2f4 - 0x294];
  u32 f2f4;
  char pad2f8[0x1418 - 0x2f8];
  u32 f1418;
};
struct Unk432480World {
  char pad0[0x12c];
  char *level;
  void *area;
  char pad134[0x2bf8 - 0x134];
  AISYS_s *aiSys;
};

extern "C" int sprintf(char *buf, const char *fmt, ...);
struct AISCRIPT_s;
AISCRIPT_s *AIScriptFind(AISYS_s *sys, char *name, i32 can_use_default, i32 a,
                         i32 b);
struct MISSIONDATA_s;
struct MISSIONSYS_s;
MISSIONDATA_s *Mission_Active(MISSIONSYS_s *ms);
void AIScriptProcessorInit(AISYS_s *, struct AIPACKET_s *,
                           struct AISCRIPTPROCESS_s *, struct AICREATURE_s *,
                           char *, char *, i32, AISCRIPT_s *,
                           struct AISTATE_s *);

// GLOBAL: LEGOBATMAN 0x00960894
extern WORLDINFO_s *WORLD;
// GLOBAL: LEGOBATMAN 0x00ab0894
extern i32 FreePlay;

// FUNCTION: LEGOBATMAN 0x00432480
void InitPartyCharacterScript(Unk432480Obj *obj, i32 flag) {
  char buf[32];
  u32 f;
  obj->f1418 &= 0xffff7fff;
  if (obj->b24c == 0xff)
    return;
  if (flag != 0 && (obj->f1fc & 0x80) != 0 &&
      AIScriptFind(((Unk432480World *)WORLD)->aiSys, "PlayerControl", 0, 1,
                   0) != 0) {
    sprintf(buf, "PlayerControl");
    obj->f1418 |= 0x8000;
    goto init;
  }
  if (FreePlay != 0) {
    if (AIScriptFind(((Unk432480World *)WORLD)->aiSys, "Freeplay", 0, 1, 0) !=
        0) {
      sprintf(buf, "Freeplay");
    } else {
      if (AIScriptFind(((Unk432480World *)WORLD)->aiSys, "party", 0, 1, 0) != 0)
        sprintf(buf, "party");
      else
        sprintf(buf, "GeneralParty");
    }
  } else if (Mission_Active(0) != 0) {
    if (AIScriptFind(((Unk432480World *)WORLD)->aiSys, "Mission", 0, 1, 0) !=
        0) {
      sprintf(buf, "Mission");
    } else {
      if (AIScriptFind(((Unk432480World *)WORLD)->aiSys, "party", 0, 1, 0) != 0)
        sprintf(buf, "party");
      else
        sprintf(buf, "GeneralParty");
    }
  } else {
    if (AIScriptFind(((Unk432480World *)WORLD)->aiSys, obj->chr->scriptName, 0,
                     1, 0) != 0) {
      sprintf(buf, obj->chr->scriptName);
    } else {
      f = obj->chr->flags4;
      if ((f & 8) != 0)
        sprintf(buf, "Jedi");
      else if ((f & 0x80) != 0)
        sprintf(buf, "Blaster");
      else
        sprintf(buf, "NoWeapon");
      if (AIScriptFind(((Unk432480World *)WORLD)->aiSys, buf, 0, 1, 0) == 0) {
        if (AIScriptFind(((Unk432480World *)WORLD)->aiSys, "party", 0, 1, 0) !=
            0)
          sprintf(buf, "party");
        else
          sprintf(buf, "GeneralParty");
      }
    }
  }
init:
  obj->f290 = 0;
  obj->f2f4 = 0;
  if (obj->f1fc & 0x1000)
    ((void (*)(AISYS_s *, void *, void *, void *, char *, void *, i32, void *,
               void *))AIScriptProcessorInit)(((Unk432480World *)WORLD)->aiSys,
                                              &obj->f290, &obj->f290, 0, buf, 0,
                                              1, 0, 0);
  else
    ((void (*)(AISYS_s *, void *, void *, void *, char *, void *, i32, void *,
               void *))AIScriptProcessorInit)(((Unk432480World *)WORLD)->aiSys,
                                              &obj->f290, &obj->f290, 0, buf,
                                              (void *)"InActive", 1, 0, 0);
}

// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 VehicleArea;
extern i32 g_unk00aca57c;
extern f32 g_unk009652c8;
// GLOBAL: LEGOBATMAN 0x00ab0848
extern f32 DrawBuildUpTime;
extern f32 AreaPickupScale;
extern WORLDINFO_s *WORLD;
i32 FUN_006338d0(struct PickV *o);
i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);

struct Unk00432860Obj {
  char pad0[0x7c];
  f32 pos[3];
  char pad88[0x94 - 0x88];
  f32 f94;
  f32 f98;
  f32 f9c;
  char pada0[0xdc - 0xa0];
  u32 cdc;
  char pade0[0xfd - 0xe0];
  u8 bfd;
  char padfe[0x102 - 0xfe];
  u8 b102;
};

struct ATTRACTO_s {
  char pad0[0x5c];
  u16 angle;
};
struct GameObject_s;
struct nuvec_s;
ATTRACTO_s *Attracto_FindNearest(WORLDINFO_s *world, nuvec_s *position,
                                 GameObject_s *object, f32 *distance);
void Attracto_GetPos_Top(ATTRACTO_s *attracto, nuvec_s *position);
struct Unk432eb0World {
  char pad0[0x12c];
  void *level;
};
WORLDINFO_s *WorldInfo_CurrentlyActive(void);

// FUNCTION: LEGOBATMAN 0x00432780
void FUN_00432780(Unk432480Obj *obj) { InitPartyCharacterScript(obj, 1); }

// FUNCTION: LEGOBATMAN 0x004327a0
i32 GizBuildit_AutoBuildPos_Game(void *context, nuvec_s *position,
                                 nuvec_s *result, u16 *angle) {
  WORLDINFO_s *world = (WORLDINFO_s *)context;
  ATTRACTO_s *attracto;
  if (world == 0) {
    world = (WORLDINFO_s *)WorldInfo_CurrentlyActive();
  }
  attracto = Attracto_FindNearest(world, position, 0, 0);
  if (attracto != 0) {
    Attracto_GetPos_Top(attracto, result);
    if (angle != 0) {
      *angle = attracto->angle;
    }
    return 1;
  }
  return 0;
}

struct Unk40c550Obj {
  char pad0[0x72];
  u8 f72;
  char pad73[0x76 - 0x73];
  u8 f76;
};
void FUN_0040c550(Unk40c550Obj *obj);

// FUNCTION: LEGOBATMAN 0x00432810
i32 Unk_00432810(void *context, Unk40c550Obj *obj, i32 a) {
  if ((obj->f76 & 0x40) != 0 && obj->f72 != 0) {
    ((void (*)(Unk40c550Obj *, i32))FUN_0040c550)(obj, a);
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00432840
i32 Unk_00432840(char *obj) { return *(i16 *)(obj + 0x1634); }

// FUNCTION: LEGOBATMAN 0x00432850
i32 Unk_00432850(char *obj) { return *(i16 *)(obj + 0x1636); }

// FUNCTION: LEGOBATMAN 0x00432860
void FUN_00432860(Unk00432860Obj *obj) {
  if (obj->cdc > 0) {
    i32 area = VehicleArea;
    if (area != 0) {
      if (FUN_006338d0((struct PickV *)(((char *)WORLD))) == 0) {
        DrawBuildUpTime = g_unk009652c8 + 1.0;
        return;
      }
      area = VehicleArea;
    }
    if (obj->b102 != 1) {
      if (area == 0)
        return;
    } else if (area == 0) {
      AddGameDebris((APIDEBRISSYS_s *)(*(void **)(((char *)WORLD) + 0x138)),
                    0x16, (nuvec_s *)obj->pos);
      if (VehicleArea == 0 && g_unk00aca57c == 0)
        return;
    }
    obj->f94 += (qrand() * (1.0f / 65535.0f) * 0.2f - 0.1f) * AreaPickupScale;
    obj->f98 += (qrand() * (1.0f / 65535.0f) * 0.2f - 0.1f) * AreaPickupScale;
    obj->f9c += (qrand() * (1.0f / 65535.0f) * 0.2f - 0.1f) * AreaPickupScale;
    obj->bfd = 0;
  }
}

struct Unk432c60Blk {
  u32 w[7];
};
struct Unk434120Item {
  char pad0[0x18];
  u8 b18;
  char pad19[0x48 - 0x19];
  i16 w48;
  i16 w4a;
  char pad4c[0x50 - 0x4c];
};
struct Unk434120List {
  Unk434120Item *items;
  i32 count;
};

struct Unk432c60Obj {
  char pad0[0x3cc];
  u8 b3cc;
  char b3cd;
  char pad3ce[0x3e8 - 0x3ce];
  Unk432c60Blk blk;
  char pad404[0x490 - 0x404];
  u32 c490;
  char pad494[0x1144 - 0x494];
  char *item;
  char pad1148[0x1410 - 0x1148];
  u32 fpad : 25;
  u32 fbit : 1;
  char pad1414[0x1428 - 0x1414];
  u32 c1428;
  char pad142c[0x143c - 0x142c];
  u32 c143c;
  char pad1440[0x15b0 - 0x1440];
  i16 id;
};
char *Unk_FindItemByIds(i32 id);
char *Unk_FindItemByIdReverse(i32 id, i32 useMask);
void InitPlayerAI(GameObject_s *object_);

struct Unk4329d0Big {
  u32 w[0x27];
};
i32 NewPlayerCharacter(char *object, i32 id, i32 old_id, i32 unused);
i32 Unk_FindItemIndex(char *item);

struct SuitRouteList;
// GLOBAL: LEGOBATMAN 0x00965a14
extern SuitRouteList *g_itemTable;
extern u32 g_itemMask;

// FUNCTION: LEGOBATMAN 0x004329d0
i32 FUN_004329d0(Unk432c60Obj *obj, i32 reverse, i32 playSfx) {
  char *old = obj->item;
  if (old != 0) {
    Unk4329d0Big big;
    i32 i = Unk_FindItemIndex(old);
    i32 index = i;
    i32 flag = *((u8 *)obj + 0x9db) == 0x46;
    if (flag) {
      big = *(Unk4329d0Big *)((char *)obj + 0x94c);
    }
    do {
      if (reverse) {
        i--;
      } else {
        i++;
      }
      if (i < 0 || i == 10) {
        return 0;
      }
      Unk434120Item *item = &((Unk434120List *)g_itemTable)->items[i];
      if (item->w48 != obj->id && item->w4a != obj->id) {
        return 0;
      }
      if (i == index) {
        return 0;
      }
    } while (!(g_itemMask & (1 << i)));
    if (i != -1) {
      NewPlayerCharacter((char *)obj, obj->id, -1, 1);
      if (playSfx) {
        if (reverse) {
          GameAudio_PlaySfx(0x34, (nuvec_s *)((char *)obj + 0x80), 0, 0);
        } else {
          GameAudio_PlaySfx(0x35, (nuvec_s *)((char *)obj + 0x80), 0, 0);
        }
      }
      obj->item = (char *)&((Unk434120List *)g_itemTable)->items[i];
      u32 c = obj->c143c;
      u8 a = obj->b3cc;
      u32 bit = obj->fbit;
      char b = obj->b3cd;
      Unk432c60Blk blk = obj->blk;
      u32 d = obj->c1428;
      u32 e = obj->c490;
      InitPlayerAI((GameObject_s *)obj);
      obj->c143c = c;
      obj->fbit = bit;
      obj->b3cc = a;
      obj->b3cd = b;
      obj->blk = blk;
      obj->c1428 = d;
      obj->c490 = e;
      if (flag) {
        *(Unk4329d0Big *)((char *)obj + 0x94c) = big;
      }
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00432c60
void FUN_00432c60(Unk432c60Obj *obj, i32 flag) {
  char *old = obj->item;
  if (old) {
    if (flag) {
      obj->item = Unk_FindItemByIdReverse(obj->id, 1);
      if (obj->item == 0) {
        obj->item = Unk_FindItemByIds(obj->id);
      }
    } else {
      obj->item = Unk_FindItemByIds(obj->id);
    }
  } else {
    obj->item = 0;
  }
  if (old != obj->item) {
    u32 c = obj->c143c;
    u8 a = obj->b3cc;
    u32 bit = obj->fbit;
    char b = obj->b3cd;
    Unk432c60Blk blk = obj->blk;
    u32 d = obj->c1428;
    u32 e = obj->c490;
    InitPlayerAI((GameObject_s *)obj);
    obj->c143c = c;
    obj->fbit = bit;
    obj->b3cc = a;
    obj->b3cd = b;
    obj->blk = blk;
    obj->c1428 = d;
    obj->c490 = e;
  }
}

// FUNCTION: LEGOBATMAN 0x00432df0
void AnimSfxPlay_00432df0(AnimSfxObj *obj, void *position) {
  if (AnimFlags((CHARACTERMODEL_s *)obj->model, obj->anim) & 0x1000000) {
    if (position != 0) {
      GameAudio_PlaySfx(0x70, (nuvec_s *)position, 0, 0);
    } else {
      GameAudio_PlaySfx(0x71, (nuvec_s *)obj->position, 0, 0);
    }
  }
}

struct AREADATA_s;
extern AREADATA_s *g_unk009ca8d8;
extern f32 g_unk0094eaa8;
extern f32 g_nuSoundFadeStart;

// FUNCTION: LEGOBATMAN 0x00432e50
i32 Unk_00432e50(void) {
  if ((i32)((Unk432480World *)WORLD)->area == (i32)g_unk009ca8d8) {
    g_nuSoundFadeStart = 400.0f;
    g_unk0094eaa8 = 500.0f;
    return 1;
  }
  return 0;
}

struct LEVELDATA_s;
// GLOBAL: LEGOBATMAN 0x009ca874
extern void *g_unk009ca874;
// GLOBAL: LEGOBATMAN 0x009ca8a0
extern void *g_unk009ca8a0;
struct LEVELDATA_s;
// GLOBAL: LEGOBATMAN 0x009ca838
extern LEVELDATA_s *g_unk009ca838;
i32 WayneVillainE_DiscoOn(void);
i32 NastySewersA_DiscoOn();
i32 FUN_0050c0f0();
i32 Players_AveragePos(nuvec_s *position, SOCKPOSITION_s *socket_position);

extern "C" void Hub_ResetPanel(void);

// FUNCTION: LEGOBATMAN 0x00432ea0
void FUN_00432ea0(void) { Hub_ResetPanel(); }

// FUNCTION: LEGOBATMAN 0x00432eb0
i32 NearbyPlayerCheck_00432eb0() {
  Unk432eb0World *w = (Unk432eb0World *)WorldInfo_CurrentlyActive();
  struct {
    i32 a[14];
  } sock;
  struct {
    f32 x, y, z;
  } pos;
  if (Players_AveragePos((nuvec_s *)&pos, (SOCKPOSITION_s *)&sock)) {
    if (w->level == BatcaveLevels[0] && pos.z < -20.0f) {
      return 1;
    }
    if (w->level == g_unk009ca874 && FUN_0050c0f0() == 1) {
      return 1;
    }
    if (w->level == g_unk009ca8a0 && WayneVillainE_DiscoOn() == 1) {
      return 1;
    }
    if (w->level == g_unk009ca838 && NastySewersA_DiscoOn() == 1) {
      return 1;
    }
  }
  return 0;
}

struct Unk432f70BuildIt {
  char pad0[0x70];
  u8 anim_object_count;
};

struct HubSpecialView;
// GLOBAL: LEGOBATMAN 0x009c9fc0
extern HubSpecialView *g_unk009c9fc0[12]; // HubBuildIt

i32 Hub_HasAreaKey(i32 key);

// FUNCTION: LEGOBATMAN 0x00432f70
i32 FUN_00432f70(Unk432f70BuildIt *input) {
  if (((Unk432480World *)WORLD)->area != 0 &&
      (((u8 *)((Unk432480World *)WORLD)->area)[0x7c] & 0x40) != 0) {
    if (input == (void *)g_unk009c9fc0[0]) {
      if ((*(EpisodeCheckGame **)&Game_)->gold_bricks <
          2 * input->anim_object_count) {
        return 0;
      }
    } else if ((*(EpisodeCheckGame **)&Game_)->gold_bricks <
                   input->anim_object_count &&
               Hub_HasAreaKey((i32)input) != 0) {
      return 0;
    }
  }
  return 1;
}

// GLOBAL: LEGOBATMAN 0x009cadec
extern f32 g_unk009cadec;
// GLOBAL: LEGOBATMAN 0x00aca8c0
extern LEVELDATA_s *CREDITS_LDATA;
// GLOBAL: LEGOBATMAN 0x00ad1a6c
extern i32 CreditsFlag;
// GLOBAL: LEGOBATMAN 0x00ad1a70
extern f32 CreditsAlpha;
struct Unk432ff0Stage {
  char pad0[0xc];
  i32 type;
  char pad10[0x24 - 0x10];
  f32 step_time;
};

// GLOBAL: LEGOBATMAN 0x009c90ac
extern i32 g_unk009c90ac;
// GLOBAL: LEGOBATMAN 0x009c9184
extern f32 g_unk009c9184;

struct LevelData004afd60;
extern LEVELDATA_s *TITLES_LDATA;
i32 GetMenuID();

// FUNCTION: LEGOBATMAN 0x00432ff0
void FUN_00432ff0(f32 *alpha) {
  if (WORLD != 0) {
    if (((Unk432480World *)WORLD)->level == (char *)TITLES_LDATA) {
      *alpha *= g_unk009cadec;
      return;
    }
    if (((Unk432480World *)WORLD)->level == (char *)CREDITS_LDATA &&
        CreditsFlag == 3) {
      *alpha *= CreditsAlpha;
      return;
    }
    if ((*(u32 *)(((Unk432480World *)WORLD)->level + 0x64) & 0x400) != 0 &&
        g_unk00ad18a8.status_flags != 0 && g_unk00ad18a8.stage->type == 0xc &&
        (g_unk00ad18a8.flag_bits & 0x1000) == 0) {
      if (g_unk00ad18a8.stage->step_time < 0.5f) {
        *alpha = 1.0f - g_unk00ad18a8.stage->step_time * 2.0f;
      } else {
        *alpha = 0.0f;
      }
      return;
    }
  }
  if (GetMenuID() == 0x11 && g_unk009c90ac == 4) {
    if (g_unk009c9184 < 0.5f) {
      *alpha = 1.0f - g_unk009c9184 * 2.0f;
    } else {
      *alpha = 0.0f;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00433110
u8 Unk_00433110(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00433120
void Unk_00433120(void) {}

// FUNCTION: LEGOBATMAN 0x00433130
i32 Unk_00433130(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00433140
int ReturnZero_00433140(i32 unused) { return 0; }

extern i32 Arcade;
extern i32 g_unk009cca68;
extern GameObject_s *drawbosshitpoints;
// GLOBAL: LEGOBATMAN 0x009ca7f0
extern void *g_unk009ca7f0;
// GLOBAL: LEGOBATMAN 0x009ca7f4
extern void *g_unk009ca7f4;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];
i32 Cheat_PowerUpActive(i32 index);
GameObject_s *FindNearestBoss(nuvec_s *position, f32 range,
                              GameObject_s *exclude);

// FUNCTION: LEGOBATMAN 0x00433150
i32 FUN_00433150(void) {
  Unk432eb0World *w = (Unk432eb0World *)WorldInfo_CurrentlyActive();
  if (g_unk009c5a14 > 0.0f) {
    g_unk009c5a14 -= FRAMETIME;
    if (g_unk009c5a14 < 0.0f) {
      g_unk009c5a14 = 0.0f;
    }
  }
  if (Arcade != 0 || g_unk009cca68 != 0 || Cheat_PowerUpActive(-1)) {
    return 1;
  }
  if (w->level != g_unk009ca7f0 && w->level != g_unk009ca7f4) {
    if (FindNearestBoss(&GameCam->position, 1000000000.0f, 0) != 0) {
      return 1;
    }
  } else if (drawbosshitpoints != 0) {
    return 1;
  }
  if (g_unk009c5a14 > 0.0f) {
    return 1;
  }
  for (i32 i = 0; i < 2; i++) {
    i32 *p;
    char *obj = (char *)Player[i];
    if (obj != 0 && (*(u8 *)(obj + 0x1fc) & 0x80)) {
      p = *(i32 **)(obj + 0x374);
      if ((p != 0 && *p != 0) ||
          ((p = *(i32 **)(obj + 0x364)) != 0 && *((u8 *)p + 0x257) == 0 &&
           *(f32 *)(obj + 0x368) < 3.0f && *p != 0)) {
        g_unk009c5a14 = 1.0f;
        return 1;
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004332c0
i32 Unk_004332c0(void) {
  GetMenuID();
  return 0;
}

struct EpisodeCheckEntry {
  char pad0[4];
  u16 id;
};

struct EpisodeCheckObj {
  char pad0[0xc9];
  u8 active;
  char pad1[0x128 - 0xca];
  u16 id;
};

struct EDATA_s;
// GLOBAL: LEGOBATMAN 0x00ad11c0
extern EDATA_s *EDataList;

struct CharDataView {
  char pad0[4];
  u32 flags;
};

struct CharDataBlock {
  char pad0[0x13c];
  u32 f13c;
  u32 out;
  u32 f144;
  u32 f148;
  char pad1[0x150 - 0x14c];
  u8 f150;
  char pad2[0x235 - 0x151];
  i8 f235;
  char pad3;
  i8 f237;
  char pad4[0x240 - 0x238];
};

extern i32 SecurityDoor_FindTypeIX(char *name);
char *Unk_FindItemByIdsMask(i32 id, u32 mask);
struct CHARACTERDATA;
// GLOBAL: LEGOBATMAN 0x00acb81c
extern CHARACTERDATA *CDataList;
struct GAMECHARACTERDATA_s;
// GLOBAL: LEGOBATMAN 0x00acb82c
extern GAMECHARACTERDATA_s *GCDataList;
extern u32 g_unk00acb834;
extern i8 g_unk009ce749;
extern i8 g_unk009ce74a;

// FUNCTION: LEGOBATMAN 0x004332d0
i32 Unk_004332d0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x004332e0
i32 Unk_004332e0(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x004332f0
i32 Unk_004332f0(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x00433300
i32 Unk_00433300(void) { return 0; }

// GLOBAL: LEGOBATMAN 0x009ca8a4
extern char *g_unk009ca8a4;
// GLOBAL: LEGOBATMAN 0x009ca840
extern char *g_unk009ca840;
struct GIZMOBLOWUP_s;
extern GIZMOBLOWUP_s *g_unk009ca23c[9];

struct Unk433310Obj {
  char pad0[0x5c];
  NUVEC pos;
  char pad68[0x1548 - 0x68];
  f32 f1548;
  char pad154c[0x15c3 - 0x154c];
  u8 b15c3;
};

// FUNCTION: LEGOBATMAN 0x00433310
void FUN_00433310(Unk433310Obj *obj) {
  if (((Unk432480World *)WORLD)->level == g_unk009ca8a4) {
    if (obj->pos.x > -56.0 && obj->pos.x < -50.0 && obj->pos.z > -5.4f &&
        obj->pos.z < -4.0f) {
      obj->b15c3 = 3;
      obj->f1548 = -4.128f;
    }
  } else if (((Unk432480World *)WORLD)->level == g_unk009ca840) {
    char *target = (char *)g_unk009ca23c[0];
    if (target != 0) {
      u32 flags = *(u32 *)(target + 0xa0);
      if ((flags & 0x4000) && !(flags & 1) &&
          NuVecDistSqr(&obj->pos, (NUVEC *)(target + 0x58), 0) < 9.0f) {
        obj->f1548 = *(f32 *)((char *)g_unk009ca23c[0] + 0x60);
        obj->b15c3 = 3;
      }
    }
  }
}

extern f32 minikittime;
extern i32 ChallengeMode;
extern f32 g_unk00aca890;

// FUNCTION: LEGOBATMAN 0x00433420
f32 Unk_00433420(void) {
  if ((minikittime > 0.0f && ChallengeMode == 0) || g_unk00aca890 > 0.0f) {
    return 0.0f;
  }
  return 1.0f;
}

// GLOBAL: LEGOBATMAN 0x009ca7f8
extern char *g_unk009ca7f8;
// GLOBAL: LEGOBATMAN 0x009ca81c
extern char *g_unk009ca81c;

// FUNCTION: LEGOBATMAN 0x00433460
i32 Unk_00433460(void *context, f32 *out) {
  if (VehicleArea != 0) {
    char *level = ((Unk432480World *)WORLD)->level;
    if (level != g_unk009ca7f8 && level != g_unk009ca81c) {
      *out = 1.0f;
      return 1;
    }
    *out = 1.0f;
    return 0;
  }
  *out = 1.0f;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004334c0
i32 Unk_004334c0(void) { return 0; }

// GLOBAL: LEGOBATMAN 0x009c9124
extern i32 g_unk009c9124;
// GLOBAL: LEGOBATMAN 0x009c911c
extern i32 g_unk009c911c[2];
// GLOBAL: LEGOBATMAN 0x00aca814
extern i16 HubFreePlayModel[2];
// GLOBAL: LEGOBATMAN 0x00aca818
extern u8 MissionPacket[];

// FUNCTION: LEGOBATMAN 0x004334d0
void FUN_004334d0(i16 *ids) {
  i32 count;
  if (((Unk432480World *)WORLD)->area == 0 ||
      (((u8 *)((Unk432480World *)WORLD)->area)[0x7c] & 0x40) == 0 ||
      GetMenuID() != 0x13 ||
      !(g_unk009c9124 == 0 || g_unk009c9124 == 1 || g_unk009c9124 == 2 ||
        g_unk009c9124 == 3)) {
    return;
  }
  count = 0;
  if (MissionPacket[0] != 0 && g_unk009c911c[0] <= 2) {
    ids[0] = HubFreePlayModel[0];
    count = 1;
  }
  if (MissionPacket[1] != 0 && g_unk009c911c[1] <= 2) {
    ids[count] = HubFreePlayModel[1];
  }
}

// FUNCTION: LEGOBATMAN 0x00433570
i32 Unk_00433570(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00433580
void FUN_00433580(i32 a, void *position) {
  GameAudio_PlaySfx(0x46, (nuvec_s *)position, 0, 0);
}

// FUNCTION: LEGOBATMAN 0x004335a0
char *Unk_004335a0(char *obj) {
  if (*(i16 *)(obj + 0xe6) == 0xb2) {
    return *(char **)((char *)WORLD + 0x2b04) + 0xb30;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004335d0
void Unk_004335d0(void) {}

// FUNCTION: LEGOBATMAN 0x004335e0
void Unk_004335e0(void) {}

struct Unk0040c390Obj;
void Unk0040c390(Unk0040c390Obj *obj, u32 *out);

// FUNCTION: LEGOBATMAN 0x004335f0
static void Unk_004335f0(Unk0040c390Obj *obj, u32 *out) {
  Unk0040c390(obj, out);
}

// FUNCTION: LEGOBATMAN 0x00433600
void CharFlagsUpdate_00433600() {
  CharDataBlock *g = (CharDataBlock *)GCDataList;
  CharDataView *c = (CharDataView *)CDataList;
  i32 noDoor = SecurityDoor_FindTypeIX("NoDoor");
  i32 loveHearts = SecurityDoor_FindTypeIX("LoveHearts");
  i32 i;

  g_unk00acb834 |= 0x3ffff;
  for (i = 0; i < CHARCOUNT; i++, c = (CharDataView *)((char *)c + 0x48), g++) {
    u32 f;
    u32 h;
    if (c->flags & 0x2000) {
      continue;
    }
    if (Unk_FindItemByIdsMask(i, 2))
      g->out |= 1;
    if (Unk_FindItemByIdsMask(i, 4))
      g->out |= 2;
    if (Unk_FindItemByIdsMask(i, 8))
      g->out |= 4;
    if (Unk_FindItemByIdsMask(i, 1))
      g->out |= 8;
    if (Unk_FindItemByIdsMask(i, 0x80))
      g->out |= 0x10;
    if (Unk_FindItemByIdsMask(i, 0x40))
      g->out |= 0x20;
    if (Unk_FindItemByIdsMask(i, 0x20))
      g->out |= 0x40;
    if (Unk_FindItemByIdsMask(i, 0x10))
      g->out |= 0x80;
    f = g->f13c;
    if (f & 0x400000)
      g->out |= 0x100;
    if (f & 0x4000000)
      g->out |= 0x200;
    if (f & 0x800000)
      g->out |= 0x400;
    h = g->f148;
    if (h & 0x4000000)
      g->out |= 0x800;
    if (f & 0x1000000) {
      u8 v = g->f237;
      if (v == g_unk009ce749)
        g->out |= 0x1000;
      if (v == g_unk009ce74a)
        g->out |= 0x2000;
    }
    if (g->f150 & 1)
      g->out |= 0x4000;
    if (h & 0x40000000)
      g->out |= 0x80;
    if (g->f144 & 0x40000)
      g->out |= 1;
    if (g->f235 == noDoor)
      g->out |= 0x20000;
    if (g->f235 == loveHearts)
      g->out |= 0x10000;
    if (i == id_PENGUIN)
      g->out |= 0x8000;
  }
}

// FUNCTION: LEGOBATMAN 0x00433850
i32 Unk_00433850(void) { return -1; }

// FUNCTION: LEGOBATMAN 0x00433860
i32 Unk_00433860(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00433870
i32 Unk_00433870(void) { return (i32)g_unk00937bdc; }

// FUNCTION: LEGOBATMAN 0x00433880
i32 Unk_00433880(void *context, f32 *v) {
  v[2] = v[0] = 0.0f;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004338a0
i32 EpisodeObjMatchesFirst(EpisodeCheckObj *obj) {
  if (g_unk009c5a00 != 0 && (*(EpisodeCheckGame **)&Game_)->flag == 0 &&
      obj->active != 0 && EPISODECOUNT > 0 &&
      obj->id == ((EpisodeCheckEntry *)EDataList)->id) {
    return 1;
  }
  return 0;
}

extern "C" void CollectAllCharacters(i32 only_story);

// FUNCTION: LEGOBATMAN 0x00433900
void Unk_00433900(void) { CollectAllCharacters(0); }

// FUNCTION: LEGOBATMAN 0x00433910
u32 Unk_00433910(void *context, Unk433910Obj *obj, u32 flags) {
  Unk433910Data *data = obj->data;
  i32 bit = data->set_bit;
  u32 set = bit != -1 ? 1 << bit : 0;
  bit = data->clear_bit;
  return (flags & ~(bit != -1 ? 1 << bit : 0)) | set;
}

extern ADDGAMEMSG AddGameMsg_Default;
struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG_s *message);
extern f32 g_unk00a96078;

// FUNCTION: LEGOBATMAN 0x00433970
void FUN_00433970(Unk433b50Obj *obj, NUVEC *position) {
  if (obj != 0 && !(obj->f1bc <= 0.0f)) {
    NUVEC v = *position;
    v.y += 0.5;
    NUVEC w;
    w.y = v.y;
    if (obj->flags & 0x8000) {
      f32 x = v.x;
      f32 z = v.z;
      w.x = obj->position.x + 0.0f;
      w.z = obj->position.z + 0.0f;
      if (obj->position.y > v.y) {
        w.y = obj->position.y;
      }
      v.x = (w.x + x) * 0.5;
      v.z = (w.z + z) * 0.5;
      v.y = (v.y + (w.y + (f64)0.05f)) * 0.5;
    }
    v.y -= (f64)0.085f;
    ADDGAMEMSG msg = AddGameMsg_Default;
    msg.position = &v;
    msg.b4e = 2;
    msg.red = 0xc8;
    msg.green = 0;
    msg.blue = 0xdc;
    msg.alpha =
        (u8)((g_unk00a96078 * (f64)0.2f + (f64)0.8f) * 128.0f * obj->f1bc);
    msg.b4f = 4;
    msg.text = "?";
    msg.c8 = 0.0f;
    msg.flags = 0x1087;
    msg.scale = 2.0f;
    AddGameMsg(&msg);
  }
}

extern char **TTab;
extern i32 g_unk00acb7f0;
extern i16 g_unk009cd6f8;
void AddVariableShotDebrisEffectTimed1(i32 effect, NUVEC *position, i32 count,
                                       f32 time, i16 z_rotation, i16 y_rotation,
                                       NUMTX *particle_orientation);

// FUNCTION: LEGOBATMAN 0x00433b50
void FUN_00433b50(Unk433b50Obj *obj, NUVEC *position) {
  if (obj != 0 && (obj->flags & 0x100) && !(obj->f1bc <= 0.0f) &&
      position != 0) {
    NUVEC v;
    if (obj->flags & 0x8000) {
      v = obj->position;
    } else {
      v = *position;
      v.y += g_unk0093a4b0;
    }
    AddVariableShotDebrisEffectTimed1(
        *(i32 *)(*(char **)(*(char **)((char *)WORLD + 0x138) + 8) + 0xa3c), &v,
        g_unk0093a4ac, FRAMETIME, 0, 0, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x00433c40
void FUN_00433c40(char *obj) {
  if ((*(u8 *)(obj + 0x1fc) & 0x80) && VehicleArea == 0) {
    char *p54 = *(char **)(obj + 0x54);
    u32 flags = *(u32 *)(*(char **)(p54 + 0x24) + 0x13c);
    if ((flags & 0x4000000) && (*(u8 *)(obj + 0x1310) & 0x20) &&
        *(u8 *)(obj + 0x9db) == 0xff && !(*(u32 *)(p54 + 4) & 0x40002000) &&
        !(flags & 0x101000)) {
      f32 best = -100.0f;
      nuvec_s pos;
      pos.x = *(f32 *)(obj + 0x5c);
      pos.y = *(f32 *)(obj + 0x1524) * *(f32 *)(obj + 0xa8) +
              *(f32 *)(obj + 0x60) + 0.05f;
      pos.z = *(f32 *)(obj + 0x64);
      i32 i = 0;
      f32 *p = (f32 *)(obj + 0xbd0);
      for (; i < 20; i++, p += 16) {
        if (*(u32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x174) &
            (1 << i)) {
          nuvec_s tmp;
          tmp.x = p[-2] - *(f32 *)(obj + 0x5c);
          tmp.z = p[0] - *(f32 *)(obj + 0x64);
          NuVecRotateY(&tmp, &tmp, -(i32) * (u16 *)(obj + 0x246));
          if (tmp.z > best) {
            best = tmp.z;
            pos.x = p[-2];
            pos.z = p[0];
          }
        }
      }
      AddGameDebris((APIDEBRISSYS_s *)(*(void **)(((char *)WORLD) + 0x138)),
                    0x85, &pos);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00433de0
i32 Unk_00433de0(void) { return -1; }

// FUNCTION: LEGOBATMAN 0x00433df0
i32 Unk_00433df0(void) { return 0; }

// GLOBAL: LEGOBATMAN 0x00ab0938
extern i32 g_unk00ab0938;
extern i32 (*g_unk00ace078)(void *obj);
void FUN_00638900(char *obj, i32 alpha);

// FUNCTION: LEGOBATMAN 0x00433e00
void FUN_00433e00(char *obj) {
  if (VehicleArea != 0 && g_unk00ab0938 != 0) {
    return;
  }
  if (FadeSys.fade == 0.0f && (*(u8 *)(obj + 0x1fc) & 0x80)) {
    if (*(f32 *)(obj + 0x120c) > 0.0f) {
      if (*(f32 *)(obj + 0x120c) >= 2.0f ||
          NuFmod(*(f32 *)(obj + 0x120c), 0.4f) >= (f64)0.2f) {
        FUN_00638900(obj, 0x80);
        return;
      }
    }
    if (*(f32 *)(obj + 0x1400) > 0.0f &&
        !(*(u32 *)(((Unk432480World *)WORLD)->level + 0x64) & 0x800000) &&
        (g_unk00ace078 == 0 || !g_unk00ace078(obj))) {
      FUN_00638900(obj, (i32)((g_unk00a96078 * (f64)0.2f + (f64)0.8f) * 128.0 *
                              *(f32 *)(obj + 0x1400)));
    }
  }
}

// GLOBAL: LEGOBATMAN 0x009ca7a4
extern LEVELDATA_s *BatcaveLevels[6];

struct Unk433f50Area {
  char pad0[0x7c];
  u32 flags;
  char pad80[0x8f - 0x80];
  u8 b8f;
  char pad90[0xbc - 0x90];
};
struct AREADATA_s;
// GLOBAL: LEGOBATMAN 0x00aca554
extern AREADATA_s *ADataList;

struct Unk433f50Obj {
  char pad0[0x64];
  u32 flags;
  char pad68[0xab - 0x68];
  i8 area;
};

// FUNCTION: LEGOBATMAN 0x00433f50
void *FUN_00433f50(Unk433f50Obj *obj) {
  if (obj != 0 && obj->area != -1) {
    void *result = 0;
    if (((Unk433f50Area *)ADataList)[obj->area].flags & 0x4000) {
      if (((Unk433f50Area *)ADataList)[obj->area].flags & 0x100) {
        result = BatcaveLevels[1];
      } else if (FreePlay == 0 && (obj->flags & 0x400) &&
                 ((Unk433f50Area *)ADataList)[obj->area].b8f == 4) {
        result = BatcaveLevels[0];
      } else {
        result = BatcaveLevels[4];
      }
    } else if (((Unk433f50Area *)ADataList)[obj->area].flags & 0x8000) {
      result = (((Unk433f50Area *)ADataList)[obj->area].flags & 0x100)
                   ? BatcaveLevels[2]
                   : BatcaveLevels[5];
    }
    if (result != 0) {
      return result;
    }
  }
  return BatcaveLevels[0];
}

extern i32 g_unk009cae58;
struct LevelData004afd60;
struct Unk434000Obj {
  char pad0[0x12c];
  LevelData004afd60 *level;
};

// FUNCTION: LEGOBATMAN 0x00434000
i32 FUN_00434000(Unk434000Obj *obj) {
  if (obj != 0) {
    if (obj->level == ((LevelData004afd60 *)TITLES_LDATA) &&
        g_unk009cae58 != 0) {
      return 1;
    }
  }
  return 0;
}

struct Unk434040Obj {
  char pad0[0x9d9];
  u8 b9d9;
  u8 pad9da;
  u8 id;
};

// FUNCTION: LEGOBATMAN 0x00434040
i32 Unk_00434040(Unk434040Obj *obj) {
  if ((obj->id == 0x4d && obj->b9d9 == 0) || obj->id == 0x6b ||
      obj->id == 0x6c || obj->id == 0x6e || obj->id == 0x6f) {
    return 2;
  }
  return (obj->id == 0x52) + 1;
}

// FUNCTION: LEGOBATMAN 0x00434090
void FUN_00434090(char *dst) {
  char *s = (char *)g_unk00acb7f0;
  if (s == 0)
    s = TTab[g_unk009cd6f8];
  NuStrCpy(dst, s);
}

// GLOBAL: LEGOBATMAN 0x00ad11c4
extern i32 EPISODECOUNT;
// GLOBAL: LEGOBATMAN 0x00ac6f40
extern void (*g_unk00ac6f40)(void);
// GLOBAL: LEGOBATMAN 0x00aca560
extern i32 AREACOUNT;

// GLOBAL: LEGOBATMAN 0x009363b0
extern i16 id_DEFAULTCHARACTER[];
struct SaveArea00434120 {
  u8 trueHero[2];
  u8 open;
  u8 complete;
  char pad4[4];
  f32 trialTime;
};
struct SaveEpisode00434120 {
  f32 time;
  i32 score;
  u8 superStory;
  char pad9[3];
};
struct Save00434120 {
  char pad0[0x77d8];
  SaveArea00434120 areas[72];
  SaveEpisode00434120 episodes[6];
};
struct SaveGlobals00434120 {
  Save00434120 *game;
  u8 *customiser;
};
#define SAVE_00434120                                                          \
  (((SaveGlobals00434120 *)(EpisodeCheckGame **)&Game_)->game)
struct AreaData00434120 {
  char pad0[0x8c];
  u16 trialTime;
  char pad8e[0xbc - 0x8e];
};
struct SUPERCOUNTER;
// GLOBAL: LEGOBATMAN 0x00ab096c
extern SUPERCOUNTER *g_unk00ab096c;
// GLOBAL: LEGOBATMAN 0x00ab09b4
extern i32 g_unk00ab09b4;
void Cheats_TurnOff(i32 cheat);
void UnlockCheat(i32 cheat);
i32 Cheat_SetOn(CHEAT_s *cheat, i32 on, i32 unused);
void Unk_005d4ee0();
void FUN_004090c0();
void Customiser_CopyNames_006145d0();
u8 *Unk_0060ff90(i32 a, i32 b);
void Unk004ecdb0();
extern "C" void *memset(void *dst, int c, unsigned int n);

// GLOBAL: LEGOBATMAN 0x009ca880
extern char *g_unk009ca880;

// FUNCTION: LEGOBATMAN 0x004340d0
i32 Unk_004340d0(Unk432480Obj *obj) {
  if ((obj->f1fc & 0x80) && ((Unk432480World *)WORLD)->level == g_unk009ca880 &&
      (((Unk432230Obj *)obj)->chr->data->flags & 0x400000)) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00434120
void FUN_00434120() {
  u8 prev = 0;
  i32 i;
  TempOptions = *(Save4_00434120 *)((char *)(*(EpisodeCheckGame **)&Game_) + 4);
  memset((*(EpisodeCheckGame **)&Game_), 0, 0x7e18);
  *(Save4_00434120 *)((char *)(*(EpisodeCheckGame **)&Game_) + 4) = TempOptions;
  AdaptiveDifficultyReset();
  ((char *)(*(EpisodeCheckGame **)&Game_))[1] = 5;
  if ((char *)EDataList != 0) {
    if (g_unk00936e34 != 0) {
      for (i = 0; i < EPISODECOUNT; i++) {
        if (((char *)EDataList)[i * 0x20 + 0x1b] & 1) {
          ((char *)(*(EpisodeCheckGame **)&Game_))
              [*(i16 *)((char *)EDataList + i * 0x20 + 4) * 12 + 0x77da] = 1;
        }
      }
    } else {
      ((char *)(*(
          EpisodeCheckGame **)&Game_))[*(i16 *)((char *)EDataList + 4) * 12 +
                                       0x77da] = 1;
    }
  } else {
    ((char *)(*(EpisodeCheckGame **)&Game_))[0x77da] = 1;
  }
  Cheats_TurnOff(0);
  i32 c = Cheat_SetOn(&g_unk00936f10[CHEAT_ADAPTIVEDIFFICULTY], 1, 1);
  if (c != -1) {
    UnlockCheat(c);
  }
  Unk_005d4ee0();
  if (g_unk00ac6f40 != 0) {
    g_unk00ac6f40();
  }
  FUN_004090c0();
  for (i = 0; i < AREACOUNT; i++) {
    SAVE_00434120->areas[i].trialTime =
        ((AreaData00434120 *)ADataList)[i].trialTime;
  }
  for (i = 0; i < 6; i++) {
    SAVE_00434120->episodes[i].time = 3600.0f;
    SAVE_00434120->episodes[i].score = 100000;
  }
  Customiser_CopyNames_006145d0();
  if (id_DEFAULTCHARACTER[0] != -1) {
    ((char *)(*(EpisodeCheckGame **)&Game_))[id_DEFAULTCHARACTER[0] + 0x7cc4] |=
        2;
    ((char *)(*(EpisodeCheckGame **)&Game_))[id_DEFAULTCHARACTER[0] + 0x7cc4] |=
        1;
  }
  if (id_DEFAULTCHARACTER[1] != -1) {
    ((char *)(*(EpisodeCheckGame **)&Game_))[id_DEFAULTCHARACTER[1] + 0x7cc4] |=
        2;
    ((char *)(*(EpisodeCheckGame **)&Game_))[id_DEFAULTCHARACTER[1] + 0x7cc4] |=
        1;
  }
  if (id_WEIRDO1 != -1) {
    ((char *)(*(EpisodeCheckGame **)&Game_))[id_WEIRDO1 + 0x7cc4] |= 2;
    ((char *)(*(EpisodeCheckGame **)&Game_))[id_WEIRDO1 + 0x7cc4] |= 1;
    if ((char *)CDataList != 0) {
      *(u32 *)((char *)CDataList + id_WEIRDO1 * 0x48) = g_937dc0;
    }
  }
  if (id_WEIRDO2 != -1) {
    ((char *)(*(EpisodeCheckGame **)&Game_))[id_WEIRDO2 + 0x7cc4] |= 2;
    ((char *)(*(EpisodeCheckGame **)&Game_))[id_WEIRDO2 + 0x7cc4] |= 1;
    if ((char *)CDataList != 0) {
      *(u32 *)((char *)CDataList + id_WEIRDO2 * 0x48) = g_937dc4;
    }
  }
  Unk_0060ff90(0, 0)[0x38] = 1;
  Unk_0060ff90(1, 0)[0x38] = 1;
  for (i = 0; i < ((Unk434120List *)g_itemTable)->count; i++) {
    u8 v = ((Unk434120List *)g_itemTable)->items[i].b18;
    if (v != prev) {
      prev = v;
      *(u32 *)((char *)(*(EpisodeCheckGame **)&Game_) + 0x7bb4) |= 1 << i;
    }
  }
  Unk004ecdb0();
  if ((char *)g_unk00ab096c != 0) {
    for (i = 0; i < g_unk00ab09b4; i++) {
      *(u16 *)((char *)g_unk00ab096c + i * 0x51c + 0x516) = 0;
    }
  }
}

struct CheatSysView434e90 {
  char **entries;
  i32 count;
};
struct CHEATSYSTEM_s;
// GLOBAL: LEGOBATMAN 0x00960af4
extern CHEATSYSTEM_s *CheatSystem;

struct AreaSave00434630 {
  u8 trueHero[2];
  u8 open;
  u8 complete;
  u8 pad4[2];
  u8 minikit;
  u8 flags; // 1: red brick, 2: challenge
  f32 time;
};
struct EpisodeSave00434630 {
  u8 superStory;
  u8 pad1[0xc - 1];
};
struct Game00434630 {
  char pad0[0x77d8];
  AreaSave00434630 areas[(0x7b40 - 0x77d8) / 0xc];
  char pad7b34[(0x7b40 - 0x77d8) % 0xc];
  EpisodeSave00434630 episodes[5];
  char pad7b7c[4];
  u32 hintBits[9];
  u32 goldBrickBits[(0x7bd4 - 0x7ba4) / 4];
  u16 completionPoints;
  u8 goldBricks;
  char pad7bd7[0x7bdc - 0x7bd7];
  u8 trueHeroCount[2];
  char pad7bde[0x7cb0 - 0x7bde];
  u8 missions[1];
};
#define GAME_00434630 ((Game00434630 *)(*(EpisodeCheckGame **)&Game_))

struct AreaData00434630 {
  char pad0[0x7c];
  u32 flags;
  char pad80[0x8c - 0x80];
  u16 trialTime;
  char pad8e[0xbc - 0x8e];
};
struct CollectId00434630 {
  i16 id;
  char pad2[6];
  u8 flags;
  char pad9[0x1c - 9];
};
struct MissionSys00434630 {
  char pad0[0x1c];
  u8 count;
};
struct Hint00434630 {
  u16 id;
  u8 type;
  char pad3[5];
  u32 price;
};
struct CheatDef00434630 {
  char pad0[8];
  u64 flags;
};
struct Cheat00434630 {
  CheatDef00434630 *def;
  char pad4[0xf - 4];
  i8 area; // -1: none
  char pad10[0x1c - 0x10];
};
extern Collection00434630 g_unk00ad0bd8;
typedef struct MISSIONSYS_s MISSIONSYS;
// GLOBAL: LEGOBATMAN 0x00acd7f8
extern MISSIONSYS *MissionSys;
// GLOBAL: LEGOBATMAN 0x009ccca0
extern i32 g_unk009ccca0;
// GLOBAL: LEGOBATMAN 0x009ccd18
extern Unk004e59a0Ent *g_unk009ccd18;
// GLOBAL: LEGOBATMAN 0x00ab08d0
extern i32 g_unk00ab08d0; // points per character
// GLOBAL: LEGOBATMAN 0x00ab08d4
extern i32 g_unk00ab08d4; // points per super story
// GLOBAL: LEGOBATMAN 0x00ab08d8
extern i32 g_unk00ab08d8; // points per super bonus
// GLOBAL: LEGOBATMAN 0x00ab08dc
extern i32 g_unk00ab08dc; // points per time trial
// GLOBAL: LEGOBATMAN 0x00ab08e0
extern i32 g_unk00ab08e0; // points per story
// GLOBAL: LEGOBATMAN 0x00ab08e4
extern i32 g_unk00ab08e4; // points per challenge
// GLOBAL: LEGOBATMAN 0x00ab08e8
extern i32 g_unk00ab08e8; // points per minikit
// GLOBAL: LEGOBATMAN 0x00ab08ec
extern i32 g_unk00ab08ec; // points per true hero
// GLOBAL: LEGOBATMAN 0x00ab08f0
extern i32 g_unk00ab08f0; // points per red brick
// GLOBAL: LEGOBATMAN 0x00ab08f4
extern i32 g_unk00ab08f4; // points per mission
// GLOBAL: LEGOBATMAN 0x00ab08f8
extern i32 g_unk00ab08f8; // points per cheat
// GLOBAL: LEGOBATMAN 0x00ab08fc
extern i32 g_unk00ab08fc; // points per hint
// GLOBAL: LEGOBATMAN 0x00ab0900
extern i32 g_unk00ab0900; // points per gold brick
// GLOBAL: LEGOBATMAN 0x00ab0908
extern i32 g_unk00ab0908; // gold bricks in the shop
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
// GLOBAL: LEGOBATMAN 0x00ab092c
extern i32 g_unk00ab092c; // gold brick for mission
void AddToCompletionPoints(u32 points);
void AddToGoldBricks();
i32 CheatUnlocked(i32 cheat);
i32 Collection_Got(i32 id);
i32 AddToCollection(i32 id);
int AllMiniKitsDone(char *p, u32 mask);

// Recalculates the completion points and gold bricks of the whole save.
// FUNCTION: LEGOBATMAN 0x00434630
void ReCalculateCompletionPoints() {
  i32 i;
  AreaData00434630 *area;
  GAME_00434630->completionPoints = 0;
  GAME_00434630->goldBricks = 0;
  for (i = 0; i < 2; i++) {
    GAME_00434630->trueHeroCount[i] = 0;
  }
  memset(g_unk009c5a1c.total, 0, sizeof(g_unk009c5a1c.total));
  memset(g_unk009c5a1c.got, 0, sizeof(g_unk009c5a1c.got));
  if (AllMiniKitsDone((char *)GAME_00434630->areas, 0) != 0) {
    AddToCollection(-1);
  }
  for (i = 0; i < g_unk00ad0bd8.count; i++) {
    if (g_unk00ad0bd8.list[i].flags & 4) {
      g_unk009c5a1c.total[2] += g_unk00ab08d0;
      if (Collection_Got(g_unk00ad0bd8.list[i].id) != 0) {
        AddToCompletionPoints(g_unk00ab08d0);
        g_unk009c5a1c.got[2] += g_unk00ab08d0;
      }
    }
  }
  area = (AreaData00434630 *)ADataList;
  for (i = 0; i < AREACOUNT; i++, area++) {
    if ((area->flags & 0x62) || (area->flags & 0x2000)) {
      continue;
    }
    if (area->flags & 0x100) {
      g_unk009c5a1c.total[1] += g_unk00ab08d8;
      if (GAME_00434630->areas[i].complete != 0) {
        AddToCompletionPoints(g_unk00ab08d8);
        g_unk009c5a1c.got[1] += g_unk00ab08d8;
        if (EpisodeGoldBrickForSuperBonus != 0) {
          AddToGoldBricks();
        }
      }
    } else if (area->flags & 4) {
      g_unk009c5a1c.total[1] += g_unk00ab08dc;
      if (GAME_00434630->areas[i].time < (f32)area->trialTime) {
        AddToCompletionPoints(g_unk00ab08dc);
        g_unk009c5a1c.got[1] += g_unk00ab08dc;
        if (g_unk00ab0928 != 0) {
          AddToGoldBricks();
        }
      }
    } else {
      g_unk009c5a1c.total[1] += g_unk00ab08e0;
      if (GAME_00434630->areas[i].complete != 0) {
        AddToCompletionPoints(g_unk00ab08e0);
        g_unk009c5a1c.got[1] += g_unk00ab08e0;
        if (g_unk00ab0910 != 0 && !(area->flags & 0x800)) {
          AddToGoldBricks();
        }
      }
      if (area->flags & 0x10) {
        g_unk009c5a1c.total[1] += g_unk00ab08e8;
        if (GAME_00434630->areas[i].minikit != 0) {
          AddToCompletionPoints(g_unk00ab08e8);
          g_unk009c5a1c.got[1] += g_unk00ab08e8;
          if (g_unk00ab0914 != 0) {
            AddToGoldBricks();
          }
        }
        if (g_unk00ab090c != 0) {
          g_unk009c5a1c.total[1] += g_unk00ab08ec;
          if (GAME_00434630->areas[i].trueHero[0] != 0) {
            AddToCompletionPoints(g_unk00ab08ec);
            g_unk009c5a1c.got[1] += g_unk00ab08ec;
            if (g_unk00ab0918 != 0) {
              AddToGoldBricks();
            }
          }
          g_unk009c5a1c.total[1] += g_unk00ab08ec;
          if (GAME_00434630->areas[i].trueHero[1] != 0) {
            g_unk009c5a1c.got[1] += g_unk00ab08ec;
            AddToCompletionPoints(g_unk00ab08ec);
            if (g_unk00ab0918 != 0) {
              AddToGoldBricks();
            }
          }
        } else {
          g_unk009c5a1c.total[1] += g_unk00ab08ec;
          if (GAME_00434630->areas[i].trueHero[0] != 0 ||
              GAME_00434630->areas[i].trueHero[1] != 0) {
            if (area->flags & 0x4000) {
              GAME_00434630->trueHeroCount[0]++;
            } else if (area->flags & 0x8000) {
              GAME_00434630->trueHeroCount[1]++;
            }
            g_unk009c5a1c.got[1] += g_unk00ab08ec;
            AddToCompletionPoints(g_unk00ab08ec);
            if (g_unk00ab0918 != 0) {
              AddToGoldBricks();
            }
          }
        }
        g_unk009c5a1c.total[1] += g_unk00ab08f0;
        if (GAME_00434630->areas[i].flags & 1) {
          g_unk009c5a1c.got[1] += g_unk00ab08f0;
          AddToCompletionPoints(g_unk00ab08f0);
        }
        g_unk009c5a1c.total[1] += g_unk00ab08e4;
        if (GAME_00434630->areas[i].flags & 2) {
          g_unk009c5a1c.got[1] += g_unk00ab08e4;
          AddToCompletionPoints(g_unk00ab08e4);
          if (g_unk00ab0924 != 0) {
            AddToGoldBricks();
          }
        }
      }
    }
  }
  if ((MissionSys00434630 *)MissionSys != 0) {
    for (i = 0; i < ((MissionSys00434630 *)MissionSys)->count; i++) {
      g_unk009c5a1c.total[3] += g_unk00ab08f4;
      if (GAME_00434630->missions[i] != 0) {
        g_unk009c5a1c.got[3] += g_unk00ab08f4;
        AddToCompletionPoints(g_unk00ab08f4);
        if (g_unk00ab092c != 0) {
          AddToGoldBricks();
        }
      }
    }
  }
  for (i = 0; i < EPISODECOUNT; i++) {
    g_unk009c5a1c.total[0] += g_unk00ab08d4;
    if (GAME_00434630->episodes[i].superStory != 0) {
      g_unk009c5a1c.got[0] += g_unk00ab08d4;
      AddToCompletionPoints(g_unk00ab08d4);
      if (EpisodeGoldBrickForSuperStory != 0) {
        AddToGoldBricks();
      }
    }
  }
  for (i = 0; i < ((CheatSysView434e90 *)CheatSystem)->count; i++) {
    if (!(((Cheat00434630 *)((CheatSysView434e90 *)CheatSystem)->entries)[i]
              .def->flags &
          0x1000000)) {
      g_unk009c5a1c.total[4] += g_unk00ab08f8;
      if (CheatUnlocked(i) != 0) {
        g_unk009c5a1c.got[4] += g_unk00ab08f8;
        AddToCompletionPoints(g_unk00ab08f8);
      }
    }
  }
  for (i = 0; i < g_unk009ccca0; i++) {
    if (((Hint00434630 *)g_unk009ccd18)[i].price > 0 &&
        ((Hint00434630 *)g_unk009ccd18)[i].type != 3 &&
        ((Hint00434630 *)g_unk009ccd18)[i].type != 4) {
      g_unk009c5a1c.total[5] += g_unk00ab08fc;
      if (GAME_00434630->hintBits[i / 32] & (1ULL << (i % 32))) {
        g_unk009c5a1c.got[5] += g_unk00ab08fc;
        AddToCompletionPoints(g_unk00ab08fc);
      }
    }
  }
  for (i = 0; i < g_unk00ab0908; i++) {
    g_unk009c5a1c.total[6] += g_unk00ab0900;
    if (GAME_00434630->goldBrickBits[i / 32] & (1ULL << (i % 32))) {
      // The original counts these with the hints, not in got[6].
      g_unk009c5a1c.got[5] += g_unk00ab0900;
      AddToCompletionPoints(g_unk00ab0900);
      AddToGoldBricks();
    }
  }
}

void Unk004eced0(i32 n);

void Unk004ecea0(i32 n);

// FUNCTION: LEGOBATMAN 0x00434da0
void FUN_00434da0() {
  i32 n = 0;
  for (i32 i = 0; i < ((CheatSysView434e90 *)CheatSystem)->count; i++) {
    CheatDef00434630 *c =
        ((Cheat00434630 *)((CheatSysView434e90 *)CheatSystem)->entries)[i].def;
    if (c && !(c->flags & 0x1000000)) {
      UnlockCheat(i);
      Unk004ecea0(n);
      if (((Cheat00434630 *)((CheatSysView434e90 *)CheatSystem)->entries)[i]
              .area != -1) {
        if (!(GAME_00434630
                  ->areas[((Cheat00434630 *)((CheatSysView434e90 *)CheatSystem)
                               ->entries)[i]
                              .area]
                  .flags &
              1)) {
          GAME_00434630
              ->areas[((Cheat00434630 *)((CheatSysView434e90 *)CheatSystem)
                           ->entries)[i]
                          .area]
              .flags |= 1;
        }
      }
      n++;
    }
  }
  for (i32 k = 6; k < 9; k++) {
    GAME_00434630->hintBits[k] = -1;
  }
}

// FUNCTION: LEGOBATMAN 0x00434e90
void Cheats_UnlockFlagged_00434e90() {
  i32 n = 0;
  for (i32 i = 0; i < ((CheatSysView434e90 *)CheatSystem)->count; i++) {
    char *c = *(char **)((char *)((CheatSysView434e90 *)CheatSystem)->entries +
                         i * 0x1c);
    if (c && ((*(u64 *)(c + 8)) & 0x2000000)) {
      UnlockCheat(i);
      Unk004eced0(n);
      c = *(char **)((char *)((CheatSysView434e90 *)CheatSystem)->entries +
                     i * 0x1c);
      if ((*(u64 *)(c + 8)) & 0x2000000) {
        Cheat_SetOn((CHEAT_s *)c, 1, 1);
      }
      n++;
    }
  }
  *(i32 *)((char *)(*(EpisodeCheckGame **)&Game_) + 0x7ba8) = -1;
  *(i32 *)((char *)(*(EpisodeCheckGame **)&Game_) + 0x7bac) = -1;
  *(i32 *)((char *)(*(EpisodeCheckGame **)&Game_) + 0x7bb0) = -1;
}

struct CoinPacket00434f60 {
  char pad0[8];
  i16 lastCoin;
};
struct Player00434f60 {
  char pad0[0xb88];
  CoinPacket00434f60 *coinPacket;
  char padb8c[0x1410 - 0xb8c];
  u32 flags1410;
};
struct CoinType00434f60 {
  char pad0[0xd];
  u8 randomCount;
  char pade[0x10 - 0xe];
  i16 firstModel;
  char pad12[0x3c - 0x12];
};
struct Object00434f60 {
  char pad0[0x1fc];
  u32 flags1fc;
  char pad200[0x1410 - 0x200];
  u32 flags1410;
  char pad1414[0x1648 - 0x1414];
};

extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;
struct Unk0093e348;
// GLOBAL: LEGOBATMAN 0x0093e348
extern Unk0093e348 g_unk0093e348[];
extern i32 g_unk00aca424, g_unk00aca42c, g_unk00aca434;
// GLOBAL: LEGOBATMAN 0x00aca438
extern i32 g_unk00aca438;
struct LEVELDATA_s;
// GLOBAL: LEGOBATMAN 0x00aca89c
extern LEVELDATA_s *NewLData;

void MenuReset(void);
void ResetPlayer(char *object, i32 reset_moves, nuvec_s *position,
                 i32 snap_to_surface);
f32 FUN_004b9f70(void);
void Jump_AvgPlayerValue();
void SetPlayer();
i32 GetRandomCoinType();
void GameFog_Reset(void);
struct UnkShadowObj;
void ConfigureComplexShadow(UnkShadowObj *object);

// FUNCTION: LEGOBATMAN 0x00434f60
void FUN_00434f60() {
  i32 i;
  Player00434f60 **players = (Player00434f60 **)Player;
  if (((Unk432480World *)WORLD)->level[0x64] & 2) {
    MenuReset();
  }
  for (i = 0; i < 8; ++i) {
    if (players[i] != 0 && (players[i]->flags1410 & 0x10000000) == 0) {
      ResetPlayer((char *)players[i], 1, 0, 1);
    }
  }
  f32 speed = FUN_004b9f70();
  if (speed > g_unk009cb090) {
    g_unk009cb090 = speed;
  }
  Jump_AvgPlayerValue();
  SetPlayer();
  g_unk00aca42c = ((Unk432480World *)WORLD)->area != 0 ? g_unk00aca424 : 0;
  g_unk00aca438 = g_unk00aca434;
  NewLData = 0;
  NewMode = 0;
  for (i = 0; i < 2; ++i) {
    if (players[i] != 0 && players[i]->coinPacket != 0) {
      CoinType00434f60 *type =
          &((CoinType00434f60 *)g_unk0093e348)[GetRandomCoinType()];
      players[i]->coinPacket->lastCoin = type->firstModel;
      if (type->randomCount > 0) {
        players[i]->coinPacket->lastCoin +=
            (i16)(qrand() / (0xffff / type->randomCount + 1));
      }
    }
  }
  Object00434f60 *object = (Object00434f60 *)Obj;
  for (i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
    if ((object->flags1fc & 1) != 0 && (object->flags1fc & 0x1000) != 0) {
      object->flags1410 |= 0x800;
    }
  }
  GameFog_Reset();
  ConfigureComplexShadow(0);
}

struct RS_SCN;
struct RS_PROG;
struct WORLDINFO_s;
struct CutWorld;
struct GAMECAMERA_s;
struct Unk63fd30Owner;
struct List00656910 {
  void Reset();
};
struct RippleResetView;
struct GRVWorld;
struct Unk00655990Obj;
struct level_sfx_pulse_prefix_s;
struct GAMEANIMSYS_s;
struct GIZMOSYS_s;
struct Unk5edc20World;
struct PlatWorld;
struct Unk639100Sys;
struct Obj00636110;
struct GIZFLOW;
struct FLOWPROGRESS;
struct SUPERCOUNTER;
struct List006323a0;
struct List00430f30;
struct cutsys_s;
struct OPTIONSSAVE_s;
struct Unk006be0e0Proc;
struct GIZMOBLOWUPTYPE_s;
struct RIPPLE_SET;

struct Level00435140 {
  char pad0[0x64];
  u32 flags64;
  char pad68[0x70 - 0x68];
  void (*reset)(WORLDINFO_s *world);
  char pad74[0xd8 - 0x74];
  i8 index;
};
struct Area00435140 {
  char pad0[0x7c];
  u32 flags;
};
struct Progress00435140 {
  char pad0[0x2800];
  u32 flags;
  char pad2804[0x2c28 - 0x2804];
  char flow[1];
};
struct nugspline_s;
struct ObjectSys00435140 {
  char pad0[0x210];
  u32 flags;
};
struct World00435140 {
  char pad0[0x11c];
  i32 resetFlags;
  char pad120[0x12c - 0x120];
  Level00435140 *level;
  Area00435140 *area;
  Progress00435140 *progress;
  char pad138[0x140 - 0x138];
  RS_SCN *scene;
  char pad144[0x2968 - 0x144];
  GAMEANIMSYS_s *gameAnimSys;
  char pad296c[0x29d0 - 0x296c];
  ObjectSys00435140 *objectSys;
  char pad29d4[0x2af0 - 0x29d4];
  cutsys_s *cutSys;
  char pad2af4[0x2b08 - 0x2af4];
  nugspline_s **splines;
  GIZMOSYS_s *gizmoSys;
  GIZFLOW *gizFlow;
  char pad2b14[0x2bec - 0x2b14];
  Unk639100Sys *platforms;
  char pad2bf0[0x2bf8 - 0x2bf0];
  AISYS_s *aiSys;
  char pad2bfc[0x4788 - 0x2bfc];
  char *p4788;
  char pad478c[0x51c4 - 0x478c];
  level_sfx_pulse_prefix_s *pulses;
  char pad51c8[0x5234 - 0x51c8];
  i32 blowupTargets;
  char pad5238[0x528c - 0x5238];
  List006323a0 *list528c;
  char pad5290[0x52f0 - 0x5290];
  char *traffic;
  u8 *backdrop;
  char pad52f8[0x5300 - 0x52f8];
  List00430f30 *list5300;
  i32 beltActive;
  char pad5308[0x53b4 - 0x5308];
  List00656910 *list53b4;
};
struct Object00435140 {
  char pad0[0x1fc];
  u32 flags1fc;
  char pad200[0x1158 - 0x200];
  void *rider;
  char pad115c[0x1322 - 0x115c];
  u8 hitPoints;
  char pad1323[0x1534 - 0x1323];
  f32 spawnTimer;
};

#define WORLD00435140 ((World00435140 *)WORLD)
#define WORLDINFO00435140 ((WORLDINFO_s *)WORLD)
#define PLAYERS00435140 ((Object00435140 **)Player)

extern i32 g_unk00aca8f8;
extern u32 ResetBits;
extern f32 g_unk00acb07c;
extern i32 texanimbits;
extern i32 g_unk00a28b4c;
extern TIMER g_unk00a95fa4;
struct TIMER_s;
extern TIMER PauseTimer;
extern TIMER_s JoinInTimer;
// GLOBAL: LEGOBATMAN 0x00ad10bc
extern i32 g_unk00ad10bc;
extern f32 DEFAULT_MOVE_RANGE;
extern f32 g_unk009c5ffc;
extern u32 g_unk009623b4;
struct AiAlertObj;
// GLOBAL: LEGOBATMAN 0x009c5ff8
extern AiAlertObj *g_alertObjA;
extern f32 drop_back_in_timer;
struct AiAlertObj;
// GLOBAL: LEGOBATMAN 0x009c6000
extern AiAlertObj *g_alertObjB;
// GLOBAL: LEGOBATMAN 0x009c6004
extern f32 g_alertTimerB;
extern u32 g_unk00aca1f0;
// GLOBAL: LEGOBATMAN 0x00aca1f4
extern u32 g_unk00aca1f4;
extern u32 g_unk00aca1f8;
extern f32 chattersfxwait;
extern i32 last_chatter_sfx;
extern f32 g_unk00aca890;
// GLOBAL: LEGOBATMAN 0x00aca908
extern i32 g_unk00aca908;
extern i32 g_unk00aca8c8;
extern i32 g_unk00aca458;
extern f32 g_unk00aca83c;
// GLOBAL: LEGOBATMAN 0x00ad08c8
extern u8 LevelLightingData[0x2ec];
extern i32 party_under_cover;
extern i32 nbaddies_can_see_players;
// GLOBAL: LEGOBATMAN 0x009c5b54
extern i32 g_unk009c5b54;
// GLOBAL: LEGOBATMAN 0x009c5b4c
extern i32 g_unk009c5b4c;
// GLOBAL: LEGOBATMAN 0x00aca840
extern f32 LevTime[16];
extern GIZMOBLOWUPTYPE_s *g_unk00ac739c;
extern GIZMOBLOWUPTYPE_s *g_unk00ac73a0;
// GLOBAL: LEGOBATMAN 0x009ca1b0
extern u32 g_unk009ca1b0[2];
// GLOBAL: LEGOBATMAN 0x009ca300
extern nuhspecial_s LevHSpecial[88];
extern i32 g_unk00acb070;
extern i32 g_unk00acafd0;
extern void *g_unk00acb7a8;
extern f32 g_unk00936944;
extern i32 LookAtBoth;

extern i32 WeaponInOut_NoAIJediSfx;
extern i32 g_unk009c90a4;

void FUN_004a77e0(i32 index, char *src);
void ResetScene(RS_SCN *scene, RS_PROG *progress);
void GizmoBlowupVisibilityOverrides(WORLDINFO_s *world);
void SetTexAnimSignals(void);
void CutScenes_Reset(CutWorld *world);
void NuSound3Update();
void Rail_Reset(List006323a0 *list);
void FUN_00612090();
void FUN_005f8b30();
void FUN_005d83f0(void);
extern "C" void Bolts_Reset();
void Unk_0040e990(void);
void Detonators_Reset();
void PartsClear(void);
void ResetExplosions(void);
void ResetShoveSystem(void);
void FUN_006374f0(i32 a, i32 b);
void Panel_Clear();
void GameCam_Reset(GAMECAMERA_s *cam);
void ResetGameMessages(void);
void Tag_ResetTransfers(void);
void Hint_Reset(void);
void Hint_CancelCurrent(void);
void FUN_00659480(char *sys);
void Backdrop_initLists(u8 *obj);
void Pulses_Reset(level_sfx_pulse_prefix_s *system);
void NuSound3StopRumble(void);
void Unk_ClearShort_004e27e0(void);
void FUN_0063fd30(Unk63fd30Owner *owner);
void Hint_SetHintFromId(i32 hint_id, i32 force, i32 allow_completed);
void ResetRepeatSfx(void);
void SurfaceMaskOn(u32 *surface_mask);
void FUN_005f8b20(int *p);
void RippleReset(RippleResetView *v);
void Grabber_Reset(GRVWorld *world);
void HideAllFaderSpecials(Unk00655990Obj *obj);
void GizmoSysClearLevelProgress(void *world, i32 progress_index);
void GameAnimSys_ReStoreProgress(GAMEANIMSYS_s *system, i32 index);
void GizmoSysReset(GIZMOSYS_s *gizmo_sys, void *world, i32 progress_index);
void List00430f30ClearFlag(List00430f30 *l);
GIZMOBLOWUPTYPE_s *GizmoBlowup_FindType(char *name, WORLDINFO_s *world);
void DrawBossHitPoints(i32 a, i32 b);
void ResetForceBack();
void FUN_0041e3e0();
void GameAISysReset(AISYS_s *system);
void FUN_00637e50(i32 restore_progress);
void AIScriptInitConditions(AISYS_s *sys);
void PlayerItems_RemoveItems(GameObject_s *obj, i32 a, i32 b, i32 drop,
                             unsigned __int64 mask, i32 e);
void FUN_005f52c0(GameObject_s *obj, i32 current);
struct AISCRIPTPROCESS_s;
i32 AIScriptSetBaseScriptStateByName(AISCRIPTPROCESS_s *processor, char *name);
void FUN_005f4b50(Unk5edc20World *world);
void FUN_00445230(i32 check_hostility);
void ResetRadios(void);
void FUN_00636520(PlatWorld *world);
void SuperCounters_FixUpGizmos(u8 *wp);
void FUN_00409230(char *p);
void FUN_0040a6b0(char *a, char *objs);
int NuSpecialExistsFn(nuhspecial_s *sp);
void FUN_004f2bc0(char *world);
void FUN_00639100(Unk639100Sys *sys);
void SetDefaultAudioOptions005a0700(i32 a, OPTIONSSAVE_s *options);
void FUN_006170b0(i32 a0, f32 a1, f32 a2, f32 a3, f32 a4, i32 a5, i32 a6);
void *NewCutScene(void *info, cutsys_s *system, char *name);
void Cheats_Reset(void);
void Cheats_TurnOff(i32 cheat);
void SetBonusCoinTarget(Obj00636110 *w);
void Unk_0061b560(void);
void oneAtOnce_SetNumAttackers(i32 attackers);
void ResetGizFlow(GIZFLOW *system, FLOWPROGRESS *progress);
void CreditsClearDebris(char *obj);
void Credits_FillFlags(char *p);
void SuperCounters_TurnOffChars(char *base, u16 *mask, i32 count);
void Tag_SetMode(i32 mode, f32 a, i32 b);

// FUNCTION: LEGOBATMAN 0x00435140
void CheckResetBits() {
  i32 i;
  g_unk009c5a14 = 0.0f;
  g_unk00aca8f8 = 0;
  if ((ResetBits & 0x20) != 0 && WORLD00435140->level->index != -1) {
    FUN_004a77e0(WORLD00435140->level->index, (char *)WORLD);
  }
  Cheats_Reset();
  g_unk00acb07c = 0.0f;
  if (WORLD00435140->progress != 0) {
    ResetScene(WORLD00435140->scene, (RS_PROG *)WORLD00435140->progress);
    WORLD00435140->progress->flags |= 1;
  }
  GizmoBlowupVisibilityOverrides(WORLDINFO00435140);
  texanimbits = 0;
  SetTexAnimSignals();
  SetTexAnimSignals();
  CutScenes_Reset((CutWorld *)WORLD);
  if (g_unk00a28b4c == 0) {
    NuSound3Update();
  }
  if ((ResetBits & 0x40) == 0) {
    FUN_00434f60();
  }
  if (g_unk00a28b4c == 0) {
    NuSound3Update();
  }
  Rail_Reset(WORLD00435140->list528c);
  FUN_00612090();
  FUN_005f8b30();
  FUN_005d83f0();
  Bolts_Reset();
  Unk_0040e990();
  if ((ResetBits & 1) != 0) {
    Detonators_Reset();
  }
  PartsClear();
  ResetExplosions();
  ResetShoveSystem();
  FUN_006374f0(-1, -1);
  Panel_Clear();
  GameCam_Reset((GAMECAMERA_s *)GameCam);
  ResetGameMessages();
  Tag_ResetTransfers();
  Hint_Reset();
  Hint_CancelCurrent();
  FUN_00659480(WORLD00435140->traffic);
  Backdrop_initLists(WORLD00435140->backdrop);
  Pulses_Reset(WORLD00435140->pulses);
  NuSound3StopRumble();
  ResetTimer(&GameTimer, 0.0f);
  ResetTimer(&g_unk00a95fa4, 0.0f);
  ResetTimer((TIMER_s *)&PauseTimer, 0.0f);
  ResetTimer((TIMER_s *)&JoinInTimer, 0.0f);
  Unk_ClearShort_004e27e0();
  memset(&g_unk009c59e4, 0, sizeof(g_unk009c59e4));
  if (WORLD00435140->list53b4 != 0) {
    WORLD00435140->list53b4->Reset();
  }
  FUN_0063fd30((Unk63fd30Owner *)WORLD);
  g_unk00ad10bc = 0;
  if ((ResetBits & 0x20) != 0 && (MissionSys00434630 *)MissionSys != 0) {
    ResetTimer((TIMER_s *)((char *)(MissionSys00434630 *)MissionSys + 8), 0.0f);
  }
  Hint_SetHintFromId(-1, 0, 0);
  ResetRepeatSfx();
  DEFAULT_MOVE_RANGE = 0.0f;
  g_unk009c5ffc = 0.0f;
  g_alertObjA = 0;
  drop_back_in_timer = 0.0f;
  g_alertObjB = 0;
  g_alertTimerB = 0.0f;
  SurfaceMaskOn(&g_unk009623b4);
  FUN_005f8b20((int *)&g_unk00aca1f0);
  FUN_005f8b20((int *)&g_unk00aca1f4);
  FUN_005f8b20((int *)&g_unk00aca1f8);
  RippleReset((RippleResetView *)g_unk009c5b24);
  Grabber_Reset((GRVWorld *)WORLD);
  HideAllFaderSpecials((Unk00655990Obj *)WORLD);
  chattersfxwait = 3.0f;
  g_unk009c5b30 = 1.0f;
  g_unk009c5b34 = 1.0f;
  last_chatter_sfx = -1;
  g_unk0093a4c4[1] = -1;
  g_unk0093a4c4[0] = -1;
  g_unk00aca890 = 0.0f;
  g_unk00aca83c =
      g_unk00aca908 != 0 && (WORLD00435140->level->flags64 & 0x1000000) != 0
          ? 3.0f
      : g_unk00aca8c8 != 0 && (g_unk00aca458 & 1) == 0 ? 3.0f
                                                       : 0.0f;
  memset(LevelLightingData, 0, sizeof(LevelLightingData));
  party_under_cover = 0;
  nbaddies_can_see_players = 0;
  g_unk009c5b54 = 0;
  g_unk009c5b4c = 0;
  if (g_unk009c5a58 != 0) {
    LevTime[1] = 0.0f;
    LevTime[0] = 0.0f;
  }
  if (WORLD00435140->objectSys != 0) {
    WORLD00435140->objectSys->flags &= ~1;
  }
  if ((ResetBits & 0x20) != 0) {
    GizmoSysClearLevelProgress(WORLD, WORLD00435140->level->index);
  }
  GameAnimSys_ReStoreProgress(WORLD00435140->gameAnimSys,
                              WORLD00435140->level->index);
  GizmoSysReset(WORLD00435140->gizmoSys, WORLD, WORLD00435140->level->index);
  List00430f30ClearFlag(WORLD00435140->list5300);
  g_unk00ac739c = GizmoBlowup_FindType("red_brick", WORLDINFO00435140);
  g_unk00ac73a0 = GizmoBlowup_FindType("Mushroom", WORLDINFO00435140);
  if ((ResetBits & 1) != 0) {
    DrawBossHitPoints(0, 0);
    ResetForceBack();
    FUN_0041e3e0();
    GameAISysReset(WORLD00435140->aiSys);
    FUN_00637e50(1);
    AIScriptInitConditions(WORLD00435140->aiSys);
    for (i = 0; i < 8; ++i) {
      if (PLAYERS00435140[i] == 0) {
        continue;
      }
      InitPlayerAI((GameObject_s *)Player[i]);
      ((void (*)(GameObject_s *, i32, i32, i32,
                 unsigned __int64))PlayerItems_RemoveItems)(Player[i], 1, 1, 0,
                                                            0);
      FUN_005f52c0(Player[i], 1);
      InitPartyCharacterScript((Unk432480Obj *)Player[i], 0);
      if (FreePlay == 0 && Mission_Active(0) == 0 &&
          PLAYERS00435140[i]->rider == 0 &&
          AIScriptSetBaseScriptStateByName(
              (AISCRIPTPROCESS_s *)((Unk006be0e0Proc *)((char *)Player[i] +
                                                        0x290)),
              "InActive") != 0) {
        PLAYERS00435140[i]->flags1fc &= ~0x1000;
      } else {
        InitPartyCharacterScript((Unk432480Obj *)Player[i], 1);
      }
    }
  } else {
    FUN_00637e50(0);
  }
  FUN_005f4b50((Unk5edc20World *)WORLD);
  if (g_unk009c5a54 != 0) {
    FUN_00445230(0);
  }
  if ((ResetBits & 2) != 0) {
    for (i = 0; i < 8; ++i) {
      if (PLAYERS00435140[i] != 0) {
        PLAYERS00435140[i]->hitPoints = 4;
      }
    }
  }
  if ((ResetBits & 4) != 0) {
    for (i = 0; i < 8; ++i) {
      if (PLAYERS00435140[i] != 0) {
        if ((PLAYERS00435140[i]->flags1fc & 0x80) != 0) {
          PLAYERS00435140[i]->spawnTimer = 2.5f;
        } else {
          PLAYERS00435140[i]->spawnTimer = 0.0f;
        }
      }
    }
  }
  ResetRadios();
  FUN_00636520((PlatWorld *)WORLD);
  SuperCounters_FixUpGizmos((u8 *)WORLD);
  FUN_00409230(WORLD00435140->p4788);
  FUN_0040a6b0((char *)WORLD, WORLD00435140->p4788);
  if ((ResetBits & 0x10) != 0) {
    for (i = 0; i < 8; ++i) {
      if (PLAYERS00435140[i] != 0) {
        ResetPlayer((char *)Player[i], 1, 0, 0);
      }
    }
    g_unk009cb090 = FUN_004b9f70();
  }
  memset(g_unk009ca1b0, 0, sizeof(g_unk009ca1b0));
  for (i = 0; i < 88; ++i) {
    if (NuSpecialExistsFn(&LevHSpecial[i]) != 0) {
      g_unk009ca1b0[(u32)i >> 5] |= (unsigned __int64)1 << (i & 31);
    }
  }
  WORLD00435140->blowupTargets = 0;
  if (WORLD00435140->level->reset != 0) {
    WORLD00435140->level->reset(WORLDINFO00435140);
  }
  if (g_unk00936e34 != 0) {
    FUN_004f2bc0((char *)WORLD);
  }
  FUN_00639100(WORLD00435140->platforms);
  SetDefaultAudioOptions005a0700(
      (i32)WORLD,
      (OPTIONSSAVE_s *)((char *)(*(EpisodeCheckGame **)&Game_) + 4));
  TempOptions.sound_volume = ((u8 *)(*(EpisodeCheckGame **)&Game_))[8];
  TempOptions.music_volume = ((u8 *)(*(EpisodeCheckGame **)&Game_))[9];
  TempOptions.master_volume = ((u8 *)(*(EpisodeCheckGame **)&Game_))[10];
  if (WORLD00435140->progress != 0 &&
      (WORLD00435140->progress->flags & 2) == 0 &&
      WORLD00435140->splines[1] != 0 && g_unk00acb070 == 0 &&
      g_unk00acafd0 == 0 && g_unk009c5a60 == 0) {
    // The spline is passed as a pointer: an (i32) cast lets VC8 keep the
    // tested value instead of loading it again.
    ((void (*)(nugspline_s *, f32, f32, f32, f32, i32, i32))FUN_006170b0)(
        WORLD00435140->splines[1], 0.0f, 2.0f, 0.0f, 1.0f, 0, 1);
  }
  g_unk00acb070 = 0;
  g_unk009c5a60 = 0;
  if (g_unk00acb7a8 != 0) {
    ((void (*)(void *, cutsys_s *, char *, i32))NewCutScene)(
        g_unk00acb7a8, WORLD00435140->cutSys, 0, 0);
    g_unk00acb7a8 = 0;
  }
  if (BonusArea != 0) {
    Cheats_TurnOff(1);
  }
  SetBonusCoinTarget((Obj00636110 *)WORLD);
  ResetBits = 0;
  g_unk009c5a58 = 0;
  g_unk009c5a5c = 0;
  Unk_0061b560();
  if (g_unk00a28b4c == 0) {
    NuSound3Update();
  }
  g_unk00936944 = 0.1f;
  WORLD00435140->resetFlags = 1;
  LookAtBoth = 0;
  oneAtOnce_SetNumAttackers(1);
  if (WORLD00435140->progress != 0 &&
      (WORLD00435140->progress->flags & 2) != 0) {
    WORLD00435140->beltActive = (WORLD00435140->progress->flags >> 2) & 1;
  }
  if (WORLD00435140->progress != 0) {
    ResetGizFlow(WORLD00435140->gizFlow,
                 (FLOWPROGRESS *)WORLD00435140->progress->flow);
  } else {
    ResetGizFlow(WORLD00435140->gizFlow, 0);
  }
  CreditsClearDebris((char *)WORLD00435140->progress);
  Credits_FillFlags((char *)WORLD00435140->progress);
  SuperCounters_TurnOffChars(
      (char *)g_unk00ab096c,
      (u16 *)((char *)(*(EpisodeCheckGame **)&Game_) + 0x7e10), 1);
  if (WORLD00435140->area != 0 && (WORLD00435140->area->flags & 0x40) != 0) {
    Tag_SetMode(3, 1.0f, 0x1e);
  } else if (VehicleArea != 0) {
    Tag_SetMode(2, 0.0f, 0xc);
  } else {
    Tag_SetMode(2, 7.5f, 0xe);
  }
  WeaponInOut_NoAIJediSfx = 0;
  g_unk009c90a4 = 0;
  if (WORLD00435140->area != 0 && (WORLD00435140->area->flags & 0x10) != 0 &&
      g_unk00aca42c < g_unk00aca424) {
    g_unk00aca42c = g_unk00aca424;
    if (g_unk00aca424 > 10) {
      g_unk00aca42c = 10;
    }
  }
}

struct nuhspecial_s;
struct GAMECAMERA_s;
struct PART_s;

struct Owner00435ea0 {
  char pad0[0x68];
  nuvec_s velocity;
  char pad74[0x80 - 0x74];
  nuvec_s position;
  char pad8c[0x24c - 0x8c];
  i8 playerIndex;
};

struct PART_s {
  union {
    NUMTX transform;
    struct {
      char pad0[0x30];
      nuvec_s position; // 0x30
    };
  };
  char pad40[0x80 - 0x40];
  nuvec_s velocity; // 0x80
  char pad8c[0xd4 - 0x8c];
  Owner00435ea0 *owner;
  char padd8[0xe4 - 0xd8];
  f32 radius;
  char pade8[0xfc - 0xe8];
  f32 scaleTime; // 0xfc
  char pad100[0x10c - 0x100];
  u32 flags;
  i32 pickupData; // 0x110
  i32 pickupFlags;
  char pad118[0x13e - 0x118];
  u16 rotationY; // 0x13e
  char pad140[0x142 - 0x140];
  i16 type;
  char pad144[0x148 - 0x144];
  u8 state; // 0x148
  char pad149[0x14c - 0x149];
  nuhspecial_s *special;
  char pad150[0x1b8 - 0x150];
  void (*deflectFn)(PART_s *part);
  char pad1bc[0x214 - 0x1bc];
  u16 damage;    // 0x214
  i8 playerMask; // 0x216
  i8 hostility;  // 0x217
  char pad218[0x21a - 0x218];
  u8 state21a; // 0x21a
  char pad21b[0x228 - 0x21b];
  i32 forceFlags;
  char pad22c[0x250 - 0x22c];
};

struct ADDPART_s {
  NUMTX *matrix; // 0x00
  u32 pad4;
  nuvec_s *velocity;   // 0x08
  GameObject_s *owner; // 0x0c
  u32 pad10;
  f32 startRadius; // 0x14
  f32 pad18;
  f32 gravity; // 0x1c
  u32 pad20;
  nuhspecial_s *special; // 0x24
  i32 partId;            // 0x28
  u32 flags;             // 0x2c
  u32 pad30[4];
  void (*collisionFn)(PART_s *part); // 0x40
  u32 pad44[(0x9c - 0x44) / 4];
  f32 timeStep; // 0x9c
  u32 pada0[(0xd8 - 0xa0) / 4];
};

struct Deflector00435ea0 {
  char pad0[0x5a];
  u16 facingAngle;
  char pad5c[0x1fc - 0x5c];
  u8 flags1fc;
  char pad1fd[0x9db - 0x1fd];
  i8 context;
  char pad9dc[0x112c - 0x9dc];
  void **pad;
};

struct AddPartParams;
// GLOBAL: LEGOBATMAN 0x0095e070
extern AddPartParams Default_ADDPART;

void KillPart(PART_s *part, i32 reason);
struct AddPartParams;
PART_s *AddPart(AddPartParams *parameters);
void PartCollide_3D(PART_s *part);
void MakeThrowVector(nuvec_s *out_, nuvec_s *from, nuvec_s *q_, nuvec_s *vel,
                     f32 spd, f32 grav);
i32 ObjHitObj_Flags(GameObject_s *object);
struct Unk63a200Obj;
i32 NewBlockAction(Unk63a200Obj *obj);
void NewRumble(struct nupad_s *pad, float strength, i32);
void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis,
                    nuvec_s *source);
void FUN_004c3920(char *p);
struct Unk004fc450Obj;
i32 getMaxTorpedos(Unk004fc450Obj *obj);

// FUNCTION: LEGOBATMAN 0x00435ea0
void DeflectPart(PART_s *part, Deflector00435ea0 *object, f32 speed,
                 f32 gravity, i32 deflect, i32 debris) {
  NUMTX matrix = part->transform;
  u32 flags = part->flags;
  i32 type = part->type;
  Owner00435ea0 *owner = part->owner;
  nuhspecial_s *special = part->special;
  f32 radius = part->radius;
  nuvec_s velocity;
  ADDPART_s params;
  KillPart(part, 0);
  if (deflect != 0 && owner != 0) {
    if ((object->flags1fc & 0x80) != 0 && owner->playerIndex == -1) {
      MakeThrowVector((nuvec_s *)&velocity, (nuvec_s *)&matrix.m30,
                      (nuvec_s *)&owner->position, (nuvec_s *)&owner->velocity,
                      speed, gravity);
    } else {
      velocity.x = velocity.y = 0.0f;
      velocity.z = 2.0f;
      NuVecRotateX(&velocity, &velocity,
                   (i32)(qrand() * (1.0f / 65535.0f) * -5461.0f));
      NuVecRotateY((nuvec_s *)&velocity, (nuvec_s *)&velocity,
                   (i32)(qrand() * (1.0f / 65535.0f) * 10922.0f +
                         (object->facingAngle - 0x1555)));
    }
    params = (*(ADDPART_s *)&Default_ADDPART);
    params.matrix = &matrix;
    params.velocity = &velocity;
    params.startRadius = radius;
    params.gravity = gravity;
    params.partId = type;
    params.special = special;
    params.flags = flags;
    params.owner = (GameObject_s *)object;
    params.collisionFn = PartCollide_3D;
    params.timeStep = FRAMETIME;
    PART_s *deflected = AddPart((AddPartParams *)&params);
    if (deflected != 0) {
      deflected->forceFlags = ObjHitObj_Flags((GameObject_s *)object);
      if (part->deflectFn != 0) {
        part->deflectFn(deflected);
      }
    }
  }
  if (object != 0) {
    if (object->context == 0x18) {
      NewBlockAction((Unk63a200Obj *)object);
    }
    NewRumble((struct nupad_s *)(*object->pad), 0.75f, 0);
    GameCam_Judder((GAMECAMERA_s *)GameCam, -0.2f, 0, 0);
    if (debris != -1) {
      FUN_004c3920((char *)object);
    }
  }
}

struct JObj;
struct nupad_s;
void NewBuzz(nupad_s *pad, f32 duration, i32 a);

struct GameCharacter00436170 {
  char pad0[0xb0];
  f32 runSpeed; // 0xb0
  char padb4[0x13c - 0xb4];
  u32 flags; // 0x13c
};

struct CharData00436170 {
  u32 pad0;
  u32 modelFlags; // 0x04
  char pad8[0x24 - 0x08];
  GameCharacter00436170 *game; // 0x24
};

struct Torpedo00436170 {
  u8 count;
  char pad1[2];
  u8 state; // 0x03
  char pad4[4];
  f32 timer; // 0x08
  char padc[0x14 - 0x0c];
  i32 data[5];          // 0x14
  i32 flags[5];         // 0x28
  nuvec_s positions[5]; // 0x3c
};

struct Object00436170 {
  char pad0[0x54];
  CharData00436170 *data; // 0x54
  char pad58[0x5c - 0x58];
  nuvec_s position; // 0x5c
  nuvec_s velocity; // 0x68
  char pad74[0x80 - 0x74];
  nuvec_s origin; // 0x80
  char pad8c[0xa4 - 0x8c];
  f32 scaledRadius; // 0xa4
  char pada8[0xac - 0xa8];
  f32 collisionRadius; // 0xac
  char padb0[0x178 - 0xb0];
  nuvec_s collisionMin; // 0x178
  nuvec_s collisionMax; // 0x184
  char pad190[0x1e0 - 0x190];
  f32 height; // 0x1e0
  char pad1e4[0x1f8 - 0x1e4];
  u32 flags1f8;
  u32 flags1fc;
  f32 moveX; // 0x200
  char pad204[0x208 - 0x204];
  f32 moveZ; // 0x208
  char pad20c[0x24c - 0x20c];
  i8 playerIndex; // 0x24c
  char pad24d[0x257 - 0x24d];
  u8 dead; // 0x257
  u8 pad258;
  u8 objectId; // 0x259
  char pad25a[0x9db - 0x25a];
  i8 context; // 0x9db
  char pad9dc[0x112c - 0x9dc];
  void **pad; // 0x112c
  char pad1130[0x114c - 0x1130];
  Torpedo00436170 *torpedo; // 0x114c
  char pad1150[0x11cc - 0x1150];
  f32 shieldScale; // 0x11cc
  char pad11d0[0x130c - 0x11d0];
  u8 flags130c; // 0x130c
  char pad130d[0x1321 - 0x130d];
  u8 shieldHitpoints; // 0x1321
  char pad1322[0x1334 - 0x1322];
  i8 blade; // 0x1334
  char pad1335[0x15c6 - 0x1335];
  u8 maxHitpoints; // 0x15c6
  i8 hitpoints;    // 0x15c7
  char pad15c8[0x1648 - 0x15c8];
};

struct Pickup00436170 {
  char pad0[0x16];
  u8 variant; // 0x16
  char pad17[0x25 - 0x17];
  u8 type; // 0x25
  char pad26[0x2c - 0x26];
};

// GLOBAL: LEGOBATMAN 0x00a361b0
extern PART_s *Part;
// GLOBAL: LEGOBATMAN 0x0094172c
extern f32 ForceThrowSpeed;
extern f32 ForceThrowGravity;
extern CHARCONTEXTINFO *CInfo;

struct FlagView;
struct Unk5f04d0Obj;
struct Unk659fb0Obj;
struct Obj005dfb50;
struct PowerObjView;
struct Unk0048dd90Obj;
struct BOLT_s;
u32 ObjBlocking(GameObject_s *object);
i32 FUN_005f04d0(Unk5f04d0Obj *p, i32 v);
void FUN_0065bac0(char *p);
void FUN_00659fb0(GameObject_s *object);
i32 CannotKill(Obj005dfb50 *obj);
void ReleaseBuildIt(GameObject_s *player, i32 blend);
void ObjHitShield(GameObject_s *attacker, GameObject_s *target, i32 damage,
                  BOLT_s *bolt);
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage,
              i32 flags, i32 probe, i32 context);
i32 SphereSphereOverlapScaleY(nuvec_s *position_a, float radius_a,
                              float y_radius_a, nuvec_s *position_b,
                              float radius_b, float y_radius_b);
i32 NuAtan2D(f32 dx, f32 dy);
void FUN_0048db00(PowerObjView *obj, nuvec_s *pos);
void FUN_0048ba20(char *object, nuvec_s *position, u16 rotation, i32);
void FUN_0048dd90(i32 id, Unk0048dd90Obj *o);
void GizmoPickup_CollectCoin(WORLDINFO_s *world, nuvec_s *position,
                             i32 type_index, i32 model_variant,
                             GameObject_s *object, i32 ignored);

// FUNCTION: LEGOBATMAN 0x00436170
void PartCollide(PART_s *part, i32 threeDimensional) {
  i32 i;
  i32 slot;
  i32 count;
  nuvec_s minimum;
  nuvec_s maximum;
  nuvec_s direction;
  Pickup00436170 pickup;
  Object00436170 *object;
  Object00436170 *api;
  Torpedo00436170 *torpedo;
  i8 context;
  i32 effect;
  f32 speed;
  u16 angle;

  minimum.x = part->position.x - part->radius;
  maximum.x = part->radius + part->position.x;
  minimum.y = part->position.y - part->radius;
  maximum.y = part->radius + part->position.y;
  minimum.z = part->position.z - part->radius;
  maximum.z = part->radius + part->position.z;
  object = (Object00436170 *)Obj;
  api = (Object00436170 *)Obj;
  slot = (i32)(((u8 *)part - (u8 *)Part) / sizeof(PART_s));
  for (i = 0; i < HIGHGAMEOBJECT; ++i, ++object, ++api) {
    if ((api->flags1fc & 1) == 0 || (api->flags1fc & 0x1000) == 0 ||
        api->dead != 0) {
      continue;
    }
    context = object->context;
    if ((CInfo[context].flags & 0x8000) != 0 ||
        (object->flags130c & 0x20) != 0) {
      continue;
    }
    if (part->playerMask == 0 || (part->state21a & 4) != 0) {
      if (object == (Object00436170 *)part->owner) {
        if (part->scaleTime < 0.5f) {
          continue;
        }
      } else if (api->playerIndex != -1 && part->scaleTime < 0.25f) {
        continue;
      }
    } else if ((part->flags & 0x8000) == 0 &&
               (Object00436170 *)part->owner == object) {
      continue;
    }
    if (context == 0x3b || context == 0x39 || context == 0x3c) {
      continue;
    }
    if ((part->flags & 0x4000) != 0 && part->hostility == api->objectId) {
      continue;
    }
    if ((part->flags & 4) != 0 && (api->flags1fc & 0x80) == 0) {
      continue;
    }
    if (minimum.x > api->collisionMax.x || maximum.x < api->collisionMin.x ||
        minimum.z > api->collisionMax.z || maximum.z < api->collisionMin.z) {
      continue;
    }
    if (threeDimensional != 0) {
      if ((api->data->modelFlags & 0x2000) == 0 || (part->flags & 0x40) == 0) {
        if (minimum.y > api->collisionMax.y ||
            maximum.y < api->collisionMin.y) {
          continue;
        }
      }
    }
    if ((part->state21a & 4) != 0) {
      FUN_005f04d0((Unk5f04d0Obj *)part, (i32)object);
      continue;
    }
    if ((part->state21a & 0x20) != 0) {
      ((void (*)(PART_s *, Object00436170 *))FUN_0065bac0)(part, object);
      continue;
    }
    if ((part->flags & 0x40) == 0) {
      if ((api->data->game->flags & 0x8000) != 0) {
        continue;
      }
      if (!SphereSphereOverlapScaleY(&part->position, part->radius,
                                     part->radius, &api->origin,
                                     api->collisionRadius, api->height)) {
        continue;
      }
      if (!((part->state & 2) != 0 && (part->flags & 0x1000008) == 0x1000008)) {
        KillPart(part, 1);
      }
      if ((part->flags & 8) != 0 &&
          !((part->flags & 0x1000000) != 0 && (part->state & 2) != 0) &&
          ((api->flags1fc & 0x80) != 0 || (part->flags & 0x800000) == 0)) {
        if (ObjBlocking((GameObject_s *)object)) {
          effect = object->blade != -1
                       ? (&g_unk00941770[0][2])[object->blade * 8]
                       : -1;
          DeflectPart(part, (Deflector00435ea0 *)object, ForceThrowSpeed,
                      ForceThrowGravity, 0, effect);
        } else {
          GameCam_Judder((GAMECAMERA_s *)GameCam, 0.2f, 0, 0);
          ReleaseBuildIt((GameObject_s *)object, 0);
          FUN_00659fb0((GameObject_s *)object);
          if (object->shieldScale >= 1.0f) {
            ObjHitShield((GameObject_s *)part->owner, (GameObject_s *)object,
                         object->shieldHitpoints, 0);
          } else if (CannotKill((Obj005dfb50 *)object)) {
            NewRumble((nupad_s *)(*((Object00436170 *)part->owner)->pad), 0.5f,
                      0);
            NewRumble((nupad_s *)(*object->pad), 0.5f, 0);
          } else {
            ((i32 (*)(GameObject_s *, GameObject_s *, i32, i32, i32,
                      i32))ObjHitObj)(
                (part->flags & 0x10000) != 0 ? 0 : (GameObject_s *)part->owner,
                (GameObject_s *)object, part->damage, part->forceFlags, 0, 1);
          }
        }
      }
      if (api->dead != 0 || (api->flags1fc & 2) != 0) {
        continue;
      }
      if ((part->state & 1) == 0) {
        speed = api->data->game->runSpeed;
        if (api->scaledRadius > 1.0f) {
          speed /= api->scaledRadius;
        }
        NuVecNorm(&direction, &part->velocity);
        api->velocity.x += direction.x * speed;
        api->velocity.z += direction.z * speed;
      }
      if ((part->flags & 0x2000000) != 0 &&
          ((part->flags & 0x4000000) == 0 || (part->state & 2) != 0)) {
        angle = NuAtan2D(api->position.x - part->position.x,
                         api->position.z - part->position.z);
        api->moveX = NuSinApprox(angle) * api->data->game->runSpeed;
        api->moveZ = NuCosApprox(angle) * api->data->game->runSpeed;
      }
    } else {
      if ((part->state & 2) == 0) {
        if (part->type != 0xaa || !(part->scaleTime >= 0.5f) ||
            (VehicleArea == 0 && (object->hitpoints <= 0 ||
                                  object->hitpoints >= object->maxHitpoints))) {
          if (part->type == 0xaa) {
            continue;
          }
          if (!(part->scaleTime >= (f64)(slot % 11) * (f64)0.05f + 0.75)) {
            continue;
          }
        }
      }
      if ((api->flags1f8 & 0x40000) != 0) {
        KillPart(part, 2);
        continue;
      }
      if (part->type == 0xaa) {
        ((void (*)(Object00436170 *, nuvec_s *, i32))FUN_0048db00)(
            object, &part->position, 1);
        KillPart(part, 2);
      } else if (part->type == 0xb2) {
        ((void (*)(Object00436170 *, nuvec_s *, u16, i32))FUN_0048ba20)(
            object, &part->position, part->rotationY, 1);
        KillPart(part, 2);
      } else if (part->playerMask == 3) {
        if ((api->data->modelFlags & 0x2000) == 0) {
          continue;
        }
        if (object->torpedo == 0) {
          continue;
        }
        count = object->torpedo->count;
        torpedo = object->torpedo;
        if (count < getMaxTorpedos((Unk004fc450Obj *)object)) {
          torpedo->positions[count] = part->position;
          object->torpedo->data[object->torpedo->count] = part->pickupData;
          object->torpedo->flags[object->torpedo->count] = part->pickupFlags;
          ++object->torpedo->count;
          object->torpedo->timer = 0.0f;
          object->torpedo->state = 0;
          KillPart(part, 2);
        }
      } else {
        FUN_0048dd90(part->type, (Unk0048dd90Obj *)&pickup);
        GizmoPickup_CollectCoin((WORLDINFO_s *)WORLD, &part->position,
                                pickup.type, pickup.variant,
                                (GameObject_s *)object, 1);
        KillPart(part, 2);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00436ad0
void Game_KillPart(char *obj, i32 mode) {
  if (mode == 1) {
    u8 flags = obj[0x216];
    if (flags != 0xff) {
      if (flags & 1) {
        if ((char *)Player[0] != 0) {
          NewBuzz((nupad_s *)(**(void ***)((char *)Player[0] + 0x112c)), 0.2f,
                  0);
          NewRumble((nupad_s *)(**(void ***)((char *)Player[0] + 0x112c)), 0.8f,
                    0);
        }
      }
      if (obj[0x216] & 2) {
        if ((char *)Player[1] != 0) {
          NewBuzz((nupad_s *)(**(void ***)((char *)Player[1] + 0x112c)), 0.2f,
                  0);
          NewRumble((nupad_s *)(**(void ***)((char *)Player[1] + 0x112c)), 0.8f,
                    0);
        }
      }
    }
  }
}

void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 flags);
void GameCam_NewShake(GAMECAMERA_s *camera, f32 amount, f32 duration,
                      f32 speed);

// FUNCTION: LEGOBATMAN 0x00436bc0
void PartKill_ForceThrow(PART_s *part, i32 reason) {
  WorldInfo_CurrentlyActive();
  NewRumbleAllPlayers(0.7f, 0.0f, 0, 0);
  f32 amount = qrand() < 0x8000 ? 0.4f : -0.4f;
  GameCam_Judder((GAMECAMERA_s *)GameCam, amount, 2, 0);
  GameCam_NewShake((GAMECAMERA_s *)GameCam, 0.6f, 0.6f, 1.0f);
  GameAudio_PlaySfx(0x83, &part->position, 0, 0);
}

struct AREADATA_s;
void Unk_00496420(void);

// FUNCTION: LEGOBATMAN 0x00436c80
void Areas_OpenAll(i32 flag) {
  i32 i;
  for (i = 0; i < AREACOUNT; i++) {
    if (flag == 0 || *(u16 *)(((char *)ADataList) + i * 0xbc + 0x8c) != 0) {
      ((char *)(*(EpisodeCheckGame **)&Game_))[i * 12 + 0x77da] = 1;
      ((char *)(*(EpisodeCheckGame **)&Game_))[i * 12 + 0x77db] = 1;
      u16 n = *(u16 *)(((char *)ADataList) + i * 0xbc + 0x8c);
      if (n > 0) {
        *(f32 *)((char *)(*(EpisodeCheckGame **)&Game_) + i * 12 + 0x77e0) =
            (f32)((f64)n - 0.5);
      }
      if (flag != 0) {
        ((char *)(*(EpisodeCheckGame **)&Game_))[i * 12 + 0x77df] |= 2;
      }
    }
  }
  ((char *)(*(EpisodeCheckGame **)&Game_))[3] = 1;
  if (((char *)WORLD) != 0 && *(i32 *)(((char *)WORLD) + 0x12c) != 0 &&
      (*(u32 *)(*(char **)(((char *)WORLD) + 0x12c) + 0x64) & 0x1000000) != 0) {
    ((void (*)(char *))Unk_00496420)(((char *)WORLD));
  }
  ReCalculateCompletionPoints();
}

// TCS layout, from saga-pc legoapi/legoapi_types.h

void NuLightSpeedBlurOldCameraPos(struct numtx_s *camera);

extern i16 id_PENGUIN_BOMB;
// GLOBAL: LEGOBATMAN 0x009ca904
extern i32 g_unk009ca904;
// GLOBAL: LEGOBATMAN 0x009363d4
extern i16 id_GLIDEPACK;
// An entry of the table Unk_InitItemTable works on.
// GLOBAL: LEGOBATMAN 0x00936eb0
extern EXTRAMODEL g_unk00936eb0[7];
// GLOBAL: LEGOBATMAN 0x009373cc
extern Unk5a64b0Block g_unk009373cc;
// GLOBAL: LEGOBATMAN 0x00937608
extern Unk00937608Item g_unk00937608[10];
// GLOBAL: LEGOBATMAN 0x00937928
extern Unk004e59a0Ent g_unk00937928[55];
// GLOBAL: LEGOBATMAN 0x00937bbc
extern i16 *g_unk00937bbc[8];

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

extern struct EPISODESAVE_s *EpisodeSave;

// from saga-pc legogame/game.cpp
// FUNCTION: LEGOBATMAN 0x00436db0
void Episodes_CompleteAllSuperStories(void) {
  i32 i;

  if (EpisodeSave != NULL) {
    for (i = 0; i < EPISODECOUNT; i++) {
      EpisodeSave[i].superstory_complete = 1;
      if (EpisodeSave[i].superstory_score_target == 0) {
        EpisodeSave[i].superstory_score_target = 1234560;
      }
      if (EpisodeSave[i].superstory_time_limit <= 0.0f) {
        EpisodeSave[i].superstory_time_limit = 3598.76f;
      }
    }
    ReCalculateCompletionPoints();
  }
}

struct SplashWorldView;
struct BLOWUPOBJ_s {
  char pad0[0x54];
  struct {
    char pad0[0x3c];
    f32 model_scale;
  } *character_data;
  char pad58[0xa8 - 0x58];
  f32 origin_scale;
  char padac[0x152c - 0xac];
  f32 collision_scale;
  char pad1530[0x1560 - 0x1530];
  f32 collision_scale_override;
};
struct AIPATHINFO;
struct Unk009cac90Area;
// GLOBAL: LEGOBATMAN 0x009ca8e4
extern Unk009cac90Area *g_unk009ca8e4;
struct NURAND_s;
extern NURAND_s GAMERAND;
extern nuvec_s v010;
u16 GetGenericGoon(i32 second, i32 random);
i32 ReleaseHearts(void);
float NuFloatRand(struct NURAND *rand);
GameObject_s *
AddDynamicCreature(i32 model, NUVEC *position, i32 angle, char *script_name,
                   struct AIPATHINFO_s *path_info_, struct DynGroup *group,
                   i32 set_on_surface, struct nugspline_s *spline,
                   NUVEC *spline_offset, i32 spline_mode, i32 creature_set,
                   struct PLAYERITEMTYPE_s *item);
void AddPickups(i32 coins, i32 hearts, i32 torpedoes, i32 powerups,
                nuvec_s *position, nuvec_s *direction, f32 unused,
                i32 player_id, f32 speed, f32 lifetime, GameObject_s *owner,
                i32 random_types, i32 panel);

// FUNCTION: LEGOBATMAN 0x00436e50
// from saga-pc legogame/game.cpp
void GizmoBlowupCreateStuff(GIZMOBLOWUP_s *blowup) {
  i32 coins;
  nuvec_s direction;
  char script[32] = "GoonBox";
  i32 model = ((i16 (*)(i32, i32))GetGenericGoon)(0, 0);
  f32 choice;
  i32 i;
  i32 count;
  if (*(i32 *)((char *)WORLD + 0x130) == (i32)g_unk009ca8e4) {
    NuStrCpy(script, "PenguinBox");
    model = id_PENGUIN_BOMB;
  }
  choice = qrand() * (1.0f / 65535.0f) * 100.0f;
  if (choice < 50.0f) {
    coins =
        ((i32)(NuFloatRand((struct NURAND *)&GAMERAND) * 1000.0f) / 100) * 100;
    if (coins < 100) {
      coins = 100;
    }
    direction = v010;
    NuVecRotateX(&direction, &direction, blowup->pickup_x_rotation);
    NuVecRotateY(&direction, &direction, blowup->pickup_y_rotation);
    AddPickups(coins, ReleaseHearts(), 0, 0, &blowup->mid_position, &direction,
               0.0f, -1, 1.5f, 2000000.0f, NULL, 1, 1);
    return;
  }
  choice -= 50.0f;
  if (choice < 50.0f) {
    count = 1 - (i32)(NuFloatRand((struct NURAND *)&GAMERAND) * -3.0f);
    for (i = 0; i < count; ++i) {
      u16 angle = (u16)(NuFloatRand((struct NURAND *)&GAMERAND) * 65536.0f);
      BLOWUPOBJ_s *object = (BLOWUPOBJ_s *)AddDynamicCreature(
          model, &blowup->mid_position, angle, script, NULL, NULL, 1, NULL,
          NULL, 0, -1, NULL);
      if (object != NULL) {
        object->collision_scale_override = 0.0f;
        object->collision_scale = 0.0f;
        object->origin_scale = 0.0f * object->character_data->model_scale;
      } else {
        coins =
            ((i32)(NuFloatRand((struct NURAND *)&GAMERAND) * 1000.0f) / 100) *
            100;
        if (coins < 100) {
          coins = 100;
        }
        direction = v010;
        NuVecRotateX(&direction, &direction, blowup->pickup_x_rotation);
        NuVecRotateY(&direction, &direction, blowup->pickup_y_rotation);
        AddPickups(coins, ReleaseHearts(), 0, 0, &blowup->mid_position,
                   &direction, 0.0f, -1, 1.5f, 2000000.0f, NULL, 1, 1);
      }
    }
    return;
  }
  choice -= 50.0f;
  if (choice < 0.0f) {
    return;
  }
  coins =
      ((i32)(NuFloatRand((struct NURAND *)&GAMERAND) * 1000.0f) / 100) * 100;
  if (coins < 100) {
    coins = 100;
  }
  direction = v010;
  NuVecRotateX(&direction, &direction, blowup->pickup_x_rotation);
  NuVecRotateY(&direction, &direction, blowup->pickup_y_rotation);
  AddPickups(coins, ReleaseHearts(), 0, 0, &blowup->mid_position, &direction,
             0.0f, -1, 1.5f, 2000000.0f, NULL, 1, 1);
}

// FUNCTION: LEGOBATMAN 0x00437280
void FUN_00437280() { g_unk009c5a64 = 0; }

// FUNCTION: LEGOBATMAN 0x00437290
i32 Unk_00437290(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x004372a0
i32 Unk_004372a0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x004372b0
i32 Unk_004372b0(void) { return 0; }
struct DynPathInfo;
struct DynGroup;
struct PLAYERITEMTYPE_s;
char *NuSpecialGetName(nuhspecial_s *sp);
extern i32 netclient;
// GLOBAL: LEGOBATMAN 0x009c5b58
extern u8 aicreature_sets_alive[16];
// GLOBAL: LEGOBATMAN 0x0093646c
extern i16 id_RAT;

// FUNCTION: LEGOBATMAN 0x004372c0
void GameBlowUpBlownUpFn_Batman(GIZMOBLOWUP_s *blowup) {
  if (blowup != 0 && *(char **)((char *)blowup + 0xb0) != 0) {
    i32 area = *(i32 *)((char *)WORLD + 0x130);
    if (area != 0 && netclient == 0 &&
        (((i32)g_unk009ca8e4 != 0 && area == (i32)g_unk009ca8e4) ||
         (g_unk009ca904 != 0 && area == g_unk009ca904)) &&
        aicreature_sets_alive[15] < 5 &&
        (f64)qrand() * (f64)(1.0f / 65535.0f) < 16384.0) {
      char *name = NuSpecialGetName(
          (nuhspecial_s *)(*(char **)((char *)blowup + 0xb0) + 0x30));
      if (name != 0 && NuStrIStr(name, "bin") != 0) {
        AddDynamicCreature(id_RAT, (nuvec_s *)((char *)blowup + 0x30), 0, "rat",
                           0, 0, 1, 0, 0, 0, 0x10, 0);
      }
    }
  }
}

i32 GetSfxId(const char *name);

// from saga-pc legogame/game.cpp
// FUNCTION: LEGOBATMAN 0x004373d0
void GizObstacle_SetDefaultSFXFn_BATMAN(void *world, GIZOBSTACLE_s *obstacle) {
  if (obstacle->mode == 2 && obstacle->trigger_radius < 0.25f) {
    obstacle->sfx[0] = (i16)GetSfxId("SwPPad");
  }
}

// from saga-pc legogame/game.cpp
// FUNCTION: LEGOBATMAN 0x00437420
void SpeedBlur_Update(void) {
  static NUMTX cameraMtxs[2];
  static i32 lastCameraMtx = -1;
  if (lastCameraMtx < 0) {
    cameraMtxs[0] = cameraMtxs[1] = GameCam->render_mtx;
    lastCameraMtx = 0;
  }
  NuLightSpeedBlurOldCameraPos(&cameraMtxs[lastCameraMtx]);
  lastCameraMtx = 1 - lastCameraMtx;
  cameraMtxs[lastCameraMtx] = GameCam->render_mtx;
}
// FUNCTION: LEGOBATMAN 0x004374c0
void Unk004374c0(struct World004afd60 *world) {}

struct Unk00acad34;

// FUNCTION: LEGOBATMAN 0x004374d0
i32 Unk_004374d0(void) { return (i32)g_obj00acad30.chars; }

struct AreaView004374e0 {
  u8 pad0[0x7c];
  u32 flags; // 0x7c
};

struct WorldView004374e0 {
  u8 pad0[0x130];
  AreaView004374e0 *area; // 0x130
  u8 pad134[0x13c - 0x134];
  PARTDEBRISSYS *part_debris_sys; // 0x13c
};

struct BuildItView004374e0 {
  u8 pad0[0x34];
  NUVEC position; // 0x34
};
// GLOBAL: LEGOBATMAN 0x009cdaa0
extern i16 g_unk009cdaa0;

void ReCalculateCompletionPoints();
void FUN_00434da0();
void AddFancyMessageRGB(char *text, f32 x, f32 y, f32 scale, f32 duration,
                        i32 message_id, u8 red, u8 green, u8 blue);
void AddPartDebris(PARTDEBRISSYS *sys, i32 index, NUVEC *position);

// Hub build-it finish callback (saga-pc GizBuildIt_FinishFn_Game).
// FUNCTION: LEGOBATMAN 0x004374e0
static void FUN_004374e0(void *buildit) {
  if (((WorldView004374e0 *)WORLD)->area != NULL &&
      (((WorldView004374e0 *)WORLD)->area->flags & 0x40) != 0 &&
      buildit == g_unk009c9fc0[0] && (*((u8 *)Game_ + 0x7bd8) & 0x80) == 0) {
    AddFancyMessageRGB(TTab[g_unk009cdaa0], 0.0f, 0.0f, 0.6f, 1.25f, 1, 255, 0,
                       0);
    FUN_00434da0();
    ReCalculateCompletionPoints();
    AddPartDebris(((WorldView004374e0 *)WORLD)->part_debris_sys, 2,
                  &((BuildItView004374e0 *)g_unk009c9fc0[0])->position);
  }
}

void FUN_00611730();

// FUNCTION: LEGOBATMAN 0x004375c0
static void FUN_004375c0() {
  if ((i32)g_obj00acad30.chars != 0) {
    FUN_00611730();
  }
}

// only the fields this file uses
struct LEVELDATA {
  u8 pad00[0x60];
  i16 title_text_id; // 0x60
  u8 pad62[2];
  u32 flags; // 0x64
  u8 pad68[0xaa - 0x68];
  i8 episode;    // 0xaa
  i8 area_index; // 0xab
  u8 padac[0xd8 - 0xac];
  u8 area_level_index; // 0xd8
  u8 padd9[0xdd - 0xd9];
  u8 reflection_range; // 0xdd
  u8 raycast_step;     // 0xde
  u8 paddf[0x150 - 0xdf];
};
struct DETONATOR_s;
// as in gameapi/gamemessages_unk.cpp, with the -1 fields signed
typedef struct DETONATORTYPE_s {
  f32 f00;
  f32 f04;
  i16 u08;
  i16 u0a;
  i16 light; // 0x0c
  i16 u0e;
  nuvec_s v10;
  i16 pad1c;
  i16 u1e;
  i16 u20;
  i16 u22;
  i16 u24;
  i16 u26;
  i16 u28;
  i16 u2a;
  char name[0x10]; // 0x2c
  void *callback;  // 0x3c
} DETONATORTYPE;
struct CHEATENTRY {
  CHEAT_s *cheat;
  u8 pad04[0x1c - 4];
};
struct CHEATSYSTEM_s {
  CHEATENTRY *entries;
  i32 count;
};
typedef struct HUBAREAINFO_s HUBAREAINFO;
typedef struct HUBEPISODEINFO_s HUBEPISODEINFO;
struct SHARDSYS_s;
struct TRANSFORM_TYPE_s;
struct TORPEDO_TYPE_s;

void Unk_004e59a0(struct Unk004e59a0Ent *e);
i32 FindEpisodeOfLevel(i32 level, i32 *level_index_out);
void Unk_SetPair_0060d0f0(i32 a, i32 b);
void FUN_005fc400(VARIPTR *cursor, VARIPTR end);
void Unk_InitItemTable(char *items, i32 count);
void Collection_Configure(char *file, VARIPTR *buffer, VARIPTR *end);
void LoadGameAudioSfx(char *filename, i32 a, i32 b);
void FUN_005a64b0(struct Unk5a64b0Block *b);
void HubAreaInfo_Set(HUBAREAINFO *info);
void HubEpisodeInfo_Set(HUBEPISODEINFO *info);
void ShardSys_Init(SHARDSYS_s *sys);
void DetonatorSys_Init(int count, int a, int b, int c, int d, VARIPTR *buf,
                       VARIPTR end);
void DetonatorSys_RegisterCallbacks(void (*callback)(DETONATOR_s *, float &));
u16 DetonatorSys_RegisterType(DETONATORTYPE *type);
void RegisterTransformTypes(TRANSFORM_TYPE_s *types, i32 count);
void RegisterTorpedoTypes(TORPEDO_TYPE_s *types, i32 count);
void FUN_0050a950(DETONATOR_s *obj_, f32 *out);
f32 SeekValF(f32 current, f32 target, f32 rate);
i32 NearbyPlayerCheck_00432eb0(void);
extern "C" i32 Hub_PanelBusy(void);
i32 GetRandomCoinType(void);
i32 Unk_00434040(struct Unk434040Obj *obj);
i32 Unk_00432e50(void);
i32 Unk_005d7750(GameObject_s *);
i32 FUN_004b8610(JObj *);
void FUN_00432860(struct Unk00432860Obj *obj);
void CreditsGetUnk004ab9e0(char *, i32 *);
void FUN_004aba20(WORLDINFO_s *);
i32 Unk_004340d0(struct Unk432480Obj *obj);
i32 FUN_00434000(struct Unk434000Obj *obj);
void Unk_004321c0(void);
void GizmoBlowup_TransformDraw_Game(GIZMOBLOWUP_s *);
i32 Unk_004332f0(void);
void Unk_004321d0(struct Unk4321d0Obj *obj, i32 n);
i32 Unk_00432200(struct Unk432200Obj *obj);
i32 Unk_00432230(struct Unk432230Obj *obj, struct Unk4321d0Obj *other);
i32 Unk_00432280(void);
u32 FUN_00432290(struct Unk432290Obj *obj);
i32 Unk_004322d0(struct Unk4322d0Obj *obj);
i32 FUN_00432310(i32, char **);
i32 FUN_00432330(struct Unk432290Obj *obj);
void GameObject_Release_00432420(GameObject_s *, i32);
void FUN_00432780(struct Unk432480Obj *obj);
void FUN_004e2810(u8 *, u8 *, u8 *);
void FUN_004e29d0(struct Unk_004e29d0_Obj *obj);
void FUN_004e2b10(char *, numtx_s *, char *, f32);
void FUN_004e3060(char *, char *, char *, char *, f32, char *, u32);
i32 Unk_ReturnZero_004e3370(void);
i32 Unk_004e3380(void);
i32 Unk_00433880(void *, f32 *);
i32 GizBuildit_AutoBuildPos_Game(void *, nuvec_s *, nuvec_s *, u16 *);
struct GIZBUILDIT_s;
void Attracto_SetBuildItStepTime(GIZBUILDIT_s *);
i32 Unk_00432810(void *context, struct Unk40c550Obj *obj, i32 a);
i32 Unk_00432840(char *);
i32 Unk_00432850(char *);
i32 Unk_GetDefaultSfx(struct Unk432380Obj *obj, i32 sfx);
i32 Unk_004323f0(struct Unk432200Obj *obj);
void FUN_00432ea0(void);
i32 FUN_00432f70(struct Unk432f70BuildIt *input);
u8 Unk_00433110(void);
void FUN_00432ff0(f32 *);
void Unk_00433120(void);
i32 Unk_00433130(void);
i32 FUN_00433150(void);
i32 Unk_004332c0(void);
i32 Unk_004332d0(void);
i32 Unk_00433570(void);
i32 Unk_004332e0(void);
i32 Unk_00433300(void);
void FUN_00433310(struct Unk433310Obj *obj);
f32 Unk_00433420(void);
i32 Unk_00433460(void *, f32 *);
void FUN_004334d0(i16 *);
char *Unk_004335a0(char *);
void Unk_004335d0(void);
void Unk_004335e0(void);
i32 Unk_00433850(void);
void FUN_00433c40(char *);
i32 FUN_004329d0(struct Unk432c60Obj *obj, i32 reverse, i32 playSfx);
void FUN_00432c60(struct Unk432c60Obj *obj, i32 flag);
struct AnimSfxObj;
void AnimSfxPlay_00432df0(AnimSfxObj *, void *);
i32 Unk_004334c0(void);
void FUN_00433e00(char *);
void FUN_0040f1e0(void *);
i32 FUN_0040e790(char *);
i32 Unk_0040f840(struct Unk40f840Obj *obj);
void *FUN_00433f50(struct Unk433f50Obj *obj);
i32 Unk_00433870(void);
i32 Unk_00433860(void);
struct nufpar_s;
void FUN_004159b0(nufpar_s *, void *);
void FUN_0048de90(i32, u8 *);
void FUN_0048ee10(u8 *, i32, i32, f32, f32, f32);
i32 Unk_00433de0(void);
i32 Unk_00433df0(void);
void FUN_0050bc50(struct Unk0050bc50Obj *p);

// GLOBAL: LEGOBATMAN 0x00aca554
extern AREADATA *ADataList;
extern LEVELDATA_s *LDataList;
// GLOBAL: LEGOBATMAN 0x00ab08b4
extern i32
    CompletionPointInfo[7]; // the points behind COMPLETIONPOINTS, by kind
// GLOBAL: LEGOBATMAN 0x00a958a4
union variptr_u;
extern variptr_u permbuffer_ptr;
// GLOBAL: LEGOBATMAN 0x00a958a8
extern variptr_u permbuffer_end;

struct EXTRAMODEL_s;
// GLOBAL: LEGOBATMAN 0x009363ac
extern EXTRAMODEL_s *g_unk009363ac;
// GLOBAL: LEGOBATMAN 0x00936e34
extern i32 g_unk00936e34;
// GLOBAL: LEGOBATMAN 0x0093f57c
extern i32 Arcade_TextCrawlID;
// GLOBAL: LEGOBATMAN 0x0093f580
extern i32 Arcade_TextCrawlParagraphs;
// GLOBAL: LEGOBATMAN 0x00943804
extern f32 HudScoreScale;
// GLOBAL: LEGOBATMAN 0x0095f628
extern i32 g_unk0095f628;
// GLOBAL: LEGOBATMAN 0x0095f62c
extern i32 g_unk0095f62c;
// GLOBAL: LEGOBATMAN 0x0095f728
extern u32 g_unk0095f728;
// GLOBAL: LEGOBATMAN 0x0095fc20
extern i32 g_unk0095fc20;
// GLOBAL: LEGOBATMAN 0x0095fe54
extern i32 LEGOTHINGSSCENE_TER_SPINBASE;
// GLOBAL: LEGOBATMAN 0x0095fe58
extern i32 LEGOTHINGSSCENE_TER_SPINARM;
// GLOBAL: LEGOBATMAN 0x0095fe5c
extern i16 GizSpinnerGDeb_Fail[3];
// GLOBAL: LEGOBATMAN 0x0096004c
extern i32 g_unk0096004c;
// GLOBAL: LEGOBATMAN 0x00960474
extern i32 g_unk00960474;
// GLOBAL: LEGOBATMAN 0x0096047c
extern i32 g_unk0096047c;
// GLOBAL: LEGOBATMAN 0x00960480
extern i32 g_unk00960480;
// GLOBAL: LEGOBATMAN 0x00960484
extern i32 g_unk00960484;
// GLOBAL: LEGOBATMAN 0x00960488
extern i32 g_unk00960488;
// GLOBAL: LEGOBATMAN 0x0096048c
extern i32 g_unk0096048c;
// GLOBAL: LEGOBATMAN 0x00960490
extern i32 g_unk00960490;
// GLOBAL: LEGOBATMAN 0x00960494
extern i32 g_unk00960494;
// GLOBAL: LEGOBATMAN 0x00960498
extern i32 g_unk00960498;
// GLOBAL: LEGOBATMAN 0x009604a0
extern i32 g_unk009604a0;
// GLOBAL: LEGOBATMAN 0x009604a8
extern i32 g_unk009604a8;
// GLOBAL: LEGOBATMAN 0x009604ac
extern i32 g_unk009604ac;
// GLOBAL: LEGOBATMAN 0x009604b0
extern i32 g_unk009604b0;
// GLOBAL: LEGOBATMAN 0x009604b4
extern i32 g_unk009604b4;
// GLOBAL: LEGOBATMAN 0x009604b8
extern i32 g_unk009604b8;
// GLOBAL: LEGOBATMAN 0x009604bc
extern i32 g_unk009604bc;
// GLOBAL: LEGOBATMAN 0x009604c0
extern i32 g_unk009604c0;
// GLOBAL: LEGOBATMAN 0x009604c4
extern i32 g_unk009604c4;
// GLOBAL: LEGOBATMAN 0x009604c8
extern i32 g_unk009604c8;
// GLOBAL: LEGOBATMAN 0x009604cc
extern i32 g_unk009604cc;
// GLOBAL: LEGOBATMAN 0x009604d0
extern i32 LEGOCONTEXT_WEAPONIN;
// GLOBAL: LEGOBATMAN 0x009604d4
extern i32 LEGOCONTEXT_WEAPONOUT;
// GLOBAL: LEGOBATMAN 0x009604d8
extern i32 g_unk009604d8;
// GLOBAL: LEGOBATMAN 0x009604dc
extern i32 g_unk009604dc;
// GLOBAL: LEGOBATMAN 0x009604e0
extern i32 g_unk009604e0;
// GLOBAL: LEGOBATMAN 0x009604e4
extern i32 g_unk009604e4;
// GLOBAL: LEGOBATMAN 0x009604e8
extern i32 g_unk009604e8;
// GLOBAL: LEGOBATMAN 0x009604ec
extern i32 g_unk009604ec;
// GLOBAL: LEGOBATMAN 0x009604f0
extern i32 g_unk009604f0;
// GLOBAL: LEGOBATMAN 0x009604f4
extern i32 g_unk009604f4;
// GLOBAL: LEGOBATMAN 0x009604f8
extern i32 g_unk009604f8;
// GLOBAL: LEGOBATMAN 0x009604fc
extern i32 LEGOCONTEXT_SUPERCARRY;
// GLOBAL: LEGOBATMAN 0x00960500
extern i32 g_unk00960500;
// GLOBAL: LEGOBATMAN 0x00960504
extern i32 g_unk00960504;
// GLOBAL: LEGOBATMAN 0x00960508
extern i32 g_unk00960508;
// GLOBAL: LEGOBATMAN 0x0096050c
extern i32 g_unk0096050c;
// GLOBAL: LEGOBATMAN 0x00960510
extern i32 g_unk00960510;
// GLOBAL: LEGOBATMAN 0x00960514
extern i32 g_unk00960514;
// GLOBAL: LEGOBATMAN 0x00960518
extern i32 g_unk00960518;
// GLOBAL: LEGOBATMAN 0x0096051c
extern i32 g_unk0096051c;
// GLOBAL: LEGOBATMAN 0x00960520
extern i32 g_unk00960520;
// GLOBAL: LEGOBATMAN 0x00960524
extern i32 g_unk00960524;
// GLOBAL: LEGOBATMAN 0x00960528
extern i32 LEGOCONTEXT_SPECIALMOVE;
// GLOBAL: LEGOBATMAN 0x00960530
extern i32 g_unk00960530;
// GLOBAL: LEGOBATMAN 0x00960534
extern i32 g_unk00960534;
// GLOBAL: LEGOBATMAN 0x00960538
extern i32 g_unk00960538;
// GLOBAL: LEGOBATMAN 0x0096053c
extern i32 g_unk0096053c;
// GLOBAL: LEGOBATMAN 0x00960540
extern i32 g_unk00960540;
// GLOBAL: LEGOBATMAN 0x00960544
extern i32 g_unk00960544;
// GLOBAL: LEGOBATMAN 0x0096054c
extern i32 g_unk0096054c;
// GLOBAL: LEGOBATMAN 0x00960550
extern i32 g_unk00960550;
// GLOBAL: LEGOBATMAN 0x00960554
extern i32 g_unk00960554;
// GLOBAL: LEGOBATMAN 0x0096055c
extern i32 g_unk0096055c;
// GLOBAL: LEGOBATMAN 0x00960560
extern i32 g_unk00960560;
// GLOBAL: LEGOBATMAN 0x00960564
extern i32 g_unk00960564;
// GLOBAL: LEGOBATMAN 0x00960568
extern i32 g_unk00960568;
// GLOBAL: LEGOBATMAN 0x0096056c
extern i32 g_unk0096056c;
// GLOBAL: LEGOBATMAN 0x00960570
extern i32 g_unk00960570;
// GLOBAL: LEGOBATMAN 0x00960574
extern i32 g_unk00960574;
// GLOBAL: LEGOBATMAN 0x00960578
extern i32 g_unk00960578;
// GLOBAL: LEGOBATMAN 0x0096057c
extern i32 g_unk0096057c;
// GLOBAL: LEGOBATMAN 0x00960580
extern i32 g_unk00960580;
// GLOBAL: LEGOBATMAN 0x00960584
extern i32 g_unk00960584;
// GLOBAL: LEGOBATMAN 0x00960588
extern i32 g_unk00960588;
// GLOBAL: LEGOBATMAN 0x0096058c
extern i32 g_unk0096058c;
// GLOBAL: LEGOBATMAN 0x00960590
extern i32 g_unk00960590;
// GLOBAL: LEGOBATMAN 0x00960594
extern i32 g_unk00960594;
// GLOBAL: LEGOBATMAN 0x00960598
extern i32 g_unk00960598;
// GLOBAL: LEGOBATMAN 0x0096059c
extern i32 g_unk0096059c;
// GLOBAL: LEGOBATMAN 0x009605a0
extern i32 g_unk009605a0;
// GLOBAL: LEGOBATMAN 0x009605a4
extern i32 g_unk009605a4;
// GLOBAL: LEGOBATMAN 0x009605a8
extern i32 g_unk009605a8;
// GLOBAL: LEGOBATMAN 0x009605ac
extern i32 g_unk009605ac;
// GLOBAL: LEGOBATMAN 0x009605b0
extern i32 g_unk009605b0;
// GLOBAL: LEGOBATMAN 0x009605b4
extern i32 g_unk009605b4;
// GLOBAL: LEGOBATMAN 0x009605b8
extern i32 g_unk009605b8;
// GLOBAL: LEGOBATMAN 0x009605bc
extern i32 g_unk009605bc;
// GLOBAL: LEGOBATMAN 0x009605c0
extern i32 g_unk009605c0;
// GLOBAL: LEGOBATMAN 0x00960674
extern i32 g_unk00960674;
// GLOBAL: LEGOBATMAN 0x00960678
extern i32 g_unk00960678;
// GLOBAL: LEGOBATMAN 0x00960a28
extern i32 g_unk00960a28;
// GLOBAL: LEGOBATMAN 0x00960a2c
extern i16 g_unk00960a2c[];
// GLOBAL: LEGOBATMAN 0x00960b00
extern i32 g_unk00960b00;
// GLOBAL: LEGOBATMAN 0x00960b04
extern i32 g_unk00960b04;
// GLOBAL: LEGOBATMAN 0x00960b08
extern i32 g_unk00960b08;
// GLOBAL: LEGOBATMAN 0x00960b0c
extern i32 g_unk00960b0c;
// GLOBAL: LEGOBATMAN 0x00960b10
extern i32 g_unk00960b10;
// GLOBAL: LEGOBATMAN 0x00960be4
extern f32 g_unk00960be4;
extern struct ADDGAMEMSG_s AddGameMsg_Default;
// GLOBAL: LEGOBATMAN 0x00960da4
extern i32 g_unk00960da4;
// GLOBAL: LEGOBATMAN 0x00960e04
extern i32 g_unk00960e04;
// GLOBAL: LEGOBATMAN 0x00961228
extern i32 g_unk00961228;
// GLOBAL: LEGOBATMAN 0x00961664
extern i32 g_unk00961664;
// GLOBAL: LEGOBATMAN 0x009618a4
extern i16 ClimbDefault;
// GLOBAL: LEGOBATMAN 0x009618a8
extern i16 ClimbAlt;
// GLOBAL: LEGOBATMAN 0x009618ac
extern i16 g_unk009618ac;
// GLOBAL: LEGOBATMAN 0x009618b0
extern i16 g_unk009618b0;
// GLOBAL: LEGOBATMAN 0x009618b4
extern i16 g_unk009618b4;
// GLOBAL: LEGOBATMAN 0x009618b8
extern i16 g_unk009618b8;
// GLOBAL: LEGOBATMAN 0x009618bc
extern i16 g_unk009618bc;
// GLOBAL: LEGOBATMAN 0x009618c0
extern i16 g_unk009618c0;
// GLOBAL: LEGOBATMAN 0x009618c4
extern i16 g_unk009618c4;
// GLOBAL: LEGOBATMAN 0x009618c8
extern i16 g_unk009618c8;
// GLOBAL: LEGOBATMAN 0x009618cc
extern i16 g_unk009618cc;
// GLOBAL: LEGOBATMAN 0x009618d4
extern i16 g_unk009618d4;
// GLOBAL: LEGOBATMAN 0x009618d8
extern i16 g_unk009618d8;
// GLOBAL: LEGOBATMAN 0x009618dc
extern i16 g_unk009618dc;
// GLOBAL: LEGOBATMAN 0x009618e0
extern i16 g_unk009618e0;
// GLOBAL: LEGOBATMAN 0x009618e4
extern i16 g_unk009618e4;
// GLOBAL: LEGOBATMAN 0x009618e8
extern i16 g_unk009618e8;
// GLOBAL: LEGOBATMAN 0x009618ec
extern i16 g_unk009618ec;
// GLOBAL: LEGOBATMAN 0x009618f0
extern i16 g_unk009618f0;
// GLOBAL: LEGOBATMAN 0x009618f4
extern i16 g_unk009618f4;
// GLOBAL: LEGOBATMAN 0x009618f8
extern i16 g_unk009618f8;
// GLOBAL: LEGOBATMAN 0x009618fc
extern i16 g_unk009618fc;
// GLOBAL: LEGOBATMAN 0x00961900
extern i16 g_unk00961900;
// GLOBAL: LEGOBATMAN 0x00961904
extern i16 g_unk00961904;
// GLOBAL: LEGOBATMAN 0x00961908
extern i16 g_unk00961908;
// GLOBAL: LEGOBATMAN 0x0096190c
extern i16 g_unk0096190c;
// GLOBAL: LEGOBATMAN 0x00961910
extern i16 g_unk00961910;
// GLOBAL: LEGOBATMAN 0x00961914
extern i16 g_unk00961914;
// GLOBAL: LEGOBATMAN 0x00961918
extern i16 g_unk00961918;
// GLOBAL: LEGOBATMAN 0x0096191c
extern i16 g_unk0096191c;
// GLOBAL: LEGOBATMAN 0x00961920
extern i16 g_unk00961920;
// GLOBAL: LEGOBATMAN 0x00961924
extern i16 g_unk00961924;
// GLOBAL: LEGOBATMAN 0x00961928
extern i16 g_unk00961928;
// GLOBAL: LEGOBATMAN 0x0096192c
extern i16 g_unk0096192c;
// GLOBAL: LEGOBATMAN 0x00961930
extern i16 g_unk00961930;
// GLOBAL: LEGOBATMAN 0x00961934
extern i16 g_unk00961934;
// GLOBAL: LEGOBATMAN 0x00961938
extern i16 g_unk00961938;
// GLOBAL: LEGOBATMAN 0x0096193c
extern i16 g_unk0096193c;
// GLOBAL: LEGOBATMAN 0x00961940
extern i16 g_unk00961940;
// GLOBAL: LEGOBATMAN 0x00961944
extern i16 g_unk00961944;
// GLOBAL: LEGOBATMAN 0x00961948
extern i16 g_unk00961948;
// GLOBAL: LEGOBATMAN 0x0096194c
extern i16 g_unk0096194c;
// GLOBAL: LEGOBATMAN 0x00961950
extern i16 g_unk00961950;
// GLOBAL: LEGOBATMAN 0x00961954
extern i16 g_unk00961954;
// GLOBAL: LEGOBATMAN 0x00961958
extern i16 g_unk00961958;
// GLOBAL: LEGOBATMAN 0x0096195c
extern u16 g_unk0096195c;
// GLOBAL: LEGOBATMAN 0x00961960
extern i16 g_unk00961960;
// GLOBAL: LEGOBATMAN 0x00961964
extern i16 g_unk00961964;
// GLOBAL: LEGOBATMAN 0x00961968
extern i16 g_unk00961968;
// GLOBAL: LEGOBATMAN 0x0096196c
extern i16 g_unk0096196c;
// GLOBAL: LEGOBATMAN 0x00961970
extern i16 g_unk00961970;
// GLOBAL: LEGOBATMAN 0x00961974
extern i16 g_unk00961974;
// GLOBAL: LEGOBATMAN 0x00961978
extern i16 g_unk00961978;
// GLOBAL: LEGOBATMAN 0x0096197c
extern i16 g_unk0096197c;
// GLOBAL: LEGOBATMAN 0x00961980
extern i16 LEGOACT_SUPERCARRY_IDLE;
// GLOBAL: LEGOBATMAN 0x00961984
extern i16 LEGOACT_SUPERCARRY_WALK;
// GLOBAL: LEGOBATMAN 0x00961988
extern i16 LEGOACT_SUPERCARRY_THROW;
// GLOBAL: LEGOBATMAN 0x0096198c
extern i16 LEGOACT_SUPERCARRY_PUTDOWN;
// GLOBAL: LEGOBATMAN 0x00961990
extern i16 LEGOACT_SUPERCARRY_BASH;
// GLOBAL: LEGOBATMAN 0x00961994
extern i16 LEGOACT_SUPERCARRY_JUMP;
// GLOBAL: LEGOBATMAN 0x00961998
extern i16 LEGOACT_SUPERCARRY_LAND;
// GLOBAL: LEGOBATMAN 0x0096199c
extern i16 g_unk0096199c;
// GLOBAL: LEGOBATMAN 0x009619a0
extern i16 LEGOACT_SUPERCARRY_FALLLAND;
// GLOBAL: LEGOBATMAN 0x009619a4
extern i16 ClimbOverride;
// GLOBAL: LEGOBATMAN 0x009619a8
extern i16 g_unk009619a8;
// GLOBAL: LEGOBATMAN 0x009619ac
extern i16 g_unk009619ac;
// GLOBAL: LEGOBATMAN 0x009619b0
extern i16 g_unk009619b0;
// GLOBAL: LEGOBATMAN 0x009619b4
extern i16 g_unk009619b4;
// GLOBAL: LEGOBATMAN 0x009619b8
extern i16 g_unk009619b8;
// GLOBAL: LEGOBATMAN 0x009619bc
extern i16 g_unk009619bc;
// GLOBAL: LEGOBATMAN 0x009619c0
extern i16 g_unk009619c0;
// GLOBAL: LEGOBATMAN 0x009619c4
extern i16 g_unk009619c4;
// GLOBAL: LEGOBATMAN 0x009619c8
extern i16 g_unk009619c8;
// GLOBAL: LEGOBATMAN 0x009619cc
extern i16 g_unk009619cc;
// GLOBAL: LEGOBATMAN 0x009619d0
extern i16 g_unk009619d0;
// GLOBAL: LEGOBATMAN 0x009619d4
extern i16 g_unk009619d4;
// GLOBAL: LEGOBATMAN 0x009619d8
extern i16 g_unk009619d8;
// GLOBAL: LEGOBATMAN 0x009619dc
extern i16 g_unk009619dc;
// GLOBAL: LEGOBATMAN 0x009619e0
extern i16 g_unk009619e0;
// GLOBAL: LEGOBATMAN 0x009619e4
extern i16 g_unk009619e4;
// GLOBAL: LEGOBATMAN 0x009619e8
extern i16 g_unk009619e8;
// GLOBAL: LEGOBATMAN 0x009619ec
extern i16 g_unk009619ec;
// GLOBAL: LEGOBATMAN 0x009619f4
extern i16 g_unk009619f4;
// GLOBAL: LEGOBATMAN 0x009619fc
extern i16 g_unk009619fc;
// GLOBAL: LEGOBATMAN 0x00961a04
extern i16 g_unk00961a04;
// GLOBAL: LEGOBATMAN 0x00961a40
extern i16 g_unk00961a40;
// GLOBAL: LEGOBATMAN 0x00961a44
extern i16 g_unk00961a44;
// GLOBAL: LEGOBATMAN 0x00961a48
extern i16 g_unk00961a48;
// GLOBAL: LEGOBATMAN 0x00961a4c
extern i16 g_unk00961a4c;
// GLOBAL: LEGOBATMAN 0x00961a50
extern i16 g_unk00961a50;
// GLOBAL: LEGOBATMAN 0x00961a54
extern i16 g_unk00961a54;
// GLOBAL: LEGOBATMAN 0x00961a58
extern i16 g_unk00961a58;
// GLOBAL: LEGOBATMAN 0x00961a5c
extern i16 g_unk00961a5c;
// GLOBAL: LEGOBATMAN 0x00961a60
extern i16 g_unk00961a60;
// GLOBAL: LEGOBATMAN 0x00961a7c
extern i16 g_unk00961a7c;
// GLOBAL: LEGOBATMAN 0x00961a80
extern i16 g_unk00961a80;
// GLOBAL: LEGOBATMAN 0x00961a84
extern i16 g_unk00961a84;
// GLOBAL: LEGOBATMAN 0x00961a88
extern i16 g_unk00961a88;
// GLOBAL: LEGOBATMAN 0x00961a8c
extern u16 g_unk00961a8c;
// GLOBAL: LEGOBATMAN 0x00961a90
extern u16 g_unk00961a90;
// GLOBAL: LEGOBATMAN 0x00961a94
extern i16 g_unk00961a94;
// GLOBAL: LEGOBATMAN 0x00961a98
extern i16 g_anim0065cc10;
// GLOBAL: LEGOBATMAN 0x00961a9c
extern i16 g_unk00961a9c;
// GLOBAL: LEGOBATMAN 0x00961aa0
extern i16 g_unk00961aa0;
// GLOBAL: LEGOBATMAN 0x00961aa4
extern i16 g_unk00961aa4;
// GLOBAL: LEGOBATMAN 0x00961aa8
extern i16 g_unk00961aa8;
// GLOBAL: LEGOBATMAN 0x00961ac0
extern i16 g_unk00961ac0;
// GLOBAL: LEGOBATMAN 0x00961ac4
extern i16 g_unk00961ac4;
// GLOBAL: LEGOBATMAN 0x00961ac8
extern i16 g_unk00961ac8;
// GLOBAL: LEGOBATMAN 0x00961acc
extern i16 g_unk00961acc;
// GLOBAL: LEGOBATMAN 0x00961ad0
extern i16 g_unk00961ad0;
// GLOBAL: LEGOBATMAN 0x00961ad4
extern i16 g_unk00961ad4;
// GLOBAL: LEGOBATMAN 0x00961ad8
extern i16 g_unk00961ad8;
// GLOBAL: LEGOBATMAN 0x00961adc
extern i16 g_unk00961adc;
// GLOBAL: LEGOBATMAN 0x00961ae0
extern i16 DAT_00961ae0;
// GLOBAL: LEGOBATMAN 0x00961ae4
extern i16 g_unk00961ae4;
// GLOBAL: LEGOBATMAN 0x00961ae8
extern i16 g_unk00961ae8;
// GLOBAL: LEGOBATMAN 0x00961aec
extern i16 g_unk00961aec;
// GLOBAL: LEGOBATMAN 0x00961af0
extern i16 g_unk00961af0;
// GLOBAL: LEGOBATMAN 0x00961af4
extern i16 g_unk00961af4;
// GLOBAL: LEGOBATMAN 0x00961af8
extern i16 DAT_00961af8;
// GLOBAL: LEGOBATMAN 0x00961afc
extern i16 g_unk00961afc;
// GLOBAL: LEGOBATMAN 0x00961b00
extern i16 g_unk00961b00;
// GLOBAL: LEGOBATMAN 0x00961b04
extern i16 g_unk00961b04;
// GLOBAL: LEGOBATMAN 0x00961b08
extern i16 g_unk00961b08;
// GLOBAL: LEGOBATMAN 0x00961b0c
extern i16 g_unk00961b0c;
// GLOBAL: LEGOBATMAN 0x00961b10
extern u16 g_unk00961b10;
// GLOBAL: LEGOBATMAN 0x00961b14
extern i16 g_unk00961b14;
// GLOBAL: LEGOBATMAN 0x00961b18
extern i16 g_unk00961b18;
// GLOBAL: LEGOBATMAN 0x00961b1c
extern i16 g_unk00961b1c;
// GLOBAL: LEGOBATMAN 0x00962178
extern i32 g_unk00962178;
struct TERRSURFACE_s;
// GLOBAL: LEGOBATMAN 0x009623b8
extern TERRSURFACE_s SurfaceTypes[32];
// GLOBAL: LEGOBATMAN 0x00962aac
extern ZIPUPSTATE *ZipUp_State;
// GLOBAL: LEGOBATMAN 0x00962c44
extern f32 g_unk00962c44;
// GLOBAL: LEGOBATMAN 0x00962ec8
extern i32 g_unk00962ec8;
// GLOBAL: LEGOBATMAN 0x00962ecc
extern i32 g_unk00962ecc;
// GLOBAL: LEGOBATMAN 0x00963084
extern i32 g_unk00963084;
// GLOBAL: LEGOBATMAN 0x00963088
extern i32 g_unk00963088;
// GLOBAL: LEGOBATMAN 0x0096308c
extern i32 g_unk0096308c;
// GLOBAL: LEGOBATMAN 0x00963094
extern i32 g_unk00963094;
// GLOBAL: LEGOBATMAN 0x009630a4
extern i32 g_unk009630a4;
// GLOBAL: LEGOBATMAN 0x009630b4
extern i32 g_unk009630b4;
// GLOBAL: LEGOBATMAN 0x009630b8
extern i32 g_unk009630b8;
// GLOBAL: LEGOBATMAN 0x009630bc
extern i32 g_unk009630bc;
// GLOBAL: LEGOBATMAN 0x009630c0
extern i32 g_unk009630c0;
// GLOBAL: LEGOBATMAN 0x009630cc
extern i32 g_unk009630cc;
// GLOBAL: LEGOBATMAN 0x00963190
extern i32 g_unk00963190;
// GLOBAL: LEGOBATMAN 0x00963194
extern i32 PlayerStartSplineIndex;
// GLOBAL: LEGOBATMAN 0x009631a8
extern i32 g_unk009631a8;
// GLOBAL: LEGOBATMAN 0x009631ac
extern i32 g_unk009631ac;
// GLOBAL: LEGOBATMAN 0x009631b0
extern i32 g_unk009631b0;
// GLOBAL: LEGOBATMAN 0x009631b4
extern i32 g_unk009631b4;
// GLOBAL: LEGOBATMAN 0x009631bc
extern i32 g_unk009631bc;
// GLOBAL: LEGOBATMAN 0x009631c0
extern i32 g_unk009631c0;
// GLOBAL: LEGOBATMAN 0x009631c4
extern i32 g_unk009631c4;
// GLOBAL: LEGOBATMAN 0x009631c8
extern i32 g_unk009631c8;
// GLOBAL: LEGOBATMAN 0x009631cc
extern i32 g_unk009631cc;
// GLOBAL: LEGOBATMAN 0x009631d0
extern i32 g_unk009631d0;
// GLOBAL: LEGOBATMAN 0x009631d4
extern i32 g_unk009631d4;
// GLOBAL: LEGOBATMAN 0x009631d8
extern i32 g_unk009631d8;
// GLOBAL: LEGOBATMAN 0x009631dc
extern i32 g_unk009631dc;
// GLOBAL: LEGOBATMAN 0x009631e0
extern i32 g_unk009631e0;
// GLOBAL: LEGOBATMAN 0x009631e4
extern i32 g_unk009631e4;
// GLOBAL: LEGOBATMAN 0x009631e8
extern i32 g_unk009631e8;
// GLOBAL: LEGOBATMAN 0x009631ec
extern i32 g_unk009631ec;
// GLOBAL: LEGOBATMAN 0x009631f0
extern i32 g_unk009631f0;
// GLOBAL: LEGOBATMAN 0x009631f4
extern i32 g_unk009631f4;
// GLOBAL: LEGOBATMAN 0x009631f8
extern i32 g_unk009631f8;
// GLOBAL: LEGOBATMAN 0x009631fc
extern i32 g_unk009631fc;
// GLOBAL: LEGOBATMAN 0x00963200
extern i32 g_unk00963200[9];
// GLOBAL: LEGOBATMAN 0x00963224
extern i32 g_unk00963224;
// GLOBAL: LEGOBATMAN 0x00963228
extern i32 g_unk00963228;
// GLOBAL: LEGOBATMAN 0x0096322c
extern i32 g_unk0096322c;
// GLOBAL: LEGOBATMAN 0x00963234
extern i32 g_unk00963234;
// GLOBAL: LEGOBATMAN 0x009638ac
extern LEVELDATA_s *(*g_unk009638ac)(i32);
// GLOBAL: LEGOBATMAN 0x00963c98
extern char g_unk00963c98[26];
// GLOBAL: LEGOBATMAN 0x00965064
extern f32 g_unk00965064;
// GLOBAL: LEGOBATMAN 0x00965068
extern f32 g_unk00965068;
// GLOBAL: LEGOBATMAN 0x0096506c
extern f32 g_unk0096506c;
// GLOBAL: LEGOBATMAN 0x009652d4
extern i32 g_unk009652d4;
// GLOBAL: LEGOBATMAN 0x009652d8
extern i32 g_unk009652d8;
// GLOBAL: LEGOBATMAN 0x009652dc
extern i32 g_unk009652dc;
// GLOBAL: LEGOBATMAN 0x00965308
extern f32 g_unk00965308;
// GLOBAL: LEGOBATMAN 0x00965314
extern f32 g_unk00965314;
// GLOBAL: LEGOBATMAN 0x00965318
extern i32 g_unk00965318[];
// GLOBAL: LEGOBATMAN 0x0096531c
extern i32 g_unk0096531c;
// GLOBAL: LEGOBATMAN 0x00965488
extern f32 g_unk00965488;
// GLOBAL: LEGOBATMAN 0x0096548c
extern f32 g_unk0096548c;
// GLOBAL: LEGOBATMAN 0x00965604
extern f32 PUNCHGAP;
// GLOBAL: LEGOBATMAN 0x00965608
extern f32 g_unk00965608;
// GLOBAL: LEGOBATMAN 0x00965614
extern f32 g_unk00965614;
// GLOBAL: LEGOBATMAN 0x0096583c
extern i32 g_unk0096583c;
// GLOBAL: LEGOBATMAN 0x00965840
extern i32 g_unk00965840;
// GLOBAL: LEGOBATMAN 0x00965964
extern f32 g_unk00965964;
// GLOBAL: LEGOBATMAN 0x00965968
extern f32 g_unk00965968;
// GLOBAL: LEGOBATMAN 0x00966470
extern i32 g_unk00966470;
// GLOBAL: LEGOBATMAN 0x009665f0
extern i32 g_unk009665f0;
// GLOBAL: LEGOBATMAN 0x009665f4
extern i32 g_unk009665f4;
// GLOBAL: LEGOBATMAN 0x009665f8
extern i32 g_unk009665f8;
// GLOBAL: LEGOBATMAN 0x009665fc
extern i32 g_unk009665fc;
// GLOBAL: LEGOBATMAN 0x00966600
extern i32 g_unk00966600;
// GLOBAL: LEGOBATMAN 0x00966604
extern i32 g_unk00966604;
// GLOBAL: LEGOBATMAN 0x00966608
extern i32 g_unk00966608;
// GLOBAL: LEGOBATMAN 0x0096660c
extern i32 g_unk0096660c;
// GLOBAL: LEGOBATMAN 0x00966610
extern i32 g_unk00966610;
// GLOBAL: LEGOBATMAN 0x00966614
extern i32 g_unk00966614;
// GLOBAL: LEGOBATMAN 0x00966618
extern i32 g_unk00966618;
// GLOBAL: LEGOBATMAN 0x0096661c
extern i32 g_unk0096661c;
// GLOBAL: LEGOBATMAN 0x00966620
extern i32 g_unk00966620;
// GLOBAL: LEGOBATMAN 0x00966624
extern i32 g_unk00966624;
// GLOBAL: LEGOBATMAN 0x00966628
extern i32 g_unk00966628;
// GLOBAL: LEGOBATMAN 0x0096662c
extern i32 g_unk0096662c;
// GLOBAL: LEGOBATMAN 0x00966630
extern i32 g_unk00966630;
// GLOBAL: LEGOBATMAN 0x00966634
extern i32 g_unk00966634;
// GLOBAL: LEGOBATMAN 0x00966638
extern i32 g_unk00966638;
// GLOBAL: LEGOBATMAN 0x0096663c
extern i32 g_unk0096663c;
// GLOBAL: LEGOBATMAN 0x00966640
extern i32 g_unk00966640;
// GLOBAL: LEGOBATMAN 0x00966644
extern i32 g_unk00966644;
// GLOBAL: LEGOBATMAN 0x00966648
extern i32 g_unk00966648;
// GLOBAL: LEGOBATMAN 0x0096664c
extern i32 g_unk0096664c;
// GLOBAL: LEGOBATMAN 0x00966650
extern i32 g_unk00966650;
// GLOBAL: LEGOBATMAN 0x00966654
extern i32 g_unk00966654[1];
// GLOBAL: LEGOBATMAN 0x00966658
extern i32 g_unk00966658;
// GLOBAL: LEGOBATMAN 0x0096665c
extern i32 g_unk0096665c;
// GLOBAL: LEGOBATMAN 0x00966a78
extern u16 *g_unk00966a78;
// GLOBAL: LEGOBATMAN 0x00967724
extern i32 g_unk00967724;
// GLOBAL: LEGOBATMAN 0x00967728
extern i32 g_unk00967728;
// GLOBAL: LEGOBATMAN 0x0096772c
extern i32 g_unk0096772c;
// GLOBAL: LEGOBATMAN 0x00967730
extern i32 g_unk00967730;
// GLOBAL: LEGOBATMAN 0x00967808
extern i32 (*g_unk00967808)(char *obj, nuvec_s *v);
// GLOBAL: LEGOBATMAN 0x009c34f8
extern i32 g_unk009c34f8;
// GLOBAL: LEGOBATMAN 0x009c582c
extern i32 g_unk009c582c;
// GLOBAL: LEGOBATMAN 0x009c5a18
extern i16 *g_unk009c5a18[1];
extern i32 (*g_unk009c5ff0)(struct AiAlertObj *);
// GLOBAL: LEGOBATMAN 0x009cb0ac
extern i32 g_unk009cb0ac;
// GLOBAL: LEGOBATMAN 0x009cb0b0
extern i32 g_unk009cb0b0;
// GLOBAL: LEGOBATMAN 0x009cb0ec
extern i32 Unk009cb0ec;
// GLOBAL: LEGOBATMAN 0x009cceb0
extern i32 g_unk009cceb0;
// GLOBAL: LEGOBATMAN 0x009cceb4
extern i32 g_unk009cceb4;
// GLOBAL: LEGOBATMAN 0x009cd6c4
extern i16 tNULL;
// GLOBAL: LEGOBATMAN 0x009cd6c8
extern i16 tUNKNOWN;
// GLOBAL: LEGOBATMAN 0x009cd6ec
extern i16 g_unk009cd6ec;
// GLOBAL: LEGOBATMAN 0x009cd6f0
extern i16 g_unk009cd6f0;
// GLOBAL: LEGOBATMAN 0x009cd6f4
extern i16 g_unk009cd6f4;
// GLOBAL: LEGOBATMAN 0x009cd708
extern i16 g_unk009cd708;
// GLOBAL: LEGOBATMAN 0x009cd710
extern i16 g_unk009cd710;
// GLOBAL: LEGOBATMAN 0x009cd71c
extern i16 g_unk009cd71c;
// GLOBAL: LEGOBATMAN 0x009cd720
extern i16 g_unk009cd720;
// GLOBAL: LEGOBATMAN 0x009cd738
extern i16 g_unk009cd738;
// GLOBAL: LEGOBATMAN 0x009cd74c
extern i16 g_unk009cd74c;
// GLOBAL: LEGOBATMAN 0x009cd758
extern i16 g_unk009cd758;
// GLOBAL: LEGOBATMAN 0x009cd760
extern i16 g_unk009cd760;
// GLOBAL: LEGOBATMAN 0x009cd768
extern i16 g_unk009cd768;
// GLOBAL: LEGOBATMAN 0x009cd770
extern i16 g_unk009cd770;
// GLOBAL: LEGOBATMAN 0x009cd790
extern i16 g_unk009cd790;
// GLOBAL: LEGOBATMAN 0x009cd7b8
extern i16 g_unk009cd7b8;
// GLOBAL: LEGOBATMAN 0x009cd7bc
extern i16 g_unk009cd7bc;
// GLOBAL: LEGOBATMAN 0x009cd7ec
extern i16 g_unk009cd7ec;
// GLOBAL: LEGOBATMAN 0x009cd870
extern i16 g_unk009cd870;
// GLOBAL: LEGOBATMAN 0x009cd878
extern "C" i16 g_unk009cd878;
// GLOBAL: LEGOBATMAN 0x009cd8ac
extern i16 tON;
// GLOBAL: LEGOBATMAN 0x009cd8b0
extern i16 tOFF;
// GLOBAL: LEGOBATMAN 0x009cd8dc
extern i16 g_unk009cd8dc;
// GLOBAL: LEGOBATMAN 0x009cd904
extern i16 g_unk009cd904;
// GLOBAL: LEGOBATMAN 0x009cdaa8
extern i16 g_unk009cdaa8;
// GLOBAL: LEGOBATMAN 0x00a9473c
extern f32 (*g_unk00a9473c)(f32, f32, f32);
// GLOBAL: LEGOBATMAN 0x00a9475c
extern i32 g_unk00a9475c;
// GLOBAL: LEGOBATMAN 0x00a957fc
extern char *g_unk00a957fc;
// GLOBAL: LEGOBATMAN 0x00a95800
extern char *g_unk00a95800;
// GLOBAL: LEGOBATMAN 0x00a95804
extern char *g_unk00a95804;
// GLOBAL: LEGOBATMAN 0x00a95808
extern char *g_unk00a95808;
// GLOBAL: LEGOBATMAN 0x00a9580c
extern char *LEGOASCII_BIGARROW;
// GLOBAL: LEGOBATMAN 0x00a95818
extern void *g_unk00a95818;
// GLOBAL: LEGOBATMAN 0x00a9581c
extern i16 *g_unk00a9581c;
// GLOBAL: LEGOBATMAN 0x00a95824
extern i16 *g_unk00a95824;
// GLOBAL: LEGOBATMAN 0x00a95828
extern void *g_unk00a95828;
// GLOBAL: LEGOBATMAN 0x00a9582c
extern i16 *g_unk00a9582c;
// GLOBAL: LEGOBATMAN 0x00a95830
extern i16 *g_unk00a95830;
// GLOBAL: LEGOBATMAN 0x00a95834
extern i16 *g_unk00a95834;
// GLOBAL: LEGOBATMAN 0x00a95838
extern i16 *g_unk00a95838;
// GLOBAL: LEGOBATMAN 0x00a9583c
extern void *g_unk00a9583c;
// GLOBAL: LEGOBATMAN 0x00a95840
extern i16 *g_unk00a95840;
// GLOBAL: LEGOBATMAN 0x00a95844
extern i16 *g_unk00a95844;
// GLOBAL: LEGOBATMAN 0x00a95848
extern i16 *g_unk00a95848;
// GLOBAL: LEGOBATMAN 0x00a9584c
extern i16 *g_unk00a9584c;
// GLOBAL: LEGOBATMAN 0x00a95850
extern i16 *g_unk00a95850;
// GLOBAL: LEGOBATMAN 0x00a95854
extern i16 *g_unk00a95854;
// GLOBAL: LEGOBATMAN 0x00a95858
extern i16 *g_unk00a95858;
// GLOBAL: LEGOBATMAN 0x00a9585c
extern i16 *g_unk00a9585c;
// GLOBAL: LEGOBATMAN 0x00a95860
extern i16 *g_unk00a95860;
// GLOBAL: LEGOBATMAN 0x00a95868
extern i16 *g_unk00a95868;
// GLOBAL: LEGOBATMAN 0x00a9586c
extern i16 *g_unk00a9586c;
// GLOBAL: LEGOBATMAN 0x00a95870
extern i16 *g_unk00a95870;
// GLOBAL: LEGOBATMAN 0x00a95874
extern i16 *g_unk00a95874;
// GLOBAL: LEGOBATMAN 0x00a95878
extern i16 *g_unk00a95878;
// GLOBAL: LEGOBATMAN 0x00a9587c
extern i16 *g_unk00a9587c;
// GLOBAL: LEGOBATMAN 0x00a95d88
extern char *(*g_unk00a95d88)(void);
// GLOBAL: LEGOBATMAN 0x00a95d8c
extern char *(*g_unk00a95d8c)(void);
// GLOBAL: LEGOBATMAN 0x00a95d90
extern i32 (*g_unk00a95d90)(i32 a);
// GLOBAL: LEGOBATMAN 0x00a95d9c
extern i32 (*g_unk00a95d9c)(void);
// GLOBAL: LEGOBATMAN 0x00a95da0
extern i32 (*g_unk00a95da0)(void);
// GLOBAL: LEGOBATMAN 0x00a95da8
extern void *g_unk00a95da8;
// GLOBAL: LEGOBATMAN 0x00a96094
struct Unk5a1770Pl;
extern i32 (*g_unk00a96094)(struct Unk5a1770Pl *);
// GLOBAL: LEGOBATMAN 0x00a97bb4
extern i32 (*g_unk00a97bb4)(void *);
// GLOBAL: LEGOBATMAN 0x00a97d28
extern i32 g_unk00a97d28;
// GLOBAL: LEGOBATMAN 0x00a97d48
extern void *g_unk00a97d48;
// GLOBAL: LEGOBATMAN 0x00a97d68
extern i32 (*g_unk00a97d68)(void);
// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s v000;
// GLOBAL: LEGOBATMAN 0x00ab0580
extern i32 (*MatrixReflection_CanOverrideFn)(void);
// GLOBAL: LEGOBATMAN 0x00ab06d4
extern u32 g_unk00ab06d4;
// GLOBAL: LEGOBATMAN 0x00ab06e8
extern void *g_unk00ab06e8;
// GLOBAL: LEGOBATMAN 0x00ab08a0
extern void (*g_unk00ab08a0)(GameObject_s *object);
// GLOBAL: LEGOBATMAN 0x00ab08a4
extern i32 (*g_unk00ab08a4)(char *);
// GLOBAL: LEGOBATMAN 0x00ab08a8
extern i32 (*g_unk00ab08a8)(char *);
// GLOBAL: LEGOBATMAN 0x00ab0904
extern i32 COMPLETIONPOINTS;
// GLOBAL: LEGOBATMAN 0x00ab0930
extern i32 GOLDBRICKPOINTS;
// GLOBAL: LEGOBATMAN 0x00ab0948
extern void *PauseGame_ExtraCodeFn;
// GLOBAL: LEGOBATMAN 0x00ab0960
extern void *Game_100PercentFn;
// GLOBAL: LEGOBATMAN 0x00ab0964
extern void *Game_AllGoldBricksFn;
// GLOBAL: LEGOBATMAN 0x00ab3654
extern i32 (*LastSafePosExtraFn)(GameObject_s *object);
// GLOBAL: LEGOBATMAN 0x00ab3990
extern i32 g_unk00ab3990;
// GLOBAL: LEGOBATMAN 0x00ab39a4
extern i32 (*g_unk00ab39a4)(char *);
// GLOBAL: LEGOBATMAN 0x00ab39a8
extern void (*Player_ClearContextFn)(GameObject_s *object, i32 mode);
// GLOBAL: LEGOBATMAN 0x00ab39ac
extern void (*SetPlayerControlFn)(GameObject_s *object);
// GLOBAL: LEGOBATMAN 0x00ab39b8
extern i32 (*Player_ToggleSubCharacterFn)(GameObject_s *, i32, i32);
// GLOBAL: LEGOBATMAN 0x00ab39bc
extern void (*Player_ToggledCharacterFn)(GameObject_s *, i32);
// GLOBAL: LEGOBATMAN 0x00abe178
extern void *g_unk00abe178;
// GLOBAL: LEGOBATMAN 0x00abe17c
extern void *g_unk00abe17c;
// GLOBAL: LEGOBATMAN 0x00abe184
extern i32 Grass_Available;
// GLOBAL: LEGOBATMAN 0x00abe208
extern i32 (*GizBuildit_AutoBuildPosFn)(void *context, nuvec_s *position,
                                        nuvec_s *result, u16 *angle);
// GLOBAL: LEGOBATMAN 0x00abe20c
extern void *g_unk00abe20c;
// GLOBAL: LEGOBATMAN 0x00abe210
struct GIZBUILDIT_s;
extern i32 (*GizBuildIt_CanStartBuildingFn)(struct GIZBUILDIT_s *,
                                            struct GameObject_s *);
// GLOBAL: LEGOBATMAN 0x00abe214
extern void *g_unk00abe214;
// GLOBAL: LEGOBATMAN 0x00abe218
extern void *GizBuildIt_FinishFn;
// GLOBAL: LEGOBATMAN 0x00abe2bc
extern i16 POWERUP_TEXTID;
// GLOBAL: LEGOBATMAN 0x00abe2cc
extern i32 g_unk00abe2cc;
// GLOBAL: LEGOBATMAN 0x00abe2d8
extern i32 (*g_unk00abe2d8)(GameObject_s *);
// GLOBAL: LEGOBATMAN 0x00abe2dc
extern void *g_unk00abe2dc;
// GLOBAL: LEGOBATMAN 0x00abe2e0
extern void *g_unk00abe2e0;
// GLOBAL: LEGOBATMAN 0x00abe2e4
struct Unk5cfc30Obj;
extern i32 (*g_unk00abe2e4)(struct Unk5cfc30Obj *);
// GLOBAL: LEGOBATMAN 0x00abe2e8
extern i32 (*g_unk00abe2e8)(GameObject_s *, i32);
// GLOBAL: LEGOBATMAN 0x00abe2ec
extern i32 (*g_unk00abe2ec)(GameObject_s *);
// GLOBAL: LEGOBATMAN 0x00abe2f0
extern f32 g_unk00abe2f0;
// GLOBAL: LEGOBATMAN 0x00ac6efc
extern nuhspecial_s *(*g_unk00ac6efc)(void *message);
// GLOBAL: LEGOBATMAN 0x00ac6f44
extern f32 (*g_unk00ac6f44)(void);
// GLOBAL: LEGOBATMAN 0x00ac738c
extern void *g_unk00ac738c;
// GLOBAL: LEGOBATMAN 0x00ac73a8
extern i32 g_unk00ac73a8;
// GLOBAL: LEGOBATMAN 0x00ac73ac
extern void *g_unk00ac73ac;
struct MoveObj;
extern i32 (*g_unk00ac73b0)(struct WORLDINFO_s *, struct MoveObj *);
// GLOBAL: LEGOBATMAN 0x00ac73b4
extern i32 g_unk00ac73b4;
// GLOBAL: LEGOBATMAN 0x00ac7444
extern f32 g_unk00ac7444;
// GLOBAL: LEGOBATMAN 0x00ac7448
extern f32 g_unk00ac7448;
// GLOBAL: LEGOBATMAN 0x00ac74f4
extern i32 (*ClimbCheckFn)(char *);
// GLOBAL: LEGOBATMAN 0x00ac74f8
extern f32 g_unk00ac74f8;
// GLOBAL: LEGOBATMAN 0x00ac757c
extern i32 (*g_unk00ac757c)(char *, i32);
extern i32 (*g_unk00ac9ff4)(struct Unk5f04d0Obj *, i32);
// GLOBAL: LEGOBATMAN 0x00ac9ff8
extern void *g_unk00ac9ff8;
// GLOBAL: LEGOBATMAN 0x00ac9ffc
extern void (*g_unkac9ffc)(char *, numtx_s *, char *, f32);
// GLOBAL: LEGOBATMAN 0x00aca000
extern void *g_unk00aca000;
// GLOBAL: LEGOBATMAN 0x00aca004
extern void *g_unk00aca004;
// GLOBAL: LEGOBATMAN 0x00aca00c
extern i32 (*g_unk00aca00c)(void *, void *);
// GLOBAL: LEGOBATMAN 0x00aca010
extern i32 (*g_unk00aca010)(void *, void *);
// GLOBAL: LEGOBATMAN 0x00aca1fc
extern void *g_unk00aca1fc;
// GLOBAL: LEGOBATMAN 0x00aca78c
extern void *g_unk00aca78c;
// GLOBAL: LEGOBATMAN 0x00aca8a4
extern i32 LEVELCOUNT;
// GLOBAL: LEGOBATMAN 0x00aca904
extern i32 dat_00aca904;
// GLOBAL: LEGOBATMAN 0x00aca90c
extern Unk60f560Entry *g_unk00aca90c;
struct DoorCallback;
struct DOOR_s;
extern void (*g_unk00acb084)(struct WORLDINFO_s *, struct DOOR_s *);
// GLOBAL: LEGOBATMAN 0x00acb6c4
extern i32 (*g_unk00acb6c4)(void);
// GLOBAL: LEGOBATMAN 0x00acb6d0
extern i16 **g_unk00acb6d0;
// GLOBAL: LEGOBATMAN 0x00acb6d4
extern i16 **g_unk00acb6d4;
// GLOBAL: LEGOBATMAN 0x00acb7e0
extern i32 g_unk00acb7e0;
// GLOBAL: LEGOBATMAN 0x00acb808
struct CfgClip_unk;
extern int (*g_cutAccept_acb808)(struct CfgClip_unk *);
// GLOBAL: LEGOBATMAN 0x00acd770
extern void *g_unk00acd770;
// GLOBAL: LEGOBATMAN 0x00acd810
extern i32 g_unk00acd810;
// GLOBAL: LEGOBATMAN 0x00acd814
extern u32 g_unk00acd814;
// GLOBAL: LEGOBATMAN 0x00acd9ac
extern i32 (*g_unk00acd9ac)(void);
// GLOBAL: LEGOBATMAN 0x00acd9b0
extern void *g_unk00acd9b0;
// GLOBAL: LEGOBATMAN 0x00acd9b4
extern void *g_unk00acd9b4;
// GLOBAL: LEGOBATMAN 0x00acd9c0
struct Pk6352d0Obj;
extern i32 (*g_unk00acd9c0)(struct Pk6352d0Obj *, f32 *);
// GLOBAL: LEGOBATMAN 0x00acd9cc
extern i32 g_unk00acd9cc;
// GLOBAL: LEGOBATMAN 0x00ace074
extern void (*g_unk00ace074)(GameObject_s *obj);
// GLOBAL: LEGOBATMAN 0x00ace084
extern i32 (*Fighting_WeaponInActionFn)(GameObject_s *);
// GLOBAL: LEGOBATMAN 0x00ace088
extern i32 (*Fighting_WeaponOutActionFn)(GameObject_s *);
// GLOBAL: LEGOBATMAN 0x00ace090
extern i32 (*g_unk00ace090)(char *);
// GLOBAL: LEGOBATMAN 0x00ace094
extern i32 g_unk00ace094;
// GLOBAL: LEGOBATMAN 0x00ace098
extern i32 g_unk00ace098;
// GLOBAL: LEGOBATMAN 0x00ace0a4
extern void *g_unk00ace0a4;
// GLOBAL: LEGOBATMAN 0x00ace0ac
extern i32 g_unk00ace0ac;
// GLOBAL: LEGOBATMAN 0x00ace0b0
extern i32 g_unk00ace0b0;
// GLOBAL: LEGOBATMAN 0x00ad0bc0
struct Unk63e9b0Obj;
extern i32 (*g_unk00ad0bc0)(struct Unk63e9b0Obj *);
// GLOBAL: LEGOBATMAN 0x00ad0bf8
extern i32 g_unk00ad0bf8;
// GLOBAL: LEGOBATMAN 0x00ad0c00
extern void *g_unk00ad0c00;
// GLOBAL: LEGOBATMAN 0x00ad0c04
extern f32 g_unk00ad0c04;
// GLOBAL: LEGOBATMAN 0x00ad0c08
extern f32 g_unk00ad0c08;
// GLOBAL: LEGOBATMAN 0x00ad10a0
extern i32 (*CanSuperCarryFn)(GameObject_s *object);
// GLOBAL: LEGOBATMAN 0x00ad10ac
extern i32 g_unk00ad10ac;
// GLOBAL: LEGOBATMAN 0x00ad10b0
extern i32 g_unk00ad10b0;
// GLOBAL: LEGOBATMAN 0x00ad10b4
extern i32 g_unk00ad10b4;
// GLOBAL: LEGOBATMAN 0x00ad117c
extern i16 *g_unk00ad117c;
// GLOBAL: LEGOBATMAN 0x00ad1d58
extern void *(*g_unk00ad1d58)(void *, void *);
// GLOBAL: LEGOBATMAN 0x00ad1dc0
extern i32 (*g_unk00ad1dc0)(char *obj);
// GLOBAL: LEGOBATMAN 0x00ad1dc4
extern i16 (*g_unk00ad1dc4)(void *);
// GLOBAL: LEGOBATMAN 0x00ad39dc
extern void *g_unk00ad39dc;
extern i32 g_unk009ca904;
typedef struct nufpar_s NUFPAR;
void LC_BL_max_tightropes(NUFPAR *parser);
void LC_BL_max_signals(NUFPAR *parser);
void LC_BL_max_levers(NUFPAR *parser);
void LC_BL_max_technos(NUFPAR *parser);
void LC_BL_max_zipups(NUFPAR *parser);
void LC_BL_max_grapples(NUFPAR *parser);
void LC_BL_max_obstacles(NUFPAR *parser);
void LC_BL_max_obstacle_objects(NUFPAR *parser);
void LC_BL_maxdig(NUFPAR *parser);
void LC_BL_maxdig_objects(NUFPAR *parser);
void LC_BL_max_turrets(NUFPAR *parser);
void LC_BL_max_buildits(NUFPAR *parser);
void LC_BL_max_buildit_objects(NUFPAR *parser);
void LC_BL_max_spinneranim_objs(NUFPAR *parser);
void LC_BL_max_shards(NUFPAR *parser);
void LC_BL_max_spinners(NUFPAR *parser);
void LC_BL_max_minicuts(NUFPAR *parser);
void LC_BL_max_minicutParts(NUFPAR *parser);
void LC_BL_max_gizmoblowuptypes(NUFPAR *parser);
void LC_BL_max_gizmoblowups(NUFPAR *parser);
void LC_BL_max_climb_objects(NUFPAR *parser);
void LC_BL_max_attractos(NUFPAR *parser);
void LC_BL_max_timers(NUFPAR *parser);
void LC_BL_max_ledges(NUFPAR *parser);
void LC_BL_max_securitydoors(NUFPAR *parser);
void LC_BL_max_tubes(NUFPAR *parser);
void LC_BL_max_pickups(NUFPAR *parser);
void LC_BL_max_gameantinodes(NUFPAR *parser);
void LC_BL_max_gizpanels(NUFPAR *parser);
void LC_BL_max_force(NUFPAR *parser);
void LC_BL_max_force_objects(NUFPAR *parser);
void LC_BL_max_pushblocks(NUFPAR *parser);
void LC_BL_max_pushblock_endpos(NUFPAR *parser);
void LC_BL_max_gizspecials(NUFPAR *parser);
void LC_BL_max_doors(NUFPAR *parser);
void LC_BL_max_teleports(NUFPAR *parser);
void LC_BL_max_puzzles(NUFPAR *parser);
void LC_BL_max_gizrandoms(NUFPAR *parser);
void LC_BL_max_torpmachines(NUFPAR *parser);
void LC_BL_max_plugs(NUFPAR *parser);
void LC_BL_max_bombgen_objects(NUFPAR *parser);
void LC_BL_max_bombgens(NUFPAR *parser);
void LC_BL_max_railcreatures(NUFPAR *parser);
void LC_BL_max_whippers(NUFPAR *parser);
void LC_BL_max_flocks(NUFPAR *parser);
void LC_BL_max_flock_creatures(NUFPAR *parser);
void LC_BL_max_flock_antinodes(NUFPAR *parser);
void LC_BL_max_dynamic_flocks(NUFPAR *parser);
void LC_BL_max_dynamic_flock_creatures(NUFPAR *parser);
void LC_BL_max_dynamic_flock_antinodes(NUFPAR *parser);
void LC_BL_flock_extras(NUFPAR *parser);
void LC_BL_wind_speed(NUFPAR *parser);
void LC_BL_wind_size(NUFPAR *parser);
void LC_BL_slide_speed(NUFPAR *parser);
void LC_BL_lateral_slide_speed(NUFPAR *parser);
extern nufpcomjmp_s g_unk0093faa8[56];
// GLOBAL: LEGOBATMAN 0x009ca9a0
extern char g_unk009ca9a0[];
// GLOBAL: LEGOBATMAN 0x0093ea80
extern HUBAREAINFO g_unk0093ea80[];
// GLOBAL: LEGOBATMAN 0x0093f2c0
extern HUBEPISODEINFO g_unk0093f2c0[];
// GLOBAL: LEGOBATMAN 0x009375c0
extern SHARDSYS_s g_unk009375c0;
extern TRANSFORM_TYPE_s g_unk009450e4[3];
extern i8 g_unk009ce590;
extern i8 g_unk009ce591;
extern i8 g_unk009ce592;
extern i8 g_unk009ce593;
extern TORPEDO_TYPE_s g_unk00944fd4[5];

// from saga-pc legogame/game.cpp
// FUNCTION: LEGOBATMAN 0x004375e0
void InitGameAfterConfig(void) {
  i32 area_index;
  i32 i;
  // points per kind of award, see batman/unk_00431950.cpp
  g_unk00ab08d0 = 1;
  g_unk00ab08d8 = 3;
  g_unk00ab08dc = 1;
  g_unk00ab08e0 = 6;
  g_unk00ab08e8 = 2;
  g_unk00ab08ec = 2;
  g_unk00ab08f0 = 1;
  g_unk00ab08f4 = 2;
  g_unk00ab08f8 = 1;
  g_unk00ab08fc = 1;
  g_unk00ab0900 = 1;
  Unk_004e59a0(g_unk00937928);
  for (i = 0; i < EPISODECOUNT; i++) {
    COMPLETIONPOINTS += g_unk00ab08d4;
    CompletionPointInfo[0] += g_unk00ab08d4;
    if (EpisodeGoldBrickForSuperStory != 0) {
      GOLDBRICKPOINTS++;
    }
  }

  AREADATA *area = ADataList;
  for (i = 0; i < AREACOUNT; i++, area++) {
    area->episode_index = (u8)FindEpisodeOfLevel(i, &area_index);
    area->area_index = (u8)area_index;
    if ((area->flags & 0x62) != 0 || (area->flags & 0x2000) != 0) {
      continue;
    }
    if ((area->flags & 0x100) != 0) {
      COMPLETIONPOINTS += g_unk00ab08d8;
      CompletionPointInfo[1] += g_unk00ab08d8;
      if (EpisodeGoldBrickForSuperBonus != 0) {
        GOLDBRICKPOINTS++;
      }
    } else if ((area->flags & 4) != 0) {
      COMPLETIONPOINTS += g_unk00ab08dc;
      CompletionPointInfo[1] += g_unk00ab08dc;
      if (g_unk00ab0928 != 0) {
        GOLDBRICKPOINTS++;
      }
    } else {
      COMPLETIONPOINTS += g_unk00ab08e0;
      CompletionPointInfo[1] += g_unk00ab08e0;
      if (g_unk00ab0910 != 0 && (area->flags & 0x800) == 0) {
        GOLDBRICKPOINTS++;
      }
      if ((ADataList[i].flags & 0x10) != 0) {
        COMPLETIONPOINTS += g_unk00ab08e8;
        CompletionPointInfo[1] += g_unk00ab08e8;
        if (g_unk00ab0914 != 0) {
          GOLDBRICKPOINTS++;
        }
        COMPLETIONPOINTS += g_unk00ab08ec;
        CompletionPointInfo[1] += g_unk00ab08ec;
        if (g_unk00ab0918 != 0) {
          GOLDBRICKPOINTS++;
        }
        if (g_unk00ab090c != 0) {
          COMPLETIONPOINTS += g_unk00ab08ec;
          CompletionPointInfo[1] += g_unk00ab08ec;
          if (g_unk00ab0918 != 0) {
            GOLDBRICKPOINTS++;
          }
        }
        COMPLETIONPOINTS += g_unk00ab08f0 + g_unk00ab08e4;
        CompletionPointInfo[1] += g_unk00ab08f0 + g_unk00ab08e4;
        if (g_unk00ab0924 != 0) {
          GOLDBRICKPOINTS++;
        }
      }
    }
  }

  LEVELDATA *level = ((LEVELDATA *)LDataList);
  for (i = 0; i < LEVELCOUNT; i++, level++) {
    if (level->title_text_id == -1) {
      level->title_text_id = tUNKNOWN;
    }
    level->area_index = -1;
    level->area_level_index = 0xff;
    for (area_index = 0; level->area_index == -1 && area_index < AREACOUNT;
         area_index++) {
      for (i32 child = 0;
           level->area_index == -1 && child < ADataList[area_index].level_count;
           child++) {
        if (ADataList[area_index].levels[child] == i) {
          level->area_index = (i8)area_index;
          level->area_level_index = (u8)child;
        }
      }
    }
    if (level->area_index != -1) {
      level->episode = ADataList[level->area_index].episode_index;
      if ((ADataList[level->area_index].flags & 1) != 0) {
        level->reflection_range = 50;
        level->raycast_step = 20;
      }
    }
    if (level->area_index != -1 && level->episode != -1 &&
        (ADataList[level->area_index].flags & 0x106) == 0 &&
        (level->flags & 0x4e0) == 0) {
      level->flags |= 0x2000;
    }
  }

  // Batman's settings for the shared game code: callbacks, and the ids of its
  // actions, contexts, objects and texts. VC8 moves the stores of a constant it
  // keeps in a register, so the order here is only nearly the original's.
  Unk_SetPair_0060d0f0((i32)g_unk0093faa8, (i32)g_unk009ca9a0);
  FUN_005fc400(&permbuffer_ptr, permbuffer_end);
  Unk_InitItemTable((char *)g_unk00937608, 10);
  g_unk00937608[2].s1a = id_GLIDEPACK;
  g_unk00966470 = 2;
  Collection_Configure("chars\\collection.txt", &permbuffer_ptr,
                       &permbuffer_end);
  COMPLETIONPOINTS += g_unk00ad0bf8 * g_unk00ab08d0;
  CompletionPointInfo[2] += g_unk00ad0bf8 * g_unk00ab08d0;
  g_unk00acb6d0 = g_unk00937bbc;
  g_unk00acb6d4 = g_unk009c5a18;
  g_unk00a97d28 = 1;
  g_unk00965840 = 1;
  g_unk0096583c = 1;
  (*(void **)&g_unk00a96094) = (void *)Unk_00434040;
  g_unk00a9475c = 1;
  SurfaceMaskOn(&g_unk009623b4);
  FUN_005f8b20((i32 *)&g_unk00aca1f0);
  FUN_005f8b20((i32 *)&g_unk00aca1f4);
  FUN_005f8b20((i32 *)&g_unk00aca1f8);
  g_unk00ad0c04 = 0.0076f;
  g_unk00ad0c08 = 0.0305f;
  (*(void **)&g_unk00a95d90) = (void *)Unk_00432e50;
  g_unk00ac74f8 = 0.3895f;
  (*(void **)&g_unk009c5ff0) = (void *)Unk_005d7750;
  g_unk00961228 = 2;
  PUNCHGAP = 0.3f;
  g_unk00960da4 = 0x1a4;
  g_unk00962178 = 0;
  g_unk00965608 = 0.5f;
  (*(void **)&g_unk00ad0bc0) = (void *)FUN_004b8610;
  ((void **)&AddGameMsg_Default)[0x38 / 4] = (void *)FUN_00432860; // delay_fn
  g_unk00abe178 = (void *)CreditsGetUnk004ab9e0;
  g_unk00abe17c = (void *)FUN_004aba20;
  SurfaceTypes[12].sfx = 0xe;
  g_unk00abe2cc = 1;
  (*(void **)&g_unk00a9473c) = (void *)SeekValF;
  (*(void **)&g_unk00ad1dc0) = (void *)Unk_004340d0;
  ClimbDefault = 1;
  ClimbAlt = 0;
  g_unk009618b0 = 6;
  g_unk009618b4 = 7;
  g_unk009618b8 = 9;
  g_unk009618bc = 0xe;
  g_unk009618c0 = 0xa;
  g_unk009618c4 = 0x15;
  g_unk009618c8 = 0x12;
  g_unk009618cc = 0x13;
  g_unk009618d0 = 5;
  g_unk009618d4 = 0x59;
  g_unk009618d8 = 0xb4;
  g_unk009618dc = 0x41;
  g_unk009618e0 = 0x94;
  g_unk009618e4 = 0x51;
  g_unk009618e8 = 0x5b;
  g_unk009618ec = 0x5a;
  g_unk009618f0 = 0x5c;
  g_unk009618f4 = 0xdb;
  g_unk009618f8 = 0x120;
  g_unk009618fc = 0x9d;
  g_unk00961900 = 0x9e;
  g_unk00961904 = 0x9f;
  g_unk00961908 = 0x91;
  g_unk0096190c = 0x92;
  g_unk00961910 = 0x87;
  g_unk00961914 = 0xce;
  g_unk00961918 = 0xcf;
  g_unk0096191c = 0xd0;
  g_unk00961920 = 0xd1;
  g_unk00961924 = 0x8a;
  g_unk00961928 = 0x8b;
  g_unk0096192c = 0x8c;
  g_unk00961930 = 0x52;
  g_unk00961934 = 0xae;
  g_unk00961938 = 0xaf;
  g_unk0096193c = 0xb0;
  g_unk00961940 = 0xb1;
  g_unk00961944 = 0x5f;
  g_unk00961948 = 0xe1;
  g_unk00961ac4 = 0x112;
  g_unk0096194c = 0xc;
  g_unk00961950 = 0xd;
  g_unk00961954 = 0x77;
  g_unk00961958 = 0xa1;
  g_unk0096195c = 0xbb;
  g_unk00961960 = 0xbc;
  g_unk00961964 = 0xbd;
  g_unk00961968 = 0xbe;
  g_unk0096196c = 0x128;
  g_unk00961970 = 0x152;
  g_unk00961974 = 0x160;
  g_unk00961978 = 0x93;
  g_unk0096197c = 0xa3;
  LEGOACT_SUPERCARRY_IDLE = 0xa4;
  LEGOACT_SUPERCARRY_WALK = 0xa5;
  LEGOACT_SUPERCARRY_THROW = 0xa6;
  LEGOACT_SUPERCARRY_PUTDOWN = 0xd6;
  LEGOACT_SUPERCARRY_BASH = 0xd7;
  LEGOACT_SUPERCARRY_JUMP = 0xd8;
  LEGOACT_SUPERCARRY_LAND = 0xd9;
  g_unk0096199c = 0x11f;
  LEGOACT_SUPERCARRY_FALLLAND = 0xda;
  g_unk00961b0c = 0x151;
  ClimbOverride = 0xc6;
  g_unk009619a8 = 0x179;
  g_unk009619ac = 0x181;
  g_unk009619b0 = 0x189;
  g_unk009619b4 = 0x1f;
  g_unk009619b8 = 0x20;
  g_unk009619bc = 0x21;
  g_unk009619c0 = 0x22;
  g_unk009619c4 = 0xb5;
  g_unk009619c8 = 0xb6;
  g_unk009619cc = 0xb7;
  g_unk009619d0 = 0x57;
  g_unk009619d4 = 0x78;
  g_unk009619d8 = 0x79;
  g_unk009619dc = 0x7a;
  g_unk009619e0 = 0x7b;
  g_unk009619e4 = 0x2a;
  g_unk009619e8 = 0x11c;
  g_unk009619ec = 0xdc;
  g_unk00961a40 = 0x10a;
  g_unk00961a44 = 0x5d;
  g_unk00961a48 = 0x1e;
  g_unk00961a4c = 0x68;
  g_unk00961a50 = 0x67;
  g_unk00961a54 = 1;
  g_unk00961a58 = 0xf;
  g_unk00961a5c = 0x66;
  g_unk00961a60 = 0x121;
  g_unk00961a7c = 0x8f;
  g_unk00961a80 = 0x88;
  g_unk00961a84 = 0x89;
  g_unk00961a88 = 6;
  g_unk00961a8c = 0x8d;
  g_unk00961a90 = 0x66;
  g_unk00961a94 = 0x8e;
  g_anim0065cc10 = 0xdf;
  g_unk00961a9c = 0x119;
  g_unk00961aa0 = 0x122;
  g_unk00961aa4 = 0x10;
  g_unk00961aa8 = 0x11;
  g_unk00961ac0 = 0x11b;
  g_unk00961ac8 = 0x11d;
  g_unk00961acc = 0x11e;
  g_unk00961ad0 = 0x85;
  g_unk00961ad4 = 0x6a;
  g_unk00961ad8 = 0x10d;
  g_unk009618ac = 3;
  g_unk00961adc = 3;
  DAT_00961ae0 = 0xad;
  g_unk00961ae4 = 0x113;
  g_unk00961ae8 = 0x114;
  g_unk00961aec = 0x166;
  g_unk00961af0 = 0x167;
  g_unk00961af4 = 0x168;
  DAT_00961af8 = 0x169;
  g_unk00961afc = 0x16a;
  g_unk00961b00 = 0x16b;
  g_unk00961b04 = 1;
  g_unk00961b08 = 0xf;
  g_unk00961b10 = 0x9c;
  g_unk00961b14 = 0x153;
  g_unk00961b18 = 0x15c;
  g_unk00961b1c = 0x162;
  g_unk009619f4 = 0x19e;
  g_unk009619fc = 0x19f;
  g_unk00961a04 = 0x1a0;
  g_unk00960474 = 0x11;
  g_unk00960478 = 0x4f;
  g_unk0096047c = 0xc;
  g_unk00960480 = 0x18;
  g_unk00960484 = 0x23;
  g_unk00960488 = 0x2b;
  g_unk0096048c = 0x5b;
  g_unk00960490 = 0x55;
  g_unk00960494 = 0x43;
  g_unk00960538 = 0x65;
  g_unk00960498 = 0x4e;
  g_unk0096049c = 0;
  g_unk009604a0 = 0x1f;
  g_unk009604a4 = 0x45;
  g_unk009604a8 = 5;
  g_unk009604ac = 0x26;
  g_unk009604b0 = 0x27;
  g_unk009604b4 = 0x28;
  g_unk009604b8 = 0x78;
  g_unk009604bc = 0x59;
  g_unk009604c0 = 0x3b;
  g_unk009604c4 = 0x3c;
  g_unk009604c8 = 0x2d;
  g_unk009604cc = 0x64;
  LEGOCONTEXT_WEAPONIN = 6;
  LEGOCONTEXT_WEAPONOUT = 7;
  g_unk009604d8 = 0x20;
  g_unk009604dc = 0x57;
  g_unk009604e0 = 0x46;
  g_unk009604e4 = 0x6b;
  g_unk009604e8 = 0x6c;
  g_unk009604ec = 0x44;
  g_unk009604f0 = 0x6e;
  g_unk009604f4 = 0x6f;
  g_unk009604f8 = 0x33;
  LEGOCONTEXT_SUPERCARRY = 0x58;
  g_unk00960500 = 0;
  g_unk00960504 = 1;
  g_unk00960508 = 2;
  g_unk0096050c = 3;
  g_unk00960510 = 4;
  g_unk00960514 = 0xd;
  g_unk00960518 = 0xe;
  g_unk0096051c = 0x19;
  g_unk00960520 = 0x29;
  g_unk00960524 = 0x39;
  LEGOCONTEXT_SPECIALMOVE = 0x74;
  g_unk0096052c = 0x30;
  g_unk00960530 = 0x3e;
  g_unk00960534 = 0x62;
  g_unk0096053c = 0x63;
  g_unk00960540 = 0x4a;
  g_unk00960544 = 0xf;
  g_unk0096054c = 0x2f;
  g_unk00960550 = 0x66;
  g_unk00960554 = 0x67;
  LEGOCONTEXT_TECHNO = 0x51;
  g_unk0096055c = 0x47;
  g_unk00960560 = 0x35;
  g_unk00960568 = 0x48;
  g_unk0096056c = 0x49;
  g_unk00960570 = 0x7a;
  g_unk00960564 = 0x69;
  g_unk00960574 = 0x4b;
  g_unk00960578 = 0x1e;
  g_unk0096057c = 0x31;
  g_unk00960580 = 0x32;
  g_unk00960584 = 0x6d;
  g_unk00960588 = 0x70;
  g_unk0096058c = 0x17;
  g_unk00960590 = 0x3d;
  g_unk00960594 = 0x72;
  g_unk00960598 = 0x5a;
  g_unk0096059c = 0x5c;
  g_unk009605a0 = 0x61;
  g_unk009605a4 = 0x75;
  g_unk009605a8 = 0x36;
  g_unk009605ac = 0x2a;
  g_unk009605b0 = 0x76;
  g_unk009605b4 = 0x52;
  g_unk009605b8 = 0x77;
  g_unk009605bc = 0x6a;
  g_unk009605c0 = 0x73;
  g_unk009652d4 = 2;
  g_unk009652d8 = 3;
  g_unk009652dc = 5;
  g_unk00963084 = 0;
  g_unk00963088 = 1;
  g_unk0096308c = 2;
  g_unk009630cc = 0xd;
  g_unk00963094 = 0x14;
  g_unk009630a4 = 0xb;
  g_unk009630b4 = 0x12;
  g_unk009630b8 = 0x11;
  g_unk009630bc = 0x10;
  g_unk009630c0 = 0xa;
  g_unk0095f628 = 4;
  g_unk0095f62c = 2;
  g_unk009631a8 = 0x86;
  g_unk009631ac = 0x84;
  g_unk009631b0 = 0x85;
  g_unk009631b4 = 0x81;
  g_unk009631b8 = 0x82;
  g_unk009631bc = 0xb1;
  g_unk009631c0 = 0xad;
  g_unk009631c4 = 0xae;
  g_unk009631c8 = 0xaf;
  g_unk009631cc = 0xb0;
  g_unk009631d0 = 0x92;
  g_unk009631d4 = 0x9a;
  g_unk009631d8 = 0xa2;
  g_unk009631dc = 0xbc;
  g_unk00ab06d4 = 4;
  g_unk00963190 = 5;
  PlayerStartSplineIndex = 0;
  g_unk00a957fc = g_unk00936e6c[0];
  g_unk00a95800 = g_unk00936e6c[1];
  g_unk00a95804 = g_unk00936e6c[2];
  g_unk00a95808 = g_unk00936e6c[3];
  LEGOASCII_BIGARROW = g_unk00936e6c[4];
  g_unk009665f0 = 6;
  g_unk009665f4 = 7;
  g_unk009665f8 = 8;
  g_unk0096661c = 0x33;
  g_unk009665fc = 0x29;
  g_unk00966600 = 0x2a;
  g_unk00966604 = 0x2b;
  g_unk00966608 = 0x2c;
  g_unk0096660c = 0x2d;
  g_unk00966610 = 0x2e;
  g_unk00966614 = 0x2f;
  g_unk00966618 = 0x16;
  g_unk00966620 = 0x36;
  g_unk00966624 = 0x63;
  g_unk00966630 = 0x55;
  g_unk00966634 = 0x56;
  g_unk00966638 = 0x64;
  g_unk0096663c = 0x57;
  g_unk00966640 = 0x58;
  g_unk00966644 = 0x24;
  g_unk00966650 = 0x62;
  g_unk00966648 = 0x67;
  g_unk0096664c = 0x68;
  g_unk00966654[0] = 0x69;
  g_unk00966658 = 0x6a;
  g_unk0096665c = 0x6b;
  g_unk00966628 = 0x65;
  g_unk0096662c = 0x66;
  g_unk00960a2c[0] = 0x29;
  g_unk00960a2c[1] = 0x2a;
  g_unk00960a2c[2] = 0x2b;
  g_unk00960a2c[3] = 0x2c;
  g_unk00960a2c[4] = 0x2d;
  g_unk00960a2c[5] = 0x2e;
  g_unk00960a2c[6] = 0x2f;
  GizSpinnerGDeb_Fail[0] = 0x33;
  GizSpinnerGDeb_Fail[1] = 0;
  GizSpinnerGDeb_Fail[2] = 0x34;
  (*(void **)&g_unk00a97bb4) = (void *)FUN_00434000;
  (*(void **)&g_unk00acb084) = (void *)Unk_004321c0;
  g_unk00ac73ac = (void *)GizmoBlowup_TransformDraw_Game;
  g_unk00ac738c = (void *)GameBlowUpBlownUpFn_Batman;
  g_unk009c582c = 1;
  (*(void **)&g_cutAccept_acb808) = (void *)Unk_004332f0;
  if (g_unk00936e34 != 0) {
    g_unk00ab06e8 = (void *)Unk_004321d0;
  }
  g_unk00962c44 = 3.0f;
  g_unk00acd810 = 1;
  (*(void **)&ClimbCheckFn) = (void *)Unk_00432200;
  g_unk00965964 = -0.45f;
  (*(void **)&g_unk00ad1d58) = (void *)Unk_00432230;
  g_unk00965968 = -0.45f;
  (*(void **)&CanSuperCarryFn) = (void *)Unk_00432280;
  g_unk00aca78c = (void *)FUN_00432290;
  (*(void **)&g_unk00abe2ec) = (void *)Unk_004322d0;
  (*(void **)&g_unk00ac757c) = (void *)FUN_00432310;
  (*(void **)&g_unk00ace090) = (void *)FUN_00432330;
  (*(void **)&Player_ClearContextFn) = (void *)GameObject_Release_00432420;
  (*(void **)&SetPlayerControlFn) = (void *)FUN_00432780;
  g_unk00962ec8 = 0;
  g_unk00962ecc = 1;
  g_unk00aca004 = (void *)FUN_004e2810;
  (*(void **)&g_unk00ac9ff4) = (void *)FUN_004e29d0;
  g_unk00ac9ff8 = (void *)PartCollide_3D;
  (*(void **)&g_unkac9ffc) = (void *)FUN_004e2b10;
  g_unk00aca000 = (void *)FUN_004e3060;
  (*(void **)&g_unk00aca00c) = (void *)Unk_ReturnZero_004e3370;
  (*(void **)&g_unk00aca010) = (void *)Unk_004e3380;
  (*(void **)&g_unk00967808) = (void *)Unk_00433880;
  LEGOTHINGSSCENE_TER_SPINBASE = 0;
  LEGOTHINGSSCENE_TER_SPINARM = 1;
  g_unk0096004c = 9;
  (*(void **)&GizBuildit_AutoBuildPosFn) = (void *)GizBuildit_AutoBuildPos_Game;
  g_unk00abe20c = (void *)Attracto_SetBuildItStepTime;
  g_unk00abe214 = (void *)Unk_00432810;
  (*(void **)&Fighting_WeaponInActionFn) = (void *)Unk_00432840;
  (*(void **)&Fighting_WeaponOutActionFn) = (void *)Unk_00432850;
  g_unk009631e0 = 0xb6;
  g_unk009631e4 = 0xb6;
  g_unk009631e8 = 0xb7;
  g_unk009631ec = 0x2c;
  g_unk009631f4 = 0xd;
  g_unk009631f8 = 0xe;
  g_unk009631fc = 0xf;
  g_unk00963200[0] = 0x10;
  g_unk00963200[1] = 0x11;
  g_unk00963200[2] = 0x12;
  g_unk00963200[3] = 0x13;
  g_unk00963200[4] = 0x14;
  g_unk00963200[5] = 0x15;
  g_unk00963200[6] = 0x16;
  g_unk00963200[7] = 0x17;
  g_unk00963200[8] = 0x18;
  g_unk00963224 = 0x19;
  g_unk00963228 = 0x1a;
  g_unk0096322c = 0x1b;
  g_unk00963234 = 0x55;
  (*(void **)&g_unk00abe2e8) = (void *)Unk_GetDefaultSfx;
  (*(void **)&g_unk00ab39a4) = (void *)Unk_004323f0;
  Grass_Available = 1;
  PauseGame_ExtraCodeFn = (void *)FUN_00432ea0;
  (*(void **)&g_unk00acb6c4) = (void *)Hub_PanelBusy;
  (*(void **)&GizBuildIt_CanStartBuildingFn) = (void *)FUN_00432f70;
  GizBuildIt_FinishFn = (void *)FUN_004374e0;
  g_unk00acd770 = (void *)Unk_00433110;
  g_unk00a97d48 = (void *)FUN_00432ff0;
  Game_100PercentFn = (void *)FUN_004375c0;
  Game_AllGoldBricksFn = (void *)Unk_00433120;
  (*(void **)&LastSafePosExtraFn) = (void *)Unk_00433130;
  (*(void **)&g_unk00a95da0) = (void *)FUN_00433150;
  (*(void **)&g_unk00a97d68) = (void *)Unk_004332c0;
  (*(void **)&g_unk00abe2e4) = (void *)Unk_004332d0;
  (*(void **)&g_unk00ac73b0) = (void *)Unk_00433570;
  g_unk00acd9cc = 0xf4240;
  MatrixReflection_CanOverrideFn = Unk_004332e0;
  (*(void **)&g_unk00abe2d8) = (void *)Unk_00433300;
  g_unk00aca1fc = (void *)FUN_00433310;
  (*(void **)&g_unk00ac6f44) = (void *)Unk_00433420;
  Arcade_TextCrawlID = 0x1f1;
  Arcade_TextCrawlParagraphs = 2;
  (*(void **)&g_unk00acd9c0) = (void *)Unk_00433460;
  g_unk009631f0 = 0x96;
  g_unk00ad0c00 = (void *)FUN_004334d0;
  (*(void **)&g_unk00ac6efc) = (void *)Unk_004335a0;
  g_unk00abe2dc = (void *)Unk_004335d0;
  g_unk00abe2e0 = (void *)Unk_004335e0;
  g_unk00ad117c = &g_unk009cd7ec;
  ZipUp_State = &g_unk009375cc;
  (*(void **)&g_unk00ad1dc4) = (void *)Unk_00433850;
  g_unk00a95da8 = (void *)FUN_00433c40;
  LoadGameAudioSfx("audio\\sfx.txt", (i32)Unk_00433de0, (i32)Unk_00433df0);
  (*(void **)&Player_ToggleSubCharacterFn) = (void *)FUN_004329d0;
  (*(void **)&Player_ToggledCharacterFn) = (void *)FUN_00432c60;
  g_unk00960674 = 8;
  g_unk00960678 = 0xc;
  g_unk00ab3990 = 1;
  g_unk00ace0a4 = (void *)AnimSfxPlay_00432df0;
  g_unk00ace098 = 1;
  g_unk00ace0ac = 1;
  g_unk00ace0b0 = 1;
  g_unk00aca90c = g_unk00937d84;
  g_unk00aca908 = 1;
  FUN_005a64b0(&g_unk009373cc);
  HubAreaInfo_Set(g_unk0093ea80);
  HubEpisodeInfo_Set(g_unk0093f2c0);
  g_unk009cb0b0 = 1;
  g_unk009cb0ac = 1;
  g_unk00ad10ac = 1;
  g_unk00ad10b0 = 0;
  g_unk00ad10b4 = 0;
  ShardSys_Init(&g_unk009375c0);
  g_unk00ac7444 = 2.0f;
  g_unk00ac7448 = 2.0f;
  g_unk00965064 = 0.75f;
  g_unk00965068 = 1.5f;
  g_unk0096506c = 1.75f;
  g_unk00abe2f0 = 0.1f;
  g_unk00966a78 = g_unk00937604;
  g_unk00960be4 = 0.5f;
  g_unk00acd814 = g_unk0095f728;
  POWERUP_TEXTID = g_unk009cdaa8;
  g_unk00ac73b4 = 1;
  HudScoreScale = (f32)(HudScoreScale * 1.1999999284744263);
  g_unk00965308 = (f32)(g_unk00965308 * 1.1999999284744263);
  g_unk00965314 = 0.0f;
  DetonatorSys_Init(12, 0x26, 0x27, 0x28, 0, &permbuffer_ptr, permbuffer_end);
  DetonatorSys_RegisterCallbacks(
      ((void (*)(DETONATOR_s *, float &))FUN_0050a950));

  nuvec_s offset;
  DETONATORTYPE type;
  offset.z = 0.0f;
  offset.x = 0.0f;
  offset.y = 0.15f;
  type.u08 = 0;
  type.f00 = 10.0f;
  type.f04 = 0.0f;
  type.u0a = 0xd3;
  type.light = 0xd6;
  type.u0e = 0xd5;
  type.v10 = offset;
  type.u2a = -1;
  type.u28 = -1;
  type.name[0] = 0;
  type.u1e = 0x84;
  type.u24 = -1;
  type.u20 = -1;
  type.u22 = 0x85;
  type.u26 = 0x86;
  type.callback = NULL;
  DetonatorSys_RegisterType(&type);

  type.f00 = 15.0f;
  type.f04 = 1.0f;
  type.u08 = 0xf;
  type.u0e = -1;
  type.light = -1;
  type.u0a = -1;
  type.v10 = v000;
  type.u28 = id_PENGUIN_BOMB;
  type.u2a = 3;
  NuStrCpy(type.name, "PengDetonator");
  type.u1e = 0x87;
  type.u20 = 0x87;
  type.u22 = -1;
  type.u24 = 0x88;
  type.u26 = 0x86;
  type.callback = (void *)FUN_0050bc50;
  DetonatorSys_RegisterType(&type);

  type.f00 = 5.0f;
  type.f04 = 0.0f;
  type.u08 = 1;
  type.u0e = -1;
  type.light = -1;
  type.u0a = -1;
  type.v10 = v000;
  type.u28 = -1;
  type.u2a = 1;
  NuStrCpy(type.name, "TechDecoy");
  type.u26 = -1;
  type.u24 = -1;
  type.u22 = -1;
  type.u20 = -1;
  type.u1e = -1;
  type.callback = NULL;
  DetonatorSys_RegisterType(&type);

  g_unk00965488 = 1.75f;
  g_unk0096548c = 0.25f;
  (*(void **)&g_unk00ace078) = (void *)Unk_004334c0;
  (*(void **)&g_unk00ace074) = (void *)FUN_00433e00;
  (*(void **)&g_unk00ab08a0) = (void *)FUN_0040f1e0;
  (*(void **)&g_unk00ab08a4) = (void *)FUN_0040e790;
  (*(void **)&g_unk00ab08a8) = (void *)Unk_0040f840;
  dat_00aca904 = 1;
  RegisterTransformTypes(g_unk009450e4, 2);
  RegisterTorpedoTypes(g_unk00944fd4, 4);
  g_unk00a9585c = &g_unk009cd6ec;
  g_unk00a95860 = &g_unk009cd6f0;
  if (g_unk009cd6f8 != 0 && g_unk009cd6f8 != tUNKNOWN) {
    (*(char **)&g_unk00acb7f0) = TTab[g_unk009cd6f8];
  }
  g_unk00965614 = 2.0f;
  g_unk00acb7e0 = 1;
  g_unk00ace094 = 1;
  g_unk00960e04 = 0x1a9;
  g_unk009cceb0 = 1;
  g_unk009cceb4 = 1;
  g_unk00960a28 = 7;
  NuStrCpy(g_unk00963c98, "stuff\\icons\\batman_icons_all.gsc");
  g_unk0095fc20 = 2;
  (*(void **)&g_unk00a95d9c) = (void *)NearbyPlayerCheck_00432eb0;
  Unk009cb0ec = 1;
  (*(void **)&g_unk009638ac) = (void *)FUN_00433f50;
  (*(void **)&g_unk00a95d88) = (void *)Unk_00433870;
  (*(void **)&g_unk00a95d8c) = (void *)Unk_00433860;
  (*(void **)&g_unk009363ac) = g_unk00936eb0;
  g_unk009c34f8 = 1;
  g_unk00ac73a8 = 1;
  g_unk00ad39dc = (void *)FUN_004159b0;
  for (i = 0; i < CheatSystem->count; i++) {
    if ((CheatSystem->entries[i].cheat->flags & 0x1000000) == 0) {
      COMPLETIONPOINTS += g_unk00ab08f8;
      CompletionPointInfo[4] += g_unk00ab08f8;
    }
  }
  for (i = 0; i < g_unk00ab0908; i++) {
    COMPLETIONPOINTS += g_unk00ab0900;
    CompletionPointInfo[6] += g_unk00ab0900;
    GOLDBRICKPOINTS++;
  }
  g_unk00a95818 = &tNULL;
  g_unk00a9581c = &tUNKNOWN;
  g_unk00a95824 = &g_unk009cd71c;
  g_unk00a95828 = &g_unk009cd878;
  g_unk00a9582c = &g_unk009cd7b8;
  g_unk00a95830 = &g_unk009cd768;
  g_unk00a95834 = &g_unk009cd8dc;
  g_unk00a95838 = &g_unk009cd74c;
  g_unk00a9583c = &g_unk009cd710;
  g_unk00a95840 = &g_unk009cd904;
  g_unk00a95844 = &g_unk009cd6f4;
  g_unk00a95848 = &g_unk009cd738;
  g_unk00a9584c = &g_unk009cd7bc;
  g_unk00a95850 = &g_unk009cd758;
  g_unk00a95854 = &g_unk009cd870;
  g_unk00a95858 = &g_unk009cd760;
  g_unk00a9586c = &g_unk009cd770;
  g_unk00a95870 = &g_unk009cd720;
  g_unk00a95874 = &tON;
  g_unk00a95878 = &tOFF;
  g_unk00a9587c = &g_unk009cd790;
  g_unk00a95868 = &g_unk009cd708;
  g_unk00967724 = 0x85;
  g_unk00967728 = 0x84;
  g_unk0096772c = 0xb5;
  g_unk00967730 = 0xad;
  g_unk00960b00 = 0x39;
  g_unk00960b04 = 0x3b;
  g_unk00960b08 = 0x33;
  g_unk00960b0c = 0x34;
  g_unk00960b10 = 0x46;
  g_unk00961664 = 2;
  g_unk00965318[0] = 0x9a;
  g_unk0096531c = 0x9a;
  (*(void **)&g_unk00acd9ac) = (void *)GetRandomCoinType;
  g_unk00acd9b0 = (void *)FUN_0048de90;
  g_unk00acd9b4 = (void *)FUN_0048ee10;
}
