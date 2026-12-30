// gameapi/bolts_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numusic/sfx_id.h"
#include "bolt_unk.h"
#include "emptystring_unk.h"
#include "gamepads_unk.h"
#include "sfx_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nurand.h"
#include "bolttype_unk.h"
#include "gameapi_types.h"
#include "gameobject_unk.h"

typedef struct nufpar_s NUFPAR;
void BT_damage(NUFPAR *parser);
void BT_nodeflect(NUFPAR *parser);
void BT_converge(NUFPAR *parser);
void BT_canonlyhitplayers(NUFPAR *parser);
void BT_no_terrain(NUFPAR *parser);
void BT_no_collide(NUFPAR *parser);
void BT_trooper_bolt(NUFPAR *parser);
void BT_single_debris(NUFPAR *parser);
void BT_bolt_water(NUFPAR *parser);
void BT_torpedo(NUFPAR *parser);
void BT_typea(NUFPAR *parser);
void BT_typeb(NUFPAR *parser);
void BT_typec(NUFPAR *parser);
void BT_typed(NUFPAR *parser);
struct BoltFlagName_s {
  char *name;
  u32 pad4;
  unsigned __int64 flag;
};
struct GIZMOSYS_s;
struct BTWorld_s {
  u8 pad0[0x138];
  i32 i138; // 0x138
  u8 pad13c[0x140 - 0x13c];
  nugscn_s *current_gscn; // 0x140
  u8 pad144[0x2b0c - 0x144];
  struct GIZMOSYS_s *gizmo_sys; // 0x2b0c
  u8 pad2b10[0x4c28 - 0x2b10];
  BoltTypeKw_s bolt_types[8]; // 0x4c28
};
// GLOBAL: LEGOBATMAN 0x00961f10
void BT_name(NUFPAR *parser);
void BT_sceneconfig(NUFPAR *parser);
void BT_obj(NUFPAR *parser);
void BT_ref_obj(NUFPAR *parser);
void BT_glow_obj(NUFPAR *parser);
void BT_ref_glow_obj(NUFPAR *parser);
void BT_shadow_obj(NUFPAR *parser);
void BT_debris_shoot(NUFPAR *parser);
void BT_debris_hit(NUFPAR *parser);
void BT_debris_moving(NUFPAR *parser);
void BT_part_hit(NUFPAR *parser);
void BT_sfx_shoot(NUFPAR *parser);
void BT_sfx_hit(NUFPAR *parser);
void BT_TargetDist_Near(NUFPAR *parser);
void BT_TargetDist_Mid(NUFPAR *parser);
void BT_TargetDeg_Near(NUFPAR *parser);
void BT_TargetDeg_Mid(NUFPAR *parser);
void BT_TargetDeg_Far(NUFPAR *parser);
void BT_NoOffscreenCull(NUFPAR *parser);
void BT_flags(NUFPAR *parser);
typedef struct nufpcomjmp_s {
  char *fn_name;
  void (*fn)(NUFPAR *parser);
} NUFPCOMJMP;
void BT_duration(NUFPAR *parser);
void BT_gravity(NUFPAR *parser);
void BT_radius(NUFPAR *parser);
void BT_rand_angle(NUFPAR *parser);
void BT_scale(NUFPAR *parser);
void BT_scaletime(NUFPAR *parser);
void BT_speed(NUFPAR *parser);

// GLOBAL: LEGOBATMAN 0x009618dc
extern i16 g_unk009618dc;
// GLOBAL: LEGOBATMAN 0x00961c04
i32 g_unk00961c04 = -1;
// GLOBAL: LEGOBATMAN 0x00961c08
i32 g_unk00961c08 = -1;
// GLOBAL: LEGOBATMAN 0x00961c0c
i32 g_unk00961c0c = -1;
// GLOBAL: LEGOBATMAN 0x00961c10
i32 g_unk00961c10 = -1;
// GLOBAL: LEGOBATMAN 0x00961c14
i32 g_unk00961c14 = -1;
// GLOBAL: LEGOBATMAN 0x00961c18
i32 FireBoltCreatureMinikit = -1;
// GLOBAL: LEGOBATMAN 0x00961c1c
i32 g_unk00961c1c = -1;
// GLOBAL: LEGOBATMAN 0x00961c20
i32 FireBoltCreatureDefault = -1;
// GLOBAL: LEGOBATMAN 0x00961c24
i32 FireBoltCreatureLarge = -1;
// GLOBAL: LEGOBATMAN 0x00961c28
i32 g_unk00961c28 = -1;
// GLOBAL: LEGOBATMAN 0x00961c2c
i32 FireBoltCreatureSmall = -1;
// GLOBAL: LEGOBATMAN 0x00961c30
i32 g_unk00961c30 = -1;
// GLOBAL: LEGOBATMAN 0x00961c34
i32 g_unk00961c34 = -1;
// GLOBAL: LEGOBATMAN 0x00961c38
i32 g_unk00961c38 = -1;
// GLOBAL: LEGOBATMAN 0x00961c3c
i32 g_unk00961c3c = -1;
// GLOBAL: LEGOBATMAN 0x00961c40
i32 g_unk00961c40 = -1;
// GLOBAL: LEGOBATMAN 0x00961c44
i32 g_unk00961c44 = -1;
// GLOBAL: LEGOBATMAN 0x00961c48
i32 g_unk00961c48 = -1;
// GLOBAL: LEGOBATMAN 0x00961c4c
i32 g_unk00961c4c = -1;
// GLOBAL: LEGOBATMAN 0x00961c50
i32 g_unk00961c50 = -1;
// GLOBAL: LEGOBATMAN 0x00961c54
i16 g_unk00961c54 = -1;
// GLOBAL: LEGOBATMAN 0x00961c58
i16 g_unk00961c58 = -1;
// GLOBAL: LEGOBATMAN 0x00961c5c
f32 BoltShootParameter = 0.1f;
// GLOBAL: LEGOBATMAN 0x00961c60
BoltTypeKw_s GlobalBoltType_Default = {
    "null",   4.0f, 2.0f,  0.0f,   0.125f, 1.0f, 0.1f, -1,  {-1, -1, -1},
    {-1, -1}, {0},  -1,    1,      -1,     0,    {0},  {0}, 0ll,
    -1,       -1,   6.25f, 100.0f, 10922,  8192, 5461};
// GLOBAL: LEGOBATMAN 0x00961d10
BoltFlagName_s g_unk00961d10[32] = {{"none"},
                                    {"can_deactivate", 0, 8388608ll},
                                    {"no_deflect", 0, 256ll},
                                    {"no_deflected_bolt", 0, 1048576ll},
                                    {"converge", 0, 1024ll},
                                    {"2d_angle_check", 0, 131072ll},
                                    {"no_angle_checks", 0, 16384ll},
                                    {"no_steal", 0, 8ll},
                                    {"single", 0, 512ll},
                                    {"orientate", 0, 4096ll},
                                    {"no_bounce", 0, 32768ll},
                                    {"no_scale", 0, 33554432ll},
                                    {"no_terrain", 0, 4ll},
                                    {"droideka", 0, 8192ll},
                                    {"can_damage_shields", 0, 67108864ll},
                                    {"flung_10", 0, 2097152ll},
                                    {"flung_20", 0, 4194304ll},
                                    {"can_adjust_flung_angle", 0, 1073741824ll},
                                    {"freeze", 0, 2147483648ll},
                                    {"water", 0, 8589934592ll},
                                    {"shoot_flash", 0, 137438953472ll},
                                    {"can_destroy_shiny", 0, 4294967296ll},
                                    {"shoot_along_barrel", 0, 34359738368ll},
                                    {"only_target_bosses", 0, 68719476736ll},
                                    {"torpedo", 0, 17179869184ll},
                                    {"TypeA", 0, 274877906944ll},
                                    {"TypeB", 0, 549755813888ll},
                                    {"TypeC", 0, 1099511627776ll},
                                    {"TypeD", 0, 2199023255552ll},
                                    {"poison", 0, 4398046511104ll},
                                    {"No_offscreen_cull", 0, 32ll}};
// GLOBAL: LEGOBATMAN 0x00961f10
NUFPCOMJMP BoltType_ConfigKeywords[] = {
    {"name", BT_name},
    {"speed", BT_speed},
    {"duration", BT_duration},
    {"radius", BT_radius},
    {"scale", BT_scale},
    {"scaletime", BT_scaletime},
    {"gravity", BT_gravity},
    {"rand_angle", BT_rand_angle},
    {"scene", BT_sceneconfig},
    {"obj", BT_obj},
    {"ref_obj", BT_ref_obj},
    {"glow_obj", BT_glow_obj},
    {"ref_glow_obj", BT_ref_glow_obj},
    {"shadow_obj", BT_shadow_obj},
    {"debris_shoot", BT_debris_shoot},
    {"debris", BT_debris_hit},
    {"debris_hit", BT_debris_hit},
    {"debris_moving", BT_debris_moving},
    {"part_hit", BT_part_hit},
    {"sfx", BT_sfx_shoot},
    {"sfx_shoot", BT_sfx_shoot},
    {"sfx_hit", BT_sfx_hit},
    {"TargetDist_Near", BT_TargetDist_Near},
    {"TargetDist_Mid", BT_TargetDist_Mid},
    {"TargetDeg_Near", BT_TargetDeg_Near},
    {"TargetDeg_Mid", BT_TargetDeg_Mid},
    {"TargetDeg_Far", BT_TargetDeg_Far},
    {"damage", BT_damage},
    {"nodeflect", BT_nodeflect},
    {"converge", BT_converge},
    {"canonlyhitplayers", BT_canonlyhitplayers},
    {"no_terrain", BT_no_terrain},
    {"no_collide", BT_no_collide},
    {"trooper_bolt", BT_trooper_bolt},
    {"single_debris", BT_single_debris},
    {"torpedo", BT_torpedo},
    {"TypeA", BT_typea},
    {"TypeB", BT_typeb},
    {"TypeC", BT_typec},
    {"TypeD", BT_typed},
    {"No_offscreen_cull", BT_NoOffscreenCull},
    {"bolt_water", BT_bolt_water},
    {"flags", BT_flags},
    {0, 0},
};
// GLOBAL: LEGOBATMAN 0x00ac7590
static nugscn_s *BT_scene = 0;
// GLOBAL: LEGOBATMAN 0x00ac7594
i32 g_unk00ac7594 = 0;
// GLOBAL: LEGOBATMAN 0x00ac7598
static BoltTypeKw_s *BT_bolttype = 0;
// GLOBAL: LEGOBATMAN 0x00ac759c
i32 (*Bolt_HitPlatFn)(BOLT *) = 0;
// GLOBAL: LEGOBATMAN 0x00ac75a0
void (*Bolt_HitCustomFn)(BOLT *, NUVEC *) = 0;
// GLOBAL: LEGOBATMAN 0x00ac75a4
static i32 BT_gdeb_moving_count = 0;
// GLOBAL: LEGOBATMAN 0x00ac75a8
static BTWorld_s *BT_worldinfo = 0;
// GLOBAL: LEGOBATMAN 0x00ac75ac
i32 g_unk00ac75ac = 0;
// GLOBAL: LEGOBATMAN 0x00ac75b0
NUVEC g_unk00ac75b0 = {0};
// GLOBAL: LEGOBATMAN 0x00ac75c0
bolt_s Bolt[32] = {0};
// GLOBAL: LEGOBATMAN 0x00ac9cc0
i32 g_unk00ac9cc0 = 0;
// GLOBAL: LEGOBATMAN 0x00ac9cc8
i32 g_unk00ac9cc8 = 0;
// GLOBAL: LEGOBATMAN 0x00ac9ccc
i32 g_unk00ac9ccc = 0;
// GLOBAL: LEGOBATMAN 0x00ac9cd0
i32 BoltNoObjectMomentum = 0;
// GLOBAL: LEGOBATMAN 0x00ac9cd4
i32 (*InitBolt_AddMomentumType)(BOLT *, GameObject_s *, NUVEC *) = 0;
// GLOBAL: LEGOBATMAN 0x00ac9cd8
f32 BoltOverridePlayerSpeed = 0.0f;
// GLOBAL: LEGOBATMAN 0x00ac9cdc
f32 BoltOverridePlayerDuration = 0.0f;
// GLOBAL: LEGOBATMAN 0x00ac9ce0
i32 (*BoltInitSfxFn)(GameObject_s *) = 0;

void FUN_006921e0(NUMTX *m, i32 *a);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005e7b10
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x005e7b30
static f32 NuFdiv(f32 a, f32 b);

// Body in nutrig_unk.h: this TU's copy of the static.
// FUNCTION: LEGOBATMAN 0x005e7b70
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005e7c10
static f32 NuCosApprox(i32 angle);

// FUNCTION: LEGOBATMAN 0x005e7c20
static inline void BoltsMtxSetRotationXY(NUMTX *m, i32 x, i32 y) {
  i32 a[3];
  a[0] = x;
  a[1] = y;
  FUN_006921e0(m, a);
}
// FUNCTION: LEGOBATMAN 0x005e7c40
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x005e7c60
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005e7c80
static void NuMtxSetRotationYInline(f32 *m, i32 a);
// FUNCTION: LEGOBATMAN 0x005e7d20
static void NuMtxRotateXInline(f32 *m, i32 a);
// FUNCTION: LEGOBATMAN 0x005e7df0
static void NuMtxRotateZInline(f32 *m, i32 a);

#if 0

struct BOLTSYS {
    BOLTTYPE_s *types;
    i32 count;
    void (*stop_targeting)(GameObject_s *, NUVEC *);
    void (*debris)(BOLT_s *, NUVEC *, i32, NUVEC *, i32);
    void (*shoot_origin)(GameObject_s *, NUVEC *);
    i32 (*shoot_direction)(GameObject_s *, NUVEC *);
    i32 (*hit_part)(BOLT_s *, PART_s *);
    i32 (*alternate_fire)(GameObject_s *, i32);
};

struct BOLT_s {
    BOLTTYPE_s *type;
    GameObject_s *owner;      // 0x04
    NUMTX orientation;        // 0x08, decoded shot matrix
    NUMTX effect_orientation; // 0x48, quarter-turn X composed with shot rotation
    NUVEC position;           // 0x88
    NUVEC previous_position;  // 0x94
    NUVEC velocity;           // 0xa0
    NUVEC field_0xac;
    NUVEC ray_end; // 0xb8, unclipped ray endpoint
    f32 scale;     // 0xc4
    f32 time;      // 0xc8
    f32 speed;
    f32 lifetime;         // 0xd0
    f32 radius;           // 0xd4
    f32 collision_radius; // 0xd8
    f32 ray_time;         // 0xdc
    f32 ray_radius;       // 0xe0
    f32 field_0xe4;
    f32 field_0xe8;
    f32 acceleration_y; // 0xec
    u32 flags;          // 0xf0
    u16 surface_x_rotation;
    u16 surface_z_rotation;
    u16 hit_flags;       // 0xf8, passed to ObjHitObj
    i16 hit_platform;    // 0xfa
    i16 hit_debris;      // 0xfc
    i16 hit_part_debris; // 0xfe
    u8 active;           // 0x100
    u8 type_id;          // 0x101
    u8 field_0x102;
    u8 index; // 0x103
    i8 field_0x104;
    i8 field_0x105;
    u8 pad_0x106[2];
    NUVEC bounds_min;            // 0x108, position minus collision radius
    NUVEC bounds_max;            // 0x114, position plus collision radius
    NUVEC hit_normal;            // 0x120, platform deflection normal
    NUVEC dogfight_hit_position; // 0x12c
};

