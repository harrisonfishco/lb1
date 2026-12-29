// gameapi/unk_005e4dd0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "anim_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gizmo_unk.h"
#include "headtarget.h"
#include <stddef.h>
#include <string.h>

// FUNCTION: LEGOBATMAN 0x005e4dd0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x005e4df0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005e4e90
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005e4ea0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x005e4ec0
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x005e4ee0
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
// FUNCTION: LEGOBATMAN 0x005e4f00
static f32 NuVecDotInline(f32 *a, f32 *b);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005e4f20
static f32 NuVecMagInline(f32 *v);

struct Unk005e4f50 {
  f32 x, y, z;
  f32 Dot(const Unk005e4f50 *o);
};

// FUNCTION: LEGOBATMAN 0x005e4f50
f32 Unk005e4f50::Dot(const Unk005e4f50 *o) {
  return x * o->x + y * o->y + z * o->z;
}

// GLOBAL: LEGOBATMAN 0x009617e4
extern "C" extern "C" char *Tube_OutputName = "Active";
// GLOBAL: LEGOBATMAN 0x009618a4
i16 ClimbDefault = -1;
// GLOBAL: LEGOBATMAN 0x009618a8
i16 ClimbAlt = -1;
// GLOBAL: LEGOBATMAN 0x009618ac
i16 g_unk009618ac = -1;
// GLOBAL: LEGOBATMAN 0x009618b0
i16 g_unk009618b0 = -1;
// GLOBAL: LEGOBATMAN 0x009618b4
i16 g_unk009618b4 = -1;
// GLOBAL: LEGOBATMAN 0x009618b8
i16 g_unk009618b8 = -1;
// GLOBAL: LEGOBATMAN 0x009618bc
i16 g_unk009618bc = -1;
// GLOBAL: LEGOBATMAN 0x009618c0
i16 g_unk009618c0 = -1;
// GLOBAL: LEGOBATMAN 0x009618c4
i16 g_unk009618c4 = -1;
// GLOBAL: LEGOBATMAN 0x009618c8
i16 g_unk009618c8 = -1;
// GLOBAL: LEGOBATMAN 0x009618cc
i16 g_unk009618cc = -1;
// GLOBAL: LEGOBATMAN 0x009618d0
i16 g_unk009618d0 = -1;
// GLOBAL: LEGOBATMAN 0x009618d4
i16 g_unk009618d4 = -1;
// GLOBAL: LEGOBATMAN 0x009618d8
i16 g_unk009618d8 = -1;
// GLOBAL: LEGOBATMAN 0x009618dc
i16 g_unk009618dc = -1;
// GLOBAL: LEGOBATMAN 0x009618e0
i16 g_unk009618e0 = -1;
// GLOBAL: LEGOBATMAN 0x009618e4
i16 g_unk009618e4 = -1;
// GLOBAL: LEGOBATMAN 0x009618e8
i16 g_unk009618e8 = -1;
// GLOBAL: LEGOBATMAN 0x009618ec
i16 g_unk009618ec = -1;
// GLOBAL: LEGOBATMAN 0x009618f0
i16 g_unk009618f0 = -1;
// GLOBAL: LEGOBATMAN 0x009618f4
i16 g_unk009618f4 = -1;
// GLOBAL: LEGOBATMAN 0x009618f8
i16 g_unk009618f8 = -1;
// GLOBAL: LEGOBATMAN 0x009618fc
i16 g_unk009618fc = -1;
// GLOBAL: LEGOBATMAN 0x00961900
i16 g_unk00961900 = -1;
// GLOBAL: LEGOBATMAN 0x00961904
i16 g_unk00961904 = -1;
// GLOBAL: LEGOBATMAN 0x00961908
i16 g_unk00961908 = -1;
// GLOBAL: LEGOBATMAN 0x0096190c
i16 g_unk0096190c = -1;
// GLOBAL: LEGOBATMAN 0x00961910
i16 g_unk00961910 = -1;
// GLOBAL: LEGOBATMAN 0x00961914
i16 g_unk00961914 = -1;
// GLOBAL: LEGOBATMAN 0x00961918
i16 g_unk00961918 = -1;
// GLOBAL: LEGOBATMAN 0x0096191c
i16 g_unk0096191c = -1;
// GLOBAL: LEGOBATMAN 0x00961920
i16 g_unk00961920 = -1;
// GLOBAL: LEGOBATMAN 0x00961924
i16 g_unk00961924 = -1;
// GLOBAL: LEGOBATMAN 0x00961928
i16 g_unk00961928 = -1;
// GLOBAL: LEGOBATMAN 0x0096192c
i16 g_unk0096192c = -1;
// GLOBAL: LEGOBATMAN 0x00961930
i16 g_unk00961930 = -1;
// GLOBAL: LEGOBATMAN 0x00961934
i16 g_unk00961934 = -1;
// GLOBAL: LEGOBATMAN 0x00961938
i16 g_unk00961938 = -1;
// GLOBAL: LEGOBATMAN 0x0096193c
i16 g_unk0096193c = -1;
// GLOBAL: LEGOBATMAN 0x00961940
i16 g_unk00961940 = -1;
// GLOBAL: LEGOBATMAN 0x00961944
i16 g_unk00961944 = -1;
// GLOBAL: LEGOBATMAN 0x00961948
i16 g_unk00961948 = -1;
// GLOBAL: LEGOBATMAN 0x0096194c
i16 g_unk0096194c = -1;
// GLOBAL: LEGOBATMAN 0x00961950
i16 g_unk00961950 = -1;
// GLOBAL: LEGOBATMAN 0x00961954
i16 g_unk00961954 = -1;
// GLOBAL: LEGOBATMAN 0x00961958
i16 g_unk00961958 = -1;
// GLOBAL: LEGOBATMAN 0x0096195c
u16 g_unk0096195c = 65535;
// GLOBAL: LEGOBATMAN 0x00961960
i16 g_unk00961960 = -1;
// GLOBAL: LEGOBATMAN 0x00961964
i16 g_unk00961964 = -1;
// GLOBAL: LEGOBATMAN 0x00961968
i16 g_unk00961968 = -1;
// GLOBAL: LEGOBATMAN 0x0096196c
i16 g_unk0096196c = -1;
// GLOBAL: LEGOBATMAN 0x00961970
i16 g_unk00961970 = -1;
// GLOBAL: LEGOBATMAN 0x00961974
i16 g_unk00961974 = -1;
// GLOBAL: LEGOBATMAN 0x00961978
i16 g_unk00961978 = -1;
// GLOBAL: LEGOBATMAN 0x0096197c
i16 g_unk0096197c = -1;
// GLOBAL: LEGOBATMAN 0x00961980
i16 LEGOACT_SUPERCARRY_IDLE = -1;
// GLOBAL: LEGOBATMAN 0x00961984
i16 LEGOACT_SUPERCARRY_WALK = -1;
// GLOBAL: LEGOBATMAN 0x00961988
i16 LEGOACT_SUPERCARRY_THROW = -1;
// GLOBAL: LEGOBATMAN 0x0096198c
i16 LEGOACT_SUPERCARRY_PUTDOWN = -1;
// GLOBAL: LEGOBATMAN 0x00961990
i16 LEGOACT_SUPERCARRY_BASH = -1;
// GLOBAL: LEGOBATMAN 0x00961994
i16 LEGOACT_SUPERCARRY_JUMP = -1;
// GLOBAL: LEGOBATMAN 0x00961998
i16 LEGOACT_SUPERCARRY_LAND = -1;
// GLOBAL: LEGOBATMAN 0x0096199c
i16 g_unk0096199c = -1;
// GLOBAL: LEGOBATMAN 0x009619a0
i16 LEGOACT_SUPERCARRY_FALLLAND = -1;
// GLOBAL: LEGOBATMAN 0x009619a4
i16 ClimbOverride = -1;
// GLOBAL: LEGOBATMAN 0x009619a8
i16 g_unk009619a8 = -1;
// GLOBAL: LEGOBATMAN 0x009619ac
i16 g_unk009619ac = -1;
// GLOBAL: LEGOBATMAN 0x009619b0
i16 g_unk009619b0 = -1;
// GLOBAL: LEGOBATMAN 0x009619b4
i16 g_unk009619b4 = 1;
// GLOBAL: LEGOBATMAN 0x009619b8
i16 g_unk009619b8 = -1;
// GLOBAL: LEGOBATMAN 0x009619bc
i16 g_unk009619bc = -1;
// GLOBAL: LEGOBATMAN 0x009619c0
i16 g_unk009619c0 = -1;
// GLOBAL: LEGOBATMAN 0x009619c4
i16 g_unk009619c4 = -1;
// GLOBAL: LEGOBATMAN 0x009619c8
i16 g_unk009619c8 = -1;
// GLOBAL: LEGOBATMAN 0x009619cc
i16 g_unk009619cc = -1;
// GLOBAL: LEGOBATMAN 0x009619d0
i16 g_unk009619d0 = -1;
// GLOBAL: LEGOBATMAN 0x009619d4
i16 g_unk009619d4 = -1;
// GLOBAL: LEGOBATMAN 0x009619d8
i16 g_unk009619d8 = -1;
// GLOBAL: LEGOBATMAN 0x009619dc
i16 g_unk009619dc = -1;
// GLOBAL: LEGOBATMAN 0x009619e0
i16 g_unk009619e0 = -1;
// GLOBAL: LEGOBATMAN 0x009619e4
i16 g_unk009619e4 = -1;
// GLOBAL: LEGOBATMAN 0x009619e8
i16 g_unk009619e8 = -1;
// GLOBAL: LEGOBATMAN 0x009619ec
i16 g_unk009619ec = -1;
// GLOBAL: LEGOBATMAN 0x009619f0
i16 g_unk009619f0 = -1;
// GLOBAL: LEGOBATMAN 0x009619f4
i16 g_unk009619f4 = -1;
// GLOBAL: LEGOBATMAN 0x009619f8
i16 g_unk009619f8 = -1;
// GLOBAL: LEGOBATMAN 0x009619fc
i16 g_unk009619fc = -1;
// GLOBAL: LEGOBATMAN 0x00961a00
i16 g_unk00961a00 = -1;
// GLOBAL: LEGOBATMAN 0x00961a04
i16 g_unk00961a04 = -1;
// GLOBAL: LEGOBATMAN 0x00961a08
i16 g_unk00961a08 = -1;
// GLOBAL: LEGOBATMAN 0x00961a10
i16 g_unk00961a10 = -1;
// GLOBAL: LEGOBATMAN 0x00961a14
i16 g_unk00961a14 = -1;
// GLOBAL: LEGOBATMAN 0x00961a18
i16 g_unk00961a18 = -1;
// GLOBAL: LEGOBATMAN 0x00961a1c
i16 g_unk00961a1c = -1;
// GLOBAL: LEGOBATMAN 0x00961a20
i16 g_unk00961a20 = -1;
// GLOBAL: LEGOBATMAN 0x00961a24
i16 g_unk00961a24 = -1;
// GLOBAL: LEGOBATMAN 0x00961a28
i16 g_unk00961a28 = -1;
// GLOBAL: LEGOBATMAN 0x00961a2c
i16 g_unk00961a2c = -1;
// GLOBAL: LEGOBATMAN 0x00961a30
i16 g_unk00961a30 = -1;
// GLOBAL: LEGOBATMAN 0x00961a34
i16 g_unk00961a34 = -1;
// GLOBAL: LEGOBATMAN 0x00961a38
i16 g_unk00961a38 = -1;
// GLOBAL: LEGOBATMAN 0x00961a3c
i16 g_unk00961a3c = -1;
// GLOBAL: LEGOBATMAN 0x00961a40
i16 g_unk00961a40 = -1;
// GLOBAL: LEGOBATMAN 0x00961a44
i16 g_unk00961a44 = -1;
// GLOBAL: LEGOBATMAN 0x00961a48
i16 g_unk00961a48 = -1;
// GLOBAL: LEGOBATMAN 0x00961a4c
i16 g_unk00961a4c = -1;
// GLOBAL: LEGOBATMAN 0x00961a50
i16 g_unk00961a50 = -1;
// GLOBAL: LEGOBATMAN 0x00961a54
i16 g_unk00961a54 = -1;
// GLOBAL: LEGOBATMAN 0x00961a58
i16 g_unk00961a58 = -1;
// GLOBAL: LEGOBATMAN 0x00961a5c
i16 g_unk00961a5c = -1;
// GLOBAL: LEGOBATMAN 0x00961a60
i16 g_unk00961a60 = -1;
// GLOBAL: LEGOBATMAN 0x00961a64
i16 g_unk00961a64 = -1;
// GLOBAL: LEGOBATMAN 0x00961a68
i16 g_unk00961a68 = -1;
// GLOBAL: LEGOBATMAN 0x00961a6c
i16 g_unk00961a6c = -1;
// GLOBAL: LEGOBATMAN 0x00961a70
i16 g_unk00961a70 = -1;
// GLOBAL: LEGOBATMAN 0x00961a74
i16 g_unk00961a74 = -1;
// GLOBAL: LEGOBATMAN 0x00961a78
i16 g_unk00961a78 = -1;
// GLOBAL: LEGOBATMAN 0x00961a7c
i16 g_unk00961a7c = -1;
// GLOBAL: LEGOBATMAN 0x00961a80
i16 g_unk00961a80 = -1;
// GLOBAL: LEGOBATMAN 0x00961a84
i16 g_unk00961a84 = -1;
// GLOBAL: LEGOBATMAN 0x00961a88
i16 g_unk00961a88 = -1;
// GLOBAL: LEGOBATMAN 0x00961a8c
u16 g_unk00961a8c = 65535;
// GLOBAL: LEGOBATMAN 0x00961a90
u16 g_unk00961a90 = 65535;
// GLOBAL: LEGOBATMAN 0x00961a94
i16 g_unk00961a94 = -1;
// GLOBAL: LEGOBATMAN 0x00961a98
i16 g_anim0065cc10 = -1;
// GLOBAL: LEGOBATMAN 0x00961a9c
i16 g_unk00961a9c = -1;
// GLOBAL: LEGOBATMAN 0x00961aa0
i16 g_unk00961aa0 = -1;
// GLOBAL: LEGOBATMAN 0x00961aa4
i16 g_unk00961aa4 = -1;
// GLOBAL: LEGOBATMAN 0x00961aa8
i16 g_unk00961aa8 = -1;
// GLOBAL: LEGOBATMAN 0x00961aac
i16 g_unk00961aac = -1;
// GLOBAL: LEGOBATMAN 0x00961ab0
i16 g_unk00961ab0 = -1;
// GLOBAL: LEGOBATMAN 0x00961ab4
i16 g_unk00961ab4 = -1;
// GLOBAL: LEGOBATMAN 0x00961ab8
i16 g_unk00961ab8 = -1;
// GLOBAL: LEGOBATMAN 0x00961abc
i16 g_unk00961abc = -1;
// GLOBAL: LEGOBATMAN 0x00961ac0
i16 g_unk00961ac0 = -1;
// GLOBAL: LEGOBATMAN 0x00961ac4
i16 g_unk00961ac4 = -1;
// GLOBAL: LEGOBATMAN 0x00961ac8
i16 g_unk00961ac8 = -1;
// GLOBAL: LEGOBATMAN 0x00961acc
i16 g_unk00961acc = -1;
// GLOBAL: LEGOBATMAN 0x00961ad0
i16 g_unk00961ad0 = -1;
// GLOBAL: LEGOBATMAN 0x00961ad4
i16 g_unk00961ad4 = -1;
// GLOBAL: LEGOBATMAN 0x00961ad8
i16 g_unk00961ad8 = -1;
// GLOBAL: LEGOBATMAN 0x00961adc
i16 g_unk00961adc = -1;
// GLOBAL: LEGOBATMAN 0x00961ae0
i16 DAT_00961ae0 = -1;
// GLOBAL: LEGOBATMAN 0x00961ae4
i16 g_unk00961ae4 = -1;
// GLOBAL: LEGOBATMAN 0x00961ae8
i16 g_unk00961ae8 = -1;
// GLOBAL: LEGOBATMAN 0x00961aec
i16 g_unk00961aec = -1;
// GLOBAL: LEGOBATMAN 0x00961af0
i16 g_unk00961af0 = -1;
// GLOBAL: LEGOBATMAN 0x00961af4
i16 g_unk00961af4 = -1;
// GLOBAL: LEGOBATMAN 0x00961af8
i16 DAT_00961af8 = -1;
// GLOBAL: LEGOBATMAN 0x00961afc
i16 g_unk00961afc = -1;
// GLOBAL: LEGOBATMAN 0x00961b00
i16 g_unk00961b00 = -1;
// GLOBAL: LEGOBATMAN 0x00961b04
i16 g_unk00961b04 = -1;
// GLOBAL: LEGOBATMAN 0x00961b08
i16 g_unk00961b08 = -1;
// GLOBAL: LEGOBATMAN 0x00961b0c
i16 g_unk00961b0c = -1;
// GLOBAL: LEGOBATMAN 0x00961b10
u16 g_unk00961b10 = 65535;
// GLOBAL: LEGOBATMAN 0x00961b14
i16 g_unk00961b14 = -1;
// GLOBAL: LEGOBATMAN 0x00961b18
i16 g_unk00961b18 = -1;
// GLOBAL: LEGOBATMAN 0x00961b1c
i16 g_unk00961b1c = -1;
// GLOBAL: LEGOBATMAN 0x00961b20
i16 g_unk00961b20 = -1;
// GLOBAL: LEGOBATMAN 0x00961b24
i16 g_unk00961b24 = -1;
// GLOBAL: LEGOBATMAN 0x00961b28
u16 g_961b28 = 65535;
// GLOBAL: LEGOBATMAN 0x00961b2c
u16 g_961b2c = 65535;
// GLOBAL: LEGOBATMAN 0x00961b30
i32 g_unk00961b30 = 1;
// GLOBAL: LEGOBATMAN 0x00ac74fc
u16 g_unk00ac74fc = 0;
// GLOBAL: LEGOBATMAN 0x00ac757c
i32 (*g_unk00ac757c)(char *, i32) = 0;

