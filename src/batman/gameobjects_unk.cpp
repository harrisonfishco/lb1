// batman/gameobjects_unk.cpp: placed by tools/new.py; file name unproven.

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include <stddef.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004a3530
static f32 NuVecMagInline(f32 *v);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004a33f0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004a34b0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004a34d0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x004a3500
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);

struct __declspec(align(16)) NUVEC4 {
  f32 x, y, z, w;

  NUVEC4() {}
  NUVEC4(const nuvec_s &v);
  f32 Length() const;
  nuvec_s operator-(const NUVEC4 &o) const;
};

// FUNCTION: LEGOBATMAN 0x004a3570
NUVEC4::NUVEC4(const nuvec_s &v) {
  f32 vy = v.y;
  f32 vz = v.z;
  x = v.x;
  y = vy;
  z = vz;
  w = 1.0f;
}

// FUNCTION: LEGOBATMAN 0x004a35b0
f32 NUVEC4::Length() const { return NuFsqrt(x * x + y * y + z * z); }

// FUNCTION: LEGOBATMAN 0x004a35f0
nuvec_s NUVEC4::operator-(const NUVEC4 &o) const {
  NUVEC4 a;
  nuvec_s out;
  out.x = x - o.x;
  out.y = y - o.y;
  out.z = z - o.z;
  a.x = out.x;
  return out;
}

#if 0
#include "../gameapi/gameobject_unk.h"

struct GAMECHARACTERDATA_s {
    MAKELAYERLISTFN make_layer_list; // 0x00
    GAMECHARACTERLAYER_s *layers;    // 0x04
    union {
        u32 field_0x08;
        i8 *layer_lookup;
    };
    f32 field_0x0c;
    f32 field_0x10;
    union {
        f32 field_0x14;
        f32 tiptoe_speed;
    };
    union {
        f32 field_0x18;
        f32 walk_speed;
    };
    union {
        f32 movement_speed;
        f32 run_speed; // 0x1c, ordinary directional top speed
    };
    union {
        f32 field_0x20;
        f32 backwards_speed_multiplier;
    };
    union {
        f32 field_0x24;
        f32 gravity;
    };
    f32 field_0x28;
    union {
        f32 field_0x2c;
        f32 jump_speed;
    };
    union {
        f32 field_0x30;
        f32 jump_duration;
    };
    union {
        f32 field_0x34;
        f32 jump_height;
    };
    union {
        f32 field_0x38;
        f32 second_jump_speed;
    };
    union {
        f32 field_0x3c;
        f32 second_jump_duration;
    };
    union {
        f32 field_0x40;
        f32 second_jump_height;
    };
    union {
        f32 field_0x44;
        f32 velocity_seek_rate;
    };
    f32 field_0x48;
    f32 field_0x4c;
    f32 field_0x50;
    f32 field_0x54;
    f32 field_0x58;
    f32 field_0x5c;
    f32 field_0x60;
    f32 viewdistance;  // 0x64
    f32 heardistance;  // 0x68
    f32 maxviewheight; // 0x6c
    f32 minviewheight; // 0x70
    union {
        f32 field_0x74;
        f32 turn_rate;
    };
    f32 field_0x78;
    f32 field_0x7c;
    f32 field_0x80;
    f32 field_0x84;
    f32 field_0x88;
    f32 field_0x8c;
    u32 flags_090;
    union {
        u32 field_0x94;
        u8 flags_094[4];
    };
    union {
        u32 field_0x98;
        u8 flags_098[4];
    };
    u32 layer_mask_special; // 0x9c
    u32 layer_mask;         // 0xa0, high-detail hierarchy render-part visibility mask
    u32 layer_mask_medium;  // 0xa4
    u32 layer_mask_low;     // 0xa8
    u32 layer_mask_dead;    // 0xac
    u32 ride_layers_off;    // 0xb0
    f32 field_0xb4;
    f32 field_0xb8;
    union {
        f32 field_0xbc;
        f32 ai_update_distance_0;
    };
    union {
        f32 field_0xc0;
        f32 ai_update_distance_1;
    };
    union {
        u32 field_0xc4;
        f32 ai_update_distance_2;
    };
    union {
        u32 field_0xc8;
        f32 ai_update_distance_3;
    };
    union {
        u32 field_0xcc;
        struct {
            u8 ai_update_interval_0;
            u8 ai_update_interval_1;
            u8 ai_update_interval_2;
            u8 ai_update_interval_3;
        };
    };
    union {
        struct {
            u32 field_0xd0;
            u32 field_0xd4;
            u32 field_0xd8;
        };
        i16 sfx_misc[6];
    };
    union {
        u32 field_0xdc;
        struct {
            i16 sfx_die;
            i16 sfx_hurt;
        };
    };
    union {
        u32 field_0xe0;
        struct {
            i16 sfx_grunt;
            i16 sfx_engine;
        };
    };
    union {
        u32 field_0xe4;
        struct {
            i16 sfx_shoot;
            i16 sfx_footstep;
        };
    };
    union {
        u32 field_0xe8;
        struct {
            i16 sfx_chatter;
            i16 sfx_sabre;
        };
    };
    union {
        u32 field_0xec;
        struct {
            i16 weapon_model;
            union {
                i16 field_0xee;
                u16 score;
            };
        };
    };
    union {
        u32 field_0xf0;
        struct {
            u16 shadow_locators;
            u16 thrust_locators;
        };
    };
    u8 hitpoints; // 0xf4
    u8 field_0xf5;
    u8 field_0xf6;
    u8 field_0xf7;
    union {
        u32 field_0xf8;
        i8 weapon_joints[4];
    };
    union {
        u32 field_0xfc;
        i8 weapon_shoot_joints[4];
    };
    union {
        struct {
            u32 field_0x100;
            u32 field_0x104;
        };
        i8 streak_joints[4][2];
    };
    union {
        u32 field_0x108;
        struct {
            i8 hand_locators[2];
            i8 grapple_locators[2];
        };
    };
    union {
        u32 field_0x10c;
        struct {
            i8 rocket_locator;
            i8 shield_locator;
            i8 head_locator;
            i8 collision_locator;
        };
    };
    union {
        u32 field_0x110;
        struct {
            i8 thingy_locator;
            i8 helmet_locator;
            i8 throw_locator;
            i8 ride_locator;
        };
    };
    union {
        u16 field_0x114;
        struct {
            i8 poo_locator;
            i8 hair_layer;
        };
    };
    union {
        u8 field275_0x116;
        u8 uses_weapon_action;
    };
    u8 field_0x117;
    union {
        u32 field_0x118;
        struct {
            i8 head_joint;
            i8 cloak_joint;
            i8 cloak_joint_2;
            i8 place_locator;
        };
    };
    union {
        u16 field_0x11c;
        struct {
            i8 cape_layer;
            i8 extra_character_locator;
        };
    };
    u8 field_0x11e;
    u8 layer_count; // 0x11f
};
typedef struct GAMECHARACTERDATA_s GAMECHARACTERDATA;