struct BOLTTYPE_s {
    char name[16];
    f32 field_10;
    f32 field_14;
    f32 field_18;
    f32 field_1c;
    f32 field_20;
    f32 field_24;
    union {
        i32 field_28;
        i16 object_ids[2];
    };
    union {
        i32 field_2c;
        struct {
            i16 shadow_object_id;
            i16 debris_id;
        };
    };
    union {
        i32 field_30;
        i16 moving_debris[2];
    };
    union {
        i32 field_34;
        i16 moving_debris_counts[2];
    };
    i16 field_38;
    i16 field_3a;
    u8 field_3c;
    u8 field_3d;
    u16 field_3e;
    u32 field_40;
    void (*init_callback)(BOLT_s *);              // 0x44
    void (*update_callback)(BOLT_s *);            // 0x48
    void (*end_callback)(BOLT_s *);               // 0x4c
    void (*ricochet_callback)(BOLT_s *, NUVEC *); // 0x50
    f32 (*scale_callback)(BOLT_s *);              // 0x54
    char *shoot_sfx;
    char *hit_sfx;
    u32 field_60;
    i16 shoot_sfx_id;
    i16 hit_sfx_id;
    union {
        u8 pad_68[0x3c];
        struct {
            nuhspecial_s object_special;
            nuhspecial_s glow_special;
            nuhspecial_s reference_object_special;
            nuhspecial_s reference_glow_special;
            nuhspecial_s shadow_special;
        } specials;
    };
};

BOLTSYS *BoltSys = &BoltSys_Default;

static __used__ void Bolt_Debris_Default(BOLT_s *bolt, nuvec_s *points, int point, nuvec_s *, int);

static __used__ void Bolt_GetShootOrigin_Default(GameObject_s *object, nuvec_s *position);

static __used__ i32 Bolt_GetShootDirection_Default(GameObject_s *object, nuvec_s *direction);

static BOLTSYS BoltSys_Default = {
    &GlobalBoltType_Default,        1,    NULL, Bolt_Debris_Default, Bolt_GetShootOrigin_Default,
    Bolt_GetShootDirection_Default, NULL, NULL};

BOLTTYPE_s GlobalBoltType_Default = {"null", 4.0f, 2.0f, 0.0f, 0.125f, 1.0f, 0.1f, -1,   -1,   -1,   0, -1, 0,  1,
                                     255,    0,    0,    NULL, NULL,   NULL, NULL, NULL, NULL, NULL, 0, -1, -1, {}};

#endif
f32 NuFParGetFloat(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);

struct BoltTypeKw_s;

typedef i32 NUANG;

void FindAnglesXY(NUVEC *, u16 *, u16 *);

extern "C" i32 NewRayCastScaleYMask(NUVEC *position, NUVEC *movement,
                                    f32 radius, f32 scale_y, i32 scan_flags,
                                    u32 terrain_mask);
extern "C" i32 TerrainPlatId(void);
extern "C" i32 NewRayCastGetImpactTerrainType(void);
extern "C" void NewRayCastGetImpactNormal(NUVEC *normal);
extern "C" void PlatOnOff(i32 index, i32 enabled);

// FUNCTION: LEGOBATMAN 0x005e7ec0
extern "C" void Bolts_Reset() {
  memset(Bolt, 0, sizeof(Bolt));
  BoltOverridePlayerSpeed = 0.0f;
  BoltOverridePlayerDuration = 0.0f;
  g_unk00ac9cc0 = 0;
}

// FUNCTION: LEGOBATMAN 0x005e7ef0
static i32 Bolt_RayCastPrivate(BOLT *bolt, NUVEC *start, NUVEC *movement) {
  NUVEC end;
  NuVecAdd(&end, start, movement);
  GameObject_s *owner = bolt->owner;
  i32 platform = -1;
  if (owner && owner->platform_id != -1) {
    platform = owner->platform_id;
    PlatOnOff(platform, 0);
  }
  i32 hit;
  if (NewRayCastScaleYMask(start, movement, 0.0f, 1.0f, 0, 0) != 0) {
    bolt->hit_platform = (i16)TerrainPlatId();
    bolt->impact_surface = (i8)NewRayCastGetImpactTerrainType();
    NuVecAdd(&bolt->dogfight_hit_position, start, movement);
    NewRayCastGetImpactNormal(&bolt->hit_normal);
    hit = 1;
  } else {
    bolt->hit_platform = -1;
    bolt->impact_surface = -1;
    hit = 0;
  }
  if (platform != -1) {
    PlatOnOff(platform, 1);
  }
  bolt->ray_end = end;
  IgnoreWallSplines = 0;
  return hit;
}

// FUNCTION: LEGOBATMAN 0x005e7fe0
static void Bolt_GeneratePointsPrivate(BOLT *bolt, NUVEC *points) {
  points[1] = bolt->position;
  if (!(bolt->flags & 0x200)) {
    NUVEC offset = {0, 0, bolt->collision_radius + bolt->collision_radius};
    NuVecMtxRotate(&offset, &offset, &bolt->orientation);
    NuVecSub(&points[0], &bolt->position, &offset);
    NuVecAdd(&points[2], &bolt->position, &offset);
  }
}

// FUNCTION: LEGOBATMAN 0x005e8060
static void Bolt_OrientationPrivate(BOLT *bolt) {
  u16 x;
  u16 y;
  FindAnglesXY(&bolt->direction, &x, &y);
  NuMtxSetRotationX(&bolt->effect_orientation, x + 0x4000);
  NuMtxRotateY(&bolt->effect_orientation, y);
  NuMtxSetRotationX(&bolt->orientation, x);
  NuMtxRotateY(&bolt->orientation, y);
}

// FUNCTION: LEGOBATMAN 0x005e80d0
BOLT *Bolt_Alloc() {
  BOLT *bolt = NULL;
  i32 attempts = 0;
  while (Bolt[g_unk00ac9cc0].active != 0 &&
         (Bolt[g_unk00ac9cc0].flags & 8) != 0 && attempts < 32) {
    if (++g_unk00ac9cc0 == 32) {
      g_unk00ac9cc0 = 0;
    }
    ++attempts;
  }
  if (attempts <= 32) {
    bolt = &Bolt[g_unk00ac9cc0];
    g_unk00ac9cc0 = (g_unk00ac9cc0 + 1) % 32;
  }
  return bolt;
}

// FUNCTION: LEGOBATMAN 0x005e8160
BOLT *Unk_005e8160() {
  BOLT *bolt = NULL;
  if (g_unk00ac9cc8 < 32) {
    bolt = &Bolt[g_unk00ac9cc8];
    if (g_unk00ac9cc8 == 31)
      g_unk00ac9cc8 = 0;
    else
      g_unk00ac9cc8 = (g_unk00ac9cc8 + 1) % 32;
  }
  return bolt;
}

// FUNCTION: LEGOBATMAN 0x005e81b0
void Unk_005e81b0(BOLT *bolt) { bolt->active = 0; }

// temporary same-TU callers so the statics take their register conventions
static i32 Bolt_HitBlowupPrivate(BOLT *bolt, NUVEC *points, NUVEC *minimum,
                                 NUVEC *maximum, f32 radius, u8 *hit_flags);
static i32 Bolt_HitPlatformPrivate(BOLT *bolt, u8 *processed);
// FUNCTION: LEGOBATMAN 0x005e81c0
void Bolt_Reflect(nuvec_s *normal, nuvec_s *dir, nuvec_s *out) {
  f32 d = 2.0f * (normal->x * dir->x + normal->y * dir->y + normal->z * dir->z);
  out->x = dir->x - normal->x * d;
  out->y = dir->y - d * normal->y;
  out->z = dir->z - normal->z * d;
}

// FUNCTION: LEGOBATMAN 0x005e8430
void Bolt_PlayHitSfx(BOLT *bolt) {
  i16 sfx = bolt->type->sfx_hit;
  if (sfx == (i16)0xfffe)
    return;
  if (sfx != (i16)0xffff) {
    GameAudio_PlaySfxById(sfx, &bolt->position, 0, 0);
    return;
  }
  GameAudio_PlaySfx(0x3b, &bolt->position, 0, 0);
}

struct BoltSlotFind {
  char pad0[4];
  void *owner;
  char pad8[0x88 - 8];
  nuvec_s pos;
  char pad94[0x102 - 0x94];
  u8 active;
  u8 type;
  char pad104[0x138 - 0x104];
};

extern i32 LineIntersectSphere(nuvec_s *origin, nuvec_s *direction,
                               nuvec_s *center, f32 radius_squared,
                               f32 *distance_squared);
i32 LineIntersectCircle(nuvec_s *origin, nuvec_s *direction, nuvec_s *center,
                        f32 radius_squared);

// FUNCTION: LEGOBATMAN 0x005e8470
BOLT *FindIncomingBolt(GameObject_s *object, i32 check_owner, i32 mark_hit) {
  f32 radius;
  f32 nearest;
  BOLT *result;
  BOLT *bolt;
  f32 half_speed;
  f32 limit;
  f32 distance;
  i32 index;
  radius = object->height > object->radius ? object->height : object->radius;
  result = NULL;
  radius = radius * radius;
  nearest = 100000000.0f;
  bolt = Bolt;
  for (index = 0; index < 32; ++index, ++bolt) {
    if (bolt->active == 0) {
      continue;
    }
    if (check_owner != 0 && bolt->owner != NULL &&
        (bolt->owner->flags1fc & 1) != 0 &&
        (bolt->owner->flags1fc & 0x1000) != 0 && (u8)bolt->owner->b257 == 0 &&
        (u8)bolt->owner->b24c != 0xff) {
      continue;
    }
    half_speed = (f32)((f64)bolt->speed * 0.5);
    distance = NuVecDistSqr(&bolt->position, &object->collision_position, NULL);
    limit = half_speed * half_speed;
    if (distance < limit &&
        LineIntersectSphere(&bolt->position, &bolt->direction,
                            &object->collision_position, radius, NULL) &&
        distance < nearest) {
      nearest = distance;
      result = bolt;
    }
  }
  if (result != NULL && mark_hit != 0) {
    radius = (f32)((f64)object->radius * 0.75);
    radius = radius * radius;
    if (LineIntersectCircle(&result->position, &result->direction,
                            &object->collision_position, radius)) {
      object->flags130c |= 0x4000;
    }
  }
  return result;
}

// FUNCTION: LEGOBATMAN 0x005e8620
BoltSlotFind *Bolt_Find(i32 type, nuvec_s *pos, void *owner) {
  f32 best = 1000000.0f;
  BoltSlotFind *found;
  BoltSlotFind *s;
  i32 i;
  i = 0;
  s = (BoltSlotFind *)Bolt;
  found = 0;
  for (; i < 32; i++, s++) {
    if (s->active != 0 && (type == -1 || s->type == type) &&
        (owner == 0 || s->owner == owner)) {
      if (pos == 0) {
        return s;
      }
      f32 d = NuVecDistSqr(&s->pos, pos, 0);
      if (d < best) {
        best = d;
        found = s;
      }
    }
  }
  return found;
}

// FUNCTION: LEGOBATMAN 0x005e86d0
void Bolt_End(BOLT *bolt, i32 run_callback) {
  bolt->active = 0;
  if (run_callback != 0 && bolt->type != 0) {
    void (*end_callback)(BOLT *) = bolt->type->fn[2];
    if (end_callback != 0) {
      end_callback(bolt);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005e8700
// Adds a bolt type to the first free world slot (inlined on the Mac); type in
// eax, the world on the stack.
static void Unk005e8700(BoltTypeKw_s *type, BTWorld_s *world) {
  if (type == 0)
    return;
  for (i32 i = 0; i < 8; i++) {
    if (NuStrLen(world->bolt_types[i].name) == 0) {
      world->bolt_types[i] = *type;
      return;
    }
  }
}

i32 NuFParGetWord(NUFPAR *parser);

// FUNCTION: LEGOBATMAN 0x005e8750
void BT_name(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) <= 15)
    NuStrCpy(BT_bolttype->name, parser->word_buf);
}

struct Unk5e9370Inner {
  char pad0[0x24c];
  u8 kind;
};
struct Unk5e9370Obj {
  u32 f0;
  Unk5e9370Inner *inner;
};

struct WORLDINFO_s;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
void AddFiniteShotDebrisEffect(i32 *handle, i32 effect, nuvec_s *position,
                               i32 count);
i32 AddFiniteShotPART(i32 effect, nuvec_s *position, i32 count);

struct Unk5e95a0Data {
  u8 pad0[0x2a];
  i16 effects[3];
  u8 pad30[0x38 - 0x30];
  u16 part;
};
struct Unk5e95a0 {
  Unk5e95a0Data *data;
  u8 pad4[0x88 - 4];
  nuvec_s partpos;
  u8 pad94[0xf0 - 0x94];
  unsigned __int64 flags;
};
void FUN_005e95a0(Unk5e95a0 *obj, nuvec_s *positions, i32 mode);

#if 0

// from saga legoapi/items/collect/bolts.cpp
// (parked) 0x005e9790 BoltSys_Init
// two-pass bolttype parser with default fn pointers to same-TU statics; not
// attempted
void BoltSys_Init(BOLTSYS *system) {
    for (i32 i = 0; i < system->count; ++i) {
        BOLTTYPE_s *type = &system->types[i];
        type->shoot_sfx_id = -1;
        if (type->shoot_sfx != NULL) {
            type->shoot_sfx_id = GetSfxId(type->shoot_sfx);
            type = &system->types[i];
        }
        type->hit_sfx_id = -1;
        if (type->hit_sfx != NULL)
            type->hit_sfx_id = GetSfxId(type->hit_sfx);
    }
    BoltSys = system;
    if (system->debris == NULL)
        system->debris = Bolt_Debris_Default;
    if (system->shoot_origin == NULL)
        system->shoot_origin = Bolt_GetShootOrigin_Default;
    if (system->shoot_direction == NULL)
        system->shoot_direction = Bolt_GetShootDirection_Default;
}
#endif

// FUNCTION: LEGOBATMAN 0x005e8790
void BT_speed(NUFPAR *parser) { BT_bolttype->speed = NuFParGetFloat(parser); }

// FUNCTION: LEGOBATMAN 0x005e87b0
void BT_duration(NUFPAR *parser) {
  BT_bolttype->duration = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x005e87d0
void BT_radius(NUFPAR *parser) { BT_bolttype->radius = NuFParGetFloat(parser); }

// FUNCTION: LEGOBATMAN 0x005e87f0
void BT_scale(NUFPAR *parser) { BT_bolttype->scale = NuFParGetFloat(parser); }

// FUNCTION: LEGOBATMAN 0x005e8810
void BT_scaletime(NUFPAR *parser) {
  BT_bolttype->scaletime = NuFabs(NuFParGetFloat(parser));
}

// FUNCTION: LEGOBATMAN 0x005e8840
void BT_gravity(NUFPAR *parser) {
  BT_bolttype->gravity = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x005e8860
void BT_rand_angle(NUFPAR *parser) {
  BT_bolttype->rand_angle = (i32)(NuFParGetFloat(parser) * 182.04445f);
}
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);
i32 PARTLookupType(char *name);
i32 LookupDebrisEffect(char *name);
// GLOBAL: LEGOBATMAN 0x00a958ac
extern nugscn_s *things_scene;
extern nugscn_s *area_scene;
extern nugscn_s *vehicle_scene;

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 size);
i32 NuFParPushCom(NUFPAR *parser, void *commands);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
static void Unk005e8700(BoltTypeKw_s *type, BTWorld_s *world);

// FUNCTION: LEGOBATMAN 0x005e8890
void BT_sceneconfig(NUFPAR *parser) {
  nugscn_s *scene;
  BT_scene = things_scene;
  if (NuFParGetWord(parser) == 0)
    return;
  if (NuStrICmp(parser->word_buf, "level") == 0) {
    if (BT_worldinfo == 0)
      return;
    scene = BT_worldinfo->current_gscn;
  } else if (NuStrICmp(parser->word_buf, "area") == 0) {
    scene = area_scene;
  } else if (NuStrICmp(parser->word_buf, "vehicle") == 0) {
    scene = vehicle_scene;
  } else {
    return;
  }
  if (scene != 0)
    BT_scene = scene;
}

// FUNCTION: LEGOBATMAN 0x005e8920
void BT_obj(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "none") != 0 &&
      BT_scene != 0) {
    if (NuSpecialFind(BT_scene, &BT_bolttype->obj, parser->word_buf, 1) != 0)
      BT_bolttype->ref_obj = BT_bolttype->obj;
  }
}

