// gameapi/unk_005fcc40.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gizmo_unk.h"
#include "timer_unk.h"
#include <stdlib.h>

// FUNCTION: LEGOBATMAN 0x005fcc40
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x005fcc60
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x005fcc90
static i16 NuASin(f32 sin);
// FUNCTION: LEGOBATMAN 0x005fcdf0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005fce90
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005fcea0
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x005fcec0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// FUNCTION: LEGOBATMAN 0x005fcdd0
u16 FUN_005fcdd0(f32 cosine) { return 0x4000 - NuASin(cosine); }

extern "C" struct numtx_s vumtx_identity;

// FUNCTION: LEGOBATMAN 0x005fcee0
static void NuMtxSetRotationZInline(f32 *m, i32 a) {
  f32 cosx = NuSinApprox(a + 0x4000);
  f32 sinx = NuSinApprox(a);
  m[0] = cosx;
  m[1] = sinx;
  m[2] = 0.0f;
  m[3] = 0.0f;
  m[4] = -sinx;
  m[5] = cosx;
  m[6] = 0.0f;
  m[7] = 0.0f;
  m[8] = ((f32 *)&vumtx_identity)[8];
  m[9] = ((f32 *)&vumtx_identity)[9];
  m[10] = ((f32 *)&vumtx_identity)[10];
  m[11] = ((f32 *)&vumtx_identity)[11];
  m[12] = ((f32 *)&vumtx_identity)[12];
  m[13] = ((f32 *)&vumtx_identity)[13];
  m[14] = ((f32 *)&vumtx_identity)[14];
  m[15] = ((f32 *)&vumtx_identity)[15];
}

void Unk_InlineUser_005fcee0(f32 *m, i32 a) { NuMtxSetRotationZInline(m, a); }

// FUNCTION: LEGOBATMAN 0x005fcf70
static void NuMtxRotateXInline(f32 *m, i32 a);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005fcc40(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[5] = NuFsign(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
}

// The rest of this TU is the Mac's ZipUp file (saga
// legoapi/props/objects/zipup.cpp, ZipUps_Load .. ZipUps_RegisterGizmo
// 0x5ff7f0); callbacks named by their RegisterGizmo slot.

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "area_unk.h"
#include "gameobject_unk.h"
#include <stddef.h>

typedef struct ZIPUP_s {
  numtx_s lower_mtx;             // 0x00
  numtx_s upper_mtx;             // 0x40
  char name[0x10];               // 0x80
  nuvec_s lower_position;        // 0x90
  nuvec_s hook_origin;           // 0x9c
  nuvec_s upper_position;        // 0xa8
  u16 hook_x_rotation;           // 0xb4
  u16 hook_y_rotation;           // 0xb6
  nuvec_s hook_position;         // 0xb8
  nuvec_s rider_start_offset;    // 0xc4
  nuvec_s rider_target_position; // 0xd0
  GameObject_s *occupant;        // 0xdc
  u16 pitch_adjustment;          // 0xe0
  u16 direction;                 // 0xe2
  u16 facing_angle;              // 0xe4
  u8 pade6[0xe8 - 0xe6];
  u16 config0 : 1;
  u16 config1 : 1;
  u16 config2 : 1;
  u16 has_upper : 1; // 0xe8 bit 3
  u16 config4 : 1;
  u16 config5 : 1;
  u16 active : 1;  // 0xe8 bit 6
  u16 visible : 1; // 0xe8 bit 7
  u16 in_use : 1;  // 0xe8 bit 8
  u16 b9 : 1;
  u16 b10 : 1; // 0xe8 bit 10
  u8 pade9[0xec - 0xea];
  f32 lower_ground_height; // 0xec
  f32 upper_ground_height; // 0xf0
  u16 lower_x_rotation;    // 0xf4
  u16 upper_x_rotation;    // 0xf6
  u16 lower_z_rotation;    // 0xf8
  u16 upper_z_rotation;    // 0xfa
  i16 lower_sfx;           // 0xfc
  i16 upper_sfx;           // 0xfe
  u8 lower_b100;           // 0x100
  u8 upper_b101;           // 0x101
  u8 pad102[0x104 - 0x102];
} ZIPUP;

typedef struct ZIPUPPROGRESS_s {
  u32 active[1];  // 0x00
  u32 visible[1]; // 0x04
} ZIPUPPROGRESS;

typedef struct ZIPUPSTATE_s {
  u16 hook;            // 0x00
  u16 swirl_a;         // 0x02
  u16 swirl_b;         // 0x04
  u16 endpoint;        // 0x06
  u16 marker;          // 0x08
  u16 marker_alt;      // 0x0a
  nuvec_s hook_offset; // 0x0c
  f32 f18;             // 0x18
  f32 f1c;             // 0x1c
  f32 f20;             // 0x20
  f32 f24;             // 0x24
  f32 hook_z;          // 0x28
  f32 hook_y;          // 0x2c
  union {
    u32 flags; // 0x30
    struct {
      u32 flat_hook : 1; // 0x30 bit 0
    };
  };
  i16 sfx; // 0x34
} ZIPUPSTATE;

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
i32 AvailableToPlayer(u32 character_flags, u32 ability_flags, u32 flags1144,
                      i32 weapon, i32 (*)(struct GAMECHARACTERDATA_s *),
                      i32 require_all);
extern "C" i16 NewPlatPickupInst(numtx_s *mtx, i32 sfx);
extern "C" void DeletePlatinst(i32 handle);
extern "C" void NewTerrPlatformsOff(void);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);

// GLOBAL: LEGOBATMAN 0x009ca98c
extern f32 g_unk009ca98c;
// GLOBAL: LEGOBATMAN 0x009f7a44
extern "C" nuvec_s ShadNorm; // C data in terrain.c (Mac: _ShadNorm)

// GLOBAL: LEGOBATMAN 0x00962aac
extern ZIPUPSTATE *ZipUp_State;

// GLOBAL: LEGOBATMAN 0x00962ab8
static char *ZipUp_OutputNames[2] = {"Active", "InUse"};

// FUNCTION: LEGOBATMAN 0x005fd040
static void ZipUp_RestartSfx(ZIPUP *zipup) {
  if (zipup->lower_sfx != -1) {
    DeletePlatinst(zipup->lower_sfx);
    zipup->lower_sfx = -1;
  }
  if (zipup->upper_sfx != -1) {
    DeletePlatinst(zipup->upper_sfx);
    zipup->upper_sfx = -1;
  }
  if (zipup->config5 && ZipUp_State->sfx != -1) {
    if (zipup->lower_b100 != 2 && zipup->lower_sfx == -1)
      zipup->lower_sfx = NewPlatPickupInst(&zipup->lower_mtx, ZipUp_State->sfx);
    if (zipup->has_upper && zipup->upper_b101 != 2 && zipup->upper_sfx == -1)
      zipup->upper_sfx = NewPlatPickupInst(&zipup->upper_mtx, ZipUp_State->sfx);
  }
}

// FUNCTION: LEGOBATMAN 0x005fd100
i32 ZipUp_ActivateRev(GIZMO *gizmo, i32 value, i32 query) {
  if (gizmo == NULL)
    return 0;
  ZIPUP *zipup = (ZIPUP *)gizmo->object;
  if (zipup == NULL)
    return 0;
  if (query & 1)
    return value != zipup->direction;
  if (value) {
    zipup->direction = 1;
    zipup->active = 0;
    return 1;
  }
  zipup->active = 1;
  zipup->direction = 0;
  return 1;
}

extern "C" i32 EdFileReadInt(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);
extern "C" u16 EdFileReadUnsignedShort(void);
extern "C" u8 EdFileReadUnsignedChar(void);