typedef struct TUBE_s {
  char name[0x10];  // 0x00
  u32 special[3];   // 0x10, nuhspecial_s
  nuvec_s position; // 0x1c
  f32 f28;          // 0x28
  f32 height;       // 0x2c
  f32 radius;       // 0x30
  f32 f34;          // 0x34
  f32 top;          // 0x38
  f32 radius_sq;    // 0x3c
  f32 f40;          // 0x40
  u8 active : 1;    // 0x44
  u8 visible : 1;   // 0x44 bit 1
  u8 b2 : 1;
  u8 reversed : 1; // 0x44 bit 3
  u8 b4 : 1;       // 0x44 bit 4
  u8 b5 : 1;       // 0x44 bit 5
  u8 pad45[0x48 - 0x45];
  u32 occupied_object_masks[2]; // 0x48
} TUBE;

typedef struct TUBEPROGRESS_s {
  u32 visible[1]; // 0x00
  u32 active[1];  // 0x04
} TUBEPROGRESS;

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

extern "C" i32 EdFileReadInt(void);
extern "C" char EdFileReadChar(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name);
int NuSpecialExistsFn(nuhspecial_s *sp);

i32 Tubes_Load(void *world, void *unused);
void Tubes_Update(void *world, void *unused, f32 dt);

struct BitsObj005e57f0 {
  u8 pad0[0x48];
  u32 bits[1];
};

