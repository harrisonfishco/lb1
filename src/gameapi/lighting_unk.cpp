// gameapi/lighting_unk.cpp: placed by tools/new.py; file name unproven.

#include "lighting_unk.h"
#include "../batman/pcsettings_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nu3d/nucamera.h"
#include "../nu2api/nu3d/nudynamiclight_unk.h"
#include "../nu2api/nu3d/nulightstate_unk.h"
#include "../nu2api/nu3d/nurndrlibscene.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec4.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gamecamera_unk.h"
#include "gamepads_unk.h"
#include "timer_unk.h"
#include "unk_006410f0.h"
#include <stdio.h>
#include <string.h>

// GLOBAL: LEGOBATMAN 0x00ad0bcc
static nulight_s *PCShadowCurrentLight = 0;
extern WORLDINFO_s *WORLD;

i32 Players_AveragePos(struct nuvec_s *position,
                       struct SOCKPOSITION_s *socket_position);

struct CutStopInfo_unk;
// GLOBAL: LEGOBATMAN 0x00acb71c
extern CutStopInfo_unk *g_unk00acb71c;
// GLOBAL: LEGOBATMAN 0x009cabf4
extern i32 editor_active;

struct ShadowEditor_s {
  nuvec_s direction;      // 0x00
  f32 secondary_strength; // 0x0c
  f32 spread;             // 0x10
  f32 falloff;            // 0x14
  f32 bias;               // 0x18
  f32 softness;           // 0x1c
  f32 distance20;         // 0x20
  f32 distance24;         // 0x24
  char pad28[0x34 - 0x28];
  f32 height_offset; // 0x34
};

struct ShadowLevel_s {
  char pad0[0x64];
  u32 flags; // 0x64
  char pad68[0xd4 - 0x68];
  i32 mode; // 0xd4
};

struct ShadowArea_s {
  char pad0[0x7c];
  u32 flags; // 0x7c
};

struct ShadowWorld_s {
  char pad0[0x12c];
  ShadowLevel_s *current_level; // 0x12c
  ShadowArea_s *area;           // 0x130
  char pad134[0x5284 - 0x134];
  ShadowEditor_s *shadow_editor; // 0x5284
};

// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;

struct BURN_SET;
struct BURN_PARAMETERS;
extern i32 netclient;

struct BurnParams00439fd0 {
  i32 enabled;
  i32 w1, w2, w3, w4;
  f32 intensity;
  i32 w6, w7, w8, w9, w10, w11, w12, w13, w14, w15, w16, w17, w18, w19, w20;
};
struct CutStop00439fd0 {
  char pad0[0x50];
  u32 flags;
};
struct Light00439fd0 {
  char pad0[4];
  u8 enabled;
};
struct ShadowEd00439fd0 {
  char pad0[0x28];
  f32 c0, c1, c2;
};
struct BurnWorld00439fd0 {
  char pad0[0x2aec];
  void *burnset;
};
struct CutStopInfo_unk;
extern CutStopInfo_unk *g_unk00acb71c;
extern f32 FRAMETIME;
void edrtlCalculateBurnoutEx(struct BURN_SET *set, BURN_PARAMETERS *parameters,
                             NUVEC *camera_position, f32 frame_time);
void Unk_SetPostBlock(void *unused, BURN_PARAMETERS *src);
extern "C" void NuRndrSetShadowCoefficient(i32 index, f32 value);
void UpdateShadowFlag(void);

// FUNCTION: LEGOBATMAN 0x00439fd0
void FUN_00439fd0(void *view) {
  BurnParams00439fd0 parameters;
  nuvec_s average;
  parameters.enabled = 0;
  memset(&parameters.w1, 0, 0x50);
  if (((CutStop00439fd0 *)g_unk00acb71c == NULL ||
       (((CutStop00439fd0 *)g_unk00acb71c)->flags & 0x80) == 0) &&
      ((BurnWorld00439fd0 *)WORLD)->burnset != NULL) {
    edrtlCalculateBurnoutEx(
        (struct BURN_SET *)(((BurnWorld00439fd0 *)WORLD)->burnset),
        (BURN_PARAMETERS *)&parameters,
        (nuvec_s *)(((char *)(NUVEC *)&global_camera.mtx.m30)), FRAMETIME);
  }
  if (parameters.intensity > 0.0f) {
    Unk_SetPostBlock(view, (BURN_PARAMETERS *)&parameters);
  }
  if ((Players_AveragePos(&average, NULL) != 0 || netclient != 0) &&
      ((Light00439fd0 *)PCShadowCurrentLight)->enabled != 0) {
    NuRndrSetShadowCoefficient(
        0, ((ShadowEd00439fd0 *)((ShadowWorld_s *)WORLD)->shadow_editor)->c0);
    NuRndrSetShadowCoefficient(
        1, ((ShadowEd00439fd0 *)((ShadowWorld_s *)WORLD)->shadow_editor)->c1);
    NuRndrSetShadowCoefficient(
        2, ((ShadowEd00439fd0 *)((ShadowWorld_s *)WORLD)->shadow_editor)->c2);
    UpdateShadowFlag();
  }
}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0063d930
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0063d9d0
static f32 NuCosApprox(i32 angle);

// The shared empty string, for the two arrays that copy its byte at run time.
// GLOBAL: LEGOBATMAN 0x00851479
extern const char g_str00851479[1] = "";

// TCS layout, from saga-pc legoapi/render/fx/game_deb.h
typedef struct PC_GLOBAL_LIGHTING_STATE { // size 0x78
  NUVEC ambient;                          // 0x00
  NUVEC direction[3];                     // 0x0c
  NUVEC intensity[3];                     // 0x30
  NUVEC specular_direction;               // 0x54
  i32 specular_direction_missing;         // 0x60
  NUVEC4 specular_intensity;              // 0x64
  i32 specular_intensity_present;         // 0x74
} PC_GLOBAL_LIGHTING_STATE;

struct Unk63e9b0GameChar {
  char pad0[0x13c];
  u32 f13c;
  char pad140[4];
  u32 f144;
};
struct Unk63e9b0CharData {
  char pad0[0x24];
  Unk63e9b0GameChar *game_character;
};
struct Unk63e9b0Obj {
  char pad0[0x54];
  Unk63e9b0CharData *character_data;
  char pad58[0x1fc - 0x58];
  u8 f1fc;
  char pad1fd[0x24c - 0x1fd];
  signed char f24c;
  char pad24d[0x257 - 0x24d];
  u8 dead;
  char pad258[0x5e0 - 0x258];
  nuvec_s pk_intensity[3];
  nuvec_s pk_direction[3];
  nuvec_s pk_ambient;
  char pad634[0x81c - 0x634];
  nuvec_s st_ambient;
  nuvec_s st_intensity[3];
  nuvec_s st_direction[3];
  char pad870[0x120c - 0x870];
  f32 f120c;
  char pad1210[0x1260 - 0x1210];
  f32 f1260;
  char pad1264[0x1534 - 0x1264];
  f32 f1534;
  char pad1538[0x154c - 0x1538];
  f32 f154c;
  char pad1550[0x15c6 - 0x1550];
  u8 f15c6;
  signed char f15c7;
};

// GLOBAL: LEGOBATMAN 0x008515b0
extern const f32 g_unk008515b0 = 20.0f;
// GLOBAL: LEGOBATMAN 0x009657e0
f32 g_unk009657e0 = 1.0f;
// GLOBAL: LEGOBATMAN 0x009657e4
f32 g_unk009657e4 = 1.0f;
// GLOBAL: LEGOBATMAN 0x009657e8
nuvec_s PanelLightingColours[3] = {
    {1.0f, 0.5f, 0.5f}, {0.5f, 1.0f, 0.5f}, {0.5f, 0.5f, 1.0f}};