// FUNCTION: LEGOBATMAN 0x005fd160
i32 ZipUps_Load(void *world_ptr, void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  i32 i = 0;
  if (world->zipup_count == 0) {
    i32 version = EdFileReadInt();
    world->zipup_count = EdFileReadInt();
    for (i = 0; i < world->zipup_count; i++) {
      EdFileRead(world->zipups[i].name, 0x10);
      EdFileReadNuVec(&world->zipups[i].lower_position);
      EdFileReadNuVec(&world->zipups[i].hook_origin);
      EdFileReadNuVec(&world->zipups[i].upper_position);
      world->zipups[i].hook_x_rotation = EdFileReadUnsignedShort();
      world->zipups[i].hook_y_rotation = EdFileReadUnsignedShort();
      world->zipups[i].config0 = EdFileReadUnsignedChar() != 0;
      world->zipups[i].config1 = EdFileReadUnsignedChar() != 0;
      world->zipups[i].has_upper = EdFileReadUnsignedChar() != 0;
      if (version >= 2)
        world->zipups[i].config4 = EdFileReadUnsignedChar() != 0;
      else
        world->zipups[i].config4 = 1;
      if (version >= 3)
        world->zipups[i].config5 = EdFileReadUnsignedChar() != 0;
      else
        world->zipups[i].config5 = 0;
      if (version >= 4)
        world->zipups[i].config2 = EdFileReadUnsignedChar() != 0;
      else
        world->zipups[i].config2 = 1;
      if (version >= 5)
        world->zipups[i].b10 = EdFileReadUnsignedChar() != 0;
      else
        world->zipups[i].b10 = 0;
      if (version >= 6) {
        world->zipups[i].lower_b100 = EdFileReadUnsignedChar();
        world->zipups[i].upper_b101 = EdFileReadUnsignedChar();
      } else {
        world->zipups[i].lower_b100 = 0;
        world->zipups[i].upper_b101 = 0;
      }
      world->zipups[i].lower_sfx = -1;
      world->zipups[i].upper_sfx = -1;
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005fd440
void ZipUps_InitTerrain(WORLDINFO_s *world) {
  for (i32 i = 0; i < world->zipup_count; i++)
    ZipUp_RestartSfx(&world->zipups[i]);
}

// FUNCTION: LEGOBATMAN 0x005fd490
void *ZipUps_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  world->zipups = NULL;
  world->zipup_count = 0;
  if (world->current_level->max_zipups > 0) {
    world->buf104.addr = (world->buf104.addr + 3) & ~3;
    world->zipups = (ZIPUP *)world->buf104.void_ptr;
    world->buf104.addr += world->current_level->max_zipups * sizeof(ZIPUP);
  }
  return world->zipups;
}

// FUNCTION: LEGOBATMAN 0x005fd4e0
static void ZipUp_ResetUnk005fd4e0(ZIPUP *zipup) {
  NuVecRotateX(&zipup->hook_position, &ZipUp_State->hook_offset,
               zipup->hook_x_rotation);
  NuVecRotateY(&zipup->hook_position, &zipup->hook_position,
               zipup->hook_y_rotation);
  NuVecAdd(&zipup->hook_position, &zipup->hook_origin, &zipup->hook_position);
  if (zipup->config5 && ZipUp_State->sfx != -1) {
    zipup->lower_ground_height = zipup->lower_position.y;
    zipup->lower_z_rotation = 0;
    zipup->lower_x_rotation = 0;
    zipup->upper_ground_height = zipup->upper_position.y;
    zipup->upper_z_rotation = 0;
    zipup->upper_x_rotation = 0;
  } else {
    NewTerrPlatformsOff();
    zipup->lower_ground_height =
        GameShadow(NULL, &zipup->lower_position, g_unk009ca98c, -1);
    if (zipup->lower_ground_height != 2000000.0) {
      zipup->lower_ground_height += 0.005f;
      FindAnglesZX(&ShadNorm, &zipup->lower_x_rotation,
                   &zipup->lower_z_rotation);
    }
    NewTerrPlatformsOff();
    zipup->upper_ground_height =
        GameShadow(NULL, &zipup->upper_position, g_unk009ca98c, -1);
    if (zipup->upper_ground_height != 2000000.0) {
      zipup->upper_ground_height += 0.005f;
      FindAnglesZX(&ShadNorm, &zipup->upper_x_rotation,
                   &zipup->upper_z_rotation);
    }
  }
  zipup->facing_angle =
      NuAtan2D(zipup->upper_position.x - zipup->lower_position.x,
               zipup->upper_position.z - zipup->lower_position.z);
  zipup->in_use = 0;
  zipup->occupant = NULL;
  zipup->active = 1;
  zipup->visible = 1;
  NuMtxSetRotationY(&zipup->lower_mtx, zipup->facing_angle);
  NuMtxTranslate(&zipup->lower_mtx, &zipup->lower_position);
  NuMtxSetRotationY(&zipup->upper_mtx, zipup->facing_angle + 0x8000);
  NuMtxTranslate(&zipup->upper_mtx, &zipup->upper_position);
}

// FUNCTION: LEGOBATMAN 0x005fd6e0
void ZipUps_Reset(void *world_ptr, void *unused, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  ZIPUPPROGRESS *progress = (ZIPUPPROGRESS *)progress_ptr;
  if (world == NULL)
    return;
  ZIPUP *zipup = world->zipups;
  if (zipup == NULL)
    return;
  for (i32 i = 0; i < WORLD->zipup_count; i++, zipup++) {
    ZipUp_ResetUnk005fd4e0(zipup);
    if (progress != NULL && i < 32) {
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      zipup->visible = (progress->visible[word] & bit) != 0;
      zipup->active = (progress->active[word] & bit) != 0;
    }
  }
}

struct Unk5fead0Inner {
  char pad0[0x1ec];
  i8 idx1ec;
  char pad1ed[0x1f0 - 0x1ed];
  i8 idx1f0;
  char pad1f1[0x20a - 0x1f1];
  i8 idx20a;
};
struct Unk5fead0Mid {
  char pad0[0x24];
  Unk5fead0Inner *inner;
};
struct Unk5fead0Tbl {
  char pad0[0x14];
  i32 flag[1];
};
#include "../nu2api/numath/nuvec.h"
struct Unk5fead0Locator {
  char pad0[0x30];
  nuvec_s translation;
  f32 pad3c;
};
struct Unk5fead0Obj {
  char pad0[0x50];
  Unk5fead0Tbl *tbl;
  Unk5fead0Mid *mid;
  char pad58[0x80 - 0x58];
  f32 x80, y84, z88;
  char pad8c[0xb0 - 0x8c];
  f32 yb0;
  char padb4[0x258 - 0xb4];
  u8 flag258;
  char pad259[0xb98 - 0x259];
  Unk5fead0Locator locators[1];
};

struct Unk5fd7a0Ent {
  char pad0[0x24 * 4];
  f32 pos[9];
  char pad_b4[0xe8 - 0xb4];
  u16 flags;
  f32 lim[2];
  char pad_f4[0x104 - 0xf4];
};
struct Unk5fd7a0Mid {
  char pad0[0x24];
  struct {
    char pad0[0x148];
    u32 flags;
  } *inner;
};
struct Unk5fd7a0Obj {
  char pad0[0x54];
  Unk5fd7a0Mid *mid;
};
struct Unk5fd7a0World {
  char pad0[0x4798];
  Unk5fd7a0Ent *ents;
  i32 count;
};

extern i32 Unk_InlineUser_005fd970(Unk5fd7a0Ent *e);

// FUNCTION: LEGOBATMAN 0x005fd7a0
Unk5fd7a0Ent *FUN_005fd7a0(Unk5fd7a0World *world, void *pos, f32 radius,
                           f32 *out_dist, i32 *out_slot, u8 *obj) {
  Unk5fd7a0Ent *e = world->ents;
  f32 best;
  i32 i;
  Unk5fd7a0Ent *result;
  if (e == NULL) {
    return NULL;
  }
  best = radius + 0.25;
  result = NULL;
  i = 0;
  best = best * best;
  if (world->count > 0) {
    do {
      if (obj != NULL) {
        u32 fl = e->flags;
        if (!(fl & 0x40) || !(fl & 0x80)) {
          goto next;
        }
        if (fl & 0x20) {
          if (!(((Unk5fd7a0Obj *)obj)->mid->inner->flags & 0x200)) {
            goto next;
          }
          if (!(*(u32 *)(obj + 0x1418) & 0x400000)) {
            goto run;
          }
          goto next;
        } else {
          if (((Unk5fd7a0Obj *)obj)->mid->inner->flags & 0x200) {
            if (!(*(u32 *)(obj + 0x1418) & 0x400000)) {
              goto next;
            }
          }
          if (!(fl & 2) && obj[0x24c] != 0xff) {
            goto next;
          }
        }
      }
    run: {
      i32 k;
      for (k = 0; k < 3; k++) {
        nuvec_s v;
        f32 d;
        if (obj != NULL) {
          if (k == 1) {
            continue;
          }
          if (k == 2 && !(e->flags & 8)) {
            continue;
          }
          i32 other = k != 0;
          if (e->lim[other] != 2000000.0) {
            v.y = e->lim[other];
          } else {
            v.y = e->pos[k * 3 + 1];
          }
        } else {
          v.y = e->pos[k * 3 + 1];
        }
        v.x = e->pos[k * 3];
        v.z = e->pos[k * 3 + 2];
        d = NuVecDistSqr((nuvec_s *)pos, &v, 0);
        if (d < best) {
          best = d;
          result = e;
          if (out_slot != NULL) {
            *out_slot = k;
          }
        }
      }
    }
    next:
      i++;
      e++;
    } while (i < world->count);
  }
  if (out_dist != NULL) {
    *out_dist = best;
  }
  return result;
}

// ZipUp_MoveCode's view of the player.
struct ZipUpMoveObj {
  u8 pad0[8];
  u8 anim_packet[0x50 - 8]; // 0x08
  Unk_GameObject50 *model;  // 0x50
  struct {
    u8 pad0[4];
    u32 model_flags; // 0x04
    u8 pad8[0x24 - 8];
    struct {
      u8 pad0[0xc4];
      f32 jump_duration; // 0xc4
      u8 padc8[0x144 - 0xc8];
      u32 flags144;
      u32 flags148;
    } *game_character; // 0x24
  } *character_data;   // 0x54
  u16 yaw58;           // 0x58
  u16 facing_angle;    // 0x5a
  nuvec_s position;    // 0x5c
  nuvec_s velocity;    // 0x68
  u8 pad74[0x80 - 0x74];
  nuvec_s collision_position; // 0x80
  nuvec_s previous_collision; // 0x8c
  u8 pad98[0xac - 0x98];
  f32 collision_radius; // 0xac
  u8 padb0[0xb4 - 0xb0];
  f32 scaled_height; // 0xb4
  u8 padb8[0x190 - 0xb8];
  nuvec_s upper_position; // 0x190
  nuvec_s lower_position; // 0x19c
  u8 pad1a8[0x1fc - 0x1a8];
  u32 b1fc_0 : 7;
  u32 player_active : 1; // 0x1fc bit 7
  u32 b1fc_8 : 24;
  u8 pad200[0x246 - 0x200];
  u16 movement_angle; // 0x246
  u8 pad248[0x24d - 0x248];
  u8 ground_flags; // 0x24d
  u8 pad24e[0x94c - 0x24e];
  nuvec_s entry;   // 0x94c
  nuvec_s start;   // 0x958
  nuvec_s swing;   // 0x964
  nuvec_s landing; // 0x970
  u8 pad97c[0x98c - 0x97c];
  f32 context_timer; // 0x98c
  u8 pad990[0x998 - 0x990];
  f32 context_duration; // 0x998
  u8 pad99c[0x9a0 - 0x99c];
  f32 airborne_action_timer; // 0x9a0
  u8 pad9a4[0x9bc - 0x9a4];
  ZIPUP *zipup; // 0x9bc
  u8 pad9c0[0x9c8 - 0x9c0];
  i16 saved_pitch; // 0x9c8
  u8 pad9ca[0x9d0 - 0x9ca];
  i16 context_animation; // 0x9d0
  u8 pad9d2[0x9d9 - 0x9d2];
  u8 context_phase; // 0x9d9
  u8 pad9da;
  i8 character_context; // 0x9db
  u8 pad9dc[0x9df - 0x9dc];
  u8 action_movement_state; // 0x9df
  u8 pad9e0[0x9e4 - 0x9e0];
  u32 b9e4_0 : 5;
  u32 on_zipup : 1; // 0x9e4 bit 5
  u32 b9e4_6 : 1;   // 0x9e4 bit 6
  u32 b9e4_7 : 2;
  u32 b9e4_9 : 1; // 0x9e4 bit 9
  u32 b9e4_10 : 22;
  u8 pad9e8[0x112c - 0x9e8];
  Unk_GameObject112c *input; // 0x112c
  u8 pad1130[0x11c4 - 0x1130];
  f32 f11c4; // 0x11c4
  u8 pad11c8[0x123c - 0x11c8];
  f32 fall_animation_timer; // 0x123c
  u8 pad1240[0x131c - 0x1240];
  u8 jump_variant_state; // 0x131c
  u8 pad131d[0x1418 - 0x131d];
  u32 b1418_0 : 22;
  u32 b1418_22 : 1; // 0x1418 bit 22
  u32 b1418_23 : 9;
  u8 pad141c[0x1420 - 0x141c];
  u8 use_action; // 0x1420
  u8 pad1421[0x1440 - 0x1421];
  nuvec_s target_velocity; // 0x1440
  u8 pad144c[0x15b0 - 0x144c];
  i16 id; // 0x15b0
  u8 pad15b2[0x1642 - 0x15b2];
  i16 land_animation; // 0x1642
};

i32 ObjLandReady(GameObject_s *obj);
i32 FUN_005cfe60(struct MoveObj *obj_, i32 action);
void FUN_005cf760(char *obj, i32 type, i32 sfx);
i32 StartBigJump(GameObject_s *object, nuvec_s *destination, i32 mode,
                 f32 height, f32 duration_scale, i32 animation, i32 use_dest);
i32 NetCharMatches(struct NetCharView *p, i32 v);
i32 GameAudio_GetPlrSfxBits(void *object_ptr);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void PlayJumpSfx(GameObject_s *object, i32 type);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32);
i32 RotDiff(u16 current, u16 target);
i32 SuperWeirdo(GameObject_s *object);
unsigned __int64 Cheats_CheckFlags(unsigned __int64 flags);
void Hint_SetComplete(i32 id);
void SetHeadTarget(struct HeadObj *o, nuvec_s *target, i8 prio, f32 a4, f32 a5,
                   f32 a6);
void FastWeaponOut(GameObject_s *object, i32 force_sound);
void SetWeaponIn(GameObject_s *object);
struct ANIMPACKET_s;
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
struct CHARACTERMODEL_s;
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
f32 AnimEndFrame(CHARACTERMODEL_s *model, i32 animation);
f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                 f32 end_frame, i32 subtract_blend_out);

