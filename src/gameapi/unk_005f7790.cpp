// gameapi/unk_005f7790.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include <stddef.h>
// TCS layout, from saga-pc legoapi/items/objects/objectsall.h

// TCS layout, from saga-pc legoapi/items/objects/objectsall.h

#include "../batman/leveldata_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "area_unk.h"
#include "bolt_unk.h"
#include "timer_unk.h"
#include <stdio.h>
#include <string.h>
// GLOBAL: LEGOBATMAN 0x009622fc
f32 g_unk009622fc = 10.0f;

// GLOBAL: LEGOBATMAN 0x00aca1dc
extern i32 part_debris_count;
// GLOBAL: LEGOBATMAN 0x00aca1e0
extern char **PDebNameList;
// GLOBAL: LEGOBATMAN 0x00aca1e4
extern f32 brickimpactwait;
// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 VehicleArea;

// FUNCTION: LEGOBATMAN 0x005f7790
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005f7830
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005f7840
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005f7790(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// from saga-pc legoapi/parts.c
// FUNCTION: LEGOBATMAN 0x005f7860
void InitPartTable(char **names) {
  i32 count = 0;
  part_debris_count = count;
  PDebNameList = names;
  if (names != NULL && *names != NULL) {
    while (*names != NULL) {
      names++;
      count++;
    }
    part_debris_count = count;
  }
}

struct Unk005f78a0PartType_s {
  char name[0xb0];
  i8 flag;
  u8 pad[0x198 - 0xb1];
};
struct PARTTYPE_s;
// GLOBAL: LEGOBATMAN 0x00a295b0
extern PARTTYPE_s part_types[128];
i32 PARTLookupTypePageOnly(char *name, i32 page);

// FUNCTION: LEGOBATMAN 0x005f78a0
PARTDEBRISSYS *InitPartDebris(variptr_u *buf, variptr_u *end, i32 capacity,
                              i32 named_count, char **names, i32 page) {
  PARTDEBRISSYS *system;
  i32 i;
  i32 type;
  system = (PARTDEBRISSYS *)((buf->addr + 15) & ~(u32)15);
  buf->addr = ((buf->addr + 15) & ~(u32)15) + sizeof(PARTDEBRISSYS);
  if (system != NULL) {
    memset(system, 0, sizeof(*system));
    system->capacity = capacity;
    system->named_count = named_count;
    system->entries = (PARTDEBRISENTRY *)((buf->addr + 15) & ~(u32)15);
    buf->addr =
        ((buf->addr + 15) & ~(u32)15) + capacity * sizeof(PARTDEBRISENTRY);
    if (system->entries != NULL) {
      memset(system->entries, -1, capacity * sizeof(PARTDEBRISENTRY));
      i = 0;
      if (names != NULL) {
        for (; i < system->named_count; ++i) {
          NuStrCpy(system->entries[i].name, names[i]);
          system->entries[i].id = -1;
          system->entries[i].id =
              PARTLookupTypePageOnly(system->entries[i].name, page);
        }
      }
      for (type = 0; i < system->capacity && type < 128; ++type) {
        system->entries[i].id = -1;
        if (((Unk005f78a0PartType_s *)part_types)[type].flag > 0) {
          NuStrCpy(system->entries[i].name,
                   ((Unk005f78a0PartType_s *)part_types)[type].name);
          system->entries[i].id =
              PARTLookupTypePageOnly(system->entries[i].name, page);
          ++i;
        }
      }
      for (; i < system->capacity; ++i) {
        system->entries[i].id = -1;
      }
      return system;
    }
  }
  return NULL;
}

// from saga-pc legoapi/parts.c
// FUNCTION: LEGOBATMAN 0x005f7a00
i32 FindPartDebris(PARTDEBRISSYS *system, char *name) {
  i32 index;
  if (system != NULL) {
    for (index = system->named_count; index < system->capacity; ++index) {
      if (NuStrICmp(name, system->entries[index].name) == 0) {
        return system->entries[index].id;
      }
    }
  }
  return -1;
}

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

void edpartSetParticlePage(i32 page);
i32 NuFileExists(char *name);
struct NUGSCN_s;
i32 edpartLoadPage(char *path, i8 a, NUGSCN_s *scene);

extern f32 FRAMETIME;
struct BTWorld_s;
BoltTypeKw_s *BoltType_FindByID(i32 id, BTWorld_s *world);
extern WORLDINFO_s *WORLD;
// GLOBAL: LEGOBATMAN 0x009623a0
static i32 g_unk009623a0 = 30;

// FUNCTION: LEGOBATMAN 0x005f7a60
void LoadPartFile(WORLDINFO_s *world) {
  char path[256];
  world->page_part = -1;
  edpartSetParticlePage(world->page_pp);

  if ((world->current_level->flags & 0xe0) == 0) {
    sprintf(path, "%s.par", world->config_file);
    if (NuFileExists(path) > 0) {
      world->page_part =
          edpartLoadPage(path, 1, (NUGSCN_s *)world->current_gscn);
    }
    world->part_debris_sys =
        InitPartDebris(&world->giz_buffer, &world->giz_end, 0x40,
                       part_debris_count, PDebNameList, world->page_part);
  }
}

// TCS layout, from saga-pc legoapi/items/objects/objectsall.h

// TCS layout, from saga-pc legoapi/items/objects/objectsall.h

i32 AddFiniteShotPART(i32 effect, nuvec_s *position, i32 count);

void edpartStartPage(char page);

struct Unk005f7b30View {
  char pad0[0x2ae0];
  i32 page;
};

// FUNCTION: LEGOBATMAN 0x005f7b30
void FUN_005f7b30(Unk005f7b30View *a) {
  if (a->page != -1) {
    edpartStartPage((char)a->page);
  }
}

void edpartStopPage(char page);

// FUNCTION: LEGOBATMAN 0x005f7b50
void FUN_005f7b50(Unk005f7b30View *a) {
  if (a->page != -1) {
    edpartStopPage((char)a->page);
  }
}

// from saga-pc legoapi/parts.c
// FUNCTION: LEGOBATMAN 0x005f7b70
void AddPartDebris(PARTDEBRISSYS *sys, i32 index, NUVEC *position) {
  i32 effect;

  if (sys == NULL || index < 0 || index >= part_debris_count) {
    return;
  }
  effect = sys->entries[index].id;
  if (effect == -1) {
    return;
  }
  AddFiniteShotPART(effect, position, 1);
}

extern nuvec_s g_unk009c59e4;
// GLOBAL: LEGOBATMAN 0x00aca1e4
extern f32 brickimpactwait;
void KillPart(PART_s *part, i32 reason);
void GameAudio_PlaySfxAndSetVolume(i32 sfx, nuvec_s *position, f32 volume);
i32 FUN_0073c990(f32 v);

// FUNCTION: LEGOBATMAN 0x005f7bb0
void PartImpact_Brick(PART_s *part) {
  f32 t = NuVecMagSqr(&g_unk009c59e4);
  nuvec_s *v80;
  if (t > 0.0f) {
    part->f22c = part->f22c + 1.0;
    if (g_unk009622fc < part->f22c)
      KillPart(part, 0);
  }
  v80 = (nuvec_s *)((char *)part + 0x80);
  if (NuVecMagSqr(v80) < t)
    NuVecAdd(v80, &g_unk009c59e4, v80);
  if (brickimpactwait <= 0.0f) {
    f32 m = NuVecMag(v80);
    if (m > 0.0f) {
      if (m > 1.0f)
        m = 1.0f;
      GameAudio_PlaySfxAndSetVolume(
          0x50, (nuvec_s *)((char *)part + 0x30),
          NuSinApprox(0x4000 - (i32)((1.0f - m) * -16384.0)));
      brickimpactwait = 0.1f;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005f7cc0
void PartStop_Flickerer(PART_s *part) {
  part->f100 = 5.0f;
  if ((part->b21a & 1) != 0)
    part->f100 = 2.5f;
  else if ((part->b21a & 2) != 0)
    part->f100 = 10.0f;
}

struct nuhspecial_s;
i32 NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);
extern i32 MAXPARTS;

struct Part8380 {
  char pad0[0x30];
  nuvec_s position; // 0x30
  char pad3c[0x80 - 0x3c];
  nuvec_s velocity; // 0x80
  char pad8c[0xd4 - 0x8c];
  void *owner; // 0xd4
  char padd8[0x10c - 0xd8];
  u32 flags10c; // 0x10c
  char pad110[0x148 - 0x110];
  u8 flags148;
  char pad149[7];
  char special150[0x250 - 0x150];
};
extern PART_s *Part;

// FUNCTION: LEGOBATMAN 0x005f7d00
i32 PartDraw_Flickerer(PART_s *part) {
  i32 result = 1;
  if (part->f100 > 0.0f && GameTimer.update_count % 6 >= 3) {
    u8 b = part->b21a;
    if (b & 0x40) {
      if (((Part8380 *)part)->flags148 & 2) {
        result = 0;
      }
    } else {
      f32 limit = 2.0f;
      if (b & 1) {
        limit = 1.0f;
      } else if (b & 2) {
        limit = 4.0f;
      }
      if (part->f100 < limit) {
        result = 0;
      }
    }
  }
  return result;
}

i32 LineIntersectSphere(nuvec_s *origin, nuvec_s *direction, nuvec_s *center,
                        f32 radius_squared, f32 *distance_squared);

// FUNCTION: LEGOBATMAN 0x005f7d90
Part8380 *FUN_005f7d90(void *owner, nuvec_s *position, f32 radius, u32 flags,
                       f32 range) {
  f32 radius_squared = radius * radius;
  Part8380 *nearest = 0;
  Part8380 *part = (Part8380 *)Part;
  f32 nearest_distance = range > 0.0f ? range : 100.0f;
  f32 distance;
  i32 i;
  for (i = 0; i < MAXPARTS; ++i, ++part) {
    if ((part->flags148 & 1) == 0 || part->owner == owner ||
        (part->flags10c & flags) != flags) {
      continue;
    }
    if (range > 0.0f) {
      distance = NuVecDistSqr(&part->position, position, 0);
      if (distance < nearest_distance) {
        nearest_distance = distance;
        nearest = part;
      }
    } else {
      f32 speed = NuVecMag(&part->velocity);
      if (speed != 0.0f) {
        nuvec_s direction;
        f32 reciprocal = 1.0f / speed;
        f32 half_speed;
        f32 limit;
        NuVecScale(&direction, &part->velocity, reciprocal);
        half_speed = speed * 0.5;
        distance = NuVecDistSqr(&part->position, position, 0);
        limit = half_speed * half_speed;
        if (distance < limit &&
            LineIntersectSphere(&part->position, &direction, position,
                                radius_squared, 0)) {
          nearest_distance = distance;
          nearest = part;
        }
      }
    }
  }
  return nearest;
}

extern nuvec_s v010;
extern i16 temp_zrot;
extern u16 temp_xrot;
extern f32 AreaPickupScale;
extern f32 AreaPickupGravity;
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);

// FUNCTION: LEGOBATMAN 0x005f7f40
void MakePartVector(nuvec_s *out, nuvec_s *normal, f32 scale) {
  if (normal != 0) {
    i32 spread;
    u16 z_random;
    u16 x_random;
    FindAnglesZX(normal, 0, 0);
    *out = v010;
    spread = g_unk009623a0 * 2 + 1;
    z_random = (u16)(qrand() / (65535 / ((spread << 16) / 360) + 1) -
                     ((g_unk009623a0 << 16) / 360));
    x_random = (u16)(qrand() / (65535 / ((spread << 16) / 360) + 1) -
                     ((g_unk009623a0 << 16) / 360));
    NuVecRotateZ(out, out, (u16)(z_random + temp_zrot));
    NuVecRotateX(out, out, (u16)(x_random + temp_xrot));
    NuVecScale(out, out, scale);
  } else {
    f64 random = (f64)qrand() * (f64)(1.0f / 65535.0f);
    out->x = (f32)(random + random - 1.0);
    if (AreaPickupGravity == 0.0f) {
      out->y = 0.0f;
    } else {
      out->y = (f64)qrand() * (1.0f / 65535.0f) + 1.0;
    }
    random = (f64)qrand() * (f64)(1.0f / 65535.0f);
    out->z = (f32)(random + random - 1.0);
    NuVecScale(out, out, AreaPickupScale);
  }
}

extern nuvec_s v001;

struct BoltTypeTargetView {
  u8 pad0[0x58];
  u64 flags58; // 0x58
  u8 pad60[4];
  f32 near_dist;  // 0x64
  f32 mid_dist;   // 0x68
  u16 near_angle; // 0x6c
  u16 mid_angle;  // 0x6e
  u16 far_angle;  // 0x70
};

struct TargeterView {
  u8 pad0[0x1150];
  Part8380 *collision_target; // 0x1150
};

// FUNCTION: LEGOBATMAN 0x005f80c0
Part8380 *FUN_005f80c0(GameObject_s *object_, nuvec_s *position,
                       nuvec_s *direction, f32 radius, f32 range_squared,
                       i32 directional, i32 bolt_id) {
  TargeterView *object = (TargeterView *)object_;
  Part8380 *previous = 0;
  nuvec_s aim = *direction;
  nuvec_s delta;
  nuvec_s minimum;
  nuvec_s maximum;
  BoltTypeTargetView *bolt =
      (BoltTypeTargetView *)BoltType_FindByID(bolt_id, (BTWorld_s *)WORLD);
  Part8380 *part = (Part8380 *)Part;
  Part8380 *best = 0;
  f32 nearest_distance = range_squared;
  f32 distance;
  f32 dot;
  u16 angle;
  i32 i;
  minimum.x = position->x - radius;
  minimum.z = position->z - radius;
  maximum.x = position->x + radius;
  maximum.z = position->z + radius;
  if (directional != 0) {
    aim = *direction;
    if ((bolt->flags58 & 0x20000) != 0) {
      aim.y = 0.0f;
      NuVecNorm(&aim, &aim);
    }
  }
  for (i = 0; i < MAXPARTS; ++i, ++part) {
    if ((part->flags148 & 1) == 0 ||
        ((part->flags10c & 0x8000000) == 0 && (part->flags10c & 0xa) != 0xa)) {
      continue;
    }
    if (part->position.x < minimum.x || part->position.x > maximum.x ||
        part->position.z < minimum.z || part->position.z > maximum.z) {
      continue;
    }
    distance = NuVecDistSqr(&part->position, position, &delta);
    if (!(distance < range_squared)) {
      continue;
    }
    if (directional == 0) {
      NuVecRotateY(&aim, &v001,
                   NuAtan2D(part->position.x - position->x,
                            part->position.z - position->z));
    }
    if ((bolt->flags58 & 0x20000) != 0) {
      delta.y = 0.0f;
    }
    NuVecNorm(&delta, &delta);
    dot = NuVecDot(&delta, &aim);
    if (distance < bolt->near_dist && directional != 0) {
      angle = bolt->near_angle;
    } else if (bolt->mid_dist > distance) {
      angle = bolt->mid_angle;
    } else {
      angle = bolt->far_angle;
    }
    if (!(dot > NuCosApprox(angle)) || !(distance < nearest_distance)) {
      continue;
    }
    if (part == object->collision_target) {
      previous = part;
    } else {
      nearest_distance = distance;
      best = part;
    }
  }
  if (best == 0 && previous != 0) {
    best = previous;
  }
  return best;
}

// FUNCTION: LEGOBATMAN 0x005f8380
Part8380 *FindPartBySpecial(nuhspecial_s *special) {
  if (special == 0) {
    return 0;
  }
  Part8380 *p = (Part8380 *)Part;
  for (i32 i = 0; i < MAXPARTS; i++, p++) {
    if ((p->flags148 & 1) &&
        NuSpecialCompare((nuhspecial_s *)p->special150, special) != 0) {
      return p;
    }
  }
  return 0;
}

struct KpMtx {
  f32 m[16];
};
struct KpPartParams {
  KpMtx *matrix;            // 0x00
  u32 pad04;                // 0x04
  nuvec_s *velocity;        // 0x08
  u32 pad0c[2];             // 0x0c
  f32 f14;                  // 0x14
  f32 f18;                  // 0x18
  f32 gravity;              // 0x1c
  u32 pad20;                // 0x20
  void *special;            // 0x24
  u32 pad28;                // 0x28
  u32 flags;                // 0x2c
  u32 pad30[3];             // 0x30
  void (*impact)(PART_s *); // 0x3c
  u32 pad40[4];             // 0x40
  void (*stop)(PART_s *);   // 0x50
  u32 pad54;                // 0x54
  i32 (*draw)(PART_s *);    // 0x58
  u32 pad5c[(0x9c - 0x5c) / 4];
  f32 time_step;  // 0x9c
  u32 pada0;      // 0xa0
  void *lighting; // 0xa4
  u32 pada8[(0xd4 - 0xa8) / 4];
  u8 bd4; // 0xd4
  u8 padd5;
  u16 padd6;
};
struct KpGameChar {
  void *make_layer_list; // 0x00
  u32 pad04[(0xbc - 4) / 4];
  f32 fbc; // 0xbc
  u32 pad0c0[(0x144 - 0xc0) / 4];
  u32 flags144; // 0x144
  u32 pad148;
  u32 flags14c; // 0x14c
  u32 pad150[(0x164 - 0x150) / 4];
  i32 layer_mask_dead; // 0x164
};
struct KpCharData {
  u32 pad0;
  u32 model_flags; // 0x04
  u32 pad08[(0x24 - 8) / 4];
  KpGameChar *gc; // 0x24
};
struct KpRenderPart {
  u32 pad0;
  void **specials; // 0x04
  u32 pad8[3];
};
struct KpHierarchy {
  u32 pad0[0x168 / 4];
  i32 joint_count; // 0x168
  u32 pad16c[(0x194 - 0x16c) / 4];
  KpRenderPart *render_parts; // 0x194
};
struct KpModel {
  u32 pad0;
  KpHierarchy *hier; // 0x04
};
struct KpObj {
  u32 pad0[2];
  u32 packet[(0x50 - 8) / 4]; // 0x08
  KpModel *model;             // 0x50
  KpCharData *cd;             // 0x54
  u32 pad58[(0x68 - 0x58) / 4];
  f32 vx, vy, vz; // 0x68
  u32 pad74[(0xb8 - 0x74) / 4];
  KpMtx world; // 0xb8
  u32 pad0f8[(0x530 - 0xf8) / 4];
  u32 light_data[1]; // 0x530
  u32 pad534[(0x9d8 - 0x534) / 4];
  u16 pad9d8;
  u8 pad9da;
  i8 b9db; // 0x9db
  u32 pad9dc[(0x128c - 0x9dc) / 4];
  f32 rvx, rvy, rvz; // 0x128c
  u32 pad1298[(0x1584 - 0x1298) / 4];
  u32 layers1584; // 0x1584
};
// GLOBAL: LEGOBATMAN 0x00960574
extern i32 g_unk00960574;
// GLOBAL: LEGOBATMAN 0x0095ea64
extern i32 MakeLayerList;
struct AddPartParams;
// GLOBAL: LEGOBATMAN 0x0095e070
extern AddPartParams Default_ADDPART;
// GLOBAL: LEGOBATMAN 0x00ad05d8
extern char ZeroRTL[];
struct Unk4269a0Obj;
struct CHARACTER_MODEL_LAYERS;
struct ANIMPACKET_s;
struct numtx_s;
void SetKillPartMom(nuvec_s *momentum);
u32 FUN_004269a0(u32 bits, Unk4269a0Obj *obj);
void EvalModelAnim(CHARACTER_MODEL_LAYERS *model, ANIMPACKET_s *packet,
                   numtx_s *world_matrix, numtx_s *joint_matrices,
                   void ***dwa_output, nuvec_s *locator_positions,
                   numtx_s *locator_matrices, u32 layer_mask);
void NuMtxMul(numtx_s *out, numtx_s *a, numtx_s *b);
PART_s *AddPart(AddPartParams *params);
u64 Cheats_CheckFlags(u64 flags);

// FUNCTION: LEGOBATMAN 0x005f83e0
void FUN_005f83e0(KpObj *obj, i32 animation, i32 excluded, i32 mode,
                  f32 vertical_scale, i32 use_reset_velocity, u16 *angle,
                  f32 amp, u8 arg28) {
  u32 layers;
  nuvec_s momentum;
  KpPartParams params;
  KpMtx matrix;
  KpMtx joints[64];
  i16 render_indices[32];
  i32 count;
  i32 k;
  KpGameChar *gc = obj->cd->gc;
  if (!(gc->flags144 & 0x40010000)) {
    u32 mask = gc->layer_mask_dead;
    layers = FUN_004269a0(mask, (Unk4269a0Obj *)obj);
  } else {
    layers = obj->layers1584;
  }
  if (animation != -1) {
    layers = 1u << animation;
  } else if (excluded != -1) {
    layers &= ~(1u << excluded);
  }
  (*(void **)&MakeLayerList) = obj->cd->gc->make_layer_list;
  EvalModelAnim((CHARACTER_MODEL_LAYERS *)obj->model,
                (ANIMPACKET_s *)obj->packet, (numtx_s *)&obj->world,
                (numtx_s *)joints, 0, 0, 0, layers);
  count = ((i32 (*)(KpModel *, i16 *, u32))obj->cd->gc->make_layer_list)(
      obj->model, render_indices, layers);
  for (k = 0; k < count; k++) {
    i16 layer = render_indices[k];
    if (layer == -1) {
      continue;
    }
    if (animation != -1 && layer != animation) {
      continue;
    }
    if (excluded != -1 && layer == excluded) {
      continue;
    }
    KpRenderPart *rp = &obj->model->hier->render_parts[layer];
    if (rp->specials == 0) {
      continue;
    }
    for (i32 joint = 0; joint < obj->model->hier->joint_count; joint++) {
      if (rp->specials[joint] == 0) {
        continue;
      }
      {
        PART_s *part;
        if (VehicleArea != 0 && (obj->cd->model_flags & 0x2000) &&
            obj->cd->gc->fbc > 0.0f) {
          NuMtxMul((numtx_s *)&matrix, (numtx_s *)&joints[joint],
                   (numtx_s *)&obj->world);
          SetKillPartMom(&momentum);
          NuVecScale(&momentum, &momentum, 4.0f);
          momentum.y += 6.0;
          params = (*(KpPartParams *)&Default_ADDPART);
          momentum.x += obj->vx * 0.75;
          momentum.y += obj->vy * 0.75;
          momentum.z += obj->vz * 0.75;
          params.matrix = &matrix;
          params.velocity = &momentum;
          params.f14 = 0.4f;
          params.f18 = 0.4f;
          params.gravity = -10.0f;
        } else if (VehicleArea != 0 && (obj->cd->model_flags & 0x2000) &&
                   (obj->cd->gc->flags14c & 0x2000) &&
                   obj->b9db == g_unk00960574) {
          NuMtxMul((numtx_s *)&matrix, (numtx_s *)&joints[joint],
                   (numtx_s *)&obj->world);
          SetKillPartMom(&momentum);
          NuVecScale(&momentum, &momentum, 4.0f);
          momentum.y += 2.0;
          params = (*(KpPartParams *)&Default_ADDPART);
          momentum.x += obj->vx * 0.75;
          momentum.y += obj->vy * 0.75;
          momentum.z += obj->vz * 0.75;
          params.matrix = &matrix;
          params.velocity = &momentum;
          params.flags = 0x100;
          params.f14 = 0.4f;
          params.f18 = 0.4f;
          params.gravity = -5.0f;
        } else if (VehicleArea != 0 && (obj->cd->model_flags & 0x2000)) {
          NuMtxMul((numtx_s *)&matrix, (numtx_s *)&joints[joint],
                   (numtx_s *)&obj->world);
          SetKillPartMom(&momentum);
          NuVecScale(&momentum, &momentum, 4.0f);
          momentum.y += 2.0;
          params = (*(KpPartParams *)&Default_ADDPART);
          momentum.x += obj->vx * 0.75;
          momentum.y += obj->vy * 0.75;
          momentum.z += obj->vz * 0.75;
          params.matrix = &matrix;
          params.velocity = &momentum;
          params.f14 = 0.4f;
          params.f18 = 0.4f;
          params.gravity = -5.0f;
        } else {
          SetKillPartMom(&momentum);
          momentum.y += vertical_scale;
          if (animation != -1) {
            momentum.y += 1.0;
          }
          if (obj->cd->model_flags & 0x2000) {
            momentum.x += obj->vx * 0.75;
            momentum.y += obj->vy * 0.75;
            momentum.z += obj->vz * 0.75;
          } else if (use_reset_velocity != 0) {
            momentum.x += obj->rvx * 0.75;
            momentum.y += obj->rvy * 0.75;
            momentum.z += obj->rvz * 0.75;
          } else if (angle != 0) {
            momentum.x += NuSinApprox(*angle) * amp;
            momentum.z += NuCosApprox(*angle) * amp;
          }
          NuMtxMul((numtx_s *)&matrix, (numtx_s *)&joints[joint],
                   (numtx_s *)&obj->world);
          params = (*(KpPartParams *)&Default_ADDPART);
          params.matrix = &matrix;
          params.velocity = &momentum;
          params.f14 = 0.1f;
          params.f18 = 0.1f;
          params.gravity = -5.0f;
        }
        params.special = rp->specials[joint];
        if (Cheats_CheckFlags(1)) {
          params.lighting = &ZeroRTL;
        } else {
          params.lighting = obj->light_data;
        }
        if (mode != 0) {
          params.flags |= 0x90;
        } else {
          params.flags |= 0x480;
        }
        params.time_step = FRAMETIME;
        params.bd4 = arg28;
        params.stop = PartStop_Flickerer;
        params.draw = (i32 (*)(PART_s *))PartDraw_Flickerer;
        params.impact = PartImpact_Brick;
        part = AddPart((AddPartParams *)&params);
        if (part != 0) {
          part->f100 = qrand() * (1.0f / 65535.0f) * 2.0f + 7.0f;
        }
      }
    }
  }
}
void PartCollide(PART_s *part, i32 threeDimensional);

// FUNCTION: LEGOBATMAN 0x005f8a00
void PartCollide_2D(PART_s *part) { PartCollide(part, 0); }

// FUNCTION: LEGOBATMAN 0x005f8a10
void PartCollide_3D(PART_s *part) { PartCollide(part, 1); }
