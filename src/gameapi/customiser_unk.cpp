// gameapi/, file unknown: Customiser (Mac Customiser::*; saga
// legoapi/characters/core/customiser.cpp).

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_type_unk.h"
#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec4.h"
#include "anim_unk.h"
#include "apichar_unk.h"
#include "charactermodel_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gamecharacterdata_unk.h"
#include "gameobject_unk.h"
#include "timer_unk.h"
#include <stdio.h>
#include <string.h>
struct RTL_DATA;

struct CustomSet00963510 {
  const char *name;
  i32 f4;
  const char *scene_path;
};
struct CustSlot611070 {
  i32 ptr0;
  char pad4[0xc];
  i16 v10;
  char pad12[2];
  i32 p14;
  char pad18[4];
  i32 idx1c;
  struct CustSlotHolder611070 *h20;
};
struct CustSlotMtlList611070 {
  char pad0[0xc];
  void **arr;
};
struct CustSlotHolder611070 {
  char pad0[4];
  CustSlotMtlList611070 *list;
};

i32 g_unk00963504 = -1;
i32 g_unk00963508 = -1;
i32 g_unk0096350c = -1;
CustomSet00963510 g_unk00963510[11] = {
    {"hat", 0x0001ff01, "chars\\weirdo\\all\\hat_all.gsc"},
    {"hair", 0x0001ff01, "chars\\weirdo\\all\\hair_all.gsc"},
    {"head", 0x0000ff01, "chars\\weirdo\\all\\head_all.gsc"},
    {0, 0x0000ff00},
    {0, 0x0000ff00},
    {"arm", 0x00010200},
    {"hand", 0x00000400},
    {"cape", 0x00020700},
    {"body", 0x00030100},
    {"under_pants", 0x00010600},
    {"leg", 0x00020500}};
i32 g_unk00963594 = 1;
f32 g_unk009635a0[4] = {1.0f, 0.0f, 0.0f, 1.0f};
f32 g_unk009635b0[4] = {0.0f, 1.0f, 0.0f, 1.0f};
f32 g_unk009635c0[4] = {0.0f, 0.0f, 1.0f, 1.0f};
i32 g_unk00963640 = -5000;
i32 g_unk00963644 = -9000;
i32 g_arr00aca960[2][5] = {0};
CustSlot611070 g_unkaca988[2][11] = {0};
i32 g_arr00acaca0[2][5] = {0};
i32 g_arr00acacc8[2][5] = {0};
i32 g_unk00acacf0 = 0;
i32 g_unk00acacf4 = 0;
f32 g_unk00acad00[12] = {0};
f32 g_unk00acafa0 = 0.0f;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);
static void NuVec4Copy(f32 *dst, f32 *src);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
static void NuVec4NormInline(f32 *out, f32 *v);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuVecMagInline(f32 *v);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static void NuMtxCopyInline(f32 *dst, f32 *src);
static void NuMtxSetTransInline(f32 *m, f32 *v);

struct nuvec_s;

void PlaySfx(char *name, nuvec_s *position);
extern "C" void Hub_ClearStats(void);
void Text_FillInExtendedSaveInfo();
extern i32 TriggerAutoSave(void);
struct menu_s;
extern menu_s *NewMenuBatte(i32 a, i32 b, i32 c);

struct TIMER_s;
void MenuRememberCursor(menu_s *menu);
void MenuReset(void);
void ResetTimer(TIMER_s *timer, float time);

extern GAMEMENU_s GameMenu[10];
extern i32 g_unk0099e384;
extern TIMER_s JoinInTimer; // customiser timer
extern u8 LevLock[16];
extern f32 LevTime[16];

extern u8 *g_unk009c59d0; // the current character settings (0x78 bytes)
struct Cust006130b0Obj;
extern "C" Cust006130b0Obj g_obj00acad30; // the settings as last saved
struct Unk00acad34;
struct CustomiserChars;
// The object's `chars` (0xacad34). Code that reads it needs a declaration of
// its own: read through either view below, or through the object's type,
// FUN_006118e0, FUN_00612960 and FUN_006130b0 compile differently. The C
// linkage keeps it the same symbol.
namespace CustomiserMenu {
struct Head {
  u8 *saved;
  CustomiserChars *chars;
};
extern "C" Head g_obj00acad30;
} // namespace CustomiserMenu
// g_obj00acad30 as this file reads it. The type of the object itself stays
// incomplete here: with its size known, FUN_006130b0 compiles differently.
struct CustomiserRecord00acaec0 { // size 0x60
  i32 unknown_00[9];
  i32 active;      // 0x24
  f32 f28;         // 0x28
  f32 f2c;         // 0x2c
  f32 position[3]; // 0x30
  i32 unknown_3c[5];
  i32 angle; // 0x50
  i32 unknown_54[3];
};
struct CustomiserSettingsView {
  u8 *saved;          // 0x00
  Unk00acad34 *chars; // 0x04
  i32 unknown_08[8];  // 0x08
  f32 f28;            // 0x28
  i32 f2c[2];         // 0x2c
  i32 f34;            // 0x34
  f32 f38[2];         // 0x38
  i32 f40[2];         // 0x40
  i32 f48;            // 0x48
  u8 pad4c[0x7c - 0x4c];
  i32 f7c; // 0x7c
  u8 pad80[0xc8 - 0x80];
  i32 fc8[2];                          // 0xc8
  f32 mtx[32];                         // 0xd0, two matrices
  f32 f150[2][4];                      // 0x150
  i32 rot[6];                          // 0x170, two sets of angles
  f32 f188[2];                         // 0x188
  CustomiserRecord00acaec0 records[2]; // 0x190
  void *material;                      // 0x250
  u32 buffer_start;                    // 0x254
  u32 buffer;                          // 0x258
  u32 buffer_end;                      // 0x25c
  u32 load_state;                      // 0x260
  u8 pad264[0x270 - 0x264];
  f32 f270; // 0x270
  i32 f274; // 0x274
};

extern i32 GAMEDEMO;

struct WORLDINFO_s;
class Customiser {
public:
  static void Configure(char *filename, variptr_u *buffer,
                        variptr_u *buffer_end, i32 first_character,
                        i32 second_character, i32 menu_id, i32 special_index,
                        i32 camera_index, i32 (*weapon_from_name)(char *));
  static i32 HasChangedSinceSave();
  static void MenuEnd();
  static void MenuSaveAndExit();
  static void LoadAll(WORLDINFO_s *world);
  static void Draw3D();
};

static void CustomiserEulerToMtxUnk(f32 *m, i32 *angles) {
  f32 c0 = NuCosApprox(angles[0]);
  f32 s0 = NuSinApprox(angles[0]);
  f32 c1 = NuCosApprox(angles[1]);
  f32 s1 = NuSinApprox(angles[1]);
  f32 c2 = NuCosApprox(angles[2]);
  f32 s2 = NuSinApprox(angles[2]);
  m[0] = c1 * c2;
  m[1] = c1 * s2;
  m[2] = -s1;
  volatile f32 t7 = m[7];
  f64 s0s1 = s0 * s1;
  m[4] = s0s1 * c2 - c0 * s2;
  m[5] = c0 * c2 + s2 * s0s1;
  m[6] = s0 * c1;
  m[7] = t7;
  volatile f32 t11 = m[11];
  m[8] = c2 * (s1 * c0) + s2 * s0;
  m[9] = s2 * (s1 * c0) - s0 * c2;
  m[10] = c1 * c0;
  m[11] = t11;
}

static void CustomiserMtxMulUnk(f32 *dst, f32 *a, f32 *b) {
  __declspec(align(16)) f32 t[16];
  t[0] = (a[0] * b[0]) + a[1] * b[4] + a[2] * b[8] + a[3] * b[12];
  t[1] = a[1] * b[5] + a[0] * b[1] + a[2] * b[9] + a[3] * b[13];
  t[2] = a[1] * b[6] + a[0] * b[2] + a[2] * b[10] + a[3] * b[14];
  t[3] = 0.0f;
  t[4] = a[5] * b[4] + b[0] * a[4] + a[6] * b[8] + b[12] * a[7];
  t[5] = a[5] * b[5] + a[4] * b[1] + a[6] * b[9] + b[13] * a[7];
  t[6] = a[5] * b[6] + a[4] * b[2] + a[6] * b[10] + b[14] * a[7];
  t[7] = 0.0f;
  t[8] = a[9] * b[4] + b[0] * a[8] + a[10] * b[8] + a[11] * b[12];
  t[9] = a[9] * b[5] + a[8] * b[1] + a[10] * b[9] + a[11] * b[13];
  t[10] = a[9] * b[6] + a[8] * b[2] + a[10] * b[10] + a[11] * b[14];
  t[11] = 0.0f;
  t[12] = a[13] * b[4] + b[0] * a[12] + a[14] * b[8] + a[15] * b[12];
  t[13] = a[13] * b[5] + a[12] * b[1] + a[14] * b[9] + a[15] * b[13];
  t[14] = a[13] * b[6] + a[12] * b[2] + a[14] * b[10] + a[15] * b[14];
  t[15] = 1.0f;
  NuMtxCopyInline(dst, t);
}

struct PC_GEOMETRY_BASIS_VECTOR {
  f32 x, y, z, w;
  PC_GEOMETRY_BASIS_VECTOR(const NUVEC4 &vector);
};

struct Unk_0060fdd0_s {
  u8 unk_00[0x30];
  i32 value; // 0x30
};

static __declspec(noinline) i32 *Unk_0060fdd0(Unk_0060fdd0_s *p) {
  return &p->value;
}

