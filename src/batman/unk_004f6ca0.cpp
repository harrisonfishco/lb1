// batman/, file unknown: inline virtuals of the level-object classes,
// emitted between 0x4f6c80 and 0x4f7530 (before LoadPerm2).

#include "../gameapi/apiobject_load.h"
#include "../gameapi/cheats_unk.h"
#include "../gameapi/cutscene/cutscene_types.h"
#include "../gameapi/fade_unk.h"
#include "../gameapi/gamepads_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/nu3d/nucamera.h"
#include "../nu2api/nu3d/pc/pc_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "batman_types.h"
#include "leveldata_unk.h"
#include "pcsettings_unk.h"
#include <string.h>

struct SpecialSlot {
  u32 v[3];
};
struct BatIdentChar {
  void *result;
  char *dir;
  char *file;
  int pad;
};
// The state of the TT ident; FUN_0061ce10 draws its fades. CutFadeCut in
// cutscene_unk.cpp is the same layout.
struct CutIdent { // size 0x1ac
  void *cutscene; // 0x000
  void *instance; // 0x004
  u8 pad8[0x58 - 0x8];
  f32 time;       // 0x058
  f32 unknown_5c; // 0x05c
  f32 fps;        // 0x060
  u8 pad64[0x170 - 0x64];
  f32 fades[2][4];  // 0x170, start and end of the fade in and out
  u8 fade_types[2]; // 0x190
  u8 pad192[0x198 - 0x192];
  i32 music_track; // 0x198
  u8 pad19c[0x1a4 - 0x19c];
  f32 fade_up;   // 0x1a4, seconds
  f32 fade_down; // 0x1a8
};
// The fields of NUMTL that LoadPerm1 writes.
struct UnkMtl4f6230 {
  u8 pad00[0x40];
  u32 attribs;
  u32 attribs2;
  u8 pad48[0x54 - 0x48];
  f32 diffuse_r, diffuse_g, diffuse_b;
  u8 pad60[0x70 - 0x60];
  f32 opacity;
  i16 texture_id;
};
struct Unk4f6ad0 {
  int f0, f4, f8;
  char b0[0x22c];
  int f238, f23c, f240, f244, f248, f24c, f250;
  char f254;
  char pad255[3];
  char b258[0x22c];
  int f484;
  void FUN_004f6ad0(int *cursor, int unused, int size);
};
struct TEXTENTRY {
  i16 *text_id;
  i16 value;
  i16 pad;
};
struct APIOBJECTSYS_s;
int Ret6_004f6840();
int Ret6_004f6850();
extern Unk4f6ad0 g_unk009cd0e0;
extern i16 tNULL;
extern i16 tUNKNOWN;
extern i16 g_unk009cd6cc;
extern i16 g_unk009cd6d0;
extern i16 g_unk009cd6d4;
extern i16 g_unk009cd6d8;
extern i16 g_unk009cd6dc;
extern i16 g_unk009cd6e0;
extern i16 g_unk009cd6e4;
extern i16 g_unk009cd6e8;
extern i16 g_unk009cd6ec;
extern i16 g_unk009cd6f0;
extern i16 g_unk009cd6f4;
extern i16 g_unk009cd6f8;
extern i16 g_unk009cd6fc;
extern i16 g_unk009cd700;
extern i16 g_unk009cd704;
extern i16 g_unk009cd708;
extern i16 g_unk009cd70c;
extern i16 g_unk009cd710;
extern i16 g_unk009cd714;
extern i16 g_unk009cd718;
extern i16 g_unk009cd71c;
extern i16 g_unk009cd720;
extern i16 g_unk009cd724;
extern i16 g_unk009cd728;
extern i16 g_unk009cd72c;
extern i16 g_unk009cd730;
extern i16 g_unk009cd734;
extern i16 g_unk009cd738;
extern i16 g_unk009cd73c;
extern i16 g_unk009cd740;
extern i16 g_unk009cd744;
extern i16 g_unk009cd748;
extern i16 g_unk009cd74c;
extern i16 g_unk009cd750;
extern i16 g_unk009cd754;
extern i16 g_unk009cd758;
extern i16 g_unk009cd75c;
extern i16 g_unk009cd760;
extern i16 g_unk009cd764;
extern i16 g_unk009cd768;
extern i16 g_unk009cd76c;
extern i16 g_unk009cd770;
extern i16 g_unk009cd774;
extern i16 g_unk009cd778;
extern i16 g_unk009cd77c;
extern i16 g_unk009cd780;
extern i16 g_unk009cd784;
extern i16 g_unk009cd788;
extern i16 g_unk009cd78c;
extern i16 g_unk009cd790;
extern i16 g_unk009cd794;
extern i16 g_unk009cd798;
extern i16 g_unk009cd7a0;
extern i16 g_unk009cd7a4;
extern i16 g_unk009cd7a8;
extern i16 g_unk009cd7ac;
extern i16 g_unk009cd7b0;
extern i16 g_unk009cd7b4;
extern i16 g_unk009cd7b8;
extern i16 g_unk009cd7bc;
extern i16 g_unk009cd7c0;
extern i16 g_unk009cd82c;
extern i16 g_unk009cd830;
extern i16 g_unk009cd834;
extern i16 g_unk009cd838;
extern i16 g_unk009cd83c;
extern i16 g_unk009cd840;
extern i16 g_unk009cd844;
extern i16 g_unk009cd848;
extern i16 g_unk009cd84c;
extern "C" extern "C" extern i16 g_unk009cd850;
extern "C" extern "C" extern i16 g_unk009cd854;
extern "C" extern "C" extern i16 g_unk009cd858;
extern i16 g_unk009cd85c;
extern i16 g_unk009cd860;
extern i16 g_unk009cd864;
extern i16 g_unk009cd868;
extern "C" extern "C" extern i16 g_unk009cd86c;
extern i16 g_unk009cd870;
extern i16 g_unk009cd874;
extern "C" extern "C" extern i16 g_unk009cd878;
extern i16 g_unk009cd87c;
extern i16 g_unk009cd880;
extern "C" extern "C" extern i16 g_unk009cd884;
extern i16 g_unk009cd888;
extern i16 g_unk009cd88c;
extern i16 g_unk009cd890;
extern "C" extern "C" extern i16 g_unk009cd894;
extern i16 g_unk009cd898;
extern i16 g_unk009cd89c;
extern i16 g_unk009cd8a0;
extern i16 g_unk009cd8a4;
extern i16 g_unk009cd8a8;
extern i16 tON;
extern i16 tOFF;
extern i16 g_unk009cd8b4;
extern i16 tACCEPT;
extern i16 g_unk009cd8bc;
extern i16 tBACK;
extern i16 g_unk009cd8c4;
extern i16 g_unk009cd8c8;
extern i16 g_unk009cd8cc;
extern "C" extern "C" extern i16 g_unk009cd8d0;
extern i16 g_unk009cd8d4;
extern i16 g_unk009cd8d8;
extern i16 g_unk009cd8dc;
extern i16 g_unk009cd8e0;
extern i16 g_unk009cd8e4;
extern i16 g_unk009cd8e8;
extern i16 g_unk009cd8ec;
extern i16 g_unk009cd8f0;
extern i16 g_unk009cd8f4;
extern "C" extern "C" extern i16 g_unk009cd8f8;
extern i16 g_unk009cd8fc;
extern i16 g_unk009cd900;
extern i16 g_unk009cd904;
extern i16 g_unk009cd908;
extern i16 g_unk009cd90c;
extern i16 g_unk009cd910;
extern i16 g_unk009cd914;
extern i16 tLEVEL;
extern i16 g_unk009cd91c;
extern i16 g_unk009cd920;
extern i16 g_unk009cd924;
extern "C" extern "C" extern i16 g_unk009cd928;
extern i16 g_unk009cd92c;
extern i16 g_unk009cd930;
extern i16 g_unk009cd934;
extern "C" extern "C" extern i16 g_unk009cd938;
extern i16 g_unk009cd93c;
extern i16 g_unk009cd940;
extern i16 g_unk009cd944;
extern i16 g_unk009cd948;
extern i16 g_unk009cd94c;
extern i16 g_unk009cd950;
extern i16 g_unk009cd954;
extern i16 g_unk009cd958;
extern i16 tAUDIOVOLUME;
extern i16 g_unk009cd960;
extern i16 g_unk009cd964;
extern i16 g_unk009cd968;
extern i16 g_unk009cd96c;
extern i16 g_unk009cd970;
extern i16 g_unk009cd974;
extern i16 g_unk009cd978;
extern i16 tMUSIC;
extern i16 g_unk009cd980;
extern i16 g_unk009cd984;
extern i16 g_unk009cd988;
extern i16 g_unk009cd98c;
extern i16 g_unk009cd990;
extern i16 g_unk009cd994;
extern i16 g_unk009cd998;
extern i16 g_unk009cd99c;
extern i16 g_unk009cd9a0;
extern i16 g_unk009cd9ac;
extern i16 g_unk009cd9b0;
extern i16 g_unk009cd9b4;
extern i16 g_unk009cd9b8;
extern i16 g_unk009cd9bc;
extern i16 g_unk009cd9c0;
extern i16 g_unk009cd9c4;
extern i16 g_unk009cd9c8;
extern i16 g_unk009cd9cc;
extern i16 g_unk009cd9d0;
extern i16 g_unk009cd9d4;
extern i16 g_unk009cd9d8;
extern i16 g_unk009cd9dc;
extern i16 g_unk009cd9e8;
extern i16 g_unk009cd9ec;
extern i16 g_unk009cd9f0;
extern i16 g_unk009cd9f4;
extern i16 g_unk009cd9f8;
extern i16 g_unk009cd9fc;
extern i16 g_unk009cda00;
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
extern i16 g_unk009cda5c;
extern i16 g_unk009cda60;
extern i16 g_unk009cda64;
extern i16 g_unk009cda68;
extern i16 g_unk009cda84;
extern i16 g_unk009cda88;
extern "C" extern "C" extern i16 g_unk009cda8c;
extern "C" extern "C" extern i16 g_unk009cda90;
extern i16 g_unk009cda94;
extern "C" extern "C" extern i16 g_unk009cda98;
extern i16 g_unk009cda9c;
extern i16 g_unk009cdaa0;
extern i16 g_unk009cdaa4;
extern i16 g_unk009cdaa8;
extern i16 g_unk009cdaac;
extern i16 tOPT_EXTRA;
extern i16 g_unk009cdad4;
extern i16 g_unk009cdae4;
extern i16 g_unk009cdae8;
extern i16 g_unk009cdaf0;
extern i16 g_unk009cdb04;
extern i16 g_unk009cdb28;
extern i16 g_unk009cdb34;
extern i16 g_unk009cdb38;
extern i16 g_unk009cdb3c;
extern i16 g_unk009cdb40;
extern i16 g_unk009cdb44;
extern i16 g_unk009cdb48;
extern i16 g_unk009cdb4c;
extern i16 g_unk009cdb50;
extern i16 g_unk009cdb54;
extern i16 g_unk009cdb58;
extern i16 g_unk009cdb5c;
extern i16 g_unk009cdb60;
extern i16 g_unk009cdb64;
extern i16 g_unk009cdb68;
extern i16 g_unk009cdb6c;
extern i16 g_unk009cdb70;
extern i16 g_unk009cdb74;
extern i16 g_unk009cdb78;
extern i16 g_unk009cdb7c;
extern i16 g_unk009cdb80;
extern i16 g_unk009cdb84;
extern i16 g_unk009cdb88;
extern i16 g_unk009cdb8c;
extern i16 g_unk009cdb90;
extern i16 g_unk009cdb94;
extern i16 g_unk009cdb98;
extern i16 g_unk009cdb9c;
extern i16 g_unk009cdba0;
extern i16 g_unk009cdba4;
extern i16 g_unk009cdba8;
extern i16 g_unk009cdbac;
extern i16 g_unk009cdbb0;
extern i16 g_unk009cdbb4;
extern i16 g_unk009cdbb8;
extern i16 g_unk009cdbbc;
extern i16 g_unk009cdbc0;
extern i16 g_unk009cdbc4;
extern i16 g_unk009cdbc8;
extern i16 g_unk009cdbcc;
extern i16 g_unk009cdbd0;
extern i16 g_unk009cdbd4;
extern i16 g_unk009cdbd8;
extern i16 g_unk009cdbdc;
extern i16 g_unk009cdbe0;
extern i16 g_unk009cdbe4;
extern i16 g_unk009cdbe8;
extern i16 g_unk009cdbec;
extern i16 g_unk009cdbf0;
extern i16 g_unk009cdbf4;
extern i16 g_unk009cdbf8;

// GLOBAL: LEGOBATMAN 0x00944054
Unk4f6ad0 *g_unk00944054 = &g_unk009cd0e0;
// GLOBAL: LEGOBATMAN 0x00944058
char g_unk00944058[9] = "esrb_ten";
// GLOBAL: LEGOBATMAN 0x00944078
char g_unk00944078[9] = "esrb_ten";
// GLOBAL: LEGOBATMAN 0x00944098
volatile i32 g_unk00944098 = 1;
// GLOBAL: LEGOBATMAN 0x0094409c
char g_unk0094409c[32] = "stuff\\biplane.gsc";
// GLOBAL: LEGOBATMAN 0x009440dc
nuvec_s g_unk009440dc = {0.16f, 0.16f, 0.16f};
// GLOBAL: LEGOBATMAN 0x009440e8
char g_unk009440e8[2][0x20] = {
    98,  105, 112, 108, 97, 110, 101, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0,   0,   0,   0,   0,  0,   0,   0, 0, 0, 0, 0, 0, 0, 0, 0,
    112, 114, 111, 112, 0,  0,   0,   0, 0, 0, 0, 0, 0, 0, 0, 0,
    0,   0,   0,   0,   0,  0,   0,   0, 0, 0, 0, 0, 0, 0, 0, 0};
// GLOBAL: LEGOBATMAN 0x00944128
nuvec_s g_unk00944128 = {-0.5f, -0.5f, 1.0f};
// GLOBAL: LEGOBATMAN 0x00944134
u16 g_unk00944134 = 2730;
// GLOBAL: LEGOBATMAN 0x00944138
u16 g_unk00944138 = 24576;
// GLOBAL: LEGOBATMAN 0x0094413c
f32 g_unk0094413c = 2.0f;
// GLOBAL: LEGOBATMAN 0x00944140
f32 g_unk00944140 = 1.0f;
// GLOBAL: LEGOBATMAN 0x00944144
f32 g_unk00944144 = 1.0f;
// GLOBAL: LEGOBATMAN 0x00944148
f32 g_unk00944148 = 0.3f;
// GLOBAL: LEGOBATMAN 0x0094414c
f32 g_unk0094414c = 0.2f;
// GLOBAL: LEGOBATMAN 0x00944150
int g_unk00944150 = 1;
// GLOBAL: LEGOBATMAN 0x00944154
char *g_unk00944154 = "Ident_WB_Batman";
// GLOBAL: LEGOBATMAN 0x00944158
BatIdentChar g_slots944158[4] = {{0, "batman", "batman_titles", 1050905},
                                 {0, "batman", "batman", 1050905},
                                 {0, "henchman", "r_goon", 99},
                                 {0, "bat", "bat", 1}};
