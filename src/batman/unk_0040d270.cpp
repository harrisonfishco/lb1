// batman/unk_0040d270.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/ai/aisys_unk.h"
#include "../gameapi/anim_unk.h"
#include "../gameapi/cheats_unk.h"
#include "../gameapi/detonator_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamecharacterdata_unk.h"
#include "../gameapi/gamemsg_unk.h"
#include "../gameapi/gameobject_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "batman_types.h"
#include "move_unk.h"
#include "worldinfo_type_unk.h"
#include "worldinfo_unk.h"

struct Slot40d5f0 {
  i32 id;
  char pad4[0x14 - 4];
};
struct Group40d5f0 { // size 0x190
  union {
    Slot40d5f0 slots[19];
    struct {
      char pad0[0x164];
      i32 owner; // 0x164
      char pad168[0x174 - 0x168];
      i32 f174;
      char pad178[0x184 - 0x178];
      i16 f184;
      i16 f186;
    };
  };
  u8 count;  // 0x188
  u8 active; // 0x189
  char pad18a[0x190 - 0x18a];
};

extern const char g_unk00851574[4] = {-62, -79};
i32 g_unk00935884 = 1;
f32 g_unk00935888 = 3.25f;
f32 g_unk0093588c = 3.5f;
f32 g_unk00935890 = 2.0f;
Group40d5f0 DAT_009be678[8] = {0};
u32 g_unk009bf2f8[8][0x210] = {0};
i32 g_unk009c34f8 = 0;
i32 g_unk009c34fc = 0;
f32 g_unk009c3500 = 0.0f;

static f32 NuFabs(f32 f);
static f32 NuFdiv(f32 a, f32 b);
static f32 NuFsign(f32 f);
static i16 NuASin(f32 sin);
static i16 NuACos(f32 cos);
static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

extern i16 id_ROBIN;
extern u16 id_NIGHTWING;

struct Unk0040e190Inner {
  char pad0[0x208];
  i8 v208;
  char pad1[0x219 - 0x209];
  i8 v219;
};
struct Unk0040e190Slots {
  char pad0[0x14];
  i32 slots[1];
};

static i32 FUN_0040d5f0(Group40d5f0 *g, i32 id) {
  i32 n;
  if (g != 0) {
    n = 1;
  } else {
    g = DAT_009be678;
    n = 8;
  }
  for (i32 i = 0; i < n; i++, g = (Group40d5f0 *)((char *)g + 0x190)) {
    for (i32 j = 0; j < g->count; j++) {
      if (g->slots[j].id == id) {
        return 1;
      }
    }
  }
  return 0;
}

i32 Cheat_IsOn(CHEAT_s *cheat);
extern CHEAT_s g_unk00936f10[71];

struct Slot40d670 {
  void *object;
  u8 type;
  u8 lost;
  u8 pad6[0x14 - 6];
};

struct Batarang40d670 {
  Slot40d670 slots[18];
  u8 pad168[0x170 - 0x168];
  f32 f170;
  u8 pad174[0x188 - 0x174];
  u8 count;
};

static i32 FUN_0040d670(Batarang40d670 *b, void *selected, i32 type) {
  if (0) {
    // Something in this object calls these and the call is optimised out: the
    // original has a copy of each. Which function it is isn't known.
    NuACos(0);
  }
  i32 limit = 5;
  if (selected == 0)
    return 0;
  if (Cheat_IsOn(&g_unk00936f10[CHEAT_MOREBATARANGTARGETS]))
    limit = 10;
  if (b->count >= limit) {
    if ((i32)(GameTimer.time_elapsed / (f64)0.2f) ==
        (i32)(GameTimer.last_time_elapsed / (f64)0.2f))
      return 1;
    for (i32 i = 0; i < b->count - 1; i++)
      b->slots[i] = b->slots[i + 1];
    b->count--;
  }
  b->slots[b->count].object = selected;
  b->slots[b->count].type = (u8)type;
  b->slots[b->count].lost = 0;
  b->count++;
  b->f170 = GameTimer.time_elapsed;
  return 2;
}
extern "C" i32 NewRayCastScaleYMask(nuvec_s *position, nuvec_s *movement,
                                    f32 radius, f32 scale_y, i32 scan_flags,
                                    u32 terrain_mask);
extern "C" i32 TerrainPlatId(void);

DETONATOR_s *DetonatorSys_GetList(int *count);

struct Ctx40d7a0Inner {
  u8 pad0[0x14c];
  u32 pad_bits : 17;
  u32 any_side : 1;
};
struct Blowup40d7a0 {
  u8 pad0[0x4c];
  f32 screen_x; // 0x4c
  f32 screen_y; // 0x50
  u8 pad54[4];
  nuvec_s mid; // 0x58
  u8 pad64[0xa0 - 0x64];
  u32 status; // 0xa0
  u8 ba4;     // 0xa4
  u8 pada5[0x10e - 0xa5];
  i16 platform; // 0x10e
  u8 pad110[0x123 - 0x110];
  u8 b123; // 0x123
  u8 pad124[0x12c - 0x124];
};
struct Level40d7a0 {
  u8 pad0[0x7c];
  u8 b7c;
};
struct World40d7a0 {
  u8 pad0[0x12c];
  i32 level; // 0x12c
  Level40d7a0 *p130;
  u8 pad134[0x5228 - 0x134];
  i32 blowup_count;      // 0x5228
  u8 pad522c[4];         // 0x522c
  Blowup40d7a0 *blowups; // 0x5230
};

extern WORLDINFO_s *WORLD;
extern nuvec_s v001;
extern CHARCONTEXTINFO *CInfo;
extern i16 id_WEIRDO1;
extern i16 id_WEIRDO2;
extern i16 id_PENGUIN_GOON_GUN;
extern i16 id_JOKER_GOON_GUN;
extern i16 id_RIDDLER_GOON_GUN;
extern i32 g_unk009ca814;
struct LEVELDATA_s;
extern LEVELDATA_s *g_unk009ca870;
struct GravityLevel;
extern GravityLevel *g_unk009ca878;

// NuFabs through an f32 result, as in saga-pc's batarang.cpp: 12 B more frame.
static __forceinline f32 Unk_Fabs_0040d7a0(f32 f) {
  f32 rv;
  *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
  return rv;
}