// GLOBAL: LEGOBATMAN 0x0096580c
NUVEC g_unk0096580c[3] = {
    {-1.0f, 0.0f, 0.0f},
    {0.0f, 1.0f, 1.0f},
    {0.0f, 0.0f, -1.0f},
};
// GLOBAL: LEGOBATMAN 0x00965830
nuvec_s PanelLightingAmbient = {1.0f, 1.0f, 1.0f};
// GLOBAL: LEGOBATMAN 0x0096583c
i32 g_unk0096583c = 1;
// GLOBAL: LEGOBATMAN 0x00965840
i32 g_unk00965840 = 1;
// GLOBAL: LEGOBATMAN 0x00965844
f32 g_unk00965844 = 2.0f;
// GLOBAL: LEGOBATMAN 0x00965848
f32 g_unk00965848 = 2.0f;
// GLOBAL: LEGOBATMAN 0x0096584c
f32 g_unk0096584c = 2.0f;
// GLOBAL: LEGOBATMAN 0x00965850
i32 g_unk00965850 = 1;
// GLOBAL: LEGOBATMAN 0x00965854
NUVEC g_unk00965854 = {0.5f, 1.0f, -1.0f};
// GLOBAL: LEGOBATMAN 0x00965868
f32 g_unk00965868 = 1.0f;
// GLOBAL: LEGOBATMAN 0x0096586c
f32 g_unk0096586c = 1.0f;
// GLOBAL: LEGOBATMAN 0x00965870
f32 g_unk00965870 = 1.0f;
// GLOBAL: LEGOBATMAN 0x00965920
f32 g_unk00965920 = 4.0f;
// GLOBAL: LEGOBATMAN 0x00965924
f32 g_unk00965924 = 0.004f;
// GLOBAL: LEGOBATMAN 0x00965928
u32 g_unk00965928 = 1;
// GLOBAL: LEGOBATMAN 0x0096592c
nuvec_s g_unk0096592c = {0.0f, 1.0f};
// GLOBAL: LEGOBATMAN 0x00965938
static f32 g_unk00965938 = 5.0f;
// GLOBAL: LEGOBATMAN 0x0096593c
f32 g_unk0096593c = 1.0f;
// GLOBAL: LEGOBATMAN 0x00965940
f32 g_unk00965940 = 3.0f;
// GLOBAL: LEGOBATMAN 0x00965944
f32 g_unk00965944 = 5.0f;
// GLOBAL: LEGOBATMAN 0x00965948
f32 g_unk00965948 = 20.0f;
// GLOBAL: LEGOBATMAN 0x0096594c
f32 g_unk0096594c = -2.0f;
// GLOBAL: LEGOBATMAN 0x00965954
f32 g_unk00965954 = 0.15f; // icon dx
// GLOBAL: LEGOBATMAN 0x00965958
f32 g_unk00965958 = -0.2f; // icon dy
// GLOBAL: LEGOBATMAN 0x0096595c
f32 g_unk0096595c = 0.6f;
// GLOBAL: LEGOBATMAN 0x00965960
f32 g_unk00965960 = 0.16f; // icon size
// GLOBAL: LEGOBATMAN 0x00965964
f32 g_unk00965964 = -0.5f;
// GLOBAL: LEGOBATMAN 0x00965968
f32 g_unk00965968 = -0.5f;
// GLOBAL: LEGOBATMAN 0x00965a18
SuitRouteItemData g_unk00965a18[1] = {{{"?", "?", "?"}, {0}, "??", -1}};
// GLOBAL: LEGOBATMAN 0x00965a68
SuitRouteList g_unk00965a68 = {(SuitRouteRecord *)g_unk00965a18, 1};
// GLOBAL: LEGOBATMAN 0x00966470
i32 g_unk00966470 = -1;
// GLOBAL: LEGOBATMAN 0x00966474
i32 g_unk00966474 = -1;
// GLOBAL: LEGOBATMAN 0x00966478
i32 g_unk00966478 = -1;
// GLOBAL: LEGOBATMAN 0x00966524
f32 g_unk00966524 = 0.15f;
// GLOBAL: LEGOBATMAN 0x00966528
f32 g_unk00966528 = 0.15f;
// GLOBAL: LEGOBATMAN 0x0096652c
f32 g_unk0096652c = 5.0f;
// GLOBAL: LEGOBATMAN 0x00966530
f32 g_unk00966530 = 0.02f;
// GLOBAL: LEGOBATMAN 0x00966534
f32 g_unk00966534 = 1.0f;
// GLOBAL: LEGOBATMAN 0x009665e4
i32 g_unk009665e4 = -1;
// GLOBAL: LEGOBATMAN 0x009665e8
i32 g_unk009665e8 = -1;
// GLOBAL: LEGOBATMAN 0x009665ec
i32 DEBPAGE_AREA = -1;
// GLOBAL: LEGOBATMAN 0x009665f0
i32 g_unk009665f0 = -1;
// GLOBAL: LEGOBATMAN 0x009665f4
i32 g_unk009665f4 = -1;
// GLOBAL: LEGOBATMAN 0x009665f8
i32 g_unk009665f8 = -1;
// GLOBAL: LEGOBATMAN 0x009665fc
i32 g_unk009665fc = -1;
// GLOBAL: LEGOBATMAN 0x00966600
i32 g_unk00966600 = -1;
// GLOBAL: LEGOBATMAN 0x00966604
i32 g_unk00966604 = -1;
// GLOBAL: LEGOBATMAN 0x00966608
i32 g_unk00966608 = -1;
// GLOBAL: LEGOBATMAN 0x0096660c
i32 g_unk0096660c = -1;
// GLOBAL: LEGOBATMAN 0x00966610
i32 g_unk00966610 = -1;
// GLOBAL: LEGOBATMAN 0x00966614
i32 g_unk00966614 = -1;
// GLOBAL: LEGOBATMAN 0x00966618
i32 g_unk00966618 = -1;
// GLOBAL: LEGOBATMAN 0x0096661c
i32 g_unk0096661c = -1;
// GLOBAL: LEGOBATMAN 0x00966620
i32 g_unk00966620 = -1;
// GLOBAL: LEGOBATMAN 0x00966624
i32 g_unk00966624 = -1;
// GLOBAL: LEGOBATMAN 0x00966628
i32 g_unk00966628 = -1;
// GLOBAL: LEGOBATMAN 0x0096662c
i32 g_unk0096662c = -1;
// GLOBAL: LEGOBATMAN 0x00966630
i32 g_unk00966630 = -1;
// GLOBAL: LEGOBATMAN 0x00966634
i32 g_unk00966634 = -1;
// GLOBAL: LEGOBATMAN 0x00966638
i32 g_unk00966638 = -1;
// GLOBAL: LEGOBATMAN 0x0096663c
i32 g_unk0096663c = -1;
// GLOBAL: LEGOBATMAN 0x00966640
i32 g_unk00966640 = -1;
// GLOBAL: LEGOBATMAN 0x00966644
i32 g_unk00966644 = -1;
// GLOBAL: LEGOBATMAN 0x00966648
i32 g_unk00966648 = -1;
// GLOBAL: LEGOBATMAN 0x0096664c
i32 g_unk0096664c = -1;
// GLOBAL: LEGOBATMAN 0x00966650
i32 g_unk00966650 = -1;
// GLOBAL: LEGOBATMAN 0x00966654
i32 g_unk00966654[1] = {-1};
// GLOBAL: LEGOBATMAN 0x00966658
i32 g_unk00966658 = -1;
// GLOBAL: LEGOBATMAN 0x0096665c
i32 g_unk0096665c = -1;
// GLOBAL: LEGOBATMAN 0x00ad08c8
u8 LevelLightingData[0x2ec] = {0};
// GLOBAL: LEGOBATMAN 0x00ad0bb4
f32 g_unk00ad0bb4 = 0.0f;
// GLOBAL: LEGOBATMAN 0x00ad0bb8
f32 g_unk00ad0bb8 = 0.0f;
// GLOBAL: LEGOBATMAN 0x00ad0bbc
f32 g_unk00ad0bbc = 0.0f;
// GLOBAL: LEGOBATMAN 0x00ad0bc0
i32 (*g_unk00ad0bc0)(Unk63e9b0Obj *) = 0;
// GLOBAL: LEGOBATMAN 0x00ad0bc8
i32 g_unk00ad0bc8 = 0;
// GLOBAL: LEGOBATMAN 0x00ad0bd0
i32 g_unk00ad0bd0 = 0;
// GLOBAL: LEGOBATMAN 0x00ad0bd4
f32 g_unk00ad0bd4 = 0.0f;

void NuRndrSetDirectionalLightsPS(nuvec_s *a0, nuvec_s *a1, nuvec_s *a2,
                                  nuvec_s *a3, nuvec_s *a4, nuvec_s *a5);

void NuRndrSetAmbientLightPS(NUVEC *colour);

// GLOBAL: LEGOBATMAN 0x00ad0bd8
Collection00434630 g_unk00ad0bd8 = {0};
// GLOBAL: LEGOBATMAN 0x029f1b40
extern PcGlobalLightingState PCGlobalLightingState;

