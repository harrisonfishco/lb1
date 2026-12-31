// gameapi/unk_005f8a10.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_type_unk.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gameobject_unk.h"

u32 g_unk009613b4 = 32;
TERRSURFACE_s SurfaceTypes[32] = {
    {"default", 1.0f, 0x0, -1, 0},
    {"kill", 1.0f, 0x41, -1, 0},
    {"reflect", 1.0f, 0x2, -1, 0},
    {"unused1", 1.0f, 0x0, -1, 0},
    {"climb", 1.0f, 0x10000, -1, 0},
    {"magnet", 1.0f, 0x10400, -1, 0},
    {"hack", 1.0f, 0x0, -1, 0},
    {"deflecto", 1.0f, 0x800, -1, 0},
    {"alwaysterrain", 1.0f, 0x0, -1, 0},
    {"trampoline", 1.0f, 0x40000, -1, 0},
    {"misc2", 1.0f, 0x0, -1, 0},
    {"killreflect", 1.0f, 0x43, -1, 0},
    {"spark", 1.0f, 0x10, -1, 0},
    {"hot", 1.0f, 0x60, -1, 0},
    {"misc1", 1.0f, 0x0, -1, 0},
    {"phobiakill", 1.0f, 0x80040, -1, 0},
    {"slippy", 0.1f, 0x440, -1, 0},
    {"pushslippy", 0.2f, 0x20002, -1, 0},
    {"shield", 1.0f, 0x51, -1, 0},
    {"grabber", 1.0f, 0x200, -1, 0},
    {"nowallshuffle", 1.0f, 0x800000, -1, 0},
    {"grabberreflect", 1.0f, 0x202, -1, 0},
    {"unsafe", 1.0f, 0x40, -1, 0},
    {"damage", 1.0f, 0xc0, -1, 0},
    {"misc3", 1.0f, 0x0, -1, 0},
    {"detonator", 1.0f, 0x1040, -1, 0},
    {"endhover", 1.0f, 0x0, -1, 0},
    {"detonatorslippy", 1.0f, 0x1440, -1, 0},
    {"conveyor", 1.0f, 0x100, -1, 0},
    {"unsafeconveyor", 1.0f, 0x140, -1, 0},
    {"spinforwards", 1.0f, 0x40, -1, 0},
    {"spinbackwards", 1.0f, 0x40, -1, 0},
};
// The layer surfaces, indexed by terrain layer. The last entry has no name; the
// original's unused name bytes there hold the tail of a 1.0f.
TERRSURFACE_s LayerTypes[17] = {
    {"default", 1.0f, 0x0, -1, 0},       {"water", 2.0f, 0x8, -1, 0},
    {"ignoreweapons", 2.0f, 0x0, -1, 0}, {"kill", 1.0f, 0x1, -1, 0},
    {"snow", 1.0f, 0x0, -1, 0},          {"upkill", 1.0f, 0x0, -1, 0},
    {"mudkill", 1.0f, 0x1, -1, 0},       {"hover", 1.0f, 0x0, -1, 0},
    {"push", 1.0f, 0x20000, -1, 0},      {"swamp", 1.0f, 0x0, -1, 0},
    {"misc1", 1.0f, 0x0, -1, 0},         {"misc2", 1.0f, 0x0, -1, 0},
    {"misc3", 1.0f, 0x0, -1, 0},         {"phobia1", 1.0f, 0x100000, -1, 0},
    {"phobia2", 1.0f, 0x200000, -1, 0},  {"phobia3", 1.0f, 0x400000, -1, 0},
    {"hover2", 1.0f, 0x0, -1, 0},
};
extern u32 g_unkaca1e8;
extern u32 g_unkaca1ec;
extern u32 g_unk00ac91f0;
void *g_unk00ac91fc = 0;
static TERRSURFACE_s *g_unk00ac9200 = 0;
static TERRSURFACE_s *g_unk00ac9204 = 0;
extern i32 g_unk00ac9208;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuFabs(f32 f);

static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// from saga-pc legoapi/surfaces.cpp
void SurfaceMaskOn(u32 *surface_mask) { *surface_mask = 0x20; }

struct TERRSURFACE_s;

void FUN_005f8af0(int *p) { *p = 0; }

struct WORLDINFO_s;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);

extern u32 LAYER_HOVERIGNORE;
struct Ent005f8b00 {
  u8 flags;
  char pad[0x1b];
};