struct Unk005e54c0A {
  char pad0[0x30];
  f32 f30;
  char pad34[4];
  f32 f38;
  char pad3c[0x90 - 0x3c];
  f32 f90;
  char pad94[0x9c - 0x94];
  f32 f9c;
  char pada0[0xe0 - 0xa0];
  f32 fe0;
};
struct Unk005e54c0B {
  char pad0[0x1c];
  f32 f1c;
  f32 f20;
  f32 f24;
  char pad28[0x30 - 0x28];
  f32 f30;
  char pad34[4];
  f32 f38;
  char pad3c[0x44 - 0x3c];
  u32 flags;
};

struct Unk5e5570P24 {
  char pad0[0x13c];
  u32 flags; // 0x13c
};
struct Unk5e5570P54 {
  char pad0[0x24];
  Unk5e5570P24 *p24; // 0x24
};
struct Unk5e5570Obj {
  char pad0[0x54];
  Unk5e5570P54 *p54; // 0x54
  char pad58[0x80 - 0x58];
  f32 x80;
  f32 y80;
  f32 z80;
  char pad8c[0x17c - 0x8c];
  f32 f17c;
  char pad180[0x188 - 0x180];
  f32 f188;
  char pad18c[0x1dc - 0x18c];
  f32 radius;
};

