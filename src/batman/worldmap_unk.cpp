// batman/worldmap_unk.cpp: WorldMap (Mac WorldMap::*); file name unproven.

#include "../gameapi/emptystring_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec_api.h"
#include "worldinfo_unk.h"

// GLOBAL: LEGOBATMAN 0x0085fb04
extern const i32 g_unk0085fb04[3] = {0, 10000, -10000};
// GLOBAL: LEGOBATMAN 0x00945e54
char *g_unk00945e54[7] = {
    "batmobile",  "batboat",    "batwing",
    "twofacevan", "penguinsub", "jokercopter"}; // per-episode cutscene names
// GLOBAL: LEGOBATMAN 0x00945e70
__declspec(align(16)) f32 g_unk00945e70[4] = {1.0f, 0.0f, 0.0f, 1.0f};
// GLOBAL: LEGOBATMAN 0x00945e80
__declspec(align(16)) f32 g_unk00945e80[4] = {0.0f, 1.0f, 0.0f, 1.0f};
// GLOBAL: LEGOBATMAN 0x00945ec0
__declspec(align(16)) f32 g_unk00945ec0[4] = {0.0f, 0.0f, 0.0f, 1.0f};
// GLOBAL: LEGOBATMAN 0x00945f10
__declspec(align(16)) f32 g_unk00945f10[4] = {1.0f, 1.0f, 0.0f, 1.0f};
// GLOBAL: LEGOBATMAN 0x00945f28
f32 g_unk00945f28 = 0.08f;
// GLOBAL: LEGOBATMAN 0x00945f2c
f32 g_unk00945f2c = 0.001f;
// GLOBAL: LEGOBATMAN 0x00945f30
f32 g_unk00945f30 = 0.035f;
// GLOBAL: LEGOBATMAN 0x00945f61
u8 g_unk00945f61 = 128;
// GLOBAL: LEGOBATMAN 0x00945f62
u8 g_unk00945f62 = 32;
// GLOBAL: LEGOBATMAN 0x00945f64
char *g_unk00945f64[7] = {"dummychar_1", "dummychar_3", "dummychar_5",
                          "dummychar_1", "dummychar_2", "dummychar_3"};
// GLOBAL: LEGOBATMAN 0x009cf69c
char g_unk009cf69c[40] = {0}; // shared name buffer

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00518250
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00518270
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00518330
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x00518350
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x00518380
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x005183b0
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x005183e0
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
// FUNCTION: LEGOBATMAN 0x00518410
static void NuVec4NormInline(f32 *out, f32 *v);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00518430
static f32 NuVecMagInline(f32 *v);

struct WORLDINFO_s;

struct nugscn_s;

// Raw view of numtl_s: only the field WorldMap resets.
struct WMMTL_s {
  u8 pad00[0x74];
  u16 u74; // 0x74
};

struct numtl_s;
void NuMtlUpdate(numtl_s *mtl);
void NuGScnRemove(nugscn_s *scene);

// Mac: class VuVec (16-byte aligned).
struct __declspec(align(16)) VuVec {
  f32 x, y, z, w;
  VuVec() {}
  VuVec(f32 x, f32 y, f32 z) : x(x), y(y), z(z) {}
  VuVec &operator=(const VuVec &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    w = v.w;
    return *this;
  }
  VuVec &operator+=(const VuVec &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  f32 Length() const { return NuFsqrt(x * x + y * y + z * z); }
  VuVec DividedBy(f32 s) const;
  VuVec &operator-=(const VuVec &v);
};

// Mac WorldMapLocation, see src/batman/unk_00679840.cpp.
struct WorldMapLocation {
  VuVec pos; // 0x00
  u8 pad10[0x20 - 0x10];
  void *area; // 0x20
  u8 pad24[0x30 - 0x24];
  i32 open;     // 0x30
  i32 complete; // 0x34
  u8 pad38[0x50 - 0x38];
};

// 0x14 bytes each; only the location pointer is evidenced.
struct WMBEACON_s {
  WorldMapLocation *location; // 0x00
  f32 f4;                     // 0x04, ring position
  f32 f8;                     // 0x08
  f32 fc;                     // 0x0c
  i32 i10;                    // 0x10
};

// Raw views for UpdatePlayerCharacterIcons.
struct WMCHARMODEL_s {
  u8 pad00[0xc];
  char *file; // 0x0c
  u8 pad10[0x16 - 0x10];
  i16 icon; // 0x16
};

struct WMPLAYER_s {
  u8 pad00[0x54];
  WMCHARMODEL_s *p54; // 0x54
};

struct WMCDATA_s {
  u8 pad00[0x16];
  i16 icon; // 0x16
  u8 pad18[0x48 - 0x18];
};

// GLOBAL: LEGOBATMAN 0x00ab3960
struct GameObject_s;
extern GameObject_s *Player[8];
// GLOBAL: LEGOBATMAN 0x0096067c
extern i32 PlayerID[2];
struct CHARACTERDATA;
// GLOBAL: LEGOBATMAN 0x00acb81c
extern CHARACTERDATA *CDataList;
// GLOBAL: LEGOBATMAN 0x009c5870
extern i32 g_unk009c5870;
struct Hub4988f0Obj;
// GLOBAL: LEGOBATMAN 0x00acb6c8
extern Hub4988f0Obj *g_unk00acb6c8;

i32 GetMenuID();
i32 MenuHasParentWithId(i32 id);
void Hub_SetLevelSelectedCutscene(char *name);

struct numtl_s;
class DynamicMaterialManager {
public:
  numtl_s *GetMaterial(char const *a, char const *b, int c);
  static i32 IsDynamicMaterial(numtl_s *mtl);
  // GLOBAL: LEGOBATMAN 0x00ad2af8
  static DynamicMaterialManager m_oSingleton;
};

i32 NuSpecialExistsFn(nuhspecial_s *sp);
extern "C" WMMTL_s *NuSpecialGetMtl(nuhspecial_s *special, int index);
extern "C" i32 NuMtlSetCurrentRenderPlane(i32 render_plane);

class HiresTextureManager {
public:
  i32 GetTexture_Internal(char *name, WORLDINFO_s *world);

  // GLOBAL: LEGOBATMAN 0x00ad2d78
  static HiresTextureManager m_oSingleton;
};

struct numtl_s;
union variptr_u;
struct nuvec_s;
struct IDVEC2_s;
struct VuVec;

// Slot order from the PC vtable at 0x0085d75c (src/batman/unk_004f6ca0.cpp).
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