static i32 FUN_0040d7a0(WORLDINFO_s *w, GameObject_s *object, i32 automatic) {
  World40d7a0 *world = (World40d7a0 *)w;
  nuvec_s delta;
  Batarang40d670 *batarang = (Batarang40d670 *)object->p1148;
  i32 selected_type = -1;
  i32 platform = -1;
  nuvec_s forward;
  nuvec_s selected_position;
  nuvec_s origin;
  nuvec_s ray;
  void *selected;
  f32 selected_distance;
  f32 nearest_distance;
  f32 distance;
  GameObject_s *first_object;
  GameObject_s *nearest_object;
  GameObject_s *candidate;
  i32 i;
  i32 count;
  NuVecRotateY(&forward, &v001, (u16)object->movement_facing_angle);
  selected = 0;
  selected_distance = 64.0f;
  first_object = 0;
  nearest_object = 0;
  nearest_distance = 16.0f;
  candidate = Obj;
  for (i = 0; i < HIGHGAMEOBJECT; ++i, ++candidate) {
    i8 context;
    if (!(candidate->flags1fc & 1) || !(candidate->flags1fc & 0x1000) ||
        candidate->b257 != 0 ||
        (CInfo[context = candidate->character_context].flags & 0x8000) ||
        candidate->b254 == 0 || candidate == object || candidate->b24c != -1 ||
        context == 0x3b || context == 0x39 || context == 0x3c)
      continue;
    i32 any_side = ((Ctx40d7a0Inner *)candidate->p54->game_character)->any_side;
    if (any_side == 0) {
      i32 bat;
      if (WORLD && WORLD->area && (((Level40d7a0 *)WORLD->area)->b7c & 0x40))
        bat = 1;
      else
        bat = 0;
      i32 weirdo;
      if ((object->character_id == id_WEIRDO1 ||
           object->character_id == id_WEIRDO2) != 0)
        weirdo = 1;
      else
        weirdo = 0;
      bat &= weirdo;
      i32 goon;
      if ((candidate->character_id == id_JOKER_GOON_GUN ||
           candidate->character_id == id_PENGUIN_GOON_GUN ||
           candidate->character_id == id_RIDDLER_GOON_GUN) != 0)
        goon = 1;
      else
        goon = 0;
      bat &= goon;
      any_side = bat;
    }
    if (any_side == 0 &&
        ((object->flags1f8 & 0x10004) ||
         !((candidate->flags1f8 ^ object->flags1f8) & 0x10001)))
      continue;
    if (FUN_0040d5f0((Group40d5f0 *)batarang, (i32)candidate))
      continue;
    if (world->level == g_unk009ca814 && (candidate->flags140c & 0x80000000))
      continue;
    if (world->level == (i32)g_unk009ca878 &&
        (candidate->flags140c & 0x80000000))
      continue;
    if (world->level == (i32)g_unk009ca870 &&
        (candidate->flags140c & 0x80000000) && context == 0x5b)
      continue;
    if (automatic != 0) {
      distance = NuVecDistSqr(&candidate->collision_position,
                              &object->collision_position, &delta);
      if (!(delta.x * forward.x + delta.z * forward.z > 0.0))
        continue;
      if (distance < nearest_distance) {
        nearest_distance = distance;
        nearest_object = candidate;
      }
    } else {
      if (Unk_Fabs_0040d7a0(candidate->camera_screen_position.x -
                            *(f32 *)&batarang->slots[11].type) < (f64)0.1f &&
          Unk_Fabs_0040d7a0(candidate->camera_screen_position.y -
                            *(f32 *)((char *)batarang + 0xe4)) < (f64)0.2f &&
          NuVecDistSqr(&candidate->collision_position,
                       &object->collision_position, &delta) < 64.0f) {
        first_object = candidate;
        break;
      }
    }
  }
  if (nearest_object != 0 && nearest_distance < 64.0f) {
    selected_distance = nearest_distance;
    first_object = nearest_object;
  }
  if (first_object != 0) {
    selected = first_object;
    selected_position.x = first_object->collision_position.x;
    selected_type = 0;
    platform = -1;
    selected_position.y = (f32)((first_object->upper_position.y +
                                 first_object->collision_position.y) *
                                0.5);
    selected_position.z = first_object->collision_position.z;
  }
  if (automatic == 0) {
    DETONATOR_s *detonator = DetonatorSys_GetList(&count);
    if (detonator != 0) {
      for (i = 0; i < count; ++i, ++detonator) {
        if (!(detonator->flags & 1) || !(detonator->flags & 2) ||
            detonator->timer == 0.0f)
          continue;
        if (FUN_0040d5f0((Group40d5f0 *)batarang, (i32)detonator))
          continue;
        if (Unk_Fabs_0040d7a0(detonator->screen_x -
                              *(f32 *)&batarang->slots[11].type) < (f64)0.1f &&
            Unk_Fabs_0040d7a0(detonator->screen_y -
                              *(f32 *)((char *)batarang + 0xe4)) < (f64)0.1f) {
          distance =
              NuVecDistSqr(&detonator->pos2, &object->collision_position, 0);
          if (distance < selected_distance) {
            selected_distance = distance;
            selected = detonator;
            selected_type = 1;
            selected_position = detonator->pos2;
            platform = -1;
          }
        }
      }
    }
  }
  Blowup40d7a0 *blowup = 0;
  Blowup40d7a0 *nearest_blowup = 0;
  Blowup40d7a0 *candidate_blowup = world->blowups;
  nearest_distance = 16.0f;
  for (i = 0; i < world->blowup_count; ++i, ++candidate_blowup) {
    // the original tests the object-loop pointer here, not `object`
    if (candidate->pb94) {
      if (!(((u32 *)candidate->pb94)[i >> 5] & (1 << (i & 0x1f))))
        continue;
    } else {
      if ((candidate_blowup->status & 1) ||
          !(candidate_blowup->status & 0x800000) ||
          !(candidate_blowup->status & 0x4000) ||
          !(candidate_blowup->status & 0x8000) || !(candidate_blowup->ba4 & 1))
        continue;
    }
    if (FUN_0040d5f0((Group40d5f0 *)batarang, (i32)candidate_blowup))
      continue;
    if (automatic != 0) {
      distance = NuVecDistSqr(&candidate_blowup->mid,
                              &object->collision_position, &delta);
      if (!(delta.x * forward.x + delta.z * forward.z > 0.0))
        continue;
      if (distance < nearest_distance) {
        nearest_distance = distance;
        nearest_blowup = candidate_blowup;
      }
    } else {
      if (Unk_Fabs_0040d7a0(candidate_blowup->screen_x -
                            *(f32 *)&batarang->slots[11].type) < (f64)0.1f &&
          Unk_Fabs_0040d7a0(candidate_blowup->screen_y -
                            *(f32 *)((char *)batarang + 0xe4)) < (f64)0.1f &&
          NuVecDistSqr(&candidate_blowup->mid, &object->collision_position,
                       &delta) < selected_distance) {
        blowup = candidate_blowup;
        break;
      }
    }
  }
  if (nearest_blowup != 0 && nearest_distance < selected_distance) {
    blowup = nearest_blowup;
  }
  if (blowup != 0) {
    selected_position = blowup->mid;
    selected = blowup;
    selected_type = 2;
    platform = blowup->platform;
  }
  if (selected != 0) {
    if (!(selected_type == 2 && (((Blowup40d7a0 *)selected)->b123 & 1))) {
      origin.x = object->collision_position.x;
      origin.y =
          (f32)((object->upper_position.y + object->collision_position.y) *
                0.5);
      origin.z = object->collision_position.z;
      NuVecSub(&ray, &selected_position, &origin);
      if (NewRayCastScaleYMask(&origin, &ray, 0.0f, 1.0f, 0, 0x1f) != 0 &&
          (platform == -1 || TerrainPlatId() != platform))
        return 0;
      if (selected_type == -1)
        return 0;
    }
    if (FUN_0040d670(batarang, selected, selected_type) == 2)
      return 1;
  }
  return 0;
}

i32 Unk_SelectIndex_0040e190(GameObject_s *obj) {
  Unk0040e190Inner *inner = (Unk0040e190Inner *)obj->p54->game_character;
  i32 i = inner->v208;
  if (((u8)obj->character_context == 0x6b ||
       (u8)obj->character_context == 0x6c ||
       (u8)obj->character_context == 0x46) &&
      i != -1 && obj->p50->points_of_interest[i] != 0) {
    return i;
  }
  return inner->v219;
}

struct BatarangSlot40e1e0 {
  nuvec_s *object;
  u8 type;
  u8 lost;
  char pad6[2];
  nuvec_s fallback;
};
struct BatarangView40e1e0 {
  union {
    BatarangSlot40e1e0 slots[10];
    struct {
      char pad0[0xc8];
      nuvec_s position;
      nuvec_s velocity;
    } state;
  };
  char pade0[0x164 - 0xe0];
  char *owner;
  char pad168[0x16c - 0x168];
  f32 flightTime;
  char pad170[0x188 - 0x170];
  u8 count;
  u8 inFlight;
  u8 currentTarget;
};

i32 Cheat_IsOn(CHEAT_s *cheat);
extern WORLDINFO_s *WORLD;
void HitRumble(GameObject_s *object);
void Hint_SetComplete(i32 id);
static i32 FUN_0040d7a0(WORLDINFO_s *w, GameObject_s *object, i32 a);

void FUN_0040e1e0(char *object, i32 mode) {
  (*(BatarangView40e1e0 **)(object + 0x1148))->owner = object;
  (*(BatarangView40e1e0 **)(object + 0x1148))->inFlight = 1;
  (*(BatarangView40e1e0 **)(object + 0x1148))->currentTarget = 0;
  (*(BatarangView40e1e0 **)(object + 0x1148))->flightTime = 0.0f;
  f32 scale = Cheat_IsOn(&g_unk00936f10[CHEAT_FASTBATARANGS]) ? 2.0f : 1.0f;
  (*(BatarangView40e1e0 **)(object + 0x1148))->state.velocity.x =
      (f32)(NuSinApprox(*(u16 *)(object + 0x5a)) * 4.0 * scale);
  (*(BatarangView40e1e0 **)(object + 0x1148))->state.velocity.y =
      (f32)(*(f32 *)(object + 0x6c) * 0.5);
  (*(BatarangView40e1e0 **)(object + 0x1148))->state.velocity.z =
      (f32)(NuCosApprox(*(u16 *)(object + 0x5a)) * 4.0 * scale);
  HitRumble((GameObject_s *)object);
  Hint_SetComplete(0x19b);
  (*(BatarangView40e1e0 **)(object + 0x1148))->state.position =
      *(nuvec_s *)(object + 0x80);
  if (*(u8 *)(object + 0x1310) & 0x20) {
    i32 i = Unk_SelectIndex_0040e190((GameObject_s *)object);
    if (i != -1 &&
        ((Unk0040e190Slots *)*(char **)(object + 0x50))->slots[i] != 0) {
      (*(BatarangView40e1e0 **)(object + 0x1148))->state.position =
          *(nuvec_s *)(object + 0xbc8 + i * 0x40);
    }
  }
  if ((*(BatarangView40e1e0 **)(object + 0x1148))->count == 0 && mode == 2) {
    FUN_0040d7a0(WORLD, (GameObject_s *)object, 1);
    if ((*(BatarangView40e1e0 **)(object + 0x1148))->count == 0) {
      (*(BatarangView40e1e0 **)(object + 0x1148))
          ->slots[(*(BatarangView40e1e0 **)(object + 0x1148))->count]
          .fallback.x = (f32)(NuSinApprox(*(u16 *)(object + 0x5a)) * 2.0 +
                              *(f32 *)(object + 0x80));
      (*(BatarangView40e1e0 **)(object + 0x1148))
          ->slots[(*(BatarangView40e1e0 **)(object + 0x1148))->count]
          .fallback.y = *(f32 *)(object + 0x84);
      (*(BatarangView40e1e0 **)(object + 0x1148))
          ->slots[(*(BatarangView40e1e0 **)(object + 0x1148))->count]
          .fallback.z = (f32)(NuCosApprox(*(u16 *)(object + 0x5a)) * 2.0 +
                              *(f32 *)(object + 0x88));
      BatarangView40e1e0 *b = *(BatarangView40e1e0 **)(object + 0x1148);
      b->slots[b->count].object = &b->slots[b->count].fallback;
      b = *(BatarangView40e1e0 **)(object + 0x1148);
      b->slots[b->count].type = 3;
      b = *(BatarangView40e1e0 **)(object + 0x1148);
      b->slots[b->count].lost = 0;
      (*(BatarangView40e1e0 **)(object + 0x1148))->count++;
    }
  }
}