// GLOBAL: LEGOBATMAN 0x00944198
f32 g_unk00944198 = 3.0f;
// GLOBAL: LEGOBATMAN 0x0094419c
f32 g_unk0094419c = -1.0f;
// GLOBAL: LEGOBATMAN 0x009441a0
i32 (*g_unk009441a0)(void) = Ret6_004f6840;
// GLOBAL: LEGOBATMAN 0x009441a4
i32 (*g_unk009441a4)(void) = Ret6_004f6850;
// GLOBAL: LEGOBATMAN 0x00944260
f32 g_unk00944260 = 0.075f;
// GLOBAL: LEGOBATMAN 0x009443b8
TEXTENTRY g_unk009443b8[271] = {
    {&tNULL, 0, 0},
    {&tUNKNOWN, 1, 0},
    {&g_unk009cd6cc, 2, 0},
    {&g_unk009cd6d0, 3, 0},
    {&g_unk009cd6d4, 4, 0},
    {&g_unk009cd6d8, 5, 0},
    {&g_unk009cd6dc, 6, 0},
    {&g_unk009cd6e0, 7, 0},
    {&g_unk009cd6e4, 8, 0},
    {&g_unk009cd6e8, 200, 0},
    {&g_unk009cd6f4, -1, 0},
    {&g_unk009cd708, -1, 0},
    {&g_unk009cd6f8, -1, 0},
    {&g_unk009cd718, -1, 0},
    {&g_unk009cd70c, -1, 0},
    {&g_unk009cd710, -1, 0},
    {&g_unk009cd714, -1, 0},
    {&g_unk009cd71c, -1, 0},
    {&g_unk009cd720, -1, 0},
    {&g_unk009cd724, -1, 0},
    {&g_unk009cd728, -1, 0},
    {&g_unk009cd72c, -1, 0},
    {&g_unk009cd730, -1, 0},
    {&g_unk009cd734, -1, 0},
    {&g_unk009cd738, -1, 0},
    {&g_unk009cd73c, -1, 0},
    {&g_unk009cd740, -1, 0},
    {&g_unk009cd744, -1, 0},
    {&g_unk009cd748, -1, 0},
    {&g_unk009cd74c, -1, 0},
    {&g_unk009cd750, -1, 0},
    {&g_unk009cd754, -1, 0},
    {&g_unk009cd758, -1, 0},
    {&g_unk009cd75c, -1, 0},
    {&g_unk009cd760, -1, 0},
    {&g_unk009cd764, -1, 0},
    {&g_unk009cd768, -1, 0},
    {&g_unk009cd76c, -1, 0},
    {&g_unk009cd770, -1, 0},
    {&g_unk009cd77c, -1, 0},
    {&g_unk009cd780, -1, 0},
    {&g_unk009cd784, -1, 0},
    {&g_unk009cd788, -1, 0},
    {&g_unk009cd78c, -1, 0},
    {&g_unk009cd790, -1, 0},
    {&g_unk009cd794, -1, 0},
    {&g_unk009cd798, -1, 0},
    {&g_unk009cd7a0, -1, 0},
    {&g_unk009cd7a4, -1, 0},
    {&g_unk009cd7a8, -1, 0},
    {&g_unk009cd7ac, 241, 0},
    {&g_unk009cd7b0, -1, 0},
    {&g_unk009cd7b4, -1, 0},
    {&g_unk009cd7b8, -1, 0},
    {&g_unk009cd7bc, -1, 0},
    {&g_unk009cd7c0, -1, 0},
    {&g_unk009cd830, -1, 0},
    {&g_unk009cd834, -1, 0},
    {&g_unk009cd6ec, -1, 0},
    {&g_unk009cd850, -1, 0},
    {&g_unk009cd854, -1, 0},
    {&g_unk009cd858, -1, 0},
    {&g_unk009cd85c, -1, 0},
    {&g_unk009cd860, -1, 0},
    {&g_unk009cd864, -1, 0},
    {&g_unk009cd868, -1, 0},
    {&g_unk009cd86c, -1, 0},
    {&g_unk009cd870, -1, 0},
    {&g_unk009cd874, -1, 0},
    {&g_unk009cd878, -1, 0},
    {&g_unk009cd87c, -1, 0},
    {&g_unk009cd880, -1, 0},
    {&g_unk009cd884, -1, 0},
    {&g_unk009cd888, -1, 0},
    {&g_unk009cd88c, -1, 0},
    {&g_unk009cd890, -1, 0},
    {&g_unk009cd894, -1, 0},
    {&g_unk009cd898, -1, 0},
    {&g_unk009cd89c, -1, 0},
    {&g_unk009cd8a0, -1, 0},
    {&g_unk009cd8a4, -1, 0},
    {&g_unk009cd8a8, -1, 0},
    {&tON, -1, 0},
    {&tOFF, -1, 0},
    {&g_unk009cd8b4, -1, 0},
    {&tACCEPT, -1, 0},
    {&g_unk009cd8bc, -1, 0},
    {&tBACK, -1, 0},
    {&g_unk009cd8c4, -1, 0},
    {&g_unk009cd8c8, -1, 0},
    {&g_unk009cd8cc, -1, 0},
    {&g_unk009cd8d0, -1, 0},
    {&g_unk009cd8d4, -1, 0},
    {&g_unk009cd8d8, -1, 0},
    {&g_unk009cd8dc, -1, 0},
    {&g_unk009cd8e0, -1, 0},
    {&g_unk009cd8e4, -1, 0},
    {&g_unk009cd8e8, -1, 0},
    {&g_unk009cd8ec, -1, 0},
    {&g_unk009cd8f0, -1, 0},
    {&g_unk009cd8f4, -1, 0},
    {&g_unk009cd8f8, -1, 0},
    {&g_unk009cd8fc, -1, 0},
    {&g_unk009cd900, -1, 0},
    {&g_unk009cd904, -1, 0},
    {&g_unk009cd910, -1, 0},
    {&g_unk009cd914, -1, 0},
    {&tLEVEL, -1, 0},
    {&g_unk009cd91c, -1, 0},
    {&g_unk009cd920, -1, 0},
    {&g_unk009cd924, -1, 0},
    {&g_unk009cd928, -1, 0},
    {&g_unk009cd92c, -1, 0},
    {&g_unk009cd930, -1, 0},
    {&g_unk009cd934, -1, 0},
    {&g_unk009cd938, -1, 0},
    {&g_unk009cd93c, -1, 0},
    {&g_unk009cd940, -1, 0},
    {&g_unk009cd944, -1, 0},
    {&g_unk009cd948, -1, 0},
    {&g_unk009cd954, -1, 0},
    {&g_unk009cd958, -1, 0},
    {&tAUDIOVOLUME, -1, 0},
    {&g_unk009cd960, -1, 0},
    {&g_unk009cd964, -1, 0},
    {&g_unk009cd968, -1, 0},
    {&g_unk009cd96c, -1, 0},
    {&g_unk009cd970, -1, 0},
    {&g_unk009cd974, -1, 0},
    {&g_unk009cd978, -1, 0},
    {&tMUSIC, -1, 0},
    {&g_unk009cd980, -1, 0},
    {&g_unk009cd984, -1, 0},
    {&g_unk009cd988, -1, 0},
    {&g_unk009cd98c, -1, 0},
    {&g_unk009cd990, -1, 0},
    {&g_unk009cd994, -1, 0},
    {&g_unk009cd99c, -1, 0},
    {&g_unk009cd9a0, -1, 0},
    {&g_unk009cd9ac, -1, 0},
    {&g_unk009cd9b0, -1, 0},
    {&g_unk009cd9b4, -1, 0},
    {&g_unk009cd9b8, -1, 0},
    {&g_unk009cd9bc, -1, 0},
    {&g_unk009cd9c0, -1, 0},
    {&g_unk009cd9c4, -1, 0},
    {&g_unk009cd9c8, -1, 0},
    {&g_unk009cd9cc, -1, 0},
    {&g_unk009cd9d0, -1, 0},
    {&g_unk009cd9d4, -1, 0},
    {&g_unk009cd6f0, -1, 0},
    {&g_unk009cd94c, -1, 0},
    {&g_unk009cd950, -1, 0},
    {&g_unk009cda5c, 206, 0},
    {&g_unk009cda60, 207, 0},
    {&g_unk009cda64, 345, 0},
    {&g_unk009cda68, 346, 0},
    {&g_unk009cda84, 347, 0},
    {&g_unk009cda88, -1, 0},
    {&g_unk009cda8c, -1, 0},
    {&g_unk009cda90, -1, 0},
    {&g_unk009cda94, -1, 0},
    {&g_unk009cda98, -1, 0},
    {&g_unk009cda9c, -1, 0},
    {&g_unk009cdaa0, -1, 0},
    {&g_unk009cdaa4, -1, 0},
    {&g_unk009cdaa8, -1, 0},
    {&g_unk009cdaac, -1, 0},
    {&tOPT_EXTRA, -1, 0},
    {&g_unk009cd6fc, -1, 0},
    {&g_unk009cd700, -1, 0},
    {&g_unk009cd774, 368, 0},
    {&g_unk009cd778, -1, 0},
    {&g_unk009cd838, 372, 0},
    {&g_unk009cd83c, -1, 0},
    {&g_unk009cd840, -1, 0},
    {&g_unk009cd844, -1, 0},
    {&g_unk009cd848, -1, 0},
    {&g_unk009cd84c, -1, 0},
    {&g_unk009cd82c, 382, 0},
    {&g_unk009cd704, 383, 0},
    {&g_unk009cd908, 563, 0},
    {&g_unk009cd90c, 564, 0},
    {&g_unk009cda14, 600, 0},
    {&g_unk009cd9d8, -1, 0},
    {&g_unk009cd9dc, -1, 0},
    {&g_unk009cda18, -1, 0},
    {&g_unk009cdae4, -1, 0},
    {&g_unk009cdb3c, -1, 0},
    {&g_unk009cdaf0, -1, 0},
    {&g_unk009cdae8, -1, 0},
    {&g_unk009cdb04, -1, 0},
    {&g_unk009cdb28, -1, 0},
    {&g_unk009cd9e8, -1, 0},
    {&g_unk009cd9ec, -1, 0},
    {&g_unk009cd9f4, -1, 0},
    {&g_unk009cda00, -1, 0},
    {&g_unk009cda0c, -1, 0},
    {&g_unk009cda10, -1, 0},
    {&g_unk009cd9f0, -1, 0},
    {&g_unk009cd9f8, -1, 0},
    {&g_unk009cd9fc, -1, 0},
    {&g_unk009cdb40, -1, 0},
    {&g_unk009cdad4, -1, 0},
    {&g_unk009cdb38, -1, 0},
    {&g_unk009cdb44, -1, 0},
    {&g_unk009cdb48, -1, 0},
    {&g_unk009cdb4c, -1, 0},
    {&g_unk009cdb50, -1, 0},
    {&g_unk009cda38, 640, 0},
    {&g_unk009cda3c, -1, 0},
    {&g_unk009cda20, -1, 0},
    {&g_unk009cda24, -1, 0},
    {&g_unk009cda34, -1, 0},
    {&g_unk009cda1c, -1, 0},
    {&g_unk009cda2c, -1, 0},
    {&g_unk009cda28, -1, 0},
    {&g_unk009cda30, -1, 0},
    {&g_unk009cda40, -1, 0},
    {&g_unk009cda44, -1, 0},
    {&g_unk009cdb34, -1, 0},
    {&g_unk009cda48, -1, 0},
    {&g_unk009cda4c, -1, 0},
    {&g_unk009cda50, -1, 0},
    {&g_unk009cda54, -1, 0},
    {&g_unk009cda58, -1, 0},
    {&g_unk009cdb54, 700, 0},
    {&tOPT_EXTRA, 920, 0},
    {&g_unk009cdb58, -1, 0},
    {&g_unk009cdb5c, -1, 0},
    {&g_unk009cdb68, -1, 0},
    {&g_unk009cdb60, -1, 0},
    {&g_unk009cdb64, -1, 0},
    {&g_unk009cdb98, -1, 0},
    {&g_unk009cdb9c, -1, 0},
    {&g_unk009cdba0, -1, 0},
    {&g_unk009cdba4, -1, 0},
    {&g_unk009cdba8, -1, 0},
    {&g_unk009cdbac, -1, 0},
    {&g_unk009cdbb0, -1, 0},
    {&g_unk009cdbb4, -1, 0},
    {&g_unk009cdbc0, -1, 0},
    {&g_unk009cdbb8, -1, 0},
    {&g_unk009cdbc4, -1, 0},
    {&g_unk009cdbbc, -1, 0},
    {&g_unk009cdbc8, -1, 0},
    {&g_unk009cdbcc, -1, 0},
    {&g_unk009cdbd0, -1, 0},
    {&g_unk009cdbd4, -1, 0},
    {&g_unk009cdb6c, -1, 0},
    {&g_unk009cdb70, -1, 0},
    {&g_unk009cdb74, -1, 0},
    {&g_unk009cdb78, -1, 0},
    {&g_unk009cdb7c, -1, 0},
    {&g_unk009cdb80, -1, 0},
    {&g_unk009cdb84, -1, 0},
    {&g_unk009cdb88, -1, 0},
    {&g_unk009cdb8c, -1, 0},
    {&g_unk009cdb90, -1, 0},
    {&g_unk009cdb94, -1, 0},
    {&g_unk009cdbe4, -1, 0},
    {&g_unk009cdbdc, -1, 0},
    {&g_unk009cdbe0, -1, 0},
    {&g_unk009cdbd8, -1, 0},
    {&g_unk009cdbe8, -1, 0},
    {&g_unk009cdbf0, -1, 0},
    {&g_unk009cdbec, -1, 0},
    {&g_unk009cdbf4, -1, 0},
    {&g_unk009cdbf8, -1, 0},
    {&g_unk009cd998, 990, 0},
    {0, -1, 0},
};
// GLOBAL: LEGOBATMAN 0x009cced0
APIOBJECTSYS_s *g_unk009cced0 = 0;
// GLOBAL: LEGOBATMAN 0x009cced4
i32 g_unk009cced4 = 0;
// GLOBAL: LEGOBATMAN 0x009cced8
volatile i32 g_unk009cced8 = 0; // set by the loading thread
// GLOBAL: LEGOBATMAN 0x009ccedc
void *g_unk009ccedc = 0;
// GLOBAL: LEGOBATMAN 0x009ccee0
SpecialSlot g_unk009ccee0[2] = {0};
// GLOBAL: LEGOBATMAN 0x009ccef8
void *g_unk009ccef8 = 0;
// GLOBAL: LEGOBATMAN 0x009ccefc
void *g_unk009ccefc = 0;
// GLOBAL: LEGOBATMAN 0x009ccf00
void *g_unk009ccf00 = 0;
// GLOBAL: LEGOBATMAN 0x009ccf04
i32 g_unk009ccf04 = 0;
// GLOBAL: LEGOBATMAN 0x009ccf08
CutIdent BatIdent = {0};
// GLOBAL: LEGOBATMAN 0x009cd0b4
f32 g_unk009cd0b4 = 0.0f;
// GLOBAL: LEGOBATMAN 0x009cd0b8
static int g_unk009cd0b8 = 0;
// GLOBAL: LEGOBATMAN 0x009cd0bc
f32 g_unk009cd0bc = 0.0f;
// GLOBAL: LEGOBATMAN 0x009cd0c0
static void *g_unk009cd0c0 = 0;
// GLOBAL: LEGOBATMAN 0x009cd0c4
i32 g_unk009cd0c4 = 0;
// GLOBAL: LEGOBATMAN 0x009cd0c8
void *g_unk009cd0c8 = 0;
// GLOBAL: LEGOBATMAN 0x009cd0cc
UnkMtl4f6230 *g_unk009cd0cc = 0;
// GLOBAL: LEGOBATMAN 0x009cd0d0
volatile i32 g_unk009cd0d0 = 0;
// GLOBAL: LEGOBATMAN 0x009cd0d4
volatile i32 g_unk009cd0d4 = 0;
// GLOBAL: LEGOBATMAN 0x009cd0d8
f32 g_unk009cd0d8 = g_unk0094413c + g_unk00944140;
// GLOBAL: LEGOBATMAN 0x009cd0e0
Unk4f6ad0 g_unk009cd0e0 = {0};
// GLOBAL: LEGOBATMAN 0x009cd6c4
i16 tNULL = 0;
// GLOBAL: LEGOBATMAN 0x009cd6c8
i16 tUNKNOWN = 0;
// GLOBAL: LEGOBATMAN 0x009cd6cc
i16 g_unk009cd6cc = 0;
// GLOBAL: LEGOBATMAN 0x009cd6d0
i16 g_unk009cd6d0 = 0;
// GLOBAL: LEGOBATMAN 0x009cd6d4
i16 g_unk009cd6d4 = 0;
// GLOBAL: LEGOBATMAN 0x009cd6d8
i16 g_unk009cd6d8 = 0;
// GLOBAL: LEGOBATMAN 0x009cd6dc
i16 g_unk009cd6dc = 0;
// GLOBAL: LEGOBATMAN 0x009cd6e0
i16 g_unk009cd6e0 = 0;
// GLOBAL: LEGOBATMAN 0x009cd6e4
i16 g_unk009cd6e4 = 0;
// GLOBAL: LEGOBATMAN 0x009cd6e8
i16 g_unk009cd6e8 = 0;
// GLOBAL: LEGOBATMAN 0x009cd6ec
i16 g_unk009cd6ec = 0;
// GLOBAL: LEGOBATMAN 0x009cd6f0
i16 g_unk009cd6f0 = 0;
// GLOBAL: LEGOBATMAN 0x009cd6f4
i16 g_unk009cd6f4 = 0;
// GLOBAL: LEGOBATMAN 0x009cd6f8
i16 g_unk009cd6f8 = 0;
// GLOBAL: LEGOBATMAN 0x009cd6fc
i16 g_unk009cd6fc = 0;
// GLOBAL: LEGOBATMAN 0x009cd700
i16 g_unk009cd700 = 0;
// GLOBAL: LEGOBATMAN 0x009cd704
i16 g_unk009cd704 = 0;
// GLOBAL: LEGOBATMAN 0x009cd708
i16 g_unk009cd708 = 0;
// GLOBAL: LEGOBATMAN 0x009cd70c
i16 g_unk009cd70c = 0;
// GLOBAL: LEGOBATMAN 0x009cd710
i16 g_unk009cd710 = 0;
// GLOBAL: LEGOBATMAN 0x009cd714
i16 g_unk009cd714 = 0;
// GLOBAL: LEGOBATMAN 0x009cd718
i16 g_unk009cd718 = 0;
// GLOBAL: LEGOBATMAN 0x009cd71c
i16 g_unk009cd71c = 0;
// GLOBAL: LEGOBATMAN 0x009cd720
i16 g_unk009cd720 = 0;
// GLOBAL: LEGOBATMAN 0x009cd724
i16 g_unk009cd724 = 0;
// GLOBAL: LEGOBATMAN 0x009cd728
i16 g_unk009cd728 = 0;
// GLOBAL: LEGOBATMAN 0x009cd72c
i16 g_unk009cd72c = 0;
// GLOBAL: LEGOBATMAN 0x009cd730
i16 g_unk009cd730 = 0;
// GLOBAL: LEGOBATMAN 0x009cd734
i16 g_unk009cd734 = 0;
// GLOBAL: LEGOBATMAN 0x009cd738
i16 g_unk009cd738 = 0;
// GLOBAL: LEGOBATMAN 0x009cd73c
i16 g_unk009cd73c = 0;
// GLOBAL: LEGOBATMAN 0x009cd740
i16 g_unk009cd740 = 0;
// GLOBAL: LEGOBATMAN 0x009cd744
i16 g_unk009cd744 = 0;
// GLOBAL: LEGOBATMAN 0x009cd748
i16 g_unk009cd748 = 0;
// GLOBAL: LEGOBATMAN 0x009cd74c
i16 g_unk009cd74c = 0;
// GLOBAL: LEGOBATMAN 0x009cd750
i16 g_unk009cd750 = 0;
// GLOBAL: LEGOBATMAN 0x009cd754
i16 g_unk009cd754 = 0;
// GLOBAL: LEGOBATMAN 0x009cd758
i16 g_unk009cd758 = 0;
// GLOBAL: LEGOBATMAN 0x009cd75c
i16 g_unk009cd75c = 0;
// GLOBAL: LEGOBATMAN 0x009cd760
i16 g_unk009cd760 = 0;
// GLOBAL: LEGOBATMAN 0x009cd764
i16 g_unk009cd764 = 0;
// GLOBAL: LEGOBATMAN 0x009cd768
i16 g_unk009cd768 = 0;
// GLOBAL: LEGOBATMAN 0x009cd76c
i16 g_unk009cd76c = 0;
// GLOBAL: LEGOBATMAN 0x009cd770
i16 g_unk009cd770 = 0;
// GLOBAL: LEGOBATMAN 0x009cd774
i16 g_unk009cd774 = 0;
// GLOBAL: LEGOBATMAN 0x009cd778
i16 g_unk009cd778 = 0;
// GLOBAL: LEGOBATMAN 0x009cd77c
i16 g_unk009cd77c = 0;
// GLOBAL: LEGOBATMAN 0x009cd780
i16 g_unk009cd780 = 0;
// GLOBAL: LEGOBATMAN 0x009cd784
i16 g_unk009cd784 = 0;
// GLOBAL: LEGOBATMAN 0x009cd788
i16 g_unk009cd788 = 0;
// GLOBAL: LEGOBATMAN 0x009cd78c
i16 g_unk009cd78c = 0;
// GLOBAL: LEGOBATMAN 0x009cd790
i16 g_unk009cd790 = 0;
// GLOBAL: LEGOBATMAN 0x009cd794
i16 g_unk009cd794 = 0;
// GLOBAL: LEGOBATMAN 0x009cd798
i16 g_unk009cd798 = 0;
// GLOBAL: LEGOBATMAN 0x009cd79c
i16 g_unk009cd79c = 0;
// GLOBAL: LEGOBATMAN 0x009cd7a0
i16 g_unk009cd7a0 = 0;
// GLOBAL: LEGOBATMAN 0x009cd7a4
i16 g_unk009cd7a4 = 0;
// GLOBAL: LEGOBATMAN 0x009cd7a8
i16 g_unk009cd7a8 = 0;
// GLOBAL: LEGOBATMAN 0x009cd7ac
i16 g_unk009cd7ac = 0;
// GLOBAL: LEGOBATMAN 0x009cd7b0
i16 g_unk009cd7b0 = 0;
// GLOBAL: LEGOBATMAN 0x009cd7b4
i16 g_unk009cd7b4 = 0;
// GLOBAL: LEGOBATMAN 0x009cd7b8
i16 g_unk009cd7b8 = 0;
// GLOBAL: LEGOBATMAN 0x009cd7bc
i16 g_unk009cd7bc = 0;
// GLOBAL: LEGOBATMAN 0x009cd7c0
i16 g_unk009cd7c0 = 0;
// GLOBAL: LEGOBATMAN 0x009cd7d8
i16 g_unk009cd7d8 = 0;
// GLOBAL: LEGOBATMAN 0x009cd7dc
i16 g_unk009cd7dc = 0;
// GLOBAL: LEGOBATMAN 0x009cd7e0
i16 g_unk009cd7e0 = 0;
// GLOBAL: LEGOBATMAN 0x009cd7e4
i16 g_unk009cd7e4 = 0;
// GLOBAL: LEGOBATMAN 0x009cd7ec
i16 g_unk009cd7ec = 0;
// GLOBAL: LEGOBATMAN 0x009cd7f0
i16 g_unk009cd7f0 = 0;
// GLOBAL: LEGOBATMAN 0x009cd7f8
i16 g_unk009cd7f8 = 0;
// GLOBAL: LEGOBATMAN 0x009cd7fc
i16 g_unk009cd7fc = 0;
// GLOBAL: LEGOBATMAN 0x009cd800
i16 g_unk009cd800 = 0;
// GLOBAL: LEGOBATMAN 0x009cd804
i32 g_unk009cd804[2] = {0};
// GLOBAL: LEGOBATMAN 0x009cd80c
i16 tMODE = 0;
// GLOBAL: LEGOBATMAN 0x009cd824
i16 tPLAY = 0;
// GLOBAL: LEGOBATMAN 0x009cd828
i16 g_unk009cd828 = 0;
// GLOBAL: LEGOBATMAN 0x009cd82c
i16 g_unk009cd82c = 0;
// GLOBAL: LEGOBATMAN 0x009cd830
i16 g_unk009cd830 = 0;
// GLOBAL: LEGOBATMAN 0x009cd834
i16 g_unk009cd834 = 0;
// GLOBAL: LEGOBATMAN 0x009cd838
i16 g_unk009cd838 = 0;
// GLOBAL: LEGOBATMAN 0x009cd83c
i16 g_unk009cd83c = 0;
// GLOBAL: LEGOBATMAN 0x009cd840
i16 g_unk009cd840 = 0;
// GLOBAL: LEGOBATMAN 0x009cd844
i16 g_unk009cd844 = 0;
// GLOBAL: LEGOBATMAN 0x009cd848
i16 g_unk009cd848 = 0;
// GLOBAL: LEGOBATMAN 0x009cd84c
i16 g_unk009cd84c = 0;
// GLOBAL: LEGOBATMAN 0x009cd850
extern "C" extern "C" i16 g_unk009cd850 = 0;
// GLOBAL: LEGOBATMAN 0x009cd854
extern "C" extern "C" i16 g_unk009cd854 = 0;
// GLOBAL: LEGOBATMAN 0x009cd858
extern "C" extern "C" i16 g_unk009cd858 = 0;
// GLOBAL: LEGOBATMAN 0x009cd85c
i16 g_unk009cd85c = 0;
// GLOBAL: LEGOBATMAN 0x009cd860
i16 g_unk009cd860 = 0;
// GLOBAL: LEGOBATMAN 0x009cd864
i16 g_unk009cd864 = 0;
// GLOBAL: LEGOBATMAN 0x009cd868
i16 g_unk009cd868 = 0;
// GLOBAL: LEGOBATMAN 0x009cd86c
extern "C" extern "C" i16 g_unk009cd86c = 0;
// GLOBAL: LEGOBATMAN 0x009cd870
i16 g_unk009cd870 = 0;
// GLOBAL: LEGOBATMAN 0x009cd874
i16 g_unk009cd874 = 0;
// GLOBAL: LEGOBATMAN 0x009cd878
extern "C" extern "C" i16 g_unk009cd878 = 0;
// GLOBAL: LEGOBATMAN 0x009cd87c
i16 g_unk009cd87c = 0;
// GLOBAL: LEGOBATMAN 0x009cd880
i16 g_unk009cd880 = 0;
// GLOBAL: LEGOBATMAN 0x009cd884
extern "C" extern "C" i16 g_unk009cd884 = 0;
// GLOBAL: LEGOBATMAN 0x009cd888
i16 g_unk009cd888 = 0;
// GLOBAL: LEGOBATMAN 0x009cd88c
i16 g_unk009cd88c = 0;
// GLOBAL: LEGOBATMAN 0x009cd890
i16 g_unk009cd890 = 0;
// GLOBAL: LEGOBATMAN 0x009cd894
extern "C" extern "C" i16 g_unk009cd894 = 0;
// GLOBAL: LEGOBATMAN 0x009cd898
i16 g_unk009cd898 = 0;
// GLOBAL: LEGOBATMAN 0x009cd89c
i16 g_unk009cd89c = 0;
// GLOBAL: LEGOBATMAN 0x009cd8a0
i16 g_unk009cd8a0 = 0;
// GLOBAL: LEGOBATMAN 0x009cd8a4
i16 g_unk009cd8a4 = 0;
// GLOBAL: LEGOBATMAN 0x009cd8a8
i16 g_unk009cd8a8 = 0;
// GLOBAL: LEGOBATMAN 0x009cd8ac
i16 tON = 0;
// GLOBAL: LEGOBATMAN 0x009cd8b0
i16 tOFF = 0;
// GLOBAL: LEGOBATMAN 0x009cd8b4
i16 g_unk009cd8b4 = 0;
// GLOBAL: LEGOBATMAN 0x009cd8b8
i16 tACCEPT = 0;
// GLOBAL: LEGOBATMAN 0x009cd8bc
i16 g_unk009cd8bc = 0;
// GLOBAL: LEGOBATMAN 0x009cd8c0
i16 tBACK = 0;
// GLOBAL: LEGOBATMAN 0x009cd8c4
i16 g_unk009cd8c4 = 0;
// GLOBAL: LEGOBATMAN 0x009cd8c8
i16 g_unk009cd8c8 = 0;
// GLOBAL: LEGOBATMAN 0x009cd8cc
i16 g_unk009cd8cc = 0;
// GLOBAL: LEGOBATMAN 0x009cd8d0
extern "C" extern "C" i16 g_unk009cd8d0 = 0;
// GLOBAL: LEGOBATMAN 0x009cd8d4
i16 g_unk009cd8d4 = 0;
// GLOBAL: LEGOBATMAN 0x009cd8d8
i16 g_unk009cd8d8 = 0;
// GLOBAL: LEGOBATMAN 0x009cd8dc
i16 g_unk009cd8dc = 0;
// GLOBAL: LEGOBATMAN 0x009cd8e0
i16 g_unk009cd8e0 = 0;
// GLOBAL: LEGOBATMAN 0x009cd8e4
i16 g_unk009cd8e4 = 0;
// GLOBAL: LEGOBATMAN 0x009cd8e8
i16 g_unk009cd8e8 = 0;
// GLOBAL: LEGOBATMAN 0x009cd8ec
i16 g_unk009cd8ec = 0;
// GLOBAL: LEGOBATMAN 0x009cd8f0
i16 g_unk009cd8f0 = 0;
// GLOBAL: LEGOBATMAN 0x009cd8f4
i16 g_unk009cd8f4 = 0;
// GLOBAL: LEGOBATMAN 0x009cd8f8
extern "C" extern "C" i16 g_unk009cd8f8 = 0;
// GLOBAL: LEGOBATMAN 0x009cd8fc
i16 g_unk009cd8fc = 0;
// GLOBAL: LEGOBATMAN 0x009cd900
i16 g_unk009cd900 = 0;
// GLOBAL: LEGOBATMAN 0x009cd904
i16 g_unk009cd904 = 0;
// GLOBAL: LEGOBATMAN 0x009cd908
i16 g_unk009cd908 = 0;
// GLOBAL: LEGOBATMAN 0x009cd90c
i16 g_unk009cd90c = 0;
// GLOBAL: LEGOBATMAN 0x009cd910
i16 g_unk009cd910 = 0;
// GLOBAL: LEGOBATMAN 0x009cd914
i16 g_unk009cd914 = 0;
// GLOBAL: LEGOBATMAN 0x009cd918
i16 tLEVEL = 0;
// GLOBAL: LEGOBATMAN 0x009cd91c
i16 g_unk009cd91c = 0;
// GLOBAL: LEGOBATMAN 0x009cd920
i16 g_unk009cd920 = 0;
// GLOBAL: LEGOBATMAN 0x009cd924
i16 g_unk009cd924 = 0;
// GLOBAL: LEGOBATMAN 0x009cd928
extern "C" extern "C" i16 g_unk009cd928 = 0;
// GLOBAL: LEGOBATMAN 0x009cd92c
i16 g_unk009cd92c = 0;
// GLOBAL: LEGOBATMAN 0x009cd930
i16 g_unk009cd930 = 0;
// GLOBAL: LEGOBATMAN 0x009cd934
i16 g_unk009cd934 = 0;
// GLOBAL: LEGOBATMAN 0x009cd938
extern "C" extern "C" i16 g_unk009cd938 = 0;
// GLOBAL: LEGOBATMAN 0x009cd93c
i16 g_unk009cd93c = 0;
// GLOBAL: LEGOBATMAN 0x009cd940
i16 g_unk009cd940 = 0;
// GLOBAL: LEGOBATMAN 0x009cd944
i16 g_unk009cd944 = 0;
// GLOBAL: LEGOBATMAN 0x009cd948
i16 g_unk009cd948 = 0;
// GLOBAL: LEGOBATMAN 0x009cd94c
i16 g_unk009cd94c = 0;
// GLOBAL: LEGOBATMAN 0x009cd950
i16 g_unk009cd950 = 0;
// GLOBAL: LEGOBATMAN 0x009cd954
i16 g_unk009cd954 = 0;
// GLOBAL: LEGOBATMAN 0x009cd958
i16 g_unk009cd958 = 0;
// GLOBAL: LEGOBATMAN 0x009cd95c
i16 tAUDIOVOLUME = 0;
// GLOBAL: LEGOBATMAN 0x009cd960
i16 g_unk009cd960 = 0;
// GLOBAL: LEGOBATMAN 0x009cd964
i16 g_unk009cd964 = 0;
// GLOBAL: LEGOBATMAN 0x009cd968
i16 g_unk009cd968 = 0;
// GLOBAL: LEGOBATMAN 0x009cd96c
i16 g_unk009cd96c = 0;
// GLOBAL: LEGOBATMAN 0x009cd970
i16 g_unk009cd970 = 0;
// GLOBAL: LEGOBATMAN 0x009cd974
i16 g_unk009cd974 = 0;
// GLOBAL: LEGOBATMAN 0x009cd978
i16 g_unk009cd978 = 0;
// GLOBAL: LEGOBATMAN 0x009cd97c
i16 tMUSIC = 0;
// GLOBAL: LEGOBATMAN 0x009cd980
i16 g_unk009cd980 = 0;
// GLOBAL: LEGOBATMAN 0x009cd984
i16 g_unk009cd984 = 0;
// GLOBAL: LEGOBATMAN 0x009cd988
i16 g_unk009cd988 = 0;
// GLOBAL: LEGOBATMAN 0x009cd98c
i16 g_unk009cd98c = 0;
// GLOBAL: LEGOBATMAN 0x009cd990
i16 g_unk009cd990 = 0;
// GLOBAL: LEGOBATMAN 0x009cd994
i16 g_unk009cd994 = 0;
// GLOBAL: LEGOBATMAN 0x009cd998
i16 g_unk009cd998 = 0;
// GLOBAL: LEGOBATMAN 0x009cd99c
i16 g_unk009cd99c = 0;
// GLOBAL: LEGOBATMAN 0x009cd9a0
i16 g_unk009cd9a0 = 0;
// GLOBAL: LEGOBATMAN 0x009cd9a4
i16 g_unk009cd9a4 = 0;
// GLOBAL: LEGOBATMAN 0x009cd9a8
i16 g_unk009cd9a8 = 0;
// GLOBAL: LEGOBATMAN 0x009cd9ac
i16 g_unk009cd9ac = 0;
// GLOBAL: LEGOBATMAN 0x009cd9b0
i16 g_unk009cd9b0 = 0;
// GLOBAL: LEGOBATMAN 0x009cd9b4
i16 g_unk009cd9b4 = 0;
// GLOBAL: LEGOBATMAN 0x009cd9b8
i16 g_unk009cd9b8 = 0;
// GLOBAL: LEGOBATMAN 0x009cd9bc
i16 g_unk009cd9bc = 0;
// GLOBAL: LEGOBATMAN 0x009cd9c0
i16 g_unk009cd9c0 = 0;
// GLOBAL: LEGOBATMAN 0x009cd9c4
i16 g_unk009cd9c4 = 0;
// GLOBAL: LEGOBATMAN 0x009cd9c8
i16 g_unk009cd9c8 = 0;
// GLOBAL: LEGOBATMAN 0x009cd9cc
i16 g_unk009cd9cc = 0;
// GLOBAL: LEGOBATMAN 0x009cd9d0
i16 g_unk009cd9d0 = 0;
// GLOBAL: LEGOBATMAN 0x009cd9d4
i16 g_unk009cd9d4 = 0;
// The text id of each cheat's menu name.
// GLOBAL: LEGOBATMAN 0x009cd9d8
i16 g_unk009cd9d8 = 0;
// GLOBAL: LEGOBATMAN 0x009cd9dc
i16 g_unk009cd9dc = 0;
// GLOBAL: LEGOBATMAN 0x009cd9e0
i16 g_unk009cd9e0 = 0;
// GLOBAL: LEGOBATMAN 0x009cd9e4
i16 g_unk009cd9e4 = 0;
// GLOBAL: LEGOBATMAN 0x009cd9e8
i16 g_unk009cd9e8 = 0;
// GLOBAL: LEGOBATMAN 0x009cd9ec
i16 g_unk009cd9ec = 0;
// GLOBAL: LEGOBATMAN 0x009cd9f0
i16 g_unk009cd9f0 = 0;
// GLOBAL: LEGOBATMAN 0x009cd9f4
i16 g_unk009cd9f4 = 0;
// GLOBAL: LEGOBATMAN 0x009cd9f8
i16 g_unk009cd9f8 = 0;
// GLOBAL: LEGOBATMAN 0x009cd9fc
i16 g_unk009cd9fc = 0;
// GLOBAL: LEGOBATMAN 0x009cda00
i16 g_unk009cda00 = 0;
// GLOBAL: LEGOBATMAN 0x009cda04
i16 g_unk009cda04 = 0;
// GLOBAL: LEGOBATMAN 0x009cda08
i16 g_unk009cda08 = 0;
// GLOBAL: LEGOBATMAN 0x009cda0c
i16 g_unk009cda0c = 0;
// GLOBAL: LEGOBATMAN 0x009cda10
i16 g_unk009cda10 = 0;
// GLOBAL: LEGOBATMAN 0x009cda14
i16 g_unk009cda14 = 0;
// GLOBAL: LEGOBATMAN 0x009cda18
i16 g_unk009cda18 = 0;
// GLOBAL: LEGOBATMAN 0x009cda1c
i16 g_unk009cda1c = 0;
// GLOBAL: LEGOBATMAN 0x009cda20
i16 g_unk009cda20 = 0;
// GLOBAL: LEGOBATMAN 0x009cda24
i16 g_unk009cda24 = 0;
// GLOBAL: LEGOBATMAN 0x009cda28
i16 g_unk009cda28 = 0;
// GLOBAL: LEGOBATMAN 0x009cda2c
i16 g_unk009cda2c = 0;
// GLOBAL: LEGOBATMAN 0x009cda30
i16 g_unk009cda30 = 0;
// GLOBAL: LEGOBATMAN 0x009cda34
i16 g_unk009cda34 = 0;
// GLOBAL: LEGOBATMAN 0x009cda38
i16 g_unk009cda38 = 0;
// GLOBAL: LEGOBATMAN 0x009cda3c
i16 g_unk009cda3c = 0;
// GLOBAL: LEGOBATMAN 0x009cda40
i16 g_unk009cda40 = 0;
// GLOBAL: LEGOBATMAN 0x009cda44
i16 g_unk009cda44 = 0;
// GLOBAL: LEGOBATMAN 0x009cda48
i16 g_unk009cda48 = 0;
// GLOBAL: LEGOBATMAN 0x009cda4c
i16 g_unk009cda4c = 0;
// GLOBAL: LEGOBATMAN 0x009cda50
i16 g_unk009cda50 = 0;
// GLOBAL: LEGOBATMAN 0x009cda54
i16 g_unk009cda54 = 0;
// GLOBAL: LEGOBATMAN 0x009cda58
i16 g_unk009cda58 = 0;
// GLOBAL: LEGOBATMAN 0x009cda5c
i16 g_unk009cda5c = 0;
// GLOBAL: LEGOBATMAN 0x009cda60
i16 g_unk009cda60 = 0;
// GLOBAL: LEGOBATMAN 0x009cda64
i16 g_unk009cda64 = 0;
// GLOBAL: LEGOBATMAN 0x009cda68
i16 g_unk009cda68 = 0;
// GLOBAL: LEGOBATMAN 0x009cda6c
i16 g_unk009cda6c = 0;
// GLOBAL: LEGOBATMAN 0x009cda70
i16 g_unk009cda70 = 0;
// GLOBAL: LEGOBATMAN 0x009cda78
i16 g_unk009cda78 = 0;
// GLOBAL: LEGOBATMAN 0x009cda7c
i16 g_unk009cda7c = 0;
// GLOBAL: LEGOBATMAN 0x009cda80
i16 MissionMenuInstructionText = 0;
// GLOBAL: LEGOBATMAN 0x009cda84
i16 g_unk009cda84 = 0;
// GLOBAL: LEGOBATMAN 0x009cda88
i16 g_unk009cda88 = 0;
// GLOBAL: LEGOBATMAN 0x009cda8c
extern "C" extern "C" i16 g_unk009cda8c = 0;
// GLOBAL: LEGOBATMAN 0x009cda90
extern "C" extern "C" i16 g_unk009cda90 = 0;
// GLOBAL: LEGOBATMAN 0x009cda94
i16 g_unk009cda94 = 0;
// GLOBAL: LEGOBATMAN 0x009cda98
extern "C" extern "C" i16 g_unk009cda98 = 0;
// GLOBAL: LEGOBATMAN 0x009cda9c
i16 g_unk009cda9c = 0;
// GLOBAL: LEGOBATMAN 0x009cdaa0
i16 g_unk009cdaa0 = 0;
// GLOBAL: LEGOBATMAN 0x009cdaa4
i16 g_unk009cdaa4 = 0;
// GLOBAL: LEGOBATMAN 0x009cdaa8
i16 g_unk009cdaa8 = 0;
// GLOBAL: LEGOBATMAN 0x009cdaac
i16 g_unk009cdaac = 0;
// GLOBAL: LEGOBATMAN 0x009cdab0
i16 tOPT_EXTRA = 0;
// GLOBAL: LEGOBATMAN 0x009cdab4
i16 g_unk009cdab4 = 0;
// GLOBAL: LEGOBATMAN 0x009cdab8
i16 g_unk009cdab8 = 0;
// GLOBAL: LEGOBATMAN 0x009cdabc
i16 g_unk009cdabc = 0;
// GLOBAL: LEGOBATMAN 0x009cdac8
i16 g_unk009cdac8 = 0;
// GLOBAL: LEGOBATMAN 0x009cdacc
i16 g_unk009cdacc = 0;
// GLOBAL: LEGOBATMAN 0x009cdad0
i16 g_unk009cdad0 = 0;
// GLOBAL: LEGOBATMAN 0x009cdad4
i16 g_unk009cdad4 = 0;
// GLOBAL: LEGOBATMAN 0x009cdad8
i16 g_unk009cdad8 = 0;
// GLOBAL: LEGOBATMAN 0x009cdadc
i16 g_unk009cdadc = 0;
// GLOBAL: LEGOBATMAN 0x009cdae0
i16 g_unk009cdae0 = 0;
// GLOBAL: LEGOBATMAN 0x009cdae4
i16 g_unk009cdae4 = 0;
// GLOBAL: LEGOBATMAN 0x009cdae8
i16 g_unk009cdae8 = 0;
// GLOBAL: LEGOBATMAN 0x009cdaec
i16 g_unk009cdaec = 0;
// GLOBAL: LEGOBATMAN 0x009cdaf0
i16 g_unk009cdaf0 = 0;
// GLOBAL: LEGOBATMAN 0x009cdaf4
i16 g_unk009cdaf4 = 0;
// GLOBAL: LEGOBATMAN 0x009cdaf8
i16 g_unk009cdaf8 = 0;
// GLOBAL: LEGOBATMAN 0x009cdafc
i16 g_unk009cdafc = 0;
// GLOBAL: LEGOBATMAN 0x009cdb00
i16 g_unk009cdb00 = 0;
// GLOBAL: LEGOBATMAN 0x009cdb04
i16 g_unk009cdb04 = 0;
// GLOBAL: LEGOBATMAN 0x009cdb08
i16 g_unk009cdb08 = 0;
// GLOBAL: LEGOBATMAN 0x009cdb0c
i16 g_unk009cdb0c = 0;
// GLOBAL: LEGOBATMAN 0x009cdb10
i16 g_unk009cdb10 = 0;
// GLOBAL: LEGOBATMAN 0x009cdb14
i16 g_unk009cdb14 = 0;
// GLOBAL: LEGOBATMAN 0x009cdb18
i16 g_unk009cdb18 = 0;
// GLOBAL: LEGOBATMAN 0x009cdb1c
i16 g_unk009cdb1c = 0;
// GLOBAL: LEGOBATMAN 0x009cdb20
i16 g_unk009cdb20 = 0;
// GLOBAL: LEGOBATMAN 0x009cdb24
i16 g_unk009cdb24 = 0;
// GLOBAL: LEGOBATMAN 0x009cdb28
i16 g_unk009cdb28 = 0;
// GLOBAL: LEGOBATMAN 0x009cdb2c
i16 g_unk009cdb2c = 0;
// GLOBAL: LEGOBATMAN 0x009cdb30
i16 g_unk009cdb30 = 0;
// GLOBAL: LEGOBATMAN 0x009cdb34
i16 g_unk009cdb34 = 0;
// GLOBAL: LEGOBATMAN 0x009cdb38
i16 g_unk009cdb38 = 0;
// GLOBAL: LEGOBATMAN 0x009cdb3c
i16 g_unk009cdb3c = 0;
// GLOBAL: LEGOBATMAN 0x009cdb40
i16 g_unk009cdb40 = 0;
// GLOBAL: LEGOBATMAN 0x009cdb44
i16 g_unk009cdb44 = 0;
// GLOBAL: LEGOBATMAN 0x009cdb48
i16 g_unk009cdb48 = 0;
// GLOBAL: LEGOBATMAN 0x009cdb4c
i16 g_unk009cdb4c = 0;
// GLOBAL: LEGOBATMAN 0x009cdb50
i16 g_unk009cdb50 = 0;
// GLOBAL: LEGOBATMAN 0x009cdb54
i16 g_unk009cdb54 = 0;
// GLOBAL: LEGOBATMAN 0x009cdb58
i16 g_unk009cdb58 = 0;
// GLOBAL: LEGOBATMAN 0x009cdb5c
i16 g_unk009cdb5c = 0;
// GLOBAL: LEGOBATMAN 0x009cdb60
i16 g_unk009cdb60 = 0;
// GLOBAL: LEGOBATMAN 0x009cdb64
i16 g_unk009cdb64 = 0;
// GLOBAL: LEGOBATMAN 0x009cdb68
i16 g_unk009cdb68 = 0;
// GLOBAL: LEGOBATMAN 0x009cdb6c
i16 g_unk009cdb6c = 0;
// GLOBAL: LEGOBATMAN 0x009cdb70
i16 g_unk009cdb70 = 0;
// GLOBAL: LEGOBATMAN 0x009cdb74
i16 g_unk009cdb74 = 0;
// GLOBAL: LEGOBATMAN 0x009cdb78
i16 g_unk009cdb78 = 0;
// GLOBAL: LEGOBATMAN 0x009cdb7c
i16 g_unk009cdb7c = 0;
// GLOBAL: LEGOBATMAN 0x009cdb80
i16 g_unk009cdb80 = 0;
// GLOBAL: LEGOBATMAN 0x009cdb84
i16 g_unk009cdb84 = 0;
// GLOBAL: LEGOBATMAN 0x009cdb88
i16 g_unk009cdb88 = 0;
// GLOBAL: LEGOBATMAN 0x009cdb8c
i16 g_unk009cdb8c = 0;
// GLOBAL: LEGOBATMAN 0x009cdb90
i16 g_unk009cdb90 = 0;
// GLOBAL: LEGOBATMAN 0x009cdb94
i16 g_unk009cdb94 = 0;
// GLOBAL: LEGOBATMAN 0x009cdb98
i16 g_unk009cdb98 = 0;
// GLOBAL: LEGOBATMAN 0x009cdb9c
i16 g_unk009cdb9c = 0;
// GLOBAL: LEGOBATMAN 0x009cdba0
i16 g_unk009cdba0 = 0;
// GLOBAL: LEGOBATMAN 0x009cdba4
i16 g_unk009cdba4 = 0;
// GLOBAL: LEGOBATMAN 0x009cdba8
i16 g_unk009cdba8 = 0;
// GLOBAL: LEGOBATMAN 0x009cdbac
i16 g_unk009cdbac = 0;
// GLOBAL: LEGOBATMAN 0x009cdbb0
i16 g_unk009cdbb0 = 0;
// GLOBAL: LEGOBATMAN 0x009cdbb4
i16 g_unk009cdbb4 = 0;
// GLOBAL: LEGOBATMAN 0x009cdbb8
i16 g_unk009cdbb8 = 0;
// GLOBAL: LEGOBATMAN 0x009cdbbc
i16 g_unk009cdbbc = 0;
// GLOBAL: LEGOBATMAN 0x009cdbc0
i16 g_unk009cdbc0 = 0;
// GLOBAL: LEGOBATMAN 0x009cdbc4
i16 g_unk009cdbc4 = 0;
// GLOBAL: LEGOBATMAN 0x009cdbc8
i16 g_unk009cdbc8 = 0;
// GLOBAL: LEGOBATMAN 0x009cdbcc
i16 g_unk009cdbcc = 0;
// GLOBAL: LEGOBATMAN 0x009cdbd0
i16 g_unk009cdbd0 = 0;
// GLOBAL: LEGOBATMAN 0x009cdbd4
i16 g_unk009cdbd4 = 0;
// GLOBAL: LEGOBATMAN 0x009cdbd8
i16 g_unk009cdbd8 = 0;
// GLOBAL: LEGOBATMAN 0x009cdbdc
i16 g_unk009cdbdc = 0;
// GLOBAL: LEGOBATMAN 0x009cdbe0
i16 g_unk009cdbe0 = 0;
// GLOBAL: LEGOBATMAN 0x009cdbe4
i16 g_unk009cdbe4 = 0;
// GLOBAL: LEGOBATMAN 0x009cdbe8
i16 g_unk009cdbe8 = 0;
// GLOBAL: LEGOBATMAN 0x009cdbec
i16 g_unk009cdbec = 0;
// GLOBAL: LEGOBATMAN 0x009cdbf0
i16 g_unk009cdbf0 = 0;
// GLOBAL: LEGOBATMAN 0x009cdbf4
i16 g_unk009cdbf4 = 0;
// GLOBAL: LEGOBATMAN 0x009cdbf8
i16 g_unk009cdbf8 = 0;
// GLOBAL: LEGOBATMAN 0x009cdd08
u8 g_unk009cdd08[8] = {0};