  static void *GetFirstSpecialMaterial(nugscn_s *scene, char *name);
  void RenderStrobePattern();
  void RenderInterlacePattern();
  void RenderOverlay();
  void RenderBackground(u8 r, u8 g, u8 b, numtl_s *mtl);
  void Unk005c47e0(IDVEC2_s *pos, IDVEC2_s *size, u32 colour, numtl_s *mtl,
                   f32 depth, i32 z) const;
  void RenderRectangle(IDVEC2_s *pos, f32 w, f32 h, u32 *color, numtl_s *mtl,
                       f32 depth) const;
  void RenderSquare(const VuVec &pos, f32 size, const u32 &colour, numtl_s *mtl,
                    f32 depth) const;
  void Unk005c5070(f32 *c, f32 r, f32 width, i32 segs, void *mtl, u32 colour);
  void RenderSolidCircle(IDVEC2_s *c, f32 r, i32 segs, void *mtl, u32 colour);
  void Unk005c5660(f32 *pts, i32 count, i32 p3, f32 width, f32 p5, void *mtl,
                   u32 colour, i32 p8, i32 p9, f32 *p10, f32 *p11);
  i32 RenderText(char *str, f32 *pos, f32 lh, i32 p5, u8 p6, u8 p7, u8 p8,
                 u8 p9, u8 wrap, i32 nodraw);
  void Unk005c7400(f32 *a, f32 *b, f32 f, i32 c, void *d, f32 *e, f32 *g);
};

struct WMAREA_s;
struct IDProj {
  void Unk005c40b0(f32 *out, f32 *in);
};
struct PointerDisplay {
  void Unk0067abf0(f32 scale, f32 alpha);
};

class WorldMapBase : public InteractiveDisplay {
public:
  virtual void InitializePerm(char *name, variptr_u *buf, variptr_u *end);
  virtual void InitializeLevel(WORLDINFO_s *world);
  virtual void DumpLevel(WORLDINFO_s *world);
  virtual void Update(f32 dt);
  void SetAreaOpenComplete(i32 area, i32 open, i32 complete);
  void ToggleInteractive(int on, int instant);
  WorldMapLocation *GetLocation(const WMAREA_s *area);
};

struct WMSquareMtl;

class WorldMap : public WorldMapBase {
public:
  virtual f32 Slot17(); // 17, called by RenderFadeLayer for the quad width
  virtual void Slot18();
  virtual void Slot19();
  virtual void Slot20();
  virtual void Slot21();
  virtual char *GetPointerSpecialName(WORLDINFO_s *world,
                                      int pointer) const; // 22
  virtual void Slot23();
  virtual f32 Slot24(); // 24, radius of the ring around the pointer
  void InitializePerm(char *name, variptr_u *buf, variptr_u *end);
  void InitializeLevel(WORLDINFO_s *world);
  void ActivateLevel(WORLDINFO_s *world);
  void Update(f32 dt);
  void DumpLevel(WORLDINFO_s *world);
  void RenderLocations();
  void RenderFadeLayer();
  void RenderSelectedLocationInfo();
  void RenderPointer();
  void Render();
  void UpdateOverallMode();
  i32 IsBeaconVisible(int index) const;
  f32 GetPointerRadius() const { return pointer_radius; }
  const VuVec &GetPointerPos() const { return pointer_pos; }
  void RenderTrueHeroInfo(f32 dt);

  u8 pad004[0x10 - 4];
  char level_name[0x40]; // 0x010, WorldMapBase
  u8 pad050[0x22c - 0x50];
  f32 depth; // 0x22c, InteractiveDisplay render depth
  u8 pad230[0x2cc - 0x230];
  WMSquareMtl *mtl2cc; // 0x2cc
  u8 pad2d0[0x338 - 0x2d0];
  f32 f338; // 0x338
  u8 pad33c[0x344 - 0x33c];
  i32 episode_id; // 0x344, WorldMapBase
  i32 mode;       // 0x348, WorldMapBase
  u8 pad34c[0x360 - 0x34c];
  i32 current_location; // 0x360, WorldMapBase
  u8 pad364[0x370 - 0x364];
  WorldMapLocation locations[0x10]; // 0x370, 0x50 each (count unproven)
  i32 location_count;               // 0x870
  u8 pad874[0x888 - 0x874];
  f32 pointer_radius; // 0x888
  u8 pad88c[0x930 - 0x88c];
  VuVec pointer_pos; // 0x930
  u8 pad940[0x954 - 0x940];
  void *area954;      // 0x954
  nugscn_s *scene958; // 0x958
  u8 pad95c[0x968 - 0x95c];
  i32 tick968[3];  // 0x968
  WMMTL_s *mtl974; // 0x974
  u8 pad978[0x980 - 0x978];
  WMBEACON_s *beacons;      // 0x980
  f32 f984;                 // 0x984
  f32 f988;                 // 0x988
  f32 location_depth;       // 0x98c
  i32 i990;                 // 0x990
  WMMTL_s *mtl994;          // 0x994, circle_a
  WMMTL_s *mtl998;          // 0x998
  WMMTL_s *mtl99c;          // 0x99c
  WMMTL_s *mtl9a0;          // 0x9a0
  WMMTL_s *mtl9a4;          // 0x9a4
  f32 f9a8;                 // 0x9a8
  f32 f9ac;                 // 0x9ac
  WorldMapLocation *loc9b0; // 0x9b0
  i32 i9b4;                 // 0x9b4
  f32 f9b8;                 // 0x9b8
  char *obj9bc;             // 0x9bc
  nugscn_s *scene;          // 0x9c0
  void *icons[8];           // 0x9c4
};

// FUNCTION: LEGOBATMAN 0x00518470
VuVec VuVec::DividedBy(f32 s) const {
  VuVec r;
  f32 inv = 1.0f / s;
  r.x = x * inv;
  r.y = y * inv;
  r.z = z * inv;
  return r;
}

// FUNCTION: LEGOBATMAN 0x005184c0
inline VuVec &VuVec::operator-=(const VuVec &v) {
  x -= v.x;
  y -= v.y;
  z -= v.z;
  return *this;
}

static inline VuVec operator+(const VuVec &a, const VuVec &b) {
  VuVec r;
  r.x = a.x + b.x;
  r.y = a.y + b.y;
  r.z = a.z + b.z;
  return r;
}

static inline VuVec operator-(const VuVec &a, const VuVec &b) {
  VuVec r;
  r.x = a.x - b.x;
  r.y = a.y - b.y;
  r.z = a.z - b.z;
  return r;
}

static inline VuVec operator*(const VuVec &a, f32 s) {
  VuVec r;
  r.x = a.x * s;
  r.y = a.y * s;
  r.z = a.z * s;
  return r;
}

static inline VuVec operator*(f32 s, const VuVec &v) {
  VuVec r;
  r.x = s * v.x;
  r.y = s * v.y;
  r.z = s * v.z;
  return r;
}

struct ThisRet_00518560 {
  ThisRet_00518560 *Self();
};

struct Field20_00518530 {
  char pad0[0x20];
  int field20;
  bool Has20();
};