// FUNCTION: LEGOBATMAN 0x005e89a0
void BT_ref_obj(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "none") != 0 &&
      BT_scene != 0)
    NuSpecialFind(BT_scene, &BT_bolttype->ref_obj, parser->word_buf, 1);
}

// FUNCTION: LEGOBATMAN 0x005e8a00
void BT_glow_obj(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "none") != 0 &&
      BT_scene != 0) {
    if (NuSpecialFind(BT_scene, &BT_bolttype->glow_obj, parser->word_buf, 1) !=
        0)
      BT_bolttype->ref_glow_obj = BT_bolttype->glow_obj;
  }
}

// FUNCTION: LEGOBATMAN 0x005e8a80
void BT_ref_glow_obj(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "none") != 0 &&
      BT_scene != 0)
    NuSpecialFind(BT_scene, &BT_bolttype->ref_glow_obj, parser->word_buf, 1);
}

// FUNCTION: LEGOBATMAN 0x005e8ae0
void BT_shadow_obj(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "none") != 0 &&
      BT_scene != 0)
    NuSpecialFind(BT_scene, &BT_bolttype->shadow_obj, parser->word_buf, 1);
}

// FUNCTION: LEGOBATMAN 0x005e8b40
void BT_debris_shoot(NUFPAR *parser) {
  if (g_unk00ac75ac != 0 && NuFParGetWord(parser) != 0 &&
      NuStrICmp(parser->word_buf, "none") != 0)
    BT_bolttype->debris_shoot = LookupDebrisEffect(parser->word_buf);
}

// FUNCTION: LEGOBATMAN 0x005e8b90
void BT_debris_hit(NUFPAR *parser) {
  i32 i;
  if (g_unk00ac75ac != 0 && NuFParGetWord(parser) != 0 &&
      NuStrICmp(parser->word_buf, "none") != 0) {
    for (i = 0; i < 3; i++) {
      if (BT_bolttype->debris_hit[i] == -1)
        break;
    }
    if (i < 3)
      BT_bolttype->debris_hit[i] = LookupDebrisEffect(parser->word_buf);
  }
}

// FUNCTION: LEGOBATMAN 0x005e8c10
void BT_debris_moving(NUFPAR *parser) {
  if (g_unk00ac75ac != 0 && BT_gdeb_moving_count < 2 &&
      NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "none") != 0) {
    BT_bolttype->debris_moving[BT_gdeb_moving_count] =
        LookupDebrisEffect(parser->word_buf);
    i32 count = (i32)NuFParGetFloat(parser);
    BT_bolttype->debris_moving_count[BT_gdeb_moving_count] = abs(count);
    BT_gdeb_moving_count++;
  }
}

// FUNCTION: LEGOBATMAN 0x005e8ca0
void BT_part_hit(NUFPAR *parser) {
  if (BT_worldinfo != 0 && NuFParGetWord(parser) != 0 &&
      NuStrICmp(parser->word_buf, "none") != 0)
    BT_bolttype->part_hit = PARTLookupType(parser->word_buf);
}

// FUNCTION: LEGOBATMAN 0x005e8cf0
void BT_sfx_shoot(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "none") != 0)
    BT_bolttype->sfx_shoot = GetSfxId(parser->word_buf);
}

// FUNCTION: LEGOBATMAN 0x005e8d40
void BT_sfx_hit(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "none") != 0)
      BT_bolttype->sfx_hit = GetSfxId(parser->word_buf);
    else
      BT_bolttype->sfx_hit = -2;
  }
}

// FUNCTION: LEGOBATMAN 0x005e8da0
void BT_TargetDist_Near(NUFPAR *parser) {
  f64 d = NuFParGetFloat(parser);
  BT_bolttype->target_dist_near = d * d;
}

// FUNCTION: LEGOBATMAN 0x005e8dc0
void BT_TargetDist_Mid(NUFPAR *parser) {
  f64 d = NuFParGetFloat(parser);
  BT_bolttype->target_dist_mid = d * d;
}

// FUNCTION: LEGOBATMAN 0x005e8de0
void BT_TargetDeg_Near(NUFPAR *parser) {
  BT_bolttype->target_deg_near = (u16)(NuFParGetFloat(parser) * 182.04445f);
}

// FUNCTION: LEGOBATMAN 0x005e8e30
void BT_TargetDeg_Mid(NUFPAR *parser) {
  BT_bolttype->target_deg_mid = (u16)(NuFParGetFloat(parser) * 182.04445f);
}

// FUNCTION: LEGOBATMAN 0x005e8e80
void BT_TargetDeg_Far(NUFPAR *parser) {
  BT_bolttype->target_deg_far = (u16)(NuFParGetFloat(parser) * 182.04445f);
}

// The bolt system's view used by the BoltType lookups.
// One BoltTypeFixUp_* entry: callbacks patched into a named bolt type.
struct BTFixUp_s {
  char *name;                     // 0x00
  i32 *id;                        // 0x04, receives the type id
  void (*fn[5])(struct bolt_s *); // 0x08, copied to the type at 0x40
};

struct GizForceBoltSys {
  BoltTypeKw_s *types;                                         // 0x0
  BTFixUp_s *fixups;                                           // 0x4
  i32 count;                                                   // 0x8
  void (*stop_targeting)(GameObject_s *, NUVEC *, i32);        // 0xc
  void (*debris)(struct bolt_s *, NUVEC *, i32, NUVEC *, i32); // 0x10
  void (*shoot_origin)(GameObject_s *, NUVEC *);               // 0x14
  i32 (*shoot_direction)(GameObject_s *, NUVEC *,
                         struct BoltTypeKw_s *); // 0x18
  i32 (*hit_part)(struct bolt_s *, void *);      // 0x1c
  i32 (*alternate_fire)(GameObject_s *, i32);    // 0x20
};

// Raw view of the per-character runtime data (0x240 bytes).
struct BTCharData_s {
  u8 pad000[0x1c4];
  i16 bolt_type;        // 0x1c4, resolved id
  i16 bolt_type_config; // 0x1c6
  u8 pad1c8[0x240 - 0x1c8];
};

// GLOBAL: LEGOBATMAN 0x00acb820
extern i32 CHARCOUNT;
struct GAMECHARACTERDATA_s;
// GLOBAL: LEGOBATMAN 0x00acb82c
extern GAMECHARACTERDATA_s *GCDataList;

// GLOBAL: LEGOBATMAN 0x00962094
extern GizForceBoltSys *BoltSys;

struct BTVec_s {
  i32 x, y, z;
};

// Raw view of GameObject_s for the default shoot origin.
struct BTObject_s {
  u8 pad00[0x5a];
  u16 facing_angle; // 0x5a
  u8 pad5c[0x80 - 0x5c];
  BTVec_s collision_position; // 0x80
  u8 pad8c[0xb0 - 0x8c];
  f32 collision_height; // 0xb0
};
BoltTypeKw_s *BoltType_FindByID(i32 id, BTWorld_s *world);
BoltTypeKw_s *BoltType_FindByName(char *name, BTWorld_s *world);
i32 BoltType_FindIDByName(char *name, BTWorld_s *world);

struct BOLTTYPE_s;

NUFPAR *NuFParOpen(i32 file_handle);
i32 NuFileOpen(char *path, i32 mode);
void NuFileClose(i32 file);
void NuFParClose(NUFPAR *parser);
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
struct APIDEBRISSYS_s;
// GLOBAL: LEGOBATMAN 0x00ab057c
extern APIDEBRISSYS_s *perm_debrissys;

extern "C" void EdFileSwapEndianess16(void *data);

// NuMemCpy is known not to throw here: the original keeps the write offset in
// registers across the copies.
void NuMemCpy(void *destination, const void *source, u32 count) throw();
extern "C" void EdFileSwapEndianess32(void *data);

struct Unk_005e99d0_s {
  Unk_005e99d0_s *Get();
};

struct Unk_005e9af0_s {
  Unk_005e9af0_s *Get();
};

// One pooled network message buffer; `references` is the use count that
// NETMESSAGE's constructor claims and destructor drops.
struct NETMESSAGE_DATA {
  u8 bytes[0x4b0];
  u32 references; // 0x4b0

  // FUNCTION: LEGOBATMAN 0x005e99c0
  u8 *GetBytes() { return bytes; }

  // FUNCTION: LEGOBATMAN 0x005ead70
  NETMESSAGE_DATA *AcquireFirstReference() {
    references = 1;
    return this;
  }

  // FUNCTION: LEGOBATMAN 0x005eae00
  void DropReference() {
    if (references > 1)
      references = references - 1;
    else
      references = 0;
  }
};

struct NETMESSAGE_POOL {
  NETMESSAGE_DATA items[4];

  // FUNCTION: LEGOBATMAN 0x005ead80
  NETMESSAGE_DATA *Allocate() {
    for (NETMESSAGE_DATA *p = items; p != items + 4; p++) {
      if (!(p->references > 0u))
        return p->AcquireFirstReference();
    }
    return 0;
  }
};
// Defined in batman/unk_004db8b0.cpp.
// GLOBAL: LEGOBATMAN 0x009cb360
extern struct MessageDataPool g_unk009cb360;

struct NETMESSAGE {
  NETMESSAGE_DATA *data; // 0x0
  u32 read;              // 0x4
  u32 write;             // 0x8

  // FUNCTION: LEGOBATMAN 0x005eadb0
  NETMESSAGE(u32 offset) {
    data = ((NETMESSAGE_POOL *)&g_unk009cb360)->Allocate();
    read = offset;
    write = offset;
  }

  // FUNCTION: LEGOBATMAN 0x005eae20
  ~NETMESSAGE() {
    if (data != 0)
      data->DropReference();
  }

  // FUNCTION: LEGOBATMAN 0x005e99e0
  void Write16(const u16 &value) {
    if (data != 0) {
      NuMemCpy(data->GetBytes() + write, &value, 2);
      EdFileSwapEndianess16(data->GetBytes() + write);
      write += 2;
    }
  }
  // FUNCTION: LEGOBATMAN 0x005e9a20
  void Write32(const i32 &value) {
    if (data != 0) {
      NuMemCpy(data->GetBytes() + write, &value, 4);
      EdFileSwapEndianess32(data->GetBytes() + write);
      write += 4;
    }
  }
  // FUNCTION: LEGOBATMAN 0x005e9a60
  void Read16(u16 &value) {
    if (data != 0) {
      NuMemCpy(&value, data->GetBytes() + read, 2);
      EdFileSwapEndianess16(&value);
      read += 2;
    }
  }

  // FUNCTION: LEGOBATMAN 0x005e9a90
  void Read32(i32 &value) {
    if (data != 0) {
      NuMemCpy(&value, data->GetBytes() + read, 4);
      EdFileSwapEndianess32(&value);
      read += 4;
    }
  }

  // FUNCTION: LEGOBATMAN 0x005e9ac0
  void ReadS16(i16 &value) {
    if (data != 0) {
      NuMemCpy(&value, data->GetBytes() + read, 2);
      EdFileSwapEndianess16(&value);
      read += 2;
    }
  }

  // FUNCTION: LEGOBATMAN 0x005e9b00
  void Write(const void *src, i32 size, i32 count) {
    if (data == 0)
      return;
    i32 total = size * count;
    NuMemCpy(data->GetBytes() + write, src, total);
    if (size > 1) {
      u8 *p = data->GetBytes() + write;
      for (i32 i = 0; i < count; i++) {
        switch (size) {
        case 2:
          EdFileSwapEndianess16(p);
          break;
        case 4:
          EdFileSwapEndianess32(p);
          break;
        }
        p += size;
      }
    }
    write += total;
  }

  // FUNCTION: LEGOBATMAN 0x005e9b90
  void Read(void *dst, i32 size, i32 count) {
    if (data == 0)
      return;
    i32 total = size * count;
    NuMemCpy(dst, data->GetBytes() + read, total);
    if (size > 1) {
      u8 *p = (u8 *)dst;
      for (i32 i = 0; i < count; i++) {
        switch (size) {
        case 2:
          EdFileSwapEndianess16(p);
          break;
        case 4:
          EdFileSwapEndianess32(p);
          break;
        }
        p += size;
      }
    }
    read += total;
  }
};

struct BoltPart_s {
  u8 pad0[0x30];
  NUVEC position; // 0x30
  u8 pad3c[0x80 - 0x3c];
  NUVEC velocity;      // 0x80
  NUVEC collision_min; // 0x8c
  NUVEC collision_max; // 0x98
  u8 padA4[0xe4 - 0xa4];
  f32 collision_radius; // 0xe4
  u8 pade8[0x10c - 0xe8];
  u32 flags; // 0x10c
  u8 pad110[0x148 - 0x110];
  u8 active; // 0x148
  u8 pad149[0x250 - 0x149];
};

struct PART_s;
// GLOBAL: LEGOBATMAN 0x00a361b0
extern PART_s *Part;
// GLOBAL: LEGOBATMAN 0x0095e148
extern i32 MAXPARTS;

struct nupad_s;
struct BoltPad_s {
  nupad_s *pad; // 0x00
};
struct BoltPlayerRef_s {
  u8 pad0[0x112c];
  BoltPad_s *pad112c; // 0x112c
};
void KillPart(PART_s *part, i32 reason);
void NewRumble(nupad_s *pad, f32 strength, i32 unused);
i32 SphereSphereOverlapScaleY(nuvec_s *position_a, float radius_a,
                              float scale_a, nuvec_s *position_b,
                              float radius_b, float scale_b);

struct BoltTerSurface_s {
  u32 pad0;
  u32 flags; // 0x4
  u32 pad8[5];
};
struct TERRSURFACE_s;
// GLOBAL: LEGOBATMAN 0x009623b8
extern TERRSURFACE_s SurfaceTypes[32];
// GLOBAL: LEGOBATMAN 0x00aa0558
extern i32 i_temp_xrot;
// GLOBAL: LEGOBATMAN 0x00ab0568
extern u16 temp_yrot;
i32 qrand();
BOLT *Bolt_Add(struct BoltObj_s *owner, NUVEC *position, NUMTX *matrix,
               i32 type_id, u32 hit_flags);

