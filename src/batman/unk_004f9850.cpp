// batman/unk_004f9850.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "unk_004f9850.h"
#include "../gameapi/emptystring_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "batman_types.h"

extern i16 g_unk009cc6e4;
extern i16 g_unk009cc6e8;
extern i16 g_unk009cc6ec;
extern i16 g_unk009cc6f0;
extern i16 g_unk009cc6f4;
extern i16 g_unk009cc6f8;
extern i16 g_unk009cc6fc;
extern i16 g_unk009cc700;
extern i16 g_unk009cc704;
extern i16 g_unk009cc708;
extern i16 g_unk009cc70c;
extern i16 g_unk009cc710;
extern i16 g_unk009cc714;
extern i16 g_unk009cc718;
extern i16 g_unk009cc71c;
extern i16 g_unk009cc720;
extern i16 g_unk009cc724;
extern i16 g_unk009cc728;
extern i16 g_unk009cc72c;
extern i16 g_unk009cc730;
extern i16 g_unk009cc734;
extern i16 g_unk009cc738;
extern i16 g_unk009cc73c;
extern i16 g_unk009cc740;
extern i16 g_unk009cc744;
extern i16 g_unk009cc748;
extern i16 g_unk009cc74c;
extern i16 g_unk009cc750;
extern i16 g_unk009cc754;
extern i16 g_unk009cc758;
extern i16 g_unk009cc75c;
extern i16 g_unk009cc760;
extern i16 g_unk009cc764;
extern i16 g_unk009cc768;
extern i16 g_unk009cc76c;
extern i16 g_unk009cc770;
extern i16 g_unk009cc774;
extern i16 g_unk009cc778;
extern i16 g_unk009cc77c;
extern i16 g_unk009cc780;
extern i16 g_unk009cc784;
extern i16 g_unk009cc788;
extern i16 g_unk009cc78c;
extern i16 g_unk009cc790;
extern i16 g_unk009cc794;
extern i16 g_unk009cc798;
extern i16 g_unk009cc7a0;
extern i16 g_unk009cc7a4;
extern i16 g_unk009cc7a8;
extern i16 g_unk009cc7ac;
extern i16 g_unk009cc7b0;
extern i16 g_unk009cc7b4;
extern i16 g_unk009cc7b8;
extern i16 g_unk009cc7bc;
extern i16 g_unk009cc7c0;
extern i16 g_unk009cc82c;
extern i16 g_unk009cc830;
extern i16 g_unk009cc834;
extern i16 g_unk009cc838;
extern i16 g_unk009cc83c;
extern i16 g_unk009cc840;
extern i16 g_unk009cc844;
extern i16 g_unk009cc848;
extern i16 g_unk009cc84c;
extern i16 g_unk009cc85c;
extern i16 g_unk009cc860;
extern i16 g_unk009cc864;
extern i16 g_unk009cc868;
extern i16 g_unk009cc870;
extern i16 g_unk009cc874;
extern i16 g_unk009cc87c;
extern i16 g_unk009cc880;
extern i16 g_unk009cc888;
extern i16 g_unk009cc88c;
extern i16 g_unk009cc890;
extern i16 g_unk009cc898;
extern i16 g_unk009cc89c;
extern i16 g_unk009cc8a0;
extern i16 g_unk009cc8a4;
extern i16 g_unk009cc8a8;
extern i16 g_unk009cc8b4;
extern i16 g_unk009cc8bc;
extern i16 g_unk009cc8c4;
extern i16 g_unk009cc8c8;
extern i16 g_unk009cc8cc;
extern i16 g_unk009cc8d4;
extern i16 g_unk009cc8d8;
extern i16 g_unk009cc8dc;
extern i16 g_unk009cc8e0;
extern i16 g_unk009cc8e4;
extern i16 g_unk009cc8e8;
extern i16 g_unk009cc8ec;
extern i16 g_unk009cc8f0;
extern i16 g_unk009cc8f4;
extern i16 g_unk009cc8fc;
extern i16 g_unk009cc900;
extern i16 g_unk009cc904;
extern i16 g_unk009cc908;
extern i16 g_unk009cc90c;
extern i16 g_unk009cc910;
extern i16 g_unk009cc914;
extern i16 g_unk009cc91c;
extern i16 g_unk009cc920;
extern i16 g_unk009cc924;
extern i16 g_unk009cc92c;
extern i16 g_unk009cc930;
extern i16 g_unk009cc934;
extern i16 g_unk009cc93c;
extern i16 g_unk009cc940;
extern i16 g_unk009cc944;
extern i16 g_unk009cc948;
extern i16 g_unk009cc94c;
extern i16 g_unk009cc950;
extern i16 g_unk009cc954;
extern i16 g_unk009cc958;
extern i16 g_unk009cc960;
extern i16 g_unk009cc964;
extern i16 g_unk009cc968;
extern i16 g_unk009cc96c;
extern i16 g_unk009cc970;
extern i16 g_unk009cc974;
extern i16 g_unk009cc978;
extern i16 g_unk009cc980;
extern i16 g_unk009cc984;
extern i16 g_unk009cc988;
extern i16 g_unk009cc98c;
extern i16 g_unk009cc990;
extern i16 g_unk009cc994;
extern i16 g_unk009cc998;
extern i16 g_unk009cc99c;
extern i16 g_unk009cc9a0;
extern i16 g_unk009cc9ac;
extern i16 g_unk009cc9b0;
extern i16 g_unk009cc9b4;
extern i16 g_unk009cc9b8;
extern i16 g_unk009cc9bc;
extern i16 g_unk009cc9c0;
extern i16 g_unk009cc9c4;
extern i16 g_unk009cc9c8;
extern i16 g_unk009cc9cc;
extern i16 g_unk009cc9d0;
extern i16 g_unk009cc9d4;
extern i16 g_unk009cc9d8;
extern i16 g_unk009cc9dc;
extern i16 g_unk009cc9e8;
extern i16 g_unk009cc9ec;
extern i16 g_unk009cc9f0;
extern i16 g_unk009cc9f4;
extern i16 g_unk009cc9f8;
extern i16 g_unk009cc9fc;
extern i16 g_unk009cca00;
extern i16 g_unk009cca0c;
extern i16 g_unk009cca10;
extern i16 g_unk009cca14;
extern i16 g_unk009cca18;
extern i16 g_unk009cca1c;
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
extern i16 g_unk009cca48;
extern i16 g_unk009cca4c;
extern i16 g_unk009cca50;
extern i16 g_unk009cca54;
extern i16 g_unk009cca58;
extern i16 g_unk009cca5c;
extern i16 g_unk009cca60;
extern i16 g_unk009cca64;
extern i16 g_unk009cca68;
extern i16 g_unk009cca84;
extern i16 g_unk009cca88;
extern i16 g_unk009cca94;
extern i16 g_unk009cca9c;
extern i16 g_unk009ccaa0;
extern i16 g_unk009ccaa4;
extern i16 g_unk009ccaa8;
extern i16 g_unk009ccaac;
extern i16 g_unk009ccad4;
extern i16 g_unk009ccae4;
extern i16 g_unk009ccae8;
extern i16 g_unk009ccaf0;
extern i16 g_unk009ccb04;
extern i16 g_unk009ccb28;
extern i16 g_unk009ccb34;
extern i16 g_unk009ccb38;
extern i16 g_unk009ccb3c;
extern i16 g_unk009ccb40;
extern i16 g_unk009ccb44;
extern i16 g_unk009ccb48;
extern i16 g_unk009ccb4c;
extern i16 g_unk009ccb50;
extern i16 g_unk009ccb54;
extern i16 g_unk009ccb58;
extern i16 g_unk009ccb5c;
extern i16 g_unk009ccb60;
extern i16 g_unk009ccb64;
extern i16 g_unk009ccb68;
extern i16 g_unk009ccb6c;
extern i16 g_unk009ccb70;
extern i16 g_unk009ccb74;
extern i16 g_unk009ccb78;
extern i16 g_unk009ccb7c;
extern i16 g_unk009ccb80;
extern i16 g_unk009ccb84;
extern i16 g_unk009ccb88;
extern i16 g_unk009ccb8c;
extern i16 g_unk009ccb90;
extern i16 g_unk009ccb94;
extern i16 g_unk009ccb98;
extern i16 g_unk009ccb9c;
extern i16 g_unk009ccba0;
extern i16 g_unk009ccba4;
extern i16 g_unk009ccba8;
extern i16 g_unk009ccbac;
extern i16 g_unk009ccbb0;
extern i16 g_unk009ccbb4;
extern i16 g_unk009ccbb8;
extern i16 g_unk009ccbbc;
extern i16 g_unk009ccbc0;
extern i16 g_unk009ccbc4;
extern i16 g_unk009ccbc8;
extern i16 g_unk009ccbcc;
extern i16 g_unk009ccbd0;
extern i16 g_unk009ccbd4;
extern i16 g_unk009ccbd8;
extern i16 g_unk009ccbdc;
extern i16 g_unk009ccbe0;
extern i16 g_unk009ccbe4;
extern i16 g_unk009ccbe8;
extern i16 g_unk009ccbec;
extern i16 g_unk009ccbf0;
extern i16 g_unk009ccbf4;
extern i16 g_unk009ccbf8;
extern i16 tACCEPT;
extern i16 tAUDIOVOLUME;
extern i16 tBACK;
extern i16 tLEVEL;
extern i16 tMUSIC;
extern i16 tOFF;
extern i16 tON;
extern i16 tOPT_EXTRA;
extern "C" i16 g_unk009cc850;
extern "C" i16 g_unk009cc854;
extern "C" i16 g_unk009cc858;
extern "C" i16 g_unk009cc86c;
extern "C" i16 g_unk009cc878;
extern "C" i16 g_unk009cc884;
extern "C" i16 g_unk009cc894;
extern "C" i16 g_unk009cc8d0;
extern "C" i16 g_unk009cc8f8;
extern "C" i16 g_unk009cc928;
extern "C" i16 g_unk009cc938;
extern "C" i16 g_unk009cca8c;
extern "C" i16 g_unk009cca90;
extern "C" i16 g_unk009cca98;
extern i16 g_unk009cc6cc;
extern i16 g_unk009cc6d0;
extern i16 g_unk009cc6d4;
extern i16 g_unk009cc6d8;
extern i16 g_unk009cc6dc;
extern i16 g_unk009cc6e0;
extern i16 tNULL;
extern i16 tUNKNOWN;
TEXTENTRY g_unk009433b8[271] = {
    {&tNULL, 0, 0},
    {&tUNKNOWN, 1, 0},
    {&g_unk009cc6cc, 2, 0},
    {&g_unk009cc6d0, 3, 0},
    {&g_unk009cc6d4, 4, 0},
    {&g_unk009cc6d8, 5, 0},
    {&g_unk009cc6dc, 6, 0},
    {&g_unk009cc6e0, 7, 0},
    {&g_unk009cc6e4, 8, 0},
    {&g_unk009cc6e8, 200, 0},
    {&g_unk009cc6f4, -1, 0},
    {&g_unk009cc708, -1, 0},
    {&g_unk009cc6f8, -1, 0},
    {&g_unk009cc718, -1, 0},
    {&g_unk009cc70c, -1, 0},
    {&g_unk009cc710, -1, 0},
    {&g_unk009cc714, -1, 0},
    {&g_unk009cc71c, -1, 0},
    {&g_unk009cc720, -1, 0},
    {&g_unk009cc724, -1, 0},
    {&g_unk009cc728, -1, 0},
    {&g_unk009cc72c, -1, 0},
    {&g_unk009cc730, -1, 0},
    {&g_unk009cc734, -1, 0},
    {&g_unk009cc738, -1, 0},
    {&g_unk009cc73c, -1, 0},
    {&g_unk009cc740, -1, 0},
    {&g_unk009cc744, -1, 0},
    {&g_unk009cc748, -1, 0},
    {&g_unk009cc74c, -1, 0},
    {&g_unk009cc750, -1, 0},
    {&g_unk009cc754, -1, 0},
    {&g_unk009cc758, -1, 0},
    {&g_unk009cc75c, -1, 0},
    {&g_unk009cc760, -1, 0},
    {&g_unk009cc764, -1, 0},
    {&g_unk009cc768, -1, 0},
    {&g_unk009cc76c, -1, 0},
    {&g_unk009cc770, -1, 0},
    {&g_unk009cc77c, -1, 0},
    {&g_unk009cc780, -1, 0},
    {&g_unk009cc784, -1, 0},
    {&g_unk009cc788, -1, 0},
    {&g_unk009cc78c, -1, 0},
    {&g_unk009cc790, -1, 0},
    {&g_unk009cc794, -1, 0},
    {&g_unk009cc798, -1, 0},
    {&g_unk009cc7a0, -1, 0},
    {&g_unk009cc7a4, -1, 0},
    {&g_unk009cc7a8, -1, 0},
    {&g_unk009cc7ac, 241, 0},
    {&g_unk009cc7b0, -1, 0},
    {&g_unk009cc7b4, -1, 0},
    {&g_unk009cc7b8, -1, 0},
    {&g_unk009cc7bc, -1, 0},
    {&g_unk009cc7c0, -1, 0},
    {&g_unk009cc830, -1, 0},
    {&g_unk009cc834, -1, 0},
    {&g_unk009cc6ec, -1, 0},
    {&g_unk009cc850, -1, 0},
    {&g_unk009cc854, -1, 0},
    {&g_unk009cc858, -1, 0},
    {&g_unk009cc85c, -1, 0},
    {&g_unk009cc860, -1, 0},
    {&g_unk009cc864, -1, 0},
    {&g_unk009cc868, -1, 0},
    {&g_unk009cc86c, -1, 0},
    {&g_unk009cc870, -1, 0},
    {&g_unk009cc874, -1, 0},
    {&g_unk009cc878, -1, 0},
    {&g_unk009cc87c, -1, 0},
    {&g_unk009cc880, -1, 0},
    {&g_unk009cc884, -1, 0},
    {&g_unk009cc888, -1, 0},
    {&g_unk009cc88c, -1, 0},
    {&g_unk009cc890, -1, 0},
    {&g_unk009cc894, -1, 0},
    {&g_unk009cc898, -1, 0},
    {&g_unk009cc89c, -1, 0},
    {&g_unk009cc8a0, -1, 0},
    {&g_unk009cc8a4, -1, 0},
    {&g_unk009cc8a8, -1, 0},
    {&tON, -1, 0},
    {&tOFF, -1, 0},
    {&g_unk009cc8b4, -1, 0},
    {&tACCEPT, -1, 0},
    {&g_unk009cc8bc, -1, 0},
    {&tBACK, -1, 0},
    {&g_unk009cc8c4, -1, 0},
    {&g_unk009cc8c8, -1, 0},
    {&g_unk009cc8cc, -1, 0},
    {&g_unk009cc8d0, -1, 0},
    {&g_unk009cc8d4, -1, 0},
    {&g_unk009cc8d8, -1, 0},
    {&g_unk009cc8dc, -1, 0},
    {&g_unk009cc8e0, -1, 0},
    {&g_unk009cc8e4, -1, 0},
    {&g_unk009cc8e8, -1, 0},
    {&g_unk009cc8ec, -1, 0},
    {&g_unk009cc8f0, -1, 0},
    {&g_unk009cc8f4, -1, 0},
    {&g_unk009cc8f8, -1, 0},
    {&g_unk009cc8fc, -1, 0},
    {&g_unk009cc900, -1, 0},
    {&g_unk009cc904, -1, 0},
    {&g_unk009cc910, -1, 0},
    {&g_unk009cc914, -1, 0},
    {&tLEVEL, -1, 0},
    {&g_unk009cc91c, -1, 0},
    {&g_unk009cc920, -1, 0},
    {&g_unk009cc924, -1, 0},
    {&g_unk009cc928, -1, 0},
    {&g_unk009cc92c, -1, 0},
    {&g_unk009cc930, -1, 0},
    {&g_unk009cc934, -1, 0},
    {&g_unk009cc938, -1, 0},
    {&g_unk009cc93c, -1, 0},
    {&g_unk009cc940, -1, 0},
    {&g_unk009cc944, -1, 0},
    {&g_unk009cc948, -1, 0},
    {&g_unk009cc954, -1, 0},
    {&g_unk009cc958, -1, 0},
    {&tAUDIOVOLUME, -1, 0},
    {&g_unk009cc960, -1, 0},
    {&g_unk009cc964, -1, 0},
    {&g_unk009cc968, -1, 0},
    {&g_unk009cc96c, -1, 0},
    {&g_unk009cc970, -1, 0},
    {&g_unk009cc974, -1, 0},
    {&g_unk009cc978, -1, 0},
    {&tMUSIC, -1, 0},
    {&g_unk009cc980, -1, 0},
    {&g_unk009cc984, -1, 0},
    {&g_unk009cc988, -1, 0},
    {&g_unk009cc98c, -1, 0},
    {&g_unk009cc990, -1, 0},
    {&g_unk009cc994, -1, 0},
    {&g_unk009cc99c, -1, 0},
    {&g_unk009cc9a0, -1, 0},
    {&g_unk009cc9ac, -1, 0},
    {&g_unk009cc9b0, -1, 0},
    {&g_unk009cc9b4, -1, 0},
    {&g_unk009cc9b8, -1, 0},
    {&g_unk009cc9bc, -1, 0},
    {&g_unk009cc9c0, -1, 0},
    {&g_unk009cc9c4, -1, 0},
    {&g_unk009cc9c8, -1, 0},
    {&g_unk009cc9cc, -1, 0},
    {&g_unk009cc9d0, -1, 0},
    {&g_unk009cc9d4, -1, 0},
    {&g_unk009cc6f0, -1, 0},
    {&g_unk009cc94c, -1, 0},
    {&g_unk009cc950, -1, 0},
    {&g_unk009cca5c, 206, 0},
    {&g_unk009cca60, 207, 0},
    {&g_unk009cca64, 345, 0},
    {&g_unk009cca68, 346, 0},
    {&g_unk009cca84, 347, 0},
    {&g_unk009cca88, -1, 0},
    {&g_unk009cca8c, -1, 0},
    {&g_unk009cca90, -1, 0},
    {&g_unk009cca94, -1, 0},
    {&g_unk009cca98, -1, 0},
    {&g_unk009cca9c, -1, 0},
    {&g_unk009ccaa0, -1, 0},
    {&g_unk009ccaa4, -1, 0},
    {&g_unk009ccaa8, -1, 0},
    {&g_unk009ccaac, -1, 0},
    {&tOPT_EXTRA, -1, 0},
    {&g_unk009cc6fc, -1, 0},
    {&g_unk009cc700, -1, 0},
    {&g_unk009cc774, 368, 0},
    {&g_unk009cc778, -1, 0},
    {&g_unk009cc838, 372, 0},
    {&g_unk009cc83c, -1, 0},
    {&g_unk009cc840, -1, 0},
    {&g_unk009cc844, -1, 0},
    {&g_unk009cc848, -1, 0},
    {&g_unk009cc84c, -1, 0},
    {&g_unk009cc82c, 382, 0},
    {&g_unk009cc704, 383, 0},
    {&g_unk009cc908, 563, 0},
    {&g_unk009cc90c, 564, 0},
    {&g_unk009cca14, 600, 0},
    {&g_unk009cc9d8, -1, 0},
    {&g_unk009cc9dc, -1, 0},
    {&g_unk009cca18, -1, 0},
    {&g_unk009ccae4, -1, 0},
    {&g_unk009ccb3c, -1, 0},
    {&g_unk009ccaf0, -1, 0},
    {&g_unk009ccae8, -1, 0},
    {&g_unk009ccb04, -1, 0},
    {&g_unk009ccb28, -1, 0},
    {&g_unk009cc9e8, -1, 0},
    {&g_unk009cc9ec, -1, 0},
    {&g_unk009cc9f4, -1, 0},
    {&g_unk009cca00, -1, 0},
    {&g_unk009cca0c, -1, 0},
    {&g_unk009cca10, -1, 0},
    {&g_unk009cc9f0, -1, 0},
    {&g_unk009cc9f8, -1, 0},
    {&g_unk009cc9fc, -1, 0},
    {&g_unk009ccb40, -1, 0},
    {&g_unk009ccad4, -1, 0},
    {&g_unk009ccb38, -1, 0},
    {&g_unk009ccb44, -1, 0},
    {&g_unk009ccb48, -1, 0},
    {&g_unk009ccb4c, -1, 0},
    {&g_unk009ccb50, -1, 0},
    {&g_unk009cca38, 640, 0},
    {&g_unk009cca3c, -1, 0},
    {&g_unk009cca20, -1, 0},
    {&g_unk009cca24, -1, 0},
    {&g_unk009cca34, -1, 0},
    {&g_unk009cca1c, -1, 0},
    {&g_unk009cca2c, -1, 0},
    {&g_unk009cca28, -1, 0},
    {&g_unk009cca30, -1, 0},
    {&g_unk009cca40, -1, 0},
    {&g_unk009cca44, -1, 0},
    {&g_unk009ccb34, -1, 0},
    {&g_unk009cca48, -1, 0},
    {&g_unk009cca4c, -1, 0},
    {&g_unk009cca50, -1, 0},
    {&g_unk009cca54, -1, 0},
    {&g_unk009cca58, -1, 0},
    {&g_unk009ccb54, 700, 0},
    {&tOPT_EXTRA, 920, 0},
    {&g_unk009ccb58, -1, 0},
    {&g_unk009ccb5c, -1, 0},
    {&g_unk009ccb68, -1, 0},
    {&g_unk009ccb60, -1, 0},
    {&g_unk009ccb64, -1, 0},
    {&g_unk009ccb98, -1, 0},
    {&g_unk009ccb9c, -1, 0},
    {&g_unk009ccba0, -1, 0},
    {&g_unk009ccba4, -1, 0},
    {&g_unk009ccba8, -1, 0},
    {&g_unk009ccbac, -1, 0},
    {&g_unk009ccbb0, -1, 0},
    {&g_unk009ccbb4, -1, 0},
    {&g_unk009ccbc0, -1, 0},
    {&g_unk009ccbb8, -1, 0},
    {&g_unk009ccbc4, -1, 0},
    {&g_unk009ccbbc, -1, 0},
    {&g_unk009ccbc8, -1, 0},
    {&g_unk009ccbcc, -1, 0},
    {&g_unk009ccbd0, -1, 0},
    {&g_unk009ccbd4, -1, 0},
    {&g_unk009ccb6c, -1, 0},
    {&g_unk009ccb70, -1, 0},
    {&g_unk009ccb74, -1, 0},
    {&g_unk009ccb78, -1, 0},
    {&g_unk009ccb7c, -1, 0},
    {&g_unk009ccb80, -1, 0},
    {&g_unk009ccb84, -1, 0},
    {&g_unk009ccb88, -1, 0},
    {&g_unk009ccb8c, -1, 0},
    {&g_unk009ccb90, -1, 0},
    {&g_unk009ccb94, -1, 0},
    {&g_unk009ccbe4, -1, 0},
    {&g_unk009ccbdc, -1, 0},
    {&g_unk009ccbe0, -1, 0},
    {&g_unk009ccbd8, -1, 0},
    {&g_unk009ccbe8, -1, 0},
    {&g_unk009ccbf0, -1, 0},
    {&g_unk009ccbec, -1, 0},
    {&g_unk009ccbf4, -1, 0},
    {&g_unk009ccbf8, -1, 0},
    {&g_unk009cc998, 990, 0},
    {0, -1, 0},
};
extern char *g_unk0099d3e8;
extern char *g_unk0099d3ec;
extern char *g_unk0099d3f0;
extern char *g_unk0099d3f4;
extern char *g_unk0099d3f8;
extern char *g_unk0099d3fc;

