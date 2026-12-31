// batman/unk_00431950.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "unk_00431950.h"
#include "../gameapi/addpart_unk.h"
#include "../gameapi/apiobject_load.h"
#include "../gameapi/area_unk.h"
#include "../gameapi/characterdata_unk.h"
#include "../gameapi/cheat_types.h"
#include "../gameapi/cheats_unk.h"
#include "../gameapi/cheatsystem_unk.h"
#include "../gameapi/customiser_settings_unk.h"
#include "../gameapi/cutscene/cutscene_types.h"
#include "../gameapi/detonator_unk.h"
#include "../gameapi/edata_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/fadesys_unk.h"
#include "../gameapi/gameanim_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/gamecharacterdata_unk.h"
#include "../gameapi/gamemsg_unk.h"
#include "../gameapi/gameobject1144_unk.h"
#include "../gameapi/gameobject_unk.h"
#include "../gameapi/gamepads_unk.h"
#include "../gameapi/gizbuildit_unk.h"
#include "../gameapi/gizmoblowup_unk.h"
#include "../gameapi/gizobstacle_unk.h"
#include "../gameapi/levelprogress_unk.h"
#include "../gameapi/lighting_unk.h"
#include "../gameapi/lightningmanager_unk.h"
#include "../gameapi/mission_unk.h"
#include "../gameapi/rail_unk.h"
#include "../gameapi/statuspacket_unk.h"
#include "../gameapi/supercounter_unk.h"
#include "../gameapi/timer_unk.h"
#include "../gameapi/unk_0060f530.h"
#include "../gameapi/unk_006410c0.h"
#include "../gameapi/zipup_unk.h"
#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "adaptivedifficulty_unk.h"
#include "attracto_unk.h"
#include "batman_types.h"
#include "gamesave_unk.h"
#include "leveldata_unk.h"
#include "nufpjmp_unk.h"
#include "tempoptions_unk.h"
#include "torpedopacket_unk.h"
#include "worldapiobjsys_unk.h"
#include "worldinfo_type_unk.h"
#include <stddef.h>
struct AIGROUP_s;
struct CUTINFO_s;
struct AITRIGGERSETSYS_s;
struct AITRIGGERSET_s;

// Points per kind: 0 super story, 1 area, 2 character, 3 mission, 4 cheat,
// 5 hint, 6 gold brick.
struct PointInfo00434630 {
  i32 total[7];
  i32 got[7];
};

i32 g_unk00935e34 = 1;
i32 g_unk00935e38 = 1;
f32 g_unk00935e3c = 0.01f;
f32 g_unk00935e40 = -0.025f;
// Settings by adaptive difficulty level.
i8 g_unk00935e54[5][4] = {
    {0, 0, 0, 0}, {1, 0, 0, 0}, {1, 1, 0, 0}, {1, 1, 1, 0}, {1, 1, 1, 1}};