// FUNCTION: LEGOBATMAN 0x0063d9e0
static void ZeroLightSetupPrivate(NUVEC *direction0, NUVEC *colour0,
                                  NUVEC *direction1, NUVEC *colour1,
                                  NUVEC *direction2, NUVEC *colour2) {
  PCGlobalLightingState.direction[0] = *direction0;
  PCGlobalLightingState.direction[1] = *direction1;
  PCGlobalLightingState.direction[2] = *direction2;
  PCGlobalLightingState.intensity[0] = *colour0;
  PCGlobalLightingState.intensity[1] = *colour1;
  PCGlobalLightingState.intensity[2] = *colour2;
  NuRndrSetDirectionalLightsPS(direction0, colour0, direction1, colour1,
                               direction2, colour2);
}

static i32 LightingSetAmbientLight(NUVEC *ambient);

// Out-of-line copy of LightingSetAmbientLight above (its callers inline it).
// FUNCTION: LEGOBATMAN 0x0063daa0
static i32 LightingSetAmbientLight(NUVEC *ambient);
static __forceinline i32 LightingSetSpecularLight(NUVEC *direction,
                                                  NUVEC4 *intensity);

static i32 LightingSetAmbientLight(NUVEC *ambient) {
  PCGlobalLightingState.ambient = *ambient;
  return ((i32 (*)(const NUVEC *))NuRndrSetAmbientLightPS)(ambient);
}

// GLOBAL: LEGOBATMAN 0x029f1bfc
extern i32 g_unk029f1bfc;

// GLOBAL: LEGOBATMAN 0x029f1bdc
extern NUVEC g_unk029f1bdc;

// GLOBAL: LEGOBATMAN 0x029f1be8
extern i32 g_unk029f1be8;

i32 NuRndrSetSpecularLightPS(const NUVEC *direction, const NUVEC4 *intensity);

// GLOBAL: LEGOBATMAN 0x029f1bec
extern NUVEC4 g_unk029f1bec;

static __forceinline i32 LightingSetSpecularLight(NUVEC *direction,
                                                  NUVEC4 *intensity) {
  if (direction != NULL) {
    g_unk029f1bdc = *direction;
    g_unk029f1be8 = 0;
  } else {
    g_unk029f1be8 = 1;
  }
  if (intensity != NULL) {
    g_unk029f1bec = *intensity;
    g_unk029f1bfc = 1;
  } else {
    g_unk029f1bfc = 0;
  }
  return NuRndrSetSpecularLightPS(direction, intensity);
}

// FUNCTION: LEGOBATMAN 0x0063dad0
static void FUN_0063dad0(NUVEC *direction, NUVEC4 *intensity) {
  LightingSetSpecularLight(direction, intensity);
}

// FUNCTION: LEGOBATMAN 0x0063db60
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x0063db80
static void NuVec4NormInline(f32 *out, f32 *v);

// Keeps that copy alive until a real caller keeps the call.
#pragma inline_depth(0)
#pragma inline_depth()

extern NuShadowLightManagerUnk nuspecial_shadow_manager;
struct Unk_0063dda0Obj {
  char pad0[6];
  char on;
  char pad1[0x12e8 - 7];
  i32 v;
  void Activate(i32 value);
};

struct LightVec4 {
  f32 x, y, z, w;
  void SetXYZW(f32 new_x, f32 new_y, f32 new_z, f32 new_w) {
    x = new_x;
    y = new_y;
    z = new_z;
    w = new_w;
  }
};
struct Light63dba0 {
  char pad0[0x10];
  LightVec4 light_position;   // 0x10
  LightVec4 light_direction4; // 0x20
  char pad30[0xe0 - 0x30];
  NUMTX view; // 0xe0
  void SetLookAt(NUVEC *eye, NUVEC *target, NUVEC *up);
};

static void LightingLookAtD3D(NUMTX *view, NUVEC *eye, NUVEC *target,
                              NUVEC *up) {
  NuMtxLookAtD3D(view, eye, target, up);
}

static void NormaliseLightVec4(LightVec4 &destination, LightVec4 &source) {
  NuVecNorm((nuvec_s *)&destination, (nuvec_s *)&source);
  destination.w = 1.0f;
}

// FUNCTION: LEGOBATMAN 0x0063dba0
void Light63dba0::SetLookAt(NUVEC *eye, NUVEC *target, NUVEC *up) {
  light_direction4.SetXYZW(target->x - eye->x, target->y - eye->y,
                           target->z - eye->z, 0.0f);
  NormaliseLightVec4(light_direction4, light_direction4);
  light_position.SetXYZW(eye->x, eye->y, eye->z, 1.0f);
  light_position.w = 1.0f;
  LightingLookAtD3D(&view, eye, target, up);
}

struct Unk0063dc40Light {
  i32 parameter_4; // 0x00
  u8 pad4[0x120 - 4];
  f32 projection[16]; // 0x120
  void SetOrthoProjection(f32 left, f32 right, f32 bottom, f32 top,
                          f32 near_plane, f32 far_plane);
};

// FUNCTION: LEGOBATMAN 0x0063dc40
void Unk0063dc40Light::SetOrthoProjection(f32 left, f32 right, f32 bottom,
                                          f32 top, f32 near_plane,
                                          f32 far_plane) {
  parameter_4 = 0;
  NuMtxSetOrthoBlend((numtx_s *)projection, left, right, bottom, top,
                     near_plane, far_plane);
}

struct Unk63dc90Obj {
  void SetParam(i32 id, f32 v);
};

// FUNCTION: LEGOBATMAN 0x0063dc90
void Unk63dc90Obj::SetParam(i32 id, f32 v) {
  char *p = (char *)this;
  switch (id) {
  case 0:
    *(f32 *)(p + 0x160) = v;
    break;
  case 1:
    *(f32 *)(p + 0x164) = v;
    break;
  case 2:
    *(f32 *)(p + 0x168) = v;
    break;
  case 3:
    *(f32 *)(p + 0x16c) = v;
    break;
  case 6:
  case 7:
    *(f32 *)(p + 0x250) = v;
    break;
  case 8:
    *(f32 *)(p + 0x520) = v;
    break;
  case 9:
  case 10:
  case 11:
    *(f32 *)(p + 0x244) = v;
    break;
  case 15:
  case 16:
    *(f32 *)(p + 0x514) = v;
    break;
  case 12:
  case 13:
  case 14:
    *(f32 *)(p + 0x240) = v;
    break;
  case 17:
  case 18:
    *(f32 *)(p + 0x510) = v;
    break;
  case 19:
    *(f32 *)(p + 0x170) = v;
    break;
  case 20:
    *(f32 *)(p + 0x174) = v;
    break;
  }
}
// FUNCTION: LEGOBATMAN 0x0063dda0
void Unk_0063dda0Obj::Activate(i32 value) {
  if (on) {
    ((InstSurfSlots *)&nuspecial_shadow_manager)->Add((InstSurfSlot *)this);
    v = value;
    currentScene.dyn_light_count = 1;
  }
}

// FUNCTION: LEGOBATMAN 0x0063ddd0
void Unk_0063ddd0(void) {}

// from saga-pc legoapi/lighting.cpp
// FUNCTION: LEGOBATMAN 0x0063dde0
void SetLights(NUVEC *colour0, NUVEC *direction0, NUVEC *colour1,
               NUVEC *direction1, NUVEC *colour2, NUVEC *direction2,
               NUVEC *ambient) {
  ZeroLightSetupPrivate(direction0, colour0, direction1, colour1, direction2,
                        colour2);
  LightingSetAmbientLight(ambient);
}

extern nuvec_s APIObjectZeroMomentumPC;

// GLOBAL: LEGOBATMAN 0x009695f8
extern NUVEC LightingUnitDirection;

void rtlResetEx(char *o, i32 flag);
void rtlApplySetScale(void *a, struct RtlSrchView *p, void *c, i32 d, void *e,
                      f32 f, i32 g);
f32 rtlSpecularValue(char *p);
void Unk_0058cbc0(char *p, f32 v);
void FUN_0058c4f0(char *obj);
void FUN_0063de30(void *a, f32 b);
void SetLights_Specular_RTLDATA(void *a, f32 b);
struct LvlAmbient4 {
  f32 x, y, z, w;
};
i32 NuRndrSetAmbientLightSpecular(const nuvec4_s *colour);

struct Unk63de30Buf {
  int d[0xbb];
};
void FUN_0058c440(char *obj);