struct Unk0040eee0Obj {
  char pad0[0x158];
  nuvec_s vec;
  char pad164[4];
  f32 timer;
  char pad16c[0x18c - 0x16c];
  u8 flags;
};
extern nuvec_s v000;
extern f32 FRAMETIME;

void NuCameraTransformScreenClip(nuvec_s *screen, nuvec_s *world, i32 count,
                                 numtx_s *clip);

struct Unk40e510Slot {
  char *ptr;
  u8 kind;
  u8 f5;
  char pad6[14];
};
struct Unk40e510 {
  Unk40e510Slot slots[1];
  char pad14[0x164 - 0x14];
  GameObject_s *f164;
  char pad168[0x188 - 0x168];
  u8 f188;
  u8 f189;
};
i32 Unk_SelectIndex_0040e190(GameObject_s *obj);

static i32 FUN_0040e510(Unk40e510 *o, i32 idx, nuvec_s *out) {
  if (o->f189 != 0 && o->f188 > 0 && idx == o->f188) {
    *out = o->f164->collision_position;
    if (o->f164->b1310 & 0x20) {
      GameObject_s *p = o->f164;
      i32 joint = Unk_SelectIndex_0040e190(p);
      if (joint != -1 && p->p50->points_of_interest[joint] != 0) {
        *out = *(nuvec_s *)&p->locator_matrices[joint].m30;
      }
    }
    return 1;
  }
  if (idx >= o->f188) {
    return 0;
  }
  Unk40e510Slot *target = &o->slots[idx];
  if (target->f5 != 0) {
    return 0;
  }
  if (target->kind == 0) {
    *out = *(nuvec_s *)(target->ptr + 0x80);
    return 1;
  }
  if (target->kind == 1) {
    *out = *(nuvec_s *)(target->ptr + 0xc);
    return 1;
  }
  if (target->kind == 2) {
    *out = *(nuvec_s *)(target->ptr + 0x58);
    return 1;
  }
  if (target->kind == 3) {
    *out = *(nuvec_s *)target->ptr;
    return 1;
  }
  return 0;
}

static void FUN_0040e630(GameObject_s *p) {
  *(char *)((char *)p + 0x189) = 0;
  *(char *)&p->collision_max.y = 0;
  *(i32 *)((char *)p + 0x164) = 0;
  *(i16 *)&p->collision_max.x = 0x1f;
  *(i16 *)((char *)p + 0x186) = 0x20;
  *(i32 *)((char *)p + 0x174) = 0;
}

static void FUN_0040e670(GameObject_s *obj) {
  char *p = (char *)obj->p1148;
  *(f32 *)(p + 0xe0) = obj->camera_screen_position.x;
  *(f32 *)((char *)obj->p1148 + 0xe4) = obj->camera_screen_position.y;
  *(f32 *)((char *)obj->p1148 + 0xe8) = 1.0f;
  if (obj->b1310 & 0x20) {
    GAMECHARACTERDATA_s *q = obj->p54->game_character;
    u8 c = (u8)obj->character_context;
    i32 idx = q->hand_locators[0];
    if ((c == 0x6b || c == 0x6c || c == 0x46) && idx != -1 &&
        obj->p50->points_of_interest[idx] != 0) {
    } else {
      idx = q->throw_locator;
    }
    if (idx != -1 && obj->p50->points_of_interest[idx] != 0) {
      NuCameraTransformScreenClip(
          (nuvec_s *)((f32 *)((char *)obj->p1148 + 0xe0)),
          (nuvec_s *)&obj->locator_matrices[idx].m30, 1, 0);
      *(f32 *)((char *)obj->p1148 + 0xe8) = 1.0f;
    }
  }
  u32 *d = (u32 *)((char *)obj->p1148 + 0x14c);
  d[0] = *(u32 *)&v000.x;
  d[1] = *(u32 *)&v000.y;
  d[2] = *(u32 *)&v000.z;
}

i32 FUN_0040e790(char *obj) {
  char *p = *(char **)(obj + 0x1148);
  if (p != 0 && p[0x189] == 0) {
    return 1;
  }
  return 0;
}

extern f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                        f32 end_frame, i32 subtract_blend_out);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
struct ANIMPACKET_s;
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);

void FUN_0040e7c0(char *o) {
  ResetAnimPacket((ANIMPACKET_s *)(o + 8), -1);
  *(u8 *)(o + 0x9db) = 0x5e;
  *(i16 *)(o + 0x9d0) = 0xb3;
  *(f32 *)(o + 0x98c) = AnimDuration(*(i16 *)(o + 0x15b0), 0xb3, 0.0f, 0.0f, 1);
}

void FUN_0040e830(GameObject_s *o) {
  o->context_variant_flags &= 0xfffdffff;
  o->context_phase = 1;
  if (o->character_context == 0x4d) {
    o->context_animation = 0x65;
  }
  if (o->character_context == 0x6b &&
      *(i32 *)((char *)o->p50->animations + 0x574) != 0) {
    o->context_animation = 0x15d;
  }
  if (o->character_context == 0x6e &&
      *(i32 *)((char *)o->p50->animations + 0x588) != 0) {
    o->context_animation = 0x162;
  }
  o->context_duration =
      AnimDuration(o->character_id, o->context_animation, 0.0f, 0.0f, 1);
  if (o->context_duration <= 0.0f) {
    o->context_duration = 0.5f;
  }
  o->context_variant_flags &= 0xffffffbf;
  o->context_timer = 0.0f;
  i32 anim = o->context_animation;
  if (*(i32 *)((char *)o->p50->animations + anim * 4) != 0 &&
      AnimListFrame(o->p50, anim, 0) == 0.0f) {
    o->context_variant_flags &= 0xffffffbf;
  } else {
    o->context_variant_flags |= 0x40;
    *(u8 *)((char *)o + 0x1326) = 1;
  }
  GameAudio_PlaySfx(0x7c, &o->collision_position, 0, 0);
}

void Unk_0040e990(void) {
  DAT_009be678->active = 0;
  DAT_009be678->count = 0;
  DAT_009be678[0].owner = 0;
  DAT_009be678[0].f184 = 0x1f;
  DAT_009be678[0].f186 = 0x20;
  DAT_009be678[0].f174 = 0;
  DAT_009be678[1].active = 0;
  DAT_009be678[1].count = 0;
  DAT_009be678[1].owner = 0;
  DAT_009be678[1].f184 = 0x1f;
  DAT_009be678[1].f186 = 0x20;
  DAT_009be678[1].f174 = 0;
  DAT_009be678[2].active = 0;
  DAT_009be678[2].count = 0;
  DAT_009be678[2].owner = 0;
  DAT_009be678[2].f184 = 0x1f;
  DAT_009be678[2].f186 = 0x20;
  DAT_009be678[2].f174 = 0;
  DAT_009be678[3].active = 0;
  DAT_009be678[3].count = 0;
  DAT_009be678[3].owner = 0;
  DAT_009be678[3].f184 = 0x1f;
  DAT_009be678[3].f186 = 0x20;
  DAT_009be678[3].f174 = 0;
  DAT_009be678[4].active = 0;
  DAT_009be678[4].count = 0;
  DAT_009be678[4].owner = 0;
  DAT_009be678[4].f184 = 0x1f;
  DAT_009be678[4].f186 = 0x20;
  DAT_009be678[4].f174 = 0;
  DAT_009be678[5].active = 0;
  DAT_009be678[5].count = 0;
  DAT_009be678[5].owner = 0;
  DAT_009be678[5].f184 = 0x1f;
  DAT_009be678[5].f186 = 0x20;
  DAT_009be678[5].f174 = 0;
  DAT_009be678[6].active = 0;
  DAT_009be678[6].count = 0;
  DAT_009be678[6].owner = 0;
  DAT_009be678[6].f184 = 0x1f;
  DAT_009be678[6].f186 = 0x20;
  DAT_009be678[6].f174 = 0;
  DAT_009be678[7].active = 0;
  DAT_009be678[7].count = 0;
  DAT_009be678[7].owner = 0;
  DAT_009be678[7].f184 = 0x1f;
  DAT_009be678[7].f186 = 0x20;
  DAT_009be678[7].f174 = 0;
}

struct Unk40eb00Plr {
  char pad0[0x15b0];
  u16 chr;
};
extern WORLDINFO_s *WORLD;
extern i16 id_BATMAN;
extern i16 id_BATGIRL;
void AddVariableShotDebrisEffect(i32 effect, NUVEC *position, i32 count,
                                 i16 z_rotation, i16 y_rotation);

static void FUN_0040eb00(Unk40eb00Plr *plr, i32 arg) {
  u16 c = plr->chr;
  if (c == (u16)id_BATMAN || c == (u16)id_BATGIRL) {
    AddVariableShotDebrisEffect(
        *(i32 *)((char *)WORLD->debris_sys->entries + 0x384), (nuvec_s *)arg, 3,
        0, 0);
  } else {
    AddVariableShotDebrisEffect(
        *(i32 *)((char *)WORLD->debris_sys->entries + 0x370), (nuvec_s *)arg, 3,
        0, 0);
  }
}