struct Depth_00518500 {
  char pad0[0x22c];
  f32 depth;
  void StepDepth();
};

struct Unk_005184f0_s {
  u8 unk_00[0x2cc];
  i32 value; // 0x2cc
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x005184f0
i32 Unk_005184f0_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x00518500
void Depth_00518500::StepDepth() { depth = (f32)(depth - (f64)0.05f); }

struct Unk_00518520_s {
  u8 unk_00[0x338];
  f32 value; // 0x338
  void Clear();
};

// FUNCTION: LEGOBATMAN 0x00518520
void Unk_00518520_s::Clear() { value = 0.0f; }

// FUNCTION: LEGOBATMAN 0x00518530
bool Field20_00518530::Has20() { return field20 != 0; }

struct Unk_00518540_s {
  u8 unk_00[0x30];
  i32 value; // 0x30
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00518540
i32 Unk_00518540_s::Get() { return value; }

struct Unk_00518550_s {
  u8 unk_00[0x34];
  i32 value; // 0x34
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00518550
i32 Unk_00518550_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x00518560
ThisRet_00518560 *ThisRet_00518560::Self() { return this; }

struct Field870_005185b0 {
  char pad0[0x870];
  int field870;
  int Get870();
};

struct Unk_00518570_s {
  u8 unk_00[0x20];
  i32 value; // 0x20
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00518570
i32 Unk_00518570_s::Get() { return value; }

struct Unk_00518580_s {
  u8 unk_00[0x930];
  i32 value; // 0x930
  i32 *Get();
};

// FUNCTION: LEGOBATMAN 0x00518580
i32 *Unk_00518580_s::Get() { return &value; }

struct Unk_00518590_s {
  struct Item {
    u8 unk_00[0x50];
  };
  u8 unk_00[0x370];
  Item items[1]; // 0x370
  Item *Get(i32 index);
};

// FUNCTION: LEGOBATMAN 0x00518590
Unk_00518590_s::Item *Unk_00518590_s::Get(i32 index) { return &items[index]; }

// FUNCTION: LEGOBATMAN 0x005185b0
int Field870_005185b0::Get870() { return field870; }

struct Color_00518630 {
  char pad0[0x890];
  f32 r;
  f32 g;
  f32 b;
  u32 Pack(u8 a);
};

struct Unk_005185c0_s {
  u8 unk_00[0x360];
  i32 value; // 0x360
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x005185c0
i32 Unk_005185c0_s::Get() { return value; }

static __forceinline u32 Unk_Pack(i32 r, i32 g, i32 b, i32 a) {
  return ((((a & 0xff) << 8 | (b & 0xff)) << 8 | (g & 0xff)) << 8) | (r & 0xff);
}

// FUNCTION: LEGOBATMAN 0x005185d0
u32 __stdcall Unk_005185d0(f32 r, f32 g, f32 b, u8 a) {
  return Unk_Pack((i32)(r * 255.0), (i32)(g * 255.0), (i32)(b * 255.0), a);
}

// FUNCTION: LEGOBATMAN 0x00518630
u32 Color_00518630::Pack(u8 a) {
  struct C3 {
    f32 r, g, b;
  } c = *(C3 *)&r;
  return Unk_Pack((i32)(c.r * 255.0), (i32)(c.g * 255.0), (i32)(c.b * 255.0),
                  a);
}

struct Color_005186c0 {
  char pad0[0x89c];
  f32 r;
  f32 g;
  f32 b;
  u32 Pack(u8 a);
};

// FUNCTION: LEGOBATMAN 0x005186c0
u32 Color_005186c0::Pack(u8 a) {
  struct C3 {
    f32 r, g, b;
  } c = *(C3 *)&r;
  return Unk_Pack((i32)(c.r * 255.0), (i32)(c.g * 255.0), (i32)(c.b * 255.0),
                  a);
}

extern f32 FRAMETIME;

struct Unk_00518750_s {
  i32 value; // 0x0
  f32 f4;    // 0x4
  f32 f8;    // 0x8
  f32 fc;    // 0xc
  i32 f10;   // 0x10
  void FUN_00518750(i32 unused);
};

// FUNCTION: LEGOBATMAN 0x00518750
void Unk_00518750_s::FUN_00518750(i32 unused) {
  f32 rest = (f32)(1.0 - f4 * (1.0 - (f64)0.15f));
  f4 += rest * FRAMETIME;
  f8 += FRAMETIME;
  if (f4 > 1.0f) {
    f4 = 0.0f;
    if (f10 < 2) {
      f32 t = f10 == 1 ? f8 : fc;
      f10++;
      fc = t;
    }
    f8 = 0.0f;
  }
}

f32 SeekValF(f32 current, f32 target, f32 rate);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
i32 GetMenuID();

struct Unk_005187e0_s {
  i32 value; // 0x0
  f32 scale; // 0x4
  f32 f8;    // 0x8
  f32 fc;    // 0xc
  i32 f10;   // 0x10
  void Init(i32 v, f32 s);
};

// FUNCTION: LEGOBATMAN 0x005187e0
void Unk_005187e0_s::Init(i32 v, f32 s) {
  f8 = fc = 0.0f;
  f10 = 0;
  value = v;
  scale = s;
}

struct Unk_00518810_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00518810
i32 Unk_00518810_s::Get() { return value; }

struct Unk_00518820_s {
  u8 unk_00[0x4];
  f32 value; // 0x4
  f32 Scale(f32 scale);
};

// FUNCTION: LEGOBATMAN 0x00518820
f32 Unk_00518820_s::Scale(f32 scale) {
  scale *= value;
  return scale;
}

struct Unk_00518840_s {
  u8 unk_00[0x4];
  f32 value; // 0x4
  f32 Get();
};

// FUNCTION: LEGOBATMAN 0x00518840
f32 Unk_00518840_s::Get() { return value; }

struct Unk_00518850_s {
  u8 unk_00[0x8];
  f32 f8; // 0x8
  f32 fc; // 0xc
  f32 Ratio();
};

// FUNCTION: LEGOBATMAN 0x00518850
f32 Unk_00518850_s::Ratio() {
  f32 r = fc > 0.0f ? f8 / fc : 0.0f;
  return r;
}

struct WMSquareMtl {
  char pad0[0x54];
  f32 r, g, b;
};

struct WMSquare {
  char pad0[0x22c];
  f32 depth;
  char pad230[0x9d4 - 0x230];
  WMSquareMtl *mtl9d4;
  WMSquareMtl *mtl9d8;
  WMSquareMtl *mtl9dc;
  WMSquareMtl *mtl9e0;
  void FUN_0051ad50(const VuVec &pos, i32 alt, f32 alpha);
  void FUN_0051ab80(const VuVec &pos, i32 a, i32 b, f32 alpha);
};

// Raw view of WorldMap for the pointer-frame grid.
struct WMGrid {
  char pad0[0x22c];
  f32 depth;
  char pad230[0x9c4 - 0x230];
  WMSquareMtl *mtl9c4;
  WMSquareMtl *mtl9c8;
  WMSquareMtl *mtl9cc;
  WMSquareMtl *mtl9d0;
  void FUN_0051a1e0(const VuVec &pos, i32 count, f32 alpha);
};

// GLOBAL: LEGOBATMAN 0x0085f90c
extern const f32 g_unk0085f90c = 0.12f;

typedef f32(__thiscall *WMGridVFn)(void *self);

// The material's colour scaled by k, or r, g, b if it cannot be read.
static __forceinline u32 MtlColour(WMSquareMtl *mtl, u8 r, u8 g, u8 b, u8 a,
                                   f64 k) {
  i32 dyn = DynamicMaterialManager::IsDynamicMaterial((numtl_s *)mtl);
  if (mtl && !dyn) {
    r = (u8)(mtl->r * k);
    g = (u8)(mtl->g * k);
    b = (u8)(mtl->b * k);
  }
  return (((a << 8) | b) << 8 | g) << 8 | r;
}

// FUNCTION: LEGOBATMAN 0x00518880
void WorldMap::ActivateLevel(WORLDINFO_s *world) {
  if (NuStrICmp((char *)world, level_name) == 0)
    obj9bc = 0;
}

// FUNCTION: LEGOBATMAN 0x005188b0
void WorldMap::DumpLevel(WORLDINFO_s *world) {
  WorldMapBase::DumpLevel(world);
  if (NuStrICmp((char *)world, level_name) == 0) {
    mode = 0;
    i990 = 0;
    if (mtl994 != 0)
      mtl994 = 0;
    if (mtl998 != 0) {
      mtl998->u74 = 0;
      NuMtlUpdate((numtl_s *)mtl998);
    }
    if (mtl99c != 0) {
      mtl99c->u74 = 0;
      NuMtlUpdate((numtl_s *)mtl99c);
    }
    if (mtl9a0 != 0) {
      mtl9a0->u74 = 0;
      NuMtlUpdate((numtl_s *)mtl9a0);
    }
    if (mtl9a4 != 0) {
      mtl9a4->u74 = 0;
      NuMtlUpdate((numtl_s *)mtl9a4);
    }
    if (scene != 0) {
      NuGScnRemove(scene);
      scene = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005189c0
void WorldMap::UpdateOverallMode() {
  if (g_unk009c5870 == 0 && GetMenuID() == 0x10 &&
      *(i16 *)g_unk00acb6c8 == episode_id) {
    if (!IsInteractiveMode()) {
      Hub_SetLevelSelectedCutscene(g_unk00945e54[episode_id]);
      ToggleInteractive(1, 0);
    }
    return;
  }
  if (MenuHasParentWithId(0x10) && *(i16 *)g_unk00acb6c8 == episode_id) {
    i990 = 1;
    mode = 2;
    return;
  }
  if (mode != 0)
    f338 = 0.0f;
  mode = 0;
  i990 = 0;
}

// FUNCTION: LEGOBATMAN 0x00518aa0
void UpdatePlayerCharacterIcons() {
  for (i32 i = 0; i < 2; i++) {
    if (((WMPLAYER_s *)Player[i]) && ((WMPLAYER_s *)Player[i])->p54 &&
        PlayerID[i] >= 0 && (WMCDATA_s *)CDataList &&
        NuStrIStr(((WMPLAYER_s *)Player[i])->p54->file, "dummychar"))
      ((WMPLAYER_s *)Player[i])->p54->icon =
          ((WMCDATA_s *)CDataList)[PlayerID[i]].icon;
  }
}

// FUNCTION: LEGOBATMAN 0x00518b20
i32 WorldMap::IsBeaconVisible(int index) const {
  WorldMapLocation *const &loc = beacons[index].location;
  if (loc->area == 0)
    return 0;
  if (index == current_location)
    return 0;
  if (loc->open || loc->complete)
    return 1;
  return 0;
}
char *NuIToA(i32 value, char *buffer, i32 radix);

// Mac: InteractiveDisplay::MakeColour32. The material's colour scales r, g, b;
// a dynamic material's only with force set.
static __forceinline u32 MakeColour32(u8 r, u8 g, u8 b, u8 a, WMSquareMtl *mtl,
                                      i32 force) {
  i32 dyn = DynamicMaterialManager::IsDynamicMaterial((numtl_s *)mtl);
  if (mtl != 0 && (dyn == 0 || force != 0)) {
    r = (u8)(mtl->r * r);
    g = (u8)(mtl->g * g);
    b = (u8)(mtl->b * b);
  }
  return (((a << 8) | b) << 8 | g) << 8 | r;
}

static __forceinline f32 BeaconProgress(WMBEACON_s *b) {
  return b->fc > 0.0f ? b->f8 / b->fc : 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00518b70
void WorldMap::RenderLocations() {
  i32 count = location_count;
  for (i32 i = 0; i < count; i++) {
    if (!IsBeaconVisible(i)) {
      continue;
    }
    WMBEACON_s *b = &beacons[i];
    WorldMapLocation *loc = b->location;
    u8 s20 = (u8)((1.0 - b->f4) * 16.0);
    u8 s24 = (u8)((1.0 - b->f4) * 95.0);
    u32 col1 = MakeColour32(g_unk00945f62, g_unk00945f62, g_unk00945f62, s20,
                            (WMSquareMtl *)mtl974, 0);
    u32 col2 = MakeColour32(g_unk00945f61, g_unk00945f61, g_unk00945f61, s24,
                            (WMSquareMtl *)mtl974, 0);

    f32 r = (f32)(b->f4 * 0.35f);
    Unk005c5070(&loc->pos.x, r, 0.005f, 0x40, mtl974, col2);
    f32 r2 = (f32)(b->f4 * 0.35f);
    Unk005c5070(&loc->pos.x, (f32)(r2 - 0.005f), 0.005f, 0x40, mtl974, col2);
    f32 d1 = (f32)(depth + 0.05f);
    depth = d1;
    u8 hi;
    if (loc9b0 != 0 && loc9b0->area != b->location->area) {
      hi = (u8)(f9b8 * 128.0);
    } else {
      hi = 0x80;
    }
    u32 colour = b->location->complete == 0
                     ? ((Color_005186c0 *)this)->Pack(hi)
                     : ((Color_00518630 *)this)->Pack(hi);
    RenderSquare(loc->pos, 0.06f, colour, (numtl_s *)mtl998, d1);
    f32 d_pop = (f32)(depth - 0.05f);
    depth = d_pop;

    f32 u = (f32)(1.0 - BeaconProgress(b));
    f32 sv = 0.0f > NuSinApprox((i32)(BeaconProgress(b) * 360.0 *
                                      182.04444885253906 * 3.0))
                 ? 0.0f
                 : NuSinApprox((i32)(BeaconProgress(b) * 360.0 *
                                     182.04444885253906 * 3.0));
    f32 v = sv * u;
    if (b->location->complete == 0) {
      colour = ((Color_005186c0 *)this)->Pack((u8)(i32)(hi * v));
    } else {
      colour = ((Color_00518630 *)this)->Pack((u8)(i32)(hi * v));
    }
    RenderSquare(loc->pos, 0.089999996f, colour, (numtl_s *)mtl99c, d_pop);

    depth += 0.05f;
    depth += 0.05f;
    RenderSolidCircle((IDVEC2_s *)loc, (f32)(b->f4 * 0.35f), 0x40, mtl974,
                      col1);
    char buf[3];
    NuIToA(((i32)((i8)((u8 *)b->location->area)[0x8f])) + 1, buf, 10);
    f32 saved = depth;
    depth = f988;
    f32 s = (f32)(v * 0.012f * u + 0.03f);
    RenderText(buf, &loc->pos.x, s, 0, 0xff, 0xff, 0xff, hi, 0, 0);
    depth = (f32)(saved + 0.05f);
  }
  depth = (f32)(depth + 0.05f);
}

// FUNCTION: LEGOBATMAN 0x00519370
char *WorldMap::GetPointerSpecialName(WORLDINFO_s *world, int pointer) const {
  char *suffix = "A";
  if (pointer == 1)
    suffix = "B";
  else if (pointer == 2)
    suffix = "C";
  if (NuStrIStr((char *)world, "batcave_f") != 0)
    NuSPrintf(g_unk009cf69c, "villain_pointer_%s", suffix);
  else
    NuSPrintf(g_unk009cf69c, "hero_pointer_%s", suffix);
  return g_unk009cf69c;
}

typedef f32(__thiscall *WMVFn)(WorldMap *self);

struct WMVec2 {
  f32 x, y;
};

static VuVec VuVec_X(1.0f, 0.0f, 0.0f);

// FUNCTION: LEGOBATMAN 0x005193e0
void WorldMap::RenderPointer() {
  {
    f32 size = GetPointerRadius() + (Slot24() - GetPointerRadius()) * 1.3f;
    RenderSquare(GetPointerPos(), size * 2.0f,
                 MakeColour32(0xff, 0xff, 0xff, 0x3c, (WMSquareMtl *)mtl994, 0),
                 (numtl_s *)mtl994, depth);
  }
  depth += 0.05f;
  ((PointerDisplay *)this)->Unk0067abf0(1.0f, 1.0f);
  i32 count = location_count;
  VuVec line[2];
  VuVec axis; // never read, in the Mac build too
  axis = VuVec_X.DividedBy(Slot17());
  {
    VuVec placed[10];
    i32 placed_count = 0;
    for (i32 i = 0; i < count; i++) {
      if (IsBeaconVisible(i)) {
        WMBEACON_s *b = &beacons[i];
        WorldMapLocation *loc = b->location;
        VuVec dir;
        dir = loc->pos - GetPointerPos();
        dir.z = dir.w = 0.0f;
        NuVec4NormInline(&dir.x, &dir.x);
        line[0] = dir * (GetPointerRadius() + 0.0075f);
        line[0].x /= Slot17();
        f32 inner_len = line[0].Length();
        line[0] += GetPointerPos();
        line[1] = (Slot24() - 0.0075f) * dir;
        line[1].x /= Slot17();
        f32 outer_len = line[1].Length();
        line[1] += GetPointerPos();
        if (outer_len > inner_len) {
          u32 color =
              MakeColour32(0xff, 0xff, 0xff, 0x5a, (WMSquareMtl *)mtl974, 0);
          VuVec mid = 0.5f * (line[1] + line[0]);
          f32 r = (Slot24() - GetPointerRadius()) * 0.5f - 0.0075f;
          for (i32 k = 0; k < placed_count; k++) {
            if ((mid - placed[k]).Length() < r * 2.0f) {
              depth += 0.05f;
              break;
            }
          }
          RenderSolidCircle((IDVEC2_s *)&mid, r, 16, mtl974, color);
          placed[placed_count] = mid;
          placed_count++;
        }
      }
    }
  }
  {
    u32 color = MakeColour32(0xff, 0xff, 0xff, 0x20, (WMSquareMtl *)mtl974, 0);
    f32 r = Slot24() + 0.01f;
    f32 saved = depth;
    if (area954 != 0) {
      depth = location_depth;
    }
    line[0] = line[1] = GetPointerPos();
    line[0].y -= r;
    line[1].y = 0.0f;
    Unk005c5660(&line[0].x, 2, 1, 0.0025f, 1.0f, mtl974, color, 0, 0, 0, 0);
    line[0].y += r * 2.0f;
    line[1].y = 1.0f;
    Unk005c5660(&line[0].x, 2, 1, 0.0025f, 1.0f, mtl974, color, 0, 0, 0, 0);
    line[1] = line[0] = GetPointerPos();
    line[0].x -= r / Slot17();
    line[1].x = 0.0f;
    Unk005c5660(&line[0].x, 2, 1, 0.0025f, 1.0f, mtl974, color, 0, 0, 0, 0);
    line[0].x += r * 2.0f / Slot17();
    line[1].x = 1.0f;
    Unk005c5660(&line[0].x, 2, 1, 0.0025f, 1.0f, mtl974, color, 0, 0, 0, 0);
    if (area954 != 0) {
      depth = saved;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00519f60
void WorldMap::RenderTrueHeroInfo(f32 dt) {
  VuVec pos;
  f32 target;
  void *area = area954;
  WorldMapLocation *loc = GetLocation((const WMAREA_s *)area);
  if ((i32)loc != i9b4) {
    if (loc != 0) {
      ((IDProj *)this)->Unk005c40b0(&pos.x, &loc->pos.x);
      GameAudio_PlaySfx(0xbf, (nuvec_s *)&pos, 0, 0);
    } else if (loc9b0 != 0) {
      ((IDProj *)this)->Unk005c40b0(&pos.x, &loc9b0->pos.x);
      GameAudio_PlaySfx(0xc0, (nuvec_s *)&pos, 0, 0);
    }
    i9b4 = (i32)loc;
  }
  loc9b0 = loc != 0 ? loc : loc9b0;
  if (loc != 0 && GetMenuID() != 0x13) {
    target = 1.0f;
  } else {
    target = 0.0f;
  }
  f9ac = SeekValF(f9ac, target, (f32)(dt * 500.0));
  if (loc != 0) {
    target = 0.3f;
  } else {
    target = 1.0f;
  }
  f9b8 = SeekValF(f9b8, target, (f32)(dt * 250.0));
}

// FUNCTION: LEGOBATMAN 0x0051a0e0
VuVec FUN_0051a0e0(const VuVec &v, f32 s) {
  VuVec r = *(const VuVec *)g_unk00945ec0;
  f32 q = v.y / v.x;
  f32 t = 1.0f + q * q * s * s;
  f32 u = t / (s * s);
  f32 w = 1.0f / u;
  r.x = NuFsqrt(w);
  if (v.x < 0.0f) {
    r.x = (f32)(r.x * -1.0);
  }
  r.y = r.x * q;
  return r;
}

// 2x5 grid of small squares along the pointer frame; count lit squares use the
// bright material.
// FUNCTION: LEGOBATMAN 0x0051a1e0
void WMGrid::FUN_0051a1e0(const VuVec &pos, i32 count, f32 alpha) {
  static f32 width = g_unk0085f90c;
  const VuVec &right = *(const VuVec *)g_unk00945e70;
  const VuVec &up = *(const VuVec *)g_unk00945e80;
  u8 a = (u8)(alpha * 128.0);
  f32 size =
      (f32)(g_unk00945f28 / (f64)(*(WMGridVFn *)(*(char **)this + 0x44))(this));
  f32 step = (width - size) / 5.0f;
  f32 height = g_unk00945f30 * 0.5f;
  VuVec corner =
      pos - right * (width * 0.5f - size) - up * 0.5f * g_unk00945f30;
  for (i32 i = 0; i < 2; i++) {
    for (i32 j = 0; j < 5; j++) {
      VuVec lo = corner + right * (j * step - g_unk00945f2c) +
                 up * (i * height - g_unk00945f2c);
      lo.z = lo.w = 0.0f;
      VuVec hi = lo + right * (step - g_unk00945f2c * 2.0f) +
                 up * (height - g_unk00945f2c * 2.0f);
      hi.z = hi.w = 1.0f;
      WMSquareMtl *mtl = count > 0 ? mtl9d0 : mtl9cc;
      u8 al = count > 0 ? a : (u8)(a * 0.4f);
      f32 d = depth;
      ((InteractiveDisplay *)this)
          ->Unk005c47e0((IDVEC2_s *)&lo, (IDVEC2_s *)&hi,
                        MtlColour(mtl, 0xff, 0xff, 0xff, al, 255.0),
                        (numtl_s *)mtl, d, 0);
      count--;
    }
  }
  VuVec p = corner - right * (size + g_unk00945f2c * 2.0f) +
            up * 0.5f * (g_unk00945f30 - g_unk00945f28);
  VuVec q = p + right * size + up * (g_unk00945f28 - g_unk00945f2c * 2.0f);
  VuVec centre = (p + q) * 0.5f;
  WMSquareMtl *mtl = count >= 0 ? mtl9c8 : mtl9c4;
  {
    u32 color = MtlColour(mtl, 0xff, 0xff, 0xff, a, 255.0);
    ((InteractiveDisplay *)this)
        ->RenderSquare(centre, g_unk00945f28, color, (numtl_s *)mtl, depth);
  }
}

// FUNCTION: LEGOBATMAN 0x0051ab80
void WMSquare::FUN_0051ab80(const VuVec &pos, i32 a, i32 b, f32 alpha) {
  u8 al = (u8)(alpha * 128.0);
  i32 sel = (a != 0 || b != 0);
  VuVec p = pos;
  WMSquareMtl *mtl = sel ? mtl9d8 : mtl9d4;
  if (mtl != 0) {
    u32 color = MtlColour(mtl, 0xff, 0xff, 0xff, al, 255.0);
    ((InteractiveDisplay *)this)
        ->RenderSquare(p, g_unk00945f28, color, (numtl_s *)mtl, depth);
  }
}

// FUNCTION: LEGOBATMAN 0x0051ad50
void WMSquare::FUN_0051ad50(const VuVec &pos, i32 alt, f32 alpha) {
  u8 a = (u8)(alpha * 128.0);
  VuVec p = pos;
  WMSquareMtl *mtl = alt ? mtl9e0 : mtl9dc;
  {
    u32 color = MtlColour(mtl, 0xff, 0xff, 0xff, a, 255.0);
    ((InteractiveDisplay *)this)
        ->RenderSquare(p, g_unk00945f28, color, (numtl_s *)mtl, depth);
  }
}

// FUNCTION: LEGOBATMAN 0x0051af00
void WorldMap::RenderFadeLayer() {
  VuVec pos;
  if (!(f9a8 < 0.001f)) {
    WMSquareMtl *mtl = mtl2cc;
    pos.x = (f32)(g_unk00945f10[0] * 0.5);
    pos.y = (f32)(g_unk00945f10[1] * 0.5);
    pos.z = (f32)(g_unk00945f10[2] * 0.5);
    u8 al = (u8)(f9a8 * 128.0);
    u32 color = MtlColour(mtl, 0, 0, 0, al, 0.0);
    WMSquareMtl *m2 = mtl2cc;
    f32 depth_ = depth;
    RenderRectangle((IDVEC2_s *)&pos, Slot17(), 1.0f, &color, (numtl_s *)m2,
                    depth_);
  }
}

// FUNCTION: LEGOBATMAN 0x0051b0e0
void WorldMap::InitializePerm(char *name, variptr_u *buf, variptr_u *end) {
  WorldMapBase::InitializePerm(name, buf, end);
  i32 count = location_count;
  beacons = (WMBEACON_s *)buf->void_ptr;
  buf->addr += count * sizeof(WMBEACON_s);
  for (i32 i = 0; i < count; i++) {
    f32 base = (f32)i / (f32)count;
    f32 pos = base + (NuRandFloat() - 0.5f) / (f32)count;
    WMBEACON_s *beacon = &beacons[i];
    beacon->location = &locations[i];
    beacon->i10 = 0;
    beacon->fc = 0.0f;
    beacon->f8 = 0.0f;
    beacon->f4 = pos;
  }
  f984 = 1.0f;
  f988 = 0.0f;
  location_depth = 0.0f;
  mtl994 = 0;
  mtl998 = (WMMTL_s *)DynamicMaterialManager::m_oSingleton.GetMaterial(
      "stuff/interactivedisplay/worldmap/map_locations/map_location_outer",
      level_name, 2);
  mtl99c = (WMMTL_s *)DynamicMaterialManager::m_oSingleton.GetMaterial(
      "stuff/interactivedisplay/worldmap/map_locations/map_location_inner",
      level_name, 2);
  mtl9a0 = (WMMTL_s *)DynamicMaterialManager::m_oSingleton.GetMaterial(
      "stuff/interactivedisplay/worldmap/map_icons/rescue_no", level_name, 3);
  mtl9a4 = (WMMTL_s *)DynamicMaterialManager::m_oSingleton.GetMaterial(
      "stuff/interactivedisplay/worldmap/map_icons/rescue_yes", level_name, 3);
  scene = 0;
  i9b4 = 0;
  f9ac = 0.0f;
  loc9b0 = &locations[1];
  f9b8 = 1.0f;
  f9a8 = 0.0f;
  obj9bc = 0;
}

// FUNCTION: LEGOBATMAN 0x0051b2b0
void WorldMap::InitializeLevel(WORLDINFO_s *world) {
  WorldMapBase::InitializeLevel(world);
  if (NuStrICmp((char *)world, level_name) == 0) {
    nuhspecial_s sp;
    mtl994 = 0;
    NuSpecialFind(scene958, &sp, "circle_a", 0);
    if (NuSpecialExistsFn(&sp))
      mtl994 = NuSpecialGetMtl(&sp, 0);
    if (mtl998 != 0) {
      mtl998->u74 = HiresTextureManager::m_oSingleton.GetTexture_Internal(
          "stuff/interactivedisplay/worldmap/map_locations/map_location_outer",
          world);
      NuMtlUpdate((numtl_s *)mtl998);
    }
    if (mtl99c != 0) {
      mtl99c->u74 = HiresTextureManager::m_oSingleton.GetTexture_Internal(
          "stuff/interactivedisplay/worldmap/map_locations/map_location_inner",
          world);
      NuMtlUpdate((numtl_s *)mtl99c);
    }
    if (mtl9a0 != 0) {
      mtl9a0->u74 = HiresTextureManager::m_oSingleton.GetTexture_Internal(
          "stuff/interactivedisplay/worldmap/map_icons/rescue_no", world);
      NuMtlUpdate((numtl_s *)mtl9a0);
    }
    if (mtl9a4 != 0) {
      mtl9a4->u74 = HiresTextureManager::m_oSingleton.GetTexture_Internal(
          "stuff/interactivedisplay/worldmap/map_icons/rescue_yes", world);
      NuMtlUpdate((numtl_s *)mtl9a4);
    }
    i32 plane = NuMtlSetCurrentRenderPlane(3);
    scene = NuGScnRead(
        &world->buf104, world->bufEnd108,
        "stuff\\interactivedisplay\\worldmap\\map_icons\\map_icons.gsc");
    NuMtlSetCurrentRenderPlane(plane);
    char *names[8] = {"minkit_OFF",   "minikit_ON",   "bar_OFF",
                      "bar_ON",       "truehero_OFF", "truehero_ON",
                      "redBrick_OFF", "redBrick_ON"};
    if (scene != 0) {
      for (i32 i = 0; i < 8; i++)
        icons[i] = GetFirstSpecialMaterial(scene, names[i]);
    }
    f9ac = 0.0f;
    loc9b0 = &locations[1];
    obj9bc = 0;
    f9b8 = 1.0f;
    f9a8 = 0.0f;
  }
}

struct GAMESAVE_s;
// GLOBAL: LEGOBATMAN 0x009c59cc
extern GAMESAVE_s *Game_;
// GLOBAL: LEGOBATMAN 0x00a957f8
extern char **TTab;
// GLOBAL: LEGOBATMAN 0x00ab096c
extern struct SUPERCOUNTER *g_unk00ab096c;
u32 Unk_00512cf0(u8 r, u8 g, u8 b, u8 a, struct Unk00512cf0Mtl *mtl, i32 flag);
i32 SuperCounter_AreaStatus(i32 id, struct SUPERCOUNTER *obj, u16 *mask);

struct WMAREA_s {
  u8 pad00[0x78];
  i16 name; // 0x78, string index
  u8 pad7a[0x84 - 0x7a];
  u8 id; // 0x84
};

// One area's progress in the save block (g_unk009c59cc + 0x77d8).
struct WMAREASAVE_s {
  u8 b0;
  u8 b1;
  u8 pad2[5 - 2];
  u8 b5;
  u8 pad6;
  u8 b7;
  u8 pad8[0xc - 8];
};

// Passes a constant through, so that a static's initialiser is not folded into
// its image and runs on first use.
static inline f32 AtRunTime(f32 v) { return v; }

// GLOBAL: LEGOBATMAN 0x00aca560
extern i32 AREACOUNT;
// GLOBAL: LEGOBATMAN 0x00aca594
struct AREASAVE_s;
extern AREASAVE_s *Game_AreaSave;

// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x00960894
extern WORLDINFO_s *WORLD;
GameObject_s *GetNamedGameObject(AISYS_s *aisys, char *name);
i32 Episode_CountOpenAreas(i32 episode, i32 filter);

// FUNCTION: LEGOBATMAN 0x0051b540
void WorldMap::Update(f32 dt) {
  for (i32 i = 0; i < AREACOUNT; i++) {
    SetAreaOpenComplete(i, ((u8 *)Game_AreaSave)[i * 12 + 2],
                        ((u8 *)Game_)[i * 12 + 0x77db]);
  }
  UpdateOverallMode();
  UpdatePlayerCharacterIcons();
  WorldMapBase::Update(dt);
  RenderTrueHeroInfo(dt);
  for (i32 j = 0; j < location_count; j++) {
    WorldMapLocation *loc = beacons[j].location;
    WMBEACON_s *b = &beacons[j];
    if (loc->area != 0 && j != current_location &&
        (loc->open != 0 || loc->complete != 0)) {
      f32 t = 1.0f - b->f4 * (1.0 - 0.15f);
      b->f4 = t * FRAMETIME + b->f4;
      b->f8 = b->f8 + FRAMETIME;
      if (b->f4 > 1.0f) {
        i32 k = b->i10;
        b->f4 = 0.0f;
        if (k < 2) {
          f32 v;
          if (k == 1) {
            v = b->f8;
          } else {
            v = b->fc;
          }
          b->i10 = k + 1;
          b->fc = v;
        }
        b->f8 = 0.0f;
      }
      if (IsInteractiveMode() != 0 && beacons[j].f4 == 0.0f) {
        VuVec pos;
        ((IDProj *)this)->Unk005c40b0(&pos.x, &beacons[j].location->pos.x);
        GameAudio_PlaySfx(0xc1, (nuvec_s *)&pos, 0, 0);
      }
    }
  }
  f32 target = area954 != 0 ? 1.0f : 1.5f;
  f32 rate = (f32)(dt * 250.0);
  f984 = SeekValF(f984, target, rate);
  for (i32 n = 0; n < 3; n++) {
    tick968[n] += (i32)(g_unk0085fb04[n] * dt);
  }
  f32 target2 = mode == 2 ? 0.5f : 0.0f;
  if (IsInteractiveMode() != 0 || mode == 2) {
    f9a8 = SeekValF(f9a8, target2, rate);
  }
  if (((char *)WORLD) != 0) {
    char *obj = obj9bc;
    if (obj == 0) {
      obj = (char *)GetNamedGameObject(*(AISYS_s **)(((char *)WORLD) + 0x2bf8),
                                       g_unk00945f64[episode_id]);
    }
    obj9bc = obj;
    if (obj != 0 && *(char **)(obj + 0x54) != 0 &&
        *(i32 *)(*(char **)(obj + 0x54) + 0x24) != 0) {
      if (Episode_CountOpenAreas(episode_id, -1) != 0) {
        obj9bc[0x9ed] &= 0xfd;
      } else {
        obj9bc[0x9ed] |= 2;
      }
      return;
    }
    obj9bc = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0051b900
void WorldMap::RenderSelectedLocationInfo() {
  static f32 width = AtRunTime(0.7f);
  static f32 height = AtRunTime(0.15f);
  static f32 line = AtRunTime(0.004f);
  static f32 text = AtRunTime(0.045f);
  f988 = depth;
  if (f9ac < 0.001f)
    return;
  WorldMapLocation *loc = loc9b0;
  if (loc == 0)
    return;
  WMAREA_s *area = (WMAREA_s *)loc->area;
  if (area == 0 || area->name < 0)
    return;
  const VuVec &pos = *(VuVec *)((char *)this + 0x930);
  VuVec ref = *(VuVec *)((char *)this + 0x910);
  f32 t = 1.0f - pos.y;
  f32 lo = 0.9f;
  f32 hi = 4.2f;
  t = t * t * (hi - lo) + lo;
  ref.y = pos.y;
  ref.y += ((VuVec *)loc)->y < 0.5f ? height * t : -height * t;
  VuVec p = pos;
  VuVec d = ref - p;
  NuVecNorm((nuvec_s *)&d, (nuvec_s *)&d);
  d.w = 1.0f;
  d = FUN_0051a0e0(d, 1.0f / Slot17());
  p += d * Slot24();
  depth += 0.05f;
  u8 glow = (u8)(f9ac * 32.0);
  u32 color =
      Unk_00512cf0(0xff, 0xff, 0xff, glow, (struct Unk00512cf0Mtl *)mtl974, 0);
  f32 k = height * 0.5f / NuFabs(d.y);
  VuVec end = ref - d * k;
  Unk005c7400(&p.x, &end.x, line, color, mtl974, 0, g_unk00945e70);
  depth -= 0.05f;
  RenderRectangle((IDVEC2_s *)&ref, width, height, &color, (numtl_s *)mtl974,
                  depth);
  depth += 0.05f;
  depth += 0.05f;
  VuVec half = (*(const VuVec *)g_unk00945e70) * width +
               (*(const VuVec *)g_unk00945e80) * height;
  half -= (*(const VuVec *)g_unk00945e70 + *(const VuVec *)g_unk00945e80) *
          (line * 2.0f);
  half.x = half.x / Slot17();
  VuVec v[4];
  v[0] = ref - half * 0.5f;
  v[2] = ref + half * 0.5f;
  v[1] = v[0];
  v[1].x = v[2].x;
  v[3] = v[2];
  v[3].x = v[0].x;
  u8 al = (u8)(f9ac * 64.0);
  Unk005c5660(&v[0].x, 4, 1, line, 1.0f, mtl974,
              loc->complete != 0 ? ((Color_00518630 *)this)->Pack(al)
                                 : ((Color_005186c0 *)this)->Pack(al),
              1, 1, 0, 0);
  depth += 0.05f;
  f988 = depth;
  depth += 0.05f;
  static f32 along = AtRunTime(0.02f);
  static f32 size = AtRunTime(0.035f);
  VuVec icon = p + d * along;
  WMAREA_s *where = (WMAREA_s *)loc->area;
  u8 a = (u8)(f9ac * 0.65f * 128.0);
  i32 status = SuperCounter_AreaStatus(where->id, g_unk00ab096c,
                                       (u16 *)((u8 *)Game_ + 0x7e10));
  if (status & 2) {
    u32 color =
        Unk_00512cf0(0x80, 0x80, 0x80, a, (struct Unk00512cf0Mtl *)mtl9a4, 0);
    RenderSquare(icon, size, color, (numtl_s *)mtl9a4, depth);
  } else if (status & 1) {
    u32 color =
        Unk_00512cf0(0x80, 0x80, 0x80, a, (struct Unk00512cf0Mtl *)mtl9a0, 0);
    RenderSquare(icon, size, color, (numtl_s *)mtl9a0, depth);
  }
  depth += 0.05f;
  VuVec c;
  c.x = ref.x;
  c.y = ref.y - height * 0.5f + text;
  c.z = 0.0f;
  c.w = 1.0f;
  RenderText(TTab[area->name], &c.x, text, 0, 0x80, 0x80, 0x80,
             (u8)(f9ac * 100.0), 0, 0);
  f32 alpha = (f32)(f9ac * 100.0 * 0.0078125);
  c.y = height * 0.5f + ref.y - text;
  c.x = ref.x - width * 0.2f;
  ((WMGrid *)this)
      ->FUN_0051a1e0(c, ((WMAREASAVE_s *)((u8 *)Game_ + 0x77d8))[area->id].b5,
                     alpha);
  c.x = ref.x;
  ((WMSquare *)this)
      ->FUN_0051ab80(c, ((WMAREASAVE_s *)((u8 *)Game_ + 0x77d8))[area->id].b0,
                     ((WMAREASAVE_s *)((u8 *)Game_ + 0x77d8))[area->id].b1,
                     alpha);
  c.x = width * 0.2f + ref.x;
  ((WMSquare *)this)
      ->FUN_0051ad50(
          c, ((WMAREASAVE_s *)((u8 *)Game_ + 0x77d8))[area->id].b7 & 1, alpha);
}

// FUNCTION: LEGOBATMAN 0x0051c580
void WorldMap::Render() {
  depth = 0.0f;
  depth += 0.05f;
  RenderBackground(0x66, 0x66, 0x66, 0);
  depth += 0.05f;
  RenderLocations();
  location_depth = depth;
  depth += 0.05f;
  RenderSelectedLocationInfo();
  depth += 0.05f;
  RenderPointer();
  depth += 0.05f;
  RenderFadeLayer();
  depth += 0.05f;
  RenderInterlacePattern();
  depth += 0.05f;
  RenderStrobePattern();
  depth += 0.05f;
  RenderOverlay();
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_worldmap_unk(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
  NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_worldmap_unk(f32 *v, f32 a, i32 i) {
  v[48] = NuVecMagInline(v);
}

// Keeps the vector add/sub copies above alive.
void Unk_InlineUser_AddSub_00518380(f32 *v) {
  NuVecAddInline(v, v + 4, v + 8);
  NuVecSubInline(v, v + 4, v + 8);
}
