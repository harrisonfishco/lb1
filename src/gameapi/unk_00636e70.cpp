// gameapi/unk_00636e70.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "charactermodel_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gameobject_unk.h"
#include "timer_unk.h"

struct Unk00637020Entry {
  u32 x, y, z;
  f32 r, r2;
  i32 extra;
};
struct Unk006370f0Ent {
  u32 x, y, z;
  f32 r, r2;
};

Unk006370f0Ent g_unk00acda50[16] = {0};
Unk00637020Entry g_unk00acdb90[32] = {0};
i32 g_unk00acde90 = 0;
i32 g_unk00acde94 = 0;

static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

extern i16 g_unk00961a64;
extern i16 g_unk00961a68;

struct Unk006371b0Aux {
  char pad0[0x28];
  f32 value;
};

struct Unk006371b0 {
  char pad0[0x24d];
  u8 flag;
  char pad24e[0x9d0 - 0x24e];
  i16 result;
  char pad9d2[0x112c - 0x9d2];
  Unk006371b0Aux *aux;
  void Update();
};
struct Unk636f40V3 {
  u32 x, y, z;
};
__declspec(align(16)) struct Unk636f40V4 {
  f32 x, y, z, w;
};
struct AIVec;
class bugThing {
public:
  void BugPitAddLight(AIVec &at, f32 radius, f32 light);
};
struct Unk636f40Aux {
  char pad0[0x30];
  bugThing bugs;
};
struct Unk636f40World {
  char pad0[0x5290];
  Unk636f40Aux *aux;
};
struct WORLDINFO_s;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
struct sGizFlockAntinode *GizFlock_AddDynamicAntinodeSphere(WORLDINFO_s *world,
                                                            nuvec_s *position,
                                                            f32 radius);

void FUN_00636f40(f32 *pos, f32 r) {
  if (pos != 0) {
    if (g_unk00acde90 < 16) {
      i32 i = g_unk00acde90;
      Unk636f40V3 *temp2 = (Unk636f40V3 *)&g_unk00acda50[i];

      *temp2 = *(Unk636f40V3 *)pos;
      g_unk00acda50[i].r = r;
      f32 r2 = r * r;
      g_unk00acde90 = i + 1;
      g_unk00acda50[i].r2 = r2;
    }
    Unk636f40World *w = (Unk636f40World *)WorldInfo_CurrentlyActive();
    if (w != 0) {
      GizFlock_AddDynamicAntinodeSphere((WORLDINFO_s *)w, (nuvec_s *)pos, r);
    }
    Unk636f40Aux *a = w->aux;
    if (a != 0) {
      Unk636f40V3 t = *(Unk636f40V3 *)pos;
      nuvec_s f;
      f.x = *(f32 *)&t.x;
      f.y = *(f32 *)&t.y;
      Unk636f40V4 v;
      v.x = f.x;
      f.z = *(f32 *)&t.z;
      v.y = f.y;
      v.z = f.z;
      v.w = 1.0f;
      a->bugs.BugPitAddLight(*(AIVec *)&v.x, r, g_unk00a96060.time_elapsed);
    }
  }
}

void FUN_00637020(f32 *pos, f32 r, i32 extra) {
  if (pos != 0 && g_unk00acde94 < 32) {
    *(NUVEC *)&g_unk00acdb90[g_unk00acde94].x = *(NUVEC *)pos;
    g_unk00acdb90[g_unk00acde94].r = r;
    g_unk00acdb90[g_unk00acde94].r2 = r * r;
    g_unk00acdb90[g_unk00acde94].extra = extra;
    g_unk00acde94++;
  }
}

struct TERRSURFACE_s;
extern TERRSURFACE_s LayerTypes[17];

static i32 Unk_00637080(GameObject_s *o) {
  if (!(o->flags1418 & 0x100)) {
    u8 b = o->p54->game_character->phobias;
    if (b) {
      u32 m = LayerTypes[o->ground_layer].flags;
      if (m & 0x700000) {
        if ((m & 0x100000) && (b & 1)) {
          return 1;
        }
        if ((m & 0x200000) && (b & 2)) {
          return 1;
        }
        if ((m & 0x400000) && (b & 4)) {
          return 1;
        }
      }
    }
  }
  return 0;
}

extern struct TERRSURFACE_s SurfaceTypes[32];
extern i32 g_unk00960e34;
void Hint_SetComplete(i32 id);

i32 Unk_006370f0(f32 *pos, GameObject_s *o) {
  i32 n = g_unk00acde90;
  if (n != 0) {
    i32 i;
    Unk006370f0Ent *e = g_unk00acda50;
    for (i = 0; i < n; i++, e++) {
      f32 dx = pos[0] - *(f32 *)&e->x;
      f32 dz = pos[2] - *(f32 *)&e->z;
      f32 d = dx * dx + dz * dz;
      if (d < e->r2) {
        if (o != 0 && Unk_00637080(o)) {
          if (o->surface >= 0 && o->surface < 0x20 &&
              (((u32(*)[7])ClimbTypes)[o->surface][0] & 0x80000)) {
            Hint_SetComplete(g_unk00960e34);
          }
        }
        return 1;
      }
    }
  }
  return 0;
}
void Unk006371b0::Update() {
  if (flag) {
    if (aux->value > 0.0f) {
      result = g_unk00961a68;
    } else {
      result = g_unk00961a64;
    }
  } else {
    result = g_unk009618d0;
  }
}