struct numtx_s;
void FUN_006858d0(numtx_s *m, i32 angle, nuvec_s *axis);
f32 SeekLinearF(f32 current, f32 target, f32 step);
i32 Cheat_IsOn(CHEAT_s *cheat);

struct BatarangRicochet40eb80 {
  char pad0[0xd4];
  nuvec_s velocity;
  char pade0[0x158 - 0xe0];
  nuvec_s normal;
  char pad164[4];
  f32 timer;
  char pad16c[0x18b - 0x16c];
  i8 count;
  u8 flags;
};

i32 FUN_0040eb80(BatarangRicochet40eb80 *batarang, nuvec_s *normal) {
  if (batarang == 0 || normal == 0) {
    return 0;
  }
  u32 step = Cheat_IsOn(&g_unk00936f10[CHEAT_FASTBATARANGS]) ? 25 : 10;
  if (batarang->count > 4) {
    batarang->flags &= ~1u;
    --batarang->count;
    batarang->normal = v000;
    return 0;
  }
  batarang->flags |= 1;
  batarang->normal = *normal;
  ++batarang->count;
  batarang->timer = 0.0f;
  nuvec_s original_velocity = batarang->velocity;
  nuvec_s reflected_velocity = batarang->velocity;
  nuvec_s axis;
  NuVecCross(&axis, &batarang->normal, &reflected_velocity);
  NuVecNorm(&axis, &axis);
  f32 rotation[16];
  NuMtxSetIdentity((numtx_s *)rotation);
  f32 magnitudes = NuVecMag(&batarang->normal) * NuVecMag(&reflected_velocity);
  f32 dot = NuVecDot(&batarang->normal, &reflected_velocity);
  f32 cosine = NuFdiv(dot, magnitudes);
  // An i16 in the original, as move_unk.cpp's Jumping_AcosFromSin.
  i32 angle = (i16)(0x4000 - ((i16 (*)(f32))NuASin)(cosine));
  FUN_006858d0((numtx_s *)rotation, 0x8000 - angle * 2, &axis);
  NuVecMtxRotate(&reflected_velocity, &reflected_velocity, (numtx_s *)rotation);
  f32 speed = NuVecNorm(&original_velocity, &original_velocity);
  NuVecNorm(&reflected_velocity, &reflected_velocity);
  NuVecAdd(&reflected_velocity, &reflected_velocity, &original_velocity);
  NuVecNorm(&reflected_velocity, &reflected_velocity);
  NuVecScale(&reflected_velocity, &reflected_velocity,
             (f32)(speed * (f64)0.8f));
  batarang->velocity.x =
      SeekLinearF(batarang->velocity.x, reflected_velocity.x, (f32)step);
  batarang->velocity.y =
      SeekLinearF(batarang->velocity.y, reflected_velocity.y, (f32)step);
  batarang->velocity.z =
      SeekLinearF(batarang->velocity.z, reflected_velocity.z, (f32)step);
  return 1;
}

void Unk_0040eee0(Unk0040eee0Obj *o) {
  if (o && (o->flags & 1)) {
    if (o->timer < (f64)0.2f) {
      o->timer += FRAMETIME;
    } else {
      o->flags &= 0xfe;
      o->vec = v000;
      o->timer = 0.0f;
    }
  }
}

struct nuvec_s;

extern "C" i32 TerrainPlatId(void);
struct Unk40ef70Ent {
  void *ptr;
  u8 type;
  char pad5[0x14 - 5];
};

static i32 Unk_0040ef70(GameObject_s *o) {
  nuvec_s tmp2;
  nuvec_s tmp1;
  NuVecScale(&tmp1, (nuvec_s *)&o->world.m13, FRAMETIME * 2.0f);
  NuVecAdd(&tmp2, (nuvec_s *)&o->world.m10, &tmp1);
  if (NewRayCastScaleYMask((nuvec_s *)&o->world.m10, &tmp1, 0.0f, 1.0f, 0,
                           0x1f)) {
    i32 id = TerrainPlatId();
    if (*(u8 *)((char *)o + 0x189) != 0 &&
        *(u8 *)((char *)o + 0x18a) >= *(u8 *)&o->collision_max.y)
      return 1;
    Unk40ef70Ent *e = &((Unk40ef70Ent *)o)[*(u8 *)((char *)o + 0x18a)];
    u8 t = e->type;
    if (t == 0 || t == 1)
      return 1;
    if (t == 2)
      return *(i16 *)((char *)e->ptr + 0x10e) != id;
    if (t == 3)
      return 1;
  }
  return 0;
}

i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
i32 NuSpecialDrawAtAlpha(nuhspecial_s *sp, numtx_s *mtx, f32 alpha);
extern const f32 g_unk008510a4;

struct Unk40f070Rec {
  char pad0[0xc8];
  NUVEC pos;
  char padd4[0x17c - 0xd4];
  i32 rot;
  u16 ry;
  u16 pry;
  i16 s1;
  i16 s2;
  char pad188[1];
  u8 active;
  char pad18a[0x190 - 0x18a];
};

void FUN_0040f070(void) {
  f32 mtx[16];
  f32 alpha =
      (f32)(NuSinApprox((
                i32)((NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) * 2.0f) *
                     65536.0)) *
                (f64)0.15f +
            (f64)0.85f);
  Unk40f070Rec *r = (Unk40f070Rec *)DAT_009be678;
  for (i32 i = 0; i < 8; i++, r++) {
    if (r->active) {
      NuMtxSetRotationZ((numtx_s *)mtx, r->rot);
      NuMtxRotateY((numtx_s *)mtx, r->ry);
      NuMtxPreRotateY((numtx_s *)mtx, r->pry);
      NuMtxTranslate((numtx_s *)mtx, &r->pos);
      if (r->s1 != -1) {
        if (WORLD->lev_objs[r->s1].active) {
          NuSpecialDrawAt(&WORLD->lev_objs[r->s1].special, (numtx_s *)mtx);
        }
      }
      if (r->s2 != -1) {
        if (WORLD->lev_objs[r->s2].active) {
          NuSpecialDrawAtAlpha(&WORLD->lev_objs[r->s2].special, (numtx_s *)mtx,
                               alpha);
        }
      }
    }
  }
}

struct Unk40f1e0Slot {
  void *object;
  u8 type;
  u8 lost;
  u8 pad6[2];
  nuvec_s fallback;
};
struct Unk40f1e0Rec { // size 0x190, the DAT_009be678 entries
  Unk40f1e0Slot slots[10];
  u8 padc8[0x164 - 0xc8];
  void *owner;
  u8 pad168[0x174 - 0x168];
  i32 f174;
  u8 pad178[0x184 - 0x178];
  i16 s1;
  i16 s2;
  u8 count;
  u8 inFlight;
  u8 pad18a[0x190 - 0x18a];
};

// from saga-pc legogame/batarang.cpp Batarangs_CheckLostData
void FUN_0040f1e0(void *data) {
  Unk40f1e0Rec *r = (Unk40f1e0Rec *)DAT_009be678;
  for (i32 i = 0; i < 8; ++i, ++r) {
    if (r->owner == data) {
      FUN_0040e630((GameObject_s *)r);
    } else if (r->count > 0) {
      for (i32 j = 0; j < r->count; ++j) {
        if (r->slots[j].object != data) {
          continue;
        }
        if (data == r->owner) {
          FUN_0040e630((GameObject_s *)r);
        } else if (r->inFlight != 0) {
          r->slots[j].lost = 1;
        } else if (*(char *)((char *)r->slots[j].object + 0x9db) == 0x3b) {
          r->slots[j].lost = 1;
        } else {
          for (i32 k = j; k < r->count - 1; ++k) {
            r->slots[k] = r->slots[k + 1];
          }
          --r->count;
        }
      }
    }
  }
}

void SelectModeValues(i32 mode, i16 *a, i16 *b) {
  if (mode == id_ROBIN || mode == (i16)id_NIGHTWING) {
    if (a) {
      *a = 0x21;
    }
    if (b) {
      *b = 0x22;
    }
  } else {
    if (a) {
      *a = 0x1f;
    }
    if (b) {
      *b = 0x20;
    }
  }
}

void Unk0040f3a0(i32 mode, i32 *a, i32 *b, i32 *c, char *name) {
  if (mode == id_ROBIN || mode == (i16)id_NIGHTWING) {
    *a = 0xff;
    *b = 0;
    *c = 0x1f;
    if (name) {
      NuStrCpy(name, g_unk00851574);
    }
  } else {
    *a = 0xff;
    *b = 0xdf;
    *c = 0;
    if (name) {
      NuStrCpy(name, g_unk00851578);
    }
  }
}

struct Obj0040f450 {
  u8 pad0[0xb8c];
  i32 fb8c;
  u8 padb90[4];
  void *fb94;
};

void FUN_0040f450(GameObject_s *o_) {
  Obj0040f450 *o = (Obj0040f450 *)o_;
  if (o->fb8c != 0) {
    memset(o->fb94, 0, 0x630);
  }
}

extern GameObject_s *Player[8];
extern GameObject_s *player;
extern GameObject_s *player2;
extern i32 g_unk009ca7bc;
extern i32 g_unk009ca7c0;
AIAREA_s *AISysFindArea(AISYS_s *sys, char *name);

struct Unk40f480Obj {
  char pad0[0x80];
  char pos[12];
  char pad8c[0xb94 - 0x8c];
  u32 *mask;
};
extern struct TIMER_s g_unk00a96060;

