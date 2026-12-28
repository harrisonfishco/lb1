
struct AIPATH_s;
// batman/, per-level files unknown: small level Init/Reset functions.

#include "levels_unk.h"
#include "../gameapi/anim_unk.h"
#include "../gameapi/area_unk.h"
#include "../gameapi/cheats_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/gizmoblowup_unk.h"
#include "../gameapi/gizobstacle_unk.h"
#include "../gameapi/menuinfo_unk.h"
#include "../gameapi/splinepos_unk.h"
#include "../gameapi/streamstate_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nu3d/nudynamiclight_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "credits_unk.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

struct GIZBUILDIT_s;

struct GameObject_s;
struct GIZMOBLOWUP_s;
struct TRENCHRUN_s { // size 0x20
  GameObject_s *objects[3];
  GameObject_s *copter;   // 0x0c
  GIZMOBLOWUP_s *safe;    // 0x10
  nuhspecial_s heli_bomb; // 0x14
};

struct Unk507d70Anim;
struct JObj;
// GLOBAL: LEGOBATMAN 0x009ceacc
extern TRENCHRUN_s trenchrun;

struct GIZAIMESSAGE_s {
  u8 pad0[0x28];
  f32 value;
};
extern GIZAIMESSAGE_s *g_unk009ca264[8];
struct Unk00503f10View {
  char pad0[0x28];
  f32 value;
};

struct Unk505b70Entry {
  GameObject_s *obj;
  u8 flag;
  char pad5[3];
};
extern i32 g_unk009cea00;
// GLOBAL: LEGOBATMAN 0x00945a08
#ifdef LB1_GOG // GOG's steps a frame, not by dt
f32 g_unk00945a08 = 5.0f;
#else
f32 g_unk00945a08 = 500.0f;
#endif
// GLOBAL: LEGOBATMAN 0x00945a0c
#ifdef LB1_GOG // GOG's steps a frame, not by dt
f32 g_unk00945a0c = 10.0f;
#else
f32 g_unk00945a0c = 1000.0f;
#endif
extern i16 id_RGOON_VAN;
void FUN_004e07b0(i16 *ids, nuvec_s *flags_, f32 *alphas, i32 count,
                  void *normal, void *special);

extern GIZAIMESSAGESYS_s *gizaimessagesys;
extern nuhspecial_s g_unk009ce908;
extern nuhspecial_s g_unk009ce8f8;
extern nuhspecial_s g_unk009ce9e0;
extern nuhspecial_s g_unk009ce914;
extern numtx_s g_unk009ce9a0;
extern numtx_s g_unk009ce920;
extern nuvec_s g_unk009ce978;
extern GIZAIMESSAGE_s *g_unk009ce8c0;
extern GIZAIMESSAGE_s *g_unk009ce984;
extern f32 g_unk009ce904;
extern i32 g_unk009ce8f0;
// GLOBAL: LEGOBATMAN 0x009ce870
extern Unk505b70Entry g_unk009ce870[10];
extern void *g_unk009ce988;
// GLOBAL: LEGOBATMAN 0x009364a0
extern i16 id_TWO_FACE_TRUCK;
extern u16 id_POLICECHOPPERBOSS;
i32 NuSpecialExistsFn(nuhspecial_s *special);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *special);
void NuMtxSetIdentity(numtx_s *m);
extern void NuMtxGetTranslation(numtx_s *m, nuvec_s *t);
extern "C" void NuSpecialSetVisibility(void *special_ptr, int visible);
GameObject_s *FindGameObject(i32 character_id, u32 required_flags,
                             i32 alive_only, i32 vehicle_only,
                             i32 non_level_only);

struct EvilArcticCState {
  void *f00;                  // 0x00
  f32 f04;                    // 0x04
  f32 f08;                    // 0x08
  SPLINEPOS_s f0c;            // 0x0c
  nuhspecial_s f2c;           // 0x2c
  nuhspecial_s f38;           // 0x38
  f32 f44;                    // 0x44
  f32 f48;                    // 0x48
  struct View50b7f0Cam *f4c;  // 0x4c
  f32 f50;                    // 0x50
  nuhspecial_s f54;           // 0x54
  void **f60;                 // 0x60
  u8 *f64;                    // 0x64
  struct Unk0050b6a0Obj *f68; // 0x68
  struct Unk0050b6a0Obj *f6c; // 0x6c
  char *f70;                  // 0x70
  char *f74;                  // 0x74
};
// GLOBAL: LEGOBATMAN 0x009cec00
extern EvilArcticCState g_unk009cec00;
struct Unk5103a0Obj;

struct View_00510220 {
  char pad0[0x28];
  f32 f28;
};
// GLOBAL: LEGOBATMAN 0x009cef58
extern View_00510220 *g_unk009cef58;

struct Unk5103a0Obj {
  i32 i0;
  u8 pad4;
  u8 b5;
  u8 b6;
  char pad7[9];
  f32 v10[4];
  char pad20[0x10];
  f32 f30;
  f32 f34;
  f32 f38;
  char pad3c[4];
  f32 f40;
  char pad44[4];
  i32 v48[3];
};
extern Unk5103a0Obj *g_unk009cefb8;

struct Unk510a90W7 {
  u32 w[7];
};
struct Unk510a90State {
  u8 pad0[0x28];
  f32 f28;
};
struct Unk510a90Cam {
  u8 pad0[0x10];
  nuvec_s v10;
  u32 pad1c;
  Unk510a90W7 w20;
};
struct Unk510a90Blow {
  u8 pad0[0x30];
  nuvec_s v30;
  u8 pad3c[0xa0 - 0x3c];
  u32 flags;
  u8 pada4[0xf6 - 0xa4];
  u16 angle;
};
struct Unk510a90Src {
  u8 pad0[0x246];
  u16 angle;
  u8 pad248[0x257 - 0x248];
  u8 b257;
  u8 pad258[0x3e8 - 0x258];
  Unk510a90W7 w3e8;
  u8 pad404[0xbc8 - 0x404];
  nuvec_s vbc8;
  u8 padbd4[0xc08 - 0xbd4];
  nuvec_s vc08;
};
struct Unk510a90S {
  Unk510a90Cam *p0;
  u32 pad4;
  Unk510a90Blow *p8;
  Unk510a90Blow *pc;
  Unk510a90State *p10;
  Unk510a90State *p14;
  Unk510a90State *p18;
  Unk510a90Src *p1c;
  void *p20;
  GIZMO_s *p24;
};

// GLOBAL: LEGOBATMAN 0x009ced8c
extern Unk510a90S g_unk009ced8c;
// GLOBAL: LEGOBATMAN 0x009cefbc
extern Unk510a90S g_unk009cefbc;
// GLOBAL: LEGOBATMAN 0x009cede8
extern Unk510a90S g_unk009cede8;

// FUNCTION: LEGOBATMAN 0x00512750
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00512780
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x00512800
static void NuMtxSetTransInline(f32 *m, f32 *v);

// GLOBAL: LEGOBATMAN 0x00aca8a4
extern i32 LEVELCOUNT;

// GLOBAL: LEGOBATMAN 0x00aca894
extern LEVELDATA *LDataList;

typedef struct MENU_s {
  u32 pad0[0x94 / 4];
  f32 draw_x; // 0x94
} MENU;

// GLOBAL: LEGOBATMAN 0x00ab093c
extern i32 Paused;
// GLOBAL: LEGOBATMAN 0x00aca81c
extern i32 PauseMenus_Align;
// GLOBAL: LEGOBATMAN 0x00aca820
extern f32 PauseMenus_X;
// GLOBAL: LEGOBATMAN 0x00ad735c
extern i32 dme_align;
// GLOBAL: LEGOBATMAN 0x00ad7304
extern i32 MenuA;

void _DrawMenuEntryEx(struct menu_s *, char *, u8);

// GLOBAL: LEGOBATMAN 0x00960048
extern i32 lever_gizmotype_id;

// Slot order from the PC vtable at 0x0085d75c (src/batman/unk_004f6ca0.cpp).
struct numtl_s;
struct IDVEC2_s;
class InteractiveDisplay {
public:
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

  static void *GetFirstSpecialMaterial(nugscn_s *scene, char *name);
  void RenderWhiteNoise(f32 alpha) const;
  void RenderBackground(u8 r, u8 g, u8 b, numtl_s *mtl);
  void FUN_00512eb0(f32 level, numtl_s *mtl);
  void RenderInterlacePattern();
  void RenderStrobePattern();
  void RenderOverlay();
  void RenderSquare(const VuVec &pos, f32 size, const u32 &colour, numtl_s *mtl,
                    f32 depth) const;
  i32 RenderText(char *str, f32 *pos, f32 lh, i32 p5, u8 p6, u8 p7, u8 p8,
                 u8 p9, u8 wrap, i32 nodraw);
  void RenderRectangle(IDVEC2_s *pos, f32 w, f32 h, u32 *color, numtl_s *mtl,
                       f32 depth) const;
  void Unk005c47e0(IDVEC2_s *pos, IDVEC2_s *size, u32 colour, numtl_s *mtl,
                   f32 depth, i32 z) const;
  void RenderSolidCircle(IDVEC2_s *c, f32 r, i32 segs, void *mtl, u32 colour);
  void *GetCharacterIconMaterial(WORLDINFO_s *world, i32 character,
                                 i32 alt) const;
  void *GetFrameMaterial(WORLDINFO_s *world, i32 index) const;
};

void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);

struct numtl_s;
class DynamicMaterialManager {
public:
  static i32 IsDynamicMaterial(numtl_s *mtl);
  numtl_s *GetMaterial(char const *a, char const *b, int c);
  // GLOBAL: LEGOBATMAN 0x00ad2af8
  static DynamicMaterialManager m_oSingleton;
};

// GLOBAL: LEGOBATMAN 0x00960684
extern i32 g_unk00960684[2];
// GLOBAL: LEGOBATMAN 0x0096068c
extern i32 g_unk0096068c[2];

class SecurityCamera : public InteractiveDisplay {
public:
  static f32 m_noFocusCameraTime;

  enum SecurityCameraType {};
  virtual void ActivateLevel(WORLDINFO_s *world);
  virtual void InitializeLevel(WORLDINFO_s *world);
  virtual void DumpLevel(WORLDINFO_s *world);
  virtual void Update(f32 dt);
  virtual void Render();
  void FUN_00513a40();
  void FUN_00513240();
  static i32 AllowPlayerDropOut();
  static f32 FUN_00512f20();
  static i32 AreVillainLevelsAvailable();
  void InitializePerm(SecurityCameraType type, variptr_u *buffer,
                      variptr_u *buffer_end);

  u8 pad004[0x10 - 0x4];
  char level_name[0x40];      // 0x010
  char transition_name[0x40]; // 0x050
  nuhspecial_s screen;        // 0x090
  u8 pad09c[0x22c - 0x9c];
  f32 depth; // 0x22c
  u8 pad230[0x23c - 0x230];
  char background_name[0x40]; // 0x23c
  char frame_name[0x40];      // 0x27c
  u8 pad2bc[0x340 - 0x2bc];
  ANIMPACKET_s anim340; // 0x340
  ANIMPACKET_s anim388; // 0x388
  u8 *p3d0;             // 0x3d0
  void *p3d4;
  void *p3d8;
  void *p3dc;
  void *p3e0;
  f32 f3e4;     // 0x3e4
  f32 f3e8;     // 0x3e8
  i32 kind;     // 0x3ec, 1 = hologram
  void *mtl3f0; // 0x3f0
  void *mtl3f4; // 0x3f4
  u8 b3f8;      // 0x3f8
  u8 pad3f9[3];
  GIZMO_s *lever; // 0x3fc
  i32 i400;       // 0x400
};

// GLOBAL: LEGOBATMAN 0x00945bf4
f32 SecurityCamera::m_noFocusCameraTime = 1000.0f;

// FUNCTION: LEGOBATMAN 0x00512830
static void NuMtxSetRotXYZ3x3Inline(f32 *m, i32 *rot);

// FUNCTION: LEGOBATMAN 0x00512980
static void NuMtxSetDiagonalInline(f32 *dst, f32 *src);

// FUNCTION: LEGOBATMAN 0x005129a0
static void NuMtxMulAffineInline(f32 *dst, f32 *a, f32 *b);

// SYNTHETIC: LEGOBATMAN 0x00512bd0 VuMtx::SetTranslation

// SYNTHETIC: LEGOBATMAN 0x00512c00 VuMtx::SetDiagonal

// SYNTHETIC: LEGOBATMAN 0x00512c30 VuMtx::SetRotXYZ

// SYNTHETIC: LEGOBATMAN 0x00512c50 VuMtx::operator=

struct Unk00512e70 {
  char pad0[0x27c];
  char name[1];
  void SetName(const char *s);
};

struct numtl_s;
struct Unk00512cf0Mtl {
  char pad0[0x54];
  f32 r;
  f32 g;
  f32 b;
};

// SYNTHETIC: LEGOBATMAN 0x00512c70 VuMtx::operator*=

// SYNTHETIC: LEGOBATMAN 0x00512c90 VuMtx::operator*

// FUNCTION: LEGOBATMAN 0x00512cc0
void *Unk_00512cc0(void) {
  return (void *)&DynamicMaterialManager::m_oSingleton;
}

struct SCMTL_s;
extern "C" SCMTL_s *NuSpecialGetMtl(nuhspecial_s *special, int index);

// FUNCTION: LEGOBATMAN 0x00512cd0
SCMTL_s *FUN_00512cd0(nuhspecial_s *special) {
  return NuSpecialGetMtl(special, 0);
}

// FUNCTION: LEGOBATMAN 0x00512cf0
u32 Unk_00512cf0(u8 r, u8 g, u8 b, u8 a, Unk00512cf0Mtl *mtl, i32 flag) {
  i32 dyn = DynamicMaterialManager::IsDynamicMaterial((numtl_s *)mtl);
  if (mtl != 0 && (!dyn || flag != 0)) {
    r = (u8)(i32)(mtl->r * (f32)r);
    g = (u8)(i32)(mtl->g * (f32)g);
    b = (u8)(i32)(mtl->b * (f32)b);
  }
  return ((u32)a << 24) | ((u32)b << 16) | ((u32)g << 8) | r;
}

struct Unk_00512e20_s {
  u8 unk_00[0x90];
  i32 value; // 0x90
  i32 *Get();
};

// FUNCTION: LEGOBATMAN 0x00512e20
i32 *Unk_00512e20_s::Get() { return &value; }

struct Unk00512e30 {
  char pad0[0x50];
  char name[1];
  void SetNameOnce(const char *s);
};

// FUNCTION: LEGOBATMAN 0x00512e30
void Unk00512e30::SetNameOnce(const char *s) {
  if (name[0] == 0)
    NuStrCpy(name, s);
}

struct Unk00512e50 {
  char pad0[0x23c];
  char name[1];
  void SetName(const char *s);
};

// FUNCTION: LEGOBATMAN 0x00512e50
void Unk00512e50::SetName(const char *s) { NuStrCpy(name, s); }

// FUNCTION: LEGOBATMAN 0x00512e70
void Unk00512e70::SetName(const char *s) { NuStrCpy(name, s); }