// Like the header's VuVec (16 bytes, 16-aligned).
struct __declspec(align(16)) CustomiserVec {
  f32 x, y, z, w;
  CustomiserVec() {}
  CustomiserVec(f32 ax, f32 ay, f32 az) {
    x = ax;
    y = ay;
    z = az;
  }
  CustomiserVec(f32 ax, f32 ay, f32 az, f32 aw) {
    x = ax;
    y = ay;
    z = az;
    w = aw;
  }
  CustomiserVec(const f32 *p) {
    x = p[0];
    y = p[1];
    z = p[2];
    w = 1.0f;
  }
  CustomiserVec &operator=(const CustomiserVec &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    w = v.w;
    return *this;
  }
  CustomiserVec operator+(const CustomiserVec &o) const {
    return CustomiserVec(x + o.x, y + o.y, z + o.z);
  }
  CustomiserVec operator-(const CustomiserVec &o) const {
    return CustomiserVec(x - o.x, y - o.y, z - o.z);
  }
  CustomiserVec operator*(f32 s) const {
    return CustomiserVec(x * s, y * s, z * s);
  }
  CustomiserVec &operator+=(const CustomiserVec &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
};

PC_GEOMETRY_BASIS_VECTOR::PC_GEOMETRY_BASIS_VECTOR(const NUVEC4 &vector) {
  if (0) {
    // Something in this object calls these and the call is optimised out: the
    // original has a copy of each. Which function it is isn't known.
    Unk_0060fdd0(0);
  }
  NuVec4Set(&x, vector.x, vector.y, vector.z, vector.w);
}

struct Unk_0060fe40_s {
  u8 unk_00[0x30];
  i32 value; // 0x30
  i32 *Get();
};

i32 *Unk_0060fe40_s::Get() { return &value; }

struct Unk_0060fe50_s {
  u8 unk_00[0x48];
  i32 value; // 0x48
  i32 Get();
};

i32 Unk_0060fe50_s::Get() { return value; }

struct Unk_0060fe60_s {
  u8 unk_00[0x48];
  i32 value; // 0x48
  void Set(i32 v);
};

void Unk_0060fe60_s::Set(i32 v) { value = v; }

struct Unk_0060fe70_s {
  u8 unk_00[0x7c];
  i32 value; // 0x7c
  i32 Get();
};

i32 Unk_0060fe70_s::Get() { return value; }

struct GameObject_s;
extern GameObject_s *Player[8];

i32 Customiser_BothPlayersActive(void) {
  return (((GameObject_s **)Player)[0] != NULL &&
          ((GameObject_s **)Player)[0]->player_active) &&
         (((GameObject_s **)Player)[1] != NULL &&
          ((GameObject_s **)Player)[1]->player_active);
}

i32 Unk_0060fec0(void) { return g_unk00963504; }

void Unk_0060fed0(i32 flags) { g_unk00acacf4 |= flags; }

void Unk_0060fee0(i32 flags) { g_unk00acacf4 &= ~flags; }

i32 Customiser_GetUnk00acacf4(void) { return g_unk00acacf4; }

void Unk_0060ff00(i32 v) { g_unk00963594 = v; }

i32 Unk_0060ff10(void) { return g_unk00963594; }

void Unk_0060ff20(i32 i, i32 v) {
  ((CustomiserSettingsView *)&g_obj00acad30)->f2c[i] = 0;
  ((CustomiserSettingsView *)&g_obj00acad30)->unknown_08[i] = v;
}

void Unk0060ff40(u32 *buf, u32 buf_end) {
  ((CustomiserSettingsView *)&g_obj00acad30)->load_state = 0;
  ((CustomiserSettingsView *)&g_obj00acad30)->buffer_end = 0;
  ((CustomiserSettingsView *)&g_obj00acad30)->buffer = 0;
  ((CustomiserSettingsView *)&g_obj00acad30)->buffer_start = 0;
  u32 cur = *buf;
  if (cur + 0x200000 <= buf_end) {
    ((CustomiserSettingsView *)&g_obj00acad30)->buffer = cur;
    ((CustomiserSettingsView *)&g_obj00acad30)->buffer_start = cur;
    *buf += 0x200000;
    ((CustomiserSettingsView *)&g_obj00acad30)->buffer_end = *buf;
  }
}

u8 *Unk_0060ff90(i32 idx, i32 saved) {
  if (saved)
    return (u8 *)((i32(*)[15])(*(u8 **)&g_obj00acad30) + idx);
  return (u8 *)((i32(*)[15])g_unk009c59d0 + idx);
}

static __forceinline i32 Unk_BytesDiffer0060ffc0(const void *a, const void *b,
                                                 u32 size) {
  return memcmp(a, b, size) != 0;
}

i32 Customiser::HasChangedSinceSave() {
  u8 *saved = (*(u8 **)&g_obj00acad30);
  u8 *cur = g_unk009c59d0;
  i32 changed = 0;
  if (Unk_BytesDiffer0060ffc0(cur, saved, 0x78) != 0 ||
      Unk_BytesDiffer0060ffc0(cur + 0x18, saved + 0x18, 0x20) != 0) {
    changed = 1;
  }
  if (changed == 0 && (cur[0x38] != saved[0x38] || cur[0x74] != saved[0x74])) {
    changed = 1;
  }
  return changed;
}

struct Cls00673370 {
  void Fn();
};
struct Unk672490View {
  void Fn(i32 a, i32 b);
};
struct Cust006130b0Obj;

void FUN_00610110() {
  ((Cls00673370 *)&g_obj00acad30)->Fn();
  ((Unk672490View *)&g_obj00acad30)->Fn(0, 0xb);
  ((Unk672490View *)&g_obj00acad30)->Fn(1, 0xb);
  ((CustomiserSettingsView *)&g_obj00acad30)->f48 = 1;
}

void Unk_00610150(void) {}

void Customiser::MenuEnd() {
  LevLock[4] = 1;
  LevTime[4] = 0.6f;
  MenuRememberCursor((menu_s *)&GameMenu[g_unk0099e384]);
  MenuReset();
  ResetTimer(&JoinInTimer, 0.0f);
  ((CustomiserSettingsView *)&g_obj00acad30)->f48 = 0;
}

extern "C" struct numtx_s vumtx_identity;

struct Mtx006101b0 {
  f32 m[16];
  void Unk_006101b0();
};

void Mtx006101b0::Unk_006101b0() { NuMtxCopyInline(m, (&vumtx_identity.m00)); }

struct CustomiserChars {
  char pad0[0x84];
  i16 id_a;
  i16 id_b;
};

struct CHARACTERMODEL_s *APICharacterLoaded(i32 character_id);

extern i32 g_unk009c5874;

struct Chars00610300 {
  char pad0[0x84];
  i16 ids[2];
};
// The globals from 0xacad30 on are one object: a store to a slot's state makes
// the compiler read `chars` again.
struct CustomiserSlots {
  u8 *saved;
  Chars00610300 *chars;
  i32 state[2];
};

struct Customiser006101c0 {
  i32 f0;
  char pad4[0x24];
  f32 f28;
  i32 f2c;
  i32 f30;
  char pad34[0xc];
  i32 f40;
  i32 f44;
  i32 f48;
  char pad4c[0x30];
  i32 f7c;
  char pad80[0x40];
  i32 fc0;
  i32 fc4;
  i32 fc8;
  i32 fcc;
  char padd0[0x190];
  i32 f260;
  Customiser006101c0 *Init();
};

Customiser006101c0 *Customiser006101c0::Init() {
  Customiser006101c0 *p = this;
  i32 z = 0;
  p->f0 = z;
  p->f260 = z;
  p->fcc = z;
  p->fc8 = z;
  p->fc4 = z;
  p->fc0 = z;
  p->f48 = z;
  ((Unk672490View *)p)->Fn(z, 0xf);
  ((Unk672490View *)p)->Fn(1, 0xf);
  p->f7c = z;
  p->f28 = 0.0f;
  p->f44 = z;
  p->f40 = z;
  p->f30 = z;
  p->f2c = z;
  return p;
}

f32 *Unk_00610220(i32 i) {
  return ((f32(*)[16]) &
          ((CustomiserSettingsView *)&g_obj00acad30)->mtx[12])[i];
}

i32 Unk_00610230(i32 i) {
  return ((CustomiserSettingsView *)&g_obj00acad30)->rot[i * 3];
}

i32 Unk_00610240(i32 i) {
  return ((CustomiserSettingsView *)&g_obj00acad30)->rot[i * 3 + 2];
}

f32 *Unk_00610250(i32 i) {
  return &((CustomiserSettingsView *)&g_obj00acad30)->mtx[i * 16];
}

struct Unk610260Item {
  char *name;
  char pad[0x18];
  char unk1c[0x10];
};
struct Unk610260Chars {
  char pad[0x38];
  Unk610260Item *items;
};
i16 PlayerItemType_FindIXFromName(char *name);
PLAYERITEMTYPE_s *PlayerItemType_FindFromIx(i32 ix);

void *Unk_FindItemType_00610260(i32 i) {
  Unk610260Item *it = &((Unk610260Chars *)CustomiserMenu::g_obj00acad30.chars)
                           ->items[((u16 *)g_unk009c59d0)[i * 30 + 3]];
  if (it == NULL) {
    return NULL;
  }
  i32 t = (u16)PlayerItemType_FindIXFromName(it->name);
  return PlayerItemType_FindFromIx((i16)t);
}

void *Unk_006102a0(i32 i) {
  Unk610260Item *it = &((Unk610260Chars *)CustomiserMenu::g_obj00acad30.chars)
                           ->items[((u16 *)g_unk009c59d0)[i * 30 + 3]];
  if (it != NULL) {
    return it->unk1c;
  }
  return NULL;
}

char *Unk_006102d0(i32 i) {
  Unk610260Item *it = &((Unk610260Chars *)CustomiserMenu::g_obj00acad30.chars)
                           ->items[((u16 *)g_unk009c59d0)[i * 30 + 3]];
  if (it != NULL) {
    return it->name;
  }
  return NULL;
}

i32 Customiser_GetSlotState_00610300(i32 i) {
  if (((CustomiserSlots *)&g_obj00acad30)->state[i] == 2) {
    GameObject_s *p = ((GameObject_s **)Player)[0];
    Chars00610300 *c = ((CustomiserSlots *)&g_obj00acad30)->chars;
    if (p == NULL || p->character_id != c->ids[i]) {
      if (((GameObject_s **)Player)[1] == NULL ||
          ((GameObject_s **)Player)[1]->character_id != c->ids[i]) {
        ((CustomiserSlots *)&g_obj00acad30)->state[i] = 0;
      }
    }
  }
  return ((CustomiserSlots *)&g_obj00acad30)->state[i];
}

struct Item00610c80 {
  i32 id;
  u32 flags;
  char pad[0x28 - 8];
};

struct CustomPiece00610360 {
  char *name;
  i16 character_id;
  i16 icon_character_id;
  i16 weapon_model;
  i16 part_slots[3];
  i8 bonus_group;
  i8 variant;
  u16 flags;
  u32 name_flags_a;
  u32 name_flags_b;
  char pad1c[0x28 - 0x1c];
  i32 all_minikits;
};
struct Customiser00610360 {
  CustomSet00963510 *categories[11];
  CustomPiece00610360 *piece_sets[11];
  i32 piece_counts[11];
  i16 character_ids[2];
  char pad88[0x170 - 0x88];
  i8 locator_indices[12];
  i8 layer_indices[12];
  char pad188[0xda4 - 0x188];
  i16 default_pieces[2][12];
  f32 x_offsets[11];
  f32 y_offsets[11];
  f32 z_offsets[11];
};
struct NuVecAng_s;
struct CustomPieceAnim;
struct Out00672220;
struct CustomiserInternal {
  i32 FindSetFromName(char *name);
  void Vec_SetRandomZ(NuVecAng_s *v);
  void UpdateCustomPieceAnim(CustomPieceAnim *anim, u16 minimum, u16 maximum);
  void Obj_ApplyNameFlags(Out00672220 *out, nufpar_s *obj);
};
struct Cls00673610 {
  void MenuDrawNames();
};
i32 CharIDFromName(char *name);
i32 CharVariant_Find(char *name);
void NuFParDestroy(NUFPAR *parser);
NUFPAR *NuFParCreate(char *filename);
int NuFParGetLine(NUFPAR *parser);
int NuFParGetWord(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);
f32 NuFParGetFloat(NUFPAR *parser);
int NuStrCpy(char *dst, const char *src);
int NuStrLen(const char *s);
int NuAToI(const char *s);

void Customiser::Configure(char *filename, variptr_u *buffer,
                           variptr_u *buffer_end, i32 first_character,
                           i32 second_character, i32 menu_id, i32 special_index,
                           i32 camera_index, i32 (*weapon_from_name)(char *)) {
  NUFPAR *parser;
  i32 category;
  i32 index;
  i32 locators[11];
  i32 layers[11];
  f32 x_offsets[11];
  f32 y_offsets[11];
  f32 z_offsets[11];
  u8 categories[440];
  CustomPiece00610360 pieces[440];
  char *names;
  i32 count;

  g_unk00963504 = menu_id;
  g_unk00963508 = special_index;
  g_unk0096350c = camera_index;
  if (first_character == -1 && second_character == -1) {
    return;
  }
  if (CustomiserMenu::g_obj00acad30.chars != NULL) {
    return;
  }
  (*(u8 **)&g_obj00acad30) = NULL;
  parser = NuFParCreate(filename);
  if (parser == NULL) {
    return;
  }

  for (category = 0; category < 11; category++) {
    z_offsets[category] = y_offsets[category] = x_offsets[category] = 0.0f;
  }
  for (category = 0; category < 11; category++) {
    layers[category] = locators[category] = -1;
  }
  memset(pieces, 0, sizeof(pieces));
  count = 0;
  names = buffer->char_ptr;
  while (count < 440) {
    if (NuFParGetLine(parser) == 0) {
      break;
    }
    if (NuFParGetWord(parser) == 0) {
      break;
    }
    category = ((CustomiserInternal *)&g_obj00acad30)
                   ->FindSetFromName(parser->word_buf);
    if (category != -1 && NuFParGetWord(parser) != 0) {
      CustomPiece00610360 *piece = &pieces[count];
      categories[count] = category;
      piece->name = names;
      piece->weapon_model = -1;
      piece->character_id = -1;
      piece->icon_character_id = -1;
      piece->part_slots[0] = -1;
      piece->part_slots[1] = -1;
      piece->part_slots[2] = -1;
      piece->bonus_group = -1;
      piece->variant = -1;
      piece->flags = 0;
      piece->name_flags_a = 0;
      piece->name_flags_b = 0;
      piece->all_minikits = 0;
      NuStrCpy(names, parser->word_buf);
      names += NuStrLen(parser->word_buf) + 1;
      NuStrLen(parser->word_buf);
      if (g_unk00963510[category].name == NULL && weapon_from_name != NULL) {
        piece->weapon_model = weapon_from_name(piece->name);
      }
      while (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "from") == 0) {
          if (NuFParGetWord(parser) != 0) {
            piece->character_id = CharIDFromName(parser->word_buf);
          }
        } else if (NuStrICmp(parser->word_buf, "icon_from") == 0) {
          if (NuFParGetWord(parser) != 0) {
            piece->icon_character_id = CharIDFromName(parser->word_buf);
          }
        } else if (NuStrICmp(parser->word_buf, "from_variant") == 0) {
          if (NuFParGetWord(parser) != 0) {
            piece->variant = CharVariant_Find(parser->word_buf);
          }
        } else if (NuStrICmp(parser->word_buf, "no_hat") == 0) {
          piece->flags |= 1;
        } else if (NuStrICmp(parser->word_buf, "hat_off") == 0) {
          piece->flags |= 0x20;
        } else if (NuStrICmp(parser->word_buf, "part_off") == 0) {
          piece->flags |= 0x40;
        } else if (NuStrICmp(parser->word_buf, "helmet") == 0) {
          piece->flags |= 2;
        } else if (NuStrICmp(parser->word_buf, "big_head") == 0) {
          piece->flags |= 4;
        } else if (NuStrICmp(parser->word_buf, "big_hat") == 0) {
          piece->flags |= 8;
        } else if (NuStrICmp(parser->word_buf, "not_demo") == 0) {
          piece->flags |= 0x10;
        } else if (NuStrICmp(parser->word_buf, "100_percent") == 0) {
          if (NuFParGetWord(parser) != 0) {
            i32 side = NuAToI(parser->word_buf);
            if (side == 1) {
              piece->flags |= 0x80;
            } else if (side == 2) {
              piece->flags |= 0x100;
            }
          }
        } else if (NuStrICmp(parser->word_buf, "default") == 0) {
          if (NuFParGetWord(parser) != 0) {
            i32 side = NuAToI(parser->word_buf);
            if (side == 1) {
              piece->flags |= 0x200;
            } else if (side == 2) {
              piece->flags |= 0x400;
            }
          }
        } else if (NuStrICmp(parser->word_buf, "allminikits_hero") == 0) {
          piece->all_minikits = 1;
        } else if (NuStrICmp(parser->word_buf, "allminikits_villain") == 0) {
          piece->all_minikits = 2;
        } else {
          ((CustomiserInternal *)&g_obj00acad30)
              ->Obj_ApplyNameFlags((Out00672220 *)piece, parser);
        }
      }
      count++;
    } else if (NuStrICmp(parser->word_buf, "locator") == 0) {
      if (NuFParGetWord(parser) != 0) {
        category = ((CustomiserInternal *)&g_obj00acad30)
                       ->FindSetFromName(parser->word_buf);
        if (category != -1) {
          locators[category] = NuFParGetInt(parser);
          if (locators[category] < 0 || locators[category] >= 20) {
            locators[category] = -1;
          }
          while (NuFParGetWord(parser) != 0) {
            if (NuStrICmp(parser->word_buf, "xoffset") == 0) {
              x_offsets[category] = NuFParGetFloat(parser);
            } else if (NuStrICmp(parser->word_buf, "yoffset") == 0) {
              y_offsets[category] = NuFParGetFloat(parser);
            } else if (NuStrICmp(parser->word_buf, "zoffset") == 0) {
              z_offsets[category] = NuFParGetFloat(parser);
            }
          }
        }
      }
    } else if (NuStrICmp(parser->word_buf, "layer") == 0) {
      if (NuFParGetWord(parser) != 0) {
        category = ((CustomiserInternal *)&g_obj00acad30)
                       ->FindSetFromName(parser->word_buf);
        if (category != -1) {
          layers[category] = NuFParGetInt(parser);
          if (layers[category] < 0 || layers[category] >= 32) {
            layers[category] = -1;
          }
        }
      }
    }
  }
  NuFParDestroy(parser);
  if (count != 0) {
    Customiser00610360 *customiser;
    buffer->addr = ((u32)names + 3) & ~3u;
    customiser = (Customiser00610360 *)buffer->void_ptr;
    CustomiserMenu::g_obj00acad30.chars = (CustomiserChars *)customiser;
    memset(customiser, 0, sizeof(*customiser));
    buffer->addr = (buffer->addr + sizeof(*customiser) + 3) & ~3u;
    customiser->character_ids[0] = first_character;
    customiser->character_ids[1] = second_character;
    for (category = 0; category < 11; category++) {
      CustomPiece00610360 *output;
      customiser->categories[category] = &g_unk00963510[category];
      customiser->piece_sets[category] =
          (CustomPiece00610360 *)buffer->void_ptr;
      customiser->piece_counts[category] = 0;
      customiser->locator_indices[category] = locators[category];
      customiser->layer_indices[category] = layers[category];
      customiser->x_offsets[category] = x_offsets[category];
      customiser->y_offsets[category] = y_offsets[category];
      customiser->z_offsets[category] = z_offsets[category];
      output = customiser->piece_sets[category];
      for (index = 0; index < count; index++) {
        if (categories[index] == category) {
          NuMemCpy(output, &pieces[index], sizeof(*output));
          customiser->piece_counts[category]++;
          output++;
        }
      }
      if (customiser->piece_counts[category] > 0) {
        buffer->addr = ((u32)output + 3) & ~3u;
      }
    }
    for (category = 0; category < 11; category++) {
      i32 second_found = 0;
      i32 first_found = 0;
      for (index = 0; index < customiser->piece_counts[category]; index++) {
        if (first_found && second_found) {
          break;
        }
        if (customiser->piece_sets[category][index].flags & 0x200) {
          customiser->default_pieces[0][category] = index;
          first_found = 1;
        }
        if (customiser->piece_sets[category][index].flags & 0x400) {
          customiser->default_pieces[1][category] = index;
          second_found = 1;
        }
      }
    }
  }
}