void FUN_005f8b00() {
  u32 i;
  LAYER_HOVERIGNORE = 0x10;
  g_unkaca1e8 = 0;
  g_unkaca1ec = 0;
  for (i = 0; i < 32; ++i) {
    i32 surface_bit = 1 << i;
    if (((Ent005f8b00 *)ClimbTypes)[i].flags & 4) {
      g_unkaca1e8 |= surface_bit;
    } else {
      g_unkaca1ec |= surface_bit;
    }
  }
}

struct GameObject_s;

// The fields of GameObject_s the surface functions touch.

extern "C" i32 ShadowInfo(void);
extern "C" i32 EShadowInfo(void);
extern "C" i32 ShadowRoofInfo(void);
extern "C" i32 NewShadowOnPlatform(void);
extern "C" nuvec_s ShadNorm; // C data in terrain.c (Mac: _ShadNorm)
extern "C" f32 EShadY;       // C data in terrain.c (Mac: _EShadY)
extern "C" f32 ShadRoofY;
extern "C" nuvec_s EShadNorm;
extern nuvec_s v010;
extern i32 BonusArea;
extern i32 VehicleArea;
extern i16 temp_zrot;
extern u16 temp_xrot;
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);

// from saga-pc legoapi/surfaces.cpp (GetSurfaceInfo)
void GetSurfaceInfo(GameObject_s *game_object, i32 update_fields,
                    f32 floor_height) {
  GameObject_s *object = game_object;
  i32 raw_surface;
  i32 surface_index;

  if (floor_height != 2000000.0) {
    surface_index = ShadowInfo();
    raw_surface = surface_index;
    if (surface_index < 0 || surface_index >= 32) {
      surface_index = 0;
    }
    object->reflection_enabled = 2;
    if ((object->p54->game_character->flags13c & 0x8000) == 0 &&
        (((Ent005f8b00 *)ClimbTypes)[surface_index].flags & 2) != 0) {
      object->f1548 = floor_height;
    } else {
      object->f1548 = 2000000.0f;
    }
    object->s15b8 = (i16)NewShadowOnPlatform();
  } else {
    surface_index = 0;
    raw_surface = 0;
    object->f1548 = 2000000.0f;
    object->reflection_enabled = 0;
    object->s15b8 = -1;
  }

  if (update_fields != 0) {
    object->raw_surface_id = (u8)raw_surface;
    if (object->f21c == 2000000.0) {
      object->surface = (u8)surface_index;
      object->surface_normal = v010;
    } else {
      object->surface = (u8)surface_index;
      object->surface_normal = ShadNorm;
    }
  }

  object->water_height = EShadY;
  if (object->water_height != 2000000.0) {
    object->ground_layer = (i8)EShadowInfo();
    if (VehicleArea != 0 && BonusArea != 0 &&
        (object->ground_layer == 7 || object->ground_layer == 16)) {
      object->water_height = 2000000.0f;
      object->ground_layer = -1;
      object->water_normal = v010;
      object->tilt_target_pitch = 0;
      object->tilt_target_roll = 0;
    } else {
      if (object->ground_layer < 0 || object->ground_layer >= 17) {
        object->ground_layer = 0;
      }
      object->ground_layer &= ~((u8)g_unk00ac91f0 | (u8)g_unk009613b4 | 0x40);
      FindAnglesZX(&EShadNorm, 0, 0);
      object->water_normal = EShadNorm;
      FindAnglesZX(&object->water_normal, 0, 0);
      object->tilt_target_pitch = temp_xrot;
      object->tilt_target_roll = temp_zrot;
    }
  } else {
    object->ground_layer = -1;
    object->water_normal = v010;
    object->tilt_target_pitch = 0;
    object->tilt_target_roll = 0;
  }

  object->f224 = ShadRoofY;
  if (object->f224 != 2000000.0) {
    object->b250 = (i8)ShadowRoofInfo();
    if (object->b250 < 0 || object->b250 >= 32) {
      object->b250 = 0;
    }
  } else {
    object->b250 = -1;
  }

  if ((*(void (*(*))(GameObject_s *obj))&g_unk00ac91fc) != 0) {
    (*(void (*(*))(GameObject_s *obj))&g_unk00ac91fc)(game_object);
  }
}