struct ANIMPACKET_s {
    union {
        f32 current_time;
        f32 field_0x00;
    };
    union {
        f32 previous_time;
        f32 field_0x04;
    };
    f32 blend_elapsed;  // 0x08
    f32 blend_duration; // 0x0c
    union {
        f32 blend_source_time;
        f32 time;
    };
    union {
        f32 blend_target_time;
        f32 time2;
    };
    u8 pad_0x18[0x20 - 0x18];
    union {
        f32 field_0x20;
        f32 time_secondary;
    }; // 0x20
    u8 pad_0x24[0x30 - 0x24];
    union {
        u8 flags;
        u8 field_0x30;
    };
    u8 blending;           // 0x31
    i16 blend_animation_a; // 0x32
    i16 blend_animation_b; // 0x34
    i16 animation_index;   // 0x36
    union {
        i16 previous_animation;
        i16 field_0x38;
    };
    union {
        i16 requested_animation;
        i16 field_0x3a;
    };
    u8 blend_source_reversed; // 0x3c
    u8 blend_target_reversed; // 0x3d
    u8 current_reversed;      // 0x3e
    u8 pad_0x3f[0x42 - 0x3f];
    union {
        i16 overlay_animation; // -1 when no overlay is active
        u16 frame;
    }; // 0x42
    f32 field_0x44; // 0x44
};

i32 CurrentAnim(ANIMPACKET_s *packet);

i16 id_BUGGY, id_GYROCOPTER, id_BANTHA, id_BOMARRMONK, id_DEWBACK;

i16 id_ATAT, id_SPEEDERBIKE;

i16 id_HEAVYREPEATINGCANNON, id_BIGGUN, id_TROOPERCANNON, id_STAP2, id_CLONEWALKER;