void Customiser_ClearFlags_00610c80(i32 keep) {
  if (CustomiserMenu::g_obj00acad30.chars != NULL) {
    for (i32 k = 0; k < 2; k++) {
      Item00610c80 *it =
          (Item00610c80 *)
              CDataList[((Chars00610300 *)CustomiserMenu::g_obj00acad30.chars)
                            ->ids[k]]
                  .animations;
      if (it != NULL && it->id != 0) {
        do {
          if (keep == 0) {
            it->flags &= ~0x400;
          }
          it++;
        } while (it->id != 0);
      }
    }
  }
}

struct Ent00610ce0 {
  i32 v;
  char padA[0x10];
  i32 w;
  char padB[12];
};
struct World00610ce0 {
  char pad0[0x5294];
  Ent00610ce0 *tbl[1];
};
extern WORLDINFO_s *WORLD;

i32 Customiser_Lookup_00610ce0(i32 a, i32 b) {
  if (((World00610ce0 *)WORLD)->tbl[b] == NULL)
    return 0;
  if ((g_unk00acacf4 == 0) & 2)
    return 0;
  i32 r = -1;
  if (((CustomiserChars *)CustomiserMenu::g_obj00acad30.chars)->id_a == a)
    r = 0;
  if (((CustomiserChars *)CustomiserMenu::g_obj00acad30.chars)->id_b == a)
    r = 1;
  else if (r < 0)
    return 0;
  Ent00610ce0 *e = (((World00610ce0 *)WORLD)->tbl[b]
                        ? &((World00610ce0 *)WORLD)
                               ->tbl[b][((u16 *)g_unk009c59d0)[r * 30 + b]]
                        : NULL);
  return e->v;
}

i32 Customiser_Lookup_00610d60(i32 a, i32 b) {
  if (((World00610ce0 *)WORLD)->tbl[b] == NULL)
    return 0;
  if ((g_unk00acacf4 == 0) & 2)
    return 0;
  i32 r = -1;
  if (((CustomiserChars *)CustomiserMenu::g_obj00acad30.chars)->id_a == a)
    r = 0;
  if (((CustomiserChars *)CustomiserMenu::g_obj00acad30.chars)->id_b == a)
    r = 1;
  else if (r < 0)
    return 0;
  Ent00610ce0 *e = (((World00610ce0 *)WORLD)->tbl[b]
                        ? &((World00610ce0 *)WORLD)
                               ->tbl[b][((u16 *)g_unk009c59d0)[r * 30 + b]]
                        : NULL);
  return e->w;
}
struct CustSlotMtl611070 {
  char pad0[0x74];
  i16 v74;
};
struct CustCategory611070 {
  i32 name;
};
struct CustomiserCfg611070 {
  CustCategory611070 *categories[11];
  char pad2c[0x84 - 0x2c];
  i16 ids[2];
};
struct nugscn_s;
void NuGScnRemove(nugscn_s *p);
void NuTexDestroy(i32 tex_id);
void NuMtlUpdate(numtl_s *mtl);
struct Res00610df0 {
  i32 pad0;
  i32 special[8];
};
struct Piece00610df0 {
  char pad0[0x12];
  u8 f12;
  char pad13[0x19];
};
struct Cust00610df0 {
  char pad0[0x2c];
  Piece00610df0 *sets[11];
  i32 counts[11];
  i16 ids[2];
  char pad88[0xdd4 - 0x88];
  f32 vx[11];
  f32 vy[11];
  f32 vz[11];
};

struct nuhspecial_s;
i32 NuSpecialExistsFn(nuhspecial_s *special);
i32 NuSpecialDrawAt(nuhspecial_s *special, numtx_s *mtx);
i32 MatrixReflection(numtx_s *matrix, i32 axis, f32 plane, f32 override_plane,
                     numtx_s *out);
extern "C" void NuRndrStartReflectionRender(i32 value);
extern "C" void NuRndrEndReflectionRender(void);

void FUN_00610df0(GameObject_s *obj, f32 *matrices) {
  GAMECHARACTERDATA_s *cd = obj->p54->game_character;
  Cust00610df0 *c = (Cust00610df0 *)((CustomiserSlots *)&g_obj00acad30)->chars;
  i32 side;
  i32 cat;
  if (c != 0) {
    side = obj->character_id != c->ids[0];
    for (cat = 0; cat < 11; cat++) {
      i32 joint;
      Res00610df0 *res = &((Res00610df0 *)g_unkaca988)[side * 11 + cat];
      if (cat == 0) {
        joint = cd->hat_locator;
      } else if (cat == 2 || cat == 1) {
        joint = cd->head_locator;
      } else {
        continue;
      }
      if ((joint == -1 || obj->p50->points_of_interest[joint] != 0) &&
          ((Cust00610df0 *)((CustomiserSlots *)&g_obj00acad30)->chars)
                  ->counts[cat] > 0 &&
          cat != 3 && cat != 4) {
        if (cat == 0) {
          u8 *p = Unk_0060ff90(side, 0);
          if (p[0x3a] == 0)
            continue;
          if ((((Cust00610df0 *)((CustomiserSlots *)&g_obj00acad30)->chars)
                   ->sets[0][((u16 *)p)[0]]
                   .f12 &
               0x20) != 0)
            continue;
          if ((((Cust00610df0 *)((CustomiserSlots *)&g_obj00acad30)->chars)
                   ->sets[2][((u16 *)p)[2]]
                   .f12 &
               1) != 0)
            continue;
          if (obj->hat != 0)
            continue;
        } else if (cat == 1) {
          if (Unk_0060ff90(side, 0)[0x3a] != 0)
            continue;
        }
        if (NuSpecialExistsFn((nuhspecial_s *)res->special) != 0) {
          __declspec(align(16)) f32 draw[16];
          __declspec(align(16)) f32 trans[16];
          __declspec(align(16)) f32 tmp[16];
          __declspec(align(16)) f32 refl[16];
          __declspec(align(16)) f32 v[4];
          if (matrices != 0) {
            memcpy(draw, matrices + joint * 16, 0x40);
          } else {
            memcpy(draw, &obj->locator_matrices[joint], 0x40);
          }
          v[0] = ((Cust00610df0 *)CustomiserMenu::g_obj00acad30.chars)->vx[cat];
          v[1] = ((Cust00610df0 *)CustomiserMenu::g_obj00acad30.chars)->vy[cat];
          v[2] = ((Cust00610df0 *)CustomiserMenu::g_obj00acad30.chars)->vz[cat];
          NuMtxCopyInline(trans, (&vumtx_identity.m00));
          trans[12] = v[0];
          trans[13] = v[1];
          trans[14] = v[2];
          trans[15] = 1.0f;
          CustomiserMtxMulUnk(tmp, trans, draw);
          NuMtxCopyInline(draw, tmp);
          NuSpecialDrawAt((nuhspecial_s *)res->special, (numtx_s *)draw);
          if (obj->reflection_active != 0 &&
              MatrixReflection((numtx_s *)draw, obj->reflection_enabled,
                               obj->f1548, WORLD->current_level->reflect_y,
                               (numtx_s *)refl) != 0) {
            NuRndrStartReflectionRender(0);
            NuSpecialDrawAt((nuhspecial_s *)res->special, (numtx_s *)refl);
            NuRndrEndReflectionRender();
          }
        }
      }
    }
  }
}

void CustomiserFlushMaterials(i32 a) {
  i32 side;
  i32 category;
  CustSlot611070 *resource;
  if (a != 0 || CustomiserMenu::g_obj00acad30.chars == NULL ||
      !(g_unk00acacf4 & 1)) {
    return;
  }
  g_unk00acacf4 &= ~1;
  for (side = 0; side < 2; ++side) {
    if (apicharsys->playermodelids[((CustomiserCfg611070 *)
                                        CustomiserMenu::g_obj00acad30.chars)
                                       ->ids[side]] == -1) {
      continue;
    }
    resource = g_unkaca988[side];
    for (category = 0; category < 11; ++category, ++resource) {
      if (((CustomiserCfg611070 *)CustomiserMenu::g_obj00acad30.chars)
                  ->categories[category]
                  ->name == NULL ||
          category == 4) {
        continue;
      }
      if (resource->ptr0 != 0) {
        NuGScnRemove((nugscn_s *)resource->ptr0);
        resource->ptr0 = 0;
      } else if (resource->p14 != 0) {
        i32 material_index = resource->idx1c;
        ((CustSlotMtl611070 *)resource->h20->list->arr[material_index])->v74 =
            resource->v10;
        NuMtlUpdate((numtl_s *)resource->h20->list->arr[material_index]);
        NuTexDestroy((i32)((void *)resource->p14));
      }
    }
  }
}

i32 CustomiserEntryLoaded(WORLDINFO_s *o) {
  if (CustomiserMenu::g_obj00acad30.chars != NULL && g_unk009c5874 == 0 &&
      g_unk00963508 > -1 && o != NULL && o->camera_splines != NULL &&
      ((i32 *)o->camera_splines)[g_unk00963508] != 0) {
    return 1;
  }
  return 0;
}

struct Cat006111a0 {
  char *name;
  u8 uses_special;
  i8 material_tag;
  i16 pad6;
  char *scene_file;
};
struct Piece006111a0 {
  char *name;
  i32 pad4[10];
};
struct Cust006111a0 {
  Cat006111a0 *cats[11];
  Piece006111a0 *sets[11];
  i32 counts[11];
};
struct Res006111a0 {
  void *scene;
  i32 special[4];
  i32 tex;
  i32 pad18[3];
};
struct World006111a0 {
  char pad0[0x104];
  variptr_u buf;
  variptr_u buf_end;
  char pad10c[0x5294 - 0x10c];
  Res006111a0 *res[11];
  void *shared[11];
  void *pack;
};
struct Mtl006111a0 {
  char pad0[0x40];
  u32 flags;
  char pad44[0x10];
  f32 f54;
  f32 f58;
  f32 f5c;
  char pad60[0x10];
  f32 f70;
  i16 f74;
  char pad76[0x9a - 0x76];
  u8 f9a;
};
void Unk_0060f8d0(char *path);
extern "C" nugscn_s *NuGScnRead(variptr_u *buf, variptr_u buf_end, char *path);
int NuTexRead(char *path, struct Unk6e6060Tex **cursor, void *buf_end);
int NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 unused);
numtl_s *NuMtlCreate(i32 count);

extern "C" int NuFileExtConvert(char *dest, char *path, i32 size);
i32 NuFilePakGetItem(void *hdr_ptr, char *item_name);
i32 NuFilePakGetItemInfo(void *hdr_ptr, i32 item_handle, void **addr,
                         i32 *size);
void *NuPtrBlockFix(void *block);
i32 NuTexCreateNative(void *tex);

void Customiser::LoadAll(WORLDINFO_s *world_in) {
  char converted_path[0x80];
  char path[0x80];
  char piece_name[0x80];
  char icon_path[0x400];
  // LB1 has no all_textures.fpk, so the pack stays NULL and its block below is
  // dead; saga-pc loads it (src/legoapi/((Cust006111a0
  // *)CustomiserMenu::g_obj00acad30.chars).cpp:406, 440-450).
  void *texture_pack = NULL;
  i32 size;
  i32 cat;
  i32 piece;
  if (CustomiserMenu::g_obj00acad30.chars == NULL || g_unk009c5874 != 0 ||
      g_unk00963508 <= -1 || ((World006111a0 *)world_in) == NULL ||
      world_in->camera_splines == NULL ||
      ((i32 *)world_in->camera_splines)[g_unk00963508] == 0) {
    return;
  }
  g_unk00acacf0 = (i32)((World006111a0 *)world_in);
  world_in->buffer_ptr.addr = (world_in->buffer_ptr.addr + 3) & ~3u;
  for (cat = 0; cat < 11; cat++) {
    if (((Cust006111a0 *)CustomiserMenu::g_obj00acad30.chars)->counts[cat] >
            0 &&
        ((Cust006111a0 *)CustomiserMenu::g_obj00acad30.chars)
                ->cats[cat]
                ->name != NULL) {
      ((World006111a0 *)world_in)->res[cat] =
          (Res006111a0 *)world_in->buffer_ptr.void_ptr;
      size =
          ((Cust006111a0 *)CustomiserMenu::g_obj00acad30.chars)->counts[cat] *
          sizeof(Res006111a0);
      memset(((World006111a0 *)world_in)->res[cat], 0, size);
      world_in->buffer_ptr.addr += size;
    } else {
      ((World006111a0 *)world_in)->res[cat] = NULL;
    }
  }
  (*(u8 **)&g_obj00acad30) = (u8 *)((world_in->buffer_ptr.addr + 3) & ~3u);
  world_in->buffer_ptr.addr += 0x78;
  NuStrCpy(icon_path, "chars\\weirdo\\icons\\MENUICON_ALL.gsc");
  ((World006111a0 *)world_in)->pack =
      NuGScnRead(&world_in->buffer_ptr, world_in->buffer_end, icon_path);
  for (cat = 0; cat < 11; cat++) {
    Res006111a0 *res = ((World006111a0 *)world_in)->res[cat];
    ((World006111a0 *)world_in)->shared[cat] = NULL;
    if (res != NULL) {
      if (g_unk00963594 != 0 &&
          ((Cust006111a0 *)CustomiserMenu::g_obj00acad30.chars)
                  ->cats[cat]
                  ->uses_special != 0 &&
          ((Cust006111a0 *)CustomiserMenu::g_obj00acad30.chars)
                  ->cats[cat]
                  ->scene_file != NULL) {
        ((World006111a0 *)world_in)->shared[cat] =
            NuGScnRead(&world_in->buffer_ptr, world_in->buffer_end,
                       ((Cust006111a0 *)CustomiserMenu::g_obj00acad30.chars)
                           ->cats[cat]
                           ->scene_file);
        if (((World006111a0 *)world_in)->shared[cat] != NULL) {
          Unk_0060f8d0(((Cust006111a0 *)CustomiserMenu::g_obj00acad30.chars)
                           ->cats[cat]
                           ->scene_file);
        } else {
          Unk_0060f8d0(((Cust006111a0 *)CustomiserMenu::g_obj00acad30.chars)
                           ->cats[cat]
                           ->scene_file);
        }
      }
      for (piece = 0;
           piece <
           ((Cust006111a0 *)CustomiserMenu::g_obj00acad30.chars)->counts[cat];
           piece++, res++) {
        NuStrCpy(piece_name,
                 ((Cust006111a0 *)CustomiserMenu::g_obj00acad30.chars)
                     ->sets[cat][piece]
                     .name);
        NuStrCpy(path, "chars\\weirdo\\");
        NuStrCat(path, ((Cust006111a0 *)CustomiserMenu::g_obj00acad30.chars)
                           ->cats[cat]
                           ->name);
        NuStrCat(path, "\\");
        NuStrCat(path, piece_name);
        if (((Cust006111a0 *)CustomiserMenu::g_obj00acad30.chars)
                ->cats[cat]
                ->uses_special != 0) {
          if (((World006111a0 *)world_in)->shared[cat] != NULL) {
            res->scene = ((World006111a0 *)world_in)->shared[cat];
          } else {
            NuStrCat(path, ".gsc");
            world_in->buffer_ptr.addr =
                (world_in->buffer_ptr.addr + 0x3f) & ~0x3fu;
            res->scene =
                NuGScnRead(&world_in->buffer_ptr, world_in->buffer_end, path);
            if (res->scene != NULL) {
              Unk_0060f8d0(path);
            } else {
              Unk_0060f8d0(path);
            }
          }
          if (res->scene != NULL) {
            NuSpecialFind((nugscn_s *)res->scene, (nuhspecial_s *)res->special,
                          piece_name, 1);
          }
        } else if (((Cust006111a0 *)CustomiserMenu::g_obj00acad30.chars)
                       ->cats[cat]
                       ->material_tag != -1) {
          NuStrCat(path, ".pnt");
          if (texture_pack != NULL) {
            void *data;
            NuFileExtConvert(converted_path, path, 0x80);
            i32 item = NuFilePakGetItem(texture_pack, converted_path);
            if (item != -1 &&
                NuFilePakGetItemInfo(texture_pack, item, &data, &size) != 0) {
              data = NuPtrBlockFix(data);
              res->tex = NuTexCreateNative(data);
              Unk_0060f8d0(path);
            }
          }
          if (res->tex == 0) {
            res->tex = ((i32 (*)(char *, variptr_u *, variptr_u))NuTexRead)(
                path, &world_in->buffer_ptr, world_in->buffer_end);
            if (res->tex != 0) {
              Unk_0060f8d0(path);
            } else {
              Unk_0060f8d0(path);
            }
          }
        }
      }
    }
  }
  ((CustomiserSettingsView *)&g_obj00acad30)->material = NuMtlCreate(1);
  ((Mtl006111a0 *)((CustomiserSettingsView *)&g_obj00acad30)->material)->f54 =
      0.0f;
  ((Mtl006111a0 *)((CustomiserSettingsView *)&g_obj00acad30)->material)->f58 =
      0.0f;
  ((Mtl006111a0 *)((CustomiserSettingsView *)&g_obj00acad30)->material)->f5c =
      0.0f;
  ((Mtl006111a0 *)((CustomiserSettingsView *)&g_obj00acad30)->material)->flags =
      (((Mtl006111a0 *)((CustomiserSettingsView *)&g_obj00acad30)->material)
           ->flags &
       0xffffefff) |
      0x2000;
  ((Mtl006111a0 *)((CustomiserSettingsView *)&g_obj00acad30)->material)
      ->flags &= 0xffff3fff;
  ((Mtl006111a0 *)((CustomiserSettingsView *)&g_obj00acad30)->material)->f70 =
      1.0f;
  ((Mtl006111a0 *)((CustomiserSettingsView *)&g_obj00acad30)->material)->f74 =
      0;
  NuMtlUpdate(
      (numtl_s *)((Mtl006111a0 *)((CustomiserSettingsView *)&g_obj00acad30)
                      ->material));
  g_unk00acacf4 |= 2;
}
#undef world