struct GameObject_s;
void Player_ClearContext(struct GameObject_s *obj, i32 mode);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

struct Unk5e5850Obj {
  char pad0[0x80];
  nuvec_s v80; // 0x80
  char pad8c[0x1fc - 0x8c];
  u8 b1fc; // 0x1fc
  char pad1fd[0x9bc - 0x1fd];
  TUBE *link; // 0x9bc
  i32 i9c0;   // 0x9c0
  i32 i9c4;   // 0x9c4
  char pad9c8[0x9db - 0x9c8];
  signed char slot; // 0x9db
  char pad9dc[0x131c - 0x9dc];
  u8 b131c; // 0x131c
  char pad131d[0x1418 - 0x131d];
  u32 flags1418; // 0x1418
};

struct HeadCharInfo {
  u32 pad0[2];
  u64 flags; // 0x08
};
// GLOBAL: LEGOBATMAN 0x0094176c
struct CHARCONTEXTINFO_s;
extern CHARCONTEXTINFO_s *CInfo;
// GLOBAL: LEGOBATMAN 0x00960474
extern i32 g_unk00960474;
// GLOBAL: LEGOBATMAN 0x0096058c
extern i32 g_unk0096058c;

struct Unk5e5a20Link {
  char pad0[0x44];
  u32 flags;
};
struct Unk5e5a20Obj {
  char pad0[0x9bc];
  Unk5e5a20Link *link;
  char pad9c0[0x9db - 0x9c0];
  signed char slot;
};

