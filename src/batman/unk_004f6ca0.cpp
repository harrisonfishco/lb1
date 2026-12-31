// batman/, file unknown: inline virtuals of the level-object classes,
// emitted between 0x4f6c80 and 0x4f7530 (before LoadPerm2).

#include "../gameapi/apiobject_load.h"
#include "../gameapi/bolttype_unk.h"
#include "../gameapi/characterdata_unk.h"
#include "../gameapi/cheats_unk.h"
#include "../gameapi/cutscene/cutinfo_unk.h"
#include "../gameapi/cutscene/cutload_unk.h"
#include "../gameapi/cutscene/cutscene_types.h"
#include "../gameapi/edata_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/fade_unk.h"
#include "../gameapi/gamecharacterdata_unk.h"
#include "../gameapi/gamepads_unk.h"
#include "../gameapi/memorymanager_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/nu3d/nucamera.h"
#include "../nu2api/nu3d/nuhgobj_unk.h"
#include "../nu2api/nu3d/numtl.h"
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
#include "charfixup_unk.h"
#include "gamesave_unk.h"
#include "interactivedisplaymanager_unk.h"
#include "leveldata_unk.h"
#include "move_unk.h"
#include "nufpjmp_unk.h"
#include "pccontrol_unk.h"
#include "pcsettings_unk.h"
#include "unk_00415b90.h"
#include "unk_0041d1c0.h"
#include "unk_00431950.h"
#include "unk_004f9850.h"
#include "worldinfo_type_unk.h"
#include <string.h>
struct RTL_DATA;

struct SpecialSlot {
  u32 v[3];
};
struct BatIdentChar {
  void *result;
  char *dir;
  char *file;
  int pad;
};
// The state of the TT ident; FUN_0061cde0 draws its fades. CutFadeCut in
// cutscene_unk.cpp is the same layout.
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
struct APIOBJECTSYS_s;
int Ret6_004f6840();
int Ret6_004f6850();
APIOBJECTSYS_s *g_unk009cbed0 = 0;
i32 g_unk009cbed4 = 0;
volatile i32 g_unk009cbed8 = 0; // set by the loading thread
void *g_unk009cbedc = 0;
SpecialSlot g_unk009cbee0[2] = {0};
void *g_unk009cbef8 = 0;
void *g_unk009cbefc = 0;
void *g_unk009cbf00 = 0;
i32 g_unk009cbf04 = 0;
CUTINFO_s BatIdent = {0};
f32 g_unk009cc0b4 = 0.0f;
static int g_unk009cc0b8 = 0;
f32 g_unk009cc0bc = 0.0f;
static void *g_unk009cc0c0 = 0;
i32 g_unk009cc0c4 = 0;
void *g_unk009cc0c8 = 0;
UnkMtl4f6230 *g_unk009cc0cc = 0;
volatile i32 g_unk009cc0d0 = 0;
volatile i32 g_unk009cc0d4 = 0;
extern f32 g_unk0094313c;
extern f32 g_unk00943140;
f32 g_unk009cc0d8 = g_unk0094313c + g_unk00943140;
// _theMemoryManager in the Mac build, which match.py can't tell from the
// pointer to it, theMemoryManager.
static char theMemoryManagerData[sizeof(MemoryManager)] = {0};
i16 tNULL = 0;
i16 tUNKNOWN = 0;
i16 g_unk009cc6cc = 0;
i16 g_unk009cc6d0 = 0;
i16 g_unk009cc6d4 = 0;
i16 g_unk009cc6d8 = 0;
i16 g_unk009cc6dc = 0;
i16 g_unk009cc6e0 = 0;
i16 g_unk009cc6e4 = 0;
i16 g_unk009cc6e8 = 0;
i16 g_unk009cc6ec = 0;
i16 g_unk009cc6f0 = 0;
i16 g_unk009cc6f4 = 0;
i16 g_unk009cc6f8 = 0;
i16 g_unk009cc6fc = 0;
i16 g_unk009cc700 = 0;
i16 g_unk009cc704 = 0;
i16 g_unk009cc708 = 0;
i16 g_unk009cc70c = 0;
i16 g_unk009cc710 = 0;
i16 g_unk009cc714 = 0;
i16 g_unk009cc718 = 0;
i16 g_unk009cc71c = 0;
i16 g_unk009cc720 = 0;
i16 g_unk009cc724 = 0;
i16 g_unk009cc728 = 0;
i16 g_unk009cc72c = 0;
i16 g_unk009cc730 = 0;
i16 g_unk009cc734 = 0;
i16 g_unk009cc738 = 0;
i16 g_unk009cc73c = 0;
i16 g_unk009cc740 = 0;
i16 g_unk009cc744 = 0;
i16 g_unk009cc748 = 0;
i16 g_unk009cc74c = 0;
i16 g_unk009cc750 = 0;
i16 g_unk009cc754 = 0;
i16 g_unk009cc758 = 0;
i16 g_unk009cc75c = 0;
i16 g_unk009cc760 = 0;
i16 g_unk009cc764 = 0;
i16 g_unk009cc768 = 0;
i16 g_unk009cc76c = 0;
i16 g_unk009cc770 = 0;
i16 g_unk009cc774 = 0;
i16 g_unk009cc778 = 0;
i16 g_unk009cc77c = 0;
i16 g_unk009cc780 = 0;
i16 g_unk009cc784 = 0;
i16 g_unk009cc788 = 0;
i16 g_unk009cc78c = 0;
i16 g_unk009cc790 = 0;
i16 g_unk009cc794 = 0;
i16 g_unk009cc798 = 0;
i16 g_unk009cc79c = 0;
i16 g_unk009cc7a0 = 0;
i16 g_unk009cc7a4 = 0;
i16 g_unk009cc7a8 = 0;
i16 g_unk009cc7ac = 0;
i16 g_unk009cc7b0 = 0;
i16 g_unk009cc7b4 = 0;
i16 g_unk009cc7b8 = 0;
i16 g_unk009cc7bc = 0;
i16 g_unk009cc7c0 = 0;
i16 g_unk009cc7d8 = 0;
i16 g_unk009cc7dc = 0;
i16 g_unk009cc7e0 = 0;
i16 g_unk009cc7e4 = 0;
i16 g_unk009cc7ec = 0;
i16 g_unk009cc7f0 = 0;
i16 g_unk009cc7f8 = 0;
i16 g_unk009cc7fc = 0;
i16 g_unk009cc800 = 0;
i32 g_unk009cc804[2] = {0};
i16 tMODE = 0;
i16 tPLAY = 0;
i16 g_unk009cc828 = 0;
i16 g_unk009cc82c = 0;
i16 g_unk009cc830 = 0;
i16 g_unk009cc834 = 0;
i16 g_unk009cc838 = 0;
i16 g_unk009cc83c = 0;
i16 g_unk009cc840 = 0;
i16 g_unk009cc844 = 0;
i16 g_unk009cc848 = 0;
i16 g_unk009cc84c = 0;
extern "C" i16 g_unk009cc850 = 0;
extern "C" i16 g_unk009cc854 = 0;
extern "C" i16 g_unk009cc858 = 0;
i16 g_unk009cc85c = 0;
i16 g_unk009cc860 = 0;
i16 g_unk009cc864 = 0;
i16 g_unk009cc868 = 0;
extern "C" i16 g_unk009cc86c = 0;
i16 g_unk009cc870 = 0;
i16 g_unk009cc874 = 0;
extern "C" i16 g_unk009cc878 = 0;
i16 g_unk009cc87c = 0;
i16 g_unk009cc880 = 0;
extern "C" i16 g_unk009cc884 = 0;
i16 g_unk009cc888 = 0;
i16 g_unk009cc88c = 0;
i16 g_unk009cc890 = 0;
extern "C" i16 g_unk009cc894 = 0;
i16 g_unk009cc898 = 0;
i16 g_unk009cc89c = 0;
i16 g_unk009cc8a0 = 0;
i16 g_unk009cc8a4 = 0;
i16 g_unk009cc8a8 = 0;
i16 tON = 0;
i16 tOFF = 0;
i16 g_unk009cc8b4 = 0;
i16 tACCEPT = 0;
i16 g_unk009cc8bc = 0;
i16 tBACK = 0;
i16 g_unk009cc8c4 = 0;
i16 g_unk009cc8c8 = 0;
i16 g_unk009cc8cc = 0;
extern "C" i16 g_unk009cc8d0 = 0;
i16 g_unk009cc8d4 = 0;
i16 g_unk009cc8d8 = 0;
i16 g_unk009cc8dc = 0;
i16 g_unk009cc8e0 = 0;
i16 g_unk009cc8e4 = 0;
i16 g_unk009cc8e8 = 0;
i16 g_unk009cc8ec = 0;
i16 g_unk009cc8f0 = 0;
i16 g_unk009cc8f4 = 0;
extern "C" i16 g_unk009cc8f8 = 0;
i16 g_unk009cc8fc = 0;
i16 g_unk009cc900 = 0;
i16 g_unk009cc904 = 0;
i16 g_unk009cc908 = 0;
i16 g_unk009cc90c = 0;
i16 g_unk009cc910 = 0;
i16 g_unk009cc914 = 0;
i16 tLEVEL = 0;
i16 g_unk009cc91c = 0;
i16 g_unk009cc920 = 0;
i16 g_unk009cc924 = 0;
extern "C" i16 g_unk009cc928 = 0;
i16 g_unk009cc92c = 0;
i16 g_unk009cc930 = 0;
i16 g_unk009cc934 = 0;
extern "C" i16 g_unk009cc938 = 0;
i16 g_unk009cc93c = 0;
i16 g_unk009cc940 = 0;
i16 g_unk009cc944 = 0;
i16 g_unk009cc948 = 0;
i16 g_unk009cc94c = 0;
i16 g_unk009cc950 = 0;
i16 g_unk009cc954 = 0;
i16 g_unk009cc958 = 0;
i16 tAUDIOVOLUME = 0;
i16 g_unk009cc960 = 0;
i16 g_unk009cc964 = 0;
i16 g_unk009cc968 = 0;
i16 g_unk009cc96c = 0;
i16 g_unk009cc970 = 0;
i16 g_unk009cc974 = 0;
i16 g_unk009cc978 = 0;
i16 tMUSIC = 0;
i16 g_unk009cc980 = 0;
i16 g_unk009cc984 = 0;
i16 g_unk009cc988 = 0;
i16 g_unk009cc98c = 0;
i16 g_unk009cc990 = 0;
i16 g_unk009cc994 = 0;
i16 g_unk009cc998 = 0;
i16 g_unk009cc99c = 0;
i16 g_unk009cc9a0 = 0;
i16 g_unk009cc9a4 = 0;
i16 g_unk009cc9a8 = 0;
i16 g_unk009cc9ac = 0;
i16 g_unk009cc9b0 = 0;
i16 g_unk009cc9b4 = 0;
i16 g_unk009cc9b8 = 0;
i16 g_unk009cc9bc = 0;
i16 g_unk009cc9c0 = 0;
i16 g_unk009cc9c4 = 0;
i16 g_unk009cc9c8 = 0;
i16 g_unk009cc9cc = 0;
i16 g_unk009cc9d0 = 0;
i16 g_unk009cc9d4 = 0;
// The text id of each cheat's menu name.
i16 g_unk009cc9d8 = 0;
i16 g_unk009cc9dc = 0;
i16 g_unk009cc9e0 = 0;
i16 g_unk009cc9e4 = 0;
i16 g_unk009cc9e8 = 0;
i16 g_unk009cc9ec = 0;
i16 g_unk009cc9f0 = 0;
i16 g_unk009cc9f4 = 0;
i16 g_unk009cc9f8 = 0;
i16 g_unk009cc9fc = 0;
i16 g_unk009cca00 = 0;
i16 g_unk009cca04 = 0;
i16 g_unk009cca08 = 0;
i16 g_unk009cca0c = 0;
i16 g_unk009cca10 = 0;
i16 g_unk009cca14 = 0;
i16 g_unk009cca18 = 0;
i16 g_unk009cca1c = 0;
i16 g_unk009cca20 = 0;
i16 g_unk009cca24 = 0;
i16 g_unk009cca28 = 0;
i16 g_unk009cca2c = 0;
i16 g_unk009cca30 = 0;
i16 g_unk009cca34 = 0;
i16 g_unk009cca38 = 0;
i16 g_unk009cca3c = 0;
i16 g_unk009cca40 = 0;
i16 g_unk009cca44 = 0;
i16 g_unk009cca48 = 0;
i16 g_unk009cca4c = 0;
i16 g_unk009cca50 = 0;
i16 g_unk009cca54 = 0;
i16 g_unk009cca58 = 0;
i16 g_unk009cca5c = 0;
i16 g_unk009cca60 = 0;
i16 g_unk009cca64 = 0;
i16 g_unk009cca68 = 0;
i16 g_unk009cca6c = 0;
i16 g_unk009cca70 = 0;
i16 g_unk009cca78 = 0;
i16 g_unk009cca7c = 0;
i16 MissionMenuInstructionText = 0;
i16 g_unk009cca84 = 0;
i16 g_unk009cca88 = 0;
extern "C" i16 g_unk009cca8c = 0;
extern "C" i16 g_unk009cca90 = 0;
i16 g_unk009cca94 = 0;
extern "C" i16 g_unk009cca98 = 0;
i16 g_unk009cca9c = 0;
i16 g_unk009ccaa0 = 0;
i16 g_unk009ccaa4 = 0;
i16 g_unk009ccaa8 = 0;
i16 g_unk009ccaac = 0;
i16 tOPT_EXTRA = 0;
i16 g_unk009ccab4 = 0;
i16 g_unk009ccab8 = 0;
i16 g_unk009ccabc = 0;
i16 g_unk009ccac8 = 0;
i16 g_unk009ccacc = 0;
i16 g_unk009ccad0 = 0;
i16 g_unk009ccad4 = 0;
i16 g_unk009ccad8 = 0;
i16 g_unk009ccadc = 0;
i16 g_unk009ccae0 = 0;
i16 g_unk009ccae4 = 0;
i16 g_unk009ccae8 = 0;
i16 g_unk009ccaec = 0;
i16 g_unk009ccaf0 = 0;
i16 g_unk009ccaf4 = 0;
i16 g_unk009ccaf8 = 0;
i16 g_unk009ccafc = 0;
i16 g_unk009ccb00 = 0;
i16 g_unk009ccb04 = 0;
i16 g_unk009ccb08 = 0;
i16 g_unk009ccb0c = 0;
i16 g_unk009ccb10 = 0;
i16 g_unk009ccb14 = 0;
i16 g_unk009ccb18 = 0;
i16 g_unk009ccb1c = 0;
i16 g_unk009ccb20 = 0;
i16 g_unk009ccb24 = 0;
i16 g_unk009ccb28 = 0;
i16 g_unk009ccb2c = 0;
i16 g_unk009ccb30 = 0;
i16 g_unk009ccb34 = 0;
i16 g_unk009ccb38 = 0;
i16 g_unk009ccb3c = 0;
i16 g_unk009ccb40 = 0;
i16 g_unk009ccb44 = 0;
i16 g_unk009ccb48 = 0;
i16 g_unk009ccb4c = 0;
i16 g_unk009ccb50 = 0;
i16 g_unk009ccb54 = 0;
i16 g_unk009ccb58 = 0;
i16 g_unk009ccb5c = 0;
i16 g_unk009ccb60 = 0;
i16 g_unk009ccb64 = 0;
i16 g_unk009ccb68 = 0;
i16 g_unk009ccb6c = 0;
i16 g_unk009ccb70 = 0;
i16 g_unk009ccb74 = 0;
i16 g_unk009ccb78 = 0;
i16 g_unk009ccb7c = 0;
i16 g_unk009ccb80 = 0;
i16 g_unk009ccb84 = 0;
i16 g_unk009ccb88 = 0;
i16 g_unk009ccb8c = 0;
i16 g_unk009ccb90 = 0;
i16 g_unk009ccb94 = 0;
i16 g_unk009ccb98 = 0;
i16 g_unk009ccb9c = 0;
i16 g_unk009ccba0 = 0;
i16 g_unk009ccba4 = 0;
i16 g_unk009ccba8 = 0;
i16 g_unk009ccbac = 0;
i16 g_unk009ccbb0 = 0;
i16 g_unk009ccbb4 = 0;
i16 g_unk009ccbb8 = 0;
i16 g_unk009ccbbc = 0;
i16 g_unk009ccbc0 = 0;
i16 g_unk009ccbc4 = 0;
i16 g_unk009ccbc8 = 0;
i16 g_unk009ccbcc = 0;
i16 g_unk009ccbd0 = 0;
i16 g_unk009ccbd4 = 0;
i16 g_unk009ccbd8 = 0;
i16 g_unk009ccbdc = 0;
i16 g_unk009ccbe0 = 0;
i16 g_unk009ccbe4 = 0;
i16 g_unk009ccbe8 = 0;
i16 g_unk009ccbec = 0;
i16 g_unk009ccbf0 = 0;
i16 g_unk009ccbf4 = 0;
i16 g_unk009ccbf8 = 0;
u8 g_unk009ccd08[8] = {0};