i32 SetObjOnSurface(GameObject_s *o_, i32 mode) {
  GameObject_s *o = o_;
  i32 r = 0;
  if (o->f21c != 2000000.0) {
    WORLDINFO_s *w = WorldInfo_CurrentlyActive();
    if (!(w->current_level->flags & 0x40000)) {
      f64 d = (f64)0.1f;
      if (mode == 2) {
        f32 v = o->collision_min.y - o->bottom1524 * o->scale + d;
        o->position.y = v;
        o->v98.y = v;
        o->collision_position.y = v;
      }
      if (mode == 0 ||
          !(o->bottom1524 * o->scale + o->position.y > o->f21c + d)) {
        r = 1;
        f32 v = o->f21c - o->bottom1524 * o->scale + d;
        o->position.y = v;
        o->v98.y = v;
        o->collision_position.y = v;
      }
      o->velocity.y = -1.0f;
    }
  }
  return r;
}

i32 WorldApplyOffset(f32 *pos) {
  WORLDINFO_s *w = WorldInfo_CurrentlyActive();
  if (w != 0 && w->belt_active != 0) {
    pos[0] = w->current_level->conveyor_x_speed + pos[0];
    pos[2] = w->current_level->conveyor_z_speed + pos[2];
  }
  return 0;
}

i32 Obj_CheckSurfaceHeight(GameObject_s *obj) {
  char s = obj->ground_layer;
  if (s != 9) {
    if (s < 0) {
      return 0;
    }
    if (s >= 0x11) {
      return 0;
    }
    if (!(LayerTypes[s].flags & 8)) {
      return 0;
    }
  }
  if (obj->collision_position.y <= obj->water_height) {
    return 1;
  }
  return 0;
}

i32 Unk_005f8fd0(GameObject_s *o) {
  // Flag 8 marks a water-like ground layer (saga-pc twin: IntersectWater).
  if (o->ground_layer == 9 || (o->ground_layer >= 0 && o->ground_layer < 0x11 &&
                               (LayerTypes[o->ground_layer].flags & 8) != 0)) {
    if (o->collision_max.y < o->water_height) {
      return 0;
    }
    if (o->collision_min.y > o->water_height) {
      return 0;
    }
    return 1;
  }
  return 0;
}

i32 FUN_005f9030(GameObject_s *o) {
  if (o->ground_layer == 6 && o->position.y < o->water_height)
    return 1;
  return 0;
}

struct Unk5f9060View {
  char pad0[0x80];
  char v80[0xc];
  char pad8c[0x1e0 - 0x8c];
  f32 f1e0;
  char pad1e4[0x21c - 0x1e4];
  f32 f21c;
  f32 f220;
};

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

void FUN_005f9060(Unk5f9060View *o, i32 flag) {
  f32 d = o->f220 - o->f21c;
  i32 r;
  if (d >= 0.0f && o->f1e0 * 0.6666667f > d) {
    r = 1;
  } else {
    r = 0;
  }
  GameAudio_PlaySfx(flag == 0 ? (r ? 0x67 : 0x65) : (r ? 0x68 : 0x66),
                    (nuvec_s *)o->v80, 0, 0);
}

extern f32 FRAMETIME;

void FUN_005f90e0(nuvec_s *normal, nuvec_s *movement, nuvec_s *result,
                  i32 mode) {
  f32 correction;
  correction = (-movement->x * normal->x) + (-movement->y * normal->y) +
               (-movement->z * normal->z);
  if (mode == 2) {
    correction = correction + FRAMETIME * (f64)0.015f;
  } else if (mode == 1) {
    correction = correction - FRAMETIME * (f64)0.006f;
  } else if (mode == 3) {
    correction = correction - FRAMETIME * (f64)0.05f;
  }
  result->x = movement->x + normal->x * correction;
  result->y = movement->y + normal->y * correction;
  result->z = movement->z + normal->z * correction;
}

i32 FindNameInTable(const char *name) {
  for (i32 i = 0; i < 32; i++) {
    if (NuStrICmp(SurfaceTypes[i].name, name) == 0) {
      return i;
    }
  }
  return -1;
}

i32 FindNameInTable2(const char *name) {
  for (i32 i = 0; i < 17; i++) {
    if (NuStrICmp(LayerTypes[i].name, name) == 0) {
      return i;
    }
  }
  return -1;
}