struct TubeCharModel {
  u8 pad0[4];
  u8 flags4;
};
struct TubeObj {
  u8 pad0[0x54];
  TubeCharModel *model; // 0x54
  u8 pad58[0x80 - 0x58];
  nuvec_s pos; // 0x80
  u8 pad8c[0x1fc - 0x8c];
  u32 flags1fc; // 0x1fc
  f32 move_x;   // 0x200
  u8 pad204[4];
  f32 move_z; // 0x208
  u8 pad20c[0x257 - 0x20c];
  u8 dead; // 0x257
  u8 pad258;
  u8 object_id; // 0x259
  u8 pad25a[0x8b4 - 0x25a];
  nuvec_s contact_normal; // 0x8b4
  u8 pad8c0[0x13c4 - 0x8c0];
  nuvec_s *context_target; // 0x13c4
  u8 pad13c8[0x15b0 - 0x13c8];
  i16 id; // 0x15b0
  u8 pad15b2[0x15c0 - 0x15b2];
  u8 contact_count; // 0x15c0
  u8 pad15c1[0x1648 - 0x15c1];
};
struct GAMECHARACTERDATA_s {
  u8 pad0[0x144];
  u32 flags144;
  u8 pad148[0x240 - 0x148];
};
extern GAMECHARACTERDATA_s *GCDataList;
extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;
i32 GameAudio_GetPlrSfxBits(void *object_ptr);
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);

