// batman/unk_00431950.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "unk_00431950.h"
#include "../gameapi/cheats_unk.h"
#include "../gameapi/cutscene/cutscene_types.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/fadesys_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/gamemsg_unk.h"
#include "../gameapi/lighting_unk.h"
#include "../gameapi/statuspacket_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "adaptivedifficulty_unk.h"
#include "batman_types.h"
#include "tempoptions_unk.h"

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
// GLOBAL: LEGOBATMAN 0x00936f04
CutDrawSystem g_unk00936f04 = {&g_unk00936f10[CHEAT_DISGUISES], 0xffffffff,
                               0xce};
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
// GLOBAL: LEGOBATMAN 0x00937dc0
u32 g_937dc0 = 204;
// GLOBAL: LEGOBATMAN 0x00937dc4
u32 g_937dc4 = 205;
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

struct CHEAT_s;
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
// GLOBAL: LEGOBATMAN 0x00936f10
extern CHEAT_s g_unk00936f10[71];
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
// GLOBAL: LEGOBATMAN 0x0093ab10
extern char *g_unk0093ab10[];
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
// GLOBAL: LEGOBATMAN 0x009ca7a4
extern LEVELDATA_s *BatcaveLevels[6];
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
extern i16 id_PENGUIN;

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

struct Unk433910Data {
  char pad0[0x228];
  i8 set_bit;   // 0x228
  i8 clear_bit; // 0x229
};
struct Unk433910Obj {
  char pad0[0x24];
  Unk433910Data *data;
};

// FUNCTION: LEGOBATMAN 0x00433910
u32 Unk_00433910(void *context, Unk433910Obj *obj, u32 flags) {
  Unk433910Data *data = obj->data;
  i32 bit = data->set_bit;
  u32 set = bit != -1 ? 1 << bit : 0;
  bit = data->clear_bit;
  return (flags & ~(bit != -1 ? 1 << bit : 0)) | set;
}

struct Unk433b50Obj {
  char pad0[0x16c];
  u16 flags;
  char pad16e[0x180 - 0x16e];
  NUVEC position;
  char pad18c[0x1bc - 0x18c];
  f32 f1bc;
};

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
// GLOBAL: LEGOBATMAN 0x009363b4
extern i16 id_WEIRDO1;
// GLOBAL: LEGOBATMAN 0x009363b8
extern i16 id_WEIRDO2;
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
struct Unk004e59a0Ent;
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
extern RIPPLE_SET *g_unk009c5b24;
extern f32 chattersfxwait;
// GLOBAL: LEGOBATMAN 0x009c5b30
extern f32 g_unk009c5b30;
// GLOBAL: LEGOBATMAN 0x009c5b34
extern f32 g_unk009c5b34;
extern i32 last_chatter_sfx;
extern f32 g_unk00aca890;
// GLOBAL: LEGOBATMAN 0x0093a4c4
extern i32 g_unk0093a4c4[2];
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

// GLOBAL: LEGOBATMAN 0x0093ab10
extern char *g_unk0093ab10[64];

// GLOBAL: LEGOBATMAN 0x009375b0
extern i16 g_unk009375b0[8];
// GLOBAL: LEGOBATMAN 0x009375c0
SHARDSYS g_unk009375c0 = {g_unk009375b0, (void *)Unk_004335f0, 0};