u32 SurfaceBit_FindByName(char *name) {
  if (NuStrICmp(name, "kill") == 0) {
    return 1;
  }
  if (NuStrICmp(name, "water") == 0) {
    return 8;
  }
  if (NuStrICmp(name, "reflect") == 0) {
    return 2;
  }
  if (NuStrICmp(name, "dust") == 0) {
    return 4;
  }
  if (NuStrICmp(name, "ripple") == 0) {
    return 0x10;
  }
  if (NuStrICmp(name, "hot") == 0) {
    return 0x20;
  }
  if (NuStrICmp(name, "unsafe") == 0) {
    return 0x40;
  }
  if (NuStrICmp(name, "damage") == 0) {
    return 0x80;
  }
  if (NuStrICmp(name, "conveyor") == 0) {
    return 0x100;
  }
  if (NuStrICmp(name, "grabber") == 0) {
    return 0x200;
  }
  if (NuStrICmp(name, "slippy") == 0) {
    return 0x400;
  }
  if (NuStrICmp(name, "deflecto") == 0) {
    return 0x800;
  }
  if (NuStrICmp(name, "detonator") == 0) {
    return 0x1000;
  }
  if (NuStrICmp(name, "instantpush") == 0) {
    return 0x2000;
  }
  if (NuStrICmp(name, "killnondroids") == 0) {
    return 0x4000;
  }
  if (NuStrICmp(name, "killnonparty") == 0) {
    return 0x8000;
  }
  if (NuStrICmp(name, "climb") == 0) {
    return 0x10000;
  }
  if (NuStrICmp(name, "push") == 0 || NuStrICmp(name, "pushslippy") == 0) {
    return 0x20000;
  }
  if (NuStrICmp(name, "trampoline") == 0) {
    return 0x40000;
  }
  if (NuStrICmp(name, "phobiakill") == 0) {
    return 0x80000;
  }
  if (NuStrICmp(name, "phobia1") == 0) {
    return 0x100000;
  }
  if (NuStrICmp(name, "phobia2") == 0) {
    return 0x200000;
  }
  if (NuStrICmp(name, "phobia3") == 0) {
    return 0x400000;
  }
  if (NuStrICmp(name, "nowallshuffle") == 0) {
    return 0x800000;
  }
  if (NuStrICmp(name, "shop") == 0) {
    return 0x1000000;
  }
  if (NuStrICmp(name, "customiser") == 0) {
    return 0x2000000;
  }
  if (NuStrICmp(name, "missions") == 0) {
    return 0x4000000;
  }
  if (NuStrICmp(name, "levels") == 0) {
    return 0x8000000;
  }
  if (NuStrICmp(name, "characters") == 0) {
    return 0x10000000;
  }
  if (NuStrICmp(name, "cutscenes") == 0) {
    return 0x20000000;
  }
  if (NuStrICmp(name, "extras") == 0) {
    return 0x40000000;
  }
  return NuStrICmp(name, "codes") == 0 ? 0x80000000 : 0;
}

void CopyTables_005f9550(u8 **cursor) {
  u8 *p = (u8 *)(((u32)*cursor + 3) & ~3);
  *cursor = p;
  g_unk00ac9200 = (TERRSURFACE_s *)p;
  NuMemCpy(p, SurfaceTypes, 0x380);
  p = (u8 *)(((u32)*cursor + 0x383) & ~3);
  *cursor = p;
  g_unk00ac9204 = (TERRSURFACE_s *)p;
  NuMemCpy(p, LayerTypes, 0x1dc);
  *cursor += 0x1dc;
}

struct nufpar_s;
nufpar_s *NuFParCreateMem(char *name, char *buffer, i32 size);
int NuFParGetLine(nufpar_s *parser);
int NuFParGetWord(nufpar_s *parser);
struct nufpar_s;
f32 NuFParGetFloat(nufpar_s *parser);
void NuFParDestroy(nufpar_s *parser);
u32 SurfaceBit_FindByName(char *name);
struct APIDEBRISSYS_s;
i32 FindGameDebris(APIDEBRISSYS_s *page, char *name);
extern "C" double fabs(double);
#pragma intrinsic(fabs)
i32 FindNameInTable(const char *name);
i32 FindNameInTable2(const char *name);