static MemoryManager *theMemoryManager = (MemoryManager *)theMemoryManagerData;
char g_unk00943058[9] = "esrb_ten";
char g_unk00943078[9] = "esrb_ten";
volatile i32 g_unk00943098 = 1;
char g_unk0094309c[32] = "stuff\\biplane.gsc";
nuvec_s g_unk009430dc = {0.16f, 0.16f, 0.16f};
char g_unk009430e8[2][0x20] = {
    98,  105, 112, 108, 97, 110, 101, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0,   0,   0,   0,   0,  0,   0,   0, 0, 0, 0, 0, 0, 0, 0, 0,
    112, 114, 111, 112, 0,  0,   0,   0, 0, 0, 0, 0, 0, 0, 0, 0,
    0,   0,   0,   0,   0,  0,   0,   0, 0, 0, 0, 0, 0, 0, 0, 0};
nuvec_s g_unk00943128 = {-0.5f, -0.5f, 1.0f};
u16 g_unk00943134 = 2730;
u16 g_unk00943138 = 24576;
f32 g_unk0094313c = 2.0f;
f32 g_unk00943140 = 1.0f;
f32 g_unk00943144 = 1.0f;
f32 g_unk00943148 = 0.3f;
f32 g_unk0094314c = 0.2f;
int g_unk00943150 = 1;
char *g_unk00943154 = "Ident_WB_Batman";
BatIdentChar g_slots943158[4] = {{0, "batman", "batman_titles", 1050905},
                                 {0, "batman", "batman", 1050905},
                                 {0, "henchman", "r_goon", 99},
                                 {0, "bat", "bat", 1}};
f32 g_unk00943198 = 3.0f;
f32 g_unk0094319c = -1.0f;
i32 (*g_unk009431a0)(void) = Ret6_004f6840;
i32 (*g_unk009431a4)(void) = Ret6_004f6850;
f32 g_unk00943260 = 0.075f;

extern TEXTENTRY g_unk009433b8[271];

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
extern const f32 g_unk008515b0;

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
static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

i32 Unk_004f4450(i32 a, i32 b) { return b; }

void Unk_004f4460(void) {}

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

void Unk_004f44c0_s::SetName(const char *src) { NuStrCpy(name, src); }

struct Unk_004f44e0_s {
  u8 unk_00[0x4];
  i32 field_04; // 0x4
  u8 unk_08[0x1c];
  i32 field_24; // 0x24
  Unk_004f44e0_s();
};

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
  pointer_radius = g_unk00943260;
  f52c = 1.6f;
  f530 = one;
  f540 = one;
  f534 = zero;
  f538 = zero;
  f53c = zero;
  f544 = zero;
}

void ClearSpecialSlots(void) {
  g_unk009cbee0->v[0] = 0;
  g_unk009cbee0->v[1] = 0;
  g_unk009cbee0->v[2] = 0;
  g_unk009cbee0[1].v[0] = 0;
  g_unk009cbee0[1].v[1] = 0;
  g_unk009cbee0[1].v[2] = 0;
}
extern "C" nugscn_s *NuGScnRead(variptr_u *buf, variptr_u buf_end, char *path);

i32 FUN_004f4680(u32 *p, i32 a) {
  *p = (*p + 3) & ~3;
  void *s = NuGScnRead((variptr_u *)p, *(variptr_u *)&a, g_unk0094309c);
  g_unk009cbedc = s;
  return s != 0;
}

