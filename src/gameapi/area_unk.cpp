// gameapi/area_unk.cpp: placed by tools/new.py; file name unproven.

#include "area_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "bolt_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "playeritems_unk.h"
#include "timer_unk.h"
#include <stdio.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005f6d00
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005f6da0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005f6db0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

typedef struct nugscn_s NUGSCN;

void NuGScnRemove(nugscn_s *scene);
i32 Customiser_GetUnk00acacf4(void);
void CustomiserFlushMaterials(i32 a);
void FUN_00612c20(struct CustOwner00612c20 *owner);
void IconScenes_Dump(void);
void CharScenes_AreaDump(void);
void APIDumpCharacterModels(i32 mode);
void Particles_DumpAreaPage(void);

#include "../batman/leveldata_unk.h"
#include "timer_unk.h"

struct Unk_LastAData;
struct Unk4a6580Area;
// GLOBAL: LEGOBATMAN 0x00aca558
extern Unk_LastAData *LastAData;
// GLOBAL: LEGOBATMAN 0x00aca564
extern Unk4a6580Area *g_unk00aca564;
// GLOBAL: LEGOBATMAN 0x00aca894
extern LEVELDATA *LDataList;

struct PART_s {
  u32 pad0[0x100 / 4];
  f32 f100; // 0x100
  u8 pad104[0x21a - 0x104];
  u8 b21a; // 0x21a
  u8 pad21b[0x22c - 0x21b];
  f32 f22c;
};

struct nupad_s;

struct AreaCharInfoView {
  u8 pad000[0x13c];
  u32 flags13c; // 0x13c
  u8 pad140[0x236 - 0x140];
  i8 b236; // 0x236
};
struct AreaCharDataView {
  u8 pad00[4];
  u32 model_flags; // 0x04
  u8 pad08[0x24 - 8];
  AreaCharInfoView *p24; // 0x24
};
struct AreaPadView {
  nupad_s *pad0;
};
struct AreaDeflectView {
  u8 pad00[0x14];
  u8 b14; // 0x14
};

struct GameObject_s { // size 0x1648
  u8 pad000[0x54];
  AreaCharDataView *p54; // 0x54
  u8 pad058[0x80 - 0x58];
  nuvec_s v80; // 0x80
  u8 pad08c[0x178 - 0x8c];
  nuvec_s collision_min; // 0x178
  nuvec_s collision_max; // 0x184
  u8 pad190[0x1dc - 0x190];
  f32 radius; // 0x1dc
  f32 height; // 0x1e0
  u8 pad1e4[4];
  unsigned __int64 collide_mask; // 0x1e8
  u8 pad1f0[8];
  u32 flags1f8; // 0x1f8
  union {
    u32 flags1fc; // 0x1fc
    u8 b1fc;
  };
  f32 f200; // 0x200
  u8 pad204[4];
  f32 f208; // 0x208
  u8 pad20c[0x24c - 0x20c];
  char b24c; // 0x24c
  u8 pad24d[0x257 - 0x24d];
  u8 b257; // 0x257
  u8 pad258[0x9db - 0x258];
  i8 b9db; // 0x9db
  u8 pad9dc[0x112c - 0x9dc];
  AreaPadView *p112c; // 0x112c
  u8 pad1130[0x1144 - 0x1130];
  AreaDeflectView *p1144; // 0x1144
  u8 pad1148[0x11cc - 0x1148];
  f32 f11cc; // 0x11cc
  u8 pad11d0[0x1321 - 0x11d0];
  u8 shield_hitpoints; // 0x1321
  u8 pad1322[0x140c - 0x1322];
  u32 flags140c; // 0x140c
  u32 flags1410; // 0x1410
  u8 pad1414[0x142c - 0x1414];
  u32 invulnerable_except; // 0x142c
  u8 pad1430[0x1534 - 0x1430];
  f32 f1534; // 0x1534
  u8 pad1538[0x154c - 0x1538];
  f32 flicker_time; // 0x154c
  u8 pad1550[0x15c7 - 0x1550];
  i8 current_hp; // 0x15c7
  u8 pad15c8[0x1648 - 0x15c8];
};