void Surfaces_ConfigureOverrides(WORLDINFO_s *world, char *buffer) {
  bool have_tables = g_unk00ac9200 != 0;
  world->surface_types = 0;
  world->layer_types = 0;
  if (!have_tables || g_unk00ac9204 == 0) {
    return;
  }
  nufpar_s *fp = NuFParCreateMem("terrain", buffer, 0xffff);
  if (fp == 0) {
    return;
  }
  for (i32 line = NuFParGetLine(fp); line != 0; line = NuFParGetLine(fp)) {
    if (NuFParGetWord(fp) == 0) {
      continue;
    }
    TERRSURFACE_s *ent = 0;
    if (NuStrICmp(fp->word_buf, "surface") == 0) {
      if (NuFParGetWord(fp) == 0) {
        continue;
      }
      i32 idx = FindNameInTable(fp->word_buf);
      TERRSURFACE_s *tbl = g_unk00ac9200;
      if (idx == -1) {
        continue;
      }
      if (world->surface_types == 0) {
        u32 p = (world->buffer_ptr.addr + 3) & ~3;
        world->buffer_ptr.addr = p;
        world->surface_types = (TERRSURFACE_s *)p;
        NuMemCpy((void *)p, tbl, 0x380);
        world->buffer_ptr.addr += 0x380;
      }
      ent = &world->surface_types[idx];
    } else {
      if (NuStrICmp(fp->word_buf, "layer") != 0 || NuFParGetWord(fp) == 0) {
        continue;
      }
      i32 idx = FindNameInTable2(fp->word_buf);
      TERRSURFACE_s *tbl = g_unk00ac9204;
      if (idx == -1) {
        continue;
      }
      if (world->layer_types == 0) {
        u32 p = (world->buffer_ptr.addr + 3) & ~3;
        world->buffer_ptr.addr = p;
        world->layer_types = (TERRSURFACE_s *)p;
        NuMemCpy((void *)p, tbl, 0x1dc);
        world->buffer_ptr.addr += 0x1dc;
      }
      ent = &world->layer_types[idx];
    }
    if (ent == 0) {
      continue;
    }
    for (i32 more = NuFParGetWord(fp); more != 0; more = NuFParGetWord(fp)) {
      if (NuStrICmp(fp->word_buf, "turn_on") == 0) {
        if (NuFParGetWord(fp) != 0) {
          u32 bit = SurfaceBit_FindByName(fp->word_buf);
          if (bit != 0) {
            ent->flags |= bit;
          }
        }
      } else if (NuStrICmp(fp->word_buf, "turn_off") == 0) {
        if (NuFParGetWord(fp) != 0) {
          u32 bit = SurfaceBit_FindByName(fp->word_buf);
          if (bit != 0) {
            ent->flags &= ~bit;
          }
        }
      } else if (NuStrICmp(fp->word_buf, "friction") == 0) {
        f32 f = NuFParGetFloat(fp);
        f32 friction;
        *(i32 *)&friction = *(i32 *)&f & 0x7fffffff;
        ent->f0 = friction;
      } else if (NuStrICmp(fp->word_buf, "debris") == 0) {
        if (NuFParGetWord(fp) != 0) {
          ent->sfx = FindGameDebris(world->debris_sys, fp->word_buf);
        }
      }
    }
  }
  NuFParDestroy(fp);
}

extern i32 (*ClimbCheckFn)(char *);

void FUN_005f98a0(WORLDINFO_s *obj) {
  if (g_unk00ac9200 != 0 && g_unk00ac9204 != 0) {
    NuMemCpy(SurfaceTypes, g_unk00ac9200, 0x380);
    if (obj->surface_types != 0) {
      NuMemCpy(SurfaceTypes, obj->surface_types, 0x380);
    }
    NuMemCpy(LayerTypes, g_unk00ac9204, 0x1dc);
    if (obj->layer_types != 0) {
      NuMemCpy(LayerTypes, obj->layer_types, 0x1dc);
    }
  }
}

static i32 ClimbTypeAllowed(u32 type, void *obj) {
  if (type <= 0x1f && (((u32(*)[7])ClimbTypes)[type][0] & 0x400)) {
    if (type == 5 && (*(i32(*(*))(void *obj)) & ClimbCheckFn) != 0 &&
        (*(i32(*(*))(void *obj)) & ClimbCheckFn)(obj) != 0) {
      return 0;
    }
    return 1;
  }
  return 0;
}

struct TERRSURFACE_s;
extern f32 g_unk0095fafc;