int NuSpecialFind(struct nugscn_s *scene, struct nuhspecial_s *out, char *name,
                  i32 unused);

struct SpecialE {
  f32 f0, f1, f2, pad0c, f4, f5, f6, pad1c;
  i32 i20;
  f32 f24;
  i32 i28, i2c, i30, i34, i38;
  f32 f3c;
  i32 i40;
  char pad44[0xc];
};
// Mac: WorldMapInfo (0x554 bytes on both), constructed in WorldMapBase.
struct WorldMapInfo {
  char pad0[0x10];
  SpecialE e[16];
  char pad510[4];
  f32 f514, f518, f51c, f520, f524;
  f32 pointer_radius; // 0x528
  f32 f52c, f530, f534, f538, f53c, f540, f544;
  char pad548[0x554 - 0x548];
  WorldMapInfo();
};
extern f32 g_unk008515b0;

struct ClearView2 {
  i32 i0;
  char pad4[8];
  char a[0x22c];
  char pad238[0x258 - 0x238];
  char b[0x22c];
  i32 i484;
  void Clear();
};

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004f4340
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004f4400
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004f4420
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// FUNCTION: LEGOBATMAN 0x004f4450
i32 Unk_004f4450(i32 a, i32 b) { return b; }

// FUNCTION: LEGOBATMAN 0x004f4460
void Unk_004f4460(void) {}

// FUNCTION: LEGOBATMAN 0x004f4470
void ClearView2::Clear() {
  memset(b, 0, 0x22c);
  i0 = 0;
  i484 = 0;
  memset(a, 0, 0x22c);
}

struct Unk_004f44c0_s {
  u8 unk_00[0x10];
  char name[1]; // 0x10
  void SetName(const char *src);
};

// FUNCTION: LEGOBATMAN 0x004f44c0
void Unk_004f44c0_s::SetName(const char *src) { NuStrCpy(name, src); }

struct Unk_004f44e0_s {
  u8 unk_00[0x4];
  i32 field_04; // 0x4
  u8 unk_08[0x1c];
  i32 field_24; // 0x24
  Unk_004f44e0_s();
};

// FUNCTION: LEGOBATMAN 0x004f44e0
Unk_004f44e0_s::Unk_004f44e0_s() {
  field_04 = 0;
  field_24 = 0;
}

struct Unk_004f44f0_s {
  f32 v00[3]; // 0x00
  u8 pad0c[0x10 - 0x0c];
  f32 f10, f14, f18; // 0x10
  u8 pad1c[0x20 - 0x1c];
  i32 f20;           // 0x20
  f32 f24;           // 0x24
  i32 f28, f2c, f30; // 0x28
  i32 f34, f38;      // 0x34
  f32 f3c;           // 0x3c
  i32 f40;           // 0x40
  Unk_004f44f0_s();
};

// FUNCTION: LEGOBATMAN 0x004f44f0
Unk_004f44f0_s::Unk_004f44f0_s() {
  v00[0] = v00[1] = v00[2] = 0.0f;
  f20 = 0;
  f18 = 0.0f;
  f28 = 0;
  f14 = 0.0f;
  f2c = -1;
  f10 = 0.0f;
  f30 = 0;
  f34 = 0;
  f24 = 20.0f;
  f38 = -1;
  f3c = 1.0f;
  f40 = 0;
}

// FUNCTION: LEGOBATMAN 0x004f4540
WorldMapInfo::WorldMapInfo() {
  f32 zero = 0.0f;
  f32 twenty = 20.0f;
  f32 one = 1.0f;
  SpecialE *p = e;
  i32 i = 15;
  do {
    p->i20 = 0;
    p->f2 = zero;
    p->i28 = 0;
    p->f1 = zero;
    p->i2c = -1;
    p->f0 = zero;
    p->i30 = 0;
    p->f6 = zero;
    p->i34 = 0;
    p->f5 = zero;
    p->i38 = -1;
    p->f4 = zero;
    p->i40 = 0;
    p->f24 = twenty;
    p->f3c = one;
    p++;
  } while (--i >= 0);
  f518 = 0.4f;
  f51c = 0.5f;
  f520 = 0.6f;
  f524 = 0.75f;
  f514 = one;
  pointer_radius = g_unk00944260;
  f52c = 1.6f;
  f530 = one;
  f540 = one;
  f534 = zero;
  f538 = zero;
  f53c = zero;
  f544 = zero;
}

// FUNCTION: LEGOBATMAN 0x004f4650
void ClearSpecialSlots(void) {
  g_unk009ccee0[0].v[0] = 0;
  g_unk009ccee0[0].v[1] = 0;
  g_unk009ccee0[0].v[2] = 0;
  g_unk009ccee0[1].v[0] = 0;
  g_unk009ccee0[1].v[1] = 0;
  g_unk009ccee0[1].v[2] = 0;
}
extern "C" nugscn_s *NuGScnRead(variptr_u *buf, variptr_u buf_end, char *path);

// FUNCTION: LEGOBATMAN 0x004f4680
i32 FUN_004f4680(u32 *p, i32 a) {
  *p = (*p + 3) & ~3;
  void *s = NuGScnRead((variptr_u *)p, *(variptr_u *)&a, g_unk0094409c);
  g_unk009ccedc = s;
  return s != 0;
}

// FUNCTION: LEGOBATMAN 0x004f46c0
void FindSpecialSlots(void) {
  SpecialSlot *out = g_unk009ccee0;
  i32 name = (i32)g_unk009440e8;
  for (; name < (i32)g_unk009440e8 + 0x40; name += 0x20, out++) {
    memset(out, 0, sizeof(*out));
    if (g_unk009ccedc != 0) {
      NuSpecialFind((struct nugscn_s *)g_unk009ccedc,
                    (struct nuhspecial_s *)out, (char *)name, 1);
    }
  }
}

struct HintMtx {
  f32 m[4][4];
};
int NuSpecialExistsFn(struct nuhspecial_s *sp);
void NuMtxSetScale(numtx_s *m, nuvec_s *s);
void NuMtxRotateX(numtx_s *m, i32 a);
void NuMtxRotateY(numtx_s *m, i32 a);
void NuMtxRotateZ(numtx_s *m, i32 a);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
struct nuhspecial_s;
struct numtx_s;
extern i32 DrawPanel3DObjectMtxNoAlpha(nuhspecial_s *sp, numtx_s *m);
extern void FUN_0063e140(f32 v);
// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;
// GLOBAL: LEGOBATMAN 0x009cca74
extern f32 PANEL3DMULX;
// GLOBAL: LEGOBATMAN 0x009ccac4
extern f32 PANEL3DMULY;