extern EXPLOSION Explosion[8];
// GLOBAL: LEGOBATMAN 0x00aca1d8
extern i32 i_explosion;

i32 ObjHitObj_Flags(GameObject_s *object);

#include <string.h>

struct AreaLevelLoad {
  i16 level;  // 0x0
  i16 first;  // 0x2
  i16 second; // 0x4
  u8 story : 1;
  u8 freeplay : 1;
};
// TCS layout, from saga-pc legoapi/characters/core/characters.h
typedef struct apicharactermodellist_s { // size 0x4
  i16 model_id;                          // 0x0
  i16 count;                             // 0x2
} APICHARACTERMODELLIST;

// GLOBAL: LEGOBATMAN 0x00962244
static f32 g_unk00962244 = 2.0f;
// GLOBAL: LEGOBATMAN 0x009622f4
i32 g_unk009622f4 = -1;
// GLOBAL: LEGOBATMAN 0x009622f8
i32 g_unk009622f8 = -1;
// GLOBAL: LEGOBATMAN 0x00aca34c
i32 g_unk00aca34c = 0;
// GLOBAL: LEGOBATMAN 0x00aca350
APICHARACTERMODELLIST_s Area_FreePlayModelList[49] = {0};
// GLOBAL: LEGOBATMAN 0x00aca414
i32 Area_FreePlayModelCount = 0;
// GLOBAL: LEGOBATMAN 0x00aca418
i32 g_unk00aca418 = 0;
// GLOBAL: LEGOBATMAN 0x00aca41c
i32 g_unk00aca41c = 0;
// GLOBAL: LEGOBATMAN 0x00aca420
i32 g_unk00aca420 = 0;
// GLOBAL: LEGOBATMAN 0x00aca424
i32 g_unk00aca424 = 0;
// GLOBAL: LEGOBATMAN 0x00aca428
i32 g_unk00aca428 = 0;
// GLOBAL: LEGOBATMAN 0x00aca42c
i32 g_unk00aca42c = 0;
// GLOBAL: LEGOBATMAN 0x00aca430
i32 g_unk00aca430 = 0;
// GLOBAL: LEGOBATMAN 0x00aca434
i32 g_unk00aca434 = 0;
// GLOBAL: LEGOBATMAN 0x00aca438
i32 g_unk00aca438 = 0;
// GLOBAL: LEGOBATMAN 0x00aca43c
i32 g_unk00aca43c = 0;
// GLOBAL: LEGOBATMAN 0x00aca440
i32 Arcade_PlayerKills[2] = {0};
// GLOBAL: LEGOBATMAN 0x00aca448
i32 g_unk00aca448[2] = {0};
// GLOBAL: LEGOBATMAN 0x00aca450
u32 g_itemMask = 0;
// GLOBAL: LEGOBATMAN 0x00aca454
i32 g_unk00aca454 = 0;
// GLOBAL: LEGOBATMAN 0x00aca458
i32 g_unk00aca458 = 0;
// GLOBAL: LEGOBATMAN 0x00aca45c
APICHARACTERMODELLIST_s Area_PlayerModelList[9] = {0};
// GLOBAL: LEGOBATMAN 0x00aca480
i32 LevelLoadCount = 0;
// GLOBAL: LEGOBATMAN 0x00aca484
i32 Area_MissionModelCount = 0;
// GLOBAL: LEGOBATMAN 0x00aca488
i32 Area_StoryModelCount = 0;
// GLOBAL: LEGOBATMAN 0x00aca490
APICHARACTERMODELLIST_s Area_MissionModelList[49] = {0};
struct AREADATA_s;
// GLOBAL: LEGOBATMAN 0x00aca554
AREADATA_s *ADataList = 0;
// GLOBAL: LEGOBATMAN 0x00aca558
Unk_LastAData *LastAData = 0;
// GLOBAL: LEGOBATMAN 0x00aca560
i32 AREACOUNT = 0;
// GLOBAL: LEGOBATMAN 0x00aca564
Unk4a6580Area *g_unk00aca564 = 0;
// GLOBAL: LEGOBATMAN 0x00aca568
AREADATA *g_unk00aca568 = 0;
// GLOBAL: LEGOBATMAN 0x00aca56c
char *g_unkaca56c = 0;
// GLOBAL: LEGOBATMAN 0x00aca570
i32 g_unk00aca570 = 0;
// GLOBAL: LEGOBATMAN 0x00aca574
i32 VehicleArea = 0;
// GLOBAL: LEGOBATMAN 0x00aca578
i32 BonusArea = 0;
// GLOBAL: LEGOBATMAN 0x00aca57c
i32 g_unk00aca57c = 0;
// GLOBAL: LEGOBATMAN 0x00aca580
i32 g_unk00aca580 = 0;
// GLOBAL: LEGOBATMAN 0x00aca584
i32 g_unk00aca584 = 0;
// GLOBAL: LEGOBATMAN 0x00aca588
i32 g_unk00aca588 = 0;
// GLOBAL: LEGOBATMAN 0x00aca58c
i32 g_unk00aca58c = 0;
// GLOBAL: LEGOBATMAN 0x00aca590
i32 g_unk00aca590 = 0;