void Unk_0040f480(WORLDINFO_s *sys_, Unk40f480Obj *obj) {
  WORLDINFO_s *sys = sys_;
  f32 best = 1e9f;
  char *bestEnt = 0;
  i32 bestIdx = -1;
  u32 *mask = obj->mask;
  if (mask != 0) {
    char *e = (char *)sys->gizmo_blowups;
    if (e != 0) {
      for (i32 i = 0; i < sys->gizmo_blowup_count; i++, e += 0x12c) {
        if (e[0x123] & 1) {
          mask[i >> 5] |= 1 << (i & 0x1f);
        } else {
          u32 fl = *(u32 *)(e + 0xa0);
          if (!(fl & 1) && (fl & 0x800000) && (fl & 0x4000)) {
            if ((fl & 0x8000) && (e[0xa4] & 1)) {
              u32 u = obj->mask[i + 0x10];
              f32 v = (f32)u;
              if (v < best) {
                best = v;
                bestEnt = e;
                bestIdx = i;
              }
            }
          } else {
            mask[i >> 5] &= ~(1 << (i & 0x1f));
          }
        }
      }
      if (bestEnt != 0) {
        struct {
          f32 x, y, z;
        } tmp;
        mask[bestIdx + 0x10] = g_unk00a96060.update_count;
        mask[bestIdx >> 5] &= ~(1 << (bestIdx & 0x1f));
        NuVecSub((nuvec_s *)&tmp, (nuvec_s *)(bestEnt + 0x58),
                 (nuvec_s *)obj->pos);
        if (!NewRayCastScaleYMask((nuvec_s *)obj->pos, (nuvec_s *)&tmp, 0.0f,
                                  1.0f, 0, 0) ||
            (*(i16 *)(bestEnt + 0x10e) != -1 &&
             TerrainPlatId() == *(i16 *)(bestEnt + 0x10e)))
          mask[bestIdx >> 5] |= 1 << (bestIdx & 0x1f);
      }
    }
  }
}

i32 Batarang_UpdateHint(void *hint) {
  WorldInfo_CurrentlyActive();
  for (i32 i = 0; i < 8; i++) {
    GameObject_s *p = Player[i];
    i32 fl;
    if (p != 0 && (fl = p->flags1fc, (fl & 0x80)) && (fl & 0x1000) &&
        p->b257 == 0 && p->p1144 != 0) {
      if ((i32)WORLD->current_level == g_unk009ca7bc ||
          (i32)WORLD->current_level == g_unk009ca7c0) {
        char *area = ((char *(*)(AISYS_s *, const char *))AISysFindArea)(
            WORLD->aisys, "SniperArea");
        i32 idx = (area - (char *)WORLD->aisys->areas) >> 6;
        if (area != 0) {
          if (player != 0 && ((1ULL << idx) & player->area_mask) != 0) {
            return 1;
          }
          if (player2 != 0 && ((1ULL << idx) & player2->area_mask) != 0) {
            return 1;
          }
        }
      } else {
        if (p->force_target == 0) {
          return 1;
        }
        if (NuVecDistSqr(&p->force_target->collision_position,
                         &p->collision_position, 0) > 5.0f) {
          return 1;
        }
      }
    }
  }
  return 0;
}
void KeepPointOnScreen(NUVEC *position, NUVEC *velocity);

extern WORLDINFO_s *WORLD;

i32 Unk_0040f840(GameObject_s *obj) {
  char t;
  if ((obj->p54->game_character->flags13c & 0x20000000) == 0) {
    return 0;
  }
  SelectModeValues(obj->character_id, (i16 *)((char *)obj->p1148 + 0x184),
                   (i16 *)((char *)obj->p1148 + 0x186));
  if (WORLD->lev_objs[*(i16 *)((char *)obj->p1148 + 0x184)].active != 0) {
    t = obj->character_context;
    if (t == 'F' || t == 'k' || t == 'l') {
      goto A;
    }
    if (t == 'D') {
      goto N;
    }
    if (t == 'n' || t == 'o') {
    A:
      if (t != 'D' && t != 'n' && t != 'o') {
        obj->character_context = 'k';
        goto done;
      }
    N:
      obj->character_context = 'n';
    } else {
      obj->character_context = 'M';
    }
  done:
    if (obj->character_context != 'n' && obj->character_context != 'o') {
      obj->context_animation = 0x90;
    }
    if (obj->character_context == 'k' && obj->p50->animations[0x15c] != 0) {
      obj->context_animation = 0x15c;
    }
    if (obj->character_context == 'n' && obj->p50->animations[0x161] != 0) {
      obj->context_animation = 0x161;
    }
    obj->context_timer = 0.0f;
    obj->context_variant_flags =
        (obj->context_variant_flags & 0xfffffdff) | 0x20000;
    obj->context_phase = 0;
    obj->landing_followup = 0;
    *(GameObject_s **)((char *)obj->p1148 + 0x164) = obj;
    *(u8 *)((char *)obj->p1148 + 0x188) = 0;
    FUN_0040e670(obj);
    *(i32 *)((char *)obj->p1148 + 0x178) = 0;
    memset((char *)obj->p1148 + 0xec, 0, 0x60);
    KeepPointOnScreen((NUVEC *)((char *)obj->p1148 + 0xe0),
                      (NUVEC *)((char *)obj->p1148 + 0x14c));
    return 1;
  }
  return 0;
}

extern ADDGAMEMSG AddGameMsg_Default;
f32 NuPowCached(f32 base, f32 exponent);
struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG_s *m);

void Unk0040fa30(GameObject_s *obj, ADDGAMEMSG *msg, u8 alpha, f32 scale) {
  i32 b, c, a;
  char name[32];
  Unk0040f3a0(obj->character_id, &a, &b, &c, name);
  *msg = AddGameMsg_Default;
  msg->scale = scale;
  msg->red = (u8)a;
  msg->green = (u8)b;
  msg->blue = (u8)c;
  msg->text = name;
  msg->flags = 0x1080;
  i32 i = *(i32 *)((char *)obj->p1148 + 0x178) - 1;
  if (i > 0) {
    i32 j = i * 2;
    do {
      if (NuVecDistSqr((nuvec_s *)((char *)obj->p1148 + i * 12 + 0xec),
                       (nuvec_s *)((char *)obj->p1148 + i * 12 + 0xe0),
                       0) != 0.0f) {
        msg->position = (nuvec_s *)((char *)obj->p1148 + i * 12 + 0xec);
        msg->alpha = (u8)(NuPowCached(0.75f, (f32)j) *
                          ((g_unk00a96078 * (f64)0.2f + (f64)0.8f) * 128.0));
        AddGameMsg(msg);
      }
      j -= 2;
      i--;
    } while (i > 0);
  }
  msg->position = (nuvec_s *)((char *)obj->p1148 + 0xe0);
  msg->alpha = alpha;
  AddGameMsg(msg);
}
extern char *g_unk00936e6c[5];
extern u32 g_unk0095f728;
extern u32 g_unk0095f72c;
extern i32 g_unk009604e4;
extern i32 g_unk009604f0;
i32 Unk_0040f840(GameObject_s *obj);
void Unk_0040f480(WORLDINFO_s *sys_, Unk40f480Obj *obj);
void FUN_0040e830(GameObject_s *obj);
static i32 FUN_0040d7a0(WORLDINFO_s *w, GameObject_s *object, i32 a);
i32 ObjLandReady(GameObject_s *obj);
void FUN_005cf760(GameObject_s *obj, i32 type, i32 sfx);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 unused);
i32 FUN_0073c990(f32 v);
f32 SeekValF(f32 current, f32 target, f32 rate);
i32 Cheat_IsOn(CHEAT_s *cheat);