// FUNCTION: LEGOBATMAN 0x004f4720
void FUN_004f4720(f32 t, f32 p) {
  HintMtx m;
  nuvec_s v;
  i32 i;
  if (p == 0.0f || p >= g_unk0094413c + g_unk00944140 || g_unk009ccedc == 0) {
    return;
  }
  NuVecRotateX(&v, &v001, g_unk00944134);
  NuVecRotateY(&v, &v, g_unk00944138);
  FUN_0063e140(g_unk00944144);
  for (i = 0; i < 2; i++) {
    if (NuSpecialExistsFn((nuhspecial_s *)&g_unk009ccee0[i])) {
      NuMtxSetScale((numtx_s *)&m, &g_unk009440dc);
      if (i == 1) {
        NuMtxRotateZ((numtx_s *)&m,
                     (u16)(i32)((f64)NuFmod(t, 0.3f) / (f64)0.3f * 65536.0));
      }
      NuMtxRotateZ((numtx_s *)&m,
                   (i32)(NuSinApprox((u16)(i32)((f64)NuFmod(t, 3.321f) /
                                                (f64)3.321f * 65536.0)) *
                         1638.0));
      if (p < g_unk0094413c) {
        f32 r = p / g_unk0094413c;
        f32 s = 1.0f - NuSinApprox((i32)(r * 16384.0));
        NuMtxRotateZ((numtx_s *)&m, (i32)(-s * 65536.0));
      } else if (p > g_unk0094413c) {
        f32 r = (p - g_unk0094413c) /
                ((g_unk00944140 + g_unk0094413c) - g_unk0094413c);
        f32 s = 1.0f - NuSinApprox(0x4000 - (i32)(r * -16384.0));
        NuMtxRotateZ((numtx_s *)&m, (i32)(-s * 49152.0));
      }
      NuMtxRotateX((numtx_s *)&m,
                   (i32)(NuSinApprox((u16)(i32)((f64)NuFmod(t, 2.888f) /
                                                (f64)2.888f * 65536.0)) *
                         1092.0));
      NuMtxRotateY((numtx_s *)&m,
                   (i32)(NuSinApprox((u16)(i32)((f64)NuFmod(t, 4.123f) /
                                                (f64)4.123f * 65536.0)) *
                         546.0));
      NuMtxRotateX((numtx_s *)&m, g_unk00944134);
      NuMtxRotateY((numtx_s *)&m, g_unk00944138);
      NuMtxTranslate((numtx_s *)&m, &g_unk00944128);
      m.m[3][0] += NuSinApprox((u16)(i32)((f64)NuFmod(t, 4.321f) / (f64)4.321f *
                                          65536.0)) *
                   0.025f;
      m.m[3][1] += NuSinApprox((u16)(i32)((f64)NuFmod(t, 4.999f) / (f64)4.999f *
                                          65536.0)) *
                   0.025f;
      m.m[3][2] += NuSinApprox((u16)(i32)((f64)NuFmod(t, 8.662f) / (f64)8.662f *
                                          65536.0)) *
                   0.025f;
      f32 s;
      if (p < g_unk0094413c) {
        f32 r = p / g_unk0094413c;
        s = 1.0f - NuSinApprox((i32)(r * 16384.0));
        m.m[3][0] = m.m[3][0] - s;
        s = (f32)(s * 3.0);
        m.m[3][0] -= v.x * s;
        m.m[3][1] -= v.y * s;
        m.m[3][2] -= v.z * s;
      } else if (p > g_unk0094413c) {
        f32 r = (p - g_unk0094413c) /
                ((g_unk00944140 + g_unk0094413c) - g_unk0094413c);
        f32 q = 1.0f - NuSinApprox(0x4000 - (i32)(r * -16384.0));
        s = q + q;
        m.m[3][0] += v.x * s;
        m.m[3][1] += v.y * s;
        m.m[3][2] += v.z * s;
      }
      m.m[3][0] *= PANEL3DMULX;
      m.m[3][1] *= PANEL3DMULY;
      DrawPanel3DObjectMtxNoAlpha((nuhspecial_s *)&g_unk009ccee0[i],
                                  (numtx_s *)&m);
    }
  }
}

struct SpecialMtx {
  u32 v[16];
};
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);

struct Unk4f4ea0Game {
  char pad0[0x10];
  u8 f10;
};
struct Unk4f4ea0Cam {
  char pad0[0x48];
  f32 f48;
};
struct GAMESAVE_s;
// GLOBAL: LEGOBATMAN 0x009c59cc
extern GAMESAVE_s *Game_;
struct nucamera_s;
extern nucamera_s *pNuCam;

struct nugscn_s;
extern void NuGScnRemove(nugscn_s *);