// from saga-pc legoapi/explosions.cpp
// FUNCTION: LEGOBATMAN 0x005f6dd0
void ResetExplosions(void) {
  memset(Explosion, 0, sizeof(Explosion));
  i_explosion = 0;
}

// FUNCTION: LEGOBATMAN 0x005f6df0
EXPLOSION *AddExplosion(nuvec_s *position, float radius, float strength,
                        GameObject_s *object, i32 effect, i32 flags, i32 b) {
  EXPLOSION *explosion = &Explosion[i_explosion];
  explosion->position = *position;
  explosion->field_0x18 = radius;
  explosion->field_0x1c = 0;
  explosion->field_0x20 = strength;
  explosion->object = object;
  explosion->field_0x00 = 0;
  explosion->field_0x04 = 0;
  explosion->field_0x2c = qrand();
  explosion->field_0x2e = effect;
  explosion->field_0x24 = flags;
  explosion->field_0x28 = ObjHitObj_Flags(object);
  explosion->field_0x34 = b;
  explosion->field_0x30 = 0;
  explosion->field_0x32 = 1;
  explosion->field_0x33 = 0xff;
  if (++i_explosion == 8) {
    i_explosion = 0;
  }
  return explosion;
}

struct WORLDINFO_s {
  u8 pad0[0x80];
  char config_file[0x84]; // 0x80
  variptr_u giz_buffer;   // 0x104
  variptr_u giz_end;      // 0x108
  u8 pad10c[0x12c - 0x10c];
  LEVELDATA *current_level; // 0x12c
  u8 pad130[0x13c - 0x130];
  void *part_debris_sys; // 0x13c
  void *current_gscn;    // 0x140
  u8 pad144[0x2adc - 0x144];
  i32 page_pp;   // 0x2adc
  i32 page_part; // 0x2ae0
};

// GLOBAL: LEGOBATMAN 0x00aca1dc
i32 part_debris_count = 0;
// GLOBAL: LEGOBATMAN 0x00aca1e0
char **PDebNameList = 0;

void edpartSetParticlePage(i32 page);
i32 NuFileExists(char *name);
struct NUGSCN_s;
i32 edpartLoadPage(char *path, i8 a, NUGSCN_s *scene);
PARTDEBRISSYS *InitPartDebris(variptr_u *buf, variptr_u *end, i32 capacity,
                              i32 named_count, char **names, i32 page);

// FUNCTION: LEGOBATMAN 0x005f6ea0
void Unk_005f6ea0(void) {}

struct Unk5f6eb0Player {
  void *pad;
};
struct Unk5f6eb0Inner {
  char pad0[0x112c];
  Unk5f6eb0Player *player;
};
struct Unk5f6eb0Obj {
  char pad0[8];
  Unk5f6eb0Inner *inner;
  char pad0c[0x24 - 0xc];
  u32 flags;
};
void NewBuzz(nupad_s *pad, f32 duration, i32 frames);
void NewRumbleAllPlayers(f32 a, f32 b, i32 c, i32 d);
void GameCam_HitJudder(void);