extern u64 Cheats_CheckFlags(u64 flags);

extern i32 g_unk0095f4f8;
extern i32 g_unk00ac9588;
extern i32 g_unk0095f488;
extern i32 g_unk0095f4a0;
extern i16 g_unk00960ad4;
extern i16 g_unk009608d0;
void FUN_004b63e0(GameObject_s *p);
struct GameObject_s;
void Player_ClearContext(GameObject_s *obj, i32 mode);

i32 FUN_005f9960(GameObject_s *obj, i32 flag) {
  u32 vx, vy, vz;
  if (g_unk0095f4f8 == -1) {
    return 0;
  }
  if ((VehicleArea != 0 && g_unk00ac9588 == 0) ||
      (obj->flags1414 & 0x2000) != 0 ||
      (g_unk0095f488 != -1 && obj->character_context == g_unk0095f488) ||
      (g_unk0095f4a0 != -1 && obj->character_context == g_unk0095f4a0)) {
    return 0;
  }
  f32 lim = (obj->collision_max.y - obj->collision_min.y) * 0.3330000042915344;
  f32 base = obj->bottom1524 * obj->scale + obj->position.y;
  f32 sum = base + lim;
  i32 ret = 0;
  if ((flag == 0 || ((u8)obj->ground_flags & 2)) &&
      ClimbTypeAllowed(obj->surface, obj)) {
    vx = *(u32 *)&obj->surface_normal.x;
    vy = *(u32 *)&obj->surface_normal.y;
    vz = *(u32 *)&obj->surface_normal.z;
    ret = 1;
  } else if (obj->contact_count != 0 && sum > obj->contact_position.y &&
             ClimbTypeAllowed(obj->contact_material[0], obj) &&
             (!(((u8)obj->ground_flags & 2) ||
                (obj->f21c != 2000000.0 && base - obj->f21c < lim)) ||
              ClimbTypeAllowed(obj->surface, obj))) {
    vx = *(u32 *)&obj->contact_normal.x;
    vy = *(u32 *)&obj->contact_normal.y;
    vz = *(u32 *)&obj->contact_normal.z;
    ret = 1;
  }
  if (ret) {
    FUN_004b63e0(obj);
    Player_ClearContext(obj, 0);
    obj->character_context = (u8)g_unk0095f4f8;
    i16 s = g_unk00960ad4;
    if (s == -1 || obj->p50->animations[s] == 0) {
      s = g_unk009608d0;
    }
    *(u32 *)&obj->carry_basis[0].x = vx;
    obj->context_duration = 0.25f;
    *(u32 *)&obj->carry_basis[0].y = vy;
    obj->context_animation = s;
    *(u32 *)&obj->carry_basis[0].z = vz;
    obj->jump_variant_state = 0;
  }
  return ret;
}

// Per-frame climb/ledge grab update for a player object.
void FUN_005f9b60(GameObject_s *obj) {
  if (g_unk0095f4f8 == -1 || obj->character_context != g_unk0095f4f8) {
    FUN_005f9960(obj, 1);
    return;
  }
  if (obj->ground_flags != 0 && ClimbTypeAllowed(obj->surface, obj)) {
    u32 vx = *(u32 *)&obj->surface_normal.x;
    u32 vy = *(u32 *)&obj->surface_normal.y;
    u32 vz = *(u32 *)&obj->surface_normal.z;
    *(u32 *)&obj->carry_basis[0].x = vx;
    obj->context_duration = 0.25f;
    *(u32 *)&obj->carry_basis[0].y = vy;
    *(u32 *)&obj->carry_basis[0].z = vz;
  } else if (obj->contact_count != 0 &&
             obj->collision_position.y > obj->contact_position.y &&
             ClimbTypeAllowed(obj->contact_material[0], obj)) {
    u32 vx = *(u32 *)&obj->contact_normal.x;
    u32 vy = *(u32 *)&obj->contact_normal.y;
    u32 vz = *(u32 *)&obj->contact_normal.z;
    *(u32 *)&obj->carry_basis[0].x = vx;
    obj->context_duration = 0.25f;
    *(u32 *)&obj->carry_basis[0].y = vy;
    *(u32 *)&obj->carry_basis[0].z = vz;
  } else if (obj->context_duration > 0.0f) {
    f32 t = obj->context_duration - FRAMETIME;
    obj->context_duration = t;
    if (t <= 0.0f) {
      obj->character_context = -1;
    }
  }
  if (obj->ground_flags != 0) {
    GameAudio_PlaySfx(0x98, &obj->lower_position, 0, 0);
  }
}