#endif

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_gameobjects_unk(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_gameobjects_unk(f32 *v, f32 a, i32 i) {
  v[48] = NuVecMagInline(v);
}

// Keeps the vector add/sub copies above alive.
void Unk_InlineUser_AddSub_004a3500(f32 *v) { NuVecSubInline(v, v + 4, v + 8); }

struct Vec3_004a3fc0 {
  f32 x, y, z;
};

struct Inner_004a3fc0 {
  char pad0[0x21a];
  char slot;
};

struct Mid_004a3fc0 {
  char pad0[0x24];
  Inner_004a3fc0 *inner;
};

struct Tab_004a3fc0 {
  char pad0[0x14];
  i32 present[1];
};

struct Obj_004a3fc0 {
  char pad0[0x50];
  Tab_004a3fc0 *tab;
  Mid_004a3fc0 *mid;
  char pad1[4];
  f32 f5c;
  char pad2[4];
  f32 f64;
  char pad3[0x194 - 0x68];
  f32 f194;
  char pad4[0xbc8 - 0x198];
  struct {
    Vec3_004a3fc0 v;
    char pad[0x40 - 12];
  } slots[1];
};

extern struct GameObject_s *g_unk00ab3960[8];
extern "C" i32 FUN_00401c12(char *a, char *b, i32 c, i32 d, i32 e);
void SetPlayerControl(struct GameObject_s *object, i32 on);

unsigned __int64 PlayerItems_GetAllCarriedItemFlags(struct GameObject_s *obj);

// FUNCTION: LEGOBATMAN 0x004a3630
static void TakeOver_SetAction(char *rider, char *vehicle) {
  char *data = *(char **)(*(char **)(vehicle + 0x54) + 0x24);
  i32 action = *(i16 *)(data + 0x1d6);
  if (action == -1) {
    if (!(*(u32 *)(data + 0x148) & 0x2000000)) {
      goto none;
    }
    if (PlayerItems_GetAllCarriedItemFlags((struct GameObject_s *)rider) &
        0x40) {
      action =
          *(f32 *)(*(char **)(vehicle + 0x112c) + 0x28) > 0.0f ? 0x112 : 0x116;
    } else {
      action = 0x115;
    }
  }
  if ((*(void ***)(*(char **)(rider + 0x50) + 0xc))[action] != 0) {
    *(i16 *)(rider + 0x9d0) = (i16)action;
    return;
  }
none:
  *(i16 *)(rider + 0x9d0) = 0x6c;
}

#define UNK4A3E80_OK(o, a)                                                     \
  ((o) && (*(u32 *)((o) + 0x1fc) & 1) && (*(u32 *)((o) + 0x1fc) & 0x1000) &&   \
   (o) != (a) && *(u8 *)((o) + 0x257) == 0 &&                                  \
   ((*(u32 *)((o) + 0x1fc) & 0x80) == 0) && !(*(u8 *)((o) + 0x9ed) & 2))

// STUB: LEGOBATMAN 0x004a3e80
i32 FUN_004a3e80(char *a, char *b, i32 c) {
  i32 av, bv;
  if (!UNK4A3E80_OK(b, a)) {
    struct GameObject_s **pp = g_unk00ab3960;
    for (;;) {
      b = (char *)*pp;
      if (UNK4A3E80_OK(b, a)) {
        break;
      }
      pp++;
      if ((i32)pp >= (i32)(g_unk00ab3960 + 8)) {
        return 0;
      }
    }
  }
  av = (*(u32 *)(a + 0x1fc) >> 7) & 1;
  bv = (*(u32 *)(b + 0x1fc) >> 7) & 1;
  i32 r = FUN_00401c12(a, b, 0, 0, c);
  if (r == 2) {
    u8 fl = *(u8 *)(a + 0x9ed);
    *(f32 *)(a + 0x9e8) = g_unk00851400;
    *(char **)(a + 0x9f0) = b;
    fl &= 0xf7;
    fl |= 4;
    *(u8 *)(a + 0x9ed) = fl;
    return 0;
  }
  if (r != 0) {
    SetPlayerControl((struct GameObject_s *)b, av);
    SetPlayerControl((struct GameObject_s *)a, bv);
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004a3fc0
void Obj_GetSlotPos_004a3fc0(Obj_004a3fc0 *o, Vec3_004a3fc0 *out) {
  i32 s = o->mid->inner->slot;
  if (s != -1 && o->tab->present[s] != 0) {
    *out = o->slots[s].v;
  } else {
    out->x = o->f5c;
    out->y = o->f194;
    out->z = o->f64;
  }
}

struct Obj_004a4040 {
  char pad0[0x58];
  i16 s58;
  i16 s5a;
  Vec3_004a3fc0 v5c;
  char pad1[0xb8 - 0x68];
  char mtx[0x244 - 0xb8];
  i16 s244;
  i16 s246;
  i16 s248;
  char pad2[0x1158 - 0x24a];
  Obj_004a3fc0 *p1158;
};
struct Obj_004a4040Src {
  char pad0[0x58];
  i16 s58;
};
extern "C" void NuMtxSetTranslation(void *m, void *v);
extern "C" void NuMtxPreRotateY(void *m, i32 a);
void GameObjectOrigin(void *);

// FUNCTION: LEGOBATMAN 0x004a4040
static void FUN_004a4040(Vec3_004a3fc0 *v, Obj_004a4040 *o) {
  if (o->p1158 != 0) {
    if (v != 0) {
      o->v5c = *v;
    } else {
      Obj_GetSlotPos_004a3fc0(o->p1158, &o->v5c);
    }
    o->s244 = 0;
    o->s248 = 0;
    o->s246 = ((Obj_004a4040Src *)o->p1158)->s58;
    o->s58 = ((Obj_004a4040Src *)o->p1158)->s58;
    o->s5a = ((Obj_004a4040Src *)o->p1158)->s58;
    NuMtxSetTranslation(o->mtx, &o->v5c);
    NuMtxPreRotateY(o->mtx, (u16)o->s246);
  }
  GameObjectOrigin(o);
}

// Keeps FUN_004a4040 alive and static until its callers (0x4a40f0, 0x4a4b70)
// are in this file.
void Unk_InlineUser_004a4040(Obj_004a4040 *o, Obj_004a4040 *p) {
  FUN_004a4040(0, o);
  FUN_004a4040(0, p);
}

extern struct GameObject_s *g_unk00ab3960[8];

struct Script004a40f0 {
  u8 pad0[0xb4];
  u8 creature_set; // 0xb4
  u8 padb5[0xcc - 0xb5];
};
struct Obj004a40f0;
struct CharData004a40f0 {
  u8 pad0[0x24];
  struct {
    u8 pad0[0xbc];
    f32 fbc;
  } *game; // 0x24
};
struct Obj004a40f0 {
  u8 pad0[0x54];
  CharData004a40f0 *data; // 0x54
  u8 pad58[0x5c - 0x58];
  nuvec_s pos;      // 0x5c
  nuvec_s velocity; // 0x68
  u8 pad74[0x1f8 - 0x74];
  u32 flags1f8;           // 0x1f8
  u32 flags1fc_low : 8;   // 0x1fc
  u32 script_enabled : 1; // 0x1fd bit 0
  u32 flags1fc_high : 23;
  u8 pad200[0x24c - 0x200];
  i8 f24c; // 0x24c
  u8 pad24d[0x290 - 0x24d];
  Script004a40f0 ai; // 0x290
  u8 pad35c[0x3f6 - 0x35c];
  u16 f3f6; // 0x3f6
  u8 pad3f8[0x9db - 0x3f8];
  i8 context; // 0x9db
  u8 pad9dc[0x1158 - 0x9dc];
  Obj004a40f0 *takeover; // 0x1158
  u8 pad115c[0x1310 - 0x115c];
  u32 flags1310; // 0x1310
  u8 pad1314[0x1414 - 0x1314];
  u8 f1414; // 0x1414
  u8 pad1415[0x1418 - 0x1415];
  u32 flags1418; // 0x1418
  u8 pad141c[0x15ae - 0x141c];
  i8 f15ae; // 0x15ae
  u8 pad15af;
  u16 id; // 0x15b0
  u8 pad15b2[0x15c7 - 0x15b2];
  u8 f15c7; // 0x15c7
  u8 pad15c8[0x1608 - 0x15c8];
  nuvec_s saved_pos; // 0x1608
};
struct Area004a40f0 {
  u8 pad0[0x7c];
  u8 flags; // 0x7c
};
struct AISYS_s;
struct World004a40f0 {
  u8 pad0[0x130];
  Area004a40f0 *area; // 0x130
  u8 pad134[0x2bf8 - 0x134];
  AISYS_s *ai_sys; // 0x2bf8
};
struct Locator004a40f0 {
  u8 pad0[0x10];
  nuvec_s pos; // 0x10
};
struct AILOCATOR_s;
struct WORLDINFO_s;
struct Unk006be0e0Proc;
struct Ai446990Sys;
i32 TagCode(GameObject_s *rider, GameObject_s *object, i32 a, i32 b, i32 c);
void FUN_0041e4f0(char *obj);
void FUN_004b62e0(GameObject_s *obj);
void FUN_00638420(char *obj, char *target);
i32 AIScriptSetBaseScriptStateByName(Unk006be0e0Proc *processor, char *name);
void FUN_006b9ae0(Ai446990Sys *system, void *a, void *b, void *processor,
                  f32 frametime);
AILOCATOR_s *AIPathFindLocator(AISYS_s *sys, char *name);
extern "C" int NuSPrintf(char *buf, char *fmt, ...);
void GameCam_Blend(void *camera, f32 duration, f32 curve, i32 mode);
extern WORLDINFO_s *g_unk00960894;
extern void *g_unk0095f624;
extern i32 g_unk009c9f68;
extern u16 g_unk009364dc;
extern f32 g_unk0096549c;
extern f32 g_unk008510a4;
extern f32 g_unk00851124;
extern f32 g_unk00a95fe0;
extern const nuvec_s g_unk0093f990;

// STUB: LEGOBATMAN 0x004a40f0
void ReleaseTakeOver(GameObject_s *obj, i32 a) {
  Obj004a40f0 *self = (Obj004a40f0 *)obj;
  i32 special = 0;
  if (g_unk009c9f68 != 0) {
    return;
  }
  Obj004a40f0 *other = self->takeover;
  if (other == NULL) {
    return;
  }
  Obj004a40f0 *rider;
  Obj004a40f0 *object;
  if (self->context == 0x6a) {
    object = other;
    self->flags1f8 = (self->flags1f8 & ~4) | self->f15ae;
    object->flags1f8 = (object->flags1f8 & 0xfffefffb) | object->f15ae;
    rider = self;
    special = 1;
    object->f15c7 = 1;
  } else if ((self->flags1418 & 0x800) != 0) {
    other->flags1f8 = (other->flags1f8 & ~4) | other->f15ae;
    rider = other;
    self->flags1f8 = (self->flags1f8 & 0xfffefffb) | self->f15ae;
    object = self;
    self->f15c7 = 1;
    special = 1;
  } else if (self->context == 0x3b) {
    rider = self;
    object = other;
  } else {
    object = self;
    rider = other;
  }
  Script004a40f0 rider_script = rider->ai;
  Script004a40f0 object_script = object->ai;
  i32 rider_flag = rider->script_enabled;
  i32 object_flag = object->script_enabled;
  if ((rider->f1414 & 0x10) != 0 ||
      TagCode((GameObject_s *)rider, (GameObject_s *)object, 1, 0, 0) != 0) {
    u8 object_set = object_script.creature_set;
    rider->ai = object_script;
    object->ai = rider_script;
    rider->ai.creature_set = rider_script.creature_set;
    object->ai.creature_set = object_set;
    FUN_0041e4f0((char *)object);
    rider->script_enabled = object_flag;
    object->script_enabled = rider_flag;
    rider->takeover = NULL;
    rider->context = -1;
    if (special == 0) {
      FUN_004a4040(0, (Obj_004a4040 *)rider);
      if (object->id == g_unk009364dc) {
        f32 saved = g_unk0096549c;
        g_unk0096549c = g_unk008510a4;
        FUN_00638420((char *)rider, (char *)object);
        g_unk0096549c = saved;
      } else {
        FUN_00638420((char *)rider, (char *)object);
      }
    } else {
      FUN_004b62e0((GameObject_s *)rider);
      FUN_004b62e0((GameObject_s *)object);
    }
    if (object->data->game->fbc > 0.0f) {
      object->velocity.y -= rider->velocity.y * 0.5;
    }
    object->takeover = NULL;
    rider->flags1310 &= ~2;
    object->flags1310 &= ~2;
    rider->f3f6 &= ~1;
    object->saved_pos = object->pos;
    if (rider->f24c != -1 || object->f24c != -1) {
      GameCam_Blend(g_unk0095f624, g_unk00851124, 0.0f, 1);
    }
    if (AIScriptSetBaseScriptStateByName((Unk006be0e0Proc *)&rider->ai,
                                         "ReleasedTakeOver") != 0) {
      FUN_006b9ae0((Ai446990Sys *)((World004a40f0 *)g_unk00960894)->ai_sys,
                   rider, &rider->ai, &rider->ai, g_unk00a95fe0);
    }
    if (AIScriptSetBaseScriptStateByName((Unk006be0e0Proc *)&object->ai,
                                         "ReleasedTakeOver") != 0) {
      FUN_006b9ae0((Ai446990Sys *)((World004a40f0 *)g_unk00960894)->ai_sys,
                   object, &object->ai, &object->ai, g_unk00a95fe0);
    }
  }
  World004a40f0 *world = (World004a40f0 *)g_unk00960894;
  if (world != NULL && world->area != NULL &&
      (world->area->flags & 0x40) != 0 && world->ai_sys != NULL) {
    Locator004a40f0 *best = NULL;
    f32 best_dist = 0.0f;
    for (i32 i = 0; i < 3; i++) {
      char name[16];
      NuSPrintf(name, "ejectLocator%i", i);
      Locator004a40f0 *loc = (Locator004a40f0 *)AIPathFindLocator(
          ((World004a40f0 *)g_unk00960894)->ai_sys, name);
      if (loc != NULL) {
        nuvec_s delta = NUVEC4(loc->pos) - NUVEC4(rider->pos);
        f32 dist = ((NUVEC4 *)&delta)->Length();
        if (best == NULL || best_dist > dist) {
          best_dist = dist;
          best = loc;
        }
      }
    }
    if (best != NULL) {
      if (g_unk00ab3960[0] != NULL) {
        ((Obj004a40f0 *)g_unk00ab3960[0])->velocity = g_unk0093f990;
        ((Obj004a40f0 *)g_unk00ab3960[0])->pos = best->pos;
      }
      if (g_unk00ab3960[1] != NULL) {
        ((Obj004a40f0 *)g_unk00ab3960[1])->velocity = g_unk0093f990;
        ((Obj004a40f0 *)g_unk00ab3960[1])->pos = best->pos;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004a4720
void ReleaseAllTakeOvers(void) {
  i32 index;
  for (index = 0; index < 8; ++index) {
    if (g_unk00ab3960[index] != NULL) {
      ReleaseTakeOver(g_unk00ab3960[index], 0);
    }
  }
}

void TakeOverGameObject2(struct GameObject_s *rider,
                         struct GameObject_s *vehicle, i32 blend_camera);
void TakeOver2GetIn(struct GameObject_s *rider, struct GameObject_s *vehicle);

extern "C" void FUN_00637c00(char *obj);
i32 FUN_0040132f(char *a, char *b, i32 c, i32 d);
extern f32 g_unk0096548c;

extern f32 g_unk00965494;
extern f32 g_unk008510a4;
extern f32 g_unk008514cc;
extern void *g_unk0095f624;
void FUN_0040222f(char *obj, i32 a);
void ReleaseBuildIt(struct GameObject_s *player, i32 blend);
void FUN_00659fb0(char *obj);
void Player_ResetContexts(struct GameObject_s *object);
void SetWeaponIn(struct GameObject_s *object);
void GameCam_Blend(void *camera, f32 duration, f32 curve, i32 mode);
void NewBuzzFrames(void *pad, i32 frames, i32);
void GameCam_Judder(void *camera, f32 amount, i32 axis, void *source);

// FUNCTION: LEGOBATMAN 0x004a4750
i32 TakeOverStart_004a4750(char *obj, char *other, i32 blend) {
  FUN_0040222f(obj, 0);
  ReleaseBuildIt((GameObject_s *)obj, 0);
  FUN_00659fb0(obj);
  Player_ResetContexts((GameObject_s *)obj);
  if ((*(u32 *)(obj + 0x140c) & 0x100) == 0) {
    SetWeaponIn((GameObject_s *)obj);
  }
  *(char **)(obj + 0x1158) = other;
  *(char **)(other + 0x1158) = obj;
  *(i32 *)(obj + 0x13bc) = 0;
  *(i32 *)(other + 0x13bc) = 0;
  GameObject_s *vehicle = *(GameObject_s **)(obj + 0x1158);
  *(char **)(obj + 0x115c) = other;
  *(char *)(obj + 0x9db) = 0x3b;
  TakeOver_SetAction(obj, (char *)vehicle);
  *(f32 *)(obj + 0x125c) = g_unk00965494;
  *(Vec3_004a3fc0 *)(obj + 0x94c) = *(Vec3_004a3fc0 *)(obj + 0x5c);
  if (blend != 0) {
    GameCam_Blend(g_unk0095f624, g_unk008510a4, 0.0f, 1);
  }
  NewBuzzFrames(**(void ***)(other + 0x112c), 2, 0);
  GameCam_Judder(g_unk0095f624, g_unk008514cc, 0, 0);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004a48a0
void FUN_004a48a0(char *a, char *b, i32 c) {
  if (a && (a[0x1fc] & 1)) {
    if (b && (b[0x1fc] & 1) && *(i32 *)(a + 0x1158) == 0 &&
        *(i32 *)(b + 0x1158) == 0) {
      i32 r;
      if (a[0x1414] & 0x10) {
        r = FUN_0040132f(a, b, c, 1);
      } else {
        FUN_00637c00(b);
        r = FUN_00401c12(a, b, 1, c, 1);
      }
      if (r == 2) {
        a[0x9ed] |= 4;
        *(f32 *)(a + 0x9e8) = g_unk0096548c;
        a[0x9ed] |= 8;
        *(char **)(a + 0x9f0) = b;
      }
    }
  }
}

extern char *g_unk00ab364c;
extern i32 HIGHGAMEOBJECT;
extern f32 g_unk008510a4;
extern "C" f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);
struct ANIMPACKET_s;
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
void PlayJumpSfx(struct GameObject_s *object_, i32 type);

// FUNCTION: LEGOBATMAN 0x004a4970
void FUN_004a4970(char *a, char *b) {
  i32 i;
  char *o = g_unk00ab364c;
  for (i = 0; i < HIGHGAMEOBJECT; i++) {
    if ((*(u32 *)(o + 0x1fc) & 1) && (*(u32 *)(o + 0x1fc) & 0x1000) &&
        o[0x9db] == 0x3c && *(char **)(o + 0x9a8) == b) {
      return;
    }
    o += 0x1648;
  }
  if (a && (a[0x1fc] & 1) && b && (b[0x1fc] & 1) && *(i32 *)(a + 0x1158) == 0 &&
      *(i32 *)(b + 0x1158) == 0) {
    a[0x9db] = 0x3c;
    if (*(i32 *)(*(char **)(*(char **)(a + 0x50) + 0xc) +
                 *(i16 *)(a + 0x1640) * 4) != 0) {
      ResetAnimPacket((ANIMPACKET_s *)(a + 8), -1);
      *(i16 *)(a + 0x9d0) = *(u16 *)(a + 0x1640);
      *(f32 *)(a + 0x998) = AnimDuration(*(i16 *)(a + 0x15b0),
                                         *(i16 *)(a + 0x1640), 0.0f, 0.0f, 1);
    } else {
      *(f32 *)(a + 0x998) = g_unk008510a4;
      *(i16 *)(a + 0x9d0) = 5;
    }
    *(f32 *)(a + 0x98c) = 0.0f;
    *(Vec3_004a3fc0 *)(a + 0x94c) = *(Vec3_004a3fc0 *)(a + 0x5c);
    *(u16 *)(a + 0x9ca) = *(u16 *)(a + 0x246);
    *(char **)(a + 0x9a8) = b;
    *(i32 *)(a + 0x13bc) = 0;
    *(i32 *)(b + 0x13bc) = 0;
    PlayJumpSfx((struct GameObject_s *)a, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x004a4b30
void TakeOverGameObject(struct GameObject_s *rider,
                        struct GameObject_s *vehicle, i32 blend_camera,
                        i32 immediate) {
  if (immediate != 0) {
    TakeOverGameObject2(rider, vehicle, blend_camera);
  } else {
    TakeOver2GetIn(rider, vehicle);
  }
}

struct Tag4a54c0Data {
  u32 f0;
  u32 f4; // 0x04
  u8 pad8[0x24 - 8];
  struct {
    u8 pad0[0x148];
    u32 f148;
  } *p24; // 0x24
};
struct Tag4a54c0Obj {
  u8 pad0[0x54];
  Tag4a54c0Data *data; // 0x54
  u8 pad58[0x80 - 0x58];
  nuvec_s pos; // 0x80
  u8 pad8c[0x1fc - 0x8c];
  u32 flags1fc; // 0x1fc
  u8 pad200[0x257 - 0x200];
  u8 dead; // 0x257
  u8 pad258[0x278 - 0x258];
  u64 areas; // 0x278
  u8 pad280[0x1158 - 0x280];
  void *f1158; // 0x1158
  u8 pad115c[0x1310 - 0x115c];
  u8 f1310; // 0x1310
  u8 pad1311[0x13bc - 0x1311];
  i32 f13bc; // 0x13bc
  u8 pad13c0[0x1418 - 0x13c0];
  u32 f1418; // 0x1418
  u8 pad141c[0x1648 - 0x141c];
};
struct Tag4a54c0Target {
  u8 pad0[0x34];
  nuvec_s pos; // 0x34
  u8 pad40[0x71 - 0x40];
  u8 f71; // 0x71
};
struct Tag4a54c0World {
  u8 pad0[0x12c];
  u8 *current_level; // 0x12c
  u8 *area;          // 0x130
  u8 pad134[0x244 - 0x134];
};
struct Tag4a54c0Areas {
  u8 pad0[0x244];
  u8 *areas; // 0x244
};

struct HINT_s;
struct GIZMOSYS_s;
struct GIZMO;
struct Unk005d5330View;
struct AISYS_s;
struct AIAREA_s;
struct WORLDINFO_s;
GIZMO *GizmoFindByName(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name);
void *Hint_FindHint(i32 id);
unsigned int Unk_GetByte16_005d4830(const unsigned char *p);
void Unk_005d5330(Unk005d5330View *h);
float NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
AIAREA_s *AISysFindArea(AISYS_s *sys, char *name);
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
extern WORLDINFO_s *g_unk00960894;
extern Tag4a54c0Obj *Player[8];
extern Tag4a54c0Obj *g_unk00ab3980;
extern Tag4a54c0Obj *g_unk00ab3984;
extern i32 g_unk00ab3648;
extern i32 g_unk00960e38, g_unk00960e3c, g_unk00960dcc, g_unk00960dc8,
    g_unk00960dd0, g_unk00960dd4, g_unk00960dd8;
extern i32 g_unk009c9f54;
extern i32 g_unk00aca574;
extern i32 g_unk00ab0938;
extern i32 g_unk009ca7c0;
extern i32 buildit_gizmotype_id;

// STUB: LEGOBATMAN 0x004a54c0
i32 Tag_UpdateHint(HINT_s *hint) {
  if (*(i16 *)hint == -1) {
    return 0;
  }
  if ((((Tag4a54c0World *)g_unk00960894)->area != NULL &&
       (((Tag4a54c0World *)g_unk00960894)->area[0x7c] & 0x40) != 0) ||
      (((Tag4a54c0World *)g_unk00960894)->current_level != NULL &&
       (*(u32 *)(((Tag4a54c0World *)g_unk00960894)->current_level + 0x64) &
        0x400) != 0)) {
    return 0;
  }
  WORLDINFO_s *info = WorldInfo_CurrentlyActive();
  i32 id = *(i16 *)hint;
  if (id == g_unk00960e38) {
    if (g_unk009c9f54 != 0) {
      Unk_005d5330((Unk005d5330View *)hint);
      return 0;
    }
    if (g_unk00aca574 != 0 && g_unk00ab0938 != 0) {
      return 0;
    }
    if (((Tag4a54c0World *)g_unk00960894)->area != NULL &&
        (((Tag4a54c0World *)g_unk00960894)->area[0x7c] & 0x40) != 0) {
      return 0;
    }
    if (g_unk00ab3980 != NULL && (g_unk00ab3980->flags1fc & 0x80) != 0 &&
        g_unk00ab3980->f1158 != NULL) {
      return 0;
    }
    if (g_unk00ab3984 != NULL && (g_unk00ab3984->flags1fc & 0x80) != 0 &&
        g_unk00ab3984->f1158 != NULL) {
      return 0;
    }
    i32 active = 0;
    i32 count = 0;
    if ((i32)((Tag4a54c0World *)g_unk00960894)->current_level !=
        g_unk009ca7c0) {
      return 0;
    }
    f32 dist[2];
    Tag4a54c0Target *target = *(Tag4a54c0Target **)GizmoFindByName(
        *(GIZMOSYS_s **)((u8 *)info + 0x2b0c), buildit_gizmotype_id,
        "buildit5");
    for (i32 i = 0; i < 2; i++) {
      if (Player[i] != NULL) {
        ++count;
        dist[i] = NuVecDistSqr(&target->pos, &Player[i]->pos, NULL);
        if ((Player[i]->flags1fc & 0x1000) != 0 &&
            (Player[i]->flags1fc & 0x80) != 0) {
          ++active;
        }
      }
    }
    if (count == 2 && active == count) {
      return 0;
    }
    if (!((g_unk00ab3980 != NULL && g_unk00ab3980->f1158 == NULL) ||
          (g_unk00ab3984 != NULL && g_unk00ab3984->f1158 == NULL))) {
      return 0;
    }
    if (target != NULL && target->f71 != 0 &&
        (dist[0] < 2.25f || dist[1] < 2.25f)) {
      return 1;
    }
  } else if (id == g_unk00960e3c) {
    void *other = Hint_FindHint(g_unk00960e38);
    if (g_unk009c9f54 == 2) {
      Unk_005d5330((Unk005d5330View *)hint);
      return 0;
    }
    if (g_unk009c9f54 != 1) {
      return 0;
    }
    if (other != NULL &&
        Unk_GetByte16_005d4830((const unsigned char *)other) == 0) {
      return 0;
    }
    if (g_unk00aca574 != 0 && g_unk00ab0938 != 0) {
      return 0;
    }
    if (((Tag4a54c0World *)g_unk00960894)->area != NULL &&
        (((Tag4a54c0World *)g_unk00960894)->area[0x7c] & 0x40) != 0) {
      return 0;
    }
    if (!((g_unk00ab3980 != NULL && g_unk00ab3980->f1158 == NULL) ||
          (g_unk00ab3984 != NULL && g_unk00ab3984->f1158 == NULL))) {
      return 0;
    }
    AIAREA_s *area =
        AISysFindArea(*(AISYS_s **)((u8 *)g_unk00960894 + 0x2bf8), "BankOut");
    i32 index = ((u8 *)area -
                 (*(Tag4a54c0Areas **)((u8 *)g_unk00960894 + 0x2bf8))->areas) >>
                6;
    if (area != NULL) {
      if ((g_unk00ab3980 != NULL &&
           (g_unk00ab3980->areas & ((u64)1 << index)) != 0) ||
          (g_unk00ab3984 != NULL &&
           (g_unk00ab3984->areas & ((u64)1 << index)) != 0)) {
        return 1;
      }
    }
    return 0;
  } else if (id == g_unk00960dcc) {
    if ((Player[0] != NULL && (Player[0]->flags1fc & 0x80) != 0 &&
         Player[0]->f1158 != NULL && Player[0]->f13bc == 0 &&
         (Player[0]->f1418 & 0x800) == 0) ||
        (Player[1] != NULL && (Player[1]->flags1fc & 0x80) != 0 &&
         Player[1]->f1158 != NULL && Player[1]->f13bc == 0 &&
         (Player[1]->f1418 & 0x800) == 0)) {
      return 1;
    }
  } else if (id == g_unk00960dc8 || id == g_unk00960dd0 ||
             id == g_unk00960dd4) {
    Tag4a54c0Obj *obj = (Tag4a54c0Obj *)g_unk00ab364c;
    for (i32 i = 0; i < g_unk00ab3648; i++, obj++) {
      if ((obj->flags1fc & 1) == 0 || (obj->flags1fc & 0x1000) == 0 ||
          obj->dead != 0 || (obj->f1310 & 2) == 0) {
        continue;
      }
      if ((obj->data->p24->f148 & 0x8000000) != 0) {
        if (id == g_unk00960dd4) {
          return 1;
        }
      } else if ((obj->data->f4 & 0x40000000) != 0) {
        if (id == g_unk00960dd0) {
          return 1;
        }
      } else if (id == g_unk00960dc8) {
        return 1;
      }
    }
  } else if (id == g_unk00960dd8) {
    if ((Player[0] != NULL && (Player[0]->flags1fc & 0x80) != 0 &&
         (Player[0]->data->p24->f148 & 0x8000000) != 0) ||
        (Player[1] != NULL && (Player[1]->flags1fc & 0x80) != 0 &&
         (Player[1]->data->p24->f148 & 0x8000000) != 0)) {
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004a6260
void Unk_004a6260(void) {}