// FUNCTION: LEGOBATMAN 0x004f4e40
void FUN_004f4e40() {
  if (g_unk009ccedc != 0) {
    NuGScnRemove((nugscn_s *)g_unk009ccedc);
    g_unk009ccedc = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x004f4e70
f32 Unk_004f4e70(f32 a) {
  f32 total = g_unk00944148 + (g_unk00944148 + a) + g_unk0094414c;
  return total;
}

// FUNCTION: LEGOBATMAN 0x004f4ea0
static void FUN_004f4ea0() {
  if (((Unk4f4ea0Game *)Game_)->f10 != 0) {
    f32 r;
    switch (g_PCSettings.widescreen) {
    case 1:
      r = 16.0f / 9.0f;
      break;
    case 2:
      r = 1.6f;
      break;
    case 3:
      r = g_d3dCoreGrab.aspect2;
      break;
    case 0:
      r = 4.0f / 3.0f;
      break;
    default:
      r = 4.0f / 3.0f;
      break;
    }
    ((Unk4f4ea0Cam *)pNuCam)->f48 = 1.0f / r;
  } else {
    ((Unk4f4ea0Cam *)pNuCam)->f48 = 0.75f;
  }
}

struct Unk4f5000Tbl {
  char pad0[8];
  const char *name;
  int pad0c;
};
struct BatIdentChar;
void Unk_004f4330(char *name);

struct Unk4f5000Ent {
  char pad0[0x40];
  char *name; // 0x40
  char pad44[0x50 - 0x44];
  Unk4f5000Tbl *tbl; // 0x50
  i32 f54;
  char pad58[0x5c - 0x58];
  u8 f5c;
  char pad5d;
  u8 f5e;
  char pad5f;
  u8 f60;
  char pad61[0x64 - 0x61];
};
struct Unk4f5000List {
  Unk4f5000Ent *base;
  u16 count;
};
struct Unk4f5000Obj {
  char pad0[0x18];
  Unk4f5000List *list;
  i32 *p1c;
};

// FUNCTION: LEGOBATMAN 0x004f4f40
static Unk4f5000Tbl *Unk4f5000Find(const char *name) {
  for (i32 j = 0; j < 4; j++) {
    if (NuStrICmp(name, ((Unk4f5000Tbl *)g_slots944158)[j].name) == 0)
      return &((Unk4f5000Tbl *)g_slots944158)[j];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f4fa0
static void Unk4f5000Init(Unk4f5000Obj *obj, Unk4f5000Ent *e) {
  e->f5c |= 2;
  e->tbl = Unk4f5000Find(e->name);
  if (e->tbl == 0)
    Unk_004f4330(e->name);
  i32 *pp = obj->p1c;
  if (e->f5e != 0 && e->f54 < 0xff) {
    e->f60 = (u8)e->f54;
    e->f54 = e->f54 * 0x64 + *pp;
  } else {
    e->f60 = 0xff;
  }
}

// FUNCTION: LEGOBATMAN 0x004f5000
static void Unk4f5000(Unk4f5000Obj *obj) {
  Unk4f5000List *list = obj->list;
  for (i32 i = 0; i < list->count; i++) {
    Unk4f5000Init(obj, &list->base[i]);
  }
}
// GLOBAL: LEGOBATMAN 0x00a95fe4
extern f32 g_unk00a95fe4;
void *FUN_006ce9a0(char *name, variptr_u *p, variptr_u *end, i32 flag);
struct NUHGOBJ_EVAL *NuGHGRead(char *path, variptr_u *buf_, variptr_u end);
void NuGCutSceneFixUp(void *asset, void *gscene, void *extra_scene, i32 page);
struct instnugcutscene_s *FUN_006ceef0(void *asset, i32 a, i32 b, char *name,
                                       VARIPTR *buffer, i32 c, i32 d);
void *rtlLoadSet(const char *name, variptr_u *p, void *end);
struct BURN_SET *edrtlBurnoutLoad(char *filename, VARIPTR *buffer,
                                  i32 unused_end);

struct ShModel {
  char pad0[0x168];
  i32 c168;
  char pad16c[0x24];
  i32 c190;
};
struct ShSrc {
  ShModel *model;
  i32 pad4, pad8;
  u32 mask;
};
struct ShEntry {
  ShSrc *src;
  i32 pad4, pad8;
  f32 t;
  i32 pad10, pad14;
};
struct ShRec {
  char pad0[0x48];
  void *anim;
  void *shadow;
  char pad50[0xc];
  u8 f5c;
};
struct ShBase {
  char pad0[0x18];
  char *base;
};
struct ShQ {
  char pad0[0x18];
  i32 *recs;
  char pad1c[0x25];
  u8 f41;
};
struct ShOwner {
  char pad0[0x18];
  f32 mtx[16];
  char pad58[0];
};
struct ShObj {
  char pad0[0x18];
  char mtx[0x40];
  ShQ *q;
  char pad5c[0x2c];
  u8 f88;
  char pad89[0x1b];
  ShEntry **entries;
};
void NuGCutCharAnimProcess(struct cut_load_character_s *character, f32 frame,
                           NUMTX *matrix, i32 *visible, u32 *animation_index,
                           f32 *animation_rate, f32 *blend_time,
                           f32 *start_frame, i32 *layer_mask);
struct NUHGOBJ_EVAL;
extern void NuHGobjEval(NUHGOBJ_EVAL *model, i32 a, void *b, numtx_s *buf);
void NuHGobjEvalAnim2(NUHGOBJ_EVAL *object, struct ANI3_HEADER *animation,
                      f32 time, i32 override_count,
                      NUHGOBJ_JOINT_OVERRIDE *overrides, NUMTX *matrices);
void **NuHGobjEvalDwaBlend(i32 count, i16 *indices, struct DwaAnim *animation,
                           f32 frame);
extern void EnableShadowMapRendering(i32 enable);
extern void ResetShadowMapRendering(void);
extern void FUN_0063e330(void *c, f32 f, void *a, void *buf);
extern void SetUnk029f400c(u8 a, u8 b);
i32 NuHGobjRndrMtxDwa(NUHGOBJ_EVAL *model, NUMTX *world, i32 render_count,
                      i16 *render_indices, NUMTX *joints,
                      struct DWA_WEIGHT_BLOCK **weights_, i32 flags);

// FUNCTION: LEGOBATMAN 0x004f5110
static __declspec(noinline) i32 FUN_004f5110(ShModel *model, u16 *list,
                                             u32 mask) {
  i32 count = 0;
  u32 bit = 1;
  for (i32 i = 0; i < 32 && model->c190 > i; i++) {
    if ((mask & bit) != 0) {
      *list++ = (u16)i;
      ++count;
    }
    bit <<= 1;
  }
  return count;
}

// Keeps FUN_004f5110 alive and static until its caller is known.
i32 Unk_InlineUser_004f5110(u16 *list, u32 mask, ShModel *model) {
  return FUN_004f5110(model, list, mask);
}

// FUNCTION: LEGOBATMAN 0x004f5150
static void Unk_004f5150(i32 idx, ShObj *obj, f32 t) {
  u16 list[32];
  f32 c1044[0x400]; // 64 matrices
  f32 mtx[16];
  i32 m1088, m108c, m1090;
  i32 flag;
  f32 scale = 1.0f;
  u32 mask = 0xffffffff;
  ShEntry *ent = &(*obj->entries)[idx];
  ShSrc *src = ent->src;
  if (src != 0) {
    ShQ *q = obj->q;
    ShRec *rec = (ShRec *)((char *)*q->recs + idx * 100);
    ShModel *model = src->model;
    if (model != 0) {
      NuGCutCharAnimProcess((struct cut_load_character_s *)rec, t,
                            (numtx_s *)mtx, &flag, (u32 *)&m1088, (f32 *)&m108c,
                            (f32 *)&m1090, &scale, (i32 *)&mask);
      if (flag != 0) {
        if (mask == 0xffffffff) {
          mask = src->mask;
        }
        i32 count = 0;
        u16 *p = list;
        u32 bit = 1;
        for (i32 i = 0; i < 32 && model->c190 > i; i++) {
          if ((mask & bit) != 0) {
            *p++ = (u16)i;
            ++count;
          }
          bit <<= 1;
        }
        if (count >= 1) {
          void *shadow;
          ent->t = t;
          void *anim = rec->anim;
          void *data = rec->shadow;
          if (anim != 0) {
            NuHGobjEvalAnim2((NUHGOBJ_EVAL *)model, (struct ANI3_HEADER *)anim,
                             t, 0, 0, (numtx_s *)c1044);
          } else {
            NuHGobjEval((NUHGOBJ_EVAL *)model, 0, 0, (numtx_s *)c1044);
          }
          if (data != 0) {
            shadow = (void *)NuHGobjEvalDwaBlend(
                count, (i16 *)list, (struct DwaAnim *)data, ent->t);
          } else {
            shadow = 0;
          }
          EnableShadowMapRendering(0);
          FUN_0063e330(&mtx[12], 1.0f, g_unk009ccefc, 0);
          if (model->c168 > 1) {
            SetUnk029f400c(q->f41, 1);
          }
          if ((obj->f88 & 0x80) != 0) {
            NuMtxMul((numtx_s *)mtx, (numtx_s *)mtx, (numtx_s *)obj->mtx);
          }
          NuHGobjRndrMtxDwa((NUHGOBJ_EVAL *)model, (numtx_s *)mtx, count,
                            (i16 *)list, (numtx_s *)c1044,
                            (struct DWA_WEIGHT_BLOCK **)shadow, rec->f5c & 8);
          ResetShadowMapRendering();
        }
      }
    }
  }
}

void GCutsceneSetCallback_ad7590(void (*)(i32, struct GCutscene *, f32,
                                          void *));
void GCutsceneSetCallback_ad7598(void (*)(void *));
void GCutsceneSetCallback_ad759c(void (*)(void *));
void GCutsceneSetCallback_ad75a4(void (*)(void *));
void GCutsceneSetCallback_ad75a8(void (*)(void *));
void GCutsceneSetCallback_ad75b4(void (*)(void *));
struct cut_load_character_s;
struct CutEvalCharacterInstance;
extern void CutScene_CreateCharacterInstance(cut_load_character_s *,
                                             CutEvalCharacterInstance *);
struct CutResetInstance;
extern void CutScene_ResetCharacters(CutResetInstance *);

// FUNCTION: LEGOBATMAN 0x004f53f0
static void FUN_004f53f0(void) {
  GCutsceneSetCallback_ad7590(
      (void (*)(i32, struct GCutscene *, f32, void *))((void *)Unk_004f5150));
  GCutsceneSetCallback_ad759c((void (*)(void *))((void *)Unk4f5000));
  GCutsceneSetCallback_ad75a8(
      (void (*)(void *))((void *)CutScene_CreateCharacterInstance));
  GCutsceneSetCallback_ad75a4(
      (void (*)(void *))((void *)CutScene_ResetCharacters));
  GCutsceneSetCallback_ad7598(0);
  GCutsceneSetCallback_ad75b4(0);
}

static __inline void *AsPtr_004f5440(i32 x) { return (void *)x; }
// FUNCTION: LEGOBATMAN 0x004f5440
static void LoadPermData(u32 *p, i32 end) {
  char buf[0x80];
  if (g_unk00944150 != 0) {
    g_unk009cd0b8 = 1;
    *p = (*p + 3) & ~3;
    BatIdent.cutscene = FUN_006ce9a0("cut\\ident\\batident.cu2", (variptr_u *)p,
                                     (variptr_u *)&end, 0);
    if (BatIdent.cutscene == 0) {
      g_unk00944150 = 0;
    } else {
      g_unk009cd0b8 = 2;
      for (i32 i = 0; i < 4; i++) {
        BatIdentChar *c = &((BatIdentChar *)g_slots944158)[i];
        *p = (*p + 3) & ~3;
        NuStrCpy(buf, "chars\\");
        NuStrCat(buf, c->dir);
        NuStrCat(buf, "\\");
        NuStrCat(buf, c->file);
        NuStrCat(buf, ".ghg");
        c->result = ((void *(*)(char *, u32 *, void *))NuGHGRead)(
            buf, p, AsPtr_004f5440(end));
      }
      g_unk009cd0b8 = 3;
      *p = (*p + 3) & ~3;
      void *scn = NuGScnRead((variptr_u *)p, *(variptr_u *)&end,
                             "levels\\ttbatident\\ttbatident\\ttbatident.gsc");
      g_unk009ccef8 = scn;
      NuGCutSceneFixUp(BatIdent.cutscene, scn, 0, -1);
      BatIdent.instance = ((void *(*)(void *, int, int, const char *, u32 *,
                                      int, int))FUN_006ceef0)(
          BatIdent.cutscene, 0, 0, "ttbatident", p, 0, 0);
      if (BatIdent.instance == 0) {
        g_unk00944150 = 0;
      } else {
        g_unk009cd0b8 = 4;
        g_unk009ccefc =
            rtlLoadSet("levels\\ttbatident\\ttbatident\\ttbatident.rtl",
                       (variptr_u *)p, AsPtr_004f5440(end));
        g_unk009ccf00 =
            ((void *(*)(const char *, u32 *, void *))edrtlBurnoutLoad)(
                "levels\\ttbatident\\ttbatident\\ttbatident.bur", p,
                AsPtr_004f5440(end));
        BatIdent.fades[0][0] = 775.0f;
        BatIdent.fades[0][1] = 790.0f;
        BatIdent.fade_types[0] = 0;
        BatIdent.fade_types[1] = 0;
        BatIdent.fades[0][2] = 800.0f;
        g_unk009cd0b8 = 5;
        BatIdent.fades[0][3] = 815.0f;
        BatIdent.fades[1][0] = 0.0f;
        BatIdent.fades[1][1] = 0.0f;
        BatIdent.fades[1][2] = 0.0f;
        BatIdent.fades[1][3] = 0.0f;
        BatIdent.fps = 30.0f;
        *(f32 *)((char *)BatIdent.instance + 0x98) = g_unk00a95fe4 * 30.0;
        *(u32 *)((char *)BatIdent.instance + 0x88) &= ~8u;
        BatIdent.unknown_5c = 0.0f;
        BatIdent.time = 0.0f;
        BatIdent.music_track = -1;
        g_unk00ad7555 = 0;
      }
    }
  }
  if (g_unk00944150 == 0) {
    g_unk009cd0bc = 999.999f;
  }
}
extern f32 g_unk00944148, g_unk0094414c;
extern i32 g_unk00a28b4c;
// GLOBAL: LEGOBATMAN 0x00a28b50
extern i32 NOMUSIC;
extern f32 FRAMETIME;
void Unk_006cf0c0(struct instnugcutscene_s *cutscene);
void instNuGCutSceneStart(struct instnugcutscene_s *instance);
extern void rtlFrameUpdate(f32 frame_time);
extern void NuGScnUpdate(void *scene, f32 t);
extern void FUN_006d1e40(i32 a, i32 b, f32 c);
extern i32 instNuGCutSceneIsFinished(void *cutscene);
void FUN_006d1200(struct CutEndInst_s *inst);

// FUNCTION: LEGOBATMAN 0x004f5740
static void Unk_004f5740(f32 a, f32 b) {
  f32 p;
  if (g_unk00944150 == 0) {
    return;
  }
  if (g_unk009cd0b8 == 5 && g_unk009cced8 != 0 &&
      a >= (p = g_unk00944148 + 5.0 + g_unk00944148 + g_unk0094414c) &&
      b >= (p = g_unk00944148 + 4.0 + g_unk00944148 + g_unk0094414c)) {
    Unk_006cf0c0((struct instnugcutscene_s *)BatIdent.instance);
    instNuGCutSceneStart((struct instnugcutscene_s *)BatIdent.instance);
    g_unk009cd0b8 = 6;
    if (g_unk00944154 != 0) {
      BatIdent.music_track = music_man.GetTrackHandle(0x10, g_unk00944154);
    } else {
      BatIdent.music_track = -1;
    }
    if (g_unk00a28b4c == 0 && NOMUSIC == 0 && BatIdent.music_track != -1 &&
        music_man.SelectTrackByHandle(0x10, BatIdent.music_track) != 0 &&
        music_man.PlayTrack(0x10, 0) == 1) {
      music_man.SetFader(1.0f, 0.0f);
      *(f32 *)((char *)BatIdent.instance + 0x98) = 0.0f;
      g_unk009ccf04 = 1;
    } else {
      g_unk009ccf04 = 0;
    }
  }
  if (g_unk009cd0b8 == 6) {
    rtlFrameUpdate(FRAMETIME);
    BatIdent.time = BatIdent.time + FRAMETIME;
    if (g_unk009ccf04 != 0 && music_man.GetStatus(0x10, 0) != 4 &&
        BatIdent.time < 3.0f) {
      *(f32 *)((char *)BatIdent.instance + 0x98) = 0.0f;
    } else {
      g_unk009ccf04 = 0;
      *(f32 *)((char *)BatIdent.instance + 0x98) = BatIdent.fps * FRAMETIME;
    }
    if (g_unk009ccef8 != 0) {
      NuGScnUpdate(g_unk009ccef8, FRAMETIME * 60.0);
    }
    FUN_006d1e40(0, 0, 1.0f);
    if (instNuGCutSceneIsFinished(BatIdent.instance) != 0) {
      g_unk009cd0b8 = 7;
    } else if (BatIdent.time >= g_unk00944198) {
      g_unk009cd0b4 = g_unk009cd0b4 + FRAMETIME;
      if ((GamePad[0].buttons_pressed & g_unk0095f750) != 0 ||
          (GamePad[1].buttons_pressed & g_unk0095f750) != 0) {
        FUN_006d1200((struct CutEndInst_s *)BatIdent.instance);
        g_unk009cd0b8 = 7;
        music_man.StopAll(0);
        if (g_unk00944098 == 0) {
          g_unk0094419c = 0.0f;
        }
      }
    }
  }
  if (g_unk009cd0b8 == 7) {
    g_unk009cd0bc = g_unk009cd0bc + FRAMETIME;
  }
  if (g_unk0094419c >= 0.0f) {
    g_unk0094419c = g_unk0094419c + FRAMETIME;
  }
}

struct Cam4f5ae0 {
  u32 m[16];
  f32 f40;
  f32 pad44, pad48;
  f32 f4c, f50;
};
extern numtx_s g_unk00ad7490;
extern u8 g_unk00ad7555;
extern f32 g_unk00ad755c;
extern numtl_s *g_unk00a97cf0;
extern f32 NuCameraFocalLenToFOV(f32 focal_length);
void NuCameraSet(i32 a);
extern void FUN_0063e140(f32 v);
extern void NuGCutSceneSysRender(i32 a);
extern void FUN_006f04f0(nugscn_s *p);
extern void FUN_0061ce10(void *p);
void NuRndrRect2di(i32 x, i32 y, i32 w, i32 h, u32 colour, void *material);

struct F90View {
  char pad[0x90];
  f32 f90;
};
struct F8View {
  char pad[8];
  f32 f8;
};
// FUNCTION: LEGOBATMAN 0x004f5ae0
static void Unk_004f5ae0(void) {
  if (g_unk00944150 != 0 && g_unk009cd0b8 == 6 && g_unk00ad7555 != 0) {
    *(SpecialMtx *)((Unk4f4ea0Cam *)pNuCam) = (*(SpecialMtx *)&g_unk00ad7490);
    if (g_unk00ad755c > 0.0f) {
      ((Cam4f5ae0 *)pNuCam)->f40 = NuCameraFocalLenToFOV(g_unk00ad755c);
      if (((Unk4f4ea0Game *)Game_)->f10 != 0) {
        ((Cam4f5ae0 *)pNuCam)->f40 = ((Cam4f5ae0 *)pNuCam)->f40 * 0.75;
      }
    } else {
      ((Cam4f5ae0 *)pNuCam)->f40 = 0.75f;
    }
    FUN_004f4ea0();
    ((Cam4f5ae0 *)pNuCam)->f4c = 0.01f;
    ((Cam4f5ae0 *)pNuCam)->f50 = 2000.0f;
    NuCameraSet((i32)((Unk4f4ea0Cam *)pNuCam));
    FUN_0063e140(1.0f);
    NuGCutSceneSysRender(0);
    if (g_unk009ccef8 != 0) {
      FUN_0063e140(1.0f);
      FUN_006f04f0((nugscn_s *)g_unk009ccef8);
    }
    f32 lim = 30.0;
    if (((F90View *)BatIdent.instance)->f90 < 30.0) {
      ((void (*)(i32, i32, i32, i32, u32, i32))NuRndrRect2di)(
          0, 0, 0x2800, 0xe00,
          (u32)((1.0 - (((F90View *)BatIdent.instance)->f90 - 1.0) / 29.0) *
                128.0)
              << 24,
          (i32)g_unk00a97cf0);
    } else {
      f32 e = ((F8View *)BatIdent.cutscene)->f8 - lim;
      if (((F90View *)BatIdent.instance)->f90 > e) {
        ((void (*)(i32, i32, i32, i32, u32, i32))NuRndrRect2di)(
            0, 0, 0x2800, 0xe00,
            (u32)(((((F90View *)BatIdent.instance)->f90 - e) / lim) * 128.0)
                << 24,
            (i32)g_unk00a97cf0);
      } else {
        FUN_0061ce10(&BatIdent);
      }
    }
  }
}

struct Slot944158 {
  void *p;
  char pad[12];
};
extern void NuHGobjDestroy(void *);

// FUNCTION: LEGOBATMAN 0x004f5d40
static void FUN_004f5d40() {
  Slot944158 *s = ((Slot944158 *)g_slots944158);
  do {
    if (s->p != 0)
      NuHGobjDestroy(s->p);
    s++;
  } while ((i32)s < (i32)(((Slot944158 *)g_slots944158) + 4));
  if (g_unk009ccef8 != 0) {
    NuGScnRemove((nugscn_s *)g_unk009ccef8);
    g_unk009ccef8 = 0;
  }
}
static void FUN_004f5d40();

extern i32 Text_Language;
extern i32 g_unk00a96070;
char *Text_GetLanguagePath(i32 language);

// FUNCTION: LEGOBATMAN 0x004f5d90
static void Legal_GetName(char *buf) {
  i32 flag = g_unk00a96070;
  NuStrCpy(buf, "legal");
  if (!flag && (Text_Language == 2 || Text_Language == 3)) {
    NuStrCat(buf, "_us");
  } else if (!flag && Text_Language == 5) {
    NuStrCat(buf, "_usfrench");
  } else if (!flag && Text_Language == 6) {
    NuStrCat(buf, "_usspanish");
  } else {
    NuStrCat(buf, "_");
    NuStrCat(buf, Text_GetLanguagePath(Text_Language));
  }
}

extern i32 NuLanguageGet(void);
// GLOBAL: LEGOBATMAN 0x00a958d8
extern variptr_u superbuffer_end;
// GLOBAL: LEGOBATMAN 0x00a958a0
extern VARIPTR permbuffer_base;

// FUNCTION: LEGOBATMAN 0x004f5e40
static void Unk_004f5e40(void) {
  char path[0x80];
  char name[0x40];
  u32 cur;
  i32 end;
  if (g_unk009cd0c0 == 0 && g_unk009cd0c4 == 0) {
    end = (*(i32 *)&superbuffer_end);
    cur = end - 0x400000;
    if (g_unk00944150 != 0) {
      cur = end - (end - (*(i32 *)&permbuffer_base)) / 2;
    }
    Text_Language = NuLanguageGet();
    Legal_GetName(name);
    NuStrCpy(path, "stuff\\legal\\");
    NuStrCat(path, "PC");
    NuStrCat(path, "\\");
    NuStrCat(path, name);
    NuStrFixExt(path, path, "gsc", 0x80);
    cur = (cur + 3) & ~3u;
    g_unk009cd0c0 = NuGScnRead((variptr_u *)&cur, *(variptr_u *)&end, path);
    NuStrCpy(path, "stuff\\legal\\");
    NuStrCat(path, "PC");
    NuStrCat(path, "\\");
    NuStrCat(path, g_unk00944058);
    NuStrCat(path, ".gsc");
    cur = (cur + 3) & ~3u;
    g_unk009cd0c8 = NuGScnRead((variptr_u *)&cur, *(variptr_u *)&end, path);
    cur = (cur + 3) & ~3u;
    g_unk009ccedc =
        NuGScnRead((variptr_u *)&cur, *(variptr_u *)&end, g_unk0094409c);
    if (g_unk009ccedc != 0) {
      FindSpecialSlots();
    } else {
      g_unk009cd0d8 = 999.999f;
    }
    g_unk009cd0c4 = 1;
    LoadPermData(&cur, end);
  }
}

// FUNCTION: LEGOBATMAN 0x004f6080
static int FUN_004f6080(SpecialMtx *mtx, SpecialSlot *out) {
  char name[0x40];
  memset(out, 0, sizeof(*out));
  if (g_unk009cd0c0 != 0) {
    Legal_GetName(name);
    if (NuSpecialFind((nugscn_s *)g_unk009cd0c0, (nuhspecial_s *)out, name,
                      1) != 0) {
      *mtx = *(SpecialMtx *)NuSpecialGetDrawMtx((nuhspecial_s *)out);
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f6130
static void FUN_004f6130() {
  if (g_unk009cd0c0 != 0) {
    NuGScnRemove((nugscn_s *)g_unk009cd0c0);
    g_unk009cd0c0 = 0;
  }
  if (g_unk009ccedc != 0) {
    NuGScnRemove((nugscn_s *)g_unk009ccedc);
    g_unk009ccedc = 0;
  }
  FUN_004f5d40();
}

// FUNCTION: LEGOBATMAN 0x004f6180
static int FindSpecialMtx_004f6180(SpecialSlot *out, SpecialMtx *mtx) {
  memset(out, 0, sizeof(*out));
  if (g_unk009cd0c8 != 0 &&
      NuSpecialFind((nugscn_s *)g_unk009cd0c8, (nuhspecial_s *)out,
                    g_unk00944078, 1) != 0) {
    *mtx = *(SpecialMtx *)NuSpecialGetDrawMtx((nuhspecial_s *)out);
    return 1;
  }
  return 0;
}

struct nugscn_s;
extern variptr_u permbuffer_ptr;
extern variptr_u permbuffer_end;

typedef union variptr_u VARIPTR;
union PartVariPtr;
struct RIPPLE_SET;
struct GizForceBoltSys;
struct AISYS_s;

struct numtl_s;
i32 rtlInitDynamic(VARIPTR *buffer, VARIPTR end, i32 max_lights);
void DebrisSetup(VARIPTR *buffer, VARIPTR buffer_end, char *texture_name,
                 i32 chunk_count, i32 key_count, i32 effect_count);
void Unk_SetGlobal_00560ba0(i32 v);
void Unk_SetGlobal_0055fe60(i32 v);
void edgraSetup(VARIPTR *buffer, VARIPTR *end, i32 clumps,
                i32 individual_clumps, i32 units_per_clump);
numtl_s *NuMtlCreateEx(i32 count, u32 plane);
void NuMtlUpdate(numtl_s *mtl);
extern "C" void NuLgtSetArcMat(i32 mat, f32 a, f32 b, f32 c, f32 d);
void FUN_006e6fc0();
void InitParts(i32 count, PartVariPtr *buffer, PartVariPtr end);
void FUN_00562be0(void);
int NuStrCpy(char *dst, const char *src);
int NuFileExists(char *name);
i32 edppLoadPage(char *path, i8 flag, struct NUGSCN_s *scene);
struct APIDEBRISSYS_s;
APIDEBRISSYS_s *InitGameDebris(variptr_u *cursor, variptr_u end, i32 count,
                               i32 flags, char **names, i32 page);
void FUN_005d8480(u32 *cursor, void *tex, char *path);
void FUN_005ff920(char *name, VARIPTR *buffer, void **tex);
void InitRipples(RIPPLE_SET **result, VARIPTR *buffer, VARIPTR *unused_end,
                 i32 count);
void FUN_00649e40(void *a, u32 *cursor, i32 *c);
void InitGrappleMtls(variptr_u *buffer, variptr_u *buffer_end);
void CharShadows_InitMaterial(variptr_u *buffer, variptr_u buffer_end);
i32 qrand(void);
void FUN_006ed4e0(u8 *random);
void CreateUsefulMaterials(void);
void edgraClumpsReset(void);
void EdResetPages(void);
void NuTexAnimProgSysInit(void);
i32 NuTexAnimProgReadCFG(char *path, VARIPTR *buffer, VARIPTR end);
void InitTexAnimScripts(char *dir, char *file, variptr_u *buffer,
                        variptr_u end);
void LoadThingsScene();
void FloorTarget_Init(char *name, f32 period, char *name2, f32 period2,
                      f32 cycle);
void FUN_00620950(char *path, void *buf, void *buf_end);
void BackDrop_Init(char *path, VARIPTR *buffer, VARIPTR *end);
extern "C" i32 NuMtlSetCurrentRenderPlane(i32 render_plane);
void edpartSetParticlePage(i32 page);
struct NUGSCN;
struct NUGSCN_s;
struct TorpBolt;
struct Unk004fdce0Bolt;
struct GameObject_s;
struct CHARVARIANT;
struct LEVELDATA_s;
struct GAMEPAD_s;
struct NuMusic;
i32 edpartLoadPage(char *path, i8 mode, NUGSCN_s *scene);
void PlayerItemTypeSys_LoadGlobal(char *file, nugscn_s *scene,
                                  variptr_u *buffer, variptr_u *buffer_end);
void AIScriptLoadAll(char *path, VARIPTR *buf, VARIPTR *buf_end, AISYS_s *sys);
void BoltSys_Init(char *path, GizForceBoltSys *system, void *buf,
                  void *buf_end);

// GLOBAL: LEGOBATMAN 0x0095dee4
extern f32 debris_thinning_level;
// GLOBAL: LEGOBATMAN 0x00abe184
extern i32 Grass_Available;
struct DdMaterial;
// GLOBAL: LEGOBATMAN 0x009f79c0
extern DdMaterial *DebMat[];
// GLOBAL: LEGOBATMAN 0x009665e4
extern i32 g_unk009665e4;
// GLOBAL: LEGOBATMAN 0x009665e8
extern i32 g_unk009665e8;
// GLOBAL: LEGOBATMAN 0x0093a4d0
extern char *g_unk0093a4d0[400];
// GLOBAL: LEGOBATMAN 0x00ab057c
extern APIDEBRISSYS_s *perm_debrissys;
// GLOBAL: LEGOBATMAN 0x009c5b24
extern RIPPLE_SET *g_unk009c5b24;
// GLOBAL: LEGOBATMAN 0x009622f8
extern i32 g_unk009622f8;
// GLOBAL: LEGOBATMAN 0x00a958ac
extern nugscn_s *things_scene;
struct bolt_s;
struct BoltObj_s;
struct BTFixUp_s {
  char *name;                     // 0x00
  i32 *id;                        // 0x04, receives the type id
  void (*fn[5])(struct bolt_s *); // 0x08
};
struct GizForceBoltSys {
  void *types;       // 0x00
  BTFixUp_s *fixups; // 0x04
  i32 count;         // 0x08
  void *fn[6];       // 0x0c
};
// GLOBAL: LEGOBATMAN 0x00961c04
extern i32 g_unk00961c04;
// GLOBAL: LEGOBATMAN 0x00961c08
extern i32 g_unk00961c08;
extern i32 g_unk00961c0c;
// GLOBAL: LEGOBATMAN 0x00961c10
extern i32 g_unk00961c10;
extern i32 g_unk00961c14;
extern i32 FireBoltCreatureMinikit;
// GLOBAL: LEGOBATMAN 0x00961c1c
extern i32 g_unk00961c1c;
extern i32 FireBoltCreatureDefault;
extern i32 FireBoltCreatureLarge;
// GLOBAL: LEGOBATMAN 0x00961c28
extern i32 g_unk00961c28;
extern i32 FireBoltCreatureSmall;
// GLOBAL: LEGOBATMAN 0x00961c30
extern i32 g_unk00961c30;
extern i32 g_unk00961c34;
extern i32 g_unk00961c38;
extern i32 g_unk00961c3c;
extern i32 g_unk00961c40;
extern i32 g_unk00961c44;
// GLOBAL: LEGOBATMAN 0x00961c48
extern i32 g_unk00961c48;
extern i32 g_unk00961c4c;
extern i16 g_unk00961c54;
extern i16 g_unk00961c58;
extern i32 g_unk00961c50;
void FUN_00415ef0(u8 *part);
void Unk_004fd9b0(TorpBolt *bolt);
void Torpedo_UpdateBolt(TorpBolt *bolt);
void FUN_004fdc00(TorpBolt *bolt);
void Torpedo_InitRicochet(TorpBolt *bolt, NUVEC *position);
f32 Torpedo_Scale(TorpBolt *bolt);
void FUN_00415c20(char *part);
void FUN_00502c60(Unk004fdce0Bolt *bolt);
// GLOBAL: LEGOBATMAN 0x00935c28
BTFixUp_s g_unk00935c28[23] = {
    {"red", &g_unk00961c04, {0, 0, 0, 0, 0}},
    {"bazooka",
     &g_unk00961c08,
     {0, 0, (void (*)(struct bolt_s *))FUN_00415ef0, 0, 0}},
    {"photontorpedo_s",
     &g_unk00961c0c,
     {(void (*)(struct bolt_s *))Unk_004fd9b0,
      (void (*)(struct bolt_s *))Torpedo_UpdateBolt,
      (void (*)(struct bolt_s *))FUN_004fdc00,
      (void (*)(struct bolt_s *))Torpedo_InitRicochet,
      (void (*)(struct bolt_s *))Torpedo_Scale}},
    {"photontorpedo",
     &g_unk00961c10,
     {(void (*)(struct bolt_s *))Unk_004fd9b0,
      (void (*)(struct bolt_s *))Torpedo_UpdateBolt,
      (void (*)(struct bolt_s *))FUN_004fdc00,
      (void (*)(struct bolt_s *))Torpedo_InitRicochet,
      (void (*)(struct bolt_s *))Torpedo_Scale}},
    {"boulder", &g_unk00961c14, {0, 0, 0, 0, 0}},
    {"minikitred", &FireBoltCreatureMinikit, {0, 0, 0, 0, 0}},
    {"spaceship", &g_unk00961c1c, {0, 0, 0, 0, 0}},
    {"bullet", &FireBoltCreatureDefault, {0, 0, 0, 0, 0}},
    {"villaintracer", &FireBoltCreatureLarge, {0, 0, 0, 0, 0}},
    {"rocket",
     &g_unk00961c28,
     {0, 0, (void (*)(struct bolt_s *))FUN_00415c20, 0, 0}},
    {"herotracer", &FireBoltCreatureSmall, {0, 0, 0, 0, 0}},
    {"freeze", &g_unk00961c30, {0, 0, 0, 0, 0}},
    {"torpedo_turret",
     &g_unk00961c34,
     {(void (*)(struct bolt_s *))Unk_004fd9b0,
      (void (*)(struct bolt_s *))Torpedo_UpdateBolt,
      (void (*)(struct bolt_s *))FUN_004fdc00,
      (void (*)(struct bolt_s *))Torpedo_InitRicochet,
      (void (*)(struct bolt_s *))Torpedo_Scale}},
    {"batmantorpedo",
     &g_unk00961c38,
     {(void (*)(struct bolt_s *))Unk_004fd9b0,
      (void (*)(struct bolt_s *))Torpedo_UpdateBolt,
      (void (*)(struct bolt_s *))FUN_004fdc00,
      (void (*)(struct bolt_s *))Torpedo_InitRicochet,
      (void (*)(struct bolt_s *))Torpedo_Scale}},
    {"robintorpedo",
     &g_unk00961c3c,
     {(void (*)(struct bolt_s *))Unk_004fd9b0,
      (void (*)(struct bolt_s *))Torpedo_UpdateBolt,
      (void (*)(struct bolt_s *))FUN_004fdc00,
      (void (*)(struct bolt_s *))Torpedo_InitRicochet,
      (void (*)(struct bolt_s *))Torpedo_Scale}},
    {"penguintorpedo",
     &g_unk00961c40,
     {(void (*)(struct bolt_s *))Unk_004fd9b0,
      (void (*)(struct bolt_s *))Torpedo_UpdateBolt,
      (void (*)(struct bolt_s *))FUN_004fdc00,
      (void (*)(struct bolt_s *))Torpedo_InitRicochet,
      (void (*)(struct bolt_s *))Torpedo_Scale}},
    {"scarecrowtorp",
     &g_unk00961c44,
     {(void (*)(struct bolt_s *))Unk_004fd9b0,
      (void (*)(struct bolt_s *))Torpedo_UpdateBolt,
      (void (*)(struct bolt_s *))FUN_004fdc00,
      (void (*)(struct bolt_s *))Torpedo_InitRicochet,
      (void (*)(struct bolt_s *))Torpedo_Scale}},
    {"flight_turret", &g_unk00961c48, {0, 0, 0, 0, 0}},
    {"evil_turret", &g_unk00961c4c, {0, 0, 0, 0, 0}},
    {"policeboss_torp",
     (i32 *)&g_unk00961c54,
     {(void (*)(struct bolt_s *))Unk_004fd9b0,
      (void (*)(struct bolt_s *))Torpedo_UpdateBolt,
      (void (*)(struct bolt_s *))FUN_004fdc00,
      (void (*)(struct bolt_s *))Torpedo_InitRicochet,
      (void (*)(struct bolt_s *))Torpedo_Scale}},
    {"policeboss_fast",
     (i32 *)&g_unk00961c58,
     {(void (*)(struct bolt_s *))Unk_004fd9b0,
      (void (*)(struct bolt_s *))Torpedo_UpdateBolt,
      (void (*)(struct bolt_s *))FUN_004fdc00,
      (void (*)(struct bolt_s *))Torpedo_InitRicochet,
      (void (*)(struct bolt_s *))Torpedo_Scale}},
    {"FBLaserbolt",
     &g_unk00961c50,
     {0, 0, (void (*)(struct bolt_s *))FUN_00502c60, 0, 0}},
    {0, 0, {0, 0, 0, 0, 0}},
};
void AlertSurroundingCreatures(GameObject_s *object, nuvec_s *pos, int flag);
struct MoveObj;
struct MoveBolt;
u16 FUN_004cb3a0(MoveObj *object, nuvec_s *direction, MoveBolt *bolt);
i32 FUN_00415c60(char *object, i32 kind);
// GLOBAL: LEGOBATMAN 0x00935c04
GizForceBoltSys g_unk00935c04 = {0,
                                 g_unk00935c28,
                                 0,
                                 {(void *)AlertSurroundingCreatures, 0, 0,
                                  (void *)FUN_004cb3a0, 0,
                                  (void *)FUN_00415c60}};

// FUNCTION: LEGOBATMAN 0x004f61f0
static __declspec(noinline) void Unk_004f61f0() {
  if (g_unk009cd0c8 != 0) {
    NuGScnRemove((nugscn_s *)g_unk009cd0c8);
    g_unk009cd0c8 = 0;
  }
}

// Keeps Unk_004f61f0 alive and static until its caller is in this file.
void Unk_InlineUser_004f61f0() { Unk_004f61f0(); }

// FUNCTION: LEGOBATMAN 0x004f6220
void Unk_004f6220(void) {}

// FUNCTION: LEGOBATMAN 0x004f6230
static void LoadPerm1(void) {
  char path[0x100];
  u8 shadow_random[0x800];
  i32 i;

  rtlInitDynamic(&permbuffer_ptr, *(VARIPTR *)(i32 *)&superbuffer_end, 0x40);
  *(u32 *)&permbuffer_ptr = (*(u32 *)&permbuffer_ptr + 3) & ~3u;
  DebrisSetup(&permbuffer_ptr, permbuffer_end, "stuff\\particle", 0x100, 0x100,
              0xc0);
  Unk_SetGlobal_00560ba0(0);
  debris_thinning_level = 1.0f;
  Unk_SetGlobal_0055fe60((i32)(NUVEC *)&global_camera.mtx.m30);
  if (Grass_Available != 0)
    edgraSetup(&permbuffer_ptr, *(VARIPTR **)&permbuffer_end, 0x80, 0x10, 0x20);
  g_unk009cd0cc = (UnkMtl4f6230 *)NuMtlCreateEx(1, 10);
  g_unk009cd0cc->diffuse_b = 1.0f;
  g_unk009cd0cc->diffuse_g = 1.0f;
  g_unk009cd0cc->diffuse_r = 1.0f;
  g_unk009cd0cc->attribs = (g_unk009cd0cc->attribs & ~0x1000u) | 0x2000u;
  g_unk009cd0cc->attribs = (g_unk009cd0cc->attribs & ~0x8000u) | 0x4000u;
  g_unk009cd0cc->attribs = (g_unk009cd0cc->attribs & ~0x20u) | 0x10u;
  g_unk009cd0cc->opacity = 0.999f;
  g_unk009cd0cc->attribs = (g_unk009cd0cc->attribs & ~0xdu) | 2u;
  g_unk009cd0cc->attribs = (g_unk009cd0cc->attribs & ~0x200u) | 0x100u;
  g_unk009cd0cc->attribs = (g_unk009cd0cc->attribs & ~0x800u) | 0x400u;
  g_unk009cd0cc->texture_id = ((UnkMtl4f6230 *)DebMat[5])->texture_id;
  g_unk009cd0cc->attribs2 = (g_unk009cd0cc->attribs2 & ~2u) | 1u;
  NuMtlUpdate((numtl_s *)g_unk009cd0cc);
  NuLgtSetArcMat((i32)g_unk009cd0cc, 0.0f, 0.50390625f, 0.25f, 0.5625f);
  FUN_006e6fc0();
  ((void (*)(i32, variptr_u *, variptr_u *))InitParts)(0x40, &permbuffer_ptr,
                                                       &permbuffer_end);
  FUN_00562be0();
  NuStrCpy(path, "stuff\\general.ptl");
  if (NuFileExists(path) != 0)
    g_unk009665e4 = edppLoadPage(path, 0, NULL);
  NuStrCpy(path, "stuff\\char.ptl");
  if (NuFileExists(path) != 0)
    g_unk009665e8 = edppLoadPage(path, 5, NULL);
  (*(i32 *)&perm_debrissys) =
      (i32)((APIDEBRISSYS_s * (*)(variptr_u *, variptr_u *, i32, i32, char **,
                                  i32)) InitGameDebris)(
          &permbuffer_ptr, &permbuffer_end, 0x190, 0x89, g_unk0093a4d0, 0);
  FUN_005d8480((u32 *)&permbuffer_ptr, *(void **)&permbuffer_end,
               "stuff\\streak.pnt");
  *(u32 *)&permbuffer_ptr = (*(u32 *)&permbuffer_ptr + 3) & ~3u;
  FUN_005ff920("rope", &permbuffer_ptr, (void **)&permbuffer_end);
  InitRipples(&g_unk009c5b24, &permbuffer_ptr, &permbuffer_end, 0x40);
  FUN_00649e40("stuff\\streak.pnt", (u32 *)&permbuffer_ptr,
               (i32 *)&permbuffer_end);
  InitGrappleMtls(&permbuffer_ptr, &permbuffer_end);
  CharShadows_InitMaterial(&permbuffer_ptr, permbuffer_end);
  for (i = 0; i < 0x800; i++)
    shadow_random[i] = (u8)(qrand() >> 8);
  FUN_006ed4e0(shadow_random);
  CreateUsefulMaterials();
  edgraClumpsReset();
  EdResetPages();
  NuTexAnimProgSysInit();
  if (NuTexAnimProgReadCFG("stuff\\ats\\ats.txt", &permbuffer_ptr,
                           permbuffer_end) != 0)
    InitTexAnimScripts("stuff\\ats", "ats.txt", &permbuffer_ptr,
                       permbuffer_end);
  LoadThingsScene();
  FloorTarget_Init("target", 5.0f, NULL, 0.0f, 0.5f);
  FUN_00620950("chars\\defined_locators.txt", &permbuffer_ptr, &permbuffer_end);
  if (g_unk009c5a04 != 0)
    BackDrop_Init("stuff\\starfield.gsc", &permbuffer_ptr, &permbuffer_end);
  NuMtlSetCurrentRenderPlane(15);
  edpartSetParticlePage(g_unk009665e4);
  NuStrCpy(path, "stuff\\general.par");
  if (NuFileExists(path) != 0)
    g_unk009622f8 = edpartLoadPage(path, 0, (NUGSCN_s *)things_scene);
  NuMtlSetCurrentRenderPlane(0);
  PlayerItemTypeSys_LoadGlobal("Chars\\PlayerItemTypes.txt", things_scene,
                               &permbuffer_ptr, &permbuffer_end);
  AIScriptLoadAll("scripts", &permbuffer_ptr, &permbuffer_end, NULL);
  BoltSys_Init("Stuff\\BoltTypes.txt", &g_unk00935c04, &permbuffer_ptr,
               &permbuffer_end);
}

extern nugscn_s *g_unk00a958b4;
// GLOBAL: LEGOBATMAN 0x00940f38
extern char *g_unk00940f38;
struct Unk426270Sc {
  u8 type;
  char pad1[3];
  char *name;
};
extern Unk426270Sc g_unk00938378[];

// FUNCTION: LEGOBATMAN 0x004f67d0
static void LoadPermLoadSaveIconScene(void) {
  if (g_unk009c5a04 != 0) {
    g_unk00938378[0].name = g_unk00940f38;
    g_unk00a958b4 =
        NuGScnRead(&permbuffer_ptr, permbuffer_end, "stuff\\pc_bits.gsc");
  } else {
    g_unk00a958b4 =
        NuGScnRead(&permbuffer_ptr, permbuffer_end, "stuff\\save_icon.gsc");
  }
}

// FUNCTION: LEGOBATMAN 0x004f6840
int Ret6_004f6840() { return 6; }

// FUNCTION: LEGOBATMAN 0x004f6850
int Ret6_004f6850() { return 6; }

struct FADEMTL_s;
extern FADEMTL_s *g_unk00a97ce8;

// FUNCTION: LEGOBATMAN 0x004f6860
void FUN_004f6860(i32 unused, i32 unused2, f32 v) {
  u32 c = ((u32)(i32)(v * 100.0) << 24) | 0xffffff;
  ((void (*)(i32, i32, i32, i32, u32, i32))NuRndrRect2di)(
      0, 0, 0x2800, 0xe20, c, (i32)g_unk00a97ce8);
}

void Text_LoadFont(char *path, variptr_u *buf, variptr_u *buf_end);

// FUNCTION: LEGOBATMAN 0x004f68d0
void Unk_004f68d0(variptr_u *buf, variptr_u *buf_end) {
  if (Text_Language == 0) {
    Text_LoadFont("stuff\\text\\batman_font_j", buf, buf_end);
  } else {
    Text_LoadFont("stuff\\text\\batman_font", buf, buf_end);
  }
}

// FUNCTION: LEGOBATMAN 0x004f6920
void Unk_004f6920(variptr_u *buf, variptr_u *buf_end) {
  if (Text_Language == 0) {
    Text_LoadFont("stuff\\text\\batman_font_j", buf, buf_end);
  } else {
    Text_LoadFont("stuff\\text\\batman_font", buf, buf_end);
  }
}

// FUNCTION: LEGOBATMAN 0x004f6970
static f32 FUN_004f6970(f32 t, f32 a) {
  if (t > 0.0f) {
    f32 total = g_unk00944148 + (g_unk00944148 + a) + g_unk0094414c;
    if (total > t) {
      if (t < g_unk00944148)
        return t / g_unk00944148;
      f32 u = g_unk00944148 + a;
      if (u > t)
        return 1.0f;
      f32 v = u + g_unk00944148;
      if (v > t)
        return 1.0f - (t - u) / (v - u);
    }
  }
  return 0.0f;
}

struct Unk4f6a50 {
  int f0, f4, f8;
  char b0[0x22c];
  char pad238[8];
  int f240, f244, f248, f24c, f250;
  char f254;
  char pad255[3];
  char b258[0x22c];
  int f484;
  Unk4f6a50 *FUN_004f6a50();
};
// FUNCTION: LEGOBATMAN 0x004f6a50
Unk4f6a50 *Unk4f6a50::FUN_004f6a50() {
  f240 = 0;
  f244 = 0;
  f24c = 0;
  f250 = 0;
  f4 = 0;
  f8 = 0;
  f254 = 0;
  memset(b258, 0, 0x22c);
  f0 = 0;
  f484 = 0;
  memset(b0, 0, 0x22c);
  return this;
}
// FUNCTION: LEGOBATMAN 0x004f6ad0
void Unk4f6ad0::FUN_004f6ad0(int *cursor, int unused, int size) {
  *cursor = (*cursor + 0xf) & ~0xf;
  f238 = *cursor;
  *cursor += size;
  f23c = *cursor;
  int *a = &f238;
  f240 = (int)a;
  f244 = (int)&f23c;
  f24c = 0;
  f250 = f23c - *a;
  f4 = 0;
  f8 = 0;
  f254 = 0;
  f248 = 0;
  memset(b258, 0, 0x22c);
  f0 = 0;
  f484 = 0;
  memset(b0, 0, 0x22c);
}

// The Mac names end in A: windows.h maps GetClassName to GetClassNameA.

struct WORLDINFO_s;
union variptr_u;

// Mac: class VuVec (16 bytes, the display corners and axes).
struct VuVec {
  f32 x, y, z, w;
  f32 LengthSq() const { return x * x + y * y + z * z; }
  f32 Length() const { return NuFsqrt(LengthSq()); }
};

struct NearestPlayerView {
  f32 NearestPlayerDist();
};

// Slot order from the PC vtable at 0x0085d75c; names of the inline ones from
// the Mac emission order (ActivateLevel, GetDoesLevelLoadRender,
// GetUsesStrobePattern, GetUsesWhiteNoise, GetUsesInterlacePattern,
// GetUsesOverlayTexture, RenderWhenPaused, IsCameraTarget, IsInteractiveMode,
// LoadSettings, GetTextScaleMultiplier, IsCameraTransitioning), which the PC
// emission order follows.
class InteractiveDisplay {
public:
  InteractiveDisplay();
  char *Unk004f7000();
  i32 Unk004f6d40() const;

  virtual void InitializePerm(char *name, variptr_u *buf, variptr_u *end); // 0
  virtual void InitializeLevel(WORLDINFO_s *world);                        // 1
  virtual void ActivateLevel(WORLDINFO_s *world);                          // 2
  virtual void DumpLevel(WORLDINFO_s *world);                              // 3
  virtual i32 GetDoesLevelLoadRender() const;                              // 4
  virtual const char *GetClassNameA() const;                               // 5
  virtual i32 GetUsesStrobePattern() const;                                // 6
  virtual i32 GetUsesWhiteNoise() const;                                   // 7
  virtual i32 GetUsesInterlacePattern() const;                             // 8
  virtual i32 GetUsesOverlayTexture() const;                               // 9
  virtual void Update(f32 dt);                                             // 10
  virtual void Render();                                                   // 11
  virtual i32 ShouldUpdate() const;                                        // 12
  virtual i32 IsVisible() const;                                           // 13
  virtual i32 RenderWhenPaused() const;                                    // 14
  virtual i32 IsCameraTarget() const;                                      // 15
  virtual i32 IsInteractiveMode() const;                                   // 16
  virtual f32 GetDisplayAspectRatio() const;                               // 17
  virtual void LoadSettings(char *name);                                   // 18
  virtual f32 GetTextScaleMultiplier() const;                              // 19
  virtual void Unk005c6df0(f32 *pos, f32 *target);                         // 20
  virtual i32 IsCameraTransitioning() const;                               // 21

  u8 pad004[0x10 - 4];
  char level_name[0x40];      // 0x010
  char transition_name[0x40]; // 0x050
  u8 pad090[0x1c0 - 0x90];
  VuVec v1c0; // 0x1c0
  VuVec v1d0; // 0x1d0
  u8 pad1e0[0x220 - 0x1e0];
  f32 f220; // 0x220
  u8 pad224[0x228 - 0x224];
  i32 i228; // 0x228
  u8 pad22c[0x230 - 0x22c];
  i32 i230; // 0x230
  f32 f234; // 0x234
  u8 pad238[0x338 - 0x238];
  f32 transition; // 0x338
};

// vtable 0x0085d7e4: overrides slots 8 and 16, adds 22..24.
class WorldMapBase : public InteractiveDisplay {
public:
  WorldMapBase();
  virtual void InitializePerm(char *name, variptr_u *buf, variptr_u *end);
  virtual void InitializeLevel(WORLDINFO_s *world);
  virtual void DumpLevel(WORLDINFO_s *world);
  virtual void Update(f32 dt);
  virtual void LoadSettings(char *name);
  virtual const char *GetClassNameA() const;
  virtual i32 GetUsesInterlacePattern() const;
  virtual i32 IsInteractiveMode() const;
  virtual char *GetPointerSpecialName(WORLDINFO_s *world, i32 pointer) const;
  virtual f32 GetPointerRadiusWithMaxScale() const;
  virtual f32 GetPointerRadiusWithScale() const;

  f32 Unk004f6fb0() const;
  i32 Unk004f7070() const;

  u8 pad33c[0x340 - 0x33c];
  i32 i340; // 0x340
  i32 i344; // 0x344
  i32 mode; // 0x348, 1 = interactive, 2 = playback
  u8 pad34c[0x360 - 0x34c];
  WorldMapInfo info; // 0x360
  f32 f8b4;          // 0x8b4
};

// vtable 0x0085d874.
class WorldMap : public WorldMapBase {
public:
  WorldMap();
  virtual void InitializePerm(char *name, variptr_u *buf, variptr_u *end);
  virtual void InitializeLevel(WORLDINFO_s *world);
  virtual void ActivateLevel(WORLDINFO_s *world);
  virtual void DumpLevel(WORLDINFO_s *world);
  virtual char *GetPointerSpecialName(WORLDINFO_s *world, i32 pointer) const;
  virtual i32 GetDoesLevelLoadRender() const;
  virtual const char *GetClassNameA() const;
  virtual i32 GetUsesInterlacePattern() const;
  virtual i32 GetUsesOverlayTexture() const;
  virtual i32 GetUsesWhiteNoise() const;
  virtual i32 IsCameraTransitioning() const;
  virtual i32 IsCameraTarget() const;
  virtual f32 GetPointerRadiusWithMaxScale() const;
  virtual f32 GetPointerRadiusWithScale() const;
  virtual f32 GetTextScaleMultiplier() const;
  virtual i32 IsVisible() const;
  virtual void Update(f32 dt);
  virtual void Render();

  u8 pad8b8[0x984 - 0x8b8];
  f32 pointer_scale; // 0x984
  u8 pad988[0x990 - 0x988];
  i32 i990; // 0x990
};

// vtable 0x0085d96c.
class SecurityCamera : public InteractiveDisplay {
public:
  SecurityCamera();
  virtual void InitializeLevel(WORLDINFO_s *world);
  virtual void ActivateLevel(WORLDINFO_s *world);
  virtual void DumpLevel(WORLDINFO_s *world);
  virtual const char *GetClassNameA() const;
  virtual i32 GetUsesInterlacePattern() const;
  virtual i32 GetUsesOverlayTexture() const;
  virtual i32 GetUsesWhiteNoise() const;
  virtual i32 IsCameraTarget() const;
  virtual i32 RenderWhenPaused() const;
  virtual void Update(f32 dt);
  virtual void Render();

  enum SecurityCameraType {};
  void InitializePerm(SecurityCameraType type, variptr_u *buf, variptr_u *end);
  u8 pad33c[0x3ec - 0x33c];
  i32 kind; // 0x3ec
};

// vtable 0x0085d8f4: Mac inline order IsVillainMode, IsInteractiveMode,
// GetClassNameA, GetUsesWhiteNoise, GetUsesInterlacePattern,
// GetUsesOverlayTexture, (GetHighlightedMenuItemId), RenderWhenPaused,
// IsCameraTransitioning.
// Seven of these from 0x390; one plus six is what the ctor's code needs.
struct ShopSlot_004f7210 {
  i32 a;
  u8 pad04[0x20 - 4];
  i32 b;
  u8 pad24[4];
  ShopSlot_004f7210() {
    a = 0;
    b = 0;
  }
};
class ShopComputer : public InteractiveDisplay {
public:
  ShopComputer();
  virtual void InitializePerm(char *name, variptr_u *buf, variptr_u *end);
  virtual void InitializeLevel(WORLDINFO_s *world);
  virtual void ActivateLevel(WORLDINFO_s *world);
  virtual void DumpLevel(WORLDINFO_s *world);
  virtual void LoadSettings(char *name);
  virtual const char *GetClassNameA() const;
  virtual i32 GetUsesWhiteNoise() const;
  virtual i32 GetUsesInterlacePattern() const;
  virtual i32 GetUsesOverlayTexture() const;
  virtual i32 RenderWhenPaused() const;
  virtual i32 IsInteractiveMode() const;
  virtual i32 IsCameraTransitioning() const;
  virtual void Update(f32 dt);
  virtual void Render();
  virtual i32 IsVillainMode() const; // 22

  u8 pad33c[0x340 - 0x33c];
  i32 villain_mode; // 0x340
  u8 pad344[0x390 - 0x344];
  ShopSlot_004f7210 s0;
  ShopSlot_004f7210 slot[6];
};

i32 GetMenuID();

// GLOBAL: LEGOBATMAN 0x009cf570
extern i32 g_unk009cf570; // security camera type the camera follows

// vtable 0x0085d9f4: overrides slots 12 (ShouldUpdate) and 13 (IsVisible);
// the bodies are identical, the base vtable fixes which is which.
class LightFlickerOverlay : public InteractiveDisplay {
public:
  LightFlickerOverlay();
  virtual void InitializePerm(char *name, variptr_u *buf, variptr_u *end);
  i32 Unk004f74d0() const;
  virtual const char *GetClassNameA() const;
  virtual void Update(f32 dt);
  virtual void Render();
  virtual i32 IsVisible() const;
  virtual i32 ShouldUpdate() const;
};

// Raw view of WORLD->area (0x130) and its flags byte (0x7c).
struct LFO_AREADATA {
  u8 pad[0x7c];
  u8 flags; // 0x7c, 0x40 = lights flicker
};
struct LFO_WORLD {
  u8 pad[0x130];
  LFO_AREADATA *area; // 0x130
};

extern WORLDINFO_s *WORLD; // 0x00960894

// FUNCTION: LEGOBATMAN 0x004f6b80
InteractiveDisplay::InteractiveDisplay() {
  f220 = 1.0f;
  NuStrCpy(level_name, "");
  memset(transition_name, 0, sizeof(transition_name));
  f234 = 0.0f;
  i230 = 0;
}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004f6be0
static f32 NuVecMagSqrInline(f32 *v);
// FUNCTION: LEGOBATMAN 0x004f6c10
static f32 NuVecMagInline(f32 *v);

struct NuVec {
  f32 x, y, z;
  f32 LengthSquared() const;
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x004f6c50
f32 NuVec::LengthSquared() const { return x * x + y * y + z * z; }

// FUNCTION: LEGOBATMAN 0x004f6c80
void InteractiveDisplay::ActivateLevel(WORLDINFO_s *world) {}

// FUNCTION: LEGOBATMAN 0x004f6c90
i32 InteractiveDisplay::GetDoesLevelLoadRender() const { return 0; }

// FUNCTION: LEGOBATMAN 0x004f6ca0
const char *InteractiveDisplay::GetClassNameA() const {
  return "InteractiveDisplay";
}

// FUNCTION: LEGOBATMAN 0x004f6cb0
i32 InteractiveDisplay::GetUsesStrobePattern() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f6cc0
i32 InteractiveDisplay::GetUsesWhiteNoise() const { return 0; }

// FUNCTION: LEGOBATMAN 0x004f6cd0
i32 InteractiveDisplay::GetUsesInterlacePattern() const { return 0; }

// FUNCTION: LEGOBATMAN 0x004f6ce0
i32 InteractiveDisplay::GetUsesOverlayTexture() const { return 0; }

// FUNCTION: LEGOBATMAN 0x004f6cf0
i32 InteractiveDisplay::RenderWhenPaused() const { return 0; }

// FUNCTION: LEGOBATMAN 0x004f6d00
i32 InteractiveDisplay::IsCameraTarget() const {
  if (IsInteractiveMode() || IsCameraTransitioning())
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f6d30
i32 InteractiveDisplay::IsInteractiveMode() const { return 0; }

// FUNCTION: LEGOBATMAN 0x004f6d40
i32 InteractiveDisplay::Unk004f6d40() const { return i228; }

// FUNCTION: LEGOBATMAN 0x004f6d50
f32 InteractiveDisplay::GetDisplayAspectRatio() const {
  return v1d0.LengthSq() != 0.0f ? v1c0.Length() / v1d0.Length() : 1.0f;
}

// FUNCTION: LEGOBATMAN 0x004f6e60
void InteractiveDisplay::LoadSettings(char *name) {}

// FUNCTION: LEGOBATMAN 0x004f6e70
f32 InteractiveDisplay::GetTextScaleMultiplier() const { return 4.5f; }

// FUNCTION: LEGOBATMAN 0x004f6e80
i32 InteractiveDisplay::IsCameraTransitioning() const {
  if (transition < 1.0f)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f6ea0
i32 InteractiveDisplay::ShouldUpdate() const {
  if (i228 && !NuStrICmp((char *)WORLD, level_name))
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f6ee0
WorldMapBase::WorldMapBase() {
  f8b4 = 0.0f;
  i344 = -1;
  i340 = 0;
}

// FUNCTION: LEGOBATMAN 0x004f6f70
const char *WorldMapBase::GetClassNameA() const { return "WorldMapBase"; }

// FUNCTION: LEGOBATMAN 0x004f6f80
i32 WorldMapBase::GetUsesInterlacePattern() const { return 0; }

// FUNCTION: LEGOBATMAN 0x004f6f90
i32 WorldMapBase::IsInteractiveMode() const { return mode == 1; }

// FUNCTION: LEGOBATMAN 0x004f6fa0
char *WorldMapBase::GetPointerSpecialName(WORLDINFO_s *world,
                                          i32 pointer) const {
  return "";
}

// FUNCTION: LEGOBATMAN 0x004f6fb0
f32 WorldMapBase::Unk004f6fb0() const { return info.pointer_radius; }

// FUNCTION: LEGOBATMAN 0x004f6fc0
f32 WorldMapBase::GetPointerRadiusWithMaxScale() const {
  return info.pointer_radius;
}

// FUNCTION: LEGOBATMAN 0x004f6fd0
f32 WorldMapBase::GetPointerRadiusWithScale() const {
  return info.pointer_radius;
}

// FUNCTION: LEGOBATMAN 0x004f6fe0
WorldMap::WorldMap() {}

// FUNCTION: LEGOBATMAN 0x004f7000
char *InteractiveDisplay::Unk004f7000() { return level_name; }

// FUNCTION: LEGOBATMAN 0x004f7010
i32 Unk004f7010() { return 0; }

// FUNCTION: LEGOBATMAN 0x004f7020
i32 WorldMap::GetDoesLevelLoadRender() const { return 0; }

// FUNCTION: LEGOBATMAN 0x004f7030
const char *WorldMap::GetClassNameA() const { return "WorldMap"; }

// FUNCTION: LEGOBATMAN 0x004f7040
i32 WorldMap::GetUsesInterlacePattern() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7050
i32 WorldMap::GetUsesOverlayTexture() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7060
i32 WorldMap::GetUsesWhiteNoise() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7070
i32 WorldMapBase::Unk004f7070() const { return mode == 2; }

// FUNCTION: LEGOBATMAN 0x004f7080
i32 WorldMap::IsCameraTransitioning() const {
  if (transition < 1.0f && i990 == 0)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f70b0
i32 WorldMap::IsCameraTarget() const {
  if (IsInteractiveMode() || IsCameraTransitioning() || mode == 2)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f70f0
f32 WorldMap::GetPointerRadiusWithMaxScale() const {
  return info.pointer_radius * 1.5f;
}

// FUNCTION: LEGOBATMAN 0x004f7110
f32 WorldMap::GetPointerRadiusWithScale() const {
  return pointer_scale * info.pointer_radius;
}

// FUNCTION: LEGOBATMAN 0x004f7130
f32 WorldMap::GetTextScaleMultiplier() const {
  return NuStrIStr((char *)level_name, "batcave_f") ? 2.75f : 4.5f;
}

struct Unk00acb71c {
  u8 pad00[0x54];
  f32 f54; // 0x54
};

struct CutStopInfo_unk;
// GLOBAL: LEGOBATMAN 0x00acb71c
extern CutStopInfo_unk *g_unk00acb71c;

// FUNCTION: LEGOBATMAN 0x004f7170
i32 Unk004f7170() {
  if ((Unk00acb71c *)g_unk00acb71c &&
      ((Unk00acb71c *)g_unk00acb71c)->f54 > 0.0f)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f71a0
i32 WorldMap::IsVisible() const {
  if ((Unk00acb71c *)g_unk00acb71c &&
      ((Unk00acb71c *)g_unk00acb71c)->f54 > 0.0f)
    return 0;
  if (InteractiveDisplay::IsVisible() &&
      (IsInteractiveMode() || mode == 2 || IsCameraTransitioning()))
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f7210
ShopComputer::ShopComputer() : InteractiveDisplay() {}

// FUNCTION: LEGOBATMAN 0x004f72e0
i32 ShopComputer::IsVillainMode() const { return villain_mode; }

// FUNCTION: LEGOBATMAN 0x004f72f0
i32 ShopComputer::IsInteractiveMode() const {
  if (GetMenuID() == 13 &&
      ((NearestPlayerView *)this)->NearestPlayerDist() < 3.0f)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f7330
const char *ShopComputer::GetClassNameA() const { return "ShopComputer"; }

// FUNCTION: LEGOBATMAN 0x004f7340
i32 ShopComputer::GetUsesWhiteNoise() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7350
i32 ShopComputer::GetUsesInterlacePattern() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7360
i32 ShopComputer::GetUsesOverlayTexture() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7370
i32 ShopComputer::RenderWhenPaused() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7380
i32 ShopComputer::IsCameraTransitioning() const { return 0; }

// FUNCTION: LEGOBATMAN 0x004f7390
SecurityCamera::SecurityCamera() {}

// FUNCTION: LEGOBATMAN 0x004f73f0
const char *SecurityCamera::GetClassNameA() const { return "SecurityCamera"; }

// FUNCTION: LEGOBATMAN 0x004f7400
i32 SecurityCamera::GetUsesInterlacePattern() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7410
i32 SecurityCamera::GetUsesOverlayTexture() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7420
i32 SecurityCamera::GetUsesWhiteNoise() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7430
i32 SecurityCamera::IsCameraTarget() const { return g_unk009cf570 == kind; }

// FUNCTION: LEGOBATMAN 0x004f7450
i32 SecurityCamera::RenderWhenPaused() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7460
LightFlickerOverlay::LightFlickerOverlay() {}

// FUNCTION: LEGOBATMAN 0x004f74c0
const char *LightFlickerOverlay::GetClassNameA() const {
  return "LightFlickerOverlay";
}

// FUNCTION: LEGOBATMAN 0x004f74d0
i32 LightFlickerOverlay::Unk004f74d0() const {
  if (WORLD != 0 && ((LFO_WORLD *)WORLD)->area != 0 &&
      (((LFO_WORLD *)WORLD)->area->flags & 0x40))
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f7500
i32 LightFlickerOverlay::ShouldUpdate() const {
  if (WORLD != 0 && ((LFO_WORLD *)WORLD)->area != 0 &&
      (((LFO_WORLD *)WORLD)->area->flags & 0x40))
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f7530
i32 LightFlickerOverlay::IsVisible() const {
  if (WORLD != 0 && ((LFO_WORLD *)WORLD)->area != 0 &&
      (((LFO_WORLD *)WORLD)->area->flags & 0x40))
    return 1;
  return 0;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_004f6ca0(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_unk_004f6ca0(f32 *v, f32 a, i32 i) {
  v[48] = NuVecMagInline(v);
  v[49] = NuVecMagSqrInline(v);
}

inline void *operator new(size_t, void *p) { return p; }
#define PERMPTR (*(u32 *)&permbuffer_ptr)
#define PERMALIGN (PERMPTR = (PERMPTR + 15) & ~15u)
class InteractiveDisplayManager {
public:
  static void InitializePerm(variptr_u *buf, variptr_u *end);
  static void AddDisplay(InteractiveDisplay *display);
};

// FUNCTION: LEGOBATMAN 0x004f7560
static void LoadPerm2(void) {
  WorldMap *maps[6];
  ShopComputer *shops[2];
  SecurityCamera *cams[2];
  LightFlickerOverlay *flicker;
  i32 i;
  InteractiveDisplayManager::InitializePerm(&permbuffer_ptr, &permbuffer_end);
  for (i = 0; i < 6; i++) {
    PERMALIGN;
    maps[i] = new ((void *)PERMPTR) WorldMap();
    PERMPTR += 0x9f0;
  }
  maps[0]->InitializePerm(
      "stuff\\interactivedisplay\\worldmap\\worldmap_hero1.txt",
      &permbuffer_ptr, &permbuffer_end);
  maps[1]->InitializePerm(
      "stuff\\interactivedisplay\\worldmap\\worldmap_hero2.txt",
      &permbuffer_ptr, &permbuffer_end);
  maps[2]->InitializePerm(
      "stuff\\interactivedisplay\\worldmap\\worldmap_hero3.txt",
      &permbuffer_ptr, &permbuffer_end);
  maps[3]->InitializePerm(
      "stuff\\interactivedisplay\\worldmap\\worldmap_villain1.txt",
      &permbuffer_ptr, &permbuffer_end);
  maps[4]->InitializePerm(
      "stuff\\interactivedisplay\\worldmap\\worldmap_villain2.txt",
      &permbuffer_ptr, &permbuffer_end);
  maps[5]->InitializePerm(
      "stuff\\interactivedisplay\\worldmap\\worldmap_villain3.txt",
      &permbuffer_ptr, &permbuffer_end);
  for (i = 0; i < 6; i++)
    InteractiveDisplayManager::AddDisplay(maps[i]);
  for (i = 0; i < 2; i++) {
    PERMALIGN;
    shops[i] = new ((void *)PERMPTR) ShopComputer();
    PERMPTR += 0x520;
  }
  shops[0]->InitializePerm(
      "stuff\\interactivedisplay\\shopcomputer\\shopcomputer_hero.txt",
      &permbuffer_ptr, &permbuffer_end);
  shops[1]->InitializePerm(
      "stuff\\interactivedisplay\\shopcomputer\\shopcomputer_villain.txt",
      &permbuffer_ptr, &permbuffer_end);
  for (i = 0; i < 2; i++)
    InteractiveDisplayManager::AddDisplay(shops[i]);
  for (i = 0; i < 2; i++) {
    PERMALIGN;
    cams[i] = new ((void *)PERMPTR) SecurityCamera();
    PERMPTR += 0x410;
  }
  cams[0]->InitializePerm((SecurityCamera::SecurityCameraType)1,
                          &permbuffer_ptr, &permbuffer_end);
  cams[1]->InitializePerm((SecurityCamera::SecurityCameraType)2,
                          &permbuffer_ptr, &permbuffer_end);
  for (i = 0; i < 2; i++)
    InteractiveDisplayManager::AddDisplay(cams[i]);
  PERMALIGN;
  flicker = new ((void *)PERMPTR) LightFlickerOverlay();
  PERMPTR += 0x360;
  flicker->InitializePerm("", &permbuffer_ptr, &permbuffer_end);
  InteractiveDisplayManager::AddDisplay(flicker);
}

typedef union variptr_u VARIPTR;
struct nufpcomjmp_s;
struct SPECIALMOVEFIXUP_s;
struct Unk640420View;

struct ShopSrc;

struct UnkCollection4f7920 {
  ShopSrc *list;
  u16 columns, count;
  u8 pad08[0x16 - 8];
  u8 flags;
  u8 pad17;
};

struct UnkLevelMusic4f7920 {
  u8 pad00[0x130];
  i32 track1_alt, track1;
  i32 track2_alt, track2;
  i32 track20_alt, track20;
  u8 pad148[0x150 - 0x148];
};

void ExtraCharacterFixUpAfterConfig(void);
void CharFlagsUpdate_00433600();
void AnimInclude_Init(char *filename, VARIPTR *mem, VARIPTR *mem2);
void Unk_LoadActionIndex(char *filename, char **arena);
void CharConfig_ConfigureAll(i32 count, nufpcomjmp_s *commands);
void SetPlayerIDs(i32 id0, i32 id1);
void Collection_Init(void *a, void *b, Unk640420View *c, u16 count, f32 f);
void FUN_006404a0(char *name, void *list, UnkCollection4f7920 *collection,
                  i32 flags0, i32 flags1, i32 a, i32 b, i32 count,
                  variptr_u *buffer, variptr_u *buffer_end, i32 c, f32 scale,
                  i32 (*check)(i32));
i32 Collection_CheckDrivingVehicleFn(i32 id);
i32 Collection_CheckFloatingVehicleFn(i32 id);
i32 Collection_CheckFlyingVehicleFn(i32 id);
void Areas_ConfigurePlayersAndResidents(variptr_u *buffer);
void SpecialMoves_Configure(char *filename, variptr_u *buffer,
                            variptr_u *buffer_end, SPECIALMOVEFIXUP_s *fixup);
void initHose();

typedef struct nufpar_s NUFPAR;
typedef struct nufpcomjmp_s {
  char *name;
  void (*fn)(NUFPAR *parser);
} nufpcomjmp_s;
void CC_variant(NUFPAR *parser);
void CC_security_guard(NUFPAR *parser);
void CC_security_access(NUFPAR *parser);
// GLOBAL: LEGOBATMAN 0x00936288
nufpcomjmp_s g_unk00936288[5] = {
    {"variant", (void (*)(NUFPAR *))CC_variant},
    {"security_type", (void (*)(NUFPAR *))CC_security_guard},
    {"security_guard", (void (*)(NUFPAR *))CC_security_guard},
    {"security_access", (void (*)(NUFPAR *))CC_security_access},
    {0, 0},
};
// GLOBAL: LEGOBATMAN 0x00936570
extern char g_unk00936570[8];
struct COLLECTION_s;
// GLOBAL: LEGOBATMAN 0x009c58a0
extern COLLECTION_s g_unk009c58a0;
struct COLLECTION_s;
// GLOBAL: LEGOBATMAN 0x009c58b8
extern COLLECTION_s g_unk009c58b8;
// GLOBAL: LEGOBATMAN 0x009c58d4
UnkCollection4f7920 g_unk009c58d4;
// GLOBAL: LEGOBATMAN 0x009c58ec
UnkCollection4f7920 g_unk009c58ec;
struct COLLECTION_s;
// GLOBAL: LEGOBATMAN 0x009c5904
extern COLLECTION_s g_unk009c5904;
struct HubCollectionView;
// GLOBAL: LEGOBATMAN 0x009c591c
extern HubCollectionView MiniKitCollection;
struct COLLECTION_s;
// GLOBAL: LEGOBATMAN 0x009c5934
extern COLLECTION_s g_unk009c5934;
struct Collection00434630;
// GLOBAL: LEGOBATMAN 0x00ad0bd8
extern Collection00434630 g_unk00ad0bd8;
// GLOBAL: LEGOBATMAN 0x0096067c
extern i32 PlayerID[2];
// GLOBAL: LEGOBATMAN 0x00963fc4
extern i32 g_unk00963fc4;
// GLOBAL: LEGOBATMAN 0x00a94750
extern i32 g_unk00a94750;
// GLOBAL: LEGOBATMAN 0x0096595c
extern f32 g_unk0096595c;
// GLOBAL: LEGOBATMAN 0x00acd808
extern SPECIALMOVEFIXUP_s *g_unk00acd808;
// GLOBAL: LEGOBATMAN 0x00aca894
extern LEVELDATA_s *LDataList;
// GLOBAL: LEGOBATMAN 0x00aca8a4
extern i32 LEVELCOUNT;

#define LEVELMUSIC(i) (((UnkLevelMusic4f7920 *)LDataList)[i])

// FUNCTION: LEGOBATMAN 0x004f7920
static void Unk_004f7920() {
  LoadPerm2();
  AnimInclude_Init("chars\\animincludes.txt", &permbuffer_ptr, &permbuffer_end);
  ((void (*)(char *, variptr_u *, variptr_u *))Unk_LoadActionIndex)(
      "chars\\animindexes.txt", &permbuffer_ptr, &permbuffer_end);
  CharConfig_ConfigureAll(1, g_unk00936288);
  SetPlayerIDs(PlayerID[0], PlayerID[1]);
  ExtraCharacterFixUpAfterConfig();
  g_unk00a94750 = g_unk00963fc4 == 0;
  APILoadCharacterModels((APICHARACTERMODELLIST_s *)g_unk00936570, 1,
                         &permbuffer_ptr, permbuffer_end, 1, 0, 0, 1);
  g_unk0096595c = 0.8f;
  Collection_Init("All", NULL, (Unk640420View *)((i32 *)&g_unk00ad0bd8), 0xf,
                  g_unk0096595c);
  FUN_006404a0("Characters", g_unk009cd804,
               (UnkCollection4f7920 *)&g_unk009c58b8, 0, 0x4002000, 0, 0, 0xc,
               &permbuffer_ptr, &permbuffer_end, 0, g_unk0096595c, NULL);
  FUN_006404a0("Vehicles", NULL, &g_unk009c58d4, 0x2000, 0x4000000, 0, 0, 7,
               &permbuffer_ptr, &permbuffer_end, 0, g_unk0096595c, NULL);
  FUN_006404a0("Minikits", NULL, (UnkCollection4f7920 *)&MiniKitCollection,
               0x4000000, 0, 0, 0, 0xc, &permbuffer_ptr, &permbuffer_end, 0,
               g_unk0096595c, NULL);
  FUN_006404a0("Shop", NULL, &g_unk009c58ec, 0, 0, 0, 1, 0xa, &permbuffer_ptr,
               &permbuffer_end, 0, g_unk0096595c, NULL);
  FUN_006404a0("DrivingVehicles", NULL, (UnkCollection4f7920 *)&g_unk009c58a0,
               0x2000, 0x4000000, 0, 0, 4, &permbuffer_ptr, &permbuffer_end, 0,
               g_unk0096595c, Collection_CheckDrivingVehicleFn);
  FUN_006404a0("FloatingVehicles", NULL, (UnkCollection4f7920 *)&g_unk009c5934,
               0x2000, 0x4000000, 0, 0, 5, &permbuffer_ptr, &permbuffer_end, 0,
               g_unk0096595c, Collection_CheckFloatingVehicleFn);
  FUN_006404a0("FlyingVehicles", NULL, (UnkCollection4f7920 *)&g_unk009c5904,
               0x2000, 0x4000000, 0, 0, 5, &permbuffer_ptr, &permbuffer_end, 0,
               g_unk0096595c, Collection_CheckFlyingVehicleFn);
  g_unk009c58d4.flags |= 1;
  (*(UnkCollection4f7920 *)&MiniKitCollection).flags |= 1;
  (*(UnkCollection4f7920 *)&g_unk009c58a0).flags |= 1;
  (*(UnkCollection4f7920 *)&g_unk009c5934).flags |= 1;
  (*(UnkCollection4f7920 *)&g_unk009c5904).flags |= 1;
  ((void (*)(variptr_u *, variptr_u *))Areas_ConfigurePlayersAndResidents)(
      &permbuffer_ptr, &permbuffer_end);
  SpecialMoves_Configure("chars\\specialmoves.txt", &permbuffer_ptr,
                         &permbuffer_end, g_unk00acd808);
  CharFlagsUpdate_00433600();
  for (i32 i = 0; i < LEVELCOUNT; i++) {
    if (LDataList[i].flags & 0x400) {
      LEVELMUSIC(i).track1 = music_man.GetTrackHandle(1, "Level_Complete");
      LEVELMUSIC(i).track1_alt = LEVELMUSIC(i).track1;
      LEVELMUSIC(i).track2 = music_man.GetTrackHandle(2, "Level_Complete");
      LEVELMUSIC(i).track2_alt = LEVELMUSIC(i).track2;
      LEVELMUSIC(i).track20 = music_man.GetTrackHandle(0x20, "Level_Complete");
      LEVELMUSIC(i).track20_alt = LEVELMUSIC(i).track20;
    }
  }
  initHose();
}
class Customiser {
public:
  static void Configure(char *file, VARIPTR *buffer, VARIPTR *buffer_end, i32 a,
                        i32 b, i32 c, i32 d, i32 e, i32 (*find)(char *));
};
struct vufnt_s;
struct PC_CONTROL_ITEM;
struct PC_CONTROL_CONFIG {
  struct vufnt_s *font;
  void (*draw_background)(f32, f32, f32);
  PC_CONTROL_ITEM **rows;
  void (*play_sound)(i32);
  const char *blocked_keys;
};
typedef struct nusound_filename_info_s nusound_filename_info_s;
struct SFX_FILE_INFO;
struct TEXTENTRY;
struct LEVELOBJECT;
struct LEVELSPLINE;
struct CHARACTERDATA;
typedef struct CHARFIXUP_s CHARFIXUP;
struct CHEATENTRY_s;
struct AREAX;
struct EpisodeRec;
struct ACTIONINFO_s;
struct EXTRAACTIONDATA_s;
struct APICHARDATA;
typedef struct gizaimessagesys_s GIZAIMESSAGESYS;

void Text_LoadFont(char *path, variptr_u *buf, variptr_u *buf_end);
void Text_InitStringTable(i32 count, variptr_u *buf, variptr_u *buf_end);
void Text_InitTable(TEXTENTRY *entry, i32 first, i32 last);
void Text_LoadStrings(variptr_u *buf, variptr_u *buf_end);
void Text_InitDefaultStrings(void);
void NuStringFilterLoad(char *path, VARIPTR *buf, VARIPTR buf_end);
nusound_filename_info_s *ConfigureMusic(char *file, VARIPTR *bufferStart,
                                        VARIPTR *bufferEnd);
struct sfx_file_info_s;
void SfxSetFileTable(sfx_file_info_s *records);
void InitSfx(VARIPTR *cursor, VARIPTR end, const char *file);
void FUN_005a5470(i32 a, i32 b);
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
void FUN_004a77c0(u32 *p);
void LevelObjects_InitForGame(LEVELOBJECT *tab, VARIPTR *buf, VARIPTR *buf_end,
                              i32 max, i32 name_table_size);
void LevelSplines_InitForGame(LEVELSPLINE *splines);
void SfxThingManager_Create(void);
void RegisterLswGizmoTypes(variptr_u *buffer, variptr_u *buffer_end);
void GameAnimSys_AllocateLevelProgressData(variptr_u *buf, variptr_u *buf_end,
                                           i32 capacity, i32 level_count);
void FUN_00481af0(void);
void Status_LoadVec(void);
void FUN_00477ec0(void);
void SetProceduralAnimationFn(void *function);
CHARACTERDATA *ConfigureCharacterList(char *file, VARIPTR *buffer_start,
                                      VARIPTR *buffer_end, i32 maximum,
                                      i32 *count_out, i32 game_stride,
                                      void **game_out);
void CharScenes_Init(VARIPTR *buf, VARIPTR *buf_end);
void IconScenes_Init(char *path, VARIPTR *buf, VARIPTR *buf_end);
void FixUpCharacters(CHARFIXUP *fixup);
void MiniKits_Init(VARIPTR *buffer, VARIPTR *end);
void CharacterBitsAlloc(u32 *cursor);
void CharVariants_Init(CHARVARIANT *variants, i32 count);
void CheatSys_Init(CHEATENTRY_s *list);
LEVELDATA_s *Levels_ConfigureList(char *path, VARIPTR *buffer,
                                  VARIPTR *buffer_end, i32 max_count,
                                  i32 *count_out, void (*fixup)(LEVELDATA_s *));
void FixUpLevels(void);
AREAX *Areas_ConfigureList(char *path, variptr_u *buffer, variptr_u *buffer_end,
                           i32 max_count, i32 *count_out);
void FUN_004ab9d0();
EpisodeRec *Episodes_ConfigureList(char *path, VARIPTR *buffer,
                                   VARIPTR *buffer_end, i32 max_count,
                                   i32 *count_out);
i32 LevelObject_FindIndexFromName(char *name);
void FUN_00434120();
void InitGameAfterConfig();
void CutScenes_ConfigureList(char *filename, VARIPTR *buffer, VARIPTR end);
void CutScenePlayer_Configure(char *file, VARIPTR *buffer, VARIPTR *end,
                              i16 *a4, i16 *a5, i16 *a6, i16 *a7, i16 *a8,
                              i16 *a9, i16 *a10);
void APICharacterSysInit(VARIPTR *cursor, VARIPTR end, i32 character_count,
                         i32 model_capacity, i32 model_id_capacity,
                         i32 animation_capacity, APICHARDATA *characters,
                         void *lights);
void SetActionInfo(ACTIONINFO_s *action_info,
                   EXTRAACTIONDATA_s *extra_action_data);
void CharPivot_Init(char *file, VARIPTR *buf);
GIZAIMESSAGESYS *CreateGizAIMessageSys(VARIPTR *buffer, VARIPTR *buffer_end,
                                       i32 count);
void LoadVersionName(char *file);
void Game_Configure(char *file, variptr_u *buf, variptr_u buf_end,
                    i32 max_supercounters);
void CopyTables_005f9580(u8 **cursor);
void Unk_00674c30(void);
void Unk_004db8e0(void);
void PcControlRegister(PC_CONTROL_CONFIG *config, VARIPTR *buffer,
                       VARIPTR *end);
extern "C" i32 PcInput_SetValue_0051dfd0(i32 value);
void PcInput_SetValue_0051ff70(i32 v);
void FUN_004f6860(i32 unused, i32 unused2, f32 v);
i32 PcInputCommandAllowed(i32 port, i32 command);
void FUN_00408830(i32 v);
void GizObstacle_SetDefaultSFXFn_BATMAN(void *world,
                                        struct GIZOBSTACLE_s *obstacle);
void FUN_004ab800(LEVELDATA_s *level);
extern "C" void FUN_0063e9b0(struct Unk63e9b0Owner *object);
extern "C" void _UCToString(void);
struct ANI3_BUFFER;
struct NUHGOBJ_EVAL;
struct NUHGOBJ_JOINT_OVERRIDE;
void NuAnimBuffProceduralAnimation(ANI3_BUFFER *, NUHGOBJ_EVAL *, i32,
                                   NUHGOBJ_JOINT_OVERRIDE *);
// GLOBAL: LEGOBATMAN 0x00a958fc
extern nusound_filename_info_s *g_unk00a958fc;
// GLOBAL: LEGOBATMAN 0x009cb1ec
extern void *OldLevelHackData;
// GLOBAL: LEGOBATMAN 0x009cb1e4
extern void *LevelHackData;
// GLOBAL: LEGOBATMAN 0x009cb1e8
extern i32 LevelHackDataSize;
// GLOBAL: LEGOBATMAN 0x0095f8f0
extern Fade g_unk0095f8f0;
// GLOBAL: LEGOBATMAN 0x0095f8f8
extern BlackWipe g_unk0095f8f8;
// GLOBAL: LEGOBATMAN 0x0095f900
extern StillScreenWipe g_unk0095f900;
// GLOBAL: LEGOBATMAN 0x0095f908
extern StillScreen g_unk0095f908;
// GLOBAL: LEGOBATMAN 0x0095f910
extern SpinWipe g_unk0095f910;
// GLOBAL: LEGOBATMAN 0x0095f918
extern CrossFade g_unk0095f918;
// GLOBAL: LEGOBATMAN 0x0095f920
extern BlackCrossFade g_unk0095f920;
// GLOBAL: LEGOBATMAN 0x009cabec
extern FadeSystem *g_unk009cabec;
// GLOBAL: LEGOBATMAN 0x00936e34
extern i32 g_unk00936e34;
// GLOBAL: LEGOBATMAN 0x00ad10a4
extern i32 g_unk00ad10a4;
// GLOBAL: LEGOBATMAN 0x00962144
extern i32 g_unk00962144;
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
struct LEVELSPLINE {
  struct nugscn_s **scene;
  const char *name;
  u16 min_points;
  u16 max_points;
  i16 level;
  i16 area;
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
// GLOBAL: LEGOBATMAN 0x00ab06e0
extern void (*g_unk00ab06e0)();
// GLOBAL: LEGOBATMAN 0x00acb820
extern i32 CHARCOUNT;
struct GAMECHARACTERDATA_s;
// GLOBAL: LEGOBATMAN 0x00acb82c
extern GAMECHARACTERDATA_s *GCDataList;
// GLOBAL: LEGOBATMAN 0x00acb81c
extern CHARACTERDATA *CDataList;
struct CHARFIXUP_s {
  char *name;
  i16 *id;
};
typedef struct CHARFIXUP_s CHARFIXUP;
extern i16 g_unk009363b4;
extern i16 g_unk009363b8;
extern i16 g_unk009363bc;
extern u16 g_unk009363c4;
extern i16 g_unk009363c0;
extern i16 g_unk009363c8;
extern u16 g_unk009363cc;
extern i16 g_unk009363d4;
extern i16 g_unk009363e0;
extern u16 dat_009363e4;
extern u16 g_unk009363e8;
extern i16 g_unk009363ec;
extern i16 g_unk009363f4;
extern u16 g_unk009363f8;
extern i16 g_unk009363fc;
extern i16 g_unk00936400;
extern i16 g_unk00936404;
extern i16 g_unk00936408;
extern i16 g_unk0093640c;
extern i16 g_unk00936410;
extern i16 g_unk00936414;
extern i16 g_unk00936418;
extern i16 g_unk0093641c;
extern i16 g_unk00936420;
extern u16 g_unk0093642c;
extern i16 g_unk00936434;
extern i16 g_unk00936438;
extern i16 g_unk0093643c;
extern u16 g_unk00936440;
extern u16 g_unk00936444;
extern u16 g_unk00936448;
extern i16 g_unk00936454;
extern i16 g_unk00936458;
extern u16 g_unk00936460;
extern i16 id_BAT;
extern i16 g_unk0093646c;
extern u16 g_unk00936470;
extern u16 g_unk00936474;
extern u16 g_unk00936478;
extern i16 g_unk0093647c;
extern i16 g_unk00936480;
extern u16 g_unk00936484;
extern u16 g_unk00936488;
extern u16 g_unk0093648c;
extern u16 g_unk00936490;
extern i16 g_unk00936494;
extern i16 g_unk00936498;
// GLOBAL: LEGOBATMAN 0x009364a0
extern i16 g_unk009364a0;
extern i16 id_DRAGBOMBGROUND;
extern i16 id_DRAGBOMBAIR;
extern i16 id_DRAGBOMBWATER;
extern i16 id_DRAGBOMBLAND;
extern i16 id_DRAGBOMBSPACE;
extern u16 g_unk009364b8;
extern u16 g_unk009364c0;
extern u16 g_unk009364c4;
extern u16 g_unk009364c8;
extern u16 g_unk009364cc;
extern i16 g_unk009364d0;
extern u16 g_unk009364d4;
extern u16 g_unk009364d8;
extern u16 g_unk009364dc;
extern u16 g_unk009364e0;
extern u16 g_unk009364e4;
extern i16 g_unk009364e8;
extern u16 g_unk009364ec;
extern u16 g_unk009364f0;
// GLOBAL: LEGOBATMAN 0x009364f4
extern i16 g_unk009364f4;
extern u16 g_unk009364f8;
extern u16 g_unk009364fc;
extern i16 g_936500;
extern i16 g_unk00936510;
extern u16 g_unk00936504;
extern u16 g_unk00936508;
extern u16 g_unk0093650c;
extern u16 g_unk00936534;
extern u16 g_unk00936530;
extern u16 g_unk00936514;
extern u16 MoveAimCharacterId;
extern i16 g_unk00936538;
// GLOBAL: LEGOBATMAN 0x0093653c
extern i16 g_unk0093653c;
extern u16 g_unk00936540;
extern u16 g_unk00936544;
extern u16 g_unk00936548;
extern u16 g_93654c;
extern i16 g_unk00936550;
extern i16 g_unk00936554;
extern i16 g_unk00936558;
extern u16 g_unk0093655c;
extern u16 g_unk00936560;
extern u16 g_unk00936564;
// GLOBAL: LEGOBATMAN 0x00936578
extern CHARFIXUP g_unk00936578[112];
// GLOBAL: LEGOBATMAN 0x009363bc
extern i16 g_unk009363bc;
// GLOBAL: LEGOBATMAN 0x009363c0
extern i16 g_unk009363c0;
// GLOBAL: LEGOBATMAN 0x009363b0
extern i16 g_9363b0[2];
// GLOBAL: LEGOBATMAN 0x00937394
extern CHARVARIANT g_unk00937394[14];
struct CHEATENTRY_s {
  CHEAT_s *cheat;
  i32 price;
  char code[7];
  i8 b0f;
  char *name;
  i16 *text_id;
  u8 enabled;
  i8 b19;
};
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
struct AREADATA_s;
// GLOBAL: LEGOBATMAN 0x00aca554
extern AREADATA_s *ADataList;
// GLOBAL: LEGOBATMAN 0x00aca560
extern i32 AREACOUNT;
struct EDATA_s;
// GLOBAL: LEGOBATMAN 0x00ad11c0
extern EDATA_s *EDataList;
// GLOBAL: LEGOBATMAN 0x00ad11c4
extern i32 EPISODECOUNT;
// GLOBAL: LEGOBATMAN 0x009363b4
extern i16 g_unk009363b4;
// GLOBAL: LEGOBATMAN 0x009363b8
extern i16 g_unk009363b8;
struct SGO_Action_s;
// GLOBAL: LEGOBATMAN 0x00942cb0
extern SGO_Action_s *g_unk00942cb0;
struct EXTRAACTIONDATA_s {
  char *name; // 0x00
  i32 action; // 0x04
};
// GLOBAL: LEGOBATMAN 0x00942cb8
EXTRAACTIONDATA_s g_unk00942cb8[38] = {
    {"run1", 3},
    {"idle1", 1},
    {"interface1", 24},
    {"deactivated1", 65},
    {"fall1", 5},
    {"fire1", 2},
    {"force1", 11},
    {"walk1", 0},
    {"tiptoe1", 4},
    {"jump1", 6},
    {"land1", 7},
    {"shoot1", 22},
    {"block", 26},
    {"takehit1", 61},
    {"punch", 81},
    {"punch1", 81},
    {"punch2", 85},
    {"punch3", 86},
    {"trooperaccess", 69},
    {"throw1", 101},
    {"hunteraccess", 70},
    {"stun1", 167},
    {"stunned1", 170},
    {"ride", 108},
    {"stun_die", 186},
    {"ride_generic", 108},
    {"ride_generic_offset", 112},
    {"ride_armsbyside", 131},
    {"ride_stickfront", 132},
    {"ride_stickside", 134},
    {"ride_bike", 193},
    {"ride_standing", 194},
    {"ride_scooter", 195},
    {"ride_ws_idle", 196},
    {"ride_ws_walk", 197},
    {"ride_ws_attack", 297},
    {"ride_ws_attack2", 298},
    {0, 0},
};
struct GIZAIMESSAGESYS_s;
// GLOBAL: LEGOBATMAN 0x00ad210c
extern GIZAIMESSAGESYS_s *gizaimessagesys;
class SfxThingManager;
// GLOBAL: LEGOBATMAN 0x00ad2a50
extern SfxThingManager *g_sfxThingManager;
// GLOBAL: LEGOBATMAN 0x00ad7448
extern vufnt_s *SmartTextFont;
// GLOBAL: LEGOBATMAN 0x00ad7434
extern vufnt_s *QFont2D;

#define THINGS_BUF (&permbuffer_ptr)
#define THINGS_END (&permbuffer_end)

// FUNCTION: LEGOBATMAN 0x004f7d80
static void Unk_004f7d80(i32 show_legal) {
  if (Text_Language == 0)
    Text_LoadFont("stuff\\text\\batman_font_j", THINGS_BUF, THINGS_END);
  else
    Text_LoadFont("stuff\\text\\batman_font", THINGS_BUF, THINGS_END);
  while (g_unk009cd0d0 != 3) {
  }
  Text_InitStringTable(0x3e8, THINGS_BUF, THINGS_END);
  Text_InitTable(g_unk009443b8, 0, 0x3e7);
  Text_LoadStrings(THINGS_BUF, THINGS_END);
  Text_InitDefaultStrings();
  g_unk009cd0d4 = 1;
  if (show_legal != 0)
    Unk_004f5e40();
  NuStringFilterLoad("stuff\\text\\badwords.txt", THINGS_BUF, permbuffer_end);
  g_unk00a958fc = ConfigureMusic("audio\\music.txt", THINGS_BUF, THINGS_END);
  SfxSetFileTable((sfx_file_info_s *)g_unk00a958fc);
  InitSfx(THINGS_BUF, permbuffer_end, "Audio\\Audio.cfg");
  g_unk009cced8 = 1;
  FUN_005a5470((i32)THINGS_BUF, *(i32 *)THINGS_END);
  OldLevelHackData = GameBufferAlloc(THINGS_BUF, THINGS_END, 0x80);
  LevelHackData = GameBufferAlloc(THINGS_BUF, THINGS_END, 0x80);
  LevelHackDataSize = 0;
  ((void (*)(variptr_u *, variptr_u))FUN_004a77c0)(THINGS_BUF, permbuffer_end);
  FadeSys.Init();
  FadeSys.AddFade((FadeBase *)&g_unk0095f8f0);
  FadeSys.AddFade((FadeBase *)&g_unk0095f8f8);
  FadeSys.AddFade((FadeBase *)&g_unk0095f900);
  FadeSys.AddFade((FadeBase *)&g_unk0095f908);
  FadeSys.AddFade((FadeBase *)&g_unk0095f918);
  FadeSys.AddFade((FadeBase *)&g_unk0095f910);
  FadeSys.AddFade((FadeBase *)&g_unk0095f920);
  g_unk009cabec = &FadeSys;
  if (g_unk00936e34 != 0) {
    g_unk00ad10a4 = 1;
    g_unk00962144 = 0;
  }
  LevelObjects_InitForGame((LEVELOBJECT *)g_unk00938378, THINGS_BUF, THINGS_END,
                           0x2ee, 0x1f40);
  LevelSplines_InitForGame(g_unk009381d8);
  LoadPermLoadSaveIconScene();
  g_unk00944054->FUN_004f6ad0((int *)THINGS_BUF, (int)THINGS_END, 0x200);
  SfxThingManager_Create();
  RegisterLswGizmoTypes(THINGS_BUF, THINGS_END);
  GameAnimSys_AllocateLevelProgressData(THINGS_BUF, THINGS_END, 0x280, 0xc);
  ((void (*)(variptr_u *, variptr_u *))FUN_00481af0)(THINGS_BUF, THINGS_END);
  Status_LoadVec();
  g_unk00ab06e0 = ((void (*)())GizObstacle_SetDefaultSFXFn_BATMAN);
  FUN_00477ec0();
  SetProceduralAnimationFn(NuAnimBuffProceduralAnimation);
  CDataList =
      ConfigureCharacterList("chars\\chars.txt", THINGS_BUF, THINGS_END, 0x148,
                             &CHARCOUNT, 0x240, (void **)&GCDataList);
  CharScenes_Init(THINGS_BUF, THINGS_END);
  IconScenes_Init("stuff\\icons\\", THINGS_BUF, THINGS_END);
  FixUpCharacters(g_unk00936578);
  MiniKits_Init(THINGS_BUF, THINGS_END);
  CharacterBitsAlloc((u32 *)THINGS_BUF);
  g_9363b0[0] = g_unk009363bc;
  g_9363b0[1] = g_unk009363c0;
  SetPlayerIDs(g_9363b0[0], g_9363b0[1]);
  CharVariants_Init(g_unk00937394, 0xe);
  CheatSys_Init(g_unk00937dc8);
  LDataList = Levels_ConfigureList("levels\\levels.txt", THINGS_BUF, THINGS_END,
                                   0x16d, &LEVELCOUNT, FUN_004ab800);
  FixUpLevels();
  (*(AREAX **)&ADataList) = Areas_ConfigureList("levels\\areas.txt", THINGS_BUF,
                                                THINGS_END, 0x48, &AREACOUNT);
  FUN_004ab9d0();
  (*(EpisodeRec **)&EDataList) = Episodes_ConfigureList(
      "levels\\episodes.txt", THINGS_BUF, THINGS_END, 6, &EPISODECOUNT);
  Customiser::Configure("chars\\weirdo\\customiser_data.txt", THINGS_BUF,
                        THINGS_END, g_unk009363b4, g_unk009363b8, 0xc, 0x12,
                        0xf, LevelObject_FindIndexFromName);
  FUN_00434120();
  InitGameAfterConfig();
  CutScenes_ConfigureList("cut\\cutscenes.txt", THINGS_BUF, permbuffer_end);
  CutScenePlayer_Configure("cut\\clips.txt", THINGS_BUF, THINGS_END,
                           &g_unk009cd834, &g_unk009cd838, &g_unk009cd83c,
                           &g_unk009cd840, &g_unk009cd844, &g_unk009cd848,
                           &g_unk009cd84c);
  APICharacterSysInit(THINGS_BUF, permbuffer_end, CHARCOUNT, 0x30, 0x1a3, 0x900,
                      (APICHARDATA *)CDataList, FUN_0063e9b0);
  SetActionInfo((ACTIONINFO_s *)g_unk00942cb0, g_unk00942cb8);
  ((void (*)(char *, variptr_u *, variptr_u))CharPivot_Init)(
      "chars\\pivots.txt", THINGS_BUF, permbuffer_end);
  (*(GIZAIMESSAGESYS **)&gizaimessagesys) =
      CreateGizAIMessageSys(THINGS_BUF, THINGS_END, 0x40);
  *(u32 *)THINGS_BUF = (*(u32 *)THINGS_BUF + 0xf) & ~0xfu;
  LoadVersionName("stuff\\version.txt");
  if (g_unk009c5a04 != 0)
    BackDrop_Init("stuff\\starfield.gsc", THINGS_BUF, THINGS_END);
  LoadPerm1();
  Unk_004f7920();
  Game_Configure("stuff\\game.txt", THINGS_BUF, permbuffer_end, 1);
  ((void (*)(variptr_u *, variptr_u))CopyTables_005f9580)(THINGS_BUF,
                                                          permbuffer_end);
  ((void(__fastcall *)(void *))Unk_00674c30)(g_sfxThingManager);
  Unk_004db8e0();

  PC_CONTROL_CONFIG config;
  memset(&config, 0, sizeof(config));
  vufnt_s *font = SmartTextFont;
  u8 keys[4] = {0x3b, 0x3c, 1, 0};
  config.font = font != NULL ? font : QFont2D;
  config.draw_background = (void (*)(f32, f32, f32))FUN_004f6860;
  config.rows = NULL;
  config.play_sound = FUN_00408830;
  config.blocked_keys = (const char *)keys;
  PcControlRegister(&config, THINGS_BUF, THINGS_END);
  PcInput_SetValue_0051dfd0((i32)_UCToString);
  PcInput_SetValue_0051ff70((i32)PcInputCommandAllowed);
  permbuffer_ptr.void_ptr = (void *)((permbuffer_ptr.addr + 0xf) & ~0xf);
  g_unk00944098 = 1;
}

struct MENU;
struct vufnt_s;
struct BGPROCREQ;
extern "C" void CreateFadeMaterials(void);
APIOBJECTSYS_s *APIObjectSysInit(i32 size, variptr_u *buf, variptr_u *buf_end);
void Unk_005a0e30(void);
void InitPanel(i32 flag);
i32 NuQFntSetCoordinateSystem(i32 mode);
BGPROCREQ *bgPostRequest(void *fn, void *param, void *data, int size);
void NuFrameBegin(void);
f32 NuFrameEnd(void);
void ReadPads(void);
void FUN_004b3560(GAMEPAD_s *pad, i32 check_buttons);
struct TIMER_s;
void UpdateTimer(TIMER_s *timer);
void NuSound3Update();
void __fastcall NuMusic_Process_005380f0(NuMusic *music, f32 delta);
vufnt_s *Text_IsFontLoaded(void);
struct menu_s;
menu_s *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused);
i32 NuRndrBeginScene(i32 flags);
void NuRndrEndScene(void);
void NuRndrGradClear(i32 clear_flags, i32 top_colour, i32 bottom_colour,
                     f32 depth);
void FUN_004a9c60(f32 a);
i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);
void DrawMenu(i32 paused);
void IntroText_Draw(f32 alpha);
void CutScenes_InitSystem(i32 system);
// GLOBAL: LEGOBATMAN 0x00940f40
extern i32 g_unk00940f40;
// GLOBAL: LEGOBATMAN 0x009cac38
extern i32 g_unk009cac38;
// GLOBAL: LEGOBATMAN 0x009696f0
extern numtx_s numtx_identity; // identity
// GLOBAL: LEGOBATMAN 0x00ab0950
extern i32 GAMEDEMO;
// GLOBAL: LEGOBATMAN 0x00a97ba8
extern i32 readpads_always;
// GLOBAL: LEGOBATMAN 0x00a95ff0
extern TIMER g_unk00a95ff0;
// GLOBAL: LEGOBATMAN 0x00ad6974
extern i32 menu_flash;
// GLOBAL: LEGOBATMAN 0x0099e384
extern i32 g_unk0099e384;
// GLOBAL: LEGOBATMAN 0x00ad341c
extern i32 saveload_status;
// GLOBAL: LEGOBATMAN 0x00a9601c
extern f32 g_unk00a9601c;
// GLOBAL: LEGOBATMAN 0x00acb714
extern i32 CUTSTOPGAME;

// GLOBAL: LEGOBATMAN 0x00936f04
CutDrawSystem g_unk00936f04 = {&g_unk00936f10[CHEAT_DISGUISES], 0xffffffff,
                               0xce};

// The start-up screens: shows the legal/logo objects, each faded in, held and
// faded out in turn, while Unk_004f7d80 loads the permanent data in the
// background. Without them the data is loaded in the foreground.
// FUNCTION: LEGOBATMAN 0x004f84b0
void FUN_004f84b0(void) {
  WORLDINFO_s *world;
  FUN_004f53f0();
  CreateFadeMaterials();
  if (g_unk009cced4 == 0) {
    g_unk009cced0 = APIObjectSysInit(0x1648, THINGS_BUF, THINGS_END);
  }
  ((void (*)(i32))Unk_005a0e30)(1);
  g_unk00944098 = 0;
  g_unk009cced8 = 0;
  world = WORLD;
  WORLD = NULL;
  if (g_unk00940f40 != 0 && g_unk009cac38 == 0) {
    SpecialSlot save_icon;
    SpecialSlot legal;
    SpecialSlot logo;
    HintMtx save_icon_mtx;
    SpecialMtx legal_mtx;
    SpecialMtx logo_mtx;
    nuvec_s scale;
    f32 save_icon_time;
    f32 menu_time;
    f32 card_time;
    f32 legal_time;
    f32 logo_time;
    f32 intro_time;
    f32 elapsed;
    f32 fade_out;
    f32 alpha;
    FRAMETIME = g_unk00a95fe4;
    elapsed = 0.0f;
    fade_out = g_unk0094414c;
    *(SpecialMtx *)((Unk4f4ea0Cam *)pNuCam) = (*(SpecialMtx *)&numtx_identity);
    ((Cam4f5ae0 *)pNuCam)->f4c = 0.15f;
    ((Cam4f5ae0 *)pNuCam)->f50 = 10000.0f;
    NuCameraSet((i32)((Unk4f4ea0Cam *)pNuCam));
    InitPanel(((Unk4f4ea0Game *)Game_)->f10);
    NuQFntSetCoordinateSystem(3);
    memset(&save_icon, 0, sizeof(save_icon));
    scale.x = scale.y = scale.z = 0.125f;
    NuMtxSetScale((numtx_s *)&save_icon_mtx, &scale);
    save_icon_mtx.m[3][2] = 1.0f;
    save_icon_time = Unk_004f4e70(2.5f);
    g_unk009cd0d0 = 3;
    menu_time = 0.0f;
    card_time = 0.0f;
    if (GAMEDEMO != 0) {
      card_time = Unk_004f4e70(0.2f);
    }
    memset(&legal, 0, sizeof(legal));
    legal_time = 0.0f;
    if (g_unk00a96070 == 0) {
      logo_time = 0.0f;
    } else {
      logo_time = Unk_004f4e70(4.0f);
    }
    g_unk009cd0d8 = 0.0f;
    memset(&logo, 0, sizeof(logo));
    memset(g_unk009ccee0, 0, sizeof(g_unk009ccee0));
    intro_time = Unk_004f4e70(3.0f);
    bgPostRequest((void *)Unk_004f7d80, NULL, NULL, 0);
    while (g_unk00944098 == 0 || fade_out > 0.0f) {
      NuFrameBegin();
      readpads_always = 1;
      ReadPads();
      FUN_004b3560(GamePad, 0);
      Unk_004f5740(legal_time, logo_time);
      if (g_unk009ccedc != NULL && legal_time >= Unk_004f4e70(5.0f) &&
          logo_time >= Unk_004f4e70(4.0f) &&
          g_unk009cd0d8 < g_unk0094413c + g_unk00944140 + 0.1f) {
        if (g_unk009cd0d8 < g_unk0094413c) {
          g_unk009cd0d8 += FRAMETIME;
          if (g_unk009cd0d8 > g_unk0094413c) {
            g_unk009cd0d8 = g_unk0094413c;
          }
        } else if (g_unk00944098 != 0) {
          g_unk009cd0d8 += FRAMETIME;
        }
      }
      elapsed += FRAMETIME;
      UpdateTimer(&g_unk00a95ff0);
      menu_flash =
          NuFmod(g_unk00a95ff0.time_elapsed_mod_seconds, 0.2f) < 0.1f ? 1 : 0;
      if (g_unk00a28b4c == 0) {
        NuSound3Update();
        NuMusic_Process_005380f0(&music_man, FRAMETIME);
      }
      if (save_icon_time < Unk_004f4e70(2.5f) && g_unk00a958b4 != NULL) {
        if (save_icon_time == 0.0f &&
            !NuSpecialExistsFn((nuhspecial_s *)&save_icon)) {
          if (!NuSpecialFind((nugscn_s *)g_unk00a958b4,
                             (nuhspecial_s *)&save_icon, g_unk00938378[0].name,
                             1)) {
            save_icon_time = Unk_004f4e70(2.5f);
          }
        } else {
          save_icon_time += FRAMETIME;
          if (save_icon_time > Unk_004f4e70(2.5f)) {
            save_icon_time = Unk_004f4e70(2.5f);
          }
        }
      }
      if (menu_time < g_unk00944148 + g_unk0094414c &&
          save_icon_time >= Unk_004f4e70(2.5f) && Text_IsFontLoaded()) {
        if (g_unk009cd0d0 == 0) {
          NewMenuBatte(7, 0, -1);
          FadeSys.fade = -1.0f;
          g_unk009cd0d0 = 1;
        }
        if (g_unk009cd0d0 == 1 && g_unk0099e384 == 0) {
          g_unk009cd0d0 = 2;
        }
        if (g_unk009cd0d0 == 2) {
          menu_time += FRAMETIME;
          if (menu_time >= g_unk00944148 + g_unk0094414c) {
            g_unk009cd0d0 = 3;
          }
        }
      }
      if (card_time < Unk_004f4e70(0.2f) &&
          save_icon_time >= Unk_004f4e70(2.5f) && g_unk009cd0d0 == 3 &&
          g_unk009cd0d4 != 0 && saveload_status == 1 && g_unk0099e384 == 0) {
        card_time += FRAMETIME;
        if (card_time >= Unk_004f4e70(0.2f)) {
          card_time = Unk_004f4e70(0.2f);
        }
      }
      if (legal_time < Unk_004f4e70(5.0f) &&
          save_icon_time >= Unk_004f4e70(2.5f) && g_unk009cd0d0 == 3 &&
          card_time >= Unk_004f4e70(0.2f) && g_unk009cd0c4 != 0) {
        if (legal_time == 0.0f && !NuSpecialExistsFn((nuhspecial_s *)&legal)) {
          if (g_unk009cd0c0 == NULL || !FUN_004f6080(&legal_mtx, &legal)) {
            legal_time = Unk_004f4e70(5.0f);
          }
        } else {
          legal_time += FRAMETIME;
          if (legal_time > Unk_004f4e70(5.0f)) {
            legal_time = Unk_004f4e70(5.0f);
          }
        }
      }
      if (logo_time < Unk_004f4e70(4.0f) &&
          save_icon_time >= Unk_004f4e70(2.5f) && g_unk009cd0d0 == 3 &&
          card_time >= Unk_004f4e70(0.2f) && legal_time >= Unk_004f4e70(5.0f) &&
          g_unk009cd0c4 != 0) {
        if (logo_time == 0.0f && !NuSpecialExistsFn((nuhspecial_s *)&logo)) {
          if (g_unk009cd0c8 == NULL ||
              !FindSpecialMtx_004f6180(&logo, &logo_mtx)) {
            logo_time = Unk_004f4e70(4.0f);
          }
        } else {
          logo_time += FRAMETIME;
          if (logo_time > Unk_004f4e70(4.0f)) {
            logo_time = Unk_004f4e70(4.0f);
          }
        }
      }
      if (intro_time < Unk_004f4e70(3.0f) &&
          save_icon_time >= Unk_004f4e70(2.5f) && g_unk009cd0d0 == 3 &&
          card_time >= Unk_004f4e70(0.2f) && legal_time >= Unk_004f4e70(5.0f) &&
          g_unk009cd0bc >= 0.1f && logo_time >= Unk_004f4e70(4.0f) &&
          Text_IsFontLoaded() && g_unk009cd0d4 != 0) {
        intro_time += FRAMETIME;
        if (intro_time > Unk_004f4e70(3.0f)) {
          intro_time = Unk_004f4e70(3.0f);
        }
      }
      if (g_unk00944098 != 0 && save_icon_time >= Unk_004f4e70(2.5f) &&
          g_unk009cd0d0 == 3 && card_time >= Unk_004f4e70(0.2f) &&
          legal_time >= Unk_004f4e70(5.0f) && logo_time >= Unk_004f4e70(4.0f) &&
          g_unk009cd0bc >= 0.1f && intro_time >= Unk_004f4e70(3.0f) &&
          g_unk009cd0d8 >= g_unk00944140 + g_unk0094413c) {
        fade_out -= FRAMETIME;
        if (fade_out < 0.0f) {
          fade_out = 0.0f;
        }
      }
      NuRndrBeginScene(1);
      NuRndrGradClear(0xf00, 0x80000000, 0x80000000, 1.0f);
      Unk_004f5ae0();
      *(SpecialMtx *)((Unk4f4ea0Cam *)pNuCam) =
          (*(SpecialMtx *)&numtx_identity);
      FUN_004f4ea0();
      ((Cam4f5ae0 *)pNuCam)->f4c = 0.15f;
      ((Cam4f5ae0 *)pNuCam)->f50 = 10000.0f;
      NuCameraSet((i32)((Unk4f4ea0Cam *)pNuCam));
      if (fade_out >= 0.1f && g_unk0094419c > 0.0f) {
        if (fade_out < g_unk0094414c) {
          alpha = (fade_out - 0.1f) / (g_unk0094414c - 0.1f);
        } else if (g_unk0094419c < 0.25f) {
          alpha = g_unk0094419c * 4.0f;
        } else {
          alpha = 1.0f;
        }
        alpha *=
            NuSinApprox((i32)(NuFmod(g_unk0094419c, 0.5f) * 2.0f * 65536.0f)) *
                0.1f +
            0.9f;
        FUN_004a9c60(alpha);
      }
      if (fade_out == g_unk0094414c) {
        alpha = FUN_004f6970(save_icon_time, 2.5f);
        if (alpha > 0.0f) {
          NuSpecialDrawAtAlpha((nuhspecial_s *)&save_icon,
                               (numtx_s *)&save_icon_mtx, alpha);
        }
        DrawMenu(0);
        alpha = FUN_004f6970(legal_time, 5.0f);
        if (alpha > 0.0f) {
          NuSpecialDrawAtAlpha((nuhspecial_s *)&legal, (numtx_s *)&legal_mtx,
                               alpha);
        }
        alpha = FUN_004f6970(logo_time, 4.0f);
        if (alpha > 0.0f) {
          NuSpecialDrawAtAlpha((nuhspecial_s *)&logo, (numtx_s *)&logo_mtx,
                               alpha);
        }
        FUN_004f4720(elapsed, g_unk009cd0d8);
        alpha = FUN_004f6970(intro_time, 3.0f);
        if (alpha > 0.0f) {
          IntroText_Draw(alpha);
        }
      }
      NuRndrEndScene();
      FRAMETIME = NuFrameEnd();
      if (FRAMETIME > g_unk00a9601c && CUTSTOPGAME == 0) {
        FRAMETIME = g_unk00a9601c;
      }
    }
    FUN_004f6130();
    if (g_unk009cd0c8 != NULL) {
      NuGScnRemove((nugscn_s *)g_unk009cd0c8);
      g_unk009cd0c8 = NULL;
    }
    WORLD = world;
  } else {
    g_unk009cd0d0 = 3;
    Unk_004f7d80(0);
    if (g_unk009cd0c0 != NULL) {
      NuGScnRemove((nugscn_s *)g_unk009cd0c0);
      g_unk009cd0c0 = NULL;
    }
    FUN_004f4e40();
    FUN_004f5d40();
    if (g_unk009cd0c8 != NULL) {
      NuGScnRemove((nugscn_s *)g_unk009cd0c8);
      g_unk009cd0c8 = NULL;
    }
    WORLD = world;
  }
  CutScenes_InitSystem((i32)&g_unk00936f04);
}

// FUNCTION: LEGOBATMAN 0x004f9840
void Unk_004f9840(void) {}