// FUNCTION: LEGOBATMAN 0x005e4f80
i32 Tubes_Load(void *world_ptr, void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  i32 i = 0;
  if (world->tube_count == 0) {
    i32 version = EdFileReadInt();
    world->tube_count = EdFileReadInt();
    TUBE *tube = world->tubes;
    for (i = 0; i < world->tube_count; i++, tube++) {
      EdFileRead(tube->name, 0x10);
      EdFileReadNuVec(&tube->position);
      tube->height = EdFileReadFloat();
      tube->radius = EdFileReadFloat();
      if (version >= 2)
        tube->b2 = EdFileReadChar() != 0;
      else
        tube->b2 = 0;
      tube->f34 = 1.25f;
      if (version >= 3) {
        i32 len = EdFileReadChar();
        if (len != 0) {
          char name[0x100] = {0};
          EdFileRead(name, len);
          NuSpecialFind(world->current_gscn,
                        (nuhspecial_s *)world->tubes[i].special, name, 0);
          if (!NuSpecialExistsFn((nuhspecial_s *)world->tubes[i].special))
            memset(world->tubes[i].special, 0, sizeof(world->tubes[i].special));
        }
      }
      if (version >= 4)
        tube->b4 = EdFileReadChar() != 0;
      else
        tube->b4 = 0;
      if (version >= 5) {
        tube->b5 = EdFileReadChar() != 0;
        tube->f28 = EdFileReadFloat();
      } else {
        tube->b5 = 0;
        tube->f28 = 0.0f;
      }
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005e5140
void *Tubes_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  world->tubes = NULL;
  world->tube_count = 0;
  if (world->current_level->max_tubes > 0) {
    world->buffer_ptr.addr = (world->buffer_ptr.addr + 0xf) & ~0xf;
    world->tubes = (TUBE *)world->buffer_ptr.void_ptr;
    world->buffer_ptr.addr += world->current_level->max_tubes * sizeof(TUBE);
  }
  return world->tubes;
}

// FUNCTION: LEGOBATMAN 0x005e5190
void Tube_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo != NULL)
    ((TUBE *)gizmo->object)->active = active != 0;
}

// FUNCTION: LEGOBATMAN 0x005e51b0
i32 Tube_ActivateRev(GIZMO *gizmo, i32 value, i32 query) {
  if (gizmo == NULL || gizmo->object == NULL)
    return 0;
  TUBE *tube = (TUBE *)gizmo->object;
  if (query & 1)
    return value != tube->reversed;
  if (value) {
    tube->active = 0;
    tube->reversed = 1;
    return 1;
  }
  tube->reversed = 0;
  tube->active = 1;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005e5210
void Tube_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo != NULL)
    ((TUBE *)gizmo->object)->visible = visible != 0;
}

// FUNCTION: LEGOBATMAN 0x005e5230
static void Unk_005e5230(TUBE *tube) {
  tube->active = 1;
  tube->visible = 1;
  tube->top = tube->height + tube->position.y;
  tube->radius_sq = tube->radius * tube->radius;
}

