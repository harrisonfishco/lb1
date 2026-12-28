// batman/, file unknown: WorldMapBase's settings parser (Mac order:
// parse_worldmap_end .. parse_mapimageaspectratio, LoadSettings),
// 0x679840..0x679c6c.

#include "../gameapi/emptystring_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nuvec_api.h"
#include "interactivedisplay_unk.h"
#include "interactivedisplaymanager_unk.h"
#include "worldinfo_unk.h"
#include <string.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00678ba0
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x00678bc0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x00678be0
static void NuVec4ZeroW1Inline(f32 *v);
// FUNCTION: LEGOBATMAN 0x00678bf0
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x00678c10
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x00678c30
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
// FUNCTION: LEGOBATMAN 0x00678c50
static f32 NuVecMagSqrInline(f32 *v);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00678c80
static f32 NuVecMagInline(f32 *v);
// FUNCTION: LEGOBATMAN 0x00678cb0
static void NuVecMinInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x00678cc0
static void NuVecMaxInline(f32 *out, f32 *a, f32 *b);

i32 NuFParGetWord(NUFPAR *parser);
f32 NuFParGetFloat(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);
NUFPAR *NuFParCreate(char *filename);
i32 NuFParPushCom(NUFPAR *parser, void *commands);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
void Unk_00678b90(char *name); // empty in the release build

// Raw view of AREADATA_s.
struct WMAREA_s {
  u8 pad00[0x40];
  char name[0x3c]; // 0x40
  u32 flags;       // 0x7c
  u8 pad80[0x84 - 0x80];
  u8 id; // 0x84
  u8 pad85[0x8e - 0x85];
  i8 b8e; // 0x8e
};

// Mac: class VuVec. UpdatePointer 0x679e40 needs Length and operator* spelled
// this way, which the shared VuVec cannot have, so it has its own name here.
#define VuVec WmVuVec
struct __declspec(align(16)) VuVec {
  VuVec() {}
  VuVec(f32 x, f32 y, f32 z) : x(x), y(y), z(z) {}
  VuVec &operator=(const VuVec &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    w = v.w;
    return *this;
  }
  VuVec operator-(const VuVec &v) const {
    return VuVec(x - v.x, y - v.y, z - v.z);
  }
  VuVec &operator+=(const VuVec &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  VuVec &operator-=(const VuVec &v) {
    x -= v.x;
    y -= v.y;
    z -= v.z;
    return *this;
  }
  VuVec operator*(f32 s) const { return VuVec(x * s, y * s, z * s); }
  VuVec &operator*=(f32 s) {
    x *= s;
    y *= s;
    z *= s;
    return *this;
  }
  f32 LengthSq() const { return x * x + y * y + z * z; }
  f32 Length() const { return NuFsqrt(LengthSq()); }
  void SetOrigin();
  f32 x, y, z, w;
};

// Mac: WorldMapLocation (0x50 bytes, 16 of them in WorldMapInfo).
struct WorldMapLocation {
  WorldMapLocation &operator=(const WorldMapLocation &o);

  VuVec pos;      // 0x00
  VuVec v10;      // 0x10
  WMAREA_s *area; // 0x20
  f32 f24;        // 0x24
  i32 type;       // 0x28, 2 = not on the path
  i32 i2c;        // 0x2c
  i32 open;       // 0x30
  i32 complete;   // 0x34
  i32 id;         // 0x38
  f32 scale;      // 0x3c
  i32 scaling;    // 0x40
  i32 i44;        // 0x44
};

struct WMCOLOUR_s {
  f32 r, g, b;
};

struct IDProj {
  void Unk005c40b0(f32 *out, f32 *in);
};

class WorldMapBase : public InteractiveDisplay {
public:
  static void parse_worldmap_end(NUFPAR *fp);
  static void parse_levelpath(NUFPAR *fp);
  static void parse_location(NUFPAR *fp);
  static void parse_reversedirection(NUFPAR *fp);
  static void parse_zoomplaybackminmax(NUFPAR *fp);
  static void parse_zoominteractiveminmax(NUFPAR *fp);
  static void parse_pointerradius(NUFPAR *fp);
  static void parse_magnificationfactor(NUFPAR *fp);
  static void parse_colour_mainline(NUFPAR *fp);
  static void parse_colour_nextlocationnode(NUFPAR *fp);
  static void parse_mapimagefilename(NUFPAR *fp);
  static void parse_overlayimagefilename(NUFPAR *fp);
  static void parse_episodeid(NUFPAR *fp);
  static void parse_specialobjectname(NUFPAR *fp);
  static void parse_mapimageaspectratio(NUFPAR *fp);
  static void parse_worldmap_start(NUFPAR *fp);
  i32 GetLocationId(int id) const;
  i32 GetLocationId(char *name) const;
  WorldMapLocation *GetLocation(WMAREA_s const *area);
  i32 GetLastCompletedLocationId() const;
  void GetBounds(VuVec *mn, VuVec *mx);
  void SetAreaOpenComplete(i32 area_id, i32 open, i32 complete);
  void FadeIn(f32 duration, f32 target);
  void FadeOut(f32 duration);
  void UpdateFade(f32 dt);
  void UpdateLocationNodesScale(f32 dt, i32 reset);
  void FUN_00679c90();
  f32 GetTotalDistance(int from, int to);
  VuVec GetDefaultCameraPosition() const;
  void ZoomFull(f32 duration);
  void UpdatePointer(f32 dt);
  void Unk00679170(f32 dt);
  void ToggleInteractive(int a, int b);
  void Unk00679020(i32 id, f32 duration, f32 scale);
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

