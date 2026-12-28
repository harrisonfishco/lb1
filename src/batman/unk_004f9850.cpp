// batman/unk_004f9850.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "unk_004f9850.h"
#include "../gameapi/emptystring_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "batman_types.h"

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
extern i16 g_unk009cd85c;
extern i16 g_unk009cd860;
extern i16 g_unk009cd864;
extern i16 g_unk009cd868;
extern i16 g_unk009cd870;
extern i16 g_unk009cd874;
extern i16 g_unk009cd87c;
extern i16 g_unk009cd880;
extern i16 g_unk009cd888;
extern i16 g_unk009cd88c;
extern i16 g_unk009cd890;
extern i16 g_unk009cd898;
extern i16 g_unk009cd89c;
extern i16 g_unk009cd8a0;
extern i16 g_unk009cd8a4;
extern i16 g_unk009cd8a8;
extern i16 g_unk009cd8b4;
extern i16 g_unk009cd8bc;
extern i16 g_unk009cd8c4;
extern i16 g_unk009cd8c8;
extern i16 g_unk009cd8cc;
extern i16 g_unk009cd8d4;
extern i16 g_unk009cd8d8;
extern i16 g_unk009cd8dc;
extern i16 g_unk009cd8e0;
extern i16 g_unk009cd8e4;
extern i16 g_unk009cd8e8;
extern i16 g_unk009cd8ec;
extern i16 g_unk009cd8f0;
extern i16 g_unk009cd8f4;
extern i16 g_unk009cd8fc;
extern i16 g_unk009cd900;
extern i16 g_unk009cd904;
extern i16 g_unk009cd908;
extern i16 g_unk009cd90c;
extern i16 g_unk009cd910;
extern i16 g_unk009cd914;
extern i16 g_unk009cd91c;
extern i16 g_unk009cd920;
extern i16 g_unk009cd924;
extern i16 g_unk009cd92c;
extern i16 g_unk009cd930;
extern i16 g_unk009cd934;
extern i16 g_unk009cd93c;
extern i16 g_unk009cd940;
extern i16 g_unk009cd944;
extern i16 g_unk009cd948;
extern i16 g_unk009cd94c;
extern i16 g_unk009cd950;
extern i16 g_unk009cd954;
extern i16 g_unk009cd958;
extern i16 g_unk009cd960;
extern i16 g_unk009cd964;
extern i16 g_unk009cd968;
extern i16 g_unk009cd96c;
extern i16 g_unk009cd970;
extern i16 g_unk009cd974;
extern i16 g_unk009cd978;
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
extern i16 g_unk009cda94;
extern i16 g_unk009cda9c;
extern i16 g_unk009cdaa0;
extern i16 g_unk009cdaa4;
extern i16 g_unk009cdaa8;
extern i16 g_unk009cdaac;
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
extern i16 tACCEPT;
extern i16 tAUDIOVOLUME;
extern i16 tBACK;
extern i16 tLEVEL;
extern i16 tMUSIC;
extern i16 tOFF;
extern i16 tON;
extern i16 tOPT_EXTRA;
extern "C" i16 g_unk009cd850;
extern "C" i16 g_unk009cd854;
extern "C" i16 g_unk009cd858;
extern "C" i16 g_unk009cd86c;
extern "C" i16 g_unk009cd878;
extern "C" i16 g_unk009cd884;
extern "C" i16 g_unk009cd894;
extern "C" i16 g_unk009cd8d0;
extern "C" i16 g_unk009cd8f8;
extern "C" i16 g_unk009cd928;
extern "C" i16 g_unk009cd938;
extern "C" i16 g_unk009cda8c;
extern "C" i16 g_unk009cda90;
extern "C" i16 g_unk009cda98;
extern i16 g_unk009cd6cc;
extern i16 g_unk009cd6d0;
extern i16 g_unk009cd6d4;
extern i16 g_unk009cd6d8;
extern i16 g_unk009cd6dc;
extern i16 g_unk009cd6e0;
extern i16 tNULL;
extern i16 tUNKNOWN;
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
// GLOBAL: LEGOBATMAN 0x0099e3e8
extern char *g_unk0099e3e8;
// GLOBAL: LEGOBATMAN 0x0099e3ec
extern char *g_unk0099e3ec;
// GLOBAL: LEGOBATMAN 0x0099e3f0
extern char *g_unk0099e3f0;
// GLOBAL: LEGOBATMAN 0x0099e3f4
extern char *g_unk0099e3f4;
// GLOBAL: LEGOBATMAN 0x0099e3f8
extern char *g_unk0099e3f8;
// GLOBAL: LEGOBATMAN 0x0099e3fc
extern char *g_unk0099e3fc;
typedef struct LANGUAGEDATA_s {
  i32 language;
  char *name;
} LANGUAGEDATA;

// GLOBAL: LEGOBATMAN 0x00944cd0
LANGUAGEDATA g_unk00944cd0[] = {{2, g_unk0099e3e8},
                                {5, g_unk0099e3ec},
                                {4, g_unk0099e3f0},
                                {7, g_unk0099e3f4},
                                {6, g_unk0099e3f8},
                                {10, g_unk0099e3fc},
                                {-1, 0}};
// GLOBAL: LEGOBATMAN 0x0095eb68
extern char *txt_NULL;
// GLOBAL: LEGOBATMAN 0x0095eb6c
extern char *txt_UNKNOWN;

// FUNCTION: LEGOBATMAN 0x004f9850
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Batman's text.cpp game half (saga legoapi/menus/core/text.cpp):
// Text_SetLanguage_Game, Text_InitDefaultStrings, then Text_DecodeButtons.