void FUN_0040fc20(GameObject_s *o_) {
  GameObject_s *o = o_;
  i32 i;
  ADDGAMEMSG msg;
  nuvec_s vec;
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  f32 amp = 1.0f;
  Unk_0040f480(world, (Unk40f480Obj *)o);
  i8 st = o->character_context;
  if (st == 0x50 || st == 0x6c || st == 0x6f) {
    o->flags130c |= 0x1000000;
    if (o->f1270 >= 0.25f) {
      Unk_0040f840(o);
    } else if (AnimPlaying((ANIMPACKET_s *)&o->anim_time, o->context_animation,
                           0, 0)) {
      if (*(f32 *)(((char *)o->p112c) + 0x28) > 0.0f &&
          ((u8)o->character_context) == 0x50) {
        *(u8 *)&o->character_context = 0xff;
      } else {
        o->context_timer -= FRAMETIME;
        if (o->context_timer <= 0.0f) {
          if (*(u32 *)(((char *)o->p112c) + 4) & g_unk0095f72c) {
            if (!Unk_0040f840(o)) {
              o->f1270 = 0.0f;
              *(u8 *)&o->character_context = 0xff;
            }
          } else if (((u8)o->character_context) == 0x6c) {
            o->context_variant_flags &= 0xfffffdff;
            o->context_phase = 0;
            o->character_context = 0x46;
          } else if (((u8)o->character_context) == 0x6f) {
            o->context_phase = 0;
            o->character_context = 0x44;
          } else {
            *(u8 *)&o->character_context = 0xff;
          }
        }
      }
    }
  } else if (st == 0x4d || st == 0x6b || st == 0x6e) {
    if (o->context_phase == 0) {
      if (o->context_timer <= 0.15f) {
        amp = NuCosApprox(
            (i32)(o->context_timer * 6.666666507720947 * 16384.0 + 49152.0));
      }
      if (st != 0x6e || (o->p54->game_character->flags13c & 0x80000)) {
        o->flags130c |= 0x1000000;
        o->context_variant_flags |= 0x20000;
        if (*(u32 *)(((char *)o->p112c) + 8) & g_unk0095f728) {
          FUN_0040e630(((GameObject_s *)o->p1148));
          o->flags130c &= 0xfeffffff;
          o->f1270 = 0.0f;
          FUN_005cf760(o, 0, -1);
          return;
        }
      }
      i32 hold = (*(u32 *)(((char *)o->p112c) + 4) & g_unk0095f72c) ||
                 o->context_timer < 0.3f;
      if (hold) {
        if (((i32 *)o->p50->animations)[o->context_animation] == 0 ||
            AnimPlaying((ANIMPACKET_s *)&o->anim_time, o->context_animation, 1,
                        0)) {
          o->context_timer = o->context_timer + FRAMETIME;
          f32 fx = *(f32 *)(((char *)o->p112c) + 0x2c) * 1.25;
          f32 fy = *(f32 *)(((char *)o->p112c) + 0x30) * 1.25;
          if (fx != 0.0f || fy != 0.0f) {
            o->context_variant_flags |= 0x200;
          }
          if ((o->context_variant_flags & 0x200) &&
              !(o->context_timer < 0.25f)) {
            for (i = *(i32 *)(((char *)o->p1148) + 0x178) - 1; i >= 0; i--) {
              if (i < 7) {
                (*(nuvec_s *)(((char *)o->p1148) + i * 12 + 0xf8)) =
                    *(nuvec_s *)(((char *)o->p1148) + i * 12 + 0xec);
              }
            }
          } else {
            *(i32 *)(((char *)o->p1148) + 0x178) = 0;
          }
          if (!(o->context_variant_flags & 0x200)) {
            FUN_0040e670(o);
          } else {
            if (o->context_timer < 0.25f) {
              f32 t = o->context_timer * 4.0;
              fx *= t;
              fy *= t;
            }
            *(f32 *)(((char *)o->p1148) + 0x14c) =
                SeekValF(*(f32 *)(((char *)o->p1148) + 0x14c), fx, 10.0f);
            *(f32 *)(((char *)o->p1148) + 0x150) =
                SeekValF(*(f32 *)(((char *)o->p1148) + 0x150), fy, 10.0f);
            *(f32 *)(((char *)o->p1148) + 0xe0) +=
                *(f32 *)(((char *)o->p1148) + 0x14c) * FRAMETIME;
            *(f32 *)(((char *)o->p1148) + 0xe4) +=
                *(f32 *)(((char *)o->p1148) + 0x150) * FRAMETIME;
          }
          KeepPointOnScreen((NUVEC *)(((char *)o->p1148) + 0xe0),
                            (NUVEC *)(((char *)o->p1148) + 0x14c));
          if ((o->context_variant_flags & 0x200) &&
              !(o->context_timer < 0.25f)) {
            (*(nuvec_s *)(((char *)o->p1148) + 0xec)) =
                *(nuvec_s *)(((char *)o->p1148) + 0xe0);
            if (*(i32 *)(((char *)o->p1148) + 0x178) < 8) {
              *(i32 *)(((char *)o->p1148) + 0x178) += 1;
            }
          } else {
            *(i32 *)(((char *)o->p1148) + 0x178) = 0;
          }
        }
        if (*(u8 *)(((char *)o->p1148) + 0x188) < 5 ||
            (Cheat_IsOn(&g_unk00936f10[CHEAT_MOREBATARANGTARGETS]) &&
             *(u8 *)(((char *)o->p1148) + 0x188) < 10)) {
          if (FUN_0040d7a0(WORLD, o, 0) && (o->flags1fc & 0x80)) {
            NewBuzzFrames((nupad_s *)(*(void **)((char *)o->p112c)), 1, 0);
            GameAudio_PlaySfx(((u8)o->b24c) == 1 ? 0x7b : 0x7a,
                              &o->collision_position, 0, 0);
          }
        }
        f64 ramp = o->context_timer < 0.25f ? o->context_timer * 4.0 : 1.0f;
        Unk0040fa30(o, &msg,
                    (u8)(ramp * ((g_unk00a96078 * 0.2f + 0.8f) * 128.0)),
                    amp * 0.5 + 0.5);
        if (g_unk00935884 != 0) {
          msg.text = "[  ]";
          msg.b4f = 0;
        } else {
          msg.text = g_unk00936e6c[1];
          msg.b4f = 4;
        }
        msg.scale = g_unk00935888;
        msg.flags = 0x87;
        msg.alpha = (u8)((0.8f - g_unk00a96078 * 0.2f) * 128.0);
        for (i = 0; i < *(u8 *)(((char *)o->p1148) + 0x188); i++) {
          if (FUN_0040e510((Unk40e510 *)((char *)o->p1148), i, &vec)) {
            msg.position = &vec;
            AddGameMsg(&msg);
          }
        }
      } else {
        if (*(u8 *)(((char *)o->p1148) + 0x188) > 0) {
          FUN_0040e830(o);
        } else if (st == g_unk009604e4) {
          o->context_variant_flags &= 0xfffffdff;
          o->character_context = 0x46;
        } else if (st == g_unk009604f0) {
          o->character_context = 0x44;
        } else if (st == 0x4d) {
          *(u8 *)&o->character_context = 0xff;
        }
      }
    } else if (o->context_phase == 1) {
      f32 *anim = 0;
      o->context_variant_flags &= 0xfffdffff;
      if (*(u32 *)(((char *)o->p112c) + 8) & g_unk0095f728) {
        o->landing_followup = 1;
      }
      if (((o->context_variant_flags >> 6) & 1) && o->landing_followup == 1 &&
          o->context_timer >= 0.2f) {
        FUN_005cf760(o, 0, -1);
        o->flags1310 |= 0x8000;
      } else if (((o->context_variant_flags >> 6) & 1) &&
                 *(f32 *)(((char *)o->p112c) + 0x28) > 0.0f &&
                 o->context_timer >= 0.3f && st == 0x4d) {
        *(u8 *)&o->character_context = 0xff;
      } else if (((i32 *)o->p50->animations)[o->context_animation] == 0 ||
                 (anim = AnimPlaying((ANIMPACKET_s *)&o->anim_time,
                                     o->context_animation, 1, 0)) != 0) {
        o->context_timer = o->context_timer + FRAMETIME;
        if (o->context_timer >= o->context_duration) {
          if (((u8)o->character_context) == 0x4d) {
            *(u8 *)&o->character_context = 0xff;
          }
          if (((u8)o->character_context) == 0x6b &&
              ((i32 *)o->p50->animations)[0xbb] != 0) {
            o->context_variant_flags &= 0xfffffdff;
            o->context_animation = 0xbb;
            o->character_context = 0x46;
            o->context_phase = 0;
          } else if (((u8)o->character_context) == 0x6e &&
                     ((i32 *)o->p50->animations)[0xbb] != 0) {
            o->context_animation = 0x88;
            o->character_context = 0x44;
            o->context_phase = 0;
          }
        } else if (!(o->context_variant_flags & 0x40)) {
          f32 frame;
          if (((i32 *)o->p50->animations)[o->context_animation] == 0 ||
              (frame = AnimListFrame(o->p50, o->context_animation, 2),
               anim && *anim > 0.0f && *anim >= frame)) {
            o->context_variant_flags |= 0x40;
            (*(u8 *)((char *)o + (0x1326))) = 1;
          }
        }
      }
    }
    if (!(o->context_variant_flags & 0x40) &&
        (*(u8 *)((char *)o + (0x1326))) == 0) {
      o->flags130c |= 0x1000000;
    }
  } else if ((o->flags1fc & 0x80) &&
             (o->p54->game_character->flags13c & 0x20000000) && o->p1148 != 0 &&
             *(u8 *)(((char *)o->p1148) + 0x189) == 0 && o->b15c1 > 0 &&
             (o->flags1310 & 0x20) && o->b254 != 0 &&
             o->camera_screen_position.z > 0.0f && o->f1270 >= 0.25f &&
             o->ground_flags != 0 && ObjLandReady(o) &&
             (o->f1270 - FRAMETIME) < 0.25 && Unk_0040f840(o)) {
    o->flags130c |= 0x1000000;
  }
}

i32 Cheat_IsOn(CHEAT_s *cheat);
f32 SeekValF(f32 current, f32 target, f32 rate);
void NuVecRotateZ(nuvec_s *out, nuvec_s *v, i32 a);
extern "C" void NewRayCastGetImpactNormal(NUVEC *normal);
i32 FUN_0040eb80(BatarangRicochet40eb80 *batarang, nuvec_s *normal);
void Unk_0040eee0(Unk0040eee0Obj *o);
void FUN_005d7a10(NUVEC *points, f32 duration, u32 colour,
                  struct Unk5d7ee0Node **handle, i32 mode, void *owner);
void AddVariableShotDebrisEffectTimed5(i32 effect_index, NUVEC *position,
                                       NUVEC *momentum, NUVEC *position_delta,
                                       i32 count, f32 duration,
                                       NUMTX *emitter_orientation,
                                       NUMTX *particle_orientation,
                                       u16 render_priority, i8 timed_flags);