struct Chars006115a0 {
  char pad0[0x118];
  i32 v[22];
};

// Returns the -1 it stores (that keeps it in eax); nothing without a
// customiser.
i32 FUN_006115a0() {
  if (CustomiserMenu::g_obj00acad30.chars != 0) {
    Chars006115a0 *c = (Chars006115a0 *)CustomiserMenu::g_obj00acad30.chars;
    c->v[21] = c->v[20] = c->v[19] = c->v[18] = c->v[17] = c->v[16] = c->v[15] =
        c->v[14] = c->v[13] = c->v[12] = c->v[11] = c->v[10] = c->v[9] =
            c->v[8] = c->v[7] = c->v[6] = c->v[5] = c->v[4] = c->v[3] =
                c->v[2] = c->v[1] = c->v[0] = -1;
    return -1;
  }
}

struct Cls00672ed0 {
  i32 Fn(i32 i);
};
struct Unk672310View {
  u32 Mask(u16 *idx, i32 sel, i32 unused, i32 mode);
};
struct Unk6723e0View {
  i32 Select(i32 arg);
};
struct Unk672460View {
  i32 Check(i32 i);
};
extern char **TTab;
extern i16 g_unk009cdaac;

struct Unk611640Mtl {
  char pad0[0x74];
  u16 f74;
  char pad76[0x9a - 0x76];
  u8 f9a;
};
struct Unk611640Slot {
  char pad0[5];
  i8 f5;
};

struct Unk611640Chars {
  Unk611640Slot *slots[11];
  char pad2c[0x84 - 0x2c];
  i16 ids[2];
  char pad88[0x118 - 0x88];
  i32 vals[2][11];
};

void FUN_00611640() {
  Unk611640Chars *obj = (Unk611640Chars *)CustomiserMenu::g_obj00acad30.chars;
  if (obj) {
    for (i32 i = 0; i < 2; i++) {
      CHARACTERMODEL_s *model = APICharacterLoaded(obj->ids[i]);
      if (model && model->load_state) {
        for (i32 j = 0; j < 11; j++) {
          if (obj->vals[i][j] != -1) {
            for (i32 k = 0; k < *(i32 *)((char *)model->hierarchy + 0x10);
                 k++) {
              if ((*(Unk611640Mtl ***)((char *)model->hierarchy + 0xc))[k]
                      ->f9a == obj->slots[j]->f5) {
                (*(Unk611640Mtl ***)((char *)model->hierarchy + 0xc))[k]->f74 =
                    (u16)obj->vals[i][j];
                NuMtlUpdate((numtl_s *)(*(
                    Unk611640Mtl ***)((char *)model->hierarchy + 0xc))[k]);
              }
            }
          }
        }
      }
    }
  }
}

struct Unk00611730Piece {
  char pad0[0x12];
  u16 flags;
  char pad14[0x2c - 0x14];
};
struct Unk00611730Cust {
  char pad0[0x2c];
  Unk00611730Piece *sets[11];
  i32 counts[11];
};

struct Unk006117b0Piece {
  const char *name;
  char pad4[0x2c - 0x4];
};
struct Unk006117b0Cust {
  char pad0[0x2c];
  Unk006117b0Piece *sets[11];
  i32 counts[11];
};

void FUN_00611730() {
  Unk00611730Cust *c = (Unk00611730Cust *)CustomiserMenu::g_obj00acad30.chars;
  if (c != NULL) {
    for (i32 cat = 0; cat < 11; cat++) {
      if (c->counts[cat] > 0) {
        for (i32 i = 0; i < c->counts[cat]; i++) {
          if (c->sets[cat][i].flags & 0x80) {
            ((u16 *)Unk_0060ff90(0, 0))[cat] = i;
          }
          if (c->sets[cat][i].flags & 0x100) {
            ((u16 *)Unk_0060ff90(1, 0))[cat] = i;
          }
        }
      }
    }
  }
}

// from saga-pc legoapi/customiser.cpp (Customiser_FindPieceByName)
Unk006117b0Piece *FUN_006117b0(char *name, i32 *category, i32 *index) {
  if (CustomiserMenu::g_obj00acad30.chars == NULL) {
    return NULL;
  }
  for (i32 i = 0; i < 11; i++) {
    for (i32 j = 0;
         j <
         ((Unk006117b0Cust *)CustomiserMenu::g_obj00acad30.chars)->counts[i];
         j++) {
      if (NuStrICmp(name,
                    ((Unk006117b0Cust *)CustomiserMenu::g_obj00acad30.chars)
                        ->sets[i][j]
                        .name) == 0) {
        if (category != NULL) {
          *category = i;
        }
        if (index != NULL) {
          *index = j;
        }
        return &((Unk006117b0Cust *)CustomiserMenu::g_obj00acad30.chars)
                    ->sets[i][j];
      }
    }
  }
  return NULL;
}

void FUN_00611850(i32 a, i32 b) {
  for (i32 i = 0; i < 2; i++) {
    if (a == -1 || i == a) {
      if (CustomiserMenu::g_obj00acad30.chars != NULL) {
        CustomiserChars *c =
            (CustomiserChars *)CustomiserMenu::g_obj00acad30.chars;
        CDataList[(&c->id_a)[i]].icon_model =
            ((Cls00672ed0 *)&g_obj00acad30)->Fn(i);
      }
      if (b == 0) {
        char *p = (char *)g_unk009c59d0 + i * 0x3c + 0x18;
        *p = 0;
        sprintf(p, "%s %i", TTab[g_unk009cdaac], i + 1);
      }
    }
  }
}

struct Special006118e0 {
  char *name;
  char pad4[0x18];
  i32 special[4];
};
struct Cust006118e0 {
  char pad0[0x38];
  Special006118e0 *specials;
  char pad3c[0x58 - 0x3c];
  i32 counts[11];
  i16 ids[2];
  char anim[2][0x48];
  char pad118[0xb88 - 0x118];
  u8 flag_b88[2];
  char padb8a[2];
  f32 f_b8c[2];
};
// Customiser from its second member on.
struct CustomiserTail006118e0 {
  Cust006118e0 *chars;
  i32 state[2];
  f32 fc;
  f32 f10;
  f32 f14;
  char pad18[8];
  f32 f20;
  f32 f24;
  i32 f28[2];
  char pad30[0xcc - 0x30];
  f32 mtx[2][16];
  char pad14c[0x16c - 0x14c];
  i32 rot[2][3];
  char pad184[0x1b8 - 0x184];
  struct {
    f32 f0;
    char pad4[0x60 - 4];
  } anim[2];
};
struct Cls00672e50 {
  i32 Fn(i32 start, i32 cat, i32 step);
};
extern nugscn_s *things_scene;

void ResetAnimPacket(struct ANIMPACKET_s *packet, i32 animation);
i32 NuSpecialFind(struct nugscn_s *scene, struct nuhspecial_s *out, char *name);
u8 *Unk_0060ff90(i32 idx, i32 saved);

void FUN_006118e0(WORLDINFO_s *world) {
  i32 i;
  if (CustomiserMenu::g_obj00acad30.chars == 0 || g_unk009c5874 != 0 ||
      g_unk00963508 <= -1 || world == 0 || world->camera_splines == 0 ||
      ((i32 **)world->camera_splines)[g_unk00963508] == 0) {
    return;
  }
  for (i = 0; i < 2; i++) {
    ResetAnimPacket(
        (struct ANIMPACKET_s *)((Cust006118e0 *)
                                    CustomiserMenu::g_obj00acad30.chars)
            ->anim[i],
        -1);
    ((Cust006118e0 *)CustomiserMenu::g_obj00acad30.chars)->f_b8c[i] = 0.0f;
    ((Cust006118e0 *)CustomiserMenu::g_obj00acad30.chars)->flag_b88[i] = 2;
    if (((GameObject_s **)Player)[0]->character_id !=
            ((Cust006118e0 *)CustomiserMenu::g_obj00acad30.chars)->ids[i] &&
        ((GameObject_s **)Player)[1]->character_id !=
            ((Cust006118e0 *)CustomiserMenu::g_obj00acad30.chars)->ids[i]) {
      ((CustomiserTail006118e0 *)&CustomiserMenu::g_obj00acad30.chars)->f28[i] =
          0;
      ((CustomiserTail006118e0 *)&CustomiserMenu::g_obj00acad30.chars)
          ->state[i] = 0;
    }
  }
  if (((i32 **)WORLD->camera_splines)[g_unk00963508] != 0) {
    for (i = 0; i < 2; i++) {
      {
        f32 *m = &((CustomiserSettingsView *)&g_obj00acad30)->mtx[i * 16];
        m[0] = vumtx_identity.m00;
        m[1] = vumtx_identity.m01;
        m[2] = vumtx_identity.m02;
        m[3] = vumtx_identity.m03;
        m[4] = vumtx_identity.m10;
        m[5] = vumtx_identity.m11;
        m[6] = vumtx_identity.m12;
        m[7] = vumtx_identity.m13;
        m[8] = vumtx_identity.m20;
        m[9] = vumtx_identity.m21;
        m[10] = vumtx_identity.m22;
        m[11] = vumtx_identity.m23;
        m[12] = vumtx_identity.m30;
        m[13] = vumtx_identity.m31;
        m[14] = vumtx_identity.m32;
        m[15] = vumtx_identity.m33;
      }
      CustomiserVec a(
          (f32 *)(((i32 **)WORLD->camera_splines)[g_unk00963508][2] + i * 24));
      CustomiserVec b(
          (f32 *)(((i32 **)WORLD->camera_splines)[g_unk00963508][2] + i * 24 +
                  12));
      CustomiserVec d = b - a;
      NuVec4NormInline(&d.x, &d.x);
      CustomiserVec e = d;
      e.y = 0.0f;
      NuVec4NormInline(&e.x, &e.x);
      ((CustomiserSettingsView *)&g_obj00acad30)->rot[i * 3] = 0;
      ((CustomiserSettingsView *)&g_obj00acad30)->rot[i * 3 + 1] =
          NuAtan2D(d.x, d.z) + 0x8000;
      CustomiserEulerToMtxUnk(
          &((CustomiserSettingsView *)&g_obj00acad30)->mtx[i * 16],
          &((CustomiserSettingsView *)&g_obj00acad30)->rot[i * 3]);
      NuMtxSetTransInline(
          &((CustomiserSettingsView *)&g_obj00acad30)->mtx[i * 16], &a.x);
      ((CustomiserInternal *)&g_obj00acad30)
          ->Vec_SetRandomZ((NuVecAng_s *)&((f32 *)g_arr00acacc8)[i * 5]);
      ((CustomiserInternal *)&g_obj00acad30)
          ->Vec_SetRandomZ((NuVecAng_s *)&((f32 *)g_arr00aca960)[i * 5]);
      ((CustomiserInternal *)&g_obj00acad30)
          ->Vec_SetRandomZ((NuVecAng_s *)&((f32 *)g_arr00acaca0)[i * 5]);
    }
  }
  FUN_00611850(-1, 1);
  ((CustomiserTail006118e0 *)&CustomiserMenu::g_obj00acad30.chars)->f24 = 0.0f;
  for (i = 0; i < 2; i++) {
    for (i32 cat = 0; cat < 11; cat++) {
      if (((Cust006118e0 *)CustomiserMenu::g_obj00acad30.chars)->counts[cat] >
          0) {
        ((u16 *)Unk_0060ff90(i, 0))[cat] =
            (u16)((Cls00672e50 *)&g_obj00acad30)
                ->Fn(((u16 *)Unk_0060ff90(i, 0))[cat] - 1, cat, 1);
        for (i32 n = 0;
             cat == 3 &&
             n < ((Cust006118e0 *)CustomiserMenu::g_obj00acad30.chars)
                     ->counts[3];
             n++) {
          NuSpecialFind(
              (nugscn_s *)things_scene,
              (nuhspecial_s *)((Cust006118e0 *)
                                   CustomiserMenu::g_obj00acad30.chars)
                  ->specials[n]
                  .special,
              ((Cust006118e0 *)CustomiserMenu::g_obj00acad30.chars)
                  ->specials[n]
                  .name,
              0);
        }
      }
    }
    ((CustomiserTail006118e0 *)&CustomiserMenu::g_obj00acad30.chars)
        ->anim[i]
        .f0 = 1000.0f;
  }
  ((CustomiserTail006118e0 *)&CustomiserMenu::g_obj00acad30.chars)->f20 = 0.0f;
  ((CustomiserTail006118e0 *)&CustomiserMenu::g_obj00acad30.chars)->f14 = 0.0f;
  ((CustomiserTail006118e0 *)&CustomiserMenu::g_obj00acad30.chars)->f10 = 1.0f;
  ((CustomiserTail006118e0 *)&CustomiserMenu::g_obj00acad30.chars)->fc = 1.0f;
}