void FindSpecialSlots(void) {
  SpecialSlot *out = g_unk009cbee0;
  i32 name = (i32)g_unk009430e8;
  for (; name < (i32)g_unk009430e8 + 0x40; name += 0x20, out++) {
    memset(out, 0, sizeof(*out));
    if (g_unk009cbedc != 0) {
      NuSpecialFind((struct nugscn_s *)g_unk009cbedc,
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
extern void FUN_0063e110(f32 v);
extern nuvec_s v001;
extern f32 PANEL3DMULX;
extern f32 PANEL3DMULY;

void FUN_004f4720(f32 t, f32 p) {
  HintMtx m;
  nuvec_s v;
  i32 i;
  if (p == 0.0f || p >= g_unk0094313c + g_unk00943140 || g_unk009cbedc == 0) {
    return;
  }
  NuVecRotateX(&v, &v001, g_unk00943134);
  NuVecRotateY(&v, &v, g_unk00943138);
  FUN_0063e110(g_unk00943144);
  for (i = 0; i < 2; i++) {
    if (NuSpecialExistsFn((nuhspecial_s *)&g_unk009cbee0[i])) {
      NuMtxSetScale((numtx_s *)&m, &g_unk009430dc);
      if (i == 1) {
        NuMtxRotateZ((numtx_s *)&m,
                     (u16)(i32)((f64)NuFmod(t, 0.3f) / (f64)0.3f * 65536.0));
      }
      NuMtxRotateZ((numtx_s *)&m,
                   (i32)(NuSinApprox((u16)(i32)((f64)NuFmod(t, 3.321f) /
                                                (f64)3.321f * 65536.0)) *
                         1638.0));
      if (p < g_unk0094313c) {
        f32 r = p / g_unk0094313c;
        f32 s = 1.0f - NuSinApprox((i32)(r * 16384.0));
        NuMtxRotateZ((numtx_s *)&m, (i32)(-s * 65536.0));
      } else if (p > g_unk0094313c) {
        f32 r = (p - g_unk0094313c) /
                ((g_unk00943140 + g_unk0094313c) - g_unk0094313c);
        f32 s = 1.0f - NuCosApprox(-(i32)(r * -16384.0));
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
      NuMtxRotateX((numtx_s *)&m, g_unk00943134);
      NuMtxRotateY((numtx_s *)&m, g_unk00943138);
      NuMtxTranslate((numtx_s *)&m, &g_unk00943128);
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
      if (p < g_unk0094313c) {
        f32 r = p / g_unk0094313c;
        s = 1.0f - NuSinApprox((i32)(r * 16384.0));
        m.m[3][0] = m.m[3][0] - s;
        s = (f32)(s * 3.0);
        m.m[3][0] -= v.x * s;
        m.m[3][1] -= v.y * s;
        m.m[3][2] -= v.z * s;
      } else if (p > g_unk0094313c) {
        f32 r = (p - g_unk0094313c) /
                ((g_unk00943140 + g_unk0094313c) - g_unk0094313c);
        f32 q = 1.0f - NuCosApprox(-(i32)(r * -16384.0));
        s = q + q;
        m.m[3][0] += v.x * s;
        m.m[3][1] += v.y * s;
        m.m[3][2] += v.z * s;
      }
      m.m[3][0] *= PANEL3DMULX;
      m.m[3][1] *= PANEL3DMULY;
      DrawPanel3DObjectMtxNoAlpha((nuhspecial_s *)&g_unk009cbee0[i],
                                  (numtx_s *)&m);
    }
  }
}

struct SpecialMtx {
  u32 v[16];
};
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);

struct nucamera_s;
extern nucamera_s *pNuCam;

struct nugscn_s;
extern void NuGScnRemove(nugscn_s *);

void FUN_004f4e40() {
  if (g_unk009cbedc != 0) {
    NuGScnRemove((nugscn_s *)g_unk009cbedc);
    g_unk009cbedc = 0;
  }
}

f32 Unk_004f4e70(f32 a) {
  f32 total = g_unk00943148 + (g_unk00943148 + a) + g_unk0094314c;
  return total;
}

static void FUN_004f4ea0() {
  if (Game_->options.widescreen != 0) {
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
    pNuCam->aspect = 1.0f / r;
  } else {
    pNuCam->aspect = 0.75f;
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

static Unk4f5000Tbl *Unk4f5000Find(const char *name) {
  for (i32 j = 0; j < 4; j++) {
    if (NuStrICmp(name, g_slots943158[j].file) == 0)
      return &*(Unk4f5000Tbl *)&g_slots943158[j].result;
  }
  return 0;
}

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

static void Unk4f5000(Unk4f5000Obj *obj) {
  Unk4f5000List *list = obj->list;
  for (i32 i = 0; i < list->count; i++) {
    Unk4f5000Init(obj, &list->base[i]);
  }
}
extern f32 g_unk00a94fe4;
void *FUN_006ce970(char *name, variptr_u *p, variptr_u *end, i32 flag);
struct NUHGOBJ_EVAL *NuGHGRead(char *path, variptr_u *buf_, variptr_u end);
void NuGCutSceneFixUp(void *asset, void *gscene, void *extra_scene, i32 page);
struct instnugcutscene_s *FUN_006ceec0(void *asset, i32 a, i32 b, char *name,
                                       VARIPTR *buffer, i32 c, i32 d);
void *rtlLoadSet(const char *name, variptr_u *p, void *end);
struct BURN_SET *edrtlBurnoutLoad(char *filename, VARIPTR *buffer,
                                  i32 unused_end);

struct ShSrc {
  NUHGOBJ_EVAL *model;
  i32 pad4, pad8;
  u32 mask;
};
struct ShEntry {
  ShSrc *src;
  i32 pad4, pad8;
  f32 t;
  i32 pad10, pad14;
};
struct ShQ {
  char pad0[0x18];
  i32 *recs;
  char pad1c[0x25];
  u8 f41;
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
extern void FUN_0063e300(void *c, f32 f, void *a, RTL_DATA *buf);
extern void SetUnk029f300c(u8 a, u8 b);
i32 NuHGobjRndrMtxDwa(NUHGOBJ_EVAL *model, NUMTX *world, i32 render_count,
                      i16 *render_indices, NUMTX *joints,
                      struct DWA_WEIGHT_BLOCK **weights_, i32 flags);

static __declspec(noinline) i32 FUN_004f5110(NUHGOBJ_EVAL *model, u16 *list,
                                             u32 mask) {
  i32 count = 0;
  u32 bit = 1;
  for (i32 i = 0; i < 32 && model->render_count > i; i++) {
    if ((mask & bit) != 0) {
      *list++ = (u16)i;
      ++count;
    }
    bit <<= 1;
  }
  return count;
}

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
    cut_load_character_s *rec =
        (cut_load_character_s *)((char *)*q->recs + idx * 100);
    NUHGOBJ_EVAL *model = src->model;
    if (model != 0) {
      NuGCutCharAnimProcess(rec, t, (numtx_s *)mtx, &flag, (u32 *)&m1088,
                            (f32 *)&m108c, (f32 *)&m1090, &scale, (i32 *)&mask);
      if (flag != 0) {
        if (mask == 0xffffffff) {
          mask = src->mask;
        }
        i32 count = 0;
        u16 *p = list;
        u32 bit = 1;
        for (i32 i = 0; i < 32 && model->render_count > i; i++) {
          if ((mask & bit) != 0) {
            *p++ = (u16)i;
            ++count;
          }
          bit <<= 1;
        }
        if (count >= 1) {
          void *shadow;
          ent->t = t;
          void *anim = (void *)rec->face_animation;
          void *data = (void *)rec->extra_animation;
          if (anim != 0) {
            NuHGobjEvalAnim2(model, (struct ANI3_HEADER *)anim, t, 0, 0,
                             (numtx_s *)c1044);
          } else {
            NuHGobjEval(model, 0, 0, (numtx_s *)c1044);
          }
          if (data != 0) {
            shadow = (void *)NuHGobjEvalDwaBlend(
                count, (i16 *)list, (struct DwaAnim *)data, ent->t);
          } else {
            shadow = 0;
          }
          EnableShadowMapRendering(0);
          FUN_0063e300(&mtx[12], 1.0f, g_unk009cbefc, 0);
          if (model->joint_count > 1) {
            SetUnk029f300c(q->f41, 1);
          }
          if ((obj->f88 & 0x80) != 0) {
            NuMtxMul((numtx_s *)mtx, (numtx_s *)mtx, (numtx_s *)obj->mtx);
          }
          NuHGobjRndrMtxDwa(model, (numtx_s *)mtx, count, (i16 *)list,
                            (numtx_s *)c1044,
                            (struct DWA_WEIGHT_BLOCK **)shadow, rec->flags & 8);
          ResetShadowMapRendering();
        }
      }
    }
  }
}

void GCutsceneSetCallback_ad7590(void (*)(i32, struct instnugcutscene_s *, f32,
                                          void *));
void GCutsceneSetCallback_ad7598(void (*)(void *));
void GCutsceneSetCallback_ad759c(void (*)(void *));
void GCutsceneSetCallback_ad75a4(void (*)(void *));
void GCutsceneSetCallback_ad75a8(void (*)(void *));
void GCutsceneSetCallback_ad75b4(void (*)(void *));
struct cut_load_character_s;
struct cut_load_character_instance_s;
extern void CutScene_CreateCharacterInstance(cut_load_character_s *,
                                             cut_load_character_instance_s *);
extern void CutScene_ResetCharacters(struct instnugcutscene_s *);

static void FUN_004f53f0(void) {
  GCutsceneSetCallback_ad7590((void (*)(i32, struct instnugcutscene_s *, f32,
                                        void *))((void *)Unk_004f5150));
  GCutsceneSetCallback_ad759c((void (*)(void *))((void *)Unk4f5000));
  GCutsceneSetCallback_ad75a8(
      (void (*)(void *))((void *)CutScene_CreateCharacterInstance));
  GCutsceneSetCallback_ad75a4(
      (void (*)(void *))((void *)CutScene_ResetCharacters));
  GCutsceneSetCallback_ad7598(0);
  GCutsceneSetCallback_ad75b4(0);
}

static __inline void *AsPtr_004f5440(i32 x) { return (void *)x; }
static void LoadPermData(u32 *p, i32 end) {
  char buf[0x80];
  if (g_unk00943150 != 0) {
    g_unk009cc0b8 = 1;
    *p = (*p + 3) & ~3;
    BatIdent.scene = FUN_006ce970("cut\\ident\\batident.cu2", (variptr_u *)p,
                                  (variptr_u *)&end, 0);
    if (BatIdent.scene == 0) {
      g_unk00943150 = 0;
    } else {
      g_unk009cc0b8 = 2;
      for (i32 i = 0; i < 4; i++) {
        BatIdentChar *c = &g_slots943158[i];
        *p = (*p + 3) & ~3;
        NuStrCpy(buf, "chars\\");
        NuStrCat(buf, c->dir);
        NuStrCat(buf, "\\");
        NuStrCat(buf, c->file);
        NuStrCat(buf, ".ghg");
        c->result = ((void *(*)(char *, u32 *, void *))NuGHGRead)(
            buf, p, AsPtr_004f5440(end));
      }
      g_unk009cc0b8 = 3;
      *p = (*p + 3) & ~3;
      void *scn = NuGScnRead((variptr_u *)p, *(variptr_u *)&end,
                             "levels\\ttbatident\\ttbatident\\ttbatident.gsc");
      g_unk009cbef8 = scn;
      NuGCutSceneFixUp(BatIdent.scene, scn, 0, -1);
      BatIdent.instance =
          (instnugcutscene_s *)((void *(*)(void *, int, int, const char *,
                                           u32 *, int, int))FUN_006ceec0)(
              BatIdent.scene, 0, 0, "ttbatident", p, 0, 0);
      if (BatIdent.instance == 0) {
        g_unk00943150 = 0;
      } else {
        g_unk009cc0b8 = 4;
        g_unk009cbefc =
            rtlLoadSet("levels\\ttbatident\\ttbatident\\ttbatident.rtl",
                       (variptr_u *)p, AsPtr_004f5440(end));
        g_unk009cbf00 =
            ((void *(*)(const char *, u32 *, void *))edrtlBurnoutLoad)(
                "levels\\ttbatident\\ttbatident\\ttbatident.bur", p,
                AsPtr_004f5440(end));
        BatIdent.fades[0].time = 775.0f;
        BatIdent.fades[0].r = 790.0f;
        BatIdent.fade_type[0] = 0;
        BatIdent.fade_type[1] = 0;
        BatIdent.fades[0].g = 800.0f;
        g_unk009cc0b8 = 5;
        BatIdent.fades[0].b = 815.0f;
        BatIdent.fades[1].time = 0.0f;
        BatIdent.fades[1].r = 0.0f;
        BatIdent.fades[1].g = 0.0f;
        BatIdent.fades[1].b = 0.0f;
        BatIdent.frames_per_second = 30.0f;
        BatIdent.instance->rate = g_unk00a94fe4 * 30.0;
        BatIdent.instance->flags_88 &= ~8u;
        BatIdent.current_frame = 0.0f;
        BatIdent.previous_frame = 0.0f;
        BatIdent.music_handle = -1;
        CutSceneCameraCTRL = 0;
      }
    }
  }
  if (g_unk00943150 == 0) {
    g_unk009cc0bc = 999.999f;
  }
}
extern f32 g_unk00943148, g_unk0094314c;
extern i32 g_unk00a27b4c;
extern i32 NOMUSIC;
extern f32 FRAMETIME;
void Unk_006cf090(struct instnugcutscene_s *cutscene);
void instNuGCutSceneStart(struct instnugcutscene_s *instance);
extern void rtlFrameUpdate(f32 frame_time);
extern void NuGScnUpdate(void *scene, f32 t);
extern void FUN_006d1e10(i32 a, i32 b, f32 c);
extern i32 instNuGCutSceneIsFinished(void *cutscene);
void FUN_006d11d0(struct instnugcutscene_s *inst);

static void Unk_004f5740(f32 a, f32 b) {
  f32 p;
  if (g_unk00943150 == 0) {
    return;
  }
  if (g_unk009cc0b8 == 5 && g_unk009cbed8 != 0 &&
      a >= (p = g_unk00943148 + 5.0 + g_unk00943148 + g_unk0094314c) &&
      b >= (p = g_unk00943148 + 4.0 + g_unk00943148 + g_unk0094314c)) {
    Unk_006cf090(BatIdent.instance);
    instNuGCutSceneStart(BatIdent.instance);
    g_unk009cc0b8 = 6;
    if (g_unk00943154 != 0) {
      BatIdent.music_handle = music_man.GetTrackHandle(0x10, g_unk00943154);
    } else {
      BatIdent.music_handle = -1;
    }
    if (g_unk00a27b4c == 0 && NOMUSIC == 0 && BatIdent.music_handle != -1 &&
        music_man.SelectTrackByHandle(0x10, BatIdent.music_handle) != 0 &&
        music_man.PlayTrack(0x10, 0) == 1) {
      music_man.SetFader(1.0f, 0.0f);
      BatIdent.instance->rate = 0.0f;
      g_unk009cbf04 = 1;
    } else {
      g_unk009cbf04 = 0;
    }
  }
  if (g_unk009cc0b8 == 6) {
    rtlFrameUpdate(FRAMETIME);
    BatIdent.previous_frame = BatIdent.previous_frame + FRAMETIME;
    if (g_unk009cbf04 != 0 && music_man.GetStatus(0x10, 0) != 4 &&
        BatIdent.previous_frame < 3.0f) {
      BatIdent.instance->rate = 0.0f;
    } else {
      g_unk009cbf04 = 0;
      BatIdent.instance->rate = BatIdent.frames_per_second * FRAMETIME;
    }
    if (g_unk009cbef8 != 0) {
      NuGScnUpdate(g_unk009cbef8, FRAMETIME * 60.0);
    }
    FUN_006d1e10(0, 0, 1.0f);
    if (instNuGCutSceneIsFinished((void *)BatIdent.instance) != 0) {
      g_unk009cc0b8 = 7;
    } else if (BatIdent.previous_frame >= g_unk00943198) {
      g_unk009cc0b4 = g_unk009cc0b4 + FRAMETIME;
      if ((GamePad->buttons_pressed & g_unk0095e750) != 0 ||
          (GamePad[1].buttons_pressed & g_unk0095e750) != 0) {
        FUN_006d11d0(BatIdent.instance);
        g_unk009cc0b8 = 7;
        music_man.StopAll(0);
        if (g_unk00943098 == 0) {
          g_unk0094319c = 0.0f;
        }
      }
    }
  }
  if (g_unk009cc0b8 == 7) {
    g_unk009cc0bc = g_unk009cc0bc + FRAMETIME;
  }
  if (g_unk0094319c >= 0.0f) {
    g_unk0094319c = g_unk0094319c + FRAMETIME;
  }
}

extern numtx_s cutscenecammtx;
extern u8 CutSceneCameraCTRL;
extern f32 cutscenecam_focalLength;
extern numtl_s *g_unk00a96cf0;
extern f32 NuCameraFocalLenToFOV(f32 focal_length);
void NuCameraSet(i32 a);
extern void FUN_0063e110(f32 v);
extern void NuGCutSceneSysRender(i32 a);
extern void FUN_006f04c0(nugscn_s *p);
extern void FUN_0061cde0(CUTINFO_s *p);
void NuRndrRect2di(i32 x, i32 y, i32 w, i32 h, u32 colour, void *material);

struct F8View {
  char pad[8];
  f32 f8;
};
static void Unk_004f5ae0(void) {
  if (g_unk00943150 != 0 && g_unk009cc0b8 == 6 && CutSceneCameraCTRL != 0) {
    (*(SpecialMtx *)&pNuCam->mtx.m00) = (*(SpecialMtx *)&cutscenecammtx.m00);
    if (cutscenecam_focalLength > 0.0f) {
      pNuCam->fov = NuCameraFocalLenToFOV(cutscenecam_focalLength);
      if (Game_->options.widescreen != 0) {
        pNuCam->fov = pNuCam->fov * 0.75;
      }
    } else {
      pNuCam->fov = 0.75f;
    }
    FUN_004f4ea0();
    pNuCam->near_clip = 0.01f;
    pNuCam->far_clip = 2000.0f;
    NuCameraSet((i32)pNuCam);
    FUN_0063e110(1.0f);
    NuGCutSceneSysRender(0);
    if (g_unk009cbef8 != 0) {
      FUN_0063e110(1.0f);
      FUN_006f04c0((nugscn_s *)g_unk009cbef8);
    }
    f32 lim = 30.0;
    if (BatIdent.instance->current_frame < 30.0) {
      ((void (*)(i32, i32, i32, i32, u32, i32))NuRndrRect2di)(
          0, 0, 0x2800, 0xe00,
          (u32)((1.0 - (BatIdent.instance->current_frame - 1.0) / 29.0) * 128.0)
              << 24,
          (i32)g_unk00a96cf0);
    } else {
      f32 e = ((F8View *)BatIdent.scene)->f8 - lim;
      if (BatIdent.instance->current_frame > e) {
        ((void (*)(i32, i32, i32, i32, u32, i32))NuRndrRect2di)(
            0, 0, 0x2800, 0xe00,
            (u32)(((BatIdent.instance->current_frame - e) / lim) * 128.0) << 24,
            (i32)g_unk00a96cf0);
      } else {
        FUN_0061cde0(&BatIdent);
      }
    }
  }
}

struct Slot943158 {
  void *p;
  char pad[12];
};
extern void NuHGobjDestroy(void *);

static void FUN_004f5d40() {
  Slot943158 *s = ((Slot943158 *)g_slots943158);
  do {
    if (s->p != 0)
      NuHGobjDestroy(s->p);
    s++;
  } while ((i32)s < (i32)(((Slot943158 *)g_slots943158) + 4));
  if (g_unk009cbef8 != 0) {
    NuGScnRemove((nugscn_s *)g_unk009cbef8);
    g_unk009cbef8 = 0;
  }
}
static void FUN_004f5d40();

extern i32 Text_Language;
extern i32 g_unk00a95070;
char *Text_GetLanguagePath(i32 language);

static void Legal_GetName(char *buf) {
  i32 flag = g_unk00a95070;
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
extern variptr_u superbuffer_end;
extern VARIPTR permbuffer_base;

static void Unk_004f5e40(void) {
  char path[0x80];
  char name[0x40];
  u32 cur;
  i32 end;
  if (g_unk009cc0c0 == 0 && g_unk009cc0c4 == 0) {
    end = ((i32)superbuffer_end.addr);
    cur = end - 0x400000;
    if (g_unk00943150 != 0) {
      cur = end - (end - ((i32)permbuffer_base.addr)) / 2;
    }
    Text_Language = NuLanguageGet();
    Legal_GetName(name);
    NuStrCpy(path, "stuff\\legal\\");
    NuStrCat(path, "PC");
    NuStrCat(path, "\\");
    NuStrCat(path, name);
    NuStrFixExt(path, path, "gsc", 0x80);
    cur = (cur + 3) & ~3u;
    g_unk009cc0c0 = NuGScnRead((variptr_u *)&cur, *(variptr_u *)&end, path);
    NuStrCpy(path, "stuff\\legal\\");
    NuStrCat(path, "PC");
    NuStrCat(path, "\\");
    NuStrCat(path, g_unk00943058);
    NuStrCat(path, ".gsc");
    cur = (cur + 3) & ~3u;
    g_unk009cc0c8 = NuGScnRead((variptr_u *)&cur, *(variptr_u *)&end, path);
    cur = (cur + 3) & ~3u;
    g_unk009cbedc =
        NuGScnRead((variptr_u *)&cur, *(variptr_u *)&end, g_unk0094309c);
    if (g_unk009cbedc != 0) {
      FindSpecialSlots();
    } else {
      g_unk009cc0d8 = 999.999f;
    }
    g_unk009cc0c4 = 1;
    LoadPermData(&cur, end);
  }
}

static int FUN_004f6080(SpecialMtx *mtx, SpecialSlot *out) {
  char name[0x40];
  memset(out, 0, sizeof(*out));
  if (g_unk009cc0c0 != 0) {
    Legal_GetName(name);
    if (NuSpecialFind((nugscn_s *)g_unk009cc0c0, (nuhspecial_s *)out, name,
                      1) != 0) {
      *mtx = *(SpecialMtx *)&NuSpecialGetDrawMtx((nuhspecial_s *)out)->m00;
      return 1;
    }
  }
  return 0;
}

static void FUN_004f6130() {
  if (g_unk009cc0c0 != 0) {
    NuGScnRemove((nugscn_s *)g_unk009cc0c0);
    g_unk009cc0c0 = 0;
  }
  if (g_unk009cbedc != 0) {
    NuGScnRemove((nugscn_s *)g_unk009cbedc);
    g_unk009cbedc = 0;
  }
  FUN_004f5d40();
}

static int FindSpecialMtx_004f6180(SpecialSlot *out, SpecialMtx *mtx) {
  memset(out, 0, sizeof(*out));
  if (g_unk009cc0c8 != 0 &&
      NuSpecialFind((nugscn_s *)g_unk009cc0c8, (nuhspecial_s *)out,
                    g_unk00943078, 1) != 0) {
    *mtx = *(SpecialMtx *)&NuSpecialGetDrawMtx((nuhspecial_s *)out)->m00;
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
struct AISYS_s;

struct numtl_s;
i32 rtlInitDynamic(VARIPTR *buffer, VARIPTR end, i32 max_lights);
void DebrisSetup(VARIPTR *buffer, VARIPTR buffer_end, char *texture_name,
                 i32 chunk_count, i32 key_count, i32 effect_count);
void Unk_SetGlobal_00560b80(i32 v);
void Unk_SetGlobal_0055fe40(i32 v);
void edgraSetup(VARIPTR *buffer, VARIPTR *end, i32 clumps,
                i32 individual_clumps, i32 units_per_clump);
numtl_s *NuMtlCreateEx(i32 count, u32 plane);
void NuMtlUpdate(numtl_s *mtl);
extern "C" void NuLgtSetArcMat(i32 mat, f32 a, f32 b, f32 c, f32 d);
void FUN_006e6f90();
void InitParts(i32 count, PartVariPtr *buffer, PartVariPtr end);
void FUN_00562bc0(void);
int NuStrCpy(char *dst, const char *src);
int NuFileExists(char *name);
i32 edppLoadPage(char *path, i8 flag, struct nugscn_s *scene);
struct APIDEBRISSYS_s;
APIDEBRISSYS_s *InitGameDebris(variptr_u *cursor, variptr_u end, i32 count,
                               i32 flags, char **names, i32 page);
void FUN_005d8460(u32 *cursor, void *tex, char *path);
void FUN_005ff8f0(char *name, VARIPTR *buffer, void **tex);
void InitRipples(RIPPLE_SET **result, VARIPTR *buffer, VARIPTR *unused_end,
                 i32 count);
void FUN_00649e10(void *a, u32 *cursor, i32 *c);
void InitGrappleMtls(variptr_u *buffer, variptr_u *buffer_end);
void CharShadows_InitMaterial(variptr_u *buffer, variptr_u buffer_end);
i32 qrand(void);
void FUN_006ed4b0(u8 *random);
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
void FUN_00620920(char *path, void *buf, void *buf_end);
void BackDrop_Init(char *path, VARIPTR *buffer, VARIPTR *end);
extern "C" i32 NuMtlSetCurrentRenderPlane(i32 render_plane);
void edpartSetParticlePage(i32 page);
struct nugscn_s;
struct GameObject_s;
struct CHARVARIANT;
struct LEVELDATA_s;
struct GAMEPAD_s;
struct NuMusic;
i32 edpartLoadPage(char *path, i8 mode, nugscn_s *scene);
void PlayerItemTypeSys_LoadGlobal(char *file, nugscn_s *scene,
                                  variptr_u *buffer, variptr_u *buffer_end);
void AIScriptLoadAll(char *path, VARIPTR *buf, VARIPTR *buf_end, AISYS_s *sys);
void BoltSys_Init(char *path, GizForceBoltSys *system, void *buf,
                  void *buf_end);

extern f32 debris_thinning_level;
extern i32 Grass_Available;
struct DdMaterial;
extern DdMaterial *DebMat[];
extern i32 g_unk009655e4;
extern i32 g_unk009655e8;
extern char *g_unk009394d0[400];
extern APIDEBRISSYS_s *perm_debrissys;
extern RIPPLE_SET *g_unk009c4b24;
extern i32 g_unk009612f8;
extern nugscn_s *things_scene;
struct bolt_s;
extern i32 g_unk00960c04;
extern i32 g_unk00960c08;
extern i32 g_unk00960c0c;
extern i32 g_unk00960c10;
extern i32 g_unk00960c14;
extern i32 FireBoltCreatureMinikit;
extern i32 g_unk00960c1c;
extern i32 FireBoltCreatureDefault;
extern i32 FireBoltCreatureLarge;
extern i32 g_unk00960c28;
extern i32 FireBoltCreatureSmall;
extern i32 g_unk00960c30;
extern i32 g_unk00960c34;
extern i32 g_unk00960c38;
extern i32 g_unk00960c3c;
extern i32 g_unk00960c40;
extern i32 g_unk00960c44;
extern i32 g_unk00960c48;
extern i32 g_unk00960c4c;
extern i16 g_unk00960c54;
extern i16 g_unk00960c58;
extern i32 g_unk00960c50;
void Unk_004fd9b0(bolt_s *bolt);
void Torpedo_UpdateBolt(bolt_s *bolt);
void FUN_004fdc00(bolt_s *bolt);
void Torpedo_InitRicochet(bolt_s *bolt, NUVEC *position);
f32 Torpedo_Scale(bolt_s *bolt);
void FUN_00502c60(bolt_s *bolt);
void AlertSurroundingCreatures(GameObject_s *object, nuvec_s *pos, int flag);
struct GameObject_s;
u16 FUN_004cb3a0(GameObject_s *object, nuvec_s *direction, BoltTypeKw_s *bolt);
extern GizForceBoltSys g_unk00934c04;

static __declspec(noinline) void Unk_004f61f0() {
  if (g_unk009cc0c8 != 0) {
    NuGScnRemove((nugscn_s *)g_unk009cc0c8);
    g_unk009cc0c8 = 0;
  }
}

void Unk_004f6220(void) {}

static void LoadPerm1(void) {
  char path[0x100];
  u8 shadow_random[0x800];
  i32 i;

  rtlInitDynamic(&permbuffer_ptr, superbuffer_end, 0x40);
  permbuffer_ptr.addr = (permbuffer_ptr.addr + 3) & ~3u;
  DebrisSetup(&permbuffer_ptr, permbuffer_end, "stuff\\particle", 0x100, 0x100,
              0xc0);
  Unk_SetGlobal_00560b80(0);
  debris_thinning_level = 1.0f;
  Unk_SetGlobal_0055fe40((i32)(NUVEC *)&global_camera.mtx.m30);
  if (Grass_Available != 0)
    edgraSetup(&permbuffer_ptr, (variptr_u *)permbuffer_end.void_ptr, 0x80,
               0x10, 0x20);
  g_unk009cc0cc = (UnkMtl4f6230 *)NuMtlCreateEx(1, 10);
  g_unk009cc0cc->diffuse_b = 1.0f;
  g_unk009cc0cc->diffuse_g = 1.0f;
  g_unk009cc0cc->diffuse_r = 1.0f;
  g_unk009cc0cc->attribs = (g_unk009cc0cc->attribs & ~0x1000u) | 0x2000u;
  g_unk009cc0cc->attribs = (g_unk009cc0cc->attribs & ~0x8000u) | 0x4000u;
  g_unk009cc0cc->attribs = (g_unk009cc0cc->attribs & ~0x20u) | 0x10u;
  g_unk009cc0cc->opacity = 0.999f;
  g_unk009cc0cc->attribs = (g_unk009cc0cc->attribs & ~0xdu) | 2u;
  g_unk009cc0cc->attribs = (g_unk009cc0cc->attribs & ~0x200u) | 0x100u;
  g_unk009cc0cc->attribs = (g_unk009cc0cc->attribs & ~0x800u) | 0x400u;
  g_unk009cc0cc->texture_id = ((UnkMtl4f6230 *)DebMat[5])->texture_id;
  g_unk009cc0cc->attribs2 = (g_unk009cc0cc->attribs2 & ~2u) | 1u;
  NuMtlUpdate((numtl_s *)g_unk009cc0cc);
  NuLgtSetArcMat((i32)g_unk009cc0cc, 0.0f, 0.50390625f, 0.25f, 0.5625f);
  FUN_006e6f90();
  ((void (*)(i32, variptr_u *, variptr_u *))InitParts)(0x40, &permbuffer_ptr,
                                                       &permbuffer_end);
  FUN_00562bc0();
  NuStrCpy(path, "stuff\\general.ptl");
  if (NuFileExists(path) != 0)
    g_unk009655e4 = edppLoadPage(path, 0, NULL);
  NuStrCpy(path, "stuff\\char.ptl");
  if (NuFileExists(path) != 0)
    g_unk009655e8 = edppLoadPage(path, 5, NULL);
  (*(i32 *)&perm_debrissys) =
      (i32)((APIDEBRISSYS_s * (*)(variptr_u *, variptr_u *, i32, i32, char **,
                                  i32)) InitGameDebris)(
          &permbuffer_ptr, &permbuffer_end, 0x190, 0x89, g_unk009394d0, 0);
  FUN_005d8460(&permbuffer_ptr.addr, permbuffer_end.void_ptr,
               "stuff\\streak.pnt");
  permbuffer_ptr.addr = (permbuffer_ptr.addr + 3) & ~3u;
  FUN_005ff8f0("rope", &permbuffer_ptr, &permbuffer_end.void_ptr);
  InitRipples(&g_unk009c4b24, &permbuffer_ptr, &permbuffer_end, 0x40);
  FUN_00649e10("stuff\\streak.pnt", &permbuffer_ptr.addr,
               (i32 *)&permbuffer_end.addr);
  InitGrappleMtls(&permbuffer_ptr, &permbuffer_end);
  CharShadows_InitMaterial(&permbuffer_ptr, permbuffer_end);
  for (i = 0; i < 0x800; i++)
    shadow_random[i] = (u8)(qrand() >> 8);
  FUN_006ed4b0(shadow_random);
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
  FUN_00620920("chars\\defined_locators.txt", &permbuffer_ptr, &permbuffer_end);
  if (g_unk009c4a04 != 0)
    BackDrop_Init("stuff\\starfield.gsc", &permbuffer_ptr, &permbuffer_end);
  NuMtlSetCurrentRenderPlane(15);
  edpartSetParticlePage(g_unk009655e4);
  NuStrCpy(path, "stuff\\general.par");
  if (NuFileExists(path) != 0)
    g_unk009612f8 = edpartLoadPage(path, 0, (nugscn_s *)things_scene);
  NuMtlSetCurrentRenderPlane(0);
  PlayerItemTypeSys_LoadGlobal("Chars\\PlayerItemTypes.txt", things_scene,
                               &permbuffer_ptr, &permbuffer_end);
  AIScriptLoadAll("scripts", &permbuffer_ptr, &permbuffer_end, NULL);
  BoltSys_Init("Stuff\\BoltTypes.txt", &g_unk00934c04, &permbuffer_ptr,
               &permbuffer_end);
}

extern nugscn_s *g_unk00a948b4;
extern char *g_unk0093ff38;
extern Unk426270Sc g_unk00937378[];

static void LoadPermLoadSaveIconScene(void) {
  if (g_unk009c4a04 != 0) {
    g_unk00937378[0].name = g_unk0093ff38;
    g_unk00a948b4 =
        NuGScnRead(&permbuffer_ptr, permbuffer_end, "stuff\\pc_bits.gsc");
  } else {
    g_unk00a948b4 =
        NuGScnRead(&permbuffer_ptr, permbuffer_end, "stuff\\save_icon.gsc");
  }
}

int Ret6_004f6840() { return 6; }

int Ret6_004f6850() { return 6; }

struct FADEMTL_s;
extern FADEMTL_s *g_unk00a96ce8;

void FUN_004f6860(i32 unused, i32 unused2, f32 v) {
  u32 c = ((u32)(i32)(v * 100.0) << 24) | 0xffffff;
  ((void (*)(i32, i32, i32, i32, u32, i32))NuRndrRect2di)(
      0, 0, 0x2800, 0xe20, c, (i32)g_unk00a96ce8);
}

void Text_LoadFont(char *path, variptr_u *buf, variptr_u *buf_end);

void Unk_004f68d0(variptr_u *buf, variptr_u *buf_end) {
  if (Text_Language == 0) {
    Text_LoadFont("stuff\\text\\batman_font_j", buf, buf_end);
  } else {
    Text_LoadFont("stuff\\text\\batman_font", buf, buf_end);
  }
}

void Unk_004f6920(variptr_u *buf, variptr_u *buf_end) {
  if (Text_Language == 0) {
    Text_LoadFont("stuff\\text\\batman_font_j", buf, buf_end);
  } else {
    Text_LoadFont("stuff\\text\\batman_font", buf, buf_end);
  }
}

static f32 FUN_004f6970(f32 t, f32 a) {
  if (t > 0.0f) {
    f32 total = g_unk00943148 + (g_unk00943148 + a) + g_unk0094314c;
    if (total > t) {
      if (t < g_unk00943148)
        return t / g_unk00943148;
      f32 u = g_unk00943148 + a;
      if (u > t)
        return 1.0f;
      f32 v = u + g_unk00943148;
      if (v > t)
        return 1.0f - (t - u) / (v - u);
    }
  }
  return 0.0f;
}

MemoryManager::MemoryManager() {
  buffer = NULL;
  buffer_end = NULL;
  used = 0;
  remaining = 0;
  largest_free = 0;
  free_list = NULL;
  debug = false;
  memset(pools, 0, sizeof(pools));
  pool_blocks = 0;
  allocs = NULL;
  memset(pool_counts, 0, sizeof(pool_counts));
}

// Takes size bytes off the front of buffer_ for its own use.
void MemoryManager::Initialise(VARIPTR &buffer_, VARIPTR &end, i32 size) {
  buffer_.addr = (buffer_.addr + 15) & ~15;
  own_buffer.addr = buffer_.addr;
  buffer_.addr += size;
  own_buffer_end.addr = buffer_.addr;
  buffer = &own_buffer;
  buffer_end = &own_buffer_end;
  used = 0;
  remaining = own_buffer_end.addr - buffer->addr;
  largest_free = 0;
  free_list = NULL;
  debug = false;
  last.addr = 0;
  memset(pools, 0, sizeof(pools));
  pool_blocks = 0;
  allocs = NULL;
  memset(pool_counts, 0, sizeof(pool_counts));
}

// The Mac names end in A: windows.h maps GetClassName to GetClassNameA.

struct WORLDINFO_s;
union variptr_u;

struct NearestPlayerView {
  f32 NearestPlayerDist();
};

// Slot order from the PC vtable at 0x0085d75c; names of the inline ones from
// the Mac emission order (ActivateLevel, GetDoesLevelLoadRender,
// GetUsesStrobePattern, GetUsesWhiteNoise, GetUsesInterlacePattern,
// GetUsesOverlayTexture, RenderWhenPaused, IsCameraTarget, IsInteractiveMode,
// LoadSettings, GetTextScaleMultiplier, IsCameraTransitioning), which the PC
// emission order follows.
#include "interactivedisplay_unk.h"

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

  u8 pad8c0[0x984 - 0x8c0];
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
  u8 pad340[0x3ec - 0x340];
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

  i32 villain_mode; // 0x340
  u8 pad344[0x390 - 0x344];
  ShopSlot_004f7210 s0;
  ShopSlot_004f7210 slot[6];
};

i32 GetMenuID();

extern i32 g_unk009ce570; // security camera type the camera follows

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

extern WORLDINFO_s *WORLD; // 0x0095f894

InteractiveDisplay::InteractiveDisplay() {
  f220 = 1.0f;
  NuStrCpy(level_name, "");
  memset(transition_name, 0, sizeof(transition_name));
  f234 = 0.0f;
  reverse_direction = 0;
}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuVecMagSqrInline(f32 *v);
static f32 NuVecMagInline(f32 *v);

struct NuVec {
  f32 x, y, z;
  f32 LengthSquared() const;
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
f32 NuVec::LengthSquared() const { return x * x + y * y + z * z; }

void InteractiveDisplay::ActivateLevel(WORLDINFO_s *world) {}

i32 InteractiveDisplay::GetDoesLevelLoadRender() const { return 0; }

const char *InteractiveDisplay::GetClassNameA() const {
  return "InteractiveDisplay";
}

i32 InteractiveDisplay::GetUsesStrobePattern() const { return 1; }

i32 InteractiveDisplay::GetUsesWhiteNoise() const { return 0; }

i32 InteractiveDisplay::GetUsesInterlacePattern() const { return 0; }

i32 InteractiveDisplay::GetUsesOverlayTexture() const { return 0; }

i32 InteractiveDisplay::RenderWhenPaused() const { return 0; }

i32 InteractiveDisplay::IsCameraTarget() const {
  if (IsInteractiveMode() || IsCameraTransitioning())
    return 1;
  return 0;
}

i32 InteractiveDisplay::IsInteractiveMode() const { return 0; }

i32 InteractiveDisplay::Unk004f6d40() const { return i228; }

f32 InteractiveDisplay::GetDisplayAspectRatio() const {
  f32 a, b, w, h;
  return (a = v1d0.x * v1d0.x + v1d0.y * v1d0.y + v1d0.z * v1d0.z) != 0.0f
             ? (b = v1c0.x * v1c0.x + v1c0.y * v1c0.y + v1c0.z * v1c0.z,
                w = NuFsqrt(b),
                a = v1d0.x * v1d0.x + v1d0.y * v1d0.y + v1d0.z * v1d0.z,
                h = NuFsqrt(a), w / h)
             : 1.0f;
}

void InteractiveDisplay::LoadSettings(char *name) {}

f32 InteractiveDisplay::GetTextScaleMultiplier() const { return 4.5f; }

i32 InteractiveDisplay::IsCameraTransitioning() const {
  if (transition < 1.0f)
    return 1;
  return 0;
}

i32 InteractiveDisplay::ShouldUpdate() const {
  if (i228 && !NuStrICmp((char *)WORLD, level_name))
    return 1;
  return 0;
}

WorldMapBase::WorldMapBase() {
  f8b4 = 0.0f;
  i344 = -1;
  i340 = 0;
}

const char *WorldMapBase::GetClassNameA() const { return "WorldMapBase"; }

i32 WorldMapBase::GetUsesInterlacePattern() const { return 0; }

i32 WorldMapBase::IsInteractiveMode() const { return mode == 1; }

char *WorldMapBase::GetPointerSpecialName(WORLDINFO_s *world,
                                          i32 pointer) const {
  return "";
}

f32 WorldMapBase::Unk004f6fb0() const { return info.pointer_radius; }

f32 WorldMapBase::GetPointerRadiusWithMaxScale() const {
  return info.pointer_radius;
}

f32 WorldMapBase::GetPointerRadiusWithScale() const {
  return info.pointer_radius;
}

WorldMap::WorldMap() {}

char *InteractiveDisplay::Unk004f7000() { return level_name; }

i32 Unk004f7010() { return 0; }

i32 WorldMap::GetDoesLevelLoadRender() const { return 0; }

const char *WorldMap::GetClassNameA() const { return "WorldMap"; }

i32 WorldMap::GetUsesInterlacePattern() const { return 1; }

i32 WorldMap::GetUsesOverlayTexture() const { return 1; }

i32 WorldMap::GetUsesWhiteNoise() const { return 1; }

i32 WorldMapBase::Unk004f7070() const { return mode == 2; }

i32 WorldMap::IsCameraTransitioning() const {
  if (transition < 1.0f && i990 == 0)
    return 1;
  return 0;
}

i32 WorldMap::IsCameraTarget() const {
  if (IsInteractiveMode() || IsCameraTransitioning() || mode == 2)
    return 1;
  return 0;
}

f32 WorldMap::GetPointerRadiusWithMaxScale() const {
  return info.pointer_radius * 1.5f;
}

f32 WorldMap::GetPointerRadiusWithScale() const {
  return pointer_scale * info.pointer_radius;
}

f32 WorldMap::GetTextScaleMultiplier() const {
  return NuStrIStr((char *)level_name, "batcave_f") ? 2.75f : 4.5f;
}

struct Unk00aca71c {
  u8 pad00[0x54];
  f32 f54; // 0x54
};

struct CUTINFO_s;
extern CUTINFO_s *g_unk00aca71c;

i32 Unk004f7170() {
  if ((Unk00aca71c *)g_unk00aca71c &&
      ((Unk00aca71c *)g_unk00aca71c)->f54 > 0.0f)
    return 1;
  return 0;
}

i32 WorldMap::IsVisible() const {
  if ((Unk00aca71c *)g_unk00aca71c &&
      ((Unk00aca71c *)g_unk00aca71c)->f54 > 0.0f)
    return 0;
  if (InteractiveDisplay::IsVisible() &&
      (IsInteractiveMode() || mode == 2 || IsCameraTransitioning()))
    return 1;
  return 0;
}

ShopComputer::ShopComputer() : InteractiveDisplay() {}

i32 ShopComputer::IsVillainMode() const { return villain_mode; }

i32 ShopComputer::IsInteractiveMode() const {
  if (GetMenuID() == 13 &&
      ((NearestPlayerView *)this)->NearestPlayerDist() < 3.0f)
    return 1;
  return 0;
}

const char *ShopComputer::GetClassNameA() const { return "ShopComputer"; }

i32 ShopComputer::GetUsesWhiteNoise() const { return 1; }

i32 ShopComputer::GetUsesInterlacePattern() const { return 1; }

i32 ShopComputer::GetUsesOverlayTexture() const { return 1; }

i32 ShopComputer::RenderWhenPaused() const { return 1; }

i32 ShopComputer::IsCameraTransitioning() const { return 0; }

SecurityCamera::SecurityCamera() {}

const char *SecurityCamera::GetClassNameA() const { return "SecurityCamera"; }

i32 SecurityCamera::GetUsesInterlacePattern() const { return 1; }

i32 SecurityCamera::GetUsesOverlayTexture() const { return 1; }

i32 SecurityCamera::GetUsesWhiteNoise() const { return 1; }

i32 SecurityCamera::IsCameraTarget() const { return g_unk009ce570 == kind; }

i32 SecurityCamera::RenderWhenPaused() const { return 1; }

LightFlickerOverlay::LightFlickerOverlay() {}

const char *LightFlickerOverlay::GetClassNameA() const {
  return "LightFlickerOverlay";
}

i32 LightFlickerOverlay::Unk004f74d0() const {
  if (WORLD != 0 && WORLD->area != 0 &&
      (*(u8 *)((char *)WORLD->area + 0x7c) & 0x40))
    return 1;
  return 0;
}

i32 LightFlickerOverlay::ShouldUpdate() const {
  if (WORLD != 0 && WORLD->area != 0 &&
      (*(u8 *)((char *)WORLD->area + 0x7c) & 0x40))
    return 1;
  return 0;
}

i32 LightFlickerOverlay::IsVisible() const {
  if (WORLD != 0 && WORLD->area != 0 &&
      (*(u8 *)((char *)WORLD->area + 0x7c) & 0x40))
    return 1;
  return 0;
}

inline void *operator new(size_t, void *p) { return p; }

static void LoadPerm2(void) {
  if (0) {
    // Something in this object calls these and the call is optimised out: the
    // original has a copy of each. Which function it is isn't known.
    FUN_004f5110(0, 0, 0);
    Unk_004f61f0();
    NuVecMagInline(0);
    NuVecMagSqrInline(0);
  }
  WorldMap *maps[6];
  ShopComputer *shops[2];
  SecurityCamera *cams[2];
  LightFlickerOverlay *flicker;
  i32 i;
  InteractiveDisplayManager::InitializePerm(&permbuffer_ptr, &permbuffer_end);
  for (i = 0; i < 6; i++) {
    (permbuffer_ptr.addr = (permbuffer_ptr.addr + 15) & ~15u);
    maps[i] = new ((void *)permbuffer_ptr.addr) WorldMap();
    permbuffer_ptr.addr += 0x9f0;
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
    (permbuffer_ptr.addr = (permbuffer_ptr.addr + 15) & ~15u);
    shops[i] = new ((void *)permbuffer_ptr.addr) ShopComputer();
    permbuffer_ptr.addr += 0x520;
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
    (permbuffer_ptr.addr = (permbuffer_ptr.addr + 15) & ~15u);
    cams[i] = new ((void *)permbuffer_ptr.addr) SecurityCamera();
    permbuffer_ptr.addr += 0x410;
  }
  cams[0]->InitializePerm((SecurityCamera::SecurityCameraType)1,
                          &permbuffer_ptr, &permbuffer_end);
  cams[1]->InitializePerm((SecurityCamera::SecurityCameraType)2,
                          &permbuffer_ptr, &permbuffer_end);
  for (i = 0; i < 2; i++)
    InteractiveDisplayManager::AddDisplay(cams[i]);
  (permbuffer_ptr.addr = (permbuffer_ptr.addr + 15) & ~15u);
  flicker = new ((void *)permbuffer_ptr.addr) LightFlickerOverlay();
  permbuffer_ptr.addr += 0x360;
  flicker->InitializePerm("", &permbuffer_ptr, &permbuffer_end);
  InteractiveDisplayManager::AddDisplay(flicker);
}

typedef union variptr_u VARIPTR;
struct nufpcomjmp_s;
struct SPECIALMOVEFIXUP_s;
struct COLLECTION_s;

void ExtraCharacterFixUpAfterConfig(void);
void CharFlagsUpdate_00433600();
void AnimInclude_Init(char *filename, VARIPTR *mem, VARIPTR *mem2);
void Unk_LoadActionIndex(char *filename, char **arena);
void CharConfig_ConfigureAll(i32 count, nufpcomjmp_s *commands);
void SetPlayerIDs(i32 id0, i32 id1);
void Collection_Init(void *a, void *b, COLLECTION_s *c, u16 count, f32 f);
void FUN_00640470(char *name, void *list, COLLECTION_s *collection, i32 flags0,
                  i32 flags1, i32 a, i32 b, i32 count, variptr_u *buffer,
                  variptr_u *buffer_end, i32 c, f32 scale, i32 (*check)(i32));
i32 Collection_CheckDrivingVehicleFn(i32 id);
i32 Collection_CheckFloatingVehicleFn(i32 id);
i32 Collection_CheckFlyingVehicleFn(i32 id);
void Areas_ConfigurePlayersAndResidents(variptr_u *buffer);
void SpecialMoves_Configure(char *filename, variptr_u *buffer,
                            variptr_u *buffer_end, SPECIALMOVEFIXUP_s *fixup);
void initHose();

typedef struct nufpar_s NUFPAR;
extern nufpcomjmp_s g_unk00935288[5];
extern char g_unk00935570[8];
struct COLLECTION_s;
extern COLLECTION_s g_unk009c48a0;
struct COLLECTION_s;
extern COLLECTION_s g_unk009c48b8;
extern COLLECTION_s g_unk009c48d4;
extern COLLECTION_s g_unk009c48ec;
struct COLLECTION_s;
extern COLLECTION_s g_unk009c4904;
struct COLLECTION_s;
extern COLLECTION_s MiniKitCollection;
struct COLLECTION_s;
extern COLLECTION_s g_unk009c4934;
struct Collection00434630;
extern Collection00434630 g_unk00acfbd8;
extern i32 PlayerID[2];
extern i32 g_unk00962fc4;
extern i32 g_unk00a93750;
extern f32 g_unk0096495c;
extern SPECIALMOVEFIXUP_s *g_unk00acc808;
extern LEVELDATA_s *LDataList;
extern i32 LEVELCOUNT;

static void Unk_004f7920() {
  LoadPerm2();
  AnimInclude_Init("chars\\animincludes.txt", &permbuffer_ptr, &permbuffer_end);
  ((void (*)(char *, variptr_u *, variptr_u *))Unk_LoadActionIndex)(
      "chars\\animindexes.txt", &permbuffer_ptr, &permbuffer_end);
  CharConfig_ConfigureAll(1, g_unk00935288);
  SetPlayerIDs(PlayerID[0], PlayerID[1]);
  ExtraCharacterFixUpAfterConfig();
  g_unk00a93750 = g_unk00962fc4 == 0;
  APILoadCharacterModels((APICHARACTERMODELLIST_s *)g_unk00935570, 1,
                         &permbuffer_ptr, permbuffer_end, 1, 0, 0, 1);
  g_unk0096495c = 0.8f;
  Collection_Init("All", NULL, (COLLECTION_s *)((i32 *)&g_unk00acfbd8), 0xf,
                  g_unk0096495c);
  FUN_00640470("Characters", g_unk009cc804, &g_unk009c48b8, 0, 0x4002000, 0, 0,
               0xc, &permbuffer_ptr, &permbuffer_end, 0, g_unk0096495c, NULL);
  FUN_00640470("Vehicles", NULL, &g_unk009c48d4, 0x2000, 0x4000000, 0, 0, 7,
               &permbuffer_ptr, &permbuffer_end, 0, g_unk0096495c, NULL);
  FUN_00640470("Minikits", NULL, &MiniKitCollection, 0x4000000, 0, 0, 0, 0xc,
               &permbuffer_ptr, &permbuffer_end, 0, g_unk0096495c, NULL);
  FUN_00640470("Shop", NULL, &g_unk009c48ec, 0, 0, 0, 1, 0xa, &permbuffer_ptr,
               &permbuffer_end, 0, g_unk0096495c, NULL);
  FUN_00640470("DrivingVehicles", NULL, &g_unk009c48a0, 0x2000, 0x4000000, 0, 0,
               4, &permbuffer_ptr, &permbuffer_end, 0, g_unk0096495c,
               Collection_CheckDrivingVehicleFn);
  FUN_00640470("FloatingVehicles", NULL, &g_unk009c4934, 0x2000, 0x4000000, 0,
               0, 5, &permbuffer_ptr, &permbuffer_end, 0, g_unk0096495c,
               Collection_CheckFloatingVehicleFn);
  FUN_00640470("FlyingVehicles", NULL, &g_unk009c4904, 0x2000, 0x4000000, 0, 0,
               5, &permbuffer_ptr, &permbuffer_end, 0, g_unk0096495c,
               Collection_CheckFlyingVehicleFn);
  g_unk009c48d4.flags |= 1;
  MiniKitCollection.flags |= 1;
  g_unk009c48a0.flags |= 1;
  g_unk009c4934.flags |= 1;
  g_unk009c4904.flags |= 1;
  ((void (*)(variptr_u *, variptr_u *))Areas_ConfigurePlayersAndResidents)(
      &permbuffer_ptr, &permbuffer_end);
  SpecialMoves_Configure("chars\\specialmoves.txt", &permbuffer_ptr,
                         &permbuffer_end, g_unk00acc808);
  CharFlagsUpdate_00433600();
  for (i32 i = 0; i < LEVELCOUNT; i++) {
    if (LDataList[i].flags & 0x400) {
      LDataList[i].music_tracks[0][1] =
          music_man.GetTrackHandle(1, "Level_Complete");
      LDataList[i].music_tracks[0][0] = LDataList[i].music_tracks[0][1];
      LDataList[i].music_tracks[1][1] =
          music_man.GetTrackHandle(2, "Level_Complete");
      LDataList[i].music_tracks[1][0] = LDataList[i].music_tracks[1][1];
      LDataList[i].music_tracks[2][1] =
          music_man.GetTrackHandle(0x20, "Level_Complete");
      LDataList[i].music_tracks[2][0] = LDataList[i].music_tracks[2][1];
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
typedef struct nusound_filename_info_s nusound_filename_info_s;
struct TEXTENTRY;
struct LEVELOBJECT;
struct LEVELSPLINE;
typedef struct CHARFIXUP_s CHARFIXUP;
struct CHEATENTRY_s;
struct EXTRAACTIONDATA_s;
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
void FUN_005a5450(i32 a, i32 b);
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
AREADATA_s *Areas_ConfigureList(char *path, variptr_u *buffer,
                                variptr_u *buffer_end, i32 max_count,
                                i32 *count_out);
void FUN_004ab9d0();
EDATA_s *Episodes_ConfigureList(char *path, VARIPTR *buffer,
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
                         i32 animation_capacity, CHARACTERDATA *characters,
                         void *lights);
void SetActionInfo(SGO_Action_s *action_info,
                   EXTRAACTIONDATA_s *extra_action_data);
void CharPivot_Init(char *file, VARIPTR *buf);
GIZAIMESSAGESYS *CreateGizAIMessageSys(VARIPTR *buffer, VARIPTR *buffer_end,
                                       i32 count);
void LoadVersionName(char *file);
void Game_Configure(char *file, variptr_u *buf, variptr_u buf_end,
                    i32 max_supercounters);
void CopyTables_005f9550(u8 **cursor);
void Unk_00674c00(void);
void Unk_004db8e0(void);
void PcControlRegister(PC_CONTROL_CONFIG *config, VARIPTR *buffer,
                       VARIPTR *end);
extern "C" i32 PcInput_SetValue_0051df90(i32 value);
void PcInput_SetValue_0051ff30(i32 v);
void FUN_004f6860(i32 unused, i32 unused2, f32 v);
i32 PcInputCommandAllowed(i32 port, i32 command);
void FUN_00408830(i32 v);
void GizObstacle_SetDefaultSFXFn_BATMAN(void *world,
                                        struct GIZOBSTACLE_s *obstacle);
void FUN_004ab800(LEVELDATA_s *level);
extern "C" void FUN_0063e980(struct Unk63e980Owner *object);
extern "C" void _UCToString(i32 code, char *destination);
struct ANI3_BUFFER;
struct NUHGOBJ_EVAL;
struct NUHGOBJ_JOINT_OVERRIDE;
void NuAnimBuffProceduralAnimation(ANI3_BUFFER *, NUHGOBJ_EVAL *, i32,
                                   NUHGOBJ_JOINT_OVERRIDE *);
extern nusound_filename_info_s *g_unk00a948fc;
extern void *OldLevelHackData;
extern void *LevelHackData;
extern i32 LevelHackDataSize;
extern Fade g_unk0095e8f0;
extern BlackWipe g_unk0095e8f8;
extern StillScreenWipe g_unk0095e900;
extern StillScreen g_unk0095e908;
extern SpinWipe g_unk0095e910;
extern CrossFade g_unk0095e918;
extern BlackCrossFade g_unk0095e920;
extern FadeSystem *g_unk009c9bec;
extern i32 g_unk00935e34;
extern i32 g_unk00ad00a4;
extern i32 g_unk00961144;
extern Unk426270Sc g_unk00937378[750];
extern LEVELSPLINE g_unk009371d8[26];
extern void (*g_unk00aaf6e0)();
extern i32 CHARCOUNT;
typedef struct CHARFIXUP_s CHARFIXUP;
extern i16 id_WEIRDO1;
extern i16 id_WEIRDO2;
extern i16 id_BATMAN;
extern u16 id_BATCAR;
extern i16 id_ROBIN;
extern i16 id_ALFRED;
extern u16 id_HENCHMAN;
extern i16 id_GLIDEPACK;
extern i16 id_TWOFACE;
extern u16 id_HARLEYQUINN;
extern u16 id_CATWOMAN;
extern i16 id_CATWOMAN2;
extern i16 id_RIDDLER;
extern u16 id_MADHATTER;
extern i16 id_POISONBATTRAP;
extern i16 id_CIVVY;
extern i16 id_WHIP;
extern i16 id_PENGUIN_BOMB;
extern i16 id_PENGUIN_GOON;
extern i16 id_PENGUIN_GOON_GUN;
extern i16 id_JOKER_GOON;
extern i16 id_JOKER_GOON_GUN;
extern i16 id_RIDDLER_GOON;
extern i16 id_RIDDLER_GOON_GUN;
extern u16 id_DODGEM;
extern i16 id_CLAYFACE;
extern i16 id_PENGUIN;
extern i16 id_UMBRELLA;
extern u16 id_POISONIVY;
extern u16 id_BATBIKE;
extern u16 id_BATMOBILE;
extern i16 id_MRFREEZE;
extern i16 id_POLICECHOPPER;
extern u16 id_POLICEMAN1;
extern i16 id_BAT;
extern i16 id_RAT;
extern u16 id_BATBOAT;
extern u16 id_ROBINJETSKI;
extern u16 id_POLICEJETSKI;
extern i16 id_HEROSUPERKIT;
extern i16 id_VILLAINSUPERKIT;
extern u16 id_ROBINSUB;
extern u16 id_PENGUIN_SUB;
extern u16 id_PENGUIN_UBOAT;
extern u16 id_WATER_CANNON;
extern i16 id_PENG_MINES;
extern i16 id_JOKER;
extern i16 id_TWO_FACE_TRUCK;
extern i16 id_DRAGBOMBGROUND;
extern i16 id_DRAGBOMBAIR;
extern i16 id_DRAGBOMBWATER;
extern i16 id_DRAGBOMBBONUS;
extern i16 id_DRAGBOMBBONUS2;
extern u16 id_CROCODILE;
extern u16 id_BATWING;
extern u16 id_SCARECROWPLANE;
extern u16 id_BATTANK;
extern u16 id_JOKERCOPTER;
extern i16 id_JGOONHELI;
extern u16 id_MANBAT;
extern u16 id_KILLERMOTH;
extern u16 id_TREX;
extern u16 id_RAPTOR;
extern u16 id_NIGHTWING;
extern i16 id_BATGIRL;
extern u16 id_JOKERTRUCK;
extern u16 id_HARLEY4X4;
extern i16 id_BOMBCAR;
extern u16 id_STOMPYROBOT;
extern u16 id_POLICECHOPPERBOSS;
extern i16 id_WRECKINGBALLARM;
extern i16 id_POLICETRUCK;
extern u16 id_BATCOPTER;
extern u16 id_DUSTBINLORRY;
extern u16 id_KILLERCROCJETSKI;
extern u16 id_BOSSBOT;
extern u16 id_COMMIGORDON;
extern u16 id_CLOWNWALKER;
extern u16 id_CLOWNWALKERP2;
extern i16 id_FAIRCRANE;
extern i16 id_BULLDOZER;
extern u16 id_WALKERSUIT;
extern u16 id_HOVERGUNKER;
extern u16 id_RIDDLERJET;
extern u16 id_RIDECROC;
extern i16 id_DUMMYCHAR;
extern i16 id_DUMMYCHARB;
extern i16 id_DUMMYCHARC;
extern u16 id_POLICEBIKE;
extern u16 id_ICECREAMVAN;
extern u16 id_BIGMOWER;
extern CHARFIXUP g_unk00935578[112];
extern i16 id_BATMAN;
extern i16 id_ROBIN;
extern i16 id_DEFAULTCHARACTER[2];
extern CHARVARIANT g_unk00936394[14];
extern CHEATENTRY_s g_unk00936dc8[37];
struct AREADATA_s;
extern AREADATA_s *ADataList;
extern i32 AREACOUNT;
extern i32 EPISODECOUNT;
extern i16 id_WEIRDO1;
extern i16 id_WEIRDO2;
struct SGO_Action_s;
extern SGO_Action_s *g_unk00941cb0;
extern EXTRAACTIONDATA_s g_unk00941cb8[38];
struct GIZAIMESSAGESYS_s;
extern GIZAIMESSAGESYS_s *gizaimessagesys;
class SfxThingManager;
extern SfxThingManager *g_sfxThingManager;
extern vufnt_s *SmartTextFont;
extern vufnt_s *QFont2D;

#define THINGS_BUF (&permbuffer_ptr)
#define THINGS_END (&permbuffer_end)

static void Unk_004f7d80(i32 show_legal) {
  if (Text_Language == 0)
    Text_LoadFont("stuff\\text\\batman_font_j", THINGS_BUF, THINGS_END);
  else
    Text_LoadFont("stuff\\text\\batman_font", THINGS_BUF, THINGS_END);
  while (g_unk009cc0d0 != 3) {
  }
  Text_InitStringTable(0x3e8, THINGS_BUF, THINGS_END);
  Text_InitTable(g_unk009433b8, 0, 0x3e7);
  Text_LoadStrings(THINGS_BUF, THINGS_END);
  Text_InitDefaultStrings();
  g_unk009cc0d4 = 1;
  if (show_legal != 0)
    Unk_004f5e40();
  NuStringFilterLoad("stuff\\text\\badwords.txt", THINGS_BUF, permbuffer_end);
  g_unk00a948fc = ConfigureMusic("audio\\music.txt", THINGS_BUF, THINGS_END);
  SfxSetFileTable((sfx_file_info_s *)g_unk00a948fc);
  InitSfx(THINGS_BUF, permbuffer_end, "Audio\\Audio.cfg");
  g_unk009cbed8 = 1;
  FUN_005a5450((i32)THINGS_BUF, *(i32 *)THINGS_END);
  OldLevelHackData = GameBufferAlloc(THINGS_BUF, THINGS_END, 0x80);
  LevelHackData = GameBufferAlloc(THINGS_BUF, THINGS_END, 0x80);
  LevelHackDataSize = 0;
  ((void (*)(variptr_u *, variptr_u))FUN_004a77c0)(THINGS_BUF, permbuffer_end);
  FadeSys.Init();
  FadeSys.AddFade((FadeBase *)&g_unk0095e8f0);
  FadeSys.AddFade((FadeBase *)&g_unk0095e8f8);
  FadeSys.AddFade((FadeBase *)&g_unk0095e900);
  FadeSys.AddFade((FadeBase *)&g_unk0095e908);
  FadeSys.AddFade((FadeBase *)&g_unk0095e918);
  FadeSys.AddFade((FadeBase *)&g_unk0095e910);
  FadeSys.AddFade((FadeBase *)&g_unk0095e920);
  g_unk009c9bec = &FadeSys;
  if (g_unk00935e34 != 0) {
    g_unk00ad00a4 = 1;
    g_unk00961144 = 0;
  }
  LevelObjects_InitForGame((LEVELOBJECT *)g_unk00937378, THINGS_BUF, THINGS_END,
                           0x2ee, 0x1f40);
  LevelSplines_InitForGame(g_unk009371d8);
  LoadPermLoadSaveIconScene();
  theMemoryManager->Initialise(*THINGS_BUF, *THINGS_END, 0x200);
  SfxThingManager_Create();
  RegisterLswGizmoTypes(THINGS_BUF, THINGS_END);
  GameAnimSys_AllocateLevelProgressData(THINGS_BUF, THINGS_END, 0x280, 0xc);
  ((void (*)(variptr_u *, variptr_u *))FUN_00481af0)(THINGS_BUF, THINGS_END);
  Status_LoadVec();
  g_unk00aaf6e0 = ((void (*)())GizObstacle_SetDefaultSFXFn_BATMAN);
  FUN_00477ec0();
  SetProceduralAnimationFn(NuAnimBuffProceduralAnimation);
  CDataList =
      ConfigureCharacterList("chars\\chars.txt", THINGS_BUF, THINGS_END, 0x148,
                             &CHARCOUNT, 0x240, (void **)&GCDataList);
  CharScenes_Init(THINGS_BUF, THINGS_END);
  IconScenes_Init("stuff\\icons\\", THINGS_BUF, THINGS_END);
  FixUpCharacters(g_unk00935578);
  MiniKits_Init(THINGS_BUF, THINGS_END);
  CharacterBitsAlloc((u32 *)THINGS_BUF);
  id_DEFAULTCHARACTER[0] = id_BATMAN;
  id_DEFAULTCHARACTER[1] = id_ROBIN;
  SetPlayerIDs(id_DEFAULTCHARACTER[0], id_DEFAULTCHARACTER[1]);
  CharVariants_Init(g_unk00936394, 0xe);
  CheatSys_Init(g_unk00936dc8);
  LDataList = Levels_ConfigureList("levels\\levels.txt", THINGS_BUF, THINGS_END,
                                   0x16d, &LEVELCOUNT, FUN_004ab800);
  FixUpLevels();
  ADataList = Areas_ConfigureList("levels\\areas.txt", THINGS_BUF, THINGS_END,
                                  0x48, &AREACOUNT);
  FUN_004ab9d0();
  EDataList = Episodes_ConfigureList("levels\\episodes.txt", THINGS_BUF,
                                     THINGS_END, 6, &EPISODECOUNT);
  Customiser::Configure("chars\\weirdo\\customiser_data.txt", THINGS_BUF,
                        THINGS_END, id_WEIRDO1, id_WEIRDO2, 0xc, 0x12, 0xf,
                        LevelObject_FindIndexFromName);
  FUN_00434120();
  InitGameAfterConfig();
  CutScenes_ConfigureList("cut\\cutscenes.txt", THINGS_BUF, permbuffer_end);
  CutScenePlayer_Configure("cut\\clips.txt", THINGS_BUF, THINGS_END,
                           &g_unk009cc834, &g_unk009cc838, &g_unk009cc83c,
                           &g_unk009cc840, &g_unk009cc844, &g_unk009cc848,
                           &g_unk009cc84c);
  APICharacterSysInit(THINGS_BUF, permbuffer_end, CHARCOUNT, 0x30, 0x1a3, 0x900,
                      CDataList, FUN_0063e980);
  SetActionInfo(g_unk00941cb0, g_unk00941cb8);
  ((void (*)(char *, variptr_u *, variptr_u))CharPivot_Init)(
      "chars\\pivots.txt", THINGS_BUF, permbuffer_end);
  (*(GIZAIMESSAGESYS **)&gizaimessagesys) =
      CreateGizAIMessageSys(THINGS_BUF, THINGS_END, 0x40);
  *(u32 *)THINGS_BUF = (*(u32 *)THINGS_BUF + 0xf) & ~0xfu;
  LoadVersionName("stuff\\version.txt");
  if (g_unk009c4a04 != 0)
    BackDrop_Init("stuff\\starfield.gsc", THINGS_BUF, THINGS_END);
  LoadPerm1();
  Unk_004f7920();
  Game_Configure("stuff\\game.txt", THINGS_BUF, permbuffer_end, 1);
  ((void (*)(variptr_u *, variptr_u))CopyTables_005f9550)(THINGS_BUF,
                                                          permbuffer_end);
  ((void(__fastcall *)(void *))Unk_00674c00)(g_sfxThingManager);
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
  PcInput_SetValue_0051df90((i32)_UCToString);
  PcInput_SetValue_0051ff30((i32)PcInputCommandAllowed);
  permbuffer_ptr.void_ptr = (void *)((permbuffer_ptr.addr + 0xf) & ~0xf);
  g_unk00943098 = 1;
}

struct vufnt_s;
struct BGPROCREQ;
extern "C" void CreateFadeMaterials(void);
APIOBJECTSYS_s *APIObjectSysInit(i32 size, variptr_u *buf, variptr_u *buf_end);
void Unk_005a0e10(void);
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
void __fastcall NuMusic_Process_005380d0(NuMusic *music, f32 delta);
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
extern i32 g_unk0093ff40;
extern i32 g_unk009c9c38;
extern numtx_s numtx_identity; // identity
extern i32 GAMEDEMO;
extern i32 readpads_always;
extern TIMER g_unk00a94ff0;
extern i32 menu_flash;
extern i32 g_unk0099d384;
extern i32 saveload_status;
extern f32 g_unk00a9501c;
extern i32 CUTSTOPGAME;

extern CutDrawSystem g_unk00935f04;

static void Unk_004f9840(void);

// The start-up screens: shows the legal/logo objects, each faded in, held and
// faded out in turn, while Unk_004f7d80 loads the permanent data in the
// background. Without them the data is loaded in the foreground.
void FUN_004f84b0(void) {
  if (0) {
    // Called somewhere in this object and optimised out; where isn't known.
    Unk_004f9840();
  }
  WORLDINFO_s *world;
  FUN_004f53f0();
  CreateFadeMaterials();
  if (g_unk009cbed4 == 0) {
    g_unk009cbed0 = APIObjectSysInit(0x1648, THINGS_BUF, THINGS_END);
  }
  ((void (*)(i32))Unk_005a0e10)(1);
  g_unk00943098 = 0;
  g_unk009cbed8 = 0;
  world = WORLD;
  WORLD = NULL;
  if (g_unk0093ff40 != 0 && g_unk009c9c38 == 0) {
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
    FRAMETIME = g_unk00a94fe4;
    elapsed = 0.0f;
    fade_out = g_unk0094314c;
    (*(SpecialMtx *)&pNuCam->mtx.m00) = (*(SpecialMtx *)&numtx_identity.m00);
    pNuCam->near_clip = 0.15f;
    pNuCam->far_clip = 10000.0f;
    NuCameraSet((i32)pNuCam);
    InitPanel(Game_->options.widescreen);
    NuQFntSetCoordinateSystem(3);
    memset(&save_icon, 0, sizeof(save_icon));
    scale.x = scale.y = scale.z = 0.125f;
    NuMtxSetScale((numtx_s *)&save_icon_mtx, &scale);
    save_icon_mtx.m[3][2] = 1.0f;
    save_icon_time = Unk_004f4e70(2.5f);
    g_unk009cc0d0 = 3;
    menu_time = 0.0f;
    card_time = 0.0f;
    if (GAMEDEMO != 0) {
      card_time = Unk_004f4e70(0.2f);
    }
    memset(&legal, 0, sizeof(legal));
    legal_time = 0.0f;
    if (g_unk00a95070 == 0) {
      logo_time = 0.0f;
    } else {
      logo_time = Unk_004f4e70(4.0f);
    }
    g_unk009cc0d8 = 0.0f;
    memset(&logo, 0, sizeof(logo));
    memset(g_unk009cbee0, 0, sizeof(g_unk009cbee0));
    intro_time = Unk_004f4e70(3.0f);
    bgPostRequest((void *)Unk_004f7d80, NULL, NULL, 0);
    while (g_unk00943098 == 0 || fade_out > 0.0f) {
      NuFrameBegin();
      readpads_always = 1;
      ReadPads();
      FUN_004b3560(GamePad, 0);
      Unk_004f5740(legal_time, logo_time);
      if (g_unk009cbedc != NULL && legal_time >= Unk_004f4e70(5.0f) &&
          logo_time >= Unk_004f4e70(4.0f) &&
          g_unk009cc0d8 < g_unk0094313c + g_unk00943140 + 0.1f) {
        if (g_unk009cc0d8 < g_unk0094313c) {
          g_unk009cc0d8 += FRAMETIME;
          if (g_unk009cc0d8 > g_unk0094313c) {
            g_unk009cc0d8 = g_unk0094313c;
          }
        } else if (g_unk00943098 != 0) {
          g_unk009cc0d8 += FRAMETIME;
        }
      }
      elapsed += FRAMETIME;
      UpdateTimer(&g_unk00a94ff0);
      menu_flash =
          NuFmod(g_unk00a94ff0.time_elapsed_mod_seconds, 0.2f) < 0.1f ? 1 : 0;
      if (g_unk00a27b4c == 0) {
        NuSound3Update();
        NuMusic_Process_005380d0(&music_man, FRAMETIME);
      }
      if (save_icon_time < Unk_004f4e70(2.5f) && g_unk00a948b4 != NULL) {
        if (save_icon_time == 0.0f &&
            !NuSpecialExistsFn((nuhspecial_s *)&save_icon)) {
          if (!NuSpecialFind((nugscn_s *)g_unk00a948b4,
                             (nuhspecial_s *)&save_icon, g_unk00937378->name,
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
      if (menu_time < g_unk00943148 + g_unk0094314c &&
          save_icon_time >= Unk_004f4e70(2.5f) && Text_IsFontLoaded()) {
        if (g_unk009cc0d0 == 0) {
          NewMenuBatte(7, 0, -1);
          FadeSys.fade = -1.0f;
          g_unk009cc0d0 = 1;
        }
        if (g_unk009cc0d0 == 1 && g_unk0099d384 == 0) {
          g_unk009cc0d0 = 2;
        }
        if (g_unk009cc0d0 == 2) {
          menu_time += FRAMETIME;
          if (menu_time >= g_unk00943148 + g_unk0094314c) {
            g_unk009cc0d0 = 3;
          }
        }
      }
      if (card_time < Unk_004f4e70(0.2f) &&
          save_icon_time >= Unk_004f4e70(2.5f) && g_unk009cc0d0 == 3 &&
          g_unk009cc0d4 != 0 && saveload_status == 1 && g_unk0099d384 == 0) {
        card_time += FRAMETIME;
        if (card_time >= Unk_004f4e70(0.2f)) {
          card_time = Unk_004f4e70(0.2f);
        }
      }
      if (legal_time < Unk_004f4e70(5.0f) &&
          save_icon_time >= Unk_004f4e70(2.5f) && g_unk009cc0d0 == 3 &&
          card_time >= Unk_004f4e70(0.2f) && g_unk009cc0c4 != 0) {
        if (legal_time == 0.0f && !NuSpecialExistsFn((nuhspecial_s *)&legal)) {
          if (g_unk009cc0c0 == NULL || !FUN_004f6080(&legal_mtx, &legal)) {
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
          save_icon_time >= Unk_004f4e70(2.5f) && g_unk009cc0d0 == 3 &&
          card_time >= Unk_004f4e70(0.2f) && legal_time >= Unk_004f4e70(5.0f) &&
          g_unk009cc0c4 != 0) {
        if (logo_time == 0.0f && !NuSpecialExistsFn((nuhspecial_s *)&logo)) {
          if (g_unk009cc0c8 == NULL ||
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
          save_icon_time >= Unk_004f4e70(2.5f) && g_unk009cc0d0 == 3 &&
          card_time >= Unk_004f4e70(0.2f) && legal_time >= Unk_004f4e70(5.0f) &&
          g_unk009cc0bc >= 0.1f && logo_time >= Unk_004f4e70(4.0f) &&
          Text_IsFontLoaded() && g_unk009cc0d4 != 0) {
        intro_time += FRAMETIME;
        if (intro_time > Unk_004f4e70(3.0f)) {
          intro_time = Unk_004f4e70(3.0f);
        }
      }
      if (g_unk00943098 != 0 && save_icon_time >= Unk_004f4e70(2.5f) &&
          g_unk009cc0d0 == 3 && card_time >= Unk_004f4e70(0.2f) &&
          legal_time >= Unk_004f4e70(5.0f) && logo_time >= Unk_004f4e70(4.0f) &&
          g_unk009cc0bc >= 0.1f && intro_time >= Unk_004f4e70(3.0f) &&
          g_unk009cc0d8 >= g_unk00943140 + g_unk0094313c) {
        fade_out -= FRAMETIME;
        if (fade_out < 0.0f) {
          fade_out = 0.0f;
        }
      }
      NuRndrBeginScene(1);
      NuRndrGradClear(0xf00, 0x80000000, 0x80000000, 1.0f);
      Unk_004f5ae0();
      (*(SpecialMtx *)&pNuCam->mtx.m00) = (*(SpecialMtx *)&numtx_identity.m00);
      FUN_004f4ea0();
      pNuCam->near_clip = 0.15f;
      pNuCam->far_clip = 10000.0f;
      NuCameraSet((i32)pNuCam);
      if (fade_out >= 0.1f && g_unk0094319c > 0.0f) {
        if (fade_out < g_unk0094314c) {
          alpha = (fade_out - 0.1f) / (g_unk0094314c - 0.1f);
        } else if (g_unk0094319c < 0.25f) {
          alpha = g_unk0094319c * 4.0f;
        } else {
          alpha = 1.0f;
        }
        alpha *=
            NuSinApprox((i32)(NuFmod(g_unk0094319c, 0.5f) * 2.0f * 65536.0f)) *
                0.1f +
            0.9f;
        FUN_004a9c60(alpha);
      }
      if (fade_out == g_unk0094314c) {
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
        FUN_004f4720(elapsed, g_unk009cc0d8);
        alpha = FUN_004f6970(intro_time, 3.0f);
        if (alpha > 0.0f) {
          IntroText_Draw(alpha);
        }
      }
      NuRndrEndScene();
      FRAMETIME = NuFrameEnd();
      if (FRAMETIME > g_unk00a9501c && CUTSTOPGAME == 0) {
        FRAMETIME = g_unk00a9501c;
      }
    }
    FUN_004f6130();
    if (g_unk009cc0c8 != NULL) {
      NuGScnRemove((nugscn_s *)g_unk009cc0c8);
      g_unk009cc0c8 = NULL;
    }
    WORLD = world;
  } else {
    g_unk009cc0d0 = 3;
    Unk_004f7d80(0);
    if (g_unk009cc0c0 != NULL) {
      NuGScnRemove((nugscn_s *)g_unk009cc0c0);
      g_unk009cc0c0 = NULL;
    }
    FUN_004f4e40();
    FUN_004f5d40();
    if (g_unk009cc0c8 != NULL) {
      NuGScnRemove((nugscn_s *)g_unk009cc0c8);
      g_unk009cc0c8 = NULL;
    }
    WORLD = world;
  }
  CutScenes_InitSystem((i32)&g_unk00935f04);
}

static void Unk_004f9840(void) {}