struct Unk00513130Chars {
  char pad0[0x18];
  char *items;
  i16 *map;
};
struct Unk00513130 {
  char pad0[0x340];
  char arr340[2][0x48];
  i32 *ids;
  char *a[2];
  char *b[2];
  void Update(f32 x);
};
struct APICHARSYS_s;
// GLOBAL: LEGOBATMAN 0x00a94740
extern APICHARSYS_s *apicharsys;
struct CHARACTERDATA;
// GLOBAL: LEGOBATMAN 0x00acb81c
extern CHARACTERDATA *CDataList;
extern f32 FRAMETIME;
void UpdateAnimPacket(struct CHARACTER_MODEL_LAYERS *model,
                      ANIMPACKET_s *packet, f32 frame_step, f32 movement_speed,
                      f32 blend_step, f32 backwards_multiplier);

struct Unk_00512e90_s {
  u8 unk_00[0x22c];
  f32 value; // 0x22c
  f32 Get();
};

// FUNCTION: LEGOBATMAN 0x00512e90
f32 Unk_00512e90_s::Get() { return value; }

struct Unk_00512ea0_s {
  u8 unk_00[0x120];
  i32 value; // 0x120
  i32 *Get();
};

// FUNCTION: LEGOBATMAN 0x00512ea0
i32 *Unk_00512ea0_s::Get() { return &value; }

// FUNCTION: LEGOBATMAN 0x00512eb0
void InteractiveDisplay::FUN_00512eb0(f32 level, numtl_s *mtl) {
  u8 c = (u8)(level * 128.0);
  RenderBackground(c, c, c, mtl);
}

struct Unk_00512f10_s {
  u8 unk_00[0x334];
  f32 value; // 0x334
  void Set(f32 v);
};

// FUNCTION: LEGOBATMAN 0x00512f10
void Unk_00512f10_s::Set(f32 v) { value = v; }

// GLOBAL: LEGOBATMAN 0x00969630
extern "C" struct numtx_s vumtx_identity;

class HiresTextureManager {
public:
  i32 GetTexture_Internal(char *name, WORLDINFO_s *world);
  static HiresTextureManager *FUN_00512f70();

  // GLOBAL: LEGOBATMAN 0x00ad2d78
  static HiresTextureManager m_oSingleton;
};

struct SCMTL_s {
  u8 pad0[0x40];
  u32 flags; // 0x40
  u8 pad44[0x54 - 0x44];
  struct {
    f32 x, y, z;
  } v54; // 0x54
  u8 pad60[0x70 - 0x60];
  f32 f70; // 0x70
  u16 tid; // 0x74
  u8 pad76[0xb8 - 0x76];
  u16 tid_b8; // 0xb8
};

void NuMtlUpdate(numtl_s *mtl);

class InteractiveDisplay;

class InteractiveDisplayManager {
public:
  static InteractiveDisplay *GetTransitioningDisplay();
  static InteractiveDisplay *GetCameraTarget();
  static i32 NumDisplaysOfClassRegistered(char const *name);
  static InteractiveDisplay *GetDisplayOfClass(char const *name, i32 index);

  u8 pad00[0x54];
  i32 i54; // 0x54
  static InteractiveDisplayManager m_oSingleton;
};

i32 Episode_CountOpenAreas(i32 episode, i32 area);

// FUNCTION: LEGOBATMAN 0x00512f20
f32 SecurityCamera::FUN_00512f20() { return m_noFocusCameraTime; }

struct Unk_00512f30_s {
  u8 unk_00[0x3d4];
  i32 i3d4;
  i32 i3d8;
  i32 i3dc;
  i32 i3e0;
  i32 AllSet();
};