// FUNCTION: LEGOBATMAN 0x005f6eb0
static void FUN_005f6eb0(Unk5f6eb0Obj *o) {
  if (o->flags & 0x40) {
    NewRumbleAllPlayers(0.5f, 0.1f, 0, 0);
    GameCam_HitJudder();
  } else if (o->inner != 0) {
    NewBuzz((nupad_s *)o->inner->player->pad, 0.1f, 0);
  }
}

extern f32 FRAMETIME;

// GLOBAL: LEGOBATMAN 0x0094176c
extern CHARCONTEXTINFO_s *CInfo;
// GLOBAL: LEGOBATMAN 0x00ab3648
extern i32 HIGHGAMEOBJECT;
// GLOBAL: LEGOBATMAN 0x00ab364c
extern GameObject_s *Obj;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];
// GLOBAL: LEGOBATMAN 0x00ad1178
extern i32 Arcade;

struct APIDEBRISSYS_s;
struct BoltTypeKw_s;
struct BTWorld_s;
BoltTypeKw_s *BoltType_FindByID(i32 id, BTWorld_s *world);
extern WORLDINFO_s *WORLD;
struct BoltObj_s;
struct BOLT_s;
typedef struct bolt_s BOLT;
struct BoltPart_s;

i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
i32 AddGameDebrisRot(APIDEBRISSYS_s *system, i32 type, nuvec_s *position,
                     i32 count, u16 z_rotation, u16 y_rotation);
void NewRumble(nupad_s *pad, float strength, i32);
i32 SphereSphereOverlapScaleY(nuvec_s *position_a, float radius_a,
                              float y_radius_a, nuvec_s *position_b,
                              float radius_b, float y_radius_b);
extern "C" f32 NuFsqrt(f32 f);
i32 qrand(void);
i32 Arcade_GetMode(u32 *flags);
void Arcade_PlayerKilled(i32 player_index, i32 extra);
void Arcade_AIKilled(i32 p);
void ObjHitShield(GameObject_s *attacker, GameObject_s *target, i32 damage,
                  BOLT_s *bolt);
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage,
              i32 flags, i32 probe, i32 context);
struct Obj005dfb50;
i32 CannotKill(Obj005dfb50 *obj);
i32 Player_HasInvincibility(GameObject_s *object);
i32 GizmoBlowUp_Hit(GameObject_s *obj, nuvec_s *points, i32 count, f32 radius,
                    nuvec_s *minimum, nuvec_s *maximum, bolt_s *bolt_ptr,
                    i32 as_bolt, u8 *hit_flags);
BoltPart_s *Bolt_HitParts(BOLT *bolt, nuvec_s *points, nuvec_s *minimum,
                          nuvec_s *maximum, f32 radius, i32 reason);