// Moves a hovering craft toward the point FUN_0040e510 picks for it: steers
// its velocity, banks and spins it, draws the trail and debris sprays.
// Returns 1 once it is within 0.25 of the point.
i32 FUN_004108c0(GameObject_s *obj, nuvec_s *out) {
  f32 amount[2] = {0.0f, 0.0f};
  i32 arrived = 0;
  nuvec_s pos;
  nuvec_s dir;
  nuvec_s normal;
  nuvec_s offset;
  i32 lean;
  nuvec_s seg[2];
  nuvec_s side;
  numtx_s mtx;
  i32 effect[2] = {-1, -1};
  f32 rate;
  u32 colour;
  char *info;
  i32 i;
  if (obj == 0) {
    return 0;
  }
  pos = (*(nuvec_s *)((char *)(*(char **)((char *)((char *)obj) + (0x164))) +
                      (0x80)));
  FUN_0040e510((Unk40e510 *)obj, (*(u8 *)((char *)((char *)obj) + (0x18a))),
               &pos);
  if (out != 0) {
    *out = pos;
  }
  rate = Cheat_IsOn(&g_unk00936f10[CHEAT_FASTBATARANGS]) ? 10.0f : 5.0f;
  if ((*(f32 *)((char *)((char *)obj) + (0x16c))) > 1.0f) {
    rate += ((*(f32 *)((char *)((char *)obj) + (0x16c))) - 1.0) * 5.0;
  }
  if ((*(f32 *)((char *)((char *)obj) + (0x16c))) < 4.0f && Unk_0040ef70(obj)) {
    NewRayCastGetImpactNormal(&normal);
    FUN_0040eb80((BatarangRicochet40eb80 *)obj, &normal);
  }
  if (!((*(u8 *)&obj->collision_max.z) & 1)) {
    NuVecSub(&dir, &pos, (nuvec_s *)&obj->world.m10);
    NuVecNorm(&dir, &dir);
    nuvec_s *vel = (nuvec_s *)&obj->world.m13;
    if (Cheat_IsOn(&g_unk00936f10[CHEAT_FASTBATARANGS])) {
      NuVecScale(&dir, &dir, 7.5f);
    } else {
      NuVecScale(&dir, &dir, 5.0f);
    }
    vel->x = SeekValF(vel->x, dir.x, rate);
    vel->y = SeekValF(vel->y, dir.y, rate);
    vel->z = SeekValF(vel->z, dir.z, rate);
    (*(f32 *)((char *)((char *)obj) + (0x168))) += FRAMETIME;
    if ((*(f32 *)((char *)((char *)obj) + (0x168))) > (f64)0.2f &&
        (*(i8 *)((char *)((char *)obj) + (0x18b))) > 0) {
      (*(f32 *)((char *)((char *)obj) + (0x168))) = 0.0f;
      (*(i8 *)((char *)((char *)obj) + (0x18b)))--;
    }
  } else {
    Unk_0040eee0((Unk0040eee0Obj *)obj);
  }
  obj->world.m10 += obj->world.m13 * FRAMETIME;
  obj->world.m11 += obj->world.m20 * FRAMETIME;
  obj->world.m12 += obj->world.m21 * FRAMETIME;
  if (NuVecDistSqr((nuvec_s *)&obj->world.m10, &pos, 0) < 0.0625f) {
    arrived = 1;
  }
  (*(u16 *)&obj->collision_min.z) =
      (u16)NuAtan2D(obj->world.m13, obj->world.m21);
  (*(u16 *)((char *)((char *)obj) + (0x182))) += (u16)(FRAMETIME * 131072.0);
  if ((*(u8 *)&obj->collision_max.z) & 1) {
    lean = 0;
  } else {
    NuVecSub(&side, &pos, (nuvec_s *)&obj->world.m10);
    NuVecRotateY(&side, &side, -(*(u16 *)&obj->collision_min.z));
    side.y = 0.0f;
    NuVecNorm(&side, &side);
    lean = (i32)(side.x * -16384.0);
  }
  (*(i32 *)&obj->collision_min.y) =
      (i32)SeekValF((f32)(*(i32 *)&obj->collision_min.y), (f32)lean, 10.0f);
  offset.x = 0.1f;
  offset.y = 0.0f;
  offset.z = 0.0f;
  NuVecRotateZ(&offset, &offset, (*(i32 *)&obj->collision_min.y));
  NuVecRotateY(&offset, &offset,
               (*(u16 *)((char *)((char *)obj) + (0x182))) +
                   (*(u16 *)&obj->collision_min.z));
  NuVecAdd(&seg[0], (nuvec_s *)&obj->world.m10, &offset);
  NuVecSub(&seg[1], (nuvec_s *)&obj->world.m10, &offset);
  if ((*(char **)((char *)((char *)obj) + (0x164))) != 0 &&
      (info =
           (*(char **)((char *)(*(char **)((char *)((char *)obj) + (0x164))) +
                       (0x1144)))) != 0) {
    if (((*(u8 *)((char *)(info) + (0x14))) & 1) &&
        Cheat_IsOn(&g_unk00936f10[CHEAT_FLAMINGBATARANGS])) {
      effect[0] = 0x75;
      amount[0] = 20.0f;
      effect[1] = 0x7d;
      amount[1] = 75.0f;
      colour = 0xff007fff;
    } else if (((*(u8 *)((char *)(*(
                             char **)((char *)(*(
                                          char **)((char *)((char *)obj) +
                                                   (0x164))) +
                                      (0x1144))) +
                         (0x14))) &
                0x10) &&
               Cheat_IsOn(&g_unk00936f10[CHEAT_FREEZINGBATARANGS])) {
      effect[0] = 0x7e;
      amount[0] = 75.0f;
      colour = 0xffffbf00;
    } else {
      if ((*(u16 *)&obj->collision_max.x) == 0x1f) {
        colour = 0xff64ffff;
      } else if ((*(u16 *)&obj->collision_max.x) == 0x21) {
        colour = 0xff6464e6;
      } else {
        colour = 0xffffffff;
      }
    }
  } else {
    if ((*(u16 *)&obj->collision_max.x) == 0x1f) {
      colour = 0xff64ffff;
    } else if ((*(u16 *)&obj->collision_max.x) == 0x21) {
      colour = 0xff6464e6;
    } else {
      colour = 0xffffffff;
    }
  }
  FUN_005d7a10(seg, 0.25f, colour,
               (struct Unk5d7ee0Node **)((char *)obj + 0x174), 0, obj);
  for (i = 0; i < 2; i++) {
    if (amount[i] > 0.0f && effect[i] != -1 &&
        WORLD->debris_sys->entries[effect[i]].effect != -1) {
      NuMtxSetRotationX(&mtx, 0x4000);
      NuMtxRotateY(&mtx, (*(u16 *)&obj->collision_min.z));
      AddVariableShotDebrisEffectTimed5(
          WORLD->debris_sys->entries[effect[i]].effect,
          (nuvec_s *)&obj->world.m10, 0, (nuvec_s *)&obj->world.m13,
          (i32)amount[i], FRAMETIME, &mtx, 0, 0x4e20, 0);
    }
  }
  return arrived;
}

// The 8 craft records at 0x9be678 (0x190 bytes each).
struct Unk410fe0Slot {
  char *target;
  u8 type;
  u8 flag;
  u16 pad6;
  nuvec_s v;
};
struct Unk410fe0Ent {
  Unk410fe0Slot slots[17];
  u32 pad154[4];
  char *owner;
  u32 pad168;
  f32 timer;
  u32 pad170;
  i32 f10;
  u32 pad178[3];
  i16 f20;
  i16 f22;
  u8 count;
  u8 active;
  u8 idx;
  u8 pad18b;
  u32 pad18c;
};
extern u16 id_CATWOMAN;
extern i16 id_PENGUIN;
extern i16 id_POISONBATTRAP;
struct LEVELDATA_s;
extern LEVELDATA_s *g_unk009ca7cc;
struct GravityLevel;
extern GravityLevel *g_unk009ca80c;
extern i32 g_unk00ac7460;
extern f32 Unk009612e4;
extern u32 g_unk0095f72c;
extern i32 g_unk00ac73a8;
extern ADDGAMEMSG AddGameMsg_Default;

f32 SeekLinearF(f32 current, f32 target, f32 step);

void GameCam_HitJudder(void);
i32 FUN_004108c0(GameObject_s *obj, nuvec_s *out);
i32 StunGameObject(GameObject_s *obj, GameObject_s *src, f32 amount, i32 a);
i32 FreezePlayer(GameObject_s *obj, f32 amount, GameObject_s *src);
i32 FUN_004c1a90(struct GameObject_s *o);
i32 ObjHitObj(GameObject_s *a, GameObject_s *b, i32 c, i32 d, i32 e, i32 f);
void Detonator_Explode(WORLDINFO_s *world, DETONATOR_s *det, i32 clear_char);
i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *g, i32 a, i32 b, i32 c, GameObject_s *d,
                      i32 e);
i32 ParticlesPerSecond(f32 pps, f32 frame_time);
i32 qrand(void);
i32 AvailableToPlayer(u32 character_flags, u32 ability_flags, u32 flags1144,
                      i32 weapon, i32 (*fn)(struct GAMECHARACTERDATA_s *),
                      i32 require_all);