i8 (*g_unk00935e68)[4] = g_unk00935e54;
// Menu arrows and the like.
extern i16 g_unk009cc838;
extern CHEAT_s g_unk00935f10[71];
extern i16 g_unk009cc950;
extern i16 g_unk009cc9b0;
extern i16 g_unk009cc9b4;
extern i16 g_unk009cc9b8;
extern i16 g_unk009cc9bc;
extern i16 g_unk009cc9c4;
extern i16 g_unk009cc9c8;
extern i16 g_unk009cc9cc;
extern i16 g_unk009cc9d0;
struct Unk433910Obj;
struct Unk433b50Obj;
u32 Unk_00433910(void *context, Unk433910Obj *obj, u32 flags);
void FUN_00433970(Unk433b50Obj *obj, NUVEC *position);
void FUN_00433b50(Unk433b50Obj *obj, NUVEC *position);
char *g_unk00935e6c[5] = {"\xc2\xab", "\xc2\xa3", "<", ">", "\xc2\xa4"};
// The videos, with their names in the menu.
Trailer004b01d0 g_unk00935e80[6] = {
    {"demointro", &g_unk009cc838},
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
EXTRAMODEL g_unk00935eb0[7] = {
    {&id_BATMAN, -1, &id_GLIDEPACK},
    {&id_BATGIRL, -1, &id_GLIDEPACK},
    {0, 0xc, &id_WHIP},
    {&id_CATWOMAN2, -1, &id_WHIP},
    {&id_PENGUIN, -1, &id_UMBRELLA},
    {&id_PENGUIN, -1, &id_PENGUIN_BOMB},
    {0, -1, 0},
};
extern CHEAT_s g_unk00935f10[71];
CutDrawSystem g_unk00935f04 = {&g_unk00935f10[CHEAT_DISGUISES], 0xffffffff,
                               0xce};
struct CHEAT_s;
extern i16 g_unk009cc9d8;
extern i16 g_unk009ccabc;
extern i16 g_unk009cc9dc;
extern i16 g_unk009ccac8;
extern i16 g_unk009ccab8;
extern i16 g_unk009ccacc;
extern i16 g_unk009cca18;
extern i16 g_unk009ccae4;
extern i16 g_unk009ccb3c;
extern i16 g_unk009ccb38;
extern i16 g_unk009ccae0;
extern i16 g_unk009ccaec;
extern i16 g_unk009ccb10;
extern i16 g_unk009ccaf0;
extern i16 g_unk009ccaf4;
extern i16 g_unk009ccafc;
extern i16 g_unk009ccae8;
extern i16 g_unk009ccb04;
extern i16 g_unk009ccb28;
extern i16 g_unk009ccb14;
extern i16 g_unk009ccb08;
extern i16 g_unk009ccb18;
extern i16 g_unk009ccb0c;
extern i16 g_unk009ccb1c;
extern i16 g_unk009ccb24;
extern i16 g_unk009ccb00;
extern i16 g_unk009ccaf8;
extern i16 g_unk009ccb20;
extern i16 g_unk009cc9e0;
extern i16 g_unk009cc9e4;
extern i16 g_unk009ccab4;
extern i16 g_unk009ccad8;
extern i16 g_unk009cc9e8;
extern i16 g_unk009cc9ec;
extern i16 g_unk009ccad0;
extern i16 g_unk009cc9f0;
extern i16 g_unk009cc9f4;
extern i16 g_unk009cc9f8;
extern i16 g_unk009cc9fc;
extern i16 g_unk009cca00;
extern i16 g_unk009cca04;
extern i16 g_unk009cca08;
extern i16 g_unk009cca0c;
extern i16 g_unk009ccadc;
extern i16 g_unk009ccad4;
extern i16 g_unk009cca10;
extern i16 g_unk009ccb2c;
extern i16 g_unk009ccb30;
extern i16 g_unk009ccb40;
extern i16 g_unk009ccb44;
extern i16 g_unk009ccb48;
extern i16 g_unk009ccb4c;
extern i16 g_unk009ccb50;
extern i16 g_unk009cca14;
extern i16 g_unk009ccb34;
extern i16 g_unk009cca1c;
extern i16 g_unk009cca48;
extern i16 g_unk009cca20;
extern i16 g_unk009cca24;
extern i16 g_unk009cca28;
extern i16 g_unk009cca2c;
extern i16 g_unk009cca30;
extern i16 g_unk009cca34;
extern i16 g_unk009cca38;
extern i16 g_unk009cca3c;
extern i16 g_unk009cca40;
extern i16 g_unk009cca44;
extern i16 g_unk009cca4c;
extern i16 g_unk009cca50;
extern i16 g_unk009cca54;
extern i16 g_unk009cca58;
// The cheats. Code reaches them by number from the first, so they stay together
// and in this order.
CHEAT_s g_unk00935f10[71] = {
    {"extratoggle", &g_unk009cc9d8, 0x100},
    {"poo", &g_unk009ccabc, 0},
    {"disguises", &g_unk009cc9dc, 0},
    {"daisychains", &g_unk009ccac8, 0},
    {"c3pobits", &g_unk009ccab8, 0},
    {"towdeathstar", &g_unk009ccacc, 0},
    {"silhouettes", &g_unk009cca18, 0x1},
    {"beepbeep", &g_unk009ccae4, 0},
    {"hitbubbles", &g_unk009ccb3c, 0},
    {"icerink", &g_unk009ccb38, 0x20000000},
    {"supergonk", &g_unk009ccae0, 0},
    {"poomoney", &g_unk009ccaec, 0x200000},
    {"walkietalkiedisable", &g_unk009ccb10, 0},
    {"powerbrickdetector", &g_unk009ccaf0, 0x40000},
    {"superslap", &g_unk009ccaf4, 0},
    {"forcezipup", &g_unk009ccafc, 0x800000},
    {"coinmagnet", &g_unk009ccae8, 0x238000},
    {"disarmtroopers", &g_unk009ccb04, 0},
    {"characterstuds", &g_unk009ccb28, 0x200000},
    {"perfectdeflect", &g_unk009ccb14, 0x100000},
    {"explodingblasterbolts", &g_unk009ccb08, 0},
    {"forcepull", &g_unk009ccb18, 0},
    {"vehiclesmartbomb", &g_unk009ccb0c, 0},
    {"superastromech", &g_unk009ccb1c, 0},
    {"superjedislam", &g_unk009ccb24, 0},
    {"superthermaldetonator", &g_unk009ccb00, 0},
    {"deflectbolts", &g_unk009ccaf8, 0xb0000},
    {"darkside", &g_unk009ccb20, 0},
    {"superblasters", &g_unk009cc9e0, 0x32002},
    {"fastforce", &g_unk009cc9e4, 0x412000},
    {"supersabres", &g_unk009ccab4, 0x12400},
    {"tractorbeam", &g_unk009ccad8, 0x20000},
    {"invincibility", &g_unk009cc9e8, 0x32080},
    {"scorex2", &g_unk009cc9ec, 0x230004},
    {"selfdestruct", &g_unk009ccad0, 0},
    {"fastbuild", &g_unk009cc9f0, 0x16000},
    {"scorex4", &g_unk009cc9f4, 0x200008},
    {"regenerate", &g_unk009cc9f8, 0x33000},
    {"minikitdetector", &g_unk009cc9fc, 0x200},
    {"scorex6", &g_unk009cca00, 0x200010},
    {"superzapper", &g_unk009cca04, 0x2000},
    {"rockets", &g_unk009cca08, 0x2000},
    {"scorex8", &g_unk009cca0c, 0x200020},
    {"superewokcatapult", &g_unk009ccadc, 0},
    {"infinitetorpedos", &g_unk009ccad4, 0},
    {"scorex10", &g_unk009cca10, 0x200040},
    {"fastdig", &g_unk009ccb2c, 0x8012000},
    {"fastmechanic", &g_unk009ccb30, 0x10012000},
    {"instantcablezap", &g_unk009ccb40, 0},
    {"superfreeze", &g_unk009ccb44, 0},
    {"immunetofreeze", &g_unk009ccb48, 0},
    {"extrahearts", &g_unk009ccb4c, 0},
    {"alwaysscoremultiply", &g_unk009ccb50, 0x200000},
    {"adaptivedifficulty", &g_unk009cca14, 0x1000000},
    {"sonardisable", &g_unk009ccb34, 0x2000000},
    {"sonar360", &g_unk009cca1c, 0x2000000},
    {"sonarbats", &g_unk009cca48, 0x2000000},
    {"moredetonators", &g_unk009cca20, 0x2000000},
    {"glideslam", &g_unk009cca24, 0x42000000},
    {"magnetmove", &g_unk009cca28, 0x2000000},
    {"attractospeed", &g_unk009cca2c, 0x82000000},
    {"technodecoy", &g_unk009cca30, 0x2000000},
    {"heataura", &g_unk009cca34, 0x2000000},
    {"morebatarangtargets", &g_unk009cca38, 0x2000000},
    {"batarangmaxdmg", &g_unk009cca3c, 0x2000000},
    {"fastbatarangs", &g_unk009cca40, 0x2000000},
    {"sharddetector", &g_unk009cca44, 0x102000000ULL},
    {"fastgrapple", &g_unk009cca4c, 0x202000000ULL},
    {"flamingbatarangs", &g_unk009cca50, 0x2000000},
    {"freezingbatarangs", &g_unk009cca54, 0x2000000},
    {"armourplating", &g_unk009cca58, 0x2000000},
};
CHARVARIANT g_unk00936394[14] = {
    {"weirdo"}, {"stormtrooper"}, {"fett"},     {"battledroid"}, {"clone"},
    {"tie"},    {"luke"},         {"critter"},  {"henchman"},    {"police"},
    {"civvy"},  {"joker"},        {"catwoman"}, {"wreckingball"}};
extern Unk5a6490Entry g_unk009363d0[3];
Unk5a6490Block g_unk009363cc = {g_unk009363d0};
Unk5a6490Entry g_unk009363d0[3] = {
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
i16 g_unk009365b0[8] = {'0', '1', '2', '3', '4', '5', '6', -1};
struct Unk0040c390Obj;
static void Unk_004335f0(Unk0040c390Obj *obj, u32 *out);
SHARDSYS g_unk009365c0 = {g_unk009365b0, (void *)Unk_004335f0, 0};
ZIPUPSTATE g_unk009365cc = {
    61,      63,   65,      0xffff, 0xffff, 0xffff, {0.0f, -0.1143f, -0.0859f},
    0.8896f, 0.0f, 1.9884f, 0.0f,   1.439f, 0.84f,  {1},
    -1};
u16 g_unk00936604[2] = {46, 47};
extern i16 g_unk009cc9b0;
extern i16 g_unk009cc9b4;
extern i16 g_unk009cc9b8;
extern i16 g_unk009cc9bc;
extern i16 g_unk009cc9c4;
extern i16 g_unk009cc9c8;
extern i16 g_unk009cc9cc;
extern i16 g_unk009cc9d0;
extern i16 g_unk009cc9ac;
extern i16 g_unk009cc9c0;
SUIT_s g_unk00936608[10] = {
    {"batman",
     "batgirl",
     "batman",
     0,
     &g_unk009cc9ac,
     0,
     98,
     98,
     -1,
     {0x100919, 0x100919, 0x100919, 0x100919, 0x110008},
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
     &g_unk009cc9b0,
     1,
     98,
     105,
     -1,
     {0x40448c, 0x40448c, 0x40448c, 0x40448c, 0x480008},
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
     &g_unk009cc9b4,
     770,
     98,
     97,
     -1,
     {0x100819, 0x100819, 0x100819, 0x100819, 0x110008},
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
     &g_unk009cc9b8,
     772,
     98,
     99,
     -1,
     {0x80a029, 0x80a029, 0x80a029, 0x80a029, 0x828008},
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
     &g_unk009cc9bc,
     8,
     98,
     104,
     -1,
     {0x20124a, 0x20124a, 0x20124a, 0x20124a, 0x240008},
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
     &g_unk009cc9c0,
     0,
     114,
     114,
     -1,
     {0x200399, 0x200399, 0x200399, 0x200399, 0x20018},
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
     &g_unk009cc9c4,
     272,
     114,
     119,
     -1,
     {0x404589, 0x404589, 0x404589, 0x404589, 0x44008},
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
     &g_unk009cc9c8,
     288,
     114,
     116,
     -1,
     {0x9199, 0x9199, 0x9199, 0x9199, 0x108018},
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
     &g_unk009cc9cc,
     64,
     114,
     109,
     -1,
     {0x2999, 0x2999, 0x2999, 0x2999, 0x82018},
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
     &g_unk009cc9d0,
     384,
     114,
     100,
     -1,
     {0x10399, 0x10399, 0x10399, 0x10399, 0x30018},
     {0x10220, 0x10220, 0x10220, 0x10220},
     0,
     0,
     0,
     0,
     0},
};
struct AREADATA_s;
extern i32 g_unk009c9904;
extern AREADATA_s *AREA_9c9908;
extern AREADATA_s *AREA_9c98f8;
extern AREADATA_s *AREA_9c98fc;
extern struct AREADATA_s *AREA_9c9900;
Unk004e59a0Ent g_unk00936928[55] = {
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
    {873, 1, -1, &g_unk009c9904, 11000},
    {874, 1, -1, &AREA_9c9908, 12000},
    {875, 1, -1, &AREA_9c98f8, 13000},
    {876, 1, -1, &AREA_9c98fc, 14000},
    {877, 1, -1, &AREA_9c9900, 15000},
    {878, 1, -1, &g_unk009c9904, 16000},
    {879, 1, -1, &AREA_9c9908, 17000},
    {880, 1, -1, &AREA_9c98f8, 18000},
    {881, 1, -1, &AREA_9c98fc, 19000},
    {882, 1, -1, &AREA_9c9900, 20000},
    {883, 1, -1, &g_unk009c9904, 21000},
    {884, 1, -1, &AREA_9c9908, 22000},
    {885, 1, -1, &AREA_9c98f8, 23000},
    {886, 1, -1, &AREA_9c98fc, 24000},
    {887, 1, -1, &AREA_9c9900, 25000},
    {888, 1, -1, &g_unk009c9904, 26000},
    {889, 1, -1, &AREA_9c9908, 27000},
    {890, 1, -1, &AREA_9c98f8, 28000},
    {891, 1, -1, &AREA_9c98fc, 29000},
    {892, 1, -1, &AREA_9c9900, 30000},
    {893, 1, -1, &g_unk009c9904, 31000},
    {894, 1, -1, &AREA_9c9908, 32000},
    {895, 1, -1, &AREA_9c98f8, 33000},
    {896, 1, -1, &AREA_9c98fc, 34000},
    {897, 1, -1, &AREA_9c9900, 35000},
    {898, 1, -1, &g_unk009c9904, 36000},
    {899, 1, -1, &AREA_9c9908, 37000},
    {900, 1, -1, &AREA_9c9908, 38000},
    {901, 1, -1, &AREA_9c9908, 39000},
    {902, 1, -1, &AREA_9c9908, 40000},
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
extern i16 id_WEIRDO1;
extern i16 id_WEIRDO2;
extern i16 id_BAT;
extern i16 id_JOKER_GOON_GUN;
extern i16 id_ALFRED;
extern i16 id_PENGUIN_GOON_GUN;
extern i16 id_RIDDLER_GOON_GUN;
i16 *g_unk00936bbc[8] = {
    &id_BAT,    &id_JOKER_GOON_GUN,   &id_WEIRDO1,          &id_WEIRDO2,
    &id_ALFRED, &id_PENGUIN_GOON_GUN, &id_RIDDLER_GOON_GUN, 0};
char *g_unk00936bdc = "credits";
// The last entry ends the table.
SECURITYDOORTYPE_s g_unk00936be0[3] = {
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
     0.0f,
     0.0f,
     0.0f,
     0.0f,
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
     0.0f,
     0.0f,
     0.0f,
     0.0f,
     0,
     0,
     0.0f,
     0.0f},
    {0},
};
struct LEVELDATA_s;
extern LEVELDATA_s *BatcaveLevels[6];
Unk60f530Entry g_unk00936d84[5] = {
    {(i32 *)BatcaveLevels, 4, 0x232},
    {(i32 *)BatcaveLevels, 8, 0x16d},
    {(i32 *)BatcaveLevels, 0x10, 0x16d},
    {(i32 *)BatcaveLevels, 0x20, 0x16d},
    {0, 0, 0},
};
u32 g_936dc0 = 204;
u32 g_936dc4 = 205;
extern i16 g_unk009cc950;
CHEATENTRY_s g_unk00936dc8[37] = {
    {&g_unk00935f10[53], 0, "------", -1, 0, 0, 0, 0},
    {&g_unk00935f10[6], 10000, "YK4TPH", -1, "shopextra01", 0, 0, 0},
    {&g_unk00935f10[7], 20000, "RAFTU8", -1, "shopextra02", 0, 0, 0},
    {&g_unk00935f10[9], 30000, "KLKL4G", -1, "shopextra03", 0, 0, 0},
    {&g_unk00935f10[2], 40000, "GEC3MD", -1, "shopextra04", 0, 0, 0},
    {&g_unk00935f10[0], 50000, "EWAW7W", -1, "shopextra05", 0, 0, 0},
    {&g_unk00935f10[33], 1000000, "N4NR3E", -1, "brickextra01", 0, 0, 0},
    {&g_unk00935f10[36], 2000000, "CX9MAT", -1, "brickextra02", 0, 0, 0},
    {&g_unk00935f10[39], 3000000, "MLVNF2", -1, "brickextra03", 0, 0, 0},
    {&g_unk00935f10[42], 4000000, "WCCDB9", -1, "brickextra04", 0, 0, 0},
    {&g_unk00935f10[45], 5000000, "18HW07", -1, "brickextra05", 0, 0, 0},
    {&g_unk00935f10[16], 100000, "LK2DY4", -1, "brickextra07", 0, 0, 0},
    {&g_unk00935f10[18], 200000, "DY13BD", -1, "brickextra08", 0, 0, 0},
    {&g_unk00935f10[38], 300000, "ZXGH9J", -1, "brickextra09", 0, 0, 0},
    {&g_unk00935f10[13], 400000, "MMN786", -1, "brickextra10", 0, 0, 0},
    {&g_unk00935f10[52], 500000, "9LRGNB", -1, "brickextra10", 0, 0, 0},
    {&g_unk00935f10[35], 100000, "GHJ2DY", -1, "brickextra06", 0, 0, 0},
    {&g_unk00935f10[50], 200000, "JXUDY6", -1, "brickextra11", 0, 0, 0},
    {&g_unk00935f10[37], 300000, "HJH7HJ", -1, "brickextra13", 0, 0, 0},
    {&g_unk00935f10[51], 400000, "ML3KHP", -1, "brickextra14", 0, 0, 0},
    {&g_unk00935f10[32], 500000, "WYD5CP", -1, "brickextra15", 0, 0, 0},
    {&g_unk00935f10[67], 10000, "RM4PR8", -1, "suitupgrade01", &g_unk009cc950,
     0, 0},
    {&g_unk00935f10[65], 20000, "JRBDCB", -1, "suitupgrade02", &g_unk009cc950,
     0, 0},
    {&g_unk00935f10[63], 30000, "XWP645", -1, "suitupgrade03", &g_unk009cc950,
     0, 0},
    {&g_unk00935f10[68], 40000, "D8NYWH", -1, "suitupgrade04", &g_unk009cc9b0,
     0, 0},
    {&g_unk00935f10[58], 50000, "BBD7BY", -1, "suitupgrade05", &g_unk009cc9b4,
     0, 0},
    {&g_unk00935f10[57], 10000, "TNTN6B", -1, "suitupgrade06", &g_unk009cc9b8,
     0, 0},
    {&g_unk00935f10[70], 20000, "N8JZEK", -1, "suitupgrade07", &g_unk009cc9b8,
     0, 0},
    {&g_unk00935f10[54], 30000, "THTL4X", -1, "suitupgrade08", &g_unk009cc9bc,
     0, 0},
    {&g_unk00935f10[55], 40000, "TL3EKT", -1, "suitupgrade09", &g_unk009cc9bc,
     0, 0},
    {&g_unk00935f10[56], 50000, "XFP4E2", -1, "suitupgrade10", &g_unk009cc9bc,
     0, 0},
    {&g_unk00935f10[69], 10000, "XPN4NG", -1, "suitupgrade11", &g_unk009cc9c4,
     0, 0},
    {&g_unk00935f10[61], 20000, "TQ09K3", -1, "suitupgrade12", &g_unk009cc9c8,
     0, 0},
    {&g_unk00935f10[59], 30000, "ZOLM6N", -1, "suitupgrade13", &g_unk009cc9cc,
     0, 0},
    {&g_unk00935f10[60], 40000, "EVG26J", -1, "suitupgrade14", &g_unk009cc9d0,
     0, 0},
    {&g_unk00935f10[66], 50000, "KHJ544", -1, "suitupgrade15", &g_unk009cc9d0,
     0, 0},
    {0, 0, "", 0, 0, 0, 0, 0},
};
LEVELSPLINE g_unk009371d8[26] = {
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
Unk426270Sc g_unk00937378[750] = {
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
f32 g_unk009394a4 = 30.0f;
f32 g_unk009394a8 = 0.1f;
i32 g_unk009394ac = 5;
f32 g_unk009394b0 = 0.5f;
i32 g_unk009394c4[2] = {-1, -1};
char *g_unk009394d0[400] = {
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
char *g_unk00939b10[64] = {"PART_BLACK_3", "DRAG_PART_1",   "RED_BRICK",
                           "PART_ICE",     "PART_PURPLE_2", "RUBBISH"};
struct Unk0040c390Obj;
struct AREADATA_s;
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
CUSTOMISERSLOT_s *g_unk009c49d0 = 0;
ADAPTIVEDIFFICULTY adaptivedifficulty = {0};
GAMESAVE_s *g_unk009c49e0 = 0; // the save as it was when the level began
nuvec_s g_unk009c49e4 = {0};
Save4_00434120 TempOptions = {0};
i32 g_unk009c4a00 = 0;
i32 g_unk009c4a04 = 0;
i32 LSW1 = 0;
i32 g_unk009c4a0c = 0;
i32 NewMode = 0;
f32 g_unk009c4a14 = 0.0f;
i16 *g_unk009c4a18[1] = {0};
PointInfo00434630 g_unk009c4a1c = {0};
i32 g_unk009c4a54 = 0;
i32 g_unk009c4a58 = 0;
i32 g_unk009c4a5c = 0;
i32 g_unk009c4a60 = 0;
i32 g_unk009c4a64 = 0;
struct RIPPLE_SET;
RIPPLE_SET *g_unk009c4b24 = 0;
f32 g_unk009c4b30 = 0.0f;
f32 g_unk009c4b34 = 0.0f;

static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct Get4_00431a60 {
  int pad0;
  int v;
  int Get();
};

int Get4_00431a60::Get() { return v; }

struct APIDEBRISSYS_s;
struct SOCKPOSITION_s;
i32 Cheat_IsOn(CHEAT_s *cheat);
extern i32 GAMEDEMO;

struct Cust00613080Obj;
extern "C" Cust00613080Obj g_obj00ac9d30;

u8 *Unk_00431a70(void) { return ((u8 *)&g_obj00ac9d30.saved); }

extern "C" void *memset(void *dst, int c, unsigned int n);

void AdaptiveDifficultyReset(void) {
  memset(&adaptivedifficulty, 0, sizeof(adaptivedifficulty));
  adaptivedifficulty.level = 0;
  adaptivedifficulty.accumulator = 0.5f;
  adaptivedifficulty.time_elapsed = 0.0f;
}

f32 FUN_00431ac0(ADAPTIVEDIFFICULTY *c, f32 delta) {
  if (c) {
    if (Cheat_IsOn(&g_unk00935f10[CHEAT_ADAPTIVEDIFFICULTY]) &&
        BonusArea == 0 && GAMEDEMO == 0) {
      f32 v = delta + c->accumulator;
      c->accumulator = v;
      if (v >= 1.0f) {
        if (c->level < 4) {
          c->level++;
          c->accumulator = 0.5f;
          c->time_elapsed = 0.0f;
        }
      } else if (v <= 0.0f) {
        if (c->level > -4) {
          c->level--;
          c->accumulator = 0.5f;
          c->time_elapsed = 0.0f;
        }
      }
    }
    return c->accumulator;
  }
  return 0.0f;
}
extern f32 FRAMETIME;

f32 FUN_00431b90(ADAPTIVEDIFFICULTY *c) {
  if (c != 0) {
    if (Cheat_IsOn(&g_unk00935f10[CHEAT_ADAPTIVEDIFFICULTY]) &&
        BonusArea == 0 && GAMEDEMO == 0) {
      i32 inc;
      if (c->accumulator < 1.0f && c->accumulator > 1.0f - g_unk009394a8) {
        inc = 1;
      } else {
        inc = 0;
        if (!(c->accumulator > 0.0f && c->accumulator < g_unk009394a8 + 0.0)) {
          return c->accumulator;
        }
      }
      c->time_elapsed += FRAMETIME;
      if (c->time_elapsed >= g_unk009394a4) {
        c->accumulator = 0.5f;
        if (inc) {
          c->level += 1;
        } else {
          c->level += -1;
        }
        c->time_elapsed = 0.0f;
      }
    }
    return c->accumulator;
  }
  return 1.0f;
}

void *FUN_00431cb0(char **p) {
  char *a = (char *)(((u32)*p + 0xf) & ~0xf);
  *p = a + 0x7e18;
  return a;
}

void Unk_00431cd0(char **p) {
  GAMESAVE_s *a = (GAMESAVE_s *)(((u32)*p + 0xf) & ~0xf);
  *p = (char *)a + 0x7e18;
  Game_ = a;
  a = (GAMESAVE_s *)(((u32)*p + 0xf) & ~0xf);
  *p = (char *)a + 0x7e18;
  g_unk009c49e0 = a;
  g_unk009c49d0 = Game_->customiser;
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

i32 GetGameU16_00431d70() { return Game_->completion_points; }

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

extern i16 g_unk00940770[4][8];
i32 Cheat_IsOn(CHEAT_s *cheat);
i32 FUN_00426f80(GameObject_s *obj);

extern i32 g_unk00a95070;
extern f32 FRAMETIME, g_unk00a94fe4;
extern VARIPTR permbuffer_base; // permanent buffer cursor
extern f32 DEFAULTFPS;
extern f32 g_unk00a9501c;
struct OPTIONSSAVE_s;
extern OPTIONSSAVE_s *Game_OptionsSave;
struct SC_LEVELSAVE;
extern SC_LEVELSAVE *g_unk00ac98fc;
struct AREASAVE_s;
extern AREASAVE_s *Game_AreaSave;
extern struct EPISODESAVE_s *EpisodeSave;
extern u8 *Game_CharacterSave;
struct STATUSCOLLECT_s;
extern STATUSCOLLECT_s *Game_CompletionSave;
extern u8 *g_unk00acc7fc;
extern u8 *g_unk00aaf8b0;
extern u8 *g_unk00ab2994;
extern u32 *g_unk00acfc10;
extern u32 *g_unk00abd2c0;
extern u8 *g_unk00ad015c;
struct Rec6;
extern Rec6 *g_unk00aaf9b0;
extern u8 *g_unk00ad0160;
extern u8 *g_unk00ad0164;
extern i32 g_unk00aaf934;
extern TIMER g_unk00a94ff0;
extern TIMER g_unk00a95050;
extern i32 Text_Language;
extern void (*Text_GameSetLanguageFn)(i32 language);
extern void *g_unk00a94820;
extern i16 g_unk009cc6f8;
extern WORLDINFO_s WorldInfo[2];
extern char ZeroRTL[];
extern i32 g_unk00960b30;
extern u8 g_unk00940058[];
extern u8 g_unk009c9e40[];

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
void SetUnk009a5ea4(i32 v);
i32 NuVideoGetAspect(void);
struct OPTIONSSAVE_s;
f32 SetSfxVolumeFromOptions0059f410(OPTIONSSAVE_s *options);
f32 SetMusicVolumeFromOptions0059f3a0(OPTIONSSAVE_s *options);
void Text_SetLanguage_Game(i32 language);
i32 NuLanguageGet(void);
void Text_SetLanguage(i32 language, i32 unused);
void SetGizActionDefsDefault(void);
i32 FUN_005c9600(WORLDINFO_s *world, i32 index);
void UnlockCheat(i32 cheat);
void InitPartTable(char **names);
void GameAudio_Reset();
unsigned char NuAnimSetUseQuatsFlag(unsigned char enabled);
void MenuSetColours(u8 normal_r, u8 normal_g, u8 normal_b, u8 entry_r,
                    u8 entry_g, u8 entry_b, u8 a6, u8 a7, u8 a8, u8 a9, u8 a10,
                    u8 a11, u8 a12, u8 a13, u8 a14, u8 a15, u8 a16, u8 a17);

void InitGameBeforeConfig(void) {
  if (0) {
    // Something in this object calls these and the call is optimised out: the
    // original has a copy of each. Which function it is isn't known.
    InitOptionsSaveDefaults_00431d20(0);
  }
  if (g_unk00a95070 != 0) {
    NuStrCpy(g_unk009c9bdc, "BESLES-55135");
    g_unk00a94fe4 = 0.02f;
  } else {
    NuStrCpy(g_unk009c9bdc, "BASLUS-21785");
    g_unk00a94fe4 = 1.0f / 60.0f;
  }
  FRAMETIME = g_unk00a94fe4;
  DEFAULTFPS = 1.0f / g_unk00a94fe4;
  g_unk00a94fe4 = 1.0f / 60.0f;
  g_unk00a9501c = 0.1f;
  permbuffer_base.addr = (permbuffer_base.addr + 15) & ~15;
  Game_ = (GAMESAVE_s *)permbuffer_base.addr;
  permbuffer_base.addr += 0x7e18;
  permbuffer_base.addr = (permbuffer_base.addr + 15) & ~15;
  GAMESAVE_s *second = (GAMESAVE_s *)permbuffer_base.addr;
  permbuffer_base.addr += 0x7e18;
  g_unk009c49e0 = second;
  g_unk009c49d0 = Game_->customiser;
  SaveSystemInitialiseEx(6, GetGameU16_00431d70, Game_, 0x7e18, 1,
                         (i32)Unk_004dbe60);
  Game_OptionsSave = &Game_->options;
  g_unk00ac98fc = &Game_->levels[0];
  Game_AreaSave = &Game_->areas[0];
  EpisodeSave = &Game_->episodes[0];
  Game_CharacterSave = Game_->characters;
  (*(u16 **)&Game_CompletionSave) = &Game_->completion_points;
  g_unk00acc7fc = (u8 *)Game_->missions.best_times;
  g_unk00aaf8b0 = (u8 *)&Game_->coins;
  g_unk00ab2994 = &Game_->longest_combo;
  g_unk00acfc10 = &Game_->item_mask;
  g_unk00abd2c0 = Game_->cheats_on;
  g_unk00ad015c = &Game_->minikits_completed;
  g_unk00aaf9b0 = (Rec6 *)Game_->super_counters;
  g_unk00ad0160 = &Game_->minikits_bought;
  g_unk00aaf934 = 1;
  g_unk00ad0164 = Game_->true_hero_count;
  ResetSeeds();
  ResetTimer(&g_unk00a94ff0, 0.0f);
  ResetTimer(&g_unk00a95050, 0.0f);
  SetAnimBlendMode(2);
  SetAPIObjPlaySfxByIdFn(PlaySfxById);
  SetUnk009a5ea4(0);
  u8 *options = (u8 *)&Game_->options.field_0;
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
  SetSfxVolumeFromOptions0059f410(&Game_->options);
  SetMusicVolumeFromOptions0059f3a0(&Game_->options);
  i32 language = Text_Language;
  Text_GameSetLanguageFn = Text_SetLanguage_Game;
  if (language != 0 && language != 1 && g_unk00a95070 != 0) {
    Text_SetLanguage(NuLanguageGet(), 0);
  }
  g_unk00a94820 = &g_unk009cc6f8;
  SetGizActionDefsDefault();
  FUN_005c9600(WorldInfo, -1);
  FUN_005c9600(&WorldInfo[1], -1);
  UnlockCheat(0x35);
  memset(&ZeroRTL, 0, 0x2ec);
  memset(GameCam, 0, 0x240);
  InitPartTable(g_unk00939b10);
  GameAudio_Reset();
  if (g_unk009c4a00 != 0 || g_unk00935e34 != 0) {
    NuAnimSetUseQuatsFlag(1);
    g_unk00960b30 = 0;
  }
  MenuSetColours(0, 0xff, 0, 0xff, 0xbf, 0, 0, 0x7f, 0xff, 0xff, 0, 0x1f, 0xff,
                 0xff, 0xff, 0xaf, 0xaf, 0xaf);
  g_unk00940058[0] = 0;
  g_unk00940058[1] = 0xff;
  g_unk00940058[2] = 0xff;
  g_unk009c9e40[0] = 0;
  g_unk00940058[3] = 0;
  g_unk00940058[4] = 0x80;
  g_unk00940058[5] = 0xff;
  g_unk009c9e40[1] = 0;
  g_unk00940058[6] = 0;
  g_unk00940058[7] = 0x50;
  g_unk009c9e40[2] = 0;
}

extern f32 g_unk009ca090;
f32 FUN_004b9f70(void);

static void Unk_004321c0(void) { g_unk009ca090 = FUN_004b9f70(); }

struct Unk4321d0Obj {
  char pad0[0x94];
  u32 flags94;
  char pad98[0xc5 - 0x98];
  u8 type;
};

static void Unk_004321d0(Unk4321d0Obj *obj, i32 n) {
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

static i32 Unk_00432200(Unk432200Obj *obj) {
  if (obj->data1144 != 0 && (obj->data1144->flags14 & 0x40) != 0) {
    return 1;
  }
  return 0;
}

static i32 Unk_00432230(GameObject_s *obj, Unk4321d0Obj *other) {
  if (g_unk009c4a00 != 0) {
    return 3;
  }
  if (other->flags94 & 4) {
    return (obj->p54->game_character->flags13c & 0x800000) ? 3 : 0;
  }
  return 1;
}

static i32 Unk_00432280(void) { return 0; }

static u32 FUN_00432290(GameObject_s *obj) {
  if (g_unk009c4a00 != 0) {
    return 1;
  }
  if (g_unk009c4a04 != 0) {
    return 1;
  }
  return (obj->p54->game_character->flags13c & 0x800000) != 0;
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

static i32 Unk_004322d0(Unk4322d0Obj *obj) {
  if (obj->p1144 != 0 && (obj->p1144->flags14 & 2)) {
    return 1;
  }
  return (obj->chr->data->flags144 >> 18) & 1;
}

struct EXTRAACTIONDATA_s;
extern EXTRAACTIONDATA_s g_unk00941cb8[];

static i32 FUN_00432310(i32 a, char **name) {
  if (name != 0) {
    *name = (char *)g_unk00941cb8;
  }
  return 0;
}

i32 Unk_0040f840(GameObject_s *obj);

static i32 FUN_00432330(GameObject_s *obj) {
  if (g_unk00935e34 != 0) {
    return 1;
  }
  if ((obj->p54->game_character->flags13c & 0x20000000) != 0 &&
      Unk_0040f840(obj)) {
    return 0;
  }
  return 2;
}

static i32 Unk_GetDefaultSfx(GameObject_s *obj, i32 sfx) {
  if ((u8)obj->b24c != 0xff) {
    if (Cheat_IsOn(&g_unk00935f10[CHEAT_DARKSIDE]))
      return g_unk00940770[0][2];
    if ((u8)obj->b24c != 0xff && FUN_00426f80(obj))
      return g_unk00940770[3][2];
  }
  if (sfx == -1)
    return g_unk00940770[1][2];
  return sfx;
}

static i32 Unk_004323f0(Unk432200Obj *obj) {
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

static void GameObject_Release_00432420(GameObject_s *obj, i32 flag) {
  FUN_004c6fa0(obj, 0);
  ReleaseEat(obj);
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

extern WORLDINFO_s *WORLD;
extern i32 FreePlay;

void InitPartyCharacterScript(GameObject_s *obj, i32 flag) {
  char buf[32];
  u32 f;
  obj->flags1418 &= 0xffff7fff;
  if ((u8)obj->b24c == 0xff)
    return;
  if (flag != 0 && (obj->flags1fc & 0x80) != 0 &&
      AIScriptFind(WORLD->aisys, "PlayerControl", 0, 1, 0) != 0) {
    sprintf(buf, "PlayerControl");
    obj->flags1418 |= 0x8000;
    goto init;
  }
  if (FreePlay != 0) {
    if (AIScriptFind(WORLD->aisys, "Freeplay", 0, 1, 0) != 0) {
      sprintf(buf, "Freeplay");
    } else {
      if (AIScriptFind(WORLD->aisys, "party", 0, 1, 0) != 0)
        sprintf(buf, "party");
      else
        sprintf(buf, "GeneralParty");
    }
  } else if (Mission_Active(0) != 0) {
    if (AIScriptFind(WORLD->aisys, "Mission", 0, 1, 0) != 0) {
      sprintf(buf, "Mission");
    } else {
      if (AIScriptFind(WORLD->aisys, "party", 0, 1, 0) != 0)
        sprintf(buf, "party");
      else
        sprintf(buf, "GeneralParty");
    }
  } else {
    if (AIScriptFind(WORLD->aisys, obj->p54->file, 0, 1, 0) != 0) {
      sprintf(buf, obj->p54->file);
    } else {
      f = obj->p54->model_flags;
      if ((f & 8) != 0)
        sprintf(buf, "Jedi");
      else if ((f & 0x80) != 0)
        sprintf(buf, "Blaster");
      else
        sprintf(buf, "NoWeapon");
      if (AIScriptFind(WORLD->aisys, buf, 0, 1, 0) == 0) {
        if (AIScriptFind(WORLD->aisys, "party", 0, 1, 0) != 0)
          sprintf(buf, "party");
        else
          sprintf(buf, "GeneralParty");
      }
    }
  }
init:
  obj->u290 = 0;
  obj->u2f4 = 0;
  if (obj->flags1fc & 0x1000)
    ((void (*)(AISYS_s *, void *, void *, void *, char *, void *, i32, void *,
               void *))AIScriptProcessorInit)(WORLD->aisys, &obj->u290,
                                              &obj->u290, 0, buf, 0, 1, 0, 0);
  else
    ((void (*)(AISYS_s *, void *, void *, void *, char *, void *, i32, void *,
               void *))AIScriptProcessorInit)(WORLD->aisys, &obj->u290,
                                              &obj->u290, 0, buf,
                                              (void *)"InActive", 1, 0, 0);
}

extern i32 VehicleArea;
extern i32 g_unk00ac957c;
extern f32 g_unk009642c8;
extern f32 DrawBuildUpTime;
extern f32 AreaPickupScale;
extern WORLDINFO_s *WORLD;
i32 FUN_006338a0(WORLDINFO_s *o);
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
struct GameObject_s;
struct nuvec_s;
ATTRACTO_s *Attracto_FindNearest(WORLDINFO_s *world, nuvec_s *position,
                                 GameObject_s *object, f32 *distance);
void Attracto_GetPos_Top(ATTRACTO_s *attracto, nuvec_s *position);
WORLDINFO_s *WorldInfo_CurrentlyActive(void);

static void FUN_00432780(GameObject_s *obj) {
  InitPartyCharacterScript(obj, 1);
}

static i32 GizBuildit_AutoBuildPos_Game(void *context, nuvec_s *position,
                                        nuvec_s *result, u16 *angle) {
  WORLDINFO_s *world = (WORLDINFO_s *)context;
  ATTRACTO_s *attracto;
  if (world == 0) {
    world = WorldInfo_CurrentlyActive();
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

void FUN_0040c550(GIZBUILDIT_s *obj);

static i32 Unk_00432810(void *context, GIZBUILDIT_s *obj, i32 a) {
  if ((obj->flags76 & 0x40) != 0 && obj->b72 != 0) {
    ((void (*)(GIZBUILDIT_s *, i32))FUN_0040c550)(obj, a);
    return 1;
  }
  return 0;
}

static i32 Unk_00432840(char *obj) { return *(i16 *)(obj + 0x1634); }

static i32 Unk_00432850(char *obj) { return *(i16 *)(obj + 0x1636); }

static void FUN_00432860(Unk00432860Obj *obj) {
  if (obj->cdc > 0) {
    i32 area = VehicleArea;
    if (area != 0) {
      if (FUN_006338a0(WORLD) == 0) {
        DrawBuildUpTime = g_unk009642c8 + 1.0;
        return;
      }
      area = VehicleArea;
    }
    if (obj->b102 != 1) {
      if (area == 0)
        return;
    } else if (area == 0) {
      AddGameDebris(WORLD->debris_sys, 0x16, (nuvec_s *)obj->pos);
      if (VehicleArea == 0 && g_unk00ac957c == 0)
        return;
    }
    obj->f94 += (qrand() * (1.0f / 65535.0f) * 0.2f - 0.1f) * AreaPickupScale;
    obj->f98 += (qrand() * (1.0f / 65535.0f) * 0.2f - 0.1f) * AreaPickupScale;
    obj->f9c += (qrand() * (1.0f / 65535.0f) * 0.2f - 0.1f) * AreaPickupScale;
    obj->bfd = 0;
  }
}

SUIT_s *Unk_FindItemByIds(i32 id);
SUIT_s *Unk_FindItemByIdReverse(i32 id, i32 useMask);
void InitPlayerAI(GameObject_s *object_);

struct Unk4329d0Big {
  u32 w[0x27];
};
i32 NewPlayerCharacter(GameObject_s *object, i32 id, i32 old_id, i32 unused);
i32 Unk_FindItemIndex(SUIT_s *item);

struct SUITTABLE_s;
extern SUITTABLE_s *g_itemTable;
extern u32 g_itemMask;

static i32 FUN_004329d0(GameObject_s *obj, i32 reverse, i32 playSfx) {
  SUIT_s *old = obj->p1144;
  if (old != 0) {
    Unk4329d0Big big;
    i32 i = Unk_FindItemIndex(old);
    i32 index = i;
    i32 flag = (u8)obj->character_context == 0x46;
    if (flag) {
      big = *(Unk4329d0Big *)&obj->carry_basis[0].x;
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
      SUIT_s *item = &g_itemTable->items[i];
      if (item->character_id != obj->character_id &&
          item->other_character_id != obj->character_id) {
        return 0;
      }
      if (i == index) {
        return 0;
      }
    } while (!(g_itemMask & (1 << i)));
    if (i != -1) {
      NewPlayerCharacter(obj, obj->character_id, -1, 1);
      if (playSfx) {
        if (reverse) {
          GameAudio_PlaySfx(0x34, &obj->collision_position, 0, 0);
        } else {
          GameAudio_PlaySfx(0x35, &obj->collision_position, 0, 0);
        }
      }
      obj->p1144 = &g_itemTable->items[i];
      struct AILOCATOR_s *c = obj->doomed_escape_locator;
      u8 a = obj->b3cc;
      u32 bit = obj->b1410_25;
      char b = obj->b3cd;
      AIPATHINFO blk = obj->path_info;
      u32 d = obj->u1428;
      u32 e = obj->u490;
      InitPlayerAI(obj);
      obj->doomed_escape_locator = c;
      obj->b1410_25 = bit;
      obj->b3cc = a;
      obj->b3cd = b;
      obj->path_info = blk;
      obj->u1428 = d;
      obj->u490 = e;
      if (flag) {
        (*(Unk4329d0Big *)&obj->carry_basis[0].x) = big;
      }
      return 1;
    }
  }
  return 0;
}

static void FUN_00432c60(GameObject_s *obj, i32 flag) {
  SUIT_s *old = obj->p1144;
  if (old) {
    if (flag) {
      obj->p1144 = Unk_FindItemByIdReverse(obj->character_id, 1);
      if (obj->p1144 == 0) {
        obj->p1144 = Unk_FindItemByIds(obj->character_id);
      }
    } else {
      obj->p1144 = Unk_FindItemByIds(obj->character_id);
    }
  } else {
    obj->p1144 = (SUIT_s *)0;
  }
  if (old != obj->p1144) {
    struct AILOCATOR_s *c = obj->doomed_escape_locator;
    u8 a = obj->b3cc;
    u32 bit = obj->b1410_25;
    char b = obj->b3cd;
    AIPATHINFO blk = obj->path_info;
    u32 d = obj->u1428;
    u32 e = obj->u490;
    InitPlayerAI(obj);
    obj->doomed_escape_locator = c;
    obj->b1410_25 = bit;
    obj->b3cc = a;
    obj->b3cd = b;
    obj->path_info = blk;
    obj->u1428 = d;
    obj->u490 = e;
  }
}

static void AnimSfxPlay_00432df0(AnimSfxObj *obj, void *position) {
  if (AnimFlags((CHARACTERMODEL_s *)obj->model, obj->anim) & 0x1000000) {
    if (position != 0) {
      GameAudio_PlaySfx(0x70, (nuvec_s *)position, 0, 0);
    } else {
      GameAudio_PlaySfx(0x71, (nuvec_s *)obj->position, 0, 0);
    }
  }
}

struct AREADATA_s;
extern AREADATA_s *g_unk009c98d8;
extern f32 g_unk0094daa8;
extern f32 g_nuSoundFadeStart;

static i32 Unk_00432e50(void) {
  if ((i32)(void *)WORLD->area == (i32)g_unk009c98d8) {
    g_nuSoundFadeStart = 400.0f;
    g_unk0094daa8 = 500.0f;
    return 1;
  }
  return 0;
}

struct LEVELDATA_s;
extern void *g_unk009c9874;
extern void *g_unk009c98a0;
struct LEVELDATA_s;
extern LEVELDATA_s *g_unk009c9838;
i32 WayneVillainE_DiscoOn(void);
i32 NastySewersA_DiscoOn();
i32 FUN_0050c0f0();
i32 Players_AveragePos(nuvec_s *position, SOCKPOSITION_s *socket_position);

extern "C" void Hub_ResetPanel(void);

static void FUN_00432ea0(void) { Hub_ResetPanel(); }

static i32 NearbyPlayerCheck_00432eb0() {
  WORLDINFO_s *w = WorldInfo_CurrentlyActive();
  struct {
    i32 a[14];
  } sock;
  struct {
    f32 x, y, z;
  } pos;
  if (Players_AveragePos((nuvec_s *)&pos, (SOCKPOSITION_s *)&sock)) {
    if (w->current_level == BatcaveLevels[0] && pos.z < -20.0f) {
      return 1;
    }
    if ((void *)w->current_level == g_unk009c9874 && FUN_0050c0f0() == 1) {
      return 1;
    }
    if ((void *)w->current_level == g_unk009c98a0 &&
        WayneVillainE_DiscoOn() == 1) {
      return 1;
    }
    if (w->current_level == g_unk009c9838 && NastySewersA_DiscoOn() == 1) {
      return 1;
    }
  }
  return 0;
}

struct Unk432f70BuildIt {
  char pad0[0x70];
  u8 anim_object_count;
};

struct GIZBUILDIT_s;
extern GIZBUILDIT_s *g_unk009c8fc0[12]; // HubBuildIt

i32 Hub_HasAreaKey(i32 key);

static i32 FUN_00432f70(Unk432f70BuildIt *input) {
  if (WORLD->area != 0 && (WORLD->area->flags & 0x40) != 0) {
    if (input == (void *)g_unk009c8fc0[0]) {
      if (Game_->gold_bricks < 2 * input->anim_object_count) {
        return 0;
      }
    } else if (Game_->gold_bricks < input->anim_object_count &&
               Hub_HasAreaKey((i32)input) != 0) {
      return 0;
    }
  }
  return 1;
}

extern f32 g_unk009c9dec;
extern LEVELDATA_s *CREDITS_LDATA;
extern i32 CreditsFlag;
extern f32 CreditsAlpha;

extern i32 g_unk009c80ac;
extern f32 g_unk009c8184;

struct LevelData004afd60;
extern LEVELDATA_s *TITLES_LDATA;
i32 GetMenuID();

static void FUN_00432ff0(f32 *alpha) {
  if (WORLD != 0) {
    if (WORLD->current_level == TITLES_LDATA) {
      *alpha *= g_unk009c9dec;
      return;
    }
    if (WORLD->current_level == CREDITS_LDATA && CreditsFlag == 3) {
      *alpha *= CreditsAlpha;
      return;
    }
    if ((WORLD->current_level->flags & 0x400) != 0 &&
        g_unk00ad08a8.status_flags != 0 && g_unk00ad08a8.stage->type == 0xc &&
        (g_unk00ad08a8.flag_bits & 0x1000) == 0) {
      if (g_unk00ad08a8.stage->timer < 0.5f) {
        *alpha = 1.0f - g_unk00ad08a8.stage->timer * 2.0f;
      } else {
        *alpha = 0.0f;
      }
      return;
    }
  }
  if (GetMenuID() == 0x11 && g_unk009c80ac == 4) {
    if (g_unk009c8184 < 0.5f) {
      *alpha = 1.0f - g_unk009c8184 * 2.0f;
    } else {
      *alpha = 0.0f;
    }
  }
}

static u8 Unk_00433110(void) { return 0; }

static void Unk_00433120(void) {}

static i32 Unk_00433130(void) { return 0; }

int ReturnZero_00433140(i32 unused) { return 0; }

extern i32 Arcade;
extern i32 g_unk009cba68;
extern GameObject_s *drawbosshitpoints;
extern void *g_unk009c97f0;
extern void *g_unk009c97f4;
extern GameObject_s *Player[8];
i32 Cheat_PowerUpActive(i32 index);
GameObject_s *FindNearestBoss(nuvec_s *position, f32 range,
                              GameObject_s *exclude);

static i32 FUN_00433150(void) {
  WORLDINFO_s *w = WorldInfo_CurrentlyActive();
  if (g_unk009c4a14 > 0.0f) {
    g_unk009c4a14 -= FRAMETIME;
    if (g_unk009c4a14 < 0.0f) {
      g_unk009c4a14 = 0.0f;
    }
  }
  if (Arcade != 0 || g_unk009cba68 != 0 || Cheat_PowerUpActive(-1)) {
    return 1;
  }
  if ((void *)w->current_level != g_unk009c97f0 &&
      (void *)w->current_level != g_unk009c97f4) {
    if (FindNearestBoss(&GameCam->position, 1000000000.0f, 0) != 0) {
      return 1;
    }
  } else if (drawbosshitpoints != 0) {
    return 1;
  }
  if (g_unk009c4a14 > 0.0f) {
    return 1;
  }
  for (i32 i = 0; i < 2; i++) {
    GameObject_s *p;
    GameObject_s *obj = Player[i];
    if (obj != 0 && (obj->b1fc & 0x80)) {
      p = obj->ai_opponent;
      if ((p != 0 && p->objptr != 0) ||
          ((p = obj->nearest_opponent) != 0 && p->b257 == 0 &&
           obj->nearest_opponent_metric < 3.0f && p->objptr != 0)) {
        g_unk009c4a14 = 1.0f;
        return 1;
      }
    }
  }
  return 0;
}

static i32 Unk_004332c0(void) {
  GetMenuID();
  return 0;
}

struct EpisodeCheckObj {
  char pad0[0xc9];
  u8 active;
  char pad1[0x128 - 0xca];
  u16 id;
};

extern i32 SecurityDoor_FindTypeIX(char *name);
SUIT_s *Unk_FindItemByIdsMask(i32 id, u32 mask);
extern u32 g_unk00aca834;
extern i8 g_unk009cd749;
extern i8 g_unk009cd74a;

static i32 Unk_004332d0(void) { return 0; }

static i32 Unk_004332e0(void) { return 1; }

static i32 Unk_004332f0(void) { return 1; }

static i32 Unk_00433300(void) { return 0; }

extern char *g_unk009c98a4;
extern char *g_unk009c9840;
struct GIZMOBLOWUP_s;
extern GIZMOBLOWUP_s *g_unk009c923c[9];

struct Unk433310Obj {
  char pad0[0x5c];
  NUVEC pos;
  char pad68[0x1548 - 0x68];
  f32 f1548;
  char pad154c[0x15c3 - 0x154c];
  u8 b15c3;
};

static void FUN_00433310(Unk433310Obj *obj) {
  if ((char *)WORLD->current_level == g_unk009c98a4) {
    if (obj->pos.x > -56.0 && obj->pos.x < -50.0 && obj->pos.z > -5.4f &&
        obj->pos.z < -4.0f) {
      obj->b15c3 = 3;
      obj->f1548 = -4.128f;
    }
  } else if ((char *)WORLD->current_level == g_unk009c9840) {
    GIZMOBLOWUP_s *target = g_unk009c923c[0];
    if (target != 0) {
      u32 flags = target->flags;
      if ((flags & 0x4000) && !(flags & 1) &&
          NuVecDistSqr(&obj->pos, &target->mid_position, 0) < 9.0f) {
        obj->f1548 = g_unk009c923c[0]->mid_position.z;
        obj->b15c3 = 3;
      }
    }
  }
}

extern f32 minikittime;
extern i32 ChallengeMode;
extern f32 g_unk00ac9890;

static f32 Unk_00433420(void) {
  if ((minikittime > 0.0f && ChallengeMode == 0) || g_unk00ac9890 > 0.0f) {
    return 0.0f;
  }
  return 1.0f;
}

extern char *g_unk009c97f8;
extern char *g_unk009c981c;

static i32 Unk_00433460(void *context, f32 *out) {
  if (VehicleArea != 0) {
    LEVELDATA_s *level = WORLD->current_level;
    if ((char *)level != g_unk009c97f8 && (char *)level != g_unk009c981c) {
      *out = 1.0f;
      return 1;
    }
    *out = 1.0f;
    return 0;
  }
  *out = 1.0f;
  return 0;
}

static i32 Unk_004334c0(void) { return 0; }

extern i32 g_unk009c8124;
extern i32 g_unk009c811c[2];
extern i16 HubFreePlayModel[2];
extern u8 MissionPacket[];

static void FUN_004334d0(i16 *ids) {
  i32 count;
  if (WORLD->area == 0 || (WORLD->area->flags & 0x40) == 0 ||
      GetMenuID() != 0x13 ||
      !(g_unk009c8124 == 0 || g_unk009c8124 == 1 || g_unk009c8124 == 2 ||
        g_unk009c8124 == 3)) {
    return;
  }
  count = 0;
  if (MissionPacket[0] != 0 && g_unk009c811c[0] <= 2) {
    ids[0] = HubFreePlayModel[0];
    count = 1;
  }
  if (MissionPacket[1] != 0 && g_unk009c811c[1] <= 2) {
    ids[count] = HubFreePlayModel[1];
  }
}

static i32 Unk_00433570(void) { return 0; }

void FUN_00433580(i32 a, void *position) {
  GameAudio_PlaySfx(0x46, (nuvec_s *)position, 0, 0);
}

static char *Unk_004335a0(char *obj) {
  if (*(i16 *)(obj + 0xe6) == 0xb2) {
    return (char *)WORLD->lev_objs + 0xb30;
  }
  return 0;
}

static void Unk_004335d0(void) {}

static void Unk_004335e0(void) {}

struct Unk0040c390Obj;
void Unk0040c390(Unk0040c390Obj *obj, u32 *out);

static void Unk_004335f0(Unk0040c390Obj *obj, u32 *out) {
  Unk0040c390(obj, out);
}

void CharFlagsUpdate_00433600() {
  GAMECHARACTERDATA_s *g = GCDataList;
  CHARACTERDATA *c = CDataList;
  i32 noDoor = SecurityDoor_FindTypeIX("NoDoor");
  i32 loveHearts = SecurityDoor_FindTypeIX("LoveHearts");
  i32 i;

  g_unk00aca834 |= 0x3ffff;
  for (i = 0; i < CHARCOUNT; i++, c++, g++) {
    u32 f;
    u32 h;
    if (c->model_flags & 0x2000) {
      continue;
    }
    if (Unk_FindItemByIdsMask(i, 2))
      g->abilities |= 1;
    if (Unk_FindItemByIdsMask(i, 4))
      g->abilities |= 2;
    if (Unk_FindItemByIdsMask(i, 8))
      g->abilities |= 4;
    if (Unk_FindItemByIdsMask(i, 1))
      g->abilities |= 8;
    if (Unk_FindItemByIdsMask(i, 0x80))
      g->abilities |= 0x10;
    if (Unk_FindItemByIdsMask(i, 0x40))
      g->abilities |= 0x20;
    if (Unk_FindItemByIdsMask(i, 0x20))
      g->abilities |= 0x40;
    if (Unk_FindItemByIdsMask(i, 0x10))
      g->abilities |= 0x80;
    f = g->flags13c;
    if (f & 0x400000)
      g->abilities |= 0x100;
    if (f & 0x4000000)
      g->abilities |= 0x200;
    if (f & 0x800000)
      g->abilities |= 0x400;
    h = g->flags148;
    if (h & 0x4000000)
      g->abilities |= 0x800;
    if (f & 0x1000000) {
      u8 v = g->transformatron_type;
      if (v == g_unk009cd749)
        g->abilities |= 0x1000;
      if (v == g_unk009cd74a)
        g->abilities |= 0x2000;
    }
    if (g->b150 & 1)
      g->abilities |= 0x4000;
    if (h & 0x40000000)
      g->abilities |= 0x80;
    if (g->flags144 & 0x40000)
      g->abilities |= 1;
    if (g->security_access == noDoor)
      g->abilities |= 0x20000;
    if (g->security_access == loveHearts)
      g->abilities |= 0x10000;
    if (i == id_PENGUIN)
      g->abilities |= 0x8000;
  }
}

static i32 Unk_00433850(void) { return -1; }

static i32 Unk_00433860(void) { return 0; }

static i32 Unk_00433870(void) { return (i32)g_unk00936bdc; }

static i32 Unk_00433880(void *context, f32 *v) {
  v[2] = v[0] = 0.0f;
  return 0;
}

i32 EpisodeObjMatchesFirst(EpisodeCheckObj *obj) {
  if (g_unk009c4a00 != 0 && Game_->b7be1 == 0 && obj->active != 0 &&
      EPISODECOUNT > 0 && obj->id == (u16)EDataList->area_ids[0]) {
    return 1;
  }
  return 0;
}

extern "C" void CollectAllCharacters(i32 only_story);

void Unk_00433900(void) { CollectAllCharacters(0); }

u32 Unk_00433910(void *context, Unk433910Obj *obj, u32 flags) {
  Unk433910Data *data = obj->data;
  i32 bit = data->set_bit;
  u32 set = bit != -1 ? 1 << bit : 0;
  bit = data->clear_bit;
  return (flags & ~(bit != -1 ? 1 << bit : 0)) | set;
}

extern ADDGAMEMSG AddGameMsg_Default;
struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG_s *message);
extern f32 g_unk00a95078;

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
        (u8)((g_unk00a95078 * (f64)0.2f + (f64)0.8f) * 128.0f * obj->f1bc);
    msg.b4f = 4;
    msg.text = "?";
    msg.c8 = 0.0f;
    msg.flags = 0x1087;
    msg.scale = 2.0f;
    AddGameMsg(&msg);
  }
}

extern char **TTab;
extern i32 g_unk00aca7f0;
extern i16 g_unk009cc6f8;
void AddVariableShotDebrisEffectTimed1(i32 effect, NUVEC *position, i32 count,
                                       f32 time, i16 z_rotation, i16 y_rotation,
                                       NUMTX *particle_orientation);

void FUN_00433b50(Unk433b50Obj *obj, NUVEC *position) {
  if (obj != 0 && (obj->flags & 0x100) && !(obj->f1bc <= 0.0f) &&
      position != 0) {
    NUVEC v;
    if (obj->flags & 0x8000) {
      v = obj->position;
    } else {
      v = *position;
      v.y += g_unk009394b0;
    }
    AddVariableShotDebrisEffectTimed1(WORLD->debris_sys->entries[131].effect,
                                      &v, g_unk009394ac, FRAMETIME, 0, 0, 0);
  }
}

static void FUN_00433c40(GameObject_s *obj) {
  if ((obj->b1fc & 0x80) && VehicleArea == 0) {
    CHARACTERDATA *p54 = obj->p54;
    u32 flags = p54->game_character->flags13c;
    if ((flags & 0x4000000) && (obj->b1310 & 0x20) &&
        (u8)obj->character_context == 0xff &&
        !(p54->model_flags & 0x40002000) && !(flags & 0x101000)) {
      f32 best = -100.0f;
      nuvec_s pos;
      pos.x = obj->position.x;
      pos.y = obj->bottom1524 * obj->scale + obj->position.y + 0.05f;
      pos.z = obj->position.z;
      i32 i = 0;
      f32 *p = &obj->locator_matrices[0].m32;
      for (; i < 20; i++, p += 16) {
        if (obj->p54->game_character->shadow_locators & (1 << i)) {
          nuvec_s tmp;
          tmp.x = p[-2] - obj->position.x;
          tmp.z = p[0] - obj->position.z;
          NuVecRotateY(&tmp, &tmp, -(i32)obj->movement_angle);
          if (tmp.z > best) {
            best = tmp.z;
            pos.x = p[-2];
            pos.z = p[0];
          }
        }
      }
      AddGameDebris(WORLD->debris_sys, 0x85, &pos);
    }
  }
}

static i32 Unk_00433de0(void) { return -1; }

static i32 Unk_00433df0(void) { return 0; }

extern i32 g_unk00aaf938;
extern i32 (*g_unk00acd078)(void *obj);
void FUN_006388d0(GameObject_s *obj, i32 alpha);

static void FUN_00433e00(GameObject_s *obj) {
  if (VehicleArea != 0 && g_unk00aaf938 != 0) {
    return;
  }
  if (FadeSys.fade == 0.0f && (obj->b1fc & 0x80)) {
    if (obj->f120c > 0.0f) {
      if (obj->f120c >= 2.0f || NuFmod(obj->f120c, 0.4f) >= (f64)0.2f) {
        FUN_006388d0(obj, 0x80);
        return;
      }
    }
    if (obj->f1400 > 0.0f && !(WORLD->current_level->flags & 0x800000) &&
        (g_unk00acd078 == 0 || !g_unk00acd078((char *)obj))) {
      FUN_006388d0(obj, (i32)((g_unk00a95078 * (f64)0.2f + (f64)0.8f) * 128.0 *
                              obj->f1400));
    }
  }
}

extern LEVELDATA_s *BatcaveLevels[6];

struct AREADATA_s;
extern AREADATA_s *ADataList;

struct Unk433f50Obj {
  char pad0[0x64];
  u32 flags;
  char pad68[0xab - 0x68];
  i8 area;
};

static void *FUN_00433f50(Unk433f50Obj *obj) {
  if (obj != 0 && obj->area != -1) {
    LEVELDATA_s *result = 0;
    if (ADataList[obj->area].flags & 0x4000) {
      if (ADataList[obj->area].flags & 0x100) {
        result = BatcaveLevels[1];
      } else if (FreePlay == 0 && (obj->flags & 0x400) &&
                 ADataList[obj->area].area_index == 4) {
        result = BatcaveLevels[0];
      } else {
        result = BatcaveLevels[4];
      }
    } else if (ADataList[obj->area].flags & 0x8000) {
      result = (ADataList[obj->area].flags & 0x100) ? BatcaveLevels[2]
                                                    : BatcaveLevels[5];
    }
    if (result != 0) {
      return (void *)result;
    }
  }
  return BatcaveLevels[0];
}

extern i32 g_unk009c9e58;
struct LevelData004afd60;
struct Unk434000Obj {
  char pad0[0x12c];
  LevelData004afd60 *level;
};

static i32 FUN_00434000(Unk434000Obj *obj) {
  if (obj != 0) {
    if (obj->level == ((LevelData004afd60 *)TITLES_LDATA) &&
        g_unk009c9e58 != 0) {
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

static i32 Unk_00434040(Unk434040Obj *obj) {
  if ((obj->id == 0x4d && obj->b9d9 == 0) || obj->id == 0x6b ||
      obj->id == 0x6c || obj->id == 0x6e || obj->id == 0x6f) {
    return 2;
  }
  return (obj->id == 0x52) + 1;
}

void FUN_00434090(char *dst) {
  char *s = (char *)g_unk00aca7f0;
  if (s == 0)
    s = TTab[g_unk009cc6f8];
  NuStrCpy(dst, s);
}

extern i32 EPISODECOUNT;
extern void (*g_unk00ac5f40)(void);
extern i32 AREACOUNT;

extern i16 id_DEFAULTCHARACTER[];
extern i32 g_unk00aaf9b4;
void Cheats_TurnOff(i32 cheat);
void UnlockCheat(i32 cheat);
i32 Cheat_SetOn(CHEAT_s *cheat, i32 on, i32 unused);
void Unk_005d4ec0();
void FUN_004090c0();
void Customiser_CopyNames_006145a0();
u8 *Unk_0060ff60(i32 a, i32 b);
void Unk004ecdb0();
extern "C" void *memset(void *dst, int c, unsigned int n);

extern char *g_unk009c9880;

static i32 Unk_004340d0(GameObject_s *obj) {
  if ((obj->flags1fc & 0x80) && (char *)WORLD->current_level == g_unk009c9880 &&
      (obj->p54->game_character->flags13c & 0x400000)) {
    return 1;
  }
  return 0;
}

void FUN_00434120() {
  u8 prev = 0;
  i32 i;
  TempOptions = *(Save4_00434120 *)&Game_->options.field_0;
  memset(Game_, 0, 0x7e18);
  (*(Save4_00434120 *)&Game_->options.field_0) = TempOptions;
  AdaptiveDifficultyReset();
  Game_->adaptive_difficulty = 5;
  if (EDataList != 0) {
    if (g_unk00935e34 != 0) {
      for (i = 0; i < EPISODECOUNT; i++) {
        if (EDataList[i].flags & 1) {
          Game_->areas[EDataList[i].area_ids[0]].open = 1;
        }
      }
    } else {
      Game_->areas[EDataList->area_ids[0]].open = 1;
    }
  } else {
    Game_->areas[0].open = 1;
  }
  Cheats_TurnOff(0);
  i32 c = Cheat_SetOn(&g_unk00935f10[CHEAT_ADAPTIVEDIFFICULTY], 1, 1);
  if (c != -1) {
    UnlockCheat(c);
  }
  Unk_005d4ec0();
  if (g_unk00ac5f40 != 0) {
    g_unk00ac5f40();
  }
  FUN_004090c0();
  for (i = 0; i < AREACOUNT; i++) {
    Game_->areas[i].challenge_trial_time = ADataList[i].challenge_trial_time;
  }
  for (i = 0; i < 6; i++) {
    Game_->episodes[i].superstory_time_limit = 3600.0f;
    Game_->episodes[i].superstory_score_target = 100000;
  }
  Customiser_CopyNames_006145a0();
  if (id_DEFAULTCHARACTER[0] != -1) {
    Game_->characters[id_DEFAULTCHARACTER[0]] |= 2;
    Game_->characters[id_DEFAULTCHARACTER[0]] |= 1;
  }
  if (id_DEFAULTCHARACTER[1] != -1) {
    Game_->characters[id_DEFAULTCHARACTER[1]] |= 2;
    Game_->characters[id_DEFAULTCHARACTER[1]] |= 1;
  }
  if (id_WEIRDO1 != -1) {
    Game_->characters[id_WEIRDO1] |= 2;
    Game_->characters[id_WEIRDO1] |= 1;
    if (CDataList != 0) {
      CDataList[id_WEIRDO1].name_id = g_936dc0;
    }
  }
  if (id_WEIRDO2 != -1) {
    Game_->characters[id_WEIRDO2] |= 2;
    Game_->characters[id_WEIRDO2] |= 1;
    if (CDataList != 0) {
      CDataList[id_WEIRDO2].name_id = g_936dc4;
    }
  }
  ((CUSTOMISERSLOT_s *)Unk_0060ff60(0, 0))->use_saved_name = 1;
  ((CUSTOMISERSLOT_s *)Unk_0060ff60(1, 0))->use_saved_name = 1;
  for (i = 0; i < g_itemTable->count; i++) {
    u8 v = g_itemTable->items[i].type;
    if (v != prev) {
      prev = v;
      Game_->item_mask |= 1 << i;
    }
  }
  Unk004ecdb0();
  if (g_unk00aaf96c != 0) {
    for (i = 0; i < g_unk00aaf9b4; i++) {
      g_unk00aaf96c[i].collected = 0;
    }
  }
}

struct CHEATSYSTEM_s;
extern CHEATSYSTEM_s *CheatSystem;

struct CollectId00434630 {
  i16 id;
  char pad2[6];
  u8 flags;
  char pad9[0x1c - 9];
};
extern Collection00434630 g_unk00acfbd8;
typedef struct MISSIONSYS_s MISSIONSYS;
extern MISSIONSYS *MissionSys;
extern i32 g_unk009cbca0;
extern Unk004e59a0Ent *g_unk009cbd18;
extern i32 g_unk00aaf8d0; // points per character
extern i32 g_unk00aaf8d4; // points per super story
extern i32 g_unk00aaf8d8; // points per super bonus
extern i32 g_unk00aaf8dc; // points per time trial
extern i32 g_unk00aaf8e0; // points per story
extern i32 g_unk00aaf8e4; // points per challenge
extern i32 g_unk00aaf8e8; // points per minikit
extern i32 g_unk00aaf8ec; // points per true hero
extern i32 g_unk00aaf8f0; // points per red brick
extern i32 g_unk00aaf8f4; // points per mission
extern i32 g_unk00aaf8f8; // points per cheat
extern i32 g_unk00aaf8fc; // points per hint
extern i32 g_unk00aaf900; // points per gold brick
extern i32 g_unk00aaf908; // gold bricks in the shop
extern i32 g_unk00aaf90c; // both true hero bricks count
extern i32 g_unk00aaf910; // gold brick for story
extern i32 g_unk00aaf914; // gold brick for minikit
extern i32 g_unk00aaf918; // gold brick for true hero
extern i32 EpisodeGoldBrickForSuperBonus;
extern i32 EpisodeGoldBrickForSuperStory;
extern i32 g_unk00aaf924; // gold brick for challenge
extern i32 g_unk00aaf928; // gold brick for time trial
extern i32 g_unk00aaf92c; // gold brick for mission
void AddToCompletionPoints(u32 points);
void AddToGoldBricks();
i32 CheatUnlocked(i32 cheat);
i32 Collection_Got(i32 id);
i32 AddToCollection(i32 id);
int AllMiniKitsDone(char *p, u32 mask);

// Recalculates the completion points and gold bricks of the whole save.
void ReCalculateCompletionPoints() {
  i32 i;
  AREADATA_s *area;
  Game_->completion_points = 0;
  Game_->gold_bricks = 0;
  for (i = 0; i < 2; i++) {
    Game_->true_hero_count[i] = 0;
  }
  memset(g_unk009c4a1c.total, 0, sizeof(g_unk009c4a1c.total));
  memset(g_unk009c4a1c.got, 0, sizeof(g_unk009c4a1c.got));
  if (AllMiniKitsDone((char *)Game_->areas[0].done, 0) != 0) {
    AddToCollection(-1);
  }
  for (i = 0; i < g_unk00acfbd8.count; i++) {
    if (g_unk00acfbd8.list[i].flags & 4) {
      g_unk009c4a1c.total[2] += g_unk00aaf8d0;
      if (Collection_Got(g_unk00acfbd8.list[i].id) != 0) {
        AddToCompletionPoints(g_unk00aaf8d0);
        g_unk009c4a1c.got[2] += g_unk00aaf8d0;
      }
    }
  }
  area = ADataList;
  for (i = 0; i < AREACOUNT; i++, area++) {
    if ((area->flags & 0x62) || (area->flags & 0x2000)) {
      continue;
    }
    if (area->flags & 0x100) {
      g_unk009c4a1c.total[1] += g_unk00aaf8d8;
      if (Game_->areas[i].area_complete != 0) {
        AddToCompletionPoints(g_unk00aaf8d8);
        g_unk009c4a1c.got[1] += g_unk00aaf8d8;
        if (EpisodeGoldBrickForSuperBonus != 0) {
          AddToGoldBricks();
        }
      }
    } else if (area->flags & 4) {
      g_unk009c4a1c.total[1] += g_unk00aaf8dc;
      if (Game_->areas[i].challenge_trial_time <
          (f32)area->challenge_trial_time) {
        AddToCompletionPoints(g_unk00aaf8dc);
        g_unk009c4a1c.got[1] += g_unk00aaf8dc;
        if (g_unk00aaf928 != 0) {
          AddToGoldBricks();
        }
      }
    } else {
      g_unk009c4a1c.total[1] += g_unk00aaf8e0;
      if (Game_->areas[i].area_complete != 0) {
        AddToCompletionPoints(g_unk00aaf8e0);
        g_unk009c4a1c.got[1] += g_unk00aaf8e0;
        if (g_unk00aaf910 != 0 && !(area->flags & 0x800)) {
          AddToGoldBricks();
        }
      }
      if (area->flags & 0x10) {
        g_unk009c4a1c.total[1] += g_unk00aaf8e8;
        if (Game_->areas[i].minikit_complete != 0) {
          AddToCompletionPoints(g_unk00aaf8e8);
          g_unk009c4a1c.got[1] += g_unk00aaf8e8;
          if (g_unk00aaf914 != 0) {
            AddToGoldBricks();
          }
        }
        if (g_unk00aaf90c != 0) {
          g_unk009c4a1c.total[1] += g_unk00aaf8ec;
          if (Game_->areas[i].done[0] != 0) {
            AddToCompletionPoints(g_unk00aaf8ec);
            g_unk009c4a1c.got[1] += g_unk00aaf8ec;
            if (g_unk00aaf918 != 0) {
              AddToGoldBricks();
            }
          }
          g_unk009c4a1c.total[1] += g_unk00aaf8ec;
          if (Game_->areas[i].done[1] != 0) {
            g_unk009c4a1c.got[1] += g_unk00aaf8ec;
            AddToCompletionPoints(g_unk00aaf8ec);
            if (g_unk00aaf918 != 0) {
              AddToGoldBricks();
            }
          }
        } else {
          g_unk009c4a1c.total[1] += g_unk00aaf8ec;
          if (Game_->areas[i].done[0] != 0 || Game_->areas[i].done[1] != 0) {
            if (area->flags & 0x4000) {
              Game_->true_hero_count[0]++;
            } else if (area->flags & 0x8000) {
              Game_->true_hero_count[1]++;
            }
            g_unk009c4a1c.got[1] += g_unk00aaf8ec;
            AddToCompletionPoints(g_unk00aaf8ec);
            if (g_unk00aaf918 != 0) {
              AddToGoldBricks();
            }
          }
        }
        g_unk009c4a1c.total[1] += g_unk00aaf8f0;
        if (Game_->areas[i].flags7 & 1) {
          g_unk009c4a1c.got[1] += g_unk00aaf8f0;
          AddToCompletionPoints(g_unk00aaf8f0);
        }
        g_unk009c4a1c.total[1] += g_unk00aaf8e4;
        if (Game_->areas[i].flags7 & 2) {
          g_unk009c4a1c.got[1] += g_unk00aaf8e4;
          AddToCompletionPoints(g_unk00aaf8e4);
          if (g_unk00aaf924 != 0) {
            AddToGoldBricks();
          }
        }
      }
    }
  }
  if (MissionSys != 0) {
    for (i = 0; i < MissionSys->count; i++) {
      g_unk009c4a1c.total[3] += g_unk00aaf8f4;
      if (Game_->missions.completed[i] != 0) {
        g_unk009c4a1c.got[3] += g_unk00aaf8f4;
        AddToCompletionPoints(g_unk00aaf8f4);
        if (g_unk00aaf92c != 0) {
          AddToGoldBricks();
        }
      }
    }
  }
  for (i = 0; i < EPISODECOUNT; i++) {
    g_unk009c4a1c.total[0] += g_unk00aaf8d4;
    if (Game_->episodes[i].superstory_complete != 0) {
      g_unk009c4a1c.got[0] += g_unk00aaf8d4;
      AddToCompletionPoints(g_unk00aaf8d4);
      if (EpisodeGoldBrickForSuperStory != 0) {
        AddToGoldBricks();
      }
    }
  }
  for (i = 0; i < CheatSystem->cheats_count; i++) {
    if (!(CheatSystem->cheats[i].cheat->flags & 0x1000000)) {
      g_unk009c4a1c.total[4] += g_unk00aaf8f8;
      if (CheatUnlocked(i) != 0) {
        g_unk009c4a1c.got[4] += g_unk00aaf8f8;
        AddToCompletionPoints(g_unk00aaf8f8);
      }
    }
  }
  for (i = 0; i < g_unk009cbca0; i++) {
    if (g_unk009cbd18[i].f8 > 0 && g_unk009cbd18[i].b2 != 3 &&
        g_unk009cbd18[i].b2 != 4) {
      g_unk009c4a1c.total[5] += g_unk00aaf8fc;
      if (Game_->shop_hints[i / 32] & (1ULL << (i % 32))) {
        g_unk009c4a1c.got[5] += g_unk00aaf8fc;
        AddToCompletionPoints(g_unk00aaf8fc);
      }
    }
  }
  for (i = 0; i < g_unk00aaf908; i++) {
    g_unk009c4a1c.total[6] += g_unk00aaf900;
    if (Game_->shop_gold_bricks[i / 32] & (1ULL << (i % 32))) {
      // The original counts these with the hints, not in got[6].
      g_unk009c4a1c.got[5] += g_unk00aaf900;
      AddToCompletionPoints(g_unk00aaf900);
      AddToGoldBricks();
    }
  }
}

void Unk004eced0(i32 n);

void Unk004ecea0(i32 n);

void FUN_00434da0() {
  i32 n = 0;
  for (i32 i = 0; i < CheatSystem->cheats_count; i++) {
    CHEAT_s *c = CheatSystem->cheats[i].cheat;
    if (c && !(c->flags & 0x1000000)) {
      UnlockCheat(i);
      Unk004ecea0(n);
      if (CheatSystem->cheats[i].b0f != -1) {
        if (!(Game_->areas[CheatSystem->cheats[i].b0f].flags7 & 1)) {
          Game_->areas[CheatSystem->cheats[i].b0f].flags7 |= 1;
        }
      }
      n++;
    }
  }
  for (i32 k = 0; k < 3; k++) {
    Game_->shop_cheats[k] = -1;
  }
}

void Cheats_UnlockFlagged_00434e90() {
  i32 n = 0;
  for (i32 i = 0; i < CheatSystem->cheats_count; i++) {
    CHEAT_s *c = CheatSystem->cheats[i].cheat;
    if (c && (c->flags & 0x2000000)) {
      UnlockCheat(i);
      Unk004eced0(n);
      c = CheatSystem->cheats[i].cheat;
      if (c->flags & 0x2000000) {
        Cheat_SetOn(c, 1, 1);
      }
      n++;
    }
  }
  *(i32 *)&Game_->shop_suits[0] = -1;
  *(i32 *)&Game_->shop_suits[1] = -1;
  *(i32 *)&Game_->shop_suits[2] = -1;
}

struct CoinType00434f60 {
  char pad0[0xd];
  u8 randomCount;
  char pade[0x10 - 0xe];
  i16 firstModel;
  char pad12[0x3c - 0x12];
};

extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;
struct Unk0093d348;
extern Unk0093d348 g_unk0093d348[];
extern i32 g_unk00ac9424, g_unk00ac942c, g_unk00ac9434;
extern i32 g_unk00ac9438;
struct LEVELDATA_s;
extern LEVELDATA_s *NewLData;

void MenuReset(void);
void ResetPlayer(GameObject_s *object, i32 reset_moves, nuvec_s *position,
                 i32 snap_to_surface);
f32 FUN_004b9f70(void);
void Jump_AvgPlayerValue();
void SetPlayer();
i32 GetRandomCoinType();
void GameFog_Reset(void);
struct UnkShadowObj;
void ConfigureComplexShadow(GameObject_s *object);

void FUN_00434f60() {
  i32 i;
  GameObject_s **players = (GameObject_s **)Player;
  if (WORLD->current_level->flags & 2) {
    MenuReset();
  }
  for (i = 0; i < 8; ++i) {
    if (players[i] != 0 && (players[i]->flags1410 & 0x10000000) == 0) {
      ResetPlayer(players[i], 1, 0, 1);
    }
  }
  f32 speed = FUN_004b9f70();
  if (speed > g_unk009ca090) {
    g_unk009ca090 = speed;
  }
  Jump_AvgPlayerValue();
  SetPlayer();
  g_unk00ac942c = WORLD->area != 0 ? g_unk00ac9424 : 0;
  g_unk00ac9438 = g_unk00ac9434;
  NewLData = 0;
  NewMode = 0;
  for (i = 0; i < 2; ++i) {
    if (players[i] != 0 && players[i]->coin_packet != 0) {
      CoinType00434f60 *type =
          &((CoinType00434f60 *)g_unk0093d348)[GetRandomCoinType()];
      players[i]->coin_packet->lastcoin = type->firstModel;
      if (type->randomCount > 0) {
        players[i]->coin_packet->lastcoin +=
            (i16)(qrand() / (0xffff / type->randomCount + 1));
      }
    }
  }
  GameObject_s *object = Obj;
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
struct Unk63fd00Owner;
struct RippleResetView;
struct Unk00655960Obj;
struct level_sfx_pulse_prefix_s;
struct GAMEANIMSYS_s;
struct GIZMOSYS_s;
struct Unk5edbf0World;
struct PlatWorld;
struct Unk6390d0Sys;
struct Obj006360e0;
struct GIZFLOW;
struct FLOWPROGRESS;
struct List00430f30;
struct cutsys_s;
struct OPTIONSSAVE_s;
struct Unk006be0b0Proc;
struct GIZMOBLOWUPTYPE_s;
struct RIPPLE_SET;

struct nugspline_s;

extern i32 g_unk00ac98f8;
extern u32 ResetBits;
extern f32 g_unk00aca07c;
extern i32 texanimbits;
extern i32 g_unk00a27b4c;
extern TIMER g_unk00a94fa4;
struct TIMER_s;
extern TIMER PauseTimer;
extern TIMER_s JoinInTimer;
extern i32 g_unk00ad00bc;
extern f32 DEFAULT_MOVE_RANGE;
extern f32 g_unk009c4ffc;
extern u32 g_unk009613b4;
struct GameObject_s;
extern GameObject_s *g_alertObjA;
extern f32 drop_back_in_timer;
struct GameObject_s;
extern GameObject_s *g_alertObjB;
extern f32 g_alertTimerB;
extern u32 g_unk00ac91f0;
extern u32 g_unk00ac91f4;
extern u32 g_unk00ac91f8;
extern f32 chattersfxwait;
extern i32 last_chatter_sfx;
extern f32 g_unk00ac9890;
extern i32 g_unk00ac9908;
extern i32 g_unk00ac98c8;
extern i32 g_unk00ac9458;
extern f32 g_unk00ac983c;
extern u8 LevelLightingData[0x2ec];
extern i32 party_under_cover;
extern i32 nbaddies_can_see_players;
extern i32 g_unk009c4b54;
extern i32 g_unk009c4b4c;
extern f32 LevTime[16];
extern GIZMOBLOWUPTYPE_s *g_unk00ac639c;
extern GIZMOBLOWUPTYPE_s *g_unk00ac63a0;
extern u32 g_unk009c91b0[2];
extern nuhspecial_s LevHSpecial[88];
extern i32 g_unk00aca070;
extern i32 g_unk00ac9fd0;
extern void *g_unk00aca7a8;
extern f32 g_unk00935944;
extern i32 LookAtBoth;

extern i32 WeaponInOut_NoAIJediSfx;
extern i32 g_unk009c80a4;

void FUN_004a77e0(i32 index, WORLDINFO_s *src);
void ResetScene(nugscn_s *scene, RS_PROG *progress);
void GizmoBlowupVisibilityOverrides(WORLDINFO_s *world);
void SetTexAnimSignals(void);
void CutScenes_Reset(WORLDINFO_s *world);
void NuSound3Update();
void FUN_00612060();
void FUN_005f8b00();
void FUN_005d83d0(void);
extern "C" void Bolts_Reset();
void Unk_0040e990(void);
void Detonators_Reset();
void PartsClear(void);
void ResetExplosions(void);
void ResetShoveSystem(void);
void FUN_006374c0(i32 a, i32 b);
void Panel_Clear();
void GameCam_Reset(GAMECAMERA_s *cam);
void ResetGameMessages(void);
void Tag_ResetTransfers(void);
void Hint_Reset(void);
void Hint_CancelCurrent(void);
void FUN_00659450(char *sys);
void Backdrop_initLists(struct BDSYS_s *sys);
void Pulses_Reset(level_sfx_pulse_prefix_s *system);
void NuSound3StopRumble(void);
void Unk_ClearShort_004e27e0(void);
void FUN_0063fd00(WORLDINFO_s *owner);
void Hint_SetHintFromId(i32 hint_id, i32 force, i32 allow_completed);
void ResetRepeatSfx(void);
void SurfaceMaskOn(u32 *surface_mask);
void FUN_005f8af0(int *p);
void RippleReset(RippleResetView *v);
void Grabber_Reset(struct WORLDINFO_s *world);
void HideAllFaderSpecials(WORLDINFO_s *obj);
void GizmoSysClearLevelProgress(void *world, i32 progress_index);
void GameAnimSys_ReStoreProgress(GAMEANIMSYS_s *system, i32 index);
void GizmoSysReset(GIZMOSYS_s *gizmo_sys, void *world, i32 progress_index);
void List00430f30ClearFlag(List00430f30 *l);
GIZMOBLOWUPTYPE_s *GizmoBlowup_FindType(char *name, WORLDINFO_s *world);
void DrawBossHitPoints(i32 a, i32 b);
void ResetForceBack();
void FUN_0041e3e0();
void GameAISysReset(AISYS_s *system);
void FUN_00637e20(i32 restore_progress);
void AIScriptInitConditions(AISYS_s *sys);
void PlayerItems_RemoveItems(GameObject_s *obj, i32 a, i32 b, i32 drop,
                             unsigned __int64 mask, i32 e);
void FUN_005f5290(GameObject_s *obj, i32 current);
struct AISCRIPTPROCESS_s;
i32 AIScriptSetBaseScriptStateByName(AISCRIPTPROCESS_s *processor, char *name);
void FUN_005f4b20(WORLDINFO_s *world);
void FUN_00445230(i32 check_hostility);
void ResetRadios(void);
void FUN_006364f0(WORLDINFO_s *world);
void SuperCounters_FixUpGizmos(WORLDINFO_s *wp);
void FUN_00409230(AITRIGGERSETSYS_s *p);
void FUN_0040a6b0(WORLDINFO_s *a, AITRIGGERSET_s *objs);
int NuSpecialExistsFn(nuhspecial_s *sp);
void FUN_004f2bc0(WORLDINFO_s *world);
void FUN_006390d0(Unk6390d0Sys *sys);
void SetDefaultAudioOptions005a06e0(i32 a, OPTIONSSAVE_s *options);
void FUN_00617080(i32 a0, f32 a1, f32 a2, f32 a3, f32 a4, i32 a5, i32 a6);
void *NewCutScene(CUTINFO_s *info, cutsys_s *system, char *name);
void Cheats_Reset(void);
void Cheats_TurnOff(i32 cheat);
void SetBonusCoinTarget(WORLDINFO_s *w);
void Unk_0061b530(void);
void oneAtOnce_SetNumAttackers(i32 attackers);
void ResetGizFlow(GIZFLOW *system, FLOWPROGRESS *progress);
void CreditsClearDebris(LEVELPROGRESS_s *obj);
void Credits_FillFlags(LEVELPROGRESS_s *p);
void SuperCounters_TurnOffChars(SUPERCOUNTER *base, u16 *mask, i32 count);
void Tag_SetMode(i32 mode, f32 a, i32 b);

void CheckResetBits() {
  i32 i;
  g_unk009c4a14 = 0.0f;
  g_unk00ac98f8 = 0;
  if ((ResetBits & 0x20) != 0 && WORLD->current_level->area_level_index != -1) {
    FUN_004a77e0(WORLD->current_level->area_level_index, WORLD);
  }
  Cheats_Reset();
  g_unk00aca07c = 0.0f;
  if (WORLD->level_progress != 0) {
    ResetScene(WORLD->current_gscn, (RS_PROG *)WORLD->level_progress);
    WORLD->level_progress->flags |= 1;
  }
  GizmoBlowupVisibilityOverrides(WORLD);
  texanimbits = 0;
  SetTexAnimSignals();
  SetTexAnimSignals();
  CutScenes_Reset(WORLD);
  if (g_unk00a27b4c == 0) {
    NuSound3Update();
  }
  if ((ResetBits & 0x40) == 0) {
    FUN_00434f60();
  }
  if (g_unk00a27b4c == 0) {
    NuSound3Update();
  }
  Rail_Reset(WORLD->rail_sys);
  FUN_00612060();
  FUN_005f8b00();
  FUN_005d83d0();
  Bolts_Reset();
  Unk_0040e990();
  if ((ResetBits & 1) != 0) {
    Detonators_Reset();
  }
  PartsClear();
  ResetExplosions();
  ResetShoveSystem();
  FUN_006374c0(-1, -1);
  Panel_Clear();
  GameCam_Reset(GameCam);
  ResetGameMessages();
  Tag_ResetTransfers();
  Hint_Reset();
  Hint_CancelCurrent();
  FUN_00659450((char *)WORLD->trafficanim_sys);
  Backdrop_initLists(WORLD->bd_sys);
  Pulses_Reset(WORLD->pulses_sys);
  NuSound3StopRumble();
  ResetTimer(&GameTimer, 0.0f);
  ResetTimer(&g_unk00a94fa4, 0.0f);
  ResetTimer(&PauseTimer, 0.0f);
  ResetTimer(&JoinInTimer, 0.0f);
  Unk_ClearShort_004e27e0();
  memset(&g_unk009c49e4, 0, sizeof(g_unk009c49e4));
  if (WORLD->lightning != 0) {
    WORLD->lightning->Reset();
  }
  FUN_0063fd00(WORLD);
  g_unk00ad00bc = 0;
  if ((ResetBits & 0x20) != 0 && MissionSys != 0) {
    ResetTimer(&MissionSys->timer, 0.0f);
  }
  Hint_SetHintFromId(-1, 0, 0);
  ResetRepeatSfx();
  DEFAULT_MOVE_RANGE = 0.0f;
  g_unk009c4ffc = 0.0f;
  g_alertObjA = 0;
  drop_back_in_timer = 0.0f;
  g_alertObjB = 0;
  g_alertTimerB = 0.0f;
  SurfaceMaskOn(&g_unk009613b4);
  FUN_005f8af0((int *)&g_unk00ac91f0);
  FUN_005f8af0((int *)&g_unk00ac91f4);
  FUN_005f8af0((int *)&g_unk00ac91f8);
  RippleReset((RippleResetView *)g_unk009c4b24);
  Grabber_Reset(WORLD);
  HideAllFaderSpecials(WORLD);
  chattersfxwait = 3.0f;
  g_unk009c4b30 = 1.0f;
  g_unk009c4b34 = 1.0f;
  last_chatter_sfx = -1;
  g_unk009394c4[1] = -1;
  g_unk009394c4[0] = -1;
  g_unk00ac9890 = 0.0f;
  g_unk00ac983c =
      g_unk00ac9908 != 0 && (WORLD->current_level->flags & 0x1000000) != 0
          ? 3.0f
      : g_unk00ac98c8 != 0 && (g_unk00ac9458 & 1) == 0 ? 3.0f
                                                       : 0.0f;
  memset(LevelLightingData, 0, sizeof(LevelLightingData));
  party_under_cover = 0;
  nbaddies_can_see_players = 0;
  g_unk009c4b54 = 0;
  g_unk009c4b4c = 0;
  if (g_unk009c4a58 != 0) {
    LevTime[1] = 0.0f;
    LevTime[0] = 0.0f;
  }
  if (WORLD->api_object_sys != 0) {
    WORLD->api_object_sys->los_flags &= ~1;
  }
  if ((ResetBits & 0x20) != 0) {
    GizmoSysClearLevelProgress(WORLD, WORLD->current_level->area_level_index);
  }
  GameAnimSys_ReStoreProgress(WORLD->game_anim_sys,
                              WORLD->current_level->area_level_index);
  GizmoSysReset(WORLD->gizmo_sys, WORLD,
                WORLD->current_level->area_level_index);
  List00430f30ClearFlag((List00430f30 *)WORLD->f5300);
  g_unk00ac639c = GizmoBlowup_FindType("red_brick", WORLD);
  g_unk00ac63a0 = GizmoBlowup_FindType("Mushroom", WORLD);
  if ((ResetBits & 1) != 0) {
    DrawBossHitPoints(0, 0);
    ResetForceBack();
    FUN_0041e3e0();
    GameAISysReset(WORLD->aisys);
    FUN_00637e20(1);
    AIScriptInitConditions(WORLD->aisys);
    for (i = 0; i < 8; ++i) {
      if (Player[i] == 0) {
        continue;
      }
      InitPlayerAI(Player[i]);
      ((void (*)(GameObject_s *, i32, i32, i32,
                 unsigned __int64))PlayerItems_RemoveItems)(Player[i], 1, 1, 0,
                                                            0);
      FUN_005f5290(Player[i], 1);
      InitPartyCharacterScript(Player[i], 0);
      if (FreePlay == 0 && Mission_Active(0) == 0 && Player[i]->p1158 == 0 &&
          AIScriptSetBaseScriptStateByName(
              (AISCRIPTPROCESS_s *)&Player[i]->u290, "InActive") != 0) {
        Player[i]->flags1fc &= ~0x1000;
      } else {
        InitPartyCharacterScript(Player[i], 1);
      }
    }
  } else {
    FUN_00637e20(0);
  }
  FUN_005f4b20(WORLD);
  if (g_unk009c4a54 != 0) {
    FUN_00445230(0);
  }
  if ((ResetBits & 2) != 0) {
    for (i = 0; i < 8; ++i) {
      if (Player[i] != 0) {
        Player[i]->shield_state = 4;
      }
    }
  }
  if ((ResetBits & 4) != 0) {
    for (i = 0; i < 8; ++i) {
      if (Player[i] != 0) {
        if ((Player[i]->flags1fc & 0x80) != 0) {
          Player[i]->f1534 = 2.5f;
        } else {
          Player[i]->f1534 = 0.0f;
        }
      }
    }
  }
  ResetRadios();
  FUN_006364f0(WORLD);
  SuperCounters_FixUpGizmos(WORLD);
  FUN_00409230(WORLD->ai_trigger_set_sys);
  FUN_0040a6b0(WORLD, (AITRIGGERSET_s *)WORLD->ai_trigger_set_sys);
  if ((ResetBits & 0x10) != 0) {
    for (i = 0; i < 8; ++i) {
      if (Player[i] != 0) {
        ResetPlayer(Player[i], 1, 0, 0);
      }
    }
    g_unk009ca090 = FUN_004b9f70();
  }
  memset(g_unk009c91b0, 0, sizeof(g_unk009c91b0));
  for (i = 0; i < 88; ++i) {
    if (NuSpecialExistsFn(&LevHSpecial[i]) != 0) {
      g_unk009c91b0[(u32)i >> 5] |= (unsigned __int64)1 << (i & 31);
    }
  }
  WORLD->blowup_targets = 0;
  void (*reset_level)(WORLDINFO_s *) =
      (void (*)(WORLDINFO_s *))WORLD->current_level->fns[2];
  if (reset_level != 0) {
    reset_level(WORLD);
  }
  if (g_unk00935e34 != 0) {
    FUN_004f2bc0(WORLD);
  }
  FUN_006390d0((Unk6390d0Sys *)WORLD->char_platform_sys);
  SetDefaultAudioOptions005a06e0((i32)WORLD, &Game_->options);
  TempOptions.sound_volume = Game_->options.sfx_volume;
  TempOptions.music_volume = Game_->options.music_volume;
  TempOptions.master_volume = Game_->options.master_volume;
  if (WORLD->level_progress != 0 && (WORLD->level_progress->flags & 2) == 0 &&
      WORLD->camera_splines[1] != 0 && g_unk00aca070 == 0 &&
      g_unk00ac9fd0 == 0 && g_unk009c4a60 == 0) {
    // The spline is passed as a pointer: an (i32) cast lets VC8 keep the
    // tested value instead of loading it again.
    ((void (*)(nugspline_s *, f32, f32, f32, f32, i32, i32))FUN_00617080)(
        WORLD->camera_splines[1], 0.0f, 2.0f, 0.0f, 1.0f, 0, 1);
  }
  g_unk00aca070 = 0;
  g_unk009c4a60 = 0;
  if (g_unk00aca7a8 != 0) {
    ((void (*)(void *, cutsys_s *, char *, i32))NewCutScene)(
        g_unk00aca7a8, WORLD->cutscene_sys, 0, 0);
    g_unk00aca7a8 = 0;
  }
  if (BonusArea != 0) {
    Cheats_TurnOff(1);
  }
  SetBonusCoinTarget(WORLD);
  ResetBits = 0;
  g_unk009c4a58 = 0;
  g_unk009c4a5c = 0;
  Unk_0061b530();
  if (g_unk00a27b4c == 0) {
    NuSound3Update();
  }
  g_unk00935944 = 0.1f;
  WORLD->reset_flags_all = 1;
  LookAtBoth = 0;
  oneAtOnce_SetNumAttackers(1);
  if (WORLD->level_progress != 0 && (WORLD->level_progress->flags & 2) != 0) {
    WORLD->belt_active = (WORLD->level_progress->flags >> 2) & 1;
  }
  if (WORLD->level_progress != 0) {
    ResetGizFlow(WORLD->giz_flow,
                 (FLOWPROGRESS *)WORLD->level_progress->giz_flow);
  } else {
    ResetGizFlow(WORLD->giz_flow, 0);
  }
  CreditsClearDebris(WORLD->level_progress);
  Credits_FillFlags(WORLD->level_progress);
  SuperCounters_TurnOffChars(g_unk00aaf96c, Game_->super_counters, 1);
  if (WORLD->area != 0 && (WORLD->area->flags & 0x40) != 0) {
    Tag_SetMode(3, 1.0f, 0x1e);
  } else if (VehicleArea != 0) {
    Tag_SetMode(2, 0.0f, 0xc);
  } else {
    Tag_SetMode(2, 7.5f, 0xe);
  }
  WeaponInOut_NoAIJediSfx = 0;
  g_unk009c80a4 = 0;
  if (WORLD->area != 0 && (WORLD->area->flags & 0x10) != 0 &&
      g_unk00ac942c < g_unk00ac9424) {
    g_unk00ac942c = g_unk00ac9424;
    if (g_unk00ac9424 > 10) {
      g_unk00ac942c = 10;
    }
  }
}

struct nuhspecial_s;
struct GAMECAMERA_s;
struct PART_s;

void KillPart(PART_s *part, i32 reason);
void MakeThrowVector(nuvec_s *out_, nuvec_s *from, nuvec_s *q_, nuvec_s *vel,
                     f32 spd, f32 grav);
i32 ObjHitObj_Flags(GameObject_s *object);
struct Unk63a1d0Obj;
i32 NewBlockAction(GameObject_s *obj);
void NewRumble(struct nupad_s *pad, float strength, i32);
void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis,
                    nuvec_s *source);
void FUN_004c3920(GameObject_s *p);
struct Unk004fc450Obj;
i32 getMaxTorpedos(GameObject_s *obj);

void DeflectPart(PART_s *part, GameObject_s *object, f32 speed, f32 gravity,
                 i32 deflect, i32 debris) {
  NUMTX matrix = part->transform;
  u32 flags = part->flags10c;
  i32 type = part->type;
  GameObject_s *owner = part->owner;
  nuhspecial_s *special = part->source_special;
  f32 radius = part->collision_radius;
  nuvec_s velocity;
  AddPartParams params;
  KillPart(part, 0);
  if (deflect != 0 && owner != 0) {
    if ((object->flags1fc & 0x80) != 0 && owner->b24c == -1) {
      MakeThrowVector(&velocity, (nuvec_s *)&matrix.m30,
                      &owner->collision_position, &owner->velocity, speed,
                      gravity);
    } else {
      velocity.x = velocity.y = 0.0f;
      velocity.z = 2.0f;
      NuVecRotateX(&velocity, &velocity,
                   (i32)(qrand() * (1.0f / 65535.0f) * -5461.0f));
      NuVecRotateY(&velocity, &velocity,
                   (i32)(qrand() * (1.0f / 65535.0f) * 10922.0f +
                         (object->movement_facing_angle - 0x1555)));
    }
    params = Default_ADDPART;
    params.matrix = &matrix;
    params.velocity = &velocity;
    params.start_radius = radius;
    params.gravity = gravity;
    params.part_id = type;
    params.special = special;
    params.flags = flags;
    params.owner = object;
    params.collision_fn = PartCollide_3D;
    params.time_step = FRAMETIME;
    PART_s *deflected = AddPart(&params);
    if (deflected != 0) {
      deflected->force_flags = ObjHitObj_Flags(object);
      if (part->deflect_callback != 0) {
        part->deflect_callback(deflected);
      }
    }
  }
  if (object != 0) {
    if (object->character_context == 0x18) {
      NewBlockAction(object);
    }
    NewRumble((struct nupad_s *)object->p112c->bound_pad, 0.75f, 0);
    GameCam_Judder(GameCam, -0.2f, 0, 0);
    if (debris != -1) {
      FUN_004c3920(object);
    }
  }
}

struct GameObject_s;
struct nupad_s;
void NewBuzz(nupad_s *pad, f32 duration, i32 a);

struct Pickup00436170 {
  char pad0[0x16];
  u8 variant; // 0x16
  char pad17[0x25 - 0x17];
  u8 type; // 0x25
  char pad26[0x2c - 0x26];
};

extern PART_s *Part;
extern f32 ForceThrowSpeed;
extern f32 ForceThrowGravity;
extern CHARCONTEXTINFO *CInfo;

struct FlagView;
struct Unk5f04a0Obj;
struct Unk659f80Obj;
struct Obj005dfb30;
struct PowerObjView;
struct Unk0048dd90Obj;
u32 ObjBlocking(GameObject_s *object);
i32 FUN_005f04a0(Unk5f04a0Obj *p, i32 v);
void FUN_0065ba90(PART_s *p);
void FUN_00659f80(GameObject_s *object);
i32 CannotKill(Obj005dfb30 *obj);
void ReleaseBuildIt(GameObject_s *player, i32 blend);
struct bolt_s;
void ObjHitShield(GameObject_s *attacker, GameObject_s *target, i32 damage,
                  bolt_s *bolt);
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage,
              i32 flags, i32 probe, i32 context);
i32 SphereSphereOverlapScaleY(nuvec_s *position_a, float radius_a,
                              float y_radius_a, nuvec_s *position_b,
                              float radius_b, float y_radius_b);
i32 NuAtan2D(f32 dx, f32 dy);
void FUN_0048db00(PowerObjView *obj, nuvec_s *pos);
void FUN_0048ba20(GameObject_s *object, nuvec_s *position, u16 rotation, i32);
void FUN_0048dd90(i32 id, Unk0048dd90Obj *o);
void GizmoPickup_CollectCoin(WORLDINFO_s *world, nuvec_s *position,
                             i32 type_index, i32 model_variant,
                             GameObject_s *object, i32 ignored);

void PartCollide(PART_s *part, i32 threeDimensional) {
  i32 i;
  i32 slot;
  i32 count;
  nuvec_s minimum;
  nuvec_s maximum;
  nuvec_s direction;
  Pickup00436170 pickup;
  GameObject_s *object;
  GameObject_s *api;
  struct TORPEDOPACKET_s *torpedo;
  i8 context;
  i32 effect;
  f32 speed;
  u16 angle;

  minimum.x = part->position.x - part->collision_radius;
  maximum.x = part->collision_radius + part->position.x;
  minimum.y = part->position.y - part->collision_radius;
  maximum.y = part->collision_radius + part->position.y;
  minimum.z = part->position.z - part->collision_radius;
  maximum.z = part->collision_radius + part->position.z;
  object = Obj;
  api = Obj;
  slot = (i32)(((u8 *)part - (u8 *)Part) / sizeof(PART_s));
  for (i = 0; i < HIGHGAMEOBJECT; ++i, ++object, ++api) {
    if ((api->flags1fc & 1) == 0 || (api->flags1fc & 0x1000) == 0 ||
        api->b257 != 0) {
      continue;
    }
    context = object->character_context;
    if ((CInfo[context].flags & 0x8000) != 0 || (object->b130c & 0x20) != 0) {
      continue;
    }
    if (part->force_player_mask == 0 || (part->b21a & 4) != 0) {
      if (object == part->owner) {
        if (part->scale_time < 0.5f) {
          continue;
        }
      } else if (api->b24c != -1 && part->scale_time < 0.25f) {
        continue;
      }
    } else if ((part->flags10c & 0x8000) == 0 && part->owner == object) {
      continue;
    }
    if (context == 0x3b || context == 0x39 || context == 0x3c) {
      continue;
    }
    if ((part->flags10c & 0x4000) != 0 && part->hostility == api->object_id) {
      continue;
    }
    if ((part->flags10c & 4) != 0 && (api->flags1fc & 0x80) == 0) {
      continue;
    }
    if (minimum.x > api->collision_max.x || maximum.x < api->collision_min.x ||
        minimum.z > api->collision_max.z || maximum.z < api->collision_min.z) {
      continue;
    }
    if (threeDimensional != 0) {
      if ((api->p54->model_flags & 0x2000) == 0 ||
          (part->flags10c & 0x40) == 0) {
        if (minimum.y > api->collision_max.y ||
            maximum.y < api->collision_min.y) {
          continue;
        }
      }
    }
    if ((part->b21a & 4) != 0) {
      FUN_005f04a0((Unk5f04a0Obj *)part, (i32)object);
      continue;
    }
    if ((part->b21a & 0x20) != 0) {
      ((void (*)(PART_s *, GameObject_s *))FUN_0065ba90)(part, object);
      continue;
    }
    if ((part->flags10c & 0x40) == 0) {
      if ((api->p54->game_character->flags13c & 0x8000) != 0) {
        continue;
      }
      if (!SphereSphereOverlapScaleY(
              &part->position, part->collision_radius, part->collision_radius,
              &api->collision_position, api->collision_radius, api->height)) {
        continue;
      }
      if (!((part->b148 & 2) != 0 &&
            (part->flags10c & 0x1000008) == 0x1000008)) {
        KillPart(part, 1);
      }
      if ((part->flags10c & 8) != 0 &&
          !((part->flags10c & 0x1000000) != 0 && (part->b148 & 2) != 0) &&
          ((api->flags1fc & 0x80) != 0 || (part->flags10c & 0x800000) == 0)) {
        if (ObjBlocking(object)) {
          effect = object->blade != -1
                       ? (&g_unk00940770[0][2])[object->blade * 8]
                       : -1;
          DeflectPart(part, object, ForceThrowSpeed, ForceThrowGravity, 0,
                      effect);
        } else {
          GameCam_Judder(GameCam, 0.2f, 0, 0);
          ReleaseBuildIt(object, 0);
          FUN_00659f80(object);
          if (object->f11cc >= 1.0f) {
            ObjHitShield(part->owner, object, object->shield_hitpoints, 0);
          } else if (CannotKill((Obj005dfb30 *)object)) {
            NewRumble((nupad_s *)part->owner->p112c->bound_pad, 0.5f, 0);
            NewRumble((nupad_s *)object->p112c->bound_pad, 0.5f, 0);
          } else {
            ((i32 (*)(GameObject_s *, GameObject_s *, i32, i32, i32, i32))
                 ObjHitObj)((part->flags10c & 0x10000) != 0 ? 0 : part->owner,
                            object, part->damage, part->force_flags, 0, 1);
          }
        }
      }
      if (api->b257 != 0 || (api->flags1fc & 2) != 0) {
        continue;
      }
      if ((part->b148 & 1) == 0) {
        speed = api->p54->game_character->run_speed;
        if (api->scaled_radius > 1.0f) {
          speed /= api->scaled_radius;
        }
        NuVecNorm(&direction, &part->velocity);
        api->velocity.x += direction.x * speed;
        api->velocity.z += direction.z * speed;
      }
      if ((part->flags10c & 0x2000000) != 0 &&
          ((part->flags10c & 0x4000000) == 0 || (part->b148 & 2) != 0)) {
        angle = NuAtan2D(api->position.x - part->position.x,
                         api->position.z - part->position.z);
        api->v200.x = NuSinApprox(angle) * api->p54->game_character->run_speed;
        api->v200.z = NuCosApprox(angle) * api->p54->game_character->run_speed;
      }
    } else {
      if ((part->b148 & 2) == 0) {
        if (part->type != 0xaa || !(part->scale_time >= 0.5f) ||
            (VehicleArea == 0 && (object->current_hp <= 0 ||
                                  object->current_hp >= object->hitpoints))) {
          if (part->type == 0xaa) {
            continue;
          }
          if (!(part->scale_time >= (f64)(slot % 11) * (f64)0.05f + 0.75)) {
            continue;
          }
        }
      }
      if ((api->flags1f8 & 0x40000) != 0) {
        KillPart(part, 2);
        continue;
      }
      if (part->type == 0xaa) {
        ((void (*)(GameObject_s *, nuvec_s *, i32))FUN_0048db00)(
            object, &part->position, 1);
        KillPart(part, 2);
      } else if (part->type == 0xb2) {
        ((void (*)(GameObject_s *, nuvec_s *, u16, i32))FUN_0048ba20)(
            object, &part->position, part->rotation_y, 1);
        KillPart(part, 2);
      } else if (part->force_player_mask == 3) {
        if ((api->p54->model_flags & 0x2000) == 0) {
          continue;
        }
        if (object->torpedo == 0) {
          continue;
        }
        count = object->torpedo->count;
        torpedo = object->torpedo;
        if (count < getMaxTorpedos(object)) {
          torpedo->pickup_positions[count] = part->position;
          object->torpedo->pickup_data[object->torpedo->count] =
              part->pickup_data;
          object->torpedo->pickup_flags[object->torpedo->count] =
              part->pickup_flags;
          ++object->torpedo->count;
          object->torpedo->pickup_timer = 0.0f;
          object->torpedo->pickup_state = 0;
          KillPart(part, 2);
        }
      } else {
        FUN_0048dd90(part->type, (Unk0048dd90Obj *)&pickup);
        GizmoPickup_CollectCoin(WORLD, &part->position, pickup.type,
                                pickup.variant, object, 1);
        KillPart(part, 2);
      }
    }
  }
}

void Game_KillPart(char *obj, i32 mode) {
  if (mode == 1) {
    u8 flags = obj[0x216];
    if (flags != 0xff) {
      if (flags & 1) {
        if (Player[0] != 0) {
          NewBuzz((nupad_s *)Player[0]->p112c->bound_pad, 0.2f, 0);
          NewRumble((nupad_s *)Player[0]->p112c->bound_pad, 0.8f, 0);
        }
      }
      if (obj[0x216] & 2) {
        if (Player[1] != 0) {
          NewBuzz((nupad_s *)Player[1]->p112c->bound_pad, 0.2f, 0);
          NewRumble((nupad_s *)Player[1]->p112c->bound_pad, 0.8f, 0);
        }
      }
    }
  }
}

void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 flags);
void GameCam_NewShake(GAMECAMERA_s *camera, f32 amount, f32 duration,
                      f32 speed);

void PartKill_ForceThrow(PART_s *part, i32 reason) {
  WorldInfo_CurrentlyActive();
  NewRumbleAllPlayers(0.7f, 0.0f, 0, 0);
  f32 amount = qrand() < 0x8000 ? 0.4f : -0.4f;
  GameCam_Judder(GameCam, amount, 2, 0);
  GameCam_NewShake(GameCam, 0.6f, 0.6f, 1.0f);
  GameAudio_PlaySfx(0x83, &part->position, 0, 0);
}

struct AREADATA_s;
void Unk_00496420(void);

void Areas_OpenAll(i32 flag) {
  i32 i;
  for (i = 0; i < AREACOUNT; i++) {
    if (flag == 0 || ADataList[i].challenge_trial_time != 0) {
      Game_->areas[i].open = 1;
      Game_->areas[i].area_complete = 1;
      u16 n = ADataList[i].challenge_trial_time;
      if (n > 0) {
        Game_->areas[i].challenge_trial_time = (f32)((f64)n - 0.5);
      }
      if (flag != 0) {
        Game_->areas[i].flags7 |= 2;
      }
    }
  }
  Game_->b3 = 1;
  if (WORLD != 0 && WORLD->current_level != 0 &&
      (WORLD->current_level->flags & 0x1000000) != 0) {
    ((void (*)(char *))Unk_00496420)(((char *)WORLD));
  }
  ReCalculateCompletionPoints();
}

// TCS layout, from saga-pc legoapi/legoapi_types.h

void NuLightSpeedBlurOldCameraPos(struct numtx_s *camera);

extern i16 id_PENGUIN_BOMB;
extern i32 g_unk009c9904;
extern i16 id_GLIDEPACK;
// An entry of the table Unk_InitItemTable works on.
extern EXTRAMODEL g_unk00935eb0[7];
extern Unk5a6490Block g_unk009363cc;
extern SUIT_s g_unk00936608[10];
extern Unk004e59a0Ent g_unk00936928[55];
extern i16 *g_unk00936bbc[8];

extern struct EPISODESAVE_s *EpisodeSave;

// from saga-pc legogame/game.cpp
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
struct Unk009c9c90Area;
extern Unk009c9c90Area *g_unk009c98e4;
struct NURAND_s;
extern NURAND_s GAMERAND;
extern nuvec_s v010;
u16 GetGenericGoon(i32 second, i32 random);
i32 ReleaseHearts(void);
float NuFloatRand(struct NURAND *rand);
GameObject_s *
AddDynamicCreature(i32 model, NUVEC *position, i32 angle, char *script_name,
                   struct AIPATHINFO_s *path_info_, AIGROUP_s *group,
                   i32 set_on_surface, struct nugspline_s *spline,
                   NUVEC *spline_offset, i32 spline_mode, i32 creature_set,
                   struct PLAYERITEMTYPE_s *item);
void AddPickups(i32 coins, i32 hearts, i32 torpedoes, i32 powerups,
                nuvec_s *position, nuvec_s *direction, f32 unused,
                i32 player_id, f32 speed, f32 lifetime, GameObject_s *owner,
                i32 random_types, i32 panel);

// from saga-pc legogame/game.cpp
void GizmoBlowupCreateStuff(GIZMOBLOWUP_s *blowup) {
  i32 coins;
  nuvec_s direction;
  char script[32] = "GoonBox";
  i32 model = ((i16 (*)(i32, i32))GetGenericGoon)(0, 0);
  f32 choice;
  i32 i;
  i32 count;
  if (*(i32 *)&WORLD->area == (i32)g_unk009c98e4) {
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
      GameObject_s *object =
          AddDynamicCreature(model, &blowup->mid_position, angle, script, NULL,
                             NULL, 1, NULL, NULL, 0, -1, NULL);
      if (object != NULL) {
        object->scale_override = 0.0f;
        object->f152c = 0.0f;
        object->scale = 0.0f * object->p54->model_scale;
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

void FUN_00437280() { g_unk009c4a64 = 0; }

i32 Unk_00437290(void) { return 0; }

i32 Unk_004372a0(void) { return 0; }

i32 Unk_004372b0(void) { return 0; }
struct DynPathInfo;
struct DynGroup;
struct PLAYERITEMTYPE_s;
char *NuSpecialGetName(nuhspecial_s *sp);
extern i32 netclient;
extern u8 aicreature_sets_alive[16];
extern i16 id_RAT;

void GameBlowUpBlownUpFn_Batman(GIZMOBLOWUP_s *blowup) {
  if (blowup != 0 && blowup->type != 0) {
    i32 area = *(i32 *)&WORLD->area;
    if (area != 0 && netclient == 0 &&
        (((i32)g_unk009c98e4 != 0 && area == (i32)g_unk009c98e4) ||
         (g_unk009c9904 != 0 && area == g_unk009c9904)) &&
        aicreature_sets_alive[15] < 5 &&
        (f64)qrand() * (f64)(1.0f / 65535.0f) < 16384.0) {
      char *name =
          NuSpecialGetName((nuhspecial_s *)((char *)blowup->type + 0x30));
      if (name != 0 && NuStrIStr(name, "bin") != 0) {
        AddDynamicCreature(id_RAT, &blowup->position, 0, "rat", 0, 0, 1, 0, 0,
                           0, 0x10, 0);
      }
    }
  }
}

i32 GetSfxId(const char *name);

// from saga-pc legogame/game.cpp
void GizObstacle_SetDefaultSFXFn_BATMAN(void *world, GIZOBSTACLE_s *obstacle) {
  if (obstacle->mode == 2 && obstacle->trigger_radius < 0.25f) {
    obstacle->sfx[0] = (i16)GetSfxId("SwPPad");
  }
}

// from saga-pc legogame/game.cpp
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
void Unk004374c0(WORLDINFO_s *world) {}

struct Unk00ac9d34;

i32 Unk_004374d0(void) { return (i32)g_obj00ac9d30.chars; }

extern i16 g_unk009ccaa0;

void ReCalculateCompletionPoints();
void FUN_00434da0();
void AddFancyMessageRGB(char *text, f32 x, f32 y, f32 scale, f32 duration,
                        i32 message_id, u8 red, u8 green, u8 blue);
void AddPartDebris(PARTDEBRISSYS *sys, i32 index, NUVEC *position);

// Hub build-it finish callback (saga-pc GizBuildIt_FinishFn_Game).
static void FUN_004374e0(void *buildit) {
  if (WORLD->area != NULL && (WORLD->area->flags & 0x40) != 0 &&
      buildit == g_unk009c8fc0[0] && (Game_->hub_flags & 0x80) == 0) {
    AddFancyMessageRGB(TTab[g_unk009ccaa0], 0.0f, 0.0f, 0.6f, 1.25f, 1, 255, 0,
                       0);
    FUN_00434da0();
    ReCalculateCompletionPoints();
    AddPartDebris((partdebrissys_s *)WORLD->part_debris_sys, 2,
                  &g_unk009c8fc0[0]->position);
  }
}

void FUN_00611700();

static void FUN_004375c0() {
  if ((i32)g_obj00ac9d30.chars != 0) {
    FUN_00611700();
  }
}

struct DETONATOR_s;
// as in gameapi/gamemessages_unk.cpp, with the -1 fields signed
typedef struct HUBAREAINFO_s HUBAREAINFO;
typedef struct HUBEPISODEINFO_s HUBEPISODEINFO;
struct SHARDSYS_s;
struct TRANSFORM_TYPE_s;
struct TORPEDO_TYPE_s;

void Unk_004e59a0(struct Unk004e59a0Ent *e);
i32 FindEpisodeOfLevel(i32 level, i32 *level_index_out);
void Unk_SetPair_0060d0c0(i32 a, i32 b);
void FUN_005fc3d0(VARIPTR *cursor, VARIPTR end);
void Unk_InitItemTable(SUIT_s *items, i32 count);
void Collection_Configure(char *file, VARIPTR *buffer, VARIPTR *end);
void LoadGameAudioSfx(char *filename, i32 a, i32 b);
void FUN_005a6490(struct Unk5a6490Block *b);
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
static i32 NearbyPlayerCheck_00432eb0(void);
extern "C" i32 Hub_PanelBusy(void);
i32 GetRandomCoinType(void);
static i32 Unk_00434040(struct Unk434040Obj *obj);
static i32 Unk_00432e50(void);
i32 Unk_005d7730(GameObject_s *);
i32 FUN_004b8610(GameObject_s *);
static void FUN_00432860(struct Unk00432860Obj *obj);
void CreditsGetUnk004ab9e0(char *, i32 *);
void FUN_004aba20(WORLDINFO_s *);
static i32 Unk_004340d0(struct GameObject_s *obj);
static i32 FUN_00434000(struct Unk434000Obj *obj);
static void Unk_004321c0(void);
void GizmoBlowup_TransformDraw_Game(GIZMOBLOWUP_s *);
static i32 Unk_004332f0(void);
static void Unk_004321d0(struct Unk4321d0Obj *obj, i32 n);
static i32 Unk_00432200(struct Unk432200Obj *obj);
static i32 Unk_00432230(struct GameObject_s *obj, struct Unk4321d0Obj *other);
static i32 Unk_00432280(void);
static u32 FUN_00432290(struct GameObject_s *obj);
static i32 Unk_004322d0(struct Unk4322d0Obj *obj);
static i32 FUN_00432310(i32, char **);
static i32 FUN_00432330(struct GameObject_s *obj);
static void GameObject_Release_00432420(GameObject_s *, i32);
static void FUN_00432780(struct GameObject_s *obj);
void FUN_004e2810(PLAYERITEMTYPE_s *, PART_s *, GameObject_s *);
void FUN_004e29d0(struct Unk_004e29d0_Obj *obj);
void FUN_004e2b10(GameObject_s *, numtx_s *, PLAYERITEMTYPE_s *, f32);
void FUN_004e3060(GameObject_s *, PLAYERITEM_s *, PART_s *, PLAYERITEMTYPE_s *,
                  f32, char *, u32);
i32 Unk_ReturnZero_004e3370(void);
i32 Unk_004e3380(void);
static i32 Unk_00433880(void *, f32 *);
static i32 GizBuildit_AutoBuildPos_Game(void *, nuvec_s *, nuvec_s *, u16 *);
struct GIZBUILDIT_s;
void Attracto_SetBuildItStepTime(GIZBUILDIT_s *);
static i32 Unk_00432810(void *context, GIZBUILDIT_s *obj, i32 a);
static i32 Unk_00432840(char *);
static i32 Unk_00432850(char *);
static i32 Unk_GetDefaultSfx(struct GameObject_s *obj, i32 sfx);
static i32 Unk_004323f0(struct Unk432200Obj *obj);
static void FUN_00432ea0(void);
static i32 FUN_00432f70(struct Unk432f70BuildIt *input);
static u8 Unk_00433110(void);
static void FUN_00432ff0(f32 *);
static void Unk_00433120(void);
static i32 Unk_00433130(void);
static i32 FUN_00433150(void);
static i32 Unk_004332c0(void);
static i32 Unk_004332d0(void);
static i32 Unk_00433570(void);
static i32 Unk_004332e0(void);
static i32 Unk_00433300(void);
static void FUN_00433310(struct Unk433310Obj *obj);
static f32 Unk_00433420(void);
static i32 Unk_00433460(void *, f32 *);
static void FUN_004334d0(i16 *);
static char *Unk_004335a0(char *);
static void Unk_004335d0(void);
static void Unk_004335e0(void);
static i32 Unk_00433850(void);
static void FUN_00433c40(GameObject_s *);
static i32 FUN_004329d0(struct GameObject_s *obj, i32 reverse, i32 playSfx);
static void FUN_00432c60(struct GameObject_s *obj, i32 flag);
struct AnimSfxObj;
static void AnimSfxPlay_00432df0(AnimSfxObj *, void *);
static i32 Unk_004334c0(void);
static void FUN_00433e00(GameObject_s *);
void FUN_0040f1e0(void *);
i32 FUN_0040e790(GameObject_s *);
i32 Unk_0040f840(struct GameObject_s *obj);
static void *FUN_00433f50(struct Unk433f50Obj *obj);
static i32 Unk_00433870(void);
static i32 Unk_00433860(void);
struct nufpar_s;
void FUN_004159b0(nufpar_s *, void *);
void FUN_0048de90(i32, u8 *);
void FUN_0048ee10(u8 *, i32, i32, f32, f32, f32);
static i32 Unk_00433de0(void);
static i32 Unk_00433df0(void);
void FUN_0050bc50(struct Unk0050bc50Obj *p);

extern AREADATA *ADataList;
extern LEVELDATA_s *LDataList;
extern i32
    CompletionPointInfo[7]; // the points behind COMPLETIONPOINTS, by kind
union variptr_u;
extern variptr_u permbuffer_ptr;
extern variptr_u permbuffer_end;

struct EXTRAMODEL_s;
extern EXTRAMODEL_s *g_unk009353ac;
extern i32 g_unk00935e34;
extern i32 Arcade_TextCrawlID;
extern i32 Arcade_TextCrawlParagraphs;
extern f32 HudScoreScale;
extern i32 g_unk0095e628;
extern i32 g_unk0095e62c;
extern u32 g_unk0095e728;
extern i32 g_unk0095ec20;
extern i32 LEGOTHINGSSCENE_TER_SPINBASE;
extern i32 LEGOTHINGSSCENE_TER_SPINARM;
extern i16 GizSpinnerGDeb_Fail[3];
extern i32 g_unk0095f04c;
extern i32 g_unk0095f474;
extern i32 g_unk0095f47c;
extern i32 g_unk0095f480;
extern i32 g_unk0095f484;
extern i32 g_unk0095f488;
extern i32 g_unk0095f48c;
extern i32 g_unk0095f490;
extern i32 g_unk0095f494;
extern i32 g_unk0095f498;
extern i32 g_unk0095f4a0;
extern i32 g_unk0095f4a8;
extern i32 g_unk0095f4ac;
extern i32 g_unk0095f4b0;
extern i32 g_unk0095f4b4;
extern i32 g_unk0095f4b8;
extern i32 g_unk0095f4bc;
extern i32 g_unk0095f4c0;
extern i32 g_unk0095f4c4;
extern i32 g_unk0095f4c8;
extern i32 g_unk0095f4cc;
extern i32 LEGOCONTEXT_WEAPONIN;
extern i32 LEGOCONTEXT_WEAPONOUT;
extern i32 g_unk0095f4d8;
extern i32 g_unk0095f4dc;
extern i32 g_unk0095f4e0;
extern i32 g_unk0095f4e4;
extern i32 g_unk0095f4e8;
extern i32 g_unk0095f4ec;
extern i32 g_unk0095f4f0;
extern i32 g_unk0095f4f4;
extern i32 g_unk0095f4f8;
extern i32 LEGOCONTEXT_SUPERCARRY;
extern i32 g_unk0095f500;
extern i32 g_unk0095f504;
extern i32 g_unk0095f508;
extern i32 g_unk0095f50c;
extern i32 g_unk0095f510;
extern i32 g_unk0095f514;
extern i32 g_unk0095f518;
extern i32 g_unk0095f51c;
extern i32 g_unk0095f520;
extern i32 g_unk0095f524;
extern i32 LEGOCONTEXT_SPECIALMOVE;
extern i32 g_unk0095f530;
extern i32 g_unk0095f534;
extern i32 g_unk0095f538;
extern i32 g_unk0095f53c;
extern i32 g_unk0095f540;
extern i32 g_unk0095f544;
extern i32 g_unk0095f54c;
extern i32 g_unk0095f550;
extern i32 g_unk0095f554;
extern i32 g_unk0095f55c;
extern i32 g_unk0095f560;
extern i32 g_unk0095f564;
extern i32 g_unk0095f568;
extern i32 g_unk0095f56c;
extern i32 g_unk0095f570;
extern i32 g_unk0095f574;
extern i32 g_unk0095f578;
extern i32 g_unk0095f57c;
extern i32 g_unk0095f580;
extern i32 g_unk0095f584;
extern i32 g_unk0095f588;
extern i32 g_unk0095f58c;
extern i32 g_unk0095f590;
extern i32 g_unk0095f594;
extern i32 g_unk0095f598;
extern i32 g_unk0095f59c;
extern i32 g_unk0095f5a0;
extern i32 g_unk0095f5a4;
extern i32 g_unk0095f5a8;
extern i32 g_unk0095f5ac;
extern i32 g_unk0095f5b0;
extern i32 g_unk0095f5b4;
extern i32 g_unk0095f5b8;
extern i32 g_unk0095f5bc;
extern i32 g_unk0095f5c0;
extern i32 g_unk0095f674;
extern i32 g_unk0095f678;
extern i32 g_unk0095fa28;
extern i16 g_unk0095fa2c[];
extern i32 g_unk0095fb00;
extern i32 g_unk0095fb04;
extern i32 g_unk0095fb08;
extern i32 g_unk0095fb0c;
extern i32 g_unk0095fb10;
extern f32 g_unk0095fbe4;
extern struct ADDGAMEMSG_s AddGameMsg_Default;
extern i32 g_unk0095fda4;
extern i32 g_unk0095fe04;
extern i32 g_unk00960228;
extern i32 g_unk00960664;
extern i16 ClimbDefault;
extern i16 ClimbAlt;
extern i16 g_unk009608ac;
extern i16 g_unk009608b0;
extern i16 g_unk009608b4;
extern i16 g_unk009608b8;
extern i16 g_unk009608bc;
extern i16 g_unk009608c0;
extern i16 g_unk009608c4;
extern i16 g_unk009608c8;
extern i16 g_unk009608cc;
extern i16 g_unk009608d4;
extern i16 g_unk009608d8;
extern i16 g_unk009608dc;
extern i16 g_unk009608e0;
extern i16 g_unk009608e4;
extern i16 g_unk009608e8;
extern i16 g_unk009608ec;
extern i16 g_unk009608f0;
extern i16 g_unk009608f4;
extern i16 g_unk009608f8;
extern i16 g_unk009608fc;
extern i16 g_unk00960900;
extern i16 g_unk00960904;
extern i16 g_unk00960908;
extern i16 g_unk0096090c;
extern i16 g_unk00960910;
extern i16 g_unk00960914;
extern i16 g_unk00960918;
extern i16 g_unk0096091c;
extern i16 g_unk00960920;
extern i16 g_unk00960924;
extern i16 g_unk00960928;
extern i16 g_unk0096092c;
extern i16 g_unk00960930;
extern i16 g_unk00960934;
extern i16 g_unk00960938;
extern i16 g_unk0096093c;
extern i16 g_unk00960940;
extern i16 g_unk00960944;
extern i16 g_unk00960948;
extern i16 g_unk0096094c;
extern i16 g_unk00960950;
extern i16 g_unk00960954;
extern i16 g_unk00960958;
extern u16 g_unk0096095c;
extern i16 g_unk00960960;
extern i16 g_unk00960964;
extern i16 g_unk00960968;
extern i16 g_unk0096096c;
extern i16 g_unk00960970;
extern i16 g_unk00960974;
extern i16 g_unk00960978;
extern i16 g_unk0096097c;
extern i16 LEGOACT_SUPERCARRY_IDLE;
extern i16 LEGOACT_SUPERCARRY_WALK;
extern i16 LEGOACT_SUPERCARRY_THROW;
extern i16 LEGOACT_SUPERCARRY_PUTDOWN;
extern i16 LEGOACT_SUPERCARRY_BASH;
extern i16 LEGOACT_SUPERCARRY_JUMP;
extern i16 LEGOACT_SUPERCARRY_LAND;
extern i16 g_unk0096099c;
extern i16 LEGOACT_SUPERCARRY_FALLLAND;
extern i16 ClimbOverride;
extern i16 g_unk009609a8;
extern i16 g_unk009609ac;
extern i16 g_unk009609b0;
extern i16 g_unk009609b4;
extern i16 g_unk009609b8;
extern i16 g_unk009609bc;
extern i16 g_unk009609c0;
extern i16 g_unk009609c4;
extern i16 g_unk009609c8;
extern i16 g_unk009609cc;
extern i16 g_unk009609d0;
extern i16 g_unk009609d4;
extern i16 g_unk009609d8;
extern i16 g_unk009609dc;
extern i16 g_unk009609e0;
extern i16 g_unk009609e4;
extern i16 g_unk009609e8;
extern i16 g_unk009609ec;
extern i16 g_unk009609f4;
extern i16 g_unk009609fc;
extern i16 g_unk00960a04;
extern i16 g_unk00960a40;
extern i16 g_unk00960a44;
extern i16 g_unk00960a48;
extern i16 g_unk00960a4c;
extern i16 g_unk00960a50;
extern i16 g_unk00960a54;
extern i16 g_unk00960a58;
extern i16 g_unk00960a5c;
extern i16 g_unk00960a60;
extern i16 g_unk00960a7c;
extern i16 g_unk00960a80;
extern i16 g_unk00960a84;
extern i16 g_unk00960a88;
extern u16 g_unk00960a8c;
extern u16 g_unk00960a90;
extern i16 g_unk00960a94;
extern i16 g_anim0065cbe0;
extern i16 g_unk00960a9c;
extern i16 g_unk00960aa0;
extern i16 g_unk00960aa4;
extern i16 g_unk00960aa8;
extern i16 g_unk00960ac0;
extern i16 g_unk00960ac4;
extern i16 g_unk00960ac8;
extern i16 g_unk00960acc;
extern i16 g_unk00960ad0;
extern i16 g_unk00960ad4;
extern i16 g_unk00960ad8;
extern i16 g_unk00960adc;
extern i16 DAT_00960ae0;
extern i16 g_unk00960ae4;
extern i16 g_unk00960ae8;
extern i16 g_unk00960aec;
extern i16 g_unk00960af0;
extern i16 g_unk00960af4;
extern i16 DAT_00960af8;
extern i16 g_unk00960afc;
extern i16 g_unk00960b00;
extern i16 g_unk00960b04;
extern i16 g_unk00960b08;
extern i16 g_unk00960b0c;
extern u16 g_unk00960b10;
extern i16 g_unk00960b14;
extern i16 g_unk00960b18;
extern i16 g_unk00960b1c;
extern i32 g_unk00961178;
struct TERRSURFACE_s;
extern TERRSURFACE_s SurfaceTypes[32];
extern ZIPUPSTATE *ZipUp_State;
extern f32 g_unk00961c44;
extern i32 g_unk00961ec8;
extern i32 g_unk00961ecc;
extern i32 g_unk00962084;
extern i32 g_unk00962088;
extern i32 g_unk0096208c;
extern i32 g_unk00962094;
extern i32 g_unk009620a4;
extern i32 g_unk009620b4;
extern i32 g_unk009620b8;
extern i32 g_unk009620bc;
extern i32 g_unk009620c0;
extern i32 g_unk009620cc;
extern i32 g_unk00962190;
extern i32 PlayerStartSplineIndex;
extern i32 g_unk009621a8;
extern i32 g_unk009621ac;
extern i32 g_unk009621b0;
extern i32 g_unk009621b4;
extern i32 g_unk009621bc;
extern i32 g_unk009621c0;
extern i32 g_unk009621c4;
extern i32 g_unk009621c8;
extern i32 g_unk009621cc;
extern i32 g_unk009621d0;
extern i32 g_unk009621d4;
extern i32 g_unk009621d8;
extern i32 g_unk009621dc;
extern i32 g_unk009621e0;
extern i32 g_unk009621e4;
extern i32 g_unk009621e8;
extern i32 g_unk009621ec;
extern i32 g_unk009621f0;
extern i32 g_unk009621f4;
extern i32 g_unk009621f8;
extern i32 g_unk009621fc;
extern i32 g_unk00962200[9];
extern i32 g_unk00962224;
extern i32 g_unk00962228;
extern i32 g_unk0096222c;
extern i32 g_unk00962234;
extern LEVELDATA_s *(*g_unk009628ac)(i32);
extern char g_unk00962c98[26];
extern f32 g_unk00964064;
extern f32 g_unk00964068;
extern f32 g_unk0096406c;
extern i32 g_unk009642d4;
extern i32 g_unk009642d8;
extern i32 g_unk009642dc;
extern f32 g_unk00964308;
extern f32 g_unk00964314;
extern i32 g_unk00964318[];
extern i32 g_unk0096431c;
extern f32 g_unk00964488;
extern f32 g_unk0096448c;
extern f32 PUNCHGAP;
extern f32 g_unk00964608;
extern f32 g_unk00964614;
extern i32 g_unk0096483c;
extern i32 g_unk00964840;
extern f32 g_unk00964964;
extern f32 g_unk00964968;
extern i32 g_unk00965470;
extern i32 g_unk009655f0;
extern i32 g_unk009655f4;
extern i32 g_unk009655f8;
extern i32 g_unk009655fc;
extern i32 g_unk00965600;
extern i32 g_unk00965604;
extern i32 g_unk00965608;
extern i32 g_unk0096560c;
extern i32 g_unk00965610;
extern i32 g_unk00965614;
extern i32 g_unk00965618;
extern i32 g_unk0096561c;
extern i32 g_unk00965620;
extern i32 g_unk00965624;
extern i32 g_unk00965628;
extern i32 g_unk0096562c;
extern i32 g_unk00965630;
extern i32 g_unk00965634;
extern i32 g_unk00965638;
extern i32 g_unk0096563c;
extern i32 g_unk00965640;
extern i32 g_unk00965644;
extern i32 g_unk00965648;
extern i32 g_unk0096564c;
extern i32 g_unk00965650;
extern i32 g_unk00965654[1];
extern i32 g_unk00965658;
extern i32 g_unk0096565c;
extern u16 *g_unk00965a78;
extern i32 g_unk00966724;
extern i32 g_unk00966728;
extern i32 g_unk0096672c;
extern i32 g_unk00966730;
extern i32 (*g_unk00966808)(char *obj, nuvec_s *v);
extern i32 g_unk009c24f8;
extern i32 g_unk009c482c;
extern i16 *g_unk009c4a18[1];
extern i32 (*g_unk009c4ff0)(struct GameObject_s *);
extern i32 g_unk009ca0ac;
extern i32 g_unk009ca0b0;
extern i32 Unk009ca0ec;
extern i32 g_unk009cbeb0;
extern i32 g_unk009cbeb4;
extern i16 tNULL;
extern i16 tUNKNOWN;
extern i16 g_unk009cc6ec;
extern i16 g_unk009cc6f0;
extern i16 g_unk009cc6f4;
extern i16 g_unk009cc708;
extern i16 g_unk009cc710;
extern i16 g_unk009cc71c;
extern i16 g_unk009cc720;
extern i16 g_unk009cc738;
extern i16 g_unk009cc74c;
extern i16 g_unk009cc758;
extern i16 g_unk009cc760;
extern i16 g_unk009cc768;
extern i16 g_unk009cc770;
extern i16 g_unk009cc790;
extern i16 g_unk009cc7b8;
extern i16 g_unk009cc7bc;
extern i16 g_unk009cc7ec;
extern i16 g_unk009cc870;
extern "C" i16 g_unk009cc878;
extern i16 tON;
extern i16 tOFF;
extern i16 g_unk009cc8dc;
extern i16 g_unk009cc904;
extern i16 g_unk009ccaa8;
extern f32 (*g_unk00a9373c)(f32, f32, f32);
extern i32 g_unk00a9375c;
extern char *g_unk00a947fc;
extern char *g_unk00a94800;
extern char *g_unk00a94804;
extern char *g_unk00a94808;
extern char *LEGOASCII_BIGARROW;
extern void *g_unk00a94818;
extern i16 *g_unk00a9481c;
extern i16 *g_unk00a94824;
extern void *g_unk00a94828;
extern i16 *g_unk00a9482c;
extern i16 *g_unk00a94830;
extern i16 *g_unk00a94834;
extern i16 *g_unk00a94838;
extern void *g_unk00a9483c;
extern i16 *g_unk00a94840;
extern i16 *g_unk00a94844;
extern i16 *g_unk00a94848;
extern i16 *g_unk00a9484c;
extern i16 *g_unk00a94850;
extern i16 *g_unk00a94854;
extern i16 *g_unk00a94858;
extern i16 *g_unk00a9485c;
extern i16 *g_unk00a94860;
extern i16 *g_unk00a94868;
extern i16 *g_unk00a9486c;
extern i16 *g_unk00a94870;
extern i16 *g_unk00a94874;
extern i16 *g_unk00a94878;
extern i16 *g_unk00a9487c;
extern char *(*g_unk00a94d88)(void);
extern char *(*g_unk00a94d8c)(void);
extern i32 (*g_unk00a94d90)(i32 a);
extern i32 (*g_unk00a94d9c)(void);
extern i32 (*g_unk00a94da0)(void);
extern void *g_unk00a94da8;
struct Unk5a1750Pl;
extern i32 (*g_unk00a95094)(struct Unk5a1750Pl *);
extern i32 (*g_unk00a96bb4)(void *);
extern i32 g_unk00a96d28;
extern void *g_unk00a96d48;
extern i32 (*g_unk00a96d68)(void);
extern nuvec_s v000;
extern i32 (*MatrixReflection_CanOverrideFn)(void);
extern u32 g_unk00aaf6d4;
extern void *g_unk00aaf6e8;
extern void (*g_unk00aaf8a0)(GameObject_s *object);
extern i32 (*g_unk00aaf8a4)(char *);
extern i32 (*g_unk00aaf8a8)(char *);
extern i32 COMPLETIONPOINTS;
extern i32 GOLDBRICKPOINTS;
extern void *PauseGame_ExtraCodeFn;
extern void *Game_100PercentFn;
extern void *Game_AllGoldBricksFn;
extern i32 (*LastSafePosExtraFn)(GameObject_s *object);
extern i32 g_unk00ab2990;
extern i32 (*g_unk00ab29a4)(char *);
extern void (*Player_ClearContextFn)(GameObject_s *object, i32 mode);
extern void (*SetPlayerControlFn)(GameObject_s *object);
extern i32 (*Player_ToggleSubCharacterFn)(GameObject_s *, i32, i32);
extern void (*Player_ToggledCharacterFn)(GameObject_s *, i32);
extern void *g_unk00abd178;
extern void *g_unk00abd17c;
extern i32 Grass_Available;
extern i32 (*GizBuildit_AutoBuildPosFn)(void *context, nuvec_s *position,
                                        nuvec_s *result, u16 *angle);
extern void *g_unk00abd20c;
struct GIZBUILDIT_s;
extern i32 (*GizBuildIt_CanStartBuildingFn)(struct GIZBUILDIT_s *,
                                            struct GameObject_s *);
extern void *g_unk00abd214;
extern void *GizBuildIt_FinishFn;
extern i16 POWERUP_TEXTID;
extern i32 g_unk00abd2cc;
extern i32 (*g_unk00abd2d8)(GameObject_s *);
extern void *g_unk00abd2dc;
extern void *g_unk00abd2e0;
struct Unk5cfc10Obj;
extern i32 (*g_unk00abd2e4)(struct Unk5cfc10Obj *);
extern i32 (*g_unk00abd2e8)(GameObject_s *, i32);
extern i32 (*g_unk00abd2ec)(GameObject_s *);
extern f32 g_unk00abd2f0;
extern nuhspecial_s *(*g_unk00ac5efc)(void *message);
extern f32 (*g_unk00ac5f44)(void);
extern void *g_unk00ac638c;
extern i32 g_unk00ac63a8;
extern void *g_unk00ac63ac;
struct GameObject_s;
extern i32 (*g_unk00ac63b0)(struct WORLDINFO_s *, struct GameObject_s *);
extern i32 g_unk00ac63b4;
extern f32 g_unk00ac6444;
extern f32 g_unk00ac6448;
extern i32 (*ClimbCheckFn)(char *);
extern f32 g_unk00ac64f8;
extern i32 (*g_unk00ac657c)(char *, i32);
extern i32 (*g_unk00ac8ff4)(struct Unk5f04a0Obj *, i32);
extern void *g_unk00ac8ff8;
extern void (*g_unkac9ffc)(char *, numtx_s *, char *, f32);
extern void *g_unk00ac9000;
extern void *g_unk00ac9004;
extern i32 (*g_unk00ac900c)(void *, void *);
extern i32 (*g_unk00ac9010)(void *, void *);
extern void *g_unk00ac91fc;
extern void *g_unk00ac978c;
extern i32 LEVELCOUNT;
extern i32 dat_00ac9904;
extern Unk60f530Entry *g_unk00ac990c;
struct DoorCallback;
struct DOOR_s;
extern void (*g_unk00aca084)(struct WORLDINFO_s *, struct DOOR_s *);
extern i32 (*g_unk00aca6c4)(void);
extern i16 **g_unk00aca6d0;
extern i16 **g_unk00aca6d4;
extern i32 g_unk00aca7e0;
extern int (*g_cutAccept_acb808)(struct cut_player_clip_config_s *);
extern void *g_unk00acc770;
extern i32 g_unk00acc810;
extern u32 g_unk00acc814;
extern i32 (*g_unk00acc9ac)(void);
extern void *g_unk00acc9b0;
extern void *g_unk00acc9b4;
struct Pk6352a0Obj;
extern i32 (*g_unk00acc9c0)(struct Pk6352a0Obj *, f32 *);
extern i32 g_unk00acc9cc;
extern void (*g_unk00acd074)(GameObject_s *obj);
extern i32 (*Fighting_WeaponInActionFn)(GameObject_s *);
extern i32 (*Fighting_WeaponOutActionFn)(GameObject_s *);
extern i32 (*g_unk00acd090)(char *);
extern i32 g_unk00acd094;
extern i32 g_unk00acd098;
extern void *g_unk00acd0a4;
extern i32 g_unk00acd0ac;
extern i32 g_unk00acd0b0;
struct Unk63e980Obj;
extern i32 (*g_unk00acfbc0)(struct Unk63e980Obj *);
extern i32 g_unk00acfbf8;
extern void *g_unk00acfc00;
extern f32 g_unk00acfc04;
extern f32 g_unk00acfc08;
extern i32 (*CanSuperCarryFn)(GameObject_s *object);
extern i32 g_unk00ad00ac;
extern i32 g_unk00ad00b0;
extern i32 g_unk00ad00b4;
extern i16 *g_unk00ad017c;
extern void *(*g_unk00ad0d58)(void *, void *);
extern i32 (*g_unk00ad0dc0)(char *obj);
extern i16 (*g_unk00ad0dc4)(void *);
extern void *g_unk00ad29dc;
extern i32 g_unk009c9904;
typedef struct nufpar_s NUFPAR;
extern nufpcomjmp_s g_unk0093eaa8[56];
extern char g_unk009c99a0[];
extern HUBAREAINFO g_unk0093da80[];
extern HUBEPISODEINFO g_unk0093e2c0[];
extern SHARDSYS_s g_unk009365c0;
extern TRANSFORM_TYPE_s g_unk009440e4[3];
extern i8 g_unk009cd590;
extern i8 g_unk009cd591;
extern i8 g_unk009cd592;
extern i8 g_unk009cd593;
extern TORPEDO_TYPE_s g_unk00943fd4[5];

// from saga-pc legogame/game.cpp
void InitGameAfterConfig(void) {
  i32 area_index;
  i32 i;
  // points per kind of award, see batman/unk_00431950.cpp
  g_unk00aaf8d0 = 1;
  g_unk00aaf8d8 = 3;
  g_unk00aaf8dc = 1;
  g_unk00aaf8e0 = 6;
  g_unk00aaf8e8 = 2;
  g_unk00aaf8ec = 2;
  g_unk00aaf8f0 = 1;
  g_unk00aaf8f4 = 2;
  g_unk00aaf8f8 = 1;
  g_unk00aaf8fc = 1;
  g_unk00aaf900 = 1;
  Unk_004e59a0(g_unk00936928);
  for (i = 0; i < EPISODECOUNT; i++) {
    COMPLETIONPOINTS += g_unk00aaf8d4;
    CompletionPointInfo[0] += g_unk00aaf8d4;
    if (EpisodeGoldBrickForSuperStory != 0) {
      GOLDBRICKPOINTS++;
    }
  }

  AREADATA *area = ADataList;
  for (i = 0; i < AREACOUNT; i++, area++) {
    area->episode_index = (i8)FindEpisodeOfLevel(i, &area_index);
    area->area_index = (u8)area_index;
    if ((area->flags & 0x62) != 0 || (area->flags & 0x2000) != 0) {
      continue;
    }
    if ((area->flags & 0x100) != 0) {
      COMPLETIONPOINTS += g_unk00aaf8d8;
      CompletionPointInfo[1] += g_unk00aaf8d8;
      if (EpisodeGoldBrickForSuperBonus != 0) {
        GOLDBRICKPOINTS++;
      }
    } else if ((area->flags & 4) != 0) {
      COMPLETIONPOINTS += g_unk00aaf8dc;
      CompletionPointInfo[1] += g_unk00aaf8dc;
      if (g_unk00aaf928 != 0) {
        GOLDBRICKPOINTS++;
      }
    } else {
      COMPLETIONPOINTS += g_unk00aaf8e0;
      CompletionPointInfo[1] += g_unk00aaf8e0;
      if (g_unk00aaf910 != 0 && (area->flags & 0x800) == 0) {
        GOLDBRICKPOINTS++;
      }
      if ((ADataList[i].flags & 0x10) != 0) {
        COMPLETIONPOINTS += g_unk00aaf8e8;
        CompletionPointInfo[1] += g_unk00aaf8e8;
        if (g_unk00aaf914 != 0) {
          GOLDBRICKPOINTS++;
        }
        COMPLETIONPOINTS += g_unk00aaf8ec;
        CompletionPointInfo[1] += g_unk00aaf8ec;
        if (g_unk00aaf918 != 0) {
          GOLDBRICKPOINTS++;
        }
        if (g_unk00aaf90c != 0) {
          COMPLETIONPOINTS += g_unk00aaf8ec;
          CompletionPointInfo[1] += g_unk00aaf8ec;
          if (g_unk00aaf918 != 0) {
            GOLDBRICKPOINTS++;
          }
        }
        COMPLETIONPOINTS += g_unk00aaf8f0 + g_unk00aaf8e4;
        CompletionPointInfo[1] += g_unk00aaf8f0 + g_unk00aaf8e4;
        if (g_unk00aaf924 != 0) {
          GOLDBRICKPOINTS++;
        }
      }
    }
  }

  LEVELDATA *level = LDataList;
  for (i = 0; i < LEVELCOUNT; i++, level++) {
    if (level->name_id == -1) {
      level->name_id = tUNKNOWN;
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
      level->episode_index = ADataList[level->area_index].episode_index;
      if ((ADataList[level->area_index].flags & 1) != 0) {
        level->reflect_range = 50;
        level->raycaststep = 20;
      }
    }
    if (level->area_index != -1 && level->episode_index != -1 &&
        (ADataList[level->area_index].flags & 0x106) == 0 &&
        (level->flags & 0x4e0) == 0) {
      level->flags |= 0x2000;
    }
  }

  // Batman's settings for the shared game code: callbacks, and the ids of its
  // actions, contexts, objects and texts. VC8 moves the stores of a constant it
  // keeps in a register, so the order here is only nearly the original's.
  Unk_SetPair_0060d0c0((i32)g_unk0093eaa8, (i32)g_unk009c99a0);
  FUN_005fc3d0(&permbuffer_ptr, permbuffer_end);
  Unk_InitItemTable(g_unk00936608, 10);
  g_unk00936608[2].model_id = id_GLIDEPACK;
  g_unk00965470 = 2;
  Collection_Configure("chars\\collection.txt", &permbuffer_ptr,
                       &permbuffer_end);
  COMPLETIONPOINTS += g_unk00acfbf8 * g_unk00aaf8d0;
  CompletionPointInfo[2] += g_unk00acfbf8 * g_unk00aaf8d0;
  g_unk00aca6d0 = g_unk00936bbc;
  g_unk00aca6d4 = g_unk009c4a18;
  g_unk00a96d28 = 1;
  g_unk00964840 = 1;
  g_unk0096483c = 1;
  (*(void **)&g_unk00a95094) = (void *)Unk_00434040;
  g_unk00a9375c = 1;
  SurfaceMaskOn(&g_unk009613b4);
  FUN_005f8af0((i32 *)&g_unk00ac91f0);
  FUN_005f8af0((i32 *)&g_unk00ac91f4);
  FUN_005f8af0((i32 *)&g_unk00ac91f8);
  g_unk00acfc04 = 0.0076f;
  g_unk00acfc08 = 0.0305f;
  (*(void **)&g_unk00a94d90) = (void *)Unk_00432e50;
  g_unk00ac64f8 = 0.3895f;
  (*(void **)&g_unk009c4ff0) = (void *)Unk_005d7730;
  g_unk00960228 = 2;
  PUNCHGAP = 0.3f;
  g_unk0095fda4 = 0x1a4;
  g_unk00961178 = 0;
  g_unk00964608 = 0.5f;
  (*(void **)&g_unk00acfbc0) = (void *)FUN_004b8610;
  AddGameMsg_Default.delay_fn =
      (void (*)(GAMEMESSAGE_s *))FUN_00432860; // delay_fn
  g_unk00abd178 = (void *)CreditsGetUnk004ab9e0;
  g_unk00abd17c = (void *)FUN_004aba20;
  SurfaceTypes[12].sfx = 0xe;
  g_unk00abd2cc = 1;
  (*(void **)&g_unk00a9373c) = (void *)SeekValF;
  (*(void **)&g_unk00ad0dc0) = (void *)Unk_004340d0;
  ClimbDefault = 1;
  ClimbAlt = 0;
  g_unk009608b0 = 6;
  g_unk009608b4 = 7;
  g_unk009608b8 = 9;
  g_unk009608bc = 0xe;
  g_unk009608c0 = 0xa;
  g_unk009608c4 = 0x15;
  g_unk009608c8 = 0x12;
  g_unk009608cc = 0x13;
  g_unk009608d0 = 5;
  g_unk009608d4 = 0x59;
  g_unk009608d8 = 0xb4;
  g_unk009608dc = 0x41;
  g_unk009608e0 = 0x94;
  g_unk009608e4 = 0x51;
  g_unk009608e8 = 0x5b;
  g_unk009608ec = 0x5a;
  g_unk009608f0 = 0x5c;
  g_unk009608f4 = 0xdb;
  g_unk009608f8 = 0x120;
  g_unk009608fc = 0x9d;
  g_unk00960900 = 0x9e;
  g_unk00960904 = 0x9f;
  g_unk00960908 = 0x91;
  g_unk0096090c = 0x92;
  g_unk00960910 = 0x87;
  g_unk00960914 = 0xce;
  g_unk00960918 = 0xcf;
  g_unk0096091c = 0xd0;
  g_unk00960920 = 0xd1;
  g_unk00960924 = 0x8a;
  g_unk00960928 = 0x8b;
  g_unk0096092c = 0x8c;
  g_unk00960930 = 0x52;
  g_unk00960934 = 0xae;
  g_unk00960938 = 0xaf;
  g_unk0096093c = 0xb0;
  g_unk00960940 = 0xb1;
  g_unk00960944 = 0x5f;
  g_unk00960948 = 0xe1;
  g_unk00960ac4 = 0x112;
  g_unk0096094c = 0xc;
  g_unk00960950 = 0xd;
  g_unk00960954 = 0x77;
  g_unk00960958 = 0xa1;
  g_unk0096095c = 0xbb;
  g_unk00960960 = 0xbc;
  g_unk00960964 = 0xbd;
  g_unk00960968 = 0xbe;
  g_unk0096096c = 0x128;
  g_unk00960970 = 0x152;
  g_unk00960974 = 0x160;
  g_unk00960978 = 0x93;
  g_unk0096097c = 0xa3;
  LEGOACT_SUPERCARRY_IDLE = 0xa4;
  LEGOACT_SUPERCARRY_WALK = 0xa5;
  LEGOACT_SUPERCARRY_THROW = 0xa6;
  LEGOACT_SUPERCARRY_PUTDOWN = 0xd6;
  LEGOACT_SUPERCARRY_BASH = 0xd7;
  LEGOACT_SUPERCARRY_JUMP = 0xd8;
  LEGOACT_SUPERCARRY_LAND = 0xd9;
  g_unk0096099c = 0x11f;
  LEGOACT_SUPERCARRY_FALLLAND = 0xda;
  g_unk00960b0c = 0x151;
  ClimbOverride = 0xc6;
  g_unk009609a8 = 0x179;
  g_unk009609ac = 0x181;
  g_unk009609b0 = 0x189;
  g_unk009609b4 = 0x1f;
  g_unk009609b8 = 0x20;
  g_unk009609bc = 0x21;
  g_unk009609c0 = 0x22;
  g_unk009609c4 = 0xb5;
  g_unk009609c8 = 0xb6;
  g_unk009609cc = 0xb7;
  g_unk009609d0 = 0x57;
  g_unk009609d4 = 0x78;
  g_unk009609d8 = 0x79;
  g_unk009609dc = 0x7a;
  g_unk009609e0 = 0x7b;
  g_unk009609e4 = 0x2a;
  g_unk009609e8 = 0x11c;
  g_unk009609ec = 0xdc;
  g_unk00960a40 = 0x10a;
  g_unk00960a44 = 0x5d;
  g_unk00960a48 = 0x1e;
  g_unk00960a4c = 0x68;
  g_unk00960a50 = 0x67;
  g_unk00960a54 = 1;
  g_unk00960a58 = 0xf;
  g_unk00960a5c = 0x66;
  g_unk00960a60 = 0x121;
  g_unk00960a7c = 0x8f;
  g_unk00960a80 = 0x88;
  g_unk00960a84 = 0x89;
  g_unk00960a88 = 6;
  g_unk00960a8c = 0x8d;
  g_unk00960a90 = 0x66;
  g_unk00960a94 = 0x8e;
  g_anim0065cbe0 = 0xdf;
  g_unk00960a9c = 0x119;
  g_unk00960aa0 = 0x122;
  g_unk00960aa4 = 0x10;
  g_unk00960aa8 = 0x11;
  g_unk00960ac0 = 0x11b;
  g_unk00960ac8 = 0x11d;
  g_unk00960acc = 0x11e;
  g_unk00960ad0 = 0x85;
  g_unk00960ad4 = 0x6a;
  g_unk00960ad8 = 0x10d;
  g_unk009608ac = 3;
  g_unk00960adc = 3;
  DAT_00960ae0 = 0xad;
  g_unk00960ae4 = 0x113;
  g_unk00960ae8 = 0x114;
  g_unk00960aec = 0x166;
  g_unk00960af0 = 0x167;
  g_unk00960af4 = 0x168;
  DAT_00960af8 = 0x169;
  g_unk00960afc = 0x16a;
  g_unk00960b00 = 0x16b;
  g_unk00960b04 = 1;
  g_unk00960b08 = 0xf;
  g_unk00960b10 = 0x9c;
  g_unk00960b14 = 0x153;
  g_unk00960b18 = 0x15c;
  g_unk00960b1c = 0x162;
  g_unk009609f4 = 0x19e;
  g_unk009609fc = 0x19f;
  g_unk00960a04 = 0x1a0;
  g_unk0095f474 = 0x11;
  g_unk0095f478 = 0x4f;
  g_unk0095f47c = 0xc;
  g_unk0095f480 = 0x18;
  g_unk0095f484 = 0x23;
  g_unk0095f488 = 0x2b;
  g_unk0095f48c = 0x5b;
  g_unk0095f490 = 0x55;
  g_unk0095f494 = 0x43;
  g_unk0095f538 = 0x65;
  g_unk0095f498 = 0x4e;
  g_unk0095f49c = 0;
  g_unk0095f4a0 = 0x1f;
  g_unk0095f4a4 = 0x45;
  g_unk0095f4a8 = 5;
  g_unk0095f4ac = 0x26;
  g_unk0095f4b0 = 0x27;
  g_unk0095f4b4 = 0x28;
  g_unk0095f4b8 = 0x78;
  g_unk0095f4bc = 0x59;
  g_unk0095f4c0 = 0x3b;
  g_unk0095f4c4 = 0x3c;
  g_unk0095f4c8 = 0x2d;
  g_unk0095f4cc = 0x64;
  LEGOCONTEXT_WEAPONIN = 6;
  LEGOCONTEXT_WEAPONOUT = 7;
  g_unk0095f4d8 = 0x20;
  g_unk0095f4dc = 0x57;
  g_unk0095f4e0 = 0x46;
  g_unk0095f4e4 = 0x6b;
  g_unk0095f4e8 = 0x6c;
  g_unk0095f4ec = 0x44;
  g_unk0095f4f0 = 0x6e;
  g_unk0095f4f4 = 0x6f;
  g_unk0095f4f8 = 0x33;
  LEGOCONTEXT_SUPERCARRY = 0x58;
  g_unk0095f500 = 0;
  g_unk0095f504 = 1;
  g_unk0095f508 = 2;
  g_unk0095f50c = 3;
  g_unk0095f510 = 4;
  g_unk0095f514 = 0xd;
  g_unk0095f518 = 0xe;
  g_unk0095f51c = 0x19;
  g_unk0095f520 = 0x29;
  g_unk0095f524 = 0x39;
  LEGOCONTEXT_SPECIALMOVE = 0x74;
  g_unk0095f52c = 0x30;
  g_unk0095f530 = 0x3e;
  g_unk0095f534 = 0x62;
  g_unk0095f53c = 0x63;
  g_unk0095f540 = 0x4a;
  g_unk0095f544 = 0xf;
  g_unk0095f54c = 0x2f;
  g_unk0095f550 = 0x66;
  g_unk0095f554 = 0x67;
  LEGOCONTEXT_TECHNO = 0x51;
  g_unk0095f55c = 0x47;
  g_unk0095f560 = 0x35;
  g_unk0095f568 = 0x48;
  g_unk0095f56c = 0x49;
  g_unk0095f570 = 0x7a;
  g_unk0095f564 = 0x69;
  g_unk0095f574 = 0x4b;
  g_unk0095f578 = 0x1e;
  g_unk0095f57c = 0x31;
  g_unk0095f580 = 0x32;
  g_unk0095f584 = 0x6d;
  g_unk0095f588 = 0x70;
  g_unk0095f58c = 0x17;
  g_unk0095f590 = 0x3d;
  g_unk0095f594 = 0x72;
  g_unk0095f598 = 0x5a;
  g_unk0095f59c = 0x5c;
  g_unk0095f5a0 = 0x61;
  g_unk0095f5a4 = 0x75;
  g_unk0095f5a8 = 0x36;
  g_unk0095f5ac = 0x2a;
  g_unk0095f5b0 = 0x76;
  g_unk0095f5b4 = 0x52;
  g_unk0095f5b8 = 0x77;
  g_unk0095f5bc = 0x6a;
  g_unk0095f5c0 = 0x73;
  g_unk009642d4 = 2;
  g_unk009642d8 = 3;
  g_unk009642dc = 5;
  g_unk00962084 = 0;
  g_unk00962088 = 1;
  g_unk0096208c = 2;
  g_unk009620cc = 0xd;
  g_unk00962094 = 0x14;
  g_unk009620a4 = 0xb;
  g_unk009620b4 = 0x12;
  g_unk009620b8 = 0x11;
  g_unk009620bc = 0x10;
  g_unk009620c0 = 0xa;
  g_unk0095e628 = 4;
  g_unk0095e62c = 2;
  g_unk009621a8 = 0x86;
  g_unk009621ac = 0x84;
  g_unk009621b0 = 0x85;
  g_unk009621b4 = 0x81;
  g_unk009621b8 = 0x82;
  g_unk009621bc = 0xb1;
  g_unk009621c0 = 0xad;
  g_unk009621c4 = 0xae;
  g_unk009621c8 = 0xaf;
  g_unk009621cc = 0xb0;
  g_unk009621d0 = 0x92;
  g_unk009621d4 = 0x9a;
  g_unk009621d8 = 0xa2;
  g_unk009621dc = 0xbc;
  g_unk00aaf6d4 = 4;
  g_unk00962190 = 5;
  PlayerStartSplineIndex = 0;
  g_unk00a947fc = g_unk00935e6c[0];
  g_unk00a94800 = g_unk00935e6c[1];
  g_unk00a94804 = g_unk00935e6c[2];
  g_unk00a94808 = g_unk00935e6c[3];
  LEGOASCII_BIGARROW = g_unk00935e6c[4];
  g_unk009655f0 = 6;
  g_unk009655f4 = 7;
  g_unk009655f8 = 8;
  g_unk0096561c = 0x33;
  g_unk009655fc = 0x29;
  g_unk00965600 = 0x2a;
  g_unk00965604 = 0x2b;
  g_unk00965608 = 0x2c;
  g_unk0096560c = 0x2d;
  g_unk00965610 = 0x2e;
  g_unk00965614 = 0x2f;
  g_unk00965618 = 0x16;
  g_unk00965620 = 0x36;
  g_unk00965624 = 0x63;
  g_unk00965630 = 0x55;
  g_unk00965634 = 0x56;
  g_unk00965638 = 0x64;
  g_unk0096563c = 0x57;
  g_unk00965640 = 0x58;
  g_unk00965644 = 0x24;
  g_unk00965650 = 0x62;
  g_unk00965648 = 0x67;
  g_unk0096564c = 0x68;
  g_unk00965654[0] = 0x69;
  g_unk00965658 = 0x6a;
  g_unk0096565c = 0x6b;
  g_unk00965628 = 0x65;
  g_unk0096562c = 0x66;
  g_unk0095fa2c[0] = 0x29;
  g_unk0095fa2c[1] = 0x2a;
  g_unk0095fa2c[2] = 0x2b;
  g_unk0095fa2c[3] = 0x2c;
  g_unk0095fa2c[4] = 0x2d;
  g_unk0095fa2c[5] = 0x2e;
  g_unk0095fa2c[6] = 0x2f;
  GizSpinnerGDeb_Fail[0] = 0x33;
  GizSpinnerGDeb_Fail[1] = 0;
  GizSpinnerGDeb_Fail[2] = 0x34;
  (*(void **)&g_unk00a96bb4) = (void *)FUN_00434000;
  (*(void **)&g_unk00aca084) = (void *)Unk_004321c0;
  g_unk00ac63ac = (void *)GizmoBlowup_TransformDraw_Game;
  g_unk00ac638c = (void *)GameBlowUpBlownUpFn_Batman;
  g_unk009c482c = 1;
  (*(void **)&g_cutAccept_acb808) = (void *)Unk_004332f0;
  if (g_unk00935e34 != 0) {
    g_unk00aaf6e8 = (void *)Unk_004321d0;
  }
  g_unk00961c44 = 3.0f;
  g_unk00acc810 = 1;
  (*(void **)&ClimbCheckFn) = (void *)Unk_00432200;
  g_unk00964964 = -0.45f;
  (*(void **)&g_unk00ad0d58) = (void *)Unk_00432230;
  g_unk00964968 = -0.45f;
  (*(void **)&CanSuperCarryFn) = (void *)Unk_00432280;
  g_unk00ac978c = (void *)FUN_00432290;
  (*(void **)&g_unk00abd2ec) = (void *)Unk_004322d0;
  (*(void **)&g_unk00ac657c) = (void *)FUN_00432310;
  (*(void **)&g_unk00acd090) = (void *)FUN_00432330;
  (*(void **)&Player_ClearContextFn) = (void *)GameObject_Release_00432420;
  (*(void **)&SetPlayerControlFn) = (void *)FUN_00432780;
  g_unk00961ec8 = 0;
  g_unk00961ecc = 1;
  g_unk00ac9004 = (void *)FUN_004e2810;
  (*(void **)&g_unk00ac8ff4) = (void *)FUN_004e29d0;
  g_unk00ac8ff8 = (void *)PartCollide_3D;
  (*(void **)&g_unkac9ffc) = (void *)FUN_004e2b10;
  g_unk00ac9000 = (void *)FUN_004e3060;
  (*(void **)&g_unk00ac900c) = (void *)Unk_ReturnZero_004e3370;
  (*(void **)&g_unk00ac9010) = (void *)Unk_004e3380;
  (*(void **)&g_unk00966808) = (void *)Unk_00433880;
  LEGOTHINGSSCENE_TER_SPINBASE = 0;
  LEGOTHINGSSCENE_TER_SPINARM = 1;
  g_unk0095f04c = 9;
  (*(void **)&GizBuildit_AutoBuildPosFn) = (void *)GizBuildit_AutoBuildPos_Game;
  g_unk00abd20c = (void *)Attracto_SetBuildItStepTime;
  g_unk00abd214 = (void *)Unk_00432810;
  (*(void **)&Fighting_WeaponInActionFn) = (void *)Unk_00432840;
  (*(void **)&Fighting_WeaponOutActionFn) = (void *)Unk_00432850;
  g_unk009621e0 = 0xb6;
  g_unk009621e4 = 0xb6;
  g_unk009621e8 = 0xb7;
  g_unk009621ec = 0x2c;
  g_unk009621f4 = 0xd;
  g_unk009621f8 = 0xe;
  g_unk009621fc = 0xf;
  g_unk00962200[0] = 0x10;
  g_unk00962200[1] = 0x11;
  g_unk00962200[2] = 0x12;
  g_unk00962200[3] = 0x13;
  g_unk00962200[4] = 0x14;
  g_unk00962200[5] = 0x15;
  g_unk00962200[6] = 0x16;
  g_unk00962200[7] = 0x17;
  g_unk00962200[8] = 0x18;
  g_unk00962224 = 0x19;
  g_unk00962228 = 0x1a;
  g_unk0096222c = 0x1b;
  g_unk00962234 = 0x55;
  (*(void **)&g_unk00abd2e8) = (void *)Unk_GetDefaultSfx;
  (*(void **)&g_unk00ab29a4) = (void *)Unk_004323f0;
  Grass_Available = 1;
  PauseGame_ExtraCodeFn = (void *)FUN_00432ea0;
  (*(void **)&g_unk00aca6c4) = (void *)Hub_PanelBusy;
  (*(void **)&GizBuildIt_CanStartBuildingFn) = (void *)FUN_00432f70;
  GizBuildIt_FinishFn = (void *)FUN_004374e0;
  g_unk00acc770 = (void *)Unk_00433110;
  g_unk00a96d48 = (void *)FUN_00432ff0;
  Game_100PercentFn = (void *)FUN_004375c0;
  Game_AllGoldBricksFn = (void *)Unk_00433120;
  (*(void **)&LastSafePosExtraFn) = (void *)Unk_00433130;
  (*(void **)&g_unk00a94da0) = (void *)FUN_00433150;
  (*(void **)&g_unk00a96d68) = (void *)Unk_004332c0;
  (*(void **)&g_unk00abd2e4) = (void *)Unk_004332d0;
  (*(void **)&g_unk00ac63b0) = (void *)Unk_00433570;
  g_unk00acc9cc = 0xf4240;
  MatrixReflection_CanOverrideFn = Unk_004332e0;
  (*(void **)&g_unk00abd2d8) = (void *)Unk_00433300;
  g_unk00ac91fc = (void *)FUN_00433310;
  (*(void **)&g_unk00ac5f44) = (void *)Unk_00433420;
  Arcade_TextCrawlID = 0x1f1;
  Arcade_TextCrawlParagraphs = 2;
  (*(void **)&g_unk00acc9c0) = (void *)Unk_00433460;
  g_unk009621f0 = 0x96;
  g_unk00acfc00 = (void *)FUN_004334d0;
  (*(void **)&g_unk00ac5efc) = (void *)Unk_004335a0;
  g_unk00abd2dc = (void *)Unk_004335d0;
  g_unk00abd2e0 = (void *)Unk_004335e0;
  g_unk00ad017c = &g_unk009cc7ec;
  ZipUp_State = &g_unk009365cc;
  (*(void **)&g_unk00ad0dc4) = (void *)Unk_00433850;
  g_unk00a94da8 = (void *)FUN_00433c40;
  LoadGameAudioSfx("audio\\sfx.txt", (i32)Unk_00433de0, (i32)Unk_00433df0);
  (*(void **)&Player_ToggleSubCharacterFn) = (void *)FUN_004329d0;
  (*(void **)&Player_ToggledCharacterFn) = (void *)FUN_00432c60;
  g_unk0095f674 = 8;
  g_unk0095f678 = 0xc;
  g_unk00ab2990 = 1;
  g_unk00acd0a4 = (void *)AnimSfxPlay_00432df0;
  g_unk00acd098 = 1;
  g_unk00acd0ac = 1;
  g_unk00acd0b0 = 1;
  g_unk00ac990c = g_unk00936d84;
  g_unk00ac9908 = 1;
  FUN_005a6490(&g_unk009363cc);
  HubAreaInfo_Set(g_unk0093da80);
  HubEpisodeInfo_Set(g_unk0093e2c0);
  g_unk009ca0b0 = 1;
  g_unk009ca0ac = 1;
  g_unk00ad00ac = 1;
  g_unk00ad00b0 = 0;
  g_unk00ad00b4 = 0;
  ShardSys_Init(&g_unk009365c0);
  g_unk00ac6444 = 2.0f;
  g_unk00ac6448 = 2.0f;
  g_unk00964064 = 0.75f;
  g_unk00964068 = 1.5f;
  g_unk0096406c = 1.75f;
  g_unk00abd2f0 = 0.1f;
  g_unk00965a78 = g_unk00936604;
  g_unk0095fbe4 = 0.5f;
  g_unk00acc814 = g_unk0095e728;
  POWERUP_TEXTID = g_unk009ccaa8;
  g_unk00ac63b4 = 1;
  HudScoreScale = (f32)(HudScoreScale * 1.1999999284744263);
  g_unk00964308 = (f32)(g_unk00964308 * 1.1999999284744263);
  g_unk00964314 = 0.0f;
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

  g_unk00964488 = 1.75f;
  g_unk0096448c = 0.25f;
  (*(void **)&g_unk00acd078) = (void *)Unk_004334c0;
  (*(void **)&g_unk00acd074) = (void *)FUN_00433e00;
  (*(void **)&g_unk00aaf8a0) = (void *)FUN_0040f1e0;
  (*(void **)&g_unk00aaf8a4) = (void *)FUN_0040e790;
  (*(void **)&g_unk00aaf8a8) = (void *)Unk_0040f840;
  dat_00ac9904 = 1;
  RegisterTransformTypes(g_unk009440e4, 2);
  RegisterTorpedoTypes(g_unk00943fd4, 4);
  g_unk00a9485c = &g_unk009cc6ec;
  g_unk00a94860 = &g_unk009cc6f0;
  if (g_unk009cc6f8 != 0 && g_unk009cc6f8 != tUNKNOWN) {
    (*(char **)&g_unk00aca7f0) = TTab[g_unk009cc6f8];
  }
  g_unk00964614 = 2.0f;
  g_unk00aca7e0 = 1;
  g_unk00acd094 = 1;
  g_unk0095fe04 = 0x1a9;
  g_unk009cbeb0 = 1;
  g_unk009cbeb4 = 1;
  g_unk0095fa28 = 7;
  NuStrCpy(g_unk00962c98, "stuff\\icons\\batman_icons_all.gsc");
  g_unk0095ec20 = 2;
  (*(void **)&g_unk00a94d9c) = (void *)NearbyPlayerCheck_00432eb0;
  Unk009ca0ec = 1;
  (*(void **)&g_unk009628ac) = (void *)FUN_00433f50;
  (*(void **)&g_unk00a94d88) = (void *)Unk_00433870;
  (*(void **)&g_unk00a94d8c) = (void *)Unk_00433860;
  (*(void **)&g_unk009353ac) = g_unk00935eb0;
  g_unk009c24f8 = 1;
  g_unk00ac63a8 = 1;
  g_unk00ad29dc = (void *)FUN_004159b0;
  for (i = 0; i < CheatSystem->cheats_count; i++) {
    if ((CheatSystem->cheats[i].cheat->flags & 0x1000000) == 0) {
      COMPLETIONPOINTS += g_unk00aaf8f8;
      CompletionPointInfo[4] += g_unk00aaf8f8;
    }
  }
  for (i = 0; i < g_unk00aaf908; i++) {
    COMPLETIONPOINTS += g_unk00aaf900;
    CompletionPointInfo[6] += g_unk00aaf900;
    GOLDBRICKPOINTS++;
  }
  g_unk00a94818 = &tNULL;
  g_unk00a9481c = &tUNKNOWN;
  g_unk00a94824 = &g_unk009cc71c;
  g_unk00a94828 = &g_unk009cc878;
  g_unk00a9482c = &g_unk009cc7b8;
  g_unk00a94830 = &g_unk009cc768;
  g_unk00a94834 = &g_unk009cc8dc;
  g_unk00a94838 = &g_unk009cc74c;
  g_unk00a9483c = &g_unk009cc710;
  g_unk00a94840 = &g_unk009cc904;
  g_unk00a94844 = &g_unk009cc6f4;
  g_unk00a94848 = &g_unk009cc738;
  g_unk00a9484c = &g_unk009cc7bc;
  g_unk00a94850 = &g_unk009cc758;
  g_unk00a94854 = &g_unk009cc870;
  g_unk00a94858 = &g_unk009cc760;
  g_unk00a9486c = &g_unk009cc770;
  g_unk00a94870 = &g_unk009cc720;
  g_unk00a94874 = &tON;
  g_unk00a94878 = &tOFF;
  g_unk00a9487c = &g_unk009cc790;
  g_unk00a94868 = &g_unk009cc708;
  g_unk00966724 = 0x85;
  g_unk00966728 = 0x84;
  g_unk0096672c = 0xb5;
  g_unk00966730 = 0xad;
  g_unk0095fb00 = 0x39;
  g_unk0095fb04 = 0x3b;
  g_unk0095fb08 = 0x33;
  g_unk0095fb0c = 0x34;
  g_unk0095fb10 = 0x46;
  g_unk00960664 = 2;
  g_unk00964318[0] = 0x9a;
  g_unk0096431c = 0x9a;
  (*(void **)&g_unk00acc9ac) = (void *)GetRandomCoinType;
  g_unk00acc9b0 = (void *)FUN_0048de90;
  g_unk00acc9b4 = (void *)FUN_0048ee10;
}