// FUNCTION: LEGOBATMAN 0x00512f30
i32 Unk_00512f30_s::AllSet() {
  if (i3d4 != 0 && i3d8 != 0 && i3dc != 0 && i3e0 != 0) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00512f70
HiresTextureManager *HiresTextureManager::FUN_00512f70() {
  return &m_oSingleton;
}

// FUNCTION: LEGOBATMAN 0x00512f80
i32 SecurityCamera::AllowPlayerDropOut() {
  if (WORLD != NULL && NuStrIStr((char *)WORLD, "batcave_a")) {
    if (m_noFocusCameraTime < 5.0f)
      return 0;
    if (InteractiveDisplayManager::GetTransitioningDisplay() != NULL)
      return 0;
    return InteractiveDisplayManager::GetCameraTarget() == NULL;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00512fe0
void SecurityCamera::ActivateLevel(WORLDINFO_s *world) {
  if (NuStrICmp((char *)world, level_name) == 0) {
    lever = GizmoFindByName(WORLD->gizmoSys2b0c, lever_gizmotype_id,
                            kind == 1 ? "hologram_lever" : "projectorLever");
    lever = (lever != NULL && ((u8 *)lever)[6] == lever_gizmotype_id) ? lever
                                                                      : NULL;
  }
}

// FUNCTION: LEGOBATMAN 0x00513070
void SecurityCamera::DumpLevel(WORLDINFO_s *world) {
  InteractiveDisplay::DumpLevel(world);
  if (NuStrICmp((char *)world, level_name) == 0) {
    if (mtl3f4 != NULL) {
      ((SCMTL_s *)mtl3f4)->tid = 0;
      NuMtlUpdate((numtl_s *)mtl3f4);
    }
    lever = NULL;
    m_noFocusCameraTime = 1000.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x005130e0
i32 SecurityCamera::AreVillainLevelsAvailable() {
  if (Episode_CountOpenAreas(3, -1))
    return 1;
  if (Episode_CountOpenAreas(4, -1))
    return 1;
  return Episode_CountOpenAreas(5, -1) != 0;
}

// FUNCTION: LEGOBATMAN 0x00513130
void Unk00513130::Update(f32 x) {
  for (i32 i = 0; i < 2; i++) {
    a[i] = 0;
    b[i] = 0;
    if (ids != 0) {
      i32 id = ids[i];
      if (id >= 0) {
        i16 s = ((Unk00513130Chars *)apicharsys)->map[id];
        if (s >= 0) {
          char *item = ((Unk00513130Chars *)apicharsys)->items + s * 0x6c;
          a[i] = item;
          b[i] = (char *)CDataList + id * 0x48;
          if (a[i] != 0 && b[i] != 0) {
            UpdateAnimPacket((struct CHARACTER_MODEL_LAYERS *)a[i],
                             (ANIMPACKET_s *)arr340[i], FRAMETIME * 30.0, 0.0f,
                             x, 0.0f);
          }
        }
      }
    }
  }
}

struct SHOPMENU_s {
  void Init(WORLDINFO_s *world, i32 n, i32 value);
  void SetIcon(i32 index, void *icon) { icons[index] = icon; }
  void ResetScroll() {
    f1c = 1.0f;
    f8 = 0.0f;
  }

  void **icons; // 0x00
  i32 count;    // 0x04
  f32 f8;       // 0x08
  u32 padc;
  f32 *sizes; // 0x10, per icon
  u32 pad14;
  f32 f18;      // 0x18
  f32 f1c;      // 0x1c
  i32 selected; // 0x20
  u32 pad24;
};

void NuGScnRemove(nugscn_s *scene);

class ShopComputer : public InteractiveDisplay {
public:
  static i32 IsAnyMenuChanging();
  i32 IsMenuChanging();
  void RenderWhiteNoise() const;
  void InitializePerm(char *name, variptr_u *buf, variptr_u *end);
  void InitializeLevel(WORLDINFO_s *world);
  void ActivateLevel(WORLDINFO_s *world);
  void DumpLevel(WORLDINFO_s *world);
  static void parse_reversedirection(struct nufpar_s *fp);
  static void parse_levelpath(struct nufpar_s *fp);
  static void parse_bgimagefilename(struct nufpar_s *fp);
  static void parse_overlayimagefilename(struct nufpar_s *fp);
  static void parse_specialobjectname(struct nufpar_s *fp);
  static void parse_villainmode(struct nufpar_s *fp);
  void LoadSettings(char *name);
  i32 FUN_00515200(i32 a, char *s, i32 f);
  void FUN_00516e90(i32 score, f32 x, f32 y, f32 scale, f32 spacing, f32 alpha);
  void Update(f32 dt);
  void FUN_00515540();
  void FUN_005155a0(char *s, f32 *pos, f32 scale, u8 sel);
  void Render();
  void FUN_00517290();
  void FUN_00517ba0();
  void FUN_00517c00();
  void FUN_00515860();
  void FUN_005160a0();
  void FUN_00515dd0();

  u8 pad4[0x10 - 4];
  char level_name[0x40];      // 0x010
  char transition_name[0x40]; // 0x050
  u8 pad090[0x22c - 0x90];
  f32 depth;             // 0x22c
  i32 reverse_direction; // 0x230
  u8 pad234[0x23c - 0x234];
  char bg_name[0x40];      // 0x23c
  char overlay_name[0x40]; // 0x27c
  u8 pad2bc[0x340 - 0x2bc];
  i32 villain_mode; // 0x340
  i32 i344;         // 0x344
  u8 pad348[0x37c - 0x348];
  f32 f37c;                // 0x37c
  f32 f380;                // 0x380
  void *mtl384;            // 0x384
  nugscn_s *icons_scene;   // 0x388
  SHOPMENU_s menu_data[7]; // 0x38c
  SHOPMENU_s *menu;        // 0x4a4
  f32 f4a8;                // 0x4a8
  u8 pad4ac[0x4b0 - 0x4ac];
  f32 f4b0; // 0x4b0
  f32 f4b4; // 0x4b4
  i32 i4b8; // 0x4b8
  i32 i4bc; // 0x4bc
  i32 i4c0; // 0x4c0
  i32 i4c4; // 0x4c4
  i32 i4c8; // 0x4c8
  f32 f4cc; // 0x4cc
  u8 pad4d0[4];
  f32 f4d4;         // 0x4d4
  f32 white_noise;  // 0x4d8
  f32 f4dc[6];      // 0x4dc
  SCMTL_s *mtls[9]; // 0x4f4
  SCMTL_s *mtl518;  // 0x518
  SCMTL_s *mtl51c;  // 0x51c
};

extern "C" i32 NuMtlSetCurrentRenderPlane(i32 render_plane);

i32 Unk004e8d00(i32 menu, WORLDINFO_s *world); // entries in a shop menu
// GLOBAL: LEGOBATMAN 0x009631a8
extern i32 g_unk009631a8;

// GLOBAL: LEGOBATMAN 0x00945ce4
extern char *g_shopIconNames[7];

struct IDProj {
  void Unk005c40b0(f32 *out, f32 *in);
};

extern char **TTab;
// GLOBAL: LEGOBATMAN 0x009cd704
extern i16 g_unk009cd704;
u32 Unk_00512cf0(u8 r, u8 g, u8 b, u8 a, struct Unk00512cf0Mtl *mtl, i32 flag);

// GLOBAL: LEGOBATMAN 0x00945ca0
extern f32 g_unk00945ca0[4];

// FUNCTION: LEGOBATMAN 0x00513240
void SecurityCamera::FUN_00513240() {
  VuVec pos;
  f32 d;
  pos.x = g_unk00945ca0[0] * 0.5;
  pos.y = g_unk00945ca0[1] * 0.5;
  pos.z = 0.5 * g_unk00945ca0[2];
  Unk00512cf0Mtl *mtl = *(Unk00512cf0Mtl **)((char *)this + 0x3f0);
  u32 color = Unk_00512cf0(0, 0x80, 0, 0x40, mtl, 0);
  d = depth;
  RenderRectangle((IDVEC2_s *)&pos, GetDisplayAspectRatio(), 1.0f, &color,
                  *(numtl_s **)((char *)this + 0x3f0), d);
}

// FUNCTION: LEGOBATMAN 0x005133e0
void __fastcall Unk_005133e0(f32 *m) {
  NuMtxCopyInline(m, ((f32 *)&vumtx_identity));
}

// FUNCTION: LEGOBATMAN 0x005133f0
void *FUN_005133f0(const char *a, const char *b, int c) {
  return DynamicMaterialManager::m_oSingleton.GetMaterial(a, b, c);
}

// FUNCTION: LEGOBATMAN 0x00513410
i32 FUN_00513410(char *name, WORLDINFO_s *world) {
  return HiresTextureManager::m_oSingleton.GetTexture_Internal(name, world);
}

// FUNCTION: LEGOBATMAN 0x00513430
void SecurityCamera::InitializePerm(SecurityCameraType type, variptr_u *buffer,
                                    variptr_u *buffer_end) {
  kind = type;
  NuStrCpy(level_name, "levels\\batcave\\batcave_a");
  if (kind == 1) {
    NuStrCpy(background_name,
             "Stuff\\interactivedisplay\\securitycamera\\bg_seevillains");
    NuStrCpy(frame_name, "Stuff\\interactivedisplay\\frames\\frame_hero");
    if (transition_name[0] == 0)
      NuStrCpy(transition_name, "transition_monitor1");
    p3d0 = ((u8 *)g_unk0096068c);
  } else {
    NuStrCpy(background_name,
             "Stuff\\interactivedisplay\\securitycamera\\bg_seeheroes");
    NuStrCpy(frame_name, "Stuff\\interactivedisplay\\frames\\frame_villain");
    if (transition_name[0] == 0)
      NuStrCpy(transition_name, "transition_monitor2");
    p3d0 = ((u8 *)g_unk00960684);
  }
  mtl3f4 = DynamicMaterialManager::m_oSingleton.GetMaterial(
      "Stuff\\interactivedisplay\\securitycamera\\icon_play", level_name, 4);
  mtl3f0 =
      DynamicMaterialManager::m_oSingleton.GetMaterial(NULL, level_name, 3);
  InteractiveDisplay::InitializePerm("", buffer, buffer_end);
  b3f8 = 0;
  lever = NULL;
}

// FUNCTION: LEGOBATMAN 0x00513580
void SecurityCamera::InitializeLevel(WORLDINFO_s *world) {
  InteractiveDisplay::InitializeLevel(world);
  if (NuStrICmp((char *)world, level_name) == 0) {
    SCMTL_s *mtl = NuSpecialGetMtl(&screen, 0);
    if (mtl != NULL) {
      mtl->flags |= 0xc000;
      NuMtlUpdate((numtl_s *)mtl);
    }
    if (mtl3f4 != NULL) {
      ((SCMTL_s *)mtl3f4)->tid =
          HiresTextureManager::m_oSingleton.GetTexture_Internal(
              "Stuff\\interactivedisplay\\securitycamera\\icon_play", world);
      NuMtlUpdate((numtl_s *)mtl3f4);
    }
    ResetAnimPacket(&anim340, 1);
    ResetAnimPacket(&anim388, 1);
    f3e4 = f3e8 = 1.0f;
    b3f8 = 0;
    lever = NULL;
    m_noFocusCameraTime = 1000.0f;
    i400 = 0;
  }
}

// GLOBAL: LEGOBATMAN 0x009cf698
extern i32 g_unk009cf698;
nuvec_s *NuSpecialGetPos(nuhspecial_s *sp);
void GameAudio_PlaySfx(i32 sfx, void *position, i32 flags, i32 volume);

struct GAMESAVE_s;
// GLOBAL: LEGOBATMAN 0x009c59cc
extern GAMESAVE_s *Game_;
// GLOBAL: LEGOBATMAN 0x009cf574
extern i32 g_unk009cf574;
// GLOBAL: LEGOBATMAN 0x009cf578
extern i32 g_unk009cf578[2];
f32 SeekValF(f32 current, f32 target, f32 rate);
void GizmoActivate(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo, i32 active, i32 b);

// FUNCTION: LEGOBATMAN 0x00513690
void SecurityCamera::Update(f32 dt) {
  m_noFocusCameraTime = m_noFocusCameraTime + dt;
  i32 on = kind == 2 || (kind == 1 && AreVillainLevelsAvailable() != 0);
  i32 full = p3d4 && p3d8 && p3dc && p3e0;
  i32 old = i400;
  if (old == 2 && !(f3e8 > (f64)0.99f) && i400 == old) {
  } else {
    if (on && full)
      i400 = 3;
    else if (!on)
      i400 = 0;
    else
      i400 = 1;
  }
  if (i400 == 3 && old == 1)
    i400 = 2;
  f32 target = 1.0f;
  switch (i400) {
  case 0:
  case 2:
    target = 1.0f;
    break;
  case 1:
    target = 0.5f;
    break;
  case 3:
    if (g_unk009cf574 != 0)
      target = 1.0f;
    else
      target = 0.2f;
    break;
  }
  f32 rate;
  if (target > f3e8)
    rate = 110.0f;
  else
    rate = 50.0f;
  f32 v = SeekValF(f3e8, target, rate * dt);
  f3e8 = v;
  f3e4 = v;
  *(f32 *)((char *)this + 0x334) = v;
  i32 idx = kind != 1;
  if (g_unk009cf578[idx] == 1) {
    g_unk009cf578[idx] = 2;
    GameAudio_PlaySfx(0xc3, NuSpecialGetPos(&screen), 0, 0);
  }
  ((InteractiveDisplay *)this)->InteractiveDisplay::Update(dt);
  ((Unk00513130 *)this)->Update(dt);
  f32 flick =
      ((i32)(*(f32 *)((char *)Game_ + 0x7be4) * 2.0f)) % 3 != 0 ? 1.0f : 0.0f;
  f32 level = (f32)((f64)b3f8 / (f64)51.2f);
  f32 fade = (f32)(dt * 575.0);
  b3f8 = (u8)(SeekValF(level, flick, fade) * (f64)0.4f * 128.0);
  if (lever != NULL) {
    char *data = *(char **)lever;
    i32 want = i400 == 3;
    if (data != NULL) {
      if (!want) {
        if (*(u8 *)(data + 0x94) & 0x80)
          goto activate;
        return;
      }
      if (!(*(u8 *)(data + 0x94) & 0x80)) {
      activate:
        GizmoActivate(WORLD->gizmoSys2b0c, lever, want, 1);
      }
    }
  }
}

extern const f32 g_unk0085f574[2];
extern const i32 g_unk0085f558[6];
i32 GameDrawCharacterModel(char *model, void *animation, numtx_s *matrix,
                           numtx_s *secondary, numtx_s *reflection,
                           numtx_s *auxiliary, char *object, u32 flags,
                           void *character_data);

// FUNCTION: LEGOBATMAN 0x00514080
void SecurityCamera::Render() {
  char *base = (char *)this;
  if (*(i32 *)(base + 0x400) == 3) {
    depth = -0.95f;
    RenderBackground(0x80, 0x80, 0x80, 0);
    depth = -0.5f;
    FUN_00513a40();
    depth = 0.0f;
    FUN_00513240();
    depth += 0.05f;
    static VuVec vs(0.5f, 0.8f, 0.0f, 1.0f);
    if (*(u8 *)(base + 0x3f8) != 0) {
      u32 c = Unk_00512cf0(0xff, 0xff, 0xff, *(u8 *)(base + 0x3f8),
                           *(Unk00512cf0Mtl **)(base + 0x3f4), 0);
      RenderSquare(vs, 0.1f, c, *(numtl_s **)(base + 0x3f4), depth);
    }
  } else {
    depth = 0.0f;
    depth += 0.05f;
    RenderBackground(0x2a, 0x2a, 0x2a, 0);
    i32 st = *(i32 *)(base + 0x400);
    if (st == 1 || st == 2) {
      static VuVec vt(0.5f, 0.66667f, 0.0f, 1.0f);
      depth = 0.5f;
      RenderText(TTab[g_unk009cd704], &vt.x, 0.15f, 0, 0x80, 0x80, 0x80, 0x80,
                 0, 0);
    }
  }
  depth += 0.05f;
  InteractiveDisplay::RenderWhiteNoise(*(f32 *)(base + 0x3e4));
  depth += 0.05f;
  RenderInterlacePattern();
  depth += 0.05f;
  RenderStrobePattern();
  depth += 0.05f;
  RenderOverlay();
}

i32 NuFParGetWord(NUFPAR *parser);
NUFPAR *NuFParCreate(char *filename);
i32 NuFParPushCom(NUFPAR *parser, void *commands);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
static void Unk_00514330(...); // empty in the release build

// GLOBAL: LEGOBATMAN 0x009cf618
extern ShopComputer *g_unk009cf618; // the shop computer being parsed
typedef struct nufpcomjmp_s {
  char *name;
  void (*fn)(NUFPAR *parser);
} nufpcomjmp_s;

extern nufpcomjmp_s g_unk00945d00[]; // ShopComputer keyword table

// FUNCTION: LEGOBATMAN 0x00514330
static void Unk_00514330(...) {}

// FUNCTION: LEGOBATMAN 0x00514bd0
void ShopComputer::InitializeLevel(WORLDINFO_s *world) {
  InteractiveDisplay::InitializeLevel(world);
  if (NuStrICmp((char *)world, level_name) == 0) {
    menu_data[0].Init(world, 6, 0);
    i32 plane = NuMtlSetCurrentRenderPlane(3);
    icons_scene = NuGScnRead(
        &world->buf104, world->bufEnd108,
        "stuff\\interactivedisplay\\shopcomputer\\icons\\computer_icons.gsc");
    NuMtlSetCurrentRenderPlane(plane);
    if (icons_scene != NULL) {
      for (i32 i = 0; g_shopIconNames[i] != NULL; i++)
        menu_data[0].icons[i] = InteractiveDisplay::GetFirstSpecialMaterial(
            icons_scene, g_shopIconNames[i]);
    }
    f4d4 = 0.0f;
    i4c8 = 0;
    f4cc = 0.0f;
    menu = menu_data;
    for (i32 j = 0; j < 6; j++)
      f4dc[j] = 1.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x00514d10
void ShopComputer::ActivateLevel(WORLDINFO_s *world) {
  if (NuStrICmp((char *)world, level_name) == 0 && i4c8++ == 0) {
    menu_data[1].Init(world, Unk004e8d00(0, world), 0);
    menu_data[2].Init(world, Unk004e8d00(1, world), 0);
    menu_data[3].Init(world, Unk004e8d00(2, world), 0);
    menu_data[4].Init(world, 0, 0);
    menu_data[5].Init(world, Unk004e8d00(4, world), 0);
    menu_data[6].Init(world, Unk004e8d00(5, world), 0);
    for (i32 i = 0; i < 6; i++) {
      for (i32 j = 0; j < Unk004e8d00(i, world); j++) {
        char name[32];
        NuSPrintf(name, "%s_%i", g_shopIconNames[i], j);
        void *icon =
            InteractiveDisplay::GetFirstSpecialMaterial(icons_scene, name);
        if (icon == NULL)
          icon = menu_data[0].icons[i];
        menu_data[i + 1].SetIcon(j, icon);
        menu_data[i + 1].ResetScroll();
      }
    }
    SCMTL_s *frame = (SCMTL_s *)GetFrameMaterial(world, g_unk009631a8);
    if (frame != NULL) {
      mtl51c->tid = frame->tid_b8;
      mtl518->tid = mtl51c->tid;
      mtl51c->v54 = frame->v54;
      mtl518->v54 = mtl51c->v54;
      mtl51c->f70 = frame->f70;
      mtl518->f70 = mtl51c->f70;
      NuMtlUpdate((numtl_s *)mtl518);
      NuMtlUpdate((numtl_s *)mtl51c);
    }
    f4d4 = 0.0f;
    i344 = 0;
    f4cc = 0.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x00515010
void ShopComputer::DumpLevel(WORLDINFO_s *world) {
  InteractiveDisplay::DumpLevel(world);
  if (NuStrICmp((char *)world, level_name) == 0) {
    if (icons_scene != NULL) {
      NuGScnRemove(icons_scene);
      icons_scene = NULL;
    }
    if (mtl518 != NULL) {
      mtl518->tid = 0;
      NuMtlUpdate((numtl_s *)mtl518);
    }
    if (mtl51c != NULL) {
      mtl51c->tid = 0;
      NuMtlUpdate((numtl_s *)mtl51c);
    }
    for (i32 i = 0; i < 9; i++) {
      mtls[i]->tid = 0;
      NuMtlUpdate((numtl_s *)mtls[i]);
    }
    i4c8 = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x005150f0
i32 ShopComputer::IsMenuChanging() {
  if (!IsInteractiveMode()) {
    return 0;
  } else if (menu == NULL) {
    return 0;
  } else if (menu->f1c < 0.001f && menu->f8 > (f64)0.999f) {
    return 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00515150
i32 ShopComputer::IsAnyMenuChanging() {
  i32 count =
      InteractiveDisplayManager::NumDisplaysOfClassRegistered("ShopComputer");
  for (i32 i = 0; i < count; i++) {
    ShopComputer *shop =
        (ShopComputer *)InteractiveDisplayManager::GetDisplayOfClass(
            "ShopComputer", i);
    if (shop != NULL && shop->IsInteractiveMode()) {
      SHOPMENU_s *menu = shop->menu;
      if (menu != NULL && (!(menu->f1c < 0.001f) || !(menu->f8 > (f64)0.999f)))
        return 1;
    }
  }
  return 0;
}

extern i32 *GetUnk009ccca8Ptr(void);
extern i32 *GetUnk009ccc48Ptr(void);

extern f32 g_unk00945d60[4];
extern f32 g_unk00945df0[4];

// FUNCTION: LEGOBATMAN 0x00515200
i32 ShopComputer::FUN_00515200(i32 a, char *s, i32 f) {
  f32 depth_f = menu ? menu->f8 : 0.0f;
  f32 alpha_f = depth_f;
  depth_f = depth;
  VuVec off;
  VuVec pos;
  char buf[0x80];
  off.x = g_unk00945d60[0] * depth_f;
  off.y = g_unk00945d60[1] * depth_f;
  off.z = depth_f * g_unk00945d60[2];
  pos.x = g_unk00945df0[0] + off.x;
  pos.y = g_unk00945df0[1] + off.y;
  pos.z = g_unk00945df0[2] + off.z;
  i32 has_a = (a != 0 && NuStrLen((char *)a) != 0) ? 1 : 0;
  i32 has_b = (s != 0 && NuStrLen(s) != 0) ? 1 : 0;
  if (has_a != 0) {
    if (has_b != 0) {
      if (f != 0) {
        NuSPrintf(buf, "%s (%s)", (char *)a, s);
      } else {
        NuSPrintf(buf, "%s", (char *)a);
        RenderText(buf, &pos.x, 0.05f, 0, 0x80, 0x80, 0x80,
                   (i32)(alpha_f * 128.0), 0, 0);
        NuSPrintf(buf, "%s", s);
        pos.y = pos.y + (f64)0.05f;
        RenderText(buf, &pos.x, 0.05f, 0, 0x80, 0x80, 0x80,
                   (i32)(alpha_f * 128.0), 0, 0);
        return 1;
      }
    } else {
      NuSPrintf(buf, "%s", (char *)a);
    }
    RenderText(buf, &pos.x, 0.05f, 0, 0x80, 0x80, 0x80, (i32)(alpha_f * 128.0),
               0, 0);
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00515540
void ShopComputer::FUN_00515540() {
  i32 a = (i32)GetUnk009ccca8Ptr();
  char *s = (char *)GetUnk009ccc48Ptr();
  if (s && NuStrLen(s)) {
    FUN_00515200(a, s, 0);
    return;
  }
  FUN_00515200(a, 0, 1);
}

// GLOBAL: LEGOBATMAN 0x00945e3c
extern f32 g_unk00945e3c;
// GLOBAL: LEGOBATMAN 0x00945d40
extern f32 g_unk00945d40[4];
// GLOBAL: LEGOBATMAN 0x00936e6c
extern char *g_unk00936e6c[5];

// FUNCTION: LEGOBATMAN 0x005155a0
void ShopComputer::FUN_005155a0(char *s, f32 *pos, f32 scale, u8 sel) {
  VuVec p;
  VuVec off;
  if (s == 0)
    return;
  union {
    u32 w;
    u8 b;
  } col;
  col.b = (u8)(i32)(*(f32 *)((char *)this + 0x434) * 128.0);
  char ch[2];
  ch[0] = 0;
  ch[1] = 0;
  i32 len = NuStrLen(s);
  u32 i = 0;
  f32 sc = (f32)(len - 1) * scale * g_unk00945e3c;
  sc = sc * 0.5;

  off.x = sc * g_unk00945d40[0];
  off.y = g_unk00945d40[1] * sc;
  off.z = sc * g_unk00945d40[2];
  p.x = pos[0] - off.x;
  p.y = pos[1] - off.y;
  p.z = pos[2] - off.z;
  if (0 < len) {
    do {
      ch[0] = s[i];
      RenderText(ch, &p.x, scale * f4dc[i], 0, 0x80, 0x80, 0x80, col.w, 0, 0);
      if (i == sel) {
        f32 ls = scale * (f64)0.6f;
        f64 d = (f64)1.1f * ls;
        VuVec label = p;
        label.y = p.y - d;
        RenderText(g_unk00936e6c[0], &label.x, ls, 0, 0x80, 0x80, 0x80, col.w,
                   0, 0);
        label.y = (f64)1.2f * ls + d + label.y;
        RenderText(g_unk00936e6c[1], &label.x, ls, 0, 0x80, 0x80, 0x80, col.w,
                   0, 0);
      }
      i++;
      p.x = p.x + scale * g_unk00945e3c;
    } while ((i32)i < len);
  }
}

extern u8 g_unk00945e40[8];

// GLOBAL: LEGOBATMAN 0x009363e0
extern i16 id_TWOFACE;
struct Unk00515dd0Col {
  u32 r, g, b;
};
// GLOBAL: LEGOBATMAN 0x0085f688
extern const Unk00515dd0Col g_unk0085f688;
struct Unk00515dd0Mtl {
  char pad0[0x54];
  Unk00515dd0Col col;
  char pad60[0x70 - 0x60];
  f32 f70;
  i16 s74;
};
struct Unk00515dd0Icon {
  char pad0[0x70];
  f32 f70;
  i16 s74;
  char pad76[0xb8 - 0x76];
  i32 fb8;
};

static __forceinline u8 Unk00515dd0Byte(f32 f) { return (u8)(i32)(f * 128.0); }

// FUNCTION: LEGOBATMAN 0x00515dd0
void ShopComputer::FUN_00515dd0() {
  char *base = (char *)this;
  Unk00515dd0Icon *icon =
      (Unk00515dd0Icon *)GetCharacterIconMaterial(WORLD, id_TWOFACE, 0);
  if (icon != 0) {
    i32 id = icon->fb8;
    if (id != (*(Unk00515dd0Mtl **)(base + 0x4f4))->s74) {
      (*(Unk00515dd0Mtl **)(base + 0x4f4))->s74 = (i16)id;
      (*(Unk00515dd0Mtl **)(base + 0x4f4))->col = g_unk0085f688;
      (*(Unk00515dd0Mtl **)(base + 0x4f4))->f70 = icon->f70;
      NuMtlUpdate((numtl_s *)(*(SCMTL_s **)(base + 0x4f4)));
    }
  }
  u8 bg = Unk00515dd0Byte(0.0f);
  RenderBackground(bg, bg, bg, 0);
  static VuVec vs(0.5f, 0.75f, depth, 1.0f);
  depth += 0.05f;
  RenderText(base + 0x4b8, &vs.x, 0.075f, 0, 0x80, 0x80, 0x80, 0x80, 0, 0);
  static VuVec vq(0.5f, 0.45f, 0.0f, 1.0f);
  i32 col =
      Unk_00512cf0(0, 0xff, 0, 0x80, *(Unk00512cf0Mtl **)(base + 0x518), 1);
  RenderSquare(vq, 0.5f, col, *(numtl_s **)(base + 0x518), depth);
  depth += 0.05f;
  col = Unk_00512cf0(0xff, 0xff, 0xff, 0x80, *(Unk00512cf0Mtl **)(base + 0x4f4),
                     1);
  RenderSquare(vq, 0.5f, col, *(numtl_s **)(base + 0x4f4), depth);
}

// FUNCTION: LEGOBATMAN 0x00513a40
void SecurityCamera::FUN_00513a40() {
  static VuVec pos[2] = {VuVec(0.35f, 0.775f, 0.0f, 1.0f),
                         VuVec(0.65f, 0.74f, 0.0f, 1.0f)};
  char *base = (char *)this;
  for (i32 k = 0; k < 2; k++) {
    void **q = &((void **)(base + 0x3dc))[k];
    if (q[-2] == 0 || q[0] == 0)
      continue;
    VuVec a = pos[k];
    a.z = depth;
    VuVec out;
    ((IDProj *)this)->Unk005c40b0(&out.x, &a.x);
    VuMtx m1;
    m1 = *(VuMtx *)&vumtx_identity;
    struct Rot {
      i32 x, y, z;
    };
    Rot rot = ((Rot *)g_unk0085f558)[k];
    rot.y += 0x8000;
    m1.SetRotXYZ(&rot.x);
    VuVec s(g_unk0085f574[k], g_unk0085f574[k], g_unk0085f574[k], 1.0f);
    VuMtx m2;
    m2 = *(VuMtx *)&vumtx_identity;
    m2.SetDiagonal(s);
    m1 = m2 * m1;
    static VuVec sc(1.0f, 1.0f, 0.1f, 1.0f);
    m2 = *(VuMtx *)&vumtx_identity;
    m2.SetDiagonal(sc);
    m1 *= m2;
    m1 *= *(VuMtx *)(base + 0x120);
    m1.SetTranslation(out);
    m1.m[15] = 1.0f;
    char *anim = base + 0x340 + k * 0x48;
    GameDrawCharacterModel((char *)q[-2], anim, (numtx_s *)m1.m, 0, 0, 0, 0,
                           *(i32 *)(*(char **)((char *)q[0] + 0x24) + 0x158),
                           q[0]);
  }
}

// FUNCTION: LEGOBATMAN 0x00515860
void ShopComputer::FUN_00515860() {
  static VuVec lo(0.275f, 0.2f, 0.0f, 0.0f);
  static VuVec hi(0.75f, 0.8f, 0.0f, 0.0f);
  VuVec d;
  f32 right = hi.x;
  d.x = right - lo.x;
  d.y = hi.y - lo.y;
  f32 step = (f32)(d.y / 6.0);
  for (i32 i = 0; i < 6; i++) {
    VuVec v40 = lo;
    v40.y += (f32)i * step;
    VuVec v30 = v40;
    v30.y = (f32)((f32)(v30.y + step) - (f64)0.01f);
    v30.x = ((f32 *)((char *)this + 0x348))[i] * d.x + v30.x;
    f32 z = depth;
    Unk005c47e0((IDVEC2_s *)&v40, (IDVEC2_s *)&v30,
                Unk_00512cf0(g_unk00945e40[7], g_unk00945e40[4],
                             g_unk00945e40[5], (u8)(g_unk00945e40[6] * f380),
                             (Unk00512cf0Mtl *)mtl384, 0),
                (numtl_s *)mtl384, z, 0);
  }
  VuVec v50 = lo;
  v50.y = (f32)((f37c + 0.5) * step + lo.y);
  v50.x = (f32)(v50.x - (f64)0.03f);
  f32 al = g_unk00945e40[2];
  RenderSolidCircle((IDVEC2_s *)&v50, 0.02f, 0x10, mtl384,
                    Unk_00512cf0(g_unk00945e40[3], g_unk00945e40[1],
                                 g_unk00945e40[0], (u8)(al * f380),
                                 (Unk00512cf0Mtl *)mtl384, 0));
}

static __forceinline f32 Unk005160a0Sin(f64 t) {
  t *= -32768.0;
  return NuSinApprox(0x4000 - (i32)t);
}

// FUNCTION: LEGOBATMAN 0x005160a0
void ShopComputer::FUN_005160a0() {
  char *base = (char *)this;
  f32 out;
  *(f32 *)(base + 0x4d8) = 0.0f;
  if (villain_mode == 0)
    return;
  if (!(f4b4 < 3.5)) {
    if (IsInteractiveMode() != 0)
      return;
    if (!(f4b0 < 2.0f))
      return;
  }
  if (f4b4 < 0.6f) {
    out = 1.0f - (Unk005160a0Sin(f4b4 / 0.6f) + 1.0) * 0.5;
  } else if (f4b4 < 2.0f) {
    f64 q = (f4b4 - 0.6f) / 1.4f;
    f32 s = NuFabs(Unk005160a0Sin(q));
    out = 1.0f - (1.0f - s);
    out = 0.5f + out * 0.5;
    if ((f32)q > 0.5f && g_unk009cf698 == 0) {
      g_unk009cf698 = 1;
      GameAudio_PlaySfx(0xc2, NuSpecialGetPos((nuhspecial_s *)(base + 0x90)), 0,
                        0);
    }
  } else {
    if (IsInteractiveMode() != 0)
      g_unk009cf698 = 0;
    out = 1.0f - (1.0f - (Unk005160a0Sin((f4b4 - 2.0) / 1.5) + 1.0) * 0.5);
  }
  if (IsInteractiveMode() == 0 && f4b0 < 2.0f) {
    if (g_unk009cf698 == 0) {
      g_unk009cf698 = 1;
      GameAudio_PlaySfx(0xc2, NuSpecialGetPos((nuhspecial_s *)(base + 0x90)), 0,
                        0);
    }
    f32 s = NuFabs(Unk005160a0Sin(f4b0 * 0.5));
    out = 1.0f - s;
    *(f32 *)(base + 0x4d8) = out;
    *(f32 *)(base + 0x334) = out;
    return;
  }
  if (IsInteractiveMode() == 0)
    g_unk009cf698 = 0;
  *(f32 *)(base + 0x4d8) = out;
  *(f32 *)(base + 0x334) = out;
}

// Stand-in for 0x00514520 (lives in unk_00514340.cpp): that TU's copy of the
// header static.
static __declspec(noinline) void Unk_00514520(f32 *dst, f32 *src) {
  dst[0] = src[0];
  dst[1] = src[1];
  dst[2] = src[2];
  dst[3] = src[3];
  dst[4] = src[4];
  dst[5] = src[5];
  dst[6] = src[6];
  dst[7] = src[7];
  dst[8] = src[8];
  dst[9] = src[9];
  dst[10] = src[10];
  dst[11] = src[11];
  dst[12] = src[12];
  dst[13] = src[13];
  dst[14] = src[14];
  dst[15] = src[15];
}

struct GAMECAMERA_s;
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
extern i32 g_unk009ccce8;
extern i32 g_unk009ccbd4;
// GLOBAL: LEGOBATMAN 0x009cd700
extern i16 g_unk009cd700;
extern char **TTab;
i32 FUN_004e8b50();
bool FUN_004e5960(void);
extern const f32 g_unk0085caec;
i32 GetUnk009ccce8();
i32 GetUnk009ccbd4();
void NuStrCat(char *dst, const char *src);

struct Unk516830Menu {
  void *icons;
  i32 count; // 0x04
  f32 f8;    // 0x08
  u8 padc[0x20 - 0xc];
  i32 i20;  // 0x20
  i32 mode; // 0x24
};
struct Unk00511b40 {
  void Update(f32 dt);
};
struct FloatAt8 {
  void SetIndex(i32 idx, i32 update_ratio);
};
struct SeekSixAt514880 {
  void Update(f32 dt);
};

// FUNCTION: LEGOBATMAN 0x005163f0
void ShopComputer::RenderWhiteNoise() const {
  if (white_noise > 0.001f)
    InteractiveDisplay::RenderWhiteNoise(white_noise);
}

// FUNCTION: LEGOBATMAN 0x00516420
void ShopComputer::parse_reversedirection(NUFPAR *fp) {
  g_unk009cf618->reverse_direction = 1;
}

// FUNCTION: LEGOBATMAN 0x00516440
void ShopComputer::parse_levelpath(NUFPAR *fp) {
  if (NuFParGetWord(fp) && NuStrLen(fp->word_buf) < 0x40)
    NuStrCpy(g_unk009cf618->level_name, fp->word_buf);
}

// FUNCTION: LEGOBATMAN 0x005164a0
void ShopComputer::parse_bgimagefilename(NUFPAR *fp) {
  if (NuFParGetWord(fp) && NuStrLen(fp->word_buf) < 0x40)
    NuStrCpy(g_unk009cf618->bg_name, fp->word_buf);
}

// FUNCTION: LEGOBATMAN 0x00516500
void ShopComputer::parse_overlayimagefilename(NUFPAR *fp) {
  if (NuFParGetWord(fp) && NuStrLen(fp->word_buf) < 0x40)
    NuStrCpy(g_unk009cf618->overlay_name, fp->word_buf);
}

// FUNCTION: LEGOBATMAN 0x00516560
void ShopComputer::parse_specialobjectname(NUFPAR *fp) {
  if (NuFParGetWord(fp) && NuStrLen(fp->word_buf) < 0x40 &&
      g_unk009cf618->transition_name[0] == 0)
    NuStrCpy(g_unk009cf618->transition_name, fp->word_buf);
}

// FUNCTION: LEGOBATMAN 0x005165c0
void ShopComputer::parse_villainmode(NUFPAR *fp) {
  g_unk009cf618->villain_mode = 1;
}

// FUNCTION: LEGOBATMAN 0x005165e0
void ShopComputer::LoadSettings(char *name) {
  NUFPAR *fp = NuFParCreate(name);
  if (fp == NULL) {
    Unk_00514330(name);
    return;
  }
  g_unk009cf618 = this;
  NuFParPushCom(fp, g_unk00945d00);
  while (NuFParGetLine(fp)) {
    if (NuFParGetWord(fp))
      NuFParInterpretWord(fp);
  }
  NuFParDestroy(fp);
  g_unk009cf618 = NULL;
}

// FUNCTION: LEGOBATMAN 0x00516690
void __fastcall Unk_00516690(f32 *m) {
  Unk_00514520(m, ((f32 *)&vumtx_identity));
}

// FUNCTION: LEGOBATMAN 0x005166a0
void ShopComputer::InitializePerm(char *name, variptr_u *buf, variptr_u *end) {
  f37c = 0.0f;
  f380 = 0.0f;
  i344 = 0;
  f4b4 = 0.0f;
  villain_mode = 0;
  f4b0 = 100.0f;
  memset(&i4b8, 0, 16);
  LoadSettings(name);
  InteractiveDisplay::InitializePerm(name, buf, end);
  mtl518 = (SCMTL_s *)DynamicMaterialManager::m_oSingleton.GetMaterial(
      "characterFrameMaterial", level_name, 2);
  mtl51c = (SCMTL_s *)DynamicMaterialManager::m_oSingleton.GetMaterial(
      "characterFrameMaterial", level_name, 4);
  for (i32 i = 0; i < 9; i++) {
    char mtl_name[32];
    NuSPrintf(mtl_name, "characterIconMaterial%i", i);
    mtls[i] = (SCMTL_s *)DynamicMaterialManager::m_oSingleton.GetMaterial(
        mtl_name, level_name, 3);
  }
  mtl384 = DynamicMaterialManager::m_oSingleton.GetMaterial(0, 0, 4);
  f4a8 = 0.5f;
  icons_scene = 0;
  menu = menu_data;
  i4c8 = 0;
}

// FUNCTION: LEGOBATMAN 0x00516830
void ShopComputer::Update(f32 dt) {
  char *base = (char *)this;
#define menus ((Unk516830Menu *)(base + 0x38c))
  FUN_005160a0();
  InteractiveDisplay::Update(dt);
  if (*(f32 *)(base + 0x338) == 0.0f)
    GameCam_Blend((GAMECAMERA_s *)GameCam, 1.5f, 0.0f, 0);
  if (IsInteractiveMode() && i344 == 0) {
    i32 hov = GetUnk009ccce8();
    if (hov >= 0) {
      i32 cnt = menus[0].count;
      *(i32 *)(base + 0x3ac) = hov;
      *(i32 *)(base + 0x3ac) = cnt - 1 < hov ? cnt - 1 : hov;
      f32 r = (f32) * (i32 *)(base + 0x3ac) / cnt;
      *(f32 *)(base + 0x3a4) = r;
      *(f32 *)(base + 0x3a0) = r;
    }
  }
  ((SeekSixAt514880 *)(base + 0x348))->Update(dt);
  i32 i378 = *(i32 *)(base + 0x378);
  f37c = SeekValF(f37c, (f32)i378, 5.0f);
  f32 t = IsInteractiveMode() ? 0.0f : 1.0f;
  f380 = SeekValF(f380, t, 5.0f);
  Unk516830Menu *m = (Unk516830Menu *)menu;
  if (IsInteractiveMode()) {
    if (((i32 (*)())FUN_004e5960)()) {
      i32 ix = GetUnk009ccce8();
      if ((Unk516830Menu *)menu != &menus[1] + ix) {
        ((Unk516830Menu *)menu)->mode = 2;
        if (!(((Unk516830Menu *)menu)->f8 > 0.001f)) {
          menu = (SHOPMENU_s *)(&menus[1] + GetUnk009ccce8());
          ((Unk516830Menu *)menu)->mode = 1;
        }
      }
    } else {
      if ((Unk516830Menu *)menu != menus) {
        ((Unk516830Menu *)menu)->mode = 2;
        if (!(((Unk516830Menu *)menu)->f8 > 0.001f)) {
          menu = (SHOPMENU_s *)menus;
          ((Unk516830Menu *)menu)->mode = 1;
        }
      } else if (!(((Unk516830Menu *)menu)->f8 > 0.001f)) {
        ((Unk516830Menu *)menu)->mode = 3;
        i32 v;
        if ((Unk516830Menu *)menu == menus)
          v = GetUnk009ccce8();
        else
          v = GetUnk009ccbd4();
        ((FloatAt8 *)menu)->SetIndex(v, 1);
      }
    }
    m = (Unk516830Menu *)menu;
    if (!(m->f8 > 0.001f)) {
      if (m->mode != 1 && m->mode != 3)
        m->mode = 1;
    }
  } else {
    ((Unk516830Menu *)menu)->mode = 4;
  }
  m = (Unk516830Menu *)menu;
  i32 sel = (m == menus) ? g_unk009ccce8 : g_unk009ccbd4;
  if (sel >= 0) {
    m->i20 = sel;
    m->i20 = m->count - 1 < sel ? m->count - 1 : sel;
  }
  ((Unk00511b40 *)menu)->Update(dt);
  f32 a = ((i32 (*)())FUN_004e5960)() ? 0.3f : 0.5f;
#ifdef LB1_GOG // GOG's steps a frame, not by dt
  f64 rate = 8.0;
#else
  f32 rate = (f32)(dt * 800.0);
#endif
  f4a8 = SeekValF(f4a8, a, rate);
  f32 w = (f32)((0.5 - f4a8) / (f64)(1.0f - 0.8f));
  f32 s = NuFabs(NuSinApprox(0x4000 - (i32)(w * -32768.0)));
  *(f32 *)(base + 0x4ac) = (f32)((2.0 - (1.0f - s)) * (f64)0.8f);
  if (villain_mode != 0) {
    *(f32 *)(base + 0x234) = 1.0f;
    if (IsInteractiveMode())
      f4b0 = 0.0f;
    else
      f4b0 = f4b0 + dt;
    if (IsInteractiveMode() && villain_mode != 0) {
      if (f4b4 == 0.0f)
        GameAudio_PlaySfx(0xc2, NuSpecialGetPos((nuhspecial_s *)(base + 0x90)),
                          0, 0);
      f4b4 = f4b4 + dt;
    } else {
      f4b4 = 0.0f;
    }
    char *str = base + 0x4b8;
    NuStrCpy(str, TTab[g_unk009cd700]);
    i32 n = (i32)(f4b4 + f4b4) % 4;
    for (i32 i = 0; i < n; i++)
      NuStrCat(str, ".");
  }
  if (((i32 (*)())FUN_004e5960)() &&
      InteractiveDisplayManager::m_oSingleton.i54 != 0) {
    f4cc = 0.0f;
    f4d4 = 0.25f;
  } else {
    f32 v = f4cc + dt;
    f4cc = v;
    f4cc = f4d4 > v ? v : f4d4;
  }
  i32 chosen = FUN_004e8b50();
  for (i32 i = 0; i < 6; i++) {
    f32 tgt = (i == chosen) ? 1.2f : 0.8f;
    f4dc[i] = SeekValF(f4dc[i], tgt, rate);
  }
  i344 = IsInteractiveMode() != 0;
#undef menus
}

extern f32 g_unk0085f678;

extern i16 g_unk009cd720;
i32 FUN_0073c990(f32 v);
void Text_MakeScore(u32 score, char *text);
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *m);
// This file's copy of the header static at 0x005145f0 (unk_00514340.cpp).
static void NuMtxMulInline(f32 *dst, f32 *a, f32 *b) {
  __declspec(align(16)) f32 t[16];
  t[0] = (a[0] * b[0]) + a[1] * b[4] + a[2] * b[8] + a[3] * b[12];
  t[1] = a[1] * b[5] + a[0] * b[1] + a[2] * b[9] + a[3] * b[13];
  t[2] = a[1] * b[6] + a[0] * b[2] + a[2] * b[10] + a[3] * b[14];
  t[3] = 0.0f;
  t[4] = a[5] * b[4] + b[0] * a[4] + a[6] * b[8] + b[12] * a[7];
  t[5] = a[5] * b[5] + a[4] * b[1] + a[6] * b[9] + b[13] * a[7];
  t[6] = a[5] * b[6] + a[4] * b[2] + a[6] * b[10] + b[14] * a[7];
  t[7] = 0.0f;
  t[8] = a[9] * b[4] + a[8] * b[0] + a[10] * b[8] + a[11] * b[12];
  t[9] = a[9] * b[5] + a[8] * b[1] + a[10] * b[9] + a[11] * b[13];
  t[10] = a[9] * b[6] + a[8] * b[2] + a[10] * b[10] + a[11] * b[14];
  t[11] = 0.0f;
  t[12] = a[13] * b[4] + a[12] * b[0] + a[14] * b[8] + a[15] * b[12];
  t[13] = a[13] * b[5] + a[12] * b[1] + a[14] * b[9] + a[15] * b[13];
  t[14] = a[13] * b[6] + a[12] * b[2] + a[14] * b[10] + a[15] * b[14];
  t[15] = 1.0f;
  NuMtxCopyInline(dst, t);
}

// FUNCTION: LEGOBATMAN 0x00516e90
void ShopComputer::FUN_00516e90(i32 score, f32 x, f32 y, f32 scale, f32 spacing,
                                f32 alpha) {
  char buf[16];
  VuVec pos;
  pos.x = x;
  pos.y = y;
  pos.z = depth;
  pos.w = 1.0f;
  f32 mod = 1.0f;
  i32 neg = score == -1;
  if (y > 0.5f && f4d4 != 0.0f) {
    mod = 1.0f - NuFabs(NuSinApprox(
                     0x4000 - (i32)((f4cc * 0.5 / f4d4 + 0.5) * -32768.0)));
    mod *= 0.5f;
    mod += 1.0f;
    scale = mod * scale;
  }
  if (neg) {
    NuStrCpy(buf, TTab[g_unk009cd720]);
  } else {
    Text_MakeScore(score, buf);
  }
  RenderText(buf, &pos.x, scale, 0, 0x80, neg ? 0 : 0x80, 0,
             (u8)(alpha * 128.0), 0, 0);
  if (!neg) {
    f32 k = (f32)NuStrLen(buf);
    f32 len = k + (1.0f - k / 9.0) * 2.0f;
    k = len * mod;
    f32 ends[2][4];
    f32 *pp = &pos.x;
    pp[0] = pp[0] - k * spacing;
    ((IDProj *)this)->Unk005c40b0(ends[0], pp);
    pp[0] = spacing * 2.0f * k + pp[0];
    ((IDProj *)this)->Unk005c40b0(ends[1], pp);
    __declspec(align(16)) numtx_s m1, m2, m3;
    NuMtxCopyInline((f32 *)&m1, (f32 *)((char *)this + 0x120));
    NuMtxCopyInline((f32 *)&m2, ((f32 *)&vumtx_identity));
    VuVec v(1.0f, 1.0f, 1.0f, 1.0f);
    v.x *= mod * (f64)0.3f * alpha;
    v.y *= mod * (f64)0.3f * alpha;
    v.z *= mod * (f64)0.3f * alpha;
    m2.m00 = v.x;
    m2.m11 = v.y;
    m2.m22 = v.z;
    m2.m33 = v.w;
    NuMtxMulInline((f32 *)&m3, (f32 *)&m2, (f32 *)&m1);
    NuMtxCopyInline((f32 *)&m1, (f32 *)&m3);
    m1.m30 = ends[0][0];
    m1.m31 = ends[0][1];
    m1.m32 = ends[0][2];
    m1.m33 = 1.0f;
    NuSpecialDrawAt(
        (nuhspecial_s *)(*(char **)((char *)WORLD + 0x2b04) + 0x9e0), &m1);
    m1.m30 = ends[1][0];
    m1.m31 = ends[1][1];
    m1.m32 = ends[1][2];
    m1.m33 = 1.0f;
    NuSpecialDrawAt(
        (nuhspecial_s *)(*(char **)((char *)WORLD + 0x2b04) + 0x9e0), &m1);
  }
}

// GLOBAL: LEGOBATMAN 0x0085caec
extern const f32 g_unk0085caec;
// GLOBAL: LEGOBATMAN 0x0085f694
extern const Unk00515dd0Col g_unk0085f694;
i32 GetUnk009ccce8(void);
char *FUN_004e8a50(i32 n);
i32 FUN_004e8d90(i32 kind, i32 idx);
i32 FUN_004ed1e0(i32 index, i32 *out);

// NuFabs with the result in a float of its own: each use keeps its own slot.
static __forceinline f32 ShopFabs(f32 f) {
  f32 rv;
  *(u32 *)&rv = *(u32 *)&f & 0x7fffffff;
  return rv;
}

// FUNCTION: LEGOBATMAN 0x00517290
void ShopComputer::FUN_00517290() {
  u32 col2;
  u32 menuIdx = GetUnk009ccce8();
  i32 flag40;
  if (IsInteractiveMode() != 0 &&
      !(menu_data[0].f1c < 0.001f && menu_data[0].f8 > 0.999f) &&
      menuIdx <= 5) {
    flag40 = 1;
  } else {
    flag40 = 0;
  }
  i32 count = menu->count;
  if (menu->f8 > 0.001f && count != 0) {
    i32 sel = menu->selected;
    if (IsInteractiveMode() != 0 && menu == &menu_data[0]) {
      char *name = FUN_004e8a50(sel);
      FUN_00515200((i32)name, 0, 1);
    }
    i32 isMenu2 = (menu == &menu_data[2]);
    i32 isMenu0 = (menu == &menu_data[0]);
    f32 off0 = sel * (0.13f / 1.8f) - (0.13f / 1.8f) * count * menu->f18;
    for (i32 i = -4; i <= 4; i++) {
      i32 j = sel + i;
      if (j >= count) {
        j -= count;
      }
      if (j < 0) {
        j += count;
      }
      if (menu == &menu_data[0] && flag40 != 0 && j == sel) {
        continue;
      }
      void *mat = 0;
      if (isMenu2 != 0) {
        i32 tmp = 0;
        i32 ch = FUN_004ed1e0(j, &tmp);
        i32 k = i + 4;
        if (k >= 9) {
          k = 9;
        }
        Unk00515dd0Icon *ic =
            (Unk00515dd0Icon *)GetCharacterIconMaterial(WORLD, ch, 0);
        if (ic == 0) {
          mat = menu_data[0].icons[1];
        } else {
          mat = mtls[k];
          ((Unk00515dd0Mtl *)mtls[k])->col =
              (tmp != 0) ? g_unk0085f688 : g_unk0085f694;
          ((Unk00515dd0Mtl *)mtls[k])->f70 = ic->f70;
          ((Unk00515dd0Mtl *)mtls[k])->s74 = (ic->s74 != 0) ? ic->s74 : ic->fb8;
          NuMtlUpdate((numtl_s *)mtls[k]);
        }
      }
      f32 x = i * (0.13f / 1.8f);
      x += off0;
      x += 0.5;
      f32 t = (x > 0.5f && j != sel) ? menu->f1c : -menu->f1c;
      t = t * 0.3f + x;
      f64 d = t - 0.5f;
      if (!(ShopFabs((f32)d) > 0.325f)) {
        VuVec pos(t, 0.5f, 0.0f, 1.0f);
        f32 e = d + 0.325f;
        e /= 0.65f;
        if (0.0 > e) {
          e = 0.0f;
        }
        if (1.0 < e) {
          e = 1.0f;
        }
        f32 sn = NuSinApprox(0x4000 - (i32)(e * -32768.0));
        f32 fade = 1.0f - ShopFabs(sn);
        u8 a = (u8)(i32)(fade * 128.0 * menu->f8);
        f32 savedDepth = depth;
        u32 col =
            Unk_00512cf0(0xff, 0xff, 0xff, a, (Unk00512cf0Mtl *)mtl518, 1);
        i32 available = 1;
        u32 kind = GetUnk009ccce8();
        u32 r = FUN_004e8d90(kind, j);
        if (isMenu0 == 0) {
          if (r == -1) {
            available = 0;
            col = Unk_00512cf0(0xff, 0, 0, a, (Unk00512cf0Mtl *)mtl518, 1);
          } else if (r > 0) {
            available = 0;
            col = Unk_00512cf0(0, 0xff, 0, a, (Unk00512cf0Mtl *)mtl518, 1);
          }
        }
        if (isMenu2 != 0 && mtl518 != 0) {
          RenderSquare(pos, menu->sizes[j] * 0.1f, col, (numtl_s *)mtl518,
                       depth);
          depth += 0.05f;
        }
        void *mat2;
        if (available != 0) {
          mat2 = (isMenu2 != 0) ? mat : menu->icons[j];
        } else {
          mat2 = (isMenu2 != 0) ? mat : menu_data[0].icons[0];
        }
        if (mat2 != 0) {
          if (isMenu2 != 0 && available == 0) {
            col2 = Unk_00512cf0(0, 0, 0, a, (Unk00512cf0Mtl *)mat2, 1);
          } else {
            col2 = Unk_00512cf0(0xff, 0xff, 0xff, a, (Unk00512cf0Mtl *)mat2, 1);
          }
          RenderSquare(pos, menu->sizes[j] * 0.1f, col2, (numtl_s *)mat2,
                       depth);
        }
        if (available == 0 && menu != &menu_data[0] && isMenu2 == 0 &&
            mtl51c != 0) {
          depth += 0.05f;
          RenderSquare(pos, menu->sizes[j] * (0.05f * 2.25), col,
                       (numtl_s *)mtl51c, depth);
        }
        depth = savedDepth;
      }
    }
  }
  char *icn = (char *)menu_data[0].icons[menuIdx];
  if (flag40 != 0 && icn != 0) {
    VuVec pos(0.5f, f4a8, 0.0f, 1.0f);
    u32 col = Unk_00512cf0(0xff, 0xff, 0xff, 0x7f, (Unk00512cf0Mtl *)icn, 0);
    RenderSquare(pos, *(f32 *)(((char *)this) + 0x4ac) * 0.1f, col,
                 (numtl_s *)icn, depth);
  }
}

i32 *GetUnk00943d74Ptr();

// FUNCTION: LEGOBATMAN 0x00517ba0
void ShopComputer::FUN_00517ba0() {
  FUN_00516e90(*(i32 *)((char *)Game_ + 0x7bd0), 0.5f, 0.14f, 0.6f * 0.1f,
               0.008f, 1.0f);
}

// FUNCTION: LEGOBATMAN 0x00517c00
void ShopComputer::FUN_00517c00() {
  if (menu == &menu_data[4]) {
    f32 depth_f = depth;
    VuVec off;
    VuVec pos;
    off.x = g_unk00945d60[0] * depth_f;
    off.y = g_unk00945d60[1] * depth_f;
    off.z = depth_f * g_unk00945d60[2];
    pos.x = g_unk00945df0[0] + off.x;
    pos.y = g_unk00945df0[1] + off.y;
    pos.z = g_unk00945df0[2] + off.z;
    FUN_005155a0((char *)GetUnk00943d74Ptr(), &pos.x, 0.1f, FUN_004e8b50());
  }
}

struct Unk517cd0Menu {
  char pad0[8];
  f32 f8;
};
struct Unk517cd0 {
  char pad0[0x4a4];
  Unk517cd0Menu *menu;
  void FUN_00517cd0(void *arg);
};

// FUNCTION: LEGOBATMAN 0x00517cd0
void Unk517cd0::FUN_00517cd0(void *arg) {
  f32 v = menu ? menu->f8 : 0.0f;
  if (arg)
    ((ShopComputer *)this)
        ->FUN_00516e90((i32)arg, 0.5f, 0.85f, 0.06000000238418579f, 0.008f, v);
}

struct Unk517d90 {
  char pad0[0x22c];
  f32 f22c;
  char pad230[0x4a4 - 0x230];
  Unk517cd0Menu *menu;
  void FUN_00517d90();
  void FUN_00517d40();
};
extern char **TTab;
i32 *GetUnk009ccca8Ptr(void);
i32 *GetUnk009ccc48Ptr(void);
i32 GetUnk009ccd48(void);

// FUNCTION: LEGOBATMAN 0x00517d40
void Unk517d90::FUN_00517d40() {
  i32 a = (i32)GetUnk009ccca8Ptr();
  char *b = (char *)GetUnk009ccc48Ptr();
  if (GetUnk009ccd48() < 0 ||
      ((ShopComputer *)this)->FUN_00515200(a, b, 1) != 0)
    ((Unk517cd0 *)this)->FUN_00517cd0((void *)GetUnk009ccd48());
}

// FUNCTION: LEGOBATMAN 0x00517d90
void Unk517d90::FUN_00517d90() {
  if (hintsys.active_hint != 0 && hintsys.active_hint->id >= 0) {
    VuVec v;
    v.x = 0.5f;
    v.y = 0.75f;
    v.z = 0.0f;
    v.w = 1.0f;
    f22c = (f32)(f22c + (f64)0.05f);
    i32 alpha;
    *(u8 *)&alpha = menu ? (u8)(i32)(menu->f8 * 128.0) : 0;
    i32 r = ((InteractiveDisplay *)this)
                ->RenderText(TTab[hintsys.active_hint->id], &v.x, 0.036000002f,
                             0, 0x80, 0x80, 0x80, alpha, 0x38, 1);
    v.y = v.y - (f32)r * 0.018000001087784767;
    ((InteractiveDisplay *)this)
        ->RenderText(TTab[hintsys.active_hint->id], &v.x, 0.036000002f, 0, 0x80,
                     0x80, 0x80, alpha, 0x38, 0);
  } else {
    i32 a = (i32)GetUnk009ccca8Ptr();
    char *b = (char *)GetUnk009ccc48Ptr();
    i32 c = GetUnk009ccd48();
    if (c < 0 || ((ShopComputer *)this)->FUN_00515200(a, b, 1) != 0)
      ((Unk517cd0 *)this)->FUN_00517cd0((void *)GetUnk009ccd48());
  }
}

// GLOBAL: LEGOBATMAN 0x0085f724
extern const f32 g_unk0085f724;
// GLOBAL: LEGOBATMAN 0x0085caec
extern const f32 g_unk0085caec;

// FUNCTION: LEGOBATMAN 0x00517f60
void ShopComputer::Render() {
  char *base = (char *)this;
  depth = 0.0f;
  if (villain_mode != 0) {
    if (IsInteractiveMode() != 0 && f4b4 < 2.0f && f4b4 > 0.6f) {
      FUN_00515dd0();
      goto tail;
    }
    if (villain_mode != 0 && (IsInteractiveMode() == 0 || !(f4b4 > 2.0f)) &&
        (IsInteractiveMode() != 0 || !(f4b0 < 1.0f)))
      goto tail;
  }
  RenderBackground(0x80, 0x80, 0x80, 0);
  depth = 0.1f;
  FUN_00517290();
  FUN_00516e90(*(i32 *)((char *)Game_ + 0x7bd0), 0.5f, 0.14f, 0.060000002f,
               0.008f, 1.0f);
  if (((i32 (*)())FUN_004e5960)() != 0 &&
      *(void **)(base + 0x4a4) != base + 0x38c) {
    switch (GetUnk009ccce8()) {
    case 0:
      ((Unk517d90 *)this)->FUN_00517d90();
      break;
    case 3:
      FUN_00517c00();
      break;
    case 4:
      FUN_00515540();
      break;
    case 1:
    case 2:
    case 5:
      ((Unk517d90 *)this)->FUN_00517d40();
    }
  }
  if (villain_mode == 0) {
    u8 a = (u8)(i32)(f380 * 128.0);
    if (a > 0) {
      depth += 0.05f;
      FUN_00515860();
    }
  }
tail:
  depth += 0.05f;
  if (white_noise > 0.001f)
    InteractiveDisplay::RenderWhiteNoise(white_noise);
  depth += 0.05f;
  RenderInterlacePattern();
  depth += 0.05f;
  RenderStrobePattern();
  depth += 0.05f;
  RenderOverlay();
}
void LC_BL_mipmapmode(NUFPAR *parser);
void LC_BL_fix_strobing_anims(NUFPAR *parser);
void LC_BL_max_ter_groups(NUFPAR *parser);
void LC_BL_max_ter_platforms(NUFPAR *parser);
void LC_AL_backr(NUFPAR *parser);
void LC_AL_backg(NUFPAR *parser);
void LC_AL_backb(NUFPAR *parser);
void LC_AL_backr_top(NUFPAR *parser);
void LC_AL_backg_top(NUFPAR *parser);
void LC_AL_backb_top(NUFPAR *parser);
void LC_AL_backr_bottom(NUFPAR *parser);
void LC_AL_backg_bottom(NUFPAR *parser);
void LC_AL_backb_bottom(NUFPAR *parser);
void LC_AL_farclip_hack(NUFPAR *parser);
void LC_AL_farclip(NUFPAR *parser);
void LC_AL_nearclip(NUFPAR *parser);
void LC_AL_hover_height(NUFPAR *parser);
void LC_AL_blobshadow_alpha(NUFPAR *parser);
void LC_AL_blobshadow_fadenear(NUFPAR *parser);
void LC_AL_blobshadow_fadefar(NUFPAR *parser);
void LC_AL_reflect_range(NUFPAR *parser);
void LC_AL_reflect_y(NUFPAR *parser);
void LC_AL_metal(NUFPAR *parser);
void LC_AL_in_space(NUFPAR *parser);
void LC_AL_override_nopickupgravity(NUFPAR *parser);
void LC_AL_hidden_icons(NUFPAR *parser);
void LC_AL_underwater_hidden_icons(NUFPAR *parser);
void LC_AL_pickups_to_panel(NUFPAR *parser);
void LC_AL_forget_takeovers(NUFPAR *parser);
void LC_AL_narrow_socks(NUFPAR *parser);
void LC_AL_camera_rain(NUFPAR *parser);
void LC_AL_terrain_rain(NUFPAR *parser);
void LC_AL_double_score(NUFPAR *parser);
void LC_AL_flat_terrain(NUFPAR *parser);
void LC_AL_cam_tilt(NUFPAR *parser);
void LC_AL_raycaststep(NUFPAR *parser);
void LC_AL_plat_scan_dist(NUFPAR *parser);
void LC_AL_waterripple_startcol_r(NUFPAR *parser);
void LC_AL_waterripple_startcol_g(NUFPAR *parser);
void LC_AL_waterripple_startcol_b(NUFPAR *parser);
void LC_AL_waterripple_startcol_a(NUFPAR *parser);
void LC_AL_waterripple_endcol_r(NUFPAR *parser);
void LC_AL_waterripple_endcol_g(NUFPAR *parser);
void LC_AL_waterripple_endcol_b(NUFPAR *parser);
void LC_AL_waterripple_endcol_a(NUFPAR *parser);
void LC_AL_waterripple_life(NUFPAR *parser);
void LC_AL_cam_pullback_dist(NUFPAR *parser);
void LC_AL_cam_lateral_dist(NUFPAR *parser);
void LC_AL_cam_look_rot_mul(NUFPAR *parser);
void LC_AL_cam_look_rot_mul_x(NUFPAR *parser);
void LC_AL_cam_look_rot_mul_y(NUFPAR *parser);
void LC_AL_campos_seek(NUFPAR *parser);
void LC_AL_camang_seek(NUFPAR *parser);
void LC_AL_shadowtype(NUFPAR *parser);
void LC_AL_music(NUFPAR *parser);
void LC_AL_music_other(NUFPAR *parser);
void LC_AL_sfx_ambient(NUFPAR *parser);
void LC_AL_conveyor(NUFPAR *fp);
void LC_AL_char_clip_dist(NUFPAR *parser);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_levels_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
  v[2] = NuFabs(a);
  v[5] = NuFsign(a);
  NuVec4Copy(v + 4, v);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_00512800(f32 *v, i32 i) {
  NuMtxSetTransInline(v + 16, v);
}

extern nufpcomjmp_s LevelConfig_AfterLoad_GenericKeywords[59];

extern nufpcomjmp_s LevelConfig_BeforeLoad_GenericKeywords[5];

// GLOBAL: LEGOBATMAN 0x00945d00
extern nufpcomjmp_s g_unk00945d00[7];

// The level globals and reset/update callbacks of the named levels.
struct GravityLevel;
struct Unk005014a0World;
struct Unk4208f0Level;
struct Unk5073f0Sfx;
struct Unk5081e0World;
struct WORLDINFO_s;
struct World00501100;
extern i32 g_unk009ca7bc;
extern i32 g_unk009ca7c0;
// GLOBAL: LEGOBATMAN 0x009ca7d8
extern LEVELDATA *g_unk009ca7d8;
extern i32 g_unk009ca7dc;
// GLOBAL: LEGOBATMAN 0x009ca7e0
extern LEVELDATA *g_unk009ca7e0;
// GLOBAL: LEGOBATMAN 0x009ca7e4
extern LEVELDATA *g_unk009ca7e4;
// GLOBAL: LEGOBATMAN 0x009ca7e8
extern LEVELDATA *g_unk009ca7e8;
extern LEVELDATA_s *g_unk009ca7c4;
// GLOBAL: LEGOBATMAN 0x009ca7c8
extern LEVELDATA *g_unk009ca7c8;
extern LEVELDATA_s *g_unk009ca7cc;
// GLOBAL: LEGOBATMAN 0x009ca7d0
extern LEVELDATA *g_unk009ca7d0;
// GLOBAL: LEGOBATMAN 0x009ca7d4
extern LEVELDATA *g_unk009ca7d4;
// GLOBAL: LEGOBATMAN 0x009ca7ec
extern LEVELDATA *g_unk009ca7ec;
extern void *g_unk009ca7f0;
extern void *g_unk009ca7f4;
extern char *g_unk009ca7f8;
// GLOBAL: LEGOBATMAN 0x009ca7fc
extern LEVELDATA *g_unk009ca7fc;
// GLOBAL: LEGOBATMAN 0x009ca800
extern LEVELDATA *g_unk009ca800;
extern Unk5073f0Sfx *g_unk009ca804;
extern Unk5073f0Sfx *g_unk009ca808;
extern i32 g_unk009ca814;
extern GravityLevel *g_unk009ca810;
extern GravityLevel *g_unk009ca80c;
extern i32 g_unk009ca854;
// GLOBAL: LEGOBATMAN 0x009ca850
extern LEVELDATA *g_unk009ca850;
// GLOBAL: LEGOBATMAN 0x009ca858
extern LEVELDATA *g_unk009ca858;
// GLOBAL: LEGOBATMAN 0x009ca844
extern LEVELDATA *g_unk009ca844;
// GLOBAL: LEGOBATMAN 0x009ca848
extern LEVELDATA *g_unk009ca848;
extern LEVELDATA_s *g_unk009ca84c;
extern GravityLevel *g_unk009ca85c;
extern GravityLevel *g_unk009ca860;
extern GravityLevel *g_unk009ca864;
extern void *g_unk009ca874;
extern GravityLevel *g_unk009ca878;
extern i32 g_unk009ca868;
// GLOBAL: LEGOBATMAN 0x009ca86c
extern LEVELDATA *g_unk009ca86c;
extern Unk4208f0Level *g_unk009ca870;
// GLOBAL: LEGOBATMAN 0x009ca87c
extern LEVELDATA *g_unk009ca87c;
extern i32 g_unk009ca894;
// GLOBAL: LEGOBATMAN 0x009ca898
extern LEVELDATA *g_unk009ca898;
// GLOBAL: LEGOBATMAN 0x009ca89c
extern LEVELDATA *g_unk009ca89c;
extern void *g_unk009ca8a0;
extern char *g_unk009ca88c;
extern void *g_unk009ca890;
// GLOBAL: LEGOBATMAN 0x009ca82c
extern LEVELDATA *g_unk009ca82c;
extern Unk5073f0Sfx *g_unk009ca830;
extern Unk5073f0Sfx *g_unk009ca834;
// GLOBAL: LEGOBATMAN 0x009ca824
extern LEVELDATA *g_unk009ca824;
extern char *g_unk009ca828;
// GLOBAL: LEGOBATMAN 0x009ca818
extern LEVELDATA *g_unk009ca818;
extern char *g_unk009ca81c;
// GLOBAL: LEGOBATMAN 0x009ca820
extern LEVELDATA *g_unk009ca820;
extern LEVELDATA_s *g_unk009ca838;
// GLOBAL: LEGOBATMAN 0x009ca83c
extern LEVELDATA *g_unk009ca83c;
extern char *g_unk009ca840;
extern char *g_unk009ca880;
// GLOBAL: LEGOBATMAN 0x009ca884
extern LEVELDATA *g_unk009ca884;
// GLOBAL: LEGOBATMAN 0x009ca888
extern LEVELDATA *g_unk009ca888;
extern char *g_unk009ca8a4;
extern i32 g_unk009ca8a8;
// GLOBAL: LEGOBATMAN 0x009ca8ac
extern LEVELDATA *g_unk009ca8ac;
// GLOBAL: LEGOBATMAN 0x009ca8b0
extern LEVELDATA *g_unk009ca8b0;
// GLOBAL: LEGOBATMAN 0x009ca8b4
extern LEVELDATA *g_unk009ca8b4;
extern i32 g_unk009ca8b8;
// GLOBAL: LEGOBATMAN 0x009ca8bc
extern LEVELDATA *g_unk009ca8bc;
extern u32 g_unk009ca8c0;
extern LEVELDATA_s *g_unk009ca8c4;
// GLOBAL: LEGOBATMAN 0x009ca8c8
extern LEVELDATA *g_unk009ca8c8;
extern void *g_unk009ca8cc;
void Unk_005073b0(void);
void TheHarbourC_Reset(WORLDINFO_s *world);
void FUN_00507330(void);
void ChemicalWorks_A_Reset(WORLDINFO_s *world_);
void ChemicalWorks_A_Update(WORLDINFO_s *world_);
void FUN_0050dca0(i32 unused);
void Unk_0050dcc0(void);
void ChemicalWorks_C_Reset(WORLDINFO_s *world);
void ChemicalWorks_C_Update(WORLDINFO_s *world);
void Unk_0050e990(void);
void RooftopFlight_A_Reset(WORLDINFO_s *world_);
void RooftopFlight_A_Update(WORLDINFO_s *world);
void Unk_0050f170(void);
void RooftopFlight_B_Reset(WORLDINFO_s *world_);
void RooftopFlight_B_Update(WORLDINFO_s *world);
void Unk_0050f970(void);
void RooftopFlight_C_Reset(WORLDINFO_s *world_);
void RooftopFlight_C_Update(WORLDINFO_s *world);
void SlumsB_Init(WORLDINFO_s *world_);
void SlumsB_Reset(WORLDINFO_s *world_);
void FUN_0050cc30(WORLDINFO_s *world_);
void FUN_0050d330(void);
void SlumsD_Update(WORLDINFO_s *world_);
void Cathedral_A_Reset(WORLDINFO_s *world);
void Cathedral_A_Draw(WORLDINFO_s *world);
void Unk_00501b70(void);
void Cathedral_C_Reset(WORLDINFO_s *world);
void EvilDocks_C_Reset(WORLDINFO_s *world);
void EvilDocks_C_AlwaysUpdate(WORLDINFO_s *world);
void EvilHarbourA_Reset(WORLDINFO_s *world);
void EvilHarbourA_Update(WORLDINFO_s *world);
void EvilHarbourA_End(WORLDINFO_s *world);
void EvilHarbourB_Reset(WORLDINFO_s *world);
void EvilHarbourB_Update(WORLDINFO_s *world);
void EvilHarbourB_End(void *);
void EvilHarbourC_Reset(WORLDINFO_s *world);
void EvilHarbourC_Update(Unk5081e0World *world);
void EvilHarbourC_End(void *);
void NastySewersA_Reset(WORLDINFO_s *world);
void fairgroundBad_a_Init(WORLDINFO_s *world);
void FUN_00511870(WORLDINFO_s *world);
void Unk_00511a10(void);
void Flight_A_Init(struct FLIGHTWORLD_s *world);
void Flight_A_Reset(struct FLIGHTWORLD_s *world);
void Flight_A_Update(struct FLIGHTWORLD_s *world);
void Flight_B_Init(struct FLIGHTWORLD_s *world);
void Flight_B_Reset(struct FLIGHTWORLD_s *world);
void Flight_B_Update(struct FLIGHTWORLD_s *world);
void Flight_C_Init(struct FLIGHTWORLD_s *world);
void Flight_C_Reset(struct FLIGHTWORLD_s *world);
void Flight_C_Update(struct FLIGHTWORLD_s *world);
void FUN_00501100(World00501100 *world);
void FUN_00501270(void);
void FUN_00501370(void);
void Unk_005014a0(Unk005014a0World *world);

// GLOBAL: LEGOBATMAN 0x0085e144
extern const f32 g_unk0085e144[4];
// GLOBAL: LEGOBATMAN 0x0085f558
extern const i32 g_unk0085f558[6];
// GLOBAL: LEGOBATMAN 0x0085f574
extern const f32 g_unk0085f574[2];
// GLOBAL: LEGOBATMAN 0x0085f688
extern const Unk00515dd0Col g_unk0085f688;
// GLOBAL: LEGOBATMAN 0x0085f694
extern const Unk00515dd0Col g_unk0085f694;
// GLOBAL: LEGOBATMAN 0x009454f8
extern f32 g_unk009454f8;
// GLOBAL: LEGOBATMAN 0x009454fc
extern nuvec_s g_unk009454fc;
// GLOBAL: LEGOBATMAN 0x00945508
extern f32 g_unk00945508;
// GLOBAL: LEGOBATMAN 0x0094550c
extern f32 g_unk0094550c;
// GLOBAL: LEGOBATMAN 0x009455e4
extern i32 g_unk009455e4;
// GLOBAL: LEGOBATMAN 0x009455e8
extern f32 g_unk009455e8;
// GLOBAL: LEGOBATMAN 0x009455ec
extern f32 g_unk009455ec;
// GLOBAL: LEGOBATMAN 0x009455f0
extern f32 g_unk009455f0;
// GLOBAL: LEGOBATMAN 0x009455f4
extern f32 g_unk009455f4;
// GLOBAL: LEGOBATMAN 0x009455fc
extern nuvec_s g_unk009455fc;
// GLOBAL: LEGOBATMAN 0x00945614
extern nuvec_s g_unk00945614;
// GLOBAL: LEGOBATMAN 0x00945624
extern f32 g_unk00945624;
// GLOBAL: LEGOBATMAN 0x0094562c
extern f32 g_unk0094562c;
// GLOBAL: LEGOBATMAN 0x009456d0
extern f32 g_unk009456d0;
// GLOBAL: LEGOBATMAN 0x009456d4
extern f32 g_unk009456d4;
// GLOBAL: LEGOBATMAN 0x009456d8
extern f32 g_unk009456d8;
// GLOBAL: LEGOBATMAN 0x00945714
extern f32 g_unk00945714;
// GLOBAL: LEGOBATMAN 0x00945734
extern f32 g_unk00945734;
// GLOBAL: LEGOBATMAN 0x00945738
extern f32 g_unk00945738;
// GLOBAL: LEGOBATMAN 0x0094573c
extern f32 g_unk0094573c;
// GLOBAL: LEGOBATMAN 0x0094574c
extern NUVEC g_unk0094574c;
// GLOBAL: LEGOBATMAN 0x00945ca0
extern f32 g_unk00945ca0[4];
// GLOBAL: LEGOBATMAN 0x00945ce4
extern char *g_shopIconNames[7];
// GLOBAL: LEGOBATMAN 0x00945d00
extern nufpcomjmp_s g_unk00945d00[7];
// GLOBAL: LEGOBATMAN 0x00945d40
extern f32 g_unk00945d40[4];
// GLOBAL: LEGOBATMAN 0x00945d60
extern f32 g_unk00945d60[4];
// GLOBAL: LEGOBATMAN 0x00945df0
extern f32 g_unk00945df0[4];
// GLOBAL: LEGOBATMAN 0x00945e3c
extern f32 g_unk00945e3c;
// GLOBAL: LEGOBATMAN 0x00945e40
extern u8 g_unk00945e40[8];
// GLOBAL: LEGOBATMAN 0x009ce7a4
extern nuhspecial_s g_unk009ce7a4;
// GLOBAL: LEGOBATMAN 0x009ce7b8
extern nuhspecial_s g_unk009ce7b8;
// GLOBAL: LEGOBATMAN 0x009ce7c4
extern nuhspecial_s g_unk009ce7c4;
// GLOBAL: LEGOBATMAN 0x009ce7d0
extern i32 g_unk009ce7d0;
// GLOBAL: LEGOBATMAN 0x009ce7d4
extern i32 g_unk009ce7d4;
// GLOBAL: LEGOBATMAN 0x009ce7d8
extern i32 g_unk009ce7d8;
// GLOBAL: LEGOBATMAN 0x009ce7dc
extern i32 g_unk009ce7dc;
// GLOBAL: LEGOBATMAN 0x009ce7f0
extern nuvec_s g_unk009ce7f0;
// GLOBAL: LEGOBATMAN 0x009ce808
extern nuvec_s g_unk009ce808;
// GLOBAL: LEGOBATMAN 0x009ce854
extern f32 g_unk009ce854;
// GLOBAL: LEGOBATMAN 0x009ce858
extern GameObject_s *g_unk009ce858;
// GLOBAL: LEGOBATMAN 0x009ce864
extern nuvec_s g_unk009ce864;
// GLOBAL: LEGOBATMAN 0x009ce870
extern Unk505b70Entry g_unk009ce870[10];
// GLOBAL: LEGOBATMAN 0x009ce8c0
extern GIZAIMESSAGE_s *g_unk009ce8c0;
// GLOBAL: LEGOBATMAN 0x009ce8c4
extern nuhspecial_s g_unk009ce8c4;
// GLOBAL: LEGOBATMAN 0x009ce8d0
extern f32 g_unk009ce8d0;
// GLOBAL: LEGOBATMAN 0x009ce8e0
extern nuvec_s g_unk009ce8e0;
// GLOBAL: LEGOBATMAN 0x009ce8f0
extern i32 g_unk009ce8f0;
// GLOBAL: LEGOBATMAN 0x009ce8f8
extern nuhspecial_s g_unk009ce8f8;
// GLOBAL: LEGOBATMAN 0x009ce904
extern f32 g_unk009ce904;
// GLOBAL: LEGOBATMAN 0x009ce908
extern nuhspecial_s g_unk009ce908;
// GLOBAL: LEGOBATMAN 0x009ce914
extern nuhspecial_s g_unk009ce914;
// GLOBAL: LEGOBATMAN 0x009ce920
extern numtx_s g_unk009ce920;
// GLOBAL: LEGOBATMAN 0x009ce960
extern nuhspecial_s g_unk009ce960;
// GLOBAL: LEGOBATMAN 0x009ce96c
extern nuvec_s g_unk009ce96c;
// GLOBAL: LEGOBATMAN 0x009ce978
extern nuvec_s g_unk009ce978;
// GLOBAL: LEGOBATMAN 0x009ce984
extern GIZAIMESSAGE_s *g_unk009ce984;
// GLOBAL: LEGOBATMAN 0x009ce988
extern void *g_unk009ce988;
// GLOBAL: LEGOBATMAN 0x009ce994
extern nuhspecial_s g_unk009ce994;
// GLOBAL: LEGOBATMAN 0x009ce9a0
extern numtx_s g_unk009ce9a0;
// GLOBAL: LEGOBATMAN 0x009ce9e0
extern nuhspecial_s g_unk009ce9e0;
// GLOBAL: LEGOBATMAN 0x009cea00
extern i32 g_unk009cea00;
// GLOBAL: LEGOBATMAN 0x009ceacc
extern TRENCHRUN_s trenchrun;
// GLOBAL: LEGOBATMAN 0x009ceaec
extern Unk0050b6a0Obj *g_unk009ceaec;
// GLOBAL: LEGOBATMAN 0x009ceb7c
extern i32 g_unk507d70_boss_state;
// GLOBAL: LEGOBATMAN 0x009ceb80
extern AIAREA_s *g_unk507d70_boss_area;
// GLOBAL: LEGOBATMAN 0x009ceb84
extern GIZAIMESSAGE_s *g_unk507d70_attack_message;
// GLOBAL: LEGOBATMAN 0x009cec00
extern EvilArcticCState g_unk009cec00;
// GLOBAL: LEGOBATMAN 0x009cec78
extern Unk0050b6a0Obj *g_unk009cec78;
// GLOBAL: LEGOBATMAN 0x009cec80
extern f32 g_unk009cec80;
// GLOBAL: LEGOBATMAN 0x009ced8c
extern Unk510a90S g_unk009ced8c;
// GLOBAL: LEGOBATMAN 0x009cedb4
extern i32 g_unk009cedb4;
// GLOBAL: LEGOBATMAN 0x009cedb8
extern i32 g_9cedb8;
// GLOBAL: LEGOBATMAN 0x009cede8
extern Unk510a90S g_unk009cede8;
// GLOBAL: LEGOBATMAN 0x009cef4c
extern const char *g_unk009cef4c;
// GLOBAL: LEGOBATMAN 0x009cef50
extern nuvec_s *g_unk009cef50;
// GLOBAL: LEGOBATMAN 0x009cef54
extern f32 g_unk009cef54;
// GLOBAL: LEGOBATMAN 0x009cef58
extern View_00510220 *g_unk009cef58;
// GLOBAL: LEGOBATMAN 0x009cef5c
extern GIZAIMESSAGE_s *g_unk009cef5c;
// GLOBAL: LEGOBATMAN 0x009cef78
extern nugscn_s *g_unk009cef78;
// GLOBAL: LEGOBATMAN 0x009cefb8
extern Unk5103a0Obj *g_unk009cefb8;
// GLOBAL: LEGOBATMAN 0x009cefbc
extern Unk510a90S g_unk009cefbc;
// GLOBAL: LEGOBATMAN 0x009cefe4
extern nuvec_s g_unk009cefe4;
// GLOBAL: LEGOBATMAN 0x009ceff0
extern f32 g_unk009ceff0;
// GLOBAL: LEGOBATMAN 0x009ceff5
extern char g_unk009ceff5;
// GLOBAL: LEGOBATMAN 0x009cf3ec
extern void *g_9cf3ec[3];
// GLOBAL: LEGOBATMAN 0x009cf3f8
extern i16 g_unk009cf3f8;
// GLOBAL: LEGOBATMAN 0x009cf3fa
extern i16 g_unk009cf3fa;
// GLOBAL: LEGOBATMAN 0x009cf3fc
extern i16 g_unk009cf3fc;
// GLOBAL: LEGOBATMAN 0x009cf3fe
extern i16 g_unk009cf3fe;
// GLOBAL: LEGOBATMAN 0x009cf400
extern i16 g_unk009cf400;
// GLOBAL: LEGOBATMAN 0x009cf402
extern i16 g_unk009cf402;
// GLOBAL: LEGOBATMAN 0x009cf404
extern char g_unk009cf404;
// GLOBAL: LEGOBATMAN 0x009cf570
extern i32 g_unk009cf570;
// GLOBAL: LEGOBATMAN 0x009cf574
extern i32 g_unk009cf574;
// GLOBAL: LEGOBATMAN 0x009cf578
extern i32 g_unk009cf578[2];
// GLOBAL: LEGOBATMAN 0x009cf618
extern ShopComputer *g_unk009cf618;
// GLOBAL: LEGOBATMAN 0x009cf698
extern i32 g_unk009cf698;

// GLOBAL: LEGOBATMAN 0x0085e144
extern const f32 g_unk0085e144[4] = {50.0f, 0.0f, 0.0f, 50.0f};
// GLOBAL: LEGOBATMAN 0x0085f558
extern const i32 g_unk0085f558[6] = {0, 26000, 0, 0, 43000};
// GLOBAL: LEGOBATMAN 0x0085f574
extern const f32 g_unk0085f574[2] = {0.75f, 0.65f};
// GLOBAL: LEGOBATMAN 0x0085f688
extern const Unk00515dd0Col g_unk0085f688 = {0x3f000000, 0x3f000000,
                                             0x3f000000};
// GLOBAL: LEGOBATMAN 0x0085f694
extern const Unk00515dd0Col g_unk0085f694 = {0};
// GLOBAL: LEGOBATMAN 0x009454f8
f32 g_unk009454f8 = 1.0f;
// GLOBAL: LEGOBATMAN 0x009454fc
nuvec_s g_unk009454fc = {0.0f, -1.0f, 2.0f};
// GLOBAL: LEGOBATMAN 0x00945508
f32 g_unk00945508 = 0.5f;
// GLOBAL: LEGOBATMAN 0x0094550c
f32 g_unk0094550c = 0.2f;
// GLOBAL: LEGOBATMAN 0x009455e4
i32 g_unk009455e4 = 6;
// GLOBAL: LEGOBATMAN 0x009455e8
f32 g_unk009455e8 = 0.5f;
// GLOBAL: LEGOBATMAN 0x009455ec
f32 g_unk009455ec = 0.35f;
// GLOBAL: LEGOBATMAN 0x009455f0
f32 g_unk009455f0 = 3.5f;
// GLOBAL: LEGOBATMAN 0x009455f4
f32 g_unk009455f4 = 7.0f;
// GLOBAL: LEGOBATMAN 0x009455fc
nuvec_s g_unk009455fc = {15.26f, 6.0f, 0.0f};
// GLOBAL: LEGOBATMAN 0x00945614
nuvec_s g_unk00945614 = {5.0f, 5.0f, 5.0f};
// GLOBAL: LEGOBATMAN 0x00945624
f32 g_unk00945624 = 32.0f;
// GLOBAL: LEGOBATMAN 0x0094562c
f32 g_unk0094562c = 0.2f;
// GLOBAL: LEGOBATMAN 0x009456d0
f32 g_unk009456d0 = 1.44f;
// GLOBAL: LEGOBATMAN 0x009456d4
f32 g_unk009456d4 = 2.1f;
// GLOBAL: LEGOBATMAN 0x009456d8
f32 g_unk009456d8 = 0.36f;
// GLOBAL: LEGOBATMAN 0x00945714
f32 g_unk00945714 = 3.925f;
// GLOBAL: LEGOBATMAN 0x00945734
f32 g_unk00945734 = -102.19f;
// GLOBAL: LEGOBATMAN 0x00945738
f32 g_unk00945738 = 7.0f;
// GLOBAL: LEGOBATMAN 0x0094573c
f32 g_unk0094573c = 26.65f;
// GLOBAL: LEGOBATMAN 0x0094574c
NUVEC g_unk0094574c = {1.0f, 1.0f, 1.0f};
// GLOBAL: LEGOBATMAN 0x00945ca0
f32 g_unk00945ca0[4] = {1.0f, 1.0f, 0.0f, 1.0f};
// GLOBAL: LEGOBATMAN 0x00945ce4
char *g_shopIconNames[7] = {"hints_icon", "characters_icon", "extras_icon",
                            "code_icon",  "clips_icon",      "suits_icon"};
// GLOBAL: LEGOBATMAN 0x00945d00
nufpcomjmp_s g_unk00945d00[7] = {
    {"levelpath", ShopComputer::parse_levelpath},
    {"specialobjectname", ShopComputer::parse_specialobjectname},
    {"bgimagefilename", ShopComputer::parse_bgimagefilename},
    {"overlayimagefilename", ShopComputer::parse_overlayimagefilename},
    {"reversedirection", ShopComputer::parse_reversedirection},
    {"villainmode", ShopComputer::parse_villainmode},
    {0, 0}};
// GLOBAL: LEGOBATMAN 0x00945d40
f32 g_unk00945d40[4] = {1.0f, 0.0f, 0.0f, 1.0f};
// GLOBAL: LEGOBATMAN 0x00945d60
f32 g_unk00945d60[4] = {0.0f, 0.0f, 1.0f, 1.0f};
// GLOBAL: LEGOBATMAN 0x00945df0
f32 g_unk00945df0[4] = {0.5f, 0.725f, 0.0f, 1.0f};
// GLOBAL: LEGOBATMAN 0x00945e3c
f32 g_unk00945e3c = 0.4f;
// GLOBAL: LEGOBATMAN 0x00945e40
u8 g_unk00945e40[8] = {32, 128, 64, 32, 95, 128, 75, 95};
// GLOBAL: LEGOBATMAN 0x00963084
i32 g_unk00963084 = -1;
// GLOBAL: LEGOBATMAN 0x00963088
i32 g_unk00963088 = -1;
// GLOBAL: LEGOBATMAN 0x0096308c
i32 g_unk0096308c = -1;
// GLOBAL: LEGOBATMAN 0x00963090
i32 g_unk00963090 = -1;
// GLOBAL: LEGOBATMAN 0x00963094
i32 g_unk00963094 = -1;
// GLOBAL: LEGOBATMAN 0x009630a4
i32 g_unk009630a4 = -1;
// GLOBAL: LEGOBATMAN 0x009630ac
i32 g_unk009630ac = -1;
// GLOBAL: LEGOBATMAN 0x009630b0
i32 g_unk009630b0 = -1;
// GLOBAL: LEGOBATMAN 0x009630b4
i32 g_unk009630b4 = -1;
// GLOBAL: LEGOBATMAN 0x009630b8
i32 g_unk009630b8 = -1;
// GLOBAL: LEGOBATMAN 0x009630bc
i32 g_unk009630bc = -1;
// GLOBAL: LEGOBATMAN 0x009630c0
i32 g_unk009630c0 = -1;
// GLOBAL: LEGOBATMAN 0x009630cc
i32 g_unk009630cc = -1;
// GLOBAL: LEGOBATMAN 0x009631a8
i32 g_unk009631a8 = -1; // frame special index
// GLOBAL: LEGOBATMAN 0x0096324c
nufpcomjmp_s LevelConfig_BeforeLoad_GenericKeywords[5] = {
    {"mipmapmode", LC_BL_mipmapmode},
    {"fix_strobing_anims", LC_BL_fix_strobing_anims},
    {"max_ter_groups", LC_BL_max_ter_groups},
    {"max_ter_platforms", LC_BL_max_ter_platforms}};
// GLOBAL: LEGOBATMAN 0x00963278
nufpcomjmp_s LevelConfig_AfterLoad_GenericKeywords[59] = {
    {"backr", LC_AL_backr},
    {"backg", LC_AL_backg},
    {"backb", LC_AL_backb},
    {"backr_top", LC_AL_backr_top},
    {"backg_top", LC_AL_backg_top},
    {"backb_top", LC_AL_backb_top},
    {"backr_bottom", LC_AL_backr_bottom},
    {"backg_bottom", LC_AL_backg_bottom},
    {"backb_bottom", LC_AL_backb_bottom},
    {"farclip_hack", LC_AL_farclip_hack},
    {"farclip", LC_AL_farclip},
    {"nearclip", LC_AL_nearclip},
    {"farclip_pc", LC_AL_farclip},
    {"nearclip_pc", LC_AL_nearclip},
    {"hover_height", LC_AL_hover_height},
    {"blobshadow_alpha", LC_AL_blobshadow_alpha},
    {"blobshadow_fadenear", LC_AL_blobshadow_fadenear},
    {"blobshadow_fadefar", LC_AL_blobshadow_fadefar},
    {"reflect_range", LC_AL_reflect_range},
    {"reflect_y", LC_AL_reflect_y},
    {"metal", LC_AL_metal},
    {"in_space", LC_AL_in_space},
    {"override_nopickupgravity", LC_AL_override_nopickupgravity},
    {"hidden_icons", LC_AL_hidden_icons},
    {"underwater_hidden_icons", LC_AL_underwater_hidden_icons},
    {"pickups_to_panel", LC_AL_pickups_to_panel},
    {"forget_takeovers", LC_AL_forget_takeovers},
    {"narrow_socks", LC_AL_narrow_socks},
    {"camera_rain", LC_AL_camera_rain},
    {"terrain_rain", LC_AL_terrain_rain},
    {"double_score", LC_AL_double_score},
    {"flat_terrain", LC_AL_flat_terrain},
    {"cam_tilt", LC_AL_cam_tilt},
    {"raycaststep", LC_AL_raycaststep},
    {"plat_scan_dist", LC_AL_plat_scan_dist},
    {"waterripple_startcol_r", LC_AL_waterripple_startcol_r},
    {"waterripple_startcol_g", LC_AL_waterripple_startcol_g},
    {"waterripple_startcol_b", LC_AL_waterripple_startcol_b},
    {"waterripple_startcol_a", LC_AL_waterripple_startcol_a},
    {"waterripple_endcol_r", LC_AL_waterripple_endcol_r},
    {"waterripple_endcol_g", LC_AL_waterripple_endcol_g},
    {"waterripple_endcol_b", LC_AL_waterripple_endcol_b},
    {"waterripple_endcol_a", LC_AL_waterripple_endcol_a},
    {"waterripple_life", LC_AL_waterripple_life},
    {"cam_pullback_dist", LC_AL_cam_pullback_dist},
    {"cam_lateral_dist", LC_AL_cam_lateral_dist},
    {"cam_look_rot_mul", LC_AL_cam_look_rot_mul},
    {"cam_look_rot_mul_x", LC_AL_cam_look_rot_mul_x},
    {"cam_look_rot_mul_y", LC_AL_cam_look_rot_mul_y},
    {"campos_seek", LC_AL_campos_seek},
    {"camang_seek", LC_AL_camang_seek},
    {"shadowtype", LC_AL_shadowtype},
    {"shadow_type", LC_AL_shadowtype},
    {"music", LC_AL_music},
    {"music_other", LC_AL_music_other},
    {"sfx_ambient", LC_AL_sfx_ambient},
    {"conveyor", LC_AL_conveyor},
    {"char_clip_dist", LC_AL_char_clip_dist}};
// GLOBAL: LEGOBATMAN 0x009ce7a4
nuhspecial_s g_unk009ce7a4 = {0};
// GLOBAL: LEGOBATMAN 0x009ce7b8
nuhspecial_s g_unk009ce7b8 = {0};
// GLOBAL: LEGOBATMAN 0x009ce7c4
nuhspecial_s g_unk009ce7c4 = {0};
// GLOBAL: LEGOBATMAN 0x009ce7d0
i32 g_unk009ce7d0 = 0;
// GLOBAL: LEGOBATMAN 0x009ce7d4
i32 g_unk009ce7d4 = 0;
// GLOBAL: LEGOBATMAN 0x009ce7d8
i32 g_unk009ce7d8 = 0;
// GLOBAL: LEGOBATMAN 0x009ce7dc
i32 g_unk009ce7dc = 0;
// GLOBAL: LEGOBATMAN 0x009ce7f0
nuvec_s g_unk009ce7f0 = {0};
// GLOBAL: LEGOBATMAN 0x009ce808
nuvec_s g_unk009ce808 = {0};
// GLOBAL: LEGOBATMAN 0x009ce854
f32 g_unk009ce854 = 0.0f;
// GLOBAL: LEGOBATMAN 0x009ce858
GameObject_s *g_unk009ce858 = 0;
// GLOBAL: LEGOBATMAN 0x009ce864
nuvec_s g_unk009ce864 = {0};
// GLOBAL: LEGOBATMAN 0x009ce870
Unk505b70Entry g_unk009ce870[10] = {0};
// GLOBAL: LEGOBATMAN 0x009ce8c0
GIZAIMESSAGE_s *g_unk009ce8c0 = 0;
// GLOBAL: LEGOBATMAN 0x009ce8c4
nuhspecial_s g_unk009ce8c4 = {0};
// GLOBAL: LEGOBATMAN 0x009ce8d0
f32 g_unk009ce8d0 = 0.0f;
// GLOBAL: LEGOBATMAN 0x009ce8e0
nuvec_s g_unk009ce8e0 = {0};
// GLOBAL: LEGOBATMAN 0x009ce8f0
i32 g_unk009ce8f0 = 0;
// GLOBAL: LEGOBATMAN 0x009ce8f8
nuhspecial_s g_unk009ce8f8 = {0};
// GLOBAL: LEGOBATMAN 0x009ce904
f32 g_unk009ce904 = 0.0f;
// GLOBAL: LEGOBATMAN 0x009ce908
nuhspecial_s g_unk009ce908 = {0};
// GLOBAL: LEGOBATMAN 0x009ce914
nuhspecial_s g_unk009ce914 = {0};
// GLOBAL: LEGOBATMAN 0x009ce920
__declspec(align(16)) numtx_s g_unk009ce920 = {0};
// GLOBAL: LEGOBATMAN 0x009ce960
nuhspecial_s g_unk009ce960 = {0};
// GLOBAL: LEGOBATMAN 0x009ce96c
nuvec_s g_unk009ce96c = {0};
// GLOBAL: LEGOBATMAN 0x009ce978
nuvec_s g_unk009ce978 = {0};
// GLOBAL: LEGOBATMAN 0x009ce984
GIZAIMESSAGE_s *g_unk009ce984 = 0;
// GLOBAL: LEGOBATMAN 0x009ce988
void *g_unk009ce988 = 0;
// GLOBAL: LEGOBATMAN 0x009ce994
nuhspecial_s g_unk009ce994 = {0};
// GLOBAL: LEGOBATMAN 0x009ce9a0
__declspec(align(16)) numtx_s g_unk009ce9a0 = {0};
// GLOBAL: LEGOBATMAN 0x009ce9e0
nuhspecial_s g_unk009ce9e0 = {0};
// GLOBAL: LEGOBATMAN 0x009cea00
i32 g_unk009cea00 = 0;
// GLOBAL: LEGOBATMAN 0x009ceacc
TRENCHRUN_s trenchrun = {0};
// GLOBAL: LEGOBATMAN 0x009ceaec
Unk0050b6a0Obj *g_unk009ceaec = 0;
// GLOBAL: LEGOBATMAN 0x009ceb7c
i32 g_unk507d70_boss_state = 0;
// GLOBAL: LEGOBATMAN 0x009ceb80
AIAREA_s *g_unk507d70_boss_area = 0;
// GLOBAL: LEGOBATMAN 0x009ceb84
GIZAIMESSAGE_s *g_unk507d70_attack_message = 0;
// GLOBAL: LEGOBATMAN 0x009cec00
EvilArcticCState g_unk009cec00 = {0};
// GLOBAL: LEGOBATMAN 0x009cec78
Unk0050b6a0Obj *g_unk009cec78 = 0;
// GLOBAL: LEGOBATMAN 0x009cec80
f32 g_unk009cec80 = 0.0f;
// GLOBAL: LEGOBATMAN 0x009ced8c
Unk510a90S g_unk009ced8c = {0};
// GLOBAL: LEGOBATMAN 0x009cedb4
i32 g_unk009cedb4 = 0;
// GLOBAL: LEGOBATMAN 0x009cedb8
i32 g_9cedb8 = 0;
// GLOBAL: LEGOBATMAN 0x009cede8
Unk510a90S g_unk009cede8 = {0};
// GLOBAL: LEGOBATMAN 0x009cef4c
const char *g_unk009cef4c = 0;
// GLOBAL: LEGOBATMAN 0x009cef50
nuvec_s *g_unk009cef50 = 0;
// GLOBAL: LEGOBATMAN 0x009cef54
f32 g_unk009cef54 = 0.0f;
// GLOBAL: LEGOBATMAN 0x009cef58
View_00510220 *g_unk009cef58 = 0;
// GLOBAL: LEGOBATMAN 0x009cef5c
GIZAIMESSAGE_s *g_unk009cef5c = 0;
// GLOBAL: LEGOBATMAN 0x009cef78
nugscn_s *g_unk009cef78 = 0;
// GLOBAL: LEGOBATMAN 0x009cefb8
Unk5103a0Obj *g_unk009cefb8 = 0;
// GLOBAL: LEGOBATMAN 0x009cefbc
Unk510a90S g_unk009cefbc = {0};
// GLOBAL: LEGOBATMAN 0x009cefe4
nuvec_s g_unk009cefe4 = {0};
// GLOBAL: LEGOBATMAN 0x009ceff0
f32 g_unk009ceff0 = 0.0f;
// GLOBAL: LEGOBATMAN 0x009ceff5
char g_unk009ceff5 = 0;
// GLOBAL: LEGOBATMAN 0x009cf3ec
void *g_9cf3ec[3] = {0};
// GLOBAL: LEGOBATMAN 0x009cf3f8
i16 g_unk009cf3f8 = 0;
// GLOBAL: LEGOBATMAN 0x009cf3fa
i16 g_unk009cf3fa = 0;
// GLOBAL: LEGOBATMAN 0x009cf3fc
i16 g_unk009cf3fc = 0;
// GLOBAL: LEGOBATMAN 0x009cf3fe
i16 g_unk009cf3fe = 0;
// GLOBAL: LEGOBATMAN 0x009cf400
i16 g_unk009cf400 = 0;
// GLOBAL: LEGOBATMAN 0x009cf402
i16 g_unk009cf402 = 0;
// GLOBAL: LEGOBATMAN 0x009cf404
char g_unk009cf404 = 0;
// GLOBAL: LEGOBATMAN 0x009cf570
i32 g_unk009cf570 = 0;
// GLOBAL: LEGOBATMAN 0x009cf574
i32 g_unk009cf574 = 0;
// GLOBAL: LEGOBATMAN 0x009cf578
i32 g_unk009cf578[2] = {0};
// GLOBAL: LEGOBATMAN 0x009cf618
ShopComputer *g_unk009cf618 = 0; // the shop computer being parsed
// GLOBAL: LEGOBATMAN 0x009cf698
i32 g_unk009cf698 = 0;