struct CamSlot00611d20 {
  f32 x;
  f32 y;
  f32 z;
  f32 pad[13];
};
struct V4_00611d20 {
  f32 x;
  f32 y;
  f32 z;
  f32 w;
};
struct CamObj00611d20 {
  char pad0[8];
  f32 *pos;
};
struct Obj00672ad0 {
  void GetModes(i32 *a, i32 *b);
};

extern u8 MissionPacket[];
f32 NuFmod(f32 a, f32 b);

void FUN_00611d20(nuvec_s *position, nuvec_s *target) {
  __declspec(align(16)) nuvec_s look;
  __declspec(align(16)) nuvec_s cur;
  i32 mode_a = 0;
  i32 mode_b = 0;
  if (g_unk0096350c >= 0) {
    f32 *p = ((CamObj00611d20 **)WORLD->camera_splines)[g_unk0096350c]->pos;
    cur.x = p[0];
    cur.y = p[1];
    cur.z = p[2];
    cur.y = cur.y - (f64)0.9f;
    ((Obj00672ad0 *)&g_obj00acad30)->GetModes(&mode_a, &mode_b);
    look.x = ((CamSlot00611d20 *)&((CustomiserSettingsView *)&g_obj00acad30)
                  ->mtx[12])[0]
                 .x;
    look.y = ((CamSlot00611d20 *)&((CustomiserSettingsView *)&g_obj00acad30)
                  ->mtx[12])[0]
                 .y;
    look.z = ((CamSlot00611d20 *)&((CustomiserSettingsView *)&g_obj00acad30)
                  ->mtx[12])[0]
                 .z;
    NuVecAddInline(
        &look.x,
        &((CamSlot00611d20 *)&((CustomiserSettingsView *)&g_obj00acad30)
              ->mtx[12])[1]
             .x,
        &look.x);
    NuVecScaleInline(&look.x, &look.x, 0.5f);
    look.y = look.y + (f64)0.34f;
    if (mode_b == 1) {
      i32 idx = ((CustomiserSettingsView *)&g_obj00acad30)->f7c;
      if (MissionPacket[0] == 0) {
        idx = (idx + 1) % 2;
      }
      look.x = ((CamSlot00611d20 *)&((CustomiserSettingsView *)&g_obj00acad30)
                    ->mtx[12])[idx]
                   .x;
      look.z = ((CamSlot00611d20 *)&((CustomiserSettingsView *)&g_obj00acad30)
                    ->mtx[12])[idx]
                   .z;
      V4_00611d20 diff;
      V4_00611d20 step;
      NuVecSubInline(&diff.x, &look.x, &cur.x);
      NuVecScaleInline(&step.x, &diff.x, 0.55f);
      NuVecAddInline(&cur.x, &cur.x, &step.x);
    } else {
      V4_00611d20 diff;
      V4_00611d20 step;
      NuVecSubInline(&step.x, &look.x, &cur.x);
      NuVecScaleInline(&diff.x, &step.x, 0.42f);
      NuVecAddInline(&cur.x, &cur.x, &diff.x);
    }
    cur.x = cur.x + NuSinApprox((u16)(NuFmod(GameTimer.time_elapsed, 9.321f) /
                                      (f64)9.321f * 65536.0)) *
                        0.03000000163912775;
    cur.y = cur.y + NuSinApprox((u16)(NuFmod(GameTimer.time_elapsed, 5.792f) /
                                      (f64)5.792f * 65536.0)) *
                        0.015000000819563875;
    cur.z = cur.z + NuSinApprox((u16)(NuFmod(GameTimer.time_elapsed, 7.183f) /
                                      (f64)7.183f * 65536.0)) *
                        0.015000000819563875;
    *position = cur;
    *target = look;
  }
}

struct Piece00612090 {
  char *name;
  char pad4[2];
  i16 f6;
  char pad8[0xa];
  u8 f12;
  char pad13;
  u32 f14;
  u32 f18;
  char pad1c[0x10];
};
struct Cust00612090 {
  char pad0[0x2c];
  Piece00612090 *sets[11];
  i32 counts[11];
  i16 ids[2];
};
i32 LevelObject_FindIndexFromName(char *name);

void FUN_00612090() {
  Cust00612090 *c = (Cust00612090 *)CustomiserMenu::g_obj00acad30.chars;
  u16 *sel = (u16 *)g_unk009c59d0;
  i32 side;
  if (c != 0) {
    for (side = 0; side < 2; side++, sel += 0x1e) {
      i32 id = c->ids[side];
      if (id != -1) {
        CHARACTERDATA *cd = &CDataList[id];
        GAMECHARACTERDATA_s *cfg = cd->game_character;
        i32 cat;
        i32 base;
        cfg->flags13c = 0x80000;
        base = c->sets[0][sel[0]].f6;
        cfg->security_access =
            base >= 0 ? CDataList[base].game_character->security_access : -1;
        i32 r = ((Unk672310View *)&g_obj00acad30)->Mask(sel, -1, (i32)cfg, 0);
        cfg->layer_mask_special = r;
        cfg->layer_mask = r;
        cfg->layer_mask_medium = r;
        cfg->layer_mask_low = r;
        cfg->layer_mask_dead = r;
        cd->model_flags &= 3;
        for (cat = 0; cat < 11; cat++) {
          if (c->counts[cat] > 0) {
            if (cat != 0 || (c->sets[2][sel[2]].f12 & 1) == 0) {
              cd->model_flags |= c->sets[cat][sel[cat]].f14;
            }
            {
              u32 f = cd->model_flags;
              if ((f & 0x80) != 0) {
                f |= 0x10000000;
                cd->model_flags = f;
              }
            }
            cfg->flags13c |= c->sets[cat][sel[cat]].f18 | 0x10000000;
          }
        }
        if ((c->sets[2][sel[2]].f12 & 1) != 0) {
          cfg->flags13c |= 0x10;
        }
        {
          Piece00612090 *p =
              &((Cust00612090 *)CustomiserMenu::g_obj00acad30.chars)
                   ->sets[3][((u16 *)g_unk009c59d0)[side * 0x1e + 3]];
          cfg->default_items[0] = PlayerItemType_FindIXFromName(p->name);
        }
        {
          Piece00612090 *p =
              &((Cust00612090 *)CustomiserMenu::g_obj00acad30.chars)
                   ->sets[3][((u16 *)g_unk009c59d0)[side * 0x1e + 3]];
          cfg->weapon_model = LevelObject_FindIndexFromName(p ? p->name : 0);
        }
      }
    }
    for (side = 0; side < 2; side++) {
      Cust00612090 *c2 = (Cust00612090 *)CustomiserMenu::g_obj00acad30.chars;
      if (c2 != 0) {
        CDataList[c2->ids[side]].icon_model =
            ((Cls00672ed0 *)&g_obj00acad30)->Fn(side);
      }
    }
  }
}

i32 CustomiserCharactersLoaded() {
  CHARACTERMODEL_s *a;
  CHARACTERMODEL_s *b;
  if (CustomiserMenu::g_obj00acad30.chars == NULL) {
    return 0;
  }
  a = (CHARACTERMODEL_s *)APICharacterLoaded(
      CustomiserMenu::g_obj00acad30.chars->id_a);
  b = (CHARACTERMODEL_s *)APICharacterLoaded(
      CustomiserMenu::g_obj00acad30.chars->id_b);
  if (a != NULL && a->load_state != 0 && b != NULL) {
    return 1;
  }
  return 0;
}

void Customiser::MenuSaveAndExit() {
  PlaySfx("menuBack", 0);
  ((CustomiserSettingsView *)&g_obj00acad30)->f34 = 1;
  if (GAMEDEMO == 0 && HasChangedSinceSave()) {
    Hub_ClearStats();
    Text_FillInExtendedSaveInfo();
    if (TriggerAutoSave() != 0) {
      MenuEnd();
      return;
    }
    MenuEnd();
    NewMenuBatte(1000, -1, -1);
    return;
  }
  MenuEnd();
}

extern i32 MenuStopDraw;
extern i16 HubFreePlayModel[2];
extern f32 MissionDropInAlpha;
extern f32 STATSPOSY;
extern f32 MissionPlayerIconSize;
extern f32 ICONX;
extern i32 g_unk009631b0;
extern i16 g_unk009cd8bc;
extern i16 tBACK;
extern i16 g_unk009cdb54;
extern i16 g_unk009cda70;

struct Unk672520View {
  i32 Get(i32 i);
};
void FUN_0061f8f0(i32 id, struct SUIT_s *name, f32 x, f32 y, f32 z, f32 scale,
                  i32 special_index, f32 alpha_a, f32 alpha_b, i32 draw_icon,
                  NUHSPECIAL *special);
void DrawPlayerIconPrompts(i32, i32, f32, i32, i32, i32, i32, i32, i32, f32,
                           i32, i32, i32, i32);

void FUN_00612340() {
  i32 select[2] = {1, 1};
  i32 cancel[2] = {1, 1};
  i32 action[2] = {1, 1};
  if (MenuStopDraw != 0) {
    return;
  }
  for (i32 i = 0; i < 2; i++) {
    i32 side;
    f32 alpha;
    if ((MissionPacket[0] == 0 || MissionPacket[1] == 0) &&
        ((CustomiserSettingsView *)&g_obj00acad30)->f7c != 0) {
      side = (i + 1) % 2;
    } else {
      side = i;
    }
    // HubMissionActive0/1 lie right after HubFreePlayModel[2].
    alpha = ((u8 *)&HubFreePlayModel[2])[i] != 0 ? 1.0f : MissionDropInAlpha;
    FUN_0061f8f0(HubFreePlayModel[i], 0, (i != 0 ? 1 : -1) * ICONX, STATSPOSY,
                 0.0f, MissionPlayerIconSize, g_unk009631b0, alpha, alpha, 1,
                 0);
    i32 type = ((Unk672520View *)&g_obj00acad30)->Get(i);
    cancel[i] &= type != 16;
    action[i] = cancel[i];
    action[i] = (Customiser_GetSlotState_00610300(side) == 0) & cancel[i];
    select[i] &= cancel[i];
    select[i] = (Customiser_GetSlotState_00610300(side) == 0) & (type >= 11) &
                select[i];
  }
  DrawPlayerIconPrompts(MissionPacket[0], select[0] ? g_unk009cd8bc : -1, 1.0f,
                        action[0] ? g_unk009cdb54 : -1, cancel[0] ? tBACK : -1,
                        -1, g_unk009cda70, MissionPacket[1],
                        select[1] ? g_unk009cd8bc : -1, 1.0f,
                        action[1] ? g_unk009cdb54 : -1, cancel[1] ? tBACK : -1,
                        -1, g_unk009cda70);
  ((Cls00673610 *)&g_obj00acad30)->MenuDrawNames();
}

typedef Res00610df0 Res00612960;
struct AddPart00612960 {
  void *matrix;
  u32 p4;
  f32 *vel;
  u32 pc[2];
  f32 f14;
  f32 f18;
  f32 f1c;
  u32 p20;
  i32 *special;
  u32 p28;
  u32 flags;
  u32 p30[3];
  void (*f3c)(void *);
  u32 p40[4];
  void (*f50)(void *);
  u32 p54;
  void (*f58)(void *);
  u32 p5c[16];
  f32 time_step;
  u32 pa0;
  void *owner;
  u32 pa8[12];
};
struct World00612960 {
  char pad0[0x5294];
  char *res[11];
};
struct Cv00612960 {
  char pad0[0x2c];
  char *sets[11];
  char pad58[0x84 - 0x58];
  u16 f84;
};
struct AddPartParams;
extern AddPartParams Default_ADDPART;
extern f32 FRAMETIME;
extern char ZeroRTL[];
void SetKillPartMom(nuvec_s *v);
struct PART_s;
struct AddPartParams;
PART_s *AddPart(AddPartParams *p);
u64 Cheats_CheckFlags(u64 flags);
void PartStop_Flickerer(PART_s *part);
void PartImpact_Brick(PART_s *part);
i32 PartDraw_Flickerer(PART_s *part);

struct ModelRef006125f0 {
  i16 id;
  i16 pad2;
};
struct Special006125f0 {
  void *scene;
  void *special;
  void *instance;
};
struct Res006125f0 {
  void *scene;
  Special006125f0 special;
  i32 original_tex;
  i32 tex;
  i32 pad18;
  i32 material_index;
  CHARACTERMODEL_s *model;
};