  i32 active;     // 0x340
  i32 episode_id; // 0x344
  i32 mode;       // 0x348, 1 = interactive, 2 = playback
  f32 f34c;       // 0x34c
  f32 f350;       // 0x350
  u8 pad354[0x360 - 0x354];
  i32 i360; // 0x360, WorldMapInfo starts here
  u8 pad364[0x370 - 0x364];
  WorldMapLocation locations[16]; // 0x370
  i32 location_count;             // 0x870
  // 0x874..0x8a8 sit in the WorldMapInfo member at 0x360 (its defaults are
  // set in WorldMapInfo::WorldMapInfo, 0x4f4540).
  f32 map_aspect_ratio;           // 0x874
  f32 zoom_playback_min;          // 0x878
  f32 zoom_playback_max;          // 0x87c
  f32 zoom_interactive_min;       // 0x880
  f32 zoom_interactive_max;       // 0x884
  f32 pointer_radius;             // 0x888
  f32 magnification;              // 0x88c
  WMCOLOUR_s colour_mainline;     // 0x890
  WMCOLOUR_s colour_nextlocation; // 0x89c
  u8 pad8a8[0x8b0 - 0x8a8];
  i32 fade_mode;     // 0x8b0, 1 = in, 2 = out
  f32 f8b4;          // 0x8b4
  f32 fade_from;     // 0x8b8
  f32 alpha;         // 0x8bc
  f32 fade_end;      // 0x8c0
  f32 zoom_rate;     // 0x8c4
  f32 zoom_scale;    // 0x8c8
  VuVec zoom_from;   // 0x8d0
  VuVec zoom_to;     // 0x8e0
  f32 fade_target;   // 0x8f0
  f32 fade_duration; // 0x8f4
  u8 pad8f8[0x900 - 0x8f8];
  VuVec v900;       // 0x900
  VuVec camera_pos; // 0x910
  f32 f920;         // 0x920
  i32 i924;         // 0x924
  i32 location_idx; // 0x928
  u8 pad92c[0x930 - 0x92c];
  VuVec v930;            // 0x930
  VuVec v940;            // 0x940
  i32 i950;              // 0x950, hovered location index
  WMAREA_s *hover_area;  // 0x954
  nugscn_s *scene;       // 0x958
  void *pointer_mtls[3]; // 0x95c
  void *p968[3];         // 0x968
  void *material;        // 0x974
};

// GLOBAL: LEGOBATMAN 0x00ad2af4
static WorldMapBase *pCurrentLoadDataMap; // Mac: local bss
typedef struct nufpcomjmp_s {
  char *name;
  void (*fn)(NUFPAR *parser);
} nufpcomjmp_s;
// GLOBAL: LEGOBATMAN 0x00968b38
extern nufpcomjmp_s g_unk00968b38[17];
// GLOBAL: LEGOBATMAN 0x009c5870
extern i32 g_unk009c5870;
// GLOBAL: LEGOBATMAN 0x00ab093c
extern i32 Paused;

void NuGScnRemove(nugscn_s *scene);

// FUNCTION: LEGOBATMAN 0x00678cd0
void WmVuVec::SetOrigin() {
  x = 0.0f;
  y = 0.0f;
  z = 0.0f;
  w = 1.0f;
}

struct VecMinView {
  float x, y, z;
  void Min(VecMinView *o);
  void Max(VecMinView *o);
};

// FUNCTION: LEGOBATMAN 0x00678ce0
void VecMinView::Min(VecMinView *o) {
  NuVecMin((struct nuvec_s *)this, (struct nuvec_s *)this, (struct nuvec_s *)o);
}

// FUNCTION: LEGOBATMAN 0x00678d00
void VecMinView::Max(VecMinView *o) {
  NuVecMax((struct nuvec_s *)this, (struct nuvec_s *)this, (struct nuvec_s *)o);
}

struct Unk_00678d20_s {
  u8 unk_00[0x220];
  f32 value; // 0x220
  void Set(f32 v);
};

// FUNCTION: LEGOBATMAN 0x00678d20
void Unk_00678d20_s::Set(f32 v) { value = v; }

struct Unk_00678d30_s {
  u8 unk_00[0x38];
  i32 value; // 0x38
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00678d30
i32 Unk_00678d30_s::Get() { return value; }

struct Unk_00678d40_s {
  u8 unk_00[0x28];
  i32 value; // 0x28
  i32 *Get();
};

// FUNCTION: LEGOBATMAN 0x00678d40
i32 *Unk_00678d40_s::Get() { return &value; }

struct Unk_00678df0_s {
  u8 unk_00[0x884];
  f32 value; // 0x884
  f32 Get();
};

struct Unk_00678d50_s {
  u8 unk_00[0x8b0];
  i32 state; // 0x8b0
  i32 IsState1();
  i32 IsState2();
  i32 IsState3();
  i32 IsState4();
  i32 IsState1Or2();
  i32 IsState3Or4();
};

struct Unk_00678de0_Entry {
  u8 unk_00[0x50];
};

struct Unk_00678de0_s {
  u8 unk_00[0x370];
  Unk_00678de0_Entry entries[1]; // 0x370
  Unk_00678de0_Entry *Get(i32 i);
};

// FUNCTION: LEGOBATMAN 0x00678d50
i32 Unk_00678d50_s::IsState1() { return state == 1; }

// FUNCTION: LEGOBATMAN 0x00678d60
i32 Unk_00678d50_s::IsState2() { return state == 2; }

// FUNCTION: LEGOBATMAN 0x00678d70
i32 Unk_00678d50_s::IsState1Or2() { return state == 1 || state == 2; }

// FUNCTION: LEGOBATMAN 0x00678d90
i32 Unk_00678d50_s::IsState3() { return state == 3; }

// FUNCTION: LEGOBATMAN 0x00678da0
i32 Unk_00678d50_s::IsState4() { return state == 4; }

// FUNCTION: LEGOBATMAN 0x00678db0
i32 Unk_00678d50_s::IsState3Or4() { return state == 3 || state == 4; }

// FUNCTION: LEGOBATMAN 0x00678dd0
const char *FUN_00678dd0() {
  return "stuff/interactivedisplay/worldmap/map_pointers/map_pointers.gsc";
}

// FUNCTION: LEGOBATMAN 0x00678de0
Unk_00678de0_Entry *Unk_00678de0_s::Get(i32 i) { return &entries[i]; }

// FUNCTION: LEGOBATMAN 0x00678df0
f32 Unk_00678df0_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x00678e00
void WorldMapBase::SetAreaOpenComplete(i32 area_id, i32 open, i32 complete) {
  for (i32 i = 0; i < location_count; i++) {
    if (locations[i].area != 0 && locations[i].area->id == area_id) {
      locations[i].complete = complete;
      locations[i].open = open;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00678e50
f32 WorldMapBase::GetTotalDistance(int from, int to) {
  f32 total = 0.0f;
  int hi = to;
  int lo = from < hi ? from : hi;
  if (from > hi)
    hi = from;
  for (int i = lo; i < hi; i++) {
    if (locations[i].type != 2) {
      VuVec d = locations[i + 1].pos - locations[i].pos;
      d.z = 0.0f;
      total += d.Length();
    }
  }
  return total;
}

extern "C" i32 NuMtlSetCurrentRenderPlane(i32 render_plane);
int NuSpecialExistsFn(nuhspecial_s *sp);
extern "C" void *NuSpecialGetMtl(nuhspecial_s *special, int index);

class DynamicMaterialManager {
public:
  numtl_s *GetMaterial(char const *a, char const *b, int c);
  // GLOBAL: LEGOBATMAN 0x00ad2af8
  static DynamicMaterialManager m_oSingleton;
};

// GLOBAL: LEGOBATMAN 0x009c5a00
extern i32 g_unk009c5a00;
// GLOBAL: LEGOBATMAN 0x00968c74
extern f32 g_unk00968c74;

// FUNCTION: LEGOBATMAN 0x00678ef0
void WorldMapBase::InitializeLevel(WORLDINFO_s *world) {
  nuhspecial_s special;
  InteractiveDisplay::InitializeLevel(world);
  if (NuStrICmp((char *)world, level_name) == 0) {
    scene = NULL;
    memset(pointer_mtls, 0, sizeof(pointer_mtls));
    i32 plane = NuMtlSetCurrentRenderPlane(3);
    scene = NuGScnRead(
        &world->buf104, world->bufEnd108,
        "stuff/interactivedisplay/worldmap/map_pointers/map_pointers.gsc");
    NuMtlSetCurrentRenderPlane(plane);
    for (i32 i = 0; i < 3; i++) {
      NuSpecialFind(scene, &special, GetPointerSpecialName(world, i), 0);
      if (NuSpecialExistsFn(&special))
        pointer_mtls[i] = NuSpecialGetMtl(&special, 0);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00678fc0
void WorldMapBase::DumpLevel(WORLDINFO_s *world) {
  InteractiveDisplay::DumpLevel(world);
  if (NuStrICmp((char *)world, level_name) == 0) {
    if (scene != 0) {
      NuGScnRemove(scene);
      scene = 0;
      memset(pointer_mtls, 0, sizeof(pointer_mtls));
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00679020
void WorldMapBase::Unk00679020(i32 id, f32 duration, f32 scale) {
  fade_mode = 3;
  zoom_rate = 1.0f / f920;
  zoom_scale = scale;
  fade_duration = duration;
  fade_target = 0.0f;
  zoom_from = camera_pos;
  zoom_to = locations[id].pos;
}

// FUNCTION: LEGOBATMAN 0x006790c0
void WorldMapBase::FadeIn(f32 duration, f32 target) {
  if (duration == 0.0f) {
    alpha = 1.0f;
  } else {
    fade_duration = duration;
    fade_mode = 1;
    fade_target = -target;
    fade_from = alpha;
  }
}

// FUNCTION: LEGOBATMAN 0x00679110
void WorldMapBase::FadeOut(f32 duration) {
  if (duration == 0.0f) {
    alpha = 0.0f;
    mode = 0;
    fade_mode = 0;
  } else {
    fade_duration = duration;
    fade_mode = 2;
    fade_target = 0.0f;
    fade_from = alpha;
  }
}

struct nuhspecial_s;
nuvec_s *NuSpecialGetPos(nuhspecial_s *sp);

// FUNCTION: LEGOBATMAN 0x00679170
void WorldMapBase::Unk00679170(f32 dt) {
  VuVec v;
  VuVec out;
  VuVec tmp;
  VuVec *p;
  v = v930;
  f32 u = (f32)((GetDisplayAspectRatio() - 1.0) * 0.375);
  v.x = (f32)((v.x - 0.5) * u + 0.5);
  v.y = (f32)((v.y - 0.5) * u + 0.5);
  camera_pos = v;
  ((IDProj *)this)->Unk005c40b0(&out.x, &v.x);
  if (IsCameraTransitioning()) {
    f32 *pos = (f32 *)NuSpecialGetPos(&screen);
    tmp.x = pos[0];
    tmp.y = pos[1];
    tmp.z = pos[2];
    tmp.w = 1.0f;
    p = &tmp;
  } else {
    p = &out;
  }
  out = *p;
  v100.x = out.x;
  v100.y = out.y;
  v100.z = out.z;
  v100.w = out.w;
  f220 = 0.8f;
}

static inline f32 WMLerp(f32 a, f32 b, f32 t) {
  f32 p = (b - a) * t;
  return a + p;
}

// FUNCTION: LEGOBATMAN 0x006792c0
void WorldMapBase::UpdateFade(f32 dt) {
  i32 s = fade_mode;
  if (s == 1 || s == 2) {
    f32 a = (fade_mode == 2) ? fade_from : fade_end;
    f32 z = 0.0f;
    f32 b = (s == 1) ? fade_from : z;
    dt = fade_target + dt;
    fade_target = dt;
    f32 t = fade_duration > dt ? dt : fade_duration;
    fade_target = t;
    if (!(t < z)) {
      f32 r = t / fade_duration;
      alpha = r;
      r = WMLerp(b, a, s == 2 ? 1.0f - r : r);
      alpha = r;
      if (r == z && s == 2) {
        mode = 0;
        fade_mode = 0;
      } else if (r == fade_end && s == 1) {
        fade_mode = 0;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006793f0
void WorldMapBase::UpdateLocationNodesScale(f32 dt, i32 reset) {
  for (i32 i = 0; i < location_count; i++) {
    f32 *s = &locations[i].scale;
    if (reset) {
      *s = 0.0f;
      locations[i].scaling = 0;
    } else if (locations[i].scaling != 0) {
      *s += dt / 0.075f;
      *s = 1.0f < *s ? 1.0f : *s;
      *s = 0.0f > *s ? 0.0f : *s;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006794c0
WorldMapLocation *WorldMapBase::GetLocation(WMAREA_s const *area) {
  if (area == 0)
    return 0;
  for (u32 i = 0; i < (u32)location_count; i++) {
    if (locations[i].area == area)
      return &locations[i];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00679510
i32 IsBonusArea(WMAREA_s *area) {
  if (area->flags & 4)
    return 1;
  if (area->flags & 0x40)
    return 0;
  return area->b8e < 0;
}

// FUNCTION: LEGOBATMAN 0x00679540
i32 WorldMapBase::GetLocationId(int id) const {
  for (i32 i = 0; i < location_count; i++) {
    if (locations[i].id == id)
      return i;
  }
  return i360;
}

// FUNCTION: LEGOBATMAN 0x00679580
i32 WorldMapBase::GetLocationId(char *name) const {
  for (i32 i = 0; i < location_count; i++) {
    if (locations[i].area != 0 && NuStrICmp(name, locations[i].area->name) == 0)
      return i;
  }
  return -1;
}

// GLOBAL: LEGOBATMAN 0x00968c60
extern f32 g_unk00968c60[4];

static inline f32 WMBlend(f32 x, f32 t) {
  f32 p = (f32)((1.0 - t * 2.0) * x);
  return p + t;
}

// FUNCTION: LEGOBATMAN 0x006795e0
VuVec WorldMapBase::GetDefaultCameraPosition() const {
  f32 zmax = zoom_interactive_max;
  VuVec half;
  VuVec v;
  half.x = (f32)(g_unk00968c60[0] * 0.5);
  half.y = (f32)(g_unk00968c60[1] * 0.5);
  half.z = (f32)(g_unk00968c60[2] * 0.5);
  v.x = half.x * zmax;
  v.y = half.y * zmax;
  v.z = half.z * zmax;
  v.x = (f32)((f64)v.x / ((WorldMapBase *)this)->GetDisplayAspectRatio());
  VuVec r = v930;
  r.x = WMBlend(r.x, v.x);
  r.y = WMBlend(r.y, v.y);
  r.z = r.z + v.z;
  return r;
}

// FUNCTION: LEGOBATMAN 0x006796e0
void WorldMapBase::GetBounds(VuVec *mn, VuVec *mx) {
  i32 n = 0;
  for (i32 i = 0; i < location_count; i++) {
    if (locations[i].area != 0) {
      VuVec p = locations[i].pos;
      if (n == 0) {
        *mn = *mx = p;
      } else {
        NuVecMin((struct nuvec_s *)mn, (struct nuvec_s *)mn,
                 (struct nuvec_s *)&p);
        NuVecMax((struct nuvec_s *)mx, (struct nuvec_s *)mx,
                 (struct nuvec_s *)&p);
      }
      n++;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006797c0
i32 WorldMapBase::GetLastCompletedLocationId() const {
  i32 current = i360;
  i32 count = location_count;
  i32 last = -1;
  for (i32 i = 0; i < count; i++) {
    if (locations[i].area == 0 || (locations[i].area->flags & 4))
      break;
    if (i != current && locations[i].complete == 0)
      break;
    last = i;
  }
  return last;
}

// FUNCTION: LEGOBATMAN 0x00679810
void WorldMapBase::parse_worldmap_start(NUFPAR *fp) {
  WorldMapBase *map = pCurrentLoadDataMap;
  map->i360 = 0;
  map->location_count = 0;
  NuStrCpy(map->background_name, "");
}

// FUNCTION: LEGOBATMAN 0x00679840
void WorldMapBase::parse_worldmap_end(NUFPAR *fp) {}

// FUNCTION: LEGOBATMAN 0x00679850
void WorldMapBase::parse_levelpath(NUFPAR *fp) {
  if (NuFParGetWord(fp) && NuStrLen(fp->word_buf) < 0x40)
    NuStrCpy(pCurrentLoadDataMap->level_name, fp->word_buf);
}

// FUNCTION: LEGOBATMAN 0x006798a0
void WorldMapBase::parse_reversedirection(NUFPAR *fp) {
  pCurrentLoadDataMap->reverse_direction = 1;
}

// FUNCTION: LEGOBATMAN 0x006798b0
void WorldMapBase::parse_zoomplaybackminmax(NUFPAR *fp) {
  pCurrentLoadDataMap->zoom_playback_min = NuFParGetFloat(fp);
  pCurrentLoadDataMap->zoom_playback_max = NuFParGetFloat(fp);
}

// FUNCTION: LEGOBATMAN 0x006798e0
void WorldMapBase::parse_zoominteractiveminmax(NUFPAR *fp) {
  pCurrentLoadDataMap->zoom_interactive_min = NuFParGetFloat(fp);
  pCurrentLoadDataMap->zoom_interactive_max = NuFParGetFloat(fp);
}

// FUNCTION: LEGOBATMAN 0x00679910
void WorldMapBase::parse_pointerradius(NUFPAR *fp) {
  pCurrentLoadDataMap->pointer_radius = NuFParGetFloat(fp);
}

// FUNCTION: LEGOBATMAN 0x00679930
void WorldMapBase::parse_magnificationfactor(NUFPAR *fp) {
  pCurrentLoadDataMap->magnification = NuFParGetFloat(fp);
}

// FUNCTION: LEGOBATMAN 0x00679950
void WorldMapBase::parse_colour_mainline(NUFPAR *fp) {
  WMCOLOUR_s colour;
  colour.r = NuFParGetFloat(fp) / 255.0f;
  colour.g = NuFParGetFloat(fp) / 255.0f;
  colour.b = NuFParGetFloat(fp) / 255.0f;
  pCurrentLoadDataMap->colour_mainline = colour;
}

// FUNCTION: LEGOBATMAN 0x006799c0
void WorldMapBase::parse_colour_nextlocationnode(NUFPAR *fp) {
  WMCOLOUR_s colour;
  colour.r = NuFParGetFloat(fp) / 255.0f;
  colour.g = NuFParGetFloat(fp) / 255.0f;
  colour.b = NuFParGetFloat(fp) / 255.0f;
  pCurrentLoadDataMap->colour_nextlocation = colour;
}

// FUNCTION: LEGOBATMAN 0x00679a30
void WorldMapBase::parse_mapimagefilename(NUFPAR *fp) {
  if (NuFParGetWord(fp) && NuStrLen(fp->word_buf) < 0x40)
    NuStrCpy(pCurrentLoadDataMap->background_name, fp->word_buf);
}

// FUNCTION: LEGOBATMAN 0x00679a80
void WorldMapBase::parse_overlayimagefilename(NUFPAR *fp) {
  if (NuFParGetWord(fp) && NuStrLen(fp->word_buf) < 0x40)
    NuStrCpy(pCurrentLoadDataMap->overlay_name, fp->word_buf);
}

// FUNCTION: LEGOBATMAN 0x00679ad0
void WorldMapBase::parse_episodeid(NUFPAR *fp) {
  pCurrentLoadDataMap->episode_id = NuFParGetInt(fp);
}

// FUNCTION: LEGOBATMAN 0x00679af0
void WorldMapBase::parse_specialobjectname(NUFPAR *fp) {
  if (NuFParGetWord(fp) && NuStrLen(fp->word_buf) < 0x40 &&
      pCurrentLoadDataMap->transition_name[0] == 0)
    NuStrCpy(pCurrentLoadDataMap->transition_name, fp->word_buf);
}

// FUNCTION: LEGOBATMAN 0x00679b40
void WorldMapBase::parse_mapimageaspectratio(NUFPAR *fp) {
  pCurrentLoadDataMap->map_aspect_ratio = NuFParGetFloat(fp);
}

// FUNCTION: LEGOBATMAN 0x00679b60
WorldMapLocation &WorldMapLocation::operator=(const WorldMapLocation &o) {
  pos = o.pos;
  v10 = o.v10;
  area = o.area;
  f24 = o.f24;
  type = o.type;
  i2c = o.i2c;
  open = o.open;
  complete = o.complete;
  id = o.id;
  scale = o.scale;
  scaling = o.scaling;
  i44 = o.i44;
  return *this;
}

// FUNCTION: LEGOBATMAN 0x00679be0
void WorldMapBase::LoadSettings(char *name) {
  NUFPAR *fp = NuFParCreate(name);
  if (fp == 0) {
    Unk_00678b90(name);
    g_unk009c5870 = 1;
    return;
  }
  pCurrentLoadDataMap = this;
  NuFParPushCom(fp, g_unk00968b38);
  while (NuFParGetLine(fp)) {
    if (NuFParGetWord(fp))
      NuFParInterpretWord(fp);
  }
  NuFParDestroy(fp);
  pCurrentLoadDataMap = 0;
}

// The pointer state inside it (defined in credits_unk.cpp).

// FUNCTION: LEGOBATMAN 0x00679c70
f32 FUN_00679c70() {
  return InteractiveDisplayManager::m_oSingleton.time -
         InteractiveDisplayManager::m_oSingleton.f48;
}

// FUNCTION: LEGOBATMAN 0x00679c90
void WorldMapBase::FUN_00679c90() { UpdateLocationNodesScale(0.0f, 1); }

// FUNCTION: LEGOBATMAN 0x00679ca0
void WorldMapBase::InitializePerm(char *name, variptr_u *buffer,
                                  variptr_u *buffer_end) {
  fade_end = 1.0f;
  alpha = 1.0f;
  fade_duration = 2.0f;
  v930.y = 0.5f;
  v930.x = 0.5f;
  v930.z = 0.0f;
  mode = 0;
  fade_mode = 0;
  LoadSettings(name);
  InteractiveDisplay::InitializePerm(name, buffer, buffer_end);
  material = DynamicMaterialManager::m_oSingleton.GetMaterial(NULL, NULL, 2);
  f34c = 0.005f;
  if (g_unk009c5a00)
    f350 = g_unk00968c74;
  else
    f350 = g_unk00968c74 * 0.5;
  scene = NULL;
  memset(pointer_mtls, 0, sizeof(pointer_mtls) + sizeof(p968));
  active = 1;
}

// FUNCTION: LEGOBATMAN 0x00679d90
void WorldMapBase::ZoomFull(f32 duration) {
  fade_duration = duration;
  fade_mode = 4;
  zoom_rate = 1.0f / f920;
  zoom_scale = zoom_interactive_max;
  fade_target = 0.0f;
  zoom_from = camera_pos;
  zoom_to = GetDefaultCameraPosition();
}

// GLOBAL: LEGOBATMAN 0x00968c10
extern f32 g_unk00968c10[4];
// GLOBAL: LEGOBATMAN 0x00968c60
extern f32 g_unk00968c60[4];

// FUNCTION: LEGOBATMAN 0x00679e40
void WorldMapBase::UpdatePointer(f32 dt) {
  i950 = -1;
  hover_area = 0;
  if (IsInteractiveMode() != 0 && IsCameraTransitioning() == 0) {
    f32 a = InteractiveDisplayManager::m_oSingleton.f4c;
    f32 b = InteractiveDisplayManager::m_oSingleton.f50;
    if ((a < 0.0f && v930.x < (f64)0.1f) || (a > 0.0f && v930.x > 1.0 - 0.1f))
      a = 0.0f;
    if ((b > 0.0f && v930.y < (f64)0.1f) || (b < 0.0f && v930.y > 1.0 - 0.1f))
      b = 0.0f;
    VuVec target;
    target.x = a;
    target.y = -b;
    VuVec step;
    step.x = v940.x;
    step.y = v940.y;
    step.z = v940.z;
    target -= step;
    v940 += target * 10.0f * dt;
    v940.z = 0.0f;
    f32 len = v940.Length();
    f32 max = 0.5f;
    if (len > max) {
      f32 s = max / len;
      v940 *= s;
    }
    v930 += v940 * dt;
    VuVec limit = *(const VuVec *)g_unk00968c10;
    NuVecMax((struct nuvec_s *)&v930, (struct nuvec_s *)&v930,
             (struct nuvec_s *)&limit);
    limit = *(VuVec *)g_unk00968c60;
    NuVecMin((struct nuvec_s *)&v930, (struct nuvec_s *)&v930,
             (struct nuvec_s *)&limit);
    f32 best = 2.0f;
    for (i32 i = 0; i <= location_count; i++) {
      if (locations[i].area == 0 || i == i360)
        continue;
      if (locations[i].open == 0 && locations[i].complete == 0)
        continue;
      VuVec d = locations[i].pos - v930;
      d.z = 0.0f;
      d.x = GetDisplayAspectRatio() * d.x;
      f32 dist2 = d.LengthSq();
      if (dist2 >
          GetPointerRadiusWithMaxScale() * GetPointerRadiusWithMaxScale())
        continue;
      if (dist2 < best)
        best = dist2;
      if (dist2 == best) {
        i950 = i;
        hover_area = locations[i].area;
      }
    }
  }
  if (FUN_00679c70() > 0.0f || fade_mode == 3 || fade_mode == 4) {
    if (i950 >= 0) {
      VuVec p = locations[i950].pos;
      VuVec d = p - v930;
      v930 += d * 0.02f;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0067a360
void WorldMapBase::Update(f32 dt) {
  if (active == 0)
    return;
  InteractiveDisplay::Update(dt);
  if (Paused && !IsInteractiveMode())
    dt = 0.0f;
  UpdatePointer(dt);
  UpdateLocationNodesScale(dt, 0);
  Unk00679170(dt);
  UpdateFade(dt);
}

// FUNCTION: LEGOBATMAN 0x0067a3e0
void WorldMapBase::ToggleInteractive(int a, int b) {
  i950 = -1;
  if (IsInteractiveMode() != 0) {
    if (a != 0) {
      FadeOut(0.6f);
      fade_target = fade_target - (f64)0.2f;
      return;
    }
    mode = 0;
    return;
  }
  UpdateLocationNodesScale(0.0f, 1);
  i924 = 0;
  i32 id;
  if (GetLastCompletedLocationId() + 1 < 0)
    id = 0;
  else
    id = GetLastCompletedLocationId() + 1;
  location_idx = id;
  f8b4 = GetTotalDistance(0, location_idx);
  v940.x = 0.0f;
  v940.y = 0.0f;
  v940.z = 0.0f;
  v940.w = 1.0f;
  if (b != 0)
    v930 = locations[location_idx].pos;
  camera_pos = GetDefaultCameraPosition();
  f32 *v = &v900.x;
  v[0] = 0.0f;
  v[1] = 0.0f;
  v[2] = 0.0f;
  v[3] = 1.0f;
  mode = 1;
  fade_mode = 1;
  f920 = 1.0f / zoom_interactive_max;
  fade_end = 1.0f;
  fade_duration = 0.6f;
  fade_target = -0.0f;
  fade_from = alpha;
  Unk00679170(0.0f);
}

struct AREADATA_s;
AREADATA_s *Area_FindByName(char *name, i32 *unk);

struct WorldMapInfoView {
  i32 cur; // 0x360
  u8 pad4[0x10 - 4];
  WorldMapLocation locations[16];
  i32 count; // 0x870
};

// FUNCTION: LEGOBATMAN 0x0067a590
void WorldMapBase::parse_location(NUFPAR *fp) {
  WorldMapBase *map = pCurrentLoadDataMap;
  WorldMapInfoView *info = (WorldMapInfoView *)&map->i360;
  WorldMapLocation *loc = &info->locations[info->count];
  WorldMapLocation tmp;
  tmp.pos.z = 0.0f;
  tmp.pos.y = 0.0f;
  tmp.pos.x = 0.0f;
  tmp.v10.z = 0.0f;
  tmp.v10.y = 0.0f;
  tmp.v10.x = 0.0f;
  tmp.f24 = 20.0f;
  tmp.scale = 1.0f;
  info->count++;
  tmp.area = 0;
  tmp.complete = 0;
  tmp.open = 0;
  tmp.type = 0;
  tmp.open = 0;
  tmp.complete = 0;
  tmp.i2c = -1;
  tmp.id = -1;
  tmp.scaling = 0;
  *loc = tmp;
  loc->i44 = (i32)map;
  while (NuFParGetWord(fp) != 0) {
    if (NuStrICmp(fp->word_buf, "position") == 0) {
      loc->pos.x = NuFParGetFloat(fp);
      loc->pos.y = NuFParGetFloat(fp);
    } else if (NuStrICmp(fp->word_buf, "nameoffset") == 0) {
      loc->v10.x = NuFParGetFloat(fp);
      loc->v10.y = NuFParGetFloat(fp);
    } else if (NuStrICmp(fp->word_buf, "levelfilename") == 0 &&
               NuFParGetWord(fp) != 0) {
      loc->area = (WMAREA_s *)Area_FindByName(fp->word_buf, 0);
      if (loc->area != 0 && (loc->area->flags & 0x40) != 0)
        info->cur = info->count - 1;
    } else if (NuStrICmp(fp->word_buf, "levelloadtime") == 0) {
      loc->f24 = NuFParGetFloat(fp);
    } else if (NuStrICmp(fp->word_buf, "nextleggoby") == 0 &&
               NuFParGetWord(fp) != 0) {
      if (NuStrICmp(fp->word_buf, "GOBY_BIPED") == 0)
        loc->type = 1;
      else
        loc->type = NuStrICmp(fp->word_buf, "GOBY_TELEPORT") == 0 ? 2 : 0;
    } else if (NuStrICmp(fp->word_buf, "arriveatbycutscene") == 0) {
      loc->i2c = NuFParGetInt(fp);
    } else if (NuStrICmp(fp->word_buf, "cutscenelocationid") == 0) {
      loc->id = NuFParGetInt(fp);
    }
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_00679840(f32 *v, f32 a, i32 i) {
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
  NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_unk_00679840(f32 *v, f32 a, i32 i) {
  v[48] = NuVecMagInline(v);
}

// Keeps the vector add/sub copies above alive.
void Unk_InlineUser_AddSub_00678bf0(f32 *v) {
  NuVecAddInline(v, v + 4, v + 8);
  NuVecSubInline(v, v + 4, v + 8);
}

// Keeps the vector dot/magnitude copies above alive.
void Unk_InlineUser_Dot_00678c50(f32 *v) { v[13] = NuVecMagSqrInline(v); }

// Keeps the vector wrapper copies above alive.
void Unk_InlineUser_VecWrap_00678cb0(f32 *v) {
  NuVecMinInline(v, v + 4, v + 8);
  NuVecMaxInline(v, v + 4, v + 8);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_00678be0(f32 *v, i32 i) { NuVec4ZeroW1Inline(v + 12); }

// FUNCTION: LEGOBATMAN 0x0067a7e0
void Unk_0067a7e0(void) {}

// GLOBAL: LEGOBATMAN 0x00968b38
extern nufpcomjmp_s g_unk00968b38[17];
// GLOBAL: LEGOBATMAN 0x00968c10
extern f32 g_unk00968c10[4];
// GLOBAL: LEGOBATMAN 0x00968c60
extern f32 g_unk00968c60[4];

// GLOBAL: LEGOBATMAN 0x00968b38
nufpcomjmp_s g_unk00968b38[17] = {
    {"worldmap_start", WorldMapBase::parse_worldmap_start},
    {"worldmap_end", WorldMapBase::parse_worldmap_end},
    {"episodeid", WorldMapBase::parse_episodeid},
    {"specialobjectname", WorldMapBase::parse_specialobjectname},
    {"levelpath", WorldMapBase::parse_levelpath},
    {"reversedirection", WorldMapBase::parse_reversedirection},
    {"mapimagefilename", WorldMapBase::parse_mapimagefilename},
    {"overlayimagefilename", WorldMapBase::parse_overlayimagefilename},
    {"mapimageaspectratio", WorldMapBase::parse_mapimageaspectratio},
    {"zoomplaybackminmax", WorldMapBase::parse_zoomplaybackminmax},
    {"zoominteractiveminmax", WorldMapBase::parse_zoominteractiveminmax},
    {"pointerradius", WorldMapBase::parse_pointerradius},
    {"magnificationfactor", WorldMapBase::parse_magnificationfactor},
    {"colour_mainline", WorldMapBase::parse_colour_mainline},
    {"colour_nextlocationnode", WorldMapBase::parse_colour_nextlocationnode},
    {"location", WorldMapBase::parse_location},
    {0, 0},
};
// GLOBAL: LEGOBATMAN 0x00968c10
__declspec(align(16)) f32 g_unk00968c10[4] = {0.0f, 0.0f, 0.0f, 1.0f};
// GLOBAL: LEGOBATMAN 0x00968c60
f32 g_unk00968c60[4] = {1.0f, 1.0f, 0.0f, 1.0f};