// FUNCTION: LEGOBATMAN 0x005f6f10
void UpdateExplosion_Generic(EXPLOSION *explosion) {
  f32 progress;
  f32 radius;
  f32 inverse;
  f64 vertical_offset;
  f32 squared;
  f32 normalized;
  u16 angle;
  u32 hit_flags;
  i32 i;
  i32 count;
  i32 hit_character = 0;
  i32 damage;
  i32 vulnerable;
  u32 hit_type;
  nuvec_s position;
  nuvec_s maximum;
  nuvec_s minimum;
  nuvec_s points[3];
  GameObject_s *target;
  GameObject_s *object;
  GameObject_s *source;
  BOLT bolt;
  f32 x;
  f32 z;
  progress = explosion->field_0x1c / explosion->field_0x20;
  radius = explosion->field_0x18 * progress;
  angle = explosion->field_0x2c;
  if ((explosion->field_0x24 & 0x10) != 0) {
    vertical_offset = (f64)progress * (f64)0.1f;
    for (i = 0; i < 5; ++i) {
      count = ParticlesPerSecond(40.0f, FRAMETIME);
      f32 centre_x = explosion->position.x;
      f32 centre_y = explosion->position.y;
      f32 centre_z = explosion->position.z;
      f64 rim_x = radius * NuSinApprox(angle) + centre_x;
      f64 rim_z = radius * NuCosApprox(angle);
      rim_z += centre_z;
      position.x = rim_x;
      position.y = vertical_offset + centre_y;
      position.z = rim_z;
      AddGameDebrisRot(*(APIDEBRISSYS_s **)((u8 *)WORLD + 0x138),
                       (i16)explosion->field_0x2e, &position, count, 0, 0);
      angle += 0x3333;
    }
  }
  minimum.x = explosion->position.x - radius;
  minimum.z = explosion->position.z - radius;
  maximum.x = radius + explosion->position.x;
  maximum.z = radius + explosion->position.z;
  minimum.y = explosion->position.y - radius;
  maximum.y = radius + explosion->position.y;
  if ((explosion->field_0x24 & 0x100) == 0) {
    target = Obj;
    for (i = 0; i < HIGHGAMEOBJECT; ++i, ++target) {
      object = target;
      if ((object->flags1fc & 1) == 0 || (object->flags1fc & 0x1000) == 0 ||
          object->b257 != 0) {
        continue;
      }
      if ((CInfo[target->b9db].flags & 0x8000) != 0 ||
          (CInfo[target->b9db].flags & 0x20000000) != 0) {
        continue;
      }
      if ((object->p54->p24->flags13c & 0x8000) != 0) {
        continue;
      }
      if ((explosion->field_0x24 & 0x80) != 0 &&
          (object->p54->model_flags & 0x10) != 0) {
        continue;
      }
      if ((explosion->field_0x24 & 0x4000) != 0 && object->b24c != -1) {
        continue;
      }
      if ((explosion->field_0x24 & 0x20000) != 0 &&
          object->p54->p24->b236 >= 0 &&
          object->p54->p24->b236 == (i8)explosion->field_0x34 &&
          (object->p1144 == 0 || (object->p1144->b14 & 4) != 0)) {
        continue;
      }
      if ((explosion->field_0x24 & 8) == 0 &&
          ((object->collide_mask & explosion->hit_mask) != 0 ||
           explosion->object == target)) {
        continue;
      }
      if (object->collision_min.x > maximum.x ||
          object->collision_max.x < minimum.x ||
          object->collision_min.y > maximum.y ||
          object->collision_max.y < minimum.y ||
          object->collision_min.z > maximum.z ||
          object->collision_max.z < minimum.z) {
        continue;
      }
      if (!SphereSphereOverlapScaleY(&object->v80, object->radius,
                                     object->height, &explosion->position,
                                     radius, radius)) {
        continue;
      }
      if ((explosion->field_0x24 & 8) != 0) {
        x = object->v80.x - explosion->position.x;
        z = object->v80.z - explosion->position.z;
        if (x == 0.0f && z == 0.0f) {
          x = qrand() * (1.0f / 65535.0f) - 0.5;
          z = qrand() * (1.0f / 65535.0f) - 0.5;
        }
        squared = x * x + z * z;
        inverse = 1.0f / NuFsqrt(squared);
        normalized = x * inverse;
        object->f200 = normalized * g_unk00962244;
        normalized = (f32)(z * inverse);
        object->f208 = normalized * g_unk00962244;
      }
      if (hit_character || (explosion->field_0x24 & 1) == 0) {
        continue;
      }
      if ((object->collide_mask & explosion->hit_mask) != 0 ||
          target == explosion->object || target->f1534 > 0.0f ||
          ((target->flags1410 & 0x4000000) != 0 &&
           (target->invulnerable_except & 0x200) == 0)) {
        continue;
      }
      if (object->b24c != -1 && !(target->flicker_time <= 0.0f) &&
          (explosion->field_0x24 & 0x2000) == 0) {
        continue;
      }
      if (explosion->object != 0 &&
          (Arcade_GetMode(0) != 0 || (explosion->field_0x24 & 0x10010) == 0) &&
          (object->b24c != -1 || explosion->object->b24c == -1) &&
          (object->b24c == -1 ||
           (explosion->object->b24c != -1 && target->f11cc != 1.0f)) &&
          ((explosion->object->flags1f8 ^ object->flags1f8) & 1) == 0) {
        continue;
      }
      explosion->hit_mask |= object->collide_mask;
      vulnerable = 1;
      if ((f64)target->f11cc >= (f64)0.99f) {
        ObjHitShield(explosion->object, target, target->shield_hitpoints, 0);
        if ((explosion->field_0x24 & 0x20) == 0) {
          vulnerable = 0;
        }
      }
      if (vulnerable && !CannotKill((Obj005dfb50 *)target)) {
        if ((object->b1fc & 0x80) != 0 && Player_HasInvincibility(target)) {
          damage = 0;
        } else if ((explosion->field_0x24 & 0x800) != 0 &&
                   (target->flags140c & 0x80000000) == 0) {
          damage = -1;
        } else if ((explosion->field_0x24 & 0x20) != 0 &&
                   (target->flags140c & 0x80000000) == 0 &&
                   target->current_hp > 0) {
          damage = -1;
        } else {
          damage = explosion->field_0x32;
        }
        source = explosion->object;
        if (source == 0) {
          if (explosion->field_0x33 == 0) {
            source = Player[0];
          } else if (explosion->field_0x33 == 1) {
            source = Player[1];
          }
        }
        hit_flags = explosion->field_0x28 | 0x200;
        if (source != 0) {
          hit_flags |= ObjHitObj_Flags(source);
        }
        if ((explosion->field_0x24 & 0x200) != 0) {
          hit_flags |= 0x4000;
        }
        if (ObjHitObj(source, target, damage, hit_flags, 0, 1) == 2) {
          if (source != 0) {
            NewRumble(source->p112c->pad0, 0.5f, 0);
          }
          ++explosion->field_0x30;
          if ((explosion->field_0x24 & 0x200) != 0 &&
              (explosion->field_0x33 == 0 || explosion->field_0x33 == 1) &&
              Arcade != 0) {
            if (object->b24c == 0 || object->b24c == 1) {
              Arcade_PlayerKilled(object->b24c == 0, 0);
            } else if (object->b24c == -1) {
              Arcade_AIKilled((i8)explosion->field_0x33);
            }
          }
        }
        FUN_005f6eb0((Unk5f6eb0Obj *)explosion);
      }
      hit_character = 1;
    }
  }
  if (!hit_character && (explosion->field_0x24 & 2) != 0) {
    if ((explosion->field_0x24 & 0x10) != 0) {
      hit_type = 3;
    } else if ((explosion->field_0x24 & 0x100) != 0) {
      hit_type = 7;
    } else if ((explosion->field_0x24 & 0x200) != 0) {
      hit_type = 8;
    } else {
      hit_type = (explosion->field_0x24 & 0x8000) != 0 ? 9 : 2;
    }
    if (GizmoBlowUp_Hit((GameObject_s *)explosion->object, &explosion->position,
                        1, radius, &minimum, &maximum, 0, hit_type, 0)) {
      FUN_005f6eb0((Unk5f6eb0Obj *)explosion);
      return;
    }
  }
  if (!((explosion->field_0x24 & 0x100) == 0 &&
        (explosion->field_0x24 & 4) != 0)) {
    return;
  }
  bolt.owner = (BoltObj_s *)explosion->object;
  bolt.active = 0;
  bolt.flags = 0x200;
  points[1] = explosion->position;
  bolt.position = explosion->position;
  bolt.type_id = 1;
  bolt.type = BoltType_FindByID(1, (BTWorld_s *)WORLD);
  if (Bolt_HitParts(&bolt, points, &minimum, &maximum, radius, 0) != 0) {
    FUN_005f6eb0((Unk5f6eb0Obj *)explosion);
  }
}

struct ExplOwner5f7710 {
  char pad0[0x1fc];
  u32 flags_1fc;
};

// FUNCTION: LEGOBATMAN 0x005f7710
void UpdateExplosions(void) {
  i32 i;
  EXPLOSION *explosion = Explosion;
  f32 time;
  for (i = 0; i < 8; ++i, ++explosion) {
    if (explosion->field_0x1c < explosion->field_0x20) {
      time = FRAMETIME + explosion->field_0x1c;
      explosion->field_0x1c = time;
      if (explosion->field_0x1c >= explosion->field_0x20) {
        explosion->field_0x1c = explosion->field_0x20;
      } else {
        if (explosion->object != 0 &&
            (((ExplOwner5f7710 *)explosion->object)->flags_1fc & 1) == 0) {
          explosion->object = 0;
        }
        UpdateExplosion_Generic(explosion);
      }
    }
  }
}