// from saga-pc legoapi/customiser.cpp (Customiser_LoadAccessories)
void FUN_006125f0(i32 list, void *buf, u32 buf_end, i32 mode) {

  CHARACTERMODEL_s *model;
  i32 side;
  i32 cat;
  i32 i;
  i32 id;
  char piece_name[0x80];
  char path[0x80];
  if (CustomiserMenu::g_obj00acad30.chars == NULL) {
    return;
  }
  if (mode == 2) {
    Unk0060ff40((u32 *)buf, buf_end);
    return;
  }
  id = list != 0 ? ((ModelRef006125f0 *)list)->id
                 : CustomiserMenu::g_obj00acad30.chars->id_a;
  while (id != -1) {
    if (id == CustomiserMenu::g_obj00acad30.chars->id_a) {
      side = 0;
    } else if (id == CustomiserMenu::g_obj00acad30.chars->id_b) {
      side = 1;
    } else {
      goto next;
    }
    {
      model = &apicharsys->models[apicharsys->playermodelids[id]];
      Res006125f0 *res =
          ((Res006125f0(*)[11])((Res00610df0 *)g_unkaca988))[side];
      for (cat = 0; cat < 11; ++cat, ++res) {
        u16 piece;
        memset(res, 0, sizeof(*res));
        if (((Cust006111a0 *)CustomiserMenu::g_obj00acad30.chars)
                    ->cats[cat]
                    ->name == NULL ||
            ((Cust006111a0 *)CustomiserMenu::g_obj00acad30.chars)
                    ->counts[cat] <= 0) {
          continue;
        }
        res->model = model;
        piece = ((u16 *)Unk_0060ff90(side, 0))[cat];
        NuStrCpy(piece_name,
                 ((Cust006111a0 *)CustomiserMenu::g_obj00acad30.chars)
                     ->sets[cat][piece]
                     .name);
        NuStrCpy(path, "chars\\weirdo\\");
        NuStrCat(path, ((Cust006111a0 *)CustomiserMenu::g_obj00acad30.chars)
                           ->cats[cat]
                           ->name);
        NuStrCat(path, "\\");
        NuStrCat(path, piece_name);
        if (((Cust006111a0 *)CustomiserMenu::g_obj00acad30.chars)
                ->cats[cat]
                ->uses_special != 0) {
          NuStrCat(path, ".gsc");
          res->scene = mode == 3 ? (void *)Customiser_Lookup_00610ce0(id, cat)
                                 : NuGScnRead((variptr_u *)buf,
                                              *(variptr_u *)&buf_end, path);
          if (res->scene != NULL) {
            NuSpecialFind((nugscn_s *)res->scene,
                          (nuhspecial_s *)&res->special.scene, piece_name, 1);
          }
        } else {
          if (((Cust006111a0 *)CustomiserMenu::g_obj00acad30.chars)
                  ->cats[cat]
                  ->material_tag == -1) {
            continue;
          }
          NuStrCat(path, ".pnt");
          if (mode == 3) {
            res->tex = Customiser_Lookup_00610d60(id, cat);
          } else {
            res->tex = ((i32 (*)(char *, variptr_u *, variptr_u))NuTexRead)(
                path, (variptr_u *)buf, *(variptr_u *)&buf_end);
          }
          if (res->tex == 0) {
            continue;
          }
          for (i = 0; i < *(i32 *)((char *)model->hierarchy + 0x10); ++i) {
            Mtl006111a0 *mtl =
                (*(Mtl006111a0 ***)((char *)model->hierarchy + 0xc))[i];
            if (mtl->f9a !=
                ((Cust006111a0 *)CustomiserMenu::g_obj00acad30.chars)
                    ->cats[cat]
                    ->material_tag) {
              continue;
            }
            res->material_index = i;
            res->original_tex =
                mode != 0
                    ? ((Chars006115a0 *)CustomiserMenu::g_obj00acad30.chars)
                          ->v[side * 11 + cat]
                    : (*(Mtl006111a0 ***)((char *)model->hierarchy + 0xc))[i]
                          ->f74;
            (*(Mtl006111a0 ***)((char *)model->hierarchy + 0xc))[i]->f74 =
                (i16)res->tex;
            NuMtlUpdate((numtl_s *)(*(
                Mtl006111a0 ***)((char *)model->hierarchy + 0xc))[i]);
          }
        }
      }
    }
  next:
    if (list != 0) {
      list += sizeof(ModelRef006125f0);
      id = ((ModelRef006125f0 *)list)->id;
    } else {
      if (id != CustomiserMenu::g_obj00acad30.chars->id_a) {
        break;
      }
      id = CustomiserMenu::g_obj00acad30.chars->id_b;
    }
  }
  if (mode != 3) {
    g_unk00acacf4 |= 1;
  }
}

void FUN_00612960(struct GameObject_s *obj, i32 a, i32 b, f32 off) {
  GameObject_s *o = obj;
  i32 cat = *(i8 *)(*(i32 *)&o->p54->game_character + 0x217);
  Cv00612960 *cv = (Cv00612960 *)CustomiserMenu::g_obj00acad30.chars;
  if (cv != NULL && cat != -1 && o->p50->points_of_interest[cat] != 0) {
    i32 k;
    i32 side = (u16)o->character_id != cv->f84;
    for (k = 0; k < 11; k++) {
      World00612960 *w;
      Res00612960 *r;
      if ((Customiser_GetSlotState_00610300(0) != 2 &&
           Customiser_GetSlotState_00610300(1) != 2) ||
          ((w = (World00612960 *)WORLD) != NULL && w->res[k] != 0)) {
        w = (World00612960 *)WORLD;
        i32 network = Customiser_GetSlotState_00610300(0) == 2 ||
                      Customiser_GetSlotState_00610300(1) == 2;
        if (network)
          r = (Res00612960 *)(w->res[k] +
                              ((u16 *)Unk_0060ff90(side, 0))[k] * 0x24);
        else
          r = &((Res00610df0 *)g_unkaca988)[side * 11 + k];
        if (r != NULL && k != 3 && k != 4) {
          if (k == 0) {
            u8 *p = Unk_0060ff90(side, 0);
            if (p[0x3a] == 0)
              continue;
            if (((Cv00612960 *)((CustomiserSlots *)&g_obj00acad30)->chars)
                    ->sets[2][*(u16 *)(p + 4) * 0x2c + 0x12] &
                1)
              continue;
            if (((Cv00612960 *)((CustomiserSlots *)&g_obj00acad30)->chars)
                    ->sets[0][*(u16 *)p * 0x2c + 0x12] &
                0x20)
              continue;
          } else {
            if (k == 1 && Unk_0060ff90(side, 0)[0x3a] != 0)
              continue;
            if (((Cv00612960 *)CustomiserMenu::g_obj00acad30.chars)
                    ->sets[k][((u16 *)Unk_0060ff90(side, 0))[k] * 0x2c + 0x12] &
                0x40)
              continue;
          }
          if (NuSpecialExistsFn((nuhspecial_s *)r->special) != 0) {
            f32 mom[3];
            AddPart00612960 p;
            SetKillPartMom((nuvec_s *)mom);
            mom[1] = mom[1] + off;
            if (a != -1)
              mom[1] += 1.0;
            p = (*(AddPart00612960 *)&Default_ADDPART);
            p.matrix = (char *)o + cat * 0x40 + 0xb98;
            p.vel = mom;
            p.f14 = 0.1f;
            p.f18 = 0.1f;
            p.f1c = -5.0f;
            p.special = r->special;
            if (Cheats_CheckFlags(1) != 0)
              p.owner = ZeroRTL;
            else
              p.owner = (char *)o + 0x530;
            p.time_step = FRAMETIME;
            p.flags = (b != 0 ? 0xfffffc10 : 0) + 0x480;
            p.f50 = ((void (*)(void *))PartStop_Flickerer);
            p.f58 = ((void (*)(void *))PartDraw_Flickerer);
            p.f3c = ((void (*)(void *))PartImpact_Brick);
            AddPart((AddPartParams *)&p);
          }
        }
      }
    }
  }
}

u8 *Unk_0060ff90(i32 idx, i32 saved);

struct CustItem00612c20 {
  i32 ptr0;
  char pad4[0x10];
  i32 p14;
  char pad18[0xc];
};
struct CustOwner00612c20 {
  char pad0[0x5294];
  CustItem00612c20 *items[0xb];
  i32 slots[0xb];
  i32 f52ec;
};
struct CustCounts00612c20 {
  char pad0[0x58];
  i32 counts[0xb];
};
void FUN_00611640();
void NuMtlDestroy(struct MtlFlags *material);

void FUN_00612c20(CustOwner00612c20 *owner) {
  if (CustomiserMenu::g_obj00acad30.chars != NULL && (g_unk00acacf4 & 2)) {
    g_unk00acacf4 &= ~2;
    if (g_unk00acacf4 == 0) {
      FUN_00611640();
    }
    if (owner == NULL) {
      owner = (CustOwner00612c20 *)g_unk00acacf0;
      if (owner == NULL) {
        return;
      }
    }
    for (i32 i = 0; i < 0xb; i++) {
      CustItem00612c20 *it = owner->items[i];
      if (it != NULL) {
        for (i32 j = 0;
             j < ((CustCounts00612c20 *)CustomiserMenu::g_obj00acad30.chars)
                     ->counts[i];
             j++, it++) {
          if (it->ptr0 != 0) {
            if (it->ptr0 != owner->slots[i]) {
              NuGScnRemove((nugscn_s *)it->ptr0);
            }
            it->ptr0 = 0;
          } else if (it->p14 != 0) {
            NuTexDestroy((i32)((void *)it->p14));
          }
        }
        if (owner->slots[i] != 0) {
          NuGScnRemove((nugscn_s *)owner->slots[i]);
          owner->slots[i] = 0;
        }
      }
    }
    if (((CustomiserSettingsView *)&g_obj00acad30)->material != NULL) {
      NuMtlDestroy((struct MtlFlags *)((CustomiserSettingsView *)&g_obj00acad30)
                       ->material);
    }
    if (owner->f52ec != 0) {
      NuGScnRemove((nugscn_s *)owner->f52ec);
      owner->f52ec = 0;
    }
    (*(u8 **)&g_obj00acad30) = NULL;
    g_unk00acacf0 = 0;
  }
}

void Customiser_UpperNames_00612d50(void) {
  i32 i;
  i32 len;
  for (i = 0; i < 2; i++) {
    NuStrUpr((*(char **)&g_unk009c59d0) + i * 0x3c + 0x18,
             (*(char **)&g_unk009c59d0) + i * 0x3c + 0x18);
    len = NuStrLen((*(char **)&g_unk009c59d0) + i * 0x3c + 0x18);
    for (; len < 0xc; len++) {
      Unk_0060ff90(i, 0)[len + 0x18] = ' ';
    }
    (*(char **)&g_unk009c59d0)[i * 0x3c + 0x24] = 0;
    FUN_00611850(i, 0);
  }
}

extern "C" f32 NuFsqrt(f32 f);
WORLDINFO_s *WorldInfo_CurrentlyActive(void);

i32 FUN_00612dd0(void) {
  i32 res[2];
  res[0] = 0;
  res[1] = 0;
  LEVELDATA_s *lvl = WorldInfo_CurrentlyActive()->current_level;
  if (lvl != NULL && (lvl->flags & 0x4000000) == 0)
    return 0;
  for (i32 i = 0; i < 2; i++) {
    if (((CustomiserSlots *)&g_obj00acad30)->state[i] == 2) {
      if ((((GameObject_s **)Player)[0] == NULL ||
           ((GameObject_s **)Player)[0]->character_id !=
               ((CustomiserSlots *)&g_obj00acad30)->chars->ids[i]) &&
          (((GameObject_s **)Player)[1] == NULL ||
           ((GameObject_s **)Player)[1]->character_id !=
               ((CustomiserSlots *)&g_obj00acad30)->chars->ids[i]))
        ((CustomiserSlots *)&g_obj00acad30)->state[i] = 0;
    }
    if (((CustomiserSlots *)&g_obj00acad30)->state[i] != 2) {
      res[i] = 0;
      continue;
    }
    i32 who = ((Unk6723e0View *)&g_obj00acad30)->Select(i);
    if (who < 0) {
      res[i] = 0;
      continue;
    }
    GameObject_s *pl = ((GameObject_s **)Player)[who];
    if (pl->character_id !=
            ((CustomiserSlots *)&g_obj00acad30)->chars->ids[0] &&
        pl->character_id !=
            ((CustomiserSlots *)&g_obj00acad30)->chars->ids[1]) {
      res[i] = 0;
      continue;
    }
    CustomiserVec a(
        &((CustomiserSettingsView *)&g_obj00acad30)->mtx[i * 16 + 12]);
    CustomiserVec b(&pl->position.x);
    CustomiserVec v = b - a;
    f32 d = NuVecMagInline(&v.x);
    if (((CustomiserSettingsView *)&g_obj00acad30)->records[i].active == 0) {
      ((CustomiserSettingsView *)&g_obj00acad30)->records[i].active =
          d > 0.15f &&
          ((CustomiserSettingsView *)&g_obj00acad30)->records[i].f28 > 1.0f;
      res[i] = 0;
    } else {
      res[i] = d <= 0.15f;
    }
  }
  if (((CustomiserSlots *)&g_obj00acad30)->state[0] == 2) {
    if ((((GameObject_s **)Player)[0] == NULL ||
         ((GameObject_s **)Player)[0]->character_id !=
             ((CustomiserSlots *)&g_obj00acad30)->chars->ids[0]) &&
        (((GameObject_s **)Player)[1] == NULL ||
         ((GameObject_s **)Player)[1]->character_id !=
             ((CustomiserSlots *)&g_obj00acad30)->chars->ids[0]))
      ((CustomiserSlots *)&g_obj00acad30)->state[0] = 0;
  }
  if (((CustomiserSlots *)&g_obj00acad30)->state[0] == 2)
    ((CustomiserSettingsView *)&g_obj00acad30)->fc8[0] = res[0];
  if (((CustomiserSlots *)&g_obj00acad30)->state[1] == 2) {
    if ((((GameObject_s **)Player)[0] == NULL ||
         ((GameObject_s **)Player)[0]->character_id !=
             ((CustomiserSlots *)&g_obj00acad30)->chars->ids[1]) &&
        (((GameObject_s **)Player)[1] == NULL ||
         ((GameObject_s **)Player)[1]->character_id !=
             ((CustomiserSlots *)&g_obj00acad30)->chars->ids[1]))
      ((CustomiserSlots *)&g_obj00acad30)->state[1] = 0;
  }
  if (((CustomiserSlots *)&g_obj00acad30)->state[1] == 2)
    ((CustomiserSettingsView *)&g_obj00acad30)->fc8[1] = res[1];
  if (((GameObject_s **)Player)[0] != NULL &&
      (((GameObject_s **)Player)[0]->b1fc & 0x80) != 0 &&
      ((GameObject_s **)Player)[1] != NULL &&
      (((GameObject_s **)Player)[1]->b1fc & 0x80) != 0) {
    if (res[0] != 0 && res[1] != 0)
      return 1;
  } else if (res[0] != 0 || res[1] != 0) {
    return 1;
  }
  return 0;
}

struct Cls00672f80 {
  void Fn(f32 dt, i32 i);
};
struct Cust006130b0Obj {};

extern i16 ClimbDefault;
extern u16 g_unk0096195c;
i32 Unk_JumpSlotFromId(i32 id, i32 *next_out);
void UpdateAnimPacket(struct CHARACTERMODEL_s *model,
                      struct ANIMPACKET_s *packet, f32 frame_step,
                      f32 movement_speed, f32 blend_step,
                      f32 backwards_multiplier);
void PushAway(nuvec_s *pos, f32 a, i32 b, i32 c, i32 d, i32 e, i32 f, f32 g,
              i32 h);
f32 SeekValF(f32 current, f32 target, f32 rate);
float SeekLinearF(float current, float target, float step);
i32 GetMenuID();
extern f32 g_unk00851084;

struct Piece006130b0 {
  char *name;
  i32 availability_flags;
  i16 weapon_model; // 0x08
  u8 pada[0x2c - 0xa];
};
struct Cust6130b0 {
  Cat006111a0 *categories[11];
  Piece006130b0 *piece_sets[11];     // 0x2c
  i32 piece_counts[11];              // 0x58
  i16 character_ids[2];              // 0x84
  ANIMPACKET_s animation_packets[2]; // 0x88
  i32 texture_ids[2][11];            // 0x118
  u8 pad170[0xb88 - 0x170];
  u8 animation_state[2]; // 0xb88
};
struct Save006130b0 { // 0x3c
  u16 pieces[29];
  u8 b3a;
  u8 b3b;
};
struct Obj6130b0 {
  u8 pad0[0xce];
  u16 animation; // 0xce
};