// FUNCTION: LEGOBATMAN 0x0063de30
void FUN_0063de30(void *a, f32 b) {
  Unk63de30Buf local = *(Unk63de30Buf *)a;
  f32 *p = (f32 *)&local;
  p[0x2c] *= b;
  p[0x2d] *= b;
  p[0x2e] *= b;
  p[0x2f] *= b;
  p[0x30] *= b;
  p[0x31] *= b;
  p[0x32] *= b;
  p[0x33] *= b;
  p[0x34] *= b;
  p[0x3e] *= b;
  p[0x3f] *= b;
  p[0x40] *= b;
  FUN_0058c440((char *)&local);
}

void FUN_0058c4b0(char *obj);

// FUNCTION: LEGOBATMAN 0x0063df30
void SetLights_Specular_RTLDATA(void *a, f32 b) {
  Unk63de30Buf local = *(Unk63de30Buf *)a;
  f32 *p = (f32 *)&local;
  p[0x2c] *= b;
  p[0x2d] *= b;
  p[0x2e] *= b;
  p[0x2f] *= b;
  p[0x30] *= b;
  p[0x31] *= b;
  p[0x32] *= b;
  p[0x33] *= b;
  p[0x34] *= b;
  p[0x3e] *= b;
  p[0x3f] *= b;
  p[0x40] *= b;
  FUN_0058c4b0((char *)&local);
}

// FUNCTION: LEGOBATMAN 0x0063e030
void SetLevelLights(void *set, f32 scale) {
  f32 old_specular = rtlSpecularValue(((char *)LevelLightingData));
  LvlAmbient4 ambient;
  rtlResetEx((char *)(((char *)LevelLightingData)), 1);
  ((void (*)(void *, void *, void *, i32, i32, f32, i32))rtlApplySetScale)(
      set, ((char *)LevelLightingData), (NUVEC *)&global_camera.mtx.m30, 0,
      0x10, 1.0f, 2);
  SetLights_Specular_RTLDATA(((char *)LevelLightingData), scale);
  ((void (*)(void *, void *, void *, i32, i32, f32, i32))rtlApplySetScale)(
      set, ((char *)LevelLightingData), (NUVEC *)&global_camera.mtx.m30, 0,
      0x10, 1.0f, 0);
  if (rtlSpecularValue(((char *)LevelLightingData)) == 0.0f) {
    Unk_0058cbc0(((char *)LevelLightingData), old_specular);
  }
  FUN_0063de30(((char *)LevelLightingData), scale);
  FUN_0058c4f0(((char *)LevelLightingData));
  ambient.x = ((f32 *)&LevelLightingData[0xf8])[0] * scale;
  ambient.y = ((f32 *)&LevelLightingData[0xf8])[1] * scale;
  ambient.z = ((f32 *)&LevelLightingData[0xf8])[2] * scale;
  ambient.w = 128.0f;
  NuRndrSetAmbientLightSpecular((const nuvec4_s *)&ambient);
}
static void FUN_0063dad0(NUVEC *direction, NUVEC4 *intensity);

// Keeps FUN_0063dad0 alive and static until its caller is in this file.
void Unk_InlineUser_0063dad0(NUVEC *a, NUVEC4 *b, NUVEC *c, NUVEC4 *d) {
  FUN_0063dad0(a, b);
  FUN_0063dad0(c, d);
}

static __forceinline void PanelLightScale(NUVEC *out, const NUVEC *in, f32 s) {
  out->x = in->x * s;
  out->y = in->y * s;
  out->z = in->z * s;
}

// from saga-pc legoapi/lighting.cpp SetPanelLights
// FUNCTION: LEGOBATMAN 0x0063e140
void FUN_0063e140(f32 intensity) {
  NUVEC colours[3];
  NUVEC ambient;
  NUVEC *selected_colours;
  NUVEC *selected_ambient;
  intensity *= 0.5;
  if (intensity != 1.0f) {
    i32 i = 0;
    do {
      PanelLightScale(&colours[i], &PanelLightingColours[i], intensity);
      i++;
    } while (i < 3);
    PanelLightScale(&ambient, &PanelLightingAmbient, intensity);
    selected_colours = colours;
    selected_ambient = &ambient;
  } else {
    selected_colours = PanelLightingColours;
    selected_ambient = &PanelLightingAmbient;
  }
  ZeroLightSetupPrivate(&g_unk0096580c[0], &selected_colours[0],
                        &g_unk0096580c[1], &selected_colours[1],
                        &g_unk0096580c[2], &selected_colours[2]);
  LightingSetAmbientLight(selected_ambient);
  LightingSetSpecularLight(&g_unk00965854, NULL);
}