extern f32 FRAMETIME;
extern nuvec_s v000;
extern nuvec_s v001;
// FUNCTION: LEGOBATMAN 0x005fd970
static __declspec(noinline) i32 Unk_005fd970(Unk5fd7a0Ent *e) {
  if (e == NULL)
    return 0;
  if (!(e->flags & 1))
    return 1;
  return ~(e->flags >> 8) & 1;
}

// Keeps Unk_005fd970 alive and static until its caller is matched.
i32 Unk_InlineUser_005fd970(Unk5fd7a0Ent *e) { return Unk_005fd970(e); }

// GLOBAL: LEGOBATMAN 0x0096055c
extern i32 g_unk0096055c; // the zipup special move
// GLOBAL: LEGOBATMAN 0x00960ddc
i32 g_unk00960ddc = -1; // the zipup hint
// GLOBAL: LEGOBATMAN 0x009619e4
extern i16 g_unk009619e4;
// GLOBAL: LEGOBATMAN 0x00961a1c
i16 g_unk00961a1c = -1;
// GLOBAL: LEGOBATMAN 0x00961a20
i16 g_unk00961a20 = -1;
// GLOBAL: LEGOBATMAN 0x00961a24
i16 g_unk00961a24 = -1;

// GLOBAL: LEGOBATMAN 0x00962b60
static f32 ZipUpRiderOffsetScale = 0.9f;
// GLOBAL: LEGOBATMAN 0x00962b64
static f32 ZipUpRiderHeight = 0.5f;
// GLOBAL: LEGOBATMAN 0x00962b68
static f32 ZipUpSwingDuration = 1.5f;