// FUNCTION: LEGOBATMAN 0x005e8210
void Bolt_AddDeflectedBolt(BOLT *bolt, NUVEC *incoming, NUVEC *normal,
                           u8 *processed) {
  if (0) {
    // Something in this object calls these and the call is optimised out: the
    // original has a copy of each. Which function it is isn't known.
    NuVec4Copy(0, 0);
  }
  BoltTypeKw_s *type = bolt->type;
  NUVEC reflected;
  NUVEC position;
  NUMTX matrix;
  i32 type_id;
  f64 offset;
  if (type->flags & 0x100000) {
    return;
  }
  f32 twice_dot = (normal->x * incoming->x + normal->y * incoming->y +
                   normal->z * incoming->z) *
                  2.0f;
  reflected.x = incoming->x - normal->x * twice_dot;
  reflected.y = incoming->y - normal->y * twice_dot;
  reflected.z = incoming->z - normal->z * twice_dot;
  NuVecNorm(&reflected, &reflected);
  FindAnglesXY(&reflected, NULL, NULL);
  if (bolt->impact_surface < 0 || bolt->impact_surface >= 32 ||
      !(SurfaceTypes[bolt->impact_surface].flags & 0x800)) {
    i_temp_xrot +=
        (i32)((f64)qrand() * (f64)(1.0f / 65535.0f) * 10922.0 - 5461.0);
    temp_yrot +=
        (i16)(u16)((f64)qrand() * (f64)(1.0f / 65535.0f) * 10922.0 - 5461.0);
  }
  BoltsMtxSetRotationXY(&matrix, i_temp_xrot, temp_yrot);
  if (type->reflect_type < 0 || type->reflect_type >= BoltSys->count) {
    type_id = bolt->type_id;
  } else {
    type_id = type->reflect_type;
  }
  offset = (f64)1.01f * bolt->ray_radius;
  position = bolt->position;
  position.x = (f32)(position.x + reflected.x * offset);
  position.y = (f32)(position.y + reflected.y * offset);
  position.z = (f32)(position.z + reflected.z * offset);
  g_unk00ac9ccc = 1;
  BOLT *created = Bolt_Add(NULL, &position, &matrix, type_id, bolt->hit_flags);
  if (created) {
    created->flags |= 0x10000000;
    if (processed) {
      processed[created->index] = 1;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005e8ed0
void BT_damage(NUFPAR *parser) { BT_bolttype->damage = NuFParGetInt(parser); }

// FUNCTION: LEGOBATMAN 0x005e8ef0
void BT_nodeflect(NUFPAR *parser) {
  BoltTypeKw_s *bolt_type = BT_bolttype;
  bolt_type->flags |= 0x100ull;
}

// FUNCTION: LEGOBATMAN 0x005e8f10
void BT_converge(NUFPAR *parser) {
  BoltTypeKw_s *bolt_type = BT_bolttype;
  bolt_type->flags |= 0x400ull;
}

// FUNCTION: LEGOBATMAN 0x005e8f30
void BT_canonlyhitplayers(NUFPAR *parser) {
  BoltTypeKw_s *bolt_type = BT_bolttype;
  bolt_type->flags |= 0x80ull;
}

// FUNCTION: LEGOBATMAN 0x005e8f50
void BT_no_terrain(NUFPAR *parser) {
  BoltTypeKw_s *bolt_type = BT_bolttype;
  bolt_type->flags |= 4ull;
}

// FUNCTION: LEGOBATMAN 0x005e8f60
void BT_no_collide(NUFPAR *parser) {
  BoltTypeKw_s *bolt_type = BT_bolttype;
  bolt_type->flags |= 0x10000ull;
}

// FUNCTION: LEGOBATMAN 0x005e8f80
void BT_trooper_bolt(NUFPAR *parser) {
  BoltTypeKw_s *bolt_type = BT_bolttype;
  bolt_type->flags |= 0x80000ull;
}

// FUNCTION: LEGOBATMAN 0x005e8fa0
void BT_single_debris(NUFPAR *parser) {
  BoltTypeKw_s *bolt_type = BT_bolttype;
  bolt_type->flags |= 0x20000000ull;
}

// FUNCTION: LEGOBATMAN 0x005e8fc0
void BT_bolt_water(NUFPAR *parser) {
  BoltTypeKw_s *bolt_type = BT_bolttype;
  bolt_type->flags |= 0x200000000ull;
}

// FUNCTION: LEGOBATMAN 0x005e8fd0
void BT_torpedo(NUFPAR *parser) {
  BoltTypeKw_s *bolt_type = BT_bolttype;
  bolt_type->flags |= 0x400000000ull;
}

// FUNCTION: LEGOBATMAN 0x005e8fe0
void BT_typea(NUFPAR *parser) {
  BoltTypeKw_s *bolt_type = BT_bolttype;
  bolt_type->flags |= 0x4000000000ull;
}

// FUNCTION: LEGOBATMAN 0x005e8ff0
void BT_typeb(NUFPAR *parser) {
  BoltTypeKw_s *bolt_type = BT_bolttype;
  bolt_type->flags |= 0x8000000000ull;
}

// FUNCTION: LEGOBATMAN 0x005e9010
void BT_typec(NUFPAR *parser) {
  BoltTypeKw_s *bolt_type = BT_bolttype;
  bolt_type->flags |= 0x10000000000ull;
}

// FUNCTION: LEGOBATMAN 0x005e9030
void BT_typed(NUFPAR *parser) {
  BoltTypeKw_s *bolt_type = BT_bolttype;
  bolt_type->flags |= 0x20000000000ull;
}

// FUNCTION: LEGOBATMAN 0x005e9050
void BT_NoOffscreenCull(NUFPAR *parser) {
  BoltTypeKw_s *bolt_type = BT_bolttype;
  bolt_type->flags |= 0x20ull;
}

// FUNCTION: LEGOBATMAN 0x005e9060
void BT_flags(NUFPAR *parser) {
  while (NuFParGetWord(parser) != 0) {
    for (BoltFlagName_s *f = g_unk00961d10; f->name != 0; f++) {
      if (NuStrICmp(parser->word_buf, f->name) == 0) {
        BoltTypeKw_s *bolt_type = BT_bolttype;
        bolt_type->flags |= f->flag;
        break;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005e90e0
BoltTypeKw_s *BoltType_FindByID(i32 id, BTWorld_s *world) {
  if (id >= 0 && id < BoltSys->count)
    return &BoltSys->types[id];
  if (world != 0 && id >= BoltSys->count && id < BoltSys->count + 8)
    return &world->bolt_types[id - BoltSys->count];
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005e9130
BoltTypeKw_s *BoltType_FindByName(char *name, BTWorld_s *world) {
  if (NuStrLen(name) != 0) {
    if (world != 0) {
      for (i32 i = 7; i >= 0; i--) {
        if (NuStrICmp(name, world->bolt_types[i].name) == 0)
          return &world->bolt_types[i];
      }
    }
    for (i32 i = BoltSys->count + 7; i >= 0; i--) {
      if (BoltSys->types == 0)
        return 0;
      if (NuStrICmp(name, BoltSys->types[i].name) == 0)
        return &BoltSys->types[i];
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005e91f0
i32 BoltType_FindIDByName(char *name, BTWorld_s *world) {
  if (NuStrLen(name) != 0) {
    if (world != 0) {
      for (i32 i = 7; i >= 0; i--) {
        if (NuStrICmp(name, world->bolt_types[i].name) == 0)
          return BoltSys->count + i;
      }
    }
    for (i32 i = BoltSys->count + 7; i >= 0; i--) {
      if (NuStrICmp(name, BoltSys->types[i].name) == 0)
        return i;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x005e9290
void FUN_005e9290(BTWorld_s *world) {
  memset(world->bolt_types, 0, sizeof(world->bolt_types));
}

// FUNCTION: LEGOBATMAN 0x005e92b0
void Bolt_GetShootOrigin_Default(BTObject_s *object, BTVec_s *position) {
  *position = object->collision_position;
}

// FUNCTION: LEGOBATMAN 0x005e92e0
u16 Bolt_GetShootDirection_Default(BTObject_s *object, nuvec_s *direction,
                                   BOLTTYPE_s *type) {
  if (direction != NULL) {
    direction->x = NuSinApprox(object->facing_angle);
    direction->y = 0.0f;
    direction->z = NuCosApprox(object->facing_angle);
  }
  return object->facing_angle;
}

// from saga-pc legoapi/bolts.cpp
// FUNCTION: LEGOBATMAN 0x005e9330
f32 Bolt_ObjTargetPosYAdjust(BTObject_s *object) {
  f32 height = object->collision_height;
  f64 random = qrand();
  return (f32)(random * ((height * 2.0f) / 65535.0) - height);
}

// FUNCTION: LEGOBATMAN 0x005e9370
i32 Unk_005e9370(Unk5e9370Obj *o) {
  Unk5e9370Inner *p = o->inner;
  if (p) {
    u8 k = p->kind;
    if (k == 0) {
      return 4;
    }
    if (k == 1) {
      return 5;
    }
  }
  return 3;
}

// FUNCTION: LEGOBATMAN 0x005e93a0
BoltPart_s *Bolt_HitParts(BOLT *bolt, NUVEC *points, NUVEC *minimum,
                          NUVEC *maximum, f32 radius, i32 reason) {
  BoltPart_s *part = (BoltPart_s *)Part;
  i32 i;
  i32 point;

  for (i = 0; i < MAXPARTS; ++i, ++part) {
    if (!(part->active & 1)) {
      continue;
    }
    if (!(part->flags & 0x08000000) && (part->flags & 0xa) != 0xa) {
      continue;
    }
    if (part->collision_max.x < minimum->x ||
        part->collision_min.x > maximum->x ||
        part->collision_max.z < minimum->z ||
        part->collision_min.z > maximum->z ||
        part->collision_max.y < minimum->y ||
        part->collision_min.y > maximum->y) {
      continue;
    }
    for (point = 2; point >= 0; --point) {
      if ((bolt->flags & 0x200) && point != 1) {
        continue;
      }
      if (SphereSphereOverlapScaleY(&part->position, part->collision_radius,
                                    part->collision_radius, &points[point],
                                    radius, radius)) {
        BoltSys->debris(bolt, points, point, &part->velocity, 0);
        Bolt_PlayHitSfx(bolt);
        if (bolt->owner && (bolt->owner->flags1fc & 1)) {
          NewRumble(*(nupad_s **)((BoltPlayerRef_s *)bolt->owner)->pad112c,
                    0.7f, 0);
        }
        bolt->active = 0;
        if (bolt->type) {
          void (*end_callback)(BOLT *) = bolt->type->fn[2];
          if (end_callback) {
            end_callback(bolt);
          }
        }
        if (BoltSys->hit_part && BoltSys->hit_part(bolt, part) == 1) {
          return part;
        }
        KillPart((PART_s *)part, reason);
        return part;
      }
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x005e95a0
void FUN_005e95a0(Unk5e95a0 *obj, nuvec_s *positions, i32 mode) {
  i32 handle;
  i32 i;
  i32 k;
  WorldInfo_CurrentlyActive();
  if (mode == -1) {
    mode = 1;
  }
  for (i = 0; i < 3; i++) {
    if (obj->flags & 0x20000200) {
      if (mode == -1) {
        if (i != 1) {
          continue;
        }
      } else if (mode != i) {
        continue;
      }
    } else if (mode != -1 && mode != i) {
      continue;
    }
    nuvec_s *pos = positions + i;
    for (k = 0; k < 3; k++) {
      handle = -1;
      AddFiniteShotDebrisEffect(&handle, obj->data->effects[k], pos, 1);
    }
  }
  if (obj->data->part != 0xffff) {
    AddFiniteShotPART((i16)obj->data->part, &obj->partpos, 1);
  }
}

// FUNCTION: LEGOBATMAN 0x005e9670
void BoltSys_FixUpBoltTypes(BTWorld_s *world) {
  if (BoltSys == 0)
    return;
  for (BTFixUp_s *fix = BoltSys->fixups; fix != 0 && fix->name != 0; fix++) {
    BoltTypeKw_s *type = BoltType_FindByName(fix->name, world);
    if (type != 0) {
      if (fix->id != 0)
        *fix->id = BoltType_FindIDByName(fix->name, world);
      type->fn[0] = fix->fn[0];
      type->fn[1] = fix->fn[1];
      type->fn[2] = fix->fn[2];
      type->fn[3] = fix->fn[3];
      type->fn[4] = fix->fn[4];
    }
  }
  for (i32 i = 0; i < CHARCOUNT; i++) {
    ((BTCharData_s *)GCDataList)[i].bolt_type =
        ((BTCharData_s *)GCDataList)[i].bolt_type_config;
    if (world != 0 && ((BTCharData_s *)GCDataList)[i].bolt_type_config != -1)
      ((BTCharData_s *)GCDataList)[i].bolt_type = BoltType_FindIDByName(
          BoltType_FindByID(((BTCharData_s *)GCDataList)[i].bolt_type_config,
                            world)
              ->name,
          world);
  }
}

// FUNCTION: LEGOBATMAN 0x005e9790
void BoltSys_Init(char *path, GizForceBoltSys *system, void *buf,
                  void *buf_end) {
  i32 file;
  i32 count;
  i32 inside;
  i32 perm_debris;
  NUFPAR *parser;

  if (system != 0) {
    BoltSys = system;
    if (system->debris == 0)
      system->debris =
          (void (*)(struct bolt_s *, NUVEC *, i32, NUVEC *, i32))FUN_005e95a0;
    if (BoltSys->shoot_origin == 0)
      BoltSys->shoot_origin =
          (void (*)(GameObject_s *, NUVEC *))Bolt_GetShootOrigin_Default;
    if (BoltSys->shoot_direction == 0)
      BoltSys->shoot_direction =
          (i32 (*)(GameObject_s *, NUVEC *,
                   struct BoltTypeKw_s *))Bolt_GetShootDirection_Default;
  }
  if (BoltSys != 0) {
    file = NuFileOpen(path, 0);
    if (file != 0) {
      count = 0;
      parser = NuFParOpen(file);
      if (parser != 0) {
        while (NuFParGetLine(parser) != 0) {
          if (NuFParGetWord(parser) != 0 &&
              NuStrICmp("bolttype_start", parser->word_buf) == 0)
            count++;
        }
        NuFParClose(parser);
        if (count != 0) {
          BoltSys->types = (BoltTypeKw_s *)GameBufferAlloc(
              (variptr_u *)buf, (variptr_u *)buf_end, count * 0xb0);
          BoltSys->count = 0;
          parser = NuFParOpen(file);
          NuFParPushCom(parser, BoltType_ConfigKeywords);
          inside = 0;
          if (parser != 0) {
            while (NuFParGetLine(parser) != 0) {
              if (NuFParGetWord(parser) != 0) {
                if (inside != 0) {
                  if (NuStrICmp(parser->word_buf, "bolttype_end") == 0) {
                    inside = 0;
                    if (NuStrICmp((char *)BT_bolttype, "null") != 0)
                      BoltSys->count++;
                  } else {
                    NuFParInterpretWord(parser);
                  }
                } else if (NuStrICmp(parser->word_buf, "bolttype_start") == 0) {
                  inside = 1;
                  perm_debris = (i32)perm_debrissys;
                  BT_worldinfo = 0;
                  BT_scene = things_scene;
                  BT_bolttype = &BoltSys->types[BoltSys->count];
                  g_unk00ac75ac = perm_debris;
                  *BT_bolttype = GlobalBoltType_Default;
                  BT_gdeb_moving_count = 0;
                }
              }
            }
            NuFParClose(parser);
          }
        }
      }
      NuFileClose(file);
    }
    BoltSys_FixUpBoltTypes(0);
  }
}

// FUNCTION: LEGOBATMAN 0x005e99d0
Unk_005e99d0_s *Unk_005e99d0_s::Get() { return this; }

// FUNCTION: LEGOBATMAN 0x005e9af0
Unk_005e9af0_s *Unk_005e9af0_s::Get() { return this; }

struct BoltBlowup_s {
  u8 pad0[0xa4];
  u32 flags; // 0xa4
  i16 f0a8;  // 0xa8
};
struct BoltOwner_s {
  u8 pad0[0x112c];
  BoltPad_s *pad112c; // 0x112c
  u8 pad1130[0x1158 - 0x1130];
  i32 f1158; // 0x1158
};
extern WORLDINFO_s *WORLD;
// GLOBAL: LEGOBATMAN 0x00ac7390
extern i32 g_unk00ac7390;
i32 GizmoSys_BoltHitPlat(GIZMOSYS_s *gizmo_sys, void *world, bolt_s *bolt_,
                         unsigned char *hit);
struct GIZMOBLOWUP_s;
GIZMOBLOWUP_s *GizmoBlowUp_FindFromPlatID(WORLDINFO_s *world, i32 platform_id);
struct GameObject_s;
i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type,
                      i32 damage, GameObject_s *obj, i32 flag);
void GameCam_HitJudder(void);

// FUNCTION: LEGOBATMAN 0x005e9c00
static i32 Bolt_HitPlatformPrivate(BOLT *bolt, u8 *processed) {
  BoltBlowup_s *blowup;
  BoltOwner_s *owner;
  i32 found = 0;
  BoltTypeKw_s *type;
  i32 dmg;
  u32 tflags;
  i16 sfx = bolt->type->sfx_hit;

  if (sfx != (i16)0xfffe) {
    if (sfx != (i16)0xffff)
      GameAudio_PlaySfxById(sfx, &bolt->position, 0, 0);
    else
      GameAudio_PlaySfx(0x3b, &bolt->position, 0, 0);
  }
  if ((bolt->hit_flags & 0x800) != 0 &&
      GizmoSys_BoltHitPlat((GIZMOSYS_s *)(*(void **)((u8 *)WORLD + 0x2b0c)),
                           ((BTWorld_s *)WORLD), (bolt_s *)bolt,
                           processed) != 0)
    return 1;
  blowup = (BoltBlowup_s *)GizmoBlowUp_FindFromPlatID((WORLDINFO_s *)WORLD,
                                                      bolt->hit_platform);
  if (blowup != 0) {
    if (g_unk00ac7390 == 0 && blowup->f0a8 != 0)
      return 0;
    tflags = blowup->flags;
    if ((tflags & 0x8000) != 0 ||
        ((tflags & 2) != 0 && (bolt->type->flags & 0x100000000ULL) != 0)) {
      owner = (BoltOwner_s *)bolt->owner;
      if (owner != 0 && (tflags & 0x80000) != 0 && owner->f1158 == 0)
        return 0;
      if ((tflags & 2) != 0 && (bolt->type->flags & 0x100000000ULL) == 0)
        return 0;
      type = bolt->type;
      if ((type->flags & 0x200000000ULL) != 0) {
        dmg = type->damage;
        GizmoBlowupBlowup((GIZMOBLOWUP_s *)blowup, 1, 0xe, dmg, 0, 1);
      } else if (GizmoBlowupBlowup((GIZMOBLOWUP_s *)blowup, 1, 3,
                                   dmg = type->damage, 0, 1) == 0) {
        return 1;
      }
      if (bolt->owner != 0)
        NewRumble(*(nupad_s **)((BoltOwner_s *)bolt->owner)->pad112c, 0.4f, 0);
      return 1;
    }
    found = 1;
  }
  if (((bolt->impact_surface != -1 &&
        (SurfaceTypes[bolt->impact_surface].flags & 0x1800) != 0 &&
        (bolt->flags & 0x100000100ULL) == 0) ||
       found != 0) &&
      (bolt->flags & 0x100) == 0) {
    GameAudio_PlaySfx(0x3c, &bolt->position, 0, 0);
    Bolt_AddDeflectedBolt(bolt, &bolt->direction, &bolt->hit_normal, processed);
    owner = (BoltOwner_s *)bolt->owner;
    if (owner != 0 && (((GameObject_s *)owner)->flags1fc & 0x80) != 0) {
      NewRumble(*(nupad_s **)owner->pad112c, 0.4f, 0);
      GameCam_HitJudder();
    }
  }
  return 0;
}

i32 GizmoBlowUp_Hit(GameObject_s *obj, nuvec_s *points, i32 count, f32 radius,
                    nuvec_s *minimum, nuvec_s *maximum, bolt_s *bolt_ptr,
                    i32 as_bolt, u8 *hit_flags);

// FUNCTION: LEGOBATMAN 0x005e9e10
static i32 Bolt_HitBlowupPrivate(BOLT *bolt, NUVEC *points, NUVEC *minimum,
                                 NUVEC *maximum, f32 radius, u8 *hit_flags) {
  NUVEC *hit_points;
  i32 count;
  if (bolt->flags & 0x200) {
    hit_points = &points[1];
    count = 1;
  } else {
    hit_points = points;
    count = 3;
  }
  if (GizmoBlowUp_Hit((GameObject_s *)bolt->owner, (nuvec_s *)hit_points, count,
                      radius, (nuvec_s *)minimum, (nuvec_s *)maximum,
                      (bolt_s *)bolt, 1, hit_flags)) {
    BoltSys->debris(bolt, points, -1, NULL, 0);
    if (bolt->owner) {
      NewRumble(*(nupad_s **)((BoltPlayerRef_s *)bolt->owner)->pad112c, 0.6f,
                0);
    }
    Bolt_End(bolt, 1);
    Bolt_PlayHitSfx(bolt);
    return 1;
  }
  return 0;
}

struct BoltLevel_s {
  u8 pad0[0xd0];
  f32 reflection_y; // 0xd0
};
struct BoltWorld_s {
  u8 pad0[0x12c];
  BoltLevel_s *level; // 0x12c
};

int NuSpecialExistsFn(nuhspecial_s *sp);
int NuSpecialDrawAt(nuhspecial_s *sp, NUMTX *mtx);
i32 MatrixReflectionVU0_AXISY(NUMTX *matrix, f32 plane, f32 reflect_y,
                              NUMTX *out);
// GLOBAL: LEGOBATMAN 0x00ab093c
extern i32 Paused;

struct BoltCInfo_s {
  u8 pad0[8];
  unsigned __int64 flags; // 0x08
};
// GLOBAL: LEGOBATMAN 0x0094176c
struct CHARCONTEXTINFO_s;
extern CHARCONTEXTINFO_s *CInfo;
// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 VehicleArea;
// GLOBAL: LEGOBATMAN 0x00aca578
extern i32 BonusArea;
// GLOBAL: LEGOBATMAN 0x00960564
extern i32 g_unk00960564;
// GLOBAL: LEGOBATMAN 0x00960480
extern i32 g_unk00960480;
// GLOBAL: LEGOBATMAN 0x0096047c
extern i32 g_unk0096047c;
// GLOBAL: LEGOBATMAN 0x009612e4
extern f32 Unk009612e4;
// GLOBAL: LEGOBATMAN 0x00aa0560
extern u16 temp_xrot;
// GLOBAL: LEGOBATMAN 0x00ac744c
extern BOLT *g_unk00ac744c;
struct BOLT_s;

i32 Player_HasDeflectBolts(GameObject_s *object);
i32 Player_HasDoubleBoltDamage_FromBolt(BOLT_s *bolt);
unsigned __int64 Cheats_CheckFlags(unsigned __int64 flags);
void NewBuzz(nupad_s *pad, float duration, i32 unused);
struct FlagView;
u32 ObjBlocking(GameObject_s *object);
struct Obj005dfb50;
i32 CannotKill(Obj005dfb50 *obj);
struct Unk63a200Obj;
i32 NewBlockAction(Unk63a200Obj *obj);
i32 FreezePlayer(GameObject_s *obj, f32 amount, GameObject_s *attacker);
i32 DeactivatePlayer(GameObject_s *obj, f32 time, GameObject_s *by);
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage,
              i32 flags, i32 probe, i32 context);
void ObjHitShield(GameObject_s *attacker, GameObject_s *target, i32 damage,
                  BOLT_s *bolt);
void CalculateInterceptVector(NUVEC *origin, NUVEC *target, NUVEC *velocity,
                              f32 speed, NUVEC *out, NUVEC *extra);

// View of the struck object.

// GLOBAL: LEGOBATMAN 0x00ab364c
extern GameObject_s *Obj;

// FUNCTION: LEGOBATMAN 0x005e9f00
void Bolt_HitGameObjectRC(NETMESSAGE &message) {
  u16 bolt_index;
  u16 object_index;
  NUVEC points[3];
  i32 hit;
  i32 client;
  NUVEC direction;
  NETMESSAGE &message_local = message;
  message_local.Read16(bolt_index);
  message_local.Read16(object_index);
  message_local.Read(&points[0], 4, 3);
  message_local.Read(&points[1], 4, 3);
  message_local.Read(&points[2], 4, 3);
  message_local.Read32(hit);
  message_local.Read32(client);
  BOLT *bolt = &Bolt[bolt_index];
  GameObject_s *object = (GameObject_s *)&((GameObject_s *)Obj)[object_index];
  BoltTypeKw_s *type = bolt->type;
  i32 keep = 0;
  if (BoltSys->stop_targeting != NULL && bolt->owner != NULL &&
      (bolt->owner->flags1fc & 0x80) != 0) {
    BoltSys->stop_targeting(bolt->owner, &bolt->position, 1);
  }
  i32 deflect;
  if ((object->flags1fc & 0x80) != 0 &&
      Player_HasDeflectBolts((GameObject_s *)object) != 0) {
    deflect = 1;
  } else {
    deflect = 0;
  }
  i32 cheat_deflect;
  if (Cheats_CheckFlags(0x100000) != 0 && (object->flags1fc & 0x80) != 0) {
    cheat_deflect = 1;
  } else {
    cheat_deflect = 0;
  }
  NewRumble(object->p112c->pad, 0.5f, 0);
  if (g_unk00960564 != -1 && object->character_context == g_unk00960564) {
    Bolt_PlayHitSfx(bolt);
  } else if (bolt->owner != NULL && object->coupled_trailer == bolt->owner) {
    keep = 1;
  } else if (((bolt->flags & 0x100) == 0 || deflect) &&
             (ObjBlocking((GameObject_s *)object) || deflect ||
              (((BoltCInfo_s *)CInfo)[object->character_context].flags &
               0x800000) != 0 ||
              ((((BoltCInfo_s *)CInfo)[object->character_context].flags &
                0x1000000) != 0 &&
               (object->b9e6 & 1) != 0) ||
              (object->flags1418 & 0x400) != 0 ||
              CannotKill((Obj005dfb50 *)object))) {
    BoltSys->debris(bolt, points, hit, &object->velocity, 1);
    if (g_unk00960480 != -1 && object->character_context == g_unk00960480) {
      NewBlockAction((Unk63a200Obj *)object);
    }
    GameAudio_PlaySfx(0x3d, &points[hit], 0, 0);
    g_unk00ac9ccc = 1;
    if ((g_unk0096047c != -1 && object->character_context == g_unk0096047c) ||
        deflect || bolt->time >= (f64)0.1f) {
      if (bolt->owner != NULL && (bolt->owner->flags1fc & 1) != 0) {
        CalculateInterceptVector(&points[hit], &bolt->owner->collision_position,
                                 &bolt->owner->velocity, bolt->speed,
                                 &direction, NULL);
      } else {
        NuVecSub(&direction, &bolt->previous_position, &points[hit]);
      }
      FindAnglesXY(&direction, NULL, NULL);
      if (((bolt->flags & 0x40) == 0 || deflect) &&
          (object->flags1fc & 0x80) != 0 &&
          ((g_unk0096047c != -1 &&
            object->character_context == g_unk0096047c) ||
           cheat_deflect) &&
          (object->p54->model_flags & 8) != 0 &&
          (bolt->owner == NULL || (bolt->owner->flags1fc & 1) == 0 ||
           ((bolt->owner->flags1fc & 1) != 0 &&
            (bolt->owner->flags1fc & 0x1000) != 0 &&
            (u8)bolt->owner->b257 == 0))) {
      } else {
        temp_yrot += (u16)(qrand() * (f64)(1.0f / 65535.0f) * 16384.0 - 8192.0);
        i_temp_xrot +=
            (i32)(qrand() * (f64)(1.0f / 65535.0f) * 16384.0 - 5461.0);
        if (i_temp_xrot < -0x2000) {
          i_temp_xrot = -0x2000;
        } else if (i_temp_xrot > 0x2000) {
          i_temp_xrot = 0x2000;
        }
        temp_xrot = (u16)i_temp_xrot;
      }
      NewBuzz(object->p112c->pad, 0.1f, 0);
      NUMTX matrix;
      BoltsMtxSetRotationXY(&matrix, temp_xrot, temp_yrot);
      BOLT *reflected = Bolt_Add((struct BoltObj_s *)object, &points[hit],
                                 &matrix, bolt->type_id, 0);
      if (reflected != NULL) {
        reflected->flags |= 0x10000000;
      }
    }
  } else if (object->f11cc == 1.0f ||
             ((object->p54->p24->b148 & 0x40) != 0 && VehicleArea != 0 &&
              BonusArea != 0) ||
             (object->current_hp == 0 &&
              (object->p54->model_flags & 0x2000) != 0) ||
             ((object->b1580 & 0x10) != 0 && object->p1158 == NULL)) {
    if ((bolt->flags & 0x4000000) != 0) {
      BoltSys->debris(bolt, points, hit, &object->velocity, 0);
      ObjHitShield((GameObject_s *)bolt->owner, (GameObject_s *)object,
                   type->damage, (BOLT_s *)bolt);
    } else {
      BoltSys->debris(bolt, points, hit, &object->velocity, 1);
      ObjHitShield((GameObject_s *)bolt->owner, (GameObject_s *)object, 0,
                   (BOLT_s *)bolt);
      GameAudio_PlaySfx(0x3c, &bolt->position, 0, 0);
      NewBuzz(object->p112c->pad, 0.1f, 0);
      if ((bolt->flags & 0x100000) == 0) {
        temp_yrot = NuAtan2D(bolt->position.x - object->collision_position.x,
                             bolt->position.z - object->collision_position.z);
        temp_yrot += (u16)(qrand() * (f64)(1.0f / 65535.0f) * 16384.0 - 5461.0);
        temp_xrot = (u16)(-1820.0 - qrand() * (f64)(1.0f / 65535.0f) * 6371.0);
        NUMTX matrix;
        BoltsMtxSetRotationXY(&matrix, temp_xrot, temp_yrot);
        g_unk00ac9ccc = 1;
        BOLT *reflected = Bolt_Add((struct BoltObj_s *)object, &points[hit],
                                   &matrix, bolt->type_id, 0);
        if (reflected != NULL) {
          reflected->flags |= 0x10000000;
        }
      }
    }
  } else {
    BoltSys->debris(bolt, points, hit, &object->velocity, 0);
    i32 damage;
    if ((bolt->flags & 0x800000) != 0) {
      damage = 0;
    } else {
      damage = type->damage;
      if (Player_HasDoubleBoltDamage_FromBolt((BOLT_s *)bolt)) {
        damage += damage;
      }
    }
    Bolt_PlayHitSfx(bolt);
    GameObject_s *owner = (GameObject_s *)bolt->owner;
    if (!(owner != NULL && (owner->flags1fc & 1) != 0 &&
          (owner->flags1fc & 0x80) == 0 && (owner->flags1f8 & 1) != 0 &&
          (owner->flags1f8 & 1) == (object->flags1f8 & 1))) {
      g_unk00ac744c = bolt;
      if ((type->flags & 0x80000000) != 0 &&
          (((BoltCInfo_s *)CInfo)[object->character_context].flags & 0x8000) ==
              0) {
        FreezePlayer((GameObject_s *)object, Unk009612e4,
                     (GameObject_s *)owner);
        if (bolt->owner != NULL) {
          NewBuzz(((GameObject_s *)bolt->owner)->p112c->pad, 0.1f, 0);
        }
      } else {
        ObjHitObj((GameObject_s *)owner, (GameObject_s *)object, damage,
                  bolt->hit_flags, 0, 0);
      }
      if ((bolt->flags & 0x800000) != 0 &&
          (((BoltCInfo_s *)CInfo)[object->character_context].flags &
           0x10000000) == 0 &&
          (((BoltCInfo_s *)CInfo)[object->character_context].flags & 0x8000) ==
              0 &&
          (object->p54->model_flags & 0x10) != 0 && g_unk009618dc != -1 &&
          object->p50->animations[g_unk009618dc] != NULL) {
        DeactivatePlayer((GameObject_s *)object, Unk009612e4, NULL);
        if (bolt->owner != NULL) {
          NewBuzz(((GameObject_s *)bolt->owner)->p112c->pad, 0.1f, 0);
        }
      }
    }
    if (bolt->owner != NULL && ((GameObject_s *)bolt->owner)->p112c != NULL) {
      NewRumble(((GameObject_s *)bolt->owner)->p112c->pad, 0.7f, 0);
    }
  }
  if (object->b257 == 0 && (object->flags1fc & 2) == 0) {
    f32 amount = object->p54->p24->walk_speed;
    if (object->scaled_radius > 1.0f) {
      amount /= object->scaled_radius;
    }
    object->velocity.x += bolt->direction.x * amount;
    object->velocity.z += bolt->direction.z * amount;
  }
  if ((object->flags1fc & 0x80) != 0) {
    GameCam_HitJudder();
  }
  if (!keep) {
    bolt->active = 0;
    if (bolt->type != NULL) {
      void (*end)(struct bolt_s *) = bolt->type->fn[2];
      if (end != NULL) {
        end(bolt);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005ea960
void Bolts_Draw(BoltWorld_s *world) {
  NUVEC scale = {0.0f, 0.0f, 0.0f};
  for (BOLT *bolt = Bolt; bolt != Bolt + 32; ++bolt) {
    if (bolt->active == 0) {
      continue;
    }
    BoltTypeKw_s *type = bolt->type;
    f32 size = bolt->scale;
    NUMTX matrix = bolt->effect_orientation;
    if (bolt->time < type->scaletime) {
      if ((type->flags & 0x2000000) != 0) {
        scale.y = size;
      } else {
        scale.y = (bolt->time / type->scaletime) * size;
      }
      if ((bolt->flags & 0x200) != 0) {
        scale.x = scale.z = scale.y;
      } else {
        scale.x = scale.z = size;
      }
      NuMtxPreScale(&matrix, &scale);
    } else if (bolt->scale != 1.0f) {
      scale.x = scale.y = scale.z = size;
      NuMtxPreScale(&matrix, &scale);
    }
    NuMtxTranslate(&matrix, &bolt->position);
    i32 drawn[2];
    drawn[0] = NuSpecialExistsFn(&type->obj)
                   ? NuSpecialDrawAt(&type->obj, &matrix)
                   : 0;
    drawn[1] = NuSpecialExistsFn(&type->glow_obj)
                   ? NuSpecialDrawAt(&type->glow_obj, &matrix)
                   : 0;
    if ((f64)bolt->reflection_height != 2000000.0) {
      NUMTX reflection;
      if (MatrixReflectionVU0_AXISY(&matrix, bolt->reflection_height,
                                    world->level->reflection_y, &reflection)) {
        if (NuSpecialExistsFn(&type->ref_obj)) {
          NuSpecialDrawAt(&type->ref_obj, &reflection);
        }
        if (NuSpecialExistsFn(&type->ref_glow_obj)) {
          NuSpecialDrawAt(&type->ref_glow_obj, &reflection);
        }
      }
    }
    if ((f64)bolt->floor_height != 2000000.0) {
      scale.x = scale.z = scale.y;
      NuMtxSetScale(&matrix, &scale);
      NuMtxRotateZInline((f32 *)&matrix, bolt->surface_z_rotation);
      NuMtxRotateXInline((f32 *)&matrix, bolt->surface_x_rotation);
      NUMTX *shadow_matrix = &matrix;
      matrix.m30 = bolt->position.x;
      matrix.m31 = (f32)((f64)bolt->floor_height + (f64)0.005f);
      matrix.m32 = bolt->position.z;
      NuSpecialDrawAt(&type->shadow_obj, shadow_matrix);
    }
    if (drawn[0] != 0 || drawn[1] != 0) {
      bolt->drawn = 1;
    } else if (Paused == 0 && bolt->drawn != 0 && (bolt->flags & 0x20) == 0) {
      bolt->active = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005eabf0
void BoltTypes_Configure(BTWorld_s *world, char *config) {
  memset(world->bolt_types, 0, sizeof(world->bolt_types));
  NUFPAR *parser = NuFParCreateMem("bolttypes", config, 0xffff);
  if (parser == NULL) {
    return;
  }

  NuFParPushCom(parser, BoltType_ConfigKeywords);
  BoltTypeKw_s type;
  i32 reading_type = 0;
  while (NuFParGetLine(parser) != 0) {
    if (NuFParGetWord(parser) == 0) {
      continue;
    }

    if (reading_type != 0) {
      if (NuStrICmp(parser->word_buf, "bolttype_end") == 0) {
        reading_type = 0;
        if (type.name[0] != '\0') {
          Unk005e8700(&type, world);
        }
      } else {
        NuFParInterpretWord(parser);
      }
      continue;
    }

    if (NuStrICmp(parser->word_buf, "bolttype_start") == 0) {
      reading_type = 1;
      BT_worldinfo = world;
      BT_bolttype = &type;
      BT_scene = things_scene;
      g_unk00ac75ac = world->i138;
      memcpy(&type, &GlobalBoltType_Default, sizeof(type));
      type.name[0] = '\0';
      type.debris_moving[0] = -1;
      type.debris_moving[1] = -1;
      BT_gdeb_moving_count = 0;
    }
  }
  NuFParDestroy(parser);
}

// GLOBAL: LEGOBATMAN 0x00960894
extern WORLDINFO_s *WORLD;

struct BoltCtxEntry_s {
  u32 id;
  u32 flags; // 0x4
};
// GLOBAL: LEGOBATMAN 0x00a94780
struct ACTIONINFO_s;
extern ACTIONINFO_s *APIActionInfo;
// GLOBAL: LEGOBATMAN 0x00aa0560
extern u16 temp_xrot;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;

// GLOBAL: LEGOBATMAN 0x0095fd20
extern nuvec_s v010;
// GLOBAL: LEGOBATMAN 0x009f7a44
extern "C" nuvec_s ShadNorm;
// GLOBAL: LEGOBATMAN 0x009ca98c
extern f32 g_unk009ca98c;
// GLOBAL: LEGOBATMAN 0x00aca588
extern i32 g_unk00aca588;
// GLOBAL: LEGOBATMAN 0x00ab3648
extern i32 HIGHGAMEOBJECT;
struct Unk0048acaBolt;
struct TechnoFlagView;
i32 GizmoSys_BoltHit(GIZMOSYS_s *system, void *world, Unk0048acaBolt *bolt,
                     nuvec_s *points, nuvec_s *minimum, nuvec_s *maximum,
                     f32 radius, u8 *hit_flags);
u32 Techno_GetFlag25(TechnoFlagView *t);
extern "C" f32 NewRayCastGetTOFI(void);
extern "C" void NewTerrHitInfo(u8 *info);
extern "C" i32 ShadowInfo(void);
extern "C" i32 NewShadowOnPlatform(void);
extern void AddVariableShotDebrisEffectTimed5(
    i32 effect_index, nuvec_s *position, nuvec_s *momentum,
    nuvec_s *position_delta, i32 count, f32 duration,
    numtx_s *emitter_orientation, numtx_s *particle_orientation,
    u16 render_priority, i8 timed_flags);
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);
f32 FindReflectionNoPlatforms(nuvec_s *position);
i32 Bolt_HitGameObject(BOLT *bolt, struct BoltObj_s *object, NUVEC *points,
                       NUVEC *minimum, NUVEC *maximum, f32 radius,
                       u8 *hit_flags);
i32 FUN_005eb160(BOLT *bolt, NUVEC *points, NUVEC *minimum, NUVEC *maximum,
                 f32 radius, u8 *hit_flags);

void Bolt_HitGameObjectRC(NETMESSAGE &message);

// FUNCTION: LEGOBATMAN 0x005eae50
i32 Bolt_HitGameObject(BOLT *bolt, struct BoltObj_s *object, NUVEC *points,
                       NUVEC *minimum, NUVEC *maximum, f32 radius,
                       u8 *hit_flags) {
  NUVEC center = ((GameObject_s *)object)->collision_position;
  i32 hit;
  for (hit = 2; hit >= 0; --hit) {
    NUVEC point;
    if ((bolt->flags & 0x200) != 0 && hit != 1) {
      continue;
    }
    point = points[hit];
    if ((bolt->flags & 0x8000000) != 0 && bolt->time >= bolt->type->scaletime) {
      center.y = 0.0f;
      point.y = 0.0f;
    }
    if (SphereSphereOverlapScaleY(&center, ((GameObject_s *)object)->radius,
                                  ((GameObject_s *)object)->height, &point,
                                  radius, radius)) {
      u16 bolt_index = static_cast<u16>(bolt - Bolt);
      u16 object_index =
          static_cast<u16>(((GameObject_s *)object) - ((GameObject_s *)Obj));
      NETMESSAGE message(32);
      message.Write16(bolt_index);
      message.Write16(object_index);
      message.Write(&points[0], 4, 3);
      message.Write(&points[1], 4, 3);
      message.Write(&points[2], 4, 3);
      message.Write32(hit);
      message.Write32(netclient);
      Bolt_HitGameObjectRC(message);
      return 1;
    }
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00ab3648
extern i32 HIGHGAMEOBJECT;

// GLOBAL: LEGOBATMAN 0x00ad3b60
extern nuvec_s APIObjectZeroMomentumPC;

struct BoltItemType_s {
  u8 pad0[0xea];
  i16 sfx_shoot; // 0xea
};

struct PLAYERITEMTYPE_s;
PLAYERITEMTYPE_s *PlayerItemType_FindFromIx(i32 ix);
i32 ObjHitObj_Flags(GameObject_s *object);
void AddFiniteShotDebrisEffect2(i32 *handle, i32 effect, NUVEC *position,
                                NUVEC *emitter_momentum,
                                NUVEC *particle_momentum, i32 count);

// FUNCTION: LEGOBATMAN 0x005eb160
i32 FUN_005eb160(BOLT *bolt, NUVEC *points, NUVEC *minimum, NUVEC *maximum,
                 f32 radius, u8 *hit_flags) {
  GameObject_s *o = (GameObject_s *)Obj;
  GameObject_s *p;
  i32 i = 0;
  unsigned __int64 flag80;
  unsigned __int64 flag8000000;

  if (0 < HIGHGAMEOBJECT) {
    do {
      if ((o->flags1fc & 1) != 0 && (o->flags1fc & 0x1000) != 0 &&
          (u8)o->b257 == 0) {
        p = bolt->owner;
        if (o != p && (o->flags130c & 0x20) == 0 &&
            (p == 0 || p->p1158 == 0 || o != p->p1158)) {
          flag80 = bolt->flags & 0x80;
          if ((flag80 == 0 || (u8)o->b24c != 0xff ||
               (o->p1158 != 0 && (u8)o->p1158->b24c != 0xff)) &&
              (((BoltCInfo_s *)CInfo)[(i8)(u8)o->character_context].flags &
               0x8080) == 0 &&
              (o->flags1310 & 0x40000) == 0 &&
              (VehicleArea == 0 || BonusArea != 0 || p == 0 ||
               (u8)p->b24c == 0xff || (u8)o->b24c == 0xff) &&
              (o->p54->p24->flags13c & 0x8000) == 0 &&
              !(o->collision_max.x < minimum->x) &&
              !(o->collision_min.x > maximum->x) &&
              !(o->collision_max.z < minimum->z) &&
              !(o->collision_min.z > maximum->z)) {
            flag8000000 = bolt->flags & 0x8000000;
            if ((flag8000000 != 0 || (!(o->collision_max.y < minimum->y) &&
                                      !(o->collision_min.y > maximum->y))) &&
                o->coupled_trailer != p &&
                (p == 0 || p->p1158 == 0 || o != p->p1158) &&
                (flag80 == 0 || (u8)o->b24c != 0xff ||
                 (o->p1158 != 0 && (u8)o->p1158->b24c != 0xff)) &&
                (VehicleArea == 0 || BonusArea != 0 || p == 0 ||
                 (u8)p->b24c == 0xff || (u8)o->b24c == 0xff) &&
                !(o->collision_max.x < minimum->x) &&
                !(o->collision_min.x > maximum->x) &&
                !(o->collision_max.z < minimum->z) &&
                !(o->collision_min.z > maximum->z) &&
                (flag8000000 != 0 || (!(o->collision_max.y < minimum->y) &&
                                      !(o->collision_min.y > maximum->y)))) {
              if (Bolt_HitGameObject(bolt, (struct BoltObj_s *)o, points,
                                     minimum, maximum, radius, hit_flags) != 0)
                return 1;
            }
          }
        }
      }
      i++;
      o++;
    } while (i < HIGHGAMEOBJECT);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005eb4a0
void Bolt_Init(BOLT *bolt, NETMESSAGE &message) {
  i16 owner_index;
  NUVEC position;
  NUMTX orientation;
  i32 type_id;
  i32 hit_flags;
  NUVEC old_points[3];
  i32 handle;
  NUVEC offset;
  message.ReadS16(owner_index);
  message.Read(&position, 4, 3);
  message.Read(&orientation, 4, 16);
  message.Read32(type_id);
  message.Read32(hit_flags);
  GameObject_s *owner =
      owner_index >= 0 ? &((GameObject_s *)Obj)[owner_index] : NULL;
  BoltTypeKw_s *type = BoltType_FindByID(type_id, ((BTWorld_s *)WORLD));
  NUVEC momentum = APIObjectZeroMomentumPC;
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  i32 no_sfx = g_unk00ac9ccc;
  g_unk00ac9ccc = 0;
  i32 no_momentum = BoltNoObjectMomentum;
  BoltNoObjectMomentum = 0;
  g_unk00ac7594 = -1;
  if (type == NULL || !NuSpecialExistsFn(&type->obj))
    return;
  if (bolt->active != 0) {
    Bolt_GeneratePointsPrivate(bolt, old_points);
    BoltSys->debris(bolt, old_points, -1, NULL, 0);
  }
  bolt->type = type;
  bolt->type_id = type_id;
  bool override_speed =
      BoltOverridePlayerSpeed != 0.0f && BoltOverridePlayerDuration != 0.0f;
  if (override_speed) {
    bolt->speed = BoltOverridePlayerSpeed;
    bolt->lifetime = BoltOverridePlayerDuration;
  } else {
    bolt->speed = type->speed;
    bolt->lifetime = type->duration;
  }
  bolt->acceleration_y = type->gravity;
  f32 radius = type->radius;
  bolt->radius = radius;
  bolt->scale = type->scale;
  bolt->index = bolt - Bolt;
  if (hit_flags == 0)
    bolt->hit_flags = ObjHitObj_Flags((GameObject_s *)owner);
  else
    bolt->hit_flags = hit_flags;
  bolt->hit_flags |= 0x80;
  if (owner == NULL || (u8)owner->b24c == 0xff || (owner->flags1fc & 0x80) != 0)
    bolt->hit_flags |= 0x10000;
  unsigned __int64 flags = type->flags;
  i32 shoot_id = -1;
  if (owner != NULL) {
    if ((owner->flags1fc & 0x80) != 0) {
      flags |= 0x28;
      if ((u8)owner->b24c == 0)
        flags |= 1;
      else if ((u8)owner->b24c == 1)
        flags |= 2;
    }
    bool add_speed = InitBolt_AddMomentumType != NULL &&
                     InitBolt_AddMomentumType(bolt, owner, &momentum) != 0;
    if (!add_speed)
      add_speed = (owner->p54->model_flags & 0x4000000) != 0 ||
                  ((owner->flags1fc & 0x80) != 0 &&
                   (owner->p54->model_flags & 0x2000) != 0);
    if (add_speed && !no_momentum) {
      f32 speed = owner->facing_direction.z * owner->velocity.z +
                  owner->facing_direction.x * owner->velocity.x;
      if (speed < 0.0f)
        speed = 0.0f;
      bolt->speed += speed;
    }
    if (owner->p1158 != NULL)
      flags |= 0x40000;
    if (BoltInitSfxFn != NULL) {
      shoot_id = BoltInitSfxFn(owner);
    } else if ((i8)owner->b1329 != -1) {
      BoltItemType_s *item =
          (BoltItemType_s *)PlayerItemType_FindFromIx((i8)owner->b1329);
      if (item != NULL)
        shoot_id = item->sfx_shoot;
    }
    if (shoot_id == -1)
      shoot_id = owner->p54->p24->sfx_shoot;
  }
  if (shoot_id == -1)
    shoot_id = type->sfx_shoot;
  g_unk00ac7594 = shoot_id;
  if (no_sfx == 0 && shoot_id != -1)
    GameAudio_PlaySfxById(shoot_id, &position, 0, 0);
  g_unk00ac75b0 = position;
  bolt->time = 0.0f;
  bolt->owner = owner;
  bolt->position = position;
  bolt->previous_position = position;
  bolt->flags = flags | (hit_flags & 0x10);
  bolt->active = 1;
  bolt->drawn = 0;
  bolt->hit_platform = -1;
  bolt->floor_height = 2000000.0f;
  bolt->reflection_height = 2000000.0f;
  bolt->owner_surface = -1;
  if (owner != NULL) {
    if ((f64)owner->f21c != 2000000.0) {
      bolt->floor_height = owner->f21c;
      bolt->surface_x_rotation = owner->shadow_pitch;
      bolt->surface_z_rotation = owner->shadow_roll;
    }
    if ((f64)owner->f1548 != 2000000.0 && owner->reflection_enabled == 2)
      bolt->reflection_height = owner->f1548;
  }
  if (((bolt->flags >> 9) & 1) != 0)
    bolt->collision_radius = bolt->radius;
  else
    bolt->collision_radius = (f32)((f64)bolt->radius * (f64)(1.0f / 3.0f));
  bolt->radius *= bolt->scale;
  bolt->collision_radius *= bolt->scale;
  if (type->debris_shoot != -1) {
    handle = -1;
    if (owner != NULL)
      AddFiniteShotDebrisEffect2(&handle, type->debris_shoot, &bolt->position,
                                 NULL, &owner->velocity, 1);
    else
      AddFiniteShotDebrisEffect(&handle, type->debris_shoot, &bolt->position,
                                1);
  }
  bolt->velocity.y = 0.0f;
  bolt->velocity.x = 0.0f;
  bolt->velocity.z = bolt->speed;
  NuMtxSetRotationX(&bolt->effect_orientation, 0x4000);
  bolt->orientation = orientation;
  NuVecMtxRotate(&bolt->velocity, &bolt->velocity, &bolt->orientation);
  NuVecAdd(&bolt->velocity, &bolt->velocity, &momentum);
  NuVecNorm(&bolt->direction, &bolt->velocity);
  if ((bolt->flags & 0x1000) != 0)
    Bolt_OrientationPrivate(bolt);
  else
    NuMtxMulR(&bolt->effect_orientation, &bolt->effect_orientation,
              &bolt->orientation);
  NUVEC points[3];
  points[1] = bolt->position;
  if (((bolt->flags >> 9) & 1) == 0) {
    offset.x = offset.y = 0.0f;
    offset.z = bolt->collision_radius + bolt->collision_radius;
    NuVecMtxRotate(&offset, &offset, &bolt->orientation);
    NuVecSub(&points[0], &bolt->position, &offset);
    NuVecAdd(&points[2], &bolt->position, &offset);
  }
  f32 x = bolt->position.x;
  bolt->bounds_min.x = x - bolt->radius;
  f32 y = bolt->position.y;
  bolt->bounds_min.y = y - bolt->radius;
  f32 z = bolt->position.z;
  bolt->bounds_min.z = z - bolt->radius;
  bolt->bounds_max.x = bolt->position.x + bolt->radius;
  bolt->bounds_max.y = bolt->position.y + bolt->radius;
  bolt->bounds_max.z = bolt->position.z + bolt->radius;
  f32 initial_distance = bolt->speed * bolt->lifetime;
  NUVEC movement;
  NuVecScale(&movement, &bolt->direction, (f32)((f64)bolt->speed * (f64)0.2f));
  if (bolt->acceleration_y != 0.0f)
    movement.y = (f32)((f64)bolt->velocity.y * (f64)0.2f +
                       (f64)bolt->acceleration_y * 0.5 * (f64)0.040000003f);
  f32 back_distance;
  if (owner != NULL) {
    if ((owner->p54->model_flags & 0x2000) == 0 &&
        (owner->p54->p24->flags13c & 0x80) == 0)
      back_distance = (f32)((f64)owner->collision_radius * 3.0);
    else
      back_distance = owner->collision_radius;
  } else {
    back_distance = 0.01f;
  }
  NUVEC back;
  NUVEC start;
  NuVecScale(&back, &bolt->direction, back_distance);
  NuVecSub(&start, &bolt->position, &back);
  NuVecAdd(&movement, &movement, &back);
  bolt->ray_radius = bolt->collision_radius;
  bolt->ray_time = 0.2f;
  if ((bolt->flags & 4) == 0 && Bolt_RayCastPrivate(bolt, &start, &movement)) {
    f32 offset_time = back_distance / initial_distance * bolt->lifetime;
    bolt->lifetime = offset_time + bolt->ray_time;
    f32 hit_time = NewRayCastGetTOFI() * bolt->lifetime;
    hit_time -= offset_time;
    bolt->lifetime = hit_time;
    if (bolt->lifetime <= 0.0f) {
      NuVecAdd(&start, &start, &movement);
      for (i32 i = 0; i < 3; ++i) {
        if (type->debris_hit[i] != -1) {
          handle = -1;
          AddFiniteShotDebrisEffect(&handle, type->debris_hit[i], &start, 1);
        }
      }
      bolt->active = 0;
      if (bolt->type) {
        void (*end_callback)(BOLT *) = bolt->type->fn[2];
        if (end_callback)
          end_callback(bolt);
      }
      if ((bolt->flags & 0x10000) == 0 &&
          !FUN_005eb160(bolt, points, &bolt->bounds_min, &bolt->bounds_max,
                        bolt->collision_radius, NULL)) {
        if (!(((bolt->flags & 0x13) != 0 ||
               (bolt->owner != NULL && ((bolt->owner->flags1410 & 1) != 0 ||
                                        bolt->owner->use_action == 5))) &&
              ((bolt->hit_platform != -1 &&
                Bolt_HitPlatformPrivate(bolt, NULL)) ||
               GizmoSys_BoltHit(*(GIZMOSYS_s **)((u8 *)world + 0x2b0c), world,
                                (Unk0048acaBolt *)bolt, points,
                                &bolt->bounds_min, &bolt->bounds_max,
                                bolt->collision_radius, NULL) ||
               Bolt_HitBlowupPrivate(bolt, points, &bolt->bounds_min,
                                     &bolt->bounds_max, bolt->collision_radius,
                                     NULL) ||
               Bolt_HitParts(bolt, points, &bolt->bounds_min, &bolt->bounds_max,
                             bolt->collision_radius,
                             Unk_005e9370((Unk5e9370Obj *)bolt)) != NULL)))
          Bolt_PlayHitSfx(bolt);
        if (BoltSys->stop_targeting != NULL && bolt->owner != NULL &&
            (bolt->owner->flags1fc & 0x80) != 0)
          BoltSys->stop_targeting(bolt->owner, &bolt->position, 1);
      }
    }
  }
  if (type->fn[0] != NULL)
    type->fn[0](bolt);
}

// FUNCTION: LEGOBATMAN 0x005ebf50
BOLT *Bolt_Add(struct BoltObj_s *owner, NUVEC *position, NUMTX *matrix,
               i32 type_id, u32 hit_flags) {
  BoltTypeKw_s *type = BoltType_FindByID(type_id, ((BTWorld_s *)WORLD));
  BOLT *bolt = NULL;
  if (type != NULL && NuSpecialExistsFn(&type->obj) != 0) {
    bolt = Bolt_Alloc();
    if (bolt != NULL) {
      u16 owner_index =
          owner != NULL ? (u16)(((GameObject_s *)owner) - ((GameObject_s *)Obj))
                        : 0xffff;
      NETMESSAGE message(32);
      message.Write16(owner_index);
      message.Write(position, 4, 3);
      message.Write(matrix, 4, 16);
      message.Write32(type_id);
      message.Write32(*(i32 *)&hit_flags);
      Bolt_Init(bolt, message);
    }
  }
  return bolt;
}

// FUNCTION: LEGOBATMAN 0x005ec120
void Bolts_Update(BTWorld_s *world) {
  NUVEC offset;
  NUVEC points[3];
  NUVEC normal = v010;
  u8 processed[32] = {};
  BOLT *bolt = Bolt;
  for (i32 index = 0; index < 32; ++index, ++bolt) {
    if (!bolt->active || processed[index]) {
      continue;
    }
    if (bolt->owner != NULL) {
      u32 owner_flags = bolt->owner->flags1fc;
      if ((owner_flags & 1) == 0 || (owner_flags & 0x1000) == 0) {
        bolt->owner = NULL;
      }
    }
    BoltTypeKw_s *type = bolt->type;
    if ((bolt->flags & 4) == 0) {
      bolt->ray_time -= FRAMETIME;
      if (bolt->ray_time <= 0.0f) {
        NUVEC movement;
        NuVecScale(&movement, &bolt->direction, (f32)((f64)0.2f * bolt->speed));
        bolt->ray_time = 0.2f;
        if (bolt->acceleration_y != 0.0f) {
          movement.y =
              (f32)((f64)0.2f * bolt->velocity.y +
                    (f64)bolt->acceleration_y * .5 * 0.04000000283122063);
        }
        NuVecAdd(&offset, &bolt->position, &movement);
        NuVecSub(&movement, &offset, &bolt->ray_end);
        if (Bolt_RayCastPrivate(bolt, &bolt->ray_end, &movement)) {
          u8 info[4];
          NewRayCastGetImpactNormal(&normal);
          NewTerrHitInfo(info);
          bolt->lifetime = NewRayCastGetTOFI() * bolt->ray_time + bolt->time;
          void (*ricochet_callback)(BOLT *, NUVEC *) =
              (void (*)(BOLT *, NUVEC *))bolt->type->fn[3];
          if (ricochet_callback != NULL) {
            ricochet_callback(bolt, &normal);
          }
        }
        bolt->reflection_height = 2000000.0f;
        f32 height = GameShadow(NULL, &bolt->position, g_unk009ca98c, -1);
        if (height != 2000000.0f) {
          if (NuSpecialExistsFn(&type->shadow_obj)) {
            bolt->floor_height = height;
            FindAnglesZX(&ShadNorm, &bolt->surface_x_rotation,
                         &bolt->surface_z_rotation);
          }
          u32 surface = ShadowInfo();
          if (surface <= 31 && ((SurfaceTypes[surface].flags >> 1) & 1) != 0) {
            bolt->reflection_height = height;
          } else if (static_cast<f32>(NewShadowOnPlatform()) != -1.0f) {
            bolt->reflection_height =
                FindReflectionNoPlatforms(&bolt->position);
          }
        }
      }
    }
    bolt->time += FRAMETIME;
    if (type->fn[1] != NULL) {
      type->fn[1](bolt);
    }
    if (bolt->acceleration_y != 0.0f || (bolt->flags & 0x400000000) != 0) {
      bolt->velocity.y += FRAMETIME * bolt->acceleration_y;
      bolt->speed = NuVecMag(&bolt->velocity);
      NuVecNorm(&bolt->direction, &bolt->velocity);
      if (((bolt->flags >> 12) & 1) != 0) {
        Bolt_OrientationPrivate(bolt);
      }
    }
    bolt->position.x += bolt->velocity.x * FRAMETIME;
    bolt->position.y += bolt->velocity.y * FRAMETIME;
    bolt->position.z += bolt->velocity.z * FRAMETIME;
    points[1] = bolt->position;
    if (((bolt->flags >> 9) & 1) == 0) {
      offset.x = offset.y = 0.0f;
      offset.z = bolt->collision_radius + bolt->collision_radius;
      NuVecMtxRotate(&offset, &offset, &bolt->orientation);
      NuVecSub(&points[0], &bolt->position, &offset);
      NuVecAdd(&points[2], &bolt->position, &offset);
    }
    bolt->bounds_min.x = bolt->position.x - bolt->radius;
    bolt->bounds_min.y = bolt->position.y - bolt->radius;
    bolt->bounds_min.z = bolt->position.z - bolt->radius;
    bolt->bounds_max.x = bolt->position.x + bolt->radius;
    bolt->bounds_max.y = bolt->position.y + bolt->radius;
    bolt->bounds_max.z = bolt->position.z + bolt->radius;
    if (bolt->time >= bolt->lifetime) {
      i32 surface_hit = 0;
      if (bolt->impact_surface != -1) {
        NUVEC reflection;
        Bolt_Reflect(&bolt->hit_normal, &bolt->velocity, &reflection);
        NuVecScale(&reflection, &reflection, 0.2f);
        surface_hit = 1;
        if (bolt->hit_platform != -1 && bolt->impact_surface != -1 &&
            (SurfaceTypes[bolt->impact_surface].flags & 0x1000) != 0) {
          BoltSys->debris(bolt, points, -1, &reflection, 1);
        } else {
          BoltSys->debris(bolt, points, -1, &reflection, 0);
        }
      } else {
        BoltSys->debris(bolt, points, -1, NULL, 0);
      }
      Bolt_End(bolt, 1);
      if ((bolt->flags & 0x10000) != 0 ||
          FUN_005eb160(bolt, points, &bolt->bounds_min, &bolt->bounds_max,
                       bolt->collision_radius, NULL) != 0) {
        continue;
      }
      i32 hit = 0;
      if ((bolt->flags & 0x13) != 0 ||
          (bolt->owner != NULL &&
           ((bolt->owner->flags1410 & 1) != 0 || bolt->owner->use_action == 5 ||
            Techno_GetFlag25((TechnoFlagView *)bolt->owner) != 0))) {
        if (bolt->hit_platform != -1) {
          if (Bolt_HitPlatFn == NULL || !Bolt_HitPlatFn(bolt)) {
            Bolt_HitPlatformPrivate(bolt, processed);
          }
          hit = 1;
        } else if (GizmoSys_BoltHit(world->gizmo_sys, world,
                                    (Unk0048acaBolt *)bolt, points,
                                    &bolt->bounds_min, &bolt->bounds_max,
                                    bolt->collision_radius, NULL)) {
          hit = 1;
        } else if (Bolt_HitBlowupPrivate(bolt, points, &bolt->bounds_min,
                                         &bolt->bounds_max,
                                         bolt->collision_radius, NULL)) {
          hit = 1;
        } else if (Bolt_HitParts(bolt, points, &bolt->bounds_min,
                                 &bolt->bounds_max, bolt->collision_radius,
                                 Unk_005e9370((Unk5e9370Obj *)bolt))) {
          hit = 1;
        }
      } else if (surface_hit && bolt->hit_platform != -1 &&
                 bolt->impact_surface != -1 &&
                 (SurfaceTypes[bolt->impact_surface].flags & 0x1000) != 0) {
        GameAudio_PlaySfx(0x3c, &bolt->position, 0, 0);
        Bolt_AddDeflectedBolt(bolt, &bolt->direction, &bolt->hit_normal,
                              processed);
      }
      if (!hit) {
        if (surface_hit && bolt->impact_surface >= 0 &&
            bolt->impact_surface < 32 &&
            (SurfaceTypes[bolt->impact_surface].flags & 0x800) != 0 &&
            (bolt->flags & 0x8000) == 0) {
          GameAudio_PlaySfx(0x3c, &bolt->position, 0, 0);
          Bolt_AddDeflectedBolt(bolt, &bolt->velocity, &bolt->hit_normal,
                                processed);
        } else if ((bolt->flags & 0x80000) == 0) {
          Bolt_PlayHitSfx(bolt);
        }
      }
      if (BoltSys->stop_targeting != NULL && bolt->owner != NULL &&
          (bolt->owner->flags1fc & 0x80) != 0) {
        BoltSys->stop_targeting(bolt->owner, &bolt->position, 1);
      }
    } else {
      if (Bolt_HitCustomFn != NULL) {
        Bolt_HitCustomFn(bolt, points);
      }
      for (i32 i = 0; i < 2; ++i) {
        if (type->debris_moving[i] != -1 && type->debris_moving_count[i] > 0) {
          NUMTX matrix;
          NuMtxSetRotationX(&matrix, -0x4000);
          if (bolt->owner != NULL) {
            NuMtxSetRotationX(&matrix, 0x4000);
            NuMtxRotateY(&matrix, bolt->owner->movement_angle);
            Unk_GameObject54_24 *game_character = bolt->owner->p54->p24;
            i32 joint = game_character->weapon_shoot_joints[0];
            if (joint == -1 ||
                bolt->owner->p50->locator_present[joint] == NULL) {
              joint = game_character->weapon_joints[0];
            }
            if ((bolt->flags & 0x80000000) != 0 && VehicleArea == 0 &&
                joint != -1 &&
                bolt->owner->p50->locator_present[joint] != NULL) {
              AddVariableShotDebrisEffectTimed5(
                  type->debris_moving[i],
                  (NUVEC *)&bolt->owner->locator_matrices[joint].m30, NULL,
                  &bolt->velocity, type->debris_moving_count[i], FRAMETIME,
                  &matrix, NULL, 20000, 0);
            }
            NuMtxSetRotationX(&matrix, 0x4000);
            NuMtxRotateY(&matrix, bolt->owner->movement_angle);
          }
          if ((bolt->flags & 0x400000000) != 0 && g_unk00aca588 != 0 &&
              bolt->owner != NULL && bolt->owner->v964.x <= 0.0f) {
            bolt->position.y = bolt->owner->water_height;
          }
          AddVariableShotDebrisEffectTimed5(
              type->debris_moving[i], &bolt->position, NULL, &bolt->velocity,
              type->debris_moving_count[i], FRAMETIME, &matrix, NULL, 20000, 0);
        }
      }
      if ((bolt->flags & 0x10000) != 0) {
        continue;
      }
      i32 hit = 0;
      GameObject_s *object = (GameObject_s *)Obj;
      for (i32 i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
        if (!(object->flags1fc & 1) || !(object->flags1fc & 0x1000) ||
            (u8)object->b257 != 0) {
          continue;
        }
        GameObject_s *owner = bolt->owner;
        if (object == owner || (object->flags130c & 0x20) != 0) {
          continue;
        }
        if (owner != NULL && owner->p1158 != NULL && object == owner->p1158) {
          continue;
        }
        unsigned __int64 flags = bolt->flags;
        if ((flags & 0x80) != 0 && (u8)object->b24c == 0xff &&
            (object->p1158 == NULL || (u8)object->p1158->b24c == 0xff)) {
          continue;
        }
        if ((((BoltCInfo_s *)CInfo)[(i8)(u8)object->character_context].flags &
             0x8080) != 0 ||
            (object->flags1310 & 0x40000) != 0) {
          continue;
        }
        if (VehicleArea != 0 && BonusArea == 0 && owner != NULL &&
            (u8)owner->b24c != 0xff && (u8)object->b24c != 0xff) {
          continue;
        }
        if ((object->p54->p24->flags13c & 0x8000) != 0) {
          continue;
        }
        if (object->collision_max.x < bolt->bounds_min.x ||
            object->collision_min.x > bolt->bounds_max.x ||
            object->collision_max.z < bolt->bounds_min.z ||
            object->collision_min.z > bolt->bounds_max.z) {
          continue;
        }
        if ((flags & 0x8000000) == 0 &&
            (object->collision_max.y < bolt->bounds_min.y ||
             object->collision_min.y > bolt->bounds_max.y)) {
          continue;
        }
        if (Bolt_HitGameObject(bolt, (struct BoltObj_s *)object, points,
                               &bolt->bounds_min, &bolt->bounds_max,
                               bolt->collision_radius, processed)) {
          hit = 1;
          break;
        }
      }
      if (hit) {
        continue;
      }
      if ((bolt->flags & 0x13) != 0 ||
          (bolt->owner != NULL && ((bolt->owner->flags1410 & 1) != 0 ||
                                   bolt->owner->use_action == 5))) {
        if (GizmoSys_BoltHit(world->gizmo_sys, world, (Unk0048acaBolt *)bolt,
                             points, &bolt->bounds_min, &bolt->bounds_max,
                             bolt->collision_radius, processed)) {
          continue;
        }
        if (Bolt_HitBlowupPrivate(bolt, points, &bolt->bounds_min,
                                  &bolt->bounds_max, bolt->collision_radius,
                                  processed)) {
          continue;
        }
        Bolt_HitParts(bolt, points, &bolt->bounds_min, &bolt->bounds_max,
                      bolt->collision_radius,
                      Unk_005e9370((Unk5e9370Obj *)bolt));
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005ecdc0
void Bolt_Shoot(GameObject_s *object, i32 type_id, i32 fire_flags) {
  i32 bolts[5];
  i32 bolt_count = 0;
  i32 used_locator = 0;
  u32 used_locators = 0;
  BoltTypeKw_s *type = BoltType_FindByID(type_id, ((BTWorld_s *)WORLD));
  i32 sound_count = 0;
  unsigned __int64 flags = type->flags;
  f32 speed = type->speed;
  f32 duration = type->duration;
  NUVEC aimed_position;
  NUVEC adjusted_position;
  NUVEC delta;
  NUVEC target_velocity;
  NUVEC origin;
  NUVEC direction;
  NUVEC *target_position;
  NUVEC *intercept_position;
  NUVEC *velocity;
  f32 target_distance;
  i16 sounds[8];
  NUVEC sound_positions[8];
  i32 index;
  u16 heading;

  if (object->flags1fc & 0x80) {
    flags |= 0x20;
    if ((u8)object->b24c == 0)
      flags |= 1;
    else if ((u8)object->b24c == 1)
      flags |= 2;
  }
  if (object->flags1410 & 0x80)
    flags |= 0x40;
  aimed_position = object->attack_target_position;
  BoltSys->shoot_origin(object, &origin);
  heading = BoltSys->shoot_direction(object, &direction, type);
  if ((i8)(u8)object->character_context != -1 &&
      (u16)object->context_animation != 0xffff) {
    u32 anim_flags =
        ((BoltCtxEntry_s *)APIActionInfo)[(i16)(u16)object->context_animation]
            .flags;
    if (anim_flags & 0x4000)
      heading += 0x4000;
    else if (anim_flags & 0x2000)
      heading += 0xc000;
    else if (anim_flags & 0x8000)
      heading += 0x8000;
  }
  if (object->flags130c & 0x800) {
    if ((object->flags140c & 0x80000) == 0 && object->fire_target13b8 == NULL &&
        (u8)object->b24c != 0xff &&
        (object->attack_target_velocity.x != 0.0f ||
         object->attack_target_velocity.y != 0.0f ||
         object->attack_target_velocity.z != 0.0f)) {
      target_distance = duration * speed;
      NuVecSub(&adjusted_position, &aimed_position, &origin);
      NuVecNorm(&adjusted_position, &adjusted_position);
      NuVecScale(&adjusted_position, &adjusted_position, target_distance);
      NuVecAdd(&aimed_position, &origin, &adjusted_position);
    } else {
      target_distance = NuVecDist(&origin, &aimed_position, NULL);
    }
  } else {
    target_distance = 0.0f;
  }
  target_position = NULL;
  intercept_position = NULL;
  velocity = NULL;
  if (object->flags140c & 0x80000) {
    target_position = intercept_position = &object->aim_target;
    if ((object->flags140c & 0x100000) == 0 && (object->flags140c & 0x200000)) {
      NuVecSub(&target_velocity, &object->aim_target,
               &object->previous_script_target_position);
      NuVecScale(&target_velocity, &target_velocity, 1.0f / FRAMETIME);
      velocity = &target_velocity;
    }
  } else if (object->fire_target13b8 != NULL) {
    GameObject_s *target = object->fire_target13b8;
    intercept_position = &target->collision_position;
    velocity = &target->velocity;
    if ((object->p54->model_flags & 0x2000) == 0 && (object->flags1f8 & 1)) {
      adjusted_position = target->collision_position;
      adjusted_position.y += Bolt_ObjTargetPosYAdjust((BTObject_s *)target);
      target_position = &adjusted_position;
    } else {
      target_position = &target->collision_position;
    }
  } else if (object->flags130c & 0x800) {
    target_position = intercept_position = &aimed_position;
  }
  for (index = 0; index < 5; ++index) {
    NUVEC *shot_position;
    NUMTX matrix;
    BOLT *bolt;
    i32 locator;
    if ((fire_flags == 1 && index == 1) || (fire_flags == 2 && index == 0) ||
        index == -1)
      continue;
    if (BoltSys->alternate_fire != NULL &&
        BoltSys->alternate_fire(object, index) == 0)
      continue;
    locator = -1;
    if (index == 4) {
      if (used_locator != 0)
        break;
      shot_position = &origin;
    } else {
      if (object->b254 == 0)
        continue;
      if (g_unk00962144 != 0 &&
          (object->p54->p24->flags148 & 0x80000000) != 0x80000000 &&
          (object->p54->model_flags & 0x2000) == 0 &&
          (object->p54->p24->flags13c & 0x800) == 0) {
        if (index != 0 && (fire_flags != 2 || used_locator != 0))
          continue;
        shot_position = &object->hand_position;
        used_locator = 1;
      } else {
        locator = object->p54->p24->weapon_shoot_joints[index];
        if (locator == -1 || object->p50->locator_present[locator] == NULL)
          locator = object->p54->p24->weapon_joints[index];
        if (locator == -1 || object->p50->locator_present[locator] == NULL)
          continue;
        if (used_locators & (1 << locator))
          continue;
        shot_position = (NUVEC *)&object->locator_matrices[locator].m30;
        used_locators |= 1 << locator;
        used_locator = 1;
      }
      if (shot_position == NULL)
        continue;
    }
    if ((flags & 0x600000) != 0) {
      u16 pitch;
      if ((flags & 0x40000000) != 0 && (object->flags1fc & 0x80) == 0 &&
          object->fire_target13b8 != NULL) {
        f32 distance = NuVecXZDist(&object->fire_target13b8->collision_position,
                                   &object->collision_position, NULL);
        f32 degrees;
        if (distance > 2.0f)
          distance = 2.0f;
        degrees = (flags & 0x200000) != 0 ? -10.0f : -20.0f;
        degrees = degrees * distance * 0.5;
        pitch = (u16)(i32)(((f64)degrees * 65536.0) / 360.0);
      } else {
        pitch = (flags & 0x200000) != 0 ? 0xf8e4 : 0xf1c8;
      }
      if (target_position != NULL)
        heading = (u16)NuAtan2D(target_position->x - shot_position->x,
                                target_position->z - shot_position->z);
      BoltsMtxSetRotationXY(&matrix, pitch, (u16)heading);
    } else if (target_position != NULL) {
      if (velocity != NULL && (object->flags140c & 0x200000))
        CalculateInterceptVector(shot_position, intercept_position, velocity,
                                 speed, &delta, NULL);
      else
        NuVecSub(&delta, target_position, shot_position);
      FindAnglesXY(&delta, NULL, NULL);
      BoltsMtxSetRotationXY(&matrix, temp_xrot, temp_yrot);
    } else if (flags & 0x800000000ULL) {
      locator = object->p54->p24->weapon_shoot_joints[index];
      if (locator != -1 && object->p50->locator_present[locator] != NULL) {
        matrix = object->locator_matrices[locator];
        NuMtxPreRotateY(&matrix, 0x8000);
      } else {
        NuMtxSetRotationYInline((f32 *)&matrix, heading);
      }
    } else if (object->b15c2 == 4) {
      FindAnglesXY(&direction, NULL, NULL);
      BoltsMtxSetRotationXY(&matrix, temp_xrot, temp_yrot);
    } else {
      NuMtxSetRotationYInline((f32 *)&matrix, heading);
    }
    g_unk00ac9ccc = 1;
    bolt = Bolt_Add((struct BoltObj_s *)object, shot_position, &matrix, type_id,
                    0);
    if (bolt != NULL)
      bolts[bolt_count++] = bolt->index;
    if (g_unk00ac7594 != -1 && sound_count < 8) {
      sounds[sound_count] = (i16)g_unk00ac7594;
      sound_positions[sound_count++] = g_unk00ac75b0;
    }
    if ((type->flags & 0x2000000000ULL) != 0 && locator != -1)
      object->hit_cooldown[index] = BoltShootParameter;
  }
  object->shot_flags |= 1;
  if (sound_count > 0) {
    i32 sound = sound_count > 1 ? qrand() / (0xffff / sound_count + 1) : 0;
    GameAudio_PlaySfxById(sounds[sound], &sound_positions[sound], 0, 0);
  }
  if ((object->flags130c & 0x800) != 0 && bolt_count > 1) {
    for (index = 0; index < bolt_count; ++index) {
      BOLT *bolt = &Bolt[bolts[index]];
      f32 distance = bolt->speed * bolt->lifetime;
      f32 factor = NuFdiv(target_distance, distance);
      f32 lifetime = factor * type->duration;
      if (bolt->lifetime > lifetime)
        bolt->lifetime = lifetime;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005ed980
void Unk_005ed980(void) {}

// GLOBAL: LEGOBATMAN 0x00962070
GizForceBoltSys BoltSys_Default = {
    &GlobalBoltType_Default,
    0,
    1,
    0,
    (void (*)(struct bolt_s *, NUVEC *, i32, NUVEC *, i32))FUN_005e95a0,
    (void (*)(GameObject_s *, NUVEC *))Bolt_GetShootOrigin_Default,
    (i32 (*)(GameObject_s *, NUVEC *,
             struct BoltTypeKw_s *))Bolt_GetShootDirection_Default};
// GLOBAL: LEGOBATMAN 0x00962094
GizForceBoltSys *BoltSys = &BoltSys_Default;
// GLOBAL: LEGOBATMAN 0x00962144
i32 g_unk00962144 = 1;