void FUN_006130b0(WORLDINFO_s *world) {
  Cust6130b0 *customiser = ((Cust6130b0 *)CustomiserMenu::g_obj00acad30.chars);
  i32 active_side;
  i32 active_count;
  i32 side;
  i32 category;
  i32 material;
  if ((g_unk00acacf4 & 2) == 0 || customiser == NULL) {
    return;
  }
  if (CustomiserEntryLoaded(world) == 0) {
    return;
  }
  ((Obj00672ad0 *)&g_obj00acad30)->GetModes(&active_side, &active_count);
  g_unk00acafa0 += FRAMETIME;
  for (side = 0; side < 2; ++side) {
    CHARACTERMODEL_s *model;
    f32 radius;
    if (Customiser_GetSlotState_00610300(side) == 2) {
      ((CustomiserSettingsView *)&g_obj00acad30)->records[side].f28 +=
          FRAMETIME;
    }
    if (((Unk672460View *)&g_obj00acad30)->Check(side) != 0) {
      ((Cls00672f80 *)&g_obj00acad30)->Fn(FRAMETIME, side);
    }
    ((CustomiserInternal *)&g_obj00acad30)
        ->UpdateCustomPieceAnim((CustomPieceAnim *)g_arr00acacc8[side], 0xd556,
                                0x2aaa);
    ((CustomiserInternal *)&g_obj00acad30)
        ->UpdateCustomPieceAnim((CustomPieceAnim *)g_arr00aca960[side], 0x1555,
                                0x4000);
    ((CustomiserInternal *)&g_obj00acad30)
        ->UpdateCustomPieceAnim((CustomPieceAnim *)g_arr00acaca0[side], 0xe000,
                                0x4000);
    g_unk00acad00[side * 3] = SeekValF(
        g_unk00acad00[side * 3],
        ((Save006130b0 *)g_unk009c59d0)[side].b3a != 0 ? (f64)0.42f * 0.4f
                                                       : 0.0,
        10.0f);
    g_unk00acad00[side * 3 + 6] = SeekValF(
        g_unk00acad00[side * 3 + 6],
        ((Save006130b0 *)g_unk009c59d0)[side].b3a == 0 ? (f64)0.42f * 0.4f
                                                       : 0.0,
        10.0f);
    ((CustomiserSettingsView *)&g_obj00acad30)->f38[side] += FRAMETIME;
    model = APICharacterLoaded(customiser->character_ids[side]);
    if (model != NULL && model->load_state != 0) {
      Unk_JumpSlotFromId(
          customiser
              ->piece_sets[3][((Save006130b0 *)g_unk009c59d0)[side].pieces[3]]
              .weapon_model,
          0);
      if (customiser->animation_state[side] > 0) {
        --customiser->animation_state[side];
      }
      ANIMPACKET_s *packet =
          &((Cust6130b0 *)CustomiserMenu::g_obj00acad30.chars)
               ->animation_packets[side];
      packet->previous_animation = (u16)packet->animation_index;
      Obj6130b0 *object = (Obj6130b0 *)Unk_FindItemType_00610260(side);
      if (object != NULL) {
        {
          i32 anim = (object->animation);
          Cust6130b0 *chars =
              (Cust6130b0 *)((CustomiserSlots *)&g_obj00acad30)->chars;
          chars->animation_packets[side].requested_animation = anim;
        }
      } else if (Customiser_GetSlotState_00610300(side) == 2) {
        {
          i32 anim = (ClimbDefault);
          Cust6130b0 *chars =
              (Cust6130b0 *)((CustomiserSlots *)&g_obj00acad30)->chars;
          chars->animation_packets[side].requested_animation = anim;
        }
      } else {
        {
          i32 anim = (g_unk0096195c);
          Cust6130b0 *chars =
              (Cust6130b0 *)((CustomiserSlots *)&g_obj00acad30)->chars;
          chars->animation_packets[side].requested_animation = anim;
        }
      }
      ((CustomiserSettingsView *)&g_obj00acad30)->f188[side] =
          SeekValF(((CustomiserSettingsView *)&g_obj00acad30)->f188[side], 1.0f,
                   FRAMETIME * 80.0);
      UpdateAnimPacket(model, &customiser->animation_packets[side],
                       ((CustomiserSettingsView *)&g_obj00acad30)->f188[side] *
                           (FRAMETIME * 30.0),
                       0.0f, FRAMETIME, 0.0f);
      f32 time_x = (side != 0 ? 0.56f : 0.0f) + g_unk00acafa0;
      f32 time_y = (side != 0 ? 0.64f : 0.0f) + g_unk00acafa0;
      ((CustomiserVec *)((CustomiserSettingsView *)&g_obj00acad30)
           ->f150)[side] =
          *(CustomiserVec *)g_unk009635a0 * 0.01f *
          NuSinApprox((i32)(NuFmod(time_x * 360.0 * 0.3f, 360.0f) *
                            182.04444885253906));
      ((CustomiserVec *)((CustomiserSettingsView *)&g_obj00acad30)
           ->f150)[side] +=
          *(CustomiserVec *)g_unk009635c0 * 0.025f *
          NuSinApprox((i32)(NuFmod(time_y * 360.0 * 0.18f, 360.0f) *
                            182.04444885253906));
      ((CustomiserVec *)((CustomiserSettingsView *)&g_obj00acad30)
           ->f150)[side] += *(CustomiserVec *)g_unk009635b0 * 0.2f;
      if (Customiser_GetSlotState_00610300(0) == 2 ||
          Customiser_GetSlotState_00610300(1) == 2) {
        continue;
      }
      for (category = 0; category < 11; ++category) {
        Res006111a0 *resource = ((World006111a0 *)world)->res[category];
        if (resource == NULL || customiser->piece_counts[category] <= 0) {
          continue;
        }
        if (customiser->categories[category]->uses_special != 0 ||
            customiser->categories[category]->material_tag == -1) {
          continue;
        }
        resource += ((u16 *)Unk_0060ff90(side, 0))[category];
        if (resource->tex == 0) {
          continue;
        }
        for (material = 0; material < *(i32 *)((char *)model->hierarchy + 0x10);
             ++material) {
          if ((*(Unk611640Mtl ***)((char *)model->hierarchy + 0xc))[material]
                      ->f9a == customiser->categories[category]->material_tag &&
              (i16)(*(Unk611640Mtl ***)((char *)model->hierarchy +
                                        0xc))[material]
                      ->f74 != resource->tex) {
            if (customiser->texture_ids[side][category] == -1) {
              customiser->texture_ids[side][category] = (i16)(*(
                  Unk611640Mtl ***)((char *)model->hierarchy + 0xc))[material]
                                                            ->f74;
            }
            (*(Unk611640Mtl ***)((char *)model->hierarchy + 0xc))[material]
                ->f74 = (u16)resource->tex;
            NuMtlUpdate((numtl_s *)(*(
                Unk611640Mtl ***)((char *)model->hierarchy + 0xc))[material]);
          }
        }
      }
    }
    radius = ((CustomiserSettingsView *)&g_obj00acad30)->f48 != 0 ? 1.5f : 0.5f;
    if (Customiser_GetSlotState_00610300(side) != 2 && radius > 0.0f) {
      PushAway(
          (nuvec_s *)((f32(*)[16]) & ((CustomiserSettingsView *)&g_obj00acad30)
                                         ->mtx[12])[side],
          radius, 0, 0, 0, 0, 0, 2.5f, 5);
    }
  }
  ((CustomiserSettingsView *)&g_obj00acad30)->f28 =
      SeekLinearF(((CustomiserSettingsView *)&g_obj00acad30)->f28,
                  GetMenuID() == g_unk00963504 &&
                          ((CustomiserSettingsView *)&g_obj00acad30)->f34 == 0
                      ? 1.0f
                      : 0.0f,
                  FRAMETIME * 1.5);
}

struct Cls00673be0 {
  void Fn(i32 a);
};
struct Res006137e0 {
  i32 f0;
  i32 special[8];
};
struct World006137e0 {
  char pad0[0x2af4];
  void *lights;
  char pad2af8[0x2b08 - 0x2af8];
  i32 **table;
  char pad2b0c[0x5294 - 0x2b0c];
  Res006137e0 *specials[11];
};
struct Model006137e0 {
  char pad0[3];
  u8 loaded;
  char pad4[0x10];
  i32 poi[1];
};
struct Cat006137e0 {
  char *name;
  u8 uses_special;
};
struct Cust006137e0 {
  Cat006137e0 *cats[11];
  char pad2c[0x58 - 0x2c];
  i32 counts[11];
  i16 ids[2];
  char anim[2][0x48];
  char pad118[0x188 - 0x118];
  f32 mtx[40][16];
  u8 flag_b88[2];
  char padb8a[0xdd4 - 0xb8a];
  f32 vx[11];
  f32 vy[11];
  f32 vz[11];
};
struct nuvec_s;
struct Unk429060Mtx;
void FloorTarget_Draw(WORLDINFO_s *world, nuvec_s *position, u16 x_rotation,
                      u16 z_rotation, f32 alpha, f32 scale, i32 object0,
                      i32 object1);
void rtlResetEx(RTL_DATA *o, i32 flag);
void rtlApplySetScale(void *a, struct RTL_DATA *p, void *c, i32 d, void *e,
                      f32 f, i32 g);
void FUN_0063de30(RTL_DATA *a, f32 b);
void FUN_0071ddc0(f32 *p, f32 r, u16 a, u16 b, u16 c, u16 d, int flag);
extern "C" void NuRndrCurve(f32 *pts, i32 n, i32 flag, f32 w, f32 a, void *mtl,
                            i32 z, f32 f);
i32 GameDrawCharacterModel(char *model, void *animation, numtx_s *matrix,
                           numtx_s *secondary, numtx_s *reflection,
                           numtx_s *auxiliary, char *object, u32 flags,
                           void *character_data);
void NuMtxPreRotateZ(numtx_s *m, i32 a);
void NuMtxSetRotateXYZUnk(numtx_s *m, struct CutAngVec3 *angles);
char *NuSpecialGetName(nuhspecial_s *sp);
i32 NuStrICmp(const char *a, const char *b);
i32 GetMenuID();
void SetLevelLights(void *set, f32 scale);

extern TIMER g_unk00a95ff0;

static __forceinline i32 CustomiserInMenu006137e0() {
  if (GetMenuID() == g_unk00963504 &&
      ((CustomiserSettingsView *)&g_obj00acad30)->f34 == 0) {
    return 1;
  }
  return 0;
}