static inline i16 NuACos(f32 cosine) { return 0x4000 - NuASin(cosine); }

static inline i32 ZipUpFree(ZIPUP *zipup) {
  if (zipup == NULL) {
    return 0;
  }
  if (zipup->config0 && zipup->in_use) {
    return 0;
  }
  return 1;
}

// saga ZipUp_MoveCode
// FUNCTION: LEGOBATMAN 0x005fd990
void FUN_005fd990(GameObject_s *object_, u32 special_pressed,
                  u32 jump_pressed) {
  ZipUpMoveObj *object;
  nuvec_s delta;
  nuvec_s offset;
  nuvec_s end_offset;
  nuvec_s direction;
  ZIPUP *zipup;
  nuvec_s *hook;
  nuvec_s *destination;
  i32 endpoint;
  i32 player_active;
  f32 fraction;

  if (g_unk0096055c == -1) {
    return;
  }
  object = (ZipUpMoveObj *)object_;
  if (object->character_context == g_unk0096055c) {
    if (object->action_movement_state == 1) {
      f32 *playing;

      playing = NULL;
      if (((void **)object->model->p0c)[object->context_animation] == NULL ||
          (playing = AnimPlaying((ANIMPACKET_s *)object->anim_packet,
                                 object->context_animation, 1, 0)) != NULL) {
        object->context_timer += FRAMETIME;
        if (object->context_timer >= object->context_duration) {
          object->context_timer = object->context_duration;
        }
      }
      object->velocity = v000;
      switch (object->context_phase) {
      case 0:
        if (playing != NULL && *playing > 0.0f) {
          f32 frame;

          frame = AnimListFrame((CHARACTERMODEL_s *)object->model,
                                object->context_animation, 0);
          if (frame > 1.0f &&
              frame < AnimEndFrame((CHARACTERMODEL_s *)object->model,
                                   object->context_animation)) {
            fraction = (*playing - 1.0f) / (frame - 1.0f);
            if (fraction > 1.0f) {
              fraction = 1.0f;
            }
          } else {
            fraction = object->context_timer / object->context_duration;
          }
        } else {
          fraction = object->context_timer / object->context_duration;
        }
        NuVecSub(&delta, &object->start, &object->entry);
        NuVecScale(&delta, &delta, fraction);
        NuVecAdd(&object->position, &object->entry, &delta);
        if (object->context_timer >= object->context_duration) {
          object->context_phase = 1;
          object->context_animation = g_unk00961a20;
          object->context_timer = 0.0f;
          object->context_duration = AnimDuration(
              object->id, object->context_animation, 0.0f, 0.0f, 0);
          if (object->context_duration <= 0.0f) {
            object->context_duration = 1.0f;
          }
          GameAudio_PlaySfx(0x70, &object->collision_position,
                            GameAudio_GetPlrSfxBits(object), 0);
          NewBuzzFrames(object->input->pad0, 2, 0);
        }
        break;
      case 1:
        fraction = object->context_timer / object->context_duration;
        NuVecSub(&delta, &object->swing, &object->start);
        NuVecScale(&delta, &delta, fraction);
        NuVecAdd(&object->position, &object->start, &delta);
        if (object->context_timer >= object->context_duration) {
          object->context_phase = 2;
          object->context_animation = g_unk00961a24;
          object->context_timer = 0.0f;
          object->context_duration = AnimDuration(
              object->id, object->context_animation, 0.0f, 0.0f, 0);
          if (object->context_duration <= 0.0f) {
            object->context_duration = 1.0f;
          }
          PlayJumpSfx(object_, 0);
        }
        break;
      case 2:
        fraction = object->context_timer / object->context_duration;
        NuVecSub(&delta, &object->landing, &object->swing);
        NuVecScale(&delta, &delta, fraction);
        NuVecAdd(&object->position, &object->swing, &delta);
        if (object->context_timer >= object->context_duration) {
          if (!object->zipup->has_upper) {
            f32 ground;

            ground = GameShadow(NULL, &object->position, 0.0f, -1);
            if (ground != 2000000.0 && object->position.y - ground > 0.5) {
              object->ground_flags = 0;
              NuVecSub(&object->velocity, &object->position,
                       &object->previous_collision);
              NuVecScale(&object->velocity, &object->velocity,
                         1.0f / FRAMETIME);
              object->f11c4 = 0.0f;
              object->fall_animation_timer = 0.2f;
              object->character_context = -1;
              object->velocity.y = -2.0f;
              return;
            }
          }
          object->ground_flags = 2;
          object->velocity.x = 0.0f;
          object->velocity.y = -2.0f;
          object->velocity.z = 0.0f;
          object->character_context = -1;
          if (object->input->f28 == 0.0f) {
            FUN_005cfe60((struct MoveObj *)object, object->land_animation);
          }
        }
        break;
      }
      return;
    }
    zipup = object->zipup;
    hook = &zipup->hook_origin;
    destination = object->context_phase == 0 ? &zipup->upper_position
                                             : &zipup->lower_position;
    if (!zipup->config0) {
      if (NuVecDistSqr(&object->position, hook, NULL) < 0.1f * 0.1f ||
          object->context_timer >= 5.0f) {
        FUN_005cf760((char *)object, 6, -1);
        GameAudio_PlaySfx(0x82, &object->collision_position, 0, 0);
        object->facing_angle = object->yaw58 = object->movement_angle =
            NuAtan2D(destination->x - object->position.x,
                     destination->z - object->position.z);
        object->airborne_action_timer =
            NuVecXZDist(&object->position, destination, NULL) /
            object->character_data->game_character->jump_duration;
        object->velocity.x =
            NuSinApprox(object->facing_angle) * object->airborne_action_timer;
        object->velocity.z =
            NuCosApprox(object->facing_angle) * object->airborne_action_timer;
        object->on_zipup = 0;
        object->zipup->in_use = 0;
        object->zipup = NULL;
        return;
      }
    }
    zipup = object->zipup;
    if (!object->zipup->active || !object->zipup->visible ||
        !object->zipup->in_use || !object->on_zipup) {
      object->on_zipup = 0;
      object->character_context = -1;
      zipup->in_use = 0;
      object->zipup = NULL;
      return;
    }
    if (zipup->config0) {
      if (object->context_timer >= ZipUpSwingDuration) {
        // Through its address: a plain object->zipup reuses the loaded zipup.
        ZIPUP **slot = &object->zipup;
        object->context_timer = 0.0f;
        object->character_context = -1;
        (*slot)->occupant = NULL;
        object->on_zipup = 0;
        object->zipup->in_use = 0;
        object->fall_animation_timer = 0.2f;
        object->zipup = NULL;
        object->saved_pitch = 0;
        object->target_velocity = v000;
        object->target_velocity.y = -1.0f;
        object->velocity = v000;
        object->velocity.y = -1.0f;
        GameAudio_PlaySfx(0x82, &object->collision_position, 0, 0);
        return;
      }
      zipup->b9 = 1;
      if (zipup->b9) {
        u16 axis;
        u16 end_angle;
        i32 difference;
        u16 half;
        f32 pitch_adjustment;
        i32 swing_pitch;

        axis =
            NuAtan2D(zipup->rider_start_offset.x, zipup->rider_start_offset.z);
        NuVecSub(&end_offset, destination, hook);
        end_offset.y += ZipUpRiderHeight;
        end_angle = NuAtan2D(end_offset.x, end_offset.z);
        difference = abs(0x8000 - (u16)RotDiff(axis, end_angle));
        half = (u16)(difference * 0.5);
        if (axis > 0x8000) {
          axis += half;
        } else {
          axis -= half;
        }
        offset = zipup->rider_start_offset;
        NuVecRotateY(&offset, &offset, (u16)-axis);
        fraction = object->context_timer / ZipUpSwingDuration;
        pitch_adjustment = zipup->pitch_adjustment;
        swing_pitch =
            (i32)((1.0f -
                   (NuCosApprox(-(i32)(fraction * -32768.0)) + 1.0f) * 0.5) *
                  pitch_adjustment);
        NuVecRotateX(&zipup->rider_target_position, &offset, swing_pitch);
        NuVecRotateY(&zipup->rider_target_position,
                     &zipup->rider_target_position, axis);
        zipup->rider_target_position.y *=
            1.0f - (1.0f - NuSinApprox(0x2000)) *
                       NuSinApprox((i32)(fraction * 32768.0));
        NuVecAdd(&zipup->rider_target_position, hook,
                 &zipup->rider_target_position);
      }
      {
        f32 old_time = object->context_timer;
        object->context_timer += FRAMETIME;
        fraction = ZipUpSwingDuration * 0.5f - 0.2f;
        if (old_time < fraction && object->context_timer >= fraction) {
          GameAudio_PlaySfx(0x81, &object->collision_position, 0, 0);
        }
      }
    } else {
      object->context_timer += FRAMETIME;
      GameAudio_PlaySfx(0x80, &object->collision_position, 0, 0);
    }
    return;
  }
  if (!ObjLandReady((GameObject_s *)object) &&
      !NetCharMatches((struct NetCharView *)object, g_unk0096055c)) {
    return;
  }
  player_active = object->player_active;
  if (!player_active && object->use_action != 4) {
    return;
  }
  if ((object->character_data->model_flags & 0x100000) == 0) {
    if (!player_active) {
      return;
    }
    if (!SuperWeirdo(object_)) {
      if ((object->character_data->model_flags & 8) == 0 ||
          (object->character_data->game_character->flags144 & 0x8000000) != 0 ||
          !Cheats_CheckFlags(0x800000)) {
        return;
      }
    }
  }
  zipup = (ZIPUP *)FUN_005fd7a0(
      (Unk5fd7a0World *)WORLD, &object->lower_position,
      object->collision_radius, NULL, &endpoint, (u8 *)object);
  if (NetCharMatches((struct NetCharView *)object, g_unk0096055c)) {
    object->context_timer -= FRAMETIME;
    if (object->context_timer <= 0.0f) {
      object->character_context = -1;
    }
  }
  if (zipup == NULL) {
    return;
  }
  if ((special_pressed != 0 ||
       (zipup->config5 && jump_pressed != 0 &&
        abs(RotDiff(object->facing_angle,
                    NuAtan2D(zipup->hook_origin.x - object->position.x,
                             zipup->hook_origin.z - object->position.z))) <
            0x4000) ||
       NetCharMatches((struct NetCharView *)object, g_unk0096055c)) &&
      ZipUpFree(zipup)) {
    if ((object->character_data->model_flags & 0x100000) == 0) {
      destination =
          endpoint == 0 ? &zipup->upper_position : &zipup->lower_position;
      if (StartBigJump(object_, destination, 0, 0.5f, 1.0f, 0, 0)) {
        object->b9e4_9 = 1;
      }
      return;
    }
    if (object->player_active) {
      Hint_SetComplete(g_unk00960ddc);
    }
    object->character_context = (i8)g_unk0096055c;
    object->zipup = zipup;
    zipup->occupant = object_;
    object->on_zipup = 1;
    object->zipup->in_use = 1;
    if ((object->character_data->game_character->flags148 & 0x200) != 0 &&
        !object->b1418_22) {
      object->action_movement_state = 1;
      SetWeaponIn(object_);
      GameAudio_PlaySfx(0x6f, &object->collision_position,
                        GameAudio_GetPlrSfxBits(object), 0);
      object->context_phase = 0;
      object->context_animation = g_unk00961a1c;
      object->context_timer = 0.0f;
      object->context_duration =
          AnimDuration(object->id, object->context_animation, 0.0f, 0.0f, 0);
      if (object->context_duration <= 0.0f) {
        object->context_duration = 0.5f;
      }
      object->b9e4_6 = 0;
      NuVecRotateY(&direction, &v001,
                   endpoint == 0 ? object->zipup->facing_angle
                                 : object->zipup->facing_angle + 0x8000);
      object->entry = object->position;
      NuVecScale(&delta, &direction, ZipUp_State->f18);
      NuVecAdd(&object->start,
               &(&object->zipup->lower_position)[endpoint != 0 ? 2 : 0],
               &delta);
      if (zipup->config5 && !ZipUp_State->flat_hook) {
        object->start.y = zipup->hook_origin.y - ZipUp_State->hook_y;
      }
      object->start.y += ZipUp_State->f1c;
      NuVecScale(&delta, &direction, ZipUp_State->f20 - ZipUp_State->f18);
      NuVecAdd(&object->swing, &object->start, &delta);
      if (zipup->config5 && !ZipUp_State->flat_hook) {
        object->swing.y = zipup->hook_origin.y - ZipUp_State->hook_y;
      }
      object->swing.y += ZipUp_State->f24;
      object->landing = (&object->zipup->lower_position)[endpoint != 0 ? 0 : 2];
      object->landing.y = endpoint == 0 ? zipup->upper_ground_height
                                        : zipup->lower_ground_height;
      object->facing_angle = NuAtan2D(object->landing.x - object->start.x,
                                      object->landing.z - object->start.z);
      object->ground_flags = 0;
    } else {
      nuvec_s *start;
      nuvec_s *heading;
      f32 dx;
      f32 dz;
      i32 angle;
      i32 pitch;
      u16 yaw;

      zipup = object->zipup;
      object->action_movement_state = 0;
      object->context_animation = g_unk009619e4;
      hook = &zipup->hook_origin;
      if (endpoint == 0) {
        object->context_phase = 0;
        start = &zipup->lower_position;
        destination = &zipup->upper_position;
      } else {
        object->context_phase = 1;
        start = &zipup->upper_position;
        destination = &zipup->lower_position;
      }
      heading = start->x == hook->x && start->z == hook->z ? destination : hook;
      object->facing_angle =
          NuAtan2D(heading->x - start->x, heading->z - start->z);
      object->velocity.y = 0.0f;
      object->context_timer = 0.0f;
      GameAudio_PlaySfx(0x7f, &object->upper_position, 0, 0);
      FastWeaponOut(object_, 0);
      object->jump_variant_state = 0;
      dx = hook->x - start->x;
      dz = hook->z - start->z;
      angle = NuAtan2D(hook->y - start->y, NuFsqrt(dx * dx + dz * dz));
      pitch = 0x4000 - abs(angle);
      object->saved_pitch = angle < 0 ? -pitch : pitch;
      if (!object->zipup->config0) {
        return;
      }
      NuVecSub(&object->zipup->rider_start_offset, start, hook);
      NuVecSub(&end_offset, destination, hook);
      end_offset.y = (f32)(end_offset.y + ZipUpRiderHeight);
      object->zipup->rider_start_offset.x =
          (f32)(object->zipup->rider_start_offset.x * ZipUpRiderOffsetScale);
      object->zipup->rider_start_offset.y *= ZipUpRiderOffsetScale;
      object->zipup->rider_start_offset.y +=
          ZipUpRiderHeight * object->scaled_height;
      object->zipup->rider_start_offset.z *= ZipUpRiderOffsetScale;
      yaw = NuAtan2D(object->zipup->rider_start_offset.x,
                     object->zipup->rider_start_offset.z);
      offset = object->zipup->rider_start_offset;
      NuVecRotateY(&offset, &offset, -yaw);
      NuVecRotateY(&end_offset, &end_offset, -yaw);
      NuVecNorm(&offset, &offset);
      NuVecNorm(&end_offset, &end_offset);
      object->zipup->pitch_adjustment =
          NuACos(offset.z * end_offset.z + offset.y * end_offset.y);
      object->zipup->rider_target_position = object->zipup->rider_start_offset;
      NuVecAdd(&object->zipup->rider_target_position, hook,
               &object->zipup->rider_target_position);
    }
  } else {
    SetHeadTarget((struct HeadObj *)object_, &zipup->hook_origin, 5, 2.0f, 1.0f,
                  2.0f);
  }
}