// FUNCTION: LEGOBATMAN 0x0063e260
void FUN_0063e260(void *c, void *b, void *a) {
  rtlResetEx((char *)b, 1);
  if (c != NULL) {
    ((void (*)(void *, void *, void *, i32, i32, f32, i32))rtlApplySetScale)(
        a, b, c, 0, -1, 1.0f, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x0063e2a0
const char *FUN_0063e2a0(void) { return ""; }

// FUNCTION: LEGOBATMAN 0x0063e2b0
char *rtlGetEnvSceneName(void) { return WORLD->config_file; }

// FUNCTION: LEGOBATMAN 0x0063e2c0
void *FUN_0063e2c0(void) { return WORLD->rtl_set; }

// from saga-pc legoapi/lighting.cpp
// FUNCTION: LEGOBATMAN 0x0063e2d0
void SetZeroLights(void) {
  NUVEC black = {0, 0, 0};
  ZeroLightSetupPrivate(&LightingUnitDirection, &black, &LightingUnitDirection,
                        &black, &LightingUnitDirection, &black);
  LightingSetAmbientLight(&APIObjectZeroMomentumPC);
}

void NuLightSpotFadeSet(u32 fade);

struct nulight_s;

void NuSpecialAddShadowLight(nulight_s *light);

struct ShadowLightView {
  char pad0[4];
  char flag;
};
struct ShadowModeView {
  char pad0[0xd4];
  int mode;
};
struct ShadowObjView {
  char pad0[0x12c];
  ShadowModeView *info;
};

struct GameObject_s;
extern GameObject_s *Player[8];
struct Unk63f480Player {
  char pad0[0x1fc];
  u32 flags;
  char pad200[0x7fc - 0x200];
  nuvec_s pos;
  f32 f808;
};

extern i32 SetUnk0095e230(i32 value);

struct Unk2ec {
  int d[0xbb];
};
// FUNCTION: LEGOBATMAN 0x0063e330
void FUN_0063e330(void *c, f32 f, void *a, void *buf) {
  Unk2ec local;
  if (buf == NULL) {
    buf = &local;
  }
  memset(buf, 0, 0x2ec);
  rtlResetEx((char *)buf, 1);
  SetUnk0095e230(0);
  ((void (*)(void *, void *, void *, i32, i32, f32, i32))rtlApplySetScale)(
      a, buf, c, 0, -1, f, 0);
  SetUnk0095e230(1);
  FUN_0058c440((char *)buf);
}

i32 NuFileExists(char *name);
void *rtlLoadSet(const char *path, variptr_u *buffer_, void *buffer_end);
struct BURN_SET *edrtlBurnoutLoad(char *filename, VARIPTR *buffer,
                                  i32 unused_end);

// FUNCTION: LEGOBATMAN 0x0063e3b0
void LoadLights(WORLDINFO_s *world, char *path) {
  char filename[256];
  sprintf(filename, "%s.rtl", path);
  if (NuFileExists(filename)) {
    world->rtl_set = ((void *(*)(char *, variptr_u *, variptr_u))rtlLoadSet)(
        filename, &world->buf104, world->bufEnd108);
  } else {
    world->rtl_set = ((void *(*)(char *, variptr_u *, variptr_u))rtlLoadSet)(
        "levels\\default.rtl", &world->buf104, world->bufEnd108);
  }
  sprintf(filename, "%s.bur", path);
  world->burnset =
      ((void *(*)(char *, variptr_u *, variptr_u))edrtlBurnoutLoad)(
          filename, &world->buf104, world->bufEnd108);
}

i32 rtlDynamicAlloc(void);
i32 rtlDynamicSetType(i32 id, i32 type);
i32 rtlDynamicEnable(i32 id, i32 enabled);

// FUNCTION: LEGOBATMAN 0x0063e470
void InitGameObjectLights(void) {
  for (i32 i = 0; i < 64; ++i) {
    Obj[i].dynamic_light_id = -1;
    for (i32 j = 0; j < 2; j++) {
      if (Obj[i].lights[j].light != 0) {
        NuDynamicLight::destroy(Obj[i].lights[j].light);
        Obj[i].lights[j].light = 0;
      }
    }
  }
  GameObject_s *object = Obj;
  for (i32 i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
    if ((object->flags1fc & 1) && (object->flags1fc & 0x1000)) {
      object->dynamic_light_id = rtlDynamicAlloc();
      if (object->dynamic_light_id != -1) {
        rtlDynamicSetType(object->dynamic_light_id, 2);
        rtlDynamicEnable(object->dynamic_light_id, 0);
      }
    }
  }
}

extern "C" void rtlDynamicFree(i32 id);

// FUNCTION: LEGOBATMAN 0x0063e540
void FreeGameObjectLights() {
  i32 i = 0;
  GameObject_s *object = Obj;
  for (; i < HIGHGAMEOBJECT; ++i, ++object) {
    if ((object->flags1fc & 1) && (object->flags1fc & 0x1000)) {
      if (object->dynamic_light_id != -1) {
        rtlDynamicFree(object->dynamic_light_id);
        object->dynamic_light_id = -1;
      }
      for (i32 j = 0; j < 2; j++) {
        if (object->lights[j].light != 0) {
          NuDynamicLight::destroy(object->lights[j].light);
          object->lights[j].light = 0;
        }
      }
    }
  }
}

struct PcShadowLightView {
  i32 f0;
  u8 pad4;
  u8 b5;
  u8 b6;
  char pad7[0x119];
  f32 mtx[16];
};
extern "C" PcShadowLightView *FUN_00735140(void);
extern "C" void NuDynamicLightSetParameterf(void *light, i32 idx, f32 v);

struct LgoWorld140 {
  char pad0[0x20c];
  void *f20c;
};
struct WorldView140 {
  char pad0[0x140];
  LgoWorld140 *p140;
  char pad144[0x5380 - 0x144];
  f32 amb[3];
  f32 scale;
};
struct LgoObj {
  char pad0[0x80];
  nuvec_s pos;
  char pad8c[0x530 - 0x8c];
  char packet[0xb0];
  nuvec_s pk_intensity[3];
  nuvec_s pk_direction[3];
  nuvec_s pk_ambient;
  char pad634[0x81c - 0x634];
  nuvec_s st_ambient;
  nuvec_s st_intensity[3];
  nuvec_s st_direction[3];
  char pad870[0x1410 - 0x870];
  u32 flags;
};
struct WORLDINFO_s;
extern i32 FUN_00703d20(void *a, nuvec_s *b, nuvec_s *c, nuvec_s *d);
f32 SeekValF(f32 current, f32 target, f32 rate);

// FUNCTION: LEGOBATMAN 0x0063e5d0
void LightGameObject(LgoObj *object, void *set) {
  i32 index;
  rtlResetEx((char *)object->packet, 1);
  if (((WorldView140 *)WORLD)->p140 != NULL &&
      ((WorldView140 *)WORLD)->p140->f20c != NULL) {
    if (FUN_00703d20(((WorldView140 *)WORLD)->p140->f20c, &object->pos,
                     object->pk_intensity, object->pk_direction) != 0) {
      object->pk_intensity[0].x *= ((WorldView140 *)WORLD)->scale;
      object->pk_intensity[0].y *= ((WorldView140 *)WORLD)->scale;
      object->pk_intensity[0].z *= ((WorldView140 *)WORLD)->scale;
      object->pk_intensity[1].x *= ((WorldView140 *)WORLD)->scale;
      object->pk_intensity[1].y *= ((WorldView140 *)WORLD)->scale;
      object->pk_intensity[1].z *= ((WorldView140 *)WORLD)->scale;
      object->pk_intensity[2].x *= ((WorldView140 *)WORLD)->scale;
      object->pk_intensity[2].y *= ((WorldView140 *)WORLD)->scale;
      object->pk_intensity[2].z *= ((WorldView140 *)WORLD)->scale;
      object->pk_ambient.x = ((WorldView140 *)WORLD)->amb[0];
      object->pk_ambient.y = ((WorldView140 *)WORLD)->amb[1];
      object->pk_ambient.z = ((WorldView140 *)WORLD)->amb[2];
    } else {
      ((void (*)(void *, void *, void *, i32, i32, f32, i32))rtlApplySetScale)(
          set, object->packet, &object->pos, 0, -1, 1.0f, 0);
    }
  } else {
    ((void (*)(void *, void *, void *, i32, i32, f32, i32))rtlApplySetScale)(
        set, object->packet, &object->pos, 0, -1, 1.0f, 0);
  }
  if (object->flags & 0x800) {
    object->st_ambient = object->pk_ambient;
  } else {
    object->st_ambient.x =
        SeekValF(object->st_ambient.x, object->pk_ambient.x, 5.0f);
    object->st_ambient.y =
        SeekValF(object->st_ambient.y, object->pk_ambient.y, 5.0f);
    object->st_ambient.z =
        SeekValF(object->st_ambient.z, object->pk_ambient.z, 5.0f);
  }
  for (index = 0; index < 3; ++index) {
    if (object->flags & 0x800) {
      object->st_intensity[index] = object->pk_intensity[index];
      object->st_direction[index] = object->pk_direction[index];
    } else {
      object->st_intensity[index].x = SeekValF(
          object->st_intensity[index].x, object->pk_intensity[index].x, 5.0f);
      object->st_intensity[index].y = SeekValF(
          object->st_intensity[index].y, object->pk_intensity[index].y, 5.0f);
      object->st_intensity[index].z = SeekValF(
          object->st_intensity[index].z, object->pk_intensity[index].z, 5.0f);
      object->st_direction[index].x = SeekValF(
          object->st_direction[index].x, object->pk_direction[index].x, 5.0f);
      object->st_direction[index].y = SeekValF(
          object->st_direction[index].y, object->pk_direction[index].y, 5.0f);
      object->st_direction[index].z = SeekValF(
          object->st_direction[index].z, object->pk_direction[index].z, 5.0f);
    }
    if (object->st_direction[index].x != 0.0f ||
        object->st_direction[index].y != 0.0f ||
        object->st_direction[index].z != 0.0f) {
      NuVecNorm(&object->st_direction[index], &object->st_direction[index]);
    } else {
      object->st_direction[index] = object->pk_direction[index];
    }
  }
  object->flags &= ~0x800u;
}
struct Unk63e9b0Owner {
  Unk63e9b0Obj *owner;
};

i32 qrand(void);
unsigned __int64 Cheats_CheckFlags(unsigned __int64 flags);

// FUNCTION: LEGOBATMAN 0x0063e9b0
extern "C" void FUN_0063e9b0(Unk63e9b0Owner *object) {
  Unk63e9b0Obj *owner = object->owner;
  nuvec_s ambient;
  nuvec_s intensity[3];
  nuvec_s direction[3];
  f32 red;
  f32 green;
  f32 blue;
  i32 index;
  if (Cheats_CheckFlags(1) != 0) {
    SetZeroLights();
    return;
  }
  if (owner->dead != 0) {
    SetLights(&owner->pk_intensity[0], &owner->pk_direction[0],
              &owner->pk_intensity[1], &owner->pk_direction[1],
              &owner->pk_intensity[2], &owner->pk_direction[2],
              &owner->pk_ambient);
    return;
  }
  red = green = blue = 1.0f;
  ambient = owner->st_ambient;
  intensity[0] = owner->st_intensity[0];
  direction[0] = owner->st_direction[0];
  intensity[1] = owner->st_intensity[1];
  direction[1] = owner->st_direction[1];
  intensity[2] = owner->st_intensity[2];
  direction[2] = owner->st_direction[2];
  if (g_unk00965868 == 1.0f && g_unk0096586c == 1.0f && g_unk00965870 == 1.0f) {
    if (owner->f154c > 0.0f) {
      f32 flash = (f32)(owner->f154c / (f64)0.4f);
      if (owner->character_data->game_character->f144 & 0x10000000) {
        flash = (f32)(flash + 1.0);
        red = flash;
        green = flash;
        blue = flash;
      } else {
        red = (f32)(((f64)g_unk00965844 - 1.0) * flash + 1.0);
        green = (f32)(((f64)g_unk00ad0bb4 - 1.0) * flash + 1.0);
        blue = (f32)(((f64)g_unk00ad0bb8 - 1.0) * flash + 1.0);
      }
    } else if (g_unk00965840 != 0 && (owner->f1fc & 0x80) &&
               owner->f120c > 0.0f &&
               (owner->f120c >= 2.0f ||
                (f64)NuFmod(owner->f120c, 0.4f) >= (f64)0.2f)) {
      if (owner->f24c == 1) {
        red = 1.7f;
        green = 2.0f;
        blue = 1.4f;
      } else {
        red = 1.4f;
        green = 1.85f;
        blue = 2.0f;
      }
    } else if ((owner->character_data->game_character->f13c & 0x8000) &&
               !(owner->f1fc & 0x80)) {
      red = 1.4f;
      green = 1.85f;
      blue = 2.0f;
    } else if (g_unk00ad0bc0 != NULL && g_unk00ad0bc0(owner) != 0) {
      f32 flicker = qrand() < 0x8000 ? 1.0f : 0.25f;
      if (owner->character_data->game_character->f144 & 0x10000000) {
        blue = flicker + flicker;
        red = green = blue;
      } else {
        red = g_unk00ad0bbc * flicker;
        green = g_unk00965848 * flicker;
        blue = g_unk0096584c * flicker;
      }
    } else if (owner->f1260 > 0.0f) {
      i32 angle = (i32)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) *
                        2.0f * 65536.0);
      red = green = blue =
          (f32)(NuSinApprox(angle) * (owner->f1260 * 0.5) + 1.0);
    } else if (g_unk0096583c != 0 && (owner->f1fc & 0x80) &&
               owner->f15c7 == 1 && owner->f15c6 > 1 && owner->f154c < -0.5f) {
      f32 flash = (f32)((1.0 - NuCosApprox(-(i32)(((1.0f - -owner->f154c) +
                                                   (1.0f - -owner->f154c)) *
                                                  -65536.0))) *
                        0.5 * (f64)0.333f);
      red = (f32)(((f64)g_unk00965844 - 1.0) * flash + 1.0);
      green = (f32)(((f64)g_unk00ad0bb4 - 1.0) * flash + 1.0);
      blue = (f32)(((f64)g_unk00ad0bb8 - 1.0) * flash + 1.0);
    } else if (owner->f1534 > 0.0f && owner->f24c != -1) {
      u16 angle =
          (u16)(NuFmod((f32)(2.5 - owner->f1534), 0.5f) * 2.0f * 65536.0);
      red = green = blue = (f32)(NuSinApprox(angle) + 1.0);
    }
  } else {
    red = g_unk00965868;
    green = g_unk0096586c;
    blue = g_unk00965870;
    g_unk00965868 = g_unk0096586c = g_unk00965870 = 1.0f;
  }
  if (owner->character_data->game_character->f13c & 0x8000) {
    red *= g_unk009657e0;
    if (red > 2.0f) {
      red = 2.0f;
    }
    green *= g_unk009657e0;
    if (green > 2.0f) {
      green = 2.0f;
    }
    blue *= g_unk009657e0;
    if (blue > 2.0f) {
      blue = 2.0f;
    }
  }
  if (red != 1.0f) {
    ambient.x *= red;
    for (index = 0; index < 3; ++index) {
      intensity[index].x *= red;
    }
  }
  if (green != 1.0f) {
    ambient.y *= green;
    for (index = 0; index < 3; ++index) {
      intensity[index].y *= green;
    }
  }
  if (blue != 1.0f) {
    ambient.z *= blue;
    for (index = 0; index < 3; ++index) {
      intensity[index].z *= blue;
    }
  }
  ZeroLightSetupPrivate(&direction[0], &intensity[0], &direction[1],
                        &intensity[1], &direction[2], &intensity[2]);
  LightingSetAmbientLight(&ambient);
}

struct Unk63f0f0Block {
  i32 active;
  f32 f1;
  f32 f2;
  f32 f3;
  u32 f4;
  u32 f5;
};
f32 NuCameraFOVToFocalLen(f32 fov);
extern "C" f32 NuCameraCalcAperture(f32 focal, f32 root);
struct nucamera_s;
nucamera_s *NuCameraGetAxes(void);
numtx_s *NuCameraGetMtx(void);
void NuVecInvMtxRotateTranslate_00692400(nuvec_s *out, nuvec_s *v, numtx_s *m);
void Unk_007149e0(NU_POST_DOF_PARAMETERS *src);
// GLOBAL: LEGOBATMAN 0x00ad7555
extern u8 CutSceneCameraCTRL;
// GLOBAL: LEGOBATMAN 0x00ad7556
extern u8 cutscenecam_usefocusloc;
// GLOBAL: LEGOBATMAN 0x00ad7558
extern i32 cutscenecamchange;
// GLOBAL: LEGOBATMAN 0x00a97c40
extern f32 dof_fstop;
// GLOBAL: LEGOBATMAN 0x009c5828
extern i32 MiniCutCam;
// GLOBAL: LEGOBATMAN 0x00ad7568
extern f32 cutscenecam_fstop;
// GLOBAL: LEGOBATMAN 0x00ad755c
extern f32 cutscenecam_focalLength;
// GLOBAL: LEGOBATMAN 0x00ad7560
extern f32 cutscenecam_focusDistance;
// GLOBAL: LEGOBATMAN 0x00ad7510
extern nuvec_s cutscenecam_focusloc;

// GLOBAL: LEGOBATMAN 0x0086e14c
static const f32 g_unk0086e14c = 22.0f;
// FUNCTION: LEGOBATMAN 0x0063f0f0
void FUN_0063f0f0(void) {
  Unk63f0f0Block blk;
  nuvec_s pos;
  f32 target;
  blk.active = 0;
  if (g_unk00acb71c != 0) {
    blk.f4 = g_unk00965928;
  } else {
    blk.f4 = 1;
  }
  blk.f5 = (g_unk00acb71c == 0);
  if (CutSceneCameraCTRL == 0 && cutscenecamchange <= 0) {
    if (Players_AveragePos(&pos, 0) != 0 || editor_active != 0) {
      if (g_unk00ad0bc8 != 0) {
        g_unk00ad0bd4 = dof_fstop;
        g_unk00ad0bc8 = 0;
      }
      target = MiniCutCam != 0 ? 23.0f : dof_fstop;
      g_unk00ad0bd4 = (target - g_unk00ad0bd4) * 0.00390625 + g_unk00ad0bd4;
      if (g_unk00ad0bd4 > 0.0f && g_unk00ad0bd4 < g_unk0086e14c) {
        blk.f3 = NuVecDist(&GameCam->position, &pos, 0);
        blk.f2 = NuCameraFOVToFocalLen(global_camera.fov);
        blk.f1 = NuCameraCalcAperture(blk.f2, g_unk00ad0bd4);
        blk.f2 = g_unk00965924 * blk.f2;
        blk.active = 1;
        blk.f1 = g_unk00965920 * blk.f1;
      }
    }
  } else {
    cutscenecamchange -= 1;
    if (!(cutscenecam_fstop > 1.0f))
      return;
    if (!(cutscenecam_fstop < g_unk008515b0))
      return;
    blk.f2 = cutscenecam_focalLength;
    if (cutscenecam_usefocusloc != 0) {
      NuVecInvMtxRotateTranslate_00692400(&pos, &cutscenecam_focusloc,
                                          (numtx_s *)NuCameraGetMtx());
      blk.f3 = pos.z;
    } else {
      blk.f3 = cutscenecam_focusDistance * 10.0;
    }
    if (blk.f3 > 0.0f) {
      blk.f1 = NuCameraCalcAperture(blk.f2, cutscenecam_fstop);
      blk.active = 1;
    }
  }
  if (blk.active != 0) {
    Unk_007149e0((NU_POST_DOF_PARAMETERS *)&blk);
  }
}

// FUNCTION: LEGOBATMAN 0x0063f340
void FUN_0063f340(void) {
  PcShadowLightView *l = FUN_00735140();
  *(PcShadowLightView **)&PCShadowCurrentLight = l;
  l->b5 = 0;
  ((PcShadowLightView *)PCShadowCurrentLight)->b6 = 1;
  NuDynamicLightSetParameterf(PCShadowCurrentLight, 0, 0.85f);
  NuDynamicLightSetParameterf(PCShadowCurrentLight, 1, 3.5f);
  NuDynamicLightSetParameterf(PCShadowCurrentLight, 2, 0.4f);
  NuDynamicLightSetParameterf(PCShadowCurrentLight, 3, 0.2f);
  NuDynamicLightSetParameterf(PCShadowCurrentLight, 0xe, 0.0001f);
  NuDynamicLightSetParameterf(PCShadowCurrentLight, 0xb, 0.0001f);
  NuDynamicLightSetParameterf(PCShadowCurrentLight, 0x12, 0.0001f);
  NuDynamicLightSetParameterf(PCShadowCurrentLight, 0x10, 0.0001f);
  PcShadowLightView *p = (PcShadowLightView *)PCShadowCurrentLight;
  p->f0 = 0;
  NuMtxSetOrthoBlend((numtx_s *)p->mtx, -60.0f, 60.0f, -60.0f, 60.0f, 0.0f,
                     300.0f);
}

// FUNCTION: LEGOBATMAN 0x0063f480
static i32 FUN_0063f480(nuvec_s *out, f32 *min_val) {
  *out = APIObjectZeroMomentumPC;
  *min_val = -1.0f;
  i32 n = 0;
  for (void **pp = (void **)Player; (i32)pp < (i32)(((void **)Player) + 2);
       pp++) {
    if (*pp != 0 && (((Unk63f480Player *)*pp)->flags & 0x80) != 0) {
      NuVecAdd(out, out, &((Unk63f480Player *)*pp)->pos);
      f32 v = (*min_val > ((Unk63f480Player *)*pp)->f808)
                  ? *min_val
                  : ((Unk63f480Player *)*pp)->f808;
      n++;
      *min_val = v;
    }
  }
  if (n > 0) {
    NuVecScale(out, out, 1.0f / (f32)n);
  }
  return n;
}

#undef SHADOW_WORLD
#undef SHADOW_LIGHT

// FUNCTION: LEGOBATMAN 0x0063f540
void ShadowLightSetFlag(ShadowObjView *obj) {
  switch (obj->info->mode) {
  case 0: {
    ShadowLightView *l = (ShadowLightView *)PCShadowCurrentLight;
    if (l != NULL) {
      l->flag = 1;
    }
    break;
  }
  case 2: {
    ShadowLightView *l = (ShadowLightView *)PCShadowCurrentLight;
    if (l != NULL) {
      l->flag = 0;
    }
    break;
  }
  }
}

#define SHADOW_WORLD ((ShadowWorld_s *)WORLD)
#define SHADOW_LIGHT ((Unk63dc90Obj *)PCShadowCurrentLight)

struct Unk736ba0 {
  void FUN_00736ba0(void *camera, f32 *splits, i32 count);
};

f32 NuPowCached(f32 value, f32 power);
// GLOBAL: LEGOBATMAN 0x00a96128
extern nucamera_s *pNuCam;

// from saga-pc legoapi/lighting.cpp SetShadowLight
// FUNCTION: LEGOBATMAN 0x0063f580
void SetShadowLight(void) {
  nuvec_s center;
  nuvec_s target;
  nuvec_s eye;
  nuvec_s direction;
  nuvec_s camera_position;
  __declspec(align(16)) NUVEC4 view_direction;
  f32 secondary_strength;
  void *camera;
  if (g_unk00acb71c != 0) {
    NUMTX *current = (NUMTX *)NuCameraGetAxes();
    center.x = (f64)current->m20 * 2.0 + current->m30;
    center.y = (f64)current->m21 * 2.0 + current->m31;
    center.z = (f64)current->m22 * 2.0 + current->m32;
    g_unk0096594c = -2.0f;
  } else {
    if (Players_AveragePos(&center, 0) == 0) {
      if (PCShadowCurrentLight != NULL) {
        ((ShadowLightView *)PCShadowCurrentLight)->flag = 0;
      }
      return;
    }
    g_unk0096594c = SHADOW_WORLD->shadow_editor->height_offset;
  }
  ((ShadowLightView *)PCShadowCurrentLight)->flag = 1;
  if (SHADOW_WORLD->shadow_editor == NULL) {
    ((ShadowLightView *)PCShadowCurrentLight)->flag = 0;
    return;
  }
  switch (SHADOW_WORLD->current_level->mode) {
  case 0:
    ((ShadowLightView *)PCShadowCurrentLight)->flag = 1;
    break;
  case 2:
    ((ShadowLightView *)PCShadowCurrentLight)->flag = 0;
    break;
  }
  target.x = center.x;
  target.y = g_unk0096594c + center.y;
  target.z = center.z;
  i32 alternate = SHADOW_WORLD != NULL && SHADOW_WORLD->area != NULL &&
                  (SHADOW_WORLD->area->flags & 0x100) != 0 &&
                  (SHADOW_WORLD->current_level->flags & 0x400) == 0;
  if (g_unk00acb71c != 0) {
    direction = SHADOW_WORLD->shadow_editor->direction;
    secondary_strength = SHADOW_WORLD->shadow_editor->secondary_strength;
    eye = center;
    eye.x -= g_unk00965948 * direction.x;
    eye.y -= g_unk00965948 * direction.y;
    eye.z -= g_unk00965948 * direction.z;
  } else if (FUN_0063f480(&direction, &secondary_strength) != 0 &&
             secondary_strength >= 0.0f) {
    NuVecAdd(&direction, &direction, &SHADOW_WORLD->shadow_editor->direction);
    NuVecNorm(&direction, &direction);
    eye = center;
    eye.x -= g_unk00965948 * direction.x;
    eye.y -= g_unk00965948 * direction.y;
    eye.z -= g_unk00965948 * direction.z;
  } else {
    eye = *&GameCam->position;
    eye.x = (f64)eye.x - 1.2000000476837158;
    eye.y = g_unk00965944;
    eye.z = (f64)eye.z - 1.5;
  }
  if (alternate) {
    secondary_strength = 0.5f;
  }
  if (g_unk00acb71c != 0) {
    char *game_cam = (char *)GameCam;
    f32 forward_y = *(f32 *)(game_cam + 0xdc);
    f32 forward_z = *(f32 *)(game_cam + 0xe0);
    view_direction.x = *(f32 *)(game_cam + 0xd8);
    view_direction.y = forward_y;
    view_direction.z = forward_z;
    view_direction.w = 1.0f;
    camera_position = *(nuvec_s *)(game_cam + 0xe8);
    camera = (void *)pNuCam;
  } else {
    NuVecSub((nuvec_s *)&view_direction, &GameCam->target, &GameCam->position);
    camera_position = *&GameCam->position;
    camera = (void *)pNuCam;
  }
  NuVecNorm((nuvec_s *)&view_direction, (nuvec_s *)&view_direction);
  view_direction.w = 1.0f;
  f64 weight =
      1.0 < 1.0 + (f64)view_direction.y ? 1.0 : 1.0 + (f64)view_direction.y;
  NuVecDist(&camera_position, &target, 0);
  f32 weight32 = weight;
  NuPowCached(weight32, g_unk00965940);
  f32 splits[3];
  if (g_unk00acb71c != 0) {
    splits[0] = *(f32 *)((char *)((void *)pNuCam) + 0x4c);
    splits[1] = SHADOW_WORLD->shadow_editor->distance20;
  } else {
    splits[0] = g_unk0096593c;
    splits[1] = SHADOW_WORLD->shadow_editor->distance20;
  }
  g_unk00ad0bd0 = 1;
  f32 parameter = SHADOW_WORLD->shadow_editor->secondary_strength;
  if (alternate) {
    parameter = secondary_strength;
  }
  SHADOW_LIGHT->SetParam(0, parameter);
  SHADOW_LIGHT->SetParam(1, SHADOW_WORLD->shadow_editor->spread);
  SHADOW_LIGHT->SetParam(2, SHADOW_WORLD->shadow_editor->falloff);
  SHADOW_LIGHT->SetParam(12, SHADOW_WORLD->shadow_editor->softness);
  SHADOW_LIGHT->SetParam(9, SHADOW_WORLD->shadow_editor->bias);
  SHADOW_LIGHT->SetParam(6, g_unk00965938);
  SHADOW_LIGHT->SetParam(17, SHADOW_WORLD->shadow_editor->softness);
  SHADOW_LIGHT->SetParam(15, SHADOW_WORLD->shadow_editor->bias);
  SHADOW_LIGHT->SetParam(8, g_unk00965938);
  SHADOW_LIGHT->SetParam(19, SHADOW_WORLD->shadow_editor->distance24 <
                                     SHADOW_WORLD->shadow_editor->distance20
                                 ? SHADOW_WORLD->shadow_editor->distance24
                                 : SHADOW_WORLD->shadow_editor->distance20);
  SHADOW_LIGHT->SetParam(20, SHADOW_WORLD->shadow_editor->distance20);
  ((Light63dba0 *)PCShadowCurrentLight)
      ->SetLookAt((NUVEC *)&eye, (NUVEC *)&center, (NUVEC *)&g_unk0096592c);
  ((Unk736ba0 *)PCShadowCurrentLight)->FUN_00736ba0(camera, splits, 2);
}

struct Unk73b470Scene;
struct Unk73b470Shadows {
  void FUN_0073b470(Unk73b470Scene *scene);
};
int NuSpecialSetClipping(int enabled, int state);
void NuSpecialClearShadowLights(void);
void NuSpecialClearShadowClipTestResults(void);
i32 NuRndrBeginScene(i32 flags);
void NuRndrEndScene(void);

// FUNCTION: LEGOBATMAN 0x0063faa0
void FUN_0063faa0(i32 unused) {
  if (g_PCSettings.shadows_enabled != 0 && g_PCSettings.f45c == 2 &&
      PCShadowCurrentLight != NULL &&
      ((ShadowLightView *)PCShadowCurrentLight)->flag != 0) {
    int old = NuSpecialSetClipping(1, 1);
    NuSpecialClearShadowLights();
    NuSpecialAddShadowLight(PCShadowCurrentLight);
    NuSpecialClearShadowClipTestResults();
    NuRndrBeginScene(1);
    ((Unk_0063dda0Obj *)PCShadowCurrentLight)->Activate(0);
    if (((WorldView140 *)WORLD)->p140 != NULL) {
      ((Unk73b470Shadows *)PCShadowCurrentLight)
          ->FUN_0073b470((Unk73b470Scene *)((WorldView140 *)WORLD)->p140);
    }
    NuSpecialSetClipping(0, old);
    NuRndrEndScene();
    NuSpecialClearShadowLights();
  }
}

// from saga legoapi/render/light/lighting.cpp
// FUNCTION: LEGOBATMAN 0x0063fb40
void EnableShadowMapRendering(i32) {
  if (g_PCSettings.shadows_enabled != 0 && g_PCSettings.f45c == 2)
    NuSpecialAddShadowLight(PCShadowCurrentLight);
}

// from saga-pc legoapi/lighting.cpp
// FUNCTION: LEGOBATMAN 0x0063fb70
void ResetShadowMapRendering(void) { NuSpecialClearShadowLights(); }

// from saga-pc legoapi/lighting.cpp
// FUNCTION: LEGOBATMAN 0x0063fb80
extern "C" void SetSpotLightMode(void) { NuLightSpotFadeSet(0x80808080); }

// FUNCTION: LEGOBATMAN 0x0063fb90
void FUN_0063fb90(void) { NuSpecialClearShadowLights(); }

// FUNCTION: LEGOBATMAN 0x0063fba0
void Unk_0063fba0(void) {
  if (g_PCSettings.shadows_enabled != 0 && g_PCSettings.f45c == 2)
    NuSpecialAddShadowLight(PCShadowCurrentLight);
}

// TCS layout, from saga-pc legoapi/menus/screens/store.h

struct LightView_0063fc00 {
  char pad0[0x59];
  u8 flags;
};

struct RtlWorldView {
  char pad0[0x2af4];
  char *entries;
};
extern "C" i32 rtlFindByUserId(char *entries, u32 user_id);

// FUNCTION: LEGOBATMAN 0x0063fbc0
char *RtlFindEntryByUserId(u32 user_id) {
  char *entries = ((RtlWorldView *)WorldInfo_CurrentlyActive())->entries;
  i32 idx = rtlFindByUserId(
      ((RtlWorldView *)WorldInfo_CurrentlyActive())->entries, user_id);
  if (idx == -1) {
    return 0;
  }
  return entries + idx * 0x8c + 4;
}

// FUNCTION: LEGOBATMAN 0x0063fc00
void Light_SetBit0(LightView_0063fc00 *l, i32 on) {
  if (on) {
    l->flags |= 1;
  } else {
    l->flags &= ~1;
  }
}

struct Unk_0063fc20Vec {
  i32 x, y, z;
};
struct Unk_0063fc20Obj {
  char pad0[0x18];
  Unk_0063fc20Vec a;
  Unk_0063fc20Vec b;
};

// FUNCTION: LEGOBATMAN 0x0063fc20
void Unk_0063fc20(Unk_0063fc20Obj *o, Unk_0063fc20Vec *v) {
  o->a = *v;
  o->b = *v;
}

struct Unk_0063fc80Set {
  Unk_0063fc20Vec v[8];
  char flags[4];
  char ids[4];
  i32 count;
};
struct Unk_0063fc80Owner {
  char pad0[0x2b00];
  Unk_0063fc80Set *set;
};
struct Unk_0063fc80Src {
  char pad0[0x18];
  Unk_0063fc20Vec a;
  Unk_0063fc20Vec b;
  char pad1[0x59 - 0x30];
  u8 f59;
};

void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

struct Unk_0063fc50Obj {
  char pad0[0x104];
  variptr_u buf;     // 0x104
  variptr_u buf_end; // 0x108
  char pad1[0x2b00 - 0x10c];
  void *set; // 0x2b00
};

// FUNCTION: LEGOBATMAN 0x0063fc50
void Unk_0063fc50(Unk_0063fc50Obj *o) {
  o->set = GameBufferAlloc(&o->buf, &o->buf_end, 0x6c);
}

// FUNCTION: LEGOBATMAN 0x0063fc80
void FUN_0063fc80(Unk_0063fc80Owner *o, Unk_0063fc80Src *s, i32 id) {
  if (o->set) {
    for (i32 i = 0; i < o->set->count; i++) {
      if (o->set->ids[i] == id) {
        return;
      }
    }
    o->set->ids[o->set->count] = (char)id;
    o->set->v[o->set->count] = s->a;
    o->set->v[o->set->count + 4] = s->b;
    o->set->flags[o->set->count] = s->f59 & 1;
    o->set->count++;
  }
}

struct Unk63fd30Data {
  char pad0[0x68];
  i32 count;
};
struct Unk63fd30Owner {
  char pad0[0x2b00];
  char *data;
};

// FUNCTION: LEGOBATMAN 0x0063fd30
void FUN_0063fd30(Unk63fd30Owner *owner) {
  if (owner->data != 0) {
    i32 i;
    for (i = 0; i < ((Unk63fd30Data *)owner->data)->count; i++) {
      char *light = 0;
      if (owner->data[i + 0x64] != 0) {
        i32 id = owner->data[i + 0x64];
        char *entries = ((RtlWorldView *)WorldInfo_CurrentlyActive())->entries;
        i32 idx = rtlFindByUserId(
            ((RtlWorldView *)WorldInfo_CurrentlyActive())->entries, id);
        if (idx != -1) {
          light = entries + idx * 0x8c + 4;
          if (light != 0) {
            *(nuvec_s *)(light + 0x24) =
                *(nuvec_s *)(owner->data + i * 12 + 0x30);
            *(nuvec_s *)(light + 0x18) = *(nuvec_s *)(owner->data + i * 12);
            if (owner->data[i + 0x60] != 0) {
              light[0x59] |= 1;
            } else {
              light[0x59] &= ~1;
            }
          }
        }
      }
    }
    memset(owner->data, 0, 0x6c);
  }
}
void FUN_0058e6f0(struct RtlUpdView *view, f32 v);

// from saga-pc legoapi/lighting.cpp LightProcessCharacters
// FUNCTION: LEGOBATMAN 0x0063fe20
void FUN_0063fe20(void *set) {
  FUN_0058e6f0((struct RtlUpdView *)set, FRAMETIME);
  GameObject_s *object = Obj;
  for (i32 i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
    if ((object->flags1fc & 1) && (object->flags1fc & 0x1000)) {
      ((LgoObj *)object)->flags |= 0x800;
      LightGameObject((LgoObj *)object, set);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0063fe90
void Unk_0063fe90(void) {}

// FUNCTION: LEGOBATMAN 0x0063fea0
void CollectionConfigDiagnostic(void) {}

// Keeps the vector wrapper copies above alive.
void Unk_InlineUser_VecWrap_0063db80(f32 *v) { NuVec4NormInline(v, v + 4); }