struct GameObject_s;
void Player_ClearContext(struct GameObject_s *obj, i32 mode);
void PlaySfxById(i32 sfx_id, nuvec_s *position);
unsigned __int64 PlayerItems_GetAllCarriedItemFlags(GameObject_s *object);
u8 *Unk_005f40d0(GameObject_s *obj, u64 need, u64 excl, i32 c, i32 b);

extern i32 g_unk00960554;
extern i32 g_unk00960488;
extern i32 g_unk00960544;
extern i32 g_unk009604a0;
extern i32 g_unk00960574;
struct CHARCONTEXTINFO_s;
extern CHARCONTEXTINFO_s *CInfo;

extern u32 g_unk00acdb98[];

void FUN_00637200(GameObject_s *o) {
  i32 near;
  i32 id = g_unk00960554;
  if (id == -1) {
    return;
  }
  near = Unk_00637080(o);
  if (near == 0) {
    i32 n = g_unk00acde94;
    i32 i;
    Unk00637020Entry *e = g_unk00acdb90;
    for (i = 0; i < n; i++, e++) {
      if ((e->extra & o->p54->game_character->phobias) != 0) {
        f32 dx = o->collision_position.x - *(f32 *)&e->x;
        f32 dz = o->collision_position.z - *(f32 *)&e->z;
        f32 d = dx * dx + dz * dz;
        if (d < e->r2 && *(f32 *)&e->y - o->upper_position.y < (f64)0.1f) {
          near = 1;
          break;
        }
      }
    }
  }
  i32 slot = o->character_context;
  if (slot == id) {
    if (PlayerItems_GetAllCarriedItemFlags(o) & 0x80) {
      Unk_005f40d0(o, 0x80, 0, 0, 1);
      // Written in both arms: c2 counts both stores before merging them.
      o->character_context = -1;
    } else if (near != 0 && Unk_006370f0(&o->position.x, o) == 0) {
      ((Unk006371b0 *)o)->Update();
      return;
    } else {
      o->character_context = -1;
    }
    return;
  }
  if ((CInfo[slot].flags & 0x8000) == 0 &&
      (g_unk00960488 == -1 || slot != g_unk00960488) &&
      (g_unk00960544 == -1 || slot != g_unk00960544) &&
      (g_unk009604a0 == -1 || slot != g_unk009604a0) &&
      (g_unk00960574 == -1 || slot != g_unk00960574) && near != 0) {
    if ((PlayerItems_GetAllCarriedItemFlags(o) & 0x80) != 0) {
      Unk_005f40d0(o, 0x80, 0, 0, 1);
      return;
    }
    if (Unk_006370f0(&o->position.x, o) == 0) {
      Player_ClearContext(o, 0);
      o->character_context = (u8)g_unk00960554;
      ((Unk006371b0 *)o)->Update();
      i16 sfx = o->p54->game_character->sfx_phobia;
      if (sfx != -1) {
        PlaySfxById(sfx, &o->collision_position);
      }
    }
  }
}

struct CHARACTERMODEL_s;
f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);

i32 FUN_00637430(GameObject_s *o) {
  f32 speed;
  u16 a = (u16)o->context_animation;
  if ((i16)a != -1 &&
      ((i32 *)o->p50->animations)[(i16)(u16)o->context_animation] != 0) {
    CHARACTERMODEL_s *m = o->p50;
    speed = AnimSpeedZ(m, (i16)(u16)o->context_animation);
  } else if ((u16)o->context_animation == (u16)g_unk00961a68) {
    speed = o->p54->game_character->walk_speed;
  } else {
    speed = 0.0f;
  }
  o->target_velocity.x = NuSinApprox(o->movement_facing_angle) * speed;
  o->target_velocity.z = NuCosApprox(o->movement_facing_angle) * speed;
  return 0;
}

struct GameObject_s;
extern GameObject_s *player;
extern GameObject_s *player2;

i32 FUN_006374b0(void) {
  i32 id = g_unk00960554;
  if (id != -1) {
    if (player != 0 && player->character_context == id) {
      return 1;
    }
    if (player2 != 0 && player2->character_context == id) {
      return 1;
    }
  }
  return 0;
}

extern i32 HIGHGAMEOBJECT;
extern GameObject_s *Obj;

void FUN_006374f0(i32 a, i32 b) {
  GameObject_s *o = Obj;
  i32 i = 0;
  g_unk00acde90 = 0;
  g_unk00acde94 = 0;
  for (; i < HIGHGAMEOBJECT; i++, o++) {
    if ((o->flags1fc & 1) && (o->flags1fc & 0x1000)) {
      if (PlayerItems_GetAllCarriedItemFlags(o) & 0x80) {
        FUN_00636f40(&o->position.x, 1.0f);
      }
      if (o->character_id == a) {
        FUN_00637020(&o->lower_position.x, 0.75f, 1);
      } else if (o->character_id == b) {
        FUN_00637020(&o->lower_position.x, 0.75f, 2);
      }
    }
  }
}