// FUNCTION: LEGOBATMAN 0x005fead0
static void FUN_005fead0(Unk5fead0Obj *obj, nuvec_s *out) {
  i32 joint;

  Unk5fead0Inner *in = obj->mid->inner;
  if ((joint = in->idx20a) != -1 && obj->tbl->flag[joint] != 0 &&
      obj->flag258 != 0) {
    *out = obj->locators[joint].translation;
  } else if ((joint = in->idx1f0) != -1 && obj->tbl->flag[joint] != 0 &&
             obj->flag258 != 0) {
    *out = obj->locators[joint].translation;
  } else if ((joint = in->idx1ec) != -1 && obj->tbl->flag[joint] != 0 &&
             obj->flag258 != 0) {
    *out = obj->locators[joint].translation;
  } else {
    out->x = obj->x80;
    out->y = obj->y84 + obj->yb0;
    out->z = obj->z88;
  }
}

// FUNCTION: LEGOBATMAN 0x005feb80
void ZipUps_Update(void *world_ptr, void *unused, f32 dt) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world == NULL)
    return;
  ZipUp_State->flags &= ~2;
  ZIPUP *zipup = world->zipups;
  if (zipup == NULL)
    return;
  if (AvailableToPlayer(0x100000, 0, 0, -1, 0, 0))
    ZipUp_State->flags |= 2;
  for (i32 i = 0; i < world->zipup_count; i++, zipup++) {
    if (zipup->occupant != NULL && zipup->occupant->b9db == -1) {
      zipup->occupant->flags9e4 &= ~0x20;
      zipup->in_use = 0;
      zipup->occupant->techno = NULL;
      zipup->occupant = NULL;
    }
  }
}