struct GAMEMESSAGE_s;
i32 FindGameMsgs(i32 a, i32 b, i32 c, i32 d, GAMEMESSAGE_s *e,
                 GAMEMESSAGE_s **f);

void FUN_00410fe0(WORLDINFO_s *pl) {
  f32 target;
  f32 step;
  f32 pps;
  f32 pos[3];
  char *list[512];
  ADDGAMEMSG msg;
  Unk410fe0Ent *e;
  i32 n;
  i32 cnt;
  if ((player != 0 && (((u8)player->character_context) == 0x4d ||
                       ((u8)player->character_context) == 0x6b ||
                       ((u8)player->character_context) == 0x6e)) ||
      ((char *)player2 != 0 && (((u8)player2->character_context) == 0x4d ||
                                ((u8)player2->character_context) == 0x6b ||
                                ((u8)player2->character_context) == 0x6e))) {
    target = 1.0f;
  } else {
    target = 0.0f;
  }
  step = FRAMETIME * 3.0;
  g_unk009c3500 = SeekLinearF(g_unk009c3500, target, step);
  for (n = 0, e = ((Unk410fe0Ent *)DAT_009be678); n < 8; n++, e++) {
    if (e->active) {
      f32 t;
      GameAudio_PlaySfx(0x7e, (nuvec_s *)&e->slots[10].target, 0, 0);
      t = e->timer + FRAMETIME;
      e->timer = e->timer + FRAMETIME;
      if (t >= 2.0f && t > 4.0f) {
        e->timer = 4.0f;
      }
      while (e->slots[e->idx].flag != 0 && e->idx < e->count) {
        e->idx++;
      }
      if (FUN_004108c0((GameObject_s *)e, (nuvec_s *)pos)) {
        if (e->idx >= e->count) {
          GameObject_s *o;
          (*(f32 *)((char *)(e->owner) + (0x1270))) = 0.0f;
          HitRumble((GameObject_s *)e->owner);
          FUN_0040eb00((Unk40eb00Plr *)e->owner, (i32)pos);
          o = (GameObject_s *)e->owner;
          if ((*(u32 *)((char *)((char *)o->p112c) + (4))) & g_unk0095f72c) {
            Unk_0040f840(o);
          } else if ((*(f32 *)((char *)((char *)o->p112c) + (0x28))) == 0.0f) {
            u8 c = ((u8)o->character_context);
            if (c == 0xff ||
                ((c == 0x46 || c == 0x6b || c == 0x44 || c == 0x6e) &&
                 ((u8)o->character_context) == 0xff)) {
              if (AnimPlaying((ANIMPACKET_s *)&o->anim_time, 0x97, 1, 0) &&
                  (*(i32 *)((char *)((
                                *(char **)((char *)((
                                               *(char **)((char *)(e->owner) +
                                                          (0x50)))) +
                                           (0xc)))) +
                            (0x260))) != 0) {
                (*(u8 *)((char *)(e->owner) + (0x9db))) = 0x50;
                (*(u16 *)((char *)(e->owner) + (0x9d0))) = 0x98;
                (*(f32 *)((char *)(e->owner) + (0x98c))) = AnimDuration(
                    (*(i16 *)((char *)(e->owner) + (0x15b0))),
                    (*(i16 *)((char *)(e->owner) + (0x9d0))), 0.0f, 0.0f, 1);
              }
            }
          }
          GameAudio_PlaySfx(0x7d, (nuvec_s *)(e->owner + 0x80), 0, 0);
          e->active = 0;
          e->count = 0;
          e->owner = 0;
          e->f20 = 0x1f;
          e->f22 = 0x20;
          e->f10 = 0;
        } else {
          Unk410fe0Slot sl = e->slots[e->idx];
          char *tgt = sl.target;
          u8 type = sl.type;
          if (type != 3) {
            HitRumble((GameObject_s *)e->owner);
            GameCam_HitJudder();
          }
          e->timer = 0.0f;
          e->idx++;
          if (type == 0) {
            i32 gb = (i32)g_unk009ca7cc;
            if ((*(u16 *)((char *)(tgt) + (0x15b0))) == id_CATWOMAN &&
                (*(i32 *)&pl->current_level) == gb &&
                (*(u8 *)((char *)(tgt) + (0x24c))) == 0xff) {
              (*(u32 *)((char *)(tgt) + (0x140c))) |= 2;
              StunGameObject((GameObject_s *)tgt, (GameObject_s *)e->owner,
                             g_unk00935890, 0);
            } else if ((*(u16 *)((char *)(tgt) + (0x15b0))) == id_CATWOMAN &&
                       (*(u8 *)((char *)(tgt) + (0x24c))) == 0xff) {
              (*(u32 *)((char *)(tgt) + (0x140c))) |= 1;
              StunGameObject((GameObject_s *)tgt, (GameObject_s *)e->owner,
                             g_unk00935890, 0);
            } else if ((*(i32 *)&pl->current_level) == (i32)g_unk009ca80c &&
                       (*(u16 *)((char *)(tgt) + (0x15b0))) ==
                           (u16)id_PENGUIN &&
                       ((*(u32 *)((char *)(tgt) + (0x140c))) & 0x80000000) &&
                       (*(u8 *)((char *)(tgt) + (0x24c))) == 0xff &&
                       ((*(u8 *)((char *)(e->owner) + (0x1fc))) & 0x80)) {
              (*(u32 *)((char *)(tgt) + (0x140c))) |= 2;
            } else if ((*(i32 *)&pl->current_level) == gb &&
                       (*(u16 *)((char *)(tgt) + (0x15b0))) ==
                           (u16)id_POISONBATTRAP &&
                       (*(u8 *)((char *)(tgt) + (0x24c))) == 0xff) {
              (*(u32 *)((char *)(tgt) + (0x140c))) |= 2;
            } else if ((*(u32 *)((char *)(tgt) + (0x140c))) & 0x80000000) {
              FUN_004c1a90((GameObject_s *)tgt);
            } else if (Cheat_IsOn(&g_unk00936f10[CHEAT_BATARANGMAXDMG]) ||
                       (Cheat_IsOn(&g_unk00936f10[CHEAT_FLAMINGBATARANGS]) &&
                        e->owner != 0 &&
                        ((GameObject_s *)e->owner)->p1144 != 0 &&
                        ((*(u8 *)((char *)(((GameObject_s *)e->owner)->p1144) +
                                  (0x14))) &
                         1))) {
              g_unk00ac7460 = 1;
              ObjHitObj((GameObject_s *)e->owner, (GameObject_s *)tgt, -1, 0, 0,
                        1);
            } else if (Cheat_IsOn(&g_unk00936f10[CHEAT_FREEZINGBATARANGS]) &&
                       e->owner != 0 &&
                       ((GameObject_s *)e->owner)->p1144 != 0 &&
                       ((*(u8 *)((char *)(((GameObject_s *)e->owner)->p1144) +
                                 (0x14))) &
                        0x10)) {
              if (!FreezePlayer((GameObject_s *)tgt, Unk009612e4,
                                (GameObject_s *)e->owner)) {
                ObjHitObj((GameObject_s *)e->owner, (GameObject_s *)tgt, 1, 0,
                          0, 1);
              }
            } else {
              ObjHitObj((GameObject_s *)e->owner, (GameObject_s *)tgt, 1, 0, 0,
                        1);
            }
          } else if (type == 1) {
            Detonator_Explode(pl, (DETONATOR_s *)tgt, 0);
          } else if (type == 2) {
            GizmoBlowupBlowup((GIZMOBLOWUP_s *)tgt, 1, 2, 2, 0, 1);
          }
        }
      }
    }
  }
  if (g_unk009c34fc != 0 && g_unk00ac73a8 == 0 &&
      AvailableToPlayer(0, 0x20000000, 0, -1, 0, 1) &&
      FindGameMsgs(8, 0, 0, -1, 0, 0) < 3) {
    char *p = ((char *)pl->gizmo_blowups);
    i32 total = pl->gizmo_blowup_count;
    i32 i;
    cnt = 0;
    for (i = 0; i < total; i++, p += 0x12c) {
      if ((g_unk009bf2f8[0][i >> 5] & (1 << (i & 31))) ||
          (g_unk009bf2f8[1][i >> 5] & (1 << (i & 31)))) {
        list[cnt++] = p;
      }
    }
    if (cnt > 0) {
      char *chosen;
      pps = cnt <= 1 ? 1.0f : cnt * 0.5;
      if (ParticlesPerSecond(pps, FRAMETIME) > 0) {
        chosen = list[qrand() / (0xffff / cnt + 1)];
        if (!FUN_0040d5f0(0, (i32)chosen)) {
          msg = AddGameMsg_Default;
          msg.scale = g_unk00935888;
          chosen += 0x58;
          msg.position = (nuvec_s *)chosen;
          msg.flags = 0xc007;
          if (g_unk00935884 != 0) {
            msg.text = "[  ]";
            msg.target_scale = g_unk0093588c;
            msg.b4f = 0;
            msg.flags = 0xc047;
          } else {
            msg.text = g_unk00936e6c[1];
            msg.b4f = 4;
          }
          msg.duration = 0.25f;
          msg.b4e = 8;
          msg.alpha = 0x40;
          AddGameMsg(&msg);
        }
      }
    }
  }
}

extern CharContextInit g_unk009417c0[125];