LANGUAGEDATA g_unk00943cd0[] = {{2, g_unk0099d3e8},
                                {5, g_unk0099d3ec},
                                {4, g_unk0099d3f0},
                                {7, g_unk0099d3f4},
                                {6, g_unk0099d3f8},
                                {10, g_unk0099d3fc},
                                {-1, 0}};
extern char *txt_NULL;
extern char *txt_UNKNOWN;

static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Batman's text.cpp game half (saga legoapi/menus/core/text.cpp):
// Text_SetLanguage_Game, Text_InitDefaultStrings, then Text_DecodeButtons.

extern f32 INTROTEXT_Y;
extern f32 INTROTEXT_SCALE;

// saga's table with Batman's language numbers; case order from the jump
// targets.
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

extern char **TTab;
extern i16 tNULL;
extern i16 tUNKNOWN;
extern i16 g_unk009cc6cc;
extern i16 g_unk009cc6d0;
extern i16 g_unk009cc6d4;
extern i16 g_unk009cc6d8;
extern i16 g_unk009cc6dc;
extern i16 g_unk009cc6e0;

// from saga legoapi/menus/core/text.cpp (the language names are the six
// after tUNKNOWN)
void Text_InitDefaultStrings(void) {
  TTab[tNULL] = txt_NULL;
  TTab[tUNKNOWN] = txt_UNKNOWN;
  TTab[g_unk009cc6cc] = g_unk0099d3e8;
  TTab[g_unk009cc6d0] = g_unk0099d3ec;
  TTab[g_unk009cc6d4] = g_unk0099d3f0;
  TTab[g_unk009cc6d8] = g_unk0099d3f4;
  TTab[g_unk009cc6dc] = g_unk0099d3f8;
  TTab[g_unk009cc6e0] = g_unk0099d3fc;
}

typedef struct vufnt_s VUFNT;
union variptr_u;

void Text_DecodeButtons(char *in, char *out) {
  if (!NuStrICmp(in, "wibble"))
    NuStrCpy(out, "cross");
}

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

void Text_FillInExtendedSaveInfo() {}

// from saga legoapi/menus/core/text.cpp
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