struct HINT_s {
  u8 pad00[0x16];
  u8 b16; // 0x16
};
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];
i32 ActivePlayerInRange(nuvec_s *position, float range_squared,
                        float *distance_squared);

// FUNCTION: LEGOBATMAN 0x005fec20
i32 ZipUps_UpdateHint(HINT_s *hint) {
  if (hint->b16)
    return 0;
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  if (world == NULL || world->zipups == NULL)
    return 0;
  if (world->area != NULL && (world->area->flags & 0x40))
    return 0;
  ZIPUP *zipup = world->zipups;
  for (i32 i = 0; i < world->zipup_count; i++, zipup++) {
    if (zipup->config5) {
      for (i32 j = 0; j < 8; j++) {
        if (Player[j] != NULL && (Player[j]->flags1fc & 0x80) &&
            (Player[j]->p54->p24->flags148 & 0x200) &&
            !(Player[j]->flags1418 & 0x400000)) {
          if (NuVecDistSqr(&Player[j]->lower_position, &zipup->lower_position,
                           0) < 0.25f)
            return 1;
          if (zipup->has_upper &&
              NuVecDistSqr(&Player[j]->lower_position, &zipup->upper_position,
                           0) < 0.25f)
            return 1;
        }
      }
    } else if ((ZipUp_State->flags & 2) && zipup->active) {
      if (ActivePlayerInRange(&zipup->lower_position, 2.0f, NULL))
        return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005fed80
void ZipUp_Release(GameObject_s *obj) {
  if (obj->b9db == g_unk0096055c && obj->techno != NULL) {
    ((ZIPUP *)obj->techno)->in_use = 0;
    obj->techno = NULL;
  }
}

void ZipUps_Draw(void *world, void *unused, f32 dt);

struct ZipDrawView {
  char pad0[0x90];
  nuvec_s pos[2];
  char pad1[0xec - 0xa8];
  f32 y[2];
  u16 rotx[2];
  u16 rotz[2];
};
i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);

// FUNCTION: LEGOBATMAN 0x005fedc0
static void ZipUp_DrawFloorTarget(ZipDrawView *z, i32 idx, WORLDINFO_s *world,
                                  u16 angle, f32 alpha, i32 slot) {
  numtx_s mtx;
  nuvec_s v;
  if (slot == -1)
    return;
  if (world->lev_objs[slot].active == 0)
    return;
  i32 b = idx != 0;
  NuMtxSetRotationY(&mtx, angle);
  NuMtxRotateZ(&mtx, z->rotz[b]);
  NuMtxRotateX(&mtx, z->rotx[b]);
  v.x = z->pos[idx].x;
  v.y = z->y[b];
  v.z = z->pos[idx].z;
  NuMtxTranslate(&mtx, &v);
  NuSpecialDrawAtAlpha(&world->lev_objs[slot].special, &mtx, alpha);
}

float NuFmod(float a, float b);
void EnableShadowMapRendering(i32 enable);
void ResetShadowMapRendering(void);
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
void FloorTarget_Draw(WORLDINFO_s *world, nuvec_s *position, u16 x_rotation,
                      u16 z_rotation, f32 alpha, f32 scale, i32 object0,
                      i32 object1);

// FUNCTION: LEGOBATMAN 0x005fee90
void ZipUps_Draw(void *world_ptr, void *unused, f32 dt) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  ZIPUP *zipup;
  u16 spin;
  f32 alpha;
  i32 i;
  numtx_s mtx;
  if (world == NULL)
    return;
  zipup = world->zipups;
  if (zipup == NULL)
    return;
  spin = (u16)(NuFmod(GameTimer.time_elapsed, 5.0f) / 5.0 * 65536.0);
  alpha = NuSinApprox((i32)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) *
                            2.0 * 65536.0)) *
              0.2f +
          0.8f;
  for (i = 0; i < world->zipup_count; i++, zipup++) {
    ZIPUPSTATE *st;
    nuvec_s v;
    nuvec_s sum;
    if (!zipup->active || !zipup->visible)
      continue;
    st = ZipUp_State;
    if (zipup->config5) {
      if (zipup->config4 && st->hook != 0xffff &&
          world->lev_objs[(i16)st->hook].active != 0) {
        if (!(st->flags & 1)) {
          NuMtxSetRotationX(&mtx, zipup->hook_x_rotation);
          NuMtxRotateY(&mtx, zipup->hook_y_rotation);
          NuMtxTranslate(&mtx, &zipup->hook_origin);
          NuSpecialDrawAt(&world->lev_objs[(i16)ZipUp_State->hook].special,
                          &mtx);
        } else {
          v.x = 0.0f;
          v.y = st->hook_y;
          v.z = st->hook_z;
          NuVecRotateY(&v, &v, (u16)zipup->facing_angle);
          NuVecAdd(&sum, &zipup->lower_position, &v);
          NuMtxSetTranslation(&mtx, &sum);
          NuSpecialDrawAt(&world->lev_objs[(i16)ZipUp_State->hook].special,
                          &mtx);
          if (zipup->has_upper && ((ZipUp_State)->flags & 1)) {
            NuVecRotateY(&v, &v, 0x8000);
            NuVecAdd(&sum, &zipup->upper_position, &v);
            NuMtxSetTranslation(&mtx, &sum);
            NuSpecialDrawAt(&world->lev_objs[(i16)ZipUp_State->hook].special,
                            &mtx);
          }
        }
      }
      st = ZipUp_State;
      if (st->sfx == -1) {
        ZipUp_DrawFloorTarget((ZipDrawView *)zipup, 0, world, spin, alpha,
                              (i16)st->swirl_b);
        if (zipup->has_upper) {
          ZipUp_DrawFloorTarget((ZipDrawView *)zipup, 2, world, spin, alpha,
                                (i16)(ZipUp_State)->swirl_b);
        }
      }
      st = ZipUp_State;
      if ((i16)st->marker == -1 || world->lev_objs[(i16)st->marker].active == 0)
        continue;
      if (zipup->lower_b100 != 2) {
        mtx = zipup->lower_mtx;
        NuSpecialDrawAt(&world->lev_objs[(i16)st->marker].special, &mtx);
        if (zipup->lower_b100 == 0) {
          st = ZipUp_State;
          if (st->marker_alt != 0xffff &&
              world->lev_objs[(i16)st->marker_alt].active != 0)
            NuSpecialDrawAt(&world->lev_objs[(i16)st->marker_alt].special,
                            &mtx);
        }
      }
      st = ZipUp_State;
      if (st->flags & 8) {
        v.x = zipup->lower_mtx.m30;
        v.y = zipup->lower_mtx.m31 + (f64)0.005f;
        v.z = zipup->lower_mtx.m32;
        FloorTarget_Draw(world, &v, 0, 0, 1.0f, 1.0f, -1, -1);
      }
      if (!zipup->has_upper)
        continue;
      if (zipup->upper_b101 != 2) {
        mtx = zipup->upper_mtx;
        NuSpecialDrawAt(&world->lev_objs[(i16)(ZipUp_State)->marker].special,
                        &mtx);
        if (zipup->upper_b101 == 0) {
          st = ZipUp_State;
          if (st->marker_alt != 0xffff &&
              world->lev_objs[(i16)st->marker_alt].active != 0)
            NuSpecialDrawAt(&world->lev_objs[(i16)st->marker_alt].special,
                            &mtx);
        }
      }
      st = ZipUp_State;
      if (st->flags & 8) {
        v.x = zipup->upper_mtx.m30;
        v.y = zipup->upper_mtx.m31 + (f64)0.005f;
        v.z = zipup->upper_mtx.m32;
        FloorTarget_Draw(world, &v, 0, 0, 1.0f, 1.0f, -1, -1);
      }
      continue;
    }
    if (zipup->config4 && st->hook != 0xffff &&
        world->lev_objs[(i16)st->hook].active != 0) {
      EnableShadowMapRendering(0);
      NuMtxSetRotationX(&mtx, zipup->hook_x_rotation);
      NuMtxRotateY(&mtx, zipup->hook_y_rotation);
      NuMtxTranslate(&mtx, &zipup->hook_origin);
      NuSpecialDrawAt(&world->lev_objs[(i16)ZipUp_State->hook].special, &mtx);
      ResetShadowMapRendering();
    }
    st = ZipUp_State;
    if ((st->flags & 2) && zipup->config1 && st->endpoint != 0xffff &&
        world->lev_objs[(i16)st->endpoint].active != 0) {
      NuMtxSetTranslation(&mtx, &zipup->lower_position);
      NuSpecialDrawAtAlpha(
          &world->lev_objs[(i16)(ZipUp_State)->endpoint].special, &mtx, 1.0f);
      if (zipup->has_upper) {
        NuMtxSetTranslation(&mtx, &zipup->upper_position);
        NuSpecialDrawAtAlpha(
            &world->lev_objs[(i16)(ZipUp_State)->endpoint].special, &mtx, 1.0f);
      }
      if (zipup->config2) {
        st = ZipUp_State;
        ZipUp_DrawFloorTarget((ZipDrawView *)zipup, 0, world, spin, alpha,
                              (i16)st->swirl_a);
        if (zipup->has_upper) {
          ZipUp_DrawFloorTarget((ZipDrawView *)zipup, 2, world, spin, alpha,
                                (i16)(ZipUp_State)->swirl_a);
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005ff4c0
void ZipUp_Activate(GIZMO *gizmo, i32 active) {
  ZIPUP *zipup = (ZIPUP *)gizmo->object;
  if (active) {
    zipup->direction = 0;
    zipup->active = 1;
  } else {
    zipup->active = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x005ff4f0
static void ZipUp_SetVisible(ZIPUP *zipup, i32 visible) {
  zipup->visible = visible != 0;
  if (zipup->visible) {
    if (ZipUp_State->sfx == -1)
      return;
    if (zipup->lower_sfx == -1 && zipup->lower_b100 != 2)
      zipup->lower_sfx = NewPlatPickupInst(&zipup->lower_mtx, ZipUp_State->sfx);
    if (zipup->has_upper && zipup->upper_sfx == -1 && zipup->upper_b101 != 2)
      zipup->upper_sfx = NewPlatPickupInst(&zipup->upper_mtx, ZipUp_State->sfx);
  } else {
    if (zipup->lower_sfx != -1) {
      DeletePlatinst(zipup->lower_sfx);
      zipup->lower_sfx = -1;
    }
    if (zipup->upper_sfx != -1) {
      DeletePlatinst(zipup->upper_sfx);
      zipup->upper_sfx = -1;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005ff5e0
void ZipUp_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo != NULL) {
    ZIPUP *zipup = (ZIPUP *)gizmo->object;
    if (zipup != NULL)
      ZipUp_SetVisible(zipup, visible);
  }
}

// FUNCTION: LEGOBATMAN 0x005ff600
i32 ZipUps_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL)
    return world->current_level->max_zipups;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005ff620
void ZipUps_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr,
                      void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  for (i32 i = 0; i < world->zipup_count; i++) {
    if (NuStrLen(world->zipups[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &world->zipups[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x005ff690
char *ZipUp_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((ZIPUP *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x005ff6b0
void *ZipUps_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(ZIPUPPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x005ff6d0
void ZipUps_ClearProgress(void *world, void *progress_ptr) {
  ZIPUPPROGRESS *progress = (ZIPUPPROGRESS *)progress_ptr;
  if (progress != NULL) {
    progress->active[0] = 0xffffffff;
    progress->visible[0] = 0xffffffff;
  }
}

// FUNCTION: LEGOBATMAN 0x005ff6f0
void ZipUps_StoreProgress(void *world_ptr, void *unused, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  ZIPUPPROGRESS *progress = (ZIPUPPROGRESS *)progress_ptr;
  if (progress == NULL)
    return;
  ZipUps_ClearProgress(NULL, progress);
  if (world != NULL && world->zipups != NULL) {
    ZIPUP *zipup = world->zipups;
    for (i32 i = 0; i < world->zipup_count; i++, zipup++) {
      if (i >= 32)
        break;
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      if (!zipup->visible)
        progress->visible[word] &= ~bit;
      if (!zipup->active)
        progress->active[word] &= ~bit;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005ff780
char *ZipUp_GetOutputName(GIZMO *gizmo, i32 output) {
  if ((u32)output <= 1)
    return ZipUp_OutputNames[output];
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x005ff7a0
i32 ZipUp_GetNumOutputs(GIZMO *gizmo) { return 2; }

// FUNCTION: LEGOBATMAN 0x005ff7b0
i32 ZipUp_GetOutput(GIZMO *gizmo, i32 output, i32 b) {
  if (gizmo != NULL) {
    ZIPUP *zipup = (ZIPUP *)gizmo->object;
    switch (output) {
    case 0:
      if (zipup->active)
        return 1;
      break;
    case 1:
      if (zipup->in_use)
        return 1;
      break;
    }
  }
  return 0;
}

i32 ZipUps_Load(void *world, void *unused);

// GLOBAL: LEGOBATMAN 0x00962ab0
i32 zipup_gizmotype_id = -1;

// FUNCTION: LEGOBATMAN 0x005ff7f0
ADDGIZMOTYPE *ZipUps_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00962b6c
  static char *name = "ZipUp";
  // GLOBAL: LEGOBATMAN 0x00aca5b8
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(ZIPUPPROGRESS);
  addtype.fns.get_max_gizmos_fn = ZipUps_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = ZipUps_AddGizmos;
  addtype.fns.early_update_fn = NULL;
  addtype.fns.late_update_fn = ZipUps_Update;
  addtype.fns.draw_fn = ZipUps_Draw;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = ZipUp_GetGizmoName;
  addtype.fns.get_output_fn = ZipUp_GetOutput;
  addtype.fns.get_output_name_fn = ZipUp_GetOutputName;
  addtype.fns.get_num_outputs_fn = ZipUp_GetNumOutputs;
  addtype.fns.activate_fn = ZipUp_Activate;
  addtype.fns.activate_rev_fn = ZipUp_ActivateRev;
  addtype.fns.set_visibility_fn = ZipUp_SetVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = NULL;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = ZipUps_AllocateProgressData;
  addtype.fns.clear_progress_fn = ZipUps_ClearProgress;
  addtype.fns.store_progress_fn = ZipUps_StoreProgress;
  addtype.fns.reset_fn = ZipUps_Reset;
  addtype.fns.reserve_buffer_space_fn = ZipUps_ReserveBufferSpace;
  addtype.fns.load_fn = ZipUps_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  zipup_gizmotype_id = type_id;
  return &addtype;
}

// Keeps the NuASin copy above alive.
i32 Unk_InlineUser_NuASin_005fcc90(f32 a) { return NuASin(a); }

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_005fcf70(f32 *v, i32 i) {
  NuMtxRotateXInline(v + 16, i);
}

struct Unk5ff920Mtl {
  char pad0[0x40];
  u32 flags40;
  char pad44[0x70 - 0x44];
  f32 f70;
  i16 s74;
};
Unk5ff920Mtl *g_unk00aca5b0;
struct numtl_s;
numtl_s *NuMtlCreate3D(i32 count);
struct numtl_s;
void NuMtlUpdate(numtl_s *mtl);
int NuTexRead(char *path, struct Unk6e6060Tex **cursor, void *buf_end);

// FUNCTION: LEGOBATMAN 0x005ff920
void FUN_005ff920(char *name, VARIPTR *buffer, void **tex) {
  char path[0x40] = "stuff\\";
  g_unk00aca5b0 = 0;
  if (name != 0) {
    NuStrCat(path, name);
    buffer->addr = (buffer->addr + 0xf) & ~0xf;
    i32 id = NuTexRead(path, (struct Unk6e6060Tex **)buffer, *tex);
    if (id == 0) {
      g_unk00aca5b0 = 0;
      return;
    }
    g_unk00aca5b0 = (Unk5ff920Mtl *)NuMtlCreate3D(1);
    g_unk00aca5b0->flags40 &= 0xfffffcff;
    g_unk00aca5b0->flags40 &= 0xfffff3ff;
    g_unk00aca5b0->f70 = 1.0f;
    g_unk00aca5b0->flags40 &= 0xffff3fff;
    g_unk00aca5b0->flags40 &= 0xfffffff0;
    g_unk00aca5b0->flags40 = (g_unk00aca5b0->flags40 & 0xffffffdf) | 0x10;
    g_unk00aca5b0->flags40 &= 0xfffcffff;
    g_unk00aca5b0->s74 = (i16)id;
    NuMtlUpdate((numtl_s *)g_unk00aca5b0);
  }
}

struct Unk5ffa50Vtx {
  f32 pos[3];
  f32 nrm[3];
  u32 col;
  f32 u, v;
};

// GLOBAL: LEGOBATMAN 0x00962ab4
f32 g_unk00962ab4 = 0.01f;
// GLOBAL: LEGOBATMAN 0x00962b70
u32 g_unk00962b70 = 0xff505050;
// GLOBAL: LEGOBATMAN 0x00aca634
f32 g_unk00aca634;

i32 NuRndrTriStrip3dClip(void *vertices, i32 count, void *matrix,
                         void *material);

// FUNCTION: LEGOBATMAN 0x005ffa50
void FUN_005ffa50(nuvec_s *start, nuvec_s *end, f32 scale, void *mtl, f32 t,
                  f32 g, f32 spacing, f32 width) {
  f32 m[16];
  nuvec_s d;
  u16 ax, az;
  Unk5ffa50Vtx vtx[10];

  g_unk00aca634 = g_unk00962ab4 * 4.0;
  g_unk00962b70 = 0xff505050;
  if (mtl == 0) {
    mtl = g_unk00aca5b0;
  }
  if (start == 0 || end == 0) {
    return;
  }
  scale = 0.0 > (1.0f < scale ? 1.0f : scale) ? 0.0f
                                              : (1.0f < scale ? 1.0f : scale);
  d.x = end->x - start->x;
  d.y = end->y - start->y;
  d.z = end->z - start->z;
  f32 len = NuVecMag(&d) * scale;
  f32 h = len / g_unk00aca634;
  f32 nk = -g_unk00962ab4;
  u32 col = g_unk00962b70;

  // Square tube: four faces, corner normals on the diagonals, v = 0..4.
#define UNK5FFA50_VTX(I, PX, PY, PZ, NX, NZ, TU, TV)                           \
  vtx[I].pos[0] = PX;                                                          \
  vtx[I].pos[1] = PY;                                                          \
  vtx[I].pos[2] = PZ;                                                          \
  vtx[I].nrm[0] = NX;                                                          \
  vtx[I].nrm[1] = 0.0f;                                                        \
  vtx[I].nrm[2] = NZ;                                                          \
  vtx[I].u = TU;                                                               \
  vtx[I].v = TV;                                                               \
  vtx[I].col = col;
#define K g_unk00962ab4
#define N 0.7071068f
  UNK5FFA50_VTX(0, nk, 0.0f, K, -N, N, 0.0f, 0.0f)
  UNK5FFA50_VTX(1, nk, len, K, -N, N, h, 0.0f)
  UNK5FFA50_VTX(2, K, 0.0f, K, N, N, 0.0f, 1.0f)
  UNK5FFA50_VTX(3, K, len, K, N, N, h, 1.0f)
  UNK5FFA50_VTX(4, K, 0.0f, nk, N, -N, 0.0f, 2.0f)
  UNK5FFA50_VTX(5, K, len, nk, N, -N, h, 2.0f)
  UNK5FFA50_VTX(6, nk, 0.0f, nk, -N, -N, 0.0f, 3.0f)
  UNK5FFA50_VTX(7, nk, len, nk, -N, -N, h, 3.0f)
  UNK5FFA50_VTX(8, nk, 0.0f, K, -N, N, 0.0f, 4.0f)
  UNK5FFA50_VTX(9, nk, len, K, -N, N, h, 4.0f)
#undef N
#undef K
#undef UNK5FFA50_VTX
  FindAnglesZX(&d, &ax, &az);
  NuMtxSetRotationZInline(m, az);
  NuMtxRotateXInline(m, ax);
  NuMtxTranslate((numtx_s *)m, start);
  NuRndrTriStrip3dClip(vtx, 10, m, mtl);
}

struct CableTargetView;
extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;
// GLOBAL: LEGOBATMAN 0x00960560
extern i32 g_unk00960560;

// FUNCTION: LEGOBATMAN 0x005ffe80
void FUN_005ffe80() {
  Unk5ffa50Vtx vtx[3];
  GameObject_s *obj = (GameObject_s *)Obj;

  for (i32 i = 0; i < HIGHGAMEOBJECT; ++i, ++obj) {
    if (g_unk0096055c != -1 && obj->b9db == g_unk0096055c) {
      if (obj->b9df == 0) {
        FUN_005fead0((Unk5fead0Obj *)obj, (nuvec_s *)vtx[0].pos);
        vtx[0].col = 0xffffffff;
        *(nuvec_s *)vtx[1].pos = ((ZIPUP *)obj->techno)->hook_position;
        if (obj->f98c < (f64)0.2f) {
          f32 fraction = (f32)(obj->f98c / (f64)0.2f);
          vtx[1].pos[0] =
              (vtx[1].pos[0] - vtx[0].pos[0]) * fraction + vtx[0].pos[0];
          vtx[1].pos[1] =
              (vtx[1].pos[1] - vtx[0].pos[1]) * fraction + vtx[0].pos[1];
          vtx[1].pos[2] =
              (vtx[1].pos[2] - vtx[0].pos[2]) * fraction + vtx[0].pos[2];
        }
        vtx[1].col = 0xff808080;
        FUN_005ffa50((nuvec_s *)vtx[0].pos, (nuvec_s *)vtx[1].pos, 1.0f,
                     g_unk00aca5b0, obj->f98c, 0.2f, 3.5f, 1.0f);
      }
    } else if (g_unk00960560 != -1 && obj->b9db == g_unk00960560) {
      vtx[0].col = 0xffffffff;
      vtx[1].col = 0xff808080;
      *(nuvec_s *)vtx[1].pos = *(nuvec_s *)((char *)obj + 0x94c);
      FUN_005fead0((Unk5fead0Obj *)obj, (nuvec_s *)vtx[0].pos);
      FUN_005ffa50((nuvec_s *)vtx[0].pos, (nuvec_s *)vtx[1].pos, 1.0f,
                   g_unk00aca5b0, obj->f98c, 0.2f, 3.5f, 1.0f);
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00962a74
ZIPUPSTATE g_unk00962a74 = {0xffff,
                            0xffff,
                            0xffff,
                            0xffff,
                            0xffff,
                            0xffff,
                            {0.0f, -0.1143f, -0.0859f},
                            0.0f,
                            0.0f,
                            1.9236159f,
                            0.251503f,
                            0.9229f,
                            0.84f,
                            {1},
                            -1};
// GLOBAL: LEGOBATMAN 0x00962aac
ZIPUPSTATE *ZipUp_State = &g_unk00962a74;