struct GameObject_s;
i32 GameObjectNearFloor(GameObject_s *object, f32 height, f32 *distance);

i32 FUN_005f9cb0(GameObject_s *o, u16 a2, f32 a3, f32 a4, f32 a5) {
  u16 ang = o->movement_facing_angle;
  f32 dist;
  nuvec_s v;
  if (NuFabs(o->external_force.x) > 0.001f ||
      NuFabs(o->external_force.z) > 0.001f) {
    if (o->ground_flags != 0) {
      dist = 0.0f;
    } else {
      GameObjectNearFloor(o, 1.0f, &dist);
    }
    if (dist < o->height) {
      ang = (u16)NuAtan2D(o->external_force.x, o->external_force.z);
    }
  }
  o->target_velocity.x = NuSinApprox(ang) * a4;
  o->target_velocity.z = NuCosApprox(ang) * a4;
  if (a3 > 0.0f) {
    dist = a4 * a5;
    v.x = NuSinApprox(a2) * dist;
    v.z = NuCosApprox(a2) * dist;
    NuVecRotateY(&v, &v, -ang);
    v.z = 0.0f;
    NuVecRotateY(&v, &v, ang);
    o->target_velocity.x = o->target_velocity.x + v.x;
    o->target_velocity.z = v.z + o->target_velocity.z;
  }
  return 0;
}

void FUN_005f9e40(struct GameObject_s *object, f32 *vec) {
  GameObject_s *obj = object;
  if (obj->ground_flags != 0 && (u8)obj->surface != 0xff &&
      (obj->flags1414 & 0x2000) == 0) {
    f32 s;
    if (VehicleArea == 0 && Cheats_CheckFlags(0x20000000ULL) != 0 &&
        (obj->flags140c & 0x80000000) == 0) {
      s = g_unk0095fafc;
    } else {
      s = SurfaceTypes[obj->surface].f0;
    }
    if (s != 1.0f) {
      vec[0] *= s;
      vec[2] *= s;
    }
  }
}

f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 flags);
f32 FindReflectionNoPlatforms(nuvec_s *position);
void GetSurfaceInfo(GameObject_s *game_object, i32 update_fields,
                    f32 floor_height);
extern f32 g_unk009c998c;

i32 Unk_005f9ee0(void) { return g_unk00ac9208 != 0; }

// from saga-pc legoapi/surfaces.cpp (InitSurfaceInfo)
void InitSurfaceInfo(GameObject_s *game_object) {
  GameObject_s *object = game_object;

  object->f21c = GameShadow(game_object, &object->position, g_unk009c998c, -1);
  if (object->f21c != 2000000.0) {
    GetSurfaceInfo(game_object, 1, object->f21c);
    FindAnglesZX(&object->surface_normal, 0, 0);
    object->surface_pitch = temp_xrot;
    object->shadow_pitch = temp_xrot;
    object->surface_roll = temp_zrot;
    object->shadow_roll = temp_zrot;
  } else {
    GetSurfaceInfo(game_object, 0, object->f21c);
    object->surface = 0;
    object->raw_surface_id = 0;
    object->surface_normal = v010;
  }

  object->b1418_28 = FUN_005f9030(object);
  object->is_underwater = Obj_CheckSurfaceHeight(object);
  object->intersects_water = Unk_005f8fd0(object);

  object->water_height = 2000000.0f;
  object->f224 = 2000000.0f;
  object->ground_layer = -1;
  object->b250 = -1;
  GetSurfaceInfo(game_object, 1, object->f21c);

  if ((object->p54->game_character->flags13c & 0x8000) == 0 &&
      object->f1548 == 2000000.0 && object->s15b8 != -1) {
    f32 reflection = FindReflectionNoPlatforms(&object->position);
    if (reflection != 2000000.0) {
      object->f1548 = reflection;
      object->reflection_enabled = 2;
    }
  }

  if ((*(void (*(*))(GameObject_s *obj))&g_unk00ac91fc) != 0) {
    (*(void (*(*))(GameObject_s *obj))&g_unk00ac91fc)(game_object);
  }
}

void Unk_005fa0f0(void) {}

void Unk_005fa100(char *unused) {}