void Customiser::Draw3D() {
  __declspec(align(16)) f32 m[16];
  __declspec(align(16)) f32 rot[16];
  __declspec(align(16)) f32 trans[16];
  __declspec(align(16)) f32 tmp[16];
  __declspec(align(16)) f32 draw[16];
  __declspec(align(16)) f32 tmp2[16];
  World006137e0 *world = (World006137e0 *)WorldInfo_CurrentlyActive();
  i32 inMenu;
  if (GetMenuID() == g_unk00963504 &&
      ((CustomiserSettingsView *)&g_obj00acad30)->f34 == 0) {
    inMenu = 1;
  } else {
    inMenu = 0;
  }
  f32 pulse = (f32)(NuSinApprox((i32)(g_unk00a95ff0.time_elapsed * 360.0 * 3.0 *
                                      65536.0 / 360.0)) *
                        0.5 +
                    1.0);
  if (CustomiserMenu::g_obj00acad30.chars != NULL && g_unk009c5874 == 0 &&
      g_unk00963508 > -1 && world != NULL && world->table != NULL &&
      world->table[g_unk00963508] != NULL && (g_unk00acacf4 & 2)) {
    u8 *row = g_unk009c59d0;
    for (i32 i = 0; i < 2; i++, row += 0x3c) {
      if (((Unk6723e0View *)&g_obj00acad30)->Select(i) >= 0 &&
          Customiser_GetSlotState_00610300(i) == 2) {
        static const f32 scale = 1.0f;
        f32 s =
            ((CustomiserSettingsView *)&g_obj00acad30)->fc8[(i + 1) % 2] != 0
                ? pulse
                : scale;
        f32 d = s - 1.0f;
        FloorTarget_Draw(
            WORLD,
            (nuvec_s *)((f32(*)[16]) &
                        ((CustomiserSettingsView *)&g_obj00acad30)->mtx[12])[i],
            0, 0, 1.0f + d, scale, -1, -1);
        continue;
      }
      i32 id = ((Cust006137e0 *)CustomiserMenu::g_obj00acad30.chars)->ids[i];
      Model006137e0 *model = (Model006137e0 *)APICharacterLoaded(id);
      if (model == NULL || model->loaded == 0) {
        continue;
      }
      if (((Cust006137e0 *)CustomiserMenu::g_obj00acad30.chars)->flag_b88[i] >
          0) {
        continue;
      }
      GAMECHARACTERDATA_s *cd = &GCDataList[id];
      i32 sel =
          inMenu ? ((CustomiserSettingsView *)&g_obj00acad30)->f40[i] : -1;
      if (((Unk672520View *)&g_obj00acad30)->Get(i) >= 0xb) {
        sel = -1;
      }
      __declspec(align(16)) i32 lights[0xbb];
      rtlResetEx((RTL_DATA *)lights, 1);
      ((void (*)(void *, void *, void *, i32, i32, f32, i32))rtlApplySetScale)(
          world->lights, lights,
          ((f32(*)[16]) &
           ((CustomiserSettingsView *)&g_obj00acad30)->mtx[12])[i],
          0, -1, 1.0f, 0);
      FUN_0063de30((RTL_DATA *)lights, 1.0f);
      ((Cls00673be0 *)&g_obj00acad30)->Fn(i);
      u32 r[2];
      r[0] = ((Unk672310View *)&g_obj00acad30)
                 ->Mask((u16 *)row, sel, (i32)(u8 *)cd, 0);
      r[1] = ((Unk672310View *)&g_obj00acad30)
                 ->Mask((u16 *)row, sel, (i32)(u8 *)cd, 1);
      i32 drawn;
      for (i32 j = 0; j < 2; j++) {
        __declspec(align(16)) f32 p[4];
        if (j != 0) {
          SetLevelLights(world->lights, pulse);
        }
        if (((Unk672460View *)&g_obj00acad30)->Check(i)) {
          i32 ang[3];
          ang[0] =
              ((CustomiserTail006118e0 *)&CustomiserMenu::g_obj00acad30.chars)
                  ->rot[i][0];
          ang[1] = ((CustomiserSettingsView *)&g_obj00acad30)->records[i].angle;
          ang[2] =
              ((CustomiserTail006118e0 *)&CustomiserMenu::g_obj00acad30.chars)
                  ->rot[i][2];
          NuMtxCopyInline(m, (&vumtx_identity.m00));
          CustomiserEulerToMtxUnk(m, ang);
          f32 *s =
              ((CustomiserSettingsView *)&g_obj00acad30)->records[i].position;
          p[0] = s[0];
          p[1] = s[1];
          p[2] = s[2];
        } else {
          NuMtxCopyInline(
              m, &((CustomiserSettingsView *)&g_obj00acad30)->mtx[i * 16]);
          NuVecAddInline(p, ((CustomiserSettingsView *)&g_obj00acad30)->f150[i],
                         &m[12]);
        }
        m[12] = p[0];
        m[13] = p[1];
        m[14] = p[2];
        m[15] = 1.0f;
        drawn = GameDrawCharacterModel(
            (char *)model,
            ((Cust006137e0 *)CustomiserMenu::g_obj00acad30.chars)->anim[i],
            (numtx_s *)m, 0, 0,
            (numtx_s *)((Unk429060Mtx *)((Cust006137e0 *)
                                             CustomiserMenu::g_obj00acad30
                                                 .chars)
                            ->mtx[i * 20]),
            0, r[j], (void *)&CDataList[id]);
        if (j != 0) {
          SetLevelLights(world->lights, 1.0f);
        }
        if (r[1] == 0) {
          break;
        }
      }
      {
        __declspec(align(16)) f32 q[4];
        NuVec4Set(q,
                  ((Cust006137e0 *)CustomiserMenu::g_obj00acad30.chars)
                      ->mtx[i * 20 + 4][12],
                  ((Cust006137e0 *)CustomiserMenu::g_obj00acad30.chars)
                      ->mtx[i * 20 + 4][13],
                  ((Cust006137e0 *)CustomiserMenu::g_obj00acad30.chars)
                      ->mtx[i * 20 + 4][14],
                  ((Cust006137e0 *)CustomiserMenu::g_obj00acad30.chars)
                      ->mtx[i * 20 + 4][15]);
        q[1] = ((f32(*)[16]) &
                ((CustomiserSettingsView *)&g_obj00acad30)->mtx[12])[i][1];
        FUN_0071ddc0(q, 0.1f, 0x32, 0, 0, 0, 1);
        NuVec4Set(q,
                  ((Cust006137e0 *)CustomiserMenu::g_obj00acad30.chars)
                      ->mtx[i * 20 + 5][12],
                  ((Cust006137e0 *)CustomiserMenu::g_obj00acad30.chars)
                      ->mtx[i * 20 + 5][13],
                  ((Cust006137e0 *)CustomiserMenu::g_obj00acad30.chars)
                      ->mtx[i * 20 + 5][14],
                  ((Cust006137e0 *)CustomiserMenu::g_obj00acad30.chars)
                      ->mtx[i * 20 + 5][15]);
        q[1] = ((f32(*)[16]) &
                ((CustomiserSettingsView *)&g_obj00acad30)->mtx[12])[i][1];
        FUN_0071ddc0(q, 0.1f, 0x32, 0, 0, 0, 1);
        NuVec4Set(q,
                  ((Cust006137e0 *)CustomiserMenu::g_obj00acad30.chars)
                      ->mtx[i * 20 + 16][12],
                  ((Cust006137e0 *)CustomiserMenu::g_obj00acad30.chars)
                      ->mtx[i * 20 + 16][13],
                  ((Cust006137e0 *)CustomiserMenu::g_obj00acad30.chars)
                      ->mtx[i * 20 + 16][14],
                  ((Cust006137e0 *)CustomiserMenu::g_obj00acad30.chars)
                      ->mtx[i * 20 + 16][15]);
        q[1] = ((f32(*)[16]) &
                ((CustomiserSettingsView *)&g_obj00acad30)->mtx[12])[i][1];
        FUN_0071ddc0(q, 0.275f, 0x64, 0, 0, 0, 1);
      }
      if (drawn == 0) {
        continue;
      }
      {
        CustomiserVec pts[3];
        f32 *root =
            ((Cust006137e0 *)CustomiserMenu::g_obj00acad30.chars)->mtx[i * 20];
        NuVec4Set(&pts->x, root[12], root[13], root[14], root[15]);
        NuVec4Set(&pts[1].x,
                  ((Cust006137e0 *)CustomiserMenu::g_obj00acad30.chars)
                      ->mtx[i * 20 + 0][12],
                  ((Cust006137e0 *)CustomiserMenu::g_obj00acad30.chars)
                      ->mtx[i * 20 + 0][13],
                  ((Cust006137e0 *)CustomiserMenu::g_obj00acad30.chars)
                      ->mtx[i * 20 + 0][14],
                  ((Cust006137e0 *)CustomiserMenu::g_obj00acad30.chars)
                      ->mtx[i * 20 + 0][15]);
        CustomiserVec up(g_unk009635b0[0] * 1.25, g_unk009635b0[1] * 1.25,
                         g_unk009635b0[2] * 1.25);
        CustomiserVec pos(
            ((f32(*)[16]) &
             ((CustomiserSettingsView *)&g_obj00acad30)->mtx[12])[i][0],
            ((f32(*)[16]) &
             ((CustomiserSettingsView *)&g_obj00acad30)->mtx[12])[i][1],
            ((f32(*)[16]) &
             ((CustomiserSettingsView *)&g_obj00acad30)->mtx[12])[i][2]);
        CustomiserVec sum = pos + up;
        NuVec4Copy(&pts[2].x, &sum.x);
        NuRndrCurve(&pts->x, 3, 1, 4.0f, 1.0f,
                    ((CustomiserSettingsView *)&g_obj00acad30)->material, 0,
                    0.0f);
      }
      for (i32 k = 0; k < 11; k++) {
        i32 joint;
        if (k == 0) {
          joint = (i8)(u8)cd->hat_locator;
        } else if (k == 2 || k == 1) {
          joint = (i8)(u8)cd->head_locator;
        } else {
          continue;
        }
        if (joint != -1 && model->poi[joint] == 0) {
          continue;
        }
        Res006137e0 *set = world->specials[k];
        if (set == NULL ||
            ((Cust006137e0 *)CustomiserMenu::g_obj00acad30.chars)->counts[k] <=
                0 ||
            ((Cust006137e0 *)CustomiserMenu::g_obj00acad30.chars)
                    ->cats[k]
                    ->uses_special == 0) {
          continue;
        }
        Res006137e0 *res = &set[((u16 *)row)[k]];
        if (NuSpecialExistsFn((nuhspecial_s *)res->special) == 0) {
          continue;
        }
        memcpy(draw,
               ((Cust006137e0 *)CustomiserMenu::g_obj00acad30.chars)
                   ->mtx[i * 20 + joint],
               0x40);
        CustomiserVec v(
            ((Cust006137e0 *)CustomiserMenu::g_obj00acad30.chars)->vx[k],
            ((Cust006137e0 *)CustomiserMenu::g_obj00acad30.chars)->vy[k],
            ((Cust006137e0 *)CustomiserMenu::g_obj00acad30.chars)->vz[k]);
        NuMtxCopyInline(trans, (&vumtx_identity.m00));
        trans[12] = v.x;
        trans[13] = v.y;
        trans[14] = v.z;
        trans[15] = 1.0f;
        CustomiserMtxMulUnk(tmp, trans, draw);
        NuMtxCopyInline(draw, tmp);
        if (k == sel) {
          SetLevelLights(world->lights, pulse);
        }
        NuSpecialDrawAt((nuhspecial_s *)res->special, (numtx_s *)draw);
        if (k == sel) {
          SetLevelLights(world->lights, 1.0f);
        }
      }
      if (((Cust006137e0 *)CustomiserMenu::g_obj00acad30.chars)->counts[3] <=
          0) {
        continue;
      }
      PLAYERITEMTYPE_s *item;
      {
        Unk610260Item *it =
            &((Unk610260Chars *)CustomiserMenu::g_obj00acad30.chars)
                 ->items[((u16 *)g_unk009c59d0)[(i) * 30 + 3]];
        if (it == NULL) {
          item = NULL;
        } else {
          i32 t = (u16)PlayerItemType_FindIXFromName(it->name);
          item = PlayerItemType_FindFromIx((i16)t);
        }
      }
      void *special;
      if (item != NULL) {
        special = (u8 *)item + 0x100;
      } else {
        Unk610260Item *it =
            &((Unk610260Chars *)CustomiserMenu::g_obj00acad30.chars)
                 ->items[((u16 *)g_unk009c59d0)[(i) * 30 + 3]];
        if (it == NULL) {
          continue;
        }
        special = it->unk1c;
      }
      if (special == NULL) {
        continue;
      }
      i32 joint = item != NULL ? item->hold.id : 1;
      if (joint == -1 || model->poi[joint] == 0) {
        continue;
      }
      if (sel == 3) {
        SetLevelLights(world->lights, pulse);
      }
      memcpy(m,
             ((Cust006137e0 *)CustomiserMenu::g_obj00acad30.chars)
                 ->mtx[i * 20 + joint],
             0x40);
      NuMtxCopyInline(rot, (&vumtx_identity.m00));
      if (item != NULL) {
        NuMtxSetRotateXYZUnk((numtx_s *)rot,
                             (struct CutAngVec3 *)&item->hold.rot0);
      }
      CustomiserMtxMulUnk(rot, rot, m);
      if (item == NULL && NuStrICmp(NuSpecialGetName((nuhspecial_s *)special),
                                    "MachineGun") == 0) {
        NuMtxPreRotateX((numtx_s *)rot, -5000);
      }
      static CustomiserVec offset(0.01f, -0.01f, 0.005f, 1.0f);
      if (item == NULL && NuStrICmp(NuSpecialGetName((nuhspecial_s *)special),
                                    "batarang") == 0) {
        NuMtxPreRotateZ((numtx_s *)rot, g_unk00963644);
        NuMtxPreRotateY((numtx_s *)rot, g_unk00963640);
        NuMtxPreRotateZ((numtx_s *)rot,
                        ((CustomiserSettingsView *)&g_obj00acad30)->f274);
        NuMtxCopyInline(tmp, (&vumtx_identity.m00));
        ((VuMtx *)tmp)->SetTranslation(*(VuVec *)&offset.x);
        CustomiserMtxMulUnk(tmp2, tmp, rot);
        NuMtxCopyInline(rot, tmp2);
      }
      NuSpecialDrawAt((nuhspecial_s *)special, (numtx_s *)rot);
      if (sel != 3) {
        continue;
      }
      SetLevelLights(world->lights, 1.0f);
    }
    SetLevelLights(world->lights, 1.0f);
  }
}

// The customiser settings object at 0xacad30, as this function sees it.
struct Cls00674420 {
  void Fn();
};
struct Cls00674610 {
  void Fn(i32 a);
};
struct Obj00614400 {
  char pad0[0xc0];
  i32 fc0[2]; // 0xc0
  i32 fc8[2]; // 0xc8
};
void FUN_006125f0(i32 list, void *buf, u32 buf_end, i32 mode);

void FUN_00614400(f32 *timer) {
  Obj00614400 *obj = (Obj00614400 *)&g_obj00acad30;
  if (*timer > 0.5f) {
    ((Cls00674420 *)obj)->Fn();
  }
  if ((Customiser_BothPlayersActive() && obj->fc0[0] == 1 &&
       obj->fc0[1] == 1) ||
      (!Customiser_BothPlayersActive() && (obj->fc0[0] || obj->fc0[1]))) {
    Customiser::MenuSaveAndExit();
  }
  if ((Customiser_BothPlayersActive() && obj->fc8[0] == 1 &&
       obj->fc8[1] == 1) ||
      (!Customiser_BothPlayersActive() && (obj->fc8[0] || obj->fc8[1]))) {
    if (obj->fc8[0] != 0 && Customiser_GetSlotState_00610300(0) != 2) {
      obj->fc8[0] = 0;
      ((Cls00674610 *)obj)->Fn(0);
    }
    if (obj->fc8[1] != 0 && Customiser_GetSlotState_00610300(1) != 2) {
      obj->fc8[1] = 0;
      ((Cls00674610 *)obj)->Fn(1);
    }
    if (Customiser_GetSlotState_00610300(0) == 2 ||
        Customiser_GetSlotState_00610300(1) == 2) {
      CustomiserFlushMaterials(0);
      ((CustomiserSettingsView *)&g_obj00acad30)->buffer =
          ((CustomiserSettingsView *)&g_obj00acad30)->buffer_start;
      FUN_006125f0(0, &((CustomiserSettingsView *)&g_obj00acad30)->buffer,
                   ((CustomiserSettingsView *)&g_obj00acad30)->buffer_end, 3);
      ((CustomiserSettingsView *)&g_obj00acad30)->load_state = 1;
    }
  }
}

void FUN_00614590() {
  void FUN_006125f0(i32 a, void *b, u32 c, i32 d);
  if (((CustomiserSettingsView *)&g_obj00acad30)->load_state == 1) {
    ((CustomiserSettingsView *)&g_obj00acad30)->load_state = 2;
    FUN_006125f0(0, &((CustomiserSettingsView *)&g_obj00acad30)->buffer,
                 ((CustomiserSettingsView *)&g_obj00acad30)->buffer_end, 1);
    ((CustomiserSettingsView *)&g_obj00acad30)->load_state = 3;
  }
}

void Customiser_CopyNames_006145d0(void) {
  if (CustomiserMenu::g_obj00acad30.chars != NULL) {
    for (i32 i = 0; i < 2; i++) {
      for (i32 k = 0; k < 11; k++) {
        ((u16 *)Unk_0060ff90(i, 0))[k] =
            *(u16 *)((u8 *)CustomiserMenu::g_obj00acad30.chars + 0xda4 +
                     i * 0x18 + k * 2);
      }
      g_unk009c59d0[i * 0x3c + 0x3a] = 1;
    }
  }
  Customiser_UpperNames_00612d50();
}

void FUN_006125f0(i32 a, void *b, u32 c, i32 d);

void SetAnimTimeRandom(struct CHARACTERMODEL_s *model, ANIMPACKET_s *packet);

struct Chars00614650 {
  char pad0[0x84];
  i16 ids[2];
  char anim[2][0x48];
  char pad118[0xb88 - 0x118];
  u8 flag_b88[2];
  u8 padb8a[2];
  f32 f_b8c[2];
};

void FUN_00614650(WORLDINFO_s *o) {
  if (((CustomiserSettingsView *)&g_obj00acad30)->load_state == 1) {
    ((CustomiserSettingsView *)&g_obj00acad30)->load_state = 2;
    FUN_006125f0(0, &((CustomiserSettingsView *)&g_obj00acad30)->buffer,
                 ((CustomiserSettingsView *)&g_obj00acad30)->buffer_end, 1);
    ((CustomiserSettingsView *)&g_obj00acad30)->load_state = 3;
  }
  if (CustomiserMenu::g_obj00acad30.chars != NULL && g_unk009c5874 == 0 &&
      g_unk00963508 > -1 && o != NULL && o->camera_splines != NULL &&
      ((i32 *)o->camera_splines)[g_unk00963508] != 0) {
    Chars00614650 *c = (Chars00614650 *)CustomiserMenu::g_obj00acad30.chars;
    if (c != NULL) {
      for (i32 i = 0; i < 2; i++) {
        ((CustomiserSettingsView *)&g_obj00acad30)->f38[i] = 0.0f;
        ResetAnimPacket((ANIMPACKET_s *)c->anim[i], -1);
        CHARACTERMODEL_s *m = APICharacterLoaded(
            ((Chars00614650 *)CustomiserMenu::g_obj00acad30.chars)->ids[i]);
        if (m) {
          SetAnimTimeRandom(m, (ANIMPACKET_s *)c->anim[i]);
        }
        c->f_b8c[i] = 0.0f;
        c->flag_b88[i] = 2;
      }
    }
  }
}

void Unk_00614750(void) {}