// GLOBAL: LEGOBATMAN 0x0095eba0
extern f32 INTROTEXT_Y;
// GLOBAL: LEGOBATMAN 0x0095eb9c
extern f32 INTROTEXT_SCALE;

// saga's table with Batman's language numbers; case order from the jump
// targets.
// FUNCTION: LEGOBATMAN 0x004f9880
void Text_SetLanguage_Game(i32 language) {
  switch (language) {
  case 4:
    INTROTEXT_Y = 0.13f;
    INTROTEXT_SCALE = 0.575f;
    break;
  case 5:
    INTROTEXT_Y = 0.115f;
    INTROTEXT_SCALE = 0.5f;
    break;
  case 6:
    INTROTEXT_Y = 0.14f;
    INTROTEXT_SCALE = 0.61f;
    break;
  case 10:
    INTROTEXT_Y = 0.15f;
    INTROTEXT_SCALE = 0.67f;
    break;
  case 7:
    INTROTEXT_Y = 0.17f;
    INTROTEXT_SCALE = 0.76f;
    break;
  default:
    INTROTEXT_Y = 0.175f;
    INTROTEXT_SCALE = 0.79f;
    break;
  }
}

// GLOBAL: LEGOBATMAN 0x00a957f8
extern char **TTab;
// GLOBAL: LEGOBATMAN 0x009cd6c4
extern i16 tNULL;
// GLOBAL: LEGOBATMAN 0x009cd6c8
extern i16 tUNKNOWN;
// GLOBAL: LEGOBATMAN 0x009cd6cc
extern i16 g_unk009cd6cc;
// GLOBAL: LEGOBATMAN 0x009cd6d0
extern i16 g_unk009cd6d0;
// GLOBAL: LEGOBATMAN 0x009cd6d4
extern i16 g_unk009cd6d4;
// GLOBAL: LEGOBATMAN 0x009cd6d8
extern i16 g_unk009cd6d8;
// GLOBAL: LEGOBATMAN 0x009cd6dc
extern i16 g_unk009cd6dc;
// GLOBAL: LEGOBATMAN 0x009cd6e0
extern i16 g_unk009cd6e0;

// from saga legoapi/menus/core/text.cpp (the language names are the six
// after tUNKNOWN)
// FUNCTION: LEGOBATMAN 0x004f9980
void Text_InitDefaultStrings(void) {
  TTab[tNULL] = txt_NULL;
  TTab[tUNKNOWN] = txt_UNKNOWN;
  TTab[g_unk009cd6cc] = g_unk0099e3e8;
  TTab[g_unk009cd6d0] = g_unk0099e3ec;
  TTab[g_unk009cd6d4] = g_unk0099e3f0;
  TTab[g_unk009cd6d8] = g_unk0099e3f4;
  TTab[g_unk009cd6dc] = g_unk0099e3f8;
  TTab[g_unk009cd6e0] = g_unk0099e3fc;
}

typedef struct vufnt_s VUFNT;
// GLOBAL: LEGOBATMAN 0x00a958a0
union variptr_u;

// FUNCTION: LEGOBATMAN 0x004f9a60
void Text_DecodeButtons(char *in, char *out) {
  if (!NuStrICmp(in, "wibble"))
    NuStrCpy(out, "cross");
}

// GLOBAL: LEGOBATMAN 0x00ad745c
extern i32 create_qfont3dz;

VUFNT *LoadGameFont(char *path, char *name, variptr_u *buf, variptr_u *buf_end,
                    i32 render_plane);
VUFNT *LoadButtonFont(char *path, char *name, variptr_u *buf,
                      variptr_u *buf_end, i32 render_plane);

void TextRegisterButtonMapFn(i32 v);
char *Text_GetLanguagePath(i32 language);
void Text_LoadAndFixUpStrings(unsigned char *filename, unsigned char **buffer,
                              char **table, i32 count);
int NuRegionGet(void);
void MenuLoadTechnicalStrings(char *filepath, char *language, variptr_u *buf,
                              variptr_u buf_end);

// FUNCTION: LEGOBATMAN 0x004f9aa0
void Text_FillInExtendedSaveInfo() {}

// from saga legoapi/menus/core/text.cpp
// FUNCTION: LEGOBATMAN 0x004f9ab0
void Text_LoadStrings(variptr_u *buf, variptr_u *buf_end) {
  unsigned char *string_buffer;
  char language[32];
  char path[256];

  ((void (*)(void (*)(char *, char *)))TextRegisterButtonMapFn)(
      Text_DecodeButtons);
  NuStrCpy(language, Text_GetLanguagePath(Text_Language));
  NuStrCpy(path, "stuff\\text\\");
  NuStrCat(path, language);
  NuStrCat(path, ".txt");
  string_buffer = buf->u8_ptr;
  Text_LoadAndFixUpStrings((unsigned char *)path, &string_buffer, TTab, 1000);
  buf->u8_ptr = string_buffer;
  if (Text_Language == 3 && NuRegionGet() == 2) {
    string_buffer = buf->u8_ptr;
    Text_LoadAndFixUpStrings((unsigned char *)"stuff\\text\\american.txt",
                             &string_buffer, TTab, 1000);
    buf->u8_ptr = string_buffer;
    NuStrCpy(language, "american");
  }
  buf->addr = ((u32)string_buffer + 3) & ~3;
  MenuLoadTechnicalStrings("stuff\\text\\trc.csv", language, buf, *buf_end);
}