// FUNCTION: LEGOBATMAN 0x005e5250
void Tubes_Reset(void *world_ptr, void *unused, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  TUBEPROGRESS *progress = (TUBEPROGRESS *)progress_ptr;
  if (world == NULL)
    return;
  TUBE *tube = world->tubes;
  if (tube == NULL)
    return;
  for (i32 i = 0; i < world->tube_count; i++, tube++) {
    Unk_005e5230(tube);
    if (progress != NULL && i < 32) {
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      tube->visible = (progress->visible[word] & bit) != 0;
      tube->active = (progress->active[word] & bit) != 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005e5300
void Tubes_Draw(void *world, void *unused, f32 dt) {}

// FUNCTION: LEGOBATMAN 0x005e5310
i32 Tubes_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL)
    return world->current_level->max_tubes;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005e5330
void Tubes_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr,
                     void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  for (i32 i = 0; i < world->tube_count; i++) {
    if (NuStrLen(world->tubes[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &world->tubes[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x005e53a0
char *Tube_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((TUBE *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x005e53b0
i32 Tube_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
  TUBE *tube = (TUBE *)gizmo->object;
  if (tube->visible && tube->active)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005e53d0
char *Tube_GetOutputName(GIZMO *gizmo, i32 output) { return Tube_OutputName; }

// FUNCTION: LEGOBATMAN 0x005e53e0
i32 Tube_GetNumOutputs(GIZMO *gizmo) { return 1; }

// FUNCTION: LEGOBATMAN 0x005e53f0
void *Tubes_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(TUBEPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x005e5410
void Tubes_ClearProgress(void *world, void *progress_ptr) {
  TUBEPROGRESS *progress = (TUBEPROGRESS *)progress_ptr;
  if (progress != NULL) {
    progress->visible[0] = 0xffffffff;
    progress->active[0] = 0xffffffff;
  }
}

// FUNCTION: LEGOBATMAN 0x005e5430
void Tubes_StoreProgress(void *world_ptr, void *unused, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  TUBEPROGRESS *progress = (TUBEPROGRESS *)progress_ptr;
  if (progress == NULL)
    return;
  Tubes_ClearProgress(NULL, progress);
  if (world != NULL && world->tubes != NULL) {
    TUBE *tube = world->tubes;
    for (i32 i = 0; i < world->tube_count; i++, tube++) {
      if (i >= 32)
        break;
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      if (!tube->visible)
        progress->visible[word] &= ~bit;
      if (!tube->active)
        progress->active[word] &= ~bit;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005e54b0
nuvec_s *Tube_GetPos(GIZMO *gizmo) {
  if (gizmo == NULL)
    return NULL;
  return &((TUBE *)gizmo->object)->position;
}

// FUNCTION: LEGOBATMAN 0x005e54c0
i32 FUN_005e54c0(Unk005e54c0A *a, Unk005e54c0B *b, f32 *out, i32 force) {
  if (a == 0 || b == 0 || (b->flags & 0x20))
    return 0;
  if (force == 0) {
    if (a->f9c < b->f20)
      return 0;
    if (a->f90 > b->f38)
      return 0;
  }
  f32 dx = a->f30 - b->f1c;
  f32 dz = a->f38 - b->f24;
  f32 d2 = dx * dx + dz * dz;
  f32 r = a->fe0 + b->f30;
  if (d2 > r * r)
    return 0;
  if (out != 0)
    *out = d2;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005e5570
i32 FUN_005e5570(Unk5e5570Obj *player, TUBE *tube, f32 *out, i32 force) {
  if (tube == 0 || player == 0) {
    return 0;
  }
  if (tube->b5 == 0) {
    if (player->p54->p24->flags & 0x2000) {
      return 0;
    }
    if (force == 0) {
      if (player->f188 < tube->position.y) {
        return 0;
      }
      if (player->f17c > tube->top) {
        return 0;
      }
    }
    f32 dx = player->x80 - tube->position.x;
    f32 dz = player->z80 - tube->position.z;
    f32 d2 = dx * dx + dz * dz;
    f32 r = player->radius + tube->radius;
    if (d2 > r * r) {
      return 0;
    }
    if (out != 0) {
      *out = d2;
    }
    return 1;
  }
  VuVec pos;
  VuVec p;
  VuVec delta;
  VuVec dir;
  pos.x = tube->position.x;
  pos.y = tube->position.y;
  pos.z = tube->position.z;
  p.x = player->x80;
  p.y = player->y80;
  p.z = player->z80;
  delta.x = p.x - pos.x;
  delta.y = p.y - pos.y;
  delta.z = p.z - pos.z;
  dir.x = NuSinApprox((i32)(tube->f28 * (f64)182.04445f));
  dir.y = 0.0f;
  dir.z = NuSinApprox(0x4000 - (i32)(tube->f28 * (f64)-182.04445f));
  dir.w = 1.0f;
  f32 dot = dir.Dot(delta);
  if (dot < 0.0f || tube->height < dot) {
    return 0;
  }
  f32 dist = (delta - dot * dir).Length();
  if (dist > tube->radius) {
    return 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005e5790
TUBE *FUN_005e5790(WORLDINFO_s *world, Unk5e5570Obj *object,
                   i32 ignore_height) {
  TUBE *tube = world->tubes;
  i32 index;

  if (tube != NULL) {
    for (index = 0; index < world->tube_count; ++index, ++tube) {
      if (tube->visible && tube->active && !tube->b2 &&
          FUN_005e5570(object, tube, NULL, ignore_height) != 0) {
        return tube;
      }
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x005e57f0
void BitsObj005e57f0Set(BitsObj005e57f0 *o, i32 idx) {
  o->bits[idx / 32] |= 1 << (idx & 0x1f);
}

// FUNCTION: LEGOBATMAN 0x005e5820
i32 BitsObj005e57f0Test(BitsObj005e57f0 *o, i32 idx) {
  return (o->bits[idx / 32] & (1 << (idx & 0x1f))) != 0;
}

// FUNCTION: LEGOBATMAN 0x005e5850
void FUN_005e5850(GameObject_s *obj_, WORLDINFO_s *world) {
  Unk5e5850Obj *obj = (Unk5e5850Obj *)obj_;
  i32 i;
  if (obj == 0 || (obj->flags1418 & 0x8000000) != 0) {
    return;
  }
  if (g_unk00960478 != -1 && obj->slot == g_unk00960478 && obj->link != 0) {
    if (FUN_005e5570((Unk5e5570Obj *)obj, obj->link, 0, 0) == 0) {
      obj->link = 0;
    }
    return;
  }
  if (g_unk00960474 == -1) {
    return;
  }
  if (obj->slot == g_unk00960474) {
    if (FUN_005e5570((Unk5e5570Obj *)obj, obj->link, 0, 0) == 0) {
      obj->slot = -1;
    }
    return;
  }
  if ((((HeadCharInfo *)CInfo)[obj->slot].flags & 0x400000) != 0) {
    return;
  }
  TUBE *t = world->tubes;
  if (t != 0) {
    for (i = 0; i < world->tube_count; i++, t++) {
      if (t->visible && t->active && !t->b2 &&
          (FUN_005e5570((Unk5e5570Obj *)obj, t, 0, 0) != 0 ||
           (obj->i9c0 == 5 && obj->i9c4 != 0))) {
        g_unk00ac74fc = 0;
        if (!t->b5 && g_unk00960478 != -1 && obj->slot == g_unk00960478) {
          obj->link = t;
          g_unk00ac74fc = 1;
          return;
        }
        Player_ClearContext((struct GameObject_s *)obj, 0);
        obj->link = t;
        if (g_unk00ac74fc != 0 || (!t->b4 && obj->slot != g_unk0096058c)) {
          obj->slot = (u8)g_unk00960474;
          obj->b131c = 0;
        }
        if ((obj->b1fc & 0x80) != 0 && t->f40 == 0.0f) {
          t->f40 = 4.0f;
          GameAudio_PlaySfx(6, &obj->v80, 0, 0);
        }
        return;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005e5a20
int FUN_005e5a20(Unk5e5a20Obj *o) {
  if (g_unk00960474 != -1 && o->slot == g_unk00960474 && o->link != 0 &&
      (o->link->flags & 0x10) == 0) {
    return 1;
  }
  if (g_unk00960478 != -1 && o->slot == g_unk00960478 && o->link != 0) {
    return 1;
  }
  return 0;
}

// from saga-pc legoapi/tubes.cpp (Tubes_Update)
// FUNCTION: LEGOBATMAN 0x005e5a80
void Tubes_Update(void *world_ptr, void *unused, f32 dt) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  TUBE *tube;
  i32 i;
  i32 j;
  if (world == NULL || world->tubes == NULL) {
    return;
  }
  tube = world->tubes;
  for (i = 0; i < world->tube_count; ++i, ++tube) {
    if (NuSpecialExistsFn((nuhspecial_s *)tube->special)) {
      tube->position = *NuSpecialGetDrawPos((nuhspecial_s *)tube->special);
    }
    if (tube->f40 > 0.0f) {
      tube->f40 -= dt;
    }
    if (tube->f40 < 0.0f) {
      tube->f40 = 0.0f;
    }
    if (tube->b2 && tube->active && tube->visible) {
      TubeObj *object;
      GameAudio_PlaySfx(0x41, &tube->position, 0, 0);
      object = (TubeObj *)Obj;
      for (j = 0; j < HIGHGAMEOBJECT; ++j, ++object) {
        f32 distance;
        f32 tx;
        f32 tz;
        f32 inverse;
        u16 angle;
        if ((object->flags1fc & 1) == 0 || (object->flags1fc & 0x1000) == 0 ||
            object->dead != 0 || !(object->model->flags4 & 0x10) ||
            (GCDataList[object->id].flags144 & 0x100000)) {
          continue;
        }
        if (FUN_005e5570((Unk5e5570Obj *)object, tube, &distance, 0) == 0) {
          continue;
        }
        nuvec_s *object_pos = &object->pos;
        tx = tube->position.x - object_pos->x;
        tz = tube->position.z - object_pos->z;
        angle = (u16)NuAtan2D(tx, tz);
        object->move_x = NuSinApprox(angle);
        object->move_z = NuCosApprox(angle);
        object->context_target = &tube->position;
        if (BitsObj005e57f0Test((BitsObj005e57f0 *)tube, object->object_id) !=
                0 ||
            object->contact_count == 0 || !(distance < 0.1224999949336052)) {
          continue;
        }
        f32 ny = NuFabs(object->contact_normal.y);
        if (ny < NuSinApprox(0x78e3)) {
          inverse = 1.0f / NuFsqrt(distance);
          tx *= inverse;
          tz *= inverse;
          if (tx * object->contact_normal.x + tz * object->contact_normal.z <
              -NuSinApprox(0x471c)) {
            GameAudio_PlaySfx(0x41, object_pos, GameAudio_GetPlrSfxBits(object),
                              0);
            BitsObj005e57f0Set((BitsObj005e57f0 *)tube, object->object_id);
          }
        }
      }
    }
    memset(tube->occupied_object_masks, 0, sizeof(tube->occupied_object_masks));
  }
}

// FUNCTION: LEGOBATMAN 0x005e5d70
ADDGIZMOTYPE *Tubes_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00961890
  static char *name = "Tube";
  // GLOBAL: LEGOBATMAN 0x00ac7500
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(TUBEPROGRESS);
  addtype.fns.get_max_gizmos_fn = Tubes_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = Tubes_AddGizmos;
  addtype.fns.early_update_fn = NULL;
  addtype.fns.late_update_fn = Tubes_Update;
  addtype.fns.draw_fn = Tubes_Draw;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = Tube_GetGizmoName;
  addtype.fns.get_output_fn = Tube_GetOutput;
  addtype.fns.get_output_name_fn = Tube_GetOutputName;
  addtype.fns.get_num_outputs_fn = Tube_GetNumOutputs;
  addtype.fns.activate_fn = Tube_Activate;
  addtype.fns.activate_rev_fn = Tube_ActivateRev;
  addtype.fns.set_visibility_fn = Tube_SetVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = Tube_GetPos;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = Tubes_AllocateProgressData;
  addtype.fns.clear_progress_fn = Tubes_ClearProgress;
  addtype.fns.store_progress_fn = Tubes_StoreProgress;
  addtype.fns.reset_fn = Tubes_Reset;
  addtype.fns.reserve_buffer_space_fn = Tubes_ReserveBufferSpace;
  addtype.fns.load_fn = Tubes_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  return &addtype;
}
